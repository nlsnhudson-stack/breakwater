// Town buildings with a shape of their own: church, town hall, police and fire
// stations, supermarket and garage shop. Each has its own depth, floors and
// rooms, and is made of the same walls, windows and furniture as the houses.
// Everything stays between the plot's front (z 0) and its back (z depth).
import {recipe,slope,hash} from './bell-frame.mjs'
import {recipes as bell,tint,accent,plastered} from './bell-recipes.mjs'
import {masonry,window as sash,head,cornice,course,quoins,lining,door as entrance,lightGlass,evening,railing,roomDoor,rustication,downpipe} from './facades.mjs'
import {objects,arrange,furnished} from './furnish.mjs'
import {brandOf} from './brands.mjs'
const brick=3,metal=4,pane=5,wood=6,lit=7,lamp=32775,post=256,T=.32
const iron=0x25333b,steel=0x89969d,ember=0xffdb99,oak=0x8a5f3a,dark=0x4a3426,chalk=0xefe9d8,lead=0x5d666b,brass=0xd5a456,ink=0x18232a,felt=0x4a4d4c,screed=0x8d8a83
const both=fn=>{fn(-1);fn(1)},roll=(s,k,n)=>hash(s*131+k*17+5)%n
const repeat=(w,pitch,fn)=>{const n=Math.max(1,Math.round(w/pitch));for(let i=0;i<n;i++)fn((i+.5)*w/n-w/2,i,n)}
const proud=(f,x,y,w,h,out,c,mat=0)=>f.b(x,y,(.02-out)/2,w,h,out+.02,c,mat)
const span=(f,x0,x1,y,z0,z1,h,c,mat=0)=>{if(x1-x0>.004&&z1-z0>.004)f.b((x0+x1)/2,y,(z0+z1)/2,x1-x0,h,z1-z0,c,mat)}

// ---- Shared pieces ----------------------------------------------------------
// A floor, with a hole for the stairs if there is one.
const slab=recipe('floor slab',false,(f,w,d,hole,c=0xa9a498,z=0)=>{
 const r=w/2,s=(a,b,p,q)=>span(f,a,b,-.18,z+p,z+q,.18,c)
 if(!hole){const n=Math.max(1,Math.round(d/5.5));for(let i=0;i<n;i++)s(-r,r,d*i/n,d*(i+1)/n);return}
 s(-r,r,0,hole.z0);s(-r,r,hole.z1,d);s(-r,hole.x0,hole.z0,hole.z1);s(hole.x1,r,hole.z0,hole.z1)
})
// Bell Street's stairs, placed by the middle of the flight and its first step.
const stairSpace=(x,z)=>({x0:x-.7,x1:x+.66,z0:z-.02,z1:z+4.43})
const flight=(f,x,z,rise,above,below)=>bell.stairs(f.sub(x-2.021,0,z-2.615),3,rise,0x8f6844,above,below)
// A pointed arch: half its width at a height between 0 and 1.
const pointed=(w,t)=>w*Math.sqrt(Math.max(0,1-(t*.866)**2))-w/2
const lancet=recipe('church window',false,(f,w,h,C,seed,mat,plain)=>{
 const rise=Math.min(h*.6,w*.866),n=7,spring=h-rise,S=C.stone
 for(let i=0;i<n;i++){const a=pointed(w,(i+.35)/n);both(s=>{if(w/2-a>.012)f.b(s*(w/2+a)/2,spring+rise*i/n,T/2,w/2-a,rise/n,T,S,mat)
  proud(f,s*(a+.07),spring+rise*i/n,.14,rise/n+.03,.05,tint(S,8))})}
 both(s=>proud(f,s*(w/2+.07),0,.14,spring,.035,S));proud(f,0,h-.02,.24,.2,.07,tint(S,8));proud(f,0,-.12,w+.34,.12,.11,tint(S,6))
 const cols=Math.max(3,Math.round(w/.2)|1),rows=Math.round(h/.27),W=w/cols,H=h/rows,glow=evening(seed)||6,paint=[0xb8433a,0x3f6fae,0xd9a63c,0x4d8c62,0x7b4f93]
 for(let j=0;j<rows;j++){
  const y=(j+.5)*H,half=y<spring?w/2:Math.max(.03,pointed(w,(y-spring)/rise))
  for(let i=0;i<cols;i++){
   const x=(i+.5)*W-w/2,l=Math.max(-half,x-W/2),r=Math.min(half,x+W/2);if(r-l<.03)continue
   const u=Math.abs(i-(cols>>1)),v=(j+seed)%6,figure=!plain&&(u+Math.abs(v-3)<=1||(u===cols>>1)&&v%3===0)
   f.b((l+r)/2,j*H,.17,r-l-.012,H-.012,.02,figure?paint[(seed+j*3+u)%5]:lightGlass(glow),figure?lit:pane)
  }
 }
 for(let i=1;i<cols;i+=2)f.b(i*W-w/2,0,.185,.022,i>1&&i<cols-1?h-.1:spring,.03,iron,metal)
 if(w>1.5)both(s=>f.b(s*w/6,0,.15,.09,spring+rise*.55,.14,S))
})
// Oak double doors under a pointed stone arch.
const archDoor=recipe('oak doors',false,(f,h,C,mat)=>{
 const W=1.9,D=2.36,rise=W*.62,S=C.stone,n=6
 f.b(0,D+rise,T/2,W,h-D-rise,T,C.wall,mat);for(let i=0;i<n;i++){const a=pointed(W,(i+.35)/n);both(s=>{f.b(s*(W/2+a)/2,D+rise*i/n,T/2,Math.max(.01,W/2-a),rise/n,T,S,mat);proud(f,s*(a+.1),D+rise*i/n,.2,rise/n+.04,.1,tint(S,7))})}
 for(let i=0;i<n;i++)f.b(0,D+.09+(rise-.1)*i/n,.24,Math.max(.1,2*pointed(W,(i+.6)/n)-.02),(rise-.1)/n,.1,i%2?dark:tint(dark,8),wood);f.b(0,D,.22,W,.09,.16,S)
 both(s=>{for(let i=0;i<8;i++)proud(f,s*(W/2+.1),i*.295,.2+.06*(i%2),.285,.1,tint(S,(i%3)*4));proud(f,s*(W/2+.3),0,.16,.4,.2,S)})
 both(s=>f.leaf(s*W/4,.24,W/2-.03,{way:false,side:false,face:.03,right:s>0},L=>{
  for(let i=0;i<4;i++)L.b((i-1.5)*.225,.02,0,.218,D-.04,.06,tint(dark,(i%2)*8),wood);for(const y of [.35,1.2,1.95])L.b(0,y,-.037,W/2-.06,.07,.02,iron,metal);L.b(-s*.33,1.05,-.06,.05,.16,.05,iron,metal);L.b(-s*.33,1.05,.05,.05,.16,.05,iron,metal)}))
 f.b(0,0,.05,W+.5,.03,.5,tint(S,-10));both(s=>{f.b(s*1.55,2.2,-.15,.05,.05,.3,iron,metal);f.b(s*1.55,1.9,-.3,.2,.3,.2,ember,lamp);f.b(s*1.55,2.2,-.3,.26,.06,.26,iron,metal)})
})
// One outer wall with whatever fills its openings.
//   {x,w,sill,h,win,head} a window; {x,door} a front door; {x,w,h,open} a way
//   through; {x,w,sill,h,arch} a church window; {x,oak} church doors;
//   {x,w,h,shop} shop glass; {x,w,h,bay} a fire engine's doors.
function wall(f,len,h,list,G,{paint=0xd9d2bf,inset=0,dress}={}){
 const {C,seed,mat=brick}=G,holes=list.map(v=>v.door?{...v,w:1.24,sill:0,h}:v.oak?{...v,w:1.9,sill:0,h}:{sill:0,...v})
 masonry(f,len,h,holes,C,{seed,mat})
 holes.forEach((v,i)=>{
  const W=f.sub(v.x,v.sill,0),k=seed*7+i*3+G.level*17
  if(v.door)entrance(W,h,v.door,C,k,{side:v.x<0?1.03:-1.03})
  else if(v.oak)archDoor(W,h,C,mat)
  else if(v.arch)lancet(W,v.w,v.h,C,k,mat,v.plain)
  else if(v.shop)shopGlass(W,v.w,v.h,v,C)
  else if(v.bay)engineDoors(W,v.w,v.h,C)
  else if(!v.open){sash(W,v.w,v.h,{...G.win,...v.win},C,k);if(v.head!==null)head(W.sub(0,v.h-.004,0),v.w,v.head??G.head??'Stone lintel',C,k)}
 })
 dress?.(f,holes);if(paint)lining(f,-len/2+inset,len/2-inset,h,holes.map(v=>v.oak?{...v,door:true}:v),paint)
}
// A whole storey of four walls. The side walls stand between front and back.
function box(f,w,d,h,G,{front=[],right=[],back=[],left=[],paint,z=0,dress}={}){
 const F=f.sub(0,0,z),g=k=>({...G,seed:G.seed+k*3+G.level})
 wall(F,w,h,front,g(0),{paint,inset:T,dress});wall(F.sub(0,0,d,2),w,h,back,g(1),{paint,inset:T})
 wall(F.sub(w/2,0,d/2,3),d-2*T,h,right,g(2),{paint});wall(F.sub(-w/2,0,d/2,1),d-2*T,h,left,g(3),{paint})
}
const shopGlass=recipe('shop glass',false,(f,w,h,o,C)=>{
 const c=o.c??0x3b4449,n=Math.max(1,Math.round(w/1.35)),doors=o.doors,D=2.2
 f.b(0,h-.07,.14,w,.07,.14,c,metal);f.b(0,0,.14,w,.08,.14,c,metal)
 for(let i=0;i<=n;i++)f.b(i*w/n-w/2+(i?i===n?-.03:0:.03),0,.14,.06,h,.14,c,metal)
 if(h>3)f.b(0,2.32,.14,w,.06,.13,c,metal)
 if(!doors){for(let i=0;i<n;i++)f.b((i+.5)*w/n-w/2,.08,.14,w/n-.06,h-.15,.025,lightGlass(12),pane);return}
 f.b(0,2.38,.14,w-.1,h-2.45,.025,lightGlass(12),pane)
})
// Automatic doors, slid open behind the glass on each side.
const glassLeaves=(f,x,z,w=1.9,c=0x3b4449)=>both(s=>{const L=f.sub(x+s*(w*.75+.16),0,z+.1);
 both(q=>L.b(q*(w/4-.05),.02,0,.06,2.24,.04,c,metal));L.b(0,.02,0,w/2-.14,.12,.04,c,metal);L.b(0,2.18,0,w/2-.14,.08,.04,c,metal);L.b(0,.14,0,w/2-.14,2.04,.014,0x9fc6cc,pane);L.b(-s*(w/4-.05),.9,-.05,.03,.4,.05,steel,metal);L.b(-s*(w/4-.05),.9,.05,.03,.4,.05,steel,metal)})
const engineDoors=recipe('engine bay doors',false,(f,w,h)=>{
 const red=0xb3262a,n=4,W=(w-.12)/n
 both(s=>f.b(s*(w/2-.03),0,.16,.06,h,.2,0x7c1b20,metal));f.b(0,h-.08,.16,w,.08,.2,0x7c1b20,metal)
 for(let i=0;i<n;i++){const x=(i-1.5)*W,k=.02*(i%2)
  f.b(x,.03,.17+k,W-.02,1.25,.05,red,metal);f.b(x,.2,.145+k,W-.2,.9,.02,tint(red,14),metal);f.b(x,1.28,.17+k,W-.02,.08,.05,tint(red,-10),metal)
  for(const y of [1.36,2.3]){const H=y<2?.86:h-2.44;f.b(x,y,.17+k,W-.16,H,.02,lightGlass(11),pane);both(s=>f.b(x+s*(W/2-.05),y,.17+k,.08,H,.05,red,metal));f.b(x,y+H,.17+k,W-.02,.08,.05,red,metal)}
  f.b(x+(i%2?-1:1)*(W/2-.12),1,.12+k,.04,.22,.05,chalk,metal)}
 proud(f,0,h+.02,w+.3,.24,.04,0xcdbea5)
})
const flatRoof=recipe('flat roof',false,(f,w,d,C,{z=0,seed=1,plant=2,lights=2,mat=brick,hole}={})=>{
 const F=f.sub(0,0,z),n=Math.max(1,Math.round(d/5.5));if(hole)for(const [y,h,c,e] of [[-.18,.22,0x9c988d,0],[.04,.03,felt,.3]]){const Q=hole;span(F,-w/2+e,w/2-e,y,e,Q.z0,h,c);span(F,-w/2+e,Q.x0,y,Q.z0,d-e,h,c);if(!e){span(F,Q.x1,w/2,y,Q.z0,d,h,c);span(F,Q.x0,Q.x1,y,Q.z1,d,h,c)}}else for(let i=0;i<n;i++)span(F,-w/2,w/2,-.18,d*i/n,d*(i+1)/n,.22,0x9c988d);if(!hole)span(F,-w/2+.3,w/2-.3,.04,.3,d-.3,.03,felt)
 for(const [x,zz,t,l] of [[0,0,0,w],[0,d,2,w],[w/2,d/2,3,d-.56],[-w/2,d/2,1,d-.56]]){const W=F.sub(x,0,zz,t);repeat(l,4.4,(u,i,q)=>W.b(u,.04,.14,l/q-.002,.52,.28,tint(C.wall,(i%3)*3-3),mat));W.b(0,.56,.14,l+(t%2?0:.1),.07,.4,C.stone)}
 for(let i=0;i<plant;i++){const a=F.sub(w*(plant>3?.36-.72*i/(plant-1):.3-.3*i),.07,d*(.7-.16*(i%2)));a.b(0,0,0,1.5,.12,1.1,0x6b6f6e,metal);a.b(0,.12,0,1.4,.9,1,0xa9b0ae,metal);for(let k=0;k<6;k++)a.b(0,.22+k*.12,-.51,1.2,.05,.03,0x727a79,metal);both(s=>a.b(s*.34,1.02,0,.56,.07,.56,ink,metal))}
 for(let i=0;i<lights;i++){const a=F.sub(w*((i+.5)/lights-.5)*.8,.07,d*.36);a.b(0,0,0,1.5,.25,1.5,0xc9c5b8);a.b(0,.25,0,1.34,.07,1.34,lightGlass(8),pane);a.b(0,.25,0,.05,.09,1.4,steel,metal)}
})
// A pitched roof. The ridge runs along x; `hip` slopes the ends as well.
const pitched=recipe('pitched roof',false,(f,w,d,rise,{hip=false,over=.35,overEnd=.12,tile=0x4d545b,end,n=Math.max(4,Math.round(d/2/.52)),mat=0,seed=1}={})=>{
 const D=d+2*over,W=w+2*(hip?over:overEnd),e=D/2/n,S=2*e+.155,hs=rise/n,y0=-over/(D/2)*rise+.03
 for(let i=0;i<n;i++){
  const b=D-2*e*i,a=W-(hip?2*e*i:0),y=y0+i*hs,c=tint(tile,(roll(seed,i,5)-2)*3)
  if(b<=2*S||hip&&a<=2*S){for(let j=i;j<n;j++){const bb=D-2*e*j,aa=W-(hip?2*e*j:0);slope(f,0,y0+j*hs,0,Math.max(.2,aa),hs,bb,Math.max(.12,aa-(hip?2*e:0)),Math.max(.1,bb-2*e),tint(tile,(roll(seed,j,5)-2)*3),mat)}break}
  both(s=>{if(hip)slope(f,0,y,s*(b/2-S/2),a,hs,S,a-2*e,.155,c,mat);else repeat(a,3.1,(x,k,q)=>f&&slope(f,x,y,s*(b/2-S/2),a/q+.001,hs,S,a/q+.001,.155,tint(c,(roll(seed,i*7+k,3)-1)*3),mat))})
  if(hip)both(s=>slope(f,s*(a/2-S/2),y,0,S,hs,b,.155,b-2*e,c,mat))
 }
 // Gable walls under the ends.
 if(end&&!hip){const m=Math.max(4,n-1),H=rise*(d/2)/(D/2);both(s=>{for(let i=0;i<m;i++)slope(f,s*(w/2-T/2),i*H/m,0,T,H/m,d*(1-i/m),T,Math.max(.06,d*(1-(i+1)/m)),tint(end.c,(roll(seed,i+9,5)-2)*2),end.mat)})}
 const l=hip?Math.max(.4,w-d):W;repeat(l,.46,(x,i,q)=>f.b(x,y0+rise-.05,0,l/q-.02,.13,.26,tint(end?.ridge??0x8a5340,(i%2)*7),brick))
 if(!hip)both(s=>both(q=>f.b(0,y0-.05,s*(D/2-.02),W,.1,.12,iron,metal)))
})
// A partition along x or z with doors that swing.
const stud=recipe('partitions',false,(f,axis,c,a,b,h,doors=[],seed=0)=>{
 const F=axis==='x'?f.sub(0,0,c):f.sub(c,0,0,1),put=(p,q,y,H)=>{if(q-p>.01)F.b((p+q)/2,y,0,q-p,H,.12,0xe1d9c9|plastered)};let at=a
 for(const d of [...doors].sort((p,q)=>p-q)){put(at,d-.5,0,h);put(d-.5,d+.5,2.12,h-2.12);both(s=>F.b(d+s*.48,0,0,.04,2.12,.15,0xe9e3d3,wood));F.b(d,2.08,0,.92,.04,.15,0xe9e3d3,wood);roomDoor(F,d,.042,.9,{face:.018,centre:-.042,shut:hash(seed+Math.round(d*50))%5<2});at=d+.5}
 put(at,b,0,h)
})
function room(f,G,report,type,x0,z0,w,d,doors,windows=[]){
 const spec={type,w,d,h:G.h,seed:hash(G.seed*7+G.level*31+Math.round(z0*10+x0*7))%997,finishes:true},plan=arrange({...spec,h:Math.min(6,G.h),doors,windows})
 furnished(f.sub(x0,0,z0),spec,plan);report.push({level:G.level,type,area:+(w*d).toFixed(1),items:plan.placed.length,missing:plan.missing,lacks:plan.lacks,reachable:plan.reachable})
}
const floorTiles=recipe('tiled floor',false,(f,x0,x1,z0,z1,a,b,size=.9)=>{const nx=Math.max(1,Math.round((x1-x0)/size)),nz=Math.max(1,Math.round((z1-z0)/size)),X=(x1-x0)/nx,Z=(z1-z0)/nz;for(let i=0;i<nx;i++)for(let k=0;k<nz;k++)f.b(x0+(i+.5)*X,0,z0+(k+.5)*Z,X-.012,.012,Z-.012,(i+k)%2?a:b)})
const strip=recipe('ceiling light',false,(f,x,y,z,w=1.2,d=.3)=>{f.b(x,y-.05,z,w,.05,d,0xd9d9d2,metal);f.b(x,y-.085,z,w-.08,.035,d-.08,ember,lamp)})
const sign=(f,title,x,y,h,c,max,z=-.11)=>{const t=title.toUpperCase();f.text(t,x,y,z,Math.min(h,max/(t.length*6*1.1)*7),c,1.1)}
const wins=(xs,w,sill,h,o={})=>xs.map(x=>({x,w,sill,h,...o}))
const spread=(len,n,pad=.6)=>Array.from({length:n},(_,i)=>(i+.5)*(len-2*pad)/n-len/2+pad)
const put=(f,key,x,z,turn=0,o={},y=.013)=>objects[key].draw(f.sub(x,y,z,turn),{...objects[key].options,seed:hash(Math.round(x*31+z*77))%997,...o})

// ---- Parish church ----------------------------------------------------------
const pew=recipe('pew',true,(f,w)=>{f.b(0,.42,-.02,w,.05,.36,oak,wood);f.b(0,.46,.18,w,.5,.045,tint(oak,-8),wood);f.b(0,.94,.17,w+.02,.06,.09,tint(oak,10),wood);f.b(0,.62,.27,w-.1,.03,.12,oak,wood);both(s=>f.b(s*(w/2-.03),0,0,.07,1.02,.46,tint(oak,-16),wood));repeat(w-.2,.9,(x,i)=>f.b(x,.65,.27,.13,.045,.1,accent(i+3),wood))})
const altar=recipe('altar',true,f=>{f.b(0,0,0,2.3,.92,.8,oak,wood);f.b(0,.92,0,2.4,.04,.88,chalk,wood);f.b(0,.2,-.42,1.1,.74,.03,0x7b2f3a,wood);f.b(0,.5,-.44,.08,.36,.015,brass,metal);f.b(0,.66,-.44,.26,.08,.015,brass,metal);both(s=>{f.b(s*.85,.96,0,.12,.06,.12,brass,metal);f.b(s*.85,1.02,0,.05,.4,.05,brass,metal);f.b(s*.85,1.42,0,.045,.16,.045,chalk);f.b(s*.85,1.58,0,.03,.05,.03,ember,lamp)});f.b(0,.96,.1,.2,.05,.14,brass,metal);f.b(0,1.01,.1,.05,.62,.05,brass,metal);f.b(0,1.36,.1,.34,.05,.05,brass,metal)})
const pulpit=recipe('pulpit',true,f=>{f.b(0,0,0,.6,.75,.6,0xb9b1a0);f.b(0,.75,0,1.2,.1,1.2,oak,wood);for(let t=0;t<3;t++){const a=f.sub(0,0,0,t);a.b(0,.85,-.56,1.14,.95,.06,oak,wood);both(s=>a.b(s*.28,.95,-.6,.42,.7,.03,tint(oak,14),wood))}f.b(0,1.8,-.5,.6,.04,.4,tint(oak,-12),wood);for(let i=0;i<4;i++)f.b(0,0,1.45-i*.25,.8,.2+i*.2,.26,tint(oak,-10),wood)})
const font=recipe('font',true,f=>{f.b(0,0,0,1.1,.16,1.1,0xaaa395);f.b(0,.16,0,.42,.62,.42,0xbab3a4);f.b(0,.78,0,.86,.32,.86,0xc3bcad);f.b(0,1.1,0,.62,.02,.62,0x7fa9b2,pane);f.b(0,1.1,.38,.86,.05,.1,0xc9c2b3)})
const organ=recipe('organ',true,f=>{f.b(0,0,0,2.2,1.5,.8,oak,wood);f.b(0,.72,-.55,1.5,.08,.35,ink,wood);f.b(0,.8,-.55,1.4,.02,.2,chalk,wood);f.b(0,.45,-1.1,1.1,.06,.3,oak,wood);both(s=>f.b(s*.48,0,-1.1,.06,.45,.26,oak,wood));for(let i=0;i<13;i++){const u=Math.abs(i-6);f.b((i-6)*.16,1.5,-.1,.12,2.6-u*.2,.12,i%2?0xc9b98a:0xd9cda4,metal)}f.b(0,2.3,-.02,2.2,.12,.3,oak,wood)})
const truss=recipe('roof truss',false,(f,w,rise)=>{f.b(0,.02,0,w,.24,.2,dark,wood);f.b(0,.26,0,.18,rise-.55,.18,dark,wood);both(s=>{for(let i=0;i<5;i++)f.b(s*(w/2-.3-i*(w/2-.4)/5),.2+i*(rise-.75)/5,0,(w/2)/5+.12,(rise-.4)/5+.06,.16,tint(dark,6),wood);f.b(s*(w/2-.12),-1.1,0,.16,1.12,.2,dark,wood)})})
function church(f,{w,seed,C,interior}){
 const mat=0,N=w-1.5,tw=5.2,td=5.2,h0=5.4,h1=4,h2=4.1,nl=15.6,ch=6.6,cd=6.4,hc=4.3,G={C,seed,mat,level:0,h:h0,head:'Hood mould'},stone=0xb7afa0,paint=0xe5dfd0
 const F=f.owner(0,0),L1=f.owner(0,1),nz=td,cz=td+nl,pitch=N*.52
 slab(F,tw,td,null,stone);slab(F,N,nl,null,stone,nz);slab(F,ch,cd,null,stone,cz)
 // Tower: doors, a ringing chamber, then the bells behind louvres.
 const ways=[{x:0,w:2.3,h:3.5,open:true}]
 wall(F,tw,h0,[{x:0,oak:true}],G,{paint,inset:T});wall(F.sub(0,0,td,2),tw,h0,ways,G,{paint,inset:T});both(s=>wall(F.sub(s*tw/2,0,td/2,s>0?3:1),td-2*T,h0,[{x:0,w:.6,sill:2.4,h:1.9,arch:true}],{...G,seed:seed+s},{paint}))
 for(const [level,y,h] of [[1,h0,h1],[2,h0+h1,h2]]){
  const K=f.owner(0,level).sub(0,y,0),g={...G,level};K.b(0,-.16,td/2,tw-2*T,.16,td-2*T,oak,wood)
  for(const [x,z,t] of [[0,0,0],[0,td,2],[tw/2,td/2,3],[-tw/2,td/2,1]]){
   const W=K.sub(x,0,z,t),len=t%2?td-2*T:tw
   if(level===1)wall(W,len,h,t===2?[]:[{x:0,w:.7,sill:.5,h:1.5,arch:true}],g,{paint:0})
   else{wall(W,len,h,[{x:-.8,w:.95,sill:.7,h:2.3,open:true},{x:.8,w:.95,sill:.7,h:2.3,open:true}],g,{paint:0});both(s=>{for(let i=0;i<8;i++)W.b(s*.8,.75+i*.28,.14+.02*(i%2),.95,.09,.2,lead,metal);proud(W,s*.8,3,1.2,.16,.08,C.stone);proud(W,s*.8,.56,1.2,.14,.12,C.stone)})}
   if(level===1&&t!==2){const c=W.sub(0,2.95,0);for(const [a,b] of [[1.56,.7],[1.36,1.1],[1.1,1.36],[.7,1.56]])proud(c,0,-b/2,a,b,.07,chalk,lit);for(let i=0;i<12;i++){const a=i*Math.PI/6;proud(c,Math.sin(a)*.62,Math.cos(a)*.62-.05,.07,.1,.1,ink,metal)}proud(c,0,-.05,.06,.58,.12,ink,metal);proud(c,.18,-.04,.42,.07,.12,ink,metal)}
   proud(W,0,-.1,tw+(t%2?0:.2),.2,.1,C.stone)
  }
 }
 // Buttresses climb the corners of the tower in three stages.
 for(const [level,y,h,o] of [[0,0,h0-.25,.46],[1,h0,h1-.25,.3]]){const K=f.owner(0,level).sub(0,y,0);both(s=>{const a=K.sub(s*(tw/2-.36),0,0);a.b(0,0,-.0,.62,h,.02,C.wall,mat);slope(a,0,0,.02,.6,h,.04,.6,.04,C.wall,mat);const b=K.sub(s*tw/2,0,0,s>0?3:1);for(const x of [.38,td-.42]){b.b(s>0?x:-x,0,-o/2+.01,.6,h,o,tint(C.wall,3),mat);slope(b,s>0?x:-x,h,-o/2+.01,.6,.35,o,.6,.06,C.stone)}})}
 // Battlements, a spire with small windows, and a weathercock.
 const top=f.owner(0,3).sub(0,h0+h1+h2,0);top.b(0,-.16,td/2,tw+.02,.2,td+.02,C.stone)
 for(const [x,z,t] of [[0,0,0],[0,td,2],[tw/2,td/2,3],[-tw/2,td/2,1]]){const W=top.sub(x,0,z,t);W.b(0,0,.13,t%2?td-.52:tw,.55,.26,C.wall,mat);repeat(tw,1.04,(u,i,n)=>{W.b(u,.55,.13,tw/n*.56,.5,.26,C.wall,mat);W.b(u,1.05,.13,tw/n*.62,.08,.36,C.stone)});W.b(0,.5,.13,t%2?td-.6:tw,.06,.32,C.stone)}
 const sp=top.sub(0,0,td/2),sh=10.4,sn=8;for(let i=0;i<sn;i++){const a=3.7*(1-i/sn),b=Math.max(.12,3.7*(1-(i+1)/sn));slope(sp,0,.02+i*sh/sn,0,a,sh/sn,a,b,b,tint(0x6d7470,(i%3)*4),metal);slope(sp,0,.02+i*sh/sn,0,a*.76+.05,sh/sn,a*1.03,b*.76+.02,b*1.03,tint(0x747c77,(i%2)*4),metal)}
 for(let t=0;t<4;t++){const a=sp.sub(0,1.2,0,t).sub(0,0,-1.62);a.b(0,0,.12,.72,1,.5,C.stone);a.b(0,.12,-.14,.46,.75,.04,ink,metal);for(let i=0;i<4;i++)a.b(0,.18+i*.17,-.17,.46,.05,.05,lead,metal);slope(a,0,1,.12,.86,.5,.6,.06,.6,lead,metal)}
 sp.b(0,sh-.3,0,.09,1.9,.09,iron,metal);sp.b(0,sh+.5,0,.7,.05,.05,brass,metal);sp.b(0,sh+.5,0,.05,.05,.7,brass,metal);sp.b(0,sh+1.3,0,.46,.2,.05,brass,metal);sp.b(.22,sh+1.42,0,.14,.26,.05,brass,metal);sp.b(-.24,sh+1.45,0,.16,.22,.05,brass,metal)
 // Nave and chancel.
 const lights=spread(nl-2*T,4,.3),side=lights.map(x=>({x,w:1.25,sill:1.35,h:3.05,arch:true}))
 box(F,N,nl,h0,G,{z:nz,front:ways,back:[{x:0,w:3.8,h:4.4,open:true}],left:side,right:side,paint})
 box(F,ch,cd,hc,{...G,seed:seed+5},{z:cz,front:[{x:0,w:3.8,h:4,open:true}],back:[{x:0,w:2.2,sill:1.5,h:2.6,arch:true}],left:[{x:0,w:1,sill:1.4,h:2.3,arch:true}],right:[{x:0,w:1,sill:1.4,h:2.3,arch:true}],paint})
 both(s=>{const W=F.sub(s*N/2,0,nz+nl/2,s>0?3:1);for(let i=0;i<=4;i++){const x=(i/4-.5)*(nl-.7);W.b(x,0,-.3,.52,3.3,.62,tint(C.wall,4),mat);slope(W,x,3.3,-.3,.52,.4,.62,.52,.32,C.stone);W.b(x,3.6,-.14,.52,1,.3,tint(C.wall,4),mat);slope(W,x,4.6,-.14,.52,.35,.3,.52,.04,C.stone)}proud(W,0,0,nl,.42,.1,tint(C.stone,-14));proud(W,0,h0-.22,nl,.2,.12,C.stone)})
 const ends={c:C.wall,mat,ridge:0x6a6660};pitched(L1.sub(0,h0,nz+nl/2,1),nl,N,pitch,{tile:0x565d62,end:ends,seed});pitched(L1.sub(0,hc,cz+cd/2,1),cd,ch,ch*.55,{tile:0x565d62,end:ends,seed:seed+2})
 L1.b(0,h0+pitch-.1,nz+nl-.1,.16,1.2,.16,C.stone);L1.b(0,h0+pitch+.6,nz+nl-.1,.62,.16,.16,C.stone)
 both(s=>downpipe(F.sub(s*N/2,0,nz+nl/2,s>0?3:1),s*(nl/2-1.9),h0,true,true))
 if(interior==='Empty')return
 const I=recipe('interior',false,()=>{
  floorTiles(F,-1,1,.4,cz+.3,0x8f8a7e,0xc9c2b0,.66);floorTiles(F,-ch/2+T,ch/2-T,cz+.32,cz+cd-T,0x5b2f2f,0xcabf9f,.6)
  bell.carpet(F.sub(0,.013,nz+nl/2),1.3,nl-1.2,0x7b2f3a)
  for(let i=0;i<11;i++)both(s=>pew(F.sub(s*(1.15+(N/2-T-1.45)/2),.0,nz+3.4+i*1.0,2),N/2-T-1.45))
  font(F.sub(-2.6,0,nz+1.5));put(F,'bookcase',2.4,nz+T+.2,2,{w:1.2,levels:3},0);pulpit(F.sub(-2.7,0,cz-1.5));organ(F.sub(N/2-T-.5,0,cz-1.3,1))
  F.b(0,0,cz+cd-2.1,ch-2*T,.18,3.2,0xb9b1a0);F.b(0,.18,cz+cd-1.7,3.6,.16,2.2,0xc6bfae);altar(F.sub(0,.34,cz+cd-1.5,0))
  both(s=>{for(let i=0;i<2;i++)pew(F.sub(s*(ch/2-T-.35-i*.95),0,cz+1.7,s>0?1:3),2.2)})
  both(s=>{const W=F.sub(s*(N/2-T-.02),0,nz+nl/2,s>0?3:1);for(const x of [-3.9,0,3.9]){W.b(x+1.9*(x?0:1),2.3,.03,.7,.9,.05,0xded6c2);W.b(x+1.9*(x?0:1),2.45,.07,.5,.6,.02,0x5d574b);}})
  for(let i=0;i<4;i++){const z=nz+2+i*3.9;truss(L1.sub(0,h0-.3,z),N-2*T-.5,pitch*.72);both(s=>{const a=F.sub(s*2.1,0,z);a.b(0,3.6,0,.03,1.95,.03,iron,metal);a.b(0,3.5,0,.5,.08,.5,brass,metal);a.b(0,3.3,0,.34,.2,.34,ember,lamp)})}
  both(s=>{const a=F.sub(s*1.7,0,cz+3.2);a.b(0,3.1,0,.03,1.2,.03,iron,metal);a.b(0,2.9,0,.3,.2,.3,ember,lamp)})
  const K=f.owner(0,2).sub(0,h0+h1,td/2);both(s=>{K.b(s*.85,2.5,0,.16,.16,3.6,dark,wood);const c=K.sub(s*.85,1.1,0);slope(c,0,0,0,1.15,.5,1.15,.85,.85,0x9a7437,metal);slope(c,0,.5,0,.85,.6,.85,.6,.6,0xa57f3f,metal);c.b(0,1.1,0,.2,.32,.2,iron,metal)})
 });I()
}

// ---- Town hall --------------------------------------------------------------
const column=recipe('column',false,(f,h,c)=>{f.b(0,0,0,.72,.22,.72,c);f.b(0,.22,0,.6,.12,.6,tint(c,8));f.b(0,.34,0,.48,h-.78,.34,c,post);f.b(0,.34,0,.34,h-.78,.48,c,post);f.b(0,.34,0,.42,h-.78,.42,tint(c,5));f.b(0,h-.44,0,.56,.12,.56,tint(c,8));f.b(0,h-.32,0,.68,.32,.68,c)})
function townHall(f,{w,seed,C,interior,title},report){
 const d=13.4,z=1.9,h=[4.05,3.95],G={C,seed,mat:brick,head:'Stone lintel',win:{kind:'Box sash',cols:3,rows:2}},st={x:w/2-T-.72,z:z+5.2};let y=0
 for(let level=0;level<2;level++){
  const F=f.owner(0,level).sub(0,y,0),H=h[level],g={...G,level,h:H,head:level?'Pediment':'Gauged brick'},n=5,xs=spread(w,n,.7),row=level?wins(xs,1.2,.75,2.2):[...wins(xs.filter((_,i)=>i!==2),1.2,.9,2.05),{x:0,door:'Georgian'}]
  slab(F,w,d,level?stairSpace(st.x,st.z):null,0xa9a498,z)
  box(F,w,d,H,g,{z,front:row,back:wins(spread(w,4),1.2,.9,1.9,{head:'Soldier course'}),left:wins(spread(d-2*T,3),1.1,.9,1.95),right:wins(level?spread(d-2*T,3).filter((_,i)=>i!==1):[-3.9],1.1,.9,1.95),paint:0xd9d3bd,
   dress:(W,holes)=>{if(!level)rustication(W,w,H-.2,holes,C);else quoins(W,w,H-.45,C,seed);if(level)cornice(W.sub(0,H-.42,0),w-.01,'Modillion',C);else course(W.sub(0,H-.16,0),w-.01,C,seed)}})
  if(level){both(s=>cornice(F.sub(s*w/2,H-.42,z+d/2,s>0?3:1),d-.01,'Modillion',C));}
  if(interior!=='Empty'){
   const x0=-w/2+T+.03,x1=w/2-T-.03,za=z+T+.02,zb=z+d-T-.02,a=-2.7,b=2.7,m=z+6.6
   recipe('interior',false,()=>{
    const f2=F
    stud(f2,'z',a,-zb,-za,H,[-(z+2),-(m+2.4)].map(v=>v),seed);if(!level){stud(f2,'z',b,-zb,-za,H,[-(z+2)],seed+1);stud(f2,'x',m,x0,a-.06,H,[],seed+2)}
    else stud(f2,'x',m,b+.0,x1,H,[],seed+4)
    const D=(at,side)=>({side,at,width:1})
    if(!level){
     room(f2,g,report,'Office',x0,za,a-.06-x0,m-.06-za,[D(z+2-za,1)],[{side:0,at:(a-x0)/2,width:1.2,sill:.9}])
     room(f2,g,report,'Study',x0,m+.06,a-.06-x0,zb-m-.06,[D(2.34,1)],[{side:2,at:2,width:1.2,sill:.9}])
     floorTiles(f2,a+.06,b-.06,za,zb,0x3f4a4d,0xd8d0bd,.72)
     put(f2,'till',-.4,m+1.7,0,{w:3,c:0x3d2c22});f2.text('RECEPTION',0,2.5,zb-.05,.26,brass,1,4);both(s=>{put(f2,'plant',s*2.2,za+.4,0,{size:.6});put(f2,'picture',s*(b-.09),m-1.6,s>0?1:3,{w:1.2,h:.9})});put(f2,'bench',-1.9,m-1.7,3)
     flight(f2,st.x,st.z,4.23,true,false);strip(f2,0,H,m-2);strip(f2,0,H,m+3);strip(f2,st.x-1.4,H,za+2)
     put(f2,'clock',0,zb-.02,0)
    }else{
     flight(f2,st.x,st.z,4.23,false,true)
     room(f2,g,report,'Office',x0,za,a-.06-x0,zb-za,[D(z+2-za,1),D(m+2.4-za,1)],[{side:0,at:2,width:1.2,sill:.75}])
     // The council chamber: a horseshoe of desks before the mayor's chair.
     const cx=(a+x1)/2-.6;bell.carpet(f2.sub(-.4,.013,z+3.2),5.6,5.2,0x23464a);put(f2,'meeting',-1,z+3.6,0);put(f2,'meeting',1.6,z+3.6,0)
     for(let i=0;i<4;i++)put(f2,'armchair',-1.6+i*1.1,z+1.1,2);f2.b(0,.0,m+3.4,4.4,.2,2.6,0x7a4a2c,wood);put(f2,'desk',0,m+3.3,2,{},.21);both(s=>{f2.b(s*1.9,.2,zb-.5,.05,2.3,.05,brass,metal);f2.b(s*1.9+.2,1.3,zb-.5,.42,1.05,.03,s>0?0xb3262a:0x24428a,wood)})
     for(const x of [-1,1.4,3.6])strip(f2,x,H,z+3.6,1.4,.4);strip(f2,0,H,m+3)
    }
   })()
  }
  y+=H+.18
 }
 // Portico: four columns under a pediment, standing in front of the doors.
 const F=f.owner(0,0),P=6.6;slab(F,P+.6,z,null,C.stone);both(s=>{column(F.sub(s*3,0,.55),4.05,C.stone);column(F.sub(s*1.25,0,.55),4.05,C.stone)})
 F.b(0,4.05,z/2+.05,P,.34,z-.12,C.stone);F.b(0,4.39,z/2+.02,P+.3,.14,z-.04,tint(C.stone,8));slope(F,0,4.53,z/2+.04,P+.2,1.15,z-.1,.1,z-.1,tint(C.stone,3));proud(F.sub(0,4.62,.1),0,.12,.6,.5,.08,0x9c3034);sign(F,title||'Town Hall',0,4.1,.24,0x5a4a30,P-.6,.08);strip(F,0,4.05,1)
 // Roof, clock tower and flag.
 const R=f.owner(0,2).sub(0,y,z);R.b(0,-.18,d/2,w+.02,.2,d+.02,0xa39c8c);for(const [x,zz,t,l] of [[0,0,0,w],[0,d,2,w],[w/2,d/2,3,d],[-w/2,d/2,1,d]]){const W=R.sub(x,0,zz,t);repeat(l,.36,u=>W.b(u,.14,.16,.15,.46,.15,C.stone));W.b(0,.02,.16,l,.12,.3,C.stone);W.b(0,.6,.16,l,.12,.34,tint(C.stone,6))}
 pitched(R.sub(0,.02,d/2),w-1.6,d-1.6,2.2,{hip:true,over:0,tile:0x55616a,seed});bell.clockTower(R.sub(0,1.1,4.4))
 R.b(0,10,4.4,.05,3,.05,chalk,metal);R.b(.55,12.1,4.4,1.05,.66,.03,0x24428a,wood);R.b(.55,12.38,4.4,1.05,.12,.04,chalk,wood);R.b(.55,12.1,4.4,.14,.66,.04,chalk,wood);R.b(.55,12.41,4.4,1.05,.06,.045,0xb3262a,wood);R.b(.55,12.1,4.4,.07,.66,.045,0xb3262a,wood)
}

// ---- Police station ---------------------------------------------------------
const bars=recipe('cell bars',false,(f,w,h,doorAt)=>{repeat(w,.13,x=>{if(Math.abs(x-doorAt)>.46)f.b(x,0,0,.028,h,.028,0x4b5559,metal)});for(const y of [.1,1.05,2.2])f.b(0,y,0,w,.05,.045,0x4b5559,metal);f.leaf(doorAt,0,.9,{face:.02,shut:false},L=>{for(let i=0;i<7;i++)L.b((i-3)*.13,.05,0,.028,2.1,.028,0x59656a,metal);for(const y of [.06,1.05,2.1])L.b(0,y,0,.88,.05,.045,0x59656a,metal);L.b(.34,1,0,.14,.2,.08,steel,metal)})})
const bunk=recipe('bunk',true,f=>{f.b(0,.38,0,.8,.08,1.95,0x7f8785,metal);f.b(0,.46,0,.74,.1,1.85,0x3f5d6b,wood);f.b(0,.56,.72,.6,.09,.34,chalk,wood);both(s=>f.b(s*.36,0,0,.05,.38,1.8,0x6b7371,metal))})
function police(f,{w,floors,seed,C,interior,title},report){
 const d=11.6,z=.9,G={C,seed,mat:brick,head:'Stone lintel',win:{kind:'Metal strip'}},st={x:w/2-T-.72,z:z+3.6};let y=0
 for(let level=0;level<floors;level++){
  const F=f.owner(0,level).sub(0,y,0),H=2.92,g={...G,level,h:H},door=-w/2+4.1
  slab(F,w,d,level?stairSpace(st.x,st.z):null,0xa9a498,z)
  const xs=spread(w,5,.5);box(F,w,d,H,g,{z,front:level?wins(xs,1.75,.85,1.45):[{x:door,door:'Canopy'},...wins(xs.filter(x=>Math.abs(x-door)>1.9),1.75,.85,1.45)],back:level?wins(spread(w,4),1.5,.95,1.35):wins(spread(w,4),.7,1.75,.6,{head:'Concrete'}),left:wins([-2,2.4],1.4,.95,1.35),right:wins(level?[-3.6]:[],1.2,.95,1.35),paint:0xd4d8d3,
   dress:(W,holes)=>{course(W.sub(0,H-.16,0),w-.01,C,seed);if(level===floors-1)cornice(W.sub(0,H-.3,0),w-.01,'Coping',C);quoins(W,w,H-.2,C,seed)}})
  if(!level){
   const W=F.sub(0,0,z);proud(W,1.4,2.36,7.4,.46,.12,0x1c3f7c,metal);sign(W,title||'Police',1.4,2.44,.3,0xf3f6fb,6.6,-.15)
   both(s=>{const a=W.sub(door+s*1.15,0,-.42);a.b(0,0,0,.09,2.3,.09,ink,metal);a.b(0,2.3,0,.34,.05,.34,ink,metal);a.b(0,2.35,0,.28,.36,.28,0x2f62c4,lamp);a.b(0,2.71,0,.36,.07,.36,ink,metal)});F.b(door,0,z/2,3,.05,z-.1,0xb5afa4)
   const nb=W.sub(-w/2+1.2,1.1,0);proud(nb,0,0,.95,.9,.08,0x24428a,wood);for(let i=0;i<4;i++)proud(nb,-.2+.4*(i%2),.1+.4*(i>>1),.32,.32,.095,[chalk,0xf1dc8a,0xe9e3d3,0xd9e4ea][i],wood)
  }
  if(interior!=='Empty')recipe('interior',false,()=>{
   const x0=-w/2+T+.03,x1=w/2-T-.03,za=z+T+.02,zb=z+d-T-.02,m=z+7.1,c=st.x-.98,D=(at,side)=>({side,at,width:1})
   if(!level){
    stud(F,'x',m,x0,x1,H,[c-.9],seed);stud(F,'z',c,-(st.z+4.5),-(st.z-.05),H,[],1);const mid=1.2
    stud(F,'z',mid,-m,-za,H,[-(m-1)],seed+3)
    floorTiles(F,x0,mid-.06,za,m-.06,0x5d6b70,0xc9cfcb,.8);put(F,'till',door-.3,m-1.9,0,{w:3.4,c:0x23426e});F.text('ENQUIRIES',door-.3,2.25,m-.1,.2,0x23426e,1,6);for(let i=0;i<3;i++)put(F,'bench',x0+.45,za+1.3+i*1.9,3);put(F,'plant',mid-.5,za+.4,0,{size:.5});put(F,'whiteboard',-3,m-.09,0);strip(F,-3,H,z+3);strip(F,door,H,z+5.4)
    room(F,g,report,'Office',mid+.06,za,c-.12-mid,m-.06-za,[D(m-1-za,3),D(c-.9-mid-.06,2)],[{side:0,at:1.6,width:1.75,sill:.85}])
    // Three cells along the back, with a corridor in front of them.
    floorTiles(F,x0,x1,m+.06,zb,0x8d918c,0xa3a7a1,1);const n=3,cw=(x1-x0)/n,cz=m+1.55;for(let i=0;i<n;i++){const K=F.sub(x0+(i+.5)*cw,0,cz);if(i)stud(F,'z',x0+i*cw,-zb,-cz,H,[],1);bars(K,cw-.1,H-.02,cw/2-.7);bunk(F.sub(x0+i*cw+.55,.013,zb-1.05));put(F,'toilet',x0+(i+1)*cw-.5,zb-.35,0);strip(F,x0+(i+.5)*cw,H,zb-1,.7)}
    flight(F,st.x,st.z,3.1,floors>1,false)
   }else{
    stud(F,'x',m,x0,x1,H,[c-.9,-3],seed+level);stud(F,'z',c,-m,-(z+T),H,[-(z+2)],2)
    room(F,g,report,'Office',x0,za,c-.06-x0,m-.06-za,[D(z+2-za,1),D(-3-x0,2),D(c-.9-x0,2)],xs.slice(0,4).map(x=>({side:0,at:x-x0,width:1.75,sill:.85})).filter(v=>v.at<c-x0-1))
    room(F,g,report,'Kitchen diner',x0,m+.06,-.2-x0,zb-m-.06,[D(-3-x0,0)],[{side:2,at:2,width:1.5,sill:.95}]);stud(F,'z',-.14,-zb,-m,H,[],5);room(F,g,report,'Office',-.08,m+.06,x1+.08,zb-m-.06,[D(c-.9+.08,0)],[{side:2,at:2,width:1.5,sill:.95}])
    flight(F,st.x,st.z,3.1,level+1<floors,true)
   }
  })()
  y+=3.1
 }
 const R=f.owner(0,floors).sub(0,y,0);flatRoof(R,w,d,C,{z,seed});R.b(-w/2+1.4,.07,z+d-1.4,.08,5.2,.08,steel,metal);for(const [h,l] of [[2.6,1.4],[3.6,1.1],[4.6,.8]])R.b(-w/2+1.4,h,z+d-1.4,l,.05,.05,steel,metal);R.b(-w/2+1.4,.07,z+d-1.4,.6,.1,.6,0x9c988d)
}

// ---- Fire station -----------------------------------------------------------
const kit=recipe('fire kit',true,(f,i)=>{f.b(0,1.75,.02,.8,.05,.1,oak,wood);both(s=>{f.b(s*.2,1.0,-.06,.3,.72,.16,i%2?0x2a2f31:0xb98a3a,wood);f.b(s*.2,1.2,-.145,.3,.05,.01,0xe4e36a,7);f.b(s*.2,1.78,-.06,.28,.18,.28,i%2?0xe0c531:0xe9e6d8,metal);f.b(s*.2,0,-.12,.11,.32,.28,ink,wood)});f.b(0,0,.04,.82,1.92,.06,0x8b8f8c,metal)})
const hose=recipe('hose reel',true,f=>{for(let i=0;i<3;i++){f.b(0,.12+i*.62,0,.52,.52,.16,[0xb8392c,0xd6b94a,0xb8392c][i],wood);f.b(0,.28+i*.62,-.09,.2,.2,.05,steel,metal)}both(s=>f.b(s*.28,0,0,.05,2,.2,iron,metal))})
function fire(f,{w,seed,C,interior,title},report){
 const d=13,H0=4.5,H1=2.92,ow=4.6,G={C,seed,mat:brick,head:'Stone lintel',win:{kind:'Metal strip'}},n=Math.max(2,Math.floor((w-ow)/4.4)),bw=(w-ow-.3)/n,B0=-w/2+ow,st={x:-w/2+T+.72,z:5.1}
 const F=f.owner(0,0),g={...G,level:0,h:H0},bays=Array.from({length:n},(_,i)=>({x:B0+(i+.5)*bw,w:Math.min(3.8,bw-.55),h:3.75,bay:true}))
 slab(F,w,d,null,0x9d998f)
 box(F,w,d,H0,g,{front:[{x:-w/2+2.9,door:'Canopy'},{x:-w/2+1.2,w:1,sill:1,h:1.4},...bays],back:[...bays.map(v=>({x:-v.x,w:2.6,sill:2.2,h:1.3})),{x:w/2-2.2,w:1.4,sill:1,h:1.4}],left:wins([-3.6,3.9],1.4,1,1.5),right:wins([-3.5,0,3.5],1.8,2.2,1.3),paint:0xdadcd2,
  dress:(W,holes)=>{course(W.sub(0,H0-.16,0),w-.01,C,seed);both(s=>proud(W,s*(w/2-.22),0,.42,H0-.1,.07,C.stone));for(let i=0;i<=n;i++)proud(W,B0+i*bw,0,.34,H0-.2,.09,C.stone)}})
 const S=F.sub(B0+(w-ow)/2,0,0);proud(S,0,H0-.72,7.6,.5,.14,0xb3262a,metal);sign(S,title||'Fire Station',0,H0-.63,.33,chalk,6.8,-.17)
 const K=f.owner(0,1).sub(0,H0+.18,0),g1={...G,level:1,h:H1},xs=spread(w,6,.5);slab(K,w,d,stairSpace(st.x,st.z))
 box(K,w,d,H1,g1,{front:wins(xs,1.8,.8,1.5),back:wins(spread(w,5),1.5,.95,1.35),left:wins([-4.2],1.3,.95,1.35),right:wins([-3.2,2.6],1.5,.95,1.35),paint:0xd9d8c8,dress:W=>cornice(W.sub(0,H1-.3,0),w-.01,'Coping',C)})
 flatRoof(f.owner(0,2).sub(0,H0+H1+.36,0),w,d,C,{seed})
 // The drill tower, where hoses hang to dry.
 for(let k=2;k<5;k++){const L=f.owner(0,k).sub(w/2-1.9,H0+.18+(k-1)*3.1,d-3.6),x=3.4;if(k===2)L.b(0,.0,x/2,x,.1,x,0x9c988d);for(const [a,b,t] of [[0,0,0],[0,x,2],[x/2,x/2,3],[-x/2,x/2,1]])wall(L.sub(a,0,b,t),t%2?x-2*T:x,3.1,[{x:0,w:1.1,sill:1,h:1.5,...(t===2?{open:true}:{})}],{...G,seed:seed+k+t,level:k,win:{kind:'Metal strip'}},{paint:0});L.b(0,2.95,x/2,x-.62,.1,x-.62,oak,wood)}
 {const L=f.owner(0,5).sub(w/2-1.9,H0+.18+4*3.1,d-3.6);L.b(0,0,1.7,3.7,.16,3.7,C.stone);both(s=>{railing(L.sub(0,.16,s>0?3.35:.05),3.4,1,0xb3262a);railing(L.sub(s*1.68,.16,1.7,1),3.3,1,0xb3262a)});L.b(0,.16,1.7,.1,3,.1,steel,metal);L.b(0,3.1,1.7,.2,.2,.2,0xd8322c,lamp)}
 if(interior==='Empty')return
 recipe('interior',false,()=>{
  const x0=-w/2+T+.03,x1=w/2-T-.03,za=T+.02,zb=d-T-.02,p=B0-.1,D=(at,side)=>({side,at,width:1})
  stud(F,'z',p,-zb,-za,H0,[-2.4,-(zb-1.6)],seed)
  floorTiles(F,p+.06,x1,za,zb,0x7d8180,0x888c8a,1.9);for(let i=0;i<=n;i++)F.b(B0+i*bw,.012,d/2,.12,.006,d-2.4,0xe3bd35)
  for(let i=0;i<n*2;i++)kit(F.sub(B0+.9+i*(w-ow-1.6)/(n*2),.013,zb-.1),i);for(let i=0;i<4;i++)hose(F.sub(x1-.14,.013,1.6+i*1.5,1));for(const b of bays)for(const z of [3,7,10.6])strip(F,b.x,H0,z,1.6,.4)
  F.b(B0+.7,0,5.2,.08,H0+2.4,.08,brass,metal);F.b(B0+.7,0,5.2,.9,.12,.9,0x2d4f7c,wood)
  room(F,{...g,h:H0},report,'Office',x0,za,p-.06-x0,st.z-.5-za,[D(2.4-za,1),D(p-1.1-x0,2),{side:0,at:-w/2+2.9-x0,width:1.24,open:true,deep:1.2}],[]);stud(F,'x',st.z-.44,x0,p-.06,H0,[p-1.1],seed);flight(F,st.x,st.z,H0+.18,true,false);strip(F,p-1.2,H0,8);put(F,'cooler',p-.4,9,1)
  flight(K,st.x,st.z,3.1,false,true);const a=-w/2+T+1.6,m=6.5
  stud(K,'z',a+.06,-zb,-za,H1,[-(st.z-1.3)],seed);stud(K,'x',m,a+.12,x1,H1,[a+2,4],seed+1);stud(K,'z',1,-m,-za,H1,[-1.6],3);stud(K,'z',1.6,-zb,-m,H1,[-(m+1.4)],4)
  room(K,g1,report,'Kitchen diner',a+.12,za,.94-a-.12,m-.06-za,[D(st.z-1.3-za,3),D(1.6-za,1),D(2-.12,2)],[{side:0,at:2,width:1.8,sill:.8}])
  room(K,g1,report,'Living room',1.06,za,x1-1.06,m-.06-za,[D(1.6-za,3),D(4-1.06,2)],[{side:0,at:2,width:1.8,sill:.8}])
  room(K,g1,report,'Bedroom',a+.12,m+.06,1.54-a-.12,zb-m-.06,[D(2-.12,0),D(1.4-.06,1)],[{side:2,at:2,width:1.5,sill:.95}])
  room(K,g1,report,'Office',1.66,m+.06,x1-1.66,zb-m-.06,[D(4-1.66,0),D(1.4-.06,3)],[{side:2,at:2,width:1.5,sill:.95}])
 })()
}

// ---- Supermarket and garage shop --------------------------------------------
const freezer=recipe('freezer',true,(f,w,seed)=>{f.b(0,0,0,w,.85,.95,0xe3e6e4,metal);f.b(0,.12,-.48,w-.1,.1,.02,0x2f6fa5,metal);repeat(w-.2,.32,(x,i)=>{for(const z of [-.2,.16])f.b(x,.8,z,.26,.1,.28,accent(seed+i*3+(z>0?1:0)),wood)});f.b(0,.9,0,w-.06,.02,.85,0xa9cdd4,pane)})
const fridges=recipe('drinks fridge',true,(f,w,seed)=>{f.b(0,0,.05,w,2.1,.6,0x2f3638,metal);repeat(w,.75,(x,i,n)=>{const W=w/n;for(let j=0;j<4;j++){f.b(x,.18+j*.46,-.27,W-.08,.03,.06,steel,metal);for(let k=0;k<5;k++)f.b(x+(k-2)*.125,.21+j*.46,-.275,.085,.26,.06,accent(seed+i*7+j*3+(k>>1)),wood)}f.b(x,.1,-.32,W-.05,1.9,.015,lightGlass(11),pane);f.b(x+W/2-.06,.8,-.35,.03,.5,.03,steel,metal)});f.b(0,2.0,-.28,w-.1,.06,.04,ember,lamp)})
const checkout=recipe('checkout',true,(f,c)=>{f.b(0,0,0,.75,.85,2.4,0xd9dcd9,wood);f.b(0,.1,0,.78,.3,2.42,c,wood);f.b(0,.85,-.4,.6,.03,1.5,0x2b2f31,wood);f.b(.05,.85,.7,.4,.05,.4,steel,metal);f.b(.12,.88,.75,.05,.35,.05,iron,metal);f.b(.12,1.16,.72,.34,.26,.05,ink,metal);f.b(.12,1.18,.69,.3,.21,.01,0x8fc3d6,lit);for(let i=0;i<4;i++)f.b(-.1+.18*(i%2),.88,-.9+i*.3,.16,.16+.05*(i%3),.16,accent(i*5),wood);f.b(.34,0,-1,.05,2.3,.05,steel,metal);f.b(.34,2.3,-1,.3,.3,.12,c,lamp);f.b(-.75,.45,.7,.4,.06,.4,0x2f5d8a,wood);f.b(-.75,0,.7,.07,.45,.07,steel,metal)})
function store(f,{w,seed,C,interior,title,scheme},d,H,small){
 const z=small?1.2:2.6,D=d-z,B=brandOf(title)??{band:C.door,ink:chalk},F=f.owner(0,0),G={C,seed,mat:brick,level:0,h:H,win:{kind:'Metal strip'},head:'Concrete'},gw=small?w-1.6:w*.62,gx=small?0:-w*.08,door=gx+(small?0:gw*.18)
 slab(F,w,d,null,0xaaa69a)
 const pieces=[];{const a=gx-gw/2,b=gx+gw/2,l=door-1.05,r=door+1.05,h=small?2.7:3.1;for(const [p,q] of [[a,l-.2],[r+.2,b]]){const n=Math.max(1,Math.round((q-p)/4.2)),W=(q-p)/n;for(let i=0;i<n;i++)pieces.push({x:p+(i+.5)*W,w:W-.24,h,shop:true})}pieces.push({x:door,w:2.1,h,shop:true,doors:true})}
 box(F,w,D,H,G,{z,front:pieces,back:small?[]:[{x:w*.25,w:2.6,h:2.9,open:true}],left:small?[]:wins([-3,3],2,2.4,1),right:small?[]:wins([-3,3],2,2.4,1),paint:0xe2e2da,dress:W=>{const y=small?2.75:3.16,h=H-y-.1;proud(W,0,y,w+.02,h,.2,B.band,metal);proud(W,0,y-.06,w+.04,.07,.26,B.trim??B.ink,metal);proud(W,0,y+h,w+.04,.07,.26,B.trim??tint(B.band,-20),metal);sign(W,title||'Store',gx,y+h*.2,h*.62,B.ink,Math.min(w-1.5,9),-.23)}})
 glassLeaves(F,door,z+.14)
 // A canopy keeps the rain off the front.
 F.b(gx,small?2.62:2.98,z/2+.1,gw+.8,.1,z-.25,0xd9dcda,metal);F.b(gx,small?2.56:2.92,.2,gw+.8,.22,.12,B.trim??B.band,metal);const m=Math.max(2,Math.round(gw/5));for(let i=0;i<m;i++){const x=gx+(i-(m-1)/2)*(gw/(m-1||1));if(Math.abs(x-door)>.9)F.b(x,0,.35,.12,small?2.62:2.98,.12,steel,metal);strip(F,x*.9,small?2.62:2.98,z/2+.2,1,.3)}
 flatRoof(f.owner(0,1).sub(0,H+.18,0),w,D,C,{z,seed,lights:small?0:4,plant:small?1:3})
 if(!small)for(const x of [-w/6,w/6])for(const zz of [z+D*.34,z+D*.7]){F.b(x,0,zz,.24,H,.24,0xcfd2ce,metal|post);F.b(x,0,zz,.3,1.1,.3,B.band,wood)}
 if(!small){const W=F.sub(-w*.25,0,d,2);W.b(0,0,.12,2.6,.02,.2,screed);for(let i=0;i<10;i++)W.b(0,.02+i*.288,.16,2.6,.282,.05,tint(0x9aa3a5,(i%2)*8),metal);W.b(0,-.1,-.02,3,.5,.08,0xe3bd35)}
 if(interior==='Empty')return
 recipe('interior',false,()=>{
  const x0=-w/2+T+.03,x1=w/2-T-.03,za=z+T+.02,zb=d-T-.02;floorTiles(F,x0,x1,za,zb,0xc9ccc6,0xd6d8d1,1.2);F.b(0,H-.014,(za+zb)/2,x1-x0,.014,zb-za,0xefece2|plastered)
  if(small){
   put(F,'till',x1-1.5,za+2.2,1,{w:2.6,c:B.trim??B.band});put(F,'shelves',x1-.25,za+2.2,1,{wide:7,levels:4});fridges(F.sub(x0+2.2,.013,zb-.4),4,seed);fridges(F.sub(x0+6.4,.013,zb-.4),3,seed+4)
   for(let i=0;i<2;i++){const x=x0+1.9+i*2.7;put(F,'shelves',x,za+2.6,1,{wide:7,levels:3});put(F,'shelves',x+.5,za+2.6,3,{wide:7,levels:3});F.who('browse',x+1.25,0,za+2.3,3,{p:.45})}put(F,'cafe',x1-1.2,zb-1.2);for(const x of [-3,0,3])strip(F,x,H,(za+zb)/2)
   return
  }
  const aisles=Math.floor((w-6)/3.4),X=i=>-w/2+3.2+i*3.4,la=za+6,lb=zb-3.4,runs=Math.max(1,Math.floor((lb-la)/3.4))
  for(let i=0;i<aisles;i++)for(let k=0;k<runs;k++){const zz=la+(k+.5)*(lb-la)/runs;if(i===aisles-1){both(s=>freezer(F.sub(X(i)+s*.0,.013,zz+s*.8,1),1.5,seed+i*5+k+s));continue}put(F,'shelves',X(i)-.25,zz,1,{wide:9,levels:4});put(F,'shelves',X(i)+.25,zz,3,{wide:9,levels:4});both(s=>F.who('browse',X(i)+s*1.02,0,zz+((i+k)%2-.5)*1.1,s>0?3:1,{p:.34}));if((i*3+k)%5===0)F.who('cook',X(i)+1,0,zz-.9*((i+k)%2-.5),3,{as:'shop',p:.6})}
  for(let i=0;i<aisles;i++){const a=F.sub(X(i),0,la-.7);a.b(0,2.7,0,.03,H-2.7,.03,iron,metal);a.b(0,2.4,0,1.2,.36,.04,B.ink===0xf1f2f0?B.band:0x2f6f8c,metal);a.text(String(i+1),0,2.46,-.03,.24,chalk,1)}
  for(let i=0;i<4;i++)checkout(F.sub(x0+1.6+i*2.3,.013,za+2.7),B.trim??B.band)
  fridges(F.sub(-w*.2,.013,zb-.4),w*.5,seed);put(F,'till',w*.27,zb-1.6,0,{w:3.4,c:0xa8743c});F.text('BAKERY',w*.27,2.6,zb-.06,.34,0x8c5a24,1,6);put(F,'shelves',w*.27,zb-.3,0,{wide:9,levels:4})
  for(const x of [-w*.33,-w*.11,w*.11,w*.33])for(let k=0;k<4;k++)strip(F,x,H,za+2+k*(D-4)/3.4,1.8,.4)
 })()
}

// ---- The list ---------------------------------------------------------------
export const civics={
 'Parish church':{width:[10.5,13],w:11,depth:27.2,floors:3,scheme:27,note:'tower with bells and a spire, nave and chancel',draw:church,C:{wall:0xb3a992,relief:0x9c927c,stone:0xcfc6b2}},
 'Town hall':{width:[16,22],w:18,depth:15.4,floors:2,scheme:16,title:'Town Hall',note:'columns, council chamber and a clock tower',draw:townHall,C:{wall:0x9c5a45,relief:0x7e4537,stone:0xd8ceb6}},
 'Police station':{width:[13.5,20],w:15,depth:12.6,floors:2,most:3,scheme:26,title:'Police',note:'front desk, cells and offices',C:{wall:0xa8694f,relief:0x7d4a3b,stone:0xd6cdb9},draw:police},
 'Fire station':{width:[13.6,24],w:18,depth:13.1,floors:2,scheme:7,title:'Fire Station',note:'engine bays, mess rooms and a drill tower',draw:fire},
 Supermarket:{width:[20,34],w:26,depth:25,floors:1,scheme:8,title:'Tesco',note:'aisles, checkouts and a bakery',C:{wall:0xb58a6a,relief:0x7f5a47,stone:0xd5cfc0},draw:(f,s)=>store(f,s,25,4.7,false)},
 'Garage shop':{width:[10,16],w:12,depth:9.4,floors:1,scheme:14,title:'Shell',note:'the shop beside the pumps',draw:(f,s)=>store(f,s,9.4,3.7,true)}
}
// The pieces other buildings are made from too.
export const parts={slab,flight,stairSpace,wall,box,shopGlass,glassLeaves,flatRoof,pitched,stud,room,floorTiles,strip,sign,wins,spread,put,proud,span,column,T}
