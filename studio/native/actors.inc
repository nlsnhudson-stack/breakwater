// Every vehicle on the street or the map: its place, its damage and its fire.
// Cars06: detached-panel release lives in Live (detached06.inc, included
// later via game.inc); forward-declared so a traffic car that burns and
// explodes inside Actors::update can shed its panels as physical debris
// through the same recorded edit path as an impact.
namespace Live { static void release06(V ground,V f,float speed,U mesh,U mask,U rgb); }
namespace Live::Marine {static void draw();}
namespace Live::Arsenal {static void fireball(V,V,float);}
namespace Live::WorldTraffic {static void lamps();static void drawRest();static void meet(V,V,float);static bool vacant(int);static bool onRails(int);}
namespace Live::Rail {bool lost(int);Phys::Basis lying(int);bool struckBy(int,V,float);}
namespace Actors {
struct Seed { U route,kind,rgb,seed;float start; };
// Centimetre-scale panel damage uses car-local coordinates, so a replay
// can apply an edit to a moving vehicle without another world-space ray.
struct Dent { V centre; float radius; };
struct Damage {
 Dent dent[5];
 int count;
 float drop;
 bool disabled,check;float wear;U missing;
 // Cars06 rework state, persisted with the rest of the record (traffic
 // snapshot + player DriveState): progressive crumple per end/side
 // (front, rear, left, right), fuel-leak severity, engine-fire intensity
 // and the terminal exploded/burned-out flag. Zero on a pristine car.
 float crumple[4];
 float fuel,fire;
 bool exploded;
 void add(V q,float r){
  dent[count%5]={q,r};++count;
  check=true;
  if(r>1.f||count>=3)disabled=true;
 }
};
Damage *dents;
struct State {
 float speed,cruise,dwell;
 U light,bay;
 bool committed;
 V p,dir;
 float t,stamp,check,hold,panic,stride;
 int sign;
 bool brake,moving,hidden,parked;
};
struct Incident { V p;float until,r; };
Seed* seeds;
State* states;
// Number nought is nobody, so a vehicle always has a number of its own.
constexpr int nRoad=1,parkCount=Cars06::merseySlots,nCars=nRoad+parkCount;
int vehicles,people;
static State dormantCar(){State a={};a.sign=1;a.hidden=a.parked=true;return a;}
int *neighbours,nNear;
Incident danger[24];
int incidentCursor;
float clockTime;
V observer;
constexpr U lamp=32768u|7u;
inline float sq(V q){return dot(q,q);}
inline float wrap(float t,float length){
 if(t<0||t>=length)t-=float(fl(t/length))*length;
 return t;
}
#include "waterways.inc"
inline bool kitDimensions(U k){return Cars06::mersey(k)||(k<12);}
inline float halfLength(U k){return kitDimensions(k)?Coach::Street::plan(k).l:Cars06::ship(k)?Passage::length[k-12]:k==4?.25f:k==1?5.24f:k==5||k==6?24.1f:k==3?2.55f:2.37f;}
inline float halfWidth(U k){return kitDimensions(k)?Coach::Street::plan(k).w:Cars06::ship(k)?Passage::beam[k-12]:k==4?.23f:k==1?1.22f:k==5||k==6?1.51f:.97f;}
static int streetCars=8;

static bool streetInstalled;
static int firstCar(){return nRoad;}
static int endCars(){return nRoad+streetCars;}
static int drivenStreetCar(){
 if(mapMode){int i=nRoad+Live::motorChoice-9;return i>=nRoad&&i<nRoad+streetCars&&states[i].hidden&&!Live::WorldTraffic::vacant(i-nRoad)?i:-1;}
 for(int i=nRoad;i<nRoad+streetCars;i++)if(states[i].hidden)return i;
 return -1;
}
void reset(){
 if(streetInstalled&&states)for(int j=0;j<streetCars;j++)seeds[nRoad+j]={0,0,0x38609a,U(j)*2654435761u,0};
 streetInstalled=false;
 streetCars=mapMode?Cars06::merseySlots:8;
 vehicles=people=nNear=incidentCursor=0;clockTime=0;
 memset(danger,0,sizeof(danger));
 if(!states)return;
 memset(dents,0,sizeof(Damage)*nCars);
 for(int i=0;i<nCars;i++)states[i]=dormantCar();
}
void init(){
 seeds=make<Seed>(nCars);states=make<State>(nCars);dents=make<Damage>(nCars);neighbours=make<int>(nCars);
 for(int j=0;j<parkCount;j++)seeds[nRoad+j]={0,0,0x38609a,U(j)*2654435761u,0};
 Passage::init();reset();
 logline("ACTORS vehicles=%d",parkCount);
}
bool blocks(V delta,V forward,float x,float z){
 return ab(dot(delta,forward))<x&&ab(delta.z*forward.x-delta.x*forward.z)<z;
}
// The parked position stays on the road. Solve the same four supports
// as the suspension at rest, so dropping a corner cannot lower the next
// boarding point a second time.
struct ParkRide06 {
 float drop,pitch,lean,offset[4];
 float lift()const{return drop<0?drop+.012f:0;}
};
static ParkRide06 parkRide06(U kind,U missing){
 ParkRide06 a{};
 if(!(missing&0xf00000u)||Cars06::ship(kind))return a;
 missing=Cars06::wheelMask(kind,missing);
 auto& t=Coach::Street::plan(kind);
 float travel=clamp(t.radius*.65f,.202f,.285f);
 float corner=mn(.302f,travel*1.19f),h[4]={};
 for(int i=0;i<4;i++)if(missing&(1u<<(20+i)))h[i]=-corner;
 a.drop=(h[0]+h[1]+h[2]+h[3])*.25f;
 a.pitch=(h[0]+h[1]-h[2]-h[3])*.5f/(t.front+t.rear);
 a.lean=clamp((h[1]+h[3]-h[0]-h[2])*.25f/t.track,-.145f,.145f);
 for(int i=0;i<4;i++){
  float arm=i<2?t.front:-t.rear,side=i&1?t.track:-t.track;
  a.offset[i]=clamp(-a.drop-arm*a.pitch-side*a.lean,-travel,travel);
 }
 return a;
}
inline V localHit(int i,V p){
 if(U(i)>=U(nCars))return {};
 if(mapMode&&Live::Rail::lost(i))return Live::Rail::lying(i).back(p-states[i].p);
 auto& a=states[i];V d=p-a.p;
 V q={dot(d,a.dir),d.y,d.z*a.dir.x-d.x*a.dir.z};
 if(a.parked){
  auto ride=parkRide06(seeds[i].kind,dents[i].missing);
  q.y-=ride.lift()+q.x*ride.pitch+q.z*ride.lean;
 }
 return q;
}
inline float shellHeight(U k){
 if(kitDimensions(k))return Coach::Street::plan(k).roof;
 if(k>=12)return Passage::height[k-12];
 return k==1?4.26f:k==3?2.84f:k==8?1.95f:k==10||k==2||k==9?1.83f:k==7?1.36f:k==11?1.48f:1.56f;
}
int trafficRay(V origin,V dir,float& limit,V& normal){
 // Only invoked for an edit. Reject by distance and distance to the ray
 // before testing separate cabin and body bounds in the moving frame.
 int found=-1;float best=mn(170,limit);V N={};
 if(mapMode)Live::WorldTraffic::meet(origin,dir,best);
 for(int i=firstCar();i<endCars();i++){
  // Ship panels are picked by Marine::trace, including any live cuts.
  const auto&a=states[i];V rel=a.p-origin;
  if(a.hidden||sq(rel)>(best+25)*(best+25))continue;
  U k=seeds[i].kind;
  float height=shellHeight(k),length=halfLength(k),w=halfWidth(k);
  rel.y+=height*.5f;
  float d=dot(rel,dir);
  if(d< -length||d>best+length+3||sq(rel)-d*d>length*length+w*w+height*height*.25f+3)continue;
  V f=a.dir,r={-f.z,0,f.x};
  V p=localHit(i,origin),v={dot(dir,f),dir.y,dot(dir,r)},n;
  auto ride=a.parked?parkRide06(k,dents[i].missing):ParkRide06{};
  if(ride.drop)v.y-=v.x*ride.pitch+v.z*ride.lean;
  const bool over=mapMode&&Live::Rail::lost(i);Phys::Basis lie{};if(over){lie=Live::Rail::lying(i);v=lie.back(dir);}
  bool hit=Coach::Street::ray(Coach::type06(k),dents[i].missing,p,v,best,n);
  if(hit){
   if(ride.drop)n=norm({n.x-ride.pitch*n.y,n.y,n.z-ride.lean*n.y});
   found=i;N=over?lie.turn(n):f*n.x+r*n.z+V{0,n.y,0};
  }
 }
 if(found>=0){limit=best;normal=N;}
 return found;
}
#include "panel06.inc"
int trafficHit(int i,V q,float strength,bool collision=false,bool legacyCollision=false){
 if(U(i)>=U(nCars)||!(strength>0)||!(sq(q)<700))return 0;
 auto&a=states[i];auto&d=dents[i];
 bool halted=d.disabled;
 d.add(q,clamp(.33f+strength*.169f,.38f,2.32f));
 U kind=seeds[i].kind;
 if(!Cars06::ship(kind)){
  if(mapMode&&Live::Rail::struckBy(i,q,strength)){d.disabled=halted;const U off=tear06(d,kind,q,7.8f*strength,collision,legacyCollision);if(off)shed06.add({a.p,a.dir,mx(6.f,ab(a.speed)+strength*1.6f),kind,off,colour06(seeds[i])});return 1;}
  if(Cars06::mersey(kind))a.committed=false;
  d.disabled=halted;
  U mask;
   mask=tear06(d,kind,q,7.8f*strength,collision,legacyCollision);
  if(mask)shed06.add({a.p,a.dir, mx(6.f,a.speed+strength*1.6f),kind,mask,colour06(seeds[i])});
 }
 a.speed=0;a.hold=clockTime+2.1f;a.brake=true;a.moving=false;
 V world=a.p+a.dir*q.x+V{-a.dir.z*q.z,q.y,a.dir.x*q.z};
 puff({world,.52f,q.y>1?0x9ab6c1u:seeds[i].rgb,q.y>1?5u:4u});
 return 1;
}
// Somebody who has gone under lies where they were lost.
namespace Casualties {
constexpr U tag=0x4c430000u;
static bool down(const State& a){return (a.light&0xffff0000u)==tag;}
}
extern bool secondView;
extern V guest;
void react(V p,float radius){
 float r=clamp(radius+3.5f,4.f,36.f);
 auto& e=danger[(incidentCursor++)%24];
 e={p,clockTime+9.f,r};
 for(int i=firstCar();i<endCars();i++){
  auto& a=states[i];
  if(a.hidden)continue;
  V d=a.p-p;
  if(sq(d)>(r+14)*(r+14))continue;
  a.check=0;
  a.hold=clockTime+1.35f;
   {
    U k=seeds[i].kind;V q=localHit(i,p);
    float l=halfLength(k),w=halfWidth(k);
    V panel={clamp(q.x,-l,l),clamp(q.y,.32f,shellHeight(k)),clamp(q.z,-w,w)};
    float reach=clamp(radius-9,1,14);
    // The reaction radius alerts passers-by. A small cut into a loose
    // fragment must not also remove a whole panel from a nearby vehicle.
    // A building brought down on a map hits cars with what falls on them.
    if((radius>=10.f)&&!(mapMode&&radius>40.f)&&sq(q-panel)<reach*reach)trafficHit(i,panel,mn(8,reach));
    else if(sq(d)<900)dents[i].check=true;
   }
 }
}
bool obstructed(int i,V target,V forward,float half,float width){
 const U kind=seeds[i].kind;
 bool walk=kind==4;
 const float height=walk?1.45f:kind==1?3.6f:1.42f;
 // Probe the next footprint, above the kerb, at staggered intervals.
 V q=target+forward*(half+(walk?.34f:1.7f));
 q.y+=height*.5f+.28f;
 float depth=walk?.18f:.45f;
 V h={ab(forward.x)*depth+ab(forward.z)*width*.73f,height*.44f,
      ab(forward.z)*depth+ab(forward.x)*width*.73f};
 bool solid=false;
 query(q,h,[&](int row){
  const auto& b=boxes[row];
  if((b.flags&255)==8&&b.s.y<.45f)return;
  if(b.p.y+b.s.y*.5f>target.y+.36f)solid=true;
 });
 if(solid)return true;
 if((Phys::moving||Phys::sleeping)&&sq(target-observer)<95*95&&Phys::overlap(q,h))return true;
 if(i<nCars){
  for(int j=0;j<nNear;j++){
   int k=neighbours[j];
   if(i==k||states[k].hidden)continue;
   bool offRoute=false;
   if(k<nRoad&&!offRoute&&seeds[k].route==seeds[i].route)continue;
   V d=states[k].p-target;
   if(ab(d.y)>2.f||sq(d)>289.f||dot(d,forward)<.25f)continue;
   float angle=dot(states[k].dir,forward);
   // Displaced route slots are ordinary obstacles only at their current
   // pose. A stationary or sideways wreck cannot yield right of way.
   if(offRoute){
    float l=halfLength(seeds[k].kind),w=halfWidth(seeds[k].kind);
    float cross=ab(states[k].dir.x*forward.z-states[k].dir.z*forward.x);
    if(blocks(d,forward,half+ab(angle)*l+cross*w+2.4f,width+cross*l+ab(angle)*w))return true;
    continue;
   }
   if(angle<-.52f)continue;
   if(angle<.7f&&i<k)continue;
   if(blocks(d,forward,half+halfLength(seeds[k].kind)+2.4f,width*1.55f))return true;
  }
 }
 return false;
}
// Fixed cyclic seed order means the leader index is O(1) even at a
// lane seam. The safe displacement never lets a follower pass a leader.
bool secondView;V guest;
// Use the same fire anchors for traffic, parked cars and the player's car.
// A plume inherits the full chassis velocity at release. The shader bleeds
// off momentum over time so smoke trails behind a passing vehicle.
static void enginePlume(V ground,V f,V velocity,U kind,const Damage& damage,int tick){
 const auto& t=Coach::Street::plan(kind);
 bool bus=Cars06::bus(kind);
 float forward=halfLength(kind)*(bus?-.973f:.74f);
 float height=t.belt-.08f;
 float heat=damage.fire;
 V side={-f.z,0,f.x};
 V source=ground+V{0,height,0}+f*forward;
 // A torn bonnet exposes the engine block, then vents creep round the
 // sides of the bay as the temperature rises. Let a cold wreck smoke.
 if((damage.missing&(1u<<Coach::Street::Bonnet)))source.y-=.16f;
 float pulse=sinf(tick*.131f)+.62f*sinf(tick*.31f);
 float amount=clamp(.14f+.86f*heat+heat*.083f*pulse,.12f,1.f);
 source+=side*((.12f+.22f*heat)*pulse);
 if(bus)source-=f*.24f;
 U mat=damage.exploded&&heat<.112f?257u:4u;
 puff({source,amount,0xff841a,PuffVisualOnly|524288u|mat,velocity});
 // A cooler, slower secondary plume rolls off the opposite side of
 // the engine bay and leaves a sooty wake below the rising hot column.
 V soot=source+V{0,.14f,0}-side*(pulse*.375f);
 puff({soot,.24f+.52f*heat,0x2d2926,PuffVisualOnly|524288u|257u,velocity*.61f});
}
static void engineFlash(V ground){
 // Detached panels and impact events are still authored by the vehicle.
 // These parcels carry heat and soot only and cannot trigger another hit.
 for(int j=0;j<6;++j){
  float angle=j*2.399963f;
  V dir={cosf(angle),.45f+.19f*(j%4),sinf(angle)};
  puff({ground+V{0,.62f,0}+dir*.41f,1.f,0xff7622,PuffVisualOnly|524288u|3u,dir*7.8f});
 }
}
void update(float dt,V player){
 if(!states)return;
 observer=player;clockTime+=dt;nNear=0;
 for(int i=firstCar();i<endCars();i++)if(sq(states[i].p-player)<140.f*140.f||(secondView&&sq(states[i].p-guest)<140.f*140.f))neighbours[nNear++]=i;
 for(int i=firstCar();i<endCars();i++){
  if(states[i].hidden)continue;
  const Seed& seed=seeds[i];auto& a=states[i];
  float elapsed=clockTime-a.stamp;
  if(sq(a.p-player)>530.f*530.f&&(!secondView||sq(a.p-guest)>530.f*530.f)&&elapsed<.095f)continue;
  a.stamp=clockTime;
  const float half=halfLength(seed.kind);
  {
   auto& damage=dents[i];
   if(mapMode&&Live::WorldTraffic::onRails(i)){}else if(damage.check||damage.drop>0){
    V q=a.p+V{0,.22f,0};
    float ground=Terrain::floor(q,48,mx(floorY(q,48),Phys::floor(q,48,true)));
    if(ground<a.p.y-.065f){
     damage.disabled=true;damage.drop+=15.5f*elapsed;
     // Pushed into deep water it sinks slowly to the bed.
     const float deep=mapMode?World::depthAt(a.p):0,bed=deep>1?-4.f-deep:-5.f;
     if(deep>1&&a.p.y<-4.6f)damage.drop=mn(damage.drop,1.8f);
     a.p.y=mx(mx(bed,ground),a.p.y-damage.drop*elapsed);
     if(a.p.y<=bed){damage.drop=0;damage.check=false;}
    }else{
     if(ground>a.p.y-.065f)a.p.y=ground;
     damage.drop=0;damage.check=false;
    }
   }
   // Cars06: fuel leak / engine fire progression, including parked cars.
   // Terminal events shed panels as physical debris through the recorded
   // release path; a blast also damages and panics nearby traffic, which
   // can chain-ignite a leaking neighbour.
   if(damage.fire>0||damage.fuel>0){
    int event=stepCarFire06(damage,mn(elapsed,.25f));
    bool near=sq(a.p-player)<110.f*110.f||(secondView&&sq(a.p-guest)<110.f*110.f);
    int tickPhase=int(clockTime*60.f);
    if(near&&damage.fuel>.22f&&damage.fire<=0&&(tickPhase+i)%9==0)
     puff({a.p-a.dir*half*.82f+V{0,.14f,0},.13f,0x191b12,PuffVisualOnly|4u,
           a.dir*a.speed*.25f});
    if(near&&damage.fire>0&&(tickPhase+i)%3==0){
     V velocity=a.dir*a.speed;
     if(a.parked)velocity+=V{-a.dir.z,0,a.dir.x}*a.cruise;
     enginePlume(a.p,a.dir,velocity,seed.kind,damage,tickPhase+i);
    }
    if(event==Cars06::FireExploded||event==Cars06::FireBurnedOut){
     if(event==Cars06::FireExploded)Live::CarCuts::buckle(seed.kind,a.p,a.dir,1);
     U mask;
      mask=event==Cars06::FireExploded?explode06(damage,seed.kind)
                                        :burnOut06(damage,seed.kind);
     if(mask)shed06.add({a.p,a.dir,event==Cars06::FireExploded?17.f:3.f,
                         seed.kind,mask,colour06(seed)});
     flushShed06();
     a.speed=0;a.brake=true;a.moving=false;
     if(event==Cars06::FireExploded){
      if(mapMode){if(near)Live::Arsenal::fireball(a.p+V{0,.7f,0},{0,-1,0},2.1f+.10f*half);}else{
      engineFlash(a.p);
      Audio::parkedFlash(a.p+V{0,.8f,0});
      puff({a.p+V{0,.8f,0},1.f,0xff8a2a,4u,V{0,5.f,0}});
      for(int k=0;k<22;k++){
       float ang=k*2.39996f,rad=1.2f+.24f*(k%5);
       puff({a.p+V{cosf(ang)*rad,.5f+.16f*(k%4),sinf(ang)*rad},
             .55f+.4f*((k*37)%10)*.1f,k%3?0xf07818u:0x35302a,
             PuffVisualOnly|4u,
             V{cosf(ang)*7.f,4.5f+(k%5),sinf(ang)*7.f}});
      }}
      for(int n=0;n<nNear;n++){
       int j=neighbours[n];
       if(j==i||Cars06::ship(seeds[j].kind)||states[j].hidden)continue;
       float d2=sq(states[j].p-a.p);
       if(d2>20.f*20.f)continue;
       float dist=__builtin_sqrtf(d2);
       V q=localHit(j,a.p);
       float l=halfLength(seeds[j].kind),w=halfWidth(seeds[j].kind);
       V panel={clamp(q.x,-l,l),clamp(q.y,.32f,shellHeight(seeds[j].kind)),
                clamp(q.z,-w,w)};
       trafficHit(j,panel,clamp(6.2f-dist*.24f,1.2f,6.2f));
       states[j].panic=clockTime+3.5f;
      }
      flushShed06();
     }
    }
   }
   // the old city's collision solver carries momentum even after engine failure.
   // Never snap a displaced wreck back to its old route on the next tick.
   if(damage.disabled){a.brake=true;a.hidden=false;a.moving=false;continue;}
 }}
}
// Local X is the direction of travel. All render submissions occur
// on the owning thread, with normal world frustum and distance checks.
struct Model {
 V p,f,r;
 float yaw;
 const Damage* damage=nullptr;
 float pitch=0;
 float steer=0;
 float sway=0; // a rider tips over with the bike
 const float *travel=nullptr,*offset=nullptr;
 void part(float x,float y,float z,float l,float h,float w,U rgb,U mat=7,float tilt=0)const{
  if(damage&&damage->count){
   float stress=0;
   for(int i=0;i<5&&i<damage->count;i++){
    auto& d=damage->dent[i];V dist=d.centre-V{x,y,z};
    float dx=mx(0,ab(dist.x)-.36f*l),dy=mx(0,ab(dist.y)-.36f*h),dz=mx(0,ab(dist.z)-.36f*w);
    stress=mx(stress,1-(dx*dx+dy*dy+dz*dz)/(d.radius*d.radius));
   }
   if(stress>.02f){
    if(stress>.55f&&((mat&255)==5||(mat&49152)==32768||l*h*w<.011f))return;
    if(y>.39f){
     x*=1-.108f*stress;z*=1-.192f*stress;y-=.098f*stress;
     tilt+=stress*(x>0?.195f:-.195f);
    }
    rgb=stress>.75f?0x3c3939:((rgb&0xfefefe)>>1);
   }
  }
  if(damage&&(damage->wear>0||damage->fire>0)){
   // Progressive crumple on the procedural shell, matching the coach
   // shader: ends fold toward the cabin, sides cave, roof sags, paint
   // chars with wear and burning.
   const float* c=damage->crumple;
   if(x>.85f){float f=clamp((x-.85f)/1.5f,0,1);x-=c[0]*.58f*f*f;z*=1-.24f*c[0]*f;
              if(y>.3f)y-=c[0]*.20f*f;}
   if(x<-.85f){float f=clamp((-x-.85f)/1.5f,0,1);x+=c[1]*.58f*f*f;z*=1-.24f*c[1]*f;
               if(y>.3f)y-=c[1]*.18f*f;}
   if(z<-.42f)z+=c[2]*.36f*clamp((-z-.42f)/.56f,0,1);
   if(z>.42f)z-=c[3]*.36f*clamp((z-.42f)/.56f,0,1);
   if(y>1.f)y-=damage->wear*.13f*clamp((y-1.f)/.62f,0,1);
   float charAmt=clamp(damage->wear*.62f+damage->fire*.45f,0,1);
   if(charAmt>.03f){
    U r8=(rgb>>16)&255,g8=(rgb>>8)&255,b8=rgb&255;
    auto mixc=[&](U v,U target){return U(float(v)+(float(target)-float(v))*charAmt);};
    rgb=(mixc(r8,28)<<16)|(mixc(g8,24)<<8)|mixc(b8,22);
   }
  }
  if(pitch!=0){y+=x*pitch;tilt+=pitch;}
  if(sway!=0)z-=y*sway;
  emit({p+f*x+r*z+V{0,y,0},{l*.5f,h*.5f,w*.5f},rgb,mat,yaw,tilt});
 }
 void line(float x0,float y0,float x1,float y1,float z,float thickness,float width,U rgb,U mat=7)const{
  float dx=x1-x0,dy=y1-y0;
  part((x0+x1)*.5f,(y0+y1)*.5f,z,__builtin_sqrtf(dx*dx+dy*dy),thickness,width,rgb,mat,atan2f(dy,dx));
 }
};
#include "mersey_shipyard.inc"
#include "mersey_helm.inc"
#include "mersey_hull.inc"
// On a Studio map everybody has the rounded body, whoever asks for them.
static void person(const Model& m,const Seed& src,const State& a,int kind,bool staffAway,float open){
 namespace F=Figures;const bool vest=kind&256,sit=(kind&512)&&!staffAway;kind&=255;
 const bool seated=!staffAway&&((kind>=5&&kind<=10)||kind==13||kind==15||sit);
 static const B job[]={F::Civilian,F::Smartly,F::Civilian,F::Civilian,F::Worker,F::Civilian,F::Civilian,F::Civilian,F::Smartly,F::Smartly,F::Smartly,F::Guard,F::Barista,F::Civilian,F::Smartly,F::Guard,F::Steward,F::Chef,F::Officer,F::Engineer,F::Nurse,F::Guest,F::Singer,F::Sailor};
 F::Look look=F::dress(src.seed,kind<24?job[kind]:F::Civilian);if(vest){look.kit&=~(F::bit(F::Bag)|F::bit(F::Rucksack));look.kit|=F::bit(F::LifeVest);look.colour[F::Trim]=0xf0622a;}
 const float t=clockTime+float(src.seed%77);V foot=m.p,up={0,1,0},f=m.f;const bool panic=a.panic>clockTime;F::Stance pose;
 if(Casualties::down(a)){
  const float left=1-clamp(a.t/.48f,0,1),tilt=1.5708f*(1-left*left),s=sinf(tilt),c=cosf(tilt);up={-f.x*s,c,-f.z*s};foot=a.p+f*(.84f*s)+V{0,.13f*s,0};
  pose=F::stand(0,src.seed);pose.yaw=.6f*(src.seed%3-1.f)*s;pose.wide[0]=.5f*s;pose.wide[1]=(.25f+.1f*(src.seed%5))*s;pose.knee[src.seed&1]=.7f*s;pose.thigh[src.seed&1]=.35f*s;pose.sink=0;pose.lids=1;f={f.x*c,s,f.z*c};
 }else if(seated)pose=F::sit(t,src.seed);
 else if(a.moving)pose=F::walk(a.stride/look.tall,panic?3.2f:1.05f,.85f+.3f*(src.seed%7)/7,src.seed,look.woman>.5f);
 else{pose=F::stand(t,src.seed);if(!vest)F::idle(pose,src.seed,t,false);}
 if((U(clockTime*60)+src.seed*7u)%(170u+src.seed%130u)<8u)pose.lids=1;
 F::add(foot,f,up,look,pose,open);
}
void walkModel(Model m,const Seed& src,const State& a,bool detail,int kind=0,int look=0,bool staffAway=false){
 if(mapMode){person(m,src,a,kind,staffAway,1);return;}
 static const U skin[]={0xf3c39c,0x935738,0xe2a47f,0x684235,0xd09062,0xdbae89,0xf1c5ab,0xb6754d,0xefb48d,0x804b35,0xf5cda9};
 static const U hair[]={0x342620,0x221e22,0x281e21,0x663e2d,0x47352a,0xbc864e,0x995337,0x352523,0xe2c496,0xb3b1aa,0x1f1b1a};
 static const U coats[]={0x385976,0x243651,0x45736d,0x9e5041,0x2c343d,0xc58a34,0x6e5168,0x92988d,0xb7a28c,0x3b4941,0x2b6484,0x8f314a,0x6e8c97,0x262838,0x675549,0x2f443e,0x4f545e,0xaf6742};
 static const U knit[]={0xf6d491,0x9b3446,0x14898b,0xf6e6d0,0x315887,0xd84b40,0xd59943,0x7c5480};
 static const U legs[]={0x222933,0x39323a,0x40516b,0x425257,0x243952,0x55555b,0x655046,0x92847b,0x2f3437};
 const bool vest=kind&256,sit=kind&512;kind&=255;
 const U id=src.seed; U face=skin[(id>>8)%11],locks=hair[(id>>3)%11],trousers=legs[id%9],coat=coats[(id>>5)%18],scarf=knit[(id>>2)%8];
 bool seated=kind==5||kind==6||kind==7||kind==8||kind==9||kind==10||kind==13||kind==15||sit;
 if(staffAway)seated=false; // Stand up without changing the uniform or palette.
 if(kind==8||kind==1||kind==14)coat=0x25334b;
 if(kind==9)coat=id%3?0x81263a:0x202b38;
 if(kind==10)coat=0xa3203a;
 if(kind==11||kind==15)coat=0x162239;
 if(kind==12)coat=0xf2eddc;
 // Aboard ship: steward, chef, officer, engineer, nurse, guest, performer, sailor.
 if(kind>=16&&kind<=23){
  static const U holiday[]={0xf4f1ea,0x4fa6c4,0xe8a23a,0xd9596a,0x5f9f6a,0xf0d06a,0x7a6fc0,0xe57f4a,0x2f6f9a,0xc9b48c,0xb0487a,0x3f8f86};
  static const U wear[]={0xf2efe8,0xf8f8f4,0xf6f6f2,0x33557a,0x4fa6a0,0,0x2a2230,0x24405e};
  coat=kind==21?holiday[(id>>5)%12]:wear[kind-16];if(kind==22)coat=id%2?0xb02a48:0x2a2a34;
  if(kind!=21)trousers=kind==17||kind==18||kind==20?0xe9e9e6:kind==19?0x33557a:0x20262e;else if(id%3==0)trousers=0xcdbb95;
  scarf=kind==16?0x20262e:kind==18?0x1c2f4a:kind==19?0xd0743a:scarf;
 }
 if(seated)m.p.y-=.342f;
 if(look>0&&look<=7){
  static const U looks[][5]={
   {0xc88258,0x2a2424,0x345280,0x273040,0xf3ce6b},{0xdda477,0x332526,0x5c6948,0x282e35,0xe08d42},
   {0xa86b4c,0x282326,0x202d40,0x1d2530,0x8ab3d8},{0xd89671,0x573a31,0x705943,0x425867,0xd8ac6f},
   {0xc58d70,0x8e5a3e,0x2e4056,0x232d39,0xd5dd60},{0xab6942,0x817871,0x414e51,0x313437,0xe3b748},
   {0xedb99a,0x6a392b,0x9d4933,0x404e55,0x8bc3b2}};
  const U* ink=looks[look-1];face=ink[0];locks=ink[1];coat=ink[2];trousers=ink[3];scarf=ink[4];
 }
 bool panic=a.panic>clockTime,close=detail&&sq(m.p-camera.eye)<32*32;
 float t=clockTime*1.83f+float(id%77);
 float swing=a.moving?sinf(a.stride)*(panic?.606f:.36f):0.f;
 float bob=ab(swing)*.074f+(a.moving?0:.007f*sinf(t));
 float lean=panic?.145f:.016f;
 // Layer the shoulders, waist and coat hem around the existing rig.
 if(close){
  m.part(.5f*lean,1.084f+bob,0,.251f,.533f,.37f,coat,7,-lean);
  m.part(.31f*lean,.87f+bob,0,.268f,.184f,.408f,coat,7,-lean);
  m.part(.74f*lean,1.253f+bob,0,.274f,.217f,.414f,coat,7,-lean);
  m.part(.79f*lean,1.343f+bob,0,.241f,.077f,.462f,coat,7,-lean);
  for(int i=0;i<4;i++)m.part(.162f+lean*.5f,1.02f+.087f*i+bob,0,.024f,.019f,.019f,0x806d59,4);
 }else m.part(lean*.5f,1.095f+bob,0,.278f,.617f,.414f,coat,7,-lean);
 Model head=m;
 head.p+=m.f*lean+V{0,bob,0};
 if(close){
  head.yaw+=sinf(t*.69f)*(panic?.52f:a.moving?.092f:.34f);
  head.f={cosf(head.yaw),0,-sinf(head.yaw)};head.r={-head.f.z,0,head.f.x};
 }
 if(close){
  // Stepped jaw, rounded temples and a separate neck follow head turns.
  head.part(.019f,1.58f,0,.215f,.164f,.184f,face);
  head.part(.022f,1.565f,0,.144f,.173f,.207f,face);
  head.part(.037f,1.495f,0,.171f,.093f,.151f,face);
  head.part(.012f,1.445f,0,.139f,.111f,.132f,face);
 }else head.part(.02f,1.568f,0,.219f,.279f,.208f,face);
 if(!detail){m.part(0,.38f,0,.23f,.76f,.344f,trousers);return;}
 if(close){
  head.part(-.007f,1.666f,0,.234f,.074f,.206f,locks);
  head.part(-.017f,1.71f,0,.194f,.052f,.172f,locks,7,.045f);
  head.part(.079f,1.685f,.028f,.094f,.061f,.147f,locks,7,.29f);
 }else head.part(-.009f,1.7f,0,.247f,.105f,.242f,locks);
 head.part(-.081f,1.593f,0,.082f,id%5==0?.33f:.172f,.23f,locks);
 m.part(lean,1.407f+bob,0,.277f,.091f,.326f,id%3?scarf:0xdfe5e6);
 if(!seated&&(kind==2||(!kind&&id%4==1)))m.part(-.19f,1.09f+bob,0,.15f,.43f,.35f,0x544132);
 if(kind==17){head.part(0,1.8f,0,.25f,.2f,.25f,0xffffff);head.part(0,1.72f,0,.262f,.07f,.262f,0xe9eceb);}
 else if(kind==18||kind==23){head.part(0,1.753f,0,.277f,.1f,.279f,kind==18?0xf6f6f2:0x1c2f4a);head.part(.123f,1.704f,0,.17f,.021f,.26f,0x14191d);}
 else if(kind==19){head.part(0,1.765f,0,.285f,.12f,.285f,0xf1c030);head.part(.12f,1.712f,0,.12f,.02f,.27f,0xd9a520);}
 if(kind==18)for(int s=-1;s<=1;s+=2)m.part(0,1.374f+bob,s*.19f,.12f,.03f,.12f,0xd2a552);
 if(vest){
  m.part(.01f+lean*.5f,1.13f+bob,0,.36f,.42f,.43f,0xf0622a,7,-lean);m.part(lean*.8f,1.365f+bob,0,.31f,.1f,.3f,0xf0622a,7,-lean);
  m.part(.012f+lean*.5f,1.05f+bob,0,.372f,.05f,.44f,0xeef2e6,7,-lean);if(close){m.part(.195f+lean*.5f,1.2f+bob,-.12f,.02f,.05f,.08f,0xeef2e6,7,-lean);m.part(.2f+lean*.5f,1.14f+bob,.02f,.02f,.07f,.05f,0x20262e,7,-lean);}
 }
 if(kind==11||kind==15||kind==4){
  head.part(0,1.753f,0,.277f,.113f,.279f,kind==4?0xf1bb29:0x132239);
  head.part(.123f,1.701f,0,.177f,.021f,.279f,kind==4?0xd2921d:0x0e1823);
  m.part(0,1.097f+bob,0,.314f,.382f,.436f,0xd4ef57);
  m.part(0,1.021f+bob,0,.325f,.047f,.442f,0xe4ead3);
 }else if(kind==12){
  m.part(.157f,1.021f+bob,0,.045f,.438f,.373f,id%2?0x253945:0x793c31);
  m.part(.176f,.944f+bob,0,.037f,.149f,.226f,0x59443c);
 }else if(kind==10){
  head.part(0,1.749f,0,.264f,.105f,.27f,0xe7bb38,4);
  head.part(0,1.822f,0,.155f,.059f,.157f,0xba2831);
 }else if(kind==1||kind==8||kind==9||kind==14){
  m.part(.16f,1.246f+bob,0,.04f,.302f,.056f,scarf);
  m.part(.165f,1.279f+bob,.122f,.03f,.062f,.094f,0xf5e9d4);
 }
 if(close){
  head.part(.138f,1.546f,0,.043f,.059f,.042f,face);
  head.part(.123f,1.493f,0,.01f,.012f,.059f,0x86433f);
  if(kind<4&&id%6==0){head.part(0,1.75f,0,.269f,.093f,.252f,scarf);head.part(.129f,1.702f,0,.194f,.023f,.241f,scarf);}
  if(id%7==2)head.part(.034f,1.462f,0,.203f,.069f,.216f,locks);
  for(int z=-1;z<=1;z+=2){
   head.part(.131f,1.588f,z*.052f,.013f,.026f,.043f,0xe6ddd3);
   head.part(.14f,1.588f,z*.052f,.007f,.023f,.018f,0x242124);
   head.part(.134f,1.62f,z*.052f,.015f,.01f,.055f,locks);
   head.part(.008f,1.542f,z*.11f,.042f,.065f,.023f,face);
   if(id%5==2){
    head.part(.145f,1.596f,.051f*z,.009f,.009f,.091f,0x262528);
    head.part(.145f,1.567f,.051f*z,.009f,.006f,.076f,0x443738);
    head.part(.076f,1.595f,.098f*z,.135f,.009f,.009f,0x262528);
   }
   m.part(.139f+lean*.33f,.929f+bob,.112f*z,.022f,.028f,.116f,0x343640,7,-lean);
  }
  m.part(.155f+lean*.5f,1.12f+bob,0,.027f,.442f,.018f,0xc0b9aa,7,-lean);
  m.part(.163f+lean*.5f,1.255f+bob,.065f,.03f,.244f,.085f,scarf,7,-lean);
 }
 for(int s=-1;s<=1;s+=2){
  float v=s*swing,bend=a.moving?mx(0,s*cosf(a.stride))*(panic?.94f:.47f):0;
  float u=seated?1.5f:v+.35f*bend,k=seated?-.09f:v-.65f*bend;
  float knee=.371f*sinf(u),y=.822f+bob-.371f*cosf(u);
  m.part(knee*.5f,y+.1855f*cosf(u),.106f*s,.158f,.393f,.161f,trousers,7,u);
  m.part(knee+.19f*sinf(k),y-.19f*cosf(k),.106f*s,.137f,.396f,.141f,trousers,7,k);
  float shoe=knee+.38f*sinf(k)+.05f,foot=mx(seated?.398f:.055f,y-.38f*cosf(k)-.019f);
  m.part(shoe,foot,.106f*s,.254f,.105f,.156f,0x211e21);
  if(close)m.part(shoe,foot-.044f,.106f*s,.267f,.031f,.161f,0x605851);
  float arm=seated?.36f:-v,fore=seated?1.42f+.071f*sinf(t):arm+(panic?1.11f:!a.moving&&id%3==2&&s==1?1.76f:.19f);
  float ex=.283f*sinf(arm),ey=1.329f+bob-.283f*cosf(arm);
  m.part(.5f*ex,ey+.1415f*cosf(arm),.264f*s,.138f,.313f,.128f,coat,7,arm);
  m.part(ex+.128f*sinf(fore),ey-.128f*cosf(fore),.264f*s,.118f,.279f,.121f,coat,7,fore);
  m.part(ex+.305f*sinf(fore),ey-.305f*cosf(fore),.264f*s,.104f,.132f,.105f,face,7,fore);
  if(close){
   float palm=ex+.305f*sinf(fore),hand=ey-.305f*cosf(fore);
   if(!a.moving&&!panic&&!seated&&id%3==2&&s==1){
    m.part(palm+.031f,hand+.058f,.264f,.026f,.157f,.081f,0x17222d,7,-.23f);
    m.part(palm+.018f,hand+.066f,.264f,.009f,.132f,.071f,0x7ec3db,7,-.23f);
   }else if(!panic&&!seated&&(id%7==4||kind==3)&&s==-1){
    m.part(palm,hand-.09f,-.317f,.124f,.136f,.031f,0x412f28);
    m.part(palm,hand-.274f,-.317f,.295f,.32f,.164f,scarf);
    m.part(palm,hand-.224f,-.405f,.291f,.037f,.013f,0xf8e4bc);
   }
  }
 }
}
// Coachwork follows the original city wheelbase, sill, roofline and glass
// rake. All trim and panels stay in local coordinates for live deformation.
void roadWheel(Model m,float x,float r,float track,int side,float distance,bool near,bool full,U k){
 const U rubber=0x14181e,alloy=0xc2ccd1;
 const float z=track*side;
 bool broken=false;
 if(m.damage)for(int i=0;i<5&&i<m.damage->count;i++){
  auto& d=m.damage->dent[i];
  if(sq(d.centre-V{x,r,z})<d.radius*d.radius*.58f){broken=true;break;}
 }
 // Suspension pitches the shell. Tyres stay on the contact patch.
 m.p+=m.f*x+m.r*z;m.pitch=0;m.damage=nullptr;
 if((x>0&&m.steer!=0)||broken){
  m.yaw-=broken?.31f*side:m.steer;
  m.f={cosf(m.yaw),0,-sinf(m.yaw)};m.r={-m.f.z,0,m.f.x};
 }
 if(broken)r*=.81f;
 if(!near){
  m.part(0,r,0,r*1.85f,r*1.85f,.254f,rubber);
  m.part(0,r,side*.132f,r,r,.022f,alloy,4);
  return;
 }
 int n=full?8:4;
 float angle=3.141593f/n;
 for(int i=0;i<n;i++){
  m.part(0,r,0,r*(full?1.962f:1.848f),r*(full?.392f:.768f),.246f,rubber,7,i*angle);
  if(full)m.part(0,r,side*.126f,r*1.32f,r*.263f,.019f,alloy,4,i*angle);
 }
 if(full){
  for(int i=0;i<5;i++)m.part(0,r,side*.138f,r*1.155f,r*.375f,.012f,0x31383f,4,i*.628319f);
  m.part(.106f,r,side*.149f,.061f,.165f,.016f,k==7?0xb72b24:0x69737c,4);
  int spokes=k==8?6:k==10?7:5;
  for(int j=0;j<spokes;j++){
   float a=6.283185f*j/spokes-distance/r;
   m.part(.32f*r*cosf(a),r+.32f*r*sinf(a),side*.158f,.607f*r,.107f*r,.028f,alloy,4,a+.07f);
  }
  m.part(0,r,side*.171f,.307f*r,.307f*r,.039f,alloy,4);
  m.part(0,r,side*.195f,.17f*r,.17f*r,.01f,0x1b2530,4,.785398f);
 }else for(int j=0;j<3;j++)m.part(0,r,side*.132f,r*1.18f,r*.68f,.018f,alloy,4,j*1.0472f);
}
unsigned displayRows(char c);
// A compact seated pose uses the same block rig as pedestrians. The
// rider disappears from the vehicle on dismount or driver evacuation.
static void havenDriver(Model m,U k,float metres){
 auto& plan=Coach::Street::plan(k);
 bool bike=Cars06::bike(k),pedal=Cars06::design(k)==Cars06::Bicycle;
 bool bus=Cars06::bus(k);
 float seat=plan.seat,z=bike?0.f:bus?.535f:.407f;
 float y=bike?plan.belt+.054f:bus?(Cars06::design(k)==Cars06::CoachBus?1.23f:.95f):plan.belt*.559f+.07f;
 y+=Coach::Street::seatRise(plan);
 float shoulder=bike?.173f:.016f;
 U coat=pedal?0xffbe3c:bike?0x273c55:bus?0x304362:0x414b55,skin=0xc78355;
 m.damage=nullptr;if(mapMode&&bike)m.sway=m.r.y;
 m.line(seat,y,seat+shoulder,y+.427f,z,.224f,.354f,coat);
 m.part(seat+shoulder,y+.574f,z,.206f,.236f,.208f,skin);
 m.part(seat+shoulder-.024f,y+.685f,z,.236f,.102f,.233f,bike?0xccccca:0x422b22);
 if(bike&&!pedal)m.part(seat+shoulder+.063f,y+.603f,z,.182f,.096f,.246f,0x162033,4);
 for(int side=-1;side<=1;side+=2){
  float handZ=z+side*(bike?.254f:.15f);
  m.line(seat+shoulder,y+.396f,seat+(bike?.542f:.348f),bike?1.067f:y+.292f,handZ,.1f,.099f,coat);
  m.part(seat+(bike?.542f:.348f),bike?1.067f:y+.29f,handZ,.108f,.093f,.081f,bike?0x1c252f:skin);
  if(!bike)continue;
  float turn=pedal?side*.124f:0.f,legZ=.195f*side;
  float footX=-.073f+turn*cosf(metres*1.88f),footY=.375f+turn*sinf(metres*1.88f);
  m.line(seat,y,.138f,footY+.324f,legZ,.14f,.132f,0x293543);
  m.line(.138f,footY+.324f,footX,footY,legZ,.113f,.11f,0x293543);
  m.part(footX+.029f,footY,legZ,.235f,.087f,.106f,0x151b23);
 }
}
bool sculpture(Model m,const Seed& src,const State& a,U body){
 float d=sq(m.p-camera.eye);
 int k=src.kind;
 int type=Coach::type06(k);
 Coach::Instance instance{m.p,m.f.x,m.f.z,float(body&0xffffff),m.steer,
  m.damage?Cars06::packCrumple(m.damage->crumple):0.f,
  m.pitch,float(a.brake),float(a.parked&&!a.committed)};
 instance.bank=m.r.y+(mapMode&&Cars06::bike(k)?8.f:0.f);
 instance.pad[0]=m.damage?float(m.damage->missing):0;
 instance.pad[1]=Coach::bay06(type);instance.pad[2]=m.damage&&Coach::Street::Crush::field(type)?-2.f-type:Coach::Street::cutAway(type)?-1.f:Coach::belt06(type);
 // Visible interior / engine / chassis core. Drawn when panels are missing
 // (revealed by destruction) and when close, so the cabin reads through
 // shattered glass and in the driving view. It sits inside the shell, so
 // an intact car hides it. Charred colours once the car has burned.
 for(int w=0;w<4;w++){instance.paths[w]=m.travel?m.travel[w]:a.parked?a.stride:float(a.t);instance.offsets[w]=m.offset?m.offset[w]:0;}
 if(m.damage){
  int n=m.damage->count;if(n>5)n=5;
  instance.count=float(n+16*(m.damage->exploded?15:int(mn(14.f,m.damage->wear*15.f+.5f)))+
                       256*int(m.damage->fire*15.f+.5f));
  for(int j=0;j<n;j++){
   auto& hit=m.damage->dent[j];auto v=hit.centre;
   instance.hits[j]={{v.z,v.y,-v.x},hit.radius};
  }
 }
 if(a.parked&&m.damage&&!m.offset){
  auto ride=parkRide06(k,m.damage->missing);
  instance.p.y+=ride.lift();instance.tilt+=ride.pitch;instance.bank+=ride.lean;
  for(int w=0;w<4;w++)instance.offsets[w]=ride.offset[w];
 }
 instance.pad[1]=halfLength(k)/2.35f;
 if(mapMode&&!a.parked&&!m.offset)instance.p-=a.dir*(a.speed*(1-clamp(Phys::blend,0,1))/60);
 instance.rgb=float(Coach::Street::plan(k).colour);
 if(mapMode&&Live::Rail::lost(int(&a-states))){const float up=clamp(a.dir.y,-.9f,.9f);instance.bank=a.panic||up?8.f+a.panic:0.f;instance.tilt=up/__builtin_sqrtf(1-up*up);if(ab(a.panic)<.003f)instance.bank=8.0001f;const float n=1/__builtin_sqrtf(1-up*up);instance.fx*=n;instance.fz*=n;}
 if(Cars06::mersey(k)&&a.committed){
  instance.turn=a.check;instance.tilt+=m.f.y;
  if(!mapMode&&d<108*108)havenDriver(m,k,a.stride);
 }
 if(mapMode&&d>Coach::Street::farFrom*Coach::Street::farFrom&&!instance.pad[0]&&instance.pad[2]>=0)Coach::Street::distant[d>Coach::Street::farther*Coach::Street::farther][Cars06::model(k)].batch.add(instance);
 else Coach::cars[Coach::Street::drawType(k)].batch[0].add(instance);
 ++Coach::submittedCars;
 return true;
 Coach::cars[type].batch[d<26*26?0:d<56*56?1:2].add(instance);++Coach::submittedCars;
 // Per-model silhouette trim over the shared coachwork, blocky and proud of
 // the shell so each model reads at a glance. Suppressed once the panel it
 // sits on has been torn off.
 {
  U missing=m.damage?m.damage->missing:0;
  float roof=shellHeight(k);
  if(k==9&&!(missing&(1u<<15))){           // police light bar
   m.part(.05f,roof+.10f,0,.34f,.13f,1.55f,0x1a2430,4);
   m.part(.05f,roof+.11f,-.42f,.30f,.15f,.62f,0x1181ec,32772);
   m.part(.05f,roof+.11f,.42f,.30f,.15f,.62f,0x1181ec,32772);
   m.part(.05f,roof+.11f,0,.30f,.15f,.20f,0xe8f2f8,32772);
  }
  if(k==7){                                 // sport: wing, splitter, skirts
   if(!(missing&((1u<<0)|(1u<<1)))){
    m.part(-2.08f,1.02f,0,.30f,.055f,1.92f,0x151c24,4,-.10f);
    for(float side=-1;side<=1;side+=2)
     m.part(-2.06f,.90f,.58f*side,.12f,.20f,.06f,0x151c24,4);
   }
   if(!(missing&((1u<<8)|(1u<<9))))
    m.part(2.30f,.16f,0,.34f,.07f,1.86f,0x151c24,4);
   for(float side=-1;side<=1;side+=2)
    m.part(0,.17f,.99f*side,2.55f,.13f,.07f,0x151c24,4);
  }
  if(k==8||k==10){                          // SUV / estate roof rails
   for(float side=-1;side<=1;side+=2){
    m.part(-.45f,roof+.055f,.62f*side,1.85f,.06f,.07f,0x23272d,4);
    if(k==8)m.part(0,.30f,1.02f*side,2.30f,.09f,.12f,0x23272d,4); // side steps
   }
  }
  if(k==11&&!(missing&((1u<<0)|(1u<<1))))   // coupe lip spoiler
   m.part(-2.18f,.94f,0,.20f,.06f,1.70f,body,4,-.14f);
  if(k==3&&!(missing&(1u<<15)))             // van roof beacon
   m.part(.9f,roof+.07f,0,.18f,.13f,.18f,0xffa51e,32772);
 }
 if(k==2&&!(m.damage&&(m.damage->missing&(1u<<15)))){
  m.part(.23f,2.018f,0,.26f,.114f,.62f,0xffbd3a,32772);
  if(d<33*33){
   m.part(.23f,1.956f,0,.286f,.034f,.66f,0x23272d);
   for(int i=0;i<4;i++){
    U glyph=displayRows("TAXI"[i]);
    for(int y=0;y<5;y++,glyph>>=3)for(int x=0;x<3;x++)if(glyph&(4u>>x))
     m.part(.363f,1.985f+y*.017f,(7-i*4-x)*.026f,.008f,.017f,.025f,0x2d2422);
   }
  }
 }
 return true;
}
void coach(Model m,const Seed& src,const State& a,U body,bool detail,bool close){
 if(sculpture(m,src,a,body))return;
 const U k=src.kind;
 const bool sport=k==7,suv=k==8,cab=k==2,coupe=k==11,police=k==9,longRoof=suv||cab||police||k==10;
 const U chrome=0xbac7cc,trim=0x151c24,glass=0x54748c;
 const bool full=close&&sq(m.p-camera.eye)<30*30;
 const float radius=suv?.427f:.365f,roof=shellHeight(k),belt=suv?1.185f:sport?.85f:coupe?.994f:1.04f;
 const float sill=sport?.168f:suv?.398f:.28f;
 const float w=suv||sport?1.026f:.99f,topW=suv?.856f:sport?.735f:coupe?.69f:longRoof?.79f:.748f;
 const float nose=sport?1.116f:suv?1.227f:cab?1.16f:longRoof?1.255f:1.30f;
 const float tail=sport?-1.941f:suv?-2.227f:longRoof?-2.2f:coupe?-1.641f:-1.75f;
 const float front=sport?.344f:longRoof?cab?.89f:.68f:.52f;
 const float back=sport?-.52f:suv?-1.966f:longRoof?-1.895f:coupe?-.748f:-.846f;
 const float rearAxle=sport?-1.417f:-1.475f,frontAxle=sport||suv?1.48f:1.44f;
 const float deck=sport?.642f:suv?1.056f:.91f,boot=sport?.80f:suv?1.127f:.98f;
 const float arch=radius+.073f,mid=(belt+roof)*.5f;
 // Distant hulls keep the same profile, colour and roof height.
 if(!close){
  m.part(0,(belt+sill)*.5f-.034f,0,4.67f,belt-sill-.014f,1.94f,body,4);
  float left=(tail+back)*.5f,right=(nose+front)*.5f;
  m.part((left+right)*.5f,mid,0,right-left,roof-belt+.08f,topW*2.16f,0x253c4e,4);
  m.part((front+back)*.5f,roof-.038f,0,front-back+.078f,.115f,topW*2.f,body,4);
  if(!detail)return;
  m.line(front,roof-.06f,nose,belt-.04f,0,.065f,topW*2.04f,glass,4);
  m.line(tail,belt-.035f,back,roof-.06f,0,.065f,topW*2.04f,glass,4);
 }else{
  m.part(0,sill+.034f,0,4.49f,.168f,1.409f,trim);
  m.part(0,(belt+sill)*.5f-.049f,0,4.37f,belt-sill-.093f,1.415f,body,4);
  // Body sides are split at all four arches, leaving open tyre wells.
  auto flank=[&](float start,float end,float height){
   m.part(.5f*(start+end),.5f*(height+sill),0,end-start,height-sill,1.947f,body,4);
  };
  flank(rearAxle+arch,frontAxle-arch,belt-.02f);
  flank(-2.302f,rearAxle-arch,boot-.08f);
  flank(frontAxle+arch,2.302f,deck-.08f);
  for(int axle=-1;axle<=1;axle+=2){
   float x=axle==1?frontAxle:rearAxle;
   float high=mx(radius+arch+.04f,belt-.036f);
   for(int j=-2;j<=2;j++){
    float dx=j*arch*.40f;
    float low=radius+__builtin_sqrtf(arch*arch-dx*dx);
    m.part(x+dx,(high+low)*.5f,0,arch*.401f,high-low,1.987f,body,4);
   }
   if(full)for(int j=0;j<10;j++){
    float angle=(j+.5f)*.31415926f;
    for(int s=-1;s<=1;s+=2)m.part(x+arch*cosf(angle),radius+arch*sinf(angle),s*w,.132f,.046f,.072f,suv?trim:body,4,angle-1.570796f);
   }
  }
  m.line(nose-.08f,belt-.032f,2.32f,deck-.039f,0,.104f,1.845f,body,4);
  m.line(-2.33f,boot-.047f,tail+.06f,belt-.046f,0,.118f,1.88f,body,4);
  m.part((tail+nose)*.5f,belt-.036f,0,nose-tail,.075f,1.91f,trim);
  // Individual front and back windscreens. The side cut follows both
  // pillars down to the shoulder, including the estate's third light.
  m.line(front,roof-.051f,nose,belt,0,.041f,2*topW,glass,5);
  m.line(tail,belt,back,roof-.051f,0,.041f,2*topW,glass,5);
  m.part((back+front)*.5f,roof-.042f,0,front-back+.08f,.096f,2*topW,body,49156u|(245u<<16)|(236u<<24));
  float pivot=sport?-.16f:coupe?-.43f:-.17f;
  for(int s=-1;s<=1;s+=2){
   m.line(front,roof-.045f,nose,belt,s*topW,.078f,.115f,body,4);
   m.line(tail,belt,back,roof-.045f,s*topW,.109f,.131f,body,4);
   float z=s*(topW-.02f);
   m.part((pivot+front)*.5f,mid-.023f,z,front-pivot,roof-belt-.042f,.028f,glass,5);
   m.part((pivot+back)*.5f,mid-.023f,z,pivot-back,roof-belt-.042f,.028f,glass,5);
   for(int edge=-1;edge<=1;edge+=2){
    float from=edge==1?front:back,to=edge==1?nose:tail;
    int bars=full?9:4;
    for(int j=0;j<bars;j++){
     float t=(j+.5f)/bars,h=(roof-belt-.045f)*(1-t);
     m.part(from+(to-from)*t,belt+.5f*h,z,ab(to-from)/bars,h,.026f,glass,5);
    }
   }
   m.part(pivot,mid-.034f,s*topW,.098f,roof-belt-.062f,.107f,trim,7,-.076f);
   m.part((front+back)*.5f,roof-.082f,s*topW,front-back,.049f,.069f,trim);
   m.part((nose+tail)*.5f,belt+.012f,.914f*s,nose-tail,.043f,.112f,cab?chrome:trim,4);
   m.part((nose+tail)*.5f,belt-.036f,.964f*s,nose-tail,.092f,.062f,body,4);
   m.part(.001f,sill+.016f,s*.987f,1.974f,.11f,.071f,suv?trim:body,4);
   if(longRoof){
    m.part(-1.133f,mid-.024f,s*topW,.13f,roof-belt-.064f,.152f,body,4);
    if(!cab&&!police)m.part(-.58f,roof+.054f,s*.658f,1.795f,.062f,.065f,trim);
   }
   if(full){
    // Separate passenger and driver buckets keep a visible gap through
    // the glass when the bodywork is opened up.
    U seat=sport?0x722f31:0x324050;
    m.part(-.095f,belt-.012f,s*.365f,.153f,.49f,.446f,seat,7,.14f);
    m.part(-.158f,belt+.201f,s*.365f,.127f,.158f,.218f,seat);
    m.part(.47f,belt-.033f,s*.391f,.154f,.082f,.213f,trim);
    m.part(.04f,belt-.141f,s*.989f,.229f,.033f,.035f,chrome,4);
    m.part(pivot,sill+.5f*(belt-sill),s*.976f,.015f,belt-sill-.03f,.009f,trim);
    if(longRoof||(!sport&&!coupe)){
     m.part(-.862f,belt-.141f,s*.989f,.205f,.032f,.035f,chrome,4);
     m.part(-.916f,belt+.121f,s*.365f,.121f,.19f,.213f,seat);
    }
    m.part(.79f,belt+.083f,s*.977f,.106f,.057f,.284f,trim);
    m.part(.738f,belt+.139f,s*1.094f,.15f,.129f,.211f,body,4);
    m.part(.653f,belt+.139f,s*1.094f,.018f,.095f,.168f,0x89a6ba,4);
   }
  }
  if(full){
   float head=mn(roof-.187f,belt+.288f);
   U jacket=(src.seed&1)?0x364e66:0x554649;
   U skin=(src.seed&2)?0xb67d5a:0xdba483;
   if(!a.parked){
    m.part(.089f,head-.181f,.365f,.239f,.232f,.338f,jacket);
    m.part(.085f,head,.365f,.201f,.219f,.19f,skin);
    m.part(.064f,head+.099f,.365f,.218f,.082f,.206f,0x32271e);
    for(int s=-1;s<=1;s+=2)m.line(.095f,head-.176f,.434f,belt+.052f,.365f+s*.146f,.081f,.091f,jacket);
   }
   m.part(.462f,belt+.057f,.365f,.05f,.191f,.25f,trim,7,.39f);
   m.part(.62f,belt+.027f,0,.314f,.084f,1.409f,trim);
  }
  // Tailgate, lower bumper, grille slats, door shuts and UK plates.
  m.part(2.305f,(deck+sill)*.5f,0,.135f,deck-sill-.029f,1.641f,body,4);
  m.part(-2.301f,(boot+sill)*.5f,0,.146f,boot-sill-.019f,1.736f,body,4);
  m.part(2.329f,sill+.026f,0,.155f,.113f,1.924f,trim);
  m.part(-2.333f,sill+.025f,0,.126f,.126f,1.885f,trim);
  m.part(2.381f,deck-.201f,0,.046f,.214f,.822f,trim);
  m.part(-2.38f,boot-.255f,0,.046f,.229f,.693f,trim);
  for(int i=-1;i<=1;i++)m.part(2.409f,deck-.212f+i*.061f,0,.018f,.018f,.756f,cab?chrome:0x434849,4);
  m.part(-2.408f,boot-.081f,0,.024f,.041f,.163f,chrome,4);
  m.part(2.419f,deck-.163f,0,.024f,.079f,.082f,chrome,4,.7854f);
  if(sport){
   m.part(-2.105f,boot+.139f,0,.249f,.055f,1.958f,trim,4,-.12f);
   for(int s=-1;s<=1;s+=2)m.part(-2.091f,boot+.056f,.574f*s,.119f,.18f,.065f,trim);
  }
  for(int s=-1;s<=1;s+=2){
   m.part(-2.37f,sill+.032f,s*.668f,.148f,.091f,.184f,chrome,4);
   m.part(-2.45f,sill+.032f,s*.668f,.016f,.063f,.137f,trim);
   m.part(2.373f,deck-.106f,s*.638f,.074f,.18f,.414f,trim);
   m.part(-2.381f,boot-.11f,s*.652f,.072f,.174f,.44f,0x7a1818);
   m.part(-2.423f,boot-.143f,s*.527f,.018f,.041f,.139f,0xffb833);
  }
 }
 if(cab)m.part(.54f,roof+.113f,0,.338f,.208f,.73f,0xffba46,lamp);
 if(police){
  m.part(.09f,roof+.131f,0,.31f,.19f,1.61f,0x1181ec);
  for(int j=0;j<6;j++)m.part(1.86f-j*.745f,.875f,0,.742f,.281f,2.f,j%2?0xe7f23f:0x1450a4);
 }
 m.part(2.418f,sill+.142f,0,.038f,.112f,.518f,0xf7f5ee);
 m.part(-2.421f,boot-.255f,0,.038f,.116f,.518f,0xfacb37);
 if(full)for(int i=-3;i<=3;i++){
  float z=i*.061f+(i<0?-.017f:.017f);
  m.part(-2.445f,boot-.255f,z,.009f,.071f,.026f,trim);
  m.part(2.44f,sill+.142f,z,.009f,.071f,.026f,trim);
 }
 for(int s=-1;s<=1;s+=2){
  m.part(2.411f,deck-.097f,s*.648f,.046f,.089f,.347f,a.parked?0xa4b2bf:0xffefd6,a.parked?4:lamp);
  m.part(-2.424f,boot-.074f,s*.654f,.037f,.061f,.393f,a.brake&&!a.parked?0xff331d:0xb52217,a.brake&&!a.parked?lamp:7);
  roadWheel(m,frontAxle,radius,w-.127f,s,a.t,close,full,k);
  roadWheel(m,rearAxle,radius,w-.127f,s,a.t,close,full,k);
 }
}
void vehicle(Model m,const Seed& src,const State& a,bool detail){
 const U k=src.kind;
 bool bus=k==1,van=k==3;
 float l=2*halfLength(k),w=2*halfWidth(k);
 static const U vans[]={0xdce0df,0x36647e,0xeee6da,0xbfd1e0,0xddd9d1};
 static const U sports[]={0xbb1e37,0xff863a,0x21558b,0x214839,0xd8a540,0x277ca4};
 bool close=detail&&sq(m.p-camera.eye)<64*64;
 U body=van?vans[(src.seed>>9)%5]:k==7?sports[(src.seed>>9)%6]:src.rgb,glass=0x213b51;
 if(!bus&&!van){coach(m,src,a,body,detail,close);return;}
 if(sculpture(m,src,a,body))return;
 m.part(0,.61f,0,l,.77f,w,body,4);
 if(bus){
  m.part(0,1.545f,0,l-.08f,1.1f,w-.068f,glass);
  m.part(0,2.34f,0,l,.49f,w,body,4);
  m.part(0,3.146f,0,l-.085f,1.14f,w-.068f,glass);
  m.part(0,3.98f,0,l,.55f,w,body,4);
  if(detail){
   float door=clamp(mn(a.dwell-clockTime,clockTime+7.2f-a.dwell)*1.74f,0,1);
   for(int z=-1;z<=1;z+=2){
    m.part(.1f,2.3f,z*1.23f,4.41f,.39f,.035f,0xf1eee3);
    m.part(.1f,2.3f,z*1.25f,3.16f,.14f,.015f,0x274770);
    for(int j=-3;j<=3;j++)for(int floor=0;floor<2;floor++){
     if(((src.seed+U(j+5)*107+floor*29)%5)>1)continue;
     m.part(j*1.17f+.44f,1.54f+floor*1.62f,z*1.19f,.275f,.418f,.045f,0x31455a);
     m.part(j*1.17f+.44f,1.87f+floor*1.62f,z*1.19f,.19f,.22f,.045f,0xb58a69);
    }
    m.part(4.14f+z*(.32f+.54f*door),1.23f,-1.247f,.607f,1.99f,.025f,0x121d26);
    m.part(4.14f+z*(.32f+.54f*door),1.35f,-1.267f,.477f,1.58f,.018f,glass);
   }
   for(int j=-4;j<=4;j++)m.part(float(j)*1.17f,2.27f,0,.105f,2.91f,w+.014f,body,4);
   for(int end=-1;end<=1;end+=2){
    m.part(end*(l*.5f+.019f),2.33f,0,.05f,.428f,2.09f,0x121719);
    if(close){
     static const int glyph[10]={7,1,7,4,7,5,5,7,1,1};
     for(int n=0;n<2;n++)for(int row=0;row<5;row++)for(int c=0;c<3;c++)
      if(glyph[5*n+row]&(4>>c))m.part(end*(l*.5f+.053f),2.46f-row*.066f,-end*(.493f+n*.25f+c*.061f),.022f,.061f,.058f,0xffb72b,lamp);
     for(int j=0;j<7;j++)m.part(end*(l*.5f+.053f),2.34f,-end*(-.87f+j*.17f),.022f,.086f+.036f*(j%3),.096f,0xe8af5c,lamp);
    }else m.part(end*(l*.5f+.053f),2.33f,.22f,.03f,.105f,1.1f,0xf2bb65,lamp);
   }
  }
 }else{
  {
   m.part(-.78f,1.749f,0,3.149f,2.174f,2.049f,body,4);
   m.part(-.795f,1.886f,0,2.899f,.646f,2.109f,0x185b77);
   m.part(1.53f,1.558f,0,1.368f,1.051f,1.845f,glass);
   m.part(1.53f,2.081f,0,1.442f,.123f,1.959f,body,4);
  }
 }
 if(!detail)return;
 m.part(l*.5f,.68f,0,.055f,.245f,.79f,0x20262e,4);
 m.part(l*.5f+.04f,.49f,0,.041f,.14f,.498f,0xf6f7ee);
 for(int s=-1;s<=1;s+=2){
  m.part(l*(bus?.45f:.228f),bus?1.94f:1.07f,s*(w*.5f+.09f),.22f,bus?.34f:.15f,.197f,0x1b2832);
  m.part(l*.5f,.63f,.34f*s*w,.095f,.166f,.37f,a.parked?0xa4b2bf:0xffefd0,a.parked?4:lamp);
  m.part(-l*.5f,.64f,.34f*s*w,.09f,.2f,.326f,a.brake?0xff361d:0x9c2019,a.brake?lamp:7);
  for(int axle=-1;axle<=1;axle+=2)roadWheel(m,.319f*axle*l,bus?.435f:.358f,w*.455f,s,a.t,close,close&&sq(m.p-camera.eye)<900,k);
 }
 m.part(-l*.5f,.49f,0,.08f,.134f,.48f,0xf2c451);
}
// Compact dot-matrix type, five rows of three.
unsigned displayRows(char c){
 static const unsigned alphabet[]={
  025755,065656,034443,065556,074647,074644,034553,055755,072227,011153,
  055655,044447,057755,057775,025552,065644,025573,065655,034216,072222,
  055552,055552,055775,055255,055222,071247,075557,026227,071747,071317,
  055711,074717,074757,071122,075757,075717
 };
 if(c>='A'&&c<='Z')return alphabet[c-'A'];
 if(c>='0'&&c<='9')return alphabet[c-'0'+26];
 return c==':'?002020:c=='-'?000700:c=='/'?001244:c=='.'?000002:c==39?020000:c=='>'?042124:c=='<'?012421:0;
}
void draw(){
 Coach::begin();
 vehicles=people=0;
 for(int i=firstCar();i<endCars();i++){
  auto& src=seeds[i];auto &a=states[i];
  if(a.hidden)continue;
  V v=a.p-camera.eye;float d=sq(v);
  if((!mapMode&&d>820.f*820.f)||!inView(v,Cars06::bus(src.kind)?8.5f:7.f,d))continue;
  V f=a.dir*float(a.sign);
  Model m{a.p,f,{-f.z,0,f.x},atan2f(-f.z,f.x)};
  m.damage=dents+i;vehicle(m,src,a,d<185*185);
  vehicles++;
 }
 if(mapMode){Live::WorldTraffic::drawRest();Live::WorldTraffic::lamps();}

}
}
