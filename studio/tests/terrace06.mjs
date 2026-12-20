import {loadBell,save,run} from '../store.mjs'
import {transact} from '../model.mjs'
import {pathToFileURL} from 'node:url'
// A freestanding garden studio behind the Victorian terrace. The original
// house and every existing bearing row stay available to the game tests.
export function terrace(){
 const home=loadBell(63021),[x,,z]=home.origin,ops=[]
 function draw(kind,label,a,b,extra={}){
 const rel=([u,v])=>[u-x,v-z]
 ops.push({op:'architecture',kind,part:'Garden studio / '+label,a:rel(a),b:rel(b),base:.15,height:2.65,thickness:.18,...extra})
 }
 draw('Foundation','Foundation',[-24.62,-26.13],[-20.02,-21.09])
 draw('Wall','Back',[-24.53,-26.13],[-24.53,-21.09])
 draw('Brick wall','Courtyard',[-20.11,-26.13],[-20.11,-21.09],{openings:[{offset:-1.14,width:1.24},{offset:.97,width:1.56,sill:.92,clear:1.3}]})
 for(const z of [-26.04,-21.18])draw('Window','End sash',[-24.44,z],[-20.2,z])
 draw('Roof','Slate roof',[-24.62,-26.13],[-20.02,-21.09],{floor:1,base:2.8,height:.92})
 draw('Kitchen','Work counter',[-24.4,-25.9],[-21.34,-25.26])
 draw('Cable','Work lights',[-24.43,-25.76],[-20.2,-25.76],{base:2.762})
 draw('Pipe','Supply',[-24.39,-25.92],[-21.13,-25.92],{base:1.18})
 draw('Fence','Side fence',[-25.16,-20.1],[-19.12,-20.1],{height:1.46,base:-.0275})
 for(const u of [-23.5,-21.33])detail('Light hangers',u,2.8,-23.43,.09,.805,.09,4,'#393937')
 for(const u of [-23.5,-21.33])ops.push({op:'add',p:[u-x,2.72,-23.43-z],s:[1.32,.16,.23],mat:7,color:'#fff0c7',part:'Garden studio / Lighting',lamp:true})
 // A narrow potting bench and a set of terracotta pots along the end sash.
 function detail(label,u,y,v,w,h,d,mat,color){
 ops.push({op:'add',p:[u-x,y+h/2,v-z],s:[w,h,d],color,mat,part:'Garden studio / '+label})
 }
 for(let u of [-23.85,-21])for(let v of [-21.93,-21.48])detail('Potting bench',u,.15,v,.083,.8,.083,6,'#61452e')
 detail('Potting bench',-22.425,.95,-21.705,3.1,.089,.705,6,'#926039')
 for(let i=0;i<5;i++){
 const u=-23.54+i*.54
 detail('Pottery',u,1.039,-21.64,.265,.223,.265,3,'#923f29')
 detail('Pottery',u,1.262,-21.64,.313,.061,.313,3,'#c3794f')
 detail('Compost',u,1.323,-21.64,.269,.013,.269,1,'#362720')
 for(let j=-1;j<=1;j++)detail('Plants',u+j*.082,1.336,-21.64+j*.039,.081,j===0?.249:.147,.105,8,['#758348','#406134','#4a753e'][1+j])
 }
 for(let j=0;j<7;j++)detail('Paving',-19.53,-.028,-25.97+j*.74,.844,.074,.716,0,'#b4ab9a')
 for(let u of [-24.59,-20.05])detail('Downpipes',u,.005,-21.012,.086,2.74,.086,4,'#353d3a')
 const d=transact(home,ops).doc
 d.name='Victorian terrace 06'
 d.tour=[
 {from:[-19.34,2.27,-18.85],to:[-22.3,1.62,-23.8],lens:.68},
 {from:[-20.86,1.66,-21.66],to:[-23.1,1.41,-25.31],lens:.62},
 {from:[-19.51,-.028,-24.75],to:[-22.17,.15,-24.75],walk:true},
 {from:[-22.17,.15,-24.75],to:[-22.17,.15,-22.4],walk:'continue'}]
 return d
}
if(process.argv[1]&&import.meta.url===pathToFileURL(process.argv[1]).href){
 const d=terrace()
 console.log(save(d),d.blocks.length)
 if(process.argv[2])console.log(await run(d,process.argv[2],null,'terrace06',1600))
}
