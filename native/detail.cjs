// Build oriented geometry from the native London assets.
const fs=require('fs'),crypto=require('crypto'),path=require('path'),zlib=require('zlib'),assert=require('assert/strict')
const map=require('./map-evidence.json')
function source(name){
 return fs.readFileSync(path.join(__dirname,'assets','data',name))
}
let out=Buffer.alloc(49000000),p=24,oriented=0
function i(v){out.writeUInt32LE(v>>>0,p);p+=4}
function f(v){out.writeFloatLE(v,p);p+=4}
for(let name of ['streets.bin','highways.bin']){
 const b=source(name),sz=name==='streets.bin'?32:36,first=map.segments.find(v=>v.name===name).first
 for(let j=0;j<b.length;j+=sz){
  let yaw=-b.readFloatLE(j+28),tilt=sz===36?b.readInt16LE(j+34)/4096:0
  if(!tilt&&Math.abs(Math.sin(yaw*2))<.00001)continue
  i(j/sz+first)
  for(let k=12;k<24;k+=4)f(.5*b.readFloatLE(j+k))
  f(yaw);f(tilt);oriented++
 }
}
const roof=source('rooflines.bin')
assert.equal(roof.subarray(12,44).toString('hex'),map.inputs['city.bin'].sha256)
for(let j=44;j<roof.length;j+=8){
 i(roof.readUInt32LE(j)/36)
 i(0xc000|(Math.round(roof.readUInt16LE(j+4)/257)<<16)|(Math.round(roof.readUInt16LE(j+6)/257)<<24))
}
let banks=JSON.parse(source('lifts.json'))
for(const bank of banks){
 i(bank.id);i(bank.facing);i(bank.stops.length)
 out.write(bank.name.normalize('NFKD').replace(/[^\x20-\x7e]/g,''),p,47,'ascii');p+=48
 for(let s of bank.stops){i(s.g);f(s.x);f(s.y);f(s.z);s.land.forEach(f)}
}
const text=source('city-lettering.bin'),png=source('lettering-atlas.bin')
assert.equal(text.readUInt32LE(4),map.inputs['city.bin'].bytes);assert.equal(png.readUInt32BE(16),768);assert.equal(png[25],6)
text.copy(out,p,12);p+=text.length-12
const chunks=[]
for(let o=8;o<png.length;){let n=png.readUInt32BE(o);if(png.toString('ascii',o+4,o+8)==='IDAT')chunks.push(png.subarray(o+8,o+8+n));o+=n+12}
const raw=zlib.inflateSync(Buffer.concat(chunks)),alpha=Buffer.alloc(768*768)
for(let y=0;y<768;y++){
 let k=raw[y*3073]
 for(let x=0;x<768;x++){
  let a=x?alpha[y*768+x-1]:0,b=y?alpha[y*768+x-768]:0,c=x&&y?alpha[y*768+x-769]:0,l=a+b-c
  let aa=Math.abs(a-l),bb=Math.abs(b-l),cc=Math.abs(c-l)
  const prior=k===1?a:k===2?b:k===3?(a+b)>>1:k===4?(aa<=bb&&aa<=cc?a:bb<=cc?b:c):0
  alpha[y*768+x]=raw[y*3073+4*x+4]+prior
 }
}
for(let tile=0;tile<36;tile++)for(let y=0;y<32;y++){
 let row=0
 for(let x=0;x<32;x++){
  let sum=0
  for(let u=0;u<4;u++)for(let v=0;v<4;v++)sum+=alpha[((tile/6|0)*128+y*4+v)*768+(tile%6)*128+x*4+u]
  if(sum>16*90)row|=1<<x
 }
 i(row)
}
const info=[0x314e444c,oriented,roof.readUInt32LE(8),banks.length,text.readUInt32LE(8),p];info.forEach((v,n)=>out.writeUInt32LE(v,n*4))
fs.writeFileSync('run/detail.bin',out.subarray(0,p));console.log({oriented,roofs:info[2],banks:info[3],landings:banks.map(v=>v.stops.length).reduce((x,y)=>x+y),glyphs:info[4],bytes:p})
