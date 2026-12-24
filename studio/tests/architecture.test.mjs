import test from 'node:test'
import assert from 'node:assert/strict'
import {readFileSync} from 'node:fs'
import {architecture,tools} from '../architecture.mjs'
import {bounds,project,check,transact} from '../model.mjs'
import {compile,loadBell,freshen} from '../store.mjs'
import {scene,single} from '../scenes.mjs'
import {tourData} from '../ground.mjs'
import {compareOriginal} from '../inspect.mjs'
import {fox} from './fox06.mjs'
import {terrace} from './terrace06.mjs'
const a=[-3,0],b=[3,0],op='architecture'
const build=(kind,args={})=>transact(project(),[{op,kind,a,b,...args}]).doc
const near=(x,y)=>assert.ok(Math.abs(x-y)<1e-5,x+' ≠ '+y)

test('doorway is open through wall and jambs fit both axes',()=>{
 for(const b of [[4,0],[0,4]]){
 const c=b[0]?0:2
 const wall=build('Doorway',{a:[0,0],b})
 for(const v of wall.blocks){
 const {lo,hi}=bounds([v])
 assert.ok(hi[c]<=1.51||lo[c]>=2.49||lo[1]>2)
 }
 }
})
test('window has four separate panes and a full lintel',()=>{
 const wall=build('Window')
 assert.equal(wall.blocks.filter(b=>b.mat===5).length,4)
 assert.ok(wall.blocks.find(v=>v.part.endsWith('Lintel')))
})
test('overlapping openings, invalid stair runs and diagonal walls fail atomically',()=>{
 const src=project()
 for(const spec of [{kind:'Wall',openings:[{},{}]},{kind:'Stairs',b:[2,.28]},{kind:'Wall',b:[2,3]},{kind:'Cellar',b:[3,4]}])
 assert.throws(()=>transact(src,[{op,a,b,...spec}]))
 assert.equal(src.next,1)
})
test('running bond staggers alternate brick courses',()=>{
 const wall=build('Brick wall')
 assert.ok(wall.blocks.length>500)
 const [y,z]=Object.values(Object.groupBy(wall.blocks,b=>b.p[1]))
 assert.notEqual(y[0].s[0],z[0].s[0])
})
test('stair flight direction and elevation follow the drag',()=>{
 for(const axis of [0,2]){
 const d=build('Stairs',{a:[6,6],b:axis?[5,0]:[0,5],axis,base:-3,height:3,floor:-1})
 assert.ok(d.blocks[0].p[axis]>d.blocks.at(-1).p[axis])
 near(bounds(d.blocks).hi[1],0)
 assert.ok(d.blocks.every(b=>b.level===-1&&b.floor===0))
 }
})
test('stairwell retains source identity, material and correct remaining area',()=>{
 const d=loadBell(63000),slab=d.blocks.find(b=>b.id==='r9'),[x,,z]=slab.p
 const result=transact(d,[{op,kind:'Stairwell',a:[x+4.88,z-2],b:[x+6.16,z+2],base:.18,floor:0}])
 assert.equal(result.ids[0],slab.id)
 const pieces=result.doc.blocks.filter(v=>result.ids.includes(v.id))
 near(pieces.reduce((s,v)=>s+v.s[0]*v.s[2],0),13*10.5-4*1.28)
 assert.equal(pieces.length,4);compile(result.doc)
 assert.equal(slab.s[0],13)
})
test('slate courses touch at every rise and the ridge rests on both slopes',()=>{
 const r=build('Roof',{b:[3,5],height:1.5})
 const tiles=r.blocks.filter(v=>v.part.endsWith('Slate')).sort((a,b)=>a.p[2]-b.p[2])
 for(let i=1;i<tiles.length;i++){
 const a=bounds([tiles[i-1]]),b=bounds([tiles[i]])
 near(a.hi[2],b.lo[2]);assert.ok(Math.min(a.hi[1],b.hi[1])>=Math.max(a.lo[1],b.lo[1]))
 }
 near(bounds(tiles).hi[1],bounds(r.blocks.filter(v=>v.part.endsWith('Ridge'))).lo[1])
})
test('all architecture presets produce valid selectable groups',()=>{
 for(const kind of tools){
 const b=['Wall','Doorway','Window','Brick wall','Pipe','Cable','Fence'].includes(kind)?[3,0]:kind==='Kitchen'?[3,.72]:[3,5]
 const d=build(kind,{b,...(kind==='Cellar'?{floor:-1,base:-3}:{})})
 assert.ok(check(d).blocks.length)
 assert.equal(new Set(d.blocks.map(b=>b.assembly)).size,1)
 }
})
test('untouched street stays identical after cellar compilation and scene extraction',()=>{
 const d=fox(),pack=compile(d),combined=scene('Test',[d,terrace()])
 assert.equal(pack.length,4+44*pack.readUInt32LE())
 assert.equal(compile(combined).length>pack.length,true)
 for(const owner of [63000,63021]){
 const item=single(combined,owner)
 assert.ok(item.tour.length)
 assert.equal(compile(item).equals(compile(owner===63000?d:terrace())),true)
 }
 assert.ok(compile(loadBell(63000)).equals(readFileSync('assets/bell.bwpack')))
})
test('street surface and concrete paving have no contact in the stairwell',()=>{
 const p=compile(fox());let marks=0
 for(let i=0;i<p.readUInt32LE();i++){
 const off=4+i*36,f=k=>p.readFloatLE(off+k*4)
 if(p.readUInt32LE(off+32)&0x40000000)marks++
 if(p.readUInt32LE(off+28)===0)assert.ok(Math.abs(f(0)+6.98)>f(3)/2||Math.abs(f(2)-5363)>f(5)/2)
 }
 assert.equal(marks,1)
})
test('tour rejects invalid and unbounded camera data',()=>{
 assert.throws(()=>tourData([]))
 assert.throws(()=>tourData([{from:[0,0,0],to:[NaN,2,3]}]))
 assert.throws(()=>tourData(fox().tour.concat(Array(81))))
 assert.equal(tourData(fox().tour).length,4+32*fox().tour.length)
})
test('Fox has no added detached, tiny or duplicate pieces',()=>{
 for(const result of Object.values(compareOriginal(fox())))assert.deepEqual(result.added,[])
})
test('garden lights and roof have a path to ground and no new fine or duplicate parts',()=>{
 for(const result of Object.values(compareOriginal(terrace())))assert.deepEqual(result.added,[])
})
test('garden studio and Fox project files reproduce their recipes',()=>{
 for(const asset of [fox(),terrace()]){
 const saved=freshen(JSON.parse(readFileSync('projects/'+asset.name+'.bwproject')))
 assert.deepEqual(saved,JSON.parse(JSON.stringify(asset)))
 }
})
test('stairwell cannot remove a whole plate or excavate an upper-floor room',()=>{
 const d=build('Floor',{b:[3,4]})
 assert.throws(()=>transact(d,[{op,kind:'Stairwell',a,b:[3,4],base:0,floor:0}]))
 assert.throws(()=>build('Cellar',{b:[3,4],floor:1,base:3}))
})
test('adding a cellar does not move unrelated native furniture keys',()=>{
 const pack=compile(fox()),source=readFileSync('assets/bell.bwpack')
 const n=source.readUInt32LE(),m=pack.readUInt32LE()
 for(const k of [36,40])assert.deepEqual(pack.subarray(4+k*m,4+k*m+4*n),source.subarray(4+k*n,4+k*n+4*n))
})
