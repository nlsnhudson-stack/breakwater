import fs from 'node:fs'
import {xyz,project,check} from './model.mjs'
const nodes=JSON.parse(fs.readFileSync('assets/nodes.json','utf8'))
const buf=fs.readFileSync('native/run/planes.bin'),specs=[]
let offset=8
export const aircraft=['Kestrel 6','Vector 22','Atlas 90','Meridian 360','Porter 72','Swift 7','Concorde','Sovereign 800']
for(let id=0;id<8;id++){
 const [nv,ni,nb,np]=[0,4,8,12].map(j=>buf.readUInt32LE(offset+j))
 const start=offset+68+nb*48+np*20,end=start+nv*32
 specs.push({start,end,nv,ni,nodes:nodes.filter(n=>n.id===id)})
 offset=end+ni*4
}
export function openAir(id){
 const d=project(aircraft[id]),a=specs[id]
 d.slot=12+id;d.origin=[0,0,0]
 for(let n of a.nodes){
 const lo=[Infinity,Infinity,Infinity],hi=[-Infinity,-Infinity,-Infinity],o=a.start+n.start*32
 for(let j=0;j<n.count;j++)for(let k=0;k<3;k++){const v=buf.readFloatLE(o+j*32+k*4);lo[k]=Math.min(lo[k],v);hi[k]=Math.max(hi[k],v)}
 const p=xyz(k=>(lo[k]+hi[k])/2),s=xyz(k=>Math.max(.0001,hi[k]-lo[k]))
 d.blocks.push({id:'a'+n.i,part:n.name,p,s,mat:4,color:'#'+buf.readUInt32LE(o+24).toString(16).padStart(6,'0')})
 }
 return check(d)
}
export function packAir(d,mesh=false){
 const id=d.slot-12,a=specs[id],base=openAir(id)
 // Live rendering needs just the selected vertex stream, not the 45 MB flight bank.
 const compact=mesh==='vertices'||mesh===true
 const out=Buffer.from(compact?buf.subarray(a.start,a.end):buf)
 if(d.blocks.length!==a.nodes.length)throw Error('Aircraft use fixed node topology. Edit the existing nodes.')
 const draw=mesh===true
 let colors=draw&&new Float32Array(a.nv*3),pos=draw&&new Float32Array(a.nv*3),part=draw&&new Uint32Array(a.nv)
 for(let i=0;i<a.nodes.length;i++){
 const n=a.nodes[i],b=d.blocks[i],orig=base.blocks[i]
 if(b.id!==orig.id)throw Error('Aircraft node order changed')
 const scale=xyz(k=>b.s[k]/orig.s[k]),o=(compact?0:a.start)+n.start*32
 for(let j=0;j<n.count;j++){
 const q=o+32*j
 if(b.color!==orig.color)out.writeUInt32LE(parseInt(b.color.slice(1),16),q+24)
 const paint=out.readUInt32LE(q+24)
 if(draw)part[n.start+j]=i
 for(let k=0;k<3;k++){
 const l=q+k*4
 if(b.p[k]!==orig.p[k]||scale[k]!==1)out.writeFloatLE((out.readFloatLE(l)-orig.p[k])*scale[k]+b.p[k],l)
 if(draw){pos[3*(n.start+j)+k]=out.readFloatLE(l);colors[3*(n.start+j)+k]=Math.pow(((paint>>(16-8*k))&255)/255,2.2)}
 }
 }
 }
 if(mesh==='vertices')return out
 if(mesh)return {pos,colors,part,ix:new Uint32Array(buf.buffer,buf.byteOffset+a.end,a.ni).slice()}
 return {out,filename:'studio-planes.bin',options:' --studio-air='+id}
}
