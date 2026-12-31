// Read-only project lookup. Resolve paths relative to Studio even from another cwd.
import fs from 'node:fs'
import path from 'node:path'
import {fileURLToPath} from 'node:url'
import {execFileSync} from 'node:child_process'
import {load} from './faults.mjs'

const here=fileURLToPath(import.meta.url), studio=path.resolve(path.dirname(here),'..')
const read=f=>fs.readFileSync(path.resolve(studio,f),'utf8')
const git=(...args)=>execFileSync('git',args,{cwd:studio,encoding:'utf8',maxBuffer:16e6})
const unique=a=>[...new Set(a)]
const lines=s=>s.split(/\r?\n/).filter(Boolean)
const paths=s=>s.split('\0').filter(Boolean)
const files=()=>unique(paths(git('ls-files','-z','--cached','--others','--exclude-standard')))
  .filter(f=>fs.existsSync(path.resolve(studio,f)))
const short=s=>s.length>120?s.slice(0,117)+'...':s

export function guides(){
 return fs.readdirSync(path.resolve(studio,'../docs')).filter(f=>f.endsWith('.md')).map(f=>{
  const text=read('../docs/'+f), id=f.slice(0,-3)
  const field=name=>{
   const value=text.match(new RegExp('^- '+name+': (.+)$','m'))?.[1].trim()
   if(!value)throw Error(id+' missing '+name)
   return value==='-'?[]:value.split(/\s+/)
  }
  return {id,body:text.split('\n- Start:')[0].trim(),start:field('Start'),match:field('Match'),
   aliases:field('Find'),related:field('Related'),engine:field('Engine'),tests:field('Tests')}
 })
}

// Find definitions rather than calls. Keep line numbers even for packed, one-line sources.
export function definitions(file,source=read(file)){
 const js=/\.[cm]?js$/.test(file)
 const pattern=js
  ? /(?:\bfunction\s+|\b(?:let|var|const)\s+)(\w+)\s*(?=\(|=\s*(?:async\s*)?(?:function\b|(?:\([^;{}]*\)|\w+)\s*=>))/g
  : /(?:^|[;{}])\s*(?!(?:return|else|if|while|for|switch|case|delete|new)\b)(?:[\w:<>]+[ \t*&]+)+(\w+)\s*\([^;{}]*\)\s*(?:const\s*)?(?:noexcept\s*)?(?=\{|$)/g
 const out=[], rows=source.split(/\r?\n/)
 let block=false
 for(let i=0;i<rows.length;i++){
  let row=rows[i]
  if(block){if(!row.includes('*/'))continue;row=row.slice(row.indexOf('*/')+2);block=false}
  row=row.replace(/\/\*.*?\*\//g,'').replace(/\/\/.*$/,'')
  if(row.includes('/*')){block=true;row=row.split('/*')[0]}
  if(!js && row.includes('(') && row.trimEnd().endsWith(',')){
   for(let j=i+1;j<rows.length&&j<=i+8&&row.trimEnd().endsWith(',');j++)row+=' '+rows[j].trim()
  }
  for(const m of row.matchAll(pattern)){
   if(!js&&!row.slice(m.index+m[0].length).startsWith('{')&&!rows[i+1]?.trimStart().startsWith('{'))continue
   out.push({file,name:m[1],line:i+1})
  }
 }
 return out
}
const sourceFile=f=>/\.(inc|cpp|h|hpp|mjs|cjs|js)$/.test(f)
function anchor(ref){
 const [file,name]=ref.split(':')
 if(!fs.existsSync(path.resolve(studio,file)))throw Error('Missing '+file)
 if(!name)return file
 const def=definitions(file).find(d=>d.name===name)
 if(!def)throw Error('Missing '+ref)
 return file+':'+def.line+' '+name
}

export function routes(file,all){
 const base=path.posix.basename(file).replace(/(?:\.test)?\.[^.]+$/,'')
 return all.filter(g=>file==='../docs/'+g.id+'.md'||g.start.some(s=>s.split(':')[0]===file)||
  (file.startsWith('tests/')&&g.tests.includes(base))||
  g.match.some(p=>path.posix.matchesGlob(p.includes('/')||p.includes('.')?file:base,p)))
}
export function commands(groups,extra=[]){
 const checks=unique(groups.flatMap(g=>g.engine)),tests=unique([...groups.flatMap(g=>g.tests),...extra])
 const normal=checks.filter(c=>c!=='menu')
 return [normal.length&&'node tools/engine.mjs check '+normal.join(' '),
  checks.includes('menu')&&'node tools/engine.mjs check menu --wide=3840 --high=2160',
  tests.length&&'node --test '+tests.map(t=>'tests/'+t+'.test.mjs').join(' ')].filter(Boolean)
}
function verify(all){
 const index=read('../PROJECT-INDEX.md')
 const checks=engineCheckNames()
 const aliases=new Set()
 for(const g of all){
  if(!index.includes('](docs/'+g.id+'.md)'))throw Error('Missing directory link for '+g.id)
  for(const key of new Set([g.id,...g.aliases])){
   if(aliases.has(key))throw Error('Ambiguous topic '+key)
   aliases.add(key)
  }
  for(const ref of g.start)anchor(ref)
  for(const r of g.related)if(!all.some(x=>x.id===r))throw Error('Missing related guide '+r)
  for(const c of g.engine)if(!checks.has(c))throw Error('Unknown check '+c)
  for(const t of g.tests)anchor('tests/'+t+'.test.mjs')
 }
 const sources=paths(git('ls-files','-z')).filter(sourceFile)
 const missing=sources.filter(f=>!routes(f,all).length)
 if(missing.length)throw Error('Add guide routes for '+missing.join(', '))
 console.log(all.length+' guides checked including entry points, links, test names and '+sources.length+' tracked source files.')
}
function engineCheckNames(){
 return new Set(['controller',...Array.from(read('native/breakwater.cpp').matchAll(/opt\("--map-([a-z-]+)"\)/g),m=>m[1])])
}
function changes(ref){
 const changed=paths(git('diff','--no-renames','--relative','--name-only','-z',ref,'--','.'))
 return unique([...changed,...paths(git('ls-files','-z','--others','--exclude-standard'))])
}
function suggest(all,input){
 const selected=new Set(),unknown=[],tests=[]
 for(const file of input){
  const hits=routes(file,all)
  hits.forEach(g=>selected.add(g))
  if(/^tests\/.*\.test\.mjs$/.test(file)&&fs.existsSync(path.resolve(studio,file)))tests.push(file.slice(6,-9))
  else if(!hits.length)unknown.push(file)
 }
 console.log(input.length+' paths. Suggested topics: '+([...selected].map(g=>g.id).join(', ')||'none'))
 if(input.some(f=>f.startsWith('native/')&&sourceFile(f)))console.log('node tools/engine.mjs syntax')
 if(input.some(f=>/^native\/(common\.h|win\.h|breakwater\.cpp|build\.ps1)$/.test(f)))
  console.log('Shared engine files changed. Review affected systems and select runtime checks with node tools/engine.mjs list.')
 for(const cmd of commands([...selected],tests))console.log(cmd)
 if(unknown.length)console.log('Review manually ('+unknown.length+'): '+unknown.slice(0,10).join(' '))
}
function history(g){
 const refs=g?g.start.map(r=>r.split(':')[0]):['.']
 console.log(git('log','-4','--format=%h %s','--',...refs).trim().split('\n').map(short).join('\n'))
}
function show(g){
 console.log(g.body+'\n\n'+g.start.map(anchor).join(' | '))
 console.log('Related: '+g.related.join(', '))
 const terms=new Set([g.id,...g.aliases,...g.start.map(s=>path.parse(s.split(':')[0]).name.toLowerCase())])
 const relevant=s=>s.toLowerCase().split(/[^a-z0-9_-]+/).some(w=>terms.has(w))
 const faults=load(path.resolve(studio,'faults')).filter(f=>f.state!=='solved'&&relevant(f.words.join(' ')))
 if(faults.length)console.log('Possible open faults: '+faults.map(f=>f.id).join(' '))
 for(const part of read('UNFINISHED.md').split(/^## /m).slice(1)){
  if(relevant(part))console.log('UNFINISHED.md → '+lines(part)[0])
 }
 console.log(commands([g]).join('\n'))
}
function main([cmd='list',...args]){
 const all=guides()
 const topic=q=>all.find(g=>g.id===q||g.aliases.includes(q))
 if(cmd==='list'){
  console.log('node tools/project.mjs <topic> | find <name> [file] | checks [paths...] | history [topic] | resume | verify')
  for(const g of all)console.log(g.id+'  '+lines(g.body)[0].slice(2))
 }else if(cmd==='verify')verify(all)
 else if(cmd==='find'){
  const [q,filter='']=args.map(x=>x.toLowerCase())
  if(!q)throw Error('Supply a function name or filename')
  const found=[]
  for(const f of files().filter(sourceFile)){
   if(!f.toLowerCase().includes(filter))continue
   if(f.toLowerCase().includes(q))found.push([2,f])
   const source=read(f)
   if(!source.toLowerCase().includes(q))continue
   for(const d of definitions(f,source)){
    const n=d.name.toLowerCase()
    if(n.includes(q))found.push([n===q?0:n.startsWith(q)?1:3,f+':'+d.line+' '+d.name])
   }
  }
  if(!found.length)throw Error('No indexed match. Try rg -n for references or unusual syntax.')
  found.sort((a,b)=>a[0]-b[0]).slice(0,16).forEach(([,s])=>console.log(s))
  if(found.length>16)console.log(found.length+' matches. Add a file filter.')
 }else if(cmd==='checks'){
  const input=args[0]==='--since'?changes(git('rev-parse','--verify','--end-of-options',(args[1]||'')+'^{commit}').trim()):
   args.length?args.map(f=>f.replaceAll('\\','/').replace(/^\.\//,'')):changes('HEAD')
  suggest(all,input)
 }else if(cmd==='resume'){
  console.log(git('status','-sb','--untracked-files=normal').trim().split('\n').slice(0,12).join('\n'))
  history()
  console.log(lines(read('UNFINISHED.md')).filter(l=>l.startsWith('## ')).join('\n'))
  suggest(all,changes('HEAD'))
 }else if(cmd==='history'&&!args.length)history()
 else{
  const g=topic((cmd==='history'?args[0]:cmd).toLowerCase())
  if(!g)throw Error('Unknown topic. Run node tools/project.mjs list')
  if(cmd==='history')history(g)
  else show(g)
 }
}
if(process.argv[1]&&path.resolve(process.argv[1])===here){
 try{main(process.argv.slice(2))}catch(e){console.error(e.message);process.exitCode=1}
}
