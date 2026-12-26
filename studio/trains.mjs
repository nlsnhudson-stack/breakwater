// Trains, built like every other vehicle so they can be cut up and wrecked.
// Six carriages: a cab car and a coach for the main line, the Underground and
// the Metro. The engine keeps the last six numbers after the player's own vehicles for
// them, and runs them along the lines of a map (native/map_rail.inc).
import {bench,ink,coats as C} from './shaper.mjs'
const {DARK,SEAM,GLASS,LAMP,RED,CHROME,STEEL,WHITE}=ink,sides=[-1,1],at=(zone,s)=>zone+(s>0?1:0)
export const carriages=['Train cab car','Train coach','Underground cab car','Underground car','Metro cab car','Metro car']
// l half the length, w half the width, floor and roof above the rail, doors at ±door.
export const trainKinds={
 main:{l:8.7,w:1.38,floor:1.12,roof:3.78,door:4.6,gap:1.5,bogie:6.1,wheel:.44,skirt:.62,nose:1.9,lower:'#1c3350',band:'#e3e4e0',stripe:'#d8512f',door2:'#d8512f',face:'#f0c419',pillar:'#161d27',cloth:'#34507a',trim:'#d6d9d8',cap:'#a7adb0',name:'ALBION RAIL'},
 tube:{l:8,w:1.31,floor:.78,roof:2.95,door:3.9,gap:1.6,bogie:5.5,wheel:.34,skirt:.44,nose:.62,lower:'#1f3f8f',band:'#eceae3',stripe:'#1f3f8f',door2:'#cf2b2b',face:'#cf2b2b',pillar:'#eceae3',cloth:'#29447f',trim:'#d9dcda',cap:'#c3c7c5',name:'UNDERGROUND'},
 metro:{l:8.4,w:1.36,floor:.78,roof:3.2,door:3.9,gap:1.6,bogie:5.8,wheel:.35,skirt:.42,nose:.75,lower:'#f3c011',band:'#f1efe8',stripe:'#1d1f22',door2:'#f3c011',face:'#f3c011',pillar:'#1d2126',cloth:'#3a3f46',trim:'#e4e2da',cap:'#b9bdba',spots:['#f3c011','#8d949b'],sign:'METRO',name:'METRO'}}
// Where the two wheel sets of a bogie stand on either side of its middle.
const axle=1.12,mix=(a,b,t)=>a+(b-a)*t
export function carriage(kind,cab){
 const t=trainKinds[kind],B=bench(),tube=kind!=='main',{l,w,floor,roof,door,gap}=t,sill=floor+(tube?.80:.86),head=roof-(tube?.60:.72),nose=cab?t.nose:0,front=l-nose,H=roof-head,flatter=tube?.72:.78
 // The body is one curve from the skirt to the middle of the roof. A level up to
 // head is a height; from head to head + 1 it goes round the roof.
 const side=y=>y<floor?w-.02-.10*((floor-y)/(floor-t.skirt))**1.5:tube?w-.055*((y-floor-.62)/(head-floor-.62))**2:y<sill?w-.02*((sill-y)/(sill-floor))**2:w-.085*((y-sill)/(head-sill))**1.7,R=side(head)
 const prof=v=>{if(v<=head){const e=.01,k=-(side(v+e)-side(v-e))/(2*e),n=Math.hypot(1,k);return [side(v),v,1/n,k/n]}
  const a=Math.min(1,v-head)*Math.PI/2,c=Math.cos(a),s=Math.sin(a),z=R*Math.max(0,c)**flatter,y=head+H*s**flatter,q=2/flatter,nz=Math.max(0,z/R)**(q-1)/R,ny=((y-head)/H)**(q-1)/H,n=Math.hypot(nz,ny)||1;return [z,y,nz/n,ny/n]}
 const half=y=>y<=head?side(y):R*Math.max(0,1-((y-head)/H)**(2/flatter))**(flatter/2)
 // A block between eight points of a curved sheet: r and c along it, o outwards.
 // Which corner is which follows from how it lies.
 const orders=[[0,1,2],[0,2,1],[1,0,2],[1,2,0],[2,0,1],[2,1,0]]
 const cell=(zone,at3,color,coat=C.plain,smooth=true)=>{const Q=[];for(let k=0;k<8;k++)Q.push(at3(k&1,k>>1&1,k>>2))
  const D=[0,1,2].map(d=>{const v=[0,0,0];for(let k=0;k<8;k++)for(let i=0;i<3;i++)v[i]+=(k>>d&1?1:-1)*Q[k].p[i];const m=Math.hypot(...v)||1;return v.map(q=>q/m)})
  let best=-1,o;for(const q of orders){const s=Math.min(...q.map((d,i)=>Math.abs(D[d][i])))*3+q.reduce((n,d,i)=>n+Math.abs(D[d][i]),0);if(s>best){best=s;o=q}}
  const P=[],N=[];for(let k=0;k<8;k++){let from=0;o.forEach((d,i)=>{const b=k>>i&1;if(D[d][i]>=0?b:!b)from|=1<<d});P[k]=Q[from].p;N[k]=Q[from].n}
  B.hex(zone,P,color,coat,smooth?N:null)}
 const at2=(x,v,e,out)=>{const q=prof(v);return {p:[x,q[1]+q[3]*out,e*(q[0]+q[2]*out)],n:[0,q[3],e*q[2]]}}
 const flip=(q,o)=>o?q:{p:q.p,n:q.n.map(v=>-v)}
 // A piece of the side or roof between two places along and two levels.
 const sheet=(zone,e,x0,x1,v0,v1,color,coat=C.plain,{out=0,thick=.05,rows}={})=>{if(x1-x0<.004||v1-v0<.002)return;const n=rows??(v0>=head?Math.max(1,Math.round((v1-v0)*6)):v1-v0>.5?2:1)
  for(let i=0;i<n;i++){const a=mix(v0,v1,i/n),b=mix(v0,v1,(i+1)/n);cell(zone,(r,c,o)=>flip(at2(c?x1:x0,r?b:a,e,o?out:out-thick),o),color,coat)}}
 // A panel with a round-cornered window in it.
 const pane=(zone,glass,e,[x0,x1,v0,v1],[a,b,c,d],r,color,{out=0,thick=.05,rubber=true,coat=C.plain}={})=>{const o={out,thick}
  sheet(zone,e,x0,x1,v0,c,color,coat,o);sheet(zone,e,x0,x1,d,v1,color,coat,o);sheet(zone,e,x0,a,c,d,color,coat,o);sheet(zone,e,b,x1,c,d,color,coat,o)
  const arc=3,ring=[];for(const [cx,cy,X,Y,from] of [[b-r,d-r,b,d,0],[a+r,d-r,a,d,1],[a+r,c+r,a,c,2],[b-r,c+r,b,c,3]]){const q=k=>{const u=(from+k/arc)*Math.PI/2;return [cx+Math.cos(u)*r,cy+Math.sin(u)*r]}
   for(let k=0;k<arc;k++){const A=q(k),Z=q(k+1);cell(zone,(i,j,k3)=>flip(at2(i?(j?Z[0]:A[0]):X,i?(j?Z[1]:A[1]):Y,e,k3?out:out-thick),k3),color,coat)}for(let k=0;k<=arc;k++)ring.push(q(k))}
  if(rubber)for(let k=0;k<ring.length;k++){const A=ring[k],Z=ring[(k+1)%ring.length],m=[(a+b)/2,(c+d)/2],inw=p=>[p[0]+Math.sign(m[0]-p[0])*.022,p[1]+Math.sign(m[1]-p[1])*.022],Ai=inw(A),Zi=inw(Z);cell(glass,(i,j,k3)=>{const p=i?(j?Zi:Ai):(j?Z:A);return flip(at2(p[0],p[1],e,k3?out+.004:out-.03),k3)},SEAM)}
  sheet(glass,e,a+.004,b-.004,c+.004,d-.004,GLASS,C.glass,{out:out-.014,thick:.012,rows:tube?2:2})}
 const doorway=x=>sides.some(e=>Math.abs(x-e*door)<gap/2),top=head+1,wl=sill+(tube?0:.02),wh=head-(tube?.06:.04),low=sill-.13
 const cuts=[-l+.08];for(const e of sides)cuts.push(e*door-gap/2,e*door+gap/2);cuts.push(front);cuts.sort((a,b)=>a-b)
 for(const e of sides){const glass=at(12,e)
  for(let i=0;i<cuts.length-1;i++){const a=cuts[i],b=cuts[i+1];if(doorway((a+b)/2))continue;const n=Math.max(1,Math.round((b-a)/1.75))
   for(let k=0;k<n;k++){const x0=mix(a,b,k/n),x1=mix(a,b,(k+1)/n),end=b-a<1.6,p=end?.16:.11
    sheet(1,e,x0,x1,t.skirt,floor-.02,DARK);sheet(1,e,x0,x1,floor-.02,low,t.lower,C.plain,{rows:2});sheet(1,e,x0,x1,low,low+.055,t.stripe);sheet(1,e,x0,x1,low+.055,sill-.03,t.band)
    pane(1,glass,e,[x0,x1,sill-.03,head+.03],[x0+p,x1-p,wl,wh],tube?.12:.09,t.pillar,{rubber:t.pillar===t.band})
    sheet(1,e,x0,x1,head+.03,head+.16,t.band)
    // Lining inside, a shadow line between panels, and an opening light.
    sheet(1,e,x0,x1,floor,sill-.03,t.trim,C.plain,{out:-.052,thick:.02,rows:1});if(k)sheet(1,e,x0-.006,x0+.006,floor,low,SEAM,C.plain,{out:.003,thick:.012,rows:1})
    if(!tube&&!end)sheet(glass,e,x0+p,x1-p,wh-.27,wh-.25,SEAM,C.plain,{out:-.006,thick:.016})}}
  for(const d of sides){const x=d*door,z=at(d>0?4:2,e)
   for(const s of sides){const a=s<0?x-gap/2+.012:x+.004,b=s<0?x-.004:x+gap/2-.012;sheet(z,e,a,b,floor+.01,low,t.door2,C.plain,{out:.012,rows:2});sheet(z,e,a,b,low,sill+(tube?.02:-.03),t.door2,C.plain,{out:.012})
    pane(z,z,e,[a,b,sill+(tube?.02:-.03),head+.12],[a+.10,b-.10,wl+(tube?.05:0),wh],.10,t.door2,{out:.012})
    sheet(z,e,s<0?x-.016:x+.004,s<0?x-.004:x+.016,floor+.02,head+.11,SEAM,C.plain,{out:.017,thick:.02,rows:2});sheet(z,e,a+.03,b-.03,floor+.05,floor+.11,CHROME,C.metal,{out:.016,thick:.01})}
   // Frame, step, header with its lamp, and the button beside the door.
   sheet(1,e,x-gap/2,x+gap/2,t.skirt,floor-.02,DARK);B.box(6,[x,floor-.015,e*(w+.02)],[gap+.04,.05,.13],'#e2b547');B.box(6,[x,floor-.05,e*(w+.03)],[gap+.10,.03,.14],SEAM)
   sheet(1,e,x-gap/2,x+gap/2,head+.12,head+.16,t.band);for(const s of sides)sheet(1,e,x+s*gap/2-.02,x+s*gap/2+.02,floor,head+.13,SEAM,C.plain,{out:.004,thick:.055,rows:2})
   sheet(7,e,x-.09,x+.09,head+.13,head+.155,'#ff9e28',C.signal,{out:.014,thick:.02});const q=at2(x+gap/2+.075,floor+1.02,e,.012).p;B.box(1,q,[.055,.09,.02],SEAM);B.disc(1,q[0],q[1],q[2]+e*.012,.018,.012,'z','#69e08a',C.glow)}
  // Underneath: side frames, axle boxes, springs and the gear between the bogies.
  for(const d of sides){const x=d*t.bogie,y=t.wheel,z=e*(w-.33),iron='#34383d'
   B.loft(6,[[x-1.52,y+.13,z,.10,.10],[x-1.12,y+.17,z,.12,.11],[x-.58,y+.05,z,.22,.12],[x-.3,y-.02,z,.24,.12],[x+.3,y-.02,z,.24,.12],[x+.58,y+.05,z,.22,.12],[x+1.12,y+.17,z,.12,.11],[x+1.52,y+.13,z,.10,.10]],iron)
   for(const s of [-axle,axle]){B.box(6,[x+s,y,z+e*.02],[.26,.22,.12],'#454a50');B.disc(6,x+s,y,z+e*.09,.095,.05,'z',STEEL,C.metal,.05);for(const o of [-.09,.09])B.tube(6,[x+s+o,y+.10,z],[x+s+o,y+.20,z],.05,SEAM,C.plain)}
   for(const o of [-.20,.20])B.disc(6,x+o,y+.20,z-e*.02,.085,.16,'z',SEAM,C.plain,.06);B.tube(6,[x-.62,y+.26,z+e*.08],[x+.05,y+.12,z+e*.08],.055,'#b8a23a',C.plain);B.box(6,[x,y+.30,e*(w-.42)],[.9,.10,.26],iron)}
  const gear=[[-2.55,1.15,.40],[-1.05,1.45,.46],[.70,1.60,.42],[2.35,1.30,.38]];for(const [x,s,h] of gear){const y=t.skirt-h/2+.10,z=e*(w-.36);B.loft(6,[[x-s/2,y+.03,z,h-.08,.42],[x-s/2+.06,y,z,h,.46],[x+s/2-.06,y,z,h,.46],[x+s/2,y+.03,z,h-.08,.42]],'#30343a',C.plain,{round:0});for(let k=0;k<3;k++)B.box(6,[x-s*.28+k*s*.28,y,z+e*.235],[s*.22,h-.14,.012],'#3b4047')}}
 for(let i=0;i<4;i++){const e=i&1?1:-1,b=i>1,z=e*.72;B.wheel(20+i,(b?-1:1)*(t.bogie+axle),z,t.wheel,.12,{style:'steel',g:.06,rim:.82,hub:'#6d747a',spoke:'#4c5258'});const x=(b?-1:1)*(t.bogie-axle);B.disc(6,x,t.wheel,z,t.wheel,.12,'z','#5b6167',C.metal,.045);B.disc(6,x,t.wheel,z+e*.062,t.wheel*.30,.03,'z','#3a3e43',C.metal,.05)}
 for(const d of sides)for(const s of [-axle,axle])B.tube(6,[d*t.bogie+s,t.wheel,-.7],[d*t.bogie+s,t.wheel,.7],.15,'#3a3e43',C.metal)
 B.box(6,[(front-l)/2,floor-.07,0],[front+l-.1,.12,2*w-.13],'#4c5056');for(const e of sides)B.box(6,[(front-l)/2,floor-.2,e*.5],[front+l-.4,.16,.12],'#2b2e33')
 for(const e of sides)B.box(1,[(front-l)/2,floor-.004,e*(w-.10)],[front+l-.12,.03,.08],'#e2b547')
 // Roof, in lengths that can come away one at a time, with its lining below.
 const long=6;for(let k=0;k<long;k++){const a=mix(-l+.04,front,k/long),b=mix(-l+.04,front,(k+1)/long);for(const e of sides){sheet(7,e,a,b,head+.16,head+.34,t.band,C.plain,{rows:1});sheet(7,e,a,b,head+.34,top,t.cap,C.plain,{rows:4})
   sheet(7,e,a,b,head+.02,top,'#e6e5de',C.plain,{out:-.075,thick:.02,rows:4})}
  if(k)for(const e of sides)sheet(7,e,a-.02,a+.02,head+.30,top,'#8a9093',C.metal,{out:.010,thick:.016,rows:4})}
 for(const e of sides)sheet(7,e,-l+.06,front-.02,head+.285,head+.315,SEAM,C.plain,{out:.016,thick:.03,rows:1})
 const pods=tube?[-5.1,0,5.1]:[-6.1,-2.1,2.1,cab?4.9:6.1],pw=tube?.95:1.3,ph=tube?.075:.13;for(const x of pods){const s=tube?1.5:1.9,y=roof-.03;B.loft(7,[[x-s/2,y,0,.04,pw-.2],[x-s/2+.12,y+ph*.35,0,ph*.9,pw],[x+s/2-.12,y+ph*.35,0,ph*.9,pw],[x+s/2,y,0,.04,pw-.2]],'#8f9699')
  for(let k=-3;k<4;k++)B.box(7,[x+k*.17,y+ph*.80+.004,0],[.05,.012,pw*.62],SEAM)}
 // The ends: a rounded edge, a door, and the bellows to the next carriage.
 const end=d=>{const X=d*l,Z=d>0?8:0,n=tube?9:10,ink2=tube?t.lower:'#2a2f35',dw=.46;for(const e of sides)for(let k=0;k<n;k++){const a=mix(t.skirt,top-.34,k/n),b=mix(t.skirt,top-.34,(k+1)/n);cell(Z,(r,c,o)=>{const q=prof(r?b:a);return {p:[X-d*(o?(c?0:.05):.07),Math.min(q[1],roof),e*Math.max(dw,c?dw:q[0]-.004)],n:[o?d:-d,0,0]}},ink2,C.plain,false)}
  B.box(Z,[X-d*.035,(head+.10+roof-.02)/2,0],[.06,roof-.02-head-.10,.98],ink2);B.box(Z,[X-d*.045,(floor+sill)/2,0],[.04,sill-floor,2*dw],tube?t.door2:'#6b7278');for(const e of sides)B.box(Z,[X-d*.045,(sill+head)/2,e*.36],[.04,head-sill,.2],tube?t.door2:'#6b7278');B.box(Z,[X-d*.045,head+.05,0],[.04,.10,2*dw],tube?t.door2:'#6b7278');B.box(d>0?11:10,[X-d*.045,(sill+head)/2,0],[.014,head-sill,.52],GLASS,C.glass)
  // The bellows, in folds.
  for(let k=0;k<4;k++){const x=X+d*(.035+k*.065),o=k&1?.05:0;for(const e of sides)B.box(Z,[x,(floor+head+.16)/2,e*(.56+o)],[.05,head+.24-floor,.07],SEAM);B.box(Z,[x,head+.24+o,0],[.05,.07,1.12],SEAM);B.box(Z,[x,floor-.03-o,0],[.05,.06,1.12],SEAM)}
  B.loft(Z,[[X,t.wheel+.33,0,.16,.22],[X+d*.27,t.wheel+.33,0,.20,.26]].sort((a,b)=>a[0]-b[0]),STEEL,C.metal);for(const e of sides){B.tube(Z,[X-d*.02,t.wheel+.42,e*.5],[X+d*.2,t.wheel+.20,e*.42],.045,SEAM,C.plain);B.box(Z,[X+d*.005,floor+.32,e*(w-.24)],[.04,.13,.10],RED,C.brake)}}
 end(-1);if(!cab)end(1);else{
  // The nose: the side carried round to the front. Its length changes with the
  // height, so it can lean back into the roof. turn is 0 at the side, 1 in front.
  const base=t.skirt-.14,y0=tube?floor+.35:floor+.42,k1=kind==='main'?1.7:kind==='tube'?4.5:2.6,k2=kind==='main'?.78:.5,px=kind==='main'?.86:.5,pz=kind==='main'?.72:.42
  const reach=y=>y<y0?nose*(1-.10*((y0-y)/(y0-base))**2):nose*Math.max(0,1-((y-y0)/(roof-y0))**k1)**k2
  const spot=(v,f)=>{const q=prof(Math.max(v,base)),a=f*Math.PI/2;return [front+reach(q[1])*Math.sin(a)**px,q[1],q[0]*Math.max(0,Math.cos(a))**pz]}
  const nearly=(v,f)=>{const V=Math.min(Math.max(v,base+.02),top-.04),F=Math.min(Math.max(f,.03),.97),e=.012,a=spot(V+e,F),b=spot(V-e,F),c=spot(V,F+e),d=spot(V,F-e),p=a.map((q,i)=>q-b[i]),q=c.map((s,i)=>s-d[i]);let n=[p[1]*q[2]-p[2]*q[1],p[2]*q[0]-p[0]*q[2],p[0]*q[1]-p[1]*q[0]];const m=Math.hypot(...n)||1;n=n.map(s=>s/m);if(n[0]+n[1]+n[2]<0)n=n.map(s=>-s);return n}
  const on=(v,f,e,out)=>{const p=spot(v,f),n=nearly(v,f);if(f>=.999)n[2]=0;if(f<=.001&&v<=head)n[0]=0;return {p:[p[0]+n[0]*out,p[1]+n[1]*out,e*(p[2]+n[2]*out)],n:[n[0],n[1],e*n[2]]}}
  const num=(q,v)=>typeof q==='function'?q(v):q
  // Part of the nose between two levels and two turns; either edge may slope.
  const skin=(zone,v0,v1,f0,f1,rows,cols,color,coat=C.plain,{out=0,thick=.045}={})=>{for(const e of sides)for(let i=0;i<rows;i++){const a=mix(v0,v1,i/rows),b=mix(v0,v1,(i+1)/rows);for(let j=0;j<cols;j++)cell(zone,(r,c,o)=>{const v=r?b:a;return flip(on(v,mix(num(f0,v),num(f1,v),(j+c)/cols),e,o?out:out-thick),o)},color,coat)}}
  const g0=tube?sill-.12:sill+.05,g1=head+(tube?.20:.30),G=v=>tube?.50:mix(.36,.46,(v-g0)/(g1-g0)),edge=v=>G(v)-(tube?.10:.09),face=v=>tube?.42:.30,cols=tube?6:7
  // Skirt, coloured face and the dark surround of the screen.
  skin(8,base,floor-.12,0,1,2,cols,DARK);const f1=tube?g0-.14:sill-.16
  skin(8,floor-.12,f1,0,face,3,tube?4:3,t.lower);skin(8,floor-.12,f1,face,1,3,cols,t.face)
  if(tube){skin(8,f1,g0,0,.40,1,4,t.band);skin(8,g0,g1+.12,0,.40,3,4,t.band)}else{skin(8,f1,f1+.055,0,edge,1,3,t.stripe);skin(8,f1+.055,g0,0,edge,1,3,DARK);skin(8,g0,head+.03,0,edge,3,3,DARK);skin(8,head+.03,g1+.05,0,edge,1,3,t.band)}
  const from=tube?.40:edge;skin(8,f1,g0,from,1,1,cols,DARK);skin(8,g0,g1,from,G,4,1,DARK);skin(8,g1,g1+(tube?.12:.05),from,1,1,cols,DARK)
  skin(11,g0,g1,G,1,tube?5:6,cols-1,GLASS,C.glass,{out:-.010,thick:.014});if(tube)skin(8,g0,g1-.20,.9994,1,2,1,DARK,C.plain,{out:.004,thick:.05})
  const r0=g1+(tube?.12:.05);skin(7,r0,Math.max(r0+.02,head+.34),0,1,1,cols,t.band);skin(7,Math.max(r0+.02,head+.34),top-.004,0,1,4,cols,tube?t.cap:t.band)
  skin(8,floor-.10,g0-.01,.12,1,3,cols,SEAM,C.plain,{out:-.052,thick:.012})
  // Lamps: a dark housing let into the face, white above, red beside it.
  const L0=tube?floor+.12:floor+.24,L1=L0+(tube?.17:.15),a=tube?.50:.40,b=tube?.74:.62
  skin(9,L0,L1,a,b,1,5,SEAM,C.plain,{out:.006,thick:.03});skin(9,L0+.03,L1-.05,a+.02,a+(b-a)*.42,1,2,LAMP,C.head,{out:.012,thick:.02});skin(9,L0+.03,L1-.05,a+(b-a)*.50,a+(b-a)*.78,1,2,LAMP,C.head,{out:.012,thick:.02});skin(9,L0+.03,L1-.05,a+(b-a)*.84,b-.012,1,1,RED,C.brake,{out:.012,thick:.02});skin(9,L1-.036,L1-.014,a+.015,b-.015,1,4,'#e2f7ff',C.head,{out:.012,thick:.02})
  // Hatch over the coupling, bumper, wipers, rail guard and the marker lamp.
  skin(8,floor-.18,floor+(tube?.02:.30),.80,.815,2,1,SEAM,C.plain,{out:.004,thick:.02});skin(8,floor+(tube?.02:.30),floor+(tube?.035:.315),.80,1,1,2,SEAM,C.plain,{out:.004,thick:.02});skin(8,base+.03,base+.10,.45,1,1,4,'#2b2e33',C.plain,{out:.05,thick:.10})
  for(const e of sides){const q=(v,f,o=.02)=>on(v,f,e,o).p,p0=q(g0+.01,.80),p1=q(mix(g0,g1,.52),.68);B.tube(8,p0,p1,.018,SEAM,C.plain);B.tube(8,q(mix(g0,g1,.22),.66,.012),q(mix(g0,g1,.88),.72,.012),.014,SEAM,C.plain);const h=at2(front-.02,sill-.10,e,0).p;B.box(8,[front-.62,floor+.02,h[2]+e*.01],[.34,.05,.06],SEAM)}
  B.loft(8,[[l-.25,t.wheel+.30,0,.20,.30],[l+.10,t.wheel+.30,0,.24,.34]],SEAM);B.box(8,[l-.45,t.skirt-.24,0],[.10,.24,2*w-.62],'#2b2e33')
  {const v=g1-(kind==='tube'?.075:tube?.12:.05),q=on(v,1,1,.02).p,y=q[1];B.box(9,[q[0]-(tube?.07:.10),y,0],[.03,.17,tube?1.15:1.05],SEAM);B.text(9,t.sign??(tube?'CIRCLE LINE':'ALBION CENTRAL'),q[0]-(tube?.05:.08),y,0,tube?.025:.018,'#ffb648')}
  // The driver's door each side, with its rail, then the desk, seat and back wall.
  for(const e of sides){const x=front-.16,z=at2(x,1.6,e,0).p[2];for(const s of [-.62,.0])sheet(1,e,x+s-.006,x+s+.006,floor,head,SEAM,C.plain,{out:.003,thick:.012,rows:2});B.tube(1,[x-.70,floor+.35,z+e*.035],[x-.70,floor+1.45,z+e*.035],.028,CHROME,C.metal)}
  const X=l-(tube?.52:1.02),dw=2*w-(tube?.5:.8);B.loft(1,[[X-.30,floor+.78,0,.05,dw],[X-.08,floor+.80,0,.12,dw],[X+.22,floor+.88,0,.16,dw-.1]],'#2b3037');B.box(1,[X+.05,floor+.38,0],[.10,.76,dw-.1],'#23272d')
  for(let k=-3;k<4;k++)B.box(1,[X-.07,floor+.885,k*.19],[.012,.07,.14],k&1?'#95dced':'#7fd08a',C.glow);B.tube(1,[X-.18,floor+.80,.34],[X-.20,floor+.97,.34],.035,SEAM,C.plain);B.box(1,[X-.20,floor+.98,.34],[.05,.04,.12],CHROME,C.metal);B.seat(X-1.02,floor+.42,tube?.34:0,.5,'#30343b')
  const wall=l-(tube?2.05:2.65)+.45;for(const e of sides){const z=(w-.06+.36)/2;B.box(1,[wall-.02,(floor+head+.12)/2,e*z],[.05,head+.12-floor,w-.06-.36],t.trim)}B.box(1,[wall-.02,head+.12,0],[.05,.2,1.2],t.trim)
  for(const e of sides)B.text(1,t.name,tube?0:.0,low-.17,e*(side(low-.17)+.004),.036,t.band,e)}
 // Seats, poles, racks and lights. The engine seats passengers by the same sums:
 // see seatAt in native/map_rail_people.inc.
 const inner=cab?l-(tube?2.05:2.65)+.30:l-.15,cushion=(x,y,z,f,wide)=>{
  B.loft(1,[[x-.25,y-.02,z,.10,wide-.04],[x-.18,y,z,.13,wide],[x+.18,y,z,.13,wide],[x+.25,y-.02,z,.10,wide-.04]],t.cloth)
  const X=x-f*.27;B.loft(1,[[X+f*.02,y+.05,z,.12,wide-.02],[X-f*.02,y+.34,z,.11,wide],[X-f*.05,y+.60,z,.09,wide-.06]],t.cloth,C.plain,{axis:'y'})}
 const seats=(a,b)=>{if(tube)for(const e of sides){const n=Math.floor((b-a)/.56),z=e*(w-.37);B.box(1,[(a+b)/2,floor+.19,e*(w-.30)],[b-a,.36,.30],'#787f85')
   for(let k=0;k<n;k++){const x=mix(a,b,(k+.5)/n),s=(b-a)/n-.03;B.loft(1,[[x-s/2,floor+.42,z,.08,.44],[x-s/2+.04,floor+.43,z,.11,.47],[x+s/2-.04,floor+.43,z,.11,.47],[x+s/2,floor+.42,z,.08,.44]],t.cloth);B.box(1,[x,floor+.487,z-e*.02],[s*.52,.008,.30],(t.spots??['#4f79c4','#c84a3c'])[k&1]);B.loft(1,[[x,floor+.48,e*(w-.17),s,.10],[x,floor+.70,e*(w-.13),s,.09],[x,floor+.93,e*(w-.12),s-.06,.06]],t.cloth,C.plain,{axis:'y'})
    if(k)B.box(1,[mix(a,b,k/n),floor+.60,z],[.028,.05,.40],'#d9b23a')}
   for(const x of [a,b])B.box(1,[x,floor+.70,e*(w-.32)],[.03,.95,.52],GLASS,C.glass),B.tube(1,[x,floor+.05,e*(w-.57)],[x,head-.05,e*(w-.57)],.035,'#e2b547',C.metal)}
  else{const n=Math.floor((b-a)/.88);for(let k=0;k<n;k++){const x=mix(a,b,(k+.5)/n),f=k&1?-1:1;for(const e of sides){const z=e*(w-.55);for(const s of sides){cushion(x,floor+.44,z+s*.225,f,.43);B.loft(1,[[x-f*.325,floor+1.06,z+s*.225,.08,.26],[x-f*.335,floor+1.22,z+s*.225,.09,.28]],'#d8d3c5',C.plain,{axis:'y'})}
     B.box(1,[x,floor+.20,z],[.30,.34,.10],'#5c6369');B.tube(1,[x-f*.305,floor+1.06,e*(w-1.025)],[x-f*.33,floor+1.20,e*(w-1.025)],.022,'#e2b547');for(const q of [-1,1])B.box(1,[x+f*.02,floor+.62,z+q*.46],[.34,.04,.035],SEAM)
     // Those who face each other share a table.
     if(f>0&&k+1<n){const m=x+(b-a)/n/2;B.loft(1,[[m-.20,floor+.72,z+e*.02,.03,.80],[m+.20,floor+.72,z+e*.02,.03,.80]],'#c9c6bb');B.box(1,[m,floor+.36,e*(w-.22)],[.06,.70,.10],'#5c6369')}}}
   for(const e of sides){B.loft(1,[[a,head-.05,e*(w-.30),.025,.40],[b,head-.05,e*(w-.30),.025,.40]],'#aeb7bb',C.metal);B.tube(1,[a,head-.01,e*(w-.50)],[b,head-.01,e*(w-.50)],.03,CHROME,C.metal,9)}}}
 const walls=[-l+.12,-door-gap/2,-door+gap/2,door-gap/2,door+gap/2,inner];for(let i=0;i<6;i+=2)if(walls[i+1]-walls[i]>.9)seats(walls[i]+.12,walls[i+1]-.12)
 for(const d of sides)for(const e of sides)for(const s of sides){const x=d*door+s*(gap/2+.06),z=e*(w-.46);if(x<inner)B.tube(1,[x,floor+.02,z],[x,head-.02,z],.036,'#e2b547',C.metal);if(tube&&x<inner)B.tube(1,[x,head-.02,z],[x,head+.16,e*.5],.036,'#e2b547',C.metal)}
 if(tube)for(const d of sides){B.tube(1,[d*door,floor,0],[d*door,head+.20,0],.036,'#e2b547',C.metal);for(const e of sides)sheet(1,e,d*door-.62,d*door+.62,head+.10,head+.24,'#f4f4ee',C.plain,{out:-.10,thick:.02,rows:1}),sheet(1,e,d*door-.55,d*door+.55,head+.165,head+.18,t.stripe,C.plain,{out:-.118,thick:.012,rows:1})}
 const y1=half(.42)&&head+H*(1-(.42/R)**(2/flatter))**(flatter/2)-.13;for(const e of sides){const a=-l+.3,b=inner-.1,n=5;for(let k=0;k<n;k++)B.box(7,[mix(a,b,(k+.5)/n),y1,e*.42],[(b-a)/n-.10,.03,.17],'#fff7de',C.glow);B.tube(1,[a,floor+(tube?1.80:1.98),e*.50],[b,floor+(tube?1.80:1.98),e*.50],.03,'#e2b547',C.metal,9);if(tube)for(let x=a+.5;x<b-.3;x+=.62)if(!doorway(x))B.box(1,[x,floor+1.74,e*.50],[.012,.11,.035],SEAM),B.box(1,[x,floor+1.68,e*.50],[.022,.025,.10],SEAM)}
 return B.blocks
}
// The six as the engine takes them: a coach underneath, with its own body.
// Carriages that were changed in Studio, by name. Whoever has files fills this in.
let changed=new Map()
const drawn=new Map()
export const setCarriages=list=>{changed=new Map(list.map(d=>[d.name,d.blocks]))}
export const changedCarriage=name=>changed.get(name)
export function carriageBlocks(name){
 if(changed.has(name))return changed.get(name)
 const i=carriages.indexOf(name);if(i<0)throw Error('There is no carriage called '+name)
 if(!drawn.has(name))drawn.set(name,carriage(['main','tube','metro'][i>>1],!(i&1)));return drawn.get(name)
}
// One that stands by itself: on a siding, in a yard or in a museum. It is an
// object like any other, so it breaks like one and does not run along the line.
export const railThings={carriage:{group:'Railway',label:'Standing carriage',place:'centre',options:{car:'Train coach'},choices:{car:carriages.map(n=>[n,n])},names:{car:'Which carriage'},
 note:'It stands where you put it and does not run. Change the carriage itself on the Fleet shelf and this one changes too.',
 draw(f,o){for(const b of carriageBlocks(o.car??'Train coach')){const glow=b.coat===C.glow,mat=b.mat===5?5:glow?7:b.color===trainCloth(o.car)?6:4;f.b(b.p[0],b.p[1]-b.s[1]/2,b.p[2],...b.s,parseInt(b.color.slice(1),16),mat)}}}}
const trainCloth=name=>trainKinds[['main','tube','metro'][Math.max(0,carriages.indexOf(name))>>1]].cloth
export function trainDocs({mapVehicle,first,check}){
 return carriages.map((name,i)=>{const kind=['main','tube','metro'][i>>1],t=trainKinds[kind];return check({name,format:1,origin:[0,0,0],next:1,slot:mapVehicle+10,made:first+i,look:2,
  drive:{front:t.bogie+axle,rear:t.bogie+axle,track:1.44,size:2*t.wheel,sizeBack:2*t.wheel,weight:i<2?24:18,power:900,top:75,strong:2.2,seat:5,paint:t.lower},
  blocks:carriage(kind,!(i&1)).map((b,j)=>({...b,id:'c'+j,part:String(b.zone)}))})})}
