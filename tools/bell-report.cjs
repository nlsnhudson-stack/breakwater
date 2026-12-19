// Rebuild the local Bell Street review from measured stages and captured frames.
const fs = require('node:fs'), path = require('node:path'), crypto = require('node:crypto')
const root=path.join(__dirname,'..'),src=path.join(root,'native','traces')
const dest=path.join(root,'screenshots'),out=path.join(dest,'measurements')
fs.mkdirSync(out,{recursive:true})
const get=p=>fs.readFileSync(path.join(src,p),'utf8')
const copy=p=>fs.copyFileSync(path.join(src,p),path.join(out,p))
const must=(test,item)=>{if(!test)throw Error('Missing or invalid '+item)}
const tests=['input','rooms','motors','shots','stream','heavy','collapse','film','sound','fire','impacts','plough','driving','rubble','arcade','crush','crash','car-settings','torque','fun'].map(m=>m+'-review')
const legacy=['deck06','persistence07','cabin07','wing06','mobility06','dense06','cinematic06','visibility06','fracture06','paving06'].map(n=>'check-'+n)
const files=JSON.parse(get('bell-4k-summary.json'))
const first=files[0]
const data=Object.fromEntries(files.map(f=>[f.label,f.stages[0]]))
const byName=Object.fromEntries(first.stages.map(s=>[s.stage,s]))
const {day,dusk,split,collapse}=byName
must(first.stages.length===13&&first.adapter.includes('3840 x 2160'),'4K stages')
const qlog=tests.map(id=>get(id+'.log')).join('\n')
for(const file of files){
 must(file.cfg.hash===first.cfg.hash&&file.cfg.particles==='HIGH','matching map and particle settings')
 for(const end of ['.log','.csv','-memory.csv'])copy(file.label+end)
}
copy('bell-4k-summary.json')
for(const id of [...legacy,...tests]){
 const file=id+'.log',log=get(file)
 must(log.includes('EXIT complete')&&!/^ERROR /m.test(log),file)
 if(tests.includes(id))must(log.includes('hash='+first.cfg.hash+' '),file+' field hash')
 copy(file)
}
const sha=crypto.createHash('sha256').update(fs.readFileSync(path.join(root,'native','run','Breakwater-London.exe'))).digest('hex')
const lines=(part)=>qlog.split(/\r?\n/).filter(x=>x.startsWith(part))
const captions={
 'door-hole':'Puncture through the door','three-wheels':'Front-left suspension dragging','core-fire':'Fire in the exposed engine',
 'bridge-slow':'Low-speed stop','bridge-fast':'Coupé roof sheared away','bridge-van':'Van against the brick beam',
 'brick-coupe':'Sports car at The Fox','brick-pickup':'Pickup at The Fox',
 'ride-front':'Front wheel climbing','ride-rear':'Rear wheel following','ride-clear':'Suspension settling',
 'impact-parked-3':'First contact with taxi','impact-parked-14':'Buckled panels and displaced cab',
 'impact-bench-3':'Bench and pavement fixtures','impact-bench-14':'Bench breaking at the shopfront','impact-shop-3':'Approaching the window','impact-shop-14':'Through the shopfront',
 'plough-lift':'Loose bricks rising','plough-bonnet':'Bricks crossing the bonnet','plough-dense':'Entering the deep pile',
 'car-settings-off':'Title screen · disabled','car-settings-on':'Pause menu · enabled',
 'fun-taxi-off':'Taxi · normal','fun-taxi-on':'Taxi · Fun Car Mode','fun-pub-off':'The Fox · normal','fun-pub-on':'The Fox · Fun Car Mode',
 'plough-stop':'Stopped by the pile','plough-reverse':'Backing free of the pile','plough-approach':'Approaching The Fox','plough-contact':'First debris at the kerb','plough-pub':'Buried at the pub',
 'wear-1':'Pickup · first impact','wear-4':'Pickup · fourth impact','wear-8':'Pickup · eighth impact',
 'fire-day':'Taxi fire · day','fire-dusk':'Taxi fire · dusk','fire-spread':'Spreading through a hedge',
 'fire-engine':'Engine bay','fire-moving':'Smoke in motion','fire-flash':'Severe fuel fire','fire-cooling':'Cooling wreck',
 'pub-bar':'The Fox · bar','pub':'The Fox · entrance','chippy':'Fish and chip shop','terrace':'Three-bedroom terrace',
 'homes-day':'Winterbourne Road · day','homes-dusk':'Winterbourne Road · dusk','junction':'Bell Street junction',
 'cab':'Bus driving position','row':'Three shopfronts · intact','row-fail':'Support failure','row-fall':'Frontage collapse',
 'row-dust':'Particle cloud','row-settled':'After eight seconds','airfield':'Boarding point','jet':'Vector 22',
 'jet-damage':'Cabin breach and engine fire','wing-flex':'Loaded turn','breakaway':'Taxi parts separating',
 'fall':'Falling masonry','market':'Tesco frontage','crumple':'Sports car · engine fire','semi':'Semi-detached',
 'spawn':'Street entrance','split':'Two players','shelter':'Bus stop','homes':'Homes','records':'Record shop',
 'intact':'Pub corner · intact','dust':'Dust clearing','settled':'Surviving pub walls','rubble':'Pavement debris',
 'houses':'Residential façades','roof-work':'Reroofing and scaffold','crossing-day':'Zebra crossing · day','crossing-dusk':'Zebra crossing · dusk'
}
const title=n=>captions[n]||n[0].toUpperCase()+n.slice(1).replaceAll('-',' ')
const printed=new Set()
function picture(n){
 const desc=title(n)
 must(fs.existsSync(path.join(dest,n+'.png')),n)
 printed.add(n)
 return '<figure><a href="'+n+'.png"><img width="1920" height="1080" loading="lazy" src="'+n+'.png" alt="'+desc+'"></a><figcaption>'+desc+'</figcaption></figure>'
}
function gallery(names){return '<div class="gallery">'+names.split(' ').map(picture).join('')+'</div>'}
function logLink(n){return '<a href="measurements/'+n+'.log">'+n.replace(/-review$|^check-/g,'')+'</a>'}
const fmt=n=>n.toLocaleString('en-GB'),fx=(n,d=1)=>n.toFixed(d)
const tableNames={day:'High street · day',dusk:'High street · sunset',split:'Two views',homes:'Residential walk',indoor:'The Fox · interior',car:'Sports car drive',jet:'Jet takeoff',collapse:'Three shopfronts',fire:'Engine fire at sunset',plough:'Driving into the pub rubble',crash:'85 mph through the pub corner',reverse:'Reversing out of the pub rubble',fun:'85 mph with Fun Car Mode'}
const frameRows=first.stages.map(s=>'<tr><th>'+tableNames[s.stage]+'</th><td><strong>'+fx(s.fps)+'</strong></td><td>'+fx(s.p95_ms,2)+'</td><td>'+fx(s.p99_ms,2)+'</td><td>'+fx(s.cpu_submit_ms,2)+'</td><td>'+fx(s.process_cpu_pct)+'%</td><td>'+fx(s.gpu_ms,2)+'</td><td>'+fx(s.peakMiB,0)+'</td><td>'+fmt(s.frames)+'</td></tr>').join('')
const trialNames={'bell-walk':'Default walk','bell-upload':'Full instance upload','bell-direct':'Direct draw','bell-loose':'Merging disabled','bell-dust':'Default collapse','bell-noise':'Recalculate dust noise'}
const ab=Object.entries(trialNames).map(([id,label])=>{
 const s=data[id]
 return '<tr><th><a href="measurements/'+id+'.log">'+label+'</a></th><td>'+fx(s.fps)+'</td><td>'+fx(s.p95_ms,2)+'</td><td>'+fx(s.cpu_submit_ms,2)+'</td><td>'+fx(s.gpu_ms,2)+'</td><td>'+fx(s.peakMiB,0)+'</td><td>'+fx(s.cache.uploadedKB,0)+'</td></tr>'
}).join('')
const surviving=get('heavy-review.log').split(/\r?\n/).filter(s=>s.startsWith('STREET BREAK ')).map(s=>+s.match(/upper_intact_pct=([\d.]+)/)[1])
const walking=data['bell-walk'].cache
const restores=lines('BELL RESTORE ').length
const maxWorking=Math.max(...first.stages.map(x=>x.peakMiB))
const fields=get('bell-4k-memory.csv').trim().split(/\r?\n/).slice(1).map(r=>r.split(',').map(Number))
const privateHigh=Math.max(...fields.map(r=>r[2]))/1048576
const collapseLine=lines('STREET BREAK owner=63000 tick=481').find(x=>x.includes('lost=16 '))
const cornerPct=Number(collapseLine.match(/upper_intact_pct=([\d.]+)/)[1])
const chamber=get('rooms-review.log')
must(chamber.includes('entrances=34/34 stairs=61/61 distinct=17')&&chamber.includes('fixture_faults=0'),'building checks')
must(restores===6&&lines('BELL RESTORE ').every(x=>x.match(/before=(\w+) after=\1/)),'replay hashes')
must(get('motors-review.log').includes('BELL VEHICLES PASS')&&get('bell-4k.log').includes('grounded=0 crash=0'),'transport checks')
const numbers=tag=>{
 const row=lines(tag)[0]
 must(row,tag)
 return Object.fromEntries([...row.matchAll(/(\w+)=([\d.-]+)/g)].map(([,k,v])=>[k,+v]))
}
const light=numbers('BELL PLOUGH light PASS'),dense=numbers('BELL PLOUGH dense PASS'),pub=numbers('BELL PLOUGH pub PASS')
const taxi=numbers('IMPACT RESULT parked PASS'),endurance=numbers('IMPACT ENDURANCE PASS')
const reverse=numbers('BELL PLOUGH REVERSE'),timedRubble=byName.plough
const van=numbers('REVERSE RUN n=5 '),heavyVan=numbers('REVERSE RUN n=17 '),pickupReverse=numbers('REVERSE RUN n=7 ')
const funTaxi=numbers('FUN IMPACT taxi mode=1 PASS'),plainTaxi=numbers('FUN IMPACT taxi mode=0 PASS')
const funPub=numbers('FUN IMPACT pub mode=1 PASS'),plainPub=numbers('FUN IMPACT pub mode=0 PASS')
const funDurable=numbers('FUN ENDURANCE mode=1 PASS')
const funBack=numbers('FUN RUBBLE sign=-1 mode=1 PASS'),funAhead=numbers('FUN RUBBLE sign=1 mode=1 PASS')
const plainBack=numbers('FUN RUBBLE sign=-1 mode=0 PASS'),plainAhead=numbers('FUN RUBBLE sign=1 mode=0 PASS')
must(lines('BELL TORQUE failed=0').length&&lines('REVERSE RUN ').length===20&&lines('BELL CAR SETTINGS PASS').length,'stuck vehicles and settings')
must(lines('BELL FUN failed=0').length&&lines('FUN RESTORE ').filter(l=>l.includes(' PASS ')).length===4,'Fun Car Mode replay')
must(reverse.dist>3&&reverse.speed<-.5&&reverse.disabled===0,'reverse from deep debris')
must(lines('BELL PLOUGH RESTORE PASS').length&&lines('BELL PLOUGH IDLE commands=0').length,'rubble restore and rest')
must(lines('BELL SOUND PASS').length&&lines('BELL FIRE PASS three_hit_trials=24 local_burnouts=2').length,'sound, fire')
must(lines('BELL IMPACTS passed=19 failed=0').length&&lines('IMPACT RESTORE ').every(l=>l.includes(' PASS ')),'car handling')
const strips=lines('RIDE STRIP ')
must(strips.length===8&&strips.every(x=>x.includes(' PASS '))&&lines('BELL ARCADE failed=0').length,'tyre travel')
const powered=numbers('RIDE HEAP choice=0 power=1 PASS'),coast=numbers('RIDE HEAP choice=0 power=0 PASS')
const pickup=numbers('RIDE HEAP choice=3 power=1 PASS'),crawl=numbers('RIDE CRAWL PASS')
const damaged=numbers('IMPACT DAMAGED RIDE PASS'),drift=numbers('IMPACT DRIFT ')
const hub=numbers('CAR HUB PASS'),hole=numbers('CAR DOOR PASS'),lowBridge=numbers('CAR BRIDGE k=0 PASS')
const highBridge=numbers('CAR BRIDGE k=1 PASS'),highVan=numbers('CAR BRIDGE k=2 PASS')
const coupeWall=numbers('CAR BRICK k=0 PASS'),truckWall=numbers('CAR BRICK k=1 PASS'),looseWheel=numbers('CAR WHEEL PUSH PASS')
must(lines('CAR CUTS failures=0').length&&lines('CAR FRAME car=').length===8&&lines('CAR RECUT RESTORE PASS').length&&lines('CAR PARK PASS').length&&lines('CAR ENGINE PASS').length&&lines('CAR CUT RESTORE PASS').length,'damage and persistence')
must(lines('BELL CRASH REEL frames=600 ticks=60 takes=6').length,'damage recording')
const vehicleNames=['Taxi','Double-decker','Police','Hatchback','Estate','Van','Sports','Pickup']
const sprintRows=vehicleNames.map((name,j)=>{
 const run=numbers('IMPACT SPRINT car='+j+' PASS')
 return '<tr><th>'+name+'</th><td>'+fx(run.zero_to_sixty_mph,2)+' s</td><td>'+fx(run.stop_m,1)+' m</td><td>'+fx(run.turn_deg)+'°</td></tr>'
}).join('')
const samples=['day','dusk','houses','terraces','homes-day','roof-work'].filter(n=>fs.existsSync(path.join(dest,'before',n+'.png')))
const prior=path.join(dest,'before','torque','bell-4k-summary.json')
const previous=fs.existsSync(prior)?JSON.parse(fs.readFileSync(prior,'utf8'))[0]:null
const oldPile=previous?.stages.find(s=>s.stage==='plough')
const oldRows=previous&&previous.cfg.hash===first.cfg.hash&&previous.adapter===first.adapter?previous.stages.map(a=>{
 const b=byName[a.stage]
 return '<tr><th>'+tableNames[a.stage]+'</th><td>'+fx(a.fps)+'</td><td>'+fx(b.fps)+'</td><td>'+fx(a.cpu_submit_ms,2)+' → '+fx(b.cpu_submit_ms,2)+'</td><td>'+fx(a.gpu_ms,2)+' → '+fx(b.gpu_ms,2)+'</td><td>'+fx(a.peakMiB,0)+' → '+fx(b.peakMiB,0)+'</td></tr>'
}).join(''):''
const style=`
*{box-sizing:border-box}body{margin:0;background:#10191f;color:#e9edf0;font:16px/1.55 system-ui,sans-serif}main{max-width:1280px;padding:32px min(5vw,60px) 96px;margin:auto}
h1,h2,h3,p{margin:0}h1{font-size:clamp(44px,7vw,100px);line-height:1.05;letter-spacing:-.045em;margin:16px 0}h2{font-size:clamp(28px,3.7vw,44px);line-height:1.12;letter-spacing:-.025em;margin:8px 0 16px}h3{font-size:22px;letter-spacing:-.02em;margin:28px 0 6px}
header{display:flex;justify-content:space-between;align-items:center;padding-bottom:20px;border-bottom:2px solid #64737b;gap:14px;flex-wrap:wrap}header strong{font-size:21px;letter-spacing:.085em;font-style:italic}nav{display:flex;gap:18px;flex-wrap:wrap;font-size:14px}
a{color:#ffb37c;text-underline-offset:4px}a:hover{color:#fff}a:focus-visible{outline:3px solid #ffbd81}p{max-width:86ch;color:#c1ced4;margin:0 0 15px}p b{color:#fff}section{margin-top:52px;border-top:1px solid #485d65;padding-top:26px}.kicker,figcaption,.tag{font:600 12px/1.4 ui-monospace,Consolas,monospace;text-transform:uppercase;letter-spacing:.09em}.kicker{color:#ffa76e}.tag{color:#80e3cf}
figure{margin:0}img,video{display:block;width:100%;height:auto;aspect-ratio:16/9;background:#192a34}figure a{display:block}figure a:hover{outline:2px solid #f6af74}figcaption{padding-top:9px;color:#d5dde0}video{margin-top:22px}
.gallery,.pair{display:grid;grid-template-columns:repeat(3,1fr);gap:22px 14px;margin:24px 0}.pair{grid-template-columns:repeat(2,1fr)}.stats{display:grid;grid-template-columns:repeat(4,1fr);border-block:1px solid #485d65;padding:20px 0;gap:20px}.stats div{font-size:14px;color:#bbcbd3}.stats b{display:block;font-size:clamp(25px,3.6vw,45px);font-weight:650;line-height:1.1;letter-spacing:-.04em;color:#fff;margin-bottom:7px}
.wrap{overflow-x:auto;margin:20px 0}table{border-collapse:collapse;width:100%;text-align:right;font-variant-numeric:tabular-nums;white-space:nowrap}th,td{padding:10px 12px;border-bottom:1px solid #384a54}thead th{font-size:13px;color:#bbd1da;font-weight:500}th:first-child{text-align:left;padding-left:0}tbody strong{color:#83dec9}kbd,code{background:#26353e;color:#fff;padding:2px 6px;border-radius:3px;font:14px ui-monospace,monospace;overflow-wrap:anywhere}.small{font-size:14px}summary{font-weight:600;cursor:pointer;margin-bottom:16px}details{padding-top:16px}
audio{width:min(100%,680px);margin:10px 0}.swipe{position:relative;aspect-ratio:16/9;overflow:hidden;background:#0c1719;margin-top:16px}
.swipe img{width:100%;height:100%;position:absolute;inset:0}.swipe img:last-of-type{clip-path:inset(0 0 0 var(--cut,45%))}
.swipe i{position:absolute;left:var(--cut,45%);height:100%;border-left:2px solid #fff;box-shadow:0 0 8px #000}
.swipe input{opacity:0;position:absolute;inset:0;width:100%;height:100%;margin:0;cursor:ew-resize}.swipe:focus-within{outline:2px solid #ffbc77}
.swipe b{position:absolute;padding:4px 10px;background:#0b151eee;bottom:14px;left:14px;font-size:13px}
.swipe b+b{right:14px;left:auto}select{color:#fff;background:#23333c;font:inherit;border:1px solid #708691;padding:.42em}
@media(max-width:740px){.stats,.gallery{grid-template-columns:repeat(2,1fr)}.pair{grid-template-columns:1fr}main{padding-top:20px}figcaption{font-size:10px}}@media(max-width:470px){.gallery{grid-template-columns:1fr}nav{gap:10px}}
`
const html=`<!doctype html><html lang="en-GB"><meta charset="utf-8"><meta name="viewport" content="width=device-width,initial-scale=1">
<title>Bell Street · Breakwater field test</title><style>${style}</style>
<main><header><strong>BREAKWATER</strong><nav><a href="#drive">Driving</a><a href="#ride">Suspension</a><a href="#compare">Before &amp; after</a><a href="#collapse">Collapse</a><a href="#performance">Performance</a><a href="#street">Street</a><a href="#inside">Interiors</a><a href="#vehicles">Vehicles</a><a href="#evidence">Evidence</a></nav></header>
<div style="margin-top:42px" class="kicker">London &nbsp; / &nbsp; Test street &nbsp; / &nbsp; 15 December 2026</div>
<h1>Bell Street</h1>
<p>Open <b>Breakwater-London.exe</b> and choose <b>Bell Street</b>. Walk past The Fox and turn into Winterbourne Road. In solo play, <kbd>M</kbd> opens travel and <kbd>V</kbd> boards a nearby vehicle. Choose Sunset in Settings for wet streets.</p>
<div class="pair">${picture('day')}${picture('dusk')}</div>
<div class="stats"><div><b>${fx(day.fps)} fps</b>Daylight at 4K</div><div><b>${fx(dusk.fps)} fps</b>Sunset at 4K</div><div><b>${fx(split.fps)} fps</b>Two simultaneous views</div><div><b>${fx(collapse.fps)} fps</b>Three shopfronts</div></div>
<section id="drive"><div class="kicker">Driving and damage</div>
<h2>Fun Car Mode</h2>
<p>Open <b>Settings</b> on the title screen or while paused. The first button switches Fun Car Mode on and off for Bell Street. It starts off and remembers your choice. The car you drive gets 3.75 times the usual collision weight and stronger protection. Steering, clear-road acceleration and the speed limits stay the same. The extra protection does not repair earlier damage.</p>
<div class="pair">${picture('car-settings-off')}${picture('car-settings-on')}</div>
<div class="wrap"><table><thead><tr><th>Matched driving test</th><th>Normal</th><th>Fun Car Mode</th></tr></thead><tbody>
<tr><th>Taxi displacement at 21 m/s</th><td>${fx(plainTaxi.shove,2)} m</td><td>${fx(funTaxi.shove,2)} m</td></tr>
<tr><th>Brickwork detached at 38 m/s</th><td>${fx(plainPub.brick_m3,2)} m³</td><td>${fx(funPub.brick_m3,2)} m³</td></tr>
<tr><th>Health after hitting the pub</th><td>${fx(plainPub.health*100)}%</td><td>${fx(funPub.health*100)}%</td></tr>
<tr><th>Pickup health after eight impacts</th><td>${fx(endurance.health*100)}%</td><td>${fx(funDurable.health*100)}%</td></tr>
<tr><th>Through six heavy pieces in forward gear, first second</th><td>${fx(plainAhead.one,2)} m</td><td>${fx(funAhead.one,2)} m</td></tr>
<tr><th>Through six heavy pieces in reverse, first second</th><td>${fx(plainBack.one,2)} m</td><td>${fx(funBack.one,2)} m</td></tr>
</tbody></table></div>
<div class="pair">${picture('fun-taxi-off')}${picture('fun-taxi-on')}${picture('fun-pub-off')}${picture('fun-pub-on')}</div>
<p>The two pub runs start with the same sports car at the same speed. The driver accelerates after initial contact. The separate 4K runs averaged ${fx(byName.crash.fps)} fps in normal mode and ${fx(byName.fun.fps)} fps in Fun Car Mode. During the pub test, the number of moving pieces peaked at ${fmt(byName.crash.peakMoving)} in normal mode and ${fmt(byName.fun.peakMoving)} in Fun Car Mode. The taxi and pub saves replayed with matching physics after switching modes. <a href="measurements/fun-review.log">Impact and replay tests</a></p>
<h3>Getting unstuck in normal mode</h3>
<p>Release the handbrake and hold <kbd>S</kbd> or the left trigger. Reverse engages sooner near rubble and the extra pull fades out by 6 m/s. In a one-second test with 40% health and 20 loose bricks behind the car, the van reversed ${fx(van.one,2)} m, up from 1.29 m. The pickup backed up ${fx(pickupReverse.one,2)} m, up from 1.84 m. At 14% health, the van moved ${fx(heavyVan.two,2)} m in two seconds against six large pieces, up from 0.30 m. <a href="before/torque/torque-before.log">Earlier tests</a> · <a href="measurements/torque-review.log">Current tests</a></p>
<div class="pair">${picture('plough-stop')}${picture('plough-reverse')}</div>
<h2>From the first dent to a broken wheel</h2>
<video controls preload="none" poster="three-wheels.png" src="bell-crash.mp4"></video>
<p>Two targeted blows to the left front wheel mount, two drives under low brick beams, two runs into The Fox and three targeted hits into the engine. The beams are temporary test fixtures. The pub is part of the playable street.</p>
<p>The first wheel strike weakened the mount. The second tore it off. On three tyres, the sports car reached ${fx(hub.speed,1)} m/s with a ${fx(hub.bank*57.296,1)}° lean towards the missing wheel. A separate pickup test woke a settled wheel and changed its speed by ${fx(looseWheel.kick,2)} m/s. A cut through one door took the first solid surface from ${fx(hole.ray,2)} m to ${fx(hole.to,2)} m along the test ray. The opposite side stayed intact.</p>
${gallery('three-wheels door-hole core-fire')}
<p>At ${lowBridge.start} m/s, the car stopped beneath the brick beam without losing roof blocks. At ${highBridge.start} m/s it chipped the beam, lost the roof and continued at ${fx(highBridge.speed,1)} m/s. A taller beam caught the van, which continued at ${fx(highVan.speed,1)} m/s. The two heights were ${lowBridge.lip} m and ${highVan.lip} m.</p>
${gallery('bridge-slow bridge-fast bridge-van')}
<p>Three progressively deeper strikes in the engine test removed ${lines('CAR ENGINE HIT ').map(l=>fx(Number(l.match(/metal=([\d.]+)/)[1])*100,1)+'%').join(', ').replace(/, ([^,]+)$/,' and $1')} of the engine metal. Only the last hit started a fire. The damage checks also cut through the floor of all eight vehicles. They survived the first two targeted cuts and eventually came apart after ${Math.min(...lines('CAR FRAME car=').map(l=>+l.match(/blows=(\d+)/)[1]))} to ${Math.max(...lines('CAR FRAME car=').map(l=>+l.match(/blows=(\d+)/)[1]))} cuts. Ordinary collisions depend on speed, direction and material.</p>
<p>Both vehicles approached the same brick corner at 38 m/s (85 mph). The sports car lost ${fx(coupeWall.wear*100,1)}% health and the pickup lost ${fx(truckWall.wear*100,1)}%. Both broke through. The separate 4K sports car impact run averaged ${fx(byName.crash.fps)} fps over five seconds. In separate tests, cutting along the frame of each vehicle eventually detached all remaining material. A detached piece kept its paint, volume and mass after a second cut. The saved debris and the hole through the door both survived reloading. <a href="measurements/crush-review.log">Read the damage tests</a></p>
<div class="pair">${picture('brick-coupe')}${picture('brick-pickup')}</div>
<h3>Steering, drifting and impacts</h3>
<video controls preload="none" poster="impact-parked-14.png" src="bell-drive.mp4"></video>
<p>Launch, slide, collide with a taxi, hit the pavement furniture and enter the shop. Four scripted takes use the same controls, collision code and sound mixer as play. Each video records one frame per simulation tick.</p>
<p>In the <a href="before/impacts.log">earlier test</a> the sports car reversed 2.73 m after hitting the parked taxi. In the revised run the sports car kept moving at ${fx(taxi.carry,2)} m/s, the taxi moved ${fx(taxi.shove,2)} m and the player car travelled ${fx(taxi.back,2)} m backwards.</p>
${gallery('impact-parked-3 impact-parked-14 impact-bench-3 impact-bench-14 impact-shop-3 impact-shop-14')}
<h3>How the eight vehicles handle</h3>
<div class="wrap"><table><thead><tr><th>Vehicle</th><th>0–60 mph</th><th>Stop from 60 mph</th><th>Turn in 38 ticks</th></tr></thead><tbody>${sprintRows}</tbody></table></div>
<p>Each turn starts at 13 m/s using the same steering and throttle. On repeated impacts the pickup shed parts in ${endurance.stages} stages. It kept ${fx(endurance.health*100)}% health and got back to ${fx(endurance.launch)} m/s after 1.2 seconds of acceleration. Its damage stayed in place between runs.</p>
${gallery('wear-1 wear-4 wear-8')}
<h3>Listen to the contacts</h3>
<audio controls preload="none" src="Bell-contacts.wav"></audio>
<p class="small">The isolated mixer plays a nudge, masonry, a post, glass, timber, a second car, a scrape and a heavy impact. Acceleration, drift and braking follow. <a href="Bell-contacts.wav">Download stereo WAV</a></p>
<h3 id="ride">Four wheels on uneven ground</h3>
<p>All eight vehicles crossed a 24 cm step under the left tyres and a second step across both wheel tracks. In the <a href="before/arcade/arcade-before.log">earlier run</a> all eight stopped. The pickup also cleared a step after eight impacts, raising its body to ${fx(damaged.raised*100,1)} cm above the normal ride height without losing any more parts.</p>
${gallery('ride-front ride-rear ride-clear')}
<p>Hold <kbd>W</kbd> through loose rubble. Hold <kbd>Shift</kbd> for extra acceleration. For a tight bend, tap <kbd>Space</kbd> while turning and keep the throttle on as you straighten up. The sports car left the scripted drift at ${fx(drift.speed,1)} m/s with ${fx(drift.residual,2)} m/s sideways slip. The <a href="before/arcade/impacts-review.log">previous run</a> ended at 24.9 m/s with 0.36 m/s sideways slip.</p>
<h3>How far can a car push through rubble?</h3>
<video controls preload="none" poster="plough-contact.png" src="bell-plough.mp4"></video>
<p>The film opens on the raised strip, then shows two staged piles, the remains of The Fox and a separate severe fuel fire.</p>
<p>Approaching 88 loose bricks at 14 m/s, the sports car travelled ${fx(powered.distance40,2)} m in the first 40 ticks under power, up from 7.56 m. Coasting covered ${fx(coast.distance40,2)} m. The powered pickup covered ${fx(pickup.distance40,2)} m, up from 8.74 m. Each run includes the approach. Throttle starts on the ninth tick. Starting from rest in a separate test, the pickup travelled ${fx(crawl.dist,2)} m through a low row of 42 bricks in 1.75 seconds. <a href="measurements/arcade-review.log">Wheel and rubble measurements</a></p>
<p>In two further runs at 18 m/s, the sports car met a scatter and then a deep pile. With five loose bricks it kept ${fx(light.speed,2)} m/s and lifted ${light.lifts} pieces. The ${dense.count}-piece heap stopped the car after ${fx(dense.dist,2)} m of total travel including the approach. It then reversed ${fx(reverse.dist,2)} m clear under driver input. At The Fox it travelled ${fx(pub.dist,2)} m from the starting point. The debris and car positions survived a save and reload. The timed pub run averaged ${fx(timedRubble.fps)} fps over five seconds and ${fx(timedRubble.active_fps)} fps while bodies were moving.</p>
${gallery('plough-lift plough-bonnet plough-dense plough-approach plough-contact plough-pub')}
<h3>Fire, smoke and light</h3>
<p>The engine-fire test starts with a damaged vehicle. Flames light the body and pavement, smoke trails the car, and embers rise as the fuel burns. In 24 separate three-hit tests the vehicles stayed unlit. Two local fires burned out with the shell intact. The severe test uses an already crushed rear with a fuel leak.</p>
${gallery('fire-day fire-dusk fire-engine fire-moving fire-spread fire-flash fire-cooling')}</section>
${samples.length?`<section id="compare"><h2>Compare the façades</h2>
<p>Drag the divider or use the arrow keys to compare the same camera in both builds.</p>
<label>View &nbsp;<select onchange="document.querySelector('#old').src='before/'+this.value+'.png';document.querySelector('#new').src=this.value+'.png'">${samples.map(n=>'<option value="'+n+'">'+title(n)+'</option>').join('')}</select></label>
<div class="swipe"><img id="old" src="before/day.png" alt="Previous lighting"><img id="new" src="day.png" alt="Revised lighting"><i></i><b>Earlier</b><b>Revised</b><input aria-label="Compare earlier and revised captures" type="range" min="0" max="100" value="45" oninput="this.parentElement.style.setProperty('--cut',this.value+'%')"></div>
<p>Six finishes use different brick sizes, bonds, joints, fired colour and surface sheen. Darkening gathers near the ground and below shelter. Local geometry blocks reflected sky. Parked cars cast contact shadows and the driver’s lights illuminate the road at dusk.</p></section>`:''}
<section id="collapse"><div class="kicker">01 &nbsp; / &nbsp; Destruction and sound</div><h2>How much stays standing?</h2>
<p>On foot, press <kbd>5</kbd> to remove the front supports of The Fox, Greggs and Iris. Press <kbd>R</kbd> to open the reset confirmation. For a single building use <kbd>T</kbd>, or use the normal tools to cut a smaller section.</p>
<video controls preload="none" poster="row-fall.png" src="three-shop-collapse.mp4"></video>
<p class="small">Ten seconds of engine frames with the stereo mixer. The recording uses one frame per 60 Hz simulation step. FPS comes from separate uncapped runs.</p>
<p>The solver samples surviving supports at roughly 60 cm intervals. It splits failing sections on demand, tumbles groups of pieces and adds chipped detail once they rest. In the three-front test, ${surviving.map(n=>fx(n)+'%').join(', ').replace(/, ([^,]+)$/, ' and $1')} of the upper volume stayed attached, respectively. A separate corner cut at the pub left ${fx(cornerPct)}% attached. These are simplified game support rules.</p>
${gallery('row row-fail row-fall row-dust row-settled rubble intact breach breaking fall landing dust settled')}
<p>The collapse and travel tests reloaded ${restores} saved states with matching physics hashes, including the collapse in progress and a return to London. The lamp test released the upper section while keeping the stump fixed. Taking the four legs off a pub stool released the seat and left its neighbour standing.</p></section>
<section id="performance"><div class="kicker">02 &nbsp; / &nbsp; Native Windows x64</div><h2>4K frame times</h2>
<p>Ryzen 7 9700X, 16 logical processors, Radeon RX 9070 XT. Each stage runs for five seconds after 24 warm-up frames on a private desktop. High particles stay enabled. Split-screen renders two 1920 × 2160 views in the same 3840 × 2160 frame. The FPS figure counts both views together.</p>
<div class="wrap"><table><thead><tr><th>Scene</th><th>FPS</th><th>P95 ms</th><th>P99 ms</th><th>CPU ms</th><th>CPU load</th><th>GPU ms</th><th>RAM MiB</th><th>Frames</th></tr></thead><tbody>${frameRows}</tbody></table></div>
<p>The collapse reached <b>${fmt(collapse.peakMoving)} moving bodies</b> and ${fmt(collapse.events)} effect events. The first two seconds averaged ${fx(collapse.first_two_seconds_fps)} fps. The slowest frame took ${fx(collapse.worst_ms)} ms. Peak sampled working set reached ${fx(maxWorking,0)} MiB. Private committed memory peaked at ${fx(privateHigh,0)} MiB in the external monitor.</p>
<p class="small">FPS includes presentation and the previous-frame GPU fence. P95 and P99 show frame duration percentiles. CPU ms is wall time for simulation, visibility and command submission. CPU load uses process time across all cores. GPU ms comes from OpenGL elapsed-time queries. CPU and GPU work overlap. RAM is the sampled process working set. The private desktop uses scripted movement, a muted sound device and no live controller. Capture and audio mixing are tested separately.</p>
${oldRows?`<h3>Before and after the driving changes</h3>
${oldPile?`<p>When driving into the collapsed pub the peak moving body count went from ${fmt(oldPile.peakMoving)} to ${fmt(timedRubble.peakMoving)} and the number of effect events went from ${fmt(oldPile.events)} to ${fmt(timedRubble.events)}. The GPU went from ${fx(oldPile.gpu_ms,2)} to ${fx(timedRubble.gpu_ms,2)} ms per frame. The slowest complete frame in the new run took ${fx(timedRubble.worst_ms,2)} ms. This comparison includes changes in the debris that the car displaced.</p>`:''}
<p>The previous Bell Street test used the same street hash, resolution, GPU and high particle setting. The current impact test applies throttle after first contact in both modes. The earlier impact test coasted. The original game session was still open during this round, so the differences between builds cannot be attributed to the driving changes alone. <a href="before/torque/bell-4k-summary.json">Earlier measurements</a> · <a href="measurements/bell-4k-summary.json">Current measurements</a></p>
<div class="wrap"><table><thead><tr><th>Scene</th><th>Earlier FPS</th><th>Revised FPS</th><th>CPU ms</th><th>GPU ms</th><th>RAM MiB</th></tr></thead><tbody>${oldRows}</tbody></table></div>`:''}
<h3>What each optimisation costs</h3>
<p>These shorter comparison runs use the same build and resolution. Each walk lasts four seconds, each collapse five. A single run can show timing noise. The instance byte counters and geometry counts give a direct comparison.</p>
<div class="wrap"><table><thead><tr><th>Configuration</th><th>FPS</th><th>P95 ms</th><th>CPU ms</th><th>GPU ms</th><th>RAM MiB</th><th>Upload KiB/frame</th></tr></thead><tbody>${ab}</tbody></table></div>
<p><b>GPU culling and buffers.</b> On the last frame of the control walk, the indirect opaque pass drew ${fmt(walking.indirect.left)} of ${fmt(walking.indirect.total)} submitted instances. Glass has its own pass. Direct drawing measured ${fx(data['bell-direct'].fps)} fps against ${fx(data['bell-walk'].fps)} with compute culling. The default keeps the per-view culling path, and its speed benefit on this scene remains unproven. The reusable per-eye buffer and CPU copy reduced uploads from ${fx(data['bell-upload'].cache.uploadedKB,0)} to ${fx(walking.uploadedKB,0)} KiB per frame. Maintaining the copy costs memory and CPU comparisons.</p>
<p><b>Streaming and greedy merging.</b> Near pages cache the original source IDs and full-detail draw lists. They load within 138 metres and retire beyond 220 metres from both cameras. Collision stays resident. The travel test checked eviction, return, damage and reset. Matching material and owner boundaries limited the last walk frame to ${walking.merged} merged-away rows. This is a small saving.</p>
<p><b>Dust.</b> The regular path looks up the noise lattice in a 576 KiB floating-point texture and interpolates it on the GPU. The comparison recomputes the same three octaves. Both runs produced ${fmt(data['bell-dust'].events)} events with high particles. The lookup path averaged ${fx(data['bell-dust'].gpu_ms,2)} ms of GPU time against ${fx(data['bell-noise'].gpu_ms,2)} ms for direct calculation. Flake counts in the traces are upper bounds before shader lifetime and visibility tests.</p>
<p><a href="measurements/bell-4k.csv">Per-frame CSV</a> &nbsp; <a href="measurements/bell-4k-memory.csv">Process samples</a> &nbsp; <a href="measurements/bell-4k-summary.json">Comparison data</a> &nbsp; <a href="measurements/bell-4k.log">Run log</a></p></section>
<section id="street"><div class="kicker">03 &nbsp; / &nbsp; Streetscape and lighting</div><h2>From the crossing to Winterbourne Road</h2>
<p>The build contains 34 accessible buildings. All 20 residential fronts have different geometry even after excluding paint and address plaques. The ground and attachment audit covered 151 street objects and 4,085 parts. Front doors are fixed open for access.</p>
<p>Sun shadows widen with blocker distance. Nearby area emitters use cone visibility. Seven rays per shaded sample trace a local 25 cm voxel grid for ambient occlusion. The 40 × 28 × 40 metre grid follows each camera. Window light, signage, bloom and screen-space road reflections are strongest at sunset. Reflections can drop out near the image edge.</p>
${gallery('junction crossing-day crossing-dusk homes-day homes-dusk residential terraces houses roof-work shops shelter market menu spawn split')}</section>
<section id="inside"><div class="kicker">04 &nbsp; / &nbsp; Interiors</div><h2>Seventeen uses across 34 addresses</h2>
<p>The movement tests crossed every entrance and climbed all 61 stair flights. Rooms repeat by building type or chain. The cinema includes a ticket foyer and a separate upstairs auditorium. The library has reading desks and stacks. The terrace has two small front bedrooms and a double at the rear.</p>
${gallery('terrace kitchen bedroom townhouse semi detached flat office pub pub-bar library cinema auditorium greggs tesco florist chemist cafe barber records chippy')}</section>
<section id="vehicles"><div class="kicker">05 &nbsp; / &nbsp; Road and air</div><h2>Eight vehicles and the Vector 22</h2>
<p>Use <kbd>V</kbd> to board or leave a car, <kbd>Space</kbd> to drift and <kbd>C</kbd> for the cab. The checks exercised eight separate models, wheel release, panel separation, fire, steering slip and weight transfer. The drive benchmark uses the sports car.</p>
${gallery('taxi bus police hatchback estate van sports pickup drive cab drift breakaway crumple')}
<p>At the Airfield press <kbd>V</kbd> to board the jet. The flight checks covered a rounded cabin breach, engine fire and failure, reduced authority on four control surfaces, a loaded turn, partial wing loss and complete separation. The timed camera tracks the jet from its front quarter through takeoff. The separate flight checks measured bends of 0.16 and 0.77 metres in the loaded turn.</p>
${gallery('airfield jet departure jet-damage wing-flex')}</section>
<section id="evidence"><div class="kicker">06 &nbsp; / &nbsp; Verification</div><h2>Test records</h2>
<p><b>Done for this scene.</b> Selection, travel, save isolation, furnished interiors, distinct frontages, cuttable street furniture, eight road vehicles, jet damage, live collapse and high-particle performance all have passing checks.</p>
<p><b>Partial.</b> Driving feel and the visual match to the reference remain subjective. Nearby lighting and wet roads have finite coverage. The damage model cuts solid blocks, uses simplified mounting points and treats the tyre and hub as a single assembly while attached. Fire and structural failure use game rules. The timings cover one machine. Performance on other hardware remains unverified.</p>
<p><span class="tag">Passed</span> &nbsp; Bell Street checks and capture logs<br>${tests.map(logLink).join(' &nbsp; · &nbsp; ')}</p>
<p><span class="tag">Passed</span> &nbsp; Original London checks<br>${legacy.map(logLink).join(' &nbsp; · &nbsp; ')}</p>
<p>The street is a separate test destination. The normal London map retains its original buildings, vehicles and save slot. The shared engine also has fixes for material lookups, the Windows build and render checks. The game uses Bell-Street.bin for the new scene. Enter Bell Street before loading that slot.</p>
<p>Loose rubble responds to the occupied car. Stationary parked cars do not each run their own pile simulation. Connected walls remain load bearing until they fail. As with other physical edits, driving through debris uses the shared save journal of 8,192 commands.</p>
<p>Pedestrians still follow their normal routes near fire. They can walk close to a burning object.</p>
<p>Steering and corner exit took inspiration from <a href="https://news.ubisoft.com/en-gb/article/OUUpCEKxrkfv6I5sGAeWz/the-crew-motorfest-accessibility-spotlight">The Crew Motorfest</a> and <a href="https://www.ea.com/games/need-for-speed/need-for-speed-unbound/features">Need for Speed Unbound</a>. Reference material included <a href="https://teardowngame.com/">Teardown’s street and vehicle screenshots</a>, <a href="https://www.tonalitet.com/project/teardown/">Douglas Holmquist’s notes on sound design</a>, <a href="https://teardowngame.com/modding/api.html#ParticleType">the particle guide</a> and <a href="https://80.lv/articles/teardown-developer-breaks-down-multiplayer-and-voxel-destruction-tech">Dennis Gustafsson’s lighting interview</a>. The assets, shading, physics and audio in these captures come from Breakwater.</p>
${fs.existsSync(path.join(out,'old-replay.log'))?'<p>A <a href="measurements/old-replay.log">previously recorded shop crash</a> also replayed with its original physics hash. This is one compatibility test on a private save.</p>':''}
<p><b>Still open for review.</b> The play tests are scripted. Controller feel, live speaker playback and the artistic comparison with Teardown require player judgement. The proof covers one jet. Detailed fracture uses an approximate support model and individual pieces can settle at sharp angles.</p>
<p class="small">Local build on <code>muse/engine-upgrades</code> at <code>84ab9df</code> plus workspace changes. SHA-256 of Breakwater-London.exe</p><code>${sha}</code></section>
</main></html>`
const missing=fs.readdirSync(dest).filter(x=>x.endsWith('.png')&&!printed.has(x.slice(0,-4)))
must(!missing.length,'gallery coverage '+missing)
for(const f of ['three-shop-collapse.mp4','bell-drive.mp4','bell-plough.mp4','bell-crash.mp4','Bell-contacts.wav'])must(fs.statSync(path.join(dest,f)).size>100000,f)
fs.writeFileSync(path.join(dest,'index.html'),html)
console.log(printed.size+' frames, '+files.length+' timings, '+(legacy.length+tests.length)+' checks, '+sha)

