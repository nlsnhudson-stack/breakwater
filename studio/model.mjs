import {detailParts} from './detail.mjs'
import {validateShip} from './ship.mjs'
import {applySurface,validateSurface} from './workshop.mjs'
import {architecture,stairwell} from './architecture.mjs'
import {construct,normal} from './construct.mjs'
import {masterOf,specOf,pieces,toProject,handEdits,ownKeys} from './masters.mjs'
import {setDrive,wheelArches,checkDrive} from './vehicles.mjs'
import {makeComponent,finish,bevel,optimise,sculpt} from './craft.mjs'
export const materials=['Concrete','Earth','Asphalt','Brick','Steel','Glass','Wood','Prop','Foliage']
export const palette=['#97948c','#785838','#414651','#ae553c','#30404a','#93d9de','#bc8251','#fff4d0','#537940']
export const axes=[0,1,2], xyz=f=>axes.map(f),add=(a,b)=>xyz(i=>a[i]+b[i]), sub=(a,b)=>xyz(i=>a[i]-b[i]),mul=(a,k)=>a.map(v=>v*k)
export function bounds(bs){
 let lo=[Infinity,Infinity,Infinity],hi=mul(lo,-1)
 for(let b of bs)for(let i of axes){lo[i]=Math.min(lo[i],b.p[i]-b.s[i]/2);hi[i]=Math.max(hi[i],b.p[i]+b.s[i]/2)}
 if(!bs.length){lo=[-.5,0,-.5];hi=[.5,1,.5]}
 return {lo,hi,c:mul(add(lo,hi),.5),s:sub(hi,lo)}
}
import {turnBlock,mirrorDoor,validDoor} from './doors.mjs'
export const vector=a=>Array.isArray(a)&&a.length===3&&a.every(Number.isFinite)
// Finishes a block carries with it into any map. Keep the order: the engine's
// surface_skin.inc numbers them the same way.
export const skins=['None','Fabric','Carpet','Glazed tile','Plaster','Gloss paint','Leather','Enamel']
// Street blocks remember that a finish was removed. Others simply have none.
export const bare=b=>{if(b.id?.[0]==='r')b.skin=0;else delete b.skin}
// One street shows about this many blocks. Linked copies count here too,
// although a saved project keeps them only once.
export const limit=400000
export function check(d){
 if(d.format!==1||!Array.isArray(d.blocks)||d.blocks.length>limit||!vector(d.origin)||typeof d.name!=='string')throw Error('Invalid project header')
 if(d.ship!==undefined){if(d.slot!==10||!d.ship)throw Error('Invalid ship project');validateShip(d.ship)}
 if(d.drive!==undefined)checkDrive(d)
 const ids=new Set()
 for(let b of d.blocks){
 if(!vector(b.p)||!vector(b.s)||b.s.some(v=>v<=0||v>500)||b.p.some(v=>Math.abs(v)>500)||!Number.isInteger(b.mat)||!materials[b.mat]||!/^#[0-9a-f]{6}$/i.test(b.color)||typeof b.part!=='string'||typeof b.id!=='string'||ids.has(b.id))throw Error('Invalid or duplicate block '+b.id)
 if(b.door!==undefined&&!validDoor(b.door))throw Error('Invalid door')
 if(b.surface!==undefined)validateSurface(b)
 if(b.skin!==undefined&&!skins[b.skin])throw Error('Invalid built-in finish')
 if(b.coat!==undefined&&!(Number.isInteger(b.coat)&&b.coat>=0&&b.coat<13)||b.n!==undefined&&!vector(b.n))throw Error('Invalid vehicle finish '+b.id)
 if(b.c!==undefined&&!(Array.isArray(b.c)&&b.c.length===24&&b.c.every(v=>Number.isInteger(v)&&Math.abs(v)<32768)&&Array.isArray(b.cn)&&b.cn.length===24&&b.cn.every(v=>Number.isInteger(v)&&Math.abs(v)<128)))throw Error('Invalid vehicle corners '+b.id)
 ids.add(b.id)
 }
 return d
}
export function find(d,q={}){
 const ids=q.ids&&new Set(q.ids)
 return d.blocks.filter(b=>(!ids||ids.has(b.id))&&['id','part','mat','color','floor','key','owner','level','assembly','instance','finish','zone'].every(k=>q[k]===undefined||q[k]===b[k])&&(!q.prefix||b.part.startsWith(q.prefix))&&(!q.min||axes.every(i=>b.p[i]>=q.min[i]))&&(!q.max||axes.every(i=>b.p[i]<=q.max[i])))
}
export function project(name='Untitled'){return {name,format:1,origin:[-10,.14,-5],blocks:[],next:1}}
// A door's hinge is measured from each block, so it follows when one is split.
const keepHinge=(v,b)=>{if(v.door)v.door={...v.door,h:[b.door.h[0]+b.p[0]-v.p[0],b.door.h[1]+b.p[2]-v.p[2]]}}
export function transact(src,commands){
 // Blocks nobody touches are shared with the project as it was, so each undo
 // step costs only what changed.
 const {blocks,...rest}=src,d={...structuredClone(rest),blocks:blocks.slice()}
 const swap=map=>{if(map.size)d.blocks=d.blocks.map(b=>map.get(b)??b)}
 let last=[],entry
 function put(b){
 if(d.blocks.length>=limit)throw Error('Project block limit')
 const v={mat:4,color:palette[4],part:'Structure',...b,id:'u'+d.next++}
 d.blocks.push(v);last.push(v.id);return v
 }
 for(const cmd of commands){
 const {op,where,p,s,by,axis=0,n=1}=cmd
 if(d.scene&&cmd.owner!==undefined&&!d.scene.includes(cmd.owner))throw Error('Unknown scene owner')
 if(!Number.isInteger(axis)||axis<0||axis>2)throw Error('Invalid axis')
 if(!Number.isInteger(n)||n<1||n>2000)throw Error('Invalid repeat count')
 let rows=where==='last'?find(d,{ids:last}):where?find(d,where):[]
 if(rows.length){const own=new Map(rows.map(b=>[b,{...b,p:[...b.p],s:[...b.s]}]));swap(own);rows=rows.map(b=>own.get(b))}
 last=[];entry=d.next
 // Plates that slope or curve are made for their place in the hull.
 if(d.sails&&rows.some(b=>b.bent)&&!['set','skin','move','delete','copy','group','ungroup'].includes(op))throw Error('Some of these plates slope or curve with the hull. They can be moved, copied, painted or deleted, but not cut, turned or resized')
 const block=(p,s)=>put({p,s,mat:cmd.mat??4,color:cmd.color??palette[cmd.mat??4],part:cmd.part||'Structure',owner:cmd.owner,...(cmd.lamp?{lamp:true}:{}),...(Number.isInteger(cmd.floor)?{level:cmd.floor,floor:Math.max(0,cmd.floor)}:{})})
 if(d.slot>=12&&d.slot<20&&!['move','set','scale','surface'].includes(op))throw Error('Aircraft topology is fixed')
 if(op==='drive'){const next=setDrive(d,cmd.set);d.drive=next.drive;d.blocks=next.blocks;continue}
 if(op==='arches'){const {doc:next,cut}=wheelArches(d);if(!cut)throw Error('The wheels already turn freely');d.blocks=next.blocks;d.next=next.next;continue}
 if(op==='ship'&&d.ship){d.ship=validateShip({...d.ship,...cmd.settings});continue}
 if(op==='detail'){
 if(!rows.length)throw Error('Select one or more blocks')
 for(const row of rows)for(const item of detailParts(row,cmd))put(item)
 continue
 }
 if(op==='architecture'){
 if(d.slot!=null||d.scene)throw Error('Open one property or a new static asset')
 if(cmd.kind==='Stairwell'){
 const {old,blocks}=stairwell(d,cmd),first={...old,...blocks.shift(),id:old.id}
 swap(new Map([[old,first]]));last.push(old.id)
 for(let b of blocks)put(b)
 continue
 }
 const assembly='a'+d.next
 for(const b of architecture(cmd))put({...b,assembly})
 continue
 }
 if(op==='group'||op==='ungroup'){
 if(!rows.length)throw Error('Select blocks to group')
 const label=cmd.name?.trim()
 if(op==='group'&&(!label||label.includes('/')))throw Error('Use a single group name')
 for(let b of rows){
 let folders=b.part.split(' / ')
 const keep=d.scene?folders.splice(0,2):[]
 if(op==='group')folders.unshift(label)
 else if(folders.length>1)folders.shift()
 b.part=[...keep,...folders].join(' / ');last.push(b.id)
 }
 continue
 }
 if(op==='construct'||op==='rebuild'&&d.recipes?.[cmd.instance]?.op==='construct'){
 if(d.slot!=null)throw Error('Open a street property or a new static asset')
 const key=op==='construct'?'b'+d.next:cmd.instance,old=d.recipes?.[key]
 const master=old?.master??cmd.master
 if(master&&!masterOf(master))throw Error('The master “'+master+'” is not in the library')
 const recipe={op:'construct',instance:key,p:cmd.p??old?.p??[0,0,0],turn:cmd.turn??old?.turn??0,owner:cmd.owner??old?.owner,...(old?.prefix?{prefix:old.prefix,part:old.part}:{})}
 if(master){
 // A linked copy keeps its hand edits when its own settings change.
 const allowed=ownKeys(masterOf(master).spec);for(const k in cmd.own??{})if(!allowed.includes(k))throw Error('Only the master can change its '+k)
 Object.assign(recipe,{master,own:{...old?.own,...cmd.own},rev:masterOf(master).revision})
 if(old){const edits=handEdits(old,d.blocks.filter(b=>b.instance===key));if(edits)recipe.edits=edits}
 recipe.spec=specOf(recipe)
 }else recipe.spec=normal(cmd.spec??old?.spec)
 if(!vector(recipe.p)||![0,1,2,3].includes(recipe.turn))throw Error('Check the position and quarter turn')
 // A flat wall can be swapped for a detailed facade of the same size.
 if(op==='construct'&&where){if(!rows.length)throw Error('Select the wall to replace');const gone=new Set(rows);d.blocks=d.blocks.filter(b=>!gone.has(b))}
 const built=pieces(recipe)
 if(old)d.blocks=d.blocks.filter(b=>b.instance!==key)
 if(d.blocks.length+built.length>limit)throw Error('Project block limit')
 for(const b of built)put(toProject(recipe,b))
 d.recipes??={};d.recipes[key]=recipe
 continue
 }
 if(op==='link'||op==='unlink'){
 const r=d.recipes?.[cmd.instance]
 if(r?.op!=='construct')throw Error('Select something made in the Make tab')
 if(op==='link'){if(!masterOf(cmd.master))throw Error('That master is not in the library');Object.assign(r,{master:cmd.master,own:{},rev:masterOf(cmd.master).revision})}
 else{r.spec=specOf(r);for(const k of ['master','own','edits','rev'])delete r[k]}
 continue
 }
 if(op==='component'||op==='rebuild'){
 const key=op==='component'?'c'+d.next:cmd.instance
 const old=d.recipes?.[key]
 if(op==='rebuild'&&!old)throw Error('Select a generated component')
 const spec={...old,...cmd,op:'component',instance:key}
 const list=makeComponent(spec)
 if(old)d.blocks=d.blocks.filter(b=>b.instance!==key)
 if(spec.preset)finish(list,spec)
 for(const item of list)put({...item,instance:key})
 d.recipes??={};d.recipes[key]=spec
 continue
 }
 if(op==='sculpt'){for(const b of sculpt(cmd))block(b.p,b.s);continue}
 if(op==='finish'){if(!rows.length)throw Error('Select a component');finish(rows,cmd);last=rows.map(b=>b.id);continue}
 if(op==='optimise'||op==='bevel'||op==='repair'){
 if(!rows.length)throw Error('Selection is empty')
 if(op==='repair'){
 const seen=new Set(),bad=new Set()
 for(const b of rows){
 if(!b.id.startsWith('u'))continue
 const k=JSON.stringify([b.p,b.s,b.mat,b.color,b.part,b.owner,b.key,b.instance,b.zone,b.coat,b.n,b.tag,b.c,b.rake,b.taper,b.floor,b.finish,b.surface,b.skin])
 if(seen.has(k))bad.add(b);else seen.add(k)
 }
 d.blocks=d.blocks.filter(b=>!bad.has(b));last=rows.filter(b=>!bad.has(b)).map(b=>b.id);continue
 }
 if(op==='bevel'&&rows.some(b=>b.id.startsWith('r')&&(b.owner??d.owner)<63100||b.id.startsWith('f')))throw Error('Bevel custom details before inserting them into a structural owner')
 const prev=new Set(rows)
 d.blocks=d.blocks.filter(b=>!prev.has(b))
 if(op==='optimise'){
 const next=optimise(rows);d.blocks.push(...next);last=next.map(b=>b.id)
 }else for(const b of rows)for(const item of bevel(b,cmd.radius,n))put(item)
 continue
 }
 if(op==='add')block(p,s)
 else if(op==='insert')for(const b of cmd.blocks)put({owner:cmd.owner,zone:cmd.zone,rake:b.rake,floor:b.floor,level:b.level,lamp:b.lamp,excavate:b.excavate,finish:b.finish,...(b.skin?{skin:b.skin}:{}),shell:b.shell,surface:b.surface,wear:b.wear,seed:b.seed,...(b.post?{post:true}:{}),...(b.bent&&d.sails?{bent:b.bent}:{}),...(b.tags&&d.sails?{tags:b.tags}:{}),...(b.item?{item:b.item+'/i'+entry}:{}),...(b.door?{door:{...b.door,id:b.door.id+'/i'+entry}}:{}),p:add(b.p,by||[0,0,0]),s:b.s,mat:b.mat,color:b.color,part:cmd.part?cmd.part+'/'+b.part:b.part,taper:b.taper})
 else if(op==='line'||op==='array')for(let i=0;i<n;i++)block(add(p,mul(by,i)),s)
 else if(op==='shell')for(let i of axes)for(let sign of [-1,1]){
 const a=p.slice(),size=s.slice();size[i]=cmd.t;a[i]+=sign*(s[i]-cmd.t)/2;for(let k=0;k<i;k++)size[k]-=2*cmd.t
 block(a,size)}
 else if(op==='loft'){
 const pts=cmd.sections
 for(let j=1;j<pts.length;j++){
 const a=pts[j-1],b=pts[j],step=(b[0]-a[0])/n
 for(let k=0;k<n;k++){const t=(k+.5)/n
 block(add(p,[a[0]+step*(k+.5),a[1]*(1-t)+b[1]*t,0]),[step,a[2]*(1-t)+b[2]*t,a[3]*(1-t)+b[3]*t])}
 }}
 else if(op==='cylinder')for(let k=0;k<n;k++){let t=2*(k+.5)/n-1;block(add(p,[0,t*s[1]/2,0]),[s[0]*Math.sqrt(1-t*t),s[1]/n,s[2]])}
 else if(op==='path'){
 if(!(cmd.step>=.005))throw Error('Invalid path interval')
 for(let j=1;j<cmd.points.length;j++){let a=cmd.points[j-1],v=sub(cmd.points[j],a),count=Math.ceil(Math.hypot(...v)/cmd.step)
 for(let k=0;k<count;k++)block(add(a,mul(v,k/count)),s)}
 }
 else if(op==='place'){d.origin=p;continue}
 else{
 if(!rows.length)throw Error('Selection is empty')
 if(d.recipes&&['move','scale'].includes(op)){
 const chosen=new Set(rows),counts=new Map(),centre=cmd.pivot||bounds(rows).c
 for(let b of d.blocks)if(b.instance)counts.set(b.instance,(counts.get(b.instance)||0)+(chosen.has(b)?0:1))
 for(const [key,spec] of Object.entries(d.recipes))if(counts.get(key)===0){
 if(op==='move')spec.p=add(spec.p,by)
 else if(spec.op==='construct')delete d.recipes[key] // Freely stretched, so its settings no longer describe it.
 else{spec.p=xyz(i=>centre[i]+(spec.p[i]-centre[i])*by[i]);spec.s=xyz(i=>spec.s[i]*by[i])}
 }
 }
 const pivot=cmd.pivot||bounds(rows).c
 if(['delete','cut','divide'].includes(op)){const set=new Set(rows);d.blocks=d.blocks.filter(b=>!set.has(b))}
 const copies=d.next
 const again=new Map() // copies of a whole item keep its settings, and its link to a master
 if(op==='copy'){const chosen=new Set(rows),part=new Set(d.blocks.filter(b=>b.instance&&!chosen.has(b)).map(b=>b.instance));for(const key of new Set(rows.map(b=>b.instance)))if(d.recipes?.[key]?.op==='construct'&&!part.has(key))for(let k=1;k<=n;k++){const id='b'+copies+'.'+k+'.'+key;again.set(key+'|'+k,id);d.recipes[id]={...structuredClone(d.recipes[key]),instance:id,p:add(d.recipes[key].p,mul(by,k))}}}
 if(op==='rotate'&&d.recipes){const chosen=new Set(rows),part=new Set(d.blocks.filter(b=>b.instance&&!chosen.has(b)).map(b=>b.instance));for(const [key,r] of Object.entries(d.recipes))if(r.op==='construct'&&!part.has(key)&&rows.some(b=>b.instance===key)){const [x,y,z]=sub(r.p,pivot);r.p=add(pivot,[z,y,-x]);r.turn=(r.turn+1)%4}}
 for(const b of rows){
 if(op==='delete')continue
 if(op==='copy'){for(let k=1;k<=n;k++){const id=again.get(b.instance+'|'+k),name=v=>id?id+v.slice(b.instance.length):v+'/'+copies+'.'+k;put({...b,p:add(b.p,mul(by,k)),key:0,instance:id,assembly:undefined,...(b.item?{item:name(b.item)}:{}),...(b.door?{door:{...b.door,id:name(b.door.id)}}:{})})}continue}
 if(op==='mirror'){let v=put({...b,p:b.p.slice(),key:0,instance:undefined,assembly:undefined,...(b.item?{item:b.item+'/'+copies}:{}),...(b.door?{door:{...mirrorDoor(b.door,axis),id:b.door.id+'/'+copies}}:{})});v.p[axis]=2*pivot[axis]-v.p[axis];continue}
 if(op==='divide'){for(let i=0;i<n;i++){let v=put({...b,p:b.p.slice(),s:b.s.slice()});v.s[axis]/=n;v.p[axis]+=(i+.5-n/2)*v.s[axis];keepHinge(v,b)}continue}
 if(op==='cut'){
 let {lo,hi}=bounds([b]),h=bounds([{p,s}])
 if(axes.some(i=>h.lo[i]>=hi[i]||h.hi[i]<=lo[i])){d.blocks.push(b);continue}
 function slab(a,z){if(axes.every(i=>z[i]-a[i]>.0001))keepHinge(put({...b,taper:0,p:mul(add(a,z),.5),s:sub(z,a)}),b)}
 for(let i of axes){
 if(lo[i]<h.lo[i]){let x=hi.slice();x[i]=h.lo[i];slab(lo,x);lo[i]=x[i]}
 if(hi[i]>h.hi[i]){let x=lo.slice();x[i]=h.hi[i];slab(x,hi);hi[i]=x[i]}}
 continue}
 if(op==='move')b.p=add(b.p,by)
 else if(op==='scale'){b.s=xyz(i=>b.s[i]*by[i]);b.p=xyz(i=>pivot[i]+(b.p[i]-pivot[i])*by[i]);if(b.door)b.door={...b.door,h:[b.door.h[0]*by[0],b.door.h[1]*by[2]]}}
 else if(op==='rotate'){const t=turnBlock({...b,p:sub(b.p,pivot)});Object.assign(b,t,{p:add(pivot,t.p)})}
 else if(op==='surface')applySurface(b,cmd)
 else if(op==='skin'){
 if(!Number.isInteger(cmd.skin)||!skins[cmd.skin])throw Error('Invalid built-in finish')
 if(cmd.skin&&![0,6,7].includes(b.mat))throw Error('Built-in finishes need concrete, wood or prop blocks')
 if(cmd.skin){b.skin=cmd.skin;delete b.surface;delete b.finish}else bare(b)
 }
 else if(op==='set'){if(cmd.mat!==undefined){delete b.finish;delete b.surface;bare(b)}for(let k of ['p','s','part','mat','color','floor','zone','shell'])if(cmd[k]!==undefined)b[k]=cmd[k]}
 else throw Error('Unknown operation '+op)
 last.push(b.id)
 }
 }
 }
 return {doc:check(d),ids:last}
}
export function audit(d){
 check(d)
 const b=bounds(d.blocks),seen=new Set(),duplicate=[],thin=[],islands=[],links=[],parent=d.blocks.map((_,i)=>i),root=i=>{while(parent[i]!==i)i=parent[i]=parent[parent[i]];return i}
 const rows=d.blocks.map((v,i)=>{const k=[...v.p,...v.s].map(x=>x.toFixed(4)).join();if(seen.has(k))duplicate.push(v.id);seen.add(k);if(Math.min(...v.s)<.005)thin.push(v.id);return {...bounds([v]),i}})
 rows.sort((a,b)=>a.lo[0]-b.lo[0])
 let overlap=0,contacts=0
 for(let i=0;i<rows.length;i++){let a=rows[i];for(let j=i+1;j<rows.length&&rows[j].lo[0]<a.hi[0]+.015;j++){
 let z=rows[j],m=Math.min(...xyz(k=>Math.min(a.hi[k],z.hi[k])-Math.max(a.lo[k],z.lo[k])))
 if(m>=-.015){parent[root(a.i)]=root(z.i);contacts++;if(m>.01)overlap++}
 }}
 const ground=new Set(rows.filter(a=>a.lo[1]<=.015).map(a=>root(a.i)))
 for(let a of rows)if(!ground.has(root(a.i)))islands.push(d.blocks[a.i].id)
 return {blocks:rows.length,dimensions:b.s,duplicate,thin,islands,contacts,overlap,bytes:44*rows.length}
}
for(const i of [21,22,23,24]){materials[i]='Finish '+i;palette[i]='#c6ad94'}
