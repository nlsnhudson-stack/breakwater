import test from 'node:test'
import assert from 'node:assert/strict'
import {validate,encode,anchors,matches} from '../routines.mjs'
import {staffing,destination} from '../routine-panel.mjs'
import '../store.mjs'
import {pieces} from '../masters.mjs'

const p={id:29,home:1,work:2,stop:3,start:8,end:17,lunch:12}
const posts=[{id:1,pose:'sit',owner:70000,x:0,y:24,z:1},{id:2,desk:true,owner:70001,x:6,y:240,z:7},{id:3,pose:'sit',owner:70001,x:6,y:240,z:7}]
const map={rows:10,count:2,byId:new Map(posts.map(a=>[a.id,a]))}
const plan={peak:68,people:[p]}
test('same identity can occupy just one place each hour',()=>{
 assert.deepEqual([7,8,12,13,17].map(h=>destination(p,h)),[1,2,3,2,1])
 assert.deepEqual([7,8,12,13,17].map(h=>staffing({posts},plan,h)[0].working),[0,1,0,1,0])
 const bytes=encode(plan,map)
 assert.deepEqual(Array.from({length:bytes.length/4},(_,i)=>bytes.readUInt32LE(i*4)),[0x31544653,10,2,68,1,29,1,2,3,8,17,12])
 for(const x of [{work:1},{stop:1},{lunch:16},{start:12},{id:0}]){
  assert.throws(()=>validate({...plan,people:[{...p,...x}]},map))
 }
 assert.throws(()=>validate({...plan,people:[p,{...p,id:2}]},map))
})
test('a repack may change other buildings but never move a resident to a stranger’s house',()=>{
 const sites=new Map([[70000,{x:10,z:12}],[70001,{x:25,z:38}]])
 const before={...map,buildings:sites}
 const saved={...plan,count:2,anchors:anchors(plan,before)}
 assert.ok(matches(saved,{...before,rows:900}))
 assert.equal(matches(saved,{...before,count:1}),false)
 const moved=new Map(sites);moved.set(70000,{x:12,z:10})
 assert.equal(matches(saved,{...before,buildings:moved}),false)
})
test('glass tower seats face desks and both guards stand outside the lanes',()=>{
 const rows=pieces({master:'Glass tower',own:{width:38,seed:1,floors:8}})
 const jobs=rows.flatMap(b=>(b.who??[]).map(([pose,x,y,z,dx,dz,wear])=>({pose,x:x+b.p[0],y:y+b.p[1],z:z+b.p[2],dx,dz,wear})))
 const guards=jobs.filter(a=>a.wear==='guard')
 assert.equal(guards.length,2)
 assert.ok(guards.every(a=>Math.abs(a.x)>3.4&&a.dz>0))
 const desks=jobs.filter(a=>a.pose==='type'&&a.wear==='smart')
 assert.ok(new Set(desks.map(a=>a.y)).size>=6)
 // Each kind of office has its own desk: its top is within reach in front, a little above the seat.
 const top=(a,b)=>{const x=a.x+.6*a.dx-b.p[0],z=a.z+.6*a.dz-b.p[2],h=b.p[1]+b.s[1]/2-a.y;return Math.abs(x)<b.s[0]/2+.1&&Math.abs(z)<b.s[2]/2+.1&&b.s[1]<.12&&h>.12&&h<.62}
 for(const a of desks)assert.ok(rows.some(b=>top(a,b)),`no desk in front of ${a.x.toFixed(2)} ${a.y.toFixed(2)} ${a.z.toFixed(2)}`)
 assert.ok(jobs.some(a=>a.pose==='wait'&&a.wear==='smart'&&a.y>3))
})
