// What each standard vehicle looks like, for shaper.mjs.
// They keep the size, wheels and driving of the vehicles they replace.
import {bench,body,ink,coats as C} from './shaper.mjs'
import {proportions,bodyKind,outlines,shapeSettings,shapeRange} from './vehicles.mjs'
const {PAINT,DARK,SEAM,GLASS,TYRE,LAMP,AMBER,RED,CHROME,STEEL,BLUE,WHITE}=ink,COOL='#e2f7ff',FLASH='#2785ff',GREY='#23272e'
const sides=[-1,1],at=(zone,s)=>zone+(s>0?1:0)
export const styles={
 front:{swept:'Swept back',square:'Square',round:'Round',slim:'Slim',upright:'Upright grille'},
 rear:{blocks:'Blocks',tall:'Tall',round:'Round',slim:'Slim bar'},
 wheels:{five:'Five spokes',six:'Six spokes',star:'Many spokes',wire:'Wire',steel:'Steel'},
 type:{closed:'Hard top',open:'Open top',pickup:'Pickup'}}

function cabin(B,s,T,{rows=2,cloth='#485165',trim=DARK,gap=.93,row2=true,wheel=.405}={}){
 const w=s.w,z=.41*Math.min(1.08,w/.9),y=s.belt*.559,x=s.seat,sw=Math.min(.54,w-.36)
 for(const e of sides)B.seat(x,y,e*z,sw,cloth)
 if(rows>1&&row2){const X=x-gap,ww=2*w-.42;B.seat(X,y,0,ww,cloth,{bench:true});for(const e of sides)B.box(1,[X-.31,y+.66,e*z],[.07,.10,.24],cloth)}
 const dx=x+.53,dy=s.belt-.038,W=2*w-.30
 // A bulkhead, and a shelf up to the screen, so nobody looks into the engine.
 {const X=Math.min(s.screen+.02,s.l-.14),D=2*T.half(X,s.belt-.05)-.10,x0=dx+.30;B.box(1,[X,s.belt*.70,0],[.03,s.belt*.60-.006,D],trim);if(X-x0>.02)B.box(1,[(x0+X)/2,s.belt-.045,0],[X-x0,.03,D],trim)}
 B.box(1,[dx+.17,dy-.055,0],[.32,.07,W],trim);B.box(1,[dx+.10,dy-.14,0],[.26,.11,W],GREY);B.box(1,[dx+.12,dy-.25,0],[.2,.12,W-.08],trim)
 B.box(1,[dx+.02,dy-.005,wheel],[.19,.05,.38],SEAM);B.box(1,[dx-.075,dy-.045,wheel],[.012,.07,.31],'#101820')
 for(const e of sides)B.box(1,[dx-.083,dy-.045,wheel+e*.075],[.008,.045,.075],'#95dced',C.glow)
 B.box(1,[dx-.035,dy-.12,0],[.014,.10,.23],'#286492',C.glow);for(let k=-1;k<2;k++)B.box(1,[dx-.035,dy-.205,k*.07],[.018,.03,.045],k?STEEL:AMBER,k?C.metal:C.glow)
 for(const e of sides)B.box(1,[dx-.03,dy-.10,e*(w-.23)],[.02,.05,.11],SEAM)
 B.steering(dx-.21,dy,wheel)
 B.box(1,[x+.06,y-.02,0],[.78,.16,.17],trim);B.tube(1,[x+.26,y+.05,0],[x+.22,y+.18,0],.022,CHROME,C.metal);B.box(1,[x+.215,y+.20,0],[.05,.055,.05],SEAM)
 for(const e of sides){B.box(at(4,e),[x+.18,s.belt-.17,e*(w-.135)],[1.0,.05,.06],trim);if(rows>1)B.box(at(2,e),[x-gap+.02,s.belt-.17,e*(w-.135)],[.7,.05,.06],trim)}
}
const wheels=(B,s,style)=>{for(let i=0;i<4;i++){const e=i&1?1:-1,back=i>1,width=style.width??.215,z=Math.min(s.track,s.w-.02-width/2);B.wheel(20+i,back?-s.rear:s.front,e*z,back?s.radiusBack??s.radius:s.radius,width,style)}}
// The parts brought over from the old vehicle: chassis, engine and load.
const carry=(B,old,keep)=>{for(const b of old)if(b.tag||b.zone===6||keep?.(b))B.blocks.push({...b,id:undefined,part:undefined})}

// Lamps, grille and bumper, wrapped round the nose. Sizes across are given as
// the turn round the corner that T.face takes: see shaper.mjs.
const turn=(z,pivot=.75)=>Math.atan(z/pivot)*2/Math.PI,BLACK='#12171e',HOUSE='#2a333c',DEEP='#9c1019'
const lampShapes={
 swept:n=>[[n-.165,.36,.55],[n-.120,.335,.65],[n-.058,.36,.715],[n-.046,.41,.725]],
 square:n=>[[n-.215,.375,.61],[n-.055,.375,.655]],
 upright:n=>[[n-.215,.385,.62],[n-.055,.385,.66]],
 slim:n=>[[n-.112,.37,.585],[n-.080,.34,.665],[n-.040,.40,.745]]}
const grow=(rows,y,t)=>rows.map((r,i)=>[r[0]+(i===0?-y:i===rows.length-1?y:0),r[1]-t,r[2]+t])
function nosework(B,T,s,o,n){
 const G=T.ground,{l,w}=s,f=o.front??'swept',face=T.face,mid={both:false},P=o.pivot??.75,q=z=>turn(z,P)
 if(f!=='round'&&f!=='none'){const h=(o.lampRows??lampShapes[f])(n),a=h[0],b=h.at(-1),low=(x,k)=>x+k,thin=f==='slim'
  face(9,1,grow(h,.008,.010),SEAM,C.plain,{out:.001});face(9,1,h,HOUSE,C.metal,{out:.003})
  const y=(a[0]+b[0])/2,r=Math.min(.044,(b[0]-a[0])*.34),u=Math.max(...h.map(v=>v[1]))+.03;for(const k of thin?[0,.055,.11]:[0,.095])T.lamp(9,1,y+(thin?.006*k*10:0),u+k,thin?.022:r,LAMP,C.head,{out:.010,bezel:thin?null:CHROME,ring:.008})
  // The daytime strip under the lamps, and the indicator at the outer end.
  if(o.day!==false)face(9,1,[[a[0]+.004,a[1]+.006,a[2]-.004],[a[0]+.022,a[1]+.002,a[2]+.012]],COOL,C.head,{out:.007})
  face(9,1,[[h.at(-2)[0]-.012,h.at(-2)[2]-.040,h.at(-2)[2]-.004],[b[0]-.008,b[2]-.036,b[2]-.008]],AMBER,C.signal,{out:.006})}
 const g=o.grille??[n-.165,n-.062,.30]
 if(g){const gw=q(g[2]),gb=q(g[3]??g[2]*.94),shine=o.brightwork?CHROME:BLACK,coat=o.brightwork?C.metal:C.plain,parts=o.twin?[[.022,gw]]:[[-gw,gw]],m=o.twin?{}:mid
  for(const [a,b] of parts){const k=(y,e)=>{const u=(y-g[0])/(g[1]-g[0]),W=gb+(gw-gb)*u;return a<0?[y,-W-e,W+e]:[y,a-e,W+e]}
   face(9,1,[[g[0]-.014,...k(g[0],.012).slice(1)],[g[1]+.014,...k(g[1],.012).slice(1)]],shine,coat,{...m,out:.003});face(9,1,[k(g[0],0),k(g[1],0)],SEAM,C.plain,{...m,out:.006})
   const bars=o.slats??3;if(o.upright)for(let j=1;j<=bars*2;j++){const x=a+(b-a)*j/(bars*2+1);face(9,1,[[g[0],x-.004,x+.004],[g[1],x-.004,x+.004]],CHROME,C.metal,{...m,out:.013,n:1})}
   else for(let j=0;j<bars;j++){const y=g[0]+(g[1]-g[0])*(j+.5)/bars,h=o.barHigh??.007;face(9,1,[k(y-h,-.008),k(y+h,-.008)],o.brightwork?CHROME:STEEL,C.metal,{...m,out:.012})}}
  if(o.slash)face(9,1,[[g[0]+.004,-gb+.01,-gb+.045],[g[1]-.004,gw-.045,gw-.01]],CHROME,C.metal,{...mid,out:.016})}
 if(f==='round'){const y=o.lampY??n-.16,r=o.lampR??.105,z=o.lampZ??w-.30,e=q(z);T.lamp(9,1,y,e,r,LAMP,C.head,{out:.018,bezel:o.bezel??CHROME,ring:.018});const v=o.signalY??y-r-.075,Z=q(o.signalZ??z);T.lamp(9,1,v,Z,.036,AMBER,C.signal,{out:.010,bezel:CHROME,ring:.006})}
 // The bumper: a wide mouth, a duct each side with a fog lamp, and a black lip.
 const mouth=o.mouth;if(mouth!==false){const [y0,y1,z0,z1]=mouth??[G+.055,G+.175,w-.36,w-.44];face(9,1,[[y0,-q(z0),q(z0)],[y1,-q(z1??z0),q(z1??z0)]],BLACK,C.plain,{...mid,out:.002});for(let k=1;k<3;k++){const y=y0+(y1-y0)*k/3;face(9,1,[[y-.004,-q(z0)+.02,q(z0)-.02],[y+.004,-q(z0)+.02,q(z0)-.02]],HOUSE,C.plain,{...mid,out:.007})}}
 if(o.ducts!==false){const y=o.ductY??G+.07,h=o.ductH??.13;face(9,1,[[y,.475,.585],[y+h*.6,.47,.64],[y+h,.50,.655]],BLACK,C.plain,{out:.002});if(o.fogs!==false)T.lamp(9,1,y+h*.45,.545,.027,LAMP,C.head,{out:.006})}
 if(o.lip!==false)face(9,1,[[G+.012,-.66,.66],[G+.048,-.66,.66]],BLACK,C.plain,{...mid,out:.012,thick:.02})
 // Where the bonnet shuts.
 if(o.shut!==false&&!(o.type==='none')){const a=s.screen+(o.shutFrom??.12),b=l-.27;if(b-a>.3)T.over(8,[[a,w-.18],[a+(b-a)*.6,w-.21],[b,w-.34]],.008,SEAM,C.plain)}
}
function tailwork(B,T,s,o,top){
 const G=T.ground,{w}=s,r=o.rearLamps??'blocks',face=T.face,mid={both:false},b=s.belt,wrap=(rows,parts)=>{face(0,-1,grow(rows,.007,.010),SEAM,C.plain,{out:.001});face(0,-1,rows,DEEP,C.plain,{out:.003});for(const [q,c,k] of parts)face(0,-1,q,c,k,{out:.007})}
 if(r==='blocks'){const y=top-.06;wrap([[y-.205,.435,.62],[y-.155,.365,.71],[y,.385,.735]],[[[[y-.055,.395,.725],[y-.014,.395,.728]],RED,C.brake],[[[y-.145,.565,.700],[y-.060,.60,.725]],RED,C.brake],[[[y-.135,.385,.470],[y-.075,.388,.475]],WHITE,C.plain],[[[y-.135,.480,.550],[y-.075,.485,.575]],AMBER,C.signal]])}
 if(r==='tall'){const h=o.tailTall??Math.min(.34,s.roof-.22-b),y=b-.22;const p=o.tailPost??.675;wrap([[y,.46,.66],[y+.12,.48,.71],[b+.01,.58,.735],[b+.10,p,.765],[b+h,p+.005,.755]],[[[[y+.012,.475,.655],[y+.05,.475,.67]],WHITE,C.plain],[[[y+.058,.48,.675],[y+.100,.485,.690]],AMBER,C.signal],[[[y+.112,.50,.700],[b+.01,.595,.725],[b+.10,p+.012,.752],[b+h-.012,p+.015,.745]],RED,C.brake]])}
 if(r==='slim'){const y=top-(o.barDown??.075);face(0,-1,[[y-.075,-.66,.66],[y+.012,-.70,.70]],SEAM,C.plain,{...mid,out:.002});face(0,-1,[[y-.040,-.64,.64],[y-.006,-.68,.68]],RED,C.brake,{...mid,out:.007});face(0,-1,[[y-.066,.50,.60],[y-.046,.50,.61]],AMBER,C.signal,{out:.007})}
 if(r==='round')for(const [dy,c,k] of [[0,RED,C.brake],[-.135,AMBER,C.signal]])T.lamp(0,-1,top-(o.tailDown??.16)+dy,turn(w-.23),.050,c,k,{out:.016,bezel:CHROME,ring:.012})
 if(r==='none')return
 if(o.diffuser!==false){face(0,-1,[[G+.015,-.62,.62],[G+.10,-.56,.56]],BLACK,C.plain,{...mid,out:.004,thick:.02});face(0,-1,[[G+.155,.40,.56],[G+.178,.40,.57]],RED,C.plain,{out:.003})}
 if(o.lid!==false){const y=o.lidY??top-.33,z=.34;face(0,-1,[[y,-z,z],[y+.007,-z,z]],SEAM,C.plain,{...mid,out:.001});face(0,-1,[[y,z-.005,z+.002],[top-.30+.02,z+.012,z+.019]],SEAM,C.plain,{out:.001,n:1})}
}

// Changes measured from how each vehicle was drawn.
const nudged=(o,ground,arch)=>({...o,ground:(o.ground??ground)+(o.groundUp??0),arch:Math.max(.02,(o.arch??arch)+(o.archUp??0))})
// Cars of every kind.
function car(s,o,old){
 o=nudged(o,.2,.055);if(o.noseUp)o={...o,nose:(o.nose??s.belt-.17)+o.noseUp}
 const B=bench(),nose=o.nose??s.belt-.17,boot=o.boot??s.belt+.01,l=s.l,w=s.w,open=o.type==='open',pickup=o.type==='pickup',g=o.g??.03
 const paints=[...(o.paints??[])],bed=pickup?{x0:-l+.10,x1:s.tail-.07,y:.60}:null
 const cock=open?{x0:s.tail-.02,x1:s.screen-.13}:null
 const T=body(B,s,{...o,nose,boot,paints,
  ...(open?{cabin:false,glassBack:false,screen:false,panes:()=>[],pillarInk:false}:{}),
  ...(pickup?{deck:[[-l-.2,boot],[s.tail,boot],[s.tail+.02,s.belt],[s.screen,s.belt+.02],[l-.5,nose+.07],[l-.13,nose],[l,nose-.09]],ease:.03,tailZone:-l+.11,
   cabin:[[s.tail-.06,s.belt-.1],[s.tail,s.belt+.02],[s.back-.05,s.roof-.07],[s.back+.1,s.roof-.01],[0,s.roof],[s.peak-.15,s.roof-.02],[s.peak+.04,s.roof-.085],[s.screen,s.belt]]}:{}),
  cut:(x,y,a,z)=>bed&&x>bed.x0&&x<bed.x1&&y>bed.y&&a<w-.115||cock&&x>cock.x0&&x<cock.x1&&y>.52&&a<w-.13||!!o.cut?.(x,y,a,z)})
 const {split,half,edge,deck,ground,fx,wells,arch}=T,rearDoor=o.twoDoor||pickup||open?null:Math.max(-s.rear+.12,s.tail+.12),low=ground+.09
 T.seam(s.screen-.09,low,s.belt,[4]);T.seam(split-(o.twoDoor?.12:0),low,s.belt+.02,[2]);if(rearDoor!==null)T.seam(rearDoor,low,s.belt+.02,[2])
 const hy=s.belt-(o.handle??.13);T.handle(split+.17,hy,4,o.brightwork?CHROME:PAINT);if(rearDoor!==null)T.handle(rearDoor+.15,hy,2,o.brightwork?CHROME:PAINT)
 T.mirror(s.screen-.20,s.belt+(o.mirrorUp??.10),{out:.10,color:o.mirrorInk??PAINT})
 T.plate(o.plate??ground+.30,{fore:o.frontPlate!==false});if(!open)T.wipers()
 nosework(B,T,s,{...o,ground:o.ground},nose);tailwork(B,T,s,o,boot)
 if(o.badge!==false){const y=o.badgeAt??nose-.112;B.disc(9,edge(y,0,1)+.016,y,0,.040,.014,'x',CHROME,C.metal,.012);B.disc(9,edge(y,0,1)+.022,y,0,.028,.010,'x',HOUSE,C.metal,.012);B.disc(0,edge(boot-.13,0,-1)-.006,boot-.13,0,.034,.012,'x',CHROME,C.metal,.012)}
 if(o.bumper){const c=o.bumper==='chrome'?CHROME:o.bumper,k=o.bumper==='chrome'?C.metal:C.plain,y=o.bumperY??ground+.18,h=(o.bumperH??.095)/2;for(const dir of [1,-1]){const Z=dir>0?9:0;T.face(Z,dir,[[y-h,-.74,.74],[y-h*.4,-.76,.76],[y+h*.4,-.76,.76],[y+h,-.74,.74]],c,k,{both:false,out:.055,thick:.05})
  if(o.bumper==='chrome')for(const e of sides)B.loft(Z,[[edge(y,.34,dir)+dir*.075,y,e*.36,.05,.045],[edge(y,.34,dir)+dir*.075,y+.001,e*.36,.05,.045]].map((q,i)=>[q[0]+(i?.02:-.02)*1,q[1],q[2],.17,.05]),c,k)}}
 for(const e of o.exhausts??[-1])B.disc(0,edge(ground+.07,Math.abs(e)*(w-.38),-1)-.01,ground+.055,e*(w-.38),.034,.10,'x',CHROME,C.metal,.016,.022),B.disc(0,edge(ground+.07,Math.abs(e)*(w-.38),-1)+.02,ground+.055,e*(w-.38),.024,.02,'x',SEAM,C.plain,.016)
 if(o.rails){const c=o.rails===2?BLACK:CHROME,k=o.rails===2?C.plain:C.metal,a=s.back+.12,b=s.peak-.10;for(const e of sides){const z=half(-.4,s.roof-.05)-.045,y=x=>T.height(x,z)+.042;B.loft(7,[[a,y(a)-.040,e*z,.02,.03],[a+.10,y(a+.1),e*z,.026,.034],[(a+b)/2,y((a+b)/2),e*z,.026,.034],[b-.10,y(b-.1),e*z,.026,.034],[b,y(b)-.040,e*z,.02,.03]],c,k)}}
 if(o.spoiler)B.loft(7,[[s.back-.17,s.roof-.062,0,.018,2*w-.66],[s.back-.06,s.roof-.048,0,.030,2*w-.60],[s.back+.10,s.roof-.030,0,.030,2*w-.56]]),B.box(7,[s.back-.172,s.roof-.062,0],[.010,.016,.34],RED,C.brake)
 if(o.aerial!==false&&!open)B.box(7,[s.back+.28,s.roof+.02,0],[.10,.045,.028],SEAM)
 T.strip(Math.max(s.tail+.1,split-(s.back<split-.35?1.2:.1)),s.screen-.15,s.belt+.016,.016,x=>x>split?4:2,o.waistline?CHROME:BLACK,o.waistline?C.metal:C.plain,-.004,.012)
 if(o.rub)T.strip(-s.rear+wells[1][1]+arch+.05,s.front-wells[0][1]-arch-.05,o.rubY??.50,.04,x=>x>split?4:2,o.rub===1?SEAM:o.rub,o.rub===CHROME?C.metal:C.plain)
 if(pickup){for(let k=-5;k<=5;k++){const a=bed.x0+.16*Math.abs(k*.135)**2+.03;B.box(0,[(a+bed.x1)/2,bed.y+.012,k*.135],[bed.x1-a-.02,.02,.05],STEEL,C.metal)}
  for(const e of sides){B.loft(at(2,e),[-l+.30,-l+.6,-s.rear,(bed.x1-s.rear)/2,bed.x1].map(x=>[x,T.height(x,half(x,s.belt-.1)-.07)+.010,e*(half(x,s.belt-.1)-.062),.026,.085]),SEAM,C.plain,{round:0});const X=s.tail-.16;B.tube(7,[X,boot,e*(w-.17)],[X,s.roof-.02,e*(w-.30)],.05,CHROME,C.metal);B.tube(7,[X,s.roof-.10,e*(w-.29)],[X-.55,boot+.02,e*(w-.17)],.04,CHROME,C.metal)}
  B.box(7,[s.tail-.16,s.roof+.005,0],[.06,.06,2*w-.58],CHROME,C.metal);for(let k=-1;k<3;k++)B.disc(7,s.tail-.10,s.roof+.085,(k-.5)*.30,.07,.07,'x',LAMP,C.head,.02);B.box(0,[edge(boot-.12,.1,-1)-.01,boot-.14,0],[.012,.05,.26],SEAM)}
 if(open){const top=s.belt+.40,z0=half(s.screen-.1,s.belt)-.06,z1=z0-.10,x0=s.screen-.02,x1=s.peak+.02,y0=s.belt+.015,bend=(x,z)=>x-.16*z*z,at2=(t,u)=>{const W=z0+(z1-z0)*t,z=(2*u-1)*W;return [bend(x0+(x1-x0)*t,z),y0+(top-y0)*t,z]}
  for(let j=0;j<5;j++)for(let i=0;i<6;i++){const P=[];for(let k=0;k<8;k++){const q=at2((j+(k>>1&1))/5,(i+(k>>2))/6);P.push([q[0]+(k&1?.006:-.006),q[1],q[2]])}B.hex(11,P,GLASS,C.glass)}
  for(const e of [0,1])B.tube(7,at2(0,e),at2(1,e),.045,CHROME,C.metal);for(let i=0;i<6;i++){B.tube(7,at2(1,i/6),at2(1,(i+1)/6),.040,CHROME,C.metal);B.tube(8,at2(0,i/6),at2(0,(i+1)/6),.026,SEAM,C.plain)}B.box(1,[bend(x1,0)-.05,top-.03,0],[.02,.055,.2],SEAM)
  for(const e of sides){const Z=e*.41,X=s.seat-.50;for(const q of sides)B.tube(1,[X,s.belt-.05,Z+q*.15],[X-.02,s.belt+.27,Z+q*.13],.04,CHROME,C.metal);B.box(1,[X-.02,s.belt+.285,Z],[.045,.04,.30],CHROME,C.metal)}
  for(let k=0;k<4;k++)B.box(0,[s.tail-.06-.11*k,s.belt+.05-(k===3?.03:0),0],[.115,.10-(k&1?.02:0),2*w-.34-.04*k],'#262530')
  T.strip(s.tail,s.screen-.16,s.belt+.012,.018,x=>x>split?4:2,CHROME,C.metal,-.035)}
 o.extra?.(B,T,s)
 cabin(B,s,T,{rows:o.twoDoor||pickup||open?1:2,cloth:o.cloth,gap:o.legroom})
 wheels(B,s,{g:Math.max(.026,g),width:o.tyre??.215,style:o.wheel??'five',rim:o.rim,hub:o.hub,spoke:o.spoke})
 carry(B,old,o.keep);return B.blocks
}

// Vans, buses, lorries: a box with a cab at the front.
function van(s,o,old){
 o=nudged(o,.24,.07)
 const B=bench(),l=s.l,w=s.w,flat=!!o.flat,g=o.g??.035,nose=flat?s.belt:o.nose??s.belt-.16,cap=o.cap??Math.min(2.06,s.roof-.14),r=s.roof,ground=o.ground??.24,split=s.seat-(o.crew?1.59:.616)
 const load=o.loadGlass??[],door=o.busDoor
 const paints=[...(o.paints??[])]
 if(flat){
  if(o.blind!==false)paints.push({at:(x,y,a)=>x>l-(o.leanFront?.9:.3)&&y>r-.44&&y<r-.10&&a<w-.16,color:SEAM})
 }
 const cabTop=o.cabTop??cap,bothY=s.belt+.04
 const T=body(B,s,{box:true,g,ground,nose,boot:r,taper:flat?.02:.10,taperBack:0,corner:o.corner??(flat?.16:.11),tumble:o.tumble??0,round:o.round??.07,flare:o.flare??0,tuck:.03,crease:0,arch:o.arch??.07,lean:flat?o.leanFront??0:.07,leanTop:o.leanFront?r:undefined,leanBack:.02,bow:o.bow,screen2:o.screen2,narrow:o.narrow,wing:o.wing,sideZone:true,cladding:o.cladding,skirt:o.skirt,
  deck:flat?[[-l,s.belt],[l,s.belt]]:[[-l,s.belt],[s.screen,s.belt+.02],[s.screen+(l-s.screen)*.5,s.belt-.05],[l-.12,nose],[l,nose-.09]],
  cabin:o.cabin??(flat?[[-l-.1,r-.12],[-l+.12,r-.01],[-l+.3,r],[l-.45,r],[l-.17,r-.04],[l-.06,r-.24],[l+.02,s.belt]]:[[-l-.05,r-.10],[-l+.10,r-.01],[-l+.25,r],[s.peak-.35,r],[s.peak-.04,r-.05],[s.peak+.06,cap+.02],[s.screen,s.belt]]),ease:.03,
  screen:o.screen??{y0:s.belt+.05,y1:cabTop-.02,rim:.09},glassBack:o.glassBack??false,split,doors:[flat?l-.24:s.screen-.05,split,-1e9],tailZone:-l+.11,
  panes:({fx})=>[{zone:14,y0:s.belt+.05,y1:cabTop-.05,x0:()=>split+.09,x1:y=>fx(y)-(flat?.16:.13)},...load],paints,hide:o.hide,cut:o.cut,hollow:o.hollow})
 const {half,edge,fx}=T,low=ground+.12
 T.seam(split+.02,low,cabTop,[4]);if(!flat)T.seam(s.screen-.05,low,s.belt,[4]);if(o.crew)T.seam(split+1.0,low,cabTop,[4])
 T.handle(split+.18,s.belt-.13,4,SEAM);T.plate(o.plate??ground+.26);if(o.wipers!==false)T.wipers()
 // Tail lamps, one above another on the corners.
 {const y=o.tailY??s.belt-.40,a=turn(w-.21),b=Math.min(.80,a+.16),f=T.face,q=[[y,.05,WHITE,C.plain],[y+.065,.09,AMBER,C.signal],[y+.17,.24,RED,C.brake]];f(0,-1,[[y-.018,a-.012,b+.012],[y+.428,a-.012,b+.012]],SEAM,C.plain,{out:.001});for(const [y0,h,c,k] of q)f(0,-1,[[y0,a,b],[y0+h,a,b]],c,k,{out:.005});f(0,-1,[[ground+.02,-a-.06,a+.06],[ground+.16,-a-.06,a+.06]],BLACK,C.plain,{both:false,out:.002})}
 if(flat)nosework(B,T,s,{front:'square',shut:false,ducts:false,lip:false,lampRows:n=>[[.60,.47,.655],[.70,.455,.70],[.84,.50,.715]],grille:o.grille===undefined?false:o.grille,mouth:[ground+.10,ground+.26,.62,.56],...(o.nose3??{}),...(o.front?{front:o.front}:{}),brightwork:o.brightwork,slats:o.slats,barHigh:o.barHigh},s.belt)
 // Back doors, or a single tail.
 if(o.rearDoors!==false){const x=edge(r*.5,.1,-1);B.box(0,[x-.003,(r+ground)/2+.05,0],[.01,r-ground-.35,.014],SEAM);for(const e of sides){for(const y of [s.belt-.15,r-.45])B.box(0,[x-.01,y,e*(w-.13)],[.03,.09,.03],SEAM);B.box(0,[x-.012,s.belt+.02,e*.09],[.03,.05,.12],SEAM);if(o.rearGlass)B.box(0,[x-.006,(s.belt+cap)/2+.04,e*w*.44],[.014,cap-s.belt-.12,w*.66],'#2b3b48',C.metal)}}
 {const y=s.belt+(flat?.42:.20),h=flat?.38:.24,x=flat?l-.10:s.screen-.13;for(const e of sides){const z=half(x-.05,s.belt)+.02;B.box(at(4,e),[x+(flat?.06:0),y+h*.28,e*(z+.03)],[.045,.04,.12],SEAM);B.box(at(4,e),[x+(flat?.08:0),y,e*(z+.13)],[.09,h,.16],SEAM);B.box(at(4,e),[x+(flat?.08:0)-.049,y,e*(z+.13)],[.008,h-.04,.125],CHROME,C.metal)}}
 if(!flat){nosework(B,T,s,{front:'square',lampRows:n=>[[n-.26,.40,.60],[n-.17,.385,.67],[n-.03,.42,.71]],grille:[nose-.27,nose-.07,.42,.36],slats:3,ductH:.16,shut:false,...o},nose);const y=nose-.17;B.disc(9,edge(y,0,1)+.020,y,0,.058,.014,'x',CHROME,C.metal,.014)
  // Black bumpers, like most vans have.
  if(o.blackBumper!==false){T.face(9,1,[[ground+.03,-.70,.70],[ground+.20,-.74,.74],[ground+.235,-.73,.73]],BLACK,C.plain,{both:false,out:.0015,thick:.004})}}
 o.extra?.(B,T,s,{split,cap,g})
 if(o.seats!==false)cabin(B,s,T,{rows:1,cloth:o.cloth??'#3c4656'})
 wheels(B,s,{g:o.wheelGrid??.032,width:o.tyre??.235,style:o.wheel??'steel',rim:o.rim??.62,hub:CHROME,spoke:o.spoke??'#646e6f'})
 carry(B,old,o.keep);return B.blocks
}
const cross=(B,zone,p,size,t,color,out)=>{B.box(zone,p,[size,size*.32,t],color,C.paint);B.box(zone,p,[size*.32,size,t],color,C.paint)}
// Two rows of squares along the side, as on police cars and ambulances.
const checks=(B,T,x0,x1,y,n,h,A,Bc,zone)=>{for(const e of sides)for(let j=0;j<n;j++)for(let q=0;q<2;q++){const a=x0+(x1-x0)*j/n,b=x0+(x1-x0)*(j+1)/n,x=(a+b)/2,yy=y-q*h;if(T.wells.some(([c,r])=>Math.hypot(Math.max(a,Math.min(b,c))-c,yy-h/2-r)<r+T.arch+.015))continue;const P=[];for(let k=0;k<8;k++){const X=k&1?b:a,Y=yy+(k&2?h/2:-h/2);P.push([X,Y,e*(T.half(X,Y)+.003)+(k&4?.006:-.006)])}B.hex(at(zone(x),e),P,(j+q)&1?A:Bc,C.paint)}}
const beacon=(B,x,y,z,len,wide,zone=7)=>{B.box(zone,[x,y-.05,0],[len+.02,.05,2*z+wide],DARK);for(const e of sides)for(let k=0;k<2;k++)B.box(zone,[x,y+.025,e*(z+wide*(k?.25:-.25))],[len,.10,wide*.46],FLASH,k===(e>0?1:0)?C.blueA:C.blueB);B.box(zone,[x,y+.02,0],[len-.02,.085,2*z-wide],CHROME,C.metal)}

const rear=x=>b=>b.zone===1&&b.p[0]<x
const shapes=[
 (s,o)=>car(s,{spoiler:1,exhausts:[-1,1],pillarBack:.34,bow:.19,grille:[s.belt-.265,s.belt-.225,.36],slats:1,wheel:'five',ductH:.15,...o},o.old),
 (s,o)=>car(s,{waistline:1,wheel:'star',front:'swept',rearLamps:'blocks',brightwork:1,twin:1,upright:1,slats:3,grille:[s.belt-.345,s.belt-.205,.235,.20],badgeAt:s.belt-.165,nose:s.belt-.14,boot:s.belt+.035,pillarBack:.20,exhausts:[-1,1],...o},o.old),
 (s,o)=>car(s,{rails:1,rearLamps:'tall',wheel:'mesh',waistline:1,leanBack:.03,front:'square',brightwork:1,slats:5,slash:1,nose:s.belt-.11,grille:[s.belt-.32,s.belt-.155,.34,.31],badgeAt:s.belt-.237,cabin:[[-s.l-.02,s.belt],[s.tail,s.belt+.02],[s.back-.10,s.roof-.075],[s.back+.15,s.roof-.02],[-.4,s.roof],[s.peak-.15,s.roof-.025],[s.peak+.04,s.roof-.085],[s.screen,s.belt]],
  extra:(B,T,s)=>{const x=s.back+.62;T.post(x,x-.02,s.belt+.02,s.roof-.08,2,.07,SEAM,C.plain)},...o},o.old),
 (s,o)=>car(s,{rails:2,cladding:GREY,rearLamps:'tall',wheel:'six',ground:.27,nose:s.belt-.08,front:'slim',roofInk:BLACK,roofFrom:.9,ductY:.40,mouth:[.36,.50,.52,.48],badgeAt:s.belt-.135,plate:.60,arch:.065,tumble:.24,flare:.03,grille:[s.belt-.255,s.belt-.125,.40,.37],slats:4,brightwork:0,mirrorUp:.12,exhausts:[-1,1],...o},o.old),
 (s,o)=>car(s,{type:'pickup',cladding:GREY,boot:s.belt+.02,nose:s.belt-.07,ground:.36,arch:.075,tumble:.24,flare:.035,wheel:'six',front:'square',rearLamps:'blocks',grille:[s.belt-.42,s.belt-.125,.47,.43],slats:2,barHigh:.022,brightwork:1,taper:.10,mouth:[.44,.58,.42,.40],ducts:false,mirrorUp:.13,tyre:.25,bumper:STEEL,bumperY:.50,plate:.50,badgeAt:s.belt-.272,...o},o.old),
 (s,o)=>van(s,{rearGlass:1,cladding:GREY,extra:(B,T,s,{split})=>{T.strip(-s.l+.2,split-.1,1.02,.07,2,GREY,C.plain,.004,.03);for(const e of sides){B.box(at(2,e),[-.9,s.belt+.42,e*(T.half(-.9,1.6)+.002)],[2.0,.62,.012],'#c6c8c3',C.paint);}},keep:rear(split0(s)),...o},o.old),
 (s,o)=>van(s,{rearGlass:1,wheel:'steel',loadGlass:[0,1,2,3].map(k=>{const a=-s.l+.20,b=split0(s)-.12,p=(b-a)/4;return {zone:12,y0:s.belt+.10,y1:s.roof-.36,x0:()=>a+k*p+.05,x1:()=>a+(k+1)*p-.05}}),
  extra:(B,T,s,{split})=>{T.strip(-s.l+.15,s.screen-.1,s.belt-.02,.07,x=>x>split?4:2,'#f9a22c',C.paint)},keep:rear(split0(s)),...o},o.old),
 (s,o)=>car(s,{front:'round',upright:1,slats:6,brightwork:1,grille:[s.belt-.42,s.belt-.10,.24,.21],mouth:false,ducts:false,nose:s.belt-.05,boot:s.belt,rearLamps:'blocks',taper:.15,wheel:'steel',rim:.6,hub:CHROME,spoke:'#9aa5ad',cloth:'#2a2f38',lampY:s.belt-.26,lampZ:.66,lampR:.10,signalZ:.66,signalY:s.belt-.43,bumper:GREY,bumperY:.42,badge:false,waistline:1,tumble:.25,crown:.035,
  back:0,extra:(B,T,s)=>{const x=.44,y=s.roof+.10;B.box(7,[x,y-.075,0],[.30,.05,.66],DARK);B.box(7,[x,y+.015,0],[.21,.15,.62],'#f9ad23',C.signal);B.text(7,'TAXI',x+.112,y+.015,0,.026,SEAM,0,C.plain)},...o},o.old),
 (s,o)=>bus(s,{decks:2,route:'38 DOCKS',name:'LONDON BUS',band:'#183557',...o},o.old),
 (s,o)=>bus(s,{decks:1,route:'51 CENTRAL',name:'LONDON BUS',band:'#efe5cf',nameInk:'#176060',pods:1,...o},o.old),
 (s,o)=>bus(s,{decks:1,route:'COAST LINK',name:'COAST LINK',band:'#214472',nameInk:'#fff3c3',coach:1,...o},o.old),
 (s,o)=>car(s,{wheel:'star',rearLamps:'blocks',brightwork:1,spoiler:0,twin:1,slats:3,grille:[s.belt-.345,s.belt-.205,.235,.20],badgeAt:s.belt-.165,nose:s.belt-.14,paints:[{at:(x,y,a,z,v,zone)=>zone===8&&x>s.screen+.30&&x<s.l-.42&&a<.46,color:BLUE,coat:C.paint}],extra:(B,T,s)=>{
   checks(B,T,-s.l+.44,s.l-.52,s.belt-.15,13,.12,BLUE,'#daed31',x=>x>s.screen-.09?9:x>T.split?4:x<-s.rear-.45?2:2)
   beacon(B,0,s.roof+.11,.46,.25,.50);for(const e of sides){B.box(at(4,e),[.10,.52,e*(T.half(.1,.52)+.004)],[.86,.16,.012],WHITE,C.paint);B.text(at(4,e),'POLICE',.10,.52,e*(T.half(.1,.52)+.013),.024,BLUE,e)}
   for(let k=-3;k<=3;k++)B.box(0,[T.edge(s.belt-.40,.2,-1)-.006,s.belt-.40,k*.15],[.012,.10,.148],k&1?RED:'#d2ed32',C.signal)},...o},o.old),
 (s,o)=>van(s,{rearGlass:1,cladding:0,narrow:[1.46,.07],cabin:boxCab(s,1.42),cap:2.08,keep:rear(split0(s)),extra:(B,T,s,{split})=>{checks(B,T,-s.l+.14,s.screen-.10,s.belt-.18,13,.17,'#12774f','#e6f325',x=>x>split?4:2)
   beacon(B,1.18,s.roof+.12,.62,.28,.60);for(const e of sides){B.box(7,[-s.l+.25,s.roof+.06,e*.78],[.24,.13,.26],FLASH,e>0?C.blueA:C.blueB);const z=T.half(-1,2)+.003;B.text(at(2,e),'AMBULANCE',-1.0,2.30,e*(z+.004),.072,'#12774f',e);cross(B,at(2,e),[-.95,1.72,e*z],.56,.012,'#12774f');B.box(at(4,e),[1.6,1.0,e*(T.half(1.6,1)+.004)],[.001,.001,.001],WHITE)}
   for(const e of sides)for(let k=0;k<7;k++)B.box(0,[-s.l-.004,.62+.095*k,e*(.13+.11*k)],[.014,.095,.20],k&1?RED:'#e5ed23',C.signal)},...o},o.old),
 (s,o)=>fire(s,o,o.old),
 (s,o)=>car(s,{twoDoor:1,front:'round',bezel:PAINT,lampR:.088,lampZ:.70,lampY:s.belt-.185,signalY:.40,signalZ:.70,rearLamps:'slim',nose:s.belt-.10,boot:s.belt+.05,taper:.24,pow:5,bow:.24,wing:[.05,.06],tumble:.55,round:.14,ease:.12,ground:.14,flare:.035,arch:.045,wheel:'five',tyre:.245,rim:.74,grille:false,badgeAt:s.belt-.16,mouth:[.22,.34,.42,.46],ductY:.24,ductH:.11,fogs:false,cloth:'#b74028',exhausts:[-1,1],handle:.10,plate:.42,frontPlate:false,crown:.03,
  glassBack:{y0:s.belt+.12,y1:s.roof-.10,rim:.16},cabin:[[-s.l+.16,s.belt+.02],[-1.45,s.belt+.13],[-.95,s.roof-.17],[-.45,s.roof-.045],[-.10,s.roof],[s.peak-.1,s.roof-.03],[s.peak+.05,s.roof-.085],[s.screen,s.belt]],pillarInk:false,
  extra:(B,T,s)=>{for(const e of sides)T.strip(-.75,.95,.20,.05,4,SEAM,C.plain,.012,.03);B.loft(0,[[-s.l+.05,T.height(-s.l+.16,.3)+.045,0,.018,1.30],[-s.l+.16,T.height(-s.l+.2,.3)+.030,0,.05,1.36],[-s.l+.34,T.height(-s.l+.34,.3)+.004,0,.03,1.30]]);for(let k=-2;k<=2;k++)B.box(0,[-s.l+.09,.21,k*.2],[.14,.08,.018],SEAM)},...o},o.old),
 (s,o)=>car(s,{twoDoor:1,front:'slim',rearLamps:'slim',nose:s.belt-.19,boot:s.belt+.09,hood:.30,taper:.22,tumble:.62,round:.13,ground:.12,flare:.045,arch:.04,wheel:'star',tyre:.275,rim:.76,grille:false,badgeAt:s.belt-.215,mouth:[.18,.29,.36,.30],ductY:.19,ductH:.17,fogs:false,bow:.19,bowBack:.5,wing:[.13,.07],cloth:'#1c2026',exhausts:[-.25,.25],handle:.09,plate:.42,frontPlate:false,crown:.03,split:-.52,
  cabin:[[s.tail-.35,s.belt+.03],[s.back-.10,s.roof-.13],[s.back+.35,s.roof-.02],[-.05,s.roof],[s.peak-.05,s.roof-.035],[s.peak+.06,s.roof-.09],[s.screen,s.belt]],pillarInk:false,
  paints:[{at:(x,y,a,z,v)=>x>-1.02&&x<-.60&&y>.36+(x+1.02)*.25&&y<.70&&a>v-.06,color:SEAM},{at:(x,y,a)=>x<-s.l+.2&&y>.40&&y<.56,color:SEAM}],
  extra:(B,T,s)=>{for(const e of sides){T.strip(-.95,1.1,.17,.05,4,SEAM,C.plain,.015,.04);B.box(0,[-s.l+.30,s.belt+.17,e*.72],[.16,.18,.045],SEAM);B.box(0,[-s.l+.24,s.belt+.27,e*.93],[.36,.13,.02],SEAM)}B.box(0,[-s.l+.24,s.belt+.27,0],[.30,.03,1.86],SEAM);for(let k=0;k<5;k++)B.box(0,[-1.05-.13*k,T.cabin(-1.05-.13*k)+.004,0],[.05,.02,.8],SEAM);for(let k=-3;k<=3;k++)B.box(0,[-s.l+.02,.20,k*.2],[.22,.10,.018],SEAM);B.box(9,[T.edge(.20,.5,1)-.04,.145,0],[.13,.05,1.6],SEAM)},...o},o.old),
 (s,o)=>car(s,{front:'round',upright:1,slats:5,brightwork:1,grille:[s.belt-.40,s.belt-.13,.20,.17],ducts:false,diffuser:false,lip:false,sculpt:0,nose:s.belt-.06,boot:s.belt-.03,rearLamps:'round',taper:.20,pow:4,wheel:'wire',tyre:.17,rim:.70,hub:CHROME,spoke:'#e3e7ea',bumper:'chrome',bumperY:.40,bumperH:.075,roofInk:'#e7dfcd',roofFrom:.14,waistline:1,rub:CHROME,rubY:.60,lampY:s.belt-.24,lampZ:.60,lampR:.115,signalZ:.60,signalY:s.belt-.43,fogs:false,mouth:false,cloth:'#8a4a35',tumble:.38,crown:.05,round:.14,ease:.12,mirrorInk:CHROME,badgeAt:s.belt-.09,plate:.52,frontPlate:false,skirt:.03,...o},o.old),
 (s,o)=>car(s,{type:'open',front:'round',rearLamps:'round',brightwork:1,nose:s.belt-.10,boot:s.belt-.02,twoDoor:1,grille:[s.belt-.35,s.belt-.20,.36,.33],slats:3,upright:1,ducts:false,diffuser:false,lip:false,sculpt:0,taper:.22,pow:5,wheel:'wire',cloth:'#c9a27a',lampY:s.belt-.23,lampR:.095,lampZ:.61,fogs:false,mouth:false,bumper:'chrome',bumperY:.38,bumperH:.07,frontPlate:false,plate:.50,signalY:s.belt-.38,signalZ:.61,...o},o.old),
 (s,o)=>car(s,{cladding:GREY,front:'round',rearLamps:'round',nose:s.belt-.03,boot:s.belt,ground:.38,arch:.085,tumble:.10,round:.05,taper:.05,pow:9,flare:.05,wheel:'steel',spoke:'#d8d6c8',hub:SEAM,rim:.60,tyre:.26,roofInk:'#e7dfcd',roofFrom:.16,grille:[s.belt-.40,s.belt-.12,.36],slats:5,bow:.03,sculpt:0,ducts:false,mouth:false,diffuser:false,lip:false,lid:false,lampY:s.belt-.25,lampZ:.66,lampR:.10,bumper:SEAM,bumperY:.55,badge:false,ease:.03,lean:.02,leanBack:.02,signalZ:.86,signalY:s.belt-.20,plate:.72,
  cabin:[[-s.l,s.belt],[s.tail,s.belt+.02],[s.back-.05,s.roof-.05],[s.back+.08,s.roof-.01],[0,s.roof],[s.peak-.12,s.roof-.01],[s.peak+.03,s.roof-.07],[s.screen,s.belt]],
  extra:(B,T,s)=>{B.disc(0,-s.l-.10,1.10,0,.42,.20,'x',TYRE,C.plain,.035);B.disc(0,-s.l-.205,1.10,0,.25,.02,'x','#d8d6c8',C.metal,.03);B.disc(0,-s.l-.22,1.10,0,.09,.02,'x',SEAM,C.plain,.03)
   for(const e of sides)B.box(7,[-.45,s.roof+.085,e*.68],[1.9,.03,.035],SEAM);for(let k=0;k<7;k++)B.box(7,[-1.35+k*.3,s.roof+.075,0],[.035,.03,1.39],SEAM);for(const e of sides)for(const x of [-1.2,-.45,.3])B.box(7,[x,s.roof+.035,e*.66],[.05,.07,.05],SEAM)
   const z=T.half(1,1.1)+.03;B.tube(9,[s.screen+.02,s.belt-.15,z],[s.screen-.02,s.belt+.02,z],.07,SEAM,C.plain);B.tube(7,[s.screen-.02,s.belt+.02,z],[s.peak-.02,s.roof+.03,z-.10],.065,SEAM,C.plain);B.box(7,[s.peak+.02,s.roof+.08,z-.10],[.12,.10,.08],SEAM)},...o},o.old),
 (s,o)=>lorry(s,o,o.old),
 (s,o)=>tractor(s,o,o.old),
 (s,o)=>caravan(s,o,o.old),
 (s,o)=>van(s,{keep:rear(split0(s)),rearDoors:false,glassBack:{y0:1.55,y1:2.2,rim:.25},loadGlass:[{zone:12,y0:1.5,y1:2.15,x0:()=>-3.1,x1:()=>-2.15},{zone:12,side:1,y0:1.5,y1:2.15,x0:()=>-1.6,x1:()=>-.2},{zone:12,side:-1,y0:1.5,y1:2.15,x0:()=>.0,x1:()=>.8}],
  extra:(B,T,s,{split})=>{T.strip(-s.l+.12,split,1.10,.16,2,'#236578',C.paint);T.strip(-s.l+.12,split,.95,.055,2,'#cf9b56',C.paint);const z=T.half(-.8,1.4);B.box(2,[-.75,1.32,-z-.004],[.72,1.86,.014],SEAM);B.box(2,[-.75,1.32,-z-.012],[.68,1.82,.016],PAINT);B.box(2,[-.75,1.86,-z-.024],[.44,.46,.012],'#374962',C.metal);B.box(2,[-.47,1.20,-z-.03],[.05,.12,.03],SEAM)
   B.box(7,[-1.2,s.roof+.05,0],[.8,.10,.7],WHITE);B.box(7,[.6,s.roof+.04,0],[.5,.08,.5],GREY);B.box(2,[-1.7,s.roof-.10,z+.05],[3.0,.11,.10],WHITE)},
  cabin:[[-s.l-.05,s.roof-.12],[-s.l+.10,s.roof-.02],[-s.l+.25,s.roof],[2.4,s.roof],[2.95,s.roof-.14],[3.20,s.roof-.42],[3.22,2.18],[s.peak+.32,2.12],[s.screen,s.belt]],cap:2.12,cabTop:2.10,screen:{y0:s.belt+.05,y1:2.06,rim:.09},...o},o.old),
 (s,o)=>van(s,{keep:b=>b.zone===1&&b.p[0]<split0(s)-.2,rearGlass:0,loadGlass:[{zone:12,side:-1,y0:1.36,y1:1.98,x0:()=>-2.05,x1:()=>.25}],paints:[{at:(x,y,a,z,v)=>y>.72&&y<.98&&a>v-.08&&x<s.screen,color:'#29b7b8',coat:C.paint}],
  extra:(B,T,s,{split})=>{const z=T.half(-.9,1.5);for(let j=0;j<18;j++){for(let q=0;q<3;q++)B.box(2,[-2.12+j*.143,2.10-q*.035,-z-.05-q*.07],[.142,.03,.09],j&1?WHITE:'#e43468',C.paint)}
   B.box(2,[-.9,1.33,-z-.10],[2.4,.04,.24],WHITE,C.paint);for(const e of sides){B.text(at(2,e),'ICE CREAM',-.95,e>0?2.16:2.26,e*(T.half(-.9,2.2)+.012),.052,'#c12654',e)}
   for(const j of [-1,1]){const x=-.95+j*.80;for(let r=0;r<7;r++)B.box(3,[x,1.22+.052*r,z+.012],[.035+.042*r,.053,.03],r&1?'#c98b43':'#db9f55');B.disc(3,x,1.68,z+.02,.17,.05,'z',j>0?'#e35b88':'#2eab9c',C.paint,.034);B.disc(3,x,1.84,z+.02,.12,.05,'z',WHITE,C.paint,.034);B.box(3,[x+.03,1.95,z+.02],[.05,.09,.05],RED,C.paint)}
   B.text(3,'99',-.95,1.55,z+.012,.085,'#c12654',1);const c=-.75,y=s.roof;const cone=(y0,y1,a,b,q)=>{for(let k=0;k<3;k++){const at=(y,r)=>[0,1,2,3].map(j=>{const n=Math.PI*(k/3+(j===1||j===2?1/3:0)),s=j>1?-1:1;return [c+Math.cos(n)*r*s,y0+(y1-y0)*y,Math.sin(n)*r*s]}),lo=at(0,a),hi=at(1,b),P=[],N=[];for(const [y,j] of [[0,3],[0,0],[1,3],[1,0],[0,2],[0,1],[1,2],[1,1]].map(v=>v)){const p=(y?hi:lo)[j];P.push(p);const d=Math.hypot(p[0]-c,p[2])||1;N.push([(p[0]-c)/d,0,p[2]/d])}B.hex(7,P,q,C.paint,N)}};
   for(let r=0;r<5;r++)cone(y+.12*r,y+.12*(r+1)+.002,.04+.052*r,.04+.052*(r+1),r&1?'#c98b43':'#db9f55');for(const [a,b,r0,r1,q] of [[.60,.72,.30,.25,WHITE],[.72,.82,.25,.19,'#fbe6ea'],[.82,.92,.19,.12,WHITE],[.92,1.0,.12,.05,'#fbe6ea'],[1.0,1.07,.055,.04,RED]])cone(y+a,y+b,r0,r1,q);B.box(7,[c+.17,y+.90,.13],[.05,.34,.05],'#7a4a2a')},...o},o.old),
 (s,o)=>van(s,{rearGlass:0,narrow:[1.36,.06],cabin:boxCab(s,1.32),cap:2.04,keep:rear(split0(s)),extra:(B,T,s,{split})=>{for(const e of sides){const z=T.half(-1,1.9);B.box(at(2,e),[-1.05,1.86,e*(z+.002)],[3.4,.86,.014],'#243143',C.paint);B.box(at(2,e),[-1.05,1.47,e*(z+.008)],[3.4,.05,.012],AMBER);B.text(at(2,e),'POST RUN',-.8,1.93,e*(z+.013),.078,'#fff3c3',e);const x=-1.05-e*1.25;for(let k=0;k<3;k++)B.box(at(2,e),[-2.2+e*.0,1.75+.11*k,e*(z+.013)],[.34-.07*k,.035,.012],AMBER)}T.strip(-s.l+.2,split-.05,.74,.07,2,GREY,C.plain,.004,.03)},...o},o.old),
 (s,o)=>cycle(s,'motorbike',o,o.old),(s,o)=>cycle(s,'scooter',o,o.old),(s,o)=>cycle(s,'bicycle',o,o.old)
]
function split0(s){return s.seat-.616}
// The outline of a tall box with a lower cab in front, and a fairing between.
const boxCab=(s,x,cap=2.08)=>[[-s.l-.05,s.roof-.08],[-s.l+.08,s.roof-.01],[-s.l+.18,s.roof],[x-.12,s.roof],[x+.06,s.roof-.08],[x+.42,cap+.12],[s.peak-.05,cap+.03],[s.peak+.08,cap-.03],[s.screen,s.belt]]

function bus(s,o,old){
 const l=s.l,w=s.w,r=s.roof,b=s.belt,two=o.decks===2,sill=b+(o.coach?.21:.03),cap=two?2.13:r-.45,n=9,x0=-l+.16,x1=s.seat-.70,p=(x1-x0)/n,load=[],doorX=[3.655,4.80]
 const side=(zone,y0,y1,a,b2,k,e)=>load.push({zone,y0,y1,side:e,x0:()=>a+.045,x1:()=>b2-.045})
 for(let k=0;k<n;k++)for(const e of sides){const a=x0+k*p,c=x0+(k+1)*p;side(k>=5?14:12,sill+.02,cap-.08,a,c,k,e)}
 if(two){const m=10,q=(l-.22-x0)/m;for(let k=0;k<m;k++)for(const e of sides)side(16,2.70,r-.42,x0+k*q,x0+(k+1)*q,k,e)}
 const bandY=two?2.40:b-.19
 return van(s,{flat:true,g:o.g??.05,ground:.28,bow:.09,screen2:two?{y0:2.72,y1:r-.44,rim:.11}:null,...(o.coach?{leanFront:.42}:{}),wheel:'bus',tyre:.27,rim:.60,wheelGrid:.036,corner:.14,round:two?.10:.12,seats:false,rearDoors:false,cap,cabTop:cap,blind:true,plate:.44,
  glassBack:two?{y0:2.75,y1:r-.42,rim:.16}:{y0:sill+.05,y1:cap-.08,rim:.16},screen:{y0:b+.06,y1:cap+(two?.02:-.02),rim:.10},loadGlass:load,cladding:DARK,
  paints:[{at:(x,y,a,z,v)=>y>sill-.02&&y<cap-.02&&a>v-.12&&x<l-.25&&x>-l+.1,color:SEAM},{at:(x,y,a,z,v)=>two&&y>2.66&&y<r-.36&&a>v-.12&&x<l-.2&&x>-l+.1,color:SEAM}],
  keep:z=>z.zone===1,
  extra:(B,T,s)=>{const X=T.edge(r-.27,.1,1)+.008;B.text(7,o.route,X,r-.27,0,two?.047:.043,AMBER)
   for(const e of sides){const z=T.half(0,bandY),Z=two?7:at(2,e);B.box(Z,[-.58,bandY,e*(z+.004)],[two?5.6:7.4,two?.44:.27,.014],o.band,C.paint);if(two)for(const y of [bandY+.235,bandY-.235])B.box(Z,[-.58,y,e*(z+.005)],[5.6,.03,.014],'#fff3c3');B.text(Z,o.name,-.58,bandY,e*(z+.014),two?.062:.04,o.nameInk??'#fff3c3',e)}
   // Folding doors, on the kerb side.
   const z=T.half(4.2,1.2);for(let k=0;k<2;k++){const x=two?3.94+.571*k:s.seat-.30+.58*k;B.box(4,[x,1.20,-z-.004],[.565,1.86,.03],SEAM);B.box(4,[x,1.28,-z-.022],[.44,1.50,.012],'#335664',C.metal);B.box(4,[x+(k?-.22:.22),1.15,-z-.034],[.022,.8,.02],AMBER,C.signal)}
   T.strip(-l+.25,s.seat-.9,.42,.05,2,CHROME,C.metal,.004,.02)
   const y=s.belt+.2;B.box(0,[T.edge(.8,.1,-1)-.004,.78,0],[.016,.42,1.3],GREY);for(let k=0;k<6;k++)B.box(0,[T.edge(.8,.1,-1)-.014,.62+k*.065,0],[.012,.02,1.2],SEAM)
   if(two)T.face(9,1,[[.62,-.33,.33],[.82,-.33,.33]],SEAM,C.plain,{both:false}),B.disc(9,T.edge(.72,0,1)+.02,.72,0,.10,.014,'x',CHROME,C.metal,.03)
   if(o.pods||o.coach){B.box(7,[-1.93,r+.07,0],[2.9,.15,1.32],'#d1d5d6',C.paint);B.box(7,[-1.93,r+.07,0],[2.7,.17,1.14],'#d1d5d6',C.paint);for(let j=0;j<9;j++)B.box(7,[-3.05+j*.28,r+.16,0],[.12,.02,1.0],STEEL,C.metal)}
   if(o.coach)for(const e of sides)for(let j=0;j<4;j++){const x=j*1.42-2.35;if(T.wells.some(([c,q])=>Math.abs(x-c)<q+.7))continue;B.box(at(2,e),[x,.80,e*(T.half(x,.8)+.004)],[1.36,.60,.014],'#eae0c3',C.paint);B.box(at(2,e),[x,1.02,e*(T.half(x,.8)+.016)],[.16,.04,.02],SEAM)}
   const yy=s.belt;for(const e of sides){B.box(4,[l-.35,yy-.0,0],[.001,.001,.001],SEAM)}},...o},old)
}

function fire(s,o,old){const l=s.l,w=s.w,r=s.roof
 return van(s,{flat:true,crew:true,g:.04,ground:.30,cap:2.44,cabTop:2.44,blind:false,corner:.14,wheel:'bus',tyre:.29,rim:.60,wheelGrid:.036,rearDoors:false,seats:false,keep:z=>z.zone===1,cladding:DARK,plate:.52,cloth:'#2f3b52',
  grille:[.96,1.26,.66,.62],slats:4,brightwork:1,nose3:{lampRows:n=>[[.68,.47,.655],[.76,.455,.70],[.90,.50,.715]],mouth:false},
  loadGlass:[],panes:0,
  extra:(B,T,s,{split})=>{const x0=-l+.18,len=split-x0-.10
   for(const e of sides){for(let j=0;j<3;j++){const W=len/3,x=x0+(j+.5)*W,z=T.half(x,1.9);const over=T.wells.some(([c,q])=>Math.abs(x-c)<q+W/2+.05),y0=over?1.16:.78,y1=2.66;B.box(at(2,e),[x,(y0+y1)/2,e*(z+.002)],[W-.05,y1-y0,.02],STEEL,C.metal);const n=Math.round((y1-y0-.1)/.095);for(let k=0;k<n;k++)B.box(at(2,e),[x,y0+.06+.095*(k+.5),e*(z+.018)],[W-.11,.082,.018],CHROME,C.metal);B.box(at(2,e),[x,y0+.10,e*(z+.036)],[.42,.045,.03],SEAM)}
    const x=split+1.55;B.box(at(4,e),[2.2,1.02,e*(T.half(2.2,1.02)+.004)],[2.0,.30,.014],'#e6f325',C.paint);for(let k=0;k<9;k++)B.box(at(4,e),[1.31+.222*k,1.02,e*(T.half(2.2,1.02)+.013)],[.10,.30,.01],'#d43329',C.paint);B.text(at(4,e),'FIRE',2.75,1.34,e*(T.half(2.7,1.34)+.008),.036,WHITE,e)
    for(const [y,h,zz] of [[r+.13,.07,.24],[r+.13,.07,.68]])B.box(7,[-.45,y,e*(zz-.0)],[6.2,h,.05],CHROME,C.metal);B.box(7,[-l+.25,r+.06,e*.86],[.24,.14,.24],FLASH,e>0?C.blueA:C.blueB)}
   for(const e of sides)for(let k=0;k<17;k++)B.box(7,[-3.35+k*.365,r+.13,e*.46],[.045,.045,.42],CHROME,C.metal)
   beacon(B,s.peak-.40,r+.12,.66,.30,.62);B.text(7,'FIRE',T.edge(2.62,.1,1)+.01,2.66,0,.072,WHITE)
   T.face(9,1,[[.38,-.74,.74],[.60,-.76,.76]],WHITE,C.paint,{both:false,out:.045,thick:.07});for(const e of sides)B.disc(9,T.edge(.52,.62,1)+.075,.50,e*.62,.06,.05,'x',FLASH,e>0?C.blueA:C.blueB,.025)
   for(const e of sides)for(let k=0;k<8;k++)B.box(0,[-l-.006,.72+.16*k,e*(.16+.115*k)],[.014,.16,.24],k&1?RED:'#e5ed23',C.signal);B.box(0,[-l-.01,1.5,0],[.02,1.2,.9],STEEL,C.metal)},...o},old)}

function lorry(s,o,old){const B=bench(),l=s.l,w=s.w,g=o.g??.04,cx=2.72,cab={...s},bx=2.50,r=s.roof
 const paints=[]
 const split=cx+.10
 const T=body(B,{...s,rear:NaN},{box:true,g,ground:.34,nose:s.belt,taper:.03,taperBack:0,corner:.18,tumble:.03,round:.08,flare:0,tuck:.02,crease:0,arch:.09,lean:0,sideZone:true,split,doors:[l-.26,split,-1e9],tailZone:cx-1,cladding:DARK,
  hollow:x=>x<cx,deck:[[cx,s.belt],[l,s.belt]],cabin:[[cx-.05,2.70],[cx+.2,2.86],[l-.70,2.86],[l-.32,2.66],[l-.10,2.52],[l+.02,s.belt]],ease:.03,screen:{y0:s.belt+.05,y1:2.42,rim:.10},glassBack:false,
  panes:({fx})=>[{zone:14,y0:s.belt+.05,y1:2.36,x0:()=>cx+.62,x1:y=>fx(y)-.18}],paints})
 T.seam(cx+.50,.62,2.44,[4]);T.handle(cx+.68,s.belt-.14,4,SEAM);T.plate(.50,{back:false});T.wipers()
 nosework(B,T,s,{front:'square',shut:false,ducts:false,lip:false,lampRows:n=>[[.66,.46,.655],[.78,.445,.71],[.96,.50,.725]],grille:[1.04,1.48,.84,.76],slats:5,barHigh:.013,brightwork:1,mouth:[.40,.60,.74,.70]},s.belt);B.disc(9,T.edge(1.60,0,1)+.012,1.60,0,.07,.018,'x',CHROME,C.metal,.02)
 for(const e of sides){const z=T.half(l-.5,1.2);B.box(at(4,e),[l-.04,2.10,e*(z+.05)],[.06,.04,.16],SEAM);B.box(at(4,e),[l-.02,1.86,e*(z+.14)],[.10,.56,.18],SEAM);B.box(at(4,e),[l-.074,1.86,e*(z+.14)],[.008,.50,.14],CHROME,C.metal)
  for(let j=0;j<3;j++)B.box(at(4,e),[cx+.95,.46+.20*j,e*(w-.03)],[.55,.04,.12],CHROME,C.metal);B.box(7,[l-.62,2.96,e*.62],[.16,.12,.16],AMBER,C.signal);for(let k=0;k<2;k++)B.disc(7,l-.40,2.86,e*(.18+.24*k),.06,.06,'x',LAMP,C.head,.025)}
 // Air deflector over the cab.
 B.loft(7,[[cx+.04,3.24,0,.84,2*w-.24],[cx+.22,3.23,0,.80,2*w-.28],[cx+.52,3.12,0,.60,2*w-.42],[cx+.86,2.93,0,.24,2*w-.62],[cx+1.0,2.86,0,.06,2*w-.76]],PAINT,C.paint,{round:0})
 // The box: one sheet a side, ribbed, with frame rails under it.
 const x0=-l+.02,len=bx-x0,cxm=(bx+x0)/2,y0=1.12,pale='#e2e7e8'
 for(const e of sides){const Z=at(2,e);B.box(Z,[cxm,(y0+r)/2,e*(w-.035)],[len,r-y0,.05],pale,C.paint);for(let j=0;j<27;j++)B.box(Z,[x0+.08+j*(len-.16)/26,(y0+r)/2,e*(w-.006)],[.032,r-y0-.16,.016],'#cfd5d8',C.metal);B.box(Z,[cxm,1.98,e*(w+.004)],[len-.5,1.10,.016],'#204677',C.paint);B.box(Z,[cxm,1.50,e*(w+.012)],[len-.5,.06,.014],AMBER);B.text(Z,'NORTH HAUL',cxm,2.04,e*(w+.016),.125,'#fff3c3',e)
  for(const y of [y0+.03,r-.03])B.box(Z,[cxm,y,e*(w-.01)],[len,.07,.05],CHROME,C.metal);for(let j=0;j<7;j++)B.box(Z,[x0+.35+j*.98,y0-.02,e*(w-.01)],[.10,.035,.02],AMBER,C.signal)
  B.box(6,[-.55,.98,e*.44],[2*3.4+.6,.18,.10],GREY);for(let k=0;k<2;k++)B.box(Z,[.15,.58+.22*k,e*(w-.06)],[2.9,.07,.04],CHROME,C.metal);for(const x of [-1.2,.15,1.5])B.box(Z,[x,.80,e*(w-.08)],[.05,.55,.04],GREY)
  B.box(Z,[1.75,.72,e*(w-.30)],[.75,.45,.38],CHROME,C.metal);for(const x of [-s.rear-.62,-s.rear+.62])B.box(Z,[x,.72,e*(w-.17)],[.03,.62,.32],SEAM)
  B.box(0,[x0-.03,(y0+r)/2,e*(w/2-.012)],[.05,r-y0-.06,w-.05],pale,C.paint);for(const q of [.18,w-.22])B.box(0,[x0-.065,(y0+r)/2,e*q],[.025,r-y0-.10,.03],CHROME,C.metal);for(const y of [1.5,2.4,3.3])B.box(0,[x0-.06,y,e*(w-.05)],[.05,.10,.09],STEEL,C.metal)
  B.box(0,[x0-.02,.86,e*(w-.26)],[.06,.15,.36],SEAM);B.box(0,[x0-.055,.86,e*(w-.17)],[.03,.10,.14],RED,C.brake);B.box(0,[x0-.055,.86,e*(w-.33)],[.03,.10,.10],AMBER,C.signal)}
 B.box(7,[cxm,r-.03,0],[len,.06,2*w-.08],pale,C.paint);B.box(1,[cxm,y0+.02,0],[len,.06,2*w-.12],'#a27954');B.box(9,[bx-.03,(y0+r)/2,0],[.05,r-y0,2*w-.10],pale,C.paint)
 B.box(0,[x0-.02,.60,0],[.09,.12,2*w-.3],STEEL,C.metal);B.box(0,[x0-.075,.76,0],[.014,.11,.5],'#f4b525');for(let k=0;k<7;k++)if(k!==4)B.box(0,[x0-.086,.76,(k-3)*.062],[.006,.062,.034],SEAM)
 cabin(B,s,T,{rows:1,cloth:'#3c4656'})
 wheels(B,s,{g:.036,width:.30,style:'bus',rim:.60,spoke:'#8b949a'});for(const e of sides)B.wheel(at(22,e),-s.rear,e*(s.track-.38),s.radius,.26,{g:.05,style:'steel',rim:.55})
 carry(B,old,b=>b.zone===1&&b.p[0]<cx-.2);return B.blocks}

function caravan(s,o,old){const B=bench(),l=s.l,w=s.w,r=s.roof,L=2.60,x=.30,g=o.g??.035
 const base={...s,l:L,front:s.front,rear:s.rear}
 const T=body(B,base,{box:true,g,ground:.40,nose:s.belt,taper:.04,taperBack:.04,corner:.22,tumble:.03,round:.16,flare:0,tuck:.03,crease:0,arch:.06,lean:0,sideZone:true,split:.9,doors:[L-.24,.9,-1e9],tailZone:-L+.14,skirt:.04,
  deck:[[-L,s.belt],[L,s.belt]],cabin:[[-L-.05,r-.42],[-L+.25,r-.08],[-L+.7,r],[1.2,r],[1.9,r-.12],[2.32,r-.55],[2.5,1.55],[2.62,s.belt]],ease:.08,screen:{y0:1.42,y1:2.02,rim:.24},glassBack:{y0:1.42,y1:2.0,rim:.28},
  panes:()=>[{zone:12,y0:1.42,y1:2.0,x0:()=>-2.1,x1:()=>-1.05},{zone:12,side:1,y0:1.42,y1:2.0,x0:()=>-.45,x1:()=>.45},{zone:14,y0:1.42,y1:2.0,x0:()=>1.05,x1:()=>1.85}],
  paints:[{at:(x,y,a,z,v)=>a>v-.10&&y>1.00&&y<1.14&&x<2.3,color:'#137579',coat:C.paint},{at:(x,y,a,z,v)=>a>v-.10&&y>.90&&y<.95&&x<2.3,color:'#d3953c',coat:C.paint},{at:(x,y,a)=>x<-L+.14&&y>.62&&y<.78&&a>w-.32,color:RED,coat:C.brake},{at:(x,y,a)=>x<-L+.14&&y>.52&&y<.62&&a>w-.32,color:AMBER,coat:C.signal}]})
 const z=T.half(-.3,1.3);B.box(4,[-.35,1.36,-z-.006],[.76,1.82,.016],SEAM);B.box(4,[-.35,1.36,-z-.015],[.72,1.78,.018],PAINT);B.box(4,[-.35,1.80,-z-.028],[.46,.42,.012],'#374962',C.metal);B.box(4,[-.62,1.22,-z-.034],[.05,.12,.03],SEAM);B.box(6,[-.35,.34,-w+.02],[.6,.05,.30],STEEL,C.metal)
 for(const p of [[-1.575,1.71,1.05],[1.45,1.71,.80]])for(const e of sides)for(const y of [1.42,2.0])B.box(at(p[0]>0?4:2,e),[p[0],y,e*(T.half(p[0],y)+.008)],[p[2]+.03,.03,.03],CHROME,C.metal)
 B.box(7,[-.27,r+.03,0],[.86,.09,.68],'#d9dcdc',C.paint);B.box(7,[-.27,r+.085,0],[.74,.03,.56],'#548298',C.metal);B.box(7,[.95,r+.05,.3],[.16,.10,.16],WHITE)
 T.plate(.56,{fore:false})
 for(const e of sides)B.tube(6,[L-.25,.40,e*.55],[l+.0,.40,e*.05],.07,CHROME,C.metal);B.box(6,[l+.02,.42,0],[.22,.12,.13],STEEL,C.metal);B.box(9,[L+.12,.66,0],[.34,.36,.60],'#c8cfd2',C.paint);B.tube(6,[l-.18,.10,.14],[l-.18,.60,.14],.05,STEEL,C.metal);B.disc(6,l-.18,.11,.14,.10,.06,'z',SEAM,C.plain,.03)
 wheels(B,s,{g:.03,width:.19,style:'steel',rim:.62,spoke:'#d6d9dc'})
 // Its old furniture and floor stop at the new back wall.
 carry(B,old.map(b=>{const x0=Math.max(-L+.14,b.p[0]-b.s[0]/2),x1=b.p[0]+b.s[0]/2;return x1-x0<.03?null:{...b,p:[(x0+x1)/2,b.p[1],b.p[2]],s:[x1-x0,b.s[1],b.s[2]]}}).filter(Boolean),b=>b.zone===1);return B.blocks}

function tractor(s,o,old){const B=bench(),w=s.w,b=s.belt,r=s.roof,back=s.radiusBack,g=.03
 // Bonnet and grille.
 const T=body(B,{...s,l:2.12,w:.62,front:NaN,rear:NaN,roof:1.6,belt:1.5},{box:true,g,ground:.62,nose:1.36,boot:1.5,taper:.05,taperBack:0,corner:.12,tumble:0,flare:0,crease:0,cabin:false,lean:.10,leanTop:1.4,hollow:x=>x<.42,deck:[[.4,1.52],[1.2,1.50],[1.9,1.42],[2.12,1.30]],ease:.06,screen:false,glassBack:false,panes:()=>[],doors:[-9,-9,-9],skirt:0,tuck:0,
  paints:[{at:(x,y,a)=>x>1.98&&y>1.10&&y<1.26&&a>.28&&a<.52,color:LAMP,coat:C.head},{at:(x,y,a)=>x>1.98&&y>.74&&y<1.30&&a<.50,color:SEAM},{at:(x,y,a,z,v)=>x>.75&&x<1.75&&y>.86&&y<1.22&&a>v-.06,color:SEAM}]})
 for(let k=0;k<9;k++)B.box(9,[T.edge(.8,.1,1)+.004,.78+k*.055,0],[.016,.018,.94],STEEL,C.metal);for(const e of sides){for(let k=0;k<6;k++)B.box(9,[.84+k*.165,1.04,e*(T.half(1.2,1.04)+.002)],[.03,.32,.02],STEEL,C.metal);B.box(9,[1.25,1.36,e*(T.half(1.2,1.36)+.006)],[1.3,.05,.014],WHITE,C.paint)}
 for(let k=0;k<5;k++)B.box(9,[2.20,.66+k*.07,0],[.14,.062,.78-.05*Math.abs(k-2)],GREY)
 B.tube(9,[.70,1.50,-.42],[.70,2.60,-.42],.10,GREY,C.metal);B.box(9,[.70,1.80,-.42],[.17,.42,.17],GREY,C.metal);B.box(9,[.72,2.66,-.42],[.15,.06,.12],STEEL,C.metal)
 // Cab: thin posts and a lot of glass.
 const y0=1.42,y1=2.52
 for(const e of sides){B.tube(7,[.42,y0,e*.70],[.34,y1,e*.76],.075,SEAM,C.plain);B.tube(7,[-1.26,y0,e*.72],[-1.30,y1,e*.76],.075,SEAM,C.plain);B.box(at(14,e),[-.45,1.99,e*.745],[1.55,1.04,.02],GLASS,C.glass);B.box(at(4,e),[-.42,1.12,e*.72],[1.58,.60,.05],PAINT);B.box(at(4,e),[-.20,1.55,e*.775],[.16,.03,.03],SEAM);for(let k=0;k<3;k++)B.box(at(4,e),[.10,.50+.24*k,e*.80],[.50,.045,.36],STEEL,C.metal)
  // Mudguards, stepped round the big wheels.
  const R=back+.10,n=12;for(let k=0;k<n;k++){const a=q=>Math.PI*(.14+.80*q/n),z=e*(s.track-.02);B.arc(at(2,e),-s.rear,back,a(k),a(k+1),R-.02,R+.025,z-.26,z+.26,PAINT,C.paint);B.arc(at(2,e),-s.rear,back,a(k),a(k+1),R-.16,R-.018,e*(s.track-.27)-.012,e*(s.track-.27)+.012,PAINT,C.paint,{smooth:false})}
  B.box(at(2,e),[-1.86,1.50,e*.96],[.05,.16,.20],RED,C.brake);B.box(at(2,e),[-1.86,1.37,e*.96],[.05,.07,.20],AMBER,C.signal);B.box(at(4,e),[.50,2.05,e*.98],[.06,.30,.18],SEAM);B.box(at(4,e),[.47,2.05,e*.98],[.008,.25,.14],CHROME,C.metal);B.box(at(4,e),[.44,2.22,e*.86],[.03,.03,.24],SEAM)
  B.box(9,[1.35,.52,e*.45],[.18,.16,.62],GREY)}
 B.box(11,[.40,1.98,0],[.02,1.04,1.40],GLASS,C.glass,-.05);B.box(10,[-1.29,1.98,0],[.02,1.04,1.44],GLASS,C.glass)
 for(const [y,a,c] of [[2.56,.0,PAINT],[2.62,.05,PAINT],[2.68,.13,WHITE]])B.box(7,[-.46,y,0],[2.02-2*a,.065,1.76-2*a],c,C.paint);for(const e of sides)for(const x of [.52,-1.44])B.box(7,[x,2.55,e*.60],[.05,.10,.18],LAMP,C.head)
 B.disc(7,-.95,2.80,.62,.07,.16,'z',AMBER,C.signal,.03)
 B.seat(s.seat-.08,1.24,0,.56,'#443c34');B.box(1,[-.55,1.10,0],[.4,.2,.36],DARK);B.steering(.03,1.86,0,.18);B.tube(1,[.34,1.40,0],[.08,1.84,0],.06,SEAM,C.plain);B.box(1,[.30,1.62,0],[.14,.30,.62],DARK);B.box(1,[.225,1.70,0],[.012,.10,.34],'#95dced',C.glow)
 B.box(0,[-1.70,.80,0],[.45,.55,.62],GREY);for(const e of sides)B.tube(0,[-1.6,.62,e*.34],[-2.10,.46,e*.40],.06,STEEL,C.metal);B.box(0,[-1.98,.50,0],[.30,.09,.12],STEEL,C.metal)
 for(let i=0;i<4;i++){const e=i&1?1:-1,big=i>1,R=big?back:s.radius,x=big?-s.rear:s.front,W=big?.42:.31,z=e*s.track,n=big?18:14
  B.wheel(20+i,x,z,R*.95,W,{g:big?.055:.045,style:'steel',rim:.62,hub:'#f8bc35',spoke:'#f8bc35'});for(let k=0;k<n;k++)for(const q of sides){const a=2*Math.PI*(k+(q>0?.5:0))/n,b=a+Math.PI*.9/n,u=z+q*W*.25;B.arc(20+i,x,R,a,b,R*.93,R,u-W*.25,u+W*.25,SEAM,C.plain,{smooth:false})}}
 carry(B,old);return B.blocks}

function cycle(s,kind,o,old){const B=bench(),pedal=kind==='bicycle',scoot=kind==='scooter',b=s.belt,F=s.front,Rr=-s.rear,g=.02
 for(let j=0;j<2;j++){const r=j?s.radiusBack:s.radius,x=j?Rr:F,zone=20+2*j,width=pedal?.045:scoot?.115:j?.19:.13,n=pedal?26:22,t=pedal?.045:Math.min(.09,r*.30)
  for(let k=0;k<n;k++){const a=2*Math.PI*k/n,b=2*Math.PI*(k+1)/n,W=width/2;B.arc(zone,x,r,a,b,r-t,r-t*.35,-W,W,TYRE,C.plain,{});B.arc(zone,x,r,a,b,r-t*.35,r,-W,W,TYRE,C.plain,{z2:-W*.55,z3:W*.55});B.arc(zone,x,r,a,b,r-t-.022,r-t+.002,-W*.72,W*.72,CHROME,C.metal)}
  const arms=pedal?9:scoot?5:6;for(let k=0;k<arms;k++){const a=2*Math.PI*k/arms+.3;B.tube(zone,[x+Math.cos(a)*.03,r+Math.sin(a)*.03,0],[x+Math.cos(a)*(r-.09),r+Math.sin(a)*(r-.09),0],pedal?.010:.034,pedal?STEEL:'#3a4048',C.metal,pedal?.03:.034)}
  B.disc(zone,x,r,0,pedal?.035:.055,width+.05,'z',STEEL,C.metal,.02);if(!pedal)for(const e of j?[-1]:[-1,1])B.disc(zone,x,r,e*(width/2+.018),r*.52,.012,'z','#9aa3aa',C.metal,.026,r*.30)}
 const bars=(x,y,w2,up=0)=>{B.box(7,[x,y,0],[.032,.032,.34],CHROME,C.metal);for(const e of sides){B.tube(7,[x,y,e*.16],[x-.05,y+up,e*(w2-.10)],.03,CHROME,C.metal,.03);B.box(7,[x-.055,y+up,e*(w2-.07)],[.042,.042,.13],SEAM);B.box(7,[x+.01,y+up,e*(w2-.09)],[.014,.016,.12],CHROME,C.metal);if(!pedal){B.tube(7,[x-.02,y+up,e*(w2-.15)],[x+.02,y+up+.13,e*(w2-.09)],.016,SEAM,C.plain,.02);B.box(7,[x+.02,y+up+.15,e*(w2-.08)],[.03,.075,.11],SEAM);B.box(7,[x+.004,y+up+.15,e*(w2-.08)],[.006,.06,.09],CHROME,C.metal)}}}
 const plate=(x,y)=>{B.box(0,[x,y,0],[.012,.11,.19],'#f4b525');for(let r=0;r<2;r++)for(let k=-1;k<=1;k++)B.box(0,[x-.008,y+(r?-.025:.025),k*.05],[.006,.034,.028],SEAM)}
 if(pedal){const bb=[-.063,.315,0],seat=[-.21,.74,0],head=[.36,.80,0],low=[.40,.66,0],rearHub=[Rr,s.radiusBack,0],P=PAINT
  B.tube(6,bb,low,.042,P,C.paint,.026);B.tube(9,seat,head,.036,P,C.paint,.026);B.tube(2,bb,seat,.036,P,C.paint,.026);for(const e of sides){B.tube(3,[bb[0],bb[1],e*.03],[rearHub[0],rearHub[1],e*.05],.02,P,C.paint,.024);B.tube(2,[seat[0],seat[1]-.02,e*.02],[rearHub[0],rearHub[1],e*.05],.018,P,C.paint,.024);B.tube(8,[low[0],low[1],e*.035],[F,s.radius,e*.04],.022,P,C.paint,.024)}
  B.tube(8,low,[.345,.95,0],.04,P,C.paint,.026);B.tube(1,seat,[-.225,b-.05,0],.028,CHROME,C.metal,.026);B.box(1,[-.20,b-.01,0],[.26,.05,.075],SEAM);B.box(1,[-.28,b,0],[.12,.055,.15],SEAM);bars(.375,1.02,s.w,.03)
  B.disc(9,bb[0],bb[1],.045,.085,.012,'z',CHROME,C.metal,.018,.05);B.disc(9,Rr,s.radiusBack,.05,.04,.012,'z',STEEL,C.metal,.016);for(const y of [.082,-.04])B.tube(9,[bb[0],bb[1]+y,.045],[Rr,s.radiusBack+y*.45,.05],.010,STEEL,C.metal,.03)
  for(const e of sides){B.box(at(4,e),[bb[0]+e*.08,bb[1]-e*.10,e*.075],[.03,.20,.02],CHROME,C.metal);B.box(at(4,e),[bb[0]+e*.09,bb[1]-e*.19,e*.13],[.09,.025,.09],SEAM)}
  for(const [cx,r] of [[Rr,s.radiusBack]])for(let k=0;k<9;k++)B.arc(0,cx,r,Math.PI*(.16+.80*k/9),Math.PI*(.16+.80*(k+1)/9),r+.018,r+.032,-.032,.032,P,C.paint)
  B.box(1,[Rr+.02,.80,0],[.36,.018,.15],STEEL,C.metal);B.box(0,[-.70,.72,0],[.04,.06,.06],RED,C.brake);B.box(8,[.46,.90,0],[.06,.07,.075],LAMP,C.head);for(const e of sides)for(const y of [.86,.93])B.box(8,[.50,y,e*.12],[.24,.012,.012],SEAM)
  for(const x of [.40,.62])B.box(8,[x,.90,0],[.012,.14,.26],SEAM);return finish()}
 if(scoot){const P=PAINT
  B.box(6,[.13,.29,0],[.56,.06,.38],SEAM);B.box(6,[.13,.325,0],[.50,.014,.32],GREY)
  B.loft(8,[[.40,.32,0,.05,.38],[.425,.42,0,.055,.45],[.395,.70,0,.055,.44],[.345,.93,0,.05,.32],[.325,1.0,0,.04,.20]],P,C.paint,{axis:'y',round:0});for(const e of sides)B.loft(8,[[.385,.40,e*.215,.09,.03],[.355,.70,e*.21,.09,.03],[.315,.92,e*.155,.07,.03]],P,C.paint,{axis:'y'})
  B.loft(0,[[-.82,.60,0,.16,.16],[-.76,.585,0,.24,.30],[-.55,.575,0,.29,.40],[-.30,.55,0,.33,.42],[-.12,.53,0,.34,.36],[-.05,.52,0,.30,.26]],P,C.paint)
  B.loft(1,[[-.68,b-.005,0,.07,.20],[-.55,b-.01,0,.10,.28],[-.30,b-.025,0,.10,.31],[-.08,b-.045,0,.09,.27],[.0,b-.06,0,.05,.18]],'#4a3527',C.plain)
  for(let k=0;k<9;k++){const r=s.radius,q=k=>Math.PI*(.08+.80*k/9);B.arc(8,F,r,q(k),q(k+1),r+.03,r+.05,-.085,.085,P,C.paint,{});for(const e of sides)B.arc(8,F,r,q(k),q(k+1),r-.03,r+.045,e*.085-.008,e*.085+.008,P,C.paint,{smooth:false})}
  B.tube(8,[F,s.radius,0],[.40,.92,0],.06,STEEL,C.metal,.03);B.box(7,[.39,1.0,0],[.16,.14,.20],P);B.box(7,[.45,1.0,0],[.10,.10,.15],P);B.disc(8,.505,1.0,0,.062,.03,'x',CHROME,C.metal,.018);B.disc(8,.522,1.0,0,.05,.02,'x',LAMP,C.head,.016);bars(.37,1.06,s.w,.0)
  for(const e of sides){B.box(8,[.455,.72,e*.15],[.02,.045,.07],AMBER,C.signal);B.box(0,[-.80,.60,e*.12],[.02,.045,.06],AMBER,C.signal)}B.box(0,[-.80,.68,0],[.035,.07,.13],RED,C.brake);plate(-.82,.50)
  B.box(9,[-.30,.36,.12],[.42,.15,.12],STEEL,C.metal,0);B.tube(3,[-.25,.27,-.15],[-.80,.33,-.15],.075,CHROME,C.metal,.03);B.box(1,[-.72,b-.02,0],[.20,.02,.20],CHROME,C.metal);return finish()}
 // Motorbike.
 const P=PAINT
 for(const e of sides){B.tube(8,[F,s.radius,e*.10],[.40,.98,e*.095],.05,CHROME,C.metal,.026);B.box(8,[F-.02,s.radius+.14,e*.10],[.07,.24,.065],SEAM);B.tube(3,[Rr,s.radiusBack,e*.125],[-.12,.42,e*.12],.05,STEEL,C.metal,.03);B.tube(6,[-.14,.40,e*.10],[.34,.86,e*.07],.045,SEAM,C.plain,.03);B.tube(2,[-.58,.52,e*.13],[-.40,.80,e*.12],.045,AMBER,C.metal,.026)
  B.tube(at(2,e),[.30,.36,e*.16],[-.15,.27,e*.18],.055,CHROME,C.metal,.03);B.tube(at(2,e),[-.15,.27,e*.18],[-.92,.44,e*.19],.085,CHROME,C.metal,.03);B.box(at(4,e),[-.10,.32,e*.22],[.05,.035,.10],SEAM)
  B.box(8,[.44,.84,e*.20],[.03,.04,.08],AMBER,C.signal);B.box(0,[-.86,.76,e*.13],[.03,.04,.07],AMBER,C.signal)}
 B.loft(8,[[-.22,.80,0,.10,.18],[-.15,.825,0,.17,.26],[.02,.855,0,.25,.35],[.20,.865,0,.26,.35],[.34,.86,0,.20,.27],[.41,.85,0,.12,.18]],P,C.paint);B.loft(8,[[-.16,.79,0,.10,.20],[.36,.80,0,.10,.20]],P,C.paint)
 B.disc(8,.13,.985,0,.03,.02,'z',CHROME,C.metal,.014)
 for(let k=0;k<6;k++){B.box(9,[.18,.44+.052*k,0],[.24-.01*k,.03,.30-.012*k],CHROME,C.metal);B.box(9,[-.02,.44+.052*k,0],[.18,.03,.28],CHROME,C.metal)}
 for(const e of sides){B.disc(9,.06,.40,e*.16,.12,.05,'z',STEEL,C.metal,.024);B.disc(9,.06,.40,e*.19,.055,.02,'z',CHROME,C.metal,.018)}
 B.loft(1,[[-.74,b+.045,0,.05,.13],[-.62,b+.03,0,.08,.20],[-.42,b-.005,0,.085,.25],[-.24,b-.045,0,.09,.27],[-.14,b-.05,0,.06,.20]],SEAM,C.plain)
 B.loft(0,[[-.92,b-.005,0,.045,.10],[-.80,b-.015,0,.08,.16],[-.60,b-.05,0,.10,.21],[-.38,b-.09,0,.12,.25]],P,C.paint);B.box(0,[-.90,b-.0,0],[.03,.055,.12],RED,C.brake);plate(-.95,.66)
 for(let k=0;k<8;k++){const r=s.radius,q=k=>Math.PI*(.14+.66*k/8);B.arc(8,F,r,q(k),q(k+1),r+.022,r+.040,-.078,.078,P,C.paint)}
 B.loft(8,[[.44,.93,0,.26,.32],[.52,.92,0,.23,.28],[.59,.905,0,.17,.21],[.625,.895,0,.11,.15]],P,C.paint);for(const e of sides)B.disc(8,.622,.90,e*.048,.040,.03,'x',LAMP,C.head,.010);B.hex(11,[[.52,1.03,-.13],[.53,1.03,-.13],[.40,1.22,-.09],[.41,1.22,-.09],[.52,1.03,.13],[.53,1.03,.13],[.40,1.22,.09],[.41,1.22,.09]],GLASS,C.glass)
 B.box(7,[.36,1.02,0],[.05,.09,.18],SEAM);B.box(7,[.333,1.03,0],[.008,.06,.13],'#95dced',C.glow);bars(.37,1.035,s.w,.02);return finish()
 function finish(){for(const b of old)if(b.tag&&!pedal)B.blocks.push({...b,s:b.s.map(v=>v*.78),id:undefined,part:undefined});return B.blocks}}

// The body for a vehicle: base is the standard one it drives like, settings
// its wheels, and shape anything about its looks that was changed.
export function checkShape(base,shape){
 if(!bodyKind(base)&&Object.keys(shape).length)throw Error('This vehicle has a body of its own kind, which cannot be reshaped')
 for(const [k,v] of Object.entries(shape)){
  if(styles[k]||k==='outline'){if(!(styles[k]??outlines)[v])throw Error('Unknown '+k+' style');if(bodyKind(base)==='van'&&k!=='wheels')throw Error('A van has no choice of '+k)}
  else{if(!shapeSettings[k])throw Error('Unknown body setting '+k);const [a,b]=shapeRange(base,k);if(!Number.isFinite(v)||v<a-1e-6||v>b+1e-6)throw Error(shapeSettings[k][0].split(' / ')[0]+' goes from '+a+' to '+b)}
 }
 return shape
}
const looks=(s,h)=>{
 const o={};if(h.front){Object.assign(o,h.front==='upright'?{front:'square',upright:1,slats:6,brightwork:1,grille:[s.belt-.42,s.belt-.12,.30]}:{front:h.front,upright:0});if(h.front==='round')Object.assign(o,{lampY:undefined,lampZ:undefined,lampR:undefined,signalY:undefined,signalZ:undefined})}
 if(h.rear)o.rearLamps=h.rear;if(h.wheels)o.wheel=h.wheels;if(h.type)o.type=h.type;if(h.outline||h.type)o.cabin=undefined
 if(h.bonnet)o.noseUp=h.bonnet;if(h.ground)o.groundUp=h.ground;if(h.arch)o.archUp=h.arch;if(h.block)o.g=h.block/100
 return o
}
export function shapeBlocks(base,old,settings={},shape={}){
 checkShape(base,shape)
 const s=proportions(base,shape),was=proportions(base),a=s.l/was.l,b=s.w/was.w,set=(k,v)=>{if(v!==undefined)s[k]=v}
 set('front',settings.front);set('rear',settings.rear);set('seat',settings.seat);if(settings.track)s.track=settings.track/2;if(settings.size)s.radius=settings.size/2;s.radiusBack=settings.sizeBack?settings.sizeBack/2:base===20?.731:s.radius
 // The chassis and load stretch with the body. The engine only moves.
 if(a!==1||b!==1)old=old.map(q=>({...q,p:[q.p[0]*a,q.p[1],q.p[2]*b],s:q.tag?q.s:[q.s[0]*a,q.s[1],q.s[2]*b]}))
 const made=shapes[base](s,{...looks(s,shape),old})
 // Signs, racks and beacons need a roof to stand on.
 return shape.type==='open'&&base!==17?made.filter(q=>!(q.zone===7&&q.p[1]-q.s[1]/2>s.belt+.44||(q.zone===2||q.zone===3)&&q.p[1]>s.belt+.08)):made
}
