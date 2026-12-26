// A single in-flight frame gives the editor backpressure. Camera moves don't
// recompile geometry. The child never opens the game's pack, profile or saves.
import {shipPacket} from './ship.mjs'
import {renderCopy} from './surface-pack.mjs'
import fs from 'node:fs'
import path from 'node:path'
import net from 'node:net'
import {spawn} from 'node:child_process'
import {randomInt} from 'node:crypto'
import {streetData,streetDelta,rigData,rigDelta} from './native-delta.mjs'
import {vector} from './model.mjs'
import {placeAircraft} from './air.mjs'

export function validateView({width,height,light,from,to,lens}){
 if(![width,height].every(n=>Number.isInteger(n)&&n>=64&&n<=3840)||
 ![0,1,2].includes(light)||!vector(from)||!vector(to)||!Number.isFinite(lens)||lens<=.01||lens>=3||
 [...from,...to].some(v=>Math.abs(v)>1500)||Math.hypot(to[0]-from[0],to[2]-from[2])<.0001)throw Error('Invalid viewport camera')
}
const folder=path.resolve('native/run')
export class NativeView{
 session=null
 busy=false
 revision=0
 async draw(request){
 if(this.busy)throw Error('Frame already pending')
 validateView(request)
 const {doc,width,height,light,from,to,lens,solo}=request
 this.busy=true
 try{
 let s=this.session,delta=Buffer.alloc(0),palette=Buffer.alloc(0),ship=Buffer.alloc(0)
 if(doc){
 const {doc:copy,table}=renderCopy(doc,true)
 const rig=doc.slot!=null,data=rig?rigData(copy):streetData(copy)
 if(!s||s.rig!==rig||(!rig&&s.base.cuts!==data.cuts)){
 this.close()
 const base=rig?null:table.length?streetData(doc):data
 s=this.start(rig?fs.readFileSync('assets/bell.bwpack'):base.pack,width,height)
 s.rig=rig;s.base=base;s.previous=base;s.table=Buffer.alloc(0)
 }
 const profile=Buffer.from(shipPacket(doc))
 if(!profile.equals(s.ship||Buffer.alloc(0))){ship=profile.length?profile:Buffer.alloc(s.ship.length);s.ship=profile}
 if(!table.equals(s.table)){
 palette=table.length?table:Buffer.alloc(48)
 s.table=table
 }
 if(rig)delta=rigDelta(s.previous,data)
 else if(s.previous)delta=streetDelta(s.base,s.previous,data)
 s.previous=data
 s.owner=rig||doc.scene?0:doc.owner??63252
 }
 if(!s)throw Error('Viewport needs a document')
 const seq=++this.revision,head=Buffer.alloc(72)
 head.writeUInt32LE(ship.length,68)
 head.writeUInt32LE(palette.length,64)
 ;[seq,width,height,light].forEach((v,k)=>head.writeUInt32LE(v,k*4))
 ;[...from,...to,lens].forEach((v,k)=>head.writeFloatLE(v,16+k*4))
 head.writeUInt32LE(solo?s.owner:0,44)
 head.writeUInt32LE(delta.length,48)
 if(s.rig){
 head.writeUInt32LE(s.previous.slot+1,52)
 head.writeUInt32LE((s.previous.n|(s.previous.shaped?0x80000000:0))>>>0,56)
 head.writeFloatLE(s.previous.floor,60)
 }
 const reply=await new Promise((resolve,reject)=>{
 const timer=setTimeout(()=>s.fail(Error('Native renderer timed out')),45000)
 const message=Buffer.concat([head,ship,palette,delta])
 s.wait={resolve,reject,timer,message,reply:Buffer.allocUnsafe(16+width*height*4),offset:0}
 if(s.socket)s.socket.write(message)
 })
 if(reply.readUInt32LE()!==seq||reply.readUInt32LE(4)!==width||reply.readUInt32LE(8)!==height)throw Error('Viewport frame mismatch')
 return {rgba:reply.subarray(16),width,height,seq,draws:reply.readUInt32LE(12),pid:s.child.pid,bytes:delta.length,materialBytes:palette.length,patches:s.rig?undefined:delta.length/48}
 }catch(e){this.close();throw e}
 finally{this.busy=false}
 }
 start(pack,width,height){
  placeAircraft('native/run') // written only when it is missing, changed or of an older kind
 const token=randomInt(1,2147483647),pipe='\\\\.\\pipe\\bwstudio-'+process.pid+'-'+token
 const file=path.join(folder,'studio-view-'+process.pid+'-'+token+'.bwpack')
 const exe=path.join(folder,'StudioViewport07.exe')
 if(!fs.existsSync(exe))throw Error('Build StudioViewport07.exe to enable the native viewport')
 fs.writeFileSync(file,pack,{flag:'wx'})
 const s={file,server:net.createServer(),socket:null,wait:null,child:null}
 this.session=s
 s.fail=e=>{
 if(this.session===s)this.close(e)
 }
 s.server.on('error',s.fail)
 s.server.on('connection',socket=>{
 if(this.session!==s||s.socket){socket.destroy();return}
 s.socket=socket;s.server.close()
 socket.on('error',s.fail)
 socket.on('close',()=>s.fail(Error('Native renderer disconnected')))
 socket.on('data',chunk=>{
 const w=s.wait
 if(!w||w.offset+chunk.length>w.reply.length)return s.fail(Error('Unexpected native frame data'))
 chunk.copy(w.reply,w.offset);w.offset+=chunk.length
 if(w.offset===w.reply.length){
 clearTimeout(w.timer);s.wait=null;w.resolve(w.reply)
 }
 })
 if(s.wait)socket.write(s.wait.message)
 })
 s.server.listen(pipe,()=>{
 if(this.session!==s){s.server.close();return}
 const child=s.child=spawn(exe,['--test','--direct','--studio-pack','--studio-live='+process.pid,'--channel='+token,'--width='+width,'--height='+height],{cwd:folder,windowsHide:true,stdio:'ignore'})
 child.on('error',s.fail)
 child.on('exit',code=>{
 fs.rmSync(file,{force:true})
 s.fail(Error('Viewport process exited ('+code+'). See native/run/studio-view.log'))
 })
 })
 return s
 }
 close(e=Error('Viewport closed')){
 const s=this.session
 if(!s)return
 this.session=null
 if(s.wait){clearTimeout(s.wait.timer);s.wait.reject(e);s.wait=null}
 if(s.server.listening)s.server.close()
 s.socket?.destroy()
 if(s.child?.pid&&s.child.exitCode===null){
 const child=s.child
 const timer=setTimeout(()=>{if(child.exitCode===null)child.kill()},1200)
 timer.unref()
 }
 try{fs.rmSync(s.file,{force:true})}catch{} // file can still be open until child exits
 }
}
