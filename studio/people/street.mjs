// What the emergency services put down in the road, drawn by the same means as people.
import {ramp,box,rod,curve,noise,crease} from './clay.mjs'
const {abs,max,min,hypot}=Math
const cone=(x,y,z)=>max(hypot(x,z)-(.142-.158*y),-y+.03,y-.745)
// Over somebody lying on their back along x, the head behind.
const over=curve([[-1.02,.004,.30],[-.94,.10,.30],[-.82,.255,.115],[-.66,.225,.105],[-.56,.225,.215],[-.36,.262,.225],[-.10,.215,.215],[.10,.215,.205],[.40,.172,.190],[.72,.140,.175],[.86,.255,.150],[.96,.200,.15],[1.04,.010,.25]],220)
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
 // One length of ladder, seven rungs; several make a long one.
 Ladder:()=>{const b=[[-.06,-.01,-.26],[.06,1.99,.26]];return[
  {f:(x,y,z)=>box(x,y,abs(z),0,.98,.215,.034,.98,.0135,.004),b,step:.0072,n:[500,180,60,24],slot:'Trim'},
  {f:(x,y,z)=>{const k=Math.round((y-.14)/.28);return rod(x,y,z,[0,.14+.28*max(0,min(6,k)),-.205],[0,.14+.28*max(0,min(6,k)),.205],.0165)},b,step:.0066,n:[560,210,70,28],slot:'White'}]},
 Sheet:()=>[{f:(x,y,z)=>{const s=abs(z),h=over.at(x,0),w=over.at(x,1),lie=.012+.010*noise(x*6,3,z*6),fold=.016*(crease(x*7+z*4,2,z*9)-.35)+.008*noise(x*17,1,z*17),top=lie+(h+fold)*ramp(w+.13,w*.55,s)*ramp(1.06,.99,abs(x-.01));return max((y-top)*.75,-y-.020,box(x,y,z,0,.2,0,1.06+.02*noise(z*5,1,4),.5,.43+.03*noise(x*4,1,2)))},b:[[-1.12,-.05,-.50],[1.12,.36,.50]],step:.0120,n:[3000,900,260,80],slot:'Trim'}],
 // A case on two wheels, standing up, its handle drawn out; x is the way its owner goes.
 Suitcase:()=>{const b=[[-.17,-.01,-.24],[.17,1.05,.24]],shell=(x,y,z)=>box(x,y,z,0,.335,0,.118,.285,.195,.045);return[
  {f:(x,y,z)=>shell(x,y,z)+.0045*ramp(.35,.75,Math.cos(z*72))*ramp(.19,.15,abs(z))*ramp(.60,.56,y)*ramp(.07,.11,y),b,step:.0062,n:[1500,420,120,40],slot:'Prop'},
  {f:(x,y,z)=>{const s=abs(z);return min(rod(x,y,s,[-.095,.56,.085],[-.095,1.0,.085],.0085),rod(x,y,z,[-.095,1.0,-.088],[-.095,1.0,.088],.0135),box(x,y,z,.02,.632,0,.045,.011,.062,.008))},b,step:.0052,n:[420,140,44,20],slot:'Trim'},
  {f:(x,y,z)=>min(max(hypot(x+.085,y-.040)-.040,abs(abs(z)-.150)-.017),box(abs(x),y,abs(z),.085,.040,.150,.02,.03,.014,.006),max(abs(x)-.0045,-shell(x,y,z)-.01,shell(x,y,z)-.0035)),b,step:.0058,n:[700,200,60,20],slot:'Sole'}]},
}
