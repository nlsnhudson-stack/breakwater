import test from 'node:test'
import assert from 'node:assert/strict'
import fs from 'node:fs'
import {compile,loadBell,catalog,slug} from '../store.mjs'
import {packPlanes} from '../planes.mjs'
import {fleet,openFleet,packFleet} from '../fleet.mjs'
import {transact,find,audit,project,bounds} from '../model.mjs'
import {kits,kit} from '../kits.mjs'
const bench=loadBell(63164),base=fs.readFileSync('assets/bell.bwpack')
test('185 distinct owners preserve every byte',()=>{
 assert.equal(catalog.length,185)
 for(const c of catalog)assert.equal(compile(loadBell(c.owner)).equals(base),true,c.label)
})
const planes=packPlanes().data
test('every vehicle, vessel and aircraft keeps pristine geometry and metadata',()=>{
 assert.equal(fleet.length,48);assert.equal(fleet.filter(m=>m.air&&!m.gone).length,5)
 for(const m of fleet.filter(m=>!m.gone))assert.equal(packFleet(openFleet(m.slot,true,true)).out.equals(m.air?planes:fs.readFileSync('assets/'+m.file+'.dat')),true,m.label)
})
test('authored change maps to only its colour bytes',()=>{
 const v=transact(bench,[{op:'set',where:{id:bench.blocks[0].id},color:'#abcdef'}]).doc
 const out=compile(v);let changed=0
 for(let i=0;i<base.length;i++)changed+=out[i]!==base[i]
 assert.equal(changed,3)
})
test('edits are atomic and reject bad dimensions',()=>{
 const original=structuredClone(bench)
 assert.throws(()=>transact(bench,[{op:'move',where:{},by:[1,2,3]},{op:'set',where:{mat:4},s:[1,0,2]}]))
 assert.deepEqual(bench,original)
})
test('ownership and component keys cannot cross',()=>{
 const d=structuredClone(bench);d.blocks[0].key=12;assert.throws(()=>compile(d))
 d.owner=63000;assert.throws(()=>compile(d))
})
test('constrained project paths',()=>{for(const name of ['../run','a/b','C:','..'])assert.throws(()=>slug(name))})
test('repeated panels, cut and delete',()=>{
 const d=transact(project(),[{op:'array',p:[0,.5,0],s:[1,1,1],by:[2,0,0],n:2},{op:'cut',where:{},p:[0,.5,0],s:[.5,.5,.5]}]).doc
 assert.equal(d.blocks.length,7)
 assert.equal(d.blocks.reduce((a,b)=>a+b.s.reduce((x,y)=>x*y),0),1.875)
 assert.equal(transact(d,[{op:'delete',where:{min:[1,0,-1]}}]).doc.blocks.length,6)
})
test('rotation and subdivision preserve extent',()=>{
 const d=transact(bench,[{op:'rotate',where:{}},{op:'divide',axis:2,n:2,where:{}}]).doc
 assert.equal(d.blocks.length,30);assert.ok(Math.abs(bounds(bench.blocks).s[0]-bounds(d.blocks).s[2])<.0001)
})
test('floating and coincident parts are detected',()=>{
 const d=transact(project(),[{op:'array',p:[0,4,0],s:[1,1,1],by:[0,0,0],n:2}]).doc
 assert.equal(audit(d).islands.length,2);assert.equal(audit(d).duplicate.length,1)
})
test('edited bench contains three attached additions',()=>{
 const d=JSON.parse(fs.readFileSync('projects/Foundry bench.bwproject'))
 assert.equal(audit(d).islands.length,0);assert.equal(compile(d).length,base.length+3*44)
})
test('all starter kits compile into separate static builds',()=>{
 for(let i=0;i<kits.length;i++){let b=kit(i);assert.ok(b.blocks.length);assert.ok(compile(b).length>base.length)}
})
test('semantic selection and symmetry',()=>{
 let a=find(bench,{part:'Seat'});assert.equal(a.length,4)
 let d=transact(bench,[{op:'mirror',where:{part:'Seat'},axis:1,pivot:[0,1,0]}]).doc
 assert.equal(find(d,{part:'Seat'}).length,8)
})
import {scene,single} from '../scenes.mjs'
test('a multi-owner scene keeps the street lossless and permits extraction',()=>{
 const d=scene('Test',[loadBell(63000),loadBell(63148),loadBell(63164)])
 assert.ok(compile(d).equals(base))
 assert.ok(compile(single(d,63000)).equals(base))
 assert.throws(()=>scene('Duplicate',[bench,bench]))
})
test('full street preserves baseline byte layout including furniture and special finishes',()=>{
 const d=scene('Street',catalog.map(c=>loadBell(c.owner)))
 assert.ok(compile(d).equals(base))
})
test('saved workshop combines both edits with one new static fixture',()=>{
 const d=JSON.parse(fs.readFileSync('projects/Bell Street workshop.bwproject'))
 assert.equal(d.scene.length,186)
 assert.equal(compile(d).length,base.length+175*44)
 assert.equal(single(d,63148).blocks.length,370)
})
test('kiosk batch fills every digit and anchors all parts',()=>{
 const d=JSON.parse(fs.readFileSync('projects/Bell Street kiosk.bwproject'))
 assert.equal(find(d,{part:'Payphone / keys'}).length,12)
 assert.equal(audit(d).islands.length,0)
})
