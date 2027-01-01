// The fault list. The player presses d-pad left (or F12) in the game; this gives each
// fault a number, shows it to whoever is going to fix it, and remembers what fixed it.
//   node tools/faults.mjs                     take in new ones, list what is open
//   node tools/faults.mjs show F003           everything known about one
//   node tools/faults.mjs look F003           play that moment again and take pictures
//   node tools/faults.mjs add "words"         one the player told you about
//   node tools/faults.mjs say F003 "words"    add to what is known
//   node tools/faults.mjs take F003 --by Codex        you are working on it
//   node tools/faults.mjs solve F003 --by Codex --cause "..." --fix "..." --check "..." [--commit abc1234]
//   node tools/faults.mjs reopen F003 --why "..."     only when it has been seen again
//   node tools/faults.mjs find "helicopter"   has this been fixed before?
import fs from 'node:fs'
import path from 'node:path'
import {fileURLToPath} from 'node:url'
import {spawnSync} from 'node:child_process'
const studio=path.join(path.dirname(fileURLToPath(import.meta.url)),'..')
export const places=(root=studio)=>({list:path.join(root,'faults'),game:path.join(root,'game','faults')})
const today=()=>{const d=new Date(),two=n=>String(n).padStart(2,'0');return `${d.getFullYear()}-${two(d.getMonth()+1)}-${two(d.getDate())}`}
const clean=s=>String(s).replace(/[A-Z]:[\\/]Users[\\/][^\\/\s]+/gi,'(home)').replace(/\s*\n\s*/g,' ').trim()

export function load(list){
 if(!fs.existsSync(list))return []
 return fs.readdirSync(list).filter(n=>/^F\d+$/.test(n)&&fs.existsSync(path.join(list,n,'fault.json'))).map(n=>JSON.parse(fs.readFileSync(path.join(list,n,'fault.json'),'utf8'))).sort((a,b)=>a.number-b.number)
}
function keep(list,f){
 const dir=path.join(list,f.id);fs.mkdirSync(dir,{recursive:true});const to=path.join(dir,'fault.json')
 fs.writeFileSync(to+'.partial',JSON.stringify(f,null,1)+'\n');fs.renameSync(to+'.partial',to);writeList(list)
}
function fresh(list,words,seen={}){
 // Making the folder is what claims the number, so two agents cannot both have it.
 fs.mkdirSync(list,{recursive:true})
 for(let number=Math.max(0,...fs.readdirSync(list).map(n=>+(/^F(\d+)$/.exec(n)?.[1]??0)))+1;;number++){
  const id='F'+String(number).padStart(3,'0');try{fs.mkdirSync(path.join(list,id))}catch(e){if(e.code==='EEXIST')continue;throw e}
  return {id,number,state:'open',seen:today(),words:words?[clean(words)]:[],...seen}
 }
}
export function get(list,id){const want=String(id).toUpperCase(),f=load(list).find(f=>f.id===want||f.number===+want.replace(/^F/,''));if(!f)throw Error('No fault '+id);return f}

// What the game wrote, as far as the list needs it.
export function readReport(text){
 const line=k=>new RegExp('^'+k+': (.*)$','m').exec(text)?.[1]?.trim(),three=s=>s?.match(/-?\d+(\.\d+)?/g)?.slice(0,3).map(Number)
 const at=three(line('looking at')?.startsWith('nothing')?null:line('looking at'))??three(line('camera'))
 return {seen:line('time')?.slice(0,16)??today(),map:line('map'),doing:line('player 1')?.split(' at ')[0],at,camera:line('camera')?.trim().split(/\s+/).map(Number),saved:line('saved game')==='yes'}
}
// Solved ones near the same place, for whoever picks the new one up.
export const alike=(f,all)=>f.at?all.filter(o=>o.id!==f.id&&o.state==='solved'&&o.at&&Math.hypot(...o.at.map((v,i)=>v-f.at[i]))<40).map(o=>o.id):[]

// A picture small enough to look at: the game's own is as large as the screen.
async function picture(from,to){
 const {PNG}=await import('pngjs'),b=fs.readFileSync(from),w=b.readUInt16LE(12),h=b.readUInt16LE(14),stride=w*3+3&~3,row=b.length>=18+stride*h?stride:w*3
 const k=Math.max(1,Math.ceil(w/1920)),W=Math.floor(w/k),H=Math.floor(h/k),p=new PNG({width:W,height:H})
 for(let y=0;y<H;y++)for(let x=0;x<W;x++){let r=0,g=0,l=0;for(let j=0;j<k;j++)for(let i=0;i<k;i++){const o=18+(h-1-(y*k+j))*row+(x*k+i)*3;l+=b[o];g+=b[o+1];r+=b[o+2]}const o=(y*W+x)*4,n=k*k;p.data[o]=r/n;p.data[o+1]=g/n;p.data[o+2]=l/n;p.data[o+3]=255}
 fs.writeFileSync(to,PNG.sync.write(p))
}
export async function takeIn({list,game}){
 const made=[];if(!fs.existsSync(game))return made
 for(const n of fs.readdirSync(game).sort()){
  const from=path.join(game,n),report=path.join(from,'report.txt');if(!fs.existsSync(report))continue
  const text=fs.readFileSync(report,'utf8').replace(/[A-Z]:[\\/]Users[\\/][^\\/\s]+/gi,'(home)')
  // One that was only half taken in last time already has its number.
  let f=load(list).find(f=>f.from===n);if(!f){
   const note=/^Player note: (.*)\r?\n?$/.exec(text.slice(text.lastIndexOf('\nPlayer note: ')+1))?.[1]
   f=fresh(list,note,{from:n,...readReport(text)})
  };const dir=path.join(list,f.id)
  fs.writeFileSync(path.join(dir,'report.txt'),text)
  if(fs.existsSync(path.join(from,'picture.tga')))await picture(path.join(from,'picture.tga'),path.join(dir,'picture.png'))
  if(fs.existsSync(path.join(from,'game.bin')))fs.copyFileSync(path.join(from,'game.bin'),path.join(dir,'game.bin'))
  f.maybe=alike(f,load(list));keep(list,f)
  for(const x of ['report.txt','picture.tga','game.bin'])fs.rmSync(path.join(from,x),{force:true});try{fs.rmdirSync(from)}catch{}
  made.push(f)
 }
 return made
}
export function add(list,words,extra={}){if(!clean(words??''))throw Error('Say what is wrong');const f=fresh(list,words,extra);keep(list,f);return f}
export function say(list,id,words){const f=get(list,id);f.words.push(clean(words));keep(list,f);return f}
export function take(list,id,by){
 const f=get(list,id);if(!by)throw Error('Say who you are: --by Claude or --by Codex');if(f.state==='solved')throw Error(`${f.id} is solved: ${f.solved.at(-1).fix}\nLeave it alone unless it has been seen again; then: reopen ${f.id} --why "..."`)
 if(f.state==="closed")throw Error(f.id+" is closed. Reopen it if seen again.")
 if(f.by&&f.by!==by)throw Error(`${f.by} has been working on ${f.id} since ${f.since}. Pick another, or ask the player.`)
 f.by=by;f.since=today();keep(list,f);return f
}
export function solve(list,id,{by,cause,fix,check,commit}={}){
 const f=get(list,id);if(f.state==='solved')throw Error(f.id+' is already solved')
 if(f.state==="closed")throw Error(f.id+" is closed")
 for(const [k,v] of Object.entries({by,cause,fix,check}))if(!v||v===true||clean(v).length<(k==='by'?2:12))throw Error(`A solved fault needs --${k}: the next agent has only this to go on`)
 ;(f.solved??=[]).push({on:today(),by,cause:clean(cause),fix:clean(fix),check:clean(check),...(commit?{commit}:{})});f.state='solved';delete f.by;delete f.since;keep(list,f);return f
}
export function close(list,id,by,why){
 const f=get(list,id)
 if(f.state!=='open'||!by||!why||why===true||by===true)throw Error('Close an open report with --by and --why')
 if(f.by&&f.by!==by)throw Error(f.id+' belongs to '+f.by)
 f.state='closed'
 f.closed={on:today(),by,why:clean(why)}
 delete f.by;delete f.since
 keep(list,f);return f
}
export function reopen(list,id,why){const f=get(list,id);if(f.state==='open')throw Error(f.id+' is open already');if(!why||why===true)throw Error('Say what was seen: --why "..."');f.state='open';f.words.push('Seen again '+today()+': '+clean(why));keep(list,f);return f}
export const find=(list,words)=>{const w=String(words).toLowerCase().split(/\s+/).filter(Boolean);return load(list).filter(f=>{const t=JSON.stringify([f.words,f.solved,f.doing]).toLowerCase();return w.every(x=>t.includes(x))})}

const title=f=>f.words[0]??`No words yet: ${f.doing??'seen in the game'}, looking at ${f.at?f.at.map(v=>Math.round(v)).join(' ')+' (east, up, south)':'the sky'}`
function writeList(list){
 const all=load(list),open=all.filter(f=>f.state==='open'),done=all.filter(f=>f.state==='solved').reverse(),out=[]
 out.push('# Faults','','Written by `node tools/faults.mjs`, run in `studio`. Do not edit it by hand.','','**Solved faults are finished.** Do not look into, rework or "improve" one unless the player reports it again. Read how a like one was solved before starting on a new one.','',`## Open: ${open.length}`,'')
 for(const f of open){out.push(`- **${f.id}** ${title(f)}${f.by?` *(${f.by} is on it since ${f.since})*`:''}`);for(const w of f.words.slice(1))out.push('  - '+w);if(f.solved)out.push('  - Fixed before, and it came back: '+f.solved.at(-1).fix);if(f.maybe?.length)out.push('  - Same place as solved '+f.maybe.join(', ')+': read that first')}
 if(!open.length)out.push('None.')
 const closed=all.filter(f=>f.state==='closed').reverse()
 if(closed.length){
  out.push('',`## Closed by request: ${closed.length}`,'')
  for(const f of closed)out.push(`### ${f.id} ${title(f)}`,`- ${f.closed.on}, ${f.closed.by}. ${f.closed.why}`,...f.words.slice(1).map(w=>'  - '+w),'')
 }
 out.push('',`## Solved: ${done.length}`,'')
 for(const f of done){const s=f.solved.at(-1);out.push(`### ${f.id} ${title(f)}`,`- Cause: ${s.cause}`,`- Fix: ${s.fix}`,`- Checked with: ${s.check}`,`- ${s.on}, ${s.by}${s.commit?', commit '+s.commit:''}`,'')}
 const to=path.join(list,'FAULTS.md');fs.writeFileSync(to+'.partial',out.join('\n').trimEnd()+'\n');fs.renameSync(to+'.partial',to)
}
// In the folder engine.mjs checks in, with the engine it built last.
function look(list,id){
 const f=get(list,id),dir=path.join(list,f.id),run=path.join(studio,'native/work/run');if(!f.saved||!fs.existsSync(path.join(dir,'game.bin')))throw Error(f.id+' has no saved game; use its report and picture')
 if(!fs.existsSync(path.join(run,'Check.exe')))throw Error('Build first: node tools/engine.mjs build')
 fs.copyFileSync(path.join(dir,'game.bin'),path.join(run,'fault.bin'));fs.writeFileSync(path.join(run,'fault.view'),f.camera.join(' ')+' ')
 const r=spawnSync(process.execPath,[path.join(studio,'tools/engine.mjs'),'check','fault=1','--wide=1280','--high=720'],{encoding:'utf8'});console.log((r.stdout+r.stderr).trim());return {ok:r.status===0,run,dir}
}

if(process.argv[1]&&path.resolve(process.argv[1])===fileURLToPath(import.meta.url)){
 const {list,game}=places(),[what='list',...rest]=process.argv.slice(2),flag={},plain=[]
 const known=/^--(by|cause|fix|check|commit|why)$/
 for(let i=0;i<rest.length;i++)if(known.test(rest[i]))flag[rest[i].slice(2)]=rest[i+1]===undefined||known.test(rest[i+1])?true:rest[++i];else plain.push(rest[i])
 try{
  for(const f of await takeIn({list,game}))console.log('New:',f.id,title(f))
  const brief=f=>console.log(`${f.id} ${f.state}${f.by?' ('+f.by+')':''}  ${title(f)}`)
  if(what==='list'){const all=load(list),open=all.filter(f=>f.state==='open');open.forEach(brief);console.log(`${open.length} open, ${all.filter(f=>f.state==="closed").length} closed, ${all.filter(f=>f.state==="solved").length} solved. Solved ones are finished: faults/FAULTS.md says how.`)}
  else if(what==='show'){const f=get(list,plain[0]),dir=path.join(list,f.id);brief(f);f.words.slice(1).forEach(w=>console.log('  '+w));if(f.state==='closed')console.log(`Closed ${f.closed.on} by ${f.closed.by}: ${f.closed.why}`);f.solved?.forEach(s=>console.log(`Solved ${s.on} by ${s.by}\n  cause: ${s.cause}\n  fix: ${s.fix}\n  checked with: ${s.check}`));if(f.maybe?.length)console.log('Same place as solved',f.maybe.join(', '));const r=path.join(dir,'report.txt');if(fs.existsSync(r))console.log('\n'+fs.readFileSync(r,'utf8'));for(const n of ['picture.png','game.bin'])if(fs.existsSync(path.join(dir,n)))console.log(path.join(dir,n))}
  else if(what==='look'){const {ok,run,dir}=look(list,plain[0]);for(const n of ['then','after','wide']){const p=path.join(run,`bell-fault-${n}.tga`);if(fs.existsSync(p)){await picture(p,path.join(dir,n+'.png'));fs.rmSync(p);console.log(path.join(dir,n+'.png'))}}if(!ok)process.exitCode=1}
  else if(what==='add')brief(add(list,plain.join(' ')))
  else if(what==='say')brief(say(list,plain[0],plain.slice(1).join(' ')))
  else if(what==='take')brief(take(list,plain[0],flag.by))
  else if(what==='solve')brief(solve(list,plain[0],flag))
  else if(what==="close")for(const id of plain)brief(close(list,id,flag.by,flag.why))
  else if(what==='reopen')brief(reopen(list,plain[0],flag.why))
  else if(what==='find'){const r=find(list,plain.join(' '));r.forEach(f=>{brief(f);if(f.solved)console.log('   fix: '+f.solved.at(-1).fix)});if(!r.length)console.log('Nothing like that')}
  else throw Error('No such command: '+what)
 }catch(e){console.error(e.message);process.exitCode=1}
}
