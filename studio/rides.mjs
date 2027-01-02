// The rides of Hudson Land. Everything here is measured from the middle of a ride:
// x to the right, y up, z towards the front, where people queue. What stands still
// (decks, legs, track, rails) is made of blocks like any other object, so it breaks
// like one. Sloping tubes are drawn smooth by the engine over blocks hidden inside
// them. What moves is only described here; native/park.inc moves it.
import {recipe,hash} from './bell-frame.mjs'
import {tint} from './bell-recipes.mjs'
import {O} from './outdoors.mjs'
const metal=4,wood=6,lamp=32775,plain=0,glass=5
const white=0xf3eedf,red=0xd8322c,gold=0xf0b429,blue=0x2a6fd0,green=0x2f9a5a,pink=0xd8327a,teal=0x1f8f97,navy=0x1d2c4d,steel=0x89969d,ink=0x1b2228,bulb=0xffe04a,deck=0x8a6f4c,concrete=0x9a978e
const gay=[red,gold,blue,green,pink,teal]
const both=fn=>{fn(-1);fn(1)},add=(a,b)=>a.map((v,i)=>v+b[i]),mul=(a,k)=>a.map(v=>v*k),sub=(a,b)=>a.map((v,i)=>v-b[i]),len=a=>Math.hypot(...a),norm=a=>mul(a,1/(len(a)||1)),cross=(a,b)=>[a[1]*b[2]-a[2]*b[1],a[2]*b[0]-a[0]*b[2],a[0]*b[1]-a[1]*b[0]],mix=(a,b,t)=>a.map((v,i)=>v+(b[i]-v)*t)

// ---- What stands still ---------------------------------------------------------
export class Still{
 constructor(){this.boxes=[];this.rods=[];this.words=[];this.people=[]}
 b(x,y,z,w,h,d,c,mat=wood){this.boxes.push([x,y,z,w,h,d,c,mat])}
 // A tube from a to b. `tag` names the piece of track it holds up, if any.
 rod(a,b,w,c,o={}){this.rods.push({a,b,w,c,...o})}
 text(...a){this.words.push(a)}
 who(pose,x,y,z,turn,o){this.people.push([pose,x,y,z,turn,o])}
}
// The blocks inside a tube: near enough together to hold, thin enough to stay hidden.
export function inside({a,b,w}){
 const s=w*.42,d=sub(b,a),D=Math.max(...d.map(Math.abs)),k=d.findIndex(v=>Math.abs(v)===D),off=Math.max(...d.map((v,i)=>i===k?0:Math.abs(v)))/D,step=Math.min(1.1,off>.001?.8*s/off:1.1),n=Math.max(1,Math.ceil(D/step)),out=[]
 for(let i=0;i<n;i++){const p=mix(a,b,(i+.5)/n),h=[s,s,s];h[k]=D/n+.024;out.push([p,h])}
 return out
}
export const show=(f,S)=>{
 for(const [x,y,z,w,h,d,c,mat] of S.boxes)f.b(x,y,-z,w,h,d,c,mat)
 for(const r of S.rods)if(!r.drawn)for(const [p,s] of inside(r))f.b(p[0],p[1]-s[1]/2,-p[2],...s,r.c,r.mat??metal)
 for(const [t,x,y,z,h,c] of S.words)f.text(t,x,y,-z,h,c,1)
 for(const [pose,x,y,z,turn,o] of S.people)f.who(pose,x,y,-z,turn,o)
}
// ---- The front every ride has: lanes to queue in, a gate on, a gate off, a name ----
export const lane={x0:-6,x1:1,gap:1.5,rows:3,pace:.78}
// A way in that suits the ride. Every look keeps to the same plan: two uprights at the
// ends of the deck, a board between them, rails in the ride's colours, an arch over the
// back of the queue, and a hut for whoever works it.
const timber=0x6b4a2e,pale=0xb98d58,tar=0x2a1d14,bone=0xf2ead6,cyan=0x6ae0ff,night=0x1b2548
const looks={
 fair:{post:white,hut:white,mat:metal},comet:{post:white,hut:navy,mat:metal},eye:{post:0xdfe8ec,hut:0xdfe8ec,mat:metal},pirate:{post:timber,hut:pale,mat:wood},
 viking:{post:0x4d3826,hut:timber,mat:wood},west:{post:0x8d5a34,hut:pale,mat:wood},barn:{post:bone,hut:0xa5342a,mat:wood},space:{post:0xdfe6ee,hut:night,mat:metal},rocket:{post:steel,hut:0xdfe6ee,mat:metal},garden:{post:white,hut:0x9fce7a,mat:metal}
}
const disc=(S,x,y,z,r,d,c,m=wood)=>{S.b(x,y-r,z,r*.84,2*r,d,c,m);S.b(x,y-r*.78,z,r*1.56,r*1.56,d*.96,c,m);S.b(x,y-r*.42,z,2*r,r*.84,d*.92,c,m)}
const hoop=(S,x,y,z,r,n,w,c,a0=0,a1=Math.PI*2)=>{for(let i=0;i<n;i++){const a=a0+(a1-a0)*i/n,b=a0+(a1-a0)*(i+1)/n;S.rod([x+Math.cos(a)*r,y+Math.sin(a)*r,z],[x+Math.cos(b)*r,y+Math.sin(b)*r,z],w,c)}}
const cactus=(S,x,z,h)=>{const g=0x4d7a3c;S.b(x,-.1,z,.42,h+.1,.42,g,8);both(s=>{const y=h*(s>0?.38:.55);S.b(x+s*.5,y,z,.7,.28,.28,g,8);S.b(x+s*.72,y,z,.28,h*.38,.28,g,8)});S.b(x,h,z,.2,.12,.2,pink,8)}
const palm=(S,x,z,h)=>{for(let i=0;i<5;i++)S.b(x+i*i*.04,-.1+i*h/5,z,.34-i*.03,h/5+.12,.34-i*.03,tint(0x8a6a44,i%2*8),wood);const X=x+.64;S.b(X,h-.1,z,.5,.34,.5,0x6a4a2a);for(let k=0;k<7;k++){const a=k/7*Math.PI*2;S.rod([X,h+.1,z],[X+Math.cos(a)*1.1,h+.45,z+Math.sin(a)*1.1],.2,0x4f8a46,{mat:8});S.rod([X+Math.cos(a)*1.1,h+.45,z+Math.sin(a)*1.1],[X+Math.cos(a)*2.1,h-.35,z+Math.sin(a)*2.1],.16,0x5d9a4a,{mat:8})}}
const flame=(S,x,y,z)=>{S.b(x,y,z,.34,.3,.34,ink,metal);S.b(x,y+.26,z,.24,.3,.24,0xff8a2a,lamp);S.b(x+.02,y+.5,z,.14,.24,.14,0xffd24a,lamp)}
const skull=(S,x,y,z,k=1)=>{S.b(x,y+.16*k,z,.62*k,.46*k,.1,bone);S.b(x,y,z,.38*k,.2*k,.1,bone);both(s=>S.b(x+s*.14*k,y+.28*k,z+.03,.15*k,.15*k,.08,ink));S.b(x,y+.17*k,z+.03,.07*k,.09*k,.08,ink);both(s=>S.rod([x-s*.62*k,y-.12*k,z-.04],[x+s*.62*k,y+.62*k,z-.04],.1*k,bone))}
// A roof over the lanes, made the way the rest of the ride is, with lights under it; and at
// the back how long it will be, and how tall they have to be.
function cover(S,z0,rows,c,look){
 const a=lane.x0-1.1,b=lane.x1+1.1,X=(a+b)/2,w=b-a,d=rows*lane.gap-.1,z=i=>z0+.25+i,Z=z0+.25+d/2,L=looks[look],y=2.74,ends=fn=>{fn(a+.35);fn(b-.35)},n=Math.max(2,Math.round(d/2.4)+1)
 for(let i=0;i<n;i++){const q=z(i*d/(n-1));ends(x=>S.b(x,0,q,.16,y,.16,L.post,L.mat));S.b(X,y-.1,q,w-.6,.12,.14,L.post,L.mat);S.b(X,y-.3,q,.2,.2,.2,look==='space'||look==='rocket'?cyan:bulb,lamp)}
 const strips=Math.round(w/.8);if(look==='pirate')for(let i=0;i<strips;i++){if(i%5!==3)S.b(a+(i+.5)*w/strips,y+.03*(i%2),Z,w/strips-.05,.07,d+.3,tint(0x8a7350,(i*7)%4*6-8))}
 else if(look==='viking'||look==='west'||look==='barn'){const m=Math.round(d/.75);for(let i=0;i<m;i++){const u=Math.abs((i+.5)/m*2-1);for(const s of [-1,1])S.b(X+s*w/4,y+.42*(1-u),z((i+.5)*d/m),w/2,.12,d/m+.08,tint(look==='viking'?0x6c7a45:look==='barn'?0x8f2f28:0x94653a,(i+(s>0?1:0))%2*9),look==='viking'?8:wood)}}
 else if(look==='space'||look==='rocket'||look==='eye'){const m=Math.round(d/1.5);for(let i=0;i<m;i++)S.b(X,y,z((i+.5)*d/m),w-.2,.05,d/m-.08,0xa9d3e0,glass);for(const s of [-1,1]){S.b(X+s*(w/2-.05),y-.02,Z,.12,.14,d+.1,white,metal);S.b(X+s*(w/2+.03),y+.02,Z,.05,.06,d,look==='eye'?cyan:look==='space'?0xff3b9a:0xff8a2a,lamp)}}
 else for(let i=0;i<strips;i++){const u=Math.abs((i+.5)/strips*2-1),h=.34*(1-u*u),q=i%2?white:c;S.b(a+(i+.5)*w/strips,y+h,Z,w/strips+.01,.07,d+.3,q);both(s=>S.b(a+(i+.5)*w/strips,y+h-.2-.07*(i%2),Z+s*(d/2+.15),w/strips,.27+.07*(i%2),.05,q))}
 const B=z0+d+.62,min=[10,20,35,45][(rows*7+look.length)%4];S.b(-3.9,0,B,.1,1.5,.1,L.post,L.mat);S.b(-3.9,1.3,B,1.7,.62,.1,navy,metal);S.text('WAIT '+min+' MIN',-3.9,1.5,B+.06,.2,bulb)
 S.b(-1.7,0,B,.5,1.75,.1,white);S.b(-1.7,1.2,B+.06,.5,.05,.05,red);S.b(-1.45,1.16,B+.1,.5,.06,.06,red);S.text('THIS TALL',-1.7,1.4,B+.06,.085,ink);for(let i=0;i<5;i++)S.b(-1.9,.2+i*.2,B+.06,i%2?.06:.12,.02,.02,ink)
}
function front(S,zf,name,c,rows=3,look='fair'){
 const {x0,x1,gap}=lane,z0=zf+.15,L=looks[look],m=L.mat,soft=m===wood,rail=(ax,az,bx,bz)=>{const l=Math.hypot(bx-ax,bz-az),n=Math.max(1,Math.round(l/2.2)),X=Math.abs(bx-ax)>.01,w=soft?.13:.09;for(let i=0;i<=n;i++){const x=ax+(bx-ax)*i/n,z=az+(bz-az)*i/n;S.b(x,0,z,w,1.02,w,L.post,m);if(look==='space'||look==='rocket')S.b(x,1.02,z,.11,.08,.11,cyan,lamp);else if(look==='garden')S.b(x,1.02,z,.18,.14,.18,gay[(i*2+Math.round(z))%6],8)}for(const y of [.5,.98])S.b((ax+bx)/2,y,(az+bz)/2,X?l:.06,.07,X?.06:l,c,m)}
 rail(x0+.75,z0,x1+.75,z0);for(let i=1;i<=rows;i++)i%2?rail(x0-.75,z0+i*gap,x1-.75,z0+i*gap):rail(x0+.75,z0+i*gap,x1+.75,z0+i*gap)
 rail(x0-.75,z0,x0-.75,z0+rows*gap);rail(x1+.75,z0,x1+.75,z0+rows*gap);both(s=>S.b(3.6+s*.9,0,zf+.6,.1,1.05,1.2,c,m))
 const a=-6.86,b=1.86,X=(a+b)/2,Z=zf+.02,q=z0+rows*gap+.5,big=(w,h)=>Math.min(h,w/(name.length*.9)),ends=fn=>{fn(a,-1);fn(b,1)},bulbs=(x,y,z,w,n,A=bulb,B=0xff8a5a)=>{for(let i=0;i<n;i++)S.b(x-w/2+w*(i+.5)/n,y,z,.13,.13,.13,i%2?A:B,lamp)}
 const back=(w,h,y,cc,mm,words=white,size=.2)=>{S.b(x1,y,q,w,h,.18,cc,mm);S.text('QUEUE HERE',x1,y+h/2-size*.35,q+.1,size,words)}
 if(look==='fair'){ // striped poles, a scalloped awning, balls of gold
  ends(x=>{for(let i=0;i<9;i++)S.b(x,i*.5,Z,.26+.06*(i%2),.5,.26+.06*(i%2),i%2?c:white,metal);S.b(x,4.5,Z,.5,.5,.5,gold,metal)});for(let i=0;i<13;i++){const x=a+(i+.5)*(b-a)/13,h=.5+1.1*Math.sin((i+.5)/13*Math.PI);S.b(x,4.2,Z,(b-a)/13+.01,h+.5,.2,c,metal);S.b(x,4.7+h,Z,(b-a)/13+.04,.12,.34,gold,metal);S.b(x,3.86+.1*(i%2),Z+.02,(b-a)/13,.36,.26,i%2?white:c);S.b(x,4.84+h,Z,.13,.13,.13,i%2?bulb:0xff8a5a,lamp)}S.text(name,X,4.62,Z+.11,big(6.6,.66),white)
  both(s=>{for(let i=0;i<5;i++)S.b(x1+s*.95,i*.5,q,.2,.5,.2,i%2?c:white,metal)});back(2.4,.5,2.5,c,metal);for(let i=0;i<5;i++)S.b(x1-1+i*.5,2.34,q+.03,.5,.2,.2,i%2?white:gold)
 }else if(look==='comet'){
  ends((x,s)=>{S.b(x,0,Z,.5,6.2,.5,navy,metal);for(let i=0;i<4;i++){S.b(x,1+i*1.3,Z+.27,.3,.14,.05,bulb,lamp);S.b(x+s*.4,.2+i*.9,Z,.4,.7,.16,i%2?red:gold,metal)}hoop(S,x,6.9,Z,.55,5,.12,gold,.3);S.b(x,6.2,Z,.3,1.1,.3,gold,metal)});S.b(X,4.6,Z,b-a,1.3,.3,blue,metal);S.b(X,5.9,Z,b-a+.4,.12,.44,gold,metal);S.text(name,X,4.92,Z+.16,big(7,.72),white);bulbs(X,6.02,Z,b-a,18)
  both(s=>S.b(x1+s*.95,0,q,.2,2.7,.2,navy,metal));back(2.5,.5,2.7,blue,metal)
 }else if(look==='eye'){ // clean, white and glass
  ends(x=>S.b(x,0,Z,.3,4.4,.9,white,metal));S.b(X,4.3,Z+.5,b-a+1,.16,3,white,metal);S.b(X,4.46,Z+.3,b-a+.4,.05,2.2,0xa9d3e0,glass);S.b(X,4.46,Z+1.2,b-a-.4,.9,.12,blue,metal);S.text(name,X,4.64,Z+1.27,big(7.4,.6),white);S.b(X,4.24,Z+1.7,b-a+.8,.06,.06,cyan,lamp);hoop(S,X,6.2,Z+1.2,.85,10,.1,white);S.b(X,5.3,Z+1.2,.12,.9,.1,white,metal);S.b(X,6.1,Z+1.2,.24,.24,.16,cyan,lamp)
  both(s=>S.b(x1+s*.95,0,q,.12,2.6,.5,white,metal));back(2.4,.42,2.6,blue,metal)
 }else if(look==='pirate'){ // ship's timber, rope, and the old flag
  ends((x,s)=>{S.b(x,-.2,Z,.44,4.9,.44,timber);S.b(x,4.7,Z,.14,3.3,.14,timber);S.b(x+s*.02,1.2,Z,.5,.14,.5,bone);S.b(x+s*.02,3.2,Z,.5,.14,.5,bone);S.b(x-s*.72,6.6,Z,1.3,.95,.05,0x15171a);skull(S,x-s*.72,6.84,Z+.05,.62);S.b(x+s*.42,3.5,Z,.5,.1,.1,ink,metal);S.b(x+s*.62,3.02,Z,.3,.46,.3,0xffb44a,lamp);S.b(x+s*.62,3.46,Z,.36,.08,.36,ink,metal)})
  for(let i=0;i<4;i++)S.b(X+[.1,-.12,.05,-.05][i],3.85+i*.4,Z,b-a+[.1,.7,.4,-.5][i],.38,.18,tint(pale,i%2*-10-8));S.b(X,3.8,Z-.1,.3,1.7,.1,timber);S.text(name,X,4.28,Z+.1,big(6.4,.66),tar);skull(S,X,5.6,Z+.05,1.25);ends((x,s)=>S.rod([x,4.9,Z],[X+s*.9,6.2,Z],.1,bone));for(let i=0;i<6;i++)S.rod([x1+1.2,.1+i*.38,Z-.1],[b,.1+i*.38,Z-.1],.05,bone)
  both(s=>S.b(x1+s*.95,-.1,q,.26,2.9,.26,timber));back(2.9,.5,2.55,pale,wood,tar);S.b(x1+.95,2.8,q,.3,.3,.3,0xffb44a,lamp)
 }else if(look==='viking'){ // crossed logs, shields, carved heads and fire
  ends((x,s)=>{S.b(x,-.2,Z,.5,4.6,.5,0x4d3826);S.rod([x-.6,3.6,Z],[x+.7,6.1,Z],.3,timber);S.rod([x+.6,3.6,Z],[x-.7,6.1,Z],.3,timber);S.b(x+s*.25,6,Z,.9,.34,.3,timber);S.b(x+s*.62,6.1,Z,.3,.5,.26,timber);S.b(x+s*.62,6.42,Z+.14,.1,.1,.05,red);flame(S,x,2.5,Z+.42)})
  S.b(X,3.9,Z,b-a,1.1,.3,0x5d4330);S.b(X,5,Z,b-a+.9,.24,.44,0x3b2a1c);S.b(X,3.74,Z,b-a+.9,.2,.44,0x3b2a1c);S.text(name,X,4.14,Z+.16,big(6.6,.62),gold);for(let i=0;i<7;i++){const x=a+.9+i*(b-a-1.8)/6,k=[red,bone,teal,gold][i%4];disc(S,x,5.75,Z+.06,.5,.14,k);S.b(x,5.25,Z+.12,.12,1,.08,i%2?ink:bone);S.b(x,5.69,Z+.14,1,.12,.06,i%2?ink:bone);S.b(x,5.62,Z+.17,.26,.26,.1,steel,metal)}
  both(s=>S.rod([x1+s*1.05,0,q],[x1+s*.75,3.1,q],.24,timber));back(2.5,.5,2.4,0x5d4330,wood,gold)
 }else if(look==='west'){ // the false front of a saloon
  const n=17;for(let i=0;i<n;i++){const x=a+(i+.5)*(b-a)/n,u=Math.abs(i-(n-1)/2);S.b(x,3.1,Z,(b-a)/n-.01,u<2.5?3.7:u<5.5?3.1:2.4,.2,tint(0xb5834f,(i*7)%5*4-8))}S.b(X,6.8,Z,3,.16,.4,bone);both(s=>{S.b(X+s*2.35,6.2,Z,1.7,.16,.4,bone);S.b(X+s*3.85,5.5,Z,1.5,.16,.4,bone)});ends(x=>{S.b(x,-.1,Z,.32,5.5,.32,bone);S.b(x,2.7,Z+.1,.6,.4,.3,bone)});S.b(X,3,Z+.05,b-a,.24,.34,bone);S.text(name,X,3.9,Z+.11,big(7,.95),0x6e1f18);both(s=>{hoop(S,X+s*3.3,5.0,Z+.16,.42,8,.09,0x5a3a22);S.b(X+s*3.3,4.94,Z+.16,.8,.1,.06,0x5a3a22);S.b(X+s*3.3,4.6,Z+.16,.1,.8,.06,0x5a3a22)});S.b(X,5.6,Z+.14,.7,.34,.14,bone);both(s=>S.rod([X+s*.3,5.8,Z+.14],[X+s*1.1,6.35,Z+.14],.12,bone))
  cactus(S,-8.3,Z+.9,2.4);cactus(S,5.6,zf+2.6,1.9);both(s=>S.b(x1+s*.95,0,q,.2,2.6,.2,0x8d5a34));back(2.9,.54,2.5,0xb5834f,wood,0x6e1f18);both(s=>S.b(x1+s*1.5,2.3,q,.5,.9,.14,0x8d5a34))
 }else if(look==='barn'){ // crossed white boards, hay, and lights on a string
  ends(x=>{S.b(x,0,Z,.4,4.3,.4,bone);S.b(x,0,Z+.5,1.2,.9,.8,0xd8b25a,1)});S.b(X,3.9,Z,b-a,1.5,.22,0xa5342a);S.b(X,5.4,Z,b-a+.3,.18,.36,bone);S.b(X,3.8,Z,b-a+.3,.18,.36,bone);ends((x,s)=>{S.rod([x-s*.1,4,Z+.14],[x-s*1.3,5.4,Z+.14],.14,bone);S.rod([x-s*.1,5.4,Z+.14],[x-s*1.3,4,Z+.14],.14,bone)});S.text(name,X,4.38,Z+.12,big(5.6,.62),white);bulbs(X,5.6,Z,b-a,16,bulb,0xffe9b0)
  both(s=>S.b(x1+s*.95,0,q,.24,2.6,.24,bone));back(2.6,.54,2.5,0xa5342a,wood);for(const [x,z] of [[5,zf+3],[6,zf+3.2],[5.5,zf+3.1]])S.b(x,x===5.5?.7:0,z,.95,.72,.7,0xd8b25a,1)
 }else if(look==='space'){ // leaning white fins, neon and a round gate
  ends((x,s)=>{S.rod([x+s*.7,0,Z],[x-s*.5,6.4,Z],.5,white);S.rod([x+s*1.02,0,Z],[x-s*.18,6.4,Z],.1,cyan,{mat:lamp});S.b(x-s*.5,6.3,Z,.4,.4,.4,0xff3b9a,lamp)});S.b(X,4.1,Z,b-a+.2,1.2,.26,night,metal);for(const y of [4.02,5.3])S.b(X,y,Z+.06,b-a,.1,.3,y>5?cyan:0xff3b9a,lamp);S.text(name,X,4.42,Z+.14,big(7,.66),cyan);hoop(S,X,5.6,Z,1.5,12,.16,0xb78af0,0,Math.PI);disc(S,X,6.15,Z,.5,.5,0xf09a4a);S.rod([X-1,5.9,Z],[X+1,6.4,Z],.12,gold)
  hoop(S,x1,1.35,q,1.35,12,.22,white,-.62,Math.PI+.62);back(1.7,.34,2.75,night,metal,cyan,.14)
 }else if(look==='rocket'){ // a launch gantry and the board that counts down
  ends((x,s)=>{for(const d of [-.3,.3])S.b(x+d,0,Z,.1,6.6,.1,red,metal);for(let i=0;i<6;i++)S.rod([x-.3*(i%2?1:-1),i*1.1,Z],[x+.3*(i%2?1:-1),(i+1)*1.1,Z],.08,white);S.b(x,6.6,Z,.8,.14,.3,red,metal);S.b(x,6.74,Z,.3,.3,.3,0xff3b2a,lamp)});S.b(X,4.2,Z,b-a,1.5,.34,white,metal);for(let i=0;i<14;i++)S.b(a+(i+.5)*(b-a)/14,4.06,Z,(b-a)/14,.16,.4,i%2?ink:gold,metal);S.text(name,X,4.56,Z+.18,big(6.6,.74),red);S.b(X,5.8,Z,2.6,.9,.3,ink,metal);S.text('3 2 1 GO',X,6.04,Z+.16,.36,0xff8a2a);S.b(X,5.7,Z,.3,.1,.2,steel,metal)
  both(s=>S.b(x1+s*.95,0,q,.16,2.7,.16,red,metal));back(2.3,.5,2.6,white,metal,red)
 }else{ // garden: painted flowers over the smallest wheel
  ends((x,s)=>{S.b(x,0,Z,.24,3.6,.24,green,metal);both(k=>S.b(x+k*.34,1.2+k*.3,Z,.5,.2,.12,0x6fbf5a,8));for(let k=0;k<6;k++){const t=k/6*Math.PI*2;disc(S,x+Math.cos(t)*.5,4.1+Math.sin(t)*.5,Z,.3,.16,s>0?pink:gold)}disc(S,x,4.1,Z+.03,.34,.22,s>0?gold:red)});for(let i=0;i<11;i++){const u=(i+.5)/11,x=a+.5+u*(b-a-1);S.b(x,3.3+.75*Math.sin(u*Math.PI),Z,(b-a-1)/11+.01,.9,.18,tint(0x9fce7a,i%2*8),metal)}S.text(name,X,3.95,Z+.1,big(4.6,.5),0x1c5a2e)
  both(s=>{S.b(x1+s*.95,0,q,.14,2.4,.14,green,metal);disc(S,x1+s*.95,2.6,q,.26,.16,s>0?pink:gold)});back(1.7,.44,2.1,white,metal,0x1c5a2e,.14)
 }
 cover(S,z0,rows,c,look)
 // The one who works the ride, and the one who counts people on.
 S.b(5.9,0,zf-.6,1.5,.12,1.4,deck);S.b(5.9,.12,zf-.02,1.5,.95,.12,c,m);both(s=>S.b(5.9+s*.72,.12,zf-.6,.1,2.2,1.3,L.hut,m));S.b(5.9,1.07,zf-.1,1.4,.06,.36,steel,metal);for(let i=0;i<4;i++)S.b(5.5+i*.26,1.13,zf-.1,.09,.06,.09,gay[i],lamp)
 const Y=2.32,H=zf-.6;if(look==='pirate'||look==='viking')for(let i=0;i<4;i++)S.b(5.9,Y+i*.2,H,1.95-i*.42,.22,1.95-i*.42,look==='pirate'?tint(0xc9a55c,i*-6):tint(0x5d7a3c,i*6),look==='pirate'?1:8);else if(look==='west'||look==='barn'){for(let i=0;i<4;i++)S.b(5.9,Y+i*.16,H,1.95,.17,1.9-i*.5,look==='barn'?0x5a6068:0x7a4c2a)}
 else if(look==='space'||look==='rocket'){S.b(5.9,Y,H,1.7,.16,1.7,white,metal);S.b(5.9,Y+.16,H,1.2,.3,1.2,0x9fd6e6,glass);S.b(5.9,Y+.46,H,.06,.8,.06,steel,metal);S.b(5.9,Y+1.22,H,.16,.16,.16,0xff3b2a,lamp)}else if(look==='eye')S.b(5.9,Y,H,2,.12,2,white,metal);else for(let i=0;i<5;i++)S.b(5.9-.76+i*.38,Y+.06*(i%2),H,.38,.16,1.9,i%2?white:c)
 S.who('serve',5.9,.12,zf-.62,2,{as:'steward',p:1});S.b(-7.35,0,zf+.1,.3,1.25,.1,c,m);S.who('guard',-7.4,0,zf+.75,2,{as:'steward',p:1})
}
const slabs=(S,x0,x1,z0,z1,h,c,mat=wood)=>{const nx=Math.max(1,Math.round((x1-x0)/3)),nz=Math.max(1,Math.round((z1-z0)/3));for(let i=0;i<nx;i++)for(let k=0;k<nz;k++)S.b(x0+(i+.5)*(x1-x0)/nx,-.1,z0+(k+.5)*(z1-z0)/nz,(x1-x0)/nx,h+.1,(z1-z0)/nz,tint(c,(i+k)%2*5),mat)}
const round=(S,r,h,c)=>{slabs(S,-r,r,-r*.42,r*.42,h,c);for(const s of [-1,1]){slabs(S,-r*.78,r*.78,s>0?r*.42:-r*.74,s>0?r*.74:-r*.42,h,c);slabs(S,-r*.42,r*.42,s>0?r*.74:-r,s>0?r:-r*.74,h,c)}}

// ---- What moves --------------------------------------------------------------------
// A group is a thing that comes off in one: its shapes, and which frame it rides in.
// Frames: 0 the turning part, 1 the turning part and then `arg` further round, 2 car `arg`.
export class Moving{
 constructor(){this.groups=[];this.seats=[]}
 group(frame,arg,o,draw){const g={frame,arg,car:-1,needs:-1,...o,shapes:[]};const f={b:(x,y,z,w,h,d,c,mat=wood)=>g.shapes.push({kind:0,a:[x,y+h/2,z],b:[w/2,h/2,d/2],w:0,d:0,c,mat}),rod:(a,b,w,c,mat=metal,d=w)=>g.shapes.push({kind:1,a,b,w,d,c,mat})};draw(f);this.groups.push(g);return this.groups.length-1}
 seat(x,y,z,face=0,pose=0){this.seats.push([x,y,z,face,pose])} // the same in every car
}
// A bench that looks along `face` (0 is +x, 1 is -x, 2 is +z, 3 is -z).
const ways=[[1,0],[-1,0],[0,1],[0,-1]]
const chair=(f,x,y,z,face,c)=>{const [a,b]=ways[face];f.b(x,y-.08,z,.46,.1,.46,c);f.b(x-a*.24,y,z-b*.24,b?.46:.09,.72,b?.09:.46,c)}

// ---- The coaster ------------------------------------------------------------------
// The track is laid a length at a time from the station, each from where the last one
// ended: [metres along, turn in degrees (left is +), height at its end]. 'loop' goes right
// over and comes down beside itself, 'screw' rolls once round as it goes along. The last
// two straights are stretched to bring it back to where it began.
const layout_=[[31,0,.24],[90,0,48],[12,0,48.4],[36,180,46],[62,0,3],[5,0,3],['loop',16,7.4,-5],[5,0,3],[47,0,16],[46,0,4],[16,0,5],[58,-180,15],[34,0,3.2],[4,0,3.2],['loop',12.5,6.4,5],[4,0,3.2],['screw',40,3.3,1],['screw',40,3.3,1],[6,0,3.2],[32,0,11],[32,0,3],[54,180,9],[30,0,2.6],[30,0,9.5],[30,0,2.4],[26,0,7],[26,0,2.4],['x'],[34,90,3],['z'],[34,90,2.2],[20,0,.24],['x']]
const smooth=(list,n)=>{for(let k=0;k<n;k++){const old=list.map(p=>p.slice());for(let i=0;i<list.length;i++){const a=old.at(i-1),b=old[i],c=old[(i+1)%list.length];list[i]=b.map((v,j)=>v*.5+(a[j]+c[j])*.25)}}return list}
export const stride=.5,cellLong=1.2
const ease=u=>u*u*(3-2*u)
// Where it goes, every quarter of a metre: x, y, z, then the way up it asks for (nothing on plain track).
function course(ex,ez,ey){
 const out=[];let x=-14,y=.24,z=0,h=0,nth=0;const put=(u=[0,0,0])=>out.push([x,y,z,...u])
 for(const e of layout_){
  if(e[0]==='loop'){const [,R,r,shift]=e,n=Math.round(Math.PI*(R+r)/.25),x0=x,y0=y,z0=z,c=Math.cos(h),s=Math.sin(h);let f=0,up=0,total=0;const rad=a=>r+(R-r)*((1+Math.cos(a))/2)**1.5,w=[];for(let i=0;i<4*n;i++)total+=rad(i/4/n*2*Math.PI)
   for(let i=1;i<=4*n;i++){const a=i/4/n*2*Math.PI,d=rad(a)*2*Math.PI/4/n;f+=Math.cos(a)*d;up+=Math.sin(a)*d;if(i%4)continue;const q=ease(i/4/n)*shift;x=x0+c*f+s*q;z=z0-s*f+c*q;y=y0+up;put([-Math.sin(a)*c,Math.cos(a),Math.sin(a)*s])}y=y0;continue}
  if(e[0]==='screw'){const [,L,R,way]=e,n=Math.round(L/.25),x0=x,y0=y,z0=z,c=Math.cos(h),s=Math.sin(h);for(let i=1;i<=n;i++){const u=i/n,a=way*2*Math.PI*(u-.55*Math.sin(2*Math.PI*u)/(2*Math.PI)),q=R*Math.sin(a);x=x0+c*L*u+s*q;z=z0-s*L*u+c*q;y=y0+R*(1-Math.cos(a));put([-Math.sin(a)*s,Math.cos(a),-Math.sin(a)*c])}y=y0;z=z0-s*L;x=x0+c*L;continue}
  const [L,turn,to]=e[0]==='x'?[nth++?ey:ex,0,y]:e[0]==='z'?[ez,0,y]:e,n=Math.max(1,Math.round(L/.25)),y0=y,h0=h;for(let i=1;i<=n;i++){const u=i/n;h=h0+turn*Math.PI/180*ease((i-.5)/n);x+=Math.cos(h)*L/n;z-=Math.sin(h)*L/n;y=y0+(to-y0)*ease(u);put()}h=h0+turn*Math.PI/180
 }
 return {out,x,z}
}
let laid=null
// Points every half metre: where, which way up, and how fast a train is there.
export function track(){
 if(laid)return laid
 // How far back along the far side it turns for home, then the two straights that close it.
 const back=66,a=course(back,20,40),ez=20-a.z,home=40+(-14-a.x);if(ez<4||home<34)throw Error('The coaster does not meet its station: '+home+', '+ez)
 const fine=course(back,ez,home).out
 const again=(list,step)=>{const L=list.reduce((s,p,i)=>s+len(sub(list[(i+1)%list.length].slice(0,3),p.slice(0,3))),0),n=Math.round(L/step),out=[];let i=0,at=0;for(let k=0;k<n;k++){const want=k*L/n;for(;;){const l=len(sub(list[(i+1)%list.length].slice(0,3),list[i%list.length].slice(0,3)));if(at+l>=want||i>list.length){out.push(mix(list[i%list.length],list[(i+1)%list.length],(want-at)/(l||1)));break}at+=l;i++}}return {out,L,step:L/n}}
 const r=again(smooth(again(fine,stride).out,10),stride),out=r.out,n=out.length,at=i=>out[(i%n+n)%n],h=r.step,pos=i=>at(i).slice(0,3)
 const top=Math.max(...out.map(p=>p[1])),peak=out.findIndex(p=>p[1]===top);const speed=Array(n).fill(4.8);let v=4.8
 for(let k=0;k<n;k++){const i=(peak+k)%n;const slope=(at(i+1)[1]-at(i-1)[1])/2/h;if(k>8&&i>peak||i<peak&&k>n-peak&&0)v=Math.sqrt(Math.max(4,v*v+2*h*(-9.8*slope-.045-.00042*v*v)));speed[i]=i<=peak?4.8:v}
 // Lean into the turns by the speed there. Where it goes over, the track says which way is up.
 const lean=[];for(let i=0;i<n;i++){const a=sub(pos(i),pos(i-3)),b=sub(pos(i+3),pos(i)),turn=Math.atan2(a[0]*b[2]-a[2]*b[0],a[0]*b[0]+a[2]*b[2])/(3*h),own=len(at(i).slice(3));lean.push([own>.3?0:Math.max(-1.15,Math.min(1.15,Math.atan(speed[i]**2*turn/9.8)*.86))])}
 smooth(lean,60);const near=i=>at(i)[1]<1.1&&at(i)[0]>-36&&at(i)[0]<26&&Math.abs(at(i)[2])<1
 const dir=i=>norm(sub(pos(i+1),pos(i-1))),ups=out.map((p,i)=>{const d=dir(i),own=p.slice(3),w=Math.min(1,len(own)),side=w>.5?norm(cross(d,own)):norm(cross(d,[0,1,0])),up=cross(side,d),l=near(i)||w>.5?0:lean[i][0];return norm(add(mul(up,Math.cos(l)),mul(side,Math.sin(l))))})
 smooth(ups,8);const pts=out.map((p,i)=>{const d=dir(i),u=ups[i];return {p:pos(i),up:norm(sub(u,mul(d,u[0]*d[0]+u[1]*d[1]+u[2]*d[2]))),dir:d,v:speed[i]}})
 return laid={pts,length:r.L,step:h,top:peak}
}
// How near the middle of the track comes to a line from a to b, leaving out the part it is fixed to.
const room=(a,b,own)=>{const {pts}=track();let best=1e9;const d=sub(b,a),l2=d[0]**2+d[1]**2+d[2]**2||1;for(const q of pts){if(len(sub(q.p,own))<1.9)continue;const c=add(q.p,mul(q.up,.9)),w=sub(c,a),t=Math.max(0,Math.min(1,(w[0]*d[0]+w[1]*d[1]+w[2]*d[2])/l2));best=Math.min(best,len(sub(c,add(a,mul(d,t)))))}return best}
export const pieces=()=>Math.round(track().length/9.6)
// Piece i of the coaster: its stretch of track, and the legs that hold it.
export const pieceAt=i=>{const {pts}=track(),n=pieces(),m=pts[Math.round((i+.5)*pts.length/n)%pts.length].p;return [Math.round(m[0]*4)/4,0,Math.round(m[2]*4)/4]}
const railing=0xd8322c,spine=0x1f4f9c
function coasterPiece(i){
 const S=new Still(),{pts}=track(),N=pts.length,n=pieces(),O=pieceAt(i),a=Math.round(i*N/n),b=Math.round((i+1)*N/n),cells=Math.round((b-a)*track().step/cellLong),at=k=>{const u=a+(b-a)*k/cells,j=Math.floor(u),t=u-j,p=pts[j%N],q=pts[(j+1)%N];return {p:sub(mix(p.p,q.p,t),O),up:norm(mix(p.up,q.up,t)),dir:norm(mix(p.dir,q.dir,t)),s:u*track().step}}
 for(let k=0;k<cells;k++){const p=at(k),q=at(k+1),c=at(k+.5),r=v=>cross(v.dir,v.up),tie=S.rods.length;S.rod(p.p,q.p,.46,spine,{s:c.s,long:1})
  for(const e of [-1,1]){const on=v=>add(add(v.p,mul(r(v),e*.52)),mul(v.up,.36));S.rod(on(p),on(q),.15,railing,{drawn:true,with:tie});S.rod(add(c.p,mul(c.up,.05)),on(c),.11,spine,{drawn:true,with:tie})}}
 const m=at(Math.floor(cells/2)+.5),[x,y,z]=m.p,side=norm(Math.hypot(m.dir[0],m.dir[2])>.3?[-m.dir[2],0,m.dir[0]]:cross(m.dir,m.up)),foot=(x,z,w=1.1)=>S.b(x,-.3,z,w,.5,w,concrete,plain)
 if(y<1.1){S.b(x,-.3,z,.7,y+.2,.7,concrete,plain)}
 else{
  // Whatever stands clear of every other stretch: a frame, a post, or a post to one side with an arm.
  const T=m.p,w=1.2+y*.13,on=p=>add(p,O),legs=[],flat=m.up[1]>.55;if(flat&&y>=7)legs.push([[add([x,.15,z],mul(side,w)),T],[add([x,.15,z],mul(side,-w)),T]]);if(flat)legs.push([[[x,.15,z],T]])
  for(const k of [3.4,5,7,9])for(const e of [1,-1]){const F=add([x,0,z],mul(side,k*e)),h=Math.max(1.2,Math.min(y+(m.up[1]<-.2?1.2:-.6),y+1.5));legs.push([[[F[0],.15,F[2]],[F[0],h,F[2]]],[[F[0],h-.1,F[2]],T]])}
  const free=L=>Math.min(...L.map(([a,b])=>room(on(a),on(b),on(T)))),best=legs.find(L=>free(L)>2.3)??legs.map(L=>[free(L),L]).sort((a,b)=>b[0]-a[0])[0][1]
  for(const [a,b] of best){S.rod(a,b,y<7?.42:.5,white);if(a[1]<.5)foot(a[0],a[2])}
  if(flat&&best===legs[0]&&y>=7){const [[A],[B]]=best;for(let h=.3;h<.85;h+=y>15?.22:.3)if(room(on(mix(A,T,h)),on(mix(B,T,h)),on(T))>2.2)S.rod(mix(A,T,h),mix(B,T,h),.26,white)}
 }
 // The chain up the first hill, with steps beside it.
 const c0=at(0),up=c0.dir[1];if(up>.2&&i<14)for(let k=0;k<cells*2;k++){const v=at(k/2+.25),p=add(v.p,mul(cross(v.dir,v.up),1.15));S.b(p[0],p[1]-.02,p[2],.5,.07,.62,steel,metal)}
 return S
}
function station(){
 const S=new Still();slabs(S,-17,11,1.05,6,.36,0xa98a5f);S.b(-3,.36,1.12,28,.02,.16,gold)
 for(let x=-16;x<=10.1;x+=6.5)for(const z of [1.5,5.6]){S.b(x,.36,z,.24,4.1,.24,navy,metal)}for(let x=-16;x<=10.1;x+=6.5)S.b(x,-.1,-2.4,.3,4.56,.3,navy,metal)
 for(let i=0;i<5;i++)for(let k=0;k<9;k++)S.b(-17.4+(k+.5)*29/9,4.46+.28*Math.min(i,4-i)+.0,-2.9+i*2.2+1.1-.1,29/9,.3,2.24,k%2?red:white);S.b(-3,5.2,6.35,14,1.5,.24,navy,metal);S.text('HUDSON COMET',-3,5.5,6.475,.9,bulb);for(let i=0;i<29;i++)S.b(-10+i*.5,6.7,6.35,.13,.13,.13,i%2?bulb:0xff8a5a,lamp)
 // Gates at the edge, and the ones who check the bars.
 for(let i=0;i<8;i++)S.b(7.83-i*2.78,.36,1.75,.06,.9,.9,i%2?blue:gold,metal);S.who('guard',8.6,.36,2.2,1,{as:'steward',p:1});S.who('clip',-15.6,.36,2.4,2,{as:'steward',p:1})
 front(S,6,'COMET',blue,9,'comet');return S
}
const coasterCar=()=>{
 const M=new Moving();for(let i=0;i<8;i++){const c=i<4?red:gold,lead=i%4===0;M.group(2,i,{car:i,hull:[[0,.95,0],[1.24,.5,.62]]},f=>{
  f.b(0,.5,0,2.44,.14,1.16,ink,metal);both(s=>{f.b(0,.6,s*.58,2.36,.48,.08,c,metal);f.b(0,1.06,s*.58,2.36,.05,.1,white,metal)});f.b(1.2,.6,0,.1,.52,1.16,c,metal);f.b(-1.2,.6,0,.1,.66,1.16,c,metal)
  for(const x of [.42,-.72]){both(s=>{f.b(x,.72,s*.28,.48,.1,.48,ink);f.b(x-.26,.78,s*.28,.1,.82,.46,ink);f.b(x-.27,1.58,s*.28,.12,.2,.3,c)});f.b(x+.34,1.06,0,.07,.07,1,bulb,metal)}
  if(lead){f.b(1.42,.56,0,.4,.5,1,c,metal);f.b(1.68,.56,0,.22,.34,.7,white,metal);both(s=>f.b(1.64,.84,s*.36,.12,.12,.14,bulb,lamp))}
  both(s=>both(q=>f.b(q*.8,.28,s*.52,.34,.24,.16,steel,metal)))})}
 for(const x of [.42,-.72])both(s=>M.seat(x,.82,s*.28,0));return M
}
// ---- The wheels ---------------------------------------------------------------------
const hubOf=r=>r+2.5
function wheelStill({r=16,name='HUDSON EYE',c=blue}){
 const S=new Still(),y=hubOf(r),z=1.95,large=r>10,w=large?.62:.4,x=r*.46;both(s=>{both(q=>{S.b(q*x,-.3,s*(z+.7),1.6,.62,1.6,concrete,plain);S.rod([q*x,.25,s*(z+.7)],[0,y,s*z],w,white);S.rod([q*x*.52,.25+(y-.25)*.48,s*(z+.36)],[0,.25+(y-.25)*.48,s*(z+.36)],w*.55,large?cyan:0x6fbf5a)})});
 S.b(0,y-w*.7,0,w*1.4,w*1.4,z*2+.9,c,metal);both(s=>{disc(S,0,y,s*(z+.55),w*1.5,.16,large?white:gold,metal);disc(S,0,y,s*(z+.64),w*.9,.12,large?cyan:pink,lamp)});slabs(S,-5.4,5.4,-1.6,large?5:4,.3,large?0x8d979c:0x9c8a68)
 if(large){ // a glass hall behind, with the machinery in it
  S.b(0,-.1,-4,10.4,.3,2.6,0x8d979c,plain);both(s=>{S.b(s*5.1,.2,-4,.16,3.2,2.6,white,metal);S.b(s*2.6,.2,-5.24,4.9,3.2,.1,0xa9d3e0,glass);S.b(s*2.6,.2,-2.76,4.9,3.2,.1,0xa9d3e0,glass);S.b(s*2,.2,-4,1.6,1.5,1.3,blue,metal);S.b(s*2,1.7,-4,.9,.6,.9,steel,metal)});S.b(0,.2,-4,.16,3.2,2.6,white,metal);S.b(0,3.4,-4,11,.22,3.1,white,metal);S.b(0,3.62,-4,10,.05,.1,cyan,lamp)
 }else for(let i=0;i<9;i++){const X=-4.8+i*1.2;S.b(X,-.1,-2.7,.9,.45,.9,0x5b4632,plain);S.b(X,.3,-2.7,.1,.7+i%3*.25,.1,0x4f8a46,8);for(const [a,b] of [[0,.2],[.2,0],[-.2,0],[0,-.2]])S.b(X+a,1+i%3*.25+b,-2.7,.24,.24,.16,gay[i%6],8);S.b(X,1+i%3*.25,-2.64,.2,.2,.16,bulb,8)}
 front(S,large?5:4,name,c,large?5:3,large?'eye':'garden');return S
}
function wheelMoving({r=16,n=16,c=blue}){
 const M=new Moving(),z=1.45,large=r>10,at=(k,R)=>{const a=k/n*Math.PI*2;return [Math.sin(a)*R,-Math.cos(a)*R]}
 for(let k=0;k<n;k++)M.group(1,k,{},f=>{const A=[0,-r],[bx,by]=at(1,r),[mx,my]=at(.5,r*.995),I=[0,-r*.66],[ix,iy]=at(1,r*.66),w=large?.2:.15,rim=large?white:gay[k%6];both(s=>{f.rod([A[0],A[1],s*z],[mx,my,s*z],w,rim);f.rod([mx,my,s*z],[bx,by,s*z],w,rim);f.rod([I[0],I[1],s*z],[ix,iy,s*z],w*.7,large?c:white);f.rod([0,-.3,s*(z+.2)],[A[0],A[1],s*z],w*.6,white)
   if(large){const [jx,jy]=at(.5,r*.66);f.rod([A[0],A[1],s*z],[jx,jy,s*z],.1,c);f.rod([bx,by,s*z],[jx,jy,s*z],.1,c);for(let i=0;i<5;i++)f.b(0,-r*(.2+i*.15),s*(z+.2-.2*(.2+i*.15)+.09),.14,.14,.08,i%2?cyan:0xb78af0,lamp);f.b(mx,my-.1,s*(z+.13),.18,.18,.08,cyan,lamp);f.b(0,-r-.1,s*(z+.13),.18,.18,.08,0xff5a8a,lamp)}
   else{const [px,py]=at(.5,r*.5);f.b(px,py-.45,s*(z+.02),.9,.9,.08,k%2?pink:gold);f.b(mx,my-.1,s*(z+.13),.16,.16,.08,bulb,lamp)}});f.rod([0,-r,-z],[0,-r,z],w*.8,steel)})
 for(let k=0;k<n;k++){const p=gay[k%6];M.group(2,k,{car:k,needs:k,hull:[[0,-1.15,0],[.95,1.1,.72]]},f=>{f.b(0,-.2,0,.12,.24,1.5,steel,metal);
  if(large){ // a cabin, glass all round
   f.b(0,-.36,0,1.5,.16,1.1,white,metal);f.b(0,-.48,0,1.9,.13,1.44,white,metal);f.b(0,-.5,.7,.7,.06,.05,cyan,lamp);f.b(0,-2.2,0,1.9,.16,1.44,c,metal);f.b(0,-2.34,0,1.4,.15,1,white,metal)
   both(s=>{f.b(0,-2.04,s*.69,1.84,.5,.05,white,metal);f.b(0,-1.54,s*.7,1.8,1.06,.03,0xa9d3e0,glass);f.b(s*.93,-2.04,0,.05,.5,1.36,white,metal);f.b(s*.94,-1.54,0,.03,1.06,1.3,0xa9d3e0,glass);both(q=>f.b(s*.91,-2.04,q*.68,.09,1.6,.09,white,metal));f.b(s*.6,-1.72,0,.46,.1,1.26,navy);f.b(s*.84,-1.62,0,.08,.5,1.26,navy)})
  }else{ // a tub under a parasol, no two alike side by side
   f.b(0,-2.16,0,1.5,.12,1.1,p,metal);both(s=>{f.b(0,-2.04,s*.64,1.3,.56,.08,p,metal);f.b(s*.86,-2.04,0,.08,.56,.9,p,metal);both(q=>f.b(s*.72,-2.04,q*.53,.26,.54,.2,tint(p,10),metal));f.b(0,-1.9,s*.69,.34,.3,.04,white);f.b(s*.6,-1.72,0,.46,.1,1.1,deck)});f.b(0,-2.04,0,.07,1.7,.07,white,metal);f.b(0,-.62,0,1.9,.12,1.1,p);f.b(0,-.62,0,1.1,.13,1.5,white);f.b(0,-.5,0,1.2,.14,.8,white);f.b(0,-.37,0,.6,.14,.4,p)}})}
 both(s=>both(q=>M.seat(s*.58,-1.6,q*.32,s<0?0:1)));return M
}
// ---- The swing ships ------------------------------------------------------------------
const shipHigh=9.4
function shipStill({name='THE GALLEON',c=red,norse=false}){
 const S=new Still(),y=shipHigh,z=2.1,wood_=norse?0x5d4330:timber;both(s=>both(q=>{S.b(q*4.6,-.3,s*(z+.5),1.3,.6,1.3,concrete,plain);S.rod([q*4.6,.2,s*(z+.5)],[0,y,s*z],.5,wood_,{mat:wood});S.rod([q*2.5,.2+(y-.2)*.46,s*(z+.28)],[0,.2+(y-.2)*.46,s*(z+.28)],.3,wood_,{mat:wood})}));S.b(0,y-.3,0,.6,.6,z*2+.7,norse?0x3b2a1c:gold,norse?wood:metal)
 if(norse){both(s=>{for(const q of [-1,1])S.rod([0,y,s*z],[q*1.1,y+2.3,s*z],.34,wood_,{mat:wood});disc(S,0,y,s*(z+.44),.75,.14,red);S.b(0,y-.75,s*(z+.52),.14,1.5,.08,bone);S.b(0,y-.07,s*(z+.53),1.5,.14,.08,bone);disc(S,0,y,s*(z+.58),.24,.14,steel,metal)})
  // The hall at the back of the shore, turf on its roof, and stones with a light between.
  for(let i=0;i<7;i++){const X=-7+i*2;S.b(X+1,-.1,-4.9,2,2,.5,tint(0x6b4a2e,i%2*-8));for(let k=0;k<3;k++)S.b(X+1,1.9+k*.5,-4.9+.1*k,2.02,.52,1.5-k*.45,tint(0x5d7a3c,(i+k)%2*6),8);disc(S,X+1,1.15,-4.58,.5,.14,[red,gold,teal,bone][i%4]);S.b(X+1,1.02,-4.5,.26,.26,.1,steel,metal)}both(s=>{S.rod([s*7.1,1.8,-4.9],[s*7.1+.9,4.4,-4.9],.24,timber,{mat:wood});S.rod([s*7.1,1.8,-4.9],[s*7.1-.9,4.4,-4.9],.24,timber,{mat:wood});S.b(s*8.3,-.2,-3.2,.9,2.5,.6,0x8d8a80,plain);flame(S,s*6.9,-.05,-3.3)})}
 else{both(s=>{disc(S,0,y,s*(z+.44),.8,.14,0x15171a);skull(S,0,y-.3,s*(z+.52),1.3)})
  // A wreck on the beach, its ribs showing, gold in the sand and palms over it.
  for(let i=0;i<5;i++){const X=-6.6+i*1.5;S.b(X,-.1,-4.4,1.5,.4+.16*(i%2),1.9,0xd9c48e,plain);const h=2.6-Math.abs(i-2)*.45;both(q=>S.rod([X,.2,-4.4],[X,h,-4.4+q*1],.2,tar,{mat:wood}))}S.b(-3.6,.2,-4.4,7,.24,.3,tar);for(let i=0;i<3;i++)S.b(2.2+i*1.9,-.1,-4.4,1.9,.36+.12*i,2,0xd9c48e,plain);S.b(3.6,.3,-4.2,1.1,.55,.7,timber);S.b(3.6,.84,-4.45,1.1,.5,.16,timber);S.b(3.6,.8,-4.2,.95,.16,.55,gold,metal);S.b(4.6,.35,-3.9,.3,.1,.3,gold,metal);palm(S,6.6,-4.5,4.6);palm(S,-8,-4.4,5.4)}
 // Waves along the foot of it.
 for(let i=0;i<15;i++){const X=-7+i,h=.34+.26*(.5+.5*Math.sin(i*1.9));S.b(X,-.1,-2.9,1,h+.1,.5,tint(0x2f7fa8,i%3*8),plain);S.b(X,h,-2.9,.6,.1,.34,white,plain)}
 slabs(S,-5.2,5.2,1.6,4.6,.5,norse?0x6f5238:0xa98a5f);S.b(0,-.1,4.85,10,.3,.5,norse?0x6f5238:0xa98a5f);front(S,5.1,name,c,3,norse?'viking':'pirate');return S
}
function shipMoving({c=red,norse=false}){
 const M=new Moving(),L=8.2,t=norse?0x5d4330:0x6b3f24;both(s=>both(q=>M.group(0,0,{},f=>{f.rod([0,-.1,s*1.25],[q*3.6,-L+1.5,s*1.02],.17,norse?0x3b2a1c:gold,norse?wood:metal);if(!norse)f.b(q*1.9,-L*.44,s*1.15,.2,.2,.1,bulb,lamp);else for(let i=1;i<4;i++)f.b(q*3.6*i/4,-.1+(-L+1.6)*i/4-.1,s*(1.25-.06*i),.26,.24,.26,bone)})))
 M.group(0,0,{car:0,needs:-2,hull:[[0,-L+.75,0],[5,1.05,1.1]]},f=>{const up=x=>(norse?.040:.032)*x*x
  for(let i=-5;i<=5;i++){const y=-L+.032*i*i,w=1.02-.035*Math.abs(i);f.b(i*.92,y-.22,0,.94,.3,1.3-.05*Math.abs(i),t);both(s=>{f.b(i*.92,y,s*w,.94,.3,.12,tint(t,10));f.b(i*.92,y+.3,s*w,.94,.32,.12,tint(t,norse?-6:16));f.b(i*.92,y+.62,s*w,.96,.12,.17,norse?0x3b2a1c:gold)
    if(norse){if(Math.abs(i)<5){const k=[red,gold,teal,bone][(i+8)%4];f.b(i*.92,y+.1,s*(w+.11),.5,.74,.07,k);f.b(i*.92,y+.22,s*(w+.11),.74,.5,.07,k);f.b(i*.92,y+.37,s*(w+.16),.2,.2,.07,steel,metal)}}
    else if(i%2){f.b(i*.92,y+.14,s*(w+.07),.4,.38,.05,ink);f.rod([i*.92,y+.33,s*(w+.02)],[i*.92,y+.33,s*(w+.34)],.15,0x2b2f33)}});f.b(i*.92,y+.06,0,.94,.06,1.9-.07*Math.abs(i),tint(deck,6))}
  if(norse){both(q=>{ // a dragon's neck and head one way, its curled tail the other
    f.rod([q*4.9,-L+.8,0],[q*5.7,-L+2.2,0],.52,t,wood);f.rod([q*5.7,-L+2.2,0],[q*5.5,-L+3.3,0],.42,t,wood);if(q>0){f.b(5.85,-L+3.2,0,1.1,.42,.46,t);f.b(6.1,-L+2.98,0,.7,.18,.36,t);f.b(6.35,-L+3.14,0,.3,.08,.3,bone);both(s=>{f.b(5.7,-L+3.46,s*.2,.16,.16,.12,0xffb02a,lamp);f.rod([5.4,-L+3.55,s*.14],[4.95,-L+4,s*.24],.12,bone,wood)})}else{f.rod([-5.5,-L+3.3,0],[-4.9,-L+3.7,0],.32,t,wood);f.rod([-4.9,-L+3.7,0],[-4.6,-L+3.2,0],.24,t,wood)}for(let i=0;i<4;i++)f.b(q*(5.15+i*.16),-L+1.2+i*.5,0,.5,.1,.56,gold)})
   f.b(0,-L+.1,0,.24,6.3,.24,0x3b2a1c);f.b(0,-L+5.9,0,.16,.16,2.3,0x3b2a1c);for(let i=0;i<6;i++)f.b(.1,-L+3,-.95+i*.38,.06,2.9,.38,i%2?bone:red)}
  else{both(q=>{f.b(q*5.1,-L+.72,0,.5,1.5,.7,t)});for(let i=0;i<3;i++)f.b(-4.9-i*.14,-L+1.5+i*.55,0,1.1+i*.2,.55,1.5-i*.06,i%2?c:t);for(const s of [-.4,0,.4])f.b(-5.62,-L+1.75,s,.08,.34,.26,0xffc45a,lamp);f.b(-5.3,-L+3.15,0,1.4,.1,1.5,gold);f.b(-5.7,-L+3.25,0,.24,.4,.24,0xffb44a,lamp)
   f.rod([5,-L+1.9,0],[6.9,-L+3,0],.2,0x8a6b47,wood);f.b(5.5,-L+1.1,0,.3,1,.34,gold);f.b(5.62,-L+2,0,.3,.34,.28,0xf2c9a0);f.b(5.56,-L+2.3,0,.36,.16,.34,0x8a3c1e);f.b(0,-L+.1,0,.26,6.6,.26,0x8a6b47);for(const [y,h,w] of [[2.7,2,2.1],[4.9,1.4,1.5]]){f.b(.12,-L+y,0,.07,h,w,bone);f.b(.22,-L+y+h*.25,0,.07,h*.5,w*.9,bone);f.b(0,-L+y+h,0,.14,.14,w+.3,0x8a6b47)}f.b(.27,-L+3.3,0,.05,.7,.8,ink)}
  for(const x of [1.15,2.07,2.99,3.91])both(q=>{const y=-L+.14+.032*(x/.92)**2;f.b(q*x,y+.3,0,.42,.1,1.8,norse?0x8a6b47:c);f.b(q*(x+.24),y+.36,0,.08,.66,1.8,norse?0x8a6b47:c);f.b(q*(x-.36),y+.86,0,.06,.06,1.8,steel,metal)});void up})
 for(const x of [1.15,2.07,2.99,3.91])both(q=>{for(const z of [-.6,0,.6])M.seat(q*x,-L+.56+.032*(x/.92)**2,z,q>0?1:0)});return M
}
// ---- Round and round --------------------------------------------------------------------
function gallopersStill(){const S=new Still();round(S,7.4,.24,0x9c2f36);S.b(0,.24,0,1.9,4.6,1.9,white)
 // The organ in the middle: pipes, painted panels and gold.
 for(let i=0;i<4;i++)S.b(0,.5+i*1.1,0,2,.5,2,gay[i]);for(let t=0;t<4;t++){const turn=(x,z)=>t===0?[x,z]:t===1?[z,-x]:t===2?[-x,-z]:[-z,x];for(let i=0;i<5;i++){const [x,z]=turn(-.72+i*.36,1.06);S.b(x,1.2,z,.2,1.9-.3*Math.abs(i-2),.2,gold,metal)}const [x,z]=turn(0,1.04);S.b(x,3.4,z,t%2?.1:1.5,.7,t%2?1.5:.1,t%2?pink:teal);S.b(x*1.03,3.55,z*1.03,t%2?.1:.9,.4,t%2?.9:.1,white)}
 S.b(0,4.84,0,.7,1.1,.7,gold,metal);S.b(0,5.9,0,2.2,.5,2.2,red);S.b(0,6.4,0,1.5,.5,1.5,white);S.b(0,6.9,0,.8,.5,.8,red);S.b(0,7.4,0,.34,.34,.34,gold,metal);S.b(0,7.7,0,.07,1.5,.07,steel,metal);S.b(.5,8.5,0,1,.6,.05,pink);front(S,7.4,'GALLOPERS',pink);return S}
function gallopersMoving(){
 const M=new Moving(),n=12,a=Math.PI/n,R=6.4,T=Math.tan(a);for(let k=0;k<n;k++)M.group(1,k,{},f=>{
  const c=k%2?white:red;for(const [r0,r1] of [[1.5,3.2],[3.2,4.8],[4.8,R]])f.b((r0+r1)/2,.3,0,r1-r0,.12,2*r1*T-.01,tint(0xb98d58,(k%2)*6));
  for(const [r0,r1] of [[1,2.8],[2.8,4.6],[4.6,R+.1]])f.b((r0+r1)/2,5.45-.27*(r0+r1)/2,0,r1-r0+.05,.14,2*r1*T+.03,c);f.b(R+.1,3.35,0,.14,.72,2*(R+.1)*T,k%2?gold:pink);both(s=>f.b(R+.2,3.6,s*.85,.1,.2,.2,bulb,lamp));f.b(R+.2,3.45,0,.08,.5,.6,0xbfd6e0,glass);f.b(2.1,.42,0,.05,3.4,2*2.1*T,k%2?0xbfd6e0:gold,glass)})
 for(let k=0;k<24;k++){const c=[white,0x5b3a24,ink,0xb98d58,0xd9cdb8,0x7c4a2a][k%6],s=gay[(k+2)%6];M.group(2,k,{car:k,needs:k>>1,hull:[[0,1.35,0],[.8,.6,.3]]},f=>{
  f.rod([0,.1,0],[0,3.2,0],.07,gold);f.b(0,1,0,1.16,.5,.4,c);f.b(-.5,1.06,0,.3,.5,.42,tint(c,6));f.rod([.46,1.35,0],[.84,1.92,0],.26,c,wood,.2);f.b(.98,1.84,0,.44,.2,.18,c);f.b(.84,2.04,0,.08,.14,.16,c);f.rod([.36,1.5,0],[.68,2.08,0],.1,gold,wood,.07)
  both(q=>{f.rod([.44,1.06,q*.14],[.78,.72,q*.14],.12,c,wood);f.rod([.78,.72,q*.14],[.6,.5,q*.14],.1,c,wood);f.rod([-.52,1.1,q*.14],[-.78,.72,q*.14],.13,c,wood);f.rod([-.78,.72,q*.14],[-.98,.5,q*.14],.1,c,wood)});f.rod([-.64,1.48,0],[-.94,1,0],.1,gold,wood)
  f.b(-.02,1.46,0,.56,.1,.44,s);f.b(-.28,1.52,0,.08,.14,.36,gold)})}
 M.seat(-.02,1.55,0,0,1);return M
}
const mast=9
// A storm over a farm: the cloud goes round, and the chairs hang out of it.
function chairsStill(){const S=new Still(),storm=[0x6d6f78,0x85858c,0x595c66];round(S,6.2,.22,0xb08a52);S.b(0,.22,0,1.7,mast-.6,1.7,0x4f525c,metal)
 for(let i=0;i<22;i++){const u=i/21,a=i*.82,R=.55+1.15*u*u,y=.4+u*(mast-1.7);S.b(Math.cos(a)*R*.5,y,Math.sin(a)*R*.5,1.7+R*.9,.34,1.7+R*.9,storm[i%3],plain);S.b(Math.cos(a)*(1+R*.55),y+.08,Math.sin(a)*(1+R*.55),.7,.24,.7,tint(storm[(i+1)%3],14),plain)}
 // What it has picked up so far: a fence, a wheel, somebody's shed, and a windpump still standing.
 S.b(0,.22,0,3,.5,3,0x9c7440);for(const [x,z,w,d] of [[-7.6,-6.6,3.2,.12],[7.4,-6.8,3,.12]]){for(const k of [-1,0,1])S.b(x+k*w*.42,-.1,z,.14,1.3+k*.1,.14,bone);for(const y of [.5,.95])S.b(x,y,z,w,.14,.1,bone)}
 both(s=>both(q=>S.rod([8.2+s*.9,0,-8.2+q*.9],[8.2+s*.2,6.4,-8.2+q*.2],.16,0x8d5a34,{mat:wood})));S.b(8.2,3.2,-8.2,1.1,.12,1.1,0x8d5a34);S.b(8.2,6.3,-8.2,.6,.3,.9,steel,metal);for(let k=0;k<8;k++){const a=k/8*Math.PI*2;S.rod([8.2,6.45,-7.7],[8.2+Math.cos(a)*1.4,6.45+Math.sin(a)*1.4,-7.7],.22,k%2?bone:red)}S.b(8.2,6.3,-8.95,.08,.7,.8,red,metal)
 S.b(-8,-.1,-8.3,2.2,1.8,1.6,0xa5342a);S.b(-8.15,1.7,-8.3,2.5,.16,1.9,0x5a6068);S.b(-7.7,1.86,-8.3,1.9,.3,.7,0x5a6068);S.b(-8,.0,-7.48,.8,1.4,.06,bone);hoop(S,-5.9,.75,-8.2,.7,10,.12,0x5a3a22);S.b(-5.9,.69,-8.2,1.4,.12,.1,0x5a3a22);S.b(-5.9,0,-8.2,.12,1.45,.1,0x5a3a22)
 front(S,9.6,'THE TWISTER',0x8a4a2a,3,'west');return S}
function chairsMoving(){
 const M=new Moving(),n=12,T=Math.tan(Math.PI/n),R=5.6,storm=[0x6d6f78,0x8b8c94,0x5d606a,0x9b9ca3];for(let k=0;k<n;k++)M.group(1,k,{},f=>{for(const [i,[r0,r1]] of [[.6,2.6],[2.6,4.4],[4.4,R]].entries())f.b((r0+r1)/2,1.25-.17*(r0+r1)/2,0,r1-r0+.05,.3,2*r1*T+.03,storm[(k+i)%4],plain)
   // Lumps of cloud, and lightning along the edge.
   f.b(R-.1,-.35,0,.9,.9,2*R*T+.02,storm[(k+1)%4],plain);f.b(R+.1+.2*(k%2),-.1+.16*(k%3),.5,.8,.8,1.2,storm[(k+2)%4],plain);f.b(3.6,.9+.2*(k%2),-.2,1.5,.7,1.2,storm[(k+3)%4],plain);f.b(1.9,1.2,0,1.3,.8+.25*(k%3),1,storm[k%4],plain);f.rod([.8,-.3,0],[R-.1,.15,0],.12,steel)
   if(k%2){f.rod([R+.5,.1,.1],[R+.62,-.35,-.25],.1,bulb,lamp);f.rod([R+.62,-.35,-.25],[R+.56,-.5,.15],.1,bulb,lamp);f.rod([R+.56,-.5,.15],[R+.66,-1.05,-.2],.08,bulb,lamp)}else f.b(R+.5,-.3,0,.1,.2,.2,0xbfd8ff,lamp)
   if(k===2){ // a cow, which was not asked
    f.b(4.2,1.55,0,1.5,.75,.7,bone);f.b(4.4,1.62,.02,.6,.5,.74,ink);f.b(3.7,1.9,0,.4,.42,.73,ink);f.b(5.1,1.9,0,.6,.5,.44,bone);f.b(5.4,1.9,0,.26,.3,.4,0xe8a8a0);both(s=>{f.b(5,2.38,s*.2,.1,.2,.1,pale);both(q=>f.rod([4.2+q*.55,1.6,s*.24],[4.2+q*.95,1.25,s*.4],.16,q>0?ink:bone,wood))})}
   if(k===7){f.b(4.3,1.3,0,1.6,.14,.3,bone);f.b(4.3,1.2,.5,.3,.14,1.4,bone);f.b(4.9,1.4,-.2,.7,.5,.7,red,metal)}})
 for(let k=0;k<24;k++)M.group(2,k,{car:k,needs:k>>1,hull:[[0,.35,0],[.32,.5,.32]]},f=>{const c=[0x8a4a2a,0xb5834f,red,0x5a3a22][k%4];both(s=>{f.rod([-.16,.52,s*.25],[-.02,5,s*.12],.035,steel);f.rod([.2,.1,s*.25],[-.04,1.6,s*.21],.03,steel)});f.b(0,-.06,0,.46,.09,.5,c);f.b(-.23,0,0,.07,.56,.5,c);f.b(-.28,.16,0,.05,.24,.3,bone);f.b(.24,.3,0,.05,.05,.52,0x5a3a22);both(s=>f.b(0,.24,s*.26,.44,.05,.05,0x5a3a22))})
 M.seat(0,.06,0,0);return M
}
export const towerHigh=31
function towerStill(){
 const S=new Still(),H=towerHigh,r=.8;S.b(0,-.3,0,4,.6,4,concrete,plain);for(let y=.3;y<H-.01;y+=2.2){const h=Math.min(2.2,H-y),i=Math.round(y/2.2),c=i%4===3?red:white;both(s=>both(q=>S.b(s*r,y,q*r,.24,h+.002,.24,c,metal)));both(s=>{S.b(0,y+h-.16,s*r,2*r,.16,.14,c,metal);S.b(s*r,y+h-.16,0,.14,.16,2*r,c,metal)});both(s=>S.rod([-r,y,s*r],[r,y+h,s*r],.13,steel))
  // The body of the rocket, up inside the frame.
  S.b(0,y,0,1.2,h+.002,1.2,i%4===3?red:0xe8ebee,metal);if(i%3===1)both(s=>S.b(0,y+.7,s*.61,.5,.5,.05,cyan,lamp))}
 S.b(0,H,0,2.6,.5,2.6,steel,metal);for(let i=0;i<7;i++){const w=2.1-i*.27-(i>3?.06*(i-3):0);S.b(0,H+.5+i*.9,0,w,.9,w*.8,i<2?white:red,metal);S.b(0,H+.5+i*.9,0,w*.8,.9,w,i<2?white:red,metal)}S.b(0,H+6.8,0,.12,1.8,.12,steel,metal);S.b(0,H+8.6,0,.3,.3,.3,0xff3b2a,lamp);both(s=>{S.b(0,H+1.2,s*1.06,.7,.7,.08,cyan,lamp);both(q=>{S.b(s*1.5,H+.5,q*.0,1.1,.5,.16,red,metal);S.b(0,H+.5,s*1.5,.16,.5,1.1,red,metal);S.b(s*1.2,H+.5,q*1.2,.2,.24,.2,0xff3b2a,lamp)})})
 // Scorched concrete, hazard stripes, fuel tanks and dishes.
 const pad=(...v)=>slabs(S,...v,.28,0x6f757a,plain);pad(-4.4,4.4,1.9,5);pad(-4.4,4.4,-4,-1.9);both(s=>pad(s<0?-4.4:1.9,s<0?-1.9:4.4,-1.9,1.9));for(let i=0;i<8;i++)both(s=>S.b(-3.85+i*1.1,.27,s*2.25+(s>0?.0:0),1.1,.03,.3,i%2?ink:gold,plain));both(s=>{S.b(s*3.4,.28,-3.5,1.1,3.4,1.1,white,metal);S.b(s*3.4,3.68,-3.5,.8,.4,.8,white,metal);S.b(s*3.4,1.7,-3.5,1.16,.3,1.16,s>0?red:blue,metal);S.rod([s*3.4,.9,-3.5],[s*.6,.9,-1],.14,steel);S.b(s*1.5,.28,-3.6,.14,1.6,.14,steel,metal);S.rod([s*1.5,1.8,-3.6],[s*1.9,2.4,-3.2],.9,0xdfe6ee)})
 front(S,5,'SKY DROP',red,5,'rocket');return S
}
function towerMoving(){
 const M=new Moving();M.group(0,0,{car:0,hull:[[0,1,0],[1.9,1,1.9]]},f=>{both(s=>{f.b(s*1.2,.3,0,.34,1.5,2.7,0xe8ebee,metal);f.b(0,.3,s*1.2,2.1,1.5,.34,0xe8ebee,metal);both(q=>{f.b(s*1.3,.1,q*1.3,.34,2.2,.34,red,metal);f.b(s*1.3,-.06,q*1.3,.24,.18,.24,0xffa03a,lamp)});f.b(s*1.2,1.8,0,.4,.14,2.8,navy,metal);f.b(0,1.8,s*1.2,2.8,.14,.4,navy,metal);for(const q of [-.8,0,.8]){f.b(s*1.62,.34,q,.5,.12,.5,ink);f.b(s*1.42,.46,q,.1,.9,.5,red);f.b(q,.34,s*1.62,.5,.12,.5,ink);f.b(q,.46,s*1.42,.5,.9,.1,red);f.b(s*1.2,1.94,q,.14,.14,.14,bulb,lamp);f.b(q,1.94,s*1.2,.14,.14,.14,bulb,lamp)}})})
 both(s=>{for(const q of [-.8,0,.8]){M.seat(s*1.64,.46,q,s>0?0:1,2);M.seat(q,.46,s*1.64,s>0?2:3,2)}});return M
}
// Out among the planets: ribs over the top in place of a roof, and saucers to sit in.
function waltzerStill(){const S=new Still(),N=10,violet=0xb78af0;round(S,7.8,.2,0x232a52);S.b(0,.2,0,1.6,1.1,1.6,night,metal);S.b(0,1.3,0,.5,4.9,.5,white,metal)
 for(let k=0;k<N;k++){const a=(k+.5)/N*Math.PI*2,x=Math.sin(a),z=Math.cos(a),c=k%2?white:0x8f97c8;S.b(x*7.3,.2,z*7.3,.34,3.2,.34,c,metal);let p=[x*7.3,3.3,z*7.3];for(const [r,y] of [[6.6,4.9],[4.9,6],[2.6,6.6],[0,6.8]]){const q=[x*r,y,z*r];S.rod(p,q,.24,c);p=q}const b=(k+1.5)/N*Math.PI*2;S.rod([x*7.3,3.4,z*7.3],[Math.sin(b)*7.3,3.4,Math.cos(b)*7.3],.16,k%2?cyan:0xff3b9a,{mat:lamp});S.rod([x*4.9,6,z*4.9],[Math.sin(b)*4.9,6,Math.cos(b)*4.9],.1,violet,{mat:lamp})}
 // A planet with its ring on top, and a smaller one and a moon out on arms.
 disc(S,0,8,0,1.3,1.5,0xf09a4a,plain);S.b(0,7.3,0,1.5,1.4,2.6,0xe08538,plain);S.b(0,7.7,0,2.64,.3,1.9,0xffc27a,plain);for(let k=0;k<14;k++){const a=k/14*Math.PI*2,b=(k+1)/14*Math.PI*2,P=t=>[Math.cos(t)*2.3,8+Math.cos(t)*.6,Math.sin(t)*2.3];S.rod(P(a),P(b),.2,gold)}both(s=>S.rod([s*1.1,8,0],[s*2.25,8+s*.58,0],.1,gold))
 S.rod([0,6.6,0],[-4.6,7.9,-2],.12,steel);disc(S,-4.6,8.1,-2,.7,1,0x4aa0d8,plain);S.rod([0,6.6,0],[4.4,7.4,2.4],.12,steel);disc(S,4.4,7.6,2.4,.45,.7,0xd8dadf,plain)
 // Night sky round the back.
 for(let i=0;i<9;i++){const X=-6+i*1.5,d=Math.sqrt(Math.max(0,8.2**2-X*X));S.b(X,-.1,-d,1.52,2.9,.2,night,metal);S.b(X,2.8,-d,1.52,.1,.26,cyan,lamp);for(let k=0;k<3;k++)S.b(X-.5+(i*5+k*7)%10*.11,.5+(i*3+k*5)%9*.24,-d+.12,.1,.1,.05,k?white:bulb,lamp)}
 front(S,7.9,'GALAXY WALTZER',0x5b3fa0,3,'space');return S}
function waltzerMoving(){const M=new Moving(),n=8,T=Math.tan(Math.PI/n);for(let k=0;k<n;k++)M.group(1,k,{},f=>{for(const [i,[r0,r1]] of [[1,2.8],[2.8,4.6],[4.6,6.3]].entries())f.b((r0+r1)/2,.24,0,r1-r0,.1,2*r1*T-.02,(k+i)%2?0x2b3470:0x3d2f7a);f.b(6.2,.3,0,.08,.06,3.6,k%2?cyan:0xff3b9a,lamp);f.b(2,.3,0,.08,.06,1.2,violet_,lamp)})
 for(let k=0;k<n;k++){const c=[0xdfe6ee,0x6ad08a,0xff7ab0,0x6ab8ff,0xf0c04a,0xb78af0,0xff8a5a,0x58d0c8][k];M.group(2,k,{car:k,needs:k,hull:[[0,.6,0],[.95,.6,.95]]},f=>{ // a saucer, its shell half closed behind
   f.b(0,0,0,1.5,.12,1.5,ink,metal);for(const [w,d] of [[2,1],[1,2],[1.6,1.6]])f.b(0,.1,0,w,.14,d,0xaab4c0,metal);const P=(t,r,y)=>[Math.cos(t)*r,y,Math.sin(t)*r];for(let i=0;i<8;i++){const a=.75+i*(2*Math.PI-1.5)/8,b=.75+(i+1)*(2*Math.PI-1.5)/8,h=i>1&&i<6?1:0;f.rod(P(a,.92,.42),P(b,.92,.42),.16,c,metal,.46);f.rod(P(a,.9,.84),P(b,.9,.84),.14,c,metal,.36);if(h)f.rod(P(a,.84,1.18),P(b,.84,1.18),.12,tint(c,14),metal,.34);if(i%2)f.b(Math.cos(a)*1,.3,Math.sin(a)*1,.12,.12,.12,i%4===1?bulb:cyan,lamp)}
   f.b(-.46,.12,0,.5,.34,1.3,night);f.b(-.72,.4,0,.12,.7,1.1,night);f.b(.34,.86,0,.07,.07,1.5,bulb,metal);f.rod([-.88,1.3,0],[-1,1.85,0],.05,steel);f.b(-1,1.84,0,.14,.14,.14,0xff3b6a,lamp)})}
 for(const z of [-.48,0,.48])M.seat(-.4,.48,z,0);return M}
const violet_=0xb78af0
export const rink=[9.2,5.6]
// A barn with its sides open, and bulls to ride at one another in.
function dodgemStill(){const S=new Still(),[a,b]=rink,barn=0xa5342a,W=2*a+1.6;slabs(S,-a-.5,a+.5,-b-.5,b+.5,.2,0x5a4a3a,metal);both(s=>{S.b(0,.2,s*(b+.35),2*a+1,.34,.3,0x8d5a34);for(let i=0;i<6;i++)if(s<0||(i!==1&&i!==4))S.b(-a+(i+.5)*a/3,.54,s*(b+.35),a/3-.1,.5,.08,i%2?bone:barn);S.b(s*(a+.35),.2,0,.3,.34,2*b+1,0x8d5a34);S.b(s*(a+.35),.54,0,.08,.5,2*b,barn)})
 for(const x of [-a,-a/3,a/3,a])both(s=>{S.b(x,.2,s*(b+.35),.3,3.5,.3,bone);if(Math.abs(x)<a)both(q=>S.rod([x,2.7,s*(b+.35)],[x+q*.9,3.6,s*(b+.35)],.16,bone,{mat:wood}))})
 for(let i=0;i<6;i++)S.b(-a-.6+(i+.5)*(2*a+1.2)/6,3.5,0,(2*a+1.2)/6,.06,2*b+1,tint(steel,i%2*6),metal)
 // The roof: steep, then shallow, as on any barn in a story, with boards at both ends.
 for(let i=0;i<7;i++){const d=[1,.95,.9,.84,.64,.42,.18][i]*(2*b+1.4);for(let k=0;k<6;k++)S.b(-W/2+(k+.5)*W/6,3.56+i*.42,0,W/6,.43,d,tint(0x5a6068,(i*5+k*3)%4*5),metal);both(s=>{S.b(s*(W/2+.04),3.56+i*.42,0,.12,.43,d-.3,barn);both(q=>S.b(s*(W/2+.06),3.56+i*.42,q*(d/2-.1),.16,.43,.24,bone))})}
 both(s=>{S.b(s*(W/2+.12),3.8,0,.1,1.5,1.7,bone);S.b(s*(W/2+.16),3.95,0,.1,1.2,1.4,tar);S.b(s*(W/2+.16),3.95,0,.16,.5,1.1,0xd8b25a,1);S.b(s*5,6.5,0,1,.9,1,barn);S.b(s*5,7.4,0,1.3,.2,1.3,0x5a6068,metal);S.b(s*5,7.6,0,.06,.9,.06,ink,metal);S.b(s*5+.1,8.3,0,.7,.1,.05,gold,metal);S.b(s*5+.3,8.4,0,.3,.34,.05,gold,metal)})
 for(let i=0;i<18;i++)both(s=>S.b(-a+i*2*a/17,3.44,s*(b+.45),.14,.14,.14,i%2?bulb:0xffe9b0,lamp));for(const [x,z] of [[-a-1.1,-4],[-a-1.1,-3],[a+1.1,-4.4],[a+1.1,2]])S.b(x,-.05,z,.75,.75,.95,0xd8b25a,1)
 front(S,b+.5,'RODEO DODGEMS',0xa5342a,3,'barn');return S}
function dodgemMoving(){const M=new Moving(),hides=[[0x6b3f24,bone],[bone,ink],[ink,bone],[0xb5713a,bone],[0x8a8f96,ink]];for(let k=0;k<10;k++){const [c,d]=hides[k%5];M.group(2,k,{car:k,hull:[[0,.5,0],[.95,.45,.62]]},f=>{f.b(0,.06,0,1.84,.2,1.2,ink);f.b(.42,.24,0,.8,.4,1.04,c);f.b(.3,.3,0,.34,.36,1.07,d);f.b(.74,.64,0,.4,.3,.5,c);f.b(.94,.5,0,.24,.36,.46,c);f.b(1.05,.5,0,.1,.2,.36,0xe8a8a0);both(s=>{f.b(-.2,.24,s*.52,1.3,.34,.1,c);f.b(-.1,.28,s*.54,.44,.24,.1,d);f.rod([.72,.88,s*.22],[.78,.98,s*.56],.11,bone,wood);f.rod([.78,.98,s*.56],[.92,1.2,s*.58],.08,bone,wood);f.b(.96,.74,s*.15,.06,.1,.09,0xffb02a,lamp)});f.b(1.1,.44,0,.05,.1,.16,gold,metal);f.b(-.72,.24,0,.3,.56,1.06,c);f.b(-.28,.3,0,.46,.12,.84,0x8a3c1e);f.b(-.53,.42,0,.1,.5,.84,0x8a3c1e);f.rod([.16,.5,0],[0,.78,0],.05,steel);f.b(-.02,.78,0,.06,.28,.28,ink);f.rod([-.84,.6,0],[-.84,3.46,0],.05,steel);f.b(-.84,3.38,0,.3,.08,.12,gold,metal);f.b(-.9,.5,0,.05,.44,.08,d);f.b(-.92,.36,0,.07,.16,.16,ink)})}
 M.seat(-.24,.44,0,0);return M}

// ---- All of them ---------------------------------------------------------------------------
const Comet=1,Wheel=2,Ship=3,Gallopers=4,Chairs=5,Tower=6,Waltzer=7,Dodgems=8
// zf: how far out the front of the deck is. cars and the numbers the engine turns them by.
const list={
 'Coaster station':{type:Comet,rows:9,name:'Hudson Comet',zf:6,high:.36,still:station,moving:coasterCar,cars:8},
 'Ferris wheel':{type:Wheel,rows:5,name:'Hudson Eye',zf:5,high:.3,still:wheelStill,moving:wheelMoving,hub:o=>hubOf(o.r),r:o=>o.r,cars:o=>o.n},
 'Junior wheel':{type:Wheel,name:'Little Wheel',zf:4,high:.3,still:o=>wheelStill({...o,r:6.6,name:'LITTLE WHEEL',c:green}),moving:()=>wheelMoving({r:6.6,n:8,c:green}),hub:()=>hubOf(6.6),r:()=>6.6,cars:8},
 'Swing ship':{type:Ship,name:'The Galleon',zf:5.1,high:.5,still:shipStill,moving:shipMoving,hub:()=>shipHigh,r:()=>8.2,cars:1},
 'Longship':{type:Ship,name:'The Longship',zf:5.1,high:.5,still:()=>shipStill({name:'LONGSHIP',c:0x7a2f24,norse:true}),moving:()=>shipMoving({c:0x7a2f24,norse:true}),hub:()=>shipHigh,r:()=>8.2,cars:1},
 Gallopers:{type:Gallopers,name:'Golden Gallopers',zf:7.4,high:.24,still:gallopersStill,moving:gallopersMoving,hub:()=>4.8,r:()=>5.5,cars:24},
 'Chair swing':{type:Chairs,name:'The Twister',zf:9.6,high:.0,still:chairsStill,moving:chairsMoving,hub:()=>mast-.4,r:()=>5.1,cars:24},
 'Drop tower':{type:Tower,rows:5,name:'Sky Drop',zf:5,high:.28,still:towerStill,moving:towerMoving,hub:()=>towerHigh,r:()=>.8,cars:1},
 Waltzer:{type:Waltzer,name:'Galaxy Waltzer',zf:7.9,high:.2,still:waltzerStill,moving:waltzerMoving,hub:()=>1,r:()=>4.7,cars:8},
 'Dodgem hall':{type:Dodgems,name:'Rodeo Dodgems',zf:6.1,high:.2,still:dodgemStill,moving:dodgemMoving,r:()=>rink[0],hub:()=>rink[1],cars:10}
}
export const rideNames=Object.keys(list)
const defaults={'Ferris wheel':{r:16,n:16}}
export const rideOf=(master,own)=>{const d=list[master];if(!d)return null;const o={...defaults[master],...own},v=x=>typeof x==='function'?x(o):x??0;return {...d,still:d.still(o),moving:d.moving(o),hub:v(d.hub),r:v(d.r),cars:v(d.cars)}}
export const pieceName='Coaster track'
export const pieceOf=own=>coasterPiece(own?.n??0)
// Where people stand in the queue, from the gate back to the arch and beyond, then the
// gate on to the deck, the gate off it, and where they come out.
export function ways_({zf,rows=3}){const {x0,x1,gap}=lane,z=i=>zf+.9+gap*i,q=[];for(let i=0;i<rows;i++)q.push(...i%2?[[x1,z(i)],[x0,z(i)]]:[[x0,z(i)],[x1,z(i)]]);q.push([x1,z(rows-1)+4.6]);return {queue:q,on:[x0,zf-.5],off:[3.6,zf-.5],out:[3.6,zf+1.9+rows*gap]}}

// ---- Around the rides ----------------------------------------------------------------------
const gate=recipe('park gate',false,f=>{const S=new Still();both(s=>{S.b(s*9.5,-.1,0,3.4,7.2,3.4,white);S.b(s*9.5,7.1,0,3.8,.4,3.8,gold,metal);for(let i=0;i<5;i++)S.b(s*9.5,7.5+i*.7,0,3.2-i*.62,.72,3.2-i*.62,i%2?white:red);S.b(s*9.5,11,0,.1,1.8,.1,steel,metal);S.b(s*9.5+.5,12,0,1,.6,.05,blue);S.b(s*9.5,2.2,1.72,1.4,2.4,.08,0x9fc6cc,glass);for(let i=0;i<4;i++)S.b(s*9.5,.3+i*1.7,0,3.5,.2,3.5,gay[i],metal)})
 S.b(0,5.2,0,15.8,1.9,.7,navy,metal);S.b(0,7.1,0,15.8,.24,.9,gold,metal);S.b(0,4.98,0,15.8,.22,.9,gold,metal);S.text('HUDSON LAND',0,5.5,.365,1.25,bulb);for(let i=0;i<33;i++)both(s=>S.b(-7.8+i*15.6/32,s>0?7.34:4.84,.36,.15,.15,.15,i%2?bulb:0xff5a8a,lamp))
 // Four ways through, each with somebody who looks at tickets.
 for(const x of [-7.2,-4.5,-1.6,1.6,4.5,7.2])S.b(x,0,0,.5,1.1,1.7,red,metal);for(const x of [-5.85,0,5.85]){S.b(x+(x?0:0),2.9,0,.1,.0+.1,.1,steel,metal)}
 show(f,S);for(const x of [-4.5,-1.6,1.6,4.5])f.who('guard',x+(x<0?.62:-.62),0,-.2,2,{as:'steward',p:1});f.who('clip',-7.9+.9,0,1.9,2,{as:'officer',p:1})})
const kiosk=recipe('park kiosk',false,(f,{seed=1,title='BURGERS'}={})=>{const S=new Still(),c=gay[seed%6],k=gay[(seed+2)%6];S.b(0,-.05,0,5,.15,3.2,concrete,plain);S.b(0,.1,1.4,4.9,1,.16,c);S.b(0,1.1,1.5,5.1,.08,.5,white);both(s=>{S.b(s*2.4,.1,0,.14,2.6,3,white);S.b(s*2.2,1.18,1.45,.12,1.5,.12,k,metal)});S.b(0,.1,-1.45,4.9,2.6,.12,c);for(let i=0;i<5;i++)S.b(-2+i,.1,-1.53,.5,2.5,.05,i%2?white:k);S.b(0,.1,-1.05,4.4,.95,.6,steel,metal);for(let i=0;i<4;i++)S.b(-1.5+i,1.05,-1.05,.5,.35,.4,[red,gold,white,ink][(i+seed)%4],metal);for(let i=0;i<9;i++)S.b(-2.44+i*.61,2.7-.0,1.0,.61,.12,2,i%2?white:c);S.b(0,2.7,-.6,5,.12,2,white);S.b(0,2.82,.9,4.8,.8,.16,navy,metal);S.text(title,0,3,.99,Math.min(.42,4.3/(title.length*.9)),bulb);for(let i=0;i<11;i++)S.b(-2.3+i*.46,3.64,.9,.1,.1,.1,i%2?bulb:0xff8a5a,lamp)
 for(let i=0;i<3;i++)S.b(-1.9+i*.28,1.18,1.5,.14,.26,.14,[red,gold,green][i]);show(f,S);f.who('serve',-.9,.1,-.75,2,{as:'trader',p:1});f.who('cook',.9,.1,.35,0,{as:'chef',p:1});f.who('serve',1.1,.1,-.75,2,{as:'barista',p:.9})
 for(let i=0;i<4;i++)f.who('wait',-.9+.12*(i%2),0,-2.3-i*.8,0,{p:.95-.12*i});for(let i=0;i<3;i++)f.who('wait',1.1-.1*(i%2),0,-2.3-i*.85,0,{p:.85-.15*i,as:i===1?'child':'civilian'});f.who('chat',2.6,0,-3,3,{p:.7});f.who('chat',1.9,0,-3.1,1,{p:.7})})
const games=recipe('park game stall',false,(f,{seed=1}={})=>{const S=new Still(),c=gay[seed%6],title=['HOOK A DUCK','COCONUTS','HOOPLA','DARTS','TIN CAN ALLEY','RING TOSS'][seed%6];S.b(0,-.05,0,5.4,.15,3.6,deck);for(const [x,z,w,d] of [[0,1.7,5.4,.14],[-2.6,0,.14,3.4],[2.6,0,.14,3.4]])S.b(x,.1,z,w,.95,d,c);S.b(0,1.05,1.7,5.5,.08,.4,white);S.b(0,.1,-1.7,5.4,2.9,.14,tint(c,-20));both(s=>both(q=>S.b(s*2.6,1.05,q*1.7,.14,2,.14,white)));for(let i=0;i<9;i++)S.b(-2.6+(i+.5)*5.4/9-.1,3.0,0,.6,.14,3.9,i%2?white:c);S.b(0,3.14,1.8,5.4,.7,.14,navy,metal);S.text(title,0,3.3,1.88,Math.min(.38,4.9/(title.length*.9)),bulb)
 // Prizes: rows of bears.
 for(let i=0;i<7;i++)for(let k=0;k<2;k++){const t=gay[(i*3+k+seed)%6];S.b(-2.1+i*.7,1.5+k*.68,-1.5,.34,.36,.22,t);S.b(-2.1+i*.7,1.86+k*.68,-1.5,.26,.22,.22,tint(t,16))}for(let i=0;i<5;i++)S.b(-1.6+i*.8,.1,-.5,.3,.9+.1*(i%2),.3,white);for(let i=0;i<5;i++)S.b(-1.6+i*.8,1.0+.1*(i%2),-.5,.22,.22,.22,gold);show(f,S);f.who('serve',.6,.1,-.9,2,{as:'trader',p:1});f.who('browse',-1.4,0,-2.3,0,{p:.95});f.who('play',-2.9,0,-3.6,0,{as:'child',p:.5});f.who('browse',.3,0,-2.3,0,{p:.9});f.who('look',1.4,0,-2.5,0,{p:.8});f.who('film',0,0,-3.9,0,{p:.0})})
const isle=recipe('park flower island',false,(f,{seed=1,r=2.2}={})=>{const S=new Still();for(const [w,d] of [[2*r,1.3*r],[1.3*r,2*r]]){S.b(0,-.05,0,w,.5,d,white,plain);S.b(0,.4,0,w-.5,.12,d-.5,0x5b4632,plain)}for(let i=0;i<22;i++){const h=hash(seed*97+i*31),a=i*2.4,q=.2+(r-.7)*Math.sqrt(i/22);S.b(Math.sin(a)*q,.5,Math.cos(a)*q,.3,.28+h%4*.06,.3,0x4f8a46,8);S.b(Math.sin(a)*q,.76+h%4*.06,Math.cos(a)*q,.24,.12,.24,gay[(h>>4)%6],8)}S.b(0,.5,0,.16,2.3,.16,navy,metal);for(const s of [-1,1]){S.b(s*.5,2.7,0,.9,.06,.06,navy,metal);S.b(s*.9,2.3,0,.3,.36,.3,0xffdb99,lamp)}show(f,S);for(let t=0;t<4;t++)if((seed+t)%3)f.sub(0,0,0,t).who('sit',0,.47,-r+.12,2,{p:.7})})
// Where somebody performs: a few boards or a rug, what they need, and a sign. Who does it
// goes by kind; people who stop to watch come from the places the map gives them.
export const acts=['JUGGLERS','PIRATE DUEL','ROPE TRICKS','ROBOT DANCE','PARK BAND','MEET THE GANG']
const act=recipe('park act',false,(f,{act:which=0}={})=>{const S=new Still(),k=which%6,troupe=[],cast=(...v)=>troupe.push(v),c=[red,timber,0xb5834f,night,navy,pink][k],board=(x,z)=>{S.b(x,0,z,.1,1.5,.1,k===3||k===4?steel:timber,metal);S.b(x,1.3,z,1.5,.62,.1,c);const t=acts[k];S.text(t,x,1.52,z+.055,Math.min(.24,1.36/(t.length*.9)),k===2?0x6e1f18:white);S.b(x,1.92,z,1.6,.06,.16,gold,metal)}
 if(k===0){for(let i=0;i<7;i++)S.b(-2.4+i*.8,-.06,0,.8,.09,3-.3*Math.abs(i-3),i%2?white:red,plain);both(s=>{S.b(s*2.2,0,-1.3,.5,.5,.5,s>0?blue:gold);S.b(s*2.2,.5,-1.3,.34,.34,.34,s>0?gold:red)});S.b(0,0,-1.4,.9,.6,.5,pink);S.b(0,.6,-1.4,1,.1,.6,gold);both(s=>cast(s*1.25,.03,.1,2,{as:'clown',p:1}))}
 else if(k===1){for(let i=0;i<6;i++)S.b(-2.5+i,-.06,0,.98,.1,3,tint(pale,i%2*-12),wood);both(s=>{S.b(s*2.7,0,-1.2,.7,.9,.7,timber);S.b(s*2.7,.3,-1.2,.74,.1,.74,steel,metal)});S.b(0,0,-1.4,1.1,.5,.7,timber);S.b(0,.46,-1.4,.95,.14,.55,gold,metal);both(s=>cast(s*.95,.04,.1,s>0?3:1,{as:'pirate',p:1}))}
 else if(k===2){for(let i=0;i<5;i++)S.b(-2+i,-.06,0,.98,.1,3.2,tint(0xc9a56a,i%2*8),plain);for(const [x,z] of [[-2.1,-1.2],[-1.1,-1.3],[2.1,-1.2]])S.b(x,0,z,.95,.7,.7,0xd8b25a,1);S.b(-1.6,.7,-1.25,.95,.7,.7,0xd8b25a,1);cactus(S,1.2,-1.5,1.7);both(s=>cast(s*1.35,.02,.2,2,{as:'cowboy',p:1}))}
 else if(k===3){for(let i=0;i<5;i++)for(let j=0;j<3;j++)S.b(-2.4+i*1.2,-.06,-1.2+j*1.2,1.18,.1,1.18,[0xff3b9a,cyan,0xb78af0,bulb][(i+j*2)%4],(i+j)%2?lamp:metal);both(s=>{S.b(s*2.8,0,-1.5,.8,1.9,.7,ink,metal);S.b(s*2.8,.3,-1.14,.5,.5,.04,steel,metal);S.b(s*2.8,1.1,-1.14,.5,.5,.04,steel,metal);S.b(s*2.8,1.9,-1.5,.3,.2,.3,cyan,lamp)});for(const x of [-1.5,0,1.5])cast(x,.04,x?-.3:.4,2,{as:'spaceman',p:1})}
 else if(k===4){for(let i=0;i<6;i++)S.b(-2.75+i*1.1,-.06,0,1.1,.09,3,i%2?0x24386b:navy,plain);for(const [x,z] of [[-2.9,-1.4],[2.9,-1.4]]){S.b(x,0,z,.1,3.4,.1,gold,metal);S.b(x+.5,2.6,z,1,.7,.05,x<0?red:blue)}for(const [x,z,as] of [[-1.9,.6,'bugler'],[-.65,.6,'bugler'],[.65,.6,'bugler'],[1.9,.6,'bugler'],[-.9,-.7,'drummer'],[.9,-.7,'drummer']])cast(x,.03,z,2,{as,p:1})}
 else{S.b(0,-.06,0,4.4,.09,2.6,0xf3c0d6,plain);both(s=>{for(let i=0;i<6;i++)S.b(s*1.9,i*.45,-1.1,.34,.46,.34,gay[(i+(s>0?2:0))%6])});S.b(0,2.7,-1.1,4.3,.5,.3,c);for(let i=0;i<9;i++)S.b(-1.9+i*.475,3.2+.35*Math.sin((i+.5)/9*Math.PI),-1.1,.42,.42,.42,gay[i%6]);both(s=>cast(s*.85,.03,.1,2,{as:'mascot',p:1}))}
 board(k===4?0:k===5?-2.9:3.1,k===4?-1.5:.9);show(f,S);for(const v of troupe)f.who('act',...v)})
// The way out in a hurry. Its two leaves are moved by the engine: shut from outside, they
// open for anybody frightened, or for a push from inside (native/park.inc). +z is outside.
const exit=recipe('park exit',false,f=>{const S=new Still(),g=0x1f4a3d;both(s=>{S.b(s*2.1,-.1,0,.3,3.3,.3,g,metal);S.b(s*2.1,3.2,0,.38,.16,.38,gold,metal);S.b(s*3.15,-.1,0,1.8,.45,.26,0xa9a293,plain);for(const h of [.5,2.45])S.b(s*3.15,h,0,1.8,.08,.08,g,metal);for(let i=0;i<6;i++)S.b(s*(2.45+i*.28),.3,0,.05,2.5,.05,g,metal);S.b(s*4.05,-.1,0,.16,3,.16,g,metal)})
 S.b(0,2.86,0,4.1,.5,.16,0x1c7a46,metal);S.text('NO ENTRY',0,2.98,.09,.24,white);show(f,S);f.sub(0,0,0,2).text('EMERGENCY EXIT',0,2.98,-.09,.2,white,1)})
// A shallow lake with a stone edge, as wide and deep as it is asked to be.
const mere=recipe('park lake',false,(f,{a=26,b=16,seed=1}={})=>{const S=new Still(),n=Math.round(b*1.4),wide=z=>a*Math.sqrt(Math.max(.02,1-(z/b)**2));for(let i=0;i<n;i++){const z=(i+.5)*2*b/n-b,w=2*wide(z),q=Math.max(1,Math.round(w/14));for(let k=0;k<q;k++)S.b((k+.5)*w/q-w/2,.0,z,w/q,.07,2*b/n,tint(0x3f8fa8,(i+k)%2*3),glass);S.b(0,-.3,z,w+.6,.3,2*b/n,0x43606a,plain)}
 const m=Math.round((a+b)*1.9);for(let i=0;i<m;i++){const t=(i+.5)/m*Math.PI*2,h=hash(seed*71+i*13);S.b(Math.cos(t)*(a+.35),-.2,Math.sin(t)*(b+.35),1.5,.5+h%4*.07,1.5,tint(0xb8b0a0,h%5*4-8),plain)}
 for(const [x,z,r] of [[-a*.45,-b*.2,2.6],[a*.38,b*.25,2]]){S.b(x,-.2,z,r*2,.55,r*1.5,0x9a958a,plain);S.b(x,.3,z,r*1.5,.25,r,0x6f8a51,1);for(let i=0;i<7;i++)S.b(x+Math.sin(i*2.4)*r*.5,.5,z+Math.cos(i*2.4)*r*.35,.8,.7+i%3*.3,.8,tint(0x4f8a46,i*3),8)}
 // Fountains, in a ring.
 for(let i=0;i<7;i++){const t=i/7*Math.PI*2,x=i?Math.cos(t)*4:0,z=i?Math.sin(t)*3:0,h=i?2.4:5;S.b(x,-.1,z,.5,.35,.5,steel,metal);S.b(x,.2,z,.16,h,.16,0xd8f0f4,glass);S.b(x,h,z,.5,.3,.5,0xe8f8fa,glass)}show(f,S)})
// Rock with a way through it along x for the coaster: w long, and room for a train inside.
const rocks=recipe('park mountain',false,(f,{w=30,h=15,seed=1}={})=>{const S=new Still(),n=Math.round(w/3),red_=[0xa65f3c,0xb56d45,0x94543a,0xc07c50];for(let i=0;i<n;i++){const u=(i+.5)/n*2-1,x=u*w/2,top=7.2+(h-7.2)*(1-u*u)*(.8+hash(seed*17+i)%5*.08),c=k=>red_[hash(seed*31+i*7+k)%4],L=w/n+.03
   both(s=>{for(let k=0;k<3;k++){const r=hash(seed*53+i*11+k*3+(s>0?5:0))%5*.16;S.b(x,k*2.3-.3,s*(5.2-k*.35+r/2),L,2.34,2.9-k*.5+r,c(k+(s>0?4:0)),plain)}});S.b(x,6.5,0,L,1.2,9.6,c(9),plain);let y=7.7,d=8.2;for(let k=0;y<top;k++){const t=Math.min(1.9,top-y+.1);S.b(x+(k%2?.2:-.2),y,(hash(seed+i*5+k)%5-2)*.2,L*(k>1?.92:1),t,d,c(k+10),plain);y+=t;d*=.72}}show(f,S)},)
// The sign over the way into each part of the park.
const arch=recipe('park arch',false,(f,{title='PIRATE COVE',theme=0,w=9}={})=>{const S=new Still(),[c,t,e]=[[0x6b4a2e,0x2a1d14,gold],[0x8d5a34,0xb5834f,0xf6e3b4],[steel,0x1b2548,0x6ae0ff],[pink,0x2a6fd0,bulb]][theme&3],m=theme===2||theme===3?metal:wood,x=w/2;both(s=>{S.b(s*x,-.2,0,.7,5.2,.7,c,m);S.b(s*x,5,0,1,.25,1,e,metal);if(theme===0){S.b(s*x,5.25,0,.1,2.4,.1,c);S.b(s*x+.6,6.9,0,1.2,.75,.05,0x15171a);S.b(s*(x-1.1),0,.5,.9,1,.9,0x8a5f35);S.b(s*(x-1.1),.35,.5,.95,.12,.95,steel,metal)}else if(theme===1){for(let i=0;i<3;i++)S.b(s*(x+.5+i*.8),0,0,.14,1.6,.14,c);S.b(s*(x+1.3),.9,0,2.2,.12,.1,c);S.b(s*(x-1.1),0,.4,1.1,.8,.8,0xd8b25a,1)}else if(theme===2){S.b(s*x,5.2,0,.24,2.2,.24,white,metal);S.b(s*x,7.3,0,.5,.5,.5,0xff3b6a,lamp);for(let i=0;i<4;i++)S.b(s*x,.8+i*1.1,.37,.5,.14,.06,0x6ae0ff,lamp)}else for(let i=0;i<5;i++)S.b(s*x+Math.sin(i*1.3)*.4,5.3+i*.45,Math.cos(i*1.3)*.3,.55,.6,.55,gay[i],metal)})
 S.b(0,4.1,0,w+.4,1.3,.35,t,m);S.b(0,5.35,0,w+.5,.14,.5,e,metal);S.b(0,4,0,w+.5,.12,.5,e,metal);S.text(title,0,4.37,.185,Math.min(.8,(w-1)/(title.length*.92)),e);for(let i=0;i<Math.round(w*1.6);i++)S.b(-w/2+.3+i*(w-.6)/(Math.round(w*1.6)-1),5.5,.1,.13,.13,.13,i%2?bulb:0xff8a5a,lamp);show(f,S)})
// A table with a parasol, and a family at it with what they have bought.
const feast=recipe('park picnic',false,(f,{seed=1}={})=>{const S=new Still(),c=gay[seed%6];S.b(0,.68,0,1.9,.08,1.1,0xb98d58);both(s=>{S.b(0,.42,s*.86,1.9,.07,.34,0xb98d58);S.b(s*.7,0,0,.1,.68,.1,white,metal);S.b(s*.7,.34,0,.08,.08,1.7,white,metal)});S.b(0,.7,0,.07,1.9,.07,white,metal);for(const [w,d] of [[2.9,1.9],[1.9,2.9]])S.b(0,2.45,0,w,.09,d,w>d?c:white);S.b(0,2.54,0,1.7,.12,1.7,c);S.b(0,2.66,0,.7,.12,.7,white);both(s=>both(q=>{S.b(s*.5,.76,q*.28,.3,.03,.24,white);S.b(s*.5,.79,q*.28,.2,.09,.14,[gold,red,0xb5793c][(seed+(s>0?1:0))%3]);S.b(s*.22,.76,q*.3,.08,.15,.08,q>0?red:blue)}));show(f,S);both(s=>both(q=>f.who('sit',s*.48,.5,q*.86,q>0?0:2,{p:.82,as:(seed+(s>0?1:0)+(q>0?2:0))%4===0?'child':'civilian'})))})
export const rideThings={
 coasterTrack:O('Theme park',pieceName,recipe('coaster track',false,(f,o={})=>show(f,pieceOf(o))),{n:0},{range:{n:[0,pieces()-1,1]}}),
 ...Object.fromEntries(rideNames.map((name,i)=>['ride'+i,O('Theme park',name,recipe('ride '+name.toLowerCase(),false,(f,o={})=>show(f,list[name].still({...defaults[name],...o}))),defaults[name]??{},name==='Ferris wheel'?{range:{r:[11,18,1],n:[10,20,2]}}:{})])),
 parkGate:O('Theme park','Park gate',gate),parkExit:O('Theme park','Park exit',exit),parkLake:O('Theme park','Park lake',mere,{a:26,b:16,seed:1},{range:{a:[8,36,1],b:[6,24,1]}}),parkMountain:O('Theme park','Park mountain',rocks,{w:30,h:15,seed:1},{range:{w:[12,42,3],h:[9,24,1]}}),parkArch:O('Theme park','Park arch',arch,{title:'PIRATE COVE',theme:0,w:9},{range:{theme:[0,3,1],w:[6,14,1]}}),parkKiosk:O('Theme park','Park kiosk',kiosk,{seed:1,title:'BURGERS'}),parkGame:O('Theme park','Park game stall',games,{seed:1}),parkAct:O('Theme park','Park act',act,{act:0},{range:{act:[0,5,1]}}),parkPicnic:O('Theme park','Park picnic table',feast,{seed:1}),parkIsle:O('Theme park','Park flower island',isle,{seed:1,r:2.2},{range:{r:[1.5,3,.1]}})
}
