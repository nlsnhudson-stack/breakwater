const {app,BrowserWindow,ipcMain,dialog,shell}=require('electron'),fs=require('fs'),path=require('path')
process.chdir(__dirname)
// Checks keep their vehicles away from the real shelf.
if(process.argv.includes('--smoke')){const fs=require('node:fs'),d=process.env.STUDIO_MOVES=fs.mkdtempSync(require('node:path').join(require('node:os').tmpdir(),'bw-moves-'));fs.cpSync('library/moves',d,{recursive:true})}
if(process.argv.includes('--smoke')){
 const fs=require('node:fs')
 fs.mkdirSync('cache/check',{recursive:true})
 fs.copyFileSync('library/weapons.json','cache/check/weapons.json')
}
if(process.argv.includes('--smoke'))process.env.STUDIO_VEHICLES=require('node:fs').mkdtempSync(require('node:path').join(require('node:os').tmpdir(),'bw-shelf-'))
const livecheck=process.argv.includes('--check-live')
const hidden=livecheck||process.argv.includes('--review')||process.argv.includes('--smoke')
app.setPath('userData',path.resolve(hidden?'cache/check':'cache/editor'))
app.commandLine.appendSwitch('disable-background-timer-throttling')
if(!hidden&&!app.requestSingleInstanceLock())app.quit()
else app.whenReady().then(async()=>{
 const {peopleFile,loadMoves,saveMove,removeMove,openProject,loadMasters,saveMaster,usedBy,save,freshen,exportAsset,catalog,loadBell,slug,run,listMaps,loadMap,saveMap,playMap,lookMap,saveVehicle,resetVehicle,reshape,driveVehicle,newVehicle,removeVehicle,madeList,openMade,openTrain,shipShelf,openShip,saveShip,resetShip,newShip,removeShip,suites,plots,buildOn,originalOf}=await import('./store.mjs'),{openFleet,fleet,packFleet,changedTrains}=await import('./fleet.mjs')
 const {NativeView}=await import('./native-view.mjs'),live=new NativeView()
 app.on('before-quit',()=>live.close())
 let win=new BrowserWindow({width:1540,height:948,minWidth:1090,minHeight:710,show:false,backgroundColor:'#17191e',title:'Breakwater Studio',webPreferences:{preload:path.join(__dirname,'preload.cjs'),contextIsolation:true,nodeIntegration:false,sandbox:true,backgroundThrottling:false}})
 win.removeMenu()
 app.on('second-instance',()=>{win.restore();win.focus()})
 const wc=win.webContents
 wc.on('render-process-gone',()=>live.close());wc.on('destroyed',()=>live.close())
 wc.setWindowOpenHandler(()=>({action:'deny'}));wc.on('will-navigate',e=>e.preventDefault())
 wc.on('console-message',(_,level,msg,line,source)=>{if(level>=2)fs.appendFileSync('editor.log',msg+' @'+source+':'+line+'\n')})
 let docPath=process.argv.find(x=>x.startsWith('--project='))?.slice(10)
 const read=p=>JSON.parse(fs.readFileSync(p,'utf8'))
 ipcMain.handle('studio',async(_,method,arg)=>{
 switch(method){
 case 'check-pointer':{
 if(!livecheck)throw Error('Only available in viewport checks')
 const point={button:'left',clickCount:1,x:Math.round(arg.x),y:Math.round(arg.y)}
 if(arg.action==='drag'){
 wc.sendInputEvent({...point,type:'mouseMove'})
 wc.sendInputEvent({...point,type:'mouseDown'})
 for(let i=1;i<=4;i++){
 await new Promise(resolve=>setTimeout(resolve,40))
 wc.sendInputEvent({...point,type:'mouseMove',modifiers:['leftButtonDown'],y:point.y-6*i})
 }
 }else if(arg.action==='release')wc.sendInputEvent({...point,type:'mouseUp',y:point.y-24})
 else for(const type of ['mouseDown','mouseUp'])wc.sendInputEvent({...point,type})
 return true
 }
 case 'render-native':return live.draw(arg)
 case 'stop-native':live.close();return true
 case 'air':return (await import('./air.mjs')).packAir(arg,true)
 case 'masters':return loadMasters()
 case 'save-master':return saveMaster(arg.master,arg.fresh)
 case 'used-by':return usedBy(arg)
 case 'init':return {made:madeList(),trains:changedTrains(),ships:shipShelf(),masters:loadMasters(),livecheck,plots,catalog,fleet,suites,hidden,smoke:process.argv.includes('--smoke'),mapsOnly:process.argv.includes('--maps-only'),shelvesOnly:process.argv.includes('--shelves-only'),weaponsOnly:process.argv.includes('--weapons-only'),movesOnly:process.argv.includes('--moves-only'),soundsOnly:process.argv.includes('--sounds-only'),shiftsOnly:process.argv.includes('--shifts-only'),facesOnly:process.argv.includes('--faces-only'),integration:process.argv.includes('--integration'),doc:docPath?openProject('projects/'+slug(docPath)+'.bwproject'):loadBell(livecheck?63001:63148)}
 case 'load':return arg.type==='bell'?loadBell(arg.id):arg.type==='train'?openTrain(arg.id):arg.type==='ship'?openShip(arg.id):arg.type==='fleet'?(typeof arg.id==='string'?openMade(arg.id):openFleet(arg.id)):openProject('projects/'+slug(arg.id)+'.bwproject')
 case 'build':return buildOn(arg.plot,arg.spec,undefined,arg.link)
 case 'list':return fs.readdirSync('projects').filter(f=>f.endsWith('.bwproject')).map(f=>f.slice(0,-10))
 case 'save':return save(arg)
 case 'schedule-load':case 'schedule-save':{
  const {roster,encode,anchors,matches}=await import('./routines.mjs')
  const map=roster('game/map.bwworld'),source='library/routines.json'
  if(method==='schedule-save'){
   const plan={rows:map.rows,count:map.count,people:arg.people,peak:arg.peak}
   const bytes=encode(plan,map)
   plan.anchors=anchors(plan,map)
   const file=hidden?'cache/check/routines.json':source
   fs.writeFileSync(file+'.partial',JSON.stringify(plan,null,2)+'\n');fs.renameSync(file+'.partial',file)
   if(hidden)fs.writeFileSync('cache/check/routines.bin',bytes)
   return true
  }
  const plan=JSON.parse(fs.readFileSync(source))
  const names=loadMap('British map').buildings
  const list=[]
  for(const b of map.buildings.values()){
   const home=b.cooks&&!b.desks&&/house|terrace|home|flat|bungalow|cottage|semi|apartment/i.test(names[b.owner-70000]?.master)&&b.posts.some(p=>p.pose==='sit'||p.pose==='lounge')
   if(!home&&!b.desks)continue
   const {owner,x,z,doors,desks}=b
   list.push({owner,x,z,doors,desks,name:names[owner-70000]?.master??'Building',posts:desks?b.posts:b.posts.filter(p=>p.pose==='sit'||p.pose==='lounge')})
  }
  if(!matches(plan,map))throw Error('A scheduled place changed. Check the packed British map before editing shifts.')
  return {list,plan}
 }
 case 'people-file':return peopleFile()
 case 'publish-face':{
  const {publishFace}=await import('./face-bank.mjs')
  const dir=hidden?'cache/check/face-game':'game'
  if(hidden)fs.mkdirSync(dir,{recursive:true})
  return publishFace(dir,arg)
 }
 case 'weapon-preview':return [15,3,2,4].map(id=>new Uint8Array(require('node:zlib').gunzipSync(require('node:fs').readFileSync('library/weapons/'+id+'.gz'))))
 case 'weapons':return (await import('./weapons.mjs')).loadWeapons(hidden?'cache/check':null)
 case 'save-weapons':return (await import('./weapons.mjs')).saveWeapons(arg,hidden?'cache/check':null)
 case 'horse':{const m=await import('./horses.mjs');return {horse:m.loadHorse(hidden?'cache/check':null),coats:m.coats,limits:m.limits}}
 case 'horse-preview':return new Uint8Array(require('node:fs').readFileSync((await import('./horses.mjs')).horseFile()))
 case 'save-horse':return (await import('./horses.mjs')).saveHorse(arg,hidden?'cache/check':null)
 case 'moves':return loadMoves()
 case 'save-move':return saveMove(arg.move,arg.fresh)
 case 'remove-move':return removeMove(arg)
 case 'maps':return listMaps()
 case 'load-map':return loadMap(arg)
 case 'save-map':return saveMap(arg)
 case 'play-map':return playMap(arg)
 case 'save-vehicle':return saveVehicle(arg)
 case 'reset-vehicle':return resetVehicle(arg)
 case 'shape-vehicle':return reshape(arg.doc,arg.shape)
 case 'new-vehicle':return newVehicle(arg.doc,arg.name,arg.bare)
 case 'remove-vehicle':return removeVehicle(arg)
 case 'ships':return shipShelf()
 case 'save-ship':return saveShip(arg)
 case 'reset-ship':return resetShip(arg)
 case 'new-ship':return newShip(arg.doc,arg.name)
 case 'remove-ship':return removeShip(arg)
 case 'changed-trains':return changedTrains()
 case 'made-vehicles':return madeList()
 case 'drive-vehicle':return driveVehicle(arg)
 case 'look-map':{live.close();const r=await lookMap(arg.map);return {...r,pic:r.pics[0]+'?'+Date.now(),street:r.pics[1]}}
 case 'components':return fs.existsSync('library/parts')?fs.readdirSync('library/parts').filter(x=>x.endsWith('.json')).map(x=>x.slice(0,-5)):[]
 case 'component':return read('library/parts/'+slug(arg)+'.json')
 case 'store-component':{
  fs.mkdirSync('library/parts',{recursive:true})
  fs.writeFileSync('library/parts/'+slug(arg.name)+'.json',JSON.stringify(arg.blocks),{flag:'wx'})
  return true
 }
 case 'export':return exportAsset(arg)
 case 'scene':{
 const {scene}=await import('./scenes.mjs')
 const projects=arg.map(n=>openProject('projects/'+slug(n)+'.bwproject'))
 const owners=new Set(projects.map(d=>d.plot??d.owner))
 return scene('New street scene',projects.concat(catalog.filter(c=>!owners.has(c.owner)).map(c=>loadBell(c.owner))))
 }
 case 'history':return fs.existsSync('projects/history')?fs.readdirSync('projects/history').filter(n=>n.startsWith(slug(arg)+'-')&&/^\d{13}\.bwproject$/.test(n.slice(arg.length+1))).sort().reverse():[]
 case 'revision':{const file=path.basename(arg);if(!file.endsWith('.bwproject'))throw Error('Invalid revision');return openProject('projects/history/'+file)}
 case 'evaluate':return (await import('./inspect.mjs')).evaluate(arg.doc,arg.full?{steps:['bench']}:{camera:arg.cam})
 case 'run':{
 if(arg.mode==='compare'){
 const original=arg.doc.made>=36?openTrain(arg.doc.name,true):arg.doc.slot!=null?openFleet(arg.doc.slot):originalOf(arg.doc)
 const before=await run(original,'view',arg.cam,'original',arg.width)
 const after=await run(arg.doc,'view',arg.cam,'edited',arg.width)
 const {diff}=await import('./inspect.mjs')
 const metrics=diff(before.pics[0],after.pics[0],after.dir+'/change.png')
 fs.writeFileSync(after.dir+'/comparison.json',JSON.stringify(metrics))
 return {dir:after.dir,pics:[before.pics[0],after.pics[0],before.pics[1],after.pics[1]],compare:true,summary:[metrics.changed+'% of pixels changed by over 16 levels at this viewpoint',before.dir,after.dir]}
 }
 return run(arg.doc,arg.mode,arg.cam,'editor',arg.width)}
 case 'capture':{
 const f='review/'+slug(arg)+'.png'
 if(hidden&&(/^(Map|Shelf|Moves|Faces|Sound|Weapons)-/.test(arg)||!process.argv.includes('--smoke'))){
 // Wake the hidden compositor before reading the newly presented canvas.
 wc.invalidate()
 await wc.capturePage(undefined,{stayHidden:true,stayAwake:true})
 await new Promise(resolve=>setTimeout(resolve,100))
 }
 fs.writeFileSync(f,(await wc.capturePage()).toPNG());return f
 }
 case 'folder':return shell.openPath(path.resolve(arg==='projects'?'projects':'review'))
 case 'dialog':return (await dialog.showMessageBox(win,{message:'Leave this asset?',detail:'Save your changes before switching assets.',buttons:['Save','Discard changes','Cancel'],cancelId:2})).response
 case 'complete':if(hidden){live.close();fs.writeFileSync('review/check.json',JSON.stringify(arg,null,2));app.exit(arg.error?1:0)}break
 }
 })
 win.on('closed',()=>app.quit())
 await win.loadFile(path.join(__dirname,'index.html'))
 if(hidden)setTimeout(()=>{live.close();app.exit(2)},140000)
 else win.show()
}).catch(e=>{fs.appendFileSync('editor.log',e.stack);app.exit(1)})


