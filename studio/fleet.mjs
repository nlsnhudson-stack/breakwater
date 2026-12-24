import {aircraft,openAir,packAir} from './air.mjs'
import fs from 'node:fs'
import {check,project,xyz,materials} from './model.mjs'
import {vehicles,mapVehicle,madeLimit} from './maps.mjs'
import {driveRecord,wheelHub,madeName,bareChassis,isWheel} from './vehicles.mjs'
const cars=[10,12,17,11,9,13,14,15],names=['London taxi','Double-decker bus','Police car','Hatchback','Estate','Delivery van','Sports car','Pickup','Ocean liner','Freighter','Trawler','Meridian']
export const fleet=names.map((label,i)=>({label,file:i<8?'vehicle-'+cars[i]:'vessel-'+(i-8),slot:i,car:i<8}))
fleet.push(...aircraft.map((label,i)=>({label,slot:i+12,file:'air'+i,air:true})))
// The vehicles on the maps. There is one of each, and every copy on every map
// is that one. A changed vehicle is kept on the shelf and used from then on.
export const shelf=(process.env.STUDIO_VEHICLES??'library/vehicles')+'/'
fleet.push(...vehicles.map((label,i)=>({label,slot:mapVehicle+i,file:'motor-'+i,car:true,map:true})))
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
export function saveVehicle(d){
 const name=vehicles[d.slot-mapVehicle];if(!name)throw Error('This is not a map vehicle')
 if(d.made!==undefined){const now=madeList().find(v=>v.name===d.name);if(now?.number!==d.made)throw Error('This vehicle was removed. Make it again under a new name');return writeVehicle(d,madeFile(d.name))}
 return writeVehicle({...d,name},shelf+name+'.json')
}
// Put the original back. The changed one stays in the history folder.
export function resetVehicle(slot){
 const name=vehicles[slot-mapVehicle],f=shelf+name+'.json';if(!name)throw Error('This is not a map vehicle')
 if(fs.existsSync(f)){fs.mkdirSync(shelf+'history',{recursive:true});fs.renameSync(f,shelf+'history/'+name+'-'+Date.now()+'.json')}
 return openFleet(slot)
}
// The files the engine reads when a map starts.
// The shapes go in map-vehicle-N.dat and the way they drive in map-cars.bin.
// One on screen that is not saved yet can stand in for its saved self.
export function placeVehicles(dir,only,now){
 const docs=new Map((only??changedVehicles()).map(i=>[i,openFleet(mapVehicle+i)]))
 if(!only)for(const v of madeList())docs.set(vehicles.length+v.number,openMade(v.name))
 if(now)docs.set(now.made!==undefined?vehicles.length+now.made:now.slot-mapVehicle,now)
 for(let i=0;i<vehicles.length+madeLimit;i++){const f=dir+'/map-vehicle-'+i+'.dat';if(docs.has(i))fs.writeFileSync(f,packFleet(docs.get(i)).out);else if(fs.existsSync(f))fs.unlinkSync(f)}
 const f=dir+'/map-cars.bin',head=Buffer.alloc(16);head.write('BWVS',0,'latin1');head.writeUInt32LE(1,4);head.writeUInt32LE(docs.size,8)
 if(docs.size)fs.writeFileSync(f,Buffer.concat([head,...[...docs].map(([i,d])=>driveRecord(d,openFleet(d.slot,true),i))]));else if(fs.existsSync(f))fs.unlinkSync(f)
 return docs.size
}
// A block added by hand belongs to the part it touches or stands nearest to.
function nearestZone(b,rows){
 let best=1,far=Infinity
 for(const o of rows){if(o.zone===undefined||o.zone>=10)continue;let q=0;for(let i=0;i<3;i++)q+=Math.max(0,Math.abs(b.p[i]-o.p[i])-(b.s[i]+o.s[i])/2)**2;if(q<far){far=q;best=o.zone}}
 return best
}
const zones=['Boot','Cabin','Rear left','Rear right','Left door','Right door','Floor','Roof','Bonnet','Engine','Rear glass','Windscreen','Left window','Right window','Left pane','Right pane','16','17','18','19','Front left wheel','Front right wheel','Rear left wheel','Rear right wheel']
export function openFleet(i,original=false){
 if(i>=12&&i<mapVehicle)return openAir(i-12)
 if(!fleet[i])throw Error('Unknown vehicle')
 if(i>=mapVehicle&&!original&&fs.existsSync(shelf+fleet[i].label+'.json'))return check(JSON.parse(fs.readFileSync(shelf+fleet[i].label+'.json','utf8')))
 const m=fleet[i],data=fs.readFileSync('assets/'+m.file+'.dat'),d=project(m.label),stride=m.car?60:32
 d.slot=i;d.origin=[0,0,0]
 for(let j=0;j<data.length;j+=stride){
 let p=xyz(k=>data.readFloatLE(j+4*k)),s=xyz(k=>data.readFloatLE(j+12+4*k)*(m.car?2:1)),v=data.readUInt32LE(j+(m.car?52:24)),mat=m.car?((v>>>24)&15):data[j+28]
 let color='#'+(v&0xffffff).toString(16).padStart(6,'0')
 const zone=m.car?data[j+44]:0
 let part=m.car?zones[zone]:'Y '+(Math.floor(p[1]/3)*3)+' m / '+materials[mat]
 d.blocks.push({id:'f'+j/stride,p,s,part,color,mat,zone,rake:m.car?data.readFloatLE(j+40):0})
 }
 return check(d)
}
export function packFleet(d){
 check(d)
 if(d.slot>=12&&d.slot<mapVehicle)return packAir(d)
 const m=fleet[d.slot],src=d.ship?Buffer.alloc(0):fs.readFileSync('assets/'+m.file+'.dat'),stride=m.car?60:32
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
 if(b.mat===5)out.writeInt32LE(8,o+48)
 else if(out[o+48]===8||from===-1)out.writeInt32LE(3,o+48)
 }else{out.writeUInt32LE(c+out[o+27]*16777216,o+24);out[o+28]=b.mat;if(d.ship&&b.shell)out[o+29]|=8}
 })
 return {out,filename:m.car?'vehicle.dat':'vessel.dat',options:m.map?'':m.car?' --studio-car='+cars[d.slot]+' --studio-slot='+d.slot:' --studio-ship='+(d.slot-8)}
}

