const fs=require('fs'),{PNG}=require('pngjs')
let folders=fs.readdirSync('review')
const pics=['Telephone box','London taxi','Trawler','Atlas 90','Fox','Ocean liner'].map(n=>n+'-Studio.png')
for(let prefix of ['final-hit','check15-hit','check1-hit','check11-hit','check0-view','fixed-1797745825752']){
 let f=folders.filter(n=>n.startsWith(prefix)&&fs.existsSync('review/'+n+'/studio.png')).pop()
 if(f)pics.push(f+'/studio.png',f+'/'+(fs.existsSync('review/'+f+'/damage.png')?'damage':'evening')+'.png')
}
const out=new PNG({width:1200,height:Math.ceil(pics.length/3)*238})
for(let i=0;i<pics.length;i++){
 const p=PNG.sync.read(fs.readFileSync('review/'+pics[i]))
 for(let y=0;y<236;y++)for(let x=0;x<398;x++){
 let j=4*(Math.floor(p.height*y/236)*p.width+Math.floor(p.width*x/398))
 out.data.writeUInt32BE(p.data.readUInt32BE(j),4*((Math.floor(i/3)*238+y)*1200+i%3*400+x))
 }}
fs.writeFileSync('review/contact.png',PNG.sync.write(out))
