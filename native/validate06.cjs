const fs=require('fs'),vm=require('vm'),assert=require('assert/strict')
const root='../../outputs/NativeLondon06/'
const html=fs.readFileSync(root+'Review.html','utf8')
const read=name=>fs.readFileSync(root+name,'utf8').trim()
const ctx=new Proxy({},{get:(o,k)=>o[k]||function(...args){assert(!args.some(v=>typeof v==='number'&&!Number.isFinite(v)))}})
const id={oldLink:{},newLink:{},old:{},new:{},moment:{},set:{value:0},when:{value:7},prev:{},next:{},
 plot:{clientWidth:992,clientHeight:242,getContext:()=>ctx},readout:{},sample:{value:0},route:{value:'v6Five'}}
const doc={getElementById:k=>id[k]},globals={devicePixelRatio:1,document:doc,window:{addEventListener(){}}}
const scripts=Array.from(html.matchAll(/<script>([\s\S]*?)<\/script>/g))
assert.equal(scripts.length,2)
const sandbox=vm.createContext(globals)
for(const [,src] of scripts)vm.runInContext(src,sandbox)
let pairs=0
for(let k=0;k<4;k++){
 id.set.value=k;id.set.onchange()
 for(let i=0;i<=id.when.max;i++){
  id.when.value=i;id.when.oninput()
  for(let key of ['oldLink','newLink'])assert(fs.existsSync(root+id[key].href))
  for(let key of ['old','new'])assert(fs.existsSync(root+id[key].src))
  assert(!/undefined|NaN/.test(id.moment.textContent))
  pairs++
 }
 id.next.onclick();assert.equal(id.when.value,id.when.max)
 id.prev.onclick();assert.equal(id.when.value,id.when.max-1)
}
assert.equal(pairs,64)
let traces=0
for(const [,key] of html.matchAll(/<option value="([^"]+)"/g)){
 if(!key.startsWith('v6'))continue
 id.route.value=key;id.route.onchange()
 assert(id.sample.max>0)
 for(const pixel of [0,520,991]){
  id.plot.onpointermove({offsetX:pixel})
  assert(!/NaN|Infinity|undefined/.test(id.readout.textContent))
 }
 traces++
}
assert.equal(traces,18)
for(const [,key] of html.replace(/<script>[\s\S]*?<\/script>/g,'').matchAll(/(?:href|src|poster)="([^"]+)"/g)){
 if(key[0]==='#')assert(html.includes('id="'+key.slice(1)+'"'),key)
 else assert(fs.existsSync(root+key),key)
}
for(const dir of ['frames','before']){
 let images=fs.readdirSync(root+dir).filter(x=>x.endsWith('.png'))
 for(let f of images){
  const fd=fs.openSync(root+dir+'/'+f,'r'),b=Buffer.alloc(24)
  assert.equal(fs.readSync(fd,b,0,24,0),24);fs.closeSync(fd)
  assert.equal(b.readUInt32BE(16),3840);assert.equal(b.readUInt32BE(20),2160)
 }
 console.log(dir,images.length,'UHD verified')
}
const m=read('traces/decode-Flight.log')
assert.match(m,/Video: h264.*1920x1080.*30 fps/)
assert.match(m,/Audio: aac.*48000 Hz, stereo/)
assert.match(m,/frame=\s*240\s/)
assert.match(m,/time=00:00:08.00/)
const decode=read('traces/decode-Highlights.log')
assert.match(decode,/Video: h264.*1920x1080.*30 fps/)
assert.match(decode,/Audio: aac.*48000 Hz, stereo/)
assert.match(decode,/frame=\s*582\s/)
assert.match(decode,/time=00:00:19.40/)
const frames=(name)=>read('traces/'+name+'.log').split(/\r?\n/).filter(x=>x.startsWith('MATCH ')&&x.includes('eye=')).map(x=>x.split(' rows=')[0])
assert.deepEqual(frames('ref6Matched'),frames('v6Matched'))
assert.equal(frames('v6Matched').length,19)
const {run,stats}=JSON.parse(read('results.json'))
for(let r of run.filter(x=>x.label.startsWith('v6'))){
 const rows=read('traces/'+r.label+'.csv').split(/\r?\n/).slice(1)
 assert.equal(rows.length,r.frames)
 let seconds=0,lastTick=0
 for(const row of rows){
  const x=row.split(',').slice(1).map(Number)
  assert(x.every(Number.isFinite))
  assert.equal(x[9],x[10]+lastTick)
  lastTick=x[9];seconds+=x[1]*.001
 }
 assert(Math.abs(seconds-r.wall_s)<.01)
 assert(Math.abs(r.wall_s-r.sim_s)<.35)
 assert(stats.some(x=>x.label===r.label&&x.section==='all'&&Math.abs(x.fps-r.frames/seconds)<.1))
}
console.log('64 paired views, 18 timing selectors, presentation intervals, fixed ticks, file links and complete sound/video decode verified.')
