// Convert the engine's lossless bottom-up BGR captures to standard PNG. No
// colour, framing, denoising or lighting changes. Previews go in traces only.
const fs = require('node:fs')
const path = require('node:path')
const {deflateSync,crc32} = require('node:zlib')
const {availableParallelism}=require('node:os')
const {isMainThread,Worker,workerData}=require('node:worker_threads')
const haven=process.argv.includes('--haven')||(!isMainThread&&workerData.haven)
const root=path.resolve(__dirname,'..'),input=path.join(root,'native',haven?'obj/kingshavenQA':'run')
const out=path.join(root,'screenshots',haven?'Kingshaven':''),review=path.join(root,'native','traces',haven?'kingshaven':'previews')
function chunk(kind,bytes=Buffer.alloc(0)){
 const b=Buffer.alloc(bytes.length+12)
 b.writeUInt32BE(bytes.length);b.write(kind,4);bytes.copy(b,8)
 b.writeUInt32BE(crc32(b.subarray(4,-4)),8+bytes.length)
 return b
}
function convert(file){
 const src=fs.readFileSync(path.join(input,file)),W=src.readUInt16LE(12),H=src.readUInt16LE(14)
 if(src[2]!==2||src[16]!==24||src[17]||src.length!==18+W*H*3)throw Error(file)
 for(const scale of [1,2,4]){
  const w=Math.floor(W/scale),h=Math.floor(H/scale),stride=3*w+1
  const image=Buffer.alloc(stride*h),header=Buffer.alloc(13)
  header.writeUInt32BE(w);header.writeUInt32BE(h,4);header[8]=8;header[9]=2
  for(let y=0;y<h;y++)for(let x=0;x<w;x++){
   let r=0,g=0,b=0
   for(let j=0;j<scale;j++)for(let i=0;i<scale;i++){
    let k=18+3*((H-1-(y*scale+j))*W+x*scale+i)
    b+=src[k];g+=src[k+1];r+=src[k+2]
   }
   let k=y*stride+1+3*x
   image[k]=Math.round(r/(scale*scale));image[k+1]=Math.round(g/(scale*scale));image[k+2]=Math.round(b/(scale*scale))
  }
  let png=Buffer.concat([Buffer.from('89504e470d0a1a0a','hex'),chunk('IHDR',header),chunk('IDAT',deflateSync(image,{level:3})),chunk('IEND')])
  let name=file.slice(5,-4)+'.png'
  fs.writeFileSync(path.join(scale===1?out:review,(scale===1?'':scale+'-')+name),png)
 }
}
if(!isMainThread){workerData.files.forEach(convert)}
else {
 fs.mkdirSync(out,{recursive:true});fs.mkdirSync(review,{recursive:true})
 const files=fs.readdirSync(input).filter(f=>/^bell-[-a-zA-Z0-9]+\.tga$/.test(f)).filter(f=>{
  const dst=path.join(out,f.slice(5,-4)+'.png')
  return !fs.existsSync(dst)||fs.statSync(dst).mtimeMs<fs.statSync(path.join(input,f)).mtimeMs
 })
 const count=Math.min(6,availableParallelism(),files.length)
 for(let i=0;i<count;i++)new Worker(__filename,{workerData:{haven,files:files.filter((_,k)=>k%count===i)}})
 console.log(files.length,haven?'new Kingshaven captures':'new Bell Street captures')
}
