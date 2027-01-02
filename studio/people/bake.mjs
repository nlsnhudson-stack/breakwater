// Makes every body, garment, head of hair and thing carried, at four distances,
// skinned to the one skeleton, into a single file for the engine.
//   node people/bake.mjs [file]      Takes well under a minute on every core.
import fs from 'node:fs'
import path from 'node:path'
import crypto from 'node:crypto'
import os from 'node:os'
import {fileURLToPath} from 'node:url'
import {Worker,isMainThread,parentPort,workerData} from 'node:worker_threads'
import {clamp,ramp,bell,noise,mesh,thin,slope} from './clay.mjs'
import {head,faces,eye,eyeSize,headBounds,headCare,lids,brows} from './head.mjs'
import {tops,layers,lower,shoes,hands,bareArms,joints,torso,arm,inArm} from './body.mjs'
import {hair,hats} from './hair.mjs'
import {kit} from './kit.mjs'
import {show,thrown} from './show.mjs'
import {street} from './street.mjs'
import {newsroom} from './news.mjs'
const {abs,min,max,hypot}=Math
export const bones=['pelvis','waist','chest','neck','head','armL','armR','foreL','foreR','handL','handR','fingersL','fingersR','thighL','thighR','shinL','shinR','footL','footR','toeL','toeR','lids','clavicleL','clavicleR']
export const slots=['Skin','Hair','Top','Bottom','Shoe','Trim','White','Eye','Shirt','Prop','Sole','Hat','Screen','Brow','Foil']
const B=Object.fromEntries(bones.map((n,i)=>[n,i])),levels=4,o=[0,0],near_=[0,0,0]
// How each part of the body is shared between the joints beside it.
const pairs={
 head(x,y,z){const h=ramp(-.030,.022,y-(1.532-.42*(x-.010)));const low=ramp(1.500,1.452,y),r=[[B.head,h],[B.neck,(1-h)*(1-low)],[B.chest,(1-h)*low]];return r},
 hair(x,y,z){const c=ramp(1.52,1.39,y)*.75;return[[B.head,1-c],[B.neck,c*.45],[B.chest,c*.55]]},
 hat:()=>[[B.head,1]],
 top(x,y,z,w,skirt){const s=abs(z),R=z>0?1:0;inArm(y,s,w,o);const u=o[0],a=ramp(-.030,.030,torso(x,y,z,w)-arm(x,y,z,w,-.2,.9))*ramp(-.035,.055,u),f=ramp(.240,.330,u),c=ramp(.030,.130,s)*ramp(1.28,1.41,y)*.85
  const ch=ramp(1.10,1.24,y),wa=ramp(.98,1.10,y),n=ramp(1.462,1.505,y)*.55*(1-ramp(.075,.12,s)),r=[],add=(b,k)=>{if(k>.002)r.push([b,k])}
  add(B.armL+R,a*(1-f));add(B.foreL+R,a*f);let left=1-a;add(B.clavicleL+R,left*c);left*=1-c;add(B.neck,left*n);left*=1-n;add(B.chest,left*ch);add(B.waist,left*(1-ch)*wa);const low=left*(1-ch)*(1-wa),t=skirt?ramp(.965,.80,y)*.97:ramp(.965,.845,y+.055*(1-ramp(0,.10,s))-.02*ramp(0,.1,x)),q=.5+.5*clamp(z/.075,-1,1);add(B.pelvis,low*(1-t));add(B.thighL,low*t*(1-q));add(B.thighR,low*t*q);return r},
 lower(x,y,z,w,skirt){const s=abs(z),wa=ramp(.98,1.10,y);if(skirt&&y>.0){const t=ramp(.965,.80,y)*.97,q=.5+.5*clamp(z/.075,-1,1);return[[B.waist,wa],[B.pelvis,(1-wa)*(1-t)],[B.thighL,(1-wa)*t*(1-q)],[B.thighR,(1-wa)*t*q]]}
  const t=ramp(.965,.845,y+.055*(1-ramp(0,.10,s))-.02*ramp(0,.1,x)),q=y>.80?.5+.5*clamp(z/.018,-1,1):z>0?1:0,k=ramp(.545,.440,y),f=ramp(.105,.065,y)*.0;return[[B.waist,wa],[B.pelvis,(1-wa)*(1-t)],[B.thighL,(1-wa)*t*(1-k)*(1-q)],[B.thighR,(1-wa)*t*(1-k)*q],[B.shinL,t*k*(1-q)*(1-f)],[B.shinR,t*k*q*(1-f)]]},
 bare(x,y,z,w){const r=pairs.lower(x,y,z,w),f=ramp(.115,.065,y);if(!f)return r;const R=z>0?1:0;return[[B.shinL+R,1-f],[B.footL+R,f]]},
 shoe(x,y,z){const R=z>0?1:0,t=ramp(.095,.140,x),s=ramp(.095,.165,y);return[[B.toeL+R,t*(1-s)],[B.shinL+R,s],[B.footL+R,(1-t)*(1-s)]]},
 hand(x,y,z,w){const R=z>0?1:0;inArm(y,abs(z),w,o);const u=o[0]*(w?.955:1)-.540*(w?.955:1),h=ramp(-.030,.012,u),f=ramp(.089+x*.12,.122+x*.20,u)*(x>.052&&u<.150?0:1);return[[B.foreL+R,1-h],[B.handL+R,h*(1-f)],[B.fingersL+R,h*f]]},
 grip:(x,y,z)=>[[z>0?B.handR:B.handL,1]],
 bag:(x,y)=>{const c=ramp(1.10,1.24,y);return[[B.pelvis,1-c],[B.chest,c]]},
 chest:()=>[[B.chest,1]],
 // Hangs from the shoulders; in somebody sitting the front lies along the thighs.
 cape(x,y,z){const ch=ramp(1.06,1.24,y),wa=ramp(.98,1.08,y),low=(1-ch)*(1-wa),t=ramp(.97,.78,y)*ramp(-.10,.10,x)*.9,q=.5+.5*clamp(z/.10,-1,1);return[[B.chest,ch],[B.waist,(1-ch)*wa],[B.pelvis,low*(1-t)],[B.thighL,low*t*(1-q)],[B.thighR,low*t*q]]},
 still:()=>[[B.pelvis,1]],
}
// name -> parts, and how it hangs on the skeleton. Every one is made for a man and a woman unless the two are alike.
const eyes=w=>[...lids(w),...brows(w),...[1,-1].map(s=>({f:(x,y,z)=>hypot(x-eye[0],y-eye[1],z-eye[2]*s)-eyeSize,b:[[eye[0]-.042,eye[1]-.042,eye[2]*s-.042],[eye[0]+.042,eye[1]+.042,eye[2]*s+.042]],step:.0036,n:[260,110,44,0],slot:'Eye'}))]
export const pieces=[]
const add=(name,make,how,both=true)=>pieces.push({name,make,how,both})
for(const n in faces)add(n,()=>[{f:head(faces[n]),b:headBounds,step:.0028,n:[3600,1200,380,120],slot:'Skin',care:headCare,fine:.0024}],'head',false)
add('Eyes',eyes,'hat')
for(const n in hair)add(n,hair[n],n==='Beard'||n==='Moustache'?'hat':'hair',false)
for(const n in hats)add(n,hats[n],n==='HoodUp'?'hair':'hat',false)
for(const n in tops)add(n,tops[n],n==='Coat'||n==='Dress'||n==='Bunker'?'topSkirt':'top')
for(const n in layers)add(n,layers[n],n==='Apron'?'topSkirt':n==='StabVest'||n==='LifeVest'?'top':'top')
for(const n in lower)add(n,lower[n],n==='Skirt'?'skirt':n==='BareLegs'?'bare':'lower')
add('BareArms',bareArms,'top');add('Hands',hands,'hand')
for(const n in shoes)add(n,shoes[n],'shoe')
for(const n in kit)add(n,kit[n],n==='Bag'?'bag':n==='Rucksack'||n==='Camera'?'chest':n==='Specs'||n==='Bandage'?'hat':n==='Foil'?'cape':'grip',!['Specs','Bandage','Camera'].includes(n))
for(const n in show)add(n,show[n],n==='Cutlass'||n==='Sticks'?'grip':n==='MarchDrum'?'chest':'hat',n==='Cutlass'||n==='Sticks')
for(const n in street)add(n,street[n],'still',false)
for(const n in thrown)add(n,thrown[n],'still',false)
for(const n in newsroom)add(n,newsroom[n],'still',false)
const weigh=(how,p,x,y,z,w)=>{let r=p.lid?[[B.lids,1]]:how==='topSkirt'?pairs.top(x,y,z,w,1):how==='skirt'?p.slot==='Skin'?pairs.bare(x,y,z,w):pairs.lower(x,y,z,w,1):how==='lower'&&p.slot==='Skin'?pairs.bare(x,y,z,w):pairs[how](x,y,z,w);r=r.filter(q=>q[1]>.004).sort((a,b)=>b[1]-a[1]).slice(0,3);const s=r.reduce((a,b)=>a+b[1],0);r=r.map(q=>[q[0],q[1]/s]);while(r.length<3)r.push([r[0][0],0]);return r}
export function make(i,w){
 const {name,make,how}=pieces[i],out=[];const parts=make(w).map(p=>({...p,full:mesh(p.f,...p.b,p.step)}))
 for(const p of parts)if(!p.full.t.length)throw Error('Nothing in '+name)
 for(let l=0;l<levels;l++){const V=[],I=[]
  for(const p of parts){if(!p.n[l]){p.last=null;continue}const m=p.last=thin(p.last??p.full,p.n[l],p.care),n=m.v.length/3,base=V.length/20,h=(p.fine??p.step*.7)*(l+1),g=near_,b=Buffer.alloc(n*20)
   for(let k=0;k<n;k++){const x=m.v[k*3],y=m.v[k*3+1],z=m.v[k*3+2];slope(p.f,x,y,z,h,g);let q=hypot(...g)||1,nx=g[0]/q,ny=g[1]/q,nz=g[2]/q
    let s=0;for(const [d,c] of how==='head'?[[.008,.26],[.020,.26],[.045,.24]]:how==='hair'?[[.008,.35],[.020,.30],[.040,.2]]:[[.006,.28],[.014,.28],[.030,.28],[.060,.25]])s+=max(0,d-p.f(x+nx*d,y+ny*d,z+nz*d))/d*c
    const at=k*20,sum=abs(nx)+abs(ny)+abs(nz);nx/=sum;ny/=sum;nz/=sum;let a=nx,c=nz;if(ny<0){a=(1-abs(nz))*(nx<0?-1:1);c=(1-abs(nx))*(nz<0?-1:1)}
    b.writeInt16LE(Math.round(x*16000),at);b.writeInt16LE(Math.round(y*16000),at+2);b.writeInt16LE(Math.round(z*16000),at+4);b.writeInt16LE(Math.round(a*32767),at+8);b.writeInt16LE(Math.round(c*32767),at+10)
    const r=weigh(how,p,x,y,z,w);b[at+12]=r[0][0];b[at+13]=r[1][0];b[at+14]=r[2][0];b[at+15]=slots.indexOf(p.slot);b[at+16]=Math.round(255*r[1][1]);b[at+17]=Math.round(255*r[2][1]);b[at+18]=Math.round(255*clamp(1-s,.06,1))
    const tone=p.slot==='Hair'?.5+.5*noise(Math.atan2(z,x+.045)*9,y*6,x*6):p.slot==='Bottom'?ramp(.02,.07,x)*(bell(y,.70,.12)+.6*bell(y,.49,.04))+.5*ramp(-.03,-.08,x)*bell(y,.88,.06):.5;b[at+19]=Math.round(255*clamp(tone))}
   V.push(...b);for(const t of m.t)I.push(base+t)}
  out.push({v:Uint8Array.from(V),i:Uint32Array.from(I)})}
 return out
}
const here=path.dirname(fileURLToPath(import.meta.url))
export function stamp(){const h=crypto.createHash('sha256');for(const f of fs.readdirSync(here).filter(f=>f.endsWith('.mjs')).sort())h.update(fs.readFileSync(path.join(here,f)));return h.digest().readUInt32LE(0)}
export async function bake(file,say=()=>{}){
 const mark=stamp();if(fs.existsSync(file)){const b=Buffer.alloc(12),f=fs.openSync(file);fs.readSync(f,b,0,12,0);fs.closeSync(f);if(b.toString('latin1',0,4)==='FOLK'&&b.readUInt32LE(8)===mark){say('People are up to date');return false}}
 const jobs=[];pieces.forEach((p,i)=>{jobs.push([i,0]);if(p.both)jobs.push([i,1])});const done={},many=min(jobs.length,max(2,os.availableParallelism()-2));let next=0
 await Promise.all(Array.from({length:many},()=>new Promise((yes,no)=>{const w=new Worker(fileURLToPath(import.meta.url),{workerData:'people'});const go=()=>{if(next>=jobs.length){w.terminate();yes();return}w.postMessage(jobs[next++])};w.on('message',m=>{if(m.error)no(Error(m.error));else{done[m.i+'/'+m.w]=m.out;go()}});w.on('error',no);go()})))
 // Header, names, joints, then where each piece is for each sex and distance.
 const n=pieces.length,V=[],I=[],table=Buffer.alloc(2*levels*n*8);let nv=0,ni=0;const at={}
 pieces.forEach((p,i)=>{for(let w=0;w<2;w++)for(let l=0;l<levels;l++){const key=i+'/'+(p.both?w:0),q=done[key][l],id=key+'/'+l;if(!at[id]){at[id]=[ni,q.i.length];V.push(Buffer.from(q.v.buffer,q.v.byteOffset,q.v.length));I.push(q.i.map(x=>x+nv));nv+=q.v.length/20;ni+=q.i.length}const o=((w*levels+l)*n+i)*8;table.writeUInt32LE(at[id][0],o);table.writeUInt32LE(at[id][1],o+4)}})
 const head_=Buffer.alloc(32);head_.write('FOLK',0,'latin1');[2,mark,nv,ni,levels,n,bones.length].forEach((v,i)=>head_.writeUInt32LE(v,4+i*4));const names=Buffer.alloc(16*n);pieces.forEach((p,i)=>names.write(p.name,i*16,15,'latin1'))
 const J=Buffer.alloc(2*bones.length*12);for(let w=0;w<2;w++)bones.forEach((b,i)=>{const base=b.replace(/[LR]$/,''),p=joints[w][base],s=/L$/.test(b)?-1:1;J.writeFloatLE(p[0],(w*bones.length+i)*12);J.writeFloatLE(p[1],(w*bones.length+i)*12+4);J.writeFloatLE(p[2]*s,(w*bones.length+i)*12+8)})
 const data=Buffer.concat([head_,names,J,table,...V,...I.map(a=>Buffer.from(a.buffer,a.byteOffset,a.byteLength))]);fs.writeFileSync(file+'.partial',data);fs.renameSync(file+'.partial',file);say(`People: ${n} pieces, ${nv} points, ${ni/3} faces, ${(data.length/1e6).toFixed(1)} MB`);return true
}
if(!isMainThread&&workerData==='people')parentPort.on('message',([i,w])=>{try{parentPort.postMessage({i,w,out:make(i,w)})}catch(e){parentPort.postMessage({error:pieces[i].name+': '+e.stack})}})
else if(process.argv[1]&&path.resolve(process.argv[1])===fileURLToPath(import.meta.url)){const t=Date.now();await bake(process.argv[2]??'native/run/people.bin',console.log);console.log(((Date.now()-t)/1000).toFixed(1)+' s');if(process.argv[3])console.log(pieces.map(p=>p.name).join(','))}
