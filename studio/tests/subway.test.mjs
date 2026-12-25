// Every way down to the Underground on the British map: open to the sky, with
// nothing standing on it, and stairs a person can walk from street to platform.
import test from 'node:test'
import assert from 'node:assert/strict'
import '../store.mjs'
import {region} from '../tools/british-map.mjs'
import {newMap,footprint} from '../maps.mjs'
import {netOf,addWay} from '../wayedit.mjs'
import {cut} from '../maptools.mjs'
import {layLand,UNSEEN} from '../lay.mjs'
import {roomOf} from '../dressing.mjs'
import {masterOf,specOf} from '../masters.mjs'
import {tubeStations,tubeHoles,tubeLandings,tubeLine,tubeRail,tubeFloor,railLines,checkRails} from '../railway.mjs'
const E=30,m=process.env.MAP_JSON?JSON.parse((await import('node:fs')).readFileSync(process.env.MAP_JSON)):region(),net=netOf(m)
const meets=(a,b,r=0)=>a.x1>b.x0-r&&a.x0<b.x1+r&&a.z1>b.z0-r&&a.z0<b.z1+r
// Everything laid round one station, as boxes, each with its top and bottom.
function around(map,t,k){
 const box={x0:k.x-52,x1:k.x+52,z0:k.z-52,z1:k.z+52},c=cut(map,box);c.tubes=[{...t,stations:t.stations.filter(s=>s.name===k.name)}]
 const free=layLand(c,{edge:box,pads:c.buildings.filter(b=>b.y===undefined).map(b=>({id:b.id,...footprint(b),fx:b.x,fz:b.z}))}),out=[]
 const add=(x,y,z,s,pose=0,what='ground')=>{const yaw=pose&&!(pose&UNSEEN)?(pose&16383)/16384*2*Math.PI:0,co=Math.abs(Math.cos(yaw)),si=Math.abs(Math.sin(yaw)),ex=(co*s[0]+si*s[2])/2,ez=(si*s[0]+co*s[2])/2;out.push({x0:x-ex,x1:x+ex,z0:z-ez,z1:z+ez,lo:y-s[1]/2,hi:y+s[1]/2,what})}
 for(const q of free.chunks)for(const b of q.blocks)add(q.x+b.p[0],b.p[1],q.z+b.p[2],b.s,b.pose)
 for(const l of free.lines)for(const b of l.blocks)add(l.x+b.p[0],l.y+b.p[1],l.z+b.p[2],b.s,0,l.name)
 const things=[...c.objects.filter(o=>o.y===undefined),...free.furniture,...free.things].filter(o=>!/^Underground|^Station roundel|^Platform/.test(o.master)&&(o.y===undefined||o.y>-1.5))
 for(const o of free.things)assert.ok(masterOf(o.master),'no master called '+o.master)
 for(const o of things){const r=roomOf(o.master,o.own,o.turn);if(r[0]<r[2])out.push({x0:o.x+r[0],x1:o.x+r[2],z0:o.z+r[1],z1:o.z+r[3],lo:o.y??0,hi:(o.y??0)+1.9,what:o.master})}
 return {out,free}
}
function walkDown(map,t,k,e){
 const {out:all,free}=k.laid??=around(map,t,k),at=(u,v)=>k.at(e*u,v),[gx,gz]=at(E+1,0),g=free.net.ground(gx,gz)+.11,P=tubeRail(t)+tubeFloor,n=Math.round((g-P)/.188),h=(g-P)/n,bad=[],[ax,az]=at(E+5,-2),[bx,bz]=at(E-13,2),out=all.filter(b=>meets(b,{x0:Math.min(ax,bx),x1:Math.max(ax,bx),z0:Math.min(az,bz),z1:Math.max(az,bz)}))
 for(let u=E+4;u>E-9.4-3;u-=.19){const step=Math.max(0,Math.min(n,Math.ceil((E-u)/.285))),y=u>=E?g:g-step*h
  for(const v of [-1.1,0,1.1]){const [x,z]=at(u,v),here=out.filter(b=>x>b.x0-.22&&x<b.x1+.22&&z>b.z0-.22&&z<b.z1+.22),wall=here.find(b=>b.hi>y+.5&&b.lo<y+1.72);if(wall)bad.push(wall.what+' in the way '+(E-u).toFixed(1)+' m in');if(!here.some(b=>Math.abs(b.hi-y)<.35))bad.push('no floor '+(E-u).toFixed(1)+' m in')}}
 return bad
}
test('no way down is under a road or pavement, in water, or below anything that stands there',()=>{
 checkRails(m);const holes=tubeHoles(m),lands=tubeLandings(m),bad=[];assert.ok(holes.length>=24)
 for(const h of holes){for(let x=h.x0-.3;x<=h.x1+.31;x+=.45)for(let z=h.z0-.3;z<=h.z1+.31;z+=.45){const o=net.look(x,z);if(o.top&&o.d<o.top.r.t.band)bad.push(h.name+' under '+(o.top.r.w.name??o.top.r.w.type));if(net.water&&!net.water.dry(x,z,1,net.land(x,z)))bad.push(h.name+' in water')}
  if(holes.some(o=>o!==h&&meets(o,h)))bad.push(h.name+' twice')}
 for(const b of m.buildings){const f=footprint(b);for(const l of lands)if(meets(f,l))bad.push(l.name+' and '+b.master)}
 for(const o of m.objects)if(o.y===undefined){const r=roomOf(o.master,o.own,o.turn);if(r[0]<r[2])for(const h of holes)if(meets({x0:o.x+r[0],x1:o.x+r[2],z0:o.z+r[1],z1:o.z+r[3]},h,.3))bad.push(h.name+' and '+o.master)}
 for(const s of [...(m.spots??[]),...m.cars])for(const h of holes)if(meets({x0:s.x-1,x1:s.x+1,z0:s.z-1,z1:s.z+1},h,.6))bad.push(h.name+' and a parked car')
 assert.deepEqual([...new Set(bad)],[])
})
test('a person can walk from the street down to every platform',()=>{
 const bad=[];for(const t of m.tubes)for(const k of tubeStations(t))for(const e of k.doors){const l=walkDown(m,t,k,e);if(l.length)bad.push(t.name+', '+k.name+' '+e+': '+[...new Set(l)].slice(0,4).join('; '))}
 assert.deepEqual(bad,[])
})
test('a sign shows its own line, not the one it was drawn with',()=>{for(const master of ['Line map','Underground entrance'])assert.equal(specOf({master,own:{title:'Eastgate',line:'Docklands line',stops:'Basin Point|Eastgate',metro:0}}).line,'Docklands line')})
test('tunnels never meet, and each has ground over it',()=>{
 const lines=m.tubes.flatMap(t=>[5,-5].map(off=>({t,p:tubeLine(t,off,4)}))),seg=(a,b,c,d)=>{const o=(p,q,r)=>(q[0]-p[0])*(r[2]-p[2])-(q[2]-p[2])*(r[0]-p[0]);return o(a,b,c)*o(a,b,d)<0&&o(c,d,a)*o(c,d,b)<0}
 lines.forEach((a,i)=>lines.slice(i+1).forEach(b=>{if(a.t!==b.t)for(let j=1;j<a.p.length;j++)for(let k=1;k<b.p.length;k++)assert.ok(!seg(a.p[j-1],a.p[j],b.p[k-1],b.p[k]),a.t.name+' meets '+b.t.name)}))
 for(const {t,p} of lines)for(let i=1;i<p.length;i++){const [a,b]=[p[i-1],p[i]],n=Math.max(1,Math.ceil(Math.hypot(b[0]-a[0],b[2]-a[2])/4));for(let j=0;j<=n;j++){const [x,y,z]=a.map((v,c)=>v+(b[c]-v)*j/n);assert.ok(net.ground(x,z)-y>4.4,t.name+' comes up at '+Math.round(x)+','+Math.round(z))}}
 const l=railLines(m,net);assert.ok(l.length<=16&&l.reduce((a,v)=>a+v.trains.length,0)<=24)
})
test('a road laid over a way down is cut round it',()=>{
 const o=newMap('Stairs');addWay(o,'Street',[{x:-200,z:0},{x:200,z:0}]);o.tubes=[{name:'Test',x0:-150,z0:.375,x1:150,z1:240.375,r:70,deep:9,stations:[{name:'Under',x:0,z:.375}]}]
 const t=o.tubes[0];for(const e of [1,-1])assert.deepEqual(walkDown(o,t,tubeStations(t)[0],e).filter(s=>/ground/.test(s)),[])
})
