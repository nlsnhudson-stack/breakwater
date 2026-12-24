import test from 'node:test'
import assert from 'node:assert/strict'
import fs from 'node:fs'
import os from 'node:os'
import path from 'node:path'
import {loadMap} from '../store.mjs'
import * as M from '../maps.mjs'
import {packMap} from '../mappack.mjs'
import {masterOf} from '../masters.mjs'
import {roadPieces,tile} from '../roads.mjs'
import {fleet,openFleet,packFleet,placeVehicles} from '../fleet.mjs'

const line=(a,b)=>Array.from({length:b-a+1},(_,i)=>a+i)
const cross=()=>{const m=M.newMap('Test');M.drawRoad(m,line(-3,3).map(i=>[i,0]));M.drawRoad(m,line(-3,3).map(i=>[0,i]));return m}

test('drawn roads join into the right pieces',()=>{
 const m=cross();assert.equal(Object.keys(m.roads).length,13)
 const at=(i,j)=>M.pieceAt(m.roads[i+','+j]).piece
 assert.equal(at(0,0),'Crossroads');assert.equal(at(1,0),'Straight');assert.equal(at(3,0),'Dead end')
 M.eraseRoad(m,0,1);assert.equal(at(0,0),'T junction')
 const b=M.newMap('Bend');M.drawRoad(b,[[0,0],[1,0],[1,1]]);assert.equal(M.pieceAt(b.roads['1,0']).piece,'Bend')
 assert.throws(()=>M.drawRoad(m,[[M.mapLimits.span+1,0]]),/edge of the map/)
})
test('every road piece has a master, and the master is a road',()=>{
 for(const p of Object.keys(M.pieceMasters))assert.equal(masterOf(M.pieceMasters[p])?.spec.kind,'Road',p)
 assert.equal(Object.keys(M.pieceMasters).length,7);assert.ok(roadPieces);assert.equal(tile,17)
})
test('lanes meet end to end and lead somewhere',()=>{
 const m=cross(),{lanes}=M.lanes(m);assert.ok(lanes.length>=20);let joins=0
 for(const l of lanes){
  assert.ok(l.length>.5);assert.ok(l.points.every(p=>p.every(Number.isFinite)))
  assert.ok(l.next.length,'every lane leads on')
  for(const n of l.next){joins++;const a=l.points.at(-1),b=n.points[0];assert.ok(Math.hypot(a[0]-b[0],a[1]-b[1])<.02,'lanes meet')}
 }
 assert.ok(joins>=lanes.length)
})
test('buildings face the road and never overlap',()=>{
 const m=cross();M.fillPlots(m,[M.varied('Victorian terrace'),M.varied('Shop parade')],{seed:3});assert.ok(m.buildings.length>15)
 const boxes=m.buildings.map(b=>M.footprint(b))
 const same=M.newMap('Same');Object.assign(same,cross());M.fillPlots(same,[M.varied('Victorian terrace'),M.varied('Shop parade')],{seed:3})
 assert.deepEqual(same.buildings,m.buildings,'the same seed fills the same way')
 assert.equal(new Set(m.buildings.map(b=>b.id)).size,m.buildings.length);for(let i=0;i<boxes.length;i++)for(let j=0;j<i;j++){const [a,b]=[boxes[i],boxes[j]];assert.ok(Math.min(a.x1,b.x1)-Math.max(a.x0,b.x0)<.05||Math.min(a.z1,b.z1)-Math.max(a.z0,b.z0)<.05,'no overlap')}
 assert.ok(Number.isFinite(boxes[0].x0+boxes[0].z1))
 M.checkMap(m)
})
test('a map packs each different thing once, with sizes that agree',()=>{
 const m=loadMap('First crossroads'),{data,report}=packMap(m)
 assert.equal(data.readUInt32LE(0),0x31575742);assert.equal(data.readUInt32LE(8),report.rows);assert.equal(data.readUInt32LE(12),report.different)
 assert.equal(report.buildings,m.buildings.length);assert.ok(report.stored<report.rows*.8,'copies are not stored again')
 let rows=0,parts=[];for(let i=0;i<report.different;i++)parts.push(data.readUInt32LE(104+20*i))
 for(let i=0;i<report.places;i++)rows+=parts[data.readUInt32LE(104+20*report.different+20*i)]
 assert.equal(rows,report.rows);assert.ok(packMap(m).data.equals(data),'packing is repeatable')
})
test('a damaged map is refused',()=>{
 const m=cross();m.buildings.push({id:'b1',master:'No such master',x:0,z:0,turn:0});assert.throws(()=>packMap(m))
 assert.throws(()=>M.checkMap({...cross(),kind:'other'}))
 assert.throws(()=>M.addCar(cross(),0,200,200),/side of a straight road/)
})
test('there is one of each map vehicle and it survives being opened',()=>{
 const list=fleet.filter(f=>f.map);assert.equal(list.length,28);assert.deepEqual(list.map(f=>f.label),M.vehicles)
 fleet.forEach((f,i)=>assert.equal(f.slot,i))
 for(const f of list){const d=openFleet(f.slot,true);assert.equal(d.name,f.label);assert.ok(packFleet(d).out.equals(fs.readFileSync('assets/'+f.file+'.dat')),f.label)}
})
test('a changed vehicle is handed to the engine and an unchanged one is not',()=>{
 const dir=fs.mkdtempSync(path.join(os.tmpdir(),'bw-')),f=i=>dir+'/map-vehicle-'+i+'.dat'
 fs.writeFileSync(f(3),'old');placeVehicles(dir,[8]);assert.ok(fs.existsSync(f(8)));assert.ok(!fs.existsSync(f(3)))
 assert.equal(fs.statSync(f(8)).size%60,0);fs.rmSync(dir,{recursive:true})
})
test('the test drive street works for every vehicle',()=>{
 for(let d=0;d<28;d++){const m=M.testDrive(d);assert.equal(m.cars[0].design,d);M.checkMap(m)}
 packMap(M.testDrive(8))
})
