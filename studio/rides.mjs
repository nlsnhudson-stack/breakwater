// The rides of Hudson Land. Everything here is measured from the middle of a ride:
// x to the right, y up, z towards the front, where people queue. What stands still
// (decks, legs, track, rails) is made of blocks like any other object, so it breaks
// like one. Sloping tubes are drawn smooth by the engine over blocks hidden inside
// them. What moves is only described here; native/park.inc moves it.
import {recipe,hash} from './bell-frame.mjs'
import {tint} from './bell-recipes.mjs'
import {O} from './outdoors.mjs'
const metal=4,wood=6,lamp=32775,plain=0,glass=5
const white=0xf3eedf,red=0xd8322c,gold=0xf0b429,blue=0x2a6fd0,green=0x2f9a5a,pink=0xd8327a,teal=0x1f8f97,navy=0x1d2c4d,steel=0x89969d,ink=0x1b2228,bulb=0xffe04a,deck=0x8a6f4c,concrete=0x9a978e
const gay=[red,gold,blue,green,pink,teal]
const both=fn=>{fn(-1);fn(1)},add=(a,b)=>a.map((v,i)=>v+b[i]),mul=(a,k)=>a.map(v=>v*k),sub=(a,b)=>a.map((v,i)=>v-b[i]),len=a=>Math.hypot(...a),norm=a=>mul(a,1/(len(a)||1)),cross=(a,b)=>[a[1]*b[2]-a[2]*b[1],a[2]*b[0]-a[0]*b[2],a[0]*b[1]-a[1]*b[0]],mix=(a,b,t)=>a.map((v,i)=>v+(b[i]-v)*t)

// ---- What stands still ---------------------------------------------------------
class Still{
 constructor(){this.boxes=[];this.rods=[];this.words=[];this.people=[]}
 b(x,y,z,w,h,d,c,mat=wood){this.boxes.push([x,y,z,w,h,d,c,mat])}
 // A tube from a to b. `tag` names the piece of track it holds up, if any.
 rod(a,b,w,c,o={}){this.rods.push({a,b,w,c,...o})}
 text(...a){this.words.push(a)}
 who(pose,x,y,z,turn,o){this.people.push([pose,x,y,z,turn,o])}
}
// The blocks inside a tube: near enough together to hold, thin enough to stay hidden.
export function inside({a,b,w}){
 const s=w*.42,d=sub(b,a),D=Math.max(...d.map(Math.abs)),k=d.findIndex(v=>Math.abs(v)===D),off=Math.max(...d.map((v,i)=>i===k?0:Math.abs(v)))/D,step=Math.min(1.1,off>.001?.8*s/off:1.1),n=Math.max(1,Math.ceil(D/step)),out=[]
 for(let i=0;i<n;i++){const p=mix(a,b,(i+.5)/n),h=[s,s,s];h[k]=D/n+.024;out.push([p,h])}
 return out
}
const show=(f,S)=>{
 for(const [x,y,z,w,h,d,c,mat] of S.boxes)f.b(x,y,-z,w,h,d,c,mat)
 for(const r of S.rods)if(!r.drawn)for(const [p,s] of inside(r))f.b(p[0],p[1]-s[1]/2,-p[2],...s,r.c,metal)
 for(const [t,x,y,z,h,c] of S.words)f.text(t,x,y,-z,h,c,1)
 for(const [pose,x,y,z,turn,o] of S.people)f.who(pose,x,y,-z,turn,o)
}
// ---- The front every ride has: lanes to queue in, a gate on, a gate off, a name ----
export const lane={x0:-6,x1:1,gap:1.5,rows:3,pace:.78}
function front(S,zf,name,c,rows=3){
 const {x0,x1,gap}=lane,z0=zf+.15,rail=(ax,az,bx,bz)=>{const l=Math.hypot(bx-ax,bz-az),n=Math.max(1,Math.round(l/2.2)),X=Math.abs(bx-ax)>.01;for(let i=0;i<=n;i++)S.b(ax+(bx-ax)*i/n,0,az+(bz-az)*i/n,.09,1.02,.09,white,metal);for(const y of [.5,.98])S.b((ax+bx)/2,y,(az+bz)/2,X?l:.06,.07,X?.06:l,c,metal)}
 rail(x0+.75,z0,x1+.75,z0);for(let i=1;i<=rows;i++)i%2?rail(x0-.75,z0+i*gap,i===rows?x1-.75:x1-.75,z0+i*gap):rail(x0+.75,z0+i*gap,x1+.75,z0+i*gap)
 rail(x0-.75,z0,x0-.75,z0+rows*gap);rail(x1+.75,z0,x1+.75,z0+rows*gap)
 both(s=>S.b(3.6+s*.9,0,zf+.6,.1,1.05,1.2,c,metal))
 // The arch over the way in, and the board with the name.
 both(s=>S.b(x1+s*.95,0,z0+rows*gap+.5,.2,2.7,.2,navy,metal));S.b(x1,2.7,z0+rows*gap+.5,2.5,.5,.22,c,metal);S.text('QUEUE HERE',x1,2.84,z0+rows*gap+.615,.2,white)
 const W=Math.max(4.6,name.length*.56+.8);both(s=>S.b(-2.5+s*(W/2-.15),0,zf+.02,.22,4.5,.22,navy,metal));S.b(-2.5,4.5,zf+.02,W,1,.24,c,metal);S.b(-2.5,5.5,zf+.02,W+.2,.1,.34,gold,metal);S.text(name,-2.5,4.73,zf+.145,.54,white)
 for(let i=0,n=Math.round(W/.5);i<=n;i++)S.b(-2.5-W/2+i*W/n,5.6,zf+.02,.12,.12,.12,i%2?bulb:0xff8a5a,lamp)
 // The one who works the ride, and the one who counts people on.
 S.b(5.9,0,zf-.6,1.5,.12,1.4,deck);S.b(5.9,.12,zf-.02,1.5,.95,.12,c);both(s=>S.b(5.9+s*.72,.12,zf-.6,.1,2.2,1.3,white));S.b(5.9,2.32,zf-.6,1.8,.14,1.8,c);S.b(5.9,1.07,zf-.1,1.4,.06,.36,steel,metal);for(let i=0;i<4;i++)S.b(5.5+i*.26,1.13,zf-.1,.09,.06,.09,gay[i],lamp)
 S.who('serve',5.9,.12,zf-.62,2,{as:'steward',p:1});S.b(-7.35,0,zf+.1,.3,1.25,.1,c,metal);S.who('guard',-7.4,0,zf+.75,2,{as:'steward',p:1})
}
const slabs=(S,x0,x1,z0,z1,h,c,mat=wood)=>{const nx=Math.max(1,Math.round((x1-x0)/3)),nz=Math.max(1,Math.round((z1-z0)/3));for(let i=0;i<nx;i++)for(let k=0;k<nz;k++)S.b(x0+(i+.5)*(x1-x0)/nx,-.1,z0+(k+.5)*(z1-z0)/nz,(x1-x0)/nx,h+.1,(z1-z0)/nz,tint(c,(i+k)%2*5),mat)}
const round=(S,r,h,c)=>{slabs(S,-r,r,-r*.42,r*.42,h,c);for(const s of [-1,1]){slabs(S,-r*.78,r*.78,s>0?r*.42:-r*.74,s>0?r*.74:-r*.42,h,c);slabs(S,-r*.42,r*.42,s>0?r*.74:-r,s>0?r:-r*.74,h,c)}}

// ---- What moves --------------------------------------------------------------------
// A group is a thing that comes off in one: its shapes, and which frame it rides in.
// Frames: 0 the turning part, 1 the turning part and then `arg` further round, 2 car `arg`.
class Moving{
 constructor(){this.groups=[];this.seats=[]}
 group(frame,arg,o,draw){const g={frame,arg,car:-1,needs:-1,...o,shapes:[]};const f={b:(x,y,z,w,h,d,c,mat=wood)=>g.shapes.push({kind:0,a:[x,y+h/2,z],b:[w/2,h/2,d/2],w:0,d:0,c,mat}),rod:(a,b,w,c,mat=metal,d=w)=>g.shapes.push({kind:1,a,b,w,d,c,mat})};draw(f);this.groups.push(g);return this.groups.length-1}
 seat(x,y,z,face=0,pose=0){this.seats.push([x,y,z,face,pose])} // the same in every car
}
// A bench that looks along `face` (0 is +x, 1 is -x, 2 is +z, 3 is -z).
const ways=[[1,0],[-1,0],[0,1],[0,-1]]
const chair=(f,x,y,z,face,c)=>{const [a,b]=ways[face];f.b(x,y-.08,z,.46,.1,.46,c);f.b(x-a*.24,y,z-b*.24,b?.46:.09,.72,b?.09:.46,c)}

// ---- The coaster ------------------------------------------------------------------
// The track is laid a length at a time from the station, each from where the last one
// ended: [metres along, turn in degrees (left is +), height at its end]. 'loop' goes right
// over and comes down beside itself, 'screw' rolls once round as it goes along. The last
// two straights are stretched to bring it back to where it began.
const layout_=[[31,0,.24],[90,0,48],[12,0,48.4],[36,180,46],[62,0,3],[5,0,3],['loop',16,7.4,-5],[5,0,3],[47,0,16],[46,0,4],[16,0,5],[58,-180,15],[34,0,3.2],[4,0,3.2],['loop',12.5,6.4,5],[4,0,3.2],['screw',40,3.3,1],['screw',40,3.3,1],[6,0,3.2],[32,0,11],[32,0,3],[54,180,9],[30,0,2.6],[30,0,9.5],[30,0,2.4],[26,0,7],[26,0,2.4],['x'],[34,90,3],['z'],[34,90,2.2],[20,0,.24],['x']]
const smooth=(list,n)=>{for(let k=0;k<n;k++){const old=list.map(p=>p.slice());for(let i=0;i<list.length;i++){const a=old.at(i-1),b=old[i],c=old[(i+1)%list.length];list[i]=b.map((v,j)=>v*.5+(a[j]+c[j])*.25)}}return list}
export const stride=.5,cellLong=1.2
const ease=u=>u*u*(3-2*u)
// Where it goes, every quarter of a metre: x, y, z, then the way up it asks for (nothing on plain track).
function course(ex,ez,ey){
 const out=[];let x=-14,y=.24,z=0,h=0,nth=0;const put=(u=[0,0,0])=>out.push([x,y,z,...u])
 for(const e of layout_){
  if(e[0]==='loop'){const [,R,r,shift]=e,n=Math.round(Math.PI*(R+r)/.25),x0=x,y0=y,z0=z,c=Math.cos(h),s=Math.sin(h);let f=0,up=0,total=0;const rad=a=>r+(R-r)*((1+Math.cos(a))/2)**1.5,w=[];for(let i=0;i<4*n;i++)total+=rad(i/4/n*2*Math.PI)
   for(let i=1;i<=4*n;i++){const a=i/4/n*2*Math.PI,d=rad(a)*2*Math.PI/4/n;f+=Math.cos(a)*d;up+=Math.sin(a)*d;if(i%4)continue;const q=ease(i/4/n)*shift;x=x0+c*f+s*q;z=z0-s*f+c*q;y=y0+up;put([-Math.sin(a)*c,Math.cos(a),Math.sin(a)*s])}y=y0;continue}
  if(e[0]==='screw'){const [,L,R,way]=e,n=Math.round(L/.25),x0=x,y0=y,z0=z,c=Math.cos(h),s=Math.sin(h);for(let i=1;i<=n;i++){const u=i/n,a=way*2*Math.PI*(u-.55*Math.sin(2*Math.PI*u)/(2*Math.PI)),q=R*Math.sin(a);x=x0+c*L*u+s*q;z=z0-s*L*u+c*q;y=y0+R*(1-Math.cos(a));put([-Math.sin(a)*s,Math.cos(a),-Math.sin(a)*c])}y=y0;z=z0-s*L;x=x0+c*L;continue}
  const [L,turn,to]=e[0]==='x'?[nth++?ey:ex,0,y]:e[0]==='z'?[ez,0,y]:e,n=Math.max(1,Math.round(L/.25)),y0=y,h0=h;for(let i=1;i<=n;i++){const u=i/n;h=h0+turn*Math.PI/180*ease((i-.5)/n);x+=Math.cos(h)*L/n;z-=Math.sin(h)*L/n;y=y0+(to-y0)*ease(u);put()}h=h0+turn*Math.PI/180
 }
 return {out,x,z}
}
let laid=null
// Points every half metre: where, which way up, and how fast a train is there.
export function track(){
 if(laid)return laid
 // How far back along the far side it turns for home, then the two straights that close it.
 const back=66,a=course(back,20,40),ez=20-a.z,home=40+(-14-a.x);if(ez<4||home<34)throw Error('The coaster does not meet its station: '+home+', '+ez)
 const fine=course(back,ez,home).out
 const again=(list,step)=>{const L=list.reduce((s,p,i)=>s+len(sub(list[(i+1)%list.length].slice(0,3),p.slice(0,3))),0),n=Math.round(L/step),out=[];let i=0,at=0;for(let k=0;k<n;k++){const want=k*L/n;for(;;){const l=len(sub(list[(i+1)%list.length].slice(0,3),list[i%list.length].slice(0,3)));if(at+l>=want||i>list.length){out.push(mix(list[i%list.length],list[(i+1)%list.length],(want-at)/(l||1)));break}at+=l;i++}}return {out,L,step:L/n}}
 const r=again(smooth(again(fine,stride).out,10),stride),out=r.out,n=out.length,at=i=>out[(i%n+n)%n],h=r.step,pos=i=>at(i).slice(0,3)
 const top=Math.max(...out.map(p=>p[1])),peak=out.findIndex(p=>p[1]===top);const speed=Array(n).fill(4.8);let v=4.8
 for(let k=0;k<n;k++){const i=(peak+k)%n;const slope=(at(i+1)[1]-at(i-1)[1])/2/h;if(k>8&&i>peak||i<peak&&k>n-peak&&0)v=Math.sqrt(Math.max(4,v*v+2*h*(-9.8*slope-.045-.00042*v*v)));speed[i]=i<=peak?4.8:v}
 // Lean into the turns by the speed there. Where it goes over, the track says which way is up.
 const lean=[];for(let i=0;i<n;i++){const a=sub(pos(i),pos(i-3)),b=sub(pos(i+3),pos(i)),turn=Math.atan2(a[0]*b[2]-a[2]*b[0],a[0]*b[0]+a[2]*b[2])/(3*h),own=len(at(i).slice(3));lean.push([own>.3?0:Math.max(-1.15,Math.min(1.15,Math.atan(speed[i]**2*turn/9.8)*.86))])}
 smooth(lean,60);const near=i=>at(i)[1]<1.1&&at(i)[0]>-36&&at(i)[0]<26&&Math.abs(at(i)[2])<1
 const dir=i=>norm(sub(pos(i+1),pos(i-1))),ups=out.map((p,i)=>{const d=dir(i),own=p.slice(3),w=Math.min(1,len(own)),side=w>.5?norm(cross(d,own)):norm(cross(d,[0,1,0])),up=cross(side,d),l=near(i)||w>.5?0:lean[i][0];return norm(add(mul(up,Math.cos(l)),mul(side,Math.sin(l))))})
 smooth(ups,8);const pts=out.map((p,i)=>{const d=dir(i),u=ups[i];return {p:pos(i),up:norm(sub(u,mul(d,u[0]*d[0]+u[1]*d[1]+u[2]*d[2]))),dir:d,v:speed[i]}})
 return laid={pts,length:r.L,step:h,top:peak}
}
// How near the middle of the track comes to a line from a to b, leaving out the part it is fixed to.
const room=(a,b,own)=>{const {pts}=track();let best=1e9;const d=sub(b,a),l2=d[0]**2+d[1]**2+d[2]**2||1;for(const q of pts){if(len(sub(q.p,own))<1.9)continue;const c=add(q.p,mul(q.up,.9)),w=sub(c,a),t=Math.max(0,Math.min(1,(w[0]*d[0]+w[1]*d[1]+w[2]*d[2])/l2));best=Math.min(best,len(sub(c,add(a,mul(d,t)))))}return best}
export const pieces=()=>Math.round(track().length/9.6)
// Piece i of the coaster: its stretch of track, and the legs that hold it.
export const pieceAt=i=>{const {pts}=track(),n=pieces(),m=pts[Math.round((i+.5)*pts.length/n)%pts.length].p;return [Math.round(m[0]*4)/4,0,Math.round(m[2]*4)/4]}
const railing=0xd8322c,spine=0x1f4f9c
function coasterPiece(i){
 const S=new Still(),{pts}=track(),N=pts.length,n=pieces(),O=pieceAt(i),a=Math.round(i*N/n),b=Math.round((i+1)*N/n),cells=Math.round((b-a)*track().step/cellLong),at=k=>{const u=a+(b-a)*k/cells,j=Math.floor(u),t=u-j,p=pts[j%N],q=pts[(j+1)%N];return {p:sub(mix(p.p,q.p,t),O),up:norm(mix(p.up,q.up,t)),dir:norm(mix(p.dir,q.dir,t)),s:u*track().step}}
 for(let k=0;k<cells;k++){const p=at(k),q=at(k+1),c=at(k+.5),r=v=>cross(v.dir,v.up),tie=S.rods.length;S.rod(p.p,q.p,.46,spine,{s:c.s,long:1})
  for(const e of [-1,1]){const on=v=>add(add(v.p,mul(r(v),e*.52)),mul(v.up,.36));S.rod(on(p),on(q),.15,railing,{drawn:true,with:tie});S.rod(add(c.p,mul(c.up,.05)),on(c),.11,spine,{drawn:true,with:tie})}}
 const m=at(Math.floor(cells/2)+.5),[x,y,z]=m.p,side=norm(Math.hypot(m.dir[0],m.dir[2])>.3?[-m.dir[2],0,m.dir[0]]:cross(m.dir,m.up)),foot=(x,z,w=1.1)=>S.b(x,-.3,z,w,.5,w,concrete,plain)
 if(y<1.1){S.b(x,-.3,z,.7,y+.2,.7,concrete,plain)}
 else{
  // Whatever stands clear of every other stretch: a frame, a post, or a post to one side with an arm.
  const T=m.p,w=1.2+y*.13,on=p=>add(p,O),legs=[],flat=m.up[1]>.55;if(flat&&y>=7)legs.push([[add([x,.15,z],mul(side,w)),T],[add([x,.15,z],mul(side,-w)),T]]);if(flat)legs.push([[[x,.15,z],T]])
  for(const k of [3.4,5,7,9])for(const e of [1,-1]){const F=add([x,0,z],mul(side,k*e)),h=Math.max(1.2,Math.min(y+(m.up[1]<-.2?1.2:-.6),y+1.5));legs.push([[[F[0],.15,F[2]],[F[0],h,F[2]]],[[F[0],h-.1,F[2]],T]])}
  const free=L=>Math.min(...L.map(([a,b])=>room(on(a),on(b),on(T)))),best=legs.find(L=>free(L)>2.3)??legs.map(L=>[free(L),L]).sort((a,b)=>b[0]-a[0])[0][1]
  for(const [a,b] of best){S.rod(a,b,y<7?.42:.5,white);if(a[1]<.5)foot(a[0],a[2])}
  if(flat&&best===legs[0]&&y>=7){const [[A],[B]]=best;for(let h=.3;h<.85;h+=y>15?.22:.3)if(room(on(mix(A,T,h)),on(mix(B,T,h)),on(T))>2.2)S.rod(mix(A,T,h),mix(B,T,h),.26,white)}
 }
 // The chain up the first hill, with steps beside it.
 const c0=at(0),up=c0.dir[1];if(up>.2&&i<14)for(let k=0;k<cells*2;k++){const v=at(k/2+.25),p=add(v.p,mul(cross(v.dir,v.up),1.15));S.b(p[0],p[1]-.02,p[2],.5,.07,.62,steel,metal)}
 return S
}
function station(){
 const S=new Still();slabs(S,-17,11,1.05,6,.36,0xa98a5f);S.b(-3,.36,1.12,28,.02,.16,gold)
 for(let x=-16;x<=10.1;x+=6.5)for(const z of [1.5,5.6]){S.b(x,.36,z,.24,4.1,.24,navy,metal)}for(let x=-16;x<=10.1;x+=6.5)S.b(x,-.1,-2.4,.3,4.56,.3,navy,metal)
 for(let i=0;i<5;i++)for(let k=0;k<9;k++)S.b(-17.4+(k+.5)*29/9,4.46+.28*Math.min(i,4-i)+.0,-2.9+i*2.2+1.1-.1,29/9,.3,2.24,k%2?red:white);S.b(-3,5.2,6.35,14,1.5,.24,navy,metal);S.text('HUDSON COMET',-3,5.5,6.475,.9,bulb);for(let i=0;i<29;i++)S.b(-10+i*.5,6.7,6.35,.13,.13,.13,i%2?bulb:0xff8a5a,lamp)
 // Gates at the edge, and the ones who check the bars.
 for(let i=0;i<8;i++)S.b(7.83-i*2.78,.36,1.75,.06,.9,.9,i%2?blue:gold,metal);S.who('guard',8.6,.36,2.2,1,{as:'steward',p:1});S.who('clip',-15.6,.36,2.4,2,{as:'steward',p:1})
 front(S,6,'COMET',blue,9);return S
}
const coasterCar=()=>{
 const M=new Moving();for(let i=0;i<8;i++){const c=i<4?red:gold,lead=i%4===0;M.group(2,i,{car:i,hull:[[0,.95,0],[1.24,.5,.62]]},f=>{
  f.b(0,.5,0,2.44,.14,1.16,ink,metal);both(s=>{f.b(0,.6,s*.58,2.36,.48,.08,c,metal);f.b(0,1.06,s*.58,2.36,.05,.1,white,metal)});f.b(1.2,.6,0,.1,.52,1.16,c,metal);f.b(-1.2,.6,0,.1,.66,1.16,c,metal)
  for(const x of [.42,-.72]){both(s=>{f.b(x,.72,s*.28,.48,.1,.48,ink);f.b(x-.26,.78,s*.28,.1,.82,.46,ink);f.b(x-.27,1.58,s*.28,.12,.2,.3,c)});f.b(x+.34,1.06,0,.07,.07,1,bulb,metal)}
  if(lead){f.b(1.42,.56,0,.4,.5,1,c,metal);f.b(1.68,.56,0,.22,.34,.7,white,metal);both(s=>f.b(1.64,.84,s*.36,.12,.12,.14,bulb,lamp))}
  both(s=>both(q=>f.b(q*.8,.28,s*.52,.34,.24,.16,steel,metal)))})}
 for(const x of [.42,-.72])both(s=>M.seat(x,.82,s*.28,0));return M
}
// ---- The wheels ---------------------------------------------------------------------
const hubOf=r=>r+2.5
function wheelStill({r=16,name='HUDSON EYE',c=blue}){
 const S=new Still(),y=hubOf(r),z=1.95,w=r>10?.62:.4,x=r*.46;both(s=>{both(q=>{S.b(q*x,-.3,s*(z+.7),1.6,.62,1.6,concrete,plain);S.rod([q*x,.25,s*(z+.7)],[0,y,s*z],w,white);S.rod([q*x*.52,.25+(y-.25)*.48,s*(z+.36)],[0,.25+(y-.25)*.48,s*(z+.36)],w*.55,white)})});
 S.b(0,y-w*.7,0,w*1.4,w*1.4,z*2+.9,c,metal);slabs(S,-5.4,5.4,-1.6,r>10?5:4,.3,0xa98a5f);front(S,r>10?5:4,name,c,r>10?5:3);return S
}
function wheelMoving({r=16,n=16,c=blue}){
 const M=new Moving(),z=1.45,at=(k,R)=>{const a=k/n*Math.PI*2;return [Math.sin(a)*R,-Math.cos(a)*R]}
 for(let k=0;k<n;k++)M.group(1,k,{},f=>{const A=[0,-r],[bx,by]=at(1,r),[mx,my]=at(.5,r*.995),I=[0,-r*.66],[ix,iy]=at(1,r*.66),w=r>10?.2:.15;both(s=>{f.rod([A[0],A[1],s*z],[mx,my,s*z],w,c);f.rod([mx,my,s*z],[bx,by,s*z],w,c);f.rod([I[0],I[1],s*z],[ix,iy,s*z],w*.7,white);f.rod([0,-.3,s*(z+.2)],[A[0],A[1],s*z],w*.6,white);f.b(mx,my-.1,s*(z+.13),.16,.16,.08,k%2?bulb:0xff5a8a,lamp);f.b(0,-r-.1,s*(z+.13),.16,.16,.08,k%2?0x6ae0ff:bulb,lamp)});f.rod([0,-r,-z],[0,-r,z],w*.8,steel)})
 for(let k=0;k<n;k++){const p=gay[k%6];M.group(2,k,{car:k,needs:k,hull:[[0,-1.15,0],[.95,1.1,.72]]},f=>{f.b(0,-.2,0,.12,.24,1.5,steel,metal);f.b(0,-.34,0,1.9,.12,1.5,tint(p,14),metal);f.b(0,-.24,0,1.1,.1,1,p,metal);f.b(0,-2.16,0,1.84,.12,1.4,p,metal);both(s=>{f.b(0,-2.04,s*.68,1.84,.56,.06,p,metal);f.b(s*.9,-2.04,0,.06,.72,1.4,p,metal);both(q=>f.b(s*.86,-1.5,q*.64,.07,1.2,.07,steel,metal));f.b(s*.6,-1.72,0,.46,.1,1.26,deck)})})}
 both(s=>both(q=>M.seat(s*.58,-1.6,q*.32,s<0?0:1)));return M
}
// ---- The swing ships ------------------------------------------------------------------
const shipHigh=9.4
function shipStill({name='THE GALLEON',c=red}){
 const S=new Still(),y=shipHigh,z=2.1;both(s=>both(q=>{S.b(q*4.6,-.3,s*(z+.5),1.3,.6,1.3,concrete,plain);S.rod([q*4.6,.2,s*(z+.5)],[0,y,s*z],.5,navy);S.rod([q*2.5,.2+(y-.2)*.46,s*(z+.28)],[0,.2+(y-.2)*.46,s*(z+.28)],.3,navy)}));S.b(0,y-.3,0,.6,.6,z*2+.7,gold,metal)
 slabs(S,-5.2,5.2,1.6,4.6,.5,0xa98a5f);S.b(0,-.1,4.85,10,.3,.5,0xa98a5f);front(S,5.1,name,c);return S
}
function shipMoving({c=red}){
 const M=new Moving(),L=8.2,t=c===red?0x6b3f24:0x2f4b58;both(s=>both(q=>M.group(0,0,{},f=>{f.rod([0,-.1,s*1.25],[q*3.6,-L+1.5,s*1.02],.17,gold);f.b(q*1.9,-L*.44,s*1.15,.2,.2,.1,bulb,lamp)})))
 M.group(0,0,{car:0,needs:-2,hull:[[0,-L+.75,0],[5,1.05,1.1]]},f=>{const up=x=>.032*x*x
  for(let i=-5;i<=5;i++){const y=-L+up(i);f.b(i*.92,y-.22,0,.94,.3,1.3-.05*Math.abs(i),t);both(s=>{f.b(i*.92,y+.0,s*(1.02-.035*Math.abs(i)),.94,.62,.12,tint(t,10));f.b(i*.92,y+.62,s*(1.02-.035*Math.abs(i)),.96,.12,.17,gold);if(i%2)f.b(i*.92,y+.22,s*(1.09-.035*Math.abs(i)),.3,.3,.05,c)});f.b(i*.92,y+.06,0,.94,.06,1.9-.07*Math.abs(i),tint(deck,6))}
  both(q=>{f.b(q*5.1,-L+.72,0,.5,1.5,.7,t);f.b(q*5.4,-L+1.9,0,.5,.6,.5,gold);f.b(q*5.7,-L+2.3,0,.5,.3,.34,gold)});f.b(0,-L+.1,0,.24,3,.24,0x8a6b47);f.b(0,-L+2.9,0,1.5,.9,.05,c)
  for(const x of [1.15,2.07,2.99,3.91])both(q=>{const y=-L+.14+up(x/.92);f.b(q*x,y+.3,0,.42,.1,1.8,c);f.b(q*(x+.24),y+.36,0,.08,.66,1.8,c);f.b(q*(x-.36),y+.86,0,.06,.06,1.8,steel,metal)})})
 for(const x of [1.15,2.07,2.99,3.91])both(q=>{for(const z of [-.6,0,.6])M.seat(q*x,-L+.56+.032*(x/.92)**2,z,q>0?1:0)});return M
}
// ---- Round and round --------------------------------------------------------------------
function gallopersStill(){const S=new Still();round(S,7.4,.24,0x9c2f36);S.b(0,.24,0,1.9,4.6,1.9,white);for(let i=0;i<4;i++)S.b(0,.5+i*1.1,0,2,.5,2,gay[i]);S.b(0,4.84,0,.7,1.1,.7,gold,metal);front(S,7.4,'GALLOPERS',pink);return S}
function gallopersMoving(){
 const M=new Moving(),n=12,a=Math.PI/n,R=6.4,T=Math.tan(a);for(let k=0;k<n;k++)M.group(1,k,{},f=>{
  const c=k%2?white:red;for(const [r0,r1] of [[1.5,3.2],[3.2,4.8],[4.8,R]])f.b((r0+r1)/2,.3,0,r1-r0,.12,2*r1*T-.01,tint(0xb98d58,(k%2)*6));
  for(const [r0,r1] of [[1,2.8],[2.8,4.6],[4.6,R+.1]])f.b((r0+r1)/2,5.45-.27*(r0+r1)/2,0,r1-r0+.05,.14,2*r1*T+.03,c);f.b(R+.1,3.35,0,.14,.72,2*(R+.1)*T,k%2?gold:pink);both(s=>f.b(R+.2,3.6,s*.85,.1,.2,.2,bulb,lamp));f.b(R+.2,3.45,0,.08,.5,.6,0xbfd6e0,glass);f.b(2.1,.42,0,.05,3.4,2*2.1*T,k%2?0xbfd6e0:gold,glass)})
 for(let k=0;k<24;k++){const c=[white,0x5b3a24,ink,0xb98d58,0xd9cdb8,0x7c4a2a][k%6],s=gay[(k+2)%6];M.group(2,k,{car:k,needs:k>>1,hull:[[0,1.35,0],[.8,.6,.3]]},f=>{
  f.rod([0,.1,0],[0,3.2,0],.07,gold);f.b(0,1,0,1.16,.5,.4,c);f.b(-.5,1.06,0,.3,.5,.42,tint(c,6));f.rod([.46,1.35,0],[.84,1.92,0],.26,c,wood,.2);f.b(.98,1.84,0,.44,.2,.18,c);f.b(.84,2.04,0,.08,.14,.16,c);f.rod([.36,1.5,0],[.68,2.08,0],.1,gold,wood,.07)
  both(q=>{f.rod([.44,1.06,q*.14],[.78,.72,q*.14],.12,c,wood);f.rod([.78,.72,q*.14],[.6,.5,q*.14],.1,c,wood);f.rod([-.52,1.1,q*.14],[-.78,.72,q*.14],.13,c,wood);f.rod([-.78,.72,q*.14],[-.98,.5,q*.14],.1,c,wood)});f.rod([-.64,1.48,0],[-.94,1,0],.1,gold,wood)
  f.b(-.02,1.46,0,.56,.1,.44,s);f.b(-.28,1.52,0,.08,.14,.36,gold)})}
 M.seat(-.02,1.55,0,0,1);return M
}
const mast=9
function chairsStill(){const S=new Still();round(S,6.2,.22,teal);S.b(0,.22,0,1.7,mast-.6,1.7,white,metal);for(let i=0;i<7;i++)S.b(0,.6+i*1.15,0,1.8,.4,1.8,gay[i%6],metal);S.b(0,.22,0,3.2,.5,3.2,gold);front(S,9.6,'CLOUD SWINGER',teal);return S}
function chairsMoving(){
 const M=new Moving(),n=12,T=Math.tan(Math.PI/n),R=5.6;for(let k=0;k<n;k++)M.group(1,k,{},f=>{const c=k%2?white:teal;for(const [r0,r1] of [[.6,2.6],[2.6,4.4],[4.4,R]])f.b((r0+r1)/2,1.25-.17*(r0+r1)/2,0,r1-r0+.05,.16,2*r1*T+.03,c,metal);f.b(R,-.45,0,.16,.8,2*R*T,k%2?gold:teal);both(s=>f.b(R+.1,-.15,s*.7,.1,.2,.2,bulb,lamp));f.rod([.8,-.3,0],[R-.1,.15,0],.12,steel);f.b(2.2,.6,0,.1,.3,.3,bulb,lamp)})
 for(let k=0;k<24;k++)M.group(2,k,{car:k,needs:k>>1,hull:[[0,.35,0],[.32,.5,.32]]},f=>{both(s=>{f.rod([-.16,.52,s*.25],[-.02,5,s*.12],.035,steel);f.rod([.2,.1,s*.25],[-.04,1.6,s*.21],.03,steel)});f.b(0,-.06,0,.46,.09,.5,gay[k%6]);f.b(-.23,0,0,.07,.56,.5,gay[k%6]);f.b(.24,.3,0,.05,.05,.52,gold,metal);both(s=>f.b(0,.24,s*.26,.44,.05,.05,steel,metal))})
 M.seat(0,.06,0,0);return M
}
export const towerHigh=31
function towerStill(){
 const S=new Still(),H=towerHigh,r=.8;S.b(0,-.3,0,4,.6,4,concrete,plain);for(let y=.3;y<H-.01;y+=2.2){const h=Math.min(2.2,H-y),c=Math.round(y/2.2)%2?red:white;both(s=>both(q=>S.b(s*r,y,q*r,.24,h+.002,.24,c,metal)));both(s=>{S.b(0,y+h-.16,s*r,2*r,.16,.14,c,metal);S.b(s*r,y+h-.16,0,.14,.16,2*r,c,metal)});both(s=>S.rod([-r,y,s*r],[r,y+h,s*r],.13,steel))}
 S.b(0,H,0,2.6,.5,2.6,gold,metal);S.b(0,H+.5,0,1.4,1.6,1.4,red);S.text('SKY DROP',0,H+1,.72,.16,white);both(s=>both(q=>S.b(s*1.2,H+.5,q*1.2,.2,.24,.2,0xff3b2a,lamp)));slabs(S,-4.4,4.4,1.9,5,.28,0xa98a5f);slabs(S,-4.4,4.4,-4,-1.9,.28,0xa98a5f);both(s=>slabs(S,s<0?-4.4:1.9,s<0?-1.9:4.4,-1.9,1.9,.28,0xa98a5f));front(S,5,'SKY DROP',red,5);return S
}
function towerMoving(){
 const M=new Moving();M.group(0,0,{car:0,hull:[[0,1,0],[1.9,1,1.9]]},f=>{both(s=>{f.b(s*1.2,.3,0,.34,1.5,2.7,gold,metal);f.b(0,.3,s*1.2,2.1,1.5,.34,gold,metal);f.b(s*1.2,1.8,0,.4,.14,2.8,navy,metal);f.b(0,1.8,s*1.2,2.8,.14,.4,navy,metal);for(const q of [-.8,0,.8]){f.b(s*1.62,.34,q,.5,.12,.5,ink);f.b(s*1.42,.46,q,.1,.9,.5,red);f.b(q,.34,s*1.62,.5,.12,.5,ink);f.b(q,.46,s*1.42,.5,.9,.1,red);f.b(s*1.2,1.94,q,.14,.14,.14,bulb,lamp);f.b(q,1.94,s*1.2,.14,.14,.14,bulb,lamp)}})})
 both(s=>{for(const q of [-.8,0,.8]){M.seat(s*1.64,.46,q,s>0?0:1,2);M.seat(q,.46,s*1.64,s>0?2:3,2)}});return M
}
function waltzerStill(){const S=new Still();round(S,7.8,.2,0x3a2a5c);S.b(0,.2,0,1.6,1.1,1.6,gold);for(let k=0;k<8;k++){const a=(k+.5)/8*Math.PI*2;S.b(Math.sin(a)*7.3,.2,Math.cos(a)*7.3,.24,4.2,.24,k%2?gold:pink,metal)}
 for(let i=0;i<5;i++){const r=7.9-i*1.6;S.b(0,4.4+i*.34,0,2*r,.34,1.28*r,i%2?white:0x5b3fa0);S.b(0,4.4+i*.34,0,1.28*r,.34,2*r,i%2?white:0x5b3fa0)}for(let i=0;i<24;i++){const a=i/24*Math.PI*2;S.b(Math.sin(a)*7.2,4.22,Math.cos(a)*7.2,.16,.16,.16,i%2?bulb:0xff5a8a,lamp)}front(S,7.9,'WALTZER',0x5b3fa0);return S}
function waltzerMoving(){const M=new Moving(),n=8,T=Math.tan(Math.PI/n);for(let k=0;k<n;k++)M.group(1,k,{},f=>{for(const [r0,r1] of [[1,2.8],[2.8,4.6],[4.6,6.3]])f.b((r0+r1)/2,.24,0,r1-r0,.1,2*r1*T-.02,k%2?0x6c4fb4:gold)})
 for(let k=0;k<n;k++){const c=gay[k%6];M.group(2,k,{car:k,needs:k,hull:[[0,.6,0],[.95,.6,.95]]},f=>{f.b(0,.0,0,1.7,.12,1.7,ink,metal);f.b(-.78,.1,0,.16,1.24,1.7,c);f.b(-.9,1.2,0,.1,.3,1.3,gold);both(s=>{f.b(-.1,.1,s*.82,1.3,.84,.14,c);f.b(.5,.1,s*.74,.3,.5,.14,tint(c,12))});f.b(-.46,.12,0,.5,.34,1.46,0x7a2030);f.b(.34,.86,0,.07,.07,1.5,bulb,metal)})}
 for(const z of [-.48,0,.48])M.seat(-.4,.48,z,0);return M}
export const rink=[9.2,5.6]
function dodgemStill(){const S=new Still(),[a,b]=rink;slabs(S,-a-.5,a+.5,-b-.5,b+.5,.2,0x4b5560,metal);both(s=>{S.b(0,.2,s*(b+.35),2*a+1,.34,.3,gold);for(let i=0;i<6;i++)if(s<0||(i!==1&&i!==4))S.b(-a+(i+.5)*a/3,.54,s*(b+.35),a/3-.1,.5,.08,i%2?red:blue,metal);S.b(s*(a+.35),.2,0,.3,.34,2*b+1,gold);S.b(s*(a+.35),.54,0,.08,.5,2*b,red,metal)})
 for(const x of [-a,-a/3,a/3,a])both(s=>S.b(x,.2,s*(b+.35),.26,3.5,.26,navy,metal));for(let i=0;i<6;i++)S.b(-a-.6+(i+.5)*(2*a+1.2)/6,3.5,0,(2*a+1.2)/6,.06,2*b+1,tint(steel,i%2*6),metal);for(let i=0;i<4;i++)for(let k=0;k<6;k++)S.b(-a-.8+(k+.5)*(2*a+1.6)/6,3.7+i*.3,0,(2*a+1.6)/6,.3,(2*b+.6)*(1-i*.2),(i+k)%2?white:blue);for(let i=0;i<24;i++)both(s=>S.b(-a+i*2*a/23,3.56,s*(b+.24),.14,.14,.14,i%2?bulb:0x6ae0ff,lamp));front(S,b+.5,'DODGEMS',blue);return S}
function dodgemMoving(){const M=new Moving();for(let k=0;k<10;k++){const c=gay[k%6];M.group(2,k,{car:k,hull:[[0,.5,0],[.95,.45,.62]]},f=>{f.b(0,.06,0,1.84,.2,1.2,ink);f.b(.5,.24,0,.74,.36,1,c,metal);f.b(.8,.3,0,.2,.2,.7,white,metal);both(s=>f.b(-.2,.24,s*.52,1.3,.34,.1,c,metal));f.b(-.72,.24,0,.3,.56,1.06,c,metal);f.b(-.28,.3,0,.46,.12,.84,0x2c2f36);f.b(-.53,.42,0,.1,.5,.84,0x2c2f36);f.rod([.16,.5,0],[0,.78,0],.05,steel);f.b(-.02,.78,0,.06,.28,.28,ink);f.rod([-.84,.6,0],[-.84,3.46,0],.05,steel);f.b(-.84,3.38,0,.3,.08,.12,gold,metal);both(s=>f.b(.92,.44,s*.3,.06,.14,.16,bulb,lamp))})}
 M.seat(-.24,.44,0,0);return M}

// ---- All of them ---------------------------------------------------------------------------
const Comet=1,Wheel=2,Ship=3,Gallopers=4,Chairs=5,Tower=6,Waltzer=7,Dodgems=8
// zf: how far out the front of the deck is. cars and the numbers the engine turns them by.
const list={
 'Coaster station':{type:Comet,rows:9,name:'Hudson Comet',zf:6,high:.36,still:station,moving:coasterCar,cars:8},
 'Ferris wheel':{type:Wheel,rows:5,name:'Hudson Eye',zf:5,high:.3,still:wheelStill,moving:wheelMoving,hub:o=>hubOf(o.r),r:o=>o.r,cars:o=>o.n},
 'Junior wheel':{type:Wheel,name:'Little Wheel',zf:4,high:.3,still:o=>wheelStill({...o,r:6.6,name:'LITTLE WHEEL',c:green}),moving:()=>wheelMoving({r:6.6,n:8,c:green}),hub:()=>hubOf(6.6),r:()=>6.6,cars:8},
 'Swing ship':{type:Ship,name:'The Galleon',zf:5.1,high:.5,still:shipStill,moving:shipMoving,hub:()=>shipHigh,r:()=>8.2,cars:1},
 'Longship':{type:Ship,name:'The Longship',zf:5.1,high:.5,still:()=>shipStill({name:'LONGSHIP',c:teal}),moving:()=>shipMoving({c:teal}),hub:()=>shipHigh,r:()=>8.2,cars:1},
 Gallopers:{type:Gallopers,name:'Golden Gallopers',zf:7.4,high:.24,still:gallopersStill,moving:gallopersMoving,hub:()=>4.8,r:()=>5.5,cars:24},
 'Chair swing':{type:Chairs,name:'Cloud Swinger',zf:9.6,high:.0,still:chairsStill,moving:chairsMoving,hub:()=>mast-.4,r:()=>5.1,cars:24},
 'Drop tower':{type:Tower,rows:5,name:'Sky Drop',zf:5,high:.28,still:towerStill,moving:towerMoving,hub:()=>towerHigh,r:()=>.8,cars:1},
 Waltzer:{type:Waltzer,name:'Waltzer',zf:7.9,high:.2,still:waltzerStill,moving:waltzerMoving,hub:()=>1,r:()=>4.7,cars:8},
 'Dodgem hall':{type:Dodgems,name:'Dodgems',zf:6.1,high:.2,still:dodgemStill,moving:dodgemMoving,r:()=>rink[0],hub:()=>rink[1],cars:10}
}
export const rideNames=Object.keys(list)
const defaults={'Ferris wheel':{r:16,n:16}}
export const rideOf=(master,own)=>{const d=list[master];if(!d)return null;const o={...defaults[master],...own},v=x=>typeof x==='function'?x(o):x??0;return {...d,still:d.still(o),moving:d.moving(o),hub:v(d.hub),r:v(d.r),cars:v(d.cars)}}
export const pieceName='Coaster track'
export const pieceOf=own=>coasterPiece(own?.n??0)
// Where people stand in the queue, from the gate back to the arch and beyond, then the
// gate on to the deck, the gate off it, and where they come out.
export function ways_({zf,rows=3}){const {x0,x1,gap}=lane,z=i=>zf+.9+gap*i,q=[];for(let i=0;i<rows;i++)q.push(...i%2?[[x1,z(i)],[x0,z(i)]]:[[x0,z(i)],[x1,z(i)]]);q.push([x1,z(rows-1)+4.6]);return {queue:q,on:[x0,zf-.5],off:[3.6,zf-.5],out:[3.6,zf+1.9+rows*gap]}}

// ---- Around the rides ----------------------------------------------------------------------
const gate=recipe('park gate',false,f=>{const S=new Still();both(s=>{S.b(s*9.5,-.1,0,3.4,7.2,3.4,white);S.b(s*9.5,7.1,0,3.8,.4,3.8,gold,metal);for(let i=0;i<5;i++)S.b(s*9.5,7.5+i*.7,0,3.2-i*.62,.72,3.2-i*.62,i%2?white:red);S.b(s*9.5,11,0,.1,1.8,.1,steel,metal);S.b(s*9.5+.5,12,0,1,.6,.05,blue);S.b(s*9.5,2.2,1.72,1.4,2.4,.08,0x9fc6cc,glass);for(let i=0;i<4;i++)S.b(s*9.5,.3+i*1.7,0,3.5,.2,3.5,gay[i],metal)})
 S.b(0,5.2,0,15.8,1.9,.7,navy,metal);S.b(0,7.1,0,15.8,.24,.9,gold,metal);S.b(0,4.98,0,15.8,.22,.9,gold,metal);S.text('HUDSON LAND',0,5.5,.365,1.25,bulb);for(let i=0;i<33;i++)both(s=>S.b(-7.8+i*15.6/32,s>0?7.34:4.84,.36,.15,.15,.15,i%2?bulb:0xff5a8a,lamp))
 // Four ways through, each with somebody who looks at tickets.
 for(const x of [-7.2,-4.5,-1.6,1.6,4.5,7.2])S.b(x,0,0,.5,1.1,1.7,red,metal);for(const x of [-5.85,0,5.85]){S.b(x+(x?0:0),2.9,0,.1,.0+.1,.1,steel,metal)}
 show(f,S);for(const x of [-4.5,-1.6,1.6,4.5])f.who('guard',x+(x<0?.62:-.62),0,-.2,2,{as:'steward',p:1});f.who('clip',-7.9+.9,0,1.9,2,{as:'officer',p:1})})
const kiosk=recipe('park kiosk',false,(f,{seed=1,title='BURGERS'}={})=>{const S=new Still(),c=gay[seed%6],k=gay[(seed+2)%6];S.b(0,-.05,0,5,.15,3.2,concrete,plain);S.b(0,.1,1.4,4.9,1,.16,c);S.b(0,1.1,1.5,5.1,.08,.5,white);both(s=>{S.b(s*2.4,.1,0,.14,2.6,3,white);S.b(s*2.2,1.18,1.45,.12,1.5,.12,k,metal)});S.b(0,.1,-1.45,4.9,2.6,.12,c);for(let i=0;i<5;i++)S.b(-2+i,.1,-1.53,.5,2.5,.05,i%2?white:k);S.b(0,.1,-1.05,4.4,.95,.6,steel,metal);for(let i=0;i<4;i++)S.b(-1.5+i,1.05,-1.05,.5,.35,.4,[red,gold,white,ink][(i+seed)%4],metal);for(let i=0;i<9;i++)S.b(-2.44+i*.61,2.7-.0,1.0,.61,.12,2,i%2?white:c);S.b(0,2.7,-.6,5,.12,2,white);S.b(0,2.82,.9,4.8,.8,.16,navy,metal);S.text(title,0,3,.99,Math.min(.42,4.3/(title.length*.9)),bulb);for(let i=0;i<11;i++)S.b(-2.3+i*.46,3.64,.9,.1,.1,.1,i%2?bulb:0xff8a5a,lamp)
 for(let i=0;i<3;i++)S.b(-1.9+i*.28,1.18,1.5,.14,.26,.14,[red,gold,green][i]);show(f,S);f.who('serve',-.9,.1,-.75,2,{as:'trader',p:1});f.who('cook',.9,.1,.35,0,{as:'chef',p:1});f.who('serve',1.1,.1,-.75,2,{as:'barista',p:.9})
 for(let i=0;i<4;i++)f.who('wait',-.9+.12*(i%2),0,-2.3-i*.8,0,{p:.95-.12*i});for(let i=0;i<3;i++)f.who('wait',1.1-.1*(i%2),0,-2.3-i*.85,0,{p:.85-.15*i,as:i===1?'child':'civilian'});f.who('chat',2.6,0,-3,3,{p:.7});f.who('chat',1.9,0,-3.1,1,{p:.7})})
const games=recipe('park game stall',false,(f,{seed=1}={})=>{const S=new Still(),c=gay[seed%6],title=['HOOK A DUCK','COCONUTS','HOOPLA','DARTS','TIN CAN ALLEY','RING TOSS'][seed%6];S.b(0,-.05,0,5.4,.15,3.6,deck);for(const [x,z,w,d] of [[0,1.7,5.4,.14],[-2.6,0,.14,3.4],[2.6,0,.14,3.4]])S.b(x,.1,z,w,.95,d,c);S.b(0,1.05,1.7,5.5,.08,.4,white);S.b(0,.1,-1.7,5.4,2.9,.14,tint(c,-20));both(s=>both(q=>S.b(s*2.6,1.05,q*1.7,.14,2,.14,white)));for(let i=0;i<9;i++)S.b(-2.6+(i+.5)*5.4/9-.1,3.0,0,.6,.14,3.9,i%2?white:c);S.b(0,3.14,1.8,5.4,.7,.14,navy,metal);S.text(title,0,3.3,1.88,Math.min(.38,4.9/(title.length*.9)),bulb)
 // Prizes: rows of bears.
 for(let i=0;i<7;i++)for(let k=0;k<2;k++){const t=gay[(i*3+k+seed)%6];S.b(-2.1+i*.7,1.5+k*.68,-1.5,.34,.36,.22,t);S.b(-2.1+i*.7,1.86+k*.68,-1.5,.26,.22,.22,tint(t,16))}for(let i=0;i<5;i++)S.b(-1.6+i*.8,.1,-.5,.3,.9+.1*(i%2),.3,white);for(let i=0;i<5;i++)S.b(-1.6+i*.8,1.0+.1*(i%2),-.5,.22,.22,.22,gold);show(f,S);f.who('serve',.6,.1,-.9,2,{as:'trader',p:1});f.who('browse',-1.4,0,-2.3,0,{p:.95});f.who('play',-2.9,0,-3.6,0,{as:'child',p:.5});f.who('browse',.3,0,-2.3,0,{p:.9});f.who('look',1.4,0,-2.5,0,{p:.8});f.who('film',0,0,-3.9,0,{p:.0})})
const isle=recipe('park flower island',false,(f,{seed=1,r=2.2}={})=>{const S=new Still();for(const [w,d] of [[2*r,1.3*r],[1.3*r,2*r]]){S.b(0,-.05,0,w,.5,d,white,plain);S.b(0,.4,0,w-.5,.12,d-.5,0x5b4632,plain)}for(let i=0;i<22;i++){const h=hash(seed*97+i*31),a=i*2.4,q=.2+(r-.7)*Math.sqrt(i/22);S.b(Math.sin(a)*q,.5,Math.cos(a)*q,.3,.28+h%4*.06,.3,0x4f8a46,8);S.b(Math.sin(a)*q,.76+h%4*.06,Math.cos(a)*q,.24,.12,.24,gay[(h>>4)%6],8)}S.b(0,.5,0,.16,2.3,.16,navy,metal);for(const s of [-1,1]){S.b(s*.5,2.7,0,.9,.06,.06,navy,metal);S.b(s*.9,2.3,0,.3,.36,.3,0xffdb99,lamp)}show(f,S);for(let t=0;t<4;t++)if((seed+t)%3)f.sub(0,0,0,t).who('sit',0,.47,-r+.12,2,{p:.7})})
// The way out in a hurry. Its two leaves are moved by the engine: shut from outside, they
// open for anybody frightened, or for a push from inside (native/park.inc). +z is outside.
const exit=recipe('park exit',false,f=>{const S=new Still(),g=0x1f4a3d;both(s=>{S.b(s*2.1,-.1,0,.3,3.3,.3,g,metal);S.b(s*2.1,3.2,0,.38,.16,.38,gold,metal);S.b(s*3.15,-.1,0,1.8,.45,.26,0xa9a293,plain);for(const h of [.5,2.45])S.b(s*3.15,h,0,1.8,.08,.08,g,metal);for(let i=0;i<6;i++)S.b(s*(2.45+i*.28),.3,0,.05,2.5,.05,g,metal);S.b(s*4.05,-.1,0,.16,3,.16,g,metal)})
 S.b(0,2.86,0,4.1,.5,.16,0x1c7a46,metal);S.text('NO ENTRY',0,2.98,.09,.24,white);show(f,S);f.sub(0,0,0,2).text('EMERGENCY EXIT',0,2.98,-.09,.2,white,1)})
// A shallow lake with a stone edge, as wide and deep as it is asked to be.
const mere=recipe('park lake',false,(f,{a=26,b=16,seed=1}={})=>{const S=new Still(),n=Math.round(b*1.4),wide=z=>a*Math.sqrt(Math.max(.02,1-(z/b)**2));for(let i=0;i<n;i++){const z=(i+.5)*2*b/n-b,w=2*wide(z),q=Math.max(1,Math.round(w/14));for(let k=0;k<q;k++)S.b((k+.5)*w/q-w/2,.0,z,w/q,.07,2*b/n,tint(0x3f8fa8,(i+k)%2*3),glass);S.b(0,-.3,z,w+.6,.3,2*b/n,0x43606a,plain)}
 const m=Math.round((a+b)*1.9);for(let i=0;i<m;i++){const t=(i+.5)/m*Math.PI*2,h=hash(seed*71+i*13);S.b(Math.cos(t)*(a+.35),-.2,Math.sin(t)*(b+.35),1.5,.5+h%4*.07,1.5,tint(0xb8b0a0,h%5*4-8),plain)}
 for(const [x,z,r] of [[-a*.45,-b*.2,2.6],[a*.38,b*.25,2]]){S.b(x,-.2,z,r*2,.55,r*1.5,0x9a958a,plain);S.b(x,.3,z,r*1.5,.25,r,0x6f8a51,1);for(let i=0;i<7;i++)S.b(x+Math.sin(i*2.4)*r*.5,.5,z+Math.cos(i*2.4)*r*.35,.8,.7+i%3*.3,.8,tint(0x4f8a46,i*3),8)}
 // Fountains, in a ring.
 for(let i=0;i<7;i++){const t=i/7*Math.PI*2,x=i?Math.cos(t)*4:0,z=i?Math.sin(t)*3:0,h=i?2.4:5;S.b(x,-.1,z,.5,.35,.5,steel,metal);S.b(x,.2,z,.16,h,.16,0xd8f0f4,glass);S.b(x,h,z,.5,.3,.5,0xe8f8fa,glass)}show(f,S)})
// Rock with a way through it along x for the coaster: w long, and room for a train inside.
const rocks=recipe('park mountain',false,(f,{w=30,h=15,seed=1}={})=>{const S=new Still(),n=Math.round(w/3),red_=[0xa65f3c,0xb56d45,0x94543a,0xc07c50];for(let i=0;i<n;i++){const u=(i+.5)/n*2-1,x=u*w/2,top=7.2+(h-7.2)*(1-u*u)*(.8+hash(seed*17+i)%5*.08),c=k=>red_[hash(seed*31+i*7+k)%4],L=w/n+.03
   both(s=>{for(let k=0;k<3;k++){const r=hash(seed*53+i*11+k*3+(s>0?5:0))%5*.16;S.b(x,k*2.3-.3,s*(5.2-k*.35+r/2),L,2.34,2.9-k*.5+r,c(k+(s>0?4:0)),plain)}});S.b(x,6.5,0,L,1.2,9.6,c(9),plain);let y=7.7,d=8.2;for(let k=0;y<top;k++){const t=Math.min(1.9,top-y+.1);S.b(x+(k%2?.2:-.2),y,(hash(seed+i*5+k)%5-2)*.2,L*(k>1?.92:1),t,d,c(k+10),plain);y+=t;d*=.72}}show(f,S)},)
// The sign over the way into each part of the park.
const arch=recipe('park arch',false,(f,{title='PIRATE COVE',theme=0,w=9}={})=>{const S=new Still(),[c,t,e]=[[0x6b4a2e,0x2a1d14,gold],[0x8d5a34,0xb5834f,0xf6e3b4],[steel,0x1b2548,0x6ae0ff],[pink,0x2a6fd0,bulb]][theme&3],m=theme===2||theme===3?metal:wood,x=w/2;both(s=>{S.b(s*x,-.2,0,.7,5.2,.7,c,m);S.b(s*x,5,0,1,.25,1,e,metal);if(theme===0){S.b(s*x,5.25,0,.1,2.4,.1,c);S.b(s*x+.6,6.9,0,1.2,.75,.05,0x15171a);S.b(s*(x-1.1),0,.5,.9,1,.9,0x8a5f35);S.b(s*(x-1.1),.35,.5,.95,.12,.95,steel,metal)}else if(theme===1){for(let i=0;i<3;i++)S.b(s*(x+.5+i*.8),0,0,.14,1.6,.14,c);S.b(s*(x+1.3),.9,0,2.2,.12,.1,c);S.b(s*(x-1.1),0,.4,1.1,.8,.8,0xd8b25a,1)}else if(theme===2){S.b(s*x,5.2,0,.24,2.2,.24,white,metal);S.b(s*x,7.3,0,.5,.5,.5,0xff3b6a,lamp);for(let i=0;i<4;i++)S.b(s*x,.8+i*1.1,.37,.5,.14,.06,0x6ae0ff,lamp)}else for(let i=0;i<5;i++)S.b(s*x+Math.sin(i*1.3)*.4,5.3+i*.45,Math.cos(i*1.3)*.3,.55,.6,.55,gay[i],metal)})
 S.b(0,4.1,0,w+.4,1.3,.35,t,m);S.b(0,5.35,0,w+.5,.14,.5,e,metal);S.b(0,4,0,w+.5,.12,.5,e,metal);S.text(title,0,4.37,.185,Math.min(.8,(w-1)/(title.length*.92)),e);for(let i=0;i<Math.round(w*1.6);i++)S.b(-w/2+.3+i*(w-.6)/(Math.round(w*1.6)-1),5.5,.1,.13,.13,.13,i%2?bulb:0xff8a5a,lamp);show(f,S)})
// A table with a parasol, and a family at it with what they have bought.
const feast=recipe('park picnic',false,(f,{seed=1}={})=>{const S=new Still(),c=gay[seed%6];S.b(0,.68,0,1.9,.08,1.1,0xb98d58);both(s=>{S.b(0,.42,s*.86,1.9,.07,.34,0xb98d58);S.b(s*.7,0,0,.1,.68,.1,white,metal);S.b(s*.7,.34,0,.08,.08,1.7,white,metal)});S.b(0,.7,0,.07,1.9,.07,white,metal);for(const [w,d] of [[2.9,1.9],[1.9,2.9]])S.b(0,2.45,0,w,.09,d,w>d?c:white);S.b(0,2.54,0,1.7,.12,1.7,c);S.b(0,2.66,0,.7,.12,.7,white);both(s=>both(q=>{S.b(s*.5,.76,q*.28,.3,.03,.24,white);S.b(s*.5,.79,q*.28,.2,.09,.14,[gold,red,0xb5793c][(seed+(s>0?1:0))%3]);S.b(s*.22,.76,q*.3,.08,.15,.08,q>0?red:blue)}));show(f,S);both(s=>both(q=>f.who('sit',s*.48,.5,q*.86,q>0?0:2,{p:.82,as:(seed+(s>0?1:0)+(q>0?2:0))%4===0?'child':'civilian'})))})
export const rideThings={
 coasterTrack:O('Theme park',pieceName,recipe('coaster track',false,(f,o={})=>show(f,pieceOf(o))),{n:0},{range:{n:[0,pieces()-1,1]}}),
 ...Object.fromEntries(rideNames.map((name,i)=>['ride'+i,O('Theme park',name,recipe('ride '+name.toLowerCase(),false,(f,o={})=>show(f,list[name].still({...defaults[name],...o}))),defaults[name]??{},name==='Ferris wheel'?{range:{r:[11,18,1],n:[10,20,2]}}:{})])),
 parkGate:O('Theme park','Park gate',gate),parkExit:O('Theme park','Park exit',exit),parkLake:O('Theme park','Park lake',mere,{a:26,b:16,seed:1},{range:{a:[8,36,1],b:[6,24,1]}}),parkMountain:O('Theme park','Park mountain',rocks,{w:30,h:15,seed:1},{range:{w:[12,42,3],h:[9,24,1]}}),parkArch:O('Theme park','Park arch',arch,{title:'PIRATE COVE',theme:0,w:9},{range:{theme:[0,3,1],w:[6,14,1]}}),parkKiosk:O('Theme park','Park kiosk',kiosk,{seed:1,title:'BURGERS'}),parkGame:O('Theme park','Park game stall',games,{seed:1}),parkPicnic:O('Theme park','Park picnic table',feast,{seed:1}),parkIsle:O('Theme park','Park flower island',isle,{seed:1,r:2.2},{range:{r:[1.5,3,.1]}})
}
