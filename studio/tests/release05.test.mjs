import test from 'node:test'
import assert from 'node:assert/strict'
import fs from 'node:fs'
import {project,transact,find,audit,bounds} from '../model.mjs'
import {inspect,frameStats,clearance,calibration} from '../quality.mjs'
import {forms} from '../craft.mjs'
import {loadBell,compile} from '../store.mjs'
import {occupancy} from '../light.mjs'
import {comparePixels} from '../inspect.mjs'
import {PNG} from 'pngjs'
const work=(...batch)=>transact(project(),batch).doc,build=(shape,n=16)=>({op:'component',shape,p:[0,forms[shape][1]/2,0],s:forms[shape],n})
const cube={op:'add',p:[0,.5,0],s:[1,1,1]}
for(let name of Object.keys(forms))test(name+' generates connected, compilable geometry',()=>{
 const d=work(build(name))
 assert.equal(audit(d).islands.length,0)
 assert.ok(compile(d).length>0)
})
test('regeneration preserves unrelated blocks and instance selection',()=>{
 const d=work(build('Wheel'),cube,{op:'rebuild',instance:'c1',n:11})
 assert.equal(d.recipes.c1.n,11);assert.equal(d.blocks.length,find(d,{instance:'c1'}).length+1)
})
test('reverse station ordering is rejected',()=>{
 assert.throws(()=>work({...build('Open hull'),stations:[[0,.3],[.9,1],[.8,.3],[1,.5]]}))
})
test('spherical brush and automatic coalescing preserve volume',()=>{
 const d=work({...cube,op:'sculpt',step:.1})
 const out=transact(d,[{op:'optimise',where:{}}]).doc
 const volume=a=>a.blocks.reduce((v,b)=>v+b.s.reduce((u,s)=>u*s,1),0)
 assert.ok(out.blocks.length<d.blocks.length/2);assert.ok(Math.abs(volume(d)-volume(out))<1e-9)
})
test('repair only removes matching additions',()=>{
 const source=loadBell(63164),d=transact(source,[cube,cube,{op:'repair',where:{}}]).doc
 assert.equal(d.blocks.length,source.blocks.length+1)
 assert.equal(compile(d).length,compile(source).length+44)
})
test('seeded material variation survives save',()=>{
 const d=work(build('Park bench'),{op:'finish',where:{prefix:'Park bench / Seat'},preset:'Oak grain',seed:3})
 assert.equal(find(d,{finish:'Oak grain'}).length,5)
 assert.deepEqual(JSON.parse(JSON.stringify(d)).blocks[0].p,d.blocks[0].p)
})
test('bevel remains inside its source and cannot invert',()=>{
 const d=work(cube,{op:'bevel',where:{},radius:.12,n:4})
 assert.deepEqual(bounds(d.blocks).s,[1,1,1])
 assert.throws(()=>work(cube,{op:'bevel',where:{},radius:.5,n:3}))
})
test('swept player detects even thin obstructions and avoids grounded floors',()=>{
 const d=work({op:'add',s:[10,.04,10],p:[0,-.02,0]},{...cube,s:[1,1,.02]})
 assert.deepEqual(clearance(d,{points:[[0,0,-1],[0,0,1]]}),['u2'])
 assert.deepEqual(clearance(d,{points:[[1,0,-1],[1,0,1]]}),[])
})
test('performance thresholds use measured time',()=>{
 const [a]=frameStats('stage,frame,interval_ms\nday,0,5\nday,1,15')
 assert.equal(a.fps,100);assert.equal(a.met,false);assert.equal(a.slowestPercent,66.67)
})
test('calibration maps image distance to known metres',()=>{
 assert.equal(calibration([[10,20],[40,60]],.5),100)
 assert.throws(()=>calibration([[1,2],[2,1]],2))
})
test('reference pixel delta counts only changed pixels',()=>{
 const a=new PNG({width:2,height:1}),b=new PNG({width:2,height:1});b.data[0]=180
 assert.equal(comparePixels(a,b).changed,50)
})
test('clipping and glass remove occupied voxels',()=>{
 const d=work(cube)
 const sum=(cut)=>occupancy(d.blocks,cut,24).data.reduce((a,v)=>a+v,0)
 assert.ok(sum(1)>sum(.5));d.blocks[0].mat=5;assert.equal(sum(2),0)
})
test('bench stays within budget, over-budget revisions are blocked',()=>{
 const d=JSON.parse(fs.readFileSync('projects/Garden bench.bwproject'))
 assert.equal(inspect(d,{budget:200}).status,'Clear')
 assert.equal(inspect(d,{budget:20}).status,'Blocked')
})
import {scene,single} from '../scenes.mjs'
test('instances keep independent editable recipes through scenes',()=>{
 const a=work(build('Wheel')),b=work(build('Arch'))
 const combined=scene('Combined',[a,b])
 assert.equal(Object.keys(combined.recipes).length,2)
 const part=single(combined,63252)
 const key=part.blocks[0].instance
 assert.equal(part.recipes[key].shape,'Wheel')
 const updated=transact(part,[{op:'rebuild',instance:key,n:30}]).doc
 assert.ok(updated.blocks.length>part.blocks.length)
})
test('group and ungroup preserve physical ownership and geometry',()=>{
 const original=loadBell(63164)
 const updated=transact(original,[{op:'group',where:{},name:'Assembly'},{op:'ungroup',where:'last'}]).doc
 assert.deepEqual(updated,original)
})
test('material presets survive insertion',()=>{
 let b=work(cube,{op:'finish',where:{},preset:'Enamel'})
 let d=work({op:'insert',blocks:b.blocks})
 assert.equal(d.blocks[0].finish,'Enamel')
})
test('generated geometry keeps original regions separate during merging',()=>{
 let d=work({...cube,part:'A'},{...cube,part:'B',p:[1,.5,0]},{op:'optimise',where:{}})
 assert.equal(d.blocks.length,2)
})
test('repair and optimisation leave native kiosk unchanged',()=>{
 const d=loadBell(63148)
 const result=transact(d,[{op:'repair',where:{}},{op:'optimise',where:{}}]).doc
 assert.ok(compile(result).equals(compile(d)))
})
test('whole component movement updates the generator origin',()=>{
 const component=work(build('Panel door'),{op:'move',where:'last',by:[2,.02,0]})
 assert.deepEqual(component.recipes.c1.p,[2,1.05,0])
})
