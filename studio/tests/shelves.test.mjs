import test from 'node:test'
import assert from 'node:assert/strict'
import fs from 'node:fs'
import os from 'node:os'
import path from 'node:path'
import {createHash} from 'node:crypto'
process.env.STUDIO_VEHICLES=fs.mkdtempSync(path.join(os.tmpdir(),'shelves-'))
const F=await import('../fleet.mjs'),T=await import('../trains.mjs'),L=await import('../people/looks.mjs'),{construct,defaults,normal}=await import('../construct.mjs'),{masterOf,masters}=await import('../masters.mjs'),{postTable,poses,wear}=await import('../posts.mjs'),{transact}=await import('../model.mjs'),M=await import('../maps.mjs'),W=await import('../wayedit.mjs'),{packMap}=await import('../mappack.mjs')
await import('../store.mjs')
test.after(()=>fs.rmSync(process.env.STUDIO_VEHICLES,{recursive:true,force:true}))

test('a chosen person is dressed as the game dresses them',()=>{
 // Worked out by the game's own F::dress for people 0 to 2047 in every line of work.
 const slots=['Skin','Hair','Top','Bottom','Shoe','Trim','White','Eye','Under','Prop','Sole','Hat','Screen','Brow'],h=createHash('sha1')
 for(const as of wear)for(let i=0;i<L.looks;i++){const l=L.dress(L.seedOf(i),as);h.update(slots.map(k=>l.colour[k].toString(16)).join()+[...l.kit].sort()+[...l.wear].sort()+Math.round(l.tall*1000)+l.woman)}
 assert.equal(h.digest('hex'),'WANTED')
})
test('people on the shelf stand on the ground, with only a stud left in the map',()=>{
 for(const [as] of Object.entries(L.lines))for(const pose of Object.keys(L.actions)){
  const {blocks}=construct(normal({...defaults('Object','person'),as,pose,seed:1234})),low=Math.min(...blocks.map(b=>b.p[1]-b.s[1]/2)),high=Math.max(...blocks.map(b=>b.p[1]+b.s[1]/2))
  assert.ok(low>-.001&&low<.02&&high>.7&&high<2.6,as+' '+pose+' '+low+' '+high);assert.equal(blocks.filter(b=>!b.model).length,1);assert.ok(blocks.every(b=>b.s.every(v=>v>0)))
  const t=postTable(blocks);assert.equal(t.length,10);assert.equal(t[7]&31,poses.indexOf(pose));assert.equal(t[8],wear.indexOf(as)|128);assert.equal(t[9]+(t[7]>>5)*256,1234)
 }
 assert.throws(()=>normal({...defaults('Object','person'),as:'king'}),/Unknown/)
 assert.ok(masters().filter(m=>m.spec.object==='person').length>=25)
})
test('a map keeps the person that was chosen for each copy',()=>{
 const m=M.newMap('People');M.drawRoad(m,[[0,0],[1,0]]);const a=M.addObject(m,'Police officer',0,9,1);a.own={as:'nurse',pose:'phone',seed:2047}
 const {data}=packMap(m),b=[poses.indexOf('phone')|7<<5,wear.indexOf('nurse')|128,255];assert.ok(data.includes(Buffer.from(b)))
})
test('a changed carriage runs on every map and stands wherever it was put',()=>{
 const d=F.openTrain('Train coach'),n=d.blocks.length;assert.equal(F.changedTrains().length,0)
 const out=transact(d,[{op:'add',p:[0,4.2,0],s:[1,.4,1],color:'#ff0000',mat:4,part:'Roof'}]).doc;F.saveVehicle(out)
 assert.equal(F.openTrain('Train coach').blocks.length,n+1);assert.equal(F.openTrain('Train coach',true).blocks.length,n);assert.equal(F.madeList().length,0,'it is not one of your own vehicles')
 assert.equal(construct(masterOf('Standing train coach').spec).blocks.length,n+1)
 const dir=fs.mkdtempSync(path.join(os.tmpdir(),'place-'));try{F.placeVehicles(dir,[]);assert.ok(fs.readFileSync(dir+'/map-vehicle-65.dat').equals(F.packFleet(F.openTrain('Train coach')).out));assert.ok(!fs.readFileSync(dir+'/map-vehicle-65.dat').equals(F.packFleet(d).out))}finally{fs.rmSync(dir,{recursive:true})}
 assert.throws(()=>F.newVehicle(d,'My coach'),/rails/);assert.throws(()=>F.newVehicle(F.openFleet(20,true),'train coach'),/already/)
 F.resetVehicle('Train coach');assert.equal(F.changedTrains().length,0);assert.equal(construct(masterOf('Standing train coach').spec).blocks.length,n)
})
test('a standing carriage goes onto the nearest track',()=>{
 const m=M.newMap('Siding');W.addWay(m,'Railway',[{x:-100,z:0},{x:100,z:0}]);const p=W.trackBeside(m,10,3);assert.equal(p.turn,0);assert.ok(Math.abs(Math.abs(p.z)-2.1)<.01&&p.z>0,JSON.stringify(p));assert.equal(W.trackBeside(m,10,-3,true).turn,2);assert.ok(W.trackBeside(m,10,-3).z<0)
 assert.equal(W.trackBeside(m,10,60),undefined);const up=M.newMap('Up');W.addWay(up,'Railway',[{x:0,z:-100},{x:0,z:100}]);assert.equal(W.trackBeside(up,2,5).turn,1)
 const bend=M.newMap('Bend');W.addWay(bend,'Railway',[{x:0,z:0},{x:100,z:100}]);assert.throws(()=>W.trackBeside(bend,50,50),/straight/)
})
