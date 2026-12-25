// Breakwater Castle, a royal castle on its hill: a curtain wall with ten round
// towers and a twin-towered gate to the south; the great tower and the state
// apartments across the top of the ward, the great hall and its kitchens to the
// west, the chapel to the east, and stables and lodgings along the south wall.
// The front of every wall faces out.
import {layout} from './layout.mjs'
export function castle(m,at){
 const {house,thing,rect,poly,line}=layout(m,at),X=80,N=-82,S=52,r=6,t=1.8
 poly('Park',[[-122,-84],[-70,-118],[70,-118],[122,-84],[124,56],[84,112],[-84,112],[-124,50]],{name:'Castle Hill',pitch:19,edge:'Stone wall'});rect('Park',-42,56,42,110,{name:'Castle approach',pitch:120,edge:'None'});rect('Gravel',-3,55,3,68,{edge:'None'})
 // ---- Towers and walls. Doors in the towers open into the walls either side.
 let seed=3;const T=(x,z,turn,o)=>house('Castle tower',x,z,turn,{seed:seed++,width:13,...o}),R=6.5
 T(-X+t,N+t-R,2);T(X-t+R,N+t,1);T(X-t,S-t+R,0);T(-X+t-R,S-t,3)
 const side=(turn,line,from,to,mids)=>{const s=turn===0||turn===1?1:-1,cuts=[from,...mids.flatMap(v=>[v-r+.4,v+r-.4]),to];for(const v of mids)turn%2?house('Castle wall tower',line+s*(r-1.9),v,turn,{seed:seed++}):house('Castle wall tower',v,line+s*(r-1.9),turn,{seed:seed++})
  for(let i=0;i<cuts.length;i+=2){const a=cuts[i],b=cuts[i+1],n=Math.ceil((b-a)/28),w=(b-a)/n;for(let k=0;k<n;k++){const c=+(a+(k+.5)*w).toFixed(3),own={width:+w.toFixed(2),seed:seed++};turn%2?house('Castle wall',line,c,turn,own):house('Castle wall',c,line,turn,own)}}}
 const e=R+t-.4;side(2,N,-X+e,X-e,[-27,27]);side(1,X,N+e,S-e,[-36,6]);side(3,-X,N+e,S-e,[-36,6]);side(0,S,11.3,X-e,[41]);side(0,S,-X+e,-11.3,[-41]);house('Castle gatehouse',0,S+3,0)
 // ---- The ward
 rect('Gravel',-X+3.6,N+3.6,X-3.6,S-3.4,{name:'Castle ward'})
 house('Castle keep',-44,-43,0);house('State apartments',26,-53,0,{width:58});house('Castle great hall',-55,-7,1);house('Castle kitchens',-60.5,27,1);house('Castle chapel',37,-22,3)
 house('Castle lodgings',62,15,3);house('Castle stables',37,36.4,2);house('Castle lodgings',-35,36.4,2,{seed:9,width:26})
 // ---- Lawns, with gravel walks between, and the garden under the east wall
 const lawn=(a,b,c,d,o)=>rect('Park',a,b,c,d,{pitch:60,edge:'None',...o});lawn(-26,-41,-4,-13,{name:'Upper lawn',pitch:15});lawn(4,-41,34,-31,{pitch:14});lawn(-51,-9,-5,24,{name:'Tournament green'});lawn(5,-11,32,24,{name:'Castle green',pitch:15});lawn(36,-10,57,24,{name:'Chapel green',pitch:13});lawn(-50,-39,-30,-32,{pitch:12});lawn(-15,28,-4.5,46,{pitch:12});lawn(4.5,28,20,46,{pitch:12});lawn(57,-46,75,-32,{pitch:9});lawn(-75,-74,-62,-32,{pitch:10})
 thing('Knot garden',66.5,-66.5);for(const [x,z] of [[59.5,-54.5],[73.5,-54.5],[59.5,-49],[73.5,-49]])thing('Topiary',x,z,0,{seed:3});for(const z of [-54.5,-49])thing('Street bench',66.5,z,0)
 for(let i=0;i<9;i++)thing('Topiary',2+i*6,-50.5,0,{seed:i%2?3:1});line('Flower bed',6,-42,28,-42,5.5,0,i=>({seed:1+i%5}));line('Flower bed',-24,-42,-6,-42,6,0,i=>({seed:2+i%4}))
 // The middle of the ward: a statue on the walk up to the state apartments.
 thing('Statue',0,-26,0,{seed:2});thing('Village well',-12,28);thing('Trebuchet',-46,-26,1);for(const x of [-41,-15])thing('Cannon',x,-11.5,2);
 // A tournament on the green: the tilt, the knights' pavilions and the butts.
 thing('Tilt rail',-28,7,0,{l:28});for(let i=0;i<4;i++)thing('Pavilion',-46+i*7,-4.6,2,{seed:i});thing('Pavilion',-9,20,3,{seed:2});thing('Pavilion',-9,-3,3,{seed:1});thing('Archery butts',-46,16,1);line('Crowd barrier',-40,12.6,-16,12.6,2.4,0);line('Street bench',-39,15,-17,15,4.4,2);for(const x of [-4,4])for(const z of [-10,2,14,26])thing('Brazier',x,z)
 for(const x of [-6,6])thing('Sentry box',x,37,2,{seed:x+9});for(const x of [19,33])thing('Sentry box',x,-50,0);thing('Sentry box',-28.4,-39.5,0);for(const x of [-7.6,6.4])thing('Sentry box',x,64,0)
 for(const [x,z,q] of [[-14,-27,1],[-14,-19,1],[10,-35.5,2],[24,-35.5,2],[38,5,1],[10,8,1],[10,16,1],[26,-5,0],[45,22,2],[54,8,3]])thing('Street bench',x,z,q)
 line('Market stall',14,-3,26,-3,4,0,i=>({seed:i+2}));for(const [x,z] of [[15,18],[20,13],[25,18],[20,22],[26,11]])thing('Picnic table',x,z,0);for(const [x,z] of [[17.5,15.5],[23,20]])thing('Parasol',x,z,0,{seed:x|0})
 for(const [x,z] of [[52,2],[52,26],[-52,14],[-52,38],[-21,34],[24,33]])thing('Planter',x,z,1,{seed:(x+99)|0});for(const [x,z,q] of [[33,30,0],[41,29,1],[29,28,2]])thing('Horse',x,z,q,{seed:x+4});thing('Water trough',47,31,1);line('Straw stack',52.5,34,52.5,40,6,1);thing('Farm trailer',-52.5,-28,1)
 for(const [x,z] of [[-8,33],[9,33],[33,-12],[-29,-36],[52,8]])thing('Litter bin',x,z);for(const [x,z] of [[42,0],[50,14],[43,16]])thing('Picnic table',x,z,1);for(const [x,z] of [[36.5,-12.5],[36.5,-31]])thing('Topiary',x,z,0,{seed:3});for(const z of [-50,-60,-70])thing('Street bench',-61,z,3);thing('Pergola',66,-39,0);thing('Notice board',9,30,0,{title:'Castle'});thing('Signpost',-6,-6,0,{title:'Chapel'});line('Flower bed',-46,-29.5,-30,-29.5,5,0,i=>({seed:1+i}))
 // Outside the gate: guns on the slope, the ticket hut's boards and seats.
 thing('Notice board',12,71,0,{title:'Castle'});for(const x of [-34,-24,-14,20,30,40])thing('Cannon',x,66,0);for(const x of [-30,-20,25,35])thing('Street bench',x,74);for(const x of [-9,9])thing('Topiary',x,68,0,{seed:3});thing('Litter bin',14,70);line('Flower bed',-44,78,44,78,11,0,i=>({seed:1+i%5}))
 thing('Trebuchet',-62,74,2);thing('Trebuchet',62,74,2);for(const x of [-14,14])for(const z of [80,92,104])thing('Oak',x,z,0,{seed:z})
}
