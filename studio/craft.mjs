// Asset operations shared by the viewport and headless jobs. Dimensions are metres.
import {axes,xyz,add,sub,mul,vector,bounds,bare} from './model.mjs'
export const presets={
 'Oak grain':[6,'#b68653',.7,.01], 'Rust bloom':[4,'#854630',.84,.23], 'Brushed steel':[4,'#92a0a8',.36,.69],
 'Oxidised copper':[4,'#548e83',.51,.34], 'London brick':[3,'#9e4e38',.86,0], 'Yorkshire stone':[0,'#aa987d',.93,0],
 'Enamel':[4,'#17695e',.29,.22], 'Oiled walnut':[6,'#68402b',.48,0], 'Safety glass':[5,'#8badb7',.12,.05],
 'Rubber trim':[7,'#23252a',.89,0], 'Porcelain':[7,'#f2eadc',.21,0]
}
export const forms={'Sash window':[1.25,1.65,.17],'Panel door':[1,2.06,.12],'Wheel':[.76,.76,.23],'Arch':[2.4,2.8,.27],'Round body':[5,1.6,1.95],'Open hull':[8,2,3.2],'Fluted column':[.5,2.6,.5],'Park bench':[2,1,.63],'Deck winch':[1.54,1.1,1.2],'Dentil cornice':[3,.45,.32],'Cooling unit':[1.25,.84,.56]}
const clamp=(x,a,b)=>Math.min(b,Math.max(a,x))
function noise(k){const x=Math.sin(k*34.751+72.352)*23491.99;return x-Math.floor(x)}
function hex(c,t){return '#'+xyz(i=>clamp(Math.round(parseInt(c.slice(1+2*i,3+2*i),16)+t),0,255).toString(16).padStart(2,'0')).join('')}
export function finish(rows,{preset,wear=.32,seed=27}){
 const f=presets[preset]
 if(!f||!Number.isFinite(wear)||!Number.isFinite(seed)||wear<0||wear>1)throw Error('Invalid finish')
 const {lo,s}=bounds(rows)
 for(let b of rows){
 let [x,y,z]=b.p,shade=noise(seed+x*1.3+z*3.5+y*3.78)
 delete b.surface;bare(b);b.mat=f[0];b.finish=preset;b.wear=wear;b.seed=seed
 const tone=(shade-.5)*48+((y-lo[1])/s[1]-.5)*17
 b.color=hex(preset==='Rust bloom'&&shade>wear?'#596970':f[1],tone*wear)
 }
}
export function makeComponent(cmd){
 const {p,s,shape,n=14,part=shape}=cmd
 if(!Object.hasOwn(forms,shape)||!vector(p)||!vector(s)||s.some(v=>v<.04||v>160)||!Number.isInteger(n)||n<3||n>64)throw Error('Check component, dimensions and resolution (3–64)')
 let list=[],[w,h,d]=s
 const box=(name,x,y,z,a,b,c,color='#23484a',mat=4)=>{
  list.push({part:part+' / '+name,p:add(p,[x*w,y*h,z*d]),s:[a*w,b*h,c*d],color,mat,owner:cmd.owner,zone:cmd.zone})
 }
 const white='#eae1cd',gold='#d1a763',ink='#242835',blue='#8baabc',teal='#135a5b'
 if(shape==='Sash window'||shape==='Panel door'){
 const door=shape==='Panel door'
 for(let side of [-1,1]){
 box('Casing / stiles',side*.46,0,0,.08,1,1,white,6)
 box('Casing / rails',0,side*.464,0,.84,.072,1,white,6)}
 if(!door){
 for(let j of [-1,1]){
 box('Glazing',0,j*.222,-.12,.84,.412,.13,blue,5)
 for(let k of [-1,1])box('Joinery / vertical',k*.14,j*.222,.067,.026,.412,.255,white,6)
 box('Joinery / horizontal',0,j*.222,.075,.84,.026,.26,white,6)}
 box('Latch rail',0,0,0,.84,.032,.72,white,6)
 box('Latch',0,0,.43,.112,.019,.14,gold,4)
 }else{
 box('Leaf',0,0,-.14,.84,.856,.58,teal,6)
 for(let j of [-1,1])for(let k of [-1,1]){
 box('Panels / moulding',j*.185,k*.195,.2,.3,.32,.11,'#307377',6)
 box('Panels / centre',j*.185,k*.195,.32,.244,.282,.13,teal,6)}
 box('Ironwork / slot',0,-.05,.34,.31,.041,.18,gold,4)
 box('Ironwork / handle',.355,.018,.33,.092,.023,.34,gold,4)
 }}
 if(shape==='Dentil cornice'){
  box('Backing',0,0,-.4,1,1,.2,white,0)
  for(const [y,r,depth] of [[.41,.18,.8],[.235,.17,.64],[.07,.16,.55],[-.43,.14,.53]])
   box('Moulding',0,y,depth/2-.3,1,r,depth,white,0)
  for(let i=0;i<n;i++)box('Teeth',(i+.5)/n-.5,-.19,.01,.62/n,.34,.62,'#daccb9',0)
 }
 if(shape==='Cooling unit'){
  box('Casing',0,0,-.08,1,1,.84,'#b1b8b1')
  box('Recess',-.095,0,.36,.72,.84,.04,ink)
  for(let i=0;i<n;i++)box('Louvres',-.095,.8*((i+.5)/n-.5),.44,.7,.47/n,.12,'#a0acab')
  box('Switchgear',.373,.19,.38,.15,.38,.08,'#465364')
  for(let k=0;k<3;k++)box('Signals',.373,.08+.107*k,.438,.075,.048,.036,[teal,gold,'#bc4430'][k],7)
 }
 if(shape==='Deck winch'){
  box('Bed',0,-.44,0,1,.12,1,'#2e464f')
  box('Shaft',0,.075,0,1,.14,.14,'#929799')
  for(const side of [-1,1]){
   box('Support',side*.416,-.095,0,.097,.57,.38,'#ac482d')
   box('Bearing',side*.46,.075,0,.08,.23,.25,'#687781')
  }
  for(let i=0;i<n;i++){
   const y=(i+.5)/n-.5,z=Math.sqrt(1-4*y*y)
   for(const side of [-1,1])box('Flanges',side*.333,.075+y*.85,0,.065,.85/n,z*.8,'#c66732')
   box('Drum',0,.075+y*.56,0,.61,.56/n,z*.53,i%2?'#737d83':'#8d999e')
  }
 }
 if(shape==='Wheel'){
 for(let j=0;j<n;j++){
 const y=(j+.5)/n-.5,a=Math.sqrt(1-4*y*y)
 box('Tyre',0,y,0,a,1/n,.83,ink,7)
 if(Math.abs(y)<.32)for(let sign of [-1,1])box('Alloy',0,y,sign*.441,Math.sqrt(.64**2-4*y*y),1/n,.052,'#b9c0c4',4)
 }
 for(let side of [-1,1])for(let i=0;i<6;i++)box('Lugs',.15*Math.sin(i*Math.PI/3),.15*Math.cos(i*Math.PI/3),side*.483,.056,.056,.034,ink,4)
 }
 if(shape==='Arch'){
 for(let side of [-1,1])box('Piers',.43*side,-.156,0,.14,.688,1,'#a99578',0)
 for(let j=0;j<n;j++){
 const x=(j+.5)/n-.5,r=.312*Math.sqrt(Math.max(0,1-(x/.36)**2)),height=.312-r*.78
 box('Voussoirs',x,.5-height/2,0,1/n,height,1,hex('#ad987a',j%3*5),0)}
 }
 if(shape==='Round body'||shape==='Open hull'){
 const hull=shape==='Open hull'
 const stations=cmd.stations||(hull?[[0,.64],[.16,.94],[.46,1],[.75,.85],[1,.08]]:[[0,.12],[.23,.95],[.67,1],[.9,.78],[1,.16]])
 if(stations.length<2||stations[0][0]!==0||stations.at(-1)[0]!==1||stations.some(([x,r],i)=>!Number.isFinite(x)||!(r>0&&r<=1)||i&&x<=stations[i-1][0]))throw Error('Stations require increasing positions from 0 to 1 and widths in (0,1]')
 for(let j=0;j<n;j++){
 const t=(j+.5)/n,k=stations.findIndex(a=>a[0]>=t),a=stations[k-1],b=stations[k],f=(t-a[0])/(b[0]-a[0])
 const span=a[1]+(b[1]-a[1])*(3-2*f)*f*f
 const bands=Math.max(5,Math.ceil(n/2))
 let last=0
 for(let l=0;l<bands;l++){
 let v=(l+.5)/bands,x=t-.5,y=v-.5
 let width=span*(hull?.26+.74*Math.sin(v*1.58):Math.sqrt(1-(v*2-1)**2))
 if(!hull||!l||!j||j===n-1)box(hull?'Keel and ends':'Skin',x,y,0,1/n,1/bands,width,l<bands/3?'#9b4231':'#34627a')
 else{
 let thick=Math.min(width/2,(width-last)/2+.034)
 for(let sign of [-1,1])box(sign<0?'Port':'Starboard',x,y,sign*(width-thick)/2,1/n,1/bands,thick,l<bands/3?'#9b4231':'#34627a')}
 last=width
 }
 }}
 if(shape==='Fluted column'){
 for(let j=0;j<n;j++){let x=(j+.5)/n-.5;box('Shaft',x,0,0,1/n,.84,.79*Math.sqrt(1-4*x*x),white,0)}
 for(let y of [-.46,.46])box('Capital',0,y,0,1,.08,1,white,0)
 }
 if(shape==='Park bench'){
 for(let j of [-1,1]){
 box('Frame / leg',j*.365,-.272,0,.048,.456,.73,ink)
 box('Frame / upright',j*.365,.214,-.352,.043,.572,.115,ink)
 box('Frame / shoe',j*.365,-.477,0,.092,.046,.89,ink)
 }
 for(let j=0;j<5;j++)box('Seat / slats',0,-.017,-.283+j*.168,1,.063,.154,hex('#ab7032',j*4),6)
 for(let j=0;j<3;j++)box('Back / slats',0,.115+j*.151,-.245,.973,.132,.12,hex('#ae7a41',j*4),6)
 for(let j of [-1,1])for(let k=0;k<3;k++)box('Back / fixings',j*.365,.115+k*.151,-.176,.013,.024,.022,gold)
 }
 return list
}
export function bevel(b,r,n){
 if(!Number.isFinite(r)||r<=0||2*r>=Math.min(...b.s)||n>16||n<1||b.taper||b.rake)throw Error('Use a plain block, 1–16 steps and radius under half its thinnest dimension')
 const parts=[],cuts=i=>[-b.s[i]/2,...Array.from({length:n},(_,j)=>-b.s[i]/2+r*(j+1)/n),...Array.from({length:n+1},(_,j)=>b.s[i]/2-r+r*j/n)]
 let a=cuts(0),c=cuts(1)
 for(let i=1;i<a.length;i++)for(let j=1;j<c.length;j++){
 const x=(a[i]+a[i-1])/2,y=(c[j]+c[j-1])/2,q=Math.max(0,Math.abs(x)-b.s[0]/2+r)**2+Math.max(0,Math.abs(y)-b.s[1]/2+r)**2
 if(q>=r*r)continue
 parts.push({...b,p:add(b.p,[x,y,0]),s:[a[i]-a[i-1],c[j]-c[j-1],b.s[2]-2*r+2*Math.sqrt(r*r-q)]})
 }
 for(const v of parts)if(v.door)v.door={...v.door,h:[b.door.h[0]+b.p[0]-v.p[0],b.door.h[1]+b.p[2]-v.p[2]]}
 return parts
}
export function optimise(rows){
 let a=rows.filter(b=>b.id.startsWith('u')&&!b.rake&&!b.taper&&!b.key),other=rows.filter(b=>!b.id.startsWith('u')||b.rake||b.taper||b.key)
 for(let axis of axes){
 const groups=new Map(),next=[]
 for(let b of a){
 const key=JSON.stringify([b.owner,b.part,b.floor,b.mat,b.color,b.finish,b.surface,b.skin,b.shell,b.wear,b.seed,b.zone,b.instance,b.item,b.door?.id,b.post,b.lamp,b.level,...axes.filter(i=>i!==axis).flatMap(i=>[b.p[i],b.s[i]])])
 if(!groups.has(key))groups.set(key,[])
 groups.get(key).push(b)
 }
 for(let g of groups.values()){
 let last
 for(let b of g.sort((a,b)=>a.p[axis]-b.p[axis])){
 if(last&&Math.abs(b.p[axis]-last.p[axis]-(b.s[axis]+last.s[axis])/2)<1e-9){
 last.p[axis]+=b.s[axis]/2;last.s[axis]+=b.s[axis];if(last.door&&axis!==1)last.door.h[axis/2]-=b.s[axis]/2
 }else{last=structuredClone(b);next.push(last)}
 }}
 a=next
 }
 return [...other,...a]
}
export function sculpt(cmd){
 const {p,s,step}=cmd
 if(!vector(p)||!vector(s)||s.some(v=>v<=0)||!Number.isFinite(step)||step<.005)throw Error('Invalid brush')
 const dims=s.map(v=>Math.max(1,Math.round(v/step)))
 if(dims.reduce((n,v)=>n*v,1)>50000)throw Error('Brush too dense. Increase the voxel size.')
 const out=[]
 for(let i=0;i<dims[0];i++)for(let j=0;j<dims[1];j++)for(let k=0;k<dims[2];k++){
 const pos=xyz(a=>([i,j,k][a]+.5)/dims[a]-.5)
 if(Math.hypot(...pos)<=.5)out.push({p:add(p,xyz(a=>pos[a]*s[a])),s:xyz(a=>s[a]/dims[a])})
 }
 return out
}
