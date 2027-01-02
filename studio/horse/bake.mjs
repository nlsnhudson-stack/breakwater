// Makes the horse, bare and tacked up, at three distances, skinned to its own
// skeleton, into one small file for the engine. Takes a few seconds.
//   node horse/bake.mjs [file]
import fs from 'node:fs'
import path from 'node:path'
import crypto from 'node:crypto'
import {fileURLToPath} from 'node:url'
import {clamp,noise,mesh,thin,slope} from '../people/clay.mjs'
import {parts,bones,slots,joints,follow,bit,reins} from './shape.mjs'
const {abs,max,hypot,round,atan2}=Math,levels=3,sets=3,scale=10000,here=path.dirname(fileURLToPath(import.meta.url))
const stamp=()=>{const h=crypto.createHash('sha256');for(const f of ['shape.mjs','bake.mjs','../people/clay.mjs'])h.update(fs.readFileSync(path.join(here,f)).toString('utf8').replaceAll('\r',''));return h.digest().readUInt32LE(0)}
function make(p){
 const out=[],g=[0,0,0];let last=mesh(p.f,...p.b,p.step);if(!last.t.length)throw Error('Nothing in '+p.name)
 for(let l=0;l<levels;l++){if(!p.n[l]){out.push(null);continue}
  const m=last=thin(last,p.n[l],p.care),n=m.v.length/3,b=Buffer.alloc(n*20),h=p.step*.7*(l+1)
  for(let k=0;k<n;k++){const x=m.v[k*3],y=m.v[k*3+1],z=m.v[k*3+2],at=k*20;slope(p.f,x,y,z,h,g);const q=hypot(...g)||1;let nx=g[0]/q,ny=g[1]/q,nz=g[2]/q
   let s=0;for(const [d,c] of [[.010,.24],[.025,.26],[.060,.26],[.120,.22]])s+=max(0,d-p.f(x+nx*d,y+ny*d,z+nz*d))/d*c
   const sum=abs(nx)+abs(ny)+abs(nz);nx/=sum;ny/=sum;nz/=sum;let a=nx,c=nz;if(ny<0){a=(1-abs(nz))*(nx<0?-1:1);c=(1-abs(nx))*(nz<0?-1:1)}
   b.writeInt16LE(round(x*scale),at);b.writeInt16LE(round(y*scale),at+2);b.writeInt16LE(round(z*scale),at+4);b.writeInt16LE(round(a*32767),at+8);b.writeInt16LE(round(c*32767),at+10)
   let r=follow(p.name,x,y,z).sort((a,b)=>b[1]-a[1]).slice(0,3);const all=r.reduce((a,b)=>a+b[1],0);r=r.map(q=>[q[0],q[1]/all]);while(r.length<3)r.push([r[0][0],0])
   for(let i=0;i<3;i++)b[at+12+i]=r[i][0];b[at+15]=slots.indexOf(p.slot);b[at+16]=round(255*r[1][1]);b[at+17]=round(255*r[2][1]);b[at+18]=round(255*clamp(1-s,.08,1))
   b[at+19]=round(255*clamp(.5+.5*(p.slot==='Tail'?noise(atan2(z,x+.92)*7,y*3,1):p.slot==='Hair'?noise((x-y)*46,y*4+x*4,z*9):noise(x*9,y*9,z*9))))}
  out.push({v:b,i:m.t})}
 return out}
// Reins are a round cord given by how far along it is; the engine hangs them
// between the bit and the hands.
function rein(){const v=[],t=[];for(let s=0;s<2;s++)for(let k=0;k<=reins;k++)for(let a=0;a<5;a++){const b=Buffer.alloc(20),w=a*1.25664;b.writeInt16LE(round(k/reins*scale),0);b.writeInt16LE(round(Math.cos(w)*70),2);b.writeInt16LE(round(Math.sin(w)*70),4);b[15]=slots.indexOf('Rein');b[18]=255;b[19]=s*255;v.push(b);if(k<reins){const o=(s*(reins+1)+k)*5,p=(a+1)%5;t.push(o+a,o+p,o+5+a,o+p,o+5+p,o+5+a)}}return{v:Buffer.concat(v),i:Uint32Array.from(t)}}
export function bakeHorse(file,say=()=>{}){
 const mark=stamp();if(fs.existsSync(file)){const b=fs.readFileSync(file);if(b.toString('latin1',0,4)==='NAGS'&&b.readUInt32LE(8)===mark){say('The horse is up to date');return false}}
 const done=parts.map(make),V=[],I=[],table=[];let nv=0,ni=0;const put=q=>{V.push(q.v);I.push(q.i.map(x=>x+nv));nv+=q.v.length/20;ni+=q.i.length}
 for(let s=0;s<sets;s++)for(let l=0;l<levels;l++){const from=ni;parts.forEach((p,i)=>{if(p.set===s&&done[i][l])put(done[i][l])});if(s===1)put(rein());table.push(from,ni-from)}
 const head=Buffer.alloc(32);head.write('NAGS',0,'latin1');[1,mark,nv,ni,levels,sets,bones.length].forEach((v,i)=>head.writeUInt32LE(v,4+i*4))
 const J=Buffer.from(Float32Array.from([...joints().flat(),...bit]).buffer),T=Buffer.from(Uint32Array.from(table).buffer)
 const data=Buffer.concat([head,J,T,...V,...I.map(a=>Buffer.from(a.buffer,a.byteOffset,a.byteLength))]);fs.writeFileSync(file+'.partial',data);fs.renameSync(file+'.partial',file)
 say(`Horse: ${nv} points, ${ni/3} faces, ${table.filter((_,i)=>i&1).map(n=>n/3).join(' ')}, ${(data.length/1e6).toFixed(1)} MB`);return true}
if(process.argv[1]&&path.resolve(process.argv[1])===fileURLToPath(import.meta.url)){const t=Date.now();bakeHorse(process.argv[2]??'native/run/horse.bin',console.log);console.log(((Date.now()-t)/1000).toFixed(1)+' s')}
