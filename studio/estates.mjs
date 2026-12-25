// Housing estates. Give it a road of any shape and it puts homes down each side:
// detached with a drive, in pairs, or in short terraces. Every home steps back
// to follow the bend, and its garden runs out to the real edge of the pavement.
//   const e=estate(map); e.keep([[x,z],…]); e.homes('Larch Close',{list:[kinds.semi]})
// A kind is {m: master, n: how many stand together, drive, front, back, own}.
import {netOf} from './wayedit.mjs'
import {along} from './ways.mjs'
import {inside} from './areas.mjs'
import {hash} from './bell-frame.mjs'
import {widthOf,depthOfBuilding,footprint} from './maps.mjs'
import {masterOf} from './masters.mjs'
import {endable} from './construct.mjs'
import {housePlot} from './plots.mjs'
const faces=[[0,1],[1,0],[0,-1],[-1,0]],edges=['Brick wall','Hedge','Picket fence','Brick wall','Hedge','Railings','None']
export const kinds={
 semi:{m:'Interwar semi',n:2,drive:3.4,front:5,back:14,schemes:[27,1,16,26,14,9]},villa:{m:'Edwardian villa',n:1,drive:4,front:6.5,back:17,schemes:[26,4,32,7,15,21]},villas:{m:'Edwardian villa',n:2,drive:3.6,front:5.5,back:15,schemes:[26,4,32,7]},
 modern:{m:'Modern house',n:1,drive:3.5,front:5,back:11,schemes:[27,25,33,1,17,21]},starter:{m:'Modern terrace',n:3,front:4.2,back:9,schemes:[33,27,25,1,17,14]},bungalow:{m:'Bungalow',n:1,drive:3.6,front:6,back:12,schemes:[32,17,27,9]},
 terrace:{m:'Victorian terrace',n:6,front:1.8,back:9,edge:['Brick wall','Railings'],schemes:[21,25,8,15,26,1]},council:{m:'Council flats',n:2,front:5,back:9,edge:['None','Hedge'],schemes:[8,19,30,17,25,4,21],own:{floors:3}},rows:{m:'Modern terrace',n:4,front:3.4,back:9,edge:['None','Hedge','Picket fence'],schemes:[8,19,33,17,27,25,1,14]},
 cottages:{m:'Cottage',n:3,front:3,back:11,edge:['Stone wall','Picket fence'],schemes:[9,14,33]},town:{m:'Georgian townhouse',n:5,front:1.6,back:11,edge:['Railings'],schemes:[9,10,5,21],own:{floors:3}}
}
// What else is found on a road of each kind: plots sold off, gaps filled later.
const among={'Interwar semi':[kinds.bungalow,kinds.villas,kinds.modern],'Modern house':[kinds.starter,kinds.semi,kinds.bungalow],'Modern terrace':[kinds.modern,kinds.semi],Bungalow:[kinds.semi,kinds.modern],'Edwardian villa':[kinds.semi,kinds.modern,kinds.town],'Victorian terrace':[kinds.rows,kinds.villas],'Council flats':[kinds.rows,kinds.bungalow],'Georgian townhouse':[kinds.villas]}
const other=(kind,k,seed)=>{const l=among[kind.m]?.filter(k=>masterOf(k.m)),h=hash(seed*71+k*29);return !l?.length||kind.front===0||h%(kind.n>3?6:3)?kind:l[(h>>>5)%l.length]}
export function estate(map,[x0,z0,x1,z1]=[-1e5,-1e5,1e5,1e5]){
 const net=netOf(map),taken=[],kept=[],hit=(a,b)=>a[0]<b[2]&&a[2]>b[0]&&a[1]<b[3]&&a[3]>b[1]
 const near=(x,z,r=60)=>x>x0-r&&x<x1+r&&z>z0-r&&z<z1+r
 for(const b of map.buildings)if(near(b.x,b.z)){const f=footprint(b);taken.push([f.x0,f.z0,f.x1,f.z1])}for(const a of map.areas??[])if(a.plot){const xs=a.pts.map(p=>p.x),zs=a.pts.map(p=>p.z);if(near(xs[0],zs[0]))taken.push([Math.min(...xs)+.2,Math.min(...zs)+.2,Math.max(...xs)-.2,Math.max(...zs)-.2])}
 const kerb=(x,z)=>{const v=net.look(x,z);return v.top?v.d-v.top.r.t.band:99}
 const road=n=>{const r=net.roads.filter(r=>r.w===n||r.w.name===n&&r.line.some((p,i)=>i&&(q=>Math.max(p.x,q.x)>x0-20&&Math.min(p.x,q.x)<x1+20&&Math.max(p.z,q.z)>z0-20&&Math.min(p.z,q.z)<z1+20)(r.line[i-1])));if(!r.length)throw Error('No road called '+n+' on this estate');return r}
 // Try one group of homes with its middle at `s`.
 const fit=(r,s,side,kind,k)=>{
  const p=along(r,s),nx=side*p.tz,nz=-side*p.tx,turn=faces.reduce((m,f,i)=>f[0]*nx+f[1]*nz<faces[m][0]*nx+faces[m][1]*nz?i:m,0),[fx,fz]=faces[turn];if(-(fx*nx+fz*nz)<(kind.square??.83))return
  const own={...kind.own},w=kind.w??widthOf({master:kind.m,own}),n=kind.n,drive=kind.drive??0,ends=n===1?[0,drive]:[drive,drive],W=n*w+ends[0]+ends[1]+(n===1?1.6:0),flip=n===1&&k%2
  const o={x:p.x+nx*(r.t.half+r.t.band),z:p.z+nz*(r.t.half+r.t.band)},at=(u,v)=>[o.x+fz*u-fx*v,o.z-fx*u-fz*v],box=(u0,u1,v0,v1)=>{const a=at(u0,v0),b=at(u1,v1);return [Math.min(a[0],b[0]),Math.min(a[1],b[1]),Math.max(a[0],b[0]),Math.max(a[1],b[1])]}
  const quick=box(-W/2+.1,W/2-.1,9,11);if(quick[0]<x0||quick[2]>x1||quick[1]<z0||quick[3]>z1||taken.some(t=>hit(t,quick)))return
  // Where the pavement ends across the whole front.
  const line=[];let M=-99,low=99;const m=Math.ceil(W/1.4);for(let i=0;i<=m;i++){const u=-W/2+W*i/m;let v=9;while(v>-11&&kerb(...at(u,v))>.02)v-=.25;if(v<=-11||v>=9)return;v+=.27;line.push([u,v]);M=Math.max(M,v);low=Math.min(low,v)}
  if(M-low>7.5)return
  const D=depthOfBuilding({master:kind.m,own,turn}),front=kind.front+(kind.even?0:(hash(k*7+3)%5)*.25);let back=kind.back;const clear=b=>{const q=box(-W/2+.06,W/2-.06,M+.4,M+front+D+b);if(q[0]<x0||q[2]>x1||q[1]<z0||q[3]>z1||taken.some(t=>hit(t,q)))return false;const nx=Math.ceil((q[2]-q[0])/2.2),nz=Math.ceil((q[3]-q[1])/2.2);for(let i=0;i<=nx;i++)for(let j=0;j<=nz;j++){const x=q[0]+(q[2]-q[0])*i/nx,z=q[1]+(q[3]-q[1])*j/nz;if(kerb(x,z)<.25||kept.some(t=>inside(t,x,z)))return false}return true}
  while(back>=(kind.least??6.5)&&!clear(back))back-=1.25;if(back<(kind.least??6.5))return
  return {turn,at,box,W,w,n,ends:flip?[ends[1],ends[0]]:ends,line,M,low,front,D,back,flip,own}
 }
 const e={net,taken,kept,count:0,
  // Land that is spoken for: a green, a church, a row of garages.
  keep(pts){kept.push(pts.map(([x,z])=>({x,z})));return e},box(a,b,c,d){taken.push([Math.min(a,c),Math.min(b,d),Math.max(a,c),Math.max(b,d)]);return e},
  homes(name,{list=[kinds.semi],sides=[-1,1],from=0,to=1e9,seed=1,order,plain}={}){
   for(const r of road(name))for(const side of sides){let s=Math.max(from,2),k=hash(seed*31+side)%97;const end=Math.min(to,r.length-2)
    while(s<end){
     const first=list[(order?order[k%order.length]:hash(seed*131+k*17))%list.length],kind=order||plain?first:other(first,k,seed),half=((kind.w??widthOf({master:kind.m,own:kind.own??{}}))*kind.n+(kind.drive??0)*(kind.n===1?1:2)+(kind.n===1?1.6:0))/2
     let put=null,use=kind;for(let c=s+half*.9;c<Math.min(end,s+half*.9+3.1);c+=.5){put=fit(r,c,side,kind,k);if(put){s=c;break}}
     // A shorter row where a long one will not go round the bend.
     if(!put&&kind.n>1)for(let n=kind.n-1;n>0&&!put;n--){const h=half*n/kind.n;for(let c=s+h*.9;c<s+h*.9+3.1;c+=.5){put=fit(r,c,side,{...kind,n},k);if(put){use={...kind,n};s=c;break}}}
     if(!put){s+=1.5;continue}
     e.build(put,use,k,seed);s+=put.W/2+.2;k++
    }}
   return e
  },
  build(g,kind,k,seed){
   const h=hash(seed*97+k*13),edge=(kind.edge??edges)[h%(kind.edge??edges).length],scheme=(kind.schemes??[27])[(h>>>4)%(kind.schemes?.length??1)];let u=-g.W/2+(g.n===1?.8:0)
   for(let i=0;i<g.n;i++){
    const L=i===0?g.ends[0]:0,R=i===g.n-1?g.ends[1]:0,c=u+L+g.w/2,p=g.at(c,g.M),own={...g.own,scheme:kind.mixed?(kind.schemes)[(h>>>4)+i&1?0:(h+i)%kind.schemes.length]:scheme,seed:h%7+1}
    const b={id:'b'+map.next++,master:kind.m,x:+p[0].toFixed(3),z:+p[1].toFixed(3),turn:g.turn,setback:g.front,own};if(endable(masterOf(kind.m).spec)){const first=i===0,last=i===g.n-1;if(g.n===1)own.ends='Both';else if(first)own.ends='Left';else if(last)own.ends='Right'}
    map.buildings.push(b);const left=L+(g.n===1?.8:0),right=R+(g.n===1?.8:0),street=g.line.map(([a,v])=>[a-c,v-g.M])
    housePlot(map,b,{back:g.back,left,right,street,...(kind.drive?{drive:L>R?'Left':'Right',garage:(h>>>7)%4!==0}:{}),seed:hash(h+i)%997,frontEdge:edge,edge:kind.fence??'Fence'});u+=L+g.w;e.count++
   }
   taken.push(g.box(-g.W/2,g.W/2,Math.min(g.M,0),g.M+g.front+g.D+g.back))
  },
  // The largest pieces of ground still free, for greens, garages and play areas.
  spare({least=13,most=60,x=[x0,x1],z=[z0,z1]}={}){
   const q=2,nx=Math.floor((x[1]-x[0])/q),nz=Math.floor((z[1]-z[0])/q),up=new Int32Array(nx),out=[],grid=new Uint8Array(nx*nz);for(let j=0;j<nz;j++)for(let i=0;i<nx;i++){const X=x[0]+(i+.5)*q,Z=z[0]+(j+.5)*q;grid[j*nx+i]=kerb(X,Z)>1&&!taken.some(t=>X>t[0]-.7&&X<t[2]+.7&&Z>t[1]-.7&&Z<t[3]+.7)&&!kept.some(t=>inside(t,X,Z))?1:0}
   for(let g=0;g<40;g++){let best=null;up.fill(0);for(let j=0;j<nz;j++){for(let i=0;i<nx;i++)up[i]=grid[j*nx+i]?up[i]+1:0;for(let i=0;i<nx;i++){let h=up[i];for(let k=i;k<nx&&h&&k-i<most/q;k++){h=Math.min(h,up[k],most/q);const a=(k-i+1)*h;if(Math.min(k-i+1,h)*q>=least&&(!best||a>best.a))best={a,i,k,j,h}}}}if(!best)break;for(let j=best.j-best.h+1;j<=best.j;j++)for(let i=best.i;i<=best.k;i++)grid[j*nx+i]=0;out.push([x[0]+best.i*q,z[0]+(best.j-best.h+1)*q,x[0]+(best.k+1)*q,z[0]+(best.j+1)*q])}
   return out
  }}
 return e
}
