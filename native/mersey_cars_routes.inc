// Live::HavenTraffic. Each driver owns an ordinary street actor and its
// editable shell. State::committed is unused for parking slots in London.
// It marks a driver following a lane until boarding or impact takes over.
// Speed stays longitudinal, cruise lateral and dwell yaw rate, so collision
// resolution, coasting and save snapshots need no traffic-specific format.
namespace HavenTraffic {
using namespace Cars06;
// The short central circuits already run in pairs. Split off four
// drivers from each for Dunley and Langsett without changing vehicle IDs,
// model ownership, or the format of saved street slots.
constexpr int circuits=routeCount+2;
struct Schedule {
 int line[merseySlots],position[merseySlots],size[circuits],slots[circuits][routeCars];
 constexpr Schedule():line{},position{},size{},slots{}{
  for(int slot=merseyModels;slot<merseySlots;slot++){
   int n=slot-merseyModels,i=n/routeCars;
   if(i>=2&&i<=5&&n%routeCars<4)i=routeCount+(i-2)/2;
   line[slot]=i;position[slot]=size[i];slots[i][size[i]++]=slot;
  }
 }
};
constexpr Schedule roster;
struct LanePoint {V p,f;float steering,toTurn,stretch;};
// Parameter spacing on a Catmull-Rom spline is uneven. Tabulate distance
// around each lane once, then sample the cubic itself for smooth headings.
struct MarketLane {
 static constexpr int density=64,steps=density*HighStreet::Haven::Ribbons::marketStops;
 float distance[steps+1];
 LanePoint at(int town,float t) const{
  V v,b;
  float sign=town?-1.f:1.f;
  V p=HighStreet::Haven::Ribbons::market(town,sign*t,&v,&b);
  V f=norm(v)*sign,left={f.z,0,-f.x};
  float curvature=-dot(b,left)/dot(v,v);
  return {merseyOrigin+p+left*2.1f+V{0,.009f,0},f,curvature/(1+2.1f*curvature),100,1};
 }
 float length(int town){
  if(!distance[steps]){
   V last=at(town,0).p;
   for(int i=1;i<=steps;i++){
    V p=at(town,float(i)/density).p;
    distance[i]=distance[i-1]+len(p-last);last=p;
   }
  }
  return distance[steps];
 }
 LanePoint sample(int town,float metres){
  float d=Actors::wrap(metres,length(town));
  int lo=0,hi=steps;
  while(hi-lo>1){
   int mid=(lo+hi)/2;
   if(d<distance[mid])hi=mid;else lo=mid;
  }
  return at(town,(lo+(d-distance[lo])/(distance[hi]-distance[lo]))/density);
 }
};
static MarketLane markets[2];
struct Loop {
 float west,east,north,south;
 int clockwise,town=-1;
 bool express() const{return town<0&&west==east;}
 float turn() const{return express()?4.52f:7.17f+2.10f*clockwise;}
 float width() const{return express()?0:east-west-14.34f;}
 float height() const{return south-north-14.34f;}
 float length() const{return town>=0?markets[town].length(town):2*(width()+height())+6.28318531f*turn();}
};
constexpr Loop routes[]={
 {-420,420,-960,0,1},{-420,420,-960,0,-1},
 {-420,-180,240,720,1},{-420,-180,240,720,-1},
 {180,420,240,720,1},{180,420,240,720,-1},
 {-900,-660,-720,0,1},{660,900,-720,0,1},
 // Retail parade, eastern suburbs and seafront, west docks.
 {-1140,-900,240,720,-1},{420,1140,960,3390,-1},{-1140,-180,1440,3360,-1},
 // Left-turn loops use the nearside lane of the dual carriageway, the
 // middle of a narrow country lane, and the original access roads.
 {-2640,-2105.4f,-2800,-1920,-1},
 {-4020.75f,-2105.4f,0,1920,-1},{2105.4f,4020.75f,0,1920,-1},
 // Express lanes, with turning circles on the paved ends of the road.
 {-2100,-2100,-2700,2820,1},{2100,2100,-2700,2820,1},
 {0,0,0,0,1,0},{0,0,0,0,-1,1}
};
static_assert(sizeof(routes)/sizeof(routes[0])==circuits);
static float travelLimit(int slot){
 if(slot<merseyModels)return 10000.f;
 return mx(10000.f,routes[roster.line[slot]].length()+.01f);
}
// t stays in the original route coordinates in saves. Measure distance
// along the bent lane for speed, following gaps and obstacle probes.
// A chord either side of the axle also keeps the wheels tangent to the
// road through the transition between straight and curved sections.
static LanePoint align(V p,V f,float turn,float toTurn,float lane=2.1f){
 using HighStreet::Haven::roadPoint;
 // Offset from the transformed centre line in metres. Mapping the
 // actor position directly would squeeze opposing lanes together where
 // the urban streets converge or the ground plan is sheared.
 V spine=p+V{-f.z,0,f.x}*lane;
 V centre=roadPoint(spine),rear=roadPoint(spine-f*2),front=roadPoint(spine+f*2);
 V tangent=(front-rear)*.25f;
 float stretch=len(tangent);
 if(stretch<.01f){stretch=1;tangent=f;}
 V dir=tangent/stretch,left={dir.z,0,-dir.x};
 V bend=(front-centre)+(rear-centre);
 float curvature=-dot(bend,left)/(4*stretch*stretch);
 // A turn in the original path contributes its projected curvature in
 // addition to the bend of the street. The parallel inside lane travels
 // a shorter arc than the outside lane at the same junction.
 if(turn){
  float radius=1/turn-lane;
  float width=dot(roadPoint(p)-centre,left)/lane;
  curvature+=width/(radius*stretch*stretch);
  stretch*=1-turn*lane;
 }
 float arc=mx(.25f,1+lane*curvature);
 stretch*=arc;
 return {merseyOrigin+centre+left*lane,dir,curvature/arc,toTurn*stretch,stretch};
}
// Tangent arcs on shared centres preserve left-hand running through each
// corner. Distance along the path is in metres, including both arc lengths.
static LanePoint sample(const Loop& road,float metres){
 if(road.town>=0)return markets[road.town].sample(road.town,metres);
 float r=road.turn(),arc=r*1.570796327f,t=Actors::wrap(metres*road.clockwise,road.length());
 V p={road.west+(road.express()?0:7.17f),.009f,road.north+(road.express()?7.17f-r:-2.10f*road.clockwise)};
 V f={1,0,0};
 for(int leg=0;leg<4;leg++){
  float run=(leg&1)?road.height():road.width();
  if(t<run){
   V q=p+f*t;
   if(road.express()){
    // Use the inner lane except where a wider arc is needed to turn.
    float side=leg==1?1.f:-1.f;
    float u=clamp(mn(t,run-t)/24.f,0,1);
    q.x=road.west+side*(r-(r-2.5f)*u*u*(3-2*u));
    f.x=side*(t<run*.5f?-1.f:1.f)*(r-2.5f)*6*u*(1-u)/24.f;
    f=norm(f);
   }
   // The high street alone has kerb parking. Ease in before the first
   // bay, keeping long buses on the outside of opposing turns.
   if(leg==2&&road.south==0&&road.west==-420){
    float u=clamp((ab(q.x)-399.f)/13.83f,0,1);
    q.z=road.clockwise*(1.36f+.74f*u*u*(3-2*u));
    f.z=-road.clockwise*(q.x<0?-1:1)*.74f*6*u*(1-u)/13.83f;
    f=norm(f);
   }
   return align(q,f*float(road.clockwise),0,road.clockwise>0?run-t:t);
  }
  t-=run;p+=f*run;V side={-f.z,0,f.x};
  if(t<arc||leg==3){
   float angle=t/r,s=sinf(angle),c=cosf(angle);
   return align(p+f*(r*s)+side*(r*(1-c)),(f*c+side*s)*float(road.clockwise),road.clockwise/r,0);
  }
  t-=arc;p+=(f+side)*r;f=side;
 }
 return {};
}
static float cruise(U kind,int slot){
 int d=design(kind);
 int line=roster.line[slot];
 if(line>=routeCount)return d==Bicycle?5.95f:8.1f+.56f*((slot*7)%5);
 if(routes[line].express())return 24.5f+.71f*((slot*7)%5);
 if(line==12||line==13)return d==Caravan?7.4f:d==Tractor?8.3f:12.f+slot%4;
 return d==Bicycle?6.2f:bus(kind)?10.7f:11.52f+.57f*float((slot*7)%5);
}
static void place(int slot,Actors::State& a){
 a={};a.parked=true;a.sign=1;
 if(slot<merseyModels){
  // Group cars along kerbs away from corners and crossings. The first
  // hatch is within sight on the high street beside the initial spawn.
  struct Bay {float x,z;int facing;};
  constexpr Bay bay[]={
   {-358,0,1},{-331,0,1},{-276,0,1},{-251,0,1},{-226,0,1},
   {-396,0,-1},{-348,0,-1},{-313,0,-1},{-270,-240,-1},{-236,-240,-1},{-205,-240,-1},
   {206,0,1},{247,-240,1},{274,-240,1},{264,0,1},{340,0,1},{371,0,1},{389,0,1},
   {215,0,-1},{222,-240,-1},{302,-240,-1},{334,-240,-1},{365,-240,-1},
   {-254,-240,1},{-225,-240,1},{-341,-240,1},{-320,-240,1},{-301,-240,1}
  };
  static_assert(sizeof(bay)/sizeof(*bay)==merseyModels);
  auto& b=bay[slot];float kerb=b.z==0?3.805f:3.615f;
  auto parked=align({b.x,.009f,b.z-b.facing*kerb},{float(b.facing),0,0},0,0,kerb);
  a.p=parked.p;a.dir=parked.f;return;
 }
 int line=roster.line[slot];
 auto& loop=routes[line];
 a.t=(roster.position[slot]+.17f+.11f*(line%5))*loop.length()/roster.size[line];
 auto sampleNow=sample(loop,a.t);
 a.p=sampleNow.p;a.dir=sampleNow.f;
 a.committed=a.moving=true;a.speed=cruise(merseyFirst+slot,slot);
}
// Check the next section of carriageway for an unsupported deck, fallen
// masonry or wreckage. Time-slice the probes away from the two cameras.
static bool blocked(V p,V f,float h,float w){
 V ahead=p+f*1.15f;
 if(floorY(ahead+V{0,.27f,0},.68f)<ahead.y-.19f)return true;
 V half={ab(f.x)*1.12f+ab(f.z)*w,h*.5f-.154f,ab(f.z)*1.12f+ab(f.x)*w};
 V c=ahead+V{0,.27f+half.y,0};
 return overlap(c,half);
}
static void step(float dt){
 using namespace Actors;
 // Keep the collision set independent of the number of live routes. Lane
 // followers cannot pass one another. Parked or struck vehicles have no
 // lane guarantee and remain obstacles to every approaching driver.
 int parked[merseySlots],count=0;
 for(int i=nRoad;i<nRoad+streetCars;i++){
  auto& a=states[i];
  if(!a.hidden&&!a.committed&&!(dents[i].missing&(1u<<Coach::Street::Floor)))parked[count++]=i;
 }
 for(int slot=merseyModels;slot<streetCars;slot++){
  int id=nRoad+slot;
  auto& a=states[id];if(!a.committed||a.hidden)continue;
  auto& d=dents[id];U k=seeds[id].kind;
  if(d.disabled||d.drop>0||d.missing||d.fire>0){
   a.committed=false;a.brake=true;a.check=0;continue;
  }
  int route=roster.line[slot],drivers=roster.size[route];
  auto& road=HavenTraffic::routes[route];
  auto line=sample(road,a.t);
  auto& car=Coach::Street::plan(k);
  float target=mn(cruise(k,slot),__builtin_sqrtf(23.f+6.9f*line.toTurn));
  float gap=100.f;
  V side={-a.dir.z,0,a.dir.x};
  auto obstacle=[&](V q,V f,float l,float w){
   V rel=q-a.p;float ahead=dot(rel,a.dir);
   if(ahead<=0||ahead>41||ab(rel.y)>car.roof+1.83f)return;
   float across=ab(dot(rel,side)),parallel=ab(dot(a.dir,f)),cross=ab(dot(side,f));
   if(across>=car.w+parallel*w+cross*l+.126f)return;
   gap=mn(gap,ahead-car.l-parallel*l-cross*w);
  };
  int index=roster.position[slot];
  for(int ahead=1;ahead<drivers;ahead++){
   int j=nRoad+roster.slots[route][(index+ahead)%drivers];
   auto& next=states[j];if(!next.committed||next.hidden)continue;
   auto& t=Coach::Street::plan(seeds[j].kind);
   // Measure the gap between the facing hulls, not in the undeformed
   // survey coordinates. The other half of a motorway turning circle
   // can be physically close even while receding in the opposite lane.
   if(wrap(next.t-a.t,road.length())<96&&dot(next.dir,a.dir)>-.5f){
    V delta=next.p-a.p;float distance=len(delta);
    V axis=distance>.001f?delta/distance:a.dir;
    auto extent=[&](V f,float l,float w){
     return ab(dot(f,axis))*l+ab(f.z*axis.x-f.x*axis.z)*w;
    };
    gap=mn(gap,distance-extent(a.dir,car.l,car.w)-extent(next.dir,t.l,t.w));
   }
   break;
  }
  for(int n=0;n<count;n++){
   int j=parked[n];auto& other=states[j];
   if(sq(other.p-a.p)>42*42)continue;
   auto& t=Coach::Street::plan(seeds[j].kind);
   obstacle(other.p,other.dir,t.l,t.w);
  }
  if(user.mode==2){
   auto& driver=Coach::Street::plan(Road::spec(motorChoice).mesh);
   obstacle(user.eye-V{0,1.12f,0},forward(user.yaw),driver.l,driver.w);
  }else if(user.mode==1)obstacle(user.eye-V{0,1.65f,0},a.dir,.39f,.38f);
  if(secondView)obstacle(Actors::guest-V{0,1.65f,0},a.dir,.39f,.38f);
  if((simTick+slot)%8==0){
   float ahead=car.l+.22f+mn(2.1f,a.speed*.155f);
   auto front=sample(road,a.t+ahead/line.stretch);
   if(blocked(front.p,front.f,car.roof,car.w*.82f))a.hold=clockTime+.32f;
  }
  if(a.hold>clockTime)target=0;
  if(gap<36)target=mn(target,__builtin_sqrtf(mx(0,9.1f*(gap-1.27f))));
  float speed=Road::approach(a.speed,target,dt*(a.speed>target?5.16f:bus(k)?1.85f:3.15f));
  if(a.hold>clockTime)speed=mn(speed,mx(0,a.speed-dt*25));
  speed=mn(speed,mx(0,(gap-.33f)/dt));
  a.brake=speed<a.speed-.002f||speed<.17f;a.moving=speed>.031f;
  a.speed=speed;a.t=wrap(a.t+speed*dt/line.stretch,road.length());
  auto dest=sample(road,a.t);
  a.stride+=speed*dt;a.p=dest.p;a.dir=dest.f;
  a.check=atan2f((car.front+car.rear)*dest.steering,1.f);
 }
}
}
