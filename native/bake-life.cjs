'use strict'
// Convert the authored London venue, transit and Thames data for the native
// player. No source expressions are evaluated as JS or passed to a shell.
const fs=require('node:fs'),path=require('node:path'),crypto=require('node:crypto')
const load=name=>JSON.parse(fs.readFileSync(path.join(__dirname,'assets/data',name+'.json'),'utf8'))
const roles='visitor attendee mp peer audience diner waiter king reception police reading colleague housekeeping barista cooking checkin attendant'.split(' ')
const seats=load('venues'),hosts=load('hosts'),looks=load('venue_looks').matches
if(hosts.some((q,i)=>JSON.stringify(q)!==JSON.stringify(seats[i])))throw Error('Hosts overlap')
if(looks.some(q=>JSON.stringify(q.row)!==JSON.stringify(seats[q.index])))throw Error('Venue look drift')
const river=load('river'),rail=load('rail').routes,residents=load('residents')
const boats=[],points=[],piers=[],lanes=[],parts=[]
const types=['open','launch','clipper','sightseer','tug','barge']
const models=load('river-parts')
function shape(type,id){
 const craft=models[id]
 if(craft.type!==type)throw Error('River model mismatch at '+id)
 parts.push(...craft.parts)
}
for(const lane of river){
 const first=points.length,start=boats.length,stop=piers.length
 let length=0,last
 for(const [x,z] of [...lane.points,lane.points[0]]){
  if(last){let dist=Math.hypot(last[0]-x,last[1]-z);if(dist<.004)continue;length+=dist}
  points.push([x,z,length]);last=[x,z]
 }
 for(const call of lane.calls??[])piers.push([call.s,call.x,call.z,call.heading])
 for(const kind of lane.crafts){
  const index=types.indexOf(kind),piece0=parts.length
  shape(index,boats.length)
  boats.push([lanes.length,index,piece0,parts.length-piece0])
 }
 lanes.push([first,points.length-first,start,boats.length-start,stop,piers.length-stop,length,lane.speed])
}
const out=Buffer.alloc(2**21);let at=0
function u(n){if(!Number.isInteger(n))throw Error('u '+n);out.writeUInt32LE(n>>>0,at);at+=4}
function f(n){if(!Number.isFinite(n))throw Error('f '+n);out.writeFloatLE(n,at);at+=4}
;[0x33464c42,seats.length,lanes.length,points.length,boats.length,parts.length,piers.length,rail.length,residents.length].forEach(u)
for(const [i,[role,x,y,z,yaw,endX=x,endZ=z]] of seats.entries()){
 let trip=Math.hypot(endX-x,endZ-z)/(.82+.06*(i%6))
 let dwell=['cooking','housekeeping','checkin','barista'].includes(role)?6+(i*7.297)%13:4
 let id=roles.indexOf(role),look=looks.findIndex(q=>q.index==i)+1
 if(id<0)throw Error(role)
 ;[x,y,z,yaw,endX,endZ,trip,dwell,(i*5.773)%(2*trip+2*dwell)].forEach(f);u(id+256*look)
}
for(const r of lanes){r.slice(0,6).forEach(u);r.slice(6).forEach(f)}
for(const p of points)p.forEach(f)
for(const r of boats)r.forEach(u)
for(const p of parts){p.slice(0,6).forEach(f);p.slice(6).forEach(u)}
for(const r of piers)r.forEach(f)
for(const r of rail){f(r.speed);f(r.side)}
for(const row of residents)out[at++]=row[0]
function title(s){
 const text=s.toUpperCase().replaceAll('·','-').replaceAll('→','>').replaceAll('←','<')
 if(text.length>=36)throw Error(text)
 out.write(text,at,35,'ascii')
 at+=36
}
for(const route of rail){
 title(route.name)
 const ordered=route.stops.slice().sort((a,b)=>a.point-b.point)
 u(ordered.length)
 for(let i=0;i<16;i++)title(ordered[i]?.name??'')
}
for(const [x,y,z,yaw,pixel,label,colour,stop,line] of load('rail').boards){
 const route=rail.findIndex(r=>r.name===line)
 const station=route<0?-1:rail[route].stops.slice().sort((a,b)=>a.point-b.point).findIndex(q=>q.name===stop)
 if(line&&(route<0||station<0))throw Error('Unknown station '+stop)
 ;[x,y,z,yaw,pixel].forEach(f);u(colour);u(route);u(station);title(label)
}
for(const [lane,s,x,z,yaw,name,y,pull=0] of load('services').bus.sort((a,b)=>a[0]-b[0]||a[1]-b[1])){
 if(name!=='24')throw Error('New bus route name')
 u(lane);[s,x,y,z,-Math.sin(yaw)*pull,Math.cos(yaw)*pull].forEach(f)
}
const result=out.subarray(0,at)
fs.writeFileSync(path.join(__dirname,'run/life.bin'),result)
console.log({seats:seats.length,hostSubset:hosts.length,looks:looks.length,riverLanes:lanes.length,boats:boats.length,parts:parts.length,points:points.length,rail:rail.length,residents:residents.length,bytes:at,sha256:crypto.createHash('sha256').update(result).digest('hex')})

