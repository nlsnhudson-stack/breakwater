// Larger buildings made a floor at a time: rooms on both sides of a corridor,
// a stair at the end, and a front to suit. Hotels, clinics, hospitals,
// colleges and offices all come from here.
import {recipe,hash} from './bell-frame.mjs'
import {recipes as bell,tint,accent} from './bell-recipes.mjs'
import {cornice,course,quoins} from './facades.mjs'
import {parts} from './civic.mjs'
import {both,repeat,roll} from './stone.mjs'
import {kinds,space} from './workplaces.mjs'
const {slab,flight,stairSpace,box,flatRoof,stud,room,floorTiles,strip,sign,wins,put,proud,T}=parts
const metal=4,pane=5,wood=6,lamp=32775,steel=0x89969d,ink=0x18232a,chalk=0xefe9d8,ember=0xffdb99
// ---- Furniture for public rooms ---------------------------------------------
export const couch=recipe('couch',true,f=>{f.b(0,0,0,.62,.62,1.7,0xd6dbd8,metal);f.b(0,.62,0,.66,.12,1.86,0x3d6f86,wood);f.b(0,.74,.66,.6,.1,.4,chalk,wood);f.b(0,.745,-.2,.5,.012,1.3,0xf4f2ea,wood)})
export const wardBed=recipe('hospital bed',true,(f,seed=1)=>{for(const z of [-.9,.9]){f.b(0,0,z,.9,.95,.05,0xc7ccca,metal)}f.b(0,.42,0,.9,.1,1.86,0xb7bdbb,metal);f.b(0,.52,0,.86,.16,1.8,chalk,wood);f.b(0,.68,-.25,.88,.05,1.3,[0x6fa7b5,0x7fae8c,0x8c9cc4][seed%3],wood);f.b(0,.68,.68,.6,.12,.36,0xf6f4ec,wood);both(s=>f.b(s*.46,.62,.1,.03,.28,1.1,steel,metal));if(roll(seed,3,3)){f.b(0,.73,.1,.42,.2,1.2,[0x6fa7b5,0x7fae8c,0x8c9cc4][seed%3],wood);f.b(0,.8,.7,.22,.2,.24,[0xd9a27e,0x8a5a3c,0xecc4a4][seed%3],wood)}})
export const monitorStand=recipe('monitor stand',true,f=>{f.b(0,0,0,.5,.05,.5,ink,metal);f.b(0,.05,0,.06,1.7,.06,steel,metal);f.b(0,1.3,-.06,.4,.32,.08,ink,metal);f.b(0,1.34,-.105,.34,.24,.01,0x4fd08a,lamp);f.b(.16,1.75,0,.3,.03,.03,steel,metal);f.b(.28,1.42,0,.12,.33,.05,0xcfe4e6,pane)})
export const curtainRail=(f,w,h=2.2,c=0x7fb0b4)=>{f.b(0,h,0,w,.03,.03,steel,metal);repeat(w,.3,(x,i)=>f.b(x,.25,.02*(i%2),.29,h-.25,.05,tint(c,(i%2)*8),wood))}
export const seats=recipe('waiting seats',true,(f,n=4,c=0x2f6f86)=>{f.b(0,.36,0,n*.58,.05,.08,steel,metal);both(s=>{f.b(s*(n*.29-.15),0,0,.05,.38,.42,steel,metal)});for(let i=0;i<n;i++){const x=(i-(n-1)/2)*.58;f.b(x,.41,0,.52,.05,.46,c,wood);f.b(x,.44,.22,.52,.44,.05,c,wood)}})
export const machine=recipe('vending machine',true,(f,seed=1)=>{const c=[0xb3262a,0x24428a,0x23282b][seed%3];f.b(0,0,0,.95,1.9,.75,c,metal);f.b(-.12,.55,-.385,.6,1.2,.02,0xffe9c0,lamp);for(let i=0;i<4;i++)for(let k=0;k<4;k++)f.b(-.33+k*.14,.62+i*.28,-.4,.09,.2,.02,accent(i*4+k),wood);f.b(.34,.9,-.385,.14,.4,.02,ink,metal);f.b(-.1,.15,-.385,.6,.22,.02,ink,metal)})
export const lift=recipe('lift doors',false,(f,c=steel)=>{f.b(0,0,0,1.5,2.4,.08,tint(c,-20),metal);both(s=>f.b(s*.31,.02,-.05,.6,2.1,.04,tint(c,s*4),metal));f.b(0,2.18,-.06,.5,.14,.03,ember,lamp);f.b(.92,1.05,-.03,.1,.22,.04,steel,metal);f.b(.92,1.13,-.055,.05,.05,.02,ember,lamp)})
// `sit`: where the chairs behind it are. Without it whoever serves is standing.
export const counter=recipe('counter',true,(f,w=3,c=0x3d2c22,top=0xd9d2c0,sit)=>{f.b(0,0,0,w,1.02,.55,c,wood);f.b(0,1.02,-.06,w+.1,.06,.75,top,wood);repeat(w,.8,(x,i,n)=>f.b(x,.12,-.285,w/n-.12,.75,.02,tint(c,10),wood));f.b(w*.25,1.08,.05,.44,.03,.3,ink,metal);f.b(w*.25,1.1,.14,.5,.36,.03,ink,metal);f.b(-w*.3,1.08,0,.24,.3,.16,0x6f9a5c,8)})
// Stairs that go back on themselves, one storey at a time, all in the same
// place: half a flight up on the left, a landing, then back on the right. Drawn
// from the middle of the floor's edge, looking up; \`wide\` across, \`long\` in
// all. A high lobby takes four halves, with a landing above the way in.
export const stairLong=(...rises)=>1.1+.28*(Math.max(...rises.map(r=>Math.ceil(r/halves(r)/.188)))-1)
const halves=r=>r>5?4:2
export const dogleg=recipe('dogleg stairs',false,(f,wide,long,rise,above,below,c=0xb4afa2)=>{
 const rail=0x2b3438,gap=.14,W=(wide-gap)/2,x=(W+gap)/2
 if(above){
  const n=halves(rise),up=rise/n,k=Math.ceil(up/.188),r=up/k,go=(k-1)*.28,land=long-go
  for(let q=0;q<n;q++){const s=q%2?1:-1,y=q*up,at=i=>s<0?(i+.5)*.28:go-(i+.5)*.28
   for(let i=0;i<k-1;i++){const lo=Math.max(0,y+i*r-.13);f.b(s*x,lo,at(i),W-.01,y+(i+1)*r-lo,.281,c);f.b(s*x,y+(i+1)*r-.03,at(i)-s*-.125,W-.01,.032,.04,0x4d5a5e,metal)}
   for(let i=0;i<k-1;i+=3){const m=Math.min(3,k-1-i),mid=at(i+(m-1)/2);f.b(s*.035,y+(i+1)*r-.1,mid,.03,1.02+(m-1)*r*.5,m*.28,tint(rail,8),metal);f.b(s*.035,y+(i+1)*r+.92+(m-1)*r*.5,mid,.055,.05,m*.28,rail,metal)}
   if(q%2===0)f.b(0,y+up-.16,go+land/2,wide-.01,.16,land,c);else if(q<n-1)f.b(0,y+up-.16,-.62,wide-.01,.16,1.24,c)
  }
  f.b(0,rise/n+2.1,long-.04,.7,.07,.07,ember,lamp)
 }
 if(below&&!above){f.b(-x,0,.03,W,1,.05,rail,metal);f.b(-x,1,.03,W,.05,.07,tint(rail,10),metal)}
})
// The way out on to a roof, over the hole `q` the stairs come up through.
export const stairHouse=recipe('stair house',false,(R,q)=>{const x=(q.x0+q.x1)/2,w=q.x1-q.x0,z0=q.z0-1.5,l=q.z1-z0,c=0xc4c1b5;both(s=>R.b(x+s*(w/2+.1),.04,(z0+q.z1)/2,.2,2.5,l,c));R.b(x,.04,q.z1+.1,w+.4,2.5,.2,c);both(s=>R.b(x+s*(w/2+.2+.5)/2,.04,z0-.1,w/2+.2-.5,2.5,.2,c));R.b(x,2.2,z0-.1,1,.34,.2,c);R.b(x,2.54,(z0+q.z1)/2,w+.6,.16,l+.6,0x6b6f6e,metal);R.b(x,2.3,z0-.3,.4,.12,.16,ember,lamp);strip(R,x,2.54,z0+.7,.8,.2);R.leaf(x,z0-.1,.94,{way:false,side:false,shut:false,face:.03},L=>{L.b(0,.06,0,.94,2.12,.06,0x35524a,metal);L.b(.36,1,0,.05,.16,.14,steel,metal)})})
// Whole rooms, drawn from the middle of the wall their door is in, looking in.
export const suites={
 hotel:(F,x0,z0,w,d,dir,s)=>{const cx=x0+w/2,Z=k=>dir>0?z0+k:z0+d-k,t=dir>0?0:2,c=[0x24464a,0x6d2f36,0x34466b][s%3];bell.carpet(F.sub(cx,.013,z0+d/2),w-.2,d-.2,c);put(F,'bed',cx+.4,Z(d-1.15),t,{w:1.6});both(q=>put(F,'bedside',cx+.4+q*1.15,Z(d-.35),t));put(F,'desk',x0+.5,Z(d*.42),1);put(F,'armchair',x0+w-.6,Z(d*.45),3);put(F,'wardrobe',x0+.8,Z(.4),dir>0?2:0,{w:1.2});F.b(cx+.4,1.5,Z(d-.04),1.3,.8,.05,0xc7a253,wood);F.b(cx+.4,1.56,Z(d-.07),1.18,.68,.03,accent(s),wood);strip(F,cx,F.H,z0+d/2,.6,.6)},
 consult:(F,x0,z0,w,d,dir,s)=>{const cx=x0+w/2,Z=k=>dir>0?z0+k:z0+d-k;floorTiles(F,x0+.03,x0+w-.03,z0+.03,z0+d-.03,0xaebfc2,0xb8c8ca,1.2);couch(F.sub(x0+.55,.013,Z(d-1.4)));put(F,'desk',x0+w-.5,Z(d-1.3),3);put(F,'basin',x0+.35,Z(1.2),1);put(F,'filing',x0+w-.4,Z(d-2.6),3);F.b(cx,1.4,Z(d-.04),.6,.85,.03,chalk,wood);F.b(cx,1.6,Z(d-.07),.1,.55,.02,0xc4646a,wood);curtainRail(F.sub(x0+1.05,.013,Z(d-1.4),1),1.9,2.1);strip(F,cx,F.H,z0+d/2,1.2,.4)},
 ward:(F,x0,z0,w,d,dir,s)=>{const n=Math.max(1,Math.floor(w/2.6)),Z=k=>dir>0?z0+k:z0+d-k;floorTiles(F,x0+.03,x0+w-.03,z0+.03,z0+d-.03,0xb8c4c4,0xc1cccb,1.2);for(let i=0;i<n;i++){const x=x0+(i+.5)*w/n;wardBed(F.sub(x,.013,Z(d-1.15),dir>0?0:2),s+i);monitorStand(F.sub(x+.75,.013,Z(d-.6),dir>0?0:2));put(F,'bedside',x-.8,Z(d-.35),dir>0?0:2);if(i)curtainRail(F.sub(x-w/n/2,.013,Z(d-1.2),1),2,2.2,[0x7fb0b4,0xa9b98a,0xb9a3c4][s%3]);F.b(x,1.5,Z(d-.05),1.3,.16,.06,0xd6dbd8,metal);F.b(x,1.55,Z(d-.09),.4,.06,.03,ember,lamp);if(roll(s,i,2))put(F,'armchair',x+.7,Z(d-2.6),1)}strip(F,x0+w*.3,F.H,z0+d/2,1.3,.4);strip(F,x0+w*.7,F.H,z0+d/2,1.3,.4)},
 desks:(F,x0,z0,w,d,dir,s)=>{const nx=Math.max(1,Math.floor(w/2.3)),nz=Math.max(1,Math.floor((d-.8)/2.1));bell.carpet(F.sub(x0+w/2,.013,z0+d/2),w-.1,d-.1,[0x46525c,0x3d4f52,0x4c4a55][s%3]);for(let i=0;i<nx;i++)for(let k=0;k<nz;k++)if(roll(s,i*7+k,7))put(F,'desk',x0+(i+.5)*w/nx,z0+.9+(k+.5)*(d-1)/nz-.4,k%2?2:0);put(F,'filing',x0+.35,dir>0?z0+.5:z0+d-.5,1);put(F,'plant',x0+w-.4,dir>0?z0+.45:z0+d-.45,0,{size:.45});for(let i=0;i<Math.max(1,Math.round(w/4));i++)strip(F,x0+(i+.5)*w/Math.max(1,Math.round(w/4)),F.H,z0+d/2,1.5,.35)},
 meeting:(F,x0,z0,w,d,dir,s)=>{bell.carpet(F.sub(x0+w/2,.013,z0+d/2),w-.1,d-.1,0x3f4a55);put(F,'meeting',x0+w/2,z0+d/2,w>d?0:1);put(F,'whiteboard',x0+.08,z0+d/2,3);put(F,'plant',x0+w-.4,z0+.4,0,{size:.5});put(F,'cooler',x0+w-.35,z0+d-.4,3);strip(F,x0+w/2,F.H,z0+d/2,1.6,.5)},
 classroom:(F,x0,z0,w,d,dir,s)=>{floorTiles(F,x0+.03,x0+w-.03,z0+.03,z0+d-.03,0x8aa0a4,0x93a9ac,1.4);const nx=Math.max(1,Math.floor((w-2.4)/1.7)),nz=Math.max(1,Math.floor((d-1)/1.4));const W=F.sub(x0+.04,0,z0+d/2,3);F.b(x0+.05,.95,z0+d/2,.04,1.2,Math.min(3,d-1),0xf3f4f0,wood);put(F,'desk',x0+1.1,z0+d/2+1.2,3);F.who('clip',x0+.75,0,z0+d/2-.5,1,{as:'smart',p:.7});for(let i=0;i<nx;i++)for(let k=0;k<nz;k++){const x=x0+2.9+i*1.7,z=z0+.8+(k+.5)*(d-1)/nz-.3;recipe('school desk',true,F=>{F.b(0,.62,0,.55,.05,1.15,0xb98d58,wood);both(q=>F.b(0,0,q*.5,.4,.62,.04,steel,metal));both(q=>{const X=.62,Zc=q*.3;F.b(X,.38,Zc,.36,.04,.38,[0xb3262a,0x24428a,0x2f7a4c][s%3],wood);F.b(X+.17,.42,Zc,.04,.36,.38,[0xb3262a,0x24428a,0x2f7a4c][s%3],wood);both(p=>F.b(X,0,Zc+p*.16,.3,.38,.03,steel,metal))});both(q=>F.b(.32,.3,q*.47,.5,.04,.06,steel,metal))})(F.sub(x,0,z))}strip(F,x0+w*.35,F.H,z0+d/2,1.4,.35);strip(F,x0+w*.75,F.H,z0+d/2,1.4,.35)}
}
// The same kinds of work as in the towers, a room at a time.
for(const k of Object.keys(kinds))if(!suites[k])suites[k]=(F,x0,z0,w,d,dir,s)=>{space(F.sub(x0+w/2,.003,z0+d/2,dir>0?0:2),k,w-.1,d-.1,s);const n=Math.max(1,Math.round(w/4));for(let i=0;i<n;i++)strip(F,x0+(i+.5)*w/n,F.H,z0+d/2,1.5,.35)}
// A building of `floors` storeys. For each one `plan(level)` gives the rooms:
//   {front:[…],back:[…]} names from `suites` or furnish.mjs, or {draw} to
//   furnish the whole floor by hand. `win(level)` gives the size of a window.
export function storeys(f,o,report){
 const {w,d,floors,seed,C,interior,plan,h=2.95,ground=h,mat=3,win=()=>({w:1.3,sill:.85,h:1.5}),kind={kind:'Metal strip'},head='Concrete',front,back,sides=true,skin,roof=true,hatch=false,paint=0xdcdcd2,bays}=o,sw=2.3,sl=Math.min(stairLong(h+.18,ground+.18),d/2-T-1.7),st={x:w/2-T-sw/2,z:d-T-sl},x0=-w/2+T+.03,xs=w/2-T-sw-.12,zc=d/2,cw=.95;let y=0
 for(let level=0;level<floors;level++){
  const H=level?h:ground,F=f.owner(0,level).sub(0,y,0);F.H=H;const G={C,seed,mat,level,h:H,head,win:typeof kind==='function'?kind(level):kind},P=plan(level),v=win(level)
  slab(F,w,d,level?{x0:st.x-sw/2,x1:w/2-T,z0:st.z,z1:d-T}:null,0xa9a498)
  const n=bays??Math.max(2,Math.round(w/3.4)),row=k=>wins(Array.from({length:n},(_,i)=>(i+.5)*(w-1)/n-w/2+.5),Math.min(v.w,(w-1)/n-.5),v.sill,v.h)
  box(F,w,d,H,G,{front:front?.(level,row)??row(0),back:back?.(level,row)??row(1).filter(q=>level||q.x<xs-1),left:sides?wins([-d*.27,d*.27],Math.min(v.w,1.6),v.sill,v.h):[],right:sides?wins([-d*.27],Math.min(v.w,1.2),v.sill,v.h):[],paint,dress:(W,holes)=>skin?.(W,level,H,holes)})
  if(interior!=='Empty')recipe('interior',false,()=>{
   if(floors>1){dogleg(F.sub(st.x,0,st.z),sw,sl,H+.18,level+1<floors||hatch,level>0);const a=P.draw?st.z-.05:zc+cw;F.b(xs+.06,0,(a+d-T)/2,.12,H,d-T-a,0xe1d9c9|0x40000000)}
   if(P.draw){if(hatch&&floors>1){for(let i=0;i<4;i++)F.b(x0+(i+.5)*(xs-x0)/4,H-.034,d/2,(xs-x0)/4-.02,.03,d-2*T-.1,0xf0ede4);lift(F.sub(w/2-T-.05,0,zc-.05,1));for(const [t,z,W,c] of [['LIFT',zc-.05,1,0x35495d],['STAIRS',st.z-1.1,1.3,0x1d6b45]]){const K=F.sub(w/2-T-.04,0,z,1);K.b(0,2.55,0,W,.36,.05,c,metal);sign(K,t,0,2.63,.2,0xf6f1e2,W-.16,-.05)}}P.draw(F,{x0,x1:xs,z0:T+.03,z1:d-T-.03,H,G,level,st});return}
   const split=l=>l.map((_,i)=>x0+(xs-x0)*i/l.length)
   for(const [side,list,za,zb] of [[1,P.front??[],T+.03,zc-cw],[-1,P.back??[],zc+cw,d-T-.03]]){if(!list.length)continue
    const cuts=split(list),W=(xs-x0)/list.length,at=side>0?zc-cw:zc+cw,doors=cuts.map(x=>x+W*.5+(W>2.6?W*.22:0));stud(F,'x',at,x0,xs,H,doors,seed+level*3+side)
    list.forEach((t,i)=>{const a=cuts[i]+(i?.07:0),b=cuts[i]+W-.07,s=seed+level*11+i*5+(side>0?0:3);if(i)stud(F,'z',cuts[i],side>0?-(at-.07):-zb,side>0?-za:-(at+.07),H,[],s);const za2=side>0?za:at+.07,dd=(side>0?at-.07:zb)-za2
     if(suites[t])suites[t](F,a,za2,b-a,dd,side>0?-1:1,s);else room(F,G,report,t,a,za2,b-a,dd,[{side:side>0?2:0,at:doors[i]-a,width:1}],[])})}
   stud(F,'z',xs,-(zc-cw),-(T+.03),H,[],seed);lift(F.sub(w/2-T-.05,0,zc-.05,1));if(P.lobby)P.lobby(F,{x0,xs,zc,H,G,level})
   else{bell.carpet(F.sub((x0+xs)/2,.013,zc),xs-x0-.2,1.3,o.carpet??0x4a5560);for(let i=0;i<Math.max(1,Math.round((xs-x0)/6));i++)strip(F,x0+(i+.5)*(xs-x0)/Math.max(1,Math.round((xs-x0)/6)),H,zc,1,.3)}
  })()
  y+=H+.18
 }
 const R=f.owner(0,floors).sub(0,y,0);const top=hatch&&floors>1&&interior!=='Empty'&&{x0:st.x-sw/2,x1:w/2-T,z0:st.z,z1:d-T};if(top)stairHouse(R,{...top,x1:top.x1-.16,z1:top.z1-.12});if(roof)flatRoof(R,w,d,C,{hole:top,seed,mat,plant:Math.max(1,Math.round(w/9)),lights:0});return R
}
export {lift as liftDoors}
