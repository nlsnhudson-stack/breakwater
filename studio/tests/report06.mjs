import fs from 'node:fs'
import {inspect} from '../quality.mjs'
import {compareOriginal} from '../inspect.mjs'
const read=file=>JSON.parse(fs.readFileSync(file,'utf8').replace(/^\uFEFF/,''))
const [pub,terrace,hit,audit]=process.argv.slice(2)
const report=read(audit+'/inspection.json'),path='review/06'
fs.mkdirSync(path,{recursive:true})
const copy=(src,to)=>fs.copyFileSync(src,path+'/'+to)
const log=(src)=>fs.readFileSync(src+'/profile.log','utf8')
const escape=s=>String(s).replaceAll('&','&amp;').replaceAll('<','&lt;').replaceAll('>','&gt;')
const link=(f,text)=>'<a href="06/'+f+'">'+escape(text)+'</a>'
const image=(dir,key,label)=>{
 const out=dir===terrace?'garden-'+key:key
 copy(dir+'/'+key+'.png',out+'.png')
 return '<figure><a href="06/'+out+'.png"><img alt="'+label+'" src="06/'+out+'.png"></a><figcaption>'+label+'</figcaption></figure>'
}
const tours=[pub,terrace].map((dir,i)=>{
 copy(dir+'/profile.log','walk'+i+'.log')
 const rows=[...log(dir).matchAll(/STUDIO WALK index=\d+ ok=(\d+) feet=\S+ error=([\d.]+)/g)]
 const name=i?'Garden studio':'The Fox'
 if(!rows.length||rows.some(row=>row[1]!=='1'))throw Error('Failed route')
 return link('walk'+i+'.log',name+' · '+rows.length+' walks · '+Math.round(Math.max(...rows.map(r=>+r[2]))*1000)+' mm maximum arrival error')
})
const impact=log(hit).match(/STUDIO DAMAGE edits=(\d+) pieces=(\d+)/)
if(!impact||!log(hit).includes('owner=63000 distance='))throw Error('Wrong damage target')
copy(hit+'/profile.log','impact.log')
const projects=['The Fox 06','Victorian terrace 06'].map(name=>{
 const d=read('projects/'+name+'.bwproject'),added=compareOriginal(d)
 if(Object.values(added).some(x=>x.added.length))throw Error(name+' added warnings')
 return {project:d.name,blocks:d.blocks.length,comparison:added,status:inspect(d).status}
})
fs.writeFileSync(path+'/properties.json',JSON.stringify(projects,null,2))
copy(audit+'/inspection.json','inspection.json')
copy('review/tests06.txt','tests.txt')
const links=report.runs.map(({mode,dir},i)=>{
 copy(dir+'/profile.log','test'+i+'.log')
 return link('test'+i+'.log',mode)
})
const frames=report.frames.map(({name,fps,slowestPercent,goal,met})=>'<tr><td>'+name+'</td><td>'+fps.toFixed(2)+'</td><td>'+slowestPercent.toFixed(2)+'</td><td class="'+(met===false?'miss':'')+'">'+(goal??'—')+'</td></tr>').join('')
const page=`<!doctype html><html lang="en"><meta charset="utf-8"><meta name="viewport" content="width=device-width"><title>Architecture · Bell Street</title>
<style>
*{box-sizing:border-box}body{margin:auto;max-width:1220px;font:16px/1.6 'Segoe UI',sans-serif;background:#12191c;color:#e1e9e7;padding:48px 4vw}h1,h2{letter-spacing:-.04em;font-weight:520;line-height:1.1}h1{font-size:clamp(42px,6vw,82px);margin:16px 0 26px}h2{font-size:33px;margin:58px 0 12px}small{color:#86d7bb;font:13px Consolas;letter-spacing:2px}p{max-width:820px;color:#c4cfcd}figure{margin:16px 0}img{width:100%;display:block}figcaption{color:#91aba7;font-size:14px;margin:7px 0}section{display:grid;grid-template-columns:1fr 1fr;gap:18px}a{color:#91dec3;text-underline-offset:4px}table{width:100%;text-align:right;border-collapse:collapse;font-variant-numeric:tabular-nums}td,th{padding:9px;border-bottom:1px solid #354448}td:first-child,th:first-child{text-align:left}th{font-weight:500;color:#91aba7}.miss{color:#ffb086}aside{border-left:3px solid #eab775;padding:6px 18px;background:#242826;margin:28px 0} @media(max-width:700px){section{grid-template-columns:1fr}table{font-size:13px}}
</style>
<small>BREAKWATER STUDIO　/　0.6　/　ARCHITECTURE</small>
<h1>Underneath The Fox</h1>
<p>Bell Street · 20 December 2026. The pub now has ${projects[0].blocks.toLocaleString('en-GB')} editable blocks. Follow the passage around the right end of the bar, cross the landing and turn back under the stairs to reach the cellar.</p>
${image(pub,'tour-3','Cellar · casks, copper runs, kitchen entrance and stocked racks')}
<section>${image(pub,'tour-1','Public bar · oak beams, table settings and pendant lights')}${image(pub,'tour-2','Counter · brass and enamel beer pumps')}${image(pub,'tour-5','Kitchen · extraction, preparation and storage')}${image(pub,'tour-7','Washroom · stalls and sanitary fittings')}${image(pub,'tour-0','Bell Street · retained frontage')}${image(pub,'tour-4','Upper flat · existing accommodation')}</section>
<h2>Plan and section</h2>
<p>Choose Saved → The Fox 06 → Floor plan → Basement. The slab cuts both the paving and the deep fill in the private engine. Utility runs are physical geometry. They have no live electrical or plumbing simulation.</p>
${image('review','Fox-plan','Editor capture · cellar floor and clipped 3D view')}
<h2>A second property</h2>
<p>The Victorian terrace retains its existing layout. Its rear workshop reuses the same structural, opening, roof, service and cabinet tools.</p>
<section>${image(terrace,'tour-0','Garden studio · tiled roof, gutters and sash')}${image(terrace,'tour-1','Workshop interior · galley run and overhead lights')}</section>
<h2>Access and destruction</h2>
<p>${report.access}. ${tours.join(' · ')}. These scripted segments include separate starting positions. They test the sampled paths using native player collision.</p>
<section>${image(hit,'studio','Before the impact')}${image(hit,'damage','After impact · '+impact[2]+' debris pieces')}</section>
<p>${link('impact.log','Owner 63000 · native damage log')} · ${link('properties.json','Property comparisons')} · ${link('tests.txt','Automated tests')}</p>
<h2>4K combined street</h2>
<p>Measured in the private engine. The slowest column shows the average frame rate of the slowest 1% of frames. A dash indicates no target for that stage.</p>
<aside>${escape(report.status)} · ${escape(report.failed.join(' · ')||'No failed native tests or performance targets')}. ${escape(report.geometry.warnings.join(' · '))}. Neither property adds new disconnected, duplicate or sub-5 mm pieces in its individual comparison.</aside>
<table><thead><tr><th>Scene</th><th>FPS</th><th>Slowest 1%</th><th>Target</th></tr></thead><tbody>${frames}</tbody></table>
<p>${links.join(' · ')} · ${link('inspection.json','Full inspection record')}</p>
<p>The hedge test measures fuel consumption at tick 164 and checks for complete burnout by tick 360. The unchanged street reached burnout at tick 327. Input and replay checks cover Bell Street. This preview is separate from the playable game.</p>
</html>`
fs.writeFileSync('review/studio06.html',page)
console.log(report.status,report.failed)
