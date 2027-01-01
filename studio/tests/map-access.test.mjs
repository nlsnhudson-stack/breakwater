import test from 'node:test'
import assert from 'node:assert/strict'
import fs from 'node:fs'
import '../store.mjs'
import {swung} from '../doors.mjs'
import {pieces} from '../masters.mjs'
import {footprint} from '../maps.mjs'
import {inside} from '../areas.mjs'
const map=JSON.parse(fs.readFileSync('maps/British map.bwmap'))
test('station offices and cottage doors have space at the sill',()=>{
 for(const master of ['Police station','Fire station','Health centre','Thatched cottage']){
  const blocks=pieces({master})
  const doors=blocks.filter(b=>b.door&&b.s[1]>1.75&&Math.max(b.s[0],b.s[2])>=.44).map(b=>b.door.shut?b:swung(b))
  assert.ok(doors.length>1)
  for(const {p:[x,y,z]} of doors){
   const hit=blocks.find(({p,s,door})=>!door&&Math.abs(p[0]-x)<s[0]/2+.21&&Math.abs(p[1]-y)<s[1]/2+.62&&Math.abs(p[2]-z)<s[2]/2+.21)
   assert.ok(!hit,master+' '+[x,y,z]+' '+hit?.part)
  }
 }
})
test('hand placed objects keep out of buildings, except the pier under the pavilion',()=>{
 const boxes=map.buildings.map(b=>({...footprint(b),b})).sort((a,b)=>a.x0-b.x0)
 const objects=map.objects.slice().sort((a,b)=>a.x-b.x)
 let start=0
 for(const {x0,z0,x1,z1,b} of boxes){
  while(start<objects.length&&objects[start].x<=x0+1)start++
  for(let j=start;j<objects.length&&objects[j].x<x1-1;j++){
   const o=objects[j]
   if(o.z<=z0+1||o.z>=z1-1)continue
   assert.ok(b.master==='Pier pavilion'&&o.master==='Pier deck',o.id+' in '+b.id)
  }
 }
})
test('forecourt and growing plots stay within their boundaries',()=>{
 const plot=id=>map.areas.find(a=>a.id===id).pts
 for(const [area,ids] of [['a45289',[45291,45292,45293,45294,45295,45296,45297]],['a69020',[69021,69022,69023]]]){
  for(const id of ids){
   const o=map.objects.find(o=>o.id==='o'+id)
   assert.ok(inside(plot(area),o.x,o.z))
   assert.ok(!inside(plot(area==='a45289'?'a70602':'a73128'),o.x,o.z))
  }
 }
})

test('pavements follow both the bend and the crest of a hill',async()=>{
 const {newMap}=await import('../maps.mjs')
 const {addWay}=await import('../wayedit.mjs')
 const {layLand}=await import('../lay.mjs')
 const m=newMap('Hill')
 m.hills=[{x:0,z:0,rx:100,rz:90,h:4,flat:.2}]
 addWay(m,'Street',[{x:-140,z:0},{x:0,z:3},{x:140,z:0}])
 const land=layLand(m)
 let covered=0
 for(const [a,b] of land.walks){
  if(Math.max(Math.abs(a[0]),Math.abs(b[0]))>120)continue
  const v=land.look((a[0]+b[0])/2,(a[1]+b[1])/2)
  assert.ok(Math.abs(v.y-(a[2]+b[2])/2)<.12)
  assert.ok(v.d>1&&v.d<2)
  covered+=Math.abs(a[0]-b[0])
 }
 assert.ok(covered>380)
})

test('Abbots Lane pavement climbs smoothly onto the turning head',async()=>{
 const {network}=await import('../ways.mjs')
 const net=network(map)
 let y=net.look(-58,-2546).y
 for(let x=-57.5;x<=-53;x+=.5){
  const next=net.look(x,-2546).y
  assert.ok(Math.abs(next-y)<.18,'step at '+x)
  y=next
 }
})

test('hotel wardrobes and warehouse brick bands leave room beyond the sill',()=>{
 for(const spec of [{master:'Grand hotel'},{master:'Dock warehouse',own:{seed:4}},{master:'Dock warehouse',own:{seed:5}},{master:'Dock warehouse',own:{width:30,seed:9}}]){
  const blocks=pieces(spec)
  const doors=blocks.filter(o=>o.door&&o.s[1]>1.75).map(o=>o.door.shut?o:swung(o))
  assert.ok(doors.length)
  const obstacles=blocks.filter(o=>/Wardrobe|Structure/.test(o.part)&&!o.door)
  for(const {p:[x,y,z]} of doors){
   const hit=obstacles.find(o=>Math.abs(o.p[0]-x)<o.s[0]/2+.21&&Math.abs(o.p[1]-y)<o.s[1]/2+.62&&Math.abs(o.p[2]-z)<o.s[2]/2+1.01)
   assert.ok(!hit,spec.master+' '+[x,y,z]+' '+hit?.part)
  }
 }
})

test('Cable Green and its neighbouring garden stay clear of terrace plots',()=>{
 const area=id=>map.areas.find(a=>a.id==='a'+id)
 for(const id of [69024,69031]){
  const pts=area(id).pts
  for(const a of map.areas.filter(a=>a.plot&&a.use==='Gardens')){
   const xs=a.pts.map(p=>p.x),zs=a.pts.map(p=>p.z)
   assert.ok(Math.min(...xs)>=pts[1].x||Math.max(...xs)<=pts[0].x||
    Math.min(...zs)>=pts[2].z||Math.max(...zs)<=pts[0].z,a.id)
  }
 }
 for(const [id,objects] of [[69024,[69025,69026,69027,69028,69029,69030]],[69031,[69032,69033]],[73135,[73136,73137,73138]]]){
  for(const key of objects){
   const o=map.objects.find(o=>o.id==='o'+key)
   assert.ok(inside(area(id).pts,o.x,o.z),o.id)
  }
 }
})

test('Rope Store name board stands proud of its central brick pier',()=>{
 const parts=pieces({master:'Dock warehouse',own:{title:'Rope Store',width:30,seed:9}})
 const board=parts.find(o=>o.s[0]===12.6&&o.s[1]===.62)
 const pier=parts.find(o=>Math.abs(o.p[0])<.01&&o.s[0]===.42&&o.p[2]>0&&Math.abs(o.p[1]-board.p[1])<o.s[1]/2)
 const face=o=>o.p[2]+o.s[2]/2
 assert.ok(face(board)>face(pier))
})
