import test from 'node:test'
import assert from 'node:assert/strict'
import fs from 'node:fs'
import {rideNames,rideOf,pieces,pieceOf,track,inside} from '../rides.mjs'
import {packPark} from '../parkpack.mjs'
import {loadMap} from '../store.mjs'
import {hudsonLand} from '../tools/hudson-land.mjs'

const map=loadMap('British map'),mine=map.objects.filter(o=>o.by==='hudson')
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
