// Things in the hand and on the back.
import {clamp,mix,ramp,bell,join,both,cut,ball,egg,rod,box,curve,section,noise,crease} from './clay.mjs'
import {joints,inArm,top,neck} from './body.mjs'
import {eye,eyeSize} from './head.mjs'
import {skull} from './hair.mjs'
const {abs,max,min,sqrt,hypot}=Math
const o=[0,0]
// f is given in the hand: along the fingers from the wrist, towards the thumb, and out of the back of the hand.
export const held=(side,f)=>w=>(x,y,z)=>{if(z*side<0)return .3;inArm(y,abs(z),w,o);const g=w?1.10:1.26;return f((o[0]-.540)*(w?.955:1)/g,x/g,o[1]/g)*g}
export const place=(w,side,q)=>{const r=q.map(v=>v*1.26);const h=joints[w].hand;return[[h[0]-r[0],h[1]-r[1],(side>0?h[2]:-h[2])-r[2]],[h[0]+r[0],h[1]+r[1]*.5,(side>0?h[2]:-h[2])+r[2]]]}
export const kit={
 Phone:w=>[{f:held(1,(u,a,b)=>box(u,a,b,.088,.004,-.026,.076,.037,.0045,.004))(w),b:place(w,1,[.10,.20,.14]),step:.0024,n:[200,70,24,0],slot:'Prop'},{f:held(1,(u,a,b)=>box(u,a,b,.088,.004,-.0308,.071,.033,.0008))(w),b:place(w,1,[.10,.20,.14]),step:.0020,n:[60,30,12,0],slot:'Screen'}],
 Cup:w=>[{f:held(1,(u,a,b)=>{const r=hypot(u-.088,b+.046);return max(r-(.034+a*.09),abs(a-.012)-.052)-.001})(w),b:place(w,1,[.12,.20,.16]),step:.0026,n:[260,90,24,0],slot:'White'},{f:held(1,(u,a,b)=>{const r=hypot(u-.088,b+.046);return max(r-.0405,abs(a-.067)-.006)-.001})(w),b:place(w,1,[.12,.20,.16]),step:.0024,n:[160,60,0,0],slot:'Prop'}],
 Broom:w=>[{f:held(1,(u,a,b)=>rod(u,a,b,[.082,-.95,-.020],[.082,.55,-.020],.0125))(w),b:place(w,1,[1.0,.22,.16]).map((p,i)=>i?[.60,p[1],p[2]]:p),step:.0046,n:[160,60,24,8],slot:'Trim'},{f:held(1,(u,a,b)=>max(box(u,a,b,.082,-.985,-.020,.17,.060,.032,.004),-9))(w),b:place(w,1,[1.1,.30,.22]).map((p,i)=>i?[-.85,p[1],p[2]]:p),step:.0050,n:[120,60,24,12],slot:'Prop'}],
 Clip:w=>[{f:held(-1,(u,a,b)=>box(u,a,b,.115,.045,-.034,.150,.108,.0030,.002))(w),b:place(w,-1,[.20,.32,.22]),step:.0036,n:[120,50,20,12],slot:'Trim'},{f:held(-1,(u,a,b)=>box(u,a,b,.120,.045,-.0385,.135,.096,.0010))(w),b:place(w,-1,[.20,.32,.22]),step:.0036,n:[60,30,12,0],slot:'White'}],
 Shopping:w=>[{f:held(-1,(u,a,b)=>{const q=u-.235,e=.0045*(noise(u*22,a*22,b*22));return min(box(u,a,b,.250,0,-.012,.155,.135-.012*ramp(.2,.1,u),.058,.012)-e,rod(u,abs(a),b,[.082,.012,-.012],[.115,.060,-.012],.0040),0*q+9)})(w),b:place(w,-1,[.20,.48,.26]),step:.0050,n:[500,180,60,24],slot:'Trim'}],
 MedBag:w=>[{f:held(-1,(u,a,b)=>min(box(u,a,b,.235,0,-.010,.110,.190,.085,.030),box(u,a,b,.235,0,.078,.070,.120,.014,.008),max(abs(hypot(u-.125,a*.55)-.040)-.007,abs(b+.010)-.012,u-.13)))(w),b:place(w,-1,[.24,.42,.28]),step:.0050,n:[600,200,70,24],slot:'Trim'}],
 Hose:w=>[{f:held(1,(u,a,b)=>min(rod(u,a,b,[.082,-.34,-.020],[.082,.10,-.020],.026),rod(u,a,b,[.082,.10,-.020],[.082,.30,-.020],.030,.018),max(rod(u,a,b,[.082,.30,-.020],[.082,.34,-.020],.026),-rod(u,a,b,[.082,.30,-.020],[.082,.40,-.020],.017))))(w),b:place(w,1,[.42,.22,.18]),step:.0042,n:[500,180,60,24],slot:'Prop'}],
 Bag:w=>{const t=top(w,{hem:.86,ease:[.034,.038,.036],sleeve:0,fold:0,seed:1,neckGap:.012,drape:.6});return[{f:(x,y,z)=>{const g=.0040*crease(x*18,y*18,z*18);return min(box(x,y,z,-.005,.945,.248,.150,.105,.046,.026)-g,box(x,y,z,-.005,1.005,.296,.146,.046,.006,.005))},b:[[-.18,.82,.17],[.17,1.07,.32]],step:.0044,n:[700,240,80,30],slot:'Trim'},
   {f:(x,y,z)=>{const p=(y-1.03)*.52-(-z+.21)*.854;return max(abs(t(x,y,z))-.0035,abs(p)-.014,1.02-y)},b:[[-.20,1.00,-.24],[.20,1.52,.25]],step:.0036,n:[420,150,50,0],slot:'Trim'}]},
 Rucksack:w=>{const t=top(w,{hem:.90,ease:[.030,.036,.034],sleeve:0,fold:0,seed:1,neckGap:.014,drape:.6}),bx=-.150+w*.012;return[{f:(x,y,z)=>{const s=abs(z);let d=box(x,y,z,bx-.075,1.225,0,.075,.215,.145,.060)-.0030*crease(x*14,y*14,z*14);d=min(d,box(x,y,z,bx-.150,1.130,0,.028,.095,.108,.024));d+=.0025*bell(y-1.345,0,.004)*ramp(.02,-.02,x-bx+.02);return min(d,max(abs(hypot(x-bx+.02,(z)*.8)-.030)-.006,abs(y-1.445)-.012))},b:[[-.35,.98,-.18],[-.05,1.48,.18]],step:.0050,n:[1100,360,120,40],slot:'Trim'},
   {f:(x,y,z)=>{const s=abs(z);return max(abs(t(x,y,z))-.005,abs(s-.098+.020*ramp(1.30,1.44,y))-.021,1.09-y)},b:[[-.22,1.07,-.16],[.21,1.52,.16]],step:.0040,n:[700,240,70,20],slot:'Trim'}]},
 // Seen in the hand: a wire basket with something in it, a paper, and a sandwich.
 Basket:w=>[{f:held(-1,(u,a,b)=>{const t=1+max(0,.30-u)*.35,p=abs(a)/t,q=abs(b+.012)/t,wall=max(p-.150,q-.095),shell=max(abs(wall)-.0045,.165-u,u-.300);let d=min(shell,max(wall,abs(u-.297)-.005),max(abs(wall)-.010,abs(u-.165)-.010));return min(d,rod(u,abs(a),b,[.082,.055,-.012],[.165,.150,-.012],.0065),rod(u,a,b,[.082,-.056,-.012],[.082,.056,-.012],.0110))})(w),b:place(w,-1,[.30,.44,.30]),step:.0055,n:[700,260,90,30],slot:'Trim'},
  {f:held(-1,(u,a,b)=>min(box(u,a,b,.215,.060,-.030,.075,.045,.032,.008),egg(u,a,b,.240,-.050,.018,.050,.050,.050)))(w),b:place(w,-1,[.30,.44,.30]),step:.0055,n:[180,80,30,0],slot:'White'}],
 Paper:w=>[{f:held(-1,(u,a,b)=>{const open=abs(b+.150)*.35;return max(abs(a-.040-open)-.0035,abs(u-.100)-.150,abs(b+.150)-.185)})(w),b:place(w,-1,[.42,.34,.42]),step:.0050,n:[120,60,24,8],slot:'White'}],
 Snack:w=>[{f:held(1,(u,a,b)=>max(egg(u,a,b,.090,.022,-.030,.042,.058,.030),-9))(w),b:place(w,1,[.14,.14,.14]),step:.0040,n:[140,60,16,0],slot:'White'}],
 // A rescue saw: a hand on the grip behind, the other on the bar over the top, the disc out in front.
 Saw:w=>{const b=place(w,1,[.24,.76,.40]),h=f=>held(1,f)(w);return[
  {f:h((u,a,b)=>min(box(u,a,b,.245,-.030,-.020,.085,.062,.056,.018),box(u,a,b,.245,.040,-.020,.050,.018,.040,.010),box(u,a,b,.430,-.040,.020,.130,.020,.010,.006))),b,step:.0050,n:[900,300,90,30],slot:'Trim'},
  {f:h((u,a,b)=>min(rod(u,a,b,[.082,-.070,-.020],[.082,.060,-.020],.0150),rod(u,a,b,[.082,.060,-.020],[.175,.030,-.020],.0140),rod(u,a,b,[.082,-.070,-.020],[.175,-.055,-.020],.0140),rod(u,a,abs(b+.020),[.225,.020,.066],[.225,.105,.066],.0085),rod(u,a,b,[.225,.105,-.086],[.225,.105,.046],.0120),max(hypot(u-.555,a+.040)-.128,abs(b-.012)-.020,-(a+.040)-.010))),b,step:.0046,n:[1300,420,120,40],slot:'Prop'},
  {f:h((u,a,b)=>max(hypot(u-.555,a+.040)-.118,abs(b-.012)-.0036)),b,step:.0040,n:[420,160,60,24],slot:'White'}]},
 // On the right shoulder, the eyepiece at the eye.
 Camera:()=>{const b=[[-.24,1.36,.06],[.42,1.76,.36]],z0=.215;return[
  {f:(x,y,z)=>min(box(x,y,z,.010,1.560,z0,.165,.068,.048,.012),box(x,y,z,-.190,1.560,z0,.040,.056,.040,.010),box(x,y,z,.02,1.655,z0,.085,.010,.014,.006),rod(x,y,z,[-.045,1.625,z0],[-.045,1.655,z0],.008),rod(x,y,z,[.085,1.625,z0],[.085,1.655,z0],.008),rod(x,y,z,[.10,1.660,z0-.045],[.31,1.660,z0-.045],.0155),rod(x,y,z,[.12,1.600,z0-.050],[.150,1.615,z0-.095],.018),rod(x,y,z,[.17,1.565,z0],[.300,1.565,z0],.047,.052)),b,step:.0052,n:[1700,540,160,50],slot:'Prop'},
  {f:(x,y,z)=>max(hypot(y-1.565,z-z0)-.040,abs(x-.352)-.003),b,step:.0046,n:[120,60,20,0],slot:'Screen'},
  {f:(x,y,z)=>max(box(x,y,z,.010,1.560,z0,.110,.030,.0500,.003)),b,step:.0046,n:[120,60,24,12],slot:'White'}]},
 Mic:w=>{const b=place(w,1,[.16,.36,.16]);return[
  {f:held(1,(u,a,b)=>min(rod(u,a,b,[.082,-.090,-.020],[.082,.085,-.020],.0135),egg(u,a,b,.082,.135,-.020,.026,.032,.026)))(w),b,step:.0036,n:[420,150,50,16],slot:'Prop'},
  {f:held(1,(u,a,b)=>box(u,a,b,.082,.078,-.020,.028,.022,.028,.004))(w),b,step:.0036,n:[120,60,24,12],slot:'White'}]},
 // Round the shoulders and down past the hips, held shut at the front.
 Foil:w=>{const s=w?.94:1,t=curve([[.50,.245,.215,.330],[.70,.225,.200,.325],[.90,.215,.190,.318],[1.10,.215,.185,.305],[1.25,.200,.180,.285],[1.36,.165,.160,.240],[1.43,.120,.128,.160],[1.48,.088,.098,.098],[1.52,.080,.092,.090]],240)
  const f=(x,y,z)=>{const a=Math.atan2(z,x+.01),hem=.60+.045*noise(a*2.2,3,7),k=.010*noise(a*5,y*7,1)+.007*(crease(a*6+y*5,y*13,5)-.3)+.0045*(crease(a*13,y*26,9)-.3),d=section(x+.012,z,t.at(y,0)*s,t.at(y,1)*s,t.at(y,2)*s,2.3)-k,open=x>0?abs(z+.012)-(.010+.16*max(0,1.20-y)*(1.20-y)):9;return max((abs(d)-.0082)*.8,hem-y,y-1.500-.02*noise(a*3,1,1),-open)}
  return[{f,b:[[-.30,.50,-.40],[.30,1.56,.40]],step:.0068,n:[3400,1100,340,110],slot:'Foil'}]},
 // A dressing round the head, thicker over one temple.
 Bandage:()=>[{f:(x,y,z)=>{const e=skull(x,y,z)-.024-.0012*Math.sin((y+z*.20)*420),m=y-1.722-z*.16-.10*x,pad=.010*ramp(.05,.02,hypot(x-.045,y-1.725,z-.070));return max(e-pad,-(e+.030),abs(m)-.0235)},b:[[-.160,1.62,-.125],[.140,1.83,.125]],step:.0032,n:[700,240,80,30],slot:'White'}],
 Specs:()=>[{f:(x,y,z)=>{const s=abs(z),px=.1245-.9*max(0,s-.045)**1.5,r=hypot((y-eye[1])*1.10,s-eye[2]-.001);let d=max(abs(r-.0390)-.0036,abs(x-px)-.0036);d=min(d,max(abs(y-eye[1]-.010)-.0036,s-.0110,abs(x-.1230)-.0036));return min(d,rod(x,y,s,[.1140,eye[1]+.010,.0840],[.0040,eye[1]+.008,.1190],.0034),rod(x,y,s,[.0040,eye[1]+.008,.1190],[-.030,eye[1]-.010,.1190],.0034))},b:[[-.045,1.63,-.135],[.140,1.77,.135]],step:.0024,n:[700,260,60,0],slot:'Prop'}],
}
