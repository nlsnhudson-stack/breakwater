// The ships drawn in Studio, by the name a map uses for them. The engine gets
// the ones a map has, once each, however many of them sail.
import {liner} from './liner.mjs'
import {containerShip} from './containership.mjs'
import {trawler,motorBoat,ferry} from './smallships.mjs'
export const designs={'Grand liner':liner,'Container ship':containerShip,'Trawler':trawler,'Motor boat':motorBoat,'River ferry':ferry,
 // The same boats, in other colours.
 'Red trawler':()=>trawler({name:'Ocean Pride',number:'SV 87',hull:0x8a2f2c,net:0xd98a3a,seed:9}),'Teal motor boat':()=>motorBoat({name:'Kittiwake',trim:0x2d7f8a,colour:0xf0ead8,seed:5})}
const made=new Map()
export function shipData(kind,opts={}){const key=kind+JSON.stringify(opts);if(!made.has(key)){const fn=designs[kind];if(!fn)throw Error('There is no ship called '+kind);made.set(key,fn(opts))}return made.get(key)}
