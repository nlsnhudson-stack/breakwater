import test from 'node:test'
import assert from 'node:assert/strict'
import {loadWeapons,packWeapons} from '../weapons.mjs'
import {gunzipSync} from 'node:zlib'
import {readFileSync} from 'node:fs'
test('The four Studio sights and parts match the native records',()=>{
 const list=loadWeapons()
 list[2].sight=[1,2,3];list[2].zoom=5
 const b=packWeapons(list)
 assert.equal(b.length,1636)
 assert.equal(b.readUInt32LE(),0x31575042)
 assert.equal(b.readFloatLE(4+816+12),5)
 assert.equal(b.readFloatLE(4+816+8),3)
 assert.equal(b.readUInt32LE(4+816+20),list[2].parts.length)
 for(const id of [15,3,2,4]){
  const mesh=gunzipSync(readFileSync('library/weapons/'+id+'.gz'))
  assert.ok(mesh.length>0&&mesh.length%108===0)
 }
 list[2].zoom=0;assert.throws(()=>packWeapons(list))
 list[2].zoom=3;list[2].parts=Array(13).fill(list[2].parts[0]);assert.throws(()=>packWeapons(list))
})
