import test from 'node:test'
import assert from 'node:assert/strict'
import {readFileSync} from 'node:fs'
import {loadHorse,packHorse,limits} from '../horses.mjs'
import {bones,follow} from '../horse/shape.mjs'
test('The horse sheet matches the record the game reads',()=>{
 const h=loadHorse(),b=packHorse(h),inc=readFileSync('native/horse_settings.inc','utf8')
 assert.equal(b.length,32);assert.equal(b.readUInt32LE(),0x31535248);assert.ok(Math.abs(b.readFloatLE(12)-h.gallop)<1e-5);assert.equal(b.readUInt32LE(24),h.coat)
 assert.match(inc,/sizeof\(Values\)==32/)
 for(const k in limits)assert.throws(()=>packHorse({...h,[k]:limits[k][1]+1}))
 assert.throws(()=>packHorse({...h,coat:9}))
})
test('The belly and breastbone stay with the trunk when the legs swing',()=>{
 for(const x of [.05,.15,.25,.32])for(const z of [0,.03,.06]){const w=follow('body',x,.80,z),leg=w.filter(([b])=>/Fore|Hind/.test(bones[b])).reduce((s,[,k])=>s+k,0);assert.ok(leg<.3,`${x},${z}: ${leg}`)}
})
test('The chin follows the head, never the neck',()=>{
 const head=new Set([bones.indexOf('Head'),bones.indexOf('Jaw')])
 for(const [x,y] of [[1.38,1.42],[1.30,1.44],[1.44,1.46]]){const w=follow('body',x,y,.02),all=w.reduce((s,[,k])=>s+k,0),on=w.reduce((s,[b,k])=>s+(head.has(b)?k:0),0);assert.ok(on/all>.98,`${x},${y}: ${on/all}`)}
})
