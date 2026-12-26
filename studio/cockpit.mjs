// The flight deck of every aircraft: panel, screens, seats, windows' frames and
// the wall behind it with its open door. planes.mjs puts it in place.
import {F,G,clamp,mix,smooth,add,sub,mul,norm} from './planekit.mjs'
import {PIC,picture,facing,extinguisher,tone} from './cabins.mjs'
const {sin,cos,PI,abs,min,max,sqrt,round,floor}=Math
export const deckGrey=0x4a5560,deckDark=0x20262c
// Where the cabin ends and the way to the cockpit begins: from there on people
// walk among the solid things listed with P.solid. near is the place along the
// plane, wide half its width, above the lowest it reaches; also is one more box.
// Somebody who gets up from the controls stands at z.
export function forward(t,{near,wide,tall,z,above=-9,also=[0,0,0,0,0,0]}){t.forward=[near,wide,above,tall,z,t.deckFloor,...also]}
// What a pilot sees: the glareshield, screens, levers, seats and the window posts.
// room says how it joins the cabin: back is the wall between them, low the cabin
// floor, high its ceiling and way half the width of the doorway, which stands open.
export function flightDeck(P,H,e,joints,{stick='yoke',half=1.1,levers=2,seats=true,roof=.62,room}={}){
 P.as({group:G.deck,mat:2,name:'Flight deck'},()=>{
  const face=e[2]-.955,top=e[1]-.285,back=room.back;if(joints)half=min(half,...[-.17,-.05,.1].map(k=>abs(H.side(1,face+k,top-.02,-.05)[0])));const fl=P.t.deckFloor=room.floor??e[1]-1.2,X=e[0]
  // Glareshield, with a lip over the screens
  const within=(x,y,z)=>{if(!joints)return [x,y,z];const v=min(y,H.T(z)-.1);return [(x<0?-1:1)*min(abs(x),max(.05,abs(H.side(1,z,min(v+.04,H.T(z)-.03),-.09)[0]))),v,z]}
  P.sheet(16,5,(i,j)=>{const u=i/8-1,x=u*half,b=.05*(1-u*u);return within(x,top+b-.012*j*(j<5?1:3),face+.11-j*.12-.16*u*u)},0x15191d,F.cloth)
  P.sheet(16,1,(i,j)=>{const u=i/8-1;return [u*half,top+.05*(1-u*u)-(j?.05:0),face+.112-.16*u*u]},0x101316,F.rubber)
  P.sheet(16,3,(i,j)=>{const u=i/8-1;return [u*half,top-.02-j*.27,face-.012-.16*u*u*(j?1:1)+(j>1?(j-1)*.09:0)]},deckGrey,F.panel)
  // A screen in its frame, leaning the way the panel leans there
  const panelAt=(x,y)=>face-.012-.16*(x/half)**2+max(0,(top-.02-y)/.27-1)*.09
  const screen=(x,y,w,h,kind)=>{const z=v=>max(panelAt(x-w/2,v),panelAt(x+w/2,v))+.012,a=z(y-h/2),b=z(y+h/2),g=.016,P0=(u,v,o)=>[x+u*(w/2+g),y+v*(h/2+g),(v<0?a:b)+o];P.face([P0(-1,-1,0),P0(1,-1,0),P0(1,1,0),P0(-1,1,0)],0x0c0f12,F.rubber);for(const [q,r] of [[[-1,-1],[1,-1]],[[1,-1],[1,1]],[[1,1],[-1,1]],[[-1,1],[-1,-1]]])P.face([P0(...q,0),P0(...r,0),P0(...r,-.03),P0(...q,-.03)],0x2a3238,F.panel)
   picture(P,[[x-w/2,y-h/2,a+.003],[x+w/2,y-h/2,a+.003],[x+w/2,y+h/2,b+.003],[x-w/2,y+h/2,b+.003]],kind);for(const u of [-1,1])for(const v of [-1,1])P.tube([x+u*(w/2+g*.5),y+v*(h/2+g*.5),(v<0?a:b)-.002],[x+u*(w/2+g*.5),y+v*(h/2+g*.5),(v<0?a:b)+.004],.004,0xaab3b8,F.metal,{n:5})}
  const wide=X?min(.235,(half-abs(X)-.02)*.98):.25;for(const x of X?[X,-X]:[X]){screen(x-wide/2-.012,top-.16,wide,.2,PIC.flight);screen(x+wide/2+.012,top-.16,wide,.2,PIC.route)}
  const free=X?abs(X)-wide-.04:0;if(X){screen(0,top-.16,min(.24,free*2),.2,PIC.engines);screen(0,top-.4,min(.26,free*2),.17,PIC.systems);if(half>1.25)for(const s of [-1,1])screen(s*(abs(X)+wide+.17),top-.16,.2,.2,s<0?PIC.menu:PIC.map)}else{screen(-.145,top-.4,.24,.15,PIC.engines);screen(.145,top-.4,.24,.15,PIC.systems)}
  // Standby instruments, a clock and the wheel lever between the pilots
  if(X&&free>.2){for(const s of [-1,1]){const x=s*(abs(X)-wide-.012-.0),z=panelAt(x,top-.33);P.tube([x,top-.35,z],[x,top-.35,z+.014],.042,0x15191d,F.rubber,{n:12});P.tube([x,top-.35,z+.014],[x,top-.35,z+.016],.034,0xdfe3e1,F.panel,{n:12});P.tube([x,top-.35,z+.019],[x+.012*s,top-.33,z+.019],.003,0xc8302a,F.panel,{n:4})}}
  // Below: air vents, a row of guarded switches and a chart held by a clip in front of each seat
  for(const x of X?[X,-X]:[]){const y=top-.385,z=panelAt(x,y)+.004,q=facing(P,{x,z,d:1});q.box(0,y+.075,.004,wide*1.9,.012,.006,0x2a3238,F.panel);for(const s of [-1,1]){q.box(s*wide*.72,y+.02,.006,.12,.06,.01,0x59636a,F.vents)}for(let k=0;k<5;k++){const u=(k-2)*.036;q.box(u,y+.028,.006,.026,.036,.008,0x15191d,F.rubber);q.tube([u,y+.028,.01],[u,y+.036,.03],.004,0xdfe3e1,F.metal,{n:5})}q.pic(0,y-.02,.012,.17,.03,PIC.control)}
  // The strip in the middle of the shield that flies by itself, and the two big warning lights
  {const z=face+.115,w=min(half*1.15,1.05),y=top+.045;P.soft(0,y,z-.045,w,.085,.1,.014,0x232a30,F.panel,0);const q=facing(P,{z:z+.0055,d:1});q.pic(0,y+.014,.001,w-.12,.036,PIC.radio);const n=max(5,round(w/.09));for(let k=0;k<n;k++){const u=mix(-w/2+.05,w/2-.05,k/(n-1));P.tube([u,y-.022,z+.004],[u,y-.022,z+.024],.0105,0x59636b,F.metal,{n:8});P.box(u,y-.013,z+.025,.003,.008,.002,0xf2f2ee,F.panel)}
   for(const x of X?[X,-X]:[-.42*half,.42*half])for(const [u,c] of [[-.024,0xff3b1f],[.024,0xffb02e]]){const v=min(.93,abs(x+u)/half),zz=z-.16*v*v;if(abs(x)<w/2+.05&&X)continue;P.soft(x+u,top+.028+.05*(1-v*v),zz-.01,.042,.026,.02,.005,0x15191d,F.rubber,0);P.box(x+u,top+.028+.05*(1-v*v),zz+.0012,.034,.018,.002,tone(c,.4),F.panel)}}
  // Between the seats, or beside a single one: throttles, flap and brake levers, radios
  const px=X?0:.47,pw=X?.3:.2;P.soft(px,e[1]-.79,face+.62,pw,.34,.95,.05,deckGrey,F.panel,2);P.box(px,e[1]-.612,face+.62,pw-.03,.012,.9,deckDark,F.panel)
  for(let k=0;k<levers;k++){const x=px+(k-(levers-1)/2)*min(.06,pw/(levers+1)),b=[x,e[1]-.61,face+.45],t=[x,e[1]-.45,face+.36];P.tube(b,t,.007,0xaeb6bb,F.metal,{n:6});P.soft(t[0],t[1],t[2],min(.05,pw/(levers+1.2)),.035,.045,.012,k%2?0xf0f0ea:0xdfe3e4,F.panel)}
  for(const [dx,dz,c] of [[-.09,.72,0xf2f2ee],[.09,.72,0xd6382c],[.09,.36,0xe9e2c8]])if(pw>.25||dx>0){const x=px+dx*pw/.3;P.tube([x,e[1]-.61,face+dz],[x,e[1]-.53,face+dz-.03],.006,0x9aa3a8,F.metal,{n:5});P.box(x,e[1]-.525,face+dz-.032,.04,.022,.03,c,F.panel)}
  {const y=e[1]-.6035,a=face+.78,b=face+1.07;for(let r=0;r<3;r++){const z0=mix(a,b,r/3)+.004,z1=mix(a,b,(r+1)/3)-.004;picture(P,[[px-pw*.44,y,z1],[px+pw*.44,y,z1],[px+pw*.44,y,z0],[px-pw*.44,y,z0]],r===1?PIC.control:PIC.radio);for(const s of [-1,1])P.tube([px+s*pw*.38,y,(z0+z1)/2+.018],[px+s*pw*.38,y+.018,(z0+z1)/2+.018],.009,0x20262b,F.rubber,{n:7})}}
  // Controls in front of each seat
  for(const x of X&&seats?[X,-X]:[X]){if(stick==='yoke'){const y=e[1]-.6,z=face+.32;P.tube([x,y-.35,z-.1],[x,y,z],.026,0x20262b,F.panel,{n:8});P.tube([x,y,z-.05],[x,y,z+.02],.05,0x20262b,F.panel);P.box(x,y+.03,z+.01,.2,.05,.04,0x262d33,F.panel);for(const s of [-1,1]){P.tube([x+s*.1,y+.03,z+.01],[x+s*.165,y+.1,z+.02],.02,0x262d33,F.rubber);P.tube([x+s*.165,y+.1,z+.02],[x+s*.17,y+.19,z+.035],.018,0x262d33,F.rubber);P.box(x+s*.168,y+.2,z+.035,.022,.02,.02,s<0?0xd6382c:0xe8e8e8,F.panel)}}
   else{const s=x<0?-1:1,q=[x+s*.42,e[1]-.62,face+.52];P.soft(q[0],q[1]-.1,q[2],.16,.16,.42,.04,deckGrey,F.panel,2);P.tube(q,add(q,[0,.13,-.02]),.02,0x15191c,F.rubber);P.soft(q[0],q[1]+.16,q[2]-.02,.045,.07,.055,.018,0x15191c,F.rubber);P.box(q[0],q[1]+.2,q[2]-.03,.014,.01,.014,0xd6382c,F.panel)}
   for(const s of [-1,1])P.box(x+s*.13,e[1]-1.02,face+.12,.1,.12,.025,0x858f95,F.metal)}
  if(seats)for(const x of X?[X,-X]:[X]){const z=e[2]+.1,c=0x2f3942,k=fl+.03;for(const s of [-1,1]){P.box(x+s*.15,fl+.012,z+.05,.03,.024,.7,0x8d979d,F.metal);P.soft(x+s*.205,e[1]-.73,z-.02,.07,.11,.47,.03,tone(c,.82),F.leather,2);P.soft(x+s*.19,e[1]-.4,z+.235,.075,.58,.1,.034,tone(c,.82),F.leather,1)}
   P.soft(x,(e[1]-.84+k)/2,z+.03,.3,e[1]-.84-k,.34,.03,0x5a656d,F.gear,1);P.box(x,e[1]-.845,z+.02,.42,.02,.46,0x7c878d,F.metal);P.soft(x,e[1]-.785,z-.02,.36,.12,.48,.045,c,F.leather,0);P.soft(x,e[1]-.42,z+.275,.34,.66,.12,.045,c,F.leather,0,-.1);P.soft(x,e[1]-.6,z+.225,.3,.16,.05,.022,tone(c,1.2),F.leather,0,-.1)
   P.soft(x,e[1]+.06,z+.345,.25,.19,.09,.035,tone(c,1.25),F.leather,0,-.08);for(const s of [-1,1])P.tube([x+s*.07,e[1]-.12,z+.335],[x+s*.07,e[1]-.01,z+.345],.008,0xb7c0c4,F.metal,{n:5,cap:false});P.soft(x,e[1]-.4,z+.345,.36,.66,.03,.012,0x20262b,F.panel,1);P.soft(x,e[1]-.62,z+.37,.3,.22,.03,.01,0x2f3942,F.cloth,0);facing(P,{x,z:z+.386,d:1}).pic(0,e[1]-.55,0,.2,.12,PIC.safety)
   P.solid(x-.24,fl,z-.2,x+.24,e[1]-.7,z+.3);P.solid(x-.22,fl,z+.2,x+.22,e[1]+.12,z+.36);for(const s of [-1,1]){P.soft(x+s*.262,e[1]-.55,z+.03,.05,.045,.34,.016,0x1d2327,F.leather,2);P.tube([x+s*.262,e[1]-.56,z+.2],[x+s*.235,e[1]-.6,z+.3],.014,0x8d979d,F.metal,{n:6});P.box(x+s*.09,e[1]-.34,z+.205,.045,.5,.008,0xb93a2c,F.cloth);P.box(x+s*.11,e[1]-.722,z-.02,.17,.008,.045,0xb93a2c,F.cloth)}P.tube([x,e[1]-.6,z+.185],[x,e[1]-.6,z+.2],.034,0xc3cacd,F.metal,{n:8})}
  // Floor and side consoles
  const broad=max(half,H.W(back))+.06,cons=joints?back-.62:back;P.sheet(2,8,(i,j)=>{const z=mix(face-.4,back,j/8);return [(i-1)*(joints?min(broad,abs(H.side(1,z,clamp(fl,H.B(z)+.03,H.T(z)-.03),-.03)[0])):broad),fl,z]},0x2b3238,F.carpet);P.solid(-broad,fl-.16,face-.4,broad,fl,back)
  for(const s of [-1,1]){const x=s*(half-.12);P.soft(x,e[1]-.75,(face+cons)/2+.05,.3,.22,cons-face-.1,.05,deckGrey,F.panel,2);P.box(x+s*.02,(e[1]-.86+fl)/2,(face+cons)/2+.05,.2,e[1]-.86-fl,cons-face-.16,0x3c464f,F.panel);for(let k=0;k<6;k++)P.box(x-s*.06,e[1]-.636,face+.35+k*.16,.05,.012,.05,k%3?0x2d353c:0x3a90c8,k%3?F.panel:F.glow);P.solid(min(x-.15,x+.15),fl,face,max(x-.15,x+.15),e[1]-.64,cons+.05)}
  P.solid(-broad,fl,face-.8,broad,top+.04,face+.1);P.solid(px-pw/2,fl,face+.1,px+pw/2,e[1]-.6,face+1.1)
  if(!joints)return
  // The lining, cut out for the windows, and the posts between them
  const ceilAt=z=>mix(e[1]+roof,min(room.high,H.T(back)-.09),smooth(e[2]+.4,e[2]+.75,z))
  const N=joints.length,at=(k,t,s,off)=>{const j=joints[k];return H.at(mix(j[0],j[2],t),(s>0?mix(j[1],j[3],t):180-mix(j[1],j[3],t))*PI/180,off)}
  const sill=(s,z)=>{const a=joints.map((_,k)=>at(k,-.04,s,-.03));if(z<=a[0][2])return a[0][1];for(let k=0;k<N-1;k++)if(z<=a[k+1][2])return mix(a[k][1],a[k+1][1],(z-a[k][2])/max(.001,a[k+1][2]-a[k][2]));return a[N-1][1]}
  const wallAt=(s,z,y)=>[s*max(half+.02,y>H.mid(z)?abs(H.side(s,z,y,-.08)[0]):H.W(z)-.08),y,z]
  for(const s of [-1,1]){
   for(let k=0;k<N;k++){const w=k?.045:.05;P.sheet(6,2,(i,j)=>{const t=i/6*1.16-.08,p=at(k,t,s,-.035),q=k?sub(at(min(N-1,k+1),t,s,-.035),at(k-1,t,s,-.035)):[s,0,0],d=norm(q);return add(add(p,mul(d,(j-1)*w*(k?1:.5)+(k?0:s*w*.0))),[0,j===1?-.03:0,j===1?.035:0])},0x5b6670,F.panel)}
   for(let k=0;k<N-1;k++){P.sheet(4,3,(i,j)=>{const u=i/4,a=at(k,-.04,s,-.03),b=at(k+1,-.04,s,-.03),p=[0,1,2].map(n=>mix(a[n],b[n],u)),t=j/3,y=mix(p[1],min(p[1],top)-.1,t),z=min(p[2],face-.02);return j?[s*min(abs(p[0]),abs(H.side(s,z,min(y,H.T(z)-.05),-.09)[0])),y,z]:p},0x56616b,F.panel)
    // Behind the panel the side wall runs from the sill down to the floor
    {const a=at(k,-.04,s,-.03),b=at(k+1,-.04,s,-.03),from=clamp((face-.2-a[2])/(b[2]-a[2]),0,1);if(from<.98)P.sheet(8,7,(i,j)=>{const u=mix(from,1,i/8),q=[0,1,2].map(n=>mix(a[n],b[n],u));const w=j?wallAt(s,q[2],mix(q[1],fl,(j-1)/6)):q,near=smooth(face+.34,face+.06,q[2]);return [s*max(abs(w[0]),(half+.012)*near),w[1],w[2]]},0x56616b,F.panel)};P.sheet(4,3,(i,j)=>{const u=i/4,a=at(k,1.04,s,-.03),b=at(k+1,1.04,s,-.03),p=[0,1,2].map(n=>mix(a[n],b[n],u)),t=j/3;return [mix(p[0],p[0]*.55,t),mix(p[1],e[1]+roof,t),mix(p[2],max(p[2],e[2]-.35)+.15,t)]},0x6b7680,F.panel)}
   P.sheet(4,14,(i,j)=>{const a=at(N-1,1.08,s,-.03),b=at(N-1,-.06,s,-.03),y=j<4?mix(a[1],b[1],j/3):mix(b[1],fl,(j-3)/5),z0=j<4?mix(a[2],b[2],j/3):b[2]
    if(j<9){const z=mix(z0-.01,back,i/4);return j<4?H.side(s,z,y,-.035):wallAt(s,z,y)}return [s*max(half,H.W(back))*1.02,fl,back]},0x65707a,F.panel)
   // Above the last window the lining follows the hull up and over to the middle
   P.sheet(8,10,(i,j)=>{const a=at(N-1,1.08,s,-.03),z=mix(a[2]-.01,back,i/8),cy=ceilAt(z),y=mix(min(a[1],cy)-(j?0:.05),cy,min(1,j/5)),side=H.side(s,z,min(y,H.T(z)-.02),-.045);return j<=5?[side[0],y,z]:[mix(side[0],0,(j-5)/5),cy,z]},0x6b7680,F.panel)
   // From the end of the panel out to the wall, no higher than the sill of the window beside it
   P.sheet(3,3,(i,j)=>{const z=face-.175+(j>1?.11:0),y=[top+.01,top-.3,top-.56,fl][j],v=j?y:mix(y,min(y,sill(s,z)+.0),i/3),edge=abs(H.side(s,z,v,-.08)[0]),x=mix(min(half*.985,edge-.005),edge,i/3);return [s*x,v,z]},0x4a5560,F.panel)
   P.sheet(4,3,(i,j)=>{const z=mix(face-.17,face-.42,j/3),v=min(H.T(z)-.1,mix(top+.008,min(top+.008,sill(s,z)-.02),i/4)),edge=abs(H.side(s,z,v+.03,-.09)[0]),x=mix(min(half*.985,edge-.01),edge,i/4);return [s*x,v,z]},0x15191d,F.cloth)}
  // The overhead panel, and the ceiling from there back to the last window
  {const z1=at(N-1,1.08,1,-.03)[2];P.sheet(6,2,(i,j)=>{const z=mix(e[2]-.3,max(z1,e[2]+.4),i/6);return [(j-1)*max(half*.78,z>z1-.05?abs(H.side(1,z,ceilAt(z)-.02,-.045)[0]):0),ceilAt(z)+.012,z]},0x6b7680,F.panel)}
  P.box(0,e[1]+roof-.012,e[2]+.06,.62,.03,.62,deckDark,F.panel)
  {const y=e[1]+roof-.0275,a=e[2]-.23,b=e[2]+.35;for(const s of [-1,0,1])picture(P,[[s*.2-.094,y,a],[s*.2+.094,y,a],[s*.2+.094,y,b],[s*.2-.094,y,b]],PIC.overhead)
   for(let r=0;r<6;r++)for(let k=0;k<9;k++)if((r*5+k*3)%4){const x=-.262+k*.0655,z=e[2]-.18+r*.094,on=(r+k*2)%3;P.tube([x,y,z],[x,y-.006,z],.0085,0x8d979d,F.metal,{n:6});P.tube([x,y-.004,z],[x,y-.026,z+(on?.008:-.008)],.0035,0xe1e5e6,F.metal,{n:5,r2:.005})}}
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
