// Coordinates are relative to a named aircraft node. Moving the node moves the grip.
export function cabinSetup(doc){
 const {height=1,inset=0,stairs=true,rails=[]}=doc.cabinAid??{}
 if(!Number.isFinite(height)||height<.65||height>1||!Number.isFinite(inset)||inset<0||inset>.15||typeof stairs!=='boolean'||!Array.isArray(rails)||rails.length>8)throw Error('Check the cabin grip settings')
 const points=rails.map(({id,offset})=>{
  const b=doc.blocks.find(b=>b.id===id)
  if(!b||!/galley|rail|partition|stairs|bulkhead/i.test(b.part)||!Array.isArray(offset)||offset.length!==3||offset.some(v=>!Number.isFinite(v)||Math.abs(v)>.5))throw Error('Choose a point on a fixed cabin fitting')
  return b.p.map((v,i)=>v+b.s[i]*offset[i])
 })
 return {height,inset,stairs,rails,points}
}

export function cabinPanel(root,doc,selected,update){
 const cfg=cabinSetup(doc)
 const box=document.createElement('details'),title=document.createElement('summary')
 title.textContent='Passenger grips and exits'
 box.open=true;box.append(title);root.append(box)
 const text=t=>{const p=document.createElement('p');p.style.cssText='position:static;line-height:1.4;color:#aebfc9';p.textContent=t;box.append(p);return p}
 const canvas=document.createElement('canvas');canvas.id='cabinMap'
 const double=doc.slot===19
 canvas.width=580;canvas.height=double?336:174
 canvas.style.cssText='position:static;inset:auto;height:auto;width:100%;display:block;background:#111b23;margin:10px 0;border-radius:6px'
 box.append(canvas)
 const chosen=new Set(selected().map(b=>b.id))
 const seats=doc.blocks.filter(b=>b.part==='Passenger seat')
 const stations=doc.blocks.filter(b=>/^(Door|Stairs)$/.test(b.part))
 const z=[...seats,...stations].map(b=>b.p[2]),near=Math.min(...z,0)-1,far=Math.max(...z,1)+1
 const x=v=>25+530*(v-near)/(far-near)
 const ctx=canvas.getContext('2d')
 const map=()=>{
  ctx.clearRect(0,0,580,canvas.height);ctx.font='bold 20px sans-serif'
  for(let level=0;level<=(double?1:0);level++){
   const centre=93+level*158,here=v=>!double||+(v[1]>0)===level
   ctx.fillStyle='#b7c6d3';ctx.fillText(level?'Upper deck':double?'Main deck':'Cabin',18,25+level*158)
   const y=v=>centre+14*v
   for(const b of seats)if(here(b.p)){
    ctx.fillStyle=chosen.has(b.id)?'#ffbb6d':'#567188'
    ctx.fillRect(x(b.p[2])-4,y(b.p[0])-4,8,8)
   }
   const gate=stations.find(o=>o.part==='Door'),stairs=stations.find(o=>o.part==='Stairs')
   const path=(pts,c)=>{ctx.strokeStyle=c;ctx.lineWidth=4;ctx.beginPath();for(const [u,v] of pts)ctx.lineTo(x(u),y(v));ctx.stroke()}
   if(gate&&!level){
    path([[far-1,0],[gate.p[2],0],[gate.p[2],gate.p[0]]],'#71e2be')
    ctx.fillStyle='#71e2be';ctx.fillRect(x(gate.p[2])-5,y(gate.p[0])-5,10,10)
   }
   if(stairs&&double){
    const a=stairs.p[2]-stairs.s[2]/2,b=a+stairs.s[2]
    ctx.fillStyle=cfg.stairs?'#589aaf':'#984c43';ctx.fillRect(x(a),centre-6,x(b)-x(a),12)
    if(level&&cfg.stairs)path([[near+1,0],[a-.8,0],[a-.8,1.27],[b+.7,1.27],[b+.7,0],[b,0]],'#71e2be')
   }
   for(const p of cfg.points)if(here(p)){ctx.fillStyle='#ffc060';ctx.beginPath();ctx.arc(x(p[2]),y(p[0]),6,0,Math.PI*2);ctx.fill()}
  }
 }
 map()
 text('Plan view. Nose left. Green marks the nominal exit route, blue the stairs and gold your grips. Damage is checked in play.')
 const status=text('Seat backs follow the aircraft seats. Select one fixed galley, stair, rail or partition for an extra grip.')
 function save(){
  const {height,inset,stairs,rails}=cfg
  update(structuredClone({height,inset,stairs,rails}))
 }
 function slider(name,obj,key,min,max,step){
  const label=document.createElement('label'),r=document.createElement('input'),o=document.createElement('output')
  Object.assign(r,{type:'range',min,max,step,value:obj[key]})
  const refresh=()=>{obj[key]=+r.value;o.textContent=(+r.value).toFixed(2)}
  r.oninput=refresh;r.onchange=()=>{refresh();save()};refresh()
  label.append(name,r,o);box.append(label)
 }
 slider('Seat back height',cfg,'height',.65,1,.01)
 slider('Inset in metres',cfg,'inset',0,.15,.005)
 if(doc.slot===19){
  const c=document.createElement('input'),l=document.createElement('label')
  c.type='checkbox';c.checked=cfg.stairs;c.onchange=()=>{cfg.stairs=c.checked;save()}
  l.append(c,' Use aft stairs between decks');box.append(l)
 }
 const button=(label,fn)=>{const b=document.createElement('button');b.textContent=label;b.onclick=fn;box.append(b)}
 button('Add grip on selection',()=>{
  const [b,...others]=selected()
  if(!b||others.length||!/galley|rail|partition|stairs|bulkhead/i.test(b.part)||cfg.rails.length>=8){status.textContent='Select one fixed cabin fitting. Up to eight grips per aircraft.';return}
  cfg.rails.push({id:b.id,offset:[b.p[0]<0?.5:-.5,0,0]});save()
 })
 cfg.rails.forEach((g,i)=>{
  const b=doc.blocks.find(b=>b.id===g.id)
  const p=cfg.points[i],reach=Math.max(0,Math.abs(p[0])-.19)
  text(b.part+' '+g.id+' at '+p.map(x=>x.toFixed(2)).join(', ')+' m. '+(reach>.59?'Beyond centre aisle reach.':'Within centre aisle width. Check height.'))
  ;['Across','Height','Along'].forEach((label,j)=>slider(label,g.offset,j,-.5,.5,.01))
  button('Remove grip '+(i+1),()=>{cfg.rails.splice(i,1);save()})
 })
}
