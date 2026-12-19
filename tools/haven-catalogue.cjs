// Run with Node after converting captures to PNG. Arguments are trace basenames
// for places, vehicles, 4K performance and (optionally) street furniture.
'use strict';
const fs = require('node:fs');
const path = require('node:path');
const assert = require('node:assert/strict');
process.chdir(path.join(__dirname, '..'));
const read = file => fs.readFileSync(file, 'utf8');
const json = key => JSON.parse(read('native/mersey_' + key + '.json'));
const [placeRun='kh-places', carRun='kh-cars', perfRun='kh-4k', propRun='kh-clutter'] = process.argv.slice(2);
const trace = name => {
  assert(/^[\w-]+$/.test(name));
  return 'native/traces/' + name + '.log';
};
const places = read(trace(placeRun)), cars = read(trace(carRun)), perf = read(trace(perfRun));
if (process.argv[5]) assert(fs.existsSync(trace(propRun)),trace(propRun));
const props = fs.existsSync(trace(propRun)) ? read(trace(propRun)) : '';
function records(log, prefix, key) {
  const result = new Map();
  for (const line of log.split(/\r?\n/).filter(s=>s.startsWith(prefix + ' '))) {
    const values = {};
    for (const [,field,value] of line.matchAll(/(\w+)=(.*?)(?= \w+=|$)/g)) {
      values[field] = field !== 'zones' && /^-?\d+(\.\d+)?$/.test(value) ? Number(value) : value;
    }
    assert(values[key] != null && !result.has(values[key]), line);
    result.set(values[key],values);
  }
  return result;
}
const trials = records(places,'HAVEN CASE','item');
const drives = records(cars,'HAVEN CAR','slot');
const movement = records(cars,'HAVEN TRAFFIC HIT','model');
const timings = records(cars,'HAVEN ROAD','slot');
assert.equal(timings.size,28);
assert.equal(movement.size,28);
assert.match(cars,/1280 x 720/);
assert.match(props,/1280 x 720/);
const samples = records(props,'HAVEN PROP','item');
const stages = records(perf,'BELL PERF','stage');
assert.match(places,/1280 x 720/);
assert.match(cars,/HAVEN VEHICLES PASS models=28\b/);
assert.match(perf,/3840 x 2160/);
assert.match(perf,/HAVEN BENCH high=1/);
assert.equal(trials.size,55);
assert.equal(drives.size,28);
const buildings = json('buildings'), landmarks = json('marks'), vehicles = json('cars'), clutter = json('clutter');
assert.deepEqual([buildings.length,landmarks.length,vehicles.length,clutter.length],[40,15,28,39]);

// Check the menu aliases against stable keys before joining any index-based captures.
const aliases = {
  'terrace-two-bed':'2-bed terrace','terrace-three-bed':'3-bed terrace','semi-detached':'Semi-detached',
  detached:'Detached','council-flats':'Council flats','del-boy-tower':'Del Boy tower',
  apartments:'Modern flats','warehouse-flats':'Warehouse flats',bakery:'Greggs',supermarket:'Tesco',
  'retail-store':'Currys','petrol-station':'Shell',pub:'The Fox',cafe:'Costa',restaurant:'The Net Loft',
  takeaway:'Fish and chips','charity-shop':'Oxfam','estate-agent':'Peel Estates','mot-garage':'Quayside MOT',
  cathedral:"St Cuthbert's",airport:'Airport',lighthouse:'West Point light',clock:'Exchange clock',
  observatory:'Observatory',market:'Buttermarket'
};
const directory = read('native/mersey_directory.inc');
const labels = [...directory.match(/districts\[\]\s*=\s*\{([^}]*)\}/)[1].matchAll(/"([^"]+)"/g)].map(m=>m[1]);
assert.match(directory,/merseyCarName\(k-55\)/);
assert.deepEqual(labels,[...buildings,...landmarks].map(x=>aliases[x.id] || x.name));
const models = [...read('native/mersey_cars.inc').matchAll(/\{\s*"([^"]+)"\s*,\s*\{/g)].map(m=>m[1]);
assert.deepEqual(models,vehicles.map(x=>x.name));
const gallery = 'screenshots/Kingshaven/';
const capture = (view,n)=>gallery + view + '-' + String(n).padStart(2,'0') + '.png';
const entries = [...buildings,...landmarks].map((x,i)=>{
  const type = i<40 ? 'building' : 'landmark';
  const test = trials.get(i);
  assert(test?.fps>0 && test.rows>0 && test.ok===1,'Failed structural check for '+x.name);
  let variation = 'One authored site with a fixed silhouette.';
  if (i<40) variation = 'The plot seed sets façade tint and can widen or narrow the front by up to 36 cm.';
  if (i<9) variation += ' Garden boundaries alternate between hedges and rails. Selected homes have scaffolding.';
  const height={'low-office':'3 to 5','office-tower':'10 to 14',skyscraper:'20 to 28'}[x.id];
  if (height) variation += ' Height varies from '+height+' storeys.';
  return {...x,id:type+'-'+x.id,type,directoryIndex:i,menu:labels[i],variation,
    status:test.ok?'Destruction trial passed':'Destruction trial failed',
    evidence:{run:placeRun,test,images:{Exterior:capture('place',i),[i<40?'Interior':'On site']:capture('inside',i),Damage:capture('break',i)}}};
});
vehicles.forEach((x,i)=>{
  const test = drives.get(i);
  assert.equal(test.model,x.name);
  assert(test.speed>0 && test.triangles>0);
  test.fps = timings.get(i).fps;
  test.traffic = movement.get(x.name);
  assert(test.fps>0 && test.traffic.bodies>0 && test.traffic.pieces>0);
  const variation = [0,1,2,3,4,5,14,16,18].includes(i)
    ? 'Traffic copies use a slot-based palette of eight paints.' : 'Model-specific paint and bodywork.';
  entries.push({...x,id:'vehicle-'+x.id,type:'vehicle',directoryIndex:i+55,menu:x.name,variation,
    status:'Driving and moving damage passed',evidence:{run:carRun,test,images:{Vehicle:capture('car',i)}}});
});
for (const key of samples.keys()) assert(clutter[key]);
const fittings = {
  'bus-stops-shelters':'Seat and timetable within the glazed shelter.',
  'phone-boxes':'Handset inside the glazed kiosk.',
  'cafe-tables-chairs-umbrellas':'Two seats and crockery under a striped parasol.',
  skips:'Timber and masonry waste inside the skip.',
  prams:'Liner beneath the hood.',
  'market-stalls':'Produce counter under the canopy.'
};
clutter.forEach((x,i)=>{
  const test = samples.get(i);
  const source = read(x.file);
  const found = (x.id!=='dropped-kerbs' || /ramp|dropped|lowered|slope\(/i.test(source)) && new RegExp('\\b'+x.symbol+'\\b').test(source);
  const status = !found ? 'Source pending' : !test ? 'Source only' : test.ok && test.hits>0 && test.changed>0 ? 'Hit test passed' : 'Hit test failed';
  entries.push({...x,id:'clutter-'+x.id,type:'clutter',
    interior:fittings[x.id]||'No separate interior. '+x.recipe,exterior:x.recipe,status,
    evidence:{source:x.file,symbol:x.symbol,images:{Object:capture('prop',i)},...(test ? {run:propRun,test} : {})}});
});
assert.equal(new Set(entries.map(x=>x.id)).size,entries.length);
const benchmark = {run:perfRun,adapter:perf.match(/^ADAPTER (.+)$/m)[1].trim(),
  stages:['day','dusk','split','collapse'].map(stage=>{
    const row = stages.get(stage);
    for (const k of ['fps','seconds','cpu_submit_ms','gpu_ms','rssMiB','process_cores','peakMiB']) assert(row?.[k]>0,stage+' '+k);
    return row;
  })};
const scenes = {'Exchange Quarter':'city','Shopping district':'shopping', 'Freight yard':'dockyard', 'River frontage':'exchange',Parade:'parade',Skyline:'skyline','Jubilee Bridge':'jubilee','Alexandra Pier':'pier','Residential street':'homes','Redcliff Castle':'castle','Promenade':'promenade','Airport':'airport','Crown Docks':'port'};
const views = Object.entries(scenes).map(([name,file])=>({name,day:gallery+file+'-day.png',dusk:gallery+file+'-dusk.png'}));
for(const [name,day] of [['Dunley','dunley'],['Langsett','langsett']])views.push({name,day:gallery+day+'.png',dusk:gallery+day+'-dusk.png'});
const notes = {
  places:'Each trial starts intact. The FPS probe covers 18 frames at 1280 × 720 before damage. The 87-tick trial checks hits, moving debris, removed geometry and support failure without overflow. Damage images show tick 36. A pass can leave parts standing.',
  vehicles:'Each model was boarded, driven for 14 steps, checked for cab direction and exited. A separate hit on a moving example of every design released a wheel, tore bodywork and left a matching parked vehicle unchanged.',
  clutter:'The scene probe runs before damage. Each impact targets a real example in the city and must change geometry within that object. A group can include several pieces.',
  performance:'Four stages of a separate 3840 × 2160 benchmark. CPU time measures submission. Cores show process usage. RAM is the resident working set. These averages describe the measured scenes on this machine.'
};
const runs = {};
for (const [run,log] of [[placeRun,places],[carRun,cars],[perfRun,perf],[propRun,props]]) {
  if (!log) continue;
  const rows = log.match(/^HAVEN rows=(\d+)/m);
  runs[run] = {trace:trace(run),worldRows:rows ? Number(rows[1]) : null};
}
assert.equal(samples.size,39);
assert.equal(new Set(Object.values(runs).map(x=>x.worldRows)).size,1,'regenerate with a matching city build');
// Keep the established 122 addresses stable. Watercraft and new London
// destinations are an additional register, with their own tests and menus.
function extraSites(){
 const london=read(trace('kh-boroughs')), boats=read(trace('kh-boats')), thames=read(trace('kh-thames'));
 const helm=records(boats,'BOAT HELM','type'), flood=records(boats,'BOAT FLOOD','type');
 const breaks=records(boats,'BOAT BREAK','type'), rises=records(boats,'BOAT STERN','type');
 const hulls=records(boats,'HAVEN OCEAN','type');
 const locations=records(london,'LONDON REGENT','owner');
 const cinema=locations.get(92000);
 assert(cinema?.hits>0&&cinema.changed>0&&cinema.peak>0&&cinema.fps>0);
 assert.match(boats,/BOAT PASS 9 classes 18 deck stops/);
 assert.match(thames,/THAMES HARBOUR PASS moorings=3 rooms=18/);
 const image=name=>{let file=gallery+name+'.png';assert(fs.existsSync(file),file);return file};
 const sites=[{id:'london-regent',type:'cinema',name:'Regent Cinema',menu:'Travel and tests / London destinations / Regent Cinema',
  interior:'Ticket desks, sweet bar, projection room and nine raked rows of 19 seats. The screen shows Tide at Seven.',
  exterior:'1930s tiled picture palace, vertical illuminated sign, posters and canopy.',
  variation:'Single authored frontage in London.',status:'Entry and destruction passed',
  evidence:{run:'kh-boroughs',test:cinema,images:{Day:image('london-cinema'),Dusk:image('london-cinema-dusk'),Auditorium:image('london-screen'),Damage:image('london-cinema-break')}}}];
 const names=JSON.parse('['+read('native/mersey_fleet.inc').match(/names\[\]=\{([^}]+)\}/)[1]+']');
 const rooms=[...read('native/mersey_on_deck.inc').split('constexpr int count')[0].matchAll(/\{"([^"]+)",/g)].map(m=>m[1]);
 assert.equal(rooms.length,18);assert.equal(names.length,9);
 const shapes=['Low open hull','Fast motor hull','Commuter boat','Sightseeing boat','Short working hull','Flat freight deck','Multi-deck passenger ship','Container stacks and stern accommodation','Stern gantry and fishing gear'];
 for(const [i,name] of names.entries()){
  const motion=helm.get(i),water=flood.get(i);
  assert(motion?.distance>1&&water?.sunk===1&&water.heel>0);
  const images={Hull:image('boat-'+i),Helm:image('boat-'+i+'-helm'),Flood:image('boat-'+i+'-flood')};
  const stops=i<6?[]:rooms.slice(6*(i-6),6*(i-5));
  for(let k=0;k<stops.length;k++)images[stops[k]]=image('boat-'+i+'-room-'+(k+1));
  if(i===6||i===7){assert(breaks.has(i)&&rises.get(i).height>0);images.Break=image('boat-'+i+'-break')}
  if(i>=6)images.Thames=image('thames-harbour-'+i);
  sites.push({id:'boat-'+name.toLowerCase().replaceAll(' ','-'),type:'vessel',name,directoryIndex:107+i,
   interior:stops.join(', ')||'Helm view. No separate walkable room stops.',exterior:shapes[i],
   variation:i<6?'Scheduled river hull on both maps.':'Kingshaven seagoing vessel and London berth.',
   status:'Helm, collision, damage and sinking passed',
   evidence:{run:'kh-boats',motion,water,panels:hulls.get(i)?.panels,fracture:breaks.get(i),stern:rises.get(i),images}});
 }
 const berths=records(thames.replaceAll('THAMES HARBOUR PASS','HARBOUR PASS'),'THAMES HARBOUR','type');
 for(const [i,name] of ['Fish market','Thames Freight','Thames Terminal'].entries()){
  const k=8-i,arrival=berths.get(k);assert.equal(arrival?.rooms,6);
  sites.push({id:'thames-'+['market','cargo','terminal'][i],type:'quay',name,
   interior:['Fish stalls and crate stacks','Loading bays and freight handling','Check-in desks, baggage counters and waiting areas'][i],
   exterior:['Striped canopies and lifting gear','Gantry cranes and container stacks','Glazed terminal, clock and taxi bays'][i],
   variation:'Single site on the original river wall.',status:'Boarding, disembarking and helm checks passed. No individual building destruction trial.',
   evidence:{run:'kh-thames',arrival,images:{Overview:image('london-quay-'+i)}}});
 }
 return sites;
}
const catalogue = {name:'Kingshaven',notes,runs,benchmark,views,entries,supplement:extraSites()};

const registry=[...catalogue.entries,...catalogue.supplement];
assert.equal(new Set(registry.map(r=>r.id)).size,registry.length);
for(const r of registry)for(const key of ['id','name','interior','exterior','variation','status']){
  assert(typeof r[key]==='string' && r[key].trim(),r.id+' missing '+key);
}
const esc = value=>String(value).replaceAll('&','&amp;').replaceAll('<','&lt;').replaceAll('>','&gt;').replaceAll('"','&quot;');
function photo(file,label,name) {
  assert(file.startsWith(gallery));
  const src = file.slice(gallery.length);
  return `<a href="${src}"><img loading="lazy" width="1280" height="720" src="${src}" alt="${esc(name)} · ${label}">${label}</a>`;
}
function card(x) {
  const {test,images} = x.evidence;
  const name = esc(x.name);
  const alias = x.menu && x.name!==x.menu ? ' · '+esc(x.menu) : '';
  let summary = x.status;
  if (test?.fps) summary += ` · ${test.fps} FPS (18 frames, 720p)`;
  if (test?.changed && x.type!=='clutter') summary += ` · ${test.changed} rows changed`;
  if (test?.traffic) summary += ` · ${test.traffic.bodies} detached bodies`;
  if (test?.triangles) summary += ` · ${test.triangles} triangles`;
  if (x.type==='clutter' && test) summary += ` · ${test.hits} hits · ${test.changed} rows changed`;
  const pics = images ? `<div class="photos">${Object.entries(images).map(([label,file])=>photo(file,label,name)).join('')}</div>` : '';
  const description = x.recipe || x.exterior+' '+x.interior;
  return `<article id="${x.id}"><h3>${name}${alias}</h3><strong>${summary}</strong>
${pics}<p>${esc(description)} ${esc(x.variation)}</p></article>`;
}
function section(type,title,note,run) {
  const items = entries.filter(x=>x.type===type);
  return `<section id="${type}"><h2>${title} <small>${items.length}</small></h2><p>${note}</p>
<small>${runLabel(run)}</small><div class="${type}">${items.map(card).join('\n')}</div></section>`;
}
function runLabel(run) {
  if (!run) return 'Source review';
  const rows = runs[run].worldRows;
  return esc(run) + (rows ? ' · '+rows.toLocaleString('en-GB')+' world rows' : '');
}
const html = `<!doctype html>
<html lang="en-GB"><head><meta charset="utf-8"><meta name="viewport" content="width=device-width,initial-scale=1">
<title>Kingshaven · Breakwater</title>
<style>
*{box-sizing:border-box}html{background:#0f1f28;color:#f9f6eb;font:16px/1.5 system-ui;scroll-padding-top:4rem}
body{max-width:1220px;padding:0 4vw 5rem;margin:auto}h1,h2,h3{line-height:1.15;margin:0 0 .55rem}h1{font-size:clamp(3rem,9vw,7rem);letter-spacing:-.06em}
header,section{padding-top:2.25rem}h2{font-size:2rem}h3{font-size:1.3rem}a{color:#a0e4e1;text-underline-offset:.23em}
a:hover,a:focus-visible{color:white}nav{display:flex;gap:1.5rem;overflow:auto;white-space:nowrap;padding:1rem 0;position:sticky;top:0;background:#0f1f28;border-bottom:1px solid #577481}
small,strong{color:#ffcd81;font-size:.9rem;font-weight:600}p{max-width:85ch;color:#c5d6db;margin:.55rem 0}
article{padding:1.25rem 0;border-top:1px solid #435966;margin-top:1rem}
.photos,.clutter,.vehicle{display:grid;gap:1rem;grid-template-columns:repeat(auto-fit,minmax(min(100%,290px),1fr))}
.photos{margin:.9rem 0}img{max-width:100%;height:auto;background:#193442;display:block;margin-bottom:.35rem}
.scroll{overflow-x:auto}table{width:100%;border-collapse:collapse;font-variant-numeric:tabular-nums;white-space:nowrap}
td,th{padding:.55rem;text-align:right;border-bottom:1px solid #435966}td:first-child,th:first-child{text-align:left}td:nth-child(2){color:#ffcd81}
</style></head><body>
<header><small>BREAKWATER &nbsp; / &nbsp; FIELD GUIDE</small><h1>Kingshaven</h1>
<p><a href="review.html">London, Kingshaven and the waterfront review</a></p><p>Use M → Spawn and test in Kingshaven. See the <a href="centre.png">district plan</a>, <a href="layout.png">whole map</a> and <a href="report.html">detailed timing report</a>.</p><p>Find a place by its in-game name. Open a picture for the full capture or browse the <a href="../../catalogue.json">catalogue data</a>.</p></header>
<nav><a href="#views">Day &amp; dusk</a><a href="#performance">4K results</a><a href="#building">Buildings</a><a href="#landmark">Landmarks</a><a href="#vehicle">Vehicles</a><a href="#clutter">Street objects</a></nav>
<section id="views"><h2>Day &amp; dusk</h2>
${views.map(x=>`<div class="photos">${photo(x.day,x.name+' · Day','Kingshaven')}${photo(x.dusk,x.name+' · Dusk','Kingshaven')}</div>`).join('\n')}</section>
<section id="performance"><h2>4K performance</h2><p>${notes.performance}</p><small>${runLabel(perfRun)} · ${esc(benchmark.adapter)}</small>
<div class="scroll"><table><thead><tr><th>Scene</th><th>FPS</th><th>Seconds</th><th>CPU ms</th><th>GPU ms</th><th>Cores</th><th>RAM MiB</th><th>Peak MiB</th><th>Peak moving</th></tr></thead><tbody>
${benchmark.stages.map((r,i)=>`<tr><td>${['Day','Dusk','Split screen','Heavy collapse'][i]}</td>${[r.fps,r.seconds,r.cpu_submit_ms,r.gpu_ms,r.process_cores,r.rssMiB,r.peakMiB,r.peakMoving].map(n=>`<td>${n}</td>`).join('')}</tr>`).join('\n')}
</tbody></table></div></section>
${section('building','Buildings',notes.places,placeRun)}
${section('landmark','Landmarks',notes.places,placeRun)}
${section('vehicle','Vehicles',notes.vehicles,carRun)}
${section('clutter','Street objects',notes.clutter,samples.size ? propRun : null)}
<a href="#views">Back to day &amp; dusk ↑</a></body></html>
`;
const links = new Set([...html.matchAll(/(?:href|src)="([^"]+)"/g)].map(m=>m[1]));
for (const link of links) {
  if (link.startsWith('#')) assert(html.includes('id="'+link.slice(1)+'"'),link);
  else if (link !== '../../catalogue.json' && link !== 'report.html' && link !== 'review.html') {
    assert(/^[a-z0-9-]+\.png$/.test(link),link);
    const header = Buffer.alloc(24);
    const fd = fs.openSync(gallery+link,'r');
    try { fs.readSync(fd,header); } finally { fs.closeSync(fd); }
    assert.equal(header.toString('hex',0,8),'89504e470d0a1a0a',link);
    assert(header.readUInt32BE(16)>0 && header.readUInt32BE(20)>0,link);
  }
}
assert.equal([...links].filter(f=>f.endsWith('.png')).length,264);
fs.writeFileSync('catalogue.json',JSON.stringify(catalogue,null,2)+'\n');
fs.writeFileSync(gallery+'index.html',html);
console.log(entries.length,'entries, 264 images validated');
for (const status of new Set(entries.map(x=>x.status))) {
  console.log(status,entries.filter(x=>x.status===status).length);
}
