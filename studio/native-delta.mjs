import {bodyPaint} from './vehicles.mjs'
import {compile,streetLimit} from './store.mjs'
import {packFleet} from './fleet.mjs'
import {packAir} from './air.mjs'
import {bounds,check} from './model.mjs'

// Identify original rows independently of the compacted export order. Deleting
// one wall panel must not dirty all the houses that follow it in the pack.
export function streetData(doc){
 const keys=[],pack=compile(doc,keys),n=pack.readUInt32LE()
 if(n>streetLimit)throw Error('This street is full')
 while(keys.length<n)keys.push(2000000+keys.length)
 const markers=doc.blocks.filter(b=>b.excavate).map(b=>[b.p,b.s])
 const cuts=markers.length?JSON.stringify([doc.origin,markers]):''
 return {pack,keys,n,cuts,words:new Uint32Array(pack.buffer,pack.byteOffset,pack.length/4)}
}
function same(a,i,b,j){
 if(i<0||j<0)return i===j
 if(a.words[1+9*a.n+i]!==b.words[1+9*b.n+j])return false
 for(let k=1;k<=9;k++)if(a.words[9*i+k]!==b.words[9*j+k])return false
 return true
}
export function streetDelta(base,prev,next){
 if(prev.pack.equals(next.pack)&&prev.n===next.n)return Buffer.alloc(0)
 // Each list is sorted. Walk the union of previous and new identities.
 let i=0,j=0,k=0,offset=0
 const out=Buffer.alloc(48*(prev.n+next.n))
 while(i<prev.n||j<next.n){
 const key=Math.min(prev.keys[i]??Infinity,next.keys[j]??Infinity)
 while(k<base.n&&base.keys[k]<key)k++
 const a=prev.keys[i]===key?i++:-1,b=next.keys[j]===key?j++:-1
 if(same(prev,a,next,b))continue
 const orig=base.keys[k]===key?k:-1
 // New rows beyond the startup pack have no visibility tile. The native
 // overlay gives them the normal street shading and shadow passes.
 let id=orig
 if(orig<0){
 base.extra??=new Map()
 if(!base.extra.has(key))base.extra.set(key,base.n+base.extra.size)
 id=base.extra.get(key)
 if(id>=900000)throw Error('Refresh the native scene to reclaim old rows')
 }
 const op=same(base,orig,next,b)?0:b<0?2:1
 out.writeUInt32LE(id,offset);out.writeUInt32LE(op,offset+4)
 if(op===1){
 next.pack.copy(out,offset+8,4+36*b,40+36*b)
 out.writeUInt32LE(next.words[1+9*next.n+b],offset+44)
 }
 offset+=48
 }
 return out.subarray(0,offset)
}

// The preview has eight stands for road vehicles. A map vehicle borrows the
// first, with its own paint written in where the design leaves it open.
const painted=doc=>({...doc,blocks:doc.blocks.map(b=>b.color==='#000000'?{...b,color:bodyPaint(doc)}:b)})
export function rigData(doc){
 const slot=doc.slot
 if(!Number.isInteger(slot)||slot<0||slot>=48)throw Error('Unknown rig')
 check(doc)
 const road=slot>=20,pack=slot>=12&&!road?packAir(doc,'vertices'):packFleet(road?painted(doc):doc).out,stride=slot<8||road?60:32
 // A vehicle with shaped corners: 60 bytes a block, then 76 more for each, their
 // number and a mark. The preview takes the two halves of a block together.
 const m=pack.length-8,n=road&&m>0&&pack.readUInt32LE(m+4)===0x444e4542?pack.readUInt32LE(m):0,floor=bounds(doc.blocks).lo[1]
 if(n&&m===n*136){
 const both=Buffer.alloc(m);for(let i=0;i<n;i++){pack.copy(both,i*136,i*60,i*60+60);pack.copy(both,i*136+60,n*60+i*76,n*60+i*76+76)}
 return {slot:0,stride:136,pack:both,n,shaped:true,floor}
 }
 return {slot:road?0:slot,stride,pack,n:pack.length/stride,floor}
}
// Coalesce adjacent changes so large wing nodes need one vertex-buffer write.
export function rigDelta(prev,next){
 const {slot,stride,n,pack}=next
 const all=!prev||prev.slot!==slot||prev.n!==n||prev.stride!==stride
 if(!all&&prev.pack.equals(pack))return Buffer.alloc(0)
 const chunks=[]
 const equal=i=>pack.compare(prev.pack,i*stride,(i+1)*stride,i*stride,(i+1)*stride)===0
 for(let i=0;i<n;){
 if(!all&&equal(i)){i++;continue}
 const start=i++
 if(all)i=n
 else while(i<n&&!equal(i))i++
 const header=Buffer.alloc(8)
 header.writeUInt32LE(start);header.writeUInt32LE(i-start,4)
 chunks.push(header,pack.subarray(start*stride,i*stride))
 }
 return Buffer.concat(chunks)
}
