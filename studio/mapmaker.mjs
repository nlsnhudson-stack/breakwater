// The map maker: a plan seen from above. Roads are drawn on squares, plots
// appear along them, and masters are dropped on the plots. Everything on the
// map is a name and a place, so changing a master changes every copy.
import * as M from './maps.mjs'
import {masters,masterOf,ownKeys,specOf} from './masters.mjs'
import {tile,half,kerbAt} from './roads.mjs'
import {schemeNames,looks,objects} from './construct.mjs'
import * as Free from './wayedit.mjs'
import {uses,useNames,edgeNames} from './areas.mjs'
import {mapHistory} from './maphistory.mjs'
import * as Work from './maptools.mjs'
import {waterKinds,waterEdges} from './water.mjs'
import {bridgeStyles} from './bridges.mjs'
import {walls,paints,roofs,coat} from './coats.mjs'
import {seated} from './people/looks.mjs'
const areaTool=['Area','Choose what the land is for, then click its corners. Click the first corner again, double click or press Enter to finish. Later areas lie on top of earlier ones.']
const freeTools=[areaTool,['Road','Choose a type, then click along the way it goes. It joins any road it touches. Double click or Enter finishes it, Escape gives up.'],['Roundabout','Click where it goes. Roads running through that place join the ring by themselves.'],['Hill','Press where the top is and drag outwards. Roads and buildings follow the slope.'],
 ['Water','Choose a kind. A river: click along its middle. The rest: click round the edge. Double click or Enter finishes.'],['Station','Click a straight piece of railway. Two stations on a line set the trains running.'],['Crossing','Click a street to add or remove a zebra crossing.'],['Bus stop','Click the side of the street it stands on.'],['Traffic lights','Click a junction to add or remove its lights.'],
 ['Homes','Choose a kind of street, then click a road. Homes with gardens and drives go down both sides, wherever there is room.'],['Ship','Choose a ship. Click once and press Enter to moor it, or click along the way it sails and double click.']]
const tools=[['Select','Click anything to change it. Drag a building along the street. Delete removes it.'],['Road','Drag from square to square. Corners and junctions make themselves.'],['Erase','Click or drag over roads, buildings, objects or vehicles.'],['Building','Choose a master, then click beside a road. It snaps to the nearest free plot.'],['Object','Choose a master, then click where it stands. R turns it.'],['Person','Choose somebody, then click where they are to be. R turns them. Change who they are and what they are doing on the right.'],['Vehicle','Choose a vehicle, then click the side of a straight road.'],['Crossing','Click a straight piece of road to add or remove a zebra crossing.'],['Bus stop','Click a straight piece of road. Click again to move the shelter across, then to remove it.'],['Start','Click where the player begins.']]
const grounds={Grass:'#3d4f35',Paving:'#5a5852',Earth:'#54483a'}
const tint=name=>{let h=7;for(const c of name)h=(h*31+c.charCodeAt(0))>>>0;return h%360}
export const isBuilding=m=>m.spec.kind==='Building'
export const isPerson=m=>m.spec.object==='person'
const isThing=m=>(m.spec.kind==='Object'||m.spec.kind==='Handmade')&&!isPerson(m)
export function mapMaker(root,{api,status,openMaster,openVehicle,first}){
 const modal=root.closest('dialog');modal.classList.add('architect','mapping')
 root.innerHTML=`<div class="draught">
 <div class="planbar"><b>Map</b><select id="mapList" aria-label="Open a map"></select><input id="mapName" maxlength="60" aria-label="Map name">
 <button id="mapNew">New</button><button id="mapSave">Save</button>
 <label>Ground <select id="mapGround">${Object.keys(grounds).map(g=>`<option>${g}`).join('')}</select></label>
 <label>Moving vehicles <input type="number" id="mapTraffic" min="0" max="${M.mapLimits.traffic}"></label><div class="grow"></div>
 <button id="mapSpare" title="Colours any ground in view that has no use yet">Unused land</button><button id="mapFit">Fit</button><button id="mapUndo">Undo</button><button id="mapRedo">Redo</button></div>
 <div class="planrail"><h3>Tools</h3><div id="pens"></div><p id="hint"></p><h3 id="stockTitle"></h3><div id="stock" class="list"></div>
 <div id="filling"><button class="wide accent" id="fill">Fill every free plot</button><p>Uses the ticked masters, each with its own colours and name.</p></div>
 <div id="dressing"><h3>Streets in view</h3><button class="wide" id="dress">Put out street furniture</button><button class="wide" id="undress">Clear it again</button></div></div>
 <div class="planpad"><canvas id="drawing"></canvas></div>
 <div class="proof mapside"><div class="planread"><b id="measure"></b><p id="planmsg"></p></div><div class="mapfields" id="mapFields"></div>
 <div class="mapviews"><button class="accent wide" id="mapPlay">▷　Play this map</button><button class="wide" id="mapHere">Play what is in view</button><button class="wide" id="mapLook">Show it in 3D</button><img id="mapPicture" alt="" hidden></div></div>
 <div class="planfoot"><span id="coords"></span><span id="scale"></span><span>Wheel to zoom　·　Right drag to pan</span></div></div>`
 const $=id=>root.querySelector('#'+id),canvas=$('drawing'),ctx=canvas.getContext('2d'),el=(t,x)=>{const e=document.createElement(t);if(x!==undefined)e.textContent=x;return e}
 let spare,map=first??M.newMap('New map'),tool='Road',centre=[0,0],zoom=5,W=1,H=1,pan,drag,hover,ghost,selected,turn=0,saved=JSON.stringify(map),past=mapHistory(map),busy=false
 const pick={Road:'Street',Area:'Wheat',Water:'River',Homes:'Thirties suburb',Ship:'River ferry',Building:(masterOf('Victorian terrace')??masters().find(isBuilding))?.name,Object:'Telephone box',Person:masters().find(isPerson)?.name,Vehicle:0},ticked=new Set(['Victorian terrace','Georgian townhouse','Shop parade'].filter(masterOf))
 if(M.modelOf(pick.Vehicle)===undefined)pick.Vehicle=0
 const asDesign=v=>/^\d+$/.test(v)?+v:v
 const say=t=>{$('planmsg').textContent=t;status(t)}
 const attempt=(fn,quiet)=>{spare=undefined;try{const r=fn();past.note();refresh();return r}catch(e){past.revert();if(!quiet)say(e.message);refresh()}}
 const travel=back=>{if(back?past.undo():past.redo()){selected=undefined;refresh()}}
 const sx=x=>W/2+zoom*(x-centre[0]),sz=z=>H/2+zoom*(z-centre[1]),at=e=>{const r=canvas.getBoundingClientRect();return [centre[0]+(e.clientX-r.left-W/2)/zoom,centre[1]+(e.clientY-r.top-H/2)/zoom]}
 const everything=()=>[...map.cars,...map.objects,...map.buildings]
 const rect=(b,w)=>{const f=M.footprint(b,w);return [sx(f.x0),sz(f.z0),zoom*(f.x1-f.x0),zoom*(f.z1-f.z0)]}
 function under(x,z){
  for(const c of map.cars)if(Math.hypot(c.x-x,c.z-z)<2.6)return c
  for(const o of map.objects)if(Math.hypot(o.x-x,o.z-z)<Math.max(1.2,6/zoom))return o
  return map.buildings.find(b=>{const f=M.footprint(b);return x>f.x0&&x<f.x1&&z>f.z0&&z<f.z1})
 }
 // Free roads are used on every new map. Maps drawn on squares keep their own tools.
 const free=()=>!Object.keys(map.roads).length,toolsNow=()=>free()?[tools[0],...freeTools,...tools.filter(t=>!['Select','Road','Crossing','Bus stop'].includes(t[0]))]:tools,shades=new Map(),shade=n=>{let v=shades.get(n);if(v===undefined)shades.set(n,v=tint(n));return v}
 const isCarriage=name=>masterOf(name)?.spec.object==='carriage'
 const onTrack=(name,x,z,back)=>free()&&isCarriage(name)?Free.trackBeside(map,x,z,back):undefined
 const plot=(b,x,z)=>free()?Free.plotBeside(map,b,x,z):M.plotNear(map,b,x,z),kerb=(x,z)=>free()?Free.kerbBeside(map,x,z):M.kerbNear(map,x,z)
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
 const shape=(pts,open)=>{ctx.beginPath();pts.forEach((p,i)=>i?ctx.lineTo(sx(p.x),sz(p.z)):ctx.moveTo(sx(p.x),sz(p.z)));if(!open)ctx.closePath()}
 function areas(){
  const x0=centre[0]-W/2/zoom,x1=centre[0]+W/2/zoom,z0=centre[1]-H/2/zoom,z1=centre[1]+H/2/zoom
  for(const a of map.areas??[]){let l=1e9,t=1e9,r=-1e9,b=-1e9;for(const p of a.pts){if(p.x<l)l=p.x;if(p.x>r)r=p.x;if(p.z<t)t=p.z;if(p.z>b)b=p.z}if(r<x0||l>x1||b<z0||t>z1||(r-l)*zoom<1.6&&(b-t)*zoom<1.6)continue;const on=a.id===selected?.area;shape(a.pts);ctx.fillStyle=uses[a.use].plan+'c8';ctx.fill();ctx.strokeStyle=on?'#83edd0':(a.edge??uses[a.use].edge)==='None'?'#0003':'#2b4526';ctx.lineWidth=on?3:Math.max(1,zoom);ctx.stroke()
   if(on)a.pts.forEach((p,i)=>{ctx.fillStyle=i===selected.corner?'#fff':'#83edd0';ctx.beginPath();ctx.arc(sx(p.x),sz(p.z),6,0,7);ctx.fill()})}
 }
 const wet={River:'#33627a',Sea:'#2b5470',Dock:'#365f70',Lake:'#3a6f82',Deep:'#1f3f5a66'},edgePaint={Bank:'#5f8a4c',Beach:'#e2cf9a',Wall:'#b9b4a6'}
 const dots=(pts,at)=>pts.forEach((p,i)=>{ctx.fillStyle=i===at?'#fff':'#83edd0';ctx.beginPath();ctx.arc(sx(p.x),sz(p.z),6,0,7);ctx.fill()})
 // A river is a band as wide as each of its points says.
 const river=(w,c,more=0)=>{ctx.strokeStyle=c;ctx.lineCap=ctx.lineJoin='round';for(let i=1;i<w.pts.length;i++){const l=Free.outline([w.pts[i-2]??w.pts[i-1],w.pts[i-1],w.pts[i],w.pts[i+1]??w.pts[i]].map(p=>({x:p.x,z:p.z})).filter((p,k,a)=>!k||Math.hypot(p.x-a[k-1].x,p.z-a[k-1].z)>.01)),near=q=>l.reduce((b,p,k)=>Math.hypot(p.x-q.x,p.z-q.z)<Math.hypot(l[b].x-q.x,l[b].z-q.z)?k:b,0),a=near(w.pts[i-1]),b=near(w.pts[i]);for(let k=a;k<b;k++){ctx.lineWidth=((w.pts[i-1].w??60)+((w.pts[i].w??60)-(w.pts[i-1].w??60))*(k-a)/(b-a))*zoom+more;ctx.beginPath();ctx.moveTo(sx(l[k].x),sz(l[k].z));ctx.lineTo(sx(l[k+1].x),sz(l[k+1].z));ctx.stroke()}}ctx.lineCap='butt'}
 function waters(){
  for(const w of [...map.waters??[]].sort((a,b)=>(b.kind==='Sea')-(a.kind==='Sea'))){const on=w.id===selected?.water
   if(w.kind==='River'){river(w,on?'#83edd0':edgePaint[w.pts[0].edge??'Bank'],3);river(w,wet.River)}
   else{shape(w.pts);ctx.fillStyle=wet[w.kind];ctx.fill();if(w.kind!=='Deep'||on)w.pts.forEach((p,i)=>{const q=w.pts[(i+1)%w.pts.length];ctx.strokeStyle=on?'#83edd0':edgePaint[p.edge??(w.kind==='Dock'?'Wall':w.kind==='Sea'?'Beach':'Bank')];ctx.lineWidth=Math.max(2,2*zoom);ctx.beginPath();ctx.moveTo(sx(p.x),sz(p.z));ctx.lineTo(sx(q.x),sz(q.z));ctx.stroke()})}
   if(on)dots(w.pts,selected.corner)}
 }
 const moored=(s,x,z,a)=>{const k=Work.ships[s.kind];ctx.save();ctx.translate(sx(x),sz(z));ctx.rotate(a);const l=Math.max(8,k.long*zoom),w=Math.max(3,k.wide*zoom);ctx.fillStyle='#ece6d8';ctx.strokeStyle='#17191e';ctx.lineWidth=1;ctx.beginPath();ctx.moveTo(l/2,0);ctx.quadraticCurveTo(l*.35,-w/2,l*.2,-w/2);ctx.lineTo(-l/2,-w/2);ctx.lineTo(-l/2,w/2);ctx.lineTo(l*.2,w/2);ctx.quadraticCurveTo(l*.35,w/2,l/2,0);ctx.fill();ctx.stroke();ctx.restore()}
 function fleet(){
  for(const s of map.ships??[]){const on=s.id===selected?.ship;if(s.pts.length>1){const l=Free.outline(s.pts.map(p=>({x:p.x,z:p.z})));shape(l,true);ctx.setLineDash([8,6]);ctx.strokeStyle=on?'#83edd0':'#ffffff80';ctx.lineWidth=on?3:1.3;ctx.stroke();ctx.setLineDash([]);const i=Math.floor(l.length*(((s.start??0)*2)%1))%(l.length-1);moored(s,l[i].x,l[i].z,Math.atan2(l[i+1].z-l[i].z,l[i+1].x-l[i].x))}else moored(s,s.pts[0].x,s.pts[0].z,(s.turn??0)*Math.PI/180)
   if(on)dots(s.pts,selected.corner)}
 }
 const shipAt=(x,z)=>(map.ships??[]).find(s=>{const k=Work.ships[s.kind],near=Math.max(k.wide*.6,8/zoom);if(s.pts.length<2){const a=(s.turn??0)*Math.PI/180,u=(x-s.pts[0].x)*Math.cos(a)+(z-s.pts[0].z)*Math.sin(a),v=(z-s.pts[0].z)*Math.cos(a)-(x-s.pts[0].x)*Math.sin(a);return Math.abs(u)<Math.max(k.long/2,8/zoom)&&Math.abs(v)<near}return Free.outline(s.pts.map(p=>({x:p.x,z:p.z}))).some((p,i,l)=>i&&(q=>{const dx=p.x-q.x,dz=p.z-q.z,t=Math.max(0,Math.min(1,((x-q.x)*dx+(z-q.z)*dz)/(dx*dx+dz*dz||1)));return Math.hypot(x-q.x-dx*t,z-q.z-dz*t)<8/zoom})(l[i-1]))})
 const waterAt=(x,z)=>(map.waters??[]).findLast(w=>{if(w.kind!=='River')return Free.inArea(w,x,z);return w.pts.some((p,i)=>i&&(q=>{const dx=p.x-q.x,dz=p.z-q.z,t=Math.max(0,Math.min(1,((x-q.x)*dx+(z-q.z)*dz)/(dx*dx+dz*dz||1)));return Math.hypot(x-q.x-dx*t,z-q.z-dz*t)<((q.w??60)+(p.w-q.w||0)*t)/2})(w.pts[i-1]))})
 const loose=(x,z)=>({x:+x.toFixed(1),z:+z.toFixed(1)}),chain=()=>tool==='Road'||tool==='Ship'||tool==='Water'&&pick.Water==='River'
 const corner=(x,z)=>tool==='Water'?loose(x,z):Free.cornerNear(map,x,z,Math.max(1.5,8/zoom))??{x:+x.toFixed(1),z:+z.toFixed(1)}
 const wayPaint={verge:'#6b7f55',pavement:'#9a978d'}
 function roads(){
  const net=Free.netOf(map),seen=r=>r.line.some(p=>{const x=sx(p.x),z=sz(p.z);return x>-900&&x<W+900&&z>-900&&z<H+900}),list=net.roads.filter(seen).sort((a,b)=>a.t.rank-b.t.rank)
  const path=(r,w,c)=>{ctx.strokeStyle=c;ctx.lineWidth=Math.max(1,w*zoom);ctx.beginPath();r.line.forEach((p,i)=>i?ctx.lineTo(sx(p.x),sz(p.z)):ctx.moveTo(sx(p.x),sz(p.z)));ctx.stroke()}
  ctx.lineJoin=ctx.lineCap='round'
  for(const h of map.hills??[]){ctx.save();ctx.translate(sx(h.x),sz(h.z));ctx.rotate(h.turn??0);for(const k of [1,.75,.5,.25]){ctx.fillStyle='#ffffff09';ctx.strokeStyle=h.id===selected?.id?'#83edd0':'#ffffff30';ctx.lineWidth=1;ctx.beginPath();ctx.ellipse(0,0,h.rx*k*zoom,h.rz*k*zoom,0,0,7);ctx.fill();ctx.stroke()}ctx.restore()}
  for(const r of list)path(r,2*(r.t.half+r.t.band),wayPaint[r.t.side])
  for(const r of list)path(r,2*r.t.half,r.w.id===selected?.way?'#2f6f62':r.t.marks==='rail'?'#857f76':r.t.surface==='gravel'?'#8f8269':r.t.rank>=5?'#33383f':'#3a3e43')
  if(zoom>1.2)for(const r of list){if(r.t.median)path(r,2*r.t.median,'#8c8b84');else if(['street','main','quiet','avenue'].includes(r.t.marks)){ctx.setLineDash([2.2*zoom,3.4*zoom]);path(r,.13,'#d8d6ca');ctx.setLineDash([])}}
  // Two tracks with sleepers, and the stations beside them.
  for(const r of list)if(r.t.marks==='rail'){for(const o of [-2.1,2.1]){const p=[];for(let s=0;s<=r.length;s+=4){const q=Free.along(r,s,o);p.push(q)}ctx.strokeStyle='#4e463d';ctx.lineWidth=Math.max(1,2.6*zoom);ctx.setLineDash([Math.max(1,.3*zoom),Math.max(2,.5*zoom)]);shape(p,true);ctx.stroke();ctx.setLineDash([]);if(zoom>1){ctx.strokeStyle='#c4c9cc';ctx.lineWidth=Math.max(1,1.5*zoom);ctx.globalAlpha=.35;shape(p,true);ctx.stroke();ctx.globalAlpha=1}}
   for(const k of r.w.stations??[]){const o=Free.netOf(map).near(k.x,k.z,30).find(o=>o.r===r);if(!o)continue;for(const e of [-1,1]){const a=Free.along(r,Math.max(0,o.s-(k.len??88)/2),e*6.5),b=Free.along(r,Math.min(r.length,o.s+(k.len??88)/2),e*6.5);ctx.strokeStyle='#d8d2c2';ctx.lineWidth=Math.max(2,5.5*zoom);ctx.beginPath();ctx.moveTo(sx(a.x),sz(a.z));ctx.lineTo(sx(b.x),sz(b.z));ctx.stroke()}ctx.fillStyle='#fff';ctx.font='bold 12px Segoe UI';ctx.fillText(k.name,sx(k.x)+10,sz(k.z)-10)}}
  for(const r of list)for(const [a,b] of r.decks){ctx.strokeStyle='#e6e2d6';ctx.lineWidth=1.5;for(const s of [-1,1]){ctx.beginPath();for(let k=0;k<=8;k++){const p=Free.along(r,a+(b-a)*k/8,s*(r.t.half+.5));k?ctx.lineTo(sx(p.x),sz(p.z)):ctx.moveTo(sx(p.x),sz(p.z))}ctx.stroke()}}
  ctx.lineCap='butt'
  const w=map.ways?.find(w=>w.id===selected?.way);if(w)w.pts.forEach((p,i)=>{ctx.fillStyle=i===selected.point?'#fff':'#83edd0';ctx.beginPath();ctx.arc(sx(p.x),sz(p.z),6,0,7);ctx.fill()})
 }
 function sketch(){
  const t=tool==='Ship'?{half:Work.ships[pick.Ship].wide/2,band:3}:tool==='Water'?{half:30,band:6}:Free.wayTypes[pick.Road],p=[...drag.pts,...(hover?[joined(...hover)]:[])];if(p.length<2)p.push({...p[0],x:p[0].x+.01});ctx.lineJoin=ctx.lineCap='round';for(const [w,c] of [[2*(t.half+t.band),'#83edd033'],[2*t.half,'#83edd066']]){ctx.strokeStyle=c;ctx.lineWidth=Math.max(2,w*zoom);ctx.beginPath();Free.outline(p).forEach((q,i)=>i?ctx.lineTo(sx(q.x),sz(q.z)):ctx.moveTo(sx(q.x),sz(q.z)));ctx.stroke()}ctx.lineCap='butt'
  for(const q of p){ctx.fillStyle=q.way?'#fff':'#83edd0';ctx.beginPath();ctx.arc(sx(q.x),sz(q.z),5,0,7);ctx.fill()}
 }
 const joined=(x,z)=>tool==='Ship'||tool==='Water'?loose(x,z):Free.snap(map,x,z,Math.max(4,9/zoom))??{x:+x.toFixed(2),z:+z.toFixed(2)}
 const finish=()=>{if(drag?.corners){const p=drag.corners;drag=undefined;if(p.length>2)attempt(()=>{selected=tool==='Water'?{water:Free.addWater(map,pick.Water,p).id}:{area:Free.addArea(map,pick.Area,p).id}});else draw();return};const pts=drag?.pts;drag=undefined;if(tool==='Ship'&&pts?.length){attempt(()=>{const s=Work.placeShip(map,pick.Ship,pts);selected={ship:s.id};const bad=Work.shipTrouble(map);say(bad.length?'Take care: the '+bad[0].charAt(0).toLowerCase()+bad[0].slice(1):pts.length>1?'It sails out along this line and back':'Moored')});return}if(tool==='Water'){if(pts?.length>1)attempt(()=>{selected={water:Free.addWater(map,'River',pts.map(p=>({...p,w:60}))).id}});else draw();return}if(pts?.length>1)attempt(()=>{const w=Free.addWay(map,pick.Road,pts);selected={way:w.id}});else draw()}
 function house(b,w,style){
  const r=rect(b,w);if(r[0]>W||r[1]>H||r[0]+r[2]<0||r[1]+r[3]<0)return;const m=masterOf(b.master),hue=shade(b.master);ctx.fillStyle=style??(m?`hsl(${hue} 34% 42%)`:'#b3403a');ctx.fillRect(...r);ctx.strokeStyle=b.id&&b.id===selected?.id?'#83edd0':'#12161b';ctx.lineWidth=b.id&&b.id===selected?.id?3:1;ctx.strokeRect(...r)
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
  const x=sx(o.x),z=sz(o.z),r=Math.max(zoom<2.5?1.6:3,.7*zoom);if(x<-9||z<-9||x>W+9||z>H+9)return;ctx.fillStyle=ghostly?'#83edd0aa':`hsl(${shade(o.master)} 55% 60%)`;ctx.beginPath();ctx.arc(x,z,r,0,7);ctx.fill()
  const [fx,fz]=[[0,1],[1,0],[0,-1],[-1,0]][o.turn];ctx.strokeStyle='#fff';ctx.lineWidth=1.5;ctx.beginPath();ctx.moveTo(x,z);ctx.lineTo(x+fx*r*1.5,z+fz*r*1.5);ctx.stroke()
  if(o.id&&o.id===selected?.id){ctx.strokeStyle='#83edd0';ctx.beginPath();ctx.arc(x,z,r+3,0,7);ctx.stroke()}
 }
 // A large map is drawn once a frame at most.
 let due;const draw=()=>{if(map.objects.length<4000||document.hidden)return paint();due??=requestAnimationFrame(()=>{due=undefined;paint()})}
 function paint(){
  const scale=devicePixelRatio||1,r=canvas.getBoundingClientRect();W=r.width;H=r.height;if(!W||!H)return
  if(canvas.width!==Math.round(W*scale)||canvas.height!==Math.round(H*scale)){canvas.width=Math.round(W*scale);canvas.height=Math.round(H*scale)}
  ctx.setTransform(scale,0,0,scale,0,0);ctx.fillStyle=grounds[map.ground]??grounds.Grass;ctx.fillRect(0,0,W,H)
  // The squares that roads are drawn on.
  if(free()){areas();waters();roads();fleet()}
  else if(zoom>1.4){ctx.strokeStyle='#ffffff12';ctx.lineWidth=1;ctx.beginPath();const a=M.cellAt(...[centre[0]-W/2/zoom,centre[1]-H/2/zoom]),b=M.cellAt(...[centre[0]+W/2/zoom,centre[1]+H/2/zoom]);for(let i=a[0];i<=b[0]+1;i++){const x=sx(i*tile-half);ctx.moveTo(x,0);ctx.lineTo(x,H)}for(let j=a[1];j<=b[1]+1;j++){const z=sz(j*tile-half);ctx.moveTo(0,z);ctx.lineTo(W,z)}ctx.stroke()}
  for(const c of M.roadCells(map))piece(c)
  // Free plots, while something is being placed on them.
  if(!free()&&['Building','Road'].includes(tool)){ctx.fillStyle='#83edd018';for(const f of M.frontages(map)){const mid=(f.a+f.b)/2,p={...M.pointOn(f,mid),turn:f.turn};ctx.fillRect(...rect(p,f.b-f.a))}}
  for(const b of map.buildings)house(b)
  if(zoom>.9||map.objects.length<400)for(const o of map.objects)thing(o);for(const c of map.cars)vehicle(c)
  const s=M.starting(map),x=sx(s.x),z=sz(s.z),r2=Math.max(6,zoom);ctx.fillStyle='#fff';ctx.strokeStyle='#17191e';ctx.lineWidth=2;ctx.beginPath();ctx.arc(x,z,r2,0,7);ctx.fill();ctx.stroke();ctx.strokeStyle='#fff';ctx.beginPath();ctx.moveTo(x,z);ctx.lineTo(x+Math.sin(s.yaw)*r2*2,z-Math.cos(s.yaw)*r2*2);ctx.stroke()
  if(selected?.road&&map.roads[selected.road]){const [i,j]=selected.road.split(',');ctx.strokeStyle='#83edd0';ctx.lineWidth=3;ctx.strokeRect(sx(i*tile-half),sz(j*tile-half),tile*zoom,tile*zoom)}
  if(spare){ctx.fillStyle='#ff5a3c88';for(const [x,z] of spare.spare)ctx.fillRect(sx(x-spare.step/2),sz(z-spare.step/2),spare.step*zoom+1,spare.step*zoom+1)}
  if(drag?.corners){const p=[...drag.corners,...(hover?[corner(...hover)]:[])];shape(p,p.length<3);ctx.fillStyle=tool==='Water'?'#3a6f8299':uses[pick.Area].plan+'88';if(p.length>2)ctx.fill();ctx.strokeStyle='#83edd0';ctx.lineWidth=2;ctx.stroke()}
  if(drag?.pts)sketch();if(drag?.hill&&hover){ctx.strokeStyle='#83edd0';ctx.lineWidth=2;ctx.beginPath();ctx.arc(sx(drag.hill[0]),sz(drag.hill[1]),Math.hypot(hover[0]-drag.hill[0],hover[1]-drag.hill[1])*zoom,0,7);ctx.stroke()}
  if(ghost?.ring){ctx.strokeStyle='#83edd0aa';ctx.lineWidth=9.2*zoom;ctx.beginPath();ctx.arc(sx(ghost.x),sz(ghost.z),16*zoom,0,7);ctx.stroke()}else if(ghost){if(ghost.path){ctx.fillStyle='#83edd055';for(const [i,j] of ghost.path)ctx.fillRect(sx(i*tile-half),sz(j*tile-half),tile*zoom,tile*zoom)}else if(ghost.design!==undefined)vehicle(ghost,true);else if(ghost.object)thing(ghost,true);else house(ghost,undefined,'#83edd088')}
  $('scale').textContent=free()?`${Math.round(W/zoom)} m across`:'1 square = 17 m';$('coords').textContent=hover?`x ${hover[0].toFixed(1)}   z ${hover[1].toFixed(1)}`:''
 }
 function fit(){const b=M.bounds(map);centre=[(b.x0+b.x1)/2,(b.z0+b.z1)/2];const r=canvas.getBoundingClientRect();W=r.width;H=r.height;zoom=Math.min(12,Math.max(.05,Math.min(W/(b.x1-b.x0+20),H/(b.z1-b.z0+20))));draw()}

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
  const way=map.ways?.find(w=>w.id===selected?.way)
  if(way){
   const r=Free.netOf(map).roads.find(r=>r.w.id===way.id),again=fn=>attempt(()=>fn(map.ways.find(w=>w.id===way.id)));box.append(el('h3',way.name||way.type))
   if(!way.closed)field('Type',chooser(Free.wayNames.filter(n=>n!=='Roundabout'),way.type,v=>again(w=>{w.type=v})))
   if(!way.closed&&(way.bridge||way.pts.some(p=>p.up>1)||Work.crossesWater(map,way))){
    field('Bridge',chooser(['None',...bridgeStyles],way.bridge?.style??(way.bridge?'Beam':'None'),v=>attempt(()=>{Work.setBridge(map,way.id,v,+($('mapFields').querySelector('#deckUp')?.value??5));say(v==='None'?'The bridge is gone':v+' bridge')})))
    if(!way.bridge){const i=el('input');Object.assign(i,{id:'deckUp',type:'number',min:2,max:30,step:.5,value:5});field('Height of a new bridge / m',i)}
   }
   if(way.type==='Railway'){
    const t=way.trains;field('Trains',chooser([['no','None'],['yes','Running']],t?'yes':'no',v=>again(w=>{if(v==='no')delete w.trains;else if((w.stations?.length??0)<2)throw Error('Trains need two stations. Add them with the Station tool');else w.trains={cars:4,speed:30}})))
    if(t)for(const [k,name,lo,hi,d] of [['cars','Carriages',2,8,4],['speed','Speed / metres a second',5,60,30]]){const i=el('input');Object.assign(i,{type:'number',min:lo,max:hi,value:t[k]??d});i.onchange=()=>again(w=>{const v=i.valueAsNumber;if(!(v>=lo&&v<=hi))throw Error(name.split(' /')[0]+' is from '+lo+' to '+hi);w.trains[k]=k==='cars'?Math.round(v):v});field(name,i)}
    for(const [n,k] of (way.stations??[]).entries()){const i=el('input');i.maxLength=23;i.value=k.name;i.onchange=()=>again(w=>{if(!i.value.trim())throw Error('A station needs a name');w.stations[n].name=i.value.trim()});field('Station '+(n+1),i)
     const b=el('button',(k.shed?'Take off':'Add')+' the train shed roof');b.className='wide';b.onclick=()=>again(w=>{const s=w.stations[n];if(s.shed)delete s.shed;else s.shed=true});const d=el('button','Remove '+k.name);d.className='wide';d.onclick=()=>again(w=>{w.stations.splice(n,1);if(!w.stations.length)delete w.stations;if((w.stations?.length??0)<2)delete w.trains});box.append(b,d)}
   }
   const n=el('input');n.maxLength=40;n.value=way.name??'';n.onchange=()=>again(w=>{if(n.value.trim())w.name=n.value.trim();else delete w.name});field('Name',n)
   box.append(el('p',Math.round(r.length)+' m long. Drag a dot to move it; everything that meets there moves too.'))
   const at=way.pts[selected.point];if(at){const i=el('input');Object.assign(i,{type:'number',min:-10,max:60,step:.5,value:at.up??0});i.onchange=()=>again(w=>{const p=w.pts[selected.point],v=i.valueAsNumber;if(!(v>=-10&&v<=60))throw Error('Raise a road between -10 and 60 metres');for(const o of map.ways)for(const q of o.pts)if(q!==p&&(q.up??0)===(p.up??0)&&Math.hypot(q.x-p.x,q.z-p.z)<.8){if(v)q.up=v;else delete q.up}if(v)p.up=v;else delete p.up});field('Raised here / m',i)
    const d=el('button','Remove this point');d.className='wide';d.onclick=()=>{const k=selected.point;selected={way:way.id};attempt(()=>Free.removePoint(map,way.id,k))};box.append(d)}
   const d=el('button','Remove the road');d.className='wide';d.onclick=()=>{selected=undefined;attempt(()=>Free.removeWay(map,way.id))};box.append(d);return
  }
  const body=map.waters?.find(w=>w.id===selected?.water)
  if(body){
   const again=fn=>attempt(()=>fn(map.waters.find(w=>w.id===body.id))),i=selected.corner,p=body.pts[i];box.append(el('h3',body.kind))
   const d=el('input');Object.assign(d,{type:'number',min:1,max:60,step:.5,value:body.deep??({River:5.5,Sea:9,Dock:8.5,Lake:4,Deep:45})[body.kind]});d.onchange=()=>again(w=>{const v=d.valueAsNumber;if(!(v>=1&&v<=60))throw Error('Water is from 1 to 60 metres deep');w.deep=v});field('Depth / m',d)
   if(body.kind!=='Deep')field(p?'Edge from this point on':'Edge all round',chooser([['','Usual'],...waterEdges],(p??body.pts.find(q=>q.edge))?.edge??'',v=>again(w=>{for(const q of p?[w.pts[i]]:w.pts)if(v)q.edge=v;else delete q.edge})))
   if(body.kind==='River'){const n=el('input');Object.assign(n,{type:'number',min:4,max:600,value:p?.w??Math.round(body.pts.reduce((a,q)=>a+q.w,0)/body.pts.length)});n.onchange=()=>again(w=>{const v=n.valueAsNumber;if(!(v>=4&&v<=600))throw Error('A river is from 4 to 600 metres wide');for(const q of p?[w.pts[i]]:w.pts)q.w=v});field(p?'Width here / m':'Width / m',n)}
   box.append(el('p','Drag a dot to move it. Click a dot to change only the water from there.'))
   if(p&&body.pts.length>(body.kind==='River'?2:3)){const b=el('button','Remove this point');b.className='wide';b.onclick=()=>{selected={water:body.id};again(w=>w.pts.splice(i,1))};box.append(b)}
   const b=el('button','Remove');b.className='wide';b.onclick=remove;box.append(b);return
  }
  const ship=map.ships?.find(s=>s.id===selected?.ship)
  if(ship){
   const again=fn=>attempt(()=>{fn(map.ships.find(s=>s.id===ship.id));const bad=Work.shipTrouble(map);if(bad.length)say(bad[0])}),sails=ship.pts.length>1;box.append(el('h3',ship.kind));field('Ship',chooser(Work.shipNames,ship.kind,v=>again(s=>{s.kind=v})))
   for(const [k,name,lo,hi,step,was] of sails?[['speed','Speed / metres a second',1,20,.5,Work.ships[ship.kind].speed],['start','Starts this far round / %',0,99,1,0],['aside','Keeps this far to the right / m',4,200,1,Math.round(Work.ships[ship.kind].wide*.9+6)]]:[['turn','Points / ° from east',0,359,5,0]]){const i=el('input'),f=k==='start'?100:1;Object.assign(i,{type:'number',min:lo,max:hi,step,value:Math.round((ship[k]??was/f)*f*10)/10});i.onchange=()=>again(s=>{const v=i.valueAsNumber;if(!(v>=lo&&v<=hi))throw Error(name.split(' /')[0]+' is from '+lo+' to '+hi);s[k]=v/f});field(name,i)}
   const bad=Work.shipTrouble(map).filter(t=>t.toLowerCase().includes(ship.kind.toLowerCase()));box.append(el('p',bad.length?'Take care: '+bad[0]+'.':sails?'It sails out along the line, keeping to the right, and back again.':'Moored. Drag its dot to move it.'))
   const b=el('button','Remove');b.className='wide';b.onclick=remove;box.append(b);return
  }
  const area=map.areas?.find(a=>a.id===selected?.area)
  if(area){
   const again=fn=>attempt(()=>fn(map.areas.find(a=>a.id===area.id)));box.append(el('h3',area.name||area.use));field('Used for',chooser(useNames,area.use,v=>again(a=>{a.use=v})))
   field('Along the edge',chooser(edgeNames,area.edge??uses[area.use].edge,v=>again(a=>{if(v===uses[a.use].edge)delete a.edge;else a.edge=v})))
   const n=el('input');n.maxLength=40;n.value=area.name??'';n.onchange=()=>again(a=>{if(n.value.trim())a.name=n.value.trim();else delete a.name});field('Name',n);const m2=Free.areaSize(area);box.append(el('p',(m2>2e4?(m2/1e4).toFixed(1)+' hectares':Math.round(m2).toLocaleString('en-GB')+' square metres')+'. Drag a dot to move a corner; areas that share it move too.'))
   const d=el('button','Remove');d.className='wide';d.onclick=remove;box.append(d);return
  }
  const hill=map.hills?.find(h=>h.id===selected?.id)
  if(hill){
   box.append(el('h3','Hill'));for(const [k,t,lo,hi,f] of [['h','Height / m',-60,200,1],['rx','Length / m',20,2500,1],['rz','Width / m',20,2500,1],['turn','Turned / °',-180,180,Math.PI/180]]){const i=el('input');Object.assign(i,{type:'number',min:lo,max:hi,value:+((hill[k]??0)/f).toFixed(1)});i.onchange=()=>attempt(()=>{const v=i.valueAsNumber;if(!(v>=lo&&v<=hi))throw Error(t.split(' /')[0]+' is from '+lo+' to '+hi);map.hills.find(h=>h.id===hill.id)[k]=+(v*f).toFixed(4)});field(t,i)}
   const d=el('button','Remove');d.className='wide';d.onclick=()=>{selected=undefined;attempt(()=>{map.hills=map.hills.filter(h=>h.id!==hill.id)})};box.append(d);return
  }
  const it=selected&&everything().find(v=>v.id===selected.id);selected=it;if(!it){box.append(el('p','Select something on the map to change it.'));return}
  const change=fn=>attempt(()=>fn(everything().find(v=>v.id===it.id)))
  if(it.design!==undefined){box.append(el('h3','Parked vehicle'));field('Design',chooser([...M.vehicles.map((v,i)=>[i,v]),...M.madeVehicles().map(v=>[v.name,v.name])],it.design,v=>change(c=>{c.design=asDesign(v)})))
   box.append(el('p',M.modelOf(it.design)===undefined?it.design+' was removed from Studio. Its space stays empty. Choose another.':'There is one '+M.vehicleName(it.design)+'. Change it and every copy on every map changes.'));const e=el('button','Edit this vehicle');e.className='wide';e.id='mapEditVehicle';e.disabled=M.modelOf(it.design)===undefined;e.onclick=()=>openVehicle(typeof it.design==='string'?it.design:M.mapVehicle+it.design);box.append(e)}
  else{
   const m=masterOf(it.master),building=map.buildings.includes(it);box.append(el('h3',it.master))
   field('Master',chooser(masters().filter(v=>building?isBuilding(v):isPerson(m??{spec:{}})?isPerson(v):isThing(v)).map(v=>v.name),it.master,v=>change(b=>{const old={...b};b.master=v;delete b.own;if(building){const p=free()?Free.plotBeside(map,b,old.x,old.z,16):M.plotNear(map,b,old.x,old.z,12);if(!p)throw Error('There is no room for that here');Object.assign(b,p)}})))
   if(m){
    const own=ownKeys(m.spec),spec=specOf({master:it.master,own:it.own,spec:m.spec}),set=(k,v)=>change(b=>{b.own={...b.own,[k]:v};specOf({master:b.master,own:b.own,spec:m.spec})})
    if(own.includes('look'))field('Front',chooser(Object.keys(looks),spec.look,v=>set('look',v)))
    if(own.includes('scheme'))field('Colours',chooser(schemeNames.map((v,i)=>[i,v]),spec.scheme,v=>set('scheme',+v)))
    if(own.includes('floors')){const i=el('input');Object.assign(i,{type:'number',min:1,max:40,value:spec.floors});i.onchange=()=>set('floors',i.valueAsNumber);field('Floors',i)}
    if(own.includes('title')){const i=el('input');i.maxLength=18;i.value=spec.title??'';i.onchange=()=>set('title',i.value.toUpperCase());field('Name over the door',i)}
    if(own.includes('seed')){const i=el('input');Object.assign(i,{type:'number',min:isPerson(m)?0:1,max:isPerson(m)?2047:60,value:spec.seed??1});i.onchange=()=>set('seed',Math.round(i.valueAsNumber));field(isPerson(m)?'Which person':'Variation',i)}
    if(m.spec.kind==='Object'){const def=objects[m.spec.object];for(const [k,list] of Object.entries(def.choices??{}))field(def.names?.[k]??k,chooser(list,spec[k],v=>set(k,v)))
     if(isPerson(m)&&seated.includes(spec.pose)){const [lo,hi]=def.range.seat,i=el('input');Object.assign(i,{type:'number',min:lo,max:hi,step:.01,value:spec.seat});i.onchange=()=>set('seat',i.valueAsNumber);field(def.names.seat,i)}}
    if(building){const c=it.coat,lay=[['Walls',walls,c&31],['Paint',paints,c>>5&7],['Roof',roofs,c>>8&7]];field('Weathering',chooser([['auto','Chosen to differ from its neighbours'],['own','My own choice']],Number.isInteger(c)?'own':'auto',v=>change(b=>{if(v==='auto')delete b.coat;else b.coat=0})))
     if(Number.isInteger(c))for(const [n,[name,list,at]] of lay.entries())field(name,chooser(list.map((v,i)=>[i,v]),at,v=>change(b=>{const k=lay.map(l=>l[2]);k[n]=+v;b.coat=coat(...k)})))
     const has=Work.gardenOf(map,it),g=el('button',has?'Remove its garden':'Give it a garden and drive');g.className='wide';g.id='mapGarden';g.onclick=()=>change(b=>has?Work.removeGarden(map,b):Work.giveGarden(map,b));if(free())box.append(g)}
    if(building){const i=el('input');Object.assign(i,{type:'number',min:0,max:12,step:.2,value:it.setback??0});i.onchange=()=>change(b=>{const v=i.valueAsNumber;if(!(v>=0&&v<=12))throw Error('Set it back between 0 and 12 metres');if(v)b.setback=v;else delete b.setback});field('Front garden / m',i)}
    else{const b=el('button','Turn it');b.className='wide';b.onclick=()=>change(o=>{o.turn=(o.turn+1)&3});box.append(b)}
    const e=el('button','Edit the master');e.className='wide';e.id='mapEditMaster';e.onclick=()=>openMaster(it.master);box.append(e)
   }else box.append(el('p','This master is missing from the library. Choose another.'))
  }
  const d=el('button','Remove');d.className='wide';d.onclick=remove;box.append(d)
 }
 const remove=()=>{const id=selected?.id;for(const [k,l] of [['water','waters'],['ship','ships']])if(selected?.[k]){const v=selected[k];selected=undefined;attempt(()=>{map[l]=map[l].filter(o=>o.id!==v)});return}if(selected?.area){const a=selected.area;selected=undefined;attempt(()=>{map.areas=map.areas.filter(v=>v.id!==a)});return}if(selected?.way){const k=selected;selected=undefined;attempt(()=>k.point===undefined?Free.removeWay(map,k.way):Free.removePoint(map,k.way,k.point));return}if(!id)return;if(map.hills?.some(h=>h.id===id)){selected=undefined;attempt(()=>{map.hills=map.hills.filter(h=>h.id!==id)});return}attempt(()=>{const b=map.buildings.find(b=>b.id===id);if(b&&map.areas)Work.removeGarden(map,b);for(const k of ['buildings','objects','cars'])map[k]=map[k].filter(v=>v.id!==id)});selected=undefined;refresh()}
 function stock(){
  const list=$('stock');list.replaceChildren();$('filling').hidden=tool!=='Building'||free();$('dressing').hidden=!free()||!['Select','Object'].includes(tool)
  const show=tool==='Road'&&free()?Free.wayNames.filter(n=>n!=='Roundabout').map(n=>[n,n]):tool==='Area'?useNames.map(n=>[n,n]):tool==='Water'?waterKinds.map(n=>[n,n]):tool==='Homes'?Object.keys(Work.streets).map(n=>[n,n]):tool==='Ship'?Work.shipNames.map(n=>[n,n]):tool==='Vehicle'?[...M.madeVehicles().map(v=>[v.name,v.name]),...M.vehicles.map((t,i)=>[i,t])]:masters().filter(m=>tool==='Building'?isBuilding(m):tool==='Person'?isPerson(m):tool==='Object'&&isThing(m)).map(m=>[m.name,m.name])
  $('stockTitle').textContent=tool==='Water'?'Kinds of water':tool==='Homes'?'Kinds of street':tool==='Ship'?'Ships':tool==='Area'?'What it is for':tool==='Road'&&free()?'Road types':['Building','Object','Person','Vehicle'].includes(tool)?(tool==='Vehicle'?'Vehicles':tool==='Person'?'People':'Masters'):''
  if(['Building','Object','Person','Vehicle','Area','Water','Homes','Ship'].includes(tool)||tool==='Road'&&free())for(const [k,t] of show){
   const b=el('button'),dot=el('span');b.append(dot);dot.className='dot';dot.style.background=tool==='Area'?uses[k].plan:tool==='Water'?wet[k]:tool==='Vehicle'?'#d9a441':`hsl(${tint(t)} 34% 52%)`;b.append(el('span',t));if(tool==='Homes')b.title=Work.streets[k].about;b.classList.toggle('on',pick[tool]===k);b.onclick=()=>{pick[tool]=k;drag=undefined;stock();draw()}
   if(tool==='Building'){const c=el('input');c.type='checkbox';c.checked=ticked.has(k);c.title='Use when filling';c.onclick=e=>{e.stopPropagation();c.checked?ticked.add(k):ticked.delete(k)};b.append(c)}
   list.append(b)
  }
 }
 function choose(name){
  if(!toolsNow().some(t=>t[0]===name))name='Select'
  if($('pens').dataset.kind!==String(free())){$('pens').dataset.kind=free();$('pens').replaceChildren(...toolsNow().map(([n])=>{const b=el('button',n);b.onclick=()=>choose(n);return b}))}
  tool=name;ghost=drag=undefined;for(const b of $('pens').children)b.classList.toggle('on',b.textContent===name)
  $('hint').textContent=toolsNow().find(t=>t[0]===name)[1];canvas.style.cursor=name==='Select'?'default':'crosshair';stock();draw()
 }
 function refresh(){
  const n=Object.keys(map.roads).length+(map.ways?.length??0),long=free()?Math.round(Free.netOf(map).roads.reduce((a,r)=>a+r.length,0)):n*tile;$('measure').textContent=`${long.toLocaleString('en-GB')} m of road · ${map.buildings.length} buildings`
  $('mapGround').value=map.ground;$('mapTraffic').value=map.traffic;$('mapName').value=map.name;[$('mapUndo').disabled,$('mapRedo').disabled]=past.steps.map(n=>!n)
  $('mapPlay').disabled=$('mapHere').disabled=$('mapLook').disabled=busy||!n;$('mapHere').hidden=map.buildings.length<300;fields();draw()
 }
 async function maps(){const names=await api('maps'),s=$('mapList');s.replaceChildren(el('option','Open a map…'),...names.map(n=>el('option',n)));s.value=names.includes(map.name)?map.name:'Open a map…'}
 const leave=()=>JSON.stringify(map)===saved||confirm('Leave this map without saving it?')
 const use=m=>{map=m;saved=JSON.stringify(m);past=mapHistory(m);$('planmsg').textContent='';selected=undefined;$('mapPicture').hidden=true;refresh();fit();choose(tool)}
 async function working(text,fn){if(busy)return;busy=true;refresh();say(text);try{say(await fn())}catch(e){say(e.message)}finally{busy=false;refresh()}}

 // ---- The mouse
 const reach=(x,z)=>{
  ghost=undefined
  if(tool==='Building'&&pick.Building){const p=plot({master:pick.Building},x,z);if(p)ghost={master:pick.Building,...p}}
  if(tool==='Vehicle'){const p=kerb(x,z);if(p)ghost={design:pick.Vehicle,...p}}
  if(tool==='Roundabout'){const p=joined(x,z);ghost={ring:true,x:p.x,z:p.z}}
  if((tool==='Object'||tool==='Person')&&pick[tool]){let p;try{p=onTrack(pick[tool],x,z,turn>1)}catch{}ghost={object:true,master:pick[tool],x:p?.x??x,z:p?.z??z,turn:p?.turn??turn}}
 }
 const wipe=(x,z)=>{const v=under(x,z);attempt(()=>{if(v)for(const k of ['buildings','objects','cars'])map[k]=map[k].filter(o=>o.id!==v.id);else if(free()){const w=Free.wayAt(map,x,z),h=!w&&Free.hillAt(map,x,z);const s=!w&&Free.areaAt(map,x,z);if(w)Free.removeWay(map,w.id);else if(s){if(!drag?.wiped)map.areas=map.areas.filter(v=>v!==s)}else if(h&&!drag?.wiped)map.hills=map.hills.filter(v=>v!==h);if(drag)drag.wiped=true}else M.eraseRoad(map,...M.cellAt(x,z))},true)}
 canvas.oncontextmenu=e=>e.preventDefault()
 canvas.onpointerdown=e=>{
  const [x,z]=at(e);canvas.setPointerCapture?.(e.pointerId)
  if(e.button){pan=[e.clientX,e.clientY,...centre];return}
  const cell=M.cellAt(x,z)
  if(free()&&chain()){
   const p=joined(x,z);if(!drag?.pts)drag={pts:[p]};else{const l=drag.pts.at(-1);if(Math.hypot(l.x-p.x,l.z-p.z)*zoom<8){finish();return}drag.pts.push(p)}
  }else if(tool==='Area'||tool==='Water'){const p=corner(x,z);if(!drag?.corners)drag={corners:[p]};else{const c=drag.corners,a=c[0],l=c.at(-1);if(Math.hypot(a.x-p.x,a.z-p.z)*zoom<8||Math.hypot(l.x-p.x,l.z-p.z)*zoom<8){finish();return}c.push(p)}
  }else if(tool==='Roundabout')attempt(()=>{selected={way:Free.addRoundabout(map,x,z).id}})
  else if(tool==='Hill')drag={hill:[x,z]}
  else if(tool==='Station')attempt(()=>{const {way,station}=Work.addStation(map,x,z);selected={way:way.id};say(station.name+' added'+(way.trains?'. Trains are running':'. Add one more and trains will run'))})
  else if(free()&&tool==='Crossing')attempt(()=>{say(Work.toggleZebra(map,x,z)?'Zebra crossing added':'Zebra crossing removed')})
  else if(free()&&tool==='Bus stop')attempt(()=>{selected=Work.busStop(map,x,z);say('Bus stop added')})
  else if(tool==='Traffic lights')attempt(()=>{say(Work.trafficLights(map,x,z)?'Traffic lights added':'Traffic lights removed')})
  else if(tool==='Homes'){const w=Free.wayAt(map,x,z);if(!w)say('Click on a road');else attempt(()=>{const n=Work.homesAlong(map,map.ways.find(v=>v.id===w.id),pick.Homes);say(n+' homes built along '+(w.name??'the road'))})}
  else if(free()&&tool==='Select'&&!under(x,z)){
   const lot=map.areas?.find(a=>a.id===selected?.area),c=lot?lot.pts.findIndex(p=>Math.hypot(p.x-x,p.z-z)*zoom<9):-1;if(c>=0){selected={area:lot.id,corner:c};drag={cornerMove:{...lot.pts[c]}};refresh();return}
   const held=map.waters?.find(w=>w.id===selected?.water)??map.ships?.find(s=>s.id===selected?.ship),h0=held?held.pts.findIndex(p=>Math.hypot(p.x-x,p.z-z)*zoom<9):-1
   if(h0>=0){selected={...(selected.water?{water:held.id}:{ship:held.id}),corner:h0};drag={dot:held.pts[h0]};refresh();return}
   const boat=shipAt(x,z);if(boat){selected={ship:boat.id};refresh();return}
   const own=map.ways?.find(w=>w.id===selected?.way),k=own?own.pts.findIndex(p=>Math.hypot(p.x-x,p.z-z)*zoom<9):-1
   if(k>=0){selected={way:own.id,point:k};drag={point:{...own.pts[k]},before:undefined}}else{const w=Free.wayAt(map,x,z),pool=!w&&waterAt(x,z),h=w||pool?undefined:Free.hillAt(map,x,z);const s=!w&&!pool&&Free.areaAt(map,x,z);selected=w?{way:w.id}:pool?{water:pool.id}:s&&(!h||selected?.area!==s.id)?{area:s.id}:h?{id:h.id}:undefined;if(h&&selected?.id===h.id)drag={hillMove:h.id,from:[x,z],was:[h.x,h.z]}}
   refresh()
  }
  else if(tool==='Road')drag={path:[cell]},ghost=drag
  else if(tool==='Erase')drag={wipe:true},wipe(x,z)
  else if(tool==='Select'){selected=under(x,z)??(map.roads[cell.join()]?{road:cell.join()}:undefined);if(selected?.id)drag={move:selected.id,from:[x,z]};refresh()}
  else if(tool==='Building')attempt(()=>{selected=free()?M.placeBuilding(map,{master:pick.Building},plot({master:pick.Building},x,z)):M.addBuilding(map,{master:pick.Building},x,z)})
  else if(tool==='Object'||tool==='Person')attempt(()=>{const p=onTrack(pick[tool],x,z,turn>1);selected=M.addObject(map,pick[tool],p?.x??x,p?.z??z,p?.turn??turn);if(p){selected.y=p.y;say(map.ways.find(w=>w.id===p.way)?.trains?'It stands on the track. Trains run on this line too, so it is in their way':'It stands on the track')}})
  else if(tool==='Vehicle')attempt(()=>{selected=M.addCar(map,pick.Vehicle,x,z,free()?kerb(x,z)??null:undefined)})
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
  else if(drag?.dot){drag.before=true;Object.assign(drag.dot,loose(x,z))}
  else if(drag?.point){drag.before=true;const to={x:+x.toFixed(2),z:+z.toFixed(2)};Free.movePoint(map,drag.point,to);const w=map.ways.find(w=>w.id===selected.way);drag.point={...w.pts[selected.point]}}
  else if(drag?.cornerMove){drag.before=true;const to={x:+x.toFixed(1),z:+z.toFixed(1)};Free.moveCorner(map,drag.cornerMove,to);drag.cornerMove=to}
  else if(drag?.hillMove){if(!drag.before&&Math.hypot(x-drag.from[0],z-drag.from[1])*zoom>5)drag.before=true;if(drag.before){const h=map.hills.find(h=>h.id===drag.hillMove);h.x=+(drag.was[0]+x-drag.from[0]).toFixed(1);h.z=+(drag.was[1]+z-drag.from[1]).toFixed(1)}}
  else if(drag?.move&&Math.hypot(x-drag.from[0],z-drag.from[1])*zoom>5){
   const v=everything().find(v=>v.id===drag.move)
   drag.before=true
   if(v)try{if(map.buildings.includes(v)){if(free()){const p=plot(v,x,z);if(p)Object.assign(v,p)}else M.moveBuilding(map,v.id,x,z)}else if(v.design!==undefined){const p=kerb(x,z);if(p)Object.assign(v,p)}else{const p=v.master&&onTrack(v.master,x,z,v.turn>1);if(p)Object.assign(v,{x:p.x,z:p.z,y:p.y,turn:p.turn});else{v.x=+x.toFixed(2);v.z=+z.toFixed(2);if(isCarriage(v.master))delete v.y}}}catch{}
  }else if(!drag)reach(x,z)
  draw()
 }
 canvas.onpointerup=e=>{
  if(drag?.pts||drag?.corners){pan=undefined;return}
  if(drag?.hill){const [x,z]=at(e),[a,b]=drag.hill,r=Math.hypot(x-a,z-b);if(r>15)attempt(()=>{selected={id:Free.addHill(map,a,b,r,Math.max(2,Math.round(r/14))).id}});else say('Drag outwards to set how wide the hill is')}
  if(drag?.path){const p=drag.path;ghost=undefined;if(p.length>1)attempt(()=>M.drawRoad(map,p));else say('Drag to draw a road')}
  if(drag?.before)past.note()
  pan=drag=undefined;refresh()
 }
 canvas.onpointerleave=()=>{if(!drag){hover=ghost=undefined;draw()}}
 canvas.onwheel=e=>{e.preventDefault();const [x,z]=at(e),old=zoom;zoom=Math.min(24,Math.max(.05,zoom*Math.exp(-e.deltaY*.0012)));centre=[x-(x-centre[0])*old/zoom,z-(z-centre[1])*old/zoom];draw()}
 const keys=e=>{
  if(!modal.open||!root.contains(canvas)||e.target.matches?.('input,select'))return
  if((drag?.pts||drag?.corners)&&(e.key==='Enter'||e.key==='Escape')){if(e.key==='Escape'){drag=undefined;draw()}else finish()}
  else if(e.key==='Delete'||e.key==='Backspace')remove();else if(e.key==='r'||e.key==='R'){turn=(turn+1)&3;if(hover)reach(...hover);draw()}
  else if(e.ctrlKey&&e.key==='z')travel(true);else if(e.ctrlKey&&e.key==='y')travel(false);else return
  e.preventDefault()
 }
 const view=(least=0,most=1e9)=>{const w=Math.min(most,Math.max(least,W/zoom))/2,h=Math.min(most,Math.max(least,H/zoom))/2;return {x0:Math.round(centre[0]-w),z0:Math.round(centre[1]-h),x1:Math.round(centre[0]+w),z1:Math.round(centre[1]+h)}}
 $('dress').onclick=()=>attempt(()=>{const n=Work.dress(map,view());say(n?n+' things put out along the streets in view':'There is no room along the streets in view')})
 $('undress').onclick=()=>attempt(()=>{Work.undress(map,view());say('Street furniture in view cleared. What you placed yourself is still there')})
 $('mapHere').onclick=()=>working('Opening what is in view, up to 700 metres across. Close its window to come back.',async()=>{const r=await api('play-map',Work.cut(map,view(300,700)));return `Played ${r.buildings} buildings, ${r.rows.toLocaleString('en-GB')} blocks`})
 window.addEventListener('keydown',keys);const size=new ResizeObserver(draw);size.observe(canvas)
 modal.addEventListener('close',()=>{window.removeEventListener('keydown',keys);size.disconnect();modal.classList.remove('architect','mapping')},{once:true})
 $('mapSpare').onclick=()=>{if(spare){spare=undefined;draw();return}if(!free())return;const a={x0:centre[0]-W/2/zoom,x1:centre[0]+W/2/zoom,z0:centre[1]-H/2/zoom,z1:centre[1]+H/2/zoom},step=Math.max(2,Math.ceil(Math.sqrt((a.x1-a.x0)*(a.z1-a.z0)/40000)));spare=Free.spareLand(map,a,step);say(Math.round(spare.share*100)+'% of the ground in view has no use yet');draw()}
 $('mapUndo').onclick=()=>travel(true);$('mapRedo').onclick=()=>travel(false);$('mapFit').onclick=fit
 $('mapNew').onclick=()=>{if(leave()){use(M.newMap('New map'));choose('Road')}}
 $('mapList').onchange=async e=>{const name=e.target.value;if(name!=='Open a map…'&&leave())try{use(await api('load-map',name))}catch(x){say(x.message)}maps()}
 $('mapName').onchange=e=>{map.name=e.target.value.trim()||map.name;refresh()}
 $('mapGround').onchange=e=>attempt(()=>{map.ground=e.target.value})
 $('mapTraffic').onchange=e=>attempt(()=>{map.traffic=e.target.valueAsNumber;M.checkMap(map)})
 $('mapSave').onclick=async()=>{try{await api('save-map',map);saved=JSON.stringify(map);say('Saved '+map.name);maps()}catch(e){say(e.message)}}
 $('fill').onclick=()=>attempt(()=>{const n=M.fillPlots(map,[...ticked].map(k=>M.varied(k)),{seed:map.next});say(n?n+' buildings added':'There is no free plot wide enough')})
 $('mapPlay').onclick=()=>working('The map is open in its own window. Close it to come back.',async()=>{const r=await api('play-map',map);return `Played ${r.buildings} buildings, ${r.rows.toLocaleString('en-GB')} blocks`})
 $('mapLook').onclick=()=>working('Taking a picture…',async()=>{const r=await api('look-map',{map:map.buildings.length<300?map:Work.cut(map,view(160,420))});$('mapPicture').src=r.pic;$('mapPicture').hidden=false;return `${r.buildings} buildings from ${r.different} different pieces, ${r.rows.toLocaleString('en-GB')} blocks`})
 maps();choose(Object.keys(map.roads).length||map.ways?.length?'Select':'Road');refresh();requestAnimationFrame(fit)
 return {get map(){return map},use,choose,at:(x,z)=>{const r=canvas.getBoundingClientRect();return [r.left+sx(x),r.top+sz(z)]},busy:()=>busy,fit}
}
