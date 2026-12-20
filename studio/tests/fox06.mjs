import {fittings} from './fox-fittings.mjs'
import {loadBell,save,run} from '../store.mjs'
import {transact,check} from '../model.mjs'
import {pathToFileURL} from 'node:url'
export function fox(){
 const original=loadBell(63000)
 const [ox,oy,oz]=original.origin,world=([x,y,z])=>[x-12.5,y+.18,-8.5-z]
 const local=(x,y,z)=>[x-12.5-ox,y+.18-oy,-8.5-z-oz]
 const plan=(x,z)=>[x-12.5-ox,-8.5-z-oz]
 const ops=[],commands=(kind,part,floor,base,height,x,z,r,b,opts={})=>ops.push({op:'architecture',kind,part,floor,base:base+.18,height,a:plan(x,z),b:plan(r,b),...opts})
 const depth=2.95
 commands('Cellar','Cellar / Foundation',-1,-depth,depth-.18,-6.5,0,6.5,10.5,{thickness:.3})
 commands('Stairs','Cellar / East stair',-1,-depth,depth,4.88,2.615,6.16,7.035)
 // The upper deck has an identical stair opening. Keep all native row identities.
 const plate=original.blocks.find(b=>b.id==='r9')
 plate.p=local(-.814,-.09,5.25);plate.s[0]=11.372
 for(const [x,z,w,d] of [[5.686,1.298,1.628,2.596],[5.686,8.7675,1.628,3.465],[6.346,4.8155,.308,4.439]]){
 commands('Floor','Public bar / Stair landing',0,0,1,x-w/2,z-d/2,x+w/2,z+d/2)
 }
 fittings({commands,original,local,depth})
 const d=transact(original,ops).doc
 d.name='The Fox 06'
 const look=(from,to,lens=.56)=>({from:world(from),to:world(to),lens})
 const walk=(from,to,cont=false)=>({from:world(from),to:world(to),walk:cont?'continue':true})
 d.tour=[
 look([-5,3.6,-13],[0,4.3,1],.49),
 look([-.35,1.56,1.1],[-.59,1.47,8],.49),
 look([-2.31,1.49,6.32],[-.43,1.37,7.91],.39),
 look([4.55,-1.37,1.48],[-1,-1.65,6.9]),
 look([5.48,5.35,8.45],[-4,5.05,3.24]),
 look([-1.3,-1.332,5.845],[-4,-1.502,9.736],.56),
 look([-.51,-1.53,1.42],[-3.91,-2.2,4.12],.48),
 look([4.436,-1.3,7.291],[3.744,-1.787,9.58],.66),
 walk([0,0,-1.7],[0,0,4.9]),
 walk([0,0,4.9],[0,0,6.21],true),
 walk([0,0,6.21],[3.14,0,6.21],true),
 walk([3.14,0,6.21],[3.14,0,8.37],true),
 walk([3.14,0,8.37],[5.52,0,8.37],true),
 walk([5.52,0,8.37],[5.52,-depth,1.45],true),
 walk([5.52,-depth,1.45],[1,-depth,1.45],true),
 walk([1,-depth,1.45],[1,-depth,4.7],true),
 walk([1,-depth,4.7],[1,-depth,1.45],true),
 walk([1,-depth,1.45],[5.52,-depth,1.45],true),
 walk([5.52,-depth,1.45],[5.52,0,8.37],true),
 walk([5.52,-depth,1.45],[-1.715,-depth,1.45]),
 walk([-1.715,-depth,1.45],[-1.715,-depth,8.4],true),
 walk([5.52,-depth,1.45],[4.36,-depth,1.45]),
 walk([4.36,-depth,1.45],[4.36,-depth,8.14],true),
 walk([5.52,0,1.64],[5.52,3.75,7.57])]
 return check(d)
}
if(process.argv[1]&&import.meta.url===pathToFileURL(process.argv[1]).href){
 const d=fox()
 console.log(save(d),d.blocks.length)
 if(process.argv[2])console.log(await run(d,process.argv[2],null,'fox06',1600))
}
