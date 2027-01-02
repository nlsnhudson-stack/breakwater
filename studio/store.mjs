import {placeCabins} from './air.mjs'
import {placeRoutines} from './routines.mjs'
import {shipPacket} from './ship.mjs'
import {renderCopy} from './surface-pack.mjs'
import {excavate,tourData} from './ground.mjs'
import {fillShelves,shipShelf,openShip,saveShip,resetShip,newShip,removeShip} from './shipshelf.mjs'
import {openTrain,packFleet,placeVehicles,saveVehicle,resetVehicle,reshape,newVehicle,removeVehicle,madeList,openMade} from './fleet.mjs'
import {placeWeapons} from './weapons.mjs'
import {placeHorse,horseFile} from './horses.mjs'
import {checkMove,packMoves,limits as moveLimits,used as usedMoves} from './moves.mjs'
export {fillShelves,shipShelf,openShip,saveShip,resetShip,newShip,removeShip,openTrain,saveVehicle,resetVehicle,reshape,newVehicle,removeVehicle,madeList,openMade}
import fs from 'node:fs'
import path from 'node:path'
import {execFile} from 'node:child_process'
import {promisify} from 'node:util'
import {PNG} from 'pngjs'
import {lots} from './bell-recipes.mjs'
import {axes,xyz,add,sub,bounds,check,project,transact,materials,vector} from './model.mjs'
import {swung,turnBlock,doorGroups,bellDoors,hingeBell} from './doors.mjs'
import {learn,masters,masterOf,fold,unfold} from './masters.mjs'
import {checkMap,starting,bounds as bounds2,testDrive,mapVehicle} from './maps.mjs'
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
// Brick and glass use the same paint bits for their own patterns.
const marked=mat=>mat===0||mat===6||mat===7
const finishOf=(row,mat)=>marked(mat)&&data[row*36+36]===mat?data[row*36+31]>>4&7:0
// Projects saved before finishes existed take them from the street they copy.
export function freshen(d){
 for(const b of d.blocks??[])if(b.skin===undefined&&/^r\d+$/.test(b.id)&&!b.surface&&!b.finish){const k=finishOf(+b.id.slice(1),b.mat);if(k)b.skin=k}
 return d
}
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
 const skin=marked(mat)?data[o+27]>>4&7:0
 return {id:'r'+i,p,s,part,color,mat,floor,...(skin?{skin}:{}),key:keys[i],taper:data.readUInt32LE(base+4*i)}
 })
 const box=bounds(d.blocks);d.origin=[box.c[0],box.lo[1],box.c[2]]
 for(let b of d.blocks)b.p=sub(b.p,d.origin)
 return check(d)
}
// Owners 63034-63099 are unused by Bell Street, yet the engine already treats
// them as buildings: floors, bearing walls and collapse. A new building takes
// one and stands on an existing plot in place of the house there.
export const newPlot=o=>Number.isInteger(o)&&o>=63034&&o<63100
export function plotFor(owner){
 const lot=lots.find(l=>l.owner===owner)
 if(!lot)throw Error('Choose one of the 34 Bell Street plots')
 return {owner:63034+owner-63000,plot:owner,origin:[lot.x,.18,lot.z],turn:(4-lot.turn)%4,width:lot.w}
}
export const plots=lots.map(l=>({plot:l.owner,type:l.type,width:l.w}))
// A new project with one building standing on a Bell Street plot.
export function buildOn(plot,spec,name,link){
 const s=plotFor(plot),d=project(slug(name??(link?.master??spec.style??'New building')+' plot '+(plot-62999)))
 d.owner=s.owner;d.plot=s.plot;d.origin=s.origin
 return transact(d,[{op:'construct',...(link?{master:link.master,own:link.own}:{spec}),turn:s.turn}]).doc
}
// What stood there before: the untouched street, for comparisons.
export const originalOf=d=>loadBell(d.plot??d.owner)
export function compile(d,rowKeys){
 check(d)
 const scope=new Set(d.scene||[d.owner??63252])
 if(d.plot!==undefined){if(!newPlot(d.owner)||!(d.plot>=63000&&d.plot<63034)||d.scene)throw Error('Invalid building plot');scope.add(d.plot)}
 const owner=d.scene?Math.max(63251,...d.scene)+1:d.owner??63252
 for(const p of d.plots||[]){if(!(p>=63000&&p<63034)||!d.scene?.includes(p+34)||d.scene.includes(p))throw Error('Invalid building plot');scope.add(p)}
 if(d.scene&&d.scene.some(o=>!Number.isInteger(o)||o<63000||o>63500||(o<63252&&!groups.has(o)&&!newPlot(o))))throw Error('Invalid scene group')
 if(d.owner!==undefined&&(!owner||!groups.has(owner)&&!newPlot(owner)))throw Error('Invalid owner')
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
 const first=new Map(),made=new Map()
 for(const i of ids)if(keys[i]&&!first.has(keys[i]))first.set(keys[i],mapping.get(i))
 for(let j=0;j<n;j++){
 const i=ids[j],src=i!==undefined,a=4+36*i,o=4+36*j,b=src?updates.get(i):extra[j-ids.length]
 if(rowKeys)rowKeys.push(src?i:count+j-ids.length)
 if(src)data.copy(out,o,a,a+36)
 let authored=0,taper=src?data.readUInt32LE(base+4*i):0,key=src?keys[i]:0
 if(b){
 const target=d.scene&&b.owner!=null?b.owner:owner
 if(target!==owner&&!scope.has(target))throw Error('Invalid scene target')
 const pos=add(d.origin,b.p)
 if(Math.abs(pos[0])>200||Math.abs(pos[2])>200||Math.abs(pos[1])>180||Math.max(...b.s)>200)throw Error('Outside Bell Street testing area')
 pos[2]+=5376
 for(let k of axes){out.writeFloatLE(pos[k],o+4*k);out.writeFloatLE(b.s[k],o+12+k*4)}
 const floor=b.floor??0
 if(!Number.isInteger(floor)||floor<0||floor>99)throw Error('Invalid floor')
 out.writeUInt32LE(parseInt(b.color.slice(1),16)+((src?data[a+27]&(marked(b.mat)?15:255):0)+(marked(b.mat)?(b.skin??(src?finishOf(i,b.mat):0))*16:0))*16777216,o+24)
 out.writeUInt32LE(target*100+floor,o+28)
 out.writeUInt32LE((src?data.readUInt32LE(a+32)&~255:target>=63100?1024:0)+b.mat+(!src&&b.post&&target<63100?256:0)+(!src&&b.excavate?0x40000000:0)+(!src&&b.mat===7&&b.lamp?32768:0),o+32)
 taper=b.taper||0;key=b.key||0
 // Loose furniture made here: the first block of each item is its key row.
 if(!src&&b.item){const id=target+'|'+b.item;if(!made.has(id))made.set(id,j);authored=made.get(id)}
 if(key&&owners[key]!==target)throw Error('Invalid component key')
 }
 out.writeUInt32LE(taper,t+4*j);out.writeInt32LE(authored||first.get(key)||0,t+4*(n+j))
 }
 return excavate(out,d.blocks.filter(b=>b.excavate).map(b=>{
 const [x,,z]=add(d.origin,b.p)
 return [x,z+5376,b.s[0],b.s[2]]
 }))
}
// The street as the engine plays it. Every door is there twice, shut and open,
// with a table of which rows belong together. The engine shows one of the two.
export const streetLimit=500000
export function streetPack(d){
 const keys=[],pack=compile(d,keys),n=pack.readUInt32LE(),extra=d.blocks.filter(b=>!b.id.startsWith('r')),at=new Map()
 keys.forEach((k,j)=>{if(k>=count)at.set(extra[k-count],j)})
 const groups=[...doorGroups(extra).values()].map(list=>list.map(b=>({b:{...b,p:add(add(b.p,d.origin),[0,0,5376])},j:at.get(b)})))
 // Bell Street's own front doors, unless the house has been changed.
 const old=new Map()
 for(let j=0;j<keys.length;j++)if(keys[j]<count){
 const o=4+36*j,owner=Math.floor(pack.readUInt32LE(o+28)/100);if(owner<63000||owner>=63034)continue
 if(!old.has(owner))old.set(owner,[])
 old.get(owner).push({j,mat:pack[o+32],p:xyz(k=>pack.readFloatLE(o+4*k)),s:xyz(k=>pack.readFloatLE(o+12+4*k)),taper:pack.readUInt32LE(4+36*n+4*j)})
 }
 for(const [owner,rows] of old)for(const g of bellDoors(rows)){
 const {turn}=plotFor(owner),to=v=>turnBlock({p:v,s:[1,1,1]},turn).p,inside=to([0,0,-1]),right=to([-1,0,0])
 hingeBell(g,Math.round(inside[g.along]),Math.round(right[2-g.along]),String(owner))
 groups.push(g.rows.map(b=>({b,j:b.j})))
 }
 if(!groups.length)return pack
 const pairs=groups.reduce((a,g)=>a+g.length,0),m=n+pairs,out=Buffer.alloc(4+44*m+12+32*groups.length+8*pairs)
 if(m>streetLimit)throw Error('This street has '+m.toLocaleString('en-GB')+' blocks. The most it can hold is '+streetLimit.toLocaleString('en-GB'))
 out.writeUInt32LE(m);pack.copy(out,4,4,4+36*n);for(const k of [36,40])pack.copy(out,4+k*m,4+k*n,4+(k+4)*n)
 let j=n,o=4+44*m,first=0,p=o+12+32*groups.length
 ;[0x524f4f44,groups.length,pairs].forEach((v,i)=>out.writeUInt32LE(v,o+4*i));o+=12
 for(const g of groups){
 const main=g.reduce((a,v)=>v.b.s[0]*v.b.s[1]*v.b.s[2]>a.b.s[0]*a.b.s[1]*a.b.s[2]?v:a).b,{h,swing,shut}=main.door,H=[main.p[0]+h[0],main.p[2]+h[1]]
 ;[H[0],main.p[1],H[1],swing].forEach((v,i)=>out.writeFloatLE(v,o+4*i));[first,g.length,+shut,Math.floor(pack.readUInt32LE(4+36*g[0].j+28)/100)].forEach((v,i)=>out.writeInt32LE(v,o+16+4*i));o+=32;first+=g.length
 for(const {b,j:i} of g){
 const t=swung({...b,door:{h:[H[0]-b.p[0],H[1]-b.p[2]],swing,shut}})
 out.copy(out,4+36*j,4+36*i,40+36*i)
 for(const k of axes){out.writeFloatLE(t.p[k],4+36*j+4*k);out.writeFloatLE(t.s[k],16+36*j+4*k)}
 out.writeUInt32LE(t.taper||0,4+36*m+4*j)
 out.writeInt32LE(shut?i:j,p);out.writeInt32LE(shut?j:i,p+4);p+=8;j++
 }
 }
 return out
}
// ---- Masters and saved projects ---------------------------------------------
const shelf='library/masters/'
export function loadMasters(){
 const read=f=>{try{return JSON.parse(fs.readFileSync(shelf+f,'utf8'))}catch(e){throw Error('The master file '+f+' cannot be read: '+e.message)}}
 learn(fs.existsSync(shelf)?fs.readdirSync(shelf).filter(f=>f.endsWith('.json')).sort().map(read):[])
 return masters()
}
export function saveMaster(m,fresh){
 const f=shelf+slug(m.name)+'.json'
 fs.mkdirSync(shelf+'history',{recursive:true})
 if(fs.existsSync(f)){if(fresh)throw Error('There is already a master called '+m.name);fs.copyFileSync(f,shelf+'history/'+m.name+'-'+Date.now()+'.json')}
 fs.writeFileSync(f+'.tmp',JSON.stringify(m));fs.renameSync(f+'.tmp',f)
 return loadMasters()
}
// Which saved projects hold copies of a master, and how many.
export function usedBy(name){
 const out=[]
 for(const f of fs.existsSync('projects')?fs.readdirSync('projects'):[]){
 if(!f.endsWith('.bwproject'))continue
 const text=fs.readFileSync('projects/'+f,'utf8');if(!text.includes('"master":'+JSON.stringify(name)))continue
 out.push({project:f.slice(0,-10),copies:Object.values(JSON.parse(text).recipes??{}).filter(r=>r.master===name).length})
 }
 return out
}
export const openProject=f=>check(unfold(freshen(JSON.parse(fs.readFileSync(f,'utf8').replace(/^\uFEFF/,'')))))
loadMasters()
export function slug(name){if(!/^[a-zA-Z0-9][ a-zA-Z0-9._-]{0,75}$/.test(name))throw Error('Use a short filename starting with a letter or digit');return name}
export function save(d){
 check(d);let f='projects/'+slug(d.name)+'.bwproject'
 fs.mkdirSync('projects/history',{recursive:true})
 if(fs.existsSync(f))fs.copyFileSync(f,'projects/history/'+d.name+'-'+Date.now()+'.bwproject')
 fs.writeFileSync(f+'.tmp',JSON.stringify(fold(d)));fs.renameSync(f+'.tmp',f);return f
}
// ---- Maps --------------------------------------------------------------------
export const listMaps=()=>fs.existsSync('maps')?fs.readdirSync('maps').filter(f=>f.endsWith('.bwmap')).map(f=>f.slice(0,-6)):[]
export const loadMap=name=>checkMap(JSON.parse(fs.readFileSync('maps/'+slug(name)+'.bwmap','utf8')))
export function saveMap(m){
 checkMap(m);const f='maps/'+slug(m.name)+'.bwmap'
 fs.mkdirSync('maps/history',{recursive:true})
 if(fs.existsSync(f))fs.copyFileSync(f,'maps/history/'+m.name+'-'+Date.now()+'.bwmap')
 fs.writeFileSync(f+'.tmp',JSON.stringify(m));fs.renameSync(f+'.tmp',f);return f
}
// Drive a vehicle as it is on screen now, saved or not.
export const driveVehicle=d=>{fillShelves();return playMap(testDrive(d.made!==undefined?d.name:d.slot-mapVehicle),d)}
// ---- Movements ------------------------------------------------------------------
const moveDir=process.env.STUDIO_MOVES??'library/moves',moveFile=n=>moveDir+'/'+slug(n)+'.json'
export const loadMoves=()=>fs.existsSync(moveDir)?fs.readdirSync(moveDir).filter(f=>f.endsWith('.json')).sort().map(f=>checkMove(JSON.parse(fs.readFileSync(moveDir+'/'+f,'utf8')))):[]
const keepMove=n=>{const f=moveFile(n);if(!fs.existsSync(f))return;fs.mkdirSync(moveDir+'/history',{recursive:true});fs.copyFileSync(f,moveDir+'/history/'+slug(n)+'-'+Date.now()+'.json')}
export function saveMove(m,fresh){
 m=checkMove(m);const f=moveFile(m.name);if(fresh&&fs.existsSync(f))throw Error('There is already a movement called '+m.name)
 if(!fs.existsSync(f)&&loadMoves().length>=moveLimits.moves)throw Error('There is room for '+moveLimits.moves+' movements')
 fs.mkdirSync(moveDir,{recursive:true});keepMove(m.name);fs.writeFileSync(f+'.tmp',JSON.stringify(m,null,1));fs.renameSync(f+'.tmp',f);return m
}
export function removeMove(n){if(usedMoves[n])throw Error('The game needs '+n+'. Change it instead');keepMove(n);fs.rmSync(moveFile(n));return loadMoves()}
export function placeMoves(dir){placeCabins(dir);const f=path.join(dir,'moves.bin'),b=packMoves(loadMoves());if(fs.existsSync(f)&&fs.readFileSync(f).equals(b))return;fs.writeFileSync(f+'.partial',b);fs.renameSync(f+'.partial',f)}
export async function peopleFile(){
 await promisify(execFile)(process.execPath,['people/bake.mjs','native/run/people.bin'],{env:{...process.env,ELECTRON_RUN_AS_NODE:'1'},maxBuffer:1e7,windowsHide:true});return fs.readFileSync('native/run/people.bin')
}
// Play a map. It loads alone, with no other town in memory.
async function packed(m){
 // The people of the town are drawn from code too, and only again when that changes.
 await peopleFile();placeMoves('native/run');placeWeapons('native/run');horseFile();placeHorse('native/run')
 const from='native/run/studio-map.json',to='native/run/map.bwworld';fs.writeFileSync(from,JSON.stringify(m))
 try{const {stdout}=await promisify(execFile)(process.execPath,['packjob.mjs',from,to],{env:{...process.env,ELECTRON_RUN_AS_NODE:'1'},maxBuffer:1e8,windowsHide:true});placeRoutines('native/run');return JSON.parse(stdout.slice(stdout.lastIndexOf('REPORT ')+7))}
 catch(e){throw Error(/^\s*(?:Error: )(.+)$/m.exec(e.stderr??'')?.[1]??e.message)}finally{fs.rmSync(from,{force:true})}
}
export async function playMap(m,vehicle){
 const lock='native/run/studio.lock',f=fs.openSync(lock,'wx')
 try{
  checkMap(m);const report=await packed(m);placeVehicles('native/run',undefined,vehicle)
  await promisify(execFile)(path.resolve('native/run/StudioFleet06.exe'),['--map'],{cwd:path.resolve('native/run')})
  return report
 }finally{fs.closeSync(f);fs.unlinkSync(lock)}
}
// A picture of a map from above and from the street, without playing it.
export async function lookMap(m,tag='map'){
 const lock='native/run/studio.lock',f=fs.openSync(lock,'wx')
 try{
  checkMap(m);const report=await packed(m),dir='review/'+slug(tag)+'-'+Date.now();fs.mkdirSync(dir)
  const b=m.clip??bounds2(m),r=Math.min(150,Math.max(b.x1-b.x0,b.z1-b.z0)/2+10),[x,z]=[(b.x0+b.x1)/2,(b.z0+b.z1)/2],s=starting(m),h=1.7
  placeVehicles('native/run')
  fs.writeFileSync('native/run/map.views',`map-above 0 ${x-r*.55} ${r*.75} ${z+r*.95} ${x} 0 ${z} .6\nmap-street 0 ${s.x} ${h} ${s.z} ${s.x+Math.sin(s.yaw)*20} ${h+1} ${s.z-Math.cos(s.yaw)*20} .6\n`)
  await promisify(execFile)('powershell.exe',['-NoProfile','-ExecutionPolicy','Bypass','-File',path.resolve('native/Test-Native.ps1'),'-Name','StudioFleet06','-Label','studio','-Options','--map --map-shots','-Width','1600','-Height','900'],{windowsHide:true,timeout:200000})
  const pics=['above','street'].map(k=>{png('map-'+k,dir+'/'+k+'.png');return dir+'/'+k+'.png'})
  return {...report,dir,pics}
 }finally{fs.closeSync(f);fs.unlinkSync(lock)}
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
export const suites=['input','input --studio-local','rooms','lights','motors','collapse','heavy','fire','sound','stream','crush','impacts','bench','bench --walk-only','bench --load-only']
export function exportAsset(doc){
 const {doc:d,table}=renderCopy(doc)
 const f='projects/'+slug(d.name)+(d.slot==null?'.bwpack':'.dat')
 const pack=d.slot==null?streetPack(d):packFleet(d).out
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
 if(d.slot!==undefined){const {out,options:args,filename}=packFleet(copy);fs.writeFileSync('native/run/'+filename,out);options+=args}else{const pack=streetPack(copy);fs.writeFileSync('native/run/studio.bwpack',pack);options+=' --studio-pack'}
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

