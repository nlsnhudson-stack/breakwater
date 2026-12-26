import {aircraft,openAir,packAir,saveAir,resetAir,placeAircraft} from './air.mjs'
import fs from 'node:fs'
import {check,project,xyz,materials} from './model.mjs'
import {vehicles,mapVehicle,madeLimit,setMade} from './maps.mjs'
import {driveRecord,driveOf,proportions,wheelHub,madeName,bareChassis,isWheel} from './vehicles.mjs'
import {shapeBlocks,checkShape} from './vehicle-shapes.mjs'
import {trainDocs,carriages,setCarriages} from './trains.mjs'
const cars=[10,12,17,11,9,13,14,15],names=['London taxi','Double-decker bus','Police car','Hatchback','Estate','Delivery van','Sports car','Pickup','Ocean liner','Freighter','Trawler','Meridian']
export const fleet=names.map((label,i)=>({label,file:i<8?'vehicle-'+cars[i]:'vessel-'+(i-8),slot:i,car:i<8}))
fleet.push(...aircraft.map((label,i)=>({label:label??'',slot:i+12,file:'air'+i,air:true,...(label?{}:{gone:true})})))
// The vehicles on the maps. There is one of each, and every copy on every map
// is that one. A changed vehicle is kept on the shelf and used from then on.
export const shelf=(process.env.STUDIO_VEHICLES??'library/vehicles')+'/'
// The engine's own first shapes are in motor-N. Studio's, made of smaller blocks,
// are in car-N and stand in for them on every map. A vehicle saved before those
// were made has no doc.look, and still belongs to the first set.
fleet.push(...vehicles.map((label,i)=>({label,slot:mapVehicle+i,file:'motor-'+i,fine:'car-'+i,car:true,map:true})))
// Vehicles of your own. Each keeps the number it was given, so taking one away
// never turns another on a saved map or in a saved game into something else.
const madeShelf=shelf+'made/'
export function madeList(){
 if(!fs.existsSync(madeShelf))return []
 return fs.readdirSync(madeShelf).filter(f=>f.endsWith('.json')).map(f=>{const d=JSON.parse(fs.readFileSync(madeShelf+f,'utf8'));return {name:d.name,number:d.made,base:d.slot-mapVehicle,traffic:!!d.drive?.traffic}}).sort((a,b)=>a.number-b.number)
}
const madeFile=name=>madeShelf+madeName(name)+'.json'
export function openMade(name){const f=madeFile(name);if(!fs.existsSync(f))throw Error('There is no vehicle called '+name);return check(JSON.parse(fs.readFileSync(f,'utf8')))}
// A new vehicle starts as a copy of the one on screen, or as its bare chassis.
export function newVehicle(from,name,bare){
 if(!(from?.slot>=mapVehicle))throw Error('Start from a map vehicle')
 const list=madeList();name=madeName(name,list.map(v=>v.name))
 if(carriages.some(v=>v.toLowerCase()===name.toLowerCase()))throw Error('There is already a carriage called '+name)
 if(from.made>=madeLimit)throw Error('A carriage runs on rails. Start from a map vehicle')
 const number=[...Array(madeLimit).keys()].find(n=>!list.some(v=>v.number===n));if(number===undefined)throw Error('There is room for '+madeLimit+' vehicles of your own')
 let d=structuredClone({...from,name,made:number});if(bare)d=bareChassis(d);writeVehicle(d,madeFile(name));return d
}
export function removeVehicle(name){
 const f=madeFile(name);if(!fs.existsSync(f))throw Error('There is no vehicle called '+name)
 fs.mkdirSync(shelf+'history',{recursive:true});fs.renameSync(f,shelf+'history/'+name+'-'+Date.now()+'.json');return madeList()
}
function writeVehicle(d,f){
 packFleet(d);fs.mkdirSync(shelf+'history',{recursive:true});fs.mkdirSync(madeShelf,{recursive:true})
 if(fs.existsSync(f))fs.copyFileSync(f,shelf+'history/'+d.name+'-'+Date.now()+'.json')
 fs.writeFileSync(f+'.tmp',JSON.stringify(d));fs.renameSync(f+'.tmp',f);return f
}
export const changedVehicles=()=>vehicles.map((v,i)=>i).filter(i=>fs.existsSync(shelf+vehicles[i]+'.json'))
// The carriages of trains. Every train on every map is made of these six.
const trainShelf=shelf+'trains/'
let railway;const plainTrains=()=>railway??=trainDocs({mapVehicle,first:madeLimit,check})
// Parts of a carriage by name, where the car names would be wrong.
const carriageParts={0:'Back end',1:'Body',2:'Rear left doors',3:'Rear right doors',4:'Front left doors',5:'Front right doors',8:'Front end',9:'Nose',12:'Left windows',13:'Right windows',20:'Front left wheels',21:'Front right wheels',22:'Rear left wheels',23:'Rear right wheels'}
const named=d=>{for(const b of d.blocks)if(/^\d+$/.test(b.part))b.part=carriageParts[b.part]??zones[b.part]??'Body';return d}
export function openTrain(name,original=false){
 const i=carriages.indexOf(name);if(i<0)throw Error('There is no carriage called '+name)
 const f=trainShelf+name+'.json';return !original&&fs.existsSync(f)?named(check(JSON.parse(fs.readFileSync(f,'utf8')))):named(structuredClone(plainTrains()[i]))
}
export const changedTrains=()=>carriages.filter(n=>fs.existsSync(trainShelf+n+'.json')).map(n=>openTrain(n))
export function resetTrain(name){
 const d=openTrain(name,true),f=trainShelf+name+'.json';if(fs.existsSync(f)){fs.mkdirSync(shelf+'history',{recursive:true});fs.renameSync(f,shelf+'history/'+name+'-'+Date.now()+'.json');setCarriages(changedTrains())}return d
}
// Tell everything that draws a map what is on the shelves.
export function fillShelves(){setMade(madeList());setCarriages(changedTrains())}
export function saveVehicle(d){
 if(d.made>=madeLimit){const name=carriages[d.made-madeLimit];if(!name||d.slot!==mapVehicle+10)throw Error('This is not a carriage');fs.mkdirSync(trainShelf,{recursive:true});const f=writeVehicle({...d,name},trainShelf+name+'.json');setCarriages(changedTrains());return f}
 if(fleet[d.slot]?.air)return saveAir(check(d))
 const name=vehicles[d.slot-mapVehicle];if(!name)throw Error('This is not a map vehicle')
 if(d.made!==undefined){const now=madeList().find(v=>v.name===d.name);if(now?.number!==d.made)throw Error('This vehicle was removed. Make it again under a new name');return writeVehicle(d,madeFile(d.name))}
 return writeVehicle({...d,name},shelf+name+'.json')
}
// Put the original back. The changed one stays in the history folder.
export function resetVehicle(slot){
 if(typeof slot==='string')return resetTrain(slot)
 if(fleet[slot]?.air)return resetAir(slot-12)
 const name=vehicles[slot-mapVehicle],f=shelf+name+'.json';if(!name)throw Error('This is not a map vehicle')
 if(fs.existsSync(f)){fs.mkdirSync(shelf+'history',{recursive:true});fs.renameSync(f,shelf+'history/'+name+'-'+Date.now()+'.json')}
 return openFleet(slot)
}
// The files the engine reads when a map starts.
// The shapes go in map-vehicle-N.dat and the way they drive in map-cars.bin.
// One on screen that is not saved yet can stand in for its saved self.
export function placeVehicles(dir,only,now){
 if(!only)placeAircraft(dir)
 const docs=new Map((only??changedVehicles()).map(i=>[i,openFleet(mapVehicle+i)]))
 if(!only)for(const v of madeList())docs.set(vehicles.length+v.number,openMade(v.name))
 for(const d of carriages.map(n=>openTrain(n)))docs.set(vehicles.length+d.made,d)
 if(now)docs.set(now.made!==undefined?vehicles.length+now.made:now.slot-mapVehicle,now)
 for(let i=0;i<vehicles.length+madeLimit+carriages.length;i++){const f=dir+'/map-vehicle-'+i+'.dat';if(docs.has(i))fs.writeFileSync(f,packFleet(docs.get(i)).out);else if(vehicles[i])fs.copyFileSync('assets/car-'+i+'.dat',f);else if(fs.existsSync(f))fs.unlinkSync(f)}
 const f=dir+'/map-cars.bin',head=Buffer.alloc(16);head.write('BWVS',0,'latin1');head.writeUInt32LE(2,4);head.writeUInt32LE(docs.size,8)
 if(docs.size)fs.writeFileSync(f,Buffer.concat([head,...[...docs].map(([i,d])=>driveRecord(d,openFleet(d.slot,true,d.look!==2),i))]));else if(fs.existsSync(f))fs.unlinkSync(f)
 return docs.size
}
// A block added by hand belongs to the part it touches or stands nearest to.
function nearestZone(b,rows){
 let best=1,far=Infinity
 for(const o of rows){if(o.zone===undefined||o.zone>=10)continue;let q=0;for(let i=0;i<3;i++)q+=Math.max(0,Math.abs(b.p[i]-o.p[i])-(b.s[i]+o.s[i])/2)**2;if(q<far){far=q;best=o.zone}}
 return best
}
const zones=['Boot','Cabin','Rear left','Rear right','Left door','Right door','Floor','Roof','Bonnet','Engine','Rear glass','Windscreen','Left window','Right window','Left pane','Right pane','16','17','18','19','Front left wheel','Front right wheel','Rear left wheel','Rear right wheel']
export function openFleet(i,original=false,first=false){
 if(i>=12&&i<mapVehicle)return openAir(i-12,original)
 if(!fleet[i])throw Error('Unknown vehicle')
 if(i>=mapVehicle&&!original&&fs.existsSync(shelf+fleet[i].label+'.json'))return check(JSON.parse(fs.readFileSync(shelf+fleet[i].label+'.json','utf8')))
 const m=fleet[i],fine=m.fine&&!first,data=fs.readFileSync('assets/'+(fine?m.fine:m.file)+'.dat'),d=project(m.label),stride=m.car?60:32
 if(fine)d.look=2
 // Shaped corners follow the blocks: see packFleet.
 const shaped=m.car&&data.length>8&&data.readUInt32LE(data.length-4)===0x444e4542?data.readUInt32LE(data.length-8):0,end=shaped?60*shaped:data.length
 d.slot=i;d.origin=[0,0,0]
 for(let j=0;j<end;j+=stride){
 let p=xyz(k=>data.readFloatLE(j+4*k)),s=xyz(k=>data.readFloatLE(j+12+4*k)*(m.car?2:1)),v=data.readUInt32LE(j+(m.car?52:24)),mat=m.car?((v>>>24)&15):data[j+28]
 let color='#'+(v&0xffffff).toString(16).padStart(6,'0')
 const zone=m.car?data[j+44]:0
 let part=m.car?zones[zone]:'Y '+(Math.floor(p[1]/3)*3)+' m / '+materials[mat]
 const b={id:(fine?'c':'f')+j/stride,p,s,part,color,mat,zone,rake:m.car?data.readFloatLE(j+40):0}
 if(fine){b.coat=data.readInt32LE(j+48);if(data[j+55]&128)b.tag=1;const n=xyz(k=>data.readFloatLE(j+24+4*k));if(zone<20&&n.some(v=>v))b.n=n
 const o=end+j/stride*76,kind=shaped?data[o+72]:0;if(kind){b.c=[...Array(24)].map((_,k)=>data.readInt16LE(o+2*k));b.cn=[...Array(24)].map((_,k)=>data.readInt8(o+48+k));if(kind===2)b.loose=1;if(data[o+73])b.skip=data[o+73]}}
 d.blocks.push(b)
 }
 return check(d)
}
// A body for this vehicle from the shaper, on the wheels it has now.
// Chassis, engine and load come from the engine's first shape.
export function shapeVehicle(d,shape={}){
 const base=d.slot-mapVehicle;if(!vehicles[base])throw Error('Only a map vehicle has a body to shape')
 const data=fs.readFileSync('assets/motor-'+base+'.dat'),old=openFleet(d.slot,true,true).blocks.map((b,j)=>({...b,coat:data.readInt32LE(60*j+48),...(data[60*j+55]&128?{tag:1}:{})}))
 const rise=d.drive?.rise??0,made=shapeBlocks(base,old,d.drive,shape).map((b,j)=>{const {id,part,...rest}=b;return {...rest,id:'c'+j,part:zones[b.zone],p:[b.p[0],b.p[1]+(b.zone<20?rise:0),b.p[2]]}})
 const {shape:was,...rest}=d;return check({...rest,look:2,...(Object.keys(shape).length?{shape}:{}),blocks:made,next:1})
}
// A new body on a vehicle being edited. Axles, track and driver keep their place
// in it. Blocks added by hand stay; the body they were added to is made afresh.
export function reshape(d,shape){
 const base=d.slot-mapVehicle,a=proportions(base,d.shape),b=proportions(base,shape),v=driveOf(d),drive={...d.drive},put=(k,x)=>{if(Math.abs(x-v[k])>1e-6)drive[k]=+x.toFixed(4)}
 checkShape(base,shape);put('front',v.front*b.l/a.l);put('rear',v.rear*b.l/a.l);put('seat',v.seat*b.l/a.l);if(b.track!==a.track)put('track',Math.max(.1,v.track+2*(b.track-a.track)))
 const own=d.blocks.filter(b=>b.id.startsWith('u')&&!b.from),made=shapeVehicle({...d,...(Object.keys(drive).length?{drive}:{})},shape)
 if(made.blocks.length+own.length>8192)throw Error('That is more blocks than a vehicle can have. Use a larger smallest block')
 return check({...made,blocks:[...made.blocks,...own],next:d.next})}
// Write Studio's standard vehicles again after a change to vehicle-shapes.mjs.
export function buildFleet(){
 return vehicles.map((label,i)=>{const d=shapeVehicle({name:label,format:1,origin:[0,0,0],next:1,slot:mapVehicle+i,look:2,blocks:[]});fs.writeFileSync('assets/car-'+i+'.dat',packFleet(d).out);return {label,blocks:d.blocks.length}})
}
export function packFleet(d){
 check(d)
 if(d.slot>=12&&d.slot<mapVehicle)return packAir(d)
 const m=fleet[d.slot],src=d.ship||d.look===2?Buffer.alloc(0):fs.readFileSync('assets/'+m.file+'.dat'),stride=m.car?60:32
 if(!d.blocks.length||d.blocks.length>(m.car?8192:32000))throw Error('Model capacity exceeded')
 const out=Buffer.alloc(stride*d.blocks.length)
 d.blocks.forEach((b,i)=>{
 const o=i*stride,own=b.from??b.id,from=own.startsWith('f')?Number(own.slice(1))*stride:-1
 if(from>=0&&from<src.length)src.copy(out,o,from,from+stride)
 for(let k=0;k<3;k++){
 out.writeFloatLE(b.p[k],o+4*k);out.writeFloatLE(b.s[k]/(m.car?2:1),o+12+4*k)}
 let c=parseInt(b.color.slice(1),16)
 if(m.car){
 const zone=b.zone??(m.map?nearestZone(b,d.blocks):1)
 if(!Number.isInteger(zone)||zone<0||zone>23)throw Error('Invalid vehicle zone')
 out.writeInt32LE(zone,o+44)
 if(m.map&&(from<0||d.drive))(isWheel({zone})?from<0||['front','rear','track','size','sizeBack'].some(k=>d.drive?.[k]!==undefined)?wheelHub(d,zone):[]:[0,0,0,0]).forEach((v,k)=>out.writeFloatLE(v,o+24+4*k))
 out.writeUInt32LE(c+((out[o+55]&240)|(b.mat===5?5:4))*16777216,o+52)
 if(m.map&&from<0){
 out.writeFloatLE(b.rake??0,o+40)
 if(b.n&&!isWheel({zone}))b.n.forEach((v,k)=>out.writeFloatLE(v,o+24+4*k))
 if(b.coat!==undefined&&b.coat!==8)out.writeInt32LE(b.coat,o+48)
 if(b.tag)out[o+55]|=128
 }
 if(b.mat===5)out.writeInt32LE(8,o+48)
 else if(out[o+48]===8||from===-1&&(b.coat===undefined||b.coat===8))out.writeInt32LE(3,o+48)
 }else{out.writeUInt32LE(c+out[o+27]*16777216,o+24);out[o+28]=b.mat;if(d.ship&&b.shell)out[o+29]|=8}
 })
 // How each block's corners are shaped, for the engine (Bend in street_cells.inc).
 if(m.map&&d.blocks.some(b=>b.c)){
 const n=d.blocks.length,more=Buffer.alloc(76*n+8);more.writeUInt32LE(n,76*n);more.writeUInt32LE(0x444e4542,76*n+4)
 d.blocks.forEach((b,i)=>{if(!b.c)return;const o=76*i;b.c.forEach((v,k)=>more.writeInt16LE(v,o+2*k));b.cn.forEach((v,k)=>more.writeInt8(v,o+48+k));more[o+72]=b.loose?2:1;more[o+73]=b.skip??0})
 return {out:Buffer.concat([out,more]),filename:'vehicle.dat',options:''}
 }
 return {out,filename:m.car?'vehicle.dat':'vessel.dat',options:m.map?'':m.car?' --studio-car='+cars[d.slot]+' --studio-slot='+d.slot:' --studio-ship='+(d.slot-8)}
}

setCarriages(changedTrains())
