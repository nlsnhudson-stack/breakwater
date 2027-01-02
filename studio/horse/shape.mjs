// One horse in clay, a little over sixteen hands, standing square. x is the way it
// faces, y up, z to its right, in metres, with the ground at nothing. Every part is
// hung on the joints below; horse_pose.inc moves them and keeps the hooves on the
// ground.
import {clamp,mix,ramp,bell,join,both,cut,ball,egg,rod,box,curve,section,noise} from '../people/clay.mjs'
const {abs,min,max,hypot,sqrt,sin,cos,atan2,PI}=Math
export const bones=['Pelvis','Barrel','Chest','NeckLow','NeckHigh','Head','Jaw','EarL','EarR','TailA','TailB','TailC']
for(const leg of ['ForeL','ForeR','HindL','HindR'])for(const part of ['Upper','Lower','Cannon','Pastern','Hoof'])bones.push(leg+part)
export const slots=['Coat','Hair','Hoof','Eye','Mouth','Leather','Cloth','Metal','Rein','Tail']
const B=Object.fromEntries(bones.map((n,i)=>[n,i]))
// ---- Where the joints are --------------------------------------------------------
const poll=[1.045,1.905],along=[.655,-.756],front=[.756,.655] // the head hangs forward and down from the poll
export const headAt=(h,v)=>[poll[0]+along[0]*h+front[0]*v,poll[1]+along[1]*h+front[1]*v]
const fz=.155,hz=.150
export const fore={upper:[.400,1.420],lower:[.425,.930],cannon:[.452,.515],pastern:[.448,.205],hoof:[.505,.088]}
export const hind={upper:[-.560,1.250],lower:[-.405,.985],cannon:[-.775,.560],pastern:[-.742,.205],hoof:[-.680,.088]}
export const joints=()=>{
 const j={Pelvis:[-.50,1.38,0],Barrel:[-.20,1.30,0],Chest:[.22,1.30,0],NeckLow:[.53,1.30,0],NeckHigh:[.80,1.605,0],Head:[...poll,0],Jaw:[...headAt(.115,-.075),0],EarL:[...headAt(-.005,.045),-.045],EarR:[...headAt(-.005,.045),.045],TailA:[-.790,1.425,0],TailB:[-.912,1.235,0],TailC:[-.932,.90,0]}
 for(const [n,l,z] of [['ForeL',fore,-fz],['ForeR',fore,fz],['HindL',hind,-hz],['HindR',hind,hz]])for(const p in l)j[n+p[0].toUpperCase()+p.slice(1)]=[...l[p],z]
 return bones.map(b=>j[b])}
// ---- The trunk -------------------------------------------------------------------
const trunk=curve([
 [-.865,1.235,.012,.012,.012],[-.850,1.240,.075,.085,.075],[-.815,1.255,.165,.170,.140],[-.740,1.280,.258,.250,.205],[-.620,1.300,.302,.305,.252],[-.500,1.305,.312,.345,.272],[-.350,1.285,.302,.350,.274],
 [-.180,1.245,.297,.362,.284],[0,1.212,.302,.386,.292],[.150,1.195,.328,.400,.282],[.280,1.200,.395,.405,.255],[.390,1.205,.428,.392,.230],[.500,1.215,.405,.355,.215],[.600,1.215,.330,.300,.196],[.680,1.200,.245,.235,.168],[.730,1.185,.185,.185,.138]],512)
export function torso(x,y,z){
 const cx=clamp(x,-.864,.729),cy=trunk.at(cx,0);let w=trunk.at(cx,3);const v=y-cy
 // Narrow over the withers, flat along the back, deep and narrow at the girth.
 if(v>0){const t=min(1,v/trunk.at(cx,1));w*=1-.34*bell(cx,.36,.17)*t*t}else w*=1-.10*bell(cx,.30,.25)*clamp(-v/.3)
 let d=section(v,z,trunk.at(cx,1),trunk.at(cx,2),w,2.12)*.86
 if(x>cx)d=hypot(max(0,d+.085),(x-cx)*1.25)-.085;else if(x<cx)d=max(d,cx-x)
 const s=abs(z)
 // The groove down a rounded croup, the hollow of the flank and the breast bone.
 d+=.012*bell(z,0,.030)*bell(x,-.60,.16)*ramp(1.45,1.58,y)
 d+=.020*bell(x,-.315,.085)*bell(y,1.300,.115)*ramp(.1,.2,s)
 d+=.004*bell(z,0,.02)*ramp(.55,.68,x)*ramp(1.3,1.2,y)
 // Just a hint of ribs under a fit coat.
 if(x>-.28&&x<.24)d+=.0016*sin((x+(1.35-y)*.34)*78)*bell(x,-.02,.17)*bell(y,1.14,.17)*ramp(.12,.22,s)
 return d}
// ---- Neck and head ----------------------------------------------------------------
const nb=[.475,1.275],nd=[poll[0]-nb[0],poll[1]-nb[1]],nl=hypot(...nd),na=[nd[0]/nl,nd[1]/nl],nc=[-na[1],na[0]]
export const neckAt=(x,y)=>{const a=x-nb[0],b=y-nb[1];return[a*na[0]+b*na[1],a*nc[0]+b*nc[1]]}
const neck_=curve([[-.02,-.010,.30,.285,.165],[.12,-.004,.268,.262,.150],[.28,.010,.220,.222,.122],[.44,.024,.182,.184,.099],[.60,.032,.155,.155,.083],[.73,.026,.132,.136,.074],[.84,.010,.100,.118,.068],[.90,0,.06,.08,.05]])
export const crestAt=u=>neck_.at(u,0)+neck_.at(u,1)
function neck(x,y,z){
 const [u,v]=neckAt(x,y),cu=clamp(u,-.02,.89),a=v-neck_.at(cu,0);let w=neck_.at(cu,3);if(a>0)w*=1-.42*min(1,a/neck_.at(cu,1))**2
 let d=section(a,z,neck_.at(cu,1),neck_.at(cu,2),w)*.9;if(u!==cu)d=max(d,abs(u-cu))
 const s=abs(z)
 // The jugular groove, and the long muscle over it.
 d+=.0065*bell(a,-.085+.03*cu,.020)*ramp(.0,.15,cu)*ramp(.80,.62,cu)*ramp(.03,.06,s)
 d-=.005*bell(a,-.035,.035)*ramp(.1,.3,cu)*ramp(.03,.06,s)
 return d}
const skull=curve([[-.062,0,.010,.010,.010],[-.045,0,.042,.045,.040],[0,.004,.070,.085,.070],[.060,.010,.084,.125,.090],[.120,.012,.088,.158,.100],[.175,.010,.087,.172,.102],[.235,.006,.082,.166,.090],[.300,.002,.076,.140,.074],[.370,-.002,.070,.112,.061],[.440,-.004,.063,.090,.052],[.500,-.006,.058,.080,.051],[.550,-.008,.055,.077,.054],[.590,-.011,.049,.070,.053],[.620,-.016,.036,.056,.044],[.642,-.022,.018,.032,.028],[.652,-.024,.006,.008,.008]],512)
export const eyeAt=[.172,.046,.0820],eyeSize=.0255
export const headOf=(x,y)=>{const a=x-poll[0],b=y-poll[1];return[a*along[0]+b*along[1],a*front[0]+b*front[1]]}
export function head(x,y,z){
 const [h,v]=headOf(x,y),s=abs(z),c=clamp(h,-.062,.652),a=v-skull.at(c,0);let w=skull.at(c,3)
 // Broad between the eyes, a flat straight nose, cheeks flat as plates.
 w*=a>0?1-.22*ramp(.2,1,a/max(.02,skull.at(c,1))):1-.16*ramp(.4,1,-a/max(.02,skull.at(c,2)))
 let d=section(a,z,skull.at(c,1),skull.at(c,2),w,2.55)*.84;if(h!==c)d=max(d,hypot(max(0,abs(h-c)),max(0,d)))
 // The round jowl and the bar of bone under the eye that runs down the cheek.
 d=join(d,egg(h,v,s,.172,-.075,.070,.088,.086,.030),.035)
 d=join(d,rod(h,v,s,[.205,.012,.083],[.345,.004,.056],.0105,.006),.022)
 // Over the eye a strong brow, with the hollow behind it.
 d=join(d,egg(h,v,s,.158,.068,.076,.040,.017,.022),.020)
 d=cut(d,egg(h,v,s,.088,.060,.088,.026,.022,.012),.024)
 d=cut(d,egg(h,v,s,.255,.045,.090,.05,.022,.012),.03)
 // The eye: a socket, and lids round it.
 const ex=h-eyeAt[0],ey=v-eyeAt[1];d=join(d,ball(h,v,s,eyeAt[0],eyeAt[1],eyeAt[2]-.002,eyeSize+.0045),.012)
 const slit=hypot(ex/.0235,(ey-.0005+ex*.18)/.0150)-1;if(s>.07)d=max(d,min(.02,-slit*.015))
 // Nostrils: a long comma with a raised rim, open to the front and side.
 const nx=h-.568,ny=v-.010;d=join(d,egg(h,v,s,.566,.012,.038,.034,.026,.021),.016)
 d=cut(d,egg(nx*.85+ny*.5,ny*.85-nx*.5,s,0,.001,.060,.0195,.0095,.022),.006)
 // Lips and chin.
 d=join(d,egg(h,v,s,.556,-.083,0,.036,.025,.031),.022)
 d+=.0035*bell(v+.055+.10*(h-.52),0,.0045)*ramp(.455,.49,h)*ramp(.655,.62,h)
 return d}
const ears=s0=>(x,y,z)=>{
 // A leaf, rolled, its open side forward and a little out.
 const s=z*s0,[bx,by]=headAt(-.012,.052);let a=x-bx,b=y-by,c=s-.046
 const t0=.16;[a,b]=[a*cos(t0)+b*sin(t0),b*cos(t0)-a*sin(t0)];const t1=.14;[b,c]=[b*cos(t1)+c*sin(t1),c*cos(t1)-b*sin(t1)]
 const u=clamp(b/.155),w=.030*sqrt(max(0,sin(PI*min(1,.16+.84*u))))*(u>.55?1-.35*(u-.55)/.45:1)+.003,bend=.006*u*u
 const out=hypot(a-bend*2,c)-w,inn=hypot(a-bend*2-.014-.006*u,c*1.05)-w*.72
 let d=max(out,-inn*ramp(-.05,.02,b-.004));d=max(d,b-.155,-b-.045);return d*.8}
// ---- Legs --------------------------------------------------------------------------
function foreLeg(x,y,s){
 const z=s-fz;let d=rod(x,y,z,[.515,1.13,-.022],[.425,.945,-.012],.108,.084)
 d=join(d,egg(x,y,z,.395,.985,-.006,.092,.105,.062),.05) // the back of the upper arm
 d=join(d,rod(x,y,z,[.440,.93,0],[.452,.54,.002],.071,.0385),.05)
 d=join(d,egg(x,y,z,.468,.80,.008,.046,.125,.052),.05)
 d=join(d,egg(x,y,z,.408,.80,-.002,.040,.11,.042),.04)
 // The knee is broad and flat in front with a small bone behind it.
 d=join(d,box(x,y,z,.457,.512,0,.030,.044,.032,.026),.045);d=join(d,ball(x,y,z,.420,.530,0,.021),.022)
 d=join(d,rod(x,y,z,[.455,.47,0],[.450,.235,0],.0265,.0255),.022)
 d=join(d,rod(x,y,z,[.424,.47,0],[.421,.240,0],.0150,.0165),.012)
 d=join(d,egg(x,y,z,.443,.205,0,.0400,.042,.0375),.022);d=join(d,ball(x,y,z,.412,.196,0,.021),.018)
 d=join(d,rod(x,y,z,[.455,.185,0],[.498,.108,0],.0300,.0370),.020)
 return join(d,egg(x,y,z,.500,.090,0,.050,.018,.0465),.014)}
function hindLeg(x,y,s){
 const z=s-hz;let d=egg(x,y,z,-.570,1.13,-.010,.205,.285,.108)
 d=join(d,egg(x,y,z,-.430,1.03,.012,.105,.125,.078),.08) // stifle
 d=join(d,egg(x,y,z,-.720,1.06,-.014,.095,.235,.082),.05) // hamstrings
 d=join(d,rod(x,y,z,[-.470,.955,0],[-.765,.60,0],.096,.0405),.06)
 d=join(d,egg(x,y,z,-.585,.855,.014,.088,.110,.050),.05)
 // The tendon stands clear of the bone above the point of the hock.
 d=join(d,rod(x,y,z,[-.700,.840,-.006],[-.838,.622,0],.032,.0185),.050)
 d=join(d,box(x,y,z,-.790,.575,0,.038,.050,.030,.025),.040);d=join(d,ball(x,y,z,-.838,.618,0,.0235),.020)
 d=join(d,rod(x,y,z,[-.772,.53,0],[-.745,.240,0],.0300,.0270),.024)
 d=join(d,rod(x,y,z,[-.812,.54,0],[-.774,.240,0],.0165,.0170),.012)
 d=join(d,egg(x,y,z,-.748,.205,0,.0410,.043,.0385),.022);d=join(d,ball(x,y,z,-.780,.196,0,.021),.018)
 d=join(d,rod(x,y,z,[-.736,.185,0],[-.689,.108,0],.0305,.0365),.020)
 return join(d,egg(x,y,z,-.687,.090,0,.0485,.018,.0455),.014)}
// Steeper at the heel than the toe, wider at the ground, flat underneath.
const hoof=(cx,cz)=>(x,y,z)=>{const t=clamp(1-y/.095,-.2,1),c=cx+.016*t,a=x-c,b=abs(z)-cz,r=.0455+.0135*t,sec=section(a,b,r*1.06+.026*t,r*.94-.004*t,r,2.2);return max(sec*.9,y-.098+.10*(cx+.045-x)*.35,-y)}
export const legBack=(x,y,s)=>x>0?foreLeg(x,y,s):hindLeg(x,y,s)
export function body(x,y,z){
 const s=abs(z);let d=torso(x,y,z)
 if(x>.15){const n=neck(x,y,z);d=join(d,n,.10);if(x>.80&&y>1.25)d=join(d,head(x,y,z),.045)}
 if(y<1.62){
  if(x>.05&&x<.85){
   d=join(d,foreLeg(x,y,s),.055)
   // Shoulder blade, point of the shoulder, and the crease behind the arm.
   d=join(d,rod(x,y,s,[.345,1.440,.135],[.580,1.130,.150],.060,.072),.085)
   d+=.011*bell(x-.300-(1.15-y)*.15,0,.026)*bell(y,1.06,.15)*ramp(.1,.18,s)
   d+=.006*bell((x-.455)*.8+(y-1.26)*.6,-.02,.018)*bell(y,1.20,.16)*ramp(.13,.19,s)
  }
  if(x<-.05){
   d=join(d,hindLeg(x,y,s),.060)
   d+=.006*bell(x+.665+(1.1-y)*.10,0,.018)*bell(y,1.10,.17)*ramp(.1,.17,s)
  }
 }
 return d}
// ---- Hair ------------------------------------------------------------------------------
const lock=(a,b)=>noise(a*34,b*5,3.1)*.55+noise(a*79,b*9,7.7)*.3
const maneLong=curve([[0,.10],[.10,.165],[.25,.215],[.45,.240],[.65,.215],[.80,.155],[.90,.06]])
function mane(x,y,z){
 const [u,v]=neckAt(x,y),cu=clamp(u,.02,.90),top=crestAt(cu);const down=top-v // how far below the crest
 // Falls to the right, lying on the neck.
 const t=clamp((top+.012-v)/.05),side=neck_.at(cu,3)*(1-.42*clamp(1-down/neck_.at(cu,1),0,1)**2)*sqrt(clamp(1-(1-down/neck_.at(cu,1))**2,0,1))
 const k=lock(cu,down),mid=mix(.004,side+.010,t)+.004*k,long=maneLong.at(cu,0)*(1+.13*noise(cu*26,1.3,0)+.07*noise(cu*63,4,0)),thick=(.0145+.006*k)*(1-.55*clamp(down/long))
 let d=abs(z-mid)-thick;d=max(d,down-long,-down-.020-.006*k);if(u!==cu)d=max(d,abs(u-cu));return d*.62}
function forelock(x,y,z){
 const [h,v]=headOf(x,y),c=clamp(h,-.05,.135),t=clamp((h+.05)/.185),top=skull.at(c,0)+skull.at(c,1)*(1-.12*(z/.05)**2);const k=noise(z*90,h*8,2)*.5+noise(z*190,h*10,5)*.3
 const w=.036*(1-.55*t)*(1+.2*k);let d=max(abs(v-top-.008-.004*k)-.0105*(1-.4*t),abs(z-.008*t)-w,h-.135-.02*k,-h-.05);return d*.6}
const tailLine=[[-.770,1.425],[-.845,1.412],[-.893,1.345],[-.915,1.230],[-.926,1.080],[-.932,.90],[-.928,.72],[-.918,.55],[-.908,.42]]
const tailWide=[.036,.040,.046,.060,.074,.082,.076,.052,.010]
export function tailAt(x,y){let best=1e9,u=0,ex=0;for(let i=0;i<tailLine.length-1;i++){const a=tailLine[i],b=tailLine[i+1],dx=b[0]-a[0],dy=b[1]-a[1],l=dx*dx+dy*dy,t=clamp(((x-a[0])*dx+(y-a[1])*dy)/l),px=x-a[0]-dx*t,py=y-a[1]-dy*t,d=hypot(px,py);if(d<best){best=d;u=i+t;ex=(px*dy-py*dx)/sqrt(l)}}return[u,best,ex]}
function tail(x,y,z){
 const [u,d,e]=tailAt(x,y),i=min(tailWide.length-2,u|0),w=mix(tailWide[i],tailWide[i+1],u-i),a=atan2(z,e),k=noise(a*4.5,u*1.2,1.7)*.6+noise(a*11,u*1.6,8)*.4
 return(hypot(d*1.12,z*.92)-w*(1+.24*k*clamp(u/2)))*.7}
// ---- Saddle and bridle -------------------------------------------------------------------
// Leather lies a given way off whatever it is strapped to.
const shell=(f,off,thick)=>(x,y,z)=>abs(f(x,y,z)-off)-thick
const plain=(x,y,z)=>{let d=torso(x,y,z);if(x>.05&&x<.85&&y<1.62)d=join(join(d,foreLeg(x,y,abs(z)),.055),rod(x,y,abs(z),[.345,1.440,.135],[.580,1.130,.150],.060,.072),.085);return d}
const soft=(...d)=>{let m=-1e9;for(const q of d)m=max(m,q);return m}
const numnah=(x,y,z)=>soft(shell(plain,.008,.008)(x,y,z),abs(x-.060+(1.3-y)*.10)-.300,1.085+.10*ramp(.1,-.25,x)-y)
const numnahCut=(x,y,z)=>max(numnah(x,y,z),1.10-y)
const flap=(x,y,z)=>{const s=abs(z),c=.145+(1.33-y)*.24;return soft(shell(plain,.021,.0055)(x,y,z),hypot(max(0,abs(x-c)-.095),max(0,abs(y-1.285)-.190))-.050,.07-s,y-1.52)}
const seat=(x,y,z)=>{
 const s=abs(z),t=clamp((x+.235)/.49),top=1.588+.060*bell(t,-.04,.22)+.052*bell(t,1.04,.20),w=(.168-.098*ramp(.22,.80,t))*sqrt(max(.02,1-max(0,.22-t)**2/.060)),c=clamp(x,-.235,.255),low=trunk.at(c,0)+trunk.at(c,1)
 // A pad that lies along either side of the spine, and the seat itself above it.
 let d=egg(x,y,s,.0,low+.022,.075,.235,.036,.062)
 const m=top-.020-.10*(s/.17)**2;d=join(d,max(abs(y-m)-.018,s-w,abs(x-.01)-.245),.035)
 d=join(d,max(box(x,y,z,.01,(m+low)/2,0,.20,max(.004,(m-low)/2),w*.72,.01),0),.03)
 return d*.8}
const girth=(x,y,z)=>soft(shell(torso,.014,.006)(x,y,z),abs(x-.235)-.046,y-1.16)
const surcingle=(x,y,z)=>soft(shell(plain,.0275,.0022)(x,y,z),abs(x-.150-(1.5-y)*.06)-.014,1.17-y,y-1.5)
const iron=s0=>(x,y,z)=>{const a=x-.190,b=y-1.015,c=z*s0-.335,r=hypot(c*1.15,b-.005)-.060;return max(hypot(max(r,-r),a*.55)-.0062,-.05-b)}
const tread=s0=>(x,y,z)=>box(x,y,z*s0,.190,.968,.335,.024,.007,.056,.005)
const leatherStrap=s0=>(x,y,z)=>{if(z*s0<.1)return 1;return soft(shell(plain,.031,.0045)(x,y,z),abs(x-.195)-.014,max(y-1.40,1.062-y))}
const band=(c,w)=>(x,y,z)=>{const [h,v]=headOf(x,y);return soft(shell(head,.0045,.0030)(x,y,z),abs(c(h,v))-w)}
const bridle=[
 band((h,v)=>h-.352-.10*v,.0115),                                     // noseband
 (x,y,z)=>{const [h,v]=headOf(x,y);return max(band((h,v)=>h-.060+.22*v,.0085)(x,y,z),-v+.030)}, // browband
 (x,y,z)=>{const [h,v]=headOf(x,y),l=.018-.058*ramp(.05,.47,h);return soft(shell(head,.0050,.0030)(x,y,z),abs(v-l)-.0085,h-.475,-h-.010)}, // cheek pieces
 (x,y,z)=>{const [h,v]=headOf(x,y);return soft(shell((x,y,z)=>join(head(x,y,z),neck(x,y,z),.045),.0055,.0035)(x,y,z),abs(h+.008+.36*v)-.0095,-v-.215)}, // headpiece and throat lash
]
const ring=s0=>(x,y,z)=>{const [h,v]=headOf(x,y),q=hypot(h-.492,v+.058)-.026;return hypot(q,z*s0-.056-.004*(h-.492)/.026)-.0042}
export const bit=[...headAt(.492,-.084),.060]
// ---- How each place follows the joints ----------------------------------------------------
function spine(x,add,k){const a=ramp(-.46,-.16,x),b=ramp(.02,.40,x);add(B.Pelvis,k*(1-a));add(B.Barrel,k*a*(1-b));add(B.Chest,k*a*b)}
function necked(x,y,add,k){
 // Once past the cheek it is all head, however near the neck it hangs.
 const [u]=neckAt(x,y),[h,v]=headOf(x,y),H=ramp(.10,.25,h)*ramp(-.36,-.24,v)*(x>.9?1:0),a=max(H,ramp(-.16,.36,u)),b=max(H,ramp(.24,.58,u)),c=max(H,ramp(-.055,.060,h+.18*clamp(-v,0,.3)-.02)*ramp(.70,.86,u))
 spine(x,add,k*(1-a));add(B.NeckLow,k*a*(1-b));add(B.NeckHigh,k*a*b*(1-c));add(B.Head,k*a*b*c)}
export function follow(part,x,y,z){
 const r=[],add=(b,k)=>{if(k>.003)r.push([b,k])},s=abs(z),R=z>0?1:0
 if(part==='earL'||part==='earR')add(part==='earL'?B.EarL:B.EarR,1)
 else if(part==='head'||part==='eye')add(B.Head,1)
 else if(part==='spine')spine(x,add,1)
 else if(part==='chest')add(B.Chest,.5),add(B.Barrel,.5)
 else if(part==='mane'){necked(x,y,add,1)}
 else if(part==='tail'){const [u]=tailAt(x,y),a=ramp(.2,1.2,u),b=ramp(2,4,u),c=ramp(4.2,6.2,u);add(B.Pelvis,1-a);add(B.TailA,a*(1-b));add(B.TailB,a*b*(1-c));add(B.TailC,a*b*c)}
 else if(part[0]==='h'&&part.startsWith('hoof'))add(B.ForeLUpper+5*+part[4]+4,1)
 else{
  let left=1;const q=x>-.05?B.ForeLUpper+5*R:B.HindLUpper+5*R
  const leg=legBack(x,y,s),t=x>.15?min(torso(x,y,z),neck(x,y,z)):torso(x,y,z),on=ramp(-.035,.035,t-leg)
  let up,lo,ca,pa,ho=ramp(.112,.086,y)
  if(x>-.05){up=max(.80*ramp(1.46,1.12,y)*ramp(.16,.33,x)*ramp(.76,.60,x)*ramp(.02,.12,s)*max(on,ramp(.86,1.06,y)),on*ramp(1.22,1.0,y));lo=on*ramp(.985,.865,y+.35*(x-.42));ca=ramp(.560,.470,y);pa=ramp(.232,.182,y-.3*(x-.45))}
  else{up=max(.90*ramp(1.50,1.08,y)*ramp(-.22,-.50,x)*ramp(.02,.11,s),on*ramp(1.22,1.0,y));lo=on*ramp(1.0,.84,y+.42*(x+.43));ca=ramp(.625,.520,y-.30*(x+.78));pa=ramp(.232,.182,y-.3*(x+.745))}
  if(y<.80&&on>0){up=max(up,on);lo=max(lo,on*ramp(.80,.74,y))} // the belly hangs as low as this, and is no part of a leg
  up=max(up,lo)
  add(q+4,lo*ca*pa*ho);add(q+3,lo*ca*pa*(1-ho));add(q+2,lo*ca*(1-pa));add(q+1,lo*(1-ca));{const o=x>-.05&&y>.80?.5*ramp(.11,0,s)*(1-on):0;add(q,(up-lo)*(1-o));if(o)add(B.ForeLUpper+5*(1-R),(up-lo)*o)}left=1-up
  if(left>.003){
   if(x>.40){ // the jaw drops away from the line of the lips
    const [h,v]=headOf(x,y),m=ramp(.34,.46,h)*ramp(-.046,-.060,v+.10*(h-.52))*ramp(.9,1.1,x)*(y>1.2?1:0);if(m>0){add(B.Jaw,left*m);left*=1-m}
    necked(x,y,add,left)}
   else spine(x,add,left)}
 }
 return r}
// ---- The list --------------------------------------------------------------------------------
const b=(...v)=>[v.slice(0,3),v.slice(3)]
export const reins=14
export const parts=[
 {name:"body",set:0,f:body,b:b(-.92,.07,-.35,1.58,2.02,.35),step:.0066,n:[22000,5600,1400],slot:"Coat",care:(x,y)=>{if(x>.80&&y>1.30){const [h,v]=headOf(x,y);if(h>-.05)return 2.6+5*bell(hypot(h-eyeAt[0],v-eyeAt[1]),0,.035)+3*bell(h,.57,.05)}return y<.7?2.2:1}},
 ...[-1,1].map(s=>({name:s<0?'earL':'earR',set:0,f:ears(s),b:s<0?b(.96,1.86,-.13,1.16,2.14,-.01):b(.96,1.86,.01,1.16,2.14,.13),step:.0034,n:[900,300,90],slot:'Coat'})),
 ...[-1,1].map(s=>{const [x,y]=headAt(eyeAt[0],eyeAt[1]);return{name:'eye',set:0,f:(a,b_,c)=>ball(a,b_,c,x,y,eyeAt[2]*s-.001*s,eyeSize),b:b(x-.03,y-.03,s*eyeAt[2]-.03,x+.03,y+.03,s*eyeAt[2]+.03),step:.005,n:[300,90,30],slot:'Eye'}}),
 ...[[0,fore,fz],[0,fore,fz],[1,hind,hz],[1,hind,hz]].map(([,l,z0],i)=>{const s=i&1?1:-1,f=hoof(l.hoof[0],z0);return{name:'hoof'+i,set:0,f:(x,y,z)=>z*s>0?f(x,y,z):1,b:b(l.hoof[0]-.09,-.01,s>0?z0-.09:-z0-.09,l.hoof[0]+.12,.12,s>0?z0+.09:-z0+.09),step:.0058,n:[420,150,50],slot:'Hoof'}}),
 {name:'mane',set:0,f:mane,b:b(.40,1.30,-.05,1.14,2.02,.20),step:.0066,n:[5200,1100,260],slot:'Hair'},
 {name:'head',set:0,f:forelock,b:b(1.02,1.72,-.06,1.25,2.04,.06),step:.0048,n:[1000,260,70],slot:'Hair'},
 {name:'tail',set:0,f:tail,b:b(-1.10,.38,-.13,-.76,1.56,.13),step:.0085,n:[3400,800,200],slot:'Tail'},
 {name:'spine',set:1,f:numnahCut,b:b(-.30,1.06,-.36,.44,1.68,.36),step:.0075,n:[3000,900,260],slot:'Cloth'},
 {name:'spine',set:1,f:flap,b:b(-.12,1.02,-.37,.46,1.56,.37),step:.0070,n:[2400,700,200],slot:'Leather'},
 {name:'chest',set:1,f:seat,b:b(-.24,1.44,-.19,.27,1.68,.19),step:.0070,n:[2000,600,160],slot:'Leather'},
 {name:'spine',set:1,f:girth,b:b(.16,.76,-.33,.31,1.19,.33),step:.0070,n:[1000,300,90],slot:'Leather'},
 ...[-1,1].map(s=>({name:'chest',set:2,f:leatherStrap(s),b:s<0?b(.16,1.0,-.37,.24,1.41,-.25):b(.16,1.0,.25,.24,1.41,.37),step:.0036,n:[240,90,30],slot:'Leather'})),
 ...[-1,1].map(s=>({name:'chest',set:2,f:iron(s),b:s<0?b(.15,.93,-.43,.23,1.10,-.26):b(.15,.93,.26,.23,1.10,.43),step:.0042,n:[520,160,50],slot:'Metal'})),
 ...[-1,1].map(s=>({name:'chest',set:2,f:tread(s),b:s<0?b(.15,.95,-.42,.23,.99,-.28):b(.15,.95,.28,.23,.99,.42),step:.0050,n:[120,40,16],slot:'Metal'})),
 ...bridle.map((f,i)=>({name:i===3?'mane':'head',set:1,f,b:b(.90,1.34,-.16,1.50,2.06,.16),step:.0040,n:[1100,300,80],slot:'Leather'})),
 ...[-1,1].map(s=>({name:'head',set:1,f:ring(s),b:s<0?b(1.24,1.42,-.085,1.38,1.54,-.045):b(1.24,1.42,.045,1.38,1.54,.085),step:.0034,n:[300,90,0],slot:'Metal'})),
]
