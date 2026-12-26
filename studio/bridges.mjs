// Decks: roads carried over water, over another road, or along on arches. Each
// style shares one deck and one set of supports, so any road type can take any
// style. `r` is a road of the network, a..b the stretch in the air.
import {along} from './ways.mjs'
import {tint} from './bell-recipes.mjs'
export const bridgeStyles=['Beam','Stone','Truss','Suspension','Cable stayed','Viaduct','Tower']
const stone=0xa9a08c,concrete=0x9d9a91,paving=0xb5afa4,kerb=0xa6a49d,both=fn=>{fn(-1);fn(1)}
export function layDeck(r,a,b,{net,strip,put,solid,poseWord,UNTOUCHED,stations,walks,bridges}){
 const W=net.water,t=r.t,own=r.w.bridge??{},style=own.style??(W&&wetSpan()?'Beam':'Plain'),paint=own.color,pave=t.side==='pavement',half=t.half+(pave?t.band:.6),w=2*half,from=Math.max(0,a),to=Math.min(r.length,b)
 function wetSpan(){let u0=null,u1=null;for(let s=Math.max(0,a);s<=Math.min(r.length,b);s+=1){const p=along(r,s),o=W?.at(p.x,p.z);if(o&&o.d<0){u0??=s;u1=s}}return u0===null?null:[u0,u1]}
 const wet=wetSpan(),low=(x,z)=>W?W.carve(x,z,net.land(x,z)):net.land(x,z),halts=r.halts??[],at=(c=>c.slice(1).flatMap((v,i)=>stations(r,0,c[i],v,5).slice(i?1:0)))([from,...halts.flatMap(h=>[h.a,h.b]).filter(s=>s>from+.2&&s<to-.2).sort((x,y)=>x-y),to]),haltAt=s=>halts.find(h=>s>h.a&&s<h.b),halfAt=s=>haltAt(s)?.half??half,masonry=style==='Stone'||style==='Viaduct',body=masonry?(own.color??(style==='Viaduct'?0x9b6a52:stone)):concrete,mat=style==='Viaduct'?3:0
 const heading=p=>Math.atan2(-p.tz,p.tx)
 // A support across the road: seen as one turned block, felt as a row of small ones.
 const holds=[],hold=(s,long,wide,y0,top)=>{const h=holds.find(h=>Math.abs(h.s-s)<.5);if(!h)holds.push({s,long,wide,y0,top});else{h.long=Math.max(h.long,long);h.wide=Math.max(h.wide,wide);h.y0=Math.min(h.y0,y0);h.top=Math.max(h.top,top)}}
 const pier=(s,long,wide,top,color=body,m=mat,off=0)=>{const p=along(r,s,off),y0=low(p.x,p.z)-.8;if(top-y0<.3)return;hold(s,long,wide+2*Math.abs(off),y0,top);put(p.x,(top+y0)/2,p.z,[long,top-y0,wide],color,m,poseWord(heading(p),0,UNTOUCHED));const n=Math.max(1,Math.ceil(wide/1.4));for(let k=0;k<n;k++){const q=along(r,s,off-wide/2+(k+.5)*wide/n);solid(q.x-.7,q.x+.7,q.z-.7,q.z+.7,top,top-y0,0)}}
 const beam=(u,v,off,yu,yv,wide,thick,color,m,over=.04)=>{const p=along(r,u,off),q=along(r,v,off);strip(p.x,yu,p.z,q.x,yv,q.z,wide,thick,color,m,over,false)}
 const Y=s=>along(r,s).y
 // Does something pass below here that a support must keep clear of?
 const busy=s=>{const p=along(r,s);return net.near(p.x,p.z).some(o=>o.r!==r&&p.y-o.y>3.2&&!o.r.decks.some(([c,d])=>o.s>c&&o.s<d)&&o.d<(style==='Plain'?1.4:o.r.t.band+1.6)&&(style!=='Plain'||Math.abs(o.off)>(o.r.t.median?.9:-1)))}

 // ---- The deck, its pavements, sides and what holds you up
 for(let i=1;i<at.length;i++){
  const u=at[i-1],v=at[i],p=along(r,u),q=along(r,v),g=Math.min(low(p.x,p.z),low(q.x,q.z)),up=Math.max(p.y,q.y)-g,ends=up<3.4&&!(wet&&v>wet[0]&&u<wet[1]),thick=ends?up+.7:style==='Suspension'||style==='Cable stayed'||style==='Tower'?1.5:.85
  strip(p.x,p.y-.02,p.z,q.x,q.y-.02,q.z,2*halfAt((u+v)/2),thick,ends?body:masonry?body:concrete,ends?mat:masonry?mat:0,.05)
  both(s=>{
   if(pave){beam(u,v,s*(t.half+.073),p.y+.15,q.y+.15,.146,.3,kerb,0);beam(u,v,s*(t.half+t.band/2+.05),p.y+.14,q.y+.14,t.band-.1,.3,paving,0)}
   if(haltAt((u+v)/2))return
   const e=s*(half-.16);if(style==='Truss'||style==='Suspension'||style==='Cable stayed'||style==='Tower'){beam(u,v,e,p.y+.36,q.y+.36,.34,.7,concrete,0);for(const [y,h] of [[1.16,.09],[.86,.05],[.62,.05]])beam(u,v,e,p.y+y,q.y+y,.08,h,paint??0x4d6a62,4);const n=Math.max(1,Math.round((v-u)/2.4));for(let k=0;k<n;k++){const c=along(r,u+(v-u)*(k+.5)/n,e);put(c.x,c.y+.72,c.z,[.09,.8,.09],paint??0x4d6a62,4,poseWord(heading(c),0,UNTOUCHED))}}
   else{beam(u,v,e,p.y+1.05,q.y+1.05,.32,masonry?1.25:1.1,masonry?tint(body,6):0xb3b0a6,mat,.03);beam(u,v,e,p.y+1.14,q.y+1.14,.46,.1,masonry?0xc9c1ae:0xc4c1b7,0,.03)}
  })
 }
 for(let s=from-(from>0?.8:0);s<to+(to<r.length?.8:0);s+=1){const m=Math.min(to+(to<r.length?.4:0),s+.5),p=along(r,m),half=halfAt(m),w=2*half,n=Math.ceil(w/1.1);for(let k=0;k<n;k++){const o=-half+(k+.5)*w/n,q=along(r,m,o),edge=!haltAt(m)&&(k===0||k===n-1),step=pave&&Math.abs(o)>t.half?.14:0;solid(q.x-.75,q.x+.75,q.z-.75,q.z+.75,p.y+(edge?1.05:step),edge?1.8:.8,0)}}
 if(pave)both(s=>{const o=s*(t.half+Math.min(1.5,t.band/2)),line=stations(r,0,from,to,60);for(let i=1;i<line.length;i++){const p=along(r,line[i-1],o),q=along(r,line[i],o);if(Math.hypot(q.x-p.x,q.z-p.z)>3)walks.push([[p.x,p.z,p.y],[q.x,q.z,q.y]])}})

 // What the engine needs to know to bring it down: where its middle line runs,
 // where it rests on the ground, and every support, listed as they are laid.
 {const n=Math.max(1,Math.round((to-from)/2)),line=[];for(let k=0;k<=n;k++){const s=from+(to-from)*k/n,p=along(r,s);line.push([p.x,p.y,p.z,halfAt(s),!k||k===n||p.y-low(p.x,p.z)<3.4&&!(wet&&s>wet[0]&&s<wet[1])?1:0])}
  bridges?.push({from,step:(to-from)/n,line,holds,style:['Plain','Beam','Stone','Viaduct','Truss','Tower','Cable stayed','Suspension'].indexOf(style)})}

 // ---- What holds it up
 if(style==='Plain'){
  for(let s=at[0]+4;s<at.at(-1)-3;s+=3){const p=along(r,s);if(busy(s))continue;const y0=net.ground(p.x,p.z);if(p.y-y0<3)continue;hold(s,.9,1.43*t.half+.9,y0-.5,p.y-.7);for(const o of [-.55,.55]){const q=along(r,s,o*t.half*1.3);put(q.x,(p.y-.7+y0-.5)/2,q.z,[.9,p.y-.7-y0+.5,.9],0xa3a097,0,0)}s+=9}
  return
 }
 const tall=s=>{const p=along(r,s);return p.y-low(p.x,p.z)>3.2},mids=[]
 // Spans over the water are even, and so are those over the land on each side.
 const pitch=own.span??(style==='Stone'?22:style==='Viaduct'?11:style==='Truss'?42:30)
 if(wet&&!['Suspension','Cable stayed','Tower'].includes(style)){const n=Math.max(1,Math.round((wet[1]-wet[0]+3)/pitch));for(let k=0;k<=n;k++)mids.push(wet[0]-1.5+(wet[1]-wet[0]+3)*k/n)}
 const inland=masonry?11:style==='Suspension'||style==='Cable stayed'?26:17,edges=wet?[[wet[0]-1.5,-1],[wet[1]+1.5,1]]:[[(from+to)/2,-1],[(from+to)/2,1]]
 const land=[];for(const [s0,d] of edges)for(let s=s0+(wet?d*inland:d>0?inland/2:-inland/2);s>from+1&&s<to-1;s+=d*inland)if(tall(s))land.push(s)
 const supports=[...mids,...land].sort((x,y)=>x-y)
 for(const s of supports){if(busy(s))continue;const deep=mids.includes(s)
  if(masonry)pier(s,deep?2.6:1.7,2*halfAt(s)-.1,Y(s)-.75);else if(deep){pier(s,1.5,w*.8,Y(s)-.7);pier(s,3,w*.92,W?-3.1:0,tint(concrete,-14),0)}else both(o=>pier(s,1,1.2,Y(s)-.75,concrete,0,o*half*.6))}
 if(masonry)for(let i=1;i<supports.length;i++){
  const u=supports[i-1]+(mids.includes(supports[i-1])?1.3:.85),v=supports[i]-(mids.includes(supports[i])?1.3:.85),L=v-u,half=halfAt((u+v)/2),w=2*half;if(L<3||L>pitch+12&&t.marks!=='rail')continue
  // Iron girders where the railway goes over a street.
  if(t.marks==='rail'&&L>pitch+3){const n=Math.ceil(L/5);both(o=>{for(let k=0;k<n;k++){const a0=u-.6+(L+1.2)*k/n,a1=u-.6+(L+1.2)*(k+1)/n;beam(a0,a1,o*(half-.05),Y(a0)+.35,Y(a1)+.35,.3,1.9,0x3d5f52,4,.02);beam(a0,a1,o*(half-.05),Y(a0)-1.45,Y(a1)-1.45,.7,.14,0x36554a,4,.02);const p=along(r,a1,o*(half+.12));put(p.x,p.y-.55,p.z,[.12,1.7,.12],0x36554a,4,poseWord(heading(p),0,UNTOUCHED))}});continue}
  const crown=Math.min(Y(u),Y(v))-1.25,mid=along(r,(u+v)/2),floor=low(mid.x,mid.z),spring=Math.max(crown-L*.46,floor<-4?-3.6:floor+1),n=L>14?14:10,arc=k=>spring+(crown-spring)*Math.sqrt(Math.max(0,1-((k/n)*2-1)**2));if(crown-spring<.8)continue
  for(let k=0;k<n;k++){const s0=u+L*k/n,s1=u+L*(k+1)/n,y0=arc(k),y1=arc(k+1);const p=along(r,s0),q=along(r,s1);strip(p.x,y0+.45,p.z,q.x,y1+.45,q.z,w-.2,.45,tint(body,-10),mat,.2,false)
   both(o=>{const m=(s0+s1)/2,c=along(r,m,o*(half-.22)),top=Y(m)-.6,base=Math.max(y0,y1)+.02;if(top-base>.05)put(c.x,(top+base)/2,c.z,[L/n+.02,top-base,.42],body,mat,poseWord(heading(c),0,UNTOUCHED));beam(s0,s1,o*(half-.12),y0+.5,y1+.5,.34,.52,tint(style==='Viaduct'?0xc3b79c:0xc2b9a3,k%2*6),0,.12)})}
 }
 // Steel lattice sides with a bowed top.
 if(style==='Truss'&&wet)for(let i=1;i<mids.length;i++){
  const u=mids[i-1],v=mids[i],n=Math.max(4,2*Math.round((v-u)/11)),c=paint??0x3f6b57,h=k=>1.4+4.6*Math.sin(Math.PI*k/n)**.7
  both(o=>{const e=o*(half+.18);for(let k=0;k<n;k++){const s0=u+(v-u)*k/n,s1=u+(v-u)*(k+1)/n,y0=Y(s0),y1=Y(s1),h0=k?h(k):.3,h1=k+1<n?h(k+1):.3;beam(s0,s1,e,y0+h0,y1+h1,.42,.4,c,4,.16);beam(s0,s1,e,y0+.1,y1+.1,.4,.75,c,4,.05)
    if(k){const p=along(r,s0,e);put(p.x,y0+h0/2,p.z,[.26,h0,.3],c,4,poseWord(heading(p),0,UNTOUCHED))}if(k&&k<n-1)beam(...(k<n/2?[s0,s1,e,y0+h0-.1,y1+.2]:[s0,s1,e,y0+.2,y1+h1-.1]),.16,.2,tint(c,-6),4,.1)}})
  for(let k=2;k<n-1;k+=2){const s=u+(v-u)*k/n;if(h(k)<5.2)continue;const p=along(r,s,-half),q=along(r,s,half);strip(p.x,p.y+h(k),p.z,q.x,q.y+h(k),q.z,.3,.35,c,4,.3,false)}
 }
 if(style==='Suspension'&&wet){
  const L=wet[1]-wet[0],s0=wet[0]+L*.17,s1=wet[1]-L*.17,H=own.high??Math.max(24,(s1-s0)*.13),c=paint??0x9c3f35,arc=(s,A,B,sag,yA,yB)=>{const k=(s-A)/(B-A);return yA+(yB-yA)*k-4*sag*k*(1-k)}
  for(const s of [s0,s1]){const y=Y(s);pier(s,6,w+7,Math.min(y-2,0),tint(concrete,-10),0);hold(s,6,w+7,0,y+H+1);both(o=>{const e=o*(half+1.5),p=along(r,s,e),g=Math.min(y-2,0)-.2;for(const [f,sz] of [[0,1],[.55,.84]]){const a0=g+(y+H-g)*f,a1=g+(y+H-g)*(f?1:.55);put(p.x,(a0+a1)/2,p.z,[3.1*sz,a1-a0,2.5*sz],c,4,poseWord(heading(p),0,UNTOUCHED))}put(p.x,y+H+.4,p.z,[3.3,.8,2.8],tint(c,10),4,poseWord(heading(p),0,UNTOUCHED));solid(p.x-1.3,p.x+1.3,p.z-1.3,p.z+1.3,y+H,y+H-g,4)})
   for(const h of [-1.6,H*.42,H*.72,H-1]){const p=along(r,s,-half-1.5),q=along(r,s,half+1.5);strip(p.x,y+h+1.1,p.z,q.x,y+h+1.1,q.z,1.5,h<0?1.6:2.1,c,4,.2,false)}}
  const back=[Math.max(from+4,s0-(s1-s0)*.42),Math.min(to-4,s1+(s1-s0)*.42)],spans=[[back[0],s0,Y(back[0])+1.2,Y(s0)+H],[s0,s1,Y(s0)+H,Y(s1)+H],[s1,back[1],Y(s1)+H,Y(back[1])+1.2]]
  spans.forEach(([A,B,yA,yB],i)=>{const sag=i===1?H-3:(B-A)*.035,n=Math.ceil((B-A)/7);both(o=>{const e=o*(half+1.2);for(let k=0;k<n;k++){const u=A+(B-A)*k/n,v=A+(B-A)*(k+1)/n;beam(u,v,e,arc(u,A,B,sag,yA,yB),arc(v,A,B,sag,yA,yB),.55,.55,tint(c,-10),4,.2);if(k){const p=along(r,u,e),y=Y(u);if(arc(u,A,B,sag,yA,yB)-y>1.2)put(p.x,(arc(u,A,B,sag,yA,yB)+y)/2,p.z,[.11,arc(u,A,B,sag,yA,yB)-y,.11],0x70757a,4,poseWord(heading(p),0,UNTOUCHED))}}})})
  both(o=>{for(let k=0;k*8<to-from;k++){const u=from+k*8,v=Math.min(to,u+8);if(v-u>1)beam(u,v,o*(half+.9),Y(u)-.05,Y(v)-.05,.5,1.7,c,4,.05)}})
 }
 // Two stone gate towers with a walkway high between them.
 if(style==='Tower'&&wet){
  const L=wet[1]-wet[0],s0=wet[0]+L*.27,s1=wet[1]-L*.27,H=own.high??34,c=paint??0x5f8fae,st=own.stone??0xc2b594,at=(s,e,y,size,col,m=0,hard=false)=>{const p=along(r,s,e);put(p.x,y+size[1]/2,p.z,size,col,m,poseWord(heading(p),0,UNTOUCHED));if(hard)solid(p.x-size[0]/2,p.x+size[0]/2,p.z-size[2]/2,p.z+size[2]/2,y+size[1],size[1],m)}
  for(const s of [s0,s1]){const y=Y(s),g=low(along(r,s).x,along(r,s).z)-.8;pier(s,15,w+11,y-1.55,tint(st,-14),0);hold(s,15,w+11,0,y+H+15);both(o=>{const e=o*(half+2.4)
    for(let k=0;k<4;k++)at(s,e,y-1.5+k*(H+1.5)/4,[9-k*.3,(H+1.5)/4,4.4-k*.1],tint(st,(k%2)*5),0,true)
    for(let k=1;k<5;k++)at(s,e,y+k*H/4-.7,[9.7-k*.3,.7,5-k*.1],tint(st,12))
    for(const q of [-1,1])for(let k=0;k<3;k++){for(const u of [-2.2,0,2.2])at(s+u,e+o*2.2,y+3+k*H/4,[1,4.6,.2],k===1?0xffd98f:0x5b7482,k===1?7:5);at(s+q*4.35,e,y+3+k*H/4,[.2,4.6,1.3],0x5b7482,5)}
    for(const u of [-4,4]){at(s+u,e+o*1.6,y-1.5,[1.7,H+6,1.7],tint(st,6));for(let k=0;k<4;k++)at(s+u,e+o*1.6,y+H+4.5+k*1.2,[1.7-k*.42,1.2,1.7-k*.42],0x566a72,4);at(s+u,e-o*1.6,y+H-1,[1.5,4,1.5],tint(st,6));for(let k=0;k<4;k++)at(s+u,e-o*1.6,y+H+3+k*1.1,[1.5-k*.37,1.1,1.5-k*.37],0x566a72,4)}})
   // Over the road: an arch, two rooms and a steep roof.
   for(let k=0;k<5;k++)both(o=>at(s,o*(half-k*.62),y+7+k*.75,[8,.8,1.3+k*.5],tint(st,k%2*6)));at(s,0,y+10.6,[8,H-10.6,w+1],st,0,true);for(const q of [-1,1])for(const e of [-.55,0,.55])for(const yy of [13,20,27])if(yy<H-4)at(s+q*4.02,e*half,y+yy,[.2,4.4,1.7],yy===20?0xffd98f:0x5b7482,yy===20?7:5);for(let k=0;k<9;k++)at(s,0,y+H+k*1.25,[9-k*.8,1.3,w+4-k*(w+3)/9.5],tint(0x566a72,(k%2)*8),4);at(s,0,y+H+11.2,[.3,3.4,.3],0xd5a456,4)}
  both(o=>{const e=o*half*.62,n=Math.ceil((s1-s0-8)/5),d=(s1-s0-8)/n;for(let k=0;k<n;k++){const u=s0+4+k*d,v=u+d,y=Y((s0+s1)/2)+H*.72;beam(u,v,e,y,y,2.6,.4,c,4,.03);beam(u,v,e,y+3,y+3,2.8,.3,tint(c,10),4,.03);for(const q of [-1.25,1.25]){beam(u,v,e+q,k%2?y+.3:y+2.7,k%2?y+2.7:y+.3,.14,.2,0xe6e3d8,4,.02);beam(u,v,e+q,y+1.2,y+1.2,.12,.16,c,4,.02)}}
   for(const [A,B,yA,yB] of [[wet[0]-4,s0-4,Y(wet[0])+3,Y(s0)+H*.7],[wet[1]+4,s1+4,Y(wet[1])+3,Y(s1)+H*.7]]){const m=12,f=t=>yA+(yB-yA)*t*t,E=o*(half+.5);for(let k=0;k<m;k++){const u=A+(B-A)*k/m,v=A+(B-A)*(k+1)/m;beam(Math.min(u,v),Math.max(u,v),E,u<v?f(k/m):f((k+1)/m),u<v?f((k+1)/m):f(k/m),.5,.9,c,4,.1);at(u,E,Y(u),[.2,Math.max(.3,f(k/m)-Y(u)),.2],0xe6e3d8,4)}at(A,E,Y(A)-1,[3,5.4,2.4],tint(st,4),0,true)}})
 }
 if(style==='Cable stayed'&&wet){
  const L=wet[1]-wet[0],towers=L>170?[wet[0]+L*.24,wet[1]-L*.24]:[wet[0]+L*.5],H=own.high??L/towers.length*.42,c=paint??0xe6e3d8
  for(const s of towers){const y=Y(s);pier(s,6,w+6,Math.min(y-2,0),tint(concrete,-10),0);hold(s,6,w+6,0,y+H+1);both(o=>{const n=9;for(let k=0;k<n;k++){const f=(k+.5)/n,g=Math.min(y-2,0)-.3,yy=g+(y+H-g)*f,e=yy<y?half+1.4:(half+1.4)*(1-.82*(yy-y)/H),p=along(r,s,o*e);put(p.x,yy,p.z,[3-1.2*f,(y+H-g)/n+.05,2.1-.5*f],c,0,poseWord(heading(p),0,UNTOUCHED));solid(p.x-1.2,p.x+1.2,p.z-1.2,p.z+1.2,yy+(y+H-g)/n/2,(y+H-g)/n,0)}})
   const reach=Math.min(L/towers.length*.58,140),n=Math.floor(reach/9);for(const d of [-1,1])for(let k=1;k<=n;k++){const e=s+d*k*reach/n;if(e<from+1||e>to-1)continue;const top=y+H*(.5+.46*k/n);both(o=>{const p=along(r,s,o*(half+1.4)*(1-.82*(top-y)/H)),q=along(r,e,o*(half-.1)),m=4;for(let j=0;j<m;j++){const f=j/m,g=(j+1)/m;strip(p.x+(q.x-p.x)*f,top+(q.y+.5-top)*f,p.z+(q.z-p.z)*f,p.x+(q.x-p.x)*g,top+(q.y+.5-top)*g,p.z+(q.z-p.z)*g,.16,.16,0xd9d8d0,4,.03,false)}})}}
 }
}
