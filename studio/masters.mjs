// Masters: one building (or room, object, any selection) that others copy.
// A linked copy is saved as its master's name, the few settings that are its
// own, and any hand edits made to it. Its blocks are worked out again when a
// project opens, so a change to the master reaches every copy, and a tower of
// 50,000 blocks takes a few hundred bytes in the file.
import {objects,construct,normal,flats,originals,styles,looks,titled,endable} from './construct.mjs'
import {turnBlock} from './doors.mjs'
import {storey,depth} from './bell-recipes.mjs'
const known=new Map()
export const learn=list=>{known.clear();for(const m of list)known.set(m.name,m)}
export const masters=()=>[...known.values()]
export const masterOf=name=>known.get(name)
// What each copy may choose for itself. Everything else belongs to the master.
export function ownKeys(spec){
 if(spec.kind==='Facade')return ['scheme',...(styles[spec.style].shop?['title']:[])]
 if(spec.kind==='Object')return ['seed',...Object.keys(objects[spec.object]?.range??{}).filter(k=>k!=='seed'),...(objects[spec.object]?.colour?['c']:[]),...Object.keys(objects[spec.object]?.choices??{}),...(spec.title!==undefined?['title']:[]),...['line','stops'].filter(k=>objects[spec.object]?.options?.[k]!==undefined)] // and any size it has
 if(spec.kind!=='Building')return []
 if(spec.style===flats)return ['look','scheme','title','floors']
 return ['scheme','floors','width','seed',...(endable(spec)?['ends']:[]),...(titled(spec.style)?['title']:[])]
}
export function specOf(r){
 const m=r.master&&masterOf(r.master)
 if(!m)return r.spec
 const own=Object.fromEntries(Object.entries(r.own??{}).filter(([k])=>ownKeys(m.spec).includes(k)))
 // A front brings its own colours unless the copy has picked others.
 if(own.look&&own.look!==m.spec.look&&own.scheme===undefined)own.scheme=looks[own.look].scheme
 return normal({...m.spec,...own})
}

// ---- Hand edits -----------------------------------------------------------
// Blocks have no lasting names, so an edit is kept as what went and what came.
const near=v=>Math.round(v*1e4+.137)
const place=b=>[...b.p,...b.s].map(near).join()+'|'+b.mat+'|'+(b.level??0)
const skip=new Set(['id','p','s','owner','instance','who'])
const same=b=>place(b)+JSON.stringify(Object.keys(b).filter(k=>!skip.has(k)&&b[k]!==undefined&&b[k]!==0&&b[k]!==false).sort().map(k=>[k,k==='door'?[b.door.id,b.door.swing,b.door.shut,...b.door.h.map(near)]:k==='item'?String(b[k]):b[k]]))
export function difference(base,now,spec){
 const left=new Map(),made=[],gone=[]
 for(const b of base){const k=same(b);if(!left.has(k))left.set(k,[]);left.get(k).push(b)}
 for(const b of now){const k=same(b),list=left.get(k);if(list?.length)list.pop();else{const {id,owner,instance,...v}=b;made.push(v)}}
 for(const list of left.values())for(const b of list)gone.push([...b.p,...b.s,b.mat,b.level??0])
 return made.length||gone.length?{floors:spec.floors,look:spec.look,width:spec.width,gone,made}:undefined
}
export function withEdits(blocks,edits,spec){
 if(!edits)return blocks
 // The roof moves with the number of floors. Edits to a storey that a shorter
 // copy lacks are left out, and so are edits to a front it does not have.
 const rise=spec.kind==='Building'?(spec.floors-edits.floors):0
 const shift=(y,level)=>!rise?[y,level]:level===edits.floors?[y+rise*storey,spec.floors]:level>=spec.floors?null:[y,level]
 const gone=new Map()
 for(const [x,y,z,a,b,c,mat,level] of edits.gone){const to=shift(y,level);if(!to)continue;const k=place({p:[x,to[0],z],s:[a,b,c],mat,level:to[1]});gone.set(k,(gone.get(k)??0)+1)}
 const out=gone.size?blocks.filter(b=>{const k=place(b),n=gone.get(k);if(!n)return true;gone.set(k,n-1);return false}):blocks.slice()
 const outside=b=>spec.kind==='Building'&&(Math.abs(b.p[0])>edits.width/2-.32||-b.p[2]<.32||-b.p[2]>depth-.32)
 for(const b of edits.made){
  if(edits.look!==spec.look&&(b.level??0)<edits.floors&&outside(b))continue
  const to=shift(b.p[1],b.level??0);if(!to)continue
  out.push({...b,p:[b.p[0],to[0],b.p[2]],...(rise&&to[1]!==b.level?{level:to[1],floor:to[1]}:{})})
 }
 return out
}

// ---- Building and saving --------------------------------------------------
// In the building's own coordinates, before it is turned and put in place.
const fromMaster=(r,spec=specOf(r))=>withEdits(construct(spec).blocks,masterOf(r.master)?.edits,spec)
export const pieces=r=>{const spec=specOf(r);return r.master?withEdits(fromMaster(r,spec),r.edits,spec):construct(spec).blocks}
const named=(b,fn)=>({...(b.item?{item:fn(b.item)}:{}),...(b.door?{door:{...b.door,id:fn(b.door.id)}}:{})})
export function toProject(r,b){
 const t=turnBlock(b,r.turn),{p,s}=t
 return {...t,s,p:p.map((v,i)=>v+r.p[i]),...named(t,k=>r.instance+':'+k),...(r.prefix?{part:r.prefix+b.part}:{}),owner:r.owner,instance:r.instance}
}
export function toLocal(r,b){
 const cut=k=>k.startsWith(r.instance+':')?k.slice(r.instance.length+1):k
 const {id,owner,instance,...v}=turnBlock({...b,p:b.p.map((q,i)=>q-r.p[i])},4-r.turn)
 return {...v,...named(v,cut),...(r.prefix&&b.part.startsWith(r.prefix)?{part:b.part.slice(r.prefix.length)}:{})}
}
// The hand edits on a linked copy, compared with its master as it stands.
export const handEdits=(r,rows)=>difference(fromMaster(r),rows.map(b=>toLocal(r,b)),specOf(r))
// Blocks that belong to a linked copy are left out of the saved file, once it
// is proved that they come back the same.
export function fold(d){
 const linked=Object.values(d.recipes??{}).filter(r=>r.master&&masterOf(r.master))
 if(!linked.length)return d
 const groups=new Map(linked.map(r=>[r.instance,[]])),blocks=[],out={...d,recipes:{...d.recipes},folded:[]}
 for(const b of d.blocks)(groups.get(b.instance)??blocks).push(b)
 for(const r of linked){
  const rows=groups.get(r.instance),next={...r,spec:specOf(r),rev:masterOf(r.master).revision,edits:handEdits(r,rows)}
  if(!next.edits)delete next.edits
  const count=new Map();for(const b of rows){const k=same(toLocal(r,b));count.set(k,(count.get(k)??0)+1)}
  const back=pieces(next);let ok=back.length===rows.length
  for(const b of back){const k=same(b),n=count.get(k);if(!n){ok=false;break}count.set(k,n-1)}
  if(!ok){blocks.push(...rows);continue}
  out.recipes[r.instance]=next;out.folded.push(r.instance)
 }
 out.blocks=blocks
 return out
}
export function unfold(d){
 if(!d.folded)return d
 const {folded,...out}=d;out.blocks=d.blocks.slice()
 for(const key of folded){
  const r=out.recipes[key]
  if(!r)throw Error('A linked building has lost its settings')
  for(const b of pieces(r))out.blocks.push({...toProject(r,b),id:'u'+out.next++})
  if(masterOf(r.master))r.spec=specOf(r)
 }
 return out
}
// How many copies in a project differ from the master they were saved with.
export const outdated=d=>Object.values(d.recipes??{}).filter(r=>r.master&&masterOf(r.master)&&r.rev!==undefined&&r.rev!==masterOf(r.master).revision).length

// Make a master from a finished item, or from any selection of blocks.
export function newMaster(name,d,{instance,ids}={}){
 if(!/^[a-zA-Z0-9][ a-zA-Z0-9._-]{0,59}$/.test(name))throw Error('Use a short name starting with a letter or digit')
 const r=instance&&d.recipes?.[instance]
 if(r?.op==='construct'){
  const rows=d.blocks.filter(b=>b.instance===instance).map(b=>toLocal(r,b)),spec=specOf(r)
  return {name,format:1,revision:1,spec,...editsOf(spec,rows)}
 }
 const chosen=new Set(ids),rows=d.blocks.filter(b=>chosen.has(b.id))
 if(!rows.length)throw Error('Select the blocks to turn into a master')
 const lo=[1e9,1e9,1e9],hi=[-1e9,-1e9,-1e9];for(const b of rows)for(let i=0;i<3;i++){lo[i]=Math.min(lo[i],b.p[i]-b.s[i]/2);hi[i]=Math.max(hi[i],b.p[i]+b.s[i]/2)}
 const at=[(lo[0]+hi[0])/2,lo[1],(lo[2]+hi[2])/2],spec=normal({kind:'Handmade'})
 return {name,format:1,revision:1,at,spec,...editsOf(spec,rows.map(({id,owner,instance,key,assembly,...b})=>({...b,p:b.p.map((v,i)=>v-at[i])})))}
}
const editsOf=(spec,rows)=>{const edits=difference(construct(spec).blocks,rows,spec);return edits?{edits}:{}}
// A master opens like any other asset. Its one recipe holds its settings.
export function openMaster(name){
 const m=masterOf(name);if(!m)throw Error('That master no longer exists')
 const r={op:'construct',instance:'b1',p:[0,0,0],turn:0,spec:m.spec}
 const d={name,format:1,origin:[-10,.14,-5],masterFor:name,blocks:[],next:2,recipes:{b1:r}}
 for(const b of withEdits(construct(m.spec).blocks,m.edits,m.spec))d.blocks.push({...toProject(r,b),id:'u'+d.next++})
 return d
}
// Everything in the open master is part of it, whether or not it was generated.
export function masterFrom(d){
 const m=masterOf(d.masterFor),r=Object.values(d.recipes??{}).find(r=>r.op==='construct'&&r.instance==='b1')
 if(!m)throw Error('That master no longer exists')
 const spec=r?.spec??normal({kind:'Handmade'}),at=r??{instance:'b1',p:[0,0,0],turn:0}
 const rows=d.blocks.map(b=>{const v=toLocal(at,b);delete v.key;delete v.assembly;return v})
 return {name:m.name,format:1,revision:m.revision+1,spec,...editsOf(spec,rows)}
}
