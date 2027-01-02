import {cabinPanel} from './cabin-tools.mjs'
import {newShip,shipFields,validateShip} from './ship.mjs'
import {componentBlocks,faces,patterns,closeups,variation,alignment} from './detail.mjs'
import {workshopPanel} from './workshop-panel.mjs'
import {builderPanel} from './builder-panel.mjs'
import {learn,newMaster,openMaster,masterFrom,outdated} from './masters.mjs'
import {floorPlan} from './plan.mjs'
import {mapMaker} from './mapmaker.mjs'
import {movePanel} from './move-panel.mjs'
import {facePanel} from './face-panel.mjs'
import {newMap,drawRoad,checkMap} from './maps.mjs'
import {vehiclePanel} from './vehicle-panel.mjs'
import {shipPanel} from './ship-panel.mjs'
import {setOwnShips} from './ships.mjs'
import {setMade,madeVehicles,mapVehicle,madeLimit} from './maps.mjs'
import {carriages,setCarriages} from './trains.mjs'
import {inspect,calibration} from './quality.mjs'
import {presets,forms} from './craft.mjs'
import {viewport} from './viewport.mjs'
import {materials,palette,add,sub,mul,xyz,bounds,check,project,transact,audit,skins} from './model.mjs'
import {kit,kits} from './kits.mjs'
const $=id=>document.getElementById(id),api=window.studio,el=(tag,t)=>{const e=document.createElement(tag);e.textContent=t;return e}
const sleep=n=>new Promise(r=>setTimeout(r,n)),status=t=>$('status').textContent=t
let lastFace='Front'
let doc,initial,source=0,mode=0,library=[],sel=new Set(),hidden=new Set(),undo=[],redo=[],tool='select',paint='#a7332d',mat=4,changed=false,busy=false,clipboard,modeCmd='',section=false
function error(e){status(e.message||e);console.error(e.stack||e);if(initial?.hidden)api('complete',{error:e.stack||String(e)})}
window.onunhandledrejection=e=>error(e.reason)
window.onerror=m=>error(m)
function click(id,fn){$(id).onclick=fn}
function tabs(id,items,selected,act){
 $(id).replaceChildren(...items.map((t,i)=>{let b=el('button',t);b.classList.toggle('on',selected===i);b.onclick=()=>act(i);return b}))
}
function list(id,label,num,fn,on,color){
 let b=el('button',''),dot=el('span','')
 dot.className='dot';dot.style.background=color||'#728395';b.append(dot,el('span',label),el('small',num))
 b.title=label;b.classList.toggle('on',!!on);b.onclick=fn;$(id).append(b)
}
const picked=()=>doc.blocks.filter(b=>sel.has(b.id)),q=()=>({ids:Array.from(sel)})
const vp=viewport($('stage'),(b,shift,point,normal)=>{
 if($('modal').classList.contains('architect'))return
 if(tool==='draw'&&point){
 const size=+$('snap').value
 let p=xyz(i=>Math.round(point[i]/size)*size)
 if(b){for(let i=0;i<3;i++)if(normal[i])p[i]=b.p[i]+normal[i]*(b.s[i]+size)/2}
 else p[1]=size/2
 apply({op:'add',p,s:[size,size,size],color:paint,mat,part:'Brush'})
 }else if(tool==='paint'&&b)apply({op:'set',where:{id:b.id},color:paint,mat})
 else if(tool==='erase'&&b)apply({op:'delete',where:{id:b.id}})
 else{
 if(!shift)sel.clear()
 if(b&&doc.scene&&doc.blocks.length>25000&&!shift){sel=new Set(doc.blocks.filter(v=>v.owner===b.owner).map(v=>v.id))}else if(b){if(sel.has(b.id))sel.delete(b.id);else sel.add(b.id)}
 if(b&&normal){const axis=normal.map(Math.abs).indexOf(Math.max(...normal.map(Math.abs)));lastFace=faces[[2,4,0][axis]+Number(normal[axis]<0)]}
 if(b&&mode!==5&&(tool==='select'||tool==='move'||tool==='resize'))mode=0
 redraw()
 }
},(by,resize)=>apply({op:resize?'scale':'move',where:q(),by}))
async function sources(i=source){
 source=i;tabs('sources',['Street','Fleet','Kits','Saved'],i,j=>{$('search').value='';sources(j)})
 library=[initial.catalog,[...initial.fleet.filter(m=>!m.gone),...madeVehicles().map(v=>({label:v.name,made:true,map:true,slot:mapVehicle+v.base})),...carriages.map(label=>({label,train:true})),...initial.ships.map(s=>({label:s.name,sails:true,own:!!s.base}))],kits.map((label,id)=>({label,id})),[]][i]
 if(i===3)library=(await api('list')).map(label=>({id:label,label}))
 showList()
}
function showList(){
 $('assets').replaceChildren()
 for(let a of library.filter(a=>a.label.toLowerCase().includes($('search').value.toLowerCase()))){
 let current=source===0?a.owner===doc.owner:source===1?a.sails?a.label===doc.sails:a.train||a.made?a.label===doc.name&&doc.made!==undefined:a.slot!==undefined&&a.slot===doc.slot&&doc.made===undefined:a.label===doc.name
 list('assets',a.label,a.count?.toLocaleString()||(['','', '＋','↗'][source]|| (a.air?'AIR':a.train?'TRAIN':a.sails?a.own?'YOURS':'MAP SHIP':a.made?'YOURS':a.map?'MAP':a.car?'CAR':'SHIP')),async()=>{
 if(!(await mayLeave()))return
 open(source===2?kit(a.id):await api('load',{type:a.train?'train':a.sails?'ship':['bell','fleet','kit','saved'][source],id:a.made||a.train||a.sails?a.label:a.owner??a.slot??a.id}))
 },current,current?'#84e7c8':source===0?'#b99372':source===1?'#88aac5':'#8c91a5')
 }
 if(source===3)btn('Compose Bell Street scene',async()=>{
 if(!(await mayLeave()))return
 const root=modal('Build a street scene')
 root.append(el('p','Choose saved street properties and fixtures. Untouched owners come from the original street. Leave all boxes clear for the original. Fleet and complete scene projects cannot be nested.'))
 const selected=[]
 for(const item of library){const r=el('div',''),check=el('input','');r.className='row';check.type='checkbox';check.style.width='auto';r.append(check,el('span',item.label));root.append(r);selected.push([check,item.label])}
 const log=el('p','');root.append(log)
 btn('Load scene',async()=>{try{log.textContent='Loading street…';const d=await api('scene',selected.filter(x=>x[0].checked).map(x=>x[1]));$('modal').close();open(d);dirty()}catch(e){log.textContent=e.message}},root,true)
 },$('assets'))
 if(!$('assets').childElementCount)$('assets').append(el('p',source===3?'Save a project to see it here.':'No matches'))
}
const expanded=new Set()
function tree(){
 const root={children:new Map()},container=$('tree'),top=container.scrollTop
 for(let b of doc.blocks){
 let folders=b.part.split(' / ')
 if(doc.scene&&folders.length>1)folders=[folders.slice(0,2).join(' / '),...folders.slice(2)]
 let parent=root
 for(const name of folders){
 if(!parent.children.has(name))parent.children.set(name,{bs:[],children:new Map()})
 parent=parent.children.get(name);parent.bs.push(b)
 }}
 container.replaceChildren()
 function visit(node,path,depth){
 for(const [label,child] of node.children){
 const {bs,children}=child,key=path+'/'+label,fold=children.size>0,open=expanded.has(key)
 list('tree',label,bs.length,e=>{
 if(!e.shiftKey)sel.clear()
 for(let b of bs)sel.add(b.id)
 redraw()
 },bs.every(b=>sel.has(b.id)),bs[0].color)
 const item=container.lastChild
 item.style.paddingLeft=(7+depth*12)+'px'
 if(fold){
 const arrow=el('span',open?'▾':'▸');arrow.className='fold';arrow.title='Expand or collapse'
 arrow.onclick=e=>{e.stopPropagation();if(open)expanded.delete(key);else expanded.add(key);tree()}
 item.prepend(arrow)
 }
 if(open)visit(child,key,depth+1)
 }}
 visit(root,'',0);container.scrollTop=top
}
function dirty(v=true){changed=v;$('dirty').textContent=v?'●':''}
function open(d){
 doc=check(d);$('vessel').hidden=!d.ship;$('reference').style.cssText='';$('plan').disabled=d.slot!=null||!!d.scene||!!d.sails;$('name').value=d.name;$('name').disabled=!!d.masterFor||!!d.sails||d.slot>=20;undo=[];redo=[];hidden.clear();sel.clear();mode=0;dirty(false);$('view').value='Orbit';$('slice').value=100;section=false;$('cutview').classList.remove('on');$('reference').hidden=true
 if(tool!=='select')$('select').click()
 const useNative=!initial.smoke&&!d.sails
 $('style').value=useNative?'Native':'Lit'
 $('grid').classList.toggle('on',!useNative)
 vp.initialMode($('style').value)
 redraw(true);vp.frame(doc.blocks,'Orbit');showList();const late=outdated(d);status(late?late+(late===1?' linked copy was':' linked copies were')+' brought up to date with the master. Save to keep it':'Ready')
}
const carriage=()=>doc.made>=madeLimit
function redraw(fit=false){
 vp.draw(doc,sel,hidden,fit);tree();detail()
 $('title').replaceChildren(el('b',doc.name),document.createTextNode(doc.scene?'Street scene   /   '+doc.scene.length+' owners':doc.masterFor?'Studio  /  Master':doc.sails?(doc.base?'Yours  /  Ship':'Every map  /  Ship'):doc.plot?'Bell Street  /  Plot '+(doc.plot-62999):doc.owner?'Bell Street  /  '+doc.owner:doc.slot!=null?(carriage()?'Every map  /  Train':doc.made!==undefined?'Yours  /  Vehicle':doc.slot>=20?'Every map  /  Vehicle':doc.slot<8?'Bell Street  /  Road':(doc.slot>=12&&doc.slot<20)?'Aircraft  /  Mesh nodes':'Marine  /  Shipyard'):'Studio  /  Custom asset'))
 $('info').textContent=doc.blocks.length.toLocaleString()+' blocks　·　'+sel.size.toLocaleString()+' selected　·　'+hidden.size+' hidden　·　'+vp.stats().triangles.toLocaleString()+' triangles'
 $('undo').disabled=!undo.length;$('redo').disabled=!redo.length
}
function apply(...cmd){
 try{
 if(doc.slot>=12&&doc.slot<20&&cmd.some(c=>!['move','set','scale','surface'].includes(c.op)))throw Error('Aircraft support node transforms and surface edits only')
 const next=transact(doc,cmd)
 undo.push(doc);if(undo.length>(doc.blocks.length>5000?10:50))undo.shift()
 redo=[];doc=next.doc;sel=new Set(next.ids);dirty();redraw();status(cmd.length+' operation(s) applied')
 }catch(e){status(e.message)}
}
function history(from,to){if(!from.length)return;to.push(doc);doc=from.pop();if(mode===5)sel=new Set(picked().map(b=>b.id));else sel.clear();hidden.clear();dirty();redraw()}
// Masters: something others copy. Saving one updates every project that uses it.
const masterShelf={
 make:async(name,what)=>{try{
  const m=newMaster(name,doc,what);learn(await api('save-master',{master:m,fresh:true}))
  if(what.instance)apply({op:'link',instance:what.instance,master:name})
  status('Saved the master '+name+(what.instance?'. This one is now a linked copy of it':''));detail()
 }catch(e){status(e.message)}},
 open:async name=>{try{if(!(await mayLeave()))return;open(openMaster(name));mode=6;detail()}catch(e){status(e.message)}},
 update:()=>save().catch(e=>status(e.message))
}
async function saveMaster(){
 learn(await api('save-master',{master:masterFrom(doc)}));dirty(false)
 const used=await api('used-by',doc.masterFor),n=used.reduce((v,u)=>v+u.copies,0)
 status('Saved the master '+doc.masterFor+'. '+(n?n+(n===1?' copy in ':' copies in ')+used.length+(used.length===1?' project follows':' projects follow'):'No saved project uses it yet'));return true
}
async function save(){
 if(doc.masterFor)return saveMaster()
 if(doc.sails){const r=await api('save-ship',doc);dirty(false);await shelfOfShips();status('Saved. '+(r.gone+r.made?'Every '+doc.sails+' on every map is this one now':doc.sails+' is just as it was first drawn'));return true}
 if(doc.slot>=12){await api('save-vehicle',doc);dirty(false);if(carriage()){setCarriages(await api('changed-trains'));learn(await api('masters'));status('Saved. Every '+doc.name.toLowerCase()+' on every map is this one now');return true}if(doc.made!==undefined)await shelfOfVehicles();status(doc.made!==undefined?'Saved '+doc.name+'. It is in the list on every map':'Saved. Every '+doc.name+' on every map is this one now');return true}
 doc.name=$('name').value.trim();let f=await api('save',doc);dirty(false);status('Saved '+f);if(source===3)sources();return true
}
// The shaper runs beside the files it needs. The new body is one undo step.
async function reshapeVehicle(shape){
 const from=doc,next=check(await api('shape-vehicle',{doc,shape}));if(doc!==from)return status('The vehicle changed while its body was being made. Try again')
 undo.push(doc);if(undo.length>(doc.blocks.length>5000?10:50))undo.shift();redo=[];doc=next;sel.clear();dirty();redraw();status('New body, '+doc.blocks.length.toLocaleString()+' blocks')
}
async function shelfOfShips(){initial.ships=await api('ships');setOwnShips(initial.ships);if(source===1)await sources()}
const shipYard={
 create:async name=>{const d=await api('new-ship',{doc,name});await shelfOfShips();open(d);mode=6;detail();status(d.name+' is ready. It is in the Ship tool on every map')},
 reset:async()=>{if(!(await mayLeave()))return;open(await api('reset-ship',doc.sails));await shelfOfShips();mode=6;detail();status(doc.sails+' is back as it was first drawn')},
 remove:async()=>{const name=doc.sails,base=doc.base;if(!initial.smoke&&!confirm('Remove '+name+'? A copy stays in the history folder.'))return;await api('remove-ship',name);await shelfOfShips();open(await api('load',{type:'ship',id:base}));status('Removed '+name)},
 paint:(like,color)=>apply({op:'set',where:{color:like.color,mat:like.mat},color}),
 save:()=>save()
}
async function shelfOfVehicles(){setMade(await api('made-vehicles'));if(source===1)await sources()}
async function createVehicle(name,bare){
 const d=await api('new-vehicle',{doc,name,bare});await shelfOfVehicles();open(d);mode=6;detail();showList();status(d.name+' is ready. It is in the list of vehicles on every map')
}
async function resetCarriage(){
 if(!(await mayLeave()))return
 open(await api('reset-vehicle',doc.name));setCarriages(await api('changed-trains'));mode=6;detail();status('The original '+doc.name.toLowerCase()+' is back on every map')
}
async function dropVehicle(){
 const name=doc.name;if(!initial.smoke&&!confirm('Remove '+name+'? Maps leave its space empty. A copy stays in the history folder.'))return
 setMade(await api('remove-vehicle',name));open(await api('load',{type:'fleet',id:doc.slot}));if(source===1)await sources();status('Removed '+name)
}
async function mayLeave(){if(!changed||initial.shelvesOnly)return true;let a=await api('dialog');return a===0?save():a===1}
function modal(title){
 $('heading').textContent=title;$('body').replaceChildren();$('modal').showModal();return $('body')
}
function btn(label,fn,parent=$('detail'),primary=false){
 let b=el('button',label);b.className='wide'+(primary?' accent':'');b.onclick=fn;parent.append(b);return b
}
const wrap=(label,html)=>'<label>'+label+'</label>'+html,opts=names=>names.map((v,i)=>'<option value="'+i+'">'+v+'</option>').join('')
function row(){let r=el('div','');r.className='row';$('detail').append(r);return r}
function inputs(label,v){
 $('detail').append(el('label',label));let r=row(),fields=v.map((x,i)=>{
 let f=el('input','');f.type='number';f.value=+x.toFixed(5);f.step=$('snap').value;f.title=['X','Y','Z'][i];r.append(f);return f
 });return ()=>fields.map(f=>f.valueAsNumber)
}
const title=t=>$('detail').append(el('h3',t)),line=t=>$('detail').append(el('p',t)),hr=()=>$('detail').append(el('hr',''))
function detail(){
 const order=[0,6,1,4,5,2,3]
 tabs('modes',['Inspect','Make','Build','Shape','Finish','Test','Codex'],order.indexOf(mode),i=>{mode=order[i];detail();$('detail').scrollTop=0})
 let a=$('detail');a.replaceChildren()
 const chosen=picked(),b=chosen[0],set=sel.size?chosen:doc.blocks,box=bounds(set),where=q()
 if(mode===6&&doc.slot>=12&&doc.slot<20){
  title(doc.name)
  cabinPanel(a,doc,picked,cabinAid=>{
   undo.push(doc);if(undo.length>50)undo.shift();redo=[];doc={...doc,cabinAid};dirty();redraw()
   const panel=[...a.querySelectorAll('details')].find(d=>d.querySelector('summary')?.textContent==='Passenger grips and exits')
   if(panel)panel.open=true
  })
  btn('Save for every map',()=>save(),a,true).id='saveVehicle'
  line('Use Moves to change the hand timing and strength. Select a cabin fitting in Inspect before adding a grip.')
  return
 }
 if(mode===6&&doc.sails){shipPanel(a,{doc,chosen,status,...shipYard});return}
 if(mode===6&&doc.slot>=20){vehiclePanel(a,{doc,chosen,made:madeVehicles(),status,apply:c=>{const keep=sel;apply(c);if(c.op!=='set'){sel=new Set([...keep].filter(id=>doc.blocks.some(b=>b.id===id)));redraw()}},carriage:carriage(),reset:()=>resetCarriage(),reshape:reshapeVehicle,create:createVehicle,remove:dropVehicle,drive:()=>native('play'),save:()=>save()});return}
 if(mode===6){
  builderPanel(a,{doc,chosen,plots:initial.plots,status,apply:(op,plain)=>{if(op)apply(op);if(plain||!op){sel.clear();redraw()}return doc},library:masterShelf,build:async(plot,spec,link)=>{try{if(!(await mayLeave()))return;open(await api('build',{plot,spec,link}));mode=6;dirty();detail()}catch(e){status(e.message)}}})
  return
 }
 if(mode===5){
  workshopPanel(a,{doc,chosen,where,apply,preview:vp.preview,focus:()=>vp.frame(chosen),
   selectMaterial:id=>{sel=new Set(doc.blocks.filter(x=>x.mat===id&&!hidden.has(x.id)).map(x=>x.id));redraw()},
   native:()=>{
    hidden.clear();section=false;$('slice').value=100;$('cutview').classList.remove('on')
    $('style').value='Native';$('view').value='Orbit';$('grid').classList.remove('on')
    vp.slice(1);vp.mode('Native');redraw();vp.frame(chosen,'Orbit')
   }})
  return
 }
 if(mode===0){
 title(sel.size?sel.size+' selected':'Asset overview')
 line('X　×　Y　×　Z　 /　 metres')
 const dims=el('div',box.s.map(v=>+v.toFixed(3)).join('  ×  '));dims.className='data';a.append(dims)
 if(!b){
 line('Pick a block in the viewport or a group from Components.')
 btn('Select all',()=>{sel=new Set(doc.blocks.map(b=>b.id));redraw()})
 if(doc.scene&&doc.blocks.length>25000)line('Click a block to select its whole asset. Shift-click selects a single block. Press F to focus.')
 if(doc.name!=='Untitled')btn('Saved revisions',async()=>{
 const revisions=await api('history',doc.name)
 const root=modal('Saved revisions')
 if(!revisions.length)root.append(el('p','Previous versions appear here when you save an existing project.'))
 for(let f of revisions)btn(new Date(+f.slice(-23,-10)).toLocaleString(),async()=>{
 const d=await api('revision',f);$('modal').close();if(await mayLeave()){open(d);dirty();status('Earlier revision loaded. Save to make it current.')}
 },root)
 })
 }else{
 let name=el('input','');name.value=b.part;a.append(el('label','Component'),name)
 const g=row()
 btn('Group',()=>{const root=modal('Group selection'),field=el('input','');field.placeholder='New group name';root.append(field);btn('Create group',()=>{$('modal').close();apply({op:'group',where,name:field.value})},root,true);field.focus()},g)
 btn('Ungroup',()=>apply({op:'ungroup',where}),g)
 if(b.instance)btn('Instance',()=>{sel=new Set(doc.blocks.filter(v=>v.instance===b.instance).map(v=>v.id));redraw()},g)
 if(doc.scene&&b.owner)btn('Extract whole asset',async()=>{
 if(!(await mayLeave()))return
 const {single}=await import('./scenes.mjs');const d=single(doc,b.owner);open(d);dirty()
 })
 let p=inputs('Centre   /   X    Y    Z',box.c),s=inputs('Size   /   X    Y    Z',box.s)
 btn('Apply transform',()=>{
 const ops=[{op:'scale',where,by:xyz(i=>s()[i]/box.s[i])},{op:'move',where,by:sub(p(),box.c)}]
 if(name.value!==b.part)ops.push({op:'set',where,part:name.value})
 apply(...ops)},a,true)
 let r=row();btn('Isolate',()=>{hidden=new Set(doc.blocks.filter(b=>!sel.has(b.id)).map(b=>b.id));redraw();vp.frame(chosen)},r)
 btn('Hide',()=>{sel.forEach(id=>hidden.add(id));sel.clear();redraw()},r)
 btn('Delete',()=>apply({op:'delete',where}),r)
 if(sel.size===1){let info=el('small',b.id+'  ·  '+materials[b.mat]+(b.zone!=null?'  ·  Zone '+b.zone:''));a.append(info)}
 }
 hr();title('Material')
 btn('Material Workshop',()=>{mode=5;detail();$('detail').scrollTop=0}).id='openWorkshop'
 const r=row(),c=el('input',''),m=el('select','')
 c.type='color';if(b&&tool==='select'){mat=b.mat;paint=b.color}
 c.value=paint;m.innerHTML=opts(materials);m.value=mat;r.append(c,m);m.style.flex=2
 m.onchange=()=>{mat=+m.value;c.value=paint=palette[mat]};c.oninput=()=>paint=c.value
 let sw=row()
 for(let v of ['#843531','#cd493b','#eab465','#e8dbbe','#668f79','#286766','#457493','#303c51','#202329']){
 let e=btn('',()=>c.value=paint=v,sw);e.style.cssText='background:'+v+';min-height:22px;padding:0;border-radius:3px'}
 if(b)btn('Apply material',()=>apply({op:'set',where,mat,color:paint}))
 if(doc.ship&&b){
   const shell=row()
   btn('Hull plating',()=>apply({op:'set',where,shell:true}),shell).classList.toggle('on',chosen.every(x=>x.shell))
   btn('Fitting',()=>apply({op:'set',where,shell:false}),shell).classList.toggle('on',chosen.every(x=>!x.shell))
   line('A hole in hull plating lets water into the hold.')
 }
 hr();title('Reference image')
 const f=el('input','');f.type='file';f.accept='image/png,image/jpeg,image/webp';a.append(f)
 const img=$('reference');f.onchange=()=>{if(f.files[0]){img.src=URL.createObjectURL(f.files[0]);img.hidden=false;img.style.opacity='.4'}}
 for(let op of ['Opacity','Scale','Left','Top']){let slider=el('input','');slider.type='range';slider.min=op==='Opacity'?0:op==='Scale'?10:-90;slider.max=op==='Scale'?300:100;slider.value=op==='Opacity'?40:op==='Scale'?100:0;slider.oninput=()=>img.style[op.toLowerCase()]=op==='Opacity'?slider.value/100:op==='Scale'?slider.value/100:slider.value+'%';a.append(el('label',op),slider)}
 btn('Scale by two points',calibrate)
 btn('Align to selection',()=>calibrate(true)).disabled=!b
 btn('Toggle reference',()=>img.hidden=!img.hidden)
 }
 if(mode===1){
 title('Modelling tools')
 a.insertAdjacentHTML('beforeend','<select class="wide" id="shape">'+opts(['Block','Hollow shell','Cylinder','Array','Cut selection','Divide selection','Mirror selection','Duplicate selection','Rotate 90°','Insert kit'])+'</select><select class="wide" id="kit">'+opts(kits)+'</select>')
 let p=inputs('Centre   /   metres',b?box.c:[0,.5,0]),s=inputs('Dimensions',[1,1,1]),by=inputs('Repeat distance',[1,0,0])
 a.insertAdjacentHTML('beforeend','<div class="row"><select id="axis">'+opts(['X axis','Y axis','Z axis'])+'</select><input id="count" type="number" value="6" min="1" max="128"></div>')
 const shape=$('shape')
 shape.onchange=()=>{$('kit').hidden=shape.value!=='9'};shape.onchange()
 btn('Apply',()=>{
 let op=['add','shell','cylinder','array','cut','divide','mirror','copy','rotate','insert'][+shape.value],n=Math.min(128,+$('count').value)
 let arg={op,where,p:p(),s:s(),by:by(),n,axis:+$('axis').value,color:paint,mat,t:+$('snap').value}
 if(op==='insert'){arg.blocks=kit(+$('kit').value,n).blocks;arg.by=p()}
 if(op==='mirror')arg.pivot=p()
 apply(arg)},a,true)
 hr();title('Components')
 btn('Copy selection',()=>{clipboard=structuredClone(chosen);status('Copied '+clipboard.length+' blocks')})
 btn('Paste at centre',()=>{if(clipboard?.length)apply({op:'insert',blocks:clipboard,by:sub(p(),bounds(clipboard).c)})})
 if(chosen.length)btn('Save selection to library',async()=>{
 const d=project($('name').value+' part');const copy=transact(d,[{op:'insert',blocks:chosen,by:mul(box.c,-1)}]).doc;status(await api('save',copy))
 })
 hr();title('Saved components')
 const slot=el('select','');slot.className='wide';a.append(slot)
 api('list').then(list=>{for(let name of list)slot.append(el('option',name))})
 btn('Insert saved blocks',async()=>{if(!slot.value)return;const source=await api('load',{type:'saved',id:slot.value});if((source.slot>=12&&source.slot<20))return status('Aircraft nodes require their original mesh');apply({op:'insert',part:source.name,blocks:source.blocks,by:sub(p(),bounds(source.blocks).c)})})
 if(doc.slot==null&&!doc.scene){hr();title('Bell Street placement');let origin=inputs('World origin X Y Z',doc.origin);btn('Set origin',()=>apply({op:'place',p:origin()}))}
 }
 if(mode===4)advanced(a,chosen,where,box)
 if(mode===2)tests(a)
 if(mode===3){
 title('Command batch')
 line('Run JSON operations as one undo step. Use "selection" for the current selection.')
 const input=el('textarea','');input.value=modeCmd||JSON.stringify([{op:'move',where:'selection',by:[0,.1,0]}],null,2)
 input.oninput=()=>modeCmd=input.value;a.append(input);btn('Run transaction',()=>{let ops=JSON.parse(input.value);for(let c of ops)if(c.where==='selection')c.where=where;apply(...ops)},a,true)
 btn('Inspect selected data',()=>modal('Selection').append(el('pre',JSON.stringify(chosen.slice(0,100),null,2))))
 btn('Capture six elevations',async()=>{sel.clear();redraw();for(let v of ['Front','Right','Rear','Left','Top','Bottom']){vp.frame(doc.blocks,v);await sleep(110);await api('capture',doc.name+'-'+v)}vp.frame(doc.blocks,'Orbit');status('Saved six views to review')})
 btn('Open review folder',()=>api('folder'))
 }
}
let width=1600,camMode=false,lastReport
function tests(a){
 if(doc.sails){title('Every map');btn('Save for every map',()=>save(),a,true).id='saveShip';line('To see it on the water, put it on a map with the Ship tool in the map maker and press Play.');title('Geometry check');btn('Analyse the selection',()=>{const chosen=picked();if(!chosen.length||chosen.length>20000)return status('Select up to 20,000 blocks first');const v=audit({...doc,blocks:chosen});modal('Geometry report').append(el('pre',v.blocks+' blocks   ·   '+v.contacts+' contacts   ·   '+v.overlap+' intersecting pairs'))});return}
 title('Verification')
 btn('Inspect surfaces up close',inspectSurfaces,a,true).id='closeups'
 if(doc.tour)btn('Walk & photograph property',()=>native('tour'),a,true)
 btn('Check and optimise',diagnostics,a,true)
 btn('Run native inspection',()=>inspection(false))
 if(doc.slot==null)btn('Benchmark at 4K',()=>inspection(true))
 if(doc.slot==null)btn('Sweep a player path',pathDialog)
 title('Geometry check')
 line('Approximate box contacts within 15 mm. Embedded parts and ships may give expected warnings.')
 const selectionButton=btn('Analyse selection or asset',()=>{
 const chosen=picked(),v=audit(chosen.length?{...doc,blocks:chosen}:doc);let root=modal('Geometry report')
 root.append(el('pre',v.blocks+' blocks   ·   '+v.contacts+' contacts   ·   '+v.overlap+' intersecting pairs'))
 for(let [k,t] of [['duplicate','Duplicate boxes'],['thin','Under 5 mm'],['islands','No link to ground']]){
 const b=btn(t+'   /   '+v[k].length,()=>{sel=new Set(v[k]);$('modal').close();redraw()},root);b.disabled=!v[k].length}
 })
 selectionButton.id='selection-check'
 hr();title('Native engine')
 line((doc.slot>=12&&doc.slot<20)?'There is one '+doc.name+'. Every copy on every map is this one. Edit passenger grips in Make. Flight joints remain fixed.':doc.slot>=20?(carriage()?'Every '+doc.name.toLowerCase()+' on every map is this one.':doc.made!==undefined?doc.name+' is one of your own vehicles.':'There is one '+doc.name+'. Every copy on every map is this one.')+' Weight, power and wheels are in the Make tab.':doc.slot<8?'Test the selected vehicle in Bell Street.':(doc.slot>=8&&doc.slot<20)?'Inspect this vessel on its native water route.':'Compile a private Bell Street copy with this asset in place.')
 if(carriage()){btn('Save for every map',()=>save(),a,true).id='saveVehicle';btn('Put the original back',resetCarriage);line('To see it run, open a map with a railway in the map maker and press Play.');return}
 if(doc.slot>=20){
 const go=btn('Drive it',()=>native('play'),a,true);go.id='driveVehicle';const keep=btn('Save for every map',()=>save());keep.id='saveVehicle'
 if(doc.made===undefined)btn('Put the original back',async()=>{if(await mayLeave()){open(await api('reset-vehicle',doc.slot));status('The original '+doc.name+' is back on every map')}})
 line('Drive it opens a short test street with this vehicle at the kerb, saved or not.');return
 }
 if(doc.slot>=12&&doc.slot<20){
  const keep=btn('Save for every map',()=>save());keep.id='saveVehicle';btn('Put the original back',async()=>{if(await mayLeave()){open(await api('reset-vehicle',doc.slot));status('The original '+doc.name+' is back on every map')}})}
 const select=el('select','');select.className='wide';select.innerHTML=[1280,1600,1920,3840].map(n=>'<option value="'+n+'">'+n+' × '+n*9/16+'</option>').join('');select.value=width;select.onchange=()=>width=+select.value;a.append(select)
 if(doc.slot==null){
 let r=row(),input=el('input','');input.type='checkbox';input.checked=camMode;input.onchange=()=>camMode=input.checked;input.style.flex='none';input.style.width='auto';r.append(input,el('label','Use viewport perspective'))
 }
 btn('Play in private engine',()=>native('play'),a,true);btn('Day & sunset',()=>native('view'));if(!doc.ship&&(doc.owner||doc.slot!=null))btn('Compare with original',()=>native('compare'));btn('Impact & debris',()=>native('hit'))
 line('Impact aims at the camera target. Move close to the surface to reach it.')
 if(lastReport)btn('View last result',()=>report(lastReport))
 btn('Open review folder',()=>api('folder'))
 hr();title('Street regression tests')
 let suite=el('select','');let items=initial.suites.slice(1);suite.innerHTML=opts(items.map(t=>t==='input --studio-local'?'Input & replay (local)':t));suite.className='wide';a.append(suite)
 btn('Run test',()=>native(items[+suite.value]))
 line('These tests use the Bell Street scenario. Ship changes are tested in their own native preview.')
}
function report(r){
 let root=modal('Native review   /   '+r.dir)
 root.append(el('pre',r.summary.join('\n')))
 if(r.compare){
 for(let j of [0,2]){
 let box=el('div',''),one=el('img',''),two=el('img',''),slide=el('input','')
 box.style.position='relative';two.src=r.pics[j+1];one.src=r.pics[j];one.style.cssText='position:absolute;inset:0;clip-path:inset(0 50% 0 0)'
 slide.type='range';slide.oninput=()=>one.style.clipPath='inset(0 '+(100-slide.value)+'% 0 0)'
 box.append(two,one);root.append(el('h3',(j?'Sunset':'Daylight')+'   /   Original left  ·  Edited right'),box,slide)
 }
 }else for(let path of r.pics){let img=el('img','');img.src=path;root.append(el('h3',path.split('/').pop().slice(0,-4)),img)}
}
async function native(mode){
 if(busy)return status('A native test is already running')
 busy=true;$('preview').disabled=true;status('Running native engine   ·   '+mode)
 try{
 if(doc.slot>=20){await api('drive-vehicle',doc);return status('Drive ended')}
 let r=await api('run',{doc,mode,width,cam:mode==='tour'?null:camMode||mode==='compare'?vp.camera():null})
 if(mode==='play')return status('Play session ended');lastReport=r;report(r);status('Review saved   /   '+r.dir)
 }catch(e){modal('Native test failed').append(el('pre',e.message));status('Test failed. See native/run/profile.log')}
 finally{busy=false;$('preview').disabled=false}
}
let maker,mover
click('maps',()=>{
 maker=mapMaker(modal('Map maker'),{api,status,first:maker?.map,openMaster:async name=>{$('modal').close();if(await mayLeave()){open(openMaster(name));mode=6;detail()}},openVehicle:async id=>{$('modal').close();if(await mayLeave())open(await api('load',{type:'fleet',id}))}})
})
click('sounds',async()=>{
 const {soundPanel}=await import('./sound-panel.mjs')
 soundPanel(modal('Sound review'),initial.smoke)
})
click('routines',async()=>{
 const root=modal('People · Homes and shifts')
 try{await (await import('./routine-panel.mjs')).showRoutines(root,api)}catch(e){root.textContent=e.message}
})
click('faces',async()=>{
 const root=modal('NPC faces')
 try{await facePanel(root,{api})}catch(e){root.textContent=e.message}
})
click('horse',async()=>{const root=modal('Horse');try{await (await import('./horse-panel.mjs')).horsePanel(root,api)}catch(e){root.textContent=e.message}})
click('weapons',async()=>{const root=modal('Weapons');try{await (await import('./weapon-panel.mjs')).weaponPanel(root,api)}catch(e){root.textContent=e.message}})
click('moves',async()=>{const root=modal('Moves');status('Getting the people ready…');try{mover=await movePanel(root,{api,status,quiet:initial.smoke})}catch(e){root.textContent=e.message}})
click('plan',()=>{
 const visibleBefore=new Set(hidden),selectionBefore=new Set(sel),oldView=$('view').value
 $('select').click()
 const root=modal('Architecture   /   '+doc.name)
 vp.slice(1)
 floorPlan(root,{
 get:()=>doc,
 commit:cmd=>{
 const next=transact(doc,[cmd])
 undo.push(doc);if(undo.length>(doc.blocks.length>5000?10:50))undo.shift()
 doc=next.doc;redo=[];sel.clear();dirty()
 },
 undo:()=>history(undo,redo),redo:()=>history(redo,undo),
 focus:(level,selection,fit,draft=[])=>{
 const rows=doc.blocks.filter(b=>(b.level??b.floor??0)===level)
 rows.push(...draft.map((b,i)=>({...b,id:'preview'+i,color:'#78dbba'})))
 const subset={...doc,blocks:rows}
 vp.draw(subset,new Set(selection.map(b=>b.id)),new Set())
 if(fit){vp.frame(rows,'Orbit');vp.slice(+$('clipplan').value/100)}
 },
 clip:f=>vp.slice(f),
 finish:selection=>{
 const existing=new Set(doc.blocks.map(b=>b.id))
 hidden=new Set([...visibleBefore].filter(id=>existing.has(id)))
 sel=new Set((selection.length?selection.map(b=>b.id):[...selectionBefore]).filter(id=>existing.has(id)))
 vp.slice(section?+$('slice').value/100:1);redraw();vp.frame(doc.blocks,oldView)
 }
 })
})
click('preview',()=>native('view'));click('close',()=>$('modal').close())
click('newShip',async()=>{if(await mayLeave())open(newShip())});click('vessel',shipSettings)
click('new',async()=>{if(await mayLeave())open(project())});click('save',save)
click('export',async()=>{doc.name=$('name').value;status('Compiled   /   '+await api('export',doc))})
click('folder',()=>api('folder','projects'));click('undo',()=>history(undo,redo));click('redo',()=>history(redo,undo))
click('show',()=>{hidden.clear();sel.clear();redraw()})
click('frame',()=>vp.frame(sel.size?picked():undefined))
$('style').onchange=e=>{
 vp.mode(e.target.value)
 $('grid').classList.toggle('on',!e.target.value.startsWith('Native')&&vp.gridVisible())
};$('view').onchange=e=>vp.frame(sel.size?picked():doc.blocks,e.target.value)
$('name').oninput=()=>dirty();$('search').oninput=showList
click('grid',()=>{if($('style').value.startsWith('Native')){$('style').value='Lit';vp.mode('Lit');vp.grid(true);$('grid').classList.add('on');return}vp.grid($('grid').classList.toggle('on'))})
click('cutview',()=>{section=!section;$('cutview').classList.toggle('on',section);$('slice').value=section?55:100;vp.slice(+ $('slice').value/100)})
$('slice').oninput=()=>{section=$('slice').value<100;$('cutview').classList.toggle('on',section);vp.slice($('slice').value/100)}
click('shot',async()=>{await vp.settled();status('Saved '+await api('capture',doc.name+'-'+Date.now()))})
for(let id of ['select','move','resize','draw','erase','paint'])click(id,()=>{$(tool).classList.remove('on');tool=id;vp.move(id==='move'||id==='resize',+$('snap').value,id==='resize');$(id).classList.add('on');status(tool==='select'?'Ready':tool+'   ·   click on a surface')})
$('snap').onchange=()=>{vp.move(tool==='move'||tool==='resize',+$('snap').value,tool==='resize');detail()}
window.onkeydown=e=>{
 if(e.target.matches('input,textarea,select')||$('modal').open)return
 const k=e.key.toLowerCase()
 if(e.ctrlKey){
 if(k==='s'){e.preventDefault();save()}
 if(k==='z')$('undo').click()
 if(k==='y')$('redo').click()
 if(k==='a'){e.preventDefault();sel=new Set(doc.blocks.map(b=>b.id));redraw()}
 if(k==='d'&&sel.size)apply({op:'copy',where:q(),by:[+$('snap').value,0,0]})
 }else if(k==='g')$('move').click()
 else if(k==='f')$('frame').click()
 else if(k==='escape'){$('select').click();$('show').click()}
 else if(k==='delete'&&sel.size)apply({op:'delete',where:q()})
 else if(k.startsWith('arrow')&&sel.size){
 e.preventDefault();let n=+$('snap').value*(k==='arrowleft'||k==='arrowdown'?-1:1),by=[0,0,0];by[k==='arrowleft'||k==='arrowright'?0:e.shiftKey?2:1]=n;apply({op:'move',by,where:q()})
 }else vp.walk(k)
}
async function init(){
 initial=await api('init');learn(initial.masters);setMade(initial.made);setCarriages(initial.trains);setOwnShips(initial.ships);open(initial.doc);await sources()
 if(!initial.hidden){
 window.onbeforeunload=e=>{if(changed){e.returnValue=false;mayLeave().then(ok=>{if(ok){dirty(false);window.close()}})}}
 return
 }
 const results=[]
 async function capture(name){await sleep(360);vp.render();const err=vp.gpuError();if(err)throw Error("WebGL error "+err);results.push(await api('capture',name))}
 if(initial.livecheck){
 const image=$('nativeImage')
 async function snapshot(name){
 await vp.settled()
 if(image.hidden||image.dataset.ready!=='true')throw Error('Native frame missing at '+name)
 await capture('Greggs-'+name)
 }
 await snapshot('editor')
 const worker=image.dataset.worker
 $('vantage').value='Brickwork';$('vantage').onchange()
 await snapshot('brickwork')
 const canvas=$('stage').querySelector('canvas')
 const rect=canvas.getBoundingClientRect()
 await api('check-pointer',{x:rect.left+rect.width*.26,y:rect.top+rect.height*.56})
 await sleep(130)
 if(!picked().some(b=>b.mat===3))throw Error('Expected masonry under the pointer')
 await snapshot('pick')
 $('openWorkshop').click()
 const mortar=$('surface-mortar')
 mortar.value=19;mortar.oninput()
 await snapshot('workshop-drag')
 if(picked()[0].surface)throw Error('Preview committed early')
 mortar.onchange()
 await snapshot('workshop')
 if(picked()[0].surface.mortar!==19)throw Error('Workshop lost its setting')
 $('undo').click();await vp.settled()
 if(picked()[0].surface)throw Error('Workshop undo failed')
 mode=0;sel.clear();redraw()
 apply({op:'set',where:{mat:3},color:'#304f80'})
 await snapshot('paint')
 $('undo').click();await snapshot('restore')
 $('vantage').value='Bakery';$('vantage').onchange()
 await snapshot('inside')
 $('vantage').value='Shopfront';$('vantage').onchange()
 $('style').value='Native sunset';$('style').onchange({target:$('style')})
 await snapshot('sunset')
 $('style').value='Native night';$('style').onchange({target:$('style')})
 await snapshot('night')
 $('style').value='Native';$('style').onchange({target:$('style')})
 $('solo').click();await snapshot('solo')
 if(worker!==image.dataset.worker)throw Error('Unexpected scene rebuild')
 $('cutview').click()
 if(!image.hidden)throw Error('Native layer obscures section')
 $('cutview').click();await snapshot('resume')
 // Exercise actual Electron input, including a frame while the pointer is held.
 let fleetWorker
 for(const id of [0,10,14]){
 open(await api('load',{type:'fleet',id}))
 await snapshot('fleet-'+id)
 fleetWorker??=image.dataset.worker
 const original=doc
 for(const op of ['move','resize']){
 sel=new Set(doc.blocks.map(b=>b.id));redraw()
 $(op).click();await sleep(100)
 const point=vp.handlePoint(),seq=image.dataset.sequence
 await api('check-pointer',{...point,action:'drag'})
 await sleep(170);await vp.settled()
 const held=image.dataset.sequence
 await snapshot(op+'-'+id)
 await api('check-pointer',{...point,action:'release'})
 await sleep(150);await vp.settled()
 if(seq===held||doc===original||doc.blocks[0][op==='move'?'p':'s'][1]===original.blocks[0][op==='move'?'p':'s'][1])
 throw Error('No live '+op+' on rig '+id+' at '+JSON.stringify(point))
 $('undo').click();$('select').click();await vp.settled()
 if(doc!==original||image.dataset.worker!==fleetWorker)throw Error('Fleet reload or undo failure')
 }
 }
 open(newShip())
 await snapshot('workboat')
 $('vessel').click()
 $('ship-layout').value='6';$('ship-layout').onchange()
 $('ship-split').value=1.25;$('ship-split').oninput()
 await capture('Ship-settings')
 $('applyShip').click();await vp.settled()
 if(doc.ship.split!==1.25||image.dataset.worker!==fleetWorker)throw Error('Ship profile reload')
 await inspectSurfaces()
 const cards=document.querySelectorAll('.surfaceGallery button')
 if(cards.length<2)throw Error('No surface inspections')
 await capture('Surface-review')
 cards[0].click();await vp.settled()
 if(mode!==5||sel.size!==1||!$('surfaceKind'))throw Error('Surface inspection selection')
 await capture('Surface-edit')
 open(await api('load',{type:'fleet',id:10}));await snapshot('stock-after-custom')
 await api('complete',{results,worker,fleetWorker});return
 }
 if(!initial.smoke)await vp.settled()
 await capture(doc.name+'-Studio')
 // Draw a small town with the mouse, exactly as a person would.
async function mapSmoke(){
 $('maps').click();await sleep(80);const body=$('body'),board=body.querySelector('#drawing'),press=id=>body.querySelector('#'+id).click()
 press('mapNew');await sleep(40)
 const go=(type,x,z,button=0)=>{const [clientX,clientY]=maker.at(x,z);board['onpointer'+type]({clientX,clientY,button,pointerId:1,preventDefault(){}})}
 const drag=(a,b)=>{go('down',...a);for(let i=1;i<=6;i++)go('move',a[0]+(b[0]-a[0])*i/6,a[1]+(b[1]-a[1])*i/6);go('up',...b)}
 // Free roads: a street, a side road joined to it, a roundabout, a hill, a house.
 {const click=(x,z)=>{go('move',x,z);go('down',x,z);go('up',x,z)},line=(...p)=>{for(const q of p)click(...q);click(...p.at(-1))},ways=()=>maker.map.ways
  maker.choose('Road');line([-90,0],[0,4],[90,0]);if(ways()?.length!==1||ways()[0].pts.length!==3)throw Error('Draw a free road')
  line([0,70],[40,2]);if(ways().length!==2||ways()[0].pts.length!==4||ways()[1].pts[1].x!==ways()[0].pts[2].x)throw Error('Join a free road')
  maker.choose('Building');click(-40,-14);if(maker.map.buildings.length!==1)throw Error('A building beside a free road: '+body.querySelector('#planmsg').textContent)
  maker.choose('Vehicle');click(-60,3);if(maker.map.cars.length!==1||!Number.isFinite(maker.map.cars[0].yaw))throw Error('Park beside a free road')
  maker.choose('Roundabout');click(90,0);if(ways().length!==3||ways()[0].pts.at(-1).x>76)throw Error('Roundabout')
  maker.choose('Hill');drag([-60,90],[0,90]);if(maker.map.hills?.length!==1||Math.abs(maker.map.hills[0].rx-60)>1)throw Error('Hill')
  maker.choose('Select');const p={...ways()[1].pts[0]};click(20,36);drag([p.x,p.z],[p.x-12,p.z+8]);if(Math.abs(ways()[1].pts[0].x-p.x+12)>1)throw Error('Move a road')
  press('mapUndo');if(ways()[1].pts[0].x!==p.x)throw Error('Undo a road');press('mapRedo')
  // Land: a field and a car park that share an edge, a corner moved, the check for unused ground.
  maker.choose('Area');const lots=()=>maker.map.areas,use=n=>[...body.querySelectorAll('#stock button')].find(b=>b.textContent===n).click()
  use('Wheat');line([-90,20],[-20,20],[-20,60],[-90,60]);use('Car park');line([-20,60],[-20,95],[-90,95],[-90,60]);if(lots()?.length!==2||lots()[0].use!=='Wheat'||lots()[1].pts.length!==4)throw Error('Draw areas')
  maker.choose('Select');drag([-20,60],[-14,64]);if(lots().filter(a=>a.pts.some(p=>p.x===-14&&p.z===64)).length!==2)throw Error('Move a shared corner');press('mapSpare');if(!body.querySelector('#planmsg').textContent.includes('no use'))throw Error('Unused land');press('mapSpare')
  // Homes, a crossing, a stop, water with a bridge and a boat, a railway with two stations.
  {const stock=n=>{const b=[...body.querySelectorAll('#stock button')].find(b=>b.textContent===n);if(!b)throw Error('No '+n+' in the list');b.click()},said=()=>body.querySelector('#planmsg').textContent,m=()=>maker.map,was=m().buildings.length
   maker.choose('Road');stock('Street');line([-120,190],[110,190]);maker.choose('Homes');stock('Village lane');click(24,190);if(m().buildings.length<was+2||!m().areas.some(a=>a.plot))throw Error('Homes along a road: '+said());const built=m().buildings.length;press('mapUndo');if(m().buildings.length!==was)throw Error('Undo homes');press('mapRedo');if(m().buildings.length!==built)throw Error('Redo homes')
   maker.choose('Crossing');click(-66,190);if(!m().ways.some(w=>w.zebra?.length))throw Error('Zebra crossing: '+said());maker.choose('Bus stop');click(-30,195);if(!m().objects.some(o=>o.master==='Bus stop'))throw Error('Bus stop: '+said())
   maker.choose('Water');stock('River');line([-230,-190],[-60,-170],[230,-190]);if(m().waters?.length!==1)throw Error('Draw a river: '+said());maker.choose('Road');stock('Main road');line([-160,-330],[-160,-60]);maker.choose('Select');click(-160,-100)
   const set=(label,v)=>{const l=[...body.querySelectorAll('#mapFields label')].find(l=>l.textContent.startsWith(label));if(!l)throw Error('No setting '+label+' in '+body.querySelector('#mapFields').textContent.slice(0,200));const f=l.querySelector('input,select');f.value=v;f.onchange()}
   set('Bridge','Stone');if(!m().ways.at(-1).bridge)throw Error('Bridge: '+said());click(60,-172);if(!body.querySelector('#mapFields h3')?.textContent.includes('River'))throw Error('Select a river');set('Width / m',72);if(m().waters[0].pts[0].w!==72)throw Error('River width')
   maker.choose('Ship');stock('Motor boat');line([-90,-172],[180,-184]);if(m().ships?.length!==1)throw Error('Sail a boat: '+said())
   maker.choose('Road');stock('Railway');line([-300,-380],[0,-380],[300,-380]);maker.choose('Station');click(-280,-380);click(240,-380);if(m().ways.at(-1).stations?.length!==2||!m().ways.at(-1).trains)throw Error('Stations: '+said());maker.choose('Select')
   press('dress');if(!m().objects.some(o=>o.dress))throw Error('Street furniture: '+said());checkMap(m())}
  maker.fit();await sleep(60);await capture('Map-roads')
  if(body.querySelector('#mapPlay').disabled)throw Error('Play a map of free roads')}
 // The whole region: opened, drawn, changed and undone in reasonable time.
 if((await api('maps')).includes('British map')){const t0=performance.now(),big=await api('load-map','British map');maker.use(big);const open=performance.now()-t0;await sleep(300);await capture('Map-region');const wheel=n=>{for(let i=0;i<n;i++){const [clientX,clientY]=maker.at(-84,60);board.onwheel({clientX,clientY,deltaY:-600,preventDefault(){}})}};wheel(4);await sleep(300);await capture('Map-city')
  const n=big.buildings.length,b=big.buildings[4000],t1=performance.now();maker.choose('Select');go('down',b.x,b.z);go('up',b.x,b.z);press('mapUndo');const pick=performance.now()-t1,t2=performance.now();maker.choose('Object');go('down',-84,60);go('up',-84,60);const put=performance.now()-t2,t3=performance.now();press('mapUndo');const back=performance.now()-t3;if(big.buildings.length!==n)throw Error('Region undo')
  results.push({name:'region',open:Math.round(open),pick:Math.round(pick),put:Math.round(put),undo:Math.round(back)});console.warn('REGION '+JSON.stringify(results.at(-1)));if(Math.max(put,back)>1500)throw Error('The region is slow to change')
  maker.use(newMap('Empty'))}
 {const m=newMap('Squares');drawRoad(m,[[0,0],[1,0]]);maker.use(m);maker.choose('Road')}
 drag([-51,0],[51,0]);drag([0,-51],[0,51]);maker.fit()
 if(Object.keys(maker.map.roads).length!==13||maker.map.roads['0,0'].links!==15)throw Error('Map maker roads')
 maker.choose('Building');go('move',-20,-12);go('down',-20,-12);go('up',-20,-12);if(maker.map.buildings.length!==1)throw Error('Map maker building: '+maker.map.buildings.length+' '+body.querySelector('#planmsg').textContent)
 press('fill');const full=maker.map.buildings.length;if(full<15)throw Error('Map maker filling')
 press('mapUndo');if(maker.map.buildings.length!==1)throw Error('Map maker undo');press('mapRedo');if(maker.map.buildings.length!==full)throw Error('Map maker redo')
 maker.choose('Vehicle');go('down',-30,4);go('up',-30,4);maker.choose('Crossing');go('down',34,0);go('up',34,0);maker.choose('Bus stop');go('down',0,34);go('up',0,34)
 maker.choose('Object');go('move',-12,6.5);go('down',-12,6.5);go('up',-12,6.5)
 if(maker.map.cars.length!==1||maker.map.objects.length!==1||maker.map.roads['2,0'].piece!=='Zebra crossing'||maker.map.roads['0,2'].piece!=='Bus stop')throw Error('Map maker details')
 maker.choose('Select');const b=maker.map.buildings[3],f=[[0,1],[1,0],[0,-1],[-1,0]][b.turn];go('down',b.x-f[0]*5,b.z-f[1]*5);go('up',b.x-f[0]*5,b.z-f[1]*5)
 if(!body.querySelector('#mapEditMaster'))throw Error('Map maker settings')
 await capture('Map-maker')
 go('down',17,0);go('up',17,0);body.querySelector('#mapFields button').click();await sleep(60);if(doc.masterFor!=='Road straight'||!$('makeCentre'))throw Error('Edit a road master')
 const lines=doc.blocks.length;$('makeCentre').value='None';$('makeCentre').onchange();if(doc.blocks.length>=lines)throw Error('Change a road master')
 changed=false;$('maps').click();await sleep(60);if(maker.map.buildings.length!==full)throw Error('Map kept while editing a master');let go2=(t,x,z)=>{const [clientX,clientY]=maker.at(x,z);$('body').querySelector('#drawing')['onpointer'+t]({clientX,clientY,button:0,pointerId:1})}
 {const c=maker.map.cars[0];maker.choose('Select');go2('down',c.x,c.z);go2('up',c.x,c.z);const e=$('body').querySelector('#mapEditVehicle');if(!e)throw Error('Map vehicle settings');e.click();await sleep(120)
 if(doc.slot!==20+c.design||doc.blocks.length<100)throw Error('Edit a map vehicle');await capture('Map-vehicle')
 // Change how it drives, undo it, and make a vehicle of its own from it.
 mode=6;detail();const put=(id,v)=>{const f=$(id);if(!f)throw Error('Vehicle panel '+id);f.value=v;f.onchange()},tall=()=>Math.max(...doc.blocks.filter(b=>b.zone===20).map(b=>b.p[1])),was=tall(),count=doc.blocks.length
 put('drive-weight',2.5);if(doc.drive.weight!==2.5)throw Error('Vehicle weight');put('drive-weight',900);if(doc.drive.weight!==2.5||!$('status').textContent.includes('Weight'))throw Error('Vehicle limits')
 put('drive-soft',2);if(doc.drive.soft!==2)throw Error('Vehicle springs');put('driveQuick','Monster truck');if(doc.drive.bounce!==1.5)throw Error('Monster springs');if(tall()<was*2)throw Error('Vehicle wheels');$('undo').click();if(tall()!==was)throw Error('Vehicle undo');$('redo').click()
 $('driveArches').click();if(doc.blocks.length===count)throw Error('Wheel arches');$('undo').click()
 // A new body, longer and with other lamps, that keeps a block added by hand.
 {const long=()=>Math.max(...doc.blocks.filter(b=>b.zone===9||b.zone===8).map(b=>b.p[0])),from=long(),axle=doc.drive.front;apply({op:'add',p:[0,4,0],s:[.6,.3,.6],color:'#ff0000',mat:4,part:'Flag'})
  const f=$('shape-long');if(!f)throw Error('Body settings');f.value=f.max;await f.onchange();if(doc.shape?.long!==+f.max||long()<from+.3||!(doc.drive.front>axle)||!doc.blocks.some(b=>b.part==='Flag'))throw Error('Longer body: '+$('status').textContent)
  const g=$('shape-front');g.value='round';await g.onchange();if(doc.shape.front!=='round')throw Error('Body style');vp.frame(doc.blocks,'Orbit');await sleep(120);await capture('Vehicle-shaper');$('undo').click();if(doc.shape.front)throw Error('Body undo');$('undo').click();$('undo').click()}
 put('drivePaint','#7a2bd1');vp.frame(doc.blocks,'Orbit');await sleep(120);await capture('Vehicle-maker')
 $('makeVehicleName').value='Van';$('makeVehicle').click();await sleep(150);if(doc.made!==undefined)throw Error('A name already in use')
 $('makeVehicleName').value='Big Wheels';$('makeVehicle').click();await sleep(300);if(doc.made!==0||doc.name!=='Big Wheels'||changed)throw Error('Make a vehicle: '+$('status').textContent)
 apply({op:'add',p:[0,3,0],s:[.6,.3,.6],color:'#ff0000',mat:4,part:'Siren'});if(!$('driveTraffic'))throw Error('Traffic setting');$('driveTraffic').checked=true;$('driveTraffic').onchange();await save();if(!madeVehicles()[0].traffic)throw Error('Save a made vehicle')
 await sources(1);if(![...$('assets').children].some(b=>b.textContent.includes('Big Wheels')))throw Error('Made vehicle in the list');await sources(0)
 $('maps').click();await sleep(60);{const b=[...$('body').querySelectorAll('#stock button')];maker.choose('Vehicle');const mine=[...$('body').querySelectorAll('#stock button')].find(b=>b.textContent==='Big Wheels');if(!mine)throw Error('Made vehicle on the map');mine.click();go2=(t,x,z)=>{const [clientX,clientY]=maker.at(x,z);$('body').querySelector('#drawing')['onpointer'+t]({clientX,clientY,button:0,pointerId:1})};go2('down',-17,-4);go2('up',-17,-4);if(maker.map.cars.at(-1).design!=='Big Wheels')throw Error('Park a made vehicle')
  $('body').querySelector('#mapEditVehicle').click();await sleep(150);if(doc.name!=='Big Wheels')throw Error('Open a made vehicle')}
 mode=6;detail();$('removeVehicle').click();await sleep(200);if(madeVehicles().length||doc.made!==undefined)throw Error('Remove a made vehicle')
 $('maps').click();await sleep(60);maker.map.cars.pop()}
 maker.choose('Erase');go2('down',34,0);go2('up',34,0);if(maker.map.roads['2,0'])throw Error('Map maker erase');$('modal').close();await sleep(40)
 for(let i=0;i<20&&$('modal').classList.contains('mapping');i++)await sleep(50)
 if($('modal').classList.contains('mapping'))throw Error('Map maker closing')
}
// People, carriages and ships: open each from its shelf, change it, save it and put it back.
async function shelfSmoke(){
 const need=(ok,what)=>{if(!ok)throw Error('Shelves: '+what)},press=id=>{const b=$(id);need(b&&!b.disabled,'no button '+id);b.click()},pick=async name=>{await sources(1);const b=[...$('assets').children].find(b=>b.title===name&&b.lastChild.textContent!=='SHIP');need(b,name+' is not on the shelf');await b.onclick();need(doc.name===name,name+' did not open');mode=6;detail()}
 const until=async(fn,what)=>{for(let i=0;i<100&&!fn();i++)await sleep(50);need(fn(),what)}
 for(const name of ['Police officer','Nurse']){open(openMaster(name));mode=6;detail();vp.frame(doc.blocks,'Orbit');await capture('Shelf-'+name)}
 const f=$('make-pose');need(f,'nobody can be told what to do');f.value='sit';f.onchange();need(doc.blocks.length>20,'the seated person is gone');await capture('Shelf-Nurse-sitting');dirty(false) // discard the temporary smoke pose before changing shelves
 await pick('Train cab car');vp.frame(doc.blocks,'Orbit');await capture('Shelf-Train');let n=doc.blocks.length
 apply({op:'add',p:[0,4.2,0],s:[1,.4,1],color:'#ff0000',mat:4,part:'Roof'});mode=6;detail();press('driveSave');await until(()=>!changed,'the carriage did not save');press('trainReset');await until(()=>doc.blocks.length===n&&$('status').textContent.includes('back'),'the carriage did not come back')
 for(const name of ['Trawler','Grand liner']){const t=performance.now();await pick(name);vp.frame(doc.blocks,'Orbit');results.push(name+' '+doc.blocks.length+' '+Math.round(performance.now()-t)+' ms');await capture('Shelf-'+name)}
 await pick('Trawler');n=doc.blocks.length;const b=doc.blocks.find(b=>b.part.startsWith('Hull'));sel=new Set([b.id]);redraw();mode=6;detail();const c=$('shipPaint');c.value='#1f7a4a';c.onchange();mode=6;detail();await capture('Shelf-Trawler-green')
 $('shipName').value='Green Lady';press('shipCopy');await until(()=>doc.name==='Green Lady','no new ship');need(doc.blocks.length===n&&$('shipRemove'),'the new ship is not whole')
 press('shipSave');await until(()=>$('status').textContent.startsWith('Saved'),'the ship did not save');press('shipRemove');await until(()=>doc.name==='Trawler','the ship was not removed')
 await sources(0)
}
// Movements: open the page, look all round, change a pose by hand, save it and take it away.
async function moveSmoke(){
 const need=(ok,what)=>{if(!ok)throw Error('Moves: '+what)},until=async(fn,what)=>{for(let i=0;i<3000&&!fn();i++)await sleep(50);need(fn(),what+' ('+$('status').textContent+')')}
 const original=doc,oldMode=mode
 open(await api('load',{type:'fleet',id:19}));mode=6;detail()
 need($('cabinMap')&&$('detail').textContent.includes('Passenger grips'),'Aircraft tools missing')
 await capture('Moves-Cabin-setup')
 open(original);mode=oldMode;detail()
 mover=undefined;$('moves').click();await until(()=>mover,'the page did not open: '+$('body').textContent.slice(0,200));const names=mover.list().map(m=>m.name);need(names.includes('Limp')&&names.includes('Use the saw'),'the movements are missing')
 for(const [n,v,t] of [['Cabin hold','Free',.45],['Cabin brace','Side',.8],['Cabin crawl','Side',.5],['Cabin guide','Front',.4],['Limp','Free',.25],['Climb a ladder','Side',.4],['Kneel and treat','Free',.55],['Use the saw','Free',.3],['Shove','Side',.42],['Hobble','Free',.35],['Guard arm','Free',.29],['Signal help','Front',.42],['Duck and shield','Free',.26],['Catch breath','Side',.44],['Panic run','Free',.24],['Flinch','Free',.38],['Take cover','Side',.33],['Brace for fall','Free',.5]]){mover.show(n);mover.view(v);mover.at(t);await sleep(150);need(!$('mvFaults').querySelector('button')||n==='',n+': '+$('mvFaults').textContent);await capture('Moves-'+n.replaceAll(' ','-'))}
 mover.show('Hobble');$('mvWho').value='civilian';$('mvWho').onchange({target:$('mvWho')});mover.view('Front');$('mvLab').open=true;$('mvGroup').selectedIndex=1;$('mvGore').selectedIndex=2;$('mvWidth').value=119;$('mvWidth').oninput({target:$('mvWidth')});mover.at(.62);await sleep(160);await capture('Moves-Reaction')
 for(const joint of ['7','8','15','16']){
  $('mvHit').value=joint;need($('mvHit').value===joint,'missing limb preview')
  $('mvHit').onchange();await sleep(90);await capture('Moves-Joint-'+joint)
 }
 $('mvHit').value='auto';$('mvReset').click();$('mvLab').open=false
 mover.show('Shove');const was=mover.move.keys[0].pose.handRx;mover.grab('HandR',[.1,0,0]);need(mover.move.keys[0].pose.handRx>was+.03,'a hand does not follow the mouse');mover.undo();need(mover.move.keys[0].pose.handRx===was,'undo')
 const s=$('mvSeconds');s.value=1.5;s.onchange();mover.at(.62);$('mvAdd').click();need(mover.move.keys.length===9,'a pose was not added');$('mvCopy').click();await mover.save();need(mover.list().some(m=>m.name==='Shove copy'&&m.keys.length===9),'the copy was not saved: '+$('status').textContent);$('mvDrop').click();await until(()=>!mover.list().some(m=>m.name==='Shove copy'),'the copy was not removed')
 $('mvPlay').click();await sleep(300);$('mvPlay').click();$('modal').close();await until(()=>!$('modal').classList.contains('moving'),'closing')
}
async function weaponSmoke(){
 const root=modal('Weapons')
 await (await import('./weapon-panel.mjs')).weaponPanel(root,api)
 await sleep(180)
 if(!root.querySelector('.preview canvas')?.width)throw Error('Weapon preview')
 await capture('Weapons-Parts')
 const pick=root.querySelector('select')
 for(const i of [1,3,2]){pick.selectedIndex=i;pick.onchange()}
 const zoom=root.querySelectorAll('input')[3]
 zoom.value=3.5;zoom.oninput()
 await root.querySelector('.accent').onclick()
 if((await api('weapons'))[2].zoom!==3.5)throw Error('Sight magnification not saved')
 $('modal').close();await sleep(100)
}
async function horseSmoke(){
 const root=modal('Horse');await (await import('./horse-panel.mjs')).horsePanel(root,api);await sleep(900)
 if(!root.querySelector('.preview canvas')?.width)throw Error('Horse preview')
 await capture('Horse-Panel')
 const coat=root.querySelector('select'),pace=root.querySelectorAll('input[type=number]')[2];coat.selectedIndex=2;coat.onchange();pace.value=14;pace.oninput();await root.querySelector('.accent').onclick()
 const saved=(await api('horse')).horse;if(saved.coat!==2||saved.gallop!==14)throw Error('The horse was not saved');$('modal').close();await sleep(100)
}
if(initial.smoke&&initial.weaponsOnly){await weaponSmoke();await horseSmoke();await api('complete',{weapons:true,results})}
else if(initial.smoke&&initial.soundsOnly){
 const {checkSounds}=await import('./tests/sound-panel.mjs')
 await checkSounds({capture,sleep})
 await api('complete',{sounds:true,results})
}
else if(initial.smoke&&initial.shiftsOnly){
 await (await import('./routine-panel.mjs')).showRoutines(modal('People · Homes and shifts'),api)
 if(!$('levels').children.length)throw Error('No office floors')
 const before=$('summary').textContent;await sleep(400);await capture('Shifts-Day')
 $('hour').value=22;$('hour').oninput()
 if(before===$('summary').textContent)throw Error('Time did not change the roster')
 $('addShift').click();$('removeShift').click();await $('saveShifts').onclick()
 if(!$('shiftStatus').textContent.startsWith('Saved'))throw Error($('shiftStatus').textContent)
 await api('complete',{shifts:true,results})
}
else if(initial.smoke&&initial.facesOnly){
 const {checkFacePanel}=await import('./tests/face-panel.mjs')
 await checkFacePanel({capture,sleep})
 await api('complete',{faces:true,results})
}
else if(initial.smoke&&initial.movesOnly){await moveSmoke();await api('complete',{moves:true,results})}
else if(initial.smoke&&initial.shelvesOnly){await shelfSmoke();await api('complete',{shelves:true,results})}
else if(initial.smoke&&initial.mapsOnly){await mapSmoke();await api('complete',{maps:true,results})}
else if(initial.smoke){
 await weaponSmoke()
 await mapSmoke()
 await shelfSmoke()
 await moveSmoke()
 // Make tab: build, change, undo, swap a flat wall, furnish and measure.
 const press=id=>{const b=$(id);if(!b||b.disabled)throw Error('Make tab: '+id);b.click()},choose=(id,v)=>{const f=$(id);if(!f)throw Error('Make tab: '+id);f.value=v;f.onchange()}
 const showMake=()=>{sel.clear();mode=6;redraw();$('view').value='Orbit';vp.frame(doc.blocks,'Orbit')},kind=n=>{if($('makeAnother'))$('makeAnother').click();$('makeKind').children[n].click()}
 open(project());showMake();choose('makeStyle','Georgian townhouse');press('makeAdd');showMake()
 const wide=doc.blocks.length,high=bounds(doc.blocks).s[1];if(wide<3000||!doc.recipes)throw Error('Make a building')
 press('reliefCheck');if(!$('reliefResult').textContent.includes('Bell Street standard'))throw Error('Relief check')
 await capture('Make-building')
 choose('makeFloors','2');if(doc.blocks.length>=wide||bounds(doc.blocks).s[1]>high-3)throw Error('Change floors')
 $('undo').click();if(doc.blocks.length!==wide)throw Error('Undo a rebuild')
 open(project());apply({op:'add',p:[0,.05,0],s:[8,.1,8],color:'#777777',mat:0,part:'Floor'},{op:'add',p:[0,3.1,3.85],s:[8,6,.3],color:'#aa5533',mat:3,part:'Flat wall'})
 showMake();kind(1);choose('makeStyle','Edwardian villa');sel=new Set(doc.blocks.filter(b=>b.part==='Flat wall').map(b=>b.id));redraw()
 await capture('Make-flat-wall');press('makeReplace');showMake()
 if(doc.blocks.some(b=>b.part==='Flat wall')||doc.blocks.length<200)throw Error('Replace a flat wall')
 await capture('Make-facade')
 open(project());showMake();kind(2);choose('makeStyle','Living room');press('makeAdd');press('makeNext');if(sel.size)throw Error('New work should not stay highlighted');press('makeAnother');if(!$('makeKind'))throw Error('Start another item');kind(3);choose('makeStyle','plant');press('makeAdd');if(Object.keys(doc.recipes).length!==2)throw Error('Add a second item');$('undo').click();vp.frame(doc.blocks,'Orbit');$('cutview').click();vp.slice(.8);await capture('Make-room');$('cutview').click()
 open(project());showMake();kind(3);choose('makeStyle','piano');press('makeAdd');showMake();await capture('Make-object')
 // A master, two copies of it, and a change that reaches only one of them.
 open(project());showMake();kind(0);choose('makeStyle','Cottage');press('makeAdd');showMake()
 {const first=Object.keys(doc.recipes)[0];learn([newMaster('Smoke cottage',doc,{instance:first})]);apply({op:'link',instance:first,master:'Smoke cottage'});showMake()
 if($('makeStyle')||$('makeSeed')||!$('masterEdit')||!$('makeScheme'))throw Error('A linked copy shows the wrong settings')
 await capture('Master-copy');press('makeAnother');press('makeMasters');if($('makeMaster').value!=='Smoke cottage')throw Error('Pick a master')
 $('detail').querySelector('input[title=X]').value=20;press('makeAdd');showMake();choose('makeScheme','3')
 const all=Object.values(doc.recipes);if(all.length!==2||all.some(r=>r.master!=='Smoke cottage')||all[1].own.scheme!==3||all[0].own.scheme!==undefined)throw Error('Linked copies')
 press('masterUnlink');showMake();if(Object.values(doc.recipes).filter(r=>r.master).length!==1||!$('makeStyle')||!$('masterKeep'))throw Error('Unlink a copy')
 $('undo').click();dirty(false);await masterShelf.open('Smoke cottage');showMake();if(doc.masterFor!=='Smoke cottage'||!$('masterSave')||!$('makeWidth'))throw Error('Open a master')
 await capture('Master-open');learn(initial.masters);dirty(false)}
 open(project());showMake();kind(0);choose('makePlace','63023');press('makeFit')
 const lot=initial.plots.find(p=>p.plot===63023);if(+$('makeWidth').value!==lot.width)throw Error('Fit to plot')
 dirty(false);press('makeBuild');for(let i=0;i<40&&doc.plot!==63023;i++)await sleep(50)
 if(doc.plot!==63023||mode!==6)throw Error('Build on a plot');await capture('Make-plot');dirty(false)
 open(await api('load',{type:'saved',id:'The Fox 06'}))
 $('plan').click();await sleep(120)
 $('storey').value=-1;$('storey').onchange()
 await capture('Fox-plan')
 const before=doc.blocks.length
 Array.from($('pens').children).find(b=>b.textContent==='Window').click()
 const canvas=$('drawing')
 canvas.onpointerdown({offsetX:100,offsetY:70,button:0})
 canvas.onpointerup({offsetX:350,offsetY:70})
 $('place').click()
 if(doc.blocks.length<=before)throw Error('Floor plan window creation')
 $('prior').click();if(doc.blocks.length!==before)throw Error('Floor plan undo')
 $('next').click();if(doc.blocks.length<=before)throw Error('Floor plan redo')
 $('prior').click()
 $('modal').close();await sleep(100)
 if(!$('stage').closest('section'))throw Error('Restore main viewport')
 open(initial.doc)
 let id=doc.blocks[0].id,x=doc.blocks[0].p[0]
 apply({op:'move',where:{id},by:[1,0,0]});if(doc.blocks[0].p[0]!==x+1)throw Error('move')
 $('move').click();await sleep(30);$('select').click();$('undo').click();if(doc.blocks[0].p[0]!==x)throw Error('undo')
 $('redo').click();$('undo').click();$('cutview').click();$('grid').click();$('grid').click()
 for(let i=1;i<4;i++){mode=i;detail()}
 await sources(1)
 for(let slot of [0,10,8,14]){open(await api('load',{type:'fleet',id:slot}));await capture(doc.name+'-Studio')}
 await sources(0);open(await api('load',{type:'bell',id:63000}));await capture('Fox-Studio')
 await sources(3);open(await api('load',{type:'saved',id:'Foundry bench'}));await capture('Bench-Studio')
 open(await api('load',{type:'saved',id:'Bell Street kiosk'}))
 const historyList=await api('history',doc.name)
 if(!Array.isArray(historyList))throw Error('History lookup failed')
 if(historyList.length)check(await api('revision',historyList[0]))
 if(doc.blocks.length<300)throw Error('Project reload')
 mode=2;detail();await capture('Kiosk-test')
 open(await api('load',{type:'saved',id:'Garden bench'}))
 mode=4;detail();$('addform').click()
 if(!doc.blocks.some(b=>b.part.includes('Casing')))throw Error('Add component')
 $('rebuildform').click();$('coat').click()
 if(!picked().some(b=>b.finish))throw Error('Apply finish')
 open(await api('load',{type:'saved',id:'Garden bench'}))
 mode=4;detail();await capture('Garden-lit')
 $('style').value='Voxel AO';vp.mode('Voxel AO');await capture('Garden-AO')
 open(await api('load',{type:'bell',id:63000}));await capture('Pub-AO')
 $('style').value='Lit';vp.mode('Lit')
 open(await api('load',{type:'saved',id:'Garden bench'}))
 mode=2;detail();$('selection-check').click();if(!$('modal').open)throw Error('Selection inspection');$('modal').close();diagnostics();await capture('Garden-inspection');$('modal').close()
 const fold=$('tree').querySelector('.fold');if(!fold)throw Error('Missing assembly hierarchy')
 fold.click();if(!$('tree').textContent.includes('Frame'))throw Error('Assembly not expanded')
 $('view').value='Front';vp.frame(doc.blocks,'Front');vp.calibrate(122)
 await capture('Garden-front');
 open(await api('load',{type:'saved',id:'Bell Street kiosk'}))
 if(initial.integration){const original=await api('scene',[]);if(original.scene.length!==185)throw Error('Imported street');const r=await api('run',{doc,mode:'compare',cam:{from:[-8.267,1.54,-4.834],to:[-8.325,1.49,-5.468],lens:.76},width:1600});report(r);await capture('Compare');if(r.pics.length!==4)throw Error('Missing comparison images')}
 }
 await api('complete',{results})
}
init().catch(error)


function numeric(label,v,min,max,step=1,root=$('detail')){
 const input=el('input','')
 Object.assign(input,{type:'number',value:v,min,max,step})
 root.append(el('label',label),input)
 return input
}
function selectBox(label,items,current,root=$('detail')){
 const select=el('select','');select.className='wide'
 for(const name of items)select.append(el('option',name))
 if(items.includes(current))select.value=current
 root.append(el('label',label),select)
 return select
}
function advanced(a,chosen,where,box){
 if((doc.slot>=12&&doc.slot<20)){line('This aircraft uses a fixed mesh. Use Inspect to edit its existing nodes.');return}
 const id=chosen[0]?.instance,recipe=doc.recipes?.[id],partList=Object.keys(forms)
 title('Component library')
 const actions=row()
 btn('Store selection',storeComponent,actions).disabled=!chosen.length
 btn('Insert saved',insertComponent,actions)
 if(chosen.length){
  const face=selectBox('Surface',faces,lastFace),pattern=selectBox('Detail',patterns)
  const repeat=numeric('Count',8,2,64)
  btn('Add raised detail',()=>apply({op:'detail',where,face:face.value,pattern:pattern.value,n:+repeat.value})).id='addDetail'
 }
 title('Parametric components')
 const shape=selectBox('Profile',partList,recipe?.shape)
 let dims=recipe?.s||forms[shape.value]
 const p=inputs('Centre   /   X    Y    Z',recipe?.p||[0,dims[1]/2,0]),c=a.lastElementChild
 const s=inputs('Size   /   metres',dims),sizes=a.lastElementChild
 const steps=numeric('Sections',recipe?.n||14,3,64)
 const stations=el('textarea','');stations.style.minHeight='64px';stations.placeholder='Optional [position, width] pairs'
 if(recipe?.stations)stations.value=JSON.stringify(recipe.stations)
 const label=el('label','Curve stations   /   normalised pairs')
 a.append(label,stations)
 const toggle=()=>label.hidden=stations.hidden=!['Round body','Open hull'].includes(shape.value)
 shape.onchange=()=>{
 toggle();const v=forms[shape.value]
 for(let i=0;i<3;i++)sizes.children[i].value=v[i]
 c.children[1].value=v[1]/2;stations.value=''
 };toggle()
 const generate=replace=>{
 try{
 const args={op:replace?'rebuild':'component',shape:shape.value,p:p(),s:s(),n:+steps.value,owner:chosen[0]?.owner,zone:chosen[0]?.zone}
 if(!stations.hidden&&stations.value.trim())args.stations=JSON.parse(stations.value)
 if(replace){args.instance=id;args.owner=recipe.owner;args.zone=recipe.zone}
 apply(args);if(picked().length)vp.frame(picked())
 }catch(e){status(e.message)}
 }
 btn('Add component',()=>generate(false),a,true).id='addform'
 if(recipe){
 btn('Rebuild '+id,()=>generate(true)).id='rebuildform'
 line('Rebuilding replaces this generated instance, including manual changes to its parts. Undo restores it.')
 }
 hr();title('Sculpt')
 const radius=numeric('Bevel radius   /   metres',.01,.001,1,.005)
 const r=row()
 btn('Bevel selection',()=>apply({op:'bevel',where,n:3,radius:+radius.value}),r)
 btn('Voxel ellipsoid',()=>apply({op:'sculpt',p:p(),s:s(),step:+$('snap').value,mat,color:paint,part:'Clay'}),r)
 line('The brush uses Centre, Size and Snap. Use Erase to carve individual voxels.')
 hr();title('Built-in finish')
 const skin=selectBox('Fabric, carpet, tile and paint',skins,skins[chosen[0]?.skin??0])
 skin.id='skin'
 btn('Apply to selection',()=>apply({op:'skin',where,skin:skins.indexOf(skin.value)})).id='applySkin'
 line('Stays with the blocks when the building goes into the game. Works on concrete, wood and prop blocks.')
 hr();title('Surface finish')
 const choice=selectBox('Preset',Object.keys(presets),chosen[0]?.finish),wear=el('input','')
 wear.type='range';wear.max=100;wear.value=Math.round((chosen[0]?.wear??.45)*100)
 a.append(el('label','Variation and wear'),wear)
 const seed=numeric('Variation seed',27,0,99999)
 btn('Finish selection',()=>apply({op:'finish',where,preset:choice.value,wear:wear.value/100,seed:+seed.value})).id='coat'
 line('Presets replace Workshop finishes. Use Finish for native surface detail.')
}
function calibrate(match=false){
 match=match===true
 const ref=$('reference')
 if(!ref.naturalWidth){status('Load a reference image first');return}
 if(!['Front','Top','Left','Right','Rear','Bottom'].includes($('view').value)){
 $('view').value='Front';vp.frame(doc.blocks,'Front')
 }
 ref.hidden=false
 const root=modal(match?'Align to selection':'Calibrate reference')
 const dist=numeric('Known length in metres',1,.001,9999,.01,root)
 const state=el('p','Click two ends of the known dimension in this image.')
 const canvas=el('canvas','');canvas.className='ruler';canvas.width=ref.naturalWidth;canvas.height=ref.naturalHeight;const ctx=canvas.getContext('2d')
 if(match){dist.previousSibling.hidden=dist.hidden=true;state.textContent='Mark the left and right ends of the selected width at mid-height.'}
 root.append(state,canvas)
 const points=[]
 function draw(){
 ctx.drawImage(ref,0,0)
 ctx.fillStyle=ctx.strokeStyle='#57ffd3';ctx.lineWidth=canvas.width/450
 ctx.beginPath()
 for(let [x,y] of points){ctx.lineTo(x,y);ctx.fillRect(x-canvas.width*.005,y-canvas.width*.005,canvas.width*.01,canvas.width*.01)}
 ctx.stroke()
 }
 canvas.onclick=e=>{
 if(points.length===2)points.length=0
 points.push([e.offsetX*canvas.width/canvas.clientWidth,e.offsetY*canvas.height/canvas.clientHeight]);draw()
 state.textContent=points.length===2?(match?'Apply to centre, rotate and scale the image.':'Set the known length and apply the scale.'):'Choose the second point.'
 }
 draw()
 btn(match?'Align image':'Apply scale',()=>{
 try{
 if(match){
  const bs=picked(),v=$('view').value
  vp.frame(bs,v)
  const span=bounds(bs).s[['Left','Right'].includes(v)?2:0]*vp.ppm()
  const {x,y,angle,scale}=alignment(points,[ref.naturalWidth,ref.naturalHeight],[ref.clientWidth,ref.clientHeight],span)
  Object.assign(ref.style,{left:'0px',top:'0px',scale:'1',transform:'translate('+x+'px,'+y+'px) rotate('+angle+'rad) scale('+scale+')'})
  $('modal').close();status('Reference aligned to selection');return
 }
 const ppm=calibration(points,+dist.value)*Math.min(ref.clientWidth/ref.naturalWidth,ref.clientHeight/ref.naturalHeight)*(parseFloat(ref.style.scale)||1)
 vp.calibrate(ppm);$('modal').close();status('Calibrated to '+ppm.toFixed(2)+' px/m. Panning and zooming change alignment.')
 }catch(e){state.textContent=e.message}
 },root,true)
}
function diagnostics(){
 const qa=inspect(doc)
 const root=modal('Asset diagnostics')
 root.append(el('h3',qa.status+'   /   '+(qa.score===null?'Mesh inspection':qa.score+'% of static checks passed')),el('p',qa.count+' pieces   ·   '+(qa.limit??'No fixed')+' piece budget   ·   '+qa.contacts+' contacts   ·   '+qa.embedded+' intersecting pairs'))
 root.append(el('p','Checks use box geometry. Intersections can be intentional. Visual quality and simulation need a separate review.'))
 for(let m of [...qa.faults,...qa.warnings])root.append(el('p',m))
 for(const [key,ids] of Object.entries(qa.issues))if(ids.length)btn('Select '+key+'   /   '+ids.length,()=>{sel=new Set(ids);$('modal').close();redraw();vp.frame(picked())},root)
 const r=el('div','');r.className='row';root.append(r)
 for(let [op,name] of [['repair','Remove exact duplicates'],['optimise','Merge adjacent blocks']]){
 if((doc.slot>=12&&doc.slot<20)||!doc.blocks.length)break
 const out=transact(doc,[{op,where:{}}]).doc,delta=doc.blocks.length-out.blocks.length
 btn(name+'   ·   '+delta+' fewer',()=>{$('modal').close();apply({op,where:{}});sel.clear();redraw()},r,true).disabled=!delta
 }
 root.append(el('p','Only new blocks are eligible. Merging changes fracture boundaries. Test damage after any merge.'))
}
async function inspection(full){
 if(busy)return status('Another native test is running')
 busy=true;$('preview').disabled=true
 status(full?'Benchmarking 13 scenarios in 4K…':'Checking native captures, damage and access…')
 try{
 const r=await api('evaluate',{doc,full,cam:!full&&camMode?vp.camera():null})
 const root=modal('Inspection   /   '+r.status)
 if(r.comparison)root.append(el('pre',Object.entries(r.comparison).map(([k,v])=>k+' · '+v.current+' total · '+v.added.length+' newly flagged').join('\n')))
 root.append(el('p',r.dir),el('pre',[r.access,...r.failed,...r.geometry.faults,...r.geometry.warnings].filter(Boolean).join('\n')))
 for(const run of r.runs)root.append(el('h3',run.mode),el('pre',run.summary.join('\n')))
 if(r.frames)root.append(el('pre',r.frames.map(f=>f.name+'   '+f.fps+' FPS   ·   '+f.slowestPercent+' slowest 1%   ·   '+f.peakMs+' ms peak').join('\n')))
 const gallery=el('div','');gallery.className='contactSheet';root.append(gallery)
 for(const path of r.pictures){
 const fig=el('div',''),img=el('img','');img.src=path;img.onclick=()=>fig.classList.toggle('large')
 fig.append(el('h3',path.split('/').pop()),img);gallery.append(fig)
 }
 status('Inspection saved   /   '+r.dir)
 }catch(e){status(e.message)}finally{busy=false;$('preview').disabled=false}
}
function pathDialog(){
 const root=modal('Player clearance'),input=el('textarea','')
 root.append(el('p','Set a path of local foot positions [x, y, z] in metres. This is a box sweep, so exclude stairs and include the intended floor height.'))
 input.value=JSON.stringify([[0,0,-1],[0,0,1]])
 const w=numeric('Player width',.58,.1,5,.01,root),h=numeric('Headroom',1.82,.2,6,.01,root),result=el('p','')
 root.append(input,result)
 btn('Check route',()=>{
 try{
 const r=inspect(doc,{routes:[{points:JSON.parse(input.value),width:+w.value,height:+h.value}]})
 if(!r.issues.blocked.length){result.textContent='Route clear';return}
 sel=new Set(r.issues.blocked);$('modal').close();hidden.clear();redraw();vp.frame(picked());status(sel.size+' obstructions selected')
 }catch(e){result.textContent=e.message}
 },root,true)
}

function shipSettings(){
 const root=modal('Ship settings'),form=el('div',''),fields={}
 form.className='shipFields'
 const headings={tonnes:'Handling',deck:'Buoyancy',aft:'Flood compartments',helmX:'Helm'}
 const summary=el('p','')
 const plan=el('canvas','');plan.className='holds';plan.width=920;plan.height=130
 const ctx=plan.getContext('2d')
 root.append(form,plan,summary)
 const layout=el('select','');layout.id='ship-layout'
 layout.append(new Option('4 compartments','4'),new Option('6 compartments','6'))
 layout.value=doc.ship.forwardSplit==null?'4':'6'
 const extra=el('div','')
 const second=numeric('Second bulkhead X · m',doc.ship.forwardSplit??(doc.ship.split+doc.ship.bow)*.5,-99,99,.01,extra)
 second.id='ship-forwardSplit';second.oninput=update
 layout.onchange=update
 const values=()=>({...Object.fromEntries(Object.entries(fields).map(([k,input])=>[k,input.valueAsNumber])),forwardSplit:layout.value==='6'?second.valueAsNumber:null})
 function update(){
  extra.hidden=layout.value!=='6'
  ctx.clearRect(0,0,920,130)
  try{
   const s=validateShip(values()),limits=[s.aft,s.split,...(s.forwardSplit==null?[]:[s.forwardSplit]),s.bow],n=limits.length-1
   ctx.font='16px Segoe UI';ctx.textAlign='center';ctx.textBaseline='middle'
   for(let i=0;i<2*n;i++){
    const j=i%n,forward=j===n-1,x=920*(limits[j]-s.aft)/(s.bow-s.aft),w=920*(limits[j+1]-limits[j])/(s.bow-s.aft),y=i<n?0:65
    ctx.fillStyle=forward?'#30526a':j?'#494360':'#27524e';ctx.fillRect(x+1,y+1,w-2,63)
    ctx.fillStyle='#e6f4f4';ctx.fillText((i<n?'Port':'Starboard')+(forward?' forward':j?' midship':' aft')+'   '+(s.volume*w/1840).toFixed(1)+' m³',x+w/2,y+32,Math.max(1,w-8))
   }
   summary.textContent='X points towards the bow. Y is measured from the waterline. Changing hold limits moves the internal partitions. Edit the hull and deck panels separately.'
   return s
  }catch(e){summary.textContent=e.message}
 }
 for(const [key,[label,,min,max]] of Object.entries(shipFields)){
  if(headings[key])form.append(el('h3',headings[key]))
  const field=el('div','');form.append(field)
  fields[key]=numeric(label,doc.ship[key],min,max,.01,field);fields[key].oninput=update
  fields[key].id='ship-'+key
  if(key==='outer'){const cell=el('div','');cell.append(el('label','Layout'),layout);form.append(cell,extra)}
 }
 update()
 btn('Apply ship settings',()=>{const settings=update();if(settings){$('modal').close();apply({op:'ship',settings})}},root,true).id='applyShip'
}
function storeComponent(){
 const root=modal('Store selection'),name=el('input',''),message=el('p','Use a unique name. The component will be centred at its insertion point.')
 name.placeholder='Component name';root.append(name,message)
 const blocks=componentBlocks(picked())
 btn('Save to component library',async()=>{
  try{await api('store-component',{name:name.value.trim(),blocks});$('modal').close();status('Stored '+name.value)}
  catch(e){message.textContent=e.message.includes('EEXIST')?'Name already in use. Choose another name.':e.message}
 },root,true)
}
async function insertComponent(){
 const names=await api('components'),root=modal('Insert saved component')
 if(!names.length){root.append(el('p','Select blocks and choose Store selection in Shape.'));return}
 const name=selectBox('Component',names,names[0],root),b=picked()[0]
 const pos=(b?bounds(picked()).c:[0,0,0]).map((x,i)=>numeric('Centre '+['X','Y','Z'][i],x,-500,500,.1,root))
 btn('Insert',async()=>{
  const blocks=await api('component',name.value)
  $('modal').close()
  apply({op:'insert',part:name.value,blocks,by:pos.map(f=>f.valueAsNumber),zone:b?.zone,owner:b?.owner})
  if(picked().length)vp.frame(picked())
 },root,true)
}
async function inspectSurfaces(){
 if(busy)return
 const bs=sel.size?picked():doc.blocks,shots=closeups(doc,bs)
 if(!shots.length)return status('No exposed face found. Select a different part.')
 busy=true
 const original=vp.camera(),root=modal('Surface inspection'),progress=el('p','Preparing native views…')
 root.append(progress)
 const gallery=el('div','');gallery.className='surfaceGallery';root.append(gallery)
 const results=[]
 const restore=()=>{if($('view').value==='Orbit')vp.aim(original.from,original.to,original.lens)}
 let chosen=false
 try{
  hidden.clear();section=false;$('slice').value=100;$('cutview').classList.remove('on')
  if(!$('style').value.startsWith('Native'))$('style').value='Native'
  const orbit=$('view').value==='Orbit'
  $('view').value='Orbit';$('grid').classList.remove('on')
  vp.slice(1);vp.mode($('style').value);redraw()
  if(!orbit)vp.frame(bs,'Orbit')
  for(const shot of shots){
   if(!$('modal').open||!root.contains(progress))break
   progress.textContent='Rendering close-up '+(results.length+1)+' of '+shots.length+'…'
   vp.aim(shot.from,shot.to,shot.lens);await vp.settled()
   const img=$('nativeImage')
   if(img.hidden)throw Error('Native view unavailable')
   const canvas=el('canvas',''),ctx=canvas.getContext('2d')
   canvas.width=480;canvas.height=Math.round(480*img.height/img.width)
   ctx.translate(0,canvas.height);ctx.scale(1,-1);ctx.drawImage(img,0,0,480,canvas.height)
   const score=variation(ctx.getImageData(0,0,480,canvas.height).data,480,canvas.height)
   const card=el('button','')
   card.append(canvas,el('b',shot.part+' · '+shot.face),el('span','Local contrast '+score.toFixed(2)+'   ·   Edit finish →'))
   card.onclick=()=>{
    chosen=true;lastFace=shot.face;sel=new Set([shot.id]);mode=5
    $('modal').close();redraw();vp.aim(shot.from,shot.to,shot.lens)
   }
   results.push({score,card})
  }
  results.sort((a,b)=>a.score-b.score)
  gallery.append(...results.map(r=>r.card))
  progress.textContent='Large faces, lowest local contrast first. Click a view to edit that part. A smooth finish can be intentional.'
 }catch(e){progress.textContent=e.message}
 finally{busy=false;if(!chosen)restore()}
}
