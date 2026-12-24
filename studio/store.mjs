import {shipPacket} from './ship.mjs'
import {renderCopy} from './surface-pack.mjs'
import {excavate,tourData} from './ground.mjs'
import {packFleet} from './fleet.mjs'
import fs from 'node:fs'
import path from 'node:path'
import {execFile} from 'node:child_process'
import {promisify} from 'node:util'
import {PNG} from 'pngjs'
import {axes,xyz,add,sub,bounds,check,project,materials,vector} from './model.mjs'
const data=fs.readFileSync('assets/bell.bwpack'),count=data.readUInt32LE(),groups=new Map(),owners=[],keys=[],base=4+36*count
for(let i=0;i<count;i++){
 const owner=Math.floor(data.readUInt32LE(32+36*i)/100)
 if(!groups.has(owner))groups.set(owner,[])
 groups.get(owner).push(i);owners.push(owner);keys.push(data.readInt32LE(base+4*(count+i)))
}
const names={63148:'Telephone box',63164:'Oak bench',63000:'The Fox',63001:'Greggs',63010:'Regent cinema',63013:'Fish & chips',63007:'Market',63021:'Victorian terrace',63026:'Detached house',63149:'East telephone box',63165:'East bench'}
for(let [,id,type] of fs.readFileSync('native/highstreet_paving.inc','utf8').matchAll(/\{(630\d\d),(\w+),/g))names[id]??=type+' '+id
export const catalog=Array.from(groups,([owner,g])=>({owner,label:names[owner]||'Fixture '+owner,count:g.length})).filter(x=>x.owner).sort((a,b)=>Object.keys(names).includes(String(b.owner))-Object.keys(names).includes(String(a.owner)))
const priority=[63148,63164,63000,63001,63021,63026,63010]
catalog.sort((a,b)=>(priority.indexOf(a.owner)+1||99)-(priority.indexOf(b.owner)+1||99))
export function loadBell(owner){
 const g=groups.get(owner)
 if(!owner||!g)throw Error('Unknown Bell Street owner')
 const d=project(names[owner]||'Fixture '+owner);d.owner=owner
 d.blocks=g.map(i=>{
 const o=i*36+4,mat=data[o+32],floor=data.readUInt32LE(o+28)%100
 const p=xyz(k=>data.readFloatLE(o+4*k));p[2]-=5376
 const s=xyz(k=>data.readFloatLE(o+12+4*k)),color='#'+(data.readUInt32LE(o+24)&0xffffff).toString(16).padStart(6,'0')
 let part=materials[mat]||'Finish '+mat
 if(owner<63100)part='Level '+floor+' / '+(keys[i]?'Fittings':part)
 if([63148,63149].includes(owner))part=mat===5?'Glazing':p[1]>2.48?'Crown':p[1]>2.22?'Lettering':p[1]<.4?'Plinth':s[1]>2?'Corner posts':color==='#a42c24'?'Frame':s[1]>.8||s[0]>.65||s[2]>.65?'Mullions':'Telephone & hardware'
 if([63164,63165].includes(owner))part=mat===6?(s[1]>.08?'Backrest':'Seat'):'Ironwork'
 return {id:'r'+i,p,s,part,color,mat,floor,key:keys[i],taper:data.readUInt32LE(base+4*i)}
 })
 const box=bounds(d.blocks);d.origin=[box.c[0],box.lo[1],box.c[2]]
 for(let b of d.blocks)b.p=sub(b.p,d.origin)
 return check(d)
}
export function compile(d,rowKeys){
 check(d)
 const scope=new Set(d.scene||[d.owner??63252])
 const owner=d.scene?Math.max(63251,...d.scene)+1:d.owner??63252
 if(d.scene&&d.scene.some(o=>!Number.isInteger(o)||o<63000||o>63500||(o<63252&&!groups.has(o))))throw Error('Invalid scene group')
 if(d.owner!==undefined&&(!owner||!groups.has(owner)))throw Error('Invalid owner')
 const updates=new Map(),extra=[]
 for(let b of d.blocks){
 if(b.id.startsWith('r')){
 const id=Number(b.id.slice(1))
 if(owners[id]!== (d.scene?b.owner:owner)||!scope.has(owners[id])||b.id!=='r'+id)throw Error('Wrong source owner')
 updates.set(id,b)
 }else extra.push(b)
 }
 const ids=[],mapping=new Map()
 for(let i=0;i<count;i++)if(!scope.has(owners[i])||updates.has(i)){mapping.set(i,ids.length);ids.push(i)}
 const n=ids.length+extra.length,out=Buffer.alloc(4+44*n),t=4+36*n
 out.writeUInt32LE(n)
 const first=new Map()
 for(const i of ids)if(keys[i]&&!first.has(keys[i]))first.set(keys[i],mapping.get(i))
 for(let j=0;j<n;j++){
 const i=ids[j],src=i!==undefined,a=4+36*i,o=4+36*j,b=src?updates.get(i):extra[j-ids.length]
 if(rowKeys)rowKeys.push(src?i:count+j-ids.length)
 if(src)data.copy(out,o,a,a+36)
 let taper=src?data.readUInt32LE(base+4*i):0,key=src?keys[i]:0
 if(b){
 const target=d.scene&&b.owner!=null?b.owner:owner
 if(target!==owner&&!scope.has(target))throw Error('Invalid scene target')
 const pos=add(d.origin,b.p)
 if(Math.abs(pos[0])>200||Math.abs(pos[2])>200||Math.abs(pos[1])>180||Math.max(...b.s)>200)throw Error('Outside Bell Street testing area')
 pos[2]+=5376
 for(let k of axes){out.writeFloatLE(pos[k],o+4*k);out.writeFloatLE(b.s[k],o+12+k*4)}
 const floor=b.floor??0
 if(!Number.isInteger(floor)||floor<0||floor>99)throw Error('Invalid floor')
 out.writeUInt32LE(parseInt(b.color.slice(1),16)+(src?data[a+27]:0)*16777216,o+24)
 out.writeUInt32LE(target*100+floor,o+28)
 out.writeUInt32LE((src?data.readUInt32LE(a+32)&~255:target>=63100?1024:0)+b.mat+(!src&&b.excavate?0x40000000:0)+(!src&&b.mat===7&&b.lamp?32768:0),o+32)
 taper=b.taper||0;key=b.key||0
 if(key&&owners[key]!==target)throw Error('Invalid component key')
 }
 out.writeUInt32LE(taper,t+4*j);out.writeInt32LE(first.get(key)||0,t+4*(n+j))
 }
 return excavate(out,d.blocks.filter(b=>b.excavate).map(b=>{
 const [x,,z]=add(d.origin,b.p)
 return [x,z+5376,b.s[0],b.s[2]]
 }))
}
export function slug(name){if(!/^[a-zA-Z0-9][ a-zA-Z0-9._-]{0,75}$/.test(name))throw Error('Use a short filename starting with a letter or digit');return name}
export function save(d){
 check(d);let f='projects/'+slug(d.name)+'.bwproject'
 fs.mkdirSync('projects/history',{recursive:true})
 if(fs.existsSync(f))fs.copyFileSync(f,'projects/history/'+d.name+'-'+Date.now()+'.bwproject')
 fs.writeFileSync(f+'.tmp',JSON.stringify(d));fs.renameSync(f+'.tmp',f);return f
}
export function png(name,to){
 const a=fs.readFileSync('native/run/bell-'+name+'.tga'),width=a.readUInt16LE(12),height=a.readUInt16LE(14),p=new PNG({width,height})
 if(a.length!==18+width*height*3)throw Error('Invalid capture')
 for(let y=0;y<height;y++)for(let x=0;x<width;x++){
 let j=18+((height-y-1)*width+x)*3,k=(y*width+x)*4
 p.data[k]=a[j+2];p.data[k+1]=a[j+1];p.data[k+2]=a[j];p.data[k+3]=255
 }
 const buf=PNG.sync.write(p);fs.writeFileSync(to,buf);return buf
}
export const suites=['input','input --studio-local','rooms','motors','collapse','heavy','fire','sound','stream','crush','impacts','bench','bench --walk-only','bench --load-only']
export function exportAsset(doc){
 const {doc:d,table}=renderCopy(doc)
 const f='projects/'+slug(d.name)+(d.slot==null?'.bwpack':'.dat')
 const pack=d.slot==null?compile(d):packFleet(d).out
 fs.writeFileSync(f,pack)
 if(d.ship)fs.writeFileSync(f+'.ship',shipPacket(d))
 else if(fs.existsSync(f+'.ship'))fs.rmSync(f+'.ship')
 if(table.length)fs.writeFileSync(f+'.materials',table)
 else if(fs.existsSync(f+'.materials'))fs.rmSync(f+'.materials')
 return f
}
export async function run(d,mode='view',cam,tag='native',width=1600){
 if(!['view','hit','play','playcheck','tour',...suites].includes(mode)||![1280,1600,1920,3840].includes(width))throw Error('Invalid preset')
 const lock='native/run/studio.lock',f=fs.openSync(lock,'wx')
 try{
 const dir='review/'+slug(tag)+'-'+Date.now();fs.mkdirSync(dir)
 const shot=['view','hit','play','playcheck'].includes(mode)
 let options=shot?'--studio-shot'+(mode==='hit'?' --studio-hit':''):'--bell-'+mode+' --seconds=5'
 if(mode==='play'||mode==='playcheck')options='--studio-'+mode
 if(mode==='tour'){
 if(d?.slot!=null)throw Error('Tours require a street property')
 const route=cam??d?.tour
 fs.writeFileSync('native/run/tour.dat',tourData(route));fs.writeFileSync(dir+'/tour.json',JSON.stringify(route))
 options='--studio-tour'
 }
 if(d){
 const {doc:copy,table}=renderCopy(d)
 if(d.ship){fs.writeFileSync('native/run/studio.ship',shipPacket(d));options+=' --custom-vessel'}
 if(table.length){fs.writeFileSync('native/run/studio.materials',table);options+=' --studio-materials'}
 if(d.slot!==undefined){const {out,options:args,filename}=packFleet(copy);fs.writeFileSync('native/run/'+filename,out);options+=args}else{const pack=compile(copy);fs.writeFileSync('native/run/studio.bwpack',pack);options+=' --studio-pack'}
 fs.writeFileSync(dir+'/source.bwproject',JSON.stringify(d))
 }
 if(shot){
 const box=bounds(d?.blocks||[]),r=Math.max(...box.s),to=add(box.c,d?.origin||[-14,.14,-5])
 if(d?.scene)cam??={from:[-23.1,2.06,.32],to:[-2.8,3.08,-4.59],lens:.46}
 cam??={from:add(to,[.68*r,.23*r,1.25*r]),to,lens:.45}
 if(!vector(cam.from)||!vector(cam.to)||!(cam.lens>.01&&cam.lens<3))throw Error('Invalid camera')
 fs.writeFileSync('native/run/camera.dat',new Float32Array([...cam.from,...cam.to,cam.lens]));fs.writeFileSync(dir+'/camera.json',JSON.stringify(cam))
 }
 if(mode==='play'){
  await promisify(execFile)(path.resolve('native/run/StudioFleet06.exe'),options.split(' '),{cwd:path.resolve('native/run')})
  return {dir,pics:[],summary:['Play session ended']}
 }
 const args=['-NoProfile','-ExecutionPolicy','Bypass','-File',path.resolve('native/Test-Native.ps1'),'-Name','StudioFleet06','-Label','studio','-Options',options,'-Width',String(width),'-Height',String(width*9/16)]
 try{await promisify(execFile)('powershell.exe',args,{windowsHide:true,timeout:460000})}catch(e){
 const path='native/run/profile.log'
 if(fs.existsSync(path))fs.copyFileSync(path,dir+'/profile.log')
 throw Error(dir+'\n'+(e.stdout||e.message))
 }
 const log=fs.readFileSync('native/run/profile.log','utf8')
 fs.writeFileSync(dir+'/profile.log',log)
 for(let f of ['studio-memory.csv','studio.csv'])if(fs.existsSync('native/traces/'+f)&&fs.statSync('native/traces/'+f).mtimeMs>=fs.statSync(lock).mtimeMs)fs.copyFileSync('native/traces/'+f,dir+'/'+f)
 let pics=[]
 if(shot)for(const key of mode==='playcheck'?['play']:mode==='hit'?['studio','impact','damage']:['studio','evening']){
 if(!log.includes('BELL SHOT '+key+' '))throw Error('Missing '+key)
 png(key,dir+'/'+key+'.png');pics.push(dir+'/'+key+'.png')
 }
 if(!shot){
 const captures=Array.from(log.matchAll(/^CAPTURE bell-([a-zA-Z0-9-]+)\.tga/gm),m=>m[1])
 for(const key of captures.slice(0,mode==='tour'?80:4)){png(key,dir+'/'+key+'.png');pics.push(dir+'/'+key+'.png')}
 }
 if(mode==='tour'){
 const route=cam??d.tour
 if(!log.includes('STUDIO TOUR records='+route.length+' errors=0')||pics.length!==route.filter(r=>!r.walk).length)throw Error('Incomplete tour or blocked route • '+dir+'/profile.log')
 }
 const summary=log.split('\n').filter(x=>/BELL READY|STUDIO |BELL SHOT|PASS|fps=|EXIT complete/.test(x)).slice(-12)
 const perf=Array.from(log.matchAll(/BELL PERF stage=(\w+).*? fps=([\d.]+)/g),m=>m[1]+' '+m[2]+' FPS')
 if(perf.length)summary.splice(0,summary.length,...perf)
 const result={dir,pics,summary}
 fs.writeFileSync(dir+'/result.json',JSON.stringify(result,null,2));return result
 }finally{fs.closeSync(f);fs.unlinkSync(lock)}
}

