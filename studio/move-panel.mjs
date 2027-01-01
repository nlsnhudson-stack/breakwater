// The Moves page: one of the game's people, a line of time with key poses on it,
// and everything about the chosen pose. Drag a hand, a foot, the hips, the chest
// or the head; what lies between two poses is worked out as the game does it.
import * as K from './skeleton.mjs'
import * as M from './moves.mjs'
import {figureStage} from './figure-stage.mjs'
import {lines} from './people/looks.mjs'
const views={Front:[0,.04],Side:[Math.PI/2,.04],Back:[Math.PI,.04],Above:[0,1.25],Free:[.7,.16]},tools={saw:['Saw'],camera:['Camera'],blanket:['Foil']}
const B=K.bone,grips={HandL:'Left hand',HandR:'Right hand',FootL:'Left foot',FootR:'Right foot',Pelvis:'Hips',Chest:'Chest',Head:'Head'}
const groups=[['Body',['hip','lean','twist','sway','hips','shift']],['Head',['yaw','nod','cock']],['Left hand',M.channels.map(c=>c[0]).filter(n=>/^handL/.test(n))],['Right hand',M.channels.map(c=>c[0]).filter(n=>/^handR/.test(n))],['Left foot',M.channels.map(c=>c[0]).filter(n=>/^footL/.test(n))],['Right foot',M.channels.map(c=>c[0]).filter(n=>/^footR/.test(n))],['Face',['mouth','smile','brow','slant','gaze','above','lids']]]
const copy=x=>JSON.parse(JSON.stringify(x))
export const blank=name=>({name,kind:'loop',part:'all',prop:'none',seconds:1.6,drag:.35,pinned:[false,false],keys:[{t:0,soft:1,pose:M.usual()}]})
export async function movePanel(root,{api,status,quiet=false}){
 const modal=root.closest('dialog');modal.classList.add('architect','moving')
 root.innerHTML=`<div class="draught"><div class="planbar"><b>Movement</b><input id="mvName" maxlength="23" aria-label="Name of the movement"><button id="mvNew">New</button><button id="mvCopy">Copy</button><button id="mvSave" class="accent">Save</button><button id="mvDrop">Remove</button><div class="grow"></div><span id="mvViews" class="mvViews"></span><button id="mvUndo" title="Undo Ctrl+Z">↶</button><button id="mvRedo" title="Redo Ctrl+Y">↷</button></div>
 <div class="planrail"><h3>Movements</h3><div id="mvList" class="list"></div><h3>Shown on</h3><label>Who<select id="mvWho">${Object.entries(lines).map(([k,v])=>`<option value="${k}">${v}`).join('')}</select></label><button class="wide" id="mvOther">Somebody else</button>
 <details id="mvLab"><summary style="cursor:pointer;padding:10px 0">Reaction preview</summary>
 <label>People<select id="mvGroup"><option>Solo</option><option>Group of five</option></select></label>
 <label>Injury<select id="mvHit"><option value="auto">Follow move</option><option value="none">None</option><option value="arm">Left arm</option><option value="leg">Right leg</option><option value="7">Detached left forearm</option><option value="8">Detached right forearm</option><option value="15">Detached left shin</option><option value="16">Detached right shin</option></select></label>
 <label>Gore<select id="mvGore"><option>Off</option><option>Some</option><option>Full</option></select></label>
 <label>Height<input type="range" id="mvTall" min="85" max="105" value="96"></label>
 <label>Build<input type="range" id="mvWidth" min="86" max="140" value="100"></label>
 <label>Top<input type="color" id="mvTop" value="#476b80"></label>
 <label>Legs<input type="color" id="mvBottom" value="#393d47"></label>
 <button class="wide" id="mvReset">Reset preview</button>
 <small>Preview only. Save stores the movement and expressions.</small></details><label>With<select id="mvProp">${Object.entries(M.props).map(([k,v])=>`<option value="${k}">${v}`).join('')}</select></label></div>
 <div class="mvStage"><canvas id="mvCanvas"></canvas><div class="mvTime"><button id="mvPlay">▶　Play</button><select id="mvSpeed" aria-label="Speed"><option value="1">Full speed</option><option value=".5">Half speed</option><option value=".25">Quarter speed</option></select><button id="mvBack" title="One frame back">‹</button><button id="mvFore" title="One frame on">›</button><canvas id="mvLine"></canvas><span id="mvClock"></span></div><p class="hint" id="mvHint">Drag a dot to move that part　·　Drag beside the person to look round　·　Wheel to zoom　·　Space to play</p></div>
 <div class="proof mapside"><div class="mapfields" id="mvAll"></div><div class="mapfields" id="mvKey"></div><div class="planread"><b>Check</b><div id="mvFaults"></div></div></div></div>`
 const $=id=>root.querySelector('#'+id),canvas=$('mvCanvas'),line=$('mvLine')
 let list=await api('moves'),move,saved,time=0,at=0,playing=false,speed=1,last=0,who='civilian',seed=3,view='Free',yaw=.7,pitch=.16,far=4,centre=[0,.95,0],undo=[],redo=[],drag,open=new Set(['Body']),closed=false,over
 const stage=figureStage(canvas,(b=>b.buffer.slice(b.byteOffset,b.byteOffset+b.byteLength))(await api('people-file')))
 const R=()=>stage.data.rest[0],changed=()=>move&&JSON.stringify(move)!==saved,el=(t,x,c)=>{const e=document.createElement(t);if(x!==undefined)e.textContent=x;if(c)e.className=c;return e}
 const say=t=>status(t)
 // ---- Changing it
 const note=()=>{undo.push(copy({move,at}));if(undo.length>80)undo.shift();redo=[]}
 const travel=(a,b)=>{const s=a.pop();if(!s)return;b.push(copy({move,at}));move=s.move;at=Math.min(s.at,move.keys.length-1);time=move.keys[at].t;all()}
 const change=fn=>{note();try{fn();move=M.checkMove(move)}catch(e){move=undo.pop().move;say(e.message)}at=Math.min(at,move.keys.length-1);all()}
 const key=()=>move.keys[at]
 function show(m){move=copy(m);saved=JSON.stringify(move);at=0;time=0;undo=[];redo=[];playing=false;const p=M.used[m.name];if(m.prop==='saw')who='fire';else if(p?.startsWith('Police'))who='police';else if(p?.startsWith('Param'))who='medic';else if(p?.startsWith('Fire'))who='fire';else if(m.prop==='camera')who='smart';$('mvWho').value=who;all()}
 const leave=()=>quiet||!changed()||confirm('Leave '+move.name+' without saving it?')
 // ---- Drawing
 function poses(t){return M.poseAt(move,t,R(),M.gripPins(move,t))}
 let fit={},cast
 function draw(){
  if(closed)return;const p=playing?M.numbers(move,time):M.numbers(move,time),s=M.pose(p,R(),move,M.gripPins(move,time)),slide=move.kind==='walk'?time*move.ground:0;const group=$('mvGroup').selectedIndex
  stage.begin({yaw,pitch,far:group?far*1.45:far,at:centre,flat:view!=='Free',slide})
  const hit=$('mvHit').value==='auto'?({'Guard arm':'arm',Limp:'leg',Hobble:'leg'}[move.name]??'none'):$('mvHit').value
  const size=[0,-.035,.048+.063*time][$('mvGore').selectedIndex]
  const cut=Number(hit)||0
  const injury=cut?[0,cut<10?1.16:.48,(cut%2?-1:1)*(cut<10?.27:.1),size]:hit==='none'?null:hit==='arm'?[.047,1.24,-.26,size]:[.062,.68,.10,size]
  if(group)for(const i of [-2,-1,1,2]){
   const offset=(move.kind==='loop'||move.kind==='walk')?(time+.23*i+1)%1:K.clamp(time-.08*i,0,1)
   stage.figure({stance:poses(offset),job:who,seed:(seed+2048+i)%2048,at:[-.26*Math.abs(i),0,i*.94],injury,cut})
  }
  const extra=tools[move.prop]??[],q=stage.figure({stance:s,job:who,seed,fit,injury,cut,extra,drop:who==='medic'?[]:['MedBag']})
  cast=q.g.at;props(q,s)
  if(!playing){ // the poses before and after, and the way the hands and feet go
   const n=move.keys.length;if(n>1&&$('mvGhost')?.checked)for(const j of [at-1,at+1]){if(j<0||j>=n){if(move.kind!=='loop'&&move.kind!=='walk')continue}stage.figure({stance:poses(move.keys[(j+n)%n].t),job:who,seed,fit,ghost:.16})}
   for(const [b,c] of [[B.HandL,[.4,.75,1,.55]],[B.HandR,[1,.62,.3,.55]],[B.FootL,[.4,.75,1,.35]],[B.FootR,[1,.62,.3,.35]]]){if(n<2)break;const w=[];for(let i=0;i<=40;i++)w.push(K.place(R(),poses(i/40*(move.kind==='loop'||move.kind==='walk'?.9999:1))).at[b]);stage.path(w,c)}
   stage.marks(Object.keys(grips).map(g=>({p:q.world(q.g.at[B[g]]),c:g===(drag?.grip??over)?[1,1,.55,1]:/R$/.test(g)?[1,.62,.3,.95]:/L$/.test(g)?[.4,.75,1,.95]:[.5,.93,.82,.95]})))
  }
  drawLine()
 }
 function props(q,s){
  if(move.contacts){
   const pins=M.gripPins(move,time)
   for(let j=0;j<2;j++){
    const g=move.contacts[j];if(!g)continue
    const side=j?1:-1,z=side*(.32+.22*g.edge),ink=pins.hand[j]?[.35,1,.75,1]:[.58,.7,.8,.82]
    const path=pts=>stage.path(pts.map(([x,y,d])=>q.world([x,y,side*d])),ink)
    path([[.32,0,.32],[.32,1.08,.32],[.32,1.08,.86],[.32,0,.86]])
    path([[.32,.46,.32],[.8,.46,.32],[.8,.46,.86],[.32,.46,.86]])
    path([[.32,.64,.32],[.7,.64,.32],[.7,.46,.32]])
    stage.path([[.32,1.08,z-.035],[.32,1.08,z+.035]].map(q.world),[1,.72,.18,1])
   }
  }
  const up=[[1,0,0],[0,1,0],[0,0,1]]
  if(move.prop==='ladder'){const a=.27,x=[Math.cos(a),-Math.sin(a),0],y=[Math.sin(a),Math.cos(a),0],rise=(move.climbs??.28*2)*time;for(let k=-1;k<3;k++)stage.thing('Ladder',K.add([.30,-(rise%.56),0],K.add(K.mul(y,1.96*k-.05),K.mul(x,.0))),[x,y,[0,0,1]],{Trim:0xc3cbd0,White:0xaab3b9})}
  if(move.prop==='stretcher')stage.thing('Stretcher',[-1.32,.80,0],up,{Trim:0xe0702c,Prop:0x4a5258,White:0x23282c})
  if(move.prop==='patient')stage.figure({stance:{...K.stance(),lids:1,wide:[.25,.35],bend:[.35,.6]},job:'smart',seed:11,at:[.52,.12,.86],yaw:-Math.PI/2,lying:true})
  if(move.prop==='someone')stage.figure({stance:K.stance(),job:'civilian',seed:12,at:[.86,0,0],yaw:Math.PI})
  if(move.prop==='tape')stage.path([[.42,.98,-3],[.42,.93,0],[.42,.98,3]],[.95,.9,.2,1])
 }
 function drawLine(){
  const s=Math.min(2,devicePixelRatio||1),W=line.clientWidth,H=line.clientHeight;if(!W)return;line.width=W*s;line.height=H*s;const c=line.getContext('2d');c.scale(s,s);c.fillStyle='#1b232b';c.fillRect(0,0,W,H);const X=t=>14+t*(W-28);c.strokeStyle='#41505d';c.fillStyle='#8696a6';c.font='10px sans-serif';const step=move.seconds>4?1:move.seconds>1.5?.25:.1
  for(let t=0;t<=move.seconds+1e-6;t+=step){const x=X(t/move.seconds);c.beginPath();c.moveTo(x,H-12);c.lineTo(x,H-6);c.stroke();c.fillText(+t.toFixed(2)+'',x-6,10)}
  c.beginPath();c.moveTo(14,H/2+2);c.lineTo(W-14,H/2+2);c.stroke()
  move.contacts?.forEach((g,i)=>{if(g){c.fillStyle=i?'#ffab58':'#6cbaff';c.fillRect(X(g.start),H-8+4*i,X(g.end)-X(g.start),3)}})
  move.keys.forEach((k,i)=>{c.save();c.translate(X(k.t),H/2+2);c.rotate(Math.PI/4);c.fillStyle=i===at&&!playing?'#83edd0':'#c9d3dc';c.fillRect(-6,-6,12,12);c.restore();if(k.note){c.fillStyle='#aebbc7';c.fillText(k.note,X(k.t)+9,H/2+14)}})
  c.strokeStyle='#ff9d5c';c.beginPath();c.moveTo(X(time),4);c.lineTo(X(time),H-2);c.stroke();$('mvClock').textContent=(time*move.seconds).toFixed(2)+' s of '+move.seconds+' s'
 }
 // ---- The page beside it
 function field(parent,name,value,[lo,hi],fn,label){const l=el('label',label,'mvSlide'),r=el('input'),o=el('output',(+value).toFixed(2));r.type='range';r.min=lo;r.max=hi;r.step=(hi-lo)/400;r.value=value;r.dataset.name=name;let first=true;r.oninput=()=>{if(first){note();first=false}fn(+r.value);o.textContent=(+r.value).toFixed(2);draw()};r.onchange=()=>{first=true;checks()};l.append(o,r);parent.append(l);return r}
 function pickOf(parent,label,values,value,fn){const l=el('label',label),s=el('select');for(const [k,v] of Object.entries(values)){const o=el('option',v);o.value=k;s.append(o)}s.value=value;s.onchange=()=>fn(s.value);l.append(s);parent.append(l);return s}
 function side(){
  const A=$('mvAll'),Q=$('mvKey');A.replaceChildren(el('h3','The movement'));Q.replaceChildren()
  if(M.used[move.name])A.append(el('p','Used by the game: '+M.used[move.name]+'.'))
  pickOf(A,'How it plays',M.kinds,move.kind,v=>change(()=>{move.kind=v;if(v==='walk')move.ground??=1}))
  pickOf(A,'Which part of them',M.parts,move.part,v=>change(()=>{move.part=v}))
  const l=el('label','Lasts / s'),n=el('input');n.type='number';n.min=.1;n.max=20;n.step=.05;n.value=move.seconds;n.id='mvSeconds';n.onchange=()=>change(()=>{move.seconds=+n.value});l.append(n);A.append(l)
  if(move.kind==='walk'){const l=el('label','Ground covered / m'),g=el('input');g.type='number';g.min=.1;g.max=6;g.step=.01;g.value=move.ground;g.onchange=()=>change(()=>{move.ground=+g.value});l.append(g);A.append(l)}
  field(A,'drag',move.drag,[0,1],v=>{move.drag=v},'Hands and head follow late')
  for(const [i,t] of ['Left','Right'].entries()){const l=el('label',t+' hand stays put while the body moves','mvTick'),c=el('input');c.type='checkbox';c.checked=move.pinned[i];c.onchange=()=>pin(i,c.checked);l.prepend(c);A.append(l)}
  const gripsBox=el('details');gripsBox.open=!!move.contacts
  gripsBox.append(el('summary','Cabin contacts'))
  A.append(gripsBox)
  for(const [i,name] of ['Left','Right'].entries()){
   const g=move.contacts?.[i]
   pickOf(gripsBox,name+' hand',{off:'Free',on:'Seat back'},g?'on':'off',v=>change(()=>{
    move.contacts??=[null,null]
    move.contacts[i]=v==='on'?{start:.15,end:.95,strength:.8,edge:.25}:null
   }))
   if(!g)continue
   for(const [key,label,min] of [['start','Catch',0],['end','Release',.01],['edge','Along seat back',0],['strength','Grip strength',.1]]){
    field(gripsBox,name+key,g[key],[min,1],v=>{g[key]=key==='start'?Math.min(v,g.end-.01):key==='end'?Math.max(v,g.start+.01):v},label)
   }
  }
  if(move.contacts)gripsBox.append(el('p','Gold marks the target. The seat turns green during contact. The two timeline bars show each hand.','hint'))
  const gl=el('label','Show the poses either side','mvTick'),gc=el('input');gc.type='checkbox';gc.id='mvGhost';gc.checked=side.ghost??true;gc.onchange=()=>{side.ghost=gc.checked;draw()};gl.prepend(gc);A.append(gl)
  Q.append(el('h3','Pose '+(at+1)+' of '+move.keys.length));const r=el('div',undefined,'mvRow');Q.append(r)
  const b=(t,fn,off)=>{const x=el('button',t);x.onclick=fn;x.disabled=!!off;r.append(x);return x}
  b('Add a pose here',add).id='mvAdd';b('Copy',()=>{clip=copy(key().pose);side()});b('Paste',()=>change(()=>{key().pose=copy(clip)}),!clip);b('Swap sides',()=>change(()=>{key().pose=M.mirrored(key().pose)}));b('Remove',()=>change(()=>{move.keys.splice(at,1);at=Math.max(0,at-1);time=move.keys[at].t}),move.keys.length<2)
  const nl=el('label','A note'),ni=el('input');ni.maxLength=40;ni.value=key().note??'';ni.onchange=()=>change(()=>{key().note=ni.value});nl.append(ni);Q.append(nl)
  field(Q,'soft',key().soft,[0,1],v=>{key().soft=v},'Flows through (0 stops here)')
  for(const [g,names] of groups){const d=el('details'),s=el('summary',g);d.open=open.has(g);d.ontoggle=()=>d.open?open.add(g):open.delete(g);d.append(s);for(const n of names){const c=M.channels[M.index[n]];field(d,n,key().pose[n],[c[2],c[3]],v=>{key().pose[n]=v},c[1])}Q.append(d)}
 }
 let clip
 // Pinning keeps the hand where it is on every pose, only measured from the ground from now on.
 function pin(i,on){change(()=>{const q=i?'R':'L',o=i?1:-1;for(const k of move.keys){const s=M.pose(k.pose,R(),move),p=['x','y','z'].map(c=>k.pose['hand'+q+c]);let r;if(on){r=K.toGround(R(),s,i,p);r[2]*=o}else r=K.fromGround(R(),s,i,[p[0],p[1],o*p[2]]);['x','y','z'].forEach((c,j)=>{k.pose['hand'+q+c]=r[j]})}move.pinned[i]=on})}
 function add(){change(()=>{let t=time;const near=()=>move.keys.some(k=>Math.abs(k.t-t)<.02);if(near()){const later=move.keys.map(k=>k.t).filter(x=>x>t+.02).sort((a,b)=>a-b)[0]??1;t=(t+later)/2;if(near())throw Error('There is no room for a pose there')}const p=M.numbers({...move,drag:0},t);move.keys.push({t,soft:1,pose:p});move.keys.sort((a,b)=>a.t-b.t);at=move.keys.findIndex(k=>k.t===t);time=move.keys[at].t})}
 let due;function checks(){clearTimeout(due);due=setTimeout(()=>{if(closed)return;const f=M.faults(move,R()),d=$('mvFaults');d.replaceChildren(...(f.length?f.slice(0,7).map(x=>{const b=el('button',x.what+'　'+(x.t*move.seconds).toFixed(2)+' s');b.className='wide';b.onclick=()=>{playing=false;time=x.t%1;draw()};return b}):[el('p','Nothing slides, sinks or overstretches.')]))},120)}
 function rail(){$('mvList').replaceChildren(...list.map(m=>{const b=el('button',m.name+(m.name===move.name&&changed()?'　•':''));b.className=m.name===move.name?'on':'';b.onclick=()=>{if(leave())show(m)};return b}));$('mvViews').replaceChildren(...Object.keys(views).map(v=>{const b=el('button',v);b.className=v===view?'on':'';b.dataset.view=v;b.onclick=()=>{view=v;[yaw,pitch]=views[v];rail();draw()};return b}))}
 function all(){$('mvName').value=move.name;$('mvProp').value=move.prop;$('mvPlay').textContent=playing?'❚❚　Stop':'▶　Play';$('mvDrop').disabled=!!M.used[move.name];rail();side();checks();draw()}
 // ---- Hands on it
 const spot=e=>{const r=canvas.getBoundingClientRect();return [e.clientX-r.left,e.clientY-r.top]}
 const joints=()=>cast??K.place(R(),M.pose(M.numbers(move,time),R(),move)).at
 const near=(x,y)=>{if(playing)return;const g=joints(),k=1;let best,d=16;for(const n in grips){const p=stage.project(K.mul(g[B[n]],k)),l=Math.hypot(p[0]-x,p[1]-y);if(l<d){d=l;best=n}}return best}
 canvas.onpointerdown=e=>{canvas.setPointerCapture(e.pointerId);const [x,y]=spot(e),grip=e.button===0?near(x,y):undefined;drag={x,y,grip};if(grip){if(Math.abs(key().t-time)>.002)add();note();drag.key=copy(key().pose);drag.from=joints()[B[grip]];drag.s=M.pose(key().pose,R(),{...move})}else drag.pan=e.button!==0;}
 canvas.onpointermove=e=>{const [x,y]=spot(e);if(!drag){const n=near(x,y);if(n!==over){over=n;canvas.style.cursor=n?'grab':'';canvas.title=n?grips[n]:'';if(!playing)draw()}return}
  const dx=x-drag.x,dy=y-drag.y,c=stage.cam()
  if(!drag.grip){if(drag.pan)centre=K.add(centre,K.add(K.mul(c.r,-dx*c.per),K.mul(c.u,dy*c.per)));else{view='Free';yaw+=dx*.008;pitch=K.clamp(pitch+dy*.006,-.2,1.5)}drag.x=x;drag.y=y;if(!drag.pan)rail();return draw()}
  grab(drag,K.add(K.mul(c.r,dx*c.per),K.mul(c.u,-dy*c.per)),dx,dy);draw()}
 canvas.onpointerup=()=>{const g=drag?.grip;drag=undefined;if(g){try{move=M.checkMove(move)}catch{}all()}}
 canvas.onwheel=e=>{e.preventDefault();far=K.clamp(far*Math.exp(e.deltaY*.001),1.2,9);draw()};canvas.oncontextmenu=e=>e.preventDefault()
 function grab(d,by,dx,dy){
  const k=key().pose,h=/^Hand([LR])$/.exec(d.grip),f=/^Foot([LR])$/.exec(d.grip),put=(n,v)=>{const c=M.channels[M.index[n]];k[n]=K.clamp(v,c[2],c[3])},want=K.add(d.from,by)
  if(h){const i=h[1]==='R'?1:0,p=move.pinned[i]?[want[0],want[1],(i?1:-1)*want[2]]:K.fromGround(R(),d.s,i,want);['x','y','z'].forEach((c,j)=>put('hand'+h[1]+c,p[j]))}
  else if(f){const o=f[1]==='R'?1:-1;put('foot'+f[1]+'x',want[0]);put('foot'+f[1]+'y',want[1]);put('foot'+f[1]+'z',want[2]*o)}
  else if(d.grip==='Pelvis'){put('hip',d.key.hip+by[1]);put('shift',d.key.shift+by[2])}
  else if(d.grip==='Chest'){put('lean',d.key.lean+by[0]*2.2);put('sway',d.key.sway-by[2]*2.0)}
  else{put('nod',d.key.nod+by[0]*2.5+(Math.abs(by[0])<.01?dy*.004:0));put('yaw',d.key.yaw+by[2]*3)}
 }
 line.onpointerdown=e=>{const r=line.getBoundingClientRect(),W=r.width,t=x=>K.clamp((x-r.left-14)/(W-28),0,1),T=t(e.clientX);playing=false;$('mvPlay').textContent='▶　Play';const hit=move.keys.findIndex(k=>Math.abs(k.t-T)*(W-28)<9);line.setPointerCapture(e.pointerId)
  if(hit>=0){at=hit;time=move.keys[at].t;side();draw();let moved=false;const mine=move.keys[at];line.onpointermove=q=>{const v=t(q.clientX);if(!moved&&Math.abs(v-mine.t)*(W-28)<4)return;if(!moved){note();moved=true}const lo=(move.keys[at-1]?.t??-.01)+.01,hi=(move.keys[at+1]?.t??1.01)-.01;mine.t=time=K.clamp(v,Math.max(0,lo),Math.min(move.kind==='loop'||move.kind==='walk'?.999:1,hi));draw()};line.onpointerup=()=>{line.onpointermove=line.onpointerup=null;if(moved){move=M.checkMove(move);all()}}}
  else{time=T;draw();line.onpointermove=q=>{time=t(q.clientX);draw()};line.onpointerup=()=>{line.onpointermove=line.onpointerup=null;const j=move.keys.findIndex(k=>Math.abs(k.t-time)<.004);if(j>=0){at=j;side()}}}}
 const play=()=>{playing=!playing;last=0;if(!playing){}$('mvPlay').textContent=playing?'❚❚　Stop':'▶　Play';if(playing)requestAnimationFrame(tick);else draw()}
 let hold=0;function tick(now){if(!playing||closed)return;const dt=last?Math.min(.1,(now-last)/1000):0;last=now;const loops=move.kind==='loop'||move.kind==='walk';if(!loops&&time>=1){hold+=dt;if(hold>.6){time=0;hold=0}}else{time+=dt*speed/move.seconds;if(loops)time%=1;else time=Math.min(1,time)}draw();requestAnimationFrame(tick)}
 const frame=d=>{playing=false;time=K.clamp(time+d/60/move.seconds,0,1);draw()}
 $('mvPlay').onclick=play;$('mvBack').onclick=()=>frame(-1);$('mvFore').onclick=()=>frame(1);$('mvSpeed').onchange=e=>{speed=+e.target.value}
 $('mvLab').ontoggle=()=>{
  $('mvList').style.maxHeight=$('mvLab').open?'16vh':''
  if($('mvLab').open)$('mvLab').scrollIntoView({block:'nearest'})
 }
 for(const id of ['mvHit','mvGore','mvGroup'])$(id).onchange=draw
 for(const [id,field] of [['mvTall','tall'],['mvWidth','girth']])$(id).oninput=e=>{fit[field]=+e.target.value/100;draw()}
 for(const part of ['Top','Bottom'])$('mv'+part).oninput=e=>{(fit.colours??={})[part]=parseInt(e.target.value.slice(1),16);draw()}
 $('mvReset').onclick=()=>{fit={};for(const e of $('mvLab').querySelectorAll('input,select'))if(e.tagName==='SELECT')e.selectedIndex=0;else e.value=e.defaultValue;draw()}
 $('mvWho').onchange=e=>{who=e.target.value;draw()};$('mvOther').onclick=()=>{seed=(seed+1)%2048;draw()};$('mvProp').onchange=e=>change(()=>{move.prop=e.target.value})
 $('mvUndo').onclick=()=>travel(undo,redo);$('mvRedo').onclick=()=>travel(redo,undo)
 const fresh=base=>{let n=base,i=2;while(list.some(m=>m.name===n))n=base.slice(0,20)+' '+i++;return n}
 $('mvNew').onclick=()=>{if(!leave())return;show(blank(fresh('New movement')));saved=''}
 $('mvCopy').onclick=()=>{move.name=fresh(move.name.slice(0,18)+' copy');saved='';all()}
 $('mvName').onchange=e=>{const n=e.target.value.trim();if(M.used[move.name]&&n!==move.name){say('The game looks for '+move.name+' by its name. Copy it to use another');e.target.value=move.name;return}change(()=>{move.name=n})}
 async function save(){try{const isNew=!list.some(m=>m.name===move.name);move=await api('save-move',{move,fresh:isNew});saved=JSON.stringify(move);list=await api('moves');rail();say('Saved '+move.name+'. The game uses it the next time a map is played')}catch(e){say(e.message.replace(/^.*Error: /,''))}}
 $('mvSave').onclick=save
 $('mvDrop').onclick=async()=>{if(!list.some(m=>m.name===move.name)){show(list[0]??blank('New movement'));return}if(!quiet&&!confirm('Remove '+move.name+'? A copy stays in the history folder.'))return;list=await api('remove-move',move.name);show(list[0]??blank('New movement'))}
 const keys=e=>{if(closed||/^(INPUT|SELECT)$/.test(e.target.tagName)&&e.target.type!=='range')return;if(e.key===' '){e.preventDefault();play()}else if(e.ctrlKey&&e.key.toLowerCase()==='z'){e.preventDefault();e.stopPropagation();travel(undo,redo)}else if(e.ctrlKey&&e.key.toLowerCase()==='y'){e.preventDefault();e.stopPropagation();travel(redo,undo)}else if(e.key===','||e.key==='.')frame(e.key===','?-1:1)}
 document.addEventListener('keydown',keys,true);const size=new ResizeObserver(()=>move&&draw());size.observe(canvas)
 const end=()=>{if(closed)return;closed=true;playing=false;size.disconnect();document.removeEventListener('keydown',keys,true);modal.classList.remove('architect','moving');modal.removeEventListener('close',end);if(changed())say('The changes to '+move.name+' were not saved');stage.close()}
 modal.addEventListener('close',end)
 show(list[0]??blank('New movement'));say(list.length+' movements')
 return {show:n=>show(list.find(m=>m.name===n)),view:v=>{view=v;[yaw,pitch]=views[v];rail();draw()},at:t=>{playing=false;time=t;draw()},get move(){return move},change,add,grab:(g,by)=>{note();const d={grip:g,key:copy(key().pose),from:joints()[B[g]],s:M.pose(key().pose,R(),move)};grab(d,by,0,0);move=M.checkMove(move);all()},undo:()=>travel(undo,redo),save,list:()=>list}
}
