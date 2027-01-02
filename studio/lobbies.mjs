// The ground floors of tall buildings: front doors that open, and a lobby of
// one of four kinds. Drawn from the middle of the floor, with the street at -z.
// The core stands in the middle; its lifts and stair face the street.
import {recipe} from './bell-frame.mjs'
import {tint,accent} from './bell-recipes.mjs'
import {parts} from './civic.mjs'
import {both,repeat} from './stone.mjs'
import {counter,seats} from './blocks.mjs'
const {strip,sign,put,floorTiles,room}=parts
const metal=4,pane=5,wood=6,lit=7,leaf=8,lamp=32775,post=256,steel=0x89969d,ink=0x18232a,ember=0xffdb99,chalk=0xefe9d8,brass=0xc7a253,cw=9,cd=7.2
// Pairs of hinged glass doors under a fixed light, `w` wide in all. Two pairs
// leave room for a pier between them.
export const doorset=recipe('glass doors',false,(f,w,h,{c=0x3b4449,pairs=1,glass=0x9fc6cc,brassy=false}={})=>{
 const L=.94,D=2.34,grip=brassy?brass:0xd3d8d9,pier=pairs>1?1.3:0,mid=pairs>1?[-(pier/2+L+.05),pier/2+L+.05]:[0],inner=pairs>1?pier/2:0,outer=mid.at(-1)+L+.05
 f.b(0,D,.14,w,.07,.16,c,metal);f.b(0,D+.07,.14,w-.02,h-D-.07,.03,glass,pane)
 if(pairs>1){f.b(0,.1,.14,pier-.1,D-.1,.03,glass,pane);f.b(0,0,.14,pier-.1,.1,.08,c,metal);both(s=>f.b(s*(inner-.03),0,.14,.06,D,.16,c,metal))}
 both(s=>{f.b(s*(outer+.03),0,.14,.06,D,.16,c,metal);const r=w/2-outer-.06;if(r>.12){f.b(s*(w/2-r/2),.1,.14,r,D-.1,.03,glass,pane);f.b(s*(w/2-r/2),0,.14,r,.1,.08,c,metal)}})
 for(const x of mid)both(s=>f.leaf(x+s*(L/2+.005),.14,L,{way:false,side:false,right:s>0,face:.03},P=>{both(q=>P.b(q*(L/2-.05),.02,0,.08,D-.05,.05,c,metal));P.b(0,.02,0,L-.18,.14,.05,c,metal);P.b(0,D-.13,0,L-.18,.1,.05,c,metal);P.b(0,.16,0,L-.18,D-.29,.02,glass,pane);both(q=>P.b(-s*(L/2-.16),.75,q*.07,.035,.8,.035,grip,metal))}))
 for(const x of mid)f.b(x,.0,.95,1.9,.014,1.4,0x33383a,wood)
})
export const plate=(f,t,x,y,z,w,c=0x1d6b45,h=.3)=>{f.b(x,y,z+.03,w,h+.16,.06,c,metal);sign(f,t,x,y+.08,h,0xf6f1e2,w-.16,z-.02)}
const gates=(F,z)=>{for(let i=0;i<6;i++){const x=-3+i*1.2;F.b(x,0,z,.2,.9,1.3,steel,metal);F.b(x,.9,z,.24,.12,1.3,ink,metal);F.b(x,1.02,z-.45,.12,.02,.2,0x4fd08a,lamp);if(i<5)both(s=>F.b(x+.6+s*.36,.35,z,.2,.55,.03,0x9fd4dc,pane))}both(s=>{F.b(s*4.15,0,z,1.9,.95,.05,0x9fc6cc,pane);F.b(s*4.15,.95,z,1.9,.05,.08,steel,metal)})}
const table=(F,x,z,c)=>{F.b(x,.01,z,.5,.03,.5,ink,metal);F.b(x,.04,z,.07,.7,.07,steel,metal);F.b(x,.74,z,.85,.04,.85,chalk,wood);for(let t=0;t<4;t++){const a=F.sub(x,0,z,t);a.b(0,.43,-.75,.42,.05,.42,c,wood);a.b(0,.48,-.94,.42,.42,.04,c,wood);both(s=>a.b(s*.17,.0,-.75,.04,.43,.38,steel,metal));a.who('sit',0,.49,-.73,0,{p:.28})}}
export const lounge=(F,x,z,turn,c)=>{const f=F.sub(x,.013,z,turn);f.b(0,0,0,4,.012,3.2,tint(c,-26),wood);both(s=>{f.b(0,.12,s*1.15,2.3,.3,.8,c,wood);f.b(0,.42,s*1.45,2.3,.42,.2,c,wood);both(q=>f.b(q*1.15,.12,s*1.15,.2,.5,.8,tint(c,-8),wood));f.who('sit',s*.5,.44,s*1.03,s>0?2:0,{as:'smart',p:.5});f.who('sit',-s*.5,.44,s*1.03,s>0?2:0,{p:.25})});f.b(0,.02,0,1.3,.34,.7,0x4a2e20,wood);f.b(.2,.36,0,.3,.03,.22,0xb3262a,wood)}
export const trough=(F,x,z,l,along=true,k=0)=>{const f=F.sub(x,0,z,along?0:1);f.b(0,0,0,l,.55,.7,[0x4a4438,0x5d666a,0xd6cfbf][k%3]);f.b(0,.5,0,l-.12,.08,.58,0x3b2c20);repeat(l-.2,.5,(u,i)=>f.b(u,.58,0,.42,.45+.22*((i*7+k)%3),.46,[0x4f7d3c,0x5f8a42,0x3f6b38][(i+k)%3],leaf))}
const pendant=(F,x,H,z,drop,r,c=brass)=>{F.b(x,H-.18-drop,z,.04,drop,.04,ink,metal);for(let t=0;t<2;t++)F.sub(x,0,z,t).b(0,H-.3-drop,0,r,.14,.18,ember,lamp);F.b(x,H-.16-drop,z,r*.7,.05,r*.7,c,metal)}
const desk=(F,x,z,turn,w,c,top,title)=>{const f=F.sub(x,.012,z,turn);counter(f,w,c,top,[-w*.24,w*.24]);f.b(0,0,.95,w-.6,.012,1.1,0x33383a,wood);f.b(0,1.4,1.75,w+.4,1.5,.1,c,wood);both(s=>f.b(s*(w/2),0,1.75,.12,1.4,.1,ink,metal));sign(f,title,0,1.95,.36,ember,w,1.66);both(s=>{f.b(s*w*.24,.42,.85,.46,.08,.46,ink,wood);f.b(s*w*.24,.5,1.06,.46,.5,.06,ink,wood);f.b(s*w*.24,0,.85,.08,.42,.08,steel,metal)})}
const kinds=[
 // A double-height hall of stone, with a long desk and somewhere soft to wait.
 (F,g)=>{const {w,d,H,seed,title,zf,zr,Df}=g,s0=seed%2?-1:1,m=[0x6b4a3a,0x3a4a50,0x5a3a40,0x4a4a3c][seed%4]
  floorTiles(F,-w/2+.5,w/2-.5,-d/2+.4,-cd/2-.2,0xddd6c6,0xb9b1a0,1.6);floorTiles(F,-w/2+.5,w/2-.5,cd/2+.2,d/2-.4,0xddd6c6,0xb9b1a0,2)
  for(const x of [-w*.27,w*.27])for(const z of [zf,zr]){F.b(x,0,z,1.3,.35,1.3,tint(m,-10));F.b(x,.35,z,1,H-.95,1,0xe2dccd,post);F.b(x,H-.6,z,1.3,.42,1.3,tint(0xe2dccd,-10));for(let t=0;t<4;t++)F.sub(x,0,z,t).b(0,2.1,-.53,.16,.7,.06,ember,lamp)}
  desk(F,s0*(w/2-3.4),zf,s0>0?1:3,Math.min(5,Df-2),m,0xe6e0d2,title);lounge(F,-s0*(w/2-3),zf,1,0x5a6b74);trough(F,-s0*(w/2-1),zf,Math.min(6,Df-2),false,seed)
  both(s=>{F.b(s*4.7,.9,0,.08,3.6,5.4,m,wood);for(let i=0;i<5;i++)for(let k=0;k<4;k++)F.b(s*4.77,1.1+k*.82,(i-2)*1,.05,.7,.86,tint(accent(seed+i*3+k),(i+k)%2*10),wood);lounge(F,s*(w*.27+2.6>w/2-2.2?w/2-2.4:w/2-3),zr,1,m);strip(F,s*w*.14,H-.18,zf,2.4,.4);strip(F,s*w*.14,H-.18,zr,2.4,.4);trough(F,s*(cw/2+1.6),zr+Df/2-1.4,2.6,true,seed+1)})
  for(let i=-1;i<2;i++)pendant(F,i*w*.27,H,zf+(i?0:-.6),1.3,2.2);tables(F,-2.4,2.4,zr,2,m)
 },
 // Shops and a cafe down each side, behind a row of columns.
 (F,g,report)=>{const {w,d,H,seed,title,zf,zr,Df,C}=g,deep=Math.min(7,(w-cw)/2-2.4),l=d-1.6,n=Math.max(2,Math.round(l/8)),L=l/n,h=3,list=[['Coffee house','CAFE'],['Newsagent','NEWS'],['Florist','FLOWERS'],['Bakery','BAKERY'],['Barber','BARBER'],['Bookshop','BOOKS'],['Tea room','TEA'],['Phones','PHONES'],['Cards','GIFTS'],['Optician','OPTICIAN'],['Travel agent','TRAVEL']],G={C,seed,mat:0,level:0,h,head:'Concrete',win:{}}
  floorTiles(F,-w/2+deep+.5,w/2-deep-.5,-d/2+.4,-cd/2-.2,0xe2ddd0,0x8f8a7e,1.2);floorTiles(F,-w/2+deep+.5,w/2-deep-.5,cd/2+.2,d/2-.4,0xe2ddd0,0x8f8a7e,1.2)
  both(s=>{const X=s*(w/2-.45-deep),x0=s<0?-w/2+.45:w/2-.45-deep;for(let i=0;i<n;i++){const z0=-l/2+i*L,[k,t]=list[(seed*3+i*2+(s>0?1:0)+i*(s>0?3:0))%list.length],c=[0x1f5a43,0x7b2430,0x1f3350,0x6b4a1f,0x4a2f5a][(seed+i+(s>0?2:0))%5]
    room(F,G,report,k,x0+.05,z0+.08,deep-.1,L-.16,[{side:s>0?3:1,at:L/2,width:1.9,open:true}],[]);if(i)F.b(x0+deep/2,0,z0,deep,h,.12,0xe1d9c9)
    const K=F.sub(X,0,z0+L/2,s>0?3:1),half=(L-1.9)/2;both(q=>{K.b(q*(.95+half/2),.35,.02,half-.1,h-.75,.03,0x9fc6cc,pane);K.b(q*(.95+half/2),0,.02,half-.02,.35,.12,c,wood);K.b(q*.98,0,.02,.08,h,.14,c,wood);K.b(q*(L/2-.05),0,.02,.1,h,.16,c,wood)});K.b(0,h-.42,-.02,L-.04,.62,.16,c,wood);sign(K,t,0,h-.3,.36,0xf6f1e2,L-1,-.13);K.b(0,h+.24,-.2,L-.4,.05,.1,ember,lamp);strip(F,x0+deep/2,h,z0+L/2,1.6,.4)}
   F.b(x0+deep/2,h,0,deep,.16,l,0xd9d4c6);for(let i=0;i<=n;i++){const z=-l/2+i*L+(i?i===n?-.4:0:.4),x=X-s*1.5;if(Math.abs(x)<cw/2+.5)continue;F.b(x,0,z,.6,.3,.6,0x6f675a);F.b(x,.3,z,.42,H-.48,.42,0xe6e0d2,post);F.b(x,H-.5,z,.7,.32,.7,0xd2cab8)}
   for(let i=0;i<3;i++)strip(F,s*2.4,H-.18,zf+(i-1)*Df*.28,1.6,.35);trough(F,X-s*.0-s*1.5,zr+1,2.2,false,seed)})
  desk(F,0,-cd/2-Math.min(Df-3.4,6.2)+.4>-d/2+3?zr+Df/2-3:zr,0,3.4,0x35495d,0xe6e0d2,title);tables(F,-3,3,zr-Df*.18,3,0x7b2430)
 },
 // A tall glass hall with trees, and a floor of its own half way up at the back.
 (F,g)=>{const {w,d,H,seed,title,zf,zr,Df}=g,y=3,z0=cd/2+.35,z1=d/2-.5,n=Math.max(2,Math.round((w-1)/8)),c=[0x2f6f86,0x7a5a2f,0x3f6a4a][seed%3],sx=w/2-2,run=15*.28
  floorTiles(F,-w/2+.5,w/2-.5,-d/2+.4,-cd/2-.2,0xc9cdcb,0xaab0ae,1.8);floorTiles(F,-w/2+.5,w/2-.5,z0,d/2-.4,0xc9cdcb,0xaab0ae,1.8)
  // The open stair climbs along the side wall to the upper floor.
  const zs=z0-run;for(let i=0;i<16;i++)if(i<15){F.b(sx,Math.max(0,(i+1)*y/16-.14),zs+(i+.5)*.28,1.5,Math.min(.14,(i+1)*y/16),.285,0x9b6b43,wood)}both(s=>{for(let i=0;i<5;i++)F.b(sx+s*.77,(i*3+1)*y/16,zs+(i*3+1.5)*.28,.04,1.25,.84,0x9fd4dc,pane);})
  for(let i=0;i<n;i++)F.b(-w/2+.5+(i+.5)*(w-1)/n,y-.18,(z0+z1)/2,(w-1)/n,.18,z1-z0,0xd9d4c6);for(let i=0;i<n;i++)for(const z of [z0+.5,z1-1.6])if(!(i===0&&0))F.b(-w/2+.5+(i+.5)*(w-1)/n,0,z,.3,y-.18,.3,steel,metal|post)
  const a=-w/2+.5,b=sx-.85;F.b((a+b)/2,y,z0+.06,b-a,1,.03,0x9fd4dc,pane);F.b((a+b)/2,y+1,z0+.06,b-a,.05,.07,steel,metal)
  for(let i=0;i<n;i++){const x=-w/2+.5+(i+.5)*(w-1)/n;strip(F,x,y-.18,zr,1.6,.35);strip(F,x,H-.18,zr,1.6,.35);strip(F,x,H-.18,zf,2,.4);if(i%2)lounge(F.sub(0,y,0),x+1.8,zr,0,c);else table(F.sub(0,y,0),x+1.6,zr,c);trough(F.sub(0,y,0),x,z1-.5,2.4,true,seed+i)}
  tables(F,-w/2+3,-1,zr,3,c);both(s=>put(F,'bookcase',s*2.2,cd/2+.45,2));for(let i=0;i<3;i++)put(F,'cooler',4+i*2.2,cd/2+.5,2);trough(F,w/4,zr,3,true,seed)
  desk(F,-(w/2-3.4),zf,3,4,0xe6e0d2,0x35495d,title);both(s=>{const x=s*w*.25,z=zf-.2;F.b(x,0,z,2.4,.5,2.4,0x5d666a);F.b(x,.5,z,2.2,.04,2.2,0x3b2c20);put(F,'tree',x,z,0,{},.5);F.b(x,.14,z-1.42,2,.32,.44,0x9b6b43,wood);F.b(x,.14,z+1.42,2,.32,.44,0x9b6b43,wood)})
  for(let i=0;i<14;i++){const q=i/14*Math.PI*4;F.b(Math.sin(q)*(.5+i*.05),H-.7-i*.13,-cd/2-Df*.42+Math.cos(q)*(.5+i*.05),.5,.07,.5,i%3?brass:c,metal);if(i%3===0)F.b(Math.sin(q)*(.5+i*.05),H-.7-i*.13,-cd/2-Df*.42+Math.cos(q)*(.5+i*.05),.02,.5+i*.13,.02,ink,metal)}
 },
 // A bank hall: tellers behind glass, desks, cash machines and the vault.
 (F,g)=>{const {w,d,H,seed,title,zf,zr,Df}=g,green=[0x1f5a43,0x1f3350,0x5a2430][seed%3],n=Math.max(3,Math.floor((w-6)/2.4)),z=d/2-3.1
  floorTiles(F,-w/2+.5,w/2-.5,-d/2+.4,-cd/2-.2,0xe8e4da,0x4a4d4c,1);floorTiles(F,-w/2+.5,w/2-.5,cd/2+.2,d/2-.4,0xe8e4da,0x4a4d4c,1)
  for(let i=0;i<n;i++){const x=(i-(n-1)/2)*2.4,K=F.sub(x,.012,z);counter(K,2.2,green,0xd9d2c0,[0]);K.b(0,1.08,-.1,2.2,1.1,.03,0x9fd4dc,pane);both(s=>K.b(s*1.12,1.08,-.1,.06,1.2,.1,brass,metal));K.b(0,2.2,-.1,2.3,.1,.14,brass,metal);K.b(0,2.32,-.1,.5,.3,.08,ink,metal);K.b(0,2.36,-.15,.34,.2,.02,i%3?0x4fd08a:0xff5a4a,lamp);K.b(0,.42,.85,.46,.08,.46,ink,wood);K.b(0,.5,1.06,.46,.5,.06,ink,wood);K.b(0,0,.85,.08,.42,.08,steel,metal)}
  F.b(0,2.5,z-.1,Math.min(w-4,n*2.4),.7,.2,green,wood);sign(F,title||'Bank',0,2.65,.42,ember,8,z-.24)
  for(let k=0;k<2;k++)for(let i=0;i<5;i++){const x=(i-2)*1.7,q=z-1.9-k*1.1;F.b(x,0,q,.3,.04,.3,brass,metal);F.b(x,.04,q,.05,.92,.05,brass,metal);if(i<4)F.b(x+.85,.78,q,1.65,.06,.03,0x7b2430,wood)}
  both(s=>{for(let i=0;i<3;i++){const K=F.sub(s*4.66,0,(i-1)*1.5,s>0?1:3);K.b(0,.25,0,1,1.7,.3,green,metal);K.b(0,1.25,-.17,.5,.36,.02,0x7fc4e8,lamp);K.b(0,.95,-.2,.5,.1,.14,steel,metal);K.b(0,1.75,-.17,.8,.16,.02,ember,lamp)}
   const x=s*(w/2-3);for(let i=0;i<2;i++){const q=zf+(i-.5)*Math.min(4.2,Df*.45);put(F,'desk',x,q,s>0?3:1);F.b(x-s*1.5,0,q,.05,1.5,2,0x9fd4dc,pane);F.b(x-s*1.5,1.5,q,.07,.05,2,brass,metal)}put(F,'plant',s*(w/2-1.3),-d/2+1.4,0,{size:.8});seats(F.sub(s*(w/2-1.2),.013,1,s>0?1:3),4,green);for(let i=0;i<2;i++)strip(F,s*w*(.12+i*.2),H-.18,zr,2.2,.4)})
  for(const t of [0,2])counter(F.sub(0,.02,zf-.2+(t?.3:-.3),t),2.2,green,0xd9d2c0,[]);
  // The vault, its round door standing open beside the core.
  const V=F.sub(0,0,cd/2+.02,2);V.b(0,0,-.1,4,3.6,.2,0x8f8a7e);for(let i=0;i<9;i++){const u=(i-4)*.34,k=2*Math.sqrt(Math.max(.02,1.6*1.6-u*u));V.b(0,1.75+u-.17,-.24,k,.345,.12,i%2?0xb9c0c2:0xaab1b4,metal)}for(let t=0;t<4;t++)V.b(t%2?0:(t-1)*1.1,t%2?1.75+(t-2)*1.1-.1:1.65,-.34,.2,.2,.1,brass,metal);V.b(0,1.68,-.36,1.1,.14,.08,brass,metal);V.b(0,1.2,-.36,.14,1.1,.08,brass,metal)
  desk(F,w*.27,zf-Df*.05,2,3,green,0xd9d2c0,'Welcome');for(let i=-1;i<2;i++)pendant(F,i*w*.27,H,zf,1.5,2.6)
 }
]
export function tables(F,x0,x1,z,n,c){for(let i=0;i<n;i++)table(F,x0+(i+.5)*(x1-x0)/n,z+(i%2-.5)*.5,c)}
export const lobbyKinds=kinds.length
export const lobby=recipe('interior',false,(F,w,d,H,seed,title,C,report,kind=seed%kinds.length)=>{
 const Df=d/2-cd/2,zf=-(d/2+cd/2)/2,g={w,d,H,seed,title,C,Df,zf,zr:-zf};if(Df>7.4){
  const z=-cd/2-3.1
  gates(F,z)
  // Stand by the fixed side panels, facing the doors, outside the five lanes.
  both(side=>F.who('guard',side*3.94,0,z-.84,2,{as:'guard'}))
 }
 plate(F,'Lifts',1.55,2.62,-cd/2-.24,4,0x35495d,.34);plate(F,'Stairs',-2.65,2.3,-cd/2-.24,1.6);F.b(-2.65,.0,-cd/2-.8,1.6,.016,1,0x33383a,wood)
 // A pale ceiling, mats from the doors to the lifts, and planting beside the way in.
 for(const [x,z,W,D] of [[0,zf,w-1,Df-.7],[0,-zf,w-1,Df-.7],[-(w+cw)/4,0,(w-cw)/2-1,cd],[(w+cw)/4,0,(w-cw)/2-1,cd]]){const n=Math.max(1,Math.round(W/9));for(let i=0;i<n;i++)F.b(x+((i+.5)/n-.5)*W,H-.21,z,W/n-.02,.035,D,0xf0ede4)}
 const rug=[0x35495d,0x6b2f36,0x3f5a4a,0x4a4438][seed%4],l=Df-4.2;if(l>1.5){both(s=>F.b(s*1.6,.013,-d/2+1.7+l/2-.2,1.8,.012,l,rug,wood));both(s=>{for(let z=-d/2+2.6,i=0;z<-cd/2-4.4;z+=2.9,i++)i%2?F.b(s*5.4,.012,z,.55,.44,1.7,0x4a5560,wood):trough(F,s*5.4,z,2,false,seed+i)})}
 kinds[kind](F,g,report)
})
