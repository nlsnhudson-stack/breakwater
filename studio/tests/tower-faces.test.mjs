import test from 'node:test'
import assert from 'node:assert/strict'
import '../store.mjs'
import {pieces} from '../masters.mjs'

test('Tower gate caps and adjacent window bands meet without sharing exposed faces',()=>{
 for(const [width,floors,seed] of [[38,68,2],[34,30,0]]){
  const rows=pieces({master:'Glass tower',own:{width,floors,seed}})
  const close=(a,b)=>Math.abs(a-b)<.0001
  const gates=rows.filter(q=>q.color==='#89969d'&&close(q.s[0],.2)&&close(q.s[2],1.3)&&!q.level)
  assert.equal(gates.length,6)
  for(const g of gates){
   const cap=rows.find(q=>close(q.p[0],g.p[0])&&close(q.p[2],g.p[2])&&close(q.s[0],.24)&&close(q.s[2],1.3))
   assert.ok(cap&&close(g.p[1]+g.s[1]/2,cap.p[1]-cap.s[1]/2))
  }
  const bands=rows.filter(q=>q.part.endsWith('Curtain wall')&&q.level>0&&q.s[0]>20&&close(q.s[2],.24)&&q.p[2]>-1)
  assert.ok(bands.length>10)
  for(const q of bands)assert.ok(q.p[2]+q.s[2]/2>.015)
  for(const q of bands.filter(q=>q.s[1]<.1&&q.level<floors-1)){
   const next=bands.find(v=>v.level===q.level+1&&v.s[1]>.1)
   assert.ok(next&&close(q.p[1]+q.s[1]/2,next.p[1]-next.s[1]/2))
  }
 }
})