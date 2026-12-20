const {app,BrowserWindow,ipcMain,dialog,shell}=require('electron'),fs=require('fs'),path=require('path')
process.chdir(__dirname)
const hidden=process.argv.includes('--review')||process.argv.includes('--smoke')
app.setPath('userData',path.resolve(hidden?'cache/check':'cache/editor'))
app.commandLine.appendSwitch('disable-background-timer-throttling')
if(!hidden&&!app.requestSingleInstanceLock())app.quit()
else app.whenReady().then(async()=>{
 const {save,compile,catalog,loadBell,slug,run,suites}=await import('./store.mjs'),{openFleet,fleet,packFleet}=await import('./fleet.mjs')
 let win=new BrowserWindow({width:1540,height:948,minWidth:1090,minHeight:710,show:false,backgroundColor:'#17191e',title:'Breakwater Studio',webPreferences:{preload:path.join(__dirname,'preload.cjs'),contextIsolation:true,nodeIntegration:false,sandbox:true,backgroundThrottling:false}})
 win.removeMenu()
 app.on('second-instance',()=>{win.restore();win.focus()})
 const wc=win.webContents
 wc.setWindowOpenHandler(()=>({action:'deny'}));wc.on('will-navigate',e=>e.preventDefault())
 wc.on('console-message',(_,level,msg,line,source)=>{if(level>=2)fs.appendFileSync('editor.log',msg+' @'+source+':'+line+'\n')})
 let docPath=process.argv.find(x=>x.startsWith('--project='))?.slice(10)
 const read=p=>JSON.parse(fs.readFileSync(p,'utf8'))
 ipcMain.handle('studio',async(_,method,arg)=>{
 switch(method){
 case 'air':return (await import('./air.mjs')).packAir(arg,true)
 case 'init':return {catalog,fleet,suites,hidden,smoke:process.argv.includes('--smoke'),integration:process.argv.includes('--integration'),doc:docPath?read('projects/'+slug(docPath)+'.bwproject'):loadBell(63148)}
 case 'load':return arg.type==='bell'?loadBell(arg.id):arg.type==='fleet'?openFleet(arg.id):read('projects/'+slug(arg.id)+'.bwproject')
 case 'list':return fs.readdirSync('projects').filter(f=>f.endsWith('.bwproject')).map(f=>f.slice(0,-10))
 case 'save':return save(arg)
 case 'export':{let f='projects/'+slug(arg.name)+(arg.slot==null?'.bwpack':'.dat');fs.writeFileSync(f,arg.slot==null?compile(arg):packFleet(arg).out);return f}
 case 'scene':{
 const {scene}=await import('./scenes.mjs')
 const projects=arg.map(n=>read('projects/'+slug(n)+'.bwproject'))
 const owners=new Set(projects.map(d=>d.owner))
 return scene('New street scene',projects.concat(catalog.filter(c=>!owners.has(c.owner)).map(c=>loadBell(c.owner))))
 }
 case 'history':return fs.existsSync('projects/history')?fs.readdirSync('projects/history').filter(n=>n.startsWith(slug(arg)+'-')&&/^\d{13}\.bwproject$/.test(n.slice(arg.length+1))).sort().reverse():[]
 case 'revision':{const file=path.basename(arg);if(!file.endsWith('.bwproject'))throw Error('Invalid revision');return read('projects/history/'+file)}
 case 'evaluate':return (await import('./inspect.mjs')).evaluate(arg.doc,arg.full?{steps:['bench']}:{camera:arg.cam})
 case 'run':{
 if(arg.mode==='compare'){
 const original=arg.doc.slot!=null?openFleet(arg.doc.slot):loadBell(arg.doc.owner)
 const before=await run(original,'view',arg.cam,'original',arg.width)
 const after=await run(arg.doc,'view',arg.cam,'edited',arg.width)
 const {diff}=await import('./inspect.mjs')
 const metrics=diff(before.pics[0],after.pics[0],after.dir+'/change.png')
 fs.writeFileSync(after.dir+'/comparison.json',JSON.stringify(metrics))
 return {dir:after.dir,pics:[before.pics[0],after.pics[0],before.pics[1],after.pics[1]],compare:true,summary:[metrics.changed+'% of pixels changed by over 16 levels at this viewpoint',before.dir,after.dir]}
 }
 return run(arg.doc,arg.mode,arg.cam,'editor',arg.width)}
 case 'capture':{const f='review/'+slug(arg)+'.png';fs.writeFileSync(f,(await wc.capturePage()).toPNG());return f}
 case 'folder':return shell.openPath(path.resolve(arg==='projects'?'projects':'review'))
 case 'dialog':return (await dialog.showMessageBox(win,{message:'Leave this asset?',detail:'Save your changes before switching assets.',buttons:['Save','Discard changes','Cancel'],cancelId:2})).response
 case 'complete':if(hidden){fs.writeFileSync('review/check.json',JSON.stringify(arg,null,2));app.exit(arg.error?1:0)}break
 }
 })
 win.on('closed',()=>app.quit())
 await win.loadFile(path.join(__dirname,'index.html'))
 if(hidden)setTimeout(()=>app.exit(2),140000)
 else win.show()
}).catch(e=>{fs.appendFileSync('editor.log',e.stack);app.exit(1)})


