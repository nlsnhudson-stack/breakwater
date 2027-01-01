// An airport on a map: one runway lying west to east, the jets that use it and
// the planes left standing for anyone to take.
//   map.air = {x, z, half, taxi, jets:[{model, stand:{x,z}, side, wide, high, start}], stands:[{model,x,z,turn}]}
// `passing` lists the flights that never land: {model, x, z, wide, deep, high, laps, start, back}, an oval
// of that size round its middle, flown `laps` times a day. Without a list the usual six are flown.
// `x`,`z` is the middle of the runway and `half` half its length. `taxi` is how
// far south the taxiway lies. A jet lands, taxis to its own stand, waits there,
// taxis back round and takes off again. `side` is the way it turns after
// take-off: -1 north, 1 south.
// The five aircraft of planes.mjs keep the numbers of the old fleet. A map that
// still names one of the three that are gone gets the nearest of these instead.
export const planes=[,'Private jet','Airbus A320',,,'F-35 Lightning','Concorde','Airbus A380']
const instead=[1,1,2,7,2,5,6,7],sizes={1:[20.4,21.2],2:[35.8,37.6],5:[10.7,15.7],6:[25.6,61.7],7:[79.5,72.8]} // span, length, before planes.mjs makes them larger
export const planeSize=instead.map(i=>sizes[i].map(x=>x*1.18)),inService=i=>instead[i]
const hyp=Math.hypot,ground=275,line=24 // seconds: when a jet reaches the taxiway, and from the hold to the roll
export const dayOf=air=>({hold:ground+(air.turnround??215),period:ground+(air.turnround??215)+line})
// The way a jet goes on the ground, from leaving the runway to waiting for it
// again: a line with rounded corners, a point every metre.
export function taxiRoute(air,jet){
 const z=air.taxi,s={x:jet.stand.x-air.x,z:jet.stand.z-air.z},pts=[[510,z],[s.x+125,z],[s.x+48,s.z],[s.x-48,s.z],[s.x-125,z],[-510,z]],out=[]
 const add=(x,y)=>{const l=out.at(-1);if(!l){out.push([x,y]);return}const d=hyp(x-l[0],y-l[1]),n=Math.ceil(d);for(let i=1;i<=n;i++)out.push([l[0]+(x-l[0])*i/n,l[1]+(y-l[1])*i/n])}
 add(...pts[0]);for(let i=1;i<pts.length-1;i++){const [a,b,c]=[pts[i-1],pts[i],pts[i+1]],l=hyp(b[0]-a[0],b[1]-a[1]),m=hyp(c[0]-b[0],c[1]-b[1]),r=Math.min(34,l*.45,m*.45),p=[b[0]+(a[0]-b[0])*r/l,b[1]+(a[1]-b[1])*r/l],q=[b[0]+(c[0]-b[0])*r/m,b[1]+(c[1]-b[1])*r/m]
  for(let k=0;k<=10;k++){const t=k/10,u=1-t;add(u*u*p[0]+2*u*t*b[0]+t*t*q[0],u*u*p[1]+2*u*t*b[1]+t*t*q[1])}}
 add(...pts.at(-1));return out
}
export function flightKeys(air,jet){
 const {hold,period}=dayOf(air),k=[],put=(t,x,y,z,a=0,b=0,c=0)=>k.push([t,air.x+x,y,air.z+z,a,b,c]),z=air.taxi,W=jet.wide??1,up=jet.high??0,s=jet.side??-1,f=z/72
 // The roll, the climb, a trip round and the approach.
 put(0,-501,0,0,3);put(19,114,0,0,61);put(24,449,26,0,73,10);put(47,2480,339,0,103,13);put(69,4000,529+up,s*1545*W,0,6,s*107*W);put(90,3110,546+up,s*3540*W,-89,0,s*68*W);put(119,-125,547+up,s*4297*W,-127,-1,s*3*W);put(146,-3210,474+up*.7,s*3954*W,-100,-3,-s*50*W)
 put(168,-4700,370,s*2065*W,-8,-5,-s*109*W);put(193,-3620,214,0,87,-5);put(230,-606,13,0,72,-4);put(234,-327,0,0,66);put(256,480,0,0,7);put(260,508,0,0,7);put(266,535,0,26*f,0,0,7);put(269,535,0,47*f,0,0,7);put(ground,510,0,z,-7)
 // To the stand and away from it.
 const route=taxiRoute(air,jet),at=[0];for(let i=1;i<route.length;i++)at.push(at[i-1]+hyp(route[i][0]-route[i-1][0],route[i][1]-route[i-1][1]))
 const all=at.at(-1),half=(()=>{let b=0;route.forEach((p,i)=>{if(hyp(p[0]-(jet.stand.x-air.x),p[1]-(jet.stand.z-air.z))<hyp(route[b][0]-(jet.stand.x-air.x),route[b][1]-(jet.stand.z-air.z)))b=i});return at[b]})()
 const top=11,grip=.55,leg=(l,v0,v1)=>{const out=[];let s=0,v=v0,t=0;const dt=.05;while(s<l-.02&&t<400){const brake=Math.sqrt(Math.max(0,v1*v1+2*grip*(l-s)));v=Math.min(top,v+grip*dt,Math.max(brake,.12));s=Math.min(l,s+v*dt);t+=dt;out.push([t,s,v])}return out}
 const a=leg(half,7,0),b=leg(all-half,.05,7),wait=hold-ground-a.at(-1)[0]-b.at(-1)[0];if(wait<8)throw Error('The jets have no time to stop at the terminal')
 const place=(t,d,v)=>{let i=1;while(i<at.length-1&&at[i]<d)i++;const u=Math.min(1,Math.max(0,(d-at[i-1])/(at[i]-at[i-1]))),p=route[Math.max(0,i-3)],q=route[Math.min(route.length-1,i+2)],l=hyp(q[0]-p[0],q[1]-p[1]);put(t,route[i-1][0]+(route[i][0]-route[i-1][0])*u,0,route[i-1][1]+(route[i][1]-route[i-1][1])*u,(q[0]-p[0])/l*v,0,(q[1]-p[1])/l*v)}
 const from=(list,t0,s0)=>{let last=0;list.forEach(([t,d,v],i)=>{if(t-last<2.2&&i<list.length-1)return;if(i<list.length-1&&list.at(-1)[0]-t<1)return;last=t;place(t0+t,s0+d,v)})}
 from(a,ground,0);k.at(-1).splice(4,3,0,0,0);const stop=k.at(-1);k.push([stop[0]+wait,...stop.slice(1)]);from(b,ground+a.at(-1)[0]+wait,half)
 const end=k.at(-1);end[0]=hold;end.splice(1,6,air.x-510,0,air.z+z,-7,0,0)
 put(hold+6,-535,0,47*f,0,0,-7);put(hold+9,-535,0,26*f,0,0,-7);put(hold+15,-509,0,0,1);put(hold+19,-506,0,0,.1);put(period,-501,0,0,3)
 return k
}
// Two low over the country east of the circuit, four high above everything.
const usual=[{model:2,x:3600,z:300,wide:2300,deep:3100,high:330,laps:4,start:0},{model:1,x:3600,z:300,wide:1500,deep:2200,high:450,laps:5,start:90,back:1},{model:7,x:600,z:0,wide:4300,deep:3600,high:790,laps:3,start:40},
 {model:2,x:0,z:600,wide:3600,deep:4300,high:870,laps:3,start:160,back:1},{model:6,x:300,z:0,wide:5000,deep:4200,high:960,laps:5,start:220},{model:1,x:-600,z:-300,wide:3000,deep:3300,high:1050,laps:3,start:300,back:1}]
export const passingOf=air=>air.passing??(air.jets?.length?usual:[])
export function passingKeys(air,p){
 const {period}=dayOf(air),n=p.laps*16,w=(p.back?-1:1)*2*Math.PI*p.laps/period
 return Array.from({length:n+1},(_,i)=>{const t=period*i/n,a=w*t;return [t,p.x+p.wide*Math.cos(a),p.high,p.z+p.deep*Math.sin(a),-p.wide*w*Math.sin(a),0,p.deep*w*Math.cos(a)]})
}
// Where a jet is at a moment of its day, near enough to check for trouble.
export function whereIs(keys,t){let i=1;while(i<keys.length-1&&keys[i][0]<t)i++;const a=keys[i-1],b=keys[i],u=Math.min(1,Math.max(0,(t-a[0])/(b[0]-a[0]||1)));return [1,2,3].map(c=>a[c]+(b[c]-a[c])*u)}
// How near a jet passes to a plane left standing: nose to tail and wing tip to wing tip of both.
function clearOf(p,q,model,s){
 const [w,l]=planeSize[model],h=hyp(q[0]-p[0],q[2]-p[2]);if(h<.01)return 99;const f=[(q[0]-p[0])/h,(q[2]-p[2])/h],[W,L]=planeSize[s.model],a=(s.turn??0)*Math.PI/2,g=[Math.sin(a),Math.cos(a)];let best=99
 for(let i=-4;i<=4;i++)for(const [x,z] of [[p[0]+f[0]*l*i/8,p[2]+f[1]*l*i/8],[p[0]-f[1]*w*i/8,p[2]+f[0]*w*i/8]]){const u=x-s.x,v=z-s.z,along=Math.abs(u*g[0]+v*g[1]),across=Math.abs(u*g[1]-v*g[0])
  best=Math.min(best,hyp(Math.max(0,along-L/2),across),hyp(along,Math.max(0,across-W/2)))}
 return best-l*.06
}
// Jets that would touch each other, a standing plane or be on the runway together.
export function airTrouble(air){
 // A plane fills no circle: between its nose and its wing tips there is room.
 const reach=m=>Math.max(...planeSize[m])*.425,{period}=dayOf(air),jets=air.jets.map(j=>({j,k:flightKeys(air,j),r:reach(j.model)})),bad=[]
 const at=(v,t)=>whereIs(v.k,((t+(v.j.start??0))%period+period)%period)
 for(let t=0;t<period;t+=.5){const p=jets.map(v=>at(v,t))
  for(let a=0;a<jets.length;a++){
   for(let b=a+1;b<jets.length;b++){const d=hyp(p[a][0]-p[b][0],(p[a][1]-p[b][1])*1.5,p[a][2]-p[b][2]),need=jets[a].r+jets[b].r;if(d<need+3)bad.push(['meet',a,b,t,+(d-need).toFixed(1)]);const on=q=>q[1]<60&&Math.abs(q[2]-air.z)<air.taxi*.6&&Math.abs(q[0]-air.x)<900;if(on(p[a])&&on(p[b]))bad.push(['runway',a,b,t])}
   if(p[a][1]<5)(air.stands??[]).forEach((s,i)=>{if(hyp(p[a][0]-s.x,p[a][2]-s.z)>(reach(s.model)+jets[a].r)*1.2+4)return;const d=clearOf(p[a],at(jets[a],t+.5),jets[a].j.model,s);if(d<3)bad.push(['parked',a,i,t,+d.toFixed(1)])})}}
 return bad
}
export function checkAir(air){
 const bad=t=>{throw Error('The airport cannot be used: '+t)},num=v=>Number.isFinite(v)&&Math.abs(v)<5000
 if(!num(air.x)||!num(air.z)||!(air.half>=560&&air.half<2500)||!(air.taxi>=60&&air.taxi<200))bad('its runway is damaged')
 if((air.jets??[]).length>4)bad('it has more than four jets flying');if(passingOf(air).length>6)bad('it has more than six flights passing over');for(const p of passingOf(air))if(!planes[inService(p.model)]||![p.x,p.z].every(num)||!(p.wide>=600&&p.wide<8000)||!(p.deep>=600&&p.deep<8000)||!(p.high>=200&&p.high<1200)||!(Number.isInteger(p.laps)&&p.laps>0&&p.laps<9))bad('a flight passing over has no line');if((air.stands??[]).length>12)bad('it has more than twelve planes standing')
 for(const j of air.jets??[])if(!planes[inService(j.model)]||!num(j.stand?.x)||!num(j.stand?.z)||Math.abs(j.stand.x-air.x)>380)bad('a jet has no stand it can reach')
 for(const s of air.stands??[])if(!planes[inService(s.model)]||!num(s.x)||!num(s.z)||![0,1,2,3].includes(s.turn??0))bad('a plane has no place')
 return air
}
// The table the engine reads. `height` gives the ground under a plane.
export function airTable(map,height=()=>0){
 const air=map.air;if(!air)return Buffer.alloc(0);checkAir(air)
 const own=air.jets??[],over=passingOf(air),jets=[...own,...over],stands=air.stands??[],lists=[...own.map(j=>flightKeys(air,j)),...over.map(p=>passingKeys(air,p))],{hold,period}=dayOf(air),n=lists.reduce((a,l)=>a+l.length,0),out=Buffer.alloc(32+jets.length*16+n*28+stands.length*20);let o=0,first=0
 const u=v=>{o=out.writeUInt32LE(v,o)},f=v=>{o=out.writeFloatLE(v,o)}
 u(n);u(jets.length);u(stands.length);f(period);f(hold);f(air.x);f(air.z);f(air.half)
 jets.forEach((j,i)=>{u(inService(j.model)|(i>=own.length?256:0));u(first);u(lists[i].length);f(((j.start??0)%period+period)%period);first+=lists[i].length});for(const l of lists)for(const k of l)k.forEach(f)
 for(const s of stands){u(inService(s.model));f(s.x);f(height(s.x,s.z));f(s.z);f([Math.PI,Math.PI/2,0,-Math.PI/2][s.turn??0])}
 return out
}
