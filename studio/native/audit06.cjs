// Test source equivalence at file granularity, including inputs translated into compiled code.
const fs=require('fs'),path=require('path'),crypto=require('crypto'),assert=require('assert/strict')
const m=require('./map-evidence.json'),prev=path.resolve(m.shared,'../../../outputs/Breakwater-1.9.3/Breakwater-1.9.3.exe')
const dest='../../outputs/Breakwater-London-Native-0.6',out='../../outputs/NativeLondon06'
const fd=fs.openSync(prev,'r'),size=fs.statSync(prev).size
function load(offset,n){let b=Buffer.alloc(n);assert.equal(fs.readSync(fd,b,0,n,offset),n);return b}
function sha(file,offset=0,bytes=fs.statSync(file).size){
 let h=crypto.createHash('sha256'),f=fs.openSync(file,'r'),b=Buffer.alloc(1<<20)
 for(let k=0;k<bytes;k+=b.length){let t=Math.min(bytes-k,b.length);assert.equal(fs.readSync(f,b,0,t,offset+k),t);h.update(b.subarray(0,t))}
 fs.closeSync(f);return h.digest('hex')
}
const u64=(buf,i)=>Number(buf.readBigUInt64LE(i)),base=size-12-u64(load(size-12,8),0),head=load(base,40),start=base+u64(head,24),end=base+u64(head,32),dir=load(end,size-end-12)
const records={}
for(let i=0,p=4;i<dir.readUInt32LE(0);i++){
 const n=dir.readUInt32LE(p);p+=4;let key=dir.toString('utf8',p,p+n).replace(/\0+$/,'');p+=n
 records[key]=[start+u64(dir,p),u64(dir,p+8)];p+=36
}
fs.closeSync(fd)
const groups={
 'City and physical geography':'city.bin lifts.bin rooms.bin rooms.json highways.bin highways.json streets.bin streets.json land.bin landscape.bin trees1.json grove.json',
 'Finishes and structure':'city-lettering.bin lettering-atlas.bin rooflines.bin lifts.json street-links.bin estates.json decor.bin london-rain.bin',
 'Population and routes':'residents.json traffic.json parking1.json rail.json services.json river.json venues.json hosts.json shops.json',
 'Aircraft':'plane0.json plane1.json plane2.json plane3.json plane4.json plane5.json plane6.json',
 'Godot indexes and auxiliary references':'boroughs.bin sight.bin wheel.bin highway-panels.bin operator.bin rises.json routes.json shelters.json legacy-london.json streets-audit.json footway-views.json trees0.json parking0.json'
}
const rows=['source,category,bytes,shared_sha256,godot193_sha256,local_sha256,identical']
for(let [group,names] of Object.entries(groups))for(let name of names.split(' ')){
 let ref=records['data/'+name],source=sha(path.join(m.shared,name)),local=sha(path.join(m.data,name)),pack=ref?sha(prev,...ref):''
 if(name==='city.bin')assert.equal(pack,sha(dest+'/london.bin',0,ref[1]))
 if(!ref||source!=local||local!=pack)console.log('Inspect',name,!!ref,source==local,local==pack)
 rows.push([name,group,ref?ref[1]:0,source,pack,local,pack===source&&source===local].join(','))
}
fs.writeFileSync(out+'/source-audit.csv',rows.join('\n')+'\n')
console.log('Source assets compared',rows.length-1,'Godot package',sha(prev))
for(let file of fs.readdirSync(dest).filter(x=>(x.endsWith('.exe')||x.endsWith('.bin'))&&x!=='native-check.bin'&&x!=='London-save.bin')){
 const hash=sha(dest+'/'+file);if(fs.existsSync('run/'+file))assert.equal(hash,sha('run/'+file));else assert.equal(hash,sha('../../outputs/Breakwater-London-Native-0.2/'+file));console.log(file,hash)
}

