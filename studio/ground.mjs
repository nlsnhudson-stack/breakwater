// Split only the fixed ground and paving rows in a compiled Studio pack.
// Retain the original row numbers for all source keys and slopes.
export function excavate(pack,cuts){
 if(!cuts.length)return pack
 if(cuts.length>64)throw Error('Too many excavations')
 const n=pack.readUInt32LE(),rows=[],extra=[]
 for(let i=0;i<9;i++){
 const o=4+36*i,read=k=>pack.readFloatLE(o+k*4)
 if(pack.readUInt32LE(o+28)!==0)throw Error('Unexpected street base')
 let slabs=[[read(0)-read(3)/2,read(2)-read(5)/2,read(0)+read(3)/2,read(2)+read(5)/2]]
 for(const [x,z,w,d] of cuts){
 if(w>60||d>60||w<.2||d<.2)throw Error('Invalid excavation')
 slabs=slabs.flatMap(([l,t,r,b])=>{
 const L=Math.max(x-w/2,l),R=Math.min(x+w/2,r),T=Math.max(z-d/2,t),B=Math.min(z+d/2,b)
 if(L>=R||T>=B)return [[l,t,r,b]]
 return [[l,t,L,b],[R,t,r,b],[L,t,R,T],[L,B,R,b]].filter(([a,c,e,f])=>e-a>.001&&f-c>.001)
 })
 }
 if(!slabs.length)throw Error('Excavation would remove a complete pavement')
 for(const [j,[l,t,r,b]] of slabs.entries()){
 const row=Buffer.from(pack.subarray(o,o+36))
 row.writeFloatLE((l+r)/2);row.writeFloatLE((t+b)/2,8);row.writeFloatLE(r-l,12);row.writeFloatLE(b-t,20)
 ;(j?extra:rows).push(row)
 }
 }
 const m=n+extra.length,out=Buffer.alloc(4+44*m)
 out.writeUInt32LE(m);pack.copy(out,4,4,4+36*n)
 rows.forEach((b,i)=>b.copy(out,4+36*i));extra.forEach((b,i)=>b.copy(out,4+36*(i+n)))
 for(const k of [36,40])pack.copy(out,4+k*m,4+k*n,4+(k+4)*n)
 return out
}
export function tourData(route){
 if(!Array.isArray(route)||!route.length||route.length>80)throw Error('Expected 1–80 tour records')
 const buf=Buffer.alloc(4+32*route.length);buf.writeInt32LE(route.length)
 for(const [i,{from,to,lens=.52,walk=false}] of route.entries()){
 if(![from,to].every(p=>Array.isArray(p)&&p.length===3&&p.every(k=>Number.isFinite(k)&&Math.abs(k)<=200))||
 !Number.isFinite(lens)||lens<.02||lens>2||Math.hypot(from[0]-to[0],from[2]-to[2])<.06||
 ![false,true,'continue'].includes(walk))throw Error('Invalid tour record '+i)
 buf.writeInt32LE(walk==='continue'?2:walk?1:0,4+32*i)
 ;[...from,...to,lens].forEach((v,j)=>buf.writeFloatLE(v,8+32*i+4*j))
 }
 return buf
}
