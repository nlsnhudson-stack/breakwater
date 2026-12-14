import fs from 'node:fs'
const {roads}=JSON.parse(fs.readFileSync(new URL('./london-roads.json',import.meta.url),'utf8'))
// A generalised, joined centreline through OS links. Each control run
// chooses from the same numbered route and preserves major changes of
// compass heading. Short spurs and interchange lane duplicates are omitted.
const dist=(a,b)=>Math.hypot(a[0]-b[0],a[1]-b[1])
function simplify(pts,epsilon){
 if(pts.length<3)return pts
 const [a,c]=pts[0],[b,d]=pts.at(-1),u=b-a,v=d-c
 let q=epsilon,index
 for(let i=1;i<pts.length-1;i++){
   const [x,z]=pts[i],t=Math.min(1,Math.max(0,((x-a)*u+(z-c)*v)/(u*u+v*v||1)))
   const h=Math.hypot(x-a-u*t,z-c-v*t)
   if(h>q){q=h;index=i}
 }
 return index?[...simplify(pts.slice(0,index+1),epsilon).slice(0,-1),...simplify(pts.slice(index),epsilon)]:[pts[0],pts.at(-1)]
}
function line(road,controls,project,delta=23){
 const r=roads.filter(a=>a[0]===road&&!['Slip Road','Roundabout'].includes(a[2])).flatMap(p=>p[6])
 let pts=[]
 for(let i=1;i<controls.length;i++){
  const [a,c]=controls[i-1],[b,d]=controls[i],u=b-a,v=d-c,n=Math.round(Math.hypot(u,v)/114)
  let prev=-1
  for(let k=0;k<n;k++){
    const h=k/n
    let best,score=619
    for(const p of r){
     const dd=Math.hypot(p[0]-a-h*u,p[1]-c-h*v)
     if(dd>=score)continue
     const t=((p[0]-a)*u+(p[1]-c)*v)/(u*u+v*v)
     if(t>1||t<0||t<=prev)continue
     best=p;score=dd
    }
    if(best){
     prev=((best[0]-a)*u+(best[1]-c)*v)/(u*u+v*v)
     const p=project(...best).map(Math.round)
     if(!pts.length||dist(p,pts.at(-1))>13)pts.push(p)
    }
  }
 }
 return simplify(pts,delta)
}
const north=(x,z)=>[x<0?-175+x*.273:-175+x*.232, z*.25]
const northCircular=line('A406',[[-10945,1182],[-11772,-3125],[-9454,-5497],[-8159,-7442],[-6612,-8390],[-5550,-9760],[-3687,-11111],[-1035,-12332],[1574,-12857],[5716,-12692],[8442,-11172],[10141,-10907],[11251,-9103],[12750,-6760],[12977,-5396]],north,27)
const edgware=line('A5',[[-2600,-1350],[-5000,-4500],[-6961,-6548],[-8901,-9680]],north,18)
const east=line('A12',[[7300,-3200],[8810,-6600],[11460,-9400]],north,21)
const enfield=line('A10',[[2700,-4041],[3250,-7611],[3933,-12749]],north,20)
const finchley=line('A1',[[984,-5144],[-1191,-7584],[-3497,-11119],[-4912,-12644]],north,20)
const westway=line('A40',[[-8749,-1500],[-11667,-2656],[-17628,-4207]],north,15)
const sevenSisters=line('A503',[[250,-4403],[3123,-7822],[6542,-9786],[7440,-11043]],north,15)
const places={northCircular,edgware,east,enfield,finchley,westway,sevenSisters}
console.log(places)
fs.writeFileSync(new URL('../game/os-links.js',import.meta.url),'// Contains OS data © Crown copyright and database right 2026. OGL v3.0.\n// Regenerate using node map/compile-roads.mjs. See map/ROAD-SOURCES.md.\nexport const links='+JSON.stringify(places)+'\n')
