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
// ---- Weight, power, wheels and vehicles of your own.
const V=await import('../vehicles.mjs'),{transact}=await import('../model.mjs')
const F=await import('../fleet.mjs')
const drive=(d,set)=>transact(d,[{op:'drive',set}]).doc
const record=(d,i)=>{const b=V.driveRecord(d,openFleet(d.slot,true),i),f=[...Array(20).keys()].map(k=>b.readFloatLE(48+4*k));return {model:b.readInt32LE(0),base:b.readInt32LE(4),flags:b.readUInt32LE(8),mass:f[0],pull:f[1],grip:f[2],top:f[3],strength:f[4],l:f[7],w:f[8],roof:f[9],belt:f[10],front:f[11],rear:f[12],track:f[13],r:f[14],rb:f[15]}}
test('Studio and the engine agree on every built-in vehicle',()=>{
 const src=fs.readFileSync('native/mersey_cars.inc','utf8'),rows=[...src.matchAll(/^ \{"[^"]+",\{\d+,0x[0-9a-f]+,([^}]+)\},([^}]+)\}/gm)].map(r=>(r[1]+','+r[2]).split(',').map(parseFloat).slice(0,19))
 assert.deepEqual(rows,V.builtIn)
 for(let i=0;i<28;i++){const d=openFleet(20+i,true),r=record(d),k=V.builtIn[i],near=(a,b)=>assert.ok(Math.abs(a-b)<1e-3*Math.max(1,b),d.name+' '+a+' '+b)
  near(r.mass,k[13]);near(r.pull,k[16]);near(r.top,k[18]);near(r.l,k[0]);near(r.w,k[1]);near(r.roof,k[2]);near(r.belt,k[3]);near(r.front,k[4]);near(r.rear,k[5]);near(r.track,k[6]);near(r.r,k[7])}
})
test('the wheels Studio moves are where the engine turns them',()=>{
 for(let i=0;i<28;i++){const d=openFleet(20+i,true),raw=packFleet(d).out
  for(let n=0;n<d.blocks.length;n++)if(d.blocks[n].zone>=20)V.wheelHub(d,d.blocks[n].zone).forEach((v,k)=>assert.ok(Math.abs(v-raw.readFloatLE(60*n+24+4*k))<1e-3,d.name+' wheel '+k))}
})
test('weight, power and wheels change together and can be undone',()=>{
 const d=openFleet(20,true),big=drive(d,{weight:2,size:1.2,sizeBack:1.4,front:1.6,rise:.4}),r=record(big)
 assert.equal(r.mass,2);assert.ok(r.pull<8,'the same engine pulls a heavier car more slowly');assert.ok(Math.abs(r.r-.6)<1e-5&&Math.abs(r.rb-.7)<1e-5&&Math.abs(r.front-1.6)<1e-5);assert.ok(r.roof>1.8&&r.belt>1.3)
 const wheel=z=>V.driveOf(big)&&big.blocks.filter(b=>b.zone===z),low=Math.min(...wheel(20).map(b=>b.p[1]-b.s[1]/2)),was=Math.min(...d.blocks.filter(b=>b.zone===20).map(b=>b.p[1]-b.s[1]/2))
 assert.ok(Math.abs(low-was*1.2/.614)<.01,'the bigger wheel still stands on the ground')
 const raw=packFleet(big).out,n=big.blocks.findIndex(b=>b.zone===23);assert.ok(Math.abs(raw.readFloatLE(60*n+36)-.7)<1e-5)
 const back=drive(big,V.standard(0)&&{weight:.74,size:.614,sizeBack:.614,front:1.19,rise:0});for(let k=0;k<d.blocks.length;k++)for(let a=0;a<3;a++)assert.ok(Math.abs(back.blocks[k].p[a]-d.blocks[k].p[a])<1e-6)
 for(const bad of [{weight:0},{power:1e9},{size:NaN},{wings:2},{traffic:1}])assert.throws(()=>drive(d,bad))
})
test('the driver sees out of a car with no roof',()=>{
 const lift=d=>V.driveRecord(d,openFleet(d.slot,true)).readFloatLE(48+68);for(let i=0;i<28;i++)assert.ok(Math.abs(lift(openFleet(20+i,true)))<1e-6,'as built '+i)
 const d=V.bareChassis(openFleet(20,true));assert.ok(d.blocks.some(b=>b.zone===9)&&!d.blocks.some(b=>b.color==='#000000'&&b.zone<20));assert.ok(lift(d)>.1)
})
test('wheel arches clear the body and keep the rest',()=>{
 const d=drive(openFleet(20,true),{size:1.1,sizeBack:1.1,tyre:1.4}),out=transact(d,[{op:'arches'}]).doc,wheels=out.blocks.filter(b=>b.zone>=20)
 assert.equal(wheels.length,d.blocks.filter(b=>b.zone>=20).length);assert.throws(()=>transact(out,[{op:'arches'}]),/turn freely/)
 packFleet(out);assert.ok(out.blocks.length<4000)
})
test('blocks can be added to a map vehicle and join the nearest part',()=>{
 const d=openFleet(20,true),out=transact(d,[{op:'add',p:[1.4,1.05,0],s:[.3,.2,.5],color:'#ff0000',mat:4,part:'Scoop'}]).doc,raw=packFleet(out).out
 assert.equal(raw.length,60*(d.blocks.length+1));assert.equal(raw.readInt32LE(60*d.blocks.length+44),8,'a scoop on the bonnet leaves with the bonnet')
})
test('a vehicle of your own is kept, packed and parked by name',()=>{
 const home=process.cwd(),dir=fs.mkdtempSync(path.join(os.tmpdir(),'bw-made-'));fs.symlinkSync(path.join(home,'assets'),path.join(dir,'assets'),'junction')
 try{
  process.chdir(dir);fs.mkdirSync('out');const one=F.newVehicle(openFleet(28,true),'Big Red'),two=F.newVehicle(openFleet(20,true),'Buggy',true)
  assert.equal(one.made,0);assert.equal(two.made,1);assert.ok(two.blocks.every(b=>[1,6,9].includes(b.zone)||b.zone>=20))
  assert.throws(()=>F.newVehicle(one,'Big red'),/already/);assert.throws(()=>F.newVehicle(one,'../x'));assert.throws(()=>F.newVehicle(one,'Van'),/already/)
  F.saveVehicle({...two,drive:{traffic:true,weight:.5}});assert.equal(F.openMade('Buggy').drive.weight,.5);assert.deepEqual(F.madeList().map(v=>[v.name,v.number,v.base,v.traffic]),[['Big Red',0,8,false],['Buggy',1,0,true]])
  assert.equal(F.placeVehicles('out'),2);const b=fs.readFileSync('out/map-cars.bin');assert.equal(b.length,16+256);assert.equal(b.readInt32LE(16+128),29);assert.equal(b.toString('latin1',16+16,16+23),'Big Red');assert.ok(fs.existsSync('out/map-vehicle-29.dat'))
  M.setMade(F.madeList());const m=cross();M.addCar(m,'Buggy',-34,4);M.addCar(m,3,34,4);M.checkMap(m);const cars=()=>packMap(m).data.readUInt32LE(28);assert.equal(cars(),2)
  F.removeVehicle('Big Red');assert.equal(F.newVehicle(openFleet(20,true),'Third').made,0,'the free number is used again');assert.equal(F.openMade('Buggy').made,1)
  F.removeVehicle('Buggy');M.setMade(F.madeList());assert.equal(cars(),1,'a removed vehicle leaves its space empty')
  F.removeVehicle('Third');assert.equal(F.placeVehicles('out'),0);assert.ok(!fs.existsSync('out/map-cars.bin')&&!fs.existsSync('out/map-vehicle-29.dat'))
 }finally{process.chdir(home);M.setMade([]);fs.unlinkSync(path.join(dir,'assets'));fs.rmSync(dir,{recursive:true})}
})
