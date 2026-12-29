// Studio head studies. Distances are in metres, in the rest space of people.bin.
// Both sides use the same skeleton and colour slots. The optional design uniforms
// are zero for the original preview, including every figure on the Moves page.
export const designs = {
 Rowan: {seed:29,jaw:.38,chin:.32,nose:-.25,cheek:.37,brows:-.22,eye:.17,freckles:.46,beard:.26},
 Mira: {seed:5,jaw:-.32,chin:-.12,nose:.14,cheek:.68,brows:.32,eye:.23,freckles:.17,beard:0},
 Ellis: {seed:31,jaw:.57,chin:.29,nose:-.29,cheek:-.26,brows:.43,eye:.04,freckles:.31,beard:.48},
 Nell: {seed:44,jaw:-.47,chin:.33,nose:-.17,cheek:.32,brows:.14,eye:.2,freckles:.9,beard:0},
 Leon: {seed:25,jaw:-.14,chin:.21,nose:-.33,cheek:.29,brows:.19,eye:.1,freckles:.12,beard:.62},
 Iona: {seed:0,jaw:.34,chin:-.37,nose:.31,cheek:.63,brows:.23,eye:.19,freckles:.41,beard:0}
}
export const muscles=['mouth','smile','brow','slant','lids','gaze','above','twistFace','clench']
// First five values in each reference pose follow Figures::feel in gestures.inc.
// A fixed instant makes a repeatable comparison with a moving expression.
const poses={
 Normal:[[0,0,0,0,0],[0,.08,-.15,.05,.08,0,0,.09,0]],
 Fear:[[.74,-.75,.95,.55,-.30],[.67,-.64,.51,.87,-.47,.41,.25,.14,.04]],
 Hurt:[[.34,-.55,-.1,.7,1],[.29,-.54,-.51,.67,.83,-.29,-.4,.78,.94]],
 Shock:[[.78,-.1,1.15,.12,-.38],[.94,-.1,.89,.09,-.65,0,.26,0,0]],
 Anger:[[.24,-.7,-.55,-.75,.14],[.17,-.52,-.63,-.97,.3,0,.09,-.18,.95]],
 Grief:[[0,-.8,.1,.75,.3],[.04,-.94,-.08,.98,.36,-.32,-.64,.21,.12]],
 Relief:[[.15,.85,.25,.1,.05],[.19,.84,.02,.34,.26,-.15,.18,-.24,.07]],
 Laugh:[[.72,1,.45,.15,.55],[.7,1,.28,.13,.62,0,.08,.15,0]]
}
export const emotions=Object.keys(poses)
export function expression(name,original=false){
 const a=poses[name][original?0:1]
 return Object.fromEntries(muscles.map((m,i)=>[m,a[i]??0]))
}
export const uniforms=`
uniform vec4 profileA,profileB,expressionA;
`
export const sculpt=`
 if(expressionA.w>0.5 && p.y>1.49){
  float d=abs(p.z),side=sign(p.z),front=smoothstep(.02,.085,p.x);
  float open=face.x,pain=expressionA.y*side;
  if(code.x==21u){p=vec3(0.,1.69,0.);}
  else if(s==7u){
   p.x-=.004*smoothstep(.074,.124,p.x);
  }
  else if(s==13u){
   float u=clamp((d-.012)/.075,0.,1.);
   p.y=1.737+(p.y-1.749)*(1.+.45*profileB.x)+.020*face.z-.005*pain+.004*(.5-u)
       -.046*(u-.40)*face.w+.009*sin(3.14159*u)+.003*side*expressionA.y;
   p.z-=side*(.004*expressionA.z+.003*face.w);
   p.x+=.004+.0015*abs(face.w);
  }else if(s==0u||s==1u){
   float jaw=(1.-smoothstep(1.565,1.65,p.y))*smoothstep(1.49,1.53,p.y);
   float tip=exp(-dot((p-vec3(.137,1.653,0.))/vec3(.051,.029,.032),(p-vec3(.137,1.653,0.))/vec3(.051,.029,.032)));
   float cheek=exp(-dot(vec2((d-.071)/.039,(p.y-1.63)/.031),vec2((d-.071)/.039,(p.y-1.63)/.031)))*front;
   float chin=front*(1.-smoothstep(1.527,1.581,p.y))*smoothstep(1.49,1.51,p.y);
   p.z*=1.+profileA.x*.21*jaw+profileA.w*.105*cheek+profileA.z*.24*tip;
   p.x+=tip*profileA.z*.034+cheek*(.012*profileA.w+.008*max(0.,face.y))+chin*.016*profileA.y;
   // Taper the very end of long noses without flattening the bridge.
   p.x-=.56*max(0.,p.x-.134)*(1.-smoothstep(.018,.046,d));
   p.y+=cheek*(max(0.,face.y)*.006+.005*expressionA.z)-chin*.019*profileA.y;
   float lower=front*(1.-smoothstep(1.547,1.595,q.y))*smoothstep(1.49,1.51,q.y);
   p.y-=open*.026*lower;
   float corner=front*exp(-dot(vec2((d-.036)/.021,(q.y-1.587)/.023),vec2((d-.036)/.021,(q.y-1.587)/.023)));
   p.y+=corner*(.006*face.y+.004*pain);
   p.x+=corner*(.004*expressionA.z-.003*open);
   p.x-=open*.012*lower;
   p.z+=expressionA.y*.007*lower;
  }
 }else`
export const paint=`
 if(expressionA.w>.5){
  float g=sign(q.z),tight=expressionA.z,shear=expressionA.y;
  float lid=clamp(expressionA.x+shear*g*.28*(1.-smoothstep(.83,1.,expressionA.x)),-.72,1.);
  float open=face.x;
  if(slot==7u){
   // The lid follows the curved surface of the eyeball. Lift the lower lid
   // when smiling, keep one eye open just a crack during a wince.
   vec2 d=vec2(side-.0465,q.y-1.70);
   float u=d.x/.034,arch=sqrt(max(0.,1.-u*u));
   float seam=(-.0035+.003*max(0.,face.y))*(1.-u*u)+.003*u;
   float top=seam+arch*(1.-lid)*(.018+.006*profileB.y)-tight*.003*arch;
   float bottom=seam-arch*(1.-lid)*(.010+.004*profileB.y);
   float edge=min(top-d.y,d.y-bottom);
   vec2 e=vec2(q.z-g*.047-mood.x*.015,q.y-1.699-mood.y*.013);
   float radius=.015*(1.+profileB.y*.21),r=length(e)/radius;
   vec3 iris=colour[7]*mix(.54,1.53,smoothstep(-.006,.012,-e.y));
   iris*=.94+.12*dot(e,e)/max(.0001,radius*radius);
   iris*=1.-.62*smoothstep(.76,1.,r);
   iris=mix(vec3(.008,.006,.008),iris,smoothstep(.49,.55,r+face.z*.08));
   vec3 eyeWhite=vec3(.80,.77,.70)*(.65+.35*smoothstep(.0,.016,edge));
   vec3 ball=mix(iris,eyeWhite,smoothstep(.97,1.03,r));
   ball*=1.-.25*exp(-max(0.,top-d.y)*190.);
   ball+=vec3(1.35)*(1.-smoothstep(.0021,.0034,length(e-vec2(.004,.006))));
   ball+=vec3(.4)*(1.-smoothstep(.0006,.0016,length(e+vec2(.004,.005))));
   float lash=1.-smoothstep(.0008,.0027,abs(d.y-top));
   a=mix(colour[0]*vec3(.94,.79,.76),ball,smoothstep(-.0006,.0006,edge)*smoothstep(.0,.06,arch));
   a=mix(a,colour[1]*.23,.83*lash*arch);
   float water=(1.-smoothstep(.0003,.0015,abs(d.y-bottom)))*arch;
   a+=vec3(.13,.075,.058)*water*(1.-max(0.,lid));
   shine=.24*smoothstep(.0,.003,edge);
  }
  if(slot==0u&&q.y>1.5&&q.x>.025){
   vec2 b=vec2((side-.073)/.039,(q.y-1.636)/.031);
   float blush=exp(-dot(b,b)),front=smoothstep(.045,.088,q.x);
   a*=mix(vec3(1.),vec3(1.06,.59,.58),(.19+.24*tight)*blush);
   a*=1.-.24*exp(-abs(q.y-1.666)*90.)*(1.-smoothstep(.025,.05,abs(side-.047)));
   vec2 grid=vec2(q.z,q.y)*190.;
   vec2 cell=floor(grid);float id=h(vec3(cell,7.));
   vec2 dotPos=fract(grid)-.22-.56*vec2(id,h(vec3(cell,13.)));
   a*=1.-profileB.z*(.69*blush+.07)*smoothstep(.54,.89,id)*(1.-smoothstep(.035,.12+.13*h(vec3(cell,23.)),length(dotPos)));
   a=mix(a,colour[1],profileB.w*.58*front*(1.-smoothstep(1.548,1.615,q.y-.6*max(0.,side-.04)))*(.56+.44*h(floor(q*800.))));
   float crease=abs(q.y-1.725-.009*side/.06);
   float worry=smoothstep(.28,.78,face.w);
   float bridge=(1.-smoothstep(.005,.018,abs(side-.011)));
   float orbital=length(vec2((side-.047)/.041,(q.y-1.699)/.035));
   a*=1.-.115*front*exp(-abs(orbital-1.)*4.)*(1.-smoothstep(1.71,1.73,q.y));
   a*=1.-.19*worry*bridge*exp(-crease*105.)*front;
   float fold=abs(q.y-1.626+1.35*(side-.031));
   a*=1.-.17*(tight+max(0.,face.y))*exp(-fold*310.)*smoothstep(.03,.058,side)*front;
   // A curved upper lip, lower lip, tongue and two separate rows of teeth.
   float width=.039+.007*face.y+.007*tight-.003*open;
   float u=q.z/width,k=max(0.,1.-u*u),arch=sqrt(k);
   float line=1.585+face.y*.014*(u*u-.38)+.011*shear*u;
   float hi=line+(.008*open+.002*tight)*k-.0014*exp(-u*u*26.);
   float lo=line-(.031-.005*max(0.,face.y))*open*arch;
   float inner=min(hi-q.y,q.y-lo)+.0012*k;
   float border=1.-smoothstep(1.,1.13,abs(u));
   float lip=smoothstep(-.008*k-.002,-.001,inner)*border;
   a=mix(a,a*vec3(.86,.37,.35)+vec3(.024,.002,.003),.72*lip);a+=vec3(.062,.036,.03)*border*k*exp(-abs(q.y-lo+.002)*630.);
   float tooth=(.001+open*.005+tight*.001)*smoothstep(.02,.23,open);
   vec3 cavity=mix(vec3(.039,.006,.009),vec3(.45,.066,.07),smoothstep(.72,1.,(hi-q.y)/max(.001,hi-lo))*k);
   float teeth=1.-smoothstep(tooth-.0007,tooth+.0007,hi-q.y);
   teeth=max(teeth,tight*(1.-smoothstep(.002,.004,q.y-lo)));
   teeth*=1.-.51*tight*exp(-abs(q.y-line+.002)*890.);
   float divide=1.-smoothstep(.0,.125,abs(fract(abs(q.z)*112.+.5)-.5));
   cavity=mix(cavity,vec3(.84,.77,.66)*(.62+.38*k)*(1.-.17*divide),teeth);
   a=mix(a,cavity,border*smoothstep(-.0016,.0001,inner)*smoothstep(.0,.11,open));
   a=mix(a,vec3(.031,.006,.005),border*(1.-smoothstep(.0006,.002,abs(q.y-line)))*(1.-smoothstep(.005,.13,open)));
  }
 }else`

// Individual performances stay editable. Their reference side always shows
// the same fixed sample of the game's pose for the chosen emotion.
const performances={
 Mira:{
  Normal:{smile:.31,brow:.09,gaze:-.15},
  Fear:{mouth:.38,smile:-.3,brow:.72,slant:.5,lids:-.32,gaze:-.52,above:.44,twistFace:-.37},
  Hurt:{mouth:.6,smile:-.51,brow:-.37,slant:.83,lids:1,twistFace:-.34,clench:.29}
 },
 Ellis:{
  Normal:{smile:-.22,lids:.29,slant:-.18,brow:-.24},
  Fear:{mouth:.25,smile:-.81,brow:.24,slant:.89,lids:-.17,gaze:.11,above:-.21,clench:.76},
  Hurt:{mouth:.08,smile:-.92,lids:.97,brow:-.64,slant:.49,twistFace:-.44,clench:.65}
 },
 Nell:{
  Normal:{smile:.39,slant:.19,brow:.06,gaze:.16},
  Fear:{mouth:.97,smile:-.43,brow:.76,slant:.78,lids:-.59,gaze:0,above:.39},
  Hurt:{mouth:.48,smile:-.15,lids:.71,twistFace:-.79,brow:-.46,slant:-.34,clench:.81}
 },
 Leon:{
  Normal:{smile:.14,slant:-.12,brow:-.23},
  Fear:{mouth:.54,smile:-.26,brow:.36,slant:.65,lids:-.22,gaze:-.54,twistFace:.43,above:.05},
  Hurt:{mouth:.18,smile:-.64,brow:-.48,slant:-.58,lids:.92,twistFace:.53,clench:1}
 },
 Iona:{
  Normal:{smile:.16,brow:.12,slant:.08},
  Fear:{mouth:.19,smile:-.63,brow:.36,slant:.89,lids:-.4,gaze:.17,above:.1,twistFace:-.2},
  Hurt:{mouth:.45,smile:-.65,brow:-.36,slant:.68,lids:.59,gaze:-.24,twistFace:-.5,clench:.15}
 }
}
export function performancePose(name,mood){
 return {...expression(mood),...performances[name]?.[mood]}
}
