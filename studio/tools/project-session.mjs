import fs from 'node:fs'
import path from 'node:path'
import {load,places,takeIn} from './faults.mjs'

const clip=(s,n)=>s.length>n?s.slice(0,n-1)+'…':s
export function pending(text,g){
 const blocks=[]
 let title=''
 for(const part of text.split(/\r?\n\r?\n/)){
  if(part.startsWith('## '))title=part.slice(3)
  const tags=part.match(/^<!-- topics: (.+?) -->\r?\n/)
  if(tags&&!tags[1].split(' ').includes(g.id))continue
  if(part.startsWith('#')||!part.trim())continue
  // Untagged additions stay visible until somebody routes them.
  blocks.push({title,body:part.slice(tags?.[0].length||0).trim()})
 }
 return blocks
}
export function openFaults(all,g,blocks){
 const words=new Set([g.id,...g.aliases])
 const ids=new Set(blocks.flatMap(b=>b.body.match(/\bF\d+\b/g)||[]))
 return all.filter(f=>f.state!=='solved'&&f.state!=='closed'&&(ids.has(f.id)||
  (f.words[0]||f.doing||'').toLowerCase().split(/[^a-z0-9_-]+/).some(w=>words.has(w))))
}

export function failures(text){
 const bad=text.split(/\r?\n/).filter(l=>{
  const signal=l.replace(/\b(?:fail(?:ed|ures?)?|errors?)\s*[:=]?\s*0\b|\b0 (?:failed|errors?|failures?)\b/gi,'')
  return /\b(?:FAIL(?:ED|URES?)?|ERRORS?|FATAL|AssertionError)\b|^\s*(?:not ok\b|✖)/i.test(signal)
 })
 return [...new Set(bad.map(l=>clip(l.trim(),180)))]
}
export function reportLogs(dir,names){
 const logs=names.length?names.map(n=>{
  if(!/^[\w-]+(?:\.log)?$/.test(n))throw Error('Supply log names from native/work/logs')
  return n.endsWith('.log')?n:n+'.log'
 }):fs.existsSync(dir)?fs.readdirSync(dir).filter(n=>n.endsWith('.log')):[]
 const results=[]
 for(const file of logs){
  const f=path.join(dir,file),bad=failures(fs.readFileSync(f,'utf8'))
  if(bad.length)results.push({file,bad,time:fs.statSync(f).mtime})
 }
 console.log(logs.length+' saved logs, '+results.length+' with failure markers. Check dates before relying on them.')
 for(const r of results.sort((a,b)=>b.time-a.time).slice(0,6))
  console.log(r.time.toISOString().slice(0,16)+'Z '+r.file+' ('+r.bad.length+') '+r.bad.slice(0,2).join(' | '))
}

// Per agent and topic, local to this checkout. A preview never imports or advances.
export function delta(dir,key,git,advance){
 const file=path.join(dir,key),head=git('rev-parse','HEAD').trim()
 const old=fs.existsSync(file)?fs.readFileSync(file,'utf8').trim():''
 let message='First visit at '+head.slice(0,8)
 if(old===head)message='No new commits since '+head.slice(0,8)
 else if(/^[a-f0-9]{40,64}$/.test(old)){
  try{
   const range=old+'..HEAD'
   const count=git('rev-list','--count',range).trim()
   const summaries=git('log','-3','--format=%h %s',range).trim().split('\n').map(s=>clip(s,96))
   message=count+' commits since '+old.slice(0,8)+'\n'+summaries.join('\n')
  }catch{message='Previous revision unavailable. Current '+head.slice(0,8)}
 }
 if(advance){
  fs.mkdirSync(dir,{recursive:true})
  fs.writeFileSync(file,head+'\n')
 }
 return message
}
export async function start({studio,git,g,blocks,args}){
 const preview=args.includes('--preview'),by=args.includes('--by')?args[args.indexOf('--by')+1]:'local'
 if(!['Codex','Claude','local'].includes(by))throw Error('Use --by Codex or --by Claude')
 const where=places(studio)
 const fresh=preview?[]:await takeIn(where)
 const status=git('status','-sb').trim().split('\n')
 console.log(status.slice(0,8).join('\n'))
 if(status.length>8)console.log('More changes. Run git status before editing.')
 const open=load(where.list).filter(f=>f.state==='open')
 const hits=openFaults(open,g,blocks)
 console.log(open.length+' open, '+hits.length+' possible matches'+(fresh.length?' | imported '+fresh.map(f=>f.id).join(' '):''))
 for(const f of hits.slice(0,6))console.log(f.id+' '+(f.by||'free')+' '+clip(f.words[0]||f.doing||'see report',76))
 if(hits.length>6)console.log('More matches: '+hits.slice(6).map(f=>f.id).join(' '))
 for(const b of blocks.slice(0,4))console.log('Pending '+clip(b.body,105))
 if(blocks.length>4)console.log('More pending: '+(blocks.length-4))
 console.log(delta(path.join(studio,'native/work/project-sessions'),by+'-'+g.id,git,!preview))
}
