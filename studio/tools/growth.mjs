// How the towns and villages have grown: one or two newer lanes each, drawn by
// hand, with homes along them and a green or a play area in what is left.
import {layout} from './layout.mjs'
import {names} from './rural.mjs'
import {estate,kinds as K} from '../estates.mjs'
import {fill} from './city-estates.mjs'
const village=[K.cottages,K.bungalow,K.modern,K.villa],town=[K.semi,K.starter,K.terrace,K.bungalow,K.villas]
// `land` is the ground the lane stands on, `in` the part of it homes may use.
export const lanes=[
 {name:'Weavers Rise',place:'Ashworth',pts:[[-2660,-2620],[-2720,-2626],[-2768,-2662],[-2784,-2722],[-2758,-2780],[-2700,-2800]],in:[-2842,-2862,-2703,-2548],list:town},
 {name:'Fullers Way',place:'Ashworth',pts:[[-2480,-2835],[-2476,-2888],[-2440,-2928],[-2380,-2936],[-2322,-2912]],in:[-2612,-2996,-2262,-2876],list:town},
 {name:'Orchard Way',place:'Harrowby',pts:[[2700,-2640],[2756,-2646],[2806,-2612],[2818,-2552],[2770,-2506]],in:[2708,-2762,2884,-2452],list:town},
 {name:'Fair Lane',place:'Harrowby',pts:[[2360,-2300],[2300,-2296],[2248,-2318],[2212,-2286],[2228,-2228],[2290,-2202]],in:[2150,-2384,2320,-2146],list:town},
 {name:'Dune View',place:'Sandhaven',pts:[[2662,2410],[2664,2344],[2640,2304],[2590,2292],[2536,2308]],in:[2486,2232,2764,2338],list:[K.bungalow,K.semi,K.modern]},
 {name:'Smithy Lane',place:'Kingsbarrow',pts:[[40,-2330],[100,-2326],[160,-2340],[214,-2322]],in:[88,-2392,262,-2266],list:village},
 {name:'Abbots Lane',place:'Kingsbarrow',pts:[[-130,-2440],[-132,-2492],[-108,-2534],[-52,-2552]],in:[-206,-2616,-24,-2486],list:village},
 {name:'Brook Lane',place:'Millbrook',pts:[[943,-3740],[941,-3692],[966,-3660],[1020,-3645],[1080,-3656]],in:[868,-3680,1134,-3592],list:village},
 {name:'Glebe Lane',place:'Tithe Barrow',pts:[[-3900,-722],[-3852,-724],[-3808,-758],[-3798,-818],[-3828,-868]],in:[-3846,-934,-3738,-676],list:village},
 {name:'Net Lane',place:'Saltmarsh',pts:[[-2749,2480],[-2751,2432],[-2722,2396],[-2666,2386],[-2612,2402]],in:[-2776,2330,-2560,2436],list:village},
 {name:'Berry Lane',place:'Hollybush',pts:[[3900,-1358],[3950,-1360],[3990,-1392],[3996,-1442],[3962,-1478]],in:[3948,-1532,4056,-1324],list:village},
 {name:'Pippin Lane',place:'Orchard End',pts:[[3450,855],[3396,857],[3340,862],[3292,838],[3282,784]],in:[3228,728,3360,926],list:village}
]
// A lane that leaves a street needs a point there for the two to meet.
export function branch(m,x,z){
 for(const w of m.ways){if(w.closed||w.pts.some(p=>Math.hypot(p.x-x,p.z-z)<.5))continue
  const i=w.pts.findIndex((p,i)=>{const q=w.pts[i-1];if(!q)return false;const L=Math.hypot(p.x-q.x,p.z-q.z),t=((x-q.x)*(p.x-q.x)+(z-q.z)*(p.z-q.z))/L/L;return t>0&&t<1&&Math.hypot(q.x+(p.x-q.x)*t-x,q.z+(p.z-q.z)*t-z)<.6});if(i>0)w.pts.splice(i,0,{x,z})}
}
export function growthRoads(m){const {road}=layout(m);for(const l of lanes){branch(m,...l.pts[0]);road('Side street',l.name,...l.pts)}}
export function growth(m){
 const T=layout(m),log=[]
 for(const [i,l] of lanes.entries()){
  const [a,b,c,d]=l.in,k=18;T.poly('Park',[[a+k,b],[c-k,b],[c,b+k],[c,d-k],[c-k,d],[a+k,d],[a,d-k],[a,b+k]],{pitch:26,edge:'Hedge',name:l.place})
  const e=estate(m,l.in);e.homes(l.name,{list:l.list,seed:300+i});log.push([l.name,e.count,fill(T,e,[['play',l.place+' Play Area'],['green'],['plots'],['green']])])
  const [x,z]=l.pts[1],[p,q]=l.pts[0],h=Math.hypot(x-p,z-q),u=(x-p)/h,v=(z-q)/h;names(T,[[l.name,+(p+u*13-v*6.3).toFixed(2),+(q+v*13+u*6.3).toFixed(2),Math.abs(u)>.7?(u>0?2:0):(v>0?1:3)]])
 }
 return log
}
