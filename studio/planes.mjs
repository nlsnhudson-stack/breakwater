// The five aircraft of the new map, each drawn here from nothing: an Airbus in
// easyJet colours, a British Airways double-decker, Concorde, a private jet and
// an RAF F-35 with missiles. planekit.mjs has the tools.
import {Plane,F,G,hull,drawHull,patch,pane,porthole,sideText,letters,wordWidth,wing,skinWing,hinge,wingProbes,engine,pylon,gear,ribbon,outline,bodyProbes,clamp,mix,smooth,add,sub,mul,norm} from './planekit.mjs'
const {sin,cos,PI,abs,min,max,sqrt,hypot,round,floor}=Math
const white=0xf4f6f7,navy=0x0c2450,red=0xc8102e,orange=0xff6600,steel=0xb9c3ca,dark=0x23292f,glass=0x132e40,seal=0x1b2126

// ---- What planes share
// The windscreen: joints from the middle round to the side, [z low, angle low, z high, angle high].
const paneAt=(a,b,e,o)=>{const L=t=>[mix(a[0],b[0],t),mix(a[1],b[1],t)],T=t=>[mix(a[2],b[2],t),mix(a[3],b[3],t)],l=[L(e),L(1-e)],t=[T(e),T(1-e)],k=o;return [[mix(l[0][0],t[0][0],k),mix(l[0][1],t[0][1],k)],[mix(l[1][0],t[1][0],k),mix(l[1][1],t[1][1],k)],[mix(t[1][0],l[1][0],k),mix(t[1][1],l[1][1],k)],[mix(t[0][0],l[0][0],k),mix(t[0][1],l[0][1],k)]]}
// Where the hull is left open behind the glass.
const glazed=joints=>{const Q=joints.slice(1).map((b,i)=>paneAt(joints[i],b,i?.012:-.01,.01)),z0=min(...joints.map(j=>j[0])),z1=max(...joints.map(j=>j[2]));return (z,a)=>{if(z<z0||z>z1)return false;if(a>90)a=180-a;return Q.some(q=>{let pos=0,neg=0;for(let k=0;k<4;k++){const u=q[k],v=q[(k+1)%4],c=(v[0]-u[0])*(a-u[1])-(v[1]-u[1])*(z-u[0]);c>0?pos++:neg++}return !pos||!neg})}}
function windscreen(P,H,joints,{surround=seal,gap=.06}={}){
 P.as({group:G.skin,mat:1,name:'Windscreen'},()=>{for(const s of [-1,1])for(let i=0;i<joints.length-1;i++){const a=joints[i],b=joints[i+1],g=gap*(i?1:.5)
  const q=(e,o)=>paneAt(a,b,e,o),out=q(-.03,-.09),mid=q(g,.07);for(let k=0;k<4;k++)pane(P,H,s,[out[k],out[(k+1)%4],mid[(k+1)%4],mid[k]],surround,F.panel,.008,k%2?6:6,2)
  P.as({mat:7},()=>pane(P,H,s,q(g,.07),glass,F.glass,.018,6,6))}})
}
const deckGrey=0x4a5560,deckDark=0x20262c
// Where the cabin ends and the way to the cockpit begins: from there on people
// walk among the solid things listed with P.solid. near is the place along the
// plane, wide half its width, above the lowest it reaches; also is one more box.
// Somebody who gets up from the controls stands at z.
function forward(t,{near,wide,tall,z,above=-9,also=[0,0,0,0,0,0]}){t.forward=[near,wide,above,tall,z,t.deckFloor,...also]}
// What a pilot sees: the glareshield, screens, levers, seats and the window posts.
// room says how it joins the cabin: back is the wall between them, low the cabin
// floor, high its ceiling and way half the width of the doorway, which stands open.
function flightDeck(P,H,e,joints,{stick='yoke',half=1.1,levers=2,seats=true,roof=.62,room}={}){
 P.as({group:G.deck,mat:2,name:'Flight deck'},()=>{
  const face=e[2]-.955,top=e[1]-.285,back=room.back,fl=P.t.deckFloor=room.floor??e[1]-1.2
  // Glareshield, with a lip over the screens
  P.sheet(16,5,(i,j)=>{const u=i/8-1,x=u*half,b=.05*(1-u*u);return [x,top+b-.012*j*(j<5?1:3),face+.11-j*.12-.16*u*u]},0x15191d,F.cloth)
  P.sheet(16,1,(i,j)=>{const u=i/8-1;return [u*half,top+.05*(1-u*u)-(j?.05:0),face+.112-.16*u*u]},0x101316,F.rubber)
  P.sheet(16,3,(i,j)=>{const u=i/8-1;return [u*half,top-.02-j*.27,face-.012-.16*u*u*(j?1:1)+(j>1?(j-1)*.09:0)]},deckGrey,F.panel)
  const screen=(x,y,w,h,c,fn)=>{const z=face+.004-.16*(x/half)**2;P.box(x,y,z-.006,w+.03,h+.03,.02,0x0d1013,F.rubber);P.box(x,y,z+.006,w,h,.004,c,F.screen);fn?.(x,y,z+.009)}
  const bar=(x,y,z,w,h,c)=>P.box(x,y,z,w,h,.002,c,F.glow),X=e[0]
  const map=(x,y,z)=>{for(let k=0;k<7;k++)bar(x-.09+k*.03,y-.05+.03*sin(k*1.3+x),z,.026,.005,k%3?0x35d07f:0xe85bd0);bar(x,y-.07,z,.012,.03,0xffd34d);for(let k=1;k<3;k++)bar(x,y-.07+k*.055,z,.2-.03*k,.0025,0x6f7e88)}
  const eng=(x,y,z)=>{for(let k=0;k<levers;k++){const u=x-.1+.2*(levers>1?k/(levers-1):.5);bar(u,y+.045,z,.03,.05,0x35d07f);bar(u,y-.02,z,.03,.03,0x9fe3ff);bar(u,y-.06,z,.035,.012,0xffb84d)}}
  for(const s of [-1,1]){const x=X+s*.585;if(abs(x)<half-.12)screen(x,top-.155,.27,.21,0x0a1622,s<0?map:eng)}
  if(X){const x=-X;screen(x,top-.155,.27,.21,0x0c2a45,(u,y,z)=>{bar(u,y-.035,z,.2,.07,0x6b4526);bar(u,y,z,.12,.006,0xffd34d)});if(half>1)screen(x+.3,top-.155,.24,.21,0x0a1622,map)}
  screen(0,top-.42,.26,.17,0x0a1622,eng);screen(X+(X?.0:.3),top-.42,.22,.14,0x0d1a14,(u,y,z)=>{for(let k=0;k<5;k++)bar(u-.02,y+.045-k*.022,z,.14-.02*(k%3),.006,0x7ee2a0)})
  // Knobs, gauges and guarded switches along the panel edge
  for(let k=0;k<14;k++){const x=mix(-half*.8,half*.8,k/13),z=face+.115-.16*(x/half)**2;P.box(x,top+.018+.05*(1-(x/half)**2),z-.02,.05,.028,.03,k%3?0x2c343b:0x394750,F.panel);P.tube([x,top+.02+.05*(1-(x/half)**2),z-.004],[x,top+.02+.05*(1-(x/half)**2),z+.012],.009,k%4?0xc9d0d4:0xff9a3c,k%4?F.metal:F.glow,{n:6})}
  // Between the seats, or beside a single one: throttles, flap and brake levers, radios
  const px=X?0:.47,pw=X?.3:.2;P.soft(px,e[1]-.79,face+.62,pw,.34,.95,.05,deckGrey,F.panel,2);P.box(px,e[1]-.612,face+.62,pw-.03,.012,.9,deckDark,F.panel)
  for(let k=0;k<levers;k++){const x=px+(k-(levers-1)/2)*min(.06,pw/(levers+1)),b=[x,e[1]-.61,face+.45],t=[x,e[1]-.45,face+.36];P.tube(b,t,.007,0xaeb6bb,F.metal,{n:6});P.soft(t[0],t[1],t[2],min(.05,pw/(levers+1.2)),.035,.045,.012,k%2?0xf0f0ea:0xdfe3e4,F.panel)}
  for(const [dx,dz,c] of [[-.09,.72,0xf2f2ee],[.09,.72,0xd6382c],[.09,.36,0xe9e2c8]])if(pw>.25||dx>0){const x=px+dx*pw/.3;P.tube([x,e[1]-.61,face+dz],[x,e[1]-.53,face+dz-.03],.006,0x9aa3a8,F.metal,{n:5});P.box(x,e[1]-.525,face+dz-.032,.04,.022,.03,c,F.panel)}
  for(let r=0;r<4;r++)for(let k=0;k<(pw>.25?6:4);k++)P.box(px-pw*.38+k*pw*.76/(pw>.25?5:3),e[1]-.602,face+.86+r*.045,.026,.012,.026,(r+k)%5?0x313a41:(r+k)%2?0x37d67a:0xffb040,(r+k)%5?F.panel:F.glow)
  // Controls in front of each seat
  for(const x of X&&seats?[X,-X]:[X]){if(stick==='yoke'){const y=e[1]-.6,z=face+.32;P.tube([x,y-.35,z-.1],[x,y,z],.026,0x20262b,F.panel,{n:8});P.tube([x,y,z-.05],[x,y,z+.02],.05,0x20262b,F.panel);P.box(x,y+.03,z+.01,.2,.05,.04,0x262d33,F.panel);for(const s of [-1,1]){P.tube([x+s*.1,y+.03,z+.01],[x+s*.165,y+.1,z+.02],.02,0x262d33,F.rubber);P.tube([x+s*.165,y+.1,z+.02],[x+s*.17,y+.19,z+.035],.018,0x262d33,F.rubber);P.box(x+s*.168,y+.2,z+.035,.022,.02,.02,s<0?0xd6382c:0xe8e8e8,F.panel)}}
   else{const s=x<0?-1:1,q=[x+s*.42,e[1]-.62,face+.52];P.soft(q[0],q[1]-.1,q[2],.16,.16,.42,.04,deckGrey,F.panel,2);P.tube(q,add(q,[0,.13,-.02]),.02,0x15191c,F.rubber);P.soft(q[0],q[1]+.16,q[2]-.02,.045,.07,.055,.018,0x15191c,F.rubber);P.box(q[0],q[1]+.2,q[2]-.03,.014,.01,.014,0xd6382c,F.panel)}
   for(const s of [-1,1])P.box(x+s*.13,e[1]-1.02,face+.12,.1,.12,.025,0x858f95,F.metal)}
  if(seats)for(const x of X?[X,-X]:[X]){const z=e[2]+.1;P.soft(x,e[1]-.78,z-.02,.46,.13,.5,.05,0x39444d,F.cloth,2);P.soft(x,e[1]-.38,z+.27,.44,.74,.12,.05,0x39444d,F.cloth,0,-.1);P.soft(x,e[1]+.08,z+.34,.27,.2,.1,.04,0x5a646c,F.cloth);P.box(x,e[1]-.36,z+.345,.36,.62,.02,0x23292e,F.panel);P.solid(x-.24,fl,z-.2,x+.24,e[1]-.7,z+.3);P.solid(x-.22,fl,z+.2,x+.22,e[1]+.12,z+.36);for(const s of [-1,1]){P.soft(x+s*.25,e[1]-.56,z+.04,.05,.05,.36,.02,0x2a3238,F.rubber,2);P.box(x+s*.11,e[1]-.34,z+.2,.045,.6,.012,0xc9452e,F.cloth)}P.box(x,(e[1]-.84+fl)/2,z+.02,.34,e[1]-.84-fl,.4,0x5f6a72,F.gear)}
  // Floor and side consoles
  const broad=max(half,H.W(back))+.06,cons=joints?back-.62:back;P.sheet(2,1,(i,j)=>[(i-1)*broad,fl,j?back:face-.4],0x2b3238,F.carpet);P.solid(-broad,fl-.16,face-.4,broad,fl,back)
  for(const s of [-1,1]){const x=s*(half-.12);P.soft(x,e[1]-.75,(face+cons)/2+.05,.3,.22,cons-face-.1,.05,deckGrey,F.panel,2);P.box(x+s*.02,(e[1]-.86+fl)/2,(face+cons)/2+.05,.2,e[1]-.86-fl,cons-face-.16,0x3c464f,F.panel);for(let k=0;k<6;k++)P.box(x-s*.06,e[1]-.636,face+.35+k*.16,.05,.012,.05,k%3?0x2d353c:0x3a90c8,k%3?F.panel:F.glow);P.solid(min(x-.15,x+.15),fl,face,max(x-.15,x+.15),e[1]-.64,cons+.05)}
  P.solid(-broad,fl,face-.8,broad,top+.04,face+.1);P.solid(px-pw/2,fl,face+.1,px+pw/2,e[1]-.6,face+1.1)
  if(!joints)return
  // The lining, cut out for the windows, and the posts between them
  const ceilAt=z=>mix(e[1]+roof,min(room.high,H.T(back)-.09),smooth(e[2]+.4,e[2]+.75,z))
  const N=joints.length,at=(k,t,s,off)=>{const j=joints[k];return H.at(mix(j[0],j[2],t),(s>0?mix(j[1],j[3],t):180-mix(j[1],j[3],t))*PI/180,off)}
  const sill=(s,z)=>{const a=joints.map((_,k)=>at(k,-.04,s,-.03));if(z<=a[0][2])return a[0][1];for(let k=0;k<N-1;k++)if(z<=a[k+1][2])return mix(a[k][1],a[k+1][1],(z-a[k][2])/max(.001,a[k+1][2]-a[k][2]));return a[N-1][1]}
  const wallAt=(s,z,y)=>[s*max(half+.02,y>H.mid(z)?abs(H.side(s,z,y,-.035)[0]):H.W(z)-.035),y,z]
  for(const s of [-1,1]){
   for(let k=0;k<N;k++){const w=k?.045:.05;P.sheet(6,2,(i,j)=>{const t=i/6*1.16-.08,p=at(k,t,s,-.035),q=k?sub(at(min(N-1,k+1),t,s,-.035),at(k-1,t,s,-.035)):[s,0,0],d=norm(q);return add(add(p,mul(d,(j-1)*w*(k?1:.5)+(k?0:s*w*.0))),[0,j===1?-.03:0,j===1?.035:0])},0x5b6670,F.panel)}
   for(let k=0;k<N-1;k++){P.sheet(4,3,(i,j)=>{const u=i/4,a=at(k,-.04,s,-.03),b=at(k+1,-.04,s,-.03),p=[0,1,2].map(n=>mix(a[n],b[n],u)),t=j/3;return [p[0],mix(p[1],min(p[1],top)-.1,t),min(p[2],face-.02)]},0x56616b,F.panel)
    // Behind the panel the side wall runs from the sill down to the floor
    {const a=at(k,-.04,s,-.03),b=at(k+1,-.04,s,-.03),from=clamp((face-.2-a[2])/(b[2]-a[2]),0,1);if(from<.98)P.sheet(8,7,(i,j)=>{const u=mix(from,1,i/8),q=[0,1,2].map(n=>mix(a[n],b[n],u));const w=j?wallAt(s,q[2],mix(q[1],fl,(j-1)/6)):q,near=smooth(face+.34,face+.06,q[2]);return [s*max(abs(w[0]),(half+.012)*near),w[1],w[2]]},0x56616b,F.panel)};P.sheet(4,3,(i,j)=>{const u=i/4,a=at(k,1.04,s,-.03),b=at(k+1,1.04,s,-.03),p=[0,1,2].map(n=>mix(a[n],b[n],u)),t=j/3;return [mix(p[0],p[0]*.55,t),mix(p[1],e[1]+roof,t),mix(p[2],max(p[2],e[2]-.35)+.15,t)]},0x6b7680,F.panel)}
   P.sheet(4,14,(i,j)=>{const a=at(N-1,1.08,s,-.03),b=at(N-1,-.06,s,-.03),y=j<4?mix(a[1],b[1],j/3):mix(b[1],fl,(j-3)/5),z0=j<4?mix(a[2],b[2],j/3):b[2]
    if(j<9){const z=mix(z0-.01,back,i/4);return j<4?H.side(s,z,y,-.035):wallAt(s,z,y)}return [s*max(half,H.W(back))*1.02,fl,back]},0x65707a,F.panel)
   // Above the last window the lining follows the hull up and over to the middle
   P.sheet(8,10,(i,j)=>{const a=at(N-1,1.08,s,-.03),z=mix(a[2]-.01,back,i/8),cy=ceilAt(z),y=mix(min(a[1],cy)-(j?0:.05),cy,min(1,j/5)),side=H.side(s,z,min(y,H.T(z)-.02),-.045);return j<=5?[side[0],y,z]:[mix(side[0],0,(j-5)/5),cy,z]},0x6b7680,F.panel)
   // From the end of the panel out to the wall, no higher than the sill of the window beside it
   P.sheet(3,3,(i,j)=>{const z=face-.175+(j>1?.11:0),y=[top+.01,top-.3,top-.56,fl][j],x=i?mix(half,max(half+.02,H.W(z)+.05),i/3):half*.985;return [s*x,j?y:mix(y,min(y,sill(s,z)+.02),i/3),z]},0x4a5560,F.panel)
   P.sheet(3,1,(i,j)=>{const z=j?face-.42:face-.17,x=mix(half*.985,max(half+.02,H.W(z)+.05),i/3);return [s*x,mix(top+.008,min(top+.008,sill(s,z)+.018),i/3),z]},0x15191d,F.cloth)}
  // The overhead panel, and the ceiling from there back to the last window
  {const z1=at(N-1,1.08,1,-.03)[2];P.sheet(6,2,(i,j)=>{const z=mix(e[2]-.3,max(z1,e[2]+.4),i/6);return [(j-1)*max(half*.78,z>z1-.05?abs(H.side(1,z,ceilAt(z)-.02,-.045)[0]):0),ceilAt(z)+.012,z]},0x6b7680,F.panel)}
  P.box(0,e[1]+roof-.012,e[2]+.06,.62,.03,.62,deckDark,F.panel)
  for(let r=0;r<7;r++)for(let k=0;k<9;k++){const lit=(r*5+k*3)%7===0;P.box(-.26+k*.065,e[1]+roof-.034,e[2]-.2+r*.085,lit?.034:.022,.018,lit?.02:.028,lit?((r+k)%2?0x55d98a:0xffb347):0xaab4ba,lit?F.glow:F.metal)}
  // The wall behind, with the way through to the cabin and its door folded back against it
  const w=room.way,cy=ceilAt(back),lintel=min(cy-.03,room.high-.02,fl+2.02),side=y=>abs(H.side(1,back,clamp(y,H.B(back)+.05,H.T(back)-.05),-.045)[0]),zw=back-.045
  for(const s of [-1,1]){P.sheet(1,8,(i,j)=>{const y=mix(fl,cy,j/8);return [s*(i?max(w+.02,y<H.mid(back)?max(half,side(y)):side(y)):w),y,zw]},0x59646d,F.panel);P.sheet(1,1,(i,j)=>[s*w,j?lintel:fl,i?back+.035:zw],0x8b969d,F.metal);P.box(s*(w+.02),(fl+lintel)/2,zw-.012,.04,lintel-fl,.03,0x8b969d,F.metal)
   P.solid(s<0?-broad-.3:w,room.low-.1,back-.05,s<0?-w:broad+.3,room.high+.5,back+.03);P.solid(s<0?-broad-.4:half-.02,fl,face-.4,s<0?-half+.02:broad+.4,cy+.3,back)}
  P.box(0,(lintel+cy+.1)/2,back-.005,2*w,cy+.1-lintel,.08,0x59646d,F.panel);P.solid(-w,lintel,back-.05,w,room.high+.5,back+.03);P.solid(-broad,e[1]+roof,face-.4,broad,e[1]+roof+.4,e[2]+.4);P.solid(-broad,cy,e[2]+.4,broad,cy+.4,back)
  {const d=min(2*w,side(fl+.5)-w-.05),x=w+.05+d/2,h=lintel-fl-.03;P.box(x,fl+.015+h/2,zw-.05,d,h,.035,0x707b84,F.panel);P.box(x,fl+.015+h*.5,zw-.07,d*.8,h*.86,.006,0x7f8a92,F.panel);P.box(x+d*.36,fl+h*.52,zw-.085,.03,.16,.03,0xc9d0d4,F.metal);P.box(x+d*.36,fl+h*.62,zw-.077,.05,.05,.01,0x1d2328,F.rubber);P.turned([x-d*.1,fl+h*.86,zw-.074],'z',[[0,.022],[-.008,.016,0x9fd8ff,F.glow],[-.009,.002]],0x23292e,F.metal,10);for(const y of [.18,.5,.82])P.tube([w+.035,fl+h*y-.05,zw-.045],[w+.035,fl+h*y+.05,zw-.045],.016,0xc9d0d4,F.metal,{n:6});P.solid(w+.02,fl,zw-.075,w+.05+d,lintel,zw)}
  // On the port side of the wall: breakers, a fire bottle and a hook for the jackets
  {const x0=-w-.09,wide=min(.62,side(fl+1.1)-w-.2);P.box(x0-wide/2,fl+1.18,zw-.012,wide,.5,.02,deckDark,F.panel);for(let r=0;r<5;r++)for(let k=0;k<floor(wide/.06);k++)P.box(x0-.04-k*.06,fl+1.0+r*.09,zw-.028,.016,.022,.02,(r*7+k*3)%11?0xc3cacd:0xff9a3c,(r*7+k*3)%11?F.metal:F.glow);P.tube([x0-.1,fl+.2,zw-.08],[x0-.1,fl+.58,zw-.08],.055,0xc8202c,F.paint,{n:10});P.box(x0-.1,fl+.62,zw-.08,.05,.07,.05,0x20262b,F.metal);P.soft(x0-.34,fl+.3,zw-.1,.24,.34,.16,.03,0x23282d,F.cloth)}
  // Up from the cabin
  const rise=fl-room.low,steps=round(rise/.17)-1;for(let k=0;k<max(0,steps);k++){const y=room.low+rise*(k+1)/(steps+1),z=back+.03+.19*(steps-k),wide=2*w+.08;P.box(0,(room.low+y)/2,(back+z)/2+.01,wide,y-room.low,z-back,0x39434b,F.panel);P.box(0,y+.003,z-.02,wide,.008,.035,0xffd98a,F.glow);P.solid(-wide/2,room.low,back,wide/2,y,z)}
  P.sheet(1,1,(i,j)=>[(i?1:-1)*w,j?fl:room.low,back+.035],0x39434b,F.panel);P.box(0,fl+.002,back+.02,2*w,.008,.03,0xffd98a,F.glow)
  P.t.stairs=max(0,steps)*.19
 })
}
// ---- Cabins
// One seat, facing the nose. Every seat of a plane has the same faces in it.
function seat(P,x,y,z,o){
 const {w=.44,c=0x2c3f58,head=0xe8e6df,shell=0xd3d8da,trim=0x596670,turn=1,arm=0x2a3036,h=1}=o,b=t=>z+t*turn
 P.as({name:'Passenger seat'},()=>{const list=P.lists[P.now.group],from=list.length
  P.box(x,y+.17,b(.02),w*.62,.05,.3,0x7c878e,F.gear);for(const s of [-1,1])P.box(x+s*w*.27,y+.1,b(.02),.04,.2,.34,0x8d979d,F.gear)
  P.soft(x,y+.4,b(-.04),w,.15,.47,.055,c,F.cloth,0);const low=list.length-from;P.soft(x,y+.72*h,b(.2),w*.97,.62*h,.13,.05,c,F.cloth,0,-.13*turn);P.soft(x,y+1.02*h,b(.225),w*.7,.24,.13,.05,head,F.head,0,-.13*turn)
  P.box(x,y+.7*h,b(.285),w*.93,.72*h,.03,shell,F.panel);P.box(x,y+.86*h,b(.303),w*.62,.2,.012,0x0b141c,F.rubber);P.box(x,y+.86*h,b(.311),w*.55,.165,.004,o.screen??0x19537d,F.screen);P.box(x,y+.6*h,b(.306),w*.74,.16,.02,trim,F.panel);P.box(x-w*.1,y+.84*h,b(.314),w*.28,.012,.002,0x8fe0ff,F.glow)
  P.t.seatCut=[low,list.length-from] // where the back begins and ends, for a seat that breaks in two
  for(const s of [-1,1]){P.soft(x+s*(w/2+.022),y+.62,b(.03),.045,.05,.4,.018,arm,F.rubber,2);P.box(x+s*(w/2+.022),y+.48,b(.06),.03,.24,.3,shell,F.panel)}
 })
}
// The lining of one deck between z0 and z1, with an opening at every window.
function lining(P,H,o){
 const {floor:fl,ceil,z0,z1,windows,wy,ww=.13,wh=.19,wall=0xe9ebe8,low=0xcfd3d2,carpet=0x253950,edge=0xf4efe0,bins=true,glow=0xfff3dd,mood=0x7fb6ff,inset=.1,binC=0xf3f3ef,aisle=.36,gapFrom,hole,pit,shaft}=o,top=fl+ceil
 const X=(z,y)=>max(.2,H.side(1,z,y,-inset)[0]),pitch=windows.length>1?windows[1]-windows[0]:.6,cut=(a,b)=>(hole&&a<hole[1]&&b>hole[0])
 P.as({name:'Cabin lining'},()=>{
  const n=max(2,round((z1-z0)/1.2)),bandAt=(s,y0,y1,c,fin,a=z0,b=z1,m=2,k=max(1,round((b-a)/1.6)))=>P.sheet(k,m,(i,j)=>{const z=mix(a,b,i/k),y=mix(y0,y1,j/m);return [s*X(z,y),y,z]},c,fin)
  for(const s of [-1,1]){
   bandAt(s,fl,fl+.12,0x6d777d,F.metal,z0,z1,1);bandAt(s,fl+.12,wy-wh-.12,low,F.paint);bandAt(s,wy+wh+.12,top+.012,wall,F.paint,z0,z1,3)
   // Between the first and last windows, a panel with a rounded hole for each
   const ws=windows.filter(z=>z-pitch/2>z0&&z+pitch/2<z1);let from=z0
   for(const w of ws){if(w-pitch/2>from+.01)bandAt(s,wy-wh-.12,wy+wh+.12,wall,F.paint,from,w-pitch/2,2);from=w+pitch/2
    const N=16,O=(t,k,off)=>{const c=cos(t),d=sin(t),e=.62,z=w+ww*k*Math.sign(c)*abs(c)**e,y=wy+wh*k*Math.sign(d)*abs(d)**e;return [s*(max(.2,H.side(1,z,y,-off)[0])),y,z]},R=t=>{const c=cos(t),d=sin(t),q=1/max(abs(c),abs(d)),z=w+c*q*pitch/2,y=wy+d*q*(wh+.12);return [s*X(z,y),y,z]}
    P.sheet(1,N,(i,j)=>{const t=2*PI*j/N+PI/4;return i?O(t,1.12,inset-.006):R(t)},wall,F.paint);P.sheet(1,N,(i,j)=>O(2*PI*j/N+PI/4,i?1:1.12,i?.02:inset-.006),0xd9dcdb,F.paint)}
   if(from<z1)bandAt(s,wy-wh-.12,wy+wh+.12,wall,F.paint,from,z1,2)
   // Lockers keep clear of the way out
   const bz=s<0&&P.t.door&&abs(P.t.door[2]-fl)<.3?P.t.door[0]+P.t.door[1]+.12:z0+.6
   if(bins){const bx=z=>X(z,top-.3),prof=[[0,-.5],[-.16,-.56],[-.5,-.44],[-.56,-.26],[-.5,-.03],[-.42,0]];P.sheet(n,prof.length-1,(i,j)=>{const z=mix(bz,z1-.6,i/n);return [s*(bx(z)+prof[j][0]*(o.binW??1)),top+prof[j][1],z]},binC,F.panel);for(const z of [bz,z1-.6])P.face(prof.map(p=>[s*(bx(z)+p[0]*(o.binW??1)),top+p[1],z]),binC,F.panel)
    for(let z=bz+.4;z<z1-1;z+=.84){const x=bx(z)-.38*(o.binW??1);P.box(s*x,top-.522,z,.16,.02,.34,0xc6cccd,F.panel);P.box(s*x,top-.534,z-.06,.05,.008,.05,(round(z*7)%5)?0xfff2cf:0x9fd8ff,F.glow);P.box(s*(bx(z)-.545*(o.binW??1)),top-.36,z,.012,.03,.12,0x9aa4a9,F.metal)}
    P.sheet(n,1,(i,j)=>{const z=mix(bz,z1-.6,i/n);return [s*(bx(z)-(.44+.06*j)*(o.binW??1)),top-.004-.03*j,z]},mood,F.glow)}
   P.sheet(n,1,(i,j)=>{const z=mix(z0,z1,i/n);return [s*(X(z,wy+wh+.3)-.012),wy+wh+.22+.035*j,z]},glow,F.glow)
  }
  // Floor, carpet edge lights and the ceiling
  const slab=(a,b,x0,x1)=>{const k=max(1,round((b-a)/2));P.sheet(k,1,(i,j)=>{const z=mix(a,b,i/k);return [j?(x1??X(z,fl)):(x0??-X(z,fl)),fl,z]},carpet,F.carpet);P.sheet(k,1,(i,j)=>{const z=mix(a,b,i/k);return [j?(x1??X(z,fl)):(x0??-X(z,fl)),fl-.12,z]},0x5d676e,F.metal)}
  if(pit){slab(z0,pit[0]);slab(pit[0],pit[1],null,pit[2]);slab(pit[0],pit[1],pit[3]);slab(pit[1],z1)}else if(hole){slab(z0,hole[0]);slab(hole[0],hole[1],hole[2]);slab(hole[0],hole[1],null,-hole[2]);slab(hole[1],z1)}else slab(z0,z1)
  for(const s of [-1,1])for(let z=z0+.3;z<z1-.3;z+=.5)if(!cut(z,z+.1))P.box(s*aisle,fl+.004,z,.022,.008,.2,edge,F.glow)
  const up=o.roofHole,z9=shaft?shaft[1]:z0;const lid=(a,b,x0,x1)=>{const k=max(1,round((b-a)/2));P.sheet(k,6,(i,j)=>{const z=mix(a,b,i/k),L=x0??-X(z,top-.02),R=x1??X(z,top-.02),x=mix(L,R,j/6);return [x,top+.05*(1-(x/max(.4,R))**2)*(x0==null&&x1==null?1:0),z]},0xf2f3f0,F.paint)}
  if(shaft){if(shaft[0]>z0)lid(z0,shaft[0]);lid(shaft[0],shaft[1],null,shaft[2]);lid(shaft[0],shaft[1],shaft[3])}if(up){lid(z9,up[0]);lid(up[0],up[1],up[2]);lid(up[0],up[1],null,-up[2]);lid(up[1],z1)}else lid(z0,z1)
  if(!up||true)for(let z=z0+1.2;z<z1-1.2;z+=2.4)if(!(up&&z>up[0]-.6&&z<up[1]+.6)&&!(shaft&&z<shaft[1]+.4))P.box(0,top+.03,z,.34,.012,1.5,glow,F.glow)
 })
}
const wallAcross=(P,H,fl,ceil,z,c,{door=0,fin=F.panel,inset=.1,thick=.06,x0=null,skip=0}={})=>{const X=y=>max(.2,H.side(1,z,y,-inset)[0]);for(const s of [-1,1]){if(x0!=null&&s<0)continue;P.sheet(1,6,(i,j)=>{const y=mix(fl,fl+ceil,j/6);return [s*(i?X(y):door/2),y,z-thick/2]},c,fin);P.sheet(1,6,(i,j)=>{const y=mix(fl,fl+ceil,j/6);return [s*(i?X(y):door/2),y,z+thick/2]},c,fin);if(door)P.sheet(1,1,(i,j)=>[s*door/2,fl+(j?ceil:0),z+(i?1:-1)*thick/2],0xb3bcc0,F.metal)}for(const s of [-1,1])if(x0==null||s>0)P.sheet(1,1,(i,j)=>[s*(i?X(fl+ceil)*.97:0),fl+ceil+(j?.16:-.02),z+thick/2],c,fin);if(door)P.box(0,fl+ceil-.06,z,door,.12,thick,c,fin);if(!skip)for(const s of [-1,1])P.solid(s<0?-9:door/2,fl,z-thick/2,s<0?-door/2:9,fl+ceil,z+thick/2)}
// A galley: ovens, trolleys, taps and lockers, on side s against the wall.
function galley(P,H,s,fl,z,len,{h=1.95,deep=.72,c=0xdfe2e0}={}){const x=s*(H.side(1,z,fl+h*.55,-.12)[0]-deep/2);P.solid(x-deep/2,fl,z-len/2,x+deep/2,fl+h,z+len/2);P.as({name:'Galley'},()=>{P.box(x,fl+h/2,z,deep,h,len,c,F.panel);const f=x-s*(deep/2+.01),n=max(1,floor(len/.34));for(let k=0;k<n;k++){const u=z-len/2+(k+.5)*len/n;P.box(f,fl+.42,u,.02,.8,len/n-.03,0xb7c0c4,F.metal);P.box(f-s*.015,fl+.72,u,.02,.03,len/n-.12,0x59646b,F.metal);P.box(f,fl+1.52,u,.02,.36,len/n-.03,k%2?0x2b3338:0xc6cdd0,k%2?F.glass:F.metal);P.box(f-s*.012,fl+1.28,u,.014,.03,.1,k%2?0xffb34d:0x59d98a,F.glow);P.box(f,fl+1.8,u,.02,.16,len/n-.03,0xcfd5d6,F.panel)}P.box(f-s*.06,fl+.88,z,.18,.03,len,0x8e989d,F.metal);P.tube([f-s*.05,fl+.9,z],[f-s*.05,fl+1.06,z],.012,0xe1e5e6,F.metal);for(let k=0;k<3;k++)P.tube([f-s*.08,fl+.895,z-len*.3+k*.09],[f-s*.08,fl+1.0,z-len*.3+k*.09],.03,[0xd8402f,0xf2f2ee,0x4a7fb0][k],F.panel)})}
function lavatory(P,H,s,fl,z,len,{h=1.98,wide=.9,c=0xe4e7e5}={}){const out=H.side(1,z,fl+h*.55,-.12)[0],x=s*(out-wide/2);P.solid(x-wide/2,fl,z-len/2,x+wide/2,fl+h,z+len/2);P.as({name:'Lavatory'},()=>{P.box(x,fl+h/2,z,wide,h,len,c,F.panel);const f=x-s*(wide/2+.008);P.box(f,fl+.98,z,.014,1.86,min(.6,len*.8),0xced4d5,F.panel);P.box(f-s*.01,fl+1.0,z+.22,.014,.05,.07,0x7f8a90,F.metal);P.box(f-s*.01,fl+1.62,z,.012,.07,.16,(z*10|0)%2?0x57d684:0xe04a3a,F.glow);P.box(f-s*.01,fl+.3,z,.012,.18,.3,0xb5bdc0,F.metal)})}
const exitSign=(P,x,y,z)=>{P.box(x,y,z,.34,.13,.03,0x0f7a3d,F.glow);P.box(x-.05,y,z+.017,.14,.025,.004,0xffffff,F.glow);P.box(x+.08,y,z+.017,.04,.07,.004,0xffffff,F.glow);P.box(x-.05,y,z-.017,.14,.025,.004,0xffffff,F.glow);P.box(x+.08,y,z-.017,.04,.07,.004,0xffffff,F.glow)}

// ---- The door you walk out of
// It is on the port side. Bone 40 is the door itself and bone 41 the slide that
// blows up under it. w and h are the opening, y its sill, c the paint by height.
// 'steps' folds down on its sill with treads inside, 'slide' moves out and forward.
function wayOut(P,H,{z,w,y,h,kind,c=white,deep=.1,trim=0x87929a,inner=0xdfe3e1,window=true,wallX}){
 const s=-1,t=P.t,ground=-t.ground,X=(v,u)=>abs(H.side(s,v,u)[0]),top=y+h,at=(v,u,off)=>{const p=H.side(s,v,u,off);return p},paint=typeof c==='function'?c:()=>c
 const sill=X(z,y),drop=y-ground,run=kind==='steps'?sqrt(max(.04,h*h-drop*drop)):drop*1.45
 t.door=[z,w/2,y,h,run,kind==='steps'?1:2,sill,deep]
 P.as({bone:40,group:G.out,name:'Door'},()=>{const e=.012,n=10,m=4
  P.sheet(n,m,(i,j)=>at(mix(z-w/2+e,z+w/2-e,j/m),mix(y+e,top-e,i/n),.014),(i)=>paint(mix(y,top,(i+.5)/n)),F.skin)
  P.sheet(n,m,(i,j)=>at(mix(z+w/2-e,z-w/2+e,j/m),mix(y+e,top-e,i/n),-deep*.8),inner,F.panel)
  const rim=[[...Array(n+1).keys()].map(i=>[z-w/2+e,mix(y+e,top-e,i/n)]),[...Array(m+1).keys()].map(i=>[mix(z-w/2+e,z+w/2-e,i/m),top-e]),[...Array(n+1).keys()].map(i=>[z+w/2-e,mix(top-e,y+e,i/n)]),[...Array(m+1).keys()].map(i=>[mix(z+w/2-e,z-w/2+e,i/m),y+e])]
  for(const r of rim)P.sheet(r.length-1,1,(i,j)=>at(r[i][0],r[i][1],j?-deep*.8:.014),0xaab3b8,F.metal)
  outline(P,H,s,z-w/2+.004,y+.004,z+w/2-.004,top-.004,trim,.014,.02)
  if(window){porthole(P,H,s,z,y+h*.7,.09,.13)}
  patch(P,H,s,[[z-w*.32,y+h*.42],[z-w*.05,y+h*.42],[z-w*.05,y+h*.46],[z-w*.32,y+h*.46]],0x7e8990,F.metal,.024,1,1)
  const lever=at(z+w*.22,y+h*.5,-deep*.8-.03);P.box(lever[0],lever[1],lever[2],.03,.05,.24,0xd6382c,F.panel)
  if(kind==='steps'){const n=5;for(let k=0;k<n;k++){const u=y+h*(k+.75)/(n+.35),p=at(z,u,-deep*.8-.075);P.box(p[0],p[1],z,.15,.035,w*.8,0x59636b,F.metal);P.box(p[0]+.076,p[1],z,.008,.03,w*.8,0xffd98a,F.glow)}for(const e of [-1,1]){const q=[...Array(7).keys()].map(i=>{const v=z+e*w*.43,p=at(v,mix(y+.04,top-.05,i/6),-deep*.8-.16*sin(PI*i/6)**.5);return p});for(let i=0;i<6;i++)P.tube(q[i],q[i+1],.012,0xc9d0d4,F.metal,{n:5,cap:false})}}
 })
 // The frame between the lining and the skin
 P.as({group:G.cabin,mat:2,name:'Door frame'},()=>{const g=.012,f=(v,u,j)=>{const p=at(v,u,j?.004:0);return j?p:[-min(abs(p[0])-.02,wallX?wallX(v,u):X(v,u)-deep-.02),u,v]};for(const q of [[z-w/2-g,1],[z+w/2+g,-1]])P.sheet(8,1,(i,j)=>f(q[0],mix(y-g,top+g,i/8),j),0xc7cdcf,F.panel);for(const u of [y-g,top+g])P.sheet(4,1,(i,j)=>f(mix(z-w/2-g,z+w/2+g,i/4),u,j),u<y?0x3a434a:0xc7cdcf,u<y?F.metal:F.panel)
  P.box(-(sill-deep-.25),y+.004,z,.4,.006,w*.9,0xffc83d,F.paint)})
 if(kind==='slide')P.as({bone:41,group:G.out,name:'Escape slide'},()=>{const W=w*.62,n=16,p=(u,o,lift)=>[-(sill+.02+u*run),mix(y-.06,ground+.12,u)+lift+.16*sin(PI*u)*.0,z+o]
  P.sheet(n,4,(i,j)=>{const k=j/2-1;return p(i/n,k*W,-.07*(1-k*k))},(i)=>i%4?0xe7b83a:0xd9a326,F.cloth);P.sheet(n,4,(i,j)=>{const k=j/2-1;return p(i/n,-k*W,-.12*(1-k*k)-.02)},0xc79425,F.cloth)
  for(const e of [-1,1]){for(let k=0;k<n;k++)P.tube(p(k/n,e*W,.05),p((k+1)/n,e*W,.05),.15,k%4===3?0xcf9c2a:0xf0c549,F.cloth,{n:9,cap:false});P.soft(...p(1,e*W,.03),.36,.3,.3,.12,0xf0c549,F.cloth)}for(const u of [0,.35,.7])P.tube(p(u,-W,-.02),p(u,W,-.02),.12,0xf0c549,F.cloth,{n:9});for(const e of [-1,1])for(let k=0;k<6;k++)P.box(...p(.08+k*.17,e*W*.55,-.03),.05,.01,.05,0xfff2c2,F.glow)
 })
}

// ---- Tail colours
// The rippling Union flag on the British Airways fin, by height and chord.
const flagFin=(s0,s1)=>c=>{const L=s1-s0,w=a=>.045*sin(c*5.2+a),e=[[.13+.1*c+w(0),navy],[.165+.13*c+w(.2),white],[.29+.22*c+w(.5),red],[.33+.25*c+w(.7),white],[.5+.26*c+w(1.1),navy],[.535+.27*c+w(1.3),white],[.66+.22*c+w(1.7),red],[.695+.21*c+w(1.9),white],[1,navy]];let last=0;return e.map(([h,k],i)=>{h=i===e.length-1?1:clamp(max(last,h),0,1);last=h;return [s0+h*L,k,F.skin]})}
const plainFin=c=>(s0,s1)=>()=>[[s1,c,F.skin]]
// The British Airways ribbon by the front door.
const speedmark=(P,H,z,y,k)=>P.as({group:G.skin,mat:1,name:'Ribbon'},()=>{for(const s of [-1,1]){const f=(a,b,n,c)=>P.sheet(n,1,(i,j)=>{const t=i/n,m=y+k*(.16*sin(t*2.6)-.05*t),w=k*.085*sin(PI*min(1,t*1.02+.04))*(1-.35*t);return H.side(s,z+t*k*2.1,m+(j?b:a)*w,.016)},c,F.paint);f(-.1,1,14,red);f(-1,-.18,14,navy)}})

// ---- The airliner pattern: a tube, two wings with pods under them, one fin
function common(P,o){
 const {H,W,fin,stab,t}=o,[ls,rs]=[-1,1].map(s=>wing(W,s,{camber:o.camber??.014}))
 const wingC=t.wingPaint,flap=o.flap,ail=o.aileron,cut=o.cut??.72
 for(const [w,b] of [[ls,2],[rs,3]]){const s=w.side
  P.as({bone:b,group:G.out,name:s<0?'Port wing':'Starboard wing'},()=>{
   skinWing(P,w,w.s0,w.s1,0,cut,wingC,{ns:o.ns??26,nc:9,ends:[0,1]})
   const spans=[flap,ail].filter(Boolean).sort((a,b)=>a[0]-b[0]);let at=w.s0;for(const [a,b2] of [...spans,[w.s1,w.s1]]){if(a>at+.01)skinWing(P,w,at,a-.02,cut,1,wingC,{ns:4,nc:4,ends:[1,1]});at=b2+.02}
   // Spoilers, flap track fairings and walkway lines
   if(o.tracks)for(const x of o.tracks){const ch=w.row(x)[3],q=u=>w.mid(x,u),r=o.track??.2;P.sheet(10,8,(i,j)=>{const t=i/10,a=2*PI*j/8,p=q(mix(.46,1.14,t)),R=r*sin(PI*min(1,t*.96+.03))**.6;return [p[0]+R*.6*cos(a),min(p[1],w.at(x,clamp(mix(.46,1.14,t),0,1),-1)[1])-R*.55+R*.75*sin(a),p[2]]},t.fairing??wingC,F.paint)}
   if(flap)for(let k=0;k<(o.spoilers??5);k++){const a=mix(flap[0]+.4,flap[1]-.4,k/(o.spoilers??5)),b2=mix(flap[0]+.4,flap[1]-.4,(k+.94)/(o.spoilers??5));P.sheet(2,2,(i,j)=>{const p=w.at(mix(a,b2,i/2),mix(cut-.13,cut-.015,j/2),1);return [p[0],p[1]+.012,p[2]]},0xc4cbcf,F.wing);for(const u of [a,b2])P.sheet(1,2,(i,j)=>{const p=w.at(u+(i?.02:0),mix(cut-.13,cut-.015,j/2),1);return [p[0],p[1]+.014,p[2]]},0x6e7880,F.paint)}
   P.sheet(10,1,(i,j)=>{const x=mix(w.s0+.3,w.s1*.9,i/10),p=w.at(x,cut-.17+(j?.006:0),1);return [p[0],p[1]+.013,p[2]]},0x4b555c,F.paint)
   o.winglet?.(w,s)
  })
  const surf=(range,k,name)=>{if(!range)return;const h=hinge(w,range[0],range[1],cut+.02),j=P.joint(h.p,h.axis,k,b,3);P.as({bone:j,group:G.out,name},()=>skinWing(P,w,range[0]+.015,range[1]-.015,cut+.008,1,o.flapPaint??wingC,{ns:7,nc:5,ends:[1,1]}))}
  surf(ail,[0,s<0?.389:-.389,0,0],s<0?'Port aileron':'Starboard aileron');surf(flap,[0,0,0,.5],s<0?'Port flap':'Starboard flap');wingProbes(P,w,b,t.wingR,o.wstep??1.6,o.wfrom??w.s0)
 }
 // Fin and rudder
 const f=wing(fin.rows,1,{up:true}),cr=fin.cut??.7,kn=fin.paint(f.s0,f.s1),r0=fin.rudder?.[0]??f.s0+.35,r1=fin.rudder?.[1]??f.s1-.12
 P.as({bone:1,group:G.out,name:'Fin'},()=>{skinWing(P,f,f.s0,f.s1,0,cr,0,{ns:4,nc:9,knots:kn,ends:[0,fin.cap??1]});skinWing(P,f,f.s0,r0-.02,cr,1,fin.foot??white,{ns:2,nc:4,fin:F.skin,ends:[1,1]});if(r1<f.s1-.05)skinWing(P,f,r1+.02,f.s1,cr,1,fin.top??white,{ns:2,nc:4,fin:F.skin,ends:[1,1]});fin.extra?.(f)})
 {const h=hinge(f,r0,r1,cr+.02),j=P.joint(h.p,h.axis[1]<0?mul(h.axis,-1):h.axis,[0,0,.464,0],1,3);P.as({bone:j,group:G.out,name:'Rudder'},()=>skinWing(P,f,r0,r1,cr+.008,1,0,{ns:4,nc:4,knots:(c,top)=>{const K=kn(c,top);return K.map(([a,...q],i)=>[i===K.length-1?r1:clamp(a,r0,r1),...q])},ends:[1,1]}))}
 // Tailplane, with one elevator each side on a shared hinge
 const st=[-1,1].map(s=>wing(stab.rows,s,{camber:-.006})),ce=stab.cut??.7,h=hinge(st[1],stab.rows[0][0],stab.rows.at(-1)[0]*.95,ce+.02)
 P.as({bone:1,group:G.out,name:'Tailplane'},()=>{for(const w of st)skinWing(P,w,w.s0,w.s1,0,ce,stab.paint??t.wingPaint,{ns:10,nc:8,ends:[0,1]})})
 const ej=P.joint([0,h.p[1],h.p[2]],[1,0,0],[-.43,0,0,0],1,3);P.as({bone:ej,group:G.out,name:'Elevators'},()=>{for(const w of st)skinWing(P,w,w.s0+.05,w.s1-.02,ce+.008,1,stab.paint??t.wingPaint,{ns:8,nc:4,ends:[1,1]})})
 for(const w of st)for(let i=0;i<3;i++)P.probes.push([w.mid(mix(w.s0+.4,w.s1-.3,i/2),.45),t.tailR,1]);for(let i=0;i<5;i++)P.probes.push([f.mid(mix(f.s0+.4,f.s1-.4,i/4),.45),t.tailR,1])
 return {left:ls,right:rs,fin:f}
}
const beacon=(P,H,zs,r=.09)=>P.as({bone:0,group:G.out,mat:4,name:'Beacon'},()=>{for(const [z,a] of zs){const p=H.at(z,a*PI/180,-.01),up=a>0?1:-1;P.turned(p,'z',[[-r*1.6,.01],[-r,r*.8],[0,r],[r,r*.8],[r*1.6,.01]],0xff300e,F.glow,10)}})
const lamp=(P,bone,p,c,r=.07)=>P.as({bone,group:G.out,mat:3},()=>P.turned(p,'z',[[-r*1.5,.005],[-r*.6,r],[r*.8,r],[r*2,.01]],c,F.glow,8))
const antennas=(P,H,zs,c=white)=>{for(const [z,h] of zs){const up=h>0,p=H.at(z,(up?90:-90)*PI/180);P.sheet(1,1,(i,j)=>[.012*(i?1:-1),p[1]+(j?h:-.03*Math.sign(h)),z+(j?.5:0)*abs(h)],c,F.paint);for(const s of [-1,1])P.face([[s*.016,p[1]-.03*Math.sign(h),z-.22*abs(h)*1.5],[s*.016,p[1]-.03*Math.sign(h),z+.5*abs(h)],[s*.006,p[1]+h,z+.75*abs(h)],[s*.006,p[1]+h,z+.35*abs(h)]],c,F.paint)}}
// The belly where wing meets body, a smooth lump.
const fairing=(P,H,z0,z1,w,low,c,{y1=-.35,bone=0}={})=>P.sheet(22,12,(i,j)=>{const t=i/22,z=mix(z0,z1,t),k=smooth(0,.28,t)*smooth(1,.62,t),a=PI+PI*j/12,X=max(.02,mix(H.W(z)*.82,w,k)),yt=mix(H.mid(z)-.25*(H.T(z)-H.mid(z)),y1*(H.T(z)-H.mid(z))+H.mid(z),k),yb=mix(H.B(z)+.06,low,k);return [X*cos(a),yt+(yt-yb)*sin(a)*(1),z]},c,F.skin)
const doorSet=(P,H,list,{c=white,line=0x87929a}={})=>{list.forEach(([z,y,w,h,s0],k)=>{for(const s of s0?[s0]:[-1,1]){if(!k&&s<0)continue;outline(P,H,s,z-w/2,y,z+w/2,y+h,line,.02);porthole(P,H,s,z,y+h*.72,.075,.11);patch(P,H,s,[[z-w*.32,y+h*.42],[z-w*.05,y+h*.42],[z-w*.05,y+h*.46],[z-w*.32,y+h*.46]],0x7e8990,F.metal,.02,1,1)}})}

// ======== The smaller airliner ========
function airbus(){
 const t={slot:2,name:'Airbus A320',kind:'AIRLINER',span:35.8,length:37.6,speed:107,mass:46,budget:29,response:1,taper:.75,cabinEnd:9.15,entry:8.25,wingR:.36,tyre:.56,seatsLoose:6,
  r:2.0,ground:3.42,rate:.77,gearX:3.8,gearZ:1.75,impact:2.94,eye:[-.56,.86,-15.55],cabin:[-.81,-14.4,1.80,.30,1.62,2.16],wingPaint:0xdfe4e7,tailR:.62,belly:0xd9dfe2,
  parts:[[0,0,0],[0,1.9,15.2],[-7.9,-.6,-.4],[7.9,-.6,-.4],[-5.75,-1.62,-5.5],[5.75,-1.62,-5.5]],blurb:'A hundred seats and room to stretch your legs'}
 const P=new Plane(t),H=hull([[-18.79,.02,-.6,-.64],[-18.6,.44,-.2,-1.02],[-18.1,.84,.18,-1.4],[-17.3,1.22,.62,-1.7],[-16.4,1.5,1.28,-1.9],[-15.5,1.71,1.76,-2.0],[-14.3,1.88,2.0,-2.06],[-12.8,1.975,2.07,-2.07],[7.5,1.975,2.07,-2.07],[10,1.93,2.07,-1.92],[13,1.6,2.03,-1.2],[15.5,1.12,1.93,-.28],[17.4,.62,1.74,.55],[18.5,.3,1.52,1.0],[18.8,.13,1.38,1.12]])
 const joints=[[-17.02,90,-16.12,90],[-16.86,47,-15.98,60],[-16.3,17,-15.42,42],[-15.45,13,-15.06,34]]
 P.as({group:G.skin,mat:1,name:'Body'},()=>{
  const swoop=z=>mix(-90,96,smooth(9.6,15.8,z)),b=z=>z<9.6?[[-52,0xe6eaec],[90,white]]:[[min(90,swoop(z)),orange],[90,white]]
  drawHull(P,H,b,{cut:glazed(joints),steps:14,zs:[[-18.79,5],[-18.1,8],[-15.5,8],[-12.8,12],[7.5,3],[9.6,18],[15.8,8],[18.8,0]]})
  const windows=[];for(let z=-12.4;z<8.9;z+=.533)windows.push(z);t.windows=windows
  for(const s of [-1,1]){for(const z of windows)if(!(abs(z+13.4)<.5))porthole(P,H,s,z,.44,.115,.17);for(const z of [-1.9,-1.05])outline(P,H,s,z-.26,-.35,z+.26,.72,0x9aa4aa,.014)}
  doorSet(P,H,[[-13.7,-.86,.82,1.86],[10.4,-.84,.78,1.84]])
  for(const z of [-8.6,5.4])outline(P,H,1,z-.95,-1.5,z+.95,-.42,0x9ba5ab,.02)
  sideText(P,H,'easyJet',-10.9,.86,1.02,orange,{thick:.21,gap:.12,fin:F.paint});sideText(P,H,'G-EZUK',7.0,1.02,.32,0x3b4349,{thick:.14,fin:F.paint})
  P.face([...Array(14).keys()].map(k=>{const a=2*PI*k/14;return H.at(18.8,a)}),0x2a3036,F.metal)
 })
 windscreen(P,H,joints)
 P.as({group:G.out,name:'Fairing'},()=>{fairing(P,H,-7.6,5.6,2.02,-2.42,0xd9dfe2);antennas(P,H,[[-9,.34],[-4,.3],[6,.34],[-7.5,-.3],[7.2,-.28]]);for(const s of [-1,1]){P.tube(H.side(s,-17.4,-.72,-.02),H.side(s,-17.55,-.72,.14),.012,0xc9d1d5,F.metal);P.tube(H.side(s,-17.55,-.72,.14),add(H.side(s,-17.55,-.72,.14),[0,0,-.18]),.009,0xc9d1d5,F.metal)}P.box(0,2.12,-4.6,.5,.12,2.1,white,F.paint)})
 const W=[[1.7,-1.22,-6.0,6.35,.145],[6.4,-.8,-3.55,3.92,.125],[14,-.12,.4,2.35,.112],[16.7,.12,1.8,1.62,.108]]
 const sharklet=(w,s)=>{const f=(i,j,top)=>{const u=i/8,a=u*1.32,R=.62,q=mix(1.62,.55,u**1.2),x=16.7+R*sin(min(a,1.3))+max(0,u-.3)*.62,y=.12+R*(1-cos(min(a,1.3)))+2.2*max(0,u-.22)**1.15,z=1.8+.45*u+1.35*u*u,c=j/8,h=.05*q*sin(PI*c**.7)*(top?1:-1);return [s*(x-h*sin(a)),y+h*cos(a),z+c*q]};for(const top of [0,1]){P.sheet(3,8,(i,j)=>f(i,j,top),t.wingPaint,F.wing);P.sheet(5,8,(i,j)=>f(i+3,j,top),orange,F.paint)}}
 const sw=common(P,{H,W,t,camber:.018,flap:[2.6,11.6],aileron:[12.2,16.2],cut:.73,tracks:[4.6,8.4,11.2],track:.27,winglet:sharklet,spoilers:5,wfrom:2.3,
  fin:{rows:[[1.55,0,10.9,6.6,.11],[2.3,0,12.1,5.5,.105],[8.25,0,16.5,2.05,.095]],paint:plainFin(orange),foot:orange,top:orange,cap:orange,cut:.7,extra:f=>{for(const s of [-1,1])letters(P,(u,v)=>{const y=5.2+v,z=s<0?14.6+u+.62*v:17.55-u+.62*v,r=f.row(y);return [(f.at(y,clamp((z-r[2])/r[3],.02,.98),s)[0])+s*.012,y,z]},'easyJet',.62,white,{thick:.2,gap:.12})}},
  stab:{rows:[[.45,1.05,14.1,3.7,.1],[6.2,1.62,17.35,1.35,.09]],cut:.7}})
 for(const k of [4,5]){const s=k===4?-1:1,o=t.parts[k];engine(P,o,k,{r:1.21,l:4.9,c:white,band:orange});pylon(P,k,o,s<0?sw.left:sw.right,5.75,{r:1.21,l:4.9,w:.34,c:white});for(const z of [-1.2,.9])P.probes.push([add(o,[0,0,z]),1.16,k])}
 gear(P,[0,-1.55,-13.5],{h:3.42,r:.38,w:.22,gap:.5,n:2,door:[.42,.55,1.5],nose:true});for(const s of [-1,1])gear(P,[s*3.8,-.95,1.75],{h:3.42,r:.56,w:.42,gap:.93,n:2,lean:0,parent:s<0?2:3,door:[.62,1.15,.95],doors:[s]})
 lamp(P,2,[-17.05,.35,2.2],0xff3322);lamp(P,3,[17.05,.35,2.2],0x33ff77);lamp(P,0,[0,1.25,18.95],0xffffff,.09);beacon(P,H,[[-2,90],[1,-90]])
 bodyProbes(P,H,1.7);flightDeck(P,H,t.eye,joints,{stick:'side',half:1.36,levers:2,roof:.62,room:{back:-14.4,low:-.81,high:1.35,way:.33}});forward(t,{near:-13.98,wide:.8,tall:1.64,z:-14.82})
 wayOut(P,H,{z:-13.7,w:.86,y:-.81,h:1.84,kind:'slide'})
 const [fl,z0,,,,ce]=t.cabin,z1=t.cabinEnd+.15
 P.as({group:G.cabin,mat:2},()=>{
  lining(P,H,{floor:fl,ceil:ce,z0,z1,windows:t.windows,wy:.44,carpet:0x3a4148,mood:0xffa25c,aisle:.3})
  wallAcross(P,H,fl,ce,z0,0xdfe3e2,{door:.66,skip:1})
  galley(P,H,1,fl,z0+.68,.95);wallAcross(P,H,fl,ce,-12.85,0xe8eae8,{door:.82});wallAcross(P,H,fl,ce,z1,0xdfe3e2);galley(P,H,1,fl,z1-.42,.72);lavatory(P,H,-1,fl,z1-.45,.82);exitSign(P,0,fl+ce-.13,-12.8);exitSign(P,0,fl+ce-.13,z1-.9)
  for(let k=0;k<26;k++){const z=-12.05+k*1.12;if(z>7.9)break;for(const s of [-1,1])for(let i=0;i<3;i++)seat(P,s*(.57+i*.475),fl,z,{w:.415,c:0x3d4247,head:orange,shell:0xd9dddd,trim:0x6b747a,screen:0x3c454c,h:.98})}
 })
 return P
}

// ======== The double-decker ========
// From the main deck up to the crew's own passage behind the cockpit.
function frontStairs(P,H){
 const foot=-27.1,n=14,rise=.2,go=.207,x0=.78,x1=1.78,low=-2.4,top=.4,rail=0x6b4a2e,xc=(x0+x1)/2,yAt=k=>low+rise*k,zAt=k=>foot-go*k
 P.as({name:'Front stairs'},()=>{for(let k=1;k<=n;k++){const y=yAt(k),z=zAt(k-.5);P.box(xc,y-.1,z,x1-x0,.2,go+.004,0x23324f,F.carpet);P.box(xc,y+.003,z+go/2-.02,x1-x0,.008,.022,0xffe2a8,F.glow);P.solid(x0,k<4?low:y-.75,z-go/2,x1,y,z+go/2);if(k%2)for(const x of [x0,x1])P.tube([x,y,z],[x,y+.92,z],.014,0xc9d0d4,F.metal,{n:5})}
  for(const x of [x0,x1]){P.tube([x,yAt(1)+.92,zAt(.5)],[x,yAt(n)+.92,zAt(n-.5)],.028,rail,F.panel);P.sheet(1,1,(i,j)=>[x,j?(i?yAt(n)-.02:yAt(1)-.02):low,i?zAt(n):zAt(0)],0xd9d2c4,F.panel);P.solid(x-.03,low,zAt(n),x+.03,low+1,zAt(5));
   // Rails round the well upstairs, open at the landing
   for(let z=zAt(n)+.05;z<-27.8;z+=.36)P.tube([x+(x<xc?-.05:.05),top,z],[x+(x<xc?-.05:.05),top+.98,z],.014,0xc9d0d4,F.metal,{n:5});P.tube([x+(x<xc?-.05:.05),top+.98,zAt(n)+.05],[x+(x<xc?-.05:.05),top+.98,-27.8],.03,rail,F.panel);P.solid(x+(x<xc?-.09:.01),top-.2,zAt(n),x+(x<xc?-.01:.09),top+1,-27.8)
   P.sheet(1,1,(i,j)=>[x<xc?.74:1.82,j?top:.17,i?zAt(n):-27.8],0xc9c2b2,F.panel)}
  P.sheet(1,1,(i,j)=>[i?1.82:.74,j?top:.17,-27.8],0xc9c2b2,F.panel)})
 lining(P,H,{floor:top,ceil:2.44,z0:-31.0,z1:-27.77,windows:[],wy:1.52,wh:.21,carpet:0x23324f,mood:0xffb069,aisle:.36,inset:.14,bins:false,wall:0xefece4,low:0xd8d2c4,pit:[zAt(n),-27.8,.74,1.82]})
 P.solid(-9,top-.22,-31.0,.74,top,-27.6);P.solid(1.82,top-.22,-31.0,9,top,-27.6);P.solid(.74,top-.22,-31.0,1.82,top,zAt(n));P.solid(-9,2.84,-31.0,9,3.3,-27.7)
 galley(P,H,-1,top,-28.7,1.5);lavatory(P,H,-1,top,-30.2,1.0);exitSign(P,0,top+2.28,-27.95);exitSign(P,.9,low+2.4,-26.9)
 for(const s of [-1,1]){const x=a=>s*(H.side(1,a,1.6,-.14)[0]);if(s>0)P.solid(2.4,top,-31,9,3,-27.7);else P.solid(-9,top,-31,-2.6,3,-27.7)}
}
function doubleDecker(){
 const t={slot:7,name:'Airbus A380',kind:'DOUBLE DECKER',span:79.5,length:72.8,speed:126,mass:263,budget:45,response:.75,taper:.78,cabinEnd:18.64,entry:17.32,wingR:.63,tyre:.72,seatsLoose:10,
  r:4.15,ground:6.336,rate:.515,gearX:6.3,gearZ:3.2,impact:4.85,eye:[-.62,1.5,-32.35],cabin:[-2.4,-29.77,3.15,.55,1.62,2.58],wingPaint:0xdde2e5,tailR:1.25,belly:navy,
  parts:[[0,0,0],[0,3.9,29.5],[-17,-1.2,1.5],[17,-1.2,1.5],[-14.9,-3.25,-9.6],[14.9,-3.25,-9.6]],blurb:'Two full decks, four engines and the biggest wings on the airfield'}
 const P=new Plane(t),H=hull([[-36.38,.03,-1.3,-1.36],[-36.1,.72,-.55,-2.05],[-35.4,1.42,.2,-2.75],[-34.3,2.1,1.12,-3.35],[-32.9,2.76,2.42,-3.8],[-31.2,3.3,3.5,-4.12],[-29,3.7,4.12,-4.3],[-26.5,3.88,4.4,-4.35],[-24,3.9,4.45,-4.35],[14,3.9,4.45,-4.35],[19,3.74,4.43,-3.85],[24,3.12,4.28,-2.45],[29,2.08,3.92,-.6],[33,1.12,3.42,1.1],[35.6,.46,2.98,1.95],[36.4,.16,2.72,2.3]])
 const joints=[[-34.15,90,-33.05,90],[-33.92,52,-32.85,63],[-33.2,22,-32.1,43],[-32.0,13,-31.3,31]]
 P.as({group:G.skin,mat:1,name:'Body'},()=>{
  const line=z=>z<-32?mix(-64,-37,smooth(-36.3,-32,z)):z>16?mix(-37,-90,smooth(16,33,z)):-37
  drawHull(P,H,z=>[[line(z)-.01,navy],[min(90,line(z)+3.2),0xc9d0d4],[90,white]],{cut:glazed(joints),steps:12,zs:[[-36.38,5],[-35.4,10],[-31.2,9],[-24,14],[14,16],[33,8],[36.4,0]]})
  const rows=[-2.4+1.12,.4+1.12],windows=[];for(let z=-27.6;z<18;z+=.8)windows.push(z);t.windows=windows
  const doors=[[-29.2,-2.4],[-15.4,-2.4],[2,-2.4],[18.6,-2.4],[-24.8,.4],[-6,.4],[13.4,.4]]
  for(const s of [-1,1])for(const [r,y] of rows.entries())for(const z of windows)if(!doors.some(d=>abs(d[0]-z)<.75&&abs(d[1]+1.12-y)<.1))porthole(P,H,s,z,y,.14,.2)
  doorSet(P,H,doors.map(([z,y])=>[z,y,1.08,1.98]));for(const z of [-20,9])outline(P,H,1,z-1.6,-4.05,z+1.6,-2.75,0x5d6c86,.026)
  sideText(P,H,'BRITISH AIRWAYS',-26.4,2.52,1.12,navy,{thick:.17,gap:.2});sideText(P,H,'G-XLEB',20.2,1.6,.62,0x2f3942,{thick:.14})
  P.face([...Array(14).keys()].map(k=>H.at(36.4,2*PI*k/14)),0x2a3036,F.metal)
 })
 speedmark(P,H,-28.2,1.72+.3,2.4);windscreen(P,H,joints)
 P.as({group:G.out,name:'Fairing'},()=>{fairing(P,H,-19.5,12,4.15,-5.0,navy,{y1:-.3});antennas(P,H,[[-20,.5],[-9,.42],[6,.5],[-22,-.4],[10,-.42]]);P.box(0,4.52,-1,1,.16,4,white,F.paint)})
 const W=[[3.2,-2.75,-15.6,17.6,.14],[7,-2.3,-13.0,14.0,.13],[14.2,-1.55,-8.2,9.5,.115],[26.1,-.35,-.35,6.7,.105],[38.6,1.0,8.0,3.5,.1]]
 const fence=(w,s)=>{for(const top of [0,1])P.sheet(6,6,(i,j)=>{const u=i/3-1,c=j/6,q=mix(3.2,1.3,abs(u)),h=.045*q*sin(PI*c**.7)*(top?1:-1);return [s*(39.0+.62*abs(u)**1.5*.6+h*.5),1.05+u*1.5,8.6+abs(u)*1.7+c*q]},navy,F.paint);P.sheet(2,6,(i,j)=>{const p=w.at(38.6,j/6,1),q=[s*39.0,1.05,8.6+j/6*3.2];return add(mul(p,1-i/2),mul(q,i/2))},t.wingPaint,F.wing)}
 const sw=common(P,{H,W,t,camber:.018,flap:[4.8,24],aileron:[27.2,37.4],cut:.74,tracks:[6.8,11,17.4,21.4,29,33],track:.5,winglet:fence,spoilers:8,wstep:2.3,wfrom:4.4,ns:36,
  fin:{rows:[[3.3,0,18.6,14.6,.115],[5,0,21.6,12.4,.11],[17.75,0,31.6,4.9,.095]],paint:(a,b)=>flagFin(a,b),foot:navy,top:navy,cap:navy,cut:.7,rudder:[4.4,17.4]},
  stab:{rows:[[.9,2.1,26.6,9.6,.105],[15.2,3.7,34.2,3.3,.095]],cut:.7}})
 for(const k of [4,5]){const s=k===4?-1:1,o=t.parts[k];engine(P,o,k,{r:1.9,l:6.6,c:navy,band:0xc9d0d4});pylon(P,k,o,s<0?sw.left:sw.right,14.9,{r:1.9,l:6.6,w:.55,c:white});for(const z of [-1.7,.2,2])P.probes.push([add(o,[0,0,z]),1.86,k])
  // The outer pod is part of the wing that carries it
  const b=s<0?2:3,q=[26.1*s,-1.65,-2.9];P.as({mat:6},()=>{engine(P,q,b,{r:1.72,l:6.0,c:navy,band:0xc9d0d4,spin:5});for(const e of P.names.slice(-2))e.name=(s<0?'Port':'Starboard')+' outer engine';});pylon(P,b,q,s<0?sw.left:sw.right,26.1,{r:1.72,l:6.0,w:.5,c:white});for(const z of [-2,0,2])P.probes.push([add(q,[0,0,z]),1.95,b])}
 gear(P,[0,-3.6,-27.2],{h:6.336,r:.62,w:.42,gap:.95,n:2,door:[.75,.9,2.4],nose:true})
 for(const s of [-1,1]){gear(P,[s*6.3,-2.5,3.2],{h:6.336,r:.72,w:.5,gap:1.35,n:2,axles:[-.85,.85],parent:0,door:[1.05,1.9,1.9],doors:[s]});const b=P.bones.length-1,was=P.joint;P.joint=()=>b;gear(P,[s*2.6,-2.5,3.2],{h:6.336,r:.72,w:.5,gap:1.5,n:2,axles:[1.6,3.25,4.9],parent:0});P.joint=was}
 lamp(P,2,[-39.1,1.1,8.5],0xff3322,.12);lamp(P,3,[39.1,1.1,8.5],0x33ff77,.12);lamp(P,0,[0,2.5,36.6],0xffffff,.12);beacon(P,H,[[-4,90],[-2,-90]],.14)
 bodyProbes(P,H,3.1,1.07);flightDeck(P,H,t.eye,joints,{stick:'side',half:1.75,levers:4,roof:.92,room:{back:-31.0,low:.4,floor:.4,high:2.84,way:.36}});forward(t,{near:-27.2,wide:9,tall:1.8,z:-31.42,above:.1,also:[.42,-2.6,-30.2,2.3,.4,-26.8]})
 wayOut(P,H,{z:-29.2,w:1.08,y:-2.4,h:1.98,kind:'slide',c:u=>u<-2.25?0xc9d0d4:white,deep:.14})
 P.as({group:G.cabin,mat:2},()=>{
  const z0=-29.77,z1=18.79,ce=2.58,stair=[10,15,.67]
  lining(P,H,{floor:-2.4,ceil:ce,z0,z1,windows:t.windows,wy:-1.28,ww:.15,wh:.21,carpet:0x1d2c49,mood:0x6f9dff,aisle:.52,roofHole:stair,shaft:[-29.77,-27.8,.74,1.82],inset:.14});lining(P,H,{floor:.4,ceil:2.44,z0:z0+2,z1,windows:t.windows,wy:1.52,ww:.15,wh:.21,carpet:0x23324f,mood:0xffb069,aisle:.52,hole:stair,inset:.14,binW:.8,wall:0xefece4,low:0xd8d2c4,binC:0xf4f1ea})
  for(const [fl,h,c,a] of [[-2.4,ce,0xdfe3e2,z0],[.4,2.44,0xe9e3d6,z0+2]]){if(fl<0){wallAcross(P,H,fl,h,a,c,{inset:.14});P.box(0,fl+1,a+.045,.7,1.9,.03,0xb9a98a,F.panel)}else wallAcross(P,H,fl,h,a,c,{door:1.1,inset:.14});wallAcross(P,H,fl,h,z1,c,{inset:.14});for(const z of [-14.6,1.9])wallAcross(P,H,fl,h,z,c,{door:1.24,inset:.14});for(const s of [-1,1]){galley(P,H,s,fl,z1-.6,1.0);if(fl>0)lavatory(P,H,s,fl,a+.7,1.1);if(s<0||fl>0)galley(P,H,s,fl,a+1.85,1.0)}for(const z of [a+2.6,-14.5,2,z1-1.3])exitSign(P,0,fl+h-.16,z)}
  frontStairs(P,H)
  // A bar at the front of the upper deck, before the seats
  P.as({name:'Upper deck bar'},()=>{for(const s of [-1,1]){P.solid(s*1.55,.4,-24.35,s*2.27,1.49,-22.25);P.soft(s*1.9,.4+.52,-23.3,.6,1.04,2,.08,0x5a3a26,F.panel,2);P.box(s*1.9,.4+1.07,-23.3,.74,.05,2.1,0x20242a,F.metal);P.box(s*1.58,.4+.25,-23.3,.02,.03,1.9,0xffb35a,F.glow);for(let k=0;k<4;k++){P.tube([s*1.2,.4,-24+k*.48],[s*1.2,.4+.62,-24+k*.48],.03,0xc4a468,F.metal);P.soft(s*1.2,.4+.68,-24+k*.48,.34,.1,.34,.04,0x7a2433,F.cloth)}for(let k=0;k<9;k++)P.tube([s*2.45,.4+1.1,-24.2+k*.22],[s*2.45,.4+1.36,-24.2+k*.22],.035,[0x3f7d4c,0xc98b34,0x9ed0e6,0x7b1f2b][k%4],F.glass,{n:6})}})
  for(let row=0;row<52;row++){const z=-26.3+row*1.18;if(z>16.9)break;if(abs(z+14.6)<.75||abs(z-1.9)<.75)continue
   for(const s of [-1,1]){for(let j=0;j<4;j++)seat(P,s*(.84+j*.57),-2.4,z,{w:.48,c:j%2?0x1f3560:0x24406f,head:0xd9dfe6,shell:0xcfd5d8,trim:0x44546b})}}
  for(let row=0;row<34;row++){const z=-21.2+row*1.4;if(z>16.6)break;if(abs(z+14.6)<.85||abs(z-1.9)<.85)continue;for(const s of [-1,1])for(let j=0;j<3;j++){if(s>0&&j<2&&z>7.4&&z<18)continue;if(z>9.2&&z<15.9&&s<0&&j<1)continue;seat(P,s*(.95+j*.76),.4,z,{w:.62,c:0x3a2f3c,head:0xb99a63,shell:0x6a5442,trim:0x2c2a2c,screen:0x1d5c8c,h:1.02})}}
  P.as({name:'Stairs'},()=>{for(let k=0;k<16;k++){const h=-2.4+(k+1)*.175,z=10+(k+.5)*.3125;P.box(0,h-.092,z,1.34,.184,.313,0x23324f,F.carpet);P.box(0,h+.002,z-.145,1.34,.01,.022,0xffe2a8,F.glow);for(const s of [-1,1])P.tube([s*.65,h,z],[s*.65,h+.95,z],.016,0xc9d0d4,F.metal,{n:5})}for(const s of [-1,1])P.tube([s*.65,-1.42,10],[s*.65,1.38,15],.03,0x6b4a2e,F.panel);for(const s of [-1,1]){P.box(s*.68,.4+.5,12.5,.03,1,5,0x8fb2c4,F.glass);P.box(s*.68,.4+1.02,12.5,.07,.05,5.1,0x6b4a2e,F.panel)}})
 })
 return P
}

// ======== Concorde ========
function concorde(){
 const t={slot:6,name:'Concorde',kind:'SUPERSONIC',span:25.6,length:61.7,speed:232,mass:108,budget:33,response:.79,taper:.945,cabinEnd:17.42,entry:16.51,wingR:.356,tyre:.6,seatsLoose:7,
  r:1.55,ground:4.5,rate:.75,gearX:3.86,gearZ:6.6,impact:3.19,eye:[-.42,.80,-21.5],cabin:[-.77,-20.3,1.27,.3,1.56,2.0],wingPaint:0xf1f3f4,tailR:.7,belly:0xe3e7e9,
  parts:[[0,0,0],[0,1.5,22],[-5.7,-.95,4],[5.7,-.95,4],[-5.2,-1.92,10],[5.2,-1.92,10]],blurb:'Twice the speed of sound with afterburners on all four engines'}
 const P=new Plane(t),H=hull([[-30.85,.008,-1.0,-1.02],[-29.6,.15,-.72,-1.06],[-27.4,.4,-.36,-1.22],[-25,.72,.02,-1.4],[-23.6,.9,.42,-1.5],[-22.6,1.02,.98,-1.56],[-21.4,1.16,1.42,-1.6],[-19.6,1.32,1.6,-1.65],[-16.5,1.43,1.66,-1.66],[13,1.44,1.66,-1.66],[17,1.42,1.66,-1.52],[21,1.2,1.62,-1.02],[25,.78,1.45,-.2],[28.6,.33,1.12,.46],[30.85,.03,.84,.78]])
 const joints=[[-23.3,90,-21.95,90],[-23.14,52,-21.82,64],[-22.62,24,-21.42,48],[-21.7,14,-21.05,35]]
 P.as({group:G.skin,mat:1,name:'Body'},()=>{
  drawHull(P,H,z=>[[-61,0xe3e7e9],[90,white]],{cut:glazed(joints),steps:13,zs:[[-30.85,8],[-25,8],[-21.4,8],[-16.5,14],[13,6],[17,12],[28.6,5],[30.85,0]]})
  const windows=[];for(let z=-18.6;z<17;z+=.5)windows.push(z);t.windows=windows;for(const s of [-1,1])for(const z of windows)if(abs(z+2.2)>.55)porthole(P,H,s,z,.36,.075,.105)
  doorSet(P,H,[[-19.7,-.8,.72,1.62],[-2.2,-.8,.72,1.62],[18.2,-.76,.72,1.6]]);sideText(P,H,'BRITISH AIRWAYS',-17.6,.68,.56,navy,{thick:.17,gap:.2});sideText(P,H,'G-BOAC',20,.56,.42,0x2f3942,{thick:.14})
  for(const s of [-1,1])patch(P,H,s,[[-25.15,-1.2],[-25.09,-1.2],[-25.09,-.02],[-25.15,-.02]],0x7c878d,F.metal,.008,1,6)
 })
 speedmark(P,H,-19.0,.95,.0001);windscreen(P,H,joints,{surround:0x2c343a})
 P.as({group:G.out,name:'Details'},()=>{P.tube([0,-1.01,-30.8],[0,-1.03,-32.1],.03,0xb8c0c4,F.metal,{r2:.008});antennas(P,H,[[-12,.3],[4,.32],[-10,-.26]]);for(const s of [-1,1])P.sheet(8,1,(i,j)=>{const z=mix(-25.6,-23.4,i/8),p=H.side(s,z,H.mid(z)-.2,-.02);return [p[0]+s*(j?.24*sin(PI*i/8*.5+.6*i/8):0),p[1]-.02*j,z]},white,F.paint)
  P.turned([0,.8,30.4],'z',[[-.4,.12],[.2,.1],[.5,.06],[.7,.005]],0x2a3036,F.metal,12)})
 // The ogee wing: lead [span, front edge, back edge]
 const lead=[[1.0,-17.9,14.6],[1.4,-15.2,14.6],[2.2,-10.6,14.5],[3.2,-6.0,14.4],[4.4,-2.2,14.25],[6,1.2,14.05],[8,4.4,13.8],[10,7.6,13.5],[11.6,10.2,13.25],[12.8,12.2,13.0]]
 const W=lead.map(([x,a,b],i)=>[x,-1.12+.012*x+(i<3?.1*(2.2-x):0),a,b-a,[.028,.028,.03,.032,.034,.036,.038,.04,.045,.06][i]])
 const ws=[-1,1].map(s=>wing(W,s,{camber:.004}))
 for(const [w,b] of [[ws[0],2],[ws[1],3]]){const s=w.side,cutZ=12.35,C=x=>{const r=w.row(x);return clamp((cutZ-r[2])/r[3],.02,.99)}
  // Cut the wing straight across for the elevons, whatever the chord is there
  P.as({bone:b,group:G.out,name:s<0?'Port wing':'Starboard wing'},()=>{for(const top of [1,-1])P.sheet(40,18,(i,j)=>{const x=1+11.8*(1-(1-i/40)**1.25),c=C(x),u=j/18;return w.at(x,c*(u*u*.75+u*.25),top)},t.wingPaint,F.wing);P.sheet(40,1,(i,j)=>{const x=1+11.8*i/40;return w.at(x,C(x),j?1:-1)},0x5b656c,F.metal)
   for(const x of [3.4,5.8,8.2])P.sheet(8,8,(i,j)=>{const a=2*PI*j/8,q=i/8,R=.13*sin(PI*min(1,q*.95+.03))**.6;return [s*x+R*cos(a),w.at(x,.9,-1)[1]-.05+R*sin(a),mix(11.2,14.6,q)]},t.wingPaint,F.paint)})
  for(const [k,[x0,x1]] of [[1.7,3.0],[3.5,12.2]].entries()){}
  for(const [x0,x1] of [[2.6,6.6],[6.75,12.3]]){const h=[s*x0,w.mid(x0,C(x0))[1],cutZ+.03],j=P.joint(h,[1,0,0],[-.354,s<0?.38:-.38,0,.05],b,3);P.as({bone:j,group:G.out,name:(s<0?'Port':'Starboard')+(x0<4?' inner':' outer')+' elevon'},()=>{for(const top of [1,-1])P.sheet(10,4,(i,k)=>{const x=mix(x0+.03,x1-.03,i/10),c=C(x)+.004;return w.at(x,mix(c,1,k/4),top)},t.wingPaint,F.wing);for(const x of [x0+.03,x1-.03])P.sheet(1,4,(i,k)=>w.at(x,mix(C(x),1,k/4),i?1:-1),0x5b656c,F.metal)})}
  P.as({bone:b,group:G.out},()=>{for(const top of [1,-1])P.sheet(2,4,(i,k)=>{const x=mix(1,2.58,i/2);return w.at(x,mix(C(x),1,k/4),top)},t.wingPaint,F.wing)})
  for(let i=0;i<9;i++){const x=mix(2.2,12.3,i/8),r=w.row(x),m=max(2,min(5,round(r[3]/4)));for(let k=0;k<m;k++)P.probes.push([w.mid(x,mix(.1,.9,k/(m-1))),t.wingR,b])}
 }
 // Fin with two rudders moving together
 const f=wing([[1.3,0,13.6,12.2,.035],[2.5,0,16.4,9.3,.04],[7.7,0,22.9,3.1,.045]],1,{up:true}),kn=flagFin(1.3,7.7);P.as({bone:1,group:G.out,name:'Fin'},()=>{skinWing(P,f,1.3,7.7,0,.8,0,{ns:4,nc:10,knots:kn,ends:[0,navy]});skinWing(P,f,1.3,1.75,.8,1,navy,{ns:1,nc:3,fin:F.skin,ends:[1,1]})})
 {const h=hinge(f,1.8,7.6,.81),j=P.joint(h.p,h.axis,[0,0,.39,0],1,3);P.as({bone:j,group:G.out,name:'Rudder'},()=>skinWing(P,f,1.8,7.68,.806,1,0,{ns:4,nc:4,knots:c=>kn(c).map(([a,...q])=>[clamp(a,1.8,7.68),...q]),ends:[1,1]}))}
 for(let i=0;i<6;i++)P.probes.push([f.mid(mix(1.8,7.3,i/5),.45),t.tailR,1])
 // Two engines side by side in each box, with square intakes and round nozzles
 for(const k of [4,5]){const s=k===4?-1:1,o=t.parts[k];P.as({bone:k,group:G.out,name:s<0?'Port engines':'Starboard engines'},()=>{
  const box=(z,w,h,y)=>[[-w,y+h],[w,y+h],[w,y-h],[-w,y-h]].map(([a,b])=>[o[0]+a,o[1]+b,z]),rows=[[4.3,1.62,.62,.12],[5.2,1.66,.74,.02],[8,1.68,.84,-.08],[12,1.66,.86,-.08],[14.4,1.6,.76,-.02],[15.3,1.52,.66,.02]]
  for(let i=0;i<rows.length-1;i++){const a=box(...rows[i]),b=box(...rows[i+1]);for(let q=0;q<4;q++)P.sheet(1,1,(u,v)=>(u?b:a)[(q+v)%4],white,F.pod)}
  for(const e of [-1,1]){const x=o[0]+e*.82;const mouth=q=>[[x-.72*q,o[1]+.12+.56*q,4.3+.55*(1-q)],[x+.72*q,o[1]+.12+.56*q,4.3+.55*(1-q)],[x+.72*q,o[1]+.12-.56*q,4.24],[x-.72*q,o[1]+.12-.56*q,4.24]];P.face(mouth(1).map(p=>add(p,[0,0,1.6])),0x0d1114,F.metal);for(let q=0;q<4;q++)P.sheet(1,1,(u,v)=>add(mouth(1)[(q+v)%4],[0,0,u?1.6:-.02]),0x59636a,F.metal)
   P.box(x,o[1]+.7,4.32,1.5,.05,.1,steel,F.metal);P.turned([x,o[1]-.02,15.1],'z',[[0,.7,0x6d7479,F.hot],[.7,.68],[1.35,.61],[1.7,.55]],0x6d7479,F.hot,24);P.turned([x,o[1]-.02,15.1],'z',[[1.7,.55,0x2a2724,F.hot],[1.1,.54],[.3,.5]],0x2a2724,F.hot,24);P.turned([x,o[1]-.02,15.1],'z',[[.3,.5],[.31,.02]],0x120f0d,F.hot,20)}
  P.box(o[0],o[1]+.1,4.5,.1,1.2,.7,steel,F.metal)})
  for(const e of [-1,1])for(const z of [-4,-1,2,4.6])P.probes.push([[o[0]+e*.8,o[1],o[2]+z],.74,k])}
 gear(P,[0,-1.4,-13.2],{h:4.5,r:.4,w:.26,gap:.55,n:2,door:[.45,.7,1.8],nose:true});for(const s of [-1,1])gear(P,[s*3.86,-1.15,6.6],{h:4.5,r:.6,w:.4,gap:.68,n:2,axles:[-.78,.78],parent:s<0?2:3,door:[.55,1.4,2.2],doors:[-s]})
 lamp(P,2,[-12.75,-.95,12.6],0xff3322);lamp(P,3,[12.75,-.95,12.6],0x33ff77);lamp(P,0,[0,.82,31.1],0xffffff);beacon(P,H,[[2,90],[2,-90]])
 bodyProbes(P,H,1.75);flightDeck(P,H,t.eye,joints,{stick:'yoke',half:.96,levers:4,roof:.60,room:{back:-20.3,low:-.77,high:1.23,way:.30}});forward(t,{near:-20.0,wide:.62,tall:1.56,z:-20.72})
 wayOut(P,H,{z:-19.7,w:.8,y:-.77,h:1.62,kind:'slide',deep:.07})
 const [fl,z0,,,,ce]=t.cabin,z1=t.cabinEnd+.15
 P.as({group:G.cabin,mat:2},()=>{lining(P,H,{floor:fl,ceil:ce,z0,z1,windows:t.windows,wy:.36,ww:.085,wh:.115,carpet:0x2d3a55,mood:0xffd9a0,aisle:.3,inset:.07,binW:.72,wall:0xefeeea,low:0xc9ced4});wallAcross(P,H,fl,ce,z0,0xe2e3df,{inset:.07,door:.6,skip:1})
  // The famous speed readout
  P.box(.63,fl+1.72,z0+.05,.56,.16,.03,0x101418,F.rubber);letters(P,(u,v)=>[.40+u,fl+1.68+v,z0+.07],'2-0',.08,0xffb21f,{fin:F.glow});letters(P,(u,v)=>[.62+u,fl+1.68+v,z0+.07],'MACH',.06,0xffb21f,{fin:F.glow})
  galley(P,H,1,fl,z0+.72,.9,{deep:.55});wallAcross(P,H,fl,ce,-2.2,0xe2e3df,{door:.72,inset:.07});wallAcross(P,H,fl,ce,z1,0xe2e3df,{inset:.07});galley(P,H,1,fl,z1-.45,.75,{deep:.55});lavatory(P,H,-1,fl,z1-.45,.75,{wide:.6});for(const z of [-18.9,-2.1,16.2])exitSign(P,0,fl+ce-.13+(z<-18?-.22:0),z)
  for(let k=0;k<40;k++){const z=-18.4+k*1.14;if(z>15.8)break;if(abs(z+2.2)<.62)continue;for(const s of [-1,1])for(let i=0;i<2;i++)seat(P,s*(.54+i*.46),fl,z,{w:.4,c:0x23355c,head:0xe9e6da,shell:0x9fa9b4,trim:0x55606d,h:.94})}})
 return P
}

// ======== The private jet ========
function privateJet(){
 const gold=0xb08d3e,t={slot:1,name:'Gulfstream',kind:'PRIVATE JET',span:20.4,length:21.2,speed:96,mass:9.6,budget:19,response:1.05,taper:.7,cabinEnd:3.8,entry:3.2,wingR:.295,tyre:.34,seatsLoose:4,
  r:1.2,ground:2.05,rate:1.02,gearX:2.1,gearZ:1.75,impact:1.97,eye:[-.4,.56,-7.62],cabin:[-.78,-6.58,1.05,.27,1.52,1.86],wingPaint:0xe6e9ea,tailR:.42,belly:0x1a2433,
  parts:[[0,0,0],[0,1.2,8.4],[-4.6,-.62,1.2],[4.6,-.62,1.2],[-1.98,.42,5.3],[1.98,.42,5.3]],blurb:'Eight armchairs, a sofa and a very fast climb'}
 const P=new Plane(t),H=hull([[-10.6,.01,-.42,-.44],[-10.45,.16,-.24,-.6],[-9.9,.42,.02,-.82],[-9.1,.68,.32,-.98],[-8.4,.88,.72,-1.07],[-7.6,1.04,1.06,-1.14],[-6.6,1.15,1.2,-1.19],[-5.4,1.2,1.24,-1.2],[3,1.2,1.24,-1.2],[4.6,1.15,1.24,-1.1],[6.4,.95,1.22,-.72],[8.2,.6,1.14,-.16],[9.7,.24,.98,.32],[10.1,.1,.88,.5]])
 const joints=[[-8.86,90,-8.02,90],[-8.7,44,-7.9,57],[-8.12,16,-7.42,38],[-7.2,11,-6.98,31]]
 P.as({group:G.skin,mat:1,name:'Body'},()=>{
  const l=z=>-34+16*smooth(-10,-2,z)*0+46*smooth(2,9.8,z)
  drawHull(P,H,z=>{const a=l(z),k=5*smooth(-10.4,-8,z)+.01;return [[a,0x1a2433],[a+k*.55,gold],[a+k*.55+k*.3,white],[a+k*.55+k*.75,gold],[90,white]]},{cut:glazed(joints),steps:10,zs:[[-10.6,5],[-9.9,8],[-7.6,6],[-5.4,9],[3,14],[9.7,3],[10.1,0]]})
  t.windows=[-4.85,-3.75,-2.65,-1.55,-.45,.65,1.75,2.85];for(const s of [-1,1])for(const z of t.windows)porthole(P,H,s,z,.3,.3,.215,{rim:0xdfe3e4})
  outline(P,H,1,4.0,-.5,4.7,.5,0x8b959b,.016);sideText(P,H,'G-ALBN',5.7,.5,.3,0x1a2433,{thick:.14});for(const s of [-1,1])patch(P,H,s,[[-9.62,-.6],[-9.6,-.6],[-9.6,.1],[-9.62,.1]],0x9ba4a9,F.metal,.008,1,5)
 })
 windscreen(P,H,joints,{surround:0x10151a})
 P.as({group:G.out,name:'Details'},()=>{fairing(P,H,-2.6,4.6,1.18,-1.42,0x1a2433);antennas(P,H,[[-3,.24],[1.5,.24],[-2.8,-.2]]);P.turned([0,.69,10.1],'z',[[-.1,.17],[.12,.14],[.13,.02]],0x2a3036,F.metal,14)})
 const W=[[.95,-.98,-2.1,4.5,.12],[3.4,-.8,-.35,2.75,.11],[9.6,-.32,3.25,1.25,.1]]
 const winglet=(w,s)=>{for(const top of [0,1])P.sheet(8,6,(i,j)=>{const u=i/8,a=min(1.42,u*3),q=mix(1.25,.45,u),c=j/6,h=.045*q*sin(PI*c**.7)*(top?1:-1);return [s*(9.6+.3*sin(a)+.18*u+h*sin(a)*-1),-.32+.3*(1-cos(a))+1.05*max(0,u-.25)*1.2+h*cos(a),3.25+.15*u+.95*u*u+c*q]},i=>i>3?gold:t.wingPaint,F.paint)}
 common(P,{H,W,t,camber:.014,flap:[1.6,6],aileron:[6.3,9.2],cut:.73,tracks:[2.6,4.8],track:.11,winglet,spoilers:3,wstep:1.1,wfrom:1.4,ns:18,
  fin:{rows:[[1.0,0,5.6,3.9,.11],[1.6,0,6.5,3.2,.105],[4.55,0,8.85,2.0,.1]],paint:(a,b)=>c=>[[a+(b-a)*(.18+.3*c),0x1a2433,F.skin],[a+(b-a)*(.24+.3*c),gold,F.skin],[b,white,F.skin]],foot:0x1a2433,top:white,cap:white,cut:.72,rudder:[1.35,4.3],extra:()=>P.turned([0,4.6,9.4],'z',[[-1,.02],[-.6,.13],[.6,.16],[1.5,.1],[2,.01]],white,F.paint,14)},
  stab:{rows:[[.1,4.62,8.9,1.95,.09],[4.1,4.45,10.4,.85,.085]],cut:.7}})
 for(const k of [4,5]){const s=k===4?-1:1,o=t.parts[k];engine(P,o,k,{r:.64,l:3.5,c:white,band:gold,blades:20,core:.55});P.as({bone:k,group:G.out},()=>{for(const top of [-1,1])P.sheet(8,3,(i,j)=>{const q=i/8,x=mix(1.42,.75,j/3);return [s*x,.42+top*.11*sin(PI*min(1,q+.03))+(j/3)*-.05,mix(4.3,6.9,q)]},white,F.pod)});for(const z of [-1,.1,1.1])P.probes.push([add(o,[0,0,z]),.6,k])}
 gear(P,[0,-.9,-7.0],{h:2.05,r:.23,w:.14,gap:.28,n:2,door:[.24,.34,.9],nose:true});for(const s of [-1,1])gear(P,[s*2.1,-.74,1.75],{h:2.05,r:.34,w:.22,gap:.44,n:2,parent:s<0?2:3,door:[.32,.62,.55],doors:[s]})
 lamp(P,2,[-9.8,-.2,3.4],0xff3322,.05);lamp(P,3,[9.8,-.2,3.4],0x33ff77,.05);lamp(P,1,[0,4.62,11.45],0xffffff,.05);beacon(P,H,[[-1,90],[0,-90]],.06)
 bodyProbes(P,H,1.05);flightDeck(P,H,t.eye,joints,{stick:'yoke',half:.86,levers:2,roof:.42,room:{back:-6.58,low:-.78,high:1.08,way:.29}});forward(t,{near:-6.46,wide:.6,tall:1.54,z:-6.86})
 wayOut(P,H,{z:-6.12,w:.82,y:-.78,h:1.66,kind:'steps',deep:.07,inner:0xe7dcc6,c:u=>u<-.72?0x1a2433:u<-.66?gold:white})
 const [fl,z0,,,,ce]=t.cabin,z1=t.cabinEnd+.12,cream=0xe7dcc6,wood=0x5e3a22
 P.as({group:G.cabin,mat:2},()=>{lining(P,H,{floor:fl,ceil:ce,z0,z1,windows:t.windows,wy:.3,ww:.31,wh:.225,carpet:0xb9ab93,low:0xe3d8c3,wall:0xf3eee2,bins:false,aisle:.27,inset:.07,glow:0xffe6ba,edge:0xffdf9e});wallAcross(P,H,fl,ce,z0,wood,{inset:.07,door:.58,skip:1});wallAcross(P,H,fl,ce,-5.45,wood,{inset:.07,door:.68});wallAcross(P,H,fl,ce,z1,wood,{inset:.07})
  galley(P,H,1,fl,-6.05,.95,{deep:.5,h:1.7,c:wood});
  // Four pairs of armchairs over polished tables, then a sofa facing a sideboard and screen
  for(const z of [-4.3,-1.95])for(const s of [-1,1]){for(const turn of [1,-1])seat(P,s*.72,fl,z+turn*.62+.05,{w:.54,c:cream,head:0xf4ecdb,shell:0xd9ccb2,trim:wood,arm:wood,turn,screen:0x1b2226,h:.98});P.as({name:'Table'},()=>{P.soft(s*.76,fl+.68,z,.54,.035,.52,.015,wood,F.panel);P.tube([s*.82,fl,z],[s*.82,fl+.67,z],.04,gold,F.metal);P.tube([s*.68,fl+.7,z-.1],[s*.68,fl+.8,z-.1],.028,0xcfe4ec,F.glass);P.box(s*.8,fl+.705,z+.1,.2,.012,.14,0xf4f4f0,F.paint)})}
  P.solid(-1.2,fl,.2,-.46,fl+.46,2.5);P.solid(-1.2,fl,.2,-.92,fl+.94,2.5);P.solid(.6,fl,.25,1.2,fl+.75,2.45);for(const z of [-4.3,-1.95])for(const s of [-1,1])P.solid(s*.5,fl+.6,z-.26,s*1.03,fl+.7,z+.26)
  P.as({name:'Sofa'},()=>{P.soft(-.76,fl+.3,1.35,.6,.34,2.3,.08,cream,F.cloth,2);P.soft(-1.0,fl+.66,1.35,.17,.56,2.3,.07,cream,F.cloth,2);for(const z of [.2,2.5])P.soft(-.76,fl+.45,z,.6,.42,.16,.06,cream,F.cloth);for(const [z,c] of [[.45,0x1a2433],[2.2,gold]])P.soft(-.86,fl+.6,z,.14,.32,.32,.06,c,F.cloth)})
  P.as({name:'Sideboard'},()=>{P.soft(.82,fl+.36,1.35,.42,.72,2.2,.03,wood,F.panel,2);P.box(.8,fl+.735,1.35,.46,.025,2.26,0x2a2622,F.metal);for(let k=0;k<3;k++)P.box(.605,fl+.4,.65+k*.7,.012,.03,.18,gold,F.metal);P.box(.98,fl+1.22,1.35,.03,.52,.95,0x0b0f12,F.rubber);P.box(.963,fl+1.22,1.35,.006,.46,.87,0x215f8e,F.screen);for(let k=0;k<4;k++)P.tube([.82,fl+.75,2.0+k*.1],[.82,fl+.98-.03*(k%2),2.0+k*.1],.03,[0x9c6a22,0xd7e6ea,0x3b6b45,0x7b1f2b][k],F.glass,{n:7})})
  lavatory(P,H,1,fl,3.2,.95,{wide:.62,h:1.75,c:wood});for(const z of [-5.35,3.85])exitSign(P,0,fl+ce-.12,z)})
 return P
}

// ======== The F-35 ========
function lightning(){
 const skin=0x757e85,light=0x868f95,darkG=0x59626a,t={slot:5,name:'F-35 Lightning',kind:'STEALTH FIGHTER',span:10.7,length:15.7,speed:172,mass:13.2,budget:20,response:1.3,taper:.74,cabinEnd:.95,entry:.3,wingR:.22,tyre:.36,seatsLoose:0,
  r:1.05,ground:1.95,rate:1.55,gearX:1.75,gearZ:1.5,impact:1.9,eye:[0,1.12,-3.72],cabin:[-.78,-2.68,.98,.28,1.5,1.8],wingPaint:skin,tailR:.3,belly:skin,oneSeat:1,
  parts:[[0,0,0],[0,.7,5.6],[-3,.05,1.4],[3,.05,1.4],[-1.35,-.12,-1.2],[1.35,-.12,-1.2]],blurb:'Missiles, a cannon, an afterburner and a crew cabin behind the seat'}
 const P=new Plane(t),H=hull([[-7.85,.01,-.1,-.12,2],[-7.5,.16,.05,-.26,2],[-6.6,.38,.24,-.45,2],[-5.6,.58,.42,-.6,2.1],[-4.6,.78,.56,-.7,2.3],[-3.6,1.0,.68,-.8,2.7],[-2.4,1.28,.78,-.9,3],[-1,1.42,.86,-.98,3.2],[1.5,1.46,.86,-1.0,3.2],[3.6,1.38,.78,-.9,3],[5.2,1.08,.66,-.72,2.6],[6.3,.76,.6,-.58,2]])
 const C=hull([[-5.35,.02,.5,.42],[-5.0,.27,.82,.4],[-4.4,.44,1.18,.42],[-3.7,.52,1.42,.46],[-3.0,.52,1.44,.5],[-2.2,.56,1.36,.55],[-1.2,.55,1.28,.6],[.2,.5,1.17,.62],[1.2,.38,1.03,.64],[2.6,.14,.86,.68]])
 P.as({group:G.skin,mat:1,name:'Body'},()=>{drawHull(P,H,z=>z<-6.6?[[90,darkG]]:[[90,skin]],{cut:(z,a)=>z>-4.75&&z<-2.72&&a>20&&abs(H.at(z,a*PI/180)[0])<C.W(z)*.92,steps:14,zs:[[-7.85,6],[-6.6,16],[-1,8],[1.5,14],[6.3,0]],fin:F.skin})
  // Panel seams in the pale edge tape of a stealth skin
  for(const s of [-1,1]){for(const z of [-6.6,-5.2,-2.4,-.6,1.4,3.2,4.8])for(const [a,b] of [[8,80],[-80,-14]]){const n=12;P.sheet(n,1,(i,j)=>{const q=i/n,zig=.13*(1-abs(2*((q*3)%1)-1)),k=mix(a,b,q)*PI/180;return H.at(z+zig+(j?.035:0),s>0?k:PI-k,.006)},light,F.paint)}ribbon(P,H,s,[...Array(24).keys()].map(i=>{const z=mix(-6.6,5.8,i/23);return [z,-1.5,1.5]}),light,{off:.007})}
  sideText(P,H,'ROYAL AIR FORCE',2.4,.12,.2,darkG,{thick:.16,off:.012})
  for(const s of [-1,1]){const at=(r,a)=>H.side(s,-4.75+r*cos(a),-.06+r*sin(a),.012);for(const [r0,r1,c] of [[0,.1,0xa35b5f],[.1,.2,0x5d6f8d]])P.sheet(20,1,(i,j)=>at(j?r1:r0,2*PI*i/20),c,F.paint)}
  // The gun fairing on the port shoulder and the targeting window under the nose
  P.sheet(10,6,(i,j)=>{const u=i/10,a=PI*j/6,R=.17*sin(PI*min(1,u*.9+.08))**.6,p=H.at(mix(-1.2,2.4,u),PI-.95);return [p[0]+R*cos(a+.6),p[1]+R*sin(a)*.8,p[2]]},skin,F.skin);P.turned([-1.03,.86,-1.25],'z',[[0,.06],[-.12,.05],[-.13,.03],[.1,.03]],0x1a1f24,F.metal,10)
  for(let k=0;k<4;k++)pane(P,H,k<2?-1:1,[[-6.25+.0,-90+(k%2)*22],[-6.0,-90+(k%2)*22],[-5.55,-90+(k%2+1)*24],[-5.95,-90+(k%2+1)*22]],0x3b4a35,F.glass,.02,2,2)
 })
 P.as({group:G.skin,mat:1,name:'Canopy'},()=>{P.as({mat:7},()=>drawHull(P,C,z=>[[0,null],[90,0x4a4227,F.glass]],{steps:14,zs:[[-5.35,10],[-3.7,9],[-2.6,0]]}));drawHull(P,C,z=>[[0,skin,F.skin],[90,null]],{steps:14,zs:[[-5.35,10],[-3.7,9],[-2.6,0]]});drawHull(P,C,z=>[[90,skin]],{steps:14,zs:[[-2.6,16],[2.6,0]]});for(const s of [-1,1]){ribbon(P,C,s,[...Array(24).keys()].map(i=>[mix(-5.3,-2.6,i/23),0,7]),darkG,{off:.012});ribbon(P,C,s,[[-2.64,0,90],[-2.56,0,90]].map(r=>r),darkG,{off:.012,n:12})}ribbon(P,C,1,[[-4.36,0,90],[-4.28,0,90]],0x33391f,{off:.01,n:12});ribbon(P,C,-1,[[-4.36,0,90],[-4.28,0,90]],0x33391f,{off:.01,n:12})})
 // Intakes: a bump and a raked mouth each side, then trunks blending to the body
 for(const k of [4,5]){const s=k===4?-1:1;P.as({bone:k,group:G.out,name:s<0?'Port intake':'Starboard intake'},()=>{
  const ring=(z,x0,x1,y0,y1,e)=>[...Array(17).keys()].map(i=>{const a=2*PI*i/16,c=cos(a),d=sin(a),q=2/e;return [s*(mix(x0,x1,.5)+(x1-x0)/2*Math.sign(c)*abs(c)**q),mix(y0,y1,.5)+(y1-y0)/2*Math.sign(d)*abs(d)**q,z+.42*(d<0?1:-.0)*abs(d)*.7]}),rows=[ring(-1.6,.98,1.66,-.76,.5,3.4),ring(-1.15,.95,1.75,-.84,.56,3.2),ring(-.4,.9,1.84,-.92,.6,3),ring(.8,.8,1.78,-.92,.58,3),ring(2.6,.7,1.5,-.8,.5,3)]
  P.sheet(4,16,(i,j)=>rows[i][j],skin,F.skin);const mouth=ring(-1.57,1.02,1.61,-.71,.45,3.4),deep=ring(-.3,1.05,1.45,-.55,.3,3);P.sheet(1,16,(i,j)=>i?deep[j]:mouth[j],0x4a5258,F.metal);P.sheet(1,16,(i,j)=>i?mouth[j]:rows[0][j],light,F.metal);P.face(deep.slice(0,16),0x07090b,F.metal)
  P.sheet(10,6,(i,j)=>{const u=i/10,a=PI*(j/6-.5),R=.2*sin(PI*min(1,u*.95+.03));return [s*(1.0+R*cos(a)*.9),-.1+R*1.9*sin(a),mix(-1.72,-.7,u)]},skin,F.skin)});for(const z of [-.1,.7,1.7])P.probes.push([[s*1.38,-.12,-1.2+z],.5,k])}
 const W=[[1.35,.12,-1.3,5.5,.05],[2.2,.1,-.7,4.45,.048],[5.35,.02,1.55,1.42,.045]]
 for(const [k,s] of [[2,-1],[3,1]]){const w=wing(W,s,{camber:.004});P.as({bone:k,group:G.out,name:s<0?'Port wing':'Starboard wing'},()=>{skinWing(P,w,1.35,5.35,0,.76,skin,{ns:14,nc:9,ends:[0,1]});skinWing(P,w,1.35,1.75,.76,1,skin,{ns:2,nc:3,ends:[1,1]});skinWing(P,w,5.0,5.35,.76,1,skin,{ns:1,nc:3,ends:[1,1]})
   for(const top of [1,-1]){for(const c of [.12,.745])P.sheet(12,1,(i,j)=>{const x=mix(1.6,5.3,i/12),p=w.at(x,c+(j?.03/w.row(x)[3]:0),top);return [p[0],p[1]+top*.006,p[2]]},light,F.paint);P.sheet(1,8,(i,j)=>{const p=w.at(5.18+(i?.03:0),j/8*.98+.01,top);return [p[0],p[1]+top*.006,p[2]]},light,F.paint)}
   for(const [r0,r1,c] of [[0,.16,0xa35b5f],[.16,.33,0x5d6f8d]])P.sheet(20,1,(i,j)=>{const a=2*PI*i/20,r=j?r1:r0,x=4.0+r*cos(a),R=w.row(x),p=w.at(x,(1.9+r*sin(a)-R[2])/R[3],s<0?1:-1);return [p[0],p[1]+(s<0?.008:-.008),p[2]]},c,F.paint)
   P.sheet(5,1,(i,j)=>{const p=w.at(3.3,mix(.14,.72,i/5),-1);return [p[0],p[1]-(j?.24:0),p[2]+(j?-.12:0)]},skin,F.skin);for(const e of [-1,1])P.sheet(5,1,(i,j)=>{const p=w.at(3.3,mix(.14,.72,i/5),-1);return [p[0]+e*.045,p[1]-(j?.24:0),p[2]+(j?-.12:0)]},skin,F.skin)
   // A small one on the wing tip rail
   P.box(s*5.4,.02,2.3,.07,.06,1.7,darkG,F.paint);missile(P,[s*5.49,.02,.9],2.7,.075,.2)})
  {const h=hinge(w,1.8,4.95,.77),j=P.joint(h.p,h.axis,[-.05,s<0?.36:-.36,0,.4],k,3);P.as({bone:j,group:G.out,name:s<0?'Port flaperon':'Starboard flaperon'},()=>skinWing(P,w,1.78,4.97,.766,1,skin,{ns:6,nc:4,ends:[1,1]}))}
  wingProbes(P,w,k,.22,.72,1.5)
  // The missile that is fired, on a joint of its own so that it can go
  const j=P.joint([s*3.3,-.35,1],[0,0,1],[0,0,0,0],k,4);P.as({bone:j,group:G.out,name:s<0?'Port missile':'Starboard missile'},()=>missile(P,[s*3.3,-.4,-.75],3.7,.1,.3))}
 // Two leaning fins, tailplanes that turn whole, and the nozzle
 const lean=.42,fin=[[.55,3.2,3.0],[1.2,3.7,2.55],[2.55,5.25,1.3]],ft=fin.at(-1)
 const fat=(s,y,c,top)=>{let i=y>fin[1][0]?1:0;const a=fin[i],b=fin[i+1],u=(y-a[0])/(b[0]-a[0]),z=mix(a[1],b[1],u),ch=mix(a[2],b[2],u),h=.05*ch*sin(PI*min(.999,max(.001,c))**.72)*.5*top;return [s*(1.0+(y-.55)*lean+h),y-h*lean*.5,z+c*ch]}
 const fj=[];for(const s of [-1,1]){P.as({bone:1,group:G.out,name:s<0?'Port fin':'Starboard fin'},()=>{for(const top of [-1,1]){P.sheet(8,8,(i,j)=>fat(s,mix(.55,2.55,i/8),j/8*.7,top),skin,F.skin);P.sheet(1,8,(i,j)=>add(fat(s,2.42+(i?.03:0),j/8*.7,top),[top*s*.0+top*.006,0,0]),light,F.paint)}P.sheet(1,8,(i,j)=>fat(s,2.55,j/8*.7,i?1:-1),light,F.metal);for(const [k,c] of [[0,0x8d5054],[1,0xb9c0c4],[2,0x4d5f7d]])P.sheet(1,1,(i,j)=>add(fat(s,1.5+(j?.22:0),.24+(k+i)*.07,s),[s*.01,0,0]),c,F.paint)})
  const p=fat(s,.7,.71,0),q=fat(s,2.4,.71,0),j=P.joint(p,sub(q,p),[0,0,.42,0],1,3);P.as({bone:j,group:G.out,name:s<0?'Port rudder':'Starboard rudder'},()=>{for(const top of [-1,1])P.sheet(5,4,(i,k)=>fat(s,mix(.72,2.4,i/5),mix(.715,1,k/4),top),skin,F.skin)});for(const y of [.9,1.6,2.3])P.probes.push([fat(s,y,.5,0),t.tailR,1])}
 {const j=P.joint([0,.02,6.6],[1,0,0],[-.4,0,0,0],1,3);P.as({bone:j,group:G.out,name:'Tailplanes'},()=>{for(const s of [-1,1]){const w=wing([[1.1,.05,4.9,3.0,.045],[3.45,.0,6.45,1.25,.04]],s,{camber:0});skinWing(P,w,1.1,3.45,0,1,skin,{ns:6,nc:8,ends:[1,1]});for(const top of [-1,1])P.sheet(6,1,(i,k)=>{const x=mix(1.2,3.4,i/6),q=w.at(x,.1+(k?.03/w.row(x)[3]:0),top);return add(q,[0,top*.006,0])},light,F.paint);for(const x of [1.6,2.5,3.2])P.probes.push([w.mid(x,.5),.24,1])}})}
 P.as({bone:1,group:G.out,name:'Nozzle'},()=>{P.turned([0,0,6.2],'z',[[0,.68,darkG,F.pod],[.25,.67]],darkG,F.pod,30);for(let k=0;k<15;k++){const a=2*PI*k/15,b=2*PI*(k+.94)/15;P.sheet(2,3,(i,j)=>{const q=i/2,A=mix(a,b,j/3),r=mix(.67,.5,q),l=mix(.24,j===1||j===2?1.42:1.28,q);return [r*cos(A),r*sin(A),6.2+l]},k%2?0x6f675d:0x7b7267,F.hot)}P.turned([0,0,6.2],'z',[[1.28,.485],[.5,.6],[.1,.6]],0x3a332d,F.hot,24);P.turned([0,0,6.2],'z',[[.1,.6],[.11,.24]],0x15110e,F.hot,24);P.turned([0,0,6.2],'z',[[.11,.24],[.3,.16],[.55,.01]],0x4a423a,F.hot,16);for(let k=0;k<10;k++){const a=2*PI*k/10;P.box(.41*cos(a),.41*sin(a),6.38,.05,.05,.03,0x7a3a1c,F.hot)}})
 gear(P,[0,-.62,-4.3],{h:1.95,r:.27,w:.17,gap:.2,n:1,door:[.2,.42,1.1],nose:true});for(const s of [-1,1])gear(P,[s*1.75,-.55,1.5],{h:1.95,r:.38,w:.26,gap:.1,n:1,parent:0,door:[.26,.7,1.2],doors:[s]})
 lamp(P,2,[-5.42,.08,1.75],0xff3322,.035);lamp(P,3,[5.42,.08,1.75],0x33ff77,.035);beacon(P,H,[[2.4,90]],.05)
 bodyProbes(P,H,.95);for(const z of [-4,-2.9])P.probes.push([[0,.85,z],.5,0]);P.probes.push([[0,0,6.9],.62,1])
 flightDeck(P,H,t.eye,null,{stick:'none',half:.56,levers:1,roof:.4,room:{back:-2.7}});forward(t,{near:-2.28,wide:.4,tall:1.4,z:-2.98})
 P.as({group:G.deck,mat:2,name:'Fighter cockpit'},()=>{const e=t.eye,face=e[2]-.955
  P.sheet(24,1,(i,j)=>{const a=(12+156*i/24)*PI/180,p=C.at(-4.32+(j?.09:0),a,-.03);return p},0x2a3128,F.panel);for(const s of [-1,1]){P.sheet(12,1,(i,j)=>{const z=mix(-4.6,-2.2,i/12),p=C.at(z,(s>0?1:-1)*.12+(s>0?0:PI),-.02);return [p[0]*(j?.86:1),p[1]-(j?.07:0),z]},0x2d343a,F.panel);P.sheet(10,3,(i,j)=>{const z=mix(-4.66,-2.1,i/10);return [s*(j?H.W(z)*.96:C.W(z)*.98),[C.mid(z)+.02,H.mid(z)+.25,H.mid(z)-.1,e[1]-1.2][j],z]},0x59626a,F.skin);const q=[s*.41,e[1]-.52,face+.62];P.soft(q[0],q[1]-.08,q[2],.17,.12,.5,.03,deckGrey,F.panel,2);if(s>0){P.tube(q,add(q,[0,.12,0]),.02,0x15191c,F.rubber);P.soft(q[0],q[1]+.15,q[2],.05,.08,.06,.02,0x15191c,F.rubber);P.box(q[0],q[1]+.2,q[2]-.01,.016,.012,.016,0xd6382c,F.panel)}else P.soft(q[0],q[1]+.03,q[2]-.05,.07,.1,.15,.025,0x15191c,F.rubber)}
  P.sheet(6,4,(i,j)=>{const z=mix(-7,-5.25,i/6),a=(35+110*j/4)*PI/180;return H.at(z,a,.0)},skin,F.skin)})
 // A small crew cabin behind the seat, up under the spine, with its own steps
 const fl=-.78,z0=-2.68,z1=1.07,grey=0x8a939a,pale=0xb9c0c3
 const wall=(v,u)=>{const k=min(H.W(v),1.36)/1.36,P=[[-.78,.86],[-.5,1.12],[0,1.2],[.3,1.12],[.55,.9],[.7,.6],[.78,.47],[1.0,.36],[1.04,0]];let i=0;while(i<P.length-2&&u>P[i+1][0])i++;return k*mix(P[i][1],P[i+1][1],clamp((u-P[i][0])/(P[i+1][0]-P[i][0]),0,1))}
 wayOut(P,H,{z:-2.14,w:.8,y:fl,h:1.34,kind:'steps',c:skin,trim:light,inner:pale,window:false,deep:.1,wallX:wall})
 P.as({group:G.cabin,mat:2},()=>{P.as({name:'Cabin lining'},()=>{const U=[-.78,-.5,0,.3,.55,.7,.78,1.0,1.04]
   for(const s of [-1,1])for(let k=0;k<U.length-1;k++)P.sheet(10,1,(i,j)=>{const v=mix(z0,z1,i/10),u=U[k+j];return [s*wall(v,u),u-(u>.9?.05*smooth(-.4,1.07,v):0),v]},k<2?grey:k<7?pale:0xd6dadb,F.panel)
   P.sheet(8,2,(i,j)=>[(j-1)*wall(mix(z0,z1,i/8),fl),fl,mix(z0,z1,i/8)],0x2c3338,F.carpet);P.sheet(8,2,(i,j)=>[(j-1)*wall(mix(z0,z1,i/8),fl),fl-.1,mix(z0,z1,i/8)],0x4d555b,F.metal)
   for(let z=z0+.35;z<z1;z+=.62)for(const s of [-1,1])if(!(s<0&&z>-2.6&&z<-1.7)){const n=8;for(let i=0;i<n;i++){const a=mix(fl,.72,i/n),b=mix(fl,.72,(i+1)/n);P.tube([s*(wall(z,a)-.012),a,z],[s*(wall(z,b)-.012),b,z],.028,0x6d767d,F.metal,{n:6,cap:false})}}
   for(const s of [-1,1]){P.sheet(8,1,(i,j)=>{const v=mix(z0+.1,z1-.1,i/8);return [s*(wall(v,.64)-.02-j*.03),.62+j*.02,v]},0xffe6bd,F.glow);P.tube([s*.4,.86,z0+.2],[s*.4,.8,z1-.2],.018,0xffc83d,F.metal,{n:6});for(let z=z0+.2;z<z1-.1;z+=.5)P.box(s*.3,fl+.005,z,.03,.008,.22,0x7fd4ff,F.glow)}
   P.tube([.62,.66,z0+.05],[.62,.62,z1-.05],.03,0xb06a3a,F.metal,{n:7});P.tube([.7,.6,z0+.05],[.7,.56,z1-.05],.022,0x394147,F.rubber,{n:6})})
  // The way through to the seat, and the instruments at the back
  P.as({name:'Bulkheads'},()=>{for(const [z,d] of [[z0,1],[z1,-1]]){const U=[-.78,-.5,0,.3,.55,.7,.78,1.0];for(const s of [-1,1])for(let k=0;k<U.length-1;k++)P.sheet(1,1,(i,j)=>[s*(i?wall(z,U[k+j]):(d>0?.3:0)),U[k+j],z+d*.01],0x747d84,F.panel)}
   P.box(.36,.0,z0+.05,.09,1.3,.05,0x5b646a,F.metal);P.box(-.36,.0,z0+.05,.09,1.3,.05,0x5b646a,F.metal);for(const [y,z] of [[-.545,-2.34],[-.31,-2.51]]){P.box(0,(y-.78)/2,(z0+z)/2-.01,.58,y+.78,z-z0+.02,0x4d555b,F.metal);P.box(0,y+.003,z-.02,.58,.008,.03,0xffc83d,F.glow);P.solid(-.3,-.78,z0-.05,.3,y,z)}P.sheet(1,1,(i,j)=>[i?.3:-.3,j?-.08:-.32,z0+.005],0x4d555b,F.metal);P.solid(-1.4,-.78,z0-.05,-.3,1.5,z0+.03);P.solid(.3,-.78,z0-.05,1.4,1.5,z0+.03);P.tube([-.27,.93,z0+.06],[.27,.93,z0+.06],.045,0x4c5a3a,F.cloth,{n:8});for(const s of [-1,1])P.solid(s*.5,-.08,-4.7,s*1.6,1.9,z0);P.solid(-1,1.36,-4.7,1,1.9,z0);P.solid(-1.4,1.02,z0-.02,1.4,1.5,z1)
   P.box(0,-.2,z1-.14,1.3,1.1,.24,0x4a535a,F.panel);for(const [x,y,w,h,c] of [[-.36,.1,.5,.34,0x123b2a],[.3,.1,.56,.34,0x10314f],[-.36,-.3,.5,.26,0x3a2712],[.3,-.3,.56,.26,0x14181c]]){P.box(x,y,z1-.27,w+.04,h+.04,.02,0x111518,F.rubber);P.box(x,y,z1-.283,w,h,.006,c,F.screen);for(let k=0;k<5;k++)P.box(x-w*.18+.03*(k%3),y+h*.32-k*h*.16,z1-.288,w*(.5-.06*(k%3)),.012,.002,[0x6ff0a8,0x7fd4ff,0xffc46a,0xff7a66][(k+round(x*9)&3)],F.glow)}
   for(let k=0;k<12;k++)P.box(-.55+k*.1,-.52,z1-.27,.05,.04,.03,k%4?0x2a3238:0xff9a3c,k%4?F.panel:F.glow);P.box(0,-.62,z1-.34,1.24,.04,.34,0x6d767d,F.metal)})
  seat(P,.68,fl,-1.72,{w:.44,c:0x3c4a3a,head:0x55654f,shell:0x6d767d,trim:0x2e353a,h:.86});seat(P,.68,fl,-.72,{w:.44,c:0x3c4a3a,head:0x55654f,shell:0x6d767d,trim:0x2e353a,h:.86});seat(P,-.68,fl,-.72,{w:.44,c:0x3c4a3a,head:0x55654f,shell:0x6d767d,trim:0x2e353a,h:.86})
  // Parachutes, helmets, a first aid box and strapped crates
  P.as({name:'Kit'},()=>{for(const s of [-1,1]){P.soft(s*.74,fl+.24,.22,.42,.46,.62,.03,s<0?0x4c5a3a:0x59626a,F.panel,2);for(const e of [-.2,.2])P.box(s*.74,fl+.24,.22+e,.44,.48,.035,0x20262b,F.rubber);P.box(s*.526,fl+.3,.22,.01,.1,.2,0xe7e3d2,F.paint)}
   for(let k=0;k<2;k++){const z=.06+k*.32;P.soft(-.78,fl+.62,z,.3,.27,.24,.07,0x394a31,F.cloth);P.box(-.62,fl+.62,z,.012,.2,.05,0xd9832e,F.cloth)}
   for(let k=0;k<2;k++){const o=[.76,fl+.6,.06+k*.32];P.turned(o,'z',[[-.13,.02],[-.11,.08],[-.05,.125],[.04,.13],[.1,.1],[.13,.03]],0xd4d8d6,F.paint,14);P.box(o[0]-.1,o[1]-.01,o[2]-.02,.06,.09,.15,0x1c2126,F.glass)}
   P.soft(-1.02,.12,.2,.1,.28,.34,.02,0xf2f3f0,F.panel);P.box(-.965,.12,.2,.012,.16,.05,0xd21f2b,F.paint);P.box(-.965,.12,.2,.012,.05,.16,0xd21f2b,F.paint);P.tube([1.0,-.05,-1.25],[1.0,.3,-1.25],.055,0xc8202c,F.paint,{n:10});P.box(1.0,.34,-1.25,.05,.06,.05,0x20262b,F.metal)
   for(let k=0;k<3;k++)P.tube([-.95,.5,-.5+k*.2],[-.93,.22,-.5+k*.2],.012,0xffc83d,F.cloth,{n:5})})
 })
 return P
}
// A guided missile lying along the plane, nose at p, with its own fins.
function missile(P,p,l,r,span){P.turned(p,'z',[[0,.004,0x2b3035,F.glass],[l*.03,r*.6],[l*.07,r*.95],[l*.09,r,0xdfe3e2,F.paint],[l*.2,r],[l*.2,r*1.02,0xe0b13a,F.paint],[l*.225,r*1.02],[l*.225,r,0xdfe3e2,F.paint],[l*.97,r],[l*.97,r*.82,0x33383c,F.metal],[l,r*.7],[l*.96,r*.3]],0xdfe3e2,F.paint,16);for(const [z,w,d] of [[.36,.62,.17],[.86,1,.13]])for(let k=0;k<4;k++){const a=PI/4+k*PI/2,q=(u,v)=>add(p,[cos(a)*(r+u*span*w*.6),sin(a)*(r+u*span*w*.6),l*z+v]);for(const e of [-.006,.006])P.face([q(0,0),q(1,l*d*.55),q(1,l*d),q(0,l*d)].map(b=>add(b,[-sin(a)*e,cos(a)*e,0])),0xaab1b4,F.paint)}}

export const makers=[privateJet,airbus,lightning,concorde,doubleDecker]
export const planeNames={1:'Gulfstream',2:'Airbus A320',5:'F-35 Lightning',6:'Concorde',7:'Airbus A380'}
// The file the engine reads: for each of its eight places a plane or nothing.
export function packPlanes(list=makers.map(f=>f())){
 const out=[],u=(...a)=>out.push(Buffer.from(Uint32Array.from(a).buffer)),fl=(...a)=>out.push(Buffer.from(Float32Array.from(a).buffer)),word=(s,n)=>{const b=Buffer.alloc(n);b.write(s,0,n-1,'latin1');out.push(b)},where=[]
 u(0x384e4c50,8);for(let slot=0;slot<8;slot++){const P=list.find(p=>p.t.slot===slot);u(P?1:0);if(!P)continue
  const t=P.t,nv=P.v.length/3,L=P.lists,ni=L.reduce((a,l)=>a+l.length,0),w=P.w??[2,3].map(b=>P.bones[b])
  if(P.probes.length>200)throw Error(t.name+' has '+P.probes.length+' contact points')
  // Where the middle of the wing runs, for bending it
  const mids=P.probes.filter(p=>p[2]===3).map(p=>p[0]).sort((a,b)=>a[0]-b[0]),by=new Map();for(const m of mids){const k=m[0].toFixed(2);by.set(k,[...(by.get(k)??[]),m[2]])}const pts=[...by].map(([x,z])=>[+x,(min(...z)+max(...z))/2]),mx=pts.reduce((a,p)=>a+p[0],0)/pts.length,mz=pts.reduce((a,p)=>a+p[1],0)/pts.length,rake=pts.reduce((a,p)=>a+(p[0]-mx)*(p[1]-mz),0)/pts.reduce((a,p)=>a+(p[0]-mx)**2,0)
  word(t.name,24);word(t.kind,24);word(t.blurb,96);fl(t.span,t.length,t.speed,t.mass,t.response,t.taper,t.cabinEnd,t.entry,t.wingR,mz-rake*mx,rake,t.tyre,...t.cabin);u(t.budget,t.seatsLoose,t.wingPaint,t.oneSeat??0);fl(...(t.door??[0,0,0,0,0,0,0,0]))
  u(nv,ni,P.bones.length,P.probes.length);fl(t.r,t.ground,t.rate,t.gearX,t.gearZ,t.impact,...t.eye);u(...L.map(l=>l.length))
  for(const b of P.bones){fl(...b.p,...b.axis,...b.k);u(b.parent,b.role)}
  for(const [p,r,k] of P.probes){fl(...p,r);u(k)}
  const at=out.reduce((a,b)=>a+b.length,0),v=Buffer.alloc(nv*32),f=new Float32Array(v.buffer,v.byteOffset,nv*8),q=new Uint32Array(v.buffer,v.byteOffset,nv*8)
  for(let i=0;i<nv;i++){for(let k=0;k<3;k++){f[i*8+k]=P.v[i*3+k];f[i*8+3+k]=P.n[i*3+k]}q[i*8+6]=P.c[i];q[i*8+7]=P.tag[i]}out.push(v);for(const l of L)out.push(Buffer.from(Uint32Array.from(l).buffer))
  const seats=P.names.filter(n=>n.name==='Passenger seat'),size=seats[0]?.count??0;if(seats.some(s=>s.count!==size))throw Error('Seats of '+t.name+' differ');if(seats.length>640)throw Error('Too many seats in '+t.name)
  u(L[3].length,size,seats.length,...seats.map(s=>s.start));u(P.solids.length);for(const q of P.solids)fl(...q);fl(...(t.forward??Array(12).fill(0)));u(...(t.seatCut??[0,0]));where.push({slot,name:t.name,at,nv,ni,tris:ni/3,bones:P.bones.length,probes:P.probes.length,seats:seats.length,names:P.names})}
 return {data:Buffer.concat(out),where}
}
