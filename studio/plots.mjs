// The ground that goes with a house: front garden, path, drive, back garden,
// and what is kept there. Give a building its plot once and the areas and
// objects below are made for it, each an ordinary part of the map.
import {hash} from './bell-frame.mjs'
import {masterOf} from './masters.mjs'
import {endable} from './construct.mjs'
import {widthOf,setback,depthOfBuilding} from './maps.mjs'
import {addArea} from './wayedit.mjs'
const doorAt=b=>{const s=masterOf(b.master)?.spec;return s?.door==='Centre'?0:s?.door==='Left'?-(widthOf(b)/2-1.256):widthOf(b)/2-1.256}
// u runs along the front to the right, v from the pavement into the plot.
export function plotFrame(b){const [fx,fz]=[[0,1],[1,0],[0,-1],[-1,0]][b.turn];return {at:(u,v)=>({x:b.x+fz*u-fx*v,z:b.z-fx*u-fz*v}),turn:b.turn}}
export function housePlot(map,b,{back=12,left=0,right=0,drive,frontEdge='Brick wall',edge='Fence',seed=1,extras=true,garage,street}={}){
 const P=plotFrame(b),w=widthOf(b)/2,front=setback(b),deep=depthOfBuilding(b),own={plot:b.id},end=front+deep+back,k=n=>hash(seed*131+n*17+5)
 const quad=(use,u0,u1,v0,v1,x={})=>addArea(map,use,[P.at(u0,v0),P.at(u1,v0),P.at(u1,v1),P.at(u0,v1)],{...own,...x})
 const put=(master,u,v,turn=0,o)=>{if(masterOf(master)){const p=P.at(u,v);map.objects.push({id:'o'+map.next++,master,x:+p.x.toFixed(3),z:+p.z.toFixed(3),turn:(b.turn+turn)&3,...(o?{own:o}:{}),plot:b.id})}}
 const L=-w-left,R=w+right,D=doorAt(b)
 if(back)quad('Gardens',L,R,front+deep-.2,end,{edge})
 if(left||right){if(left)quad('Gardens',L,-w,front,front+deep,{edge:'None'});if(right)quad('Gardens',w,R,front,front+deep,{edge:'None'})}
 // `street` is where the pavement ends across the front, for a road that bends.
 const out=u=>{if(!street)return 0;let i=1;while(i<street.length-1&&street[i][0]<u)i++;const [a,p]=street[i-1],[c,q]=street[i];return p+(q-p)*Math.min(1,Math.max(0,(u-a)/(c-a)))},shape=(use,u0,u1,v1,x)=>{const pts=[P.at(u0,v1),P.at(u1,v1),P.at(u1,out(u1)-(x.over??0))];for(const [u,v] of [...street].reverse())if(u>u0+.4&&u<u1-.4)pts.push(P.at(u,v-(x.over??0)));pts.push(P.at(u0,out(u0)-(x.over??0)));delete x.over;addArea(map,use,pts,{...own,...x})}
 if(front>1.2){street?shape('Gardens',L,R,front,{edge:frontEdge}):quad('Gardens',L,R,0,front,{edge:frontEdge});quad('Path',D-.6,D+.6,out(D)-.35,front+.35,{edge:'None'})}
 if(drive){const s=drive==='Left'?-1:1,side=drive==='Left'?left:right,a=s<0?L+.1:w+.05,c=s<0?-w-.05:R-.1;if(side>2.6){const e=garage?front+deep*.55:front+deep*.8;street?shape('Drive',a,c,e,{edge:'None',seed,over:.35}):quad('Drive',a,c,-.35,e,{edge:'None',seed});if(garage)put('Garage',(a+c)/2,front+deep*.55,0,{seed:1+k(3)%5})}}
 if(!extras)return P
 if(back>6){
  quad('Path',-w+.3,w-.3,front+deep-.2,front+deep+2.4,{edge:'None'})
  const s=k(1)%2?1:-1;put('Garden shed',s*(w-1.2),end-2.9,0);const kind=k(2)%8
  if(kind===0)put('Greenhouse',-s*(w-1.4),end-3.4,0);else if(kind===1){put('Vegetable row',-s*(w-1.3),end-2,0,{seed:1+k(4)%5});put('Vegetable row',-s*(w-1.3),end-3.2,0,{seed:1+k(5)%5})}else if(kind===2)put('Apple tree',-s*(w-1.8),end-3,k(6)%4,{seed:1+k(7)%3})
  else if(kind===5&&w>2.95&&back>9)put('Trampoline',-s*(w-2.05),end-2.4);else if(kind===6)put(k(4)%2?'Compost bins':'Log store',-s*(w-1.7),end-1.4,k(4)%2?0:2);else if(kind===7&&w>2.6)put('Rockery',-s*(w-2.2),end-1.9,0,{seed:1+k(5)%5});else if(kind===3){put('Cherry',-s*(w-1.8),end-3,k(6)%4,{seed:1+k(7)%3})}else put('Bush',-s*(w-1.2),end-1.6,k(6)%4,{seed:1+k(7)%3})
  if(k(8)%3&&back>8)put('Washing line',0,front+deep+4.6,0,{seed:1+k(9)%6});put('Flower bed',-s*(w-1.6),front+deep+3,0,{seed:1+k(10)%5});const seat=k(11)%6;if(seat<2)put('Garden table',s*(w-1.6),front+deep+1.75,0,{seed:1+k(15)%6});else if(seat===2)put('Picnic table',s*.8,front+deep+1.3);if(k(16)%4===0)put('Barbecue',-s*(w-1.2),front+deep+.9,2,{seed:k(16)%2});if(k(17)%7===0&&back>9)put('Bird bath',-s*.6,front+deep+6.6,0,{seed:k(17)%2})
 }
 if(front>2.5){const s=D>0?-1:1;put('Flower bed',s*w*.45,front-.75,0,{seed:1+k(12)%5});if(k(13)%3===0)put('Bush',s*(w-.9),1.4,k(6)%4,{seed:1+k(14)%3})}
 if(front>1.6)put('Refuse bins',D+(D>0?-1.45:1.45),front-.45)
 return P
}
// Houses side by side along one line. `line` is where the pavement ends.
//   turn: the way they face; from, to: along the street; list: masters in turn.
export function row(map,{turn,line,from,to,list,front=0,back=12,gap=0,drive=0,name,seed=1,...x}){
 const out=[],dir=to>from?1:-1;let at=from,i=0
 while(i<400){
  const h=hash(seed*97+i*13),pick=list[(Array.isArray(x.order)?x.order[i%x.order.length]:h)%list.length],master=pick.master??pick,b={id:'b'+map.next++,master,turn,...(front?{setback:front}:{}),...(pick.own||x.vary?{own:{...(x.vary?x.vary(h,i,master):{}),...pick.own}}:{})}
  // Pairs share a drive on the outer side of each house.
  const w=widthOf(b),mirror=turn===0||turn===3?1:-1,outer=drive&&(i%2?1:-1)*dir*mirror,left=outer<0?drive:0,right=outer>0?drive:0,wide=w+left+right;if((to-at)*dir<wide)break
  const c=at+dir*wide/2,mid=c-(right-left)/2*mirror;b.x=turn%2?line:+mid.toFixed(3);b.z=turn%2?+mid.toFixed(3):line
  map.buildings.push(b);if(front||back)housePlot(map,b,{back,left,right,...(drive?{drive:left?'Left':'Right',garage:h%3!==0}:{}),seed:h%997,frontEdge:Array.isArray(x.frontEdge)?x.frontEdge[h%x.frontEdge.length]:x.frontEdge,edge:x.edge})
  out.push(b);at+=dir*(wide+gap);i++
 }
 const last=dir*(turn===0||turn===3?1:-1);out.forEach((b,i)=>{const e=drive||gap>.1||out.length===1?'Both':i===0?(last>0?'Left':'Right'):i===out.length-1?(last>0?'Right':'Left'):null;if(e&&endable(masterOf(b.master).spec))b.own={...b.own,ends:e}})
 return out
}
