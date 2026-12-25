// What goes in the middle of a block of houses. Each kind is a real place: a
// lido, a bowling club, a city farm. The pieces are found room for, biggest
// first, near where they are asked to be, and what is left is planted.
import {hash} from '../bell-frame.mjs'
import {roomOf} from '../dressing.mjs'
import {footprint} from '../maps.mjs'
const kinds={
 // [piece, across, down (-1..1), turn, settings, room round it]
 lido:{use:'Gardens',edge:'Hedge',big:[['Open air pool',0,.1,0,{w:25,l:12},1],['*Village hall',-.9,-.6,1,{title:'The Lido'}],['Paddling pool',.7,-.5,0,,1]],
  more:[['Ice cream kiosk',.6,.8,2],['Lifeguard tower',0,-.3,0],['Beach hut',-.3,-.95,0,{seed:1}],['Beach hut',-.2,-.95,0,{seed:2}],['Beach hut',-.1,-.95,0,{seed:3}],['Beach hut',0,-.95,0,{seed:4}],['Beach hut',.1,-.95,0,{seed:5}],['Beach hut',.2,-.95,0,{seed:6}],['Garden table',.4,.6,0,{seed:2}],['Garden table',.5,.6,0,{seed:4}],['Garden table',.3,.7,0,{seed:5}],['Cycle stand',.9,.9]],
  by:['Deck chairs','Parasol','Deck chairs'],lawn:['Picnic table','Cherry','','Silver birch','','Oak','']},
 bowls:{use:'Gardens',edge:'Hedge',big:[['Bowling green',.15,0,0,{w:26,l:26},1],['*Village hall',-.95,0,1,{title:'Bowls Club'}],['Tennis court',.95,0,0,,.6]],
  more:[['Pergola',-.5,-.9,0,{w:8}],['Notice board',-.6,.6,0],['Chess table',-.6,.8],['Chess table',-.5,.8],['Flagpole',-.5,-.5,0,{seed:2}],['Garden table',-.45,.3,0,{seed:3}],['Garden table',-.45,-.2,0,{seed:1}]],
  lawn:['Beech','','Cherry','','Silver birch','']},
 skate:{use:'Gardens',edge:'None',apron:true,big:[['Skate park',-.4,.2,0,,1],['Basketball court',.7,0,0,,1]],
  more:[['Outdoor gym',-.4,-.9,0],['Coffee cart',.2,-.7,0,{seed:3}],['Public toilet',.3,.95,2],['Drinking fountain',.15,0],['Cycle stand',.2,.4],['Cycle stand',.2,.6],['Sculpture',.1,-.4,0,{seed:5}],['Notice board',.2,.8,1],['Avenue lamp',-.9,-.6],['Avenue lamp',.15,.9],['Avenue lamp',.95,-.95]],
  lawn:['Silver birch','','Oak','','','Beech','']},
 garden:{use:'Gardens',edge:'None',big:[['Polytunnel',-.7,-.3,0,{l:9},.8],['Chicken coop',.7,.7,0,,1],['Pergola',0,0,0,{w:10},.6]],
  more:[['Raised beds',-.3,-.6,0,{seed:1}],['Raised beds',.1,-.6,0,{seed:2}],['Raised beds',.5,-.6,0,{seed:3}],['Raised beds',-.3,.6,0,{seed:4}],['Raised beds',.1,.6,0,{seed:5}],['Greenhouse',.85,-.5],['Greenhouse',.85,-.2],['Compost bins',-.9,.7],['Beehive',.95,.95],['Beehive',.9,.95],['Beehive',.85,.95],['Garden shed',-.9,.3],['Garden shed',.9,.2],['Log store',-.8,.95,2],['Garden table',0,.3,0,{seed:4}],['Garden table',.2,.25,0,{seed:2}],['Barbecue',.35,.2,0,{seed:1}],['Scarecrow',-.5,.1],['Bird bath',.3,-.2,0,{seed:1}],['Rockery',.6,.2,0,{seed:3}]],
  rows:'Vegetable row',lawn:['Apple tree','','Apple tree','Cherry','']},
 play:{use:'Gardens',edge:'None',big:[['Climbing net',-.2,0,0,,.8],['Basketball court',.8,0,0,,.8],['Outdoor gym',-.8,-.7,0,,.5]],
  more:[['Seesaw',-.5,.3],['Roundabout',-.5,-.2,0,,1],['Sandpit',-.75,.2,0,,.7],['Swings',.1,.6],['Swings',.1,-.6],['Slide',.3,.1],['Climbing frame',-.1,-.7],['Paddling pool',-.7,.8,0,,.8],['Ice cream kiosk',.3,-.9,0],['Picnic table',.2,.9],['Picnic table',.35,.9],['Drinking fountain',.3,-.3],['Notice board',.45,.7,0]],
  lawn:['Oak','','Silver birch','','Picnic table','','Beech','']},
 formal:{use:'Gardens',cross:true,edge:'Railings',big:[['Bandstand',0,0,0,,2],['Pergola',-.6,0,1,{w:10},.6],['Pergola',.6,0,1,{w:10,seed:2},.6]],
  more:[['Fountain',0,-.75],['Statue',0,.75,2,{seed:1}],['Rockery',-.85,-.85,0,{seed:2}],['Rockery',.85,.85,0,{seed:5}],['Chess table',-.25,.5],['Chess table',.25,.5],['Coffee cart',.35,-.8,0,{seed:2}],['Duck pond',-.5,.7,0,{size:.8}],['Bird bath',.4,.3,0,{seed:2}],['Drinking fountain',-.3,-.8],['Avenue lamp',-.3,-.3],['Avenue lamp',.3,-.3],['Avenue lamp',-.3,.3],['Avenue lamp',.3,.3]],
  lawn:['Cherry','','Beech','','Silver birch','','Oak','','']},
 farm:{use:'Pasture',edge:'Fence',big:[['*Barn',-.95,-.4,1],['*Cowshed',.4,-.95,2],['Polytunnel',.85,.2,0,{l:12},.8],['Duck pond',.1,.1,0,{size:.9},.6],['Chicken coop',-.2,.8,0,,1]],
  more:[['Tractor',-.4,-.5,1],['Farm trailer',-.4,-.2,1],['Straw stack',-.5,.1],['Round bales',-.6,.3,0,{seed:2}],['Water trough',.4,-.3],['Water trough',-.3,.4],['Ducks',.12,.08],['Milk churns',-.5,-.7],['Silo',-.8,.6],['Compost bins',.9,.9],['Scarecrow',.6,.6],['Beehive',.95,-.9],['Beehive',.9,-.9]],
  pens:['Sheep','Horse','Cow'],lawn:['Apple tree','','','']},
 cricket:{use:'Gardens',edge:'None',big:[['Cricket square',.1,0,0,,2],['*Village hall',-.95,-.2,1,{title:'Cricket Club'}],['Tennis court',.95,.6,0,,.8]],
  more:[['Sight screen',.1,-.98,2],['Sight screen',.1,.98,0],['Garden table',-.6,.3,0,{seed:1}],['Garden table',-.6,.5,0,{seed:5}],['Garden table',-.6,.7,0,{seed:3}],['Roundabout',.8,-.7],['Swings',.6,-.8],['Notice board',-.5,-.6,1],['Barbecue',-.7,.85,0,{seed:1}]],
  lawn:['']},
 maze:{use:'Gardens',edge:'Hedge',big:[['Hedge maze',0,0,0,{size:15,seed:3},1.4],['Pergola',-.85,0,1,{w:10},.6]],
  more:[['Coffee cart',.8,.6,3,{seed:4}],['Statue',.85,-.6,0,{seed:2}],['Fountain',.85,0],['Rockery',-.8,-.8,0,{seed:4}],['Garden table',.8,.85,0,{seed:2}],['Ticket booth',.2,.97,0]],
  lawn:['Yew tree','','Cherry','','Beech','']},
 // Two rows of small houses across a cobbled court.
 mews:{mews:true},
 tennis:{use:'Gardens',edge:'Hedge',apron:true,big:[['Tennis court',-.5,0,0,,1.2],['Tennis court',.3,0,0,{seed:2},1.2],['*Village hall',.98,-.4,3,{title:'Tennis Club'}]],
  more:[['Garden table',.75,.6,0,{seed:2}],['Garden table',.9,.6,0,{seed:5}],['Garden table',.8,.8,0,{seed:3}],['Notice board',.6,.9,0],['Floodlight',-.1,.9],['Floodlight',-.1,-.9]],lawn:['Silver birch','','Cherry','','']},
 goods:{use:'Yard',edge:'None',big:[['Container stack',-.7,-.4,1],['Container stack',.7,.4,1],['Fuel tank',.9,-.9,0,,.6]],more:[['Container stack',-.4,.4,0],['Container stack',.3,-.3,0],['Forklift',0,0],['Forklift',.4,.6,1],['Skip',-.2,-.8,0,{seed:1}],['Skip',.2,.8,0,{seed:3}],['Recycling banks',-.9,.9]],
  fill:['Loaded pallets','','Loaded pallets','Refuse bins','','Loaded pallets','Delivery cages','']},
 gas:{use:'Yard',edge:'None',big:[['Gas holder',-.55,0,0,,1],['Gas holder',.45,0,0,,1],['Fuel tank',.95,-.6,0,,.5],['Fuel tank',.95,.7,0,,.5],['Silo',0,-.8],['Silo',0,.8]],more:[['Skip',-.95,.5,1,{seed:2}],['Forklift',0,.1],['Container stack',-.95,-.8,1]],
  fill:['Loaded pallets','','Refuse bins','','Loaded pallets','']},
 yards:{use:'Yard',edge:'None',big:[['Pergola',.85,0,1,{w:8},.4],['Raised beds',.8,-.7,0,{seed:2},.4]],garages:true,
  more:[['Skip',.3,.2,1,{seed:2}],['Recycling banks',.4,-.4],['Log store',.5,.8,2],['Coffee cart',.45,0,3,{seed:1}],['Garden table',.6,.15,0,{seed:3}],['Garden table',.6,-.15,0,{seed:4}],['Cycle stand',.4,.6]],
  fill:['Planter','Street tree','','Refuse bins','Planter','','Street tree']}
}
export const middleNames=Object.keys(kinds)
export function middle(kind,name,seed=1){
 const list=[kind].flat();for(const k of list)if(!kinds[k])throw Error('There is no middle called '+k)
 // A big block holds more than one place, side by side along its length.
 return {draw:(r,_x,_z,T)=>{const [x0,z0,x1,z1]=r,wide=x1-x0>=z1-z0,n=list.length;list.forEach((k,i)=>{const a=i/n,b=(i+1)/n;one(kinds[k],wide?[x0+(x1-x0)*a,z0,x0+(x1-x0)*b,z1]:[x0,z0+(z1-z0)*a,x1,z0+(z1-z0)*b],T,n>1&&i?'':name,seed+i*7)})}}
}
const tree=/Oak|Beech|birch|Cherry|tree/
function one(K,r,T,name,seed){
 const [x0,z0,x1,z1]=r,cx=(x0+x1)/2,cz=(z0+z1)/2,W=x1-x0,H=z1-z0,taken=[],long=H>W*1.25,rnd=(...v)=>hash(v.reduce((a,b)=>Math.imul(a,31)+Math.round(b*10),seed))>>>3
 if(K.mews)return mews(r,T,name,seed)
 // A planted border, a path just inside it, and the place itself in the middle.
 const park=K.use==='Gardens',edge=!park?0:Math.min(W,H)<34?3:4.6,path=park?2.2:0,in_=edge+path+(park?.5:0),I=[x0+in_,z0+in_,x1-in_,z1-in_]
 T.rect(K.use,...r,{...(name?{name}:{}),seed,edge:K.edge,...(K.edge==='Railings'||K.edge==='Hedge'||K.edge==='Fence'?{ways:[[cx,z0],[cx,z1],[x0,cz],[x1,cz]]}:{}),...K.o})
 const hit=(b,g)=>taken.some(q=>b[0]<q[2]+g&&b[2]>q[0]-g&&b[1]<q[3]+g&&b[3]>q[1]-g),within=(b,q)=>b[0]>=q[0]&&b[1]>=q[1]&&b[2]<=q[2]&&b[3]<=q[3]
 const box=(m,x,z,t,own)=>{const b=roomOf(m,own,t);return [x+b[0],z+b[1],x+b[2],z+b[3]]}
 const set=(m,x,z,t=0,own,gap=.3,where=r)=>{const q=box(m,x,z,t,own);if(!within(q,where)||hit(q,gap))return false;taken.push(q);T.thing(m,x,z,t,own);return true}
 const strip=(a,b,c,d)=>{T.rect('Path',a,b,c,d);taken.push([a+.2,b+.2,c-.2,d-.2])}
 if(park){const e=edge,p=edge+path;strip(x0+e,z0+e,x1-e,z0+p);strip(x0+e,z1-p,x1-e,z1-e);strip(x0+e,z0+p,x0+p,z1-p);strip(x1-p,z0+p,x1-e,z1-p);for(const [a,b,c,d] of [[cx-1.1,z0,cx+1.1,z0+e],[cx-1.1,z1-e,cx+1.1,z1],[x0,cz-1.1,x0+e,cz+1.1],[x1-e,cz-1.1,x1,cz+1.1]])strip(a,b,c,d)}
 const middle=[]
 // Find the nearest room to where it is wanted, turning it if need be.
 const put=([master,u,v,turn=0,own,gap=.35],big)=>{
  const house=master[0]==='*',m=house?master.slice(1):master;if(long)[u,v]=[v,u]
  const sizes=big&&own?.size&&m==='Hedge maze'?[15,13,11,9,7].filter(s=>s<=own.size).map(size=>({...own,size})):m==='Open air pool'?[[33,14],[25,12],[20,10],[16,8]].map(([w,l])=>({w,l})):m==='Bowling green'?[30,26,22,18].map(w=>({w,l:w})):[own]
  for(const o of sizes)for(const q of [0,1]){const t=house?(turn+(long?1:0)+q*2)&3:(turn+q+(long?1:0))&3,b0=house?(f=>[f.x0,f.z0,f.x1,f.z1])(footprint({master:m,x:0,z:0,turn:t,own:o})):roomOf(m,o,t)
   const wx=cx+u*(W/2-in_)-(b0[0]+b0[2])/2,wz=cz+v*(H/2-in_)-(b0[1]+b0[3])/2;let best,near=1e9
   for(let x=I[0]-b0[0]+.1;x+b0[2]<=I[2];x+=1)for(let z=I[1]-b0[1]+.1;z+b0[3]<=I[3];z+=1){const d=(x-wx)**2+(z-wz)**2;if(d<near&&!hit([x+b0[0],z+b0[1],x+b0[2],z+b0[3]],gap)){near=d;best=[x,z]}}
   if(best){const [x,z]=best,f=[x+b0[0],z+b0[1],x+b0[2],z+b0[3]],g=Math.max(0,gap-.35);if(big&&K.apron&&!house)T.rect('Square',f[0]-1.4,f[1]-1.4,f[2]+1.4,f[3]+1.4);taken.push(f.map((v,i)=>v+(i<2?-1:1)*g));if(big&&!house)middle.push(f);house?T.house(m,x,z,t,o):T.thing(m,x,z,t,o);return true}
  }
  return false}
 if(K.garages){const n=Math.floor((long?H:W)*.42/3.5);for(let i=0;i<n;i++)for(const s of [0,1]){const a=(long?z0:x0)+3+i*3.5,x=long?(s?x1-.5:x0+.5):a,z=long?a:(s?z1-.5:z0+.5),t=long?(s?3:1):(s?2:0),b=roomOf('Garage',{seed:1},t);set('Garage',x+(long?(s?-b[2]:-b[0]):0),z+(long?0:(s?-b[3]:-b[1])),t,{seed:(seed+i*3+s)%5+1},-.05)}}
 for(const p of K.big??[])put(p,true)
 // Straight walks to the piece in the middle, with beds and trees along them.
 if(K.cross&&middle[0]){const c=middle[0],x=(c[0]+c[2])/2,z=(c[1]+c[3])/2;for(const [a,b,d,e,flat] of [[I[0]-.6,z-1.1,c[0]-.4,z+1.1,1],[c[2]+.4,z-1.1,I[2]+.6,z+1.1,1],[x-1.1,I[1]-.6,x+1.1,c[1]-.4,0],[x-1.1,c[3]+.4,x+1.1,I[3]+.6,0]]){if((flat?d-a:e-b)<3)continue;T.rect('Path',a,b,d,e);taken.push([a,b,d,e]);const l=flat?d-a:e-b;for(let u=2,i=0;u<l-1.5;u+=3.2,i++)for(const s of [-1,1]){const o=i%4===3?2.4:1.75,X=flat?a+u:x+s*o,Z=flat?z+s*o:b+u;i%4===3?set('Cherry',X,Z,0,{seed:i%3+1},.2):set('Flower bed',X,Z,flat?0:1,{seed:(seed+i)%5+1},.1)}}}
 // Animals in pens of their own, each with a trough.
 if(K.pens){const n=K.pens.length,L=long?H:W;K.pens.forEach((animal,i)=>{const a=(long?I[1]:I[0])+(L-2*in_)*(i/n)+1,b=(long?I[1]:I[0])+(L-2*in_)*((i+1)/n)-1,q=long?[cx+2,a,I[2]-.5,b]:[a,cz+2,b,I[3]-.5];if(q[2]-q[0]<9||q[3]-q[1]<9)return;T.rect('Pasture',...q,{edge:'Fence',seed:seed+i,ways:[[long?q[0]:(q[0]+q[2])/2,long?(q[1]+q[3])/2:q[1]]]});const c=[(q[0]+q[2])/2,(q[1]+q[3])/2];set('Water trough',c[0],q[1]+2,0,undefined,.2);for(let k=0;k<7;k++){const h=rnd(i,k,3);set(animal,c[0]+((h%100)/100-.5)*(q[2]-q[0]-5),c[1]+((h>>>8)%100/100-.5)*(q[3]-q[1]-5),h>>>16&3,undefined,.6,q)}set(i%2?'Straw stack':'Round bales',q[2]-3.4,q[3]-3,0,{seed:i+1},.2);taken.push(q)})}
 for(const p of K.more??[])put(p)
 // Rows of loungers beside the pool, rows of vegetables between the beds.
 if(K.by&&middle[0]){const c=middle[0];for(let k=0;k<3;k++)for(const s of [-1,1])for(let x=c[0]+1.5;x<c[2]-1;x+=3.4){const m=K.by[rnd(k,x)%K.by.length];set(m,x,s<0?c[1]-2-k*3.1:c[3]+2+k*3.1,s<0?2:0,{seed:rnd(x,k)%5+1},.25,I)}}
 if(K.rows)for(let z=I[1]+1.4;z<cz-3;z+=1.15)for(let x=I[2]-W*.3;x<I[2]-1;x+=1.75)set(K.rows,x,z,0,{seed:rnd(z)%5+1},.02,I)
 if(park){
  // The border: trees at an even step with shrubs and flowers in between.
  const lines=[[x0+edge*.5,z0+edge*.5,1,0,W-edge],[x0+edge*.5,z1-edge*.5,1,0,W-edge],[x0+edge*.5,z0+edge*1.4,0,1,H-edge*2.8],[x1-edge*.5,z0+edge*1.4,0,1,H-edge*2.8]],kinds=[['Beech','Oak'],['Silver birch','Cherry'],['Oak','Silver birch']][seed%3];lines.forEach(([a,b,u,v,l],q)=>{for(let s=1.2,i=0;s<l;s+=2.5,i++){const h=rnd(q,i),m=i%4===0?kinds[h%2]:i%4===2?'Flower bed':'Bush';set(m,a+u*s,b+v*s,m==='Flower bed'?(v?1:0):h&3,{seed:h%(m==='Flower bed'?5:3)+1},.12)}})
  // Seats look in across the path; a lamp and a bin now and then.
  const p=edge+path+.75;for(const [a,b,u,v,l,t] of [[x0+p,z0+p,1,0,W-2*p,2],[x0+p,z1-p,1,0,W-2*p,0],[x0+p,z0+p,0,1,H-2*p,3],[x1-p,z0+p,0,1,H-2*p,1]])for(let s=5,i=0;s<l-3;s+=6.5,i++){const m=['Street bench','Avenue lamp','Street bench','Litter bin'][i%4];set(m,a+u*s,b+v*s,(t+2)&3,undefined,.15)}
  // The odd tree on the grass, in twos and threes.
  for(let z=I[1]+5;z<I[3]-4;z+=9)for(let x=I[0]+5;x<I[2]-4;x+=9){const h=rnd(x,z,9),m=K.lawn[h%K.lawn.length];if(!m)continue;const n=tree.test(m)?1+(h>>>5)%3:1;for(let i=0;i<n;i++){const k=rnd(x,z,i);set(m,x+(k%100/100-.5)*6,z+((k>>>8)%100/100-.5)*6,k>>>16&3,tree.test(m)?{seed:k%3+1}:undefined,tree.test(m)?1:.4,I)}}
 }else for(let z=z0+2,i=0;z<z1-1.4;z+=5.2)for(let x=x0+2;x<x1-1.4;x+=5.2,i++){const h=rnd(x,z),m=K.fill?.[(h+i)%K.fill.length];if(m)set(m,x+(h%100/100-.5)*1.4,z,h>>>9&3,/Planter|Loaded|cages/.test(m)?{seed:h%5+1}:undefined,.4)}
}
function mews(r,T,name,seed){
 const [x0,z0,x1,z1]=r,cx=(x0+x1)/2,cz=(z0+z1)/2,long=z1-z0>x1-x0,L=long?z1-z0:x1-x0,D=long?x1-x0:z1-z0;T.rect('Gardens',...r,{seed,edge:'None'})
 const deep=10.85,court=Math.min(11,Math.max(7.5,D-2*deep-8)),g=Math.min(8,(D-court)/2-deep-.6);if(g<0)return
 const a=long?[cx-court/2,z0+.5,cx+court/2,z1-.5]:[x0+.5,cz-court/2,x1-.5,cz+court/2];T.rect('Square',...a,{...(name?{name}:{}),edge:'None'})
 const from=(long?z0:x0)+2,to=(long?z1:x1)-2;for(const [turn,line] of long?[[1,cx-court/2],[3,cx+court/2]]:[[0,cz-court/2],[2,cz+court/2]])T.homes(turn,line,from,to,[['Modern terrace'],['Victorian terrace'],['Georgian townhouse']][seed%3],{front:0,back:g>4?g:0,seed:seed+turn})
 for(let u=4,i=0;u<L-4;u+=5.4,i++){const s=i%2?1.4:-1.4,m=['Street tree','Planter','Street bench','Planter','Street tree','Cycle stand','Garden table'][(i+seed)%7];T.thing(m,long?cx+s:x0+u,long?z0+u:cz+s,long?1:0,m==='Planter'||m==='Garden table'?{seed:(seed+i)%5+1}:undefined)}
}
