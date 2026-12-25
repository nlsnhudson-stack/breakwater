import test from 'node:test'
import assert from 'node:assert/strict'
import {designs,shipData} from '../shipdesigns.mjs'
import {ships,shipTable,shipClashes} from '../ships.mjs'
import {waterOf} from '../water.mjs'
import * as coast from '../tools/coast.mjs'
import {layLand} from '../lay.mjs'
import {newMap} from '../maps.mjs'

// The numbers at the front of a ship's data, in the order shipyard.mjs puts them.
const read=k=>{const d=shipData(k).data,u=i=>d.readUInt32LE(4*i),f=i=>d.readFloatLE(4*i),posts=u(11)>>>12,n=['plates','chunks','solids','rooms','storeys','doors','leaves','wells'].map((k,i)=>[k,u(3+i)])
 return {data:d,...Object.fromEntries(n),flights:u(11)&4095,posts,name:d.toString('latin1',48,72).split('\0')[0],walls:u(18),engines:u(21),tonnes:f(22),ahead:f(23),thrust:f(25),draft:f(28),half:f(29),beam:f(30),deck:f(33)}}
const volume=d=>1.025*d.half*2*d.beam*2*d.draft

test('every ship on offer is drawn whole and fits what the engine can hold',()=>{
 for(const k of Object.keys(designs)){const d=read(k);assert.equal(d.data.readUInt32LE(0),0x50494853,k);assert.equal(d.data.readUInt32LE(8),d.data.length,k)
  assert.ok(d.plates>500&&d.plates<400000,k);assert.ok(d.rooms>1&&d.rooms<=1000&&d.doors<=1400&&d.leaves<=1500&&d.flights<=120&&d.posts<=6000,k);assert.ok(d.name.length>3,k)
  assert.ok(ships[k]?.drawn,k);assert.ok(ships[k].long>=d.half*2&&ships[k].draft>=d.draft,k+' is as large as the map thinks')}
})
test('a ship weighs what it would and has the engine to move it',()=>{
 for(const k of Object.keys(designs)){const d=read(k),v=volume(d);assert.ok(d.tonnes>v*.2&&d.tonnes<v*1.05,k+' '+d.tonnes+' of '+v);assert.ok(d.thrust/d.tonnes>.04&&d.thrust/d.tonnes<8,k+' '+d.thrust/d.tonnes)}
})
test('a ship has people aboard, and ways up for them',()=>{
 for(const k of Object.keys(designs)){const d=read(k);assert.ok(d.posts>0,k);if(d.half>12)assert.ok(d.flights>1,k)}
 assert.ok(read('Grand liner').rooms>180);assert.ok(read('Container ship').rooms>60)
})
test('every hull has six holds, three a side, and knows which its engines are in',()=>{
 for(const k of Object.keys(designs)){const d=read(k);assert.equal(d.walls,2,k);assert.ok(d.engines>0&&d.engines<64,k)}
})
test('level ground is laid in few pieces, with no gaps and no overlaps',()=>{
 const m=newMap('Ground');m.ways=[{id:'r1',kind:'Side street',pts:[{x:-90,z:-60},{x:20,z:14},{x:95,z:70}]}];m.next=2
 const {chunks}=layLand(m),list=[...(chunks.values?.()??chunks)],on=new Map();let n=0
 for(const c of list)for(const b of c.blocks)if(b.land&&b.mat===1&&!b.pose&&b.s[1]===.9){n++;const x0=c.x+b.p[0]-b.s[0]/2,z0=c.z+b.p[2]-b.s[2]/2
  assert.ok(b.s[0]<=24&&b.s[2]<=24);for(let x=x0+.375;x<x0+b.s[0];x+=.75)for(let z=z0+.375;z<z0+b.s[2];z+=.75){const k=x.toFixed(3)+','+z.toFixed(3);assert.ok(!on.has(k),'laid twice at '+k);on.set(k,1)}}
 assert.ok(on.size>10000&&n<1500,n+' pieces for '+on.size)
 // Well clear of the road, every square is covered.
 for(let x=-39;x<-15;x+=.75)for(let z=9;z<24;z+=.75)assert.ok(on.has((x+.375).toFixed(3)+','+(z+.375).toFixed(3)),x+','+z)
})
test('no two ships on the map can ever sail into each other',()=>{
 const m=newMap('Sea');coast.water(m);coast.ships(m);const t=shipTable(m,waterOf(m));assert.ok(t.ships.length>30);assert.deepEqual(shipClashes(t),[])
 // The check itself notices two that share one place, and two whose ways cross.
 const n=newMap('Sea');coast.water(n);for(const [i,z] of [[0,3000],[1,3000],[2,3200]].entries())n.ships=[...(n.ships??[]),{id:'s'+i,kind:'Trawler',pts:[{x:0,z:z[1]},{x:900,z:i===2?2900:z[1]}]}]
 assert.equal(shipClashes(shipTable(n,waterOf(n))).length,3)
})
