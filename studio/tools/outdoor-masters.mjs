// Put the outdoor pieces on the shelf as masters, each under its own name.
// Masters that are already there are left alone.
import {saveMaster} from '../store.mjs'
import {coast} from '../coastthings.mjs'
import {farm} from '../farmthings.mjs'
import {fair} from '../fairthings.mjs'
import {city} from '../citythings.mjs'
import {grounds} from '../cityworks.mjs'
import {airside} from '../airport.mjs'
import {clutter} from '../streetthings.mjs'
import {rideThings} from '../rides.mjs'
import {parkSets} from '../parksets.mjs'
import {park} from '../parkthings.mjs'
import {platformThings} from '../stations.mjs'
import {masterOf} from '../masters.mjs'
import {normal} from '../construct.mjs'
import {outdoor} from '../outdoors.mjs'
import {town} from '../townthings.mjs'
import {civicNames,defaults} from '../construct.mjs'
let n=0;for(const [object,o] of Object.entries({...outdoor,...town,...coast,...farm,...fair,...city,...grounds,...airside,...platformThings,...clutter,...park,...rideThings,...parkSets})){const name=object.startsWith('tree ')?object.slice(5):o.label;if(masterOf(name))continue;saveMaster({name,format:1,revision:1,spec:normal({kind:'Object',object,seed:1})},true);n++}
for(const name of [...civicNames,'Interwar semi','Farmhouse','Modern house','Modern terrace','Bungalow']){if(masterOf(name))continue;saveMaster({name,format:1,revision:1,spec:normal(defaults('Building',name))},true);n++}
for(const [name,style,title] of [['Cinema','Bell Street cinema','Odeon'],['Library','Bell Street library','Library']]){if(masterOf(name))continue;saveMaster({name,format:1,revision:1,spec:normal({...defaults('Building',style),title})},true);n++}
console.log(n,'new masters')
