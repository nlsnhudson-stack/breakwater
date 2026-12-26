// All persistent references are row offsets. Arrays can grow on the owner thread
// between barriers; jobs only access the immutable index and their own rows.
namespace Phys {
#ifndef LONDON_PLUS
static constexpr bool streetMode=false;
#endif
int moving,sleeping,towers,pieces,contacts;
template<class T> struct Pool {
 T* v;int n,cap;
 void need(int size){
  if(size<=cap)return;
  int c=cap?cap:512;while(c<size)c*=2;
  T* p=(T*)alloc(sizeof(T)*c);
  for(int i=0;i<n;i++)p[i]=v[i];
  if(v)dealloc(v);v=p;cap=c;
 }
 int add(T x){need(n+1);v[n]=x;return n++;}
 T& operator[](int i){return v[i];}
};
static U mix(U a){
 a^=a>>16;a*=0x7feb352du;a^=a>>15;a*=0x846ca68bu;return a^(a>>16);
}
static float noise(U i){return (mix(i)>>8)*(1.f/16777216.f);}
static V least(V a,V b){return {mn(a.x,b.x),mn(a.y,b.y),mn(a.z,b.z)};}
static V most(V a,V b){return {mx(a.x,b.x),mx(a.y,b.y),mx(a.z,b.z)};}
static V mag(V a){return {ab(a.x),ab(a.y),ab(a.z)};}
static float axis(V a,int j){return j==0?a.x:j==1?a.y:a.z;}
static bool together(V d,V h){return ab(d.x)<=h.x&&ab(d.y)<=h.y&&ab(d.z)<=h.z;}
static float dist2(V p,V center,V half){
 V d=most({},mag(p-center)-half);return dot(d,d);
}
struct Basis {
 V x,y,z;
 V turn(V p)const{return x*p.x+y*p.y+z*p.z;}
 V back(V p)const{return {dot(p,x),dot(p,y),dot(p,z)};}
 V extent(V h)const{return mag(x)*h.x+mag(y)*h.y+mag(z)*h.z;}
 V col(int j)const{return j==0?x:j==1?y:z;}
};
// Lengths of one bridge slip past each other, and past what they were joined
// to, as they start to fall. Otherwise they would hold each other up.
static constexpr int slipping=1<<20;
static constexpr Basis flat{{1,0,0},{0,1,0},{0,0,1}};
static Basis rotation(float yaw,float angle,float pitch=0){
 float c=cosf(yaw),s=sinf(yaw),u=cosf(angle),v=sinf(angle);
 Basis m{{u*c,v,-u*s},{-v*c,u,v*s},{s,0,c}};
 if(pitch==0)return m;
 float a=cosf(pitch),b=sinf(pitch);
 return {m.x,m.y*a+m.z*b,m.z*a-m.y*b};
}
struct Part {V at,h;int src,next;U paint;};
struct Rigid {
 V center,half,p,v,prev,ext,restPoint;
 Basis r;
 float yaw,tilt,spin,roll,mass,age,freeAt,oldYaw,oldTilt;
 int first,base,owner,story,material,rest,anchor,group,quiet,friction;
 bool core,pinned,asleep,vehicle;
 int lane;float delay;bool chip;float pitch,oldPitch,spinPitch;
 int sweptAt,hoodUntil,falls;
};
// The last great fall and the last great landing, for the air they push ahead.
static float rushing,slammed;static V rushAt,slamAt;
struct Release {V pivot;float pitch,yaw;V lean;bool eccentric;};
struct Answer {
 V offset,velocity,normal,impact;
 float force;
 int support,struck,wake,count;
 bool floor,release;
};
static Pool<Part> parts;
static Pool<Rigid> bodies;
static Pool<Release> fronts;
static Pool<Answer> answers;
// Owner thread only. Accumulate across simulation ticks until the audio
// snapshot is published. No body pointers or solver state escape the tick.
struct LandingSound {
 V at;float energy,peak;int material,count;
 float secondPeak;int secondMaterial;
 // One mapping for aggregation and playback. Codes 0/2, 1/8 and
 // 6/7 each share a sample family in the destruction mixer.
 static int family(int material){
  constexpr int families[]={0,1,0,2,3,4,5,5,1};
  return U(material)<9?families[material]:0;
 }
};
static LandingSound landings[16];
static bool trackLandings;
static B lost[OWNER_MAX],touched[OWNER_MAX],opened[OWNER_MAX];
static int pending[OWNER_MAX],npending;
static float delta;
static int frame;
static void invalidate();static void forget();
static void resetCuts();
static void recordLoss(int row,V hit,float removedVolume,V dir);
static void resetStructure();
static void clearSpare();
namespace Mound {static void reset();static void crater(V,float);}
void stepStructure();
int queuedStructure();
void structureShock(int owner,int story,float energy);
void roofLoad(int group,V p,float weight,float incoming);
static float *anchored;
static int carvings;
static V world(const Rigid& b,const Part& a){return b.p+b.r.turn(a.at-b.center);}
// One conservative, compact query bound per consecutive run of rigid bodies.
struct Span { V p,h; };
static Pool<Span> spans;
static constexpr int spanSize=32;
int activeOwners;
static U ownerStamp[OWNER_MAX],stamp;
#include "sleep06.inc"
void reset(){
 RoomPower::reset();clearSpare();Mound::reset();
 forget();resetCuts();resetStructure();
 __builtin_memset(landings,0,sizeof landings);
 bodies.n=parts.n=fronts.n=answers.n=npending=frame=0;
 for(int i=0;i<OWNER_MAX;i++)lost[i]=touched[i]=opened[i]=0;
 carvings=contacts=towers=0;updateCounts();
}
void init(){
 anchored=(float*)alloc(nbox*sizeof(float));reset();
 // Reserve stable indices for the first large release without copying
 // tens of thousands of just-created bodies during the impact frame.
 bodies.need(32768);parts.need(131072);live06.need(32768);
 links06.need(32768);changes06.need(32768);
}
static int body(int row,bool fixed){
 const auto& src=boxes[row];
 Rigid b{};b.first=-1;b.base=row;b.owner=src.group/100;b.story=src.group%100;
 b.r=flat;b.anchor=-1;b.pinned=fixed;b.asleep=fixed;
 b.center={1e7f,1e7f,1e7f};b.half=-b.center;
 return bodies.add(b);
}
static void attach(int id,V p,V h,int row){
 auto& b=bodies[id];
 b.first=parts.add({p,h,row,b.first});
 b.center=least(b.center,p-h);b.half=most(b.half,p+h);
 int mat=boxes[row].flags&255;
 float mass=8.f*h.x*h.y*h.z*Materials::get(mat).density;
 if(mass>b.mass)b.material=mat;
 b.mass+=mass;
}
static void seal(int id){
 Rigid& b=bodies[id];
 V h=(b.half-b.center)*.5f;
 b.p=b.prev=b.center=b.center+h;b.ext=b.half=h;
 b.mass=mx(.035f,b.mass);
}
static void impulse(int id,V point,V dir,float radius){
 changed06(id);
 Rigid& b=bodies[id];
 U key=id*2719u+frame*223u+b.base*11u;
 V outward=norm(b.p-point+V{noise(key)-.5f,.26f,noise(key+2)-.5f});
 float scale=(2.2f+.57f*radius+noise(key+3)*3.f)/(1.f+.1f*__builtin_sqrtf(b.mass));
 b.v+=(norm(dir)*.62f+outward*.88f+V{0,.61f,0})*scale;
 b.spin+=(noise(key+1)-.5f)*5.8f;
 b.roll+=(noise(key+4)-.5f)*6.4f;
 b.pinned=b.asleep=b.core=false;b.rest=b.quiet=b.friction=0;b.anchor=-1;
}
// A building or object with something knocked out of it.
static bool broken(int owner){return owner>0&&owner<OWNER_MAX&&opened[owner];}
static void damage(int owner){
 if(owner>0&&owner<OWNER_MAX)opened[owner]=1;
 if(owner>0&&owner<OWNER_MAX&&!touched[owner]){pending[npending++]=owner;touched[owner]=1;}
}
namespace StreetBreak {
// Travel can change the camera destination during a fall. Keep processing
// already activated street rows until world reset, never London owners.
static bool active;
static bool source(int row){
 #ifdef LONDON_PLUS
 #ifdef LONDON_BOROUGHS
 if(londonLots&&row>=londonLots&&row<streetFirst)return true;
 #endif
 return streetFirst>0&&row>=streetFirst&&row<skiptonFirst;
 #else
 return false;
 #endif
}
static bool building(int owner){return (streetMode||active)&&((owner>=63000&&owner<63100)||(owner>=70000&&owner<95000));}
static bool fixture(int owner){return (streetMode||active)&&((owner>63100&&owner<70000)||(owner>95000&&owner<(mapMode?OWNER_MAX:170000)));}
static int takeDown(int owner);
static void markFixture(int owner);
static void reset();
static int pendingCount();
static void wound(int row,V hit,float amount);
static void step();
}
#include "carve.inc"
#include "heap.inc"
#include "supports.inc"
// Direct bearing failure on landing uses the same local material cut as a
// player edit. Clamp the broadphase point onto the struck member first.
static bool breakRow(int row,V point,V dir,float radius,int fixed=-1){
 if((fixed<0&&removed[row])||Patch::immune(row))return false;
 V p=boxes[row].p,h=boxes[row].s*.5f;
 if(fixed>=0){
  // A previous landing in this tick can already have freed this strip.
  auto& support=bodies[fixed];if(!support.pinned||support.base!=row)return false;
  p=support.p;h=support.half;
  if(dist2(point,p,h)>radius*radius)return false;
 }
 point=least(most(point,p-h),p+h);
 auto a=Patch::event(point,dir,radius,.57f,0);
 Patch::jobs.n=0;
 if(fixed<0)Patch::gather(row,a);
 else Patch::gatherRigid(fixed,a,true);
 if(!Patch::jobs.n)return false;
 Patch::plan();
 auto& w=Patch::jobs[0];
 if(!Patch::commit(w,Patch::leaves.v,w.n,a))return false;
 Header::schedule(w,a);
 if(materialOf(row)==3){cutWall(row);freeMasonry(point,dir);}
 return true;
}
#include "structure04.inc"
int impact(V point,float radius,V velocity,float energy,int mode){
 lastDamage={};if(radius<=0)return 0;
 bool ram=mode==5;if(ram)mode=0;
 // A wing's edge. The sweep runs along the span, and the mode says which way it flies.
 V flying{};if(mode>=8){const float t=(mode-8)*.09817477f;flying=V{sinf(t),0,-cosf(t)}*70.f;mode=4;}
 auto a=Patch::event(point,velocity,radius,energy,mode);a.flying=flying;
 int changes=0,previous=bodies.n;
 float margin=radius*1.34f;V reach{margin,margin,margin};
 if(mode==4)reach+=mag(velocity)*(1.f/120);
 Patch::jobs.n=0;
 for(int i=0;i<previous;){
  if(!(i%spanSize)&&i/spanSize<spans.n&&spans.n*spanSize>=previous){
   auto& bound=spans[i/spanSize];
   if(!together(bound.p-point,bound.h+reach)){i+=spanSize;continue;}
  }
  changes+=Patch::gatherRigid(i++,a);
 }
 if(mapMode&&mode==2){const float g=radius*blastGlass;reach=most(reach,{g,g,g});}
 query(point,reach,[&](int row){
  const auto& s=boxes[row];
  if(ram&&s.s.y<.61f&&s.p.y+.5f*s.s.y<point.y-.25f)return;
  Patch::gather(row,a);
 });
 Patch::plan();
 for(int j=0;j<Patch::jobs.n;j++){
  auto& w=Patch::jobs[j];
  if(!Patch::commit(w,&Patch::leaves[w.first],w.n,a))continue;
  ++changes;
  if(w.detached)continue;
  cutWall(w.row);Header::schedule(w,a);
  #ifdef STREET_KIT
  Streets::mark(w.row);
  #endif
 }
 #ifdef STREET_KIT
 changes+=Streets::release(bodies,noPins06,[&](int row,int index){
  if(index<0){
   edited(row);dropSupport06(-2-row);removed[row]=1;anchored[row]=0;
   const Box& b=boxes[row];index=body(row,false);
   attach(index,b.p,b.s*.5f,row);seal(index);
  }else anchored[row]=mx(0.f,anchored[row]-8.f*volume(bodies[index].half));
  recordLoss(row,point,8.f*volume(bodies[index].half),velocity);
  impulse(index,point,velocity,radius);
 });
 #endif
 changes+=freeMasonry(point,velocity);
 if(a.punch)Patch::breakthrough(a,previous);
 if(ram&&changes){
  V d=norm(velocity),side={-d.z,0,d.x};float speed=len(velocity);
  // The bumper fans fresh material away from its centreline. Old debris
  // still has to be pushed by the tyres and chassis, with its full mass.
  for(int i=previous;i<bodies.n;i++){
   auto& b=bodies[i];if(b.pinned||!b.chip||b.vehicle)continue;
   float s=dot(b.p-point,side)<0?-1.f:1.f;
   b.v=d*(speed*(.62f+.34f*noise(i+22)))+side*(s*speed*(.22f+.24f*noise(i+4)))+
    V{0,1.f+noise(i+53)*mn(7,speed*.24f),0};
  }
 }
 if(mapMode&&mode!=4&&!ram)Mound::crater(point,radius);
 if(changes){assess();updateCounts();}
 return changes;
}
int hit(V point,float radius,V direction){return impact(point,radius,direction,.5f,0);}
#include "street_bearings.inc"
static void clearSpare(){StreetBreak::spare.n=StreetBreak::spareSeen=0;StreetBreak::brokenAt=StreetBreak::dustedAt=-1;for(auto& b:StreetBreak::bruises)b={};}
#include "hanging.inc"
#include "physics_contact.inc"
}
