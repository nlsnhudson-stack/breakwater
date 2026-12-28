import test from 'node:test'
import assert from 'node:assert/strict'
import {draw} from '../bell-frame.mjs'
import {bay,front} from '../facades.mjs'

const C={wall:0xc7ab74,stone:0xf2ead8,relief:0x8f5031,joinery:0x4c3533,door:0x3c4552}
const bottom=b=>b.p[1]-b.s[1]/2
const top=b=>b.p[1]+b.s[1]/2

test('projecting bay trim clears the panel and lintel undersides',()=>{
 const rows=draw(f=>bay(f,2.86,.6,1.65,2.92,C,{kind:'Box sash',cols:2,rows:2},1,null))
 const panel=rows.find(b=>b.s[0]===2.86 && b.s[2]>.7)
 const trim=rows.find(b=>b.rgb===C.relief)
 assert.ok(bottom(trim)<bottom(panel)-.005 && Math.abs(top(trim)-.18)<1e-6)
 const cap=rows.find(b=>b.s[2]===.75 && b.rgb===C.stone)
 assert.ok(bottom(cap)<2.25-.005 && Math.abs(top(cap)-2.45)<1e-6)
})

test('access deck meets the floor flush on top with a distinct underside',()=>{
 const rows=draw(f=>front(f,{style:'Council flats',w:12,h:3.1,level:1,levels:3,C,seed:7}))
 const deck=rows.find(b=>b.rgb===0xa7a298 && b.s[2]===1.3)
 assert.ok(bottom(deck)<-.185 && Math.abs(top(deck))<1e-6)
})
