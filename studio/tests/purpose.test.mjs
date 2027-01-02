// Buildings have something for people to do: desks, tills, kitchens, queues.
import test from 'node:test'
import assert from 'node:assert/strict'
import fs from 'node:fs'
import {floorsOf,kindsOf} from '../tools/building-audit.mjs'
import {tradeOf} from '../shopkit.mjs'
const folk=(m,own)=>floorsOf(m,own).reduce((a,f)=>{for(const [p,v] of Object.entries(f.people))a[p]=(a[p]??0)+v;return a},{})
const some=(o,...k)=>k.reduce((a,p)=>a+(o[p]??0),0)
test('Offices have people working at desks, and floors that differ',()=>{
 for(const m of ['Glass tower','City offices','Round tower']){const f=floorsOf(m,{seed:1}),w=folk(m,{seed:1});assert.ok(some(w,'type')>20,m+' has desks in use');assert.ok(kindsOf(f)>=3,`${m} has ${kindsOf(f)} kinds of floor`)}
})
test('Shops have somebody at the till and somebody buying',()=>{
 for(const title of ['Boots','Books','Bakery','Nandos','KFC','Pizza Express','Wagamama']){const w=folk('Shop parade',{title,floors:2});assert.ok(some(w,'serve','cook')>0,title+' has staff');assert.ok(some(w,'browse','wait','sit')>0,title+' has customers')}
})
test('A restaurant that fills a building has a kitchen, a counter and seats',()=>{
 for(const title of ['Nandos','Pizza Express','McDonalds']){const w=folk('Retail unit',{title});assert.ok(some(w,'cook')>0,title+' has cooks');assert.ok(some(w,'serve')>0,title+' has staff');assert.ok(some(w,'sit')>=12,title+' has people eating')}
})
test('The airport has queues for check-in and the gates, and staff on both',()=>{
 const w=folk('Airport terminal',undefined);assert.ok(some(w,'queue')>=30);assert.ok(some(w,'serve')>=12);assert.ok(some(w,'clip')>=3);assert.ok(some(w,'sit')>=100)
})
test('The map has restaurants in many of its streets, and bridges that meet the terminal',()=>{
 const m=JSON.parse(fs.readFileSync(new URL('../maps/British map.bwmap',import.meta.url),'utf8')),eat=m.buildings.filter(b=>['Diner','Restaurant'].includes(tradeOf(b.own?.title))&&/^(Shop parade|Retail unit)$/.test(b.master))
 assert.ok(eat.filter(b=>/^Nando/.test(b.own.title)).length>=12);assert.ok(eat.length>=50,'only '+eat.length)
 for(const o of m.objects.filter(o=>o.master==='Air bridge'))assert.equal(o.z,50)
})
