// Keeps finished buildings and objects between runs, so only what changed is
// drawn again. What is kept belongs to the exact code and master that made it.
import fs from 'node:fs'
import path from 'node:path'
import {createHash} from 'node:crypto'
import {fileURLToPath} from 'node:url'
const home=path.dirname(fileURLToPath(import.meta.url)),sha=v=>createHash('sha1').update(v).digest('hex')
export function partCache(file=path.join(home,'cache','parts.bin')){
 // Only the files a building is drawn from count, not the pages and panels of Studio.
 const files=new Set(['mappack.mjs']);for(const f of files)for(const [,g] of fs.readFileSync(path.join(home,f),'utf8').matchAll(/from\s*['"]\.\/([\w/-]+\.mjs)['"]/g))files.add(g)
 const h=createHash('sha1');for(const f of [...files].sort())h.update(f).update(fs.readFileSync(path.join(home,f)))
 const stamp=h.digest('hex'),kept=new Map(),used=new Map();let fresh=0,data=null
 // The list is at the front: how long it is, then what and where.
 try{data=fs.readFileSync(file);const n=data.readUInt32LE(0),list=JSON.parse(data.toString('utf8',4,4+n));if(list.stamp===stamp)for(const [k,at,length,rest] of list.parts)kept.set(k,{...rest,data:data.subarray(4+n+at,4+n+at+length)})}catch{}
 return {
  get(what){const k=sha(what),p=kept.get(k);if(p)used.set(k,p);return p&&{...p}},
  put(what,part){const {name,...p}=part;used.set(sha(what),p);fresh++},
  close(){
   if(!fresh)return 0;const parts=[];let at=0;for(const [k,{data,...rest}] of used){parts.push([k,at,data.length,rest]);at+=data.length}
   const list=Buffer.from(JSON.stringify({stamp,parts})),n=Buffer.alloc(4);n.writeUInt32LE(list.length);fs.mkdirSync(path.dirname(file),{recursive:true})
   const f=fs.openSync(file+'.partial','w');fs.writeSync(f,n);fs.writeSync(f,list);for(const {data} of used.values())fs.writeSync(f,data);fs.closeSync(f);fs.renameSync(file+'.partial',file);return fresh
  }
 }
}
