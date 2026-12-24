// Breakwater Castle: a curtain wall with towers at its corners, a gatehouse to
// the south, and a yard round the keep. The front of every wall faces out.
import {layout} from './layout.mjs'
export function castle(m,at){
 const {house,thing,rect,poly,line}=layout(m,at),R=45,D=44,g=8.5
 poly('Park',[[-120,-80],[-60,-120],[70,-118],[125,-70],[125,60],[80,112],[-80,112],[-125,50]],{name:'Castle Hill',pitch:44,edge:'Stone wall'});rect('Path',-3,49,3,58);thing('Notice board',12,58,0,{title:'Castle'});for(const x of [-30,-22,24,32])thing('Street bench',x,70);line('Trebuchet',-60,70,-60,70,9,2)
 // Corner towers stand proud of the walls; their doors face the yard.
 rect('Yard',-R+1,-D+1,R-1,D-1,{name:'Castle yard'});rect('Park',-R+4,-D+4,-14,D-20,{name:'Castle green',pitch:30,edge:'None'});rect('Park',18,-D+4,R-5,D-24,{name:'Castle garden',pitch:16,edge:'None'})
 const T=(x,z,turn,o)=>house('Castle tower',x,z,turn,o)
 T(-R+1.8,-D-3.5,2,{seed:3});T(R+3.5,-D+1.8,1,{seed:4});T(R-1.8,D+3.5,0,{seed:5});T(-R-3.5,D-1.8,3,{seed:6})
 // North, east and west walls, then the south wall either side of the gate.
 const w=(2*R-13.4)/3,v=(2*D-13.4)/3;for(let i=-1;i<2;i++){house('Castle wall',i*w,-D,2,{width:+w.toFixed(2),seed:i+4});house('Castle wall',R,i*v,1,{width:+v.toFixed(2),seed:i+8});house('Castle wall',-R,i*v,3,{width:+v.toFixed(2),seed:i+12})}
 const s=R-6.7-g;for(const e of [-1,1])house('Castle wall',e*(g+s/2),D,0,{width:+s.toFixed(2),seed:e+16});house('Castle gatehouse',0,D+2.6,0)
 house('Castle keep',2,-13,0)
 // The yard: chapel, stables and stores, the well and the guns.
 house('Barn',-34,2,0,{width:10,seed:3});house('Village hall',-32,-22,0,{title:'Great Hall',width:12});house('Thatched cottage',31,-26,0,{seed:5});house('Thatched cottage',30,-12,3,{seed:8})
 thing('Village well',-7,20);thing('Trebuchet',26,20,2);for(const x of [-5,5]){thing('Brazier',x,30);thing('Cannon',x*2.6,36,0)}for(const [x,z] of [[-12,-4],[16,-4],[-22,30],[24,33]])thing('Brazier',x,z);for(const [x,z,t] of [[-22,8,1],[-26,12,0],[-20,14,2]])thing('Horse',x,z,t,{seed:x+40})
 thing('Water trough',-24,4,1);line('Market stall',10,8,10,22,4.6,3,i=>({seed:i+2}));line('Straw stack',-38,22,-38,28,6,1);thing('Notice board',10,40,0,{title:'Castle'});for(const [x,z] of [[-12,24],[14,30]])thing('Street bench',x,z,1);thing('Litter bin',9,33)
}
