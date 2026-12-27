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
