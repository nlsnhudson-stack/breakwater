// Ashworth: the first small town, north-west of the city. Laid out by hand
// around the roundabout where Abbey Road meets Tithe Lane. x is east, z south,
// both measured from the middle of the roundabout.
import {link,addArea,netOf,kerbBeside} from '../wayedit.mjs'
import {along} from '../ways.mjs'
import {addCar} from '../maps.mjs'
import {row,housePlot} from '../plots.mjs'
import {hash} from '../bell-frame.mjs'
import {middle} from './middles.mjs'
export const origin=[-2480,-2650]
export function ashworth(m){
 const [X,Z]=origin,P=(x,z)=>({x:X+x,z:Z+z}),poly=(use,pts,o={})=>addArea(m,use,pts.map(([x,z])=>P(x,z)),o),rect=(use,x0,z0,x1,z1,o)=>poly(use,[[x0,z0],[x1,z0],[x1,z1],[x0,z1]],o)
 const thing=(master,x,z,turn=0,own)=>m.objects.push({id:'o'+m.next++,master,x:X+x,z:Z+z,turn,...(own?{own}:{})})
 const house=(master,x,z,turn,own,setback)=>{const b={id:'b'+m.next++,master,x:X+x,z:Z+z,turn,...(own?{own}:{}),...(setback?{setback}:{})};m.buildings.push(b);return b}
 // A point on a road that is already there, by how far south or east it is.
 const on=(name,k,v)=>{const r=netOf(m).roads.find(r=>r.w.name===name);let best;for(let s=0;s<r.length;s+=.5){const p=along(r,s),d=Math.abs((k==='z'?p.z-Z:p.x-X)-v);if(Math.hypot(p.x-X,p.z-Z)<420&&(!best||d<best.d))best={d,x:p.x-X,z:p.z-Z}}return [best.x,best.z]}
 const tithe=z=>on('Tithe Lane','z',z)[0],abbey=x=>on('Abbey Road','x',x)[1]
 const road=(type,name,...pts)=>link(m,type,pts.map(([x,z])=>P(x,z)),{name})
 // ---- Streets
 const tx=tithe(200),az=abbey(192)
 road('High street','High Street',[-20,0],[-100,0],[-180,0]);road('High street','Market Street',[20,0],[100,0],[192,0]);link(m,'Street',[m.ways.find(w=>w.closed&&Math.hypot(w.x-X,w.z-Z)<1),P(0,-100),P(0,-185)],{name:'Bridge Street'})
 road('Street','Mill Road',[tx,200],[-125,200],[-160,194],[-178,172],[-180,140],[-180,0],[-180,-140],[-177,-166],[-161,-182],[-130,-185],[0,-185],[142,-185],[173,-182],[189,-166],[192,-140],[192,0],[192,az-45],[192,az])
 // Whatever has no other job is parkland, with trees.
 poly('Park',[[-222,-236],[232,-236],[292,-70],[292,170],[210,250],[-70,262],[-222,240]],{pitch:24,edge:'Hedge',name:'Ashworth'})
 // ---- Shops, in the order you pass them
 const shops=(turn,line,from,to,names,seed=1)=>{const n=names.length,dir=to>from?1:-1;names.forEach((title,i)=>{const c=from+dir*(4+i*8),h=hash(seed*31+i*7);const own={title,floors:2+h%2,scheme:[1,4,7,16,21,25,26,30][h%8]},side=dir*(turn===0||turn===3?1:-1);if(n===1)own.ends='Both';else if(!i||i===n-1)own.ends=(i?side:-side)>0?'Right':'Left';turn%2?house('Shop parade',line,c,turn,own):house('Shop parade',c,line,turn,own)})}
 const homes=(turn,line,from,to,list,o={})=>row(m,{turn,line:(turn%2?X:Z)+line,from:(turn%2?Z:X)+from,to:(turn%2?Z:X)+to,list,...o,vary:(h,i,master)=>({scheme:[9,21,26,27,14,1,7,17,25,4,12,22][(h>>>4)%12],...(master==='Georgian townhouse'?{floors:3}:{floors:2})})})
 const walls=['Brick wall','Brick wall','Hedge','Picket fence','Railings']
 shops(0,-9.9,-34,-58,['Greggs','Boots','Costa'],1);homes(0,-9.9,-152,-167,['Georgian townhouse'],{back:0,seed:2})
 house('Corner pub',-42.5,9.9,2);shops(2,9.9,-81,-49,['WHSmith','Barclays','Subway','Specsavers'],3);house('Police station',-93.5,9.9,2);shops(2,9.9,-141,-101,['Superdrug','Post Office','Argos','Dominos','Halfords'],4);homes(2,9.9,-168,-142,['Georgian townhouse'],{back:0,seed:5})
 shops(0,-9.9,34,42,['Co-op'],6);shops(0,-9.9,126,142,['Lloyds','Waterstones'],7);house('Fire station',153,-9.9,0);house('Corner pub',169,-9.9,0)
 shops(2,9.9,110,150,['Bell Cafe','Hart and Son','Tea Room','Chippy','Barber'],8);homes(2,9.9,152,172,['Victorian terrace'],{back:12,seed:9})
 // ---- The market square
 poly('Square',[[44.2,-72],[123.8,-72],[123.8,-9.6],[44.2,-9.6]],{name:'Market Square'});rect('Path',43,-96,48,-72);rect('Path',120,-96,125,-72);rect('Path',72,-90,75,-72);rect('Path',93,-90,96,-72)
 house('Town hall',84,-72,0);shops(1,44,-69,-21,['Bakery','Books','Florist','Sweet Shop','Records','Ironmonger'],10);shops(3,124,-21,-69,['Wetherspoon','Butcher','Pharmacy','Toy Shop','Gallery','Delicatessen'],11);shops(0,-72,48,72,['Building Society','Travel','Shoes'],12);shops(0,-72,96,120,['Solicitors','Opticians','Tailor'],13)
 thing('War memorial',84,-52);thing('Fountain',84,-26);for(let i=0;i<5;i++){thing('Market stall',54+i*4.6,-44,0,{seed:1+i});thing('Market stall',54+i*4.6,-36,2,{seed:5+i});thing('Market stall',98+i*4.6,-44,0,{seed:9+i});thing('Market stall',98+i*4.6,-36,2,{seed:3+i})}
 for(const [x,z] of [[50,-14],[62,-14],[106,-14],[118,-14],[66,-66],[102,-66]])thing('Planter',x,z,0,{seed:1+Math.abs(x)%5});for(const x of [70,76,92,98])thing('Street bench',x,-18,0);for(const [x,z] of [[52,-56],[116,-56],[52,-24],[116,-24],[84,-36]])if(z!==-36)thing('Street lantern',x,z,1);for(let i=0;i<16;i++)if(Math.abs(46.5+i*5-84)>7)thing('Bollard',46.5+i*5,-10.6)
 for(const [x,z] of [[56,-52],[112,-52],[56,-28],[112,-28]])thing('Street tree',x,z);thing('Telephone box',48,-13,0);thing('Telephone box',49.6,-13,0);thing('Post box',120,-12.5,0);thing('Litter bin',72.5,-17);thing('Litter bin',95.5,-17);thing('Cycle stand',110,-18);thing('Notice board',90,-62,0,{title:'Town News'})
 rect('Car park',39,-147,150,-97,{name:'Town Hall car park'});rect('Drive',7.6,-121,39.5,-114.5);rect('Yard',136,-92,156.5,-25);rect('Yard',34,-96.5,43,-22)
 for(const [x,z] of [[60,-122],[95,-122],[130,-122]])thing('Street lantern',x,z)
 // ---- Church
 rect('Churchyard',-146,-88,-62,-10.4,{name:"St Mary's"});rect('Path',-105.3,-38,-102.7,-9.4);rect('Path',-111.5,-40,-96.5,-35.6);house('Parish church',-104,-38,0);thing('Lych gate',-104,-11.4,0);thing('Notice board',-99,-10,0,{title:"St Marys"});thing('Street bench',-109,-22,1);thing('Street bench',-99,-27,3)
 rect('Park',-144.5,-149,-35.5,-89.5,{name:'Church Green',edge:'Railings',pitch:17});thing('Swings',-120,-104);thing('Slide',-110,-104);thing('Climbing frame',-101,-105);thing('Bandstand',-68,-118);for(const [x,z,t] of [[-124,-110,0],[-104,-111,0],[-78,-112,3],[-58,-112,1]])thing('Street bench',x,z,t);thing('Picnic table',-90,-108);thing('Picnic table',-86,-101);thing('Litter bin',-114,-111)
 const T={rect,thing,house,homes};for(const [m,x,z,t,o] of [['Outdoor gym',-52,-140,0],['Seesaw',-124,-136,0],['Roundabout',-112,-136,0],['Sandpit',-100,-136,0],['Chess table',-80,-134],['Chess table',-76,-134],['Pergola',-134,-122,1,{w:8}],['Coffee cart',-44,-100,3,{seed:2}],['Drinking fountain',-50,-98]])thing(m,x,z,t,o)
 // ---- Homes: terraces by the centre, pairs with drives further out
 homes(1,-7.55,-30,-146,['Victorian terrace'],{front:2.2,back:12,frontEdge:['Railings','Brick wall'],seed:20});homes(3,7.55,-30,-112,['Victorian terrace'],{front:2.2,back:11,frontEdge:['Railings','Brick wall'],seed:21});homes(3,7.55,-124,-146,['Victorian terrace'],{front:2.2,back:11,frontEdge:'Railings',seed:22})
 homes(2,-177.45,-138,-14,['Edwardian villa','Edwardian villa','Interwar semi'],{front:4.5,back:12,drive:3.4,frontEdge:walls,seed:23});homes(2,-177.45,14,146,['Interwar semi'],{front:4.5,back:12,drive:3.4,frontEdge:walls,seed:24})
 homes(0,-192.55,-140,152,['Interwar semi','Interwar semi','Edwardian villa'],{front:5,back:16,drive:3.4,frontEdge:walls,seed:25})
 homes(1,-187.55,-138,165,['Interwar semi','Edwardian villa'],{front:5,back:15,drive:3.4,frontEdge:walls,seed:26});homes(3,-172.45,-138,-24,['Cottage','Victorian terrace'],{front:3,back:11,frontEdge:walls,seed:27});homes(3,-172.45,28,160,['Interwar semi'],{front:4,back:12,drive:3.4,frontEdge:walls,seed:28})
 homes(1,184.45,-138,-26,['Edwardian villa'],{front:4,back:11.5,drive:3.4,frontEdge:walls,seed:29});homes(3,199.55,-138,-44,['Edwardian villa','Interwar semi'],{front:5,back:16,drive:3.4,frontEdge:walls,seed:30});homes(1,184.45,34,Math.min(az-26,150),['Cottage','Victorian terrace'],{front:3,back:12,frontEdge:walls,seed:31})
 homes(0,192.45,-136,tx-14,['Cottage'],{front:4,back:14,drive:3.2,frontEdge:['Picket fence','Hedge'],seed:32});homes(2,207.55,-140,tx-14,['Cottage'],{front:4,back:15,drive:3.2,frontEdge:['Picket fence','Hedge'],seed:33})
 // ---- Behind the High Street
 rect('Drive',-85.4,9,-81.3,28);rect('Car park',-143,25,-40,59,{name:'High Street car park'});for(const x of [-120,-90,-60])thing('Street lantern',x,42)
 poly('Allotments',[[-143,64],[tithe(64)-12,64],[tithe(122)-12,122],[-143,122]]);
 // ---- The park and the football pitch between the lanes
 poly('Park',[[tithe(40)+9,40],[28,50],[abbey(120)*.55,112],[tithe(112)+9,112]],{pitch:18,name:'Memorial Park'})
 poly('Playing field',[[tithe(118)+9,118],[128,118],[170,190],[150,228],[tithe(228)+9,228]],{name:'Recreation Ground'});middle(['cricket','bowls'],'Ashworth Cricket',323).draw([-14,124,128,184],0,0,T);thing('Bandstand',30,80);thing('Climbing net',10,92);thing('Outdoor gym',44,96);thing('Seesaw',22,96);thing('Rockery',0,72,0,{seed:3});thing('Coffee cart',40,66,0,{seed:4})
 // ---- Petrol station
 rect('Yard',60,10.2,107,48);house('Garage shop',84,35,2,{title:'Shell'});thing('Forecourt canopy',84,22.6,2);for(const x of [79.75,88.25])thing('Petrol pumps',x,22.6);thing('Price sign',64,13.6,0);thing('Litter bin',93,33.5);thing('Bollard',76,33.8);thing('Bollard',92,33.8)
 // ---- Supermarket
 rect('Car park',200.4,-34,233.5,58,{name:'Tesco car park'});house('Supermarket',235.5,12,3,{title:'Tesco'});rect('Path',233.2,-4,236,28);rect('Yard',261.4,-12,276,38);rect('Yard',235,-20,262,-3);rect('Yard',235,27,262,44);thing('Trolley shelter',217,12,1);for(const z of [-14,38])thing('Street lantern',217,z,1)
 rect('Allotments',200.6,64,282,148)
 // ---- Along the pavements
 const cross=(name,x,z)=>{const w=m.ways.find(w=>w.name===name&&w.pts.some(p=>Math.hypot(p.x-X,p.z-Z)<300));(w.zebra??=[]).push(P(x,z))};cross('High Street',-104,0);cross('Market Street',84,0);cross('Bridge Street',0,-66);cross('Mill Road',-180,20);cross('Mill Road',60,-185);cross('Mill Road',192,18)
 thing('Bus shelter',-124,-7.6,0);thing('Bus shelter',30,7.6,2);thing('Post box',-60,7.4,2);thing('Telephone box',-62.5,-8.4,0);for(const [x,z] of [[-70,-7],[-90,7],[-130,7],[60,7],[120,7],[140,-7]])thing('Litter bin',x,z);for(const [x,z,t] of [[-76,-8.3,0],[-140,-8.3,0],[100,8.3,2],[-116,8.3,2]])thing('Street bench',x,z,t);for(const [x,z] of [[-55,8.2],[-110,8.2],[134,-8.2]])thing('Cycle stand',x,z)
 for(const [t,x,z,turn] of [['High Street',-31,-10.6,0],['Market Street',29,-10.6,0],['Bridge Street',9.2,-27,3],['Mill Road',-171,-12.6,3],['Mill Road',183,-12.6,1],['North Street',-10,-176.6,2]])thing('Street name',x,z,turn,{title:t});thing('Signpost',-30,9,2,{title:'Church'});thing('Signpost',30,-9,0,{title:'Town Hall'})
 // ---- Parked cars
 let n=0;const park=(x,z)=>{const at=kerbBeside(m,X+x,Z+z,9);if(at){try{addCar(m,[0,1,2,3,5,0,17,16,2,24][n++%10],0,0,at)}catch{}}}
 for(const z of [-120,-96,-70,-44,-20,44,70,96,130])park(-183.5,z);for(const x of [-110,-80,-50,34,90,120])park(x,-188.5);for(const z of [-46,-92,-130])park(3.6,z);for(const z of [-110,-74,-40])park(195.6,z)
 for(const [d,x,z,turn] of [[11,-88,24.5,1],[13,150,-6.5,2],[0,-60,33,0],[1,-70,33,0],[3,-100,33,0],[4,-75,49.5,0],[2,70,-105,0],[1,80,-105,0],[3,95,-105,0],[5,110,-105,0],[0,215,-20,1],[14,222,30,1],[2,215,44,1],[5,205,-20,1],[24,211,-28,1],[6,222,-8,3],[18,205,20,1],[15,228,44,3],[17,48,-139,0],[12,-52,49.5,0],[23,-104,-99,0],[4,60,-139,0],[1,120,-105,0],[16,-90,33,0],[9,-122,33,0],[25,100,-139,0],[26,103,-139,0],[7,30,-6.4,2]])try{addCar(m,d,0,0,{x:X+x,z:Z+z,turn})}catch{}
 m.start={x:X+36,z:Z-7.8,yaw:Math.PI/2}
 return m
}
