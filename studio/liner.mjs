// The cruise liner: 196 m, nine decks, drawn with the shipyard. Everything is
// open to walk through, from the engine room to the sun deck.
import {Yard,hullForm,M,C,S,shade,pick,rnd,always,yaw,tilt,taper} from './shipyard.mjs'
import * as R from './shiprooms.mjs'
import * as L from './shipleisure.mjs'
const {metal,glass,wood,lit,lamp,stone,leaf}=M,both=f=>{f(-1);f(1)},times=(n,f)=>{for(let i=0;i<n;i++)f(i,(i+.5)/n)}
const D4=5,D5=8.6,D6=12.2,D7=15.1,D9=18,D10=21,D11=24.6,T=-5.6,B=-2.2,A=1.4,next={[D4]:D5,[D5]:D6,[D6]:D7,[D7]:D9,[D9]:D10,[D10]:D11}
const W=0xf3f2ec,navy=0x1b3553,teal=0x2d7f8a
const clear=y=>next[y]-y-.22
export function liner({name='Albion Star',seed=3}={}){
 const form=hullForm({name,half:98,beam:14,draft:6.8,deck:D4,bow:.38,bowPower:1.75,deckBow:.64,transom:.74,aftWall:-34,foreWall:34,tonnes:15500,ahead:10,astern:3.4,thrust:7700,turn:.062,lag:2.4,centre:1.7,eye:[70.6,D9+1.65,0],wheel:[71.6,D9+1,0]})
 let show;const Y=new Yard(form),at=(x,y=D4)=>form.at(x,y)
 // ---- Hull, with the main deck's big windows cut into the side above it.
 const gang=[-43.5,43.5],windows=(a,b,y)=>y>6&&y<7.3&&a>=-86.1&&b<=74.1
 Y.hull({colour:navy,deckRgb:0x8d6b4c,step:4,fine:1,top:{y:D5,paint:y=>y>7.3?0xd2a552:W,skip:(a,b,y0)=>windows(a,b,(y0+D5)/2-(D5-D4)/6+.6)||gang.some(g=>Math.abs((a+b)/2-g)<2.1)}})
 for(let a=-98;a<98;a+=4){const b=a+4,m=a+2,w=Math.min(at(a),at(b))-.065,door=gang.some(g=>Math.abs(m-g)<2.1);if(at(a)-at(b)>.5||at(b)-at(a)>.6)continue
  for(const s of [-1,1]){
   if(door)Y.wall(a,s*w,b,s*w,D4,3.6,.13,W,metal,[{at:gang.find(g=>Math.abs(m-g)<2.1),w:1.5,h:2.2}])
   else if(a>=-86&&b<=74)Y.wall(a,s*w,b,s*w,D4+1.2,1.2,.13,W,metal,[{at:m,w:3.3,h:1.2,glass:true,frame:C.dark}])
  }
 }
 // ---- Decks. The main deck comes with the hull.
 const slab=(x0,x1,half,y,rgb=0xcfcabd,mat=metal,t=.2)=>{for(const [u,v] of [[-half,-half/3],[-half/3,half/3],[half/3,half]])Y.deck(x0,x1,u,v,y,t,rgb,mat)}
 slab(-90,78,13.9,D5,C.teak,wood);for(let x=78;x<96;x+=2)Y.b(x+1,D5-.2,0,2,.2,2*Math.min(at(x),at(x+2))-.1,0x6f8a80);for(let x=-98;x<-90;x+=2)Y.b(x+1,D5-.2,0,2,.2,2*Math.min(at(x),at(x+2))-.1,C.teak,wood)
 slab(-88,78,10.8,D6);slab(-86,76,13.9,D7);slab(-76.5,75,13.9,D9);slab(-72,74,13.9,D10,C.teak,wood);slab(-69,-38,13.2,D11,C.teak,wood);slab(38,71,12.6,D11,C.teak,wood)
 both(s=>Y.deck(-38,38,s>0?10:-13.4,s>0?13.4:-10,D11,.18,0xb5553e,wood))
 // Rounded ends. Each deck finishes in half an oval, x1 being where it starts,
 // half its width and R how far it reaches; dir is 1 for the bow, -1 aft.
 const oval=(x1,half,R,dir,n)=>Array.from({length:n+1},(_,i)=>{const a=-Math.PI/2+Math.PI*i/n;return [x1+dir*R*Math.cos(a),half*Math.sin(a)]})
 const apron=(x1,from,half,R,dir,y,rgb,mat,t=.2)=>{const wide=x=>half*Math.sqrt(Math.max(0,1-((x-x1)*dir/R)**2)),far=x1+dir*R,n=Math.max(3,Math.ceil(Math.abs(far-from)/1.1));for(let i=0;i<n;i++){const p=from+(far-from)*i/n,q=from+(far-from)*(i+1)/n,[a,b]=p<q?[p,q]:[q,p],u=wide(a),v=wide(b);if(Math.max(u,v)>.2)Y.b((a+b)/2,y-t,0,b-a,t,2*Math.max(u,v),rgb,taper(mat,Math.max(.05,u),Math.max(.05,v)))}}
 const bend=(pts,f)=>{for(let i=0;i<pts.length-1;i++){const [a,b]=pts[i],[c,d]=pts[i+1],L=Math.hypot(c-a,d-b),turn=-Math.atan2(d-b,c-a);f((a+c)/2,(b+d)/2,L+.05,m=>yaw(m,Math.atan(Math.tan(turn))),i)}}
 // A curved outside wall with a ribbon of dark glass, and a curved glass rail.
 const cowl=(x1,half,R,y,h,{n=18,sill=.85,tall=1.35,dir=1,rgb=W}={})=>bend(oval(x1,half,R,dir,n),(x,z,L,m,i)=>{Y.b(x,y,z,L,sill,.14,rgb,m(metal));Y.b(x,y+sill,z,L,tall,.05,0x5f8796,m(glass));Y.b(x,y+sill+tall,z,L,h-sill-tall,.14,rgb,m(metal));Y.b(x,y+sill-.05,z,L,.07,.2,C.dark,m(metal))})
 const curveRail=(x1,half,R,y,dir,n=12)=>bend(oval(x1,half,R,dir,n),(x,z,L,m)=>{Y.b(x,y+.1,z,L-.08,.92,.02,C.glass,m(glass));Y.b(x,y+1.04,z,L,.06,.1,C.teak,m(wood));Y.b(x,y,z,.05,1.05,.05,W)})
 // ---- Stair and lift cores, on every deck.
 const cores=[[-46,-38],[38,46]]
 const core=(x0,x1,y,h,half,i)=>{const m=(x0+x1)/2
  R.carpet(Y,x0+.1,x1-.1,-5,5,y,pick(R.carpets,Math.round(y)));Y.lights(x0+.6,x1-.6,-4.6,4.6,y+h+.3,{every:3.4,size:[.4,.4]})
  if(y<D10)Y.flight(m-2.6,0,y,next[y],1,2.2,{rgb:0xe6e0d2,tread:pick(R.carpets,Math.round(y))})
  both(s=>{const z=s*(y===D6?4.42:5);Y.wall(x0+.1,z,x1-.1,z,y,h,.1,0xe9e2d2,wood,[{at:x0+.95,w:1.1,h:2.15,trim:C.brass},{at:x1-.95,w:1.1,h:2.15,trim:C.brass}]);
   Y.c(m-2.4,m+2.4,y,y+h,Math.min(z-s*.1,z-s*1.7),Math.max(z-s*.1,z-s*1.7),0xd9cfb8,wood);both(q=>{Y.b(m+q*1.2,y,z-s*1.74,1.5,2.25,.06,C.brass);both(k=>Y.b(m+q*1.2+k*.32,y+.02,z-s*1.78,.61,2.12,.04,0xc6cdd0));Y.b(m+q*1.2,y+2.4,z-s*1.76,.5,.16,.04,C.ink);Y.b(m+q*1.2+.05,y+2.44,z-s*1.79,.08,.08,.02,0xffa040,lit)});Y.b(m,y+1.1,z-s*1.77,.12,.24,.04,C.brass)
  });R.plant(Y,x1-.6,y,-2.7,1.6,Math.round(y)+i);Y.sign('DECK '+(Math.round((y-5)/3)+4),m,y+2.5,3.2,.22,C.brass,2,metal)}
 // A wall across the ship with a pair of openings, and the doors in them.
 const cross=(x,half,y,h,open,rgb=0xe9e2d2,o={})=>Y.wall(x,-half,x,half,y,h,.12,rgb,wood,open.map(([z,w])=>({at:z,w,h:2.12,trim:C.walnut,...o})))
 const zones=[],zone=(y,name,x0,x1,half,h)=>{const id=Y.room(name,x0,x1,-half,half,y,h);zones.push({id,y,x0,x1,half});return id}
 // Join neighbouring rooms on one deck with fire doors at the given places.
 const joint=(a,b,x,list,style=1)=>{for(const [z,w] of list)Y.door(a,b,x,z,w-.04,style)}
 const cabinRow=(kind,a,b,z,s,D,y,h,n0,corr,hall)=>{const ids=[];const n=Math.floor((b-a+.01)/R.cabinWidth[kind]),w=(b-a)/n;for(let i=0;i<n;i++){const id=n0+i*7+(s>0?3:0);(kind==='Suite'?R.suite:R.cabin)(...(kind==='Suite'?[Y,a+(i+.5)*w,y,z,s,D,h,id,{first:!i,w,hall}]:[Y,kind,a+(i+.5)*w,y,z,s,D,h,id,{first:!i,w,corr,hall}]));ids.push(R.lastRoom())}return ids}
 // ---- Outside walls of the decks above the hull.
 const front=(x,half,y,h,rgb=W)=>Y.wall(x,-half,x,half,y,h,.16,rgb,metal,Array.from({length:Math.floor(half*2/2.4)},(_,i,n=Math.floor(half*2/2.4))=>({at:-half+half*2*(i+.5)/n,w:1.5,h:1.1,sill:1,glass:true,frame:C.dark})))

 // ================= Deck 4: dining room, galley, atrium, theatre.
 Y.inside(()=>{const h=clear(D4),q=12.6,rest=[[-7.4,2],[7.4,2]]
  const dine=zone(D4,'Dining room',-90,-62,q,h),cook=Y.cell('Galley',0,-62,-46,-q,6.4,D4,h),way=Y.cell('Wine walk',0,-62,-46,6.4,q,D4,h),ca=zone(D4,'Aft lobby',-46,-38,q,h),den=zone(D4,'Card room',-38,-28.2,q,h),mid=zone(D4,'Library hall',-28.2,-12,3,h),books=Y.cell('Library',mid,-28.2,-12,3,q,D4,h,{x:-20,z:3,w:2.36,h:2.3,style:always}),talks=[-24.2,-16.2].map((x,i)=>Y.cell('Conference room',mid,i?-20.2:-28.2,i?-12:-20.2,-q,-3,D4,h,{x:x-1.8,z:-3,w:.96})),atr=zone(D4,'Atrium',-12,12,q,h),eat=zone(D4,'Trattoria',12,38,q,h),cf=zone(D4,'Forward lobby',38,46,q,h),_=show=zone(D4,'Theatre',46,79,11.6,h)
  for(let x=-86;x<74;x+=4)both(s=>{Y.b(x+2,D4,s*(at(x+2)-.22),4,1.1,.08,x<-62?0x6b3f2a:x>46?0x43252b:0xd9cdb4,wood);Y.b(x,D4,s*(at(x+2)-.3),.22,h,.3,0xe9e2d2,wood)})
  Y.wall(-90,-at(-90)+.4,-90,at(-90)-.4,D4,h,.14,0xe9e2d2,wood)
  // Main dining room: two aisles, a central serving island and a chandelier.
  R.carpet(Y,-89.8,-62.1,-12.5,12.5,D4,0x5c2830);R.dining(Y,-89,-63,-12.3,-3.2,D4,h,seed);R.dining(Y,-89,-63,3.2,12.3,D4,h,seed+9);R.dining(Y,-88,-79,-2.6,2.6,D4,h,seed+3);Y.b(-75.5,D4,0,4.6,.9,2.2,C.walnut,wood);Y.b(-75.5,D4+.9,0,4.8,.05,2.4,0xe6e1d6,stone);times(12,(i,u)=>Y.b(-77.6+u*4.2,D4+.95,(i%3-1)*.7,.3,.06+.1*(i%3),.3,pick([0xffffff,0xd9a441,0x5f9a45,0xc8493a],i),i%4?lit:leaf));R.plant(Y,-72,D4,0,2,1)
  times(3,(i,u)=>{const x=-88+u*24;Y.b(x,D5-.75,0,.08,.5,.08,C.brass);for(let k=0;k<3;k++)Y.b(x,D5-.95-k*.2,0,2.6-k*.7,.08,2.6-k*.7,k%2?C.lamp:0xf8f0da,k%2?lamp:glass)});Y.lights(-89,-63,-12,12,D5,{every:4.6,size:[.35,.35]});times(6,(i,u)=>both(s=>{Y.b(-89+u*26,D4,s*2.95,.4,h,.4,0xe0d3b8,stone);Y.b(-89+u*26,D4+1.9,s*2.95,.5,.3,.5,C.lamp,lamp)}))
  cross(-62,q,D4,h,[[-9.4,1.5],[9.4,2.2]],0x6b3f2a);joint(dine,cook,-62,[[-9.4,1.5]],2);joint(dine,way,-62,[[9.4,2.2]],1);Y.door(den,mid,-28.2,0,5.96,always,2.5);R.plaque(Y,'THE BRITANNIA ROOM',-61.9,D4+2.35,9.4,.24,C.brass,1)
  // Galley to port and amidships, with a hall past it to starboard.
  R.galley(Y,-61.8,-46.2,-12.2,6.2,D4,h,seed);Y.wall(-61.9,6.4,-46.1,6.4,D4,h,.12,0xe9e2d2,wood,[{at:-60.7,w:1.1,h:2.1}]);Y.door(cook,way,-60.7,6.4,1.08,2);R.carpet(Y,-61.9,-46.1,6.5,12.5,D4,0x28506b);Y.lights(-61.5,-46.5,7,12,D5,{size:[.3,.3]});times(5,(i,u)=>{R.picture(Y,-61+u*14,D4+1.4,6.5,1,i+40,1.5,.95);if(i%2)R.sofa(Y,-61+u*14,D4,11.6,2,pick(R.cloths,i),2)});times(20,(i,u)=>Y.b(-58.5+u*11,D4+.4+(i%5)*.36,6.62,.09,.09,.3,pick([0x2f5a3a,0x5a2a2a],i),glass))
  cross(-46,q,D4,h,rest);joint(way,ca,-46,[rest[1]]);Y.door(cook,ca,-46,-7.4,1.96,2)
  cores.forEach(([a,b],i)=>core(a,b,D4,h,q,i))
  // Behind the lifts: the ways down for the crew, and the gangway doors.
  for(const [i,[a,b]] of cores.entries())both(s=>{R.carpet(Y,a+.1,b-.1,s>0?5.1:-12.5,s>0?12.5:-5.1,D4,0x6f7f86);R.plaque(Y,'CREW ONLY',a+4,D4+2.2,s*5.12,.16,C.red,s>0?0:2,0xf2f0e8)})
  cross(-38,q,D4,h,rest);joint(ca,den,-38,rest);cross(38,q,D4,h,rest);joint(eat,cf,38,rest)
  both(s=>gang.forEach((g,i)=>Y.door(i?cf:ca,-1,g,s*12.6,1.46,2,2.15)))
  // Library, card room and conference rooms either side of a hall.
  R.carpet(Y,-37.9,-12.1,-12.5,12.5,D4,0x35645a);R.library(Y,-28,-12.4,3.2,12.4,D4,h,seed);Y.wall(-28.2,3,-12.1,3,D4,h,.1,0x6b3f2a,wood,[{at:-20,w:2.4,h:2.3}]);both(s=>{Y.wall(-28.2,s*8.5,-28.2,s*12.4,D4,h,.1,0xe9e2d2,wood)});Y.wall(-28.2,3,-28.2,5.6,D4,h,.1,0x6b3f2a,wood)
  Y.wall(-28.2,-3,-12.1,-3,D4,h,.1,0xdcd6c8,wood,[{at:-26,w:1,h:2.1,trim:C.walnut},{at:-23,w:3.4,h:1.8,sill:.5,glass:true},{at:-18,w:1,h:2.1,trim:C.walnut},{at:-14.8,w:3.4,h:1.8,sill:.5,glass:true}]);Y.wall(-20.2,-12.4,-20.2,-3.1,D4,h,.1,0xe9e2d2,wood);Y.wall(-28.2,-5.6,-28.2,-3,D4,h,.1,0xe9e2d2,wood);[-24.2,-16.2].forEach((x,i)=>{both(k=>Y.put('meeting',x+k*1.1,D4,-7.6,0,{seed:i+2}));Y.put('whiteboard',x,D4,-12.05,0);Y.put('cooler',x+3,D4,-4,0)})
  both(s=>{R.lounge(Y,-37,-29,s>0?3:-7,s>0?7:-3,D4,h,seed+s)});Y.lights(-37,-13,-12,12,D5,{every:4,size:[.5,.3]})
  // The ways down to the middle holds, railed off.
  // Atrium floor: a compass in stone, reception to port, a bar to starboard.
  Y.deck(-12,12,-12.5,12.5,D4+.02,.02,0xe7dfcf|S.glazed,stone);times(8,(i,u)=>{const r=u*Math.PI*2;Y.b(-2+Math.cos(r)*1.5,D4+.025,Math.sin(r)*1.5,2.6,.012,.35,i%2?C.brass:navy,yaw(stone,-r))});Y.b(-2,D4+.035,0,.9,.012,.9,C.brass)
  R.reception(Y,-2,D4,-9.4,1,8.5,seed);R.bar(Y,-3,D4,9.2,-1,9,{name:'ATRIUM BAR',seed:5});Y.put('piano',5.8,D4,-4.6,1);both(s=>times(2,(i,u)=>{R.sofa(Y,-9+i*5.2,D4,s*4.4,s>0?2:0,pick(R.cloths,i+2),2.2);R.plant(Y,-11.2,D4,s*(6+i*2),2.4,i)}));times(6,i=>Y.post(-6+(i%3)*3.4,D4,(i<3?-1:1)*2.6,i%4));times(2,i=>Y.post(-7+i*8,D4,-7.6,1+i*2,{job:1}));times(6,(i,u)=>both(s=>{const x=-12+u*24;Y.b(x,D4,s*5.4,.5,D10-D4-.3,.5,0xf2ead9,stone);Y.b(x,D4+.1,s*5.4,.6,.3,.6,C.brass)}));Y.lights(-11,11,-12,-6,D5);Y.lights(-11,11,6,12,D5)
  cross(-12,q,D4,h,[[0,5],[-7.4,2],[7.4,2]],0xe9e2d2,{trim:C.brass,h:2.5});joint(mid,atr,-12,[[0,5.04]],always);joint(books,atr,-12,[[7.4,2.04]],always);joint(talks[1],atr,-12,[[-7.4,2.04]],1);cross(12,q,D4,h,[[0,5],[-7.4,2],[7.4,2]],0xe9e2d2,{trim:C.brass,h:2.5});joint(atr,eat,12,[[0,5.04],[-7.4,2.04],[7.4,2.04]],always)
  // Trattoria to port, an art gallery and photo shop to starboard.
  R.carpet(Y,12.1,37.9,-12.5,-3,D4,0xa8794c);R.carpet(Y,12.1,37.9,-3,3,D4,0x7a2f36);R.carpet(Y,12.1,37.9,3,12.5,D4,0x8b8f90);Y.wall(14.4,-3,35,-3,D4,1,.14,C.walnut,wood,[{at:24.7,w:2.2,h:1}]);R.dining(Y,14.6,34.6,-12.3,-4.6,D4,h,seed+21,{pitch:2.6,cloth:0xb5413d});R.plaque(Y,'TRATTORIA ROMA',24.7,D4+2.7,-3,.32,C.lamp,0);R.plaque(Y,'ART GALLERY',24.7,D4+2.7,3,.32,C.lamp,2)
  times(4,(i,u)=>{const x=14+u*22;Y.b(x,D4,7.8,.16,2.5,6.4,0xf4f1ea,wood);both(s=>times(3,(k,v)=>R.picture(Y,x+s*.1,D4+1.05,5+v*5.8,s,i*7+k*3+s,1.5,1.05,true)));Y.b(x+2.6,D4,5.4,.6,1,.6,0xf4f1ea,stone);Y.b(x+2.6,D4+1,5.4,.3,.6,.3,pick([0xd8b24c,0x59636a,0xb35d4f],i),stone);Y.b(x+2.6,D4+1.55,5.4,.5,.24,.18,pick([0xd8b24c,0x59636a,0xb35d4f],i),stone)});Y.lights(13,37,-12,12,D5,{every:3.6,size:[.3,.3]})
  cross(46,q,D4,h,rest);joint(cf,show,46,rest)
  // Theatre: two decks high, the stage towards the bow.
  Y.hole(52,78.8,-10.5,10.5,D5);R.carpet(Y,46.1,66,-12.5,12.5,D4,0x43252b);R.theatre(Y,50.6,65.6,11.6,D4,h,seed,{rows:14,rake:.1});both(s=>{for(let i=0;i<7;i++)Y.b(50.45-i*.28,D4,s*4.87,.28,1.3-i*.186,1.2,0x6a4a35,wood)})
  R.stageSet(Y,68.2,78.6,10.4,D4,7,seed);Y.wall(79,-11.7,79,11.7,D4,3.38,.14,0x2a2a33,wood);Y.wall(78.9,-10.5,78.9,10.5,D5,3.38,.14,0x2a2a33,wood);both(s=>Y.wall(68.2,s*10.5,68.2,s*12.4,D4,3.3,.14,0x5a2328,wood));both(s=>times(5,(i,u)=>{if(u<.6)Y.b(53+u*24,D4,s*12.2,.5,3.3,.35,0x7a2b32,wood);Y.b(53+u*24,D5,s*10.4,.5,3.2,.2,0x7a2b32,wood);Y.b(53+u*24,D5+1.8,s*10.2,.24,.4,.2,C.lamp,lamp)}));times(18,(i,u)=>Y.lamp(53+((i/3)|0)*2.6,(i%3-1)*7,.3,.3,D6))
 })
 // The front of the hull on this deck: chain locker and stores.
 Y.inside(()=>{R.pantry(Y,79.6,85,-8,8,D4,3.2,seed);R.windlass(Y,87,D4,0,1)})

 // ================= Deck 5: promenade outside, a street of shops inside.
 const side5=(a,b,list)=>both(s=>Y.wall(a,s*10.6,b,s*10.6,D5,3.4,.14,W,metal,list.filter(x=>x>a+1.2&&x<b-1.2).map(x=>({at:x,w:x%1?1.5:2.2,h:x%1?2.1:1.7,sill:x%1?0:.8,glass:!(x%1),frame:C.dark}))))
 {const xs=[];for(let x=-86;x<78;x+=3)if(!cores.some(([a,b])=>x>a-1.8&&x<b+1.8))xs.push(x);xs.push(-42.5,42.5);side5(-88,79,xs)}
 front(-88,10.6,D5,3.4);front(79,10.6,D5,3.4)
 Y.inside(()=>{const h=clear(D5),q=10.6,mall=[[0,4]],pair=[[-6.6,1.6],[6.6,1.6]]
  const club=zone(D5,'Night club',-88,-62,q,h),pub=zone(D5,'Pub',-62,-46,q,h),ca=zone(D5,'Aft lobby',-46,-38,q,h),mouth=zone(D5,'Arcade',-38,-36.2,q,h),shops=zone(D5,'Shops',-36.2,-12,2.9,h),atr=zone(D5,'Atrium',-12,12,q,h),cas=zone(D5,'Casino',12,38,q,h),cf=zone(D5,'Forward lobby',38,46,q,h),circle=zone(D5,'Theatre circle',46,79,q,h);Y.wells.push({x:65.4,y:D5,z:0,w:20,l:26.6})
  Y.wells.push({x:0,y:D5,z:0,w:10,l:16})
  R.carpet(Y,-87.8,-62.1,-10.5,10.5,D5,0x2b2338);times(9,(i)=>times(9,(j)=>Y.b(-79.5+i*.98,D5+.014,-3.9+j*.98,.94,.03,.94,(i+j)%2?pick([0x3fa9d8,0xc84f9a,0x7a5ad8,0x3fc89a],i*3+j):0x22242e,(i+j)%2?lit:stone)));R.lounge(Y,-87.5,-80.5,-10,10,D5,h,seed+3,3.4);both(s=>R.lounge(Y,-80,-70.6,s>0?5.4:-10,s>0?10:-5.4,D5,h,seed+7,3.4));R.bar(Y,-66,D5,-7.4,1,6.5,{name:'STARLIGHT',seed:9});R.lounge(Y,-69.6,-62.6,1.5,10,D5,h,seed+5,3.4)
  Y.b(-75.5,D6-.7,0,8.5,.1,.1,C.black);times(10,(i,u)=>{Y.b(-79.5+u*8.5,D6-.95,(i%3-1)*3,.2,.26,.2,C.black);Y.b(-79.5+u*8.5,D6-1,(i%3-1)*3,.15,.05,.15,pick([0xff5a9a,0x5ac8ff,0xffd05a,0x9a7aff],i),lamp)});Y.b(-75.5,D6-1.3,0,.5,.5,.5,0xdfe8ee,lit);Y.b(-70.7,D5,0,1.2,1.1,2.4,C.ink);Y.b(-70.7,D5+1.1,0,.9,.1,1.8,0x59636a);both(s=>Y.b(-70.7,D5,s*2.1,.9,2,.8,C.black))
  times(9,(i)=>Y.post(-79+(i%3)*2.8+(i%2)*.5,D5,((i/3|0)-1)*2.6,i%4));Y.post(-70,D5,0,3,{job:6});Y.lights(-87,-63,-10,10,D6,{every:4.4,size:[.25,.25],rgb:0xffc890})
  cross(-62,q,D5,h,mall,0x4a2f22);joint(club,pub,-62,mall,5)
  R.carpet(Y,-61.9,-46.1,-10.5,10.5,D5,0x6b3a2a);R.bar(Y,-54,D5,-7.2,1,10,{name:'THE ANCHOR',seed:2,rgb:0x4a2a1c});both(k=>times(4,(i,u)=>{R.table(Y,-61+u*14,D5,3+k*0+(k>0?5.6:2.2)-1,1.2,.8,{cloth:C.walnut,set:false});both(t=>R.chair(Y,-61+u*14,D5,3+(k>0?5.6:2.2)-1+t*.72,t>0?2:0,0x7a3a2a));Y.b(-61+u*14,D5+.73,3+(k>0?5.6:2.2)-1,.09,.17,.09,0xc98a2a,glass)}));times(5,(i,u)=>{Y.b(-61+u*14,D6-.5,0,.3,.24,10,0x3a241a,wood)});Y.lights(-61,-47,-9,9,D6,{every:3.6,size:[.25,.25],rgb:0xffc890});R.plant(Y,-47,D5,9,1.6,2)
  cross(-46,q,D5,h,pair);joint(pub,ca,-46,pair);cores.forEach(([a,b],i)=>core(a,b,D5,h,q,i));cross(-38,q,D5,h,pair);joint(ca,mouth,-38,pair);Y.door(mouth,shops,-36.2,0,5.7,always,2.5)
  const names=['PERFUME','WATCHES','FASHION','SWEETS','SOUVENIRS','JEWELS','DUTY FREE','BOOKS'];for(let i=0;i<4;i++)both(s=>{const a=-36.2+i*6;Y.cell(names[i*2+(s>0)],shops,a,a+6,s*2.9,s*10.5,D5,h,{x:a+3,z:s*2.9,w:1.68,h:2.25,style:always});R.shop(Y,a,a+6,s*2.9,s,7.6,D5,h,names[i*2+(s>0)],seed+i*5+(s>0?2:0))});R.carpet(Y,-37.9,-12.1,-2.8,2.8,D5,0xd9cbb0,stone);both(s=>Y.wall(-36.2,s*2.9,-36.2,s*10.5,D5,h,.1,0xe9e2d2,wood));times(4,(i,u)=>{Y.b(-36+u*23,D5,0,.9,.42,1.8,C.walnut,wood);R.plant(Y,-33+u*23,D5,0,1.7,i)});Y.lights(-37,-13,-2.6,2.6,D6,{every:2.6,size:[.4,.4]})
  cross(-12,q,D5,h,mall,0xe9e2d2,{h:2.5,trim:C.brass});joint(shops,atr,-12,mall,always)
  cross(12,q,D5,h,mall,0xe9e2d2,{h:2.5,trim:C.brass});joint(atr,cas,12,mall,always)
  R.carpet(Y,12.1,37.9,-10.5,10.5,D5,0x5a2438);R.casino(Y,12.6,37.4,-10.5,10.5,D5,h,seed);R.plaque(Y,'CASINO ROYALE',12.12,D5+2.75,0,.34,C.lamp,3);Y.lights(13,37,-10,10,D6,{every:4,size:[.3,.3]})
  cross(38,q,D5,h,pair);joint(cas,cf,38,pair);cross(46,q,D5,h,pair);joint(cf,circle,46,pair)
  R.carpet(Y,46.1,52,-10.5,10.5,D5,0x43252b);for(let r=0;r<3;r++)for(let j=0;j<26;j++){const z=-8.4+j*.67;if(Math.abs(z)<.6)continue;Y.b(47.8+r*1.15,D5,z,.42,.42,.5,0x5a2328,wood);Y.b(47.62+r*1.15,D5+.42,z,.1,.6,.54,0xa63a3c,wood)};Y.rail(52,-10.4,52,10.4,D5,C.brass,0x7a2b32,{glass:true});R.bar(Y,49.3,D5,9.9,-1,.01+4,{stools:false,seed:4})
 })
 // Promenade: rails, loungers, lamps, lifebuoys, shuffleboard.
 both(s=>{const seg=[];for(let x=-90;x<77;x+=12)seg.push(x);for(const x of seg)Y.rail(x,s*13.75,Math.min(78,x+12),s*13.75,D5,C.teak,W,{bars:3})
  for(let x=-84,i=0;x<76;x+=6.5,i++){if(Math.abs(Math.abs(x)-42.5)<3)continue;i%4===3?Y.b(x,D5,s*11.05,2.2,.7,.7,C.teak,wood):i%4===1?(R.lounger(Y,x,D5,s*11.8,1,i),R.lounger(Y,x+2.3,D5,s*11.8,1,i+1)):i%4===2?(Y.b(x,D5,s*11.15,1.7,.4,.5,C.teak,wood),Y.b(x,D5+.4,s*10.95,1.7,.5,.08,C.teak,wood)):Y.put('lifebuoy',x,D5+.1,s*10.75,s>0?0:2)}
  for(let x=-86;x<78;x+=5){Y.b(x,D7-.62,s*11.9,.5,.06,.5,C.lamp,lamp);Y.b(x+2.5,D5,s*13.6,.16,6.3,.16,W);if((x+86)%15===5)Y.post(x,D5,s*13.2,s>0?0:2);if((x+86)%40===20)Y.post(x,D5,s*12.4,1,{job:7})}})
 // The bow: anchor gear, bollards, a breakwater, and the mast light.
 for(let x=78;x<98;x+=1)both(s=>{const a=at(x),b=at(Math.min(97.95,x+1));const up=1.1+1.9*((x-78)/18)**1.7;Y.b(x+.5,D5,s*(a+b)/2,Math.hypot(1,a-b)+.05,up,.1,W,yaw(metal,-s*Math.atan2(b-a,1)));Y.b(x+.5,D5+up-.06,s*(a+b)/2,Math.hypot(1,a-b)+.05,.12,.22,W,yaw(metal,-s*Math.atan2(b-a,1)))});both(s=>{Y.post(86,D5,s*5.4,1,{job:7});Y.post(-92,D5,s*1.4,3,{job:7})});R.windlass(Y,84,D5,-2.6,-1);R.windlass(Y,84,D5,2.6,1);both(s=>{R.bollards(Y,81.5,D5,s*8.6);R.bollards(Y,90,D5,s*3.6);Y.b(80.6,D5,s*2.6,.12,.9,5,W,yaw(metal,s*.35))});Y.b(94,D5,0,.22,5,.22,W);Y.b(94,D5+5,0,.3,.24,.3,C.lamp,lamp)
 both(s=>{R.bollards(Y,-94,D5,s*6.6);Y.rail(-97.6,s>0?0:-at(-97.6)+.2,-97.6,s>0?at(-97.6)-.2:0,D5,C.teak,W);R.winch(Y,-92.5,D5,s*3.6)});both(s=>Y.rail(-97.6,s*(at(-96)-.3),-90,s*(at(-94)-.25),D5,C.teak,W))
 // Lifeboats over the promenade.
 both(s=>{for(let i=0,x=-80;x<72;x+=11.2,i++){if(Math.abs(Math.abs(x)-42.5)<4)continue;R.lifeboat(Y,x,D6+.1,s*12.45,s)}})

 // The places in the middle of the cabin decks, a door to each passage.
 const places={[D6]:[[-86,-66,'Kids club',L.kidsClub],[-66,-46,'Arcade',L.arcade],[-38,-12,'Cinema',L.cinema],[12,25,'Art studio',L.artStudio],[25,38,'Launderette',L.launderette],[46,61,'Crew mess',(Y,a,b,half,y,h,s)=>{R.carpet(Y,a+.06,b-.06,-half+.06,half-.06,y,0xc3cbc6,stone);R.crewMess(Y,a+.4,b-4.4,-half+.4,half-.3,y,h,s);both(k=>R.sofa(Y,b-2.4,y,k*3.1,k>0?2:0,pick(R.cloths,k+2),2.4));Y.put('tv',b-.4,y+.2,0,3);R.table(Y,b-2.4,y,0,1.6,.9,{cloth:C.walnut,set:false,h:.45});Y.put('cooler',b-.5,y,2.2,3)}],[61,76,'Housekeeping',L.housekeeping]],
  [D7]:[[-84,-66,'Chapel',L.chapel],[-66,-46,'The Cellar',L.wineRoom],[-38,-12,'Blue Note',L.jazzLounge],[12,25,'Cookery school',L.cookery],[25,38,'Card room',L.cardRoom],[46,61,'Winter garden',L.winterGarden],[61,75,'Reading room',(Y,a,b,half,y,h,s)=>{R.carpet(Y,a+.06,b-.06,-half+.06,half-.06,y,0x5a4638);R.library(Y,a+.3,b-.3,-half+.1,half-.1,y,h,s)}]]}
 const middle=(y,a,b,z0,h,halls,paper,n)=>{
  for(const [p,q,name,draw] of places[y])if(p<b-1&&q>a+1){const x0=Math.max(p,a)+.06,x1=Math.min(q,b)-.06,m=(x0+x1)/2,dark=name==='Cinema'||name==='The Cellar'||name==='Blue Note'||name==='Chapel',service=name==='Housekeeping'||name==='Crew mess'
   const id=Y.cell(name,halls[0],x0,x1,-z0,z0,y,h,{x:m,z:-z0,w:1.66,h:2.1,style:dark?5:service?3:1});Y.door(id,halls[1],m,z0,1.66,dark?5:service?3:1,2.1)
   both(s=>{const panes=[];if(!dark&&!service)for(let x=x0+1.7;x<x1-1.2;x+=2.7)if(Math.abs(x-m)>2.2)panes.push({at:x,w:1.9,h:1.15,sill:1.05,glass:true,frame:C.walnut});Y.wall(x0-.06,s*z0,x1+.06,s*z0,y,h,.1,paper,wood,[{at:m,w:1.7,h:2.12,trim:C.brass},...panes]);R.plaque(Y,name.toUpperCase(),m,y+2.28,s*(z0+.07),.17,C.brass,s>0?0:2);if(dark||service)for(let x=x0+2;x<x1-1;x+=3.2)if(Math.abs(x-m)>1.8)R.picture(Y,x,y+1.45,s*(z0+.06),s,(x*3|0)+n,.9,.6)})
   if(q<b-1)Y.wall(q,-z0+.05,q,z0-.05,y,h,.1,0xe6dfd0,wood)
   Y.lights(x0+.8,x1-.8,-z0+1,z0-1,y+h+.12,{every:dark?4.6:3.2,size:dark?[.22,.22]:[.42,.42],...(dark?{rgb:0xffc890}:{})});draw(Y,x0,x1,z0-.05,y,h,seed+n)
  }}
 // A lounge in the rounded front of a cabin deck, looking out over the bow.
 const nose=(y,x1,half,R0,h,name,ids,wc)=>{const z=y===D6?4.98+.56:5.22+.85,wide=half*.8,reach=R0*.58
  Y.wall(x1,-half,x1,half,y,h,.14,0xe9e2d2,wood,[{at:-z,w:wc-.1,h:2.1,trim:C.walnut},{at:z,w:wc-.1,h:2.1,trim:C.walnut}]);cowl(x1,half,R0,y,h+.18);apron(x1,x1+(y===D6?2:.1),half+.18,R0+.18,1,y,0xcfcabd,metal);apron(x1,x1+1,y===D6?13.9:13.9,R0+.5,1,next[y],0xcfcabd,metal)
  Y.inside(()=>{const id=Y.cell(name,-1,x1,x1+reach,-wide,wide,y,h);both(s=>Y.door(ids[6][+(s>0)],id,x1,s*z,wc-.14,1,2.1))
   apron(x1,x1+.07,half-.1,R0-.1,1,y+.02,y===D6?0x2f5a78:0x6a2f3a,wood,.02);both(s=>{times(3,(i,u)=>{const x=x1+1.5+i*2.1,w=half*Math.sqrt(1-((x-x1)/R0)**2)-1.5;R.sofa(Y,x,y,s*w,s>0?2:0,pick(R.cloths,i+2),1.8);Y.b(x,y,s*(w-1.1),.8,.42,.6,C.walnut,wood);Y.b(x,y+.42,s*(w-1.1),.14,.2,.14,C.lamp,lamp);R.chair(Y,x,y,s*(w-1.9),s>0?0:2,pick(R.cloths,i+4),.6);R.plant(Y,x+1.05,y,s*(w+.25),1.5,i)});R.picture(Y,x1+.09,y+1.4,s*2.2,1,y+s,1.8,.9,true)})
   R.bar(Y,x1+.9,y,0,1,4.6,{name:name.toUpperCase(),seed:y|0});times(2,i=>R.round(Y,x1+R0*.42+i*R0*.24,y,0,.5,pick(R.cloths,i),C.walnut,4,i));both(k=>{for(let j=0;j<2;j++){const x=x1+2.2+j*2.6,z=k*(3.4+j*.1);Y.b(x,y+.03,z,2.3,.012,2.3,pick(R.carpets,j+(k>0?2:0)),wood);R.sofa(Y,x,y,z+k*.95,k>0?2:0,pick(R.cloths,j+3),1.9);both(q=>R.chair(Y,x+q*.55,y,z-k*.95,k>0?0:2,pick(R.cloths,j+5),.6));Y.b(x,y,z,.9,.4,.55,C.walnut,wood);Y.b(x-.2,y+.4,z,.3,.03,.22,pick(R.cloths,j),wood);Y.b(x+.25,y+.4,z,.12,.2,.12,0xe4614f,leaf)}Y.put('bookcase',x1+.36,y,k*(half*.8),1,{seed:k+3});Y.put('bookcase',x1+.36,y,k*(half*.8-1.05),1,{seed:k+5})});Y.put('piano',x1+R0*.62,y,-half*.36,3);both(k=>{Y.b(x1+R0-1.6,y,k*.9,.05,1.1,.05,C.brass);Y.b(x1+R0-1.5,y+1.1,k*.9,.5,.14,.14,C.brass)});Y.lights(x1+.8,x1+reach,-wide+1,wide-1,next[y],{every:2.8,size:[.3,.3]})
   for(let x=x1;x<x1+R0-1;x+=1.1){const w=half*Math.sqrt(1-((x+1.1-x1)/R0)**2)-.1;Y.b(x+.55,next[y]-.24,0,1.1,.05,2*w,0xf1ede2|S.plaster,wood)}
  })}
 // ================= Decks 6 and 7: cabins, along passages as wide as their price.
 const cabins=(y,kind,D,z0,wc,x0,x1,halfOut,n)=>{const h=clear(y),half=z0+wc+D,mid=z0+wc/2,open=both2(mid,wc),paper=pick([0xe6dcc6,0xd9dfd6,0xe6d6cc],n),rug=pick(R.carpets,n),outer={};let ids8
  Y.inside(()=>{
   const list=[[x0,-46],[-46,-38],[-38,-12],[-12,12],[12,38],[38,46],[46,x1]],ids=list.map(([a,b],i)=>{if(i===1||i===3||i===5){const id=zone(y,['','Aft lobby','','Atrium','','Forward lobby'][i],a,b,z0+wc,h);return [id,id]}return [-1,1].map(s=>Y.cell((s>0?'Starboard':'Port')+' passage',0,a,b,s*z0,s*(z0+wc),y,h))})
   Y.wells.push({x:0,y,z:0,w:10,l:16})
   list.forEach(([a,b],i)=>{
    both(s=>{R.carpet(Y,a+.06,b-.06,s>0?z0+.05:-z0-wc+.05,s>0?z0+wc-.05:-z0-.05,y,rug);R.carpet(Y,a+.06,b-.06,s>0?mid-.1:-mid-.1,s>0?mid+.1:-mid+.1,y+.012,shade(rug,34));for(let x=a+1.6;x<b-1;x+=3.4)Y.lamp(x,s*mid,.36,.2,y+h+.3);if(i!==1&&i!==3&&i!==5){const places_=places[y].filter(q=>q[0]<b-1&&q[1]>a+1).map(q=>(Math.max(q[0],a)+Math.min(q[1],b))/2),cut=[a+.1,...places_.flatMap(m=>[m-.95,m+.95]),b-.1];for(let k=0;k<cut.length;k+=2){const u=cut[k],v=cut[k+1];Y.b((u+v)/2,y,s*(z0+.06),v-u,.86,.03,n===1?0x9fb4b8:0x8a5f3f,wood);Y.b((u+v)/2,y+.92,s*(z0+.12),v-u,.06,.06,C.brass);Y.b((u+v)/2,y+.86,s*(z0+.07),v-u,.05,.05,C.walnut,wood)}}})
    if(i===1||i===5){ids8=ids;core(a,b,y,h,half,i);both(s=>{Y.wall(a+.1,s*(z0+wc),b-.1,s*(z0+wc),y,h,.1,paper,wood,[{at:a+2,w:.9,h:2.05,trim:C.walnut}]);Y.cell('Linen store',ids[i][+(s>0)],a,b,s*(z0+wc),s*half,y,h,{x:a+2,z:s*(z0+wc),w:.88,style:3});const z=s*(z0+wc+1.4);R.shelves(Y,a+.5,b-.5,s*(half-.6),y,h,n*9+i,'Linen');both(k=>{Y.b(a+4.5+k,y+.1,z,.9,.7,.55,0x4a6a86);Y.b(a+4.5+k,y+.8,z,.8,.25,.48,0xffffff,wood)});R.plaque(Y,'STAFF',a+2,y+2.15,s*(z0+wc-.06),.12,C.brass,s>0?2:0)})}
    else if(i===3){both(s=>{outer[a+','+s]=cabinRow(kind,a+.06,b-.06,s*(z0+wc),s,D,y,h,n*1000+i*100+(s>0?50:0),paper,ids[i][+(s>0)])})}
    else{const inside=z0-.06;both(s=>{const hall=ids[i][+(s>0)];outer[a+','+s]=cabinRow(kind,a+.06,b-.06,s*(z0+wc),s,D,y,h,n*1000+i*100+(s>0?50:0),paper,hall);});middle(y,a,b,z0,h,ids[i],paper,n*10+i)}
    if(i){cross(a,half,y,h,open.map(([z,w])=>[z,w]),0xe2d9c4,{h:2.1});open.forEach((o,k)=>joint(ids[i-1][k],ids[i][k],a,[o],i===3||i===4?always:1))}
   })
  });
  function both2(m,w){return [[-m,w-.12],[m,w-.12]]}
  return {h,half,outer,ids:ids8}}
 {const {h,ids:ids6}=cabins(D6,'Ocean',4.5,4.98,1.12,-86,76,10.6,1);const xs=[];for(const [a,b] of [[-86,-46],[-46,-38],[-38,-12],[-12,12],[12,38],[38,46],[46,76]])both(s=>{const n=b-a===8?2:Math.floor((b-a-.11)/R.cabinWidth.Ocean),w=(b-a)/n;for(let i=0;i<n;i++)Y.wall(a+i*w,s*10.62,a+(i+1)*w,s*10.62,D6,2.72,.1,W,metal,[{at:a+(i+.5)*w,w:2.1,h:1,sill:.95,glass:true,frame:C.dark}])});nose(D6,76,10.6,10,2.72,'Panorama lounge',ids6,1.12);front(-86,10.6,D6,2.7);apron(-88,-88,10.8,3,-1,D6,C.teak,wood);curveRail(-88,10.6,2.85,D6,-1)}
 for(const [y,x0,x1,n] of [[D7,-84,75,2],]){const {h,outer,ids}=cabins(y,'Balcony',5.2,5.22,1.7,x0,x1,12.12,n)
  // Glass doors, balconies, dividers and rails.
  for(const [a,b] of [[x0,-46],[-46,-38],[-38,-12],[-12,12],[12,38],[38,46],[46,x1]])both(s=>{const lobby=b-a===8,count=lobby?2:Math.floor((b-a-.11)/R.cabinWidth.Balcony),w=(b-a-(lobby?0:.12))/count
   for(let i=0;i<count;i++){const x=a+(lobby?0:.06)+(i+.5)*w;Y.wall(x-w/2,s*12.16,x+w/2,s*12.16,y,h,.1,W,metal,lobby?[{at:x,w:2.3,h:2.2,glass:true,frame:0x6f7a80}]:[{at:x-.62,w:1.16,h:2.15},{at:x+.62,w:1.2,h:2.15,glass:true,frame:0x6f7a80}]);if(!lobby)Y.door(outer[a+','+s][i],-1,x-.62,s*12.16,1.14,1,2.14);Y.b(x+w/2,y,s*13,.05,h-.2,1.6,0xe9ecea,metal);if(!lobby)R.balconySet(Y,x,y,s*12.95,s,n*100+i+(s>0?31:0));Y.rail(x-w/2,s*13.82,x+w/2,s*13.82,y,C.teak,W,{glass:true,every:w})}});
  nose(y,x1,12.1,8,h,'Captain\'s club',ids,1.7);front(x0,12.1,y,h);apron(x0-2,x0-2,13.9,4,-1,y,C.teak,wood);curveRail(x0-2,13.75,3.85,y,-1,14);both(s=>{for(let k=0;k<4;k++)R.lounger(Y,x0-1.3,y,s*(1.5+k*2.6),s>0?0:2,k+n)})}

 // ================= Deck 9: suites off one broad corridor, and the bridge.
 {const h=clear(D9),z0=1.75,D=10.1,xs=[[-74,-46],[-46,-38],[-38,-12],[-12,12],[12,38],[38,46],[46,60]]
  const outer={};Y.inside(()=>{const ids=xs.map(([a,b],i)=>zone(D9,['Aft suites','Aft lobby','Suites','Atrium','Suites','Forward lobby','Grand suites'][i],a,b,i%2?12.12:z0,h)),pass=Y.cell('Officers',0,60,66.5,-1,1,D9,h),helm=zone(D9,'Bridge',66.5,73.4,15.4,h);both(s=>{const id=Y.cell(s>0?'Captain':'Chief officer',pass,60,66.5,s,s*12.1,D9,h,{x:63,z:s,w:.88,style:3});Y.door(id,helm,66.5,s*9.4,1.06,3,2.05)});Y.door(pass,helm,66.5,0,1.9,always,2.4);Y.wells.push({x:0,y:D9,z:0,w:10,l:16})
   xs.forEach(([a,b],i)=>{
    if(i===1||i===5)core(a,b,D9,h,12.1,i),both(s=>{R.lounge(Y,a+.4,b-.4,s>0?5.6:-11.6,s>0?11.6:-5.6,D9,h,i,3.6)})
    else if(i===3)both(s=>{R.carpet(Y,a+.1,b-.1,s>0?5:-12,s>0?12:-5,D9,0x2f4a63);R.library(Y,a+.5,b-.5,s>0?6.6:-12,s>0?12:-6.6,D9,h,i+s)})
    else{both(s=>{for(let x=a+1.8;x<b-1;x+=3.5)R.picture(Y,x+(s>0?.9:0),D9+1.5,s*(z0-.07),-s,(x*5|0)+s,1.1,.7);Y.b((a+b)/2,D9+.04,s*(z0-.06),b-a-.2,.14,.03,C.walnut,wood)});R.carpet(Y,a+.06,b-.06,-z0+.05,z0-.05,D9,0x6e2f3a);R.carpet(Y,a+.06,b-.06,-z0+.35,z0-.35,D9+.012,0x8a4450);both(s=>outer[a+','+s]=cabinRow('Suite',a+.06,b-.06,s*z0,s,D,D9,h,5000+i*100+(s>0?50:0),undefined,ids[i]));for(let x=a+2;x<b-1;x+=4){Y.b(x,D10-.75,0,.06,.42,.06,C.brass);Y.b(x,D10-.95,0,.7,.2,.7,C.lamp,lamp)}both(s=>times(2,(k)=>{const x=a+(b-a)*(k?.96:.52);Y.b(x,D9,s*1.5,.9,.8,.34,C.walnut,wood);Y.b(x,D9+.8,s*1.5,.16,.34,.16,0x4c7f9a,stone);Y.b(x,D9+1.12,s*1.5,.34,.3,.3,pick([0xe4614f,0xf3eef6],k),leaf)}))}
    if(i)cross(a,12.1,D9,h,i===3||i===4?[[0,3.4]]:i===2||i===6?[[0,3.4]]:[[0,3.4]],0xe2d3b4,{h:2.3,trim:C.brass}),joint(ids[i-1],ids[i],a,[[0,3.4]],i===3||i===4?always:5)})
   // Behind the bridge: captain, chief, radio and charts, off a crew passage.
   cross(60,12.1,D9,h,[[0,1.4]],0xe2d3b4);joint(ids[6],pass,60,[[0,1.4]],2);both(s=>{Y.wall(60.1,s*1,66.4,s*1,D9,h,.1,0xe6e4da,wood,[{at:63,w:.9,h:2.05,trim:C.oak}]);Y.wall(66.5,s*1,66.5,s*12.1,D9,h,.1,0xe6e4da,wood,[{at:s*9.4,w:1.1,h:2.05}]);R.carpet(Y,60.1,66.4,s>0?1.1:-12,s>0?12:-1.1,D9,0x3f5870);R.sofa(Y,62,D9,s*11.2,s>0?2:0,C.navy,2.4);Y.put('bookcase',64.6,D9,s*11.75,s>0?2:0,{seed:3});Y.put('desk',64.9,D9,s*4,1);Y.put('bed',61.4,D9,s*6.2,3);Y.put('wardrobe',61.8,D9,s*2,s>0?2:0)})
   Y.lights(60.4,66,-11,11,D10,{every:3.4});R.carpet(Y,66.6,73.3,-12,12,D9,0x46545c)
   for(const [z,w,k] of [[0,3.2,1],[-4.4,3,2],[4.4,3,3],[-10.6,1.8,4],[10.6,1.8,5]])R.console_(Y,72.3,D9,z,w,-1,k);R.console_(Y,68.4,D9,-3.4,4,-1,7);R.console_(Y,68.4,D9,3.4,4,-1,8);Y.b(71.55,D9,0,.18,1,.18,C.walnut,wood);Y.b(71.45,D9+.92,0,.06,.6,.6,C.brass);both(s=>{Y.b(70,D9,s*2.4,.14,.5,.14,C.steel);Y.b(70,D9+.5,s*2.4,.6,.12,.6,C.navy,wood);Y.b(69.72,D9+.62,s*2.4,.12,.75,.56,C.navy,wood);Y.b(70,D9,s*7,2.2,.95,1.2,C.oak,wood);Y.b(70,D9+.95,s*7,1.9,.02,1,0xd6e6ea,lit)});Y.lights(67,73,-11,11,D10,{every:3,size:[.3,.2],rgb:0xffe0b0})
  })
  for(const [a,b] of xs)both(s=>{const lobby=b-a===8,count=lobby||b-a===24?2:Math.floor((b-a-.11)/7),w=(b-a)/count;for(let i=0;i<count;i++){const x=a+(i+.5)*w;Y.wall(x-w/2,s*11.9,x+w/2,s*11.9,D9,h,.1,W,metal,lobby||b-a===24?[{at:x,w:w-1.4,h:2.3,glass:true,frame:0x6f7a80}]:[{at:x+.6,w:w-2.8,h:2.3,glass:true,frame:0x6f7a80},{at:x-w/2+1.35,w:1.2,h:2.15}]);if(!lobby&&b-a!==24)Y.door(outer[a+','+s][i],-1,x-w/2+1.35,s*11.9,1.18,1,2.14);Y.b(x+w/2,D9,s*12.9,.06,h-.2,1.8,0xe9ecea);both(k=>R.balconySet(Y,x+k*1.7,D9,s*12.9,s,i*3+k));Y.rail(x-w/2,s*13.82,x+w/2,s*13.82,D9,C.teak,W,{glass:true,every:2.4})}})
  front(-74,12,D9,h);apron(-76.5,-76.5,13.9,4.5,-1,D9,C.teak,wood);curveRail(-76.5,13.75,4.35,D9,-1,14);both(s=>{Y.rail(-76.5,s*13.75,-74,s*13.75,D9,C.teak,W,{glass:true});for(let k=0;k<4;k++)R.lounger(Y,-77.4,D9,s*(1.6+k*2.3),2-s-1,k+(s>0?3:0))})
  // Bridge glass across the front, with wings out past the side.
  cowl(73.4,15.4,3.4,D9,h,{n:22,sill:.95,tall:1.35});bend(oval(73.4,15.4,3.4,1,22),(x,z,L,m)=>Y.b(x+.14,D9+2.32,z,L,.08,.5,W,m(metal)));apron(73.4,73.4,15.3,3.3,1,D9+.02,0x46545c,wood,.02);both(s=>Y.c(73.4,73.6,D10-.2,D10,s>0?13.9:-15.5,s>0?15.5:-13.9,W));apron(75,75,13.9,8.4,1,D9,0x6f8a80,metal);curveRail(75,13.75,8.2,D9,1,16);both(s=>{Y.wall(60,s*12.1,69.6,s*12.1,D9,h,.14,W,metal,[{at:63.4,w:2,h:1.1,sill:1,glass:true,frame:C.dark}]);Y.wall(69.6,s*12.1,69.6,s*15.4,D9,h,.14,W,metal,[{at:s*13.8,w:2,h:1.2,sill:1,glass:true,frame:C.dark}]);Y.wall(69.6,s*15.4,73.4,s*15.4,D9,h,.14,W,metal,[{at:71.5,w:2.6,h:1.35,sill:.95,glass:true,frame:C.dark}]);Y.c(69.5,73.5,D9-.2,D9,s>0?13.9:-15.5,s>0?15.5:-13.9,W);Y.c(69.5,73.5,D9+h,D10,s>0?13.9:-15.5,s>0?15.5:-13.9,W);Y.b(72.2,D9,s*14.6,.9,1.05,1.1,0x2f3a42);Y.b(72.1,D9+1.05,s*14.6,.6,.04,.9,0x1d4668,lit)})
 }
 // Plaster ceilings over the public rooms.
 Y.inside(()=>{for(const [y,l] of [[D5,[[-90,-62,12.6],[-62,-46,12.6],[-46,-38,12.6],[-38,-12,12.6],[-12,12,12.6],[12,38,12.6],[38,46,12.6],[46,52,12.6]]],[D6,[[-88,-46,10.5],[-46,46,10.5],[46,79,10.5]]],[D7,[[-86,76,10.5]]],[D9,[[-84,75,12.1]]],[D10,[[-78,73.3,12.1]]],[D11,[[-70,-38,12.5],[38,70,12.5]]]])for(const [a,b,w] of l)R.ceiling(Y,a+.05,b-.05,-w,w,y,y===D6&&a<-50?0x6b5a4c:0xf1ede2);for(const [a,b,w] of [[-88,-34,11],[-34,34,12.8],[34,62,11]])R.ceiling(Y,a+.1,b-.1,-w,w,D4,0xe6e8e2)})
 both(s=>{for(const [c,lift,amp,w] of [[teal,1.5,1.1,.55],[C.brass,2.35,.85,.2],[0x7fc4cc,.95,1.25,.24]])for(let x=30;x<92;x+=1.5){const wave=q=>lift+amp*Math.sin((q-30)*.115)+(q-30)*.022,y0=wave(x),y1=wave(x+1.5),y=(y0+y1)/2;const row=-6.8+(Math.floor((y+6.8)/1.3111)+.5)*1.3111,z0=at(x,row)+.05,z1=at(x+1.5,row)+.05;if(y<.95||y>4.6)continue;Y.b(x+.75,y-w/2,s*(z0+z1)/2,Math.hypot(1.5,z1-z0)+.04,w*(.5+.5*Math.sin((x-30)/62*3.14)),.05,c,yaw(metal,-s*Math.atan2(z1-z0,1.5)))}})
 // The atrium, seen from every deck: galleries, glass lifts, a hanging light.
 Y.inside(()=>{
  for(const y of [D5,D6,D7,D9]){Y.hole(-8,8,-5,5,y);both(s=>{Y.rail(-8,s*5.06,8,s*5.06,y,C.brass,C.brass,{glass:true,every:2});if(y===D5&&s>0)Y.rail(8.06,2,8.06,5,y,C.brass,C.brass,{glass:true}),Y.rail(8.06,-5,8.06,-2,y,C.brass,C.brass,{glass:true});else if(s>0)Y.rail(8.06,-5,8.06,5,y,C.brass,C.brass,{glass:true});for(let x=-7;x<8;x+=2)Y.b(x,y-.32,s*5.1,1.3,.1,.1,C.lamp,lamp)});R.carpet(Y,-12+.1,-8.1,-5,5,y,0x7a2f36);R.carpet(Y,8.1,11.9,-5,5,y,0x7a2f36)
   both(s=>{if(y>D5)R.sofa(Y,10.6,y,s*2.6,3,pick(R.cloths,y|0),2.2);R.plant(Y,9.2,y,s*4.5,1.7,(y|0)+s)})
   if(y===D5)both(s=>{R.lounge(Y,-11.6,11.6,s>0?5.8:-10.2,s>0?10.2:-5.8,D5,3.3,s+4,3.9);Y.lights(-11,11,s>0?5.6:-10,s>0?10:-5.6,D6)});Y.lights(-11.8,-8.4,-4,4,next[y],{size:[.3,.3]});Y.lights(8.4,11.8,-4,4,next[y],{size:[.3,.3]})}
  Y.flight(3.14,0,D4,D5,1,3.4,{rgb:0xe9e2d2,tread:0x8a2f38,guard:false})
  both(s=>{const x=-9.6,z=s*1.5;for(const y of [D5,D6,D7,D9])Y.hole(x-1,x+1,z-1,z+1,y);both(a=>both(b=>Y.b(x+a*1.02,D4,z+b*1.02,.09,D10-D4-.3,.09,C.brass)));for(let y=D4,i=0;y<D10-1;y+=3.1,i++)for(const [a,b,l,w] of [[-1,0,.03,1.95],[0,-1,1.95,.03],[0,1,1.95,.03]])Y.b(x+a,y+.05,z+b,l,Math.min(2.95,D10-y-.4),w,C.glass,glass);const cab=s>0?D4:D7;Y.b(x,cab,z,1.8,.1,1.8,0x8a2f38,wood);Y.b(x,cab+2.35,z,1.8,.12,1.8,C.brass);Y.b(x,cab+2.3,z,1.2,.05,1.2,C.lamp,lamp);Y.b(x-.86,cab+.95,z,.05,.06,1.6,C.brass);for(const y of [D4,D5,D6,D7,D9])if(Math.abs(y-cab)>.1)both(q=>Y.b(x+1.02,y,z+q*.48,.04,2.3,.94,0xb9d3da,glass))})
  Y.b(0,D10-6.2,0,.12,6,.12,C.brass);for(let k=0;k<9;k++){const y=D9-.6-k*.62,r=[1.1,1.7,2.1,2.4,2.4,2.1,1.7,1.2,.7][k],n=8+k%2*2;for(let i=0;i<n;i++){const a=i/n*6.283+k*.35;Y.b(Math.cos(a)*r,y,Math.sin(a)*r,.16,.34,.16,i%2?0xfff0cc:0xcfe6ee,i%2?lamp:glass);}both(q=>Y.b(0,y+.36,0,q>0?r*2:.05,.04,q>0?.05:r*2,C.brass))}
  Y.hole(-8,8,-5,5,D10)
 })
 // The skylight over it, a low glass vault on the lido deck.
 both(s=>{Y.c(-8.2,8.2,D10,D10+.7,s>0?5:-5.25,s>0?5.25:-5,W);Y.b(s*8.12,D10,0,.25,.7,10.2,W);for(let i=0;i<8;i++){Y.b(-7+i*2,D10+1.2,s*2.6,1.9,.05,5.35,C.glass,((glass|(1<<28)|((Math.round(0)+4096)<<15))>>>0),0);}});for(let i=0;i<=8;i++)Y.b(-8+i*2,D10+1.12,0,.12,.14,10.3,W);both(s=>Y.b(0,D10+.68,s*5.1,16.4,.6,.1,C.glass,glass))

 // ================= Deck 10: pools, a big buffet aft, spa and gym forward.
 {const h=clear(D10),q=12.6,xs=[[-70,-46],[-46,-38],[38,46],[46,60],[60,70]]
  const ids=[];Y.inside(()=>{xs.forEach(([a,b],i)=>ids.push(zone(D10,['Buffet','Aft lobby','Forward lobby','Spa','Gym'][i],a,b,q,h)))
   R.carpet(Y,-69.9,-46.1,-12.5,12.5,D10,0xc9b48c,stone);R.buffet(Y,-69,-47,12.4,D10,h,seed);Y.lights(-69,-47,-12,12,D11,{every:3.8,size:[.4,.4]})
   core(-46,-38,D10,h,q,0);core(38,46,D10,h,q,1);both(s=>{R.galley(Y,-45.8,-38.2,s>0?5.2:-12.4,s>0?12.4:-5.2,D10,h,s+5);R.lounge(Y,38.4,45.6,s>0?5.3:-12.2,s>0?12.2:-5.3,D10,h,s+9,3.5)})
   cross(-46,q,D10,h,[[0,3.6]],0xe9e2d2,{h:2.4});joint(ids[0],ids[1],-46,[[0,3.6]],1);cross(46,q,D10,h,[[0,3]],0xd5dccf,{h:2.4});joint(ids[2],ids[3],46,[[0,3]],1);R.carpet(Y,46.1,59.9,-12.5,12.5,D10,0xb9c4b4,stone);R.spa(Y,46.5,59.5,12.4,D10,h,seed,ids[3]);Y.lights(47,59,-8,8,D11,{every:3.4,size:[.3,.3],rgb:0xffe0b0})
   cross(60,q,D10,h,[[0,2.4]],0xd5dccf,{h:2.3});joint(ids[3],ids[4],60,[[0,2.4]],1);R.carpet(Y,60.1,69.9,-12.5,12.5,D10,0x4a555c);R.gym(Y,60.4,69.6,-12.3,12.3,D10,h,seed);Y.lights(61,69,-12,12,D11,{every:3.4,rgb:C.cool})})
  const glaze=(a,b,z,n)=>Y.wall(a,z,b,z,D10,h,.12,W,metal,Array.from({length:n},(_,i)=>({at:a+(b-a)*(i+.5)/n,w:(b-a)/n-.5,h:2.3,sill:.4,glass:true,frame:0x6f7a80})));both(s=>{glaze(-70,-46,s*q,8);glaze(-46,-38,s*q,2);glaze(38,46,s*q,2);glaze(46,60,s*q,5);glaze(60,70,s*q,4)})
  const end=(x,id)=>{Y.wall(x,-q,x,q,D10,h,.14,W,metal,[{at:0,w:3,h:2.4},...[-10.4,-7,-3.9,3.9,7,10.4].map(z=>({at:z,w:2.6,h:2.3,sill:.4,glass:true,frame:0x6f7a80}))]);Y.door(id,-1,x,0,2.96,1,2.35)};end(-38,ids[1]);end(38,ids[2]);front(70,q,D10,h);Y.wall(-70,-q,-70,q,D10,h,.14,W,metal,[{at:0,w:3,h:2.4},...[-10.4,-7,-3.9,3.9,7,10.4].map(z=>({at:z,w:2.6,h:2.3,sill:.4,glass:true,frame:0x6f7a80}))]);Y.door(ids[0],-1,-70,0,2.96,1,2.35)
  both(s=>{for(let x=-72;x<74;x+=12)Y.rail(x,s*13.78,Math.min(74,x+12),s*13.78,D10,C.teak,W,{glass:true,every:2})});apron(-72,-72,13.9,4,-1,D10,C.teak,wood);curveRail(-72,13.75,3.85,D10,-1,14);apron(73.5,74,13.9,4.8,1,D10,C.teak,wood);curveRail(73.9,13.75,4.2,D10,1,14)
  both(s=>times(4,(i,u)=>{Y.put('gardenTable',-73.4,D10,s*(2+u*11),0,{seed:i+3})}))
  both(s=>{Y.post(s*13.6,D10,s*5.2,s>0?2:0,{job:7});Y.post(-23,D10,s*5.3,s>0?2:0,{job:1})})
  // Two pools with hot tubs between ranks of loungers, bars and a stage screen.
  R.pool(Y,-30,-17,-4,4,D10,1.35,1);R.pool(Y,15,30,-3.6,3.6,D10,1.35,2);both(s=>{R.hotTub(Y,-33.8,D10,s*4.4);R.hotTub(Y,34,D10,s*4.4)})
  both(s=>{for(let x=-35,i=0;x<36;x+=1.05,i++){if(Math.abs(x)<9.4&&false)continue;if(i%9===8){Y.put('parasol',x,D10+.4,s*7.4,0);continue}for(const z of [7.2,9.3,11.6])if(rnd(i*3+z|0,s+4)>.16)R.lounger(Y,x,D10,s*z,s>0?0:2,i*5+(z|0))}})
  R.bar(Y,-12.4,D10,0,1,.01+3,{stools:false,seed:3});R.bar(Y,11.8,D10,1.4,-1,3.4,{seed:6});Y.b(11.8,D10+2.6,1.4,4.6,.14,4.8,0x2d7f8a,wood);both(a=>both(b=>Y.b(11.8+a*2.1,D10,1.4+b*2.2,.12,2.6,.12,W)));Y.b(-37.55,D11+.6,0,.4,4.4,8.4,C.black);Y.b(-37.32,D11+.8,0,.04,4,8,0x3a86b8,lit);Y.b(-37.3,D11+.8,-1.4,.03,1.4,3.6,0x4fae6a,lit);both(s=>Y.b(-37.6,D11,s*3.4,.3,.7,.3,C.dark))
  for(let x=-36;x<38;x+=6)both(s=>{Y.b(x,D10,s*10.1,.18,D11-D10-.18,.18,W);Y.b(x,D11-.42,s*11.7,.5,.05,.5,C.lamp,lamp)})
 }
 // ================= Deck 11: sun deck, running track, slides, sports, funnel.
 both(s=>{for(let x=-38;x<38;x+=12.7)Y.rail(x,s*13.3,x+12.6,s*13.3,D11,C.teak,W,{glass:true,every:2.1}),Y.rail(x,s*10.08,x+12.6,s*10.08,D11,C.teak,W,{every:2.1});Y.b(0,D11+.004,s*11.7,75.8,.012,.08,0xf2f0e8,lit);for(let x=-69;x<-39;x+=10.3)Y.rail(x,s*13.1,x+10.3,s*13.1,D11,C.teak,W,{glass:true,every:2});for(let x=38;x<70;x+=11)Y.rail(x,s*12.5,x+11,s*12.5,D11,C.teak,W,{glass:true,every:2})});apron(-69,-69,13.2,3,-1,D11,C.teak,wood);curveRail(-69,13.1,2.85,D11,-1,14);apron(71,71,12.6,3,1,D11,C.teak,wood);curveRail(70.9,12.5,2.8,D11,1,14)
 both(s=>{Y.flight(-37.6+0,s*8.9,D10,D11,-1,1.2,{open:true,guard:true,hatch:undefined});for(let i=0;i<7;i++){R.lounger(Y,41+i*1.3,D11,s*10.8,s>0?0:2,i);R.lounger(Y,41+i*1.3,D11,s*8.2,s>0?0:2,i+5)}})
 // The funnel, raked, with the stair tower and slides in front of it.
 const lean=i=>-57.5-i*.62;for(let i=0;i<12;i++){const y=D11+i*.88,w=1-i*.034,c=i<7?teal:i<8?C.brass:navy,x=lean(i);for(const [l,k] of [[10,.42],[9.3,.72],[7.8,.92],[5.4,1]])Y.b(x,y,0,l*w,.9,5.8*w*k,l<9?c:shade(c,-6));if(i===3)both(s=>Y.sign('ALBION',x,y+.1,s*(2.9*w+.05),1.1,0xf6f3ea,s>0?0:2,metal))}Y.b(lean(12)+.2,D11+10.5,0,5.6,.14,3,C.black);both(s=>times(3,(i,u)=>Y.b(lean(12)+(u-.5)*4,D11+10.6,s*.75,.62,1.3,.62,C.black,tilt(metal,.12))));for(let i=0;i<7;i++){const y=D11+6.2+i*.42;both(s=>Y.b(lean(6)-3.2-i*.75,y,s*(1.2+i*.34),2.6-i*.16,.2,1.5,i%2?W:0xe3e6e4,tilt(metal,-.42)))}
 both(s=>{for(let i=0;i<6;i++)Y.b(-68+i*2.6,D11,s*5.6,1.5,1.1+.5*(i%3),1.5,i%2?0xdfe2de:0xc3cbcd);Y.b(-68,D11,s*9.5,.12,2.6,3.4,W)})
 // Sports court between nets.
 Y.b(-46.5,D11,0,13,.03,15,0x3f7a5c,stone);times(2,(i)=>{Y.b(-46.5+(i?6.3:-6.3),D11+.03,0,.08,.012,14.4,0xffffff,lit);Y.b(-46.5+(i?6.6:-6.6),D11,0,.14,3.4,.14,C.dark);Y.b(-46.5+(i?6.3:-6.3),D11+2.7,0,.06,1,1.6,0xffffff);Y.b(-46.5+(i?5.9:-5.9),D11+2.8,0,.5,.05,.5,C.safety)});both(s=>{Y.b(-46.5,D11+.03,s*7.2,12.6,.012,.08,0xffffff,lit);times(5,(i,u)=>Y.b(-53+u*13,D11,s*7.8,.09,3.6,.09,C.dark));times(4,(k)=>Y.b(-46.5,D11+.9*(k+1),s*7.8,12.8,.03,.03,C.dark))})
 // Waterslides: a tower by the aft pool and two runs winding down to it.
 {const tx=-34,tz=0;both(a=>both(b=>Y.b(tx+a*1.6,D10,tz+b*1.6,.22,9.6,.22,W)));Y.b(tx,D10+9.4,tz,3.8,.2,3.8,C.teak,wood);Y.b(tx,D10+12,tz,4.2,.16,4.2,teal,wood);both(a=>both(b=>Y.b(tx+a*1.7,D10+9.6,tz+b*1.7,.1,2.4,.1,W)));Y.rail(tx-1.8,-1.8,tx-1.8,1.8,D10+9.6,C.teak,W);for(let k=0;k<3;k++)Y.flight(tx+(k%2?1.35:-1.35)-(k%2?0:0),k%2?.8:-.8,D10+k*3.13,D10+(k+1)*3.13,k%2?-1:1,.7,{going:.17,guard:false,open:true,rgb:W});
  both(s=>{const n=52,c=s>0?0xe8a03a:0xd8485a;let p=null;for(let i=0;i<=n;i++){const t=i/n,a=t*Math.PI*4.2,r=2.6+Math.sin(t*Math.PI)*1.6,x=tx+2+t*9+Math.sin(a)*r*.9,z=s*(2.2+3.4*Math.sin(t*Math.PI)+(1-Math.cos(a))*1.1),y=D10+9.5-t*7.9;const v=[x,y,z];if(p){const dx=v[0]-p[0],dz=v[2]-p[2],L=Math.hypot(dx,dz),m=yaw(wood,-Math.atan2(dz,dx));Y.b((v[0]+p[0])/2,Math.min(v[1],p[1]),(v[2]+p[2])/2,L+.16,.1,1.05,c,m);for(const k of [-1,1])Y.b((v[0]+p[0])/2-dz/L*k*.5,Math.min(v[1],p[1])+.08,(v[2]+p[2])/2+dx/L*k*.5,L+.14,.42,.07,shade(c,24),m);if(i%7===3)Y.b(x,D10,z,.16,y-D10,.16,W)}p=v}})}
 // Forward: an observation lounge, radar mast, domes and satellite dishes.
 Y.inside(()=>{const id=Y.room('Crow\'s nest',50,63,-7.4,7.4,D11,2.7);Y.door(id,-1,50,0,2.4,1,2.3);R.carpet(Y,50.1,62.9,-7.3,7.3,D11,0x2f4a63);R.lounge(Y,54,62.6,-7,7,D11,2.7,4,3.4);R.bar(Y,53,D11,5.6,-1,4,{seed:11});Y.lights(51,62,-6,6,D11+3,{every:3.4,size:[.25,.25]})})
 Y.wall(50,-7.4,50,7.4,D11,2.7,.14,W,metal,[{at:0,w:2.44,h:2.34},{at:-4.6,w:4,h:1.9,sill:.5,glass:true},{at:4.6,w:4,h:1.9,sill:.5,glass:true}]);both(s=>Y.wall(50,s*7.4,63,s*7.4,D11,2.7,.14,W,metal,[0,1,2,3].map(i=>({at:51.8+i*3.2,w:2.8,h:1.9,sill:.5,glass:true}))));Y.wall(63,-7.4,63,7.4,D11,2.7,.14,W,metal,[0,1,2,3,4].map(i=>({at:-5.8+i*2.9,w:2.6,h:1.9,sill:.5,glass:true})));Y.deck(49.6,63.6,-7.8,7.8,D11+2.92,.22,W)
 {const x=57,y=D11+2.92;Y.b(x,y,0,1.6,4,1.2,W);Y.b(x-.3,y+4,0,.9,4.2,.8,W);Y.b(x,y+4,0,3,.14,6,W);Y.b(x,y+4.2,0,.4,.5,.4,C.dark);Y.b(x,y+4.7,0,.24,.3,3.6,0xe9e6da);Y.b(x-.3,y+8.2,0,.2,2.2,.2,W);Y.b(x-.3,y+10.4,0,.26,.24,.26,C.lamp,lamp);both(s=>{Y.b(x,y+4.14,s*2.5,.2,.6,.2,W);Y.b(60.5,y,s*4.8,1.9,.4,1.9,W);Y.b(60.5,y+.4,s*4.8,2.4,1.5,1.7,0xfafaf6,wood);Y.b(60.5,y+.4,s*4.8,1.7,1.5,2.4,0xfafaf6,wood);Y.b(60.5,y+1.9,s*4.8,1.6,.4,1.6,0xfafaf6,wood);Y.b(53,y,s*5,1.8,1,1.4,0xc3cbcd)})}
 Y.sign('SUN DECK',46.8,D11+.5,-12.3,.4,C.brass,0,metal)
 // Flags of lights fore and aft, and the name on the bow and the stern.
 times(40,(i,u)=>{const x=57-u*112,sag=Math.sin(u*Math.PI)*5;Y.b(x,D11+11-u*1.2-sag,0,.16,.2,.16,pick([0xffe2ae,0xffd070],i),lamp)})
 both(s=>{Y.sign(name,55,D4+.16,s*14.02,.9,navy,s>0?0:2,metal)});Y.sign(name,-98.08,D4+1.5,0,.9,navy,3,metal);Y.sign('SANDHAVEN',-98.08,D4+.4,0,.6,navy,3,metal)

 // ================= Below the main deck. Six holds: port and starboard, aft,
 // amidships and forward. Machinery at the bottom, stores and crew above.
 Y.inside(()=>{
  const half=(x,y)=>at(x,y)-.55
  Y.platform(-88,86,T,0x77827f,metal,{t:.08});Y.platform(-90,-34,B,0x8f9a96);Y.platform(-34,34,B,0x8f9a96);Y.platform(34,84,B,0x8f9a96);Y.platform(-92,-34,A,0xa9b0a8);Y.platform(-34,34,A,0xa9b0a8);Y.platform(34,86,A,0xa9b0a8)
  const down=[[-44.4,0,2],[39.8,1,3],[-36+4,4,5]]
  both(s=>{const S=s>0;
   // The ways down: three flights, one above another.
   for(const [x,p,t] of down){const z=s*(x===-32?10.6:8.6);Y.flight(x,z,A,D4,1,1.1,{hatch:S?t:p,rgb:0x59636a,tread:0x7f8b8d,rail:0xd9b23c})
    for(const [a,b] of [[B,A],[T,B]]){const [u,v]=x===-32?[-32.6,a===B?9.1:7.9]:x>30?[35.4,8.6]:[x+(a===B?-6.2:-12.4),9],w=Math.min(v,half(u,a)-1,half(u+4.6,a)-1),n=Y.wells.length;Y.flight(u,s*w,a,b,1,.95,{rgb:0x59636a,tread:0x7f8b8d,rail:0xd9b23c,open:true});Y.wells.length=n}}
   // --- Amidships: main engines two decks high, generators, boilers, tanks.
   Y.hole(-20,16,S?2.2:-7,S?7:-2.2,B);for(const [a,b,c,d] of [[-20,2.1,16,2.1],[-20,7.1,16,7.1],[-20.1,2.1,-20.1,7.1],[16.1,2.1,16.1,7.1]])Y.rail(a,s*b,c,s*d,B,0xd9b23c,0x59636a)
   R.engine(Y,-11,T,s*4.5,14,1+s,{h:4});R.engine(Y,8,T,s*4.5,12,3+s,{h:4});times(9,(i,u)=>R.generator(Y,-30+i*5.2,T,s*9.6,i));[[-26,1.1,.16,0xb3543a],[0,.7,.12,0x4a7a96],[2,1.6,.2,0xc4cdd0]].forEach(([x,z,r,c],i)=>R.pipe(Y,-32,30,T+2.4+i*.35,s*z,r,c));R.pipe(Y,-32,30,B-.6,s*6.75,.22,0xc9b23c);R.pipe(Y,-30,28,B-.5,s*11.6,.16,0x3f7a5c)
   R.tank(Y,19,25,s>0?2.4:-7,s>0?7:-2.4,T,2.5,0x8a6a48,'FUEL OIL');R.tank(Y,26.5,32,s>0?2.4:-7,s>0?7:-2.4,T,2.5,0x4a7a96,'FRESH WATER');Y.b(-29,T,s*4.6,4.4,2.6,3.6,0xa8413a);R.pipe(Y,-31,-20.2,T+2.95,s*4.6,.3,0xaab4b8);Y.b(-29,T+.8,s*4.6+s*1.85,1,1,.1,C.ink);Y.b(-29,T+1,s*4.6+s*1.92,.6,.5,.03,0xff9040,lit)
   Y.lights(-32,32,S?1:-12,S?12:-1,B-.05,{every:6.4,rgb:C.cool});Y.lights(-32,32,S?8:-12,S?12:-8,A,{every:5,rgb:C.cool})
   R.switchboard(Y,-18,14,s*8.3,s,B,s);R.switchboard(Y,-18,14,s*11.8,-s,B,s+4);R.console_(Y,22,B,s*4.6,4,-1,5);R.console_(Y,24.5,B,s*4.6,3,-1,6);Y.wall(18.5,s*.4,18.5,s*7.4,B,3.4,.1,0xcfd6d2,metal,[{at:s*1.4,w:1,h:2.05},{at:s*4.6,w:4,h:1.3,sill:1,glass:true}]);Y.wall(18.5,s*7.4,33.5,s*7.4,B,3.4,.1,0xcfd6d2,metal);R.workshop(Y,-33,-21,S?1:-7,S?7:-1,B,3.4,2)
   // Deck A amidships: hospital to starboard, crew mess to port, then bunks.
   Y.wall(-33.5,s*7.6,33.5,s*7.6,A,3.3,.1,0xe3e6e0,wood,[{at:-24,w:1,h:2.05,trim:0x59636a},{at:-4,w:1,h:2.05,trim:0x59636a},{at:20,w:1,h:2.05,trim:0x59636a}]);[-24,-4,20].forEach(x=>Y.leaf(x,A,s*7.6,.98,3));if(S){R.medical(Y,-32,-10,.4,7.4,A,3.3,2);R.medical(Y,-9.6,8,.4,7.4,A,3.3,5)}else{R.crewMess(Y,-32,-10,-7.4,-.4,A,3.3,2);R.galley(Y,-9.6,8,-7.4,-.4,A,3.3,8)}Y.wall(-9.8,s*.3,-9.8,s*7.5,A,3.3,.1,0xe3e6e0,wood);Y.wall(8.2,s*.3,8.2,s*7.5,A,3.3,.1,0xe3e6e0,wood);R.lounge(Y,9,33,S?.8:-7,S?7:-.8,A,3.3,s+12,3.3)
   Y.lights(-33,33,S?.6:-13,S?13:-.6,D4-.1,{every:5,rgb:C.cool});{const n=17,w=2.5;for(let i=0;i<n;i++)R.cabin(Y,'Crew',-24.5+(i+.5)*w,A,s*9,s,4,3.3,7000+i*7+s,{first:!i,w,corr:0xe3e6e0})}Y.wall(18.2,s*9,33.5,s*9,A,3.3,.1,0xe3e6e0,wood);R.shelves(Y,19,33,s*11.2,A,3.3,s+4,'Linen',s)
   // --- Aft: electric motors and shafts, steering gear, laundry, workshops.
   Y.b(-46,T,s*4.6,7,.3,3.6,0x59636a);Y.b(-46,T+.3,s*4.6,5.4,2.5,3,0x3f6a86);times(6,(i,u)=>Y.b(-48.6+u*5.2,T+.3,s*4.6,.14,2.6,3.12,0x2f5268));R.pipe(Y,-86,-49,T+1.3,s*4.6,.28,C.steel);for(let x=-84;x<-52;x+=6)Y.b(x,T,s*4.6,.9,1.1,1.2,0xd0a13c);R.tank(Y,-64,-54,S?7.4:-11.4,S?11.4:-7.4,T,2.4,0x8a6a48,'LUBE OIL');R.tank(Y,-76,-66,S?7.2:-10.8,S?10.8:-7.2,T,2.4,0x3f7a5c,'BALLAST');times(3,(i)=>{Y.b(-38-i*3.4,T,s*9.6,2.4,1.5,1.5,0x4a7a62);R.pipe(Y,-39.6-i*3.4,-36.6-i*3.4,T+1.9,s*9.6,.16,0x3f7a5c)});Y.lights(-86,-36,S?1:-11,S?11:-1,B-.05,{every:6,rgb:C.cool})
   R.workshop(Y,-60,-46,S?.8:-6,S?6:-.8,B,3.4,s);R.pantry(Y,-78,-62,S?.8:-9,S?9:-.8,B,3.4,s+2);Y.wall(-61,s*.3,-61,s*half(-61,B),B,3.4,.1,0xcfd6d2,metal,[{at:s*7.2,w:1.1,h:2.05}]);Y.wall(-45.4,s*.3,-45.4,s*6,B,3.4,.1,0xcfd6d2,metal,[{at:s*3,w:1.1,h:2.05}]);R.switchboard(Y,-44,-36,s*1.1,s,B,s+9);Y.lights(-78,-36,S?1:-12,S?12:-1,A,{every:5,rgb:C.cool})
   R.laundry(Y,-60,-46,S?.6:-6.6,S?6.6:-.6,A,3.3,s);Y.wall(-60.2,s*6.8,-35,s*6.8,A,3.3,.1,0xe3e6e0,wood,[{at:-53,w:1.4,h:2.05},{at:-38,w:1.1,h:2.05}]);Y.wall(-60.2,s*.3,-60.2,s*6.8,A,3.3,.1,0xe3e6e0,wood);R.shelves(Y,-44,-36,s*1.2,A,3.3,s,'Linen',s);{const w=2.5;for(let i=0;i<9;i++)R.cabin(Y,'Crew',-82.5+(i+.5)*w,A,s*7,-s,6.4,3.3,7400+i*7+s,{first:!i,w,corr:0xe3e6e0});for(let i=0;i<13;i++)R.cabin(Y,'Crew',-81+(i+.5)*w,A,s*8.4,s,3.9,3.3,7500+i*7+s,{first:!i,w,corr:0xe3e6e0})}Y.lights(-82,-36,S?7:-8.4,S?8.4:-7,D4-.1,{every:4,size:[.5,.2],rgb:C.cool})
   // --- Forward: cold rooms, dry stores, pumps, the thruster, crew cabins.
   R.tank(Y,46,56,S?1.6:-8.6,S?8.6:-1.6,T,2.5,0x4a7a96,'BALLAST');times(5,(i)=>{Y.b(37+i*1.8,T,s*3,1,1.2,1.4,i%2?0x3f7a5c:0xd0a13c);R.pipe(Y,36+i*1.8,37.6+i*1.8,T+1.5,s*3,.14,0x4a7a96)});Y.b(64,T,s*1.9,3.4,2,2.4,0x3f6a86);R.pipe(Y,38,72,T+2.7,s*1,.16,0x4a7a96);Y.lights(36,70,S?.8:-7,S?7:-.8,B-.05,{every:6,rgb:C.cool})
   R.coldRoom(Y,47,53,S?1:-5.6,S?5.6:-1,B,3.3,'MEAT',s>0?1:3);R.coldRoom(Y,53.4,59,S?1:-5.6,S?5.6:-1,B,3.3,'FISH',2);R.pantry(Y,60,70,S?.6:-5,S?5:-.6,B,3.3,s+7,'Tins');R.pantry(Y,35,45,S?.6:-6,S?6:-.6,B,3.3,s+11);Y.lights(36,72,S?.8:-9,S?9:-.8,A,{every:5,rgb:C.cool})
   {const w=2.5;for(let i=0;i<13;i++)R.cabin(Y,'Crew',46.5+(i+.5)*w,A,s*5,-s,4.4,3.3,7700+i*7+s,{first:!i,w,corr:0xe3e6e0});for(let i=0;i<6;i++)R.cabin(Y,'Crew',46.5+(i+.5)*w,A,s*6.4,s,3.9,3.3,7800+i*7+s,{first:!i,w,corr:0xe3e6e0})}Y.lights(36,80,S?5:-6.4,S?6.4:-5,D4-.1,{every:4,size:[.5,.2],rgb:C.cool});R.gym(Y,35,45,S?.4:-6.4,S?6.4:-.4,A,3.3,s)
  })
 })
 // ---- What it touches the quay with.
 for(let x=-98;x<98;x+=7){const a=x,b=Math.min(98,x+7),w=Math.max(.6,(at(a,2)+at(b,2))/2);Y.solid(a,b,-6.8,D5+.9,w)}Y.solid(-88,79,D5+.9,D7,13.6);Y.solid(-86,76,D7,D10,13.9);Y.solid(76,84,D6,D9,8.5);Y.solid(69.5,73.5,D9-.2,D10,15.5);Y.solid(-72,71,D10,D11,13.4);Y.solid(-68,-53,D11,D11+10,3);Y.solid(49.6,63.6,D11,D11+3,7.8)
 Y.stop('Atrium',6.5,D4,2.9,2.6).stop('The Britannia Room',-64,D4,9.2,2.9).stop('Theatre',49,D5,0,0).stop('Ocean Buffet',-47.5,D10,0,3.14).stop('Pool deck',-10,D10,-6,2.7).stop('Bridge',70.6,D9,0,0)
 return Y.finish()
}
