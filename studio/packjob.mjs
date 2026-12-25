// Packs a map in a process of its own, so the window stays quick and a whole
// region has all the memory it needs: node packjob.mjs map.json out.bwworld
// Finished buildings are kept between runs. The whole map has its own store.
import fs from 'node:fs'
import {packMap} from './mappack.mjs'
import {partCache} from './partcache.mjs'
import {setMade} from './maps.mjs'
import {madeList} from './fleet.mjs'
import './store.mjs'
const [from,to]=process.argv.slice(2),map=JSON.parse(fs.readFileSync(from,'utf8'))
setMade(madeList());const kept=partCache(map.buildings.length>2500&&!map.clip?undefined:'cache/parts-clip.bin'),{data,report}=packMap(map,{cache:kept})
fs.writeFileSync(to+'.partial',data);fs.renameSync(to+'.partial',to);kept.close();console.log('REPORT '+JSON.stringify(report))
