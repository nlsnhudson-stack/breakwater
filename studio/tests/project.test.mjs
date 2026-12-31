import test from 'node:test'
import assert from 'node:assert/strict'
import {execFileSync} from 'node:child_process'
import {fileURLToPath} from 'node:url'
import fs from 'node:fs'
import path from 'node:path'
import {lookup} from '../tools/project-code.mjs'
import {pending,failures,openFaults,delta} from '../tools/project-session.mjs'
import {commands,definitions,guides,routes} from '../tools/project.mjs'

const cwd=fileURLToPath(new URL('../',import.meta.url))
const run=(...args)=>execFileSync(process.execPath,['tools/project.mjs',...args],{cwd,encoding:'utf8'})
const all=guides()

test('guide links, functions and test commands resolve against this checkout',()=>{
 assert.match(run('verify'),/guides checked.*tracked source files/)
 assert.match(run('destruction'),/native\/sections\.inc:\d+ majorCollapse/)
 assert.match(run('find','inputSample06'),/^native\/game\.inc:\d+ inputSample06/)
})
test('definition lookup follows edits and ignores calls, prototypes and comments',()=>{
 const source='// void old(){}\nstatic void old();\nstatic void hit(int n,\n bool b){old();}\n/* void hidden(){} */'
 assert.deepEqual(definitions('a.inc',source),[{file:'a.inc',name:'hit',line:3}])
 assert.equal(definitions('a.inc','\n'+source.replace('hit','changed'))[0].line,4)
 assert.deepEqual(definitions('a.mjs','export function go(){}\nconst next = x => go(x)'),[
  {file:'a.mjs',name:'go',line:1},{file:'a.mjs',name:'next',line:2}])
})
test('shared native headers require review beyond topic checks',()=>{
 assert.match(run('checks','native/common.h'),/engine.mjs syntax[\s\S]*Shared engine files/)
})
test('select checks across systems, deduplicate and preserve menu resolution',()=>{
 const topics=['native/sections.inc','native/game.inc','native/sections.inc'].flatMap(f=>routes(f,all))
 const result=commands(topics)
 assert.equal(result.filter(s=>s.includes('blast')).length,1)
 assert.equal(result.join(' ').match(/\bblast\b/g).length,1)
 assert.ok(result.includes('node tools/engine.mjs check menu --wide=3840 --high=2160'))
 assert.match(result.at(-1),/tests\/towers.test.mjs/)
 assert.match(run('checks','native\\flight_contact.inc','unknown.xyz'),/aircraft[\s\S]*Review manually.*unknown.xyz/)
})
test('developer commands stay usable on a fresh chat',()=>{
 assert.match(run('resume'),/paths. Suggested topics/)
 assert.match(run('history','destruction'),/^[a-f0-9]+ /)
 assert.match(run('checks','--since','HEAD'),/Suggested topics/)
})

test('direct callers exclude comments, strings and definitions, retaining packed functions',()=>{
 const code='void a(){ target(); /* target(); } */ }\nvoid target(){ if(ok){log("} target()");} }void b(){X::target();}'
 const query=mode=>lookup(['tiny.inc'],()=>code,mode,'target')
 assert.equal(query('function'),'tiny.inc:2 target\nvoid target(){ if(ok){log("} target()");} }')
 assert.equal(query('callers').split('\n').length,3)
 assert.match(query('callers'),/a → 1[\s\S]*b → 2/)
 assert.match(lookup(['foo.mjs'],()=> 'boot(); function boot(){}','callers','boot'),/module or callback/)
})
test('lookup bounds output and handles ambiguous names',()=>{
 const source='function run(){'+ ' '.repeat(6000)+'}'
 assert.match(lookup(['a.mjs'],()=>source,'function','run'),/--full/)
 assert.ok(lookup(['a.mjs'],()=>source,'function','run','',true).endsWith(source))
 assert.match(lookup(['a.mjs','b.mjs'],()=>source,'function','run'),/Multiple definitions/)
})
test('handover routing leaves untagged work visible and solved reports out',()=>{
 const g={id:'aircraft',aliases:['plane']}
 const result=pending('## One\n\n<!-- topics: aircraft maps -->\nF101. Pilot\n\n<!-- topics: people -->\nShift\n\nReview',g)
 assert.deepEqual(result.map(b=>b.body),['F101. Pilot','Review'])
 const faults=[{id:'F101',words:[]},{id:'F102',words:['plane'],state:'solved'},{id:'F103',words:['other','plane']}]
 assert.deepEqual(openFaults(faults,g,result),[faults[0]])
})
test('failure reports suppress zero totals without hiding another error',()=>{
 assert.deepEqual(failures('PASS failed=0\n# fail 0\n0 errors\nERROR crash failed=0\nFAIL jam\nFAIL jam\nnot ok 2'),['ERROR crash failed=0','FAIL jam','not ok 2'])
})
test('preview and agent checkpoints are independent',t=>{
 const work=path.join(cwd,'native/work')
 fs.mkdirSync(work,{recursive:true})
 const dir=fs.mkdtempSync(path.join(work,'test-project-'))
 t.after(()=>fs.rmSync(dir,{recursive:true,force:true}))
 let head='a'.repeat(40)
 const git=cmd=>cmd==='rev-parse'?head:cmd==='log'?'abcdef changed':'1'
 const visit=(agent,advance=true)=>delta(dir,agent+'-studio',git,advance)
 assert.match(visit('Codex',false),/First visit/)
 assert.match(visit('Codex'),/First visit/)
 assert.match(visit('Claude'),/First visit/)
 head='b'.repeat(40)
 assert.match(visit('Codex'),/abcdef changed/)
 assert.match(visit('Codex'),/No new commits/)
 assert.match(visit('Claude'),/abcdef changed/)
})
test('every available engine check is mapped and agents get a compact start',()=>{
 const checks=execFileSync(process.execPath,['tools/engine.mjs','list'],{cwd,encoding:'utf8'}).trim().split(/\s+/)
 assert.deepEqual(checks.filter(n=>!all.some(g=>g.engine.includes(n)||g.also.includes(n))),[])
 for(const agent of ['Claude','Codex']){
  const text=run('start','workflow','--by',agent,'--preview')
  assert.match(text,/possible matches/)
  assert.match(text,/tools\/project-session.mjs/)
 }
})
