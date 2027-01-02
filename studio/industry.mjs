// Working buildings: the dock warehouse, big steel sheds for ports, factories
// and retail parks, the container crane and the lighthouse. Made from the same
// walls, windows and furniture as every other building.
import {recipe,slope,hash} from './bell-frame.mjs'
import {recipes as bell,tint,accent} from './bell-recipes.mjs'
import {railing,lightGlass,downpipe,window as sash} from './facades.mjs'
import {brandOf} from './brands.mjs'
import {parts} from './civic.mjs'
import {dining} from './workplaces.mjs'
import {crate,barrel,pallet,forklift,box20} from './goods.mjs'
const {slab,flight,stairSpace,wall,box,shopGlass,glassLeaves,flatRoof,pitched,stud,room,floorTiles,strip,sign,wins,spread,put,proud,span,T}=parts
const brick=3,metal=4,pane=5,wood=6,lit=7,lamp=32775,post=256
const iron=0x25333b,steel=0x89969d,ember=0xffdb99,oak=0x8a5f3a,dark=0x4a3426,chalk=0xefe9d8,ink=0x18232a,pale=0xdfe2e0
const both=fn=>{fn(-1);fn(1)},roll=(s,k,n)=>hash(s*131+k*17+5)%n,repeat=(w,pitch,fn)=>{const n=Math.max(1,Math.round(w/pitch));for(let i=0;i<n;i++)fn((i+.5)*w/n-w/2,i,n)}
const rack=recipe('pallet racking',false,(f,w,levels,seed)=>{
 const n=Math.max(1,Math.round(w/2.7)),W=w/n,H=1.55
 for(let i=0;i<=n;i++)both(s=>f.b(i*W-w/2,0,s*.45,.09,levels*H,.09,0x2d5a94,metal|(i%2?0:post)))
 for(let j=0;j<levels;j++)for(let i=0;i<n;i++){if(j){both(s=>f.b((i+.5)*W-w/2,j*H-.12,s*.45,W-.09,.12,.06,0xdd7a26,metal));f.b((i+.5)*W-w/2,j*H-.012,0,W-.1,.02,.9,0x9aa1a0,metal)}
  both(s=>{if(roll(seed,i*9+j*31+s,7))pallet(f.sub((i+.5)*W-w/2+s*W*.24,j*H+.01,0),seed+i*7+j*3+s,.65+.12*roll(seed,i+j*5+s,5))})}
})
// ---- Steel walls ------------------------------------------------------------
// Ribbed sheets above a low brick wall, on steel columns. `holes` are cut out.
function sheet(f,len,h,holes,{c,low=0x74564a,dado=1.1,rib=.5,y=0,legs=true}){
 const cuts=[-len/2,len/2,...holes.flatMap(v=>[v.x-v.w/2,v.x+v.w/2])].sort((a,b)=>a-b)
 for(let i=1;i<cuts.length;i++){const a=cuts[i-1],b=cuts[i],m=(a+b)/2;if(b-a<.02)continue
  const gaps=holes.filter(v=>Math.abs(m-v.x)<v.w/2).map(v=>[v.sill??0,(v.sill??0)+v.h]).sort((p,q)=>p[0]-q[0]),runs=[];let at=0;for(const [p,q] of gaps){if(p-at>.02)runs.push([at,p]);at=Math.max(at,q)}if(h-at>.02)runs.push([at,h])
  for(const [p,q] of runs){
   if(p<dado)repeat(b-a,2.6,(u,k,n)=>f.b(m+u,y+p,T/2,(b-a)/n-.002,Math.min(q,dado)-p,T,tint(low,(k%3)*4),brick))
   const lo=Math.max(p,dado);if(q-lo>.02)repeat(b-a,1.1,(u,k,n)=>{const w=(b-a)/n;f.b(m+u,y+lo,.17,w-.002,q-lo,.07,c,metal);repeat(w,rib,v=>f.b(m+u+v,y+lo,.11,.1,q-lo,.06,tint(c,-9),metal))})}}
 if(dado>0&&dado<h)for(let i=1;i<cuts.length;i++){const a=cuts[i-1],b=cuts[i],m=(a+b)/2;if(b-a>.05&&!holes.some(v=>Math.abs(m-v.x)<v.w/2&&(v.sill??0)<dado+.05&&(v.sill??0)+v.h>dado))f.b(m,y+dado,.05,b-a,.06,.2,tint(c,-24),metal)}
 if(legs){const n=Math.max(1,Math.round(len/5.4));for(let i=0;i<=n;i++){let x=(i/n-.5)*(len-.3);const v=holes.find(v=>Math.abs(x-v.x)<v.w/2+.12&&(v.sill??0)<1);if(v)x=v.x+Math.sign(x-v.x||1)*(v.w/2+.16);f.b(x,0,.34,.22,h+y,.08,0x5d6b70,metal|post);f.b(x,0,.46,.06,h+y,.2,0x5d6b70,metal|post)}}
}
const roller=recipe('roller door',false,(f,w,h,c,open=0)=>{
 both(s=>{f.b(s*(w/2+.09),0,.02,.18,h+.1,.24,tint(c,-26),metal);f.b(s*(w/2+.34),0,-.34,.16,.95,.16,0xe3bd35,metal);f.b(s*(w/2+.34),.4,-.34,.17,.2,.17,ink,metal)});f.b(0,h,.06,w+.36,.42,.4,tint(c,-20),metal)
 const n=Math.ceil(h/.26);for(let i=0;i<n;i++)if((i+1)/n>open)f.b(0,i*h/n,.16+.012*(i%2),w,h/n-.004,.05,tint(c,(i%2)*8),metal);if(!open){f.b(0,.9,.1,.5,.08,.05,ink,metal)}
})
const beams=recipe('steel roof frame',false,(f,w,d,rise,z)=>{const n=Math.max(1,Math.round(d/5.4)),m=6;for(let i=0;i<=n;i++){const at=z+.35+(d-.7)*i/n;both(s=>{for(let k=0;k<m;k++){const x=s*(w/2-.4-(k+.5)*(w/2-.4)/m);f.b(x,-.42+rise*(k+.5)/m,at,(w/2-.4)/m+.06,.3,.16,0x5d6b70,metal)}})}})
// A big steel shed. `use`: Works, Transit or Retail.
function shed(f,{w,seed,C,interior,title},report,d,H,use){
 const F=f.owner(0,0),R=f.owner(0,1),rise=w*.07+.4,c=C.wall,G={C,seed,mat:brick,level:0,h:H,win:{kind:'Metal strip'}},B=use==='Retail'?brandOf(title)??{band:C.door,ink:chalk}:null
 slab(F,w,d,null,use==='Retail'?0xb5b1a6:0x9a978d)
 const door={x:-w/2+2.6,w:1.1,sill:0,h:2.2},n=use==='Retail'?0:Math.max(1,Math.floor((w-6.5)/6.4)),bw=(w-5.4)/Math.max(1,n),bays=Array.from({length:n},(_,i)=>({x:-w/2+4.9+(i+.5)*bw,w:4.2,sill:0,h:4.6})),glass={x:0,w:Math.min(12,w*.45),sill:0,h:3.3}
 const front=use==='Retail'?[glass]:[door,{x:-w/2+2.6,w:3,sill:3.4,h:1.1},...bays]
 sheet(F,w,H,front,{c});sheet(F.sub(0,0,d,2),w,H,use==='Works'?bays.slice(0,1).map(v=>({...v,x:-v.x})):[{x:-w/2+3,w:3,sill:0,h:3.6}],{c})
 both(s=>{const len=d-2*T,hs=use==='Retail'?[]:spread(len,Math.round(len/7)).map(x=>({x,w:3.2,sill:H-1.9,h:1.1}));const W=F.sub(s*w/2,0,d/2,s>0?3:1);sheet(W,len,H,hs,{c});for(const v of hs){W.b(v.x,v.sill,.14,v.w,v.h,.03,lightGlass(10),pane);both(q=>W.b(v.x+q*.8,v.sill,.15,.06,v.h,.08,steel,metal))}for(let i=0;i<3;i++)downpipe(W,(i-1)*(len/2-1),H,true,true)})
 // Fronts.
 if(use==='Retail'){
  shopGlass(F.sub(glass.x,0,0),glass.w,glass.h,{doors:true,c:0x3b4449},C);glassLeaves(F,0,.1);const w2=glass.w+1.4;proud(F,0,glass.h+.1,w2,2,.5,B.band,metal);sign(F,title||'Superstore',0,glass.h+.62,.95,B.ink,w2-1.2,-.53);both(s=>{F.b(s*(w2/2-.25),0,-.32,.42,glass.h+.1,.42,tint(B.band,-10),metal|post)});proud(F,0,glass.h+2.1,w2+.1,.14,.6,B.trim??B.ink,metal);for(let i=0;i<4;i++)F.b((i-1.5)*glass.w/4,glass.h+.04,-.3,.5,.05,.2,ember,lamp)
  both(s=>{const p=F.sub(s*(w/2-2.6),0,0);p.b(0,1.3,.02,3.4,2.1,.06,B.band,metal);p.text((roll(seed,s+3,2)?'SALE':'OPEN'),0,1.9,-.03,.6,B.ink,1.2);p.b(0,1.24,-.01,3.5,.06,.1,steel,metal)})
 }else{
  const L=F.sub(door.x,0,0);f&&F.leaf(door.x,.14,1.06,{face:.03},K=>{K.b(0,.02,0,1.04,2.16,.06,tint(C.door,0),metal);K.b(0,1.3,-.035,.5,.5,.02,lightGlass(8),pane);K.b(.4,1,-.06,.05,.18,.06,steel,metal);K.b(.4,1,.06,.05,.18,.06,steel,metal)});L.b(0,2.3,-.45,1.7,.09,1,C.door,metal);L.b(0,2.22,-.4,.5,.08,.2,ember,lamp)
  sash(F.sub(door.x,3.4,0),3,1.1,{kind:'Metal strip'},C,seed);bays.forEach((v,i)=>{roller(F.sub(v.x,0,0),v.w,v.h,C.door,roll(seed,i,3)?0:.72);F.text(String(i+1),v.x,5.15,-.03,.42,chalk,1.1);F.b(v.x,5.75,-.2,.4,.12,.4,ink,metal);F.b(v.x,5.7,-.24,.3,.06,.3,ember,lamp)})
  if(use==='Works')sheet(F.sub(0,0,d,2).sub(0,0,-.0),.01,H,[],{c,legs:false});proud(F,2,H-1.35,Math.min(w-9,14),1.1,.1,tint(C.door,-6),metal);sign(F,title||'Works',2,H-1.12,.62,chalk,Math.min(w-10,13),-.12)
 }
 // Roof: sheets on frames, with a gutter, ridge vents and a little plant.
 beams(R.sub(0,H,0),w,d,rise,0);pitched(R.sub(0,H,d/2,1),d,w,rise,{tile:tint(0x8b9496,roll(seed,4,3)*4),n:Math.max(5,Math.round(w/5)),over:.18,mat:metal,seed,end:{c:c,mat:metal,ridge:0x7b8486}})
 for(let i=0;i<Math.round(d/9);i++){const z=(i+.5)*d/Math.round(d/9);R.b(0,H+rise,z,1,.5,1.6,0x9aa3a4,metal);R.b(0,H+rise+.5,z,1.3,.1,1.9,0x7b8486,metal)}
 if(interior==='Empty')return
 recipe('interior',false,()=>{
  for(let i=0;i<Math.round(d/7);i++)for(const x of spread(w,Math.max(2,Math.round(w/8))))strip(F,x,H-.02,(i+.5)*d/Math.round(d/7),1.8,.45)
  const eat=use==='Retail'&&brandOf(title)?.room;if(eat==='Diner'||eat==='Restaurant'||eat==='Takeaway'||eat==='Coffee house'){dining(F,{x0:-w/2+T+.03,x1:w/2-T-.03,z0:T+.03,z1:d-T-.03,H,seed,c:B.band,trim:B.ink,quick:eat!=='Restaurant'});return}
  if(use==='Retail'){
   floorTiles(F,-w/2+T,w/2-T,T,d-T,0xd9d6cc,0xcbc8be,1.8);put(F,'till',-w*.22,3.6,0,{w:3.6,c:B.band});put(F,'till',-w*.38,3.6,0,{w:3.6,c:B.band})
   const n=Math.floor((w-5)/3.6);for(let i=0;i<n;i++)for(let k=0;k<Math.floor((d-10)/3.6);k++){const x=-w/2+3+i*3.6,z=7.6+k*3.6;put(F,'shelves',x-.25,z,1,{wide:9,levels:4});put(F,'shelves',x+.25,z,3,{wide:9,levels:4});both(s=>F.who('browse',x+s*1.02,0,z+((i+k)%2-.5)*1.1,s>0?3:1,{p:.34}));if((i*3+k)%7===0)F.who('cook',x+1,0,z-.9*((i+k)%2-.5),3,{as:'shop',p:.6})}
   for(let i=0;i<Math.floor(w/3.2)-1;i++)put(F,'shelves',-w/2+2.4+i*3.2,d-T-.35,0,{wide:9,levels:5});return}
  // An office in the corner beside the door.
  const ox=-w/2+T,ow=4.4;room(F,{...G,h:2.9},report,'Office',ox+.03,3.4,ow,5,[{side:0,at:2.2,width:1},{side:1,at:2.6,width:1}],[]);stud(F,'z',ox+ow+.09,-8.46,-3.34,2.9,[-6],seed);stud(F,'x',3.34,ox,ox+ow+.15,2.9,[ox+2.2],seed+1);stud(F,'x',8.46,ox,ox+ow+.15,2.9,[],seed+2);F.b(ox+ow/2+.05,2.9,5.9,ow+.3,.12,5.3,0xb9b6ab,wood)
  for(let i=0;i<bays.length;i++)both(s=>F.b(bays[i].x+s*1.9,.004,d/2,.12,.006,d-2,0xe3bd35))
  if(use==='Transit'){
   const m=Math.floor((d-13)/4.6);for(let k=0;k<m;k++)rack(F.sub(w*.06,0,11.5+k*4.6),w*.72,Math.floor((H-1)/1.55),seed+k);for(let i=0;i<6;i++)pallet(F.sub(-w/2+2+i*1.5,0,d-1.4),seed+i);forklift(F.sub(w/2-3,0,8.6,1))
  }else{
   // Machines down the middle: presses, benches, a conveyor and an overhead crane.
   const k=Math.max(2,Math.floor((d-12)/5));for(let i=0;i<k;i++){const z=11+i*(d-13)/k,g=[0x4d7a63,0x3f6b88,0x8a8f8c][i%3];const a=F.sub(-w*.22,0,z,i%2?1:3);recipe('press',true,()=>{a.b(0,0,0,2.4,.7,1.7,g,metal);both(s=>a.b(s*.95,.7,.1,.45,1.6,1.3,tint(g,6),metal));a.b(0,2.3,.1,2.4,.6,1.4,tint(g,-8),metal);a.b(0,1.5,.1,.9,.8,.9,steel,metal);a.b(0,.7,.1,1.2,.14,1.2,0x5b6365,metal);a.b(-1,1.4,-.59,.3,.4,.1,ink,metal);a.b(-1,1.6,-.65,.1,.08,.04,0xd8322c,lamp)})(a)}
   const L=d-14,z0=10.5,x=w*.12;recipe('conveyor',false,()=>{for(let i=0;i<Math.round(L/2);i++)both(s=>F.b(x+s*.45,0,z0+(i+.5)*2,.08,.8,.08,0x5d6b70,metal|post));for(let i=0;i<Math.round(L/2);i++){F.b(x,.8,z0+(i+.5)*2,1.05,.1,2,ink,metal);both(s=>F.b(x+s*.54,.82,z0+(i+.5)*2,.06,.16,2,0x3f6b88,metal))}})();for(let i=0;i<Math.round(L/1.6);i++)crate(F.sub(x,.91,z0+.8+i*1.6),.55+.06*(i%3),.4+.08*(i%4),[0xb98d58,0xc9a874][i%2]);for(let i=0;i<Math.round(L/3.2);i++)F.who('cook',x+(i%2?1:-1)*1.05,0,z0+1+i*3.2,i%2?3:1,{as:'worker',p:.7})
   for(let i=0;i<4;i++)pallet(F.sub(w/2-1.5,0,11+i*3),seed+i);forklift(F.sub(w*.32,0,8,1));const y=H-1.6;recipe('overhead crane',false,()=>{both(s=>F.b(s*(w/2-.72),y,d/2,.24,.35,d-1.4,0xe0a526,metal));F.b(0,y+.35,d*.62,w-1.2,.55,.5,0xe0a526,metal);F.b(w*.1,y-.1,d*.62,.9,.45,.8,0xb98516,metal);F.b(w*.1,y-1.6,d*.62,.05,1.5,.05,iron,metal);F.b(w*.1,y-1.9,d*.62,.3,.34,.2,0xb98516,metal)})()
  }
 })()
}
// ---- Dock warehouse ---------------------------------------------------------
function warehouse(f,{w,floors,seed,C,interior,title},report){
 // Six ways to build one: gables or a parapet, arches or lintels, one hoist
 // or three, corner stones, piers or bands of darker brick.
 const kind=(seed+5)%6,d=18,H=3.35,G={C,seed,mat:brick,head:['Segmental arch','Stone lintel','Gauged brick','Soldier course','Segmental arch','Concrete'][kind],win:{kind:kind===2||kind===4?'Casement':'Metal strip',cols:3,rows:3}},st={x:w/2-T-.72,z:4.6};let y=0
 for(let level=0;level<floors;level++){
  const F=f.owner(0,level).sub(0,y,0),g={...G,level,h:H},n=Math.max(4,Math.round(w/3.6)),xs=spread(w,n,.5),mid=kind===1||kind===4?[n>>1]:kind===5&&n>6?[1,n>>1,n-2]:[n*.25|0,n-1-(n*.25|0)]
  slab(F,w,d,level?stairSpace(st.x,st.z):null,level?0x8a6844:0x8f8b80)
  const load=mid.map(i=>({x:xs[i],w:2,sill:0,h:2.5,open:true})),front=level?[...load,...wins(xs.filter((_,i)=>!mid.includes(i)),1.05,1,1.5)]:[{x:mid.length%2?xs[Math.max(0,mid[mid.length>>1]-1)]-.2:0,door:'Canopy'},...load.map(v=>({...v,w:2.6,h:2.8})),...wins(xs.filter((x,i)=>!mid.includes(i)&&Math.abs(x-(mid.length%2?xs[Math.max(0,mid[mid.length>>1]-1)]-.2:0))>1.5),1.05,1.1,1.5)]
  box(F,w,d,H,g,{front,back:[...wins(xs,1.05,1,1.5)],left:wins(spread(d-2*T,4),1.05,1,1.5),right:wins(level?spread(d-2*T,4).filter((_,i)=>i>1):spread(d-2*T,4).slice(2),1.05,1,1.5),paint:0,dress:W=>{proud(W,0,H-.2,w,.2,.07,C.stone);if(kind===0||kind===3)both(s=>{for(let i=0;i<8;i++)proud(W,s*(w/2-.25+.06*(i%2)),i*.41,.5-.12*(i%2),.4,.05,kind?C.stone:tint(C.wall,-10),kind?0:brick)});else if(kind===2||kind===5)for(const x of spread(w,n+1,.12))if(!front.some(v=>(v.open||v.door)&&Math.abs(v.x-x)<(v.door?1.03:v.w/2+.21)))proud(W,x,0,.42,H,.1,tint(C.wall,-6),brick);if(kind===3||kind===4){
   // Stop the brick courses at the jambs of the door and loading bays.
   const gaps=front.filter(v=>v.door||v.open).sort((a,b)=>a.x-b.x)
   let edge=-w/2
   const band=end=>{if(end>edge)for(const y of [.35,.95])proud(W,(edge+end)/2,y,end-edge,.16,.03,C.relief,brick)}
   for(const v of gaps){const half=v.door?.82:v.w/2;band(v.x-half);edge=Math.max(edge,v.x+half)}
   band(w/2)
  }}})
  for(const v of load){const h=level?2.5:2.8,W=level?1:1.3;both(s=>{const a=F.sub(v.x+s*(W+.07),0,-.03);a.b(s*W*.5,.05,-.05,W-.02,h-.08,.07,tint(C.door,(level%2)*6),wood);for(const k of [.4,h-.5])a.b(s*W*.5,k,-.1,W-.1,.1,.04,iron,metal)});if(level){F.b(v.x,-.06,-.32,2.2,.1,.7,0x6b4a2c,wood);both(s=>F.b(v.x+s*1.02,.9,.1,.05,.08,.05,iron,metal));F.b(v.x,.95,.1,2,.05,.05,iron,metal)}}
  if(level===floors-1)for(const i of mid){const a=F.sub(xs[i],H-.28,0);a.b(0,0,-.9,.22,.28,2,iron,metal);a.b(0,-.24,-1.6,.34,.26,.34,iron,metal);a.b(0,-3.2,-1.6,.035,3,.035,iron,metal);a.b(0,-3.4,-1.6,.18,.24,.1,iron,metal)}
  if(level===1||floors===1){const t=(title||'Albert Warehouse').toUpperCase(),out=kind===2||kind===5?.13:.03;proud(F,0,H-.92,w*.42,.62,out,0xe2dac5);sign(F,t,0,H-.82,.42,0x26333a,w*.4,-out-.015)}
  if(interior!=='Empty')recipe('interior',false,()=>{
   for(const x of spread(w,Math.max(3,Math.round(w/5.5))))for(const z of [d*.33,d*.67]){if(Math.abs(x-st.x)<1.4&&z<10)continue;F.b(x,0,z,.24,H-.35,.24,0x35463f,metal|post);F.b(x,H-.38,z,.5,.2,.5,0x35463f,metal)}
   for(const z of [d*.33,d*.67])F.b(-.2,H-.2,z,w-2*T-.6,.2,.26,0x5b4128,wood)
   for(let i=0;i<Math.round(w*1.3);i++){const r=roll(seed+level*13,i,1000),x=-w/2+1.2+(r%97)/97*(w-5),z=7+(r%31)/31*(d-8.6);if(i%3===0)barrel(F.sub(-w/2+1+i*.33,0,d-T-.5-(i%2)*.6));else if(i%3===1)crate(F.sub(-w/2+1.4+(i*1.45)%(w-6),0,10.6+(i%2)*1.6),1.05,.85+.1*(r%3),[0xa8743c,0x9c7440,0xb58d5c][r%3]);else if(z>12.6&&z<15.6)pallet(F.sub(-w/2+1.6+(i*1.9)%(w-5),0,14.1),r)}
   flight(F,st.x,st.z,H+.18,level+1<floors,level>0);for(const x of spread(w-4,3))for(const z of [4.2,11.6])strip(F,x-1,H-.2,z,1.2,.2);if(!level)put(F,'desk',-w/2+1.5,2.6,3,{});for(let i=0;i<3;i++)crate(F.sub(-w*.12+i*1.3,0,4.6+(i%2)*1.2),1,.8+.15*i,0xa8743c);F.who('clip',-w*.3,0,8,0,{as:'docker',p:.8});F.who('toil',-w*.1,0,9.3,0,{as:'docker',p:.8});F.who(level%2?'chat':'sweep',w*.12,0,7.4,3,{as:'docker',p:.6});if(level%2)F.who('chat',w*.12-.85,0,7.4,1,{as:'docker',p:.6})
  })()
  y+=H+.18
 }
 const R=f.owner(0,floors).sub(0,y,0),k=kind===4?1:Math.max(1,Math.round(w/12)),W=w/k;R.b(0,-.18,d/2,w,.16,d,0x8a6844,wood)
 if(kind===1||kind===5){
  // A flat roof behind a parapet, with roof lights and a water tank.
  const P=(x,z,a,b)=>{R.b(x,-.04,z,a,1.15,b,C.wall,brick);R.b(x,1.11,z,a+.12,.14,b+.12,C.stone)};P(0,.15,w,.3);P(0,d-.15,w,.3);both(s=>P(s*(w/2-.15),d/2,.3,d-.6));R.b(0,-.04,d/2,w-.6,.06,d-.6,0x5a5c5c)
  if(kind===5){R.b(0,1.25,.15,w*.34,.9,.3,C.wall,brick);R.b(0,2.15,.15,w*.36,.14,.42,C.stone)}for(const x of spread(w-6,3))for(const z of [5,12]){R.b(x,.02,z,1.8,.3,2.4,0x767c80,metal);R.b(x,.32,z,1.6,.05,2.2,lightGlass(3),pane)}
  const q=R.sub(w*.3,0,d*.72);both(s=>{for(const v of [-.9,.9])q.b(s*.9,.02,v,.14,1.5,.14,0x4b5357,metal|post)});q.b(0,1.52,0,2.4,.1,2.4,0x6b4a2c,wood);q.b(0,1.62,0,2.2,1.5,2.2,0x77604a,wood);q.b(0,3.12,0,2.4,.12,2.4,0x4b5357,metal);return
 }
 for(let i=0;i<k;i++)pitched(R.sub((i+.5)*W-w/2,-.04,d/2,1),d,W,W*(kind===4?.2:.3),{tile:[0x4d545b,0x4d545b,0x6a4a3c,0x565b52,0x5d5f63,0x4d545b][kind],over:.02,end:{c:C.wall,mat:brick,ridge:0x6b6f72},seed:seed+i,n:Math.max(6,Math.round(W/1.3))})
 for(let i=0;i<k;i++){const a=R.sub((i+.5)*W-w/2,0,0);a.b(0,.7,-.03,1.1,1.1,.06,C.stone);a.b(0,.8,-.07,.9,.9,.03,lightGlass(6),pane)}
}
// ---- Container crane --------------------------------------------------------
// The legs run on rails along the quay. The front of its plot is the water's
// edge, and the boom reaches out over a ship.
function crane(f,{w,seed,C,title}){
 const d=17,c=C.wall,grey=0x6f7a7e,A=f.owner(0,0),B=f.owner(0,1).sub(0,9,0),D=f.owner(0,2).sub(0,23,0),x=w/2-1,h1=9,h2=14,girder=(F,a,b,W,h,D2,col=c)=>F.b(a,b,W,h[0],h[1],h[2],col,metal)
 for(const z of [1.2,d-1.2]){both(s=>{const q=A.sub(s*x,0,z);q.b(0,.9,0,1,h1-.9,1,c,metal|post);q.b(0,.9,0,1.06,.3,1.06,tint(c,-14),metal);const t=A.sub(s*(x-.2),0,z);t.b(0,.45,0,3.6,.5,.7,grey,metal);for(let i=0;i<4;i++)t.b(-1.35+i*.9,0,0,.62,.5,.34,0x30383b,metal|post);t.b(s*1.9,.3,0,.2,.6,.5,0xe3bd35,metal)});A.b(0,h1-1.1,z,2*x-1,1.1,.9,c,metal);A.b(0,.004,z,w+4,.012,.16,0x4c4f50,metal)}
 both(s=>{A.b(s*x,h1-1,d/2,.9,1,d-3.4,c,metal);for(let i=0;i<6;i++)A.b(s*x,1.6+i*1.1,2.2+i*2.2,.36,1.2,2.3,tint(c,-6),metal)})
 for(const z of [1.2,d-1.2])both(s=>{B.b(s*x,0,z,.9,h2,.9,c,metal|post);B.b(s*x,h2*.5,z,.96,.2,.96,tint(c,-16),metal)});for(const z of [1.2,d-1.2]){B.b(0,h2-1.2,z,2*x-.9,1.2,.8,c,metal);for(let i=0;i<7;i++)both(s=>B.b(s*(x-.6-i*(x-.8)/7),1+i*1.7,z,(x-.8)/7+.2,1.75,.3,tint(c,-6),metal))}both(s=>{for(let i=0;i<7;i++)B.b(s*x,1+i*1.8,2.1+i*2.05,.3,1.85,2.2,tint(c,-6),metal);B.b(s*x,h2-1,d/2,.8,1,d-3.2,c,metal)})
 // Stairs zigzag up one leg.
 for(let k=0;k<7;k++){const L=(k<3?A:B).sub(x+1.1,(k<3?k:k-3)*3+.0,d-2.4);for(let i=0;i<10;i++)L.b(0,i*.3,(k%2?-1:1)*(i*.32-1.6)-1.4,.9,.06,.34,0x8d979a,metal);both(s=>L.b(s*.45,1.6,-1.4,.04,.05,3.6,0xe3bd35,metal));L.b(-.2,2.9,(k%2?-3.3:.5)-.0,1.4,.08,1,0x8d979a,metal);L.b(-.5,2.6,-1.4,.3,.2,4.4,grey,metal)}
 // Boom, trolley, driver's cab and stays.
 const reach=33,back=11;both(s=>{for(let i=0;i<9;i++){const z=d+back-(i+.5)*(d+back+reach)/9;D.b(s*1.7,0,z,.6,1.5,(d+back+reach)/9-.01,c,metal);D.b(s*2.5,1.5,z,.9,.06,(d+back+reach)/9-.01,grey,metal);D.b(s*2.9,2.4,z,.05,.06,(d+back+reach)/9-.01,0xe3bd35,metal);D.b(s*2.9,1.55,z,.05,.86,.05,0xe3bd35,metal)}});for(let i=0;i<10;i++)D.b(0,.2,d+back-1-i*(d+back+reach-2)/9,3,.8,.4,tint(c,-8),metal)
 for(let i=0;i<4;i++)both(s=>D.b(s*3.1,.0,1.2+i*(d-2.4)/3,.1,.1,.1,grey,metal));D.b(0,0,1.2,w-1,.9,.9,c,metal);D.b(0,0,d-1.2,w-1,.9,.9,c,metal)
 both(s=>{for(let i=0;i<5;i++)D.b(s*(1.7-.12*i),1.5+i*2.1,1.2+i*.12,.6,2.15,.7,c,metal)});D.b(0,11.6,1.8,3,.7,.9,c,metal);for(const [z1,n] of [[-reach+4,14],[d+back-3,12]])both(s=>{for(let i=0;i<n;i++){const t=(i+.5)/n;D.b(s*1.2,11.6-t*10,1.8+(z1-1.8)*t,.14,10/n+.14,Math.abs(z1-1.8)/n+.05,grey,metal)}})
 D.b(0,1.5,d+5.4,5,3.2,7,0xe4e6e2,metal);D.b(0,4.7,d+5.4,5.3,.16,7.3,grey,metal);both(s=>{for(let i=0;i<3;i++)D.b(s*2.51,2.6,d+3+i*2.2,.05,1,1.2,lightGlass(8),pane)});const t=(title||'Breakwater').toUpperCase();both(s=>D.sub(0,0,-8,s>0?3:1).text(t,0,.32,-2.02,.85,chalk,1.1))
 const tz=8;D.b(0,-.5,tz,3,.6,3,grey,metal);D.b(1.9,-2.6,tz+2.6,1.9,2.1,2.1,0xe4e6e2,metal);D.b(1.9,-2.5,tz+1.53,1.6,1.5,.05,lightGlass(12),pane);both(s=>D.b(1.9+s*.96,-2.3,tz+2.6,.04,1.3,1.6,lightGlass(12),pane));D.b(1.9,-.6,tz+2.6,.4,.6,.4,grey,metal)
 both(s=>both(q=>D.b(s*1.6,-9,tz+q*.8,.06,8.6,.06,iron,metal)));D.b(0,-9.5,tz,5.8,.5,1.2,0xe3bd35,metal);box20(D.sub(0,-12.1,tz),6.06,seed)
 for(const z of [-reach,-6,d+back])D.b(0,1.6,z+.3,.3,.4,.3,0xd8322c,lamp);for(const z of [-20,-8,4,14])both(s=>{D.b(s*1.7,-.16,z,.6,.16,.6,ink,metal);D.b(s*1.7,-.2,z,.5,.05,.5,ember,lamp)})
}
// ---- Lighthouse -------------------------------------------------------------
// A ring wall, as rows of blocks: `gaps` are openings {a:angle side, w, y, h}.
const ring=(f,r,t,h,c,mat,step=.42,front)=>{const n=Math.ceil(r/step);for(let i=-n;i<n;i++){const z=(i+.5)*r/n,X=Math.sqrt(Math.max(0,r*r-z*z)),q=r-t,I=Math.abs(z)<q?Math.sqrt(q*q-z*z):0
 if(I<.02)f.b(0,0,z,2*X,h,r/n,c,mat);else both(s=>{f.b(s*(X+I)/2,0,z,X-I,h,r/n,c,mat)})}}
function lighthouse(f,{floors,seed,C}){
 const cz=4,H=2.8,R=l=>3.6-l*.17,white=0xeeebe0;for(let l=0;l<floors;l++){
  const F=f.owner(0,l).sub(0,l*H,cz),r=R(l),c=l%2?C.wall:white;if(!l){F.b(0,-.18,0,8,.18,8,0x9a958a);ring(F,r+.35,.7,.5,0x9a958a,0)}
  // The doorway is cut out of the front of the first ring.
  for(let k=0;k<4;k++){const y=k*H/4,n=Math.ceil(r/.42),t=.5;for(let i=-n;i<n;i++){const z=(i+.5)*r/n,X=Math.sqrt(Math.max(0,r*r-z*z)),q=r-t,I=Math.abs(z)<q?Math.sqrt(q*q-z*z):0,way=!l&&k<3&&z<0?.62:l%2&&k===2&&(l%4===1?z<0:z>0)?.3:0
   both(s=>{const a=Math.max(I,way);if(X-a>.02)F.b(s*(X+a)/2,y,z,X-a,H/4,r/n,tint(c,((i+k)&1)*3),brick|(k||i%3?0:post))})}}
  if(l%2){const s=l%4===1?-1:1;F.b(0,H/2,s*(r-.3),.6,H/4,.05,lightGlass(10),pane);F.b(0,H/2-.08,s*(r+.02),.8,.1,.24,chalk)}
  F.b(0,0,0,.44,H,.44,0xb9b1a0,post);for(let i=0;i<15;i++){const a=i/15*Math.PI*2+Math.PI,q=(r-.5)*.56,x=Math.sin(a)*q,z=Math.cos(a)*q;F.b(x,(i+1)*H/15-.1,z,.5+Math.abs(Math.sin(a))*1.15,.1,.5+Math.abs(Math.cos(a))*1.15,0x7d8580,metal)}
  if(l&&l%2)F.b(.9,H-.7,r-.62,.3,.22,.12,ember,lamp)
 }
 const F0=f.owner(0,0).sub(0,0,cz),z0=-R(0);F0.leaf(0,z0+.3,1.16,{face:.04},L=>{for(let i=0;i<5;i++)L.b((i-2)*.23,.02,0,.225,2.05,.06,tint(C.door,(i%2)*8),wood);L.b(.42,1,-.06,.06,.16,.06,0xd5a456,metal)});both(s=>F0.b(s*.75,0,z0+.12,.26,2.2,.4,0xb9b1a0));F0.b(0,2.1,z0+.12,1.8,.28,.44,0xb9b1a0);F0.b(0,2.55,z0-.06,.3,.3,.2,ember,lamp)
 const y=floors*H,T1=f.owner(0,floors).sub(0,y,cz),r=R(floors-1)+.75
 // A floor with a well for the stairs, the gallery, then the lantern.
 ring(T1.sub(0,-.02,0),r,r-1.15,.2,chalk,0,.42);T1.b(0,-.02,-.95,2.2,.2,.5,chalk)
 for(let i=0;i<28;i++){const a=i/28*Math.PI*2;T1.b(Math.sin(a)*(r-.1),.18,Math.cos(a)*(r-.1),.06,1,.06,C.wall,metal)}for(const q of [.6,1.14])for(let i=0;i<28;i++){const a=(i+.5)/28*Math.PI*2;T1.b(Math.sin(a)*(r-.1),q,Math.cos(a)*(r-.1),.12+Math.abs(Math.cos(a))*.86*r/3.4,.05,.12+Math.abs(Math.sin(a))*.86*r/3.4,C.wall,metal)}
 ring(T1.sub(0,.18,0),1.9,.3,.75,white,brick|post);for(let i=0;i<12;i++){const a=(i+.5)/12*Math.PI*2;T1.b(Math.sin(a)*1.75,.93,Math.cos(a)*1.75,.1,2,.1,C.wall,metal|post)}ring(T1.sub(0,.95,0),1.72,.05,1.95,0xb8dfe2,pane)
 T1.b(0,.18,0,.5,1.2,.5,0x5d6b70,metal);T1.b(0,1.38,0,1.1,.9,1.1,0xfff2c8,lamp);T1.b(0,1.3,0,1.3,.08,1.3,0xd5a456,metal);T1.b(0,2.28,0,1.3,.08,1.3,0xd5a456,metal)
 for(let i=0;i<5;i++)ring(T1.sub(0,2.93+i*.26,0),2.05-i*i*.085,Math.max(.4,2.05-i*i*.085),.27,C.wall,metal);T1.b(0,4.2,0,.4,.4,.4,C.wall,metal);T1.b(0,4.6,0,.08,1.1,.08,iron,metal)
}
export const industry={
 'Dock warehouse':{width:[18,40],w:26,depth:18,floors:4,most:6,scheme:3,title:'Albert Warehouse',note:'brick floors of crates and barrels, with hoists',draw:warehouse,C:{wall:0x6e4b40,relief:0x553a32,stone:0xb9a98d,door:0x2f5b57}},
 'Transit shed':{width:[18,42],w:30,depth:36,floors:1,scheme:6,title:'Port Freight',note:'loading doors and tall racks of goods',draw:(f,s,r)=>shed(f,s,r,36,8.6,'Transit'),C:{wall:0x7f9aa6,door:0x24506e}},
 'Industrial unit':{width:[14,34],w:20,depth:28,floors:1,scheme:9,title:'Hudson Works',note:'machines, a conveyor and an overhead crane',draw:(f,s,r)=>shed(f,s,r,28,7.2,'Works'),C:{wall:0xa9b0a6,door:0x9c3a2e}},
 'Retail unit':{width:[18,36],w:26,depth:30,floors:1,scheme:12,title:'Halfords',note:'one big shop for a retail park',draw:(f,s,r)=>shed(f,s,r,30,6.6,'Retail'),C:{wall:0xc9c6bb,door:0x33515f}},
 'Dock crane':{width:[16,22],w:18,depth:17,floors:1,scheme:5,title:'Breakwater',note:'lifts containers off the ships',draw:crane,C:{wall:0x2f6f9c}},
 Lighthouse:{width:[8,8],w:8,depth:8,floors:8,most:11,scheme:2,note:'a winding stair up to the lamp',draw:lighthouse,C:{wall:0xb8332b,door:0x24506e}}
}
