// Put one of each kind of person on the People shelf, doing something that suits
// them, and one of each carriage that stands by itself. Masters that are already there are left alone.
import {saveMaster} from '../store.mjs'
import {masterOf} from '../masters.mjs'
import {defaults,normal} from '../construct.mjs'
import {lines} from '../people/looks.mjs'
import {carriages} from '../trains.mjs'
const doing={civilian:'stand',worker:'toil',smart:'phone',police:'guard',fire:'stand',medic:'clip',trader:'serve',barista:'serve',chef:'cook',farmer:'look',docker:'clip',postie:'browse',shop:'serve',nurse:'clip',jogger:'train',child:'play',sailor:'look',steward:'serve',officer:'look',engineer:'clip',guest:'look',singer:'dance',railway:'look',lifeguard:'look',guard:'guard'}
let n=0;for(const [as,name] of Object.entries(lines)){if(masterOf(name))continue;saveMaster({name,format:1,revision:1,spec:normal({...defaults('Object','person'),as,pose:doing[as],seed:n*3+1})},true);n++}
for(const [name,pose] of [['Passer-by on the phone','phone'],['Passer-by sitting','sit'],['Passer-by talking','chat']]){if(masterOf(name))continue;saveMaster({name,format:1,revision:1,spec:normal({...defaults('Object','person'),pose,seed:n*3+1})},true);n++}
console.log(n,'new people')
for(const car of carriages){const name='Standing '+car.toLowerCase();if(!masterOf(name))saveMaster({name,format:1,revision:1,spec:normal({...defaults('Object','carriage'),car})},true)}
