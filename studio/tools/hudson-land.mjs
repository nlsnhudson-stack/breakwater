// Hudson Land, the theme park east of the Metrocentre: five parts round a lake, each with
// its own ground, trees and signs, inside a tall fence with one gate. Lays it on the saved map, and
// lays it afresh when run again; nothing outside it is touched.
//   node tools/hudson-land.mjs            say what it would do
//   node tools/hudson-land.mjs --write    do it
import {fileURLToPath} from 'node:url'
import path from 'node:path'
import {layout} from './layout.mjs'
import {loadMap,saveMap} from '../store.mjs'
import {pieceAt,pieces,pieceName,rideOf,ways_,track} from '../rides.mjs'
import {hash} from '../bell-frame.mjs'
import {inside,edgeDistance} from '../areas.mjs'
export const at=[1050,-1180],wide=300,deep=190,north=-128,gateX=140
const mark='hudson' // everything laid here says so, which is how it is found again
export function clear(m){for(const k of ['objects','buildings','areas','ways','spots','cars'])if(m[k])m[k]=m[k].filter(o=>o.by!==mark);delete m.park}
export function hudsonLand(m){
 clear(m);const had=Object.fromEntries(['objects','buildings','areas','ways','spots','cars'].map(k=>[k,new Set(m[k])])),T=layout(m,at),{rect,poly,thing,road}=T
 // ---- Outside: the road, the car parks and the forecourt
 road('Street','Hudson Way',[-128,220],[-40,220],[60,220],[150,220],[236,220])
 rect('Park',0,229,wide,284,{pitch:300,edge:'Hedge',name:'Hudson Car Park'});for(const [x,n] of [[30,'Comet'],[74,'Galleon'],[170,'Gallopers'],[214,'Wheel']]){rect('Car park',x,234,x+36,280,{name:n+' car park',edge:'None',full:86});thing('Notice board',x+18,232.6,2,{title:n.toUpperCase()});rect('Path',x+14,226,x+22,234,{open:true,edge:'None'})}
 rect('Path',134,226,146,240,{open:true,edge:'None'});T.cross('Hudson Way',140,220);T.cross('Hudson Way',48,220);T.cross('Hudson Way',232,220)
 // ---- Inside: grass to the fence, with one way in and six ways out in a hurry
 const exits=[[wide,-32,1],[wide,86,1],[0,-32,3],[0,96,3],[52,deep,0],[236,deep,0]],side=([x,z])=>z===north?{side:0,at:x}:x===wide?{side:1,at:z-north}:z===deep?{side:2,at:wide-x}:{side:3,at:deep-z}
 rect('Park',0,184,wide,203,{open:true,edge:'None',pitch:600,name:'Hudson Land'});rect('Park',0,north,wide,deep,{pitch:600,edge:'Park fence',name:'Hudson Land',gates:[{side:2,at:wide-gateX,wide:19.2},...exits.map(e=>({...side(e),wide:4.9}))]})
 for(const [x,z,t] of exits)thing('Park exit',x,z,t)
 // ---- Paths. Each is a line to walk along; the ground, lamps and visitors all follow it.
 const paved=[],busy=[],nodes=[],links=[],spots=[]
 const spline=(p,shut)=>{const out=[],n=p.length,g=i=>shut?p[(i+n)%n]:p[Math.max(0,Math.min(n-1,i))];for(let i=0;i<(shut?n:n-1);i++){const [a,b,c,d]=[g(i-1),g(i),g(i+1),g(i+2)],m=Math.max(2,Math.round(Math.hypot(c[0]-b[0],c[1]-b[1])/3.5));for(let q=0;q<m;q++){const t=q/m;out.push([0,1].map(v=>.5*(2*b[v]+(c[v]-a[v])*t+(2*a[v]-5*b[v]+4*c[v]-d[v])*t*t+(3*b[v]-a[v]-3*c[v]+d[v])*t*t*t)))}}out.push(shut?out[0]:p[n-1]);return out}
 const zone=(x,z)=>Math.abs(x-gateX)<27&&z>96?0:x<126?(z>46?1:2):z<50?3:4,ground=['Square','Boards','Red earth','Blue paving','Brick paving'],edge=[0xb9b2a4,0x6e5236,0x8a8078,0xc9ced6,0xd8d0c0],rim=['Path','Gravel','Gravel','Yard','Path']
 const normal=(L,i)=>{const a=L[Math.max(0,i-1)],b=L[Math.min(L.length-1,i+1)],l=Math.hypot(b[0]-a[0],b[1]-a[1])||1;return [(b[1]-a[1])/l,-(b[0]-a[0])/l]}
 const later=[],ribbon=(L,w,use,first,last)=>{const a=[],b=[];for(let i=first;i<=last;i++){const [nx,nz]=normal(L,i);a.push([L[i][0]+nx*w/2,L[i][1]+nz*w/2]);b.unshift([L[i][0]-nx*w/2,L[i][1]-nz*w/2])}return [use,[...a,...b]]}
 const node=(x,z,near=4)=>{let i=nodes.findIndex(n=>Math.hypot(n[0]-x,n[1]-z)<near);return i<0?nodes.push([x,z])-1:i},tie=(a,b)=>{if(a!==b&&!links.some(([p,q])=>p===a&&q===b||p===b&&q===a))links.push([a,b])}
 const lines=[],path=(pts,w,{shut,own}={})=>{const L=spline(pts,shut),n=L.length-1;lines.push({L,w});let from=0;for(let i=1;i<=n;i++){const z=own??zone(...L[i]);if(i===n||z!==(own??zone(...L[i+1]))){later.push([...ribbon(L,w+.5,rim[z],from,i),0],[...ribbon(L,w,ground[z],from,i),1,'None',edge[z]]);from=i}}
  for(let i=0;i<n;i++)paved.push(ribbon(L,w,'',i,i+1)[1]);const mine=nodes.length;let last=-1,gone=0;for(let i=0;i<=n;i++){if(i)gone+=Math.hypot(L[i][0]-L[i-1][0],L[i][1]-L[i-1][1]);if(!i||i===n||gone>(w<6?6.5:12)){const end=!i||i===n,by=nodes.slice(0,mine).map((p,j)=>[Math.hypot(p[0]-L[i][0],p[1]-L[i][1]),j]).filter(([d])=>d<13).sort((a,b)=>a[0]-b[0])[0],k=node(...L[i],end?5:4);if(end&&k>=mine&&by)tie(k,by[1]);if(last>=0)tie(last,k);last=k;gone=0}}}
 const pad=(use,x0,z0,x1,z1,level=2)=>{later.push([use,[[x0,z0],[x1,z0],[x1,z1],[x0,z1]],level]);paved.push([[x0,z0],[x1,z0],[x1,z1],[x0,z1]])}
 const disc=(use,x,z,r,level=2,trim)=>{const p=Array.from({length:22},(_,i)=>[x+r*Math.cos(i/22*2*Math.PI),z+r*Math.sin(i/22*2*Math.PI)]);later.push([use,p,level,'None',trim]);paved.push(p)}
 const on=(x,z,m=0)=>paved.some(p=>inside(p.map(([x,z])=>({x,z})),x,z)||m&&edgeDistance(p.map(([x,z])=>({x,z})),x,z)<m),clear_=(x,z,r)=>!busy.some(b=>x>b[0]-r&&x<b[2]+r&&z>b[1]-r&&z<b[3]+r),keep=(x,z,a,b=a)=>busy.push([x-a,z-b,x+a,z+b])
 const main=[[140,114],[112,120],[88,126],[62,131],[36,126],[19,105],[15,78],[19,48],[38,18],[63,1],[92,-10],[125,-17],[158,-13],[190,-4],[222,2],[254,10],[278,30],[286,62],[280,98],[262,121],[236,129],[208,127],[178,122]]
 const ring=Array.from({length:14},(_,i)=>{const a=i/14*2*Math.PI;return [140+36*Math.sin(a),76+25*Math.cos(a)]})
 path(main,8,{shut:true});path(ring,7,{shut:true});path([[140,101],[140,114]],12,{own:0})
 path([[136,51],[128,30],[131,8],[125,-17]],6.5);path([[175,82],[200,76],[226,80],[254,74],[286,62]],6.5,{own:4});path([[107,66],[98,50],[104,24],[92,-10]],6)
 path([[62,131],[65,146],[64,158],[40,162.5],[16,160]],5,{own:1});path([[236,129],[239,142],[237,158],[222,163],[208,160],[206,146],[208,127]],5.5,{own:4});path([[239,148],[252,148],[262,147],[264,134],[262,121]],5,{own:4})
 disc('Path',140,114,15.9,1.5);disc('Square',140,114,15,2,edge[0]);disc('Yard',125,-20,13.9,1.5);disc('Square',125,-20,13,2,edge[0])
 // ---- Main Street, in from the gate: shops down both sides
 pad('Square',129,122,151,deep+.4);pad('Square',118,deep+.4,162,212);pad('Square',20,203,260,212)
 T.shops(1,129,138,170,['Hudson Gifts','Sweet Factory','Toy Box','Photo Shop'],3,{floors:2,schemes:[21,8,26,4]});T.shops(3,151,138,170,['Ice Cream Parlour','Hudson Bakery','Magic Shop','Coffee House'],5,{floors:2,schemes:[4,16,25,8]})
 busy.push([116,136,129,172],[151,136,164,172]);thing('Park gate',gateX,deep)
 keep(gateX,deep,12,3)
 const street=[[140,124],[140,138],[140,152],[140,166],[140,179],[140,197],[140,208]];for(const s of [-1,1]){const k=street.map(([x,z])=>nodes.push([x+s*5.5,z])-1);for(let i=1;i<k.length;i++)tie(k[i-1],k[i]);tie(k[0],node(140,114,8))}
 const outside=[[30,207.5],[92,207.5],[134.5,208],[145.5,208],[190,207.5],[250,207.5]].map(([x,z])=>node(x,z,.5));for(let i=1;i<outside.length;i++)tie(outside[i-1],outside[i])
 // ---- Water in the middle
 thing('Park lake',140,76,0,{a:27,b:16});keep(140,76,28.5,17.5);for(let i=0;i<20;i++){const a=i/20*2*Math.PI;spots.push([140+33.6*Math.cos(a),76+22.6*Math.sin(a),a+Math.PI,i%3===0?2:i%3])}
 for(let i=0;i<10;i++){const a=(i+.5)/10*2*Math.PI,x=140+30.4*Math.cos(a),z=76+19.4*Math.sin(a);thing('Street bench',x,z,Math.abs(Math.cos(a))>.75?(Math.cos(a)>0?1:3):Math.sin(a)>0?0:2)}
 // ---- The rides: each fenced off on its own plot, with an apron to queue on and a way to the path
 const C=[124,-52],rides=[['Coaster station',...C,0],['Ferris wheel',72,76,1,{r:16,n:16}],['Swing ship',86,153,2],['Longship',43,150,2],['Chair swing',78,29,2],['Dodgem hall',62,-24,0],['Drop tower',206,-25,0],['Waltzer',250,-15,0],['Gallopers',210,98,0],['Junior wheel',246,99,0]]
 const half={'Coaster station':[18,5],'Ferris wheel':[18,5],'Swing ship':[9.5,5.5],Longship:[9.5,5.5],'Chair swing':[10.5,10.5],'Dodgem hall':[10.5,7.5],'Drop tower':[5.5,5.5],Waltzer:[9,9],Gallopers:[8.5,8.5],'Junior wheel':[8,4.5]},edges=['None','Fence','Fence','Railings','Picket fence']
 const spin=([x,z],t)=>{for(let i=0;i<t;i++)[x,z]=[z,-x];return [x,z]},box=(x,z,t,a,b,c,d)=>{const [p,q]=[spin([a,b],t),spin([c,d],t)];return [x+Math.min(p[0],q[0]),z+Math.min(p[1],q[1]),x+Math.max(p[0],q[0]),z+Math.max(p[1],q[1])]}
 for(let i=0;i<pieces();i++){const [x,,z]=pieceAt(i);thing(pieceName,C[0]+x,C[1]+z,0,{n:i})}
 for(const [master,x,z,t,own] of rides){thing(master,x,z,t,own);const R=rideOf(master,own),W=ways_(R),[a,b]=half[master],end=W.queue.at(-1),g=zone(x,z),plot=box(x,z,t,-a-1,-b-1,a+1,R.zf+.2),apron=box(x,z,t,-8.6,R.zf-.1,8.6,end[1]-2.6)
  if(master!=='Coaster station')later.push(['Park',[[plot[0],plot[1]],[plot[2],plot[1]],[plot[2],plot[3]],[plot[0],plot[3]]],-1,edges[g]]);busy.push(plot,apron);pad(ground[g],...apron,3)
  const q=spin(end,t),o=spin(W.out,t),e=[x+q[0],z+q[1]],f=[x+o[0],z+o[1]],c=lines[0].L.concat(lines[1].L,lines[4].L),near=c.reduce((m,p)=>Math.hypot(p[0]-e[0],p[1]-e[1])<Math.hypot(m[0]-e[0],m[1]-e[1])?p:m)
  const mid=spin([0,end[1]-3.2],t);path([[x+mid[0],z+mid[1]],near],13,{own:g});const n=nodes.push(e)-1,m=nodes.push(f)-1;tie(n,m);for(const k of [n,m]){const from=nodes[k],best=nodes.map((p,i)=>[Math.hypot(p[0]-near[0],p[1]-near[1]),i]).filter(([,i])=>i!==n&&i!==m&&i<nodes.length).sort((a,b)=>a[0]-b[0]);tie(k,best[0][1]);}
  for(const [dx,k] of [[6.4,0],[7.6,2],[-7.4,0],[-8,1],[5,3]]){const p=spin([dx,end[1]-3.6+Math.abs(dx)%1.5],t);spots.push([x+p[0],z+p[1],Math.atan2(z-z-p[1],x-x-p[0]),k])}}
 // The haunted house, and a walk to it from Main Street.
 path([[150,181.5],[166,181.5],[187,181.5]],4.5,{own:4});thing('Park haunted house',180,170,0);keep(180,170,8.6,9.5)
 const rail=track().pts.filter((_,i)=>i%4===0).map(q=>[C[0]+q.p[0],C[1]+q.p[2],q.p[1]]),low=(x,z,r)=>rail.some(q=>Math.hypot(q[0]-x,q[1]-z)<r)
 // ---- What gives each part its look
 for(const [x,z,t,title,theme] of [[107,121.5,1,'PIRATE COVE',0],[17,62,0,'WILD WEST',1],[176,-9,1,'SPACE PORT',2],[283,82,0,'SPACE PORT',2],[177,121.8,3,'FUN FAIR',3],[106,-14.5,3,'WILD WEST',1]]){thing('Park arch',x,z,t,{title,theme,w:10});keep(x,z,t%2?1.5:6,t%2?6:1.5)}
 thing('Park mountain',72,-114,0,{w:42,h:16,seed:3});keep(72,-114,22,8)
 const set=(master,x,z,t=0,own,r=1.6)=>{thing(master,x,z,t,own);keep(x,z,r)}
 // Pirates: boats drawn up, guns, pots and barrels under the palms.
 for(const [x,z,t] of [[106,106,1],[30,112,0],[62,118,2],[24,140,1]])set('Cannon',x,z,t);for(const [x,z] of [[104,134],[22,120],[64,142]]){set('Rowing boat',x,z,1,{seed:x%3+1},2.2);set('Lobster pots',x+3.5,z+2,0,{seed:x%4+1})}for(const [x,z] of [[108,100],[46,136],[28,92]])set('Barrel tables',x,z,0,undefined,2)
 // The West: straw, logs, a well, carts and tents.
 for(const [x,z] of [[30,42],[46,30],[86,-22],[100,6]])set('Straw stack',x,z,z&1,undefined,3);for(const [x,z] of [[34,-4],[94,10]])set('Farm trailer',x,z,1,undefined,2.4);set('Village well',56,22,0);for(const [x,z] of [[26,8],[40,-8],[44,42]])set('Log store',x,z,0);for(const [x,z] of [[22,-22],[28,-27],[34,-21]])set('Tent',x,z,x&1,{seed:x%4+1},2.6)
 // Space: dishes and steel, and a stage with a big screen over the food.
 set('Radar',276,2,3,undefined,4.5);set('Radar',180,-26,0,undefined,4.5);for(const [x,z] of [[170,14],[200,18],[262,40]])set('Sculpture',x,z,0,{seed:x%5+1},2.4);pad('Blue paving',202,24,246,56);path([[224,24],[222,2]],8,{own:3});path([[224,56],[226,80]],6,{own:3});for(let i=0;i<12;i++)thing('Park picnic table',208+i%4*7.5,34+Math.floor(i/4)*6.5,i&1,{seed:1+i%6});set('Big screen',241.5,40,3,undefined,7);keep(224,40,23,17);{const k=[[224,22],[205,26],[205,54],[224,58]].map(([x,z])=>node(x,z,5));for(let i=1;i<4;i++)tie(k[i-1],k[i])}
 // The fair: small rides, a maze, a slide and a pool for the children.
 set('Helter skelter',273,140,3,undefined,5);set('Hedge maze',190,147,0,undefined,11.5);set('Paddling pool',222.5,147,0,undefined,9.5);for(const [m,x,z,r] of [['Trampoline',246,142,2.2],['Trampoline',252,142,2.2],['Roundabout',246,154,2.6],['Swings',254,154,3],['Climbing frame',263,155,2.8],['Carousel',270,98,6.5]])set(m,x,z,0,undefined,r);for(let i=0;i<5;i++)set('Crazy golf hole',202+i*5,172,0,{seed:i+1},2.6)
 for(let i=0;i<8;i++)thing('Park picnic table',28+i%4*8,166+Math.floor(i/4)*6,i&1,{seed:1+i%6});keep(40,169,16,6);later.push(['Park',[[10,-123.5],[290,-123.5],[290,-44],[10,-44]],-1,'Fence'])
 // ---- Entertainers: a few boards beside a path, and room in front for people to stop and watch
 const shows=[],perform=(x,z,t,kind)=>{const n=kind===4?16:11,[fx,fz]=spin([0,1],t);shows.push(kind);for(let i=0;i<n;i++){const row=i%2,a=(i/(n-1)-.5)*2.1,r=(kind===4?4.6:3.9)+row*1.1+(i*7%5)*.07,dx=fx*Math.cos(a)-fz*Math.sin(a),dz=fz*Math.cos(a)+fx*Math.sin(a);crowd.push([x+dx*r,z+dz*r,Math.atan2(-dz,-dx),4])}},crowd=[]
 const food=['BURGERS','CANDY FLOSS','HOT DOGS','ICE CREAM','DONUTS','PIZZA','FISH AND CHIPS','SLUSH'];let nth=0;const places=[[140,114]]
 const beside=(line,at,s,master,own,d=3.4,a=3)=>{const {L,w}=lines[line],i=Math.round(at*(L.length-1)),[nx,nz]=normal(L,i),x=L[i][0]+s*nx*(w/2+d),z=L[i][1]+s*nz*(w/2+d),dx=-s*nx,dz=-s*nz,t=Math.abs(dx)>Math.abs(dz)?(dx>0?1:3):dz>0?0:2;if(!clear_(x,z,a-.2)||on(x,z,1.9))return false;const g=zone(x,z),[p,q]=t%2?[a+1,a]:[a,a+1],m=spin([0,2.6],t);later.push([ground[g],[[x+m[0]-p,z+m[1]-q],[x+m[0]+p,z+m[1]-q],[x+m[0]+p,z+m[1]+q],[x+m[0]-p,z+m[1]+q]],0]);thing(master,x,z,t,own);keep(x,z,a);if(master==='Park act')perform(x,z,t,own.act);nth++;return true}
 thing('Park act',140,114,0,{act:4});keep(140,114,3.6);perform(140,114,0,4)
 for(const [want,kind,many] of [[0,5,2],[1,1,2],[2,2,2],[3,3,2],[4,0,2],[4,5,1],[1,5,1],[3,5,1],[2,0,1],[0,0,1]])for(let k=0,got=0;k<240&&got<many;k++){const line=[0,1,2,3,4,5][k%6],L=lines[line]?.L;if(!L)continue;const at=((Math.floor(k/6)*.381966+want*.13+kind*.07)%1),p=L[Math.round(at*(L.length-1))];if(zone(...p)!==want||shows.some((_,i)=>i&&Math.hypot(places[i]?.[0]-p[0],places[i]?.[1]-p[1])<26))continue;const s=k%12<6?1:-1,was=shows.length;if(beside(line,at,s,'Park act',{act:kind},3,3.3)){places[was]=p;got++}}
 // ---- A stage in every part, with room before it; then whatever people need, wherever there is a gap beside a walk
 const along=(want,k)=>{const line=k%6,L=lines[line].L,at=(Math.floor(k/6)*.381966+want*.21)%1,p=L[Math.round(at*(L.length-1))];return zone(...p)===want?[line,at,k%12<6?1:-1,p]:null}
 for(const [want,show] of [[1,0],[2,1],[3,2],[4,3]])for(let k=0;k<900;k++){const w=along(want,k);if(!w||want===3&&w[3][0]<150||want===1&&w[3][0]>100)continue;const was=m.objects.length;if(!beside(w[0],w[1],w[2],'Park stage',{show},5.2,5.3))continue;const o=m.objects.at(-1).master==='Park stage'?m.objects.at(-1):m.objects.slice(was).find(o=>o.master==='Park stage'),[fx,fz]=spin([0,1],o.turn??0),x=o.x-at[0],z=o.z-at[1];for(let i=0;i<18;i++){const a=(i%9-4)*.95,r=4.6+Math.floor(i/9)*1.1+(i*7%5)*.07;crowd.push([x+fx*r+fz*a,z+fz*r-fx*a,Math.atan2(-fz,-fx),4])}break}
 for(const [i,[want,kind]] of [[1,4],[4,4],[3,4],[4,0],[1,0],[2,1],[4,1],[3,2],[2,2],[4,3],[1,3],[3,5],[2,5],[1,6],[2,6],[3,6],[4,6],[2,7],[3,7]].entries())for(let k=i*5;k<900;k++){const w=along(want,k);if(w&&beside(w[0],w[1],w[2],'Park service',{use:kind,seed:i+1},2.7,2.9))break}
 // Space Port: whatever is nearest to where it is wanted and clear of the walks and the track.
 for(const [kind,px,pz,r,seed] of [[0,190,-34,4.6,1],[1,266,24,5.2,1],[2,184,22,3.4,1],[3,272,48,3,1],[5,214,8,2.6,1],[2,250,2,3.4,3],[0,236,-34,4.6,2],[3,176,-32,3,2],[2,196,62,3.4,2]]){let best=null;for(let x=130;x<294;x+=2)for(let z=-38;z<60;z+=2){const d=Math.hypot(x-px,z-pz);if(best&&d>=best[2]||zone(x,z)!==3||!clear_(x,z,r)||on(x,z,r+.4)||low(x,z,r+3))continue;best=[x,z,d]}if(best)set('Park space set',best[0],best[1],[0,1,2,3][(kind+seed)&3]&(kind===0||kind===1?0:3),{set:kind,seed},r)}
 thing('Park space set',223,13,0,{set:4,seed:1});thing('Park space set',158,-13,1,{set:4,seed:2})
 for(let i=0;i<46;i++){const k=i%4,own=k===1?{seed:i%6}:k===3?undefined:{seed:i%6,title:food[(i*3)%8]};beside(0,(i+.5)/46,i%2?1:-1,k===1?'Park game stall':k===3&&i%8===3?'Public toilet':k===3?'Coffee cart':'Park kiosk',k===3&&i%8!==3?{seed:i%3+1}:own)||beside(0,(i+.5)/46,i%2?-1:1,k===1?'Park game stall':'Park kiosk',k===1?{seed:i%6}:{seed:i%6,title:food[(i*3)%8]})}
 // ---- Lamps, seats, bins and signs along every path
 for(const [j,{L,w}] of lines.entries()){if(j>5&&![6,7,8].includes(j))continue;let gone=4,k=0;for(let i=1;i<L.length-1;i++){gone+=Math.hypot(L[i][0]-L[i-1][0],L[i][1]-L[i-1][1]);if(gone<8)continue;const [nx,nz]=normal(L,i),s=k%2?1:-1,x=L[i][0]+s*nx*(w/2+1.1),z=L[i][1]+s*nz*(w/2+1.1);if(on(x,z,.3)||!clear_(x,z,.8))continue;gone=0;const g=zone(x,z),t=Math.abs(nx)>Math.abs(nz)?(s*nx>0?3:1):s*nz>0?2:0;k++
   if(k%5===0){thing('Litter bin',x,z);keep(x,z,.6)}else if(k%5===3){thing('Street bench',x,z,t);keep(x,z,1.2)}else if(k%15===4){thing('Town map',x,z,t);keep(x,z,1)}else{thing(g===0||g===4?'Avenue lamp':'Street lantern',x,z,t);keep(x,z,.7)}
   if(k%3===0)spots.push([L[i][0]-s*nx*(w/2-1),L[i][1]-s*nz*(w/2-1),Math.atan2(-s*nz,-s*nx),k%4])}}
 for(const [a,b,z] of [[190,250,133.4],[30,92,135.6]])T.line('Bunting',a,z,b,z,20);for(const z of [142,158,174])T.line('Bunting',130.5,z,149.5,z,19)
 for(let i=0;i<3;i++)thing('Park flower island',140,130+i*17,0,{seed:i+1,r:1.7});for(const [x,z] of [[133,-26],[116,-26]])thing('Park flower island',x,z,0,{seed:x%7,r:1.6});for(let a=0;a<6;a++)thing('Park flower island',140+11.5*Math.cos(a*1.047+.52),114+11.5*Math.sin(a*1.047+.52),0,{seed:a+1,r:1.5})
 // ---- Ground laid in order: plots, rims, paths, squares
 later.forEach((a,i)=>a.i=i);later.sort((a,b)=>a[2]-b[2]||a.i-b.i).forEach(([use,pts,level,edge,trim])=>poly(use,pts,{open:true,edge:edge??'None',name:'Hudson Land',...(trim?{trim}:{}),...(level===0||level===1.5?{under:true}:{}),...(use==='Park'?{pitch:600}:{})}))
 // ---- Trees: thick between one part and the next, so each comes as a surprise, and never under the coaster
 const woods=[['Cherry','Street tree'],['Palm tree','Palm tree','Bush'],['Scots pine','Fir','Scots pine','Bush'],['Silver birch','Lombardy poplar','Topiary'],['Cherry','Silver birch','Oak','Topiary']],beds=[]
 for(let i=0;i<42;i++)for(let k=0;k<45;k++){const h=hash(i*733+k*9176+5),x=4+i*7.05+(h%100-50)*.045,z=north+5+k*6.95+((h>>>7)%100-50)*.045;if(z>deep-3.5||x>wide-4||on(x,z,2.3)||!clear_(x,z,2.6))continue;const d=Math.min(...rail.map(q=>Math.hypot(q[0]-x,q[1]-z)));if(exits.some(e=>Math.hypot(e[0]-x,e[1]-z)<7))continue;if(d<8){if(h%3===0&&d>2.6)thing('Bush',x,z,0,{seed:1+h%3});continue}
  const g=z<-34?2:zone(x,z),edge=Math.min(x,wide-x,z-north,deep-z)<9;if(!edge&&h%10>6){if(!on(x,z,7))continue;if(h%10===7&&beds.push(1))thing('Flower bed',x,z,h&1,{seed:1+h%5});else if(h%10===8)thing('Rockery',x,z,h&1,{seed:1+h%6});continue}const list=woods[g];thing(list[(h>>>4)%list.length],x,z,h&3,{seed:1+(h>>>6)%3,...(list[0]==='Palm tree'&&list[(h>>>4)%list.length]==='Palm tree'?{h:5+h%4}:{})})}
 // ---- At the gate and along the road
 for(const [x,t] of [[121,0],[124.5,0],[155.5,0],[159,0]])thing('Ticket booth',x,194,t,{seed:x%3|0});for(const s of [-1,1])for(let i=0;i<4;i++)thing('Crowd barrier',gateX+s*(2.9+3*(i>>1)),194+i%2*2.6,1);for(const x of [126,154])thing('Town map',x,186.6,0);thing('Telephone box',161,206,0);for(const s of [-1,1])for(let i=0;i<3;i++)thing('Flagpole',gateX+s*(13+i*3),200)
 thing('Signpost',-100,212,1,{title:'Hudson Land'});T.line('Street lantern',-90,212.6,250,212.6,34,0);thing('Bus shelter',92,213,0);thing('Bus shelter',190,213,0);for(let i=0;i<11;i++)if(Math.abs(i-5)>1)thing('Bollard',122+i*3.6,211)
 for(let i=0;i<3;i++)thing('Hire bikes',104-i*7,206,0);for(const x of [8,22,36,68,82,96,110,168,182,196,212,252,268,284])thing(['Street tree','Cherry','Silver birch'][x%3],x,196.5,x&3,{seed:1+x%3})
 // ---- The parade goes round the main walk, and round the band in the square
 const turn_=main_=>{let p=main_.slice(0,-1).map(q=>{const d=Math.hypot(q[0]-140,q[1]-114);return d<7.6?null:q}),i=p.findIndex((q,i)=>q&&!p[(i+1)%p.length]);p=[...p.slice(i+1),...p.slice(0,i+1)].filter(Boolean);const ang=q=>Math.atan2(q[1]-114,q[0]-140);let a=ang(p.at(-1)),b=ang(p[0]);if(a<0)a+=2*Math.PI;if(b<0)b+=2*Math.PI;for(let s=1;s<9;s++){const t=a+(b-a)*s/9;p.push([140+7.4*Math.cos(t),114+7.4*Math.sin(t)])}
  const out=[];for(let i=0;i<p.length;i++){const [a,b]=[p[i],p[(i+1)%p.length]],l=Math.hypot(b[0]-a[0],b[1]-a[1]),n=Math.max(1,Math.round(l));for(let s=0;s<n;s++)out.push([a[0]+(b[0]-a[0])*s/n,a[1]+(b[1]-a[1])*s/n])}for(let k=0;k<4;k++){const old=out.map(q=>q.slice());out.forEach((q,i)=>{for(const v of [0,1])q[v]=.5*old[i][v]+.25*(old.at(i-1)[v]+old[(i+1)%old.length][v])})}return out}
 const parade=turn_(lines[0].L);for(let i=crowd.length-1;i>=0;i--)if(parade.some(p=>Math.hypot(p[0]-crowd[i][0],p[1]-crowd[i][1])<1.9))crowd.splice(i,1)
 m.park={parade:parade.map(([x,z])=>[+(x+at[0]).toFixed(3),+(z+at[1]).toFixed(3)]),nodes:nodes.map(([x,z])=>[x+at[0],z+at[1]]),links,spots:[...crowd,...spots].slice(0,400).map(([x,z,a,k])=>[x+at[0],z+at[1],a,k])}
 const n={};for(const k in had){n[k]=0;for(const o of m[k]??[])if(!had[k].has(o)){o.by=mark;n[k]++}}return n
}
if(process.argv[1]&&path.resolve(process.argv[1])===fileURLToPath(import.meta.url)){
 process.chdir(path.join(path.dirname(fileURLToPath(import.meta.url)),'..'))
 const m=loadMap('British map'),n=hudsonLand(m);console.log(JSON.stringify(n));if(process.argv.includes('--write'))console.log('Saved',saveMap(m))
}
