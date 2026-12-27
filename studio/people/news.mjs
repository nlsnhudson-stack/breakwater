// The news crew's van fittings and their helicopter, made the way people are.
// The helicopter is modelled in metres about its middle, then drawn at a sixth of
// the size and three metres sixty up, since a point can lie two metres out at most;
// the engine (news.inc) puts that right again.
import {ramp,box,rod,egg,ball,join,cut} from './clay.mjs'
const {abs,max,min,hypot}=Math
export const small=6,lift=3.6
const sixth=f=>(x,y,z)=>f(x*small,y*small-lift,z*small)/small
const within=(a,b)=>[a,b].map(p=>[p[0]/small,(p[1]+lift)/small,p[2]/small])
// Letters of flat bars, one high and .62 wide.
const bars={N:[[0,0,0,1],[0,1,.62,0],[.62,0,.62,1]],E:[[0,0,0,1],[0,0,.55,0],[0,.5,.46,.5],[0,1,.55,1]],W:[[0,1,.17,0],[.17,0,.34,.75],[.34,.75,.51,0],[.51,0,.68,1]],S:[[.02,.06,.32,0],[.32,0,.58,.14],[.58,.14,.50,.42],[.50,.42,.10,.60],[.10,.60,.03,.86],[.03,.86,.30,1],[.30,1,.58,.93]]}
const news=[...'NEWS'].flatMap((c,i)=>bars[c].map(b=>[b[0]+i*.86,b[1],b[2]+i*.86,b[3]]))
// Along x from x0, standing on y0, h high.
const word=(x,y,x0,y0,h)=>{const u=(x-x0)/h,v=(y-y0)/h;let d=9;for(const b of news){const dx=b[2]-b[0],dy=b[3]-b[1],t=max(0,min(1,((u-b[0])*dx+(v-b[1])*dy)/(dx*dx+dy*dy)));d=min(d,hypot(u-b[0]-dx*t,v-b[1]-dy*t))}return(d-.088)*h}
// ---- The helicopter: x ahead, y up, z to the right; the main rotor over x=0 ----------
const skin=(x,y,z)=>{const s=abs(z)
 let d=egg(x,y,s,1.02,.08,0,2.18,1.16,1.06);d=join(d,egg(x,y,s,-.75,.55,0,1.75,.86,.80),.55);d=join(d,box(x,y,s,-.45,1.17,0,1.05,.30,.40,.24),.35)
 return cut(d,y+.92,.18)}
const front=(x,y,z)=>max(1.32-x-.30*(y-.1),-.16-y+.10*(x-1.4),y-.98)
const window_=(x,y,z)=>max(box(x,y,0,.74,.42,0,.42,.40,9,.12),-abs(z)+.5)
const door=(x,y,z)=>max(box(x,y,0,-.34,.16,0,.50,.74,9,.12),-abs(z)+.4)
const openings=(x,y,z)=>min(max(front(x,y,z),.055-abs(z)),window_(x,y,z),door(x,y,z))
const shell=(x,y,z)=>max(skin(x,y,z),-(skin(x,y,z)+.075),-openings(x,y,z))
const cabin=(x,y,z)=>{ // floor, wall behind, seats and the panel
 const s=abs(z),room=skin(x,y,z)+.05
 return max(min(max(abs(y+.70)-.05,-x-1.0),max(abs(x+.98)-.04,-y-.72),box(x,y,s,.62,-.42,.46,.26,.10,.25,.05),box(x+.16*(y+.3),y,s,.36,.02,.46,.07,.46,.25,.05),box(x,y,z,-.62,-.44,0,.30,.09,.78,.05),box(x,y,z,1.72,-.18,0,.16,.20,.62,.06),box(x,y,z,1.62,-.5,0,.10,.24,.13,.04)),room)}
const skids=(x,y,z)=>{const s=abs(z),t=x>1.55?.42*((x-1.55)/.75)**2:0;return min(max(rod(x,y-t,s,[-1.55,-1.28,1.12],[2.25,-1.28,1.12],.048),x-2.28),rod(x,y,s,[.95,-.82,.45],[1.0,-1.27,1.12],.042),rod(x,y,s,[-.75,-.78,.45],[-.80,-1.27,1.12],.042))}
const boom=(x,y,z)=>{const u=max(0,min(1,(-1.7-x)/4.9)),d=max(hypot(y-.72-.26*u,z)-(.36-.235*u),-6.75-x,x+1.5)
 const fin=max(abs(z)-.045,abs(x+6.42+.36*abs(y-1.0))-.30+.07*abs(y-1),abs(y-1.12)-.98),tail=max(abs(y-.98)-.032,abs(x+5.15)-.19,abs(z)-1.16),end=max(abs(abs(z)-1.16)-.025,abs(x+5.18)-.25,abs(y-.96)-.24)
 return min(join(d,fin,.10),join(d,tail,.05),end)}
// The word along both sides under the front windows, laid on the skin; read from outside either way.
const side=(x,y,z)=>z>0?word(x,y,.22,-.58,.42):word(-x,y,-1.60,-.58,.42)
export const newsroom={
 HeliBody:()=>{const b=within([-2.65,-1.45,-1.25],[3.4,2.15,1.25]);return[
  {f:sixth(shell),b,step:.0062,n:[7600,2400,700,220],slot:'Top',fine:.0022},
  {f:sixth((x,y,z)=>max(skin(x,y,z)-.014,-(skin(x,y,z)+.03),side(x,y,z))),b:within([.1,-.75,-1.25],[1.75,-.02,1.25]),step:.0031,n:[6400,2200,700,200],slot:'White'},
  {f:sixth(cabin),b,step:.0062,n:[2200,700,200,0],slot:'Prop'},
  {f:sixth((x,y,z)=>min(skids(x,y,z),max(hypot(x,z)-.085,abs(y-1.50)-.36),ball(x,y,z,2.45,-1.02,0,.25),max(hypot(y-1.18,abs(z)-.17)-.10,abs(x+1.62)-.16))),b,step:.0058,n:[2400,800,240,80],slot:'Trim'}]},
 // Glass, thin and just inside the skin; drawn last, since it is seen through.
 HeliGlass:()=>{const b=within([-.2,-.6,-1.25],[3.4,1.2,1.25]);return[
  {f:sixth((x,y,z)=>max(abs(skin(x,y,z)+.045)-.018,min(front(x,y,z),window_(x,y,z))-.02)),b,step:.0062,n:[1800,600,180,60],slot:'Shoe',fine:.0011}]},
 HeliBoom:()=>{const b=within([-7.1,-.15,-1.3],[-1.3,2.25,1.3]);return[
  {f:sixth(boom),b,step:.0062,n:[3400,1100,320,100],slot:'Top'},
  {f:sixth((x,y,z)=>max(min(max(abs(z)-.052,abs(x+6.42+.36*abs(y-1.0))-.312+.07*abs(y-1),abs(y-1.78)-.17),max(boom(x,y,z)-.012,abs(x+3.1)-.16,1.4-y-1)),boom(x,y,z)-.014)),b,step:.0062,n:[700,240,80,30],slot:'White'},
  {f:sixth((x,y,z)=>max(rod(x,y,z,[-6.36,1.05,.0],[-6.36,1.05,.34],.075))),b,step:.0058,n:[160,60,20,0],slot:'Trim'}]},
 // The word on its side, laid along the body of the helicopter and of the van alike.
 NewsWord:()=>[{f:(x,y,z)=>max(word(x,y,-.80,-.24,.48),abs(z-.012)-.014)*.9,b:[[-.92,-.32,-.03],[.94,.32,.05]],step:.0088,n:[1500,520,200,90],slot:'White'}],
 // One blade, from the hub out.
 HeliBlade:()=>[{f:sixth((x,y,z)=>min(max(box(x,y+.02*x-.06,z-.10*y,2.85,0,0,2.45,.030,.165,.02)),rod(x,y,z,[0,.02,0],[.55,.02,0],.075),max(hypot(x,z)-.17,abs(y-.02)-.10))),b:within([-.3,-.3,-.35],[5.5,.3,.35]),step:.0050,n:[420,160,60,24],slot:'Prop'},
  {f:sixth((x,y,z)=>max(box(x,y+.02*x-.06,z-.10*y,2.85,0,0,2.45,.036,.171,.02),abs(x-5.08)-.16)),b:within([4.6,-.3,-.35],[5.5,.3,.35]),step:.0050,n:[60,30,16,0],slot:'White'}],
 HeliFan:()=>[{f:sixth((x,y,z)=>min(box(x,y,z,0,0,0,.90,.075,.018,.012),box(x,y,z,0,0,0,.075,.90,.018,.012),max(hypot(x,y)-.12,abs(z)-.07))),b:within([-1,-1,-.12],[1,1,.12]),step:.0048,n:[500,180,60,24],slot:'Prop'}],
 // Out of the roof of the van: a thin pole and a dish that looks up at the sky.
 Mast:()=>{const b=[[-.52,-.02,-.52],[.52,1.99,.52]],a=.62,c=Math.cos(a),n=Math.sin(a),turn=(x,y)=>[(x-.03)*c+(y-1.50)*n,-(x-.03)*n+(y-1.50)*c];return[
  {f:(x,y,z)=>min(max(hypot(x,z)-.034,abs(y-.62)-.62),max(hypot(x,z)-.024,abs(y-1.0)-.60),max(hypot(x,z)-.06,abs(y-.03)-.05)),b,step:.0070,n:[300,110,40,16],slot:'Trim'},
  {f:(x,y,z)=>{const[u,v]=turn(x,y),r=hypot(v,z);return max(abs(u-.55*r*r)-.014,r-.44)},b,step:.0078,n:[900,300,90,30],slot:'White'},
  {f:(x,y,z)=>{const[u,v]=turn(x,y);return min(rod(u,v,z,[.03,-.30,0],[.42,0,0],.011),rod(u,v,abs(z),[.05,.18,.26],[.42,0,0],.011),ball(u,v,z,.42,0,0,.040))},b,step:.0066,n:[420,150,50,18],slot:'Prop'}]},
}
