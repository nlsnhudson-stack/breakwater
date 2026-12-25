// The coat each building on a map wears: how its brick has aged or been
// painted, the colour of its doors and frames, and its roof. Two buildings from
// one master share every block, so this is a number kept with the place.
//   bits 0-4 walls, 5-7 paint, 8-10 roof. The colours are in native/common.h.
import {hash} from './bell-frame.mjs'
import {specOf} from './masters.mjs'
import {colours} from './construct.mjs'
export const walls=['As built','Faded','Bleached','Dusty','Sooty','Warm red','Orange','Brown','Yellow stock','Grey buff','Plum','Whitewash','Cream paint','Blue paint','Charcoal paint','Pink wash','Sage paint','Pale terracotta','Dark engineering','Green glaze','Oxblood glaze','Ironstone','Pale stone','Blue black','Worn red','Mustard','Green sheet','Blue sheet','Rusty sheet','White sheet','Grey sheet','Sand']
export const paints=['As built','Navy','Bottle green','Burgundy','Black','Cream','Mustard','Teal'],roofs=['As built','Faded slate','Dark slate','Red clay','Brown clay','Mossy','Rusty','Pale']
export const coat=(wall,paint=0,roof=0)=>wall|paint<<5|roof<<8
// The same colours as native/common.h, to judge how two walls will look.
const dye=[[0,0],[0xc9b39c,4],[0xd2c2ae,7],[0x3a3532,4],[0x2e2a29,7],[0xa8442c,7],[0xc0703c,7],[0x6b4634,7],[0xc4a566,9],[0x9b958a,8],[0x6a3a3e,7],[0xece6d8,13],[0xe7d7b0,12],[0xa8bfca,12],[0x454b50,12],[0xd9b3a2,11],[0xa9b89c,11],[0xb5694c,8],[0x5a2c2a,9],[0x4f6b58,10],[0x6a2326,10],[0x8a6b4a,9],[0xc8bda2,10],[0x3b4149,10],[0xb0806a,7],[0xc9a24a,8],[0x5f7f69,10],[0x4f6f8c,10],[0xa2674a,8],[0xdedfda,10],[0x7d868b,10],[0xc8b893,10]]
const worn=(c,w)=>[16,8,0].map(k=>((c>>k&255)*(16-dye[w][1])+(dye[w][0]>>k&255)*dye[w][1])/16)
const old=[0,1,3,5,7,24,17,1,2],any=[0,1,2,3,4,5,6,7,8,9,10,17,18,21,24,25],painted=[11,12,13,15,16,14],grand=[0,1,3,8,9,22,10,24]
const sets=[
 [/Castle|State apartments|Priory|Windmill|terminal|Control tower|Cathedral/,[0],[0],[0]],
 [/Parish church|Town hall|Library|School|College|Hospital|Museum|Theatre/,[0,1,3,9,24,22],[0,1,2,3],[0,1,2,5]],
 [/warehouse|Power station|Brewery/i,[0,1,2,4,5,6,8,8,9,10,11,14,17,18,21,22,22,23,25,12],[0,1,2,3,4,6,7],[0,1,2,4,6,5]],
 [/Industrial|Transit|Retail|Hangar|Barn|Cowshed|Bus depot|shed/,[0,26,27,28,29,30,31,1,3],[0,1,2,3,4,6,7],[0,1,2,6,7,5]],
 [/Thatched|Cottage|Farmhouse|Pier|Bungalow/,[0,11,12,15,16,13,1,22,2],[0,1,2,3,4,5,7],[0,1,4,5]],
 [/tower|Office|offices|flats|car park|Skyscraper/i,[0,1,3,9,31,22,2],[0,1,2,3,4,7],[0,1,2]],
 [/Georgian|Mansion|Grand hotel/,[...grand,...grand,11,12,23,18],[0,1,2,3,4,7],[0,1,2]],
 [/Shop parade|pub|Cinema/i,[...any,...painted,20,19],[0],[0,1,2,3,4]],
 [/./,[...old,...old,8,10,9,...painted],[0,1,2,3,4,5,6,7],[0,0,1,2,5,4]]
]
// Each is given the coat least like those already standing round it.
export function coatsOf(map){
 const cell=40,near=new Map(),out=new Map(),looks=new Map(),look=b=>{const k=b.master+JSON.stringify(b.own??0);if(!looks.has(k)){const s={...specOf(b)};for(const n of ['title','name','ends'])delete s[n];looks.set(k,{all:JSON.stringify(s),scheme:s.scheme,style:s.style??b.master,wall:colours(s).wall??0x808080})}return looks.get(k)}
 for(const b of map.buildings){
  const i=Math.floor(b.x/cell),j=Math.floor(b.z/cell),L=look(b),round=[];for(let a=-2;a<3;a++)for(let c=-2;c<3;c++)round.push(...(near.get((i+a)+','+(j+c))??[]))
  const [,W,P,R]=sets.find(v=>v[0].test(b.master)),h=n=>hash(Math.round(b.x*3)*131+Math.round(b.z*3)*17+n*7919)>>>3;let best,low=1e9
  if(Number.isInteger(b.coat))best=b.coat;else for(let t=0;t<18;t++){
   const c=[W[h(t)%W.length],P[h(t+40)%P.length],R[h(t+80)%R.length]],tone=worn(L.wall,c[0]);let cost=t*.02
   for(const o of round){const d=Math.hypot(o.x-b.x,o.z-b.z);if(d>78||o.style!==L.style)continue;const f=1/(6+d);cost+=f*((o.c[0]===c[0]?1.5:0)+6*Math.max(0,1-Math.hypot(o.tone[0]-tone[0],o.tone[1]-tone[1],o.tone[2]-tone[2])/75)+(o.c[1]===c[1]?1.2:0)+(o.c[2]===c[2]?.6:0)+(o.all===L.all&&o.c[0]===c[0]&&o.c[1]===c[1]?14:0))}
   if(cost<low){low=cost;best=coat(...c)}
  }
  out.set(b,best);const k=i+','+j;if(!near.has(k))near.set(k,[]);near.get(k).push({x:b.x,z:b.z,style:L.style,tone:worn(L.wall,best&31),all:L.all,c:[best&31,best>>5&7,best>>8]})
 }
 return out
}
// What a block is to the coat: 1 wall, 2 painted wood, 3 roof, 4 darker bands.
export function roleOf(b,C){
 if(b.mat===5||b.mat===7||b.mat===8||b.lamp)return 0
 const rgb=(b.color!==undefined?parseInt(b.color.slice(1),16):b.rgb)&0xffffff,like=(c,most)=>{if(c===undefined)return false;const d=[16,8,0].map(k=>(rgb>>k&255)-(c>>k&255));return Math.abs(d[0])<=most&&Math.max(...d)-Math.min(...d)<=2}
 if(b.taper&&b.mat!==3)return like(C.door,34)?2:like(C.stone,20)?0:3
 if(like(C.relief,14)&&b.mat!==6)return 4
 if(b.mat===3||like(C.wall,22)&&b.mat!==6)return 1
 return b.mat!==3&&(like(C.door,38)||b.mat===6&&like(C.joinery,10)&&C.joinery!==0xefe9d8)?2:0
}
export const paletteOf=(master,own)=>{try{return colours(specOf({master,own}))}catch{return {}}}
