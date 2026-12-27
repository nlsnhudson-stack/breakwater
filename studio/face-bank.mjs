import fs from 'node:fs'
import path from 'node:path'
import {designs,emotions,muscles} from './face-rig.mjs'
import {dress,seedOf} from './people/looks.mjs'

// Fixed-size little-endian records shared with native/face_overrides.inc.
// Keep each base head's latest published copy. Missing slots use built-in art.
const stride=352, bytes=8+6*stride, magic=0x43465742
const styles=['','Buzz','Crop','Side','Quiff','Receding','Curls','Long','Wavy','Bob','Bun','PonyTail','Afro','Mohawk']
const fields=['jaw','chin','nose','cheek','brows','eye','freckles','beard','width','height']
function check(ok){if(!ok)throw Error('Invalid Studio face data')}
export function publishFace(dir,{design,restore=false}){
 const s=design.shape
 const name=Object.keys(designs).find(n=>designs[n].seed===s.seed)
 check(name)
 const ref=dress(seedOf(s.seed),'civilian')
 const slot=Array.from('ABCDEF').findIndex(c=>ref.kit.has('Head'+c))
 check(slot>=0)
 const file=path.join(dir,'faces.bin')
 let buf=Buffer.alloc(bytes)
 if(fs.existsSync(file)){
  buf=fs.readFileSync(file)
  check(buf.length===bytes&&buf.readUInt32LE()===magic&&buf.readUInt32LE(4)===1)
 }else{
  buf.writeUInt32LE(magic);buf.writeUInt32LE(1,4)
 }
 const start=8+stride*slot
 buf.fill(0,start,start+stride)
 if(!restore){
  const hair=styles.indexOf(s.hair??'')
  check(hair>=0&&typeof s.specs==='boolean')
  let mask=1
  if((s.hair??'')!==(ref.locks??''))mask|=2
  if(s.specs!==ref.kit.has('Specs'))mask|=4
  const colours=['Skin','Hair','Eye'].map((key,i)=>{
   const x=s.colours[key]
   check(Number.isInteger(x)&&x>=0&&x<=0xffffff)
   if(x!==ref.colour[key])mask|=8<<i
   return x
  })
  let at=start
  for(const x of [mask,hair,+s.specs,...colours])at=buf.writeUInt32LE(x,at)
  function scalar(obj,key){
   const x=obj[key],low=['mouth','clench','freckles','beard'].includes(key)?0:-1
   check(Number.isFinite(x)&&x>=low&&x<=1)
   at=buf.writeFloatLE(x,at)
  }
  for(const k of fields)scalar(s,k)
  for(const mood of emotions)for(const k of muscles)scalar(design.poses[mood],k)
  check(at===start+stride)
 }
 // Never expose a half-written record to a running game.
 const tmp=file+'.'+process.pid+'.tmp'
 fs.writeFileSync(tmp,buf,{flag:'wx'})
 try{fs.renameSync(tmp,file)}finally{fs.rmSync(tmp,{force:true})}
 return name
}
