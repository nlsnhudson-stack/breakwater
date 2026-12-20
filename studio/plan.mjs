import {architecture,linear,tools,stairwell} from './architecture.mjs'
import {bounds} from './model.mjs'

export function floorPlan(root,{get,commit,undo,redo,focus,clip,finish}){
 const $=id=>root.querySelector('#'+id),modal=root.closest('dialog')
 modal.classList.add('architect')
 root.innerHTML=`<div class="draught">
 <div class="planbar"><b>Level</b><select id="storey"></select><label>Base <input type="number" id="datum" step=".05"> m</label>
 <label>Snap <select id="spacing"><option value=".025">25 mm</option><option value=".05">50 mm</option><option value=".1" selected>100 mm</option><option value=".25">250 mm</option><option value=".5">500 mm</option></select></label>
 <label><input type="checkbox" id="trace"> Trace below</label><div class="grow"></div>
 <button id="fitplan">Fit</button><button id="prior">Undo</button><button id="next">Redo</button></div>
 <div class="planrail"><h3>Tools</h3><div id="pens"></div>
 <h3>Construction</h3><label>Group name<input id="groupName" maxlength="48" placeholder="Auto"></label>
 <label>Height · m<input id="wallH" type="number" min=".1" step=".05" value="3"></label>
 <label>Thickness · m<input id="wallT" type="number" min=".03" step=".01" value=".18"></label>
 <div id="openings"><label>Opening width · m<input id="opening" type="number" step=".05" value="1.12"></label>
 <label>Clear height · m<input id="head" type="number" step=".05" value="2.18"></label>
 <label>Sill · m<input id="sill" type="number" step=".05" value="0"></label></div>
 <p id="hint"></p></div>
 <div class="planpad"><canvas id="drawing"></canvas></div>
 <div class="proof"><h3>3D section <input id="clipplan" aria-label="Section height" type="range" value="68" min="5" max="100"><button id="refit">Focus floor</button></h3><div id="modelView"></div>
 <div class="planread"><b id="measure"></b><p id="planmsg"></p><div class="row"><button id="cancelPlan">Clear</button><button id="place" class="accent">Build</button></div></div></div>
 <div class="planfoot"><span id="coords"></span><span id="scale"></span><span>Wheel to zoom　·　Right drag to pan</span></div></div>`
 const canvas=$('drawing'),ctx=canvas.getContext('2d')
 const stage=document.getElementById('stage'),marker=document.createComment('return viewport')
 stage.before(marker);$('modelView').append(stage)
 let tool='Select',level=0,centre=[0,0],zoom=38,draft,selected=[],pan,start,W,H
 const levelOf=b=>b.level??b.floor??0
 const layers=()=>get().blocks.filter(b=>levelOf(b)===level)
 const plane=()=>+$('datum').value
 const datum=new Map()
 for(let n=-1;n<=7;n++){
 const b=get().blocks.filter(b=>levelOf(b)===n)
 const label=n<0?'Basement':n===0?'Ground floor':'Level '+n
 $('storey').add(new Option(label+(b.length?'  ·  '+b.length:''),n))
 }
 $('storey').value=0
 function defaults(){
 const list=layers(),slab=list.filter(b=>b.s[0]*b.s[2]>8&&b.s[1]<=.35&&b.mat===0).sort((a,b)=>b.s[0]*b.s[2]-a.s[0]*a.s[2])[0]
 const y=slab?slab.p[1]+slab.s[1]/2:level*3
 $('datum').value=datum.get(level)??+y.toFixed(3)
 }
 function choose(name){
 tool=name;clear();focus(level,[])
 for(const button of $('pens').children)button.classList.toggle('on',button.textContent===tool)
 $('openings').hidden=!['Window','Doorway','Room'].includes(tool)
 $('opening').value=tool==='Window'?1.55:1.12
 $('sill').value=tool==='Window'?.86:0
 $('head').value=tool==='Window'?1.46:2.18
 $('hint').textContent=({Select:'Click a part to select the assembly. Delete removes authored elements.',Stairwell:'Drag an opening inside one concrete floor slab. Check the base height and trace below to line it up.',Room:'Drag a footprint. The doorway faces +Z. Set opening width to zero for a closed room.',Cellar:'Draw below ground. The slab opens the street soil. Cut the floor above separately.',Stairs:'Drag from bottom to top along the longer side. Height sets total rise.',Kitchen:'Drag a 0.5–1.2 m deep counter. Front faces +Z.',Floor:'The slab ends at the base height.',Pipe:'Set the base to the height of the pipe.',Cable:'Set the base to the height of the cable.'})[name]??(linear.includes(name)?'Drag along X or Z. The line snaps to its nearest axis.':'Drag opposite corners to preview the footprint.')
 canvas.style.cursor=name==='Select'?'default':'crosshair'
 }
 for(const kind of ['Select',...tools,'Stairwell']){
 const button=document.createElement('button');button.textContent=kind;button.onclick=()=>choose(kind);$('pens').append(button)
 }
 function fit(){
 const rows=get().blocks,{c,s}=bounds(rows)
 centre=[c[0],c[2]];zoom=Math.min((W-66)/Math.max(8,s[0]),(H-66)/Math.max(8,s[2]));draw()
 }
 const sx=x=>W/2+zoom*(x-centre[0]),sz=z=>H/2+zoom*(z-centre[1])
 const metres=e=>[centre[0]+(e.offsetX-W/2)/zoom,centre[1]+(e.offsetY-H/2)/zoom]
 const snap=p=>p.map(v=>+(Math.round(v/+$('spacing').value)*+$('spacing').value).toFixed(4))
 function draw(){
 ctx.fillStyle='#131c24';ctx.fillRect(0,0,W,H)
 const spacing=+$('spacing').value
 for(const step of [spacing,1,5]){
 if(step*zoom<7)continue
 ctx.strokeStyle=step<1?'#1c2833':step===1?'#2b3d49':'#3e525f'
 ctx.beginPath()
 for(let x=Math.floor((centre[0]-W/2/zoom)/step)*step;sx(x)<W;x+=step){ctx.moveTo(sx(x),0);ctx.lineTo(sx(x),H)}
 for(let z=Math.floor((centre[1]-H/2/zoom)/step)*step;sz(z)<H;z+=step){ctx.moveTo(0,sz(z));ctx.lineTo(W,sz(z))}
 ctx.stroke()
 }
 const ids=new Set(selected.map(b=>b.id))
 function render(blocks,ghost=false,light=false){
 const high=plane()+2.24
 for(const b of blocks.slice().sort((a,b)=>a.p[1]-b.p[1])){
 const [x,y,z]=b.p,[w,h,d]=b.s
 if(y-h/2>high&&!light&&!b.part.endsWith('Run'))continue
 const slab=w*d>6&&h<.4,active=light||ids.has(b.id)
 ctx.globalAlpha=ghost?.135:active?.9:slab?.13:.81
 ctx.fillStyle=active?'#7aefcc':b.mat===5?'#7ac9ed':b.mat===3?'#d89b7b':b.mat===6?'#b79063':b.color
 ctx.fillRect(sx(x-w/2),sz(z-d/2),Math.max(1,w*zoom),Math.max(1,d*zoom))
 ctx.strokeStyle=active?'#aaffeb':slab?'#acced0':'#19232a'
 ctx.strokeRect(sx(x-w/2),sz(z-d/2),w*zoom,d*zoom)
 }
 ctx.globalAlpha=1
 }
 if($('trace').checked)render(get().blocks.filter(b=>levelOf(b)===level-1),true)
 render(layers())
 if(draft){
 const {a,b}=draft,dx=Math.abs(b[0]-a[0]),dz=Math.abs(b[1]-a[1])
 if(draft.blocks)render(draft.blocks,false,true)
 ctx.strokeStyle=draft.blocks?'#89f4d2':'#f49773';ctx.setLineDash([5,4])
 ctx.strokeRect(sx(a[0]),sz(a[1]),(b[0]-a[0])*zoom,(b[1]-a[1])*zoom);ctx.setLineDash([])
 ctx.fillStyle=ctx.strokeStyle;ctx.font='bold 13px Consolas'
 if(dx)ctx.fillText(dx.toFixed(2)+' m',sx((a[0]+b[0])/2)-22,sz(Math.min(a[1],b[1]))-9)
 if(dz)ctx.fillText(dz.toFixed(2)+' m',sx(Math.max(a[0],b[0]))+9,sz((a[1]+b[1])/2))
 }
 ctx.font='12px Consolas';ctx.fillStyle='#b3c5cf';ctx.fillText('−Z ↑',15,23)
 const u=zoom>110?.5:zoom<28?5:1
 ctx.fillRect(17,H-23,u*zoom,2);ctx.fillText(u+' m',17,H-31)
 $('scale').textContent=layers().length.toLocaleString()+' blocks on this level'
 }
 function clear(){
 for(const option of $('storey').options){
 const count=get().blocks.filter(b=>levelOf(b)===+option.value).length
 option.text=option.text.split(' ·')[0].trim()+(count?' · '+count:'')
 }
 draft=null;selected=[];start=null;draw()
 $('measure').textContent=$('storey').selectedOptions[0].text.split(' ·')[0]
 $('planmsg').textContent=tool==='Select'?'Pick an assembly on the plan.':'Drag on the plan to preview '+tool.toLowerCase()+'.'
 $('place').disabled=true;$('place').textContent=tool==='Select'?'Delete':'Build'
 }
 function preview(){
 if(!draft)return
 const {a,b}=draft,w=Math.abs(a[0]-b[0]),d=Math.abs(a[1]-b[1])
 const spec={op:'architecture',kind:tool,part:$('groupName').value.trim()||tool,a,b,height:+$('wallH').value,base:plane(),floor:level,thickness:+$('wallT').value,axis:w>d?0:2}
 if(!$('openings').hidden)spec.openings=tool==='Room'&&+$('opening').value===0?[]:[{width:+$('opening').value,clear:+$('head').value,sill:+$('sill').value}]
 $('measure').textContent=linear.includes(tool)?Math.max(w,d).toFixed(2)+' m':w.toFixed(2)+' × '+d.toFixed(2)+' m   ·   '+(w*d).toFixed(2)+' m²'
 try{
 if(tool==='Cellar'&&(level!==-1||plane()>=0))throw Error('Choose Basement with a negative base first.')
 draft.blocks=tool==='Stairwell'?stairwell(get(),spec).blocks:architecture(spec);draft.cmd=spec
 $('planmsg').textContent=draft.blocks.length+' blocks ready. Build to add to the project.'
 }catch(e){draft.blocks=null;$('planmsg').textContent=e.message}
 $('place').disabled=!draft.blocks;draw()
 if(!start)focus(level,[],true,draft.blocks&&tool!=='Stairwell'?draft.blocks:[])
 }
 canvas.oncontextmenu=e=>e.preventDefault()
 canvas.onpointerdown=e=>{
 if(e.isTrusted)canvas.setPointerCapture(e.pointerId)
 if(e.button===2){pan=[e.offsetX,e.offsetY,...centre];return}
 if(tool==='Select'){
 const [x,z]=metres(e),b=layers().filter(b=>(b.p[1]-b.s[1]/2<=plane()+2.24||b.part.endsWith('Run'))&&Math.abs(x-b.p[0])<=b.s[0]/2+.015&&Math.abs(z-b.p[2])<=b.s[2]/2+.015).sort((a,b)=>b.p[1]-a.p[1])[0]
 clear();if(!b)return
 selected=b.assembly?layers().filter(row=>row.assembly===b.assembly):[b]
 $('measure').textContent=b.part;$('planmsg').textContent=selected.length+' selected · '+(b.id.startsWith('r')?'Native part. Use Inspect for editing.':'Authored geometry.')
 $('place').disabled=b.id.startsWith('r');draw();focus(level,selected);return
 }
 start=snap(metres(e));selected=[];draft={a:start,b:start}
 }
 canvas.onpointermove=e=>{
 const p=snap(metres(e));$('coords').textContent='X  '+p[0].toFixed(3)+'    Z  '+p[1].toFixed(3)+' m'
 if(pan){centre=[pan[2]-(e.offsetX-pan[0])/zoom,pan[3]-(e.offsetY-pan[1])/zoom];draw()}
 else if(start){
 if(linear.includes(tool)){const i=Math.abs(p[0]-start[0])>Math.abs(p[1]-start[1])?1:0;p[i]=start[i]}
 draft.b=p;preview()
 }
 }
 canvas.onpointerup=e=>{if(start)canvas.onpointermove(e);start=pan=null;if(draft)preview()}
 canvas.onpointercancel=()=>{pan=null;clear()}
 canvas.onwheel=e=>{
 e.preventDefault();const a=metres(e);zoom=Math.max(5,Math.min(450,zoom*Math.exp(-e.deltaY*.001)));const b=metres(e)
 centre=centre.map((v,i)=>v+a[i]-b[i]);draw()
 }
 $('place').onclick=()=>{
 try{
 commit(tool==='Select'?{op:'delete',where:{ids:selected.map(b=>b.id)}}:draft.cmd)
 clear();focus(level,[],true);$('planmsg').textContent='Applied to project. Undo is available.'
 }catch(e){$('planmsg').textContent=e.message}
 }
 $('storey').onchange=()=>{level=+$('storey').value;defaults();clear();focus(level,[],true)}
 $('datum').onchange=()=>{datum.set(level,plane());preview();draw()}
 for(const input of root.querySelectorAll('.planrail input'))input.oninput=preview
 $('trace').onchange=draw;$('fitplan').onclick=fit;$('cancelPlan').onclick=()=>{clear();focus(level,[])}
 $('prior').onclick=()=>{undo();clear();focus(level,[],true)}
 $('next').onclick=()=>{redo();clear();focus(level,[],true)}
 $('clipplan').oninput=()=>clip(+$('clipplan').value/100)
 $('refit').onclick=()=>focus(level,[],true)
 function resize(){
 W=canvas.parentElement.clientWidth;H=canvas.parentElement.clientHeight
 canvas.width=W*devicePixelRatio;canvas.height=H*devicePixelRatio
 ctx.scale(devicePixelRatio,devicePixelRatio);draw()
 }
 const observer=new ResizeObserver(resize);observer.observe(canvas.parentElement)
 modal.addEventListener('close',()=>{
 observer.disconnect();marker.replaceWith(stage);modal.classList.remove('architect')
 finish(selected)
 },{once:true})
 defaults();resize();fit();choose('Select');focus(level,[],true)
}
