// Native airframes. Source nodes, control surfaces and collision probes are
// converted by planes.cjs. Only the joint palette changes during flight.
namespace Flight {
constexpr int count=8;
// The tables below describe the original fleet. new_planes.inc writes over them.
static const char* names[count]={"Kestrel 6","Vector 22","Atlas 90","Meridian 360","Porter 72","Swift 7","Concorde","Sovereign 800"};
static float spans[]={12,19.6f,35.8f,63.6f,41.2f,15.4f,25.8f,79.5f};
static float lengths[]={9.8f,20,37.8f,65.4f,42.6f,18.4f,60.8f,78.48f};
static float speeds[]={56,84,107,130,94,158,232,126};
const char* name(int i){return names[i];}
float span(int i){return spans[i];}
float length(int i){return lengths[i];}
float speed(int i){return speeds[i];}
// planes.mjs makes every aircraft this much larger than life.
constexpr float grown=1.18f,lowDeck=-2.4f*grown,upDeck=.4f*grown,topDeck=2.98f*grown,stairsFrom=10*grown,stairsTo=15*grown,stairsSide=.67f*grown,laneFrom=8.4f*grown,laneTo=17.2f*grown;
struct Joint {V pivot,axis;float pitch,bank,yaw,flap;int parent,role;};
struct Probe {V p;float r;int part;};
struct Spec {U vertices,indices,joints,samples;float radius,height,rate,track,axle,impact;V eye;U sections[4];};
struct Model {
 Spec spec;Joint joint[24];Probe probe[200];U vao,vertex,index;V outerHub;
 Probe samples[768];int n;U trim[3],faces[3]; // hull and two wing index lists
};
static_assert(sizeof(Spec)==68&&sizeof(Joint)==48&&sizeof(Probe)==20);
Model fleet[count];
struct Attitude{
 V x,y,z;
 V rotate(V v)const{return x*v.x+y*v.y+z*v.z;}
 V inverse(V v)const{return {dot(x,v),dot(y,v),dot(z,v)};}
};
Attitude basis(float yaw,float pitch,float roll){
 V f=forward(yaw,pitch),r={cosf(yaw),0,sinf(yaw)},u=cross(r,f);
 float a=cosf(roll),b=sinf(roll);
 return {r*a-u*b,u*a+r*b,-f};
}
// Values in the original fleet JSON. Mass units and airframe penetration
// allowance match the structural contact solver in the 1.9.3 game.
static float dryMass[]={1.45f,9.6f,46.f,151.f,71.8f,8.45f,108.f,263.f};
static int patchBudget[]={11,19,29,37,32,18,33,45};
static float response[]={1,1,1,.83f,.91f,1.24f,.79f,.75f};
static float taper[]={.23f,.756f,.756f,.802f,.533f,.819f,.945f,.802f};
static float cabinEnd[]={1.47f,3.8f,9.15f,15.53f,11.06f,2.61f,17.42f,18.64f};
static float entryZ[]={1.17f,3.39f,8.25f,14.43f,10.07f,1.92f,16.51f,17.32f};
static float wingRadius[]={.23f,.295f,.36f,.51f,.43f,.28f,.356f,.63f};
static float wingRoot[]={-.29f,.94f,1.14f,.72f,.36f,.54f,-.55f,.864f};
static float wingRake[]={-.006f,.178f,.30f,.345f,.088f,.323f,.987f,.3312f};
static float tyreSize[]={.233f,.319f,.536f,.684f,.533f,.334f,.569f,.8208f};
static int seatCap[]={2,4,6,10,8,4,7,10};
static U wingPaint[]={0xe7eaed,0xe7eaed,0xe7eaed,0xe7eaed,0xbdc8ce,0x253756,0xe7eaed,0xe7eaed};
// Six primary bodies, five severable panels per wing, one aft skin bay.
constexpr int oldPieces=10,wingEnd=16,aftBay=wingEnd,fragmentCount=aftBay+1;
#include "contact06_state.inc"
struct Debris {
 V p,v,omega,pivot;
 float yaw,pitch,bank,lo,hi,mass;
 int away,quiet,cutTick;V cutPoint;float cutRadius;
 Attitude orient()const{return basis(yaw,pitch,bank);}
};
struct Fitting {Debris body;U item,part;}; // part: 0 all of it, 1 the base, 2 the back
constexpr int fittingRoom=40;
struct Spar {float health,strain,reach,area,moment,station;int due,next,strikes;};
struct Tear {V p,h;};
constexpr int skinSlots07=96,serviceSlots07=48;
struct Seat {
 V local,v,lastVelocity,exit,exitVelocity;
 float yaw,pitch,fwd,side;
 int inside,outside,support,jump,cut,fast;
};
struct State {
 V p,v,held;float sink,yaw,pitch,bank,rpm,gear,throttle,phase,skidDistance;
 float pitchStick,bankStick,rudder,pitchRate,rollRate,yawRate,thrust,viewYaw,viewPitch;
 int model,exists,pilot,gearDown,engine,grounded,crashed,skid,braking,assist,cockpit,age,cooldown,impacts,park;
 Debris piece[fragmentCount];
 Spar spar[6];V omega;
 float bored; // metres of building gone through
 int carrying,budget,lastContact,crashAge,opened,snapped,cutCount,perforations,breaks,gearLost,nextRoof;
 int impactTick,impactMat,restTicks;float impactSpeed,crush;V impactSite,impactV;
 int braceCount,brace[24],nextShear,tears;
 float startSpeed,load,seam;
 Tear hole[skinSlots07];Seat walkers[2];
 Fitting fittings[fittingRoom];int looseCount;
 WingFlex wings[2];int livery;
 int door;float swing; // the door is asked to be open; how far it has got
 Attitude orient()const{return basis(yaw,pitch,bank);}
};
static bool scheduled07(const State&);namespace PlaneDents {static void keep(const Model&,int,const B*);static U show(const State&);}static void dentInside(State&,V,V);static bool mergeHoles(State&);static bool isTorn(const Tear&);
State plane,snapshot;
Seat (&rider)[2]=plane.walkers;
// The stable airframe addresses own deformation, occupants and velocity.
// Existing single-body solvers bind their receiver on the simulation thread.
// Bound contexts are never handed to a parallel worker.
State second;
static State* bound=&plane;
inline State& currentAir(){return *bound;}
struct Bind {
 State* previous;
 explicit Bind(State& next):previous(bound){bound=&next;}
 ~Bind(){bound=previous;}
 Bind(const Bind&)=delete;
};
inline bool has(const State& a,int who){return a.exists&&(a.pilot==who+1||a.walkers[who].inside);}
inline State* aboard(int who){return has(plane,who)?&plane:has(second,who)?&second:nullptr;}
inline State& forSeat(int who){auto* p=aboard(who);return p?*p:who?second:plane;}
inline State& opposite(State& a){return &a==&plane?second:plane;}
void launch(int who,int model,bool alongside=false);
void releaseSeat(int who);
}
namespace Arsenal {static void fireball(V,V,float);static void explode(V,V,float,int);}
namespace Flight {
namespace Plough {static void burn(const State&);}
void crashTrail(const State&);void crashFlash(V,V,float,int);void wreckDetail(const State&);
void renderAircraft(bool);

static Camera cabinCamera(int who);
static bool kickPanel(int who);static void openPanel(State& a,V at,const V* feet=nullptr);static float wallAt(const State& a,V p);Debris fittingBody(const State& a,int i);static void tendSeats(State& a,float dt);static void blastSeats(State& a,V p,V half);static V localEyes(const Seat& s);static V worldUp(const Attitude& q);static V stanceUp(const State&,int);
static void seatTick(float dt);
static bool nearDoor(const State&,const Seat&);
bool enter(int who,bool teleport=false);
bool pilot(int who);
bool takeControls(int who);
V leaveSeat(int who);
void walk(int who,float f,float side,float dx,float dy);
int startMode;
static int steppingPlane=-1; // which aircraft is being moved on
constexpr int mostPlanes=64;
#include "airport.inc"
#include "flight_shape.inc"
#include "flight_deck.inc"
float bed(V p,float depth);
namespace HullSkin {static void keep(const Model&,int,const B*);static U hull(const State&);}
namespace CabinRush {static void measure(const Model&,int,const B*);static void draw(const State&);static int since(const State&);static float skin(int,float,float);}
#include "flight_chairs.inc"
#include "new_planes.inc"
#include "plane_door.inc"
#include "plane_deck.inc"
#include "tail_ride.inc"
static constexpr char vsrc[]=R"AIR(
layout(std140,binding=2) uniform Palette {mat4 pose[43];};
layout(location=0) in vec3 pos;
layout(location=1) in vec3 dir;
layout(location=2) in uvec2 paint;
flat out uint studioInk;
out vec3 original;
flat out int wounds;
flat out float aperture;
flat out vec2 panelEnds;
#ifndef SUN_PASS
out vec3 at;
out vec3 normal;
out vec3 albedo;
flat out uint style;
flat out float scuff;
#endif
void main(){
 studioInk=paint.x;
 mat4 m=pose[(paint.y&255u)+uint(gl_InstanceID)];
 vec3 raw=pos;
 vec3 localNormal=dir;
 if(((paint.y>>8)&255u)==5u){
  // Both outboard fans retain their parent wing palette. Spin around
  // the local shaft before applying that wing's flex and cut interval.
  float a=pose[21][3].w;
  mat2 spin=mat2(cos(a),sin(a),-sin(a),cos(a));
  vec2 shaft=vec2(sign(pos.x)*pose[20][2].z,pose[20][3].z);
  raw.xy=shaft+spin*(pos.xy-shaft);
  localNormal.xy=spin*localNormal.xy;
 }else if(((paint.y>>8)&255u)==7u&&(paint.y&255u)>=4u){ // on the body it is the windscreen, and stays put
  // The fans of the newer fleet turn inside their own pod.
  float a=pos.x<0.?pose[20][3].x:pose[20][3].y;
  mat2 spin=mat2(cos(a),sin(a),-sin(a),cos(a));
  vec2 shaft=vec2(sign(pos.x)*pose[20][2].x,pose[20][2].y);
  raw.xy=shaft+spin*(pos.xy-shaft);
  localNormal.xy=spin*localNormal.xy;
 }
 vec2 tilt=vec2(0.);
 float twist=0.;
 if(m[1].w<0.&&m[2].w>0.){
  vec3 g=pose[21][2].xyz, b=pos.x<0.?pose[21][0].xyz:pose[21][1].xyz;
  float t=min(1.,abs(pos.x)*g.x);
  vec2 offset=vec2(b.y+b.x*(pos.z-g.y-g.z*abs(pos.x)),b.z);
  raw.yz+=t*t*offset;
  twist=t*t*b.x;
  tilt=sign(pos.x)*(2.*g.x*t*offset-vec2(twist*g.z,0.));
 }

 vec3 p=mat3(m)*raw+m[3].xyz;
 original=pos;
 float lo=m[1].w,hi=m[2].w;
 panelEnds=hi>0.?vec2(lo,hi):vec2(-100.,100.);
 wounds=hi<0.?int(pose[21][0].w):0;
 aperture=(paint.y&255u)==0u?pose[42][1].x:0.;
 gl_ClipDistance[0]=hi>0.?abs(pos.x)-lo:hi<0.&&lo!=0.?abs(lo)-pos.z*sign(lo):1.;
 if(hi<0.&&lo<0.)gl_ClipDistance[0]=pos.z+lo;
 gl_ClipDistance[1]=hi>0.?hi-abs(pos.x):hi< -1.5?-hi-pos.z:1.;
 #ifdef SUN_PASS
 gl_Position=casterSpace(p);
 #else
  at=p;
 vec3 n=localNormal;
 n.z-=twist*n.y;
 n.x-=dot(n.yz,tilt);
 if(pose[22][0].w>.5)n/=vec3(1.063*1.063,1.273*1.273,.984*.984);
 normal=mat3(m)*n;albedo=rgb(paint.x);style=paint.y>>8;if((paint.y&255u)>=4u)style|=0x40000000u;
 if(pose[22][0].w!=0.){
  if(paint.x==0xf99428u||paint.x==0xffb428u)albedo=pose[22][0].xyz;
  if(paint.x==0x1f3f70u)albedo=vec3(.079,.176,.345);
 }
 scuff=m[0].w;
 gl_Position=camera(p);
 #endif
 if(m[3].w<.5)gl_Position=vec4(2.,2.,2.,1.);
}
)AIR";
static constexpr char damageFS[]=R"AIR(
layout(std140,binding=2) uniform Palette {mat4 pose[43];};
layout(std140,binding=3) uniform Openings {vec4 opening[192];};
flat in uint studioInk;
in vec3 original;
flat in int wounds;
flat in float aperture;
flat in vec2 panelEnds;
float exposedEdge(){
 float x=abs(original.x);
 float edge=min(panelEnds.x>0.?x-panelEnds.x:100.,panelEnds.y-x);
 if(edge<.19){
  float lip=.009+.046*noise(original.zy*vec2(24.,9.))+.061*
    (pose[20][0].x>0.?noise(original.zy*vec2(7.,3.)):hash(floor(original.zy*vec2(7.,3.))));
  edge-=lip;
  if(edge<0.)discard;
 }
 return smoothstep(0.,.34,edge);
}
// The clean opening the door fills when it is shut.
void doorOpening(){
 if(aperture>0.&&original.x< -aperture&&abs(original.z-pose[42][0].x)<pose[42][0].y&&original.y>pose[42][0].z&&original.y<pose[42][0].w)discard;
}
// Skin that is not there any more, and pieces of it that are somewhere else. The
// map runs round the fuselage and along it: how much is gone, and how far out the skin lies.
layout(binding=16) uniform sampler2D tornMap;
layout(location=51) uniform uint tornMode;
float soot=0.;
float tornOff(){
 if(tornMode==0u)return 1.;
 float r=length(original.xy);
 vec2 at=vec2(atan(original.y,original.x)/6.2831853+.5,original.z*.0125+.5);
 vec2 smooth_=textureLod(tornMap,at,0.).rg;float skin=smooth_.g*5.;
 if(tornMode==1u&&(r<skin-.5||r>skin+.45))return 1.;
 if(tornMode==2u&&(r<skin-.34||r>skin+.45))discard;
 vec2 rough_=vec2(noise(original.zy*8.+original.x*5.),noise(original.xy*9.+original.z*7.))-.5;
 float s=textureLod(tornMap,at+rough_*vec2(1.5/128.,1.5/640.),0.).r;
 float edge=tornMode==1u?.5-s:s-.5;if(edge<0.)discard;
 return smoothstep(0.,.42,edge);
}
float nearHole=99.; // metres to the nearest opening
float tornSkin(){
 float edge=1.;
 for(int i=0;i<wounds;++i){
   vec3 halfCut=max(vec3(.001),opening[2*i+1].xyz);
   vec3 q=original-opening[2*i].xyz;
   vec3 u=q/halfCut;
   float d=length(u)-1.;
   nearHole=min(nearHole,d*min(halfCut.x,min(halfCut.y,halfCut.z)));
   if(d<.64){
    // Smooth 3-D noise follows the skin through every seam and every
    // shadow view. Small curled slivers replace square clip-cell edges.
    float wave=noise(q.xy*8.+q.z*4.)*.066+noise(q.zy*27.+q.x*14.)*.043;
    float scale=clamp(min(halfCut.x,min(halfCut.y,halfCut.z)),.15,1.18);
    edge=min(edge,(d-wave)*scale*1.7);
   }
   // A blast leaves the paint round its hole burnt.
   if(opening[2*i].w<.5&&tornMode<3u&&halfCut.y>.62&&d<1.3)soot=max(soot,(1.-smoothstep(.05,1.25,d+.5*noise(q.zy*3.)-.25))*.82);
 }
 if(edge<0.)discard;
 return smoothstep(0.,.38,edge);
}
)AIR";
static constexpr char airDepthFS[]=R"AIR(
void main(){int i=coatingIndex(studioInk);if(i>=0&&finishes[i].tint.w==5.)discard;doorOpening();tornOff();if(wounds>0)tornSkin();if(panelEnds.y<90.)exposedEdge();}
)AIR";
static constexpr char fsrc[]=
#include "cabin_finish.inc"
R"AIR(
layout(location=50) uniform uint panePass;
// Bullet marks: round the fuselage and along it, on the skin and on what is inside.
layout(binding=17) uniform sampler2D dentMap;
layout(location=52) uniform uint dentMode;
// Which way the skin faced when it slid along the ground, and how worn that left it.
layout(location=53) uniform vec3 slid;
float dentAt(vec2 at,bool inner,float r){vec4 t=textureLod(dentMap,at,0.);vec2 s=inner?t.zw:t.xy;return s.x*(1.-smoothstep(.09,.17,abs(s.y*5.-r)));}
in vec3 at;
in vec3 normal;
in vec3 albedo;
flat in uint style;
flat in float scuff;
out vec4 outColour;
// Filter the small sheet joints and rivets in screen space. Their
// coordinates stay on the metal, even when the panel twists or tumbles.
float aircraftJoint(float u,float pitch,float width){
 float footprint=max(.00035,fwidth(u));
 float d=abs(fract(u/pitch+.5)-.5)*pitch;
 return (1.-smoothstep(width,width+footprint,d))*width/(width+.45*footprint);
}
float aircraftBolt(vec2 p){
 float fw=max(.0001,length(fwidth(p)));
 return (1.-smoothstep(.009,.009+fw,length(p)))*.012/(fw+.012);
}
void main(){
 int coating=coatingIndex(studioInk);
 // The windscreen can be seen through from near by.
 bool screen=(style&255u)==7u&&(style&0x40000000u)==0u&&pose[23][2].w>.5;
 bool pane=screen||(coating>=0&&finishes[coating].tint.w==5.);
 if(pane!=(panePass==1u))discard;
 doorOpening();
 float rim=min(tornOff(),wounds>0?tornSkin():panelEnds.y<90.?exposedEdge():1.);
 uint surface=(style>>8)&255u,material=style&255u;
 if(pose[21][3].z>0.&&pose[23][3].w<.5&&(style&65536u)!=0u){
  // A box-shaped liner can project through an intact curved skin when
  // rendered from outside. Trim only those fragments, in airframe space.
  float t=clamp((original.z/pose[21][3].z+.5)*15.,0.,14.999);
  int i=int(t),j=i+1;
  vec3 a=pose[16+i/4][i%4].xyz,b=pose[16+j/4][j%4].xyz;
  vec3 ring=mix(a,b,fract(t));
  if(length(original.xy-ring.xy)>ring.z)discard;
 }
 // Inside, the cabin liner and windscreen posts already define the
 // apertures. Only omit the opaque outer skin behind them. The door,
 // wings, furnishings and damage masks remain separate geometry.
 // Round the cockpit the skin itself is open behind its glass, so there it
 // stays: the frames seen from inside are the frames seen from outside.
 bool within=pose[23][3].w>0.&&material==1u&&original.z<pose[23][3].z;
 // And round a hole, or the torn frames would hang from nothing.
 if(material==1u&&nearHole<.75&&surface!=3u)within=true;
 if((material==1u||material==7u)&&pose[23][3].w>0.&&!within)discard;
 vec3 t=eye-at;
 float d=max(.001,length(t));
 vec3 v=t/d,n=normalize(normal);
 bool behind=dot(n,v)<0.;if(behind)n=-n;
 vec3 p=original;
 vec3 base=linearPaint(within&&behind?vec3(.337,.38,.42):albedo);
 float rough=.35,metal=.035,ao=1.,clearcoat=.09;
 float scale=max(.46,pose[21][3].x*.5);
 vec3 glow=vec3(0.);
 float fire=0.;
 float alpha=1.,gloss=1.;
 if(within&&behind){rough=.72;metal=.02;clearcoat=0.;}
 else if(coating>=0){
  studioFinish(coating,p,normal,n,base,rough,metal,alpha,gloss);
  clearcoat=pane?gloss:0.;
 }else if(surface==1u||surface==2u){
  bool wing=surface==1u;
  vec2 uv=wing?vec2(abs(p.x),p.z-abs(p.x)*pose[21][2].z):vec2(p.z,atan(p.y,abs(p.x))*scale*2.);
  float tile=wing?1.08:1.82;
  float lateral=aircraftJoint(uv.x,tile,.006);
  float seam=aircraftJoint(uv.y,wing?.72:1.28,.005);
  float fastener=aircraftBolt((fract((uv+vec2(.034,0.))/vec2(tile,.154)+.5)-.5)*vec2(tile,.154));
  float panel=hash(floor(uv/vec2(tile,wing?.72:1.28)));
  float weather=noise(uv*vec2(.76,3.1))-.5;
  float join=clamp(.55*lateral+.38*seam+.69*fastener,0.,.8);
  base*=.936+.073*panel+.048*weather-join;
  rough=.26+.08*panel+.09*weather+join*.46;
  metal=wing?.18:.058;
  if(wing){
   vec4 mark=p.x<0.?pose[22][2]:pose[22][3];
   vec3 q=p-mark.xyz;
   float grit=noise(vec2(q.x*31.,q.z*2.));
   float scar=mark.w*(1.-smoothstep(.18,1.62,length(q*vec3(1.04,.53,.41))+.42*grit));
   float striation=smoothstep(.4,.8,grit);
   base=mix(base,vec3(.077,.066,.051)+vec3(.36,.4,.42)*striation,scar);
   rough+=.35*scar;
   ao*=mix(.68,1.,smoothstep(.02,.18,abs(p.x)/max(1.,pose[21][3].y)));
  }else{
   // Impact damage follows the skin in local coordinates. Paint chips
   // expose metal along the edges of irregular dents and ground scrapes.
   float nose=smoothstep(.14,.43,-p.z/max(1.,pose[21][3].z));
   float damage=max(nose*clamp(pose[22][1].x*.39,0.,1.),scuff*.67);
   if(slid.z>.01){
    // Long scratches down to bare metal, running fore and aft, with the soil ground in.
    float facing=smoothstep(.50,.93,dot(normalize(p.xy+vec2(1e-5)),normalize(slid.xy)));
    float round_=atan(p.y,p.x)*scale;
    float broad=noise(vec2(round_*9.,p.z*.31)),fine=noise(vec2(round_*47.,p.z*.83+7.));
    float worn=slid.z*facing*smoothstep(.30,.72,.58*broad+.42*fine+.22*facing*slid.z);
    base=mix(base,vec3(.085,.070,.052),worn*.62);
    float bright=smoothstep(.42,.86,worn*(.62+.62*fine));
    base=mix(base,vec3(.33,.35,.37)*(.55+.6*fine),bright);
    metal=mix(metal,.72,bright);rough+=.34*worn;
   }
   if(damage>.01){
    vec3 q=p*vec3(2.1,2.4,1.6);
    float dent=noise(q.xy+q.z*vec2(.42,.81));
    float gouge=noise(p.xy*9.+p.z*vec2(1.3,3.7));
    float grit=noise(p.zy*31.+p.x*17.);
    float wear=damage*smoothstep(.32,.78,dent+.31*gouge+.13*grit);
    float exposed=smoothstep(.48,.84,wear+.19*grit);
    base=mix(base,vec3(.16,.14,.12),wear*.68);
    base=mix(base,vec3(.32,.35,.37)*(.6+.55*grit),exposed);
    metal=mix(metal,.69,exposed);
    rough+=wear*.39;
    float depth=wear*(.05+.04*gouge);
    vec3 dx=dFdx(at),dy=dFdy(at);
    vec3 u=cross(dy,n),v1=cross(n,dx);
    float area=dot(dx,u);
    if(abs(area)>1e-9){
     vec3 slope=(u*dFdx(depth)+v1*dFdy(depth))/area;
     n=normalize(n-slope/max(1.,length(slope)*1.4));
    }
   }
  }
 }else if(surface==3u){
  // Dark laminated cabin and windscreen glass, with a warm passenger
  // compartment after dusk. A damaged pane shows an irregular star crack.
  rough=.13;metal=.21;clearcoat=.58;
  base=mix(base,vec3(.018,.050,.078),.69);
  float pane=hash(floor(vec2(p.z*1.03,p.x*.21)));
  glow+=vec3(.76,.43,.17)*(.17+.72*pane)*(1.-skyState.z)*smoothstep(.3,1.,abs(p.x));
  if(scuff>.25||rim<.99){
   vec2 q=p.zy-vec2(.1,.43);
   float spoke=abs(sin(atan(q.y,fract(q.x)-.5)*5.+noise(p.zy*23.)));
   base+=vec3(.19,.25,.27)*(1.-smoothstep(.013,.075,spoke));
  }
 }else if(surface==4u||surface==5u){
  float cowl=aircraftJoint(p.z,.54*scale,.008);
  float polish=.78+.22*noise(p.xy*vec2(3.,9.));
  rough=surface==5u?.255:.3;
  base*=polish*(1.-.54*cowl);
  metal=surface==5u?.72:.29;
  if(surface==5u)ao=.5;
  if(pose[20][0].x>0.){
   // Materials 5/6 belong to the two independent outboard turbines.
   // A burning inboard pod must not ignite a second one on the same side.
   if(material!=5u&&material!=6u){
    bool port=p.x<0.||pose[20][1].z>.5;
    float heat=port?pose[20][0].y:pose[20][0].z;
    float soot=port?pose[20][1].x:pose[20][1].y;
    float flicker=noise(p.xy*4.+p.z*1.2+seconds*5.);
    float charred=soot*smoothstep(.1,.73,noise(p.zy*3.6+p.x*1.3));
    fire=heat*(.23+3.2*smoothstep(.22,.83,flicker));
    base*=1.-max(.75*heat,.87*charred);
    rough+=.31*charred;
   }
  }else fire=scuff*smoothstep(.3,.95,noise(p.xy*2.5+p.z*1.56));
 }else if(surface==6u||surface==13u){
  metal=.72;rough=.26;clearcoat=.21;
  if(surface==13u)base*=.75+.25*noise(p.yz*12.);
 }else if(surface==7u){
  float tread=aircraftJoint(p.x,.039,.009);
  base*=.69+.21*noise(p.yz*14.)-.29*tread;
  rough=.91;clearcoat=.021;metal=0.;
 }else if(surface==8u||surface==9u||surface==10u){
  vec2 weave=surface==10u?p.xz:p.xy+.18*p.z;
  float fibre=.5+.5*sin(weave.x*670.)*sin(weave.y*791.);
  float fade=1.-smoothstep(.002,.011,length(fwidth(weave)));
  base*=.92+.19*noise(weave*35.)+fade*.16*(fibre-.5);
  if(surface==10u)base*=.86+.14*cos(weave.x*65.);
  if(surface==8u)base*=1.-.27*aircraftJoint(p.y,.064,.003);
  metal=0.;rough=.84;clearcoat=.008;
 }else if(surface==11u){
  glow=base*.68;rough=.2;
 }else if(surface==12u){
  rough=.53;base*=1.-.21*aircraftJoint(p.z,.84,.004);
 }
 if(coating<0&&surface>=15u){if(surface==19u)base=albedo;cabinFinish(surface,p,normalize(normal),base,rough,metal,glow,clearcoat);}
 if(coating<0&&surface==14u){
  // Recessed monitor with a horizontal flight path, live route cursor
  // and a small row of backlit status indicators.
  glow+=base*.58;
 }
 if(dentMode==1u){
  bool inner=material==2u||behind;float r=length(p.xy);
  vec2 uv=vec2(atan(p.y,p.x)/6.2831853+.5,p.z/(pose[21][3].z*1.04)+.5),ux=dFdx(uv),uy=dFdy(uv);ux.x-=round(ux.x);uy.x-=round(uy.x);
  float fine=1.-smoothstep(.012,.05,length(fwidth(p))),h=dentAt(uv,inner,r);
  if(fine>0.){
   // How it slopes round the body and along it, taken over a texel each way so that it is smooth.
   vec2 e=vec2(1./1024.,1./4096.);vec2 rise=.5*vec2(dentAt(uv+vec2(e.x,0.),inner,r)-dentAt(uv-vec2(e.x,0.),inner,r),dentAt(uv+vec2(0.,e.y),inner,r)-dentAt(uv-vec2(0.,e.y),inner,r))/e;
   vec3 px=dFdx(at),py=dFdy(at),r1=cross(py,n),r2=cross(n,px);float det=dot(px,r1);
   vec3 slope=-sign(det)*(dot(rise,ux)*r1+dot(rise,uy)*r2)*.024*(surface==3u?0.:fine);
   // Next to a torn edge the neighbouring pixels may not be there to measure from.
   vec3 bent=normalize(abs(det)*n-slope);if(abs(det)>1e-12&&dot(bent,bent)>.9&&dot(bent,bent)<1.1)n=bent;
  }
  ao*=1.-.42*h;
  if(surface==3u){float frost=smoothstep(.12,.75,h);base=mix(base,vec3(.52,.57,.60),.7*frost);metal*=1.-frost;clearcoat*=1.-frost;rough=mix(rough,.85,frost);}
  else if(!inner){float bare=smoothstep(.58,.92,h);base=mix(base,vec3(.40,.41,.42),.75*bare);metal=mix(metal,.7,bare);rough=mix(rough,.5,h);}
  else base*=1.-.38*smoothstep(.2,.95,h);
 }
 float lip=1.-rim;
 base=mix(base,vec3(.045,.032,.025)+vec3(.21,.22,.23)*smoothstep(.58,.96,lip),lip);
 if(tornMode==2u&&behind){
  // The back of a loose piece: primer, with the lines of rivets.
  float line=aircraftJoint(p.z,.53,.012)+aircraftJoint(atan(p.y,p.x)*2.6,.34,.008);
  base=vec3(.155,.175,.085)*(.8+.4*noise(p.zy*6.+p.x*4.))*(1.-.45*min(1.,line));metal=.1;rough=.7;clearcoat=0.;glow=vec3(0.);
 }
 base*=1.-soot*(.7+.3*noise(p.zy*11.+p.x*7.));metal*=1.-.8*soot;clearcoat*=1.-soot;
 base*=1.-scuff*(.28+.52*noise(p.xz*vec2(1.7,3.8)+p.y));
 rough=clamp(rough+.18*scuff+.29*lip,.13,.94);
 float ndl=max(0.,dot(n,sun)),occ=lightAt(at,n,ndl);
 vec3 r=reflect(-v,n);
 float edge=fifth(clamp(1.-abs(dot(n,v)),0.,1.));
 float nv=max(.08,dot(n,v)),nh=max(0.,dot(n,normalize(sun+v)));
 float a2=sq(sq(rough)),k=sq(rough+1.)*.125;
 float D=a2/(3.14159*sq(nh*nh*(a2-1.)+1.));
 float vis=.25/((nv*(1.-k)+k)*(ndl*(1.-k)+k));
 vec3 f0=mix(vec3(.036),base,metal);
 vec3 incoming=sunlight()*ndl*occ;
 vec3 ambient=mix(vec3(.089,.081,.073),vec3(.38,.47,.59),n.y*.5+.5)*skyLight();
 bool indoors=material==2u||(within&&behind);
 if(indoors){
  ambient=mix(vec3(.155,.15,.146),vec3(.36,.35,.33),n.y*.5+.5)*(.35+.65*skyState.z);
  // Window spill, overhead strip and under-seat contact shading.
  float aisle=clamp(1.-abs(p.x)/max(.51,pose[21][3].x),0.,1.);
  float pool=.5+.5*cos(p.z*6.1);
  float height=clamp((p.y+pose[21][1].w)*.77,0.,1.);
  ambient+=vec3(.27,.245,.2)*(.36+.24*pool*aisle+.12*aisle+.38*height);
  ambient+=vec3(.1,.125,.15)*(1.-aisle)*skyState.z*(.6+.4*abs(n.x));
  ao*=.63+.37*height;incoming*=.37;
 }
 vec3 env=mix(vec3(.071,.071,.068)*skyLight(),air(r),smoothstep(-.13,.12,r.y));
 if(r.y>0.&&surface==3u)env+=.38*skyLight()*smoothstep(.38,.64,noise(r.xz/max(.1,r.y)*3.));
 // Indoors a shiny thing shows the cabin and its strip of lights, not the sky.
 if(indoors)env=vec3(.30,.29,.27)*mix(.3,1.,smoothstep(-.5,.8,r.y))*(.4+.6*skyState.z)+vec3(.75,.7,.6)*smoothstep(.16,.05,abs(r.x))*smoothstep(.25,.6,r.y);
 vec3 fres=mix(f0,vec3(1.),edge);
 vec3 c=base*(ambient*ao+.318*(1.-metal)*incoming)+incoming*min(7.,D*vis)*fres;
 c+=env*(fres+clearcoat*(.27+.73*edge))*(1.-rough*.63)*ao;
 c+=glow+fire*vec3(.85,.173,.032);
 if(coating<0&&(material==3u||(material==4u&&mod(seconds,1.4)<.18)))c=base*2.9;
 if(screen){float far=smoothstep(32.,62.,d);alpha=mix(clamp(.20+.75*edge+.7*lip+.4*scuff,0.,.97),1.,far);c=mix(base*ambient+env*(.22+.7*edge)+incoming*min(7.,D*vis)*fres,c,far);}
 else if(pane)c=base*ambient+env*gloss*(.85+.15*edge);
 outColour=vec4(haze(c,v,d),alpha);
}
)AIR";
struct Transform {V x;float damage;V y;float b;V z;float c;V p;float show;};
static_assert(sizeof(Transform)==64);
Transform matrices[43];
static_assert(skinSlots07==96);static float openings[skinSlots07*8];static U openingsAt,dented;static V slidNow;
static U shade,depth,palette;
#include "airframe06.inc"
#include "thing_kit.inc"
static bool drawAll;  // the whole fleet still has to be drawn this frame
static int pending=-1;static bool panelView,cabinView,deckView,backView;static U tornHull;
struct Slice {Transform pose[43];int side;};
static Slice slices[fragmentCount-5];static int nslices;
static Fitting onScreen[fittingRoom];static int nFittings;
static void renderSingle(bool shadow){
 using namespace Render::GPU;
 if(pending<0)return;
 auto&m=fleet[pending];
 {
  BindBuffer(UBO,palette);BufferData(UBO,sizeof matrices,matrices,STREAM);BindBufferBase(UBO,2,palette);
  if(!openingsAt)GenBuffers(1,&openingsAt);BindBuffer(UBO,openingsAt);BufferData(UBO,sizeof openings,openings,STREAM);BindBufferBase(UBO,3,openingsAt);BindBuffer(UBO,palette);
 }
 UseProgram(shadow?depth:shade);BindVertexArray(m.vao);Disable(CULL);if(mapMode)Uniform1ui(51,tornHull);if(mapMode&&!shadow){Uniform1ui(52,dented);Uniform3f(53,slidNow.x,slidNow.y,slidNow.z);}
 if(nslices){Enable(0x3000);Enable(0x3001);} // GL_CLIP_DISTANCE0, 1
 auto* group=m.spec.sections;
 auto submit=[](U first,U n){if(n)DrawElementsInstanced(TRIS,n,UINT32,(const void*)(size_t(first)*4),1);};
 if(!shadow&&panelView){submit(0,group[0]);submit(group[0]+group[1],group[2]);}
 else {submit(0,group[0]+group[1]);if(!shadow&&(cabinView||deckView))submit(group[0]+group[1],group[2]);}
 auto& kit=AirFit::meshes[pending];
 bool close=nslices||panelView||len(matrices[0].p-::camera.eye)<165;
 if(close)AirFit::submit(kit,kit.all,m);
 U interior=m.spec.indices-group[3];auto& chair=chairs[pending];
 // The cabin, but for the seats that have come loose.
 auto rooms=[&]{
  U first=0;
  for(int i=0;i<nFittings;i++){if(i&&onScreen[i].item==onScreen[i-1].item)continue;
   U start=chair.first[onScreen[i].item];
   submit(interior+first,start-first);first=start+chair.indices;
  }
  submit(interior+first,group[3]-first);
 };
 if(!shadow&&cabinView&&(!panelView||backView)){
  rooms();
  int start=kit.interior.start;
  for(int i=0;i<nFittings;i++){if(i&&onScreen[i].item==onScreen[i-1].item)continue;
   auto range=kit.seat[onScreen[i].item];AirFit::submit(kit,{start,range.start-start},m);
   start=range.start+range.n;
  }
  AirFit::submit(kit,{start,kit.interior.start+kit.interior.n-start},m);
 }
 if(nslices){
  for(int i=0;i<nslices;++i){
   auto& s=slices[i];BindBuffer(UBO,palette);
   BufferData(UBO,sizeof s.pose,s.pose,STREAM);
   BindBuffer(ELEMENTS,m.trim[s.side]);submit(0,m.faces[s.side]);
   if(s.side)AirFit::submit(kit,kit.wing[s.side-1],m);
   else if(mapMode&&!shadow&&cabinView){BindBuffer(ELEMENTS,m.index);rooms();} // its seats and lining went with it
  }
  BindBuffer(ELEMENTS,m.index);Disable(0x3000);Disable(0x3001);
  if(panelView)BufferData(UBO,sizeof matrices,matrices,STREAM);
 }
 if(nFittings){
  BindBuffer(UBO,palette);
  Transform pose[43]={};
  for(int i=0;i<nFittings;i++){
   const auto& f=onScreen[i];auto& b=f.body;auto q=b.orient();
   pose[0]={q.x,.27f,q.y,0,q.z,0,b.p-q.rotate(b.pivot),1};
   BufferData(UBO,sizeof pose,pose,STREAM);
   const U s0=interior+chair.first[f.item],*cut=fore[pending].cut;if(!f.part)submit(s0,chair.indices);else if(f.part==2)submit(s0+cut[0],cut[1]-cut[0]);else{submit(s0,cut[0]);submit(s0+cut[1],chair.indices-cut[1]);}
   if(f.part!=1)AirFit::submit(kit,kit.seat[f.item],m);
  }
  if(panelView)BufferData(UBO,sizeof matrices,matrices,STREAM);
 }
 if(!shadow&&(StudioSurface::glazing||(deckView&&!panelView))){
  // The original aircraft pass is opaque. Draw Workshop glazing after solids.
  BindVertexArray(m.vao);UseProgram(shade);Uniform1ui(50,1);
  Enable(BLEND);BlendFunc(0x0302,0x0303);DepthMask(0);
  if(panelView){submit(0,group[0]);submit(group[0]+group[1],group[2]);}
  else submit(0,group[0]+group[1]);
  if(cabinView&&!panelView&&StudioSurface::glazing)submit(interior,group[3]);
  DepthMask(1);Disable(BLEND);Uniform1ui(50,0);
 }
 if(tornHull){UseProgram(shadow?depth:shade);Uniform1ui(51,0);tornHull=0;}
 if(dented&&!shadow){UseProgram(shade);Uniform1ui(52,0);dented=0;}
 if(slidNow.z>0&&!shadow){UseProgram(shade);Uniform3f(53,0,0,0);slidNow={};}
 
 Enable(CULL);BindVertexArray(boxVao);
 if(!shadow){BindBufferBase(UBO,2,0);pending=-1;}
}
bool init(){
 using namespace Render::GPU;
 H f=openf(opt("--studio-air=")?"studio-new-planes.bin":"new-planes.bin");U hdr[2];
 if(!valid(f)||!get(f,hdr,8)||hdr[0]!=0x384e4c50u||hdr[1]!=count){closef(f);return false;}
 shade=program("fleet",vsrc,fsrc,"",shadowing,damageFS);depth=program("fleet shadow",vsrc,airDepthFS,"#define SUN_PASS 1\n","",damageFS);
 if(!shade||!depth){closef(f);return false;}
 GenBuffers(1,&palette);U tris=0;
 for(auto&m:fleet){
  auto&s=m.spec;const int id=int(&m-fleet);
  U here;if(!get(f,&here,4)){closef(f);return false;}
  if(!(fitted[id]=here!=0))continue;
  if(!get(f,&traits[id],sizeof(Traits))){closef(f);return false;}
  adopt(id,traits[id]);
  if(!get(f,&s,sizeof s)||s.vertices>1000000||s.indices>2400000||s.joints<6||s.joints>16||s.samples>200||
     !get(f,m.joint,sizeof(Joint)*s.joints)||!get(f,m.probe,sizeof(Probe)*s.samples)){closef(f);return false;}
  if(Q(s.sections[0])+s.sections[1]+s.sections[2]+s.sections[3]!=s.indices){closef(f);return false;}
  for(U i=0;i<s.joints;i++)if(U(m.joint[i].parent)>=6){closef(f);return false;}
  for(U i=0;i<s.samples;i++)if(U(m.probe[i].part)>=6){closef(f);return false;}
  U bytes=s.vertices*32+s.indices*4;B* data=make<B>(bytes);
  if(!get(f,data,bytes)){dealloc(data);closef(f);return false;}
  auto& list=chairs[id];U n[3];
  if(!get(f,n,12)||n[2]>640||!get(f,list.first,n[2]*4)){dealloc(data);closef(f);return false;}
  list.groupSize=n[0];list.indices=n[1];list.n=n[2];
  if(!readFore(f,id)||!readLockers(f,id)){dealloc(data);closef(f);return false;}
  // Find the axis in the packed mesh, after all Studio resizing. The fan
  // disc is symmetric, while the triangle count varies across the blades.
  V lo{1.e8f,1.e8f,1.e8f},hi=-lo;
  for(U j=0;j<s.vertices;j++){
   const B* v=data+32*j;if(v[29]!=5)continue;
   V p;memcpy(&p,v,sizeof p);p.x=ab(p.x);
   lo={mn(lo.x,p.x),mn(lo.y,p.y),0};hi={mx(hi.x,p.x),mx(hi.y,p.y),0};
  }
  m.outerHub=(lo+hi)*.5f;
  if(isTest&&id==7)logline("A380 outer hub %.4f %.4f",m.outerHub.x,m.outerHub.y);
  AirFit::classify(m,data);
  Systems::measure(m,int(&m-fleet),data);
  GenVertexArrays(1,&m.vao);BindVertexArray(m.vao);
  GenBuffers(1,&m.vertex);BindBuffer(ARRAY,m.vertex);BufferData(ARRAY,s.vertices*32,data,0x88e4);
  attribute(0,3,32,0);attribute(1,3,32,12);attribute(2,2,32,24,true);
  for(int i=0;i<3;i++)VertexAttribDivisor(i,0);
  GenBuffers(1,&m.index);BindBuffer(ELEMENTS,m.index);BufferData(ELEMENTS,s.indices*4,data+s.vertices*32,0x88e4);
  makeEnvelope(m,int(&m-fleet),data);
  mapSurfaces(m,int(&m-fleet),data);if(mapMode){CabinRush::measure(m,int(&m-fleet),data);HullSkin::keep(m,int(&m-fleet),data);PlaneDents::keep(m,int(&m-fleet),data);}
  mapSeats(m,int(&m-fleet),data);
  AirFit::build(m,int(&m-fleet),data);
  dealloc(data);tris+=s.indices/3;
 }
 if(!readThings(f)){closef(f);return false;}
 BindVertexArray(0);BindBuffer(ARRAY,0);closef(f);
 Render::aircraftHook=renderAircraft;
 logline("FLEET models=%d triangles=%u",count,tris);
 return true;
}
void schedule(const State& a){
 pending=a.model;panelView=cabinView=deckView=backView=false;nslices=0;tornHull=mapMode?HullSkin::hull(a):0;dented=PlaneDents::show(a);
 matrices[23]={};
 matrices[20]={};
 matrices[20].x={1,Systems::intensity(a,4),Systems::intensity(a,5)};
 // Burn duration is already part of the engine state on the save tape.
 // Keep soot on a burnt-out engine after the active glow has subsided.
 matrices[20].y={clamp(a.spar[4].station*.27f,0,1),clamp(a.spar[5].station*.27f,0,1),float(a.model==0)};
 V pod=fleet[a.model].joint[5].pivot;matrices[20].z={pod.x,pod.y,fleet[a.model].outerHub.x};
 auto turn=[&](int k){return a.piece[k].away||a.spar[k].health<=0?0.f:a.phase;};
 matrices[20].p={turn(4),turn(5),fleet[a.model].outerHub.y};
 // All maps use the same fuselage profile, including exterior crash views.
 for(int j=0;j<4;j++){
  auto* p=Systems::profile[a.model]+4*j;
  matrices[16+j]={p[0],0,p[1],0,p[2],0,p[3],0};
 }
 nFittings=a.looseCount;
 for(int i=0;i<nFittings;i++){onScreen[i]=a.fittings[i];onScreen[i].body=fittingBody(a,i);}
 matrices[22]={};matrices[22].y={a.crush,0,0};matrices[21]={a.wings[0].bend,float(a.tears),a.wings[1].bend,0,wingGuide(a.model),0,{},0};
 matrices[21].p={fleet[a.model].spec.radius,span(a.model),length(a.model)};
 matrices[21].b=-cabin[a.model].floor;matrices[21].show=a.phase;
 matrices[22].z=a.wings[0].scar;matrices[22].c=a.wings[0].depth;
 matrices[22].p=a.wings[1].scar;matrices[22].show=a.wings[1].depth;
 slidNow=a.crashed&&a.skidDistance>.5f?V{.5f*float(a.opened),-1,clamp(.35f+a.skidDistance/45,0,1)}:V{};
 for(int i=0;i<a.tears;i++){
  const auto& h=a.hole[i];const float w[8]={h.p.x,h.p.y,h.p.z,isTorn(h)?1.f:0.f,h.h.x,h.h.y,h.h.z,0};memcpy(openings+8*i,w,sizeof w);
 }
 auto& m=fleet[a.model];
 for(U k=0;k<m.spec.joints;k++){
  auto& j=m.joint[k];auto& bit=a.piece[j.parent];
  Attitude q=bit.away?basis(bit.yaw,bit.pitch,bit.bank):a.orient();
  V anchor=bit.away?bit.p-q.rotate(bit.pivot):a.p;
  if(!bit.away&&j.parent>=4)anchor+=q.rotate(podOffset(a,j.parent));
  float show=Systems::lost(a,k)?0.f:1.f;
  if(j.role){
   if(j.role==1&&a.gear<.015f)show=0;
   float angle=j.role==1?1.49f*(1-a.gear):j.role==2?a.phase:
    j.pitch*a.pitchStick+j.bank*a.bankStick+j.yaw*a.rudder+j.flap*a.gear;
   if(j.role==2&&j.parent>=4&&(bit.away||a.spar[j.parent].health<=0))angle=0;
   float c=cosf(angle),s=sinf(angle);
   auto rot=[&](V v){return q.rotate(v*c+cross(j.axis,v)*s+j.axis*(dot(j.axis,v)*(1-c)));};
   V pivot=anchor+q.rotate(j.pivot);
   q={rot({1,0,0}),rot({0,1,0}),rot({0,0,1})};
   anchor=pivot-q.rotate(j.pivot);
  }
  float ceiling=wing(j.parent)&&a.piece[j.parent+4].away?a.spar[j.parent].reach:j.parent==0?-1.f:0;
  float wear=bit.away?.83f:a.crashed?.42f:a.spar[j.parent].strikes?.35f:0.f;
  bool flex=wing(j.parent)&&!bit.away;
  if(flex&&!ceiling)ceiling=100;
  matrices[k]={q.x,wear,q.y,flex?-1.f:j.parent==0&&a.snapped?a.seam:0,q.z,ceiling,anchor,show};
 }
 {
  auto& d=doorway[a.model];matrices[40]={};matrices[41]={};matrices[42]={};
  if(d.kind){
   auto q=a.orient();const float s=a.swing,t=s*s*(3-2*s);V hinge{-d.edge,d.sill,d.z};
   matrices[42].x={d.z,d.half,d.sill+.02f};matrices[42].damage=d.sill+d.height;matrices[42].y.x=mx(.3f,d.edge-d.deep-.35f);
   Attitude leaf=q;V anchor=a.p;
   if(d.kind==1){
    const float angle=t*atan2f(d.run,-doorDrop(a.model)),c=cosf(angle),n=sinf(angle);
    leaf={q.x*c+q.y*n,q.y*c-q.x*n,q.z};anchor=a.p+q.rotate(hinge)-leaf.rotate(hinge);
   }else{
    const float out=mn(1,t*3.2f),along=mx(0,(t-.3f)/.7f);
    anchor+=q.rotate({-(.17f+d.deep)*out,.02f*out,-(2*d.half+.22f)*along});
   }
   bool gone=a.snapped&&d.z>a.seam;for(int i=0;i<a.tears;i++)gone|=roundedOpening({-d.edge,d.sill+d.height*.5f,d.z},a.hole[i]);
   matrices[40]={leaf.x,a.crashed?.42f:0.f,leaf.y,0,leaf.z,0,anchor,gone?0.f:1.f};
   if(!staired(a)&&(d.kind==2&&stepsDown(a)||d.kind==2&&a.swing>.35f&&a.grounded&&!a.crashed&&len(a.v)<6)){
    const float k=clamp((a.swing-.35f)/.62f,.02f,1);V top{-d.edge,d.sill-.06f,d.z};
    anchor=a.p+q.rotate(top)-(q.x*(top.x*k)+q.y*(top.y*k)+q.z*(top.z));
    matrices[41]={q.x*k,0,q.y*k,0,q.z,0,anchor,1};
   }
  }
 }
 auto slice=[&](const Debris& bit,int part,float lo,float hi){
  auto& t=slices[nslices++];t.side=part?part-1:0;
  Attitude q=bit.orient();V anchor=bit.p-q.rotate(bit.pivot);
  for(int k=0;k<43;k++)t.pose[k]=matrices[k];
  for(U k=0;k<m.spec.joints;k++)if(m.joint[k].parent==part)
   t.pose[k]={q.x,.81f,q.y,lo,q.z,hi,anchor,matrices[k].show};
 };
 if(a.snapped){
  const auto& bay=a.piece[aftBay];
  slice(a.piece[1],0,bay.away?-bay.hi:-a.seam,-1);
  if(bay.away)slice(bay,0,-bay.lo,-bay.hi);
 }
 for(int i=6;i<wingEnd;i++)if(a.piece[i].away)
  slice(a.piece[i],2+(i&1),a.piece[i].lo,a.piece[i].hi);

}
void preview(int choice,V centre,float yaw){
 State a={};a.model=choice;a.p=centre;a.yaw=yaw;a.pitch=.075f;a.bank=-.19f;
 double t=now();a.phase=float(t-int(t))*31.415927f;
 schedule(a);
}
static float cabinShows=60; // metres from the skin; the crew check turns it off to time it
static void queueBody(){
 auto& a=currentAir();
 if(!a.exists)return;
 V d=a.p-camera.eye;
 bool visible=inView(d,.8f*mx(length(a.model),span(a.model)),dot(d,d));
 if(!visible)for(auto& t:a.piece)if(t.away){
  V delta=t.p-camera.eye;
  if(inView(delta,span(a.model)*.45f,dot(delta,delta))){visible=true;break;}
 }
 if(!visible)for(int j=0;j<a.looseCount;j++){
  V delta=fittingBody(a,j).p-camera.eye;
  if(inView(delta,1,dot(delta,delta))){visible=true;break;}
 }
 if(!visible)return;
 schedule(a);
 auto& spec=fleet[a.model].spec;
 panelView=a.pilot&&a.cockpit&&len(camera.eye-a.p-a.orient().rotate(pilotEye(a)))<.15f;
 cabinView=(a.crashed||currentAir().walkers[0].inside||currentAir().walkers[1].inside||a.tears||a.swing>0)&&awayFrom(a,camera.eye)<length(a.model)+65.f;
 // Whoever comes near a sound one sees its seats and lining too, behind the glass.
 if(mapMode&&awayFrom(a,camera.eye)<cabinShows)cabinView=true;
 deckView=len(camera.eye-a.p-a.orient().rotate(pilotEye(a)))<62;if(deckView)matrices[23].c=1;
 if(panelView){backView=dot(camera.dir,a.orient().z)>-.55f;cabinView=backView;}
 if(cabinView&&!panelView){
  // Evaluate each camera separately, including split screen and the
  // third-person aisle camera. Never apply this to detached sections.
  auto& c=cabin[a.model];V eye=a.orient().inverse(camera.eye-a.p);
  if(ab(eye.x)<c.half&&eye.y>=c.floor&&eye.y<c.floor+c.ceiling+(a.model==7?2.8f*grown:0.f)&&
     eye.z>=c.z0-.1f&&eye.z<=cabinEnd[a.model]+.1f&&(!a.snapped||eye.z<a.seam))
   matrices[23].show=1;
  if(inDeck(a.model,eye))matrices[23].show=1;
  matrices[23].p.z=frameEnd(a.model);
  // The same for somebody in the part that came off.
  if(a.snapped&&nslices)for(int k=0;k<(a.piece[aftBay].away?2:1);k++){
   const int part=k?aftBay:1;const auto& b=a.piece[part];if(!b.away)continue;float lo,hi;reachOf(a,part,lo,hi);
   const V at=b.orient().inverse(camera.eye-b.p)+b.pivot;auto& m=slices[k].pose[23];m.p.z=matrices[23].p.z;
   if(at.x*at.x+at.y*at.y<c.half*c.half*1.1f&&at.z>lo-.1f&&at.z<hi+.1f){m.show=1;if(!pieceNow&&eye.z>=a.seam)matrices[23].show=0;}
  }
 }
 // What the screens in the cockpit read.
 {float heading=a.yaw*57.29578f;heading-=360.f*fl(heading/360.f);auto& m=matrices[23];m.y={a.pitch,a.bank,heading};m.b=a.throttle;m.z={3.6f*len(a.v),a.p.y-spec.height,a.gear};}
 if(panelView){
  auto& m=matrices[23];m.c=0;m.p={0,0,frameEnd(a.model)};m.show=1;
 }
}
// A Studio map has aircraft but no city airport.
void draw(){drawAll=true;}
bool active(){return aboard(0)!=nullptr;}
V sound(){
 auto* craft=aboard(0);if(!craft)craft=aboard(1);
 if(!craft)return {};
 auto& a=*craft;int seat=aboard(0)?0:1;
 bool enclosed=a.walkers[seat].inside?!a.walkers[seat].outside:a.cockpit!=0;
 return {a.rpm,len(a.v),(enclosed?.52f:1.f)*(a.model==0?-1.f:1.f)};
}
void reset();void remember();void restore();bool writeState(H);bool readState(H,bool);
static V probeWorld(const Probe& probe){
 auto& d=currentAir().piece[fragment(currentAir(),probe)];
 return !d.away?currentAir().p+currentAir().orient().rotate(probeLocal(currentAir(),probe)):
  d.p+basis(d.yaw,d.pitch,d.bank).rotate(probe.p-d.pivot);
}
// Use the same radius for traffic, detached physics and the surface
// against which a walking player or passing vehicle is tested. On a
// snapped tail the adjoining aft skin already has its own probes.
static float wreckRadius(const Probe& v){
 return currentAir().snapped&&v.part==1?v.r*.31f:v.r;
}
// Where every part of a wreck is, worked out once a step for all who ask, with
// a box round each eight of them so that most are passed over.
static bool parts(const State& a);
struct Hulk {V p[832];float r[832];V lo[104],hi[104],low,high,at;float yaw,pitch,bank;const State* of;int tick,n,tears,breaks,loose;};
static Hulk* hulks;
static bool placed06; // while many ask at once, one with somebody at the controls counts too
static const Hulk* hulk(){
 State& a=currentAir();if(!mapMode||!a.crashed||(a.pilot&&!placed06))return nullptr;
 auto& m=fleet[a.model];if(m.n>832)return nullptr;
 const Q name=Q(&a)/sizeof(State);if(!hulks){hulks=make<Hulk>(64);for(int i=0;i<64;i++)hulks[i].tick=-1;}
 Hulk& w=hulks[(name^(name>>6))&63];if(w.of==&a&&w.tick==simTick)return &w;
 // One that lies still is where it was.
 const bool same=w.of==&a&&w.tick==simTick-1&&w.at.x==a.p.x&&w.at.y==a.p.y&&w.at.z==a.p.z&&w.yaw==a.yaw&&w.pitch==a.pitch&&w.bank==a.bank&&w.tears==a.tears&&w.breaks==a.breaks&&w.loose==a.looseCount&&!a.pilot&&parts(a);
 w.tick=simTick;if(same)return &w;
 w.of=&a;w.n=m.n;w.at=a.p;w.yaw=a.yaw;w.pitch=a.pitch;w.bank=a.bank;w.tears=a.tears;w.breaks=a.breaks;w.loose=a.looseCount;
 w.low={1e8f,1e8f,1e8f};w.high=-w.low;
 for(int k=0;k<m.n;k++){
  auto& v=m.samples[k];const bool out=cutOut(a,v);w.p[k]=out?V{0,-9000,0}:probeWorld(v);w.r[k]=out?0.f:wreckRadius(v);
  const V half={w.r[k],w.r[k],w.r[k]};V& lo=w.lo[k>>3];V& hi=w.hi[k>>3];
  if(!(k&7)){lo={1e8f,1e8f,1e8f};hi=-lo;}
  if(!out){lo=Phys::least(lo,w.p[k]-half);hi=Phys::most(hi,w.p[k]+half);w.low=Phys::least(w.low,lo);w.high=Phys::most(w.high,hi);}
 }
 const V chair{.33f,.33f,.33f};for(int i=0;i<a.looseCount;i++)if(a.fittings[i].body.away!=3){w.low=Phys::least(w.low,a.fittings[i].body.p-chair);w.high=Phys::most(w.high,a.fittings[i].body.p+chair);}
 return &w;
}
// The same, if it has been worked out in this step. Nothing is changed by asking.
static const Hulk* known(const State& a){
 if(!hulks||!mapMode||!a.crashed||(a.pilot&&!placed06))return nullptr;const Q name=Q(&a)/sizeof(State);const Hulk& w=hulks[(name^(name>>6))&63];
 return w.of==&a&&w.tick==simTick?&w:nullptr;
}
// Several cores may ask at once about a wreck that has been placed in this step.
static bool bodyOverlap(State& a,V p,V h){
 if(!a.exists)return false;
 for(int i=0;i<a.looseCount;i++)if(a.fittings[i].body.away!=3&&Phys::dist2(a.fittings[i].body.p,p,h)<.328f*.328f)return true;
 auto&m=fleet[a.model];
 const Hulk* w=known(a);
 if(!w){Bind use(a);w=hulk();}
 for(int k=0;k<m.n;k++){
  if(w&&!(k&7)){const V& lo=w->lo[k>>3];const V& hi=w->hi[k>>3];if(lo.x>p.x+h.x||hi.x<p.x-h.x||lo.y>p.y+h.y||hi.y<p.y-h.y||lo.z>p.z+h.z||hi.z<p.z-h.z){k+=7;continue;}}
  auto& v=m.samples[k];if(cutOut(a,v))continue;V delta;float r;
  if(w){delta=w->p[k]-p;r=w->r[k];}else{Bind use(a);delta=probeWorld(v)-p;r=wreckRadius(v);}
  V q={mx(0,ab(delta.x)-h.x),mx(0,ab(delta.y)-h.y),mx(0,ab(delta.z)-h.z)};
  if(dot(q,q)>=r*r)continue;
  if(!v.part&&a.tears&&!a.piece[fragment(a,v)].away){
   V contact=p+V{clamp(delta.x,-h.x,h.x),clamp(delta.y,-h.y,h.y),clamp(delta.z,-h.z,h.z)};
   if(emptySkinOf(a,a.orient().inverse(contact-a.p)))continue;
  }
  return true;
 }
 return false;
}
// `sole`: how far a foot reaches to each side. Whatever would stop somebody standing
// here has to be found as floor as well, or they sink in between two ribs and stay there.
static float bodyFloor(V p,float down,float sole=0){
 float top=-1000;auto off=[&](float d){d=mx(0,ab(d)-sole);return d*d;};
 if(!currentAir().exists)return top;
 for(int i=0;i<currentAir().looseCount;i++){
  if(currentAir().fittings[i].body.away==3)continue;
  V d=currentAir().fittings[i].body.p-p;float q=.328f*.328f-off(d.x)-off(d.z);
  if(q<0)continue;
  float y=d.y+__builtin_sqrtf(q);if(y<=.0001f&&y>=-down)top=mx(top,p.y+y);
 }
 auto&m=fleet[currentAir().model];
 const Hulk* w=hulk();
 for(int k=0;k<m.n;k++){
  if(w&&!(k&7)){const V& lo=w->lo[k>>3];const V& hi=w->hi[k>>3];if(lo.x>p.x+sole||hi.x<p.x-sole||lo.z>p.z+sole||hi.z<p.z-sole||lo.y>p.y||hi.y<p.y-down){k+=7;continue;}}
  auto& v=m.samples[k];if(cutOut(currentAir(),v))continue;V d=(w?w->p[k]:probeWorld(v))-p;float r=wreckRadius(v),q=r*r-off(d.x)-off(d.z);
  if(q<0)continue;
  float y=d.y+__builtin_sqrtf(q);
  if(y<=.0001f&&y>=-down){
   auto& a=currentAir();
   if(!v.part&&a.tears&&!a.piece[fragment(a,v)].away&&emptySkin(a.orient().inverse(p+V{clamp(d.x,-sole,sole),y,clamp(d.z,-sole,sole)}-a.p)))continue;
   top=mx(top,p.y+y);
  }
 }
 return top;
}
// Aircraft probe the level without their own contacts.
float bed(V p,float depth){return Terrain::floor(p,depth,mx(floorY(p,depth),Phys::floor(p,depth)));}
void leave(){
 Bind use(forSeat(0));
 State& a=currentAir();if(!active())return;
 if(a.walkers[0].inside){
  InPiece in(a,pieceOf(a,0));V eye=leaveSeat(0);
  // An explicit exit from a settled wreck should not leave a world
  // walker inside the solid fuselage probes. Prefer the nearer side.
  if(a.crashed&&len(a.v)<4.f){
   auto q=a.orient();
   float side=q.inverse(eye-a.p).x<0?-1.f:1.f;
   float reach=fleet[a.model].spec.radius+1.35f;
   if(!groundUser(eye+q.x*(side*reach),1))groundUser(eye-q.x*(side*reach),1);
   lastFallEye06[0]=a.walkers[0].exit=user.eye;
  }
  return;
 }
 a.pilot=0;a.pitchStick=a.bankStick=a.rudder=a.thrust=a.throttle=0;
 a.assist=a.engine=0;a.braking=1;
 V door=a.p+a.orient().x*(fleet[a.model].spec.radius+1.35f);
 user={door+V{0,1,0},a.yaw-1.57f,-.1f,0,0,0,false};
 if((a.grounded||(a.crashed&&len(a.v)<4.f))&&!groundUser(door,1))user.eye.y+=1.5f;
 notice("Left aircraft");
}
void weapons(State& a,int who,bool gun,bool shot);
static void startBody(int index){
 currentAir()={};pending=-1;
 State& a=currentAir();a.model=inService(index);a.exists=a.pilot=a.engine=1;
 a.throttle=.72f;a.rpm=.8f;
 auto& s=fleet[a.model].spec;
 for(auto& piece:a.spar){piece.health=piece.area=piece.moment=1;piece.reach=span(a.model)*.5f;}
 if(startMode==1||startMode==3){

  a.yaw=1.57079633f;a.gear=a.gearDown=1;
  if(startMode==1){
   a.p={merseyMode?-3400.f:-495.f,s.height+.07f,Apron::centreZ()};a.throttle=0;a.rpm=.19f;a.grounded=1;
   notice("W throttle     Down to lift off");
  }else{
   a.p={merseyMode?-3370.f:-800.f,24,Apron::centreZ()};a.assist=1;a.throttle=.35f;
   a.v={clamp(.61f*speed(a.model),40,84),-2.3f,0};
   notice("Landing assist     Steer for manual");
  }
 }else{
  if(merseyMode){
   // Follow the estuary inland, or cross the Exchange from the east.
   a.p=merseyOrigin+(startMode==2?V{970,136,-135}:V{0,115,1770});
   if(startMode==2)a.yaw=-1.57079633f;
  }else a.p=startMode==2?V{1392,112,-233}:V{0,55,1510};
  a.v=forward(a.yaw)*speed(a.model);
  notice(single[a.model]?"Flight    /    Click for the cannon    X for a missile":"Flight    /    Pull back to climb    Triangle to walk");
 }
 }
void parkTest(int kind){
 int saved=startMode;startMode=0;spawn(1);startMode=saved;
 auto& a=currentAir();
 a.p={-606,kind==0?4.f:kind==1?1.74f:12.f,-1432};
 a.v=kind==0?V{0,0,-75}:kind==1?V{0,-3,-38}:V{0,-33,-5};
 a.park=kind+1;user.eye=a.p;
}
void roadTest(int kind,V start,float yaw){
 parkTest(kind);
 auto& a=currentAir();
 a.yaw=yaw;a.p=start+V{0,a.p.y,0};a.v=basis(yaw,0,0).rotate(a.v);
 user.eye=a.p;user.yaw=yaw;
}
// Same undamaged estate, underlying contacts, flight model, and controls
// as a regular airborne start. Only the approach location is different.
void estateTest(int model){
 int mode=startMode;startMode=0;spawn(model);startMode=mode;
 currentAir().p={493,17,1416};user.eye=currentAir().p;
}
static void manualLook06(State& a,float dx,float dy){
 a.viewYaw+=dx;
 if(!dy)return;
 if(a.cockpit)a.viewPitch=clamp(a.viewPitch+dy,-1.48f,1.48f);
 else{
  float base=a.pitch*.68f-.24f;
  a.viewPitch=clamp(clamp(base+a.viewPitch,-1.48f,1.36f)+dy,-1.48f,1.36f)-base;
 }
}
// Remember the preferred clear view separately for each controller.
struct Aftermath {float range;int tick,choice;bool on;};
static Aftermath aftermath[2];
Camera view(int who){
 Bind body(forSeat(who));
 if(currentAir().walkers[who].inside){
  InPiece in(currentAir(),pieceOf(currentAir(),who));Camera c=cabinCamera(who);if(!replay)c=Gait::lens(c,who,false);
  if(!third06[who])return c;
  auto& a=currentAir();auto& s=a.walkers[who];auto deck=cabinAt07(a.model,s.local);
  if(s.outside)return walkView06(c,who,2.1f);
  // Keep the camera above the aisle and inside the same moving shell.
  V d=norm(-c.dir+c.right*.127f+c.up*.064f);
  V v=a.orient().inverse(d),p=localEyes(s);float last=0;
  if(stanceUp(a,who).y<.97f||inFore(a.model,s.local)){
   auto shell=cabin[a.model];float lo,hi;reachOf(a,pieceNow,lo,hi);
   for(float t=.05f;t<2.35f;t+=.05f){V next=p+v*t;if(next.x*next.x+next.y*next.y>(shell.half-.14f)*(shell.half-.14f)||next.y<shell.floor+.14f||next.y>(a.model==7?topDeck:shell.floor+shell.ceiling)-.12f||next.z<(fore[a.model].n?deckFront(a.model)+.2f:shell.z0+.2f)||next.z>cabinEnd[a.model]-.12f||(pieceNow&&(next.z<lo+.1f||next.z>hi-.1f))||(a.model==7&&!inFore(7,next)&&ab(next.y-.29f*grown)<.26f)||inWay(a.model,next,.13f))break;last=t;}
   if(last>.6f)c.eye+=d*last;
   return c;
  }
  for(float t=.05f;t<2.35f;t+=.05f){
   V next=p+v*t;
   if(a.model==7){
    // Keep the boom on its own side of the stair rail while traversing
    // the upper bypass, and out of the overhead liner at each landing.
    auto there=cabinAt07(a.model,{next.x,s.local.y,next.z});
    if(next.z>stairsFrom&&next.z<stairsTo&&((s.local.x>stairsSide)!=(next.x>stairsSide)))break;
    bool lane=s.local.y>.12f&&next.z>=laneFrom-.01f&&next.z<=laneTo+.01f;
    if(next.x<-.62f||next.x>(lane?1.78f*grown:there.aisle+.08f)||next.y<there.floor+.22f||next.y>there.floor+there.ceiling-.12f)break;
   }
   if((a.model!=7&&ab(next.x)>mx(ab(s.local.x),deck.aisle+.08f))||next.z<deck.z0+1.45f||next.z>cabinEnd[a.model]-.12f||
     next.y<deck.floor+.25f||next.y>deck.floor+deck.ceiling-.15f)break;
   last=t;
  }
  if(last>.74f)c.eye+=d*last;
  return c;
 }
 auto& a=currentAir();auto& m=fleet[a.model];auto q=a.orient();
 float l=length(a.model);
 if(a.cockpit){
  V from=a.p+q.rotate(pilotEye(a));auto head=basis(a.viewYaw,a.viewPitch-.015f,0);
  return {from,-q.rotate(head.z),q.rotate(head.x),q.rotate(head.y),.662f,(split?W/2:W)/float(Ht)};
 }
 auto& after=aftermath[who&1];const bool wrecked=mapMode&&a.crashed;
 if(!wrecked)after={};
 V behind=-forward(a.yaw+a.viewYaw,clamp(a.pitch*.68f-.24f+a.viewPitch,-1.48f,1.36f));
 V centre=a.p+V{0,m.spec.radius*.3f+.04f*l,0};
 float range=mx(length(a.model)*.96f,span(a.model)*(split?1.59f:.99f))+4;
 V n;
 V pos;
 if(wrecked){
  // Stop on the aircraft side of the first obstruction. Looking for an
  // empty point beyond it left the camera staring at the back of a wall.
  const float close=range*.70f,clear=mx(2.f,m.spec.radius*1.8f);
  if(!after.on){after.on=true;after.range=range;after.tick=simTick;}
  int dt=simTick-after.tick;after.tick=simTick;
  for(int i=0;i<dt&&i<30;i++)after.range+=(close-after.range)*.045f;
  V focus=centre;float best=-1;int choice=-1;
  auto tryView=[&](int id,V from,V direction){
   float room=after.range+.55f;
   ::Live::ray(from,direction,room,n,&a);
   room-=.55f;
   if(room<clear)return;
   const float score=room*(id==0?1.f:.86f)+(after.choice==id?close*.10f:0);
   if(score<=best)return;
   V eye=from+direction*room;
   if(::Live::overlap(eye,{.32f,.32f,.32f}))return;
   best=score;choice=id;focus=from;pos=eye;
  };
  tryView(0,centre,behind);
  if(best<after.range*.54f||after.choice>0){
   const V right={-behind.z,0,behind.x};
   tryView(1,centre,norm(behind+V{0,1.35f,0}));
   for(int i=0;i<2&&best<close*.91f;i++){
    const float side=i?1.f:-1.f;
    tryView(2+i,centre,norm(behind+right*(side*1.6f)+V{0,.7f,0}));
   }
   // A wall can run through the centre of a long aircraft.
   for(int i=0;i<2&&best<close*.45f;i++){
    V end=centre+q.z*(l*(i?.27f:-.27f));
    tryView(4+i,end,norm(behind+V{0,.85f,0}));
   }
  }
  if(choice<0){
   // Fully enclosed. Show the point of entry from outside until a gap opens.
   pos=centre+behind*after.range;
   for(int k=0;k<12&&::Live::overlap(pos,{.32f,.32f,.32f});k++)pos+=V{0,3.5f,0};
  }else after.range=mn(after.range,len(pos-focus));
  after.choice=choice;
  centre=focus;
 }else{
  ray(centre,behind,range,n);
  pos=centre+behind*mx(m.spec.radius*1.7f,range-.13f);
 }
 float floor=bed(pos+V{0,1,0},2);
 pos.y=mx(pos.y,floor+.32f);
 Camera result=look(pos,centre);
 result.tanHalfY=.56f*(zoom06[who]==1?.65f:zoom06[who]==2?1.24f:1.f);return result;
}
Camera view(){return view(0);}
void controls(float dt){
 Bind body(forSeat(0));
 auto& a=currentAir();
 if((pressed['F']||(exitPad06()&&!(pad.buttons&8192)))&&a.pilot==1&&!a.grounded&&!a.crashed){enter(0);return;}
 if(exitPad06()||(a.crashed&&pressed['F'])){leave();return;}
 if(pressed['V']||tap(32768)){
  if(a.walkers[0].inside){if(tap(32768)&&a.pilot)notice("Pilot seat occupied");else takeControls(0);}
  else if(single[a.model]&&!a.crashed&&!a.grounded&&!pressed['V']&&!(pad.buttons&32))weapons(a,0,false,true);
  else enter(0);
  return;
 }
 float dx=dragX*.004f*sensitivity+dt*axisPad(pad.rx)*2.68f;
 float dy=(-dragY*.004f*sensitivity+dt*axisPad(pad.ry)*2.68f)*(invertLook?-1.f:1.f);
 if(currentAir().walkers[0].inside){
  if(pressed['E']||tap(16384)){if(nearDoor(a,a.walkers[0])&&(!a.crashed||!a.door))useDoor(0);else kickPanel(0);}
  walk(0,keys['W']-keys['S']+axisPad(pad.ly),keys['D']-keys['A']+axisPad(pad.lx),
    dx,dy);
  return;
 }
 if(pressed['F']){leave();return;}
 if(pressed['C']||viewPad()){a.cockpit=!a.cockpit;a.viewPitch=a.viewYaw=0;}
 if(a.crashed&&!split){dx+=dt*2.f*(keys[39]-keys[37]);dy+=dt*1.67f*(keys[38]-keys[40]);}
 manualLook06(a,dx,dy);
 if(a.crashed)return;
 if(pressed['B']){
  if(Systems::thrust(a)<=0)notice("Engine failure");
  else{a.engine=!a.engine;a.assist=0;notice(a.engine?"Engine running":"Engine off");}
 }
 if((pressed['G']||gearPad())&&!a.grounded&&!a.gearLost){a.gearDown=!a.gearDown;a.assist=0;notice(a.gearDown?"Gear lowering":"Gear retracting");}
 a.pitchStick=clamp(keys[33]-keys[34]+(!split)*(keys[40]-keys[38])-axisPad(pad.ly),-1,1);
 a.bankStick=clamp(keys['D']-keys['A']+axisPad(pad.lx),-1,1);
 a.rudder=clamp(keys['E']-keys['Q']+!!(pad.buttons&512)-!!(pad.buttons&256),-1,1);
 a.thrust=clamp(keys['W']-keys['S']+(int(pad.rt)-int(pad.lt))/255.f,-1,1);
 a.braking=keys[32]||!!(pad.buttons&(single[a.model]&&!a.grounded?1:4096|1));
 if(single[a.model])weapons(a,0,mouseFiring||keys[13]||(pad.buttons&4096),bigClick||pressed['X']);
 if(a.assist&&(a.braking||ab(a.pitchStick)+ab(a.bankStick)+ab(a.rudder)+ab(a.thrust)>.07f)){
  a.assist=0;notice("Manual control");
 }
}
static double airSpent[9];
struct AirTimer {
 int index;
 double start;
 explicit AirTimer(int i):index(i),start(isTest?now():0){}
 ~AirTimer(){if(isTest)airSpent[index]+=1000*(now()-start);}
};
#include "flight_contact.inc"
#include "crash_fx05.inc"
#include "cabin_rush.inc"
#include "impact05.inc"

static float approach(float current,float target,float gain){
 return current+(target-current)*clamp(gain,0,1);
}
 static void suffer(State&);static void sufferLanding(State&,float);
 static void wingsLand(State&,float);
#include "air_crew.inc"
 #include "flight_lift.inc"
static void dynamics(State& a,const Spec& s,float dt){
 float cruise=speed(a.model);
 a.throttle=clamp(a.throttle+a.thrust*(a.grounded?.58f:.53f*response[a.model])*dt,0,1);
 a.gear=clamp(a.gear+(a.gearDown?.69f:-.78f)*dt,0,1);
 float rpm=a.engine?.18f+.82f*a.throttle:0;
 rpm*=Systems::thrust(a);
 a.rpm=approach(a.rpm,rpm,dt*2.8f);
 a.phase+=a.rpm*(a.model==0?47:8)*dt;
 if(a.phase>6.2831853f)a.phase-=6.2831853f;
 if(a.park){
  if(a.park!=1)a.v.y-=dt*9.81f;
  return;
 }
 float v=len(a.v);
 if(a.assist){
  a.bank=a.yawRate=a.rollRate=a.pitchRate=0;
  a.yaw=1.57079633f;
  if(a.grounded){
   a.throttle=0;a.braking=1;a.pitch=approach(a.pitch,0,dt*7.f);
   v=mx(0,v-7.15f*dt);
   if(v<.01f){a.assist=0;a.braking=0;notice("Landed");}
   a.v={v,0,0};
  }else{
   float h=a.p.y-s.height-.064f;
   a.pitch=approach(a.pitch,h<3?.058f:.01f,dt*4);
   float sink=clamp(v*h/mx(32,Apron::touchdown()-a.p.x),.7f,4.1f);
   a.v={a.v.x,-sink,0};
  }
  return;
 }
 if(a.grounded){
  float side=clamp(a.rudder+a.bankStick,-1,1);
  a.yaw+=side*clamp(v*.105f,0,1)*dt*1.34f*s.rate/(1+.036f*v);
  a.bank=approach(a.bank,0,dt*8.f);a.rollRate=a.yawRate=0;
  float desired=a.engine?a.throttle*cruise*1.23f:0;
  desired*=Systems::thrust(a);
  v=mx(0,v+dt*(clamp((desired-v)*.235f,-4,9.7f)-.29f-(a.braking?12.f:0.f)));
  float lift=clamp((v/cruise-.225f)*4.7f,0,1);
  a.pitch=approach(a.pitch,.19f*mx(0,a.pitchStick)*lift,dt*4);
  if(a.pitch>.043f&&v>cruise*.357f&&(a.spar[2].area+a.spar[3].area>1.18f)){
   a.grounded=0;a.pitchRate=.095f;
   notice("Airborne    /    G to raise landing gear");
  }
  a.v=forward(a.yaw,a.grounded?0.f:a.pitch)*v;
  return;
 }
 airborne(a,s,dt);
}
// How long an aircraft has not stirred. Anything done to it starts the count again.
struct Nap {V p;float yaw,pitch,bank;int ticks,impacts,tears,breaks;int trial,broken;V at,lay;};static Nap naps[mostPlanes];
// Time to look whether it still lies as it did. One step tells whether it is
// free to drop. When something has broken since, it is let go for a few more,
// as one left balanced on a single edge takes that long to begin to tip.
static bool looks(int i){return naps[i].trial>0||(simTick+i*7)%30==0;}
static bool parts(const State& a){ // all lie still
 for(int j=1;j<fragmentCount;j++)if(a.piece[j].away==1)return false;
 for(int j=0;j<a.looseCount;j++)if(a.fittings[j].body.away!=2&&!(a.fittings[j].body.away==3&&a.fittings[j].body.quiet>50))return false;
 return true;
}
static bool stirless(const State& a){
 if(!mapMode||(a.impactTick&&a.age-a.impactTick<280))return false;
 // Wedged somewhere it would shiver for ever; what matters is that it gets nowhere.
 if(a.crashed)return dot(a.v,a.v)<2&&dot(a.omega,a.omega)<.4f;
 return dot(a.wings[0].rate,a.wings[0].rate)+dot(a.wings[1].rate,a.wings[1].rate)<1e-5f&&dot(a.v,a.v)==0&&dot(a.omega,a.omega)==0&&a.grounded&&!a.pilot&&!a.engine&&!a.door&&a.swing<=0&&a.rpm<.001f&&a.throttle<=0&&a.pitch==0&&a.bank==0;
}
static void noteRest(const State& a,int i){
 auto& n=naps[i];
 const float far=a.crashed?.08f:.0005f,round=a.crashed?.02f:0;
 const bool same=stirless(a)&&len(a.p-n.p)<=far&&ab(a.yaw-n.yaw)<=round&&ab(a.pitch-n.pitch)<=round&&ab(a.bank-n.bank)<=round&&(a.crashed||a.impacts==n.impacts)&&a.tears==n.tears&&a.breaks==n.breaks;
 if(same){if(n.ticks<1000)++n.ticks;}else n={a.p,a.yaw,a.pitch,a.bank,0,a.impacts,a.tears,a.breaks};
}
static bool lying(){return U(steppingPlane)<U(mostPlanes)&&naps[steppingPlane].ticks>=40&&!looks(steppingPlane);}
static bool supportLost(const State& a,int i){
 if(U(i)>=U(mostPlanes))return false;
 auto* last=LooseAir::lastContact[i];
 for(int j=1;j<fragmentCount;j++)if(a.piece[j].away==2&&last[j].disturbed(a.piece[j].p))return true;
 for(int j=0;j<a.looseCount;j++)if(a.fittings[j].body.away==2&&last[fragmentCount+j].disturbed(a.fittings[j].body.p))return true;
 return false;
}
// Nothing about it needs doing at all.
static bool asleep(const State& a,int i){return naps[i].ticks>=40&&!a.pilot&&!a.walkers[0].inside&&!a.walkers[1].inside&&parts(a)&&stirless(a)&&!looks(i)&&!supportLost(a,i);}
namespace SolidHull {static void step(State&);}
static void bodyStep(float dt){
 AirTimer all(0);
 State& a=currentAir();if(!a.exists)return;
 auto& m=fleet[a.model];auto& s=m.spec;
 ++a.age;doorTick(a,dt);
 Systems::advance(a,dt);
 a.cutCount=0;
 // A wreck that has come to rest is only felt for now and then, in case what
 // it lies on has gone. Whoever is inside can still walk about.
 if(lying()){
  if(!parts(a)||supportLost(a,steppingPlane)){{AirTimer timer(3);loose(dt);}tendSeats(a,dt);}
  if(a.pilot){auto& who=a.pilot==2?guest:user;who.eye=a.p;who.yaw=a.yaw;who.pitch=a.pitch;who.grounded=a.grounded;}
  seatTick(dt);return;
 }
 {AirTimer timer(1);SolidHull::step(a);}
 strain(dt);crumple(a);suffer(a);
 V before=a.p;Attitude previous=a.orient();
 // Once a wreck tumbles, its orientation cannot steer the outside camera.
 // Keep the orbit in the recorded offsets so both save and tape retain it.
 float heading=a.yaw+a.viewYaw,elevation=a.pitch*.68f-.24f+a.viewPitch,nose=a.yaw;
 Crew::fly(a,dt);
 if(!a.crashed)dynamics(a,s,dt);
 else{
  a.v.y=mx(-85,a.v.y-9.81f*dt);
  a.v=a.v/(1+dt*(a.carrying?.20f:len(a.v)*.00064f));
  a.rpm=approach(a.rpm,0,dt*3);
  a.omega=a.omega/(1+dt*.91f);
  tumble(a.yaw,a.pitch,a.bank,a.omega,dt);
 }
 // Rolling through the vertical swaps which way the nose is said to point.
 // Anyone inside keeps facing the way they were, and only turns with a spin.
 {float turn=a.yaw-nose;turn-=6.28318531f*fl(turn/6.28318531f+.5f);if(a.crashed||ab(turn)>.5f)for(auto& s:a.walkers)if(s.inside)s.yaw-=turn+(a.crashed?a.omega.y*dt:0.f);}
 V next=before+a.v*dt;
 const float rising=mx(0,a.v.y);
 if(a.crashed||len(a.v)>2.5f){AirTimer timer(2);sweep(before,previous,next,a.orient());}
 // Walls, floors and rubble hold a wreck up. They never lift it, or it would
 // work its way up the building it is in.
 if(mapMode&&a.crashed){a.v.y=mn(a.v.y,rising);next.y=mn(next.y,before.y+rising*dt+.001f);}
 {AirTimer timer(3);loose(dt);}
 tendSeats(a,dt);
 if(!groundStrike(a,before,next,dt)){
 float horizontal=__builtin_sqrtf(a.v.x*a.v.x+a.v.z*a.v.z);
 float down=mx(0,-a.v.y);
 // Spawned aircraft, wheels and belly use the exact edited collision surface.
 // Only an actual damaged belly contact can deform grass or road surfaces.
 V sample={next.x,mx(before.y,next.y)+.48f,next.z};
 float depth=s.height+ab(a.v.y*dt)+1.75f;
 float floor=mx(-4.f,runway(sample,depth));
 bool wheels=!a.crashed&&a.gear>.86f;
 float clearance=wheels?s.height:s.radius*.97f;
 if(wheels){
  V aft=a.orient().z*s.axle;
  for(int side=-1;side<=1;side+=2){
   V foot=aft+a.orient().x*(s.track*side);
   float tyre=runway({sample.x+foot.x,sample.y,sample.z+foot.z},depth);
   if(ab(tyre-floor)<.29f)floor=mx(floor,tyre);
  }
 }
 if(next.y<=floor+clearance+(a.grounded?.15f:.001f)&&a.v.y<=.001f){
  if(!a.crashed&&(!wheels||down>7.7f||ab(a.bank)>.26f||a.pitch<-.19f||a.pitch>.39f||floor<-3.8f)){
   crash({next.x,floor,next.z},true,down>12||horizontal>65);
  }
  if(a.crashed){
   V current={next.x,floor,next.z};
   if(!a.impactTick){impactStart(a,current,down,0,false);a.restTicks=-1;}
   float power=terrainLoad(down,horizontal);
   bool excavated=power>10&&execute({simTick,-5,current,{before.x,floor,before.z},power},true);
   if(excavated){
    float priorFloor=floor;
    floor=mx(-4,runway(sample,depth+4));
    // A deep vertical arrival buries the belly and transfers momentum
    // into the displaced bed. Apply this impulse once, independently of
    // the ongoing abrasion used for a shallow, sustained scrape.
    float penetration=mx(0,priorFloor-floor);
    if(down>9&&penetration>.018f&&horizontal>.01f){
     float impulse=mn(horizontal*.94f,(down-9)*clamp(.095f+.49f*penetration,.095f,.47f));
     float retained=1-impulse/horizontal;
     a.v.x*=retained;a.v.z*=retained;horizontal-=impulse;
    }
   }
   a.carrying=0;a.omega=a.omega*.84f;
   // A slide trades kinetic energy for displaced earth and abrasion.
   float drag=(excavated?11.8f:6.7f)+horizontal*.11f+down*.31f;
   float factor=mx(0,1-drag*dt/mx(.01f,horizontal));
   a.v.x*=factor;a.v.z*=factor;
   a.skidDistance+=horizontal*dt;
   if(horizontal>1.2f&&a.age%6==0){
    Audio::cue(Audio::Scrape,current,clamp(horizontal*.024f,.09f,1));
    puff({current,.42f,excavated?0x805736u:0x988478u,excavated?1u:4u});
   }
   if(horizontal<.3f){a.skid=0;a.v={};}
   clearance=s.radius*.92f;
  }else if(!a.grounded){
   sufferLanding(a,down);wingsLand(a,down);
   if(down>2)puff({{next.x,floor,next.z},.24f,0x7f7f80,7});
   notice("Touchdown    /    Space to brake");
  }
  a.grounded=1;
  // A wreck that slides into a bank or a quay grinds its way up, and pays for
  // it in speed. It is never set down on top of it all at once.
  const float step=floor+clearance-mx(before.y,next.y),most=.06f+.15f*horizontal*dt;
  if(mapMode&&a.crashed&&step>most){
   next.y=mx(before.y,next.y)+most;const float keep=1/(1+dt*mn(9.f,2.4f*step));a.v.x*=keep;a.v.z*=keep;
   if(a.age%3==0&&horizontal>6)puff({{next.x,floor,next.z},clamp(.3f+horizontal*.006f,.3f,1.f),0x8f8677,PuffVisualOnly|1048576u|3u,V{a.v.x*.25f,2.5f,a.v.z*.25f}});
  }else next.y=floor+clearance;
  a.v.y=0;
 }else a.grounded=0;
 }
 a.p=next;
 // Bounds follow the selected world, including the runway at z=8264.
 // A Studio map has its own middle, with room to turn round all about it.
 if(mapMode){
  V c=streetOrigin+World::middle,d={a.p.x-c.x,0,a.p.z-c.z};const float limit=World::reach+4200;
  if(len(d)>limit||a.p.y>1250){
   if(len(d)>limit){d=norm(d)*(limit-5);a.p.x=c.x+d.x;a.p.z=c.z+d.z;a.yaw=atan2f(-d.x,d.z);}
   a.p.y=mn(a.p.y,1245);a.pitch=mn(0,a.pitch);a.v=forward(a.yaw,a.pitch)*len(a.v);if(a.pilot)notice("Edge of the map    /    Turning back");
  }
 }
 const float centreZ=merseyMode?merseyOrigin.z:0,limitZ=merseyMode?4880.f:5900.f;
 if(!mapMode&&(a.p.x< -5910||a.p.x>(5910)||ab(a.p.z-centreZ)>limitZ+10||a.p.y>1250)){
  a.p.x=clamp(a.p.x,-5900,5900.f);a.p.z=clamp(a.p.z,centreZ-limitZ,centreZ+limitZ);a.p.y=mn(a.p.y,1245);
  a.yaw=atan2f(-a.p.x,a.p.z-centreZ);a.pitch=mn(0,a.pitch);a.v=forward(a.yaw,a.pitch)*len(a.v);
  if(a.pilot)notice("Edge of the map    /    Turning back");
 }
 if(a.pilot&&a.crashed&&!a.cockpit){
  a.viewYaw=heading-a.yaw;a.viewPitch=elevation-(a.pitch*.68f-.24f);
 }
 if(a.pilot){auto& who=a.pilot==2?guest:user;who.eye=a.p;who.yaw=a.yaw;who.pitch=a.pitch;who.grounded=a.grounded;}
 seatTick(dt);
}
struct DamageView06 {V p;float size;int face,age,tick,hits,model;};
static DamageView06 feed06[2];
static void reportDamage06(State& a,V local,float size,int face){
 if((&a==&plane||&a==&second)&&a.pilot&&a.walkers[2-a.pilot].inside)
  feed06[&a==&second]={local,size,face,a.age,simTick+1,a.impacts,a.model};
}
#include "cabin.inc"
#include "airline05.inc"
#include "air_contact05.inc"
#include "fleet05.inc"
#include "wind06.inc"
#include "livePanel06.inc"
}
#include "street_mobility.inc"



