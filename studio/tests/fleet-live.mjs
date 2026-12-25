import {NativeView} from '../native-view.mjs'
import {fleet,openFleet} from '../fleet.mjs'
import {bounds,add,mul} from '../model.mjs'
import fs from 'node:fs'
import {PNG} from 'pngjs'
import assert from 'node:assert/strict'
const dir='review/phase1',results=[],view=new NativeView()
fs.mkdirSync(dir,{recursive:true})
function capture(name,{width,height,rgba}){
 const p=new PNG({width,height}),line=4*width
 for(let j=0;j<height;j++)rgba.copy(p.data,(height-j-1)*line,j*line,(j+1)*line)
 for(let i=3;i<p.data.length;i+=4)p.data[i]=255
 fs.writeFileSync(dir+'/'+name+'.png',PNG.sync.write(p))
}
function changed(a,b){
 let count=0
 for(let i=0;i<a.length;i+=4)if(a.readUInt32LE(i)!==b.readUInt32LE(i))count++
 return count
}
try{
 for(const slot of fleet.filter(m=>m.slot<20&&!m.gone).map(m=>m.slot)){
 const doc=openFleet(slot),{c,s}=bounds(doc.blocks),r=Math.max(...s)
 const opts={width:960,height:540,light:0,from:add(c,mul(slot>=12?[.8,.5,-.94]:[.66,.38,1.02],r)),to:c,lens:slot>=12?.525:.372}
 const original=await view.draw({...opts,doc})
 capture('rig-'+slot,original)
 const night=await view.draw({...opts,light:2})
 capture('night-'+slot,night)
 const edited=structuredClone(doc)
 const block=edited.blocks.reduce((a,b)=>Math.hypot(...a.s)>Math.hypot(...b.s)?a:b)
 block.p[1]+=r*.22;block.s[0]*=1.27;block.color='#fa2720'
 const t=performance.now(),edit=await view.draw({...opts,doc:edited}),ms=Math.round(performance.now()-t)
 capture('edit-'+slot,edit)
 const undo=await view.draw({...opts,doc})
 const row={slot,name:doc.name,pid:original.pid,ms,bytes:edit.bytes,night:changed(original.rgba,night.rgba),edit:changed(original.rgba,edit.rgba),undo:changed(original.rgba,undo.rgba)}
 console.log(JSON.stringify(row));results.push(row)
 }
 fs.writeFileSync(dir+'/fleet.json',JSON.stringify(results,null,2))
 assert.equal(new Set(results.map(r=>r.pid)).size,1)
 for(const row of results)assert.ok(row.night>50000&&row.edit>50&&row.undo<100,JSON.stringify(row))
}finally{view.close()}
