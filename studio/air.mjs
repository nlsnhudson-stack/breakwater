import {cabinSetup} from './cabin-tools.mjs'
import fs from 'node:fs'
import {xyz,project,check} from './model.mjs'
import {packPlanes,planeNames} from './planes.mjs'
// The aircraft of the new map in the editor. Each opens as its named pieces: a
// piece can be moved, stretched and repainted, and a saved aircraft is the one
// every map flies. The numbers of the old fleet that have no aircraft are null.
export const aircraft=[0,1,2,3,4,5,6,7].map(i=>planeNames[i]??null)
const shelf=()=>(process.env.STUDIO_VEHICLES??'library/vehicles')+'/planes/',shelved=id=>shelf()+aircraft[id]+'.json'
let bank;const drawn=()=>bank??=packPlanes()
const colour=(b,o)=>b.readUInt32LE(o+24)&0xffffff,opened=[]
function spec(id){
 const w=drawn().where.find(w=>w.slot===id);if(!w)throw Error('There is no aircraft with this number')
 return {start:w.at,end:w.at+w.nv*32,nv:w.nv,ni:w.ni,nodes:w.names.map(n=>({name:n.name,start:n.v,count:n.verts})).filter(n=>n.count)}
}
function pristine(id){
 if(opened[id])return opened[id]
 const a=spec(id),buf=drawn().data,d=project(aircraft[id])
 d.slot=12+id;d.origin=[0,0,0]
 a.nodes.forEach((n,i)=>{
  const lo=[Infinity,Infinity,Infinity],hi=[-Infinity,-Infinity,-Infinity],o=a.start+n.start*32,tally=new Map()
  for(let j=0;j<n.count;j++){for(let k=0;k<3;k++){const v=buf.readFloatLE(o+j*32+k*4);lo[k]=Math.min(lo[k],v);hi[k]=Math.max(hi[k],v)}const c=colour(buf,o+j*32);tally.set(c,(tally.get(c)??0)+1)}
  // A piece goes by its main colour. Repainting it leaves lettering and trim alone.
  const main=[...tally].sort((a,b)=>b[1]-a[1])[0][0]
  d.blocks.push({id:'a'+i,part:n.name,p:xyz(k=>(lo[k]+hi[k])/2),s:xyz(k=>Math.max(.0001,hi[k]-lo[k])),mat:4,color:'#'+main.toString(16).padStart(6,'0')})
 })
 return opened[id]=check(d)
}
// One saved from an aircraft that has since been rebuilt out of other parts fits
// nothing any more. Its file is left alone and the aircraft opens as it is now.
const fits=(id,d)=>{const now=pristine(id).blocks;return d.blocks.length===now.length&&d.blocks.every((b,i)=>b.id===now[i].id&&b.part===now[i].part)}
export function openAir(id,original=true){
 if(!original&&aircraft[id]&&fs.existsSync(shelved(id))){const d=check(JSON.parse(fs.readFileSync(shelved(id),'utf8')));if(fits(id,d))return d}
 return structuredClone(pristine(id))
}
export function saveAir(d){cabinSetup(d);const id=d.slot-12;packAir(d,'vertices');fs.mkdirSync(shelf(),{recursive:true});fs.writeFileSync(shelved(id),JSON.stringify(d));return d}
export function resetAir(id){
 const f=shelved(id);if(fs.existsSync(f)){fs.mkdirSync(shelf()+'history',{recursive:true});fs.renameSync(f,shelf()+'history/'+aircraft[id]+'-'+Date.now()+'.json')}
 return openAir(id)
}
// The file the game flies from: every aircraft, with the saved ones as saved.
export function placeAircraft(dir){
 let data=drawn().data
 for(let id=0;id<8;id++)if(aircraft[id]&&fs.existsSync(shelved(id))){const a=spec(id);if(data===bank.data)data=Buffer.from(data);packAir(openAir(id,false),'vertices').copy(data,a.start)}
 const f=dir+'/new-planes.bin';if(!fs.existsSync(f)||!fs.readFileSync(f).equals(data)){fs.writeFileSync(f+'.partial',data);fs.renameSync(f+'.partial',f)}
}
export function packAir(d,mesh=false){
 const id=d.slot-12,a=spec(id),base=pristine(id),buf=drawn().data
 // Live rendering needs just the selected vertex stream, not the whole bank.
 const compact=mesh==='vertices'||mesh===true
 const out=Buffer.from(compact?buf.subarray(a.start,a.end):buf)
 if(d.blocks.length!==a.nodes.length)throw Error('Aircraft use fixed node topology. Edit the existing nodes.')
 const draw=mesh===true
 let colors=draw&&new Float32Array(a.nv*3),pos=draw&&new Float32Array(a.nv*3),part=draw&&new Uint32Array(a.nv)
 if(draw)for(let j=0;j<a.nv;j++)for(let k=0;k<3;k++)pos[3*j+k]=out.readFloatLE(32*j+k*4)
 for(let i=0;i<a.nodes.length;i++){
  const n=a.nodes[i],b=d.blocks[i],orig=base.blocks[i]
  if(b.id!==orig.id)throw Error('Aircraft node order changed')
  const scale=xyz(k=>b.s[k]/orig.s[k]),o=(compact?0:a.start)+n.start*32,paint=b.color!==orig.color,was=parseInt(orig.color.slice(1),16),now=parseInt(b.color.slice(1),16)
  for(let j=0;j<n.count;j++){
   const q=o+32*j,whole=out.readUInt32LE(q+24)
   if(paint&&(whole&0xffffff)===was)out.writeUInt32LE((whole&0xff000000|now)>>>0,q+24)
   const c=out.readUInt32LE(q+24)
   if(draw)part[n.start+j]=i
   for(let k=0;k<3;k++){
    const l=q+k*4
    if(b.p[k]!==orig.p[k]||scale[k]!==1)out.writeFloatLE((out.readFloatLE(l)-orig.p[k])*scale[k]+b.p[k],l)
    if(draw){pos[3*(n.start+j)+k]=out.readFloatLE(l);colors[3*(n.start+j)+k]=Math.pow(((c>>(16-8*k))&255)/255,2.2)}
   }
  }
 }
 if(mesh==='vertices')return out
 if(mesh)return {pos,colors,part,ix:Uint32Array.from({length:a.ni},(_,j)=>buf.readUInt32LE(a.end+4*j))}
 return {out,filename:'studio-new-planes.bin',options:' --studio-air='+id}
}

export function packCabins(docs){
 const b=Buffer.alloc(4+8*112);b.write('CAB1')
 for(let i=0;i<8;i++){
  const c=cabinSetup(docs[i]??{}),at=4+i*112
  b.writeFloatLE(c.height,at);b.writeFloatLE(c.inset,at+4);b.writeUInt32LE(+c.stairs,at+8);b.writeUInt32LE(c.points.length,at+12)
  c.points.flat().forEach((v,k)=>b.writeFloatLE(v,at+16+4*k))
 }
 return b
}
export function placeCabins(dir){
 const file=dir+'/cabin.bin',data=packCabins(aircraft.map((name,i)=>name&&fs.existsSync(shelved(i))?openAir(i,false):null))
 if(fs.existsSync(file)&&fs.readFileSync(file).equals(data))return
 fs.writeFileSync(file+'.partial',data);fs.renameSync(file+'.partial',file)
}
