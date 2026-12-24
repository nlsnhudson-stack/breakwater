import {newShip} from '../ship.mjs'
import {transact} from '../model.mjs'
import {run} from '../store.mjs'
import assert from 'node:assert/strict'
import fs from 'node:fs'
const basic=newShip('Coastal workboat')
const revised=transact(basic,[{op:'ship',settings:{tonnes:156,thrust:325,turn:.34,area:142,split:-3.3,forwardSplit:4.2}}]).doc
const records=[]
for(const doc of [basic,revised]){
 const r=await run(doc,'hit',null,'Ship-trial',1280)
 const text=r.summary.join('\n')
 console.log(text)
 assert.match(text,doc===basic?/mass=128.00 .*area=97.00 .*cells=4/:/mass=156.00 .*area=142.00 .*cells=6/)
 const [,flood,depth]=text.match(/flood=([\d.]+) depth=([\d.]+)/)
 assert.ok(+flood>0&&+depth>0)
 records.push({project:doc.ship,dir:r.dir,flood:+flood,depth:+depth})
}
assert.notEqual(records[0].depth,records[1].depth)
const play=await run(revised,'playcheck',null,'Ship-helm',1280)
assert.ok(play.summary.some(x=>x.includes('STUDIO PLAY')&&x.includes('ship=2')))
fs.writeFileSync('review/ship-trials.json',JSON.stringify({records,play:play.dir},null,2))
console.log(records.map(r=>r.dir),play.dir)
