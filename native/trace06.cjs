const fs=require('fs'),assert=require('assert/strict'),path=require('path')
const out='../../outputs/NativeLondon06/',raw=out+'traces/',prior='../../outputs/NativeLondon04/traces/'
const labels=['v6Five','v6Warm','v6Split','v6Impact','v6SkySplit','v6One','v6Three','v6Breach','v6Tour','v6TourWarm','v6Extreme',...['Split','Impact','One','Three','Extreme','SkySplit','Breach'].map(k=>'v6Repeat'+k),'ref6Five','ref6Tour','v5Five','v5Warm','v5Split','v5Impact','v5SkySplit','v5One','v5Three','v5Breach']
function parse(file){
 let [h,...lines]=fs.readFileSync(file,'utf8').trim().split(/\r?\n/),keys=h.split(',')
 return lines.map(row=>{let cols=row.split(',');assert.equal(keys.length,cols.length);let obj={};keys.forEach((k,i)=>obj[k]=k==='stage'?cols[i]:+cols[i]);return obj})
}
let stats=[],late=[],run=[]
function csv(file,arr){
 const keys=Object.keys(arr[0])
 fs.writeFileSync(out+file+'.csv',[keys.join(','),...arr.map(o=>keys.map(k=>o[k]??'').join(','))].join('\n')+'\n')
}
const round=v=>v==null?'':Number(v.toFixed(3))
for(const label of labels){
 const dir=raw
 const log=fs.readFileSync(dir+label+'.log','utf8')
 const frames=parse(dir+label+'.csv'),samples=parse(dir+label+'-memory.csv')
 const m=log.match(/load_ms ([\d.]+)/),q=log.match(/quiet_ticks=(\d+)/)
 const sizes=log.match(/PIXELS viewport=(\d+)x(\d+) colour=(\d+)x(\d+) depth=(\d+)x(\d+)/)
 assert.equal(+sizes[3],label.endsWith('Split')?1920:3840);assert.equal(+sizes[4],2160)
 const last=frames.at(-1)
 const sum=(r,k)=>r.reduce((s,t)=>s+t[k],0)
 const max=(r,k)=>r[0][k]===undefined?'':Math.max(...r.map(t=>t[k]))
 let cores=(samples.at(-1).cpu_ms-samples[0].cpu_ms)/(samples.at(-1).unix_ms-samples[0].unix_ms)
 run.push({label,ready_ms:+m[1],firstFrame_ms:frames[0].interval_ms,frames:frames.length,wall_s:last.wall_s,sim_s:round(last.tick/60),quiet_s:round(q[1]/60),endMotion:last.moving,structural:last.structural_jobs,headers:last.header_jobs,maxBacklog:max(frames,'backlog_ticks'),peakWorkingMiB:round(max(samples,'working_set')/1048576),peakPrivateMiB:round(max(samples,'private_bytes')/1048576),avgLogicalProcessors:round(cores),avgProcessPercent:round(cores*100/16),peakWorkers:max(frames,'parallel_peak'),peakProcessPercent:round(Math.max(...samples.slice(1).map((s,i)=>100*(s.cpu_ms-samples[i].cpu_ms)/(16*Math.max(1,s.unix_ms-samples[i].unix_ms))))),meanTickWorkers:round(sum(frames,'parallel_peak')/frames.length),endBacklog:last.backlog_ticks,hash:log.match(/hash=([\da-f]+) overflow=0/i)[1]})
 for(const x of frames)if(x.interval_ms>16.667)late.push({run:label,frame:x.frame,stage:x.stage,tick:x.tick,ms:x.interval_ms,cpu_ms:x.cpu_ms,gpu_ms:x.gpu_ms,sim_ms:x.simulation_ms,cull_ms:x.visibility_ms,submit_ms:x.submission_ms,wait_ms:x.wait_ms,moving:x.moving,steps:x.steps,trigger_ms:x.trigger_ms})
 function describe(section,predicate){
  let r=frames.filter(predicate)
  if(!r.length)return
  let n=r.length,elapsed=sum(r,'interval_ms')
  let ms=r.map(x=>x.interval_ms).sort((a,b)=>a-b)
  let low=ms.slice(-Math.ceil(.01*n))
  const mean=k=>round(sum(r,k)/n)
  stats.push({label,section,frames:n,wall_s:round(elapsed/1000),sim_s:round(sum(r,'steps')/60),fps:round(1000*n/elapsed),low:round(1000*low.length/low.reduce((a,b)=>a+b,0)),p95:ms[Math.ceil(n*.95)-1],p99:ms[Math.ceil(n*.99)-1],worst:ms.at(-1),over16:ms.filter(x=>x>16.667).length,over33:ms.filter(x=>x>33).length,cpu:mean('cpu_ms'),gpu:mean('gpu_ms'),sim:mean('simulation_ms'),join:r[0].join_ms==null?'':mean('join_ms'),batches:r[0].job_groups==null?'':mean('job_groups'),vis:mean('visibility_ms'),submit:mean('submission_ms'),trigger:max(r,'trigger_ms'),moving:max(r,'moving'),owners:max(r,'moving_owners'),jobs:max(r,'structural_jobs'),headers:max(r,'header_jobs'),sleeping:max(r,'sleeping'),members:max(r,'members'),contacts:sum(r,'contacts'),threadPeak:max(r,'parallel_peak'),lastMoving:r.at(-1).moving,traffic:max(r,'vehicles'),people:max(r,'people'),viewFlakes:max(r,'frustum_shards'),totalFlakes:max(r,'live_shards_upper')})
 }
 if(!label.includes('Tour')){
 const touch=log.match(/TOUCH tick=(\d+) frame=(\d+)/)
 if(touch){
  describe('contactFrame',x=>x.frame===+touch[2])
  describe('collision320',x=>x.tick>=+touch[1]&&x.tick<+touch[1]+320)
 }
 describe('trigger',x=>x.tick>=721&&x.tick-x.steps<=720)
 describe('sustained',x=>x.tick>=721&&x.tick<=1621)
 if(label.endsWith('Extreme'))describe('stress20s',x=>x.tick>=721&&x.tick<=1920)
 describe('airFall',x=>x.tick>=721&&x.tick<1421)
 
 describe('first282',x=>x.tick>=721&&x.tick<1003)
 describe('first320',x=>x.tick>=721&&x.tick<1041)
 describe('heavy',x=>x.moving>5000)
 describe('physicsFrames',x=>x.moving>5000&&x.steps>0)
 describe('active',x=>x.tick>720&&x.moving>0)
 describe('post',x=>x.tick>720)
 }
 describe('all',()=>true)
 for(let s of new Set(frames.map(x=>x.stage)))describe(s,x=>x.stage===s)
}
late.sort((a,b)=>b.ms-a.ms);csv('late',late);csv('runs',run);csv('summary',stats)
fs.writeFileSync(out+'results.json',JSON.stringify({run,stats,late},null,1))
console.table(stats.filter(v=>v.section==='first320').map(({label,fps,low,p95,p99,worst,moving,owners,cpu,gpu,over33})=>({label,fps,low,p95,p99,worst,moving,owners,cpu,gpu,over33})))

