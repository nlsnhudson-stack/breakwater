// Trains, built like every other vehicle so they can be cut up and wrecked.
// Six carriages: a cab car and a coach for the main line, the Underground and
// the Metro. The engine keeps the last six numbers after the player's own vehicles for
// them, and runs them along the lines of a map (native/map_rail.inc).
import {bench,ink,coats as C} from './shaper.mjs'
const {DARK,SEAM,GLASS,LAMP,RED,CHROME,STEEL,WHITE}=ink,sides=[-1,1],at=(zone,s)=>zone+(s>0?1:0)
export const carriages=['Train cab car','Train coach','Underground cab car','Underground car','Metro cab car','Metro car']
// l half the length, w half the width, floor and roof above the rail, doors at ±door.
export const trainKinds={
 main:{l:8.7,w:1.38,floor:1.12,roof:3.78,door:4.6,gap:1.5,bogie:6.1,wheel:.44,skirt:.62,lower:'#1c3350',band:'#e8e6dd',stripe:'#d8512f',door2:'#d8512f',nose:'#f0c419',cloth:'#34507a',trim:'#cfd3d4'},
 tube:{l:8,w:1.31,floor:.78,roof:2.95,door:3.9,gap:1.6,bogie:5.5,wheel:.39,skirt:.44,lower:'#1f3f8f',band:'#eceae3',stripe:'#1f3f8f',door2:'#cf2b2b',nose:'#cf2b2b',cloth:'#29447f',trim:'#d9dcda'},
 metro:{l:8.4,w:1.36,floor:.78,roof:3.2,door:3.9,gap:1.6,bogie:5.8,wheel:.41,skirt:.42,lower:'#f3c011',band:'#f1efe8',stripe:'#1d1f22',door2:'#1d1f22',nose:'#f3c011',cloth:'#3a3f46',trim:'#e4e2da',spots:['#f3c011','#8d949b'],sign:'METRO'}}
export function carriage(kind,cab){
 const t=trainKinds[kind],B=bench(),tube=kind!=='main',{l,w,floor,roof,door,gap}=t,sill=floor+(tube?.78:.84),head=roof-(tube?.62:.72),nose=cab?(tube?.55:1.15):0,front=l-nose
 // How wide the body is at a height: straight sides that round into the roof.
 const half=y=>{const from=head+.12;if(tube&&y<floor+.5)return w-.05*(floor+.5-y);if(y<=from)return w;const u=Math.min(1,(y-from)/(roof-from));return w*Math.pow(Math.max(0,1-Math.pow(u,2.3)),.55)}
 const doorway=x=>sides.some(e=>Math.abs(x-e*door)<gap/2)
 // Bays along the side: windows, pillars and doors.
 const cuts=[-l+.1];for(const e of sides){cuts.push(e*door-gap/2,e*door+gap/2)}cuts.push(front-.05);cuts.sort((a,b)=>a-b)
 for(const e of sides){
  const wall=(x0,x1,y0,y1,color,coat=C.plain,zone=1,out=0,thick=.07)=>{if(x1-x0<.01)return;const y=(y0+y1)/2;B.box(zone,[(x0+x1)/2,y,e*(half(y)-thick/2+out)],[x1-x0,y1-y0,thick],color,coat)}
  for(let i=0;i<cuts.length-1;i++){const a=cuts[i],b=cuts[i+1];if(doorway((a+b)/2))continue
   wall(a,b,t.skirt,floor+.02,DARK);wall(a,b,floor+.02,sill-.12,t.lower);wall(a,b,sill-.12,sill-.06,t.stripe);wall(a,b,sill-.06,sill,t.band)
   wall(a,b,head,head+.14,t.band)
   const n=Math.max(1,Math.round((b-a)/1.55)),p=.17;for(let k=0;k<n;k++){const x0=a+(b-a)*k/n,x1=a+(b-a)*(k+1)/n;wall(x0,x0+p/2,sill,head,DARK);wall(x1-p/2,x1,sill,head,DARK)
    wall(x0+p/2,x1-p/2,sill,head,GLASS,C.glass,at(12,e),-.012,.03);wall(x0+p/2,x1-p/2,sill,sill+.04,SEAM,C.plain,1,.004,.05);wall(x0+p/2,x1-p/2,head-.05,head,SEAM,C.plain,1,.004,.05);if(!tube)wall(x0+p/2,x1-p/2,head-.30,head-.27,SEAM,C.plain,1,.002,.045)}
   // Ribs and vents break up the panels.
   for(let x=a+.35;x<b-.2;x+=.7)wall(x-.008,x+.008,floor+.1,sill-.16,SEAM,C.plain,1,.003,.05)
  }
  for(const d of sides){const x=d*door,z=at(d>0?4:2,e);for(const s of sides){const c=x+s*gap/4,g=gap/2-.02
    const leaf=(x0,x1,y0,y1,color,coat=C.plain,out=0,thick=.05)=>{const y=(y0+y1)/2;B.box(z,[(x0+x1)/2,y,e*(half(y)-.05+out)],[x1-x0,y1-y0,thick],color,coat)}
    leaf(c-g/2,c+g/2,floor+.01,sill,t.door2);leaf(c-g/2,c-g/2+.1,sill,head,t.door2);leaf(c+g/2-.1,c+g/2,sill,head,t.door2);leaf(c-g/2,c+g/2,head,head+.1,t.door2);leaf(c-g/2+.1,c+g/2-.1,sill,head,GLASS,C.glass,-.005,.025);leaf(c-g/2+.02,c+g/2-.02,floor+.05,floor+.12,CHROME,C.metal,.01)
    leaf(x+s*.01,x+s*.03,floor+.05,head,SEAM,C.plain,.012)}
   wall(x-gap/2,x+gap/2,t.skirt,floor,DARK);wall(x-gap/2,x+gap/2,floor-.03,floor+.01,'#e2b547',C.plain,6,.05,.12);wall(x-gap/2,x+gap/2,head+.1,head+.2,t.band);wall(x-gap/2-.06,x-gap/2,floor,head+.1,STEEL,C.metal);wall(x+gap/2,x+gap/2+.06,floor,head+.1,STEEL,C.metal)
   wall(x-.07,x+.07,head+.2,head+.27,'#ff9e28',C.signal,7,.015)}
  // Underneath: bogies, boxes and wheels.
  for(const d of sides){const x=d*t.bogie;B.box(6,[x,t.wheel+.02,e*.98],[2.5,.16,.12],'#2c2f33');B.box(6,[x,t.wheel+.16,e*.98],[.5,.16,.16],STEEL,C.metal);for(const s of [-.85,.85]){B.box(6,[x+s,t.wheel,e*.99],[.3,.26,.14],'#3a3d41');if(s*d<0||true)B.disc(6,x+s,t.wheel,e*.74,t.wheel,.12,'z','#4d5358',C.metal,.06)}}
  for(const [x,s] of [[-2.2,1.5],[0,1.7],[2.2,1.4]])B.box(6,[x,t.skirt-.02,e*.86],[s,.4,.5],x?'#34373c':'#2b2e33')
 }
 for(let i=0;i<4;i++){const e=i&1?1:-1,b=i>1;B.wheel(20+i,(b?-1:1)*(t.bogie+.02),e*.72,t.wheel,.12,{style:'steel',g:.07,rim:.8})}
 // Floor, roof and what is on it.
 B.box(6,[(front-l)/2,floor-.07,0],[front+l-.1,.14,2*w-.12],'#4c5056');B.box(6,[(front-l)/2,floor-.24,0],[front+l-.4,.2,1.2],'#2b2e33')
 const slices=tube?9:10;for(let k=0;k<slices;k++){const y0=head+.14+(roof-head-.14)*k/slices,y1=head+.14+(roof-head-.14)*(k+1)/slices,a=half(y0),b=k===slices-1?0:half(y1);for(const e of sides)B.box(7,[(front-l)/2,(y0+y1)/2,e*(a+b)/2],[front+l-.08,y1-y0+.004,Math.max(.07,a-b+.05)],k<2?t.band:tube?'#c9ccca':'#8d9396')}
 if(!tube){for(const x of [-6,-2,2,cab?5:6]){B.box(7,[x,roof+.03,0],[1.7,.1,1.3],'#7b8185');for(let k=-3;k<4;k++)B.box(7,[x+k*.22,roof+.085,0],[.05,.02,1.1],SEAM)}}else for(const x of [-5,0,5])B.box(7,[x,roof-.005,0],[1.3,.04,.7],'#a9adab')
 // Ends.
 const end=(d)=>{const X=d*(l-.05);for(const e of sides){const n=10;for(let k=0;k<n;k++){const y0=t.skirt+(roof-.02-t.skirt)*k/n,y1=t.skirt+(roof-.02-t.skirt)*(k+1)/n,h=Math.min(half(y0),half(y1))-.02;if(h>.46)B.box(d>0?8:0,[X,(y0+y1)/2,e*(h+.44)/2],[.08,y1-y0,h-.44],tube?t.lower:'#2a2f35')}}
  B.box(d>0?8:0,[X,(floor+head+.12)/2,0],[.05,head+.12-floor,.86],tube?t.door2:'#6b7278');B.box(d>0?11:10,[X+d*.03,(sill+head)/2,0],[.02,head-sill,.5],GLASS,C.glass);B.box(d>0?8:0,[X,(head+.12+roof)/2-.03,0],[.08,roof-head-.18,.9],'#2a2f35')
  B.box(d>0?8:0,[d*(l+.1),t.wheel+.35,0],[.34,.2,.26],SEAM);for(const e of sides){B.box(d>0?8:0,[d*(l+.02),t.wheel+.38,e*.82],[.2,.26,.3],SEAM);B.box(d>0?8:0,[d*(l+.01),floor+.35,e*(w-.16)],[.05,.12,.1],RED,C.brake)}}
 end(-1);if(!cab)end(1);else{
  // The cab: a sloping nose with a big screen and a yellow or red face.
  const n=18,low=t.skirt-.12,shape=y=>{const u=(y-low)/(roof-low);return tube?nose*(1-.35*Math.max(0,u-.45)-.9*Math.max(0,u-.8)):nose*(u<.42?1-.06*u:1-.025-1.25*(u-.42)**1.25)}
  for(let k=0;k<n;k++){const y0=low+(roof-.02-low)*k/n,y1=low+(roof-.02-low)*(k+1)/n,y=(y0+y1)/2,X=front+shape(y),h=half(y),glass=y>sill-.02&&y<head+.06,face=y<floor?DARK:y>=sill-.02&&y<head+.06?null:y<sill?t.nose:t.nose
   for(const e of sides){B.box(8,[(front+X)/2-.02,y,e*(h-.05-(X-front)*.05)],[X-front+.04,y1-y0+.004,.09],y<floor?DARK:y<sill-.02?t.lower:glass&&y>sill?DARK:t.band)
    if(glass)for(const [a,b] of [[.05,h-.14]])B.box(11,[X-.03,y,e*(a+b)/2],[.05,y1-y0+.003,b-a],GLASS,C.glass)
    else B.box(8,[X-.02,y,e*(h-.06)/2],[.08,y1-y0+.004,h-.06],face)
    if(glass){B.box(8,[X-.02,y,e*(h-.1)],[.08,y1-y0+.004,.1],DARK);B.box(8,[X-.02,y,e*.03],[.07,y1-y0+.004,.05],DARK)}}}
  const y=floor+(tube?.32:.36),X=front+shape(y)+.03;for(const e of sides){B.box(9,[X,y,e*(w-.38)],[.05,.17,.34],SEAM);B.disc(9,X+.03,y,e*(w-.30),.065,.03,'x',LAMP,C.head,.03);B.disc(9,X+.03,y,e*(w-.47),.065,.03,'x',LAMP,C.head,.03);B.box(9,[X+.005,y+.15,e*(w-.38)],[.04,.05,.3],RED,C.brake)}
  B.box(8,[front+nose+.05,t.skirt+.05,0],[.3,.26,.3],SEAM);B.box(8,[front+nose-.05,t.skirt-.18,0],[.12,.3,2*w-.5],'#2b2e33')
  // Where it is going.
  const top=head+.17,Q=front+shape(top)+.02;B.box(9,[Q-.02,top,0],[.05,.2,1.3],SEAM);B.text(9,t.sign??(tube?'CIRCLE LINE':'ALBION CENTRAL'),Q+.02,top,0,tube?.026:.021,'#ffb648')
  // Desk, seat and the wall behind.
  B.box(1,[front+.25,floor+.75,0],[.5,.12,2*w-.4],'#2b3037');B.box(1,[front+.15,floor+.85,0],[.24,.1,1.3],SEAM);for(let k=-3;k<4;k++)B.box(1,[front+.03,floor+.86,k*.17],[.01,.05,.09],k&1?'#95dced':'#7fd08a',C.glow);B.seat(front-.55,floor+.42,.35,.5,'#30343b')
  B.box(1,[front-1.25,(floor+head+.1)/2,-.66],[.06,head+.1-floor,1.2],t.trim);B.box(1,[front-1.25,(floor+head+.1)/2,.9],[.06,head+.1-floor,.75],t.trim)}
 // Seats, poles, racks and lights inside.
 const inner=cab?front-1.3:l-.15,seats=(a,b)=>{if(tube)for(const e of sides){const n=Math.floor((b-a)/.56);for(let k=0;k<n;k++){const x=a+(b-a)*(k+.5)/n,s=(b-a)/n-.04;B.box(1,[x,floor+.42,e*(w-.36)],[s,.11,.46],t.cloth);B.box(1,[x,floor+.43,e*(w-.36)],[s*.5,.112,.3],(t.spots??['#4f79c4','#c84a3c'])[k&1]);B.box(1,[x,floor+.72,e*(w-.13)],[s,.5,.08],t.cloth);B.box(1,[x+(b-a)/n/2,floor+.6,e*(w-.34)],[.03,.06,.42],'#d9b23a')}B.box(1,[(a+b)/2,floor+.2,e*(w-.3)],[b-a,.34,.34],'#787f85')}
  else{const n=Math.floor((b-a)/.88);for(let k=0;k<n;k++){const x=a+(b-a)*(k+.5)/n,f=k&1?-1:1;for(const e of sides){const z=e*(w-.55);B.box(1,[x,floor+.44,z],[.5,.12,.92],t.cloth);B.box(1,[x-f*.27,floor+.83,z],[.1,.72,.92],t.cloth);B.box(1,[x-f*.28,floor+1.22,z],[.08,.12,.8],'#d8d3c5');B.box(1,[x,floor+.2,z],[.36,.36,.1],'#5c6369');B.box(1,[x-f*.27,floor+.95,e*(w-1.06)],[.07,.05,.05],'#e2b547')}}
   for(const e of sides){B.box(1,[(a+b)/2,head-.02,e*(w-.26)],[b-a,.03,.42],CHROME,C.metal);B.box(1,[(a+b)/2,head+.04,e*(w-.46)],[b-a,.05,.03],CHROME,C.metal)}}}
 const walls=[-l+.12,-door-gap/2,-door+gap/2,door-gap/2,door+gap/2,inner];for(let i=0;i<6;i+=2)if(walls[i+1]-walls[i]>.9)seats(walls[i]+.12,walls[i+1]-.12)
 for(const d of sides){for(const e of sides)for(const s of sides)B.box(1,[d*door+s*(gap/2+.06),(floor+head)/2+.1,e*(w-.5)],[.04,head-floor+.1,.04],'#e2b547')}
 for(const e of sides){B.box(7,[(inner-l)/2,roof-(tube?.36:.30),e*.42],[inner+l-.4,.03,.16],'#fff7de',C.glow);B.box(1,[(inner-l)/2,floor+(tube?1.72:1.95),e*.46],[inner+l-.5,.03,.03],'#e2b547')}
 return B.blocks
}
// The four as the engine takes them: a coach underneath, with its own body.
export function trainDocs({mapVehicle,first,check}){
 return carriages.map((name,i)=>{const kind=['main','tube','metro'][i>>1],t=trainKinds[kind];return check({name,format:1,origin:[0,0,0],next:1,slot:mapVehicle+10,made:first+i,look:2,
  drive:{front:t.bogie,rear:t.bogie,track:1.44,size:2*t.wheel,sizeBack:2*t.wheel,weight:i<2?24:18,power:900,top:75,strong:2.2,seat:5,paint:t.lower},
  blocks:carriage(kind,!(i&1)).map((b,j)=>({...b,id:'c'+j,part:String(b.zone)}))})})}
