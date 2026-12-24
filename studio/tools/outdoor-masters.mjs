// Put the outdoor pieces on the shelf as masters, each under its own name.
// Masters that are already there are left alone.
import {saveMaster} from '../store.mjs'
import {coast} from '../coastthings.mjs'
import {farm} from '../farmthings.mjs'
import {masterOf} from '../masters.mjs'
import {normal} from '../construct.mjs'
import {outdoor} from '../outdoors.mjs'
import {town} from '../townthings.mjs'
import {civicNames,defaults} from '../construct.mjs'
let n=0;for(const [object,o] of Object.entries({...outdoor,...town,...coast,...farm})){const name=object.startsWith('tree ')?object.slice(5):o.label;if(masterOf(name))continue;saveMaster({name,format:1,revision:1,spec:normal({kind:'Object',object,seed:1})},true);n++}
for(const name of [...civicNames,'Interwar semi','Farmhouse']){if(masterOf(name))continue;saveMaster({name,format:1,revision:1,spec:normal(defaults('Building',name))},true);n++}
console.log(n,'new masters')
