// The city. Every street has a name and a place, and every block is written out
// by hand. Distances are metres from the middle, which is the corner of Kings
// Avenue and Queensway.
import {layout,walls} from './layout.mjs'
import {block} from './block.mjs'
import {middle} from './middles.mjs'
import {addBridge} from '../wayedit.mjs'
import {waterOf} from '../water.mjs'
import {names} from './rural.mjs'
import {hash} from '../bell-frame.mjs'
import {estateRoads} from './city-estates.mjs'
import {laneRoads,way} from './city-lanes.mjs'
export const cityLand=[[-1159,-645],[-919,-645],[-919,-800],[-640,-800],[-380,-803],[1038,-803],[1039,-499],[1239,-499],[1239,700],[1215,770],[1140,840],[1039,860],[1039,1110],[990,1199],[560,1200],[300,1224],[130,1160],[-10,1290],[-345,1290],[-345,1090],[-919,1090],[-919,905],[-1159,905]]
// How far the buildings stand from the middle of each kind of road.
export const front={Avenue:11,'High street':9.9,Street:7.55,'Side street':5.7}
const S=front.Street,A=front.Avenue,H=front['High street']
export function roads(m){
 const T=layout(m),{road}=T,ring=(x,z)=>m.ways.find(w=>w.closed&&Math.hypot(w.x-x,w.z-z)<1),W=ring(-1440,60),E=ring(1440,150),N=ring(0,-960),So=ring(-330,1290)
 const xs=(z,...l)=>l.map(x=>[x,z]),zs=(x,...l)=>l.map(z=>[x,z])
 // ---- The two avenues and the bridges that carry them
 const kings=road('Avenue','Kings Avenue',W,...xs(60,-1280,-1120,-880,-740,-600,-470,-330,-165,0,150,300,430,800,1000,1200),E);addBridge(m,kings,{style:'Tower',up:4.2,grade:.06})
 const queen=road('Avenue','Queensway',N,...zs(0,-760,-600,-180,-60,60,180,300,420,820));for(const z of [-400,640])addBridge(m,queen,{style:'Stone',up:4,grade:.06,span:26,at:{x:0,z}})
 // ---- Inside the bend of the river
 road('High street','Regent Street',...xs(180,-600,-470,-330,-165,0,150,300));road('Street','Tower Row',...xs(180,300,430))
 road('Street','Threadneedle Street',...xs(-180,-880,-740,-600,-470,-330,-165,0,150,300));road('Street','Cornhill',...xs(-60,-880,-740,-600,-470,-330,-165,0,150,300,430))
 road('Street','The Strand',...xs(300,-600,-470,-330,-165,0,150,300,430));road('Street','Fleet Street',...xs(420,-600,-470,-330,-165,0,150));road('Street','River Street',...xs(530,-600,-470,-330,-165))
 road('Street','Abbey Embankment',...xs(-300,-880,-740,-600,-470,-330,-165));road('Street','Duke Street',...zs(-165,-300,-180,-60,60,180,300,420,530))
 road('Street','South Road',So,...zs(-330,1050,900,760,650,530,420,300,180,60,-60,-180,-300));road('Street','Market Street',...zs(-470,-300,-180,-60,60,180,300,420,530))
 road('Street','Park Lane',...zs(-600,-300,-180,-60,60,180,300,420,530,650));road('Street','Exchange Street',...zs(150,-180,-60,60));road('High street','Bond Street',...zs(150,60,180,300));road('Street','Bond Street',...zs(150,300,420))
 road('Street','Lombard Street',...zs(300,-180,-60,60,180,300));road('Street','Tower Street',...zs(430,-60,60,180,300))
 // ---- West: from the park and the station out to the ring
 road('Street','Western Road',...zs(-880,-760,-600,-300,-180,-60,60,180,420,650,716,866,900,950,1050));road('Street','Station Road',...zs(-740,-760,-600,-300,-180,-60,60,180));road('Street','Park Row',...xs(180,-1120,-880,-740,-600));road('Street','Fleet Road',...xs(420,-1120,-880,-600))
 road('Street','Victoria Road',...zs(-1120,-600,-300,60,180,420,650,900));road('Street','Canal Street',...xs(-300,-1120,-880));road('Street','Mill Road',...xs(-600,-1120,-880,-740));road('Street','North Parade',...xs(-760,-880,-740))
 road('Street','Stadium Way',...xs(650,-1120,-880,-740,-600,-452,-330));road('Street','College Road',...xs(900,-1120,-880));road('Street','South Parade',...xs(1050,-880,-600,-485,-425,-330))
 // ---- The north bank
 road('Street','North Bank Road',...xs(-760,-380,-190,0,200,400,600,800,1000));road('Street','Terrace Row',...xs(-600,-380,-190,0,200,400,600,700,800,900,1000));road('Street','Cavendish Street',...xs(-460,200,400,600,800,900,1000))
 for(const [n,x,...z] of [['Crescent Road',-380,-760,-600],['Albion Street',-190,-760,-600],['Museum Street',200,-760,-600,-460],['Gower Street',400,-760,-600,-460],['Harley Street',600,-600,-460,-300],['East Road',800,-686,-600,-460,-300,-120,60],['Harbour Road',1000,-760,-680,-600,-460,-300,-120,-36,60],['Outer Road',1200,-460,-184,-120,-38,60]])road('Street',n,...zs(x,...z))
 road('Street','Wharf Road',...xs(-300,600,800,1000));road('Street','Basin Street',...xs(-120,800,1000,1200));road('Street','Cavendish Street',...xs(-460,1000,1200))
 // ---- The east and the south bank
 road('Street','East Road',...zs(800,60,240,400,480,560,700,820,890,960,1100));road('Street','Harbour Road',...zs(1000,60,168,240,400));road('Street','Harbour Road',...zs(1000,820,897,960,1100));road('Street','Outer Road',...zs(1200,60,152,240,400,560,650),[1184,738],[1108,798],[1000,820])
 road('Street','Mercer Street',...xs(240,800,900,1000,1200));road('Street','Garden Road',...xs(400,800,1000,1138,1200));road('Street','Chapel Road',...xs(560,440,600,800));road('Street','Weaver Street',...xs(700,220,440,520,600,655.5,711,800))
 road('Street','Southbank Road',...xs(820,0,220,440,520,600,655.5,711,800,875,1000));road('Street','Foundry Street',...xs(960,0,220,440,600,800,1000));road('Street','Trading Way',...xs(1100,220,440,600,800,1000))
 road('Street','Lambeth Road',...zs(0,820,960));road('Street','Tanner Street',...zs(220,700,820,960,1100));road('Street','Rope Walk',...zs(440,560,700,820,960,1100));road('Street','Coast Road',...zs(600,560,700,820,960,1100),[590,1220],[560,1330])
 estateRoads(m);laneRoads(m)
}
// The rectangle between four streets, out to the backs of their pavements.
export const cell=(x0,z0,x1,z1,[n,e,s,w]=[S,S,S,S])=>[x0+w,z0+n,x1-e,z1-s]
// Flats come in nine shapes, so a big city still loads quickly.
const flatOwn=(floors,seed)=>{const k=seed%3;return {width:28,floors:floors<15?13:floors<19?17:21,seed:k+1,scheme:[21,26,4][k]}}
export const tower=(b,width,floors,title,seed=1,o={})=>({b,own:{width,floors,seed,...(title?{title}:{}),...o.own},pad:o.pad??4,...(o.set?{set:o.set}:{})})
export const office=(title,width,floors,seed,scheme)=>({b:'City offices',own:{title,width,floors,seed,...(scheme?{scheme}:{})},pad:1.2}),flats=(width,floors,seed)=>({b:'Apartment tower',own:flatOwn(floors,seed),pad:3})
// The middle of a block: a yard for the shops that back on to it, then gardens.
export const behind=(side,{use,name,pitch=13,place,seed},what='swings')=>({draw:([x0,z0,x1,z1],cx,cz,T)=>{const D=11,q={n:[x0,z0,x1,z0+D],s:[x0,z1-D,x1,z1],w:[x0,z0,x0+D,z1],e:[x1-D,z0,x1,z1]}[side],r={n:[x0,z0+D,x1,z1],s:[x0,z0,x1,z1-D],w:[x0+D,z0,x1,z1],e:[x0,z0,x1-D,z1]}[side],l=side==='n'||side==='s',L=l?x1-x0:z1-z0
 T.rect('Yard',...q,{name:'Service yard'});for(let i=0;i<Math.floor(L/6.5);i++){const u=(l?x0:z0)+4+i*6.5,k=['Refuse bins','Loaded pallets','Refuse bins','Refuse bins','Loaded pallets'][i%5],v=side==='n'?q[1]+2:side==='s'?q[3]-2:side==='w'?q[0]+2:q[2]-2;T.thing(k,l?u:v,l?v:u,l?0:1,k==='Loaded pallets'?{seed:i%9+1}:undefined)}
 if(place)return middle(place,name,seed).draw(r,0,0,T);T.rect(use,...r,{name,pitch,edge:'Railings'});const X=(r[0]+r[2])/2,Z=(r[1]+r[3])/2,W=r[2]-r[0],H=r[3]-r[1];if(what==='swings'){T.thing('Swings',X-W*.25,Z);T.thing('Slide',X-W*.25+8,Z);T.thing('Climbing frame',X-W*.25+16,Z)}else T.thing('Fountain',X,Z);for(const [u,v,t] of [[-.35,.35,2],[.1,.35,2],[.35,-.3,0],[-.1,-.35,0],[.38,.1,3]]){T.thing('Street bench',X+u*W,Z+v*H,t);T.thing('Avenue lamp',X+u*W+3,Z+v*H)}T.thing('Picnic table',X+W*.25,Z+2);T.thing('Picnic table',X+W*.3,Z-3);T.thing('Litter bin',X+W*.2,Z+4)}})
// A courtyard to eat in, and a multi-storey with a paved court beside it.
export const food=name=>({use:'Square',name,draw:([x0,z0,x1,z1],cx,cz,T)=>{// Round a bandstand: a ring of stalls, then tables under the trees.
 const lively=x1-x0>50&&z1-z0>40;if(lively){T.thing('Bandstand',cx,cz);for(let i=0;i<10;i++){const q=i/10*Math.PI*2,u=Math.sin(q),v=Math.cos(q);if(Math.abs(u)>.93)continue;T.thing('Market stall',cx+u*14.5,cz+v*11.5,v>0?0:2,{seed:i%5+1})}}
 for(let x=x0+7;x<x1-5;x+=8.5)for(let z=z0+6;z<z1-5;z+=8.5){if(lively&&Math.hypot((x-cx)/19,(z-cz)/16)<1)continue;const k=Math.round(x*3+z*7)%6;T.thing(['Pavement cafe','Street tree','Pavement cafe','Planter','Market stall','Street tree'][k<0?k+6:k],x,z,0,{0:{seed:3},2:{seed:1},3:{seed:2},4:{seed:4}}[k])}}})
export const storeyed=name=>({use:'Square',draw:([x0,z0,x1,z1],cx,cz,T)=>{const w=Math.min(44,x1-x0-8);T.house('Multi-storey car park',cx,Math.min(z1-3,cz+18),0,{width:Math.floor(w),floors:4,title:name.slice(0,18)});for(let x=x0+5;x<x1-3;x+=9)for(let z=z0+5;z<z1-3;z+=9)if(Math.abs(x-cx)>w/2+4||z>cz+22||z<cz-22)T.thing(['Street tree','Planter','Street bench','Street tree','Avenue lamp','Cycle stand'][Math.abs(Math.round(x+z*2))%6],x,z)}})
export const pub=title=>({b:'Corner pub',own:{title}}),hotel=(title,width,floors,scheme)=>({b:'Grand hotel',own:{title,width,floors,...(scheme?{scheme}:{})}}),plaza=(gap,o={})=>({gap,use:'Square',grow:true,plaza:true,...o}),drive={gap:7,use:'Drive'}
export const court=(...more)=>({use:'Square',things:[['Street tree',-.7,-.5],['Street tree',.7,-.5],['Street tree',-.7,.5],['Street tree',.7,.5],['Planter',-.35,0,0],['Planter',.35,0,0],['Street bench',-.5,.3,0],['Street bench',.5,.3,0],['Litter bin',0,.6],['Cycle stand',.2,-.6],...more]}),service=(...more)=>({use:'Yard',things:[['Refuse bins',-.7,-.4],['Refuse bins',.7,.4],['Loaded pallets',-.2,.5],['Loaded pallets',.4,-.4],['Refuse bins',.1,-.6],...more]})
// Two rows of offices facing each other across a paved court, for the middle
// of a block.
export const inner=(name,floors=[8,6,9,7])=>({use:'Square',draw:([x0,z0,x1,z1],cx,cz,T)=>{
 const w=[40,36,32,28].find(q=>2*q+4<=x1-x0)??0,one=[44,40,36,32,28].find(q=>q+2<=x1-x0),row=w?[-w/2-1,w/2+1]:[0],W=w||one,deep=z1-z0>=52,g=Math.min(11,(z1-z0-31)/2);if(!W)return
 T.rect('Square',x0,z0,x1,z1,{name});let k=Math.round(Math.abs(cx+cz))
 for(const [turn,line] of deep?[[0,cz-g],[2,cz+g]]:[[0,cz+7]])for(const u of row){k++;T.house('City offices',cx+u,line,turn,{width:W,floors:floors[k%floors.length],seed:k%3,scheme:[3,4,16,25,21][k%5]})}
 const c=deep?cz:Math.min(z1-3,cz+13);for(let x=cx-W+4,i=0;x<cx+W-2;x+=7,i++)T.thing(['Street tree','Street bench','Planter','Pavement cafe','Street tree','Cycle stand'][i%6],x,c+(i%2?1.6:-1.6),0,{2:{seed:i%5+1},3:{seed:i%4+1}}[i%6]);if(deep)T.thing(['Sculpture','Fountain','Statue'][k%3],cx,c,0,k%3===1?undefined:{seed:k%5+1})
}})
// A city block: sides left out are closed with town houses, and the open
// corners round the towers get trees, planters and somewhere to sit.
export const cityBlock=T=>(r,o)=>{
 const has=(l,re)=>l?.some(v=>re.test(v.b??'')),big=['n','s'].some(k=>has(o[k],/^(Glass|Stepped|Spire|Round) tower/)),q={base:'Square',...o},k=o.seed??0,X=(r[0]+r[2])/2,Z=(r[1]+r[3])/2,core=X>-600&&X<430&&Z>-300&&Z<420
 // The middle of the city stands taller than the streets round it.
 if(core){q.floors??=4;for(const s of ['n','e','s','w'])q[s]=q[s]?.map(v=>v.homes?{...v,floors:v.homes[0]==='Mansion block'?6:5}:v)}
 for(const [side,n] of [['n',0],['s',1]])if(q[side])q[side]=q[side].map((v,i)=>v.plaza?{...v,with:(a,b,l)=>{const d=side==='s'?-1:1,mid=(a+b)/2;for(let j=0;j<3;j++){T.thing('Street tree',mid-3.2,l+d*(4+j*9));T.thing(j%2?'Planter':'Street bench',mid+3,l+d*(6+j*9),j%2?0:1,j%2?{seed:(k+j)%5+1}:undefined)}T.thing(['Sculpture','Statue','Fountain'][(k+i)%3],mid,l+d*31,0,{seed:k+i});v.with?.(a,b,l)}}:v)
 for(const side of ['n','s']){const l=q[side];if(!l||l.some(v=>v.homes))continue;q[side]=[{gap:0,use:'Square',grow:true,with:(a,b,z)=>corner(a,b,z,side)},...l,{gap:0,use:'Square',grow:true,with:(a,b,z)=>corner(a,b,z,side)}]}
 function corner(a,b,z,side){const d=side==='s'?-1:1;if(b-a<4)return;for(let x=a+2.4,i=0;x<b-1.5;x+=5,i++){T.thing(i%2?'Planter':'Street tree',x,z+d*3,0,i%2?{seed:(k+i)%5+1}:undefined);T.thing(i%2?'Street tree':'Pavement cafe',x,z+d*11,0,i%2?undefined:{seed:k+i})}}
 if(!big)for(const [side,n] of [['e',1],['w',2]])q[side]??=core&&(k+n)%4?[{fill:'City offices',floors:[[7,9,6],[8,6,11],[6,10,7]][(k+n)%3]}]:[{homes:[(k+n)%3?'Georgian townhouse':'Mansion block'],floors:core?6:4,back:0}]
 return block(T,r,q)
}
// Paved walks along the river, with trees, lamps and seats.
export function riverside(m,T){
 const v=waterOf(m).bodies?.find(b=>b.w.kind==='River')??waterOf(m).list?.find(b=>b.w.kind==='River'),l=v.w.line;let run=0
 for(let i=1;i<l.length;i++){const a=l[i-1],b=l[i];if(a.edge!=='Wall'||b.edge!=='Wall')continue
  const d=Math.hypot(b.x-a.x,b.z-a.z),tx=(b.x-a.x)/d,tz=(b.z-a.z)/d;for(const s of [-1,1]){const at=(p,o)=>[p.x-tz*s*(p.h+o),p.z+tx*s*(p.h+o)];T.poly('Square',[at({...a,x:a.x-tx*1.4,z:a.z-tz*1.4},1),at({...b,x:b.x+tx*1.4,z:b.z+tz*1.4},1),at({...b,x:b.x+tx*1.4,z:b.z+tz*1.4},15),at({...a,x:a.x-tx*1.4,z:a.z-tz*1.4},15)].map(p=>p.map(q=>+q.toFixed(2))),{edge:'None'})
   for(let k=run%13;k<d;k+=13){const f=k/d,p={x:a.x+(b.x-a.x)*f,z:a.z+(b.z-a.z)*f,h:a.h+(b.h-a.h)*f},n=Math.round((run+k)/13);if(T.clear&&!T.clear(...at(p,5)))continue;const [x,z]=at(p,n%2?4.2:7);T.thing(n%2?'Avenue lamp':'Street tree',x,z);const [u,w]=at({...p,x:p.x+tx*5,z:p.z+tz*5},3.4),out=Math.abs(tx)>Math.abs(tz)?(-0+(at(p,9)[1]>at(p,1)[1])?2:0):(at(p,9)[0]>at(p,1)[0]?3:1);T.thing('Street bench',u,w,(out+2)%4===0?0:(out+2)%4)}}
  run+=d}
}
// Lamps come with the road. This adds what people leave on a city pavement.
export function dress(T,axis,at,half,from,to,skip,seed=1,{trees=true,step=17}={}){
 for(let v=from+step,k=seed;v<to-8;v+=step,k++)for(const s of [-1,1]){if(skip.some(q=>Math.abs(q-v)<17))continue
  const h=hash(k*31+s*7+seed*101)%12,o=s*(half+1.15),x=axis==='x'?v:at+o,z=axis==='x'?at+o:v,turn=axis==='x'?(s>0?0:2):(s>0?1:3),back=(turn+2)%4
  const kind=(trees&&(k+(s>0?1:0))%2)?'Street tree':['Litter bin','Street bench','Planter','Newspaper stand','Telephone box','Cycle stand','Post box','Litter bin','Street clock','Bus shelter','Street bench','Planter'][h];if(kind==='Newspaper stand'||kind==='Bus shelter')T.thing(kind,axis==='x'?x:x+s*.5,axis==='x'?z+s*.5:z,back,{seed:k%5+1});else T.thing(kind,x,z,back)}
}
export const lights=(T,x,z,hx,hz)=>{for(const [sx,sz,t] of [[-1,1,0],[1,-1,2],[-1,-1,3],[1,1,1]])T.thing('Traffic light',x+sx*(hx+1.7),z+sz*(hz+1.7),t)}
const townEnd={homes:['Georgian townhouse'],floors:4,back:3,front:0}
export function centre(m){
 const T=layout(m),{thing,rect,poly,house}=T,B=cityBlock(T)
 poly('Square',[[-600,-530],[-531,-492],[-426,-442],[-271,-392],[-81,-342],[189,-292],[284,-242],[364,-192],[424,-142],[469,-92],[499,-42],[514,8],[524,60],[524,150],[514,200],[499,250],[469,300],[414,350],[339,400],[254,450],[169,500],[54,550],[-41,592],[-96,640],[-600,640]],{edge:'None',name:'City centre'})
 riverside(m,T)
 // ---- Kings Square: the monument, with the museum and the city hall above it
 rect('Square',...cell(-165,-60,0,60,[S,A,A,S]),{name:'Kings Square'});rect('Gardens',-157,-52,-11,-47);house('Museum',-126.5,-8,0,{width:56});house('City hall',-46.5,-8,0,{width:56});thing('Monument',-86,24);for(const x of [-128,-44]){thing('Fountain',x,24);thing('Statue',x,40,0,{seed:x<-100?1:2});for(const d of [-9,9]){thing('Street bench',x+d,16,0);thing('Street bench',x+d,32,2);thing('Avenue lamp',x+d*1.7,24)}}for(let i=0;i<8;i++)thing('Street tree',-152+i*19,45.5);for(let i=0;i<6;i++)thing('Flagpole',-101+i*6,3,0,{seed:i+1});for(const x of [-145,-105,-67,-27])thing('Planter',x,8,0,{seed:2});thing('Newspaper stand',-20,40,0);thing('Pavement cafe',-148,30,0,{seed:3});thing('Pavement cafe',-148,18,0,{seed:3});thing('Ice cream kiosk',-24,12,0)
 // ---- The business quarter
 B(cell(150,-60,300,60,[S,S,A,S]),{seed:101,s:[tower('Spire tower',46,80,'The Spire',1),plaza(18),tower('Glass tower',36,54,'One Quay',1)],n:[office('Lloyds',34,12,1),office('Barings',30,16,2,21),office('Mercers',34,10,0)],mid:court(['Sculpture',0,-.1,0,{seed:3}])})
 B(cell(300,-60,430,60,[S,S,A,S]),{seed:103,s:[tower('Round tower',38,44,'The Lantern',1),plaza(12),tower('Glass tower',34,50,'Meridian',2)],n:[office('Orion',36,13,2,16),office('Albion',32,16,0,25)],mid:court(['Sculpture',.1,0,0,{seed:1}])})
 B(cell(0,-60,150,60,[S,S,A,A]),{seed:105,s:[tower('Stepped tower',38,48,'',1,{set:2}),plaza(10),tower('Glass tower',32,34,'HSBC',3)],n:[office('Reuters',36,11,0,4),office('Aviva',30,14,2),tower('Stepped tower',28,24,'',2)],mid:court(['Fountain',.5,0])})
 B(cell(0,-180,150,-60,[S,S,S,A]),{seed:107,n:[tower('Glass tower',38,68,'Exchange Tower',2),plaza(14),tower('Glass tower',34,30,'Barclays',0)],s:[office('Stock Exchange',44,10,1,16),pub('The Bull and Bear'),office('Guildhall',36,8,1)],mid:court(['Sculpture',0,0,0,{seed:2}])})
 B(cell(150,-180,300,-60),{seed:109,n:[office('Rothwell',30,15,2,30),tower('Stepped tower',36,52,'',3),office('KPMG',30,16,0)],s:[tower('Round tower',34,38,'Globe House',2),plaza(16,{with:(a,b,l)=>thing('Sculpture',(a+b)/2,l-10,0,{seed:4})}),office('Deloitte',38,14,2,4)],mid:court()})
 rect('Square',307.55,-180,372,-67.55,{name:'Exchange Quay'});house('Glass tower',338,-67.55-3,0,{width:36,floors:42,seed:4,title:'Quayside'});for(let i=0;i<5;i++){thing('Street tree',314+i*12,-120);thing('Street bench',320+i*12,-126,0)}thing('Sculpture',345,-138,0,{seed:6})
 poly('Park',[[-152,-300],[-14,-300],[-14,-262],[14,-262],[14,-285],[150,-300],[215,-262],[290,-225],[322,-190],[-157,-188]],{pitch:15,edge:'None',name:'Exchange Gardens'});rect('Square',-157.6,-262,-10.8,-187.3);rect('Square',10.8,-262,250,-187.3)
 house('Apartment tower',-120,-187.7,0,flatOwn(22,4));house('City offices',-60,-187.7,0,{width:40,floors:9,seed:2,title:'Port of Albion'});house('City offices',42,-187.7,0,{width:38,floors:11,seed:0,title:'Norton Rose'});house('Glass tower',98,-190,0,{width:34,floors:32,seed:3,title:'Aldgate'});house('City offices',160,-187.7,0,{width:40,floors:10,seed:2,title:'Swift',scheme:4});house('City offices',212,-187.7,0,{width:36,floors:8,seed:1,title:'Customs House'})
 for(let i=0;i<9;i++){const x=-140+i*46;if(Math.abs(x)<30)continue;thing('Street bench',x,-236,2);thing('Avenue lamp',x+8,-238);thing('Planter',x+16,-232,0,{seed:i%5+1})}
 // ---- Offices, hotels and theatres west of the square
 B(cell(-330,-60,-165,60,[S,S,A,S]),{seed:111,s:[{b:'Department store',own:{width:46,title:'Hartnells'},pad:3},{b:'Department store',own:{width:50,title:'Selfords',floors:6,scheme:16},pad:3},'Lush','Pandora','H Samuel','Clarks'],n:[hotel('The Langham',36,7),office('BBC',34,8,2,30),hotel('Park Plaza',34,6,16)],mid:inner('Hartnells Court')})
 B(cell(-470,-60,-330,60,[S,S,A,S]),{seed:113,s:[{b:'Theatre',own:{title:'Palace Theatre'},pad:1},'Costa',{b:'Cinema'},pub('The Lamb'),{b:'Theatre',own:{title:'Lyceum',width:28},pad:1},'Pizza Express','Subway'],n:[{homes:['Georgian townhouse'],floors:4,back:6}],mid:inner('Palace Court')})
 B(cell(-600,-60,-470,60,[S,S,A,S]),{seed:115,s:[hotel('The Ritz',40,8,16),pub('The Grenadier'),hotel('Hilton',36,8,30)],n:[{homes:['Mansion block'],back:8}],mid:court(['Fountain',0,0])})
 B(cell(-330,-180,-165,-60),{seed:117,n:[office('Channel 4',32,8,2),office('Penguin',30,7,1,4),office('ITV',36,9,0,25),office('Sky',30,8,2,16)],s:[pub('The Blue Posts'),'Pret','Costa','Boots','Post Office','Greggs','Specsavers','Itsu','Leon','Tesco','Paperchase','Ryman','Barclays','Subway','Florist','Tailor'],mid:inner('Portland Court')})
 B(cell(-470,-180,-330,-60),{seed:119,n:[{homes:['Georgian townhouse'],floors:4,back:10}],s:[{homes:['Georgian townhouse'],floors:4,back:10}],e:[{homes:['Georgian townhouse'],floors:4,back:8}],w:[{homes:['Georgian townhouse'],floors:4,back:8}],mid:middle('formal','Grosvenor Square',119)})
 B(cell(-600,-180,-470,-60),{seed:121,n:[{homes:['Mansion block'],back:9}],s:[{homes:['Georgian townhouse'],floors:4,back:9}],e:[townEnd,way('Sloane Row',1),townEnd],w:[townEnd,way('Sloane Row'),townEnd]})
 B(cell(-330,-300,-165,-180),{seed:123,n:[flats(26,18,1,'Abbey House'),flats(26,14,2,'',4),flats(26,20,3,'',26),flats(26,16,5)],s:[office('Tate & Co',36,6,1,16),office('Unilever',40,8,2),office('Shell House',40,9,0,4),office('Ofcom',28,7,2,25)],mid:court()})
 B(cell(-470,-300,-330,-180),{seed:125,n:[hotel('Riverbank Hotel',38,8,4),{b:'Police station',own:{floors:3},pad:3},flats(26,15,2,'Abbey Court'),{b:'Fire station',pad:2}],s:[{homes:['Mansion block'],back:9}],mid:inner('Abbey Court')})
 B(cell(-600,-300,-470,-180),{seed:127,n:[flats(28,17,7,'',26),flats(28,21,8,'Chelsea View',30),flats(28,15,9)],s:[{homes:['Georgian townhouse'],floors:4,back:9}],e:[townEnd,way('Cheyne Walk',1),townEnd],w:[townEnd,way('Cheyne Walk'),townEnd]})
 // ---- Regent Street: the mall, the big stores and the high-street names
 B(cell(-330,60,-165,180,[A,S,H,S]),{seed:131,s:[{b:'Shopping mall',own:{title:'The Arcades',width:98},pad:1},{b:'Multi-storey car park',own:{title:'NCP',floors:5},pad:1}],n:['Next','Zara','Apple Store','Superdrug','Foyles','Hamleys',pub('The Red Lion'),'Nandos','Starbucks','Hotel Chocolat','Body Shop','Clintons','Greggs','JD Sports','Schuh','Lego','HMV'],mid:null})
 B(cell(-165,60,0,180,[A,A,H,S]),{seed:133,s:[{b:'Department store',own:{title:'Marks & Spencer',width:48,scheme:5},pad:2},'Boots','WHSmith','Uniqlo','Gap','Fat Face','Superdry','Monsoon',{b:'Department store',own:{title:'Primark',width:36,floors:4,scheme:30},pad:2}],n:[hotel('The Strand Palace',38,7,16),'Pret','Costa',office('Nationwide',30,6,1),hotel('Kings Hotel',34,6,4),'Caffe Nero','Tesco'],mid:{use:'Yard',things:[['Refuse bins',-.8,0],['Refuse bins',.8,.3],['Loaded pallets',0,.2]]}})
 B(cell(0,60,150,180,[A,H,H,A]),{seed:135,n:[tower('Glass tower',32,28,'Centre Point',0),plaza(10),office('Lloyds Bank',32,8,1,16),pub('The Crown'),office('Santander',28,7,2)],s:['Debenhams','River Island','New Look','Topshop','Waterstones','Oasis','Swarovski','Game','Currys','Specsavers','Argos','Claires','Smiggle','Costa','Subway','Vodafone'],e:['Burberry','Mulberry','Rolex','Gallery','Tiffany','Hugo Boss'],mid:service()})
 B(cell(150,60,300,180,[A,S,H,H]),{seed:137,n:[office('PwC',36,15,0,4),office('Allianz',34,10,2),tower('Glass tower',32,34,'Citi',1)],s:['Dune','Reiss','Whistles','Ted Baker','Jigsaw','Barbour',pub('Cheshire Cheese'),'Wagamama','Itsu','Leon','Five Guys','Pizza Express','Books'],w:['Prada','Gucci','Dior','Chanel','Armani','Jeweller'],mid:court()})
 B(cell(300,60,430,180,[A,S,S,S]),{seed:139,n:[tower('Stepped tower',34,30,'',4),plaza(14),office('Lloyds Register',34,11,2,16)],s:[flats(26,19,3,'Tower Wharf'),plaza(10),flats(28,16,4,'',4),{b:'Office block',own:{floors:5,ends:'Both'},pad:1}],mid:court()})
 B(cell(-470,60,-330,180,[A,S,H,S]),{seed:141,n:[{b:'Library',pad:1},'McDonalds','KFC',{b:'Amusement arcade',own:{title:'Trocadero',width:18}},{b:'Theatre',own:{title:'Apollo',width:26},pad:1},'Burger King','Chippy','Bookmaker','Dominos'],s:['Levis','Vans','Nike','Adidas','Puma','Foot Locker','Office','Size','Records','Games Workshop','Tattoo','Cobbler','Barber','Halfords','Toy Shop'],mid:service()})
 B(cell(-600,60,-470,180,[A,S,H,S]),{seed:143,n:[hotel('Dorchester',40,8,5),{b:'Department store',own:{title:'Harvey & Co',width:44},pad:3}],s:['Waitrose','Deli','Florist','Cheese Shop','Wine Bar','Tailor','Shoes','Antiques','Gallery','Books','Tea Room','Jeweller','Bakery'],mid:food('Harvey Yard')})
 B(cell(-330,180,-165,300,[H,S,S,S]),{seed:145,n:['Sports Direct','TK Maxx','Accessorize','Holland & Barrett','Savers','Poundland','Wilko','The Works','Card Factory','Bodycare','EE','O2','Three','Greggs','Costa','Superdrug','Timpson','Clarks'],s:[pub('The Old Bell'),office('Daily Post',34,7,1,4),office('The Times',38,8,0,16),office('Law Society',34,6,1),'Pret','Post Office'],mid:storeyed('Regent car park')})
 B(cell(-165,180,0,300,[H,A,S,S]),{seed:147,n:['H&M','Mango','Cos','Arket','Muji','Paperchase','Oliver Bonas','Joules','Seasalt','White Stuff','Ernest Jones','Goldsmiths','Beaverbrooks','Lakeland','Disney','Build A Bear'],s:[{b:'Theatre',own:{title:'Adelphi'},pad:1},hotel('Savoy',38,8,5),pub('The Coal Hole'),'Simpsons','Costa','Tesco',{b:'Office block',own:{floors:5,ends:'Both'},pad:1}],mid:inner('Adelphi Court')})
 B(cell(0,180,150,300,[H,H,S,A]),{seed:149,n:['Vision Express','Halifax','NatWest','TSB','Jessops','Maplin','Carphone','Millets','Blacks','Go Outdoors','Mountain','Evans Cycles','Subway','Itsu','Wasabi','Costa'],e:['Harrison','Tailor','Florist','Bistro','Wine Bar','Gallery'],s:[{homes:['Mansion block'],back:8}],mid:inner('Covent Court')})
 B(cell(150,180,300,300,[H,S,S,H]),{seed:151,n:['Barbican','Deli','Noodle Bar','Sushi','Curry House','Tapas Bar','Steak House',pub('The Anchor'),'Bakery','Tea Room','Off Licence','Newsagent','Dry Cleaner'],s:[flats(28,18,1,'Strand Court',4),flats(28,13,2),{b:'Health centre',pad:3},flats(24,20,6,'',26)],w:['Florist','Barber','Books','Records','Optician','Travel'],mid:behind('n',{use:'Park',name:'Strand Court Gardens',pitch:12},'swings')})
 B(cell(300,180,430,300),{seed:153,n:[flats(28,17,2,'Tower Reach'),flats(28,22,3,'',30),flats(28,15,1,'',4)],s:[{homes:['Mansion block'],back:8}],e:[townEnd,way('Tower Walk',1),townEnd],w:[townEnd,way('Tower Walk'),townEnd]})
 // ---- The cathedral and its close, and the river side below it
 rect('Churchyard',...cell(-330,300,-165,420),{name:'Cathedral Close',edge:'Railings',ways:[[-247.5,412.4]]});rect('Square',-270,398,-225,412.45);house('Cathedral',-247.5,408,0);for(const x of [-312,-290,-205,-183])for(let i=0;i<4;i++)thing('Oak',x,318+i*25);for(const x of [-300,-195])for(let i=0;i<3;i++)thing('Street bench',x,335+i*25,x<-250?1:3);for(const x of [-278,-217])thing('Avenue lamp',x,405)
 B(cell(-470,300,-330,420),{seed:155,n:[office('Guardian',36,6,1),'Pret','Books',office('Reach',32,7,2,4),pub('Ye Olde Mitre')],s:[{homes:['Georgian townhouse'],floors:4,back:9}],e:['Cathedral Gifts','Tea Room','Books','Bakery'],mid:inner('Printers Court')})
 B(cell(-600,300,-470,420),{seed:157,n:[{homes:['Mansion block'],back:9}],s:[{homes:['Mansion block'],back:9}],mid:inner('Strand Court')})
 B(cell(-600,180,-470,300,[H,S,S,S]),{seed:159,n:['Morrisons','Ladbrokes','Boots','Halifax','Dominos','Barber','Launderette','Hardware','Bakery','Butcher','Fishmonger','Greengrocer','Pharmacy'],s:[{homes:['Georgian townhouse'],floors:4,back:9}],e:[{homes:['Georgian townhouse'],floors:4,back:8}],mid:inner('Pimlico Court')})
 B(cell(-470,180,-330,300,[H,S,S,S]),{seed:161,n:['Iceland','Co-op','Post Office','Savers','Subway','Costa','Bookmaker','Tattoo','Records','Comics','Vape Shop','Pawnbroker','Kebab House','Curry House','Pizza'],s:[{b:'Fire station',pad:4},{b:'Health centre',own:{title:'Strand Clinic'},pad:3},{b:'Police station',own:{floors:3},pad:4},{homes:['Georgian townhouse'],floors:4,back:9}],mid:inner('Clinic Court')})
 B(cell(-165,300,0,420,[S,A,S,S]),{seed:163,n:[office('Reed',34,7,0,16),office('Inner Temple',38,6,1,4),pub('The Devereux'),office('Kings Court',34,8,2)],s:[{homes:['Georgian townhouse'],floors:4,back:9}],w:['Tailor','Books','Cafe','Bank'],mid:middle('formal','Temple Gardens',163)})
 B(cell(0,300,150,420,[S,S,S,A]),{seed:165,n:[flats(28,16,3,'',26),{b:'Office block',own:{floors:6,ends:'Both'},pad:1},flats(28,19,4,'Temple Reach')],s:[hotel('Riverside Inn',36,6,4),flats(28,14,5),flats(28,21,6,'',30)],mid:court(['Sculpture',0,0,0,{seed:2}])})
 B(cell(-600,420,-470,530),{seed:167,n:[{homes:['Mansion block'],back:9}],s:[flats(28,14,7),flats(28,18,8,'Lambeth View',4),flats(28,12,9,'',26)],e:[way('Millbank Row',1)],w:[way('Millbank Row')]})
 B(cell(-470,420,-330,530),{seed:169,n:['Newsagent','Launderette','Cafe','Chippy',pub('The Wheatsheaf'),'Barber','Off Licence','Co-op','Bookmaker','Pharmacy'],s:[flats(28,16,1,'',30),flats(28,20,2,'Paul Hamlyn'),flats(28,13,3)],mid:inner('Wheatsheaf Court')})
 B(cell(-330,420,-165,530),{seed:171,n:['Cathedral Cafe','Books','Pret','Gallery',pub('The Black Friar'),'Wine Bar','Bistro','Antiques','Tailor','Florist','Bank','Tea Room','Deli','Sushi','Costa'],s:[flats(28,17,4,'St Pauls Wharf',4),flats(28,22,5),flats(28,15,6,'',26),flats(28,19,7,'',30)],e:[townEnd,way('Playhouse Yard',1),townEnd],w:[townEnd,way('Playhouse Yard'),townEnd]})
 rect('Square',-157.45,427.55,-11,505,{name:'Temple Quay'});house('Mansion block',-125,427.55,2,{ends:'Both'});house('Grand hotel',-84,427.55,2,{title:'Thames Hotel',width:38,floors:8,scheme:30});house('Apartment tower',-38,429,2,flatOwn(23,3));poly('Park',[[-157,455],[-11,455],[-11,505],[-60,548],[-157,560]],{pitch:14,edge:'None',name:'Temple Quay Gardens'})
 rect('Square',11,427.55,176,478);house('Apartment tower',38,429,2,flatOwn(18,6));house('Apartment tower',80,429,2,flatOwn(25,2));house('Apartment tower',122,429,2,flatOwn(16,1));poly('Park',[[11,452],[158,452],[158,476],[60,505],[11,520]],{pitch:13,edge:'None'});poly('Park',[[158,308],[420,308],[330,376],[235,436],[158,470]],{pitch:14,edge:'Railings',name:'Jubilee Gardens'});thing('Big wheel',265,360,1,{r:14});thing('Ticket booth',290,372,0);thing('Bandstand',200,390);thing('Ice cream kiosk',215,360,0)
 // ---- By the bridge: the clock tower
 rect('Square',437.55,-60,508,49,{name:'Tower Quay'});rect('Square',437.55,71,508,300);poly('Park',[[446,76],[512,76],[512,118],[446,118]],{pitch:11,edge:'Railings'});poly('Park',[[446,162],[508,162],[500,190],[446,190]],{pitch:11,edge:'Railings'});thing('Fountain',478,97);for(const x of [462,494])thing('Street bench',x,97,1);thing('Pavement cafe',452,126,0,{seed:2});thing('Pavement cafe',452,152,0,{seed:4});thing('Statue',492,140,0,{seed:1});thing('Ice cream kiosk',498,152,1);house('Clock tower',470,140,3,{});for(let i=0;i<6;i++){thing('Street tree',446,85+i*36);thing('Street bench',448,100+i*36,1)}house('City offices',444,-6,3,{width:44,floors:9,seed:1,title:'Harbour Office',scheme:16});house('Grand hotel',444,212,3,{title:'Tower Hotel',width:36,floors:7,scheme:26});house('Apartment tower',444,262,3,flatOwn(14,2))
 poly('Park',[[-592,-308],[-172,-308],[-120,-318],[-250,-372],[-420,-428],[-540,-488],[-592,-520]],{pitch:15,edge:'Railings',name:'Abbey Gardens'});thing('Bandstand',-420,-360);thing('Statue',-300,-335,0,{seed:1});thing('Tennis court',-520,-370)
 // ---- Along the pavements
 const X=[-600,-470,-330,-165,0,150,300,430],Z=[-180,-60,60,180,300,420];dress(T,'x',60,6.7,-880,455,[-880,-740,...X],1);dress(T,'z',0,6.7,-255,505,Z,2);dress(T,'x',180,5.2,-600,300,X,3,{step:15});dress(T,'z',150,5.2,60,300,Z,4,{step:15})
 for(const [x,z,hx,hz] of [[0,60,6.7,6.7],[-165,60,4.25,6.7],[-330,60,4.25,6.7],[-600,60,4.25,6.7],[150,60,5.2,6.7],[300,60,4.25,6.7],[0,180,6.7,5.2],[0,-60,6.7,4.25],[0,300,6.7,4.25]])lights(T,x,z,hx,hz)
 for(const x of [-540,-400,-250,-80,75,225])T.cross('Regent Street',x,180);for(const z of [120,240])T.cross('Bond Street',150,z);for(const x of [-86,220])T.cross('Kings Avenue',x,60)
 names(T,[['Kings Avenue',14,48.5,0],['Queensway',11.6,75,3],['Regent Street',14,169.6,0],['Bond Street',160.4,74,3],['The Strand',14,292,0],['Threadneedle Street',14,-172,2],['Kings Square',-16,46,0],['Park Lane',-592,75,3],['South Road',-322,75,3],['Fleet Street',-178,412,0]])
 for(const [x,z] of [[-60,60],[60,60],[-240,60],[-420,60],[220,60],[360,60],[0,-120],[0,120],[0,240],[0,360]])for(const s of [-1,1])Math.abs(z-60)<1?thing('Bus shelter',x+s*12,z+s*8.4,s>0?2:0):thing('Bus shelter',x+s*8.4,z+s*12,s>0?1:3)
 for(const [x,z] of [[-250,-184],[-380,-64],[-200,304],[-540,304],[220,-56],[370,-64],[75,-184],[-420,416],[-100,304],[80,416],[154,-120],[304,120],[-161,0],[-334,240],[-474,120],[-604,0]])T.park(x,z)
}
