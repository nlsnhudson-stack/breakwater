import test from 'node:test'
import assert from 'node:assert/strict'
import fs from 'node:fs'
import os from 'node:os'
import path from 'node:path'
import {createHash} from 'node:crypto'
process.env.STUDIO_VEHICLES=fs.mkdtempSync(path.join(os.tmpdir(),'shelves-'))
const F=await import('../fleet.mjs'),T=await import('../trains.mjs'),L=await import('../people/looks.mjs'),{construct,defaults,normal}=await import('../construct.mjs'),{masterOf,masters}=await import('../masters.mjs'),{postTable,poses,wear}=await import('../posts.mjs'),{transact}=await import('../model.mjs'),M=await import('../maps.mjs'),W=await import('../wayedit.mjs'),{packMap}=await import('../mappack.mjs')
await import('../store.mjs')
const Y=await import('../shipshelf.mjs'),P=await import('../shipplates.mjs'),D=await import('../shipdesigns.mjs'),{ships,shipNames,shipTable}=await import('../ships.mjs')
test.after(()=>fs.rmSync(process.env.STUDIO_VEHICLES,{recursive:true,force:true}))

test('a chosen person is dressed as the game dresses them',()=>{
 // Check the shared palettes before comparing all 2048 looks in every job.
 const game=fs.readFileSync(new URL('../native/figures.inc',import.meta.url),'utf8')
 const studio=fs.readFileSync(new URL('../people/looks.mjs',import.meta.url),'utf8')
 for(const key of ['tops','knits','shirts','bottoms','denims','accents','shoes','eyes']){
  const colours=s=>s.split(',').map(Number)
  assert.deepEqual(colours(studio.split(key+'=[')[1].split(']')[0]),colours(game.split(key+'[]={')[1].split('}')[0]),key)
 }
 const slots=['Skin','Hair','Top','Bottom','Shoe','Trim','White','Eye','Under','Prop','Sole','Hat','Screen','Brow'],digest=jobs=>{const h=createHash('sha1');for(const as of jobs)for(let i=0;i<L.looks;i++){const l=L.dress(L.seedOf(i),as);h.update(slots.map(k=>l.colour[k].toString(16)).join()+[...l.kit].sort()+[...l.wear].sort()+Math.round(l.tall*1000)+l.woman)}return h.digest('hex')}
 // The park's entertainers came later, so they have their own answer and leave everyone else's alone.
 const show=wear.indexOf('clown');assert.equal(digest(wear.slice(0,show)),'ac44d9dc070f57e94740f2b5b1211f3388da0ec4')
 assert.deepEqual(wear.slice(show),['clown','mascot','pirate','cowboy','spaceman','bugler','drummer']);assert.equal(digest(wear.slice(show)),'5214dfe5a75ae240276fad529ea4d8cd6e6e29db')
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
test('a ship comes through Studio with every plate as it was',()=>{
 for(const k of Object.keys(D.designs)){const was=D.platesOf(k),back=Y.openShip(k).blocks.map(P.toPlate);assert.equal(back.length,was.length);for(let i=0;i<was.length;i++)for(const v of ['x','y','z','l','h','w','rgb','mat','tags'])if((was[i][v]>>>0)!==(back[i][v]>>>0)||was[i][v]!==back[i][v]&&v!=='mat')assert.fail(k+' '+i+' '+v+' '+was[i][v]+' '+back[i][v])}
 const {data}=D.shipData('Trawler');assert.deepEqual(Y.saveShip(Y.openShip('Trawler')),{name:'Trawler',gone:0,made:0});assert.ok(D.shipData('Trawler').data.equals(data));assert.equal(Y.savedShips().length,0)
})
test('a changed ship sails on every map, and the original can come back',()=>{
 const d=Y.openShip('Trawler'),n=d.blocks.length,was=D.shipData('Trawler').data,flat=d.blocks.find(b=>!b.bent),bent=d.blocks.find(b=>b.bent)
 let e=transact(d,[{op:'delete',where:{id:flat.id}},{op:'set',where:{id:bent.id},color:'#ff00ff'},{op:'add',p:[0,6,0],s:[1,2,1],color:'#00ff00',mat:4,part:'Mast'}]).doc
 assert.throws(()=>transact(d,[{op:'scale',where:{id:bent.id},by:[2,1,1]}]),/slope or curve/)
 assert.deepEqual(Y.saveShip(e),{name:'Trawler',gone:2,made:2});assert.equal(D.shipData('Trawler').plates,n);assert.ok(!D.shipData('Trawler').data.equals(was))
 const again=Y.openShip('Trawler');assert.equal(again.blocks.filter(b=>b.color==='#ff00ff'&&b.bent===bent.bent).length,1);assert.equal(again.blocks.filter(b=>b.part.includes('Outside')&&b.color==='#00ff00').length,1)
 assert.deepEqual(Y.saveShip(again),{name:'Trawler',gone:2,made:2},'saving twice changes nothing more')
 assert.equal(Y.resetShip('Trawler').blocks.length,n);assert.ok(D.shipData('Trawler').data.equals(was))
 assert.throws(()=>Y.saveShip({...d,blocks:[...d.blocks,{id:'u1',p:[400,0,0],s:[1,1,1],color:'#ffffff',mat:4,part:'Far'}]}),/too far/)
 assert.throws(()=>Y.saveShip({...d,blocks:[...d.blocks,{id:'u1',p:[0,5,0],s:[1,1,1],color:'#ffffff',mat:6,part:'Man',model:true}]}),/crew/)
 assert.ok(D.shipData('Trawler').data.equals(was),'a ship that is refused changes nothing')
})
test('a ship of your own stands beside the one it came from',()=>{
 const red=transact(Y.openShip('Motor boat'),[{op:'add',p:[0,3,0],s:[1,.2,1],color:'#ff0000',mat:4,part:'Roof'}]).doc,own=Y.newShip(red,'Sea Fox');assert.equal(own.base,'Motor boat');assert.equal(own.blocks.length,843)
 assert.ok(shipNames.includes('Sea Fox')&&ships['Sea Fox'].drawn);assert.equal(D.shipData('Motor boat').plates,842);assert.equal(D.shipData('Sea Fox').name,'Sea Fox');assert.equal(D.shipData('Sea Fox').data.toString('latin1',48,55),'Sea Fox')
 assert.throws(()=>Y.newShip(red,'trawler'),/already/);assert.throws(()=>Y.newShip(red,'../x'),/Use a name/)
 const m=M.newMap('Harbour');m.ships=[{id:'s1',kind:'Sea Fox',pts:[{x:0,z:0}]},{id:'s2',kind:'Motor boat',pts:[{x:30,z:0}]}];M.checkMap(m);assert.deepEqual(shipTable(m,{}).ships.map(s=>s.vessel),[10,11])
 const twin=Y.newShip(Y.openShip('Sea Fox'),'Sea Hare');assert.equal(twin.base,'Motor boat');assert.equal(twin.blocks.length,843)
 assert.equal(Y.resetShip('Sea Hare').blocks.length,842);assert.ok(shipNames.includes('Sea Hare'));Y.removeShip('Sea Hare');Y.removeShip('Sea Fox');assert.ok(!shipNames.includes('Sea Fox'));assert.throws(()=>Y.removeShip('Trawler'),/your own/);assert.throws(()=>Y.openShip('Sea Fox'),/no ship/)
})
