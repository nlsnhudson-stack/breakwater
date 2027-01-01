import test from 'node:test'
import assert from 'node:assert/strict'
import '../store.mjs'
import {footprint,widthOf} from '../maps.mjs'
import {pieces} from '../masters.mjs'
import fs from 'node:fs'
const map=JSON.parse(fs.readFileSync('maps/British map.bwmap'))
for(const b of map.buildings.filter(b=>['Shopping mall','Food hall','Forum arcade','Village arcade','Antique arcade'].includes(b.master))){
 test(b.master+' escalators have clear steps, approaches and supported exits',()=>{
  const hall=b.master==='Food hall',blocks=pieces(b)
  if(!hall)for(const sign of [-1,1]){
   const end=sign*(widthOf(b)/2-1)
   assert.ok(blocks.some(({p,s})=>Math.abs(p[0]-end)<s[0]/2&&Math.abs(p[2]+33)<s[2]/2&&Math.abs(p[1]+s[1]/2-5.2)<.001),'missing end floor')
  }
  const runs=new Map()
  for(const v of blocks)if(v.part.endsWith('/ Escalator')&&Math.abs(v.s[1]-.34)<.001){
   const [x,,z]=v.p,k=hall?x:Math.sign(x)*z
   if(!runs.has(k))runs.set(k,[])
   runs.get(k).push(v)
  }
  assert.equal(runs.size,hall?2:4)
  for(const steps of runs.values()){
   steps.sort((a,b)=>a.p[1]-b.p[1])
   const [x,,z]=steps[0].p,dx=hall?0:-Math.sign(x),dz=hall?1:0
   const near=blocks.filter(({p,s})=>Math.abs(p[0]-x-5*dx)<7+s[0]/2&&Math.abs(p[2]-z-5*dz)<7+s[2]/2)
   let last=0
   for(const v of steps){
    const h=v.p[1]+v.s[1]/2
    assert.ok(h>last&&h-last<.24)
    last=h
   }
   assert.ok(Math.abs(last-5.2)<.001)
   for(let i=-6;i<steps.length+6;i++){
    const X=x+i*dx*9.5/24,Z=z+i*dz*9.5/24,Y=i<0?0:i>=steps.length?last:steps[i].p[1]+.17
    const under=near.filter(({p,s})=>Math.abs(p[0]-X)<s[0]/2+.31&&Math.abs(p[2]-Z)<s[2]/2+.31)
    assert.ok(under.some(({p,s})=>Math.abs(p[1]+s[1]/2-Y)<.025&&Math.abs(p[0]-X)<=s[0]/2+.001&&Math.abs(p[2]-Z)<=s[2]/2+.001),'no floor '+[X,Y,Z])
    const hit=under.find(({p,s})=>p[1]+s[1]/2>Y+.24&&p[1]-s[1]/2<Y+1.85)
    assert.ok(!hit,JSON.stringify({X,Y,Z,hit}))
   }
  }
 })
}

test('beer garden and its furniture clear House of Fraser',()=>{
 const f=footprint(map.buildings.find(b=>b.own?.title==='House of Fraser'))
 const garden=map.areas.find(a=>a.name==='Beer Garden')
 assert.ok(garden.pts.every(p=>p.x<f.x0))
 const objects=map.objects.filter(o=>o.x>=350&&o.x<399&&o.z>=-1076&&o.z<=-1040&&['Picnic table','Parasol','Pavilion'].includes(o.master))
 assert.equal(objects.length,17)
 for(const o of objects)for(const {p,s} of pieces(o))assert.ok(o.x+p[0]+s[0]/2<f.x0,o.id)
})
