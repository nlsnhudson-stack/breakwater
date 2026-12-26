constexpr char burstVS[]=R"LONDON(
layout(location=0) in vec4 event;
layout(location=1) in uvec2 ink;
layout(location=2) in vec2 stamp;
layout(location=3) in vec3 impulse;
out vec2 uv;
flat out vec4 tone;
flat out vec2 life;
flat out int style;
flat out vec2 turned;
flat out vec4 soft;
// Smoke thins as one comes up to it, by how far off it is and not by where one
// looks. Only what is level with the eye itself is kept from filling the view.
#ifdef ROOF_AT
#define DUSTY(p) (.03+1.12*(p))
#else
#define DUSTY(p) (.26+(p))
#endif
float beside(vec3 p,float from,float to){vec3 d=p-eye;return smoothstep(from,to,length(d))*smoothstep(.15,.6+to*.12,dot(d,aim));}
void main(){
 const int corners[6]=int[6](0,1,2,2,1,3);
 int k=corners[gl_VertexID%6],j=gl_VertexID/6;
 uv=vec2(k&1,k>>1)*2.-1.;
 float age=max(0.,seconds-stamp.x);
 bool cloud=(ink.y&1048576u)!=0u;
 if(!cloud&&j>=2&&age>1.22&&((ink.y&255u)!=7u||j%5!=0)){gl_Position=vec4(2.,2.,2.,1.);return;}
 vec2 key=vec2(stamp.y,float(j)+.22);
 float a=hash(key+3.7),b=hash(key.yx+.1),c=hash(key);
 float theta=a*6.2831853;
 vec3 dir=vec3(cos(theta),0.,sin(theta)),p=event.xyz;
 vec3 base=linearPaint(rgb(ink.x));
 uint kind=ink.y&255u;
 float power=event.w;
 float speed=length(impulse);
 vec3 travel=impulse/max(speed,.001);
 float pressure=clamp(speed*.052,0.,1.)*power;
 bool roller=(ink.y&131072u)!=0u;
 bool mortar=(ink.y&262144u)!=0u;
 bool soot=ink.y==257u;
 bool pane=kind==5u;
#ifdef ROOF_AT
 int flecks=int(4.+11.*power);if((ink.y&8388608u)!=0u)flecks=int(8.+41.*power);if(quality2.w>15.5)flecks=flecks*(int(quality2.w)>31?35:65)/100;
#else
 int flecks=int(13.+37.*sqrt(power));
#endif
 // A knock throws a few bits and that is all. Brick and stone give a short puff.
 bool crisp=(ink.y&2097152u)!=0u;
 if(crisp){flecks=int(3.+3.5*power);if(j<2&&(j==1||(kind!=0u&&kind!=3u))){gl_Position=vec4(2.,2.,2.,1.);return;}}
 if(!cloud&&!soot&&j>=2&&j>flecks){gl_Position=vec4(2.,2.,2.,1.);return;}
 soft=vec4(0.);
 style=j<2?0:((kind==4u||kind==5u)?2:1);
 if(style==0&&j==1&&(ink.y&524288u)==0u)age=max(0.,age-(.067+.26*b));
 life=vec2(age,c);
 vec2 extent;
 float spin;
 if(cloud){
  // The great slow cloud of a falling building. It bursts out low along the
  // ground, climbs as it loses its push, and thins from the edges inward.
  if(kind==4u){
   // Something burning thrown clear, and the smoke it draws through the air.
   float gone=age-float(j)*(.011+.0011*float(j)),stay=age-gone,flight=.9+.8*c;
   if(gone<0.||stay>.95||j>23){gl_Position=vec4(2.,2.,2.,1.);return;}
   gone=min(gone,flight*1.6);
   float drag=(1.-exp(-.55*gone))/.55;
   p+=impulse*drag;p.y-=4.9*gone*gone;p.y=max(p.y,event.y-1.);
   p+=vec3(windState.x,.35,windState.y)*stay*.5+(vec3(hash(key+9.),hash(key+5.),hash(key+7.))-.5)*(.10+.55*stay)*power;
   style=9;float hot=exp(-9.*stay)*(1.-smoothstep(.5,1.4,age));
   float width=power*(.13+1.15*sqrt(stay+.002));
   vec3 along=impulse*exp(-.55*gone)-vec3(0.,9.8*gone,0.);vec2 flat2=vec2(dot(along,camX),dot(along,camY));
   extent=vec2(width+length(flat2)*(.007+.0024*float(j)),width*(.8+.3*b));spin=atan(flat2.y,flat2.x+.0001);
   tone=vec4(base*(.55+.4*b),(j==0?1.:.34*exp(-2.6*stay))*(1.-smoothstep(.3,.95,stay))*(1.-smoothstep(1.5,2.9,age)));
   life=vec2(age,c);soft=vec4(0.,0.,0.,hot);
  }else if(kind==2u){
   // A ball of fire. It bursts out, rolls over, and goes to soot as it climbs.
   if(j>4){gl_Position=vec4(2.,2.,2.,1.);return;}
   style=9;float ttl=(1.35+1.25*power)*(.75+.5*c),t=age/ttl;
   if(t>=1.){gl_Position=vec4(2.,2.,2.,1.);return;}
   float burst=1.-exp(-7.5*age),width=power*(.75+1.75*burst+.8*t)*(.66+.6*a);
   vec3 out3=normalize(vec3(dir.x,.25+1.1*b,dir.z));
   p+=impulse*(1.-exp(-3.4*age))/3.4+out3*power*(1.1+1.3*c)*burst;
   p.y+=(1.6+1.7*power)*(age-(1.-exp(-1.6*age))/1.6)+width*.25;
   p.xz+=windState.xy*age*.25;
   spin=theta+age*(1.1-2.2*c)*exp(-.8*age);extent=vec2(width,width*(.86+.2*b));
   float near=beside(p,.5,2.+width*.6);
   tone=vec4(base*(.8+.4*b),smoothstep(0.,.03,age)*(1.-smoothstep(.45,1.,t))*near);
   life=vec2(age,c);soft=vec4(0.,0.,0.,exp(-(2.5-.62*min(power,1.6))*age)*(1.-.30*b));
  }else{
  if(j>4){gl_Position=vec4(2.,2.,2.,1.);return;}
  style=8;
  float ttl=(4.6+3.6*min(power,1.15)+3.6*max(0.,power-1.15))*(.74+.4*c),t=age/ttl;
  if(t>=1.){gl_Position=vec4(2.,2.,2.,1.);return;}
  float push=(1.-exp(-1.15*age))/1.15,grow=1.-exp(-.92*age);
  float width=(1.5+power*3.1)*(.36+.86*grow+.34*t)*(.72+.5*a);
  bool skirt=kind==3u&&impulse.y<speed*.1;
  p+=(impulse*(skirt?.55+.9*c:1.)+dir*(1.2+3.1*b)*power*(skirt?1.9:1.))*push;
  p.xz+=windState.xy*(age-push)*.5+vec2(sin(age*.7+theta),cos(age*.6+theta))*.35*grow;
  p.y+=width*(.3+.42*b)+grow*power*(.8+2.3*c)+age*.16;
  spin=theta+age*(.13-.26*c);
  extent=vec2(width,width*(.78+.2*a));
  if(skirt){extent*=vec2(1.,.62);spin=(a-.5)*.7;p.y-=width*.16;}
  float near=beside(p,.6,2.5+width*.7);
  vec3 color=mix(vec3(.405,.360,.305),base,.24)*(.84+.24*b);
  // The black column a blast leaves: it climbs on its own heat and leans away.
  bool column=kind==1u;
  if(skirt)color*=.74;
  if(column){color=base*(.8+.5*b);p.y+=age*(.5+.6*c);p.xz+=windState.xy*age*.22;}
  tone=vec4(color,(column?smoothstep(.30,1.5,age):smoothstep(0.,.35,age))*(1.-smoothstep(.34,1.,t))*(.34+.3*min(power,1.1))*(column?1.35:1.)*near);
  life=vec2(age,c);
  }
 }else if((ink.y&524288u)!=0u){
  // Fire. Smoke, radiance, flames and embers are born at one point.
  // Exponential drag lets the hot base follow a moving engine, leaving
  // a slower turbulent wake which gradually catches the prevailing wind.
  bool timber=kind==7u,blast=kind==3u,cold=kind==1u;
  if(j>21||(cold&&j>1)){gl_Position=vec4(2.,2.,2.,1.);return;}
  vec3 wind=vec3(windState.x,0.,windState.y);
  float amount=(.17+power)*(blast?1.45:timber?1.16:1.);
  float phase=stamp.x*4.2+dot(event.xz,vec2(.29,.136));
  float curl=sin(phase+age*4.7);
  float coast=(1.-exp(-4.6*age))*.21739;
  if(j==0||cold){
   // Round billows born in the core. The plume first rises under its
   // own buoyancy, rolls over and grows as it entrains cooler air.
   style=5;
   float ttl=1.55+power*.96+c*.39,t=age/ttl;
   if(t>=1.){gl_Position=vec4(2.,2.,2.,1.);return;}
   float swell=1.-exp(-1.22*age);
   float width=(.22+power*.24+(.59+power*1.17)*swell)*(.83+.35*a);
   float lift=(cold?1.28:2.17+power*2.)*(.93+.19*b);
   p+=impulse*coast+wind*(age-coast)*(.27+.12*b);
   p.y+=.32*amount+lift*(.37*age+.73*swell);
   p.xz+=dir.xz*width*.29+vec2(curl,cos(phase+age*3.41))*swell*.31;
   spin=(a-.5)*1.7+age*(b-.5)*1.68;
   extent=width*vec2(1.08,.91+.31*c);
   float fade=smoothstep(.022,.24,age)*(1.-smoothstep(.16,1.,t));
   fade*=beside(p,.12,1.+width*.52);
   vec3 shade=timber?vec3(.115,.096,.081):vec3(.033,.032,.034);
   if(cold)shade=base.r>.5?vec3(.14,.142,.153):base*1.51;
   vec3 coal=mix(shade,vec3(.19,.19,.20),t*t);
   vec3 light=skyLight()+sunlight()*(.034+.084*max(0.,dot(sun,-aim)));
   vec3 heated=vec3(1.05,.184,.012)*(cold?0.:power*exp(-6.1*age));
   tone=vec4(coal*light+heated,fade*(.39+.41*power)*(blast?1.23:cold?.39:1.));
  }else if(j==1){
   // Low-frequency glow, held close to the source even in a crosswind.
   if(age>.235){gl_Position=vec4(2.,2.,2.,1.);return;}
   style=6;
   p+=impulse*(age*(1.-.7*age))+vec3(0.,.34*amount,0.);
   spin=0.;
   extent=amount*vec2(1.12,1.34);
   tone=vec4(2.6,.545,.04,(.092+.057*power)*(1.-smoothstep(.02,.235,age)));
  }else if(j<12){
   bool core=j<5;
   float ttl=(.183+.18*c+.088*power)*(core?.81:1.);
   if(age>=ttl){gl_Position=vec4(2.,2.,2.,1.);return;}
   float t=age/ttl;
   style=4;
   float travelTime=core?age*(1.-.66*age):coast;
   vec3 flow=wind*.28-impulse;
   p+=impulse*travelTime+wind*.28*(age-travelTime);
   p+=dir*(core?.112:.21+.28*b)*amount;
   p.xz+=vec2(curl,.68*cos(phase+age*6.7))*t*.165;
   p.y+=amount*(core?.22:.25+.18*c)+age*amount*(core?.68:1.45+2.03*b)*(timber?.55:1.);
   spin=(a-.5)*.49+.14*curl-clamp(dot(flow,camX)*.068,-.93,.93)*t;
   extent=amount*vec2(core?.43:.16+.19*c,core?.53:.32+.48*b);
   extent*=1.-.49*t;
   if(timber&&!core)extent.y+=.19*amount*t;
   life=vec2(age,c);
   tone=vec4(t,core?1.:0.,power,(1.-smoothstep(.36,1.,t))*(core?.87:.78));
  }else{
   // Flecks cool from white-hot to dull red as drag and gravity take
   // over. Orient the little streak along the projected trajectory.
   float ttl=.34+.82*b;
   if(age>=ttl){gl_Position=vec4(2.,2.,2.,1.);return;}
   style=7;
   float t=age/ttl;
   float drag=(1.-exp(-2.45*age))*.40816;
   vec3 start=impulse+dir*(.64+2.28*c)*amount;
   vec3 buoyant=wind*.34+vec3(0.,(2.42+3.47*b)*amount,0.);
   p+=start*drag+buoyant*age;
   p.y+=.11*amount-2.63*age*age;
   p.xz+=dir.zx*vec2(1.,-1.)*.137*sin(theta+age*10.)*t;
   vec3 v=start*exp(-2.45*age)+buoyant-vec3(0.,5.26*age,0.);
   spin=atan(dot(v,camY),dot(v,camX)+.0001);
   float radius=(.005+.013*a)*(.52+power)*(1.-.51*t);
   extent=vec2(radius+min(.072,length(v)*.0051),radius);
   tone=vec4(mix(vec3(7.,2.77,.31),vec3(2.31,.133,.008),t),
              (1.-smoothstep(.37,1.,t))*(.72+.25*sin(28.*age+theta)));
  }
 }else if((ink.y&8388608u)!=0u){
  // Sparks: white-hot, thrown hard, slowed by the air and pulled down.
  float ttl=(.22+.95*b*b)*(.45+.6*power),t=age/ttl;
  if(t>=1.||j<2){gl_Position=vec4(2.,2.,2.,1.);return;}
  vec3 out3=normalize(dir+vec3(0.,1.5*hash(key+7.1)-.35,0.));
  vec3 launch=out3*power*(5.+24.*c*c)+impulse*(.30+1.0*hash(key+2.3));
  float drag=1.5+1.6*b,left=exp(-drag*age);
  p+=launch*((1.-left)/drag)+vec3(0.,-4.2*age*age,0.);
  vec3 v=launch*left-vec3(0.,8.4*age,0.);
  style=7;spin=atan(dot(v,camY),dot(v,camX)+.0001);
  float thin=(.006+.011*power*a)*(1.-.55*t);
  extent=vec2(thin+min(.34,length(v)*.0085),thin);
  tone=vec4(mix(vec3(9.,5.2,1.7),vec3(3.2,.42,.03),smoothstep(.05,.75,t)),1.-smoothstep(.55,1.,t));
 }else if(style==0){
  bool low=j==1;
  float ttl=(soot?1.17:.74)+(soot?1.75:1.45)*power*(.73+.31*c);
  if(roller)ttl=1.3+1.54*power;
  else if(pane)ttl*=.56;
  if(mortar&&!pane)ttl=1.48+1.11*power+.19*c;
  float fade=smoothstep(0.,.082,age)*(1.-smoothstep(.15,ttl,age));
#ifdef ROOF_AT
  float size=(.44*min(1.,power*3.)+power*2.89)*(.23+1.19*sqrt(age/ttl));
#else
  float size=(.44+power*2.89)*(.23+1.19*sqrt(age/ttl));
#endif
  vec3 wind=vec3(.42*windState.x,low?.18:.66,.42*windState.y);
  wind.xz+=vec2(.68,1.87)*(.15*sin(seconds*.72+p.y*.088+p.z*.034)+.06*cos(seconds*.43+p.x*.027));
  vec3 start=dir*(.65+power)*(1.25+1.84*b);
  start+=travel*pressure*(low?4.2:7.8);
  if(roller){
   size*=low?2.16:1.83;
   start=dir*(low?7.:4.)*power+travel*(low?6.:2.)*pressure;
   start.y=low?.18:.86;
   wind.y+=low?.1:1.42;
  }
  if(mortar){
   // Collapsing brickwork sheds compact packets. A faster, low front
   // spreads along the pavement, leaving slow chalk suspended behind it.
   size*=roller?.59:.56;
   start*=roller?.82:.54;
   wind.y*=low?.51:.83;
   wind.xz+=.58*dir.xz*vec2(cos(age*2.+theta),sin(age*1.9+theta));
  }
  if(soot){wind.y+=1.32;start*=.46;size*=.77;}
  if(pane){size*=.61;start+=dir*power*3.1;}
  float initial=(1.-exp(-1.17*age))*.855;
  p+=wind*(age-initial)*(.66+c*.64)+start*initial;
  p.y+=size*(low?.12:.31+.53*b)+age*.18*sin(theta+age*4.);
  p.xz+=vec2(dir.z,-dir.x)*(.36*age*sin(age*3.+theta));
  spin=low?.33*(b-.5)+.15*age:theta+age*(.25-.5*c);
  extent=vec2(size*(low?1.26:1.),size*(low?.46+.25*a:.92+a*.38));
  if(roller&&low){extent*=vec2(1.41,.68);spin=.085*sin(age*3.+theta);}
  vec3 color=mix(vec3(.39,.334,.28),base,.31);
  if(kind==1u||kind==8u)color*=vec3(.76,.65,.51);
  if(kind==3u)color*=vec3(1.13,.835,.71);
  if(kind==5u)color=vec3(.34,.424,.465);
  if(roller)color=mix(color,vec3(.59,.51,.43),.28);
  if(mortar)color=mix(color,vec3(.47,.407,.322),.37);
  if(soot)color=mix(color,base,.65);
  float close=beside(p,.4,2.2+size*.45);
  tone=vec4(color,(low?.2:.3)*fade*DUSTY(power)*(roller?1.91:pane?.25:soot?1.27:1.)*close);
  if(mortar)tone.a*=roller?.84:.68;
#ifdef ROOF_AT
  // Torn metal and glass give off a wisp of grey, not a cloud of paint.
  if(crisp){extent*=.42;tone.a*=.5*(1.-smoothstep(.35,1.3,age));}
  if((kind==4u||kind==5u)&&!soot){extent*=.55;tone.rgb=mix(tone.rgb,vec3(.36,.35,.34),.8);tone.a*=.30;}
#endif
 }else{
  bool paper=kind==7u&&j%5==0;
#ifdef ROOF_AT
  // The flash of a gun and a round on metal: sparks, and nothing solid.
  if(kind==4u&&power<.075&&j%5!=0){gl_Position=vec4(2.,2.,2.,1.);return;}
#endif
  if(age>(paper?2.26:1.22)){gl_Position=vec4(2.,2.,2.,1.);return;}
  float t=age;
  float y=(1.46+power*5.28)*(.47+c);
  float drag=(kind==5u?.84:kind==8u?1.73:.39)+.37*b;
  float coast=(1.-exp(-t*drag))/drag;
  float lift=t*(y-(kind==8u?3.88:5.66)*t);
  // Jet entrainment falls off with drag. Backscatter a minority of chips.
  float burst=(pane?1.42:1.)*(.35+.65*c);
  vec3 launch=dir*(1.94+b*9.32)*power+travel*pressure*burst*(a<.18?-4.7:13.6);
  vec3 breeze=vec3(windState.x,0.,windState.y);
  p+=launch*coast+breeze*(t-coast)*.55;
  if(kind==8u)p.xz+=vec2(sin(5.*t+theta),cos(6.*t+theta))*t*.38;
  p.y+=.036+lift;
  float size=(.025+.115*power)*(.28+.8*a)*(j>12?.53:1.);
  if(crisp){size=min(size,.045);base=mix(base,vec3(dot(base,vec3(.33))),.45);}
  if(paper){
   p=event.xyz+dir*(.45+1.6*power)*(1.-exp(-2.3*t))+breeze*.59*t;
   p.y+=.08+power*t*(3.75-1.83*t)+.18*sin(t*8.+theta);
   p.xz+=.23*vec2(cos(t*6.+theta),sin(t*4.2+theta));size=.079+.061*a;
  }
  spin=0.;
  extent=vec2(size*1.12);
  // A small solid piece, turning over as it flies. The fragment stage
  // finds which of its faces is seen and lights that one.
  life=vec2(age*(5.+11.*b)+theta,c);
  tone=vec4(kind==5u?vec3(.2,.31,.35):base*(.7+.5*b),1.-smoothstep(.86,1.22,age));
  if(pane){
   extent*=1.15+.5*c;tone.a*=.74;
  }
  if(kind==4u&&j%5==0){
   // A grinding metal contact throws a few brief incandescent streaks.
   float hot=1.-smoothstep(.04,.43,age);
   if(hot<=.01){gl_Position=vec4(2.,2.,2.,1.);return;}
   style=7;spin=atan(dot(launch,camY)+y-9.81*t,dot(launch,camX)+.0001);
   extent=size*vec2(.6+(1.3+pressure*1.6)*hot,.16);
   tone=vec4(vec3(5.2,2.3,.5),hot);
  }
  if(paper){spin=theta+t*4.3;extent=vec2(size,size*(.17+.65*abs(sin(theta+5.*t))));tone=vec4(.94,.88,.78,1.-smoothstep(1.5,2.26,age));style=3;}
 }
 if(tone.w<.002){gl_Position=vec4(2.,2.,2.,1.);return;}
 turned=vec2(cos(spin),sin(spin));
#ifdef ROOF_AT
 // Dust thins out where it meets a wall or the street, and takes the light of
 // a blast close by.
 if(style==0||style==5||style==6||style==8){
  soft.w=clamp(extent.x*.42,.06,2.6);
  for(int q=0;q<int(wideData.z);q++)if(flashes[q].w<0.){
   vec3 d=flashes[q].xyz-p;float d2=dot(d,d);
   if(d2<3600.)soft.rgb+=vec3(1.,.50,.19)*-flashes[q].w*sq(1.-d2/3600.)/(30.+d2)*(style==5?.10:.34);
  }
 }
#endif
 vec2 offset=mat2(turned.x,turned.y,-turned.y,turned.x)*(extent*uv);
 gl_Position=camera(p+camX*offset.x+camY*offset.y);
}
)LONDON";
constexpr char burstFS[]=R"LONDON(
layout(early_fragment_tests) in;
layout(binding=10) uniform sampler2D dustLattice;
// The same integer-lattice corners and cubic interpolation as noise().
// Texture filtering performs the two linear interpolations per octave.
float dustNoise(vec2 p){
 if(wideData.w<.5||wideData.w>1.5)return noise(p);
 vec2 i=floor(p),f=fract(p); f*=f*(3.-2.*f);
 return textureLod(dustLattice,(i+64.5+f)/384.,0.).r;
}
in vec2 uv;
flat in vec4 tone;
flat in vec2 life;
flat in int style;
flat in vec2 turned;
flat in vec4 soft;
layout(location=20) uniform float coarse;
#ifdef ROOF_AT
layout(binding=2) uniform sampler2D standing;
#endif
out vec4 outColour;
// How a round puff takes the light: bright towards the sun, shaded beneath.
vec3 puffLight(vec2 q,float rough){
 vec2 v=vec2(turned.x*q.x-turned.y*q.y,turned.y*q.x+turned.x*q.y);
 vec3 n=normalize(camX*v.x+camY*v.y-aim*(.35+.75*sqrt(max(0.,1.-dot(v,v))))+vec3(0.,rough,0.));
 float lit=clamp(dot(n,sun)*.62+.38,0.,1.);
 return skyLight()*(.62+.3*n.y)+sunlight()*(.05+.34*lit*lit);
}
void main(){
 float opacity=tone.a;vec3 color=tone.rgb;
#ifdef ROOF_AT
 if(soft.w>0.&&style!=9){
  float wall=texelFetch(standing,ivec2(gl_FragCoord.xy*coarse),0).r;
  opacity*=smoothstep(0.,soft.w,nearZ/max(wall,1.e-7)-nearZ/gl_FragCoord.z);
  if(opacity<.003)discard;
 }
#endif
 if(style==9){
  float edge=1.-dot(uv,uv);if(edge<=.01)discard;
  vec2 p=uv*1.7+life.y*71.+life.x*vec2(.10,-.22);
  float w=dustNoise(p*.8+life.x*.35);p+=vec2(w,-w)*.95;
  float f=.47*dustNoise(p)+.28*dustNoise(p*2.4+3.1)+.16*dustNoise(p*5.6-life.x*.4)+.09*dustNoise(p*12.7+5.);
  vec2 up=vec2(dot(sun,camX),dot(sun,camY));up=vec2(turned.x*up.x+turned.y*up.y,-turned.y*up.x+turned.x*up.y)*.4;
  float billow=clamp(.5+2.3*(f-.6*dustNoise(p+up)-.4*dustNoise((p+up*.4)*2.4+3.1)),0.,1.);
  opacity*=smoothstep(.0,.62,edge*1.35+1.7*(f-.56))*smoothstep(0.,.22,edge);
#ifdef ROOF_AT
  float wall=nearZ/max(texelFetch(standing,ivec2(gl_FragCoord.xy*coarse),0).r,1.e-7);
  opacity*=smoothstep(0.,.5,wall-nearZ/gl_FragCoord.z);
#endif
  if(opacity<.003)discard;
  // Hottest in the folds, where the soot has not yet closed over it.
  float heat=soft.w*1.22+(.50-f)*2.3*smoothstep(.02,.28,soft.w)+.10*edge-.10;
  color*=puffLight(uv*.95,(f-.5)*2.6)*(.45+.8*billow);
  color=mix(color,vec3(1.25,.095,.006),smoothstep(.16,.42,heat)*.9);
  color=mix(color,vec3(3.4,.62,.030),smoothstep(.38,.78,heat));
  color=mix(color,vec3(5.2,1.95,.26),smoothstep(.74,1.10,heat));
  color=mix(color,vec3(7.6,5.4,3.1),smoothstep(1.12,1.75,heat));
 }else if(style==4){
  // Distort two ascending noise octaves with a lower frequency eddy.
  // A stepped contour keeps the torn tips in scale with the voxel world.
  vec2 q=floor(uv*27.+.5)/27.;
  float h=q.y*.5+.5;
  vec2 flow=q*vec2(2.43,2.92)+vec2(139.*life.y,-9.7*life.x);
  float twist=dustNoise(flow*.64);
  q.x+=h*.61*(twist-.5);
  float ripple=.66*dustNoise(flow+twist)+.34*dustNoise(flow*2.63-vec2(0.,life.x*7.1));
  float edge=sq(q.x*(.78+h*.94))+sq(q.y)+(.52-ripple)*(.74+h*.75);
  opacity*=1.-smoothstep(.56,.96,edge);
  opacity*=1.-smoothstep(.86,1.,max(abs(uv.x),abs(uv.y)));
  float heat=clamp(1.08+.24*tone.g-.45*tone.r-.82*edge-.52*h,0.,1.);
  color=mix(vec3(1.75,.048,.002),vec3(4.76,.63,.013),smoothstep(.04,.59,heat));
  color=mix(color,vec3(6.3,2.82,.53),smoothstep(.53,1.,heat));
 }else if(style==5){
  float r=dot(uv,uv);if(r>.99)discard;
  vec2 q=uv*2.13+life.y*131.+life.x*vec2(.16,-.46);
  float swirl=dustNoise(q*.83+life.x*.21);
  q+=vec2(swirl,-swirl)*.89;
  float billow=.57*dustNoise(q)+.3*dustNoise(q*2.55)+.13*dustNoise(q*6.8);
  float density=1.-r+.83*(billow-.66);
  opacity*=smoothstep(.0,.82,density)*(1.-smoothstep(.73,.99,r));
  color*=.55+.66*billow+.29*uv.y;
  color+=vec3(.077,.073,.071)*skyLight()*smoothstep(.43,.96,r)*billow+soft.rgb*.2*billow;
 }else if(style==6){
  opacity*=sq(max(0.,1.-dot(uv,uv)));
 }else if(style==7){
  opacity*=1.-smoothstep(.27,1.,dot(uv,uv));
 }else if(style==0){
  float edge=1.-dot(uv,uv);
  if(edge<=.01)discard;
  vec2 p=uv*2.65+life.y*24.+life.x*vec2(.38,-.51);
  float f=.59*dustNoise(p)+.29*dustNoise(p*3.4)+.12*dustNoise(p*8.3-life.x);
  // Eaten away from the rim inward by its own swirls, never a clean disc.
  float body=edge*1.25+1.5*(f-.56);
  opacity*=smoothstep(.04,.95,body)*smoothstep(0.,.3,edge);
  color*=(puffLight(uv*.94,(f-.5)*1.7)+soft.rgb)*(.7+.55*f);
 }else if(style==8){
  float edge=1.-dot(uv,uv);
  if(edge<=.01)discard;
  vec2 p=uv*1.9+life.y*57.+life.x*vec2(.05,-.09);
  float w=dustNoise(p*.7+life.x*.06);p+=vec2(w,-w)*.8;
  float f=.5*dustNoise(p)+.29*dustNoise(p*2.3+3.1)+.14*dustNoise(p*5.1)+.07*dustNoise(p*11.);
  // Each billow shades the one behind it, on the side away from the sun.
  vec2 up=vec2(dot(sun,camX),dot(sun,camY));up=vec2(turned.x*up.x+turned.y*up.y,-turned.y*up.x+turned.x*up.y)*.42;
  float g=.62*dustNoise(p+up)+.38*dustNoise((p+up*.45)*2.3+3.1);
  float billow=clamp(.5+2.1*(f*1.08-g),0.,1.);
  float body=edge*1.2+1.75*(f-.6);
  opacity*=smoothstep(.0,1.05,body)*smoothstep(0.,.36,edge);
  color*=(puffLight(uv*.95,(f-.5)*2.6)*(.62+.62*billow)+soft.rgb)*(.6+.72*f);
 }else if(style!=3){
  // One ray through a box that has turned by two angles.
  float c1=cos(life.x),s1=sin(life.x),q2=life.x*.61+life.y*19.,c2=cos(q2),s2=sin(q2);
  mat3 r=mat3(c1,s1,0.,-s1*c2,c1*c2,s2,s1*s2,-c1*s2,c2);
  vec3 h=style==2?vec3(.78,.5,.05):vec3(.62,.34+.2*life.y,.3+.22*fract(life.y*7.3));
  vec3 o=vec3(uv,2.)*r,d=vec3(0.,0.,-1.)*r;
  d=mix(d,vec3(.0001),lessThan(abs(d),vec3(.0001)));
  vec3 k1=(-h*sign(d)-o)/d,k2=(h*sign(d)-o)/d;
  float near=max(max(k1.x,k1.y),k1.z);
  if(near>min(min(k2.x,k2.y),k2.z))discard;
  vec3 n=r*(-sign(d)*step(k1.yzx,k1.xyz)*step(k1.zxy,k1.xyz));
  n=normalize(camX*n.x+camY*n.y-aim*n.z);
  color*=skyLight()*(.66+.34*n.y)+sunlight()*(.62*max(0.,dot(n,sun)));
  if(style==2)color+=sunlight()*1.7*pow(max(0.,dot(reflect(aim,n),sun)),18.)+skyLight()*.18;
 }else{
  color*=skyLight()*(.82+.17*sin(life.x*7.+2.1*uv.y));
 }
 outColour=coarse>1.5?vec4(color*opacity,opacity):vec4(color,opacity);
}
)LONDON";
// The dust is painted at half size and laid over the picture afterwards. Near an
// edge it is taken from the half-size dots that see the same thing.
constexpr char layFS[]=R"LONDON(
layout(binding=1) uniform sampler2D dust;
layout(binding=2) uniform sampler2D standing;
out vec4 outColour;
void main(){
 ivec2 room=textureSize(dust,0)-1;vec2 q=gl_FragCoord.xy*.5-.5;ivec2 c=ivec2(floor(q));vec2 f=q-vec2(c);
 float here=nearZ/max(texelFetch(standing,ivec2(gl_FragCoord.xy),0).r,1.e-7);
 vec4 sum=vec4(0.);float all=0.;
 for(int k=0;k<4;k++){
  ivec2 o=ivec2(k&1,k>>1),at=clamp(c+o,ivec2(0),room);
  float there=nearZ/max(texelFetch(standing,at*2+1,0).r,1.e-7);
  float w=(o.x==1?f.x:1.-f.x)*(o.y==1?f.y:1.-f.y)+.01;w/=.02+abs(there-here)/min(there,here);
  sum+=texelFetch(dust,at,0)*w;all+=w;
 }
 outColour=sum/all;
}
)LONDON";
