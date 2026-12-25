// The railway from Ashworth through the city to the docks, and the Circle line
// under the middle of the city. x is east, z south, from the city centre.
import {layout,walls} from './layout.mjs'
import {block} from './block.mjs'
import {pub,office,hotel,cell} from './city.mjs'
import {lockups} from './city-estates.mjs'
import {netOf} from '../wayedit.mjs'
import {footprint} from '../maps.mjs'
import {tubeLandings,tubeHoles,tubeStations,isRail} from '../railway.mjs'
import {roomOf} from '../dressing.mjs'
import {hash} from '../bell-frame.mjs'
const X=-1000 // where the line runs through the city
export function railway(m){
 const T=layout(m),{rect,poly,thing,house,homes,shops,road,line}=T,keep=new Set(),mine=b=>(keep.add(b.id),b)
 // ---- The line, seven metres up on brick arches all the way through the city
 const pts=[[-2266,-2545],[-2178,-2545],[-2090,-2545],[-1880,-2512],[-1650,-2400],[-1430,-2205],[-1240,-1965],[-1115,-1765],[-1014,-1440,7],[X,-1260,7],[X,-1000,7],[X,-640,7],[X,-300,7],[X,-180,7],[X,-110,7],[X,-60,7],[X,-20,7],[X,12.5,7],[X,60,7],[X,180,7],[X,330,7],[-998,430,7],[-972,545,7],[-938,655,7],[-927.5,760,7],[-927.5,900,7],[-938,1100,7],[-965,1400,7],[-988,1680,7],[X,1860,7],[X,1980,7],[X,2084,7],[X,2172,7]]
 const way={id:'w'+m.next++,type:'Railway',name:'Albion Line',pts:pts.map(([x,z,up])=>({x,z,...(up?{up}:{})})),bridge:{style:'Viaduct'},trains:{cars:4,speed:30},stations:[
  {name:'Ashworth',x:-2222,z:-2545,len:88,end:true,front:5},
  {name:'Albion Central',x:X,z:-39.75,len:104.5,half:9,joined:[1],shed:true,stairs:[{side:-1,at:31,dir:1},{side:-1,at:-29,dir:-1}]},
  {name:'Albion Docks',x:X,z:2128,len:88,end:true,bridge:46,stairs:[{side:1,at:8,dir:-1}]}]}
 m.ways.push(way)
 // The terminus: the suburban line comes in beside it and stops at the buffers,
 // and a third pair of tracks has a train standing ready. x -1009 to -955.
 const beside=(name,pts,trains,stations)=>m.ways.push({id:'w'+m.next++,type:'Railway',name,pts:pts.map(([x,z])=>({x,z,up:7})),bridge:{style:'Viaduct'},trains,stations})
 beside('Suburban Line',[[-983,-1290],[-983,-1190],[-986,-1090],[-990,-960],[-990,-640],[-990,-330],[-987,-245],[-982,-160],[-982,-110],[-982,-60],[-982,-20],[-982,12.5]],{cars:4,speed:26},[{name:'Albion Parkway',x:-983,z:-1290,len:88,end:true,stairs:[{side:1,at:8,dir:-1},{side:1,at:-20,dir:-1}]},{name:'Albion Central',x:-982,z:12.5,len:104.5,half:9,end:true,joined:[-1,1],shed:true}])
 beside('Carriage Road',[[-976,-262],[-972,-215],[-964,-150],[-964,-110],[-964,-60],[-964,-20],[-964,12.5]],{cars:4,speed:12,tracks:[-1],from:9},[{name:'Albion Central',x:-964,z:12.5,len:104.5,half:9,end:true,joined:[-1],shed:true,stairs:[{side:1,at:35,dir:1},{side:1,at:-29,dir:-1}]}])
 for(const e of [-1,1])thing('Buffer stop',-976+e*2.1,-258,2,undefined,7.1)
 // ---- Under the centre: six stations round the middle of the city
 m.tubes=[...(m.tubes??[]),{name:'Circle line',x0:-935.625,z0:-245.625,x1:224.625,z1:340.125,r:70,deep:9,speed:17,trains:2,stations:[
  {name:'Albion Central',x:-935.625,z:-40.5,doors:[1]},{name:'Sloane Square',x:-400.5,z:-245.625},{name:'Bank',x:-84,z:-245.625},{name:'Threadneedle',x:224.625,z:-115.5,doors:[1]},{name:'Temple',x:-84,z:340.125},{name:'Royal Park',x:-700.5,z:340.125}]},
  // Three more loops beside it, none of them crossing another: the towers and
  // the eastern estates, the university and Priory Park, and Victoria Road.
  {name:'Docklands line',x0:870.375,z0:-620.625,x1:1188.375,z1:612.375,r:70,deep:9,speed:20,trains:1,stations:[
   {name:'Basin Point',x:870.375,z:-222},{name:'Eastgate',x:870.375,z:198},{name:'Weavers Fields',x:1038.75,z:612.375},{name:'Docklands',x:1188.375,z:237},{name:'Exchange',x:1188.375,z:-180}]},
  {name:'Priory line',x0:-869.625,z0:541.875,x1:-239.625,z1:936.375,r:70,deep:9,speed:19,trains:1,stations:[
   {name:'University',x:-869.625,z:653.25},{name:'Royal Hospital',x:-492.75,z:541.875},{name:'South Road',x:-369,z:936.375},{name:'Priory Park',x:-549,z:936.375}]},
  {name:'Western line',x0:-1440.375,z0:-470.625,x1:-1132.875,z1:680.625,r:70,deep:9,speed:20,trains:1,stations:[
   {name:'Western Gate',x:-1440.375,z:72.75,doors:[1]},{name:'Canal Street',x:-1132.875,z:-306},{name:'Victoria Road',x:-1132.875,z:102},{name:'Stadium',x:-1132.875,z:566.25}]}]
 // Western Gate, by the roundabout where the avenue comes into the city.
 rect('Park',-1470,99,-1410,140,{edge:'Hedge',pitch:13,name:'Western Gate'});rect('Square',-1456,96,-1425,122,{open:true,edge:'None',name:'Western Gate'})
 for(const s of [-1,1]){for(const z of [101,109,117]){thing('Street tree',-1440.375+s*13,z);thing('Avenue lamp',-1440.375+s*9.4,z+3.6)}for(const z of [104,112])thing('Street bench',-1440.375+s*10.6,z,s>0?1:3)}thing('Fountain',-1440.4,116);thing('Coffee cart',-1449,99.6,1,{seed:2});thing('Town map',-1432.4,99.4);thing('Cycle stand',-1431,120,0);thing('Cycle stand',-1450,120,0);thing('Litter bin',-1446.4,108.4)
 // ---- Ashworth station, at the end of Mill Road
 rect('Yard',-2280.5,-2556,-2170,-2533.6,{name:'Ashworth station',open:true,edge:'None'});rect('Square',-2280.5,-2562,-2262,-2528,{open:true,edge:'None'});mine(house('Country station',-2280.5,-2545,3,{title:'Ashworth',width:18}))
 rect('Car park',-2280.5,-2590,-2196,-2562,{name:'Station car park',edge:'Hedge'});rect('Allotments',-2262,-2532,-2198,-2502);for(const z of [-2558,-2531])thing('Planter',-2278,z,0,{seed:3});thing('Telephone box',-2279,-2560.4,3);thing('Cycle stand',-2270,-2531,0);thing('Cycle stand',-2266,-2531,0);thing('Post box',-2279,-2529.6,3)
 // ---- Albion Central: the hall, the great roof, the bus station and its garage
 rect('Yard',-1045.65,-292.8,-887.2,49.4,{edge:'None',name:'Station yard'});m.spots??=[]
 road('Side street','Arches Lane',[-880,-180],[-915,-180],[-950,-180])
 // A town block round a garden, north of the lane.
 block(T,[-967,-292.45,-887.55,-185.7],{seed:241,base:'Yard',n:[hotel('Great Northern',42,6,1),office('Rail House',34,7,3)],e:['Greggs','Boots','Newsagent','Costa',pub('Flying Scotsman'),'Subway','Specsavers','Barber'],s:[{homes:['Georgian townhouse'],front:0,back:11,floors:3}],mid:{use:'Park',name:'Goods Yard Gardens',o:{pitch:12,edge:'Railings'},things:[['Fountain',0,0],['Swings',-.5,-.55],['Slide',.45,-.5],['Street bench',-.3,.1,1],['Street bench',.3,.1,3],['Picnic table',-.45,.6],['Picnic table',.4,.6],['Litter bin',0,.5]]}})
 // The bus depot: buses drive in from the lane and out to the bus station.
 block(T,[-953,-174.3,-887.55,-92],{seed:242,base:'Yard',e:['Pizza','Bakery','Phones','Launderette','Cafe','Travel Agent',{b:'City offices',own:{title:'Parcels Office',width:30,floors:5,seed:6},pad:1}]})
 mine(house('Bus depot',-929,-163,2,{title:'Bus Depot',width:42}));for(let i=0;i<5;i++)rect('Drive',-944.6+i*7-2.4,-174.5,-944.6+i*7+2.4,-163.4,{edge:'None'})
 for(const [i,z,d] of [[1,-153,8],[1,-138,9],[2,-146,8],[4,-152,10],[4,-137,8]])m.spots.push({x:-946.5+i*7,z,yaw:Math.PI,mid:true,design:d});for(let i=0;i<4;i++)m.spots.push({x:-945+i*10,z:-108,yaw:i%2?0:Math.PI,mid:true,design:[9,8,8,10][i]})
 for(const x of [-951.6,-905.4])for(const z of [-168,-120,-100])thing('Street lantern',x,z,x<-930?1:3);for(const z of [-150,-140])thing('Refuse bins',-951.4,z,1)
 // One bus station: a hall with six bays, and room to pull out behind them.
 block(T,[-917,-92,-887.55,49],{seed:243,base:'Square',s:[pub('The Station Tap')],e:['WHSmith','Pret','Upper Crust','Burger King','Bookmaker','Records','Florist','Chippy','Pharmacy','Dry Cleaner',hotel('Euston Hotel',32,5,16)]})
 rect('Yard',-950,-92,-905,-22,{open:true,edge:'None',name:'Bus station'});rect('Square',-950,-92,-937.4,-22,{open:true,edge:'None'})
 mine(house('Bus station',-948.6,-56,3,{title:'Bus Station',width:54}));for(let i=0;i<6;i++)if(i!==3)m.spots.push({x:-929.4,z:-78.5+i*9,yaw:-Math.PI/2,mid:true,design:[8,9,8,0,10,9][i]})
 for(const z of [-74,-56,-38])thing('Litter bin',-936.6,z,1);for(const z of [-86,-65,-47,-26])thing('Street lantern',-935.6,z,1);line('Planter',-907,-88,-907,-26,8,0,i=>({seed:i%5+1}))
 // The square between the buses, the trains and the hall.
 rect('Square',-954.6,-22,-905,13,{open:true,edge:'None',name:'Station Court'});rect('Square',-993,12.6,-917,49.4,{open:true,edge:'None'})
 mine(house('Railway station',-957,43,0,{title:'Albion Central',width:70}));mine(house('Grand train shed',-982,12.4,0,{width:56}))
 for(const z of [-18,-9,0,8]){thing('Street tree',-912,z);thing(z%2?'Planter':'Street bench',-912,z+4.4,3,z%2?{seed:3}:undefined)}thing('Statue',-922,-3,0,{seed:2});for(const [x,z,t] of [[-926,-3,3],[-918,-3,1],[-922,-7,2],[-922,1,0]])thing('Street bench',x,z,t);thing('Ice cream kiosk',-944,-18,2);thing('Newspaper stand',-946.4,6,1);thing('Town map',-943,9,2);thing('Street clock',-928,8);for(const x of [-930,-926])thing('Cycle stand',x,-18,0)
 for(let z=-14;z<10;z+=6.2)m.spots.push({x:-907.6,z,yaw:0,mid:true,design:7});thing('Taxi rank sign',-909.6,10,1)
 for(const x of [-988,-974,-940,-926]){thing('Planter',x,46.6,0,{seed:2});thing('Bollard',x+3,47.6);thing('Bollard',x+5.4,47.6)}
 // Under the arches of the terminus: workshops' yards, bins and a way through.
 for(let z=-284,i=0;z<-104;z+=12,i++)thing(['Refuse bins','Loaded pallets','Street lantern','Skip','Delivery cages','Street lantern'][i%6],-1007.5,z,1)
 rect('Car park',-1045.65,-150,-1019,40,{name:'Station car park',full:80,edge:'None'});rect('Drive',-1036,40,-1029,49.4,{edge:'None'});for(const z of [-130,-90,-50,-10,28])thing('Street lantern',-1019.6,z,3);lockups(T,-1045,-292,-1027.6,-154,3)
 // ---- Albion Parkway, out by the motorway: park the car and take the train
 {const [px,pz]=[-880,-760];road('Street','Parkway',[px,pz],[px,-850],[-915,-1010],[-930,-1130],[-930,-1215],[-930,-1292]);const w=-930-7.55
 rect('Square',-973,-1290,w+.3,-1213.6,{edge:'None',name:'Parkway station'});mine(house('Country station',w,-1250,1,{title:'Albion Parkway',width:24}));rect('Car park',-971,-1214,w-1,-1120,{name:'Parkway car park',full:70,edge:'Hedge'});rect('Car park',-922,-1290,-880,-1150,{name:'Long stay car park',full:60,edge:'Hedge'})
 for(const z of [-1284,-1272,-1228]){thing('Street tree',-956,z);thing('Avenue lamp',-962,z);thing('Planter',-950,z,0,{seed:hash(z)%5+1})}for(const z of [-1279,-1233])thing('Street bench',-958,z,3);thing('Bus shelter',w-1.6,-1228,1);thing('Taxi rank sign',w-1.4,-1270,1);thing('Telephone box',w-1.4,-1274,1);thing('Cycle stand',-947,-1284,0);thing('Cycle stand',-952,-1284,0)}
 // ---- Along the arches: garages, works, courts and allotments
 const strip=(z0,z1,k)=>{rect('Yard',-1024.5,z0,-975.6,z1,{edge:'None'});if(k&1)lockups(T,-1024,z0+9,-1008.5,z1-9,k);else rect('Allotments',-1024,z0+5,-1009,z1-5,{edge:'Hedge'});if(z0<0){for(let z=z0+8,i=0;z<z1-6;z+=9,i++)thing(['Street lantern','Loaded pallets','Refuse bins','Skip'][i&3],-979,z,3);return}if(k&2)lockups(T,-991.5,z0+9,-976,z1-9,k+1);else rect('Gardens',-990,z0+5,-977,z1-5,{edge:'Railings'});if(!(k&2))for(let z=z0+11,i=0;z<z1-8;z+=7.4,i++)thing(['Cherry','Flower bed','Street bench','Silver birch'][i&3],-983.5,z,i&3,(i&3)===1?{seed:i%5+1}:undefined)}
 strip(-592.4,-450,1);strip(-450,-307.6,2);strip(71,172.4,3);strip(187.6,300,0);strip(300,412.4,1);rect('Yard',-1052,427.6,-975.6,642.4,{edge:'None',name:'Arch Works'});rect('Allotments',-1046,560,-1006,636,{edge:'Hedge'})
 for(let i=0;i<5;i++)house('Industrial unit',-1004-i*6,446+i*22,1,{title:['Tiles','Upholstery','Signs','Bikes','Coachworks'][i],width:20,seed:i+3});m.buildings.splice(-5).forEach((b,i)=>{b.x=-1018;b.z=446+i*22;m.buildings.push(b)})
 // ---- Albion Docks: the end of the line, with a bridge to the dockside
 const dz=T.on('Dock Road','x',-915,2600)[1];road('Street','Station Approach',[-915,dz],[-915,dz+60],[-915,2060],[-915,2160]);const w=-915-7.55,e=-915+7.55
 poly('Park',[[-1150,2010],[-1040,1968],[w,dz+22],[w,2184],[-1150,2184]],{pitch:15,name:'Station Green',edge:'Hedge'});rect('Yard',-1013,2080,-986,2184,{open:true,edge:'None'});rect('Square',-986,2084,-976,2172,{open:true,edge:'None'});rect('Square',-976,2084,w+.3,2172,{edge:'None',name:'Docks station'});mine(house('Country station',w,2128,1,{title:'Albion Docks',width:24}))
 rect('Car park',-985,2010,w-1,2080,{name:'Docks station car park',edge:'Hedge'});for(const z of [2092,2104,2150,2164]){thing('Street tree',-964,z);thing('Avenue lamp',-972,z);thing('Planter',-956,z,0,{seed:hash(z)%5+1})}for(const z of [2098,2156])thing('Street bench',-966,z,3);thing('Bus shelter',w-1.6,2152,1);thing('Telephone box',w-1.4,2107,1);thing('Cycle stand',-942,2098,0);thing('Cycle stand',-942,2160,0)
 homes(3,e,dz+24,2166,['Victorian terrace'],{front:1.8,back:12,frontEdge:'Railings',seed:61});rect('Allotments',e+26,dz+30,e+70,2166);rect('Park',-1160,2211,-820,2263,{pitch:15,edge:'None',name:'Dockside'});rect('Path',-1002,2222,-998,2326,{edge:'None',open:true})
 return {keep}
}
// Anything put out since on the paving round a way down goes again.
export function clearStairs(m){
 const land=tubeLandings(m),on=(x,z,r)=>land.some(l=>x>l.x0-r&&x<l.x1+r&&z>l.z0-r&&z<l.z1+r),n=m.objects.length
 m.objects=m.objects.filter(o=>o.y!==undefined||!on(o.x,o.z,/tree|Cherry|birch|Oak|Lime|Poplar|Willow|shelter/i.test(o.master)?1.6:.6));m.spots=(m.spots??[]).filter(s=>!on(s.x,s.z,2.4));m.cars=m.cars.filter(s=>!on(s.x,s.z,2.4));return n-m.objects.length
}
// A few things beside each way down: somewhere to sit, to lock a bicycle, to
// put litter. They keep off the road, the way in and whatever is there.
export function dressStairs(m){
 const net=netOf(m),F=m.buildings.map(footprint),holes=tubeHoles(m);let n=0
 for(const t of m.tubes??[])for(const k of tubeStations(t))for(const e of k.doors)[[-3.55,24.4],[3.55,24.4],[-3.55,28],[3.55,28]].forEach(([v,u],i)=>{
  const [x,z]=k.at(e*u,v),[ox,oz]=k.at(e*u,v*2),turn=Math.abs(ox-x)>Math.abs(oz-z)?(ox>x?3:1):(oz>z?2:0),master=['Street bench','Planter','Litter bin','Cycle stand','Telephone box','Newspaper stand'][(i+hash(Math.round(k.x+k.z*3+e*7))%6)%6],own=/Planter|Newspaper/.test(master)?{seed:1+i}:undefined,r=roomOf(master,own,turn),b={x0:x+r[0]-.35,x1:x+r[2]+.35,z0:z+r[1]-.35,z1:z+r[3]+.35},hits=q=>b.x1>q.x0&&b.x0<q.x1&&b.z1>q.z0&&b.z0<q.z1
  if(F.some(hits)||holes.some(hits)||m.objects.some(o=>o.y===undefined&&Math.hypot(o.x-x,o.z-z)<2))return
  for(const [a,c] of [[b.x0,b.z0],[b.x1,b.z0],[b.x0,b.z1],[b.x1,b.z1]]){const o=net.look(a,c);if(o.top&&o.d<o.top.r.t.band||net.water&&!net.water.dry(a,c,1,net.land(a,c)))return}
  m.objects.push({id:'o'+m.next++,master,x:+x.toFixed(2),z:+z.toFixed(2),turn,...(own?{own}:{})});n++})
 return n
}
// Whatever stands where the line or a way down to it has to be is taken away.
export function clearRail(m,{keep}){
 const net=netOf(m),rail=net.roads.filter(isRail),wide=o=>(o.r.halts?.some(h=>o.s>h.a-1&&o.s<h.b+1)?Math.max(...o.r.halts.map(h=>o.s>h.a-1&&o.s<h.b+1?h.half:0)):o.r.t.half+.6),gap=(x,z)=>{let d=99;for(const o of net.near(x,z,30))if(rail.includes(o.r))d=Math.min(d,o.dist-wide(o));return d},land=tubeLandings(m),inland=(x,z,r=0)=>land.some(l=>x>l.x0-r&&x<l.x1+r&&z>l.z0-r&&z<l.z1+r)
 const gone=new Set();for(const b of m.buildings){if(keep.has(b.id))continue;const f=footprint(b);let d=99,hit=false;for(let i=0;i<=5;i++)for(let j=0;j<=5;j++){const x=f.x0+(f.x1-f.x0)*i/5,z=f.z0+(f.z1-f.z0)*j/5;d=Math.min(d,gap(x,z));hit||=inland(x,z)}if(d<1.2||hit)gone.add(b.id)}
 m.buildings=m.buildings.filter(b=>!gone.has(b.id));m.areas=m.areas.filter(a=>!gone.has(a.plot));const n=m.objects.length;m.objects=m.objects.filter(o=>o.y!==undefined||!gone.has(o.plot)&&gap(o.x,o.z)>(/tree|Cherry|birch|Oak|Lime|Poplar|Willow|Dock light/i.test(o.master)?3.4:1)&&!inland(o.x,o.z,.6));m.spots=(m.spots??[]).filter(s=>gap(s.x,s.z)>1.6&&!inland(s.x,s.z,2));m.cars=m.cars.filter(s=>!inland(s.x,s.z,2))
 for(const l of land)m.areas.push({id:'a'+m.next++,use:'Square',edge:'None',open:true,seed:1,name:l.name,pts:[[l.x0,l.z0],[l.x1,l.z0],[l.x1,l.z1],[l.x0,l.z1]].map(([x,z])=>({x,z}))})
 return {homes:gone.size,things:n-m.objects.length}
}
