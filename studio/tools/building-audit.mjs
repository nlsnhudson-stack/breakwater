// What is inside every kind of building on a map, a floor at a time: loose
// furniture, and who works, queues, sits or shops there (posts.mjs).
//   node tools/building-audit.mjs                 a line for each building
//   node tools/building-audit.mjs "City offices"  every floor of one, with names
//   node tools/building-audit.mjs --map="British map"
import fs from 'node:fs'
import path from 'node:path'
import {fileURLToPath,pathToFileURL} from 'node:url'
import '../store.mjs'
import {masterOf,pieces} from '../masters.mjs'
const studio=path.join(path.dirname(fileURLToPath(import.meta.url)),'..')
// Furniture by name, and posts by pose, for each floor.
export function floorsOf(master,own){
 const floors=new Map()
 for(const b of pieces({master,own})){
  const l=b.level??0,f=floors.get(l)??floors.set(l,{level:l,blocks:0,items:new Map(),people:{}}).get(l);f.blocks++
  if(b.item){const name=b.part.split(' / ').at(-1);(f.items.get(name)??f.items.set(name,new Set()).get(name)).add(b.item)}
  for(const w of b.who??[])f.people[w[0]]=(f.people[w[0]]??0)+1
 }
 return [...floors.values()].sort((a,b)=>a.level-b.level).map(f=>({...f,items:Object.fromEntries([...f.items].map(([k,v])=>[k,v.size]).sort((a,b)=>b[1]-a[1]))}))
}
// How many different floors a tall building has, going by what stands on them.
export const kindsOf=floors=>new Set(floors.filter(f=>f.level&&Object.keys(f.items).length).map(f=>Object.keys(f.items).sort().join())).size
if(process.argv[1]&&import.meta.url===pathToFileURL(process.argv[1]).href){
 const args=process.argv.slice(2),name=args.find(a=>!a.startsWith('--')),map=args.find(a=>a.startsWith('--map='))?.slice(6)??'British map'
 const m=JSON.parse(fs.readFileSync(path.join(studio,'maps',map+'.bwmap'),'utf8')),seen=new Map()
 for(const b of m.buildings){const s=seen.get(b.master)??seen.set(b.master,{n:0,own:b.own}).get(b.master);s.n++}
 const show=o=>Object.entries(o).map(([k,v])=>v+' '+k).join(', ')
 if(name){const floors=floorsOf(name,seen.get(name)?.own);for(const f of floors)console.log(`${f.level}  ${f.blocks} blocks | ${show(f.items)} | ${show(f.people)}`)}
 else for(const [k,{n,own}] of [...seen].sort((a,b)=>b[1].n-a[1].n)){
  const floors=floorsOf(k,own),folk=floors.reduce((a,f)=>{for(const [p,v] of Object.entries(f.people))a[p]=(a[p]??0)+v;return a},{})
  console.log(`${String(n).padStart(5)} ${k}: ${floors.length-1} floors, ${kindsOf(floors)} kinds | ${show(folk)||'NOBODY'}`)
 }
}
