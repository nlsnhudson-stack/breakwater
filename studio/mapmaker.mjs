// The map maker: a plan seen from above. Roads are drawn on squares, plots
// appear along them, and masters are dropped on the plots. Everything on the
// map is a name and a place, so changing a master changes every copy.
import * as M from './maps.mjs'
import {masters,masterOf,ownKeys,specOf} from './masters.mjs'
import {tile,half,kerbAt} from './roads.mjs'
import {schemeNames,looks} from './construct.mjs'
const tools=[['Select','Click anything to change it. Drag a building along the street. Delete removes it.'],['Road','Drag from square to square. Corners and junctions make themselves.'],['Erase','Click or drag over roads, buildings, objects or vehicles.'],['Building','Choose a master, then click beside a road. It snaps to the nearest free plot.'],['Object','Choose a master, then click where it stands. R turns it.'],['Vehicle','Choose a vehicle, then click the side of a straight road.'],['Crossing','Click a straight piece of road to add or remove a zebra crossing.'],['Bus stop','Click a straight piece of road. Click again to move the shelter across, then to remove it.'],['Start','Click where the player begins.']]
const grounds={Grass:'#3d4f35',Paving:'#5a5852',Earth:'#54483a'}
const tint=name=>{let h=7;for(const c of name)h=(h*31+c.charCodeAt(0))>>>0;return h%360}
export const isBuilding=m=>m.spec.kind==='Building'
export function mapMaker(root,{api,status,openMaster,openVehicle,first}){
 const modal=root.closest('dialog');modal.classList.add('architect','mapping')
 root.innerHTML=`<div class="draught">
 <div class="planbar"><b>Map</b><select id="mapList" aria-label="Open a map"></select><input id="mapName" maxlength="60" aria-label="Map name">
 <button id="mapNew">New</button><button id="mapSave">Save</button>
 <label>Ground <select id="mapGround">${Object.keys(grounds).map(g=>`<option>${g}`).join('')}</select></label>
 <label>Moving vehicles <input type="number" id="mapTraffic" min="0" max="${M.mapLimits.traffic}"></label><div class="grow"></div>
 <button id="mapFit">Fit</button><button id="mapUndo">Undo</button><button id="mapRedo">Redo</button></div>
 <div class="planrail"><h3>Tools</h3><div id="pens"></div><p id="hint"></p><h3 id="stockTitle"></h3><div id="stock" class="list"></div>
 <div id="filling"><button class="wide accent" id="fill">Fill every free plot</button><p>Uses the ticked masters, each with its own colours and name.</p></div></div>
 <div class="planpad"><canvas id="drawing"></canvas></div>
 <div class="proof mapside"><div class="planread"><b id="measure"></b><p id="planmsg"></p></div><div class="mapfields" id="mapFields"></div>
 <div class="mapviews"><button class="accent wide" id="mapPlay">▷　Play this map</button><button class="wide" id="mapLook">Show it in 3D</button><img id="mapPicture" alt="" hidden></div></div>
 <div class="planfoot"><span id="coords"></span><span id="scale"></span><span>Wheel to zoom　·　Right drag to pan</span></div></div>`
 const $=id=>root.querySelector('#'+id),canvas=$('drawing'),ctx=canvas.getContext('2d'),el=(t,x)=>{const e=document.createElement(t);if(x!==undefined)e.textContent=x;return e}
 let map=first??M.newMap('New map'),tool='Road',centre=[0,0],zoom=5,W=1,H=1,pan,drag,hover,ghost,selected,turn=0,saved=JSON.stringify(map),undo=[],redo=[],busy=false
 const pick={Building:masters().find(isBuilding)?.name,Object:'Telephone box',Vehicle:0},ticked=new Set(['Victorian terrace','Georgian townhouse','Shop parade'].filter(masterOf))
 if(M.modelOf(pick.Vehicle)===undefined)pick.Vehicle=0
 const asDesign=v=>/^\d+$/.test(v)?+v:v
 const say=t=>{$('planmsg').textContent=t;status(t)}
 const attempt=(fn,quiet)=>{const before=JSON.stringify(map);try{const r=fn();if(JSON.stringify(map)!==before){undo.push(before);if(undo.length>80)undo.shift();redo=[]}refresh();return r}catch(e){map=JSON.parse(before);if(!quiet)say(e.message);refresh()}}
 const travel=(from,to)=>{if(!from.length)return;to.push(JSON.stringify(map));map=JSON.parse(from.pop());selected=undefined;refresh()}
 const sx=x=>W/2+zoom*(x-centre[0]),sz=z=>H/2+zoom*(z-centre[1]),at=e=>{const r=canvas.getBoundingClientRect();return [centre[0]+(e.clientX-r.left-W/2)/zoom,centre[1]+(e.clientY-r.top-H/2)/zoom]}
 const everything=()=>[...map.cars,...map.objects,...map.buildings]
 const rect=(b,w)=>{const f=M.footprint(b,w);return [sx(f.x0),sz(f.z0),zoom*(f.x1-f.x0),zoom*(f.z1-f.z0)]}
 function under(x,z){
  for(const c of map.cars)if(Math.hypot(c.x-x,c.z-z)<2.6)return c
  for(const o of map.objects)if(Math.hypot(o.x-x,o.z-z)<Math.max(1.2,6/zoom))return o
  return map.buildings.find(b=>{const f=M.footprint(b);return x>f.x0&&x<f.x1&&z>f.z0&&z<f.z1})
 }
 const lineTo=(a,b)=>{const out=[a];let [i,j]=a;while(i!==b[0]||j!==b[1]){if(Math.abs(b[0]-i)>=Math.abs(b[1]-j))i+=Math.sign(b[0]-i);else j+=Math.sign(b[1]-j);out.push([i,j])}return out}

 // ---- Drawing the plan
 function piece(c){
  const x=sx(c.x),z=sz(c.z),u=zoom,h=half*u;ctx.fillStyle='#9a978d';ctx.fillRect(x-h,z-h,2*h,2*h)
  ctx.save();ctx.translate(x,z);ctx.beginPath();ctx.rect(-h,-h,2*h,2*h);ctx.clip();ctx.rotate(-c.turn*Math.PI/2)
  const k=kerbAt*u;ctx.fillStyle='#3a3e43';ctx.beginPath()
  if(['Straight','Zebra crossing','Bus stop'].includes(c.piece))ctx.rect(-h,-k,2*h,2*k)
  else if(c.piece==='Bend'){ctx.arc(h,-h,(tile-kerbAt)*u,Math.PI/2,Math.PI);ctx.arc(h,-h,k,Math.PI,Math.PI/2,true)}
  else if(c.piece==='Dead end'){ctx.arc(0,0,6.9*u,0,7);ctx.rect(0,-k,h,2*k)}
  else{ctx.rect(-h,-k,2*h,2*k);ctx.rect(-k,-h,2*k,c.piece==='Crossroads'?2*h:h)}
  ctx.fill()
  if(zoom>2){
   ctx.fillStyle='#d8d6ca';if(['Straight','Bus stop'].includes(c.piece))for(let i=0;i<3;i++)ctx.fillRect((-half+1.8+i*5.667)*u,-.12*u,2.1*u,Math.max(1,.24*u))
   if(c.piece==='Zebra crossing')for(let i=0;i<9;i++)ctx.fillRect(-1.6*u,(.947*(i-4)-.24)*u,3.2*u,.48*u)
   if(c.piece==='Bus stop'){ctx.fillStyle='#e2b547';ctx.fillRect(-8*u,(kerbAt-.6)*u,16*u,Math.max(1,.25*u));ctx.fillRect(-u,5*u,4*u,1.2*u)}
  }
  ctx.restore()
 }
 function house(b,w,style){
  const r=rect(b,w),m=masterOf(b.master),hue=tint(b.master);ctx.fillStyle=style??(m?`hsl(${hue} 34% 42%)`:'#b3403a');ctx.fillRect(...r);ctx.strokeStyle=b.id&&b.id===selected?.id?'#83edd0':'#12161b';ctx.lineWidth=b.id&&b.id===selected?.id?3:1;ctx.strokeRect(...r)
  // A pale line marks the front.
  ctx.fillStyle=`hsl(${hue} 50% 72%)`;const t=Math.max(2,.7*zoom),[x,z,a,d]=r;if(b.turn===0)ctx.fillRect(x,z+d-t,a,t);if(b.turn===2)ctx.fillRect(x,z,a,t);if(b.turn===1)ctx.fillRect(x+a-t,z,t,d);if(b.turn===3)ctx.fillRect(x,z,t,d)
  if(zoom>5.5&&!style){ctx.save();ctx.beginPath();ctx.rect(...r);ctx.clip();ctx.fillStyle='#fff';ctx.font='11px Segoe UI';ctx.textAlign='center';ctx.translate(x+a/2,z+d/2);if(d>a)ctx.rotate(-Math.PI/2);ctx.fillText(b.own?.title||b.master,0,4);ctx.restore()}
 }
 function vehicle(c,ghostly){
  const long=[8,9,10,13,19].includes(M.baseDesign(c.design))?11:M.baseDesign(c.design)>24?2:4.4,side=c.turn&1,l=long*zoom,w=(long>5?2.5:long<3?.7:1.8)*zoom,[ox,oz]=[[-1,0],[0,1],[1,0],[0,-1]][c.turn]
  const x=sx(c.x)+ox*w*.42,z=sz(c.z)+oz*w*.42;ctx.fillStyle=ghostly?'#83edd0aa':c.design===8?'#c2342c':'#d9a441';const r=side?[x-l/2,z-w/2,l,w]:[x-w/2,z-l/2,w,l];ctx.fillRect(...r)
  if(c.id&&c.id===selected?.id){ctx.strokeStyle='#83edd0';ctx.lineWidth=2;ctx.strokeRect(...r)}
 }
 function thing(o,ghostly){
  const x=sx(o.x),z=sz(o.z),r=Math.max(3,.7*zoom);ctx.fillStyle=ghostly?'#83edd0aa':`hsl(${tint(o.master)} 55% 60%)`;ctx.beginPath();ctx.arc(x,z,r,0,7);ctx.fill()
  const [fx,fz]=[[0,1],[1,0],[0,-1],[-1,0]][o.turn];ctx.strokeStyle='#fff';ctx.lineWidth=1.5;ctx.beginPath();ctx.moveTo(x,z);ctx.lineTo(x+fx*r*1.5,z+fz*r*1.5);ctx.stroke()
  if(o.id&&o.id===selected?.id){ctx.strokeStyle='#83edd0';ctx.beginPath();ctx.arc(x,z,r+3,0,7);ctx.stroke()}
 }
 function draw(){
  const scale=devicePixelRatio||1,r=canvas.getBoundingClientRect();W=r.width;H=r.height;if(!W||!H)return
  if(canvas.width!==Math.round(W*scale)||canvas.height!==Math.round(H*scale)){canvas.width=Math.round(W*scale);canvas.height=Math.round(H*scale)}
  ctx.setTransform(scale,0,0,scale,0,0);ctx.fillStyle=grounds[map.ground]??grounds.Grass;ctx.fillRect(0,0,W,H)
  // The squares that roads are drawn on.
  if(zoom>1.4){ctx.strokeStyle='#ffffff12';ctx.lineWidth=1;ctx.beginPath();const a=M.cellAt(...[centre[0]-W/2/zoom,centre[1]-H/2/zoom]),b=M.cellAt(...[centre[0]+W/2/zoom,centre[1]+H/2/zoom]);for(let i=a[0];i<=b[0]+1;i++){const x=sx(i*tile-half);ctx.moveTo(x,0);ctx.lineTo(x,H)}for(let j=a[1];j<=b[1]+1;j++){const z=sz(j*tile-half);ctx.moveTo(0,z);ctx.lineTo(W,z)}ctx.stroke()}
  for(const c of M.roadCells(map))piece(c)
  // Free plots, while something is being placed on them.
  if(['Building','Road'].includes(tool)){ctx.fillStyle='#83edd018';for(const f of M.frontages(map)){const mid=(f.a+f.b)/2,p={...M.pointOn(f,mid),turn:f.turn};ctx.fillRect(...rect(p,f.b-f.a))}}
  for(const b of map.buildings)house(b)
  for(const o of map.objects)thing(o);for(const c of map.cars)vehicle(c)
  const s=M.starting(map),x=sx(s.x),z=sz(s.z),r2=Math.max(6,zoom);ctx.fillStyle='#fff';ctx.strokeStyle='#17191e';ctx.lineWidth=2;ctx.beginPath();ctx.arc(x,z,r2,0,7);ctx.fill();ctx.stroke();ctx.strokeStyle='#fff';ctx.beginPath();ctx.moveTo(x,z);ctx.lineTo(x+Math.sin(s.yaw)*r2*2,z-Math.cos(s.yaw)*r2*2);ctx.stroke()
  if(selected?.road&&map.roads[selected.road]){const [i,j]=selected.road.split(',');ctx.strokeStyle='#83edd0';ctx.lineWidth=3;ctx.strokeRect(sx(i*tile-half),sz(j*tile-half),tile*zoom,tile*zoom)}
  if(ghost){if(ghost.path){ctx.fillStyle='#83edd055';for(const [i,j] of ghost.path)ctx.fillRect(sx(i*tile-half),sz(j*tile-half),tile*zoom,tile*zoom)}else if(ghost.design!==undefined)vehicle(ghost,true);else if(ghost.object)thing(ghost,true);else house(ghost,undefined,'#83edd088')}
  $('scale').textContent='1 square = 17 m';$('coords').textContent=hover?`x ${hover[0].toFixed(1)}   z ${hover[1].toFixed(1)}`:''
 }
 function fit(){const b=M.bounds(map);centre=[(b.x0+b.x1)/2,(b.z0+b.z1)/2];const r=canvas.getBoundingClientRect();W=r.width;H=r.height;zoom=Math.min(12,Math.max(.4,Math.min(W/(b.x1-b.x0+20),H/(b.z1-b.z0+20))));draw()}

 // ---- The panels
 const field=(label,node)=>{const l=el('label',label);l.append(node);$('mapFields').append(l);return node}
 const chooser=(items,value,fn)=>{const s=el('select');s.className='wide';for(const v of items){const [k,t]=Array.isArray(v)?v:[v,v],o=el('option',t);o.value=k;s.append(o)}s.value=String(value);s.onchange=()=>fn(s.value);return s}
 function fields(){
  const box=$('mapFields');box.replaceChildren()
  const road=selected?.road&&map.roads[selected.road]
  if(road){
   const p=M.pieceAt(road);box.append(el('h3',p.piece==='Straight'?'Straight road':p.piece))
   field('Master',chooser(masters().filter(m=>m.spec.kind==='Road'&&m.spec.piece===p.piece).map(m=>m.name),p.master,v=>attempt(()=>{const r=map.roads[selected.road];if(v===M.pieceMasters[p.piece])delete r.master;else r.master=v})))
   box.append(el('p','Every square like this one uses the same master.'));const e=el('button','Edit the master');e.className='wide';e.onclick=()=>openMaster(p.master);box.append(e);return
  }
  const it=selected&&everything().find(v=>v.id===selected.id);selected=it;if(!it){box.append(el('p','Select something on the map to change it.'));return}
  const change=fn=>attempt(()=>fn(everything().find(v=>v.id===it.id)))
  if(it.design!==undefined){box.append(el('h3','Parked vehicle'));field('Design',chooser([...M.vehicles.map((v,i)=>[i,v]),...M.madeVehicles().map(v=>[v.name,v.name])],it.design,v=>change(c=>{c.design=asDesign(v)})))
   box.append(el('p',M.modelOf(it.design)===undefined?it.design+' was removed from Studio. Its space stays empty. Choose another.':'There is one '+M.vehicleName(it.design)+'. Change it and every copy on every map changes.'));const e=el('button','Edit this vehicle');e.className='wide';e.id='mapEditVehicle';e.disabled=M.modelOf(it.design)===undefined;e.onclick=()=>openVehicle(typeof it.design==='string'?it.design:M.mapVehicle+it.design);box.append(e)}
  else{
   const m=masterOf(it.master),building=map.buildings.includes(it);box.append(el('h3',it.master))
   field('Master',chooser(masters().filter(v=>building?isBuilding(v):v.spec.kind==='Object'||v.spec.kind==='Handmade').map(v=>v.name),it.master,v=>change(b=>{const old={...b};b.master=v;delete b.own;if(building){const p=M.plotNear(map,b,old.x,old.z,12);if(!p)throw Error('There is no room for that here');Object.assign(b,p)}})))
   if(m){
    const own=ownKeys(m.spec),spec=specOf({master:it.master,own:it.own,spec:m.spec}),set=(k,v)=>change(b=>{b.own={...b.own,[k]:v};specOf({master:b.master,own:b.own,spec:m.spec})})
    if(own.includes('look'))field('Front',chooser(Object.keys(looks),spec.look,v=>set('look',v)))
    if(own.includes('scheme'))field('Colours',chooser(schemeNames.map((v,i)=>[i,v]),spec.scheme,v=>set('scheme',+v)))
    if(own.includes('floors')){const i=el('input');Object.assign(i,{type:'number',min:1,max:40,value:spec.floors});i.onchange=()=>set('floors',i.valueAsNumber);field('Floors',i)}
    if(own.includes('title')){const i=el('input');i.maxLength=18;i.value=spec.title??'';i.onchange=()=>set('title',i.value.toUpperCase());field('Name over the door',i)}
    if(building){const i=el('input');Object.assign(i,{type:'number',min:0,max:12,step:.2,value:it.setback??0});i.onchange=()=>change(b=>{const v=i.valueAsNumber;if(!(v>=0&&v<=12))throw Error('Set it back between 0 and 12 metres');if(v)b.setback=v;else delete b.setback});field('Front garden / m',i)}
    else{const b=el('button','Turn it');b.className='wide';b.onclick=()=>change(o=>{o.turn=(o.turn+1)&3});box.append(b)}
    const e=el('button','Edit the master');e.className='wide';e.id='mapEditMaster';e.onclick=()=>openMaster(it.master);box.append(e)
   }else box.append(el('p','This master is missing from the library. Choose another.'))
  }
  const d=el('button','Remove');d.className='wide';d.onclick=remove;box.append(d)
 }
 const remove=()=>{const id=selected?.id;if(!id)return;attempt(()=>{for(const k of ['buildings','objects','cars'])map[k]=map[k].filter(v=>v.id!==id)});selected=undefined;refresh()}
 function stock(){
  const list=$('stock');list.replaceChildren();$('filling').hidden=tool!=='Building'
  const show=tool==='Vehicle'?[...M.madeVehicles().map(v=>[v.name,v.name]),...M.vehicles.map((t,i)=>[i,t])]:masters().filter(m=>tool==='Building'?isBuilding(m):tool==='Object'&&(m.spec.kind==='Object'||m.spec.kind==='Handmade')).map(m=>[m.name,m.name])
  $('stockTitle').textContent=['Building','Object','Vehicle'].includes(tool)?(tool==='Vehicle'?'Vehicles':'Masters'):''
  if(['Building','Object','Vehicle'].includes(tool))for(const [k,t] of show){
   const b=el('button'),dot=el('span');b.append(dot);dot.className='dot';dot.style.background=tool==='Vehicle'?'#d9a441':`hsl(${tint(t)} 34% 52%)`;b.append(el('span',t));b.classList.toggle('on',pick[tool]===k);b.onclick=()=>{pick[tool]=k;stock()}
   if(tool==='Building'){const c=el('input');c.type='checkbox';c.checked=ticked.has(k);c.title='Use when filling';c.onclick=e=>{e.stopPropagation();c.checked?ticked.add(k):ticked.delete(k)};b.append(c)}
   list.append(b)
  }
 }
 function choose(name){
  tool=name;ghost=drag=undefined;for(const b of $('pens').children)b.classList.toggle('on',b.textContent===name)
  $('hint').textContent=tools.find(t=>t[0]===name)[1];canvas.style.cursor=name==='Select'?'default':'crosshair';stock();draw()
 }
 function refresh(){
  const n=Object.keys(map.roads).length;$('measure').textContent=`${n*tile} m of road · ${map.buildings.length} buildings`
  $('mapGround').value=map.ground;$('mapTraffic').value=map.traffic;$('mapName').value=map.name;$('mapUndo').disabled=!undo.length;$('mapRedo').disabled=!redo.length
  $('mapPlay').disabled=$('mapLook').disabled=busy||!n;fields();draw()
 }
 async function maps(){const names=await api('maps'),s=$('mapList');s.replaceChildren(el('option','Open a map…'),...names.map(n=>el('option',n)));s.value=names.includes(map.name)?map.name:'Open a map…'}
 const leave=()=>JSON.stringify(map)===saved||confirm('Leave this map without saving it?')
 const use=m=>{map=m;saved=JSON.stringify(m);undo=[];redo=[];selected=undefined;$('mapPicture').hidden=true;refresh();fit()}
 async function working(text,fn){if(busy)return;busy=true;refresh();say(text);try{say(await fn())}catch(e){say(e.message)}finally{busy=false;refresh()}}

 // ---- The mouse
 const reach=(x,z)=>{
  ghost=undefined
  if(tool==='Building'&&pick.Building){const p=M.plotNear(map,{master:pick.Building},x,z);if(p)ghost={master:pick.Building,...p}}
  if(tool==='Vehicle'){const p=M.kerbNear(map,x,z);if(p)ghost={design:pick.Vehicle,...p}}
  if(tool==='Object')ghost={object:true,master:pick.Object,x,z,turn}
 }
 const wipe=(x,z)=>{const v=under(x,z);attempt(()=>{if(v)for(const k of ['buildings','objects','cars'])map[k]=map[k].filter(o=>o.id!==v.id);else M.eraseRoad(map,...M.cellAt(x,z))},true)}
 canvas.oncontextmenu=e=>e.preventDefault()
 canvas.onpointerdown=e=>{
  const [x,z]=at(e);canvas.setPointerCapture?.(e.pointerId)
  if(e.button){pan=[e.clientX,e.clientY,...centre];return}
  const cell=M.cellAt(x,z)
  if(tool==='Road')drag={path:[cell]},ghost=drag
  else if(tool==='Erase')drag={wipe:true},wipe(x,z)
  else if(tool==='Select'){selected=under(x,z)??(map.roads[cell.join()]?{road:cell.join()}:undefined);if(selected?.id)drag={move:selected.id,from:[x,z]};refresh()}
  else if(tool==='Building')attempt(()=>{selected=M.addBuilding(map,{master:pick.Building},x,z)})
  else if(tool==='Object')attempt(()=>{selected=M.addObject(map,pick.Object,x,z,turn)})
  else if(tool==='Vehicle')attempt(()=>{selected=M.addCar(map,pick.Vehicle,x,z)})
  else if(tool==='Crossing')attempt(()=>{M.setPiece(map,...cell,map.roads[cell.join()]?.piece==='Zebra crossing'?'Straight':'Zebra crossing')})
  else if(tool==='Bus stop')attempt(()=>{const r=map.roads[cell.join()];if(r?.piece!=='Bus stop'){M.setPiece(map,...cell,'Bus stop');delete r.flip}else if(!r.flip)r.flip=true;else{delete r.flip;M.setPiece(map,...cell,'Straight')}})
  else if(tool==='Start')attempt(()=>{const old=M.starting(map),yaw=Math.hypot(old.x-x,old.z-z)<4?old.yaw+Math.PI/4:old.yaw;map.start={x:+x.toFixed(1),z:+z.toFixed(1),yaw:+(yaw%(2*Math.PI)).toFixed(3)}})
  draw()
 }
 canvas.onpointermove=e=>{
  if(pan){centre=[pan[2]-(e.clientX-pan[0])/zoom,pan[3]-(e.clientY-pan[1])/zoom];draw();return}
  const [x,z]=hover=at(e)
  if(drag?.path){const c=M.cellAt(x,z),p=drag.path;if(p.length>1&&p.at(-2)[0]===c[0]&&p.at(-2)[1]===c[1])p.pop();else if(p.at(-1)[0]!==c[0]||p.at(-1)[1]!==c[1])p.push(...lineTo(p.at(-1),c).slice(1))}
  else if(drag?.wipe)wipe(x,z)
  else if(drag?.move&&Math.hypot(x-drag.from[0],z-drag.from[1])*zoom>5){
   const v=everything().find(v=>v.id===drag.move)
   if(v&&!drag.before)drag.before=JSON.stringify(map)
   if(v)try{if(map.buildings.includes(v))M.moveBuilding(map,v.id,x,z);else if(v.design!==undefined){const p=M.kerbNear(map,x,z);if(p)Object.assign(v,p)}else{v.x=+x.toFixed(2);v.z=+z.toFixed(2)}}catch{}
  }else if(!drag)reach(x,z)
  draw()
 }
 canvas.onpointerup=()=>{
  if(drag?.path){const p=drag.path;ghost=undefined;if(p.length>1)attempt(()=>M.drawRoad(map,p));else say('Drag to draw a road')}
  if(drag?.before){undo.push(drag.before);redo=[]}
  pan=drag=undefined;refresh()
 }
 canvas.onpointerleave=()=>{if(!drag){hover=ghost=undefined;draw()}}
 canvas.onwheel=e=>{e.preventDefault();const [x,z]=at(e),old=zoom;zoom=Math.min(24,Math.max(.35,zoom*Math.exp(-e.deltaY*.0012)));centre=[x-(x-centre[0])*old/zoom,z-(z-centre[1])*old/zoom];draw()}
 const keys=e=>{
  if(!modal.open||!root.contains(canvas)||e.target.matches?.('input,select'))return
  if(e.key==='Delete'||e.key==='Backspace')remove();else if(e.key==='r'||e.key==='R'){turn=(turn+1)&3;if(hover)reach(...hover);draw()}
  else if(e.ctrlKey&&e.key==='z')travel(undo,redo);else if(e.ctrlKey&&e.key==='y')travel(redo,undo);else return
  e.preventDefault()
 }
 window.addEventListener('keydown',keys);const size=new ResizeObserver(draw);size.observe(canvas)
 modal.addEventListener('close',()=>{window.removeEventListener('keydown',keys);size.disconnect();modal.classList.remove('architect','mapping')},{once:true})
 for(const [name] of tools){const b=el('button',name);b.onclick=()=>choose(name);$('pens').append(b)}
 $('mapUndo').onclick=()=>travel(undo,redo);$('mapRedo').onclick=()=>travel(redo,undo);$('mapFit').onclick=fit
 $('mapNew').onclick=()=>{if(leave()){use(M.newMap('New map'));choose('Road')}}
 $('mapList').onchange=async e=>{const name=e.target.value;if(name!=='Open a map…'&&leave())try{use(await api('load-map',name))}catch(x){say(x.message)}maps()}
 $('mapName').onchange=e=>{map.name=e.target.value.trim()||map.name;refresh()}
 $('mapGround').onchange=e=>attempt(()=>{map.ground=e.target.value})
 $('mapTraffic').onchange=e=>attempt(()=>{map.traffic=e.target.valueAsNumber;M.checkMap(map)})
 $('mapSave').onclick=async()=>{try{await api('save-map',map);saved=JSON.stringify(map);say('Saved '+map.name);maps()}catch(e){say(e.message)}}
 $('fill').onclick=()=>attempt(()=>{const n=M.fillPlots(map,[...ticked].map(k=>M.varied(k)),{seed:map.next});say(n?n+' buildings added':'There is no free plot wide enough')})
 $('mapPlay').onclick=()=>working('The map is open in its own window. Close it to come back.',async()=>{const r=await api('play-map',map);return `Played ${r.buildings} buildings, ${r.rows.toLocaleString('en-GB')} blocks`})
 $('mapLook').onclick=()=>working('Taking a picture…',async()=>{const r=await api('look-map',{map,at:hover??centre});$('mapPicture').src=r.pic;$('mapPicture').hidden=false;return `${r.buildings} buildings from ${r.different} different pieces, ${r.rows.toLocaleString('en-GB')} blocks`})
 maps();choose(Object.keys(map.roads).length?'Select':'Road');refresh();requestAnimationFrame(fit)
 return {get map(){return map},use,choose,at:(x,z)=>{const r=canvas.getBoundingClientRect();return [r.left+sx(x),r.top+sz(z)]},busy:()=>busy,fit}
}
