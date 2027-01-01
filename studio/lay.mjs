// Lay free roads and the land round them as blocks. What you see is smooth:
// kerbs, pavements and lines are turned to follow the road, and sheets of
// ground are tilted to the hills. What you stand on is a second, unseen set of
// upright blocks with the same heights.
import {network,along,typeOf,clamp,drivingLines,lit} from './ways.mjs'
import {hash} from './bell-frame.mjs'
import {tint} from './bell-recipes.mjs'
import {areaIndex,layAreas,uses,farm,soilOf} from './areas.mjs'
import {boundaries} from './plants.mjs'
import {layWater,colours as shore} from './water.mjs'
import {layDeck} from './bridges.mjs'
import {layRail,layTubes,tubeHoles,tubeLandings} from './railway.mjs'
export const chunk=48,soilTop=.11
const hyp=Math.hypot,white=0xe1ded0,yellow=0xe2b547,tarmac=0x53575c,paving=0xb5afa4,kerbstone=0xa6a49d
export const surfaces={asphalt:[tarmac,2],gravel:[0x9a8d76,1],ballast:[0x857f76,0]}
// A block's heading, gradient and side slope, packed for the engine.
export const UNSEEN=0x40000000,UNTOUCHED=0x20000000
export function poseWord(yaw,tilt,bits=0){const y=Math.round(yaw/(2*Math.PI)*16384)&16383,t=Math.round(tilt*8192)&32767;return (0x80000000|bits|t<<14|y)>>>0}

export function layLand(map,{soil=0x738755,edge,pads=[]}={}){
 const net=network(map),water=net.water,lights=(map.objects??[]).filter(o=>o.master==='Traffic light'),decksWalks=[],bridges=[];net.addPads(pads);const chunks=new Map(),near=[]
 const put=(x,y,z,s,color,mat,pose=0,lean=0,land=true)=>{
  const i=Math.floor(x/chunk),j=Math.floor(z/chunk),k=i+','+j;let c=chunks.get(k);if(!c)chunks.set(k,c={i,j,x:(i+.5)*chunk,z:(j+.5)*chunk,blocks:[]})
  c.blocks.push({p:[x-c.x,y,z-c.z],s,rgb:color,mat,pose,lean,land})
 }
 // The stairs down to the Underground stay open: a road, kerb or pavement laid
 // across one is cut finer and finer, and the pieces over the hole left out.
 const holes=tubeHoles(map);net.holes=holes;let roads=true
 const inHole=(x,z,r=0)=>holes.some(h=>x>h.x0-r&&x<h.x1+r&&z>h.z0-r&&z<h.z1+r)
 // A strip from one point to another: `top` is its upper face.
 const strip=(ax,ay,az,bx,by,bz,w,thick,color,mat,over=0,land=true,lean=0)=>{
  const dx=bx-ax,dz=bz-az,run=hyp(dx,dz),l=hyp(run,by-ay);if(l<.02)return
  if(roads&&holes.length){const L=run/2+over/2,tx=dx/(run||1),tz=dz/(run||1),ex=Math.abs(tx)*L+Math.abs(tz)*w/2,ez=Math.abs(tz)*L+Math.abs(tx)*w/2,cx=(ax+bx)/2,cz=(az+bz)/2
   if(holes.some(h=>cx+ex>h.x0&&cx-ex<h.x1&&cz+ez>h.z0&&cz-ez<h.z1)){
    if(Math.max(run,w)<.4)return
    if(run>=w){const my=(ay+by)/2;strip(ax,ay,az,cx,my,cz,w,thick,color,mat,over/2,land,lean);strip(cx,my,cz,bx,by,bz,w,thick,color,mat,over/2,land,lean)}
    else for(const e of [-1,1])strip(ax-tz*e*w/4,ay,az+tx*e*w/4,bx-tz*e*w/4,by,bz+tx*e*w/4,w/2,thick,color,mat,over,land,lean)
    return}}
  put((ax+bx)/2,(ay+by)/2-thick/2,(az+bz)/2,[l+over,thick,w],color,mat,poseWord(Math.atan2(-dz,dx),Math.atan2(by-ay,run),UNTOUCHED),lean,land)
 }
 const solid=(x0,x1,z0,z1,top,thick=.4,mat=2)=>put((x0+x1)/2,top-thick/2,(z0+z1)/2,[x1-x0,thick,z1-z0],mat===1?soil|1:0x808080,mat,poseWord(0,0,UNSEEN))
 // How far along a road two points can be and still look like one straight.
 const stations=(r,off,from=0,to=r.length,most=9)=>{const l=r.line,out=[from];for(let i=1;i<l.length;i++)if(l[i].s>from+.05&&l[i].s<to-.05)out.push(l[i].s);out.push(to)
  const fine=[out[0]];for(let i=1;i<out.length;i++){const a=fine.at(-1),n=Math.max(1,Math.ceil((out[i]-a)/most));for(let k=1;k<=n;k++)fine.push(a+(out[i]-a)*k/n)}return fine}
 const others=(r,x,z)=>net.near(x,z,30).filter(o=>o.r!==r)
 const level=(r,s)=>!r.decks.some(([a,b])=>s>a&&s<b)

 // ---- Carriageways
 for(const r of net.roads){
  const [color,mat]=surfaces[r.t.surface??'asphalt'],at=stations(r,0,0,r.length,r.nodes.length?4:9)
  // Where a bigger road runs across, that one is what shows.
  const buried=p=>others(r,p.x,p.z).some(o=>(o.r.t.rank>r.t.rank||o.r.t.rank===r.t.rank&&o.r.n<r.n)&&o.d<-1&&Math.abs(o.y-p.y)<2.5),yat=(p,s)=>net.height(r,p,s)
  for(let i=1;i<at.length;i++){
   const a=along(r,at[i-1]),b=along(r,at[i]),bend=Math.abs(Math.atan2(a.tx*b.tz-a.tz*b.tx,a.tx*b.tx+a.tz*b.tz)),lift=(i&1)*.0012+(r.n%5)*.0025
   if(buried(a)&&buried(b))continue
   strip(a.x,yat(a,at[i-1])-lift,a.z,b.x,yat(b,at[i])-lift,b.z,2*r.t.half+(r.t.side==='pavement'?.16:.3),.3,color,mat,bend*r.t.half+.04)
  }
  if(!r.w.closed)for(const e of net.ends.filter(e=>e.r===r&&r.t.lanes.length)){
   // A turning head, as a few overlapping slabs.
   const p=e,m=Math.ceil(Math.PI*e.R/3.45);for(let k=0;k<m;k++){const a=k*Math.PI/m,l=e.R+.1;strip(p.x-l*Math.cos(a),p.y-.004-.0006*k,p.z-l*Math.sin(a),p.x+l*Math.cos(a),p.y-.004-.0006*k,p.z+l*Math.sin(a),3.55,.3,color,mat)}
  }
 }

 // ---- The edge of the road, wherever two or more shapes make it
 const look=(x,z)=>net.look(x,z)
 const cells=new Map(),seen=new Set(),D=(i,j)=>{const k=i*131072+j;let v=cells.get(k);if(v===undefined){v=look(i,j);cells.set(k,v)}return v}
 const segs=[]
 const reachOf=r=>r.t.half+3
 for(const r of net.roads)for(let s=0;s<=r.length;s+=.7){
  if(!level(r,s))continue
  const p=along(r,s)
  for(const side of [-1,1])for(let o=r.t.half-1.6;o<r.t.half+(r.nodes.some(n=>Math.abs(n.s-s)<34)?9:1.6);o+=.7){const i=Math.floor(p.x+p.tz*o*side),j=Math.floor(p.z-p.tx*o*side),k=i*131072+j;if(!seen.has(k)){seen.add(k);near.push([i,j])}}
 }
 for(const e of net.ends)if(e.r.t.lanes.length){const p=e,w=Math.ceil(e.R)+2;for(let i=-w;i<w;i++)for(let j=-w;j<w;j++){const a=Math.floor(p.x)+i,b=Math.floor(p.z)+j,k=a*131072+b;if(!seen.has(k)){seen.add(k);near.push([a,b])}}}
 // Follow the zero line through the squares of a metre grid, road on the right.
 const next=new Map(),edgeKey=(i,j,v)=>(i*131072+j)*2+v
 const cut=(i,j,v)=>{const a=D(i,j).d,b=(v?D(i,j+1):D(i+1,j)).d,t=a/(a-b);return v?[i,j+t]:[i+t,j]}
 for(const [i,j] of near){
  const q=[D(i,j).d<0,D(i+1,j).d<0,D(i+1,j+1).d<0,D(i,j+1).d<0],n=q.filter(Boolean).length;if(!n||n===4)continue
  const sides=[[i,j,0],[i+1,j,1],[i,j+1,0],[i,j,1]],into=[],from=[]
  // Going round the square, a side runs from its corner k to k+1.
  for(let k=0;k<4;k++){const a=q[k],b=q[(k+1)&3];if(a!==b)(a?into:from).push(sides[k])}
  into.forEach((a,k)=>{const b=from[k];next.set(edgeKey(...a),{to:edgeKey(...b),p:cut(...a),q:cut(...b)})})
 }
 const heads=new Set(next.keys());for(const v of next.values())heads.delete(v.to)
 const used=new Set(),loops=[]
 for(const start of [...heads,...next.keys()]){
  if(used.has(start))continue;const line=[];let k=start
  while(next.has(k)&&!used.has(k)){used.add(k);const v=next.get(k);if(!line.length)line.push(v.p);line.push(v.q);k=v.to}
  if(line.length>1)loops.push(line)
 }
 // Settle each point exactly on the edge, then use as few straights as look round.
 const settle=([x,z])=>{for(let n=0;n<2;n++){const e=.05,d=look(x,z).d,gx=(look(x+e,z).d-look(x-e,z).d)/(2*e),gz=(look(x,z+e).d-look(x,z-e).d)/(2*e),m=gx*gx+gz*gz;if(m<.2||Math.abs(d)>.6)break;x-=gx*d/m;z-=gz*d/m}return [x,z]}
 for(const raw of loops){
  const pts=raw.map(settle).filter((p,i,l)=>!i||hyp(p[0]-l[i-1][0],p[1]-l[i-1][1])>.12).map(([x,z])=>{const v=look(x,z);return {x,z,y:v.y,r:v.top.r}})
  const out=[0];let a=0
  while(a<pts.length-1){let b=a+1
   for(let c=a+2;c<pts.length;c++){const p=pts[a],q=pts[c],l=hyp(q.x-p.x,q.z-p.z);if(l>9||q.r!==p.r)break;let bad=false;for(let i=a+1;i<c&&!bad;i++){const v=pts[i],t=((v.x-p.x)*(q.x-p.x)+(v.z-p.z)*(q.z-p.z))/(l*l);bad=Math.abs((v.x-p.x)*(q.z-p.z)-(v.z-p.z)*(q.x-p.x))/l>.022||Math.abs(v.y-p.y-(q.y-p.y)*t)>.025}if(bad)break;b=c}
   out.push(b);a=b}
  for(let i=1;i<out.length;i++){const p=pts[out[i-1]],q=pts[out[i]],l=hyp(q.x-p.x,q.z-p.z);if(l<.05)continue;segs.push({a:p,b:q,l,tx:(q.x-p.x)/l,tz:(q.z-p.z)/l,r:p.r,i})}
 }
 // Where a deck takes over, the edge would turn and run across the road.
 {const over=(x,z,y)=>net.near(x,z,30).some(o=>o.d<-.25&&Math.abs(o.y-y)<.9&&o.r.decks.some(([a,b])=>o.s>a-1.6&&o.s<b+1.6));for(let i=segs.length;i--;){const g=segs[i];if(over((g.a.x+g.b.x)/2,(g.a.z+g.b.z)/2,(g.a.y+g.b.y)/2))segs.splice(i,1)}}
 for(let i=0;i<segs.length;i++){const g=segs[i],o=segs[i+1];if(o&&o.a===g.b){const t=Math.abs(Math.atan2(g.tx*o.tz-g.tz*o.tx,g.tx*o.tx+g.tz*o.tz));g.bend=Math.max(g.bend??0,t);o.bend=t}}
 // The road is on one known side of every piece; check it once per piece.
 for(const g of segs){const mx=(g.a.x+g.b.x)/2,mz=(g.a.z+g.b.z)/2;let nx=g.tz,nz=-g.tx;if(look(mx+nx*.25,mz+nz*.25).d<look(mx-nx*.25,mz-nz*.25).d){nx=-nx;nz=-nz}g.nx=nx;g.nz=nz}
 // Only the outside of a bend has a gap to close; reaching further on the
 // inside would stick out past the next piece.
 for(let i=0;i+1<segs.length;i++){const g=segs[i],o=segs[i+1];if(o.a!==g.b)continue;const t=g.nx*o.tx+g.nz*o.tz;if(t<0)g.out=o.out=Math.max(g.out??0,o.out??0,g.bend);else if(t>0)g.inn=o.inn=Math.max(g.inn??0,o.inn??0,g.bend)}
 for(const g of segs){
  const mx=(g.a.x+g.b.x)/2,mz=(g.a.z+g.b.z)/2,{nx,nz}=g;const t=g.r.t,lift=(g.i&1)*.0015
  // The road's own surface, filling rounded corners right up to the edge.
  const under=(w,off,top,color,mat,over=.1,thick=.2)=>strip(g.a.x+nx*off,g.a.y+top,g.a.z+nz*off,g.b.x+nx*off,g.b.y+top,g.b.z+nz*off,w,thick,color,mat,over*(t.side==='verge'&&off>0&&(g.inn??0)>.1&&!((g.out??0)>.1)?.2:1)+Math.min(1.2,Math.tan(Math.min(1,((off>0?g.out:g.inn)??0)/2))*2*(Math.abs(off)+w/2)))
  const [rc,rm]=surfaces[t.surface??'asphalt'];under(2.6,-1.2,-.011-lift,rc,rm,.3)
  if(t.side==='pavement'){
   const n=Math.max(1,Math.round(g.l/.95))
   for(let k=0;k<n;k++){const u=k/n,v=(k+1)/n,at=w=>[g.a.x+(g.b.x-g.a.x)*w+nx*.073,g.a.y+(g.b.y-g.a.y)*w+.15,g.a.z+(g.b.z-g.a.z)*w+nz*.073],[p,q]=[at(u),at(v)];strip(...p,...q,.146,.4,tint(kerbstone,hash(Math.round(g.a.x*3+g.a.z*7)+k*17)%16),0,n>1?-.006:.02,false)}
   under(t.band-.146,.146+(t.band-.146)/2,.14-lift,paving,0,.12)
   // No parking on a big road, nor close to a junction anywhere.
   const seen=look(mx,mz).top,strict=t.marks==='avenue'||g.r.nodes.some(n=>!n.n.plain&&Math.abs(n.s-(seen?.r===g.r?seen.s:1e9))<17)
   if(strict&&t.marks!=='quiet')for(let k=0;k<2;k++)under(.082,-.243-k*.159,.009,yellow,2,.03,.014)
   if(strict&&t.marks==='quiet')under(.082,-.243,.009,yellow,2,.03,.012)
  }else{
   under(t.band,t.band/2+.4,.1-lift,soil,1,.4);under(.5,.22,.05-lift,soil,1,.35)
   if(t.marks==='main')under(.11,-.32,.015,white,2,.03,.012)
   if(t.marks==='slip')under(.14,-.3,.009,white,2,.03,.012)
  }
 }

 const clearOf=(net,r,v)=>{for(let k=0;k<60&&k<r.length/2;k+=1){const p=along(r,v?v-k:k);if(others(r,p.x,p.z).every(o=>o.d>1.2||Math.abs(o.y-p.y)>2.5||o.r.t.oneway&&!o.r.w.closed))return k}return 0}
 const zebras=[]
 // ---- Painted lines along the road itself
 const clear=(r,x,z,m=.3)=>others(r,x,z).every(o=>o.d>m||Math.abs(o.y-look(x,z).y)>2.5)
 const paint=(r,off,dash,gap,w,color,from=0,to=r.length)=>{
  if(dash){for(let s=from+gap/2;s+dash<to;s+=dash+gap){const a=along(r,s,off),b=along(r,s+dash,off);if(clear(r,a.x,a.z)&&clear(r,b.x,b.z))strip(a.x,a.y+.009,a.z,b.x,b.y+.009,b.z,w,.012,color,2)}return}
  const at=stations(r,off,from,to);for(let i=1;i<at.length;i++){const a=along(r,at[i-1],off),b=along(r,at[i],off);if(clear(r,a.x,a.z,-1)&&clear(r,b.x,b.z,-1))strip(a.x,a.y+.009,a.z,b.x,b.y+.009,b.z,w,.012,color,2,.02)}
 }
 for(const r of net.roads){
  const t=r.t,m=t.marks
  if(m==='street'||m==='main')paint(r,0,m==='main'?3:2.2,m==='main'?4.5:3.45,.127,white)
  if(m==='quiet')paint(r,0,1.6,5.4,.1,white)
  if(m==='avenue')for(const s of [-1,1]){paint(r,s*.12,0,0,.1,white);for(let k=1;k<t.lanes.length;k++)paint(r,s*(t.lanes[k-1]+t.lanes[k])/2,1.6,4.4,.11,white)}
  if(m==='motorway'||m==='dual')for(const s of [-1,1]){
   for(let k=1;k<t.lanes.length;k++)paint(r,s*(t.lanes[k-1]+t.lanes[k])/2,2,7,.13,white)
   for(const o of [t.lanes[0]-1.95,t.lanes.at(-1)+1.85])paint(r,s*o,0,0,.17,white,net.ends.some(e=>e.r===r&&!e.s)?17:0,net.ends.some(e=>e.r===r&&e.s)?r.length-17:r.length)
   // Cat's eyes on the lane lines.
   for(let k=1;k<t.lanes.length;k++)for(let v=0;v<r.length;v+=18){const p=along(r,v,s*(t.lanes[k-1]+t.lanes[k])/2);if(clear(r,p.x,p.z))put(p.x,p.y+.012,p.z,[.11,.024,.09],0xe9eee8,4,poseWord(Math.atan2(-p.tz,p.tx),0,UNTOUCHED))}
  }
  // The raised middle and its barrier.
  if(t.median){const cut=v=>net.ends.some(e=>e.r===r&&e.s===v)?17:clearOf(net,r,v),at=stations(r,0,cut(0),r.length-cut(r.length),8),w=2*t.median-.5
   for(let i=1;i<at.length;i++){const a=along(r,at[i-1]),b=along(r,at[i]);strip(a.x,a.y+.1,a.z,b.x,b.y+.1,b.z,w,.2,m==='motorway'?0x8c8b84:soil,m==='motorway'?0:1,.03)
    for(const [bw,y,h] of [[.56,.42,.42],[.3,.9,.6]])strip(a.x,a.y+y,a.z,b.x,b.y+y,b.z,bw,h,0xaeaca4,0,.02)
    const n=Math.ceil((at[i]-at[i-1])/1.2);for(let k=0;k<n;k++){const p=along(r,at[i-1]+(k+.5)*(at[i]-at[i-1])/n);solid(p.x-.62,p.x+.62,p.z-.62,p.z+.62,p.y+.9,.9,0)}
   }}
  // Give way where this road ends on a bigger one, on the side coming in.
  // Where there are traffic lights every road has a line to stop at instead.
  if(t.lanes.length&&!t.median)for(const {n,s} of r.nodes){
   if(n.plain)continue;const stop=lit(n,lights),mine=n.ways.find(w=>w.r===r&&w.s===s),big=n.ways.filter(w=>w.r!==r).some(w=>w.r.t.rank>t.rank||w.r.t.rank===t.rank&&(!w.end||mine?.end===false&&w.r.n<r.n));if(!stop&&(!big||n.ways.some(w=>w.r!==r&&w.r.t.median&&t.oneway)))continue
   for(const dir of [-1,1]){
    if(r.w.closed||s+dir*3<0||s+dir*3>r.length)continue;let k=0;while(k<40){const p=along(r,s+dir*k);if(others(r,p.x,p.z).every(o=>o.d>.15))break;k+=.25}
    if(k>=40)continue;const p=along(r,s+dir*(k+.35)),hx=-dir*p.tx,hz=-dir*p.tz,lx=hz,lz=-hx // left of a driver coming in
    if(stop){const a=along(r,s+dir*(k+1.1)),e=t.half-.35,m=.16;strip(a.x+lx*m,a.y+.01,a.z+lz*m,a.x+lx*e,a.y+.01,a.z+lz*e,.3,.012,white,2);continue}
    for(let row=0;row<2;row++)for(let u=.35;u<t.half-.45;u+=.95){const q=[p.x+lx*(u+.31)-hx*row*.32,p.z+lz*(u+.31)-hz*row*.32];strip(q[0]-lx*.31,p.y+.01,q[1]-lz*.31,q[0]+lx*.31,p.y+.01,q[1]+lz*.31,.13,.012,white,2)}
   }}
  // Zebra crossings, wherever the road has been given one.
  for(const z of r.w.zebra??[]){const o=net.near(z.x,z.z,30).find(o=>o.r===r);if(!o)continue;for(let u=-t.half+.45;u<t.half-.3;u+=1.08){const a=along(r,o.s-1.45,u+.27),b=along(r,o.s+1.45,u+.27);strip(a.x,a.y+.0135,a.z,b.x,b.y+.0135,b.z,.56,.012,white,2)}
   for(const e of [-1,1]){const a=along(r,o.s+e*1.9,-t.half+.3),b=along(r,o.s+e*1.9,t.half-.3);strip(a.x,a.y+.0125,a.z,b.x,b.y+.0125,b.z,.2,.012,white,2)}zebras.push({r,s:o.s})}
  // Drains and covers.
  if(t.side==='pavement'&&!r.w.closed)for(let s=9;s<r.length-6;s+=19){const g=s%38<19?1:-1,p=along(r,s,g*(t.half-.21));if(clear(r,p.x,p.z,3)){const y=Math.atan2(-p.tz,p.tx);put(p.x,p.y+.007,p.z,[.575,.02,.384],0x3a424a,4,poseWord(y,0,UNTOUCHED));for(let j=-2;j<=2;j++)put(p.x+p.tx*.094*j,p.y+.02,p.z+p.tz*.094*j,[.049,.007,.307],0x18232a,4,poseWord(y,0,UNTOUCHED))
   const c=along(r,s+7,-g*1.1);put(c.x,c.y+.006,c.z,[.667,.014,.673],0x444649,4,poseWord(y,0,UNTOUCHED));put(c.x,c.y+.015,c.z,[.599,.007,.598],0x656468,4,poseWord(y,0,UNTOUCHED));for(let j=0;j<5;j++)put(c.x+p.tx*(-.221+.109*j),c.y+.021,c.z+p.tz*(-.221+.109*j),[.028,.006,.525],0x454d55,4,poseWord(y,0,UNTOUCHED))}}
 }

 // ---- What stands beside the road
 const furniture=[...zebras.flatMap(({r,s})=>[-1,1].map(e=>{const p=along(r,s+e*2,e*(r.t.half+.55));return {master:'Belisha beacon',x:p.x,y:p.y+.14,z:p.z,turn:0}}))],quarter=(tx,tz)=>Math.abs(tx)>Math.abs(tz)?(tx>0?0:2):(tz>0?3:1)
 for(const r of net.roads){
  const t=r.t;if(!t.light||t.light==='none')continue
  for(let s=t.gap/2+(t.median?17:0),k=0;s<r.length-(t.median?20:3);s+=t.gap/(t.light==='kerb'?2:1),k++){
   const side=k&1?1:-1,p=along(r,s,t.light==='kerb'?side*(t.half+(t.half<4?t.band-.35:.42)):0);if(!clear(r,p.x,p.z,1.2)||r.nodes.some(n=>!n.n.plain&&Math.abs(n.s-s)<5)||net.near(p.x,p.z,24).some(q=>q.r!==r&&q.d<2.2&&q.y-p.y>1.5&&q.y-p.y<8.5))continue
   // An arm reaches over the road from whichever side it stands on.
   const ox=-side*p.tz,oz=side*p.tx;furniture.push({master:'Street lantern',x:p.x,z:p.z,y:p.y+(t.light==='kerb'?.14:.9),turn:Math.abs(ox)>Math.abs(oz)?(ox>0?1:3):(oz>0?0:2)})
  }
 }

 {const line=drivingLines(net);for(let i=furniture.length;i--;)if(furniture[i].master==='Street lantern'&&line(furniture[i].x,furniture[i].z,furniture[i].y)<1.95)furniture.splice(i,1)}

 // ---- Decks: roads carried over something
 for(const r of net.roads)for(const [a,b] of r.decks){
  layDeck(r,a,b,{net,strip,put,solid,poseWord,UNTOUCHED,stations,walks:decksWalks,bridges})
 }

 // ---- Tracks, platforms and tunnels
 roads=false
 const railThings=[],railThing=(master,x,y,z,turn=0,own)=>railThings.push({master,x,y,z,turn,own}),landings=tubeLandings(map)
 layRail({net,strip,put,solid,poseWord,UNTOUCHED,stations,walks:decksWalks,thing:railThing});layTubes({map,strip,put,solid,poseWord,UNTOUCHED,ground:(x,z)=>net.ground(x,z),walks:decksWalks,thing:railThing})
 for(let i=furniture.length;i--;)if(net.near(furniture[i].x,furniture[i].z,12).some(o=>o.r.t.marks==='rail'&&o.d<1.5)||landings.some(l=>furniture[i].x>l.x0-.4&&furniture[i].x<l.x1+.4&&furniture[i].z>l.z0-.4&&furniture[i].z<l.z1+.4))furniture.splice(i,1)

 // ---- The ground
 const B=edge??extent(net),size=chunk,open=(x,z)=>{const v=look(x,z);return v.d-(v.top?.r.t.band??0)}
 const G=(x,z)=>net.ground(x,z,look(x,z))
 const index=areaIndex(map),
  // Nothing is sown between a road and the hedge beside it.
  sown=(x,z)=>{const u=uses[index.at(x,z)?.a.use];return !!(u?.lines||u?.furrows)},side=v=>v.top&&v.top.r.t.side==='verge'&&v.d<v.top.r.t.band+1.3,
  plain=(x,z,need,paved,w)=>{const a=index.at(x,z)?.a,u=a&&uses[a.use];if(w<=1.6&&(u?.lines||u?.furrows)&&side(look(x,z)))return soil;return !need?(a?soilOf(a):undefined)??soil:paved?(u?.paved&&w&&[[-1,-1],[1,-1],[1,1],[-1,1]].every(([a,b])=>uses[index.at(x+a*w*.49,z+b*w*.49)?.a.use]?.paved)?u.soil:soil&~1):u&&!farm(a)?u.soil:soil}
 const banks=[],bare=(x,z,c)=>{const o=water?.at(x,z);if(!o)return c;if(o.edge==='Beach'){const B=water.slope(o,net.land(x,z));return o.d<-14?shore.bed&~1:o.d<9?shore.wet&~1:o.d<B*.94?shore.sand&~1:c}return o.d<-7?shore.bed&~1:o.edge==='Bank'&&o.d<1.4?shore.mud&~1:o.d<0?shore.mud&~1:c}
 // Level ground is gathered first, then laid in the fewest pieces that cover it.
 const level0=new Map(),cell=.75,per0=size/cell
 const gather=(x,y,z,w,thick,color)=>{
  const i=Math.floor((x+w/2)/size),j=Math.floor((z+w/2)/size),k=i+','+j;let c=level0.get(k);if(!c)level0.set(k,c={i,j,sorts:new Map()})
  const n=color+','+y.toFixed(3)+','+thick;let g=c.sorts.get(n);if(!g)c.sorts.set(n,g={y,thick,color,on:new Uint8Array(per0*per0)})
  const a=Math.round((x-i*size)/cell),b=Math.round((z-j*size)/cell),m=Math.round(w/cell);for(let q=b;q<b+m;q++)g.on.fill(1,q*per0+a,q*per0+a+m)
 }
 const layLevel=()=>{for(const c of level0.values())for(const {y,thick,color,on} of c.sorts.values())for(let b=0;b<per0;b++)for(let a=0;a<per0;a++){
  if(!on[b*per0+a])continue
  // Try it lengthways and then crossways, and keep the larger. A piece stays within 24 metres.
  const endA=(a<32?32:64),endB=(b<32?32:64),row=(q,n)=>{for(let i=a;i<a+n;i++)if(!on[q*per0+i])return false;return true},col=(q,n)=>{for(let i=b;i<b+n;i++)if(!on[i*per0+q])return false;return true}
  let w=1,d=1,w2=1,d2=1;while(a+w<endA&&on[b*per0+a+w])w++;while(b+d<endB&&row(b+d,w))d++;while(b+d2<endB&&on[(b+d2)*per0+a])d2++;while(a+w2<endA&&col(a+w2,d2))w2++
  if(w2*d2>w*d){w=w2;d=d2}
  for(let q=b;q<b+d;q++)on.fill(0,q*per0+a,q*per0+a+w)
  put(c.i*size+(a+w/2)*cell,y,c.j*size+(b+d/2)*cell,[w*cell,thick,d*cell],color,1)
 }}
 // Sheets as large as the slope allows, none of them reaching a road.
 const sheet=(x,z,w)=>{
  const gone=holes.find(h=>x<h.x1&&x+w>h.x0&&z<h.z1&&z+w>h.z0);if(gone){if(w>.76){const s=w/2;for(const [a,b] of [[0,0],[s,0],[0,s],[s,s]])sheet(x+a,z+b,s)}return}
  const c=[[x,z],[x+w,z],[x+w,z+w],[x,z+w],[x+w/2,z+w/2]],v=c.map(([a,b])=>look(a,b)),gap=v.map(o=>o.top?o.d-(o.top.r.t.side==='pavement'?.15:0):99),least=Math.min(...gap)
  // Sand and mud end in a line, not in big steps.
  const seam=water&&w>1.6?water.at(x+w/2,z+w/2):null,split=seam&&seam.edge!=='Wall'&&seam.d>-16-w&&(seam.edge==='Beach'?[-14,9,water.slope(seam,net.land(x+w/2,z+w/2))*.94]:[-7,1.4]).some(e=>Math.abs(seam.d-e)<w*.7)
  // A square with a quay wall through it is cut finer, then either kept or left out.
  const near=water?.at(x+w/2,z+w/2),wall=near?.edge==='Wall'&&Math.abs(near.d)<w*.71+.9?near:null
  if(least>w*.71+.05||w<=1.6){
   if(w<=1.6&&least<.05)return
   if(!wall){
   const h=c.map(([a,b],i)=>net.ground(a,b,v[i])),gx=(h[1]+h[2]-h[0]-h[3])/(2*w),gz=(h[2]+h[3]-h[0]-h[1])/(2*w),mid=(h[0]+h[1]+h[2]+h[3])/4,off=Math.max(...h.slice(0,4).map((y,i)=>Math.abs(y-mid-gx*(i===1||i===2?w/2:-w/2)-gz*(i>1?w/2:-w/2))),Math.abs(h[4]-mid))
   // Far under water, nobody can tell a coarser bed.
   const down=Math.max(0,-8-Math.max(...h)),loose=.075+Math.min(1.1,down*.07)
   const step=Math.max(Math.abs(gx),Math.abs(gz))*w,{need,paved}=index.crossed(x,z,w),laid=c.some(([a,b])=>uses[index.at(a,b)?.a.use]?.paved)
   if(w<=1.6||!(least<3.3&&v.some((o,i)=>side(o)&&(sown(...c[i])||sown(x+w/2,z+w/2))))&&!(split&&w>(seam.edge==='Beach'?1.6:3.1))&&off<(laid?.011:loose)&&step<.7+down&&(!need||w<=need*1.01)){
    const thick=.9+(down?loose*1.5:0),tilted=Math.max(Math.abs(gx),Math.abs(gz)),flat=Math.abs(gx)<1e-4&&Math.abs(gz)<1e-4,over=flat?0:.03+Math.min(.16,tilted*.3)
    const under=v.some(o=>o.top?.r.t.side==='pavement'&&o.d<o.top.r.t.band)?.07:0 // tucked under a pavement
    const color=bare(x+w/2,z+w/2,plain(x+w/2,z+w/2,need,paved,w));if(flat){gather(x,mid+soilTop-under-thick/2,z,w,thick,color);return}
    // It tilts along x first, then turns about its own length. So the second
    // angle is a little less, and one side swings out where both are steep.
    const a=Math.atan(gx),b=Math.atan(gz*Math.cos(a)),d=w/Math.cos(b)
    put(x+w/2,mid+soilTop-under-thick/2*Math.hypot(1,gx,gz),z+w/2,[(w+Math.abs(Math.sin(a)*Math.sin(b))*d)/Math.cos(a)+over,thick,d+over],color,1,flat?0:poseWord(0,a),flat?0:-b);return
   }}
  }
  // Fine enough at the edge that no soil shows through the face of the wall.
  if(w<=1.6&&wall&&!(w>.8&&Math.abs(wall.d)<1.4)){if(wall.d>-.4&&wall.d<=.85)return;const cx=x+w/2,cz=z+w/2,h=wall.d>.85?net.land(cx,cz):net.ground(cx,cz,v[4]);put(cx,h+soilTop-.45,cz,[w,.9,w],wall.d>.85?plain(cx,cz,1,true):shore.bed&~1,1);return}
  const s=w/2;for(const [a,b] of [[0,0],[s,0],[0,s],[s,s]])sheet(x+a,z+b,s)
 }
 for(let i=Math.floor(B.x0/size);i<Math.ceil(B.x1/size);i++)for(let j=Math.floor(B.z0/size);j<Math.ceil(B.z1/size);j++)for(const [a,b] of [[0,0],[1,0],[0,1],[1,1]].map(([a,b])=>[a*24,b*24])){
  // 24 metres halves to 1.5 and .75; the smallest squares hug the verge.
  sheet(i*size+a,j*size+b,24)
 }
 layLevel()
 if(water)layWater(water,{strip,solid,ground:(x,z)=>net.land(x,z),open:(x,z)=>open(x,z)>.3,thing:(master,x,y,z,turn,own)=>banks.push({master,x,y,z,turn,own})})
 // ---- What the land is used for
 const things=[...railThings],lines=[];net.along=along
 if(index.list.length)layAreas(map,{net,index,strip,G,top:soilTop,pads,
  thing:(master,x,y,z,turn=0,own)=>things.push({master,x,y,z,turn,own}),
  line:(kind,pts,seed)=>{const c=pts[pts.length>>1],base=Math.min(...pts.map(p=>p.y))-c.y-.15,blocks=[]
   for(let i=1;i<pts.length;i+=3){const a=pts[i-1],b=pts[Math.min(pts.length-1,i+2)];boundaries[kind]((p,s,rgb,mat,foot)=>{const q=[p[0]-c.x,p[1]-c.y,p[2]-c.z],t=[...s];if(foot){const hi=q[1]+t[1]/2;t[1]=hi-base;q[1]=(hi+base)/2}blocks.push({p:q,s:t,rgb,mat})},a,b,seed+i)}
   if(blocks.length)lines.push({name:kind,blocks,x:c.x,y:c.y,z:c.z})}})
 // No tree grows up through a bridge.
 const treeish=/tree|Oak|Beech|birch|Cherry|Lime|Poplar|Willow|Pine|Maple|Chestnut|wood/i;for(let i=things.length;i--;){const o=things[i];if(treeish.test(o.master)&&net.near(o.x,o.z,24).some(q=>q.y-o.y<11&&q.y-o.y>-1&&q.d-q.r.t.band<1.9&&q.r.decks.some(([a,b])=>q.s>a-3&&q.s<b+3)))things.splice(i,1)}
 things.push(...banks.filter(b=>!pads.some(p=>b.x>p.x0-3&&b.x<p.x1+3&&b.z>p.z0-3&&b.z<p.z1+3)))
 // What you stand on beside and on the road, in half metre squares joined up.
 const q=.5,floor=new Map(),mark=(x,z)=>{const i=Math.floor(x/q),j=Math.floor(z/q),k=i*262144+j;if(floor.has(k))return;const v=look((i+.5)*q,(j+.5)*q);if(!v.top||inHole((i+.5)*q,(j+.5)*q,.24)){floor.set(k,null);return}
  const band=v.top.r.t.band;floor.set(k,v.d>band+.5?null:{i,j,y:v.y+(v.d<=.08?0:v.top.r.t.side==='pavement'?.14:.1),mat:v.d>.34&&v.top.r.t.side==='verge'?1:2})}
 for(const r of net.roads)for(let s=-4;s<=r.length+4;s+=.33){if(r.w.closed&&(s<0||s>r.length)||!level(r,s))continue;const c=clamp(s,0,r.length),p=along(r,c),w=r.t.half+r.t.band+.6;p.x+=p.tx*(s-c);p.z+=p.tz*(s-c);for(let o=-w;o<=w;o+=.33)mark(p.x+p.tz*o,p.z-p.tx*o)}
 for(const g of segs){const n=Math.ceil(g.l/.33);for(let k=0;k<=n;k++)for(let o=-2.4;o<g.r.t.band+.6;o+=.33)mark(g.a.x+(g.b.x-g.a.x)*k/n+g.nx*o,g.a.z+(g.b.z-g.a.z)*k/n+g.nz*o)}
 for(const e of net.ends)if(e.r.t.lanes.length){const p=e,w=e.R+3.4;for(let x=-w;x<=w;x+=.45)for(let z=-w;z<=w;z+=.45)mark(p.x+x,p.z+z)}
 const taken=new Set(),same=(a,b)=>b&&a.mat===b.mat&&Math.abs(a.y-b.y)<.03,per=chunk/q
 for(const [k,v] of [...floor].sort((a,b)=>a[0]-b[0])){
  if(!v||taken.has(k))continue;let w=1,d=1;const edgeI=(Math.floor(v.i/per)+1)*per,edgeJ=(Math.floor(v.j/per)+1)*per
  const get=(i,j)=>{const n=i*262144+j;return taken.has(n)?null:floor.get(n)}
  while(v.j+d<edgeJ&&same(v,get(v.i,v.j+d)))d++
  while(v.i+w<edgeI){let ok=true;for(let n=0;n<d&&ok;n++)ok=same(v,get(v.i+w,v.j+n));if(!ok)break;w++}
  for(let a=0;a<w;a++)for(let b=0;b<d;b++)taken.add((v.i+a)*262144+v.j+b)
  solid(v.i*q,(v.i+w)*q,v.j*q,(v.j+d)*q,v.y,.4,v.mat)
 }
 // People keep to the pavements, along pieces long enough to walk.
 // Join neighbouring kerb samples, retaining the original bends and heights.
 // Comparing only headings let long shallow curves cross private gardens.
 const paths=[]
 for(const g of segs)if(g.r.t.side==='pavement'&&g.r.t.lanes.length&&!g.r.w.closed){
  const offset=Math.min(1.5,g.r.t.band*.55)
  const at=p=>[p.x+g.nx*offset,p.z+g.nz*offset,p.y]
  const a=at(g.a),b=at(g.b),line=paths.at(-1),last=line?.at(-1),prev=line?.at(-2)
  if(last&&hyp(last[0]-a[0],last[1]-a[1])<.6&&
   (last[0]-prev[0])*g.tx+(last[1]-prev[1])*g.tz>.98*hyp(last[0]-prev[0],last[1]-prev[1]))line.push(b)
  else paths.push([a,b])
 }
 const profiled=[]
 for(const points of paths){
  function trace(i,j){
   const a=points[i],b=points[j],dx=b[0]-a[0],dz=b[1]-a[1],length=hyp(dx,dz)
   if(length<=6)return
   let worst=1,split=0
   for(let k=i+1;k<j;k++){
    const x=points[k][0]-a[0],z=points[k][1]-a[1],t=(x*dx+z*dz)/(length*length)
    if(hyp(x,z)<=6||hyp(dx-x,dz-z)<=6)continue
    const error=Math.max(Math.abs(points[k][2]-a[2]-(b[2]-a[2])*t)/.065,Math.abs(x*dz-z*dx)/(length*.18))
    if(error>worst){worst=error;split=k}
   }
   if(split){trace(i,split);trace(split,j)}
   else profiled.push([a,b])
  }
  trace(0,points.length-1)
 }
 profiled.push(...decksWalks)
 return {net,water,bridges,edge:B,furniture,things,lines,index,walks:profiled.filter(([a,b])=>hyp(a[0]-b[0],a[1]-b[1])>6),chunks:[...chunks.values()],edges:segs,look,ground:G,open}
}
export function extent(net,margin=60){
 let x0=1e9,x1=-1e9,z0=1e9,z1=-1e9;const add=(x,z,m)=>{x0=Math.min(x0,x-m);x1=Math.max(x1,x+m);z0=Math.min(z0,z-m);z1=Math.max(z1,z+m)}
 for(const r of net.roads)for(const p of r.line)add(p.x,p.z,margin)
 for(const h of net.map.hills??[])add(h.x,h.z,Math.max(h.rx,h.rz))
 for(const w of net.map.waters??[])for(const p of w.pts)add(p.x,p.z,w.kind==='River'?p.w/2:0)
 return {x0,x1,z0,z1}
}
export {typeOf,clamp}
