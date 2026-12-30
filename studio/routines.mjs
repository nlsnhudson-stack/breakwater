import fs from 'node:fs'
import path from 'node:path'
import {poses,wear} from './posts.mjs'

// Read just the placement index and the post trailer. Never load the terrain or meshes.
export function roster(file){
 const fd=fs.openSync(file,'r')
 try{
  const size=fs.fstatSync(fd).size
  function read(at,n){
   if(at<0||n<0||n>64000000||at+n>size)throw Error('Invalid map index')
   const b=Buffer.alloc(n)
   if(fs.readSync(fd,b,0,n,at)!==n)throw Error('Incomplete map')
   return b
  }
  const h=read(0,104),parts=h.readUInt32LE(12),count=h.readUInt32LE(16),tail=read(size-12,12)
  if(h.readUInt32LE()!==0x31575742||tail.readUInt32LE()!==0x54534f50)throw Error('Pack this map with Studio first')
  const t=read(104,20*(parts+count)),start=tail.readUInt32LE(8),end=size-12-4*(parts+1),data=read(start,end-start),index=read(end,4*(parts+1))
  const buildings=new Map(),byId=new Map()
  for(let i=0;i<count;i++){
   const o=20*(parts+i),code=t.readUInt32LE(o+16),owner=code&524287
   if(owner<70000||owner>=95000)continue
   const part=t.readUInt32LE(o),x=t.readFloatLE(o+4),z=t.readFloatLE(o+12)
   const first=index.readUInt32LE(part*4),last=index.readUInt32LE(part*4+4)
   const b={owner,x:Math.round(x),z:Math.round(z),doors:t.readUInt32LE(part*20+4),posts:[],desks:0,cooks:0}
   for(let j=first;j<last;j++){
    const at=j*10,job=data[at+8],pose=poses[data[at+7]&31]
    if(job&128||wear[job]==='child'||!['sit','type','cook','chat','wait','browse','lounge','phone'].includes(pose))continue
    const desk=pose==='type'&&wear[job]==='smart'
    if(desk)b.desks++
    if(pose==='cook')b.cooks++
    const id=(owner-70000)*65536+j-first+1
    const p={id,owner,pose,desk,y:data.readInt16LE(at+2),x:data.readInt16LE(at),z:data.readInt16LE(at+4)}
    b.posts.push(p);byId.set(id,p)
   }
   if(b.posts.length)buildings.set(owner,b)
  }
  return {buildings,byId,rows:h.readUInt32LE(8),count}
 }finally{fs.closeSync(fd)}
}
export function validate(plan,map){
 const ids=new Set(),seats=new Set(),whole=Number.isInteger
 if(!Array.isArray(plan.people)||plan.people.length>128||!whole(plan.peak)||plan.peak<10||plan.peak>90)throw Error('Choose 10 to 90 percent and at most 128 residents')
 for(const p of plan.people){
  if(!whole(p.id)||p.id<1||p.id>2048||ids.has(p.id))throw Error('Choose a different person')
  ids.add(p.id)
  if(![p.start,p.end,p.lunch].every(whole)||p.start<6||p.end>22||p.start>=p.lunch||p.lunch+1>=p.end)throw Error('Leave time to work before and after lunch')
  for(const k of ['home','work','stop']){
   const id=p[k];if(k==='stop'&&id===0)continue
   const a=map.byId.get(id)
   if(!a||!whole(id)||seats.has(id))throw Error('A place is missing or already reserved')
   if(k==='work'?!a.desk:k==='home'?!['sit','lounge'].includes(a.pose):a.desk||a.owner!==map.byId.get(p.work).owner||Math.abs(a.y-map.byId.get(p.work).y)>60)throw Error('Choose a home seat, an office desk and an optional break on the same floor')
   seats.add(id)
  }
 }
 return plan
}
// Check local furniture and world placement as well as the ordinal. Other
// buildings can be refurnished without invalidating a household.
export function anchors(plan,map){
 return plan.people.map(p=>[p.home,p.work,p.stop].map(id=>{
  if(!id)return null
  const a=map.byId.get(id)
  if(!a)return false
  const b=map.buildings.get(a.owner)
  return [b.x,b.z,a.x,a.y,a.z,a.pose]
 }))
}
export function matches(plan,map){
 return map.count===plan.count&&(plan.anchors?
  anchors(plan,map).every((places,i)=>places.every((a,k)=>{
   const b=plan.anchors[i]?.[k]
   return a===null?b===null:!!a&&!!b&&a[0]===b[0]&&a[1]===b[1]&&a[5]===b[5]&&Math.hypot(a[2]-b[2],a[3]-b[3],a[4]-b[4])<=7
  })):map.rows===plan.rows)
}
export function encode(plan,map){
 validate(plan,map)
 const words=[0x31544653,map.rows,map.count,plan.peak,plan.people.length]
 for(const p of plan.people)words.push(p.id,p.home,p.work,p.stop,p.start,p.end,p.lunch)
 const buf=Buffer.alloc(words.length*4)
 words.forEach((v,i)=>buf.writeUInt32LE(v,i*4))
 return buf
}
export function placeRoutines(dir,file='library/routines.json',mapFile=path.join(dir,'map.bwworld')){
 if(!fs.existsSync(file)||!fs.existsSync(mapFile))return
 const plan=JSON.parse(fs.readFileSync(file)),map=roster(mapFile)
 const f=path.join(dir,'routines.bin')
 if(!matches(plan,map)){
  if(fs.existsSync(f))fs.unlinkSync(f)
  return
 }
 fs.writeFileSync(f+'.partial',encode(plan,map));fs.renameSync(f+'.partial',f)
}
