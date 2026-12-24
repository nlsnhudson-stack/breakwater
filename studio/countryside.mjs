// Buildings of the countryside: thatched cottages, barns and cowsheds, the
// windmill, village hall, school, priory ruins and the castle.
import {recipe,slope,hash} from './bell-frame.mjs'
import {recipes as bell,tint,accent} from './bell-recipes.mjs'
import {window as sash,door as entrance,railing,lightGlass,evening,downpipe} from './facades.mjs'
import {crate,barrel} from './goods.mjs'
import {parts} from './civic.mjs'
import {ashlar,dressed,battlement,ring,disc,spiral,torch,cone,both,roll,repeat} from './stone.mjs'
const {slab,flight,stairSpace,wall,box,flatRoof,pitched,stud,room,floorTiles,strip,sign,wins,spread,put,proud,T}=parts
const brick=3,metal=4,pane=5,wood=6,lit=7,leafy=8,lamp=32775,post=256
const iron=0x25333b,steel=0x89969d,ember=0xffdb99,oak=0x6f4e32,dark=0x3d2b1e,chalk=0xefe9d8,straw=0xc4ab72,ink=0x18232a,rust=0x8a4a2e
export const bale=recipe('straw bale',true,(f,c=straw)=>{f.b(0,0,0,1.05,.42,.5,c,wood);both(s=>f.b(s*.28,-.0,0,.035,.43,.52,0x6d5a34,wood))})
// ---- Thatched cottage --------------------------------------------------------
const thatch=recipe('thatch',false,(f,w,d,rise,c)=>{const n=8,D=d+1.3,W=w+.9,e=D/2/n;for(let i=0;i<n;i++)both(s=>{const y=i*rise/n-.35;repeat(W,2.4,(x,k,q)=>slope(f,x,y,s*(D/2-e*(i+.5)-.12),W/q+.002,rise/n+.3,e+.34,W/q+.002,e*.5+.2,tint(c,((k*3+i*2)%5)*4-8),wood))});repeat(W+.1,1.2,(x,i,n)=>{f.b(x,rise-.12,0,W/n+.002,.42,.7,tint(c,-16+(i%2)*8),wood);f.b(x,rise+.28,0,W/n*.6,.08,.5,tint(c,-24),wood)})})
function thatched(f,{w,seed,C,interior},report){
 const d=7.4,H=2.76,G={C,seed,mat:0,level:0,h:H,head:null,win:{kind:'Casement',cols:2,rows:3,sill:'Oak'}},st={x:w/2-T-.74,z:1.7},F=f.owner(0,0),frame=(W,len,h,holes)=>{for(const y of [0,h-.16])proud(W,0,y,len,.16,.05,dark,wood);repeat(len,1.5,(x)=>{if(!holes.some(v=>Math.abs(x-v.x)<v.w/2+.1))proud(W,x,0,.14,h,.045,dark,wood)});proud(W,-len/2+.09,0,.18,h,.06,dark,wood);proud(W,len/2-.09,0,.18,h,.06,dark,wood)}
 slab(F,w,d,null,0x9a8f7c);const doorX=w/2-1.35,front=[{x:doorX,door:'Cottage'},...wins([-w/2+1.7,-w/2+4.3].filter(x=>x<doorX-1.7),1.15,.85,1.05)]
 box(F,w,d,H,G,{front:front.map(v=>v.door?{...v,door:'Porch'}:v),back:wins([-w/2+2,w*.16],1.1,.9,1),left:wins([-1.4,1.5],.95,.9,1),right:[],paint:0xe6dfcb,dress:(W,holes)=>frame(W,w,H,holes)})
 for(const s of [-1,1]){const W=F.sub(s*w/2,0,d/2,s>0?3:1);frame(W,d,H,s<0?[{x:-1.4,w:.95},{x:1.5,w:.95}]:[])}
 const U=f.owner(0,1).sub(0,H+.18,0),h1=2.35,g1={...G,level:1,h:h1},rise=d*.62;slab(U,w,d,stairSpace(st.x,st.z),0x7d5d3c)
 // The bedrooms are under the roof: low walls and tall gables.
 both(s=>{const W=U.sub(s*w/2,0,d/2,s>0?3:1);const m=10;for(let i=0;i<m;i++){const y=i*(rise+.55)/m,L=d*(1-Math.max(0,y-.55)/rise),q=(rise+.55)/m;if(i>=2&&i<6){const o=.52;both(k=>W.b(k*(L/2+o)/2,y,T/2,L/2-o,q,T,C.wall,post))}else W.b(0,y,T/2,Math.max(.2,L),q,T,C.wall,post)}sash(W.sub(0,2*(rise+.55)/m,0),1.04,4*(rise+.55)/m,{kind:'Casement',cols:2,rows:3,sill:'Oak'},C,seed+s);for(const x of [-1.6,0,1.6])if(x)proud(W,x,0,.14,1.9,.045,dark,wood);proud(W,0,0,d,.18,.05,dark,wood)})
 both(s=>U.b(0,0,s<0?T/2:d-T/2,w-2*T,.5,T,C.wall,post))
 const R=f.owner(0,2).sub(0,H+.18+.5,d/2);thatch(R,w,d,rise,[0x9d8b69,0x8f8064,0xa89470][seed%3]);R.b(-w/2+1,rise-1.4,.3,1,2.6,.8,0x8a5a45,brick);R.b(-w/2+1,rise+1.2,.3,1.14,.12,.94,0x9a6a52,brick);both(s=>R.b(-w/2+1+s*.24,rise+1.3,.3,.26,.4,.26,0xa8603f,brick))
 for(const x of [-w*.22,w*.18]){const a=R.sub(x,.62,-d/2+.42);a.b(0,0,.7,1.5,1.15,1.6,C.wall);sash(a.sub(0,.1,-.1),1,.85,{kind:'Casement',cols:2,rows:2},C,seed+3);slope(a,0,1.1,.55,2.3,.75,2.3,1.2,1.4,0x978562,wood)}
 if(interior==='Empty')return
 recipe('interior',false,()=>{
  const x0=-w/2+T+.02,x1=w/2-T-.02,a=st.x-.86,D=(at,side)=>({side,at,width:1}),m=4.1;stud(F,'z',a,-(d-T),-T,H,[-2.2,-5.6],seed);stud(F,'x',m,x0,a-.06,H,[],seed+1)
  room(F,G,report,'Living room',x0,T+.02,a-.07-x0,m-.08-T,[D(2.2-T,1)],[]);room(F,G,report,'Kitchen diner',x0,m+.07,a-.07-x0,d-T-.09-m,[D(5.6-m,1)],[]);flight(F,st.x,st.z,H+.18,true,false);for(let i=0;i<4;i++)F.b((x0+a)/2,H-.16,1+i*1.8,a-x0,.15,.16,dark,wood);strip(F,st.x,H,.9,.5)
  stud(U,'z',a,-(d-T),-T,2.3,[-2.6,-5.9],seed+3);stud(U,'x',m,x0,a-.06,2.3,[],seed+4);room(U,g1,report,'Bedroom',x0,T+.06,a-.07-x0,m-.12-T,[D(2.55-T,1)],[]);room(U,g1,report,"Child's bedroom",x0,m+.07,a-.07-x0,d-T-.12-m,[D(5.9-m,1)],[]);flight(U,st.x,st.z,H+.18,false,true)
 })()
}
// ---- Barn --------------------------------------------------------------------
const boards=(f,len,h,holes,c)=>{const cuts=[-len/2,len/2,...holes.flatMap(v=>[v.x-v.w/2,v.x+v.w/2])].sort((a,b)=>a-b);for(let i=1;i<cuts.length;i++){const a=cuts[i-1],b=cuts[i],m=(a+b)/2;if(b-a<.03)continue;const v=holes.find(v=>Math.abs(m-v.x)<v.w/2),from=v?v.h:.6;if(!v)f.b(m,0,T/2,b-a,.6,T,0x7a5a4a,brick|post);repeat(b-a,.62,(x,k,n)=>f.b(m+x,from,.16,(b-a)/n-.012,h-from,.09,tint(c,((k*7)%5)*4-6),wood))}const n=Math.max(1,Math.round(len/4));for(let i=0;i<=n;i++){let x=(i/n-.5)*(len-.3);const v=holes.find(v=>Math.abs(x-v.x)<v.w/2);if(v)x=v.x+(x<v.x?-1:1)*(v.w/2+.14);f.b(x,0,.34,.24,h,.24,dark,wood|post)}}
const bigDoors=(f,w,h,c)=>both(s=>{const a=f.sub(s*(w*.75+.1),0,-.06);for(let i=0;i<4;i++)a.b((i-1.5)*w/8,.06,0,w/8-.012,h-.1,.07,tint(c,(i%2)*8),wood);for(const y of [.35,h*.5,h-.4])a.b(0,y,-.05,w/2-.06,.14,.05,tint(c,-14),wood);a.b(0,h+.02,.02,w/2+.2,.09,.1,iron,metal)})
function barn(f,{w,seed,C,interior}){
 const d=21,H=4.6,F=f.owner(0,0),L=f.owner(0,1).sub(0,H,0),rise=w*.42;slab(F,w,d,null,0x8a7f6a);const way={x:0,w:4,h:3.8}
 boards(F,w,H,[way],C.wall);boards(F.sub(0,0,d,2),w,H,[way],C.wall);both(s=>{boards(F.sub(s*w/2,0,d/2,s>0?3:1),d-.6,H,[],C.wall)});bigDoors(F,4,3.7,C.door);bigDoors(F.sub(0,0,d,2),4,3.7,C.door)
 pitched(L.sub(0,0,d/2,1),d,w,rise,{tile:C.roof??0x7a4a38,over:.4,n:Math.round(w/1.4),mat:brick,seed,end:{c:C.wall,mat:wood,ridge:0x6a4030}});both(s=>{const a=L.sub(0,1.1,s<0?-.04:d+.04,s<0?0:2);a.b(0,0,0,1.5,1.6,.08,tint(C.door,6),wood);a.b(0,-.12,0,1.8,.12,.14,dark,wood);a.b(0,1.6,0,1.8,.12,.14,dark,wood);a.b(0,2.1,-.5,.16,.18,1.2,dark,wood)})
 const n=5;for(let i=0;i<n;i++){const z=1+i*(d-2)/(n-1);L.b(0,-.26,z,w-.6,.26,.26,dark,wood);L.b(0,0,z,.22,rise-.5,.22,dark,wood);both(s=>{for(let k=0;k<4;k++)L.b(s*(w*.42-k*w*.1),.05+k*rise*.22,z,w*.1+.12,rise*.22+.08,.2,tint(dark,6),wood);F.b(s*w*.26,0,z,.26,H-.26,.26,dark,wood|post)})}
 if(interior==='Empty')return
 recipe('interior',false,()=>{for(const s of [-1,1])for(let i=0;i<4;i++)for(let k=0;k<3-(i&1);k++)for(let j=0;j<4;j++)if(roll(seed,i*17+k*5+j+s,9))bale(F.sub(s*(w/2-1.1-(j&1)*1.08),k*.43,3+i*4.4+(j>>1)*.54),tint(straw,(j+k)%3*5-5));for(let i=0;i<5;i++)barrel(F.sub(-w/2+1+i*.62,0,d-.9));const a=F.sub(w*.12,0,d*.6);recipe('hay cart',true,()=>{for(const z of [-.9,.9])a.b(0,.45,z,1.9,.32,.14,dark,wood);a.b(0,.75,0,1.7,.12,3.2,oak,wood);both(s=>{a.b(s*.84,.87,0,.06,.5,3.2,tint(oak,8),wood);for(const z of [-.9,.9]){a.b(s*.95,0,z,.1,1,.4,dark,wood);a.b(s*.95,.3,z,.1,.4,1,dark,wood)}a.b(s*.4,.67,-2.4,.1,.1,1.72,oak,wood)});a.b(0,.87,0,1.5,.8,2.9,straw,wood);a.b(0,1.67,0,1.1,.4,2.3,tint(straw,8),wood)})();for(const z of [4,d-4]){F.b(0,H-1.3,z,.04,1,.04,iron,metal);F.b(0,H-1.5,z,.3,.22,.3,ember,lamp)}})()
}
export const cow=recipe('cow',true,(f,{seed=1,down=false}={})=>{
 const c=[0xe9e4d8,0x7a4b2e,0x2a2524,0xe9e4d8,0x9c6a42][seed%5],spot=[0x2a2524,0x5c3822,0x2a2524,0x7a4b2e,0xe9e4d8][seed%5],y=down?-.55:0
 f.b(0,.72+y,0,.66,.72,1.6,c,wood);f.b(0,1.36+y,.1,.5,.12,1.4,c,wood);if(!down)for(const z of [-.62,.62])both(s=>f.b(s*.22,0,z,.17,.76,.17,c,wood));both(s=>{f.b(s*.335,1+y,.3-.5*(seed%2),.02,.34,.5,spot,wood);f.b(s*.335,.9+y,-.5,.02,.3,.3,spot,wood)});f.b(0,1.45+y,.2,.4,.04,.6,spot,wood)
 const g=seed%3&&!down;f.b(0,(g?.75:1.15)+y,-.92,.32,.5,.34,c,wood);f.b(0,(g?.2:1.2)+y,-1.2,.3,.62-(g?0:.2),.4,c,wood);f.b(0,(g?.12:1.16)+y,g?-1.24:-1.42,.26,.2,.2,0xd9a59a,wood);both(s=>{f.b(s*.24,(g?.66:1.5)+y,-1.12,.2,.09,.09,spot,wood)});f.b(0,.62+y,.84,.07,.72,.07,c,wood);f.b(0,.6+y,.4,.34,.14,.34,0xd9a59a,wood)
})
function cowshed(f,{w,seed,C,interior}){
 const d=11,H=3.6,F=f.owner(0,0),L=f.owner(0,1).sub(0,H,0),n=Math.round(w/4.4);slab(F,w,d,null,0x98948a)
 boards(F.sub(0,0,d,2),w,H,[],C.wall);both(s=>boards(F.sub(s*w/2,0,d/2,s>0?3:1),d-.6,H,[],C.wall));for(let i=0;i<=n;i++){const x=(i/n-.5)*(w-.4);F.b(x,0,.2,.26,H,.26,steel,metal|post);F.b(x,0,d*.55,.2,H,.2,steel,metal|post)}F.b(0,H-.3,.2,w,.3,.22,steel,metal)
 pitched(L.sub(0,0,d/2),w,d,1.8,{tile:0x87908f,over:.5,n:5,mat:metal,seed,end:{c:C.wall,mat:wood,ridge:0x6d7676}})
 for(let i=0;i<n;i++){const x=(i+.5)*w/n-w/2;for(const y of [.45,.8,1.15])F.b(x,y,.5,w/n-.3,.06,.06,steel,metal);F.b(x,0,1.3,w/n-.4,.45,.7,0x8f8b80);F.b(x,.34,1.3,w/n-.7,.14,.4,0xa9904d,wood)}
 if(interior!=='Empty')recipe('interior',false,()=>{for(let i=0;i<n*2;i++){const x=(i+.5)*w/(n*2)-w/2;if(roll(seed,i,4))cow(F.sub(x,0,3.4+roll(seed,i+9,3)*.3),{seed:seed+i});if(i%2)for(const y of [.5,1])F.b(x+w/n/4,y,4,.05,.05,3,steel,metal);F.b(x,0,d-1.6,w/(n*2)-.1,.1,2,straw,wood)}strip(F,-w/4,H-.05,5);strip(F,w/4,H-.05,5);for(let i=0;i<5;i++)bale(F.sub(w/2-1.2,(i>>1)*.43,d-1.2-(i%2)*.6))})()
}
// ---- Windmill ----------------------------------------------------------------
function windmill(f,{floors,seed,C}){
 const cz=4.2,H=2.9,R=l=>4-l*.32,white=C.wall;for(let l=0;l<floors;l++){const F=f.owner(0,l).sub(0,l*H,cz),r=R(l);if(!l)F.b(0,-.18,0,8.4,.18,8.4,0x9a958a)
  for(let k=0;k<3;k++)ring(F,r-k*.1,.5,H/3,white,brick|(k===0?post:0),{y:k*H/3,shade:k,gaps:!l&&k<2?[{side:0,w:1.2}]:l&&k===1?[{side:l%2?1:3,w:.8},{side:l%2?3:1,w:.8}]:[]})
  if(l){disc(F,r-.35,1.75,-.14,.14,0x7d5d3c,wood);both(s=>F.b(s*(r-.35),H/3,0,.04,H/3,.8,lightGlass(evening(seed+l)),pane))}spiral(F,1.7,H,0x7d5d3c,{mat:wood,from:l*.6+Math.PI})
  if(l===1){F.b(1.9,0,.9,1.3,.9,1.3,oak,wood);F.b(1.9,.9,.9,1.1,.3,1.1,0x9a958a);F.b(1.9,1.2,.9,.9,.5,.9,oak,wood)}if(l===2)for(let i=0;i<5;i++)F.b(-1.9+(i%2)*.5,(i>>2)*.4,1+(i%3)*.42,.45,.42,.36,0xc9b78a,wood)}
 const F0=f.owner(0,0).sub(0,0,cz);F0.leaf(0,-R(0)+.25,1.14,{face:.04},L=>{for(let i=0;i<5;i++)L.b((i-2)*.226,.02,0,.22,1.9,.06,tint(C.door,(i%2)*8),wood);L.b(.42,.95,-.06,.06,.16,.06,iron,metal)});F0.b(0,1.94,-R(0)+.2,1.6,.24,.5,dark,wood);F0.b(0,2.2,-R(0)-.1,.3,.3,.2,ember,lamp)
 const y=floors*H,A=f.owner(0,floors).sub(0,y,cz),r=R(floors-1);disc(A,r+.25,.1,-.05,.2,dark,wood);for(let i=0;i<5;i++)slope(A,0,.15+i*.5,0,2*r-i*i*.18,.5,2*r+.5-i*i*.18,2*r-(i+1)*(i+1)*.18,2*r+.5-(i+1)*(i+1)*.18,tint(0x3f464a,(i%2)*8),wood)
 // The sails stand on a shaft at the front of the cap.
 const S=A.sub(0,1.4,-r-.5);S.b(0,-.14,.8,.34,.34,3,dark,wood);S.b(0,-.4,-.5,.8,.8,.5,dark,wood);for(let t=0;t<4;t++)for(let i=0;i<11;i++){const q=.6+i*.72,v=t%2?[(t===1?1:-1)*(q+.36),0]:[0,(t?-1:1)*(q+.36)],along=(x,y,w,h,z,c)=>S.b(v[0]+x,v[1]+y-h/2,z,w,h,.07,c,wood)
   if(t%2)along(0,0,.74,.18,-.62,dark);else along(0,0,.18,.74,-.62,dark);if(i>1){const o=t===0?.75:t===2?-.75:0,p=t===1?-.75:t===3?.75:0;if(t%2){along(0,p,.06,1.4,-.6,chalk);along(0,p*1.9,.74,.06,-.6,chalk);if(i%2)along(0,p,.6,1.3,-.57,0xded3b6)}else{along(o,0,1.4,.06,-.6,chalk);along(o*1.9,0,.06,.74,-.6,chalk);if(i%2)along(o,0,1.3,.6,-.57,0xded3b6)}}}
 for(let i=0;i<5;i++)A.b(0,.6-i*1.2,r+.4+i*.8,.18,1.4,.9,dark,wood)
}
// ---- Village hall and school --------------------------------------------------
function hall(f,{w,seed,C,interior,title},report){
 const d=17,H=3.6,G={C,seed,mat:brick,level:0,h:H,head:'Segmental arch',win:{kind:'Casement',cols:2,rows:4}},F=f.owner(0,0),L=f.owner(0,1).sub(0,H,0);slab(F,w,d,null,0x9a8f7c)
 box(F,w,d,H,G,{front:[{x:0,door:'Porch'},...wins([-w/2+1.9,w/2-1.9],1.2,.9,1.8)],back:wins([-w*.25,w*.25],1.1,1.4,1.2),left:wins(spread(d-2*T,5),1.15,.9,1.8),right:wins(spread(d-2*T,5),1.15,.9,1.8),paint:0xe2dccb});pitched(L.sub(0,0,d/2,1),d,w,w*.36,{tile:0x5b4a40,seed,end:{c:C.wall,mat:brick,ridge:0x8a5340}})
 const a=L.sub(0,.5,-.04);proud(a,0,0,Math.min(w-2,5),.6,.05,chalk);sign(a,title||'Village Hall',0,.13,.3,0x2f4a3a,Math.min(w-2.4,4.6),-.07);const b=L.sub(0,w*.36,1.4);b.b(0,0,0,.9,.9,.9,C.wall,wood);slope(b,0,.9,0,1.3,.9,1.3,.1,.1,0x5b4a40,brick);b.b(0,.2,-.46,.5,.5,.03,ink,wood)
 if(interior==='Empty')return
 recipe('interior',false,()=>{floorTiles(F,-w/2+T,w/2-T,T,d-T,0x9c7347,0x93693f,1.1);const s=d-3.2;F.b(0,0,s+1.4,w-2*T,.7,2.8,0x7a5533,wood);both(q=>{F.b(q*(w/2-T-.9),.7,s+.1,1.4,2.7,.12,0x8a2f36,wood);F.b(q*(w/2-T-.5),0,s-.3,.6,.35,.5,0x7a5533,wood)});F.b(0,3.1,s+.06,w-2*T,.5,.14,0x8a2f36,wood);for(let r=0;r<5;r++)for(let i=0;i<Math.floor((w-3)/.75);i++){const x=-w/2+1.6+i*.75;if(Math.abs(x)<.6)continue;recipe('chair',true,()=>{const c=F.sub(x,.012,4+r*1.35);c.b(0,.4,0,.44,.05,.44,0x35506e,wood);c.b(0,.45,-.2,.44,.45,.05,0x35506e,wood);both(q=>both(k=>c.b(q*.19,0,k*.19,.035,.4,.035,steel,metal)))})()}put(F,'piano',w/2-1.2,s-.6,1);put(F,'till',-w/2+1.7,1.6,3,{w:1.8});for(const z of [3.5,7.5,11.5])strip(F,0,H,z,1.8,.4)})()
}
const pupil=recipe('school desk',true,(f,c)=>{f.b(0,.6,-.1,1.15,.05,.55,0xb98d58,wood);both(s=>{f.b(s*.5,0,-.1,.04,.6,.45,steel,metal);f.b(s*.3,.36,.52,.38,.04,.36,c,wood);f.b(s*.3,.4,.68,.38,.36,.04,c,wood);both(q=>f.b(s*.3+q*.16,0,.52,.03,.36,.3,steel,metal));f.b(s*.28,.65,-.1,.26,.02,.2,accent(s+3),wood)})})
function school(f,{w,floors,seed,C,interior,title},report){
 const d=11.4,H=3.3,st={x:w/2-T-.74,z:d-T-4.7},n=Math.max(2,Math.round((w-3)/8)),cw=(w-2*T-1.9)/n,zc=8;let y=0
 for(let level=0;level<floors;level++){
  const F=f.owner(0,level).sub(0,y,0),G={C,seed,mat:brick,level,h:H,head:'Stone lintel',win:{kind:'Casement',cols:3,rows:4}},x0=-w/2+T,X=i=>x0+(i+.5)*cw;slab(F,w,d,level?stairSpace(st.x,st.z):null,0xa9a498)
  const dx=w/2-T-1.1,front=[...Array.from({length:n},(_,i)=>[-cw*.24,cw*.24].map(o=>({x:X(i)+o,w:2,sill:.85,h:1.9}))).flat(),level?{x:dx,w:1.1,sill:.85,h:1.9}:{x:dx,door:'Canopy'}]
  box(F,w,d,H,G,{front,back:wins(spread(w-3,n*2).map(x=>x+1.5),1.5,1.1,1.6),left:wins([1.5],1.4,.9,1.8),right:[],paint:0xe0ddcc,dress:W=>{proud(W,0,H-.2,w,.2,.06,C.stone);proud(W,0,0,w,.4,.05,tint(C.stone,-10))}})
  if(!level){const t=title||'Primary School';proud(F,-w*.12,H-.62,Math.min(w*.5,9),.5,.05,0x24428a,metal);sign(F,t,-w*.12,H-.52,.3,chalk,Math.min(w*.48,8.4),-.08)}
  if(interior!=='Empty')recipe('interior',false,()=>{
   stud(F,'x',zc,x0,st.x-.9,H,Array.from({length:n},(_,i)=>X(i)+cw/2-1),seed);for(let i=1;i<=n;i++)stud(F,'z',x0+i*cw,-(zc-.06),-T,H,[],seed+i)
   for(let i=0;i<n;i++){const x=X(i);floorTiles(F,x-cw/2+.08,x+cw/2-.08,T,zc-.07,0x8aa0a4,0x93a9ac,1.4);const W=F.sub(x-cw/2+.08,0,zc/2,1);W.b(0,.9,.02,3,1.2,.04,0x2b4a3c,wood);W.b(0,.84,.05,3.1,.06,.1,oak,wood);for(let a=0;a<3;a++)for(let b=0;b<4;b++)pupil(F.sub(x-cw/2+2.9+a*1.7,.013,1.5+b*1.55,3),accent(i*3+level));put(F,'desk',x-cw/2+1.4,1.6,1);put(F,'bookcase',x+.6,zc-.3,0,{w:2,levels:3});for(let k=0;k<5;k++)F.b(x-1.4+k*.62,1.5,zc-.09,.5,.36,.02,accent(k*3+i),wood);for(const z of [2.4,5.6])for(const o of [-1.8,1.8])strip(F,x+o,H,z,1.4,.35)}
   floorTiles(F,x0,st.x-.9,zc+.07,d-T,0xb8b2a4,0xa8a294,1);for(let i=0;i<n*4;i++)if(i%4!==3)put(F,'hooks',x0+1+i*cw/4,zc+.13,2,{});for(let i=0;i<n;i++)strip(F,X(i),H,d-1.6);if(floors>1)flight(F,st.x,st.z,H+.18,level+1<floors,level>0);if(!level){put(F,'bench',st.x-.2,4.2,1);put(F,'plant',st.x+.3,2.4,0,{size:.5})}
  })()
  y+=H+.18
 }
 const R=f.owner(0,floors).sub(0,y-.18,d/2);pitched(R,w,d,d*.34,{tile:0x4d545b,hip:true,seed});R.b(0,d*.34-.2,0,1.3,1.5,1.3,chalk,wood);slope(R,0,d*.34+1.3,0,1.8,1.1,1.8,.1,.1,0x4d545b);for(let t=0;t<4;t++)R.sub(0,0,0,t).b(0,d*.34+.3,-.66,.9,.8,.04,ink,wood)
}
// ---- The castle --------------------------------------------------------------
const deck=(f,w,d,y,c=0x6f5236,hole)=>{const n=Math.max(1,Math.round(d/3));for(let i=0;i<n;i++){const z=(i+.5)*d/n;if(!hole||z+d/n/2<hole.z0||z-d/n/2>hole.z1){f.b(0,y,z,w,.18,d/n-.004,tint(c,(i%2)*5),wood);continue}for(const [a,b] of [[-w/2,hole.x0],[hole.x1,w/2]])if(b-a>.05)f.b((a+b)/2,y,z,b-a,.18,d/n-.004,tint(c,(i%2)*5),wood)}}
const slit=(x,sill=1.5)=>({x,w:.22,sill,h:1.4}),step=(f,x,z0,dir,h,w,c,run=.3)=>{const n=Math.round(h/.2);for(let i=0;i<n;i++)f.b(x+dir*(i*run),0,z0,run+.01,(i+1)*h/n,w,tint(c,(i%3)*4))}
function curtain(f,{w,seed,C}){
 const d=3.6,H=4.2,c=C.wall,F=f.owner(0,0),U=f.owner(0,1).sub(0,H,0),slits=k=>spread(w,Math.max(1,Math.round(w/5.5))).map(x=>slit(x,k))
 for(const [K,l] of [[F,0],[U,1]]){ashlar(K,w,H,.95,slits(1.4),c,{seed:seed+l});const back=l?spread(w,Math.max(1,Math.round(w/7))).map(x=>({x,w:1,sill:1.1,h:1.4})):[{x:-w/2+1.7,w:1.3,sill:0,h:2.3}];ashlar(K.sub(0,0,d,2),w,H,.7,back.map(v=>({...v,x:-v.x})),c,{seed:seed+l+4});if(l)K.b(0,-.02,d/2+.1,w,.2,d-1.6,0x7d776a);for(const x of spread(w,Math.max(1,Math.round(w/8))))torch(K.sub(x,0,d-.72,0))}
 // Footings, and a sloping foot to the outside.
 repeat(w,3,(x,i,n)=>slope(F,x,-1.2,-.3,w/n-.004,2.2,.7,w/n-.004,.06,tint(c,-10+(i%2)*5)));F.b(0,-1.2,d/2,w,1.2,d,tint(c,-14))
 const top=f.owner(0,2).sub(0,2*H,0);repeat(w,3.5,(x,i,n)=>top.b(x,-.02,d/2,w/n-.004,.24,d+.3,tint(0x8a8374,(i%2)*5)));const P=top.sub(0,.2,-.15);battlement(P,w,c);repeat(w,1.4,x=>top.b(x,-.45,-.1,.3,.45,.4,tint(c,-6)));top.b(0,.22,d-.02,w,.85,.3,c)
 // A long wall has steps up to the walk.
 if(w>=19){const n=42,h=2*H+.2;for(let i=0;i<n;i++)F.b(-6+i*.29,0,d+.85,.3,(i+1)*h/n,1.6,tint(c,(i%3)*4-6));top.b(6.9,-.02,d+.85,1.8,.24,1.7,0x8a8374);F.b(6.9,0,d+.85,1.6,h-.3,1.5,tint(c,-6))}
}
function roundTower(f,{w,floors,seed,C}){
 const r=w/2,H=4.2,cz=r,c=C.wall;for(let l=0;l<floors;l++){const F=f.owner(0,l).sub(0,l*H,cz),gate=l<2?[{side:2,w:1.4}]:l===2?[{side:2,w:1.4},{side:3,w:1.4}]:[],loop=[{side:0,w:.24},{side:1,w:.24}]
  if(!l){F.b(0,-1.2,0,w+.6,1.2,w+.6,tint(c,-14));disc(F,r-.9,.1,-.02,.1,0x7d776a)}else disc(F,r-.8,2.05,-.12,.2,0x6f5236,wood)
  for(let k=0;k<5;k++)ring(F,r-(l?0:.0),1.05,H/5,tint(c,(k%2)*4-4),post,{y:k*H/5,shade:k,gaps:[...(k<3?gate:[]),...(k===2?loop:[])]})
  spiral(F,2,H,0x8a8374,{from:l*.4});for(const q of [1,3])torch(F.sub(q===1?r-1.12:-r+1.12,0,1.3,q===1?1:3));if(l===1)for(let i=0;i<4;i++)barrel(F.sub(-r+1.9+i*.1,0,-1.2+i*.75));if(l===2)put(F,'chest',-r+2,-.4,3);if(l===0)for(let i=0;i<3;i++)crate(F.sub(r-2.1,0,-1.4+i*.0+i*1.05),.85,.8,0x7c5b38)}
 const A=f.owner(0,floors).sub(0,floors*H,cz);disc(A,r+.35,2.05,-.05,.26,0x8a8374);const m=Math.round(r*2.2);ring(A,r+.35,.5,.95,c,0,{y:.2});for(let i=0;i<m;i++){const a=(i+.5)/m*Math.PI*2;A.b(Math.sin(a)*(r+.1),1.15,Math.cos(a)*(r+.1),.72+.3*Math.abs(Math.cos(a)),.85,.72+.3*Math.abs(Math.sin(a)),tint(c,(i%2)*6))}
 if(seed%2){for(let i=0;i<8;i++){const a=i/8*Math.PI*2+.39;A.b(Math.sin(a)*(r-.5),.2,Math.cos(a)*(r-.5),.22,2.9,.22,dark,wood|post)}cone(A.sub(0,3,0),r+.5,r*1.7,0x4a5563)}
 A.b(0,.2,0,.12,seed%2?3+r*1.7+3:6,.12,dark,wood);const y=seed%2?3+r*1.7+1.6:4.6;for(let i=0;i<5;i++)A.b(.24+i*.36,y+.04*(i%2),.03*(i%2),.36,1.2-i*.14,.04,i%2?0x24428a:0xb3262a,wood)
}
const banner=(f,x,y,z,c,turn=0)=>{const a=f.sub(x,y,z,turn);a.b(0,0,0,1.2,.08,.08,dark,wood);a.b(0,-2.4,0,1,2.4,.03,c,wood);a.b(0,-1.7,-.025,.5,.5,.02,0xe0b94a,wood);a.b(0,-1.95,-.025,.16,1,.02,0xe0b94a,wood)}
const table=recipe('long table',true,(f,l)=>{f.b(0,.72,0,l,.08,1.05,oak,wood);for(const x of [-l/2+.4,0,l/2-.4])f.b(x,0,0,.12,.72,.8,dark,wood);for(let i=0;i<Math.floor(l/.8);i++)both(s=>{const x=(i+.5)*.8-l/2-.1;f.b(x,.8,s*.34,.24,.025,.24,0xb9b1a0,metal);f.b(x+.24,.8,s*.3,.08,.14,.08,0xd5a456,metal)});f.b(0,.8,0,.6,.16,.36,0xb98a4e,wood)})
const formBench=recipe('form',true,(f,l)=>{f.b(0,.4,0,l,.07,.34,oak,wood);both(s=>f.b(s*(l/2-.3),0,0,.1,.4,.3,dark,wood))})
const arms=recipe('weapon rack',true,(f,seed)=>{f.b(0,0,0,2.2,.12,.5,dark,wood);f.b(0,1.1,.14,2.2,.1,.08,dark,wood);both(s=>f.b(s*1.05,0,.14,.1,1.7,.1,dark,wood));for(let i=0;i<7;i++){const x=(i-3)*.29,k=(i+seed)%3;f.b(x,.12,.06,.05,k===0?2.1:1.1,.05,k===0?oak:steel,k===0?wood:metal);if(k===0){f.b(x,2.2,.06,.1,.3,.03,steel,metal)}else f.b(x,.95,.06,.24,.06,.06,0xd5a456,metal)}})
function keep(f,{w,floors,seed,C,interior},report){
 const d=w*.86,H=4.6,c=C.wall,t=1.3,st={x:w/2-t-.76,z:t+.6},ix=w/2-t;let y=0
 for(let l=0;l<floors;l++){const F=f.owner(0,l).sub(0,y,0),W4=[[0,0,0,w],[0,d,2,w],[w/2,d/2,3,d-2*t],[-w/2,d/2,1,d-2*t]]
  if(!l){F.b(0,-1.6,d/2,w+1,1.6,d+1,tint(c,-14));F.b(0,-.02,d/2,w-2*t,.05,d-2*t,0x7d776a)}else deck(F.sub(0,0,t),w-2*t,d-2*t,-.18,0x6f5236,{x0:st.x-.7,x1:ix+.01,z0:st.z-t-.05,z1:st.z-t+4.45})
  W4.forEach(([x,z,turn,len],k)=>{const K=F.sub(x,0,z,turn),big=l>0,hs=big?spread(len,k<2?3:2,2.4).map(x=>({x,w:l===1?1.1:.8,sill:1.2,h:l===1?2.4:1.7})):k===0?[{x:0,w:2.2,sill:0,h:3},slit(-w*.27),slit(w*.27)]:spread(len,2,2).map(x=>slit(x,1.9));ashlar(K,len,H,t,hs,c,{seed:seed+l*5+k});for(const v of hs)if(v.w>.3){dressed(K.sub(v.x,0,0),v.w,v.h,t,C.stone,v.sill);if(v.sill){for(let i=0;i<3;i++)K.b(v.x+(i-1)*v.w*.3,v.sill,t*.6,.03,v.h,.03,iron,metal);K.b(v.x,v.sill,t*.7,v.w,v.h,.02,lightGlass(6),pane)}}})
  if(!l){both(s=>F.leaf(s*.55,.5,1.06,{face:.06,right:s>0,side:false,way:false},L=>{for(let i=0;i<4;i++)L.b((i-1.5)*.262,.02,0,.255,2.9,.12,tint(dark,(i%2)*8),wood);for(const q of [.5,1.5,2.5])L.b(0,q,-.08,1,.12,.04,iron,metal)}));for(let i=0;i<4;i++)F.b(0,-.8+i*.2,-1.5+i*.35,4.4-i*.4,.2,2-i*.35,tint(c,6+(i%2)*4));both(s=>torch(F.sub(s*1.7,0,-.04)))}
  // Corner turrets climb above the roof.
  for(const [sx,z] of [[-1,0],[1,0],[-1,d],[1,d]]){const K=F.sub(sx*w/2,0,z);const e=.55;for(let k=0;k<4;k++){K.b(sx*(e/2-.0)-0,k*H/4,(z?1:-1)*(e/2),e+0,H/4-.004,e,tint(c,(k%2)*5));K.b(-sx*1.3,k*H/4,(z?1:-1)*e/2,2.6,H/4-.004,e,tint(c,((k+1)%2)*5));K.b(sx*e/2,k*H/4,(z?-1:1)*1.3,e,H/4-.004,2.6,tint(c,((k+1)%2)*5))}}
  if(interior!=='Empty')recipe('interior',false,()=>{
   flight(F,st.x,st.z,H,l+1<floors,l>0);if(w>18)for(const x of [-w*.17,w*.12])for(const z of [d*.36,d*.64]){F.b(x,0,z,.7,.3,.7,C.stone);F.b(x,.3,z,.5,H-.8,.5,c,post);F.b(x,H-.5,z,.8,.32,.8,C.stone)}
   both(s=>{for(const z of [d*.3,d*.7])if(s<0||z>st.z+5)torch(F.sub(s*(ix-.03),0,z,s>0?1:3))});const G={C,seed,mat:0,level:l,h:H}
   if(!l){for(let i=0;i<9;i++)barrel(F.sub(-ix+.7+i*.66,0,d-t-.5));for(let i=0;i<6;i++)crate(F.sub(-ix+1+(i%3)*1.2,0,d-t-2.4-(i>2?1.3:0)),1,.8+.1*(i%3),0x7c5b38);const K=F.sub(-ix+.02,0,d*.32,1);K.b(0,0,.5,3.4,2.2,1,C.stone);K.b(0,0,.95,2.2,1.3,.2,ink);K.b(0,.05,1.1,1.6,.24,.4,0xff8a2c,lamp);K.b(0,2.2,.4,2.6,H-2.2,.8,c);table(F.sub(-w*.02,0,d*.8),5);for(let i=0;i<4;i++)arms(F.sub(-1.5+i*2.6+(i>1?.6:0),0,d-t-.32,0),i)}
   if(l===1){const z=d*.5;bell.carpet(F.sub(-w*.03,.013,z),2.2,d-2*t-3,0x7b2f3a);both(s=>{const X=-w*.03+s*w*.24;if(X<st.x-1.2){const K=F.sub(X,.013,z+1.4,1);table(K,6);both(q=>formBench(K.sub(0,0,q*.85),5.6))}});F.b(-w*.03,0,d-t-1.4,7,.3,2.8,0x7d776a);const K=F.sub(-w*.03,.3,d-t-.9);K.b(0,0,0,1.1,.5,.8,dark,wood);K.b(0,.5,.36,1.1,1.9,.12,dark,wood);K.b(0,.55,-.02,.86,.12,.7,0x9c2f36,wood);K.b(0,.9,.28,.8,1.2,.06,0x9c2f36,wood);both(s=>{K.b(s*.5,.5,0,.12,.4,.8,0xd5a456,wood);banner(F,-w*.03+s*2.6,H-.5,d-t-.06,s>0?0x24428a:0x8a2f36)});for(let i=0;i<3;i++)banner(F,-ix+.06,H-.5,t+3+i*(d-2*t-5)/2.2,[0x8a2f36,0x24428a,0x2f6b4a][i],3);const L=F.sub(-w*.03,H-1.9,z);L.b(0,.3,0,2,.08,.12,iron,metal);L.b(0,.3,0,.12,.08,2,iron,metal);L.b(0,.3,0,.04,1.6,.04,iron,metal);for(let i=0;i<4;i++){const q=i*Math.PI/2;L.b(Math.sin(q)*.94,.38,Math.cos(q)*.94,.12,.22,.12,ember,lamp)}}
   if(l===2){stud(F,'x',d*.52,-ix,st.x-1,H,[-w*.2,w*.1],seed);const a=F.sub(-w*.2,.013,d-t-1.3);put(F,'bed',-w*.2,d-t-1.1,0,{w:1.8});both(s=>F.b(-w*.2+s*1.1,0,d-t-2,.12,2.6,.12,dark,wood));F.b(-w*.2,2.6,d-t-1.2,2.5,.14,2.3,0x7b2f3a,wood);put(F,'wardrobe',w*.12,d-t-.35,0);put(F,'fireplace',-ix+.2,d*.72,3);put(F,'chest',w*.02,d*.52+.4,2);bell.carpet(F.sub(-w*.2,.013,d*.66),3,2,0x24464a);put(F,'desk',-w*.25,t+1,2);put(F,'bookcase',-w*.05,t+.2,2,{w:2.4});put(F,'bookcase',-ix+.2,t+3,3,{w:2});put(F,'armchair',-w*.12,d*.36,1);put(F,'piano',w*.08,d*.52-.5,0)}
   if(l===3){for(let i=0;i<5;i++)arms(F.sub(-ix+1.6+i*2.7,0,d-t-.35,0),i+1);for(let i=0;i<6;i++)barrel(F.sub(-ix+.5,0,t+1+i*.7));table(F.sub(-w*.1,0,d*.45),4)}
  })()
  y+=H
 }
 const A=f.owner(0,floors).sub(0,y,0);repeat(d,3,(z,i,n)=>A.b(0,-.02,d/2+z,w+.3,.24,d/n-.004,tint(0x7d776a,(i%2)*5)));for(const [x,z,t2,len] of [[0,0,0,w],[0,d,2,w],[w/2,d/2,3,d],[-w/2,d/2,1,d]])battlement(A.sub(x,.2,z,t2),len,c)
 for(const [sx,z] of [[-1,0],[1,0],[-1,d],[1,d]]){const K=A.sub(sx*(w/2-1.1),.2,z?d-1.1:1.1);for(const [x,q,t2] of [[0,-1.65,0],[0,1.65,2],[1.65,0,3],[-1.65,0,1]])ashlar(K.sub(x,0,q,t2),t2%2?2.3:3.3,3,.5,[slit(0,1)],c,{seed:seed+t2+sx});K.b(0,3,0,3.6,.2,3.6,0x7d776a);for(const [x,q,t2] of [[0,-1.8,0],[0,1.8,2],[1.8,0,3],[-1.8,0,1]])battlement(K.sub(x,3.2,q,t2),t2%2?2.6:3.6,c,{t:.4,h:.6})}
 A.b(0,.2,d/2,.14,9,.14,dark,wood);for(let i=0;i<7;i++)A.b(.3+i*.42,7.2+.05*(i%2),d/2+.04*(i%2),.42,1.7,.05,i<3?0xb3262a:0xe0b94a,wood)
}
function gatehouse(f,{w,seed,C}){
 const d=11,H=4.4,c=C.wall,g=4.6,tw=(w-g)/2,X=(w+g)/4;for(let l=0;l<3;l++){const F=f.owner(0,l).sub(0,l*H,0);if(!l){F.b(0,-1.4,d/2,w+.6,1.4,d+.6,tint(c,-14));F.b(0,-.02,d/2,g,.06,d,0x7d776a)}
  both(s=>{const K=F.sub(s*X,0,0),h=[0,1,2,3];for(const k of h){const [x,z,t]=[[0,-1.4,0],[0,d,2],[tw/2,d/2-.7,3],[-tw/2,d/2-.7,1]][k],len=k<2?tw:d+1.4-1.8,inner=k===(s>0?3:2),hs=!l&&inner?[{x:s*2.2,w:1.2,sill:0,h:2.3}]:l&&k===1?[{x:0,w:.9,sill:1.2,h:1.6}]:l===2&&k>1?[]:[slit(0)];ashlar(K.sub(x,0,z,t),len,H,.9,hs,c,{seed:seed+l*7+k+s})}
   if(l)deck(K.sub(0,0,-.5),tw-1.8,d,-.18,0x6f5236,{x0:-.85,x1:.85,z0:4.4,z1:8});if(l<2)spiral(K.sub(0,0,6),.95,H,0x8a8374,{newel:.24,n:20});torch(K.sub(0,0,-1.45))})
  if(!l){for(const z of [.2,d-1.1]){const K=F.sub(0,0,z);for(let i=0;i<5;i++)both(s=>K.b(s*(g/2-.12-.18*i*(i>3?1.2:1)),H-1.7+i*.34,.45,.26+.36*i,.34,.9,tint(C.stone,(i%2)*5)))}const K=F.sub(0,0,1.5);for(let i=0;i<9;i++)K.b((i-4)*.5,2.7,0,.1,1.7,.1,iron,metal);for(const y of [2.9,3.5,4.1])K.b(0,y,0,g-.2,.1,.08,iron,metal);for(let i=0;i<9;i++)K.b((i-4)*.5,2.45,0,.05,.26,.05,iron,metal)
   both(s=>{const L=F.sub(s*(g/2-.1),0,3.4,1);for(let i=0;i<5;i++)L.b((i-2)*.42,.03,0,.41,3,.14,tint(dark,(i%2)*8),wood);for(const y of [.5,1.6,2.6])L.b(0,y,-s*.09,2,.12,.05,iron,metal)});F.b(0,-.12,-3.2,g-.2,.16,4.6,oak,wood);both(s=>{for(let i=0;i<22;i++)F.b(s*(g/2-.2),.04+i*.2,-5.2+i*.235,i%2?.05:.12,.24,.26,iron,metal)})}
  if(l===1){for(const [z,t] of [[0,0],[d,2]])ashlar(F.sub(0,0,z,t),g,H,.9,[{x:0,w:1.2,sill:1.2,h:2}],c,{seed:seed+20+t});deck(F,g,d,-.18);F.b(0,.4,1.6,3,.7,.7,dark,wood);both(s=>F.b(s*1.2,0,1.6,.3,1.2,.9,dark,wood));table(F.sub(0,0,6.5),3);const S=F.sub(0,0,-.05);S.b(0,3.3,-.08,1.6,.9,.12,C.stone);S.b(0,3.4,-.16,.9,.7,.05,0x9c3034);S.b(0,3.6,-.2,.5,.2,.04,0xe0b94a)}
  if(l===2){F.b(0,-.02,d/2,g,.24,d,0x8a8374);for(const [z,t] of [[0,0],[d,2]])battlement(F.sub(0,.2,z,t),g,c)}}
 const A=f.owner(0,3).sub(0,3*H,0);both(s=>{const K=A.sub(s*X,0,d/2-.7);K.b(0,-.02,0,tw+.3,.24,d+1.7,0x7d776a);for(const [x,z,t,l] of [[0,-(d+1.4)/2-.1,0,tw+.2],[0,(d+1.4)/2+.1,2,tw+.2],[tw/2+.1,0,3,d+.6],[-tw/2-.1,0,1,d+.6]])battlement(K.sub(x,.2,z,t),l,c);K.b(0,.2,0,.12,6,.12,dark,wood);for(let i=0;i<5;i++)K.b(.24+i*.36,4.8+.04*(i%2),.03*(i%2),.36,1.1,.04,s>0?0xb3262a:0x24428a,wood)})
}
// Broken walls and arches of a priory.
function ruins(f,{w,seed,C}){
 const d=30,c=C.wall,F=f.owner(0,0);F.b(0,-.16,d/2,w,.18,d,0x7f8a5e,1);const broke=(K,len,seedy,hs)=>{const n=Math.round(len/2.6);for(let i=0;i<n;i++){const h=1.2+roll(seedy,i,9)*.75,x=(i+.5)*len/n-len/2;ashlar(K.sub(x,-.5,0),len/n,h+.5,.8,hs&&h>4?[{x:0,w:1,sill:1.7,h:Math.min(2.4,h-2.2)}]:[],c,{seed:seedy+i})}}
 both(s=>broke(F.sub(s*w/2,0,d/2,s>0?3:1),d,seed+s*3,true));broke(F,w*.36,seed+5);const G=F.sub(0,0,d-1);ashlar(G,w,3,1,[{x:0,w:3.4,sill:.8,h:2.2}],c,{seed});both(s=>{for(let i=0;i<9;i++)G.b(s*(1.95+.1*(i%2)-Math.max(0,i-4)*.38),3+i*.85,.5,1-(i>5?.2:0),.85,1,tint(c,(i%3)*4))});G.b(0,10.4,.5,1.2,.7,1,tint(c,6))
 for(let i=0;i<5;i++)both(s=>{const h=2+roll(seed,i*3+s,6)*.8,a=F.sub(s*w*.27,0,3.5+i*4.8);a.b(0,-.4,0,1.5,.75,1.5,tint(c,-6));for(let k=0;k<Math.round(h/.8);k++)a.b(0,.35+k*.8,0,1.05,.79,1.05,tint(c,(k%3)*4),post);if(i%2===0&&roll(seed,i+s,3))a.b(.6*s,0,1.3,1,.6,.8,tint(c,3))});for(let i=0;i<12;i++)F.b((roll(seed,i,100)/100-.5)*(w-3),0,2+roll(seed,i+30,100)/100*(d-5),.6+.1*(i%4),.35+.1*(i%3),.7,tint(c,(i%4)*4))
}
export const countryside={
 'Thatched cottage':{width:[8.6,12],w:9.6,depth:7.4,floors:2,scheme:9,note:'timber frame, dormers and a straw roof',draw:thatched,C:{wall:0xece5d2,relief:0xd8cfb8,stone:0xb9b1a0,door:0x4a5a3c,joinery:0xe9e3d3}},
 Barn:{width:[9,16],w:12,depth:21,floors:1,scheme:14,note:'timber frame full of straw, with a hay cart',draw:barn,C:{wall:0x4a3c30,door:0x5b4a3a,roof:0x7a4a38}},
 Cowshed:{width:[9,30],w:18,depth:11,floors:1,scheme:13,note:'open front, feed troughs and cows',draw:cowshed,C:{wall:0x6a6456,door:0x4d5d50}},
 Windmill:{width:[8.4,8.4],w:8.4,depth:8.4,floors:4,most:6,scheme:10,note:'white tower, winding stair and four sails',draw:windmill,C:{wall:0xeae5d8,door:0x3d5a4a}},
 'Village hall':{width:[9,15],w:11,depth:17,floors:1,scheme:21,title:'Village Hall',note:'a stage, a piano and rows of chairs',draw:hall,C:{wall:0x8f5a48,relief:0x6d4335,stone:0xcabfa8}},
 School:{width:[19,44],w:28,depth:11.4,floors:2,most:3,scheme:4,title:'Primary School',note:'classrooms along a corridor',draw:school,C:{wall:0x96604a,relief:0x744735,stone:0xd2c7ae,door:0x24428a}},
 'Castle wall':{width:[6,30],w:20,depth:3.6,floors:2,scheme:5,note:'a passage inside and a walk along the top',draw:curtain,C:{wall:0x9a9382,stone:0xb5ad9a}},
 'Castle tower':{width:[9,13],w:10.6,depth:10.6,floors:4,most:6,scheme:5,note:'round, with a winding stair',draw:roundTower,C:{wall:0x969080,stone:0xb5ad9a}},
 'Castle gatehouse':{width:[14,20],w:17,depth:11,floors:3,scheme:5,note:'a portcullis between two towers',draw:gatehouse,C:{wall:0x9a9382,stone:0xb8b09d}},
 'Castle keep':{width:[20,28],w:24,depth:24,floors:4,scheme:5,note:'great hall, throne, chambers and armoury',draw:keep,C:{wall:0x9d9685,stone:0xbab2a0}},
 'Priory ruins':{width:[12,20],w:15,depth:30,floors:1,scheme:5,note:'broken arches on the grass',draw:ruins,C:{wall:0xa09a88,stone:0xbab2a0}}
}
