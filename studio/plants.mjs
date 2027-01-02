// Trees, bushes and field boundaries. Drawn like everything else, from blocks:
// the engine turns every leaf block into a spray of leaves that moves in the
// wind, and cuts, burns or knocks over the rest.
import {hash} from './bell-frame.mjs'
import {tint} from './bell-recipes.mjs'
const wood=6,leaf=8,stoneMat=0
const roll=(seed,k)=>hash(seed*7919+k*104729+13)%1000/1000
// Leaf blocks spread over a dome, biggest and darkest low down.
function crown(f,seed,{y,r,h,n,size,colours,squash=.8,low=0}){
 for(let i=0;i<n;i++){
  const u=(i+.5)/n,up=low+(1-low)*u,a=2.39996*i+seed*1.7,R=r*Math.sqrt(Math.max(.05,1-(2*up-1)**2))*(.72+.28*roll(seed,i)),s=size*(.82+.36*roll(seed,i+40))
  f.b(R*Math.cos(a),y+h*up-s*squash/2,R*Math.sin(a),s*(1.05+.2*roll(seed,i+80)),s*squash,s*(.95+.2*roll(seed,i+120)),tint(colours[i%colours.length],Math.round(roll(seed,i+7)*18-9+up*12)),leaf)
 }
}
const limb=(f,a,y,len,rise,t,c)=>{const n=3;for(let i=0;i<n;i++){const u=(i+.5)/n*len;f.b(Math.cos(a)*u,y+rise*(i+.5)/n-t/2,Math.sin(a)*u,Math.abs(Math.cos(a))*len/n+t,t+rise/n*.7,Math.abs(Math.sin(a))*len/n+t,c,wood)}}
export const treeKinds={
 Oak(f,s,k){const bark=0x5c4b3a;f.b(0,-.4,0,.72*k,3.2*k+.4,.68*k,bark,wood);f.b(0,-.4,0,1.02*k,.8,.98*k,tint(bark,-8),wood);f.b(.1,2.9*k,0,.46*k,2.2*k,.44*k,bark,wood)
  for(let i=0;i<5;i++)limb(f,1.257*i+s,2.5*k+.28*i,2.5*k,1.1*k,.2*k,tint(bark,i*3))
  crown(f,s,{y:2.7*k,r:3.3*k,h:5*k,n:17,size:2.5*k,colours:[0x3f5a30,0x4c6a35,0x58753a],low:.14});f.b(0,4.4*k,0,3.4*k,2.6*k,3.3*k,0x3c5530,leaf)},
 Beech(f,s,k){const bark=0x7d7a70;f.b(0,-.4,0,.6*k,4.4*k+.4,.58*k,bark,wood);for(let i=0;i<4;i++)limb(f,1.57*i+s,3+.4*i,2*k,1.5*k,.16*k,bark)
  crown(f,s,{y:3*k,r:2.7*k,h:6.4*k,n:17,size:2.3*k,colours:[0x4f7038,0x5d8040,0x6b8c46],low:.08});f.b(0,5*k,0,2.8*k,3.6*k,2.7*k,0x496634,leaf)},
 'Silver birch'(f,s,k){const bark=0xd9d6ca;f.b(0,-.3,0,.26*k,6.2*k+.3,.25*k,bark,wood);for(let i=0;i<6;i++)f.b((i%2?.1:-.1)*k,.5+i*.85*k,(i%3-1)*.11*k,.13*k,.09,.13*k,0x33312e,wood)
  for(let i=0;i<4;i++)limb(f,1.6*i+s,3.2*k+.6*i,1.1*k,.8*k,.08*k,0xb9b5a8);crown(f,s,{y:2.7*k,r:1.45*k,h:5.6*k,n:12,size:1.45*k,colours:[0x6f8a48,0x7d9850,0x8aa35a],squash:1.05})},
 'Scots pine'(f,s,k){const bark=0x8f5d40;f.b(0,-.4,0,.48*k,4+.4,.46*k,0x6a4b3a,wood);f.b(.06,3.9,0,.38*k,5*k,.36*k,bark,wood);for(let i=0;i<5;i++)limb(f,1.26*i+s,5.2*k+.55*i,1.8*k,.5*k,.12*k,bark)
  for(let i=0;i<9;i++){const a=2.4*i+s,R=(i<7?1.7-.06*i:.3)*k;f.b(R*Math.cos(a),(5.9+.42*i)*k,R*Math.sin(a),2*k,.85*k,1.9*k,tint(0x2f4c35,i*3),leaf)}},
 Fir(f,s,k){f.b(0,-.3,0,.34*k,7.6*k,.33*k,0x57463a,wood);for(let i=0;i<9;i++){const w=(3-.29*i)*k,o=(i%2?.12:-.12)*k;f.b(o,(1.3+.82*i)*k,-o,w,.95*k,w*.96,tint(0x2b4a34,i*3+Math.round(roll(s,i)*10)),leaf)}},
 'Weeping willow'(f,s,k){const bark=0x6d5c47;f.b(0,-.4,0,.8*k,2.9*k+.4,.76*k,bark,wood);for(let i=0;i<5;i++)limb(f,1.257*i+s,2.5*k,2.2*k,1.6*k,.18*k,bark)
  crown(f,s,{y:3.4*k,r:2.5*k,h:3.4*k,n:9,size:2.2*k,colours:[0x71884a,0x7f9552]});for(let i=0;i<13;i++){const a=.4833*i+s,R=(2.9+.5*roll(s,i))*k,h=(2.7+1.1*roll(s,i+9))*k;f.b(R*Math.cos(a),4.7*k-h,R*Math.sin(a),1.15*k,h,1.05*k,tint(0x7b914f,Math.round(roll(s,i+30)*20)),leaf)}},
 'Lombardy poplar'(f,s,k){f.b(0,-.4,0,.44*k,3.4,.42*k,0x66594a,wood);for(let i=0;i<10;i++){const w=(i<2?1.2+.3*i:i>7?1.5-.35*(i-7):1.75)*k;f.b((i%2?.14:-.14)*k,(1.1+1.02*i)*k,(i%3-1)*.12*k,w,1.35*k,w*.95,tint(0x4a6b38,i*3),leaf)}},
 'Apple tree'(f,s,k){const bark=0x5f4f40;f.b(0,-.2,0,.24*k,1.5*k+.2,.23*k,bark,wood);for(let i=0;i<4;i++)limb(f,1.57*i+s,1.2*k,1*k,.7*k,.1*k,bark)
  crown(f,s,{y:1.25*k,r:1.35*k,h:2.2*k,n:9,size:1.25*k,colours:[0x54713a,0x628042]});for(let i=0;i<9;i++){const a=2.4*i+s;f.b(1.75*k*Math.cos(a),(1.7+.16*i)*k,1.75*k*Math.sin(a),.1,.1,.1,i%3?0xb8322a:0xc9a13a,wood)}},
 'Yew tree'(f,s,k){f.b(0,-.4,0,.7*k,2+.4,.66*k,0x5a3b2f,wood);crown(f,s,{y:.8*k,r:2*k,h:4.2*k,n:14,size:1.9*k,colours:[0x26402c,0x2c4931,0x345236],low:.05});f.b(0,1.6*k,0,2.4*k,2.8*k,2.3*k,0x223a28,leaf)},
 Cherry(f,s,k){f.b(0,-.3,0,.26*k,2+.3,.25*k,0x5d3f37,wood);for(let i=0;i<4;i++)limb(f,1.57*i+s,1.8*k,1.2*k,.9*k,.1*k,0x5d3f37);crown(f,s,{y:1.9*k,r:1.5*k,h:2.5*k,n:11,size:1.35*k,colours:[0xd6a3ae,0xe2b8c0,0xc98f9d]})}
}
export function plantTree(f,{kind='Oak',seed=1,size=1}={}){treeKinds[kind](f,seed,size*[1.22,1,1.12,.9][seed%4])}
export function bush(f,{seed=1,size=1}={}){const c=[0x4a6636,0x5a7440,0x3f5a34][seed%3];for(let i=0;i<4;i++){const a=2.4*i+seed;f.b(.42*size*Math.cos(a),-.1,.42*size*Math.sin(a),(.9+.3*roll(seed,i))*size,(.75+.5*roll(seed,i+9))*size,(.85+.3*roll(seed,i+5))*size,tint(c,i*4),leaf)}}

// ---- Boundaries -------------------------------------------------------------
// Each is drawn along a line of points {x,z,y}, as upright blocks that step
// sideways to follow it. `base` is the lowest ground, so a cut in the middle
// leaves both ends standing.
const steps=(a,b,pitch)=>{const l=Math.hypot(b.x-a.x,b.z-a.z),tx=(b.x-a.x)/l,tz=(b.z-a.z)/l,skew=Math.min(Math.abs(tx),Math.abs(tz)),n=Math.max(1,Math.round(l/(skew<.05?pitch*1.9:skew<.3?pitch:pitch*.62)));return {n,l,tx,tz,each:l/n}}
const along=(ax,az,long,thick)=>[ax*long+az*thick,az*long+ax*thick]
export const boundaries={
 Fence(add,a,b,seed){
  const {n,tx,tz,each}=steps(a,b,1),ax=Math.abs(tx),az=Math.abs(tz),c=[0x8a6b47,0x7d6248,0x957650,0x6f5a45][seed%4]
  for(let i=0;i<n;i++){const u=(i+.5)/n,x=a.x+(b.x-a.x)*u,z=a.z+(b.z-a.z)*u,y=a.y+(b.y-a.y)*u,m=Math.max(1,Math.round(each/.47)),B=each/m,at=o=>[x+tx*o,z+tz*o]
   const [px,pz]=at(-each/2+.05);add([px,y+.93,pz],[.1,1.86,.1],tint(c,-16),wood,true);const [bw,bd]=along(ax,az,each-.02,.05);add([x,y+.09,z],[bw,.2,bd],0x9d988c,stoneMat,true)
   for(let k=0;k<m;k++){const [q,r]=at((k+.5)*B-each/2),[w,d]=along(ax,az,B-.012,.032);add([q,y+.18+.76,r],[w,1.52,d],tint(c,(seed+i*5+k*3)%4*4-6),wood)}
   const [cw,cd]=along(ax,az,each,.085);add([x,y+1.72,z],[cw,.05,cd],tint(c,8),wood);add([x,y+.55,z],[cw,.07,cd*.8],tint(c,-8),wood)}
 },
 'Brick wall'(add,a,b,seed){
  const {n,tx,tz,each}=steps(a,b,1.05),ax=Math.abs(tx),az=Math.abs(tz),c=[0x9c5a45,0x8d5240,0xa9714f,0x86564a][seed%4]
  for(let i=0;i<n;i++){const u=(i+.5)/n,x=a.x+(b.x-a.x)*u,z=a.z+(b.z-a.z)*u,y=a.y+(b.y-a.y)*u,[w,d]=along(ax,az,each,.22),[w2,d2]=along(ax,az,each,.29)
   add([x,y+.33,z],[w,.72,d],tint(c,(i%3)*3),3,true);add([x,y+.72,z],[w2,.07,d2],0xc9c0ab,stoneMat);const px=x-tx*(each/2-.17),pz=z-tz*(each/2-.17);if(each>1){add([px,y+.4,pz],[.34,.86,.34],tint(c,-6),3,true);add([px,y+.87,pz],[.4,.08,.4],0xd0c7b2,stoneMat)}}
 },
 Railings(add,a,b,seed){
  const {n,tx,tz,each}=steps(a,b,1),ax=Math.abs(tx),az=Math.abs(tz),c=0x25333b
  for(let i=0;i<n;i++){const u=(i+.5)/n,x=a.x+(b.x-a.x)*u,z=a.z+(b.z-a.z)*u,y=a.y+(b.y-a.y)*u,[w,d]=along(ax,az,each,.26),[r,q]=along(ax,az,each,.035),m=Math.max(1,Math.round(each/.15));add([x,y+.09,z],[w,.26,d],0xb4ab98,stoneMat,true)
   add([x,y+.34,z],[r,.035,q],c,4);add([x,y+1.12,z],[r,.04,q],c,4);for(let k=0;k<m;k++){const o=(k+.5)*each/m-each/2;add([x+tx*o,y+.73,z+tz*o],[k?.02:.05,k?1.04:1.2,k?.02:.05],c,4)}}
 },
 // Taller than anybody can climb: round a theme park.
 'Park fence'(add,a,b,seed){
  const {n,tx,tz,each}=steps(a,b,1.4),ax=Math.abs(tx),az=Math.abs(tz),c=0x1f4a3d
  for(let i=0;i<n;i++){const u=(i+.5)/n,x=a.x+(b.x-a.x)*u,z=a.z+(b.z-a.z)*u,y=a.y+(b.y-a.y)*u,[w,d]=along(ax,az,each,.24),[r,q]=along(ax,az,each,.06),m=Math.max(1,Math.round(each/.3)),e=-each/2+.06;add([x,y+.14,z],[w,.36,d],0xa9a293,stoneMat,true)
   for(const h of [.5,2.45])add([x,y+h,z],[r,.07,q],c,4);add([x+tx*e,y+1.5,z+tz*e],[.13,2.7,.13],tint(c,-8),4);add([x+tx*e,y+2.9,z+tz*e],[.19,.14,.19],0xd9a93a,4);for(let k=1;k<m;k++){const o=k*each/m-each/2;add([x+tx*o,y+1.55,z+tz*o],[.035,2.42,.035],c,4)}}
 },
 'Picket fence'(add,a,b,seed){
  const {n,tx,tz,each}=steps(a,b,1),ax=Math.abs(tx),az=Math.abs(tz),c=seed%3?0xe9e6da:0xb7c3b2
  for(let i=0;i<n;i++){const u=(i+.5)/n,x=a.x+(b.x-a.x)*u,z=a.z+(b.z-a.z)*u,y=a.y+(b.y-a.y)*u,[r,q]=along(ax,az,each,.04),m=Math.max(1,Math.round(each/.17));add([x-tx*(each/2-.05),y+.45,z-tz*(each/2-.05)],[.09,1.1,.09],tint(c,-8),wood,true)
   for(const h of [.28,.72])add([x,y+h,z],[r,.07,q],tint(c,-6),wood);for(let k=0;k<m;k++){const o=(k+.5)*each/m-each/2,[w,d]=along(ax,az,.09,.06);add([x+tx*o,y+.5,z+tz*o],[w,.84+.04*(k%2),d],c,wood)}}
 },
 'Security fence'(add,a,b,seed){
  const {n,tx,tz,each}=steps(a,b,1.6),ax=Math.abs(tx),az=Math.abs(tz),c=0x7f8c8f
  for(let i=0;i<n;i++){const u=(i+.5)/n,x=a.x+(b.x-a.x)*u,z=a.z+(b.z-a.z)*u,y=a.y+(b.y-a.y)*u,[w,d]=along(ax,az,each,.03),m=Math.max(2,Math.round(each/.42));add([x-tx*each/2,y+1.25,z-tz*each/2],[.09,2.7,.09],0x5d696d,4,true)
   for(const h of [.12,1.1,2.1])add([x,y+h,z],[w,.04,d],c,4);for(let k=1;k<m;k++){const o=k*each/m-each/2;add([x+tx*o,y+1.12,z+tz*o],[.022,2.02,.022],c,4)}add([x,y+2.45,z],[w,.022,d],0x5d696d,4)}
 },
 Hedge(add,a,b,seed){
  const {n,tx,tz,each}=steps(a,b,1.5),ax=Math.abs(tx),az=Math.abs(tz),tones=[0x3d5a31,0x47663a,0x54723c]
  for(let i=0;i<n;i++){const u=(i+.5)/n,x=a.x+(b.x-a.x)*u,z=a.z+(b.z-a.z)*u,y=a.y+(b.y-a.y)*u,k=seed+i*31,t=1.05+.16*roll(k,1),w=ax*each+az*t+.12,d=az*each+ax*t+.12,h=1.28+.3*roll(k,2)
   add([x,y+h*.27-.1,z],[w,h*.54+.2,d],tint(tones[k%3],-10),leaf,true);add([x+(roll(k,3)-.5)*.16,y+h*.76,z+(roll(k,4)-.5)*.16],[w*.97,h*.5,d*.93],tones[(k>>>2)%3],leaf)}
 },
 'Stone wall'(add,a,b,seed){
  const {n,tx,tz,each}=steps(a,b,.62),ax=Math.abs(tx),az=Math.abs(tz),tones=[0x8f8c82,0x9c988b,0x807d74,0xa39c88]
  for(let i=0;i<n;i++){const u=(i+.5)/n,x=a.x+(b.x-a.x)*u,z=a.z+(b.z-a.z)*u,y=a.y+(b.y-a.y)*u,k=seed+i*17,W=(t,g=0)=>[ax*(each-g)+az*t,az*(each-g)+ax*t]
   const [w,d]=W(.56),[w2,d2]=W(.44,.02),[w3,d3]=W(.36,.07);add([x,y+.17,z],[w,.72,d],tones[k%4],stoneMat,true);add([x,y+.75,z],[w2,.44,d2],tones[(k>>>1)%4],stoneMat);add([x,y+1.05,z],[w3,.17+.05*(k%3),d3],tint(tones[(k>>>2)%4],8),stoneMat)}
 }
}
export {roll}
