// The flights that only pass over keep clear of each other and of the jets that land.
import test from 'node:test'
import assert from 'node:assert/strict'
import {airTable,checkAir,dayOf,flightKeys,passingKeys,passingOf,whereIs} from '../airfield.mjs'
// Albion Airport's own four, as tools/airport.mjs lays them.
const readMap=()=>({x:-3300,z:-160,half:640,taxi:72,turnround:401,stands:[],jets:[6,1,2,2].map((model,i)=>({model,stand:{x:-3462+108*i,z:22},side:i%2?1:-1,wide:[1,1.1,1.25,1][i],high:[0,70,35,110][i],start:i*175}))})
test('flights passing over',()=>{
 const air=readMap(),{period}=dayOf(air),over=passingOf(air);checkAir(air);assert.ok(over.length>=6)
 const all=[...air.jets.map(j=>({k:flightKeys(air,j),start:j.start??0})),...over.map(p=>({k:passingKeys(air,p),start:p.start??0}))]
 for(const v of all.slice(air.jets.length)){const a=v.k[0],b=v.k.at(-1);assert.equal(b[0],period);for(const i of [1,2,3])assert.ok(Math.abs(a[i]-b[i])<.01,'It joins up with itself')
  for(const k of v.k){const speed=Math.hypot(k[4],k[6]);assert.ok(speed>45&&speed<240,`A pace it can fly: ${speed.toFixed(0)}`)}}
 let near=1e9,who='';for(let t=0;t<period;t+=.5){const p=all.map(v=>whereIs(v.k,(t+v.start)%period));for(let a=0;a<p.length;a++)for(let b=Math.max(a+1,air.jets.length);b<p.length;b++){const d=Math.hypot(...[0,1,2].map(i=>p[a][i]-p[b][i]));if(d<near){near=d;who=`${a} and ${b} at ${t}`}}}
 assert.ok(near>75,`${near.toFixed(0)} m between ${who}`)
 const t=airTable({air});assert.equal(t.readUInt32LE(4),air.jets.length+over.length);for(let i=0;i<over.length;i++)assert.ok(t.readUInt32LE(32+16*(air.jets.length+i))&256)
 assert.throws(()=>checkAir({...air,passing:[{...over[0],high:9}]}))
})
