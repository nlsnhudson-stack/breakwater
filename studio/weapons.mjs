import fs from 'node:fs'
const file='library/weapons.json'
export const names=['Machine gun','Anti-aircraft gun','Rocket launcher','Guided missile']
export function packWeapons(list){
 const b=Buffer.alloc(4+408*4)
 b.writeUInt32LE(0x31575042)
 if(!Array.isArray(list)||list.length!==4)throw Error('Four weapons required')
 list.forEach(({sight,zoom,paint,parts},i)=>{
  let k=4+i*408
  const number=(v,min,max)=>{if(!Number.isFinite(v)||v<min||v>max)throw Error(names[i]+' needs a number between '+min+' and '+max);return v}
  const uint=v=>{b.writeUInt32LE(v,k);k+=4}
  const colour=v=>{if(!/^#[0-9a-f]{6}$/i.test(v))throw Error('Invalid finish');uint(parseInt(v.slice(1),16))}
  const real=(v,a,z)=>{b.writeFloatLE(number(v,a,z),k);k+=4}
  const vector=(v,min)=>{if(!Array.isArray(v)||v.length!==3)throw Error('Three dimensions required');v.forEach(x=>real(x,min,110))}
  vector(sight,-110);real(zoom,1,6);colour(paint)
  if(!Array.isArray(parts)||parts.length>12)throw Error('Up to twelve parts per weapon')
  uint(parts.length)
  for(const p of parts){
   vector(p.at,-110);vector(p.size,.05);colour(p.colour)
   if(!Number.isInteger(p.material))throw Error('Choose a material')
   uint(number(p.material,0,4))
  }
 })
 return b
}
export const loadWeapons=dir=>JSON.parse(fs.readFileSync(dir&&fs.existsSync(dir+'/weapons.json')?dir+'/weapons.json':file,'utf8'))
export function placeWeapons(dir){fs.writeFileSync(dir+'/weapons.bin',packWeapons(loadWeapons()))}
export function saveWeapons(list,preview){
 const data=packWeapons(list),target=preview?preview+'/weapons.json':file
 fs.writeFileSync(target+'.new',JSON.stringify(list,null,2)+'\n')
 fs.renameSync(target+'.new',target)
 for(const dir of preview?[preview]:['native/run','game'])if(fs.existsSync(dir))fs.writeFileSync(dir+'/weapons.bin',data)
 return list
}
