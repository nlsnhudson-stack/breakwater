// The railway from Ashworth through the city to the docks, and the Circle line
// under the middle of the city. x is east, z south, from the city centre.
import {layout,walls} from './layout.mjs'
import {block} from './block.mjs'
import {pub,office,hotel,cell} from './city.mjs'
import {lockups} from './city-estates.mjs'
import {netOf} from '../wayedit.mjs'
import {footprint} from '../maps.mjs'
import {tubeLandings,isRail} from '../railway.mjs'
import {hash} from '../bell-frame.mjs'
const X=-1000 // where the line runs through the city
export function railway(m){
 const T=layout(m),{rect,poly,thing,house,homes,shops,road,line}=T,keep=new Set(),mine=b=>(keep.add(b.id),b)
 // ---- The line, seven metres up on brick arches all the way through the city
 const pts=[[-2266,-2545],[-2178,-2545],[-2090,-2545],[-1880,-2512],[-1650,-2400],[-1430,-2205],[-1240,-1965],[-1115,-1765],[-1014,-1440,7],[X,-1260,7],[X,-1000,7],[X,-640,7],[X,-300,7],[X,-130,7],[X,8,7],[X,180,7],[X,330,7],[-998,430,7],[-972,545,7],[-938,655,7],[-927.5,760,7],[-927.5,900,7],[-938,1100,7],[-965,1400,7],[-988,1680,7],[X,1860,7],[X,1980,7],[X,2084,7],[X,2172,7]]
 const way={id:'w'+m.next++,type:'Railway',name:'Albion Line',pts:pts.map(([x,z,up])=>({x,z,...(up?{up}:{})})),bridge:{style:'Viaduct'},trains:{cars:4,speed:30},stations:[
  {name:'Ashworth',x:-2222,z:-2545,len:88,end:true,front:5},
  {name:'Albion Central',x:X,z:-36,len:88,half:13,shed:true,stairs:[{side:1,at:25.5,dir:1},{side:-1,at:25.5,dir:1},{side:-1,at:-25.5,dir:-1}]},
  {name:'Albion Docks',x:X,z:2128,len:88,end:true,bridge:46,stairs:[{side:1,at:8,dir:-1}]}]}
 m.ways.push(way)
 // ---- Under the centre: six stations round the middle of the city
 m.tubes=[{name:'Circle line',x0:-935.625,z0:-245.625,x1:224.625,z1:340.125,r:70,deep:9,speed:17,trains:2,stations:[
  {name:'Albion Central',x:-935.625,z:-40.5},{name:'Sloane Square',x:-400.5,z:-245.625},{name:'Bank',x:-84,z:-245.625},{name:'Threadneedle',x:224.625,z:-115.5,doors:[1]},{name:'Temple',x:-84,z:340.125},{name:'Royal Park',x:-700.5,z:340.125}]}]
 // ---- Ashworth station, at the end of Mill Road
 rect('Yard',-2280.5,-2556,-2170,-2533.6,{name:'Ashworth station',open:true,edge:'None'});rect('Square',-2280.5,-2562,-2262,-2528,{open:true,edge:'None'});mine(house('Country station',-2280.5,-2545,3,{title:'Ashworth',width:18}))
 rect('Car park',-2280.5,-2590,-2196,-2562,{name:'Station car park',edge:'Hedge'});rect('Allotments',-2262,-2532,-2198,-2502);for(const z of [-2558,-2531])thing('Planter',-2278,z,0,{seed:3});thing('Telephone box',-2279,-2560.4,3);thing('Cycle stand',-2270,-2531,0);thing('Cycle stand',-2266,-2531,0);thing('Post box',-2279,-2529.6,3)
 // ---- Albion Central: hall, train shed, courtyard, bus station and the block round it
 rect('Yard',-1045.65,-292.8,-887.2,49.4,{edge:'None',name:'Station yard'})
 const buses={draw:([x0,z0,x1,z1],cx,cz)=>{rect('Yard',x0,z0,x1,z1,{open:true,name:'Bus station'});for(let x=x0+9,i=0;x<x1-6;x+=13,i++){rect('Square',x-1.7,z0+9,x+1.7,z1-9,{open:true,edge:'None'});for(let z=z0+15,k=0;z<z1-12;z+=13.5,k++){thing('Bus shelter',x,z,1);thing(k%2?'Litter bin':'Street bench',x,z+5.4,1);if((i+k)%3!==1)m.spots.push({x:+(x+4.2).toFixed(2),z:+z.toFixed(2),yaw:k%2?Math.PI:0,mid:true,design:[8,8,9,10][(i*3+k)%4]})}thing('Street lantern',x,z0+10.4,1);thing('Street lantern',x,z1-10.4,1)}}}
 m.spots??=[]
 block(T,[-981,-292.45,-887.55,-92],{seed:241,base:'Yard',n:[hotel('Great Northern',44,6,1),office('Rail House',34,7,3)],e:['Greggs','Boots','Newsagent','Costa',pub('Flying Scotsman'),'Subway','Specsavers','Barber','Pizza','Bakery','Phones','Launderette','Cafe','Travel Agent',{b:'City offices',own:{title:'Parcels Office',width:30,floors:5,seed:6},pad:1}],mid:buses})
 block(T,[-917,-92,-887.55,49],{seed:243,base:'Square',s:[pub('The Station Tap')],e:['WHSmith','Pret','Upper Crust','Burger King','Bookmaker','Records','Florist','Chippy','Pharmacy','Dry Cleaner',hotel('Euston Hotel',32,5,16)]})
 rect('Square',-983,-92,-917.4,13,{open:true,edge:'None',name:'Station Court'});rect('Square',-984,12,-917,49.4,{open:true,edge:'None'})
 mine(house('Railway station',-952,43,0,{title:'Albion Central',width:62}));mine(house('Train shed',X,8,0,{width:28}));rect('Yard',-1020,-84,-983,14,{open:true,edge:'None'})
 for(let z=-84;z<8;z+=15){thing('Street tree',-975,z);thing('Planter',-975,z+5,0,{seed:hash(z+200)%5+1});thing('Street bench',-973.4,z+9.4,1);thing('Avenue lamp',-962,z+4);thing('Street tree',-924,z);thing('Avenue lamp',-924,z+7)}
 for(let z=-80;z<-4;z+=6.2)m.spots.push({x:-969.5,z,yaw:0,mid:true,design:7});thing('Taxi rank sign',-971.4,-2,1);thing('Statue',-952,-40,0,{seed:2});for(const [x,z,t] of [[-956,-40,3],[-948,-40,1],[-952,-44,2],[-952,-36,0]])thing('Street bench',x,z,t);for(const z of [-72,-58,-20,-8])thing('Planter',-950,z,0,{seed:4});thing('Ice cream kiosk',-945,-70,1);thing('Newspaper stand',-946,-10,1);thing('Cycle stand',-960,-84,0);thing('Cycle stand',-954,-84,0);thing('Cycle stand',-948,-84,0)
 for(const x of [-978,-966,-938,-926]){thing('Planter',x,46.6,0,{seed:2});thing('Bollard',x+3,47.6);thing('Bollard',x+5.4,47.6)}
 rect('Car park',-1045.65,-150,-1019,40,{name:'Station car park',full:80,edge:'None'});rect('Drive',-1036,40,-1029,49.4,{edge:'None'});for(const z of [-130,-90,-50,-10,28])thing('Street lantern',-1019.6,z,3);lockups(T,-1045,-292,-1027.6,-154,3)
 // ---- Along the arches: garages, works, courts and allotments
 const strip=(z0,z1,k)=>{rect('Yard',-1024.5,z0,-975.6,z1,{edge:'None'});if(k&1)lockups(T,-1024,z0+9,-1008.5,z1-9,k);else rect('Allotments',-1024,z0+5,-1009,z1-5,{edge:'Hedge'});if(k&2)lockups(T,-991.5,z0+9,-976,z1-9,k+1);else rect('Gardens',-990,z0+5,-977,z1-5,{edge:'Railings'});if(!(k&2))for(let z=z0+11,i=0;z<z1-8;z+=7.4,i++)thing(['Cherry','Flower bed','Street bench','Silver birch'][i&3],-983.5,z,i&3,(i&3)===1?{seed:i%5+1}:undefined)}
 strip(-592.4,-450,1);strip(-450,-307.6,2);strip(71,172.4,3);strip(187.6,300,0);strip(300,412.4,1);rect('Yard',-1052,427.6,-975.6,642.4,{edge:'None',name:'Arch Works'});rect('Allotments',-1046,560,-1006,636,{edge:'Hedge'})
 for(let i=0;i<5;i++)house('Industrial unit',-1004-i*6,446+i*22,1,{title:['Tiles','Upholstery','Signs','Bikes','Coachworks'][i],width:20,seed:i+3});m.buildings.splice(-5).forEach((b,i)=>{b.x=-1018;b.z=446+i*22;m.buildings.push(b)})
 // ---- Albion Docks: the end of the line, with a bridge to the dockside
 const dz=T.on('Dock Road','x',-915,2600)[1];road('Street','Station Approach',[-915,dz],[-915,dz+60],[-915,2060],[-915,2160]);const w=-915-7.55,e=-915+7.55
 poly('Park',[[-1150,2010],[-1040,1968],[w,dz+22],[w,2184],[-1150,2184]],{pitch:15,name:'Station Green',edge:'Hedge'});rect('Yard',-1013,2080,-986,2184,{open:true,edge:'None'});rect('Square',-986,2084,-976,2172,{open:true,edge:'None'});rect('Square',-976,2084,w+.3,2172,{edge:'None',name:'Docks station'});mine(house('Country station',w,2128,1,{title:'Albion Docks',width:24}))
 rect('Car park',-985,2010,w-1,2080,{name:'Docks station car park',edge:'Hedge'});for(const z of [2092,2104,2150,2164]){thing('Street tree',-964,z);thing('Avenue lamp',-972,z);thing('Planter',-956,z,0,{seed:hash(z)%5+1})}for(const z of [2098,2156])thing('Street bench',-966,z,3);thing('Bus shelter',w-1.6,2152,1);thing('Telephone box',w-1.4,2107,1);thing('Cycle stand',-942,2098,0);thing('Cycle stand',-942,2160,0)
 homes(3,e,dz+24,2166,['Victorian terrace'],{front:1.8,back:12,frontEdge:'Railings',seed:61});rect('Allotments',e+26,dz+30,e+70,2166);rect('Park',-1160,2211,-820,2263,{pitch:15,edge:'None',name:'Dockside'});rect('Path',-1002,2222,-998,2326,{edge:'None',open:true})
 return {keep}
}
// Whatever stands where the line or a way down to it has to be is taken away.
export function clearRail(m,{keep}){
 const net=netOf(m),rail=net.roads.filter(isRail),wide=o=>(o.r.halts?.some(h=>o.s>h.a-1&&o.s<h.b+1)?Math.max(...o.r.halts.map(h=>o.s>h.a-1&&o.s<h.b+1?h.half:0)):o.r.t.half+.6),gap=(x,z)=>{let d=99;for(const o of net.near(x,z,30))if(rail.includes(o.r))d=Math.min(d,o.dist-wide(o));return d},land=tubeLandings(m),inland=(x,z,r=0)=>land.some(l=>x>l.x0-r&&x<l.x1+r&&z>l.z0-r&&z<l.z1+r)
 const gone=new Set();for(const b of m.buildings){if(keep.has(b.id))continue;const f=footprint(b);let d=99,hit=false;for(let i=0;i<=5;i++)for(let j=0;j<=5;j++){const x=f.x0+(f.x1-f.x0)*i/5,z=f.z0+(f.z1-f.z0)*j/5;d=Math.min(d,gap(x,z));hit||=inland(x,z)}if(d<1.2||hit)gone.add(b.id)}
 m.buildings=m.buildings.filter(b=>!gone.has(b.id));m.areas=m.areas.filter(a=>!gone.has(a.plot));const n=m.objects.length;m.objects=m.objects.filter(o=>o.y!==undefined||!gone.has(o.plot)&&gap(o.x,o.z)>(/tree|Cherry|birch|Oak|Lime|Poplar|Willow|Dock light/i.test(o.master)?3.4:1)&&!inland(o.x,o.z,.6));m.spots=(m.spots??[]).filter(s=>gap(s.x,s.z)>1.6&&!inland(s.x,s.z,2));m.cars=m.cars.filter(s=>!inland(s.x,s.z,2))
 for(const l of land)m.areas.push({id:'a'+m.next++,use:'Square',edge:'None',open:true,seed:1,name:l.name,pts:[[l.x0,l.z0],[l.x1,l.z0],[l.x1,l.z1],[l.x0,l.z1]].map(([x,z])=>({x,z}))})
 return {homes:gone.size,things:n-m.objects.length}
}
