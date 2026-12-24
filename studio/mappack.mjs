// Turn a map into the file the engine loads (map.bwworld). Every different
// building, road piece or object is written once. A place is only a number, a
// position and an owner, so the hundredth terrace costs twenty bytes.
import {masterOf,specOf,pieces} from './masters.mjs'
import {turnBlock,swung,doorGroups} from './doors.mjs'
import {normalRoad,furniture,tile} from './roads.mjs'
import * as M from './maps.mjs'
export const packLimits={rows:16000000,buildings:24999,fixtures:74998}
const plain=mat=>mat===0||mat===6||mat===7
const color=b=>b.color!==undefined?parseInt(b.color.slice(1),16):b.rgb

// One part: blocks about their own origin. The engine turns each copy.
function encode(blocks,kind,name){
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
  out.writeUInt32LE((c+(plain(b.mat)?(b.skin??0)*16:0)*16777216)>>>0,o+24)
  out.writeUInt32LE(ground?0:100+(building?level:0),o+28)
  out.writeUInt32LE((b.mat|(ground||building?0:1024)|(b.post&&building?256:0)|(b.mat===7&&b.lamp?32768:0))>>>0,o+32)
  out.writeUInt32LE((b.taper||0)>>>0,36*n+4*i)
  // Loose items: the first block of each is the one the rest follow.
  if(b.item&&!ground){const id=String(b.item);if(!items.has(id))items.set(id,i+1);out.writeInt32LE(items.get(id),40*n+4*i)}
 })
 let o=44*n
 for(const d of doors){;[...d.hinge,d.swing].forEach((v,i)=>out.writeFloatLE(v,o+4*i));[d.first,d.count,+d.shut,1].forEach((v,i)=>out.writeInt32LE(v,o+16+4*i));o+=32}
 for(const [a,b] of pairs){out.writeInt32LE(a,o);out.writeInt32LE(b,o+4);o+=8}
 return {data:out,rows:n,doors:doors.length,pairs:pairs.length,owners:kind==='ground'?0:1}
}
const grounds={Grass:[0x738755,1],Paving:[0xb5afa4,0],Earth:[0x7a6547,1]}
export const groundKinds=Object.keys(grounds)
export function packMap(map){
 M.checkMap(map)
 // A vehicle that was removed from Studio leaves its space empty.
 const cars=map.cars.filter(c=>M.modelOf(c.design)!==undefined)
 const parts=[],index=new Map(),places=[]
 const part=(key,make,kind,name)=>{if(!index.has(key)){const blocks=make();if(!blocks.length)throw Error(name+' is empty');index.set(key,parts.push({name,...encode(blocks,kind,name)})-1)}return index.get(key)}
 const known=name=>{if(!masterOf(name))throw Error('There is no master called '+name);return name}
 const blocks=(name,own)=>()=>pieces({master:name,own})
 // The ground, in squares, wherever there is no road.
 const B=M.bounds(map),margin=3,i0=Math.round(B.x0/tile)-margin,i1=Math.round(B.x1/tile)+margin,j0=Math.round(B.z0/tile)-margin,j1=Math.round(B.z1/tile)+margin
 const [soil,mat]=grounds[map.ground]??grounds.Grass
 for(let i=i0;i<=i1;i++)for(let j=j0;j<=j1;j++)if(!map.roads[i+','+j]){
  const id=part('ground',()=>[{p:[0,-.013,0],s:[tile,.3,tile],mat,color:'#'+soil.toString(16).padStart(6,'0')}],'ground','The ground');places.push({part:id,p:[i*tile,0,j*tile],owner:0})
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
 let house=70000
 for(const b of map.buildings){
  if(house>=70000+packLimits.buildings)throw Error('This map has too many buildings')
  const [fx,fz]=[[0,1],[1,0],[0,-1],[-1,0]][b.turn],back=b.setback??0
  places.push({part:part('b|'+b.master+JSON.stringify(b.own??0),blocks(known(b.master),b.own),'building',b.master),turn:b.turn,p:[b.x-fx*back,.18,b.z-fz*back],owner:house++})
 }
 for(const o of map.objects)fixture(o.master,o.own,o.turn,[o.x,o.y??groundAt(map,o.x,o.z),o.z])
 const rows=places.reduce((a,p)=>a+parts[p.part].rows,0)
 if(rows>packLimits.rows)throw Error('This map has '+rows.toLocaleString('en-GB')+' blocks. The most it can hold is '+packLimits.rows.toLocaleString('en-GB'))
 const net=M.lanes(map),walks=M.walks(map),points=net.lanes.reduce((a,l)=>a+l.points.length,0),start=M.starting(map)
 const head=Buffer.alloc(104)
 ;[0x31575742,1,rows,parts.length,places.length,net.lanes.length,points,cars.length,walks.length,net.junctions,places.reduce((a,p)=>a+parts[p.part].doors,0),places.reduce((a,p)=>a+parts[p.part].pairs,0)].forEach((v,i)=>head.writeUInt32LE(v,4*i))
 ;[start.x,1.69,start.z,start.yaw].forEach((v,i)=>head.writeFloatLE(v,48+4*i));head.writeUInt32LE(map.traffic,64);head.writeUInt32LE(owner,68);head.write(map.name.slice(0,31),72,'latin1')
 const table=(n,size,fill)=>{const b=Buffer.alloc(n*size);for(let i=0;i<n;i++)fill(b,i*size,i);return b}
 const f3=(b,o,v)=>v.forEach((x,i)=>b.writeFloatLE(x,o+4*i))
 let at=104+parts.length*20+places.length*20+net.lanes.length*40+points*12+cars.length*32+walks.length*24
 const offsets=parts.map(p=>{const o=at;at+=p.data.length;return o});let first=0
 return {data:Buffer.concat([head,
  table(parts.length,20,(b,o,i)=>[parts[i].rows,parts[i].doors,parts[i].pairs,parts[i].owners,offsets[i]].forEach((v,k)=>b.writeUInt32LE(v,o+4*k))),
  table(places.length,20,(b,o,i)=>{const p=places[i];b.writeUInt32LE(p.part,o);f3(b,o+4,p.p);b.writeUInt32LE((p.owner+(p.turn??0)*1073741824)>>>0,o+16)}),
  table(net.lanes.length,40,(b,o,i)=>{const l=net.lanes[i];b.writeUInt32LE(first,o);b.writeUInt32LE(l.points.length,o+4);b.writeFloatLE(l.length,o+8);b.writeFloatLE(l.speed,o+12);b.writeInt32LE(l.junction,o+16);b.writeInt32LE(l.index??0,o+20);b.writeUInt32LE(l.conflicts??0,o+24);for(let k=0;k<3;k++)b.writeInt32LE(l.ids[k]??-1,o+28+4*k);first+=l.points.length}),
  Buffer.concat(net.lanes.map(l=>table(l.points.length,12,(b,o,i)=>f3(b,o,[l.points[i][0],0,l.points[i][1]])))),
  table(cars.length,32,(b,o,i)=>{const c=cars[i],[x,z]=[[0,1],[1,0],[0,-1],[-1,0]][c.turn];f3(b,o,[c.x,0,c.z,x,0,z]);b.writeUInt32LE(M.modelOf(c.design),o+24);b.writeUInt32LE(c.color??0xffffffff,o+28)}),
  table(walks.length,24,(b,o,i)=>{const [a,c]=walks[i];f3(b,o,[a[0],.14,a[1],c[0],.14,c[1]])}),
  ...parts.map(p=>p.data)]),
  report:{rows,different:parts.length,places:places.length,buildings:map.buildings.length,stored:parts.reduce((a,p)=>a+p.rows,0),lanes:net.lanes.length}}
}
// Pavement, road or grass under an object.
export function groundAt(map,x,z){
 const [i,j]=M.cellAt(x,z),r=map.roads[i+','+j];if(!r)return .137
 const u=Math.abs(x-i*tile),v=Math.abs(z-j*tile),c=M.pieceAt(r)
 return (c.piece==='Straight'||r.links===5||r.links===10)?((r.links===5?v:u)>4.25?.14:0):u>4.25&&v>4.25?.14:0
}
