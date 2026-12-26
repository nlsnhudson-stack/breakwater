// Heads: six cartoon faces on one plan. Eyes, mouth and ears stay where they
// are from one face to the next, so paint, glasses and hats fit everyone. The
// engine stretches each head, nose and jaw a little further its own way.
import {clamp,mix,ramp,bell,join,both,cut,ball,egg,rod,curve,section,noise,crease,spin} from './clay.mjs'
const {abs,max,min,sqrt,atan2,hypot}=Math
export const eye=[.0880,1.7000,.0465],eyeSize=.0345,mouthAt=[.110,1.5860]
// Hair and hats were drawn round a smaller skull; this takes a point back to it.
export const big=[1.30,1.24,1.55],from=1.6375,to=1.7000
export const small=(x,y,z)=>[x/big[0],(y-to)/big[1]+from,z/big[2]]
export const grown=f=>(x,y,z,...r)=>f(x/big[0],(y-to)/big[1]+from,z/big[2],...r)*big[1]
export const grownBox=([a,b])=>[a,b].map(p=>[p[0]*big[0],(p[1]-from)*big[1]+to,p[2]*big[2]])
export const skull=grown((x,y,z)=>join(egg(x,y,z,-.0150,1.6640,0,.0955,.0790,.0760),egg(x,y,z,-.004,1.6880,0,.0870,.0640,.0690),.030))
const plain={jaw:0,chin:0,long:0,cheek:0,brow:0,nose:1,noseLong:0,noseDrop:0,noseWide:1,bridge:0,gaunt:0,neck:1,woman:0}
export const faces={
 HeadA:{...plain,jaw:.25,brow:.5,nose:1.05,cheek:.2},                                  // an ordinary man
 HeadB:{...plain,jaw:1,chin:.9,brow:1,nose:1.22,noseWide:1.15,neck:1.12},                // broad, lantern jaw
 HeadC:{...plain,jaw:-.35,long:.7,chin:.5,gaunt:1,brow:.7,nose:1.06,noseLong:1,noseDrop:.6,bridge:1,neck:.9}, // older, lean, all nose
 HeadD:{...plain,woman:1,jaw:-.45,chin:.1,nose:.70,neck:.82,cheek:.4},                    // an ordinary woman
 HeadE:{...plain,woman:1,jaw:.25,cheek:1,nose:.80,noseWide:1.1,neck:.86},                 // round
 HeadF:{...plain,woman:1,jaw:-.95,chin:.5,long:.3,nose:.66,noseLong:.7,noseDrop:-.5,bridge:.4,neck:.78}, // pointed chin, turned-up nose
}
const rows=k=>{const j=k.jaw,c=k.chin*.008,l=k.long*.012,w=k.woman;return curve([
 [1.517-l,.030,.026,.020,.022+j*.008],[1.523-l,.030,.045+c,.036,.038+j*.016],[1.538-l*.8,.026,.062+c,.052,.058+j*.018],[1.560-l*.5,.019,.077+c*.8,.066,.077+j*.017],
 [1.590,.013,.092,.080,.094+j*.012+k.cheek*.007-k.gaunt*.008],[1.625,.007,.104,.092,.107+j*.005+k.cheek*.008-k.gaunt*.006],[1.665,.001,.1110,.100,.1145],[1.705,-.003,.1110,.106,.1165],[1.750,-.008,.1010,.100,.1080],[1.780,-.012,.0850,.090,.0940]],260)}
export const noseTip=k=>[.1300+(k.nose-1)*.030+k.noseLong*.016,1.6500-k.noseDrop*.014,0]
export function head(k){
 const R=rows(k),w=k.woman,n=noseTip(k),r=.0260*k.nose
 return(x,y,z)=>{
  const s=abs(z);let d=skull(x,y,z)
  let f=section(x-R.at(y,0),z,R.at(y,1),R.at(y,2),R.at(y,3),2.35);f=both(max(f,R.lo-y),y-1.785,.05);d=join(d,f,.040)
  d=join(d,egg(x,y,s,.066,1.6320,.060,.040,.034,.036+.005*k.cheek),.040)            // cheeks
  if(k.chin>.3)d=join(d,egg(x,y,z,.090+k.chin*.008,1.5370-k.long*.010,0,.018,.018,.026+k.jaw*.005),.022)
  if(k.gaunt)d+=.006*k.gaunt*bell(y,1.602,.020)*bell(s,.074,.018)*ramp(.0,.04,x)
  if(!w)d=join(d,egg(x,y,s,.096,1.7360,.042,.015+.004*k.brow,.011,.036),.026)          // brow ridge
  // The rim under each eye; the lid above it moves.
  const ex=x-eye[0],ey=y-eye[1],ez=s-eye[2],e=hypot(ex,ey,ez),up=atan2(ey,ex)
  d=join(d,max(e-eyeSize-.0030,(up+.72)*.034,-(e-eyeSize+.004)),.006)
  // Nose.
  let q=egg(x,y,z,n[0],n[1],0,r*(1+.25*k.noseLong),r*.94,r*1.06*k.noseWide)
  q=join(q,rod(x,y,z,[.100+k.bridge*.010,1.7050,0],[n[0]-r*.35,n[1]+r*.25,0],.0115+.002*k.bridge,r*.62),.016)
  q=join(q,egg(x,y,s,n[0]-r*.62,n[1]-r*.20,r*.80*k.noseWide,r*.52,r*.46,r*.44),.010)
  q=cut(q,egg(x,y,s,n[0]-r*.30,n[1]-r*.98,r*.46,r*.34,r*.22,r*.22),.004)
  d=join(d,q,.012)
  // Ears stand well out.
  if(s>.080){const[a,b]=spin(x,y,-.006,1.676,-.16),c=s-.1235-.18*(-.006-a);let o=egg(a,b,c,-.006,1.678,0,.0250,.0370,.0120);o=join(o,egg(a,b,c,.000,1.6440,-.002,.0125,.0140,.0085),.012);o=cut(o,egg(a,b,c,.000,1.6800,.0115,.0165,.0265,.0100),.005);d=join(d,o,.010)}
  // Neck.
  let c=section(x+.012-(y-1.45)*.12,z,.058*k.neck,.062*k.neck,.060*k.neck,2.1);c=both(max(c,1.397-y),y-1.600,.03);if(!w)c=join(c,egg(x,y,z,.044*k.neck,1.492,0,.010,.013,.010),.012)
  return join(d,c,.014)}
}
// How much a place matters when the mesh is thinned.
export const headCare=(x,y,z)=>{const s=abs(z);if(y<1.5)return .6;const f=ramp(.04,.08,x);let c=1+f*3;if(f>.3)c+=14*bell(y,1.650,.030)*bell(s,0,.035)+7*bell(y,1.586,.022)*bell(s,0,.045)+9*bell(hypot(x-eye[0],y-eye[1],s-eye[2]),.036,.006);if(s>.112)c+=5;if(y>1.78&&x<.06)c=.3;return c}
export const headBounds=[[-.170,1.392,-.165],[.200,1.875,.165]]
// What moves on a face: the lids on their own joint, the brows wherever the mood puts them.
export const lids=w=>[1,-1].flatMap(g=>{const lid=(x,y,z)=>{const ex=x-eye[0],ey=y-eye[1],e=hypot(ex,ey,z*g-eye[2]);let a=atan2(ey,ex);if(a<-1.9)a+=Math.PI*2;return[e,a]}
 const b=[[eye[0]-.042,eye[1]-.042,g*eye[2]-.042],[eye[0]+.046,eye[1]+.046,g*eye[2]+.042]]
 const out=[{f:(x,y,z)=>{const[e,a]=lid(x,y,z);return max(abs(e-eyeSize-.0017)-.0012,(.62-a)*.034,(a-3.6)*.034)},b,step:.0019,n:[420,150,44,0],slot:'Skin',lid:1}]
 if(w)out.push({f:(x,y,z)=>{const[e,a]=lid(x,y,z),o=z*g-eye[2];return max(abs(e-eyeSize-.0028-.0045*ramp(-.012,.030,o))-.0021-.0025*ramp(-.01,.03,o),abs(a-.60)*.034-.0026,abs(o)-.0320)},b,step:.0016,n:[220,70,20,0],slot:'Prop',lid:1})
 return out})
export const brows=w=>[1,-1].map(g=>({f:(x,y,z)=>{const s=z*g,t=clamp((s-.014)/.066),cy=1.7490+(w?.0060:.0025)*Math.sin(t*2.6)-(w?.004:.002)*t,k=(w?.0046:.0082)*(.72+.6*bell(t,.35,.45))*ramp(1.08,.75,t);const face=skull(x,y,z);const u=max(.011-s,s-.082);return max(egg(x,y,s,mix(.1195,.0960,t*t),cy,clamp(s,.014,.079),.0085+k*.35,k,.010),u)},b:[[.060,1.722,g>0?.004:-.090],[.142,1.778,g>0?.090:-.004]],step:.0021,n:[260,90,30,0],slot:'Brow',brow:1}))
