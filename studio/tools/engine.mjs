// Build and check the engine without getting in anybody's way. Everything is made in
// native/work, so the game being played, Studio and other agents are left alone.
//   node tools/engine.mjs syntax              compile errors only, a few seconds
//   node tools/engine.mjs build               the files as they are in the folder
//   node tools/engine.mjs build --staged      the last commit plus what is staged: what a commit would hold
//   node tools/engine.mjs check people walk   run checks (--map-people, --map-walk), a line for each
//   node tools/engine.mjs check "wreck --quick" --wide=1280 --high=720
//   node tools/engine.mjs log people [words]  the log of the last run of that check
//   node tools/engine.mjs pictures out.png 3 name name ...   the pictures of the last check side by side
//   node tools/engine.mjs speed               a plane into a tower, frames a second (--street for the shops)
//   node tools/engine.mjs list                every check there is
//   add --who=people to any of these          a build, pictures and logs of your own, when two agents share the folder
//   add --from=<folder> to build              a copy of native/ kept elsewhere, to try an edit before it goes in
// Builds and checks take turns whoever asks, so only one is ever running.
import {placeRoutines} from '../routines.mjs'
import {placeWeapons} from '../weapons.mjs'
import {placeHorse} from '../horses.mjs'
import fs from 'node:fs'
import {placeMoves} from '../store.mjs'
import path from 'node:path'
import {fileURLToPath} from 'node:url'
import {spawnSync} from 'node:child_process'
import {PNG} from 'pngjs'
const studio=path.join(path.dirname(fileURLToPath(import.meta.url)),'..'),native=path.join(studio,'native'),work=path.join(native,'work')
const [what,...rest]=process.argv.slice(2),flag=Object.fromEntries(rest.filter(a=>a.startsWith('--')).map(a=>{const [k,v]=a.slice(2).split('=');return [k,v??true]})),plain=rest.filter(a=>!a.startsWith('--'))
const who=/^[a-z]+$/.test(flag.who??'')?'-'+flag.who:'',run=path.join(work,'run'+who),src=path.join(work,'src'+who),logs=path.join(work,'logs'+who),exe='Check'+who
const sh=(file,args,more={})=>spawnSync(file,args,{encoding:'utf8',maxBuffer:1<<28,...more}),stop=why=>{console.error(why);process.exit(1)}
const code=f=>/\.(inc|cpp|h)$/.test(f)
function sources(){
 fs.rmSync(src,{recursive:true,force:true});fs.mkdirSync(src,{recursive:true})
 if(flag.staged){
  const top=sh('git',['rev-parse','--show-toplevel'],{cwd:studio}).stdout.trim(),r=sh('git',['ls-files','-z','--','studio/native/*.inc','studio/native/*.cpp','studio/native/*.h','studio/native/effects'],{cwd:top})
  const out=sh('git',['checkout-index','--prefix='+path.relative(top,path.join(work,'staged')).replaceAll('\\','/')+'/','-f','-z','--stdin'],{cwd:top,input:r.stdout});if(out.status)stop(out.stderr)
  fs.rmSync(src,{recursive:true,force:true});fs.renameSync(path.join(work,'staged/studio/native'),src);fs.rmSync(path.join(work,'staged'),{recursive:true,force:true})
 }else{const from=flag.from?path.resolve(flag.from):native;for(const f of fs.readdirSync(from))if(code(f))fs.copyFileSync(path.join(from,f),path.join(src,f));fs.cpSync(path.join(from,'effects'),path.join(src,'effects'),{recursive:true})}
}
function syntax(){
 const sdk=path.join(process.env.LOCALAPPDATA??'','Android/Sdk/ndk/27.1.12297006/toolchains/llvm/prebuilt/windows-x86_64/bin'),tc=[process.env.BREAKWATER_LLVM_BIN,sdk].find(d=>d&&fs.existsSync(path.join(d,'clang++.exe')));if(!tc)stop('No compiler: see BUILD.md')
 const r=sh(path.join(tc,'clang++.exe'),['--target=x86_64-pc-windows-msvc','-std=c++17','-ffreestanding','-fno-builtin','-fno-exceptions','-fno-rtti','-msse4.1','-ferror-limit=0','-fsyntax-only','breakwater.cpp'],{cwd:native})
 const bad=(r.stderr??'').split('\n').filter(l=>/error/.test(l));console.log(bad.slice(0,40).map(l=>l.slice(0,220)).join('\n')||'No errors');return !r.status
}
function build(){
 const t=Date.now();sources();const r=sh('powershell.exe',['-NoProfile','-ExecutionPolicy','Bypass','-File',path.join(native,'build.ps1'),'-Name',exe,'-Source',src,...(flag.full?[]:['-Quick'])])
 if(r.status){console.log((r.stdout+r.stderr).split('\n').filter(l=>/error/i.test(l)).slice(0,30).join('\n'));stop('Not built')}
 fs.mkdirSync(run,{recursive:true});fs.renameSync(path.join(native,`run/${exe}.exe`),path.join(run,exe+'.exe'));console.log(`Built ${flag.staged?'what is staged':flag.from?'your copy':'the folder as it is'} in ${Math.round((Date.now()-t)/1000)}s`)
}
// The map is nearly a gigabyte, so it is the same file under another name, not a copy.
function data(){
 placeWeapons(run);placeHorse(run);placeMoves(run)
 fs.mkdirSync(path.join(run,'fonts'),{recursive:true});fs.mkdirSync(logs,{recursive:true});const game=path.join(studio,'game'),from=path.join(native,'run')
 const same=(a,b)=>{const x=fs.statSync(a),y=fs.existsSync(b)?fs.statSync(b):null;return y&&x.size===y.size&&x.mtimeMs<=y.mtimeMs}
 const put=(a,b)=>{if(fs.existsSync(a)&&!same(a,b)){fs.rmSync(b,{force:true});fs.copyFileSync(a,b)}}
 for(const f of ['boats.bin','coach.bin','screens.bin','people.bin','horse.bin',...fs.readdirSync(path.join(from,'fonts')).map(f=>'fonts/'+f)])put(path.join(from,f),path.join(run,f))
 if(!fs.existsSync(path.join(game,'map.bwworld')))stop('No map yet: node tools/make-game.mjs "British map"')
 for(const f of fs.readdirSync(game))if(/^map-|^new-planes|^breakwater\.game$/.test(f))put(path.join(game,f),path.join(run,f))
 // A map being tried brings its own park.
 const trial=flag['work-map']&&path.join(work,String(flag['work-map']).replace(/\.bwworld$/,'.park'));if(trial&&fs.existsSync(trial))fs.copyFileSync(trial,path.join(run,'map-park.bin'))
 // Where the blast check looks from.
 fs.writeFileSync(path.join(run,'blast.views'),'bang -252 1.8 59 -225 4 61 .6 -232 .6 62 9')
 const source=flag['work-map']?path.join(work,flag['work-map']===true?'shift.bwworld':path.basename(flag['work-map'])):path.join(game,'map.bwworld')
 placeRoutines(run,path.join(studio,"library/routines.json"),source)
 const map=source,mine=path.join(run,'map.bwworld');if(!fs.existsSync(mine)||fs.statSync(mine).ino!==fs.statSync(map).ino){fs.rmSync(mine,{force:true});try{fs.linkSync(map,mine)}catch{fs.copyFileSync(map,mine)}}
}
const playing=()=>/Breakwater\.exe/i.test(sh('tasklist',['/fi','imagename eq Breakwater.exe']).stdout)
// One run at a time, whoever asks: two at once would spoil each other's times and pictures.
const lock=path.join(work,'busy');let held=false
async function turn(){
 for(let i=0;i<600;i++){
  try{fs.mkdirSync(lock);held=true;fs.writeFileSync(path.join(lock,'pid'),String(process.pid));return}catch(e){if(e.code!=='EEXIST')throw e}
  let gone=false;try{process.kill(+fs.readFileSync(path.join(lock,'pid'),'utf8'),0)}catch(e){gone=e.code==='ESRCH'}
  if(gone)fs.rmSync(lock,{recursive:true,force:true});else{if(!i)console.log('Another build or check is running; waiting');await new Promise(r=>setTimeout(r,1000))}
 }stop('Another check has been running for ten minutes')
}
process.on('exit',()=>{if(held)fs.rmSync(lock,{recursive:true,force:true})})
function once(name,options,w,h){
 const log=path.join(run,'profile.log');fs.rmSync(log,{force:true,maxRetries:20,retryDelay:250});const t=Date.now()
 const r=sh('powershell.exe',['-NoProfile','-ExecutionPolicy','Bypass','-File',path.join(native,'Test-Native.ps1'),'-Name',exe,'-Label','check','-Dir',run,'-Options',options,'-Width',String(w),'-Height',String(h)],{timeout:1000*(+flag.limit||300)})
 const text=fs.existsSync(log)?fs.readFileSync(log,'utf8'):'';fs.writeFileSync(path.join(logs,name.replace(/\W.*/,'')+'.log'),text);const lines=text.split(/\r?\n/),bad=lines.filter(l=>/\bFAIL\b|^ERROR/.test(l))
 if(/^Exit 126\s*$/im.test(r.stdout+r.stderr))bad.push('Ended by the runner: under 2 GB of memory or disk was free, or it took seven minutes. Not a fault in the game: run it again with nothing else going on')
 return {ok:r.status===0&&/EXIT complete/.test(text)&&!bad.length,bad,lines,seconds:Math.round((Date.now()-t)/1000)}
}
const option=n=>n.startsWith('--')?n:n==='controller'?'--controller-map':'--map-'+n
async function ready(){if(!fs.existsSync(path.join(run,exe+'.exe')))stop('Build first: node tools/engine.mjs build'+(who&&' --who='+flag.who));if(playing())stop('The game is being played. Do not close it: run checks later.');await turn();data()}

if(what==='syntax')process.exitCode=syntax()?0:1
else if(what==='build'){await turn();build()}
else if(what==='list')console.log([...fs.readFileSync(path.join(native,'breakwater.cpp'),'utf8').matchAll(/opt\("--map-([a-z-]+)"\)/g)].map(m=>m[1]).filter((n,i,a)=>a.indexOf(n)===i).sort().join(' ')+' controller')
else if(what==='check'){
 if(!plain.length)stop('Which? node tools/engine.mjs list');await ready();let failed=0
 for(const c of plain){const [n,...more]=c.split(/\s+/),r=once(n,['--map',option(n),...more].join(' '),+flag.wide||640,+flag.high||360);failed+=!r.ok
  console.log(`${r.ok?'PASS':'FAIL'} ${c} ${r.seconds}s`);if(!r.ok){r.bad.slice(0,8).forEach(l=>console.log('   '+l.slice(0,240)));if(!r.bad.length)console.log('   stopped at: '+(r.lines.filter(Boolean).at(-1)??'nothing written').slice(0,240))}}
 process.exitCode=failed?1:0
}
else if(what==='log'){const w=new RegExp(plain.slice(1).join('|')||'.','i');fs.readFileSync(path.join(logs,plain[0]+'.log'),'utf8').split(/\r?\n/).filter(l=>w.test(l)).slice(-(+flag.last||40)).forEach(l=>console.log(l.slice(0,240)))}
else if(what==='speed'){
 await ready();const r=once('speed','--map --map-speed'+(flag.street?' --street':''),3840,2160),by={}
 for(const l of r.lines){const m=/^FPS (\S+) \d+ fps (\S+) worst (\S+) ms ticks \d+ each (\S+) slowest \S+ picture (\S+)/.exec(l);if(m){const k=by[m[1]]??={n:0,time:0,low:1e9,step:0,pic:0};k.n++;k.time+=1/m[2];k.low=Math.min(k.low,+m[2]);k.step+=+m[4];k.pic+=+m[5]}}
 for(const [n,k] of Object.entries(by))console.log(`${n}: ${Math.round(k.n/k.time)} frames a second, lowest second ${Math.round(k.low)}, step ${(k.step/k.n).toFixed(1)} ms, picture ${(k.pic/k.n).toFixed(1)} ms`);if(!r.ok){console.log(r.bad.join('\n'));process.exitCode=1}
}
else if(what==='pictures'){
 const [out,cols,...names]=plain,im=names.map(n=>{const f=[`bell-${n}.tga`,`${n}.tga`].map(f=>path.join(run,f)).find(fs.existsSync);if(!f)stop('No picture '+n+'. There is: '+fs.readdirSync(run).filter(f=>f.endsWith('.tga')).map(f=>f.replace(/^bell-|\.tga$/g,'')).join(' '));const b=fs.readFileSync(f);return {w:b.readUInt16LE(12),h:b.readUInt16LE(14),b}})
 if(!im.length)stop('Which pictures?');const {w,h}=im[0],c=+cols,p=new PNG({width:w*c,height:h*Math.ceil(im.length/c)})
 im.forEach((m,i)=>{const row=m.b.length>=18+(m.w*3+3&~3)*m.h?m.w*3+3&~3:m.w*3;for(let y=0;y<Math.min(h,m.h);y++)for(let x=0;x<Math.min(w,m.w);x++){const s=18+(m.h-1-y)*row+x*3,o=((Math.floor(i/c)*h+y)*p.width+i%c*w+x)*4;p.data[o]=m.b[s+2];p.data[o+1]=m.b[s+1];p.data[o+2]=m.b[s];p.data[o+3]=255}})
 fs.writeFileSync(path.resolve(out),PNG.sync.write(p));console.log(path.resolve(out))
}
else stop('syntax, build, check, log, pictures, speed or list. See the top of tools/engine.mjs')
