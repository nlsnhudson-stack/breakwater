// The original Skipton bake keeps movement and planting outside its block
// file. Leave those rows and save identities intact. Positions use cm,
// times and road/pavement elevations use ms and mm respectively.
namespace SkiptonLife {
struct Walker {uint16_t seed,speed,phase;};
struct Footpath {int x,z;uint16_t radius,height,first,count,person,people;};
struct Stop {int x,z,walk,wait,pause;};
struct RoadLoop {uint16_t first,count,cars,serial,offset;};
struct LanePoint {int x,z,time,travel;};
struct Bay {int x,z;int16_t y,yaw;U colour;B type;};
struct Grove {int16_t x,z;uint16_t first,count;};
struct Sapling {int16_t x,z,y;B scale,variation;};
struct Crown {B first,count;};
struct Branch {int8_t x,y,z,w,h,d;U rgb,material;};
#include "skipton_life_data.inc"
static V location(int x,int z,float y){return {x*.01f,y,z*.01f};}
static float phase(double t,double period){
 return float(t-period*int(t/period));
}

// Walk the outward and return journey without expanding the shared route
// twice. Reflect around the midpoint of the final pause. Each person's
// walking pace changes the duration of travel but never their dwell times.
static void pavement(double seconds){
 int occupied=0;
 static V positions[sizeof(residents)/sizeof(*residents)];
 for(auto& path:paths){
  V centre=skiptonOrigin+location(path.x,path.z,path.height*.001f);
  if(Actors::sq(centre-camera.eye)>(path.radius+140.f)*(path.radius+140.f))continue;
  const auto* nodes=stops+path.first;
  const Stop& end=nodes[path.count-1];
  for(int j=0;j<path.people;j++){
   auto& person=residents[path.person+j];
   auto arrival=[&](const Stop& a){return a.walk*(10000.f/person.speed)+a.wait;};
   float finish=arrival(end),period=2*finish+end.pause-nodes[0].pause;
   float t=phase(seconds*1000+person.phase*(period/65536.),period);
   bool reverse=t>=finish+end.pause;
   if(reverse)t=2*finish+end.pause-t;
   int i=0,hi=path.count-1;
   while(i+1<hi){
    int mid=(i+hi)/2;
    if(t<arrival(nodes[mid]))hi=mid;else i=mid;
   }
   const Stop& a=nodes[i];const Stop& b=nodes[hi];
   const float start=arrival(a)+a.pause,stop=arrival(b);
   const float u=clamp((t-start)/mx(.01f,stop-start),0,1);
   V delta=location(b.x-a.x,b.z-a.z,0);
   V f=norm(delta)*(reverse?-1.f:1.f),r={-f.z,0,f.x};
   V p=skiptonOrigin+location(a.x,a.z,path.height*.001f)+delta*u-r*.145f;
   V to=p-camera.eye;float sq=dot(to,to);
   if(sq>138*138||sq<.79f*.79f||!inView(to,2,sq))continue;
   bool clear=true;
   for(int k=0;k<occupied;k++)if(Actors::sq(positions[k]-p)<.42f*.42f){clear=false;break;}
   if(!clear)continue;
   if(sq<82*82&&!StreetLife::clear(p))continue;
   positions[occupied++]=p;
   Actors::State state={};state.p=p;state.dir=f;state.moving=t>start&&t<stop;
   state.stride=(a.walk+(b.walk-a.walk)*u)*.0571f*(reverse?-1.f:1.f);
   Actors::Model model={p,f,r,atan2f(-f.z,f.x)};
   Actors::walkModel(model,{0,4,0,Phys::mix(person.seed),0},state,sq<65*65);
   ++Actors::people;
  }
 }
}
struct Pose {V p,f;float travel,speed,steer;};
static Pose sample(const RoadLoop& road,int car,double seconds){
 auto* key=samples+road.first;
 auto& end=key[road.count-1];
 double gap=double(end.time)/road.cars;
 double time=seconds*1000+gap*car+road.offset;
 auto at=[&](double tick,float* metres=nullptr){
  float t=phase(tick,end.time);
  int i=0,hi=road.count-1;
  while(i+1<hi){
   int mid=(i+hi)/2;
   if(t<key[mid].time)hi=mid;else i=mid;
  }
  auto& a=key[i];auto& b=key[hi];
  float u=(t-a.time)/(b.time-a.time);
  if(metres)*metres=(a.travel+(b.travel-a.travel)*u)*.01f;
  return location(a.x,a.z,.049f)+location(b.x-a.x,b.z-a.z,0)*u;
 };
 float travel=0;
 V p=at(time,&travel),before=at(time-195),after=at(time+195);
 V f=norm(after-before),u=norm(p-before),v=norm(after-p);
 float speed=len(after-before)/.39f;
 float steer=clamp((v.z*u.x-v.x*u.z)*14.f/mx(speed,1),-.58f,.58f);
 return {p+skiptonOrigin,f,travel,speed,steer};
}
// Use the instanced London meshes with their three distance tiers. These
// are the original route decorations and never occupy drivable street IDs.
static bool vehicle(V p,V f,int type,U colour,float travel,float turn,bool parked,bool brake){
 V to=p-camera.eye;float sq=dot(to,to);
 if(sq>315*315||!inView(to,type==3?7:4,sq))return false;
 Coach::Instance car={p,f.x,f.z,float(colour),turn,0,0,float(brake),float(parked)};
 for(float& wheel:car.paths)wheel=travel;
 car.pad[1]=Coach::bay06(type);car.pad[2]=Coach::belt06(type);
 Coach::cars[type].batch[sq<26*26?0:sq<56*56?1:2].add(car);
 ++Coach::submittedCars;++Actors::vehicles;
 return true;
}
static int traffic(double seconds){
 constexpr U palette[]={0x284565,0x94372c,0x403748,0x424b52,0xf2f2ee,0x668589,0x596f93,
                        0x264962,0x742b32,0x37645d,0x525560,0x65222a,0xd4d3d3,0x214656};
 constexpr int types[]={0,1,2,6,1,0,4,5,2,0,6,1};
 int moving=0;
 for(auto& road:roads)for(int i=0;i<road.cars;i++){
  Pose pose=sample(road,i,seconds);
  U id=Phys::mix(2717u+road.serial+i);
  int type=types[id%12];
  U colour=type==4?0xd4d3d3:palette[(id>>8)%14];
  if(vehicle(pose.p,pose.f,type,colour,pose.travel,pose.steer,false,pose.speed<4))++moving;
 }
 for(auto& bay:bays){
  V p=skiptonOrigin+location(bay.x,bay.z,bay.y*.001f);
  if(Actors::sq(p-camera.eye)>315*315)continue;
  float yaw=bay.yaw*.0001f;
  vehicle(p,{sinf(yaw),0,cosf(yaw)},bay.type,bay.colour,0,0,true,false);
 }
 return moving;
}
static void woodland(float seconds){
 if(!Terrain::header)return;
 V eye=camera.eye-skiptonOrigin;
 int prior=submitted+Terrain::sprays[0].n+Terrain::sprays[1].n+Terrain::sprays[2].n;
 for(auto& grove:groves){
  float dx=grove.x-eye.x,dz=grove.z-eye.z;
  if(dx*dx+dz*dz>741*741)continue;
  V base=skiptonOrigin+V{float(grove.x),0,float(grove.z)};
  for(int j=0;j<grove.count;j++){
   U i=grove.first+j;
   auto& a=trees[i];float s=a.scale*.01f;
   Terrain::Tree tree={base+location(a.x,a.z,a.y*.01f),s,a.variation&7u,U(a.variation)>>3u};
   float sq=Terrain::treeDist(camera.eye,tree),near=Terrain::range(tree);
   if(sq>650*650||!inView(tree.p+V{0,4*s,0}-camera.eye,7*s,sq))continue;
   if(sq<near*near&&tree.kit<Terrain::header->kits){
    Terrain::drawTree(tree,seconds,i,-1);
    continue;
   }
   auto& crown=crowns[tree.kit];
   constexpr float cs[]={1,0,-1,0},sn[]={0,1,0,-1};
   float c=cs[tree.turn],t=sn[tree.turn];
   for(int k=0;k<crown.count;k++){
    auto& b=branches[crown.first+k];
    V p=tree.p+V{c*b.x+t*b.z,float(b.y),c*b.z-t*b.x}*(.125f*s);
    emit({p,V{float(b.w),float(b.h),float(b.d)}*(.0625f*s),b.rgb,b.material,1.570796327f*tree.turn,0});
   }
  }
 }
 Terrain::detailRows+=submitted+Terrain::sprays[0].n+Terrain::sprays[1].n+Terrain::sprays[2].n-prior;
}
static void draw(){
 if(!skiptonMode)return;
 double seconds=simTick/60.;
 woodland(float(seconds));pavement(seconds);int moving=traffic(seconds);
 static bool reported=false;
 if(isTest&&!reported){
  logline("SKIPTON LIFE visible residents=%d vehicles=%d moving=%d close_trees=%d",Actors::people,Actors::vehicles,moving,Terrain::nearbyTrees);
  reported=true;
 }
}
}
