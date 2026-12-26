// What an aircraft is fitted out with inside: seats, lockers, kitchens, wash
// rooms, walls and stairs. planes.mjs puts them in place. Lengths are metres.
import {F,clamp,mix,add,mul,norm,sub,cross} from './planekit.mjs'
const {sin,cos,PI,abs,min,max,sqrt,round,floor,sign}=Math
// One colour made darker or lighter.
export const tone=(c,k)=>[16,8,0].reduce((a,b)=>a|min(255,round((c>>b&255)*k))<<b,0)
// Always the same number for the same place, between 0 and 1.
const chance=(...a)=>{const v=sin(a.reduce((t,k,i)=>t+k*[12.9898,78.233,37.719][i%3],.37))*43758.5453;return v-floor(v)}
// Pictures that the engine draws on a flat face: see native/cabin_finish.inc.
export const PIC={map:0,film:1,menu:2,oven:4,exit:5,belt:6,flight:8,route:9,engines:10,label:11,free:12,taken:13,control:16,toilet:17,safety:18,radio:19,cover:20,art:28,systems:29,overhead:30,row:64}
export function picture(P,q,kind){const n=norm(cross(sub(q[1],q[0]),sub(q[3],q[0]))),i=q.map((p,k)=>P.dot(p,n,([0,0xff0000,0xffff00,0x00ff00][k]|kind)>>>0,F.picture));P.tri(i[0],i[1],i[2]);P.tri(i[2],i[3],i[0])}
const disc=(P,p,r,c,fin,n=8,k=1)=>P.face([...Array(n).keys()].map(i=>[p[0]+r*cos(2*PI*i/n),p[1],p[2]+r*k*sin(2*PI*i/n)]),c,fin)
// Something built against an upright face. u runs to the right of whoever looks
// at it, y is up and o comes out towards them. Give x and s for a face on side s
// of the cabin that looks at the aisle, or z and d for one that looks along it.
export function facing(P,{x=0,z=0,s,d}){
 const X=s!==undefined,n=X?-s:d,r=X?s:d,pt=(u,y,o)=>X?[x+n*o,y,z+r*u]:[x+r*u,y,z+n*o],q={pt,
  box:(u,y,o,w,h,t,c,f)=>{const p=pt(u,y,o);P.box(p[0],p[1],p[2],X?t:w,h,X?w:t,c,f)},
  soft:(u,y,o,w,h,t,k,c,f,axis='y')=>{const p=pt(u,y,o);P.soft(p[0],p[1],p[2],X?t:w,h,X?w:t,k,c,f,axis==='y'?1:X?2:0)},
  tube:(a,b,k,c,f,m)=>P.tube(pt(...a),pt(...b),k,c,f,m),
  pic:(u,y,o,w,h,k)=>picture(P,[pt(u-w/2,y-h/2,o),pt(u+w/2,y-h/2,o),pt(u+w/2,y+h/2,o),pt(u-w/2,y+h/2,o)],k),
  // A door or a drawer: a leaf with rounded edges standing off a dark gap, a sunk panel and a catch
  door:(u,y,w,h,{c=0xdfe2e0,fin=F.panel,sunk=true,latch='cup',at=.38,side=1,o=0,metal=0xc3cacd}={})=>{
   q.box(u,y,o+.002,w,h,.004,0x14171a,F.rubber);q.soft(u,y,o+.014,w-.012,h-.012,.024,.007,c,fin)
   if(sunk&&min(w,h)>.16){q.box(u,y,o+.0265,w-.075,h-.075,.002,tone(c,.62),fin);q.box(u,y,o+.0285,w-.087,h-.087,.003,tone(c,1.03),fin)}
   if(latch==='cup'){const v=y+h*at;q.box(u,v,o+.031,min(.12,w*.5),.034,.004,0x1a1e22,F.rubber);q.soft(u,v+.004,o+.036,min(.1,w*.42),.016,.01,.004,metal,F.metal,'x')}
   if(latch==='bar'){const v=y+h*at,k=w*.36;q.tube([u-k,v,o+.062],[u+k,v,o+.062],.009,metal,F.metal,{n:6});for(const e of [-1,1])q.tube([u+e*k*.92,v,o+.024],[u+e*k*.92,v,o+.062],.007,metal,F.metal,{n:5,cap:false})}
   if(latch==='knob'){const v=u+side*(w/2-.05);q.box(v,y,o+.032,.03,.11,.006,tone(metal,.7),F.metal);q.soft(v,y+.01,o+.045,.022,.075,.018,.006,metal,F.metal)}
   for(const e of latch==='knob'?[-.36,.36]:[])q.tube([u-side*(w/2-.006),y+h*e-.03,o+.022],[u-side*(w/2-.006),y+h*e+.03,o+.022],.007,metal,F.metal,{n:5})}}
 return q
}
// A bottle of something to put a fire out, on its bracket.
export function extinguisher(q,u,y,o=0){q.box(u,y,o+.006,.1,.34,.012,0x6d777d,F.metal);q.tube([u,y-.17,o+.075],[u,y+.13,o+.075],.055,0xc8202c,F.paint,{n:10});q.tube([u,y+.13,o+.075],[u,y+.17,o+.075],.03,0x2a3036,F.metal,{n:8});q.box(u+.02,y+.19,o+.08,.1,.018,.03,0x20262b,F.metal);q.tube([u+.05,y+.17,o+.08],[u+.06,y-.02,o+.1],.009,0x15191c,F.rubber,{n:5});for(const k of [-.09,.06])q.box(u,y+k,o+.075,.122,.02,.122,0x9aa4a9,F.metal);q.pic(u,y-.02,o+.133,.075,.1,PIC.label)}
// The handset of the crew with the panel over it.
export function handset(q,u,y,o=0){q.soft(u,y,o+.02,.13,.3,.04,.012,0xc9cfd1,F.panel);q.soft(u,y+.01,o+.055,.05,.24,.03,.012,0x30383e,F.rubber);for(const k of [-.1,.1])q.soft(u,y+.01+k,o+.06,.062,.055,.045,.014,0x262d33,F.rubber);let a=[u,y-.12,o+.05];for(let k=1;k<=6;k++){const b=[u+(k%2?.022:-.022),y-.12-k*.026,o+.045];q.tube(a,b,.005,0x20262b,F.rubber,{n:4,cap:false});a=b}q.box(u,y+.24,o+.008,.17,.13,.016,0x3a434a,F.panel);q.pic(u,y+.24,o+.018,.15,.11,PIC.control)}
// The seat the crew fold down, with its shoulder straps.
export function jumpSeat(q,u,fl,c=0x2f3b46){q.soft(u,fl+.86,.02,.47,1.24,.04,.012,0xaab2b5,F.panel);q.soft(u,fl+.92,.07,.4,.56,.07,.022,c,F.cloth);q.soft(u,fl+1.36,.07,.3,.18,.075,.022,tone(c,1.25),F.cloth);q.soft(u,fl+.46,.1,.42,.4,.09,.024,c,F.cloth);q.box(u,fl+.46,.148,.36,.34,.006,0x8d979c,F.panel);for(const e of [-1,1]){q.box(u+e*.1,fl+.98,.109,.042,.44,.006,0xb93a2c,F.cloth);q.box(u+e*.225,fl+.45,.07,.018,.36,.05,0x9aa4a9,F.metal)}q.box(u,fl+.76,.115,.24,.045,.008,0xb93a2c,F.cloth);q.tube([u,fl+.76,.11],[u,fl+.76,.13],.032,0xc3cacd,F.metal,{n:8});q.pic(u,fl+.46,.152,.2,.1,PIC.label)}
// Leaflets in a rack.
export function rack(q,u,y,w=.3){q.box(u,y,.012,w,.42,.024,0xb7bec1,F.panel);for(let r=0;r<2;r++){for(let k=0;k<2;k++)q.pic(u+(k-.5)*w*.46,y+.1-r*.2,.034+r*.004,w*.42,.19,PIC.cover+(r*2+k+round(u*7+y*5)&7));q.box(u,y-.0-r*.2,.044,w,.05,.012,0x98a2a7,F.metal)}}

// ---- One seat, facing the nose. Every seat of a plane has the same faces in it.
export function seat(P,x,y,z,o){
 const {w=.44,c=0x2c3f58,head=0xe8e6df,shell=0xd3d8da,trim=0x596670,turn=1,arm=0x2a3036,h=1,fin=F.cloth,table=true}=o,b=t=>z+t*turn,lean=-.13*turn,back=(u,v,t)=>[x+u,y+v*h,b(t)],show=chance(x,y,z)<.4?PIC.map:chance(x,z,y)<.6?PIC.film:PIC.menu
 // A flat face on the back of the seat, for whoever sits behind it
 const pic=(u,v,t,pw,ph,k,slope=0)=>{const e=turn;picture(P,[[x+(u-pw/2)*e,y+v*h-ph/2,b(t-slope)],[x+(u+pw/2)*e,y+v*h-ph/2,b(t-slope)],[x+(u+pw/2)*e,y+v*h+ph/2,b(t+slope)],[x+(u-pw/2)*e,y+v*h+ph/2,b(t+slope)]],k)}
 P.as({name:'Passenger seat'},()=>{const list=P.lists[P.now.group],from=list.length
  // Rails, legs that lean, and the beam they carry
  for(const s of [-1,1]){const u=x+s*w*.3;P.box(u,y+.012,b(.04),.035,.024,.44,0x6f797f,F.metal);P.tube([u,y+.02,b(.2)],[u,y+.33,b(.08)],.017,0x8d979d,F.metal,{n:6,cap:false});P.tube([u,y+.02,b(-.14)],[u,y+.33,b(-.04)],.017,0x8d979d,F.metal,{n:6,cap:false})}
  P.tube([x-w*.5,y+.31,b(.06)],[x+w*.5,y+.31,b(.06)],.022,0x7c868c,F.metal,{n:6});P.box(x,y+.2,b(-.0),w*.5,.09,.16,0xd0a91f,F.cloth)
  P.soft(x,y+.4,b(-.04),w,.15,.47,.055,c,fin,0);P.soft(x,y+.47,b(-.09),w*.82,.045,.34,.02,tone(c,1.12),fin,0)
  // A belt lying open over the cushion
  for(const s of [-1,1])P.box(x+s*w*.24,y+.497,b(.0),w*.4,.006,.045,0x20262b,F.cloth);P.box(x+.02,y+.503,b(.0),.07,.014,.055,0xc3cacd,F.metal)
  const low=list.length-from
  P.soft(x,y+.72*h,b(.2),w*.97,.62*h,.13,.05,c,fin,0);for(const s of [-1,1])P.soft(x+s*w*.4,y+.72*h,b(.145),w*.15,.52*h,.075,.03,tone(c,.86),fin,1);P.soft(x,y+.62*h,b(.13),w*.62,.2,.06,.025,tone(c,1.12),fin,0,lean)
  P.soft(x,y+1.02*h,b(.225),w*.7,.24,.13,.05,head,fin===F.leather?fin:F.head,0,lean);for(const s of [-1,1])P.soft(x+s*w*.38,y+1.02*h,b(.19),.055,.21,.13,.022,tone(head,.93),fin===F.leather?fin:F.head,1)
  // Behind: a shell with a screen, a table held by its catch and a pocket
  P.soft(x,y+.7*h,b(.285),w*.94,.74*h,.045,.018,shell,F.panel,1)
  P.soft(x,y+.89*h,b(.312),w*.66,.225,.016,.006,0x0b0f13,F.rubber,1);pic(0,.892,.3215,w*.58,.175,show);P.box(x,y+.89*h-.1,b(.322),.02,.006,.003,0x6fd1ff,F.glow)
  if(table){P.box(x,y+.655*h,b(.3085),w*.84,.215,.004,tone(shell,.45),F.rubber);P.soft(x,y+.655*h,b(.318),w*.81,.2,.018,.006,tone(shell,.92),F.panel,1);P.box(x,y+.655*h+.112,b(.33),.055,.022,.02,trim,F.metal);P.box(x+w*.28,y+.655*h+.02,b(.3285),.045,.045,.003,tone(shell,.78),F.panel)}
  P.soft(x,y+.42*h,b(.325),w*.82,.2,.035,.012,trim,F.cloth,0,.06*turn);P.box(x,y+.42*h+.1,b(.338),w*.8,.012,.03,tone(trim,.6),F.rubber)
  pic(-w*.17,.51,.334,w*.3,.13,PIC.cover+floor(chance(z,x)*8),.004);pic(w*.17,.495,.332,w*.32,.11,PIC.safety,.004)
  P.t.seatCut=[low,list.length-from] // where the back begins and ends, for a seat that breaks in two
  for(const s of [-1,1]){const u=x+s*(w/2+.022);P.soft(u,y+.63,b(.03),.045,.035,.4,.015,arm,F.rubber,2);P.soft(u,y+.5,b(.07),.028,.23,.27,.012,shell,F.panel,0);P.box(u-s*.0145,y+.585,b(-.06),.003,.028,.028,0xc3cacd,F.metal)}
 })
}

// ---- Kitchens
// Trolleys under a worktop, a sink and coffee makers in the niche, ovens over
// it and lockers up to the ceiling, on side s against the wall.
export function galley(P,H,s,fl,z,len,{h=1.95,deep=.72,c=0xdfe2e0,fin=F.panel,smart=false}={}){
 const x=s*(H.side(1,z,fl+h*.55,-.12)[0]-deep/2);P.solid(x-deep/2,fl,z-len/2,x+deep/2,fl+h,z+len/2)
 P.as({name:'Galley'},()=>{
  const q=facing(P,{x:x-s*deep/2,z,s}),n=max(2,round(len/.34)),bay=len/n,wt=fl+.93,no=fl+min(1.27,h*.66),ov=no+min(.34,h*.18),steel=smart?0xb99a5a:0xc3cacd,front=smart?c:0xb7bec1,ff=smart?fin:F.steel,at=k=>(k-(n-1)/2)*bay
  const block=(y0,y1,t,col,f=F.panel)=>q.box(0,(y0+y1)/2,-t/2,len-.034,y1-y0,t,col,f)
  q.box(0,fl+.045,-deep/2-.03,len-.02,.09,deep-.06,0x262c31,F.rubber);block(fl+.09,wt-.035,deep,0x2a2f34);block(no,fl+h,deep,tone(c,.55),fin)
  q.box(0,(wt+no)/2,-deep*.8,len-.034,no-wt,deep*.4,tone(front,.8),ff);for(const e of [-1,1])q.box(e*(len/2-.012),fl+h/2,-deep/2+.012,.024,h,deep+.024,c,fin)
  // The worktop, with a raised rim that keeps cups from sliding off
  q.soft(0,wt-.018,-deep*.28,len-.04,.036,deep*.6+.09,.012,smart?0x2b2622:0x9aa4a9,smart?F.wood:F.steel,'x');q.tube([-len/2+.03,wt+.006,.02],[len/2-.03,wt+.006,.02],.008,steel,F.metal,{n:6})
  for(let k=0;k<n;k++){const u=at(k),bin=k===n-1&&n>2
   if(smart)q.door(u,(fl+.1+wt-.05)/2,bay-.008,wt-fl-.16,{c,fin,latch:'knob',side:k%2?-1:1,metal:steel})
   else if(bin){q.door(u,fl+.66,bay-.008,.4,{c:front,fin:ff,latch:0});q.soft(u,fl+.74,.03,bay*.62,.15,.012,.005,0x565f65,F.metal);q.pic(u,fl+.58,.0305,.09,.09,PIC.label);q.door(u,fl+.28,bay-.008,.34,{c:front,fin:ff})}
   else{ // A trolley, held in by the red catch above it
    q.box(u,fl+.49,.002,bay-.008,.8,.004,0x111417,F.rubber);q.soft(u,fl+.5,.016,bay-.034,.74,.03,.01,front,ff);q.box(u,fl+.55,.032,bay-.1,.5,.002,tone(front,.62),F.metal);q.box(u,fl+.55,.034,bay-.112,.488,.003,tone(front,1.06),ff)
    q.soft(u,fl+.835,.05,bay-.07,.03,.026,.009,0x3a434a,F.rubber,'x');for(const e of [-1,1])q.box(u+e*(bay/2-.055),fl+.835,.038,.018,.026,.03,0x59646b,F.metal);q.pic(u-.03,fl+.7,.0365,.1,.06,PIC.label);q.box(u+bay*.26,fl+.55,.042,.02,.12,.016,0x7f8a90,F.metal)
    q.box(u,fl+.2,.033,bay-.12,.1,.003,0x8b959a,F.vents);q.box(u-.045,fl+.115,.04,.05,.022,.045,0xc8302a,F.rubber);q.box(u+.045,fl+.115,.04,.05,.022,.045,0x2f9a4c,F.rubber);for(const e of [-1,1])q.tube([u+e*bay*.32-.012,fl+.04,.005],[u+e*bay*.32+.012,fl+.04,.005],.034,0x23282c,F.rubber,{n:8})
    q.soft(u,wt-.052,.02,.055,.02,.016,.006,0xd6382c,F.panel,'x')}
  }
  // In the niche: a sink and its tap, coffee makers, cups
  const nh=no-wt;for(let k=0;k<n;k++){const u=at(k)
   if(k===0){q.box(u,wt+.001,-deep*.27,bay*.74,.004,deep*.34,0x596369,F.metal);q.box(u,wt+.004,-deep*.27,bay*.62,.003,deep*.27,0x1b2024,F.metal);q.tube([u,wt,-deep*.5],[u,wt+.17,-deep*.5],.012,0xe1e5e6,F.metal);q.tube([u,wt+.17,-deep*.5],[u,wt+.19,-deep*.32],.01,0xe1e5e6,F.metal);q.tube([u,wt+.19,-deep*.32],[u,wt+.15,-deep*.31],.01,0xe1e5e6,F.metal);for(const e of [-1,1])q.tube([u+e*.05,wt,-deep*.5],[u+e*.05,wt+.05,-deep*.5],.012,e<0?0xd6382c:0x3a78c8,F.panel,{n:6});q.pic(u,wt+nh*.72,-deep*.59,bay*.5,nh*.3,PIC.label)}
   else if(k%2){const d=-deep*.4,w=bay*.72,H1=nh-.03;q.soft(u,wt+H1/2,d,w,H1,deep*.3,.014,0x3b444a,F.metal);q.box(u,wt+H1*.36,d+deep*.15+.001,w*.78,H1*.6,.004,0x0f1214,F.rubber);q.pic(u,wt+H1*.86,d+deep*.15+.004,w*.8,H1*.2,PIC.control);q.tube([u,wt+.006,d+deep*.15+.055],[u,wt+.1,d+deep*.15+.055],.052,0x2a1710,F.glass,{n:10,r2:.046});q.tube([u,wt+.1,d+deep*.15+.055],[u,wt+.135,d+deep*.15+.055],.046,0xb9c6cb,F.metal,{n:10,r2:.03});q.box(u,wt+.075,d+deep*.15+.12,.016,.08,.03,0x15191c,F.rubber);q.box(u,wt+.006,d+deep*.15+.05,w*.7,.012,.12,0x6d777d,F.metal)}
   else for(let j=0;j<4;j++){const v=u+(j%2-.5)*.1,o=-deep*(j<2?.3:.46);q.tube([v,wt,o],[v,wt+.13+.03*(j%3),o],.032,[0xf4f4f0,0xe9e2d4,0xf4f4f0,0x9ec6d8][j],F.panel,{n:9,r2:.034});if(j<2)for(let m=1;m<4;m++)q.tube([v,wt+.03*m,o],[v,wt+.03*m+.004,o],.0365,0xcfd3d0,F.panel,{n:9,cap:false})}}
  q.box(0,no-.008,-deep*.1,len-.08,.012,.05,0xfff1cf,F.glow)
  for(let k=0;k<n;k++){const u=at(k),oh=ov-no
   if(smart||k%2)q.door(u,(no+ov)/2,bay-.006,oh-.006,{c:front,fin:ff,metal:steel,at:-.3})
   else{q.box(u,(no+ov)/2,.002,bay-.006,oh-.006,.004,0x14171a,F.rubber);q.soft(u,(no+ov)/2,.016,bay-.018,oh-.018,.028,.008,front,ff);q.pic(u,ov-.055,.0315,bay*.8,.06,PIC.control);q.box(u,no+oh*.4,.031,bay*.76,oh*.56,.003,0x23292e,F.metal);q.pic(u,no+oh*.4,.0335,bay*.68,oh*.48,PIC.oven);q.tube([u-bay*.36,ov-.108,.06],[u+bay*.36,ov-.108,.06],.009,0xe1e5e6,F.metal,{n:6});for(const e of [-1,1])q.box(u+e*bay*.34,ov-.108,.045,.014,.014,.034,0xaab3b8,F.metal)}
   if(fl+h-ov>.12)q.door(u,(ov+fl+h)/2,bay-.006,fl+h-ov-.006,{c,fin,metal:steel,at:-.3,sunk:smart});if(fl+h-ov>.2&&!smart&&k%2===0)q.pic(u,(ov+fl+h)/2+.03,.0285,bay*.34,.05,PIC.label)}
 })
}
// ---- Wash rooms: a folding door in its frame, a sign that says if it is free
export function lavatory(P,H,s,fl,z,len,{h=1.98,wide=.9,c=0xe4e7e5,fin=F.panel,ends=[1,1]}={}){
 const out=H.side(1,z,fl+h*.55,-.12)[0],x=s*(out-wide/2);P.solid(x-wide/2,fl,z-len/2,x+wide/2,fl+h,z+len/2)
 P.as({name:'Lavatory'},()=>{const q=facing(P,{x:x-s*wide/2,z,s}),w=min(.62,len*.82),dh=min(1.84,h-.1),leaf=tone(c,.93),busy=chance(z,fl)<.4
  P.box(x,fl+h/2,z,wide,h,len,c,fin);for(const e of [-1,1])q.box(e*(w/2+.02),fl+dh/2+.02,.012,.04,dh+.04,.024,0x9ba5aa,F.metal);q.box(0,fl+dh+.045,.012,w+.08,.05,.024,0x9ba5aa,F.metal);q.box(0,fl+.012,.02,w+.02,.024,.05,0x7f898e,F.metal)
  for(const e of [-1,1]){q.soft(e*w/4,fl+dh/2+.03,.012,w/2-.008,dh-.03,.022,.007,leaf,fin);q.box(e*w/4,fl+dh*.66,.0245,w/2-.07,dh*.46,.002,tone(leaf,.7),fin);q.box(e*w/4,fl+dh*.66,.0262,w/2-.082,dh*.46-.012,.003,tone(leaf,1.04),fin);q.box(e*w/4,fl+.24,.0245,w/2-.09,.2,.004,0x8b959a,F.vents)}
  q.tube([0,fl+.06,.03],[0,fl+dh,.03],.006,0x7f898e,F.metal,{n:5});q.box(w*.17,fl+dh*.36,.03,.1,.055,.008,0x9aa4a9,F.metal);q.pic(w*.17,fl+dh*.36,.0345,.085,.04,busy?PIC.taken:PIC.free);q.soft(-w*.12,fl+dh*.52,.034,.05,.11,.016,.006,0xaab3b8,F.metal);q.box(-w*.3,fl+dh*.36,.03,.08,.035,.01,0xb7c0c4,F.metal);q.pic(0,fl+dh*.86,.03,.13,.13,PIC.toilet)
  // The end walls carry a hanging rail, leaflets or a notice
  for(const d of [-1,1])if(ends[d<0?0:1]){const e=facing(P,{x,z:z+d*len/2,d});e.box(0,fl+.12,.006,wide-.02,.2,.012,0x9aa4a9,F.metal);e.box(0,fl+h*.56,.004,wide-.14,h*.6,.004,tone(c,.7),fin);e.box(0,fl+h*.56,.0065,wide-.155,h*.6-.015,.006,tone(c,1.02),fin);rack(e,0,fl+1.2,.32)}
 })
}
export const exitSign=(P,x,y,z)=>{P.soft(x,y,z,.36,.15,.034,.01,0x23292e,F.panel,1);for(const d of [-1,1])facing(P,{x,z,d}).pic(0,y,.0185,.33,.125,PIC.exit);for(const s of [-1,1])P.box(x+s*.12,y+.09,z,.02,.04,.014,0x8d979d,F.metal)}

// ---- The lining of one deck between z0 and z1, open at every window.
export function lining(P,H,o){
 const {floor:fl,ceil,z0,z1,windows,wy,ww=.13,wh=.19,wall=0xe9ebe8,low=0xcfd3d2,carpet=0x253950,edge=0xf4efe0,bins=true,glow=0xfff3dd,mood=0x7fb6ff,inset=.1,binC=0xf3f3ef,aisle=.36,clear=[],hole,pit,shaft,rows,shades=.3}=o,top=fl+ceil
 const X=(z,y,k=inset)=>max(.2,H.side(1,z,y,-k)[0]),pitch=o.pitch??(windows.length>1?windows[1]-windows[0]:.6),cut=(a,b)=>(hole&&a<hole[1]&&b>hole[0]),W=o.binW??1
 P.as({name:'Cabin lining'},()=>{
  const n=max(2,round((z1-z0)/1.2)),bandAt=(s,y0,y1,c,fin,a=z0,b=z1,m=2,k=max(1,round((b-a)/1.6)),lift=0)=>P.sheet(k,m,(i,j)=>{const z=mix(a,b,i/k),y=mix(y0,y1,j/m);return [s*(X(z,y)-lift),y,z]},c,fin)
  for(const s of [-1,1]){
   bandAt(s,fl,fl+.1,0x59636a,F.metal,z0,z1,1);bandAt(s,fl+.1,wy-wh-.12,low,F.lining);bandAt(s,wy+wh+.12,top+.012,wall,F.lining,z0,z1,3)
   // A rail where the lower panel ends, and the grilles the air leaves by
   bandAt(s,wy-wh-.135,wy-wh-.105,tone(low,.72),F.metal,z0,z1,1,undefined,.008)
   // Between the first and last windows, a panel with a rounded hole for each
   const ws=windows.filter(z=>z-pitch/2>z0&&z+pitch/2<z1);let from=z0
   for(const w of ws){if(w-pitch/2>from+.01)bandAt(s,wy-wh-.12,wy+wh+.12,wall,F.lining,from,w-pitch/2,2);from=w+pitch/2
    const N=16,O=(t,k,off)=>{const c=cos(t),d=sin(t),e=.62,z=w+ww*k*sign(c)*abs(c)**e,y=wy+wh*k*sign(d)*abs(d)**e;return [s*X(z,y,off),y,z]},R=t=>{const c=cos(t),d=sin(t),q=1/max(abs(c),abs(d)),z=w+c*q*pitch/2,y=wy+d*q*(wh+.12);return [s*X(z,y),y,z]},t=j=>2*PI*j/N+PI/4
    P.sheet(1,N,(i,j)=>i?O(t(j),1.3,inset-.002):R(t(j)),wall,F.lining);P.sheet(2,N,(i,j)=>O(t(j),[1.3,1.24,1.12][i],[inset-.002,inset+.012,inset-.004][i]),tone(wall,.97),F.panel);P.sheet(1,N,(i,j)=>O(t(j),i?1:1.12,i?.02:inset-.006),0xc4c9c9,F.paint)
    // A blind, drawn down as far as whoever sat there liked
    const shut=chance(w,s,fl);if(shut<shades){const lowest=mix(.75,-.6,shut/shades),v=j=>mix(1,lowest,j/4),half=y=>ww*(1-min(1,abs(y))**3.2)**.31;P.sheet(2,4,(i,j)=>{const y=wy+wh*v(j)*.99,z=w+(i-1)*half(v(j));return [s*X(z,y,.055),y,z]},0xe6e2d6,F.panel);const y=wy+wh*lowest;P.box(s*(X(w,y,.055)-.004),y+.012,w,.01,.016,ww*.7,0xb9b4a6,F.panel)}
    P.box(s*(X(w,fl+.18)-.006),fl+.18,w,.012,.07,pitch*.62,0x8b959a,F.vents)
    // The seam between two panels
    if(round((w-ws[0])/pitch)%2)P.sheet(4,1,(i,j)=>{const y=mix(fl+.1,top-.45,i/4),z=w+pitch/2+(j-.5)*.009;return [s*(X(z,y)-.003),y,z]},tone(wall,.6),F.paint)}
   if(from<z1)bandAt(s,wy-wh-.12,wy+wh+.12,wall,F.lining,from,z1,2)
   // Lockers keep clear of the way out
   let bz=s<0&&P.t.door&&abs(P.t.door[2]-fl)<.3?P.t.door[0]+P.t.door[1]+.12:z0+.6,ez=z1-.6;for(const [e,a,b] of clear)if(e===s){if(b<(z0+z1)/2)bz=max(bz,b+.04);else ez=min(ez,a-.04)}
   if(bins){const bx=z=>X(z,top-.3),prof=[[0,-.5],[-.16,-.56],[-.5,-.44],[-.56,-.26],[-.5,-.03],[-.42,0]],at=(z,j,lift=0)=>[s*(bx(z)+(prof[j][0]-lift)*W),top+prof[j][1],z],body=tone(binC,.62)
    P.sheet(n,2,(i,j)=>at(mix(bz,ez,i/n),j),tone(binC,.9),F.panel);P.sheet(n,3,(i,j)=>at(mix(bz,ez,i/n),j+2),body,F.panel);for(const z of [bz,ez])P.face(prof.map((p,j)=>at(z,j)),binC,F.panel)
    // A door for each, bulging a little, with a sunk catch
    const doors=max(1,round((ez-bz)/1.02)),dw=(ez-bz)/doors
    for(let k=0;k<doors;k++){const a=bz+k*dw+.008,b=a+dw-.016,m=(a+b)/2,q=(z,j,e)=>{const p=at(z,j,e);return p},ys=[[2,.0],[2,.014],[3,.02],[4,.014],[4,.0]];(P.lockers??=[]).push([...q(m,3,.02),(b-a)/2]);P.sheet(1,4,(i,j)=>q(i?b:a,...ys[j]),binC,F.panel);for(const z of [a,b])P.face([q(z,2,0),q(z,2,.014),q(z,3,.02),q(z,4,.014),q(z,4,0)],tone(binC,.8),F.panel)
     const cx=s*(bx(m)-.53*W-.016),cy=top-.375;P.box(cx,cy,m,.012,.05,.15,0x3a4248,F.rubber);P.soft(cx-s*.007,cy-.004,m,.012,.026,.11,.005,0xc3cacd,F.metal,2);facing(P,{x:s*(bx(b)-.548*W-.024),z:b-.13,s}).pic(0,top-.27,0,.07,.045,PIC.label)
     // Under it, for the seats below: reading lamps, air, a call button and the belt sign
     const ux=s*(bx(m)-.33*W),uy=top-.517;P.soft(ux,uy,m,.2*W,.024,.62,.01,tone(binC,.8),F.panel,2);for(let e=0;e<3;e++){const u=m-.2+e*.1;disc(P,[ux-s*.045,uy-.0125,u],.024,0x59636a,F.metal);disc(P,[ux-s*.045,uy-.0135,u],.017,chance(u,s,fl)<.45?0xfff2cf:0xc9cfd0,chance(u,s,fl)<.45?F.glow:F.panel);disc(P,[ux+s*.03,uy-.0125,u],.02,0x3a4248,F.rubber);disc(P,[ux+s*.03,uy-.0145,u],.011,0xaab3b8,F.metal)}
     P.box(ux,uy-.014,m+.17,.09,.004,.12,0x7d878c,F.vents);disc(P,[ux-s*.045,uy-.0135,m+.1],.014,0x9fd8ff,F.glow,6);if(o.flat){const y=uy-.0135;picture(P,[[ux-.06,y,m+.25],[ux+.06,y,m+.25],[ux+.06,y,m+.29],[ux-.06,y,m+.29]],PIC.belt)}else{P.box(ux,uy-.032,m+.27,.15,.05,.022,0x23292e,F.panel);facing(P,{x:ux,z:m+.281,d:1}).pic(0,uy-.032,.001,.13,.042,PIC.belt)}}
    P.sheet(n,1,(i,j)=>{const z=mix(bz,ez,i/n);return [s*(bx(z)-(.44+.06*j)*W),top-.004-.03*j,z]},mood,F.glow)
    for(const [z,k] of rows??[])if(z>bz&&z<ez)facing(P,{x:s*(bx(z)-.5*W-.012),z,s}).pic(0,top-.462,0,.11,.034,PIC.row+k)}
   P.sheet(n,1,(i,j)=>{const z=mix(z0,z1,i/n);return [s*(X(z,wy+wh+.3)-.012),wy+wh+.22+.035*j,z]},glow,F.glow)
  }
  // Floor, the rails the seats slide on, carpet edge lights and the ceiling
  const slab=(a,b,x0,x1)=>{const k=max(1,round((b-a)/2));P.sheet(k,1,(i,j)=>{const z=mix(a,b,i/k);return [j?(x1??X(z,fl)):(x0??-X(z,fl)),fl,z]},carpet,F.carpet);P.sheet(k,1,(i,j)=>{const z=mix(a,b,i/k);return [j?(x1??X(z,fl)):(x0??-X(z,fl)),fl-.12,z]},0x5d676e,F.metal)}
  if(pit){slab(z0,pit[0]);slab(pit[0],pit[1],null,pit[2]);slab(pit[0],pit[1],pit[3]);slab(pit[1],z1)}else if(hole){slab(z0,hole[0]);slab(hole[0],hole[1],hole[2]);slab(hole[0],hole[1],null,-hole[2]);slab(hole[1],z1)}else slab(z0,z1)
  for(const s of [-1,1]){for(let z=z0+.3;z<z1-.3;z+=.5)if(!cut(z,z+.1)&&!(pit&&z>pit[0]-.1))P.box(s*aisle,fl+.004,z,.03,.008,.2,edge,F.glow);if(!pit)for(let x=aisle+.09;x<X((z0+z1)/2,fl)-.15;x+=.5)for(const [a,b] of hole?[[z0+1.6,hole[0]],[hole[1],z1-.9]]:[[z0+1.6,z1-.9]]){const k=max(1,round((b-a)/9));for(let i=0;i<k;i++){const a1=mix(a,b,i/k),b1=mix(a,b,(i+1)/k);if(x<X(a1,fl)-.05&&x<X(b1,fl)-.05)P.sheet(1,1,(i,j)=>[s*(x+(j-.5)*.024),fl+.003,i?b1:a1],0x8b959a,F.metal)}}}
  const up=o.roofHole,z9=shaft?shaft[1]:z0,yAt=(x,R,bow)=>top+.05*(1-(x/max(.4,R))**2)*(bow?1:0),lid=(a,b,x0,x1)=>{const bow=x0==null&&x1==null,k=max(1,round((b-a)/2));P.sheet(k,6,(i,j)=>{const z=mix(a,b,i/k),L=x0??-X(z,top-.02),R=x1??X(z,top-.02),x=mix(L,R,j/6);return [x,yAt(x,R,bow),z]},0xf2f3f0,F.lining)
   // Panels with a groove between them, a slot for the air down both sides, and now and then a smoke detector
   for(let z=a+1.2+.02;z<b-.2;z+=2.4)for(const zz of [z+1.18]){if(zz>b-.1)continue;P.sheet(6,1,(i,j)=>{const L=x0??-X(zz,top-.02),R=x1??X(zz,top-.02),x=mix(L,R,i/6);return [x,yAt(x,R,bow)-.004,zz+(j-.5)*.016]},0x8f9592,F.paint)}
   if(bow){const m=max(1,round((b-a)/4));for(const s of [-1,1])P.sheet(m,1,(i,j)=>{const z=mix(a+.3,b-.3,i/m),R=X(z,top-.02),x=R*(bins?.42:.62)+j*.05;return [s*x,yAt(x,R,true)-.005,z]},0x9aa19f,F.vents);for(let z=a+2.45;z<b-.5;z+=4.8){P.tube([.3,top+.05,z],[.3,top+.015,z],.055,0xdfe2df,F.panel,{n:10,r2:.045});disc(P,[.3,top+.0145,z],.008,0xff5a3c,F.glow,6)}}}
  if(shaft){if(shaft[0]>z0)lid(z0,shaft[0]);lid(shaft[0],shaft[1],null,shaft[2]);lid(shaft[0],shaft[1],shaft[3])}if(up){lid(z9,up[0]);lid(up[0],up[1],up[2]);lid(up[0],up[1],null,-up[2]);lid(up[1],z1)}else lid(z9,z1)
  for(let z=z0+1.2;z<z1-1.2;z+=2.4)if(!(up&&z>up[0]-.6&&z<up[1]+.6)&&!(shaft&&z<shaft[1]+.4)){P.box(0,top+.035,z,.4,.014,1.56,0xb4bab8,F.panel);P.box(0,top+.028,z,.32,.012,1.48,glow,F.glow)}
 })
}
// ---- A wall across the cabin, with or without a way through
export const wallAcross=(P,H,fl,ceil,z,c,{door=0,fin=F.lining,inset=.1,thick=.06,x0=null,skip=0,bare=0}={})=>{
 const X=y=>max(.2,H.side(1,z,y,-inset)[0]),dark=tone(c,.68),pf=fin===F.lining?F.panel:fin
 for(const s of [-1,1]){if(x0!=null&&s<0)continue;P.sheet(1,6,(i,j)=>{const y=mix(fl,fl+ceil,j/6);return [s*(i?X(y):door/2),y,z-thick/2]},c,fin);P.sheet(1,6,(i,j)=>{const y=mix(fl,fl+ceil,j/6);return [s*(i?X(y):door/2),y,z+thick/2]},c,fin)
  if(door){P.sheet(1,1,(i,j)=>[s*door/2,fl+(j?ceil:0),z+(i?1:-1)*thick/2],0xb3bcc0,F.metal);P.soft(s*(door/2+.012),fl+ceil/2,z,.034,ceil,thick+.03,.01,0xa9b2b6,F.metal,1)}
  // Kick plates and a sunk panel on both faces, following the curve of the wall
  for(const d of [-1,1]){const face=(y0,y1,m,k,col,f)=>P.sheet(1,4,(i,j)=>{const y=mix(y0,y1,j/4),a=door/2+m,b=X(y)-m;return [s*(i?max(a+.01,b):a),y,z+d*(thick/2+k)]},col,f);if(X(fl+1)-door/2<.3)continue;face(fl,fl+.13,.03,.006,0x8b959a,F.metal);if(!bare){face(fl+.2,fl+.86,.075,.003,dark,pf);face(fl+.21,fl+.85,.085,.006,tone(c,1.03),pf);face(fl+.94,fl+ceil-.34,.075,.003,dark,pf);face(fl+.95,fl+ceil-.35,.085,.006,tone(c,1.03),pf)}}}
 for(const s of [-1,1])if(x0==null||s>0)P.sheet(1,1,(i,j)=>[s*(i?X(fl+ceil)*.97:0),fl+ceil+(j?.16:-.02),z+thick/2],c,fin)
 if(door){P.box(0,fl+ceil-.06,z,door,.12,thick,c,pf);P.box(0,fl+ceil-.13,z,door+.05,.03,thick+.03,0xa9b2b6,F.metal);P.box(0,fl+.004,z,door,.01,thick+.1,0x8b959a,F.metal)}
 if(!skip)for(const s of [-1,1])P.solid(s<0?-9:door/2,fl,z-thick/2,s<0?-door/2:9,fl+ceil,z+thick/2)}

// ---- Stairs: n steps up along dir from foot, between x0 and x1, closed underneath
export function staircase(P,{x0,x1,foot,dir,go,rise,n,low,carpet=0x23324f,side=0xd9d2c4,rail=0x6b4a2e,over=.92,open=[0,0]}){
 const wide=x1-x0,xc=(x0+x1)/2,y=k=>low+rise*k,z=k=>foot+dir*go*k,slope=(k,off)=>y(k)+off
 for(let k=1;k<=n;k++){const m=z(k-.5);P.box(xc,y(k)-.02,m-dir*.012,wide,.04,go+.024,carpet,F.carpet);P.box(xc,y(k)-.022,z(k-1)-dir*.026,wide,.044,.012,0xc3a35a,F.metal);P.box(xc,y(k)-.05,z(k-1)-dir*.014,wide-.04,.01,.01,0xffe2a8,F.glow);P.sheet(1,1,(i,j)=>[i?x1:x0,j?y(k)-.04:y(k-1),z(k-1)],tone(carpet,.8),F.carpet)}
 P.sheet(1,1,(i,j)=>[i?x1:x0,slope(j?n:0,-.26),z(j?n:0)],side,F.panel)
 // Side boards that hide the ends of the steps
 for(const x of [x0,x1]){const e=x===x0?-1:1,a=[0,slope(0,-.26),z(0)],b=[0,slope(0,.2),z(0)],c=[0,slope(n,.2),z(n)],d=[0,slope(n,-.26),z(n)],at=(p,k)=>[x+e*k,p[1],p[2]];for(const k of [0,.035])P.face([at(a,k),at(b,k),at(c,k),at(d,k)],side,F.panel);P.face([at(b,0),at(b,.035),at(c,.035),at(c,0)],rail,F.wood);P.face([at(a,0),at(a,.035),at(d,.035),at(d,0)],side,F.panel)
  const o=x+e*.0175;for(let k=0;k<=n;k+=2){const kk=min(n,k+.5);P.tube([o,slope(kk,.2),z(kk)],[o,slope(kk,over),z(kk)],.013,0xc9d0d4,F.metal,{n:6,cap:false})}for(const v of [.45,.7])P.tube([o,slope(.5,v),z(.5)],[o,slope(n-.5,v),z(n-.5)],.008,0xc9d0d4,F.metal,{n:5});P.tube([o,slope(.4,over),z(.4)],[o,slope(n-.4,over),z(n-.4)],.028,rail,F.wood,{n:8})}
}
