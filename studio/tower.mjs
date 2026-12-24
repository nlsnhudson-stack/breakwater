// The Del Boy flats: a council tower with two flats to a landing. Every floor
// shares one plan, and four different fronts can be put on it.
//   street          x runs right, z runs into the building
//   living | bedroom | living     The bedroom over the entrance belongs to
//   kitchen|  lift   |kitchen     the left flat on even floors and to the
//   bath   | landing | bath       right one on odd floors.
//   bed    |  stairs | bed
import {draw,recipe,slope,hash} from './bell-frame.mjs'
import {recipes as bell,tint,accent,storey,depth,plastered,enamel} from './bell-recipes.mjs'
import {roomDoor,evening,masonry,window as sash,lightGlass,head,lining,railing,cornice,course,quoins} from './facades.mjs'
import {arrange,furnished,objects} from './furnish.mjs'
const brick=3,metal=4,pane=5,wood=6,lamp=32775,post=256,T=.32
const iron=0x25333b,steel=0x89969d,ember=0xffdb99,glass=0x92bcce,concrete=0xa9a498,chalk=0xefe9d8,ink=0x18232a,screed=0x8d8a83
const both=fn=>{fn(-1);fn(1)}
const repeat=(w,pitch,fn)=>{const n=Math.max(1,Math.round(w/pitch));for(let i=0;i<n;i++)fn((i+.5)*w/n-w/2,i,n)}
const roll=(seed,k,n)=>hash(seed*131+k*17+5)%n
const proud=(f,x,y,w,h,out,c,mat=0)=>f.b(x,y,(.02-out)/2,w,h,out+.02,c,mat)
// Core half width, outside of the core wall, and the lines the rooms share.
const CI=1.39,CO=1.57,H=storey-.18
const lines={living:3.74,wet:5.8,bed:7.69,kitchen:4.34,bath:7.09,hall:2.71,lift:3.16,landing:4.92,stair:6.72,half:8.8,rear:10.18}
const entry=5.8,boxRoom=2.3

export const looks={
 'Concrete balconies':{note:'1960s brick and concrete with coloured balcony panels',scheme:8,win:{kind:'Modern',cols:1}},
 'Precast panels':{note:'grey concrete panels with deep window boxes',scheme:3,win:{kind:'Modern',cols:1},mat:0,C:{wall:0xb3ada0,relief:0xa39d91,stone:0xc6c0b2,joinery:0x5d6468}},
 'Red brick':{note:'warm brick, stone bands and iron railings',scheme:12,win:{kind:'Casement',cols:1,rows:2},C:{wall:0x93453a,relief:0x7a3630,stone:0xcfc3aa,joinery:0xefe9d8}},
 Refurbished:{note:'new coloured cladding, grey windows and glass balconies',scheme:23,win:{kind:'Metal strip'},mat:0,C:{wall:0x8b9296,relief:0x4b555b,stone:0xd2d5d3,joinery:0x3b444a}}
}
export const towerLimits={width:[12.4,16],floors:[2,20]}

// A wall along x or z, cut around its doors. `c` is where its centre line runs.
function run(f,axis,c,a,b,doors,th,ink,flags=0,frames=true){
 const box=(p,q,y,h,k,m,t=th)=>{if(q-p<.004)return;const at=(p+q)/2;axis==='x'?f.b(at,y,c,q-p,h,t,k,m):f.b(c,y,at,t,h,q-p,k,m)}
 let at=a
 for(const d of [...doors].sort((p,q)=>p.at-q.at)){
  const w=d.w??.98,l=d.at-w/2,r=d.at+w/2,top=d.h??2.12
  box(at,l,0,H,ink,flags);box(l,r,top,H-top,ink,flags&255)
  if(!d.plain&&d.leaf){const o=d.leaf,F=axis==='x'?f.sub(d.at,0,c,o.into<0?2:0):f.sub(c,0,d.at,o.into<0?3:1);roomDoor(F,0,t0(th),w-.1,{way:false,face:.018,h:top-.05,...o})}
  if(frames&&!d.plain){box(l,l+.04,0,top,0xe9e3d3,wood,th+.03);box(r-.04,r,0,top,0xe9e3d3,wood,th+.03);box(l+.04,r-.04,top-.04,.04,0xe9e3d3,wood,th+.03)}
  at=r
 }
 box(at,b,0,H,ink,flags)
}

const t0=th=>th/2-.018
const plate=recipe('floor slab',false,(f,r,level)=>{
 const s=(x0,x1,z0,z1)=>f.b((x0+x1)/2,-.18,(z0+z1)/2,x1-x0,.18,z1-z0,concrete)
 if(!level){s(-r,r,0,depth);return}
 both(k=>s(k<0?-r:CI,k<0?-CI:r,0,depth))
 s(-CI,CI,0,lines.lift+.06);s(.1,CI,lines.lift+.06,lines.landing-.06);s(-CI,CI,lines.landing-.06,lines.stair);s(-CI,CI,lines.rear,depth)
})
const core=recipe('core walls',false,(f,level,owner)=>{
 const paint=0xcfcabb|plastered
 both(s=>run(f,'z',s*(CI+.09),T,lines.rear,[{at:entry},...(level&&owner===s?[{at:boxRoom,leaf:{into:-s,shut:level%3===0}}]:[])],.18,paint,post))
 // Behind the front room: a wall upstairs, an open way through in the lobby.
 run(f,'x',lines.lift,-CI,CI,level?[]:[{at:.805,w:1.17,h:2.4,plain:true}],.12,paint)
 run(f,'z',.16,lines.lift+.06,lines.landing-.06,[],.12,paint)
 run(f,'x',lines.landing,-CI,.22,[{at:-.64,w:.94,h:2.08,plain:true}],.12,paint)
 // A painted dado in the common parts, as every council stair has.
 const dado=0x4d6b66
 f.b(CI-.006,0,(lines.lift+.06+entry-.56)/2,.012,1.25,entry-.56-lines.lift-.06,dado|enamel)
 f.b(CI-.006,0,(entry+.56+lines.stair)/2,.012,1.25,lines.stair-entry-.56,dado|enamel)
 f.b(-CI+.006,0,(lines.landing+.06+entry-.56)/2,.012,1.25,entry-.56-lines.landing-.06,dado|enamel)
 f.b(-CI+.006,0,(entry+.56+lines.stair)/2,.012,1.25,lines.stair-entry-.56,dado|enamel)
})
const lift=recipe('lift',false,(f,level,levels,number)=>{
 const x=-.64,z=lines.landing,front=z+.06
 // Steel surround, doors, call button and a lit floor indicator.
 both(s=>f.b(x+s*.51,0,front+.012,.08,2.16,.04,steel,metal));f.b(x,2.08,front+.012,1.1,.1,.04,steel,metal)
 const open=level?0:.4
 both(s=>f.b(x+s*(.233+open*.55),.01,z-.02,.464-(open?.02:0),2.05,.035,0x9ba5a9,metal))
 f.b(.02,1.05,front+.012,.1,.2,.024,steel,metal);f.b(.02,1.13,front+.028,.04,.04,.012,level%3?0xe0a23c:0xd2463a,7)
 f.b(x,2.24,front+.012,.36,.14,.03,ink,metal);f.b(x,2.275,front+.03,.1,.07,.01,0xe0703c,7)
 f.sub(.02,0,front,2).text(String(number),0,1.55,-.006,.17,0x35525a,.8,wood)
 // Guide rails and cables run the whole height of the shaft.
 both(s=>f.b(x+s*.62,level?-.18:0,4.04,.05,level?storey:H,.07,iron,metal));both(s=>f.b(x+s*.07,level?-.18:2.3,3.62,.022,level?storey:H-2.3,.022,ink,metal))
 if(!level){
  const W=1.12,D=1.2,cz=4.16
  f.b(x,.0,cz,W,.06,D,iron,metal);f.b(x,2.2,cz,W,.06,D,steel,metal);both(s=>f.b(x+s*(W/2-.02),.06,cz,.04,2.14,D,0xa8b0b1,metal));f.b(x,.06,cz-D/2+.02,W-.08,2.14,.04,0xa8b0b1,metal)
  f.b(x,2.165,cz,.5,.035,.4,ember,lamp);f.b(x,.95,cz-D/2+.065,W-.14,.05,.05,steel,metal);f.b(x+W/2-.05,.95,cz+.3,.02,.5,.2,steel,metal)
 }
 // Lift motor stop at the head of the shaft.
 if(level===levels-1)f.b(x,2.6,4.04,1.3,.14,.2,iron,metal)
})
const stairs=recipe('concrete stairs',false,(f,level,levels)=>{
 const s=storey/16,go=(lines.half-lines.stair)/8,w=CI-.06,c=0x9d998f,nose=0x5b6163,rail=0x2f5a55
 const up=level+1<levels
 if(up){
  for(const [side,from,sign,base] of [[1,lines.stair,1,0],[-1,lines.half,-1,storey/2]])for(let i=0;i<8;i++){
   const top=base+(i+1)*s,z=from+sign*(i+.5)*go,x=side*(CI-w/2),under=i||base?.07:0
   f.b(x,top-s-under,z,w,s+under,go,c);if(i<7)f.b(x,top-.03,z-sign*(go/2-.02),w-.1,.034,.05,nose)
   f.b(side*.09,top-.02,z,.035,.98,.035,rail,metal);f.b(side*.09,top+.88,z,.055,.23,go,rail,metal)
  }
  f.b(0,storey/2-.18,(lines.half+lines.rear)/2,2*CI,.18,lines.rear-lines.half,c)
  // A wall light over the half landing, beside the stair window.
  f.b(-1.13,storey/2+1.95,lines.rear-.04,.24,.2,.08,steel,metal);f.b(-1.13,storey/2+1.975,lines.rear-.09,.19,.15,.035,ember,lamp)
  // The handrail turns at the half landing.
  f.b(0,storey/2+.98,lines.half+.02,.235,.06,.06,rail,metal)
 }else{
  f.b(.7,1.0,lines.stair-.03,1.3,.06,.06,rail,metal);f.b(.7,.09,lines.stair-.03,1.3,.03,.04,rail,metal)
  repeat(1.26,.12,x=>f.b(.7+x,0,lines.stair-.03,.02,1.02,.02,rail,metal))
  f.b(.06,0,lines.stair-.03,.05,1.12,.05,rail,metal)
 }
})
const landing=recipe('landing',false,(f,level,seed,number)=>{
 const x0=-CI,zz=(lines.landing+lines.stair)/2
 f.b(0,0,zz+.03,2*CI-.03,.01,lines.stair-lines.landing-.1,0x6f6a62);f.b(.805,0,(lines.lift+lines.landing)/2,1.14,.01,1.66,0x6f6a62)
 // Bulkhead light in a wire guard.
 f.b(.3,H-.06,zz,.34,.06,.34,steel,metal);f.b(.3,H-.1,zz,.27,.045,.27,ember,lamp)
 f.b(.805,H-.05,4.0,.3,.05,.3,steel,metal);f.b(.805,H-.085,4.0,.23,.04,.23,ember,lamp)
 // A wet riser, meter cupboard and signs.
 f.b(CI-.08,0,lines.landing-.02,.11,H,.11,0xa93a30,metal);f.b(CI-.1,.85,lines.landing-.02,.2,.12,.2,0xc4b04a,metal)
 if(!level)return
 // The rubbish chute at the end of the lift passage, never quite big enough.
 f.b(.805,0,lines.lift+.2,.72,1.16,.28,0x8d887d);f.b(.805,.62,lines.lift+.36,.5,.42,.05,0x596468,metal);f.b(.805,.97,lines.lift+.4,.24,.035,.05,steel,metal)
 const k=roll(seed+level,3,4)
 if(k===0){bell.pot(f.sub(1.12,0,4.55),.3,0x9c5934,seed+level)}
 if(k===1){f.b(1.08,0,4.3,.4,.5,.42,0x2b3135,wood);f.b(1.08,.5,4.3,.16,.12,.16,0x2b3135,wood)}
 if(k===2)bell.refuse(f.sub(1.02,0,4.35),true,0x4a5a5e)
})
const doorLeaf=recipe('flat door',false,(f,s,number,c)=>{
 // Folds right back against the core wall, so an open door never blocks the hall.
 f.sub(s*(CI+.09),0,entry,s>0?1:3).leaf(0,.09,.88,{way:false,back:true,right:s>0,face:.022},L=>{
  const k=s>0?-1:1
  L.b(0,.012,0,.88,2.06,.04,c,wood)
  for(const y of [.16,1.12])both(q=>L.b(0,y,q*.022,.62,.72,.012,tint(c,16),wood))
  both(q=>L.b(k*.34,1.0,q*.045,.05,.05,.06,0xd5a456,metal));L.b(0,.98,-.032,.24,.05,.02,0xd5a456,metal)
 })
 // The number is on the wall by the door, on the landing side.
 const W=f.sub(s*(CI-.004),0,entry-.74,s>0?1:3);W.text(String(number),0,1.62,-.01,.13,0x35525a,.8,wood)
 f.b(s*(CI-.45),0,entry,.42,.014,.72,0x6b5137,wood)
})

function flat(F,{s,level,seed,r,number,owner,holes,interior,report,lounge}){
 const xb=r-T-.012,k=hash(seed*31+level*7+(s>0?3:0))%9973,paint=[0xe1d9c9,0xd6d9cf,0xddd3cb,0xd3dadd][k%4]|plastered,L=lines
 const X=(a,b)=>s>0?[a,b]:[-b,-a],inner=s>0?3:1,outer=s>0?1:3
 const partition=(axis,c,a,b,doors)=>{const L=(d,i,w)=>({into:w,shut:hash(k+Math.round(c*100)+Math.round(d*10))%5<2});return axis==='x'?run(F,'x',c,...X(a,b),doors.map(d=>({at:s*d,leaf:L(d,0,c<5?-1:1)})),.12,paint):run(F,'z',s*c,a,b,doors.map(d=>({at:d,leaf:L(d,1,s)})),.12,paint)}
 const hallX=(CO+L.hall-.06)/2
 walls(()=>{
  partition('x',L.living,CO,xb,[hallX]);partition('x',L.bed,CO,xb,[hallX])
  partition('z',L.hall,L.living+.06,L.bed-.06,[L.kitchen,L.bath]);partition('x',L.wet,L.hall+.06,xb,[])
 },F)
 const c=accent(k)
 doorLeaf(F,s,number,[0x7a2f2b,0x2d5a4c,0x2b4a6b,0x8a5a2f,0x37474f,0x6b3f62][k%6])
 if(interior==='Empty')return
 const along=(xa,xb2,x)=>s>0?x-xa:xb2-x
 const room=(type,xa,xe,z0,z1,doors,windows)=>{
  const w=xe-xa,d=z1-z0,D=doors.map(v=>v.x!==undefined?{side:v.side,at:along(xa,xe,v.x),width:v.w??.98,...(v.deep?{deep:v.deep}:{})}:{side:inner,at:v.z-z0,width:.98})
  const W=windows.map(v=>v.x!==undefined?{side:v.side,at:along(xa,xe,v.x),width:v.w,sill:v.sill}:{side:outer,at:v.z-z0,width:v.w,sill:v.sill})
  const spec={type,w,d,h:H,seed:hash(k*7+Math.round(z0*10))%997},plan=arrange({...spec,doors:D,windows:W})
  furnished(F.sub(s>0?xa:-xe,0,z0),spec,plan)
  report.push({level,flat:number,type,area:+(w*d).toFixed(1),items:plan.placed.length,missing:plan.missing,lacks:plan.lacks,reachable:plan.reachable})
 }
 const front=holes.front.filter(v=>Math.sign(v.x)===s&&Math.abs(v.x)>CO).map(v=>({...v,x:Math.abs(v.x),side:0}))
 room(lounge?'Retro lounge':'Living room',CO,xb,T+.014,L.living-.06,[{side:2,x:hallX},...front.filter(v=>v.balcony).map(v=>({side:0,x:v.x,w:v.w,deep:1.02})),...(level&&owner===s?[{z:boxRoom}]:[])],front.filter(v=>!v.balcony))
 room('Kitchen',L.hall+.06,xb,L.living+.06,L.wet-.06,[{z:L.kitchen}],[{z:4.77,w:1.1,sill:1.08}])
 room('Bathroom',L.hall+.06,xb,L.wet+.06,L.bed-.06,[{z:L.bath}],[{z:6.75,w:.62,sill:1.45}])
 room('Bedroom',CO,xb,L.bed+.06,L.rear-.014,[{side:0,x:hallX}],[{side:2,x:CO+(xb-CO)*.6,w:1.6,sill:.9}])
 hall(F,s,k,c)
}
const walls=recipe('partitions',false,fn=>fn())
const hall=recipe('flat hall',false,(F,s,k,c)=>{
 const a=CO,b=lines.hall-.06,x=s*(a+b)/2,w=b-a,z0=lines.living+.06,z1=lines.bed-.06,n=14
 for(let i=0;i<n;i++)F.b(x,0,z0+(i+.5)*(z1-z0)/n,w-.004,.012,(z1-z0)/n-.005,tint([0x9a7048,0x8a5f3c,0xa88660][k%3],(i*7%5-2)*5),wood)
 F.b(x,H-.014,(z0+z1)/2,w,.014,z1-z0,0xefece2|plastered)
 F.b(x,H-.05,5.6,.26,.036,.26,ember,lamp);F.b(x,H-.062,5.6,.3,.014,.3,0xd5a456,metal)
 objects.hooks.draw(F.sub(s*(b-.01),0,5.7,s>0?1:3),{seed:k})
 objects.mirror.draw(F.sub(s*(a+.02),0,6.95,s>0?3:1),{seed:k})
 F.b(s*(a+.09),0,6.95,.17,.78,.5,0x8a5f3c,wood);F.b(s*(a+.09),.78,6.95,.2,.03,.56,0xb78252,wood);F.b(s*(a+.09),.81,6.86,.12,.07,.17,[0xc9c1ad,0x9b2f2f,0x2f5a4a][k%3],wood)
})

// ---- Fronts ---------------------------------------------------------------
// Solid stretches of wall between openings, for panels and ribs.
function gaps(w,holes,pad=.14){
 const out=[];let at=-w/2
 for(const v of [...holes].sort((a,b)=>a.x-b.x)){if(v.x-v.w/2-pad-at>.2)out.push([at,v.x-v.w/2-pad]);at=v.x+v.w/2+pad}
 if(w/2-at>.2)out.push([at,w/2]);return out
}
const cladding=recipe('cladding',false,(f,look,w,holes,C,o)=>{
 const {level,last,seed}=o,open=holes.filter(v=>!v.entrance)
 if(look==='Red brick'){
  if(!last)course(f.sub(0,H-.1,0),w-.008,C,seed);quoins(f,w,H-(last?.42:.12),C,seed)
   // Blank stretches carry framed panels, as the end walls of brick towers do.
  for(const [a,b] of gaps(w-1,holes,.34))if(b-a>.55){const X=(a+b)/2,W=b-a;both(s=>proud(f,X+s*(W/2-.11),.22,.2,H-.62,.075,tint(C.wall,6),brick));repeat(W-.44,.24,(x,i)=>{proud(f,X+x,.22,.11,.2,.045+.02*(i%2),C.relief,brick);proud(f,X+x,H-.62,.11,.2,.045+.02*(i%2),C.relief,brick)})
    for(let y=.62;y<H-.75;y+=.3)repeat(W-.5,.5,(x,i)=>proud(f,X+x+((y*10|0)%2?.06:-.06),y,.2,.075,.03,tint(C.wall,-10),brick))}
  for(const v of open)if(v.sill>.5)repeat(v.w,.24,(x,i)=>proud(f,v.x+x,v.sill-.42,.11,.24,.022+.01*(i%2),tint(C.relief,i%3*5),brick))
  return
 }
 // Exposed edge of the slab below, on every storey.
 if(look!=='Refurbished'){proud(f,0,level?-.18:0,w+.06,level?.26:.34,.055,look==='Precast panels'?C.stone:0xaaa498);proud(f,0,level?.08:.34,w+.02,.03,.081,0xbab4a7)}
 if(look==='Concrete balconies'){
  both(s=>proud(f,s*(w/2-.16),level?.11:.37,.3,H-(level?.11:.37),.07,0xb1ab9e))
  for(const v of open)if(v.sill>.5){
   proud(f,v.x,.13,v.w+.1,v.sill-.24,.03,0x98948a);repeat(v.w+.06,.2,(x)=>proud(f,v.x+x,.15,.1,v.sill-.28,.075,0xb7b1a4))
   both(s=>proud(f,v.x+s*(v.w/2+.09),.11,.1,v.sill+v.h+.1,.05,0xaaa498))
  }
  for(const [a,b] of gaps(w-.7,holes,.2))if(b-a>.55)repeat(b-a,.46,(x,i)=>{proud(f,(a+b)/2+x,H-.36,.3,.075,.03,C.relief,brick);if(i%2===0){proud(f,(a+b)/2+x,.11,.16,H-.55,.06,0xb1ab9e);proud(f,(a+b)/2+x,.3,.07,H-.92,.085,0xbdb7aa)}})
 }else if(look==='Precast panels'){
  for(const [a,b] of gaps(w-.02,holes))repeat(b-a,1.15,(x,i,n)=>{const W=(b-a)/n-.03,X=(a+b)/2+x,y=level?.13:.4,h=H-y-.05
   proud(f,X,y,W,h,.06,tint(C.wall,(roll(seed+i,level,5)-2)*3));if(W>.3){proud(f,X,y+.1,W-.18,h-.2,.082,tint(C.wall,-7));both(s=>proud(f,X+s*W*.22,y+.18,.07,h-.36,.115,C.stone))}})
  for(const v of open){const deep=.2
   both(s=>f.b(v.x+s*(v.w/2+.06),v.sill-.06,-deep/2+.01,.09,v.h+.18,deep+.02,C.stone));f.b(v.x,v.sill+v.h+.02,-deep/2+.01,v.w+.03,.1,deep+.02,C.stone)
   if(v.sill>.5){proud(f,v.x,.13,v.w+.2,v.sill-.3,.06,tint(C.wall,-4));repeat(v.w+.1,.3,x=>proud(f,v.x+x,.2,.06,v.sill-.44,.1,C.stone))}
   const top=v.sill+v.h+.14;if(H-top>.12)proud(f,v.x,top,v.w+.2,H-top-.05,.06,tint(C.wall,3))}
 }else{
  // Rainscreen boards in bands of colour with open joints between them.
  const tones=[C.stone,tint(C.door,24),C.wall,tint(C.stone,-26)]
  for(const [a,b] of gaps(w-.02,holes,.09))for(let k=0;k<3;k++)repeat(b-a,.95,(x,i,n)=>{
   const y=-.17+k*storey/3;if(!level&&k===0)return proud(f,(a+b)/2+x,.0,(b-a)/n-.02,.84,.05,0x4b4f52)
   proud(f,(a+b)/2+x,y,(b-a)/n-.02,storey/3-.02,.04+.05*((i+k)%2),tones[roll(seed+i*3+k,level>>1,7)%4]|enamel)})
  for(const v of open){
   both(s=>f.b(v.x+s*(v.w/2+.035),v.sill-.05,-.055,.05,v.h+.1,.15,C.relief,metal));f.b(v.x,v.sill+v.h+.01,-.055,v.w+.02,.05,.15,C.relief,metal)
   if(v.sill>.5){proud(f,v.x,level?-.17:.0,v.w+.13,v.sill-(level?-.17:0)-.13,.05,tint(C.door,24)|enamel);repeat(v.w,.4,x=>proud(f,v.x+x,.12,.03,v.sill-.3,.08,C.relief,metal))}
   const top=v.sill+v.h+.07;if(H-top>.1)proud(f,v.x,top,v.w+.13,H-top-.02,.05,C.wall|enamel)}
 }
})
const terrace=recipe('balcony',false,(f,look,w,C,seed)=>{
 const d=1.35,c=look==='Precast panels'?C.stone:0xaaa498
 f.b(0,-.18,-d/2+.01,w,.16,d,c);f.b(0,-.02,-d/2+.02,w-.2,.014,d-.18,0x7a766d)
 if(look==='Concrete balconies'){
  both(s=>f.b(s*(w/2-.06),-.02,-d/2+.02,.12,1.08,d,c));f.b(0,-.02,-d+.07,w-.24,.12,.1,c);f.b(0,1.0,-d+.07,w-.24,.07,.13,tint(c,10))
  repeat(w-.24,.62,(x,i,n)=>{const W=(w-.24)/n;f.b(x,.1,-d+.07,W-.05,.9,.05,i%2?C.door:tint(C.door,26),wood);f.b(x+W/2-.012,.1,-d+.07,.05,.9,.075,iron,metal)})
 }else if(look==='Precast panels'){
  f.b(0,-.02,-d+.08,w,1.02,.14,tint(C.wall,5));f.b(0,1.0,-d+.08,w+.04,.08,.2,C.stone);repeat(w,.26,x=>f.b(x,-.14,-d-.025,.12,1.1,.08,C.stone))
  both(s=>f.b(s*(w/2-.07),-.02,-d/2+.08,.14,1.02,d-.14,tint(C.wall,5)))
 }else if(look==='Red brick'){
  both(s=>{f.b(s*(w/2-.4),-.42,-.42,.14,.24,.84,C.stone);f.b(s*(w/2-.4),-.62,-.2,.12,.2,.4,tint(C.stone,-8))})
  railing(f.sub(0,-.02,-d+.07),w-.05,1.08);both(s=>railing(f.sub(s*(w/2-.05),-.02,-d/2+.03,1),d-.16,1.08))
 }else{
  f.b(0,1.04,-d+.06,w,.05,.07,steel,metal);both(s=>f.b(s*(w/2-.04),1.04,-d/2+.06,.07,.05,d-.12,steel,metal))
  repeat(w-.05,.98,(x,i,n)=>{f.b(x,.05,-d+.06,(w-.05)/n-.07,.96,.02,tint(glass,(seed+i)%3*6),pane);f.b(x-(w-.05)/n/2+.0,-.02,-d+.06,.045,1.06,.05,steel,metal)});f.b(w/2-.025,-.02,-d+.06,.045,1.06,.05,steel,metal)
  both(s=>f.b(s*(w/2-.04),.05,-d/2+.06,.02,.96,d-.22,glass,pane));f.b(0,-.2,-d-.0,w+.02,.2,.05,C.relief,metal)
 }
 // Everyone uses theirs differently.
 const k=roll(seed,21,5),in_=-d/2
 if(k===0){both(s=>f.b(s*.5+.4,-.006,in_,.03,1.5,.03,iron,metal));f.b(.4,1.47,in_,1.03,.02,.02,chalk,wood);for(let q=0;q<4;q++)f.b(.05+q*.24,.9+.06*(q%2),in_,.2,.58-.06*(q%2),.02,accent(seed+q),wood)}
 if(k===1)for(let q=0;q<3;q++)bell.pot(f.sub(-.2+q*.42,-.006,in_-.1),.24+.05*(q%2),[0x9c5934,0x446a72,0xc8b493][q],seed+q)
 if(k===2){f.b(.5,-.006,in_,.5,.42,.46,0xf1efe6,wood);f.b(.5,.414,in_+.2,.5,.44,.06,0xf1efe6,wood);f.b(-.25,-.006,in_-.05,.36,.45,.36,0x3b6c8f,wood)}
 if(k===3){ // satellite dish on the rail
  f.b(w/2-.5,1.05,-d+.02,.05,.4,.05,steel,metal);for(let i=0;i<7;i++){const t=(i+.5)/7*2-1;f.b(w/2-.5,1.5+t*.26,-d-.07,Math.sqrt(1-t*t)*.54,.076,.03,0x9da3a4,metal)}}
})
const balconyDoor=recipe('balcony door',false,(f,s,w,h,C,glow,shut)=>{
 // A glazed door that opens into the room, so the balcony can be walked onto.
 const J=C.joinery,W=w-.13
 both(k=>f.b(k*(w/2-.03),0,.18,.06,h,.13,J,metal));f.b(0,h-.06,.18,w-.12,.06,.13,J,metal);f.b(0,0,.17,w-.12,.02,.24,steel,metal)
 f.leaf(0,.18,W,{way:false,right:s<0,shut,face:.0225},L=>{
 both(k=>L.b(k*(W/2-.045),.03,0,.09,h-.1,.045,J,metal));for(const [y,t] of [[.03,.14],[1.0,.07],[h-.16,.09]])L.b(0,y,0,W-.18,t,.045,J,metal)
 L.b(0,.17,0,W-.18,.83,.03,tint(C.door,16),metal);L.b(0,1.07,0,W-.18,h-1.23,.014,lightGlass(glow),pane);both(k=>L.b((s<0?-1:1)*(W/2-.05),1.0,k*.04,.03,.14,.03,steel,metal))
 })
})
const entrance=recipe('entrance',false,(f,look,w,C,title)=>{
 // Glazed screen with a pair of doors, one of them open, under a canopy.
 const z=.17,J=look==='Red brick'?C.door:0x3b4a50,h=2.62
 both(s=>{f.b(s*(w/2-.035),0,z,.07,h,.12,J,metal);f.b(s*.98,.0,z,.05,2.2,.08,J,metal)
  f.b(s*(w/2+.98)/2,.4,z,w/2-1.06,1.8,.016,lightGlass(12),pane);f.b(s*(w/2+.98)/2,0,z,w/2-1.03,.4,.05,J,metal)})
 f.b(0,2.2,z,w-.14,.07,.1,J,metal);f.b(0,h-.06,z,w-.14,.06,.1,J,metal);f.b(0,2.27,z,w-.14,.29,.016,lightGlass(12),pane)
 const leaf=(L,k)=>{both(s=>L.b(s*.43,.01,0,.08,2.17,.05,J,metal));L.b(0,.01,0,.78,.3,.05,J,metal);L.b(0,2.08,0,.78,.1,.05,J,metal);L.b(0,.31,0,.78,1.77,.014,lightGlass(12),pane);both(q=>L.b(k*.36,1.0,q*.045,.03,.4,.05,steel,metal))}
 both(s=>f.leaf(s*.475,z,.94,{way:false,side:false,right:s>0,shut:s<0,face:.025},L=>leaf(L,-s)))
 // Entry phone, name board, ramp and canopy.
 f.b(-w/2-.32,1.1,-.03,.22,.5,.07,steel,metal);for(let i=0;i<6;i++)for(let k=0;k<2;k++)f.b(-w/2-.36+k*.08,1.17+i*.06,-.07,.05,.032,.012,k?0xd8d3c5:ink,metal)
 f.b(0,-.02,-.7,w+.9,.055,1.4,0x9b978d);f.b(0,-.02,-1.62,w+.9,.03,.46,0x8f8b82)
 const W=w+1.5,D=1.75,c=look==='Refurbished'?C.relief:0xb7b1a4
 f.b(0,2.74,-D/2+.02,W,.2,D,c);f.b(0,2.94,-D/2+.02,W+.06,.05,D+.03,0x59626a,metal);both(s=>{f.b(s*(W/2-.2),-.02,-D+.24,.17,2.76,.17,look==='Refurbished'?steel:c,look==='Refurbished'?metal:0)})
 f.b(0,2.705,-.8,.5,.04,.3,ember,lamp)
 const size=Math.min(.27,(W-.5)/Math.max(6,title.length)*1.32)
 if(title){f.b(0,2.99,-D+.04,W-.3,size+.16,.06,C.door,metal);f.text(title.toUpperCase(),0,3.07,-D-.005,size,0xf4eedb,.86,7)}
})
function elevations(F,spec,C,{level,levels,r,interiorPaint},holes){
 const {look,seed,title}=spec,S=looks[look],mat=S.mat??brick,last=level===levels-1,ls=seed*17+level*13,xb=r-T-.012
 const living=CO+(xb-CO)*.68,door=CO+(xb-CO)*.25,bw=Math.min(4.3,xb-CO-.34)
 const front=[]
 both(s=>{
  front.push({x:s*living,w:Math.min(1.75,(xb-CO)*.4),sill:.9,h:1.28})
  front.push(level?{x:s*door,w:1.04,sill:0,h:2.18,balcony:true}:{x:s*door,w:.92,sill:.9,h:1.28})
 })
 front.push(level?{x:0,w:1.5,sill:.9,h:1.28}:{x:0,w:2.5,sill:0,h:2.62,entrance:true})
 const rear=[{x:0,w:1.7,sill:1.95,h:.8}];both(s=>rear.push({x:-s*(CO+(xb-CO)*.6),w:1.6,sill:.9,h:1.28}))
 const mid=depth/2,flank=k=>[{x:k*(4.77-mid),w:1.1,sill:1.08,h:1.08},{x:k*(6.75-mid),w:.62,sill:1.45,h:.72}]
 holes.front=front
 const sides=[[F,2*r,front,0],[F.sub(0,0,depth,2),2*r,rear,1],[F.sub(r,0,mid,3),depth-2*T,flank(1),2],[F.sub(-r,0,mid,1),depth-2*T,flank(-1),3]]
 for(const [f,w,list,n] of sides){
  masonry(f,w,H,list,C,{seed:ls+n,mat})
  cladding(f,look,w,list,C,{level,last,seed:ls+n})
  for(const [i,v] of list.entries()){
   if(v.entrance){entrance(f,look,v.w,C,title);continue}
   if(v.balcony){balconyDoor(f.sub(v.x,0,0),Math.sign(v.x),v.w,v.h,C,evening(ls+n*7+i),roll(ls,i,4)!==0);continue}
   const W=f.sub(v.x,v.sill,0);sash(W,v.w,v.h,{...S.win,open:roll(ls+n,i,6)===0,dress:!(n===1&&!i)},C,ls+n*7+i)
   if(look==='Red brick'||look==='Concrete balconies')head(W.sub(0,v.h-.004,0),v.w,look==='Red brick'?'Soldier course':'Concrete',C,seed)
  }
  if(last)cornice(f.sub(0,H-.4,0),w-.008,look==='Refurbished'?'Eaves':'Coping',C)
 }
 // Room-side plaster, cut around every opening.
 lining(F,-xb,xb,H,front.map(v=>v.entrance?{...v,h:2.62}:v),interiorPaint);lining(sides[1][0],-xb,xb,H,rear,interiorPaint)
 for(const n of [2,3])lining(sides[n][0],-(mid-T-.012),mid-T-.012,H,sides[n][2],interiorPaint)
 // The middle bay is framed by two fins that run the whole height.
 both(s=>{const c=look==='Red brick'?C.stone:look==='Refurbished'?C.relief:look==='Precast panels'?C.stone:0xb1ab9e;F.b(s*1.68,level?-.18:0,-.16,.26,level?storey:H,.36,c);F.b(s*1.68,level?-.18:0,-.37,.12,level?storey:H,.08,tint(c,9))})
 if(level)both(s=>terrace(F.sub(s*(CO+.27+bw/2+.02),0,0),look,bw,C,ls+(s>0?50:0)))
 // Waste stacks and overflow pipes on the flanks.
 for(const n of [2,3]){const f=sides[n][0],k=n===2?1:-1,x=k*(6.75-mid)+k*.62;f.b(x,-.18,-.14,.11,storey,.11,look==='Refurbished'?0x4b555b:iron,metal);f.b(x,1.2,-.05,.16,.06,.16,steel,metal);f.b(x-k*.2,.3,-.12,.32,.09,.09,iron,metal)}
}
const crown=recipe('tower roof',false,(f,r,C,look,seed)=>{
 f.b(0,-.18,depth/2,2*r,.18,depth,0x767068);f.b(0,0,depth/2,2*r-.5,.03,depth-.5,0x55575a)
 const c=look==='Red brick'?C.wall:look==='Refurbished'?C.relief:C.stone,m=look==='Red brick'?brick:0
 both(s=>{f.b(s*(r-.11),0,depth/2,.22,.72,depth,c,m);f.b(0,0,depth/2+s*(depth/2-.11),2*r-.44,.72,.22,c,m)
  f.b(s*(r-.11),.72,depth/2,.32,.07,depth+.1,C.stone);f.b(0,.72,depth/2+s*(depth/2-.11),2*r-.54,.07,.32,C.stone)})
 // Lift motor room and tank house over the stairs.
 const H2=2.5,z0=3.0,z1=10.0,zc=(z0+z1)/2
 both(s=>f.b(s*1.6,.03,zc,.24,H2,z1-z0,c,m));for(const z of [z0+.12,z1-.12])f.b(0,.03,z,2.96,H2,.24,c,m);f.b(0,H2+.03,zc,3.7,.16,z1-z0+.3,0x767068);f.b(0,H2+.19,zc,3.8,.05,z1-z0+.4,0x59626a,metal)
 f.b(.5,.03,z0-.02,.95,2.05,.06,C.door,metal);f.b(.16,1.0,z0-.06,.05,.2,.05,steel,metal);f.b(.5,2.3,z0-.05,.2,.14,.12,ember,lamp);for(let i=0;i<6;i++)f.b(-.7,1.1+i*.13,z0-.03,.9,.08,.07,steel,metal)
 for(const s of [-1,1]){f.b(s*(r-2.1),.03,7.4,1.9,.16,1.5,iron,metal);f.b(s*(r-2.1),.19,7.4,1.8,1.15,1.4,s<0?0x6f7a7f:0xb9b4a7,s<0?metal:0);f.b(s*(r-2.1),1.34,7.4,1.9,.07,1.5,iron,metal)}
 repeat(2*r-3,2.4,(x,i)=>{if(Math.abs(x)<1.9)return;f.b(x,.03,2.2,.3,.5,.3,0x8d887d);f.b(x,.53,2.2,.42,.06,.42,iron,metal)})
 // Television aerials.
 for(const [x,z,h] of [[-1.1,4.2,2.7],[.9,5.6,3.4],[-.3,8.6,2.2]]){f.b(x,H2+.24,z,.05,h,.05,steel,metal);f.b(x,H2+.24+h-.4,z,.04,.04,1.3,steel,metal);for(let i=0;i<6;i++)f.b(x,H2+.24+h-.4,z-.55+i*.22,.7-i*.07,.022,.022,steel,metal)}
 both(s=>railing(f.sub(s*(r-.11),.806,depth/2,1),depth-.38,.62,0x4a555a));both(s=>railing(f.sub(0,.79,depth/2+s*(depth/2-.11)),2*r-.36,.62,0x4a555a))
})
const lobby=recipe('entrance lobby',false,(f,levels,seed)=>{
 const zc=1.72,n=levels*2
 f.b(0,0,zc,2*CI-.02,.012,2.72,0x6f6a62);f.b(0,.012,.95,1.9,.016,1.0,0x4c4a45,wood);f.b(0,H-.014,zc,2*CI,.014,2.75,0xefece2|plastered)
 f.b(0,H-.1,1.7,1.25,.07,.2,steel,metal);f.b(0,H-.13,1.7,1.15,.035,.14,ember,lamp)
 // One letterbox to a flat, a notice board and a radiator.
 const cols=8,rows=Math.ceil(n/cols),P=f.sub(-CI+.07,0,1.75,3)
 P.b(0,.72,.0,1.92,rows*.17+.06,.13,iron,metal);for(let i=0;i<n;i++)P.b((i%cols-3.5)*.235,.755+(rows-1-(i/cols|0))*.17,-.07,.215,.145,.02,steel,metal)
 for(let i=0;i<n;i+=1)P.b((i%cols-3.5)*.235,.84+(rows-1-(i/cols|0))*.17,-.084,.14,.022,.012,ink,metal)
 const N=f.sub(CI-.03,0,1.55,1);N.b(0,1.15,0,1.3,.9,.05,0x8a5f3c,wood);N.b(0,1.19,-.03,1.22,.82,.014,0x416a57,wood);for(let i=0;i<7;i++)N.b(-.45+.16*i,1.32+.2*(roll(seed,i,3)),-.04,.13,.19,.008,[chalk,0xf2d36b,0xb9d6e4][i%3]|plastered,wood)
})

export function tower(spec,C,report){
 const {width,floors,seed,look,interior}=spec,r=width/2
 return draw(f=>{
  for(let level=0;level<floors;level++){
   const F=f.owner(0,level).sub(0,level*storey,0),holes={},owner=level%2?1:-1,number=level*2+1
   plate(F,r,level);elevations(F,spec,C,{level,levels:floors,r,interiorPaint:[0xd9d2bf,0xc9d1c8,0xd8cfd0,0xcfd6da][(seed+level)%4]},holes)
   core(F,level,owner);lift(F,level,floors,level);stairs(F,level,floors);landing(F,level,seed,number)
   if(!level)lobby(F,floors,seed)
   for(const s of [-1,1])flat(F,{s,level,seed,r,number:number+(s>0?1:0),owner,holes,interior,report,lounge:s===-1&&level===Math.min(floors-1,11)})
   if(level&&interior!=='Empty'){
    const type="Child's bedroom",z0=T+.014,z1=lines.lift-.06,door={side:owner>0?1:3,at:boxRoom-z0,width:.98},s0={type,w:2*CI,d:z1-z0,h:H,seed:hash(seed*13+level)%997}
    const plan=arrange({...s0,doors:[door],windows:[{side:0,at:CI,width:1.5,sill:.9}]});furnished(F.sub(-CI,0,z0),s0,plan)
    report.push({level,flat:number+(owner>0?1:0),type,area:+(s0.w*s0.d).toFixed(1),items:plan.placed.length,missing:plan.missing,lacks:plan.lacks,reachable:plan.reachable})
   }
  }
  crown(f.owner(0,floors).sub(0,floors*storey,0),r,C,look,seed)
 })
}
