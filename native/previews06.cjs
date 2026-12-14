// Decode each full-size capture. Only the report previews are resized.
const fs=require('fs'),assert=require('assert/strict'),{spawnSync}=require('child_process')
const root='../../outputs/NativeLondon06'
const ff='C:/Users/Camp/Documents/Codex/2026-11-10/ok-then-nelson-player-on-android/artifacts/firetv-nelson-home/video-tools/imageio_ffmpeg/binaries/ffmpeg-win-x86_64-v9.0.2.exe'
process.chdir(root)
fs.mkdirSync('preview',{recursive:true})
const files=['before','frames'].flatMap(folder=>fs.readdirSync(folder).filter(n=>n.endsWith('.png')).sort().map(n=>folder+'/'+n))
assert.equal(files.length,305)
for(const f of files)assert(/^(before|frames)\/[0-9a-zA-Z_-]+\.png$/.test(f))
const manifest='preview/captures.ffconcat'
fs.writeFileSync(manifest,'ffconcat version 1.0\n'+files.map(file=>"file '../"+file+"'").join('\n')+'\n')
const r=spawnSync(ff,['-nostdin','-hide_banner','-loglevel','error','-xerror','-y','-f','concat','-safe','0','-threads','4','-i',manifest,'-vf','setpts=N/(25*TB),scale=1280:720:flags=lanczos','-fps_mode','passthrough','-threads','4','-q:v','3','preview/%03d.jpg'],{windowsHide:true,stdio:'inherit'})
if(r.error)throw r.error
assert.equal(r.status,0)
const previews={}
assert.equal(fs.readdirSync('preview').filter(f=>f.endsWith('.jpg')).length,files.length)
for(let [i,file] of files.entries()){
 const dest='preview/'+String(i+1).padStart(3,'0')+'.jpg'
 const b=fs.readFileSync(dest)
 assert.equal(b.readUInt16BE(),0xffd8);assert.equal(b.readUInt16BE(b.length-2),0xffd9)
 const start=b.indexOf(Buffer.from([255,192]))
 assert(start>0&&b.readUInt16BE(start+5)===720&&b.readUInt16BE(start+7)===1280,dest)
 previews[file]=dest
}
fs.writeFileSync('preview/index.json',JSON.stringify(previews,null,1))
console.log(files.length+' full PNG decodes and 1280 x 720 previews')

