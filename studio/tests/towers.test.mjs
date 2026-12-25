// Every tall building can be walked, from the street to its highest floor.
import test from 'node:test'
import assert from 'node:assert/strict'
import '../store.mjs'
import {pieces} from '../masters.mjs'
import {doorGroups} from '../doors.mjs'
const cell=2,G=.1,half=.255
// The highest floor somebody can reach on foot. Doors count as open.
export function climb(rows){
 const H=new Map();let X0=1e9,X1=-1e9,Z0=1e9,Z1=-1e9
 const bl=rows.filter(q=>!q.door&&!q.taper&&q.s[1]>0);for(const q of bl){X0=Math.min(X0,q.p[0]-q.s[0]/2);X1=Math.max(X1,q.p[0]+q.s[0]/2);Z0=Math.min(Z0,q.p[2]-q.s[2]/2);Z1=Math.max(Z1,q.p[2]+q.s[2]/2);for(let i=Math.floor((q.p[0]-q.s[0]/2-.3)/cell);i<=Math.floor((q.p[0]+q.s[0]/2+.3)/cell);i++)for(let k=Math.floor((q.p[2]-q.s[2]/2-.3)/cell);k<=Math.floor((q.p[2]+q.s[2]/2+.3)/cell);k++){const key=i+','+k;(H.get(key)??H.set(key,[]).get(key)).push(q)}}
 const near=(x,z)=>H.get(Math.floor(x/cell)+','+Math.floor(z/cell))??[],over=(q,x,z)=>Math.abs(q.p[0]-x)<q.s[0]/2+half-.001&&Math.abs(q.p[2]-z)<q.s[2]/2+half-.001
 const free=(x,y,z)=>!near(x,z).some(q=>over(q,x,z)&&q.p[1]+q.s[1]/2>y+.036&&q.p[1]-q.s[1]/2<y+1.72)
 const floor=(x,z,y)=>{let best=0;for(const q of near(x,z))if(over(q,x,z)){const t=q.p[1]+q.s[1]/2;if(t<=y+.3&&t>best)best=t}return best}
 const seen=new Set(),Q=[];let top=0;const push=(i,k,y)=>{const key=i+','+k+','+Math.round(y*10);if(!seen.has(key)){seen.add(key);Q.push([i,k,y]);if(y>top)top=y}}
 for(let x=X0-1;x<=X1+1;x+=.5)push(Math.round(x/G),Math.round((Z0-1)/G),0)
 while(Q.length){const [i,k,y]=Q.pop();for(const [a,c] of [[1,0],[-1,0],[0,1],[0,-1]]){const I=i+a,K=k+c,x=I*G,z=K*G;if(x<X0-1.5||x>X1+1.5||z<Z0-1.5||z>Z1+1.5)continue;const ny=floor(x,z,y);if(!free(x,ny,z)||(ny>y&&!free(i*G,ny,k*G)))continue;push(I,K,ny)}}
 return top
}
const floors=6,square=6+3.6*(floors-2),list=[
 ...[0,1,2,3].map(seed=>['Glass tower',{width:[34,38,32,36][seed],seed,title:'Meridian'},square+3.6]),
 ...[0,1,2,3].map(seed=>['Stepped tower',{width:[34,38,28,36][seed],seed},square]),
 ...[1,2].map(seed=>['Spire tower',{width:46,seed},square]),
 ...[0,1,2].map(seed=>['Round tower',{width:36,seed},5.6+3.7*(floors-2)]),
 ...[0,1,2].flatMap(seed=>[24,44].map(width=>['City offices',{width,seed,title:'Barings'},4.18+3.28*(floors-1)])),
 ...[1,2,3].map(seed=>['Apartment tower',{width:28,seed},3.78+3.08*(floors-1)]),['Office block',{},7],['Grand hotel',{floors:5},9]
]
for(const [master,own,least] of list)test(master+' '+JSON.stringify(own)+' can be walked to the top',()=>{
 const rows=pieces({master,own:{floors,...own}}),top=climb(rows);assert.ok(top>=least-.05,`reached ${top.toFixed(2)} m of ${least.toFixed(2)}`)
 if(/tower|City/.test(master))assert.ok(doorGroups(rows.filter(b=>b.p[1]<3)).size>=2,'front doors that open')
})
