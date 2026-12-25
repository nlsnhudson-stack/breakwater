// Streets that run through the middle of city blocks, so that most blocks are
// two rows of houses back to back, as British ones are, and only a few squares
// keep a garden. Each has its name, its line, and what stands along it.
import {layout} from './layout.mjs'
import {estate,kinds as K} from '../estates.mjs'
import {names} from './rural.mjs'
const old={...K.terrace,front:0,back:8,edge:['None']},town={...K.town,front:0,back:8,edge:['None']},mews={...K.starter,front:0,back:7,edge:['None']}
export const lanes=[
 {name:'Belgrave Mews',pts:[[-740,-120],[-600,-120]],in:[-732.4,-172.4,-607.6,-67.6],list:[mews,town],seed:1},
 {name:'Canal Walk',pts:[[-880,-240],[-740,-240]],in:[-872.4,-292.4,-747.6,-187.6],list:[old,K.rows],seed:2},
 {name:'Carlos Street',pts:[[-740,-240],[-600,-240]],in:[-732.4,-292.4,-607.6,-187.6],list:[town],seed:3},
 {name:'Park View Road',pts:[[-946,180],[-948,240],[-942,300],[-947,360],[-946,420]],in:[-976,187.6,-887.6,412.4],list:[K.terrace,K.villas],seed:4},
 {name:'Judd Street',pts:[[200,-690],[260,-692],[330,-686],[400,-690]],in:[207.6,-752.4,392.4,-607.6],list:[old,town],seed:5},
 {name:'Chapel Place',pts:[[520,560],[520,700]],in:[447.6,567.6,592.4,692.4],list:[old],seed:6},
 {name:'Dovecote Road',pts:[[600,630],[660,628],[730,634],[800,630]],in:[607.6,567.6,792.4,692.4],list:[K.rows,K.terrace,K.council],seed:7},
 {name:'Hercules Road',pts:[[0,890],[80,888],[150,893],[220,890]],in:[7.6,827.6,212.4,952.4],list:[old,K.terrace],seed:8},
 {name:'Hatfields',pts:[[440,892],[600,892]],in:[447.6,827.6,592.4,952.4],list:[old],seed:9},
 {name:'Sloane Row',pts:[[-600,-120],[-470,-120]],in:[-592.4,-172.4,-477.6,-67.6],list:[town],seed:10},
 {name:'Cheyne Walk',pts:[[-600,-240],[-470,-240]],in:[-592.4,-292.4,-477.6,-187.6],list:[town,mews],seed:11},
 {name:'Tower Walk',pts:[[300,240],[430,240]],in:[307.6,187.6,422.4,292.4],list:[mews,old],seed:12},
 {name:'Millbank Row',pts:[[-600,472],[-470,472]],in:[-592.4,427.6,-477.6,522.4],list:[old],seed:13},
 {name:'Lambs Conduit',pts:[[-327,-760],[-324,-715],[-330,-655],[-327,-600]],in:[-372.4,-752.4,-286,-607.6],list:[town,old],seed:14},
 {name:'Rugby Street',pts:[[-243,-760],[-246,-705],[-240,-645],[-243,-600]],in:[-285,-752.4,-197.6,-607.6],list:[old,mews],seed:15},
 {name:'Torrington Place',pts:[[400,-706],[450,-700],[500,-709],[572,-704]],in:[407.6,-752.4,592.4,-607.6],list:[K.villas,K.town,K.terrace],seed:16},
 {name:'Winter Lane',pts:[[-810,-760],[-813,-712],[-806,-655],[-810,-600]],in:[-872.4,-752.4,-747.6,-607.6],list:[K.terrace,K.rows],seed:17},
 {name:'Eaton Place',pts:[[-810,-180],[-810,-60]],in:[-872.4,-172.4,-747.6,-67.6],list:[town],seed:18},
 {name:'Wapping Lane',pts:[[600,-383],[650,-379],[700,-386],[750,-380],[800,-383]],in:[607.6,-452.4,792.4,-307.6],list:[K.terrace,K.rows,K.council],seed:19},
 {name:'Playhouse Yard',pts:[[-330,472],[-165,472]],in:[-322.4,427.6,-172.4,522.4],list:[old,town],seed:20},
 {name:'Morley Street',pts:[[220,912],[280,915],[340,908],[390,913],[440,912]],in:[227.6,827.6,432.4,952.4],list:[old,K.terrace,K.rows],seed:21}
]
const lane=n=>{const l=lanes.find(l=>l.name===n);if(!l)throw Error('No lane called '+n);return l}
// The way through one side of a block, for the list of what stands there.
export const way=(name,end=0)=>{const l=lane(name),[x,z]=l.pts.at(end?-1:0);return {gap:11.6,use:'Gardens',at:Math.abs(l.pts[0][0]-l.pts.at(-1)[0])>Math.abs(l.pts[0][1]-l.pts.at(-1)[1])?z:x}}
export function laneRoads(m){
 const {road}=layout(m)
 for(const l of lanes){
  // The street it leads off has to know that it is there.
  for(const [x,z] of [l.pts[0],l.pts.at(-1)])for(const w of m.ways){if(w.closed||w.pts.some(p=>Math.hypot(p.x-x,p.z-z)<.5))continue
   const i=w.pts.findIndex((p,i)=>{const q=w.pts[i-1];if(!q)return false;const L=Math.hypot(p.x-q.x,p.z-q.z),t=((x-q.x)*(p.x-q.x)+(z-q.z)*(p.z-q.z))/L/L;return t>0&&t<1&&Math.hypot(q.x+(p.x-q.x)*t-x,q.z+(p.z-q.z)*t-z)<.6});if(i>0)w.pts.splice(i,0,{x,z})}
  road('Side street',l.name,...l.pts)
 }
}
export function laneHomes(m,fill){
 const T=layout(m),log=[]
 for(const l of lanes){const e=estate(m,l.in);e.homes(l.name,{list:l.list,seed:200+l.seed,plain:l.list[0].front===0});log.push([l.name,e.count,fill(T,e,[['play',l.name+' Playground'],['plots'],['green']])])}
 names(T,lanes.map(l=>{const [x,z]=l.pts[0],along=Math.abs(l.pts[1][0]-x)>Math.abs(l.pts[1][1]-z);return along?[l.name,x+12.5,z+6.3,2]:[l.name,x+6.3,z+12.5,3]}))
 return log
}
