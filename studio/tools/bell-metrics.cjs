// Stage intervals include rendering, the previous-frame fence and SwapBuffers.
// gpu_ms is GL_TIME_ELAPSED. CPU submit is wall time on the submitting thread,
// including simulation, draw collection and driver calls (parallel workers may
// also be active). process_cores includes all game threads via GetProcessTimes.
const fs=require('node:fs'),path=require('node:path')
const base=path.join(__dirname,'..','native','traces')
const labels=process.argv.slice(2)
function values(line){
 return Object.fromEntries([...line.matchAll(/(\w+)=([^ ]+)/g)].map(([,k,v])=>[k,Number.isFinite(+v)?+v:v]))
}
function read(label){
 if(!/^[-a-zA-Z0-9]+$/.test(label))throw Error('label')
 const prefix=path.join(base,label)
 let [header,...rows]=fs.readFileSync(prefix+'.csv','utf8').trim().split(/\r?\n/)
 let columns=header.split(',')
 let log=fs.readFileSync(prefix+'.log','utf8').trim().split(/\r?\n/)
 if(!log.includes('EXIT complete'))throw Error('incomplete benchmark '+label)
 const logical=Number(log.find(l=>l.startsWith('Logical processors ')).split(' ')[2].split('.')[0])
 const stages=log.filter(l=>l.startsWith('BELL PERF')).map(values)
 const cfg=values(log.find(l=>l.startsWith('BELL READY')))
 const trace=rows.map(r=>Object.fromEntries(r.split(',').map((s,i)=>[columns[i],i?+s:s])))
 for(const stage of stages){
  let cache=values(log.find(l=>l.startsWith('BELL CACHE stage='+stage.stage+' ')))
  const indirect=log.find(l=>l.startsWith('BELL INDIRECT stage='+stage.stage+' '))
  if(indirect)cache.indirect=values(indirect)
  let timed=trace.filter(r=>r.stage===stage.stage)
  if(timed.length!==stage.frames||timed.some(r=>!Number.isFinite(r.interval_ms)||r.gpu_ms<=0))throw Error('timer samples')
  const samples=timed.map(r=>r.interval_ms).sort((a,b)=>a-b)
  const p=q=>+samples[Math.min(samples.length-1,Math.floor(samples.length*q))].toFixed(3)
  const avg=key=>+(timed.reduce((sum,r)=>sum+r[key],0)/timed.length).toFixed(3)
  const max=key=>Math.max(...timed.map(r=>r[key]))
  const active=timed.filter(r=>r.moving>0)
  const avgFps=list=>list.length?+(1000*list.length/list.reduce((s,r)=>s+r.interval_ms,0)).toFixed(2):null
  if(Math.abs(avgFps(timed)-stage.fps)>.1)throw Error('FPS mismatch')
  Object.assign(stage,{median_ms:p(.5),p95_ms:p(.95),p99_ms:p(.99),worst_ms:p(1),
    active_fps:avgFps(active),first_two_seconds_fps:avgFps(timed.filter(r=>r.wall_s<=2)),
    max_rows:max('render_rows'),max_members:max('members'),peak_backlog:max('backlog_ticks'),
    avg_sim_ms:avg('simulation_ms'),avg_visibility_ms:avg('visibility_ms'),
    process_cpu_pct:+(stage.process_cores*100/logical).toFixed(1),cache})
  console.log(label,stage.stage,stage.fps,'fps p95',stage.p95_ms,'cpu',stage.cpu_submit_ms,'gpu',stage.gpu_ms,'MiB',stage.peakMiB,'active',stage.active_fps,'first2',stage.first_two_seconds_fps,'max rows',stage.max_rows,'peak moving',stage.peakMoving,'uploadKiB',cache.uploadedKB)
 }
 return {label,logical,adapter:log.find(l=>l.startsWith('ADAPTER')),cfg,stages}
}
const results=labels.map(read)
if(results.length)fs.writeFileSync(path.join(base,labels[0]+'-summary.json'),JSON.stringify(results,null,2)+'\n')

