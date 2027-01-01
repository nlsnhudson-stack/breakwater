import test from 'node:test'
import assert from 'node:assert/strict'
import {cabinSetup} from '../cabin-tools.mjs'
import {packCabins} from '../air.mjs'
import {checkMove,packMoves,gripPins} from '../moves.mjs'
import {loadMoves} from '../store.mjs'

test('independent hand contacts survive Studio and the native record',()=>{
 const m=loadMoves().find(m=>m.name==='Cabin hold')
 assert.deepEqual(checkMove(m),m)
 assert.deepEqual(gripPins(m,0).hand,[null,null])
 assert.ok(gripPins(m,.09).hand[0])
 assert.equal(gripPins(m,.09).hand[1],null)
 assert.ok(gripPins(m,.4).hand.every(Boolean))
 assert.deepEqual(gripPins(m,1).hand,[null,null])
 const b=packMoves([m])
 for(const [i,g] of m.contacts.entries())for(const [k,v] of [g.start,g.end,g.strength,g.edge].entries())
  assert.ok(Math.abs(b[72+4*i+k]/255-v)<.002)
 const legacy=packMoves([{...m,contacts:undefined}])
 assert.equal(legacy.readBigUInt64LE(72),0n)
 for(const bad of [{start:.99},{strength:0},{end:NaN},{edge:1.2}])
  assert.throws(()=>checkMove({...m,contacts:[{...m.contacts[0],...bad}]}))
})
test('aircraft holds follow the selected fitting and preserve deck permissions',()=>{
 const d={blocks:[{id:'a1',part:'Galley',p:[2,1,3],s:[2,3,4]}],cabinAid:{stairs:false,height:.8,inset:.05,rails:[{id:'a1',offset:[-.5,.5,0]}]}}
 const b=packCabins({7:d}),at=4+7*112
 assert.equal(b.toString('ascii',0,4),'CAB1')
 assert.equal(b.readUInt32LE(at+8),0)
 assert.equal(b.readUInt32LE(12),1)
 assert.equal(b.readUInt32LE(at+12),1)
 assert.deepEqual([0,1,2].map(k=>b.readFloatLE(at+16+k*4)),[1,2.5,3])
 d.blocks[0].p[0]++
 assert.equal(cabinSetup(d).points[0][0],2)
 d.blocks[0].part='Engine'
 assert.throws(()=>packCabins({7:d}))
})
