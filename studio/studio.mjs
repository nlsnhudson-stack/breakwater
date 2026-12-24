import {newShip} from './ship.mjs'
import {scene,single} from './scenes.mjs'
import fs from 'node:fs'
import path from 'node:path'
import {fileURLToPath} from 'node:url'
import {execFileSync} from 'node:child_process'
process.chdir(path.dirname(fileURLToPath(import.meta.url)))
const {openProject,saveMaster,usedBy,plots,buildOn,freshen,loadBell,catalog,save,run,slug,compile,exportAsset}=await import('./store.mjs')
const {openFleet,fleet,packFleet,buildFleet}=await import('./fleet.mjs')
const {project,transact,find,bounds,audit,check}=await import('./model.mjs')
const {kit,kits}=await import('./kits.mjs')
const {construct,defaults,normal,buildingStyles,styles,rooms,objects,schemeNames}=await import('./construct.mjs')
const {masters}=await import('./masters.mjs')
const {relief,grade,shimmer}=await import('./relief.mjs')
const [cmd,ref='bell:63148',arg,dest]=process.argv.slice(2)
const print=v=>console.log(JSON.stringify(v,null,2))
const read=f=>JSON.parse(fs.readFileSync(f,'utf8').replace(/^\uFEFF/,''))
function load(ref){
 const [kind,n]=ref.split(':')
 if(kind==='bell')return loadBell(+n)
 if(kind==='fleet')return openFleet(+n)
 if(kind==='kit')return kit(+n)
 if(kind==='newship')return newShip(n)
 if(kind==='new')return project(n)
 return openProject('projects/'+slug(ref)+'.bwproject')
}
function describe(d){return {name:d.name,owner:d.owner,slot:d.slot,origin:d.origin,count:d.blocks.length,bounds:bounds(d.blocks),parts:Object.entries(Object.groupBy(d.blocks,b=>b.part)).map(([part,rows])=>({part,count:rows.length,bounds:bounds(rows)}))}}
if(cmd==='scene'){
 const plan=read(ref),docs=plan.sources.map(load)
 if(plan.context){const chosen=new Set(docs.map(d=>d.owner));for(const c of catalog)if(!chosen.has(c.owner))docs.push(loadBell(c.owner))}
 const d=scene(plan.name,docs);print({name:save(d),blocks:d.blocks.length,owners:d.scene.length})
}
else if(cmd==='extract'){print(save(single(load(ref),Number(arg))))}
else if(cmd==='styles')print({buildings:buildingStyles,facades:Object.keys(styles),rooms:Object.keys(rooms),objects:Object.fromEntries(Object.entries(objects).map(([k,o])=>[k,o.label])),colours:schemeNames,plots})
else if(cmd==='build'){
 const {name,...settings}=dest?read(dest):{},spec=normal({...defaults('Building',ref),...settings}),d=buildOn(+arg,spec,name)
 const made=construct(spec);print({file:save(d),blocks:d.blocks.length,depth:grade(relief(made.blocks))+'% of Bell Street',rooms:made.rooms})
}
else if(cmd==='masters')print(masters().map(m=>({name:m.name,revision:m.revision,kind:m.spec.style??m.spec.room??m.spec.object??m.spec.kind,edits:(m.edits?.made.length??0)+(m.edits?.gone.length??0),usedBy:usedBy(m.name)})))
else if(cmd==='list')print({catalog,fleet,kits,masters:masters().map(m=>m.name),projects:fs.readdirSync('projects')})
else if(cmd==='baseline')print(await run(null,ref,null,'baseline',Number(arg)||1600))
else if(cmd==='compare'){
 const a=load(ref),b=load(arg),ids=new Map(a.blocks.map(x=>[x.id,JSON.stringify(x)]))
 print({before:bounds(a.blocks),after:bounds(b.blocks),changed:b.blocks.filter(x=>ids.has(x.id)&&ids.get(x.id)!==JSON.stringify(x)).map(x=>x.id),added:b.blocks.filter(x=>!ids.has(x.id)).length,removed:a.blocks.length-find(a,{ids:b.blocks.map(x=>x.id)}).length})
}
else if(cmd==='vehicles')print(buildFleet())
else if(cmd==='verify'){
 const baseline=fs.readFileSync('assets/bell.bwpack')
 for(const c of catalog)if(!compile(loadBell(c.owner)).equals(baseline))throw Error('Source mismatch '+c.label)
 for(let m of fleet)if(!packFleet(openFleet(m.slot,true,true)).out.equals(fs.readFileSync(m.air?'native/run/planes.bin':'assets/'+m.file+'.dat'))||m.fine&&!packFleet(openFleet(m.slot,true)).out.equals(fs.readFileSync('assets/'+m.fine+'.dat')))throw Error('Source mismatch '+m.label)
 print({identical:{street:catalog.length,fleet:fleet.length}})
}
else if(cmd==='batch'){
 const task=read(ref),results=[]
 for(let entry of task){
 const d=transact(load(entry.source),entry.operations||[]).doc
 d.name=slug(entry.name);const f=save(d)
 let result={project:f,report:audit(d),runs:[]}
 for(let test of entry.tests||[])result.runs.push(await run(d,test.mode,test.camera,d.name,test.width))
 results.push(result);fs.writeFileSync('review/batch.json',JSON.stringify(results,null,2))
 }
 print(results)
}
else{
 const d=load(ref)
 switch(cmd){
 case 'show':print(describe(d));break
 case 'query':print(find(d,arg?read(arg):{}));break
 case 'relief':{const r=relief(d.blocks,arg||'Front');print({...r,ofBellStreet:grade(r)+'%',shimmer:shimmer(d.blocks).length});break}
 case 'audit':print(audit(d));break
 case 'edit':{const out=transact(d,read(arg)).doc;out.name=slug(dest||out.name);print({file:save(out),audit:audit(out)});break}
 case 'save':d.name=slug(arg||d.name);print(save(d));break
 case 'compile':print(exportAsset(d));break
 case 'test':print(await run(d,arg||'view',dest?read(dest):null,slug(d.name)));break
 case 'review':execFileSync(path.resolve('node_modules/electron/dist/electron.exe'),['.','--review','--project='+slug(ref)],{windowsHide:true});print(read('review/check.json'));break
 default:console.log('studio list | masters | styles | build <style> <plot> [settings.json] | relief <source> [side] | verify | show/query/audit/save/edit/compile/test/review <source> | batch <file> | compare <a> <b> | baseline <mode>')
 }
}
