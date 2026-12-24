import {surface,surfaces} from './workshop.mjs'

// Studio-only render copies use palette references in the 24-bit ink field.
// Skip literal colours in that range. Never replace a colour in the project.
const first=0x01f000,limit=4096
const rgb=c=>parseInt(c.slice(1),16)
const channel=c=>[16,8,0].map(k=>(rgb(c)>>k&255)/255)
export function renderCopy(doc,live=false){
 if(!doc.blocks.some(b=>b.surface))return {doc,table:Buffer.alloc(0)}
 const reserved=new Set(doc.blocks.filter(b=>!b.surface).map(b=>rgb(b.color)-first))
 const entries=new Map(),table=Buffer.alloc(limit*48)
 let count=0
 const blocks=doc.blocks.map(b=>{
  if(!b.surface)return b
  const s=surface(b.surface.kind,b.surface)
  const key=JSON.stringify([s,b.color])
  if(!entries.has(key)){
   while(reserved.has(count))count++
   if(count>=limit)throw Error('Too many distinct workshop finishes')
   const values=Object.entries(surfaces[s.kind].fields).filter(([,f])=>f[4]).map(([k,f])=>s[k]/(f[4]==='mm'?1000:100))
   while(values.length<4)values.push(0)
   const origin=doc.slot==null?doc.origin[1]:(doc.slot>=12&&doc.slot<20)?0:live?12:doc.slot===11?-4:(doc.slot>=8&&doc.slot<20)?-1.19:0
   const row=[...channel(b.color),Object.keys(surfaces).indexOf(s.kind)+1,...values,...channel(s.joint||'#000000'),origin]
   row.forEach((v,i)=>table.writeFloatLE(v,count*48+i*4))
   entries.set(key,'#'+(first+count++).toString(16).padStart(6,'0'))
  }
  return {...b,color:entries.get(key)}
 })
 return {doc:{...doc,blocks},table:table.subarray(0,count*48)}
}
