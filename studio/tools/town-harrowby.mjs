// Harrowby, the market town. Zero is the middle of its roundabout.
import {layout,walls} from './layout.mjs'
import {block} from './block.mjs'
import {behind} from './city.mjs'
import {frame,church,schoolAt,play,names} from './rural.mjs'
export const origin=[2480,-2460]
const town={homes:['Georgian townhouse'],front:0,back:11,floors:3},terrace={homes:['Victorian terrace'],front:2.2,back:11,frontEdge:['Railings','Brick wall']},villa={homes:['Edwardian villa','Interwar semi','Interwar semi'],front:5,back:14,drive:3.4,frontEdge:walls},drive={gap:7,use:'Drive'}
export function roads(m){
 const T=layout(m,origin),{road,on}=T,w=on('Market Road','x',-214),c=on('Market Road','x',-120),ring=m.ways.find(w=>w.closed&&Math.hypot(w.x-origin[0],w.z-origin[1])<1)
 road('High street','High Street',ring,[0,-110],[0,-235]);road('Street','Castle Street',[-220,-110],[0,-110],[105,-110],[220,-110]);road('Street','North Road',[-220,-235],[0,-235],[220,-235]);road('Street','Mill Street',[-220,-235],[-220,-110],w)
 road('Street','East Street',[220,-235],[220,-110],[212,-60],[150,-28],T.on('Market Lane','x',150));road('Street','London Road',ring,[0,120],[0,235],[-30,262],[-92,262],[-120,235],[-120,120],c);road('Side street','Priory Close',[0,120],[-120,120])
 road('Side street','Church Lane',[105,-110],[105,-235])
}
export function harrowby(m){
 const T=layout(m,origin),{thing,rect,poly,house,line,shops}=T
 poly('Park',[[-262,-300],[262,-300],[262,-110],[250,-20],[180,60],[190,240],[60,300],[-170,300],[-170,60],[-262,0]],{pitch:25,edge:'Hedge',name:'Harrowby'})
 block(T,[-212.45,-227.45,-9.9,-117.55],{seed:21,n:[terrace],s:[terrace,'Bakery','Books','Cheese Shop',{b:'Corner pub',own:{title:'The White Hart'}}],e:['Boots','WHSmith','Costa','Superdrug','Barclays','Greggs','Waterstones'],w:[terrace,drive],mid:behind('e',{use:'Park',name:'Mill Gardens',pitch:13},'swings')})
 block(T,[9.9,-227.45,99.35,-117.55],{seed:23,n:[town],s:[{b:'Corner pub',own:{title:'The Kings Head'}},'Tea Room','Butcher','Florist','Tailor','Antiques','Records','Deli'],w:['Lloyds','Specsavers','Argos','Post Office','Subway','Shoes','Optician'],mid:{use:'Yard',things:[['Refuse bins',-.6,0],['Refuse bins',.6,.4],['Street tree',0,-.5],['Loaded pallets',.3,.7]]}})
 // ---- Market Place: the hall in the middle, the town hall at its head
 rect('Square',110.7,-227.45,212.45,-117.55,{name:'Market Place'});house('Town hall',161,-206,0);rect('Yard',128,-228,196,-219);house('Market hall',161,-150,0);shops(1,121.5,-216,-120,['Ironmonger','Cafe','Bank','Sweet Shop','Toy Shop','Barber','Gallery','Travel','Pharmacy','Wool Shop','Bistro','Fishmonger'],31);shops(3,201.6,-216,-120,['Wetherspoon','Jeweller','Dominos','Hardware','Cobbler','Baker','Music Shop','Pet Shop','Solicitors','Halfords','Greengrocer','Tea Room'],33)
 thing('War memorial',161,-196);thing('Market cross',141,-196);thing('Fountain',181,-196);for(let i=0;i<5;i++){thing('Market stall',132,-178+i*8,1,{seed:i+1});thing('Market stall',190,-178+i*8,3,{seed:i+6})}for(const [x,z] of [[136,-122],[186,-122],[136,-190],[186,-190]]){thing('Street tree',x,z);thing('Street lantern',x+3,z+2)}for(const [x,z,t] of [[145,-192,0],[177,-192,0],[128,-130,1],[194,-130,3]])thing('Street bench',x,z,t);thing('Telephone box',130,-121,0);thing('Post box',192,-121,0);thing('Notice board',150,-121,0,{title:'Harrowby'})
 // ---- Either side of the High Street, down to the roundabout
 block(T,[-212.45,-102.45,-9.9,-26],{seed:25,n:[{b:'Library'},{...town,back:10},{b:'Cinema'},'Pizza','Opticians'],e:['Co-op','Bookmaker','Hairdresser','Dry Cleaner'],mid:{use:'Park',name:'Priory Gardens',o:{pitch:15,edge:'Railings'},things:[['Bandstand',0,.1],['Street bench',-.4,.3,0],['Street bench',.4,.3,0],['Flower bed',-.6,-.4],['Flower bed',.6,-.4],['Duck pond',-.7,.4],['Litter bin',.3,.6],['Climbing frame',.75,.4],['Swings',.9,.2]]}})
 block(T,[9.9,-102.45,206,-32],{seed:27,n:['Vet','Bank',{b:'Health centre',own:{title:'Harrowby Clinic'}},{b:'Fire station'},{...town,back:10},{b:'Police station'}],w:['Off Licence','Chippy','Launderette','Newsagent'],mid:behind('w',{use:'Park',name:'Castle Gardens',pitch:13},'fountain')})
 // ---- North Road: church, school, homes and the football ground
 block(T,[-212.45,-300,-60,-242.55],{base:'Gardens',seed:29,s:[villa]});church(frame(T,-30,-242.55,0),'St Marys',6);block(T,[0,-300,212.45,-242.55],{base:'Gardens',seed:35,s:[terrace,{...villa}]})
 // ---- South: London Road, its homes and the town's football ground
 block(T,[-112.45,127,-7.55,254],{base:'Gardens',seed:37,e:[villa],w:[villa],mid:{use:'Allotments'}});block(T,[-112.45,24,-7.55,113],{base:'Gardens',seed:39,s:[{...terrace,back:8}],e:[{...terrace}],w:[{...terrace}],mid:{use:'Park',o:{pitch:14}}})
 T.homes(1,-127.55,60,232,['Interwar semi'],{front:5,back:15,drive:3.4,frontEdge:walls,seed:41});schoolAt(frame(T,-185,40,2),'Harrowby Primary',5)
 rect('Yard',8,76,150,222,{name:'Harrowby Town FC'});rect('Playing field',42,96,112,200,{name:'Pitch'});for(let i=0;i<4;i++){thing('Grandstand',38.5,115+i*21,1,{w:20,c:0x9c2f36});thing('Grandstand',115.5,115+i*21,3,{w:20,c:0x9c2f36})}for(const x of [62,92]){thing('Grandstand',x,92.5,2,{w:28,c:0x9c2f36});thing('Grandstand',x,203.5,0,{w:28,c:0x9c2f36})}for(const [x,z] of [[36,90],[118,90],[36,206],[118,206]])thing('Floodlight',x,z);thing('Goal',77,99,0);thing('Goal',77,197,2);rect('Car park',10,78,30,220);thing('Dugout',44,140,1);thing('Dugout',44,156,1);thing('Ticket booth',32,82,3);thing('Notice board',12,80,3,{title:'Harrowby Town'})
 rect('Yard',12,28,48,62);house('Garage shop',30,55,2,{title:'Shell'});thing('Forecourt canopy',30,42.6,2);for(const x of [25.75,34.25])thing('Petrol pumps',x,42.6);thing('Price sign',14,31,0)
 T.cross('High Street',0,-60);T.cross('High Street',0,-170);T.cross('Castle Street',160,-110);names(T,[['High Street',-10.4,-34,1],['Castle Street',-20,-102.8,2],['North Road',14,-242.8,0],['London Road',8,28,3],['Church Lane',99,-122,1]]);thing('Bus shelter',7.7,-140,3);thing('Bus shelter',-7.7,-80,1);thing('Telephone box',-8.6,-125,1);thing('Post box',8.6,-122,3);for(const [x,z] of [[-7.6,-60],[7.6,-90],[-7.6,-150],[7.6,-200]])thing('Litter bin',x,z);for(const [x,z,t] of [[-8,-70,1],[8,-160,3],[-8,-190,1]])thing('Street bench',x,z,t);thing('Cycle stand',8,-75,1)
 for(const [x,z] of [[-180,-106],[-100,-106],[60,-106],[190,-106],[-150,-231],[-60,-231],[60,-231],[150,-231],[-3,150],[-3,190],[-117,150],[3,60],[-217,-180],[102.6,-160]])T.park(x,z);for(const [x,z] of [[-120,-165],[-100,-165],[-60,-180],[100,-60],[130,-60],[20,120],[20,170]])T.bay(x,z,0)
}
