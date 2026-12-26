// The drawing surface behind Bell Street's recipes. Positions are measured
// inside a frontage: metres to the right, up, and into the building.
import {posts} from './posts.mjs'
const letters=['EHHVHHH','UHHUHHU','FGGGGGF','UHHHHHU','VGGUGGV','VGGUGGG','FGGNHHE','HHHVHHH','E44444E','71111HE',
 'HIKOKIH','GGGGGGV','HRLLHHH','HPNLJHH','EHHHHHE','UHHUGGG','EHHHLID','UHHUKIH','FGGE11U','V444444',
 'HHHHHHE','HHHHHA4','HHHLLLA','HHA4AHH','HHA4444','V1248GV',
 'EHHHHHE','4C4444E','EH1248V','U11611U','26AIV22','VGGU11U','EGGUHHE','V124888','EHHEHHE','EHHF11E']
// Signs to spell another way while something is drawn: {written: shown}.
let names=null
export function renamed(list,fn){const old=names;names=list;try{return fn()}finally{names=old}}
let rows=null,trail=[],items=0,doors=0,leaf=null
export const clamp=(v,a,b)=>Math.min(b,Math.max(a,v)),uint=v=>v>>>0,idiv=(a,b)=>Math.trunc(a/b)
export function hash(k){
 k>>>=0;k=(k^k>>>16)>>>0;k=Math.imul(k,0x7feb352d)>>>0;k=(k^k>>>15)>>>0;k=Math.imul(k,0x846ca68b)>>>0
 return (k^k>>>16)>>>0
}
export class Frame{
 constructor(o=[0,0,0],dx=1,dz=0,level=0){this.o=o;this.dx=dx;this.dz=dz;this.level=level}
 at(x,y,z){const {o,dx,dz}=this;return [o[0]+dx*x+dz*z,o[1]+y,o[2]+dz*x-dx*z]}
 sub(x,y,z,turn=0){
  let a=this.dx,b=this.dz
  for(let i=0;i<(turn&3);i++)[a,b]=[-b,a]
  return new Frame(this.at(x,y,z),a,b,this.level)
 }
 owner(_,level=0){return new Frame(this.o,this.dx,this.dz,level)}
 item(){return this}
 // Somebody belongs here (see posts.mjs). It goes with the last block drawn.
 who(pose,x=0,y=0,z=0,turn=0,{as,p=1,look}={}){
  const b=rows.at(-1);if(!b)return
  const g=this.sub(x,y,z,turn),d=g.at(0,0,1);(b.who??=[]).push([pose,...g.o.map((v,i)=>v-b.p[i]),d[0]-g.o[0],d[2]-g.o[2],as,p,...(look===undefined?[]:[look])])
 }
 b(x,y,z,w,h,d,rgb,flags=0){
  // Finish number above the paint (woven, pile and so on in bell-recipes).
  // Material in the low byte, 256 bearing masonry, 32768 working lamp.
  rows.push({p:this.at(x,y+h/2,z),s:this.dx?[w,h,d]:[d,h,w],rgb:rgb&0xffffff,skin:rgb>>>28&7,mat:flags&255,post:!!(flags&256),lamp:!!(flags&32768),
   level:this.level,trail:trail.slice(),item:0,taper:0})
  if(leaf){const b=rows.at(-1);b.door={id:leaf.id,h:[leaf.hinge[0]-b.p[0],leaf.hinge[1]-b.p[2]],swing:leaf.swing,shut:true,fit:leaf.fit}}
 }
 // A leaf that turns. `draw` gets a frame at the middle of the shut leaf's foot,
 // whose x runs along it. The hinge is at the -x end (+x with `right`), on the
 // +z face, and the leaf opens towards +z, or right round with `back`. `side` and `way` let it be hung the other way round.
 leaf(x,z,w,{shut=true,side=true,way=true,right=false,back=false,face=.02,centre=0}={},draw){
  const at=this.at(x,0,z),q=(a,b)=>{const p=this.at(x+a,0,z+b);return [p[0],p[2]]}
  if(leaf)throw Error('A door inside a door')
  // Frames look down the building's z, which runs away from the viewer.
  leaf={id:String(++doors),hinge:q(right?w/2:-w/2,face),fit:{c:q(0,centre),along:this.dx?0:2,side,way,shut}}
  const a=q(1,0),b=q(0,1),o=q(0,0),X=[a[0]-o[0],a[1]-o[1]],Z=[b[0]-o[0],b[1]-o[1]]
  leaf.swing=(Math.abs(X[1]-Z[0])+Math.abs(X[0]+Z[1])<.1?1:-1)*(right?-1:1)*(back?2:1)
  try{draw(new Frame(at,this.dx,this.dz,this.level))}finally{leaf=null}
 }
 text(word,x,y,z,height,color,aspect=.82,mat=7){
  const shown=names?.[word];if(shown!==undefined&&shown!==word){aspect*=Math.min(1,(word.length+2)/Math.max(1,shown.length));word=shown}
  const sy=height/7,sx=sy*aspect
  for(let j=0;j<word.length;j++){
   const c=word[j],k=/[A-Z]/.test(c)?c.charCodeAt(0)-65:/\d/.test(c)?26+ +c:-1
   if(k<0)continue
   const g=[...letters[k]].map(v=>parseInt(v,36))
   for(let r=0;r<7;r++)for(let i=0;i<5;i++){
    const bit=16>>i;if(!(g[r]&bit))continue
    let m=bit,w=1,h=1
    while(i+w<5&&g[r]&bit>>w){m|=bit>>w;w++}
    while(h+r<7&&(g[r+h]&m)===m)h++
    for(let a=0;a<h;a++)g[r+a]&=~m
    this.b(x+((j-word.length*.5)*6+i+.5+w*.5)*sx,y+(7-r-h)*sy,z,sx*w,sy*h,.032,color,mat)
   }
  }
 }
}
// Two axis roof ratios use the engine's packing.
export function slope(f,x,y,z,w,h,d,tw,td,c,mat=0){
 const byte=v=>Math.trunc(Math.min(255,Math.max(0,v*255+.5))),a=byte(tw/w),b=byte(td/d)
 f.b(x,y,z,w,h,d,c,mat)
 rows.at(-1).taper=(49152|(f.dx?a:b)<<16|(f.dx?b:a)<<24)>>>0
}
export function recipe(name,item,draw){
 return function(...args){
  const start=rows.length
  trail.push(name)
  try{draw(...args);if(args[0] instanceof Frame)posts[name]?.(...args)}finally{trail.pop()}
  if(!item)return
  // An item is one loose object: it falls and breaks separately from the
  // room. Chairs tucked under a table keep their own identity.
  const id=++items
  for(let i=start;i<rows.length;i++)rows[i].item||=id
 }
}
export function draw(run){
 // Measuring an object while a building is being drawn must not disturb it.
 const outer=[rows,trail,items,doors,leaf]
 rows=[];trail=[];items=0;doors=0;leaf=null
 try{run(new Frame());return rows}finally{[rows,trail,items,doors,leaf]=outer}
}
