// What entertainers wear and hold: big soft heads, hats, and things to play and swing.
import {ramp,join,both,egg,ball,rod,box} from './clay.mjs'
import {grown,grownBox} from './head.mjs'
import {skull} from './hair.mjs'
import {held,place} from './kit.mjs'
const {abs,max,min,hypot,cos,sin,atan2}=Math
// Hats are made at the size of a plain head and grown with the hair.
const fit=parts=>parts.map(p=>({...p,f:grown(p.f),b:grownBox(p.b),step:p.step*1.22}))
const lop=(x,y,q,r)=>min(rod(x,y,q,[-.02,1.90,.06],[-.02,1.975,.13],r*.8,r),rod(x,y,q,[-.02,1.975,.13],[0,1.93,.27],r,r*1.15),rod(x,y,q,[0,1.93,.27],[.02,1.68,.335],r*1.15,r*.9))
const mascot=(ears,inner,tall,wide=.30)=>()=>{
 const b=[[-.27,1.37,-wide],[.34,tall,wide]],s=.0074
 const muzzle=(x,y,z)=>egg(x,y,z,.200,1.665,0,.100,.072,.105)
 return[
  {f:(x,y,z)=>join(join(max(egg(x,y,z,0,1.735,0,.235,.222,.245),1.495-y),egg(x,y,z,-.012,1.475,0,.118,.085,.150),.05),ears(x,y,abs(z)),.03),b,step:s,n:[2600,800,240,80],slot:'Hat'},
  {f:(x,y,z)=>min(muzzle(x,y,z),inner(x,y,abs(z))),b,step:s*.85,n:[1100,340,110,40],slot:'White'},
  {f:(x,y,z)=>{const q=abs(z);return min(egg(x,y,z,.294,1.702,0,.030,.024,.038),egg(x,y,q,.190,1.800,.085,.032,.043,.030),max(abs(muzzle(x,y,z))-.004,abs(y-(1.640+7*z*z))-.005,abs(z)-.06,.22-x))},b,step:s*.72,n:[800,260,90,30],slot:'Prop'},
  {f:(x,y,z)=>ball(x,y,abs(z),.216,1.814,.076,.0095),b:[[.17,1.77,-.11],[.25,1.85,.11]],step:.0036,n:[120,50,0,0],slot:'White'}]}
const hb=[[-.27,1.64,-.24],[.27,1.90,.24]],crown=(x,y,z)=>max(skull(x,y,z)-.022-.012*ramp(1.71,1.76,y),1.694-y,-(skull(x,y,z)-.012))
// Three corners, with the sides between them turned up.
const tri=(x,y,z)=>{const r=hypot(x,z),t=atan2(z,x),e=.5+.5*cos(3*t),edge=.150+.055*e;return[r-edge,abs(y-(1.700+.105*(1-e)*ramp(.095,.150,r)+.010*e*ramp(.1,.2,r)))]}
const stetson=(x,y,z)=>{const r=hypot(x*.86,z);return[r-.178,abs(y-(1.698+1.75*z*z-.55*x*x))]}
const drumAt=[.315,.985]
export const show={
 MascotBear:mascot((x,y,q)=>egg(x,y,q,-.015,1.915,.168,.040,.076,.076),(x,y,q)=>egg(x,y,q,.018,1.915,.168,.014,.046,.046),2.02),
 // Long ears that flop over: nothing worn can reach higher than 2.04 m.
 MascotRabbit:mascot((x,y,q)=>lop(x,y,q,.052),(x,y,q)=>max(lop(x-.030,y,q,.034),1.80-y-.16,q-.60),2.04,.44),
 Tricorn:()=>fit([
  {f:(x,y,z)=>{const [r,h]=tri(x,y,z);return min(crown(x,y,z),max(r,h*.62-.0052,-skull(x,1.70,z)-.004))},b:hb,step:.0036,n:[2000,640,200,60],slot:'Hat'},
  {f:(x,y,z)=>{const [r,h]=tri(x,y,z);return max(abs(r+.002)-.0065,h*.62-.0062)},b:hb,step:.0034,n:[700,220,60,0],slot:'Trim'}]),
 Stetson:()=>fit([
  {f:(x,y,z)=>{const [r,h]=stetson(x,y,z),top=both(egg(x,y,z,-.008,1.745,0,.122,.108,.100),y-1.832,.02)+.030*ramp(.045,.0,abs(z))*ramp(1.77,1.83,y);return min(max(top,1.694-y),max(r,h*.8-.0062,-skull(x,1.70,z)-.004))},b:hb,step:.0036,n:[3000,1100,340,110],slot:'Hat'},
  {f:(x,y,z)=>max(egg(x,y,z,-.008,1.745,0,.1255,.1115,.1035),abs(y-1.716)-.011),b:hb,step:.0034,n:[420,140,40,0],slot:'Trim'}]),
 ClownNose:()=>[{f:(x,y,z)=>ball(x,y,z,.142,1.640,0,.030),b:[[.10,1.60,-.05],[.19,1.69,.05]],step:.0032,n:[240,90,30,12],slot:'Trim'}],
 SpaceHelm:()=>{const b=[[-.24,1.44,-.24],[.24,1.92,.24]],face=(x,y,z)=>max(.045-x,hypot((y-1.690)/.098,z/.142)*.098-.098);return[
  {f:(x,y,z)=>{const s=ball(x,y,z,0,1.680,0,.205);return min(max(s,-max(face(x,y,z),-(s+.03)),1.505-y),max(hypot(x+.005,z)-.158,abs(y-1.505)-.026),max(abs(face(x,y,z))-.010,abs(s)-.012),box(x,y,abs(z),0,1.690,.208,.035,.045,.014,.008))},b,step:.0062,n:[2000,620,190,70],slot:'White'},
  {f:(x,y,z)=>max(ball(x,y,z,0,1.680,0,.198),face(x,y,z)),b,step:.0062,n:[700,240,80,30],slot:'Trim'}]},
 // In the right hand, the blade up past the thumb.
 Cutlass:w=>{const b=place(w,1,[.20,.25,.20]).map((p,i)=>i?[1.12,p[1]+.06,p[2]]:p);return[
  {f:held(1,(u,a,q)=>{const c=.082-.10*ramp(.25,.80,a)*(a-.25);return max(box(u,a,q,c,.400,-.020,.021-.012*ramp(.55,.78,a),.370,.0045,.002),-9)})(w),b,step:.0046,n:[420,150,50,20],slot:'White'},
  {f:held(1,(u,a,q)=>min(rod(u,a,q,[.082,-.085,-.020],[.082,.040,-.020],.0145),egg(u,a,q,.082,.046,-.020,.060,.010,.040),egg(u,a,q,.082,-.095,-.020,.019,.019,.019)))(w),b,step:.0042,n:[420,150,50,16],slot:'Trim'}]},
 // Held to the lips, so it goes with the head.
 Trumpet:()=>{const b=[[.10,1.46,-.11],[.66,1.68,.11]],y0=1.580;return[{f:(x,y,z)=>{const r=hypot(y-y0,z),flare=.0095+.060*ramp(.46,.63,x)**2;let d=min(rod(x,y,z,[.145,y0,0],[.56,y0,0],.0085),max(r-flare,.45-x,x-.630,-(r-flare+.006)*ramp(.56,.57,x)-(x<.56?9:0)),max(r-.013,abs(x-.140)-.011));for(const q of[-1,1])d=min(d,rod(x,y,z,[.235,y0-.052,q*.012],[.465,y0-.052,q*.012],.0078));d=min(d,rod(x,y,z,[.235,y0-.052,0],[.215,y0,0],.0078),rod(x,y,z,[.465,y0-.052,0],[.485,y0,0],.0078));for(const q of[.300,.332,.364])d=min(d,rod(x,y,z,[q,y0-.070,0],[q,y0+.028,0],.0125),rod(x,y,z,[q,y0+.028,0],[q,y0+.050,0],.006));return d},b,step:.0052,n:[1700,520,160,50],slot:'Trim'}]},
 // Hung from the shoulders in front.
 MarchDrum:()=>{const b=[[.03,.80,-.26],[.53,1.50,.26]],[cx,cy]=drumAt,R=(x,z)=>hypot(x-cx,z);return[
  {f:(x,y,z)=>max(R(x,z)-.178,abs(y-cy)-.105),b,step:.0070,n:[500,180,60,30],slot:'Hat'},
  {f:(x,y,z)=>min(max(R(x,z)-.172,abs(y-cy)-.124),rod(x,y,abs(z),[.155,1.10,.13],[.115,1.42,.105],.011)),b,step:.0070,n:[600,200,60,24],slot:'White'},
  {f:(x,y,z)=>min(max(abs(R(x,z)-.180)-.008,abs(abs(y-cy)-.112)-.014),max(abs(R(x,z)-.181)-.004,abs(y-cy)-.10,abs(sin(atan2(z,x-cx)*6+(y-cy)*11))-.16)),b,step:.0060,n:[1100,340,90,30],slot:'Trim'}]},
 Sticks:w=>[1,-1].map(s=>{const r=place(w,s,[.20,.22,.18]);return{f:held(s,(u,a,q)=>min(rod(u,a,q,[.082,-.09,-.020],[.082,.27,-.020],.0085,.0055),egg(u,a,q,.082,.275,-.020,.010,.014,.010)))(w),b:[[r[0][0],r[0][1],r[0][2]],[r[1][0]+.18,r[1][1]+.05,r[1][2]]],step:.0042,n:[200,80,30,12],slot:'White'}})
}
// In the air by themselves.
export const thrown={
 JuggleBall:()=>[{f:(x,y,z)=>ball(x,y,z,0,0,0,.043),b:[[-.05,-.05,-.05],[.05,.05,.05]],step:.0050,n:[300,110,40,16],slot:'Trim'}],
 // On a string from the hand, which is at the bottom of it.
 Balloon:()=>[{f:(x,y,z)=>min(egg(x,y,z,.03,1.02,0,.145,.185,.145),egg(x,y,z,.03,.835,0,.022,.02,.022)),b:[[-.14,.80,-.17],[.20,1.23,.17]],step:.0100,n:[560,200,70,24],slot:'Trim'},{f:(x,y,z)=>rod(x,y,z,[0,0,0],[.03,.84,0],.0035),b:[[-.02,-.01,-.02],[.05,.85,.02]],step:.0050,n:[90,40,16,0],slot:'White'}],
 // A prize bear, held by the middle.
 ToyBear:()=>{const b=[[-.15,-.20,-.17],[.17,.28,.17]];return[
  {f:(x,y,z)=>{const q=abs(z);return min(join(egg(x,y,z,0,-.03,0,.085,.115,.095),egg(x,y,z,.01,.145,0,.085,.082,.092),.02),egg(x,y,q,0,.222,.066,.022,.034,.034),rod(x,y,q,[.03,.03,.085],[.10,-.02,.115],.030),rod(x,y,q,[.03,-.11,.05],[.12,-.13,.075],.036))},b,step:.0070,n:[900,300,100,36],slot:'Hat'},
  {f:(x,y,z)=>min(egg(x,y,z,.082,.125,0,.034,.028,.038),egg(x,y,z,.058,-.03,0,.040,.075,.062)),b,step:.0070,n:[260,90,30,12],slot:'White'},
  {f:(x,y,z)=>min(ball(x,y,z,.118,.135,0,.011),ball(x,y,abs(z),.084,.172,.034,.010)),b:[[.05,.10,-.06],[.14,.20,.06]],step:.0040,n:[120,50,20,0],slot:'Prop'}]},
 // A noose lying flat, and the rope down from it to the hand.
 Lasso:()=>[{f:(x,y,z)=>min(hypot(hypot(x,z)-.56,y-.02*sin(atan2(z,x)*2))-.0125,rod(x,y,z,[.56,0,0],[0,-.34,0],.0120)),b:[[-.60,-.38,-.60],[.60,.06,.60]],step:.0100,n:[900,300,100,40],slot:'Trim'}]
}
