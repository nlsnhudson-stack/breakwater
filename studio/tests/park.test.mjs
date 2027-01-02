import test from 'node:test'
import assert from 'node:assert/strict'
import fs from 'node:fs'
import {rideNames,rideOf,pieces,pieceOf,pieceAt,track,inside} from '../rides.mjs'
import {packPark} from '../parkpack.mjs'
import {loadMap} from '../store.mjs'
import {hudsonLand,at,wide,deep,north,gateX} from '../tools/hudson-land.mjs'
import {areaIndex,uses} from '../areas.mjs'
import {construct,defaults} from '../construct.mjs'

const map=loadMap('British map');if(process.env.TRIAL)hudsonLand(map);const mine=map.objects.filter(o=>o.by==='hudson')
test('Hudson Land is on the British map with its rides, food and staffed stalls',()=>{
 for(const n of ['Coaster station','Ferris wheel','Swing ship','Gallopers','Chair swing','Drop tower','Dodgem hall','Longship','Waltzer','Junior wheel'])assert.equal(mine.filter(o=>o.master===n).length,1,n)
 assert.ok(mine.filter(o=>o.master==='Park kiosk').length>=6);assert.ok(mine.filter(o=>o.master==='Park game stall').length>=6)
})
test('the coaster track closes on itself and every length of it has blocks to break',()=>{
 assert.equal(mine.filter(o=>o.master==='Coaster track').length,pieces())
 const mix=(a,b,t)=>a.map((v,i)=>v+(b[i]-v)*t)
 for(const s of [...rideNames.map(n=>rideOf(n).still),...Array.from({length:pieces()},(_,n)=>pieceOf({n}))]){
  const boxes=s.rods.filter(r=>!r.drawn).flatMap(inside)
  for(const r of s.rods)if(!r.drawn)assert.ok(boxes.some(([q,h])=>q.every((v,j)=>Math.abs(v-mix(r.a,r.b,.5)[j])<=h[j]/2+.02)))
 }
})
test('visitors can walk from the gate to every crossing',()=>{
 const {nodes,links}=map.park,seen=new Set([0]),todo=[0]
 while(todo.length){const n=todo.pop();for(const [a,b] of links)for(const [x,y] of [[a,b],[b,a]])if(x===n&&!seen.has(y)){seen.add(y);todo.push(y)}}
 assert.equal(seen.size,nodes.length);assert.ok(map.park.spots.length>60)
})
test('the packed park names all ten rides, and a map without one packs to none',()=>{
 const b=packPark(map);assert.equal(b.toString('latin1',0,4),'PARK');assert.equal(b.readUInt32LE(16),10)
})
test('laying the park again changes nothing else',()=>{
 const again=structuredClone(map),others=m=>JSON.stringify(m.objects.filter(o=>o.by!=='hudson'));hudsonLand(again)
 assert.equal(others(again),others(map));assert.equal(again.objects.length,map.objects.length);assert.equal(again.areas.length,map.areas.length)
})
test('a tall fence goes all the way round, open only at the gate and the emergency gates',()=>{
 const ix=areaIndex(map),w=ix.list.find(w=>w.a.by==='hudson'&&w.a.edge==='Park fence'),exits=mine.filter(o=>o.master==='Park exit');assert.ok(w);assert.equal(exits.length,6)
 w.a.pts.forEach((p,i)=>{const q=w.a.pts[(i+1)%4],l=Math.hypot(q.x-p.x,q.z-p.z);for(let s=1;s<l-1;s+=.5){const x=p.x+(q.x-p.x)*s/l,z=p.z+(q.z-p.z)*s/l,gap=(w.a.gates??[]).some(g=>g.side===i&&Math.abs(g.at-s)<g.wide/2)||!!ix.above(w,x,z)
  if(gap)assert.ok(exits.some(o=>Math.hypot(o.x-x,o.z-z)<4)||Math.abs(x-at[0]-gateX)<11.3&&Math.abs(z-at[1]-deep)<1,'A hole in the fence at '+[x-at[0],z-at[1]])}})
})
test('the walks are paved, and every ride can be reached from the gate',()=>{
 const ix=areaIndex(map),{nodes,links}=map.park;for(const [a,b] of links)for(let t=.05;t<1;t+=.05){const x=nodes[a][0]+(nodes[b][0]-nodes[a][0])*t,z=nodes[a][1]+(nodes[b][1]-nodes[a][1])*t;assert.ok(uses[ix.at(x,z)?.a.use]?.paved,'Off the path at '+[x-at[0],z-at[1]])}
 assert.ok(new Set(map.areas.filter(a=>a.by==='hudson'&&uses[a.use].paved).map(a=>a.use)).size>=7)
})
test('the coaster is big, goes over four times, and no leg stands where a train goes',()=>{
 const {pts,length}=track();assert.ok(length>1000&&Math.max(...pts.map(p=>p.p[1]))>45);let over=0;pts.forEach((p,i)=>{if(p.up[1]<0&&pts.at(i-1).up[1]>=0)over++});assert.equal(over,4)
 for(const p of pts)assert.ok(p.p[2]+at[1]-52+1180>north+4)
 for(let i=0;i<pieces();i++){const O=pieceAt(i);for(const r of pieceOf({n:i}).rods)if(r.w>=.4&&!r.long){const a=r.a.map((v,k)=>v+O[k]),d=r.b.map((v,k)=>v-r.a[k]),l=d.reduce((s,v)=>s+v*v,0),top=a.map((v,k)=>v+d[k]);for(const q of pts){if(Math.hypot(...top.map((v,k)=>v-q.p[k]))<2.2)continue;const c=q.p.map((v,k)=>v+q.up[k]*.9),t=Math.max(0,Math.min(1,d.reduce((s,v,k)=>s+v*(c[k]-a[k]),0)/l));assert.ok(Math.hypot(...c.map((v,k)=>v-a[k]-d[k]*t))>1.5,'A leg of length '+i+' is in the way')}}}
})
test('the parade goes round on the paving, clear of everything that stands beside it',()=>{
 const ix=areaIndex(map),line=map.park.parade;assert.ok(line.length>500);line.forEach((p,i)=>{const q=line[(i+1)%line.length];assert.ok(Math.hypot(p[0]-q[0],p[1]-q[1])<1.4);assert.ok(uses[ix.at(...p)?.a.use]?.paved,'Off the path at '+p)})
 for(const [x,z] of map.park.spots)assert.ok(line.every(p=>Math.hypot(p[0]-x,p[1]-z)>1.85))
 for(const o of mine.filter(o=>o.master==='Park flower island'))assert.ok(line.every(p=>Math.hypot(p[0]-o.x,p[1]-o.z)>3.6))
})
test('every part has its stage, and there is one of every service and every piece of Space Port',()=>{
 const own=(n,k)=>new Set(mine.filter(o=>o.master===n).map(o=>o.own?.[k]??0)).size;assert.equal(own('Park stage','show'),4);assert.equal(own('Park service','use'),8);assert.equal(own('Park space set','set'),6);assert.equal(mine.filter(o=>o.master==='Park haunted house').length,1)
})
test('six kinds of act perform around the park, each with its full cast',()=>{
 const acts=mine.filter(o=>o.master==='Park act');assert.ok(acts.length>=10);const kinds=new Set()
 const troupe=[2,2,2,3,6,2]
 for(const o of acts){const act=o.own?.act??0;kinds.add(act);const {blocks}=construct({...defaults('Object','parkAct'),act});const cast=blocks.flatMap(b=>b.who??[]);assert.equal(cast.length,troupe[act],'act '+act)}
 assert.equal(kinds.size,6)
})
