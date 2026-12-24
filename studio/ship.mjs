import {surface} from './workshop.mjs'

// The preview berth is an engine transport detail, never a source of panels or tuning.
export const shipFields={
 tonnes:['Displacement · t',128,1,50000],ahead:['Ahead · m/s',13,1,40],astern:['Reverse · m/s',4,.1,20],
 thrust:['Thrust · kN',250,1,50000],turn:['Turn · rad/s',.28,.01,2],lag:['Rudder lag · s',.85,.05,5],draft:['Draft · m',1.6,.2,12],
 deck:['Deck Y · m',1.7,.25,20],area:['Waterplane · m²',97,1,8000],volume:['Floodable · m³',214,1,50000],
 aft:['Aft X · m',-9,-100,-.25],split:['Bulkhead X · m',-.8,-99,99],bow:['Forward X · m',8,.25,100],
 floor:['Hold floor Y · m',-1.37,-12,-.05],roof:['Hold roof Y · m',1.48,.05,20],outer:['Half width · m',2.68,.25,20],
 helmX:['Helm X · m',2,-100,100],helmY:['Helm eye Y · m',3.31,.25,60],helmZ:['Helm Z · m',0,-20,20]
}
export function validateShip(s){
 for(const [key,[label,,min,max]] of Object.entries(shipFields)){
  if(!Number.isFinite(s[key])||s[key]<min||s[key]>max)throw Error(label+' must be between '+min+' and '+max)
 }
 if(s.aft+.25>s.split||s.split+.25>s.bow)throw Error('Leave at least 25 cm on both sides of the bulkhead')
 if(s.forwardSplit!=null&&(!Number.isFinite(s.forwardSplit)||s.forwardSplit<s.split+.25||s.forwardSplit>s.bow-.25))throw Error('Place the second bulkhead between the first and the bow')
 if(s.floor< -s.draft||s.roof>s.deck)throw Error('Keep hold heights between keel and deck')
 if(s.thrust>s.tonnes*12)throw Error('Reduce thrust or increase displacement')
 return s
}
export function shipPacket(d){
 if(!d.ship)return new Uint8Array()
 const s=validateShip(d.ship)
 let half=0,beam=0,high=0
 for(const b of d.blocks){
  half=Math.max(half,Math.abs(b.p[0])+b.s[0]/2)
  beam=Math.max(beam,Math.abs(b.p[2])+b.s[2]/2)
  high=Math.max(high,b.p[1]+b.s[1]/2)
 }
 return new Uint8Array(new Float32Array([...Object.keys(shipFields).map(k=>s[k]),
  Math.max(half,-s.aft,s.bow),Math.max(beam,s.outer),Math.max(high,s.deck),s.forwardSplit??s.split]).buffer)
}
export function newShip(name='New vessel'){
 const ship=Object.fromEntries(Object.entries(shipFields).map(([key,[,value]])=>[key,value]))
 const blocks=[]
 function panel(part,p,s,color,mat=4,shell=false){
  blocks.push({part,id:'u'+(blocks.length+1),p,s,mat,color,...(shell?{shell,surface:surface('Ship hull')}: {})})
 }
 // Welded coastal workboat with a hollow hull, service deck and open-backed wheelhouse.
 const width=x=>3.1-.2*Math.max(0,-x-9)-.098*Math.max(0,x-7)**2
 for(let j=0;j<24;j++){
  const x=j-11.5,w=width(x)
  panel('Hull / Keel',[x,-1.5,0],[1,.2,w*2],'#873e32',4,true)
  panel('Deck / Plating',[x,1.6,0],[1,.2,w*2],'#75837c',4,true)
  for(const sign of [-1,1]){
   panel('Hull / '+(sign<0?'Port':'Starboard'),[x,.05,sign*(w-.11)],[1,2.9,.22],'#285572',4,true)
   if(j&&Math.abs(w-width(x-1))>.001){
    const step=Math.abs(w-width(x-1)),edge=Math.min(w,width(x-1)),x0=x-.5+Math.sign(width(x-1)-w)*.055
    if(step>.22)panel('Hull / Returns',[x0,.05,sign*(edge+(step-.22)*.5)],[.11,2.9,step-.22],'#285572',4,true)
    panel('Gunwale / Returns',[x0,1.84,sign*(edge+step*.5-.08)],[.11,.28,step],'#e9bc4b')
    panel('Rail / Returns',[x0,2.67,sign*(edge+step*.5-.08)],[.07,.065,step],'#c1ccd0')
   }
   panel('Gunwale',[x,1.84,sign*(w-.08)],[1,.28,.16],'#e9bc4b')
   if(j%2===0)panel('Rail / Posts',[x,2.25,sign*(w-.08)],[.06,.84,.06],'#c1ccd0')
   panel('Rail / Cap',[x,2.67,sign*(w-.08)],[1,.065,.09],'#c1ccd0')
  }
  if(j===0||j===23)panel('Hull / Ends',[x+Math.sign(x)*.4,.05,0],[.2,2.9,2*w-.44],'#285572',4,true)
 }
 for(const side of [-1,1]){
  panel('Cabin / Sill',[1.5,2.26,side*1.73],[4,1.12,.14],'#f3ecd7')
  panel('Cabin / Side lights',[1.5,3.39,side*1.73],[4,1.14,.08],'#6393a7',5)
  for(let j=0;j<4;j++)panel('Cabin / Pillars',[-.44+1.29*j,3.39,side*1.73],[.11,1.14,.14],'#f3ecd7')
 }
 panel('Cabin / Console',[3.42,2.26,0],[.16,1.12,3.32],'#f3ecd7')
 panel('Cabin / Windscreen',[3.42,3.39,0],[.08,1.14,3.32],'#6e9fb8',5)
 panel('Cabin / Roof',[1.5,4.05,0],[4.48,.18,4],'#f3ecd7')
 panel('Helm',[2.61,2.72,0],[.28,.26,.64],'#263341')
 panel('Helm / Stand',[2.61,2.15,0],[.13,.9,.14],'#455568')
 for(const sign of [-1,1]){
  panel('Cabin / Navigation light',[1.86,4.22,sign*1.88],[.25,.16,.18],sign<0?'#cd342d':'#36a46f',7)
  for(const x of [-9,-6,-3,0,3,6]){
   panel('Hull / Fender',[x,.96,sign*3.2],[.33,1.1,.26],'#222e36',7)
   for(const y of [.52,1.4])panel('Hull / Fender straps',[x,y,sign*3.21],[.355,.085,.285],'#49545a')
  }
  for(const x of [-10.3,7.8]){
   panel('Mooring / Base',[x,1.75,sign*2.02],[1.12,.1,.52],'#384c54')
   for(const off of [-.28,.28]){
    panel('Mooring / Bitts',[x+off,2,sign*2.02],[.22,.4,.22],'#36414d')
    panel('Mooring / Caps',[x+off,2.23,sign*2.02],[.32,.06,.32],'#e9bc4b')
   }
  }
  panel('Mast / Aerial',[.27,5.02,sign*1.35],[.036,1.76,.036],'#36414d')
  panel('Cabin / Wiper',[3.47,3.36,sign*.86],[.042,.72,.038],'#212d36')
  panel('Cabin / Handrail',[1.5,2.72,sign*1.87],[3.85,.045,.05],'#d6d8d4')
  for(const x of [-.36,1.5,3.36])panel('Cabin / Handrail feet',[x,2.72,sign*1.83],[.05,.05,.10],'#d6d8d4')
 }
 panel('Mast / Foot',[1.34,4.26,0],[.55,.24,.55],'#36414d')
 panel('Mast / Upright',[1.34,5.13,0],[.17,1.5,.17],'#e8e1d0')
 panel('Mast / Radar',[1.34,5.46,0],[.28,.16,1.78],'#eff0e8')
 panel('Mast / Beacon',[1.34,6.04,0],[.22,.32,.22],'#f4a032',7)
 panel('Engine hatch / Rim',[-4,1.8,0],[4.24,.2,2.92],'#374450')
 panel('Engine hatch / Lid',[-4,1.95,0],[4,.1,2.76],'#607f81')
 for(let j=0;j<11;j++)panel('Engine hatch / Vents',[-5.55+j*.31,2.046,0],[.11,.092,2.28],'#344753')
 return {name,format:1,origin:[0,0,0],slot:10,ship,blocks,next:blocks.length+1}
}
