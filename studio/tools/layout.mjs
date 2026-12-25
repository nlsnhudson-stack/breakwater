// The tools every town, village and dock on the British map is laid out with.
// `at` is the spot its own coordinates are measured from.
import {link,addArea,netOf,kerbBeside} from '../wayedit.mjs'
import {along} from '../ways.mjs'
import {addCar} from '../maps.mjs'
import {row} from '../plots.mjs'
import {hash} from '../bell-frame.mjs'
// Tall town houses were built a few at a time, so no two groups are level.
const storeys=(n,h,i,master)=>n<3||!/Georgian|Mansion/.test(master)?n:Math.min(6,Math.max(3,n+[0,1,0,-1,0,0,1,-1,0,1,0,-2][hash(h*7+i*31+n)%12]))
export const walls=['Brick wall','Brick wall','Hedge','Picket fence','Railings']
export function layout(m,[X,Z]=[0,0]){
 const P=(x,z,o)=>({x:+(X+x).toFixed(2),z:+(Z+z).toFixed(2),...o}),id=k=>k+m.next++
 const poly=(use,pts,o={})=>addArea(m,use,pts.map(([x,z])=>P(x,z)),o),rect=(use,x0,z0,x1,z1,o)=>poly(use,[[x0,z0],[x1,z0],[x1,z1],[x0,z1]],o)
 const thing=(master,x,z,turn=0,own,y)=>{const o={id:id('o'),master,...P(x,z),turn,...(own?{own}:{}),...(y!==undefined?{y}:{})};m.objects.push(o);return o}
 const house=(master,x,z,turn,own,setback)=>{const b={id:id('b'),master,...P(x,z),turn,...(own?{own}:{}),...(setback?{setback}:{})};m.buildings.push(b);return b}
 const road=(type,name,...pts)=>link(m,type,pts.map(p=>Array.isArray(p)?P(p[0],p[1],p[2]):p),name?{name}:undefined)
 const ring=(x,z,r=20)=>{const w={id:id('w'),type:'Roundabout',closed:true,...P(x,z),pts:[P(x+r,z),P(x-r,z)]};m.ways.push(w);return w}
 // A point on a road that is already there, by how far south or east it is.
 const on=(name,k,v,near=600)=>{const r=netOf(m).roads.find(r=>r.w.name===name);let best;for(let s=0;s<r.length;s+=.5){const p=along(r,s),d=Math.abs((k==='z'?p.z-Z:p.x-X)-v);if(Math.hypot(p.x-X,p.z-Z)<near&&(!best||d<best.d))best={d,x:p.x-X,z:p.z-Z}}if(!best)throw Error('No '+name+' near there');return [best.x,best.z]}
 // A run of shops sharing walls. `turn` is the way they face.
 const shops=(turn,line,from,to,names,seed=1,o={})=>{const n=names.length,W=o.width??8,dir=to>from?1:-1;names.forEach((title,i)=>{const c=from+dir*(W/2+i*W),h=hash(seed*31+i*7),own={title,floors:Math.max(2,(o.floors??2)+[0,1,0,1,-1,0,2,1][h>>>5&7]),scheme:(o.schemes??[1,4,7,16,21,25,26,30])[h%8],...(W!==8?{width:W}:{})},side=dir*(turn===0||turn===3?1:-1);if(n===1)own.ends='Both';else if(!i||i===n-1)own.ends=(i?side:-side)>0?'Right':'Left';turn%2?house('Shop parade',line,c,turn,own):house('Shop parade',c,line,turn,own)})}
 const homes=(turn,line,from,to,list,o={})=>row(m,{turn,line:(turn%2?X:Z)+line,from:(turn%2?Z:X)+from,to:(turn%2?Z:X)+to,list,...o,vary:(h,i,master)=>({scheme:(o.schemes??[9,21,26,27,14,1,7,17,25,4,12,22])[(h>>>4)%(o.schemes?.length??12)],...(o.floors?{floors:storeys(o.floors,h,i,master)}:master==='Georgian townhouse'?{floors:storeys(3,h,i,master)}:{floors:2})})})
 const cross=(name,x,z)=>{const w=m.ways.find(w=>w.name===name);if(!w)throw Error('No road called '+name);(w.zebra??=[]).push(P(x,z))}
 // Parked cars: at the kerb, or in a bay.
 let n=hash(Math.abs(X*3+Z))%26;const kinds=[0,1,2,3,5,0,17,16,2,24,4,11,14,1,3,15,23,5,12,18],full=[]
 const car=(at,d)=>{for(let k=0;k<kinds.length;k++){const v=d??kinds[n++%kinds.length];if(!full.includes(v))try{addCar(m,v,0,0,at);return true}catch(e){if(d!==undefined)return false;full.push(v)}}return false}
 const park=(x,z,d)=>{const at=kerbBeside(m,X+x,Z+z,9);return at&&car(at,d)},bay=(x,z,turn,d)=>car({...P(x,z),turn},d)
 const line=(master,x0,z0,x1,z1,step,turn=0,own)=>{const l=Math.hypot(x1-x0,z1-z0),k=Math.max(1,Math.round(l/step));for(let i=0;i<=k;i++)thing(master,x0+(x1-x0)*i/k,z0+(z1-z0)*i/k,turn,typeof own==='function'?own(i):own)}
 return {P,poly,rect,thing,house,road,ring,on,shops,homes,cross,park,bay,line,h:(i,k=1)=>hash(i*7919+k*31+Math.round(Math.abs(X+Z)))%1000/1000}
}
