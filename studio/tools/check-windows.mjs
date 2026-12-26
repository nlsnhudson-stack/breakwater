// Is every window you look through from inside an aircraft a window on the
// outside too?   node tools/check-windows.mjs
// Inside, the engine leaves the outer skin away and the lining makes the openings.
// So rays go out from the controls, the cockpit and the cabin: one that gets past
// the lining has to meet glass in the skin, and glass has to be open from inside.
import {makers} from '../planes.mjs'
import {F,G} from '../planekit.mjs'
const {PI,sin,cos,abs,min,max,hypot,floor}=Math
function tree(P,want){ // a box tree over the triangles that want() picks
 const T=[];for(let g=0;g<4;g++){const L=P.lists[g];for(let i=0;i<L.length;i+=3){const t=P.tag[L[i]],o={g,mat:t>>8&255,fin:t>>16&255};const p=[0,1,2].map(k=>P.v.slice(L[i+k]*3,L[i+k]*3+3));o.z=max(p[0][2],p[1][2],p[2][2]);if(!want(o))continue;T.push({p,o,c:[0,1,2].map(a=>(p[0][a]+p[1][a]+p[2][a])/3)})}}
 const make=S=>{const lo=[9e9,9e9,9e9],hi=[-9e9,-9e9,-9e9];for(const t of S)for(const q of t.p)for(let a=0;a<3;a++){lo[a]=min(lo[a],q[a]);hi[a]=max(hi[a],q[a])}
  if(S.length<=6)return {lo,hi,S};const a=[0,1,2].sort((x,y)=>hi[y]-lo[y]-hi[x]+lo[x])[0];S.sort((x,y)=>x.c[a]-y.c[a]);const m=S.length>>1;return {lo,hi,l:make(S.slice(0,m)),r:make(S.slice(m))}}
 return T.length?make(T):null}
function shoot(n,o,d,best={t:1e9}){if(!n)return best;let a=0,b=best.t;for(let k=0;k<3;k++){const i=1/(d[k]||1e-12),u=(n.lo[k]-o[k])*i,v=(n.hi[k]-o[k])*i;a=max(a,min(u,v));b=min(b,max(u,v))}if(a>b)return best
 if(n.S){for(const s of n.S){const [A,B,C]=s.p,e=[B[0]-A[0],B[1]-A[1],B[2]-A[2]],f=[C[0]-A[0],C[1]-A[1],C[2]-A[2]],h=[d[1]*f[2]-d[2]*f[1],d[2]*f[0]-d[0]*f[2],d[0]*f[1]-d[1]*f[0]],q=e[0]*h[0]+e[1]*h[1]+e[2]*h[2];if(abs(q)<1e-14)continue;const w=[o[0]-A[0],o[1]-A[1],o[2]-A[2]],u=(w[0]*h[0]+w[1]*h[1]+w[2]*h[2])/q;if(u<0||u>1)continue;const x=[w[1]*e[2]-w[2]*e[1],w[2]*e[0]-w[0]*e[2],w[0]*e[1]-w[1]*e[0]],v=(d[0]*x[0]+d[1]*x[1]+d[2]*x[2])/q;if(v<0||u+v>1)continue;const t=(f[0]*x[0]+f[1]*x[1]+f[2]*x[2])/q;if(t>1e-5&&t<best.t){best.t=t;best.s=s}}return best}
 shoot(n.l,o,d,best);return shoot(n.r,o,d,best)}
let bad=0;const only=process.argv.slice(2).find(a=>a[0]!=='-')
for(const f of makers){const P=f(),t=P.t;if(only&&!t.name.includes(only))continue
 const outer=o=>o.g<2&&(o.mat===1||o.mat===7),inside=tree(P,o=>o.g>1||(!outer(o)&&o.fin!==F.glass)||(o.mat===1&&o.fin!==F.glass&&o.z<=(t.slot===5?-2.2:t.cabin[1])&&!process.argv.includes('--before'))),panes_=tree(P,o=>outer(o)&&(o.mat===7||o.fin===F.glass)),skin=tree(P,o=>outer(o)&&o.g===G.skin)
 const [near,wide,,tall,stand,floorY]=t.forward,[fl,z0,,,,ceil]=t.cabin,views=[['at the controls',t.eye],['other seat',[-t.eye[0],t.eye[1],t.eye[2]]],['standing in the cockpit',[0,min(floorY+tall-.12,floorY+1.66),stand]],['in the cockpit doorway',[0,min(floorY+tall-.12,floorY+1.66),near-.3]]]
 for(const y of t.slot===7?[fl,.4]:[fl])for(let z=z0+1.5;z<t.cabinEnd-1;z+=t.slot===1?1.5:4)views.push(['cabin',[0,y+min(1.62,ceil-.2),z]])
 console.log('== '+t.name)
 for(const [name,o] of views){let out=0,wrong=0,all=0,seen=0;const spots=new Map()
  for(let i=0;i<180;i++){const e=-PI/2+(i+.5)*PI/180,w=cos(e),n=Math.max(4,floor(360*w));for(let j=0;j<n;j++){const a=2*PI*(j+.5)/n,d=[w*sin(a),sin(e),-w*cos(a)],hit=shoot(inside,o,d);all++;if(hit.t<1e8)continue;out++
   // A little sideways is the thickness of a frame, not a window that isn't there
   const s=shoot(skin,o,d);if(s.s?.o.fin===F.glass||s.s?.o.mat===7||(s.s&&shoot(panes_,o,d).t<s.t+.3)){seen++;continue}
   const p=s.s?o.map((v,k)=>v+d[k]*s.t):o.map((v,k)=>v+d[k]*3);wrong++;const key=p.map(v=>Math.round(v*4)/4).join(' ')+(s.s?'':' no skin');spots.set(key,(spots.get(key)??0)+1)}}
  const top=[...spots].sort((a,b)=>b[1]-a[1]).slice(0,5).map(e=>`(${e[0]}) x${e[1]}`).join('  ');if(wrong>out*(name==='cabin'?.4:.12)&&wrong>(name==='cabin'?40:8))bad++ // a small deep window hides much of itself at a slant
  if(name!=='cabin'||wrong>3)console.log(`${name} ${o.map(v=>v.toFixed(1)).join(',')}: through glass ${seen}, through solid skin ${wrong}  ${top}`)}
 // The other way round: glass on the outside with something built close behind it
 const L=P.lists[G.skin];let panes=0,shut=0;const where=new Map();for(let i=0;i<L.length;i+=3){const g=P.tag[L[i]];if((g>>8&255)!==7&&(g>>16&255)!==F.glass)continue;const p=[0,1,2].map(k=>P.v.slice(L[i+k]*3,L[i+k]*3+3)),c=[0,1,2].map(a=>(p[0][a]+p[1][a]+p[2][a])/3),u=p[1].map((v,k)=>v-p[0][k]),w=p[2].map((v,k)=>v-p[0][k]),x=[u[1]*w[2]-u[2]*w[1],u[2]*w[0]-u[0]*w[2],u[0]*w[1]-u[1]*w[0]],area=hypot(...x)/2;if(area<1e-7)continue
  const q=[-c[0],((P.t.slot===7?(c[1]>0?1.6:-1.2):.4)-c[1])*.3,0],l=hypot(...q)||1,d=q.map(v=>v/l),h=shoot(inside,c,d);panes+=area;if(h.t<.24){shut+=area;const key=c.map(v=>Math.round(v*2)/2).join(' ');where.set(key,(where.get(key)??0)+area)}}
 console.log(`glass outside ${panes.toFixed(2)} m2, with a wall straight behind ${shut.toFixed(2)}: ${[...where].sort((a,b)=>b[1]-a[1]).slice(0,8).map(e=>`(${e[0]}) ${e[1].toFixed(3)}`).join('  ')}`)}
if(bad){console.log(bad+' views look out where there is no window');process.exitCode=1}
