const fs=require('fs'),{PNG}=require('pngjs')
let out=new PNG({width:1440,height:900})
let snaps=['Garden-lit','Garden-AO','garden-view-1797747292919/studio','garden-hit-1797747304981/damage','Pub-AO','Garden-inspection'].map(name=>PNG.sync.read(fs.readFileSync('review/'+name+'.png')))
for(let i=0;i<6;i++){
 let p=snaps[i],left=i<2||i===4?.18:0,right=i<2||i===4?.79:1
 for(let y=0;y<300;y++)for(let x=0;x<720;x++){
 const s=4*(Math.floor(p.height*y/300)*p.width+Math.floor(p.width*(left+(right-left)*x/720)))
 out.data.writeUInt32LE(p.data.readUInt32LE(s),4*(x+i%2*720+(y+300*Math.floor(i/2))*1440))
 }}
let diff=0,bright=0
for(let j=0;j<snaps[0].data.length;j+=4){
 const x=j/4%snaps[0].width/snaps[0].width,y=j/4/snaps[0].width/snaps[0].height
 if(x<.22||x>.76||y<.24||y>.8)continue
 const delta=snaps[0].data[j]-snaps[1].data[j];if(delta>=3)diff++;if(delta<0)bright++
}
console.log({diff,bright});if(diff<500)throw Error('No visible AO response')
fs.writeFileSync('review/release05.png',PNG.sync.write(out))
