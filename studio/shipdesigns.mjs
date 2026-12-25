// The ships drawn in Studio, by the name a map uses for them. The engine gets
// the ones a map has, once each, however many of them sail.
import {liner} from './liner.mjs'
export const designs={'Grand liner':liner}
const made=new Map()
export function shipData(kind,opts={}){const key=kind+JSON.stringify(opts);if(!made.has(key)){const fn=designs[kind];if(!fn)throw Error('There is no ship called '+kind);made.set(key,fn(opts))}return made.get(key)}
