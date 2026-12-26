// The ships drawn in Studio, by the name a map uses for them. The engine gets
// the ones a map has, once each, however many of them sail.
import {reworked} from './shipyard.mjs'
import {edited} from './shipplates.mjs'
import {setOwnShips} from './ships.mjs'
import {liner} from './liner.mjs'
import {containerShip} from './containership.mjs'
import {trawler,motorBoat,ferry} from './smallships.mjs'
export const designs={'Grand liner':liner,'Container ship':containerShip,'Trawler':trawler,'Motor boat':motorBoat,'River ferry':ferry,
 // The same boats, in other colours.
 'Red trawler':()=>trawler({name:'Ocean Pride',number:'SV 87',hull:0x8a2f2c,net:0xd98a3a,seed:9}),'Teal motor boat':()=>motorBoat({name:'Kittiwake',trim:0x2d7f8a,colour:0xf0ead8,seed:5})}
const made=new Map()
// What was changed by hand, by name (shipshelf.mjs fills this in).
let changed=new Map()
export function setShips(list){changed=new Map(list.map(s=>[s.name,s]));setOwnShips(list);made.clear()}
const design=kind=>{const fn=designs[changed.get(kind)?.base??kind];if(!fn)throw Error('There is no ship called '+kind);return fn}
export function shipData(kind,opts={}){
 const key=kind+JSON.stringify(opts)
 if(!made.has(key)){const own=changed.get(kind),fn=design(kind);made.set(key,own?reworked(rows=>edited(rows,own),own.base?kind:undefined,()=>fn(opts)):fn(opts))}
 return made.get(key)
}
// The plates a ship is made of, with the changes or as it was first drawn.
export function platesOf(kind,original=false){
 const own=original?undefined:changed.get(kind),fn=design(kind);let rows
 reworked(list=>rows=own?edited(list,own):list,undefined,fn);return rows
}
