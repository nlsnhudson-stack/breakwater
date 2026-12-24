import fs from 'node:fs'
import {PNG} from 'pngjs'
import {inspect,frameStats} from './quality.mjs'
import {run,png,loadBell,catalog,originalOf} from './store.mjs'
import {scene} from './scenes.mjs'
export function comparePixels(a,b){
 if(a.width!==b.width||a.height!==b.height)throw Error('References must use the same resolution')
 let sum=0,changed=0,delta=new PNG({width:a.width,height:a.height})
 for(let i=0;i<a.data.length;i+=4){
 let v=0
 for(let j=0;j<3;j++)v+=Math.abs(a.data[i+j]-b.data[i+j])/3
 if(v>16)changed++
 sum+=v;delta.data[i]=Math.min(255,v*4);delta.data[i+1]=Math.min(255,v*1.7);delta.data[i+2]=Math.min(255,v*.55);delta.data[i+3]=255
 }
 return {delta,mean:+(sum/(a.width*a.height)).toFixed(3),changed:+(changed*100/(a.width*a.height)).toFixed(3)}
}
export function diff(a,b,f){
 const {delta,...metrics}=comparePixels(...[a,b].map(x=>PNG.sync.read(fs.readFileSync(x))))
 fs.writeFileSync(f,PNG.sync.write(delta));return metrics
}
export function compareOriginal(d,current=inspect(d)){
 if(!d.scene&&!d.owner)return null
 const old=d.scene?scene('Original',catalog.filter(c=>d.scene.includes(c.owner)||d.plots?.includes(c.owner)).map(c=>loadBell(c.owner))):originalOf(d)
 const baseline=inspect(old),result={}
 for(let key of ['duplicate','thin','islands']){
 const existing=new Set(baseline.issues[key])
 result[key]={baseline:existing.size,current:current.issues[key].length,added:current.issues[key].filter(id=>!existing.has(id))}
 }
 return result
}
export async function evaluate(d,options={}){
 const folder='review/inspection-'+Date.now()
 fs.mkdirSync(folder)
 const r={dir:folder,document:d.name,geometry:inspect(d,options),pictures:[],runs:[],failed:[]}
 r.comparison=compareOriginal(d,r.geometry)
 fs.writeFileSync(folder+'/source.bwproject',JSON.stringify(d))
 const save=()=>fs.writeFileSync(folder+'/inspection.json',JSON.stringify(r,null,2))
 save()
 const steps=options.steps|| (d.slot==null?['view','rooms','input --studio-local',...(d.owner>=63100?['hit']:[])]:['view','hit',...(d.slot<8?['motors']:[])])
 for(let mode of steps){
 try{
 const test=await run(d,mode,options.camera,'inspect',mode==='bench'?3840:options.width||1600)
 const log=fs.readFileSync(test.dir+'/profile.log','utf8')
 if(!log.includes('EXIT complete'))throw Error('Incomplete native run')
 r.runs.push({mode,dir:test.dir,summary:test.summary})
 if(mode==='rooms'){
 const m=log.match(/BELL ACCESS entrances=(\d+)\/(\d+) stairs=(\d+)\/(\d+)/)
 if(!m||m[1]!==m[2]||m[3]!==m[4])r.failed.push('Access')
 else r.access=m[0]
 for(let key of ['kitchen','bedroom','auditorium','greggs','cafe','barber','chippy','chemist','flat','terrace','library','office']){
 if(log.includes('BELL SHOT '+key+' ')){
 const file=folder+'/'+key+'.png';png(key,file);r.pictures.push(file)
 }}
 }else r.pictures.push(...test.pics)
 if(mode==='hit'&&d.slot==null){
 const target=log.match(/STUDIO TARGET row=(-?\d+) owner=(-?\d+)/),impact=log.match(/STUDIO DAMAGE edits=(\d+) pieces=(\d+)/)
 r.damage={owner:Number(target?.[2]),edits:Number(impact?.[1]),pieces:Number(impact?.[2])}
 if(!r.damage.edits||d.owner&&r.damage.owner!==d.owner)r.failed.push('Target missed or wrong owner')
 }
 if(mode==='bench'){
 r.frames=frameStats(fs.readFileSync(test.dir+'/studio.csv','utf8'),options.targets)
 if(!r.frames.length)r.failed.push('Missing frame data')
 for(let stage of r.frames)if(stage.met===false)r.failed.push(stage.name+' below '+stage.goal+' FPS')
 }
 if(mode==='view'&&options.reference){
 const f=folder+'/difference.png';r.difference=diff(options.reference,test.pics[0],f);r.pictures.push(f)
 if(r.difference.changed>options.maxChange)r.failed.push('Image difference over threshold')
 }
 }catch(e){r.failed.push(mode+' / '+e.message)}
 save()
 }
 r.status=r.failed.length||r.geometry.faults.length?'Blocked':r.geometry.status
 save();return r
}
if(process.argv[1]?.endsWith('inspect.mjs')){
 const d=JSON.parse(fs.readFileSync(process.argv[2],'utf8'))
 const opts=process.argv[3]?JSON.parse(fs.readFileSync(process.argv[3],'utf8')):{}
 const r=await evaluate(d,opts)
 console.log(JSON.stringify({folder:r.dir,status:r.status,access:r.access,damage:r.damage,failed:r.failed,frames:r.frames},null,2))
 if(r.status==='Blocked')process.exitCode=1
}
