import {Vector3} from 'three'
import {displayBlock} from './rig-space.mjs'
import {bounds} from './model.mjs'

// Three retains camera controls and picking. The visible pixels come directly
// from the native back buffer, with a separate removable selection outline.
export function liveCanvas(el,refresh){
 const state=document.getElementById('nativeState'),tools=document.getElementById('liveTools')
 const image=document.createElement('canvas'),lines=document.createElement('canvas')
 image.id='nativeImage';lines.id='nativeSelection'
 const ctx=image.getContext('2d',{alpha:false}),pen=lines.getContext('2d')
 el.append(image,lines)
 const api=window.studio
 let current=null,shown=null,sent=null,pending=false,requested=false,timer,offTimer,failed=false
 function label(text,ready=false){
 state.textContent=text;state.classList.toggle('ready',ready)
 }
 function display(on){
 image.hidden=lines.hidden=!on
 const changed=on!==el.classList.contains('nativeFrame')
 el.classList.toggle('nativeFrame',on)
 if(changed)refresh()
 }
 function outline(){
 pen.clearRect(0,0,lines.width,lines.height)
 if(!current?.selection.size)return
 const rows=current.doc.blocks.filter(b=>current.selection.has(b.id))
 if(!rows.length)return
 const {lo,hi}=bounds(rows.map(b=>displayBlock(b,current.doc.slot))),points=[]
 for(let i=0;i<8;i++){
 const a=new Vector3(i&1?hi[0]:lo[0],i&2?hi[1]:lo[1],i&4?hi[2]:lo[2]).project(current.camera)
 points.push(a.z<=1&&a.z>=-1?[(a.x+1)*lines.width/2,(1-a.y)*lines.height/2]:null)
 }
 pen.beginPath()
 for(let i=0;i<8;i++)for(const j of [1,2,4])if(!(i&j)&&points[i]&&points[i|j]){
 pen.moveTo(...points[i]);pen.lineTo(...points[i|j])
 }
 pen.lineJoin='round';pen.lineWidth=4;pen.strokeStyle='#091616a0';pen.stroke()
 pen.lineWidth=2;pen.strokeStyle='#71ffcd';pen.stroke()
 }
 function release(){
 sent=shown=null;failed=false;api('stop-native')
 }
 function off(reason=''){
 current=null;shown=null;display(false)
 tools.hidden=!reason
 if(reason)label(reason)
 if(!offTimer)offTimer=setTimeout(()=>{offTimer=0;if(!current)release()},15000)
 }
 function queue(){
 if(pending||requested||!current||failed)return
 requested=true
 requestAnimationFrame(()=>{requested=false;send()})
 }
 async function send(){
 if(!current||pending||failed)return
 const job=current
 if(shown&&shown.key===job.key&&shown.doc===job.doc){outline();return}
 pending=true
 timer=setTimeout(()=>{if(current&&!shown){display(false);label(sent?'Updating scene…':'Loading engine…')}},180)
 try{
 const frame=await api('render-native',{...job.request,doc:job.doc===sent?undefined:job.doc})
 sent=job.doc
 if(!current||current.session!==job.session||current.request.solo!==job.request.solo||current.request.light!==job.request.light)return
 const {width,height,rgba}=frame
 if(image.width!==width||image.height!==height){
 image.width=lines.width=width;image.height=lines.height=height
 }
 const pixels=new Uint8ClampedArray(rgba.buffer,rgba.byteOffset,rgba.byteLength)
 ctx.putImageData(new ImageData(pixels,width,height),0,0)
 shown=job;display(true)
 image.dataset.sequence=String(frame.seq)
 image.dataset.worker=String(frame.pid)
 image.dataset.ready=String(current.key===job.key&&current.doc===job.doc)
 state.title=width+' × '+height+' · '+frame.draws.toLocaleString()+' native draws · Click to reload'
 label('●  Native',true);outline()
 }catch(e){
 sent=shown=null;display(false)
 if(current&&current.doc===job.doc){failed=true;state.title=e.message;label('Retry native');console.warn(e.message)}
 }finally{
 clearTimeout(timer);pending=false
 if(current&&current!==job)queue()
 }
 }
 function update(doc,camera,selection,request,session){
 clearTimeout(offTimer);offTimer=0;tools.hidden=false
 const key=JSON.stringify(request)
 if(!current||current.session!==session){display(false);shown=null;failed=false;label(sent?'Updating scene…':'Loading engine…')}
 if(current?.doc!==doc)failed=false
 current={doc,camera,selection,request,key,session}
 if(!shown||key!==shown.key||shown.doc!==doc)image.dataset.ready='false'
 if(shown&&shown.doc===doc&&shown.key===key&&!pending){outline();return}
 queue()
 }
 state.onclick=()=>{
 if(!current||pending)return
 release();display(false);label('Loading engine…');queue()
 }
 async function settled(){
 const start=performance.now()
 while(current&&(pending||requested||!shown||shown.doc!==current.doc||current.key!==shown.key)){
 if(failed||performance.now()-start>47000)throw Error(state.title||'Native frame unavailable')
 await new Promise(r=>setTimeout(r,35))
 }
 // Frame data can arrive before Chromium has presented the canvas.
 if(current)await new Promise(resolve=>requestAnimationFrame(()=>requestAnimationFrame(resolve)))
 }
 display(false)
 return {off,update,settled}
}
