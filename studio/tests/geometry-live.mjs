import fs from 'node:fs'
import assert from 'node:assert/strict'
import {NativeView} from '../native-view.mjs'
import {loadBell} from '../store.mjs'
import {sub} from '../model.mjs'
const view=new NativeView(),original=loadBell(63001)
const dir='review/phase1',results=[]
fs.mkdirSync(dir,{recursive:true})
const camera={from:[-22.6,5.76,-5.4],to:[-24.7,5.29,-8.83],lens:.49,width:1280,height:720,light:0}
let ref,worker
async function check(name,doc){
 const start=performance.now()
 const {rgba,pid,patches}=await view.draw({...camera,doc})
 const ms=Math.round(performance.now()-start)
 worker??=pid;ref??=rgba
 let changed=0
 for(let k=0;k<ref.length;k+=4)if(ref.readUInt32LE(k)!==rgba.readUInt32LE(k))changed++
 const metric={name,pid,patches,changed,ms};results.push(metric);console.log(metric)
 assert.equal(pid,worker)
 assert.ok(name==='start'||name==='undo'?changed<80:changed>500,name)
}
try{
 await check('start',original)
 for(const op of ['move','resize','delete','add']){
 const d=structuredClone(original)
 if(op==='add')d.blocks.push({id:'added',part:'Panel',color:'#b62328',mat:4,p:sub([-23.85,5.45,-7.45],d.origin),s:[1.7,1,.23]})
 if(op==='delete')d.blocks=d.blocks.filter(b=>b.mat!==3)
 for(const b of d.blocks)if(b.mat===3){
 if(op==='move')b.p[2]-=.38
 if(op==='resize')b.s[1]*=.55
 }
 await check(op,d)
 await check('undo',original)
 }
 fs.writeFileSync(dir+'/street.json',JSON.stringify(results,null,2))
}finally{view.close()}
