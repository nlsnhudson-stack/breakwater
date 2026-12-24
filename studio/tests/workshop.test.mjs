import test from 'node:test'
import assert from 'node:assert/strict'
import {transact,project,check,bounds} from '../model.mjs'
import {surfaces,surface} from '../workshop.mjs'
import {renderCopy} from '../surface-pack.mjs'
import {faces,patterns,alignment,variation,closeups,componentBlocks} from '../detail.mjs'
import {newShip,shipPacket} from '../ship.mjs'
import {openFleet,packFleet} from '../fleet.mjs'
const sample=transact(project(),[{op:'add',p:[0,1,0],s:[2,2,.2]}]).doc
const change=(d,...ops)=>transact(d,ops).doc
for(const kind of Object.keys(surfaces))test(kind+' settings persist independently of packed colour',()=>{
 const style=surface(kind)
 const d=change(sample,{op:'surface',where:{},surface:style,color:'#bc6422'})
 const copy=check(JSON.parse(JSON.stringify(d)))
 const {doc,table}=renderCopy(copy)
 assert.equal(table.length,48)
 assert.equal(doc.blocks[0].color,'#01f000')
 assert.equal(copy.blocks[0].color,'#bc6422')
 assert.deepEqual(copy.blocks[0].surface,style)
 assert.equal(change(d,{op:'surface',where:{},surface:null}).blocks[0].surface,undefined)
 assert.equal(change(d,{op:'set',where:{},mat:1}).blocks[0].surface,undefined)
 assert.equal(sample.blocks[0].surface,undefined)
})
test('Palette skips literal RGBs and identical finishes share an entry',()=>{
 const d=change(sample,{op:'surface',where:{},surface:surface('Steel')},{op:'copy',where:{},by:[2,0,0]},
  {op:'add',p:[8,1,0],s:[2,2,.2],color:'#01f000'})
 const {doc,table}=renderCopy(d)
 assert.equal(table.length,96)
 assert.deepEqual(doc.blocks.map(b=>b.color),['#01f001','#01f001','#01f000'])
 assert.throws(()=>surface('Brick',{width:0}))
 assert.throws(()=>surface('Steel',{rust:NaN}))
 assert.throws(()=>surface('Steel',{grain:60}))
})
test('Library insertion is centred and retains workshop settings',()=>{
 const d=change(sample,{op:'surface',where:{},surface:surface('Wood')})
 const copy=change(project(),{op:'insert',blocks:componentBlocks(d.blocks),by:[9,2,5]})
 assert.deepEqual(bounds(copy.blocks).c,[9,2,5])
 assert.deepEqual(copy.blocks[0].surface,d.blocks[0].surface)
})
test('Detail generation works on every face and rejects unsupported topology',()=>{
 for(const face of faces)for(const pattern of patterns){
  const d=change(sample,{op:'detail',face,pattern,n:4,where:{}})
  assert.ok(d.blocks.length>1)
  assert.ok(bounds(d.blocks).s.some((s,i)=>s>sample.blocks[0].s[i]))
 }
 assert.throws(()=>change(openFleet(12),{op:'detail',face:'Front',pattern:'Louvres',where:{}}))
})
test('Reference transform corrects rotation, scale and off-centre picks',()=>{
 const {angle,x,y,scale}=alignment([[50,20],[50,60]],[100,100],[200,200],160)
 assert.equal(angle,-Math.PI/2);assert.equal(scale,2);assert.equal(x,40);assert.ok(Math.abs(y)<1e-8)
})
test('Inspection maps large faces to correct source blocks and detects uniform regions',()=>{
 const [shot]=closeups(sample)
 assert.equal(shot.id,sample.blocks[0].id)
 assert.equal(shot.face,'Front')
 const pixels=new Uint8Array(100*100*4)
 assert.equal(variation(pixels,100,100),0)
 for(let i=0;i<pixels.length;i+=8)pixels[i]=255
 assert.ok(variation(pixels,100,100)>5)
})
test('Custom ship uses its own settings, pressure panels and physical bulkhead',()=>{
 const d=newShip()
 const tuned=change(d,{op:'ship',settings:{tonnes:220,area:120,split:2}})
 assert.equal(d.ship.tonnes,128)
 assert.equal(shipPacket(tuned).length,92)
 assert.equal(new Float32Array(shipPacket(tuned).buffer)[11],2)
 const six=change(tuned,{op:'ship',settings:{forwardSplit:5}})
 assert.equal(new Float32Array(shipPacket(six).buffer)[22],5)
 assert.throws(()=>change(tuned,{op:'ship',settings:{forwardSplit:1}}))
 assert.throws(()=>change(d,{op:'ship',settings:{split:22}}))
 assert.throws(()=>change(d,{op:'ship',settings:{floor:5}}))
 const {out}=packFleet(tuned)
 assert.equal(out.length,32*d.blocks.length)
 d.blocks.forEach((b,i)=>assert.equal(!!(out[i*32+29]&8),!!b.shell))
 assert.equal(shipPacket(openFleet(10)).byteLength,0)
})
