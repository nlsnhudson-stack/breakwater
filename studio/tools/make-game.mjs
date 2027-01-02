// Make the game: a folder that runs by itself. Run it again after changing the map, a vehicle or the engine.
//   node tools/make-game.mjs ["Map name"]
//   node tools/make-game.mjs --engine      only the engine and the people; the map and its saved games stay
// Saved games stay in the folder. A save belongs to the exact map it was made
// on, so a changed map starts afresh.
import {placeRoutines} from '../routines.mjs'
import {placeWeapons} from '../weapons.mjs'
import {placeHorse,horseFile} from '../horses.mjs'
import {placePark} from '../parkpack.mjs'
import fs from 'node:fs'
import path from 'node:path'
import v8 from 'node:v8'
import {spawnSync} from 'node:child_process'
import {fileURLToPath} from 'node:url'
import {packMap} from '../mappack.mjs'
import {partCache} from '../partcache.mjs'
import {placeVehicles} from '../fleet.mjs'
import {fillShelves} from '../shipshelf.mjs'
import {listMaps,loadMap,placeMoves} from '../store.mjs'
import {bake} from '../people/bake.mjs'

// A whole region needs more room than Node allows by default, so ask for it.
if(v8.getHeapStatistics().heap_size_limit<9e9){const r=spawnSync(process.execPath,['--max-old-space-size=12000','--max-semi-space-size=128',fileURLToPath(import.meta.url),...process.argv.slice(2)],{stdio:'inherit'});process.exit(r.status??1)}
process.chdir(path.join(path.dirname(fileURLToPath(import.meta.url)),'..'))
const from='native/run',to='game',names=listMaps(),name=process.argv.slice(2).find(a=>!a.startsWith('--'))??(names.includes('First crossroads')?'First crossroads':names[0])
if(!names.includes(name))throw Error('No map called '+name+'. There is: '+names.join(', '))
const engine=path.join(from,'StudioFleet06.exe')
// Shapes of boats and of the street's vehicles, and what is on screens.
const data=['boats.bin','coach.bin','screens.bin']
const fonts=fs.readdirSync(path.join(from,'fonts')).map(f=>'fonts/'+f),only=process.argv.includes('--engine')
for(const f of ['StudioFleet06.exe',...data])if(!fs.existsSync(path.join(from,f)))throw Error('Missing '+path.join(from,f)+'. Run native/build.ps1 first.')
fs.mkdirSync(path.join(to,'fonts'),{recursive:true})
// What earlier versions kept here and the game no longer opens.
for(const f of ['actors.bin','life.bin','planes.bin','streets.bin','terrain.bin','weather.bin','London.log'])fs.rmSync(path.join(to,f),{force:true})
let bytes=0
const put=(source,target)=>{
 const a=fs.statSync(source),old=fs.existsSync(target)?fs.statSync(target):null;bytes+=a.size
 if(old&&old.size===a.size&&old.mtimeMs>=a.mtimeMs)return
 fs.copyFileSync(source,target+'.partial');fs.renameSync(target+'.partial',target)
}
put('native/effects/Credits.md',path.join(to,'Audio-Credits.md'))
put(engine,path.join(to,'Breakwater.exe'))
// Which engine this is, for the reports of the fault key.
{const git=(...a)=>spawnSync('git',a,{encoding:'utf8'}).stdout?.trim()??'',changed=git('status','--porcelain','--untracked-files=no','--','.').split('\n').filter(Boolean).length
 fs.writeFileSync(path.join(to,'built.txt'),`commit ${git('rev-parse','--short','HEAD')||'unknown'}${changed?` and ${changed} changed files`:''}, engine made ${fs.statSync(engine).mtime.toISOString().slice(0,16).replace('T',' ')} UTC\n`)}
await bake(path.join(from,'people.bin'),console.log) // only when the people have changed
placeMoves(from)
placeWeapons(to)
horseFile(console.log);placeHorse(to)
for(const f of [...data,'people.bin','horse.bin','moves.bin','cabin.bin',...fonts])put(path.join(from,f),path.join(to,f))
if(only){console.log('Engine, people and movements put in',path.resolve(to));process.exit(0)}
const kept=partCache();fillShelves();const laid=loadMap(name),{data:world,report}=packMap(laid,{cache:kept});kept.close()
fs.writeFileSync(path.join(to,'map.bwworld.partial'),world);fs.renameSync(path.join(to,'map.bwworld.partial'),path.join(to,'map.bwworld'));bytes+=world.length
placeRoutines(to)
placePark(to,laid)
placeVehicles(to)
fs.writeFileSync(path.join(to,'breakwater.game'),name+'\n')
console.log('Made',path.resolve(to),'from',JSON.stringify(name),'-',Math.round(bytes/1e6),'MB',report?JSON.stringify(report).slice(0,200):'')
// The game's own icon, drawn from the mark on its menus.
{
 const {PNG}=await import('pngjs'),n=256,p=new PNG({width:n,height:n}),k=n/64
 const at=(x,y)=>{
  const r=11,cx=Math.min(Math.max(x,r),64-r),cy=Math.min(Math.max(y,r),64-r);if((x-cx)**2+(y-cy)**2>r*r)return null
  if(y>12&&y<37&&Math.abs(x-32)<8*(y-12)/25&&y<37-4*(1-Math.abs(x-32)/8))return [255,248,233]
  for(const [l,t,q,b,pad] of [[5,20,59,29,10],[18,32,46,40,9],[29,43,35,47,3]])if(y>=t&&y<b){const d=pad*(y-t)/(b-t);if(x>=l+d&&x<q-d)return [255,106,48]}
  return [11,25,37]
 }
 for(let y=0;y<n;y++)for(let x=0;x<n;x++){
  let s=[0,0,0,0];for(let j=0;j<4;j++)for(let i=0;i<4;i++){const c=at((x+(i+.5)/4)/k,(y+(j+.5)/4)/k);if(c){s[0]+=c[0];s[1]+=c[1];s[2]+=c[2];s[3]++}}
  const o=(y*n+x)*4;if(s[3]){for(let c=0;c<3;c++)p.data[o+c]=Math.round(s[c]/s[3]);p.data[o+3]=Math.round(s[3]*255/16)}
 }
 const png=PNG.sync.write(p),head=Buffer.alloc(22);head.writeUInt16LE(1,2);head.writeUInt16LE(1,4);head.writeUInt16LE(1,10);head.writeUInt16LE(32,12);head.writeUInt32LE(png.length,14);head.writeUInt32LE(22,18)
 fs.writeFileSync(path.join(to,'Breakwater.ico'),Buffer.concat([head,png]))
}
