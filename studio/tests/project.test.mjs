import test from 'node:test'
import assert from 'node:assert/strict'
import {execFileSync} from 'node:child_process'
import {fileURLToPath} from 'node:url'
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
