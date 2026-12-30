// Skyscrapers, city offices and apartment towers. Every floor of a tower is
// there: a core with lifts and stairs, columns that hold it up, desks, lights.
import {recipe,slope,hash} from './bell-frame.mjs'
import {recipes as bell,tint} from './bell-recipes.mjs'
import {lightGlass,evening,cornice,course} from './facades.mjs'
import {parts} from './civic.mjs'
import {both,repeat,roll,ring} from './stone.mjs'
import {storeys,suites,counter,seats,lift,dogleg,stairLong,stairHouse} from './blocks.mjs'
import {doorset,lobby,lounge,trough,tables} from './lobbies.mjs'
const {flight,stairSpace,strip,sign,put,proud,floorTiles,span,T}=parts
const metal=4,pane=5,wood=6,lit=7,lamp=32775,post=256,steel=0x89969d,ink=0x18232a,ember=0xffdb99,chalk=0xefe9d8,plate=0xa9a498,screed=0x9c988d
export const glassTints=[0x6f9db4,0x5f8f8a,0x8a9aa6,0x4f7494,0x9a8a6c,0x7fa8a0]
const plates=(F,x0,x1,z0,z1,y,h,c)=>{const nx=Math.max(1,Math.round((x1-x0)/11)),nz=Math.max(1,Math.round((z1-z0)/11));for(let i=0;i<nx;i++)for(let k=0;k<nz;k++)F.b(x0+(i+.5)*(x1-x0)/nx,y,z0+(k+.5)*(z1-z0)/nz,(x1-x0)/nx,h,(z1-z0)/nz,c)}
// One storey of curtain wall, `len` long, its face at z 0.
export const curtain=recipe('curtain wall',false,(f,len,H,{glass=0x6f9db4,frame=0x3b4449,band=.75,pitch=2.4,seed=1,fins=0,bandColor,blind=true}={})=>{
 const n=Math.max(1,Math.round(len/pitch)),W=len/n,bc=bandColor??tint(frame,16);f.b(0,-.18,.1,len,.18+band,.24,bc,metal);f.b(0,H-.2,.1,len,.02,.24,bc,metal)
 for(let i=0;i<n;i++){const on=evening(seed*7+i*3)||0;f.b((i+.5)*W-len/2,band,.12,W-.05,H-band-.2,.05,on?lightGlass(on):tint(glass,(roll(seed,i,5)-2)*3),pane);if(blind&&roll(seed,i+50,4)===0)f.b((i+.5)*W-len/2,H-.2-(H-band)*.4,.19,W-.12,(H-band)*.4-.02,.02,0xe6e0d2,wood)}
 for(let i=0;i<=n;i++)f.b(i*W-len/2+(i?i===n?-.05:0:.05),-.18,fins?-fins/2+.12:.1,.1,H,fins?fins+.1:.26,frame,metal)
})
// A core: lift shafts and a stair behind solid walls that carry the tower. The
// lifts and the way to the stairs face the street.
const cw=9,cd=7.2,SW=2.35,SL=stairLong(3.7,6)
function core(F,H,level,floors,seed,up=level+1<floors){
 const K=F.sub(0,0,0,2),x0=-cw/2,x1=cw/2,z0=-cd/2,z1=cd/2,xs=x1-.15-SW-.15,c=0xd9d4c6;const seg=(ax,az,bx,bz)=>{const l=Math.hypot(bx-ax,bz-az),n=Math.max(1,Math.round(l/2.4));for(let i=0;i<n;i++)K.b(ax+(bx-ax)*(i+.5)/n,0,az+(bz-az)*(i+.5)/n,bx===ax?.3:l/n,H-.18,bx===ax?l/n:.3,tint(c,(i%2)*3),post)}
 seg(x0,z0,x1,z0);seg(x0,z1,xs+.15,z1);K.b(x1-.5,0,z1,1,H-.18,.3,c,post);K.b((xs+.15+x1-1)/2,2.15,z1,x1-1-xs-.15,H-2.33,.3,c);seg(x0,z0,x0,z1);seg(x1,z0,x1,z1);seg(xs,z0+.15,xs,z1-.15)
 for(let i=0;i<3;i++)lift(K.sub(x0+1.2+i*1.75,0,z1+.17,2));const o=hole();dogleg(F.sub((o.x0+o.x1)/2,0,o.z0),SW,SL,H,up,level>0);strip(K,x1-.15-SW/2,H-.18,z1-1,1.2,.25)
}
const hole=()=>({x0:-cw/2+.15,x1:-cw/2+.15+SW,z0:cd/2-.15-SL,z1:cd/2-.15})
function floorPlate(F,w,d,level){
 if(!level){plates(F,-w/2,w/2,-d/2,d/2,-.18,.18,plate);return}const o=hole();plates(F,-w/2,o.x0,-d/2,d/2,-.18,.18,plate);plates(F,o.x1,w/2,-d/2,d/2,-.18,.18,plate);F.b((o.x0+o.x1)/2,-.18,(-d/2+o.z0)/2,o.x1-o.x0,.18,o.z0+d/2,plate);F.b((o.x0+o.x1)/2,-.18,(d/2+o.z1)/2,o.x1-o.x0,.18,d/2-o.z1,plate)
}
const columns=(F,w,d,H,c=0xc9c5b8)=>{const nx=Math.max(1,Math.round(w/9)),nz=Math.max(1,Math.round(d/9));for(let i=0;i<=nx;i++)for(let k=0;k<=nz;k++)if(i%nx===0||k%nz===0)F.b((i/nx-.5)*(w-1.5),0,(k/nz-.5)*(d-1.5),.62,H-.18,.62,c,post)}
// Desks, meeting tables and lights round the core.
const openPlan=recipe('interior',false,(F,w,d,H,level,seed)=>{
 const zones=[[-w/2+1.4,-d/2+1.4,w/2-1.4,-cd/2-1],[-w/2+1.4,cd/2+2.2,w/2-1.4,d/2-1.4]];if(w>cw+8)zones.push([-w/2+1.4,-cd/2-.4,-cw/2-1.2,cd/2+1.6],[cw/2+1.2,-cd/2-.4,w/2-1.4,cd/2+1.6])
 zones.forEach(([x0,z0,x1,z1],q)=>{const W=x1-x0,D=z1-z0;if(W<2.2||D<1.6)return;const s=seed+level*7+q*3,c=[0x46525c,0x3d4f52,0x5a4a44,0x3f4a62][(seed+level)%4];F.b((x0+x1)/2,.003,(z0+z1)/2,W,.012,D,c);if(s%4===0&&W>4&&D>2.6){
   const x=(x0+x1)/2,z=(z0+z1)/2
   put(F,'meeting',x,z,W>D?0:1)
   put(F,'plant',x0+.4,z0+.4,0,{size:.5})
   if(W>10&&D>3.6){
    teaPoint(F.sub(x1-.5,.015,z,3),s)
    if(W>15&&D>4){
     lounge(F,x0+2.7,z,0,[0x946240,0x456865,0x7c4546][level%3])
     both(side=>F.who('sit',x0+2.7,.44,z+side*1.03,side>0?2:0,{as:'smart',p:.38}))
    }else put(F,'filing',x0+.45,z,1)
   }
  }else{const nx=Math.max(1,Math.floor(W/3)),nz=Math.max(1,Math.floor(D/2.6));for(let i=0;i<nx;i++)for(let k=0;k<nz;k++)if(roll(s,i*5+k,5))desk(F.sub(x0+(i+.5)*W/nx,.013,z0+(k+.5)*D/nz,k&1?2:0),s+i)}
  const n=Math.max(1,Math.round(W/6));for(let i=0;i<n;i++)strip(F,x0+(i+.5)*W/n,H-.18,(z0+z1)/2,2,.3)})
})
// A coffee machine, cups, splashback and storage on the meeting floor.
const teaPoint=recipe('tea point',true,(f,s)=>{
 f.b(0,0,0,2.6,.87,.58,0x53706e,wood)
 f.b(0,.87,0,2.68,.06,.65,chalk)
 f.b(0,.93,.29,2.6,.85,.04,0xb6c7c8)
 for(const x of [-.95,-.3,.3,.95])f.b(x,.74,-.31,.26,.04,.04,steel,metal)
 f.b(-.68,.93,0,.56,.55,.42,ink,metal)
 f.b(-.68,1.34,-.22,.34,.08,.03,0x7acbc1,lit)
 f.b(-.68,.96,-.21,.41,.06,.14,steel,metal)
 for(let i=0;i<4;i++)f.b(.24+i*.19,.93,-.12,.12,.14,.12,i===s%4?0xc17c53:chalk)
 f.who('wait',-.68,0,-.86,0,{as:'smart',p:.32})
})
const desk=recipe('office desk',true,(f,s)=>{f.b(0,.7,0,1.6,.05,.8,0xc9b48f,wood);both(q=>f.b(q*.75,0,0,.05,.7,.7,steel,metal));f.b(0,.75,.18,.6,.4,.05,ink,metal);f.b(0,.8,.15,.54,.32,.01,[0x4f8fc0,0x6fae7a,0xdfe8ea][s%3],lit);f.b(0,.75,-.12,.44,.02,.15,ink,metal);f.b(0,.42,-.75,.5,.08,.5,[0x2f3a45,0x7b3a3a,0x2f5a6b][s%3],wood);f.b(0,0,-.75,.09,.42,.09,steel,metal);f.b(0,.5,-.98,.48,.55,.07,[0x2f3a45,0x7b3a3a,0x2f5a6b][s%3],wood)
 // Personal items stay on the desktop, clear of the keyboard and chair.
 f.b(.5,.75,-.15,.11,.13,.11,[chalk,0xb8513d,0x346273][s%3],wood)
 f.b(-.54,.75,.05,.3,.045,.38,s%2?0x4f727e:0xa05838,wood)
 f.b(-.54,.795,.05,.26,.016,.34,chalk,wood)
 if(s%3===0){
  f.b(.56,.75,.2,.27,.24,.05,0x553622,wood)
  f.b(.56,.78,.17,.21,.18,.02,0x9bbabd,wood)
 }
})
const plant=(R,w,d,seed)=>{for(let i=0;i<3;i++){const a=R.sub(i===2?w*.3:(i-1)*w*.24+w*.04,.2,(i%2?.5:-.5)*d*.52);a.b(0,0,0,Math.min(4,w*.18),1.7,Math.min(3,d*.18),0x9aa3a6,metal);a.b(0,1.7,0,1.4,.2,1.4,ink,metal)}}
const crane=R=>{R.b(0,0,0,1.2,1.6,1.2,0x9aa3a6,metal);R.b(0,1.6,0,.3,1.2,.3,steel,metal);R.b(1.8,2.6,0,5,.24,.24,steel,metal)}
const beacon=(R,h,s=.24)=>{for(let i=0;i<5;i++)R.b(0,i*h/5,0,s*(1.6-i*.26),h/5,s*(1.6-i*.26),0xc9ced0,metal);R.b(0,h,0,.4,.4,.4,0xff4a3a,lamp)}
// The square towers: `shape(level)` gives the size of each floor.
function tower(f,{w,d,floors,seed,C,interior,title},o,report=[]){
 const h=3.6,G=6,glass=o.glass??glassTints[seed%glassTints.length],frame=o.frame??[0x3b4449,0xb9c0c2,0x2b2e33][seed%3];let y=0
 for(let l=0;l<floors;l++){
  const H=l?h:G,F=f.owner(0,l).sub(0,y,d/2),[W,D]=o.shape(l),[Wn,Dn]=l+1<floors?o.shape(l+1):[W,D];floorPlate(F,W,D,l);core(F,H,l,floors,seed,l+1<floors||o.roofDoor!==false);columns(F,W,D,H,o.stone&&l<2?C.stone:undefined)
  const sides=[[0,-D/2,0,W],[0,D/2,2,W],[W/2,0,3,D-.5],[-W/2,0,1,D-.5]]
  sides.forEach(([x,z,t,len],k)=>{const K=F.sub(x,0,z,t);if(!l){const ways=k<2;curtain(K.sub(0,3,0),len,H-3,{glass,frame,seed:seed+k,band:.5,pitch:3,blind:false});if(ways){both(s=>{const a=(len-6)/2;for(let i=0;i<Math.round(a/3);i++)K.b(s*(3+(i+.5)*a/Math.round(a/3)),0,.12,a/Math.round(a/3)-.06,2.8,.05,tint(glass,10),pane);K.b(s*3,0,.12,.14,2.9,.3,frame,metal)});doorset(K,5.86,2.8,{c:frame,pairs:2,brassy:!!o.stone});K.b(0,2.8,.1,len,.22,.3,frame,metal);K.b(0,2.95,-1.3,7,.2,2.7,frame,metal);K.b(0,2.92,-1.3,4,.04,1.2,ember,lamp);if(title){K.b(0,3.15,-2.4,Math.min(6.6,title.length*.62+.8),.62,.08,ink,metal);sign(K,title,0,3.26,.4,0xf6f1e2,6.2,-2.46)}}else{const n=Math.round(len/3);for(let i=0;i<n;i++)K.b((i+.5)*len/n-len/2,0,.12,len/n-.06,2.8,.05,tint(glass,10),pane);K.b(0,2.8,.1,len,.22,.3,frame,metal)}}
   else o.skin?o.skin(K,len,H,l,k,{glass,frame,C}):curtain(K,len,H,{glass,frame,seed:seed*3+l*5+k,...o.wall})})
  if(Wn<W-.4||Dn<D-.4){both(s=>{F.b(0,H-.18,s*(D/2-.2),W,.9,.4,frame,metal);F.b(s*(W/2-.2),H-.18,0,.4,.9,D-.8,frame,metal)});const g=0x5d6b52;both(s=>{if(D-Dn>1)F.b(0,H-.2,s*(D+Dn-.8)/4,W-.8,.22,(D-Dn-.8)/2,g);if(W-Wn>1)F.b(s*(W+Wn-.8)/4,H-.2,0,(W-Wn-.8)/2,.22,Dn,g)})}
  if(interior!=='Empty'){if(!l)lobby(F,W,D,H,seed,title||'Tower',C,report,o.lobby);else if(W>12)openPlan(F,W,D,H,l,seed)}y+=H
 }
 const R=f.owner(0,floors).sub(0,y,d/2),[W,D]=o.shape(floors-1);if(o.roofDoor===false)plates(R,-W/2,W/2,-D/2,D/2,-.2,.24,screed);else{const q=hole();plates(R,-W/2,q.x0,-D/2,D/2,-.2,.24,screed);plates(R,q.x1,W/2,-D/2,D/2,-.2,.24,screed);R.b((q.x0+q.x1)/2,-.2,(-D/2+q.z0)/2,q.x1-q.x0,.24,q.z0+D/2,screed);R.b((q.x0+q.x1)/2,-.2,(D/2+q.z1)/2,q.x1-q.x0,.24,D/2-q.z1,screed);stairHouse(R,q)}o.crown(R,W,D,{glass,frame,C,title});return y
}
const parapet=(R,W,D,h,c,mat=metal)=>{both(s=>{R.b(0,.04,s*(D/2-.15),W,h,.3,c,mat);R.b(s*(W/2-.15),.04,0,.3,h,D-.6,c,mat)})}
const nameOn=(R,W,D,h,title,frame)=>{if(!title)return;both(s=>{const K=R.sub(0,0,s*(D/2+.02),s>0?2:0);const len=Math.min(W-3,title.length*2.1);K.b(0,.4,-.06,len+1,h-.6,.14,ink,metal);sign(K,title,0,.75,Math.min(1.9,h-1.2),0xf6f1e2,len,-.17)})}
const glassTower=(f,o,report)=>{const {w,d=o.w*.86,floors,seed}=o,k=seed%4,cut=Math.round(floors*.72);tower(f,{...o,d},{shape:l=>k===1&&l>cut?[w*.76,d*.76]:k===2?[w-(l>cut?4:0)-(l>floors*.88?4:0),d]:[w,d],wall:{fins:k===3?.5:0,band:k===0?.6:.8},crown:(R,W,D,{glass,frame,title})=>{parapet(R,W,D,k===3?4.6:3.2,k===0?glass:frame,k===0?pane:metal);nameOn(R,W,D,k===3?4.4:3,title,frame);plant(R,W,D,seed);if(k===1)beacon(R,16);else if(k===2){for(let i=0;i<6;i++)R.b(-W/2+.3+W/12+i*W/6*.98,3,0,W/6,1.2+i*1.3,D*.5,tint(glass,i*3),pane)}else crane(R.sub(W*.3,.2,D*.25))}},report)}
const stepped=(f,o,report)=>{const {w,floors,seed}=o,d=w,q=l=>l<floors*.32?0:l<floors*.6?1:l<floors*.82?2:3;tower(f,{...o,d},{stone:true,roofDoor:false,frame:0x4a4438,shape:l=>{const s=1-q(l)*.17;return [w*s,d*s]},skin:(K,len,H,l,k,{C})=>{const n=Math.round(len/2.5),W=len/n;for(let i=0;i<n;i++){const x=(i+.5)*W-len/2,on=evening(seed*5+l*3+i+k);K.b(x,.0,.16,W-.95,.8,.2,tint(C.relief,(l%2)*4),0);K.b(x,.8,.16,W-.95,H-1,.06,on?lightGlass(on):0x51656f,pane);K.b(x,.8+(H-1)/2,.14,W-.95,.08,.1,0x4a4438,metal);K.b(x,H-.2,.16,W-.95,.22,.2,tint(C.stone,-6))}for(let i=0;i<=n;i++)K.b(i*W-len/2+(i?i===n?-.24:0:.24),-.18,.1,i%n?.95:.5,H+.2,i%2?.5:.72,tint(C.wall,((l+i)%3)*3),0)},crown:(R,W,D,{C,title})=>{parapet(R,W,D,1.6,C.stone,0);nameOn(R,W,D,0,'',0);for(let i=0;i<7;i++){const s=W*(.72-i*.085);R.b(0,i*2.6,0,s,2.6,s,tint(C.wall,(i%2)*6));for(let t=0;t<4;t++)R.sub(0,i*2.6,0,t).b(0,.5,-s/2-.02,s*.4,1.6,.06,ember,i%2?lamp:lit)}beacon(R.sub(0,18.2,0),22,.5)}},report)}
const shard=(f,o,report)=>{const {w,floors}=o,d=w;tower(f,{...o,d},{glass:0x86abba,frame:0xc9d2d4,shape:l=>{const s=Math.max(12.5,w*(1-l/(floors*1.24)));return [s,s]},wall:{band:.4,pitch:2,blind:false},crown:(R,W,D,{glass})=>{for(let t=0;t<4;t++)for(let i=0;i<4;i++){const h=9+((i*3+t*5)%4)*3.2;for(let j=0;j<4;j++)R.sub(0,0,0,t).b((i-1.5)*W/4*(1-j*.16),j*h/4,-W/2+.3+j*.95,W/4*(1-j*.14),h/4,.14,tint(glass,(i+j)%2*8),pane)}for(let t=0;t<4;t++)R.sub(0,0,0,t).b(W*.38,0,-W*.38,.3,15,.3,0xc9d2d4,metal);R.b(1.2,.2,0,.5,20,.5,0xc9d2d4,metal);R.b(1.2,20.2,0,.5,.5,.5,0xff4a3a,lamp)}},report)}
// The round tower swells at its waist and closes in a dome of glass.
function gherkin(f,{w,floors,seed,C,interior,title},report=[]){
 const R0=w/2,h=3.7,cz=R0,n=30,r=l=>{const t=l/floors;return R0*(.82+.18*Math.sin(Math.min(1,t/.42)*Math.PI/2))*Math.sqrt(Math.max(.05,1-Math.max(0,(t-.5)/.53)**2.6))};let y=0
 for(let l=0;l<floors;l++){
  const H=l?h:5.6,F=f.owner(0,l).sub(0,y,cz),q=r(l),inner=q-.35,rows=8,o=hole();for(let i=-rows;i<rows;i++){const step=inner/rows,z=(i+.5)*step,X=Math.sqrt(Math.max(0,inner*inner-z*z)),a=z-step/2,b=z+step/2,p=Math.max(a,o.z0),r1=Math.min(b,o.z1);if(!l||r1-p<.004||q<=7.5||X<-o.x0){F.b(0,-.18,z,2*X,.18,step,plate);continue}span(F,-X,o.x0,-.18,p,r1,.18,plate);span(F,o.x1,X,-.18,p,r1,.18,plate);span(F,-X,X,-.18,a,p,.18,plate);span(F,-X,X,-.18,r1,b,.18,plate)}
  if(q>7.5)core(F,H,l,floors,seed,l+1<floors&&r(l+1)>7.5);else F.b(0,0,0,3,H-.18,3,0xd9d4c6,post);for(let i=0;i<10;i++){const a=i/10*Math.PI*2+l*.08;F.b(Math.sin(a)*(q-1),0,Math.cos(a)*(q-1),.55,H-.18,.55,0xc9c5b8,post)}
  const k=2*Math.PI*q/n;for(let i=0;i<n;i++){const a=(i+.5)/n*Math.PI*2,dark=(i+l)%10<2||(i-l+600)%10<2,sx=Math.abs(Math.cos(a))*k+.16,sz=Math.abs(Math.sin(a))*k+.16,x=Math.sin(a)*q,z=Math.cos(a)*q;if(!l&&(Math.abs(a-Math.PI)<.25||a<.25||a>Math.PI*2-.25)){F.b(x,3.4,z,sx,H-3.4,sz,0x3b4449,metal);continue}F.b(x,-.18,z,sx,.5,sz,0xd9dedd,metal);const on=!dark&&evening(seed*3+l*7+i);F.b(x,.32,z,sx-.03,H-.5,sz-.03,dark?0x2f4a55:on?lightGlass(on):0x7fb0b4,pane)}
  if(interior!=='Empty'){const s=q*1.36;if(!l){both(t=>{const K=F.sub(0,0,t*(q+.12),t<0?0:2);doorset(K,5.86,3.4,{pairs:2});both(e=>{K.b(e*3.4,.1,.14,.86,3.3,.03,0x9fc6cc,pane);K.b(e*3.4,0,.14,.86,.1,.08,0x3b4449,metal)});K.b(0,3.4,-1,7.4,.2,2.6,0x3b4449,metal);sign(K,title||'Tower',0,3.7,.5,ember,6,-2.32)});lobby(F,s,s,H,seed,title||'Tower',C,report,[0,2,3][seed%3])}else if(s>13)openPlan(F,s,s,H,l,seed)}y+=H
 }
 const K=f.owner(0,floors).sub(0,y,cz);for(let i=0;i<5;i++){const s=r(floors-1)*(1-i*i*.045);ring(K,s,Math.min(s-.05,.5),.6,i%2?0x7fb0b4:0x3b4449,i%2?pane:metal,{y:i*.6})}K.b(0,2.8,0,1.6,.4,1.6,0x3b4449,metal);beacon(K.sub(0,3.2,0),6)
}
const renders=[0xb9b0a0,0xc9c2b2,0x9fa3a2,0xa89a86,0xb3a58e,0x8f9698]
function apartments(f,o,report){
 const {w,floors,seed}=o,C=seed%2?o.C:{...o.C,wall:renders[seed%6],relief:tint(renders[seed%6],-18)};o={...o,C};const d=14.5,flat=[['Living room','Kitchen diner','Bedroom'],['Bedroom','Living room','Kitchen diner'],['Kitchen diner','Living room','Bedroom']],n=Math.max(3,Math.round(w/4.6)),line=(l,k)=>Array.from({length:n},(_,i)=>i%4===3?'Bathroom':flat[(l+k+seed)%3][i%3]),p=[0x9c5a4a,0x4f6f7a,0x8a7a4c,0x5a6b52][seed%4]
 const R=storeys(f,{...o,d,hatch:true,h:2.9,ground:3.6,mat:seed%2?3:0,win:l=>l?{w:2.2,sill:.35,h:2.1}:{w:2.2,sill:.4,h:2.6},front:(l,row)=>l?row(0):[...row(0).filter(v=>Math.abs(v.x)>2.4),{x:0,w:3.2,sill:0,h:2.7,open:true}],plan:l=>l?{front:line(l,0),back:line(l,1)}:{draw:(F,{x0,x1,z0,z1,H})=>{floorTiles(F,x0,x1,z0,z1,0xcfc8b8,0xbdb5a4,1.2);counter(F.sub(0,.012,z1-2.6),3.6);both(s=>{s<0?lounge(F,-(w*.25),4.4,0,[0x7a5a3a,0x4f6f7a,0x5a6b52][seed%3]):seats(F.sub(4.6,.013,3.4,1),3,0x4a5560);trough(F,s*2.9,8,2.2,false,seed);put(F,'plant',s*3,z0+.6,0,{size:.7})});for(let i=0;i<9;i++)for(let k=0;k<4;k++)F.b(x0+.12,.8+k*.34,z0+2+i*.42,.2,.32,.4,tint(0x8f9a9c,(i+k)%2*8),metal);put(F,'bench',x1-2,z0+1.2);for(const x of [-w/4,0,w/4])for(const z of [3,9])strip(F,x,H,z,1.6,.4)}},
  skin:(W,l,H,holes)=>{proud(W,0,H-.02,w,.2,.06,C.stone);if(!l){doorset(W,3.02,2.63,{c:0x2b3438});return}holes.forEach((v,i)=>{if((i+l+seed)%2&&seed%3!==0)return;W.b(v.x,-.1,-.75,v.w+.9,.16,1.5,tint(C.stone,-4));W.b(v.x,.06,-1.47,v.w+.9,.95,.05,seed%2?0x9fc6cc:p,seed%2?pane:metal);both(s=>W.b(v.x+s*(v.w/2+.42),.06,-.75,.05,.95,1.4,seed%2?0x9fc6cc:p,seed%2?pane:metal));W.b(v.x,1.01,-1.47,v.w+.94,.06,.08,steel,metal);if((i*3+l)%4===0)W.b(v.x-.7,.06,-1.1,.5,.4,.4,0x5f8a42,8)})}},report)
 if(o.title){R.b(0,.6,.5,Math.min(w-2,o.title.length*1.3)+1,1.6,.12,ink,metal);sign(R,o.title,0,.85,1.05,0xf6f1e2,w-4,.42)}
}
function offices(f,o,report){
 const {w,floors,seed,title}=o,d=14.5,k=seed%3,C=k?{...o.C,wall:renders[(w+floors)%6],relief:tint(renders[(w+floors)%6],-18)}:o.C;o={...o,C};const n=Math.max(2,Math.round(w/6.5));storeys(f,{...o,d,hatch:true,h:3.1,ground:4,mat:k===0?3:0,kind:{kind:'Metal strip'},win:l=>k===2?{w:4.6,sill:.8,h:1.8}:{w:l?1.7:2.4,sill:l?.75:.4,h:l?1.95:2.9},bays:k===2?Math.round(w/5.4):undefined,front:(l,row)=>l?row(0):[...row(0).filter(v=>Math.abs(v.x)>(k===2?4:3)),{x:0,w:3.2,sill:0,h:3,open:true}],plan:l=>l?{front:Array.from({length:n},(_,i)=>(i+l)%5===4?'meeting':'desks'),back:Array.from({length:n},(_,i)=>(i+l)%4===2?'Office':'desks')}:{draw:(F,{x0,x1,z0,z1,H})=>{floorTiles(F,x0,x1,z0,z1,0xcfc8b8,0xb3ab9a,1.4);counter(F.sub(0,.012,z1-3),4.4,0x35495d);F.b(0,2,z1-.1,6,1.3,.08,0x35495d,wood);sign(F,title||'Reception',0,2.4,.4,chalk,5.4,z1-.17);both(s=>{if(w>25){lounge(F,s*(w*.25+1.6),4.1,0,seed%2?0x4f6f7a:0x7a5a3a);trough(F,s*3.1,3.4,2.6,false,seed)}else seats(F.sub(s*5,.013,3.2,s>0?1:3),4,0x4a5560);put(F,'plant',s*(w/2-(s>0?3.6:1.2)),z0+.7,0,{size:.8});suites.meeting({...F,__proto__:Object.getPrototypeOf(F),H},s<0?x0:x1-6,8,5.6,z1-8.1,1,seed)});for(const x of [-w/4,0,w/4])for(const z of [3,9])strip(F,x,H,z,1.8,.4)}},
  skin:(W,l,H,holes)=>{if(!l)doorset(W,3.02,2.93,{c:0x2b3438});if(k===2){proud(W,0,H-.3,w,.5,.1,C.stone);if(l)proud(W,0,0,w,.4,.1,C.stone);else both(s=>proud(W,s*(w/4+.85),0,w/2-1.7,.4,.1,C.stone))}else{course(W.sub(0,H-.16,0),w-.01,C,seed);const e=[-w/2+.3,...holes.slice(1).map((v,i)=>(v.x+holes[i].x)/2),w/2-.3];if(k===1)for(const x of e)proud(W,x,0,.5,H,.18,tint(C.stone,4))}if(l===floors-1)cornice(W.sub(0,H-.3,0),w-.01,'Coping',C);if(!l&&title){proud(W,0,H-.85,Math.min(w-2,9),.7,.14,ink,metal);sign(W,title,0,H-.72,.42,0xf6f1e2,8,-.17)}}},report)
}
export const towers={
 'Glass tower':{width:[26,44],w:34,depth:w=>w*.86,floors:36,most:70,scheme:5,title:'One Quay',note:'glass skyscraper, four crowns by variation',draw:glassTower,C:{wall:0xb9b6ac,stone:0xc9c5b8}},
 'Stepped tower':{width:[28,44],w:34,depth:w=>w,floors:34,most:60,scheme:5,title:'',note:'stone skyscraper with setbacks and a lit crown',draw:stepped,C:{wall:0xc9bea6,relief:0xa99d84,stone:0xd6ccb6}},
 'Spire tower':{width:[34,48],w:42,depth:w=>w,floors:58,most:80,scheme:5,title:'The Spire',note:'glass drawn up to a point',draw:shard,C:{wall:0xb9b6ac,stone:0xc9c5b8}},
 'Round tower':{width:[30,44],w:36,depth:w=>w,floors:34,most:46,scheme:5,title:'The Lantern',note:'round, wrapped in spirals of glass',draw:gherkin,C:{wall:0xb9b6ac,stone:0xc9c5b8}},
 'Apartment tower':{width:[18,34],w:24,depth:14.5,floors:16,most:36,scheme:21,title:'',note:'flats with balconies',draw:apartments,C:{wall:0xa88672,relief:0x84695a,stone:0xd2ccbd,door:0x35495d}},
 'City offices':{width:[18,44],w:26,depth:14.5,floors:7,most:16,scheme:3,title:'',note:'brick, stone or long windows by variation',draw:offices,C:{wall:0xa3705a,relief:0x7d5545,stone:0xcfc7b4,door:0x35495d}}
}
