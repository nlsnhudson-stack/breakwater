// Free roads: smooth curves of a chosen type, joined wherever they share a
// point. Everything else (kerbs, corners, heights, lanes) is worked out from
// here, so moving one point moves all of it. No files and no engine.
//
//   way  {id, type, pts:[{x,z,up?}], closed?, name?}   `up` lifts it off the ground
//   hill {x, z, rx, rz, h, turn?}
//
// Offsets across a road are positive to the left of the way it is drawn.
export const wayTypes={
 Motorway:{half:15.8,lanes:[4.05,7.55,11.05],speed:20,median:1.6,side:'verge',band:2.4,corner:1,rank:6,marks:'motorway',light:'median',gap:34},
 'Dual carriageway':{half:9.4,lanes:[3.3,6.7],speed:16,median:1.2,side:'verge',band:2.4,corner:6,rank:5,marks:'dual',light:'median',gap:32},
 'Main road':{half:4.25,lanes:[2.1],speed:14,side:'verge',band:1.9,corner:7,rank:4,marks:'main'},
 Avenue:{half:6.7,lanes:[1.75,4.95],speed:12.5,side:'pavement',band:4.2,corner:6,rank:4.5,marks:'avenue',light:'kerb',gap:26},
 'High street':{half:5.2,lanes:[2.5],speed:9.5,side:'pavement',band:4.6,corner:5,rank:3.5,marks:'street',light:'kerb',gap:24},
 Street:{half:4.25,lanes:[2.1],speed:11,side:'pavement',band:3.2,corner:4.5,rank:3,marks:'street',light:'kerb',gap:27},
 'Side street':{half:3.4,lanes:[1.7],speed:8.5,side:'pavement',band:2.2,corner:3.5,rank:2,marks:'quiet',light:'kerb',gap:30},
 'Country lane':{half:2.9,lanes:[1.45],speed:9,side:'verge',band:1.9,corner:4,rank:1,marks:'none'},
 'Slip road':{half:2.9,lanes:[0],oneway:true,speed:13,side:'verge',band:2,corner:1,rank:1.5,marks:'slip'},
 Roundabout:{half:4.6,lanes:[0],oneway:true,speed:7,side:'pavement',band:2.6,corner:6,rank:7,marks:'ring',light:'none'},
 Railway:{half:4.9,lanes:[],speed:0,side:'verge',band:1.2,corner:0,rank:.4,marks:'rail',surface:'ballast'},
 Track:{half:1.7,lanes:[],speed:0,side:'verge',band:1.8,corner:2,rank:.5,marks:'none',surface:'gravel'}
}
export const typeOf=w=>wayTypes[w.type]??wayTypes.Street
const hyp=Math.hypot,clamp=(v,a,b)=>Math.min(b,Math.max(a,v)),smooth=t=>{t=clamp(t,0,1);return t*t*(3-2*t)}

// ---- Shape ------------------------------------------------------------------
// A curve through every point, then as few straight pieces as look the same.
function curve(pts,closed,round,mid){
 // A roundabout is a true circle through its points.
 if(round){const n=pts.length,cx=mid.x??pts.reduce((a,p)=>a+p.x,0)/n,cz=mid.z??pts.reduce((a,p)=>a+p.z,0)/n,R=pts.reduce((a,p)=>a+hyp(p.x-cx,p.z-cz),0)/n,out=[],knots=[]
  for(let i=0;i<n;i++){const p=pts[i],q=pts[(i+1)%n],a=Math.atan2(p.z-cz,p.x-cx);let d=Math.atan2(q.z-cz,q.x-cx)-a;while(d<=1e-9)d+=2*Math.PI;while(d>2*Math.PI)d-=2*Math.PI // clockwise from above
   const m=Math.max(1,Math.ceil(R*Math.abs(d)/1.2));knots.push(out.length);for(let k=0;k<m;k++){const u=k/m,w=a+d*u,r=hyp(p.x-cx,p.z-cz)*(1-u)+hyp(q.x-cx,q.z-cz)*u;out.push({x:cx+r*Math.cos(w),z:cz+r*Math.sin(w),up:(p.up??0)+((q.up??0)-(p.up??0))*u})}}
  knots.push(out.length);out.push({...out[0]});return {out,knots}}
 const n=pts.length,at=i=>closed?pts[(i+n)%n]:pts[clamp(i,0,n-1)],out=[],knots=[]
 const spans=closed?n:n-1
 for(let i=0;i<spans;i++){
  const p=at(i-1),q=at(i),r=at(i+1),s=at(i+2),len=hyp(r.x-q.x,r.z-q.z);knots.push(out.length)
  // Tangents weighted by distance, so an uneven spacing makes no loops.
  const tan=(a,b,c)=>{const u=hyp(b.x-a.x,b.z-a.z)||len,v=hyp(c.x-b.x,c.z-b.z)||len;return [0,1].map(k=>{const f=k?'z':'x';return ((b[f]-a[f])/u*v+(c[f]-b[f])/v*u)/(u+v)*len})}
  const [ax,az]=!closed&&i===0?[r.x-q.x,r.z-q.z]:tan(p,q,r),[bx,bz]=!closed&&i===spans-1?[r.x-q.x,r.z-q.z]:tan(q,r,s),m=Math.max(1,Math.ceil(len/Math.min(1.5,Math.max(.4,len/4))))
  for(let k=0;k<m;k++){
   const t=k/m,t2=t*t,t3=t2*t,a=2*t3-3*t2+1,b=t3-2*t2+t,c=3*t2-2*t3,d=t3-t2
   out.push({x:a*q.x+b*ax+c*r.x+d*bx,z:a*q.z+b*az+c*r.z+d*bz,up:(q.up??0)+((r.up??0)-(q.up??0))*smooth(t)})
  }
 }
 knots.push(out.length);out.push({...at(spans),up:at(spans).up??0});return {out,knots}
}
export const outline=pts=>pts.length<2?pts:curve(pts,false).out
function thin(pts,keep,dev,most){
 const out=[0];let a=0
 while(a<pts.length-1){
  let b=a+1
  for(let c=a+2;c<pts.length&&!keep.has(c-1);c++){
   const p=pts[a],q=pts[c],l=hyp(q.x-p.x,q.z-p.z);if(l>most)break
   let bad=false
   for(let i=a+1;i<c&&!bad;i++){const t=((pts[i].x-p.x)*(q.x-p.x)+(pts[i].z-p.z)*(q.z-p.z))/(l*l);bad=Math.abs((pts[i].x-p.x)*(q.z-p.z)-(pts[i].z-p.z)*(q.x-p.x))/l>dev||Math.abs(pts[i].y-p.y-(q.y-p.y)*t)>.02}
   if(bad)break
   b=c
  }
  out.push(b);a=b
 }
 return out
}
// The points of a roundabout, taken the way traffic goes round it.
function inOrder(w){
 if(w.type!=='Roundabout'||!w.closed)return w
 const n=w.pts.length,cx=w.pts.reduce((a,p)=>a+p.x,0)/n,cz=w.pts.reduce((a,p)=>a+p.z,0)/n,at=p=>Math.atan2(p.z-(w.z??cz),p.x-(w.x??cx))
 return {...w,pts:[...w.pts].sort((a,b)=>at(a)-at(b))}
}
import {waterOf} from './water.mjs'
import {haltsOf} from './railway.mjs'
const none=[],cell=24,key=(i,j)=>i*65536+j
// Everything worked out from the roads and hills of one map.
// The same few points are asked about over and over, by whatever stands or
// grows there. Keep the latest answers.
function remember(f,size=1<<17){const X=new Float64Array(size).fill(NaN),Z=new Float64Array(size),V=new Float64Array(size);return (x,z)=>{const k=(Math.imul(Math.round(x*64),73856093)^Math.imul(Math.round(z*64),19349663))&size-1;if(X[k]===x&&Z[k]===z)return V[k];const v=f(x,z);X[k]=x;Z[k]=z;return V[k]=v}}
export function network(map){
 const water=waterOf(map),hills=map.hills??[],ways=(map.ways??[]).map(inOrder),bins=new Map(),reach=46
 // The lie of the land with no roads on it. A hill is a smooth dome.
 const hill=(x,z)=>{
  let y=0
  for(const h of hills){
   const c=Math.cos(h.turn??0),s=Math.sin(h.turn??0),u=((x-h.x)*c+(z-h.z)*s)/h.rx,v=((z-h.z)*c-(x-h.x)*s)/h.rz,q=u*u+v*v
   if(q<1)y+=h.h*(h.flat?1-smooth((Math.sqrt(q)-h.flat)/(1-h.flat)):(1-q)**2)
  }
  return y
 }
 // Roads meet on level ground, which eases back to the slope around it.
 const flats=new Map(),met=new Map()
 if(hills.length)ways.forEach((w,n)=>w.pts.forEach(p=>{const k=Math.round(p.x)+','+Math.round(p.z),o=met.get(k);if(!o)met.set(k,{n,x:p.x,z:p.z});else if(o.n!==n&&!o.done){o.done=true;const f={x:o.x,z:o.z,y:hill(o.x,o.z)};for(let i=Math.floor((o.x-52)/52);i<=Math.floor((o.x+52)/52);i++)for(let j=Math.floor((o.z-52)/52);j<=Math.floor((o.z+52)/52);j++){const q=key(i,j);if(!flats.has(q))flats.set(q,[]);flats.get(q).push(f)}}}))
 const land=remember((x,z)=>{const y=hill(x,z),list=flats.get(key(Math.floor(x/52),Math.floor(z/52)));if(!list)return y;let sum=0,all=0,top=0;for(const f of list){const w=1-smooth((hyp(x-f.x,z-f.z)-13)/37);if(w>0){sum+=w*f.y;all+=w;top=Math.max(top,w)}}return all?y+(sum/all-y)*top:y})
 const roads=ways.map((w,n)=>{
  const t=typeOf(w),{out,knots}=curve(w.pts,w.closed,w.type==='Roundabout'&&w.closed,w);for(const p of out)p.y=land(p.x,p.z)+p.up
  const ids=thin(out,new Set(knots),.02,12),line=ids.map(i=>out[i]);let s=0
  line.forEach((p,i)=>{if(i)s+=hyp(p.x-line[i-1].x,p.z-line[i-1].z);p.s=s})
  const r={w,n,t,line,length:s,at:knots.map(k=>out[k].s),nodes:[]}
  for(let i=1;i<line.length;i++){
   const a=line[i-1],b=line[i],l=b.s-a.s,g={r,a,b,l,tx:(b.x-a.x)/l,tz:(b.z-a.z)/l,x0:Math.min(a.x,b.x),x1:Math.max(a.x,b.x),z0:Math.min(a.z,b.z),z1:Math.max(a.z,b.z)}
   for(let u=Math.floor((Math.min(a.x,b.x)-reach)/cell);u<=Math.floor((Math.max(a.x,b.x)+reach)/cell);u++)for(let v=Math.floor((Math.min(a.z,b.z)-reach)/cell);v<=Math.floor((Math.max(a.z,b.z)+reach)/cell);v++){
    const k=key(u,v),list=bins.get(k);if(list)list.push(g);else bins.set(k,[g])
   }
  }
  return r
 })
 // The nearest point of every road close by.
 const near=(x,z,within=reach)=>{
  const list=bins.get(key(Math.floor(x/cell),Math.floor(z/cell)));if(!list)return none
  let best=null
  for(const g of list){
   if(x<g.x0-within||x>g.x1+within||z<g.z0-within||z>g.z1+within)continue
   const px=x-g.a.x,pz=z-g.a.z,t=clamp(px*g.tx+pz*g.tz,0,g.l),dx=px-g.tx*t,dz=pz-g.tz*t,q=dx*dx+dz*dz
   if(q>=within*within)continue
   if(!best){best=[{r:g.r,q,g,t}];continue}
   let o;for(const b of best)if(b.r===g.r){o=b;break}
   if(!o)best.push({r:g.r,q,g,t});else if(q<o.q){o.q=q;o.g=g;o.t=t}
  }
  return !best?none:best.map(({r,q,g,t})=>{const dist=Math.sqrt(q);return {r,dist,nx:x-g.a.x-g.tx*t,nz:z-g.a.z-g.tz*t,s:g.a.s+t,cap:!r.w.closed&&(g.a.s+t<.01||g.a.s+t>r.length-.01),off:(x-g.a.x)*g.tz-(z-g.a.z)*g.tx,y:g.a.y+(g.b.y-g.a.y)*t/g.l,up:g.a.up+(g.b.up-g.a.up)*t/g.l,tx:g.tx,tz:g.tz,d:dist-r.t.half}})
 }
 const net={map,roads,land,near,water}
 // Buildings stand on level ground, at the height of their own front.
 const pads=[],padBins=new Map()
 net.addPads=list=>{for(const b of list){const y=net.ground(b.fx,b.fz);const p={...b,y};pads.push(p);for(let i=Math.floor((p.x0-8)/16);i<=Math.floor((p.x1+8)/16);i++)for(let j=Math.floor((p.z0-8)/16);j<=Math.floor((p.z1+8)/16);j++){const k=key(i,j);if(!padBins.has(k))padBins.set(k,[]);padBins.get(k).push(p)}}}
 net.padOf=b=>pads.find(p=>p.id===b.id)
 joints(net)
 // Decks: stretches carried over another road or over water. They are built by
 // themselves and leave the ground below alone.
 for(const r of roads){r.decks=[];if(r.w.stations)r.halts=haltsOf(r);let from=null
  for(let s=0;s<=r.length;s+=1){const p=along(r,s),deck=p.up>.95&&(r.w.viaduct||r.w.bridge||(water?.at(p.x,p.z)?.d??1)<0)||p.up>3.2&&near(p.x,p.z).some(o=>o.r!==r&&p.y-o.y>3.2&&o.d<3+(p.y-o.y)*1.4)
   if(deck&&from===null)from=s;if(!deck&&from!==null){r.decks.push([from-1,s+1]);from=null}}
  if(from!==null)r.decks.push([from-1,r.length+1])
 }
 const onDeck=o=>o.r.decks.some(([a,b])=>o.s>a&&o.s<b)
 // A road that ends at a roundabout never reaches over the island inside it.
 for(const n of net.nodes){const c=n.ways.find(v=>v.r.w.closed&&v.r.w.x!==undefined)?.r.w;if(c)for(const v of n.ways)if(!v.r.w.closed)(v.r.hubs??=[]).push({x:c.x,z:c.z,R:hyp(c.pts[0].x-c.x,c.pts[0].z-c.z)})}
 const island=(o,x,z)=>o.r.hubs?.some(h=>hyp(x-h.x,z-h.z)<h.R)
 // How far a point is outside the nearest kerb (negative on the road), which
 // road that is, and the height there. Two roads that meet share a rounded
 // corner.
 net.look=(x,z,within=reach)=>{
  const list=near(x,z,within).filter(o=>!onDeck(o)&&!island(o,x,z));if(!list.length)return {d:1e3,y:land(x,z),list}
  let d=1e3,top=null,sum=0,y=0
  // Each pair of roads that meets at a corner rounds it. Where one runs into
  // the other almost alongside there is hardly a corner to round, and a road that
  // ends here rounds its corners, not the far side it runs up to.
  for(const o of list)if(o.d<d||!top){top=o;d=o.d}
  for(let i=1;i<list.length;i++)for(let j=0;j<i;j++){const a=list[i],b=list[j];if(a.cap||b.cap||!joined(net,a.r,b.r))continue;const c=Math.min(a.r.t.corner,b.r.t.corner),A=c-a.d,B=c-b.d;if(A<=0||B<=0)continue
   const k=Math.max(0,(a.nx*b.nx+a.nz*b.nz)/Math.max(1e-6,a.dist*b.dist));if(k<.999&&A>B*k&&B>A*k)d=Math.min(d,c-Math.sqrt((A*A+B*B-2*A*B*k)/(1-k*k)))}
  for(const o of list)if(o===top||joined(net,o.r,top.r)&&Math.abs(o.y-top.y)<2.5){const w=1/Math.max(.05,o.dist-o.r.t.half*.5)**3;sum+=w;y+=w*o.y}
  for(const e of net.endBins.get(key(Math.floor(x/48),Math.floor(z/48)))??[]){const v=hyp(x-e.x,z-e.z)-e.R;if(v<d){
   // Meet the sloping approach continuously at the edge of a turning head.
   const t=top.r===e.r?Math.min(1,(d-v)/2.5):1
   y+=(e.y*sum-y)*t;d=v;top={...e,dist:v+e.R,d:v}
  }}
  return {d,top,y:y/sum,list}
 }
 // The ground: level with a road beside it, then easing back to the land.
 const dry=(x,z,seen)=>{
  let g=land(x,z);let most=0;for(const p of padBins.get(key(Math.floor(x/16),Math.floor(z/16)))??[]){const w=1-smooth((hyp(Math.max(p.x0-x,x-p.x1,0),Math.max(p.z0-z,z-p.z1,0))-.8)/6);if(w>most){most=w;g=land(x,z)+(p.y-land(x,z))*w}}
  if(!seen.top)return g
  if(seen.d<=seen.top.r.t.band)return seen.y
  // Every road close by pulls the ground to its own height, the nearest most.
  let sum=0,y=0,free=1,lid=1e9;const pull=(at,u)=>{const w=1-smooth(u);if(w<=0)return;const k=w/Math.max(1e-6,1-w);sum+=k;y+=k*at;free*=1-w}
  pull(seen.y,(seen.d-seen.top.r.t.band)/(7+Math.abs(seen.y-g)*3.2))
  for(const o of near(x,z)){
   if(o.r===seen.top.r||joined(net,o.r,seen.top.r)&&!onDeck(o))continue
   const lat=Math.max(0,o.d-o.r.t.band)
   if(!onDeck(o)){pull(o.y,lat/(7+Math.abs(o.y-g)*3.2));continue}
   // Under a bridge the bank slopes down from each end of the deck, and stays below it.
   if(o.r.decks.some(([a,b])=>o.s>a+.1&&o.s<b-.1))lid=Math.min(lid,o.y-1.05+Math.max(0,lat-.5)*1.3)
   for(const [a,b] of o.r.decks)if(o.s>a&&o.s<b)for(const s of [a,b]){if((s<=0||s>=o.r.length)&&along(o.r,s).up>2)continue;const h=along(o.r,s).y,dy=Math.max(.5,Math.abs(h-g));pull(h,hyp((o.s-s)/(1.25*dy),lat/(7+dy*3.2)))}
  }
  return Math.min(Math.max(lid,g-.4),sum?y/sum+(g-y/sum)*free:g)
 }
 net.ground=(x,z,seen=net.look(x,z))=>{const g=dry(x,z,seen);if(!water)return g;const o=water.at(x,z);return !o||o.d>0&&seen.top&&seen.d<seen.top.r.t.band+1?g:water.carve(x,z,g,o)}
 // The height of the road itself: shared where roads meet, its own on a deck.
 net.height=(r,p,s)=>r.decks.some(([a,b])=>s>a-1&&s<b+1)?p.y:net.look(p.x,p.z).y
 return net
}
// The point a distance along a road, with its heading.
export function along(r,s,off=0){
 const l=r.line;if(r.w.closed)s=((s%r.length)+r.length)%r.length;s=clamp(s,0,r.length)
 let a=0,b=l.length-1;while(b-a>1){const m=(a+b)>>1;if(l[m].s<=s)a=m;else b=m}
 const p=l[a],q=l[b],n=q.s-p.s,t=(s-p.s)/n,tx=(q.x-p.x)/n,tz=(q.z-p.z)/n
 // Turn smoothly from one straight to the next, so offsets do not jump.
 let hx=tx,hz=tz;const o=t<.5?l[a-1]??(r.w.closed?l[l.length-2]:null):l[b+1]??(r.w.closed?l[1]:null)
 if(o){const from=t<.5?[p.x-o.x,p.z-o.z]:[o.x-q.x,o.z-q.z],m=hyp(...from),k=Math.abs(.5-t);hx+=(from[0]/m-tx)*k;hz+=(from[1]/m-tz)*k;const h=hyp(hx,hz);hx/=h;hz/=h}
 return {x:p.x+(q.x-p.x)*t+hz*off,z:p.z+(q.z-p.z)*t-hx*off,y:p.y+(q.y-p.y)*t,up:p.up+(q.up-p.up)*t,tx:hx,tz:hz}
}

// ---- Junctions --------------------------------------------------------------
const pairs=new WeakMap()
const joined=(net,a,b)=>a!==b&&(pairs.get(net)?.has(Math.min(a.n,b.n)*65536+Math.max(a.n,b.n))??false)
function joints(net){
 const at=new Map(),nodes=[],links=new Set();pairs.set(net,links)
 const find=(x,z,y)=>{for(let i=-1;i<2;i++)for(let j=-1;j<2;j++){const n=at.get(key(Math.round(x)+i,Math.round(z)+j));if(n&&hyp(n.x-x,n.z-z)<.8)for(const v of n)if(Math.abs(v.y-y)<2.5)return v}}
 for(const r of net.roads)r.w.pts.forEach((p,i)=>{
  const y=along(r,r.at[i]).y;let n=find(p.x,p.z,y);if(!n){n={x:p.x,z:p.z,y,ways:[]};const k=key(Math.round(p.x),Math.round(p.z)),l=at.get(k);if(l)l.push(n);else at.set(k,Object.assign([n],{x:p.x,z:p.z}));nodes.push(n)}
  n.ways.push({r,s:r.at[i],end:!r.w.closed&&(i===0||i===r.w.pts.length-1)})
 })
 // A slip road ends beside the lanes it joins, not on the middle of them.
 for(const r of net.roads)if(r.t.oneway&&!r.w.closed)for(const i of [0,r.w.pts.length-1]){
  const p=r.w.pts[i],own=find(p.x,p.z,along(r,r.at[i]).y);if(own.ways.length>1)continue
  const o=net.near(p.x,p.z).filter(o=>o.r!==r&&o.r.t.median&&o.d<1&&Math.abs(o.y-own.y)<2.5).sort((a,b)=>a.d-b.d)[0]
  if(o){own.ways.push({r:o.r,s:o.s,end:false});const c=along(o.r,o.s);own.x=c.x;own.z=c.z
   // Slip roads on both sides at one place make one junction, not two.
   const twin=nodes.find(n=>n!==own&&n.side&&n.side===o.r&&hyp(n.x-c.x,n.z-c.z)<30);if(twin){twin.ways.push(...own.ways.filter(w=>w.r!==o.r));own.ways=[]}else own.side=o.r}
 }
 net.nodes=nodes.filter(n=>n.ways.length>1)
 for(const n of net.nodes){
  // Two ends meeting is one road going on.
  n.plain=n.ways.length===2&&n.ways.every(w=>w.end)
  for(const a of n.ways){a.r.nodes.push({n,s:a.s});if(!n.plain)for(const b of n.ways)if(a.r!==b.r)links.add(Math.min(a.r.n,b.r.n)*65536+Math.max(a.r.n,b.r.n))}
 }
 net.ends=net.roads.filter(r=>!r.w.closed).flatMap(r=>[[0,-1],[r.length,1]].filter(([s])=>!r.nodes.some(v=>Math.abs(v.s-s)<.01)).map(([s,dir])=>({r,s,dir,R:Math.max(6.6,r.t.half+.8),...along(r,s)})))
 // Every road that carries traffic ends in room to turn round.
 net.endBins=new Map();for(const e of net.ends)if(e.r.t.lanes.length)for(let i=Math.floor((e.x-42)/48);i<=Math.floor((e.x+42)/48);i++)for(let j=Math.floor((e.z-42)/48);j<=Math.floor((e.z+42)/48);j++){const k=key(i,j);if(!net.endBins.has(k))net.endBins.set(k,[]);net.endBins.get(k).push(e)}
}
// How far from a junction a road is clear of the others that meet there.
function clearOf(net,n,r,s,dir,margin){
 const others=n.ways.filter(w=>w.r!==r).map(w=>w.r);let k=0
 // Roads that meet at a sharp angle part slowly: stop further back.
 const me=along(r,s);if(r.t.half<3.5&&n.ways.some(w=>w.r.t.rank>r.t.rank))margin+=3.2;for(const w of n.ways)if(w.r!==r){const p=along(w.r,w.s);for(const e of w.end?[w.s<.01?1:-1]:[1,-1])margin=Math.max(margin,1.6+6*Math.max(0,(me.tx*p.tx+me.tz*p.tz)*dir*e-.45))}
 for(;k<70;k+=.5){const at=s+dir*k;if(!r.w.closed&&(at<0||at>r.length))break;const p=along(r,at);if(net.near(p.x,p.z).every(o=>!others.includes(o.r)||o.d>margin||Math.abs(o.s-n.ways.find(w=>w.r===o.r).s)>90))break}
 return Math.max(k,r.t.median?8:1.5)
}
// Where two roads meet end to end, room to bend from one into the other.
function gentle(n){const [a,b]=n.ways.map(w=>{const p=along(w.r,w.s),k=w.s<.01?1:-1;return [p.tx*k,p.tz*k]}),cos=clamp(-(a[0]*b[0]+a[1]*b[1]),-1,1);return Math.min(22,3+12*Math.tan(Math.acos(cos)/2))}
// ---- Traffic ----------------------------------------------------------------
const measure=p=>{let l=0;for(let n=1;n<p.length;n++)l+=hyp(p[n][0]-p[n-1][0],p[n][1]-p[n-1][1]);return l}
function evenly(p,step){
 const length=measure(p),n=Math.max(1,Math.round(length/step)),out=[p[0]];let k=1,done=0
 for(let i=1;i<n;i++){
  const want=length*i/n;while(k<p.length-1&&done+hyp(p[k][0]-p[k-1][0],p[k][1]-p[k-1][1])<want){done+=hyp(p[k][0]-p[k-1][0],p[k][1]-p[k-1][1]);k++}
  const l=hyp(p[k][0]-p[k-1][0],p[k][1]-p[k-1][1]),t=l?(want-done)/l:0;out.push([0,1,2].map(c=>p[k-1][c]+(p[k][c]-p[k-1][c])*t))
 }
 out.push(p.at(-1));return {points:out,length}
}
// How far a spot is from the nearest line that traffic drives along, corners
// and all. Only lines at about the same height count.
export function drivingLines(net,list=wayLanes(net).lanes){
 const grid=new Map(),cell=6,key=(i,j)=>i*100003+j
 for(const l of list)for(let i=1;i<l.points.length;i++){const a=l.points[i-1],b=l.points[i],n=Math.max(1,Math.ceil(hyp(b[0]-a[0],b[1]-a[1])/.8));for(let k=0;k<n;k++){const p=[0,1,2].map(c=>a[c]+(b[c]-a[c])*k/n),g=key(Math.floor(p[0]/cell),Math.floor(p[1]/cell));if(!grid.has(g))grid.set(g,[]);grid.get(g).push(p)}}
 return (x,z,y)=>{let m=99;const i=Math.floor(x/cell),j=Math.floor(z/cell);for(let u=-1;u<2;u++)for(let v=-1;v<2;v++)for(const p of grid.get(key(i+u,j+v))??[])if(y===undefined||Math.abs(p[2]-y)<3)m=Math.min(m,hyp(p[0]-x,p[1]-z));return m}
}
// The lanes of every road and every way through its junctions.
// `lights` are the places where traffic lights stand. A junction with one is
// worked in two turns: the biggest road through it, then whatever crosses.
export const lit=(n,lights)=>!n.plain&&lights.some(p=>hyp(p.x-n.x,p.z-n.z)<17)
export const turnOf=(n,x,z)=>{const rank=w=>w.r.t.rank+(w.end?0:.25),w=[...n.ways].sort((a,b)=>rank(b)-rank(a))[0],o=along(w.r,w.s);return Math.abs(x*o.tx+z*o.tz)/(hyp(x,z)||1)>.707?0:1}
export function wayLanes(net,lights=[]){
 const list=[],arms=new Map();let junctions=0
 const arm=(n,r,dir)=>{const k=r.n+'|'+dir;if(!arms.has(n))arms.set(n,new Map());const m=arms.get(n);if(!m.has(k))m.set(k,{r,dir,in:[],out:[]});return m.get(k)}
 for(const r of net.roads){
  if(!r.t.lanes.length)continue
  const stops=r.nodes.map(({n,s})=>({n,s})).sort((a,b)=>a.s-b.s);if(!r.w.closed){if(!stops.length||stops[0].s>.01)stops.unshift({s:0});if(stops.at(-1).s<r.length-.01)stops.push({s:r.length})}
  const spans=r.w.closed?stops.map((a,i)=>[a,i+1<stops.length?stops[i+1]:{...stops[0],s:stops[0].s+r.length}]):stops.slice(1).map((b,i)=>[stops[i],b])
  for(const [a,b] of spans){
   // A lane stops short of a dead end, so that turning round fits in its circle.
   const room=!r.t.median&&!r.w.closed&&r.length>16?6:0,ca=!a.n?room:a.n.plain?gentle(a.n):clearOf(net,a.n,r,a.s,1,r.w.closed?.8:2.3),cb=!b.n?room:b.n.plain?gentle(b.n):clearOf(net,b.n,r,b.s%(r.w.closed?r.length:Infinity),-1,r.w.closed?.8:2.3);let s0=a.s+ca,s1=b.s-cb
   // Two junctions almost on top of each other still need a lane between.
   if(s1-s0<2){const m=clamp((s0+s1)/2,a.s+.6,b.s-.6);s0=m-.5;s1=m+.5}
   for(const way of r.t.oneway?[1]:[1,-1])r.t.lanes.forEach((off,index)=>{
    const p=[],n=Math.max(1,Math.ceil((s1-s0)/2.5));for(let i=0;i<=n;i++){const q=along(r,way>0?s0+(s1-s0)*i/n:s1-(s1-s0)*i/n,off*way);p.push([q.x,q.z,net.height(r,q,way>0?s0+(s1-s0)*i/n:s1-(s1-s0)*i/n)])}
    const l={r,way,lane:index,junction:-1,speed:r.t.speed,...evenly(p,4),next:[],h0:along(r,way>0?s0:s1),h1:along(r,way>0?s1:s0)};list.push(l)
    const from=way>0?a:b,to=way>0?b:a
    if(from.n)arm(from.n,r,way).out.push(l);else (r.ends??=[]).push(['out',way>0?0:1,l])
    if(to.n)arm(to.n,r,-way).in.push(l);else (r.ends??=[]).push(['in',way>0?1:0,l])
   })
  }
 }
 const add=(a,b,junction,speed,p)=>{const l={junction,speed,...evenly(p,measure(p)<34?.45:.9),next:[b],turn:true};a.next.push(l);list.push(l);return l}
 const bend=(a,b)=>{
  const p=a.points.at(-1),q=b.points[0],[hx,hz]=[a.h1.tx*a.way,a.h1.tz*a.way],[gx,gz]=[b.h0.tx*b.way,b.h0.tz*b.way],l=hyp(q[0]-p[0],q[1]-p[1]),cos=hx*gx+hz*gz,k=l*(cos>.9?.34:cos>-.3?.39:.6),out=[]
  for(let i=0;i<=28;i++){const t=i/28,u=1-t,A=u*u*u,B=3*u*u*t,C=3*u*t*t,D=t*t*t;out.push([A*p[0]+B*(p[0]+hx*k)+C*(q[0]-gx*k)+D*q[0],A*p[1]+B*(p[1]+hz*k)+C*(q[1]-gz*k)+D*q[1],p[2]+(q[2]-p[2])*t])}
  return out
 }
 for(const [n,m] of arms){
  const all=[...m.values()],id=n.plain?-1:junctions++,made=[]
  for(const a of all)for(const l of a.in)for(const b of all){
   if(b===a||!b.out.length)continue
   const hx=l.h1.tx*l.way,hz=l.h1.tz*l.way,g=b.out[0],gx=g.h0.tx*g.way,gz=g.h0.tz*g.way,cos=hx*gx+hz*gz,left=hx*gz-hz*gx<0,most=a.in.length-1,top=b.out.length-1
   let to
   if(b.r===a.r||cos>.86&&most===top)to=b.out.find(o=>o.lane===l.lane)??b.out[top]
   else if(cos<-.86)continue
   // Slip roads leave from and join the lane at the side.
   else if(a.r.t.median&&b.r.t.oneway||b.r.t.median&&a.r.t.oneway){if(b.r.t.oneway&&l.lane!==most)continue;to=b.out[top];const c=along(a.r.t.median?a.r:b.r,n.ways.find(w=>w.r===(a.r.t.median?a.r:b.r)).s),s=(q,h)=>(q[0]-c.x)*c.tz-(q[1]-c.z)*c.tx;if(s(l.points.at(-1))*s(to.points[0])<0)continue}
   else if(cos>.86)to=b.out[Math.min(l.lane,top)]
   else if(left){if(l.lane!==most)continue;to=b.out[top]}else{if(l.lane!==0)continue;to=b.out[0]}
   const speed=n.plain?l.speed:Math.min(l.speed,g.speed,cos>.94?12.5:cos>.86?9.5:left?5:6.2),v=add(l,to,id,b.r===a.r?Math.min(l.speed,a.r.t.median?20:12.5):speed,bend(l,to));v.of=a.r;v.to=b.r;made.push(v)
  }
  if(n.plain)continue
  n.id=id
  if(made.length>32)made.length=32
  made.forEach((a,i)=>{a.index=i;a.conflicts=0})
  // Whoever stays on the biggest road here has the right of way.
  const rank=w=>w.r.t.rank+(w.end?0:.25),top=Math.max(...n.ways.map(rank));for(const a of made)a.major=n.ways.some(w=>w.r===a.of&&w.r===a.to&&rank(w)===top)
  for(const a of made)for(const b of made)if(a!==b&&a.points.some(p=>b.points.some(q=>hyp(p[0]-q[0],p[1]-q[1])<2.9)))a.conflicts=(a.conflicts|1<<b.index)>>>0
  if(lit(n,lights))for(const a of all)for(const l of a.in){const g=turnOf(n,l.h1.tx,l.h1.tz);for(const v of l.next)if(v.junction===id){v.signal=true;v.group=g}}
 }
 // Round and back at a dead end. A motorway carries on off the map instead.
 for(const r of net.roads)for(const side of [0,1]){
  const e=(r.ends??[]).filter(v=>v[1]===side),into=e.filter(v=>v[0]==='in').map(v=>v[2]),back=e.filter(v=>v[0]==='out').map(v=>v[2])
  for(const a of into){const b=back.find(o=>o.lane===a.lane);if(!b)continue;if(r.t.median){const p=a.points.at(-1),q=b.points[0],c=[(p[0]+q[0])/2,(p[1]+q[1])/2],h=[a.h1.tx*a.way,a.h1.tz*a.way],u=[p[0]-c[0],p[1]-c[1]],R=hyp(...u),pts=[];for(let i=0;i<=12;i++){const w=Math.PI*i/12;pts.push([c[0]+u[0]*Math.cos(w)+h[0]*R*Math.sin(w),c[1]+u[1]*Math.cos(w)+h[1]*R*Math.sin(w),p[2]])}add(a,b,-1,a.lane?7:3.9,pts)}else{
   const h=[a.h1.tx*a.way,a.h1.tz*a.way],p=a.points.at(-1),c=[p[0]-h[1]*-r.t.lanes[0],p[1]+h[0]*-r.t.lanes[0]]
   const pts=[[0,-r.t.lanes[0]],[2.4,-2.6],[5.1,-3.9],[7.9,-4.15],[10.2,-2.9],[11.2,0],[10.2,2.9],[7.9,4.15],[5.1,3.9],[2.4,2.6],[0,r.t.lanes[0]]].map(([u,v])=>[u-6,v])
   const m=back[0].points[0],mx=(p[0]+m[0])/2,mz=(p[1]+m[1])/2;const knots=[{x:p[0]-h[0]*2,z:p[1]-h[1]*2},{x:p[0],z:p[1]},...pts.slice(1,-1).map(([u,v])=>({x:mx+h[0]*(u+6)-h[1]*v,z:mz+h[1]*(u+6)+h[0]*v})),{x:m[0],z:m[1]},{x:m[0]-h[0]*2,z:m[1]-h[1]*2}],way=curve(knots,false),from=way.knots[1],to=way.knots.at(-2);add(a,b,-1,3.9,way.out.slice(from,to+1).map(q=>[q.x,q.z,net.look(q.x,q.z).y]))}}
  if(side)delete r.ends
 }
 // Lanes with nowhere to go would hold everyone up behind them.
 let keep=list;for(;;){const dead=new Set(keep.filter(l=>!l.next.length));if(!dead.size)break;keep=keep.filter(l=>!dead.has(l));for(const l of keep)l.next=l.next.filter(n=>!dead.has(n))}
 const at=new Map(keep.map((l,i)=>[l,i]));for(const l of keep)l.ids=l.next.map(n=>at.get(n)).filter(n=>n!==undefined).slice(0,3)
 return {lanes:keep,junctions}
}
export {smooth,clamp}
