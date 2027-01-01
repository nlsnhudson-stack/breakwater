// The British map, laid out by hand. Run it to build the map afresh:
//   node tools/british-map.mjs            the whole region
// Distances are metres from the middle of the city. x runs east and z south.
import fs from 'node:fs'
import '../store.mjs'
import {access,corners,districts as reviewDistricts} from './map-review.mjs'
import {newMap} from '../maps.mjs'
import {link,interchange,addRoundabout,netOf} from '../wayedit.mjs'
import {hash} from '../bell-frame.mjs'
import {inside} from '../areas.mjs'
import {ashworth} from './town-ashworth.mjs'
import {water,port,beach,ships,portLand,beachLand} from './coast.mjs'
import {sandhaven,roads as sandhavenRoads} from './town-sandhaven.mjs'
import {harrowby,roads as harrowbyRoads} from './town-harrowby.mjs'
import {roads as cityRoads,centre,cityLand} from './city.mjs'
import {districts} from './city-districts.mjs'
import {estates} from './city-estates.mjs'
import {shoppingLand,roads as shoppingRoads,shopping} from './shopping.mjs'
import {growth,growthRoads} from './growth.mjs'
import {airport,roads as airportRoads} from './airport.mjs'
import {tidy,furnishGreens,finishEnds,dressStreets,plantSquares,citySquares,closeGaps,clearRoads,clearLast,clearLines,fillYards} from '../dressing.mjs'
import {lanes,villages,farms} from './rural.mjs'
import {specOf,masterOf} from '../masters.mjs'
import {railway,clearRail,clearStairs,dressStairs} from './railway.mjs'
import {poles,pylons} from '../wires.mjs'
import {fashions} from '../facades.mjs'
import {shipTable,shipClashes} from '../ships.mjs'
import {waterOf} from '../water.mjs'
import {addBridge,joinUp} from '../wayedit.mjs'
// Where a town stands or will stand. Farmland stops at its edge.
export const towns={
 port:portLand,beach:beachLand,city:cityLand,shopping:shoppingLand
}
// Fields between the lanes: a patchwork of uneven squares, some split in two or
// four. High ground is grazed behind stone walls; low ground is ploughed.
export function country(m,{x0=-4300,x1=4300,z0=-4450,z1=2650,pitch=265}={}){
 const nx=Math.round((x1-x0)/pitch),nz=Math.round((z1-z0)/pitch),h=(i,j,k)=>hash(i*7919+j*104729+k*31+5)%1000/1000,mid=(p,q,t=.5)=>[p[0]+(q[0]-p[0])*t,p[1]+(q[1]-p[1])*t]
 const at=(i,j)=>[Math.round(x0+(i+(i&&i<nx?(h(i,j,1)-.5)*.62:0))*(x1-x0)/nx),Math.round(z0+(j+(j&&j<nz?(h(i,j,2)-.5)*.62:0))*(z1-z0)/nz)]
 for(let i=0;i<nx;i++)for(let j=0;j<nz;j++){
  const q=[at(i,j),at(i+1,j),at(i+1,j+1),at(i,j+1)],k=h(i,j,3),t=.38+.24*h(i,j,4);let parts=[q]
  if(k<.36){const a=mid(q[0],q[1],t),b=mid(q[3],q[2],1-t);parts=[[q[0],a,b,q[3]],[a,q[1],q[2],b]]}
  else if(k<.7){const a=mid(q[1],q[2],t),b=mid(q[0],q[3],1-t);parts=[[q[0],q[1],a,b],[b,a,q[2],q[3]]]}
  else if(k<.86){const a=mid(q[0],q[1],t),b=mid(q[3],q[2],t),c=mid(a,b,.5),d=mid(q[1],q[2],.5);parts=[[q[0],a,b,q[3]],[a,q[1],d,c],[c,d,q[2],b]]}
  parts.forEach((p,n)=>{
   const c=p.reduce((s,v)=>[s[0]+v[0]/p.length,s[1]+v[1]/p.length],[0,0]);if(Object.values(towns).some(t=>inside(t.map(([x,z])=>({x,z})),...c)))return
   const high=c[1]<-3050||Math.abs(c[0])>3500&&c[1]<-500,r=h(i*3+n,j,7),list=high?['Pasture',.5,'Meadow',.62,'Pine wood',.76,'Wood',.82,'Barley',.92,'Pasture',1]:['Pasture',.24,'Wheat',.45,'Barley',.55,'Ploughed',.66,'Rapeseed',.77,'Meadow',.86,'Wood',.94,'Orchard',.965,'Pasture',1]
   let use;for(let k=0;k<list.length;k+=2)if(r<=list[k+1]){use=list[k];break}
   m.areas.push({id:'a'+m.next++,use,...(high&&!/wood/i.test(use)?{edge:'Stone wall'}:{}),pts:p.map(([x,z])=>({x:Math.round(x),z:Math.round(z)}))})
  })
 }
}
export function region(){
 const m=newMap('British map');m.traffic=60;m.ways=[];m.hills=[];m.areas=[];water(m)
 const hill=(x,z,rx,rz,h,turn=0,flat)=>m.hills.push({id:'h'+m.next++,x,z,rx,rz,h,...(turn?{turn}:{}),...(flat?{flat}:{})})
 // ---- Hills: high in the north, gentle in the middle, flat by the sea
 hill(60,-2920,620,560,58,0,.22)
 for(const [x,z,rx,rz,h,t] of [[-3900,-3900,900,600,46,.3],[-2500,-3800,700,520,30,-.2],[-700,-3850,650,480,34,.5],[1100,-3950,700,520,36,-.4],[3300,-3900,900,560,48,.2],[4000,-3050,560,620,38],
  [-3850,-1150,620,480,24,.4],[-2900,-900,480,400,14],[3000,-1450,560,420,22,-.3],[3900,-500,500,640,28],[2900,700,460,520,15,.2],[3950,1500,520,460,20],[-3800,1150,560,460,20,-.3],[-2850,1500,460,520,13],[-3900,2500,540,400,14],
  [-1300,-2450,520,420,20,.6],[1150,-2050,480,380,17]])hill(x,z,rx,rz,h,t)
 // ---- Motorways
 const M1=link(m,'Motorway',[{x:1950,z:-4440},{x:1980,z:-3300},{x:2010,z:-2300},{x:2040,z:-1350},{x:2045,z:-300},{x:2030,z:300},{x:1990,z:1100},{x:2070,z:1760},{x:2330,z:2210}],{name:'M1'})
 const M2=link(m,'Motorway',[{x:1860,z:-1350},{x:900,z:-1350},{x:0,z:-1360},{x:-900,z:-1350},{x:-1640,z:-1320},{x:-1985,z:-1010},{x:-2060,z:-400},{x:-2060,z:300},{x:-2000,z:1100},{x:-1860,z:1700},{x:-1690,z:2100}],{name:'M2'})
 const J={}
 J.north=interchange(m,M1,1965,-3750);J.market=interchange(m,M1,2005,-2470);J.cross=interchange(m,M1,2040,-1350,{gap:150});J.east=interchange(m,M1,2038,150)
 J.castle=interchange(m,M2,0,-1360);J.small=interchange(m,M2,-1420,-1335);J.west=interchange(m,M2,-2062,40);J.south=interchange(m,M2,-1950,1330)
 // The link motorway ends at the big junction on the M1.
 const west=J.cross.left.x<J.cross.right.x?J.cross.left:J.cross.right;M2.pts[0]=(p=>({x:p.x,z:p.z}))(link(m,'Track',[west,{x:1700,z:-1350}]).pts[0]);m.ways.pop()
 const of=(j,k)=>{const {left:a,right:b}=J[j];return {n:a.z<b.z?a:b,s:a.z<b.z?b:a,w:a.x<b.x?a:b,e:a.x<b.x?b:a}[k]}
 const road=(type,name,...pts)=>link(m,type,pts,name?{name}:undefined),ring=(x,z,r=22)=>{const w={id:'w'+m.next++,type:'Roundabout',closed:true,x,z,pts:[{x:x+r,z},{x:x-r,z}]};m.ways.push(w);return w}
 // ---- Where the towns begin
 const seaside=ring(2430,2330,30),docks=ring(-1620,2230,28);M1.pts.push({x:0,z:0});M1.pts.splice(-1,1);
 const end=(w,r)=>{const l=w.pts.at(-1),R=Math.hypot(r.pts[0].x-r.x,r.pts[0].z-r.z),d=Math.hypot(l.x-r.x,l.z-r.z),p={x:+(r.x+(l.x-r.x)*R/d).toFixed(2),z:+(r.z+(l.z-r.z)*R/d).toFixed(2)};w.pts[w.pts.length-1]=p;r.pts.push({...p})};end(M1,seaside);end(M2,docks);addBridge(m,M2,{style:'Beam',up:4.6,grade:.04})
 const cityN=ring(0,-960,26),cityE=ring(1440,150,26),cityW=ring(-1440,60,26),cityS=ring(-330,1290,26),small=ring(-2480,-2650,20),market=ring(2480,-2460,20)
 road('Main road','City Road',of('castle','s'),{x:0,z:-1100},cityN);road('Main road','Eastern Avenue',of('east','w'),{x:1700,z:150},cityE);road('Main road','Western Avenue',of('west','e'),{x:-1700,z:50},cityW)
 road('Main road','Castle Road',of('castle','n'),{x:20,z:-1750},{x:-60,z:-2100},{x:40,z:-2290})
 road('Main road','Abbey Road',of('small','n'),{x:-1560,z:-1700},{x:-1960,z:-2200},small);road('Main road','Market Road',of('market','e'),{x:2300,z:-2480},market)
 road('Main road','Dock Road',docks,{x:-1500,z:2110},{x:-1100,z:1990},{x:-600,z:1660},cityS);road('Main road','Coast Road',seaside,{x:1900,z:2290},{x:1300,z:2050},{x:760,z:1720},{x:560,z:1330})
 // ---- Over the river
 addBridge(m,road('Dual carriageway','Estuary Way',docks,{x:-1300,z:2226},{x:-900,z:2190},{x:-430,z:2130},{x:100,z:2100},{x:700,z:2090},{x:1300,z:2050}),{style:'Suspension',up:19,grade:.055})
 addBridge(m,road('Main road','Ferry Road',cityS,{x:-100,z:1300},{x:300,z:1320},{x:560,z:1330}),{style:'Truss',up:5})
 addBridge(m,road('Main road','Priory Road',{x:-2291,z:-2816},{x:-2200,z:-2826},{x:-2040,z:-2790},{x:-1800,z:-2720},{x:-1500,z:-2700},{x:-1050,z:-2560},{x:-640,z:-2500},{x:-280,z:-2440},{x:-160,z:-2440}),{style:'Stone',up:3.4,grade:.05})
 // ---- Country lanes between the villages and the farms
 road('Country lane','Mill Lane',of('north','w'),{x:1500,z:-3790},{x:1160,z:-3740});road('Country lane','Mill Lane',{x:840,z:-3740},{x:640,z:-3420},{x:330,z:-3090})
 road('Country lane','Tithe Lane',small,{x:-2620,z:-2250},{x:-2540,z:-1900},{x:-3440,z:-1590},{x:-3890,z:-1150},{x:-3900,z:-930});road('Country lane','Marsh Lane',of('south','w'),{x:-2400,z:1470},{x:-2900,z:1590},{x:-3440,z:1790},{x:-3160,z:2200},{x:-2965,z:2480})
 road('Country lane','Holly Lane',of('east','e'),{x:2500,z:190},{x:3100,z:20},{x:3740,z:-300},{x:3800,z:-800},{x:3900,z:-1205});road('Country lane','Orchard Lane',{x:3740,z:-300},{x:3640,z:250},{x:3450,z:705})
 airportRoads(m,of('west','w'));shoppingRoads(m,cityN)
 lanes(m,road,{market,seaside,of});sandhavenRoads(m);harrowbyRoads(m);cityRoads(m);growthRoads(m);country(m);farms(m);villages(m);ashworth(m);sandhaven(m);harrowby(m);centre(m);districts(m);const E=estates(m);airport(m);shopping(m);const N=growth(m);if(process.env.SHOW)console.log([...E,...N].map(([n,c,l])=>n+' '+c+' homes, spare '+l.length+': '+l.slice(0,9).map(r=>r.map(Math.round).join(' ')).join(' | ')).join('\n'));port(m,{ring:docks});beach(m);ships(m);const R=railway(m)
 joinUp(m);const C=clearRoads(m),K=clearRail(m,R);closeGaps(m);const Q=citySquares(m,undefined,[[870,-222,16],[870,-249,14],[870,-194,14],[870,170,14],[870,225,14],[1188,-180,30],[1188,237,30]]),P=plantSquares(m),V=furnishGreens(m);if(process.env.SHOW)console.log('greens',V);const F=finishEnds(m),D=dressStreets(m),Y=fillYards(m),W=poles(m),G=pylons(m,{along:'x',at:-1640,from:-4200,to:4200})+pylons(m,{along:'z',at:1700,from:-1520,to:1980}),L=clearLines(m),U=clearStairs(m)-dressStairs(m),Z=clearLast(m);tidy(m);if(process.env.SHOW)console.log('dressing',JSON.stringify({squares:{...Q,placed:undefined},ends:F,cleared:C,rail:K,...P,...D,yards:Y,wires:W,pylons:G,corners:L,stairs:U,last:Z}))
 m.start={x:-86,z:49,yaw:0}
 // A few designs of each house are enough beside their colours and coats; more
 // would only make the map file bigger. The numbers are those in facades.mjs.
 for(const b of m.buildings){const n=fashions[b.master]?.length??(/thatched|Barn|Cowshed/i.test(b.master)?2:0);if(n&&b.own?.seed!==undefined)b.own.seed=1+hash(b.own.seed*131+Math.round(b.x*1.7)+Math.round(b.z*2.3))%n}
 access(m);reviewDistricts(m);corners(m)
 return m
}
if(process.argv[1]?.endsWith('british-map.mjs')){
 const m=region(),n=netOf(m);console.log(m.ways.length,'roads',(n.roads.reduce((a,r)=>a+r.length,0)/1000).toFixed(1)+' km','joins',n.nodes.length,'loose ends',n.ends.map(e=>(e.r.w.name??e.r.w.type)+' '+Math.round(e.x)+','+Math.round(e.z)).join('; '))
 const wrong=new Set();for(const b of [...m.buildings,...m.objects])try{if(!masterOf(b.master))throw Error('no such master');specOf(b)}catch(e){wrong.add(b.master+' '+JSON.stringify(b.own)+': '+e.message)}if(wrong.size){console.log([...wrong].join('\n'));process.exit(1)}
 const meet=shipClashes(shipTable(m,waterOf(m)));if(meet.length)throw Error(meet.join('; ')) // stops here if a ship would run aground, or into another
 if(process.argv[2])fs.writeFileSync(process.argv[2],JSON.stringify(m))
}
