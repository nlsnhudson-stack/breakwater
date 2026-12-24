import {aircraft,openAir,packAir} from './air.mjs'
import fs from 'node:fs'
import {check,project,xyz,materials} from './model.mjs'
import {vehicles,mapVehicle} from './maps.mjs'
const cars=[10,12,17,11,9,13,14,15],names=['London taxi','Double-decker bus','Police car','Hatchback','Estate','Delivery van','Sports car','Pickup','Ocean liner','Freighter','Trawler','Meridian']
export const fleet=names.map((label,i)=>({label,file:i<8?'vehicle-'+cars[i]:'vessel-'+(i-8),slot:i,car:i<8}))
fleet.push(...aircraft.map((label,i)=>({label,slot:i+12,file:'air'+i,air:true})))
// The vehicles on the maps. There is one of each, and every copy on every map
// is that one. A changed vehicle is kept on the shelf and used from then on.
export const shelf='library/vehicles/'
fleet.push(...vehicles.map((label,i)=>({label,slot:mapVehicle+i,file:'motor-'+i,car:true,map:true})))
export const changedVehicles=()=>vehicles.map((v,i)=>i).filter(i=>fs.existsSync(shelf+vehicles[i]+'.json'))
export function saveVehicle(d){
 const name=vehicles[d.slot-mapVehicle],f=shelf+name+'.json';if(!name)throw Error('This is not a map vehicle')
 packFleet(d);fs.mkdirSync(shelf+'history',{recursive:true})
 if(fs.existsSync(f))fs.copyFileSync(f,shelf+'history/'+name+'-'+Date.now()+'.json')
 fs.writeFileSync(f+'.tmp',JSON.stringify({...d,name}));fs.renameSync(f+'.tmp',f);return f
}
// Put the original back. The changed one stays in the history folder.
export function resetVehicle(slot){
 const name=vehicles[slot-mapVehicle],f=shelf+name+'.json';if(!name)throw Error('This is not a map vehicle')
 if(fs.existsSync(f)){fs.mkdirSync(shelf+'history',{recursive:true});fs.renameSync(f,shelf+'history/'+name+'-'+Date.now()+'.json')}
 return openFleet(slot)
}
// The files the engine reads when a map starts.
export function placeVehicles(dir,only){
 const changed=new Set(only??changedVehicles())
 vehicles.forEach((v,i)=>{const f=dir+'/map-vehicle-'+i+'.dat';if(changed.has(i))fs.writeFileSync(f,packFleet(openFleet(mapVehicle+i)).out);else if(fs.existsSync(f))fs.unlinkSync(f)})
 return changed.size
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
 const o=i*stride,from=b.id.startsWith('f')?Number(b.id.slice(1))*stride:-1
 if(from>=0&&from<src.length)src.copy(out,o,from,from+stride)
 for(let k=0;k<3;k++){
 out.writeFloatLE(b.p[k],o+4*k);out.writeFloatLE(b.s[k]/(m.car?2:1),o+12+4*k)}
 let c=parseInt(b.color.slice(1),16)
 if(m.car){
 const zone=b.zone??1
 if(!Number.isInteger(zone)||zone<0||zone>23)throw Error('Invalid vehicle zone')
 out.writeInt32LE(zone,o+44)
 out.writeUInt32LE(c+((out[o+55]&240)|(b.mat===5?5:4))*16777216,o+52)
 if(b.mat===5)out.writeInt32LE(8,o+48)
 else if(out[o+48]===8||from===-1)out.writeInt32LE(3,o+48)
 }else{out.writeUInt32LE(c+out[o+27]*16777216,o+24);out[o+28]=b.mat;if(d.ship&&b.shell)out[o+29]|=8}
 })
 return {out,filename:m.car?'vehicle.dat':'vessel.dat',options:m.map?'':m.car?' --studio-car='+cars[d.slot]+' --studio-slot='+d.slot:' --studio-ship='+(d.slot-8)}
}

