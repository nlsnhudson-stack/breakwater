// Land with a use. An area is a shape drawn on the map and what it is for;
// where two lie over each other the later one shows. What it holds (rows of
// crops, trees, parking bays, graves) is worked out from its shape, so moving
// a corner moves all of it.
//   area {id, use, pts:[{x,z}...], edge?, seed?, name?}
import {hash} from './bell-frame.mjs'
import {tint} from './bell-recipes.mjs'
import {boundaries,roll} from './plants.mjs'
const hyp=Math.hypot
// `soil` is what the ground is made of; the engine grows what belongs on it.
export const uses={
 Pasture:{group:'Farm',soil:0x738755,edge:'Hedge',plan:'#6b8a4c'},Meadow:{group:'Farm',soil:0x7b8c4f,edge:'Hedge',plan:'#7f9150'},
 Wheat:{group:'Farm',soil:0xb0955a,edge:'Hedge',plan:'#b89c56',lines:0x8d7444},Barley:{group:'Farm',soil:0xa9a166,edge:'Hedge',plan:'#aaa466',lines:0x86794a},Rapeseed:{group:'Farm',soil:0xa8a13a,edge:'Hedge',plan:'#c9bd35',lines:0x6c7434},
 Ploughed:{group:'Farm',soil:0x6e553c,edge:'Hedge',plan:'#725a42',furrows:true},Orchard:{group:'Farm',soil:0x708651,edge:'Hedge',plan:'#5f7d45'},
 Wood:{group:'Farm',soil:0x5b5a3a,edge:'None',plan:'#3c5a35'},'Pine wood':{group:'Farm',soil:0x5e4f38,edge:'None',plan:'#2f4c38'},
 Park:{group:'Town',soil:0x6f8a51,edge:'None',plan:'#5f8a4a'},'Playing field':{group:'Town',soil:0x6c8a4d,edge:'None',plan:'#699149'},Churchyard:{group:'Town',soil:0x6d824d,edge:'Stone wall',plan:'#64804f'},
 Allotments:{group:'Town',soil:0x74603f,edge:'Hedge',plan:'#7a6a48'},Gardens:{group:'Town',soil:0x6f8a4e,edge:'None',plan:'#71894f'},
 'Car park':{group:'Town',soil:0x5a5d61,edge:'None',plan:'#565a60',paved:[0x565a5f,2]},Square:{group:'Town',soil:0xb0a998,edge:'None',plan:'#a8a291',paved:[0xb3ac9c,0]},Path:{group:'Town',soil:0x9a958a,edge:'None',plan:'#b4aea0',paved:[0xaaa497,0]},Drive:{group:'Town',soil:0x74706a,edge:'None',plan:'#7d7973',paved:[0x7c7871,2],tones:[[0x7c7871,2],[0x9c6a55,3],[0xa9a395,0],[0x55585c,2]]},
 Gravel:{group:'Town',soil:0xb7a67e,edge:'None',plan:'#c4b48c',paved:[0xc3b189,1]},
 Boards:{group:'Town',soil:0x8f6f4b,edge:'None',plan:'#94734e',paved:[0x9a7650,6]},'Red earth':{group:'Town',soil:0xa8714c,edge:'None',plan:'#ad754f',paved:[0xb07a52,1]},'Blue paving':{group:'Town',soil:0x66769a,edge:'None',plan:'#66769a',paved:[0x6a7ca6,3]},'Brick paving':{group:'Town',soil:0xa8655a,edge:'None',plan:'#ad6a5e',paved:[0xb36c5e,3]},
 Yard:{group:'Town',soil:0x8d8a82,edge:'None',plan:'#85827a',paved:[0x918e86,0]},
 Runway:{group:'Airport',soil:0x4d5054,edge:'None',plan:'#44474b',paved:[0x474a4e,2]},Taxiway:{group:'Airport',soil:0x5a5d61,edge:'None',plan:'#565a60',paved:[0x595c60,2]},Apron:{group:'Airport',soil:0x9b9a93,edge:'None',plan:'#96958e',paved:[0xa19f97,0]}
}
// The plough follows the longest side. Its direction is kept in the last bits
// of the colour, for the engine to draw the furrows by.
export const soilOf=a=>{const u=uses[a.use];if(!u?.furrows)return u?.soil;let best=0,t=0;a.pts.forEach((p,i)=>{const q=a.pts[(i+1)%a.pts.length],l=hyp(q.x-p.x,q.z-p.z);if(l>best){best=l;t=Math.atan2(q.z-p.z,q.x-p.x)}});const k=((Math.round(t/Math.PI*32)%32)+32)%32;return 0x6e5400|k>>4<<8|0x30|k&15}
export const useNames=Object.keys(uses),edgeNames=['None',...Object.keys(boundaries)]
export const farm=a=>uses[a?.use]?.group==='Farm'
export function inside(p,x,z){let c=false;for(let i=0,j=p.length-1;i<p.length;j=i++)if((p[i].z>z)!==(p[j].z>z)&&x<(p[j].x-p[i].x)*(z-p[i].z)/(p[j].z-p[i].z)+p[i].x)c=!c;return c}
export const size=a=>{const p=a.pts;let s=0;for(let i=0,j=p.length-1;i<p.length;j=i++)s+=p[j].x*p[i].z-p[i].x*p[j].z;return Math.abs(s)/2}
export const edgeDistance=(p,x,z)=>{let m=1e9;for(let i=0,j=p.length-1;i<p.length;j=i++){const dx=p[i].x-p[j].x,dz=p[i].z-p[j].z,t=Math.min(1,Math.max(0,((x-p[j].x)*dx+(z-p[j].z)*dz)/(dx*dx+dz*dz||1)));m=Math.min(m,hyp(x-p[j].x-dx*t,z-p[j].z-dz*t))}return m}
// Finding the area at a point, and the edges near one, without looking at all.
export function areaIndex(map){
 const list=(map.areas??[]).map((a,n)=>{const xs=a.pts.map(p=>p.x),zs=a.pts.map(p=>p.z);return {a,n,x0:Math.min(...xs),x1:Math.max(...xs),z0:Math.min(...zs),z1:Math.max(...zs)}})
 const bin=48,bins=new Map(),lines=new Map(),key=(i,j)=>i*65536+j,push=(m,k,v)=>{const l=m.get(k);if(l)l.push(v);else m.set(k,[v])}
 for(const v of list){
  for(let i=Math.floor(v.x0/bin);i<=Math.floor(v.x1/bin);i++)for(let j=Math.floor(v.z0/bin);j<=Math.floor(v.z1/bin);j++)push(bins,key(i,j),v)
  v.a.pts.forEach((p,i)=>{const q=v.a.pts[(i+1)%v.a.pts.length],l={v,p,q};for(let i=Math.floor(Math.min(p.x,q.x)/bin);i<=Math.floor(Math.max(p.x,q.x)/bin);i++)for(let j=Math.floor(Math.min(p.z,q.z)/bin);j<=Math.floor(Math.max(p.z,q.z)/bin);j++)push(lines,key(i,j),l)})
 }
 const at=(x,z)=>{const l=bins.get(key(Math.floor(x/bin),Math.floor(z/bin)));if(l)for(let i=l.length-1;i>=0;i--){const v=l[i];if(x>=v.x0&&x<=v.x1&&z>=v.z0&&z<=v.z1&&inside(v.a.pts,x,z))return v}}
 // Does an edge run through this square? Gives the finest ground it needs.
 const crossed=(x,z,w)=>{
  let need=0,paved=false
  for(let i=Math.floor(x/bin);i<=Math.floor((x+w)/bin);i++)for(let j=Math.floor(z/bin);j<=Math.floor((z+w)/bin);j++)for(const {v,p,q} of lines.get(key(i,j))??[]){
   let t0=0,t1=1;const dx=q.x-p.x,dz=q.z-p.z;let hit=true
   for(const [s,d,lo,hi] of [[p.x,dx,x,x+w],[p.z,dz,z,z+w]]){if(Math.abs(d)<1e-9){if(s<=lo||s>=hi)hit=false;continue}let a=(lo-s)/d,b=(hi-s)/d;if(a>b)[a,b]=[b,a];t0=Math.max(t0,a);t1=Math.min(t1,b)}
   if(hit&&t1-t0>1e-6){const f=farm(v.a)?3:1.5;if(!need||f<need)need=f;if(uses[v.a.use]?.paved)paved=true}
  }
  return {need,paved}
 }
 return {list,at,crossed,above:(v,x,z)=>{const o=at(x,z);return o&&o.n>v.n?o:null}}
}

// ---- Laying them out ----------------------------------------------------------
// `strip` draws a surface, `thing` stands an object from a master, `line` adds a
// stretch of hedge or wall as one object of its own.
export function layAreas(map,{net,index,strip,G,top,thing,line,pads=[]}){
 const clear=(x,z,m)=>{if(m>=2&&net.near(x,z,14).some(o=>o.r.t.marks==='rail'&&o.d<m+1))return false;if(net.holes?.some(h=>x>h.x0-m&&x<h.x1+m&&z>h.z0-m&&z<h.z1+m))return false;const v=net.look(x,z);return (!v.top||v.d>v.top.r.t.band+m)&&(!net.water||net.water.dry(x,z,m,net.land(x,z)))},height=(x,z)=>G(x,z)+top
 const free=(x,z,m)=>clear(x,z,m)&&!pads.some(p=>x>p.x0-m&&x<p.x1+m&&z>p.z0-m&&z<p.z1+m)
 // The area turned so that its longest side runs along u.
 const frame=a=>{let best=0,tx=1,tz=0;a.pts.forEach((p,i)=>{const q=a.pts[(i+1)%a.pts.length],l=hyp(q.x-p.x,q.z-p.z);if(l>best){best=l;tx=(q.x-p.x)/l;tz=(q.z-p.z)/l}});const o=a.pts[0],to=p=>({u:(p.x-o.x)*tx+(p.z-o.z)*tz,v:-(p.x-o.x)*tz+(p.z-o.z)*tx}),pts=a.pts.map(to)
  return {tx,tz,pts,at:(u,v)=>({x:o.x+tx*u-tz*v,z:o.z+tz*u+tx*v}),u0:Math.min(...pts.map(p=>p.u)),u1:Math.max(...pts.map(p=>p.u)),v0:Math.min(...pts.map(p=>p.v)),v1:Math.max(...pts.map(p=>p.v)),
   spans:v=>{const c=[];pts.forEach((p,i)=>{const q=pts[(i+1)%pts.length];if((p.v>v)!==(q.v>v))c.push(p.u+(q.u-p.u)*(v-p.v)/(q.v-p.v))});c.sort((a,b)=>a-b);const out=[];for(let i=0;i+1<c.length;i+=2)out.push([c[i],c[i+1]]);return out}}}
 // Where a run along u stays on this area and off the roads.
 const runs=(w,f,v,a,b,step=3,m=.2)=>{const out=[];let from=null;const n=Math.max(1,Math.ceil((b-a)/step));for(let i=0;i<=n;i++){const u=a+(b-a)*i/n,good=u=>{const p=f.at(u,v);return clear(p.x,p.z,m)&&!index.above(w,p.x,p.z)},ok=good(u),edge=()=>{let lo=u-(b-a)/n,hi=u;for(let k=0;k<6;k++){const c=(lo+hi)/2;if(good(c)===!ok)lo=c;else hi=c}return ok?hi:lo} // right up to the edge
  if(ok&&from===null)from=i?edge():u;if((!ok||i===n)&&from!==null){const end=ok?u:edge();if(end-from>.4)out.push([from,end]);from=null}}return out}
 // Short enough pieces to follow the ground, which must not show through them.
 const lay=(f,v,a,b,w,thick,lift,color,mat,most=12)=>{
  const G=(u,v)=>{const p=f.at(u,v);return height(p.x,p.z)}
  // A wide piece leans with the hill, and is halved where the hill is round.
  if(w>1){for(const t of [0,.5,1]){const u=a+(b-a)*t;if(Math.abs((G(u,v-w/2)+G(u,v+w/2))/2-G(u,v))>.009||Math.abs((G(u,v+w/2)-G(u,v-w/2))-(G(a,v+w/2)-G(a,v-w/2)))>.03&&b-a<1.5){lay(f,v-w/4,a,b,w/2+.004,thick,lift,color,mat,most);lay(f,v+w/4,a,b,w/2+.004,thick,lift+.0008,color,mat,most);return}}}
  let n=Math.max(1,Math.ceil((b-a)/most));const Y=u=>{const p=f.at(u,v);return height(p.x,p.z)};for(let k=0;k<4&&(b-a)/n>1.4;k++){let bad=false;for(let i=0;i<n&&!bad;i++){const p=a+(b-a)*i/n,q=a+(b-a)*(i+1)/n,s=Y(p),e=Y(q);for(const t of [.25,.5,.75])if(Math.abs(Y(p+(q-p)*t)-s-(e-s)*t)>.009)bad=true}if(!bad)break;n*=2}for(let i=0;i<n;i++){const p=f.at(a+(b-a)*i/n,v),q=f.at(a+(b-a)*(i+1)/n,v);const u=a+(b-a)*(i+.5)/n,s=w>.3?(G(u,v+w/2)-G(u,v-w/2))/w:0;strip(p.x,height(p.x,p.z)+lift,p.z,q.x,height(q.x,q.z)+lift,q.z,w,thick,color,mat,n>1?.012:0,true,Math.abs(s)>.0015?-Math.atan(s):0)}}
 // Edging stones along a winding path, over the stepped ends of its paving. Left out where another path joins.
 function edging(w,color){
  const P=w.a.pts,n=P.length,joined=(x,z)=>index.list.some(o=>o!==w&&uses[o.a.use]?.paved&&!o.a.under&&x>=o.x0&&x<=o.x1&&z>=o.z0&&z<=o.z1&&inside(o.a.pts,x,z))
  let area=0;P.forEach((p,i)=>{const q=P[(i+1)%n];area+=p.x*q.z-q.x*p.z});const s=area>0?1:-1
  P.forEach((p,i)=>{const q=P[(i+1)%n],l=hyp(q.x-p.x,q.z-p.z);if(l<.05)return;const tx=(q.x-p.x)/l,tz=(q.z-p.z)/l,nx=tz*s*.12,nz=-tx*s*.12,f={at:(u,v)=>({x:p.x+nx+tx*u-tz*v,z:p.z+nz+tz*u+tx*v})}
   const m=Math.max(1,Math.ceil(l/.5));let from=null;for(let k=0;k<=m;k++){const u=l*Math.min(k+.5,m)/m,c=f.at(u,0),ok=k<m&&!joined(c.x,c.z)&&clear(c.x,c.z,0);if(ok&&from===null)from=k;if(!ok&&from!==null){lay(f,0,from*l/m-.05,k*l/m+.05,.84,.13,.03+(i&1)*.0015,color,0);from=null}}})
 }
 function pave(w,f,color,mat,lift,vary=0){
  const cuts=[...new Set([...f.pts,...(net.holes??[]).filter(h=>inside(w.a.pts,(h.x0+h.x1)/2,(h.z0+h.z1)/2)).flatMap(h=>[[h.x0,h.z0],[h.x1,h.z1],[h.x0,h.z1],[h.x1,h.z0]].map(([x,z])=>({v:-(x-w.a.pts[0].x)*f.tz+(z-w.a.pts[0].z)*f.tx})))].map(p=>+p.v.toFixed(3)))].sort((a,b)=>a-b)
  for(let c=0;c+1<cuts.length;c++){
   const a=cuts[c],b=cuts[c+1];if(b-a<.02)continue
   const s0=f.spans(a+.001),s1=f.spans(b-.001),square=s0.length===s1.length&&s0.every((s,i)=>Math.abs(s[0]-s1[i][0])<.05&&Math.abs(s[1]-s1[i][1])<.05),n=Math.ceil((b-a)/(square?4:.6))
   for(let i=0;i<n;i++){const v=a+(b-a)*(i+.5)/n;for(const [p,q] of f.spans(v))for(const [x,y] of runs(w,f,v,p,q,1,-.05))lay(f,v,x,y,(b-a)/n+.01,.12,lift+(i&1)*.0012,vary?tint(color,hash(i*7+c)%vary):color,mat)}
  }
 }
 const lines=(w,f,c)=>{for(let v=f.v0+9;v<f.v1-5;v+=24)for(const o of [-.9,.9])for(const [a,b] of f.spans(v+o))for(const [p,q] of runs(w,f,v+o,a+4,b-4,8,3))if(q-p>8)lay(f,v+o,p,q,.42,.05,.012,c,1,24)}
 const orchard=(w,f,seed)=>{for(let v=f.v0+5;v<f.v1-4;v+=6.5)for(const [a,b] of f.spans(v))for(let u=a+4.5;u<b-4;u+=5.5){const p=f.at(u,v);if(clear(p.x,p.z,4)&&!index.above(w,p.x,p.z))thing('Apple tree',p.x,height(p.x,p.z),p.z,hash(Math.round(u*7+v))&3,{seed:1+hash(Math.round(u*3+v*11+seed))%3})}}
 const grove=(w,f,kinds,pitch,seed)=>{
  let i=0;for(let v=f.v0+2;v<f.v1-1.5;v+=pitch){i++;let j=0;for(let u=f.u0+(i&1?pitch/2:0);u<f.u1;u+=pitch){j++;const k=hash(seed*31+i*1009+j*37),p=f.at(u+(k%100/100-.5)*pitch*.62,v+((k>>>8)%100/100-.5)*pitch*.62)
   if(!inside(w.a.pts,p.x,p.z)||index.above(w,p.x,p.z)||!free(p.x,p.z,3.2)||edgeDistance(w.a.pts,p.x,p.z)<1.8)continue
   if((k>>>5)%9===0){thing('Bush',p.x,height(p.x,p.z),p.z,k&3,{seed:1+k%3});continue}thing(kinds[(k>>>12)%kinds.length],p.x,height(p.x,p.z),p.z,(k>>>3)&3,{seed:1+(k>>>16)%4})}}
 }
 for(const w of index.list){
  const a=w.a,u=uses[a.use];if(!u)continue
  const f=frame(a),seed=a.seed??hash(w.n*97+Math.round(a.pts[0].x*3+a.pts[0].z))%997
  if(u.paved)pave(w,f,...(u.tones?u.tones[seed%u.tones.length]:u.paved),.02,0)
  if(a.trim)edging(w,a.trim)
  if(u.lines)lines(w,f,u.lines)
  if(a.use==='Orchard')orchard(w,f,seed)
  if(a.use==='Wood')grove(w,f,['Oak','Beech','Oak','Silver birch','Beech','Oak'],9.4,seed)
  if(a.use==='Pine wood')grove(w,f,['Scots pine','Fir','Fir'],8,seed)
  if(a.use==='Park')grove(w,f,['Oak','Beech','Silver birch','Cherry','Weeping willow'],a.pitch??19,seed)
  if(a.use==='Car park')bays(w,f)
  if(a.use==='Runway')runway(f)
  if(a.use==='Apron')joints(w,f)
  // Yellow lines for pilots to follow.
  for(const l of a.lines??[])for(let i=1;i<l.length;i++){const [p,q]=[l[i-1],l[i]];strip(p.x,height(p.x,p.z)+.036,p.z,q.x,height(q.x,q.z)+.036,q.z,.32,.02,0xd9b33a,2,.1)}
  if(a.use==='Square')slabs(w,f)
  if(a.use==='Playing field')pitch(w,f)
  if(a.use==='Churchyard')graves(w,f,seed)
  if(a.use==='Allotments')beds(w,f,seed)
 }
 // White paint: the edges, the middle, the piano keys and the touchdown marks.
 function runway(f){
  const c=(f.v0+f.v1)/2,W=f.v1-f.v0,L=f.u1-f.u0,mark=(u0,u1,v,w)=>{const n=Math.ceil((u1-u0)/12);for(let i=0;i<n;i++){const p=f.at(u0+(u1-u0)*i/n,v),q=f.at(u0+(u1-u0)*(i+1)/n,v);strip(p.x,height(p.x,p.z)+.034,p.z,q.x,height(q.x,q.z)+.034,q.z,w,.02,0xe9e8df,2,.01)}}
  for(const s of [-1,1])mark(f.u0+6,f.u1-6,c+s*(W/2-1.6),.9);for(let u=f.u0+70;u<f.u1-80;u+=50)mark(u,u+30,c,.9)
  for(const e of [0,1]){const at=(a,b)=>e?[f.u1-b,f.u1-a]:[f.u0+a,f.u0+b];for(const s of [-1,1]){for(let i=0;i<6;i++)mark(...at(8,38),c+s*(2.6+i*3),1.7);if(L>900){mark(...at(300,345),c+s*7.5,3);for(let k=0;k<3;k++)for(let i=0;i<3-k;i++)mark(...at(150+k*75+(k===2?90:0),172+k*75+(k===2?90:0)),c+s*(5.5+i*3),1.8)}}}
 }
 // Concrete is cast in big squares.
 function joints(w,f){for(const [a0,a1,across] of [[f.v0,f.v1,false],[f.u0,f.u1,true]])for(let v=a0+15;v<a1-3;v+=15)if(!across){for(const [a,b] of f.spans(v))for(const [p,q] of runs(w,f,v,a+.4,b-.4,3,.1))lay(f,v,p,q,.14,.02,.03,0x7b7972,0,24)}else{let from=null;for(let u=f.v0+.4;;u+=3){const p=f.at(v,Math.min(u,f.v1-.4)),ok=u<=f.v1-.4&&inside(w.a.pts,p.x,p.z)&&clear(p.x,p.z,.1)&&!index.above(w,p.x,p.z);if(ok&&from===null)from=u;if(!ok&&from!==null){for(let a=from;a<u-.1;a+=24){const s=f.at(v,a),e=f.at(v,Math.min(u,a+24));strip(s.x,height(s.x,s.z)+.031,s.z,e.x,height(e.x,e.z)+.031,e.z,.14,.02,0x7b7972,0)}from=null}if(u>f.v1-.4)break}}}
 // Rows of bays with a lane between, as many as the shape has room for.
 function bays(w,f){
  const deep=4.8,aisle=6.1,W=f.v1-f.v0,mod=2*deep+aisle,n=Math.max(1,Math.floor((W+.6)/mod)),start=(f.v0+f.v1)/2-n*mod/2,out=[]
  const ok=(u,v)=>{const p=f.at(u,v);return inside(w.a.pts,p.x,p.z)&&clear(p.x,p.z,.1)&&!index.above(w,p.x,p.z)}
  for(let k=0;k<n;k++)for(const s of [0,1]){
   const v0=start+k*mod+(s?deep+aisle:0),v1=v0+deep,at=u=>ok(u,v0+.15)&&ok(u,v1-.15);let last=false
   for(let u=f.u0+.4;u<=f.u1-.3;u+=2.45){const here=at(u),next=at(u+2.45);if(here&&(next||last)){const p=f.at(u,v0+.1),q=f.at(u,v1-.1);strip(p.x,height(p.x,p.z)+.034,p.z,q.x,height(q.x,q.z)+.034,q.z,.1,.012,0xdedbcf,2)}if(here&&next){const c=f.at(u+1.22,(v0+v1)/2);out.push({x:c.x,z:c.z,s,f})}last=here&&next}
  }
  w.a.bays=undefined;(layAreas.bays??=new Map()).set(w.a.id,out.map(({x,z,s})=>({x,z,yaw:Math.atan2(-f.tz*(s?1:-1),f.tx*(s?1:-1))})))
 }
 // Big pale flags with darker bands, the way a market place is laid.
 function slabs(w,f){for(let v=f.v0+3;v<f.v1-1;v+=6)for(const [a,b] of f.spans(v))for(const [p,q] of runs(w,f,v,a+.4,b-.4,1,.1))lay(f,v,p,q,.42,.05,.0265,0x8f897c,0)
  for(let u=f.u0+3;u<f.u1-1;u+=6){const P=f.at(u,f.v0);let from=null;for(let v=f.v0+.4;v<=f.v1-.3;v+=.5){const p=f.at(u,v),ok=inside(w.a.pts,p.x,p.z)&&clear(p.x,p.z,.1)&&!index.above(w,p.x,p.z);if(ok&&from===null)from=v;if((!ok||v+.5>f.v1-.3)&&from!==null){const s=f.at(u,from),e=f.at(u,v);if(v-from>1)strip(s.x,height(s.x,s.z)+.0275,s.z,e.x,height(e.x,e.z)+.0275,e.z,.42,.05,0x8f897c,0);from=null}}}}
 function pitch(w,f){
  const c=[(f.u0+f.u1)/2,(f.v0+f.v1)/2];let L=Math.min(100,f.u1-f.u0-8),W=Math.min(64,f.v1-f.v0-8,L*.66)
  // Smaller where a road or its turning circle cuts into the field.
  const cut=()=>{for(const s of [-1,1])for(let i=-6;i<=6;i++){const p=f.at(c[0]+s*(L/2+1.5),c[1]+i/6*W/2),q=f.at(c[0]+i/6*L/2,c[1]+s*W/2);if(!clear(p.x,p.z,.8)||!clear(q.x,q.z,.8))return true}return false};while(L>=40&&W>=26&&cut()){L-=4;W=Math.min(W,L*.66)}if(L<40||W<26)return
  const mark=(u0,v0,u1,v1)=>{const l=hyp(u1-u0,v1-v0),n=Math.ceil(l/12);for(let i=0;i<n;i++){const p=f.at(c[0]+u0+(u1-u0)*i/n,c[1]+v0+(v1-v0)*i/n),q=f.at(c[0]+u0+(u1-u0)*(i+1)/n,c[1]+v0+(v1-v0)*(i+1)/n);strip(p.x,height(p.x,p.z)+.014,p.z,q.x,height(q.x,q.z)+.014,q.z,.12,.03,0xe9e8dc,2,.06)}},x=L/2,y=W/2
  for(let i=0;i<Math.floor(L/8);i+=2){const u=-x+(i+.5)*L/Math.floor(L/8),p=f.at(c[0]+u,c[1]-y),q=f.at(c[0]+u,c[1]+y);strip(p.x,height(p.x,p.z)+.006,p.z,q.x,height(q.x,q.z)+.006,q.z,L/Math.floor(L/8),.04,0x7b9857,1)}
  mark(-x,-y,x,-y);mark(-x,y,x,y);mark(-x,-y,-x,y);mark(x,-y,x,y);mark(0,-y,0,y)
  for(const s of [-1,1]){const b=Math.min(20,y*.62),d=Math.min(16.5,x*.33);mark(s*x,-b,s*(x-d),-b);mark(s*x,b,s*(x-d),b);mark(s*(x-d),-b,s*(x-d),b);mark(s*x,-9,s*(x-5.5),-9);mark(s*x,9,s*(x-5.5),9);mark(s*(x-5.5),-9,s*(x-5.5),9);const g=f.at(c[0]+s*(x+.6),c[1]),h=[f.tx*s,f.tz*s];thing('Goal',g.x,height(g.x,g.z),g.z,Math.abs(h[0])>Math.abs(h[1])?(h[0]>0?3:1):(h[1]>0?2:0))}
  for(let i=0;i<20;i++){const p=i/20*2*Math.PI,q=(i+1)/20*2*Math.PI,r=Math.min(9.15,y*.36);mark(r*Math.cos(p),r*Math.sin(p),r*Math.cos(q),r*Math.sin(q))}
 }
 function graves(w,f,seed){
  let n=0;for(let v=f.v0+3;v<f.v1-2;v+=3.1)for(let u=f.u0+2.5;u<f.u1-2;u+=1.9){n++;const k=hash(seed*13+n*71);if(k%5===0)continue;const p=f.at(u+(k%7-3)*.05,v+((k>>>4)%7-3)*.06);if(!inside(w.a.pts,p.x,p.z)||edgeDistance(w.a.pts,p.x,p.z)<2.2||!free(p.x,p.z,2.4)||index.above(w,p.x,p.z)||(w.a.clear??[]).some(c=>hyp(c.x-p.x,c.z-p.z)<c.r))continue
   thing('Gravestone',p.x,height(p.x,p.z),p.z,Math.abs(f.tx)>Math.abs(f.tz)?0:1,{seed:1+(k>>>9)%6})}
  const far=a=>edgeDistance(w.a.pts,a.x,a.z);for(let i=0;i<w.a.pts.length;i++){const a=w.a.pts[i],m=f.pts.reduce((s,p)=>[s[0]+p.u/f.pts.length,s[1]+p.v/f.pts.length],[0,0]),c=f.at(...m),l=hyp(c.x-a.x,c.z-a.z),p={x:a.x+(c.x-a.x)*6/l,z:a.z+(c.z-a.z)*6/l};if(far(p)>3&&free(p.x,p.z,3.5))thing('Yew tree',p.x,height(p.x,p.z),p.z,i&3,{seed:1+i%3})}
 }
 function beds(w,f,seed){
  for(let v=f.v0+3,r=0;v<f.v1-5;v+=8.5,r++)for(let u=f.u0+4,c=0;u<f.u1-7;u+=10.5,c++){
   const k=hash(seed+r*41+c*17),corner=[[0,0],[9,0],[9,7],[0,7]].map(([a,b])=>f.at(u+a,v+b));if(corner.some(p=>!inside(w.a.pts,p.x,p.z)||!free(p.x,p.z,1)||index.above(w,p.x,p.z)))continue
   lay(f,v+3.5,u-.2,u+9.2,7.6,.05,.004,0x73894f,1)
   for(let i=0;i<4;i++)lay(f,v+1+i*1.75,u+(i<2&&k%2?3:.2),u+8.8,1.15,.16,.09,tint(0x5e4530,i*4),1)
   const s=f.at(u+1.2,v+1.6);if(k%2&&!(w.a.clear??[]).some(p=>hyp(s.x-p.x,s.z-p.z)<p.r))thing('Garden shed',s.x,height(s.x,s.z),s.z,Math.abs(f.tx)>Math.abs(f.tz)?0:1)
   for(let i=0;i<4;i++)for(let j=(i<2&&k%2?3:0);j<8;j+=2){const p=f.at(u+1.2+j,v+1+i*1.75);thing('Vegetable row',p.x,height(p.x,p.z)+.09,p.z,Math.abs(f.tx)>Math.abs(f.tz)?0:1,{seed:1+(k>>>(i+3))%5})}
  }
 }

 // ---- Hedges and walls, once along every shared edge
 const placed=new Map(),mark=p=>Math.floor(p.x)*65536+Math.floor(p.z),// Only a run going the same way counts, so fences still meet at corners.
  taken=(p,d,own)=>{for(let i=-1;i<2;i++)for(let j=-1;j<2;j++)for(const o of placed.get(mark({x:p.x+i,z:p.z+j}))??[])if(o.own!==own&&Math.abs(o.d.x*d.z-o.d.z*d.x)<.35)return true;return false}
 let owned=0
 function boundary(kind,at,length,seed,{ok=()=>true,trees=0,piece=16.5}={}){
  const own=++owned,n=Math.max(1,Math.ceil(length/1.5)),pts=[];for(let i=0;i<=n;i++){const p=at(length*i/n);pts.push({...p,good:ok(p)})}
  const way=i=>{const a=pts[Math.max(0,i-1)],b=pts[Math.min(n,i+1)],l=hyp(b.x-a.x,b.z-a.z)||1;return {x:(b.x-a.x)/l,z:(b.z-a.z)/l}};pts.forEach((p,i)=>{p.way=way(i);p.good&&=!taken(p,p.way,own)})
  let run=[];const done=()=>{for(let i=0;i+1<run.length;){const part=run.slice(i,i+Math.round(piece/1.5)+1);if(part.length>1)line(kind,part.map(p=>({x:p.x,z:p.z,y:height(p.x,p.z)})),hash(Math.round(seed+i*7+part[0].x*5+part[0].z))%99991);i+=Math.round(piece/1.5)}
   if(trees)for(let i=5;i<run.length-4;i+=9){const k=hash(seed*3+i*53+Math.round(run[i].x));if(k%100<trees*100)thing(['Oak','Beech','Oak','Silver birch'][(k>>>8)%4],run[i].x,height(run[i].x,run[i].z),run[i].z,k&3,{seed:1+(k>>>12)%4})}
   run=[]}
  for(const p of pts){if(p.good){run.push(p);const k=mark(p);if(!placed.has(k))placed.set(k,[]);placed.get(k).push({own,d:p.way})}else done()}
  done()
 }
 for(const w of index.list){
  const kind=w.a.edge??uses[w.a.use]?.edge;if(!boundaries[kind])continue
  w.a.pts.forEach((p,i)=>{const q=w.a.pts[(i+1)%w.a.pts.length],l=hyp(q.x-p.x,q.z-p.z);if(l<1)return
   const gates=(w.a.gates??[]).filter(g=>g.side===i)
   boundary(kind,s=>({x:p.x+(q.x-p.x)*s/l,z:p.z+(q.z-p.z)*s/l,s}),l,hash(w.n*5+i),{trees:farm(w.a)?.32:0,ok:v=>free(v.x,v.z,farm(w.a)?2.1:.12)&&!index.above(w,v.x,v.z)&&!gates.some(g=>Math.abs(g.at-v.s)<(g.wide??4)/2)})})
 }
 // Lanes and main roads have a hedge wherever they run past farmland.
 for(const r of net.roads){
  if(!['Country lane','Main road','Track'].includes(r.w.type))continue
  for(const s of [-1,1]){const o=s*(r.t.half+r.t.band+1)
   const at=v=>{const p=net.along(r,v,o);return {x:p.x,z:p.z,s:v,out:{x:p.x+p.tz*s*3,z:p.z-p.tx*s*3}}}
   boundary('Hedge',at,r.length,r.n*7+s,{trees:.14,ok:v=>{const seen=net.look(v.x,v.z);if(seen.top&&(seen.d<seen.top.r.t.band+.55))return false;const w=index.at(v.out.x,v.out.z);if(!w||!farm(w.a)||uses[w.a.use].edge==='None'&&!w.a.edge)return false
    // Room to see at a junction, and a way in to the field now and then.
    if(r.nodes.some(n=>!n.n.plain&&Math.abs(n.s-v.s)<15)||r.decks.some(([a,b])=>v.s>a-3&&v.s<b+3))return false
    return (v.s+60*s+r.n*37+1e4)%190>5.2}})
  }
 }
}
export const baysOf=id=>layAreas.bays?.get(id)??[]
