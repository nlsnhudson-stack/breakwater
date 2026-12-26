import test from 'node:test'
import assert from 'node:assert/strict'
import fs from 'node:fs'
import os from 'node:os'
import path from 'node:path'
import {pieces,stamp,bake} from '../people/bake.mjs'
test('the engine and the Studio list the same pieces of people in the same order',()=>{
 const text=fs.readFileSync('native/figures.inc','utf8'),lines=text.slice(text.indexOf("PEOPLE_PIECES"))
 const names=[...lines.slice(0,lines.search(/[^\\]\n/)+1).matchAll(/X\((\w+)\)/g)].map(m=>m[1])
 assert.deepEqual(names.map(n=>n.replace(/_$/,'')),pieces.map(p=>p.name))
})
test('people already made are not made again',async()=>{
 const f=path.join(fs.mkdtempSync(path.join(os.tmpdir(),'people-')),'people.bin'),b=Buffer.alloc(32);b.write('FOLK');b.writeUInt32LE(stamp(),8);fs.writeFileSync(f,b)
 assert.equal(await bake(f),false);assert.ok(fs.readFileSync(f).equals(b))
})
