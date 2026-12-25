// Doors that open. A leaf is drawn shut and carries its hinge, so either
// position can be worked out from the other by a quarter turn.
//  door  = {id, h:[x,z] from the block's centre to the hinge, swing, shut}
// `swing` is the turn that takes a shut leaf to its open position: one quarter,
// or two for a door that folds right back against the wall. Its sign is the way.
export const turnBlock=(b,n=1)=>{
 // Quarter turns about the vertical axis, exactly as buildings are turned.
 let {p,s,taper=0,door,who}=b;p=[...p];s=[...s];let h=door&&[...door.h]
 for(let i=0;i<(n&3);i++){
  p=[p[2],p[1],-p[0]];s=[s[2],s[1],s[0]];if(h)h=[h[1],-h[0]];if(who)who=who.map(([q,x,y,z,a,c,...r])=>[q,z,y,-x,c,-a,...r])
  if(taper)taper=((taper&65535)|((taper>>>24)<<16)|((taper&16711680)<<8))>>>0
 }
 return {...b,p,s,...(who?{who}:{}),...(taper?{taper}:{}),...(door?{door:{...door,h}}:{})}
}
// The same block in the door's other position.
export function swung(b){
 const {h,swing,shut}=b.door,n=(shut?swing:-swing)&3
 const t=turnBlock({...b,p:[-h[0],b.p[1],-h[1]]},n)
 return {...t,p:[b.p[0]+h[0]+t.p[0],b.p[1],b.p[2]+h[1]+t.p[2]],door:{...t.door,shut:!shut}}
}
export function mirrorDoor(door,axis){
 if(axis===1)return door
 const h=[...door.h];h[axis?1:0]*=-1
 return {...door,h,swing:-door.swing}
}
export const validDoor=d=>!!d&&typeof d.id==='string'&&d.id.length<80&&Array.isArray(d.h)&&d.h.length===2&&d.h.every(v=>Number.isFinite(v)&&Math.abs(v)<20)&&[-2,-1,1,2].includes(d.swing)&&typeof d.shut==='boolean'
export function doorGroups(blocks){
 const out=new Map()
 for(const b of blocks)if(b.door){const id=(b.owner??'')+'|'+b.door.id;if(!out.has(id))out.set(id,[]);out.get(id).push(b)}
 return out
}

// Bell Street's own front doors are one panelled leaf with its mouldings and
// brass. The leaf always has the same size, which picks it out safely.
export function bellDoors(rows){
 const out=[]
 for(const b of rows){
  const along=Math.abs(b.s[0]-1.106)<.002?0:Math.abs(b.s[2]-1.106)<.002?2:-1
  if(along<0||Math.abs(b.s[1]-2.119)>.002||Math.abs(b.s[2-along]-.074)>.002||b.mat!==6)continue
  const near=q=>[0,1,2].every(i=>Math.abs(q.p[i]-b.p[i])+q.s[i]/2<=b.s[i]/2+(i===2-along?.14:.004))
  out.push({leaf:b,along,rows:rows.filter(near)})
 }
 return out
}
// Those leaves stand open, hinged at the end nearest the street wall. `inside`
// points into the building along the leaf.
export function hingeBell({leaf,along,rows},inside,right,id){
 const out=2-along,h=[0,0],end=leaf.p[along]-inside*leaf.s[along]/2
 // Shut, the leaf reaches from the hinge towards the middle of the doorway.
 for(const b of rows){
  h[along?1:0]=end-b.p[along];h[along?0:1]=leaf.p[out]-b.p[out]
  // Open points along `inside`, shut points along `right`: find the turn.
  const shut=along?[right,0]:[0,right],open=along?[0,inside]:[inside,0]
  b.door={id,h:[...h],swing:shut[1]===open[0]&&-shut[0]===open[1]?1:-1,shut:false}
 }
}

// Hang every leaf where it can move. Each one may be hinged at either side
// and open either way; the first choice that clears the furniture is used.
// A doorway with no clear choice stays as an open doorway.
export function hang(rows){
 const groups=new Map(),floors=new Map()
 rows.forEach(b=>{
  if(b.door){if(!groups.has(b.door.id))groups.set(b.door.id,[]);groups.get(b.door.id).push(b);return}
  // Low sills and rugs do not stop a door.
  if(b.s[1]<.04)return
  const k=Math.floor(b.p[1]/3);for(const j of [k-1,k,k+1]){if(!floors.has(j))floors.set(j,[]);floors.get(j).push(b)}
 })
 const gone=new Set(),report={doors:0,moved:0,left:0}
 for(const list of groups.values()){
  const {fit}=list[0].door;if(!fit)continue
  const reach=2.4,base=Math.min(...list.map(b=>b.p[1]-b.s[1]/2)),near=(floors.get(Math.floor((base+1)/3))??[]).filter(b=>Math.abs(b.p[0]-fit.c[0])<reach+b.s[0]/2&&Math.abs(b.p[2]-fit.c[1])<reach+b.s[2]/2&&b.p[1]+b.s[1]/2>base+.05&&b.p[1]-b.s[1]/2<base+2)
  const flip=(set,axis)=>set.map(b=>({...b,p:b.p.map((v,i)=>i===axis?2*fit.c[axis?1:0]-v:v),door:mirrorDoor(b.door,axis)}))
  const tries=[list];if(fit.side)tries.push(flip(list,fit.along));if(fit.way){tries.push(flip(list,2-fit.along));if(fit.side)tries.push(flip(flip(list,fit.along),2-fit.along))}
  const clear=set=>{
   const main=set.reduce((a,b)=>b.s[0]*b.s[1]*b.s[2]>a.s[0]*a.s[1]*a.s[2]?b:a),{h,swing}=main.door,H=[main.p[0]+h[0],main.p[2]+h[1]]
   const hit=(x,z,rx,rz)=>near.some(b=>Math.abs(b.p[0]-x)<b.s[0]/2+rx&&Math.abs(b.p[2]-z)<b.s[2]/2+rz)
   for(const b of set){if(Math.max(...b.s)<.12)continue;const t=swung({...b,door:{...b.door,shut:true}});if(hit(t.p[0],t.p[2],t.s[0]/2-.012,t.s[2]/2-.012))return false}
   // And nothing stands in the arc.
   const far=[-h[0]*2,-h[1]*2],L=Math.hypot(...far)
   for(const a of [22,45,67])for(const r of [.45,.75,.97]){const q=a*Math.PI/180*swing,x=(far[0]*Math.cos(q)+far[1]*Math.sin(q))/L,z=(far[1]*Math.cos(q)-far[0]*Math.sin(q))/L;if(hit(H[0]+x*L*r,H[1]+z*L*r,.01,.01))return false}
   return true
  }
  const at=tries.findIndex(clear)
  if(at<0){for(const b of list)gone.add(b);report.left++;continue}
  report.doors++;if(at)report.moved++
  const chosen=tries[at]
  list.forEach((b,i)=>{Object.assign(b,chosen[i]);if(!fit.shut){const t=swung(b);b.p=t.p;b.s=t.s;b.door=t.door}})
 }
 for(const b of rows)if(b.door)delete b.door.fit
 return {rows:gone.size?rows.filter(b=>!gone.has(b)):rows,report}
}
