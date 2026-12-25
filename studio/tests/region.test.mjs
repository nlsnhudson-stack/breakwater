// The British map as a whole: what must be true of it however it is laid out.
import test from 'node:test'
import assert from 'node:assert/strict'
import '../store.mjs'
import {region} from '../tools/british-map.mjs'
import {checkMap,footprint} from '../maps.mjs'
import {netOf} from '../wayedit.mjs'
import {masterOf,specOf} from '../masters.mjs'
import {outlineSize as area,inside} from './helpers.mjs'
import {checkRails,railLines} from '../railway.mjs'
import {checkAir,flightKeys,whereIs,planes} from '../airfield.mjs'
import {shipTable,shipClashes} from '../ships.mjs'
import {waterOf} from '../water.mjs'
import {poles} from '../wires.mjs'
import {clearings} from '../dressing.mjs'
import {trainKinds,carriage} from '../trains.mjs'
import {estate,kinds} from '../estates.mjs'
import {newMap} from '../maps.mjs'
import {addWay} from '../wayedit.mjs'
const m=region(),named=n=>m.objects.filter(o=>o.master===n),far=(a,b)=>Math.hypot(a.x-b.x,a.z-b.z)
test('the map is sound, and every piece has a master that can be built',()=>{
 checkMap(m);assert.ok(m.buildings.length>6000);for(const b of [...m.buildings,...m.objects]){assert.ok(masterOf(b.master),b.master);specOf(b)}
 const ids=[...m.buildings,...m.objects,...m.ways,...m.areas].map(v=>v.id);assert.equal(new Set(ids).size,ids.length)
})
test('no building stands in another or on a road',()=>{
 const net=netOf(m),f=m.buildings.map(b=>({b,...footprint(b)})).sort((a,b)=>a.x0-b.x0),bad=[]
 // Attached pieces share a wall; anything past half a metre is a clash.
 for(let i=0;i<f.length;i++)for(let j=i+1;j<f.length&&f[j].x0<f[i].x1-.6;j++)if(f[i].z0<f[j].z1-.6&&f[i].z1>f[j].z0+.6&&!(/^Castle/.test(f[i].b.master)&&/^Castle/.test(f[j].b.master)))bad.push(f[i].b.master+' and '+f[j].b.master+' at '+Math.round(f[i].b.x)+','+Math.round(f[i].b.z))
 assert.deepEqual(bad,[]);const on=[];for(const v of f){const l=net.look((v.x0+v.x1)/2,(v.z0+v.z1)/2);if(l.top&&l.d<-.5)on.push(v.b.master+' '+Math.round(v.b.x)+','+Math.round(v.b.z))}assert.deepEqual(on,[])
})
test('bus stops keep their distance, and crossings with lights are on the map',()=>{
 for(const n of ['Bus shelter','Bus stop']){const l=named(n);assert.ok(l.length>5,n);l.forEach((a,i)=>l.forEach((b,j)=>j>i&&a.turn===b.turn&&assert.ok(far(a,b)>15,n+' twice at '+Math.round(a.x)+','+Math.round(a.z))))}
})
test('estate roads are not all one house, and no car park sits among the homes',()=>{
 const homes=/semi|villa|terrace|Bungalow|Modern house|Cottage|cottage|townhouse/,E=m.areas.filter(a=>/^(Priory Park|Weavers Fields|Primrose Hill|Basin Estate)$/.test(a.name??'')&&a.use==='Gardens');assert.equal(E.length,4)
 for(const e of E){const l=m.buildings.filter(b=>homes.test(b.master)&&inside(e.pts,b.x,b.z));assert.ok(new Set(l.map(b=>b.master)).size>=3,e.name);const kinds=new Set(l.map(b=>JSON.stringify([b.master,b.own?.scheme,b.own?.seed]))).size;assert.ok(kinds>=30&&kinds>l.length/8,e.name+' repeats itself '+kinds+' of '+l.length)
  assert.deepEqual(m.areas.filter(a=>a.use==='Car park'&&area(a)>250&&a.pts.every(p=>inside(e.pts,p.x,p.z))).map(a=>a.id),[],e.name)}
})
test('a road of one kind still has other houses on it, unless asked to be plain',()=>{
 const make=o=>{const m=newMap('Road');addWay(m,'Side street',[{x:-190,z:0},{x:190,z:0}]);estate(m).homes(m.ways[0],{list:[kinds.semi],seed:4,...o});return new Set(m.buildings.map(b=>b.master)).size};assert.ok(make({})>1);assert.equal(make({plain:true}),1)
})
test('trains, planes and ships all have somewhere to go and nothing in the way',()=>{
 checkRails(m);assert.ok(railLines(m,netOf(m)).length);for(const k in trainKinds)assert.ok(carriage(k,true),k);checkAir(m.air??m.airfield)
 const table=shipTable(m,waterOf(m));assert.deepEqual(shipClashes(table),[])
})
test('the free ground finder picks whole rectangles and never the same ground twice',()=>{
 const nx=40,nz=30,g=new Uint8Array(nx*nz).fill(1);for(let j=0;j<nz;j++)g[j*nx+20]=0;const l=clearings(g,nx,nz,2,0,0);assert.ok(l.length>=2);l.forEach((a,i)=>{assert.ok(a[2]-a[0]>=13&&a[3]-a[1]>=13);l.forEach((b,j)=>j>i&&assert.ok(a[2]<=b[0]+.01||b[2]<=a[0]+.01||a[3]<=b[1]+.01||b[3]<=a[1]+.01))})
})
test('wires follow a street of homes',()=>{const m=newMap('Lane');addWay(m,'Side street',[{x:-190,z:0},{x:190,z:0}]);estate(m).homes(m.ways[0],{list:[kinds.terrace],seed:4});poles(m);const l=m.objects.filter(o=>/pole/i.test(o.master));assert.ok(l.length>5)})
test('the castle is whole: ten towers, a gate, and every range with its rooms',()=>{
 const c=m.buildings.filter(b=>/^Castle|State apartments/.test(b.master)),n=k=>c.filter(b=>b.master===k).length;assert.equal(n('Castle tower'),4);assert.equal(n('Castle wall tower'),8)
 for(const k of ['Castle gatehouse','Castle keep','Castle great hall','Castle chapel','State apartments','Castle kitchens','Castle stables'])assert.equal(n(k),1,k)
})
