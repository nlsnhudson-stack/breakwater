constexpr char burstVS[]=R"LONDON(
layout(location=0) in vec4 event;
layout(location=1) in uvec2 ink;
layout(location=2) in vec2 stamp;
layout(location=3) in vec3 impulse;
out vec2 uv;
flat out vec4 tone;
flat out vec2 life;
flat out int style;
void main(){
 const int corners[6]=int[6](0,1,2,2,1,3);
 int k=corners[gl_VertexID%6],j=gl_VertexID/6;
 uv=vec2(k&1,k>>1)*2.-1.;
 float age=max(0.,seconds-stamp.x);
 if(j>=2&&age>1.22&&((ink.y&255u)!=7u||j%5!=0)){gl_Position=vec4(2.,2.,2.,1.);return;}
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
 if(!soot&&j>=2&&j>int(13.+37.*sqrt(power))){gl_Position=vec4(2.,2.,2.,1.);return;}
 style=j<2?0:((kind==4u||kind==5u)?2:1);
 if(style==0&&j==1&&(ink.y&524288u)==0u)age=max(0.,age-(.067+.26*b));
 life=vec2(age,c);
 vec2 extent;
 float spin;
 if((ink.y&524288u)!=0u){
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
   fade*=smoothstep(.12,1.+width*.52,dot(p-eye,aim));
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
 }else if(style==0){
  bool low=j==1;
  float ttl=(soot?1.17:.74)+(soot?1.75:1.45)*power*(.73+.31*c);
  if(roller)ttl=1.3+1.54*power;
  else if(pane)ttl*=.56;
  if(mortar&&!pane)ttl=1.48+1.11*power+.19*c;
  float fade=smoothstep(0.,.082,age)*(1.-smoothstep(.15,ttl,age));
  float size=(.44+power*2.89)*(.23+1.19*sqrt(age/ttl));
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
  float close=smoothstep(.4,2.2+size*.45,dot(p-eye,aim));
  color*=skyLight()+.22*sunlight()*max(0.,dot(sun,-aim));
  tone=vec4(color,(low?.18:.27)*fade*(.26+power)*(roller?1.91:pane?.25:soot?1.27:1.)*close);
  if(mortar)tone.a*=roller?.84:.68;
 }else{
  bool paper=kind==7u&&j%5==0;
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
  if(paper){
   p=event.xyz+dir*(.45+1.6*power)*(1.-exp(-2.3*t))+breeze*.59*t;
   p.y+=.08+power*t*(3.75-1.83*t)+.18*sin(t*8.+theta);
   p.xz+=.23*vec2(cos(t*6.+theta),sin(t*4.2+theta));size=.079+.061*a;
  }
  spin=theta+age*(13.+26.*b);
  extent=vec2(size,size*((kind==6u||kind==5u)?.16+.22*c:.32+.47*c));
  float spark=pow(max(0.,cos(spin*1.36)),15.);
  vec3 tint=style==2?mix(vec3(.114,.257,.335),(kind==5u?vec3(3.12,3.61,3.92):vec3(3.38,2.24,1.41)),spark):base*(.52+.81*b);
  tone=vec4(tint*mix(skyLight(),vec3(1.),style==2?spark:0.),1.-smoothstep(.44,1.22,age));
  if(pane){
   // Thin slivers rotate edge-on and catch direct sunlight briefly.
   extent*=vec2(1.05+.82*c,.12+.83*abs(cos(spin)));
   tone.a*=.38+.61*abs(cos(spin));
   tone.rgb+=sunlight()*spark*1.12;
  }
  if(kind==4u&&j%5==0){
   // A grinding metal contact throws a few brief incandescent streaks.
   float hot=1.-smoothstep(.04,.43,age);
   spin=atan(dot(launch,camY)+y-9.81*t,dot(launch,camX)+.0001);
   extent*=vec2(1.+(1.79+pressure*2.)*hot,.54);
   tone.rgb+=hot*vec3(4.12,1.88,.43);
  }
  if(paper){spin=theta+t*4.3;extent=vec2(size,size*(.17+.65*abs(sin(theta+5.*t))));tone=vec4(.94,.88,.78,1.-smoothstep(1.5,2.26,age));style=3;}
 }
 if(tone.w<.002){gl_Position=vec4(2.,2.,2.,1.);return;}
 vec2 offset=mat2(cos(spin),sin(spin),-sin(spin),cos(spin))*(extent*uv);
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
out vec4 outColour;
void main(){
 float opacity=tone.a;vec3 color=tone.rgb;
 if(style==4){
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
  color+=vec3(.077,.073,.071)*skyLight()*smoothstep(.43,.96,r)*billow;
 }else if(style==6){
  opacity*=sq(max(0.,1.-dot(uv,uv)));
 }else if(style==7){
  opacity*=1.-smoothstep(.27,1.,dot(uv,uv));
 }else if(style==0){
  float edge=1.-dot(uv,uv);
  if(edge<=0.)discard;
  vec2 p=uv*2.65+life.y*24.+life.x*vec2(.38,-.51);
  float f=.59*dustNoise(p)+.29*dustNoise(p*3.4)+.12*dustNoise(p*8.3-life.x);
  edge=max(0.,edge-.29+.55*f);
  opacity*=min(1.,edge*edge)*smoothstep(.13,.71,f);
  color*=.68+.44*f+.16*uv.y;
 }else if(style!=3){
  if(abs(uv.x-(life.y-.5)*uv.y)+abs(uv.y)>.98)discard;
  color*=.74+.47*step(.11*uv.x,uv.y);
 }else{
  color*=skyLight()*(.82+.17*sin(life.x*7.+2.1*uv.y));
 }
 outColour=vec4(color,opacity);
}
)LONDON";
