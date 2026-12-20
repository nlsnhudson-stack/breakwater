
'use strict';
const fs=require('node:fs'), path=require('node:path'), assert=require('node:assert/strict');
const crypto=require('node:crypto');
process.chdir(path.join(__dirname,'..'));
const gallery='screenshots/Kingshaven/',dir='native/traces/';
const read=f=>fs.readFileSync(f,'utf8').replaceAll('\r','');
const cat=JSON.parse(read('catalogue.json')),archive=require('./haven-baseline.json');
const exe='native/run/Breakwater-London.exe';
const sha=crypto.createHash('sha256').update(fs.readFileSync(exe)).digest('hex').toUpperCase();
const log=k=>read(dir+'kh-'+k+'.log');
const lines=(k,prefix)=>(archive.runs[k]||log(k).split('\n')).filter(s=>s.startsWith(prefix+' '));
const parse=row=>Object.fromEntries([...row.matchAll(/(\w+)=([^ ]+)/g)].map(([,k,v])=>[k,v]));
const fields=(k,p)=>parse(lines(k,p)[0]);
const number=n=>Number(n).toLocaleString('en-GB');
const perf=k=>lines(k,'BELL PERF').map(parse);
const ship=k=>lines(k,'BOAT RENDER').map(s=>({name:s.split(' ')[2],...parse(s)}));
const times=k=>{
 const values={};
 for(const line of read(dir+'kh-'+k+'.csv').trim().split('\n').slice(1)){
  const [name,,time]=line.split(',');
  (values[name]??=[]).push(+time);
 }
 for(const frames of Object.values(values))frames.sort((a,b)=>a-b);
 return values;
};
const trials=fs.readdirSync(dir).filter(x=>x.startsWith('kh-')&&x.endsWith('.sha')&&read(dir+x).trim()===sha);
assert.equal(trials.length,55,'Install the tested build and complete Verify-Kingshaven first');
assert.equal(cat.entries.length,122);assert.equal(cat.supplement.length,13);
const links=new Set();
function picture(file,title){
 const f=file+'.png';
 if(file.startsWith('before-rework/')&&!fs.existsSync(gallery+f))return '<p>'+title+' · historical image unavailable in this checkout</p>';
 assert(fs.existsSync(gallery+f),f);links.add(f);
 return `<figure><a href="${f}"><img src="${f}" alt="${title}" loading="lazy"></a><figcaption>${title}</figcaption></figure>`;
}
function grid(...items){return '<div class="grid">'+items.map(([f,t])=>picture(f,t)).join('')+'</div>'}
function pair(f,label,before='before-rework/'+f){
 return grid([before,label+' · before'],[f,label+' · revised']);
}
function table(head,body){
 return `<div class="scroll"><table><thead><tr>${head.map(k=>'<th scope="col">'+k+'</th>').join('')}</tr></thead><tbody>${body.map(row=>'<tr>'+row.map(x=>'<td>'+x+'</td>').join('')+'</tr>').join('')}</tbody></table></div>`;
}
function compare(a,b){
 const old=perf(a),next=perf(b);
 return table(['View','FPS','CPU submit ms','GPU ms','Process cores','Peak MiB','Peak moving'],
 next.map(x=>{const y=old.find(v=>v.stage===x.stage);return [x.stage,...['fps','cpu_submit_ms','gpu_ms','process_cores','peakMiB','peakMoving'].map(k=>y[k]+' → '+x[k])]}));
}
function timed(k){
 const t=times(k);
 return table(['View','FPS','Median ms','P99 ms','Worst ms','Frames over 16.67 ms','Frames'],perf(k).map(r=>{
  const v=t[r.stage];assert.equal(v.length,+r.frames);
  return [r.stage,r.fps,v[Math.floor(v.length/2)].toFixed(2),v[Math.ceil(v.length*.99)-1].toFixed(2),v.at(-1).toFixed(2),v.filter(x=>x>16.667).length,v.length];
 }));
}
const partial=fields('partial','HAVEN PARTIAL');
const boats=[...ship('boating'),...ship('sailing')];
const oldWater=ship('waves-before'),newWater=ship('waves-after');
const districts=perf('districts'),slowest=districts.reduce((a,b)=>+a.fps<+b.fps?a:b);
const gate=fields('boroughs','LONDON COURTS');
const c=fields('boroughs','LONDON INFILL'),d=fields('boroughs','LONDON DRESS');
const w=fields('boroughs','LONDON WHARVES'),s=fields('boroughs','LONDON STACKS');
const regent=cat.supplement[0].evidence.test;
const metrics=fs.existsSync(gallery+'audio/metrics.json')?JSON.parse(read(gallery+'audio/metrics.json')):[];
const panels=cat.supplement.filter(x=>x.type==='vessel');
const gallerySection=(title,list)=>`<details open><summary>${title}</summary>${list.map(x=>pair(...x)).join('')}</details>`;
const html=`<!doctype html><html lang="en-GB"><meta charset="utf-8"><meta name="viewport" content="width=device-width, initial-scale=1">
<title>Breakwater · London and Kingshaven</title>
<style>
:root{color-scheme:dark;--ink:#ecf3f1;--gold:#ffc67a;--blue:#92dbdc;--line:#344954}
*{box-sizing:border-box}body{margin:0;background:#0b1822;color:var(--ink);font:16px/1.55 system-ui,sans-serif}
main,header,nav{max-width:1280px;margin:auto;padding:1rem 4vw}header{padding-top:3rem}h1,h2,summary{line-height:1.1;letter-spacing:-.035em}h1{font-size:clamp(2.4rem,6vw,4.9rem);margin:.4em 0}h2{font-size:clamp(1.9rem,3.5vw,2.7rem);margin-top:2em}small,figcaption{color:#b2c7cc}small{overflow-wrap:anywhere}strong,summary,td:nth-child(2){color:var(--gold)}p{max-width:80ch}nav{display:flex;flex-wrap:wrap;gap:1rem;border-block:1px solid var(--line)}a{color:var(--blue);text-underline-offset:.22em}
.grid{display:grid;grid-template-columns:repeat(2,1fr);gap:1.1rem;margin:1.25rem 0}figure{margin:0}img{width:100%;height:auto;display:block;aspect-ratio:16/9;object-fit:contain;background:#10232d}figcaption{font-size:.9rem;padding:.55em 0}.scroll{overflow:auto}table{border-collapse:collapse;width:100%;white-space:nowrap;font-size:.91rem;font-variant-numeric:tabular-nums}
td,th{padding:.6rem .7rem;border-bottom:1px solid var(--line);text-align:right}td:first-child,th:first-child{text-align:left}th{color:#bed0dc}tr:hover{background:#183442}summary{font-size:1.32rem;padding:.9em 0;cursor:pointer}code{color:#f9d39e}details{border-top:1px solid var(--line);margin-top:1rem}audio{height:2rem;max-width:100%}label{display:grid;gap:.35rem}
@media(max-width:740px){.grid{grid-template-columns:1fr}body{font-size:15px}}
</style>
<header id="top"><strong>BREAKWATER &nbsp; / &nbsp; BUILD REVIEW</strong><h1>London &amp; Kingshaven</h1>
<p>55 headless trials · ${number(cat.entries.length)} catalogue samples · 9 vessel classes · 3 Thames quays</p>
<small>AMD Radeon RX 9070 XT · 3840 × 2160 · High particles · SHA-256 ${sha}</small></header>
<nav><a href="#london">London</a><a href="#haven">Kingshaven</a><a href="#water">Boats</a><a href="#road">Cars &amp; sound</a><a href="#engine">Engine</a><a href="#controls">Play</a><a href="index.html">Catalogue</a><a href="report.html">Full results</a></nav>
<main><p>Previews travel with this review. Open a capture for its full local PNG. All images are direct game captures except the two map surveys. Average frame rates describe these specific runs. The timing tables include the long frames.</p>
<h2 id="london">London on the original streets</h2>
<p>${number(d.buildings)} existing buildings gained brick or stone detailing, with ${number(d.windows)} window groups and ${number(d.interior)} extra interior pieces. The ${number(fields('boroughs','LONDON EXTENSION').first)} existing rows and existing landmark positions stay in place. The additions include ${c.plots} new plots across all four quadrants, with ${c.houses} houses, ${c.shops} shops and one cinema. Landmark façades, glass towers and existing named businesses keep their original designs.</p>
${grid(['london-cinema','The Regent · day'],['london-cinema-dusk','The Regent · dusk'],['london-screen','Tide at Seven · 171 seats'],['london-sweet-bar','Regent sweet counter'],['london-screen-dusk','Auditorium at dusk'],['london-cinema-break','Regent during the collapse'])}
<p>The new picture palace has ticket desks, a sweet bar, a projection room, illuminated lettering and three banks of seats. The entrance and collapse test changed ${number(regent.changed)} rows, peaking at ${regent.peak} moving pieces. Its short 36-frame intact probe measured ${regent.fps} FPS at 1080p.</p>
<p>Across the estates, ${gate.play} playgrounds, ${gate.hoops} ball courts, ${gate.parking} parking areas, ${gate.trees} pairs of trees, ${gate.gardens} gardens, ${gate.shelters} cycle shelters and ${number(gate.seats)} seats occupy clear areas. Of ${number(s.house)} decorative chimney groups, ${number(s.supported)} now attach to physical roof panels. The rest had no suitable roof surface. The survey excluded plots or furniture that obstructed traffic, pedestrian routes or doors.</p>
${grid(['london-borough-0','North-west'],['london-borough-1','North-east'],['london-borough-2','South-west'],['london-borough-3','South-east'],['london-court-0','Play court'],['london-court-1','Ball court'],['london-house','Residential entrance'],['london-shop','Shopfront'])}
${gallerySection('Same camera · London',[['london-brick','Terrace','london-before-brick'],['london-stone','Stone detailing','london-before-stone'],['london-wharf','Warehouse windows','london-before-wharf'],['london-westminster','Westminster','london-before-westminster'],['london-park','Waterside path','london-before-park'],['london-split','Waterloo and Westminster'],['london-collapse','Five-tower collapse']])}
<p>Four seconds per stage. Left values use the legacy boroughs option on this executable. Right values include the London additions. CPU submission and GPU rendering overlap. The two timings must not be added.</p>
${compare('london-old','london')}${timed('london')}
<h2 id="haven">Kingshaven and the Aven</h2>
<p>16,247 plots and 15 landmarks. Six parishes gained 308 plots and the Strand gained 50. The survey reached 21 of 21 main road anchors in one component. This checks the connected through routes. Individual courts can have pedestrian access only. Existing arterial roads, some terrace rows and rail sections retain straight runs.</p>
${grid(['layout','Whole playable map'],['centre','Central land use'],['city-day','Exchange quarter · day'],['city-dusk','Exchange quarter · dusk'],['parade-day','High Street'],['homes-day','Inner suburbs'],['castle-fell','Redcliff Castle on the hill'],['market-town','Market town'],['alder-farm','Farm tracks'],['strand','Fishing quay and kiosks'])}
${gallerySection('Same camera · Kingshaven',[['city-day','Skyline'],['airport-day','Airport'],['dockyard-day','Crown Docks'],['pier-day','Pier and beachfront'],['dunley','Dunley']])}
<details><summary>Façade details and whole sites</summary><p>The earlier camera favoured the entrance and cropped some rooflines. The release capture includes the complete site. For the cathedral, museum and market hall this includes the forecourt and uses a wide lens. The extra close-ups below are from the preceding test build.</p>
${[ [10,'Nelson House'],[11,'The Quays'],[25,'Hart & Co'],[26,'Atlantic'],[27,'One Kingsway'],[28,'Royal Hotel'],[42,'St Cuthbert’s'],[51,'Buttermarket'],[53,'Maritime Museum'] ].map(([n,title])=>grid(['before-rework/place-'+n,title+' · detail'],['place-'+n,title+' · full site'])).join('')}</details>
<p>Six-second runs compare the previous release ${archive.revision} and the installed build. This comparison includes multiple changes. Among ${districts.length} separate three-second runs the lowest average was ${slowest.fps} FPS in <b>${slowest.stage}</b>. The <a href="report.html">detailed results</a> list every district and the renderer switches.</p>
${compare('before-rework/kh-4k','4k')}${timed('4k')}
`;
const remainder=`<h2 id="water">River and sea</h2>
<p>Twenty Aven and twelve coastal routes, plus four offshore vessels, make up the 36 Kingshaven craft. London has 66 scheduled vessels and three new berths. The nine accessible classes share steering, impact and flood behaviour. Scheduled craft follow their routes cheaply. A released or damaged vessel keeps its physical state even when out of view. Bilge compartments calculate ingress and trim. The model does not simulate every litre of water in every room.</p>
${grid(['thames-day','London river traffic · day'],['thames-dusk','London river traffic · dusk'],['boat-6','Ocean liner'],['boat-7','Cargo ship'],['boat-8','Trawler'],['boat-8-helm','Wheelhouse'])}
${gallerySection('Working Thames quays',[['london-quay-0','Fish market'],['london-quay-1','Freight terminal'],['london-quay-2','Passenger terminal']])}
<p>The three new quays contain ${number(w.rows)} pieces. Two service approaches join the existing verge without moving London streets. All three vessels passed release, steering, disembarkation, reboarding and six deck stops. The Thames crossing trial recorded ${number(fields('thames','THAMES SWEEP').shift)} m combined correction. The extra between-tick test covers intact boats with limited rotation. Split and heavily damaged hulls still use discrete panel checks.</p>
${table(['Vessel','Mass (t)','Rated speed (m/s)','Test sinking (s)','Flooded fraction','Stern lift (m)'],panels.map(x=>{const t=x.evidence;return [x.name,number(t.motion.mass),t.motion.max,t.water.time,t.water.water,t.stern?.height||'—']}))}
<p>These are fixed damage trials. Breach size and position affect the result. In separate break-up tests the liner split at ${panels[6].evidence.fracture.time} s and the freighter at ${panels[7].evidence.fracture.time} s. The trawler can list and sink.</p>
${grid(['boat-6-flood','Flooding and list'],['boat-6-break','Liner separation'],['boat-7-break','Cargo ship · stern up'],['boat-8-hit','Trawler · damaged panels'])}
${panels.slice(6).map(x=>'<details><summary>'+x.name+' · six stops</summary>'+grid(...Object.entries(x.evidence.images).filter(([name])=>!['Hull','Helm','Flood','Break','Thames'].includes(name)).map(([name,file])=>[file.slice(gallery.length,-4),name]))+'</details>').join('')}
<p>Separate ship views at 4K. Each frame includes a simulation tick and waits for GPU completion. The first pair of columns isolates the water and shadow refinements on the earlier development build. The last three report the installed build. Identical viewpoints can vary between runs.</p>
${table(['Scene','Before FPS','Revised FPS','Final FPS','Max ms','Over 16.67 ms'],boats.map(r=>[r.name,oldWater.find(y=>y.name===r.name)?.fps||'—',newWater.find(y=>y.name===r.name)?.fps||'—',r.fps,r.peak_ms,r.slow]))}
${pair('boat-6-hit','Water surface at the liner')}
<h2 id="road">Roads, aircraft and sound</h2>
<p>Kept the existing vehicle models. The underbody and detached components now use surviving geometry. A 14.5 cm test obstruction previously cost 12.37% of speed at 6 m/s and could stop a crawl. It now clears the chassis. A 40.5 cm obstruction still registers damage. Across 229 slots the sweep recorded no false drag on 34,609 clearance probes and no misses on 55,404 genuine contacts. Replay agreed on 57,562 probes. Mixed rubble piles can still behave differently.</p>
${grid(['plough-approach','Approach'],['plough-contact','First contact'],['plough-pub','Façade contact'],['plough-reverse','Reverse'],['air-damage-close','Aircraft cabin breach'],['air-flex','Banked flight'])}
<p>Six material sound families, drivetrain, weather, collapse, aircraft and marine sound layers. The eight offline recordings total 108.52 s with no full-scale samples. The 4× interpolated peak was −2.51 dBFS. These checks do not establish subjective cinema quality on the player’s speakers.</p>
<div class="grid">${metrics.map(m=>'<label>'+m.file.split('.')[0]+' · '+m.seconds+' s<audio controls preload="none" src="audio/'+m.file+'"></audio></label>').join('')}</div>
<h2 id="engine">What changed in the engine</h2>
<p>Kept Bell Street’s sun, dusk, material palette, ambient occlusion, bevels, fire, damage and save paths. Reduced distant water noise and unnecessary shadow work, and spread local area lights across visible sources. The short lighting comparison below includes GPU and memory costs. Small changes in these timings can be normal run-to-run variation.</p>
${compare('light-before','light-after')}
${grid(['airport-dusk','Terminal at dusk'],['port-dusk','Crown Docks at dusk'],['dusk-inside-14','Bakery at dusk'],['dusk-inside-20','Restaurant at dusk'])}
<p>The contact cache and local bearing checks predated the map pass. The test disables and then restores the cache on the same build. Both runs use the plain release transition.</p>
${compare('raw','cache')}${grid(['before/settled','Uncached settlement'],['cache-settled','Cached settlement'])}
<p>In the pub corner trial, ${partial.posts_intact} of ${partial.upper_posts} upper posts remained intact, including all ${partial.far_posts} on the far side. ${partial.settled_upper} upper fragments settled. The adjacent shop had ${partial.next_changed} changed rows. The standard transition adds three dust events and a second shear cue.</p>
${compare('corner-old','corner')}${pair('partial-during','Bearing failure','before/partial-during')}
<p><a href="report.html#comparisons">Full paired renderer tests</a> include greedy merging, compute culling, streamed pages, persistent uploads and underground visibility. The short samples do not imply that every optimisation speeds up every view.</p>
<h2 id="controls">Starting points and controls</h2>
${grid(['choose-kingshaven','Kingshaven · 15 starts'],['choose-london','London · on foot or at the helm'],['start-runway','Pilot runway jet'],['boats-menu','M → Spawn and test → Boats'])}
<p>While playing, use <b>M</b> to travel, <b>V</b> to board or leave the helm, <b>C</b> for the helm view and <b>G</b> to move between furnished deck stops on the three large models. Use <b>Esc</b> for pause, <b>Z</b> for Sandbox and <b>F5</b> for the tool wheel. Use <b>Ctrl+F5</b> to save and <b>F9</b> to load. Map saves are separate. Travel ends the current live replay.</p>
${pair('settings','Settings')}${pair('pause-split','Two-player pause')}${pair('kit-split','Two-player reticles')}
${grid(['kit-13-active','Tide Bell · three timed waves'],['kit-14-active','Prism · six petals'],['santa-biplane','Existing Santa encounter'],['santa-wing','Aircraft damage check'])}
<h2>Save compatibility</h2>
<p>The 55 checks cover current saves. In a separate migration check a 154-tick London tower collapse from <code>9db0668</code> opened with the new buildings, but the final physics digest changed from <code>e5fa8259</code> to <code>de23c25c</code>. The old scene matched when the extra geometry was disabled. A fresh save on the updated map matched after a process restart. The previous Kingshaven map identity has changed, so old saves may be rejected.</p>
<p>The two new souvenirs are outdoor arcade effects. The existing Santa sequence was regression-tested. The gallery records sampled views. It does not certify every façade, mixed collision, older save, or sound in the world.</p>
<p><a href="#top">Back to overview</a> · <a href="../../catalogue.json">Manifest</a> · <a href="report.html">Matched tests and traces</a></p></main></html>`;
fs.writeFileSync(gallery+'review.html',html+remainder);
console.log('Review validated',trials.length,'matched trials and',links.size,'distinct captures');
