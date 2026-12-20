import {NativeView} from '../native-view.mjs'
import {loadBell,run} from '../store.mjs'
import {diff} from '../inspect.mjs'
import {PNG} from 'pngjs'
import fs from 'node:fs'
import assert from 'node:assert/strict'
import {performance} from 'node:perf_hooks'
const doc=loadBell(63001),view=new NativeView(),dir='review/greggs'
fs.mkdirSync(dir,{recursive:true})
const front={from:[-20.6,4.25,4.65],to:[-24.5,5.25,-9.2],lens:.525}
const detail={from:[-22.6,5.76,-5.4],to:[-24.7,5.29,-8.83],lens:.49}
const inside={from:[-24.45,1.78,-9.73],to:[-25.36,1.66,-15.5],lens:.615}
const timings=[],metrics=[]
async function frame(name,cam,light=0,extra={}){
 const t=performance.now()
 const {rgba,width,height,pid,patches,draws}=await view.draw({width:1600,height:900,...cam,light,...extra})
 const p=new PNG({width,height})
 const line=width*4
 for(let j=0;j<height;j++)rgba.copy(p.data,(height-1-j)*line,j*line,(j+1)*line)
 for(let k=3;k<p.data.length;k+=4)p.data[k]=255
 const file=dir+'/'+name+'.png'
 const result={name,pid,width,height,draws,patches,ms:Math.round(performance.now()-t)}
 timings.push(result);console.log(result)
 fs.writeFileSync(file,PNG.sync.write(p))
 return file
}
try{
 await frame('front',front,0,{doc})
 await frame('sunset',front,1)
 await frame('brick',detail)
 await frame('inside',inside)
 await frame('solo',front,0,{solo:true,width:960,height:740})
 const painted=structuredClone(doc)
 for(const b of painted.blocks)if(b.mat===3)b.color='#304f80'
 await frame('paint',detail,0,{doc:painted})
 await frame('undo',detail,0,{doc})
 assert.equal(new Set(timings.map(x=>x.pid)).size,1)
 const compare=(name,ref,label=name)=>{
 const a=PNG.sync.read(fs.readFileSync(ref)),b=PNG.sync.read(fs.readFileSync(dir+'/'+name+'.png'))
 assert.equal(a.width,b.width);assert.equal(a.height,b.height)
 let pixels=0,peak=0
 for(let i=0;i<a.data.length;i+=4){
 let delta=0
 for(let j=0;j<3;j++)delta=Math.max(delta,Math.abs(a.data[i+j]-b.data[i+j]))
 if(delta)pixels++
 peak=Math.max(peak,delta)
 }
 const change=diff(ref,dir+'/'+name+'.png',dir+'/'+label+'-delta.png')
 metrics.push({name:label,ref,pixels,peak,...change});console.log(name,change)
 }
 compare('paint',dir+'/brick.png')
 compare('undo',dir+'/brick.png')
 if(process.argv.includes('--reference')){
 view.close()
 for(const [name,cam] of [['front',front],['brick',detail],['inside',inside]]){
 const base=await run(null,'view',cam,'untouched-greggs',1600)
 fs.copyFileSync(base.pics[0],dir+'/'+name+'-reference.png')
 compare(name,dir+'/'+name+'-reference.png')
 if(name==='front'){fs.copyFileSync(base.pics[1],dir+'/sunset-reference.png');compare('sunset',dir+'/sunset-reference.png')}
 }
 const base=await run(painted,'view',detail,'greggs-repaint',1600)
 fs.copyFileSync(base.pics[0],dir+'/paint-reference.png')
 compare('paint',dir+'/paint-reference.png','repaint')
 }
 fs.writeFileSync(dir+'/results.json',JSON.stringify({timings,metrics},null,2))
 assert.ok(metrics[0].pixels>500000&&metrics[0].mean>1)
 assert.equal(metrics[1].pixels,0)
 // Separate launches can differ at a few pixels. Require >=99.9% exact RGB at 1600 x 900.
 for(const item of metrics.slice(2))assert.ok(item.pixels<=1440&&item.mean<.05,JSON.stringify(item))
}finally{view.close()}
