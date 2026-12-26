// A ship's plates as Studio blocks, and back. Every plate comes back exactly as
// it was, so a ship opened and saved without a change is still the same ship.
// No files and no page in here.
const key=v=>Math.round(v*1e4),hex=c=>'#'+(c&0xffffff).toString(16).padStart(6,'0')
const words=['Concrete','Earth','Asphalt','Brick','Steel','Glass','Wood','Prop','Foliage']
// A plate that slopes, curves or narrows keeps how in the top of its material.
export function toBlock(p,i){
 const mat=p.mat&255,bent=p.mat>>>28?(p.mat&~255)>>>0:0,skin=p.rgb>>>28&7,deck=Math.floor((p.y+.02)/2.8)
 return {id:'s'+i,p:[p.x,p.y,p.z],s:[p.l,p.h,p.w],color:hex(p.rgb),mat,part:(p.tags&4?'Hull':p.tags&3?'Bulkheads':p.tags&8?'Inside':'Outside')+' / '+(deck<0?'Below the water':'About '+Math.round(deck*2.8)+' m up')+' / '+words[mat],...(skin?{skin}:{}),...(!bent&&p.mat&32768?{lamp:true}:{}),...(bent?{bent}:{}),...(p.tags?{tags:p.tags}:{})}
}
export function toPlate(b){
 if(b.model||b.who)throw Error('The crew and passengers of a ship have places of their own. Take the person off again')
 const [x,y,z]=b.p,[l,h,w]=b.s;if(Math.abs(x)>190||Math.abs(z)>95||y<-35||y>150)throw Error('A block stands too far away from the ship')
 return {x,y,z,l,h,w,rgb:parseInt(b.color.slice(1),16)|(b.skin??0)<<28,mat:b.bent?(b.bent|b.mat)>>>0:b.mat|(b.lamp&&b.mat===7?32768:0),tags:b.tags??0}
}
const name=p=>[p.x,p.y,p.z,p.l,p.h,p.w].map(key).join()+'|'+p.rgb+'|'+(p.mat>>>0)+'|'+p.tags
const pack=p=>[p.x,p.y,p.z,p.l,p.h,p.w,p.rgb,p.mat,p.tags],unpack=([x,y,z,l,h,w,rgb,mat,tags])=>({x,y,z,l,h,w,rgb,mat,tags})
// What went and what came. Plates have no lasting names, so they go by what they are.
export function difference(base,now){
 const left=new Map(),made=[],gone=[];for(const p of base){const k=name(p),l=left.get(k);if(l)l.push(p);else left.set(k,[p])}
 for(const p of now){const l=left.get(name(p));if(l?.length)l.pop();else made.push(pack(p))}
 for(const l of left.values())for(const p of l)gone.push(pack(p))
 return {gone,made}
}
export function edited(plates,{gone,made}){
 const less=new Map();for(const p of gone){const k=name(unpack(p));less.set(k,(less.get(k)??0)+1)}
 return [...plates.filter(p=>{if(!less.size)return true;const k=name(p),n=less.get(k);if(!n)return true;if(n>1)less.set(k,n-1);else less.delete(k);return false}),...made.map(unpack)]
}
// The way a turned plate faces, as the engine works it out (`facing` in
// native/rivercraft.inc): its own forward, up and starboard.
export function axesOf(bent){
 const kind=bent>>>28
 if(kind===5){
  const x=((bent>>>18&1023)-512)/256,y=((bent>>>8&1023)-512)/256,n=Math.hypot(x,y,1),m=Math.hypot(1,x),r=[-x/n,-y/n,1/n],f=[1/m,0,x/m]
  return [f,[r[1]*f[2]-r[2]*f[1],r[2]*f[0]-r[0]*f[2],r[0]*f[1]-r[1]*f[0]],r]
 }
 const a=((bent>>>15&8191)-4096)/1024,c=Math.cos(a),s=Math.sin(a)
 return kind===1?[[c,s,0],[-s,c,0],[0,0,1]]:kind===2?[[c,0,-s],[0,1,0],[s,0,c]]:kind===3?[[1,0,0],[0,c,s],[0,-s,c]]:[[1,0,0],[0,1,0],[0,0,1]]
}
// How much of its width a plate keeps at its after and forward ends.
export const endsOf=bent=>{if(bent>>>28!==4)return [1,1];const v=1-(bent>>>16&255)/255;return bent&0x01000000?[v,1]:[1,v]}
