// The shelf of ships. A ship is drawn by a program (shipdesigns.mjs); what was
// changed by hand in Studio is kept beside it as the plates that went and the
// plates that came. A new ship is one of the drawn ones with changes of its own.
import fs from 'node:fs'
import {shelf,fillShelves as vehicles} from './fleet.mjs'
import {check,transact} from './model.mjs'
import {ships,shipNames} from './ships.mjs'
import {designs,setShips,platesOf,shipData} from './shipdesigns.mjs'
import {toBlock,toPlate,difference} from './shipplates.mjs'
const folder=shelf+'ships/',file=name=>folder+name+'.json'
export const savedShips=()=>fs.existsSync(folder)?fs.readdirSync(folder).filter(f=>f.endsWith('.json')).map(f=>JSON.parse(fs.readFileSync(folder+f,'utf8'))):[]
const load=()=>setShips(savedShips())
// For the window: every ship that can be changed, and where a new one came from.
export const shipShelf=()=>{const saved=new Map(savedShips().map(s=>[s.name,s]));return shipNames.filter(n=>ships[n].drawn).map(name=>({name,base:saved.get(name)?.base,changed:saved.has(name)}))}
const known=name=>{if(!ships[name]?.drawn)throw Error('There is no ship called '+name+' on the shelf');return name}
export function openShip(name,original=false){
 const base=savedShips().find(s=>s.name===known(name))?.base
 return check({name,format:1,origin:[0,0,0],next:1,sails:name,...(base?{base}:{}),blocks:platesOf(original?base??name:name).map(toBlock)})
}
function away(name){if(!fs.existsSync(file(name)))return;fs.mkdirSync(shelf+'history',{recursive:true});fs.renameSync(file(name),shelf+'history/'+name+'-'+Date.now()+'.json')}
function write(name,base,blocks){
 const from=base??name;if(!designs[from])throw Error('There is no design called '+from)
 if(!blocks.length)throw Error('A ship needs some plates')
 const change=difference(platesOf(from,true),blocks.map(toPlate)),old=savedShips().find(s=>s.name===name)
 const next={name,format:1,...(base?{base}:{}),...change}
 // Try it before it takes the place of the last one.
 try{setShips([...savedShips().filter(s=>s.name!==name),next]);shipData(name)}catch(e){load();throw e}
 fs.mkdirSync(folder,{recursive:true});if(old)away(name)
 if(base||change.gone.length||change.made.length){fs.writeFileSync(file(name)+'.tmp',JSON.stringify(next));fs.renameSync(file(name)+'.tmp',file(name))}
 load();return {name,gone:change.gone.length,made:change.made.length}
}
export function saveShip(d){check(d);known(d.sails);return write(d.sails,savedShips().find(s=>s.name===d.sails)?.base,d.blocks)}
export function resetShip(name){const s=savedShips().find(s=>s.name===known(name));if(s?.base)write(name,s.base,openShip(name,true).blocks);else{away(name);load()}return openShip(name)}
export function newShip(d,name){
 check(d);name=String(name??'').trim();if(!/^[A-Za-z][A-Za-z0-9 '&-]{0,22}$/.test(name))throw Error('Use a name of up to 23 letters and numbers, starting with a letter')
 if(shipNames.some(n=>n.toLowerCase()===name.toLowerCase()))throw Error('There is already a ship called '+name)
 const base=savedShips().find(s=>s.name===known(d.sails))?.base??d.sails;write(name,base,d.blocks);return openShip(name)
}
export function removeShip(name){
 if(!savedShips().find(s=>s.name===known(name))?.base)throw Error('Only a ship of your own can be removed')
 const uses=fs.existsSync('maps')?fs.readdirSync('maps').filter(f=>f.endsWith('.bwmap')&&JSON.parse(fs.readFileSync('maps/'+f,'utf8')).ships?.some(s=>s.kind===name)).map(f=>f.slice(0,-6)):[]
 if(uses.length)throw Error(name+' sails on '+uses.join(', ')+'. Take it off that map first')
 away(name);load();return shipShelf()
}
// Tell everything that draws a map what is on every shelf.
export function fillShelves(){vehicles();load()}
load()
