// Larger pieces of work on a map, for the map maker and for scripts: rows of
// homes along a road, a garden for a house, stations, bridges, crossings,
// ships and street furniture. Each only adds ordinary parts to the map.
import * as M from './maps.mjs'
import * as Free from './wayedit.mjs'
import {along,typeOf} from './ways.mjs'
import {estate,kinds} from './estates.mjs'
import {housePlot} from './plots.mjs'
import {dressStreets,clearLines} from './dressing.mjs'
import {masterOf} from './masters.mjs'
import {waterOf} from './water.mjs'
import {ships,shipNames,shipTable,shipClashes} from './ships.mjs'
const hyp=Math.hypot,round=v=>+v.toFixed(2)
// Kinds of street. Each mixes several houses, so no road is one house repeated.
export const streets={
 'Thirties suburb':{list:['semi','villa','bungalow','semi','council'],about:'Bay-fronted pairs, villas and bungalows with drives'},
 'New estate':{list:['modern','starter','modern','rows','semi','bungalow'],about:'Modern houses, short terraces and garages'},
 'Victorian streets':{list:['terrace','terrace','villas','town'],about:'Long brick terraces, broken up by tall villas'},
 'Leafy avenue':{list:['villa','villas','villa','modern','town'],about:'Large villas set back behind hedges'},
 'Council estate':{list:['council','rows','semi','rows','starter'],about:'Low flats, plain terraces and pairs'},
 'Village lane':{list:['cottages','bungalow','cottages','villa'],about:'Cottages behind stone walls'},
 'Georgian terrace':{list:['town'],about:'Tall townhouses in rows, with railings'}
}
const roadOf=(map,way)=>{const r=Free.netOf(map).roads.find(r=>r.w.id===way.id);if(!r)throw Error('That road is no longer there');return r}
export function homesAlong(map,way,street='Thirties suburb',{seed=map.next,sides=[-1,1]}={}){
 const r=roadOf(map,way),s=streets[street],n=map.buildings.length;if(!s)throw Error('There is no kind of street called '+street)
 if(typeOf(way).side!=='pavement'&&!['Country lane','Main road'].includes(way.type)||way.closed)throw Error('Homes go on streets, avenues and lanes')
 map.areas??=[];const xs=r.line.map(p=>p.x),zs=r.line.map(p=>p.z),near=[Math.min(...xs)-60,Math.min(...zs)-60,Math.max(...xs)+60,Math.max(...zs)+60]
 const e=estate(map,near);e.homes(r.w,{list:s.list.map(k=>kinds[k]).filter(k=>masterOf(k.m)),sides,seed,plain:true})
 if(map.buildings.length===n)throw Error('There is no room for homes along this road. A garden and a house need about 25 metres')
 return map.buildings.length-n
}
export const gardenOf=(map,b)=>(map.areas??[]).some(a=>a.plot===b.id)||map.objects.some(o=>o.plot===b.id)
export function removeGarden(map,b){map.areas=(map.areas??[]).filter(a=>a.plot!==b.id);map.objects=map.objects.filter(o=>o.plot!==b.id)}
// A garden behind, one in front if the house stands back, and a drive.
export function giveGarden(map,b,{back=12,drive=3.4,edge='Fence',frontEdge='Brick wall'}={}){
 removeGarden(map,b);map.areas??=[];housePlot(map,b,{back,...(drive?{drive:'Right',right:drive,garage:b.x*7+b.z>>1&1}:{}),edge,frontEdge,seed:Math.abs(Math.round(b.x*13+b.z*7))%997})
}
// ---- The railway
export function addStation(map,x,z){
 const o=Free.netOf(map).near(x,z,30).filter(o=>o.r.w.type==='Railway').sort((a,b)=>a.d-b.d)[0];if(!o)throw Error('Click on a railway. Draw one first with the Road tool')
 const r=o.r,w=map.ways.find(w=>w.id===r.w.id),len=88;if(r.length<len+20)throw Error('This railway is too short for a station')
 const end=o.s<len*.8?-1:o.s>r.length-len*.8?1:0,s=end<0?len/2:end>0?r.length-len/2:o.s,p=along(r,s)
 for(let d=-len/2+1;d<len/2;d+=6){const q=along(r,s+d);if(Math.max(Math.abs(q.tx),Math.abs(q.tz))<.996)throw Error('A station needs 90 metres of straight line that runs due north, south, east or west')}
 if((w.stations??[]).some(k=>hyp(k.x-p.x,k.z-p.z)<len+30))throw Error('There is already a station here')
 const n=(w.stations?.length??0)+1,k={name:'Station '+n,x:round(p.x),z:round(p.z),len,...(end?{end:true}:{}),stairs:[{side:1,at:end>0?-30:30,dir:end>0?-1:1},{side:-1,at:end<0?30:-30,dir:end<0?1:-1}]}
 // A line at street level needs only a few steps at the end.
 if(end&&!(p.up>.5)){delete k.stairs;k.front=5}
 ;(w.stations??=[]).push(k);if(w.stations.length>1)w.trains??={cars:4,speed:30};return {way:w,station:k}
}
// ---- Crossings, stops and traffic lights on free roads
const paved=(map,x,z)=>{const o=Free.netOf(map).near(x,z,30).filter(o=>o.d<3&&o.r.t.side==='pavement'&&!o.r.w.closed).sort((a,b)=>a.d-b.d)[0];if(!o)throw Error('Click on a street with a pavement on each side');return o}
export function toggleZebra(map,x,z){
 const o=paved(map,x,z),w=map.ways.find(w=>w.id===o.r.w.id),p=along(o.r,o.s),i=(w.zebra??[]).findIndex(q=>hyp(q.x-p.x,q.z-p.z)<7);if(i>=0){w.zebra.splice(i,1);if(!w.zebra.length)delete w.zebra;return false}
 if(o.r.nodes.some(n=>Math.abs(n.s-o.s)<12))throw Error('That is too close to a junction. Leave 12 metres')
 ;(w.zebra??=[]).push({x:round(p.x),z:round(p.z)});return true
}
const facing=(x,z)=>Math.abs(x)>Math.abs(z)?(x>0?1:3):(z>0?0:2)
export function busStop(map,x,z){
 const o=paved(map,x,z),r=o.r,p=along(r,o.s),side=(x-p.x)*p.tz-(z-p.z)*p.tx>0?1:-1,at=side*(r.t.half+1.5),q={x:round(p.x+p.tz*at),z:round(p.z-p.tx*at)}
 // One stop serves a stretch of street, as it would in a real town.
 const other=map.objects.find(b=>b.master==='Bus stop'&&hyp(b.x-q.x,b.z-q.z)<90&&((b.x-p.x)*p.tz-(b.z-p.z)*p.tx)*side>0);if(other)throw Error('There is a bus stop '+Math.round(hyp(other.x-q.x,other.z-q.z))+' metres away on this side. Leave at least 90')
 if(r.nodes.some(n=>Math.abs(n.s-o.s)<14))throw Error('That is too close to a junction. Leave 14 metres')
 const v={id:'o'+map.next++,master:'Bus stop',...q,turn:facing(-p.tx*side,-p.tz*side)};map.objects.push(v);return v
}
export function trafficLights(map,x,z){
 const n=Free.netOf(map).nodes.filter(n=>!n.plain&&n.ways.length>1).sort((a,b)=>hyp(a.x-x,a.z-z)-hyp(b.x-x,b.z-z))[0];if(!n||hyp(n.x-x,n.z-z)>14)throw Error('Click on a junction')
 const near=map.objects.filter(o=>o.master==='Traffic light'&&hyp(o.x-n.x,o.z-n.z)<24);if(near.length){map.objects=map.objects.filter(o=>!near.includes(o));return 0}
 let hx=0,hz=0;for(const w of n.ways){const p=along(w.r,w.s);if(Math.abs(p.tx)>Math.abs(p.tz))hz=Math.max(hz,w.r.t.half);else hx=Math.max(hx,w.r.t.half)}hx||=hz;hz||=hx
 for(const [sx,sz,turn] of [[-1,1,0],[1,-1,2],[-1,-1,3],[1,1,1]])map.objects.push({id:'o'+map.next++,master:'Traffic light',x:round(n.x+sx*(hx+1.7)),z:round(n.z+sz*(hz+1.7)),turn});return 4
}
// ---- Bridges
export function setBridge(map,id,style,up=5){
 const w=map.ways.find(w=>w.id===id);if(style==='None'){if(w.bridge){delete w.bridge;for(const p of w.pts)if(!map.ways.some(o=>o!==w&&o.pts.some(q=>hyp(q.x-p.x,q.z-p.z)<.8)))delete p.up}return w}
 if(w.bridge||w.pts.some(p=>p.up>1)){w.bridge={...w.bridge,style};return w}
 return Free.addBridge(map,w,{style,up,grade:up>9?.055:.06})
}
export const crossesWater=(map,way)=>{const water=waterOf(map);if(!water)return false;const r=roadOf(map,way);for(let s=0;s<r.length;s+=3){const p=along(r,s),o=water.at(p.x,p.z);if(o&&o.d<0)return true}return false}
// ---- Ships
export function placeShip(map,kind,pts,extra={}){
 const o=pts.length<2&&waterOf(map)?.at(pts[0].x,pts[0].z);if(pts.length<2&&!(o?.d<0))throw Error('A ship has to lie in the water')
 const s=Free.addShip(map,kind,pts.map(p=>({x:round(p.x),z:round(p.z)})),extra);shipTable(map,waterOf(map));return s
}
export function shipTrouble(map){if(!map.ships?.length)return [];try{return shipClashes(shipTable(map,waterOf(map)))}catch(e){return [e.message]}}
export {ships,shipNames}
// ---- Street furniture
const inside=(b,x,z)=>x>=b.x0&&x<=b.x1&&z>=b.z0&&z<=b.z1
// Fresh furniture and parked cars for the streets in a box. What was put out by
// this before goes first; what was placed by hand stays where it is.
export function dress(map,box){
 undress(map,box);const n=map.objects.length;dressStreets(map,box);clearLines(map);return map.objects.length-n
}
export function undress(map,box={x0:-1e5,z0:-1e5,x1:1e5,z1:1e5}){map.objects=map.objects.filter(o=>!o.dress||!inside(box,o.x,o.z));map.spots=(map.spots??[]).filter(s=>!s.dress||!inside(box,s.x,s.z));if(!map.spots.length)delete map.spots}
// ---- A piece of a map, to look at or play without waiting for all of it
export function cut(map,box){
 const has=p=>inside(box,p.x,p.z),near=l=>{let a=1e9,b=1e9,c=-1e9,d=-1e9;for(const p of l){a=Math.min(a,p.x);b=Math.min(b,p.z);c=Math.max(c,p.x);d=Math.max(d,p.z)}return a<box.x1+60&&c>box.x0-60&&b<box.z1+60&&d>box.z0-60}
 const m=structuredClone(Object.fromEntries(Object.entries(map).filter(([k])=>!['buildings','objects','cars','areas','spots'].includes(k))));m.clip=box
 for(const k of ['buildings','objects','cars','spots'])if(map[k])m[k]=map[k].filter(has)
 if(map.areas)m.areas=map.areas.filter(a=>near(a.pts));m.ways=(map.ways??[]).filter(w=>near(w.closed?[{x:w.x-40,z:w.z-40},{x:w.x+40,z:w.z+40}]:w.pts))
 // Trains and planes need the whole of their way.
 delete m.tubes;delete m.air;m.ships=(m.ships??[]).filter(s=>s.pts.every(has));m.ways=m.ways.map(w=>w.trains&&!w.pts.every(has)?{...w,trains:undefined}:w)
 if(!m.start||!has(m.start))m.start={x:(box.x0+box.x1)/2,z:(box.z0+box.z1)/2,yaw:0};return m
}
