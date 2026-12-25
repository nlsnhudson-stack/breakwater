// Every building with a shape of its own, from all the files that draw them.
import {draw} from './bell-frame.mjs'
import {civics as town} from './civic.mjs'
import {industry} from './industry.mjs'
import {countryside} from './countryside.mjs'
import {castle} from './castleworks.mjs'
import {seaside} from './seaside.mjs'
import {towers} from './towers.mjs'
import {landmarks} from './landmarks.mjs'
import {works} from './cityworks.mjs'
import {flying} from './airport.mjs'
import {railways} from './stations.mjs'
export const civics={...town,...industry,...countryside,...castle,...seaside,...towers,...landmarks,...works,...flying,...railways}
export const civicNames=Object.keys(civics)
export function civic(spec,C,report=[]){const K=civics[spec.style];return draw(f=>K.draw(f,{w:spec.width,floors:spec.floors,seed:spec.seed,scheme:spec.scheme,interior:spec.interior,title:spec.title,C},report))}
