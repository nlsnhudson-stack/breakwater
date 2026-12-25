// Wires overhead. Telegraph poles go down one side of a straight street, and
// lines of pylons cross the open country. Each carries its own wires to the
// next one, so a pole that comes down brings them with it.
//   poles(map)                       run it after the streets are dressed
//   pylons(map,{along,at,from,to})   a line of pylons, 'x' or 'z'
import {netOf} from './wayedit.mjs'
import {along} from './ways.mjs'
import {areaIndex} from './areas.mjs'
import {footprint} from './maps.mjs'
import {roomOf} from './dressing.mjs'
const homes=/terrace|semi|villa|Cottage|cottage|Bungalow|Modern house|Farmhouse/,round=(v,q)=>+(Math.round(v/q)*q).toFixed(2)
const add=(map,master,x,z,turn,own)=>map.objects.push({id:'o'+map.next++,master,x:+x.toFixed(2),z:+z.toFixed(2),turn,own})
export function poles(map,{step=30}={}){
 const net=netOf(map),cell=40,near=new Map(),key=(x,z)=>Math.floor(x/cell)+','+Math.floor(z/cell),things=new Map(),n0=map.objects.length
 for(const b of map.buildings){const k=key(b.x,b.z);if(!near.has(k))near.set(k,[]);near.get(k).push(b)}
 for(const o of map.objects){if(o.y!==undefined)continue;const k=key(o.x,o.z);if(!things.has(k))things.set(k,[]);things.get(k).push(o)}
 const round9=(m,x,z)=>{const out=[],i=Math.floor(x/cell),j=Math.floor(z/cell);for(let a=-1;a<2;a++)for(let b=-1;b<2;b++)out.push(...(m.get((i+a)+','+(j+b))??[]));return out}
 const clear=(x,z)=>!round9(things,x,z).some(o=>{const r=roomOf(o.master,o.own,o.turn);return x>o.x+r[0]-.35&&x<o.x+r[2]+.35&&z>o.z+r[1]-.35&&z<o.z+r[3]+.35})&&!round9(near,x,z).some(b=>{const f=footprint(b);return x>f.x0-1&&x<f.x1+1&&z>f.z0-1&&z<f.z1+1})
 let lines=0
 for(const r of net.roads){
  if(r.w.closed||r.t.side!=='pavement'||!['Street','Side street'].includes(r.w.type)||r.length<70)continue
  // Straight runs that lie square to the map, away from bridges.
  const side=r.n%2?1:-1,off=side*(r.t.half+.62),runs=[];let run
  for(let s=4;s<r.length-4;s+=2){const p=along(r,s,off),flat=Math.abs(p.tx)>.9995?'x':Math.abs(p.tz)>.9995?'z':null,ok=flat&&!r.decks.some(([a,b])=>s>a-6&&s<b+6)&&!r.nodes.some(v=>!v.n.plain&&Math.abs(v.s-s)<11);if(ok&&run?.flat===flat)run.b=s;else{run=ok?{flat,a:s,b:s}:null;if(run)runs.push(run)}}
  for(const {flat,a,b} of runs){if(b-a<55)continue
   let n=0,m=0;for(let s=a;s<b;s+=8){const p=along(r,s,side*(r.t.half+r.t.band+4));m++;if(round9(near,p.x,p.z).some(b=>homes.test(b.master)&&Math.hypot(b.x-p.x,b.z-p.z)<13))n++}
   if(n<m*.55)continue
   const count=Math.max(2,Math.round((b-a)/step)),at=[];for(let i=0;i<=count;i++){let s=a+(b-a)*i/count,hit=null;for(const d of [0,1,-1,2,-2,3,-3,4,-4,5,-5]){const p=along(r,Math.min(b,Math.max(a,s+d)),off);if(clear(p.x,p.z)){hit=p;break}}if(hit)at.push(hit)}
   if(at.length<2)continue;lines++
   const f=at[1][flat]>at[0][flat];if(!f)at.reverse()
   at.forEach((p,i)=>{const q=at[i+1],span=q?Math.min(45,round(q[flat]-p[flat],.5)):0;add(map,'Telegraph pole',p.x,p.z,flat==='x'?1:0,{span,rise:q?round(net.ground(q.x,q.z)-net.ground(p.x,p.z),.1):0})})
  }}
 return {lines,poles:map.objects.length-n0}
}
export function pylons(map,{along:axis,at,from,to,step=130}){
 const net=netOf(map),land=areaIndex(map),spots=[],other=axis==='x'?'z':'x',P=v=>axis==='x'?[v,at]:[at,v]
 const free=v=>{const [x,z]=P(v),use=land.at(x,z)?.a.use;return !net.near(x,z,30).some(o=>o.d<9)&&(!net.water||net.water.dry(x,z,7,0))&&!/Wood|wood|Yard|Runway|Apron/.test(use??'')&&!map.buildings.some(b=>{const f=footprint(b);return x>f.x0-9&&x<f.x1+9&&z>f.z0-9&&z<f.z1+9})}
 for(let v=from;v<=to;){let hit;for(let d=0;d<=45&&hit===undefined;d+=5)for(const e of [v-d,v+d])if(free(e)&&(!spots.length||e-spots.at(-1)>60&&(e-spots.at(-1)<=180||v-spots.at(-1)>180))){hit=e;break}if(hit===undefined){v+=20;continue}spots.push(hit);v=hit+step}
 const y=v=>net.ground(...P(v));spots.forEach((v,i)=>{const n=spots[i+1],ok=n!==undefined&&n-v<=180,[x,z]=P(v);map.objects=map.objects.filter(o=>o.y!==undefined||Math.abs(o.x-x)>6||Math.abs(o.z-z)>6);add(map,'Electricity pylon',x,z,axis==='x'?1:0,{span:ok?n-v:0,rise:ok?round(y(n)-y(v),.5):0})})
 return spots.length
}
// How many buildings a line of pylons would pass over.
export const under=(map,axis,at,from,to)=>map.buildings.filter(b=>{const f=footprint(b),a=axis==='x'?[f.z0,f.z1,f.x0,f.x1]:[f.x0,f.x1,f.z0,f.z1];return at>a[0]-16&&at<a[1]+16&&a[3]>from&&a[2]<to}).length
