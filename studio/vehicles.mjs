// How a vehicle drives: its weight, power, grip and wheels. A project keeps
// only what was changed, in doc.drive. Everything else comes from the built-in
// vehicle it started as. This file knows nothing of files or the engine.
import {mapVehicle,vehiclePaint,vehicles} from './maps.mjs'
// l w roof belt front rear track radius seat screen peak back tail / weight strength toughness pull grip top
// The same numbers as native/mersey_cars.inc, in the same order. A test compares them.
export const builtIn=[
 [1.91,0.899,1.46,0.91,1.19,1.22,0.8,0.307,0.17,1.02,0.46,-1.27,-1.63,0.74,0.91,135,21,1.61,57],
 [2.34,0.936,1.47,0.95,1.39,1.46,0.84,0.327,0.13,1.07,0.46,-0.84,-1.62,1.04,1,190,23,1.52,65],
 [2.46,0.956,1.6,0.994,1.47,1.52,0.86,0.342,0.19,1.15,0.54,-1.94,-2.21,1.21,1.06,215,21,1.49,62],
 [2.4,1.019,1.84,1.12,1.48,1.47,0.92,0.397,0.3,1.22,0.76,-1.66,-2.09,1.58,1.22,300,22,1.42,57],
 [2.69,1.066,1.96,1.18,1.56,1.6,0.95,0.424,0.35,1.34,0.92,-0.62,-0.76,1.78,1.32,350,21,1.4,52],
 [2.56,1.015,2.18,1.19,1.5,1.64,0.913,0.374,1.07,2.05,1.65,-2.42,-2.49,1.92,1.19,361,17,1.35,47],
 [3.18,1.042,2.49,1.21,1.96,2.08,0.94,0.389,1.68,2.67,2.21,-3.02,-3.09,2.53,1.28,456,15,1.33,44],
 [2.4,1.01,1.91,1.11,1.46,1.54,0.912,0.369,0.39,1.16,0.89,-1.72,-1.99,1.21,1.06,238,19,1.44,54],
 [5.24,1.22,4.18,1.08,3.05,3.33,1.1,0.442,4.15,5.16,5.04,-5.06,-5.14,6.7,1.72,850,12,1.15,39],
 [5.12,1.206,2.96,1.09,3.01,3.18,1.08,0.446,4.11,5.02,4.86,-4.93,-5.04,5.67,1.58,740,13,1.2,41],
 [5.91,1.232,3.51,1.41,3.69,3.85,1.108,0.474,4.92,5.84,5.48,-5.61,-5.82,6.14,1.67,810,14,1.21,44],
 [2.49,0.984,1.619,1.03,1.51,1.56,0.891,0.36,0.22,1.2,0.61,-1.74,-2.12,1.23,1.12,260,27,1.73,71],
 [3.25,1.104,2.76,1.21,2.09,2.02,0.989,0.4,1.84,2.79,2.41,-3.09,-3.16,2.89,1.31,460,19,1.37,51],
 [3.95,1.21,2.94,1.345,2.46,2.33,1.09,0.463,2.94,3.85,3.64,-3.8,-3.88,5.72,1.63,784,15,1.21,44],
 [2.22,0.996,1.32,0.827,1.43,1.37,0.903,0.332,0.086,1.19,0.32,-0.69,-1.64,0.87,0.98,177,31,1.83,77],
 [2.43,1.068,1.24,0.778,1.61,1.52,0.973,0.337,0.02,1.36,0.23,-0.66,-1.57,0.95,1.03,190,38,1.93,92],
 [2.29,0.92,1.49,0.95,1.34,1.44,0.818,0.345,-0.07,0.87,0.63,-0.91,-1.32,0.99,0.97,176,17,1.33,48],
 [2.16,0.944,1.31,0.862,1.34,1.37,0.843,0.318,0.057,1.07,0.5,-0.58,-0.7,0.82,0.94,164,25,1.66,68],
 [2.27,1.037,2.01,1.204,1.4,1.42,0.917,0.44,0.16,1.1,0.93,-1.73,-1.87,1.72,1.34,374,19,1.38,47],
 [4.77,1.236,3.72,1.56,3.04,3.09,1.1,0.484,3.79,4.66,4.47,-4.64,-4.7,6.33,1.73,825,13,1.18,40],
 [2.12,1.124,2.69,1.42,1.35,1.09,0.918,0.493,-0.48,0.6,0.47,-1.32,-1.48,3.44,1.55,548,11,1.34,23],
 [2.87,1.116,2.57,1.15,1.02,0.98,0.977,0.34,1.85,2.21,2.016,-2.58,-2.74,0.99,0.77,127,8,1.12,22],
 [3.58,1.113,2.94,1.26,2.32,2.11,0.988,0.397,2.04,3.047,2.61,-3.43,-3.51,3.19,1.32,476,14,1.29,41],
 [2.91,1.059,2.54,1.13,1.81,1.78,0.95,0.369,1.57,2.54,2.2,-2.76,-2.81,2.27,1.19,395,15,1.34,42],
 [3.16,1.071,2.69,1.21,1.94,2.05,0.94,0.388,1.73,2.67,2.18,-3.03,-3.09,2.34,1.25,430,17,1.32,49],
 [1.104,0.396,1.281,0.861,0.732,0.736,0.103,0.323,-0.199,0.628,0.416,-0.528,-0.656,0.27,0.69,85,28,1.79,70],
 [0.976,0.367,1.197,0.8,0.636,0.649,0.097,0.258,-0.206,0.52,0.39,-0.511,-0.67,0.19,0.6,67,14,1.45,32],
 [0.972,0.336,1.127,0.803,0.57,0.57,0.072,0.352,-0.126,0.476,0.309,-0.489,-0.63,0.08,0.41,39,4.5,1.27,13]
]
const keys=['l','w','roof','belt','front','rear','track','radius','seat','screen','peak','back','tail','weight','strength','toughness','pull','grip','top']
const stock=i=>Object.fromEntries(keys.map((k,n)=>[k,builtIn[i][n]]))
export const isVehicle=d=>d?.slot>=mapVehicle
export const baseOf=d=>d.slot-mapVehicle
const isBike=i=>i>=25,tractor=20
// Pull is what the engine works in: how hard the vehicle gathers speed. Power
// is that times the weight, so a heavier body with the same engine is slower.
const horses=7,mph=2.23694
export const settings={
 weight:['Weight / tonnes',.05,40,.05],power:['Power / hp',2,3000,5],top:['Top speed / mph',8,300,1],grip:['Grip',.5,3.2,.05],steer:['Steering',.4,2.2,.05],strong:['Strength',.2,10,.1],
 soft:['Soft springs',.3,3,.1],bounce:['Bounce',.3,2,.1],lean:['Body lean (1 = level)',0,2,.1],drift:['Drift',0,2,.1],
 front:['Front axle ahead / m',.2,10,.05],rear:['Rear axle behind / m',.2,10,.05],track:['Between the wheels / m',.1,5.6,.05],size:['Front wheels across / m',.32,2.7,.02],sizeBack:['Rear wheels across / m',.32,2.7,.02],tyre:['Tyre width',.4,3,.1],
 rise:['Body height / m',-.6,3,.05],seat:['Driver forward / m',-10,10,.05],lift:['Driver up / m',-1.5,4,.05]}
export function standard(i){
 const s=stock(i),r=v=>+v.toFixed(3)
 return {weight:s.weight,power:Math.round(s.pull*s.weight*horses),top:Math.round(s.top*mph),grip:s.grip,steer:1,strong:1,soft:1,bounce:1,lean:1,drift:1,front:s.front,rear:s.rear,track:isBike(i)?0:r(2*s.track),size:r(2*s.radius),sizeBack:r(i===tractor?1.462:2*s.radius),tyre:1,rise:0,seat:s.seat,lift:0,traffic:false,paint:vehiclePaint[i]}
}
// The size and outline of the body. shape holds only what was changed: whole
// metres for length, width and height, and metres added for the rest.
const shapely=[0,1,2,3,4,7,11,14,15,16,17,18],boxes=[5,6,12,24]
export const bodyKind=i=>shapely.includes(i)?'car':boxes.includes(i)?'van':null
export const bodyType=i=>i===4?'pickup':i===17?'open':'closed'
export const outlines={hatch:['Hatchback',-.665,-.853],saloon:['Saloon',-.36,-.69],estate:['Estate',-.79,-.90],coupe:['Coupé',-.17,-.76]}
export const shapeSettings={
 long:['Length / m'],wide:['Width / m'],tall:['Height / m'],
 waist:['Window line up / m',-.2,.25,.01],bonnet:['Bonnet up / m',-.2,.2,.01],screen:['Windscreen ahead / m',-.35,.35,.05],ground:['Sills up / m',-.12,.3,.01],arch:['Arch gap / m',-.02,.2,.01],block:['Smallest block / cm',2,8,.5]}
const span={long:[.75,1.6],wide:[.8,1.5],tall:[.75,1.6]}
export function shapeRange(i,k){
 if(!span[k])return shapeSettings[k].slice(1)
 const s=stock(i),v={long:2*s.l,wide:2*s.w,tall:s.roof}[k],[a,b]=bodyKind(i)==='van'?[.9,1.4]:span[k];return [+(v*a).toFixed(2),+(v*b).toFixed(2),.05]
}
export const shapeStandard=(i,k)=>{const s=stock(i);return {long:2*s.l,wide:2*s.w,tall:s.roof,block:bodyKind(i)==='van'?3.5:2.5}[k]??0}
export function proportions(i,shape={}){
 const s=stock(i),a=(shape.long??2*s.l)/(2*s.l),h=(shape.tall??s.roof)/s.roof
 for(const k of ['l','front','rear','seat','screen','peak','back','tail'])s[k]*=a
 s.track+=(shape.wide??2*s.w)/2-s.w;s.w=(shape.wide??2*s.w)/2;s.roof*=h;s.belt=Math.min(s.roof-.25,s.belt*h+(shape.waist??0));s.screen+=shape.screen??0;s.peak+=shape.screen??0
 const type=shape.type??bodyType(i),o=type==='closed'?outlines[shape.outline]??(bodyType(i)!=='closed'?outlines.saloon:null):null;if(o){s.back=o[1]*s.l;s.tail=o[2]*s.l}
 if(shape.type==='pickup'&&i!==4){s.back=-.23*s.l;s.tail=-.283*s.l}if(shape.type==='open'&&i!==17){s.back=-.27*s.l;s.tail=-.324*s.l}
 return s
}
export const driveOf=d=>({...standard(baseOf(d)),...d.drive})
export const bodyPaint=d=>d.drive?.paint??vehiclePaint[baseOf(d)]
export const bike=d=>isBike(baseOf(d))
export function checkDrive(d){
 if(!isVehicle(d))throw Error('Only a map vehicle has these settings')
 for(const [k,v] of Object.entries(d.drive??{})){
  if(k==='traffic'){if(typeof v!=='boolean')throw Error('Invalid vehicle settings')}
  else if(k==='paint'){if(!/^#[0-9a-f]{6}$/i.test(v))throw Error('Invalid paint')}
  else{const s=settings[k];if(!s||!Number.isFinite(v)||(v<s[1]-1e-6||v>s[2]+1e-6)&&!(k==='track'&&bike(d)))throw Error(s?s[0].split(' / ')[0]+' goes from '+s[1]+' to '+s[2]:'Unknown vehicle setting '+k)}
 }
 return d
}
// Speed in m/s for each sixtieth of a second flat out on a dry road, the way
// native/motoring.inc and Ride::pull work it out.
export function launch(d,seconds=20){
 const base=baseOf(d),v=driveOf(d),smooth=(a,b,x)=>{x=clamp((x-a)/(b-a),0,1);return x*x*(3-2*x)},heft=smooth(1.6,6,v.weight),sport=[11,14,15,17].includes(base)
 const pull=d.drive?.power===undefined&&d.drive?.weight===undefined?stock(base).pull:clamp(v.power/(v.weight*horses),1.2,85),top=v.top/mph,off=sport?1.12:1.02-.4*heft,fade=sport?.4:.52,out=[0]
 for(let u=0,i=0;i<seconds*60;i++){
  const push=Math.min(pull*(1-.23*smooth(21,37,u)),.843*9.81*v.grip)*1.22*off*(1-fade*smooth(.04,.72,u/Math.max(5,top)))
  u=Math.min(top,u+(push-.68-.00174*u*u)/60);out.push(u)
 }
 return out
}
const wheel=b=>b.zone>=20&&b.zone<24
export const isWheel=wheel
const hub=(v,zone)=>{const back=zone>=22,r=(back?v.sizeBack:v.size)/2;return [back?-v.rear:v.front,r,(zone&1?1:-1)*v.track/2,r]}
// New settings for the vehicle on screen. Wheels and body move to match.
export function setDrive(d,patch){
 const was=driveOf(d),next={...d,drive:{...d.drive,...patch}};checkDrive(next);const now=driveOf(next),lift=now.rise-was.rise
 const moves=['front','rear','track','size','sizeBack','tyre'].some(k=>was[k]!==now[k])
 if(moves||lift)next.blocks=d.blocks.map(b=>{
  if(!wheel(b))return lift?{...b,p:[b.p[0],b.p[1]+lift,b.p[2]]}:b
  if(!moves)return b
  const [x,y,z,r]=hub(was,b.zone),[X,Y,Z,R]=hub(now,b.zone),k=R/r,w=now.tyre/was.tyre
  return {...b,p:[X+(b.p[0]-x)*k,Y+(b.p[1]-y)*k,Z+(b.p[2]-z)*w],s:[b.s[0]*k,b.s[1]*k,b.s[2]*w]}
 })
 return next
}
// Clear the body away around each wheel, in upright strips.
export function wheelArches(d,gap=.07){
 const v=driveOf(d),out=[];let cut=0,next=d.next
 const zones=[...new Set(d.blocks.filter(wheel).map(b=>b.zone))].map(zone=>{const rows=d.blocks.filter(b=>b.zone===zone),[x,y,,r]=hub(v,zone);return {x,y,r:r+gap,z0:Math.min(...rows.map(b=>b.p[2]-b.s[2]/2))-.03,z1:Math.max(...rows.map(b=>b.p[2]+b.s[2]/2))+.03}})
 let blocks=d.blocks
 for(const a of zones){
  const kept=[]
  for(const b of blocks){
   const [x0,y0,z0]=b.p.map((p,i)=>p-b.s[i]/2),[x1,y1,z1]=b.p.map((p,i)=>p+b.s[i]/2),nearX=Math.max(x0,Math.min(a.x,x1))-a.x,nearY=Math.max(y0,Math.min(a.y,y1))-a.y
   if(wheel(b)||z1<=a.z0+1e-6||z0>=a.z1-1e-6||Math.hypot(nearX,nearY)>=a.r-.002){kept.push(b);continue}
   cut++
   const add=(lo,hi)=>{if(hi.every((h,i)=>h-lo[i]>.004))kept.push({...b,id:'u'+next++,from:b.from??b.id,p:lo.map((l,i)=>(l+hi[i])/2),s:lo.map((l,i)=>hi[i]-l)})}
   // What lies beside the wheel stays whole.
   if(z0<a.z0)add([x0,y0,z0],[x1,y1,a.z0]);if(z1>a.z1)add([x0,y0,a.z1],[x1,y1,z1])
   const Z0=Math.max(z0,a.z0),Z1=Math.min(z1,a.z1),l=Math.max(x0,a.x-a.r),r=Math.min(x1,a.x+a.r)
   if(x0<l)add([x0,y0,Z0],[l,y1,Z1]);if(x1>r)add([r,y0,Z0],[x1,y1,Z1])
   const n=Math.max(1,Math.ceil((r-l)/.06))
   for(let i=0;i<n;i++){
    const p=l+(r-l)*i/n,q=l+(r-l)*(i+1)/n,u=Math.max(p,Math.min(a.x,q))-a.x,h=Math.sqrt(Math.max(0,a.r*a.r-u*u)),top=a.y+h,low=a.y-h
    if(h<.002){add([p,y0,Z0],[q,y1,Z1]);continue}
    if(top<y1)add([p,Math.max(top,y0),Z0],[q,y1,Z1]);if(low>y0)add([p,y0,Z0],[q,Math.min(low,y1),Z1])
   }
  }
  blocks=kept
 }
 return {doc:{...d,blocks,next},cut}
}
// Leave what every vehicle needs: floor, engine, seats and wheels.
// The nose, lamps and painted panels go with the body.
export function bareChassis(d){
 if(bike(d))return d
 const v=driveOf(d),end=stock(baseOf(d)).l-.35,bare=b=>b.color!=='#000000'&&Math.abs(b.p[2])<v.track/2-.15&&Math.abs(b.p[0])<end
 return {...d,blocks:d.blocks.filter(b=>wheel(b)||b.zone===6||b.zone===1&&b.mat!==5||b.zone===9&&bare(b))}
}
export function madeName(name,taken=[]){
 name=String(name??'').trim();if(!/^[A-Za-z][A-Za-z0-9 '&-]{0,27}$/.test(name))throw Error('Use a name of up to 28 letters and numbers, starting with a letter')
 if([...vehicles,...taken].some(v=>v.toLowerCase()===name.toLowerCase()))throw Error('There is already a vehicle called '+name)
 return name
}
// The outside of the body, ignoring mirrors, lamps and other small things.
const outside=d=>{
 let big=d.blocks.filter(b=>!wheel(b)&&Math.max(...b.s)>=.6);if(big.length<4)big=d.blocks.filter(b=>!wheel(b))
 return big.reduce((a,b)=>[Math.max(a[0],Math.abs(b.p[0])+b.s[0]/2),Math.max(a[1],Math.abs(b.p[2])+b.s[2]/2),Math.max(a[2],b.p[1]+b.s[1]/2)],[.1,.1,.1])
}
const clamp=(v,a,b)=>Math.max(a,Math.min(b,v))
// One record for the engine, 144 bytes. See native/map_vehicles.inc.
export function driveRecord(d,original,model=baseOf(d)){
 checkDrive(d);const base=baseOf(d),s=stock(base),v=driveOf(d),p=proportions(base,d.shape),now=outside(d),own=outside(original),was=own.map((n,i)=>n+[p.l-s.l,p.w-s.w,p.roof-s.roof][i]),grow=now.map((n,i)=>Math.abs(n-was[i]-(i===2&&d.shape?v.rise:0))>(d.shape?.12:.03)?n-was[i]:i===2&&d.shape?v.rise:0)
 const wheels=['front','rear','track','size','sizeBack'].some(k=>d.drive?.[k]!==undefined),r=v.size/2,rb=v.sizeBack/2
 let l=p.l+grow[0],w=p.w+grow[1];const roof=clamp(p.roof+grow[2],.35,7.9),belt=clamp(p.belt+v.rise,.15,Math.min(6.9,Math.max(.16,roof-.05)))
 if(wheels){l=Math.max(l,v.front+r*.6,v.rear+rb*.6);w=Math.max(w,v.track/2+.08)}
 l=clamp(l,.35,11.9);w=clamp(w,.16,2.95)
 const pull=d.drive?.power===undefined&&d.drive?.weight===undefined?s.pull:clamp(v.power/(v.weight*horses),1.2,85),top=d.drive?.top===undefined?s.top:v.top/mph
 // The engine finds the driver's eyes from the roof. With no roof overhead they
 // stay where they were, and they rise with the body in every vehicle.
 const eyes=(b,r)=>b+Math.min(.57,.55*(r-b)),car=!isBike(base)&&base!==tractor&&![8,9,10].includes(base)
 const under=d.blocks.some(b=>!wheel(b)&&Math.abs(b.p[0]-v.seat)<b.s[0]/2+.1&&Math.abs(Math.abs(b.p[2])-.405)<b.s[2]/2+.4&&b.p[1]-b.s[1]/2>eyes(p.belt,p.roof)+v.rise-.35)
 const lift=v.lift+(base===tractor?v.rise:car&&!under?eyes(p.belt,p.roof)+v.rise-eyes(belt,roof):0)
 const out=Buffer.alloc(144);out.writeInt32LE(model,0);out.writeInt32LE(base,4);out.writeUInt32LE(v.traffic?1:0,8);out.writeUInt32LE(parseInt(v.paint.slice(1),16),12);out.write(d.name.slice(0,31),16,'latin1')
 ;[v.weight,pull,v.grip,top,s.strength*v.strong,s.toughness*v.strong,v.steer,l,w,roof,belt,v.front,v.rear,isBike(base)&&!d.drive?.track?s.track:v.track/2,r,rb,v.seat,clamp(lift,-2.9,4.9),l/s.l,0,v.soft,v.bounce,v.lean,v.drift].forEach((x,i)=>out.writeFloatLE(x,48+4*i))
 return out
}
// Where the engine turns a wheel, in its own axes: across, up, minus forward.
export const wheelHub=(d,zone)=>{const [x,y,z,r]=hub(driveOf(d),zone);return [bike(d)?0:z,y,-x,r]}
