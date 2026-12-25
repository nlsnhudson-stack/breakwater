import test from 'node:test'
import assert from 'node:assert/strict'
import '../store.mjs'
import * as M from '../maps.mjs'
import * as Free from '../wayedit.mjs'
import * as W from '../maptools.mjs'
import {mapHistory} from '../maphistory.mjs'
const town=()=>{const m=M.newMap('Test');Free.addWay(m,'Street',[{x:-150,z:0},{x:150,z:0}]);return m}
test('undo and redo put back exactly what changed',()=>{
 const m=town(),h=mapHistory(m),a=JSON.stringify(m);assert.equal(h.note(),false)
 W.homesAlong(m,m.ways[0],'Village lane');assert.ok(h.note());const b=JSON.stringify(m)
 m.buildings.splice(1,2);m.buildings[0].x+=1;m.traffic=3;h.note();const c=JSON.stringify(m)
 h.undo();assert.deepEqual(JSON.parse(JSON.stringify(m)),JSON.parse(b));h.undo();assert.deepEqual(JSON.parse(JSON.stringify(m)),JSON.parse(a));h.redo();h.redo();assert.deepEqual(JSON.parse(JSON.stringify(m)),JSON.parse(c))
 m.ways=[];m.hills=[{x:1}];h.revert();assert.deepEqual(JSON.parse(JSON.stringify(m)),JSON.parse(c));assert.deepEqual(h.steps,[2,0])
})
test('every kind of street builds mixed homes that keep out of each other and the road',()=>{
 for(const k of Object.keys(W.streets)){const m=town(),n=W.homesAlong(m,m.ways[0],k,{seed:5});assert.ok(n>8,k+' '+n);M.checkMap(m)
  const f=m.buildings.map(b=>M.footprint(b)),net=Free.netOf(m);f.forEach((a,i)=>{assert.ok(Math.min(...[[a.x0,a.z0],[a.x1,a.z0],[a.x0,a.z1],[a.x1,a.z1]].map(p=>Math.abs(p[1])))>4.25,k);f.forEach((b,j)=>j>i&&assert.ok(!(a.x0<b.x1-.05&&a.x1>b.x0+.05&&a.z0<b.z1-.05&&a.z1>b.z0+.05),k+' homes overlap'))})
  if(W.streets[k].list.length>1)assert.ok(new Set(m.buildings.map(b=>b.master)).size>1,k+' is all one house');assert.throws(()=>W.homesAlong(m,m.ways[0],k),/no room/)}
})
test('a garden can be given and taken away',()=>{
 const m=town(),b=M.placeBuilding(m,{master:'Edwardian villa',setback:5},Free.plotBeside(m,{master:'Edwardian villa',setback:5},0,12));W.giveGarden(m,b);assert.ok(W.gardenOf(m,b));assert.ok(m.areas.length>2);W.removeGarden(m,b);assert.equal(m.areas.length+m.objects.length,0)
})
test('stations need straight track and start the trains',()=>{
 const m=M.newMap('Rail');Free.addWay(m,'Railway',[{x:-300,z:0},{x:0,z:0},{x:300,z:0}]);W.addStation(m,-280,0);assert.equal(m.ways[0].trains,undefined);W.addStation(m,100,1);assert.ok(m.ways[0].trains);assert.throws(()=>W.addStation(m,110,0),/already/);M.checkMap(m)
 const c=M.newMap('Bend');Free.addWay(c,'Railway',[{x:0,z:0},{x:200,z:200},{x:500,z:220}]);assert.throws(()=>W.addStation(c,100,100),/straight/)
})
test('crossings, stops and lights keep sensible distances',()=>{
 const m=town();Free.addWay(m,'Street',[{x:0,z:0},{x:0,z:150}]);assert.equal(W.toggleZebra(m,60,0),true);assert.equal(W.toggleZebra(m,61,0),false);assert.equal(m.ways[0].zebra,undefined);assert.throws(()=>W.toggleZebra(m,4,0),/junction/)
 W.busStop(m,60,5);assert.throws(()=>W.busStop(m,90,5),/already|metres away/);W.busStop(m,60,-5);assert.equal(m.objects.length,2);assert.equal(W.trafficLights(m,1,1),4);assert.equal(W.trafficLights(m,1,1),0);assert.equal(m.objects.length,2)
})
test('water, a bridge over it and ships on it',()=>{
 const m=M.newMap('River');Free.addWater(m,'River',[{x:0,z:-400,w:60},{x:0,z:400,w:60}]);Free.addWay(m,'Main road',[{x:-300,z:0},{x:300,z:0}]);assert.ok(W.crossesWater(m,m.ways[0]));W.setBridge(m,m.ways[0].id,'Stone');assert.equal(m.ways[0].bridge.style,'Stone');assert.ok(m.ways[0].pts.some(p=>p.up===5))
 W.setBridge(m,m.ways[0].id,'Truss');assert.equal(m.ways[0].bridge.style,'Truss');W.setBridge(m,m.ways[0].id,'None');assert.ok(!m.ways[0].pts.some(p=>p.up))
 W.placeShip(m,'Motor boat',[{x:0,z:-300},{x:0,z:300}]);assert.deepEqual(W.shipTrouble(m),[]);W.placeShip(m,'Motor boat',[{x:8,z:0}],{turn:90});assert.ok(W.shipTrouble(m).length);assert.throws(()=>W.placeShip(m,'Motor boat',[{x:200,z:0}]),/water/)
})
test('street furniture can be put out again without piling up, and a piece cut out',()=>{
 const m=town();W.homesAlong(m,m.ways[0],'Thirties suburb');const own={id:'o'+m.next++,master:'Telephone box',x:-140,z:5.6,turn:0};m.objects.push(own);const all={x0:-200,z0:-200,x1:200,z1:200},n=W.dress(m,all),t=m.objects.length;assert.ok(n>10);W.dress(m,all);assert.ok(Math.abs(m.objects.length-t)<4);W.undress(m,all);assert.ok(m.objects.includes(own));assert.ok(!m.objects.some(o=>o.dress))
 const half=W.cut(m,{x0:0,z0:-100,x1:150,z1:100});assert.ok(half.buildings.length<m.buildings.length&&half.buildings.length>2);M.checkMap(half)
})
