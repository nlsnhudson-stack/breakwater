// The villages, hamlets and farms of the British map, each laid out by hand
// where its lanes meet. A frame measures from a spot by the road: u runs along
// the road and v towards it, so land behind has a negative v.
import {layout,walls} from './layout.mjs'
import {castle} from './castle.mjs'
const soft=['Hedge','Picket fence','Stone wall']
export function frame(T,x,z,turn=0,flip=1){
 const g=(u,v)=>{u*=flip;return [[x+u,z+v],[x+v,z-u],[x-u,z-v],[x-v,z+u]][turn]},t=k=>(turn+(flip<0&&k%2?4-k:k))&3
 return {T,g,rect:(use,u0,v0,u1,v1,o)=>T.poly(use,[g(u0,v0),g(u1,v0),g(u1,v1),g(u0,v1)],o),thing:(m,u,v,k=0,o)=>T.thing(m,...g(u,v),t(k),o),house:(m,u,v,k=0,o,s)=>T.house(m,...g(u,v),t(k),o,s),bay:(u,v,k,d)=>T.bay(...g(u,v),t(k),d)}
}
const beasts=(f,kind,u0,v0,u1,v1,n,seed)=>{for(let i=0;i<n;i++)f.thing(kind,u0+(u1-u0)*f.T.h(i+seed*13,3),v0+(v1-v0)*f.T.h(i+seed*17,5),Math.floor(f.T.h(i+seed,7)*4),{seed:1+Math.floor(f.T.h(i+seed,9)*40)})}
// A working farm: house and garden by the lane, yard behind, stock at the back.
export function farm(T,x,z,turn,{seed=1,flip=1,stock='Cow',title,scheme=9}={}){
 const f=frame(T,x,z,turn,flip)
 f.rect('Pasture',-62,-150,78,-60,{edge:'Hedge'});f.rect('Yard',-7,-60,56,-9,{seed,name:title});f.rect('Drive',-3,-12,4,5,{seed});f.rect('Gardens',-32,-36,-7.5,-3,{edge:['Stone wall','Picket fence','Hedge'][seed%3]});f.rect('Orchard',-62,-59,-33,-6,{edge:'Hedge'})
 f.rect('Path',-20.6,-12,-19.4,-2.6);f.house('Farmhouse',-20,-11,0,{scheme:[9,21,4,12][seed%4],seed});f.thing('Vegetable row',-26,-32,0,{seed});f.thing('Vegetable row',-26,-30.6,0,{seed:seed%5+1});f.thing('Washing line',-15,-29,0,{seed});f.thing('Flower bed',-14,-5.4,0,{seed});f.thing('Flower bed',-26,-5.4,0,{seed:seed%4+1})
 f.house('Barn',20,-32,0,{seed,width:11+seed%4});f.house('Cowshed',55,-30,3,{seed,width:22});if(seed%3===0)f.house('Barn',38,-34,0,{seed:seed+3,width:10});else{f.thing('Silo',36,-46,0,{h:9+seed%6});f.thing('Silo',42,-48,0,{h:8+seed%5})}
 f.thing('Tractor',9,-22,seed&1,{seed});f.thing('Farm trailer',9,-29,seed&1,{seed:seed+1});f.thing('Straw stack',5,-52,1,{seed});f.thing('Round bales',34,-16,0,{seed});f.thing('Round bales',40,-16,0,{seed:seed+2,n:2});f.thing('Milk churns',-4.4,-11,1);f.thing('Water trough',30,-56,0);f.thing('Water trough',10,-66,0);f.thing('Loaded pallets',28,-28,0,{seed});f.thing('Field gate',.5,-60,0);f.thing('Street lantern',26,-14,0);f.bay(2,-17,2);f.thing('Signpost',6,-1.5,0,{title:(title??'Farm').slice(0,14)});f.thing('Oak',-4,-56,0);f.thing('Oak',50,-12,0)
 beasts(f,stock,-52,-142,68,-72,stock==='Sheep'?22:14,seed);if(stock!=='Horse')beasts(f,'Horse',-50,-140,-20,-80,2,seed+4);return f
}
export const church=(f,name,seed=1)=>{f.rect('Churchyard',-25,-70,25,0,{name});f.rect('Path',-1.3,-25,1.3,1.5);f.house('Parish church',0,-24,0,{seed});f.thing('Lych gate',0,-1.5,0);f.thing('Yew tree',-17,-10);f.thing('Yew tree',17,-12);f.thing('Notice board',5,-.6,0,{title:name.slice(0,12)});f.thing('Street bench',-5,-14,1)}
export const pub=(f,title,seed=1)=>{f.rect('Yard',-14,-30,20,.6);f.rect('Car park',5.5,-26,20,-1,{name:title});f.house('Corner pub',0,-2,0,{title,seed});f.thing('Inn sign',7,.2,0,{title});for(const [u,v] of [[-10,-6],[-10,-11],[-10,-16],[-10,-21]])f.thing('Picnic table',u,v);f.thing('Parasol',-12,-8);f.thing('Planter',-6,-1,0,{seed});f.bay(16,-6,1);f.bay(16,-14,1)}
export const green=(f,w,d,seed=1)=>{f.rect('Park',-w/2,-d,w/2,0,{pitch:21,edge:'None',name:'Village Green'});f.thing('Duck pond',-w*.2,-d*.55,0,{seed});f.thing('Weeping willow',-w*.2-9,-d*.55-5);f.thing(seed%2?'Market cross':'Village well',w*.18,-d*.42);for(const u of [-w*.32,w*.05,w*.3])f.thing('Street bench',u,-2.4,0);f.thing('Litter bin',w*.36,-2.2);f.thing('Telephone box',w*.42,-1.5,0);f.thing('Post box',w*.42-2,-1.3,0);f.thing('War memorial',w*.32,-d*.7);f.thing('Oak',w*.38,-d*.8)}
export const play=(f,w,d,seed=1)=>{f.rect('Park',-w/2,-d,w/2,0,{edge:'Railings',pitch:19,name:'Playground'});f.thing('Swings',-w*.25,-d*.6);f.thing('Slide',0,-d*.6);f.thing('Climbing frame',w*.25,-d*.55);for(const u of [-w*.3,w*.3])f.thing('Street bench',u,-2,0)}
export const schoolAt=(f,title,seed=1)=>{f.rect('Yard',-19,-13,19,-1,{name:title});f.rect('Playing field',-21,-78,21,-27);f.house('School',0,-13,0,{title,seed,width:28});for(const u of [-12,-4,4])f.thing('Planter',u,-4,0,{seed});f.thing('Cycle stand',11,-5);f.thing('Flagpole',16,-4);f.thing('Climbing frame',-13,-31)}
const hallAt=(f,title,seed=1)=>{f.rect('Yard',-15,-24,8,0);f.house('Village hall',0,-3,0,{title,seed});f.thing('Notice board',-8,-1,0,{title:'Village News'});f.bay(-11,-8,1);f.bay(-11,-14,1)}
const lane=(T,name,...pts)=>T.road('Side street',name,...pts)
export const names=(T,l)=>{for(const [t,x,z,turn] of l)T.thing('Street name',x,z,turn,{title:t})}
export const cottages={front:4,back:14,drive:3.2,frontEdge:soft},close={front:2.4,back:12,frontEdge:soft}
// ---- Kingsbarrow, at the foot of the castle. Zero is its crossroads.
export function kingsbarrow(m){
 const T=layout(m,[40,-2440]),{homes,poly,shops,thing}=T,at=(x,z,t,p)=>frame(T,x,z,t,p)
 poly('Park',[[-180,-46],[196,-46],[196,46],[46,56],[46,150],[-46,150],[-46,74],[-180,60]],{pitch:27,edge:'Hedge',name:'Kingsbarrow'})
 // North side: the church, the post office and cottages. South: green and inn.
 church(at(-60,-7.6,0),"St Edmunds",3);homes(0,-7.55,-172,-88,['Cottage','Thatched cottage'],{...cottages,seed:3});shops(0,-10.6,-34,-10,['Post Office','Tea Room','Butcher'],4);T.rect('Square',-34,-10.8,-10,-7.3)
 pub(at(28,-7.6,0),'Castle Inn',2);homes(0,-7.55,52,186,['Thatched cottage','Cottage','Cottage'],{...cottages,seed:7})
 green(at(-55,7.6,2),88,62,1);homes(2,7.55,-172,-104,['Cottage','Farmhouse'],{...cottages,seed:9});hallAt(at(24,7.6,2),'Kingsbarrow Hall',2);homes(2,7.55,46,190,['Cottage','Thatched cottage'],{...cottages,seed:11})
 homes(1,-7.55,74,140,['Cottage'],{...cottages,back:16,seed:13});homes(3,7.55,38,142,['Cottage','Edwardian villa'],{...cottages,seed:15});T.rect('Allotments',-150,82,-42,138)
 thing('Bus shelter',-104,-6.6,0);thing('Bus shelter',30,6.4,2);thing('Signpost',10,-9,0,{title:'Castle'});T.cross('Church Street',-28,0);names(T,[['Church Street',-13,-7.4,0],['Castle Street',7.4,24,1]]);for(const x of [-150,-120,70,110,150])T.park(x,3);for(const z of [50,90,120])T.park(3,z)
}
// ---- Millbrook, round its windmill in the northern hills.
export function millbrook(m){
 const T=layout(m,[1000,-3740]),{homes,poly,thing}=T,at=(x,z,t,p)=>frame(T,x,z,t,p)
 poly('Park',[[-156,-46],[158,-46],[158,46],[60,60],[-156,60]],{pitch:27,edge:'Stone wall',name:'Millbrook'})
 homes(0,-5.7,-148,-52,['Cottage','Thatched cottage'],{...cottages,frontEdge:'Stone wall',seed:31});T.house('Windmill',-24,-34,0);T.rect('Path',-25,-34,-23,-4.6);thing('Round bales',-12,-42);thing('Loaded pallets',-34,-36,0,{seed:3});thing('Stile',-42,-12)
 pub(at(14,-5.7,0),'The Windmill',3);homes(0,-5.7,38,150,['Cottage','Farmhouse','Thatched cottage'],{...cottages,frontEdge:'Stone wall',seed:33})
 green(at(-20,5.7,2),70,52,2);homes(2,5.7,-148,-58,['Cottage'],{...cottages,frontEdge:'Stone wall',seed:35});hallAt(at(34,5.7,2),'Millbrook Hall',4);homes(2,5.7,48,150,['Cottage','Thatched cottage'],{...cottages,frontEdge:'Stone wall',seed:37})
 thing('Bus shelter',8,4.8,2);names(T,[['Mill Lane',-50,-5.8,0]]);for(const x of [-120,-80,70,120])T.park(x,2.4)
}
// ---- Tithe Barrow, on the western hill: a long street with a school.
export function tithe(m){
 const T=layout(m,[-3900,-910]),{homes,poly,thing,shops}=T,at=(x,z,t,p)=>frame(T,x,z,t,p)
 poly('Park',[[-44,-12],[44,-12],[62,60],[62,130],[44,250],[-44,250]],{pitch:27,edge:'Hedge',name:'Tithe Barrow'})
 church(at(-5.7,34,1),'All Saints',5);homes(1,-5.7,64,126,['Cottage','Thatched cottage'],{...cottages,seed:41});schoolAt(at(-5.7,150,1),'Barrow School',3);homes(1,-5.7,176,240,['Cottage'],{...cottages,seed:43})
 homes(3,5.7,-6,54,['Farmhouse','Cottage'],{...cottages,seed:45});green(at(5.7,92,3),66,56,3);shops(3,8.6,128,144,['Post Office','Bakery'],3);T.rect('Square',5.4,126,8.8,146);pub(at(5.7,166,3),'The Barley Mow',5);homes(3,5.7,190,244,['Thatched cottage','Cottage'],{...cottages,seed:47})
 T.cross('Tithe Lane',0,150);thing('Bus shelter',4.8,122,3);names(T,[['Tithe Lane',-5.8,8,1]]);for(const z of [80,110,200,230])T.park(2.4,z)
}
// ---- Saltmarsh, a fishing village on the flat land by the sea.
export function saltmarsh(m){
 const T=layout(m,[-2830,2480]),{homes,poly,thing,shops}=T,at=(x,z,t,p)=>frame(T,x,z,t,p)
 poly('Park',[[-126,-46],[210,-46],[210,46],[70,78],[-126,78]],{pitch:30,edge:'Hedge',name:'Saltmarsh'})
 homes(0,-5.7,-120,-14,['Cottage'],{...close,seed:51,floors:2});church(at(24,-5.7,0),'St Peters',7);shops(0,-8.6,54,78,['Chippy','Tea Room','Post Office'],5);T.rect('Square',52,-8.8,80,-5.4);homes(0,-5.7,84,204,['Cottage','Thatched cottage'],{...cottages,seed:53})
 pub(at(-90,5.7,2),'The Anchor',4);T.rect('Yard',-66,5.4,70,40,{name:'Boat yard'});for(let i=0;i<7;i++){thing(['Fishing boat','Rowing boat','Sailing boat'][i%3],-54+i*16,20,i&1,{seed:i+1},undefined);thing('Lobster pots',-60+i*16,32,0,{seed:i+1})}for(let i=0;i<5;i++)thing('Beach hut',-40+i*4.4,41,0,{seed:i+2});for(const x of [-30,30])thing('Dock light',x,36);thing('Fish boxes',58,14,0,{seed:2});thing('Mooring bollard',64,30)
 homes(2,5.7,78,204,['Cottage'],{...close,seed:55});play(at(-20,44,2),60,30);thing('Lifebuoy',0,7,2);names(T,[['Marsh Lane',-124,-5.8,0]]);for(const x of [-80,-40,100,150])T.park(x,-2.4)
}
// ---- Hollybush, east of the motorway.
export function hollybush(m){
 const T=layout(m,[3900,-1330]),{homes,poly,thing,shops}=T,at=(x,z,t,p)=>frame(T,x,z,t,p)
 poly('Park',[[-62,-156],[44,-156],[44,120],[-44,120],[-62,-10]],{pitch:27,edge:'Hedge',name:'Hollybush'})
 homes(1,-5.7,-150,-64,['Thatched cottage','Cottage'],{...cottages,seed:61});green(at(-5.7,-30,1),60,54,4);pub(at(-5.7,18,1),'The Holly Bush',6);homes(1,-5.7,40,114,['Cottage','Farmhouse'],{...cottages,seed:63})
 homes(3,5.7,-150,-86,['Cottage'],{...cottages,seed:65});church(at(5.7,-56,3),'St Marys',9);shops(3,8.6,-24,-8,['Post Office','Delicatessen'],7);T.rect('Square',5.4,-26,8.8,-6);hallAt(at(5.7,8,3),'Hollybush Hall',6);homes(3,5.7,26,114,['Thatched cottage','Cottage'],{...cottages,seed:67})
 thing('Bus shelter',4.8,-3,3);names(T,[['Holly Lane',5.8,20,3]]);for(const z of [-130,-100,60,90])T.park(-2.4,z)
}
// ---- Orchard End, among its apple trees.
export function orchardEnd(m){
 const T=layout(m,[3450,750]),{homes,poly,thing}=T,at=(x,z,t,p)=>frame(T,x,z,t,p)
 poly('Park',[[-44,-40],[44,-40],[66,40],[66,90],[44,220],[-44,220]],{pitch:27,edge:'Hedge',name:'Orchard End'});T.rect('Orchard',-88,-38,-30,60,{edge:'Hedge'});T.rect('Orchard',34,120,88,218,{edge:'Hedge'})
 homes(1,-5.7,-30,56,['Cottage'],{...close,seed:71});pub(at(-5.7,84,1),'The Cider Press',7);schoolAt(at(-5.7,128,1),'Orchard School',5);homes(1,-5.7,154,214,['Cottage','Thatched cottage'],{...cottages,seed:73})
 homes(3,5.7,-30,30,['Thatched cottage','Farmhouse'],{...cottages,seed:75});green(at(5.7,64,3),60,58,5);hallAt(at(5.7,108,3),'Cider Hall',3);homes(3,5.7,126,214,['Cottage'],{...close,seed:77})
 thing('Bus shelter',4.8,98,3);T.cross('Orchard Lane',0,128);names(T,[['Orchard Lane',5.8,-34,3]]);for(const z of [0,30,170,200])T.park(2.4,z)
}
// ---- Priory Cross: the ruins, a tea garden and a few cottages.
export function priory(m){
 const T=layout(m,[-1500,-2700]),{poly,thing}=T,z=T.on('Priory Road','x',0)[1]
 poly('Park',[[-60,z-96],[60,z-96],[66,z+5],[-66,z+5]],{pitch:24,edge:'Stone wall',name:'Priory Cross'});T.house('Priory ruins',0,z-30,0,{width:18});T.rect('Path',-1.5,z-31,1.5,z-5);T.house('Thatched cottage',-36,z-26,0,{title:'Tea garden',seed:3});for(let i=0;i<4;i++)thing('Picnic table',-46+i*5,z-20);thing('Notice board',5,z-12,0,{title:'The Priory'});T.rect('Car park',26,z-34,58,z-12,{name:'Priory car park'});T.bay(32,z-28,0);T.bay(38,z-28,0);thing('Telescope',12,z-70);for(const x of [-14,14])thing('Street bench',x,z-24,0)
}
// The lanes that tie the villages together, laid before joinUp.
export function lanes(m,road,{market,seaside,of}){
 const L=(n,...p)=>road('Country lane',n,...p.map(q=>Array.isArray(q)?{x:q[0],z:q[1]}:q)),S=(t,n,...p)=>road(t,n,...p.map(([x,z])=>({x,z})))
 S('Street','Church Street',[-160,-2440],[40,-2440],[250,-2440]);S('Street','Castle Street',[40,-2290],[40,-2440]);L('Castle Hill',[40,-2440],[56,-2560],[-10,-2690],[60,-2800],[60,-2852])
 L('Kings Lane',[250,-2440],[700,-2360],[1200,-2540],[1650,-2460],of('market','w'));L('Mill Lane',[330,-3090],[430,-2900],[390,-2650],[250,-2440])
 S('Side street','Mill Lane',[1160,-3740],[840,-3740]);S('Side street','Tithe Lane',[-3900,-930],[-3900,-655]);L('Barrow Lane',[-3900,-655],[-4060,-200],[-4080,500],[-3900,1200],[-3440,1790])
 S('Side street','Marsh Lane',[-2965,2480],[-2610,2480]);L('Saltmarsh Lane',[-2610,2480],[-2300,2420],[-1900,2336])
 S('Side street','Holly Lane',[3900,-1205],[3900,-1500]);L('Market Lane',[3900,-1500],[3700,-1950],[3050,-2300],market)
 S('Side street','Orchard Lane',[3450,705],[3450,980]);L('Cider Lane',[3450,980],[3300,1500],[2850,2050],seaside)
}
export function villages(m){
 castle(m,[60,-2920]);kingsbarrow(m);millbrook(m);tithe(m);saltmarsh(m);hollybush(m);orchardEnd(m);priory(m)
}
// Farms, each by a lane: the lane, where along it, and which way it faces.
export function farms(m){
 const T=layout(m,[0,0]),list=[
  ['Mill Lane','x',1330,0,'Sheep','Hilltop Farm'],['Mill Lane','x',730,2,'Sheep','Stonewall Farm'],['Tithe Lane','z',-2090,1,'Cow','Abbey Farm'],['Tithe Lane','x',-3000,0,'Cow','Tithe Farm'],['Tithe Lane','z',-1240,3,'Horse','Barrow Stables'],
  ['Marsh Lane','x',-2640,2,'Cow','Marsh Farm'],['Marsh Lane','z',1960,1,'Sheep','Saltings Farm'],['Holly Lane','x',2800,0,'Cow','Holly Farm'],['Holly Lane','z',-560,3,'Horse','Ridge Stables'],['Orchard Lane','z',100,1,'Cow','Orchard Farm'],
  ['Kings Lane','x',560,2,'Cow','Kings Farm'],['Kings Lane','x',960,0,'Sheep','Lower Farm'],['Market Lane','x',3380,2,'Cow','Drovers Farm'],['Cider Lane','z',1680,1,'Sheep','Cider Farm'],['Barrow Lane','z',820,3,'Cow','West Farm'],['Castle Road','z',-1900,3,'Horse','Castle Stables'],['Abbey Road','x',-1760,2,'Cow','Whitefield Farm'],['Priory Road','x',-2060,2,'Cow','Priory Farm']]
 list.forEach(([road,k,v,turn,stock,title],i)=>{const [x,z]=T.on(road,k,v,9999),d=road.endsWith('Road')?15:13,[dx,dz]=[[0,-d],[-d,0],[0,d],[d,0]][turn];farm(T,x+dx,z+dz,turn,{seed:i+1,flip:i%2?-1:1,stock,title})})
}
