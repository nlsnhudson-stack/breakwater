import {swung} from '../doors.mjs'
import test from 'node:test'
import assert from 'node:assert/strict'
import fs from 'node:fs'
import {draw,Frame} from '../bell-frame.mjs'
import {lots,recipes,uses} from '../bell-recipes.mjs'
import {loadBell,compile,buildOn,originalOf,plots,freshen} from '../store.mjs'
import {project,transact,audit,bounds,skins} from '../model.mjs'
import {scene} from '../scenes.mjs'
import {rideThings} from '../rides.mjs'
import {parkSets} from '../parksets.mjs'
import {construct,defaults,limits,normal,fitWall,doorways,buildingStyles,originals,styles,rooms,objects,flats,looks} from '../construct.mjs'
import {relief,grade,shimmer,standard,unrooted} from '../relief.mjs'
const rowsOf=out=>{const n=out.readUInt32LE();return Array.from({length:n},(_,j)=>({flags:out.readUInt32LE(4+36*j+32),group:out.readUInt32LE(4+36*j+28),key:out.readInt32LE(4+36*n+4*(n+j))}))}
const fresh=Object.keys(styles)

test('all 34 Bell Street buildings are rebuilt block for block',()=>{
 let total=0,slabs=0
 for(const l of lots){
  const src=loadBell(l.owner),placed=draw(()=>recipes.building(new Frame().sub(l.x,.18,-l.z,l.turn),l.owner,uses.indexOf(l.type),l.w,l.floors,l.color,l.work))
  // Thirteen houses also own one path slab, laid by the street's garden recipe.
  const extra=src.blocks.slice(placed.length);slabs+=extra.length;total+=placed.length
  assert.ok(extra.length<2&&extra.every(b=>b.mat===0&&b.p[1]+src.origin[1]<.4),l.type+' '+l.owner)
  const groups=new Map()
  for(const [n,a] of placed.entries()){
   const b=src.blocks[n],where=l.owner+' #'+n+' '+a.trail.join('/')
   for(let k=0;k<3;k++)assert.ok(Math.abs(b.p[k]+src.origin[k]-a.p[k])<.002&&Math.abs(b.s[k]-a.s[k])<.002,where)
   assert.equal(a.mat,b.mat,where);assert.equal(a.taper>>>0,b.taper>>>0,where);assert.equal(a.level,b.floor,where)
   assert.equal(!!a.item,!!b.key,where)
   if(a.item){if(groups.has(a.item))assert.equal(groups.get(a.item),b.key,where);groups.set(a.item,b.key)}
   // The pack holds colours as they are before the street repaints itself.
   assert.equal('#'+a.rgb.toString(16).padStart(6,'0'),b.color,where)
   assert.equal(a.skin||0,b.skin||0,where)
  }
 }
 assert.deepEqual([total,slabs],[59783,13])
})
test('loose furniture holds together by the engine rule, as every Bell Street piece does',()=>{
 for(const l of lots)assert.deepEqual(unrooted(loadBell(l.owner).blocks.map(b=>b.key?{...b,item:b.key}:b)),[],l.type)
 for(const o in objects)for(const end of [0,1]){const range=Object.fromEntries(Object.entries(objects[o].range??{}).map(([k,v])=>[k,v[end]]));assert.deepEqual(unrooted(construct({...defaults('Object',o),...range}).blocks),[],o)}
 for(const s of fresh)assert.deepEqual(unrooted(construct({...defaults('Building',s),seed:11}).blocks),[],s)
})
test('every new building is complete: no loose parts, nothing duplicated, all rooms usable',()=>{
 for(const style of fresh)for(const seed of [3,18]){
  const d=transact(project('Check'),[{op:'construct',spec:{...defaults('Building',style),seed}}]).doc,a=audit(d),made=construct({...defaults('Building',style),seed})
  assert.deepEqual([a.islands.length,a.duplicate.length],[0,0],style+' '+seed)
  assert.ok(made.rooms.length,style)
  for(const r of made.rooms){assert.ok(r.reachable,style+' '+r.type);assert.deepEqual(r.lacks,[],style+' '+seed+' level '+r.level+' '+r.type)}
 }
})
test('narrow, wide, low and tall buildings all build',()=>{
 for(const style of buildingStyles)for(const interior of originals.includes(style)?['Bell Street','Empty']:['Furnished','Bell Street','Empty']){
  const m=limits(style,interior)
  for(const width of m.width)for(const floors of [m.floors[0],3])assert.ok(construct({...defaults('Building',style),width,floors:Math.max(m.floors[0],Math.min(floors,m.floors[1])),interior}).blocks.length>100,style)
 }
})
// Three storeys hold every kind of floor the tower has: entrance, middle and top.
const block=(o={})=>construct({...defaults('Building',flats),floors:3,...o})
test('the Del Boy flats keep one interior behind every front',()=>{
 const outside=/Masonry|Structure|Cladding|Window|Balcony|Entrance|String course|Quoins|Cornice|Railings|Tower roof|Curtains|Level \d$/
 const inside=o=>block(o).blocks.filter(b=>!outside.test(b.part)).map(b=>[b.part,b.color,b.mat,b.skin,...b.p,...b.s].join())
 const names=Object.keys(looks),first=inside({look:names[0]});assert.ok(first.length>5000);assert.equal(names.length,4)
 for(const look of names.slice(1))assert.deepEqual(inside({look,scheme:looks[look].scheme}),first,look)
 const fronts=names.map(look=>JSON.stringify(block({look,scheme:looks[look].scheme}).blocks.filter(b=>/Cladding|Balcony/.test(b.part)).map(b=>[b.color,...b.p,...b.s])))
 assert.equal(new Set(fronts).size,4)
})
test('every flat has all its rooms, and every front is sound and deep',()=>{
 for(const look of Object.keys(looks))for(const [seed,width] of [[7,12.54],[31,12.4],[4,16]]){
  const m=block({look,scheme:looks[look].scheme,seed,width}),where=look+' '+seed+' '+width,bs=m.blocks.map((b,id)=>({...b,id}))
  for(let flat=1;flat<=6;flat++){const own=m.rooms.filter(r=>r.flat===flat).map(r=>r.type);for(const t of ['Kitchen','Bathroom','Bedroom'])assert.ok(own.includes(t),where+' flat '+flat+' '+t);assert.ok(own.some(t=>/iving|lounge/.test(t)),where)}
  for(const r of m.rooms){assert.ok(r.reachable,where+' '+r.type);assert.deepEqual(r.lacks,[],where+' '+r.type)}
  assert.equal(m.rooms.filter(r=>r.type==='Retro lounge').length,1,where)
  assert.deepEqual(unrooted(m.blocks),[],where);assert.ok(grade(relief(m.blocks))>=100,where)
  assert.ok(shimmer(bs).length/bs.length<.004,where)
 }
 for(const floors of [2,20])assert.ok(block({floors}).blocks.length<90000)
 assert.throws(()=>block({look:'Marble'}),/front/);assert.throws(()=>block({floors:21}),/Floors/i)
})
test('the tower stands on a plot with bearing walls on every floor',()=>{
 const d=buildOn(63010,{...defaults('Building',flats),floors:16}),out=rowsOf(compile(d)).filter(r=>Math.floor(r.group/100)===63044)
 assert.equal(out.length,d.blocks.length)
 for(let floor=0;floor<16;floor++)assert.ok(out.filter(r=>r.group%100===floor&&r.flags&256).length>12,'floor '+floor)
 assert.ok(out.some(r=>r.group%100===16));assert.ok(out.filter(r=>r.flags&32768).length>150,'lights')
})
test('windows glow after dark, one level to a window, and not in an empty shell',()=>{
 const key=b=>(parseInt(b.color.slice(1),16)&0xfffff0)===0x92bbc0,level=b=>parseInt(b.color.slice(1),16)&15
 const panes=(style,o={})=>construct({...defaults('Building',style),...(style===flats?{floors:5}:{}),...o}).blocks.filter(b=>b.mat===5&&/ \/ (Bay window \/ )?Window$/.test(b.part))
 let dark=0
 for(const style of [...fresh,flats]){
  const p=panes(style);assert.ok(p.length>5&&p.every(key),style)
  const lit=p.filter(level).length/p.length;assert.ok(lit>.4,style+' '+lit);dark+=lit<1
  assert.ok(panes(style,{interior:'Empty'}).every(b=>level(b)===0),style)
 }
 assert.ok(dark>5,'some rooms are dark in most buildings')
 // The engine and the street must agree on which glass this is.
 assert.match(fs.readFileSync('native/room_power.inc','utf8'),/0xfffff0u\)==0x92bbc0u/);assert.match(fs.readFileSync('native/renderer.inc','utf8'),/r==0x92u&&tintBits\.g==0xbbu/)
 for(const l of lots)assert.ok(!loadBell(l.owner).blocks.some(b=>b.mat===5&&key(b)),'the original street keeps its own glass')
})
test('new fronts are at least as deep as the average Bell Street front',()=>{
 const side={0:'Front',1:'Left',2:'Rear',3:'Right'},all=lots.map(l=>relief(loadBell(l.owner).blocks,side[l.turn]))
 for(const k of ['flat','depth','edges'])assert.ok(Math.abs(all.reduce((n,r)=>n+r[k],0)/all.length-standard[k])<.1,'The stored '+k+' average is out of date')
 for(const style of fresh){const r=relief(construct(defaults('Building',style)).blocks);assert.ok(r.flat<=standard.flat&&r.depth>=standard.depth-.1&&grade(r)>=100,style+' '+JSON.stringify(r))}
 const wall=transact(project(),[{op:'add',p:[0,3,0],s:[8,6,.32],color:'#aa5533',mat:3,part:'Wall'}]).doc
 assert.equal(relief(wall.blocks).flat,100)
})
test('surfaces do not shimmer more than Bell Street does',()=>{
 const rate=bs=>shimmer(bs).length/bs.length,old=Math.max(...[63000,63021,63026].map(o=>rate(loadBell(o).blocks)))
 for(const style of fresh)assert.ok(rate(construct(defaults('Building',style)).blocks.map((b,id)=>({...b,id})))<=old,style)
})
test('a building stands on a plot and compiles with bearing posts, floors and loose furniture',()=>{
 const d=buildOn(63023,{...defaults('Building','Victorian terrace'),width:7.5}),out=rowsOf(compile(d))
 assert.equal(d.owner,63057);assert.equal(d.plot,63023)
 const mine=out.filter(r=>Math.floor(r.group/100)===63057)
 assert.equal(mine.length,d.blocks.length)
 assert.equal(out.filter(r=>Math.floor(r.group/100)===63023).length,0,'the original house is gone')
 assert.ok(mine.filter(r=>r.flags&256).length>=4);assert.deepEqual([...new Set(mine.map(r=>r.group%100))].sort(),[0,1,2])
 const loose=mine.filter(r=>r.key);assert.ok(loose.length>300)
 for(const r of loose)assert.equal(Math.floor(out[r.key].group/100),63057)
 const a=bounds(d.blocks),b=bounds(loadBell(63023).blocks);assert.ok(Math.abs(a.c[0]+d.origin[0]-b.c[0]-loadBell(63023).origin[0])<1.5)
 assert.equal(originalOf(d).owner,63023);assert.equal(plots.length,34)
})
test('several new buildings share one street',()=>{
 const d=scene('Street',[buildOn(63023,{...defaults('Building','Victorian terrace'),width:7.5}),buildOn(63026,defaults('Building','Cottage'))])
 const owners=new Set(rowsOf(compile(d)).map(r=>Math.floor(r.group/100)))
 assert.ok(owners.has(63057)&&owners.has(63060)&&!owners.has(63023)&&!owners.has(63026)&&owners.has(63024))
 assert.throws(()=>scene('Street',[buildOn(63023,defaults('Building','Cottage')),buildOn(63023,defaults('Building','Farmhouse'))]))
})
test('every front door on offer can be walked through',()=>{
 for(const style of fresh)for(const kind of ['Building','Facade'])for(const door of doorways(kind,style))for(const width of [6.5,8,12]){
  const spec={...defaults(kind,style),door,width:Math.max(width,kind==='Building'?limits(style).width[0]:0)},r=spec.width/2
  const x=door==='Centre'?0:(door==='Left'?-1:1)*(r-(styles[style].shop?1.35:1.256))
  // A player-wide path from the pavement into the building, clear above a
  // step, once its doors are open.
  const inWay=construct(spec).blocks.map(b=>b.door?.shut?swung(b):b).filter(b=>b.level===0&&Math.abs(b.p[0]-x)<b.s[0]/2+.24&&-b.p[2]+b.s[2]/2>-1.9&&-b.p[2]-b.s[2]/2<1.05&&b.p[1]+b.s[1]/2>.4&&b.p[1]-b.s[1]/2<1.75)
  assert.deepEqual([...new Set(inWay.map(b=>b.part))],[],[kind,style,door,spec.width].join(' '))
 }
})
test('settings can be changed later, and undo-safe',()=>{
 const one=transact(project(),[{op:'construct',spec:defaults('Room','Bedroom'),p:[3,0,2],turn:1}]).doc,copy=structuredClone(one),key=Object.keys(one.recipes)[0]
 const two=transact(one,[{op:'rebuild',instance:key,spec:{...one.recipes[key].spec,width:6}}]).doc
 assert.deepEqual(one,copy);assert.equal(two.recipes[key].spec.width,6);assert.deepEqual(two.recipes[key].p,[3,0,2])
 assert.ok(two.blocks.every(b=>b.instance===key))
})
test('a flat wall becomes a detailed front of the same size, on any side',()=>{
 for(const [wall,turn] of [[{p:[0,3,4],s:[8,6,.3]},0],[{p:[4,3,0],s:[.3,6,8]},1],[{p:[0,3,-4],s:[8,6,.3]},2],[{p:[-4,3,0],s:[.3,6,8]},3]]){
  const base=transact(project(),[{op:'add',p:[0,.1,0],s:[8.3,.2,8.3],part:'Floor'},{op:'add',...wall,color:'#aa5533',mat:3,part:'Wall'}]).doc,flat=base.blocks.filter(b=>b.part==='Wall')
  const fit=fitWall(flat,base.blocks,'Georgian townhouse');assert.equal(fit.turn,turn);assert.equal(fit.spec.floors,2)
  const d=transact(base,[{op:'construct',where:{ids:flat.map(b=>b.id)},p:fit.p,turn:fit.turn,spec:{...defaults('Facade','Georgian townhouse'),...fit.spec}}]).doc
  assert.ok(!d.blocks.some(b=>b.part==='Wall'))
  const along=turn%2?2:0,box=bounds(d.blocks.filter(b=>b.instance&&b.mat===3))
  assert.ok(Math.abs(box.s[along]-8)<.2,'width '+box.s[along]);assert.ok(Math.abs(box.lo[1])<.05&&Math.abs(box.hi[1]-6)<.35,'height '+box.hi[1])
 }
 assert.throws(()=>fitWall([{p:[0,3,0],s:[8,6,8]}],[],'Cottage'))
})
const {outdoor}=await import('../outdoors.mjs'),{town}=await import('../townthings.mjs'),{coast}=await import('../coastthings.mjs'),{farm}=await import('../farmthings.mjs'),{fair}=await import('../fairthings.mjs'),{city:streets}=await import('../citythings.mjs'),{grounds}=await import('../cityworks.mjs'),{airside}=await import('../airport.mjs'),{clutter}=await import('../streetthings.mjs'),{platformThings}=await import('../stations.mjs'),{park}=await import('../parkthings.mjs'),{shipThings}=await import('../shipthings.mjs'),{railThings}=await import('../trains.mjs'),city={...railThings,...park,...streets,...grounds,...airside,...clutter,...platformThings}
test('every room and object builds, and bad settings are refused',()=>{
 for(const r in rooms){const made=construct(defaults('Room',r));assert.deepEqual(made.rooms[0].lacks,[],r);assert.ok(made.rooms[0].reachable,r)}
 for(const o in objects)for(const end of [0,1]){const range=Object.fromEntries(Object.entries(objects[o].range??{}).map(([k,v])=>[k,v[end]])),b=bounds(construct({...defaults('Object',o),...range}).blocks);
  // Trees, posts and gates are rooted in the ground, and may be large.
  const outside=o in outdoor||o in town||o in coast||o in farm||o in fair||o in city||o in rideThings||o in parkSets;assert.ok(b.lo[1]>(o in coast?-7:o in fair?-14:o in platformThings?-.8:o in park?-.85:outside?-.5:-.06)&&b.s.every(v=>v>.01&&v<(o==='pylon'?190:o in park?60:o==='parkLake'||o==='parkMountain'?76:o in rideThings?42:o in airside?37:o in shipThings?31:outside?31:8)),o)}
 for(const bad of [{kind:'Building',style:'Castle'},{kind:'Building',style:'Cottage',width:90},{kind:'Room',room:'Bedroom',seed:1.5},{kind:'Object',object:'sofa',seats:40},{kind:'Facade',style:'Cottage',width:'8'}])assert.throws(()=>normal(bad),JSON.stringify(bad))
})
test('the Make tab only uses code that also runs in the editor window',()=>{
 for(const f of ['builder-panel','construct','doors','masters','facades','furnish','bell-frame','bell-recipes','relief'])assert.doesNotMatch(fs.readFileSync(f+'.mjs','utf8'),/from ['"]node:|pngjs/,f)
})
test('finishes stay with a building from the Make tab to the engine file',()=>{
 const count=(list,k)=>list.filter(b=>b.skin===k).length
 const fox=loadBell(63021);assert.ok(count(fox.blocks,1)>20&&count(fox.blocks,2)>5&&count(fox.blocks,4)>5)
 const d=buildOn(63023,{kind:'Building',style:'Georgian townhouse'},'Finish test')
 for(const k of [1,2,4,7])assert.ok(count(d.blocks,k)>0,skins[k])
 const pack=compile(d),n=pack.readUInt32LE(),found={}
 for(let i=0;i<n;i++){const o=4+36*i;if(Math.floor(pack.readUInt32LE(o+28)/100)!==d.owner)continue;const m=pack[o+32],k=pack[o+27]>>4&7;if([0,6,7].includes(m)&&k)found[k]=(found[k]||0)+1}
 for(const k of [1,2,4,7])assert.equal(found[k],count(d.blocks,k),skins[k])
})
test('a finish can be chosen by hand, and a new material removes it',()=>{
 const id=loadBell(63164).blocks.find(b=>b.mat===6).id,set=(d,c)=>transact(d,[{where:{ids:[id]},...c}]).doc,of=d=>d.blocks.find(b=>b.id===id)
 const a=set(loadBell(63164),{op:'skin',skin:6});assert.equal(of(a).skin,6)
 assert.equal(of(set(a,{op:'set',color:'#112233'})).skin,6)
 assert.ok(!of(set(a,{op:'set',mat:4})).skin)
 assert.ok(!of(set(a,{op:'skin',skin:0})).skin)
 assert.throws(()=>set(a,{op:'skin',skin:9}));assert.throws(()=>set(set(a,{op:'set',mat:5}),{op:'skin',skin:1}))
})
test('projects saved before finishes existed gain them, but a removed finish stays removed',()=>{
 const now=loadBell(63021),old=structuredClone(now);for(const b of old.blocks)delete b.skin
 assert.ok(compile(old).equals(compile(now)));assert.deepEqual(freshen(old),now)
 const one=now.blocks.find(b=>b.skin===1),off=transact(now,[{op:'skin',where:{ids:[one.id]},skin:0}]).doc
 assert.ok(!freshen(off).blocks.find(b=>b.id===one.id).skin);assert.ok(!compile(off).equals(compile(now)))
})
