// Facades with real depth. Everything is an ordinary destructible block in
// Bell Street's frontage space: x to the right, y up, z INTO the building.
// The wall runs from z 0 to .32, so anything below zero stands proud of it.
import {recipe,slope,hash} from './bell-frame.mjs'
import {recipes as bell,tint,accent,woven,plastered} from './bell-recipes.mjs'
const brick=3,metal=4,pane=5,wood=6,lit=7,leaf=8,lamp=32775,post=256
const iron=0x25333b,brass=0xd5a456,steel=0x89969d,lead=0x59626a,chalk=0xefe9d8,ember=0xffdb99,glass=0x92bcce,oak=0x8a5c38
// Window glass says how brightly its room is lit after dark, from 0 (nobody
// home) to 15 (television). The engine reads it from the last four bits.
export const lightGlass=level=>0x92bbc0|level
export const evening=seed=>roll(seed,30,5)===0?0:roll(seed,31,12)===0?15:3+roll(seed,32,11)
const T=.32
const roll=(seed,k,n)=>hash(seed*131+k*17+5)%n
// A block standing `out` metres proud of the wall and tied 2 cm into it.
function proud(f,x,y,w,h,out,c,mat=0,bite=.02){f.b(x,y,(bite-out)/2,w,h,out+bite,c,mat)}
const both=fn=>{fn(-1);fn(1)}
const repeat=(w,pitch,fn)=>{const n=Math.max(1,Math.round(w/pitch));for(let i=0;i<n;i++)fn((i+.5)*w/n-w/2,i,n)}

export const heads=['Gauged brick','Segmental arch','Stone lintel','Hood mould','Pediment','Soldier course','Oak beam','Concrete']
export const windows=['Box sash','Casement','Metal strip','Modern']
export const cornices=['Dentil','Modillion','Corbel table','Eaves','Coping']

const masonry=recipe('masonry',false,function(f,w,h,holes,C,o={}){
 const mat=o.mat??brick,seed=o.seed??0
 let at=-w/2,k=0
 const pier=(a,b)=>{if(b-a>.001)f.b((a+b)/2,0,T/2,b-a,h,T,tint(C.wall,roll(seed,k++,9)-4),mat|post)}
 for(const v of [...holes].sort((a,b)=>a.x-b.x)){
  pier(at,v.x-v.w/2);at=v.x+v.w/2
  if(v.sill>0){
   // The apron below a window steps back to form a shallow panel.
   const inset=v.apron?.045:0
   f.b(v.x,0,(T+inset)/2,v.w,v.sill,T-inset,v.apron?tint(C.relief,4):C.wall,v.apron?brick:mat)
  }
  const top=v.sill+v.h
  if(h-top>.001)f.b(v.x,top,T/2,v.w,h-top,T,tint(C.wall,4),mat)
 }
 pier(at,w/2)
})

const dressing=recipe('curtains',false,function(f,w,h,seed){
 // Soft furnishings hang inside the room, clear of the frame.
 const state=roll(seed,1,6),c=[0xb8a88c,0x7d3f3b,0x3f5d6b,0xd9d2c0,0x5e6f52,0xa8763d][roll(seed,2,6)]
 if(state<3){
  f.b(0,h+.03,.39,w+.34,.03,.03,brass,metal);both(s=>f.b(s*(w/2+.12),h+.025,.36,.03,.04,.07,brass,metal))
  both(s=>{for(let i=0;i<4;i++)f.b(s*(w/2+.09-i*.075),-.12,.385+(i%2)*.022,.076,h+.15,.034,tint(c,i%2?-14:6)|woven,wood)})
 }else if(state===3){
  const drop=h*(.25+.1*roll(seed,3,4))
  f.b(0,h-.05,.35,w+.08,.05,.05,chalk,wood);f.b(0,h-drop,.352,w-.08,drop-.05,.012,0xe6dcc4|woven,wood);f.b(0,h-drop-.022,.352,w-.08,.022,.024,chalk,wood)
 }else if(state===4){f.b(0,h-.04,.35,w+.08,.045,.05,chalk,wood);both(s=>f.b(s*w*.34,h-.05-Math.round(h*.8/.062)*.062,.35,.014,Math.round(h*.8/.062)*.062+.02,.047,0xd9d2bf,wood));for(let i=0;i<Math.round(h*.8/.062);i++)f.b(0,h-.05-i*.062,.35,w-.06,.012,.044,0xe9e3d2,wood)}
 f.b(0,-.035,.395,w+.16,.035,.15,chalk,wood)
 if(state===5)bell.pot(f.sub(w*.22,0,.4),.13,0xa8623d,seed|1)
})

export const window=recipe('window',false,function(f,w,h,o,C,seed){
 const glass=lightGlass(o.glow??evening(seed)),z=o.reveal??.11,J=C.joinery,kind=o.kind??'Box sash',cols=o.cols??1,rows=o.rows??1
 const bar=(x,y,zz,a,b,d=.03)=>f.b(x,y,zz,a,b,d,J,kind==='Metal strip'?metal:wood)
 // Fixed frame. Its outer edge sits behind the brick reveal.
 both(s=>bar(s*(w/2-.0325),0,z+.065,.065,h,.13));bar(0,h-.055,z+.065,w-.13,.055,.13)
 bar(0,0,z+.055,w-.13,.045,.15)
 const iw=w-.13,ih=h-.1
 if(kind==='Box sash'){
  // The upper sash runs in front of the lower one, as on a real box frame.
  const half=ih/2,open=o.open?half*.62:0
  for(const [y0,zz,lower] of [[.045+half,z+.032,0],[.045+open,z+.078,1]]){
   const H=half+.018
   both(s=>bar(s*(iw/2-.024),y0,zz,.048,H,.04))
   bar(0,y0,zz,iw-.096,lower?.075:.038,.044);bar(0,y0+H-.04,zz,iw-.096,.04,.044)
   f.b(0,y0+.03,zz+.006,iw-.08,H-.06,.016,glass,pane)
   for(let i=1;i<cols;i++)bar((i/cols-.5)*(iw-.06),y0+.03,zz,.02,H-.06)
   for(let i=1;i<rows;i++)bar(0,y0+i/rows*H-.01,zz,iw-.08,.02,.026)
   if(!lower)both(s=>bar(s*(iw/2-.024),y0-.045,zz,.034,.045,.036)) // sash horns
   else both(s=>f.b(s*iw*.24,y0+.075,zz-.026,.07,.014,.018,brass,metal))
  }
 }else if(kind==='Casement'||kind==='Modern'){
  const lights=Math.max(1,o.lights??Math.round(w/.55)),lw=iw/lights,fan=kind==='Modern'?ih*.72:ih
  for(let i=0;i<lights;i++){
   const x=(i+.5)*lw-iw/2
   if(i)bar(x-lw/2,.045,z+.06,.05,ih,.115)
   both(s=>bar(x+s*(lw/2-.045),.045,z+.045,.04,fan,.05))
   bar(x,.045,z+.045,lw-.13,.045,.05);bar(x,fan,z+.045,lw-.13,.045,.05)
   f.b(x,.085,z+.05,lw-.12,fan-.08,.016,glass,pane)
   for(let k=1;k<cols;k++)bar(x+(k/cols-.5)*(lw-.13),.09,z+.045,.018,fan-.09,.032)
   for(let k=1;k<rows;k++)bar(x,.045+k/rows*fan,z+.045,lw-.13,.018,.03)
   f.b(x+(i%2?-1:1)*(lw/2-.06),h*.42,z+.012,.018,.1,.026,kind==='Modern'?steel:iron,metal)
   if(kind==='Modern'){bar(x,fan+.045,z+.05,lw-.01,.05,.08);f.b(x,fan+.095,z+.05,lw-.06,ih-fan-.05,.016,glass,pane)}
  }
 }else{
  const n=Math.max(2,Math.round(iw/.95))
  f.b(0,.045,z+.05,iw,ih,.018,glass,pane)
  for(let i=1;i<n;i++)bar((i/n-.5)*iw,.045,z+.045,.045,ih,.075)
  bar(0,ih*.3,z+.04,iw,.045,.06)
 }
 const S=o.sill==='Oak'?oak:C.stone,sm=o.sill==='Oak'?wood:0
 if(o.sill!==null){
  // Weathered sill with a drip under its nose and stooled ends.
  f.b(0,-.075,(z-.085)/2,w+.2,.078,z+.085,S,sm);f.b(0,-.115,-.018,w+.13,.04,.076,tint(S,-16),sm)
  both(s=>f.b(s*(w/2+.055),0,(z-.06)/2-.01,.09,.022,z+.04,tint(S,8),sm))
 }
 if(o.dress!==false)dressing(f,w,h,seed)
})

export const head=recipe('window head',false,function(f,w,kind,C,seed){
 const S=C.stone,R=C.relief
 if(kind==='Gauged brick'||kind==='Soldier course'){
  const n=Math.max(5,Math.round((w+.24)/(kind==='Gauged brick'?.105:.078))|1),step=(w+.24)/n,H=kind==='Gauged brick'?.27:.215
  for(let i=0;i<n;i++){
   const key=kind==='Gauged brick'&&i===n>>1
   if(key)continue
   proud(f,(i+.5)*step-(w+.24)/2,0,step-.009,H,.02+.006*(i%2),tint(R,(i*7+seed)%5*5-8),brick)
  }
  if(kind==='Gauged brick'){
   slope(f,0,-.03,-.03,.15,.35,.12,.15,.12,S);proud(f,0,.32,.21,.045,.1,tint(S,8))
  }
 }else if(kind==='Segmental arch'){
  const n=Math.max(9,Math.round((w+.3)/.1)|1),span=w+.3,step=span/n
  for(let i=0;i<n;i++){
   const u=(i+.5)*2/n-1,y=.13*(1-u*u)-.1,c=i===n>>1
   if(c)continue
   proud(f,u*span/2,y,step-.006,.235,.026+.006*(i%2),tint(R,(i*5+seed)%4*6-6),brick)
  }
  proud(f,0,.0,.16,.3,.065,S);proud(f,0,.3,.2,.04,.09,tint(S,8))
  both(s=>proud(f,s*(span/2-.02),-.185,.18,.085,.055,S)) // springers
 }else if(kind==='Stone lintel'){
  proud(f,0,0,w+.32,.2,.028,S);proud(f,0,.2,w+.36,.042,.066,tint(S,8))
  both(s=>proud(f,s*(w/2+.08),.045,.09,.11,.045,tint(S,-9)))
 }else if(kind==='Hood mould'||kind==='Pediment'){
  proud(f,0,0,w+.24,.17,.026,S)
  both(s=>{proud(f,s*(w/2+.07),-.02,.11,.25,.095,S);proud(f,s*(w/2+.07),-.09,.075,.07,.05,tint(S,-10))})
  proud(f,0,.23,w+.36,.05,.15,S);proud(f,0,.28,w+.44,.045,.19,tint(S,9))
  if(kind==='Pediment')slope(f,0,.325,-.07,w+.42,.24,.18,.04,.18,S)
 }else if(kind==='Oak beam'){
  proud(f,0,0,w+.42,.2,.032,oak,wood)
  both(s=>proud(f,s*(w/2+.13),.07,.03,.03,.047,tint(oak,-34),wood))
 }else proud(f,0,0,w+.3,.22,.012,0x9f9a8e)
})

export const cornice=recipe('cornice',false,function(f,w,kind,C){
 const S=C.stone,R=C.relief
 if(kind==='Dentil'){
  proud(f,0,0,w,.045,.05,S);proud(f,0,.045,w,.12,.028,tint(S,-6));proud(f,0,.165,w,.035,.06,S)
  repeat(w,.155,x=>proud(f,x,.2,.082,.075,.115,tint(S,5)))
  proud(f,0,.2,w,.075,.055,tint(S,-14));proud(f,0,.275,w,.065,.19,S);proud(f,0,.34,w,.05,.235,tint(S,9))
 }else if(kind==='Modillion'){
  proud(f,0,0,w,.05,.055,S);proud(f,0,.05,w,.17,.03,tint(S,-6))
  repeat(w,.52,x=>{proud(f,x,.1,.13,.13,.17,S);proud(f,x,.045,.09,.055,.09,tint(S,-9))})
  proud(f,0,.22,w,.075,.24,S);proud(f,0,.295,w,.05,.3,tint(S,9))
 }else if(kind==='Corbel table'){
  repeat(w,.29,(x,i,n)=>{proud(f,x,0,w/n*.46,.075,.03,R,brick);proud(f,x,.075,w/n*.46,.075,.06,tint(R,8),brick)})
  proud(f,0,.15,w,.075,.075,R,brick)
  repeat(w,.15,(x,i,n)=>proud(f,x,.225,w/n*.5,.07,.1,tint(C.wall,12),brick)) // dog-tooth course
  proud(f,0,.225,w,.07,.062,tint(R,-14),brick);proud(f,0,.295,w,.09,.125,C.stone)
 }else if(kind==='Eaves'){
  proud(f,0,.17,w,.03,.2,tint(C.joinery,-22),wood);repeat(w,.6,x=>proud(f,x,.08,.06,.09,.18,C.joinery,wood))
  proud(f,0,.2,w,.16,.225,C.joinery,wood)
 }else{proud(f,0,.17,w,.05,.04,tint(R,8),brick);proud(f,0,.22,w,.1,.085,S)}
})

export const course=recipe('string course',false,function(f,w,C,seed,plain=false){
 proud(f,0,.03,w,.1,.045,C.stone);proud(f,0,.13,w,.03,.07,tint(C.stone,9));if(!plain)proud(f,0,-.045,w,.075,.024,C.relief,brick)
})
export const quoins=recipe('quoins',false,function(f,w,h,C,seed){
 const n=Math.max(2,Math.round(h/.31)),H=h/n
 both(s=>{for(let i=0;i<n;i++){const a=(i+seed)%2?.42:.27;proud(f,s*(w/2-a/2-.006),i*H+.008,a,H-.016,.036,tint(C.stone,(roll(seed,i,5)-2)*4))}})
})
export const pilasters=recipe('pilasters',false,function(f,xs,h,C,mat=0){
 for(const x of xs){
  proud(f,x,0,.4,.3,.12,C.stone,mat);proud(f,x,.3,.36,.05,.1,tint(C.stone,9),mat)
  proud(f,x,.35,.3,h-.62,.07,C.stone,mat);both(s=>proud(f,x+s*.1,.44,.035,h-.82,.084,tint(C.stone,10),mat))
  proud(f,x,h-.27,.36,.05,.1,tint(C.stone,9),mat);proud(f,x,h-.22,.32,.14,.085,C.stone,mat);proud(f,x,h-.08,.42,.08,.14,tint(C.stone,6),mat)
 }
})
export const rustication=recipe('rustication',false,function(f,w,h,holes,C){
 // Channelled blockwork, cut around every opening.
 const n=Math.round(h/.36),H=h/n
 for(let i=0;i<n;i++){
  const y=i*H+.012,b=H-.024,gaps=holes.filter(v=>v.sill-.12<y+b&&v.sill+v.h+.3>y).map(v=>[v.x-v.w/2-.17,v.x+v.w/2+.17]).sort((a,c)=>a[0]-c[0])
  let at=-w/2+.004
  for(const [a,z] of [...gaps,[w/2-.004,w/2]]){if(a-at>.06)proud(f,(at+a)/2,y,a-at,b,.034,tint(C.stone,(i%3)*4-4));at=Math.max(at,z)}
 }
})
export const plinth=recipe('plinth',false,function(f,w,holes,C,stone=false){
 let at=-w/2+.004
 for(const v of [...holes.filter(v=>v.sill<.1),{x:w/2-.004,w:0}].sort((a,b)=>a.x-b.x)){
  const end=v.x-v.w/2-(v.w?.17:0),W=end-at,x=(at+end)/2
  if(W>.05){proud(f,x,0,W,.3,.06,stone?tint(C.stone,-18):C.relief,stone?0:brick);proud(f,x,.3,W,.055,.036,tint(C.stone,-6))
   repeat(W,2.6,u=>{proud(f,x+u,.12,.22,.075,.066,0x4a3c36,brick);for(let k=-2;k<=2;k++)proud(f,x+u+k*.04,.132,.012,.05,.072,0x16191b,brick)}) // air bricks
  }
  at=v.x+v.w/2+.17
 }
})
export const downpipe=recipe('downpipe',false,function(f,x,h,ground,top){
 const zz=-.085,c=iron
 f.b(x,ground?.12:0,zz,.075,h-(ground?.12:0),.075,c,metal)
 for(let y=.45;y<h;y+=1.15){f.b(x,y,zz,.1,.075,.1,tint(c,10),metal);f.b(x,y+.02,-.035,.17,.034,.09,c,metal)}
 if(ground)f.b(x,.03,zz-.04,.075,.1,.16,c,metal)
 if(top){f.b(x,h-.32,zz-.005,.2,.2,.16,tint(c,6),metal);f.b(x,h-.12,zz-.005,.25,.05,.17,tint(c,16),metal)}
})
export const railing=recipe('railings',false,function(f,w,h=1,c=iron){
 f.b(0,h-.04,0,w,.04,.045,c,metal);f.b(0,.08,0,w,.03,.03,c,metal)
 repeat(w,.115,x=>f.b(x,.11,0,.018,h-.15,.018,c,metal))
 both(s=>{f.b(s*(w/2-.02),0,0,.045,h+.05,.045,c,metal);f.b(s*(w/2-.02),h+.05,0,.06,.05,.06,tint(c,14),metal)})
})
export const balcony=recipe('balcony',false,function(f,w,C,o={}){
 const d=o.depth??.85
 f.b(0,-.14,-d/2+.01,w,.14,d,o.concrete?0xa5a097:C.stone);f.b(0,-.17,-d+.05,w+.05,.05,.1,tint(C.stone,8))
 if(!o.concrete)repeat(w,1.05,x=>{f.b(x,-.32,-d*.36,.11,.18,d*.7,C.stone);f.b(x,-.5,-d*.17,.09,.18,d*.36,tint(C.stone,-8))})
 railing(f.sub(0,0,-d+.06),w-.04,1.02)
 both(s=>railing(f.sub(s*(w/2-.04),0,-d/2+.02,1),d-.14,1.02))
})
export const services=recipe('services',false,function(f,w,h,seed,level,holes=[]){
 // The small clutter that every lived-in wall collects.
 const x=(roll(seed,9,2)?-1:1)*(w/2-.52)
 if(!level){
  f.b(-x,.42,-.05,.34,.46,.12,0xd9d6cc,metal);f.b(-x,.45,-.114,.28,.4,.012,0xc6c2b5,metal);f.b(-x+.1,.62,-.125,.03,.05,.014,iron,metal)
  f.b(-x,.88,-.03,.022,h-.88,.022,0x2b2f31,metal)
 }else{
  const free=u=>holes.every(v=>Math.abs(u-v.x)>v.w/2+.32)
  if(free(x)&&roll(seed,10,3)===0){f.b(x,1.9,-.045,.25,.31,.1,[0x2f6fa5,0xc93c31,0xe3b13a][roll(seed,11,3)],metal);f.b(x,2.0,-.1,.17,.1,.016,chalk,metal)}
  if(free(x)&&roll(seed,12,3)===1){ // satellite dish on a wall arm
   f.b(x,1.5,-.2,.04,.04,.42,steel,metal)
   for(let i=0;i<7;i++){const t=(i+.5)/7*2-1;f.b(x,1.52+t*.29,-.35-.05*(1-t*t),Math.sqrt(1-t*t)*.6,.084,.03,0x9da3a4,metal)}
   f.b(x,1.5,-.52,.026,.026,.28,steel,metal);f.b(x,1.48,-.67,.06,.07,.06,iron,metal)
  }
  f.b(-x,.3,-.03,.16,.16,.08,0xcfc9bb,metal);for(let k=0;k<4;k++)f.b(-x,.32+k*.034,-.076,.13,.012,.016,0x8b8779,metal)
 }
})

export const bay=recipe('bay window',false,function(f,w,sill,h,wall,C,o,seed,roof){
 // Standing 0.7 m forward, with returns glazed on both sides.
 o={...o,glow:o.glow??evening(seed)} // one room behind every light
 const d=.7,F=f.sub(0,0,-d),pw=.2,iw=w-2*pw,J=C.joinery
 F.b(0,0,d/2+.01,w,sill-.08,d+.02,o.panel==='Tiles'?tint(C.tile,8):tint(C.wall,-6),brick)
 if(o.panel==='Tiles')for(let i=0;i<5;i++)repeat(w,.19,(x,k,n)=>F.b(x+(i%2?.045:0)-.02,.09+i*(sill-.2)/5,-.02,w/n-.012,(sill-.2)/5-.012,.05,tint(C.tile,(k*5+i*3)%4*8),brick))
 else{
  F.b(0,0,d/2-.02,w+.1,.18,d+.04,C.relief,brick)
  repeat(iw,1.1,(x,k,n)=>{const W=iw/n-.12;F.b(x,.28,-.012,W,sill-.46,.03,tint(C.stone,-4));F.b(x,.33,-.028,W-.1,sill-.56,.02,tint(C.stone,8))})
 }
 F.b(0,sill-.09,d/2-.045,w+.14,.09,d+.09,C.stone);F.b(0,sill-.12,-.03,w+.08,.03,.06,tint(C.stone,-14))
 both(s=>{
  F.b(s*(w/2-pw/2),sill,pw/2,pw,h,pw,C.stone);F.b(s*(w/2-pw/2),sill,-.022,pw*.52,h-.14,.045,tint(C.stone,9))
  F.b(s*(w/2-pw/2),sill+h-.16,pw/2-.03,pw+.07,.09,pw+.07,tint(C.stone,6));F.b(s*(w/2-pw/2),sill,pw/2-.025,pw+.06,.1,pw+.06,tint(C.stone,-6))
  F.b(s*(w/2-pw/2),sill,d-.06,pw,h,.12,C.stone)
  window(F.sub(s*(w/2-.02),sill,pw+(d-pw-.12)/2,s<0?1:3),d-pw-.12,h,{...o,cols:1,reveal:.05,sill:null,dress:false},C,seed)
 })
 const lights=iw>1.75?3:2,lw=iw/lights
 for(let i=0;i<lights;i++){
  const x=(i+.5)*lw-iw/2
  if(i)F.b(x-lw/2,sill,.075,.11,h,.17,J,wood)
  window(F.sub(x,sill,0),lw-.11,h,{...o,cols:1,sill:null,dress:false,reveal:.04,open:false},C,seed+i)
 }
 const y=sill+h
 F.b(0,y,d/2-.01,w+.03,.2,d+.05,C.stone);F.b(0,y+.2,d/2-.06,w+.15,.06,d+.13,tint(C.stone,8))
 repeat(w,.2,x=>F.b(x,y+.125,-.065,.09,.07,.06,tint(C.stone,5)))
 if(roof==='Hipped'){
  slope(F,0,y+.26,d/2-.02,w+.24,.42,d+.24,w-.7,.14,C.tile)
  F.b(0,y+.26,-.175,w+.3,.045,.1,iron,metal)
 }else if(roof==='Flat')F.b(0,y+.26,d/2-.05,w+.1,.045,d+.1,lead,metal)
 else if(roof==='Parapet'){F.b(0,y+.26,.05,w+.02,.24,.1,C.stone);F.b(0,y+.5,.05,w+.1,.05,.16,tint(C.stone,8));F.b(0,y+.26,d/2+.05,w,.04,d-.1,lead,metal)}
 dressing(f.sub(0,sill,0),w-.35,h,seed)
})

// A plain panelled door for any doorway inside a building.
export const roomDoor=recipe('door',false,(f,x,z,w,o={})=>f.leaf(x,z,w,o,L=>{
 const h=o.h??2.05,c=o.color??0xefe8da,k=o.right?-1:1
 L.b(0,.012,0,w,h-.012,.036,c,wood)
 both(q=>{for(const [y,H] of [[.16,.66],[.98,h-1.13]])L.b(0,y,q*.021,w-.26,H,.012,tint(c,-12),wood);L.b(k*(w/2-.075),.94,q*.042,.045,.045,.055,brass,metal)})
}))

export const door=recipe('front door',false,function(f,h,kind,C,seed,o={}){
 // Every doorway leaves a clear 0.96 x 2.13 m way through. The leaf opens
 // inwards and stands against the wall, as it does along Bell Street.
 const S=C.stone,J=C.joinery,D=C.door,W=1.24,top=h-2.62
 f.b(0,2.62,T/2,W,top,T,tint(C.wall,4),brick)
 both(s=>f.b(s*(W/2-.07),0,.2,.14,2.62,.16,J,wood))
 f.b(0,2.13,.2,W-.28,.09,.18,J,wood);f.b(0,2.56,.2,W-.28,.06,.16,J,wood)
 f.b(0,2.22,.215,W-.28,.34,.018,o.stained?0xb06a4c:lightGlass(evening(seed+3)),pane)
 if(kind==='Georgian')for(let i=-2;i<=2;i++)f.b(i*.17,2.22,.195,.018,.34,.03,J,wood)
 else both(s=>f.b(s*.16,2.22,.195,.022,.34,.03,J,wood))
 f.leaf(0,.255,.95,{way:false,face:.025},L=>{
 L.b(0,.015,0,.95,2.11,.05,D,wood)
 for(const [y,H] of [[.17,.62],[.9,.2],[1.2,.78]])both(s=>both(q=>{L.b(s*.215,y,q*.03,.35,H,.014,tint(D,22),wood);L.b(s*.215,y+.035,q*.041,.28,H-.07,.012,tint(D,-7),wood)}))
 both(q=>L.b(.38,1.02,q*.05,.05,.05,.07,brass,metal));L.b(0,.99,-.045,.25,.055,.02,brass,metal);L.b(0,1.5,-.05,.07,.13,.03,brass,metal)
 })
 // Threshold and worn steps down to the path.
 f.b(0,0,.05,W+.3,.03,.42,tint(S,-10));f.b(0,-.02,-.29,1.62,.075,.6,S);f.b(0,-.02,-.17,1.5,.12,.34,tint(S,7))
 if(kind==='Georgian'||kind==='Victorian'){
  both(s=>{
   proud(f,s*.77,.0,.27,.24,.15,S);proud(f,s*.77,.24,.21,2.13,.1,S);proud(f,s*.77,.34,.1,1.93,.116,tint(S,9))
   proud(f,s*.77,2.37,.25,.05,.135,tint(S,9));proud(f,s*.77,2.42,.22,.17,.115,S)
  })
  proud(f,0,2.62,1.82,.17,.1,S);proud(f,0,2.59,1.86,.035,.14,tint(S,8))
  if(kind==='Georgian'){repeat(1.8,.13,x=>proud(f,x,2.79-.005,.066,.06,.17,S))
   proud(f,0,2.79,1.86,.06,.13,tint(S,-10));if(top>.45)slope(f,0,2.85,-.11,1.98,.24,.26,.05,.26,S)}
  else{both(s=>{proud(f,s*.77,2.44,.17,.35,.28,S);proud(f,s*.77,2.33,.12,.11,.17,tint(S,-8))});f.b(0,2.79,-.21,1.98,.075,.46,S);f.b(0,2.865,-.21,2.06,.03,.5,lead,metal)}
 }else if(kind==='Porch'){
  const d=1.15
  both(s=>{
   f.b(s*.82,0,-d+.12,.26,.72,.26,C.wall,brick);f.b(s*.82,.72,-d+.12,.32,.06,.32,S);f.b(s*.82,.78,-d+.12,.115,1.56,.115,J,wood)
   f.b(s*.82,2.28,-d*.5,.12,.16,d,J,wood);f.b(s*.62,2.08,-d+.12,.3,.055,.06,J,wood);f.b(s*.7,1.93,-d+.12,.055,.17,.06,J,wood)
   f.b(s*.82,.15,-d*.5,.05,.05,d-.4,J,wood);f.b(s*.82,.66,-d*.5,.06,.06,d-.4,J,wood)
   for(let i=0;i<6;i++)f.b(s*.82,.2,-.27-i*.13,.03,.46,.03,J,wood)
  })
  f.b(0,2.28,-d+.06,1.52,.16,.1,J,wood)
  // A pitched slate roof with bargeboards and a finial.
  slope(f,0,2.44,-d/2-.02,2.05,.6,d+.16,.05,d+.16,C.tile);slope(f,0,2.44,-d-.115,2.12,.63,.04,.12,.04,J,wood);f.b(0,3.0,-d-.12,.06,.22,.06,J,wood)
 }else if(kind==='Canopy'){
  f.b(0,2.64,-.42,1.9,.09,.86,0xa9a499);f.b(0,2.73,-.42,1.94,.03,.9,lead,metal);both(s=>f.b(s*.8,2.44,-.2,.06,.2,.4,iron,metal))
 }else{both(s=>proud(f,s*(W/2+.074),0,.14,2.616,.03,C.relief,brick));head(f.sub(0,2.62,0),W,'Soldier course',C,seed)}
 const x=o.side??-1.03
 if(kind!=='Canopy'){f.b(x,1.95,-.07,.05,.2,.16,iron,metal);f.b(x,1.72,-.17,.17,.25,.17,ember,lamp);f.b(x,1.97,-.17,.22,.05,.22,iron,metal);f.b(x,1.69,-.17,.2,.03,.2,iron,metal)}
 else f.b(0,2.6,-.42,.3,.045,.3,ember,lamp)
 proud(f,.72*Math.sign(-x),1.18,.05,.09,kind==='Georgian'||kind==='Victorian'?.135:.045,brass,metal)
})

export const shopfront=recipe('shopfront',false,function(f,w,h,C,o,seed){
 const band=o.color??[0x1f4a40,0x23365c,0x6d2430,0x2b2b2f,0x8c5a24,0x39566b][roll(seed,20,6)],cream=0xfff0ce,r=w/2,D=1.16,edge=brass
 // Stone-faced bearing piers carry the wall above the shop.
 const door=o.door==='Left'?-r+1.35:o.door==='Right'?r-1.35:0
 const spans=[[-r+.42,door-D/2-.16],[door+D/2+.16,r-.42]]
 both(s=>f.b(s*(r-.21),0,T/2,.42,h,T,C.wall,brick|post))
 for(const s of [-1,1])f.b(door+s*(D/2+.08),0,T/2+.05,.16,h,T-.1,C.wall,brick|post)
 f.b(0,2.94,T/2,w-.84,h-2.94,T,C.wall,brick)
 for(const [a,b] of spans){
  const W=b-a,x=(a+b)/2;if(W<.4)continue
  f.b(x,0,.17,W,.58,.2,band,wood);f.b(x,0,.05,W-.01,.12,.1,tint(band,-18),wood);f.b(x,.58,.09,W+.04,.06,.32,tint(band,12),wood)
  repeat(W,.85,(u,i,n)=>{const p=W/n;f.b(x+u,.17,.062,p-.12,.36,.022,tint(band,16),wood);f.b(x+u,.21,.045,p-.22,.28,.024,tint(band,-6),wood)})
  f.b(x,.64,.13,W,2.3,.03,glass,pane)
  repeat(W,1.05,(u,i,n)=>{if(i)f.b(x+u-W/n/2,.64,.1,.055,2.3,.11,band,wood)})
  f.b(x,2.3,.1,W,.055,.12,band,wood)
  repeat(W,.34,(u,i,n)=>{if(i)f.b(x+u-W/n/2,2.355,.1,.026,.56,.07,band,wood)})
  // Stepped display platform with goods behind the glass.
  f.b(x,.0,.62,W,.5,.62,0xb99c74,wood);f.b(x,.5,.75,W,.18,.34,0xcdb48c,wood)
  repeat(W-.2,.36,(u,i)=>{const c=accent(seed+i*3),H=.12+.05*(hash(seed+i)%4);f.b(x+u,.5,.45,.19,H,.17,c,wood);f.b(x+u,.5+H,.45,.12,.05,.1,tint(c,30),wood);f.b(x+u+.08,.68,.74,.16,H+.1,.15,accent(seed+i*5+1),wood)})
 }
 // Recessed doorway with a tiled floor and an open leaf.
 f.b(door,2.94-.62,.2,D,.5,.03,glass,pane);f.b(door,2.24,.17,D,.08,.2,band,wood)
 f.leaf(door,.345,1.02,{way:false,shut:false,face:.025},L=>{
  both(s=>L.b(s*.44,.01,0,.14,2.2,.05,band,wood));L.b(0,.01,0,.74,.86,.05,band,wood);L.b(0,2.05,0,.74,.16,.05,band,wood);L.b(0,.87,0,.74,1.18,.014,lightGlass(12),pane);both(q=>L.b(.41,.95,q*.045,.04,.28,.05,brass,metal))
 })
 for(let i=0;i<5;i++)for(let k=0;k<2;k++)f.b(door+(i-2)*D/5,.004,.06+k*.2,D/5-.008,.012,.19,(i+k)%2?0x2d3133:0xe0dac9)
 // Pilasters, consoles, fascia, cornice and blind box.
 for(const x of [-r+.21,r-.21]){
  proud(f,x,0,.44,.34,.13,tint(band,-14),wood);proud(f,x,.34,.36,2.3,.085,band,wood);both(s=>proud(f,x+s*.1,.46,.045,2.0,.1,tint(band,16),wood))
  proud(f,x,2.64,.42,.07,.13,edge,metal);proud(f,x,2.71,.34,.62,.24,band,wood);proud(f,x,2.71,.2,.42,.28,tint(band,14),wood);proud(f,x,3.33,.46,.09,.36,tint(band,8),wood)
 }
 proud(f,0,2.8,w-.84,.55,.1,band,wood);proud(f,0,2.76,w-.84,.045,.15,edge,metal);proud(f,0,3.35,w-.92,.075,.27,tint(band,10),wood)
 proud(f,0,3.425,w+.02,.05,.4,C.stone);proud(f,0,3.475,w+.04,.03,.43,lead,metal)
 const title=(o.title??'').toUpperCase().slice(0,18)
 if(title)f.text(title,0,2.91,-.115,Math.min(.33,(w-1.3)/(title.length*6*1.25)*7),o.lettering??cream,1.25)
 for(const s of [-1,1]){f.b(s*w*.26,3.2,-.39,.03,.03,.6,iron,metal);f.b(s*w*.26,3.12,-.63,.3,.1,.12,iron,metal);f.b(s*w*.26,3.105,-.63,.24,.02,.09,ember,lamp)}
 if(o.awning){
  const n=2*Math.round((w-1)/.5)+1
  for(let i=0;i<n;i++){const x=((i+.5)/n-.5)*(w-1),c=i%2?cream:band,W=(w-1)/n
   for(let k=0;k<4;k++)f.b(x,2.69-k*.075,-.24-k*.29,W,.08,.3,c,wood);f.b(x,2.295,-1.27,W,.2,.03,c,wood)}
  both(s=>f.b(s*(w/2-.56),2.42,-.66,.035,.035,1.19,iron,metal))
 }
})

// How each kind of London building composes those parts.
export const styles={
 'Victorian terrace':{pitch:1.9,win:{kind:'Box sash',cols:2,rows:1},w:1.05,h:1.62,sill:.62,head:'Segmental arch',cornice:'Corbel table',door:'Victorian',bay:'Hipped',course:true,apron:true,scheme:21},
 'Georgian townhouse':{pitch:2.1,win:{kind:'Box sash',cols:3,rows:2},w:1.12,h:1.72,sill:.55,head:'Gauged brick',cornice:'Modillion',door:'Georgian',course:true,rustic:true,balcony:true,scheme:9},
 'Edwardian villa':{pitch:2.2,win:{kind:'Box sash',cols:3,rows:1},w:1.18,h:1.55,sill:.68,head:'Stone lintel',cornice:'Eaves',door:'Porch',bay:'Parapet',bays:2,quoins:true,course:true,scheme:26},
 'Interwar semi':{pitch:2.5,win:{kind:'Casement',cols:2,rows:3},w:1.55,h:1.3,sill:.88,head:'Soldier course',cornice:'Eaves',door:'Arched',bay:'Hipped',bays:2,panel:'Tiles',scheme:27},
 Cottage:{pitch:2.6,win:{kind:'Casement',cols:2,rows:3,sill:'Oak'},w:1.1,h:1.08,sill:.92,head:'Oak beam',cornice:'Eaves',door:'Porch',quoins:true,shutters:true,wallMat:0,centre:true,scheme:9},
 Farmhouse:{pitch:2.5,win:{kind:'Box sash',cols:3,rows:2},w:1.1,h:1.42,sill:.78,head:'Stone lintel',cornice:'Coping',door:'Porch',quoins:true,wallMat:0,centre:true,stonePlinth:true,scheme:14},
 'Modern house':{pitch:2.7,win:{kind:'Casement',cols:2,rows:1},w:1.5,h:1.15,sill:.98,head:'Soldier course',cornice:'Eaves',door:'Porch',bay:'Hipped',bays:1,course:true,scheme:27},
 'Modern terrace':{pitch:2.5,win:{kind:'Casement',cols:2,rows:1},w:1.6,h:1.2,sill:.95,head:'Soldier course',cornice:'Eaves',door:'Porch',panel:'Tiles',quoins:true,apron:true,course:true,scheme:33},
 Bungalow:{pitch:3,win:{kind:'Casement',cols:3,rows:1},w:2,h:1.3,sill:.86,head:'Soldier course',cornice:'Eaves',door:'Porch',bay:'Hipped',shell:'Detached',scheme:32},
 'Mansion block':{pitch:2.3,win:{kind:'Box sash',cols:2,rows:1},w:1.2,h:1.65,sill:.6,head:'Hood mould',cornice:'Modillion',door:'Georgian',bay:'Parapet',bays:9,quoins:true,course:true,balcony:true,scheme:7},
 'Council flats':{pitch:2.9,win:{kind:'Modern',cols:1},w:1.75,h:1.3,sill:.88,head:'Concrete',cornice:'Coping',door:'Canopy',decks:true,scheme:8},
 'Shop parade':{pitch:2.2,win:{kind:'Box sash',cols:2,rows:1},w:1.15,h:1.6,sill:.62,head:'Segmental arch',cornice:'Dentil',shop:true,quoins:true,course:true,apron:true,scheme:1},
 'Office block':{pitch:2.4,win:{kind:'Metal strip'},w:2.05,h:1.9,sill:.62,head:'Concrete',cornice:'Coping',fins:true,shop:true,course:false,scheme:3}
}

// No two builders worked alike. The seed picks one of these over the style's own
// front: other window heads, panes, cornices, doors and bays. Seed 7, the one a
// new building starts with, always has the front exactly as listed above.
const sash=(cols,rows)=>({kind:'Box sash',cols,rows}),casement=(cols,rows)=>({kind:'Casement',cols,rows})
export const fashions={
 'Victorian terrace':[{},{head:'Gauged brick',win:sash(1,1),cornice:'Dentil',bay:'Parapet'},{head:'Stone lintel',bay:null,door:'Arched',quoins:true,cornice:'Eaves'},{head:'Hood mould',win:sash(2,2),bays:2,cornice:'Modillion',apron:false},{head:'Soldier course',win:sash(3,2),bay:null,course:false,w:.95,pitch:1.6,cornice:'Coping'},{head:'Segmental arch',win:casement(2,1),door:'Porch',bay:'Parapet',bays:2,apron:false}],
 'Georgian townhouse':[{},{head:'Stone lintel',win:sash(2,2),balcony:false,cornice:'Dentil'},{head:'Gauged brick',win:sash(2,1),rustic:false,quoins:true,cornice:'Coping'},{head:'Hood mould',win:sash(3,2),balcony:false,cornice:'Modillion',w:1.02,pitch:1.8},{head:'Segmental arch',win:sash(3,2),rustic:false,course:false,balcony:true,cornice:'Coping'},{head:'Stone lintel',win:sash(3,1),quoins:true,door:'Victorian',balcony:false,cornice:'Corbel table'}],
 'Edwardian villa':[{},{head:'Segmental arch',bay:'Hipped',bays:1,cornice:'Corbel table',quoins:false},{head:'Soldier course',win:casement(3,2),bays:1,door:'Arched'},{head:'Hood mould',win:sash(2,1),bay:'Hipped',door:'Victorian',cornice:'Dentil'}],
 'Interwar semi':[{},{head:'Oak beam',win:casement(3,2),bay:'Parapet',bays:1,panel:null},{head:'Concrete',win:casement(3,1),bays:1,door:'Porch',panel:'Tiles'},{head:'Stone lintel',win:casement(2,2),bay:'Parapet',bays:2,panel:null,quoins:true}],
 Cottage:[{},{shutters:false,head:'Stone lintel',win:sash(2,2)},{quoins:false,win:casement(2,2),door:'Arched'},{shutters:false,quoins:false,head:'Segmental arch',win:casement(3,2),w:1.25}],
 Farmhouse:[{},{head:'Segmental arch',win:casement(2,3),cornice:'Eaves'},{head:'Oak beam',shutters:true,cornice:'Eaves'}],
 'Modern house':[{},{head:'Concrete',win:casement(3,1),w:1.8,bay:null,panel:'Tiles'},{head:'Stone lintel',win:casement(2,2),quoins:true,bay:'Parapet'},{head:'Segmental arch',win:casement(1,1),w:1.05,h:1.25,bays:2}],
 'Modern terrace':[{},{head:'Concrete',win:casement(3,1),w:1.9,quoins:false,course:false},{head:'Segmental arch',win:casement(2,2),apron:false,door:'Canopy',quoins:false},{head:'Stone lintel',win:casement(1,1),w:1.1,panel:null,course:false}],
 Bungalow:[{},{head:'Concrete',win:casement(2,2),bay:'Parapet'},{head:'Stone lintel',win:casement(3,2),door:'Arched',quoins:true}],
 'Mansion block':[{},{head:'Stone lintel',win:sash(3,2),bay:'Hipped',cornice:'Dentil'},{head:'Segmental arch',bay:null,quoins:false,cornice:'Corbel table'},{head:'Gauged brick',win:sash(2,2),bays:3,balcony:false,cornice:'Coping'}],
 'Council flats':[{},{win:casement(2,1),head:'Soldier course',w:1.6},{win:casement(3,1),w:2,course:true},{decks:false,course:true,win:casement(2,1),head:'Concrete',quoins:true}],
 'Shop parade':[{},{head:'Gauged brick',win:sash(3,2),cornice:'Modillion',apron:false},{head:'Stone lintel',win:sash(1,1),quoins:false,cornice:'Corbel table'},{head:'Hood mould',win:sash(2,2),pitch:1.8,w:1,cornice:'Dentil'},{head:'Soldier course',win:casement(2,2),w:1.5,pitch:2.7,apron:false,cornice:'Coping'},{head:'Pediment',win:sash(2,1),quoins:false,cornice:'Modillion'}]
}
export const styleOf=(style,seed=7)=>{const F=fashions[style],S=styles[style];if(!F||!S)return S;const n=F.length;return {...S,...F[((Math.round(seed)-7)%n+n)%n]}}
export const front=recipe('street front',false,function(f,{style,w,h,level,levels,C,seed,shop,door:side},plan={}){
 const S=styleOf(style,seed),mat=S.wallMat??brick,last=level===levels-1,hasShop=!level&&(shop??S.shop)
 if(hasShop){shopfront(f,w,h,C,typeof shop==='object'?shop:{},seed);plan.shop=true;return}
 const holes=[];let doorAt=null
 const wide=2.56,bays=S.bay&&level<(S.bays??1)&&w>=4.9
 if(!level){doorAt=side==='Centre'?0:(side==='Left'?-1:1)*(w/2-1.256);holes.push({x:doorAt,w:1.24,sill:0,h:h,door:true})}
 if(bays){
  // Keep the upper bay straight above the one below.
  // A centre door gets a matching pair of bays when there is room for them.
  const middle=side==='Centre',free=[-w/2+.3,middle?-1.24:w/2-1.256-1.1],W=Math.min(wide,free[1]-free[0]),x=(free[0]+free[1])/2
  if(W>=1.7)for(const s of middle?[-1,1]:[side==='Left'?-1:1])holes.push({x:middle?s*-x:s*x,w:W,sill:S.sill,h:S.h,bay:true})
 }
 const spans=[];let at=-w/2
 for(const v of [...holes].sort((a,b)=>a.x-b.x)){const pad=v.door?.45:.3;spans.push([at,v.x-v.w/2-pad]);at=v.x+v.w/2+pad}
 spans.push([at,w/2])
 for(const [a,b] of spans){
  const W=b-a-.36;if(W<S.w*.72)continue
  const n=Math.max(1,Math.round(W/S.pitch));for(let i=0;i<n;i++)holes.push({x:a+.18+(i+.5)*W/n,w:Math.min(S.w,W/n-.35),sill:S.sill,h:Math.min(S.h,h-S.sill-.5),apron:S.apron})
 }
 plan.holes=holes
 const walls=holes.map(v=>v.door?{...v,h:h}:v)
 masonry(f,w,h,walls,C,{seed:seed+level,mat})
 if(!level)plinth(f,w,holes,C,S.stonePlinth||mat===0)
 if(S.rustic&&!level)rustication(f,w,h-.2,holes,C)
 if(S.quoins)quoins(f,w,h-(last?.42:.05),C,seed)
 for(const [i,v] of holes.entries()){
  const k=seed*7+level*13+i
  if(v.door){door(f.sub(v.x,0,0),h,S.door,C,seed,{side:Math.abs(v.x)<.1||v.x<0?1.03:-1.03,stained:style==='Edwardian villa'});continue}
  if(v.bay){bay(f.sub(v.x,0,0),v.w+.3,v.sill,v.h,h,C,{...S.win,panel:S.panel},k,level===Math.min(levels,S.bays??1)-1?S.bay:null);continue}
  const W=f.sub(v.x,v.sill,0)
  window(W,v.w,v.h,{...S.win,open:roll(k,4,5)===0},C,k)
  head(W.sub(0,v.h-.004,0),v.w,style==='Georgian townhouse'&&level===1?'Pediment':S.head,C,seed)
  if(S.shutters)both(s=>{const x=s*(v.w/2+.29);proud(W,x,-.02,.4,v.h+.04,.05,C.door,wood);for(let q=0;q<9;q++)proud(W,x,.07+q*(v.h-.14)/9,.3,(v.h-.14)/9*.62,.064,tint(C.door,14),wood);proud(W,x-s*.16,v.h*.25,.1,.03,.07,iron,metal);proud(W,x-s*.16,v.h*.75,.1,.03,.07,iron,metal)})
  if(!S.decks&&!S.balcony&&!S.fins&&roll(k,6,4)===0){
   W.b(0,-.02,-.17,v.w*.86,.17,.18,0x6b4631,wood)
   repeat(v.w*.8,.16,(x,q)=>{W.b(x,.15,-.17,.13,.12+.03*(q%3),.15,tint(0x4a663a,q%4*9),leaf);W.b(x,.27,-.18,.07,.074,.07,accent(seed+q%3),wood)})
  }
 }
 if(S.course&&!last)course(f.sub(0,h-.16,0),w-.008,C,seed)
 if(level&&S.balcony&&level===1&&w>5)balcony(f,Math.min(w-.6,holes.length>1?w-.7:2.2),C)
 if(S.decks&&level){
  // Deck access: a continuous walkway, brick parapet and painted rail.
  const d=1.3
  f.b(0,-.18,-d/2+.01,w,.18,d,0xa7a298);f.b(0,-.2,-d-.02,w,.24,.06,0xb9b4a8)
  f.b(0,.04,-d+.06,w,.72,.11,tint(C.wall,-5),brick);f.b(0,.76,-d+.06,w,.06,.17,0xb3aea2)
  repeat(w,1.5,(x,i,n)=>f.b(x-w/n/2+.03,.82,-d+.06,.045,.28,.045,C.door,metal));f.b(0,1.08,-d+.06,w,.05,.06,C.door,metal)
  repeat(w,3.4,(x,i)=>{f.b(x,2.5,-.06,.55,.07,.14,0xdad6cb,metal);f.b(x,2.475,-.07,.48,.025,.1,ember,lamp)
   if(i%2){both(s=>f.b(x+.5+s*.45,0,-.62,.03,1.53,.03,iron,metal));f.b(x+.5,1.5,-.62,.9,.02,.02,0xe8e2d2,wood);for(let q=0;q<3;q++)f.b(x+.2+q*.29,.95,-.62,.22,.55,.02,accent(seed+q+i),wood)}
   else{bell.pot(f.sub(x-.6,0,-.28),.3,0x9c5934,seed+i);bell.pot(f.sub(x-.22,0,-.24),.22,0x446a72,i|1)}})
 }
 if(S.decks&&!level)repeat(w,3.4,(x,i,n)=>{const p=x-w/n/2+.12;if(Math.abs(p-doorAt)>1)f.b(p,0,-1.2,.24,h,.24,0xa7a298)})
 if(S.fins){
  repeat(w,S.pitch,(x,i,n)=>{f.b(x-w/n/2+.13,0,-.16,.26,h,.34,C.stone);f.b(x-w/n/2+.13,0,-.35,.1,h,.05,tint(C.stone,10))});f.b(w/2-.13,0,-.16,.26,h,.34,C.stone)
  proud(f,0,0,w-.02,.5,.05,C.relief,metal);repeat(w,.4,x=>proud(f,x,.06,.03,.38,.075,tint(C.relief,18),metal))
 }
 if(last)cornice(f.sub(0,h-.4,0),w-.008,S.cornice,C)
 services(f,w,h,seed+level*3,level,holes)
 downpipe(f,(side==='Left'?1:-1)*(w/2-.13),h+(last?-.42:.18),!level,last)
})
export const back=recipe('rear front',false,function(f,{style,w,h,level,levels,C,seed},plan={}){
 const S=styles[style],n=Math.max(1,Math.round(w/2.6)),holes=[]
 for(let i=0;i<n;i++)holes.push({x:(i+.5)*w/n-w/2,w:Math.min(1.3,w/n-.7),sill:.95,h:1.32})
 plan.holes=holes
 masonry(f,w,h,holes,C,{seed:seed+level+40,mat:S.wallMat??brick})
 holes.forEach((v,i)=>{const W=f.sub(v.x,v.sill,0);window(W,v.w,v.h,{...S.win,cols:1,rows:1},C,seed+i+level*5+9);head(W.sub(0,v.h-.004,0),v.w,S.wallMat===0?'Oak beam':'Soldier course',C,seed)})
 const x=w/2-.32
 downpipe(f,x,h+(level===levels-1?-.1:.18),!level,false)
 if(level)both(s=>f.b(x-.35+s*.18,.45+s*.03,-.1,.36,.06,.06,iron,metal))
 else{f.b(x-.55,.3,-.02,.24,.24,.06,0xcfc9bb,metal);proud(f,0,0,w,.22,.05,C.relief,brick)}
})

export const lining=recipe('plaster',false,function(f,a,b,h,holes,c){
 // Plaster on the room side of an outer wall, cut around the openings.
 const box=(x0,x1,y0,y1)=>{if(x1-x0>.01&&y1-y0>.01)f.b((x0+x1)/2,y0,T+.006,x1-x0,y1-y0,.012,c|plastered)}
 let at=a
 for(const v of [...holes].sort((p,q)=>p.x-q.x)){
  const l=Math.max(a,v.x-v.w/2),r=Math.min(b,v.x+v.w/2);if(r<=l)continue
  box(at,l,0,h);if(v.sill)box(l,r,0,v.sill-.04);box(l,r,v.door?2.62:v.sill+v.h,h);at=r
 }
 box(at,b,0,h)
})
// The side of a house at the end of a row: bricked-up windows from the days of
// the window tax, bands that carry on round the corner, a pipe, ivy, or an old
// painted sign on the wall of a shop.
export const flank=recipe('end wall',false,function(f,w,h,C,seed,{level=0,levels=1,title='',mat=brick,head:kind='Segmental arch'}={}){
 const xs=[-w*.27,w*.23]
 if(title&&level===levels-1&&level){const n=Math.min(w-1.6,title.length*.52+.8);f.b(-.1,.75,-.012,n+.3,1.5,.03,tint(C.stone,-14));f.b(-.1,.83,-.016,n+.14,1.34,.03,tint(C.door,-4));f.text(title.toUpperCase(),-.1,1.22,-.04,.56,tint(C.stone,6),1.1,0)}
 else for(const x of xs){const W=1.06,H=1.5,y=.78;f.b(x,y,-.004,W,H,.03,tint(C.wall,-16),mat);both(s=>f.b(x+s*(W/2+.04),y,-.02,.08,H,.06,tint(C.relief,4),mat===0?0:brick));proud(f,x,y-.1,W+.24,.1,.11,C.stone);head(f.sub(x,y+H,0),W,kind,C,seed+level)}
 proud(f,0,h-.02,w-.05,.12,.05,C.stone);if(!level){proud(f,0,0,w-.05,.32,.06,C.relief,mat===0?0:brick);proud(f,0,.32,w-.05,.05,.04,C.stone)}
 if(level<levels)downpipe(f,w/2-.7,h+.18,!level,false)
 if(roll(seed,51,3)===0&&level<2)for(let i=0;i<9-level*4;i++){const s=.9-.05*i;f.b(-w*.02+(roll(seed,i+60,9)-4)*.16,(level?0:.1)+i*.32,-.1,s,.55,.2,tint(0x3f6a38,(i*7)%14-7),leaf)}
})
export {masonry}
