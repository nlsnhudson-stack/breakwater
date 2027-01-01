import test from 'node:test'
import assert from 'node:assert/strict'
import fs from 'node:fs'
const {construct}=await import(process.env.CONSTRUCT??'../construct.mjs')
// A lamp stood where people step off the stairs in the farmhouses (F088).
test('nothing stands at the top or bottom of the stairs, and no room loses what it is for',()=>{
 const dir=new URL('../library/masters/',import.meta.url),bad=[];let houses=0
 for(const f of fs.readdirSync(dir)){
  if(!f.endsWith('.json'))continue;const m=JSON.parse(fs.readFileSync(new URL(encodeURIComponent(f),dir))),s=m.spec
  if(s?.kind!=='Building'||s.interior!=='Furnished'||!(s.floors>1)||!(s.floors<7))continue
  for(const seed of new Set([s.seed,2,5])){
   const c=construct({...s,seed}),R=s.width/2-1.73;if(!c.blocks.some(b=>/\/ Stairs/.test(b.part)))continue;houses++
   for(const r of c.rooms)if(r.lacks?.length||r.reachable===false)bad.push(`${m.name} ${seed}: ${r.type} lacks ${r.lacks}`)
   const hit=new Set;for(const b of c.blocks){
    if(!/^Level . \/ Furnished room/.test(b.part)||/Room finishes|Carpet|Picture|clock|shelf|mirror/i.test(b.part)||b.s[1]<.1)continue
    const x=b.p[0],z=-b.p[2];if(x+b.s[0]/2>R-.95&&x<R+.1&&z+b.s[2]/2>7.15&&z-b.s[2]/2<7.8&&b.level)hit.add(b.part)}
   for(const h of hit)bad.push(`${m.name} ${seed}: ${h}`)
  }
 }
 assert.ok(houses>40,houses+' houses');assert.deepEqual(bad.slice(0,12),[],`${bad.length} in ${houses} houses`)
})
