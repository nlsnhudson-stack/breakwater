import {transact,project,bounds,sub} from './model.mjs'
export const kits=['Sash window','Oak staircase','Terraced house','Fitted kitchen','Passenger carriage','Commuter aircraft','Dry stone wall','Street lamp','Fruit tree','Worker','Farm gate','Platform canopy','Cabin seat','Hull sections','Panel van']
export function kit(i,count=6){
 const ops=[]
 const box=(part,x,y,z,w,h,d,mat=6,color)=>ops.push({op:'add',part,p:[x,y+h/2,z],s:[w,h,d],mat,color})
 const iron='#303b43',ivory='#ffefce',teal='#29656a',slate='#36495b',red='#af4936'
 function window(x,y,z){
 box('Glass',x,y,z,1.13,1.55,.04,5)
 for(let j of [-1,0,1]){
 box('Sashes',x+j*.58,y,z+.026,.055,1.6,.105,6,ivory)
 box('Sashes',x,y+.77+j*.77,z+.02,1.22,.06,.11,6,ivory)}
 box('Sill',x,y-.06,z,1.38,.09,.24,0,ivory)
 }
 const n=Math.min(Math.max(count,2),32)
 if(i===0)window(0,.06,0)
 if(i===1)for(let k=0;k<n;k++){box('Treads',0,.18*k,k*.27,1,.18,.27);box('Rails',.48,.18*k+.18,k*.27,.05,.82,.05,4);box('Handrail',.48,.18*k+1,k*.27,.075,.065,.33)}
 if(i===2){
 for(let l=0;l<2;l++){
 let y=l*3.05
 box('Floor '+l,0,y,0,6,.15,8)
 for(let s of [-1,1])box('Party wall',s*2.91,y+.15,0,.18,2.9,8,3)
 box('Rear',0,y+.15,-3.9,5.64,2.9,.2,3)
 box('Facade',0,y+.15,3.9,5.64,2.9,.2,3)
 for(let j of [-1,1]){
 let door=l===0&&j===1,h=door?2.22:1.6,a=y+(door?.15:.77)
 ops.push({op:'cut',where:{part:'Facade'},p:[j*1.45,a+h/2,3.9],s:[1.2,h,.5]})
 if(door){box('Door',1.45,a,3.9,1.2,h,.135,6,teal);box('Brass',1.83,a+1,3.99,.095,.09,.08,4,'#deb065')}
 else window(j*1.45,a,3.97)
 }}
 for(let j=0;j<16;j++)box('Roof',0,6.1+.137*j,0,6.3,.14,8.3-j*.5,4,slate)
 box('Chimney',2.32,6.1,0,.65,2.8,.8,3)
 }
 if(i===3)for(let j=0;j<n;j++){
 let x=j*.6
 box('Base',x,0,0,.595,.85,.57,6,teal);box('Worktop',x,.85,0,.6,.055,.64,0,ivory)
 box('Cupboard',x,1.45,-.12,.595,.65,.34,6,teal)
 for(let [y,z] of [[.71,.3],[1.52,.07]])box('Handles',x,y,z,.25,.026,.04,4,'#e0bd81')
 box('Tiles',x,.905,-.25,.598,.54,.034,0,ivory)}
 if(i===4||i===14){
 let l=i===4?n*1.3:5,w=i===4?2.82:2.1
 box('Chassis',0,.55,0,l,.25,w,4,iron);box('Roof',0,2.92,0,l,.12,w,4,ivory)
 for(let s of [-1,1]){
 box('Side',0,.8,s*w/2,l,.8,.1,4,teal);box('Windows',0,1.6,s*w/2,l,1.32,.06,5)
 for(let k=0;k<=n;k++)box('Pillars',l*(k/n-.5),1.6,s*w/2,.12,1.32,.095,4,ivory)
 box('Ends',s*l/2,.8,0,.08,2.12,w,4,ivory)
 for(let a of [-1,1])ops.push({op:'cylinder',part:'Wheels',p:[l*.32*a,.39,s*w*.41],s:[.78,.78,.24],n:14,color:iron})}}
 if(i===5||i===13){
 ops.push({op:'loft',part:i===5?'Fuselage':'Hull',p:[0,0,0],sections:i===5?[[-8,1.9,.45,.43],[-4,1.5,2,2],[4,1.5,2,2],[6,1.3,.4,.42]]:[[-7,1.4,2.6,3],[3,1.4,2.6,3.9],[7,1.9,2,.15]],n:18,color:ivory})
 if(i===5){box('Wings',.42,1,0,2,.19,15,4,slate);box('Tail',-6.48,1.92,0,2,2.65,.24,4,red);box('Tailplane',-6.72,2,0,1,.2,5,4);for(let s of [-1,1])for(let j=-3;j<=4;j++)box('Windows',j,1.68,s,.44,.44,.05,5)}
 }
 if(i===6)for(let k=0;k<6;k++)for(let j=0;j<n;j++)box('Course '+k,(j+k%2*.5)*.48,k*.18,0,.474,.177,.38+(j*7+k)%4*.02,0,['#847e72','#a69b88','#918a7f'][(k+j*2)%3])
 if(i===7){box('Base',0,0,0,.28,.65,.28,4);box('Pole',0,.65,0,.11,4,.11,4);box('Bracket',.4,4.65,0,1,.09,.12,4);box('Lamp',.86,4.5,0,.55,.15,.35,7,ivory)}
 if(i===8){box('Trunk',0,0,0,.32,2.8,.32,6,'#614a32');for(let j=0;j<15;j++)box('Crown',Math.sin(j*4),1.9+j*.1,Math.cos(j*4),1.42,1.5,1.36,8,['#486638','#567c46','#749348'][j%3])}
 if(i===9){for(let s of [-1,1]){box('Trouser',s*.115,0,0,.21,.82,.22,7,slate);box('Arms',s*.31,.83,0,.153,.57,.21,7,'#ee7827')}box('Jacket',0,.82,0,.47,.61,.25,7,'#fc8627');box('Head',0,1.43,0,.29,.31,.27,7,'#bc8a61');box('Hard hat',0,1.74,.02,.34,.09,.37,7,'#ffcb37')}
 if(i===10){for(let s of [-1,1])box('Post',s*1.7,0,0,.16,1.38,.16);for(let k=0;k<5;k++)box('Rails',0,.14+k*.25,0,3.24,.11,.063)}
 if(i===11){for(let k=0;k<n;k++){box('Post',k*2,0,0,.16,3.4,.16,4,teal);box('Roof',k*2,3.4,0,2,.2,4,4,slate)}}
 if(i===12){box('Foot',0,0,0,.29,.41,.36,4);box('Cushion',0,.41,0,.56,.13,.51,7,teal);box('Backrest',0,.54,-.21,.56,.65,.12,7,teal);box('Headrest',0,1.19,-.21,.48,.19,.14,7,ivory)}
 const d=transact(project(kits[i]),ops).doc,b=bounds(d.blocks)
 for(let v of d.blocks)v.p=sub(v.p,[b.c[0],b.lo[1],b.c[2]])
 return d
}
