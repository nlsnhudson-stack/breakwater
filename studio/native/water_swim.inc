// In Live, after the two fleets. Swimming remains on-foot in saves. Rebuild
// transient stroke and spray state from the eye after a load or teleport.
namespace Swim {
namespace M=Marine;
struct Swimmer {
 V eye,velocity,entry;
 float phase,pace,age,impact;
 bool wet;
 int hull;
 V anchor;
 bool submerged;
 bool jumping,riding;
 float launch,kick,stance;
 bool climbing;V ledge;
};
static Swimmer bath[2];
static void reset(){bath[0]=bath[1]={};}
static bool current(int seat,const User& u){
 const auto& s=bath[seat];
 return u.mode==1&&!u.grounded&&s.wet&&len(u.eye-s.eye)<.012f;
}
static float datum(){return M::Helm::waterline();}
static float depthForView(int seat,V eye){
 auto& s=bath[seat];
 if(!afloat()||!s.wet||len(eye-s.eye)>=5.f)return 0;
 float surface=datum();
 if(s.hull&&U(s.hull-1)<U(M::total())){
  auto& b=M::fleet.boats[s.hull-1];
  V p=M::Hull::local(b.damage,M::relative(b,eye-b.m.p));
  if(len(M::at(b,p)-eye)<.025f)surface=M::waterAt(s.hull-1,p);
 }
 return clamp(surface-eye.y,0,40);
}
static float swell(V p,float t){
 return .093f*sinf(.56f*p.x+.24f*p.z+t*1.99f)+.063f*sinf(-.22f*p.x+.59f*p.z+t*2.61f);
}
// Same footprint as a walker. Use the cut Thames banks and living quay
// geometry, never a sea plane under the whole city or under other maps.
static bool region(V p){
 if(!M::enabled())return false;
 if(merseyMode){
  V q=p-merseyOrigin;
  if(!(ab(q.x)<M::Helm::seaWide&&q.z>M::Helm::seaNear&&q.z<M::Helm::seaFar))return false;
 }else if(!M::Helm::thames(p))return false;
 return true;
}
static bool water(V p){
 return region(p)&&!overlap({p.x,datum()-.25f,p.z},{soleWidth,.87f,soleWidth});
}
static bool drop(V p){
 if(!water(p)||p.y<datum()-.2f)return false;
 float floor=level(p+V{0,3,0},mx(4,p.y-datum()+4));
 if(floor>=datum()-1.12f)return false;
 // F above open water puts the feet just above the surface. No search
 // sideways for a dry tile, or teleport through an overhead deck.
 user.eye={p.x,datum()+1.85f,p.z};user.mode=1;user.grounded=false;user.v=user.vy=0;
 return true;
}
static void enter(int seat,V velocity,float speed){
 auto& s=bath[seat];
 V p=user.eye;p.y=datum();
 s={};s.wet=true;s.entry=p;s.impact=clamp(speed*.077f,.18f,1);
 s.velocity=velocity*(mn(1,3.3f/mx(.01f,len(velocity))));
 // Let the first part of the fall carry through the surface.
 user.v=0;user.vy=-clamp(speed*.55f,0.f,7.5f);user.grounded=false;
 fallMotion06[seat]={};walkEase06[seat]=0;s.eye=lastFallEye06[seat]=user.eye;
 if(speed>1)notice(seat?"Swim    /    U   Rise or jump":"Swim    /    Shift   Fast     Space   Rise or jump");
}
// The same separation and wash for scheduled traffic and piloted ships.
// An oriented waterline envelope keeps the player outside passing hulls.
// Flooded sections no longer tow swimmers after the hull breaks apart.
static V contact(V& p,V& velocity,bool* occupied=nullptr){
 V wash={};
 for(int j=0;j<M::total();j++){
  const auto& b=M::fleet.boats[j];
  V d=p-b.m.p;
  if(ab(d.x)>170||ab(d.z)>170||M::Hull::sunk(b.damage)||M::Hull::parted(b.damage))continue;
  int t=M::type(j);
  float l=M::Kit::length[t],w=M::Kit::beam[t];
  V f=b.m.dir,r=M::Helm::right(f);
  float x=dot(d,f),z=dot(d,r),speed=ab(b.m.speed);
  float weight=clamp(1-M::Hull::flood(b.damage,t),0,1);
  if(weight<.08f)continue;
  float dx=l+.34f-ab(x),dz=w+.34f-ab(z);
  if(dx>0&&dz>0){
   if(occupied){*occupied=true;return {};}
   V n=dx<dz?(x<0?-f:f):(z<0?-r:r);
   // A fast crossing or a free-camera drop can start inside the
   // envelope. Sweep the correction so it cannot skip a thin piling.
   float depth=mn(dx,dz)+.003f;
   int steps=1+int(depth/.24f);
   for(int i=0;i<steps;i++){
    V q=p+n*(depth/steps);
    if(!water(q))break;
    p=q;
   }
   velocity+=n*mx(0,-dot(velocity,n));
  }
  float sign=b.m.speed<0?-1.f:1.f,trail=-sign*x-l;
  float reach=6+speed*2+w;
  if(trail<0||trail>=reach||speed<.65f)continue;
  float plume=clamp(1-ab(z)/(.74f*w+.27f*trail+.6f),0,1);
  float push=weight*plume*(1-trail/reach)*mn(1.2f,speed*.12f);
  wash+=(-f*sign+r*(clamp(z/w,-1,1)*.45f))*push;
 }
 return wash/mx(1,len(wash));
}
constexpr float sprintSwim=1.4f;
constexpr float swimGain=1.25f;
// Jump is an input edge. Held ascent or surfacing from below cannot
// relaunch the swimmer. Keep the swimmer attached to their existing
// contact solver for the entire arc, including over a moving deck.
static void launch(Swimmer& s,float surface){
 float head=user.eye.y-surface;
 if(s.jumping||s.stance>0)return;
 if(head<0){s.kick=mx(s.kick,3.8f);return;}
 if(head>1.52f)return;
 s.jumping=true;s.launch=jumpSpeed06;s.velocity.y=0;user.vy=0;
}
static float airborne(Swimmer& s,float dt){
 float dy=dt*(s.launch-.5f*gravity06*dt);
 s.launch-=gravity06*dt;return dy;
}
static void splash(Swimmer& s,float waterEye){
 if(s.launch>=0||user.eye.y>waterEye)return;
 s.jumping=false;s.launch=0;s.impact=mx(.42f,s.impact);
 s.entry=user.eye;s.age=0;s.velocity.y=0;user.vy=0;
}
#include "water_escape.inc"
static bool move(int seat,float dt,V wish,bool fast,bool jump){
 auto& s=bath[seat];
 if(!current(seat,user)){
  s={};
  if(user.grounded||!region(user.eye)||user.eye.y>datum()+1.53f||
     (!water(user.eye)&&user.eye.y>=datum()-.1f&&level(user.eye,3)>datum()-.83f))return false;
  if(user.eye.y<datum()-.1f){
   s.eye=user.eye;s.wet=s.submerged=true;s.entry={user.eye.x,datum(),user.eye.z};
  }else enter(seat,{},0);
 }
 M::sync(simTick);
 float input=mn(1,len(wish));
 s.age+=dt;
 s.pace+=(input-s.pace)*(1-expf(-5*dt));
 s.phase+=(2.15f+s.pace*(fast?4.2f:2.65f))*dt;
 if(s.phase>M::Helm::tau)s.phase-=M::Helm::tau;
 float kick=1+.095f*sinf(s.phase*2);
 if(scale(seat,s,wish,dt))return true;
 return stroke(seat,dt,wish,fast,jump,kick);
}
static bool overboard(int j){
 if(!M::enabled()||U(j)>=U(M::total()))return false;
 M::sync(simTick);
 auto& b=M::fleet.boats[j];
 V r=M::Helm::right(b.m.dir);
 for(int k=0;k<2;k++){
  V q=b.m.p+r*((k?-1.f:1.f)*(M::Kit::beam[M::type(j)]+.97f));
  q.y=datum()+2.14f;
  if(!water(q)||overlap(q-V{0,.66f,0},{soleWidth,.95f,soleWidth}))continue;
  V v={};bool occupied=false;
  contact(q,v,&occupied);
  if(occupied)continue;
  M::release();user.eye=q;user.mode=1;user.v=user.vy=0;user.grounded=false;
  bath[0]={};lastFallEye06[0]=q;fallMotion06[0]=M::velocity(b)*.47f;
  return true;
 }
 notice("No clear water alongside");return false;
}
// Prepare the closest six surface wakes once per view. The opaque water
// pass only needs three vec3s per hull and no extra scene textures.
struct Wake {V hull,axis,water;float distance;};
static int wakes(V eye,Wake (&out)[6]){
 if(!M::enabled()||!Actors::Passage::boats)return 0;
 int count=0;
 for(int j=0;j<M::total();j++){
  const auto& b=M::fleet.boats[j];const auto& m=b.m;
  if(M::Hull::sunk(b.damage)||M::Hull::parted(b.damage)||ab(m.speed)<.58f)continue;
  V d=eye-m.p;
  if(dot(d,d)>780*780)continue;
  int t=M::type(j);
  float l=M::Kit::length[t],w=M::Kit::beam[t],sign=m.speed<0?-1.f:1.f;
  float drive=clamp((ab(m.speed)-.58f)/(4.8f+.17f*w),0,1)*(1-M::Hull::flood(b.damage,t));
  if(drive<.01f)continue;
  float reach=l+6+w*1.8f+mn(94,ab(m.speed)*4.2f);
  float score=len(d)-l;
  int i=count;
  while(i&&out[i-1].distance>score){if(i<6)out[i]=out[i-1];--i;}
  if(i==6)continue;
  out[i]={{m.p.x,m.p.z,l},{sign*m.dir.x,sign*m.dir.z,w},
          {drive,clamp(m.yaw*.69f+sign*m.sway*.023f,-.26f,.26f),reach},score};
  if(count<6)++count;
 }
 return count;
}
static void waterUniforms(V eye){
 using Render::GPU::Uniform1ui;
 using Render::GPU::Uniform3f;
 Wake list[6];
 int count=wakes(eye,list);
 Uniform1ui(49,count);
 for(int j=0;j<count;j++){
  const Wake& a=list[j];
  Uniform3f(50+3*j,a.hull.x,a.hull.y,a.hull.z);
  Uniform3f(51+3*j,a.axis.x,a.axis.y,a.axis.z);
  Uniform3f(52+3*j,a.water.x,a.water.y,a.water.z);
 }
 int n=0;
 for(int i=0;i<=int(split);i++){
  const auto& s=bath[i];
  if(!current(i,i?guest:user)||len(s.eye-eye)>102)continue;
  V f=norm(s.velocity);
  Uniform3f(69+3*n,s.eye.x,s.eye.z,s.impact);
  Uniform3f(70+3*n,s.entry.x,s.entry.z,s.age);
  Uniform3f(71+3*n,f.x,f.z,s.pace);
  ++n;
 }
 Uniform1ui(68,n);
}
}
