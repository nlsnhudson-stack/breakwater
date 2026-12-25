// A town block between streets. What stands on each side is written out in
// order (west to east, or north to south); this only does the measuring: it
// spaces the buildings, joins shops that share walls and finds the middle.
//   'Boots'                       a shop
//   {b:'Cinema', own:{…}}         any building master
//   {homes:[…], len?, …}          a row of houses, filling what is left
//   {gap:7, use:'Drive'}          a way through to the middle
//   {gap:11.6, at:-120}           the same at a set place, for a street
//   {fill:'City offices', floors:[7,9]}  as many of a building as there is room for
import {hash} from '../bell-frame.mjs'
import {masterOf} from '../masters.mjs'
import {endable} from '../construct.mjs'
import {widthOf,depthOfBuilding} from '../maps.mjs'
const shopSchemes=[1,4,7,16,21,25,26,30]
// Three or four shops in the middle of a long row stand back from the rest,
// which leaves a paved court in front of them for tables and trees.
const stepBack=(T,list,seed,k)=>{
 const shop=v=>typeof v==='string',out=[...list];let i=0
 while(i<out.length){let j=i;while(j<out.length&&shop(out[j]))j++;const len=j-i,h=hash(seed*53+k*17+i*5);if(len>=6&&h%6<5){const n=len>6?3+(h>>>4)%2:3,at=i+1+(h>>>7)%Math.max(1,len-n-1),t=[2,1,0,3][k],d=t<2?-1:1;for(let q=at;q<at+n;q++)out[q]={b:'Shop parade',own:{title:out[q]},set:2.6,yard:'Square',deep:2.6,...(q===at||q===at+n-1?{with:(a,b,l)=>{const u=q===at?a+.75:b-.75;t%2?T.thing('Planter',l+d*1.2,u,1,{seed:h%5+1}):T.thing('Planter',u,l+d*1.2,0,{seed:h%5+1})}}:{})}}i=j+1}
 return out
}
export function block(T,[x0,z0,x1,z1],{n=[],e=[],s=[],w=[],mid,base='Yard',seed=1,floors=2}={}){
 [n,e,s,w]=[n,e,s,w].map((l,k)=>stepBack(T,l,seed,k))
 T.rect(base,x0-.35,z0-.35,x1+.35,z1+.35,{seed,edge:'None'})
 const deepOf=list=>Math.max(0,...list.map(it=>typeof it==='string'?depthOfBuilding({master:'Shop parade',turn:0}):it.b||it.fill?depthOfBuilding({master:it.b??it.fill,own:it.own,turn:0})+(it.set??0):it.homes?Math.max(...it.homes.map(m=>depthOfBuilding({master:m,turn:0})))+(it.front??0)+(it.back??12):0))
 const dn=deepOf(n),ds=deepOf(s),de=deepOf(e),dw=deepOf(w)
 const side=(list,turn,line,from,to,k)=>{
  if(!list.length)return;const along=turn%2,sgn=turn===0||turn===3?1:-1
  const cut=list.findIndex(v=>typeof v.at==='number');if(cut>=0){const v=list[cut],a=v.at-v.gap/2,b=v.at+v.gap/2;side(list.slice(0,cut),turn,line,from,a,k);side(list.slice(cut+1),turn,line,b,to,k+4);return}
  let items=list.map((it,i)=>{if(typeof it==='string')it={b:'Shop parade',own:{title:it}};const h=hash(seed*131+k*37+i*7);if(it.b){const M=masterOf(it.b);if(!M)throw Error('No master called '+it.b);const own={...it.own};if(it.b==='Shop parade'){own.floors??=Math.min(6,Math.max(2,floors+[0,1,0,-1,1,0,2,0,1,-1][(h>>>6)%10]));own.scheme??=shopSchemes[h>>>3&7]}const b={master:it.b,turn,own};return {...it,own,len:widthOf(b)+(it.pad??(endable(M.spec)?0:.4)),joins:endable(M.spec)&&!it.pad,h}}return {...it,len:it.gap??it.len,h}})
  const used=items.reduce((a,v)=>a+(v.len??0),0),open=items.filter(v=>v.grow),flex=items.filter(v=>v.len===undefined),rest=to-from-used;if(rest<-.05)throw Error(`Block side ${'nesw'[k&3]} at ${x0},${z0} is ${(-rest).toFixed(1)} m too short`)
  // A few set widths only, so that the same building can be used many times.
  items=items.flatMap(v=>{if(!v.fill)return [v];const room=rest/flex.length,n=Math.max(1,Math.round(room/36)),w=[40,36,32,28,24].find(q=>q<=room/n-.8);if(!w){v.use='Square';return [v]}return Array.from({length:n},(_,i)=>{const f=v.floors??[7,9,6];return {b:v.fill,own:{width:w,floors:f[(seed+k+i)%f.length],seed:(seed+i)%3,scheme:[3,4,16,25,21][(seed*3+k+i*2)%5]},len:room/n}})})
  for(const v of flex)v.len=rest/flex.length;if(!flex.length)for(const v of open)v.len+=rest/open.length;let at=from+(flex.length||open.length?0:rest/2)
  // Spare ground at a corner beside a shop is paved and planted.
  const spare=flex.length||open.length?0:rest/2;if(!along&&spare>2&&list.length)for(const [p,q] of [[from,from+spare],[to-spare,to]]){const d=turn?1:-1;T.rect('Square',p-.35,Math.min(line,line+d*11),q+.35,Math.max(line,line+d*11),{edge:'None'});for(let v=p+1.6,j=0;v<q-1;v+=4.4,j++){T.thing(j%2?'Planter':'Street tree',v,line+d*2.4,0,j%2?{seed:(seed+j)%5+1}:undefined);T.thing(j%2?'Street tree':'Street bench',v,line+d*7.6,0)}}
  items.forEach((v,i)=>{const c=at+v.len/2,a=at;at+=v.len
   const inward=(p,q,use,o)=>{const D=v.deep??Math.max(6,[ds,dw,dn,de][turn]);const f={0:[p,line-D,q,line],2:[p,line,q,line+D],1:[line-D,p,line,q],3:[line,p,line+D,q]}[turn];T.rect(use,...f,o)}
   if(v.b){
    if(v.joins){const L=!items[i-1]?.joins,R=!items[i+1]?.joins;if(L&&R)v.own.ends='Both';else if(L||R)v.own.ends=((R?1:-1)*sgn)>0?'Right':'Left'}
    const set=(v.set??0)*(turn===0||turn===1?-1:1);along?T.house(v.b,line+set,c,turn,v.own):T.house(v.b,c,line+set,turn,v.own);if(v.set&&v.yard)inward(a,at,v.yard)
   }else if(v.homes){const {homes,len,h,...o}=v;T.homes(turn,line,a,at,homes,{front:0,back:12,seed:h%977,...o})}
   else if(at-a>.3)inward(a,at,v.use??'Yard',v.o)
   v.with?.(a,at,line)
  })
 }
 // North and south sides keep the corners.
 side(n,2,z0,x0,x1,0);side(s,0,z1,x0,x1,2);// How deep the buildings nearest a corner are; the side street starts behind them.
 const corner=(list,last)=>{const l=last?[...list].reverse():list,near=[];let at=0;for(const it of l){if(at>11.4)break;near.push(it);at+=typeof it==='string'?8:it.b?widthOf({master:it.b,turn:0,own:it.own??{}}):it.homes?99:it.gap}return deepOf(near)}
 side(e,1,x1,z0+corner(n,true),z1-corner(s,true),1);side(w,3,x0,z0+corner(n),z1-corner(s),3)
 const r=[x0+dw+.6,z0+dn+.6,x1-de-.6,z1-ds-.6]
 if(mid&&r[2]-r[0]>8&&r[3]-r[1]>8){
  const {use,name,o,...rest}=mid;if(use)T.rect(use,...r,{...(name?{name}:{}),seed,...o})
  const cx=(r[0]+r[2])/2,cz=(r[1]+r[3])/2,W=r[2]-r[0],H=r[3]-r[1];for(const [m,u,v,t,own] of rest.things??[])T.thing(m,cx+u*W/2,cz+v*H/2,t??0,own)
  if(use==='Car park'){const nl=Math.max(1,Math.round(W*H/1500));for(let i=0;i<nl;i++)T.thing('Street lantern',W>H?r[0]+(i+.5)*W/nl:cx,W>H?cz:r[1]+(i+.5)*H/nl)}
  rest.draw?.(r,cx,cz,T)
 }
 return r
}
