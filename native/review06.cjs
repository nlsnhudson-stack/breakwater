// Native review 06. Same manifest, aggregation and trace files as the timing audit.
const fs=require('fs'),assert=require('assert/strict')
const dir='../../outputs/NativeLondon06/'
const {stats,run,late}=JSON.parse(fs.readFileSync(dir+'results.json'))
const {entries,rows,sum}=JSON.parse(fs.readFileSync(dir+'checks.json'))
const names={v6Five:'Five buildings',v6Warm:'Five · repeat',v6Split:'Five · split',v6Impact:'Atlas 90 · estate',v6SkySplit:'Midair · split',v6One:'One building',v6Three:'Three buildings',v6Breach:'Street cuts',v6Tour:'City tour',v6TourWarm:'Tour · repeat',v6Extreme:'Eight · sustained'}
for(let tag of ['Split','Impact','One','Three','Extreme','SkySplit','Breach'])names['v6Repeat'+tag]=names['v6'+tag]+' · repeat'
const labels=Object.keys(names),list=labels.map(l=>run.find(x=>x.label===l))
const stat=(l,s='first320')=>stats.find(x=>x.label===l&&x.section===s)
const n=(v,k=1)=>Number(v).toFixed(k)
const read=name=>fs.readFileSync(dir+name,'utf8').replace(/\r/g,'')
const log=name=>read('traces/'+name+'.log')
const link=(url,txt)=>'<a href="'+url+'">'+txt+'</a>'
const table=(head,data)=>'<div class="scroll"><table><thead><tr>'+head.map(h=>'<th>'+h+'</th>').join('')+'</tr></thead><tbody>'+data.map(r=>'<tr>'+r.map(t=>'<td>'+t+'</td>').join('')+'</tr>').join('')+'</tbody></table></div>'
const grid=items=>'<div class="grid">'+items.map(([name,txt])=>'<figure><a href="frames/'+name+'.png"><img alt="'+txt+'" loading="lazy" src="frames/'+name+'.png"></a><figcaption>'+txt+'</figcaption></figure>').join('')+'</div>'
const cases=[['Estate walk','v6Five','estate',144,'ref6Five'],['City flight','v6Tour','flyby',120,'ref6Tour'],['Aircraft contact','v6Impact','collision320',100],['Five releases','v6Five','first320',90,'ref6Five'],['Eight · sustained','v6Extreme','sustained',60],['Eight · including aftermath','v6Extreme','stress20s',60],['Five · split','v6Split','first320',60,'v5Split'],['Midair · split','v6SkySplit','collision320',60]]
const goals=cases.map(([label,tag,phase,target,prior])=>{
 const x=stat(tag,phase)
 return [label,target,prior?n(stat(prior,phase).fps):'—','<strong class="'+(x.fps>=target?'pass':'miss')+'">'+n(x.fps)+'</strong>',n(x.low),n(x.p95,2),n(x.p99,2),n(x.worst,2),n(x.cpu,2),n(x.gpu,2),x.moving.toLocaleString('en-GB')]
})
const active=(l)=>l.includes('Tour')?'flyby':l.endsWith('Extreme')?'sustained':l.endsWith('Impact')||l.endsWith('SkySplit')?'collision320':'first320'
const tests=list.map(r=>{
 const l=r.label,x=stat(l,'all'),s=stat(l,active(l)),t=stat(l,'contactFrame')||stat(l,'trigger')
 return [link('traces/'+l+'.csv',names[l]),n(s.fps),n(s.low),n(x.fps),n(x.low),n(x.worst,2),n(r.firstFrame_ms,2),t?n(t.worst,2):'—',n(s.join,2),r.peakWorkers,n(r.avgProcessPercent),n(r.peakWorkingMiB,0),l.includes('Tour')?'25 s route':r.quiet_s>=10?n(r.quiet_s,2)+' s':'TIMEOUT',link('traces/'+l+'.log',r.hash)]
})
const noDrain=list.filter(r=>!r.label.includes('Tour')&&(r.quiet_s<10||r.endMotion||r.structural||r.headers))
const files=fs.readdirSync(dir+'frames').filter(x=>x.endsWith('.png')).sort()
const sets=[
 ['Wing contact',[...Array.from({length:18},(_,i)=>40+i),61,66,85,145].map(i=>'joint'+String(i).padStart(3,'0'))],
 ['Wing · wide',[...Array.from({length:18},(_,i)=>40+i),61,66,85,145].map(i=>'edge'+String(i).padStart(3,'0'))],
 ['Flyover',Array.from({length:10},(_,i)=>'horizon0'+i)],
 ['City and aircraft',['turn','overhead','airframe','pilot06','promenade','street06','shops06','cedar','sunset06','rain06']]
]
const edge=(file)=>Object.fromEntries(log(file).split('\n').filter(s=>s.startsWith('EDGE ')).map(s=>{
 let [_,t,...items]=s.split(' ')
 return [t,Object.fromEntries(items.map(x=>x.split('=')))]
}))
const old=edge('ref6Edge'),now=edge('v6Scrape')
const frameSet=sets.map(([label,files])=>[label,files.map(name=>{
 for(const folder of ['frames','before'])assert(fs.existsSync(dir+folder+'/'+name+'.png'),name)
 let m=name.match(/^(joint|edge)(\d+)/)
 let title=name[0].toUpperCase()+name.slice(1)
 if(m){let t=+m[2],b=old[t],a=now[t];title='Tick '+t+'   ·   Remaining span   '+b.reach+' m  →  '+a.reach+' m   ·   World edits   '+b.edits+'  →  '+a.edits}
 if(name.startsWith('horizon'))title='338 m altitude   ·   Northbound sample '+(Number(name.slice(-2))+1)+' of 10'
 return [name,title]
})])
const fall=Array.from(log('v6Verify').matchAll(/FULL FALL id=(\d+) original=([\d.]+) settled=([\d.]+) drop=([\d.]+)/g),m=>[m[1],m[2],m[3],m[4]])
const wing=log('v6Wing').match(/WING ESTATE member=0 .*?first=(\d+) split=(\d+).*?patches=(\d+).*?span=([\d.]+).*?bend=([\d.]+).*?travel=([\d.]+)/)
const vis=log('v6Visibility').match(/VIS06 OK checks=(\d+) views=(\d+) peak_static=(\d+).*?missing=(\d+)/)
const drop=log('v6Wing').match(/WING dislodged .*?drop=([\d.]+)/)[1]
const release=read('candidate-sha256.txt').trim()
const series={}
for(const label of labels){
 const raw=read('traces/'+label+'.csv').trim().split('\n').slice(1).map(x=>x.split(','))
 let t=[]
 for(let i=0;i<raw.length;i+=8){
  const r=raw.slice(i,i+8),x=r.reduce((prev,a)=>+prev[2]>+a[2]?prev:a)
  t.push([+n(+x[9],3),+n(+x[2],2),+n(+x[3],2),+n(+x[4],2),+x[12],+x[34]+ +x[35],+x[10],+x[13]])
 }
 series[label]=t
}
const csv=(name,data)=>fs.writeFileSync(dir+name,data.map(a=>a.join(',')).join('\n')+'\n')
csv('wing.csv',[['release','tick','reach_m','starboard_strikes','tip_state','tip_x','tip_y','tip_z','world_edits','aircraft_vx','yaw_rate','digest'],...[['0.5',old],['0.6',now]].flatMap(([version,table])=>Object.entries(table).map(([i,x])=>[version,i,x.reach,x.strikes,x.tip,x.tipXYZ,x.edits,x.vx,x.rate,x.digest]))])
const opening=(tag)=>stat(tag,'first320')
const stall=(tag,section)=>late.find(x=>x.run===tag&&x.tick>720)
const previews=JSON.parse(read('preview/index.json'))
const template=fs.readFileSync('review06.html','utf8')
const fill={
goals:table(['Scenario','Goal','0.5 FPS','0.6 FPS','1% low','p95','p99','Worst','CPU','GPU','Moving'],goals),
timings:table(['Run','Action FPS','1% low','Full FPS','1% low','Worst','First','Trigger frame','Join','Threads','CPU %','MiB','Quiet','Log'],tests),
settled:table(['Building','Initial height · m','Settled · m','Drop · m'],fall),
checks:table(['Test','Assertions or captures'],entries.map(([label,desc,count])=>[link('traces/v6'+label+'.log',desc),count])),
previews:JSON.stringify(previews),pairs:JSON.stringify(frameSet),series:JSON.stringify(series),runoptions:labels.map(l=>'<option value="'+l+'">'+names[l]+'</option>').join(''),
impactStall:n(stall('v6Impact').ms),impactDraw:n(stall('v6Impact').submit_ms),impactStep:n(stall('v6Impact').sim_ms,3),impactAgain:n(stat('v6RepeatImpact','collision320').worst),extremeStall:n(stall('v6Extreme').ms),extremeSim:n(stall('v6Extreme').sim_ms),extremeAgain:n(stat('v6RepeatExtreme','stress20s').worst),extremeSteps:stall('v6Extreme').steps,checksCount:sum,suites:entries.length,hash:release,frames:files.length,
sequence:wing[1]+'–'+wing[2],cuts:wing[3],span:n(wing[4],2),bend:n(wing[5],2),travel:n(wing[6],2),drop:n(drop,2),views:vis[2],missing:vis[4],vis:vis[1],
quiet:noDrain.length?('Ten seconds of rest were not recorded for '+noDrain.map(r=>names[r.label]+' ('+r.quiet_s+' s quiet, '+r.endMotion+' moving)').join(', ')+'.'):'Every destruction run ended with ten seconds of quiet and empty structural and header queues.',
open:n(opening('v6Five').fps),prior:n(opening('ref6Five').fps),low:n(opening('v6Five').low),priorlow:n(opening('ref6Five').low),
repeat:n(opening('v6Warm').fps),wake:log('v6Five').match(/RUBBLE retarget .*affected=(\d+)/)[1],
panel:grid([['span065','The wing enters the flat with the brickwork and glass.'],['span300','The tip is still in the room five seconds into the run.'],['skin300','The exposed rib structure at the break.'],['wall300','Outside, the opening remains in the wall.']]),
gallery:grid([['airframe','Atlas 90 over the Thames.'],['pilot06','The flight deck on City flyby.'],['shops06','Carnaby Street in daylight.'],['rain06','Wet pavement at night.'],['sunset06','Evening light across Westminster.'],['cedar','Inside Cedar House.']]),
recovery:grid([['recover-menu','Both players have their own recovery actions.'],['recover-confirm','R opens the same confirmation as Reset city.']]),
buildings:grid([['before','Five buildings before the release.'],['fall','The falling floors and façade sections.'],['after','Debris at rest after the full release.'],['remnant','A separate partial failure leaves the supported side standing.']]),
more:files.map(f=>link('frames/'+f,f.slice(0,-4))).join('  ')
}
fs.writeFileSync(dir+'Review.html',template.replace(/\{\{(\w+)\}\}/g,(_,k)=>{assert(k in fill,k);return fill[k]}).replace(/(src|poster)="(frames\/[a-z0-9-]+\.png)"/gi,(_,attr,key)=>attr+'="'+previews[key]+'"'))
console.log('Review',files.length,'captures,',frameSet.reduce((s,x)=>s+x[1].length,0),'paired views,',sum,'checks')
