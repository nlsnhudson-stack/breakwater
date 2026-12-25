// An airport: terminal, control tower and hangar, and what stands about on the
// apron and along the runway.
import {recipe} from './bell-frame.mjs'
import {recipes as bell,tint,accent} from './bell-recipes.mjs'
import {lightGlass} from './facades.mjs'
import {brandOf} from './brands.mjs'
import {parts} from './civic.mjs'
import {both,roll,repeat,ring} from './stone.mjs'
import {counter,seats,machine,lift} from './blocks.mjs'
import {curtain} from './towers.mjs'
import {O} from './outdoors.mjs'
const {floorTiles,strip,sign,put,proud,flight,T}=parts
const brick=3,metal=4,pane=5,wood=6,lit=7,lamp=32775,post=256,steel=0x89969d,ink=0x18232a,ember=0xffdb99,chalk=0xefe9d8,white=0xe4e3dc,yellow=0xe0b02f,navy=0x1d3b5c
const plates=(F,x0,x1,z0,z1,y,h,c,mat=0)=>{if(x1-x0<.05||z1-z0<.05)return;const nx=Math.max(1,Math.round((x1-x0)/11)),nz=Math.max(1,Math.round((z1-z0)/11));for(let i=0;i<nx;i++)for(let k=0;k<nz;k++)F.b(x0+(i+.5)*(x1-x0)/nx,y,z0+(k+.5)*(z1-z0)/nz,(x1-x0)/nx,h,(z1-z0)/nz,c,mat)}
// ---- Inside the terminal
const desk=recipe('check-in desk',true,(f,s)=>{f.b(-.5,0,0,1.5,1.05,.7,navy,wood);f.b(-.5,1.05,0,1.6,.05,.8,white,wood);f.b(-.8,1.1,.1,.4,.32,.05,ink,wood);f.b(.75,0,0,.9,.35,1.6,steel,metal);f.b(.75,.35,0,.8,.03,1.5,0x2b2e30,wood);if(s%3)f.b(.75,.38,-.2,.45,.6,.3,accent(s),wood)})
export const board=recipe('departure board',true,(f,w)=>{f.b(0,0,0,w,1.5,.14,ink,metal);f.b(0,1.28,-.08,w-.2,.14,.02,yellow,lit);for(let i=0;i<7;i++)for(let k=0;k<4;k++)f.b((k-1.5)*w*.235+(roll(i,k,3)-1)*.04,1.1-i*.155,-.08,w*(.1+roll(i*3,k,4)*.025),.085,.02,k===3&&i%3===1?0x7fd48a:0xf2d27a,lit)})
const scanner=recipe('security scanner',true,f=>{f.b(-1,0,0,1,.75,3.4,0x59646a,metal);f.b(-1,.75,.1,1,.75,1.3,0xc9cdc8,metal);f.b(-1,.75,-1.1,.8,.03,1,0x2b2e30,wood);f.b(-1,.75,1.25,.8,.03,.9,0x2b2e30,wood);f.b(-1,.78,1.2,.5,.25,.4,0x7a8b94,wood);both(s=>f.b(.6+s*.5,0,0,.12,2.1,.5,0xb9c2c2,metal));f.b(.6,2.1,0,1.12,.2,.5,0xb9c2c2,metal);f.b(.6,2.18,-.27,.2,.06,.04,0x6fe07a,lit)})
const carousel=recipe('baggage belt',true,(f,s)=>{f.b(0,0,0,9,.35,2.6,steel,metal);f.b(0,.35,0,8.6,.04,2.2,0x26292b,wood);f.b(0,.35,0,6,.45,.8,0xb9c2c2,metal);for(let i=0;i<9;i++){const x=(i-4)*.95;f.b(x,.39,i%2?.78:-.78,.55,.3+(roll(s,i,3))*.08,.35,accent(s+i),wood)}})
const gateDesk=recipe('gate desk',true,(f,s)=>{f.b(0,0,0,2,1.05,.6,navy,wood);f.b(0,1.05,0,2.1,.05,.7,white,wood);f.b(-.5,1.1,0,.4,.3,.05,ink,wood)})
function terminal(f,{w,floors,seed,C,interior,title}){
 const d=40,H=[5.6,5.6],F=f.owner(0,0),U=f.owner(0,1).sub(0,5.6,0),R=f.owner(0,2).sub(0,11.2,0),n=Math.round(w/10),q=w/n,back=20
 for(let i=0;i<n;i++)for(let k=0;k<4;k++)F.b((i+.5)*q-w/2,-.18,k*10+5,q,.18,10,0xa9a498);plates(U,-w/2,w/2,back,d,-.24,.24,0xa9a498)
 // Glass to the road and to the apron, solid ends.
 for(const [K,l] of [[F,0],[U,1]]){for(let i=0;i<n;i++){const x=(i+.5)*q-w/2,door=!l&&i%3===1;if(!door)curtain(K.sub(x,0,0),q,5.6,{glass:0x8fb4c0,frame:C.frame,band:l?.2:.5,pitch:q/4,seed:seed+i+l*9,blind:false});else{K.b(x,2.7,.12,q,2.9,.06,0x8fb4c0,pane);both(s=>K.b(x+s*(q/2-.9),0,.12,1.7,2.7,.06,0x8fb4c0,pane));for(const u of [-q/2+.05,-1.6,1.6,q/2-.05])K.b(x+u,0,.1,.12,5.6,.2,C.frame,metal);K.b(x,2.6,.1,q,.14,.22,C.frame,metal);K.b(x,2.75,-1.4,q-1,.18,3,white,metal);both(s=>K.b(x+s*(q/2-1),0,-2.6,.16,2.75,.16,steel,metal|post));sign(K,l?'':['Departures','Arrivals','Check-in'][(i/3|0)%3],x,3.05,.42,chalk,q-2,-.02)}
   curtain(K.sub(x,0,d,2),q,5.6,{glass:0x8fb4c0,frame:C.frame,band:l?.2:.9,pitch:q/4,seed:seed+i+l*9+40,blind:false})}
  both(s=>{const W=K.sub(s*w/2,0,d/2,s>0?3:1);for(let i=0;i<8;i++)for(let k=0;k<2;k++)W.b((i-3.5)*4.92,k*2.8,.15,4.9,2.8,.3,tint(C.wall,((i+k)%3)*3),metal)})
  for(let i=0;i<=n;i++){const x=Math.min(w/2-.7,Math.max(-w/2+.7,i*q-w/2));for(const z of l?[1.4,back+.5,30,d-1.2]:[1.4,back+.5,30,d-1.2])K.b(x,0,z,.6,5.6,.6,white,post)}}
 if(interior!=='Empty')recipe('interior',false,()=>{
  floorTiles(F,-w/2+.4,w/2-.4,.4,back,0xd9d7cd,0xc9c7bd,2);floorTiles(F,-w/2+.4,w/2-.4,back+1,d-.4,0x5e6f7c,0x647683,2);floorTiles(U,-w/2+.4,w/2-.4,back+.8,d-.4,0xb7a98f,0xaea086,2)
  // Check-in along the middle, with the boards over it.
  for(let i=0;i<n;i++){const x=(i+.5)*q-w/2,G=F.sub(x,.013,0);both(s=>desk(G.sub(s*q*.25,0,13.4,0),seed+i*2+s));G.b(0,0,15.2,q-1,.9,.5,steel,metal);G.b(0,.9,15.2,q-1.2,.03,.42,0x2b2e30,wood);G.b(0,2.8,14.6,q-.6,.7,.12,navy,metal);sign(G,['British Airways','EasyJet','Jet2','Virgin','Ryanair','KLM'][(i+seed)%6],0,2.95,.36,chalk,q-1.6,14.53);both(s=>G.b(s*(q/2-.6),2.2,14.6,.08,.62,.08,steel,metal));if(i%3===2){board(G.sub(0,2.9,7.8),q*.8);both(s=>G.b(s*q*.36,0,7.8,.1,2.9,.1,steel,metal))}
   if(i%3===0)both(s=>seats(G.sub(s*2.6,0,5,2),4,0x2f5a6b));else if(i%3===2){put(F,'plant',x,3,0,{size:.9});machine(F.sub(x+q*.35,.013,3.2,2),seed+i)}
   for(let k=0;k<4;k++)G.b((k-1.5)*q*.2,0,10.6-(k%2)*1.2,.07,1,.07,ink,metal)
   strip(F,x,5.36,30,q*.6,.4);strip(F,x,5.36,25,q*.4,.3);strip(F,x,5.36,36,q*.4,.3)}
  // Security, then the gates and their seats.
  for(let i=0;i<n;i++){const x=(i+.5)*q-w/2,G=F.sub(x,.013,0);if(i%3===1){both(s=>scanner(G.sub(s*2.4,0,back+2.2)))}else G.b(0,0,back+.5,q-.7,3,.14,tint(0xd9d2c2,i%2*4),wood)
   if(i%3===0)carousel(G.sub(0,0,back+5),seed+i);else both(s=>{seats(G.sub(s*q*.24,0,back+7.4,2),5,[0x2f5a6b,0x7a3a3a,0x3f6b57][i%3]);seats(G.sub(s*q*.24,0,back+10,0),5,[0x2f5a6b,0x7a3a3a,0x3f6b57][i%3])})
   if(i%2===0){gateDesk(G.sub(1.5,0,d-3.4),i);G.b(1.5,2.4,d-2.6,2.2,.8,.1,yellow,metal);sign(G,'Gate '+(i/2+1+seed%4),1.5,2.58,.4,ink,2,d-2.66);G.b(1.5,3.2,d-2.6,.08,2.15,.08,steel,metal)}}
  // The lounge upstairs looks over the hall one way and the jets the other.
  for(let i=0;i<n;i++){const x=(i+.5)*q-w/2,G=U.sub(x,.013,0);G.b(0,0,back+.12,q-.62,1.05,.05,0x9fc6cc,pane);G.b(0,1.05,back+.12,q,.07,.1,steel,metal);if(i%3===1&&i<n-1){const b=['Costa','WHSmith','Boots','Duty Free','Burger King'][(i/3+seed)%5|0];G.b(0,0,back+5.4,q-1.4,1,.7,tint(brandOf(b)?.c??navy,0),wood);G.b(0,1,back+5.4,q-1.2,.05,.8,white,wood);G.b(0,2.5,back+5,q-1,.7,.14,brandOf(b)?.c??navy,metal);both(s=>G.b(s*(q/2-.7),0,back+5,.14,2.5,.14,steel,metal));sign(G,b,0,2.66,.38,chalk,q-2,back+4.92);G.b(0,0,back+8,q-1.4,2.3,.4,0x8a5f3a,wood);for(let k=0;k<6;k++)G.b((k-2.5)*q*.13,1,back+7.7,.4,.35,.2,accent(seed+i+k),wood)}
   else{both(s=>{const t=G.sub(s*q*.24,0,back+6);t.b(0,0,0,.1,.7,.1,steel,metal);t.b(0,.7,0,1,.05,1,0x8a5f3a,wood);both(k=>{t.b(k*.85,0,0,.1,.45,.1,steel,metal);t.b(k*.85,.45,0,.5,.06,.5,[0x2f5a6b,0x7a3a3a][i%2],wood)})});seats(G.sub(0,0,back+15.5,0),6,0x4a5560);put(U,'plant',x+q*.36,back+12,0,{size:.7})}strip(U,x,5.4,back+9,q*.5,.4);strip(U,x,5.4,8,q*.5,.4)}
  both(s=>lift(F.sub(s*(w/2-1.2),0,back+3.6,s>0?3:1)));for(const s of [-1,1]){const x=s*w*.32;for(let i=0;i<20;i++)F.b(x-s*(4.4-i*.44),0,back-1.3,.46,(i+1)*.28,1.3,0x9a958a);both(k=>F.b(x-s*.2,1.4,back-1.3+k*.68,8.9,.05,.05,steel,metal))}
 })()
 // One long roof that rises to the road, on white ribs.
 const m=8;for(let i=0;i<n;i++)for(let k=0;k<m;k++){const z=-4+(k+.5)*(d+6)/m,y=Math.sin((1-k/m)*1.5)*1.7;R.b((i+.5)*q-w/2,y-.1,z,q+.004,.42,(d+6)/m+.02,k%3===1&&i%2?0x9fc3c9:tint(0xd9dad4,(k%2)*4),k%3===1&&i%2?pane:metal)}
 for(let i=0;i<=n;i++){const x=Math.min(w/2-.3,Math.max(-w/2+.3,i*q-w/2));for(let k=0;k<4;k++){const y=Math.sin((1-k*2/m)*1.5)*1.7;R.b(x,-.1,k*10+5,.3,Math.max(.3,y+.05),10,white,metal)}R.b(x,-.1,-1.9,.3,1.5,4.2,white,metal)}
 for(let i=0;i<n;i++){R.b((i+.5)*q-w/2,0,.2,q-.3,1.5,.06,0x8fb4c0,pane);if(i%2)R.b((i+.5)*q-w/2,.6,24,3,1.7,3,0xa9b0ae,metal)}
 const name=title||'Albion Airport';R.b(0,2,-3.4,name.length*2+2,.25,.3,C.frame,metal);sign(R,name,0,2.25,1.9,0xfff3d6,name.length*2,-3.5);both(s=>R.b(s*name.length*.8,2.2,-3.1,.16,2,.16,C.frame,metal))
}
function control(f,{w,seed,C,interior}){
 const d=12,F=f.owner(0,0);for(let l=0;l<2;l++){const K=f.owner(0,l).sub(0,l*3.3,0);plates(K,-w/2,w/2,0,d,-.18,.18,0xa9a498);for(const [x,z,t,len] of [[0,0,0,w],[0,d,2,w],[w/2,d/2,3,d-.4],[-w/2,d/2,1,d-.4]]){const W=K.sub(x,0,z,t),n=Math.round(len/2.6);for(let i=0;i<n;i++){const X=(i+.5)*len/n-len/2,door=!l&&!t&&i===(n>>1);if(door){W.b(X,2.3,.1,len/n,1,.2,C.wall,metal);continue}W.b(X,0,.1,len/n-.01,.9,.2,tint(C.wall,(i%2)*4));W.b(X,.9,.1,len/n-.1,1.5,.05,lightGlass((i+seed)%4?0:8),pane);W.b(X,2.4,.1,len/n-.01,.74,.2,tint(C.wall,(i%2)*4))}}both(s=>both(q=>K.b(s*(w/2-.5),0,d/2+q*(d/2-.5),.4,3.3,.4,white,post)));if(interior!=='Empty')recipe('interior',false,()=>{both(s=>{put(K,'desk',s*w*.3,3.4,0);put(K,'filing',s*w*.3,d-1.2,0)});strip(K,-w*.3,3.12,3,1.6,.3);strip(K,w*.3,3.12,3,1.6,.3)})()}
 F.b(0,2.45,-.7,3,.14,1.4,white,metal);sign(F,'Air Traffic Control',0,2.7,.26,0x1d3b5c,5,-.02)
 // The shaft, a room at a time, and the glass cab on top.
 const c=[0,d/2],hs=5.2,levels=6;for(let l=0;l<levels;l++){const K=f.owner(0,2+l).sub(c[0],6.6+l*hs,c[1]);for(let t=0;t<4;t++){const a=K.sub(0,0,0,t);a.b(0,0,-2.6,4.2,hs,.4,tint(C.shaft,(l%2)*4),post);a.b(-2.35,0,-2.35,.7,hs,.7,tint(C.shaft,6),post);if(t%2)a.b(0,1.2,-2.84,.8,hs-2,.1,0x7fa3ad,pane)}K.b(0,0,0,5,.2,5,0xa9a498);K.b(0,.2,0,1.8,hs-.2,1.8,0x8f9698,metal)}
 const K=f.owner(0,2+levels).sub(c[0],6.6+levels*hs,c[1]);for(let i=0;i<3;i++)ring(K,3.4+i*.9,3.2+i*.9,.45,tint(C.shaft,i*4),0,{y:i*.45,step:.8});ring(K,6.6,6.6,.35,0xb9b5a8,0,{y:1.35,step:.8});ring(K,6.6,.25,1,C.wall,metal,{y:1.7,step:.8});ring(K,6.4,.12,2.3,0x6f9db4,pane,{y:2.7,step:.8});for(let i=0;i<12;i++){const a=(i+.5)/12*Math.PI*2;K.b(Math.sin(a)*6.35,1.7,Math.cos(a)*6.35,.22,3.4,.22,white,metal)}ring(K,7.2,7.2,.4,white,metal,{y:5,step:.8});ring(K,3,3,.8,C.wall,metal,{y:5.4,step:.8})
 if(interior!=='Empty')recipe('interior',false,()=>{for(let t=0;t<4;t++){const a=K.sub(0,1.7,0,t);a.b(0,0,-4.7,4.6,.85,.9,0x3a4a52,wood);for(let i=0;i<4;i++){a.b((i-1.5)*1.1,.85,-4.9,.9,.5,.08,ink,wood);a.b((i-1.5)*1.1,.9,-4.84,.8,.4,.02,[0x3fa05a,0x2f6f9a][i%2],lit)}a.b(1,0,-3.4,.5,.45,.5,ink,wood);a.b(1,.45,-3.2,.5,.55,.08,ink,wood)}K.b(0,4.86,0,2,.12,2,ember,lamp)})()
 K.b(0,6.2,0,.24,6,.24,steel,metal);K.b(0,9,0,2.6,.12,.12,steel,metal);K.b(0,12.2,0,.3,.4,.3,0xff4a3a,lamp);K.b(1.8,6.2,0,.12,3,.12,steel,metal);const r=K.sub(-1.6,6.2,0);r.b(0,0,0,.3,1,.3,steel,metal);r.b(0,1,0,3.4,.8,.3,yellow,metal)
}
function hangar(f,{w,seed,C,interior,title}){
 const d=46,H=13,F=f.owner(0,0),U=f.owner(0,1),R=f.owner(0,2);plates(F,-w/2,w/2,0,d,-.18,.18,0x9a9890)
 for(const [x,z,t,len] of [[0,d,2,w],[w/2,d/2,3,d-.5],[-w/2,d/2,1,d-.5]]){const n=Math.round(len/3);for(const [K,y] of [[F,0],[U,H/2]]){const W=K.sub(x,y,z,t);for(let i=0;i<n;i++){const X=(i+.5)*len/n-len/2;W.b(X,0,.12,len/n-.01,H/2,.18,tint(C.wall,((i*2+(y?1:0))%3)*4),metal);if(y&&i%2)W.b(X,3,-.0,len/n-.5,1.6,.1,0x9fc3c9,pane)}}}
 for(let i=0;i<=5;i++)both(s=>{const z=.6+i*(d-1.2)/5;F.b(s*(w/2-.5),0,z,.5,H/2,.5,steel,post|metal);U.b(s*(w/2-.5),H/2,z,.5,H/2,.5,steel,post|metal)})
 // The doors stand open at the sides, and the name is over the way in.
 both(s=>{for(let i=0;i<3;i++){F.b(s*(w/2-2.2-i*.7),0,-.2-i*.28,4.2,10.2,.2,tint(C.door,i*5),metal);for(let k=0;k<3;k++)F.b(s*(w/2-2.2-i*.7),2+k*3,-.32-i*.28,3.6,.12,.05,tint(C.door,-12),metal)}});U.b(0,10.2,.2,w,2.8,.4,C.wall,metal);sign(U,title||'Hangar',0,10.7,1.7,chalk,w*.8,-.02);U.b(0,10.05,-.4,w,.16,1.3,steel,metal)
 const m=7;for(let i=0;i<m;i++)both(s=>{const a=i/m,x=s*(1-(i+.5)/m)*w/2,y=H+Math.sin(a*Math.PI/2)*3.6;for(let k=0;k<4;k++)R.b(x,y-.3,(k+.5)*d/4,w/2/m+.02,.75,d/4,tint(0xa9b0ae,((i+k)%3)*4),metal)});for(let k=0;k<=5;k++){const z=.6+k*(d-1.2)/5;R.b(0,H-.5,z,w-.4,.36,.3,steel,metal);for(let i=-3;i<=3;i++)R.b(i*w*.13,H-.14,z,.16,Math.cos(i/3.6*Math.PI/2)*3.3,.16,steel,metal)}for(const z of [0,d])for(let i=0;i<m;i++)both(s=>{const x=s*(1-(i+.5)/m)*w/2;R.b(x,H-.02,z+(z?-.15:.15),w/2/m,Math.sin(i/m*Math.PI/2)*3.6-.0+.02,.2,C.wall,metal)})
 if(interior!=='Empty')recipe('interior',false,()=>{for(let i=0;i<5;i++)for(const x of [-w*.3,0,w*.3]){R.b(x,H-.9,5+i*9,1.1,.4,1.1,ember,lamp)}for(let i=0;i<Math.round(w/5);i++){const x=(i+.5)*5-w/2;F.b(x,0,d-1.2,2.2,1,.8,0xb3262a,metal);F.b(x,1,d-1.2,2.3,.06,.9,steel,metal);F.b(x,1.6,d-.6,2.4,1.1,.06,0x4a5a62,metal);for(let k=0;k<5;k++)F.b(x+(k-2)*.4,1.8,d-.66,.08,.6,.05,accent(seed+i+k),metal)}both(s=>{for(let i=0;i<4;i++){const z=9+i*9;F.b(s*(w/2-1.8),0,z,1.4,1.7,3,[0x2f5a6b,0xc98a2a][i%2],metal);F.b(s*(w/2-1.8),1.7,z,1.2,.5,1.4,0x8a5f3a,wood)}F.b(s*(w*.24),.004,d/2,.2,.01,d-6,yellow)})})()
}
export const flying={
 'Airport terminal':{width:[60,110],w:100,depth:40,floors:2,scheme:3,title:'Albion Airport',note:'check-in hall, security, gates and a lounge over the apron',draw:terminal,C:{wall:0xc9ccc8,frame:0x3b4449,stone:0xd2d0c6}},
 'Control tower':{width:[14,22],w:16,depth:12,floors:9,scheme:3,note:'glass cab forty metres up',draw:control,C:{wall:0xcfcdc3,shaft:0xc4c1b5,stone:0xd2d0c6}},
 Hangar:{width:[36,70],w:56,depth:46,floors:2,scheme:3,title:'Hangar',note:'room for an airliner, doors open',draw:hangar,C:{wall:0x9fb0b6,door:0x4a6f86,stone:0xc9c6ba}}
}
// ---- What stands about outside
const jetBridge=recipe('air bridge',false,(f,{len=22}={})=>{const n=Math.round(len/5.5),q=len/n;for(let i=0;i<n;i++){const z=-(i+.5)*q;f.b(0,4.4,z,3,.22,q,0x8f9698,metal);f.b(0,7,z,3.1,.22,q,white,metal);both(s=>{f.b(s*1.45,4.62,z,.1,.9,q,white,metal);f.b(s*1.45,5.52,z,.06,1.1,q-.2,0x9fc6cc,pane);f.b(s*1.45,6.6,z,.1,.4,q,white,metal);f.b(s*1.45,5.5,z-q/2+.1,.14,1.1,.2,steel,metal)})}f.b(0,4.3,-len-1.6,4.2,2.9,3.2,navy,metal);f.b(0,4.4,-len-3.3,3.4,2.5,.3,ink,wood);both(s=>{f.b(s*.9,-.1,-len*.72,.5,4.5,.5,steel,metal);f.b(s*.9,-.1,-len*.72,.9,.9,1.2,ink,wood)});f.b(0,1,-len*.72,2.4,.4,.5,yellow,metal);f.b(0,-.1,-.6,1.4,4.5,1.2,0xb9b5a8)})
const sock=recipe('windsock',false,f=>{f.b(0,-.1,0,.8,.5,.8,0xb9b5a8);for(let i=0;i<4;i++)f.b(0,.4+i*1.9,0,.18-i*.02,1.9,.18-i*.02,i%2?0xd8322c:white,metal);for(let i=0;i<6;i++)f.b(.35+i*.5,7.2-i*.1,0,.52,.9-i*.09,.9-i*.09,i%2?white:0xe8632a,wood);f.b(0,8,0,.3,.24,.3,0xff4a3a,lamp)})
const edge=recipe('runway light',false,(f,{c=0xfff2cc}={})=>{f.b(0,-.05,0,.34,.12,.34,0x4a5054,metal);f.b(0,.07,0,.1,.2,.1,yellow,metal);f.b(0,.27,0,.24,.18,.24,c,lamp)})
const approach=recipe('approach lights',false,(f,{w=9}={})=>{both(s=>f.b(s*w*.32,-.4,0,.16,2.2,.16,0xd8322c,metal));f.b(0,1.8,0,w,.16,.16,0xd8322c,metal);repeat(w,1.5,x=>f.b(x,1.96,0,.3,.26,.3,0xfff6dd,lamp))})
const mark=recipe('taxiway sign',false,(f,{title='A',c=yellow}={})=>{const w=1+title.length*.5;both(s=>f.b(s*w*.35,-.05,0,.1,.45,.1,steel,metal));f.b(0,.4,0,w,.9,.3,c,metal);both(s=>{const g=f.sub(0,0,0,s>0?0:2);sign(g,title,0,.56,.58,c===yellow?ink:chalk,w-.2,-.17)})})
const bags=recipe('baggage train',true,(f,{seed=1}={})=>{f.b(0,.3,-3.1,1.4,.7,2.2,yellow,metal);f.b(0,1,-2.7,1.3,.9,.9,0x3a4a52,pane);f.b(0,1.9,-2.7,1.4,.1,1.1,white,metal);both(s=>both(q=>f.b(s*.62,0,-3.1+q*.7,.24,.5,.5,ink,wood)));f.b(0,.42,-.0,.1,.1,8,steel,metal);for(let i=0;i<2;i++){const z=-.4+i*2.9;f.b(0,.4,z,1.5,.14,2.4,0x738493,metal);both(s=>both(q=>f.b(s*.6,0,z+q*.8,.2,.42,.42,ink,wood)));both(s=>f.b(s*.72,.54,z,.05,.5,2.4,0x83929b,metal));for(let k=0;k<4;k++)f.b(((k%2)-.5)*.62,.54,z+(k>>1?.55:-.55),.56,.5+roll(seed,k+i*4,3)*.14,.9,accent(seed+k+i*3),wood)}})
const stairs=recipe('air stairs',true,f=>{for(let i=0;i<14;i++)f.b(0,.5+i*.19,2.6-i*.36,1.5,.2,.4,0xb9c2c2,metal);both(s=>{for(let i=0;i<7;i++)f.b(s*.78,.6+i*.38,2.45-i*.72,.07,1.25,.76,white,metal);both(q=>f.b(s*.8,0,q*1.7,.3,.7,.7,ink,wood))});f.b(0,.42,0,1.7,.2,5.4,yellow,metal);f.b(0,.6,-2.1,1.3,2.4,.3,steel,metal);f.b(0,3,-2.6,1.7,.14,1.1,0xb9c2c2,metal)})
const fuel=recipe('fuel tank',false,(f,{seed=1}={})=>{for(let i=0;i<3;i++)ring(f,5,1.15,2.6,tint(white,(i%2)*5),metal,{y:-.1+i*2.6,step:.5});ring(f,5.1,5.1,.3,tint(white,-6),metal,{y:7.7,step:.7});ring(f,5.06,1.15,.5,0xd8322c,metal,{y:6,step:.7});for(let i=0;i<16;i++)f.b(5.3,.3+i*.48,0,.1,.06,.7,steel,metal);both(s=>f.b(5.3,-.1,s*.35,.08,8.6,.08,steel,metal));f.b(0,-.1,-5.6,.3,.9,1.6,steel,metal)})
const radar=recipe('radar',false,f=>{for(let l=0;l<4;l++){both(s=>both(q=>f.b(s*(1.9-l*.25),-.1+l*3,q*(1.9-l*.25),.2,3.02,.2,0xd8322c,metal)));both(s=>{f.b(0,2.8+l*3,s*(1.8-l*.25),4-l*.5,.14,.14,white,metal);f.b(s*(1.8-l*.25),2.8+l*3,0,.14,.14,4-l*.5,white,metal)})}f.b(0,11.9,0,3.4,.3,3.4,steel,metal);f.b(0,12.2,0,.6,1.4,.6,steel,metal);for(let i=0;i<5;i++)f.b((i-2)*1.6,13.2,Math.abs(i-2)*-.3,1.62,2.2,.16,0xe8632a,metal);f.b(0,13.5,-1.4,.3,.3,1.6,steel,metal);f.b(0,15.6,0,.3,.3,.3,0xff4a3a,lamp)})
const cone=recipe('barrier cones',true,f=>{for(let i=0;i<4;i++){const x=(i-1.5)*1.6;f.b(x,0,0,.45,.05,.45,ink,wood);f.b(x,.05,0,.3,.25,.3,0xe8632a,wood);f.b(x,.3,0,.22,.15,.22,chalk,wood);f.b(x,.45,0,.13,.25,.13,0xe8632a,wood)}f.b(0,.62,0,4.8,.03,.03,chalk,wood)})
const G='Airport'
export const airside={airBridge:O(G,'Air bridge',jetBridge,{len:22},{range:{len:[11,28,1]}}),windsock:O(G,'Windsock',sock),runwayLight:O(G,'Runway light',edge),taxiLight:O(G,'Taxiway light',f=>edge(f,{c:0x4f8fff})),approachLights:O(G,'Approach lights',approach,{w:9},{range:{w:[5,20,1]}}),taxiSign:O(G,'Taxiway sign',mark,{title:'A'}),baggageTrain:O(G,'Baggage train',bags),airStairs:O(G,'Air stairs',stairs),fuelTank:O(G,'Fuel tank',fuel),radar:O(G,'Radar',radar),cones:O(G,'Barrier cones',cone)}
