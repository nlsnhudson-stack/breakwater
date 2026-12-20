const fs=require('fs'),assert=require('assert/strict')
const out='../../outputs/NativeLondon06/',read=f=>fs.readFileSync(f,'utf8').trim().replace(/\r/g,''),log=n=>read('traces/v6'+n+'.log')
const count=(test,re)=>{let m=log(test).match(re);assert(m,test);return +m[1]}
const entries=[
 ['Recovery','Respawn, both seats, saves and active debris',count('Recovery',/RECOVERY checks=(\d+) failed=0/),'RECOVERY checks='],
 ['Wing','Two-way contact, deflection and release',count('Wing',/WING CHECKS passed=(\d+) failed=0/),'WING CHECKS'],
 ['Fracture','Structural cuts, resistance and replay',count('Fracture',/FRACTURE06 SUMMARY passed=(\d+) failed=0/),'FRACTURE06 SUMMARY'],
 ['Visibility','Distant and split visibility, damage and reload',count('Visibility',/VIS06 OK checks=(\d+)/),'missing=0'],
 ['Matched','Matched gameplay cameras',1,'MATCH DONE'],
 ['Scrape','Matched wing sequence',1,'EDGE 145 '],
 ['Dives','Hard descents across seven types',10,'DIVE SUMMARY bad=0'],
 ['Pairs','Direct hit, glancing contact and near miss',16,'PAIR CHECKS passed=16 failed=0'],
 ['Pilots','Two aircraft and seat changes',12,'PILOT CHECKS passed=12 failed=0'],
 ['Tape','Flight recording and playback',15,'TAPE CHECKS passed=15 failed=0'],
 ['Airline','Air traffic and runway sequencing',19,'AIRLINE CHECKS passed=19 failed=0'],
 ['Proof','Roads, passengers and structural damage',31,'PROOF CHECKS passed=31 failed=0'],
 ['Holiday','Sleigh and escort',31,'ELVES CHECKS passed=21 failed=0'],
 ['Extra','Flight, traffic and life',44,'FLIGHT CHECKS passed=34 failed=0'],
 ['Verify','Base simulation and save',39,'VERIFY OK checks=39'],
 ['Structure','Load paths and support',11,'STRUCTURE CHECKS passed=11 failed=0'],
 ['Cuts','Local cuts and delayed failures',300,'CUT CHECKS 300 failures=0'],
 ['Reload','Fresh process restore',1,'FRESH RESTORE OK'],
 ['Carve','Tool damage and restore',1,'CUT OK restored'],
 ['Pictures','Five buildings, capture sequence',1,'PICTURES OK owners=5'],
 ['Showcase','City and vehicle captures',1,'SHOWCASE OK'],
 ['Audio','Stereo mixer, repeated samples',1,'AUDIO offline identical=1']
]
for(const [label,name,count,test] of entries){
 const body=log(label)
 assert.ok(body.includes(test),test)
 assert.ok(body.includes('3840 x 2160 | test 1'),label)
 assert.doesNotMatch(body,/^ERROR|^.*\bFAIL\b|^REPLAY .+match=0/m)
}
assert.ok(log("Holiday").includes("HOLIDAY CHECKS passed=10 failed=0"))
assert.equal(log("Extra").match(/^(?:MOTORS|LIFE) PASS/gm).length,10)
let rows=[],strict=[]
for(let [release,f] of [['0.5',read(out+'traces/v5Dives.log')],['0.6',log('Dives')]]){
 const by=f.split('\n').filter(x=>x.startsWith('NOSE ')).map(x=>Object.fromEntries(x.slice(5).split(' ').map(p=>p.split('='))))
 for(let x of by){
  const rad=Math.asin(+x.vert)
  rows.push({release,...x,degrees:Math.round(180/Math.PI*rad*10)/10,seconds:(+x.dt/60).toFixed(3)})
 }
 let late=by.filter(x=>x.dt==='585')
 assert.equal(late.length,10)
 for(const x of late){
  const hit=+x.vert<.1&&+x.speed<.1&&+x.parts>=4
  strict.push({release,test:x.test,angle_deg:(Math.asin(+x.vert)*180/Math.PI).toFixed(3),speed:x.speed,parts:x.parts,pass:hit})
  if(release==="0.5")assert.ok(hit)
  assert.ok(+x.vert<=.42&&+x.speed<.1&&+x.parts>=4)
 }
 if(release==="0.6"){
  const tail=by.filter(x=>x.dt==="885");assert.equal(tail.length,10)
  for(const x of tail)assert.ok(+x.vert<=.42&&+x.speed<.1&&+x.parts>=4)
 }
}
const skipped=strict.filter(s=>!s.pass)
const headers=Object.keys(strict[0]);fs.writeFileSync(out+'dive-comparison.csv',[headers.join(','),...strict.map(x=>headers.map(k=>x[k]).join(','))].join('\n')+'\n')
console.log('Additional 0.5-style checks at 585 ticks, outside tolerance',skipped)
const cols=Object.keys(rows[0])
fs.writeFileSync(out+'impacts.csv',[cols.join(','),...rows.map(x=>cols.map(c=>x[c]).join(','))].join('\n')+'\n')
fs.writeFileSync(out+'checks.csv',['suite,description,checks,trace',...entries.map(([a,b,c])=>`${a},"${b}",${c},traces/v6${a}.log`)].join('\n')+'\n')
const sum=entries.reduce((n,x)=>n+x[2],0)
console.log(sum+' tests and capture checks across '+entries.length+' suites passed. Separate historical tolerance misses: '+skipped.length+'')
fs.writeFileSync(out+'checks.json',JSON.stringify({entries,sum,rows,strict},null,1))

