'use strict'
// London build-time converter. The executable needs only the flat output.
const fs = require('node:fs')
const path = require('node:path')
const crypto = require('node:crypto')
const data = path.resolve(__dirname,'./assets/data')
const destination = path.join(__dirname,'run','london.bin')
const temporary = destination + '.' + process.pid + '.partial'
const reportPath = path.join(__dirname,'map-evidence.json')
const file = name=>path.join(data,name)
const json = name=>JSON.parse(fs.readFileSync(file(name),'utf8'))
const assert = (ok,label)=>{if(!ok)throw new Error(label)}
const materials = ['concrete','earth','asphalt','brick','steel','glass','wood','prop','foliage']
const bits = {post:256,interior:512,street:1024,plant:2048,permanent:4096,lift:8192,visual:16384}
const stride=36, cap=350000000
const report={data,inputs:{},stride,materials,bits,segments:[],extents:{},checks:{},notes:[
 'Little-endian centres XYZ, full XYZ dimensions in metres, 0xRRGGBB, owner times 100 plus level, flags. Zero-based file indices.',
 'City bytes are unchanged, including signed shear in the upper 16 flag bits. Lift rows retain their virtual addresses. Ground uses the original physical layers. No replacement bed or solid water plane.',
 'Room and street rows expand from 32 bytes. Rotated fittings and highway trims use the enclosing collision boxes of the original runtime for both drawing and collision.',
 'Trees retain both individual stem boxes and 18 crown volumes per rotated instance. Rooted grass uses a single non-colliding coloured clump per source entry.',
 'This is static box data. It does not bake animated water, services, lighting, traffic, scripted actors, special meshes, tapered roof shading or texture atlases.'
]}
function digest(name,limit=Infinity){
 const h=crypto.createHash('sha256'),b=Buffer.allocUnsafe(1048576)
 const fd=fs.openSync(name,'r')
 try{
  for(let left=limit;left>0;){
   const got=fs.readSync(fd,b,0,Math.min(left,b.length))
   if(!got)break
   h.update(b.subarray(0,got));left-=got
  }
 }finally{fs.closeSync(fd)}
 return h.digest('hex')
}
for(const name of ['city.bin','lifts.bin','streets.bin','streets.json','rooms.bin','rooms.json','highways.bin','highways.json','grove.json','trees1.json','landscape.bin','land.bin']){
 const sha256=digest(file(name))
 report.inputs[name]={bytes:fs.statSync(file(name)).size,sha256}
}
const streetIndex=json('streets.json'), roomIndex=json('rooms.json'), highwayIndex=json('highways.json')
const land=fs.readFileSync(file('landscape.bin'))
assert(land.toString('ascii',0,4)==='TUR1' && land.subarray(4,36).toString('hex')===report.inputs['city.bin'].sha256 &&
 land.subarray(36,68).toString('hex')===report.inputs['streets.bin'].sha256,'Ground-cover source mismatch')
assert(streetIndex.exposure.city===report.inputs['city.bin'].sha256 && streetIndex.exposure.streets===report.inputs['streets.bin'].sha256,'Street bake mismatch')
function chunks(name,size,visit){
 const fd=fs.openSync(name,'r'),b=Buffer.allocUnsafe(size*32768)
 try{
  const total=fs.fstatSync(fd).size
  assert(total%size===0,'Incomplete record in '+name)
  for(let start=0;start<total;start+=b.length){
   const len=Math.min(total-start,b.length)
   for(let n=0;n<len;){
    const got=fs.readSync(fd,b,n,len-n,start+n)
    assert(got>0,'Short read '+name)
    n+=got
   }
   visit(b,len,start/size)
  }
 }finally{fs.closeSync(fd)}
}
const output=Buffer.allocUnsafe(32768*stride)
let out,cursor=0,count=0
function flush(){
 for(let offset=0;offset<cursor;)offset+=fs.writeSync(out,output,offset,cursor-offset)
 cursor=0
}
function emit(x,y,z,sx,sy,sz,rgb,g,flags){
 if(cursor===output.length)flush()
 output.writeFloatLE(x,cursor);output.writeFloatLE(y,cursor+4);output.writeFloatLE(z,cursor+8)
 output.writeFloatLE(sx,cursor+12);output.writeFloatLE(sy,cursor+16);output.writeFloatLE(sz,cursor+20)
 output.writeUInt32LE(rgb,cursor+24);output.writeUInt32LE(g,cursor+28);output.writeUInt32LE(flags>>>0,cursor+32)
 cursor+=stride;count++
}
function segment(name,expected,convert){
 const first=count
 convert()
 flush()
 assert(count-first===expected,name+' count mismatch')
 assert(count*stride<cap,'Map exceeds target size')
 report.segments.push({name,first,count:count-first,byteOffset:first*stride})
 console.log(name,count-first,'rows at',first)
}
function source(name,flag){
 segment(name,report.inputs[name].bytes/stride,()=>chunks(file(name),stride,(b,len)=>{
  if(flag)for(let i=0;i<len;i+=stride)b.writeUInt32LE((b.readUInt32LE(i+32)|flag)>>>0,i+32)
  for(let k=0;k<len;)k+=fs.writeSync(out,b,k,len-k)
  count+=len/stride
 }))
}
function detail(name,expected,flags,size){
 segment(name,expected,()=>chunks(file(name),size,(b,len)=>{
  for(let i=0;i<len;i+=size){
   let sx=b.readFloatLE(i+12),sy=b.readFloatLE(i+16),sz=b.readFloatLE(i+20)
   const mark=b.readUInt32LE(i+24)
   let group=0
   if(flags===bits.interior)group=b.readUInt32LE(i+28)
   else{
    const yaw=b.readFloatLE(i+28),tilt=size===36?b.readInt16LE(i+34)/4096:0
    // abs(Ry(-yaw)*Rz(tilt))*size, as in streets.gd and highways.gd.
    const c=Math.abs(Math.cos(yaw)),s=Math.abs(Math.sin(yaw))
    const ct=Math.abs(Math.cos(tilt)),st=Math.abs(Math.sin(tilt))
    const width=ct*sx+st*sy
    sy=st*sx+ct*sy
    sx=c*width+s*sz
    sz=s*width+c*sz
   }
   emit(b.readFloatLE(i),b.readFloatLE(i+4),b.readFloatLE(i+8),sx,sy,sz,mark&0xffffff,group,(mark>>>24)|flags)
  }
 }))
}
// Fit crown regions by recursively splitting on the lowest combined
// surface area. Keep both trunk segments exact. Average pigments by
// original leaf volume, with a small inset to preserve crown gaps.
function crown(nodes){
 const min=[Infinity,Infinity,Infinity], max=min.map(v=>-v)
 let weight=0,r=0,g=0,b=0
 for(const n of nodes){
  const w=n[3]*n[4]*n[5]
  weight+=w;r+=w*(n[6]>>16);g+=w*((n[6]>>8)&255);b+=w*(n[6]&255)
  for(let j=0;j<3;j++){
   min[j]=Math.min(min[j],n[j]-n[j+3]*.5)
   max[j]=Math.max(max[j],n[j]+n[j+3]*.5)
  }
 }
 const p=min.map((q,i)=>(max[i]+q)*.5),s=min.map((q,i)=>max[i]-q)
 const col=(Math.round(r/weight)<<16)|(Math.round(g/weight)<<8)|Math.round(b/weight)
 return {nodes,score:(s[0]*s[1]+s[1]*s[2]+s[2]*s[0])*nodes.length,row:[...p,...s.map(v=>v*.94),col,8]}
}
function treeKit(kit){
 const clumps=[crown(kit.parts.filter(p=>p[7]===8))]
 while(clumps.length<18){
  clumps.sort((a,b)=>b.score-a.score)
  const {nodes}=clumps.shift()
  let best=Infinity,split
  for(let axis=0;axis<3;axis++){
   nodes.sort((a,b)=>a[axis]-b[axis])
   for(let k=1;k<nodes.length;k++){
    if(nodes[k][axis]===nodes[k-1][axis])continue
    const l=crown(nodes.slice(0,k)),r=crown(nodes.slice(k))
    if(l.score+r.score<best){best=l.score+r.score;split=[l,r]}
   }
  }
  assert(split,'Cannot subdivide tree kit')
  clumps.push(...split)
 }
 return [...kit.parts.slice(0,2),...clumps.map(g=>g.row)]
}
function vegetation(){
 const trees=json('trees1.json'),kits=json('grove.json').map(treeKit)
 segment('trees1.json',trees.length*20,()=>{
  for(const [x,y,z,scale,kit,t] of trees){
   const c=[1,0,-1,0][t&3],s=[0,1,0,-1][t&3]
   for(const [u,v,w,a,b,d,rgb,code] of kits[kit])
    emit(x+(c*u+s*w)*scale,y+v*scale,z+(c*w-s*u)*scale,(s?d:a)*scale,b*scale,(s?a:d)*scale,rgb,0,bits.plant|code)
  }
 })
 const start=76+land.readUInt32LE(68),pages=land.readUInt32LE(72)
 let off=start+pages*8
 const srgb=v=>Math.round(255*(1.055*Math.pow(v,1/2.4)-.055))
 segment('landscape.bin',(land.length-off)/6,()=>{
  for(let page=0;page<pages;page++){
   const key=land.readUInt32LE(start+8*page),n=land.readUInt32LE(start+8*page+4)
   const x=(key%1024-512)*24,z=((key>>10)-512)*24
   for(let j=0;j<n;j++,off+=6){
    const h=land[off+3]/440, kind=land[off+4], seed=land[off+5]/255
    const y=land[off+2]*.001-.007, width=(.63+.96*h)*(.13+.10*seed)
    const green=(srgb(.132+.151*seed)<<16)|(srgb(.238+.106*seed)<<8)|srgb(.043+.043*seed)
    const tint=kind>=3&&seed>.84?[0xf8efcd,0xf2c33a,0xa781ba][Math.min(2,kind-3)]:green
    emit(x+land[off]*.1,y+h*.5,z+land[off+1]*.1,width,h,width*(.61+.37*seed),tint,0,bits.visual|bits.plant|8)
   }
  }
  assert(off===land.length,'Landscape table overflow')
 })
}
function inspect(){
 const proposed=[
  ['Outdoor diagnostic',481,1416,549,1348],
  ['Requested location',526,1424,549,1348],
  ['Between towers',549.7,1347.61,493,1335],
  ['Westminster street',-267,155,-260,191],
  ['Westminster plaza',-243,223,-260,191],
  ['Clock base',-260,191,-260,191],
  ['London street',624,348,624,310]
 ].map(([label,x,z,targetX,targetZ])=>({label,x,z,targetX,targetZ,layers:[],close:[]}))
 const owners=new Set(),levels=new Set(),details=new Set(),upper=new Map()
 const wanted=new Set([10749,10750,10751,10754,10755,11292,203])
 const counts=materials.map(()=>0)
 let maxOwner=0,posts=0,visual=0,sheared=0,large=0
 let left=Infinity,base=Infinity,front=Infinity,right=-Infinity,top=-Infinity,back=-Infinity
 let longest=0,longestRow=0
 chunks(temporary,36,(b,len,offset)=>{
  for(let i=0;i<len;i+=36){
   const x=b.readFloatLE(i),y=b.readFloatLE(i+4),z=b.readFloatLE(i+8)
   const w=b.readFloatLE(i+12),h=b.readFloatLE(i+16),d=b.readFloatLE(i+20)
   const rgb=b.readUInt32LE(i+24),group=b.readUInt32LE(i+28),flags=b.readUInt32LE(i+32)
   const code=flags&255,owner=Math.floor(group/100),row=offset+i/36
   if(!(w>0&&h>0&&d>0&&Number.isFinite(x+y+z+w+h+d))||rgb>0xffffff||code>8||owner>65535)throw Error('Invalid row '+row+' in '+JSON.stringify([x,y,z,w,h,d,rgb,group,flags]))
   counts[code]++
   if(flags&bits.post)posts++
   if(flags>>>16)sheared++
   if(flags&bits.visual)visual++
   const x0=x-w*.5,x1=x+w*.5,y0=y-h*.5,y1=y+h*.5,z0=z-d*.5,z1=z+d*.5
   left=Math.min(left,x0);base=Math.min(base,y0);front=Math.min(front,z0)
   right=Math.max(right,x1);top=Math.max(top,y1);back=Math.max(back,z1)
   if(Math.max(w,d)>longest){longest=Math.max(w,d);longestRow=row}
   if(Math.max(w,d)>64)large++
   if(owner){
    owners.add(owner)
    maxOwner=Math.max(maxOwner,owner)
    if(flags&(bits.interior|bits.lift))details.add(group)
    else levels.add(group)
    if(wanted.has(owner)){
     if(!upper.has(owner))upper.set(owner,{owner,rows:0,posts:0,floors:new Set(),extents:[x0,y0,z0,x1,y1,z1]})
     const e=upper.get(owner),r=e.extents
     e.rows++;e.posts+=Number(Boolean(flags&bits.post));e.floors.add(group%100)
     r[0]=Math.min(r[0],x0);r[1]=Math.min(r[1],y0);r[2]=Math.min(r[2],z0)
     r[3]=Math.max(r[3],x1);r[4]=Math.max(r[4],y1);r[5]=Math.max(r[5],z1)
    }
   }
   if(y0>3.5||y1< -8.5||(flags&bits.visual))continue
   for(const p of proposed){
    if(p.x<x0-.4||p.x>x1+.4||p.z<z0-.4||p.z>z1+.4)continue
    const sample={row,group,code,rgb,center:[x,y,z],size:[w,h,d],extents:[x0,y0,z0,x1,y1,z1]}
    if(p.x>=x0&&p.x<=x1&&p.z>=z0&&p.z<=z1)p.layers.push(sample)
    p.close.push(sample)
   }
  }
 })
 for(const p of proposed){
  const walk=p.layers.filter(r=>r.extents[4]<=.7).sort((a,b)=>b.extents[4]-a.extents[4])[0]
  assert(walk,'No floor at '+p.label)
  p.y=walk.extents[4]
  p.eye=[p.x,p.y+1.7,p.z]
  p.obstacles=p.close.filter(r=>r.extents[4]>p.y+.10&&r.extents[1]<p.y+1.93)
  delete p.close
  console.log(p.label,p.x,p.y.toFixed(3),p.z,'obstructions',p.obstacles.length)
 }
 const missing=[...details].filter(g=>!levels.has(g))
 report.checks={rows:count,physical:count-visual,visual,posts,sheared,largeOver64m:large,longest,longestRow,counts,owners:owners.size,maxOwner,levels:levels.size,detailLevels:details.size,missing}
 report.extents=[left,base,front,right,top,back]
 report.diagnostics=[...upper.values()].map(h=>({...h,floors:[...h.floors].sort((a,b)=>a-b)}))
 report.locations=proposed
 report.file={path:destination,bytes:fs.statSync(temporary).size,sha256:digest(temporary)}
 assert(report.file.bytes===count*stride,'Wrong file length')
 assert(digest(temporary,report.inputs['city.bin'].bytes)===report.inputs['city.bin'].sha256,'City prefix changed')
 report.checks.cityPrefix=true
 console.log(count,'rows',report.file.bytes,'bytes',owners.size,'owners',missing.length,'unresolved detail floors')
}
fs.mkdirSync(path.dirname(destination),{recursive:true})
try {
 out=fs.openSync(temporary,'wx')
 try{
  source('city.bin',0)
  source('lifts.bin',bits.lift)
  detail('streets.bin',streetIndex.boxes,bits.street,32)
  detail('rooms.bin',roomIndex.count,bits.interior,32)
  detail('highways.bin',highwayIndex.count,bits.street,36)
  vegetation()
 }finally{fs.closeSync(out)}
 inspect()
 fs.renameSync(temporary,destination)
 fs.writeFileSync(reportPath,JSON.stringify(report,null,2)+'\n')
 console.log(report.file.sha256)
} catch(error) {
 if(out!==undefined&&fs.existsSync(temporary))fs.unlinkSync(temporary)
 throw error
}
