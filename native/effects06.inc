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
 bool soot=ink.y==257u;
 bool pane=kind==5u;
 if(!soot&&j>=2&&j>int(13.+37.*sqrt(power))){gl_Position=vec4(2.,2.,2.,1.);return;}
 style=j<2?0:((kind==4u||kind==5u)?2:1);
 if(style==0&&j==1)age=max(0.,age-(.067+.26*b));
 life=vec2(age,c);
 vec2 extent;
 float spin;
 if(style==0){
  bool low=j==1;
  float ttl=(soot?1.17:.74)+(soot?1.75:1.45)*power*(.73+.31*c);
  if(roller)ttl=1.3+1.54*power;
  else if(pane)ttl*=.56;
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
  if(soot)color=mix(color,base,.65);
  float close=smoothstep(.4,2.2+size*.45,dot(p-eye,aim));
  color*=skyLight()+.22*sunlight()*max(0.,dot(sun,-aim));
  tone=vec4(color,(low?.18:.27)*fade*(.26+power)*(roller?1.91:pane?.25:soot?1.27:1.)*close);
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
in vec2 uv;
flat in vec4 tone;
flat in vec2 life;
flat in int style;
out vec4 outColour;
void main(){
 float opacity=tone.a;vec3 color=tone.rgb;
 if(style==0){
  float edge=1.-dot(uv,uv);
  if(edge<=0.)discard;
  vec2 p=uv*2.65+life.y*24.+life.x*vec2(.38,-.51);
  float f=.59*noise(p)+.29*noise(p*3.4)+.12*noise(p*8.3-life.x);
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
