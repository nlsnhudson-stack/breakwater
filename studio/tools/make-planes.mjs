// Writes the aircraft of the new map for the game.   node tools/make-planes.mjs [folder]
// Playing a map from the Studio or making the game does this by itself.
import fs from 'node:fs'
import path from 'node:path'
import {packPlanes} from '../planes.mjs'
const to=process.argv[2]??'native/run',{data,where}=packPlanes()
fs.writeFileSync(path.join(to,'new-planes.bin'),data)
for(const w of where)console.log(`${w.name}: ${Math.round(w.tris)} faces, ${w.bones} moving parts, ${w.probes} contact points, ${w.seats} seats`)
