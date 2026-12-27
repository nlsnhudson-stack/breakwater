import test from 'node:test'
import assert from 'node:assert/strict'
import {execFileSync} from 'node:child_process'
import {fileURLToPath} from 'node:url'
import {designs,emotions,muscles,performancePose} from '../face-rig.mjs'

test('native portraits and shaders match the shipped Studio designs',()=>{
 execFileSync(process.execPath,[fileURLToPath(new URL('../tools/make-faces.mjs',import.meta.url)),'--check'])
})
test('every head has distinct normal, fear and hurt performances and complete muscle data',()=>{
 for(const name of Object.keys(designs)){
  for(const mood of emotions){
   const p=performancePose(name,mood)
   assert.ok(muscles.every(k=>Number.isFinite(p[k])),name+' '+mood)
   assert.ok(p.mouth>=0&&p.mouth<=1&&p.lids>=-.72&&p.lids<=1)
  }
 }
 for(const mood of ['Normal','Fear','Hurt']){
  const variants=new Set(Object.keys(designs).map(n=>JSON.stringify(performancePose(n,mood))))
  assert.equal(variants.size,6,mood)
 }
})
import {mkdtempSync,readFileSync,rmSync} from 'node:fs'
import {tmpdir} from 'node:os'
import {join} from 'node:path'
import {fresh} from '../face-panel.mjs'
import {publishFace} from '../face-bank.mjs'

test('publishing replaces one head and restoring preserves other designs',t=>{
 const dir=mkdtempSync(join(tmpdir(),'studio-faces-'))
 t.after(()=>rmSync(dir,{recursive:true,force:true}))
 const read=()=>readFileSync(join(dir,'faces.bin'))
 const design=fresh('Rowan')
 publishFace(dir,{design:fresh('Mira')})
 const first=read()
 design.shape.specs=true
 design.poses.Fear.mouth=.5
 publishFace(dir,{design})
 const both=read()
 assert.equal(both.length,8+6*352)
 assert.equal(both.readUInt32LE(8),5)
 assert.equal(both.readFloatLE(8+64+36),.5)
 assert.deepEqual(first.subarray(360),both.subarray(360))
 design.shape.width=NaN
 assert.throws(()=>publishFace(dir,{design}))
 assert.deepEqual(read(),both)
 publishFace(dir,{design,restore:true})
 assert.deepEqual(read(),first)
})
