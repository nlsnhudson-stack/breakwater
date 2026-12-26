// The railway and the Underground, laid from a few numbers on the map.
//   A way of the type Railway carries two tracks. It may have
//     stations:[{name,x,z,len,half,end?,shed?,stairs?:[{side,at,dir}],bridge?}]
//     trains:{cars,speed,tracks?,from?}
//   A station's `joined` lists the sides (1 left, -1 right of the way it is
//   drawn) where its platform carries straight on into the next line's.
//   and it goes over whatever it is lifted above, like any road.
//   map.tubes [{name,x0,z0,x1,z1,r,deep,speed,trains,stations:[{name,x,z,doors}]}]
//   is a line that runs round a rectangle with rounded corners, below ground.
//   `brand` gives it a sign of its own, and `dips:[{x,z,half,ramp,by}]` take it
//   lower for a way either side of a spot, to pass under a river.
// Trains run on what is worked out here: `railTable` writes it for the engine.
import {along} from './ways.mjs'
import {hash} from './bell-frame.mjs'
import {tint} from './bell-recipes.mjs'
const hyp=Math.hypot,both=fn=>{fn(-1);fn(1)}
export const railTop=.28,gauge=.72,trackAt=2.1,edgeAt=3.56,mainFloor=1.12,tubeFloor=.78
const brick=3,metal=4,pane=5,wood=6,lit=7,lamp=32775,steel=0x9aa2a6,sleeper=0x5d5349,ballast=0x857f76,paving=0xb1aa9d,stone=0xc9c1ae,yellow=0xe2b547,chalk=0xefe9d8,ember=0xffe3ae,dark=0x26382f,red=0x9b5a45
export const buffers=6
// ---- The line above ground
export const isRail=r=>r.t.marks==='rail'
// Where each station of a railway stands along it.
export function haltsOf(r){
 return (r.w.stations??[]).map(k=>{let s=0,best=1e9;for(let v=0;v<=r.length;v+=.5){const p=along(r,v),d=hyp(p.x-k.x,p.z-k.z);if(d<best){best=d;s=v}}
  const len=k.len??88,end=k.end?(s<r.length/2?-1:1):0,a=end<0?0:end>0?r.length-len:s-len/2,b=a+len;return {...k,len,half:k.half??9.5,end,a,b,mid:(a+b)/2}})
}
// A piece of ground beside the line that is square to the map: along the line,
// across it (left is positive) and up.
function frame(r,s,put){
 const o=along(r,s),c=Math.abs(o.tx)>Math.abs(o.tz)?[Math.sign(o.tx),0]:[0,Math.sign(o.tz)],at=(u,v)=>({x:o.x+c[0]*u+c[1]*v,z:o.z+c[1]*u-c[0]*v})
 return {at,y:o.y,c,box:(u0,u1,v0,v1,top,thick,color,mat=0,most=14)=>{const n=Math.max(1,Math.ceil((u1-u0)/most));for(let i=0;i<n;i++){const p=at(u0+(u1-u0)*i/n,v0),q=at(u0+(u1-u0)*(i+1)/n,v1);put((p.x+q.x)/2,top-thick/2,(p.z+q.z)/2,[Math.abs(p.x-q.x),thick,Math.abs(p.z-q.z)],color,mat,0,0,false)}}}
}
// Which way a thing is turned so that it runs along the line and faces across.
const facing=(c,side)=>{const x=c[1]*side,z=-c[0]*side;return Math.abs(x)>Math.abs(z)?(x>0?1:3):(z>0?0:2)}
const steps=(F,{top,bottom,u,dir,v0,v1,g,color=red})=>{
 const n=Math.max(1,Math.round((top-bottom)/.185)),h=(top-bottom)/n,w=.29,a=Math.min(v0,v1),b=Math.max(v0,v1)
 for(let k=0;k<n-1;k++){const y=top-(k+1)*h,p=u+dir*k*w,q=u+dir*(k+1)*w;F.box(Math.min(p,q),Math.max(p,q),a,b,y-.05,y-.05-g+.3,color,brick);F.box(Math.min(p,q)-.02,Math.max(p,q)+.02,a+.16,b-.16,y,.05,stone)}
 // Walls up both sides, with a coping, a few steps at a time.
 for(let k=0;k<n-1;k+=3){const e=Math.min(n-1,k+3),y=top-k*h+.9,p=u+dir*k*w,q=u+dir*e*w,l=Math.min(p,q),m=Math.max(p,q);for(const v of [a+.08,b-.08]){F.box(l,m,v-.08,v+.08,y,y-g+.3,tint(color,6),brick);F.box(l-.01,m+.01,v-.12,v+.12,y+.08,.08,stone)}}
 return u+dir*(n-1)*w
}
const railing=(F,u0,u1,v0,v1,y,color=dark)=>{
 const flat=Math.abs(u1-u0)>Math.abs(v1-v0),l=flat?u1-u0:v1-v0;if(l<.2)return;const n=Math.max(1,Math.round(l/1.5)),bar=(top,h,w)=>flat?F.box(u0,u1,v0-w/2,v0+w/2,top,h,color,metal):F.box(u0-w/2,u0+w/2,v0,v1,top,h,color,metal)
 bar(y+1.12,.07,.07);bar(y+.62,.04,.04);bar(y+.14,.05,.05);for(let i=0;i<=n;i++){const u=flat?u0+l*i/n:u0,v=flat?v0:v0+l*i/n;F.box(u-.04,u+.04,v-.04,v+.04,y+1.1,1.12,color,metal)}
 if(flat)F.box(u0+.05,u1-.05,v0-.015,v0+.015,y+1.04,.86,0x9fc6cc,pane,6);else F.box(u0-.015,u0+.015,v0+.05,v1-.05,y+1.04,.86,0x9fc6cc,pane)
}
function station(r,h,{put,thing,walks,net}){
 const F=frame(r,h.mid,put),L=h.len/2,y=F.y+railTop+mainFloor,g=o=>{const p=F.at(o[0],o[1]);return net.ground(p.x,p.z)+.11},H=h.half-.12,U=h.end*L,joined=s=>h.joined?.includes(s),gaps=[],put1=(m,u,v,side,own)=>{const p=F.at(u,v);thing(m,p.x,y,p.z,facing(F.c,side),own)}
 const slab=(u0,u1,v0,v1)=>{F.box(u0,u1,v0,v1,y-.1,1.4,0x8f8a80);F.box(u0,u1,v0+.02,v1-.02,y,.1,paving,0,3)}
 both(s=>{const J=joined(s)?h.half+.05:H,[a,b]=s>0?[edgeAt,J]:[-J,-edgeAt];slab(-L,L,a,b);const e=s*(edgeAt+.17),l=s*(edgeAt+.75),l0=h.end<0?-L+5:-L,l1=h.end>0?L-5:L;F.box(l0,l1,e-.17,e+.17,y+.012,.05,chalk);F.box(l0,l1,l-.05,l+.05,y+.012,.03,yellow,2)})
 if(h.end)slab(...(h.end<0?[-L,-L+5]:[L-5,L]),-edgeAt,edgeAt)
 // Ways up from the street.
 for(const k of h.stairs??[]){const v=k.side*(h.half+1.4),o=k.side*(h.half+4.6),[v0,v1]=v<o?[v,o]:[o,v],[a0,a1]=[Math.min(k.at,k.at-k.dir*3),Math.max(k.at,k.at-k.dir*3)],w0=k.side>0?H-.02:-h.half-4.6,w1=k.side>0?h.half+4.6:-H+.02,low=g([k.at+k.dir*8,(v0+v1)/2])
  F.box(a0,a1,w0,w1,y-.1,y-.1-low+.3,red,brick);F.box(a0,a1,w0,w1,y,.1,stone);steps(F,{top:y,bottom:low,u:k.at,dir:k.dir,v0,v1,g:low});gaps.push([k.side,a0,a1])
  railing(F,a0,a1,o,o,y);const e=k.dir>0?a0:a1;railing(F,e,e,Math.min(w0,w1),Math.max(w0,w1),y);const f=k.dir>0?a1:a0;railing(F,f,f,k.side>0?H:v1,k.side>0?v0:-H,y)}
 // A footbridge carrying on from the end of the line.
 if(h.bridge){const e=h.end,n=h.bridge,b0=Math.min(U,U+e*n),b1=Math.max(U,U+e*n);F.box(b0,b1,-1.7,1.7,y-.06,.3,0x6b7278,metal);F.box(b0,b1,-1.7,1.7,y,.06,paving,0,4);both(s=>{F.box(b0,b1,s*1.78-.1,s*1.78+.1,y+.05,.75,0x3d5f52,metal);railing(F,b0,b1,s*1.75,s*1.75,y)});const far=F.at(U+e*(n+7),0),low=net.ground(far.x,far.z)+.11
  steps(F,{top:y,bottom:low,u:U+e*n,dir:e,v0:-1.86,v1:1.86,g:low});both(s=>F.box(U+e*(n-.6)-.35,U+e*(n-.6)+.35,s*1.4-.35,s*1.4+.35,y-.36,y-.36-low+.3,0x8f8a80))}
 if(h.front){const u=U+h.end*0,p=F.at(U+h.end*2,0),low=net.ground(p.x,p.z)+.11;steps(F,{top:y,bottom:low,u,dir:h.end,v0:-h.front/2,v1:h.front/2,g:low})}
 // Railings along the backs of the platforms and at their ends.
 both(s=>{if(joined(s))return;let at=-L;for(const [,a,b] of [...gaps.filter(q=>q[0]===s).sort((p,q)=>p[1]-q[1]),[s,L,L]]){railing(F,at,a,s*(H-.12),s*(H-.12),y);at=b}})
 for(const u of [-L,L])if(!h.end||u!==U)both(s=>{const w=joined(s)?h.half:H;railing(F,u,u,s>0?edgeAt+.4:-w,s>0?w:-edgeAt-.4,y)});else if(!h.open){const w=h.bridge?1.7:h.front?h.front/2:0;if(w){railing(F,u,u,-H,-w,y);railing(F,u,u,w,H,y)}else railing(F,u,u,-H,H,y)}
 // What stands on them.
 const back=H-1.1;for(let u=-L+8,i=0;u<L-6;u+=9,i++)both(s=>{const own={title:h.name,w:Math.max(3,h.name.length*.26+.8)},near=gaps.some(q=>q[0]===s&&u>q[1]-3&&u<q[2]+3);if(near)return
  if(i%3===0)put1('Station name',u,s*back,-s,own);else if(i%3===1)put1(h.shed?'Street bench':'Platform shelter',u,s*back,-s,h.shed?undefined:{w:5});else{put1('Litter bin',u,s*back,-s);put1('Platform posters',u+3.6,s*(back+.75),-s,{seed:i+1+(s>0?5:0)})}
  if(!h.shed&&i%2)put1('Avenue lamp',u+4.4,s*back,-s)})
 if(h.end)both(s=>{const p=F.at(U-h.end*buffers,s*trackAt),q=-h.end*F.c[0],w=-h.end*F.c[1];thing('Buffer stop',p.x,F.y+.1,p.z,Math.abs(q)>.5?(q>0?3:1):(w>0?2:0))})
 both(s=>{const p=F.at(-L+4,s*(edgeAt+1.6)),q=F.at(L-4,s*(edgeAt+1.6));walks.push([[p.x,p.z,y-.14],[q.x,q.z,y-.14]])})
}
export function layRail({net,strip,put,solid,poseWord,UNTOUCHED,stations,walks,thing}){
 const heading=p=>Math.atan2(-p.tz,p.tx)
 for(const r of net.roads){if(!isRail(r))continue
  const halts=r.halts??[],s0=halts.some(h=>h.end<0)?buffers:0,s1=r.length-(halts.some(h=>h.end>0)?buffers:0),at=stations(r,0,s0,s1,9)
  both(t=>{const o=t*trackAt
   for(let i=1;i<at.length;i++)both(e=>{const p=along(r,at[i-1],o+e*gauge),q=along(r,at[i],o+e*gauge);strip(p.x,p.y+railTop,p.z,q.x,q.y+railTop,q.z,.075,.16,steel,metal,.03,false)})
   for(let s=s0+.4;s<s1;s+=.78){const p=along(r,s,o);put(p.x,p.y+.04,p.z,[.27,.17,2.5],tint(sleeper,hash(Math.round(s*9)+(t>0?7:0))%14-5),wood,poseWord(heading(p),0,UNTOUCHED),0,false)}
   for(let s=s0+230,i=0;s<s1-60;s+=390,i++){if(halts.some(h=>s>h.a-9&&s<h.b+9))continue;const p=along(r,s,t*(trackAt+2.15));thing('Railway signal',p.x,p.y+.05,p.z,facing([p.tz,-p.tx].map(v=>Math.abs(v)>.7?Math.sign(v):0),t),{seed:i%3})}
  })
  // A post and wire fence where the line runs along the ground.
  const off=r.t.half+r.t.band+.25,ground=s=>!r.decks.some(([a,b])=>s>a-1&&s<b+1)&&!halts.some(h=>s>h.a-4&&s<h.b+1)
  for(let s=2;s+3<r.length;s+=3)if(ground(s)&&ground(s+3))both(t=>{const p=along(r,s,t*off),q=along(r,s+3,t*off),a=net.ground(p.x,p.z)+.1,b=net.ground(q.x,q.z)+.1;put(p.x,a+.5,p.z,[.13,1.4,.13],0x7a6a50,wood,0,0,false);for(const h of [1.12,.8,.45])strip(p.x,a+h,p.z,q.x,b+h,q.z,.03,.03,0x8b9296,metal,0,false);solid((p.x+q.x)/2-.2,(p.x+q.x)/2+.2,(p.z+q.z)/2-.2,(p.z+q.z)/2+.2,(a+b)/2+1.1,1.1,wood)})
  for(const h of halts)station(r,h,{put,thing,walks,net})
 }
}
// ---- Below ground
const half=5,E=30,C=5,hole=[3.75,7.5],shaft=9.4 // tracks from the middle, platform end, ceiling, the way in
export const tubeRail=t=>-(t.deep??9)
// One of the two tracks: a closed string of points, clockwise on the outside.
export function tubePath(t,off,step=2){
 const R=t.r+off,x0=t.x0-off,x1=t.x1+off,z0=t.z0-off,z1=t.z1+off,out=[],n=Math.ceil(R*Math.PI/2/step),arc=(cx,cz,a)=>{for(let i=0;i<=n;i++){const w=a+Math.PI/2*i/n;out.push([cx+R*Math.cos(w),cz+R*Math.sin(w)])}}
 arc(x0+R,z0+R,Math.PI);arc(x1-R,z0+R,-Math.PI/2);arc(x1-R,z1-R,0);arc(x0+R,z1-R,Math.PI/2);out.push([...out[0]]);return out
}
// The same track with its height: finer where the line goes down and up again.
export function tubeLine(t,off,step=2){
 const p=tubePath(t,off,step),R=tubeRail(t),dips=t.dips??[],s=[0];if(!dips.length)return p.map(([x,z])=>[x,R,z]);for(let i=1;i<p.length;i++)s.push(s[i-1]+hyp(p[i][0]-p[i-1][0],p[i][1]-p[i-1][1]))
 const L=s.at(-1),spots=dips.map(d=>{let best=1e9,at=0;for(let i=1;i<p.length;i++){const l=s[i]-s[i-1];if(l<.01)continue;const tx=(p[i][0]-p[i-1][0])/l,tz=(p[i][1]-p[i-1][1])/l,u=Math.max(0,Math.min(l,(d.x-p[i-1][0])*tx+(d.z-p[i-1][1])*tz)),h=hyp(p[i-1][0]+tx*u-d.x,p[i-1][1]+tz*u-d.z);if(h<best){best=h;at=s[i-1]+u}}return {...d,at}})
 const low=v=>{let y=0;for(const d of spots){let a=Math.abs(v-d.at);a=Math.min(a,L-a);const u=Math.max(0,Math.min(1,(d.half+d.ramp-a)/d.ramp));y=Math.max(y,d.by*u*u*(3-2*u))}return R-y},busy=(a,b)=>spots.some(d=>[-L,0,L].some(k=>a<d.at+k+d.half+d.ramp&&b>d.at+k-d.half-d.ramp)),out=[[p[0][0],low(0),p[0][1]]]
 for(let i=1;i<p.length;i++){const l=s[i]-s[i-1];if(l<.01)continue;const at=v=>{const u=(v-s[i-1])/l;return [p[i-1][0]+(p[i][0]-p[i-1][0])*u,low(v),p[i-1][1]+(p[i][1]-p[i-1][1])*u]};if(l>4&&busy(s[i-1],s[i])){const cuts=new Set();for(const d of spots)for(const k of [-L,0,L]){const a=d.at+k-d.half-d.ramp,b=d.at+k+d.half+d.ramp,n=Math.ceil((b-a)/3);for(let j=0;j<=n;j++){const v=a+(b-a)*j/n;if(v>s[i-1]+.5&&v<s[i]-.5)cuts.add(v)}}for(const v of [...cuts].sort((a,b)=>a-b))out.push(at(v))}out.push(at(s[i]))}return out
}
export const tubeStations=t=>t.stations.map(k=>{const flat=Math.min(Math.abs(k.z-t.z0),Math.abs(k.z-t.z1))<Math.min(Math.abs(k.x-t.x0),Math.abs(k.x-t.x1));return {...k,doors:k.doors??[1,-1],flat,at:flat?(u,v)=>[k.x+u,k.z+v]:(u,v)=>[k.x+v,k.z+u]}})
const rect=(k,u0,u1,v0,v1)=>{const [a,b]=k.at(u0,v0),[c,d]=k.at(u1,v1);return {x0:Math.min(a,c),x1:Math.max(a,c),z0:Math.min(b,d),z1:Math.max(b,d)}}
// The openings in the ground, on the grid the ground is cut to.
export const tubeHoles=map=>(map.tubes??[]).flatMap(t=>tubeStations(t).flatMap(k=>k.doors.map(e=>({...rect(k,e*(E-hole[1]),e*E,-hole[0]/2,hole[0]/2),name:k.name}))))
// The paving round each way in: people come from its open end.
export const tubeLandings=map=>(map.tubes??[]).flatMap(t=>tubeStations(t).flatMap(k=>k.doors.map(e=>({...rect(k,e*(E-hole[1]-2.6),e*(E+5),-4.6,4.6),name:k.name}))))
const colours=[0x2d5f8f,0x8f3d35,0x3b7a56,0xb58a2a,0x5d4a86,0x2e7c86]
function under(k,i,R,{box,thing,ground,walks,brand,line='Circle line',stops=[]}){
 const B=(u0,u1,v0,v1,top,thick,color,mat=0,most=10)=>{const n=Math.max(1,Math.ceil((u1-u0)/most));for(let j=0;j<n;j++)box(rect(k,u0+(u1-u0)*j/n,u0+(u1-u0)*(j+1)/n,v0,v1),top,thick,color,mat)},paint=brand?i%2?0x2b2e33:0xf3c011:colours[i%colours.length],P=R+tubeFloor,top=R+C,cream=0xe3dcc8
 const turnOf=(u,v)=>{const [a,b]=k.at(u,v),[c,d]=k.at(0,0),x=a-c,z=b-d;return Math.abs(x)>Math.abs(z)?(x>0?1:3):(z>0?0:2)},obj=(m,u,v,y,turn,own)=>{const [x,z]=k.at(u,v);thing(m,x,y,z,turn,own)}
 B(-E,E,-3.55,3.55,P-.06,1.1,0x6f6d68);B(-E,E,-2.6,2.6,P,.06,0x9d9a92,0,2.5);both(s=>{const e=s*3.3,l=s*2.75;B(-E,E,e-.25,e+.25,P,.06,0xd6d1c2,0,5);B(-E,E,l-.07,l+.07,P+.004,.06,yellow)})
 // Tiled walls: a dark foot, cream, and a band in the colour of the station.
 both(s=>{const w=(a,b,c,m=0)=>B(-E,E,...(s>0?[6.95,7.25]:[-7.25,-6.95]),b,b-a,c,m,3);w(R-.4,R+.95,0x4b5358);w(R+.95,R+1.9,cream);w(R+1.9,R+2.15,paint);w(R+2.15,R+3.1,tint(cream,6));w(R+3.1,R+3.3,paint);w(R+3.3,top,cream)})
 both(s=>{const [a,b]=s>0?[E-.02,E+.3]:[-E-.3,-E+.02];B(a,b,-3.05,3.05,top,top-R+.4,cream);B(a,b,-2.4,2.4,P+2.2,.25,paint);both(q=>B(a,b,...(q>0?[3.05,7.25]:[-7.25,-3.05]),top,top-R-3.4,tint(cream,-8)))})
 const m0=k.doors.includes(-1)?-(E-shaft):-E-.3,m1=k.doors.includes(1)?E-shaft:E+.3;both(s=>B(-E-.3,E+.3,...(s>0?[1.875,7.25]:[-7.25,-1.875]),top+.3,.3,0xcfcabb,0,7));B(m0,m1,-1.875,1.875,top+.3,.3,0xcfcabb,0,7)
 for(let u=-E+3;u<E;u+=6)both(s=>{B(u-.9,u+.9,s*4.1-.12,s*4.1+.12,top-.02,.08,ember,lamp)
  B(u-.06,u+.06,...(s>0?[1.95,6.95]:[-6.95,-1.95]),top,.16,0x7a8288,metal)})
 for(let u=-12;u<=12;u+=6){B(u-.28,u+.28,-.28,.28,top,top-P,tint(cream,4));B(u-.32,u+.32,-.32,.32,P+1.2,1.2,paint);if(u%12)both(s=>obj('Street bench',u+2.4,s*.75,P,turnOf(0,s*9)));else obj('Litter bin',u+1.4,0,P,0)}
 obj('Line map',3.7,0,P,turnOf(0,9),{title:k.name,line,stops:stops.join('|'),metro:brand?1:0});obj('Ticket machines',-8.6,0,P,turnOf(0,9),{seed:i+1,metro:brand?1:0})
 for(let u=-24,j=0;u<=24;u+=8,j++)both(s=>j%2?obj('Station roundel',u,s*6.88,R+2.62,turnOf(0,-s*9),{title:k.name,metro:brand?1:0}):obj('Platform posters',u,s*6.9,R+.55,turnOf(0,-s*9),{seed:j+i*3+(s>0?4:1)}))
 // The way up: a tiled shaft and one long flight.
 for(const e of k.doors){
  const V=(a,b,...o)=>B(Math.min(e*a,e*b),Math.max(e*a,e*b),...o),[hx,hz]=k.at(e*(E+1),0),g=ground(hx,hz)+.11,n=Math.round((g-P)/.188),h=(g-P)/n,w=.285
  both(s=>V(E-shaft,E+.06,...(s>0?[1.79,1.95]:[-1.95,-1.79]),g-.02,g-.02-top,cream,0,3));V(E-shaft-.15,E-shaft,-1.95,1.95,g-.88,g-.88-top,cream);V(E-shaft,E-hole[1],-1.9,1.9,g-.88,.12,0xcfcabb);V(E-hole[1]-.02,E-hole[1]+.08,-1.875,1.875,g-.03,.98,cream);V(E,E+.12,-1.95,1.95,g-.93,1.4,0x6f6d68)
  for(let j=0;j<n-1;j++){const y=g-(j+1)*h,a=E-j*w,b=a-w,low=y-P<2.3;V(b,a,-1.79,1.79,y,low?y-P:.5,tint(0x8b8a86,(j%2)*5));V(b-.015,b+.04,-1.7,1.7,y+.006,.03,yellow,2);if(y+1<top+.3)both(s=>V(b,a,...(s>0?[1.79,1.9]:[-1.9,-1.79]),y+1,low?y+1-P:1.5,j%6?tint(cream,-4):paint))}
  for(const u of [E-2.2,E-5.4])V(u-.5,u+.5,-1.79,-1.72,g-1.1-(E-u)*.4,.12,ember,lamp);V(E-shaft+.4,E-shaft+1.4,-.1,.1,g-1.0,.1,ember,lamp)
  obj('Underground entrance',e*E,0,g,turnOf(-e*9,0),{len:hole[1],title:k.name,line,metro:brand?1:0});obj('Underground sign',e*(E+.8),3.1,g,turnOf(e*9,0),{metro:brand?1:0})}
 both(s=>{const [a,b]=k.at(-E+3,s*2.2),[c,d]=k.at(E-3,s*2.2);walks.push([[a,b,P-.14],[c,d,P-.14]])})
}
export function layTubes({map,strip,put,solid,poseWord,UNTOUCHED,ground,walks,thing}){
 const box=(q,top,thick,color,mat=0)=>put((q.x0+q.x1)/2,top-thick/2,(q.z0+q.z1)/2,[q.x1-q.x0,thick,q.z1-q.z0],color,mat,0,0,false)
 for(const t of map.tubes??[]){const R0=tubeRail(t),halls=tubeStations(t);halls.forEach((k,i)=>under(k,i,R0,{box,thing,ground,walks,brand:t.brand,line:t.name,stops:t.stations.map(k=>k.name)}))
  for(const off of [half,-half]){const path=tubeLine(t,off);let run=0
   for(let i=1;i<path.length;i++){
    const [ax,ay,az]=path[i-1],[bx,by,bz]=path[i],l=hyp(bx-ax,bz-az);if(l<.01)continue;const R=(ay+by)/2,rise=(by-ay)/l,tx=(bx-ax)/l,tz=(bz-az)/l,flat=Math.abs(rise)<1e-6&&(Math.abs(tz)<1e-6||Math.abs(tx)<1e-6),yaw=Math.atan2(-tz,tx),P=(s,o)=>[ax+tx*s+tz*o,az+tz*s-tx*o]
    const bar=(s0,s1,o0,o1,top,thick,color,mat=0)=>{const p=P(s0,(o0+o1)/2),q=P(s1,(o0+o1)/2),w=Math.abs(o1-o0);if(flat)box({x0:Math.min(p[0],q[0])-Math.abs(tz)*w/2,x1:Math.max(p[0],q[0])+Math.abs(tz)*w/2,z0:Math.min(p[1],q[1])-Math.abs(tx)*w/2,z1:Math.max(p[1],q[1])+Math.abs(tx)*w/2},top,thick,color,mat);else strip(p[0],top+rise*(s0-l/2),p[1],q[0],top+rise*(s1-l/2),q[1],w,thick,color,mat,.12,false)}
    // Tunnel wherever there is no station.
    let spans=[[0,l]];if(flat&&l>20)for(const k of halls){const [cx,cz]=k.at(0,0),s=(cx-ax)*tx+(cz-az)*tz,o=(cx-ax)*tz-(cz-az)*tx;if(Math.abs(o)>half+1)continue;spans=spans.flatMap(([a,b])=>[[a,Math.min(b,s-E)],[Math.max(a,s+E),b]].filter(([a,b])=>b-a>.05))}
    const cut=(a,b,most,fn)=>{const n=Math.max(1,Math.ceil((b-a)/most));for(let j=0;j<n;j++)fn(a+(b-a)*j/n,a+(b-a)*(j+1)/n,j)}
    cut(0,l,12,(a,b)=>{bar(a,b,-2.1,2.1,R-.26,.4,ballast);both(e=>{const p=P(a,e*gauge),q=P(b,e*gauge);strip(p[0],R+rise*(a-l/2),p[1],q[0],R+rise*(b-l/2),q[1],.075,.16,steel,metal,.03,false)});bar(a,b,1.32,1.42,R-.02,.1,0x77706a,metal)})
    for(const [a,b] of spans)cut(a,b,6,(a,b,j)=>{const c=tint(0x6e6a63,((run+j)%2)*6);both(e=>{bar(a,b,e*1.95-.15+e*.15,e*1.95+.15+e*.15,R+3.5,3.95,c);bar(a,b,e*1.9-.03,e*1.9+.03,R+1.9,.09,0x22282b,metal);bar(a,b,e*1.9-.03,e*1.9+.03,R+1.65,.07,0x3b4247,metal)});bar(a,b,-2.25,2.25,R+3.8,.3,c)})
    if(!flat){run+=l;const [cx,cz]=P(l/2,0);solid(cx-1.7,cx+1.7,cz-1.7,cz+1.7,R-.26,.4,0);both(e=>{const n=Math.max(1,Math.round(l/.9));for(let j=0;j<n;j++){const [x,z]=P(l*(j+.5)/n,e*2.1);solid(x-.4,x+.4,z-.4,z+.4,R+3.5,3.9,0)}})}
    for(let s=(flat?.4:l*.25);s<l;s+=flat?.78:l/2){const [x,z]=P(s,0);put(x,R-.23,z,[.27,.16,2.5],tint(0x59544d,hash(Math.round(x*7+z*3))%8),wood,poseWord(yaw,0,UNTOUCHED),0,false)}
    const glow=(s,m)=>{const [x,z]=P(s,0);put(x,R+3.44,z,[1.2,.09,.2],ember,m,poseWord(yaw,0,UNTOUCHED),0,false)};if(flat&&l>6)for(const [a,b] of spans)for(let s=a+6,j=0;s<b;s+=15,j++)glow(s,j%2?lamp:lit);else if(i%7===3)glow(l/2,lamp)
   }}}
}
// ---- What the trains run on
function evenly(pts,step=3){
 const d=[0];for(let i=1;i<pts.length;i++)d.push(d[i-1]+hyp(...pts[i].map((v,k)=>v-pts[i-1][k])));const length=d.at(-1),n=Math.ceil(length/step),out=[];let k=1
 for(let i=0;i<=n;i++){const s=length*i/n;while(k<d.length-1&&d[k]<s)k++;const t=(s-d[k-1])/(d[k]-d[k-1]||1);out.push(pts[k-1].map((v,c)=>v+(pts[k][c]-v)*t))}return {pts:out,length}
}
const nearest=(line,x,z)=>{let best=1e9,s=0;const n=line.pts.length-1;line.pts.forEach((p,i)=>{const d=hyp(p[0]-x,p[2]-z);if(d<best){best=d;s=line.length*i/n}});return s}
export function railLines(map,net){
 const lines=[]
 for(const r of net.roads){if(!isRail(r)||!r.w.trains)continue
  const halts=r.halts??[],s0=halts.some(h=>h.end<0)?buffers+.4:r.w.trains.from??0,s1=r.length-(halts.some(h=>h.end>0)?buffers+.4:0)
  for(const t of r.w.trains.tracks??[-1,1]){const pts=[];const n=Math.ceil((s1-s0)/1.5);for(let i=0;i<=n;i++){const p=along(r,s0+(s1-s0)*i/n,t*trackAt);pts.push([p.x,p.y+railTop,p.z])}
   const l=evenly(pts),stops=halts.map(h=>{const p=along(r,h.end?(h.end<0?h.a+44.5:h.b-44.5):h.mid,t*trackAt);return {s:nearest(l,p.x,p.z),side:-t,name:h.name}}).sort((a,b)=>a.s-b.s)
   lines.push({...l,closed:0,stops,trains:[{kind:0,cars:r.w.trains.cars??4,start:t<0?stops[0].s+36:stops.at(-1).s+36,speed:r.w.trains.speed??30}]})}}
 for(const t of map.tubes??[])for(const off of [half,-half]){
  let p=tubeLine(t,off,1.5);if(off<0)p.reverse();const l=evenly(p),stops=t.stations.map(k=>({s:nearest(l,k.x,k.z),side:1,name:k.name})).sort((a,b)=>a.s-b.s),n=t.trains??2
  lines.push({...l,closed:1,stops,trains:Array.from({length:n},(_,i)=>({kind:t.brand?2:1,cars:3,start:l.length*(i+.3+(off<0?.25:0))/n,speed:t.speed??17}))})}
 return lines
}
export function checkRails(map){
 const bad=t=>{throw Error('This map cannot be used: '+t)},num=v=>Number.isFinite(v)&&Math.abs(v)<5000,name=v=>typeof v==='string'&&v&&v.length<24
 for(const w of map.ways??[])if(w.stations){if(w.type!=='Railway')bad('only a railway has stations');for(const k of w.stations)if(!name(k.name)||!num(k.x)||!num(k.z)||k.len!==undefined&&!(k.len>=78&&k.len<=200))bad('a station is damaged')}
 for(const t of map.tubes??[]){if(![t.x0,t.z0,t.x1,t.z1].every(num)||!(t.r>=40)||t.x1-t.x0<2*t.r+20||t.z1-t.z0<2*t.r+20||!(t.stations?.length))bad('an Underground line is damaged')
  for(const d of t.dips??[])if(![d.x,d.z].every(num)||!(d.half>=0&&d.half<400)||!(d.ramp>=40&&d.ramp<400)||!(d.by>0&&d.by<=20))bad('a dip on an Underground line is damaged')
  for(const k of t.stations){if(!name(k.name))bad('an Underground station has no name');const on=[[k.z,t.z0,k.x,t.x0,t.x1],[k.z,t.z1,k.x,t.x0,t.x1],[k.x,t.x0,k.z,t.z0,t.z1],[k.x,t.x1,k.z,t.z0,t.z1]].some(([v,line,u,a,b])=>Math.abs(v-line)<.01&&u>a+t.r+E+4&&u<b-t.r-E-4);if(!on)bad(k.name+' is not on a straight part of its line')
   const {flat}=tubeStations({...t,stations:[k]})[0],[u,v]=flat?[k.x,k.z]:[k.z,k.x];if(Math.abs(u/.75-Math.round(u/.75))>1e-6||Math.abs((v-.375)/.75-Math.round((v-.375)/.75))>1e-6)bad(k.name+' is not on the grid')}}
}
export function railTable(map,net){
 const lines=net?railLines(map,net):[];if(!lines.length)return Buffer.alloc(0)
 const all=k=>lines.reduce((a,l)=>a+l[k].length,0),trains=all('trains'),stops=all('stops'),points=all('pts');if(lines.length>16||trains>24||stops>200)throw Error('This map has too many railway lines, trains or stops')
 const out=Buffer.alloc(16+24*lines.length+12*points+32*stops+20*trains);[lines.length,points,stops,trains].forEach((v,i)=>out.writeUInt32LE(v,4*i));let o=16,p=0,s=0
 for(const l of lines){out.writeUInt32LE(p,o);out.writeUInt32LE(l.pts.length,o+4);out.writeFloatLE(l.length,o+8);out.writeUInt32LE(l.closed,o+12);out.writeUInt32LE(s,o+16);out.writeUInt32LE(l.stops.length,o+20);o+=24;p+=l.pts.length;s+=l.stops.length}
 for(const l of lines)l.pts.forEach((v,i)=>{(l.closed&&i===l.pts.length-1?l.pts[0]:v).forEach((c,k)=>out.writeFloatLE(c,o+4*k));o+=12})
 for(const l of lines)for(const k of l.stops){out.writeFloatLE(k.s,o);out.writeInt32LE(k.side,o+4);out.write(k.name.slice(0,23),o+8,'latin1');o+=32}
 lines.forEach((l,i)=>{for(const t of l.trains){out.writeUInt32LE(i,o);out.writeUInt32LE(t.kind,o+4);out.writeUInt32LE(t.cars,o+8);out.writeFloatLE(t.start,o+12);out.writeFloatLE(t.speed,o+16);o+=20}})
 return out
}
