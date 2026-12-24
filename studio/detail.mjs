import {bounds,sub,add} from './model.mjs'
import {displayBlock} from './rig-space.mjs'

export function componentBlocks(blocks){
 if(!blocks.length)throw Error('Select parts to store')
 const {c}=bounds(blocks)
 return blocks.map(({p,s,part,mat,color,surface,skin,taper,rake,finish,wear,seed,lamp,item})=>({
  p:sub(p,c),s,part,mat,color,surface,...(skin?{skin}:{}),taper,rake,finish,wear,seed,...(lamp?{lamp}:{}),...(item?{item}:{})
 }))
}
export const faces=['Front','Rear','Right','Left','Top','Bottom']
const normals=[2,2,0,0,1,1]
export const patterns=['Rivets','Louvres','Panel seams','Raised moulding']
export function detailParts(b,{face,pattern,n=8}){
 const idx=faces.indexOf(face)
 if(idx<0||!patterns.includes(pattern)||!Number.isInteger(n)||n<2||n>64)throw Error('Check face, pattern and count (2–64)')
 if(b.rake||b.taper)throw Error('Choose a flat block for raised details')
 const i=normals[idx],u=i===0?2:0,v=i===1?2:1,sign=idx%2?-1:1
 const w=b.s[u],h=b.s[v],t=Math.min(.032,w/(n*3),h/(n*3)),parts=[]
 if(t<.001)throw Error('Use fewer details or a larger face')
 function part(x,y,a,c,depth,color,mat=4){
  const p=[...b.p],s=[]
  p[i]+=sign*(b.s[i]+depth)*.5;p[u]+=x;p[v]+=y;s[i]=depth;s[u]=a;s[v]=c
  parts.push({part:b.part+' / '+pattern,p,s,color,mat,owner:b.owner,floor:b.floor,zone:b.zone})
 }
 for(let sign of [-1,1]){
  if(pattern==='Raised moulding'){
   const edge=Math.min(.075,w*.08,h*.08)
   part(0,sign*(h*.5-edge),w-edge,edge,t,b.color,b.mat)
   part(sign*(w*.5-edge),0,edge,h-3*edge,t,b.color,b.mat)
  }
  if(pattern==='Rivets')for(let j=0;j<n;j++)part(w*((j+.5)/n-.5),sign*(h*.5-t*1.6),t,t,t*.45,'#adb4b6')
 }
 for(let j=0;j<n;j++){
  if(pattern==='Louvres')part(0,h*((j+.5)/n-.5)*.9,w*.89,h*.37/n,t*1.4,'#434f57')
  if(pattern==='Panel seams'&&j)part(w*(j/n-.5),0,t*.38,h,t*.28,'#39444c')
 }
 return parts
}
// Align the two picked image points to the left and right edges of a
// selection in an orthographic elevation. Translation is relative to centre.
export function alignment(points,[iw,ih],[vw,vh],span){
 if(points.length!==2||span<1)throw Error('Pick the left and right ends of the selection')
 const [[x,y],[a,b]]=points,d=Math.hypot(a-x,b-y)
 if(d<5)throw Error('Choose points at least 5 pixels apart')
 const ratio=span/d,angle=-Math.atan2(b-y,a-x)
 const mx=(x+a-iw)/2,my=(y+b-ih)/2
 return {angle,scale:ratio/Math.min(vw/iw,vh/ih),
  x:-ratio*(mx*Math.cos(angle)-my*Math.sin(angle)),y:-ratio*(mx*Math.sin(angle)+my*Math.cos(angle))}
}
export function closeups(doc,rows=doc.blocks){
 const blocks=doc.blocks.map(b=>displayBlock(b,doc.slot)),ids=new Set(rows.map(b=>b.id))
 const {c}=bounds(blocks)
 const candidates=[]
 for(const b of blocks){
  if(!ids.has(b.id))continue
  const i=b.s.indexOf(Math.min(...b.s)),sides=b.s.filter((_,k)=>k!==i)
  const area=sides[0]*sides[1]
  candidates.push({b,i,area,span:Math.min(...sides)})
 }
 candidates.sort((a,b)=>b.area-a.area)
 const out=[],groups=new Set()
 for(const {b,i,span,area} of candidates.slice(0,200)){
  const sign=b.p[i]<c[i]?-1:1,key=b.part+'/'+i+'/'+sign
  if(groups.has(key)&&out.length>=3)continue
  let distance=Math.min(4,Math.max(.24,span*1.18))
  const target=add(doc.origin,b.p)
  target[i]+=sign*b.s[i]/2
  // Shorten the camera path to avoid peering through another wall.
  if(!((doc.slot>=12&&doc.slot<20)))for(const other of blocks){
   if(other===b||other.p.some((x,k)=>k!==i&&Math.abs(x-b.p[k])>other.s[k]*.5))continue
   const clearance=sign*(other.p[i]-b.p[i])-(b.s[i]+other.s[i])*.5
   if(clearance>=-.001)distance=Math.min(distance,.83*clearance)
  }
  if(distance<.1)continue
  const from=[...target];from[i]+=sign*distance
  if(i===1)from[2]+=distance*.18
  out.push({id:b.id,part:b.part,area,face:faces[normals.indexOf(i)+(sign<0?1:0)],from,to:target,lens:.43})
  groups.add(key)
  if(out.length===8)break
 }
 return out
}
export function variation(data,width,height){
 let sum=0,n=0
 for(let y=Math.floor(height*.28);y<height*.72;y++)for(let x=Math.floor(width*.28);x<width*.72;x++){
  const i=4*(y*width+x)
  for(let k=i;k<i+3;k++){sum+=Math.abs(data[k]-data[k+4])+Math.abs(data[k]-data[k+4*width]);n+=2}
 }
 return sum/n
}
