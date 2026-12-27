// Reference reels are native mixer output. Decode only the selected pair.
const groups={
 'Impacts':['crash-surfaces','collapse','market-blast','rockets','air-crash','contact','materials','shots','spaces','window'],
 'Street':['footsteps','motors','car','siren','rescue','helicopter','quay-rail'],
 'Flight':['a320-cabin','a380-cabin','f35-cockpit','concorde-outside','flight-wind','airport'],
 'Environment':['rain','shelter','park','high-street','coast-fire','panic','panic-quiet','panic-street']
}
function read(path){
 return new Promise((resolve,reject)=>{
  const req=new XMLHttpRequest()
  req.open('GET',path)
  req.responseType='arraybuffer'
  req.onload=()=>resolve(req.response)
  req.onerror=reject
  req.send()
 })
}
export function soundPanel(root,silent=false){
 root.innerHTML=`<div class="audition">
  <div class="row"><select aria-label="Scene"></select><div class="grow"></div>
   <button id="mixOld">A　Previous</button><button id="mixNew">B　Current</button></div>
  <canvas width="1800" height="190"></canvas>
  <input type="range" aria-label="Position" min="0" max="1" step="0.01" value="0">
  <div class="row"><button class="accent" id="mixPlay" disabled>Play</button><button id="mixReset">Restart</button>
  <output>Loading…</output><div class="grow"></div>Volume <input aria-label="Volume" type="range" value="45"></div>
  <p>Looping stereo captures from the game. Switch A and B during playback. Previous captures may include voices.</p>
 </div>`
 const menu=root.querySelector('select'),[old,now,play,reset]=root.querySelectorAll('button')
 const [seek,volume]=root.querySelectorAll('input'),label=root.querySelector('output')
 const canvas=root.querySelector('canvas'),pen=canvas.getContext('2d')
 const ctx=new AudioContext({sampleRate:48000}),master=ctx.createGain()
 master.connect(ctx.destination)
 const gains=[old,now].map(()=>{const g=ctx.createGain();g.connect(master);return g})
 let version=1,epoch=0,clips=[],sources=[],started=0,pos=0,length=0,frame
 for(const [group,names] of Object.entries(groups)){
  const g=document.createElement('optgroup');g.label=group
  for(const name of names)g.append(new Option(name.replaceAll('-',' ').replace(/\b\w/g,c=>c.toUpperCase()),name))
  menu.append(g)
 }
 volume.oninput=()=>master.gain.setTargetAtTime(silent?0:volume.value/100,ctx.currentTime,.008)
 master.gain.value=0;volume.oninput()
 function choose(v){
  version=v
  for(const [i,b] of [old,now].entries()){
   b.classList.toggle('on',i===v);b.setAttribute('aria-pressed',String(i===v))
   gains[i].gain.setTargetAtTime(Number(i===v),ctx.currentTime,.005)
  }
  pen.clearRect(0,0,1800,190)
  if(!length)return
  const samples=clips[v].getChannelData(0)
  pen.fillStyle=v?'#83edd0':'#f4b677'
  for(let i=0;i<900;i++){
   let height=1
   for(let k=Math.floor(i*samples.length/900);k<(i+1)*samples.length/900;k++)height=Math.max(height,94*Math.sqrt(Math.abs(samples[k])))
   pen.fillRect(i*2,95-height,2,2*height)
  }
 }
 function update(){
  if(sources.length)pos=(ctx.currentTime-started)%length
  seek.value=pos
  label.textContent=pos.toFixed(2)+' / '+length.toFixed(2)+' s'
  if(sources.length)frame=setTimeout(update,40)
 }
 function stop(){
  clearTimeout(frame)
  for(const src of sources)src.stop()
  sources=[];play.textContent='Play'
 }
 function start(){
  if(!length)return
  void ctx.resume()
  started=ctx.currentTime-pos
  sources=clips.map((clip,i)=>{
   const src=ctx.createBufferSource()
   src.buffer=clip;src.loop=true;src.loopEnd=length
   src.connect(gains[i]);src.start(started+pos,pos)
   return src
  })
  play.textContent='Pause';update()
 }
 function jump(t){
  if(!length)return
  const playing=sources.length
  stop();pos=t%length
  if(playing)start();else update()
 }
 seek.oninput=()=>jump(Number(seek.value))
 reset.onclick=()=>jump(0)
 play.onclick=()=>sources.length?stop():start()
 old.onclick=()=>choose(0);now.onclick=()=>choose(1)
 menu.onchange=async()=>{
  const id=++epoch
  stop();clips=[];length=pos=0;play.disabled=true;seek.value=0;choose(version)
  label.textContent='Loading…'
  try{
   const pair=await Promise.all(['before','after'].map(async dir=>
    ctx.decodeAudioData(await read('./cache/sound-review/'+dir+'/sound-'+menu.value+'.wav'))))
   if(id!==epoch)return
   clips=pair;seek.max=length=Math.min(...clips.map(x=>x.duration))
   choose(version);update();play.disabled=false
  }catch{if(id===epoch)label.textContent='Missing capture pair in cache/sound-review'}
 }
 root.closest('dialog').addEventListener('close',()=>{epoch++;stop();ctx.close()},{once:true})
 menu.onchange()
}
