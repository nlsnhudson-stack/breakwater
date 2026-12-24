import {project,check,add,sub,bounds} from './model.mjs'
export function scene(name,documents){
 const d=project(name)
 d.scene=[];d.origin=[0,0,0]
 let extra=63252
 for(let item of documents){
 check(item)
 if(item.slot!=null||item.scene)throw Error('Select individual street or static assets')
 const owner=item.owner??extra++
 if(d.scene.includes(owner))throw Error('Two revisions target the same owner. Keep one revision.')
 d.scene.push(owner)
 if(item.plot!==undefined){(d.plots??=[]).push(item.plot);if(d.plots.length!==new Set(d.plots).size)throw Error('Two new buildings use the same plot')}
 if(item.tour){d.tours??={};d.tours[owner]=item.tour}
 const prefix=owner+' / '+item.name+' / '
 for(const [key,r] of Object.entries(item.recipes||{})){
 const instance=owner+'-'+key
 d.recipes??={};d.recipes[instance]={...r,instance,owner,p:add(item.origin,r.p),part:prefix+(r.part||r.shape||'Building'),...(r.op==='construct'?{prefix:prefix+(r.prefix??'')}:{})}
 }
 d.blocks.push(...item.blocks.map(b=>({...b,p:add(item.origin,b.p),instance:b.instance?owner+'-'+b.instance:undefined,...(b.item?{item:owner+'-'+b.item}:{}),...(b.door?{door:{...b.door,id:owner+'-'+b.door.id}}:{}),id:b.id.startsWith('r')?b.id:'u'+d.next++,part:owner+' / '+item.name+' / '+b.part,owner})))
 }
 if(!d.blocks.length)throw Error('No scenery selected')
 return check(d)
}
export function single(d,owner){
 if(!d.scene?.includes(owner))throw Error('Missing scene asset')
 const blocks=d.blocks.filter(b=>b.owner===owner),box=bounds(blocks)
 const plot=owner>=63034&&owner<63100?owner-34:undefined
 const out=project('Asset '+owner)
 out.origin=[box.c[0],box.lo[1],box.c[2]];out.next=d.next
 if(owner<63252)out.owner=owner
 if(plot!==undefined&&d.plots?.includes(plot))out.plot=plot
 if(d.tours?.[owner])out.tour=d.tours[owner]
 for(const [key,r] of Object.entries(d.recipes||{}))if(r.owner===owner){
 out.recipes??={};out.recipes[key]={...r,owner:undefined,p:sub(r.p,out.origin),...(r.op==='construct'?{part:undefined,prefix:undefined}:{part:r.part?.split(' / ').slice(2).join(' / ')||r.shape})}
 }
 out.blocks=blocks.map(b=>({...b,p:sub(b.p,out.origin),part:b.part.split(' / ').slice(2).join(' / ')||b.part}))
 return check(out)
}
