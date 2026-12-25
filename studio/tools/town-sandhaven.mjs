// Sandhaven, the seaside town. Zero is the middle of its roundabout; the
// promenade is at z 236 and the sand begins at z 272.
import {layout,walls} from './layout.mjs'
import {block} from './block.mjs'
import {behind} from './city.mjs'
import {middle} from './middles.mjs'
import {branch} from './growth.mjs'
import {estate,kinds as K} from '../estates.mjs'
import {fill} from './city-estates.mjs'
import {frame,church,schoolAt,play,names} from './rural.mjs'
export const origin=[2430,2330]
const guest={homes:['Georgian townhouse'],front:2.4,back:9,frontEdge:'Railings',floors:3},terrace={homes:['Victorian terrace'],front:2.2,back:11,frontEdge:['Railings','Brick wall']},villa={homes:['Edwardian villa','Interwar semi'],front:5,back:14,drive:3.4,frontEdge:walls}
const hotel=(title,width,floors,scheme)=>({b:'Grand hotel',own:{title,width,floors,...(scheme?{scheme}:{})}}),arcade=(title,seed,width=14)=>({b:'Amusement arcade',own:{title,seed,width}}),drive={gap:7,use:'Drive'}
const row=at=>({gap:11.6,use:'Gardens',at}),rows=[['Fishermans Row',-255],['Coastguard Row',255]]
export function roads(m){
 const T=layout(m,origin),{road,on}=T,west=on('Coast Road','x',-505),lane=on('Cider Lane','z',-200),ring=m.ways.find(w=>w.closed&&Math.hypot(w.x-origin[0],w.z-origin[1])<1)
 road('High street','Pier Street',ring,[0,80],[0,225]);road('High street','Marine Parade',[-340,225],[-170,225],[0,225],[170,225],[340,225]);road('Street','Queens Road',[-340,80],[-170,80],[0,80],[170,80],[340,80])
 for(const [n,x] of [['Albert Road',-170],['Victoria Road',170],['West Street',-340],['East Street',340]])road('Street',n,[x,80],[x,225])
 for(const [n,x] of rows){branch(m,origin[0]+x,origin[1]+80);branch(m,origin[0]+x,origin[1]+225);road('Side street',n,[x,80],[x,225])}
 road('Street','Marine Parade',[-340,225],[-470,225],[-498,197],[-505,80],west);road('Street','Marine Parade',[340,225],[450,225],[478,197],[478,90]);road('Country lane','Cliff Lane',[478,90],[470,-20],lane)
}
export function sandhaven(m){
 const [X,Z]=origin,T=layout(m,origin),{thing,rect,poly,house,line,shops}=T
 poly('Park',[[-470,-10],[-300,-20],[-60,-60],[60,-60],[300,-20],[470,20],[470,230],[-496,230],[-496,40]],{pitch:26,edge:'None',name:'Sandhaven'})
 // ---- The four blocks between the station side and the front
 block(T,[-162.45,87.55,-9.9,215.1],{seed:3,n:[terrace],s:[hotel('Grand Hotel',34,6),arcade('Funland',1),'Rock Shop','Fish Bar',{b:'Cinema'},'Costa',arcade('Golden Mile',2),'Ice Cream','Gifts',{b:'Corner pub',own:{title:'The Ship'}}],e:['Greggs','WHSmith','Co-op','Barclays','Superdrug','Bakery','Books','Florist','Dominos'],w:[guest,drive,guest],mid:behind('s',{place:['formal'],name:'Winter Gardens',seed:301})})
 block(T,[-332.45,87.55,-177.55,215.1],{seed:5,n:[terrace,row(-255),terrace],s:[hotel('Royal Hotel',28,5,4),{...guest,back:0},row(-255),{...guest,back:0},hotel('The Esplanade',26,4,21)],e:[{...guest}],w:[terrace]})
 block(T,[9.9,87.55,162.45,215.1],{seed:7,n:[terrace],s:[{b:'Corner pub',own:{title:'The Smugglers'}},'Subway','Beachwear','Tea Room',arcade('Lucky Star',3,18),'Chippy','Sweet Shop',{b:'Library'},hotel('Palm Court',30,5,25)],w:['Boots','Tesco','Post Office','Lloyds','Specsavers','Butcher','Barber','Toy Shop','Argos'],e:[guest,drive,guest],mid:behind('s',{place:['lido'],name:'Sandhaven Lido',seed:305})})
 block(T,[177.55,87.55,332.45,215.1],{seed:9,n:[terrace,row(255),terrace],s:[{...guest,back:0},arcade('Playland',5,16),'Surf Shop',row(255),'Burger Bar',{...guest,back:0},hotel('Seaview Hotel',26,4,16)],w:[guest],e:[terrace]})
 for(const [n,x] of rows){const e=estate(m,[X+x-70,Z+87.6,X+x+70,Z+215]);e.homes(n,{list:[K.terrace,K.cottages,K.town],seed:x>0?41:43});fill(layout(m),e,[["play",n+" Play Area"],["plots"],["green"]])}
 // ---- North of Queens Road: homes, church, school and services
 block(T,[-332.45,10,-24,72.45],{base:'Gardens',seed:11,s:[{...villa},{gap:50,use:'Churchyard',with:(a,b,l)=>church(frame(T,(a+b)/2,l,0),'St Nicholas',4)},{b:'Fire station',set:2,yard:'Yard'},{...villa}]})
 block(T,[24,10,332.45,72.45],{base:'Gardens',seed:13,s:[{...villa},{b:'Health centre',set:4,yard:'Yard'},{b:'Police station',set:2,yard:'Yard'},{...villa}]});schoolAt(frame(T,-400,72,0),'Sandhaven School',4)
 // ---- West: supermarket, crazy golf and the pool
 rect('Car park',-489,150,-410,215,{name:'Tesco car park'});house('Supermarket',-386,150,0,{title:'Tesco'});rect('Yard',-410,122,-349,215);rect('Path',-398,149,-374,153);thing('Trolley shelter',-395,170,0);for(const x of [-470,-430])thing('Street lantern',x,183)
 // ---- East: the fairground and the caravan park
 rect('Yard',347.55,87.55,469,215.1,{name:'Fairground',edge:'Railings'});thing('Big wheel',375,110,0);thing('Carousel',420,115);thing('Dodgems',382,150,0);thing('Dodgems',452,152,1);thing('Helter skelter',415,170);thing('Ticket booth',400,196,0);thing('Ticket booth',370,196,0,{seed:3});for(let i=0;i<5;i++){thing('Fair stall',356,122+i*9+(i>1?18:0),1,{seed:i+1});thing('Fair stall',412+i*6.5,203,0,{seed:i+4})}for(let i=0;i<6;i++){thing('Fair stall',366+i*7,176,2,{seed:i+9});if(i<5)thing('Palm tree',352+i*27,208,0,{seed:i,h:5})}for(const z of [95,140,165])thing('Street lantern',400,z);for(let i=0;i<4;i++)thing('Picnic table',404+i*5,140+(i%2)*4);thing('Ice cream kiosk',400,122,0);for(let i=0;i<5;i++)thing('Go kart',440+i*4,120+(i%2)*3,1,{seed:i});for(const [x,z] of [[395,135],[430,185],[375,185]])thing('Street bench',x,z);for(const [x,z] of [[404,135],[440,190],[360,190]])thing('Litter bin',x,z)
 poly('Park',[[487,-20],[720,0],[720,250],[487,250]],{edge:'Hedge',pitch:42,name:'Cliff Top Holiday Park'});rect('Drive',482,100,700,107);rect('Drive',560,20,566,240);rect('Drive',640,20,646,240);for(const x of [545,580,625,661,684])for(let i=0;i<13;i++){const z=26+i*16.5;if(Math.abs(z-103)<11)continue;thing('Static caravan',x,z,x>640?3:x<560||x===625?3:1,{seed:1+(i*3+x)%12})}
 house('Village hall',513,96,0,{title:'Club House',width:13});thing('Paddling pool',513,122,0);thing('Swings',500,140);thing('Slide',510,140);for(let i=0;i<12;i++)thing('Tent',496+(i%4)*8,170+(i/4|0)*14,i&3,{seed:i+1});thing('Ticket booth',490,92,1);thing('Notice board',489,112,1,{title:'Cliff Top'})
 // ---- The promenade
 rect('Square',-338,234.9,338,271,{name:'The Promenade'});rect('Path',338,234,486,246);rect('Path',-480,234,-338,246);const steps=[-280,-190,-60,60,190,280];for(let i=0;i<68;i++){const x=-335+i*10;if(Math.abs(x)<9||steps.some(s=>Math.abs(x-s)<5.1))continue;thing('Promenade rail',x,270.6,0,{l:10})}
 for(const x of steps)thing('Lifebuoy',x+5.5,268.8,0);for(let i=0;i<34;i++){const x=-330+i*20;if(Math.abs(x)>14&&Math.abs(x+95)>16)thing(i%2?'Palm tree':'Street lantern',x,238.5,0,i%2?{seed:i,h:6+i%3}:undefined);if(Math.abs(x)>14)thing('Street bench',x+7,240,2)}
 for(const x of [-300,-240,-150,-30,30,150,240,300])thing('Telescope',x+4,268.6,0);for(const x of [-215,-35,130,310])thing('Ice cream kiosk',x,254,2);for(let i=0;i<16;i++){thing('Beach hut',-182+i*5.2,266.4,2,{seed:i+1});thing('Beach hut',200+i*5.2,266.4,2,{seed:i+7})}thing('Big wheel',-95,253,0,{r:11});for(const x of [-260,-120,45,100,260])thing('Planter',x,245,0,{seed:Math.abs(x)%5+1});for(let i=0;i<7;i++)thing('Flagpole',-60+i*20+(i===3?9:0),264,0,{seed:i+1});for(let i=0;i<17;i++)thing('Litter bin',-320+i*40,241.2);for(let i=0;i<9;i++)thing('Crazy golf hole',52+(i%5)*5,248+(i>4?9:0),0,{seed:i+1});for(const x of [-230,-20,90,220])thing('Bus shelter',x,233,2)
 // ---- The pier
 for(let i=0;i<16;i++)thing('Pier deck',0,276.6+i*12,0,{w:i<7?12:i<10?24:i<12?12:28,l:12,ends:i===15?1:0},.04);const Y=.12,at=(n,x,z,t,o)=>thing(n,x,z+13,t,o,Y);at('Helter skelter',-6,366,0);at('Carousel',6.2,366,0);at('Fair stall',-9.4,350,1,{seed:2});at('Fair stall',9.4,350,3,{seed:3});at('Fair stall',-9.4,380,1,{seed:4});at('Ice cream kiosk',9,381,3);for(const z of [275,299,323]){at('Fair stall',-3.4,z,1,{seed:z%7});at('Telescope',5,z+6)}house('Pier pavilion',0,427,2,{title:'Pavilion'}).y=Y;thing('Ticket booth',-8,267,2);thing('Ticket booth',8,267,2,{seed:2})
 // ---- Along the streets
 T.cross('Pier Street',0,150);T.cross('Marine Parade',-100,225);T.cross('Marine Parade',120,225);names(T,[['Pier Street',10.6,90,3],['Marine Parade',-14,214,0],['Queens Road',-14,72.8,0],['Albert Road',-162,90,1],['Victoria Road',178,90,3]]);for(const [x,z] of [[-7.6,130],[7.6,170],[-60,217],[60,217],[-200,217],[230,217]])thing('Litter bin',x,z);thing('Telephone box',-8.6,96,1);thing('Post box',8.6,96,3);for(const [x,z,t] of [[-8,150,1],[8,190,3],[-8,185,1]])thing('Street bench',x,z,t);thing('Cycle stand',8,140,1)
 for(const [x,z] of [[-3,60],[-140,83],[-90,83],[60,83],[130,83],[230,83],[290,83],[-230,83],[-300,83],[-167,120],[167,140],[-337,130],[343,150]])T.park(x,z);for(const [x,z] of [[-100,150],[-80,150],[-60,165],[60,150],[90,150],[110,165],[-470,165],[-440,200]])T.bay(x,z,0)
}
