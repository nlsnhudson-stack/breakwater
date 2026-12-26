// Ships on a map: lying at a quay, or sailing a round trip along the water.
//   ship {id, kind, pts:[{x,z}...], turn?, start?, speed?}
// One point is a mooring, with `turn` its heading in degrees from east. More
// points are the way out. The ship keeps to the right and comes back again.
import {outline} from './ways.mjs'
const hyp=Math.hypot
// The engine's own hulls: `high` is their height above the water. The
// order matters: it is how the engine numbers them.
export const ships={
 'Open launch':{long:9.6,wide:2.9,high:1.8,speed:5},'Motor cruiser':{long:10,wide:3,high:2.1,speed:6},'River clipper':{long:33.4,wide:8.7,high:5.9,speed:8},'Tour boat':{long:29.3,wide:7.5,high:6.6,speed:5},
 'Harbour tug':{long:19,wide:7.1,high:6.8,speed:5},'Freight barge':{long:44,wide:10.6,high:7.2,speed:4},'Cruise liner':{long:142,wide:24.2,high:29.2,speed:6},'Cargo ship':{long:120,wide:20.1,high:20.2,speed:5.5},'Fishing trawler':{long:28,wide:7.5,high:8.6,speed:5},'Ocean liner':{long:142,wide:24.2,high:29.2,speed:7}
}
// Ships drawn in Studio (shipdesigns.mjs). The file says which of them it carries.
Object.assign(ships,{'Grand liner':{long:159,wide:28.8,high:39,speed:6,drawn:true,draft:6.6},'Container ship':{long:147,wide:31.4,high:33.4,speed:5,drawn:true,draft:6.6},'Trawler':{long:26.4,wide:8.1,high:11.2,speed:4,drawn:true,draft:3.2},'Motor boat':{long:10,wide:3.5,high:4.7,speed:6,drawn:true,draft:.8},'River ferry':{long:30.6,wide:8.8,high:6.8,speed:7,drawn:true,draft:1.75},'Red trawler':{long:26.4,wide:8.1,high:11.2,speed:4,drawn:true,draft:3.2},'Teal motor boat':{long:10,wide:3.5,high:4.7,speed:6,drawn:true,draft:.8}})
export const shipNames=Object.keys(ships)
// Ships of your own, made in Studio from one of those drawn above.
export function setOwnShips(list){
 for(const n of shipNames.filter(n=>ships[n].own)){delete ships[n];shipNames.splice(shipNames.indexOf(n),1)}
 for(const {name,base} of list)if(base&&ships[base]?.drawn&&!ships[name]){ships[name]={...ships[base],own:true};shipNames.push(name)}
}
const builtIn=10
export function shipTable(map,water){
 const list=[],routes=[],points=[],drawn=[...new Set((map.ships??[]).map(s=>s.kind).filter(k=>ships[k]?.drawn))],number=k=>ships[k].drawn?builtIn+drawn.indexOf(k):shipNames.indexOf(k)
 if(drawn.length>8)throw Error('A map can have eight kinds of ship drawn in Studio')
 for(const s of map.ships??[]){
  const k=ships[s.kind];if(!water)throw Error('There is no water for the ships')
  if(s.pts.length<2){const a=(s.turn??0)*Math.PI/180;list.push({vessel:number(s.kind),route:-1,offset:0,speed:0,x:s.pts[0].x,z:s.pts[0].z,dx:Math.cos(a),dz:Math.sin(a)});continue}
  // Out on one side of the line, round, and back on the other.
  const mid=outline(s.pts.map(p=>({x:p.x,z:p.z}))),off=s.aside??k.wide*.9+6,lane=(l,o)=>l.map((p,i)=>{const a=l[Math.max(0,i-3)],b=l[Math.min(l.length-1,i+3)],m=hyp(b.x-a.x,b.z-a.z)||1;return [p.x-(b.z-a.z)/m*o,p.z+(b.x-a.x)/m*o]})
  const there=lane(mid,off),back=lane([...mid].reverse(),off),turn=(p,q,h)=>{const c=[(p[0]+q[0])/2,(p[1]+q[1])/2],r=[p[0]-c[0],p[1]-c[1]],out=[],R=hyp(...r);for(let i=1;i<16;i++){const a=Math.PI*i/16;out.push([c[0]+r[0]*Math.cos(a)+h[0]*R*Math.sin(a),c[1]+r[1]*Math.cos(a)+h[1]*R*Math.sin(a)])}return out},way=l=>{const a=l.at(-4),b=l.at(-1),m=hyp(b[0]-a[0],b[1]-a[1])||1;return [(b[0]-a[0])/m,(b[1]-a[1])/m]}
  const raw=[...there,...turn(there.at(-1),back[0],way(there)),...back,...turn(back.at(-1),there[0],way(back))],step=3,out=[raw[0]];let carry=0,length=0
  raw.push(raw[0]);for(let i=1;i<raw.length;i++){const a=raw[i-1],b=raw[i],l=hyp(b[0]-a[0],b[1]-a[1]);let t=step-carry;while(t<=l){out.push([a[0]+(b[0]-a[0])*t/l,a[1]+(b[1]-a[1])*t/l]);t+=step}carry=l-(t-step);length+=l}
  // Smooth, so a long hull does not twitch, and close the loop.
  const n=out.length,soft=out.map((_,i)=>[0,1].map(c=>{let v=0;for(let j=-6;j<=6;j++)v+=out[(i+j+n)%n][c];return v/13}))
  for(const p of soft){const o=water.at(p[0],p[1]);if(!o||o.d>-k.wide*.55)throw Error(`The ${s.kind.toLowerCase()} runs aground at ${Math.round(p[0])}, ${Math.round(p[1])}`)}
  let l=0;const first=points.length;soft.forEach((p,i)=>{points.push([p[0],l,p[1]]);const q=soft[(i+1)%n];l+=hyp(q[0]-p[0],q[1]-p[1])});points.push([soft[0][0],l,soft[0][1]])
  routes.push({first,count:n+1,length:l});list.push({vessel:number(s.kind),route:routes.length-1,offset:(s.start??0)%1*l,speed:s.speed??k.speed,x:soft[0][0],z:soft[0][1],dx:1,dz:0})
 }
 return {ships:list,routes,points,drawn}
}
// Ships that could ever meet: those sharing a course too closely spaced, and
// those whose courses, or moorings, come within reach of one another.
export function shipClashes(table){
 const kind=v=>v<builtIn?shipNames[v]:table.drawn[v-builtIn],size=s=>ships[kind(s.vessel)],out=[],same=new Map()
 const path=s=>{if(s.route<0){const k=size(s),n=Math.ceil(k.long/3),l=[];for(let i=0;i<=n;i++){const d=(i/n-.5)*(k.long-k.wide);l.push([s.x+s.dx*d,s.z+s.dz*d])}return l}const r=table.routes[s.route];return table.points.slice(r.first,r.first+r.count).map(p=>[p[0],p[2]])}
 const names=(a,b,why)=>out.push(`${kind(a.vessel)} and ${kind(b.vessel)} ${why}`),paths=table.ships.map(path)
 const key=i=>{const s=table.ships[i];return s.route<0?'at '+i:s.speed+':'+paths[i].map(p=>p[0].toFixed(1)+','+p[1].toFixed(1)).join(' ')},keys=table.ships.map((_,i)=>key(i))
 for(let i=0;i<table.ships.length;i++)for(let j=i+1;j<table.ships.length;j++){
  const a=table.ships[i],b=table.ships[j],A=size(a),B=size(b)
  if(keys[i]===keys[j]){const L=table.routes[a.route].length,d=Math.abs(a.offset-b.offset)%L;if(Math.min(d,L-d)<(A.long+B.long)/2+12)names(a,b,'sail inside one another');continue}
  const reach=(A.wide+B.wide)/2+1,cells=new Map();for(const p of paths[i])cells.set(Math.floor(p[0]/reach)+','+Math.floor(p[1]/reach),[...cells.get(Math.floor(p[0]/reach)+','+Math.floor(p[1]/reach))??[],p])
  const hit=paths[j].find(p=>{const x=Math.floor(p[0]/reach),z=Math.floor(p[1]/reach);for(let u=-1;u<2;u++)for(let v=-1;v<2;v++)for(const q of cells.get((x+u)+','+(z+v))??[])if(hyp(q[0]-p[0],q[1]-p[1])<reach)return true})
  if(hit)names(a,b,`can run into each other at ${Math.round(hit[0])}, ${Math.round(hit[1])}`)
 }
 return out
}
