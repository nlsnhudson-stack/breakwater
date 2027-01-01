// Buildings, facades, furnished rooms and single objects at Bell Street's
// standard. One settings object in, ordinary destructible blocks out.
import {draw,Frame,hash,recipe,renamed,clamp} from './bell-frame.mjs'
import {recipes as bell,uses,lots,schemes,finishes,tint,accent,storey,shopRise,depth,plastered} from './bell-recipes.mjs'
import {bellDoors,hingeBell,hang} from './doors.mjs'
import {flank,roomDoor,styles,front,back,lining,window as sash,head,masonry,door as entrance,shopfront,bay,balcony,cornice,cornices,heads,windows as windowKinds,lightGlass} from './facades.mjs'
import {objects,rooms,arrange,furnished,extent,sides} from './furnish.mjs'
import {tower,looks,towerLimits} from './tower.mjs'
import {civics,civicNames,civic} from './civics.mjs'
import {brandOf} from './brands.mjs'
import {road,roadPieces,roadDefaults,normalRoad} from './roads.mjs'
export const flats='Del Boy flats'
const pub='Bell Street pub'
// Signs written into Bell Street's own buildings, and what a new title changes.
const signs={'Bell Street pub':['THE FOX','FOX'],'Bell Street library':['BELL LIBRARY'],'Bell Street cinema':'ORBIT'}
const renaming=(style,title)=>{const t=title?.toUpperCase(),s=signs[style];if(!t||!s)return null;if(typeof s==='string')return Object.fromEntries([[s,t],...[...s].map((c,i)=>[c,t[i]??' '])]);return {[s[0]]:t,'BELL STREET':'',...(s[1]?{[s[1]]:t.replace(/^THE /,'').split(' ')[0]}:{})}}
export {civics,civicNames}
// How far back a building reaches from its front.
export const depthOf=spec=>{const d=civics[spec?.style]?.depth;return typeof d==='function'?d(spec.width):d??depth}
export const ends=['None','Left','Right','Both']
export const endable=spec=>!!styles[spec.style]&&spec.kind==='Building'
export const titled=style=>style===flats||!!signs[style]||!!civics[style]?.title||!!styles[style]?.shop
export {roadPieces,looks,styles,objects,rooms,sides,heads,cornices,windowKinds,extent,arrange}
const shops=['Pub','Bakery','Florist','Office','Library','Chemist','Market','Cafe','Barber','Cinema','Records','Chippy']
// Each style borrows a Bell Street carcass: party walls, stairs, floors, roof.
const carcass={'Victorian terrace':'Terrace','Georgian townhouse':'Townhouse','Edwardian villa':'Semi','Interwar semi':'Semi',Cottage:'Terrace',Farmhouse:'Detached','Modern house':'Detached','Modern terrace':'Terrace',Bungalow:'Flat','Mansion block':'Flat','Council flats':'Flat','Shop parade':'Bakery','Office block':'Office'}
const least={Terrace:7.5,Townhouse:8,Semi:9,Detached:9.5,Flat:10,Pub:13,Bakery:11,Florist:10,Office:12,Library:15,Chemist:11,Market:13,Cafe:12,Barber:11,Cinema:18,Records:11,Chippy:11}
export const originals=uses.map(v=>'Bell Street '+v.toLowerCase())
export const buildingStyles=[...Object.keys(styles),flats,...civicNames,...originals]
export const schemeNames=lots.map((l,i)=>i+1+' · '+finishes[schemes[i][0]].replace(/([a-z])([A-Z])/g,'$1 $2').toLowerCase()+' · '+l.type.toLowerCase())
export function palette(i){const [finish,wall,relief,stone,joinery,door,tile]=schemes[i];return {finish,wall,relief,stone,joinery,door,tile}}
// Each front of the flats brings its own colours until another scheme is picked.
export const colours=s=>{const look=s.style===flats?looks[s.look]:civics[s.style];return {...palette(s.scheme),...(look&&s.scheme===look.scheme?look.C:{})}}
const number=(v,label,a,b,whole)=>{if(!Number.isFinite(v)||v<a||v>b||whole&&!Number.isInteger(v))throw Error(`${label} must be ${whole?'a whole number ':''}from ${a} to ${b}`);return v}
const choice=(v,label,list)=>{if(!list.includes(v))throw Error('Unknown '+label+': '+v);return v}

export function limits(style,interior='Furnished'){
 const original=originals.indexOf(style)
 if(style===flats)return towerLimits
 if(civics[style]){const c=civics[style];return {width:c.width,floors:c.most?[1,c.most]:[c.floors,c.floors]}}
 if(original>=0)return {width:[least[uses[original]],original===uses.indexOf('Cinema')?18:16],floors:[1,uses[original]==='Cinema'?2:6]}
 return {width:[interior==='Bell Street'?least[carcass[style]]:5,16],floors:[1,6]}
}
// The stairs rise beside the right-hand door, and flats keep their hall there.
export const doorways=(kind,style)=>style===flats||civics[style]?['Centre']:kind==='Facade'||styles[style]?.shop?['Left','Centre','Right']:carcass[style]==='Flat'||originals.includes(style)?['Right']:['Centre','Right']
export function defaults(kind,name){
 if(kind==='Building'){
  if(name===flats)return {kind,style:name,look:'Concrete balconies',width:12.54,floors:16,seed:7,scheme:looks['Concrete balconies'].scheme,interior:'Furnished',door:'Centre',title:'Nelson House'}
  if(civics[name]){const c=civics[name];return {kind,style:name,width:c.w,floors:c.floors,seed:7,scheme:c.scheme,interior:'Furnished',door:'Centre',title:c.title??''}}
  const i=originals.indexOf(name),type=i<0?carcass[name]:uses[i],lot=lots.find(l=>l.type===type)
  return {kind,style:name,width:i<0?{Cottage:7.5,'Victorian terrace':6,'Georgian townhouse':7,'Edwardian villa':8.5,'Interwar semi':8,Farmhouse:10.5,'Modern house':9,'Modern terrace':5.8,Bungalow:12,'Mansion block':12,'Council flats':12,'Shop parade':8,'Office block':12}[name]:lot.w,
   floors:i<0?{Cottage:2,'Victorian terrace':2,'Georgian townhouse':3,'Edwardian villa':2,'Interwar semi':2,Farmhouse:2,'Modern house':2,'Modern terrace':2,Bungalow:1,'Mansion block':5,'Council flats':4,'Shop parade':3,'Office block':4}[name]:lot.floors,
   seed:7,scheme:i<0?styles[name].scheme:lots.indexOf(lot),interior:i<0?'Furnished':'Bell Street',door:styles[name]?.centre?'Centre':'Right',title:{'Shop parade':'Bell Cafe','Office block':'Hart and Co'}[name]??''}
 }
 if(kind==='Facade')return {kind,style:name,width:styles[name].shop?8:6.5,floors:2,height:2.92,ground:styles[name].shop?3.57:2.92,seed:7,scheme:styles[name].scheme,door:styles[name].centre?'Centre':'Right',title:styles[name].shop?'Bell Cafe':''}
 if(kind==='Room')return {kind,room:name,width:4.4,depth:4,height:2.7,seed:7,shell:true,doorSide:'Back',windowSide:'Front'}
 if(kind==='Object'){const def=objects[name];return {kind,object:name,seed:7,...def.options}}
 if(kind==='Road')return roadDefaults(name)
 throw Error('Unknown construction kind')
}

function repaint(rows,{w,type,floors,color,seed},i){
 // The street repaints its original colours after loading. Same rules here,
 // from finishRow in highstreet_masonry.inc.
 const m=palette(i),n=seed+11,r=w/2,stone=0xcdbea5,chalk=0xefe9d8,use=uses.indexOf(type),shop=use>=uses.indexOf('Pub')
 const blend=(a,b,q)=>{let v=0;for(const k of [16,8,0])v|=((a>>k&255)*(4-q)+(b>>k&255)*q>>2)<<k;return v}
 const near=(a,b)=>Math.abs(a-b)<.001
 for(const b of rows){
  const x=b.p[0],z=-b.p[2],[W,h,d]=b.s,level=b.level,roof=level===floors,y=b.p[1]-(level*storey+(level&&shop?shopRise-storey:0)),c=b.rgb
  if(b.mat===3){
   if(roof){
    if(type==='Library')b.rgb=m.relief;else if(b.taper)b.rgb=tint(m.wall,-8);else if(c===0x88533b)b.rgb=blend(m.tile,0xa86649,3)
    else if(c!==0xb8623d&&c!==0x8e4428)b.rgb=blend(m.relief,0x783e34,1)
    continue
   }
   const original=hash(n+level*11)%13-6,offset=(c>>16&255)-(color>>16&255)-original
   if(near(h,.084)&&W<.23){b.rgb=tint(m.wall,offset+Math.trunc(original/2));continue}
   if(h<.151){b.rgb=c===stone?m.stone:tint(m.relief,h<.087?-8:3);continue}
   let v=Math.trunc(Math.min(7,Math.max(-10,offset)))+Math.trunc(original/2),body=m.wall
   if(d>8&&W<.35&&!(type==='Pub'&&x>0||type==='Library'&&x<0))v-=9
   if(z>depth-.4)v-=5
   if(z<-.2&&h<.8)body=blend(body,m.relief,m.finish===5?3:1)
   else if(!b.post&&y<.54&&z<.35)body=blend(body,m.relief,1)
   b.rgb=tint(body,v);continue
  }
  if(roof){if(b.mat===0&&b.taper)b.rgb=tint(m.tile,(c>>16&255)-(n%3?0x44:0x80));else if(b.mat===0&&c===stone)b.rgb=m.stone;continue}
  if(shop&&!level)continue
  const flank=(type==='Pub'||type==='Library')&&Math.abs(x)>r-.31,doorPaint=b.mat===6&&!level&&!shop&&Math.abs(x-r+1.256)<1.16&&z<1.283
  if(!flank&&!doorPaint&&z>.306&&z<depth-.306)continue
  if(b.mat===0){
   if(c===0xb8694c)b.rgb=m.relief
   else if(c===stone||c===chalk)b.rgb=type==='Library'&&h>2.9||near(h,.166)&&(m.finish===0||m.finish===2)?m.relief:near(h,.148)&&m.finish===5?tint(m.stone,-14):m.stone
  }else if(b.mat===6){
   if(doorPaint){const old=accent(n*43),hit=[[old,0],[tint(old,26),27],[tint(old,36),35],[tint(old,8),7]].find(v=>v[0]===c);if(hit){b.rgb=hit[1]?tint(m.door,hit[1]):m.door;continue}}
   if(c===(n%5===1?0x36514b:n%5===3?0x594438:chalk)||c===chalk)b.rgb=m.joinery
  }
 }
}

const partition=(f,a,b,doors,seed=0)=>{
 // One stud wall with any number of framed openings.
 let at=a
 for(const d of [...doors].sort((p,q)=>p-q)){
  const l=d-.5,r=d+.5
  if(l-at>.01)f.b((at+l)/2,0,0,l-at,2.92,.12,0xe1d9c9|plastered,0)
  f.b(d,2.12,0,1,.8,.12,0xe1d9c9|plastered,0);for(const s of [-1,1])f.b(d+s*.48,0,0,.04,2.12,.15,0xe9e3d3,6);f.b(d,2.08,0,.92,.04,.15,0xe9e3d3,6);roomDoor(f,d,.042,.9,{face:.018,centre:-.042,shut:hash(seed+Math.round(d*50))%5<2});at=r
 }
 if(b-at>.01)f.b((at+b)/2,0,0,b-at,2.92,.12,0xe1d9c9|plastered,0)
}
const hallway=recipe('hallway',false,(f,x0,x1,runs,h,floor)=>{
 for(const [a,b,below,overhead] of runs){
  const x=(x0+x1)/2,z=(a+b)/2,w=x1-x0,d=b-a
  if(overhead)f.b(x,h-.014,z,w,.014,d,0xefece2|plastered)
  if(below){const n=Math.max(2,Math.round(d/.24));for(let i=0;i<n;i++)f.b(x,0,a+(i+.5)*d/n,w-.01,.012,d/n-.006,tint(floor,(i*7%5-2)*5),6)}
 }
})
const walls=recipe('partitions',false,(f,list)=>{for(const [x,z,turn,a,b,doors] of list)partition(f.sub(x,0,z,turn),a,b,doors,Math.round(z*100)+f.level*17)})

// Where a flight begins and ends along the house, and how far into the room it is kept clear.
export const stairEnds=[[1.55,2.59],[7.04,8.1]],stairClear=1.15
function interiors(f,{style,r,level,levels,seed,shop,h},holes,report){
 // Rooms are planned around the stair hall that Bell Street's houses share.
 const L=-r+.309,R=r-1.73,W=R-L,kind=carcass[style],flat=kind==='Flat',zMax=depth-.333
 const facing=(plan,x0,w,flipX)=>(plan.holes??[]).filter(v=>!v.door).map(v=>({at:(flipX?-v.x:v.x)-x0,width:v.w,sill:v.sill})).filter(v=>v.at>.2&&v.at<w-.2)
 const add=(type,x0,z0,w,d,doors,windows=[],finishes=true)=>{
  const spec={type,w,d,h,seed:hash(seed*7+level*31+Math.round(z0*10))%997,finishes,...(shop&&!level&&shop.color!==undefined?{brand:{band:shop.color,ink:shop.lettering,name:shop.title}}:{})}
  let plan=arrange({...spec,doors,windows})
  // Too small for a bed: a box room makes a better study.
  if(plan.lacks.includes('bed')){type=spec.type='Study';plan=arrange({...spec,doors,windows})}
  furnished(f.sub(x0,0,z0),spec,plan);report.push({level,type,area:+(w*d).toFixed(1),items:plan.placed.length,missing:plan.missing,lacks:plan.lacks,reachable:plan.reachable})
 }
 const street=(x0,w)=>facing(holes.front,x0,w).map(v=>({...v,side:0})),yard=(x0,w)=>facing(holes.back,x0,w,true).map(v=>({...v,side:2}))
 const entry=(holes.front.holes??[]).filter(v=>v.door&&v.x>L+.3&&v.x<R-.3).map(v=>({side:0,at:v.x-L,width:1.24,open:true,deep:1.25}))
 // The stair hall is open to the room beside it, except along the flight.
 const above=level+1<levels,hall=(z0,d)=>(above?[[0,2.53-z0],[7.09-z0,d]]:[[0,d]]).map(([a,b])=>[Math.max(0,a),Math.min(d,b)]).filter(([a,b])=>b-a>.3).map(([a,b])=>({side:1,at:(a+b)/2,width:b-a,open:true})).concat(landings(z0,d))
 // Nothing stands where people step on or off the stairs.
 const landings=(z0,d)=>stairEnds.map(([a,b])=>[Math.max(0,a-z0),Math.min(d,b-z0)]).filter(([a,b])=>b-a>.3).map(([a,b])=>({side:1,at:(a+b)/2,width:b-a,open:true,deep:stairClear}))
 const cut=[2.59,7.04]
 hallway(f,R+.06,r-.31,[[.334,cut[0],true,true],[...cut,!level,!above],[cut[1],kind==='Office'||!level&&!flat?zMax:7.887,true,true]],h,flat||shop?0x8d8577:0x8f6844)
 if(shop&&!level){
  const z0=1.36
  add(shop.kind,L,z0,W,zMax-z0,[{side:0,at:Math.min(W-.6,Math.max(.6,(shop.door==='Left'?-r+1.35:shop.door==='Right'?r-1.35:0)-L)),width:1.1,open:true,deep:.9},{side:0,at:W/2,width:W,open:true,deep:.05},...hall(z0,zMax-z0)].filter((v,i)=>i!==1||(v.solid=true)));return
 }
 if(kind==='Office'){add('Office',L,.334,W,zMax-.334,hall(.334,zMax-.334),[...street(L,W),...yard(L,W)]);return}
 if(!level&&!flat){
  const z=4.81,D=R-.88
  walls(f,[[0,z,0,L,R,[D]]])
  add(W>7?'Dining room':'Living room',L,.334,W,z-.06-.334,[{side:2,at:D-L,width:1},...entry,...hall(.334,z-.394)],street(L,W))
  add('Kitchen diner',L,z+.06,W,zMax-z-.06,[{side:0,at:D-L,width:1},...hall(z+.06,zMax-z-.06)],yard(L,W));return
 }
 // Upper floors: rooms to the street, a landing or kitchen, then the rear.
 const z1=4.37,z2=7.947,split=W>5.2,M=(L+R)/2,bathL=r-2.72,partitions=[]
 // At street level the front door needs room to swing, so that hall is open.
 const lobby=!level,side=lobby?{side:1,at:.47,width:.9,open:true}:{side:1,at:1.1,width:1}
 const backDoor=Math.min(bathL-.65,R-1.6),bathDoor=r-.95
 if(split){partitions.push([0,z1,0,L,R,[M-.8,M+.8]],[M,2.36,1,-1.96,1.96,[]])}else partitions.push([0,z1,0,L,R,[R-.7]])
 partitions.push([0,z2,0,L,r-.309,[backDoor,bathDoor]],[bathL,9.08,1,-1.08,1.08,[]], lobby?[r-1.673,1.9,1,-.63,.63,[]]:[r-1.673,1.432,1,-1.098,1.098,[0]])
 if(!above)partitions.push([r-1.673,3.45,1,-.92,.92,[]])
 walls(f,partitions)
 const D=z1-.06-.334,types=flat?['Living room','Kitchen diner']:level===1?['Bedroom',"Child's bedroom"]:['Bedroom','Study']
 if(split){
  const w=M-L-.06
  add(flat?'Living room':types[0],L,.334,w,D,[{side:2,at:w-.74,width:1}],street(L,w))
  add(flat?'Bedroom':types[1],M+.06,.334,w,D,[{side:2,at:.74,width:1},side],street(M+.06,w))
 }else add(types[0],L,.334,W,D,[{side:2,at:R-.7-L,width:1},side],street(L,W))
 add(flat?'Kitchen diner':level%2?'Study':'Nursery',L,z1+.06,W,z2-z1-.12,[...hall(z1+.06,z2-z1-.12),...(split?[M-.8,M+.8]:[R-.7]).map(x=>({side:0,at:x-L,width:1})),{side:2,at:backDoor-L,width:1}])
 const w=bathL-.06-L,d=zMax-z2-.06
 if(w>=1.5)add(w>2.6?'Bedroom':'Study',L,z2+.06,w,d,[{side:0,at:backDoor-L,width:1}],yard(L,w))
 add('Bathroom',bathL+.06,z2+.06,r-.309-bathL-.06,d,[{side:0,at:bathDoor-bathL-.06,width:1}],yard(bathL+.06,2.3))
}

function building(spec,report){
 if(spec.style===flats)return tower(spec,colours(spec),report)
 if(civics[spec.style])return civic(spec,colours(spec),report)
 const {style,width:w,floors,seed,scheme,interior,door,title}=spec,original=originals.indexOf(style)
 if(original>=0){
  const type=uses[original],color=lots.find(l=>l.type===type).color
  const rows=renamed(renaming(style,title),()=>draw(f=>bell.building(f,63000+seed,original,w,floors,color,false)))
  // Another inn paints its woodwork another colour.
  if(style===pub&&title&&!/fox/i.test(title)){const to=[0x1d3a5c,0x5c2430,0x25302f,0x174739,0x5a3a22,0x3a2b4a][[...title].reduce((n,c)=>n+c.charCodeAt(0),0)%6],part=(c,k)=>c>>k&255;for(const b of rows){const d=[16,8,0].map(k=>part(b.rgb,k)-part(0x174739,k));if(Math.max(...d)-Math.min(...d)<6&&Math.abs(d[1])<24)b.rgb=[16,8,0].reduce((c,k,i)=>c|clamp(part(to,k)+d[i],0,255)<<k,0)}}
  repaint(rows,{w,type,floors,color,seed},scheme)
  // Bell Street's own leaf stands open, with its street wall towards +Z.
  for(const [i,g] of bellDoors(rows).entries())hingeBell(g,-1,-1,'bell'+i)
  return interior==='Empty'?rows.filter(b=>b.trail[1]!=='interior'):rows
 }
 const type=styles[style].shell??carcass[style],S=styles[style],C=palette(scheme),r=w/2,shopUse=uses.indexOf(type)>=uses.indexOf('Pub')
 const color=0xaa553c,keep=new Set(['floorPlate','shell','stairs','roof','modernRoof',...(interior==='Bell Street'?['interior','mount']:[])])
 let carc=draw(f=>bell.building(f,63000+seed,uses.indexOf(type),w,floors,color,false)).filter(b=>keep.has(b.trail[1])&&!(b.trail[1]==='shell'&&b.mat===6)||b.trail.length===1&&b.level===floors)
 for(const b of carc)if(b.trail[1]==='stairs'&&b.rgb===0xe0d6c1)b.mat=0 // plastered, not boarded
 repaint(carc,{w,type,floors,color,seed},scheme)
 if(style==='Council flats'||style==='Mansion block'||style==='Office block')carc=carc.filter(b=>b.trail.length>1)
 const rows=draw(f=>{
  let y=0
  for(let level=0;level<floors;level++){
   const F=f.owner(0,level).sub(0,y,0),rise=shopUse&&!level?shopRise:storey,h=rise-.18,G={style,w,h,level,levels:floors,C,seed,door}
   const shop=S.shop&&!level?{title,door:door==='Centre'?'Centre':door,kind:style==='Office block'?'Office':brandOf(title)?.room??'Cafe',color:brandOf(title)?.band,lettering:brandOf(title)?.ink,awning:style==='Shop parade'&&seed%2===1}:null
   const holes={front:{},back:{}}
   front(F,{...G,shop},holes.front);const B=F.sub(0,0,depth,2);back(B,G,holes.back)
   const paint=[0xd9d2bf,0xc9d1c8,0xd8cfd0,0xcfd6da][(seed+level)%4]
   if(!holes.front.shop)lining(F,-r+.308,r-.308,h,holes.front.holes,paint);lining(B,-r+.308,r-.308,h,holes.back.holes,paint)
   if(spec.ends)for(const s of [-1,1])if(spec.ends==='Both'||spec.ends===(s<0?'Left':'Right'))flank(F.sub(s*r,0,depth/2,s>0?3:1),depth,h,C,seed+level*3+s,{level,levels:floors,title:S.shop?title:'',mat:S.wallMat??3,head:S.head})
   if(interior==='Furnished')interiors(F,{style,r,level,levels:floors,seed,shop,h},holes,report)
   y+=rise
  }
 })
 // Two drawings each number their loose objects from one.
 for(const b of carc)if(b.item)b.item+=100000
 return [...carc,...rows]
}

export function normal(input){
 if(input.kind==='Handmade')return {kind:'Handmade'} // a master made from chosen blocks
 if(input.kind==='Road')return normalRoad(input)
 const first=input.style??input.room??input.object
 const kind=choice(input.kind,'construction kind',['Building','Facade','Room','Object'])
 if(kind==='Building')choice(first,'building style',buildingStyles)
 if(kind==='Facade')choice(first,'facade style',Object.keys(styles))
 if(kind==='Room')choice(first,'room type',Object.keys(rooms))
 if(kind==='Object')choice(first,'object',Object.keys(objects))
 const s={...defaults(kind,first),...Object.fromEntries(Object.entries(input).filter(([,v])=>v!==undefined))}
 number(s.seed,'Variation',0,9999,true)
 if(kind==='Building'||kind==='Facade'){
  number(s.scheme,'Colour scheme',0,schemes.length-1,true)
  choice(s.door,'door position',['Left','Centre','Right'])
  if(typeof s.title!=='string'||s.title.length>18)throw Error('Shop titles can have 18 characters')
 }
 if(kind==='Building'){
  choice(s.interior,'interior',['Furnished','Bell Street','Empty'])
  if(originals.includes(s.style)&&s.interior==='Furnished')s.interior='Bell Street'
  if(s.style===flats){if(!s.look)s.look=Object.keys(looks)[0];choice(s.look,'front',Object.keys(looks));if(s.interior==='Bell Street')s.interior='Furnished'}else{delete s.look;if(civics[s.style]&&s.interior==='Bell Street')s.interior='Furnished'}
  if(!s.ends||s.ends==='None'||!styles[s.style])delete s.ends;else choice(s.ends,'end walls',ends)
  const m=limits(s.style,s.interior);number(s.width,'Width for this interior',...m.width);number(s.floors,'Floors',...m.floors,true)
  if(!doorways(kind,s.style).includes(s.door))throw Error('This building can have its door here: '+doorways(kind,s.style).join(', ').toLowerCase()+'. Mirror the finished building for a left-hand door')
 }
 if(kind==='Facade'){number(s.width,'Width',4,30);number(s.floors,'Floors',1,12,true);number(s.height,'Storey height',2.6,4.5);number(s.ground,'Ground floor height',styles[s.style].shop?3.5:2.8,5)}
 if(kind==='Room'){number(s.width,'Width',1.5,20);number(s.depth,'Depth',1.5,20);number(s.height,'Height',2.3,5);choice(s.doorSide,'door wall',sides);choice(s.windowSide,'window wall',[...sides,'None'])}
 if(kind==='Object')for(const [k,[a,b]] of Object.entries(objects[s.object].range??{}))number(s[k],k,a,b)
 if(kind==='Object')for(const [k,list] of Object.entries(objects[s.object].choices??{}))choice(s[k],objects[s.object].names?.[k]??k,list.map(v=>v[0]))
 if(kind==='Object'&&objects[s.object].colour&&s.c!==undefined)number(s.c,'Colour',0,0xffffff,true)
 return s
}
const label=t=>t.replace(/([a-z])([A-Z])/g,'$1 $2').replace(/^./,c=>c.toUpperCase())
export function construct(input){
 const spec=normal(input),report=[]
 if(spec.kind==='Handmade')return {spec,blocks:[],rooms:[],doors:{doors:0,moved:0,left:0}}
 let rows
 if(spec.kind==='Building')rows=building(spec,report)
 else if(spec.kind==='Road')rows=draw(f=>road(f,spec))
 else if(spec.kind==='Facade')rows=draw(f=>{
  let y=0
  for(let level=0;level<spec.floors;level++){const h=level?spec.height:spec.ground;front(f.owner(0,level).sub(0,y,0),{style:spec.style,w:spec.width,h:h,level,levels:spec.floors,C:palette(spec.scheme),seed:spec.seed,door:spec.door,shop:styles[spec.style].shop&&!level?{title:spec.title,door:spec.door,awning:spec.seed%2===1}:undefined});y+=h}
 })
 else if(spec.kind==='Room'){
  const w=spec.width,d=spec.depth,h=spec.height,ds=sides.indexOf(spec.doorSide),ws=sides.indexOf(spec.windowSide),len=s=>s%2?d:w
  const doors=[{side:ds,at:Math.min(len(ds)-.6,Math.max(.6,len(ds)*.24)),width:.95}],ww=Math.min(1.5,len(Math.max(0,ws))-.7),windows=ws<0||ww<.6||ws===ds?[]:[{side:ws,at:len(ws)/2,width:ww,sill:spec.room==='Bathroom'?1.25:.8}]
  const plan=arrange({type:spec.room,w,d,h,seed:spec.seed,doors,windows})
  report.push({level:0,type:spec.room,area:+(w*d).toFixed(1),items:plan.placed.length,missing:plan.missing,lacks:plan.lacks,reachable:plan.reachable})
  const C={...palette(9),wall:rooms[spec.room].wall}
  rows=draw(f=>{
   const F=f.sub(-w/2,0,-d/2)
   furnished(F,{type:spec.room,w,d,h,seed:spec.seed},plan)
   if(!spec.shell)return
   f.b(0,-.18,0,w+.64,.18,d+.64,0x97948c)
   for(let side=0;side<4;side++){
    const L=len(side)+(side%2?0:.64),[x,z]=[[0,-d/2-.32],[w/2+.32,0],[0,d/2+.32],[-w/2-.32,0]][side],W=f.sub(x,0,z,[0,3,2,1][side])
    const run=side<2?1:-1,at=v=>run*(v.at-len(side)/2)
    const holes=[...doors.filter(v=>v.side===side).map(v=>({x:at(v),w:v.width,sill:0,h:2.1})),...windows.filter(v=>v.side===side).map(v=>({x:at(v),w:v.width,sill:v.sill,h:Math.min(1.4,h-v.sill-.3),glass:true}))]
    masonry(W,L,h,holes,C,{seed:spec.seed+side})
    for(const v of holes)if(!v.glass)roomDoor(W,v.x,.29,v.w-.03,{way:false,shut:false,face:.018})
    else{sash(W.sub(v.x,v.sill,0),v.w,v.h,{kind:'Box sash',cols:2,rows:1},C,spec.seed+side);head(W.sub(v.x,v.sill+v.h,0),v.w,'Soldier course',C,spec.seed)}
   }
  })
 }else{const {kind,object,...o}=spec;rows=renamed({'BELL STREET':'BUS STOP'},()=>draw(f=>objects[object].draw(f,o)))}
 const many=rows.some(b=>b.level)
 if(spec.interior==='Empty')for(const b of rows)if((b.rgb&0xfffff0)===lightGlass(0))b.rgb=lightGlass(0) // no lamps, no glow
 // Hang the doors last, once everything they must clear is in place.
 const hung=hang(rows);rows=hung.rows
 // A model to look at while editing. It is left out of the game (see encode in mappack.mjs).
 const model=spec.kind==='Object'&&objects[spec.object].model
 const blocks=rows.map(b=>{
  const names=b.trail.filter(t=>t!=='building').slice(0,3).map(label)
  const v={part:(spec.kind==='Building'||many?'Level '+b.level+' / ':'')+(names.join(' / ')||'Structure'),p:b.p,s:b.s,mat:b.mat,color:'#'+b.rgb.toString(16).padStart(6,'0'),level:b.level,floor:b.level}
  if(b.skin)v.skin=b.skin;if(b.taper)v.taper=b.taper;if(b.post)v.post=true;if(b.lamp)v.lamp=true;if(b.item)v.item=b.item;if(b.door)v.door=b.door;if(b.who)v.who=b.who;else if(model)v.model=true
  return v
 })
 return {spec,blocks,rooms:report,doors:hung.report}
}

// Read a plain wall's size, position and outward side, so a detailed front can
// take its place exactly.
export function fitWall(wall,all,style){
 if(!wall.length)throw Error('Select the wall to replace')
 const box=rows=>{const lo=[1e9,1e9,1e9],hi=[-1e9,-1e9,-1e9];for(const b of rows)for(let i=0;i<3;i++){lo[i]=Math.min(lo[i],b.p[i]-b.s[i]/2);hi[i]=Math.max(hi[i],b.p[i]+b.s[i]/2)}return {lo,hi,s:hi.map((v,i)=>v-lo[i]),c:hi.map((v,i)=>(v+lo[i])/2)}}
 const w=box(wall),rest=box(all.length?all:wall),along=w.s[0]>=w.s[2]?0:2,out=2-along
 if(w.s[out]>1.2)throw Error('Select one wall only. This selection is '+w.s[out].toFixed(1)+' m deep')
 if(w.s[along]<4)throw Error('Detailed fronts need a wall at least 4 m wide')
 const plus=w.c[out]>=rest.c[out],height=w.s[1],shop=!!styles[style]?.shop,first=shop?3.57:0
 if(height<(shop?3.5:2.8))throw Error('This wall is too low for a full storey')
 const upper=Math.max(0,height-first),n=Math.round(upper/2.95),spec={width:+w.s[along].toFixed(4)}
 if(shop){const k=upper<2.6?0:Math.max(1,n);spec.floors=1+k;spec.ground=k?first:Math.min(5,height);if(k)spec.height=upper/k}
 else{spec.floors=Math.max(1,n);spec.ground=spec.height=height/spec.floors}
 const p=[...w.c];p[1]=w.lo[1];p[out]=plus?w.hi[out]:w.lo[out]
 return {p,turn:along===0?(plus?0:2):(plus?1:3),spec}
}
