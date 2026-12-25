// A map: roads drawn on squares, buildings on the plots beside them, and
// anything else standing where it was put. Everything on it is the name of a
// master with a place, so a whole town is a few kilobytes and a change to one
// master shows everywhere. This file knows nothing of files or the engine.
import {tile,half,lane,kerbAt,walkAt,roadPieces} from './roads.mjs'
import {masterOf,specOf,ownKeys} from './masters.mjs'
import {schemeNames} from './construct.mjs'
import {looks} from './tower.mjs'
import {depth} from './bell-recipes.mjs'
import {depthOf} from './construct.mjs'
import {wayTypes} from './ways.mjs'
import {uses,edgeNames} from './areas.mjs'
import {waterKinds,waterEdges} from './water.mjs'
import {bridgeStyles} from './bridges.mjs'
import {shipNames} from './ships.mjs'
import {checkAir} from './airfield.mjs'
import {checkRails} from './railway.mjs'
export const directions=[[1,0],[0,-1],[-1,0],[0,1]],opposite=d=>(d+2)&3
// The vehicles the engine has, in its order. One design serves every copy.
export const vehicles=['Hatchback','Saloon','Estate','SUV','Pickup','Van','Minibus','Taxi','London bus','Single-deck bus','Coach','Police car','Ambulance','Fire engine','Sports car','Supercar','Classic car','Convertible','Four by four','Lorry','Tractor','Caravan','Motorhome','Ice cream van','Delivery van','Motorbike','Scooter','Bicycle']
// Where the map vehicles start in Studio's list of vehicles, ships and planes.
export const mapVehicle=20,vehiclePaint=['#ffb331','#92304c','#1b775e','#38649b','#c35125','#dcd9c8','#1b849b','#171c24','#c81537','#057b82','#f3e8cb','#f2f6fb','#e4e852','#d92d27','#0a9eaa','#fce234','#5e8f8d','#d94036','#496643','#284692','#419749','#f5efda','#edebe0','#ffdedf','#f69d25','#b82337','#8cced0','#e27a26']
// Vehicles made in Studio. Each has a name and a number that never changes, and
// stands after the built-in ones. The shelf is filled in by whoever has files.
// The engine has room for forty-two; its last six are the carriages of trains.
export const madeLimit=36
let made=[]
export const setMade=list=>{made=list}
export const madeVehicles=()=>made
export const madeOf=design=>typeof design==='string'?made.find(v=>v.name===design):undefined
export const modelOf=design=>typeof design==='string'?(madeOf(design)?vehicles.length+madeOf(design).number:undefined):design
export const baseDesign=design=>typeof design==='string'?madeOf(design)?.base??0:design
export const vehicleName=design=>typeof design==='string'?design:vehicles[design]
// 270 squares each way is a map 9 km across.
export const mapLimits={span:270,buildings:10000,objects:200000,cars:120,traffic:150}
const key=(i,j)=>i+','+j,cell=k=>k.split(',').map(Number)
export const newMap=name=>({name,format:1,kind:'map',roads:{},buildings:[],objects:[],cars:[],traffic:12,ground:'Grass',next:1})
export const cellAt=(x,z)=>[Math.round(x/tile),Math.round(z/tile)]
export const pieceMasters={Straight:'Road straight','Zebra crossing':'Road zebra crossing','Bus stop':'Road bus stop',Bend:'Road bend','T junction':'Road T junction',Crossroads:'Road crossroads','Dead end':'Road dead end'}

// A short street to drive one vehicle on, with things to drive into.
export function testDrive(design){
 const m=newMap('Test drive'),line=[-3,-2,-1,0,1,2,3];drawRoad(m,line.map(i=>[i,0]));drawRoad(m,line.map(i=>[0,i]));m.traffic=8
 fillPlots(m,['Victorian terrace','Shop parade','Georgian townhouse'].filter(masterOf).map(n=>varied(n)),{seed:7,most:14})
 const car=addCar(m,design,-34,4),others=[[1,17,4],[2,34,4],[5,17,-4]];for(const [d,x,z] of others)addCar(m,d,x,z)
 m.start={x:car.x+(car.x<0?-1:1)*2.2,z:car.z+1.9,yaw:.6};return m
}

// ---- Roads ------------------------------------------------------------------
export function drawRoad(map,path){
 const inside=([i,j])=>Math.abs(i)<=mapLimits.span&&Math.abs(j)<=mapLimits.span
 for(const c of path)if(!inside(c))throw Error('That is past the edge of the map')
 for(let n=1;n<path.length;n++){
  const [a,b]=[path[n-1],path[n]],d=directions.findIndex(([x,z])=>a[0]+x===b[0]&&a[1]+z===b[1])
  if(d<0)throw Error('A road goes from square to square')
  for(const [c,s] of [[a,d],[b,opposite(d)]]){const r=map.roads[key(...c)]??={links:0};r.links|=1<<s;if(r.piece&&![5,10].includes(r.links))delete r.piece}
 }
 // Buildings and objects in the way make room.
 const under=new Set(path.map(c=>key(...c)));map.buildings=map.buildings.filter(b=>!cellsUnder(footprint(b)).some(k=>under.has(k)));tidy(map)
 return map
}
export function eraseRoad(map,i,j){
 const r=map.roads[key(i,j)];if(!r)return map
 directions.forEach(([x,z],d)=>{const k=key(i+x,j+z),o=map.roads[k];if(r.links>>d&1&&o){o.links&=~(1<<opposite(d));if(!o.links)delete map.roads[k];else if(o.piece&&![5,10].includes(o.links))delete o.piece}})
 delete map.roads[key(i,j)]
 // Buildings that faced this square go with it.
 map.buildings=map.buildings.filter(b=>{const [fx,fz]=face(b.turn),[i,j]=cellAt(b.x+fx*2,b.z+fz*2);return map.roads[key(i,j)]});tidy(map);return map
}
// Vehicles stay only where there is still a kerb beside them.
function tidy(map){map.cars=map.cars.filter(c=>{const p=kerbNear(map,c.x,c.z,1);return p&&p.turn===c.turn})}
// Which master a square uses. Any road master of the same shape will do.
const roadMaster=(r,piece)=>{const m=r.master&&masterOf(r.master);return m?.spec.kind==='Road'&&m.spec.piece===piece?r.master:pieceMasters[piece]}
// A straight square can be a zebra crossing or a bus stop instead.
export function setPiece(map,i,j,piece){
 const r=map.roads[key(i,j)];if(!r||![5,10].includes(r.links))throw Error('Choose a straight piece of road')
 if(piece==='Straight')delete r.piece;else r.piece=piece
 return map
}
export function pieceAt(r){
 const n=[0,1,2,3].filter(d=>r.links>>d&1)
 const piece=n.length===4?'Crossroads':n.length===3?'T junction':n.length===1?'Dead end':(n[1]-n[0])===2?r.piece??'Straight':'Bend'
 const open=roadPieces[piece].open;for(let turn=0;turn<4;turn++)if(open.length===n.length&&open.every(d=>n.includes((d+turn)&3)))return {piece,turn:(turn+(r.flip&&n.length===2?2:0))&3,master:roadMaster(r,piece)}
 throw Error('Unknown road shape')
}
export const roadCells=map=>Object.entries(map.roads).map(([k,r])=>{const [i,j]=cell(k);return {i,j,x:i*tile,z:j*tile,r,...pieceAt(r)}})

// ---- Plots ------------------------------------------------------------------
// A building's front centre stands at x,z. Turn 0 looks down the plan (+z).
// Width belongs to the master, never to one copy.
const widths=new WeakMap()
export const widthOf=b=>{if(b.own?.width)return b.own.width;const m=masterOf(b.master);if(!m)return 8;if(!widths.has(m))widths.set(m,specOf({master:b.master,spec:m.spec}).width??8);return widths.get(m)}
const face=turn=>[[0,1],[1,0],[0,-1],[-1,0]][turn]
const depths=new WeakMap()
const deepOf=b=>{const m=masterOf(b.master);if(!m)return depth;if(b.own?.width)return depthOf({...m.spec,width:b.own.width});if(!depths.has(m))depths.set(m,depthOf(m.spec));return depths.get(m)}
export const depthOfBuilding=b=>deepOf(b)+.35
export const setback=b=>b.setback??0
export function footprint(b,w=widthOf(b),grow=0){
 const [fx,fz]=face(b.turn),d=deepOf(b)+.35,cx=b.x-fx*(d/2+setback(b)),cz=b.z-fz*(d/2+setback(b)),along=w/2-grow,deep=d/2-grow
 return fx?{x0:cx-deep,x1:cx+deep,z0:cz-along,z1:cz+along}:{x0:cx-along,x1:cx+along,z0:cz-deep,z1:cz+deep}
}
const cellsUnder=b=>{const out=[],e=.05;for(let i=Math.round((b.x0+e)/tile);i<=Math.round((b.x1-e)/tile);i++)for(let j=Math.round((b.z0+e)/tile);j<=Math.round((b.z1-e)/tile);j++)out.push(key(i,j));return out}
const hit=(a,b)=>a.x0<b.x1-.03&&a.x1>b.x0+.03&&a.z0<b.z1-.03&&a.z1>b.z0+.03
// Every stretch of road edge that a building could stand along.
export function frontages(map){
 const edges=new Map()
 for(const c of roadCells(map))for(let d=0;d<4;d++){
  if(c.r.links>>d&1)continue
  const [dx,dz]=directions[d];if(map.roads[key(c.i+dx,c.j+dz)])continue
  // The building beyond looks back at the road.
  const turn=(d+3)&3,line=dx?c.x+dx*half:c.z+dz*half,k=turn+'|'+line,at=dx?c.j:c.i
  if(!edges.has(k))edges.set(k,{turn,line,cells:[]});edges.get(k).cells.push(at)
 }
 const out=[]
 for(const {turn,line,cells} of edges.values()){
  cells.sort((a,b)=>a-b);let from=cells[0],to=from
  const add=()=>out.push({turn,line,a:from*tile-half,b:to*tile+half})
  for(const v of cells.slice(1)){if(v===to+1)to=v;else{add();from=to=v}}
  add()
 }
 return out
}
export const pointOn=(f,s)=>f.turn&1?{x:f.line,z:s}:{x:s,z:f.line}
const blocked=(map,box,skip,index)=>cellsUnder(box).some(k=>map.roads[k])||index.find(box).some(b=>b.id!==skip&&hit(box,footprint(b)))
// Buildings by area, so a full map takes no longer per building than a street.
const bin=4*tile
function indexed(map){
 const bins=new Map(),each=(f,fn)=>{for(let i=Math.floor(f.x0/bin);i<=Math.floor(f.x1/bin);i++)for(let j=Math.floor(f.z0/bin);j<=Math.floor(f.z1/bin);j++)fn(key(i,j))}
 const add=b=>each(footprint(b),k=>{if(!bins.has(k))bins.set(k,[]);bins.get(k).push(b)})
 map.buildings.forEach(add)
 return {add,find(box){const out=new Set();each(box,k=>bins.get(k)?.forEach(b=>out.add(b)));return [...out]}}
}
// Free stretches along one road edge, for a building this far back.
function gaps(map,f,back,skip,index){
 const probe=(s,w)=>footprint({...pointOn(f,s),turn:f.turn,setback:back},w,.02)
 const cuts=[f.a,f.b];for(const b of index.find(probe((f.a+f.b)/2,f.b-f.a)))if(b.id!==skip){const p=footprint(b);cuts.push(...(f.turn&1?[p.z0,p.z1]:[p.x0,p.x1]))}
 const at=[...new Set(cuts.map(v=>+v.toFixed(3)))].filter(v=>v>=f.a-1e-6&&v<=f.b+1e-6).sort((a,b)=>a-b),out=[]
 // Road squares behind or beside also end a plot.
 for(let n=0;n+1<at.length;n++){
  for(let s=at[n];s<at[n+1]-.01;){const e=Math.min(at[n+1],(Math.floor((s+half)/tile+1e-6)+1)*tile-half),free=!blocked(map,probe((s+e)/2,e-s),skip,index),l=out.at(-1)
   if(free){if(l&&Math.abs(l[1]-s)<.02)l[1]=e;else out.push([s,e])}s=e}
 }
 return out
}
// The best place for a building near a point: along the nearest road edge and
// tight against its neighbour when close to one.
export function plotNear(map,b,x,z,range=30){
 const w=widthOf(b),index=indexed(map);let best
 for(const f of frontages(map)){
  const s=f.turn&1?z:x,off=Math.abs((f.turn&1?x:z)-f.line);if(off>=range||s<f.a-range||s>f.b+range)continue
  for(const [a,e] of gaps(map,f,setback(b),b.id,index)){
  if(e-a<w-.01)continue
  let at=Math.min(e-w/2,Math.max(a+w/2,s));const far=Math.hypot(off,s-at)
  if(at-w/2-a<2.5)at=a+w/2;else if(e-at-w/2<2.5)at=e-w/2;else at=Math.round(at*2)/2
  if(far<range&&(!best||far<best.far))best={far,...pointOn(f,+at.toFixed(3)),turn:f.turn}
 }}
 if(best)delete best.far
 return best
}
export function addBuilding(map,b,x,z){
 if(!masterOf(b.master))throw Error('There is no master called '+b.master)
 if(map.buildings.length>=mapLimits.buildings)throw Error('This map is full')
 const at=plotNear(map,b,x,z);if(!at)throw Error('No free plot is wide enough here')
 const v={id:'b'+map.next++,master:b.master,...(b.own?{own:b.own}:{}),...(b.setback?{setback:b.setback}:{}),...at};map.buildings.push(v);return v
}
// Put a building on a place already worked out for it.
export function placeBuilding(map,b,at){
 if(!masterOf(b.master))throw Error('There is no master called '+b.master)
 if(map.buildings.length>=mapLimits.buildings)throw Error('This map is full')
 if(!at)throw Error('There is no room beside a road here')
 const v={id:'b'+map.next++,master:b.master,...(b.own?{own:b.own}:{}),...(b.setback?{setback:b.setback}:{}),...at};map.buildings.push(v);return v
}
export function moveBuilding(map,id,x,z){
 const b=map.buildings.find(b=>b.id===id),at=b&&plotNear(map,b,x,z,80);if(!at)throw Error('No free plot is wide enough here')
 return Object.assign(b,at)
}
// Fill the free plots with a mix. The same seed always gives the same street.
export function fillPlots(map,choices,{seed=1,most=Infinity,only}={}){
 let n=0,r=seed>>>0;const next=k=>{r=(Math.imul(r,1664525)+1013904223)>>>0;return Math.floor(r/4294967296*k)}
 if(!choices.length)throw Error('Choose at least one master')
 const index=indexed(map)
 for(const f of only??frontages(map)){
  let last=''
  for(const [a,e] of gaps(map,f,0,undefined,index)){
   let s=a+.02
   for(;n<most&&map.buildings.length<mapLimits.buildings;){
    const fits=choices.map(c=>({c,w:widthOf(c)})).filter(v=>s+v.w<=e+.01&&!blocked(map,footprint({...pointOn(f,s+v.w/2),turn:f.turn,setback:setback(v.c)},v.w,.02),undefined,index))
    if(!fits.length)break
    // A row of one kind reads as a street. Change now and then.
    const same=fits.filter(v=>v.c.master===last),v=same.length&&next(5)?same[next(same.length)]:fits[next(fits.length)]
    last=v.c.master
    const own=typeof v.c.vary==='function'?v.c.vary(next):v.c.own
    map.buildings.push({id:'b'+map.next++,master:v.c.master,...(own?{own}:{}),...(v.c.setback?{setback:v.c.setback}:{}),...pointOn(f,+(s+v.w/2).toFixed(3)),turn:f.turn});index.add(map.buildings.at(-1));s+=v.w;n++
   }
  }
 }
 return n
}

// A choice for each copy of a master: its colours, and a name if it has a shop.
const signs=['CORNER CAFE','HARDWARE','THE BREAD BIN','NEWSAGENT','BARBER','FLOWERS','LAUNDERETTE','FISH BAR','BOOKS','GREENGROCER']
export function varied(name,setback=0){
 const m=masterOf(name),keys=ownKeys(m.spec)
 return {master:name,...(setback?{setback}:{}),vary:r=>{
  const own={};if(keys.includes('scheme')&&!keys.includes('look'))own.scheme=[0,5,11,16,21,28][r(6)]%schemeNames.length;if(keys.includes('look')){const l=Object.keys(looks);own.look=l[r(l.length)]}
  if(keys.includes('title')&&!keys.includes('look'))own.title=signs[r(signs.length)]
  return Object.keys(own).length?own:undefined
 }}
}
// Beside the nearest kerb of a straight road, facing the way traffic goes.
export function kerbNear(map,x,z,range=9){
 let best
 const [ci,cj]=cellAt(x,z),n=Math.ceil((range+half)/tile)
 for(let i=ci-n;i<=ci+n;i++)for(let j=cj-n;j<=cj+n;j++)for(const s of [-1,1]){
  const r=map.roads[key(i,j)];if(![5,10].includes(r?.links))continue
  const c={x:i*tile,z:j*tile},along=r.links===5,p=along?{x:Math.max(c.x-half+3,Math.min(c.x+half-3,x)),z:c.z+s*kerbAt,turn:s<0?1:3}:{x:c.x+s*kerbAt,z:Math.max(c.z-half+3,Math.min(c.z+half-3,z)),turn:s>0?0:2}
  const far=Math.hypot(p.x-x,p.z-z);if(far<range&&(!best||far<best.far))best={...p,far}
 }
 if(!best)return
 const {far,...p}=best;p.x=+p.x.toFixed(2);p.z=+p.z.toFixed(2);return p
}
export function addCar(map,design,x,z,at){
 if(map.cars.length>=mapLimits.cars)throw Error('This map has enough parked vehicles')
 if(map.cars.filter(c=>c.design===design).length>=8)throw Error('A map can have eight parked vehicles of one design')
 const p=at===undefined?kerbNear(map,x,z):at;if(!p)throw Error('Choose the side of a straight road')
 if(map.cars.some(c=>Math.hypot(c.x-p.x,c.z-p.z)<6.5))throw Error('Another vehicle is parked there')
 const v={id:'c'+map.next++,design,...p};map.cars.push(v);return v
}
export function addObject(map,master,x,z,turn=0){
 if(!masterOf(master))throw Error('There is no master called '+master)
 if(map.objects.length>=mapLimits.objects)throw Error('This map is full')
 const v={id:'o'+map.next++,master,x:+x.toFixed(2),z:+z.toFixed(2),turn};map.objects.push(v);return v
}
// ---- Traffic and people -------------------------------------------------------
// The way through one square, from the side it is entered to the side it is
// left. Vehicles keep left.
function through(x,z,from,to){
 const [ax,az]=directions[from],[bx,bz]=directions[to],out=[]
 if(from===to){
  // Swing wide and round in the turning head.
  const pts=[[8.5,2.1],[5.4,2.6],[2.4,4.1],[-.9,4.5],[-3.7,2.9],[-4.7,0],[-3.7,-2.9],[-.9,-4.5],[2.4,-4.1],[5.4,-2.6],[8.5,-2.1]]
  const at=n=>pts[Math.min(pts.length-1,Math.max(0,n))],mix=(p,q,r,s,t)=>.5*(2*q+(r-p)*t+(2*p-5*q+4*r-s)*t*t+(3*q-p-3*r+s)*t*t*t)
  for(let n=0;n<pts.length-1;n++)for(let t=0;t<1;t+=.125){const [u,v]=[0,1].map(k=>mix(at(n-1)[k],at(n)[k],at(n+1)[k],at(n+2)[k],t));out.push([u,v])}
  out.push(pts.at(-1))
  // Drawn for a road that opens to the right (+x). Turn it round to its side.
  return out.map(([u,v])=>{for(let n=0;n<from;n++)[u,v]=[v,-u];return [x+u,z+v]})
 }
 // Heading in is minus the entry side. Left of a heading (hx,hz) is (hz,-hx).
 const sx=x+ax*half-az*lane,sz=z+az*half+ax*lane,ex=x+bx*half+bz*lane,ez=z+bz*half-bx*lane
 if(opposite(from)===to)return [[sx,sz],[ex,ez]]
 const cx=x+(ax+bx)*half,cz=z+(az+bz)*half,r=Math.hypot(sx-cx,sz-cz);let a=Math.atan2(sz-cz,sx-cx),b=Math.atan2(ez-cz,ex-cx)
 if(b-a>Math.PI)b-=2*Math.PI;if(a-b>Math.PI)b+=2*Math.PI
 for(let n=0;n<=12;n++){const t=a+(b-a)*n/12;out.push([cx+r*Math.cos(t),cz+r*Math.sin(t)])}
 return out
}
const measure=p=>{let l=0;for(let n=1;n<p.length;n++)l+=Math.hypot(p[n][0]-p[n-1][0],p[n][1]-p[n-1][1]);return l}
export function evenly(p,step){
 const length=measure(p),n=Math.max(1,Math.round(length/step)),out=[p[0]];let k=1,done=0
 for(let i=1;i<n;i++){
  const want=length*i/n
  while(k<p.length-1&&done+Math.hypot(p[k][0]-p[k-1][0],p[k][1]-p[k-1][1])<want){done+=Math.hypot(p[k][0]-p[k-1][0],p[k][1]-p[k-1][1]);k++}
  const l=Math.hypot(p[k][0]-p[k-1][0],p[k][1]-p[k-1][1]),t=l?(want-done)/l:0;out.push([p[k-1][0]+(p[k][0]-p[k-1][0])*t,p[k-1][1]+(p[k][1]-p[k-1][1])*t])
 }
 out.push(p.at(-1));return {points:out,length}
}
export function lanes(map){
 const cells=new Map(roadCells(map).map(c=>[key(c.i,c.j),c])),out=[],entry=new Map(),junctions=[]
 const sides=c=>[0,1,2,3].filter(d=>c.r.links>>d&1),crossing=c=>sides(c).length>2
 // One lane for each way through each square. Straight runs are joined up.
 for(const c of cells.values()){
  const s=sides(c),cross=crossing(c),id=cross?junctions.push([])-1:-1
  for(const from of s)for(const to of s){
   if(from===to&&s.length>1)continue
   const straight=opposite(from)===to
   const l={c,from,to,junction:id,straight,path:through(c.x,c.z,from,to),speed:from===to?3.9:straight?(cross?10.5:12):((to-from)&3)===3?5:6.2}
   out.push(l);if(cross){l.index=junctions[id].length;junctions[id].push(l)}
   const k=key(c.i,c.j)+'|'+from;if(!entry.has(k))entry.set(k,[]);entry.get(k).push(l)
  }
 }
 const after=l=>{const [x,z]=directions[l.to];return entry.get(key(l.c.i+x,l.c.j+z)+'|'+opposite(l.to))??[]}
 for(const l of out)l.next=after(l)
 // Join plain straight squares into one long lane.
 const plain=l=>l.junction<0&&l.straight,before=new Map();for(const l of out)for(const n of l.next)if(plain(l)&&plain(n))before.set(n,l)
 const gone=new Set()
 for(const l of out)if(plain(l)&&!before.has(l)){let e=l;while(e.next.length===1&&plain(e.next[0])&&e.next[0]!==l){e=e.next[0];gone.add(e);l.path=[l.path[0],e.path[1]]}l.next=e.next}
 // A lane that only follows itself (a ring with no bends cannot exist).
 const list=out.filter(l=>!gone.has(l)),at=new Map(list.map((l,i)=>[l,i]))
 for(const l of list){Object.assign(l,evenly(l.path,l.straight?4:.9));l.ids=l.next.map(n=>at.get(n)).filter(n=>n!==undefined).slice(0,3)}
 for(const j of junctions)for(const a of j){
  a.conflicts=0
  for(const b of j)if(a!==b){
   // Two ways cross if two vehicles on them would touch.
   const near=a.from===b.from||a.points.some(p=>b.points.some(q=>Math.hypot(p[0]-q[0],p[1]-q[1])<3))
   if(near)a.conflicts|=1<<b.index
  }
  a.conflicts>>>=0
 }
 return {lanes:list,junctions:junctions.length}
}
// Footways, both sides of every straight run, joined across squares.
export function walks(map){
 const runs=new Map()
 for(const c of roadCells(map))for(let d=0;d<4;d++){
  if(c.r.links>>d&1)continue
  const straight=[5,10].includes(c.r.links),[dx,dz]=directions[d]
  if(!straight&&[0,1,2,3].filter(k=>c.r.links>>k&1).length!==3)continue
  const line=dx?c.x+dx*walkAt:c.z+dz*walkAt,k=(dx?'z':'x')+line;if(!runs.has(k))runs.set(k,{dx,line,cells:[]});runs.get(k).cells.push(dx?c.z:c.x)
 }
 const out=[]
 for(const {dx,line,cells} of runs.values()){
  cells.sort((a,b)=>a-b);let from=cells[0],to=from
  const add=()=>{const a=from-half,b=to+half;out.push(dx?[[line,a],[line,b]]:[[a,line],[b,line]])}
  for(const v of cells.slice(1)){if(Math.abs(v-to-tile)<.01)to=v;else{add();from=to=v}}
  add()
 }
 return out
}
export function bounds(map){
 const xs=[],zs=[];for(const w of map.ways??[])for(const p of w.pts){xs.push(p.x-20,p.x+20);zs.push(p.z-20,p.z+20)}
 for(const c of roadCells(map)){xs.push(c.x-half,c.x+half);zs.push(c.z-half,c.z+half)}
 for(const w of map.waters??[])for(const p of w.pts){xs.push(p.x);zs.push(p.z)}
 for(const b of map.buildings){const f=footprint(b);xs.push(f.x0,f.x1);zs.push(f.z0,f.z1)}
 for(const o of map.objects){xs.push(o.x);zs.push(o.z)}
 return xs.length?{x0:Math.min(...xs),x1:Math.max(...xs),z0:Math.min(...zs),z1:Math.max(...zs)}:{x0:-40,x1:40,z0:-40,z1:40}
}
export function checkMap(m){
 const bad=t=>{throw Error('This map cannot be used: '+t)},num=v=>Number.isFinite(v)&&Math.abs(v)<5000
 if(m?.kind!=='map'||m.format!==1)bad('it is not a Studio map')
 if(typeof m.name!=='string'||!m.name)bad('it has no name')
 for(const [k,r] of Object.entries(m.roads)){
  const [i,j]=cell(k);if(!Number.isInteger(i)||!Number.isInteger(j)||!(r.links>0&&r.links<16))bad('a road square is damaged')
  directions.forEach(([x,z],d)=>{if(r.links>>d&1&&!(m.roads[key(i+x,j+z)]?.links>>opposite(d)&1))bad('a road does not join at '+k)})
 }
 const ids=new Set()
 for(const w of m.ways??[]){if(!wayTypes[w.type])bad('there is no road type called '+w.type);if(!Array.isArray(w.pts)||w.pts.length<2||w.pts.some(p=>!num(p.x)||!num(p.z)))bad('a road has a damaged shape');if(ids.has(w.id))bad('two things share a number');ids.add(w.id)}
 for(const a of m.areas??[]){if(!uses[a.use])bad('there is no use of land called '+a.use);if(!Array.isArray(a.pts)||a.pts.length<3||a.pts.some(p=>!num(p.x)||!num(p.z))||a.edge!==undefined&&!edgeNames.includes(a.edge))bad('an area is damaged');if(ids.has(a.id))bad('two things share a number');ids.add(a.id)}
 for(const h of m.hills??[])if(!num(h.x)||!num(h.z)||!(h.rx>1)||!(h.rz>1)||!(Math.abs(h.h)<400))bad('a hill is damaged')
 for(const w of m.waters??[]){if(!waterKinds.includes(w.kind)||!Array.isArray(w.pts)||w.pts.length<(w.kind==='River'?2:3)||w.pts.some(p=>!num(p.x)||!num(p.z)||w.kind==='River'&&!(p.w>=4&&p.w<=600)||p.edge!==undefined&&!waterEdges.includes(p.edge))||w.deep!==undefined&&!(w.deep>=1&&w.deep<=60))bad('a river, dock or sea is damaged');if(ids.has(w.id))bad('two things share a number');ids.add(w.id)}
 for(const w of m.ways??[])if(w.bridge&&!bridgeStyles.includes(w.bridge.style??'Beam'))bad('there is no bridge style called '+w.bridge.style)
 if((m.ships??[]).length>60)bad('there are more than 60 ships')
 for(const s of m.ships??[]){if(!shipNames.includes(s.kind)||!Array.isArray(s.pts)||!s.pts.length||s.pts.some(p=>!num(p.x)||!num(p.z)))bad('a ship is damaged');if(ids.has(s.id))bad('two things share a number');ids.add(s.id)}
 if(m.air)checkAir(m.air)
 checkRails(m)
 for(const c of m.spots??[])if(!num(c.x)||!num(c.z)||!Number.isFinite(c.yaw)||modelOf(c.design)===undefined)bad('a place to park is damaged')
 for(const c of m.cars)if(!(vehicles[c.design]||typeof c.design==='string'&&c.design))bad('a parked vehicle has no design')
 for(const b of [...m.buildings,...m.objects,...m.cars]){if(!num(b.x)||!num(b.z)||![0,1,2,3].includes(b.turn))bad('something has no place');if(ids.has(b.id))bad('two things share a number');ids.add(b.id)}
 if(m.buildings.length>mapLimits.buildings||m.objects.length>mapLimits.objects||m.cars.length>mapLimits.cars)bad('it is too full')
 if(!Number.isInteger(m.traffic)||m.traffic<0||m.traffic>mapLimits.traffic)bad('the traffic must be from 0 to '+mapLimits.traffic)
 return m
}
export const starting=map=>{
 if(map.start)return map.start

 if(map.ways?.length){const [a,b]=map.ways[0].pts,l=Math.hypot(b.x-a.x,b.z-a.z);return {x:(a.x+b.x)/2+(b.z-a.z)/l*5.6,z:(a.z+b.z)/2-(b.x-a.x)/l*5.6,yaw:Math.atan2(b.x-a.x,-(b.z-a.z))}}
 const s=roadCells(map).find(c=>c.r.links===5)??roadCells(map)[0];return s?{x:s.x-4,z:s.z+walkAt-.6,yaw:1.35}:{x:0,z:0,yaw:0}
}
