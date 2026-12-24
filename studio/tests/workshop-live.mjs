import assert from 'node:assert/strict'
import fs from 'node:fs'
import {PNG} from 'pngjs'
import {NativeView} from '../native-view.mjs'
import {project,transact,bounds,add,mul} from '../model.mjs'
import {openFleet} from '../fleet.mjs'
import {surfaces,surface} from '../workshop.mjs'
import {run,loadBell} from '../store.mjs'
const dir='review/workshop'
fs.mkdirSync(dir,{recursive:true})
const view=new NativeView(),results=[]
function capture(name,{rgba,width,height}){
 const png=new PNG({width,height}),stride=width*4
 for(let i=0;i<height;i++)rgba.copy(png.data,(height-1-i)*stride,i*stride,(i+1)*stride)
 for(let i=3;i<rgba.length;i+=4)png.data[i]=255
 fs.writeFileSync(dir+'/'+name+'.png',PNG.sync.write(png))
}
function compare(a,b){
 let n=0
 for(let i=0;i<a.length;i+=4)if(a.readUInt32LE(i)!==b.readUInt32LE(i))n++
 return n
}
const wall=transact(project('Sample'),[
 {op:'add',p:[0,1,0],s:[3.4,2,.15],part:'Finish'},
 {op:'add',p:[0,.96,-.6],s:[1.7,1.8,.12],color:'#d68337'},
 {op:'add',p:[0,-.1,0],s:[6,.2,5],mat:0,color:'#b3b3b3'}
]).doc
const opts={width:800,height:500,light:0,solo:true,from:add(wall.origin,[1.48,1.62,3.05]),to:add(wall.origin,[0,1,0]),lens:.368}
const colors=['#b25839','#afa99f','#347893','#ae7246','#629fba','#426279']
const finish=(doc,where,kind,color,params={})=>transact(doc,[{op:'surface',where,surface:surface(kind,params),color}]).doc
try{
 let i=0,worker
 for(const [kind,{fields}] of Object.entries(surfaces)){
  const color=colors[i++],where={part:'Finish'}
  const doc=finish(wall,where,kind,color)
  const original=await view.draw({...opts,doc})
  worker??=original.pid
  capture(kind,original)
  for(const [key,[,val,min,max]] of Object.entries(fields)){
   const value=typeof val==='string'?'#161529':key==='level'?110:val>max*.6?min:max
   const changed=finish(wall,where,kind,color,{[key]:value})
   const t=performance.now(),f=await view.draw({...opts,doc:changed})
   const r={kind,key,ms:Math.round(performance.now()-t),pixels:compare(original.rgba,f.rgba),bytes:f.bytes,palette:f.materialBytes}
   console.log(JSON.stringify(r));results.push(r)
   assert.equal(f.pid,worker);assert.equal(f.bytes,0)
   assert.equal(f.materialBytes,48)
   assert.ok(r.pixels>100,key)
  }
 }
 const greggs=finish(loadBell(63001),{mat:3},'Brick','#854026',{mortar:16,joint:'#efe2c4'})
 const cam={from:[-22.6,5.76,-5.4],to:[-24.7,5.29,-8.83],lens:.49}
 const front=await view.draw({doc:greggs,width:1280,height:720,light:0,...cam})
 capture('Greggs',front)
 for(const slot of [0,10,12]){
  const d=openFleet(slot),{c,s}=bounds(d.blocks),radius=Math.max(...s)
  const camera={width:960,height:540,light:0,from:add(c,mul(slot===12?[.8,.5,-.94]:[.66,.38,1.02],radius)),to:c,lens:slot===12?.525:.372}
  const k=slot===10?'Ship hull':'Steel'
  const painted=finish(d,{mat:4},k,'#195a84')
  const a=await view.draw({...camera,doc:painted})
  capture('Fleet-'+slot,a)
  const b=await view.draw({...camera,doc:finish(d,{mat:4},k,'#195a84',slot===10?{corrosion:92}:{rust:94})})
  const pixels=compare(a.rgba,b.rgba)
  console.log({slot,pixels,bytes:b.bytes})
  assert.equal(b.bytes,0);assert.ok(pixels>300)
  capture('Wear-'+slot,b)
  if(slot===12){
   const glass=await view.draw({...camera,doc:finish(d,{},'Glass','#57abda')})
   assert.ok(compare(glass.rgba,b.rgba)>500)
   capture('Aircraft-glass',glass)
  }
 }
 view.close()
 if(process.argv.includes('--reference')){
  const report=await run(greggs,'view',cam,'workshop-reference',1280)
  const reference=PNG.sync.read(fs.readFileSync(report.pics[0]))
  const live=PNG.sync.read(fs.readFileSync(dir+'/Greggs.png'))
  const pixels=compare(live.data,reference.data)
  console.log({pixels,reference:report.pics[0]})
  assert.ok(pixels<1000)
 }
 fs.writeFileSync(dir+'/results.json',JSON.stringify(results,null,2))
}finally{view.close()}
