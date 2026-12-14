'use strict'
// Compile the London grove, matching each detailed branch to the editable
// proxy from map.cjs. Positions, scale, rotation and grass roots are original.
const fs=require('fs'), path=require('path')
const base=path.join(__dirname,'./assets/data'), out=path.join(__dirname,'run')
const read=s=>fs.readFileSync(path.join(base,s)), json=s=>JSON.parse(read(s))
const report=require('./map-evidence.json'), segment=s=>report.segments.find(t=>t.name===s)
const trees=json('trees1.json'), kits=json('grove.json'), land=read('landscape.bin')
const grass=segment('landscape.bin'), grove=segment('trees1.json')
if(grove.count!==trees.length*20||grove.first+grove.count!==grass.first)throw Error('Mismatched grove')
const n=land.readUInt32LE(72), start=76+land.readUInt32LE(68), rr=start+n*8
if(rr+grass.count*6!==land.length)throw Error('Mismatched roots')
const data=Buffer.alloc(32*1024*1024)
let o=0,seed=1903
const u=x=>{data.writeUInt32LE(x>>>0,o);o+=4}, f=x=>{data.writeFloatLE(x,o);o+=4}
const rand=()=>((seed=(Math.imul(seed,1664525)+1013904223)>>>0)/4294967296)
const {cos,sin,hypot,atan2}=Math
const tint=(rgb,k)=>[16,8,0].reduce((c,s)=>c|(Math.min(255,Math.round((rgb>>s&255)*k))<<s),0)
const city=fs.openSync(path.join(out,'london.bin'),'r'), rows=[], desc=[]
for(let k=0;k<kits.length;k++){
 const kit=kits[k], idx=trees.findIndex(t=>t[4]===k), [x0,y0,z0,m,,rot]=trees[idx]
 const c=[1,0,-1,0][rot&3],s=[0,1,0,-1][rot&3]
 const sample=Buffer.alloc(36*20)
 if(fs.readSync(city,sample,0,sample.length,36*(grove.first+idx*20))!==sample.length)throw Error('Tree read')
 const proxies=Array.from({length:20},(_,i)=>{
  const a=i*36,x=(sample.readFloatLE(a)-x0)/m,z=(sample.readFloatLE(a+8)-z0)/m
  return [c*x-s*z,(sample.readFloatLE(a+4)-y0)/m,c*z+s*x]
 })
 function owner(x,y,z){
  let best=1e9,slot=2
  for(let j=2;j<20;j++){
   const [a,b,c]=proxies[j],d=(x-a)**2+(y-b)**2+(z-c)**2
   if(d<best){best=d;slot=j}
  }
  return slot
 }
 const levels=[[],[],[]]
 function part(level,x,y,z,w,h,d,rgb,mat,yaw,tilt,parent){
  levels[level].push([x,y,z,w*.5,h*.5,d*.5,rgb,mat|2048,yaw,tilt,parent])
 }
 function limb(start,end,width,color,slot,level){
  const [x,y,z]=start,dx=end[0]-x,dy=end[1]-y,dz=end[2]-z
  part(level,x+dx*.5,y+dy*.5,z+dz*.5,hypot(dx,dy,dz)+width*.5,width,width,color,6,atan2(-dz,dx),atan2(dy,hypot(dx,dz)),slot)
 }
 seed=1903+k*331
 const bark=kit.parts[0][6],pine=k===2
 const lean=[(rand()-.5)*.72,(rand()-.5)*.65]
 const spine=y=>[lean[0]*(Math.max(y,0)/kit.height)**1.49+.078*sin(y*1.22),y,lean[1]*(Math.max(y,0)/kit.height)**1.49+.049*sin(y*1.22)]
 const trunk=[-.04,.19,.76,1.41,2.25,kit.height*.49,kit.height*.68,kit.height*.81,kit.height*.944]
 for(let i=1;i<trunk.length;i++){
  const a=spine(trunk[i-1]),b=spine(trunk[i]),th=kit.trunk*[0,1.3,1.06,.92,.8,.67,.44,.31,.16][i]
  limb(a,b,th,tint(bark,.89+rand()*.19),i<7?0:1,0)
 }
 for(let i=0;i<6;i++){
  const a=i*1.0472+k*.17
  limb(spine(.49),[cos(a)*kit.trunk*1.14,-.018,sin(a)*kit.trunk*1.14],kit.trunk*.34,bark,0,1)
 }
 function spray(x,y,z,w,hue,angle,rise,slot,level){
  part(level,x,y,z,w,w*(pine?.145:.284),w*(.53+rand()*.25),tint(hue,.81+rand()*.31),8,-angle,rise,slot)
  for(let j=0;j<4;j++){
   const a=angle+j*2.4,t=w*(.23+rand()*.32)
   part(2,x+t*cos(a),y+(.26*rand()-.11)*w,z+t*sin(a),w*.42,w*.078,w*.21,tint(hue,.93+rand()*.37),8,-a,rise+.45*rand()-.22,slot)
  }
 }
 if(pine){
  for(let t=0;t<7;t++)for(let i=0;i<12;i++){
   const a=i*Math.PI/6+t*1.32,y=1.99+t*1.05+rand()*.61-.21,l=kit.radius*(1.-t*.132)*(.79+.41*rand())
   const p=spine(y),x=p[0]+cos(a)*l*.64,z=p[2]+sin(a)*l*.64,j=owner(x,y,z)
   limb(p,[x,y-.07,z],.043,bark,j,1)
   spray(x,y,z,l*1.18,tint(0x3b734c,.84+t*.071),a,rand()*.49-.31,j,i%2)
  }
 }else for(let i=2;i<kit.far;i+=2){
  const [x,y,z,width,,,rgb]=kit.parts[i],r=width*(.446+rand()*.126),p=[x,y,z],j=owner(x,y,z),a=i*1.2+rand()*.92-.46
  const b=spine(Math.max(kit.clear-.4,y-1.48)),knee=[b[0]*.45+x*.55,b[1]*.45+y*.55-.18,b[2]*.45+z*.55]
  limb(b,knee,kit.trunk*.37,bark,j,0);limb(knee,p,kit.trunk*.19,bark,j,0)
  for(let t=0;t<18;t++){
   const u=t*2.39996+a,d=t<6?.4:.85,w=r*(t<6?1.38+rand()*.74:.68+.48*rand())
   const px=x+r*cos(u)*d,py=y+(rand()-.38)*r*(t<6?.91:1.6),pz=z+r*sin(u)*d
   const node=owner(px,py,pz),tone=t%3?rgb:kit.parts[i+1][6]
   if(t>=6&&t%3===0)limb(knee,[px,py,pz],kit.trunk*.093,bark,node,1)
   spray(px,py,pz,w,tone,u,rand()*1.1-.34,node,t<6?0:1)
  }
 }
 desc.push([rows.length,levels[0].length,levels[0].length+levels[1].length,levels.flat().length])
 rows.push(...levels.flat())
}
fs.closeSync(city)
;[0x314e5254,grove.first,trees.length,grass.first,grass.count,kits.length,rows.length,n].forEach(u)
for(const [x,y,z,m,k,r] of trees){[x,y,z,m].forEach(f);u(k);u(r&3)}
for(const d of desc)d.forEach(u)
for(const row of rows){row.slice(0,6).forEach(f);u(row[6]);u(row[7]);f(row[8]);f(row[9]);u(row[10])}
let p=0
for(let i=0;i<n;i++){
 const key=land.readUInt32LE(start+i*8),count=land.readUInt32LE(start+i*8+4)
 u(key);u(p);u(count);p+=count
}
for(let j=0;j<grass.count;j++){data[o++]=land[rr+j*6+4];data[o++]=land[rr+j*6+5]}
const mask=read('land.bin')
if(mask.length!==4096*4096||p!==grass.count)throw Error('Ground cover mismatch')
mask.copy(data,o);o+=mask.length
fs.writeFileSync(path.join(out,'terrain.bin'),data.subarray(0,o))
console.log({bytes:o,trees:trees.length,kits:kits.length,shapes:rows.length,grass:p,pages:n})
