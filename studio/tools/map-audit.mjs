import fs from 'node:fs'
import '../store.mjs'
import {footprint,checkMap,widthOf} from '../maps.mjs'
import {inside,size} from '../areas.mjs'
import {pieces,specOf} from '../masters.mjs'
import {turnBlock} from '../doors.mjs'
import {netOf} from '../wayedit.mjs'
const m=JSON.parse(fs.readFileSync('maps/British map.bwmap'))
checkMap(m)
const net=netOf(m),objects=new Map(),seen=new Map(),duplicate=[],entrances=[],doorHits=[],bare=[],overlap=[],road=[],embedded=[]
const key=(x,z)=>Math.floor(x/32)+','+Math.floor(z/32)
for(const o of m.objects){
 const k=key(o.x,o.z),id=[o.master,o.x,o.z,o.turn,o.y].join('|')
 if(!objects.has(k))objects.set(k,[])
 objects.get(k).push(o)
 if(seen.has(id))duplicate.push([seen.get(id),o.id,id])
 seen.set(id,o.id)
}
function* nearby(x,z,r,t){
 for(let i=Math.floor(x/32);i<=r/32;i++)for(let j=Math.floor(z/32);j<=t/32;j++)
 for(const o of objects.get(i+','+j)??[])if(o.x>=x&&o.x<=r&&o.z>=z&&o.z<=t)yield o
}
// Keep gaps between individual seats, bins and posts. Test only the
// nominal front door. A building may have offset or multiple doors.
const shapes=new Map()
function blocks(o){
 const k=JSON.stringify([o.master,o.own,o.turn])
 if(!shapes.has(k))shapes.set(k,pieces(o).map(b=>turnBlock(b,o.turn)).filter(({p,s})=>p[1]+s[1]/2>.24&&p[1]-s[1]/2<1.85))
 return shapes.get(k)
}
const boxes=m.buildings.map(b=>({...footprint(b),b})).sort((a,b)=>a.x0-b.x0)
for(const [i,{x0,z0,x1,z1,b}] of boxes.entries()){
 const label=[b.id,b.master,b.x,b.z]
 for(let j=i+1;j<boxes.length&&boxes[j].x0<x1-.6;j++){
 const a=boxes[j]
 if(a.z0<z1-.6&&a.z1>z0+.6&&!(a.b.master.startsWith('Castle')&&b.master.startsWith('Castle')))overlap.push([...label,a.b.id,a.b.master])
 }
 const l=net.look((x0+x1)/2,(z0+z1)/2)
 if(l.top&&l.d<-.5)road.push(label)
 for(const o of nearby(x0+1,z0+1,x1-1,z1-1))embedded.push([...label,o.id,o.master,o.x,o.z])
 const door=specOf(b).door,offset=(widthOf(b)/2-1.256)*(door==="Left"?-1:door==="Right"?1:0)
 const [u,v]=[[0,1],[1,0],[0,-1],[-1,0]][b.turn],x=b.x+offset*v-u*(b.setback??0),z=b.z-offset*u-v*(b.setback??0)
 for(const o of nearby(x-5,z-5,x+5,z+5)){
 if(blocks(o).some(({p,s})=>Math.abs(o.x+p[0]-x-u)<s[0]/2+.25&&Math.abs(o.z+p[2]-z-v)<s[2]/2+.25)){
  entrances.push([...label,o.id,o.master])
  for(const leaf of pieces(b)){
   if(!leaf.door||leaf.p[2]<-1||leaf.s[1]<1.8||leaf.p[1]>1.5)continue
   const X=x+v*(leaf.p[0]-offset),Z=z-u*(leaf.p[0]-offset)
   for(let j=0;j<=6;j++){
    const d=j*.25
    if(blocks(o).some(({p,s})=>Math.abs(o.x+p[0]-X-u*d)<s[0]/2+.21&&Math.abs(o.z+p[2]-Z-v*d)<s[2]/2+.21)){
     doorHits.push([...label,o.id,o.master,X,Z,d])
     break
    }
   }
  }
 }
 }
}
for(const a of m.areas){
 if(!['Square','Park','Yard','Gardens','Churchyard'].includes(a.use)||size(a)<450)continue
 const X=a.pts.map(p=>p.x),Z=a.pts.map(p=>p.z),x=Math.min(...X),z=Math.min(...Z),r=Math.max(...X),t=Math.max(...Z)
 let count=0
 for(const o of nearby(x,z,r,t))if(inside(a.pts,o.x,o.z))count++
 if(count<=2&&!boxes.some(b=>b.x0<r&&b.x1>x&&b.z0<t&&b.z1>z&&inside(a.pts,(b.x0+b.x1)/2,(b.z0+b.z1)/2)))bare.push([a.id,a.use,a.name,Math.round(size(a)),count,Math.round((x+r)/2),Math.round((z+t)/2)])
}
bare.sort((a,b)=>b[3]-a[3])
const result={overlap,road,duplicate,embedded,entrances,doorHits,bare}
for(const [k,v] of Object.entries(result))console.log(k,v.length,JSON.stringify(v.slice(0,4)))
fs.writeFileSync('native/work/map-audit.json',JSON.stringify(result,null,2))
