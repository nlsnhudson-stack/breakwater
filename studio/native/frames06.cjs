const fs=require('fs'),z=require('zlib')
const {Worker,isMainThread,workerData}=require('node:worker_threads')
if(isMainThread){
 const names=process.argv.slice(2)
 for(let k=0;k<4;k++)new Worker(__filename,{workerData:names.filter((_,i)=>i%4===k)})
}else for(let name of workerData){
 let raw=fs.readFileSync((process.env.ROOT||'run')+'/'+name+'.tga'),w=raw.readUInt16LE(12),h=raw.readUInt16LE(14),res=Number(process.env.SMALL||1),ow=w,oh=h,sw=w=Math.floor(w/res),sh=h=Math.floor(h/res),row=3*w+1,p=Buffer.alloc(row*h)
 if(raw.length!==ow*oh*3+18)throw Error(name)
 for(let y=0;y<h;y++){
  let i=18+3*(oh-1-y*res)*ow,j=y*row+1
  for(let x=0;x<w;x++,i+=3*res){p[j++]=raw[i+2];p[j++]=raw[i+1];p[j++]=raw[i]}
 }
 function chunk(k,b){
 let a=Buffer.alloc(b.length+12);a.writeUInt32BE(b.length);a.write(k,4);b.copy(a,8)
 a.writeUInt32BE(z.crc32(a.subarray(4,a.length-4))>>>0,a.length-4)
 return a
 }
 let hd=Buffer.alloc(13);hd.writeUInt32BE(w);hd.writeUInt32BE(h,4);hd[8]=8;hd[9]=2
 fs.writeFileSync((process.env.DEST||'traces')+'/'+(res>1?'preview-':'')+name+'.png',Buffer.concat([Buffer.from('89504e470d0a1a0a','hex'),chunk('IHDR',hd),chunk('IDAT',z.deflateSync(p,{level:3})),chunk('IEND',Buffer.alloc(0))]))
 console.log(name,w,h)
}

