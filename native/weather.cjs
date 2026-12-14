'use strict'
// Pack the original calibrated London road exposure mask, shelter heights
// and the four decor tiles once. Runtime needs neither Godot nor an image codec.
const fs=require('fs'),z=require('zlib'),path=require('path'),crypto=require('crypto'),assert=require('assert')
const base=path.join(__dirname,'./assets/data')
const read=name=>fs.readFileSync(path.join(base,name))
const exp=JSON.parse(read('streets.json')).exposure, mask=read('london-rain.bin'),land=read('landscape.bin'),png=read('decor.bin')
assert(mask.length===2048**2&&crypto.createHash('sha256').update(mask).digest('hex')===exp.mask)
assert(land.subarray(4,36).toString('hex')===exp.city&&land.subarray(36,68).toString('hex')===exp.streets)
const raster=z.inflateSync(land.subarray(76,76+land.readUInt32LE(68)))
assert(raster.length===4096**2*4)
const shelter=Buffer.alloc(4096**2)
for(let i=0;i<shelter.length;i++)shelter[i]=raster[i*4]
assert(png.readUInt32BE(16)===2048&&png.readUInt32BE(20)===1152&&png[24]===8&&png[25]===6&&png[28]===0)
const chunks=[]
for(let k=8;k<png.length;){
 const n=png.readUInt32BE(k);if(png.toString('ascii',k+4,k+8)==='IDAT')chunks.push(png.subarray(k+8,k+8+n))
 k+=n+12
}
const pixels=z.inflateSync(Buffer.concat(chunks)),pitch=2048*4,rgba=Buffer.alloc(pitch*1152)
assert(pixels.length===(pitch+1)*1152)
for(let y=0;y<1152;y++){
 const offset=y*(pitch+1),mode=pixels[offset]
 assert(mode<=4)
 for(let j=0;j<pitch;j++){
  const i=y*pitch+j,a=j<4?0:rgba[i-4],b=y?rgba[i-pitch]:0,c=y&&j>=4?rgba[i-pitch-4]:0
  const l=Math.abs(b-c),u=Math.abs(a-c),q=Math.abs(a+b-c*2)
  const pred=mode===0?0:mode===1?a:mode===2?b:mode===3?(a+b)>>1:l<=u&&l<=q?a:u<=q?b:c
  rgba[i]=(pixels[offset+1+j]+pred)&255
 }
}
const target=path.join(__dirname,'run/weather.bin'),data=Buffer.concat([mask,shelter,rgba])
if(!fs.existsSync(target)||!data.equals(fs.readFileSync(target)))fs.writeFileSync(target,data)
console.log({exposure:mask.length,shelter:shelter.length,decor:rgba.length,size:data.length})

