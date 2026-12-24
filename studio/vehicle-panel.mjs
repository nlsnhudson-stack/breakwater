// The Make tab for a vehicle: how it drives, its wheels, and vehicles of your
// own that start from this one.
import {settings,driveOf,standard,baseOf,bike} from './vehicles.mjs'
import {vehicles} from './maps.mjs'
const el=(tag,t)=>{const e=document.createElement(tag);if(t!==undefined)e.textContent=t;return e}
// Where a block belongs decides what it does in a crash.
export const parts={Body:1,Bonnet:8,Boot:0,Roof:7,'Left door':4,'Right door':5,'Rear left side':2,'Rear right side':3,Floor:6,Engine:9,'Front left wheel':20,'Front right wheel':21,'Rear left wheel':22,'Rear right wheel':23}
const quick={
 'As built':()=>null,
 'Monster truck':s=>({size:1.7,sizeBack:1.7,tyre:1.8,rise:.75,track:Math.min(5,s.track+.5),power:s.power*3,grip:2,strong:3}),
 'Racer':s=>({power:s.power*2.4,top:Math.min(290,s.top*1.4),grip:2.3,weight:Math.max(.05,s.weight*.8),steer:1.15}),
 'Ram':s=>({weight:Math.min(40,s.weight*2.5),power:s.power*3.2,strong:4}),
 'Drifter':s=>({power:s.power*2,grip:.95,steer:1.6})}
export function vehiclePanel(root,{doc,chosen,made,apply,create,remove,status,drive,save}){
 const v=driveOf(doc),s=standard(baseOf(doc)),line=t=>{const p=el('p',t);root.append(p);return p},title=t=>root.append(el('h3',t))
 const button=(t,id,fn,main,to=root)=>{const b=el('button',t);b.className='wide'+(main?' accent':'');b.id=id;b.onclick=async()=>{try{await fn()}catch(e){status(e.message)}};to.append(b);return b}
 const set=patch=>apply({op:'drive',set:patch})
 const box=(k,to)=>{
  const [label,min,max,step]=settings[k],hold=el('div'),i=el('input');Object.assign(i,{type:'number',id:'drive-'+k,min,max,step,value:+v[k].toFixed(3),title:min+' to '+max+'. As built: '+s[k]})
  i.onchange=()=>{const n=i.valueAsNumber;if(!(n>=min&&n<=max)){i.value=+v[k].toFixed(3);return status(label.split(' / ')[0]+' goes from '+min+' to '+max)}set({[k]:n})}
  const l=el('label',label);l.htmlFor=i.id;hold.append(l,i);to.append(hold)
 }
 const pair=(...ks)=>{const r=el('div');r.className='row';root.append(r);for(const k of ks)box(k,r)}
 title(doc.made!==undefined?doc.name+'  /  Yours':'How it drives')
 line(doc.made!==undefined?'Started as a '+vehicles[baseOf(doc)].toLowerCase()+'. It sounds and is boarded like one.':'Changes reach every '+doc.name+' on every map once saved.')
 const r=el('div');r.className='row';const pick=el('select');pick.id='driveQuick';pick.append(...['Start from a style…',...Object.keys(quick)].map(t=>el('option',t)))
 pick.onchange=()=>{const f=quick[pick.value];if(!f)return;const back={...s};delete back.paint;delete back.traffic
  const next={...back,...f(s)};if(bike(doc))for(const k of ['track','size','sizeBack','rise'])next[k]=s[k]
  for(const k in settings)if(Number.isFinite(next[k])){const [,min,max]=settings[k];if(!(k==='track'&&bike(doc)))next[k]=+Math.max(min,Math.min(max,next[k])).toFixed(3)}
  set(next)}
 r.append(pick);root.append(r)
 pair('weight','power');pair('top','grip');pair('steer','strong')
 const pull=v.power/(v.weight*7);line('0 to 60 mph in about '+(27/Math.max(1.2,Math.min(85,pull))*1.25).toFixed(1)+' s. More weight pushes harder through walls and needs more power.')
 title('Wheels');pair('front','rear');if(!bike(doc))pair('track','tyre');else pair('tyre');pair('size','sizeBack')
 button('Cut the body clear of the wheels','driveArches',()=>apply({op:'arches'}))
 title('Body and driver');pair('rise');pair('seat','lift')
 const paint=el('div');paint.className='row';const c=el('input');c.type='color';c.id='drivePaint';c.value=v.paint;c.onchange=()=>set({paint:c.value});const pl=el('label','Body paint');pl.htmlFor=c.id;paint.append(pl,c);root.append(paint)
 if(chosen.length){
  title('Selected blocks');const p=el('select');p.className='wide';p.id='drivePart';p.append(el('option','Belong to…'),...Object.keys(parts).map(t=>el('option',t)));const now=chosen[0].zone,name=Object.keys(parts).find(k=>parts[k]===now);if(name&&chosen.every(b=>b.zone===now))p.value=name
  p.onchange=()=>{if(p.value in parts)apply({op:'set',where:{ids:chosen.map(b=>b.id)},zone:parts[p.value],part:p.value})};root.append(p);line('The part they come off with in a crash. Wheel blocks turn with the wheel.')
 }
 title('Try it');button('Drive it','drivePlay',drive,true);button(doc.made!==undefined?'Save':'Save for every map','driveSave',save)
 title('Your own vehicles')
 const name=el('input');name.id='makeVehicleName';name.maxLength=28;name.placeholder='Name for a new vehicle';root.append(name)
 const both=el('div');both.className='row';root.append(both)
 button('Copy this one','makeVehicle',()=>create(name.value,false),false,both);if(!bike(doc))button('Bare chassis','makeChassis',()=>create(name.value,true),false,both)
 line('A new vehicle is yours alone. The '+(doc.made!==undefined?doc.name:vehicles[baseOf(doc)].toLowerCase())+' stays as it is. Build on it with the Build and Shape tabs.')
 if(doc.made!==undefined){
  const t=el('label');t.className='row';const i=el('input');i.type='checkbox';i.id='driveTraffic';i.checked=v.traffic;i.style.cssText='width:auto;flex:none';i.onchange=()=>set({traffic:i.checked});t.append(i,el('span','Drives around in traffic on your maps'));root.append(t)
  button('Remove '+doc.name,'removeVehicle',remove)
 }
}
