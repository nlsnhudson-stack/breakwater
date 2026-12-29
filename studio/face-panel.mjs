import {figureStage} from './figure-stage.mjs'
import {dress,seedOf} from './people/looks.mjs'
import {stance,clamp} from './skeleton.mjs'
import {designs,emotions,expression,muscles,performancePose} from './face-rig.mjs'

const features={width:'Head width',height:'Head length',jaw:'Jaw width',chin:'Chin length',nose:'Nose size',cheek:'Cheeks',brows:'Brow weight',eye:'Iris size',freckles:'Freckles',beard:'Stubble'}
const labels=['Open mouth','Mouth corners','Brow height','Brow angle','Eyelids','Look across','Look up','Asymmetry','Clench']
export const archive='breakwater.faces.v1'
export function fresh(name){
 const base=designs[name],ref=dress(seedOf(base.seed),'civilian')
 const shape={...base,width:0,height:0,hair:ref.locks,specs:ref.kit.has('Specs'),colours:{...ref.colour}}
 return {name,shape,poses:Object.fromEntries(emotions.map(e=>[e,performancePose(name,e)]))}
}

export async function facePanel(root,{api}){
 const modal=root.closest('dialog')
 modal.classList.add('portraits')
 root.innerHTML='<div class="fc-loading">Loading Studio people…</div>'
 const stages=[]
 let closed=false,resize,frame
 modal.addEventListener('close',()=>{
  closed=true;cancelAnimationFrame(frame)
  resize?.disconnect()
  stages.forEach(s=>s.close())
  modal.classList.remove('portraits')
 },{once:true})
 const bytes=await api('people-file')
 if(closed||!root.querySelector('.fc-loading'))return
 const buf=bytes.buffer.slice(bytes.byteOffset,bytes.byteOffset+bytes.byteLength)
 root.innerHTML=`
 <section class="fc-view">
  <div class="fc-bar"><select aria-label="Head design" id="fc-design"></select><span class="fc-fill"></span><button data-angle="0">Front</button><button data-angle=".61">¾ view</button><button data-angle="1.57">Profile</button></div>
  <div class="fc-pair"><div><canvas aria-label="Original Studio face"></canvas><b>Original</b></div><div><canvas aria-label="Edited face"></canvas><b id="fc-name"></b></div></div>
  <div class="fc-bar fc-moods"></div>
  <div class="fc-bar fc-low"><span>Drag to rotate · Scroll to zoom</span><span class="fc-fill"></span><button id="fc-play">Play reaction</button><button id="fc-sheet">Export comparison</button></div>
 </section>
 <aside class="fc-edit">
  <div class="fc-bar"><button id="fc-form">Head shape</button><button id="fc-pose">Expression</button></div>
  <div id="fc-sliders"></div>
  <div class="fc-save">
   <div class="fc-bar"><input aria-label="Design name" id="fc-title" maxlength="32"><button class="accent" id="fc-save">Save copy</button></div>
   <div class="fc-bar"><button id="fc-publish" class="accent">Save to game</button><button id="fc-restore">Restore original</button></div>
   <div class="fc-bar"><button id="fc-reset">Reset</button><span id="fc-state"></span></div>
  </div>
 </aside>`
 const $=s=>root.querySelector(s),all=s=>[...root.querySelectorAll(s)]
 const canvases=all('canvas')
 for(const c of canvases)stages.push(figureStage(c,buf))
 let design=fresh('Rowan'),mood='Normal',editingPose=false,angle=.14,pitch=.04,zoom=1,drag,saved=[]
 try{saved=JSON.parse(localStorage.getItem(archive)||'[]');if(!Array.isArray(saved))saved=[]}catch{}
 const select=$('#fc-design'),title=$('#fc-title'),state=$('#fc-state')
 function options(){
  select.replaceChildren()
  for(const name of Object.keys(designs))select.add(new Option(name,name))
  saved.forEach((d,i)=>select.add(new Option('Saved · '+d.name,'@'+i)))
 }
 let amount=1
 function pose(i){
  const target=i?design.poses[mood]:expression(mood,true)
  const s=stance(),start=i?design.poses.Normal:expression('Normal',true)
  // Eyes locate danger before the jaw and the wider expression settle.
  const alarm=mood==='Fear'||mood==='Shock'||mood==='Hurt'
  for(const key of muscles){
   const lead=key==='gaze'||key==='above'?3:key==='brow'||key==='slant'?1.7:1
   const mix=alarm?Math.min(1,amount*lead):amount
   s[key]=start[key]+mix*(target[key]-start[key])
  }
  if(alarm&&amount>0&&amount<1){
   const blink=Math.min(1,amount/.038)*clamp((.18-amount)/.10,0,1)
   s.lids+=(1-s.lids)*blink
   s.nod=.09*Math.sin(Math.PI*amount)
   s.mouth=clamp(s.mouth+.11*Math.sin(Math.PI*amount),0,1)
  }
  return s
 }
 function react(){
  cancelAnimationFrame(frame)
  const start=performance.now()
  const tick=now=>{
   if(closed)return
   const t=clamp((now-start-240)/720,0,1)
   amount=t*t*(3-2*t);paint()
   if(t<1)frame=requestAnimationFrame(tick)
   else frame=null
  }
  tick(start)
 }
 function paint(){
  const {shape}=design,person=dress(seedOf(shape.seed),'civilian')
  const ratio=canvases[0].clientHeight/Math.max(1,canvases[0].clientWidth)
  const camera={yaw:angle,pitch,far:zoom*Math.max(.88,.60*ratio)*person.tall,at:[.018,1.658*person.tall,0],portrait:true}
  stages.forEach((stage,i)=>{
   stage.begin(camera)
   stage.figure({seed:shape.seed,stance:pose(i),design:i?shape:null})
  })
  $('#fc-play').disabled=mood==='Normal'
  $('#fc-name').textContent=title.value.trim()||design.name
  for(const b of all('[data-angle]'))b.setAttribute('aria-pressed',Math.abs(+b.dataset.angle-angle)<.01)
  for(const b of all('[data-emotion]'))b.setAttribute('aria-pressed',b.dataset.emotion===mood)
 }
 function sliders(){
  const group=$('#fc-sliders');group.replaceChildren()
  $('#fc-form').setAttribute('aria-pressed',!editingPose)
  $('#fc-pose').setAttribute('aria-pressed',editingPose)
  const obj=editingPose?design.poses[mood]:design.shape
  const entries=editingPose?muscles.map((m,i)=>[m,labels[i]]):Object.entries(features)
  if(!editingPose){
   const row=document.createElement('div');row.className='fc-looks'
   const hair=document.createElement('select')
   hair.setAttribute('aria-label','Hairstyle')
   for(const style of ['','Buzz','Crop','Quiff','Side','Receding','Curls','Long','Wavy','Bob','Bun','PonyTail','Afro','Mohawk'])hair.add(new Option(style||'Bald',style))
   hair.value=obj.hair??''
   const specs=document.createElement('button');specs.textContent='Glasses'
   specs.setAttribute('aria-pressed',obj.specs)
   const change=()=>{state.textContent='Unsaved changes';paint()}
   hair.onchange=()=>{obj.hair=hair.value;change()}
   specs.onclick=()=>{obj.specs=!obj.specs;specs.setAttribute('aria-pressed',obj.specs);change()}
   row.append(hair,specs);group.append(row)
   const colours=document.createElement('div');colours.className='fc-colours'
   for(const key of ['Skin','Hair','Eye']){
    const label=document.createElement('label'),input=document.createElement('input')
    input.type='color';input.value='#'+obj.colours[key].toString(16).padStart(6,'0')
    input.oninput=()=>{obj.colours[key]=parseInt(input.value.slice(1),16);if(key==='Hair')obj.colours.Brow=obj.colours.Hair;change()}
    label.append(input,key);colours.append(label)
   }
   group.append(colours)
  }
  for(const [key,text] of entries){
   const label=document.createElement('label'),out=document.createElement('output'),input=document.createElement('input')
   label.append(text,out,input);group.append(label)
   input.type='range';input.min=['freckles','beard','mouth','clench'].includes(key)?0:-100;input.max=100
   input.value=Math.round(obj[key]*100);out.value=input.value
   input.oninput=()=>{obj[key]=input.valueAsNumber/100;out.value=input.value;state.textContent='Unsaved changes';paint()}
  }
 }
 function baseName(){return Object.keys(designs).find(n=>designs[n].seed===design.shape.seed)}
 async function publish(restore){
  const item=structuredClone(design)
  item.name=title.value.trim()||baseName()
  const buttons=[$('#fc-publish'),$('#fc-restore')]
  buttons.forEach(b=>b.disabled=true)
  state.textContent='Updating game…'
  try{
   const name=await api('publish-face',{design:item,restore})
   if(!restore&&JSON.stringify(item)!==JSON.stringify(saved[0])){
    if(!saveCopy(item)){state.textContent='In game, but Studio copy failed';return}
   }
   state.textContent=name+(restore?' restored in game':' saved to game')
  }catch{state.textContent='Game save failed. Check the game folder.'}
  finally{buttons.forEach(b=>b.disabled=false)}
 }
 $('#fc-publish').onclick=()=>publish(false)
 $('#fc-restore').onclick=()=>publish(true)
 function update(){
  cancelAnimationFrame(frame);amount=1
  design=select.value.startsWith('@')?structuredClone(saved[+select.value.slice(1)]):fresh(select.value)
  $('#fc-publish').title='Update all '+baseName()+' NPCs in Breakwater'
  $('#fc-restore').title='Restore the built-in '+baseName()+' head in Breakwater'
  title.value=design.name;state.textContent='Editing '+baseName()+' NPCs';sliders();paint()
 }
 options();select.onchange=update;title.oninput=paint
 for(const e of emotions){
  const b=document.createElement('button');b.dataset.emotion=e;b.textContent=e
  b.onclick=()=>{cancelAnimationFrame(frame);amount=1;mood=e;sliders();paint()};$('.fc-moods').append(b)
 }
 $('#fc-form').onclick=()=>{editingPose=false;sliders()}
 $('#fc-pose').onclick=()=>{editingPose=true;sliders()}
 $('#fc-reset').onclick=update
 function saveCopy(item){
  const list=[item,...saved]
  try{localStorage.setItem(archive,JSON.stringify(list))}catch{return false}
  saved=list;options();select.value='@0'
  return true
 }
 $('#fc-save').onclick=()=>{
  const name=title.value.trim()
  if(!name){state.textContent='Enter a name';return}
  const item=structuredClone(design);item.name=name
  if(!saveCopy(item)){state.textContent='Could not save';return}
  update();state.textContent='Saved in Studio'
 }
 for(const b of all('[data-angle]'))b.onclick=()=>{angle=+b.dataset.angle;pitch=.02;zoom=1;paint()}
 for(const c of canvases){
  c.onpointerdown=e=>{drag=[e.clientX,e.clientY,angle,pitch];c.setPointerCapture(e.pointerId)}
  c.onlostpointercapture=()=>{drag=null}
  c.onpointermove=e=>{if(!drag)return;angle=drag[2]-(e.clientX-drag[0])*.012;pitch=clamp(drag[3]+(e.clientY-drag[1])*.008,-.8,.8);paint()}
  c.onwheel=e=>{e.preventDefault();zoom=clamp(zoom*Math.exp(e.deltaY*.001),.56,1.7);paint()}
 }
 $('#fc-play').onclick=react
 function sheet(){
  cancelAnimationFrame(frame);amount=1
  const old=mood,oldZoom=zoom,canvas=document.createElement('canvas'),ctx=canvas.getContext('2d')
  const w=490,h=540
  zoom=Math.max(zoom,1)
  canvas.width=3*w+80;canvas.height=h*2+208
  ctx.fillStyle='#13191f';ctx.fillRect(0,0,canvas.width,canvas.height)
  ctx.font='600 31px Segoe UI';ctx.fillStyle='#eee';ctx.fillText('Breakwater Studio    /    '+$('#fc-name').textContent,30,49)
  ctx.font='600 20px Segoe UI';ctx.fillStyle='#89e6c8'
  for(const [j,e] of ['Normal','Fear','Hurt'].entries()){
   mood=e;paint()
   const x=30+j*(w+10)
   ctx.fillText(e.toUpperCase(),x,94)
   for(const [i,c] of canvases.entries()){
    const y=111+i*(h+42),s=Math.max(w/c.width,h/c.height)
    ctx.save();ctx.beginPath();ctx.rect(x,y,w,h);ctx.clip()
    ctx.drawImage(c,x+(w-s*c.width)/2,y+(h-s*c.height)/2,s*c.width,s*c.height)
    ctx.restore();ctx.fillStyle=i?'#89e6c8':'#a7b7c6';ctx.fillText(i?'Design':'Original',x,y+h+26)
   }
  }
  mood=old;zoom=oldZoom;paint();return canvas.toDataURL()
 }
 $('#fc-sheet').onclick=()=>{const a=document.createElement('a');a.href=sheet();a.download='Breakwater-'+design.name+'.png';a.click()}
 resize=new ResizeObserver(paint);resize.observe($('.fc-pair'));update()
 return {sheet}
}
