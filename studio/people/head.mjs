// Heads: six faces on one plan. Eyes, mouth and ears stay where they are from
// one face to the next, so paint, glasses and hats fit everyone.
import {clamp,mix,ramp,bell,join,both,cut,ball,egg,rod,curve,section,noise,crease,spin} from './clay.mjs'
const {abs,max,min,sqrt}=Math
export const eye=[.0708,1.6375,.0318],eyeSize=.0122
const plain={skull:1,jaw:0,chin:0,nose:0,noseWide:0,noseLong:0,bridge:0,cheek:0,brow:0,lips:0,mouth:0,gaunt:0,lid:0,neck:1,woman:0,full:0}
export const faces={
 HeadA:{...plain,jaw:.1,brow:.4},                                             // an ordinary man
 HeadB:{...plain,jaw:.75,chin:.4,noseWide:.55,brow:.9,neck:1.08,lips:.25,full:.4}, // broad
 HeadC:{...plain,gaunt:1,nose:.7,noseLong:.5,bridge:.6,cheek:.5,brow:.6,lid:.5,neck:.95,lips:-.3}, // older, lean
 HeadD:{...plain,woman:1,neck:.86,lips:.45,cheek:.35},                        // an ordinary woman
 HeadE:{...plain,woman:1,neck:.87,full:.7,noseWide:.45,lips:.9,jaw:.15},      // rounder
 HeadF:{...plain,woman:1,neck:.85,jaw:-.2,nose:.35,bridge:.3,cheek:.7,gaunt:.35,lips:.2,lid:.25}, // finer
}
const faceRows=(k)=>{const w=k.woman,j=k.jaw*.0055-w*.0050+k.full*.0035-k.gaunt*.002,c=k.chin*.004-w*.003;return curve([
 [1.514-c*.4,.050,.020,.020,.014],[1.522-c*.4,.047,.038+c,.030,.026+j*.5],[1.533,.043,.0455+c,.040,.0315+j-w*.002],[1.548,.038,.0475,.050,.0400+j*1.25],[1.566,.032,.0525,.058,.0470+j*1.1],[1.585,.027,.0545,.060,.0535+j*.6],
 [1.610,.022,.0585,.062,.0605+k.full*.0015],[1.640,.018,.0650,.064,.0640],[1.665,.013,.0715,.066,.0670],[1.690,.004,.0720,.068,.0630],[1.720,-.004,.0640,.060,.0500]],200)}
export function head(k){
 const w=k.woman,F=faceRows(k),nw=1+k.noseWide*.24-w*.17,nl=k.noseLong*.004-w*.0025,np=k.nose*.0045-w*.0058,lip=1+k.lips*.32+w*.12,small=1-w*.12
 const nk=k.neck,neck=curve([[1.395,-.022,.088-w*.012,.080-w*.012,.120-w*.014],[1.43,-.022,.076-w*.008,.076-w*.008,.100-w*.012],[1.455,-.019,.066*nk,.070*nk,.080*nk],[1.480,-.013,.058*nk,.062*nk,.0615*nk],[1.505,-.008,.0520*nk,.059*nk,.0545*nk],[1.535,-.005,.0500*nk,.059*nk,.0530*nk],[1.565,-.006,.052*nk,.0605*nk,.0540*nk],[1.600,-.012,.05,.052,.053]],200)
 const tip=[.1010+np,1.5945-nl,0]
 return (x,y,z)=>{
  const s=abs(z)
  let d=join(egg(x,y,z,-.0150,1.6640,0,.0955,.0790,.0760-w*.0012),egg(x,y,z,-.004,1.6880,0,.0870,.0640,.0690),.030)
  const back=x<F.at(y,0)-.03?.02:0
  let f=section(x-F.at(y,0),z,F.at(y,1),F.at(y,2),F.at(y,3),2.25+.25*(1-w)*ramp(1.60,1.54,y));f=both(max(f,F.lo-y),y-1.695,.03);d=join(d,f,.022)
  // The corner of the jaw, up to below the ear.
  d=join(d,rod(x,y,s,[.052,1.5315,.020],[.004,1.5560+w*.004,.0465+k.jaw*.004+k.full*.003-w*.0025],.0125,.0115),.020)
  d=join(d,rod(x,y,s,[.004,1.5560+w*.004,.0465+k.jaw*.004+k.full*.003-w*.0025],[-.004,1.600,.0585],.0115,.0125),.020)
  d=join(d,egg(x,y,s,.046,1.6130,.0420,.0260,.0140,.0190+k.cheek*.0026),.034)
  d=join(d,egg(x,y,s,.0625,1.5960,.0200,.0190,.0230,.0200),.020) // cheekbones
  // Cheeks: how much flesh there is under the bone.
  const flesh=clamp(.55+.35*w+k.full*.6-k.gaunt*.9);if(flesh>0)d=join(d,egg(x,y,s,.0480,1.5830,.0330,.0230,.0230,.0125+.0085*flesh),.026)
  if(k.gaunt)d+=.0042*k.gaunt*bell(y,1.578,.016)*bell(s,.044,.011)*ramp(.0,.03,x)
  d=join(d,egg(x,y,s,.0745-w*.0022,1.6590,.0260,.0120+.0022*k.brow*(1-w),.0075,.0230),.014) // brows
  d=join(d,egg(x,y,z,.0655,1.5660,0,.0215,.0230,.0300),.018) // the front of the mouth
  d=join(d,egg(x,y,z,.0770+k.chin*.002-w*.0015,1.5340,0,.0130,.0115,.0165+k.jaw*.003-w*.003),.014)
  // Eye sockets, then the ball and its lids.
  d=cut(d,egg(x,y,s,.0980,1.6385,.0325,.0225,.0130,.0190),.013)
  d=cut(d,egg(x,y,s,.0900,1.6460,.0190,.0110,.0080,.0065),.010)
  const ex=x-eye[0],ey=y-eye[1],ez=s-eye[2],lids=sqrt(ex*ex+ey*ey+ez*ez)-(eyeSize+.0021)
  const u=clamp(ez/.0158,-1,1),slant=.0009*ez/.015,open=1-u*u,high=(.0049+.0007*w-.0012*k.lid)*Math.pow(open,.62)+slant,low=-(.0048-.0004*k.lid)*Math.pow(open,.8)+slant
  let l=join(lids,egg(x,y,s,.0755,1.6455-.0006*k.lid,.0325,.0090,.0040+.0008*k.lid,.0165),.004);d=join(d,l,.0050)
  const slit=max(ey-high,low-ey,-ex+.001,abs(ez)-.0158,-(sqrt(ex*ex+ey*ey+ez*ez)-(eyeSize-.0012)));d=cut(d,slit,.0008)
  d=join(d,ball(x,y,s,.0790,1.6360,.0172,.0028),.004) // inner corner
  // Nose: bridge, tip, wings and nostrils.
  let n=rod(x,y,z,[.0795+k.bridge*.0035-w*.0015,1.6480,0],[tip[0]-.006,tip[1]+.006,0],.0070-w*.0012,.0088*small)
  n=join(n,egg(x,y,z,tip[0]-.0006,tip[1],0,.0096*small,.0086*small,.0104*nw),.010)
  n=join(n,egg(x,y,s,.0895,1.5900-nl,.0105*nw,.0108,.0068*small,.0062*nw),.009)
  n=cut(n,egg(x,y,s,.0935+np*.6,1.5808-nl,.0060*nw,.0068,.0054,.0034*nw),.0022)
  d=join(d,n,.0135)
  // Lips either side of a line that turns up a little at the corners.
  const line=1.5664+.0010*(z/.022)**2-.0008*bell(z,0,.005),mw=.0232+k.mouth*.002+k.lips*.001-w*.0008
  if(k.gaunt)d+=.0016*k.gaunt*bell(s-.030-(1.590-y)*.45,0,.0026)*ramp(1.553,1.565,y)*ramp(1.597,1.585,y)
  const bow=.0012*bell(s,.0052,.005)
  let lu=egg(x,y,z,.0838,line+.0036*lip+bow,0,.0082,.0044*lip,mw),ll=egg(x,y,z,.0830,line-.0044*lip,0,.0088,.0052*lip,mw*.86)
  d=join(d,lu,.0045);d=join(d,ll,.0045)
  d=cut(d,egg(x,y,z,.0935,line,0,.0090,.0006,mw*1.02),.0030)
  d+=.0010*bell(z,0,.0032)*ramp(1.5715,1.576,y)*ramp(1.5865,1.581,y)*ramp(.07,.08,x) // under the nose
  // Ears lean back and stand off a little.
  if(s>.055){let[a,b]=spin(x,y,-.004,1.616,-.22);const e0=s-.0765-.10*(-.004-a+.01),o=egg(a,b,e0,-.004,1.6175,0,.0160,.0285,.0062),lobe=egg(a,b,e0,.0015,1.5905,-.001,.0085,.0095,.0045)
   let e=join(o,lobe,.008);const inner=egg(a,b,e0,-.0010,1.6165,.0062,.0112,.0225,.0062);e=cut(e,inner,.0022)
   e=join(e,egg(a,b,e0,-.0020,1.6210,-.0008,.0065,.0150,.0040),.003);e=cut(e,egg(a,b,e0,.0035,1.6110,.0030,.0062,.0080,.0062),.0025);e=join(e,egg(a,b,e0,.0105,1.6105,.0005,.0032,.0052,.0034),.003);d=join(d,e,.0045)}
  // Neck: the two cords from behind the ears to the breastbone, and the windpipe.
  let c=section(x-neck.at(y,0),z,neck.at(y,1),neck.at(y,2),neck.at(y,3),2.1);c=max(c,1.397-y,-9);c=both(c,y-1.598,.03)
  c=join(c,rod(x,y,s,[-.022,1.588,.0520*nk],[.042,1.4640,.0130],.0085-w*.0015,.0060-w*.0012),.020+w*.008)
  if(!w)c=join(c,egg(x,y,z,.0445*nk,1.5200,0,.0085,.0120,.0080),.010)
  d=join(d,c,.018)
  return d}
}
// How much a place matters when the mesh is thinned.
export const headCare=(x,y,z)=>{const s=abs(z);if(y<1.5)return .5;const f=ramp(.05,.075,x);let c=1+f*7*ramp(1.52,1.55,y)*ramp(1.70,1.66,y);if(f>.3){c+=70*bell(y,1.638,.010)*bell(s,.032,.016)+40*bell(y,1.566,.008)*bell(s,0,.022)+25*bell(y,1.592,.010)*bell(s,0,.014)}if(s>.07&&y>1.57&&y<1.66)c+=6;if(y>1.69&&x<.06)c=.3;return c}
export const headBounds=[[-.125,1.392,-.150],[.125,1.768,.150]]
