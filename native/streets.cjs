'use strict'
// Restore Godot runtime additions and support links WITHOUT duplicating the
// main streets.bin pavement stream already converted into london.bin.
const fs=require('fs'), path=require('path'), crypto=require('crypto'), assert=require('assert')
const source=path.join(__dirname,'./assets/data'), out=path.join(__dirname,'run')
const read=name=>fs.readFileSync(path.join(source,name)), json=name=>JSON.parse(read(name))
const row0=4235047, base=9689587
const roads=read('streets.bin'), data=json('streets.json'), links=read('street-links.bin')
const hash=crypto.createHash('sha256').update(roads).digest('hex')
assert(hash===data.exposure.streets&&hash===links.subarray(8,40).toString('hex'))
assert(links.readUInt32LE(0)===0x314c5453&&links.readUInt32LE(4)*32===roads.length)
const sites=[],site=new Map(),seen=new Set(),lamps=[],canopies=[],extras=[]
const end=links.readUInt32LE(40)
for(let i=48;i<end;i+=24+links.readUInt32LE(i+20)*4){
 const e={y:links.readFloatLE(i+4),rows:[]}
 site.set(i,e);sites.push(e)
}
let cursor=end
for(let i=0;i<links.readUInt32LE(44);i++){
 const key=links.readUInt32LE(cursor), offset=links.readUInt32LE(cursor+4), count=links.readUInt32LE(cursor+8)
 const [page,n]=data.table[key]
 assert(offset>=page&&offset+count*32<=page+n*32)
 for(let j=0;j<count;j++){
  const addr=links.readUInt32LE(cursor+12+4*j)
  if(!addr)continue
  const row=row0+offset/32+j
  assert(site.has(addr)&&!seen.has(row))
  seen.add(row);site.get(addr).rows.push(row)
 }
 cursor+=12+4*count
}
assert(cursor===links.length&&sites.length===16383&&seen.size===291360)
const linked=seen.size
// The older six-piece lamps are authored across page boundaries. Match
// their actual bases by pose, even when the shade lies on the next page.
const posts=[],parts=new Map(),coord=(x,z)=>Math.floor(x)+','+Math.floor(z)
const lampShapes=new Map(['421282b-0.34-0.68','421282b-0.18-6.77','4b6924f-0.22-0.14','421282b-0.19-0.16','439454a-0.59-0.27','7fff0ba-0.51-0.12'].map((name,i)=>[name,i]))
for(let i=0;i<roads.length;i+=32){
 const code=roads.readUInt32LE(i+24)
 if(code===0x7fff0ba||code===0x7ffefb2)lamps.push(row0+i/32)
 if(code!==0x421282b&&code!==0x4b6924f&&code!==0x439454a&&code!==0x7fff0ba)continue
 const kind=lampShapes.get(code.toString(16)+'-'+roads.readFloatLE(i+12).toFixed(2)+'-'+roads.readFloatLE(i+16).toFixed(2))
 if(kind===undefined)continue
 const x=roads.readFloatLE(i),z=roads.readFloatLE(i+8),row=row0+i/32
 if(kind===0)posts.push({x,z,row,y:roads.readFloatLE(i+4)-.34,angle:roads.readFloatLE(i+28)})
 else{
  const k=coord(x,z)
  if(!parts.has(k))parts.set(k,[])
  parts.get(k).push({x,z,kind,row})
 }
}
for(const p of posts){
 const rows=[p.row]
 for(let kind=1;kind<=5;kind++){
  const len=kind<3?0:kind===3?.71:1.53
  const x=p.x-len*Math.sin(p.angle),z=p.z+len*Math.cos(p.angle)
  for(let i=-1;i<=1;i++)for(let j=-1;j<=1;j++)for(const c of parts.get(coord(x+i,z+j))||[])
   if(kind===c.kind&&Math.hypot(c.x-x,c.z-z)<.008)rows.push(c.row)
 }
 assert(rows.length===6,'unmatched lamp '+JSON.stringify(p))
 sites.push({y:p.y,rows})
}
assert(posts.length===2911&&lamps.length===data.lights.length)
// Match sites.gd by measured position, size and storey. Every offset keeps
// its original identity in london.bin for lettering, cuts and old saves.
const city=read('city.bin'), lookups=new Map()
function support(at,size,callback){
 let key=coord(at[0],at[2]);if(!lookups.has(key))lookups.set(key,[])
 lookups.get(key).push({at,size,callback})
}
function soffit(at,size,offset=[0,0,0],gallery=false){
 support(at,size,(row,group)=>{
  if(group>0)canopies.push([row,at[0]+offset[0],at[1]+offset[1]-size[1]*.5,at[2]+offset[2],gallery?0xffe6af:0xfff3d3])
 })
}
function part(x,y,z,w,h,d,ink,group,mat){extras.push([x,y,z,w,h,d,ink,group,mat])}
const profile=json('buildings.json').profiles.peckham_slab,paint=t=>parseInt(t.slice(1),16)
for(const e of json('estates.json')){
 const {x,y,z,width,slot,facing:f,baseY:y0,H,levels,id}=e,half=width*.5,bay=half/(3+slot%3)
 soffit([x,y0+2.895,z+6.95*f],[7.46,.41,1.62],[0,0,0],true)
 for(let k=1;k<levels;k+=4)for(let side of [-1,1]){
  const u=side*(half-1.5*bay),Y=y0+H*k,w=bay-.26,seed=slot*541+k*13
  support([x+u*f,Y+.427,z+f*6.359],[bay-.081,.854,.155],(row,group)=>{
   if(group!==id*100+k)return
   const key=(seed+Math.sign(u)*Math.round(Math.abs(u)*137)+7919)%7919
   const fit=(dx,y,dz,W,h,d,ink,mat)=>part(x+(u+dx)*f,Y+y+h*.5,z+f*(6.4365+dz+d*.5),W,h,d,paint(ink),group,mat)
   fit(0,.784,0,w,.07,.14,profile.trim,0)
   const n=Math.max(1,Math.min(8,Math.round(w/1.6))),span=w/n
   for(let i=0;i<n;i++)fit(span*(i+.5-n*.5),.045,0,span-.047,.717,.054,(key+i)%3?profile.accent[seed%4]:profile.frame,4)
   if(key%5===0&&w>=1.45)for(let i=0;i<2;i++){
    const drop=.65-i*.14,v=-.31+i*.62
    fit(v,.854-drop,.14,.54,drop,.031,profile.fabric[(key+i*2)%6],7)
    fit(v,.924-drop,.171,.54,.051,.009,'#f9f0dc',7)
   }
  })
 }
}
for(const [x,z,f] of [[277,290,1],[456,719,-1]]){
 support([x,.12,z+f*9.5],[28,.24,5],(row,group)=>{
  if(group)return
  for(let side of [-1,1]){
   const add=(u,y,d,w,h,l,c,m=4)=>part(x+f*d,.24+y,z+f*(11.4-u),l,h,w,c,0,m)
   let at=side*11.55,first=extras.length
   add(.49,.27,at,.68,.54,1.34,0x795744,6);add(.49,.53,at,.74,.09,1.41,0x987252,6)
   add(.49,.69,at,.61,.31,1.25,0x465e3c,7)
   for(let i=0;i<7;i++)add(i%2?.62:.36,.87,at+(i-3)*.17,.12,.085,.13,[0xe5b157,0xd37661,0xa890c3,0xefd7c2][(x+i)%4],7)
   sites.push({y:.24,rows:Array.from({length:10},(_,i)=>base+first+i)})
   at=side*6.65;first=extras.length
   for(let e of [-1,1])add(.32,.405,at+e*.44,.065,.81,.065,0x929d9e)
   add(.32,.81,at,.065,.065,.944,0x929d9e);add(.32,.48,at,.04,.044,.88,0x929d9e)
   sites.push({y:.24,rows:Array.from({length:4},(_,i)=>base+first+i)})
  }
 })
}
soffit([286.11,3.64,297.28],[5.3,.82,.34]);soffit([456,3.045,710.71],[7.41,.25,2.58])
for(let [x,z] of [[-748.5,1224],[1107,1134]])soffit([x-23.4,3.35,z+2.38],[10.35,.1,1.13],[3.56,0,.18])
for(let i=0;i<city.length;i+=36){
 const y=city.readFloatLE(i+4)
 if(y<.1||y>140)continue
 const x=city.readFloatLE(i),z=city.readFloatLE(i+8),lst=lookups.get(coord(x,z))
 if(!lst)continue
 for(const a of lst){
  if(Math.hypot(a.at[0]-x,a.at[1]-y,a.at[2]-z)<.012&&Math.hypot(...a.size.map((v,k)=>v-city.readFloatLE(i+12+4*k)))<.012){
   assert(!a.found);a.found=true;a.callback(i/36,city.readUInt32LE(i+28))
  }
 }
}
const rows=sites.reduce((n,e)=>n+e.rows.length,0)
// Every authored site must have a contact path to ground, including
// lettering and pieces located on neighbouring pages. Test the exact
// runtime AABBs here, before replacing a working converted street kit.
const fd=fs.openSync(path.join(out,'london.bin'),'r')
const baseRows=Buffer.alloc(roads.length/32*36)
assert(fs.readSync(fd,baseRows,0,baseRows.length,row0*36)===baseRows.length)
fs.closeSync(fd)
const connected=new Set()
for(const site of sites){
 const grounded=[],free=[]
 for(const id of site.rows){
  assert(!connected.has(id),'duplicate street owner '+id)
  connected.add(id)
  const o=(id-row0)*36, r=id>=base?extras[id-base]:[0,4,8,12,16,20].map(d=>baseRows.readFloatLE(o+d))
  if(id<base){
   assert((baseRows.readUInt32LE(o+32)&1024)!==0)
   const p=(id-row0)*32
   assert(r[0]===roads.readFloatLE(p)&&r[1]===roads.readFloatLE(p+4)&&r[2]===roads.readFloatLE(p+8))
   assert((baseRows.readUInt32LE(o+24)&0xffffff)===(roads.readUInt32LE(p+24)&0xffffff))
  }
  ;(r[1]-r[4]*.5<=site.y+.003?grounded:free).push(r)
 }
 for(const a of grounded)for(let j=free.length-1;j>=0;j--){
  const b=free[j]
  if(Math.abs(a[0]-b[0])<(a[3]+b[3])*.5+.003&&Math.abs(a[1]-b[1])<(a[4]+b[4])*.5+.003&&Math.abs(a[2]-b[2])<(a[5]+b[5])*.5+.003)
   grounded.push(free.splice(j,1)[0])
 }
 assert(!free.length,'unattached details on '+site.rows[0])
}
const buf=Buffer.alloc(28+extras.length*36+canopies.length*20+lamps.length*4+sites.length*8+rows*4)
let o=0;const u=v=>{buf.writeUInt32LE(v,o);o+=4},f=v=>{buf.writeFloatLE(v,o);o+=4}
;[0x33545742,base,extras.length,canopies.length,lamps.length,sites.length,rows].forEach(u)
for(const p of extras){p.slice(0,6).forEach(f);p.slice(6).forEach(u)}
for(const [r,x,y,z,c] of canopies){u(r);f(x);f(y);f(z);u(c)}
lamps.forEach(u)
for(const e of sites){assert(e.rows.length);f(e.y);u(e.rows.length);e.rows.forEach(u)}
assert(buf.length===o&&extras.length===508&&canopies.length===22&&lamps.length===3114&&rows===308882&&sites.length===19302)
const dest=path.join(out,'streets.bin')
if(!fs.existsSync(dest)||!buf.equals(fs.readFileSync(dest)))fs.writeFileSync(dest,buf)
console.log({extraPhysical:extras.length,panelsAndLaundry:extras.filter(p=>p[7]!==0).length,stations:extras.filter(p=>p[7]===0).length,canopies:canopies.length,lights:lamps.length,linked,sites:sites.length,rows,bytes:o})

