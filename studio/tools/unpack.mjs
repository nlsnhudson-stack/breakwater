// Put the engine's shared pictures, shapes and fonts where it looks for them.
// native/build.ps1 runs this. By hand:  node tools/unpack.mjs [folder]
import fs from 'node:fs'
import path from 'node:path'
import zlib from 'node:zlib'
import {fileURLToPath} from 'node:url'

const native=path.join(path.dirname(fileURLToPath(import.meta.url)),'..','native'),to=path.resolve(process.argv[2]??path.join(native,'run'))
fs.mkdirSync(path.join(to,'fonts'),{recursive:true})
const put=(name,data)=>{const at=path.join(to,name);if(!fs.existsSync(at)||!fs.readFileSync(at).equals(data))fs.writeFileSync(at,data)}
const base=path.join(native,'assets/base'),fonts=path.join(native,'assets/fonts')
for(const f of fs.readdirSync(base))if(f.endsWith('.gz'))put(f.slice(0,-3),zlib.gunzipSync(fs.readFileSync(path.join(base,f))))
for(const f of fs.readdirSync(fonts))put('fonts/'+f,fs.readFileSync(path.join(fonts,f)))
