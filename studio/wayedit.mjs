// Changing the free roads and hills of a map: what the map maker's tools do.
// No files, no page and no engine, so all of it can be tested on its own.
import {waterOf} from './water.mjs'
import {network,along,wayTypes,typeOf,outline} from './ways.mjs'
import {widthOf,setback,footprint,mapLimits} from './maps.mjs'
import {isRail,trackAt,railTop} from './railway.mjs'
import {uses,inside,edgeDistance,size as areaSize} from './areas.mjs'
const hyp=Math.hypot,near=(p,x,z,d=.8)=>hyp(p.x-x,p.z-z)<d,tidy=v=>+v.toFixed(2)
export const wayNames=Object.keys(wayTypes)
// Worked out again only when a road or a hill has changed.
let was='',net
export function netOf(map){const k=JSON.stringify([map.ways??[],map.hills??[],map.waters??[]]);if(k!==was||!net){net=network(map);was=k}return net}
export const freeRoads=map=>!!map.ways?.length

// Where a new point would join: a point that is there, else a place on a road.
export function snap(map,x,z,range=6,skip){
 let best
 for(const w of map.ways??[])if(w!==skip)for(const p of w.pts){const d=hyp(p.x-x,p.z-z);if(d<range&&(!best||d<best.d))best={d,x:p.x,z:p.z,up:p.up,way:w.id}}
 if(best)return best
 for(const o of netOf(map).near(x,z).sort((a,b)=>a.dist-b.dist))if(o.r.w.id!==skip?.id&&o.dist<Math.max(range,o.r.t.half)){
  const p=along(o.r,o.s);return {x:tidy(p.x),z:tidy(p.z),up:tidy(p.up)||undefined,way:o.r.w.id,s:o.s}}
}
// Put a point into a road where another meets it, without moving the road.
function meet(map,j){
 if(j?.s===undefined)return
 const r=netOf(map).roads.find(r=>r.w.id===j.way),w=map.ways.find(w=>w.id===j.way);let i=r.at.findIndex(s=>s>j.s);if(i<0)i=r.at.length-1
 // A roundabout keeps its points in order round the ring by itself.
 w.pts.splice(i,0,{x:j.x,z:j.z,...(j.up?{up:j.up}:{})})
}
export function addWay(map,type,pts,extra={}){
 if(!wayTypes[type])throw Error('There is no road type called '+type)
 const line=[];for(const p of pts){const l=line.at(-1);if(!l||hyp(p.x-l.x,p.z-l.z)>1)line.push(p)}
 if(line.length<2)throw Error('A road needs two points')
 map.ways??=[];const joins=line.map(p=>snap(map,p.x,p.z,6)),at=line.map((p,i)=>joins[i]?{x:joins[i].x,z:joins[i].z,...(joins[i].up?{up:joins[i].up}:{})}:{x:tidy(p.x),z:tidy(p.z),...(p.up?{up:p.up}:{})})
 for(let i=0;i<at.length;i++)if(joins[i]?.s!==undefined){const w=map.ways.find(w=>w.id===joins[i].way);if(!w.pts.some(p=>near(p,at[i].x,at[i].z)))meet(map,snap(map,at[i].x,at[i].z,.1)??joins[i])}
 const w={id:'w'+map.next++,type,...extra,pts:at};map.ways.push(w);return w
}
export function addRoundabout(map,x,z,radius=16){
 map.ways??=[];const j=snap(map,x,z,8),c=j?{x:j.x,z:j.z}:{x:tidy(x),z:tidy(z)}
 if(!(radius>=11&&radius<=60))throw Error('A roundabout is from 11 to 60 metres across the middle')
 // Every road that ran through here now stops at the ring.
 const cuts=[],roads=netOf(map).roads.filter(r=>r.w.type!=='Roundabout'&&r.line.some((p,i)=>i&&crosses(r.line[i-1],p,c,radius)||hyp(p.x-c.x,p.z-c.z)<radius))
 for(const r of roads){
  const w=map.ways.find(w=>w.id===r.w.id),inside=s=>{const p=along(r,s);return hyp(p.x-c.x,p.z-c.z)<radius},edges=[];let was=inside(0)
  for(let s=.25;s<=r.length;s+=.25){const now=inside(s);if(now!==was){const p=along(r,s),d=hyp(p.x-c.x,p.z-c.z);edges.push({s,out:was,x:tidy(c.x+(p.x-c.x)*radius/d),z:tidy(c.z+(p.z-c.z)*radius/d)})}was=now}
  const old=w.pts.map((p,i)=>({p,s:r.at[i]})),pieces=[];let from=inside(0)?null:[]
  const events=[...old.map(o=>({...o,k:1})),...edges.map(e=>({s:e.s,e,k:0}))].sort((a,b)=>a.s-b.s)
  for(const v of events){if(v.k){if(from&&hyp(v.p.x-c.x,v.p.z-c.z)>=radius)from.push(v.p)}else{const p={x:v.e.x,z:v.e.z};cuts.push(p);if(v.e.out)from=[p];else{from?.push(p);if(from)pieces.push(from);from=null}}}
  if(from)pieces.push(from)
  const good=pieces.filter(p=>p.length>1&&hyp(p[0].x-p.at(-1).x,p[0].z-p.at(-1).z)>3);map.ways.splice(map.ways.indexOf(w),1,...good.map((pts,i)=>({...w,id:i?'w'+map.next++:w.id,pts})))
 }
 const pts=cuts.map(p=>({x:p.x,z:p.z}));for(let k=0;k<8&&pts.length<4;k++){const a=k*Math.PI/4+.2,p={x:tidy(c.x+radius*Math.cos(a)),z:tidy(c.z+radius*Math.sin(a))};if(pts.every(q=>hyp(p.x-q.x,p.z-q.z)>radius*.8))pts.push(p)}
 const w={id:'w'+map.next++,type:'Roundabout',closed:true,x:c.x,z:c.z,pts};map.ways.push(w);return w
}
const crosses=(a,b,c,r)=>(hyp(a.x-c.x,a.z-c.z)<r)!==(hyp(b.x-c.x,b.z-c.z)<r)
// Everything that meets at a point moves together.
export function movePoint(map,from,to){
 const j=snap(map,to.x,to.z,4,undefined),onto=j&&j.s===undefined&&!near(j,from.x,from.z)?j:to;let n=0
 for(const w of map.ways)for(const p of w.pts)if(near(p,from.x,from.z)){p.x=tidy(onto.x);p.z=tidy(onto.z);n++}
 return n
}
export const removeWay=(map,id)=>{map.ways=map.ways.filter(w=>w.id!==id)}
export function removePoint(map,id,i){const w=map.ways.find(w=>w.id===id);if(w.pts.length<=(w.closed?3:2))removeWay(map,id);else w.pts.splice(i,1)}
export function wayAt(map,x,z){return netOf(map).near(x,z).filter(o=>o.d<.3).sort((a,b)=>b.y-a.y||a.d-b.d)[0]?.r.w}
export function addHill(map,x,z,r=80,h=8){(map.hills??=[]);const v={id:'h'+map.next++,x:tidy(x),z:tidy(z),rx:Math.max(20,tidy(r)),rz:Math.max(20,tidy(r)),h};map.hills.push(v);return v}
export const hillAt=(map,x,z)=>(map.hills??[]).filter(h=>{const c=Math.cos(h.turn??0),s=Math.sin(h.turn??0);return hyp(((x-h.x)*c+(z-h.z)*s)/h.rx,((z-h.z)*c-(x-h.x)*s)/h.rz)<1}).sort((a,b)=>a.rx*a.rz-b.rx*b.rz)[0]

// ---- Beside a free road --------------------------------------------------------
const faces=[[0,1],[1,0],[0,-1],[-1,0]]
// A plot on the side of the road nearest a point. The front looks at the road
// and stands just behind the pavement along the whole of its width.
export function plotBeside(map,b,x,z,range=40){
 const net=netOf(map),o=net.near(x,z,range+16).filter(o=>o.r.t.lanes.length&&!o.r.w.closed&&!o.r.t.median).sort((a,b)=>a.d-b.d)[0];if(!o||o.d>range)return
 const side=o.off>=0?1:-1,nx=o.tz*side,nz=-o.tx*side // away from the road
 const turn=faces.reduce((m,f,i)=>-(f[0]*nx+f[1]*nz)>-(faces[m][0]*nx+faces[m][1]*nz)?i:m,0),[fx,fz]=faces[turn],w=widthOf(b),e=along(o.r,o.s)
 let px=e.x+nx*(o.r.t.half+o.r.t.band),pz=e.z+nz*(o.r.t.half+o.r.t.band)
 // Along the street, tight against a neighbour when close to one.
 const wide=turn&1?'z':'x',deep=turn&1?'x':'z',sign=turn&1?fx:fz,at={x:px,z:pz};at[wide]=wide==='x'?x:z
 const rows=map.buildings.filter(v=>v.id!==b.id&&v.turn===turn&&Math.abs(v[deep]-at[deep])<14).map(v=>({v,w:widthOf(v)}))
 let bestGap=3;for(const {v,w:vw} of rows)for(const s of [-1,1]){const p=v[wide]+s*(vw+w)/2,g=Math.abs(p-at[wide]);if(g<bestGap&&!rows.some(q=>Math.abs(q.v[wide]-p)<(q.w+w)/2-.05)){bestGap=g;at.snap=p}}
 if(at.snap!==undefined)at[wide]=at.snap;delete at.snap
 // Step back until no part of the front stands on the pavement.
 const front=d=>{for(let k=-4;k<=4;k++){const q={...at};q[deep]=at[deep]-sign*d;q[wide]+=k*w/8;const v=net.look(q.x,q.z);if(v.top&&v.d<v.top.r.t.band-.02)return false}return true}
 at[deep]=e[deep]+(turn&1?nx:nz)*(o.r.t.half);let d=0;while(d<24&&!front(d))d+=.1;if(d>=24)return
 at[deep]-=sign*d;const p={x:+at.x.toFixed(3),z:+at.z.toFixed(3),turn}
 // Line up with a neighbour that is almost level with it.
 for(const {v,w:vw} of rows)if(Math.abs(v[deep]-p[deep])<.35&&Math.abs(Math.abs(v[wide]-p[wide])-(vw+w)/2)<.1&&front(Math.abs(v[deep]-at[deep])))p[deep]=v[deep]
 return clearOf(map,{...b,...p},net)?p:undefined
}
// Nothing may stand on a road, on its pavement or in another building.
export function clearOf(map,b,net=netOf(map)){
 const f=footprint(b,widthOf(b),.05),nx=Math.max(2,Math.ceil((f.x1-f.x0)/2)),nz=Math.max(2,Math.ceil((f.z1-f.z0)/2))
 for(let i=0;i<=nx;i++)for(let j=0;j<=nz;j++){if(i&&j&&i<nx&&j<nz)continue;const v=net.look(f.x0+(f.x1-f.x0)*i/nx,f.z0+(f.z1-f.z0)*j/nz);if(v.top&&v.d<v.top.r.t.band-.1)return false}
 return !map.buildings.some(o=>{if(o.id===b.id||Math.abs(o.x-b.x)>90||Math.abs(o.z-b.z)>90)return false;const g=footprint(o);return f.x0<g.x1&&f.x1>g.x0&&f.z0<g.z1&&f.z1>g.z0})
}
// Beside the nearest kerb, facing the way traffic goes on that side.
export function kerbBeside(map,x,z,range=9){
 const o=netOf(map).near(x,z).filter(o=>o.r.t.lanes.length&&!o.r.t.oneway&&!o.r.t.median).sort((a,b)=>Math.abs(a.d)-Math.abs(b.d))[0];if(!o||Math.abs(o.d)>range)return
 if(o.r.nodes.some(n=>!n.n.plain&&Math.abs(n.s-o.s)<15)||o.s<6||o.s>o.r.length-6)return
 const side=o.off>=0?1:-1,p=along(o.r,o.s,side*o.r.t.half),hx=p.tx*side,hz=p.tz*side
 return {x:tidy(p.x),z:tidy(p.z),turn:Math.abs(hx)>Math.abs(hz)?(hx>0?1:3):(hz>0?2:0),yaw:+Math.atan2(hx,hz).toFixed(4)}
}

// On the nearest track of a railway. An object only turns by quarters, so the
// track has to run nearly straight along or across the map under the whole of it.
export function trackBeside(map,x,z,back=false,range=9){
 const o=netOf(map).near(x,z).filter(o=>isRail(o.r)).sort((a,b)=>a.dist-b.dist)[0];if(!o||o.dist>range)return
 const off=o.off>=0?trackAt:-trackAt,half=8.7,s=Math.max(half,Math.min(o.r.length-half,o.s)),p=along(o.r,s,off),flat=Math.abs(p.tx)>Math.abs(p.tz)
 const at=flat?{x:tidy(p.x),z:tidy(p.z),turn:0}:{x:tidy(p.x),z:tidy(p.z),turn:1}
 for(const k of [-half,-half/2,half/2,half]){const q=along(o.r,s+k,off);if(Math.abs(flat?q.z-p.z:q.x-p.x)>.12||Math.abs(q.y-p.y)>.12)throw Error('The track bends or slopes here. A carriage can only stand where it is level and runs straight along or across the map')}
 return {...at,turn:at.turn+(back?2:0),y:tidy(p.y+railTop),way:o.r.w.id}
}

// ---- Land with no purpose --------------------------------------------------------
// Inside a town every part has a job: a road, a building and its garden, or an
// area with a use. This finds the pieces that have none.
export function spareLand(map,area,step=4){
 const net=netOf(map),spare=[],uses=map.areas??[];let all=0
 const plots=map.buildings.map(b=>{const f=footprint(b),back=b.garden??9;return {x0:f.x0-1.5-(b.turn===1?back:0),x1:f.x1+1.5+(b.turn===3?back:0),z0:f.z0-1.5-(b.turn===0?back:0),z1:f.z1+1.5+(b.turn===2?back:0)}})
 for(let x=area.x0+step/2;x<area.x1;x+=step)for(let z=area.z0+step/2;z<area.z1;z+=step){
  all++;const v=net.look(x,z);if(v.top&&v.d<v.top.r.t.band+1.5)continue
  if(plots.some(p=>x>p.x0&&x<p.x1&&z>p.z0&&z<p.z1)||uses.some(a=>inArea(a,x,z)))continue
  spare.push([x,z])
 }
 return {spare,step,share:all?spare.length/all:0}
}
export const inArea=(a,x,z)=>inside(a.pts,x,z)
export function addArea(map,use,pts,extra={}){
 if(!uses[use])throw Error('There is no use of land called '+use)
 const line=[];for(const p of pts){const q={x:tidy(p.x),z:tidy(p.z)},l=line.at(-1);if(!l||hyp(q.x-l.x,q.z-l.z)>.5)line.push(q)}
 if(line.length<3||areaSize({pts:line})<2)throw Error('An area needs three corners and some room inside')
 const a={id:'a'+map.next++,use,...extra,pts:line};(map.areas??=[]).push(a);return a
}
// The top one at a place, and a corner that others share or a point to use.
export const areaAt=(map,x,z)=>(map.areas??[]).findLast(a=>inside(a.pts,x,z))
export function cornerNear(map,x,z,range=5,skip){let best;for(const a of map.areas??[])if(a!==skip)for(const p of a.pts){const d=hyp(p.x-x,p.z-z);if(d<range&&(!best||d<best.d))best={d,x:p.x,z:p.z}}return best&&{x:best.x,z:best.z}}
// Corners at one place move together, so neighbours keep a shared edge.
export function moveCorner(map,from,to){let n=0;for(const a of map.areas??[])for(const p of a.pts)if(near(p,from.x,from.z,.3)){p.x=tidy(to.x);p.z=tidy(to.z);n++}return n}
export {uses,edgeDistance,areaSize}
export {typeOf,mapLimits,wayTypes,along,outline}

// ---- Whole junctions, made of the same roads as everything else -------------------
// Where a road meets a ring, on the side facing a point.
export function ringPoint(ring,x,z){const p=ring.pts[0],r=hyp(p.x-ring.x,p.z-ring.z),d=hyp(x-ring.x,z-ring.z);return {x:tidy(ring.x+(x-ring.x)*r/d),z:tidy(ring.z+(z-ring.z)*r/d),...(p.up?{up:p.up}:{})}}
// A road from one place to another. An end can be a ring, and joins its edge.
export function link(map,type,pts,extra){
 const ways=pts.map(p=>typeof p==='string'?map.ways.find(w=>w.id===p):p?.pts?p:null),at=pts.map((p,i)=>ways[i]?null:p)
 const line=at.map((p,i)=>{if(p)return p;const q=at[i?i-1:1]??ways[i?i-1:1];return ringPoint(ways[i],q.x,q.z)})
 ways.forEach((w,i)=>{if(w&&!w.pts.some(p=>near(p,line[i].x,line[i].z)))w.pts.push({...line[i]})})
 const w={id:'w'+map.next++,type,...extra,pts:line};map.ways.push(w);return w
}
// A motorway junction: a bridge over the top between two roundabouts, and four
// slip roads. Gives back the roundabout on each side for roads to join.
export function interchange(map,motorway,x,z,{gap=118,run=250,radius=24,bridge='Main road',name}={}){
 const r=netOf(map).roads.find(r=>r.w.id===motorway.id),o=netOf(map).near(x,z,60).find(o=>o.r===r);if(!o)throw Error('That is not beside the motorway')
 const c=along(r,o.s),lx=c.tz,lz=-c.tx,side=(s,off)=>{const p=along(r,Math.max(4,Math.min(r.length-4,o.s+s)),off);return {x:tidy(p.x),z:tidy(p.z)}}
 const ring=k=>{const w={id:'w'+map.next++,type:'Roundabout',closed:true,x:tidy(c.x+lx*gap*k),z:tidy(c.z+lz*gap*k),pts:[],...(name?{name}:{})};w.pts=[ [1,0],[-1,0] ].map(([a,b])=>({x:tidy(w.x+lx*radius*a+c.tx*radius*b),z:tidy(w.z+lz*radius*a+c.tz*radius*b)}));map.ways.push(w);return w}
 const left=ring(1),right=ring(-1),up=6.6,point=k=>({x:tidy(c.x+lx*k),z:tidy(c.z+lz*k),up})
 link(map,bridge,[left,point(38),point(0),point(-38),right])
 const edge=typeOf(motorway).half-2.6
 for(const [w,k] of [[left,1],[right,-1]]){
  // Traffic on this side runs the way k points along the road.
  const mid=(a,off)=>side(a*k,off*k),ringAt=a=>ringPoint(w,...(p=>[p.x,p.z])({x:w.x+c.tx*a*k*30-lx*k*9,z:w.z+c.tz*a*k*30-lz*k*9}))
  link(map,'Slip road',[mid(-run,edge),mid(-run*.62,edge+9),mid(-run*.3,gap*.62),ringAt(-1)].map(p=>p));link(map,'Slip road',[ringAt(1),mid(run*.3,gap*.62),mid(run*.62,edge+9),mid(run,edge)])
  for(const a of [-1,1]){const p=ringAt(a);if(!w.pts.some(q=>near(q,p.x,p.z)))w.pts.push(p)}
 }
 return {left,right}
}
// Carry a road over the water it crosses. `up` is how high the deck stands
// above the land on each side, `grade` how steep the way up is.
export function addBridge(map,way,{style='Stone',up=5,grade=.055,at,...look}={}){
 const water=waterOf(map),r=network({...map,waters:[],ways:map.ways}).roads.find(r=>r.w.id===way.id);let from=null,best=null
 for(let s=0;s<=r.length;s+=1){const p=along(r,s),o=water?.at(p.x,p.z),wet=o&&o.d<1
  if(wet&&from===null)from=s;if((!wet||s+1>r.length)&&from!==null){const m=along(r,(from+s)/2),d=at?hyp(m.x-at.x,m.z-at.z):-(s-from);if(!best||d<best.d)best={d,a:from,b:s};from=null}}
 if(!best)throw Error('That road does not cross any water')
 const run=up/grade,a=best.a-3,b=best.b+3,knots=way.pts.map((p,i)=>({p,s:r.at[i]})),stop=(s,v)=>{const near=knots.find(k=>Math.abs(k.s-s)<6);if(near){near.p.up=v||undefined;if(!v)delete near.p.up;return}const c=along(r,Math.max(0,Math.min(r.length,s)));knots.push({p:{x:tidy(c.x),z:tidy(c.z),...(v?{up:v}:{})},s})}
 if(a-run<0||b+run>r.length)throw Error('There is not enough road on one side to climb to this bridge: '+Math.round(a)+' m and '+Math.round(r.length-b)+' m, and it needs '+Math.round(run)+' m')
 // Points already on the way up take their share of the height.
 for(const k of knots){const up1=k.s>a&&k.s<b?1:k.s<=a?1-(a-k.s)/run:1-(k.s-b)/run;if(up1>0)k.p.up=tidy(up*Math.min(1,up1))}
 for(const [s,v] of [[a-run,0],[a,up],[b,up],[b+run,0]])stop(s,v)
 way.pts=knots.sort((x,y)=>x.s-y.s).map(k=>k.p);way.bridge={style,...look};return way
}
export function addWater(map,kind,pts,extra){const w={id:'r'+map.next++,kind,...extra,pts};(map.waters??=[]).push(w);return w}
export function addShip(map,kind,pts,extra){const s={id:'s'+map.next++,kind,...extra,pts};(map.ships??=[]).push(s);return s}
// Join every road to the ones it runs into or crosses, by giving both a point
// at the same spot. Roads that pass over or under each other are left alone.
export function joinUp(map){
 const roads=network(map).roads.filter(r=>!r.t.oneway&&!r.w.closed&&r.w.type!=='Motorway'&&r.w.type!=='Railway'),bins=new Map(),adds=new Map(),size=40;let made=0
 const pieces=roads.map(r=>{const n=Math.max(1,Math.ceil(r.length/4)),l=[];let a={...along(r,0),s:0};for(let i=1;i<=n;i++){const s=r.length*i/n,b={...along(r,s),s};l.push({r,a,b});a=b}return l}).flat()
 for(const g of pieces)for(const k of new Set([[g.a.x,g.a.z],[g.b.x,g.b.z]].map(([x,z])=>Math.floor(x/size)+','+Math.floor(z/size)))){if(!bins.has(k))bins.set(k,[]);bins.get(k).push(g)}
 const add=(r,s,x,z)=>{const own=r.w.pts.findIndex((p,i)=>Math.abs(r.at[i]-s)<2.2);if(own>=0){const p=r.w.pts[own];return {x:p.x,z:p.z,had:true}}const l=adds.get(r)??[];adds.set(r,l);const was=l.find(v=>Math.abs(v.s-s)<2.2);if(was)return was;const v={s,x:tidy(x),z:tidy(z),up:along(r,s).up};l.push(v);return v}
 const share=(p,sp,q,sq,x,z)=>{const a=add(p,sp,x,z);if(a.had){const b=add(q,sq,a.x,a.z);if(!b.had){b.x=a.x;b.z=a.z}else if(hyp(b.x-a.x,b.z-a.z)>.01){const i=q.w.pts.findIndex(v=>v.x===b.x&&v.z===b.z);if(i>=0&&hyp(b.x-a.x,b.z-a.z)<3){q.w.pts[i].x=a.x;q.w.pts[i].z=a.z}}}else{const b=add(q,sq,a.x,a.z);if(b.had){a.x=b.x;a.z=b.z}else{b.x=a.x;b.z=a.z}}made++}
 const seen=new Set()
 for(const g of pieces)for(const k of new Set([[g.a.x,g.a.z],[g.b.x,g.b.z]].map(([x,z])=>Math.floor(x/size)+','+Math.floor(z/size))))for(const o of bins.get(k)){
  if(o.r.n<=g.r.n)continue
  const ax=g.b.x-g.a.x,az=g.b.z-g.a.z,bx=o.b.x-o.a.x,bz=o.b.z-o.a.z,D=ax*bz-az*bx;if(Math.abs(D)<1e-6)continue
  const cx=o.a.x-g.a.x,cz=o.a.z-g.a.z,t=(cx*bz-cz*bx)/D,u=(cx*az-cz*ax)/D,m=1.2/hyp(ax,az),n=1.2/hyp(bx,bz);if(t<-m||t>1+m||u<-n||u>1+n)continue
  const sp=g.a.s+(g.b.s-g.a.s)*Math.min(1,Math.max(0,t)),sq=o.a.s+(o.b.s-o.a.s)*Math.min(1,Math.max(0,u)),p=along(g.r,sp),q=along(o.r,sq);if(Math.abs(p.y-q.y)>2.5)continue
  const id=g.r.n+'/'+o.r.n+'/'+Math.round(p.x/6)+'/'+Math.round(p.z/6);if(seen.has(id))continue;for(const i of [-1,0,1])for(const j of [-1,0,1])seen.add(g.r.n+'/'+o.r.n+'/'+(Math.round(p.x/6)+i)+'/'+(Math.round(p.z/6)+j))
  share(g.r,sp,o.r,sq,g.a.x+ax*t,g.a.z+az*t)
 }
 for(const [r,l] of adds)r.w.pts=[...r.w.pts.map((p,i)=>({p,s:r.at[i]})),...l.map(v=>({p:{x:v.x,z:v.z,...(v.up>.01?{up:tidy(v.up)}:{})},s:v.s}))].sort((a,b)=>a.s-b.s).map(v=>v.p)
 return made
}
