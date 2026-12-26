// Dressing the streets. Walks every road that has a pavement, sees what stands
// behind it (a cafe, a terrace, an office, a park) and puts out the things that
// belong there: at the kerb, against the wall, and vehicles along the edge.
// Doors, drives, junctions, crossings and whatever is already there stay clear.
//   dressStreets(map)   run it last, when everything else has been placed
//   plantSquares(map)   breaks up big empty paving with lawns, trees and seats
import {netOf,addArea} from './wayedit.mjs'
import {along,drivingLines} from './ways.mjs'
import {areaIndex,size} from './areas.mjs'
import {hash} from './bell-frame.mjs'
import {footprint,widthOf,setback} from './maps.mjs'
import {masterOf,pieces} from './masters.mjs'
import {everyday} from './mappack.mjs'
import {endable} from './construct.mjs'
import {tradeOf} from './shopkit.mjs'
// What each trade puts outside its door, and the least pavement it needs.
const sitting=/^(Coffee|Tea|Restaurant|Diner|Bakery|Takeaway|Fish and|Delicatessen)/,wares={Bookshop:['Book barrow',2.8],Hardware:['Hardware display',2.8],'Motor shop':['Hardware display',2.8],Newsagent:['Paper rack',2],'Post office':['Paper rack',2],Clothes:['Sale rail',2.8],Antiques:['Book barrow',2.8],'Toy shop':['Coin ride',2.8],Supermarket:['Coin ride',2.8],Florist:['Flower buckets',2.8],Cards:['Paper rack',2],Greengrocer:['Fruit stand',3]}
const fronts=[[0,1],[1,0],[0,-1],[-1,0]],toward=(x,z)=>fronts.reduce((m,f,i)=>f[0]*x+f[1]*z>fronts[m][0]*x+fronts[m][1]*z+1e-6?i:m,0)
const onDeck=o=>o.r.decks.some(([a,b])=>o.s>a-2&&o.s<b+2)
const boxes=new Map()
// The room a thing takes up at head height and below. A tree is only its trunk.
export function roomOf(master,own,turn=0){
 const key=master+JSON.stringify(own??0);let b=boxes.get(key)
 if(!b){b=[1e9,1e9,-1e9,-1e9];for(const {p,s} of pieces({master,own}))if(p[1]-s[1]/2<1.9){b[0]=Math.min(b[0],p[0]-s[0]/2);b[1]=Math.min(b[1],p[2]-s[2]/2);b[2]=Math.max(b[2],p[0]+s[0]/2);b[3]=Math.max(b[3],p[2]+s[2]/2)}boxes.set(key,b)}
 let [x0,z0,x1,z1]=b;for(let i=0;i<turn;i++)[x0,z0,x1,z1]=[z0,-x1,z1,-x0];return [x0,z0,x1,z1]
}
// Boxes on the ground, found by where they are.
function ground(cell=12){
 const m=new Map(),each=(b,f)=>{for(let i=Math.floor(b[0]/cell);i<=Math.floor(b[2]/cell);i++)for(let j=Math.floor(b[1]/cell);j<=Math.floor(b[3]/cell);j++)if(f(i*65536+j)===true)return true;return false}
 return {add(b,v){each(b,k=>{const l=m.get(k);if(l)l.push([b,v]);else m.set(k,[[b,v]])})},hit(b,gap=0){let out;each(b,k=>{for(const [q,v] of m.get(k)??[])if(b[0]<q[2]+gap&&b[2]>q[0]-gap&&b[1]<q[3]+gap&&b[3]>q[1]-gap){out=v??true;return true}});return out}}
}
const shops=/^(Shop parade|Corner pub|Department store|Supermarket|Theatre|Cinema|Market hall|Amusement arcade|Garage shop|Retail unit|Shopping mall|Bell street)/,homes=/terrace|semi|villa|house$|Cottage|cottage|Bungalow|flats|townhouse|Mansion|Farmhouse|Apartment/i
const eats=/cafe|coffee|costa|greggs|bakery|pub|pizza|nando|kitchen|bistro|tea|grill|burger|bull|arms|head|inn/i,fruit=/fruit|grocer|co-op|off licence|farm|corner|market|spar|deli|florist|garden/i,big=/tesco|asda|sainsbury|aldi|lidl|m&s|boots|argos|poundland|iceland|b&q|wilko|smith/i,take=/chippy|kebab|pizza|curry|chinese|burger|fried|sushi|takeaway/i
// What may stand at the kerb: [thing, metres before the next one like it, least pavement].
const kerb={
 shop:[['Coffee cart',250,4.2],['Flower stall',330,4.2],['Drinking fountain',240,3],['Parcel lockers',420,4.2],['Street tree',17,3],['Litter bin',38,2],['Cycle stand',44,3],['Flower post',31,3],['Parking meter',66,2],['Street bench',36,3],['Planter',42,3],['Bollard',9,2],['Telecom cabinet',72,3],['Advert panel',88,4.2],['Hire bikes',170,4],['Telephone box',190,3],['Post box',210,2],['Newspaper stand',240,4.2],['Car charger',120,3],['Road sign',58,2],['Delivery moped',74,3],['Town map',260,4],['Bus stop',230,3],['Camera pole',210,3],['Recycling banks',420,4.2]],
 home:[['Street tree',25,3],['Road sign',62,2],['Telecom cabinet',84,2],['Grit bin',190,2],['Post box',280,2],['Litter bin',120,2],['Bollard',70,2],['Car charger',110,3],['Bus stop',290,3],['Street bench',170,3],['Planter',140,3],['Delivery moped',230,3],['Telephone box',640,3]],
 work:[['Parcel lockers',260,4.2],['Coffee cart',210,4.2],['Drinking fountain',280,3],['Street tree',15,3],['Bollard',11,2],['Planter',30,3],['Street bench',34,3],['Litter bin',52,2],['Cycle stand',56,3],['Flower post',40,3],['Camera pole',130,3],['Hire bikes',150,4],['Advert panel',92,4.2],['Road sign',66,2],['Parking meter',80,2],['Town map',230,4],['Bus stop',250,3],['Telephone box',310,3],['Newspaper stand',330,4.2]],
 open:[['Drinking fountain',230,3],['Public toilet',520,4.2],['Coffee cart',360,4.2],['Street tree',18,3],['Street bench',26,3],['Litter bin',48,2],['Road sign',72,2],['Cycle stand',95,3],['Bollard',24,2],['Grit bin',240,2],['Bus stop',300,3],['Notice board',210,3],['Town map',340,4],['Recycling banks',380,4.2]]}
const plainThings=new Set(['Street tree','Litter bin','Cycle stand','Parking meter','Street bench','Bollard','Hire bikes','Telephone box','Post box','Car charger','Grit bin','Town map','Camera pole','Notice board'])
// Whoever stands at the end of a row shows a finished side wall, with windows,
// a painted advert or ivy, wherever nothing is built against it.
export function finishEnds(map){
 const built=ground(20);let n=0;for(const b of map.buildings){const f=footprint(b);built.add([f.x0,f.z0,f.x1,f.z1],b)}
 for(const b of map.buildings){const M=masterOf(b.master);if(!M||!endable(M.spec))continue
  const f=footprint(b),w=widthOf(b),along=b.turn%2,up=b.turn===0||b.turn===3,open=low=>[.2,.5,.8].every(t=>{const u=low?(along?f.z0:f.x0)-.7:(along?f.z1:f.x1)+.7,v=along?f.x0+(f.x1-f.x0)*t:f.z0+(f.z1-f.z0)*t,p=along?[v,u,v,u]:[u,v,u,v];return !built.hit(p)})
  const old=b.own?.ends??'',L=/Left|Both/.test(old)||open(up),R=/Right|Both/.test(old)||open(!up),ends=L&&R?'Both':L?'Left':R?'Right':''
  if(ends&&ends!==old){b.own={...b.own,ends};n++}
 }
 return n
}
export function dressStreets(map,only){
 const here=(x,z)=>!only||x>=only.x0&&x<=only.x1&&z>=only.z0&&z<=only.z1
 const net=netOf(map),land=areaIndex(map),built=ground(20),things=ground(12),cars=ground(12),n0=map.objects.length;map.spots??=[]
 for(const b of map.buildings){const f=footprint(b);built.add([f.x0,f.z0,f.x1,f.z1],b)}
 for(const o of map.objects){const r=roomOf(o.master,o.own,o.turn);things.add([o.x+r[0],o.z+r[1],o.x+r[2],o.z+r[3]],o)}
 for(const c of map.cars)cars.add([c.x-2.6,c.z-2.6,c.x+2.6,c.z+2.6])
 // The lamps that come with the roads.
 for(const r of net.roads)if(r.t.light==='kerb')for(let s=r.t.gap/2,k=0;s<r.length-3;s+=r.t.gap/2,k++){const p=along(r,s,(k&1?1:-1)*(r.t.half+(r.t.half<4?r.t.band-.35:.42)));things.add([p.x-.35,p.z-.35,p.x+.35,p.z+.35])}
 const useAt=(x,z)=>land.at(x,z)?.a.use
 const put=(master,x,z,turn,own,{road=.16,gap=.3,force}={})=>{
  if(!masterOf(master))throw Error('There is no '+master);const r=roomOf(master,own,turn),b=[x+r[0],z+r[1],x+r[2],z+r[3]]
  if(!force){if(built.hit(b,.05)||things.hit(b,gap))return false
   for(const u of [b[0],(b[0]+b[2])/2,b[2]])for(const v of [b[1],(b[1]+b[3])/2,b[3]]){const o=net.look(u,v);if(o.top&&o.d<road||net.near(u,v,24).some(o=>o.d<Math.min(road,.05)))return false}}
  things.add(b);if(!here(x,z))return false;map.objects.push({id:'o'+map.next++,master,x:+x.toFixed(3),z:+z.toFixed(3),turn,...(own?{own}:{}),dress:1});return true}
 const rnd=(...v)=>hash(v.reduce((a,b)=>Math.imul(a,31)+Math.round(b*10),7))>>>3
 const doorOf=b=>{const s=masterOf(b.master)?.spec;return s?.door==='Left'?-(widthOf(b)/2-1.256):s?.door==='Right'?widthOf(b)/2-1.256:0}
 let bins=0
 for(const r of net.roads){
  const t=r.t,paved=t.side==='pavement';if(r.w.closed||r.length<16)continue
  const joins=r.nodes.map(n=>({s:n.s,R:Math.max(...n.n.ways.filter(w=>w.r!==r).map(w=>w.r.t.half+w.r.t.band),4)})),cross=(r.w.zebra??[]).map(z=>net.near(z.x,z.z,30).find(o=>o.r===r)?.s).filter(s=>s!==undefined)
  const deck=(s,m=2)=>r.decks.some(([a,b])=>s>a-m&&s<b+m),near=(s,m)=>joins.some(j=>Math.abs(j.s-s)<j.R+m)||s<m+2||s>r.length-m-2,crossing=(s,m)=>cross.some(c=>Math.abs(c-s)<m)
  if(!paved){if(r.w.type==='Main road'||r.w.type==='Country lane')country(r,near,deck);continue}
  // Bin day comes to each street in turn.
  const binDay=rnd(r.n,5)%3===0
  for(const side of [1,-1]){
   const last={},done=new Set();let next=5,nextCar=9,zone='open'
   for(let s=3.5;s<r.length-3;s+=.75){
    if(deck(s))continue
    const p=along(r,s);if(!here(p.x,p.z))continue
    const nx=side*p.tz,nz=-side*p.tx,at=o=>[p.x+nx*o,p.z+nz*o],edge=t.half+t.band,k=rnd(r.n,s,side)
    // What is behind the pavement here.
    const back=at(edge+3.2),b=built.hit([back[0]-.6,back[1]-.6,back[0]+.6,back[1]+.6])||built.hit([...at(edge+6.5),...at(edge+6.5)].map((v,i)=>v+(i<2?-.4:.4))),drive=[-1.5,0,1.5].some(d=>['Drive','Car park','Yard'].includes(useAt(...((q)=>[q.x+(q.tz*side)*(edge+.8),q.z-(q.tx*side)*(edge+.8)])(along(r,s+d)))))
    zone=!b?'open':shops.test(b.master)?'shop':homes.test(b.master)?'home':'work'
    // ---- Against the wall
    if(b&&!near(s,2.2)&&!done.has(b.id)&&!crossing(s,4)){
     const [fx,fz]=fronts[b.turn],away=(fx*nx+fz*nz)<-.8,u=(p.x-b.x)*fz-(p.z-b.z)*fx,w=widthOf(b),h=rnd(b.x,b.z,3),title=b.own?.title??''
     if(away&&Math.abs(u)<w/2){
      const door=doorOf(b),front=setback(b),wall=(U,V)=>[b.x+fz*U-fx*V,b.z-fx*U-fz*V] // U along the front, V from the pavement line inwards
      const free=[-1,1].map(q=>q*(w/2-1.3)).filter(U=>Math.abs(U-door)>1.7),U=free[h%Math.max(1,free.length)]
      if(zone==='shop'&&U!==undefined&&b.master!=='Shopping mall'){done.add(b.id)
       const x=(v,U2=U)=>wall(U2,-v),tangent=toward(p.tx,p.tz)
       const trade=b.master==='Shop parade'?tradeOf(title):b.master==='Corner pub'?'Pub bar':'',room=(b.x-p.x)*nx+(b.z-p.z)*nz-t.half+Math.max(0,front),W=w-(door?3.6:1.4),side0=door?-Math.sign(door)*1.2:U*.6
       if(sitting.test(trade)&&room>=2.8&&((h%5<2&&room>=4.2&&put('Pavement cafe',...x(1.35,side0),b.turn,{seed:h%5+1}))||(room>=4.2&&h%5<4&&put('Screened tables',...x(1.1,side0),b.turn,{seed:h%6+1,w:5}))||put('Bistro tables',...x(.72,side0),b.turn,{seed:h%6+1,w:Math.max(2.5,Math.min(5.5,Math.floor(W*2)/2))})||put('Bistro tables',...x(.72,side0),b.turn,{seed:h%6+1,w:2.5})));
       else if(trade==='Pub bar'&&room>=2.8&&(put('Barrel tables',...x(.78,side0),b.turn,{seed:h%6+1,w:4})||put('Barrel tables',...x(.78,U),b.turn,{seed:h%6+1,w:2})));
       else if(wares[trade]&&room>=wares[trade][1]&&h%4&&put(wares[trade][0],...x(.8),b.turn,{seed:h%5+1}));
       else if(fruit.test(title)&&room>3)put('Fruit stand',...x(1.02),b.turn,{seed:h%5+1})
       else if(big.test(title)&&h%3)put('Delivery cages',...x(.75),b.turn,{seed:h%4+1})
       else if(eats.test(title+b.master)&&t.band>=4.2&&h%4)put('Pavement cafe',...x(1.35,U*.6),b.turn,{seed:h%5+1})
       else if(h%7<2)put('Bin bags',...x(.6),b.turn,{seed:h%5+1})
       if((h>>4)%3!==0||eats.test(title))put('Pavement board',...x(1.15,U*.45),tangent,{seed:(h>>6)%8})
       if(take.test(title))put('Delivery moped',...at(t.half+.75),toward(p.tx*side,p.tz*side),{seed:h%4})
       if((h>>9)%19===0&&t.band>=3)put('Scaffolding',...wall(0,-.42),b.turn,{seed:h%3,w:Math.min(12,Math.max(4,Math.round(w-.6)))},{gap:-.1})
      }else if(zone==='home'){done.add(b.id)
       const U2=door>0?-1:1
       if(binDay&&(h>>3)%4!==0||front<1.6&&(h>>3)%3===0){if(put('Wheelie bins',...wall(U2*(w/2-1.35),-.42),b.turn,{seed:h%6+1}))bins++}
       if(front>1.4&&(h>>5)%16===0)put('For sale board',...wall(U2*(w/2-.8),.75),(b.turn+1)&3,{seed:(h>>9)%4},{road:0})
       if((h>>11)%70===0)scaffold(b,h,w,front,wall)
       if((h>>13)%5===0)put('Doorstep things',...wall(door+(door>0?-1.05:1.05),front-.3),b.turn,{seed:h%4+1},{road:0,gap:.05})
      }
     }}
    // ---- Along the kerb
    if(s>=next&&!near(s,t.half<4?4.5:6.4)&&!crossing(s,3.6)&&!drive){
     const list=kerb[zone],from=k%list.length;let put1=false
     for(let i=0;i<list.length&&!put1;i++){const [m,gap,band]=list[(from+i*7)%list.length];if(t.band<band||(last[m]??-1e9)+gap>s)continue;if(t.half<4&&m==='Bus stop'||m==='Bus stop'&&r.length<130)continue;if(m==='Planter'&&t.band<4&&zone==='home')continue
      const facing=['Road sign','Bus stop'].includes(m)?toward(-p.tx*side,-p.tz*side):m==='Advert panel'||m==='Pavement board'?toward(p.tx,p.tz):m==='Delivery moped'?toward(p.tx*side,p.tz*side):toward(nx,nz),own=plainThings.has(m)?undefined:{seed:(k>>5)%8+1},R=roomOf(m,own,facing),deep=Math.abs(nx)>Math.abs(nz)?(nx>0?-R[0]:R[2]):(nz>0?-R[1]:R[3])
      if(put(m,...at(t.half+Math.max(.5,deep+.3)),facing,own)){last[m]=s;put1=true}}
     if(put1)next=s+({shop:3.6,home:7,work:4.4,open:6})[zone]+(k>>9)%3
    }
    // A rail to keep people off the road at a busy corner.
    if(t.half>5&&zone!=='home'&&!last.rail){for(const j of joins)if(j.R>7&&Math.abs(Math.abs(j.s-s)-j.R-8)<.5&&!crossing(s,6)){put('Guard rail',...at(t.half+.5),toward(nx,nz),{w:4},{road:.05,gap:.1})}}
    // ---- Vehicles along the edge
    if(s>=nextCar&&t.half<6&&!near(s,9)&&!crossing(s,12)&&!drive&&(last['Bus stop']??-1e9)+14<s){
     const [cx,cz]=at(t.half),like={shop:52,home:66,work:46,open:34}[zone]
     if(t.half<4&&side<0||(k>>4)%100>=like||cars.hit([cx-2.4,cz-2.4,cx+2.4,cz+2.4])){nextCar=s+3+(k>>7)%4;continue}
     const f=[p.tx*side,p.tz*side],small=t.half<4,kinds=zone==='shop'?[0,1,5,24,3,0,7,2,5,1,24,0]:everyday,design=kinds[(k>>11)%kinds.length]
     map.spots.push({x:+cx.toFixed(2),z:+cz.toFixed(2),yaw:+Math.atan2(f[0],f[1]).toFixed(4),design:small&&design>4&&design<16?0:design,dress:1});cars.add([cx-2.4,cz-2.4,cx+2.4,cz+2.4]);nextCar=s+5.7+((k>>15)%5===0?6:0)+(k>>17)%2*.7
    }
   }}
 }
 function scaffold(b,h,w,front,wall){const box=[wall(-w/2,front-2.2),wall(w/2,front)],b0=[Math.min(box[0][0],box[1][0]),Math.min(box[0][1],box[1][1]),Math.max(box[0][0],box[1][0]),Math.max(box[0][1],box[1][1])];map.objects=map.objects.filter(o=>o.x<b0[0]||o.x>b0[2]||o.z<b0[1]||o.z>b0[3]);put('Scaffolding',...wall(0,front-.75),b.turn,{seed:h%3,w:Math.min(12,Math.max(4,Math.round(w-.6)))},{force:true})}
 // Signs, cameras and stops beside a road in the country.
 function country(r,near,deck){const main=r.w.type==='Main road';for(const side of [1,-1]){let sign=40+rnd(r.n,side)%60,cam=300+rnd(r.n,side,2)%500,grit=120+rnd(r.n,side,3)%200,stop=150+rnd(r.n,side,4)%150,ad=260+rnd(r.n,side,5)%400
  for(let s=14;s<r.length-14;s+=4){if(deck(s,6)||near(s,9))continue;const p=along(r,s);if(!here(p.x,p.z))continue;const nx=side*p.tz,nz=-side*p.tx,at=o=>[p.x+nx*o,p.z+nz*o],k=rnd(r.n,s,side,9),on=toward(-p.tx*side,-p.tz*side),v=t=>t.half+.85
   if(s>sign&&put('Road sign',...at(v(r.t)),on,{seed:[2,1,6,1][k%4]}))sign=s+(main?170:340)+k%90
   else if(main&&s>cam&&put('Speed camera',...at(v(r.t)+.2),on))cam=s+1100
   else if(s>grit&&put('Grit bin',...at(v(r.t)+.1),toward(-nx,-nz)))grit=s+(main?460:620)
   else if(s>stop&&built.hit([at(18)[0]-14,at(18)[1]-14,at(18)[0]+14,at(18)[1]+14])&&put('Bus stop',...at(v(r.t)),on,{seed:k%8+1}))stop=s+330
   else if(main&&s>ad&&put('Billboard',...at(r.t.half+r.t.band+4.6),on,{seed:k%5+1},{gap:3}))ad=s+760}}}
 // Cars on drives; now and then a skip instead.
 const plots=new Map(map.buildings.map(b=>[b.id,b]));for(const a of map.areas)if(a.plot&&a.use==='Drive'&&here(a.pts[0].x,a.pts[0].z)){const h=rnd(a.pts[0].x,a.pts[0].z,2);if(h%100>=62)continue
  // The first two corners are at the back, the next two by the road.
  const m=(i,j)=>({x:(a.pts[i].x+a.pts[j].x)/2,z:(a.pts[i].z+a.pts[j].z)/2}),b=plots.get(a.plot);if(!b)continue
  const [fx,fz]=fronts[b.turn],c={x:a.pts.reduce((s,p)=>s+p.x,0)/a.pts.length,z:a.pts.reduce((s,p)=>s+p.z,0)/a.pts.length},out=Math.max(...a.pts.map(p=>p.x*fx+p.z*fz)),lat=(m(0,1).x*fz-m(0,1).z*fx),deep=Math.max(...a.pts.map(p=>p.x*-fx-p.z*fz))+out;if(deep<5.6)continue
  const v=out-3.1,x=fx*v+fz*lat,z=fz*v-fx*lat;if(h%53===0){put('Skip',x,z,(b.turn+1)&3,{seed:h%4+1},{road:.3});continue}
  map.spots.push({x:+x.toFixed(2),z:+z.toFixed(2),yaw:+(Math.atan2(fx,fz)+(h>>8&1?Math.PI:0)).toFixed(4),mid:true,design:everyday[(h>>>9)%everyday.length],dress:1})}
 return {things:map.objects.length-n0,cars:map.spots.length,bins}
}
// Nothing may stand in a road. Homes there go, garden and all, and the end of
// the row is finished off; anything bigger is moved back until it is clear.
// Bare lawns in parks and between gardens get something to walk to: a pond, a
// bandstand, a maze, play things, flower gardens, tables, with paths and seats.
export function furnishGreens(map,{box}={}){
 const net=netOf(map),land=areaIndex(map),solid=ground(16),done={big:0,middling:0,small:0,edge:0}
 for(const b of map.buildings){const f=footprint(b);solid.add([f.x0-3,f.z0-3,f.x1+3,f.z1+3])}for(const o of map.objects){const r=roomOf(o.master,o.own,o.turn);solid.add([o.x+r[0]-1.2,o.z+r[1]-1.2,o.x+r[2]+1.2,o.z+r[3]+1.2])}
 const thing=(master,x,z,turn=0,own)=>{const o={id:'o'+map.next++,master,x:+x.toFixed(2),z:+z.toFixed(2),turn,...(own?{own}:{})};map.objects.push(o);const r=roomOf(master,o.own,turn);solid.add([x+r[0]-.6,z+r[1]-.6,x+r[2]+.6,z+r[3]+.6])}
 for(const v of [...land.list]){
  const s=size(v.a);if(v.a.plot||!['Park','Gardens','Playing field'].includes(v.a.use)||s<500||s>90000||/Castle|Tournament|Wood/i.test(v.a.name??'')||(v.a.pitch??19)<10||box&&!(v.x0<box[2]&&v.x1>box[0]&&v.z0<box[3]&&v.z1>box[1]))continue
  const q=2,nx=Math.ceil((v.x1-v.x0)/q),nz=Math.ceil((v.z1-v.z0)/q),open=(x,z,gap=2)=>land.at(x,z)===v&&!net.near(x,z,30).some(o=>o.d<o.r.t.band+gap)&&(!net.water||net.water.dry(x,z,4,0))&&!solid.hit([x-1,z-1,x+1,z+1])
  if(v.a.use==='Playing field'){
   // Round a pitch: seats, bins and lights along the edge.
   const p=v.a.pts;let k=hash(Math.round(v.x0+v.z0))>>>3;for(let i=0;i<p.length;i++){const a=p[i],b=p[(i+1)%p.length],l=Math.hypot(b.x-a.x,b.z-a.z),tx=(b.x-a.x)/l,tz=(b.z-a.z)/l;for(let u=9;u<l-6;u+=19){k++;for(const s of [1,-1]){const x=a.x+tx*u-tz*s*1.9,z=a.z+tz*u+tx*s*1.9;if(!open(x,z,1.4))continue;const n=['Street bench','Litter bin','Avenue lamp','Street bench','Notice board'][k%5];thing(n,x,z,toward(-tz*s,tx*s));done.edge++;break}}}
   continue}
  const grid=new Uint8Array(nx*nz);for(let j=0;j<nz;j++)for(let i=0;i<nx;i++)grid[j*nx+i]=open(v.x0+(i+.5)*q,v.z0+(j+.5)*q)?1:0
  const l=clearings(grid,nx,nz,q,v.x0,v.z0,{least:12,most:44,count:16});let n=0;for(const [a,b,c,d] of l){
   const W=c-a,H=d-b,x=(a+c)/2,z=(b+d)/2,k=hash(Math.round(a*3+b*7))>>>2,low=Math.min(W,H),flat=W>=H,at=(u,w)=>flat?[x+u,z+w]:[x+w,z+u],turn=t=>flat?t:(t+1)&3,L=Math.max(W,H),park=v.a.use==='Park';n++
   // Big parks keep some open lawn.
   if(s>9000&&n%4===0)continue
   const path=(u0,w0,u1,w1)=>{const [p,r]=at(u0,w0),[t,m]=at(u1,w1);addArea(map,'Path',[{x:Math.min(p,t),z:Math.min(r,m)},{x:Math.max(p,t),z:Math.min(r,m)},{x:Math.max(p,t),z:Math.max(r,m)},{x:Math.min(p,t),z:Math.max(r,m)}],{edge:'None'})},put=(m,u,w,t=0,own)=>thing(m,...at(u,w),turn(t),own),seat=(u,w,t)=>put('Street bench',u,w,t),beds=(u,w,i)=>put('Flower bed',u,w,0,{seed:(k+i)%5+1})
   if(low>=26){done.big++;const kind=(k+n)%6
    if(kind===0){put('Duck pond',0,0,0,{size:+Math.min(1.4,low/19).toFixed(1)});put('Ducks',2,1);put('Ducks',-2,-1,1,{seed:3});for(const e of [-1,1]){seat(e*(L/2-3),0,e>0?1:3);put('Weeping willow',e*(L/2-4.5),e*(low/2-4))}put('Litter bin',L/2-3,2.4)}
    else if(kind===1){path(-L/2+1,-1.3,L/2-1,1.3);path(-1.3,-low/2+1,1.3,low/2-1);put('Bandstand',0,0);for(const e of [-1,1])for(const w of [-1,1]){seat(e*6,w*6.5,w>0?0:2);beds(e*(L/2-4),w*3,e+w+2);put('Cherry',e*(L/2-5),w*(low/2-4))}}
    else if(kind===2){put('Hedge maze',0,0,0,{size:9});for(const e of [-1,1]){seat(e*(L/2-2.5),2,e>0?1:3);put('Bush',e*(L/2-3),-4,0,{seed:2})}put('Notice board',3,low/2-2,0,{title:'Hedge maze'})}
    else if(kind===3){for(const [m,u,w] of [['Swings',-7,-5],['Climbing frame',1,-5],['Slide',8,-4.5],['Seesaw',-7,3],['Roundabout',0,3.5],['Sandpit',7.5,4],['Climbing net',-1,9]])put(m,u,w);for(const e of [-1,1]){seat(e*4,low/2-1.5,2);seat(e*(L/2-2),0,e>0?1:3)}put('Litter bin',0,low/2-1.5)}
    else if(kind===4){path(-L/2+1,-1.3,L/2-1,1.3);path(-1.3,-low/2+1,1.3,low/2-1);put(['Fountain','Statue','Sculpture'][k%3],0,0,0,k%3?{seed:k%7+1}:undefined);for(const e of [-1,1])for(const w of [-1,1]){for(let i=0;i<3;i++)beds(e*(4+i*4),w*3,i+e+2);seat(e*5.5,w*5.2,w>0?0:2);put(['Topiary','Cherry'][k&1],e*(L/2-3.5),w*4.5,0,k&1?undefined:{seed:3})}}
    else{put('Bowling green',0,0,0,{w:20,l:20});for(const e of [-1,1]){seat(e*5,12.2,2);seat(e*5,-12.2,0)}put('Garden shed',L/2-3,-low/2+3);put('Litter bin',0,12.2)}
   }else if(low>=16){done.middling++;const kind=(k+n)%6
    if(kind===0){for(let i=-1;i<2;i++){put('Picnic table',i*5,-2,i&1);put('Picnic table',i*5+2.5,3)}put('Litter bin',0,.5);put('Cherry',-L/2+3,low/2-3);put('Barbecue',L/2-2.5,-low/2+2.5)}
    else if(kind===1&&park){put('Outdoor gym',0,0);seat(-3,low/2-1.5,2);put('Litter bin',2,low/2-1.5)}
    else if(kind===2){put('Pergola',0,-3);seat(0,-3.2,0);for(let i=-1;i<2;i++){beds(i*4,2,i+1);beds(i*4,5,i+3)}put('Bird bath',0,-.2);put('Bush',L/2-2.5,-low/2+2.5)}
    else if(kind===3){for(const e of [-1,1]){put('Chess table',e*3,0);put('Planter',e*7,0,0,{seed:k%5+1});seat(e*4,4,0)}put('Drinking fountain',0,-3.5);put('Silver birch',-L/2+3,-low/2+3)}
    else if(kind===4){put('Swings',-4,-2);put('Slide',2.5,-1);put('Seesaw',0,4);seat(-4,low/2-1.4,2);put('Litter bin',-1.6,low/2-1.4)}
    else{path(-L/2+.8,-1,L/2-.8,1);for(let u=-L/2+3,i=0;u<L/2-2;u+=4.4,i++){beds(u,2,i);if(i%2)seat(u,-1.9,2);else beds(u,-2.2,i+2);if(i%3===1)put('Cherry',u,5)}}
   }else{done.small++;for(let u=-L/2+2.5,i=0;u<L/2-2;u+=5,i++){const m=['Flower bed','Cherry','Street bench','Bush','Raised beds','Apple tree','Rockery'][(k+i)%7];put(m,u,(i%2?1:-1)*Math.min(2,low/8),0,/bench|Cherry|Apple/.test(m)?undefined:{seed:(k+i)%3+1})}}
  }}
 return done
}
// Two of the same thing in one spot become one, and bus stops and shelters turn
// to face the road they stand by.
export function tidy(map){
 const net=netOf(map),seen=new Set(),F=[[0,1],[1,0],[0,-1],[-1,0]];let twins=0,turned=0
 map.objects=map.objects.filter(o=>{const k=[o.master,o.x.toFixed(1),o.z.toFixed(1),o.y??''].join();if(seen.has(k)){twins++;return false}seen.add(k);return true})
 for(const o of map.objects)if(o.master==='Bus shelter'||o.master==='Bus stop'){const at=t=>{const v=net.look(o.x+F[t][0]*3,o.z+F[t][1]*3);return v.top?v.d:99},b=(o.turn+2)&3;if(at(b)<at(o.turn)-1){o.turn=b;turned++}}
 return {twins,turned}
}
// Last of all: nothing tall stands up through a bridge, and no car is parked
// inside something that was built round it later.
export function clearLast(map){
 const net=netOf(map),tall=/tree|Oak|Beech|birch|Cherry|Lime|Poplar|Willow|Pine|Plane|Maple|Chestnut|Palm|Scots/i,post=/lantern|lamp|light|pole|flood|sign|beacon|charger/i,n=map.objects.length,was=(map.cars?.length??0)+(map.spots?.length??0)
 map.objects=map.objects.filter(o=>{if(o.y!==undefined)return true;if(/goal|bench|table|hedge|fence/i.test(o.master)){const r=roomOf(o.master,o.own,o.turn);if(net.ends.some(e=>e.r.t.lanes.length&&Math.hypot(Math.max(o.x+r[0]-e.x,0,e.x-o.x-r[2]),Math.max(o.z+r[1]-e.z,0,e.z-o.z-r[3]))<e.R-.3))return false}const tree=tall.test(o.master),up=post.test(o.master);if(!tree&&!up)return true;const g=net.ground(o.x,o.z);return !net.near(o.x,o.z,24).some(q=>onDeck(q)&&q.y-g<(tree?11:7.5)&&q.d-q.r.t.band<(tree?1.9:.2))})
 const cells=new Map(),key=(x,z)=>Math.floor(x/40)+','+Math.floor(z/40);for(const o of map.objects){if(!/court|green|pool|square|park$|pitch|frame|pond|bandstand/i.test(o.master)||/Car park|Parking/.test(o.master))continue;const r=roomOf(o.master,o.own,o.turn),k=key(o.x,o.z);if(!cells.has(k))cells.set(k,[]);cells.get(k).push([o.x+r[0]-1,o.z+r[1]-1,o.x+r[2]+1,o.z+r[3]+1,o.master])}
 const free=s=>{for(let i=-1;i<2;i++)for(let j=-1;j<2;j++)for(const b of cells.get(key(s.x+i*40,s.z+j*40))??[])if(s.x>b[0]&&s.x<b[2]&&s.z>b[1]&&s.z<b[3]){if(process.env.WHY)console.log('car in',b[4],s.x,s.z);return false}return true}
 const land=areaIndex(map),lawn=/^(Gardens|Park|Path|Playing field|Churchyard|Allotments)$/;if(map.cars)map.cars=map.cars.filter(s=>free(s)&&!lawn.test(land.at(s.x,s.z)?.a.use??""));if(map.spots)map.spots=map.spots.filter(free)
 return {underBridges:n-map.objects.length,cars:was-(map.cars?.length??0)-(map.spots?.length??0)}
}
export function clearRoads(map){
 const net=netOf(map),over=(x,z)=>Math.min(9,...net.near(x,z,30).filter(o=>!onDeck(o)).map(o=>o.d-o.r.t.band)),worst=f=>{let m=9;for(let i=0;i<=6;i++)for(let j=0;j<=6;j++)m=Math.min(m,over(f.x0+(f.x1-f.x0)*i/6,f.z0+(f.z1-f.z0)*j/6));return m},gone=new Set(),moved=[]
 for(const b of map.buildings){if(worst(footprint(b))>-.9)continue
  const plot=map.areas.some(a=>a.plot===b.id);if(plot||homes.test(b.master)&&b.master!=='Farmhouse'){gone.add(b.id)
   const w=widthOf(b),across=b.turn%2?'z':'x';for(const o of map.buildings)if(o!==b&&!gone.has(o.id)&&o.master===b.master&&o.turn===b.turn&&Math.abs(Math.abs(o[across]-b[across])-w)<.3&&Math.abs(o[across==='x'?'z':'x']-b[across==='x'?'z':'x'])<.1&&endable(masterOf(o.master).spec)){const right=(o[across]<b[across])===(b.turn===0||b.turn===3),side=right?'Right':'Left',was=o.own?.ends;o.own={...o.own,ends:was&&was!==side&&was!=='None'?'Both':side}}
   continue}
  const from={x:b.x,z:b.z};let done=false;for(let d=1;d<16&&!done;d+=.5)for(const [ax,az] of [[1,0],[-1,0],[0,1],[0,-1]]){b.x=from.x+ax*d;b.z=from.z+az*d;const f=footprint(b);if(worst(f)>.3&&!map.buildings.some(o=>o!==b&&(g=>g.x0<f.x1&&g.x1>f.x0&&g.z0<f.z1&&g.z1>f.z0)(footprint(o)))){done=true;break}}
  if(!done){Object.assign(b,from);gone.add(b.id)}else moved.push(b.master)}
 map.buildings=map.buildings.filter(b=>!gone.has(b.id));map.areas=map.areas.filter(a=>!gone.has(a.plot))
 const n=map.objects.length;map.objects=map.objects.filter(o=>{if(gone.has(o.plot))return false;if(o.y!==undefined)return true;const r=roomOf(o.master,o.own,o.turn),mid=[(r[0]+r[2])/2,(r[1]+r[3])/2];return ![mid,[r[0],r[1]],[r[2],r[1]],[r[0],r[3]],[r[2],r[3]]].some(([u,v])=>net.near(o.x+u,o.z+v,24).some(q=>!onDeck(q)&&q.d<-.45))})
 return {homes:gone.size,moved:moved.length,things:n-map.objects.length}
}
// Vehicles cut corners. Whatever stands where one would pass is taken away.
export function clearLines(map){
 const net=netOf(map),line=drivingLines(net),n=map.objects.length
 map.objects=map.objects.filter(o=>{if(o.y!==undefined||line(o.x,o.z)>9)return true;const r=roomOf(o.master,o.own,o.turn),tree=/tree|Cherry|birch|Oak|Lime|Poplar|Willow/i.test(o.master),q=tree?[0,0,0,0]:r
  for(const [u,v] of [[(q[0]+q[2])/2,(q[1]+q[3])/2],[q[0],q[1]],[q[2],q[1]],[q[0],q[3]],[q[2],q[3]]])if(line(o.x+u,o.z+v,net.look(o.x+u,o.z+v).y)<1.75)return false;return true})
 return n-map.objects.length
}
// Yards are for work. Whatever is left bare in one is put to use by what stands
// round it: freight and lorries by the sheds, a planted court behind homes and
// shops, machines and bales on a farm.
const freight=/Industrial|Warehouse|warehouse|shed|Hangar|Power station|crane|Retail unit/,rural=/Barn|Cowshed|Farmhouse|Windmill/
export function fillYards(map,{least=260}={}){
 const net=netOf(map),land=areaIndex(map),solid=ground(16),near=ground(48),done={freight:0,court:0,farm:0,strip:0};map.spots??=[]
 for(const b of map.buildings){const f=footprint(b);solid.add([f.x0-3,f.z0-3,f.x1+3,f.z1+3]);near.add([f.x0-34,f.z0-34,f.x1+34,f.z1+34],b)}
 for(const o of map.objects){const r=roomOf(o.master,o.own,o.turn);solid.add([o.x+r[0]-1,o.z+r[1]-1,o.x+r[2]+1,o.z+r[3]+1,o.master])}
 for(const s of map.spots)solid.add([s.x-3,s.z-3,s.x+3,s.z+3]);for(const s of map.air?.stands??[])solid.add([s.x-34,s.z-34,s.x+34,s.z+34])
 const thing=(master,x,z,turn=0,own)=>map.objects.push({id:'o'+map.next++,master,x:+x.toFixed(2),z:+z.toFixed(2),turn,...(own?{own}:{})})
 const lorries=[19,5,24,19,4,5,19,18],van=(x,z,flat,k,list=everyday)=>map.spots.push({x:+x.toFixed(2),z:+z.toFixed(2),yaw:+((flat?Math.PI/2:0)+(k&1?Math.PI:0)).toFixed(4),mid:true,design:list[k%list.length]})
 for(const v of [...land.list]){
  if(v.a.use!=='Yard'||size(v.a)<least||v.a.open)continue
  const q=2,nx=Math.ceil((v.x1-v.x0)/q),nz=Math.ceil((v.z1-v.z0)/q),grid=new Uint8Array(nx*nz)
  for(let j=0;j<nz;j++)for(let i=0;i<nx;i++){const x=v.x0+(i+.5)*q,z=v.z0+(j+.5)*q;grid[j*nx+i]=land.at(x,z)===v&&!net.near(x,z,30).some(o=>o.d<o.r.t.band+2)&&(!net.water||net.water.dry(x,z,5,0))&&!solid.hit([x-1,z-1,x+1,z+1])?1:0}
  for(const [a,b,c,d] of clearings(grid,nx,nz,q,v.x0,v.z0,{least:8,most:40,count:80})){
   const W=c-a,H=d-b,x=(a+c)/2,z=(b+d)/2,k=hash(Math.round(a*3+b*7))>>>2;if(W*H<130)continue
   const by=near.hit([x-2,z-2,x+2,z+2]),round=by?[by]:map.buildings.filter(o=>Math.abs(o.x-x)<120&&Math.abs(o.z-z)<120),kind=round.filter(o=>freight.test(o.master)).length*2>round.length?'freight':by&&rural.test(by.master)?'farm':'court',flat=W>=H,L=flat?W:H,D=flat?H:W,at=(u,w)=>flat?[a+u,b+w]:[a+w,b+u],turn=t=>flat?t:(t+1)&3
   if(kind==='freight'){done.freight++
    // Stacks, then a lane, then what is being loaded, with a van or two.
    if(D>=18){for(let u=9;u<L-6;u+=14.4)for(let w=6;w<D-10;w+=22)thing('Container stack',...at(u,w),turn(0),{seed:(k+Math.round(u+w))%9+1});for(let u=4,i=0;u<L-3;u+=5.2,i++){const [X,Z]=at(u,D-4.5);if((k+i)%3===0)van(X,Z,!flat,k+i*3,lorries);else thing(['Loaded pallets','Skip','Delivery cages','Forklift','Loaded pallets'][(k+i)%5],X,Z,turn(i&3),(k+i)%5===3?undefined:{seed:(k+i)%5+1})}}
    else for(let u=4,i=0;u<L-3;u+=5.6,i++){const [X,Z]=at(u,D/2);if((k+i)%2)van(X,Z,!flat,k+i*5,lorries);else thing(['Loaded pallets','Skip','Loaded pallets','Delivery cages'][(k+i>>1)&3],X,Z,turn(i&3),{seed:(k+i)%5+1})}
   }else if(kind==='farm'){done.farm++;for(let u=5,i=0;u<L-4;u+=7.5,i++)for(let w=5,j=0;w<D-3.5;w+=9,j++)thing(['Farm trailer','Straw stack','Round bales','Tractor','Milk churns','Water trough'][(k+i+j*2)%6],...at(u,w),turn((i+j)&3),{seed:(k+i)%4+1})}
   else if(D>=13){done.court++
    const m=2,U=[a+m,b+m,c-m,d-m];addArea(map,'Gardens',[{x:U[0],z:U[1]},{x:U[2],z:U[1]},{x:U[2],z:U[3]},{x:U[0],z:U[3]}],{edge:['Hedge','None','Railings','Picket fence'][k&3],gates:[0,1,2,3].map(side=>({side,at:((side%2?H:W)-2*m)/2,wide:4}))})
    for(let u=6,i=0;u<L-5;u+=7,i++)for(const w of D>24?[5,D/2,D-5]:[5,D-5]){const n=(k+i*3+Math.round(w))%9;thing(['Cherry','Silver birch','Flower bed','Street tree','Picnic table','Apple tree','Bush','Flower bed','Cherry'][n],...at(u,w),turn(0),{seed:(k+i)%3+1})}
    thing('Street bench',...at(L/2,3.2),turn(2));thing('Litter bin',...at(L/2+3,3.2),0);thing('Cycle stand',...at(3,.9),turn(0))
   }else{done.strip++;for(let u=3,i=0;u<L-2;u+=4.6,i++){const [X,Z]=at(u,D/2),n=(k+i)%7;if(n===2&&D>=8)van(X,Z,!flat,k+i*3);else thing(['Refuse bins','Planter','','Delivery cages','Street tree','Bin bags','Planter'][n]||'Refuse bins',X,Z,turn(0),n===4?undefined:{seed:(k+i)%5+1})}}
  }}
 return done
}
// Paving that stops a step short of the pavement is carried on up to it.
export function closeGaps(map,reach=5){
 const net=netOf(map),land=areaIndex(map),paved=['Square','Yard','Car park','Drive','Path'];let made=0
 for(const r of net.roads)if(r.t.side==='pavement'&&!r.w.closed)for(const side of [1,-1]){
  let run=[],use;const done=()=>{if(run.length>1){addArea(map,use==='Car park'||use==='Drive'?'Yard':use,[...run.map(v=>v[0]),...run.map(v=>v[1]).reverse()].map(([x,z])=>({x:+x.toFixed(2),z:+z.toFixed(2)})),{edge:'None'});made++}run=[]}
  for(let s=1;s<r.length-1;s+=1.5){const p=along(r,s),at=o=>[p.x+side*p.tz*(r.t.half+r.t.band+o),p.z-side*p.tx*(r.t.half+r.t.band+o)],l=net.look(...at(.3));let o=.3;while(o<reach&&!land.at(...at(o)))o+=.2
   const u=land.at(...at(o))?.a.use;if(o<.4||o>=reach||l.top&&l.d<l.top.r.t.band||!paved.includes(u)){done();continue}if(use!==u)done();use=u;run.push([at(-.3),at(o+.3)])}
  done()}
 return made
}
// The largest clear rectangles in a grid of free squares.
export function clearings(grid,nx,nz,q,x0,z0,{least=13,most=60,count=40}={}){
 const up=new Int32Array(nx),out=[]
 for(let g=0;g<count;g++){let best=null;up.fill(0);for(let j=0;j<nz;j++){for(let i=0;i<nx;i++)up[i]=grid[j*nx+i]?up[i]+1:0;for(let i=0;i<nx;i++){let h=up[i];for(let k=i;k<nx&&h&&k-i<most/q;k++){h=Math.min(h,up[k],most/q);const a=(k-i+1)*h;if(Math.min(k-i+1,h)*q>=least&&(!best||a>best.a))best={a,i,k,j,h}}}}if(!best)break;for(let j=best.j-best.h+1;j<=best.j;j++)for(let i=best.i;i<=best.k;i++)grid[j*nx+i]=0;out.push([x0+best.i*q,z0+(best.j-best.h+1)*q,x0+(best.k+1)*q,z0+(best.j+1)*q])}
 return out
}
// Big bare paving becomes lawns with trees and seats round them, or, where it
// is too narrow for that, a line of trees and benches.
export function plantSquares(map,{least=700}={}){
 const net=netOf(map),land=areaIndex(map),solid=ground(16);let lawns=0,rows=0
 for(const b of map.buildings){const f=footprint(b);solid.add([f.x0-2.6,f.z0-2.6,f.x1+2.6,f.z1+2.6])}for(const o of map.objects){const r=roomOf(o.master,o.own,o.turn);solid.add([o.x+r[0]-1.1,o.z+r[1]-1.1,o.x+r[2]+1.1,o.z+r[3]+1.1])}
 const thing=(master,x,z,turn=0,own)=>map.objects.push({id:'o'+map.next++,master,x:+x.toFixed(2),z:+z.toFixed(2),turn,...(own?{own}:{})})
 for(const v of [...land.list]){
  if(v.a.use!=='Square'||size(v.a)<least||v.a.open)continue
  const q=2,nx=Math.ceil((v.x1-v.x0)/q),nz=Math.ceil((v.z1-v.z0)/q),grid=new Uint8Array(nx*nz)
  for(let j=0;j<nz;j++)for(let i=0;i<nx;i++){const x=v.x0+(i+.5)*q,z=v.z0+(j+.5)*q,o=net.near(x,z,30);grid[j*nx+i]=land.at(x,z)===v&&!o.some(o=>o.d<o.r.t.band+(o.r.w.bridge?3:1.4))&&(!net.water||net.water.dry(x,z,2.4,0))&&!solid.hit([x-1,z-1,x+1,z+1])?1:0}
  for(const [a,b,c,d] of clearings(grid,nx,nz,q,v.x0,v.z0,{least:8,most:44,count:60})){
   const W=c-a,H=d-b,x=(a+c)/2,z=(b+d)/2,k=hash(Math.round(a*3+b*7))>>>2;if(W*H<90)continue
   if(Math.min(W,H)>=15){lawns++
    const m=2.6,big=Math.min(W,H)>=27;addArea(map,'Gardens',[{x:a+m,z:b+m},{x:c-m,z:b+m},{x:c-m,z:d-m},{x:a+m,z:d-m}],{edge:k%3===0?'Railings':k%3===1?'Hedge':'None',gates:[0,1,2,3].map(side=>({side,at:((side%2?H:W)-2*m)/2,wide:4.4}))})
    if(big){for(const [p,r,s,t] of [[a+m-.2,z-1.4,c-m+.2,z+1.4],[x-1.4,b+m-.2,x+1.4,d-m+.2]])addArea(map,'Path',[{x:p,z:r},{x:s,z:r},{x:s,z:t},{x:p,z:t}],{edge:'None'});thing(['Fountain','Statue','Sculpture','Bandstand'][k%4],x,z,0,k%4===3?undefined:{seed:k%7+1})}
    for(let i=0,n=Math.floor((W-2*m-3)/6.4);i<=n;i++)for(const [zz,s] of [[b+m+2,0],[d-m-2,1]]){const X=a+m+1.6+(W-2*m-3.2)*(n?i/n:.5);if(Math.abs(X-x)<3)continue;thing((i+s)%3===1?'Flower bed':['Cherry','Silver birch','Street tree'][(k+i)%3],X,zz,(k+i)&3,(i+s)%3===1?{seed:(k+i)%5+1}:undefined)}
    for(let i=0,n=Math.floor((H-2*m-9)/7);i<=n;i++)for(const xx of [a+m+1.8,c-m-1.8]){const Z=b+m+4.5+(H-2*m-9)*(n?i/n:.5);if(Math.abs(Z-z)<3)continue;thing(i%2?'Flower bed':'Cherry',xx,Z,1,i%2?{seed:(k+i)%5+1}:undefined)}
    for(let X=a+6;X<c-5;X+=11){thing('Street bench',X,b+1.2,0);thing(k%2?'Litter bin':'Planter',X+3.4,b+1.2,0,k%2?undefined:{seed:k%5+1});thing('Street bench',X,d-1.2,2)}
    thing('Avenue lamp',a+1.1,b+1.1);thing('Avenue lamp',c-1.1,d-1.1)
   }else{rows++;const flat=W>=H,L=flat?W:H;for(let i=0,n=Math.max(1,Math.round(L/5));i<n;i++){const u=(i+.5)*L/n,X=flat?a+u:x,Z=flat?z:b+u,m=['Street tree','Street bench','Street tree','Planter','Street tree','Cycle stand','Street tree','Pavement cafe'][(k+i)%8];thing(m,X,Z,flat?(k&2):1+(k&2),['Planter','Pavement cafe'].includes(m)?{seed:(k+i)%5+1}:undefined)}}
  }}
 return {lawns,rows}
}
// The squares between the tall buildings. Each clear piece of paving is given a
// use: the one that fits and has been used least near by, so that no two
// neighbours match and nothing is left as an empty floor.
//   citySquares(map, [x0,z0,x1,z1], [[x,z,radius], …])   ground to leave alone
export function citySquares(map,[X0,Z0,X1,Z1]=[-30,-300,920,430],keep=[]){
 const net=netOf(map),land=areaIndex(map),solid=ground(16),placed=[],count={}
 for(const b of map.buildings){const f=footprint(b);if(f.x1>X0-20&&f.x0<X1+20&&f.z1>Z0-20&&f.z0<Z1+20)solid.add([f.x0-2.2,f.z0-2.2,f.x1+2.2,f.z1+2.2]);
  // The way to a tower's front door, and the one behind, stays open.
  if(/^(Glass|Stepped|Round|Spire) tower$/.test(b.master)){const x=(f.x0+f.x1)/2,z=(f.z0+f.z1)/2;solid.add(b.turn%2?[f.x0-7,z-4,f.x1+7,z+4]:[x-4,f.z0-7,x+4,f.z1+7])}}
 for(const o of map.objects){if(o.x<X0-20||o.x>X1+20||o.z<Z0-20||o.z>Z1+20)continue;const r=roomOf(o.master,o.own,o.turn);solid.add([o.x+r[0]-.6,o.z+r[1]-.6,o.x+r[2]+.6,o.z+r[3]+.6])}
 for(const [x,z,r] of keep)solid.add([x-r,z-r,x+r,z+r])
 const thing=(master,x,z,turn=0,own)=>{if(!masterOf(master))throw Error('No master called '+master);map.objects.push({id:'o'+map.next++,master,x:+x.toFixed(2),z:+z.toFixed(2),turn,...(own?{own}:{})})}
 // One rectangle, seen along its length: `set` puts a thing where there is room.
 const frame=([a,b,c,d],k)=>{const W=c-a,H=d-b,flat=W>=H,L=flat?W:H,D=flat?H:W,taken=[],q=(u,w)=>flat?[a+u,b+w]:[a+w,d-u],T=t=>flat?t&3:(t+1)&3
  const set=(m,u,w,t=0,own,gap=.25)=>{const [x,z]=q(u,w),r=roomOf(m,own,T(t)),v=[x+r[0],z+r[1],x+r[2],z+r[3]];if(v[0]<a-.05||v[1]<b-.05||v[2]>c+.05||v[3]>d+.05||taken.some(o=>v[0]<o[2]+gap&&v[2]>o[0]-gap&&v[1]<o[3]+gap&&v[3]>o[1]-gap))return false;taken.push(v);thing(m,x,z,T(t),own);if(m==='Parcel lockers'){const n=T(t),deep=n%2?r[2]-r[0]:r[3]-r[1],e=[[0,1],[1,0],[0,-1],[-1,0]][n];thing(m,x+e[0]*deep,z+e[1]*deep,(n+2)&3,own);taken.push(v.map((q,i)=>q+e[i%2]*deep))}return true}
  const area=(use,u0,w0,u1,w1,o)=>{const [x,z]=q(u0,w0),[X,Z]=q(u1,w1);addArea(map,use,[{x:Math.min(x,X),z:Math.min(z,Z)},{x:Math.max(x,X),z:Math.min(z,Z)},{x:Math.max(x,X),z:Math.max(z,Z)},{x:Math.min(x,X),z:Math.max(z,Z)}],{edge:'None',...o})}
  // Lamps, bins and seats round the rim, once the main thing is in.
  const rim=(l=['Street bench','Tree planter','Avenue lamp','Street bench','Litter bin'],step=3.4)=>{for(let u=1.8,i=0;u<L-1;u+=step,i++)for(const s of [0,1]){const m=l[(i+s*2+k)%l.length];if(m)set(m,u,s?D-1.6:1.6,s?0:2,m==='Tree planter'?{seed:(k+i)%6+1}:undefined)}}
  const ends=(...l)=>{for(const [i,u] of [2,L-2].entries())set(l[(k+i)%l.length],u,D/2,i?3:1)}
  return {W,H,L,D,q,T,k,set,area,rim,ends,flat}}
 const uses={
  // [least depth, least length, how it is laid out]
  garden:[14,18,g=>{const {L,D,k,set,area}=g,m=2.4;area('Gardens',m,m,L-m,D-m,{edge:['Hedge','Railings','None'][k%3],gates:[0,1,2,3].map(side=>({side,at:((side%2===(g.flat?0:1)?L:D)-2*m)/2,wide:4}))});if(D>18)area('Path',m-.2,D/2-1.3,L-m+.2,D/2+1.3);set(['Fountain','Statue','Rockery','Bird bath'][k%4],L/2,D/2,0,k%4?{seed:k%5+1}:undefined);for(let u=m+2,i=0;u<L-m-1;u+=3.6,i++)for(const w of [m+1.6,D-m-1.6])set(i%3===1?'Flower bed':i%3?'Bush':['Cherry','Silver birch','Beech'][(k+i)%3],u,w,0,{seed:(k+i)%3+1});for(let u=6,i=0;u<L-5;u+=6.5,i++){set('Street bench',u,D/2-2,0);set(i%2?'Avenue lamp':'Street bench',u+1.5,D/2+2,2)}}],
  water:[9,14,g=>{const {L,D,k,set}=g,l=Math.min(24,Math.floor(L-5)),w=D>15?5:3.5;set('Water steps',L/2,D/2,0,{l,w,seed:k%5+1});g.rim(['Tree planter','Street bench','Street bench','Avenue lamp']);g.ends('Coffee cart','Sculpture','Drinking fountain')}],
  market:[9,14,g=>{const {L,D,k,set}=g,rows=D>16?[3,D/2-1.7,D/2+1.7,D-3]:[D/2-1.6,D/2+1.6];for(let u=2.6,i=0;u<L-2;u+=3.9,i++)rows.forEach((w,j)=>set((i*2+j+k)%7===5?'Flower stall':(i+j+k)%6===4?'Fruit stand':'Market stall',u,w,j%2?0:2,{seed:(k+i*3+j)%5+1}));g.rim(['Litter bin','Street bench',null,'Street tree','Cycle stand'],4.4)}],
  stage:[15,15,g=>{const {L,D,k,set}=g,r=Math.min(11,Math.floor(Math.min(D*.62,L/2)*2-1)/2);set('Amphitheatre',L/2,r*.62+.8,0,{r,seed:k%3+1})||set('Amphitheatre',L/2,D*.45,0,{r:Math.min(r,7),seed:k%3+1});set('Glass cafe',4,D-3,0,{seed:k%6+1});set('Glass cafe',L-4,D-3,0,{seed:k%6+2});g.rim(['Tree planter','Avenue lamp','Street bench'],4)}],
  walk:[8,14,g=>{const {L,D,k,set}=g;set('Covered walk',L/2,D/2,0,{l:Math.min(30,Math.floor(L-2)),seed:k%3+1});g.rim(D>12?['Chess table','Tree planter','Pavement cafe','Tree planter']:['Flower bed','Street bench','Advert panel','Tree planter'],4)}],
  art:[9,9,g=>{const {L,D,k,set}=g;for(let u=L>26?L/4:L/2,i=0;u<L;u+=L/2,i++){set('Sculpture',u,D/2,0,{seed:(k+i*3)%7+1});if(L<=26)break}if(L>26)set('Big screen',L/2,D/2,k%2*2,{seed:k%4+1,w:Math.min(10,Math.floor(L/4)),h:5});for(let u=2.4;u<L-1.5;u+=5)set('Chess table',u,D/2,1);g.rim(['Tree planter','Street bench','Avenue lamp','Tree planter','Bistro tables'])}],
  taxis:[8,16,g=>{const {L,D,k,set,q,flat}=g;for(let u=4.5,i=0;u<L-3;u+=5.8,i++){const [x,z]=q(u,2.6);map.spots??=[];map.spots.push({x:+x.toFixed(2),z:+z.toFixed(2),yaw:flat?1.5708:0,mid:true,design:0})}set('Taxi rank sign',1.4,4.4,0);for(let u=3,i=0;u<L-2;u+=4.4,i++)set(['Bus shelter','Street bench','Newspaper stand','Tree planter','Telephone box'][(k+i)%5],u,6.4,2,(k+i)%5>1&&(k+i)%5<4?{seed:i%3+1}:undefined);if(D>10)for(let u=2.4,i=0;u<L-1.5;u+=4,i++)set(['Tree planter','Pavement cafe','Tree planter','Flower bed'][(k+i)%4],u,D-1.8,0,{seed:(k+i)%5+1})}],
  bikes:[7,10,g=>{const {L,D,k,set}=g;for(let u=2.2,i=0;u<L-1.6;u+=i%3?2.6:4.2,i++)set(i%3?'Cycle stand':'Hire bikes',u,1.9,i%3?1:0);set('Town map',L/2,D/2,0);if(k%3===0)set('Parcel lockers',L*.25,D-1.8,0);set('Drinking fountain',L*.6,D/2,0);for(let u=2.4,i=0;u<L-1.5;u+=3.6,i++)set(['Tree planter','Street bench','Coffee cart'][(k+i)%3],u,D-1.8,0,(k+i)%3!==1?{seed:(k+i)%5+1}:undefined)}],
  kiosks:[8,10,g=>{const {L,D,k,set}=g,l=['Glass cafe','Newspaper stand','Flower stall','Ice cream kiosk','Coffee cart','Glass cafe','Telephone box'];for(let u=4,i=0;u<L-2;u+=7.4,i++)set(l[(k+i)%7],u,3,0,(k+i)%7===6||(k+i)%7===3?undefined:{seed:(k+i)%6+1});for(let u=2,i=0;u<L-1.4;u+=4.2,i++)set(['Pavement cafe','Tree planter','Bistro tables','Pavement cafe'][(k+i)%4],u,D-1.9,0,{seed:(k+i)%5+1});for(let u=4;u<L-2;u+=6)set('Garden table',u,D/2+1,0,{seed:k%5+1})}],
  court:[17,28,g=>{const {L,D,k,set}=g;set(k%2?'Basketball court':'Tennis court',L/2,D/2,1,{seed:k%3+1});set('Outdoor gym',4,D/2,0);set('Climbing net',L-4,D/2,0);g.rim(['Street bench','Tree planter','Litter bin','Tree planter'])}],
  orchard:[10,12,g=>{const {L,D,k,set}=g;set('Pergola',L/2,D/2,0,{w:Math.min(10,Math.floor(L*.4)),seed:k%2+1});for(let u=2.4,i=0;u<L-2;u+=3.7,i++)for(const w of [2,D-2])set(['Raised beds','Tree planter','Garden table','Tree planter','Flower bed'][(k+i+(w>2?2:0))%5],u,w,0,{seed:(k+i)%5+1});g.ends('Notice board','Bird bath')}]
 }
 // Room for a building: small offices or a food hall in the largest gaps.
 let houses=0;const lots=[['City offices',18,6],['Corner pub',0,0],['City offices',22,8],['City offices',20,5]]
 const strips=[['Tree planter','Street bench','Flower bed','Street bench'],['Cycle stand','Tree planter','Hire bikes','Advert panel'],['Flower bed','Avenue lamp','Tree planter','Chess table'],['Pavement cafe','Tree planter','Coffee cart','Bistro tables'],['Water steps','Street bench','Tree planter'],['Covered walk','Tree planter','Street bench'],['Newspaper stand','Street tree','Town map','Tree planter','Drinking fountain'],['Sculpture','Tree planter','Street bench']]
 const names=Object.keys(uses),most={bikes:18,kiosks:26,stage:5,court:7,taxis:9,art:16,water:16,market:16};let nth=0
 for(const v of [...land.list]){
  if(v.a.use!=='Square'||v.a.open||v.x1<X0||v.x0>X1||v.z1<Z0||v.z0>Z1)continue
  const q=1.5,x0=Math.max(X0,v.x0),z0=Math.max(Z0,v.z0),nx=Math.ceil((Math.min(X1,v.x1)-x0)/q),nz=Math.ceil((Math.min(Z1,v.z1)-z0)/q);if(nx<3||nz<3)continue;const grid=new Uint8Array(nx*nz)
  for(let j=0;j<nz;j++)for(let i=0;i<nx;i++){const x=x0+(i+.5)*q,z=z0+(j+.5)*q;grid[j*nx+i]=land.at(x,z)===v&&!net.near(x,z,30).some(o=>o.d<o.r.t.band+(o.r.w.bridge?3:1.2))&&(!net.water||net.water.dry(x,z,2.4,0))&&!solid.hit([x-.7,z-.7,x+.7,z+.7])?1:0}
  for(const c of clearings(grid,nx,nz,q,x0,z0,{least:4.5,most:33,count:120})){
   // A walk is left along each side.
   const r=[c[0]+.7,c[1]+.7,c[2]-.7,c[3]-.7],k=hash(Math.round(r[0]*3+r[1]*7))>>>2,g=frame(r,k),X=(r[0]+r[2])/2,Z=(r[1]+r[3])/2;if(g.W*g.H<14)continue
   if(g.D>=19&&g.L>=26&&houses<14&&houses*5<=nth){const [m,w,fl]=lots[houses%lots.length],turn=g.flat?(k%2?0:2):(k%2?1:3),b={master:m,x:0,z:0,turn,own:w?{width:w,floors:fl,seed:k%3,scheme:[3,4,16,25,21][k%5],title:['Marine House','Cornhill','Ledger','Gresham','Old Mint','Fenchurch','Trinity'][houses%7]}:{title:['The Ledger','The Jamaica','The Counting House','The Ship'][houses%4]}},f=footprint(b);if(f.x1-f.x0<g.W-5&&f.z1-f.z0<g.H-3){b.x=+(X-(f.x0+f.x1)/2).toFixed(2);b.z=+(Z-(f.z0+f.z1)/2).toFixed(2);b.id='b'+map.next++;map.buildings.push(b);houses++;nth++;const e=footprint(b);for(const s of g.flat?[[r[0],r[1],e.x0-1,r[3]],[e.x1+1,r[1],r[2],r[3]]]:[[r[0],r[1],r[2],e.z0-1],[r[0],e.z1+1,r[2],r[3]]])if(s[2]-s[0]>3&&s[3]-s[1]>3)line(frame(s,k+3),k);continue}}
   const fits=names.filter(n=>g.D>=uses[n][0]&&g.L>=uses[n][1]&&!(count[n]>=most[n])),score=n=>(count[n]??0)*30+placed.reduce((a,p)=>a+(p.n===n?Math.max(0,170-Math.hypot(p.x-X,p.z-Z)):0),0)+(hash(k+n.length*31)%9)-(uses[n][0]>=14?25:0)
   if(!fits.length){line(g,k+nth++);continue}
   const n=fits.reduce((a,b)=>score(b)<score(a)?b:a);uses[n][2](g);count[n]=(count[n]??0)+1;placed.push({n,x:X,z:Z});nth++
  }}
 function line(g,k){const l=strips[k%strips.length],{L,D,set}=g;for(let u=1.6,i=0;u<L-1;i++){const m=l[i%l.length],own=m==='Water steps'?{l:Math.max(6,Math.min(12,Math.floor(L/2))),w:3,seed:k%5+1}:m==='Covered walk'?{l:Math.max(6,Math.min(18,Math.floor(L/2))),seed:k%3+1}:/planter|Flower|cafe|cart|tables|stand|Sculpt/.test(m)&&m!=='Cycle stand'?{seed:(k+i)%5+1}:undefined,b=roomOf(m,own,g.T(0)),wide=g.flat?b[2]-b[0]:b[3]-b[1];set(m,u+wide/2-.9,D/2,m==='Street bench'?(i&2):0,own);u+=wide+(m==='Tree planter'?.7:1.1)}}
 return {...count,houses,lines:nth-placed.length-houses,placed}
}
