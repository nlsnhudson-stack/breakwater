// The river, the sea, the port at the river's mouth and the beach.
import {addWater,addShip,addBridge} from '../wayedit.mjs'
import {waterOf} from '../water.mjs'
import {layout} from './layout.mjs'
// The river's course from the northern hills to the sea: x, z and width.
export const course=[[-1280,-4560,60],[-1240,-4250,62],[-1420,-3950,64],[-1720,-3700,66],[-1760,-3400,68],[-1480,-3150,72],[-1000,-3060,76],[-760,-2800,80],[-620,-2480,82],[-560,-2200,84],[-760,-1900,86],[-700,-1600,88],[-520,-1355,90],[-480,-1100,96],
 [-560,-600,104],[-180,-430,108],[260,-330,110],[560,-60,112],[540,300,112],[250,520,112],[-60,700,112],[-120,960,112],[60,1200,112],[150,1450,114],[20,1700,118],[-260,1900,124],[-420,2100,136],[-470,2400,180],[-480,2700,300]]
export function water(m){
 // Stone walls through the city, grass banks and reeds everywhere else.
 addWater(m,'River',course.map(([x,z,w])=>({x,z,w,edge:z>-1000&&z<1500?'Wall':'Bank'})))
 addWater(m,'Sea',[{x:-4400,z:2700},{x:-3500,z:2640},{x:-2600,z:2700},{x:-1960,z:2560,edge:'Wall'},{x:-690,z:2560},{x:-300,z:2600},{x:500,z:2690},{x:1400,z:2610,edge:'Beach'},{x:1900,z:2650},{x:2500,z:2660},{x:3100,z:2640},{x:3600,z:2660},{x:4400,z:2720},{x:4400,z:4600},{x:-4400,z:4600}])
 addWater(m,'Dock',[{x:-1240,z:2400,edge:'Wall'},{x:-1060,z:2400,edge:'Wall'},{x:-1060,z:2580,edge:'Wall'},{x:-1240,z:2580,edge:'Wall'}],{deep:7})
 // The sea bed falls away offshore: room for the largest ship to go right under.
 addWater(m,'Deep',[{x:-4300,z:2940},{x:4300,z:2960},{x:4300,z:4560},{x:-4300,z:4560}],{deep:45})
}
export const portLand=[[-1980,2140],[-1500,2160],[-1200,2150],[-640,2140],[-620,2620],[-1980,2620]],beachLand=[[1360,2480],[3700,2480],[3700,2720],[1360,2720]]
export function port(m,{ring,coast}){
 const T=layout(m),{poly,rect,thing,house,road,shops,homes,line,bay,h}=T
 // ---- Roads
 road('Street','Quay Road',ring,[-1620,2300],[-1620,2336]);road('Street','Quay Road',[-1620,2336],[-1900,2336]);road('Street','Quay Road',[-1620,2336],[-1300,2336],[-960,2336],[-740,2336]);road('Street','Lighthouse Road',[-740,2336],[-740,2420],[-740,2536])
 road('Street','Albert Dock',[-1262,2336],[-1262,2540]);road('Street','Marine Parade',[-1010,2336],[-1010,2540])
 // ---- Container terminal
 rect('Yard',-1955,2341,-690,2557.5,{name:'Docks'});rect('Yard',-1955,2341,-1262,2557.5,{name:'Container terminal'})
 for(const x of [-1830,-1770,-1705,-1640,-1575,-1500])house('Dock crane',x,2557,0,{seed:Math.abs(x)%17});for(let i=0;i<48;i++)for(let k=0;k<6;k++)if((i%8)!==7&&h(i*9+k)>.06)thing('Container stack',-1938+i*13.4,2420+k*18,0,{seed:1+Math.floor(h(i*5+k,3)*12),rows:4,high:4})
 house('Transit shed',-1905,2347,2,{title:'Port Freight'});house('Transit shed',-1868,2347,2,{title:'Albion Cargo'});house('Transit shed',-1831,2347,2,{title:'North Sea Lines'});house('Transit shed',-1700,2347,2,{title:'Orion Shipping'});house('Transit shed',-1663,2347,2,{title:'Customs'});house('Office block',-1755,2347,2,{title:'Port Office',floors:5,ends:'Both'})
 house('Transit shed',-1480,2347,2,{title:'Meridian'});house('Transit shed',-1443,2347,2,{title:'Atlas Freight'});house('Transit shed',-1406,2347,2,{title:'Harbour Stores'});rect('Car park',-1575,2349,-1515,2395,{name:'Port car park'})
 for(let x=-1930;x<-1280;x+=22)thing('Mooring bollard',x,2558.6);for(let x=-1920;x<-1280;x+=80){thing('Dock light',x,2534,0,{h:20});thing('Dock light',x,2409,0,{h:20})}for(let i=0;i<14;i++){thing('Forklift',-1920+i*45+h(i)*12,2531+h(i,2)*6,Math.floor(h(i,4)*4));thing('Loaded pallets',-1900+i*45+h(i,5)*10,2398+h(i,6)*6,0,{seed:1+i%5})}
 // ---- The old dock: warehouses round a basin of boats
 rect('Square',-1262,2341,-1010,2558,{name:'Albert Dock'})
 ;['Albert Warehouse','Tea Warehouse','Grain Store'].forEach((t,i)=>{if(i<3)house('Dock warehouse',-1254+0,2417+i*33,1,{title:t,width:i===1?30:32,floors:4+i%2,seed:i+3},0)});['Cotton Exchange','Rope Store','Spice Warehouse'].forEach((t,i)=>house('Dock warehouse',-1046+0,2417+i*33,3,{title:t,width:i===1?30:32,floors:5-i%2,seed:i+8},0))
 m.buildings.splice(-6).forEach((b,i)=>{if(i<3)b.x=-1251.5;else b.x=-1048.5;b.turn=i<3?3:1;m.buildings.push(b)})
 shops(2,2347,-1232,-1068,['Quayside Cafe','Chandlery','Costa','Sail Loft','Records','Tapas Bar','Ice Cream','Gallery','Tea Room','Bakery','Books','Gift Shop'],41,{width:8});house('Corner pub',-1116,2347,2);house('Corner pub',-1083,2347,2)
 for(let i=0;i<5;i++){const z=2424+i*30;for(const [x,s] of [[-1231,1],[-1069,-1]])thing('Pontoon',x+s*7,z,1,{l:14},-3.6)}
 for(let i=0;i<5;i++)for(const s of [-1,1])for(let k=0;k<2;k++){const kind=['Sailing boat','Fishing boat','Sailing boat','Rowing boat'][Math.floor(h(i*4+k+s*2+3)*4)];thing(kind,-1150+s*(78-k*7),2429+i*30,0,{seed:1+Math.floor(h(i+k*7+s*3+9,5)*9)},-4)}
 line('Mooring bollard',-1228,2398.4,-1072,2398.4,26);line('Street lantern',-1226,2392,-1074,2392,30);line('Street bench',-1211,2391,-1089,2391,24.4,2);line('Planter',-1200,2380,-1100,2380,20,0,i=>({seed:i+1}));for(const x of [-1190,-1110])thing('Lifebuoy',x,2398);thing('Telescope',-1150,2397.4,2);thing('Notice board',-1150,2384,0,{title:'Albert Dock'})
 // ---- Fishing quay, cruise terminal and the lighthouse
 rect('Yard',-1010,2341,-740,2557.5,{name:'Fish Quay'});rect('Yard',-740,2330,-694,2557.5)
 house('Transit shed',-975,2347,2,{title:'Fish Market',width:34});house('Industrial unit',-936,2347,2,{title:'Ice Factory'});house('Retail unit',-880,2430,0,{title:'Cruise Terminal',width:36});rect('Car park',-915,2432,-845,2478,{name:'Cruise terminal car park'});house('Industrial unit',-830,2347,2,{title:'Boat Repairs'});house('Corner pub',-790,2347,2)
 house('Lighthouse',-712,2546,0);for(let x=-990;x<-700;x+=22)thing('Mooring bollard',x,2558.6);for(let i=0;i<9;i++){thing('Lobster pots',-994+i*13,2546+h(i,3)*4,0,{seed:i+1});if(i%2)thing('Fish boxes',-990+i*13,2536,0,{seed:i+1})}for(let i=0;i<5;i++)thing('Dock light',-985+i*55,2520,0,{h:16});for(let i=0;i<4;i++)thing('Forklift',-980+i*28,2410+i*3,i%4)
 for(let i=0;i<9;i++)for(const z of [2405,2422,2440,2500])if(h(i+z)>.3)thing('Loaded pallets',-990+i*8,z,0,{seed:1+Math.floor(h(i*3+z)*9),rows:3});for(let i=0;i<5;i++)for(let k=0;k<3;k++)thing('Container stack',-985+i*13.4,2458+k*13,0,{seed:i+k*2+2,rows:3,high:2});rect('Car park',-838,2410,-756,2478,{name:'Harbour car park'});rect('Park',-838,2482,-756,2526,{name:'Harbour Green',edge:'Railings',pitch:14});thing('Bandstand',-797,2504);for(const x of [-820,-775])thing('Street bench',x,2504,1);thing('Ice cream kiosk',-770,2534,2);thing('Swings',-826,2494);thing('Lifebuoy',-740,2556);thing('Lifebuoy',-1000,2556);thing('Street bench',-724,2552,0);thing('Street bench',-718,2530,3);thing('Telescope',-730,2555,0)
 // ---- Behind the docks: homes, a school of trades and yards
 poly('Park',[[-1560,2262],[-1300,2262],[-760,2262],[-700,2330],[-1580,2330]],{pitch:15,edge:'None',name:'Dockside'});rect('Yard',-1955,2240,-1660,2326,{name:'Lorry park'});for(let i=0;i<4;i++)house('Industrial unit',-1935+i*30,2325,0,{title:['Tyres','Crane Hire','Marine Paint','Hudson Works'][i],seed:i+2});rect('Car park',-1800,2262,-1672,2318,{name:'Lorry park'});for(let i=0;i<3;i++)thing('Container stack',-1920+i*22,2256,0,{seed:i+4,rows:3,high:2})
 shops(0,2325.6,-1560,-1480,['Greggs','Co-op','Chippy','Barber','Post Office','Laundry','Bakery','Subway','Boots','Bank'],43);house('Fire station',-1455,2325.6,0);homes(0,2325.6,-1436,-1284,['Victorian terrace'],{front:1.8,back:12,frontEdge:'Railings',seed:51});homes(0,2325.6,-1240,-1030,['Victorian terrace'],{front:1.8,back:12,frontEdge:'Brick wall',seed:52});homes(0,2325.6,-990,-760,['Victorian terrace','Victorian terrace','Interwar semi'],{front:2.4,back:14,frontEdge:'Brick wall',seed:53})
 for(let i=0;i<9;i++)thing('Street tree',-1550+i*95,2290);T.cross('Quay Road',-1500,2336);thing('Bus shelter',-1530,2328.4,0);thing('Post box',-1476,2328.6,0);thing('Telephone box',-1286,2328.6,0)
}
export function beach(m){
 const {thing,h}=layout(m)
 for(let i=0;i<8;i++)thing('Groyne',1560+i*270,2640,0,{l:16});for(let i=0;i<150;i++){const x=1480+i*17+h(i)*12,z=2612+h(i,2)*26,k=h(i,3),o={seed:1+Math.floor(h(i,4)*14)};if(Math.abs(x-2430)>520&&i%3||Math.abs(x-2430)<10)continue;thing(k<.36?'Deck chairs':k<.7?'Parasol':'Windbreak',x,z,2,o)}
 for(const x of [2060,2330,2560,2830])thing('Lifeguard tower',x,2616,2)
}
export function ships(m){
 const line=waterOf(m).list.find(v=>v.w.kind==='River').w.line,near=i=>line.reduce((b,p,k)=>Math.hypot(p.x-course[i][0],p.z-course[i][1])<Math.hypot(line[b].x-course[i][0],line[b].z-course[i][1])?k:b,0)
 // Down the middle of the river, between two points of its course.
 const along=(a,b)=>line.slice(near(a),near(b)+1).filter((p,i,l)=>i%3===0||i===l.length-1).map(p=>({x:+p.x.toFixed(1),z:+p.z.toFixed(1)})),at=z=>course.findIndex(p=>p[1]===z)
 const lie=(kind,x,z,turn=0)=>addShip(m,kind,[{x,z}],{turn}),sail=(kind,pts,start=0,more={})=>addShip(m,kind,pts,{...start?{start}:{},...more})
 // In port: box ships under the cranes, the liner at the terminal, the fishing fleet and the marina.
 lie('Container ship',-1735,2573.8);lie('Container ship',-1530,2573.8,180);lie('Grand liner',-905,2574.8);lie('Red trawler',-1029,2564.5);lie('Trawler',-772,2564.5);lie('Red trawler',-738,2564.5,180)
 for(const [i,z] of [2444,2474,2504,2534].entries()){lie(i%2?'Motor boat':'Teal motor boat',-1207,z,90);lie(i%2?'Teal motor boat':'Motor boat',-1093,z,270)}
 // Out at sea.
 sail('Container ship',[{x:-3000,z:3250},{x:-1000,z:3120},{x:1500,z:3250},{x:3300,z:3400}]);sail('Grand liner',[{x:3000,z:3800},{x:0,z:3620},{x:-3200,z:3850}])
 // Everything keeps to water of its own, side by side, so nothing is ever run down.
 for(let i=0;i<3;i++)sail(i%2?'Red trawler':'Trawler',[{x:-1500+i*300,z:2872+i*62},{x:300,z:2892+i*62},{x:2300,z:2866+i*62}],i*.3)
 for(let i=0;i<4;i++)sail(i%2?'Teal motor boat':'Motor boat',[{x:-400+i*140,z:2742+i*24},{x:900,z:2750+i*24},{x:1900+i*120,z:2742+i*24}],i*.23)
 // Up and down the river. Ferries and small boats follow one another round one
 // course at one speed, evenly spaced; above the ferries' top landing the small boats have it to themselves.
 const top=at(-1355),mouth=at(2400),one={aside:11,speed:7}
 for(let i=0;i<4;i++){sail('River ferry',along(top,mouth),i*.25,one);sail(i%2?'Teal motor boat':'Motor boat',along(top,mouth),i*.25+[.1,.14,.09,.16][i],one)}
 for(let i=0;i<3;i++)sail(i%2?'Teal motor boat':'Motor boat',along(at(-3950),at(-2200)),i*.35,one)
}
export {addBridge}
