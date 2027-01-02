// Hudson Land, the theme park east of the Metrocentre. Lays it on the saved map, and
// lays it afresh when run again; nothing outside it is touched.
//   node tools/hudson-land.mjs            say what it would do
//   node tools/hudson-land.mjs --write    do it
import {fileURLToPath} from 'node:url'
import path from 'node:path'
import {layout} from './layout.mjs'
import {loadMap,saveMap} from '../store.mjs'
import {pieceAt,pieces,pieceName} from '../rides.mjs'
export const at=[1050,-1180],wide=300,deep=190
const mark='hudson' // everything laid here says so, which is how it is found again
export function clear(m){for(const k of ['objects','buildings','areas','ways','spots','cars'])if(m[k])m[k]=m[k].filter(o=>o.by!==mark);delete m.park}
export function hudsonLand(m){
 clear(m);const had=Object.fromEntries(['objects','buildings','areas','ways','spots','cars'].map(k=>[k,new Set(m[k])])),T=layout(m,at),{rect,poly,thing,road,line,bay,shops}=T
 // ---- The ground: lawn all round, paving where people walk
 road('Street','Hudson Way',[-128,220],[-40,220],[60,220],[150,220],[236,220])
 rect('Park',0,0,wide,deep,{pitch:400,edge:'Railings',name:'Hudson Land'})
 rect('Square',8,64,wide-8,182,{open:true,edge:'None',name:'Hudson Land'});rect('Square',122,180,158,212,{open:true,edge:'None',name:'Hudson Gate'})
 rect('Square',20,203,260,212,{open:true,edge:'None',name:'Hudson Way'})
 rect('Park',0,229,wide,284,{pitch:300,edge:'Hedge',name:'Hudson Car Park'});for(const [x,n] of [[30,'Comet'],[74,'Galleon'],[170,'Gallopers'],[214,'Wheel']]){rect('Car park',x,234,x+36,280,{name:n+' car park',edge:'None',full:86});thing('Notice board',x+18,232.6,2,{title:n.toUpperCase()});rect('Path',x+14,226,x+22,234,{open:true,edge:'None'})}
 rect('Path',134,226,146,240,{open:true,edge:'None'});T.cross('Hudson Way',140,220);T.cross('Hudson Way',48,220);T.cross('Hudson Way',232,220)
 // Lawns: each ride stands on one, with paving for the queue, and more between the walks and by the fence.
 const lawn=(x0,z0,x1,z1)=>rect('Park',x0,z0,x1,z1,{open:true,edge:'None',pitch:400,name:'Hudson Land'}),trees=(z,...xs)=>xs.forEach((x,i)=>thing(['Street tree','Cherry','Silver birch'][i%3],x,z,i&3,{seed:1+i%3}))
 for(const [x,z,w,front] of [[38,104,17,4.6],[84,104,13,4.8],[140,106,13,7],[194,101,13,9],[236,104,11,4.6],[38,148,17,5.6],[84,148,13,4.8],[192,148,14,7.4],[236,148,12,3.6]])lawn(x-w,z-10,x+w,z+front)
 for(const [x0,x1] of [[16,50],[74,108],[172,208],[220,250]])lawn(x0,168,x1,182);lawn(260,166.5,291,182);lawn(262,94,290,118);lawn(0,190,121,203);lawn(159,190,wide,203)
 trees(95.5,24,50,74,95,130,150,183,205,228,245);trees(139.5,23,52,74,95,181,203,227,246);trees(180,18,26,34,42,78,86,94,102,176,186,196,206,224,234,244);trees(196.5,8,22,36,50,64,78,92,106,172,186,200,214,228,242,256,270,284)
 for(const [x,z] of [[27,175],[40,172],[80,173],[97,175],[178,173],[190,176],[202,173],[226,175],[240,173],[28,108],[49,108],[74,108],[130,113],[150,113],[245,107],[74,151],[95,151],[247,150]])thing('Flower bed',x,z,0,{seed:1+(x+z)%5})
 // ---- The rides
 const C=[150,56];thing('Coaster station',...C);for(let i=0;i<pieces();i++){const [x,,z]=pieceAt(i);thing(pieceName,C[0]+x,C[1]+z,0,{n:i})}
 const rides=[['Ferris wheel',38,104,{r:16,n:16}],['Swing ship',84,104],['Gallopers',140,106],['Chair swing',194,101],['Drop tower',236,104],['Dodgem hall',38,148],['Longship',84,148],['Waltzer',192,148],['Junior wheel',236,148]]
 for(const [master,x,z,own] of rides)thing(master,x,z,0,own)
 thing('Helter skelter',272,106);thing('Ticket booth',266,113,0,{seed:2});thing('Trampoline',276,118);thing('Paddling pool',270,146)
 // ---- The street in from the gate, and the square at its head
 thing('Park gate',140,186);const eat=['BURGERS','CANDY FLOSS','HOT DOGS','ICE CREAM','DONUTS','PIZZA','FISH AND CHIPS','SLUSH']
 for(let i=0;i<3;i++){thing('Park kiosk',124.5,150+i*10,1,{seed:i+1,title:eat[i]});thing('Park game stall',155.5,150+i*10,3,{seed:i+1})}
 for(let i=0;i<4;i++)thing('Park flower island',140,136+i*12.5,0,{seed:i+1});thing('Fountain',113,128);thing('Big screen',166,130,0)
 for(const [x,z] of [[140,142],[140,155],[140,168]])for(const s of [-1,1])thing('Avenue lamp',x+s*6.5,z)
 // ---- The walk along the front of the coaster
 const top=77;for(const [x,i] of [[24,3],[66,4],[98,5]])thing('Park kiosk',x,top-5.5,0,{seed:i,title:eat[i]});for(const [x,i] of [[182,4],[196,5],[210,0],[224,2]])thing('Park game stall',x,top-6,0,{seed:i});thing('Park kiosk',240,top-5.5,0,{seed:6,title:eat[6]});thing('Park kiosk',258,top-5.5,0,{seed:1,title:eat[7]})
 for(let x=20;x<=280;x+=20)if(Math.abs(x-140)>24)thing('Park flower island',x,86.5,0,{seed:x%7+1,r:1.5})
 // ---- Somewhere to sit and eat
 for(let i=0;i<12;i++)thing('Park picnic table',263+(i%4)*7.5,168.6+Math.floor(i/4)*4.6,i%4===2?1:0,{seed:1+i%6});thing('Coffee cart',254,158,0,{seed:2});thing('Ice cream kiosk',286,158,2)
 for(let i=0;i<4;i++)thing('Park picnic table',20+i*8.6,169.6,i&1,{seed:1+i});for(let i=0;i<5;i++)thing('Park picnic table',i<2?118:162,i<2?142+i*7:142+(i-2)*9,1,{seed:2+i});thing('Bandstand',62,174);for(let i=0;i<4;i++)thing('Street bench',54+i*5.4,166.5,2)
 // ---- Lamps, bins, benches, bunting and signs
 for(const z of [90,131,166])for(let x=14;x<=286;x+=17)if(Math.abs(x-140)>12)thing((x-14)/17%3===1?'Litter bin':'Avenue lamp',x,z)
 for(const z of [92.5,133.5])for(const x of [60,62.2,108,110.2,168,214,216.2,252])thing('Street bench',x,z,z<100?0:2)
 for(const [a,b,z] of [[60,110,88],[170,250,88],[60,110,132],[170,250,132],[60,110,166],[170,250,166]])line('Bunting',a,z,b,z,20);thing('Town map',131,172,0);thing('Town map',60,128,0);thing('Town map',222,128,0);thing('Telephone box',161,178,0)
 thing('Signpost',-100,212,1,{title:'Hudson Land'});line('Street lantern',-90,212.6,250,212.6,34,0);thing('Bus shelter',92,213,0);thing('Bus shelter',190,213,0);for(let i=0;i<11;i++)if(Math.abs(i-5)>1)thing('Bollard',122+i*3.6,211)
 line('Street tree',6,8,6,180,13);line('Street tree',294,8,294,180,13);line('Street tree',14,6,286,6,15);for(let x=166;x<290;x+=13)thing('Street tree',x,186.5);for(let x=12;x<118;x+=13)thing('Street tree',x,186.5)
 for(const x of [112,168])thing('Floodlight',x,70,0,{h:16});for(let i=0;i<3;i++)thing('Hire bikes',104-i*7,206,0)
 // ---- Where visitors walk: crossings of the walks, and the ways between them
 const X=[15,61,112,140,168,214,256,284],Z=[82,127.5,164],nodes=[],links=[],id=(x,z)=>{let i=nodes.findIndex(n=>n[0]===x&&n[1]===z);if(i<0)i=nodes.push([x,z])-1;return i}
 const joined=(list)=>{for(let i=1;i<list.length;i++)links.push([id(...list[i-1]),id(...list[i])])}
 for(const z of Z)joined(X.filter(x=>!(x===140&&z!==127.5)).map(x=>[x,z]));for(const x of X)if(x!==140)joined([[x,82],[x,104],[x,127.5],[x,146],[x,164]]);joined([[132.5,127.5],[132.5,146],[132.5,164],[132.5,178],[135,194],[135,208]]);joined([[147.5,127.5],[147.5,146],[147.5,164],[147.5,178],[145,194],[145,208]]);joined([[112,164],[132.5,178]]);joined([[168,164],[147.5,178]]);joined([[112,127.5],[132.5,127.5],[140,127.5],[147.5,127.5],[168,127.5]])
 joined([[30,207.5],[92,207.5],[135,208],[145,208],[190,207.5],[250,207.5]])
 // Places worth stopping at, and what people look at from there: 0 watch, 1 chat, 2 photograph, 3 eat.
 const spots=[],spot=(x,z,tx,tz,k)=>spots.push([x,z,Math.atan2(tz-z,tx-x),k])
 for(const [,x,z] of rides)for(const [dx,k] of [[9.5,0],[10.8,2],[-10.5,0],[-11.8,1],[12,3]])spot(x+dx,z+15+Math.abs(dx)%2,x,z,k)
 for(let i=0;i<14;i++){const x=70+i*12;spot(x,80+i%3*1.3,x+14,40,i%4===0?2:i%3===0?3:0)}for(let i=0;i<6;i++){const a=i*1.047;spot(113+4.6*Math.cos(a),128+4.6*Math.sin(a),113,128,[1,3,2][i%3])}for(let i=0;i<5;i++)spot(160+i*2.6,136+i%2*1.6,166,130,i%2?3:0)
 for(const z of [146,158,170])for(const s of [-1,1])for(let k=0;k<2;k++)spot(140+s*(4.6+k*.9),z+k*1.1,140+s*12,z,k?3:1)
 m.park={nodes:nodes.map(([x,z])=>[x+at[0],z+at[1]]),links,spots:spots.map(([x,z,a,k])=>[x+at[0],z+at[1],a,k])}
 const n={};for(const k in had){n[k]=0;for(const o of m[k]??[])if(!had[k].has(o)){o.by=mark;n[k]++}}return n
}
if(process.argv[1]&&path.resolve(process.argv[1])===fileURLToPath(import.meta.url)){
 process.chdir(path.join(path.dirname(fileURLToPath(import.meta.url)),'..'))
 const m=loadMap('British map'),n=hudsonLand(m);console.log(JSON.stringify(n));if(process.argv.includes('--write'))console.log('Saved',saveMap(m))
}
