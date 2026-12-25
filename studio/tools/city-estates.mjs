// The city's housing estates. Each has its own age, its own kinds of home and
// its own winding roads, closes and greens; none of them is a grid.
import {layout} from './layout.mjs'
import {estate,kinds as K} from '../estates.mjs'
import {laneHomes} from './city-lanes.mjs'
import {church,schoolAt,frame,names} from './rural.mjs'
import {hash} from '../bell-frame.mjs'
const mix=(...l)=>l
export function estateRoads(m){
 const {road}=layout(m),side=(n,...p)=>road('Side street',n,...p),street=(n,...p)=>road('Street',n,...p)
 // ---- Priory Park: a garden suburb of the thirties, south of the university
 street('Priory Avenue',[-740,650],[-737,700],[-734,752],[-722,790],[-690,814],[-640,822],[-560,832],[-515,850],[-492,888],[-487,960],[-485,1050])
 side('The Crescent',[-880,716],[-838,720],[-806,744],[-793,790],[-805,838],[-836,862],[-880,866]);side('Larch Close',[-640,822],[-643,780],[-638,728]);side('Maple Close',[-560,832],[-556,785],[-562,728])
 side('Priory Row',[-690,814],[-692,860],[-700,910],[-730,944],[-790,953],[-880,950]);side('Cedar Grove',[-487,960],[-530,957],[-572,964],[-596,990],[-600,1050]);side('Abbey Mews',[-330,760],[-385,764],[-416,785],[-424,830],[-420,880])
 side('Willow Close',[-572,964],[-590,930],[-592,886]);side('Rowan Close',[-452,650],[-455,700],[-468,752],[-464,786]);side('Ash Close',[-425,1050],[-428,1000],[-418,936]);side('Birch Close',[-700,910],[-668,922],[-654,956],[-658,1004]);side('Hazel Close',[-737,700],[-790,704],[-822,690])
 // ---- Weavers Fields: built in the nineties, east of the old streets
 street('Weavers Way',[800,480],[850,482],[912,494],[960,518],[983,560],[992,604],[1020,638],[1075,652],[1130,651],[1200,650])
 side('Loom Lane',[992,604],[940,612],[893,640],[874,690],[872,760],[875,820]);side('Bobbin Close',[1075,652],[1080,600],[1074,540],[1078,482]);side('Spindle Close',[1020,638],[1026,690],[1018,748]);side('Cotton Close',[1000,400],[1003,440],[1022,500]);side('Mill Close',[874,690],[920,700],[948,740],[944,776]);side('Thimble Close',[1130,651],[1134,700],[1130,738]);side('Shuttle Close',[912,494],[900,540],[904,566]);side('Needle Close',[1138,400],[1141,450],[1136,585])
 // ---- Primrose Hill: big houses on a road that follows the rise
 street('Primrose Hill',[600,-760],[606,-722],[642,-690],[715,-676],[800,-686],[880,-672],[950,-684],[1000,-680])
 // ---- Basin Estate: council homes of the sixties
 street('Basin Drive',[1000,-300],[1050,-298],[1086,-268],[1100,-222],[1138,-188],[1200,-184]);side('Quay Close',[1086,-268],[1096,-318],[1092,-392])
 // ---- The old terraces by the foundries: long streets of brick, back to back
 for(const [n,x] of [['Cable Street',520],['Inkerman Street',655.5],['Alma Street',711]])side(n,[x,700],[x,820])
 side('Sebastopol Row',[800,890],[690,890]);side('Foundry Crescent',[875,820],[880,860],[908,889],[1000,897]);side('Odeon Street',[900,240],[900,128]);side('Marconi Mews',[900,-460],[900,-350]);side('Nelson Close',[900,-600],[903,-556],[890,-508]);side('Harley Mews',[700,-600],[700,-512])
 street('Cutler Street',[1000,-36],[1060,-32],[1130,-42],[1200,-38]);street('Kiln Road',[1000,168],[1060,172],[1130,150],[1200,152])
}
// ---- What fills the ground between the gardens
const play=(T,r,name,seed=1)=>{const [x0,z0,x1,z1]=r,cx=(x0+x1)/2,cz=(z0+z1)/2,w=x1-x0,d=z1-z0,l=w>=d;T.rect('Park',...r,{name,edge:'Railings',pitch:15});[['Swings',-.28],['Slide',0],['Climbing frame',.28]].forEach(([t,u])=>T.thing(t,cx+(l?u*w:0),cz+(l?0:u*d),l?0:1));T.thing('Street bench',cx-(l?w*.15:w*.38),cz+(l?d*.38:d*.15),l?2:1);T.thing('Litter bin',cx+(l?w*.1:w*.38),cz+(l?d*.38:-d*.1));T.thing('Picnic table',cx+(l?w*.4:w*.3),cz+(l?d*.25:d*.4),seed&1)}
const green=(T,r,name,seed=1)=>{const [x0,z0,x1,z1]=r,cx=(x0+x1)/2,cz=(z0+z1)/2;T.rect('Park',...r,{...(name?{name}:{}),edge:['None','Hedge','None'][seed%3],pitch:11});T.thing('Street bench',cx-2,cz+1,0);T.thing(['Flower bed','Bush','Planter'][seed%3],cx+2.5,cz,0,{seed:seed%5+1})}
const plots=(T,r,name)=>{const [x0,z0,x1,z1]=r;T.rect('Allotments',...r,name?{name}:{});for(let i=0;i<3;i++)T.thing(i%2?'Greenhouse':'Garden shed',x0+3+i*(x1-x0-6)/2,z1-4,0)}
const rec=(T,r,name)=>{const [x0,z0,x1,z1]=r;T.rect('Playing field',...r,name?{name}:{});T.thing('Street bench',(x0+x1)/2,z1-1.2,2);T.thing('Litter bin',(x0+x1)/2+3,z1-1.2)}
const pond=(T,r,name)=>{const [x0,z0,x1,z1]=r,cx=(x0+x1)/2,cz=(z0+z1)/2,R=Math.min(x1-x0,z1-z0)*.24;T.rect('Park',...r,{name,edge:'None',pitch:13});T.thing('Duck pond',cx,cz,0,{size:+Math.max(.6,Math.min(1.4,R/9)).toFixed(1)});T.thing('Ducks',cx+1,cz-1);T.thing('Street bench',cx-R-4,cz,1);T.thing('Weeping willow',cx+R+3,cz-R)}
const court=(T,r,name)=>{const [x0,z0,x1,z1]=r,cx=(x0+x1)/2,cz=(z0+z1)/2;T.rect('Park',...r,{name,edge:'Hedge',pitch:14});T.rect('Yard',cx-9.5,cz-16.5,cx+9.5,cz+16.5);T.thing('Basketball court',cx,cz)}
// A yard of lock-up garages, two rows facing each other.
export const lockups=(T,x0,z0,x1,z1,seed=1)=>{T.rect('Yard',x0,z0,x1,z1,{name:'Garages'});const l=x1-x0>=z1-z0,n=Math.floor(((l?x1-x0:z1-z0)-1)/3.15),mid=l?(x0+x1)/2:(z0+z1)/2;for(let i=0;i<n;i++){const u=mid+(i-(n-1)/2)*3.15,c=[0x8d8a82,0x9c5a45][seed&1];if(l){T.thing('Garage',u,z0+6,0,{seed:1+(i*3+seed)%5,c});if(z1-z0>18)T.thing('Garage',u,z1-6,2,{seed:1+(i*7+seed)%5,c})}else{T.thing('Garage',x0+6,u,1,{seed:1+(i*3+seed)%5,c});if(x1-x0>18)T.thing('Garage',x1-6,u,3,{seed:1+(i*7+seed)%5,c})}}}
export const fill=(T,e,list)=>{const l=e.spare();let i=0;for(const r of l){const w=r[2]-r[0],d=r[3]-r[1],q=[r[0]+.8,r[1]+.8,r[2]-.8,r[3]-.8];let k=i<list.length?list[i]:null;if(k){const need={play:16,rec:44,court:34,pond:22,plots:14}[k[0]]??0;if(k[0]==='rec'?Math.max(w,d)<48||Math.min(w,d)<34:k[0]==='court'?w<22||d<36:Math.min(w,d)<need)k=['green',k[1]];i++}else k=['green'];({play,green,plots,rec,pond,court})[k[0]](T,q,k[1],i+Math.round(w));e.box(...r)}return l}
export function estates(m){
 const T=layout(m),{rect,thing,house}=T,at=(x,z,t)=>frame(T,x,z,t),log=[]
 const base=(x0,z0,x1,z1,name)=>rect('Gardens',x0,z0,x1,z1,{name})
 const shops=(turn,line,from,to,list,seed)=>{T.shops(turn,line,from,to,list,seed);const D=turn===0||turn===3?-1:1;turn%2?rect('Yard',line,Math.min(from,to),line-D*21,Math.max(from,to)):rect('Yard',Math.min(from,to),line,Math.max(from,to),line+D*21)}
 // ---- Priory Park
 base(-872.4,657.6,-337.6,1042.4,'Priory Park');shops(2,657.55,-724,-612,['Costa','Books','Chippy','Pizza','Launderette','Records','Subway','Barber','Vape Shop','Cafe','Curry House','Off Licence','Tesco','Bakery'],235);for(let i=0;i<9;i++)thing(i%3?'Refuse bins':'Loaded pallets',-718+i*12,674,2,i%3?undefined:{seed:i+1})
 schoolAt(at(-337.55,935,1),'South Road School',3);church(at(-872.45,790,3),'St Aidans',9);house('Corner pub',-470,1042.4,0,{title:'The Lamplighter'})
 let e=estate(m,[-872.4,657.6,-337.6,1042.4]);e.keep([[-879,722],[-838,726],[-812,748],[-800,790],[-811,834],[-838,856],[-879,860]]);e.box(-724,657,-612,679)
 e.homes('Priory Avenue',{list:[K.semi,K.villas,K.semi],seed:1}).homes('The Crescent',{list:[K.semi],seed:2}).homes('Larch Close',{list:[K.bungalow,K.semi],seed:3}).homes('Maple Close',{list:[K.semi,K.bungalow],seed:4}).homes('Priory Row',{list:[K.semi,K.semi,K.villa],seed:5}).homes('Cedar Grove',{list:[K.bungalow],seed:6}).homes('Willow Close',{list:[K.semi],seed:7}).homes('Rowan Close',{list:[K.semi,K.bungalow],seed:13}).homes('Ash Close',{list:[K.modern],seed:14}).homes('Birch Close',{list:[K.bungalow,K.semi],seed:15}).homes('Hazel Close',{list:[K.semi],seed:16}).homes('Abbey Mews',{list:[K.modern,K.starter],seed:8})
  .homes('Stadium Way',{list:[K.terrace,K.villas],sides:[-1,1],seed:9}).homes('South Parade',{list:[K.semi,K.terrace],seed:10}).homes('South Road',{list:[K.villas,K.semi,K.terrace],seed:11}).homes('Western Road',{list:[K.terrace,K.semi],seed:12})
 log.push(['Priory Park',e.count,fill(T,e,[['rec','Priory Rec'],['play','Priory Playground'],['plots','Cedar Allotments'],['pond','Larch Pond'],['play','Abbey Green'],['plots'],['green','Willow Green']])])
 // ---- Weavers Fields
 base(807.6,407.6,1192.4,690,'Weavers Fields');T.poly('Gardens',[[807.6,690],[1192.4,690],[1180,740],[1106,794],[1000,812.4],[807.6,812.4]]);church(at(807.55,565,3),'St Judes',6);house('Corner pub',807.55,790,3,{title:'The Weavers'});shops(3,807.55,722,770,['Co-op','Chippy','Bakery','Newsagent','Launderette','Pharmacy'],395);rect('Yard',807.55,777,822,803)
 e=estate(m,[807.6,407.6,1192.4,812.4]);e.box(807,722,830,770);e.box(807,777,826,803);e.box(807,540,877.6,590)
 e.homes('Weavers Way',{list:mix(K.modern,K.modern,K.semi),seed:21}).homes('Loom Lane',{list:[K.starter,K.modern],seed:22}).homes('Bobbin Close',{list:[K.modern],seed:23}).homes('Spindle Close',{list:[K.modern,K.starter],seed:24}).homes('Cotton Close',{list:[K.modern],seed:25}).homes('Thimble Close',{list:[K.bungalow],seed:26}).homes('Shuttle Close',{list:[K.starter],seed:27}).homes('Mill Close',{list:[K.modern,K.starter],seed:33}).homes('Needle Close',{list:[K.modern,K.bungalow],seed:28})
  .homes('East Road',{list:[K.terrace],seed:29}).homes('Garden Road',{list:[K.semi,K.starter],seed:30}).homes('Outer Road',{list:[K.semi,K.villas],seed:31}).homes('Southbank Road',{list:[K.terrace],seed:32})
 log.push(['Weavers Fields',e.count,fill(T,e,[['pond','Weavers Mere'],['play','Bobbin Park'],['rec','Garden Road Rec'],['play','Loom Green'],['plots','Weaver Allotments'],['green']])])
 // ---- Primrose Hill
 base(607.6,-752.4,992.4,-607.6,'Primrose Hill');e=estate(m,[607.6,-752.4,992.4,-607.6])
 e.homes('Primrose Hill',{list:[K.villa,K.villa,K.modern],seed:41}).homes('East Road',{list:[K.villas],seed:42}).homes('North Bank Road',{list:[K.villa,K.villas],seed:43}).homes('Terrace Row',{list:[K.villas,K.town],seed:44}).homes('Harbour Road',{list:[K.semi],seed:45})
 log.push(['Primrose Hill',e.count,fill(T,e,[['play','Primrose Gardens'],['green','Hill Green'],['plots']])])
 // ---- Basin Estate
 base(1007.6,-452.4,1192.4,-127.6,'Basin Estate');lockups(T,1012,-245,1058,-223,1);lockups(T,1150,-360,1172,-318,2);for(const [x,z,t,k] of [[1010,-330,3,1],[1010,-372,3,2],[1150,-133,0,3]])house('Apartment tower',x,z,t,{width:28,floors:[13,17,21][k-1],seed:k,scheme:[21,26,4][k-1]})
 e=estate(m,[1007.6,-452.4,1192.4,-127.6]);for(const b of [[1010,-245,1058,-223],[1150,-360,1172,-318]])e.box(...b);e.box(1007,-388,1034,-314);e.box(1134,-160,1166,-128)
 e.homes('Basin Drive',{list:[K.council,K.rows],seed:51}).homes('Quay Close',{list:[K.rows],seed:52}).homes('Cavendish Street',{list:[K.council],seed:53}).homes('Outer Road',{list:[K.rows,K.council],seed:54}).homes('Basin Street',{list:[K.council],seed:55}).homes('Harbour Road',{list:[K.council],seed:56})
 log.push(['Basin Estate',e.count,fill(T,e,[['court','Basin Courts'],['play','Basin Playground'],['play','Quay Green'],['green'],['plots']])])
 // ---- The old terraces, and what was built where some of them came down
 base(447.6,707.6,592.4,812.4);base(607.6,707.6,792.4,812.4);base(607.6,827.6,792.4,952.4);base(807.6,827.6,992.4,952.4);house('Corner pub',607.55,800,3,{title:'The Foundry'});church(at(607.55,890,3),'St Saviours',8);lockups(T,772-9,731,792.3-8,770,3)
 e=estate(m,[447.6,707.6,992.4,952.4]);e.box(607,788,626,812);e.box(607,865,677,915);e.box(762,730,785,771);const old={...K.terrace,front:0,back:9,edge:['None']}
 e.homes('Cable Street',{list:[old],seed:61}).homes('Inkerman Street',{list:[old],seed:62}).homes('Alma Street',{list:[old],seed:63}).homes('Sebastopol Row',{list:[old],seed:64}).homes('Foundry Crescent',{list:[K.rows,K.semi],seed:65})
  .homes('Weaver Street',{list:[K.terrace],seed:66}).homes('Southbank Road',{list:[K.terrace],seed:67}).homes('Rope Walk',{list:[K.terrace],seed:68}).homes('Coast Road',{list:[K.terrace],seed:69}).homes('East Road',{list:[K.terrace],seed:70}).homes('Foundry Street',{list:[K.terrace],seed:71}).homes('Harbour Road',{list:[K.terrace,K.semi],seed:72})
 log.push(['Old terraces',e.count,fill(T,e,[['play','Rope Walk Green'],['plots','Foundry Allotments'],['play','Cable Green'],['green'],['green']])])
 // ---- Short streets into the middle of what were square blocks
 for(const [name,r,list,seed,gaps] of [['Marconi Mews',[807.6,-452.4,992.4,-307.6],[K.starter,K.modern],91,[['play','Marconi Green'],['court','Vickers Court'],['green'],['green']]],['Nelson Close',[807.6,-592.4,992.4,-467.6],[K.rows,K.council],92,[['play','Cavendish Playground'],['court','Cavendish Court'],['green']]],['Harley Mews',[607.6,-592.4,792.4,-467.6],[K.town],93,[['play','Harley Green'],['pond','Harley Pond'],['green']]],
  ['Cutler Street',[1007.6,-112.4,1192.4,52.4],[{...K.terrace,front:0,edge:['None']}],94,[['plots','Cutler Allotments'],['play','Cutler Green'],['green']]],['Kiln Road',[1007.6,71,1192.4,232.4],[K.terrace,K.semi,K.terrace],95,[['play','Kiln Green'],['plots'],['green']]]]){const q=estate(m,r);q.homes(name,{list,seed});log.push([name,q.count,fill(T,q,gaps)])}
 log.push(...laneHomes(m,fill))
 // The bend of Outer Road has woods on its far side.
 T.poly('Park',[[1207.6,694],[1236,700],[1214,772],[1140,842],[1039,858],[1008,858],[1008,828.5],[1060,822],[1114,806],[1160,776],[1194,740]],{edge:'None',pitch:8,name:'Ring Road Wood'})
 // ---- Behind the shops of the Eastgate
 base(807.6,95,992.4,232.4,'Odeon Street');rect('Yard',812,92,988,106,{name:'Eastgate service yard'});for(let i=0;i<14;i++)thing(['Refuse bins','Loaded pallets','Refuse bins'][i%3],818+i*12.4,95,0,i%3===1?{seed:i+1}:undefined)
 e=estate(m,[807.6,96,992.4,232.4]);e.box(807,90,993,106);e.homes('Odeon Street',{list:[K.terrace],seed:81}).homes('East Road',{list:[K.terrace],seed:82}).homes('Harbour Road',{list:[K.terrace],seed:83}).homes('Mercer Street',{list:[K.terrace,K.semi],seed:84})
 log.push(['Odeon Street',e.count,fill(T,e,[['play','Mercer Green'],['plots'],['green']])])
 names(T,[['Priory Avenue',-731,664,3],['The Crescent',-866,722.5,2],['Abbey Mews',-344,768.5,0],['Weavers Way',814,489,2],['Primrose Hill',614.5,-744,3],['Basin Drive',1014,-291,2],['Alma Street',717.5,714,3],['Inkerman Street',662,714,3],['Cable Street',526.5,714,3],['Odeon Street',906.5,226,3],['Loom Lane',880.5,806,3],['Cedar Grove',-593.5,1036,3]])
 return log
}
