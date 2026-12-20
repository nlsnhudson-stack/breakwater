const fs=require('fs'),path=require('path'),assert=require('assert/strict'),{execFileSync}=require('child_process')
const dir=path.resolve('../../outputs/NativeLondonReview')
const projects=['fiveA','fiveB','fiveC','one','three','streetPlay','steps','sync','plusA','plusB','plusOne','plusThree','plusPlay','plusSplit','plusSteps','plusC','plusSync'].filter(n=>fs.existsSync('traces/'+n+'.csv'))
const read=(name)=>fs.readFileSync('traces/'+name,'utf8')
const write=(name,d)=>fs.writeFileSync(dir+'/'+name,d)
function csv(name){
 let [head,...rows]=read(name+'.csv').trim().split(/\r?\n/),cols=head.split(',')
 return rows.map(x=>Object.fromEntries(x.split(',').map((v,i)=>[cols[i],Number.isFinite(+v)?+v:v])))
}
execFileSync(process.execPath,['stats.cjs',...projects])
const results=csv('summary')
const get=(run,stage)=>results.find(r=>r.run===run&&r.stage===stage)
const use=(name)=>fs.copyFileSync('traces/'+name,dir+'/traces/'+name)
let log=['run,load_ms,wall_s,sim_s,trigger_ms,quiet_ticks,peak_moving,sleeping_end,members_end,hash,unique_stepping_frames,frames']
const stalls=['run,'+read('plusA.csv').split('\n')[0]]
for(const n of projects){
 for(let ext of ['.csv','-memory.csv','.log'])use(n+ext)
 const raw=csv(n),profile=read(n+'.log'),last=raw.at(-1),r=get(n,'all')
 assert.equal(last.moving,0);assert.equal(r.backlog,0)
 assert(profile.includes('END quiet_ticks=600')&&profile.includes('overflow=0'))
 const m=profile.match(/hash=([0-9a-f]{8}) overflow/)[1]
 const source={plusA:'fiveA',plusB:'fiveB',plusC:'fiveC',plusOne:'one',plusThree:'three',plusPlay:'streetPlay',plusSteps:'steps',plusSplit:'fiveA',plusSync:'sync'}[n]
 if(source)assert(read(source+'.log').includes('hash='+m+' overflow'))
 const load=profile.match(/load_ms (\S+)/)[1]
 log.push([n,load,r.wall_s,r.sim_s,r.maxTrigger,600,r.activeBodies,last.sleeping,last.members,m,raw.filter(f=>f.steps).length,r.frames].join(','))
 for(let l of read(n+'.csv').trim().split(/\r?\n/).slice(1))if(+l.split(',')[2]>16.667)stalls.push(n+','+l)
}
write('runs.csv',log.join('\n')+'\n');write('long-frames.csv',stalls.join('\n')+'\n');write('summary.csv',read('summary.csv'))
for(const f of ['plusVerify.log','plusRestore.log','plusShots.log','film.log','baseShots.log','plus-hardware.csv','fiveC-hardware.csv','source-audit.txt','source-audit.csv','cleanup.txt','details.log','cleared-caches.csv','verify.log','restore.log','Parity.md'])if(fs.existsSync('traces/'+f))use(f)
fs.copyFileSync('map-evidence.json',dir+'/map-evidence.json')
const metrics=(group,phase)=>{
 const cells=group.map(n=>get(n,phase));const add=k=>cells.reduce((a,b)=>a+b[k],0)
 const frames=add('frames'),mean=k=>cells.reduce((a,b)=>a+b[k]*b.frames,0)/frames
 return [frames/add('wall_s'),mean('cars'),mean('people'),mean('instances'),mean('cpu'),mean('gpu')]
}
let compare=['stage,baseline_fps,detailed_fps,change_pct,base_vehicles,vehicles,base_people,people,base_draw_rows,draw_rows,base_cpu_ms,cpu_ms,base_gpu_ms,gpu_ms']
for(const phase of ['estate','westminster','aerial','first320','heavy','settled','all']){
 const a=metrics(['fiveA','fiveB','fiveC'],phase),b=metrics(projects.includes('plusC')?['plusA','plusB','plusC']:['plusA','plusB'],phase)
 compare.push([phase,...[a[0],b[0],100*(b[0]/a[0]-1),...a.slice(1).flatMap((e,i)=>[e,b[i+1]])].map(v=>v.toFixed(2))].join(','))
}
console.log(compare.join('\n'));write('cost.csv',compare.join('\n')+'\n')
let hw=['run,wall_end_estimate,game_cpu_pct,logical_busy,busiest_thread_pct,game_gpu_3d_pct,vram_mib,process_ram_mib']
for(const n of ['plusA','plusB','fiveC']){
 const mem=csv(n+'-memory'),load=Number(read(n+'.log').match(/load_ms (\S+)/)[1]),end=mem.at(-1).unix_ms
 const origin=mem[0].unix_ms-200+load
 for(const r of csv(n==='fiveC'?'fiveC-hardware':'plus-hardware')){
  if(r.unix_ms<origin||r.unix_ms>end)continue
  hw.push([n,...[(r.unix_ms-origin)/1000,r.game_cpu,r.logical_busy,r.thread,r.game_gpu_3d,r.game_gpu_mib,r.game_ram_mib].map(v=>v.toFixed(2))].join(','))
 }
}
write('utilisation.csv',hw.join('\n')+'\n')

