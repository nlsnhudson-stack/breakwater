const {PNG}=require('pngjs'),fs=require('fs')
const files=process.argv.slice(2),w=610,h=344
let out=new PNG({width:w*2,height:h*Math.ceil(files.length/2)})
files.forEach((file,i)=>{
 let p=PNG.sync.read(fs.readFileSync(file))
 for(let y=0;y<h;y++)for(let x=0;x<w;x++){
 const s=4*(Math.floor(p.height*y/h)*p.width+Math.floor(p.width*x/w))
 out.data.writeUInt32LE(p.data.readUInt32LE(s),4*(x+i%2*w+(y+h*Math.floor(i/2))*w*2))
 }
})
fs.writeFileSync('review/sheet06.png',PNG.sync.write(out))
