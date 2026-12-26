import test from 'node:test'
import assert from 'node:assert/strict'
import {validateView} from '../native-view.mjs'
import {streetData,streetDelta,rigData,rigDelta} from '../native-delta.mjs'
import {loadBell} from '../store.mjs'
import {openFleet} from '../fleet.mjs'

test('Greggs paint, move and undo patch a single stable wall row',()=>{
 const d=loadBell(63001),original=streetData(d)
 const wall=d.blocks.find(b=>b.mat===3)
 assert.equal(streetDelta(original,original,streetData(d)).length,0)
 wall.color='#304f80'
 const painted=streetData(d),patch=streetDelta(original,original,painted)
 const index=Number(wall.id.slice(1))
 assert.equal(patch.length,48)
 assert.equal(patch.readUInt32LE(),index)
 assert.equal(patch.readUInt32LE(32)&0xffffff,0x304f80)
 assert.equal(patch.readUInt32LE(40)&255,3)
 wall.p[0]+=.2
 const moved=streetData(d),edit=streetDelta(original,painted,moved)
 assert.equal(edit.length,48);assert.equal(edit.readUInt32LE(),index)
 assert.equal(streetDelta(original,moved,original).readUInt32LE(4),0)
})

test('Removing a Greggs panel does not shift the street after it',()=>{
 const d=loadBell(63001),base=streetData(d)
 const first=d.blocks.shift(),after=streetData(d)
 const delta=streetDelta(base,base,after)
 assert.equal(delta.length,48)
 assert.equal(delta.readUInt32LE(),Number(first.id.slice(1)))
 assert.equal(delta.readUInt32LE(4),2)
 d.blocks.push({...first,id:'new-wall'})
 const extra=streetData(d)
 assert.equal(streetDelta(base,after,extra).length,48)
 assert.equal(streetDelta(base,extra,base).length,96)
})

for(const slot of [0,8,13])test('Rig '+slot+' patches reconstruct the exact native stream',()=>{
 const d=openFleet(slot),src=rigData(d)
 assert.equal(rigDelta(src,src).length,0)
 d.blocks[0].p[1]+=.15;d.blocks.at(-1).s[0]*=1.22
 const next=rigData(d),delta=rigDelta(src,next),copy=Buffer.from(src.pack)
 assert.ok(delta.length>0&&delta.length<copy.length)
 for(let i=0;i<delta.length;){
 const offset=delta.readUInt32LE(i)*src.stride,n=delta.readUInt32LE(i+4)*src.stride
 delta.copy(copy,offset,i+8,i+8+n);i+=8+n
 }
 assert.ok(copy.equals(next.pack))
})

test('Native viewport checks dimensions, camera and lighting before starting a worker',()=>{
 const view={width:1600,height:900,light:0,from:[0,0,0],to:[1,2,3],lens:.5}
 for(const light of [0,1,2])validateView({...view,light})
 for(const change of [{width:0},{height:3841},{light:3},{from:[NaN,0,1]},{to:[0,1,0]},{lens:Infinity}])
 assert.throws(()=>validateView({...view,...change}),/Invalid viewport camera/)
})

import {packAir,openAir,saveAir,resetAir,placeAircraft} from '../air.mjs'
import {packPlanes} from '../planes.mjs'
import fs from 'node:fs'
import os from 'node:os'
import path from 'node:path'

test('Every edited aircraft matches the full export at its actual vertex offsets',()=>{
 const {data:fleet,where}=packPlanes()
 assert.equal(where.length,5)
 for(const w of where){
 const doc=openAir(w.slot),n=w.nv,start=w.at
 for(const b of doc.blocks){b.p[1]+=2.4;b.s[0]*=1.18}
 const was=doc.blocks[0].color;doc.blocks[0].color='#0b6af1'
 const full=packAir(doc).out,vertices=rigData(doc).pack,mesh=packAir(doc,true)
 assert.equal(vertices.length,n*32);assert.equal(full.length,fleet.length)
 assert.ok(vertices.equals(full.subarray(start,start+n*32)),doc.name)
 let painted=0,off=0
 for(let j=0;j<n;j++){
 if(mesh.pos[j*3+1]!==full.readFloatLE(start+j*32+4)||Math.abs(mesh.pos[j*3+1]-fleet.readFloatLE(start+j*32+4)-2.4)>.0001)off++
 painted+=full.readUInt32LE(start+j*32+24)!==fleet.readUInt32LE(start+j*32+24)
 }
 assert.equal(off,0,doc.name);assert.ok(painted>0&&painted<n,'the body was '+was)
 }
})
test('A saved aircraft is the one every map flies',()=>{
 const dir=fs.mkdtempSync(path.join(os.tmpdir(),'planes-')),old=process.env.STUDIO_VEHICLES;process.env.STUDIO_VEHICLES=dir
 try{
 const f=dir+'/new-planes.bin',pristine=packPlanes().data;placeAircraft(dir);assert.ok(fs.readFileSync(f).equals(pristine))
 const d=openAir(1);d.blocks[0].color='#112233';saveAir(d);assert.equal(openAir(1,false).blocks[0].color,'#112233');assert.notEqual(openAir(1).blocks[0].color,'#112233')
 placeAircraft(dir);assert.ok(!fs.readFileSync(f).equals(pristine));resetAir(1);placeAircraft(dir);assert.ok(fs.readFileSync(f).equals(pristine))
  const old_=openAir(1);old_.blocks.pop();fs.mkdirSync(dir+'/planes',{recursive:true});fs.writeFileSync(dir+'/planes/Gulfstream.json',JSON.stringify(old_));placeAircraft(dir);assert.ok(fs.readFileSync(f).equals(pristine))
 }finally{if(old===undefined)delete process.env.STUDIO_VEHICLES;else process.env.STUDIO_VEHICLES=old;fs.rmSync(dir,{recursive:true})}
})
test('A map vehicle goes to the preview with its shaped corners, and a repaint sends little',()=>{
 for(const slot of [20,28,35]){
  const doc=openFleet(slot),a=rigData(doc);assert.ok(a.shaped,doc.name);assert.equal(a.pack.length,a.n*136);assert.equal(a.n,doc.blocks.length);assert.ok(a.n<=8192)
  doc.blocks[0].color='#0b6af1';const d=rigDelta(a,rigData(doc));assert.ok(d.length>0&&d.length<=8+136)
 }
})
