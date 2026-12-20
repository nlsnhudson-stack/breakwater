const fs=require('fs')
const parse=p=>{let[h,...s]=fs.readFileSync(p,'utf8').trim().split(/\r?\n/);const keys=h.split(',');return s.map(l=>Object.fromEntries(l.split(',').map((v,i)=>[keys[i],i===0&&keys[0]==='stage'?v:+v])))}
const round=x=>+x.toFixed(3),counts=[]
for(const a of process.argv.slice(2)){
 const r=parse('traces/'+a+'.csv'),m=parse('traces/'+a+'-memory.csv')
 function slice(name,f){
  const x=r.filter(f),n=x.length;if(!n)return
  const sum=(key,data=x)=>data.reduce((p,r)=>p+r[key],0),mean=k=>round(sum(k)/n),peak=(k,data=x)=>Math.max(...data.map(e=>e[k]))
  const times=x.map(e=>e.interval_ms).sort((a,b)=>a-b),p=q=>times[Math.ceil(n*q)-1],tail=times.slice(-Math.ceil(.01*n))
  const state={run:a,stage:name,frames:n,wall_s:round(sum('interval_ms')/1000),sim_s:round(sum('steps')/60),fps:round(1000*n/sum('interval_ms')),one:round(1000*tail.length/tail.reduce((a,b)=>a+b,0)),p95:p(.95),p99:p(.99),worst:times.at(-1),late:times.filter(e=>e>16.667).length,over33:times.filter(e=>e>33).length,cpu:mean('cpu_ms'),gpu:mean('gpu_ms'),simulation:mean('simulation_ms'),visibility:mean('visibility_ms'),submit:mean('submission_ms'),wait:mean('wait_ms'),maxTrigger:peak('trigger_ms'),peakWorkers:peak('parallel_peak'),activeBodies:peak('moving'),endBodies:x.at(-1).moving,members:peak('members'),instances:mean('render_rows'),cars:mean('vehicles'),people:mean('people'),contacts:sum('contacts'),bursts:sum('bursts'),backlog:peak('backlog_ticks'),live_shards_upper:peak('live_shards_upper')||0,glass:peak('panes')||0,grass_roots:peak('grass_roots')||0,lights:peak('local_lights')||0,maxVisibleFlakes:peak('frustum_shards')||0,peakGrassBlades:peak('grass_blades')||0,peakLeafClusters:peak('leaf_clusters')||0,peakRAM_MiB:round(peak('working_set',m)/1048576),private_MiB:round(peak('private_bytes',m)/1048576)}
  counts.push(state)
  console.log(a,name,n,...'fps one p95 worst cpu gpu simulation visibility submit instances activeBodies endBodies'.split(' ').map(k=>state[k]))
 }
 for(const label of [...new Set(r.map(e=>e.stage))])slice(label,e=>e.stage===label)
 slice('primary',e=>e.stage==='damage'&&e.tick<1040)
 slice('first320',e=>e.tick>=721&&e.tick<1041)
 slice('heavy',e=>e.moving>5000)
 slice('busy_tick',e=>e.moving>5000&&e.steps>0)
 slice('post',e=>e.tick>=721)
 slice('active',e=>e.tick>=721&&e.moving>0)
 slice('all',()=>true)
}
if(counts.length)fs.writeFileSync('traces/summary.csv',[Object.keys(counts[0]).join(','),...counts.map(s=>Object.values(s).join(',')),''].join('\n'))
