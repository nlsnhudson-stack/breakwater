// Road pieces. Each is a square tile, 17 m a side: the width of Bell Street
// from wall to wall. Straight pieces run left to right. A map turns them.
// Lamps, trees and shelters are not part of a piece. A piece only says which
// master stands where, so one lamp master serves every street.
import {recipe,hash} from './bell-frame.mjs'
import {tint} from './bell-recipes.mjs'
export const tile=17,half=8.5,lane=2.1,kerbAt=4.25,walkAt=6.35,paveTop=.14
// Open sides: 0 right (+x), 1 up the plan (-z), 2 left, 3 down (+z).
export const roadPieces={
 Straight:{open:[0,2]},'Zebra crossing':{open:[0,2]},'Bus stop':{open:[0,2]},
 Bend:{open:[0,1]},'T junction':{open:[0,1,2]},Crossroads:{open:[0,1,2,3]},'Dead end':{open:[0]}
}
export const centreLines=['Dashes','Solid','None'],edgeLines=['Double yellow','Single yellow','None'],lampChoices=['Both sides','One side','None']
export const roadDefaults=piece=>({kind:'Road',piece,seed:7,surface:0x53575c,paving:0xb5afa4,kerb:0xa6a49d,centre:'Dashes',edge:piece==='Bus stop'||roadPieces[piece].open.length>2?'None':'Double yellow',lamps:piece==='Dead end'?'One side':'Both sides',trees:piece==='Straight'})
const white=0xe1ded0,yellow=0xe2b547,box=(f,x,y,z,w,h,d,c,m=0)=>{if(w>.004&&d>.004)f.b(x,y,-z,w,h,d,c,m)}

// Paving over part of a tile, as strips. `inside(x)` gives the stretches of z
// that are paved at x. Kerb stones follow every edge that meets the road.
function paved(f,spec,n,edges){
 const {paving,kerb}=spec,w=tile/n,strips=[]
 for(let i=0;i<n;i++)strips.push(edges(-half+(i+.5)*w).filter(([a,b])=>b-a>.02))
 const open=(i,z)=>i>=0&&i<n&&!strips[i].some(([a,b])=>z>a-.001&&z<b+.001)
 let run=null
 const flush=to=>{if(run)box(f,(run.x+to)/2,0,(run.a+run.b)/2,to-run.x,paveTop,run.b-run.a,paving);run=null}
 // Equal strips side by side are one slab.
 const slabs=strips.map(list=>list.map(([a,b])=>[a>-half+.01?a+.15:a,b<half-.01?b-.15:b]).filter(([a,b])=>b>a))
 for(let k=0;k<2;k++){
  for(let i=0;i<=n;i++){
   const s=slabs[i]?.[k],x=-half+i*w
   if(!s||!run||Math.abs(run.a-s[0])>1e-6||Math.abs(run.b-s[1])>1e-6)flush(x)
   if(s&&!run)run={x,a:s[0],b:s[1]}
  }
 }
 for(let i=0;i<n;i++)for(const [a,b] of strips[i]){
  const x=-half+(i+.5)*w,c=tint(kerb,hash(i*7+Math.round(a*3)+99)%16)
  for(const [z,edge] of [[a,a>-half+.01],[b,b<half-.01]])if(edge)box(f,x,.004,z+(z===a?.073:-.073),w,.146,.146,c)
  // The riser between two strips of different length.
  for(const d of [-1,1]){
   const near=i+d<0||i+d>=n?null:strips[i+d];if(!near)continue
   let from=a+.146,to=b-.146
   for(let z=from;z<to;){const o=open(i+d,z);let e=z+.05;while(e<to&&open(i+d,e)===o)e+=.05;e=Math.min(e,to);if(o)box(f,x+d*(w/2-.06),.004,(z+e)/2,.12,.146,e-z,c);z=e}
  }
 }
}
const dashes=(f,a,b,spec)=>{
 if(spec.centre==='None')return
 if(spec.centre==='Solid'){box(f,(a+b)/2,0,0,b-a,.008,.127,white,2);return}
 const n=Math.round((b-a)/5.667);for(let i=0;i<n;i++)box(f,a+(i+.5)*(b-a)/n,0,0,Math.min(2.19,(b-a)/n*.55),.008,.127,white,2)
}
const sideLines=(f,a,b,side,spec)=>{if(spec.edge!=='None')for(let i=0;i<(spec.edge==='Double yellow'?2:1);i++)box(f,(a+b)/2,0,side*(4.007-i*.159),b-a,.009,.082,yellow,2)}
const drains=(f,xs)=>{for(const [x,s] of xs){box(f,x,0,s*4.004,.575,.016,.384,0x454d55,4);for(let j=-2;j<=2;j++)box(f,x+.094*j,.016,s*4.004,.049,.007,.307,0x18232a,4)}}
const cover=(f,x,z)=>{box(f,x,0,z,.667,.012,.673,0x444649,4);box(f,x,.012,z,.599,.007,.598,0x656468,4);for(let i=0;i<5;i++)box(f,x-.221+.109*i,.019,z,.028,.006,.525,0x454d55,4)}
const arc=(f,cx,cz,r,a,b,w,c)=>{ // painted line along a curve, in short straight pieces
 const n=Math.max(2,Math.round(r*Math.abs(b-a)/.16));for(let i=0;i<n;i++){const t=a+(i+.5)*(b-a)/n;box(f,cx+r*Math.cos(t),0,cz+r*Math.sin(t),Math.max(w,.17*Math.abs(Math.sin(t))),.008,Math.max(w,.17*Math.abs(Math.cos(t))),c,2)}
}
const giveWay=(f,at,spec)=>{ // where a side road meets the junction, seen from the road
 for(let j=0;j<4;j++)for(let k=0;k<2;k++)f.sub(0,0,0,at).b(-half+.2+k*.306,0,-(.5+j*.95),.123,.01,.62,white,2)
 if(spec.centre!=='None')f.sub(0,0,0,at).b(-half+1.3,0,0,1.4,.008,.106,white,2)
}
const word=(f,x,z,text,side)=>{ // read by drivers going along +x
 const g={B:'UHUHU',U:'HHHHE',S:'FGE1U',T:'V4444',O:'EHHHE',P:'UHUGG'}
 ;[...text].forEach((ch,j)=>[...(g[ch]??'')].forEach((row,r)=>{const bits=parseInt(row,32);for(let i=0;i<5;i++)if(bits>>4-i&1)box(f,x+side*(-(r-2)*.36),0,z+side*((j-(text.length-1)/2)*.55+(i-2)*.09),.36,.009,.09,0xe4bc54,2)}))
}

export const road=recipe('road',false,function(f,spec){
 const {piece,seed}=spec,open=roadPieces[piece].open
 box(f,0,-.137,0,tile,.137,tile,spec.surface,2)
 if(open.length===2&&open[1]===2){
  for(const s of [-1,1]){
   box(f,0,0,s*(half+kerbAt+.146)/2,tile,paveTop,half-kerbAt-.146,spec.paving)
   for(let i=0;i<tile;i++)box(f,-half+i+.5,.004,s*(kerbAt+.073),.994,.146,.146,tint(spec.kerb,hash(i+s*17+seed)%16))
  }
  drains(f,[[-4.4,1],[4.4,-1]]);cover(f,((seed*7)%5-2)*1.7,seed%2?1.147:-1.133)
  if(piece==='Zebra crossing'){
   for(let j=0;j<9;j++)box(f,0,0,.947*(j-4),3.145,.01,.471,white,2)
   for(const s of [-1,1]){
    box(f,s*2.18,0,s*2.092,.218,.009,3.912,white,2);sideLines(f,-half,-2.6,s,spec);sideLines(f,2.6,half,s,spec)
    box(f,0,paveTop,s*4.9,2.928,.012,.977,0xbe7154)
    for(let i=0;i<20;i++)for(let j=0;j<5;j++)box(f,-1.323+i*.139,.152,s*(4.527+j*.181),.063,.012,.062,0xd8855d)
   }
   dashes(f,-half,-2.7,spec);dashes(f,2.7,half,spec)
  }else if(piece==='Bus stop'){
   dashes(f,-half,half,spec);sideLines(f,-half,half,-1,{...spec,edge:'Double yellow'})
   for(let j=-8;j<=8;j++)box(f,j*.945,0,1.6,.606,.01,.112,yellow,2)
   box(f,0,0,3.99,16.1,.01,.21,yellow,2);for(const s of [-1,1])box(f,s*8.05,0,2.8,.126,.009,2.4,yellow,2)
   word(f,-2.7,2.8,'STOP',-1);word(f,2.7,2.8,'BUS',-1)
  }else{dashes(f,-half,half,spec);for(const s of [-1,1])sideLines(f,-half,half,s,spec)}
  return
 }
 if(piece==='Bend'){
  // Round the corner at the top right, where the two open sides meet.
  const at=(x,r)=>{const u=half-x;return u<r?Math.sqrt(r*r-u*u):-1}
  paved(f,spec,44,x=>{const i=at(x,kerbAt),o=at(x,tile-kerbAt);return [[-half,-half+Math.max(0,i)],[o<0?-half:-half+o,half]]})
  if(spec.centre!=='None')for(let i=0;i<3;i++){const s=Math.PI/2,a=s+(i+.22)*s/3;arc(f,half,-half,half,a,spec.centre==='Solid'?s+(i+1.22)*s/3:a+.19,.127,white)}
  if(spec.edge!=='None')for(let i=0;i<(spec.edge==='Double yellow'?2:1);i++){arc(f,half,-half,kerbAt+.243+i*.159,Math.PI/2,Math.PI,.082,yellow);arc(f,half,-half,tile-kerbAt-.243-i*.159,Math.PI/2,Math.PI,.082,yellow)}
  cover(f,-1.3,1.3);return
 }
 if(piece==='Dead end'){
  const r=6.9
  paved(f,spec,50,x=>{const h=Math.max(Math.abs(x)<r?Math.sqrt(r*r-x*x):0,x>0?kerbAt:0);return h?[[-half,-h],[h,half]]:[[-half,half]]})
  dashes(f,5.7,half,{...spec,centre:spec.centre==='None'?'None':'Dashes'});cover(f,0,0);return
 }
 // Junctions: a rounded corner between every two open sides.
 const has=d=>open.includes(d),r=kerbAt
 paved(f,spec,68,x=>{
  const u=half-Math.abs(x),right=x>0,q=u<r?Math.sqrt(r*r-u*u):0,side=right?0:2,list=[]
  if(has(1)){if(q)list.push([-half,-half+q])}else list.push([-half,-kerbAt])
  if(has(3)){if(q)list.push([half-q,half])}else list.push([kerbAt,half])
  return list.filter(([a,b])=>b>a&&has(side))
 })
 for(const d of open)if(piece==='Crossroads'||d===1)giveWay(f,(2-d+4)%4,spec)
 if(piece==='T junction')dashes(f,-half,half,spec)
 cover(f,.8,-.9)
})
// What stands on a piece: the name of a master, its place and its quarter turn.
export function furniture(spec){
 const {piece,lamps,trees}=spec,out=[],put=(name,x,z,turn=0)=>out.push({master:name,x,z,turn})
 const lampAt=4.652,S=piece==='Straight'||piece==='Zebra crossing'||piece==='Bus stop'
 if(S){
  if(lamps!=='None'){put('Street lantern',-5.9,-lampAt);if(lamps==='Both sides'&&piece!=='Bus stop')put('Street lantern',5.9,lampAt)}
  if(trees&&piece==='Straight'){put('Street tree',.4,-5.15);put('Street tree',-.6,5.15)}
  if(piece==='Zebra crossing')for(const s of [-1,1])put('Belisha beacon',0,s*4.62)
  if(piece==='Bus stop'){put('Bus shelter',1,5.35);put('Street bench',5.4,-5.4,2)}
 }else if(piece==='Bend'){if(lamps!=='None')put('Street lantern',-4.9,4.9)}
 else if(piece==='Dead end'){if(lamps!=='None')put('Street lantern',-7.7,0,1)}
 else if(piece==='T junction'){if(lamps!=='None')put('Street lantern',0,lampAt)}
 else if(lamps!=='None')put('Street lantern',-6.6,-6.6)
 return out
}
export function normalRoad(input){
 const choice=(v,label,list)=>{if(!list.includes(v))throw Error('Unknown '+label+': '+v)}
 choice(input.piece,'road piece',Object.keys(roadPieces))
 const s={...roadDefaults(input.piece),...Object.fromEntries(Object.entries(input).filter(([,v])=>v!==undefined))}
 if(!Number.isInteger(s.seed)||s.seed<0||s.seed>9999)throw Error('Variation must be a whole number from 0 to 9999')
 choice(s.centre,'centre line',centreLines);choice(s.edge,'edge line',edgeLines);choice(s.lamps,'lamp choice',lampChoices);s.trees=!!s.trees
 for(const k of ['surface','paving','kerb'])if(!Number.isInteger(s[k])||s[k]<0||s[k]>0xffffff)throw Error('Unknown road colour')
 return s
}
