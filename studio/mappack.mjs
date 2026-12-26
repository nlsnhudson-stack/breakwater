// Turn a map into the file the engine loads (map.bwworld). Every different
// building, road piece or object is written once. A place is only a number, a
// position and an owner, so the hundredth terrace costs twenty bytes.
import {masterOf,specOf,pieces} from './masters.mjs'
import {turnBlock,swung,doorGroups} from './doors.mjs'
import {normalRoad,furniture,tile} from './roads.mjs'
import * as M from './maps.mjs'
import {layLand,soilTop} from './lay.mjs'
import {baysOf} from './areas.mjs'
import {hash} from './bell-frame.mjs'
import {wayLanes,lit,turnOf} from './ways.mjs'
import {waterOf,waterGrid} from './water.mjs'
import {airTable} from './airfield.mjs'
import {railTable} from './railway.mjs'
import {shipTable} from './ships.mjs'
import {shipData} from './shipdesigns.mjs'
import {coatsOf,roleOf,paletteOf} from './coats.mjs'
import {postTable} from './posts.mjs'
export const packLimits={rows:100000000,buildings:24999,fixtures:424998}
const plain=mat=>mat===0||mat===6||mat===7
const color=b=>b.color!==undefined?parseInt(b.color.slice(1),16):b.rgb

import {changedCarriage} from './trains.mjs'

// One part: blocks about their own origin. The engine turns each copy.
function encode(blocks,kind,name,own){
 const posted=blocks;blocks=blocks.filter(b=>!b.model)
 const rows=blocks.slice(),pairs=[],doors=[],building=kind==='building'
 const at=new Map(blocks.map((b,i)=>[b,i]))
 for(const list of doorGroups(blocks).values()){
  const main=list.reduce((a,b)=>b.s[0]*b.s[1]*b.s[2]>a.s[0]*a.s[1]*a.s[2]?b:a),{h,swing,shut}=main.door,H=[main.p[0]+h[0],main.p[2]+h[1]]
  doors.push({hinge:[H[0],main.p[1],H[1]],swing,first:pairs.length,count:list.length,shut})
  for(const b of list){
   const t=swung({...b,door:{h:[H[0]-b.p[0],H[1]-b.p[2]],swing,shut}}),i=at.get(b),j=rows.push(t)-1
   pairs.push(shut?[i,j]:[j,i])
  }
 }
 const n=rows.length,out=Buffer.alloc(44*n+32*doors.length+8*pairs.length),items=new Map()
 rows.forEach((b,i)=>{
  const o=36*i
  for(let k=0;k<3;k++){
   if(!Number.isFinite(b.p[k])||!(b.s[k]>0))throw Error(name+' has a block with no size')
   out.writeFloatLE(b.p[k],o+4*k);out.writeFloatLE(b.s[k],o+12+4*k)
  }
  const c=color(b),level=b.floor??b.level??0,ground=kind==='ground'
  out.writeUInt32LE((c+((plain(b.mat)?(b.skin??0)*16:0)+(b.lean?8:0))*16777216)>>>0,o+24)
  out.writeUInt32LE(ground?0:100+(building?level:0),o+28)
  out.writeUInt32LE((b.mat|(ground||building?0:1024)|(b.post&&building?256:0)|(b.mat===7&&b.lamp?32768:0)|(b.land?4096:0)|(b.lean?Math.round(b.lean*8192)<<16:0))>>>0,o+32)
  // Ground that is turned or tilted keeps its angles where a roof keeps its shape.
  out.writeUInt32LE((b.pose||b.taper||0)>>>0,36*n+4*i)
  // Loose items: the first block of each is the one the rest follow.
  if(b.item&&!ground){const id=String(b.item);if(!items.has(id))items.set(id,i+1);out.writeInt32LE(items.get(id),40*n+4*i)}
 })
 // Bit 30 marks a block indoors. The engine leaves those out from afar.
 if(building)indoors(rows).forEach((v,i)=>{if(v)out.writeInt32LE(out.readInt32LE(40*n+4*i)|0x40000000,40*n+4*i)})
 // Bits 27 to 29 say which part of the building's coat a block outside wears.
 if(building){const C=paletteOf(name,own);rows.forEach((b,i)=>{const k=out.readInt32LE(40*n+4*i),r=k&0x40000000?0:roleOf(b,C);if(r)out.writeInt32LE(k|r<<27,40*n+4*i)})}
 let o=44*n
 for(const d of doors){;[...d.hinge,d.swing].forEach((v,i)=>out.writeFloatLE(v,o+4*i));[d.first,d.count,+d.shut,1].forEach((v,i)=>out.writeInt32LE(v,o+16+4*i));o+=32}
 for(const [a,b] of pairs){out.writeInt32LE(a,o);out.writeInt32LE(b,o+4);o+=8}
 return {data:out,posts:kind==='ground'?'':postTable(posted,masterOf(name)?.spec?.style??'',building).toString('base64'),rows:n,doors:doors.length,pairs:pairs.length,owners:kind==='ground'?0:1}
}
// What people drive: mostly small cars, and now and then something else.
export const everyday=[0,1,2,3,0,1,0,2,3,5,0,1,17,16,0,3,2,1,4,14,18,0,1,2,5,0,3,24,1,0,2,15]
const grounds={Grass:[0x738755,1],Paving:[0xb5afa4,0],Earth:[0x7a6547,1]}
export const groundKinds=Object.keys(grounds)
export function packMap(map,{cache}={}){
 M.checkMap(map)
 // A vehicle that was removed from Studio leaves its space empty.
 const cars=map.cars.filter(c=>M.modelOf(c.design)!==undefined)
 const parts=[],index=new Map(),places=[]
 const part=(key,make,kind,name,own)=>{if(!index.has(key)){
  const what=cache&&kind!=='ground'?key+(kind==='building'?'|coat 1|':'|')+JSON.stringify(masterOf(name))+(masterOf(name)?.spec?.object==='carriage'?JSON.stringify(changedCarriage(own?.car??masterOf(name).spec.car)??''):''):null;let p=what?cache.get(what):undefined
  if(!p){const blocks=make();if(!blocks.length)throw Error(name+' is empty');p=encode(blocks,kind,name,own);if(what)cache.put(what,p)}
  index.set(key,parts.push({...p,name})-1)}return index.get(key)}
 const known=name=>{if(!masterOf(name))throw Error('There is no master called '+name);return name}
 const blocks=(name,own)=>()=>pieces({master:name,own})
 // The ground, in squares, wherever there is no road.
 const B=M.bounds(map),margin=3,i0=Math.round(B.x0/tile)-margin,i1=Math.round(B.x1/tile)+margin,j0=Math.round(B.z0/tile)-margin,j1=Math.round(B.z1/tile)+margin
 const [soil,mat]=grounds[map.ground]??grounds.Grass
 // As large a sheet as fits, up to eight squares a side. Open country would
 // otherwise take more pieces than the whole town.
 const free=map.ways?.length?layLand(map,{soil,edge:map.clip,pads:map.buildings.filter(b=>b.y===undefined).map(b=>{const f=M.footprint(b),[fx,fz]=[[0,1],[1,0],[0,-1],[-1,0]][b.turn];return {id:b.id,...f,fx:b.x+fx*1.5,fz:b.z+fz*1.5}})}):null
 if(free)for(const c of free.chunks){const id=parts.push({name:'The land',...encode(c.blocks,'ground','The land')})-1;places.push({part:id,p:[c.x,0,c.z],owner:0})}
 const laid=new Set(),open=(i,j)=>i<=i1&&j<=j1&&!map.roads[i+','+j]&&!laid.has(i+','+j),sheet=8
 if(!free)for(let i=i0;i<=i1;i++)for(let j=j0;j<=j1;j++)if(open(i,j)){
  let w=1,d=1;while(d<sheet&&open(i,j+d))d++
  while(w<sheet&&Array.from({length:d},(_,k)=>k).every(k=>open(i+w,j+k)))w++
  for(let a=0;a<w;a++)for(let b=0;b<d;b++)laid.add((i+a)+','+(j+b))
  const id=part('ground|'+w+'|'+d,()=>[{p:[0,-.013,0],s:[w*tile,.3,d*tile],mat,color:'#'+soil.toString(16).padStart(6,'0')}],'ground','The ground');places.push({part:id,p:[(i+(w-1)/2)*tile,0,(j+(d-1)/2)*tile],owner:0})
 }
 let owner=95001;const fixture=(name,own,turn,p)=>{
  if(owner>=95001+packLimits.fixtures)throw Error('This map has too many objects')
  places.push({part:part('f|'+name+JSON.stringify(own??0),blocks(known(name),own),'fixture',name),p,turn,owner:owner++})
 }
 for(const c of M.roadCells(map)){
  known(c.master)
  places.push({part:part('r|'+c.master,blocks(c.master),'ground',c.master),turn:c.turn,p:[c.x,0,c.z],owner:0})
  const m=masterOf(c.master);if(m.spec.kind!=='Road')continue
  for(const f of furniture(normalRoad(m.spec))){
   const [x,,z]=turnBlock({p:[f.x,0,f.z],s:[1,1,1]},c.turn).p
   fixture(f.master,undefined,(f.turn+c.turn)&3,[c.x+x,.14,c.z+z])
  }
 }
 let house=70000;const coats=coatsOf(map)
 for(const b of map.buildings){
  if(house>=70000+packLimits.buildings)throw Error('This map has too many buildings')
  const [fx,fz]=[[0,1],[1,0],[0,-1],[-1,0]][b.turn],back=b.setback??0
  places.push({part:part('b|'+b.master+JSON.stringify(b.own??0),blocks(known(b.master),b.own),'building',b.master,b.own),coat:coats.get(b),turn:b.turn,p:[b.x-fx*back,.18+(b.y??(free?free.net.padOf(b)?.y??0:0)),b.z-fz*back],owner:house++})
 }
 if(free){for(const f of [...free.furniture,...free.things])if(masterOf(f.master))fixture(f.master,f.own,f.turn,[f.x,f.y,f.z])
  for(const l of free.lines){if(owner>=95001+packLimits.fixtures)throw Error('This map has too many objects');places.push({part:parts.push({name:l.name,...encode(l.blocks,'fixture',l.name)})-1,p:[l.x,l.y,l.z],owner:owner++})}}
 const objectsFrom=owner
 for(const o of map.objects)fixture(o.master,o.own,o.turn,[o.x,o.y??(free?standing(free,o.x,o.z):groundAt(map,o.x,o.z)),o.z])
 // Ground first, then every building and object in order of its number: the
 // engine finds the blocks of each by counting.
 places.sort((a,b)=>a.owner-b.owner)
 // Every place to park: at the kerb and on drives, and most bays of a car park.
 cars.push(...(map.spots??[]));if(free)for(const a of map.areas??[])if(a.use==='Car park')baysOf(a.id).forEach((b,i)=>{const h=hash(i*31+Math.round(b.x*7)+Math.round(b.z*13));if(h%100<(a.full??58))cars.push({...b,mid:true,yaw:b.yaw+(h>>8&1?Math.PI:0),design:everyday[(h>>>9)%everyday.length]})})
 // Traffic lights: where each stands, which junction it is for and whose turn
 // it shows. The same road is seen from both faces.
 const lights=free?map.objects.map((o,i)=>({o,i})).filter(v=>v.o.master==='Traffic light').map(({o,i})=>({x:o.x,z:o.z,turn:o.turn,owner:objectsFrom+i})):[]
 const rows=places.reduce((a,p)=>a+parts[p.part].rows,0)
 if(rows>packLimits.rows)throw Error('This map has '+rows.toLocaleString('en-GB')+' blocks. The most it can hold is '+packLimits.rows.toLocaleString('en-GB'))
 const net=free?wayLanes(free.net,lights):M.lanes(map),walks=free?free.walks:M.walks(map),points=net.lanes.reduce((a,l)=>a+l.points.length,0),start=M.starting(map),startY=free?standing(free,start.x,start.z):0,carY=free?cars.map(c=>{const v=free.look(c.x,c.z);return v.top&&v.d<v.top.r.t.band?v.y:standing(free,c.x,c.z)}):null
 // Where the water is, and the ships on it.
 const water=free?.water,W=water?waterGrid(water,free.edge):{x0:0,z0:0,cell:8,w:0,h:0,data:Buffer.alloc(0)},fleet=shipTable(map,water),pad=Buffer.alloc((4-W.data.length%4)%4)
 const wet=Buffer.alloc(36);[W.x0,W.z0,W.cell].forEach((v,i)=>wet.writeFloatLE(v,4*i));[W.w,W.h,W.data.length+pad.length,fleet.ships.length,fleet.routes.length,fleet.points.length].forEach((v,i)=>wet.writeUInt32LE(v,12+4*i))
 const hyp=Math.hypot,spot=new Map(places.map(p=>[p.owner,p.p])),signals=lights.flatMap(l=>{const n=free.net.nodes.filter(n=>n.id!==undefined).sort((a,b)=>hyp(a.x-l.x,a.z-l.z)-hyp(b.x-l.x,b.z-l.z))[0];if(!n||!lit(n,[l]))return [];return [{p:spot.get(l.owner),turn:l.turn&3,owner:l.owner,junction:n.id,group:turnOf(n,l.turn&1,l.turn&1?0:1)}]}),lamps=Buffer.alloc(signals.length?4+28*signals.length:0)
 if(signals.length){lamps.writeUInt32LE(signals.length,0);signals.forEach((s,i)=>{const o=4+28*i;s.p.forEach((v,k)=>lamps.writeFloatLE(v,o+4*k));[s.turn,s.owner,s.junction,s.group].forEach((v,k)=>lamps.writeUInt32LE(v,o+12+4*k))})}
 const railway=railTable(map,free?.net),rails=signals.length?Buffer.concat([railway.length?railway:Buffer.alloc(16),lamps]):railway,flights=airTable(map,(x,z)=>free?standing(free,x,z):0),yard=fleet.drawn.map(k=>shipData(k).data),yards=Buffer.concat(yard.length?[Buffer.from(Uint32Array.of(yard.length).buffer),...yard.flatMap(d=>[Buffer.from(Uint32Array.of(d.length).buffer),d])]:[]),air=yard.length?Buffer.concat([flights.length?flights:Buffer.alloc(32),rails.length?rails:Buffer.alloc(16),...(signals.length?[]:[Buffer.alloc(4)]),yards]):Buffer.concat([flights.length||!rails.length?flights:Buffer.alloc(32),rails]),head=Buffer.alloc(104),spans=bridgeTable(free?.bridges??[])
 ;[0x31575742,yard.length?7:signals.length?6:rails.length?5:map.air?4:3,rows,parts.length,places.length,net.lanes.length,points,cars.length,walks.length,net.junctions,places.reduce((a,p)=>a+parts[p.part].doors,0),places.reduce((a,p)=>a+parts[p.part].pairs,0)].forEach((v,i)=>head.writeUInt32LE(v,4*i))
 ;[start.x,1.69+startY,start.z,start.yaw].forEach((v,i)=>head.writeFloatLE(v,48+4*i));head.writeUInt32LE(map.traffic,64);head.writeUInt32LE(owner,68);head.write(map.name.slice(0,31),72,'latin1')
 const table=(n,size,fill)=>{const b=Buffer.alloc(n*size);for(let i=0;i<n;i++)fill(b,i*size,i);return b}
 const f3=(b,o,v)=>v.forEach((x,i)=>b.writeFloatLE(x,o+4*i))
 let at=104+parts.length*20+places.length*20+net.lanes.length*40+points*12+cars.length*32+walks.length*24+wet.length+W.data.length+pad.length+fleet.ships.length*32+fleet.routes.length*12+fleet.points.length*12+air.length
 const offsets=parts.map(p=>{const o=at;at+=p.data.length;return o});let first=0
 at+=spans.length
 // Who belongs where goes last, found from the end of the file: ten bytes for
 // each person, then where each part's people begin, then a tag.
 const crowd=parts.map(p=>Buffer.from(p.posts??'','base64')),folk=crowd.reduce((a,b)=>a+b.length/10,0),people=Buffer.alloc(Math.ceil(folk*10/4)*4+4*(parts.length+1)+12);{let n=0;const from=people.length-12-4*(parts.length+1);crowd.forEach((b,i)=>{people.writeUInt32LE(n,from+4*i);b.copy(people,n*10);n+=b.length/10});people.writeUInt32LE(n,from+4*parts.length);people.writeUInt32LE(0x54534f50,people.length-12);people.writeUInt32LE(n,people.length-8);people.writeUInt32LE(at,people.length-4)}
 return {data:Buffer.concat([head,
  table(parts.length,20,(b,o,i)=>[parts[i].rows,parts[i].doors,parts[i].pairs,parts[i].owners,offsets[i]].forEach((v,k)=>b.writeUInt32LE(v,o+4*k))),
  table(places.length,20,(b,o,i)=>{const p=places[i];b.writeUInt32LE(p.part,o);f3(b,o+4,p.p);b.writeUInt32LE((p.owner+(p.coat??0)*524288+(p.turn??0)*1073741824)>>>0,o+16)}),
  table(net.lanes.length,40,(b,o,i)=>{const l=net.lanes[i];b.writeUInt32LE(first,o);b.writeUInt32LE(l.points.length,o+4);b.writeFloatLE(l.length,o+8);b.writeFloatLE(l.speed,o+12);b.writeInt32LE(l.junction,o+16);b.writeInt32LE((l.index??0)|(l.major?32:0)|(l.signal?64+128*l.group:0),o+20);b.writeUInt32LE(l.conflicts??0,o+24);for(let k=0;k<3;k++)b.writeInt32LE(l.ids[k]??-1,o+28+4*k);first+=l.points.length}),
  Buffer.concat(net.lanes.map(l=>table(l.points.length,12,(b,o,i)=>f3(b,o,[l.points[i][0],l.points[i][2]??0,l.points[i][1]])))),
  table(cars.length,32,(b,o,i)=>{const c=cars[i],[x,z]=Number.isFinite(c.yaw)?[Math.sin(c.yaw),Math.cos(c.yaw)]:[[0,1],[1,0],[0,-1],[-1,0]][c.turn];const q=c.mid?.6:0 // The engine measures from the kerb on the near side.
   f3(b,o,[c.x+z*q,carY?.[i]??0,c.z-x*q,x,0,z]);b.writeUInt32LE(M.modelOf(c.design),o+24);b.writeUInt32LE(c.color??0xffffffff,o+28)}),
  table(walks.length,24,(b,o,i)=>{const [a,c]=walks[i];f3(b,o,[a[0],.14+(a[2]??0),a[1],c[0],.14+(c[2]??0),c[1]])}),
  wet,W.data,pad,
  table(fleet.ships.length,32,(b,o,i)=>{const s=fleet.ships[i];b.writeUInt32LE(s.vessel,o);b.writeInt32LE(s.route,o+4);f3(b,o+8,[s.offset,s.speed,s.x,s.z,s.dx,s.dz])}),
  table(fleet.routes.length,12,(b,o,i)=>{const r=fleet.routes[i];b.writeUInt32LE(r.first,o);b.writeUInt32LE(r.count,o+4);b.writeFloatLE(r.length,o+8)}),
  table(fleet.points.length,12,(b,o,i)=>f3(b,o,fleet.points[i])),air,
  ...parts.map(p=>p.data),spans,people]),
  report:{rows,...(folk?{posts:places.reduce((a,p)=>a+crowd[p.part].length/10,0)}:{}),different:parts.length,places:places.length,buildings:map.buildings.length,stored:parts.reduce((a,p)=>a+p.rows,0),lanes:net.lanes.length,...(fleet.ships.length?{ships:fleet.ships.length}:{}),...(signals.length?{signals:signals.length}:{}),...(map.air?{planes:(map.air.jets?.length??0)+(map.air.stands?.length??0)}:{})}}
}
// What holds each bridge up, for the engine to bring it down by. Found from the
// front of the table of people: its length in bytes, then a tag.
function bridgeTable(bridges){
 const out=[Buffer.from(Uint32Array.of(bridges.length).buffer)]
 for(const b of bridges){
  const h=Buffer.alloc(16+20*b.line.length+24*b.holds.length);[b.line.length,b.holds.length,b.style].forEach((v,i)=>h.writeUInt32LE(v,4*i));h.writeFloatLE(b.step,12);let o=16
  for(const [x,y,z,half,bank] of b.line){[x,y,z,half].forEach((v,i)=>h.writeFloatLE(v,o+4*i));h.writeUInt32LE(bank,o+16);o+=20}
  for(const s of b.holds){[(s.s-b.from)/b.step,s.long,s.wide,s.y0,s.top].forEach((v,i)=>h.writeFloatLE(v,o+4*i));o+=24}
  out.push(h)}
 const all=Buffer.concat(out);return Buffer.concat([all,Buffer.from(Uint32Array.of(all.length,0x53445242).buffer)])
}
// The height of whatever is underfoot on free roads and open land.
export function standing(free,x,z){
 const v=free.look(x,z),t=v.top?.r.t;if(!t||v.d>t.band)return free.net.ground(x,z,v)+soilTop
 return v.y+(v.d<0?0:t.side==='pavement'?.14:.05)
}
// Pavement, road or grass under an object.
export function groundAt(map,x,z){
 const [i,j]=M.cellAt(x,z),r=map.roads[i+','+j];if(!r)return .137
 const u=Math.abs(x-i*tile),v=Math.abs(z-j*tile),c=M.pieceAt(r)
 return (c.piece==='Straight'||r.links===5||r.links===10)?((r.links===5?v:u)>4.25?.14:0):u>4.25&&v>4.25?.14:0
}
// Which blocks of a building nobody can see from outside, except through glass.
// Air flows in from all round, a quarter of a metre at a time, and stops at
// walls and windows. Whatever it never touches is indoors.
export function indoors(blocks,step=.25){
 const lo=[1e9,1e9,1e9],hi=[-1e9,-1e9,-1e9];for(const b of blocks)for(let k=0;k<3;k++){lo[k]=Math.min(lo[k],b.p[k]-b.s[k]/2);hi[k]=Math.max(hi[k],b.p[k]+b.s[k]/2)}
 const o=lo.map(v=>v-2*step),n=hi.map((v,k)=>Math.ceil((v-o[k])/step)+3),X=n[0],Y=n[1],size=X*Y*n[2]
 if(size>4e7)return blocks.map(()=>false)
 const solid=new Uint8Array(size),at=(x,y,z)=>x+X*(y+Y*z)
 const cells=(b,grow,fn)=>{const r=[0,1,2].map(k=>[Math.max(0,Math.floor((b.p[k]-b.s[k]/2-o[k])/step-grow)),Math.min(n[k]-1,Math.floor((b.p[k]+b.s[k]/2-o[k])/step+grow))]);for(let z=r[2][0];z<=r[2][1];z++)for(let y=r[1][0];y<=r[1][1];y++)for(let x=r[0][0];x<=r[0][1];x++)if(fn(at(x,y,z)))return true;return false}
 // Only what spans most of a cell on two sides holds air back.
 for(const b of blocks)if(b.s.filter(v=>v>=step*.8).length>1)cells(b,0,i=>{solid[i]=1})
 const list=new Int32Array(size);let from=0,to=0;const visit=i=>{if(!solid[i]){solid[i]=2;list[to++]=i}}
 visit(0)
 while(from<to){const i=list[from++],x=i%X,y=((i/X)|0)%Y,z=(i/(X*Y))|0;if(x)visit(i-1);if(x<X-1)visit(i+1);if(y)visit(i-X);if(y<Y-1)visit(i+X);if(z)visit(i-X*Y);if(z<n[2]-1)visit(i+X*Y)}
 return blocks.map(b=>!cells(b,1,i=>solid[i]===2))
}
