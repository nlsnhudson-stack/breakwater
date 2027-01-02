// The horse's own sheet: how it moves, how hard it hits and the one the menu starts you on.
// Saved in library/horse.json and given to the game as horse-set.bin (native/horse_settings.inc).
import fs from 'node:fs'
import path from 'node:path'
import {bakeHorse} from './horse/bake.mjs'
const file='library/horse.json'
export const coats=['Bay','Chestnut','Dapple grey','Black','Palomino','Piebald','Liver chestnut']
export const limits={walk:[1,2.4],trot:[3,5.5],gallop:[8,20],jump:[.5,3],strength:[.8,1.6]}
export function packHorse(h){
 const b=Buffer.alloc(32);b.writeUInt32LE(0x31535248)
 Object.entries(limits).forEach(([k,[lo,hi]],i)=>{if(!Number.isFinite(h[k])||h[k]<lo||h[k]>hi)throw Error(`The horse's ${k} needs a number between ${lo} and ${hi}`);b.writeFloatLE(h[k],4+4*i)})
 if(!Number.isInteger(h.coat)||h.coat<0||h.coat>=coats.length)throw Error('Choose a coat')
 b.writeUInt32LE(h.coat,24);b.writeUInt32LE(h.tack?1:0,28);return b
}
export const loadHorse=dir=>JSON.parse(fs.readFileSync(dir&&fs.existsSync(dir+'/horse.json')?dir+'/horse.json':file,'utf8'))
export function placeHorse(dir){fs.writeFileSync(path.join(dir,'horse-set.bin'),packHorse(loadHorse()))}
export function horseFile(say){const f='native/run/horse.bin';bakeHorse(f,say);return f}
export function saveHorse(h,preview){
 const data=packHorse(h),target=preview?preview+'/horse.json':file;fs.writeFileSync(target+'.new',JSON.stringify(h,null,1)+'\n');fs.renameSync(target+'.new',target)
 for(const dir of preview?[preview]:['native/run','game'])if(fs.existsSync(dir))fs.writeFileSync(dir+'/horse-set.bin',data)
 return h
}
