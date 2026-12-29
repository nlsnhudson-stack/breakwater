// In studio, keep each fresh "node tools/engine.mjs speed" log under
// native/work/logs as <label>1.log through <label>3.log, then run
// node tools/tower-compare.mjs <reference label> <candidate label>
import { readFileSync } from 'node:fs'
import { strict as assert } from 'node:assert'
const [before,after]=process.argv.slice(2)
assert(before && after && before!==after,'Supply distinct reference and candidate labels')
const median=values=>values.sort((a,b)=>a-b)[1]
let scene
function test(label,n){
 assert(/^[\w-]+$/.test(label))
 const name=label+n+'.log', log=readFileSync(new URL('../native/work/logs/'+name,import.meta.url),'utf8')
 const key=['ADAPTER ','MAP READY '].map(k=>log.split(/\r?\n/).find(s=>s.startsWith(k)))
 assert(key.every(Boolean) && log.includes('FPS DONE') && log.includes('EXIT complete'),name)
 scene??=key
 assert.deepEqual(key,scene,'Different map, adapter or window')
 const seconds=[...log.matchAll(/^FPS crash (\d+) fps (\d+) /gm)]
 assert(seconds.length===30 && seconds.every((s,i)=>+s[1]===i && +s[2]>0),name)
 const ms=seconds.reduce((sum,s)=>sum+1000/s[2],0)/30
 const low=Math.min(...seconds.map(s=>+s[2]))
 const tail=Number(log.match(/^PACE crash .*?p95_ms=(\d+)/m)?.[1])
 assert(tail>0,name)
 console.log(name,(1000/ms).toFixed(1),'FPS, low',low,'FPS, p95',tail,'ms')
 return {ms,low,tail}
}
function compare(label){
 const runs=[1,2,3].map(n=>test(label,n))
 const get=k=>median(runs.map(r=>r[k]))
 const ms=get('ms'), low=get('low'), tail=get('tail')
 console.log(label,'median',ms.toFixed(2),'ms,',(1000/ms).toFixed(1),'FPS, low',low,'FPS, p95',tail,'ms')
 return {ms,low,tail}
}
const a=compare(before), b=compare(after)
if(b.ms>Math.min(12.5,a.ms)||b.low<Math.max(52,a.low)||b.tail>a.tail){
 console.error('Hold release. Check the slowest second, frame times and collapse workload.')
 process.exitCode=1
}
