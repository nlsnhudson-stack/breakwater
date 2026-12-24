// Thick stone walls, round towers and battlements: the pieces castles, mills
// and lighthouses are made from.
import {recipe,slope,hash} from './bell-frame.mjs'
import {tint} from './bell-recipes.mjs'
const post=256
export const both=fn=>{fn(-1);fn(1)},roll=(s,k,n)=>hash(s*131+k*17+5)%n,repeat=(w,pitch,fn)=>{const n=Math.max(1,Math.round(w/pitch));for(let i=0;i<n;i++)fn((i+.5)*w/n-w/2,i,n)}
// Blocks of stone in courses. The face is at z 0 and the wall is `t` thick.
export const ashlar=recipe('stone wall',false,(f,len,h,t,holes,c,{seed=1,row=.92,run=1.75,mat=0,bear=true}={})=>{
 const rows=Math.max(1,Math.round(h/row)),ys=[...new Set([...Array.from({length:rows+1},(_,i)=>+(i*h/rows).toFixed(3)),...holes.flatMap(v=>[v.sill??0,(v.sill??0)+v.h])].filter(y=>y>=0&&y<=h))].sort((a,b)=>a-b)
 for(let j=1;j<ys.length;j++){const y0=ys[j-1],y1=ys[j];if(y1-y0<.02)continue;const m=(y0+y1)/2
  const gaps=holes.filter(v=>m>(v.sill??0)&&m<(v.sill??0)+v.h).map(v=>[v.x-v.w/2,v.x+v.w/2]).sort((a,b)=>a[0]-b[0]);let at=-len/2;const runs=[];for(const [a,b] of gaps){if(a-at>.02)runs.push([at,a]);at=Math.max(at,b)}if(len/2-at>.02)runs.push([at,len/2])
  for(const [a,b] of runs){const n=Math.max(1,Math.round((b-a)/run)),cuts=[a];for(let i=1;i<n;i++)cuts.push(a+(b-a)*(i+((j&1)?.28:-.28)*(n>1?1:0))/n);cuts.push(b);for(let i=1;i<cuts.length;i++)if(cuts[i]-cuts[i-1]>.02)f.b((cuts[i]+cuts[i-1])/2,y0,t/2,cuts[i]-cuts[i-1]-.006,y1-y0-.004,t,tint(c,(roll(seed,j*37+i,6)-3)*4),mat|(bear?post:0))}
 }
})
// Stone round an opening, with a shallow arch over the top.
export const dressed=recipe('stone opening',false,(f,w,h,t,c,sill=0)=>{both(s=>f.b(s*(w/2+.1),sill,-.03,.22,h,.14,c));f.b(0,sill+h-.02,-.05,w+.7,.36,.18,c);f.b(0,sill+h+.1,-.09,.4,.42,.18,tint(c,8));if(sill)f.b(0,sill-.16,-.06,w+.4,.17,.24,c)})
// A battlement along the top of a wall.
export const battlement=recipe('battlements',false,(f,len,c,{t=.55,z=0,h=.95}={})=>{repeat(len,3.2,(x,i,n)=>f.b(x,0,z+t/2,len/n-.004,h,t,tint(c,(i%3)*4)));const n=Math.max(1,Math.round(len/2.1));for(let i=0;i<n;i++){const x=(i+.5)*len/n-len/2;f.b(x,h,z+t/2,len/n*.55,.85,t,tint(c,(i%2)*5));f.b(x,h+.85,z+t/2,len/n*.55+.1,.1,t+.12,tint(c,10))}})
// A ring wall made of rows: radius r, thickness t. `gaps` are ways through it:
// side 0 front (-z), 1 right, 2 back, 3 left.
export function ring(f,r,t,h,c,mat=0,{gaps=[],step=.45,y=0,shade=0}={}){
 const n=Math.ceil(r/step),q=r-t;for(let i=-n;i<n;i++){const z=(i+.5)*r/n,X=Math.sqrt(Math.max(0,r*r-z*z)),I=Math.abs(z)<q?Math.sqrt(q*q-z*z):0
  for(const s of [-1,1]){if(gaps.some(g=>g.side===(s>0?1:3)&&Math.abs(z)<g.w/2))continue;const end=gaps.find(g=>g.side===(z>0?2:0)),a=Math.max(I,end&&Math.abs(z)>r*.55?end.w/2:0);if(X-a>.03)f.b(s*(X+a)/2,y,z,X-a,h,r/n-.002,tint(c,((i+shade)&3)*3),mat)}}
}
// A round floor with a round well in the middle for the stairs.
export const disc=(f,r,well,y,h,c,mat=0)=>ring(f,r,r-well,h,c,mat,{y})
export const spiral=recipe('winding stair',false,(f,r,h,c,{turns=1,mat=0,from=0,newel=.44,n=Math.round(h/.2)}={})=>{f.b(0,0,0,newel,h,newel,tint(c,-6),mat|post);for(let i=0;i<n;i++){const a=from+(i+.5)/n*Math.PI*2*turns,q=r*.55;f.b(Math.sin(a)*q,(i+1)*h/n-.16,Math.cos(a)*q,.44+Math.abs(Math.sin(a))*r*.86,.16,.44+Math.abs(Math.cos(a))*r*.86,tint(c,(i%3)*4),mat)}})
export const torch=recipe('torch',false,f=>{f.b(0,1.9,-.1,.07,.1,.26,0x25333b,4);f.b(0,1.92,-.22,.09,.5,.09,0x5a3d26,6);f.b(0,2.4,-.22,.17,.24,.17,0xff9a3c,32775)})
export const cone=recipe('cone roof',false,(f,r,h,c,mat=0)=>{const n=9;for(let i=0;i<n;i++){const a=2*r*(1-i/n),b=Math.max(.1,2*r*(1-(i+1)/n)),y=i*h/n;slope(f,0,y,0,a,h/n,a*.42,b,b*.42,tint(c,(i%3)*5),mat);slope(f,0,y,0,a*.42,h/n,a,b*.42,b,tint(c,(i%3)*5+2),mat);slope(f,0,y,0,a*.76,h/n,a*.76,b*.76,b*.76,tint(c,(i%2)*5),mat)}f.b(0,h,0,.08,1.2,.08,0x25333b,4)})
