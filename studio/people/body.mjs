// Bodies and what they wear. Everyone stands with their arms a little way out,
// 1.75 m tall. x is forward, y up, z to one side; most of it is the same on both
// sides. Clothes are cut from the body they go over, so they always fit it.
import {clamp,mix,ramp,bell,join,both,cut,ball,egg,rod,box,curve,section,noise,crease} from './clay.mjs'
import {eye} from './head.mjs'
const {abs,max,min,sqrt,sin,cos,atan2,PI,pow}=Math
export const spread=.42,sa=sin(spread),ca=cos(spread)
// Joints, for a man and a woman.
export const joints=[0,1].map(w=>{const S=w?[-.008,1.416,.158]:[-.008,1.424,.176],k=w?.955:1,down=u=>[0,S[1]-ca*u,S[2]+sa*u],E=down(.285*k),W=down(.540*k),N=down((.540+.112)*k)
 return{pelvis:[0,.965,0],waist:[-.004,1.06,0],chest:[-.006,1.20,0],neck:[-.016,1.480,0],head:[-.006,1.545,0],arm:S,fore:[-.006,E[1],E[2]],hand:[0,W[1],W[2]],fingers:[.002,N[1],N[2]],thigh:[0,.915,w?.086:.088],shin:[.008,.490,.097],foot:[-.012,.080,.104],toe:[.118,.022,.107],lids:[eye[0],eye[1],0],clavicle:[.010,1.436,.030]}})
// Along the arm, forward of it, and outward from it.
export const inArm=(y,s,w,o)=>{const S=joints[w].arm,k=w?.955:1,p=s-S[2],q=S[1]-y;o[0]=(p*sa+q*ca)/k;o[1]=p*ca-q*sa;return o}
const T=[0,1].map(w=>curve(w?[[.80,0,.055,.080,.150],[.86,.0,.078,.106,.160],[.92,0,.098,.122,.174],[.98,0,.100,.110,.166],[1.04,0,.095,.092,.146],[1.10,0,.092,.085,.131],[1.18,0,.098,.089,.136],[1.26,0,.104,.097,.147],[1.33,-.002,.099,.101,.152],[1.385,-.006,.085,.097,.146],[1.425,-.012,.070,.084,.108],[1.455,-.016,.058,.068,.070],[1.49,-.013,.048,.056,.050]]
 :[[.80,0,.055,.075,.146],[.86,0,.078,.100,.154],[.92,0,.096,.118,.166],[.98,0,.103,.110,.164],[1.04,0,.103,.097,.152],[1.10,0,.103,.093,.146],[1.18,0,.108,.099,.153],[1.26,0,.114,.107,.166],[1.33,-.002,.111,.111,.172],[1.39,-.006,.095,.105,.164],[1.43,-.012,.078,.091,.126],[1.46,-.016,.065,.074,.081],[1.49,-.014,.053,.060,.057]],400))
const A=[0,1].map(w=>curve([[-.05,0,-.026,.016,.016,.010],[-.02,-.002,-.016,.036,.036,.022],[.02,-.003,-.006,.052,.052,.043],[.06,-.002,-.001,.055,.055,.049],[.12,.002,0,.0505,.0510,.0440],[.20,.003,0,.0455,.0445,.0390],[.265,0,0,.0410,.0420,.0385],[.30,-.001,0,.0425,.0405,.0405],[.345,.002,.001,.0460,.0400,.0430],[.42,.003,.001,.0395,.0350,.0375],[.50,.002,0,.0315,.0280,.0300],[.545,.001,0,.0290,.0265,.0235],[.58,.001,0,.0300,.0280,.0200]].map(r=>w?[r[0],r[1],r[2],r[3]*.86,r[4]*.86,r[5]*.86]:r),300))
const L=[0,1].map(w=>curve([[.02,-.012,.104,.036,.044,.030],[.08,-.012,.104,.0350,.0400,.0320],[.13,-.010,.1035,.0345,.0375,.0325],[.19,-.009,.103,.0365,.0430,.0370],[.27,-.009,.102,.0440,.0570,.0480],[.345,-.008,.101,.0480,.0660,.0540],[.42,-.001,.099,.0480,.0590,.0515],[.475,.008,.097,.0530,.0510,.0515],[.51,.010,.0965,.0555,.0500,.0520],[.56,.008,.096,.0570,.0560,.0540],[.64,.007,.094,.0660,.0660,.0620],[.74,.005,.091,.0780,.0790,.0725],[.82,.003,.088,.0860,.0910,.0810],[.90,0,.085,.0900,.1000,.0840],[.96,0,.080,.0900,.1000,.0820]].map(r=>w&&r[0]>.5?[r[0],r[1],r[2],r[3]*1.03,r[4]*1.03,r[5]*1.05]:w?[r[0],r[1],r[2],r[3]*.92,r[4]*.93,r[5]*.92]:r),400))
const o=[0,0]
export const torso=(x,y,z,w)=>{const t=T[w],s=abs(z);let d=section(x-t.at(y,0),z,t.at(y,1),t.at(y,2),t.at(y,3),2.2);d=max(d,y-1.492,.80-y)
 d=w?join(d,egg(x,y,s,.074,1.268,.066,.052,.056,.058),.030):join(d,egg(x,y,s,.066,1.318,.074,.046,.050,.072),.045)
 d=join(d,rod(x,y,s,[-.018,w?1.418:1.424,.050],[-.010,w?1.384:1.391,w?.150:.166],.040,.050-w*.006),.060)
 d=join(d,egg(x,y,s,-.066,.905,.074,.062+w*.003,.078,.076),.040);d=join(d,egg(x,y,s,-.078,1.325,.080,.034,.080,.066),.045);return d}
export const arm=(x,y,z,w,from=-.05,to=.58)=>{const a=A[w];inArm(y,abs(z),w,o);const u=o[0];return max(section(x+.008-a.at(u,0),o[1]-a.at(u,1),a.at(u,2),a.at(u,3),a.at(u,4)),from-u,u-to)}
export const leg=(x,y,z,w,from=.02,to=.96)=>{const l=L[w];return max(section(x-l.at(y,0),abs(z)-l.at(y,1),l.at(y,2),l.at(y,3),l.at(y,4)),from-y,y-to)}
const necks=[0,1].map(w=>curve([[1.38,-.022,.085,.088,.130],[1.43,-.022,.076,.082,.106],[1.455,-.019,.066,.070,.080],[1.480,-.013,.058,.062,.0615],[1.505,-.008,.0520,.059,.0545],[1.56,-.005,.0500,.059,.0530]].map(r=>w?[r[0],r[1],r[2]*.87,r[3]*.87,r[4]*.87]:r),200))
export const neck=(x,y,z,w)=>section(x-necks[w].at(y,0),z,necks[w].at(y,1),necks[w].at(y,2),necks[w].at(y,3),2.1)
export const collarLine=x=>1.4660-.25*(x+.012) // where a round neck sits: low in front, high behind
// ---- Folds --------------------------------------------------------------------
const sleeveFold=(u,a,b,seed)=>{const t=atan2(b,a),c=cos(t),n=sin(t);return(crease(u*30+c*1.1+seed,c*1.1,n*1.1)-.35)*(.9*bell(u,.290,.060)+.55*bell(u,.47,.06)+.30*bell(u,.13,.08)+.10)}
const bodyFold=(x,y,z,hem,seed)=>{const s=abs(z);return(crease(y*13-s*9+seed,z*7,x*7)-.35)*(.55*bell(y,1.11,.075)+.55*bell(y,1.32,.06)*ramp(.07,.13,s)+.12)+(crease(z*15+seed,y*3.2,x*15)-.35)*.50*ramp(hem+.20,hem+.03,y)}
const legFold=(x,y,s,seed,hem)=>{const t=atan2(s-.095,x),c=cos(t),n=sin(t);return(crease(y*24+c*1.3+seed,c*1.2,n*1.2)-.35)*(.70*bell(y,.505,.055)+1.15*ramp(hem+.16,hem+.02,y)+.10)+(crease(y*14-s*16+seed,x*8,s*6)-.35)*.8*bell(y,.85,.07)*ramp(-.02,.07,x)+(crease(y*11+s*10,x*8,s*8+seed)-.35)*.5*bell(y,.79,.07)*ramp(.02,-.05,x)}
// ---- Tops ---------------------------------------------------------------------
// ease: how far it stands off the body at the chest, the waist and the hem.
function top(w,{hem=.94,ease=[.012,.018,.018],sleeve=.550,sleeveEase=.010,fold=.0038,flare=0,rib=0,seed=1,neckGap=.004,drape=.6}){
 const sleeves=sleeve>0,sw=w?.955:1
 return(x,y,z)=>{
  const s=abs(z),e=y>1.10?mix(ease[1],ease[0],ramp(1.10,1.26,y)):mix(ease[2],ease[1],ramp(hem,1.10,y))
  let d=torso(x,y,z,w)-e
  // Cloth falls straight from the chest and the seat; it does not cling to the small of the back.
  const q=ramp(1.30,1.18,y),hang=section(x+.004,z,(w?.118:.114)+e*.4+flare*ramp(1.0,hem,y),(w?.106:.108)+e*.4+flare*ramp(1.0,hem,y),(w?.148:.156)+e*.6+flare*ramp(1.0,hem,y),2.3)
  if(q>0)d=mix(d,join(d,max(hang,y-1.30),.03),q*drape)
  if(fold)d-=.75*fold*bodyFold(x*.6,y*.6+.45,z*.6,hem*.6+.45,seed)
  if(rib){const r=ramp(hem+.062,hem+.050,y);if(r>0)d=mix(d,torso(x,y,z,w)-e*.80+.0009*cos(atan2(z,x)*70),r)}
  d=max(d,hem-y)
  const cavity=torso(x,y,z,w)-e*.35;d=cut(d,max(cavity,y-hem-.03),.003)
  // The hole for the neck.
  const h=collarLine(x);d=both(d,y-h+.001,.004);d=cut(d,max(neck(x,y,z,w)-neckGap,h-.03-y),.003)
  if(sleeves){inArm(y,s,w,o);const u=o[0],b=o[1],a=x+.008,Q=A[w];if(u<sleeve+.03&&u>-.09){
   const loose=.0045+sleeveEase*(sleeve<.4?mix(1,1.7,ramp(.06,sleeve,u)):mix(1.15,rib?1.2:.9,ramp(.1,.5,u)));let g=section(a-Q.at(u,0),b-Q.at(u,1),Q.at(u,2),Q.at(u,3),Q.at(u,4))-loose
   if(fold)g-=fold*.8*sleeveFold(u,a*.7,b*.7,seed+(z>0?7:0))
   if(rib&&sleeve>.4){const r=ramp(sleeve-.060,sleeve-.048,u);if(r>0)g=mix(g,section(a-Q.at(u,0),b-Q.at(u,1),Q.at(u,2),Q.at(u,3),Q.at(u,4))-.0055,r)}
   g=max(g,u-sleeve);g=cut(g,max(section(a-Q.at(u,0),b-Q.at(u,1),Q.at(u,2),Q.at(u,3),Q.at(u,4))-loose*.35,sleeve-.022-u),.002)
   d=join(d,max(g,-.05-u),.030)}}
  return d}
}
const band=(x,y,z,w,gap,thick,low,high)=>{const h=collarLine(x);return max(abs(neck(x,y,z,w)-gap)-thick,h+low-y,y-h-high)}
const crew=w=>(x,y,z)=>band(x,y,z,w,.0075,.0056,-.014,.009)-.0008
const stand=(w,high=.034,gap=.009,thick=.0042)=>(x,y,z)=>max(band(x,y,z,w,gap,thick,-.012,high),x>0?.0015-abs(z):-1)-.0008
const shirtCollar=(w,gap=.0055)=>(x,y,z)=>{const h=collarLine(x),n=neck(x,y,z,w),f=ramp(-.02,.055,x),up=h+.024-y,open=x>0?abs(z):9
 const a=max(abs(n-gap)-.0022,h-.010-y,y-h-.024,.003-open),out=gap+.0045+max(0,up)*(.30+.20*f),b=max(abs(n-out)-.0022,y-h-.0245,h-.006-.024*f-y,.0035+max(0,up)*.62*f-open);return min(a,b)-.0004}
const both2=(a,b)=>(x,y,z)=>min(a(x,y,z),b(x,y,z))
// Something laid over another layer, only as thick as said, where the mask allows.
const over=(base,thick,mask)=>(x,y,z)=>max(base(x,y,z)-thick,mask(x,y,z))
const TB=[[-.19,.80,-.50],[.20,1.53,.50]] // room for a top with sleeves
const wide=(lo,hi)=>[[-.20,lo,-.26],[.21,hi,.26]]
const near=(lo,hi)=>[[-.21,lo,-.22],[.21,hi,.22]]
const collarBox=[[-.135,1.405,-.125],[.105,1.535,.125]]
// The turned-back front of a jacket: one thick smooth flap with a notch under the collar.
const lapel=(t,s,y,g,l,low)=>{let m=both(s-g-l,low-y,.012);m=both(m,g-.004-s,.004);m=both(m,y-1.452+(s-.05)*.35,.006);m=cut(m,max(abs(y-1.378-(s-g)*.20)-.0055,g+.030-s),.003);return both(max(t-.0100,-(t+.002)),m,.0050)}
// Each piece: parts of {f, bounds, step, tris at the four distances, slot}
export const tops={
 Tee:w=>{const s={hem:.955,ease:[.010,.016,.018],sleeve:.175,sleeveEase:.012,fold:.0034,seed:3,neckGap:.009};return[{f:top(w,s),b:[[-.18,.92,-.36],[.19,1.50,.36]],step:.0042,n:[2600,900,300,90],slot:'Top'},{f:crew(w),b:collarBox,step:.0022,n:[420,140,0,0],slot:'Top'}]},
 Jumper:w=>[{f:top(w,{hem:.920,ease:[.014,.022,.020],sleeve:.552,sleeveEase:.010,fold:.0046,rib:1,seed:11}),b:TB,step:.0044,n:[4200,1300,420,130],slot:'Top'},{f:crew(w),b:collarBox,step:.0022,n:[420,140,0,0],slot:'Top'}],
 Shirt:w=>[{f:top(w,{hem:.930,ease:[.009,.017,.015],sleeve:.556,sleeveEase:.010,fold:.0040,seed:23}),b:TB,step:.0044,n:[4200,1300,420,130],slot:'Top'},{f:shirtCollar(w),b:collarBox,step:.0018,n:[900,260,60,0],slot:'Top'},
  {f:over(top(w,{hem:.932,ease:[.009,.017,.015],sleeve:0,fold:.0040,seed:23}),.0022,(x,y,z)=>max(abs(z)-.015,-x,y-collarLine(x)-.002,.934-y)),b:[[.03,.92,-.03],[.19,1.49,.03]],step:.0022,n:[260,70,0,0],slot:'Top'}],
 Hoodie:w=>{const t=top(w,{hem:.925,ease:[.022,.030,.026],sleeve:.556,sleeveEase:.019,fold:.0056,rib:1,seed:31,neckGap:.010});return[{f:(x,y,z)=>{let d=t(x,y,z);if(x>0&&y>.97&&y<1.14){const s=abs(z),m=max(s-.125+max(0,y-1.02)*.42,.982-y,y-1.115);d=min(d,max(t(x,y,z)-.0045,m))}return d},b:TB,step:.0046,n:[4300,1300,430,130],slot:'Top'},
  {f:(x,y,z)=>{const h=collarLine(x),n=neck(x,y,z,w),k=ramp(.06,-.08,x);let d=sqrt((n-.018-.010*k)**2+((y-h-.006-.010*k)*.62)**2)-(.0125+.0115*k);d=join(d,egg(x,y,z,-.128,1.405,0,.030,.068,.082),.045);return max(d-.0018*crease(x*30,y*26,z*30),x>.03?.004-abs(z):-1)},b:[[-.19,1.31,-.15],[.12,1.56,.15]],step:.0030,n:[1100,360,110,0],slot:'Top'},
  {f:(x,y,z)=>{const s=abs(z);return rod(x,y,s,[.074,1.440,.022],[.137,1.335-.02*(z>0?1:0),.030],.0024,.0026)},b:[[.05,1.29,-.05],[.16,1.46,.05]],step:.0014,n:[180,0,0,0],slot:'White'}]},
 Blazer:w=>{const base={hem:.855,ease:[.022,.024,.026],sleeve:.542,sleeveEase:.015,fold:.0026,flare:.006,seed:41,neckGap:.012,drape:.75},t=top(w,base),in_=top(w,{hem:.90,ease:[.010,.013,.013],sleeve:0,fold:.0026,seed:43})
  const gap=y=>y<1.085?.004+(1.085-y)*.20:.004+(y-1.085)*.150,lap=y=>.016+(y-1.085)*.165
  return[{f:(x,y,z)=>{let d=t(x,y,z);const s=abs(z);if(x>0){const g=gap(y),l=min(.056,lap(y));d=cut(d,max(s-g,-x,y-1.50),.0015)
     const px=max(abs(s-.108)-.062,abs(y-1.018-(s-.108)*.10)-.0075);d=min(d,max(t(x,y,z)-.0030,px))}return d},b:[[-.20,.83,-.50],[.21,1.52,.50]],step:.0040,n:[4600,1300,420,130],slot:'Top'},
   {f:(x,y,z)=>{const s=abs(z),g=gap(y),l=min(.060,lap(y));return lapel(t(x,y,z),s,y,g,l,1.10)},b:[[.02,1.08,-.20],[.21,1.50,.20]],step:.0030,n:[760,240,70,0],slot:'Top'},
   {f:(x,y,z)=>{const h=collarLine(x),n=neck(x,y,z,w),f=ramp(-.02,.06,x);return max(abs(n-.0135-max(0,h+.020-y)*.42)-.0048,y-h-.020,h-.016-.012*f-y,x>0?gap(y)+.002-abs(z):-1)-.0004},b:collarBox,step:.0022,n:[520,160,40,0],slot:'Top'},
   {f:(x,y,z)=>max(in_(x,y,z),-x+.01,abs(z)-.085),b:[[0,.90,-.10],[.18,1.50,.10]],step:.0040,n:[420,140,50,16],slot:'Shirt'},{f:shirtCollar(w,.0050),b:collarBox,step:.0018,n:[800,220,60,0],slot:'Shirt'}]},
 Jacket:w=>{const t=top(w,{hem:.935,ease:[.024,.034,.026],sleeve:.556,sleeveEase:.020,fold:.0052,rib:1,seed:53,neckGap:.012});return[{f:(x,y,z)=>{let d=t(x,y,z);const s=abs(z);if(x>0){d+=.0022*bell(s,0,.0035);const a=(s-.100)*.8+(y-1.06)*.55;d+=.0024*bell((s-.100)*.55-(y-1.06)*.83,0,.0035)*ramp(.062,.052,abs(a))}return d},b:TB,step:.0044,n:[4400,1300,430,130],slot:'Top'},{f:stand(w),b:[[-.14,1.40,-.13],[.11,1.55,.13]],step:.0022,n:[560,180,50,0],slot:'Top'},
   {f:over(t,.0010,(x,y,z)=>max(abs(z)-.0026,-x,.95-y,y-1.50)),b:[[.03,.93,-.01],[.20,1.51,.01]],step:.0014,n:[180,0,0,0],slot:'Trim'}]},
 Puffer:w=>{const t=top(w,{hem:.915,ease:[.026,.036,.030],sleeve:.556,sleeveEase:.024,fold:.0016,seed:61,neckGap:.014});return[{f:(x,y,z)=>{const s=abs(z);inArm(y,s,w,o);const onArm=o[0]>.05&&s>.17&&torso(x,y,z,w)>.018+(y<1.33?0:.02),q=onArm?o[0]:y,p=abs((q/.062+.35)%1-.5)*2;let d=t(x,y,z)-.0135*sqrt(max(0,1-p*p))+.002-.0022*noise(x*42,y*42,z*42);if(x>0&&!onArm)d+=.006*bell(s,0,.006);return d},b:[[-.21,.88,-.51],[.22,1.52,.51]],step:.0044,n:[5200,1500,460,140],slot:'Top'},
   {f:(x,y,z)=>stand(w,.044,.015,.0085)(x,y,z)-.002,b:[[-.15,1.39,-.14],[.12,1.56,.14]],step:.0026,n:[520,180,50,0],slot:'Top'}]},
 Coat:w=>{const t=top(w,{hem:.56,ease:[.026,.030,.030],sleeve:.552,sleeveEase:.018,fold:.0036,flare:.030,seed:71,neckGap:.013,drape:.85});const low=curve([[.54,.003,.165,.168,.206],[.70,.002,.158,.172,.204],[.86,.0,.148,.168,.198],[1.0,0,.138,.148,.182],[1.12,0,.130,.122,.166]],200)
  const f=(x,y,z)=>{const s=abs(z);let d=t(x,y,z);if(y<1.13&&s<.25){let g=section(x-low.at(y,0),z,low.at(y,1),low.at(y,2),low.at(y,3),2.35)-.007*(crease(z*13+4,y*2,x*13)-.3)*ramp(.98,.66,y);g=cut(max(g,.56-y),max(g+.010,y-.62),.002);d=mix(g,d,ramp(1.0,1.12,y))}
   if(x>0){d+=.0035*bell(z-.018,0,.0035)*ramp(1.40,1.36,y);const g=.006+(y-1.20)*.21,l=min(.060,.012+(y-1.20)*.26);if(y>1.20)d=cut(d,max(s-g,-x,y-1.50),.0015);const px=max(abs(s-.115)-.010-(1.02-y)*.02,abs(y-.985)-.075);d=min(d,max(t(x,y,z)-.0035,px))}return d}
  return[{f,b:[[-.21,.53,-.50],[.22,1.52,.50]],step:.0042,n:[4900,1400,450,140],slot:'Top'},{f:(x,y,z)=>{const s=abs(z);return lapel(t(x,y,z),s,y,.006+(y-1.20)*.21,min(.064,.016+(y-1.20)*.28),1.21)},b:[[.02,1.19,-.20],[.22,1.50,.20]],step:.0030,n:[700,220,60,0],slot:'Top'},{f:(x,y,z)=>{const h=collarLine(x),n=neck(x,y,z,w),fr=ramp(-.02,.06,x);return max(abs(n-.0150-max(0,h+.026-y)*.42)-.0034,y-h-.026,h-.020-.012*fr-y,x>0?.030+(y-1.40)*.2-abs(z):-1)-.0004},b:[[-.15,1.40,-.14],[.12,1.55,.14]],step:.0024,n:[520,160,40,0],slot:'Top'},
   {f:(x,y,z)=>max(top(w,{hem:1.1,ease:[.011,.013,.013],sleeve:0,fold:.003,seed:43})(x,y,z),-x+.01,abs(z)-.09,1.12-y),b:[[0,1.10,-.10],[.18,1.50,.10]],step:.0040,n:[300,100,30,10],slot:'Shirt'},{f:crew(w),b:collarBox,step:.0024,n:[300,100,0,0],slot:'Shirt'}]},
 Tunic:w=>{const t=top(w,{hem:.905,ease:[.014,.024,.024],sleeve:.190,sleeveEase:.014,fold:.0036,seed:83,flare:.006});return[{f:(x,y,z)=>{const s=abs(z);let d=t(x,y,z);if(x>0)d=cut(d,max(s-.002-(y-1.375)*.62,1.375-y,-x),.002);if(x>0){const px=max(abs(s-.095)-.045,abs(y-1.01)-.055);d=min(d,max(t(x,y,z)-.0030,px));d=min(d,max(t(x,y,z)-.0030,max(abs(z-.075)-.030,abs(y-1.285)-.036)))}return d},b:[[-.19,.88,-.36],[.20,1.50,.36]],step:.0042,n:[2800,950,320,100],slot:'Top'}]},
 Dress:w=>{const t=top(w,{hem:1.02,ease:[.007,.008,.012],sleeve:.10,sleeveEase:.010,fold:.0026,seed:97,neckGap:.022,drape:.2});const low=curve([[.50,.002,.172,.176,.215],[.66,.002,.154,.166,.202],[.82,0,.134,.154,.192],[.92,0,.120,.146,.190],[1.0,0,.112,.122,.174],[1.08,0,.106,.098,.146]],200)
  return[{f:(x,y,z)=>{let d=t(x,y,z);if(y<1.09){const a=atan2(z,x);let g=section(x-low.at(y,0),z,low.at(y,1),low.at(y,2),low.at(y,3),2.1)-.010*cos(a*9+sin(a*3))*ramp(.95,.55,y);g=cut(max(g,.51-y),max(g+.010,y-.60),.002);d=mix(g,d,ramp(.99,1.08,y))}return d},b:[[-.22,.48,-.32],[.22,1.50,.32]],step:.0036,n:[3200,1100,350,110],slot:'Top'}]},
 Bunker:w=>{const t=top(w,{hem:.80,ease:[.034,.044,.046],sleeve:.560,sleeveEase:.028,fold:.0070,flare:.012,seed:101,neckGap:.016,drape:.9});return[{f:(x,y,z)=>{const s=abs(z);let d=t(x,y,z);if(x>0){d=min(d,max(t(x,y,z)-.005,max(abs(z)-.022,.82-y)));const px=max(abs(s-.115)-.058,abs(y-.96)-.062);d=min(d,max(t(x,y,z)-.013,px)-.002)}return d},b:[[-.23,.77,-.52],[.24,1.52,.52]],step:.0046,n:[4600,1400,440,130],slot:'Top'},{f:(x,y,z)=>stand(w,.046,.017,.0060)(x,y,z)-.001,b:[[-.15,1.39,-.14],[.12,1.56,.14]],step:.0026,n:[420,150,40,0],slot:'Top'}]},
}
// ---- Worn over a top -------------------------------------------------------------
const bulk=w=>top(w,{hem:.90,ease:[.024,.030,.027],sleeve:0,fold:.0040,seed:53,neckGap:.016,drape:.6})
const armhole=(w,at=.150)=>(x,y,z)=>{const s=abs(z);return s-mix(at+.016*ramp(1.36,1.45,y),.30,ramp(1.33,1.17,y))}
export const layers={
 HiVis:w=>{const t=bulk(w),h=armhole(w,w?.150:.166);return[{f:(x,y,z)=>{const s=abs(z);let d=max(t(x,y,z)-.006,h(x,y,z),.905-y);if(x>0)d=cut(d,max(s-.0025-max(0,y-1.30)*.40,-x),.002);return d},b:[[-.21,.88,-.25],[.22,1.50,.25]],step:.0044,n:[2400,800,280,90],slot:'Shirt'}]},
 StabVest:w=>{const t=bulk(w),h=armhole(w,w?.138:.152);return[{f:(x,y,z)=>{const s=abs(z);let d=max(t(x,y,z)-.013,h(x,y,z),1.005-y,x>0?y-1.425+max(0,.075-s)*.5:-1);const q=(cx,cy,hx,hy,t2,side=1)=>{if(x*side>0)d=min(d,max(t(x,y,z)-.013-t2,abs(z-cx)-hx,abs(y-cy)-hy)-.0015)};q(-.075,1.10,.032,.045,.020);q(.080,1.085,.036,.050,.022);q(.010,1.09,.026,.040,.016);q(-.085,1.33,.022,.038,.022);q(0,1.30,.095,.026,.003,-1);q(.085,1.335,.036,.014,.003);return d},b:[[-.23,.98,-.25],[.25,1.49,.25]],step:.0040,n:[2600,850,280,80],slot:'Shirt'}]},
 Apron:w=>{const t=bulk(w);return[{f:(x,y,z)=>{const s=abs(z);const side=y>1.14?.098-(y-1.14)*.12:.170;return max(t(x,max(y,.93),z)-.004,s-side,y-1.375,.56-y,x>-.02?-1:.01)-0},b:[[-.03,.54,-.20],[.23,1.40,.20]],step:.0046,n:[900,320,110,40],slot:'Trim',flat:1},
   {f:(x,y,z)=>{const s=abs(z);return min(rod(x,y,s,[.128,1.372,.066],[-.02,1.488,.066],.004,.004),max(abs(y-1.145-.02*ramp(.1,-.1,x))-.011,t(x,y,z)-.003,-(t(x,y,z)+.004),x-.10))},b:[[-.18,1.10,-.22],[.16,1.50,.22]],step:.0030,n:[420,140,0,0],slot:'Trim'}]},
 LifeVest:w=>{const t=bulk(w),h=armhole(w,.150);return[{f:(x,y,z)=>{const s=abs(z);let d=max(t(x,y,z)-.040*ramp(1.0,1.08,y)*ramp(1.49,1.40,y)-.012,h(x,y,z),1.005-y,x<0?y-1.44:-1)-.004;d=cut(d,max(s-.006-max(0,y-1.30)*.42,-x),.010);d+=.010*bell(y,1.20,.006)+.010*bell(y,1.10,.006);return d},b:[[-.25,.98,-.24],[.27,1.50,.24]],step:.0044,n:[2000,700,240,80],slot:'Trim'}]},
 Tie:w=>{const t=top(w,{hem:.90,ease:[.010,.013,.013],sleeve:0,fold:.0026,seed:43});return[{f:(x,y,z)=>{const wd=y>1.405?.0135-(1.445-y)*.09:.0085+(1.405-y)*.068;const tip=1.055-abs(z)*.9;return min(max(t(x,y,z)-.0055,abs(z)-wd,tip+.045-y-.045,y-1.442,-x),egg(x,y,z,t(.066,1.432,0)<0?.078:.070,1.428,0,.009,.013,.0135))},b:[[.02,1.00,-.05],[.19,1.46,.05]],step:.0024,n:[360,120,30,0],slot:'Trim'}]},
}
// ---- Below the waist -------------------------------------------------------------
function trousers(w,{ease=.016,knee=.020,hem=.050,seat=.007,fold=.0052,seed=5,rise=1.050,crease_=0,stop=.028}){
 const l=L[w];return(x,y,z)=>{const s=abs(z)
  let d=torso(x,y,z,w)-seat;d=max(d,y-rise);d=cut(d,max(torso(x,y,z,w)-.003,rise-.02-y),.002)
  const k=(y>.49?mix(mix(knee,ease,ramp(.49,.76,y)),seat*.6,ramp(.78,.92,y)):mix(hem,knee,ramp(.10,.49,y)))*mix(.55,1,ramp(.30,.56,y)),calf=ramp(.50,.33,y)
  // Below the knee cloth hangs from the calf instead of following it in.
  const fr=l.at(y,2)*(1-calf)+max(l.at(y,2),.043)*calf,bk=l.at(y,3)*(1-calf)+max(l.at(y,3),.050)*calf,sd=l.at(y,4)*(1-calf)+max(l.at(y,4),.046)*calf
  let g=section(x-l.at(y,0),s-l.at(y,1),fr,bk,sd,2.15)-k;if(crease_)g-=.0045*bell(s-l.at(y,1),0,.005)*ramp(.80,.70,y)*(abs(x)>.01?1:0)
  g-=.55*fold*legFold(x,y,s,seed+(z>0?5:0),stop)+.0035*bell(y-stop,.030,.012);g=max(g,stop+max(0,x)*.16-y,y-.95);g=cut(g,max(section(x-l.at(y,0),s-l.at(y,1),fr,bk,sd,2.15)-k*.55+.006,y-stop-.05),.002)
  d=join(max(d,.835-y),g,.034)
  d=min(d,max(torso(x,y,z,w)-seat-.0025,rise-.036-y,y-rise)) // waistband
  if(x>0&&y>.93&&y<rise-.036)d+=.0018*bell(s-.075-(rise-.036-y)*.42,0,.003)+(s<.02?.0016*bell(z-.008,0,.0025):0)
  if(x<0){const px=max(abs(s-.075)-.040,abs(y-.945)-.046);d=min(d,max(torso(x,y,z,w)-seat-.0028,px)+.0002)}
  return d}
}
const bare=w=>(x,y,z)=>{let d=leg(x,y,z,w,.03,.93);const s=abs(z);d=join(d,egg(x,y,s,.040,.492,.0965,.024,.030,.027),.016);d=join(d,egg(x,y,s,-.014,.082,.135,.013,.015,.009),.012);d=join(d,egg(x,y,s,-.012,.090,.074,.014,.016,.009),.012);return d}
export const lower={
 Trousers:w=>[{f:trousers(w,{ease:.016,knee:.020,hem:.040,fold:.0056,crease_:1}),b:[[-.18,.02,-.22],[.17,1.07,.22]],step:.0046,n:[3600,1100,360,120],slot:'Bottom'}],
 Jeans:w=>[{f:trousers(w,{ease:w?.006:.010,knee:w?.007:.012,hem:w?.012:.030,seat:.006,fold:.0052,seed:9,stop:w?.060:.032}),b:[[-.18,.02,-.22],[.16,1.07,.22]],step:.0044,n:[3600,1100,360,120],slot:'Bottom'}],
 Shorts:w=>{const l=L[w];return[{f:(x,y,z)=>{const s=abs(z);let d=max(torso(x,y,z,w)-.010,y-1.05,.84-y);const e=mix(.030,.018,ramp(.55,.85,y));let g=section(x-l.at(y,0),s-l.at(y,1),l.at(y,2),l.at(y,3),l.at(y,4),2.2)-e-.0022*legFold(x,y,s,15,.40)-.004*bell(y,.575,.012);g=max(g,.555-y,y-.95);g=cut(g,max(section(x-l.at(y,0),s-l.at(y,1),l.at(y,2),l.at(y,3),l.at(y,4),2.2)-e*.5,y-.62),.002);return join(d,g,.030)},b:[[-.18,.53,-.23],[.17,1.07,.23]],step:.0044,n:[2000,700,240,80],slot:'Bottom'},...bareLegs(w,.62)]},
 Skirt:w=>{const low=curve([[.52,.002,.140,.146,.190],[.66,.002,.138,.156,.196],[.82,0,.126,.152,.192],[.92,0,.116,.144,.189],[1.0,0,.108,.117,.172],[1.06,0,.102,.097,.150]],200);return[{f:(x,y,z)=>{const a=atan2(z,x);let g=section(x-low.at(y,0),z,low.at(y,1),low.at(y,2),low.at(y,3),2.15)-.0055*cos(a*8+1.7*sin(a*3))*ramp(.92,.56,y);return cut(max(g,.53-y,y-1.055),max(g+.010,y-.62),.002)},b:[[-.19,.50,-.23],[.18,1.07,.23]],step:.0044,n:[1500,520,180,60],slot:'Bottom'},...bareLegs(w,.72)]},
 BareLegs:w=>bareLegs(w,.72),
}
function bareLegs(w,top){const f=bare(w);return[{f:(x,y,z)=>max(f(x,y,z),y-top),b:[[-.09,.02,-.20],[.09,top+.02,.20]],step:.0040,n:[1800,600,220,80],slot:'Skin'}]}
// ---- Hands and shoes ----------------------------------------------------------------
// Big hands: four tapered fingers with a staggered resting curl and a thumb.
const hand=w=>{const k=w?1.06:1.26,q=w?.955:1,base=.540
 const fingers=[[.031,.069,.0107,.26],[.010,.076,.011,.37],[-.011,.071,.0103,.49],[-.030,.055,.009,.66]].map(([x,l,r,c])=>{const p=[[.078,x*.92,.001-abs(x)*.05]];let a=c*.55;for(const f of[.50,.50]){const z=p.at(-1);p.push([z[0]+cos(a)*l*f,z[1]+x*.05,z[2]-sin(a)*l*f]);a+=c}return{p,r}})
 return(x,y,z)=>{inArm(y,abs(z),w,o);const u=(o[0]*q-base*q)/k,a=(x+.002)/k,b=o[1]/k
  let d=box(u,a,b,.048,0,0,.040,.0385-.010*ramp(.04,.0,u),.0175,.0165);d=join(d,egg(u,a,b,.034,.024,-.008,.032,.020,.018),.014)
  const wr=max(section(a,b,.0255,.0255,.0205,2.1),-.055-u,u-.030);d=join(d,wr,.026)
  let f=9;for(const g of fingers)for(let i=0;i<2;i++)f=min(f,rod(u,a,b,g.p[i],g.p[i+1],g.r,g.r-.0006*(i+1)));d=join(d,f,.0032)
  return join(d,min(rod(u,a,b,[.024,.032,-.006],[.056,.058,-.014],.0165,.0150),rod(u,a,b,[.056,.058,-.014],[.080,.066,-.020],.0150,.0135)),.012)*k}}
export const bareArms=w=>[{f:(x,y,z)=>arm(x,y,z,w,.02,.565),b:[[-.07,.86,-.43],[.07,1.46,.43]],step:.0040,n:[1300,420,150,50],slot:'Skin'}]
export const hands=w=>{const J=joints[w];return[1,-1].map(s=>({f:hand(w),b:[[-.070,J.hand[1]-.235,s>0?J.hand[2]-.055:-J.hand[2]-.145],[.105,J.hand[1]+.060,s>0?J.hand[2]+.145:-J.hand[2]+.055]],step:.0026,n:[900,280,80,20],slot:'Skin'}))}
const outline=curve([[-.080,.0,.004],[-.076,.001,.018],[-.062,.001,.029],[-.03,.001,.033],[.02,.002,.034],[.06,.003,.039],[.10,.004,.0465],[.135,.002,.0490],[.165,.000,.0440],[.182,-.002,.0310],[.190,-.003,.006]],300)
const shoeShape=(rise,grow,toe=0)=>{const topAt=curve([[-.080,.040],[-.072,.075],[-.055,rise],[-.02,rise+.003],[.015,rise+.004],[.045,.084],[.085,.070],[.13,.066-toe*.012],[.165,.057-toe*.012],[.185,.036-toe*.008],[.192,.014]],300)
 return(x,y,z,base,tall=1)=>{const s=abs(z)-.104,h=outline.at(x,1)+grow,b=(s-outline.at(x,0)),top=mix(base,topAt.at(x,0),tall),m=(top+base)/2,H=(top-base)/2;const p=(y-m)/max(.002,H),q=b/max(.002,h*(1-.30*ramp(m,top,y)*(x<.05?.55:.35)));const r=pow(pow(abs(p),3.2)+pow(abs(q),2.6),.34);return max(max(.002,min(H,h))*(r-1),-.0805-x-grow,x-.1905-grow)}}
const sole=(thick,grow,heel=0)=>(x,y,z)=>{const s=abs(z)-.104;const e=abs(s-outline.at(x,0))-outline.at(x,1)-grow,lift=.010*ramp(.13,.20,x);let d=max(e,-.0800-grow-x,x-.1900-grow,y-thick-lift*.6,lift-y);if(heel)d=max(d,-max(y-heel,abs(x-.035)-.040+(y<heel?0:9)));return d-.0006}
export const shoes={
 Trainers:w=>{const u=shoeShape(.088,.001),k=w?.92:1,b=[[-.11,-.004,-.19],[.23,.11,.19]];const S=f=>(x,y,z)=>f(x/(k*1.05),y/(w?.95:1),(abs(z)-.104)/(k*1.20)+.104)*k
  return[{f:S((x,y,z)=>{let d=u(x,y,z,.016);d=cut(d,max(egg(x,y,abs(z),-.022,.105,.104,.044,.045,.027)),.006);const s=abs(z)-.106;for(let i=0;i<5;i++){const q=.030+i*.015;d=min(d,rod(x,y,s,[q,.094-i*.0095,-.016],[q+.004,.094-i*.0095,.016],.0030,.0030))}return d}),b,step:.0028,n:[1300,400,130,40],slot:'Shoe'},{f:S(sole(.026,.0030)),b,step:.0028,n:[700,200,70,24],slot:'Sole'}]},
 Smart:w=>{const u=shoeShape(.076,-.001,1),k=w?.90:1,b=[[-.11,-.004,-.19],[.23,.10,.19]];const S=f=>(x,y,z)=>f(x/(k*1.05),y,(abs(z)-.104)/(k*1.20)+.104)*k
  return[{f:S((x,y,z)=>{let d=u(x,y,z,.014);d=cut(d,egg(x,y,abs(z),-.020,.096,.104,.044,.040,.025),.005);const s=abs(z)-.106;d+=.0010*bell(x-.095-.2*s*s*50,0,.0022)*ramp(.03,.05,y);for(let i=0;i<4;i++){const q=.028+i*.012;d=min(d,rod(x,y,s,[q,.086-i*.0075,-.012],[q+.002,.086-i*.0075,.012],.0018,.0018))}return d}),b,step:.0026,n:[1200,360,120,40],slot:'Shoe'},{f:S(sole(.015,.0008,.0)),b,step:.0026,n:[500,160,60,20],slot:'Prop'}]},
 Boots:w=>{const u=shoeShape(.100,.004),k=w?.93:1,b=[[-.11,-.004,-.19],[.23,.23,.19]];const S=f=>(x,y,z)=>f(x/(k*1.05),y,(abs(z)-.104)/(k*1.20)+.104)*k
  return[{f:S((x,y,z)=>{const s=abs(z)-.104;let d=u(x,y,z,.018);let g=section(x+.012-(y-.1)*.03,s,.043,.047,.040,2.2);g=max(g,.07-y,y-.215);g=cut(g,max(section(x+.012-(y-.1)*.03,s,.036,.040,.033,2.2),.19-y),.002);d=join(d,g,.030)-.0016*(crease(y*46,x*9,z*9)-.3)*bell(y,.115,.03);for(let i=0;i<7;i++){const q=i<4?.034+i*.013:.036-(i-4)*.001,h=i<4?.108-i*.0105:.128+(i-4)*.024;d=min(d,rod(x,y,s,[q+(i<4?.004:0),h,-.015],[q+(i<4?.004:0),h,.015],.0026,.0026))}return d}),b,step:.0030,n:[1400,420,140,40],slot:'Shoe'},{f:S(sole(.028,.0045)),b,step:.0028,n:[600,180,60,20],slot:'Sole'}]},
}
export {top,trousers,T,A,L}
