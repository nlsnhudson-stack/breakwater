// Albion Airport, west of the city. Zero is the middle of the runway.
import {layout} from './layout.mjs'
import {airTrouble} from '../airfield.mjs'
import {names} from './rural.mjs'
export const origin=[-3300,-160]
const [X,Z]=origin,half=640,taxi=72,stand=182,gate=210,front=250
export function roads(m,from){
 const T=layout(m,origin),{road,ring}=T,east=ring(620,286,20),west=ring(-330,286,20)
 road('Main road','Airport Road',from,{x:-2400,z:72},{x:-2545,z:112},east);road('High street','Terminal Road',east,west)
 road('Street','Perimeter Way',west,[-330,340],[-329,368],[-319,389],[-298,399],[-268,400],[-190,400],[-110,400],[70,400],[250,400],[420,400],[560,400],[589,399],[609,389],[619,368],[620,340],east)
 road('Street','Cargo Road',west,[-420,286],[-540,286],[-570,288],[-590,299],[-599,320],[-600,343],[-599,368],[-589,389],[-568,399],[-538,400],[-420,400],[-298,399])
 road('Side street','Hotel Way',[-110,286],[-110,400]);road('Side street','Hire Way',[250,286],[250,400])
}
export function airport(m){
 const T=layout(m,origin),{rect,poly,thing,house,line}=T
 // ---- Grass first, with the fence round the flying side of it
 poly('Gardens',[[-725,-98],[725,-98],[725,232],[690,300],[675,462],[-640,462],[-725,400]],{name:'Albion Airport'})
 poly('Gardens',[[-722,-95],[722,-95],[722,232],[-722,232]],{edge:'Security fence',gates:[{side:2,at:722-172,wide:9},{side:2,at:722+268,wide:9}]})
 // ---- Runway, taxiways and the concrete
 rect('Runway',-half,-23,half,23)
 const strips=[[-548,20,-522,60],[522,20,548,60]];for(const s of strips)rect('Taxiway',...s)
 poly('Taxiway',[[-548,60],[548,60],[548,72],[536,84],[-536,84],[-548,72]],{lines:[[[-535,0],[-535,52],[-528,66],[-512,72],[512,72],[528,66],[535,52],[535,0]]].map(l=>l.map(([x,z])=>T.P(x,z)))})
 for(const x of [-180,160])rect('Taxiway',x-11,20,x+11,60)
 const at=[-162,-54,54,162],lead=x=>[[x+125,72],[x+105,92],[x+58,stand-8],[x+44,stand],[x-44,stand],[x-58,stand-8],[x-105,92],[x-125,72]]
 rect('Apron',-316,84,316,gate,{lines:at.map(x=>lead(x).map(([u,v])=>T.P(u,v)))})
 rect('Apron',-640,108,-316,186);rect('Apron',316,108,560,180)
 for(const x of [-580,-400,400,520])rect('Taxiway',x-11,84,x+11,108)
 // ---- The terminal: three halls in a row, and a bridge to every gate
 const halls=[[-123,'Arrivals'],[-13,'Albion Airport'],[97,'Departures']];for(const [x,title] of halls)house('Airport terminal',x,front,0,{title,width:110})
 const jets=[6,1,2,2].map((model,i)=>({model,stand:{x:X+at[i],z:Z+stand},side:i%2?1:-1,wide:[1,1.1,1.25,1][i],high:[0,70,35,110][i]}))
 m.air={x:X,z:Z,half,taxi,turnround:401,jets:jets.map((j,i)=>({...j,start:i*175}))}
 for(const x of at){thing('Air bridge',x-13,gate,2,{len:22});thing('Baggage train',x+14,stand+18,1,{seed:1+(x+200)%5});thing('Barrier cones',x+24,stand+24,0);thing('Taxiway sign',x+30,gate-3,0,{title:String(at.indexOf(x)+1)})}
 for(const x of [-108,0,108])thing('Air stairs',x,gate-6,1)
 // ---- Planes standing about, for anyone who wants one
 const stands=[[7,-412,146,2],[2,-478,146,2],[2,-522,146,2],[1,-560,148,2],[1,-586,148,2],[6,352,144,2],[7,430,146,2],[2,498,146,2],[5,326,199,2],[5,342,199,2],[5,358,199,2],[1,482,199,2]]
 m.air.stands=stands.map(([model,x,z,turn])=>({model,x:X+x,z:Z+z,turn}))
 // ---- Hangars east, cargo west, and the airport's own fire engines
 for(const [x,title,seed] of [[330,'Albion Air',3],[400,'British Airways',5],[470,'EasyJet',8]])house('Hangar',x,180,2,{title})
 rect('Yard',290,180,560,231);rect('Yard',-640,186,-316,231)
 for(const [x,title] of [[-380,'DHL'],[-412,'FedEx'],[-444,'UPS'],[-476,'Royal Mail']])house('Transit shed',x,190,2,{title})
 house('Hangar',-566,184,2,{title:'Flying Club'})
 for(let i=0;i<5;i++)thing('Container stack',508+(i%2)*14,192+i*7.6,1,{seed:i+1});for(const x of [524,540])thing('Fuel tank',x,214,0)
 for(let i=0;i<8;i++)thing(['Loaded pallets','Delivery cages','Forklift'][i%3],-364-i*16.4,183+(i%2)*2,i%4,i%3===2?undefined:{seed:i%5+1})
 for(let i=0;i<4;i++){thing('Container stack',-336,196+i*8.4,1,{seed:i+6});thing('Baggage train',-520-i*7,100+i*1.2,1,{seed:i+1})}
 rect('Yard',-300,gate,-196,231);house('Fire station',-222,212,2,{title:'Airport Fire'});house('Fire station',-246,212,2,{title:'Rescue'});for(const x of [-292,-280,-268])thing('Baggage train',x,220,0,{seed:x&3});thing('Air stairs',-206,222,0)
 // ---- Lights, signs and the windsocks
 for(const s of [-1,1]){line('Runway light',-half+10,s*24.5,half-10,s*24.5,45);for(let i=0;i<4;i++)thing('Approach lights',s*(half+14+i*21),0,1,{w:9+i*2});thing('Windsock',s*430,-44)}
 for(const s of [-1,1])for(let i=0;i<5;i++)thing('Runway light',s*(half+2),(i-2)*9,0)
 for(const [a,b] of [[-520,-194],[-166,146],[174,520]])line('Taxiway light',a,58,b,58,34);for(const [x,t] of [[-560,'A'],[-196,'B'],[176,'C'],[560,'D']])thing('Taxiway sign',x,34,1,{title:t});for(const [x,t] of [[-300,'27'],[300,'09']])thing('Taxiway sign',x,-32,0,{title:t})
 thing('Radar',40,-76);thing('Radar',690,190);for(const x of [-310,-250,250,310])thing('Floodlight',x,gate-4,x>0?3:1);for(const x of [-196,166])thing('Floodlight',x,gate-4,0)
 // ---- In front: drop off, trolleys, taxis and buses
 rect('Square',-200,231,160,276.4,{open:true,name:'Terminal Forecourt'})
 for(let i=0;i<13;i++){const x=-172+i*26.4;thing('Street tree',x,266);thing('Planter',x+6,266,0,{seed:i%5+1});if(i%2)thing('Street bench',x+13,266,2);else thing('Trolley shelter',x+13,257.5,2);thing('Litter bin',x+18,268)}
 for(const x of [-150,-42,66,140])thing('Bus shelter',x,273.4,2);thing('Taxi rank sign',-96,274,2);thing('Taxi rank sign',14,274,2);thing('Town map',-68,262,2);thing('Telephone box',36,262,2);thing('Telephone box',38,262,2);for(const x of [-190,154])thing('Flagpole',x,270);thing('Fountain',-13,262.5)
 T.cross('Terminal Road',-123,286);T.cross('Terminal Road',-13,286);T.cross('Terminal Road',97,286)
 rect('Yard',-322,231,-200,276.4);house('Police station',-222,274,0,{title:'Airport Police'});house('City offices',-256,274,0,{title:'Border Force',floors:4});rect('Drive',-272.5,231,-263.5,276.4);thing('Barrier cones',-268,238,0);rect('Car park',-318,234,-276,272)
 rect('Yard',160,231,612,276.4);rect('Drive',167.5,231,176.5,276.4);thing('Barrier cones',172,240,0);house('Control tower',196,272,0,{seed:4});house('City offices',222,274,0,{title:'Albion House',floors:5})
 for(const [i,t] of ['Royal Mail','DHL','Gate Gourmet','Menzies'].entries())house('Transit shed',266+i*31,273,0,{title:t});house('City offices',404,274,0,{title:'Crew Centre',floors:3});rect('Car park',420,234,520,272);house('Garage shop',540,274,0,{title:'Tyres'});rect('Car park',550,234,596,272)
 // ---- South of the road: car parks, hotels, petrol and car hire
 rect('Yard',-322.4,296,-115.8,392.4);for(const [x,t] of [[-286,'Car Park 1'],[-236,'Car Park 2'],[-186,'Car Park 3']])house('Multi-storey car park',x,302,2,{title:t})
 rect('Car park',-312,350,-118,389,{name:'Short Stay'});line('Street tree',-306,344.5,-122,344.5,15)
 rect('Yard',-104.2,296,244.2,392.4);rect('Park',-52,296,60,345,{pitch:15,name:'Whittle Gardens',edge:'None'});thing('Statue',4,322);for(const x of [-30,38])thing('Street bench',x,320,0)
 house('Grand hotel',-80,300,2,{title:'Hilton',floors:8});house('Grand hotel',80,300,2,{title:'Premier Inn',floors:6});house('Stepped tower',122,300,2,{title:'Holiday Inn',floors:11});house('Multi-storey car park',178,302,2,{title:'Car Park 4'});house('Office block',214,300,2,{title:'Virgin'});house('Office block',228,300,2,{title:'Jet2'})
 rect('Car park',-101,352,-10,389,{name:'Hotel Parking'});rect('Car park',56,352,241,389,{name:'Long Stay'});rect('Park',-6,345,52,392,{pitch:15,name:'Whittle Gardens',edge:'None'});thing('Duck pond',22,366);thing('Bandstand',6,346);line('Street tree',64,346,236,346,15)
 rect('Yard',255.8,296,612.4,392.4);rect('Yard',262,300,300,340);house('Garage shop',281,330,2,{title:'Shell'});thing('Forecourt canopy',281,317,2);for(const x of [276.75,285.25])thing('Petrol pumps',x,317);thing('Price sign',264,303,0)
 for(const [i,t] of ['Hertz','Avis','Europcar','Enterprise'].entries())house('Retail unit',326+i*36,304,2,{title:t});house('Corner pub',462,300,2,{title:'The Flying Boat'});rect('Park',472,298,608,344,{pitch:14,name:'Spotters Green'});for(const [x,z] of [[490,310],[520,326],[560,312],[590,330]])thing('Picnic table',x,z,0);thing('Climbing frame',540,318);thing('Swings',505,334)
 rect('Car park',259,350,470,389,{name:'Car Hire'});rect('Playing field',478,347,600,390,{name:'Airport Sports Club'})
 // ---- Inside the cargo loop: fuel, coaches and lorries
 rect('Yard',-592.4,296,-337.6,392.4);rect('Yard',-585,300,-470,386,{edge:'Security fence',gates:[{side:0,at:60,wide:9}]});for(let i=0;i<6;i++)thing('Fuel tank',-572+(i%3)*19,322+(i>2?26:0),0,{seed:i+1});for(let i=0;i<3;i++)thing('Fuel tank',-512+(i%2)*20,322+(i>>1)*24,0,{seed:i+8});for(let i=0;i<5;i++)thing('Container stack',-572+i*21,375,0,{seed:i%7+1})
 for(const [i,t] of ['Kuehne','Panalpina','Bonded Store','Sky Chefs'].entries())house('Industrial unit',-444+i*28,304,2,{title:t});rect('Car park',-466,345,-342,389,{name:'Lorry Park'});for(let i=0;i<5;i++)thing('Loaded pallets',-458+i*28,337,i%4,{seed:i%5+1})
 // ---- Along the southern road
 rect('Yard',-560,407.6,650,456);const firms=['Marine Radio','Aero Parts','Cabin Fit','Props','Gauges','Paint','Upholstery','Avionics','Catering','Uniforms','Linen','Signs','Tools','Batteries'];firms.forEach((t,i)=>house(i%4===3?'Retail unit':'Industrial unit',-536+i*86,411,2,{title:t}));for(let i=0;i<14;i++){const x=-536+i*86;if(x>640)break;rect('Car park',x+16,409,x+58,446);line('Street tree',x+18,452,x+58,452,10);thing('Loaded pallets',x,447,i%4,{seed:i%5+1})}
 names(T,[['Terminal Road',-196,275,0],['Hotel Way',-117,297,2],['Hire Way',243,297,2],['Perimeter Way',-321,336,1],['Cargo Road',-348,297,2]])
 const bad=airTrouble(m.air);if(bad.length)throw Error('Planes would touch: '+JSON.stringify(bad.slice(0,8))+' '+bad.length)
}
