// What the emergency services put down in the road, drawn by the same means as people.
import {ramp,box,rod} from './clay.mjs'
const {abs,max,min,hypot}=Math
const cone=(x,y,z)=>max(hypot(x,z)-(.142-.158*y),-y+.03,y-.745)
export const street={
 Cone:()=>{const b=[[-.24,-.01,-.24],[.24,.78,.24]];return[
  {f:(x,y,z)=>max(cone(x,y,z),-(cone(x,y,z)+.012)),b,step:.0058,n:[900,260,80,30],slot:'Trim'},
  {f:(x,y,z)=>max(cone(x,y,z)-.0030,min(abs(y-.520)-.075,abs(y-.300)-.050)),b,step:.0058,n:[700,200,60,24],slot:'White'},
  {f:(x,y,z)=>max(box(x,y,z,0,.018,0,.205,.018,.205,.012),abs(x)+abs(z)-.345),b,step:.0058,n:[400,120,40,16],slot:'Prop'}]},
 TapePost:()=>{const b=[[-.20,-.01,-.20],[.20,1.12,.20]];return[
  {f:(x,y,z)=>rod(x,y,z,[0,.06,0],[0,1.08,0],.0175),b,step:.0062,n:[260,90,30,12],slot:'White'},
  {f:(x,y,z)=>min(max(hypot(x,z)-(.165-.5*max(0,y-.04)),-y,y-.075),max(hypot(x,z)-.027,abs(y-1.075)-.026)),b,step:.0062,n:[420,140,40,16],slot:'Prop'}]},
 // Lying along x, the head behind; its bed at the height it is carried.
 Stretcher:()=>{const b=[[-1.13,-.12,-.33],[1.13,.12,.33]];return[
  {f:(x,y,z)=>{const s=abs(z);return min(rod(x,y,s,[-1.10,-.045,.262],[1.10,-.045,.262],.0165),rod(abs(x),y,z,[.78,-.045,-.262],[.78,-.045,.262],.013))},b,step:.0068,n:[700,220,70,30],slot:'Prop'},
  {f:(x,y,z)=>box(x,y,z,0,-.012,0,.93,.026,.228,.022)-.010*ramp(.55,.62,-x)*ramp(.2,.0,abs(z)),b,step:.0076,n:[800,240,70,30],slot:'Trim'},
  {f:(x,y,z)=>min(...[-.36,.10,.52].map(k=>max(abs(x-k)-.024,box(x,y,z,0,-.012,0,.93,.030,.236,.022)))),b,step:.0068,n:[400,120,30,0],slot:'White'}]},
}
