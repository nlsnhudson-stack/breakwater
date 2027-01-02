// What the engine needs to run the rides: where each stands, how it moves, what it is
// made of and where people queue. Taken from the ride objects on the map, so moving a
// ride in Studio moves all of this with it. Written beside the map as map-park.bin.
import fs from 'node:fs'
import path from 'node:path'
import {rideOf,rideNames,pieceName,pieceOf,track,ways_,lane} from './rides.mjs'
import {soilTop} from './lay.mjs'
import {floats} from './parksets.mjs'
const metal=4,turned=([x,y,z],n)=>{for(let i=0;i<(n&3);i++)[x,z]=[z,-x];return [x,y,z]}
const mix=(a,b,t)=>a.map((v,i)=>v+(b[i]-v)*t),len=(a,b)=>Math.hypot(...a.map((v,i)=>v-b[i]))
// A list of records of four-byte fields: f for a number, i for a whole one.
const table=(shape,rows)=>{const n=shape.length,out=Buffer.alloc(rows.length*n*4);rows.forEach((r,j)=>{if(r.length!==n)throw Error('A row of '+r.length+' for '+shape);r.forEach((v,i)=>{if(!Number.isFinite(v))throw Error('Not a number in '+shape);const o=(j*n+i)*4;shape[i]==='f'?out.writeFloatLE(v,o):out.writeUInt32LE(v<0?(v>>>0):v,o)})});return out}
export const nodesOf=map=>map.park?.nodes??[]
export function packPark(map){
 const rides=[],groups=[],shapes=[],seats=[],points=[],rods=[],cells=[],line=[],names=[]
 const still=(S,o,at=[0,0,0])=>{const own=[],to=p=>{const q=turned(p,o.turn??0);return [q[0]+o.x+at[0],q[1]+(o.y??soilTop)+at[1],q[2]+o.z+at[2]]}
  for(const r of S.rods){const a=to(r.a),b=to(r.b);if(r.drawn){rods.push([...a,...b,r.w,r.w,r.c,r.mat??metal,own[r.with][0],1]);own.push(null);continue}
   const n=r.long?1:Math.max(1,Math.round(len(a,b)/1.25)),mine=[];for(let i=0;i<n;i++){const p=mix(a,b,i/n),q=mix(a,b,(i+1)/n);mine.push(cells.length);cells.push([...mix(p,q,.5),r.s??-1]);rods.push([...p,...q,r.w,r.w,r.c,r.mat??metal,cells.length-1,0])}own.push(mine)}}
 const station=map.objects.find(o=>o.master==='Coaster station')
 if(station){for(const o of map.objects)if(o.master===pieceName)still(pieceOf(o.own),o)}
 for(const o of map.objects){if(!rideNames.includes(o.master))continue
  const R=rideOf(o.master,o.own),turn=o.turn??0,first=groups.length,seat=seats.length,cell=cells.length;still(R.still,o)
  for(const g of R.moving.groups){const s=shapes.length;for(const q of g.shapes)shapes.push([...q.a,...q.b,q.w,q.d,q.kind?q.c:q.c,q.mat,q.kind]);const h=g.hull??[[0,0,0],[0,0,0]];groups.push([g.frame,g.arg,g.car,g.needs,s,g.shapes.length,...h[0],...h[1]])}
  for(const s of R.moving.seats)seats.push(s)
  const W=ways_(R),p=points.length,put=([x,z])=>{const q=turned([x,0,z],turn);points.push([q[0]+o.x,(o.y??soilTop),q[2]+o.z])};W.queue.forEach(put);put(W.on);put(W.off);put(W.out)
  rides.push([R.type,turn,o.x,o.y??soilTop,o.z,R.r,R.hub,R.cars,first,groups.length-first,seat,R.moving.seats.length,p,W.queue.length,R.high,R.zf,cell,cells.length-cell,lane.pace]);names.push(R.name)}
 if(station)for(const q of track().pts){const t=station.turn??0,p=turned(q.p,t),u=turned(q.up,t);line.push([p[0]+station.x,p[1]+(station.y??0),p[2]+station.z,...u])}
 const P=map.park??{nodes:[],links:[],spots:[]}
 // The parade: the line it follows, and each float with its shapes and who rides on it.
 const fl=[],fs_=[],fr=[];if(P.parade?.length)for(const {M,riders} of floats){const g=M.groups[0];fl.push([fs_.length,g.shapes.length,...g.hull[0],...g.hull[1],fr.length,riders.length]);for(const q of g.shapes)fs_.push([...q.a,...q.b,q.w,q.d,q.c,q.mat,q.kind]);fr.push(...riders)}
 const list=[table('iifffffiiiiiiiffiif',rides),table('iiiiiiffffff',groups),table('ffffffffiii',shapes),table('fffii',seats),table('fff',points),table('ffffffffiiii',rods),table('ffff',cells),table('ffffff',line),table('ff',P.nodes),table('ii',P.links),table('fffi',P.spots),table('fffi',map.objects.filter(o=>o.master==='Park exit').map(o=>[o.x,o.y??soilTop,o.z,o.turn??0])),table('ff',P.parade??[]),table('iiffffffii',fl),table('ffffffffiii',fs_),table('fffii',fr)]
 const size=[19,12,11,5,3,12,4,6,2,2,4,4,2,10,11,5],head=Buffer.alloc(16+4*list.length);head.write('PARK',0,'latin1');head.writeUInt32LE(3,4);head.writeUInt32LE(list.length,8);head.writeFloatLE(station?track().step:0,12);list.forEach((b,i)=>head.writeUInt32LE(b.length/4/size[i],16+4*i))
 const words=Buffer.alloc(24*names.length);names.forEach((n,i)=>words.write(n.slice(0,23),24*i,'latin1'))
 return Buffer.concat([head,...list,words])
}
export function placePark(dir,map){const f=path.join(dir,'map-park.bin'),b=packPark(map);if(!b.readUInt32LE(16))return fs.rmSync(f,{force:true});if(!fs.existsSync(f)||!fs.readFileSync(f).equals(b))fs.writeFileSync(f,b)}
