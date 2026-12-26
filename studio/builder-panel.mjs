// The Make tab: whole buildings, facades, furnished rooms and single objects,
// all from one settings object that can be changed again later.
import {roadPieces,defaults,limits,normal,buildingStyles,originals,styles,rooms,objects,schemeNames,sides,fitWall,colours,doorways,flats,looks,titled,civics,ends,endable} from './construct.mjs'
import {centreLines,edgeLines,lampChoices} from './roads.mjs'
import {relief,grade,standard} from './relief.mjs'
import {bounds} from './model.mjs'
import {masters,masterOf,ownKeys,specOf} from './masters.mjs'
const kinds=['Building','Facade','Room','Object'],names={Building:buildingStyles,Facade:Object.keys(styles),Room:Object.keys(rooms),Object:Object.keys(objects),Road:Object.keys(roadPieces)}
const pick={Building:'style',Facade:'style',Room:'room',Object:'object',Road:'piece'}
const ownNames={look:'front',scheme:'colours',title:'name',floors:'floors',ends:'end walls'}
const labels={w:'Width / m',h:'Height / m',seats:'Seats',levels:'Shelves',size:'Size / m',wide:'Bays'}
// A linked copy about to be added: which master, and its own settings.
let stock
let draft=defaults('Building','Victorian terrace'),place='This project',facing=0,active,activeDoc
const el=(tag,t)=>{const e=document.createElement(tag);if(t!==undefined)e.textContent=t;return e}
export function builderPanel(root,{doc,chosen,plots,apply,build,status,library}){
 const line=t=>{const p=el('p',t);root.append(p);return p},title=t=>root.append(el('h3',t))
 const button=(t,id,fn,main)=>{const b=el('button',t);b.className='wide'+(main?' accent':'');b.id=id;b.onclick=()=>{try{fn()}catch(e){status(e.message)}};root.append(b);return b}
 if(doc.slot!=null){line('Open a building, a street asset or a new project to use these tools.');return}
 const made=Object.values(doc.recipes??{}).filter(r=>r.op==='construct')
 // Editing continues on the last item made or selected, until another is started.
 if(activeDoc!==doc.name){activeDoc=doc.name;active=made.length===1?made[0].instance:undefined}
 const current=made.find(r=>chosen.length?chosen[0].instance===r.instance:active===r.instance)
 if(current)active=current.instance
 const create=op=>{const before=new Set(made.map(r=>r.instance));active=undefined;const next=apply(op,true);active=Object.keys(next?.recipes??{}).find(k=>next.recipes[k].op==='construct'&&!before.has(k));redraw(next)}
 if(stock&&!masterOf(stock.master))stock=undefined
 const link=current?(current.master&&masterOf(current.master)?current:undefined):stock
 let spec=link?specOf(link):current?{...current.spec}:draft
 const own=link&&ownKeys(spec),may=k=>!own||own.includes(k)
 const change=(patch,fresh)=>{
  try{
   if(link){
    if(current)apply({op:'rebuild',instance:current.instance,own:patch},true);else{stock={...stock,own:{...stock.own,...patch}};redraw()}
    return
   }
   const next=normal(fresh??{...spec,...patch})
   if(current)apply({op:'rebuild',instance:current.instance,spec:next},true);else{draft=next;redraw()}
  }catch(e){status(e.message);redraw()}
 }
 const redraw=(now=doc)=>{root.replaceChildren();builderPanel(root,{doc:now,chosen:now===doc?chosen:[],plots,apply,build,status,library})}
 const select=(label,id,items,value,fn)=>{
  const s=el('select');s.id=id;s.className='wide'
  for(const v of items){const [key,text]=Array.isArray(v)?v:[v,v],o=el('option',text);o.value=key;s.append(o)}
  s.value=String(value);s.onchange=()=>fn(s.value);root.append(el('label',label),s);return s
 }
 const number=(label,id,value,[min,max,step=.1],fn)=>{
  const i=el('input');Object.assign(i,{type:'number',id,min,max,step,value:+(+value).toFixed(3)})
  i.onchange=()=>fn(i.valueAsNumber);root.append(el('label',label+'   /   '+min+' to '+max),i);return i
 }
 const keep=(label,note,what)=>{
  const i=el('input');i.id='masterName';i.maxLength=60;i.placeholder='Name for the master';root.append(el('label',label),i)
  button(label,'masterKeep',()=>library.make(i.value.trim(),what));line(note)
 }
 const master=doc.masterFor
 if(master){
  title('Master: '+master);line('Everything in this project is part of the master. Save it and every linked copy follows the next time its project opens.')
  button('Save the master','masterSave',()=>library.update(),true);root.append(el('hr'))
 }
 title(link?(current?'Linked copy of ':'New copy of ')+link.master:current?'Edit '+(spec.style??spec.room??spec.piece??objects[spec.object].label).toLowerCase():'Make something new')
 if(link&&current){
  line('The master decides how it is built. '+(own.length?'This copy has its own '+own.map(k=>ownNames[k]).join(', ').replace(/, ([^,]*)$/,' and $1')+'. ':'')+'Hand edits stay with this copy.')
  button('Edit the master','masterEdit',()=>library.open(link.master));button('Unlink this copy','masterUnlink',()=>{apply({op:'unlink',instance:current.instance},true)})
 }else if(current)line('Changes rebuild it straight away and replace any hand edits to its parts. Undo brings them back.')
 else{
  const tabs=el('div');tabs.className='row tabs';tabs.id='makeKind'
  for(const k of kinds){const b=el('button',k);b.classList.toggle('on',!stock&&k===spec.kind);b.onclick=()=>{stock=undefined;draft=defaults(k,names[k][0]);redraw()};tabs.append(b)}
  if(masters().length){const b=el('button','Masters');b.id='makeMasters';b.classList.toggle('on',!!stock);b.onclick=()=>{stock={master:masters()[0].name,own:{}};redraw()};tabs.append(b)}
  root.append(tabs)
 }
 if(link){if(!current){
  select('Master','makeMaster',masters().map(m=>m.name),link.master,v=>{stock={master:v,own:{}};redraw()})
  button('Edit the master','masterEdit',()=>library.open(link.master))
 }}else{
 if(spec.kind==='Road')line('A square of road, 17 m a side. Maps put these together. Changing this master changes every road square that uses it.')
 else{const key=pick[spec.kind],choices=spec.kind==='Object'?names.Object.map(k=>[k,objects[k].group+' · '+objects[k].label]).sort((a,b)=>a[1].localeCompare(b[1])):names[spec.kind]
 select(spec.kind==='Object'?'Object':spec.kind==='Room'?'Room':'Style','makeStyle',choices,spec[key],v=>{
  const next=defaults(spec.kind,v)
  // Keep whatever still makes sense when only the style changes.
  if(current&&spec.kind!=='Object'){next.seed=spec.seed;if(spec.kind==='Room')Object.assign(next,{width:spec.width,depth:spec.depth,height:spec.height,shell:spec.shell,doorSide:spec.doorSide,windowSide:spec.windowSide});else{const m=spec.kind==='Building'?limits(v,next.interior).width:[4,30];next.width=Math.min(m[1],Math.max(m[0],spec.width))}}
  change({},next)
 })}
 }
 if(spec.kind==='Building'||spec.kind==='Facade'){
  const m=spec.kind==='Building'?limits(spec.style,spec.interior):{width:[4,30],floors:[1,12]}
  if(may('width'))number('Width in metres','makeWidth',spec.width,m.width,v=>change({width:v}))
  if(may('floors'))number('Floors','makeFloors',spec.floors,[...m.floors,1],v=>change({floors:v}))
  if(spec.kind==='Facade'&&may('height'))number('Storey height in metres','makeHeight',spec.height,[2.6,4.5,.02],v=>change({height:v,...(styles[spec.style].shop?{}:{ground:Math.max(2.8,v)})}))
  // One interior, several fronts: this changes the outside only.
  if(spec.style===flats&&may('look')){select('Front','makeLook',Object.keys(looks),spec.look,v=>change({look:v,scheme:looks[v].scheme}));line(looks[spec.look].note[0].toUpperCase()+looks[spec.look].note.slice(1)+'. The rooms inside stay the same.')}
  select('Colours','makeScheme',schemeNames.map((n,i)=>[i,n]),spec.scheme,v=>change({scheme:+v}))
  const swatch=el('div');swatch.className='row makeSwatch';for(const c of ['wall','relief','stone','joinery','door'])swatch.append(Object.assign(el('span'),{style:'background:#'+colours(spec)[c].toString(16).padStart(6,'0'),title:c}));root.append(swatch)
  if(!originals.includes(spec.style)){
   if(spec.style!==flats&&may('door'))select('Front door','makeDoor',doorways(spec.kind,spec.style),spec.door,v=>change({door:v}))
   if(titled(spec.style)&&may('title')){const i=el('input');i.id='makeTitle';i.maxLength=18;i.value=spec.title;i.onchange=()=>change({title:i.value});root.append(el('label',spec.style===flats||civics[spec.style]?'Name over the entrance':'Shop name'),i)}
  }
  if(endable(spec)&&may('ends'))select('Finished end walls','makeEnds',[['None','None: houses stand on both sides'],['Left','Left end'],['Right','Right end'],['Both','Both: stands alone']],spec.ends??'None',v=>change({ends:v}))
  if(spec.kind==='Building'&&may('interior'))select('Inside','makeInterior',(originals.includes(spec.style)?['Bell Street','Empty']:spec.style===flats||civics[spec.style]?['Furnished','Empty']:['Furnished','Bell Street','Empty']).map(v=>[v,{Furnished:'New furnished rooms','Bell Street':'Original Bell Street rooms',Empty:'Empty shell'}[v]]),spec.interior,v=>change({interior:v}))
 }else if(link){}else if(spec.kind==='Road'){
  select('Centre line','makeCentre',centreLines,spec.centre,v=>change({centre:v}));if(roadPieces[spec.piece].open.length===2)select('Lines along the kerb','makeEdge',edgeLines,spec.edge,v=>change({edge:v}))
  select('Street lamps','makeLamps',lampChoices,spec.lamps,v=>change({lamps:v}))
  if(spec.piece==='Straight')select('Trees','makeTrees',[['yes','A tree on each side'],['no','None']],spec.trees?'yes':'no',v=>change({trees:v==='yes'}))
  for(const [k,t] of [['surface','Road surface'],['paving','Pavement'],['kerb','Kerb stones']]){const i=Object.assign(el('input'),{type:'color',id:'make-'+k,value:'#'+spec[k].toString(16).padStart(6,'0')});i.onchange=()=>change({[k]:parseInt(i.value.slice(1),16)});root.append(el('label',t),i)}
  line('Lamps, trees and shelters are masters of their own. They appear on the map, not here.')
 }else if(spec.kind==='Room'){
  number('Width in metres','makeWidth',spec.width,[1.5,20],v=>change({width:v}));number('Depth in metres','makeDepth',spec.depth,[1.5,20],v=>change({depth:v}));number('Height in metres','makeHeight',spec.height,[2.3,5],v=>change({height:v}))
  select('Door wall','makeDoor',sides,spec.doorSide,v=>change({doorSide:v}));select('Window wall','makeWindow',[...sides,'None'],spec.windowSide,v=>change({windowSide:v}))
  select('Walls','makeShell',[['yes','Build the walls and floor'],['no','Furniture and finishes only']],spec.shell?'yes':'no',v=>change({shell:v==='yes'}))
 }else {const def=objects[spec.object]
  for(const [k,list] of Object.entries(def.choices??{}))select(def.names?.[k]??k,'make-'+k,list,spec[k],v=>change({[k]:v}))
  for(const [k,range] of Object.entries(def.range??{}))number(def.names?.[k]??labels[k]??k,'make-'+k,spec[k],range,v=>change({[k]:v}))
  if(def.note)line(def.note)
 }
 if(!link){const mix=el('div');mix.className='row';const seed=Object.assign(el('input'),{type:'number',id:'makeSeed',min:0,max:9999,step:1,value:spec.seed});seed.onchange=()=>change({seed:seed.valueAsNumber})
 const next=el('button','Try another');next.id='makeNext';next.onclick=()=>change({seed:(spec.seed+1)%10000});mix.append(seed,next);root.append(el('label',spec.kind==='Road'?'Variation   /   kerb stones and covers':spec.object==='person'?'Which person   /   face, build, hair and clothes':'Variation   /   windows, curtains, furniture and layout'),mix)}
 if(current&&!link&&!master)keep('Save as a master','Copies of a master follow it when it changes, and take almost no room in a saved project.',{instance:current.instance})
 if(current)button('Make something else','makeAnother',()=>{active=undefined;apply(null)})
 if(current)return measure(root,{doc,chosen,line,title,button})
 if(chosen.length&&!master&&!stock){root.append(el('hr'));keep('Make the selection a master','Turns the '+chosen.length+' selected blocks into something you can repeat.',{ids:chosen.map(b=>b.id)})}
 root.append(el('hr'))
 if(spec.kind==='Building'){
  select('Where','makePlace',['This project',...plots.map(p=>[p.plot,'Bell Street plot '+(p.plot-62999)+' · '+p.type.toLowerCase()+' · '+p.width.toFixed(1)+' m wide'])],place,v=>{place=v;redraw()})
  if(place!=='This project'){
   const lot=plots.find(p=>p.plot===+place)
   if(link){if(Math.abs(lot.width-spec.width)>.05)line('This plot is '+lot.width.toFixed(1)+' m wide and the building is '+spec.width.toFixed(1)+' m.')}
   else if(Math.abs(lot.width-spec.width)>.05){line('This plot is '+lot.width.toFixed(1)+' m wide and the building is '+spec.width.toFixed(1)+' m.');button('Fit the width to the plot','makeFit',()=>{const m=limits(spec.style,spec.interior).width;if(lot.width<m[0]||lot.width>m[1])throw Error('This style needs '+m[0]+' to '+m[1]+' m with this interior');change({width:lot.width})})}
   line('Opens a new project with the building standing in place of the original house. The original is not changed.')
   button('Build on this plot','makeBuild',()=>build(+place,normal(spec),stock),true);return measure(root,{doc,chosen,line,title,button})
  }
 }
 const box=chosen.length?bounds(chosen):null
 const at=el('div');at.className='row';const start=box&&spec.kind!=='Facade'?[box.c[0],box.hi[1],box.c[2]]:[0,0,0]
 const p=start.map((v,i)=>{const f=Object.assign(el('input'),{type:'number',step:.05,value:+v.toFixed(3),title:['X','Y','Z'][i]});at.append(f);return f});root.append(el('label','Position   /   X    Y    Z'),at)
 select('Facing','makeTurn',[[0,'Towards +Z'],[1,'Towards +X'],[2,'Towards −Z'],[3,'Towards −X']],facing,v=>facing=+v)
 button(link?'Add a linked copy':'Add '+spec.kind.toLowerCase(),'makeAdd',()=>create({op:'construct',...(link?{master:link.master,own:link.own}:{spec:normal(spec)}),p:p.map(f=>f.valueAsNumber),turn:facing,owner:chosen[0]?.owner}),true)
 if(spec.kind==='Facade'&&!link){
  const b=button('Replace the selected flat wall','makeReplace',()=>{
   const fit=fitWall(chosen,doc.blocks,spec.style)
   create({op:'construct',where:{ids:chosen.map(b=>b.id)},owner:chosen[0].owner,p:fit.p,turn:fit.turn,spec:normal({...spec,...fit.spec})})
  });b.disabled=!chosen.length
  line(chosen.length?'The new front takes the size and direction of the selected wall, then replaces it.':'Select a plain wall first to swap it for a detailed front of the same size.')
 }
 measure(root,{doc,chosen,line,title,button})
}
function measure(root,{doc,chosen,title,line,button}){
 root.append(el('hr'));title('How flat is it?')
 const s=el('select');s.id='reliefSide';s.className='wide';for(const v of ['Front','Rear','Right','Left'])s.append(el('option',v));root.append(s)
 const out=line('Compares a side of the '+(chosen.length?'selection':'asset')+' with the average Bell Street front.');out.id='reliefResult'
 button('Measure against Bell Street','reliefCheck',()=>{
  const r=relief(chosen.length?chosen:doc.blocks,s.value)
  out.textContent=grade(r)+'% of the Bell Street standard. '+r.flat+'% of the wall is flat (Bell Street '+Math.round(standard.flat)+'%), with '+r.depth+' cm average depth (Bell Street '+standard.depth+' cm).'
 })
}
