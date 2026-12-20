'use strict'
// Build the native movement tape directly from London's authored routes.
// Each positive-duration segment is linear. Repeated vertices are dwells.
const fs=require('node:fs'),path=require('node:path'),crypto=require('node:crypto')
const data=path.resolve(__dirname,'./assets/data')
function load(name){
 const b=fs.readFileSync(path.join(data,name))
 return JSON.parse(b)
}
const {lanes,signals}=load('traffic.json'),residents=load('residents.json'),rails=load('rail.json').routes
const routes=[],points=[],agents=[]
const distance=(a,b)=>Math.hypot(a[0]-b[0],a[1]-b[1],a[2]-b[2])
function route(nodes,speed,closed=true){
 const start=points.length, durations=[]
 if(!closed)nodes=nodes.concat(nodes.slice(1,-1).reverse())
 let elapsed=0,last=nodes[0]
 let x=0,y=0,z=0
 points.push([...last.slice(0,3),0])
 for(let i=0;i<nodes.length;i++){
  const p=nodes[i]
  x+=p[0];y+=p[1];z+=p[2]
  const d=distance(p,last)
  if(d>.0005){elapsed+=d/speed;points.push([...p.slice(0,3),elapsed])}
  durations.push(elapsed)
  if(p[3]>.001){elapsed+=p[3];points.push([...p.slice(0,3),elapsed])}
  last=p
 }
 const d=distance(nodes[0],last)
 if(d>.0005){elapsed+=d/speed;points.push([...nodes[0].slice(0,3),elapsed])}
 if(elapsed<.1){elapsed=10;points.push([...nodes[0].slice(0,3),elapsed])}
 const centre=[x/nodes.length,y/nodes.length,z/nodes.length]
 const range=nodes.reduce((r,p)=>Math.max(r,distance(centre,p)),0)
 const id=routes.length
 routes.push([start,points.length-start,elapsed,range,...centre])
 return {id,elapsed,durations}
}
function mix(n){
 n=Math.imul(n^(n>>>16),0x7feb352d)
 n=Math.imul(n^(n>>>15),0x846ca68b)
 return (n^(n>>>16))>>>0
}
const cars=[0x47688d,0xc3ced1,0xf4eee2,0x902d38,0x283344,0x136c6b,0x7c8793,0xb57b44,0x223d64,0x45434a,0xaec4d3,0x5e394c,0x354d46,0xe4e2de,0xc64735]
function integerHash(key){
 const mask=(1n<<64n)-1n
 let v=BigInt(key)
 v=(~v+(v<<18n))&mask
 v^=v>>31n
 v=(v*21n)&mask
 v^=v>>11n
 v=(v+(v<<6n))&mask
 return Number((v^(v>>22n))&0xffffffffn)
}
const clothes=[0x132235,0x304158,0x662b2e,0x344237,0xb45441,0xd5c3a9,0x24273f,0x9c8452,0x9a355b,0x1d3444,0x41404d,0x967359,0x26566a,0x496668,0x252637,0x213d85]
const calls=load('services.json').bus,roadData=[],lines=[]
let buses=0,mixCounts={}
for(const [k,lane] of lanes.entries()){
 const road=lane.points.map(([x,z,y])=>[x,y,z])
 const n=road.length,m=lane.length/n,start=points.length
 // London's road sampler uses equal steps in metres. Store the curve
 // speed limit in the fourth value of each road point.
 const vectors=road.map((p,i)=>p.map((a,j)=>(road[(i+1)%n][j]-a)/Math.max(.00001,distance(road[(i+1)%n],p))))
 const limits=road.map((p,i)=>{
  const v=vectors[(i+n-1)%n],w=vectors[(i+1)%n]
  const angle=Math.acos(Math.max(-1,Math.min(1,v[0]*w[0]+v[1]*w[1]+v[2]*w[2])))
  return Math.max(2.6,Math.min(lane.speed*1.13,Math.sqrt(11/Math.max(.008,angle))))
 })
 for(let i=n+24;i>=0;i--)limits[i%n]=Math.min(limits[i%n],Math.sqrt(limits[(i+1)%n]**2+6.9*m))
 for(let i=0;i<n;i++)points.push([...road[i],limits[i]])
 routes.push([start,n,lane.length,0,0,0,0])
 const squeeze=(lane.spacing<=45?.47:lane.spacing<=78?.55:.78)*(lane.stops.length>=8?.94:1)
 const count=Math.round(lane.length/Math.max(15.5,lane.spacing*squeeze)),gap=lane.length/count
 const bays=calls.filter(c=>c[0]===k).sort((a,b)=>a[1]-b[1])
 roadData.push([agents.length,count,lines.length,lane.stops.length,bays.length,lane.speed])
 lines.push(...lane.stops,...bays.map(c=>[c[1],0,0]))
 for(let i=0;i<count;i++){
  const key=k*10007+i,seed=integerHash(key),p=seed%100
  const kind=seed%53===0?9:p<11&&lane.speed<=13&&lane.spacing<70?1:p<22?3:p<36&&lane.speed<20?2:p<41?7:p<62?8:[0,10,11][seed%3]
  if(kind===1)buses++
  mixCounts[kind]=(mixCounts[kind]??0)+1
  const rgb=kind===1?0xd8222b:kind===2?0x191f27:kind===9?0xebeff0:kind===3?0xdbe0e2:cars[(seed>>>9)%cars.length]
  agents.push([k,kind,rgb,seed,(i+.5+Math.sin(key*3.21)*.143)*gap])
 }
}
const roadCount=agents.length
for(const line of rails){
 const stops=new Set(line.stops.map(q=>q.point))
 const offset=line.loop?0:line.stops[0].point
 const nodes=line.points.map(([x,z],i)=>[x,line.y,z,stops.has(i)?9:0]).slice(offset,line.loop?undefined:line.stops.at(-1).point+1)
 const r=route(nodes,line.speed,line.loop)
 for(const j of line.spawns){
  const stop=line.stops[j]
  agents.push([r.id,line.y<0?5:6,line.colour,mix(j+agents.length),r.durations[stop.point-offset]+1.2])
 }
}
const fleet=agents.length
for(const [type,seed,speed,phase,path] of residents){
 const closed=path[0][0]===path.at(-1)[0]&&path[0][2]===path.at(-1)[2]
 const r=route(path,Math.max(.2,speed),closed)
 agents.push([r.id,4,clothes[mix(seed)%clothes.length],seed>>>0,phase*r.elapsed])
}
const b=Buffer.alloc(44+24*roadData.length+12*lines.length+32*signals.length+routes.length*28+points.length*16+agents.length*20)
let at=0
function u(v){b.writeUInt32LE(v>>>0,at);at+=4}
function f(v){if(!Number.isFinite(v))throw Error('Invalid route data');b.writeFloatLE(v,at);at+=4}
for(const v of [0x31414e4c,2,routes.length,points.length,agents.length,roadCount,fleet,buses])u(v)
for(const [first,n,period,range,x,y,z] of routes){u(first);u(n);f(period);f(range);f(x);f(y);f(z)}
for(const [x,y,z,t] of points){f(x);f(y);f(z);f(t)}
for(const [route,kind,rgb,seed,phase] of agents){u(route);u(kind);u(rgb);u(seed);f(phase)}
u(roadData.length);u(lines.length);u(signals.length)
for(const [start,n,id,num,calls,speed] of roadData){u(start);u(n);u(id);u(num);u(calls);f(speed)}
for(const [s,id,phase] of lines){f(s);u(id);u(phase)}
for(const [x,z,y,yaw,id,phase,side,back=0] of signals){f(x);f(y);f(z);f(yaw);u(id);u(phase);f(side);f(back)}
console.log({mixCounts,calls:calls.length,signals:signals.length})
if(at!==b.length)throw Error('Size mismatch')
fs.mkdirSync(path.join(__dirname,'run'),{recursive:true})
fs.writeFileSync(path.join(__dirname,'run','actors.bin'),b)
console.log({routes:routes.length,vertices:points.length,carsAndBuses:roadCount,buses,rail:fleet-roadCount,residents:residents.length,bytes:b.length,sha256:crypto.createHash('sha256').update(b).digest('hex')})
