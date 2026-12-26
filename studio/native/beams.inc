// Vehicle lights after dark: a glow at each lamp and a pool of light on the
// road ahead. They are flat cards added to the picture, so a whole city's
// traffic costs next to nothing and can be seen from the air.
struct Beam {V p;float brake;V f;float height;V lamp;float away;};
static_assert(sizeof(Beam)==48);
constexpr int mostBeams=8000;
static Beam beams[mostBeams];static int beamN;
static U beamProgram,beamVao,beamStream;
static void beam(V p,V f,V lamp,bool brake){
 if(daylight>.86f||beamN>=mostBeams)return;
 beams[beamN++]={p,brake?1.f:0.f,f,lamp.y,lamp,0};
}
// A flash of blue: seen by day as well, with its own pool of light on the road after dark.
static void blue(V p,float height,float strength){
 if(beamN<mostBeams)beams[beamN++]={p,2,{1,0,0},height,{strength,height,0},0};
 if(strength>.7f&&daylight<.6f&&blueN<12)blues[blueN++]={p-V{.1f,.05f,.1f},p+V{.1f,.05f,.1f},0x3058ff,1};
}
constexpr char beamVS[]=R"LONDON(
layout(location=0) in vec4 body;
layout(location=1) in vec4 way;
layout(location=2) in vec4 lamp;
out vec2 uv;
flat out vec4 tone;
void main(){
 const int corners[6]=int[6](0,1,2,2,1,3);
 int k=corners[gl_VertexID%6],card=gl_VertexID/6;uv=vec2(k&1,k>>1)*2.-1.;
 vec3 f=way.xyz,side=normalize(vec3(-f.z,0.,f.x)),up=normalize(cross(side,f));
 float dark=(1.-smoothstep(.30,.86,skyState.z*(.35+.65*skyState.y)))*(1.-.3*skyState.z);
 vec3 p;
 if(body.w>1.5){
  p=body.xyz;tone=vec4(0.);float power=lamp.x;
  if(card==0){vec3 v=eye-p;float d=length(v);p+=(v/d)*min(.45,d*.1)+(camX*uv.x+camY*uv.y)*((.55+d*.0075)*(.6+.4*power));tone=vec4(vec3(.10,.27,1.)*mix(2.6,2.1,dark)*power*exp(-d/2200.),1.);}
  else if(card==4&&power>.7){p=vec3(body.x+uv.x*11.,body.y-lamp.y+.06+.0008*length(body.xyz-eye),body.z+uv.y*11.);tone=vec4(vec3(.05,.15,1.)*.12*dark*(1.-smoothstep(300.,700.,length(p-eye))),3.);}
 }else if(card==4){
  // The dipped beam on the tarmac.
  float along=lamp.x+.4+(uv.y*.5+.5)*19.;
  p=body.xyz+f*along+side*uv.x*(1.5+along*.17)+up*(.05+.0008*length(body.xyz-eye));
  float d=length(p-eye);
  tone=vec4(vec3(1.,.86,.62)*.145*dark*(1.-smoothstep(380.,900.,d)),2.);
 }else{
  bool rear=card>1;float s=(card&1)==0?1.:-1.;
  p=body.xyz+f*(rear?-lamp.x-.05:lamp.x+.05)+side*s*lamp.z+up*lamp.y;
  vec3 v=eye-p;float d=length(v),facing=dot(v/d,rear?-f:f);
  float size=(rear?.24:.36)+d*(rear?.0022:.0031);
  float strength=smoothstep(rear?.02:.08,rear?.5:.75,facing)*exp(-d/2600.);
  p+=(v/d)*min(.35,d*.1)+(camX*uv.x+camY*uv.y)*size;
  tone=vec4((rear?vec3(1.,.055,.025)*mix(.62,1.7,body.w):vec3(1.,.90,.70)*1.5)*strength*dark,1.);
 }
 gl_Position=dot(tone.rgb,vec3(1.))<.004?vec4(3.,3.,0.,1.):camera(p);
}
)LONDON";
constexpr char beamFS[]=R"LONDON(
in vec2 uv;
flat in vec4 tone;
out vec4 outColour;
void main(){
 float a;
 if(tone.w>2.5){float r=dot(uv,uv);if(r>1.)discard;a=(1.-r)*(1.-r)/(.12+r*2.2);
 }else if(tone.w>1.5){
  float y=clamp(uv.y*.5+.5,0.,1.); // an edge sample can lie just outside the card
  a=smoothstep(0.,.10,y)*pow(1.-y,1.6)*(exp(-3.4*(uv.x-.42)*(uv.x-.42)/.2)+exp(-3.4*(uv.x+.42)*(uv.x+.42)/.2)+.5)*(1.-smoothstep(.55,1.,abs(uv.x)));
 }else{
  float r=dot(uv,uv);if(r>1.)discard;
  a=exp(-r*26.)*1.6+.20*(1.-r)*(1.-r)*(1.-r);
 }
 outColour=vec4(tone.rgb*a,0.);
}
)LONDON";
static bool beamSetup(){
 if(!(beamProgram=program("vehicle lights",beamVS,beamFS)))return false;
 GenVertexArrays(1,&beamVao);BindVertexArray(beamVao);GenBuffers(1,&beamStream);BindBuffer(ARRAY,beamStream);
 for(int a=0;a<3;a++)attribute(a,4,sizeof(Beam),16*a);
 return true;
}
static void renderBeams(){
 if(!beamN||!beamProgram)return;
 Enable(BLEND);BlendFunc(1,1);BindVertexArray(beamVao);BindBuffer(ARRAY,beamStream);
 BufferData(ARRAY,sizeof(Beam)*size_t(beamN),beams,STREAM);UseProgram(beamProgram);
 DrawArraysInstanced(TRIS,0,30,beamN);Disable(BLEND);
}
