// How flat is a wall? Look straight at one side, record the depth of the
// nearest surface every 4 cm, then compare neighbouring half-metre tiles.
import {bounds} from './model.mjs'
const views={Front:[0,1,2,1],Rear:[0,1,2,-1],Right:[2,1,0,1],Left:[2,1,0,-1]}
export function relief(blocks,side='Front',cell=.04){
 const v=views[side];if(!v)throw Error('Choose Front, Rear, Right or Left')
 const [u,y,k,sign]=v,walls=blocks.filter(b=>!b.excavate&&!b.part.includes('oof'))
 if(!walls.length)throw Error('Nothing to measure')
 const {lo,hi}=bounds(walls),W=Math.min(4000,Math.ceil((hi[u]-lo[u])/cell)),H=Math.min(4000,Math.ceil((hi[1]-lo[1])/cell))
 const depth=new Float32Array(W*H).fill(-1e9),mat=new Int8Array(W*H).fill(-1),ink=new Int32Array(W*H)
 for(const b of walls){
  const face=sign*b.p[k]+b.s[k]/2,c=parseInt(b.color.slice(1),16)
  const x0=Math.max(0,Math.ceil((b.p[u]-b.s[u]/2-lo[u])/cell-.5)),x1=Math.min(W,Math.ceil((b.p[u]+b.s[u]/2-lo[u])/cell-.5)),y0=Math.max(0,Math.ceil((b.p[1]-b.s[1]/2-lo[1])/cell-.5)),y1=Math.min(H,Math.ceil((b.p[1]+b.s[1]/2-lo[1])/cell-.5))
  for(let j=y0;j<y1;j++)for(let i=x0;i<x1;i++){const n=j*W+i;if(face>depth[n]){depth[n]=face;mat[n]=b.mat;ink[n]=c}}
 }
 // Only the main wall and what is on it: ignore anything seen far behind.
 const seen=[...depth].filter(d=>d>-1e8).sort((a,b)=>a-b)
 const wall=[...Map.groupBy(seen.map(d=>Math.round(d*50)),d=>d)].sort((a,b)=>b[1].length-a[1].length)[0][0]/50
 const tile=Math.round(.5/cell),steps=[],levels=new Map();let area=0,edges=0,openings=0
 for(let j=0;j+tile<=H;j+=tile)for(let i=0;i+tile<=W;i+=tile){
  const v=[]
  for(let q=j;q<j+tile;q++)for(let p=i;p<i+tile;p++){const d=depth[q*W+p];if(d>wall-.6)v.push(d);if(d>wall-.6)levels.set(Math.round(d*100),(levels.get(Math.round(d*100))||0)+1)}
  if(v.length<tile*tile*.6)continue
  v.sort((a,b)=>a-b);steps.push(v[Math.floor(v.length*.95)]-v[Math.floor(v.length*.05)])
 }
 for(let j=0;j<H-1;j++)for(let i=0;i<W-1;i++){const n=j*W+i;if(depth[n]<wall-.6)continue;area++;if(mat[n]===5)openings++;for(const q of [n+1,n+W])if(depth[q]>wall-.6&&Math.abs(depth[n]-depth[q])>.012)edges++}
 const total=[...levels.values()].reduce((a,b)=>a+b,0),m2=area*cell*cell,mean=steps.reduce((a,b)=>a+Math.min(.4,b),0)/Math.max(1,steps.length)
 return {side,area:+m2.toFixed(1),flat:Math.round(100*steps.filter(v=>v<.02).length/Math.max(1,steps.length)),depth:+(mean*100).toFixed(1),layers:[...levels.values()].filter(n=>n>total*.003).length,edges:+(edges*cell/Math.max(.01,m2)).toFixed(1),glazing:Math.round(100*openings/Math.max(1,area))}
}
// Average of all 34 Bell Street fronts. tests/bell.test.mjs re-measures them.
export const standard={flat:25.2,depth:17,layers:23,edges:4.1}
export function grade(r){
 const parts=[Math.min(1.25,(100-r.flat)/(100-standard.flat)),Math.min(1.25,r.depth/standard.depth),Math.min(1.25,r.edges/standard.edges)]
 return Math.round(100*parts.reduce((a,b)=>a+b)/3)
}
// Two different surfaces in exactly the same plane shimmer as the camera moves.
export function shimmer(blocks){
 const out=[],sorted=blocks.map(b=>({b,lo:b.p.map((v,i)=>v-b.s[i]/2),hi:b.p.map((v,i)=>v+b.s[i]/2)})).sort((a,b)=>a.lo[0]-b.lo[0])
 for(let i=0;i<sorted.length;i++)for(let j=i+1;j<sorted.length&&sorted[j].lo[0]<sorted[i].hi[0]+.0004;j++){
  const p=sorted[i],q=sorted[j];if(p.b.color===q.b.color&&p.b.mat===q.b.mat||p.b.taper||q.b.taper)continue
  for(let k=0;k<3;k++){
   const o=[0,1,2].filter(n=>n!==k).map(n=>Math.min(p.hi[n],q.hi[n])-Math.max(p.lo[n],q.lo[n]))
   if(o[0]<.02||o[1]<.02||o[0]*o[1]<.002)continue
   const up=Math.abs(p.hi[k]-q.hi[k])<.0004;if(!up&&Math.abs(p.lo[k]-q.lo[k])>=.0004)continue
   // Count it only if something can see the shared surface.
   const at=[0,1,2].map(n=>n===k?(up?p.hi[k]+.003:p.lo[k]-.003):(Math.max(p.lo[n],q.lo[n])+Math.min(p.hi[n],q.hi[n]))/2)
   let covered=false
   for(const v of sorted){if(v.lo[0]>at[0])break;if(at.every((c,n)=>c>v.lo[n]&&c<v.hi[n])){covered=true;break}}
   if(!covered){out.push([p.b.id,q.b.id]);break}
  }
 }
 return out
}
// The engine's own rule for loose furniture (freeFixture in street_bearings.inc):
// every piece of an item must join up with the pieces that stand on its base,
// within 18 mm. Anything else drops off as soon as the building is touched.
export function unrooted(blocks){
 const out=[]
 for(const [item,list] of Map.groupBy(blocks.filter(b=>b.item),b=>(b.owner??'')+'|'+b.item)){
  const bed=Math.min(...list.map(b=>b.p[1]-b.s[1]/2)),joined=new Set(list.filter(b=>b.p[1]-b.s[1]/2<=bed+.004)),todo=[...joined]
  while(todo.length){const a=todo.pop();for(const b of list)if(!joined.has(b)&&a.p.every((v,i)=>Math.abs(v-b.p[i])<=(a.s[i]+b.s[i])/2+.018)){joined.add(b);todo.push(b)}}
  if(joined.size<list.length)out.push({item,part:list[0].part,loose:list.filter(b=>!joined.has(b))})
 }
 return out
}
