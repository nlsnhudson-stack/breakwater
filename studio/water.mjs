// Rivers, the sea, docks and lakes. Water lies four metres below town level.
// Each piece of water carves its own bed, and its edges are a grassy bank, a
// beach or a quay wall. No files and no engine.
//
//   water {id, kind:'River', pts:[{x,z,w,edge?}], deep?}      w is the width there
//         {id, kind:'Deep', pts, deep?}                     where the sea bed falls away
//         {id, kind:'Sea'|'Dock'|'Lake', pts:[{x,z,edge?}], deep?}   a closed shape
//
// `edge` describes the stretch from that point to the next one.
import {outline,smooth,clamp} from './ways.mjs'
import {inside} from './areas.mjs'
export const waterY=-4,waterEdges=['Bank','Beach','Wall'],waterKinds=['River','Sea','Dock','Lake','Deep']
const hyp=Math.hypot,bin=48,far=130,key=(i,j)=>(i+4096)*8192+j+4096
const usual={River:['Bank',5.5],Sea:['Beach',9],Dock:['Wall',8.5],Lake:['Bank',4],Deep:['Bank',45]}
export const colours={sand:0xd8c596,wet:0xb29d70,mud:0x6d644a,bed:0x54503c}
export function waterOf(map){
 const every=(map.waters??[]).map((w,n)=>{
  const [edge,deep]=usual[w.kind]??usual.River,D=w.deep??deep,segs=[]
  if(w.kind==='River'){
   // One smooth line down the middle, with the width carried along it.
   const line=[];w.pts.forEach((p,i)=>{if(i+1<w.pts.length){const l=outline([w.pts[i-1]??p,p,w.pts[i+1],w.pts[i+2]??w.pts[i+1]].map(q=>({x:q.x,z:q.z,up:q.w})).filter((q,k,a)=>!k||hyp(q.x-a[k-1].x,q.z-a[k-1].z)>.01)),at=q=>l.reduce((b,v,k)=>hyp(v.x-q.x,v.z-q.z)<hyp(l[b].x-q.x,l[b].z-q.z)?k:b,0),a=at(p),b=at(w.pts[i+1]);let last=null
     for(let k=a;k<=b;k++)if(!last||k===b||hyp(l[k].x-last.x,l[k].z-last.z)>=8){if(k===b&&last&&hyp(l[k].x-last.x,l[k].z-last.z)<3)line.pop();last=l[k];line.push({x:last.x,z:last.z,h:last.up/2,edge:p.edge??edge})}}})
   const pts=line.filter((p,i)=>!i||hyp(p.x-line[i-1].x,p.z-line[i-1].z)>.5);for(let i=1;i<pts.length;i++)segs.push({a:pts[i-1],b:pts[i],edge:pts[i-1].edge});w={...w,line:pts}
  }else w.pts.forEach((p,i)=>segs.push({a:p,b:w.pts[(i+1)%w.pts.length],edge:p.edge??edge}))
  const bins=new Map();for(const s of segs){const m=far+Math.max(s.a.h??0,s.b.h??0);s.l=hyp(s.b.x-s.a.x,s.b.z-s.a.z);s.tx=(s.b.x-s.a.x)/s.l;s.tz=(s.b.z-s.a.z)/s.l
   for(let i=Math.floor((Math.min(s.a.x,s.b.x)-m)/bin);i<=Math.floor((Math.max(s.a.x,s.b.x)+m)/bin);i++)for(let j=Math.floor((Math.min(s.a.z,s.b.z)-m)/bin);j<=Math.floor((Math.max(s.a.z,s.b.z)+m)/bin);j++){
    // Leave out what cannot come near this square.
    const cx=(i+.5)*bin,cz=(j+.5)*bin,t=clamp((cx-s.a.x)*s.tx+(cz-s.a.z)*s.tz,0,s.l);if(hyp(cx-s.a.x-s.tx*t,cz-s.a.z-s.tz*t)>m+35)continue
    const k=key(i,j);let q=bins.get(k);if(!q)bins.set(k,q=[]);q.push(s)}}
  const xs=w.pts.map(p=>p.x),zs=w.pts.map(p=>p.z);return {w,n,segs,bins,deep:D,area:w.kind!=='River',x0:Math.min(...xs),x1:Math.max(...xs),z0:Math.min(...zs),z1:Math.max(...zs)}
 })
 const list=every.filter(v=>v.w.kind!=='Deep'),deeps=every.filter(v=>v.w.kind==='Deep')
 if(!list.length)return null
 // How far a point is from the water's edge (negative in the water), and what
 // sort of edge that is. Undefined when there is no water near.
 const one=(v,x,z)=>{
  let d=1e9,edge='Bank';const l=v.bins.get(key(Math.floor(x/bin),Math.floor(z/bin)))
  if(l)for(const s of l){const t=clamp((x-s.a.x)*s.tx+(z-s.a.z)*s.tz,0,s.l),e=hyp(x-s.a.x-s.tx*t,z-s.a.z-s.tz*t)-(v.area?0:s.a.h+(s.b.h-s.a.h)*t/s.l);if(e<d){d=e;edge=s.edge}}
  if(v.area&&x>v.x0&&x<v.x1&&z>v.z0&&z<v.z1&&inside(v.w.pts,x,z))d=-Math.min(d,far)
  return d<far?{d,edge,deep:v.deep,w:v.w}:undefined
 }
 const at=(x,z)=>{let best;for(const v of list){if(v.area&&(x<v.x0-far||x>v.x1+far||z<v.z0-far||z>v.z1+far))continue;const o=one(v,x,z);if(o&&(!best||o.d<best.d)){if(best&&best.d<0)o.deep=Math.max(o.deep,best.deep);best=o}else if(o&&o.d<0)best.deep=Math.max(best.deep,o.deep)}
  if(best&&best.d<0)for(const v of deeps){if(x<v.x0||x>v.x1||z<v.z0||z>v.z1)continue;const o=one(v,x,z);if(o&&o.d<0)best.extra=Math.max(best.extra??0,o.deep*smooth(Math.min(1,-o.d/(far-4))))}
  return best}
 // How wide the slope beside the water is.
 const slope=(o,g)=>o.edge==='Wall'?0:o.edge==='Beach'?Math.max(62,(g-waterY)*14):Math.max(9,(g-waterY)*2.4)
 const bed=o=>Math.min(waterY-(o.extra??0),o.edge==='Wall'?waterY-o.deep:o.edge==='Beach'?waterY-.1-Math.min(o.deep,-o.d*.075):waterY-.2-o.deep*(1-(1-clamp(-o.d/16,0,1))**2))
 // The ground at a point: `g` is how it would lie with no water.
 const carve=(x,z,g,o=at(x,z))=>{
  if(!o||o.d>100)return g
  if(o.d<=0)return Math.min(g,bed(o))
  const B=slope(o,g);if(o.d>=B||g<=waterY)return g
  const t=o.d/B;return waterY-.1+(g-waterY+.1)*(o.edge==='Beach'?t*(1.25-.25*t):smooth(t)*.55+t*.45)
 }
 // Dry enough to build or plant on.
 const dry=(x,z,m=0,g=0)=>{const o=at(x,z);return !o||o.d>=(o.edge==='Wall'?2.1:slope(o,g)*.8)+m}
 return {list,at,carve,dry,slope,bed}
}
// Where the water is, for the engine: squares eight metres wide, each holding
// how deep the water is there in quarter metres. Nought is dry land.
export function waterGrid(water,B,cell=8){
 const x0=Math.floor(B.x0/cell)*cell,z0=Math.floor(B.z0/cell)*cell,w=Math.ceil((B.x1-x0)/cell/4)*4,h=Math.ceil((B.z1-z0)/cell),data=Buffer.alloc(w*h)
 for(let j=0;j<h;j++)for(let i=0;i<w;i++){const o=water.at(x0+(i+.5)*cell,z0+(j+.5)*cell);if(o&&o.d<cell*.75)data[j*w+i]=Math.max(1,Math.min(255,Math.round((waterY-(o.d<0?water.bed(o):waterY-.25))*4)))}
 return {x0,z0,cell,w,h,data}
}
// Blocks for the edges: quay walls with a stone top, and what you stand on.
export function layWater(water,{strip,solid,ground,open,thing}){
 for(const v of water.list){
  const sides=v.area?[0]:[-1,1],turn=v.area&&(()=>{let s=0;v.w.pts.forEach((p,i)=>{const q=v.w.pts[(i+1)%v.w.pts.length];s+=p.x*q.z-q.x*p.z});return s>0?1:-1})()
  for(const side of sides)for(let n=0;n<v.segs.length;n++){
   const s=v.segs[n];if(s.edge!=='Wall')continue
   // (nx,nz) points from the water to the land.
   const nx=v.area?s.tz*turn:-s.tz*side,nz=v.area?-s.tx*turn:s.tx*side,m=Math.max(1,Math.ceil(s.l/6)),pt=u=>{const h=v.area?0:s.a.h+(s.b.h-s.a.h)*u;return {x:s.a.x+(s.b.x-s.a.x)*u+nx*h,z:s.a.z+(s.b.z-s.a.z)*u+nz*h}}
   for(let i=0;i<m;i++){
    const a=pt(i/m),b=pt((i+1)/m),c={x:(a.x+b.x)/2,z:(a.z+b.z)/2},o=water.at(c.x,c.z);if(!o||o.d<-.6)continue
    const out=q=>({x:q.x+nx*2.4,z:q.z+nz*2.4}),A=out(a),C=out(b),ya=ground(A.x,A.z)+.11,yb=ground(C.x,C.z)+.11,low=waterY-v.deep-.4,l=hyp(b.x-a.x,b.z-a.z),over=.5
    const at=(q,k)=>[q.x+nx*k,q.z+nz*k],band=(k,top,w,thick,color,mat)=>{const [px,pz]=at(a,k),[qx,qz]=at(b,k);strip(px,ya+top,pz,qx,yb+top,qz,w,thick,color,mat,over)}
    // The face in three courses, darker where the tide reaches.
    band(.1,-.35,.5,2.6,0x9a9587,0);band(.12,-2.9,.52,1.1,0x7d7a6d,0);band(.13,-4,.54,Math.max(1,-4-low),0x565849,0)
    band(.42,.07,1.24,.42,0xb9b3a4,0);if(!open||open(c.x+nx*2.2,c.z+nz*2.2))band(1.75,.012,1.5,.2,0xaaa497,0)
    const k=Math.max(1,Math.ceil(l));for(let j=0;j<k;j++){const u=(j+.5)/k,x=a.x+(b.x-a.x)*u+nx*.72,z=a.z+(b.z-a.z)*u+nz*.72,y=ya+(yb-ya)*u+.07;solid(x-.72,x+.72,z-.72,z+.72,y,y-low,0)}
   }
  }
  // Reeds, stones and willows along a natural bank.
  if(v.w.kind!=='Sea')for(const side of sides)for(let n=0,run=0;n<v.segs.length;n++){const s=v.segs[n];if(s.edge!=='Bank')continue
   const nx=v.area?s.tz*turn:-s.tz*side,nz=v.area?-s.tx*turn:s.tx*side;for(;run<s.l;run+=2.1){const K=Math.imul(Math.round((s.a.x+s.tx*run)*17)+side*977,73856093)^Math.imul(Math.round((s.a.z+s.tz*run)*17),19349663),k=Math.abs(K>>>7)%997,G=Math.imul(Math.floor((s.a.x+s.tx*run)/19)*7+Math.floor((s.a.z+s.tz*run)/19)*131+side,2654435),group=(Math.abs(G>>>5)%10)<5,h=v.area?0:s.a.h+(s.b.h-s.a.h)*run/s.l,q=e=>({x:s.a.x+s.tx*run+nx*(h+e),z:s.a.z+s.tz*run+nz*(h+e)}),put=(m,e,seed)=>{const p=q(e),o=water.at(p.x,p.z);if(o&&Math.abs(o.d-e)<.6&&open(p.x,p.z))thing(m,p.x,ground(p.x,p.z)+.11,p.z,k&3,{seed})}
    if(group&&k%4)put('Reeds',-.9+k%6*.42,1+k%4);if(k%43===3)put('Weeping willow',12.5,1+k%4);if(k%31===5)put('Bush',8,1+k%3)}run-=s.l}
 }
}
