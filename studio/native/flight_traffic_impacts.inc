// Shared fixed-tick contacts, inside Flight. AirPair supplies the same flexed
// probes, gear, cuts and detached bodies used for aircraft/aircraft impacts.
namespace TrafficImpact {
namespace AP=AirPair;
namespace M=Marine;
static AP::Set samples; // simulation thread only, reused per aircraft
struct Pass {
 State& air;
 V prior;
 Attitude pose;
 AP::Bounds bounds;
 bool built=false;
 AP::Bounds tight; // round those groups
 int close[256],closeN=0; // the groups of samples beside the thing being tried
 bool near(V centre,V half){
  if(!Phys::together(centre-(bounds.lo+bounds.hi)*.5f,half+(bounds.hi-bounds.lo)*.5f))return false;
  if(!built){
   samples.build(air,prior,pose);built=true;
   bounds.begin();
   for(int k=0;k<samples.n;k+=8){
    const auto& group=samples.bounds[k>>3];
    bounds.lo=Phys::least(bounds.lo,group.lo);
    bounds.hi=Phys::most(bounds.hi,group.hi);
   }
  }
  AP::Bounds box;box.begin();box.add(centre,half);
  closeN=0;tight.begin();for(int k=0;k<samples.n;k+=8)if(samples.bounds[k>>3].meets(box)&&closeN<256){
   close[closeN++]=k;tight.lo=Phys::least(tight.lo,samples.bounds[k>>3].lo);tight.hi=Phys::most(tight.hi,samples.bounds[k>>3].hi);
  }
  return closeN>0;
 }
 // Use the rounded sphere/box sweep used for building contacts. Keep one
 // earliest approaching sample per target, never one impulse per panel.
 void panel(Contact& hit,V centre,V half,const Phys::Basis& axes,V drift,int zone,U material=4)const{
  AP::Bounds box;box.begin();
  box.add(centre+drift*.5f,axes.extent(half)+Phys::mag(drift)*.5f);
  if(!tight.meets(box))return;
  for(int q=0;q<closeN;q++){
   const int k=close[q];if(!samples.bounds[k>>3].meets(box))continue;
   for(int j=k;j<k+8&&j<samples.n;j++){
    auto& s=samples.samples[j];if(!s.box.meets(box))continue;
    Contact test=hit;
    testBox(test,{s.from,s.path,{},{},s.local,s.r},j,centre,half,axes,drift,material,zone);
    if(test.found&&test.incoming>.32f)hit=test;
   }
  }
 }
 V respond(const Contact& h,float mass,float spentSpeed=-1){
  const auto& s=samples.samples[h.row];
  auto body=AP::properties(air,s,h.normal);
  // Tyres and buoyancy support the vertical load. The other vehicle
  // accepts horizontal momentum, including friction on a roof/deck.
  float inverse=AP::responseAlong(body,h.normal)+mx(0,1-h.normal.y*h.normal.y)/mass;
  float normal=(spentSpeed>=0?spentSpeed:1.07f*h.incoming)/inverse;
  V slide=h.relative+h.normal*h.incoming;
  float drag=mn(.24f*normal,.42f*len(slide)/(1/body.mass+1/mass));
  V impulse=h.normal*normal-norm(slide)*drag;
  float into=spentSpeed>=0?0.f:mn(9.f,h.incoming*(1-h.t)*AP::dt+mn(h.depth,.34f));
  V incoming=air.v;bool wreck=air.crashed;
  AP::apply(air,s,body,impulse,h.normal,h.relative,h.incoming,into*mass/(mass+body.mass),h.resistance);
  if(!wreck&&air.crashed&&!s.part&&!s.body)airFracture(air,h.point,incoming);
  if(h.incoming>4){
   puff({h.point,clamp(.15f+h.incoming*.01f,.18f,1),0xc7b59a,4,limit(slide*.12f+h.normal*2,8)});
   if(h.incoming>13)Audio::cue(Audio::Tear,h.point,clamp(normal*.013f,.18f,1));
  }
  // The strike may have moved the body or severed a panel.
  built=false;bounds=AP::envelope(air,prior);
  return -impulse/mass;
 }
 bool car(int id){
  bool driver=id<0;
  static const Actors::State empty={};
  const auto& a=driver?empty:Actors::states[id];
  if(!driver&&a.hidden)return false;
  V foot=driver?user.eye-V{0,1.132f,0}:a.p;
  U mesh=driver?Road::spec(motorChoice).mesh:Actors::seeds[id].kind;
  const float round=mapMode?mn(10.f,Actors::halfLength(mesh)+1.8f):10.f;
  if(!near(foot+V{0,mapMode?2.f:0.f,0},{round,mapMode?4.f:9.f,round}))return false;
  if(!Actors::kitDimensions(mesh))return false;
  auto& damage=driver?wheelState.panel:Actors::dents[id];
  auto pose=driver?Road::drivePose(foot,user.yaw):Road::parkedPose(foot,a.dir,mesh,damage.missing);
#ifdef LONDON_BOROUGHS
  if(!streetMode&&!driver){
   auto ride=Actors::LondonTraffic::ride(Actors::seeds[id],a,damage);
   pose.pitch=ride.pitch;pose.lean=ride.lean;pose.heave=ride.lift();
   for(int w=0;w<4;w++)pose.wheel[w]=ride.support.offset[w];
  }
#endif
  V v=driver?pose.b.x*user.v+pose.b.z*wheelState.tyres.lateral:
      streetMode?Road::parkedVelocity(a):londonVelocity(a);
  // Coasting cars and the driver have already advanced. Route traffic
  // advances after Flight::step, so its sweep starts at the current pose.
  V drift=v*AP::dt;
  V offset=driver||a.parked?drift:V{};
  int type=Coach::streetType(mesh);
  Contact h={};
  {
   CarCuts::LondonShell owner(type,driver&&!streetMode);
   Coach::Street::Cells::prepare(type);
   auto& shell=driver||streetMode?Coach::Street::live(type):Coach::shells[type];
   // Every core tries some of the car's panels. The first touch of all counts,
   // chosen in the same order whoever found it.
   struct Cell {V p,h;int zone;};static Cell all[4096];static int allN;allN=0;
   for(U mask=shell.available&~damage.missing;mask;mask&=mask-1){
    int zone=__builtin_ctz(mask);
    auto& cells=shell.zone[zone];
    for(int j=0;j<cells.n;j++){
     auto& c=cells[j];const V p=pose.at(c.p,zone)-offset;
     const V reach=pose.b.extent(c.h)+Phys::mag(drift)*.5f,mid=p+drift*.5f;
     if(mid.x+reach.x<tight.lo.x||mid.x-reach.x>tight.hi.x||mid.y+reach.y<tight.lo.y||mid.y-reach.y>tight.hi.y||mid.z+reach.z<tight.lo.z||mid.z-reach.z>tight.hi.z)continue;
     if(allN<4096)all[allN++]={p,c.h,zone};else panel(h,p,c.h,pose.b,drift,zone);
    }
   }
   constexpr int part=24;static Contact best[4096/part+1];static const Pass* self;static Phys::Basis axes;static V going;self=this;axes=pose.b;going=drift;
   parallel((allN+part-1)/part,1,[](int from,int to){for(int k=from;k<to;k++){best[k]={};for(int j=k*part;j<allN&&j<(k+1)*part;j++)self->panel(best[k],all[j].p,all[j].h,axes,going,all[j].zone);}});
   for(int k=0;k<(allN+part-1)/part;k++){const Contact& t=best[k];if(t.found&&(!h.found||t.t<h.t-.001f||t.incoming+mn(t.depth,.5f)>h.incoming+mn(h.depth,.5f)))h=t;}
  }
  if(!h.found)return false;
  V at=h.point+offset-drift*h.t;
  V local=pose.b.back(at-foot);local.y-=pose.rise(local,h.group);
  float mass=Road::mass(mesh)*(driver&&streetMode&&funCarMode?Road::funMass:1.f);
  V change=respond(h,mass);
  float severity=mn(h.incoming*1.25f,len(change)*1.65f);
  change.y=0;V after=limit(v+change,46.f);
  if(driver){
   if(severity>1.4f)Road::hitHull({{{},at},local,h.t,0,0,h.group,false},mn(60,severity));
   Road::transfer(v,after,at-foot);Road::setMotion(after);
  }else{
   if(numEdits<maxEdits()-7&&(severity>1.4f||!damage.count))
    execute({simTick,-100-id,local,-h.normal,clamp(.32f*severity,.1f,10),0,2},true);
   auto& target=Actors::states[id];
   if(streetMode)Road::bump(target,after,dot(cross(at-foot,change),{0,-1,0})*.08f);
   else londonCoast(target,after);
   if(severity>3)Audio::streetCarImpact(at,severity,len(change),4u,mass);
  }
  return true;
 }
 bool ship(int j){
  auto& b=M::fleet.boats[j];auto& d=b.damage;
  if(M::Hull::sunk(d)||(thamesHere()&&j<Thames::first&&Actors::states[Actors::Passage::berth+j].hidden))return false;
  int v=M::vessel(j),kind=M::type(j);
  float boundsRadius=M::Kit::length[kind]+M::Kit::height[kind]+M::Kit::beam[kind]+3;
  if(M::Hull::parted(d))boundsRadius+=boundsRadius+15;
  if(!near(b.m.p,AP::cube(boundsRadius)))return false;
  // Test both surviving sections in their own trimmed and listed frames.
  // A cut, the space between pontoons and empty deck air are not solid.
  M::Hull::Frame frames[]={M::Hull::Frame(d,-100),M::Hull::Frame(d,100)};
  Phys::Basis axes[2];
  for(int k=0;k<2;k++){
   auto& f=frames[k];
   axes[k]={M::xyz(b,f.turn({1,0,0})),M::xyz(b,f.turn({0,1,0})),M::xyz(b,f.turn({0,0,1}))};
  }
  V drift=M::velocity(b)*AP::dt;
  V rotation={0,-b.m.yaw*AP::dt,0};
  Contact h={};
  M::Hull::each(d,v,[&](const M::Hull::Piece& cell){
   int k=M::Hull::parted(d)&&cell.p.x>=d.seam;
   V arm=M::xyz(b,frames[k].at(cell.p));
   panel(h,b.m.p+arm,M::Hull::span(cell),axes[k],drift+cross(rotation,arm),k,cell.mat&255u);
  });
  if(!h.found)return false;
  V site=h.point-b.m.p-drift*h.t;
  V local=M::relative(b,site-cross(rotation,site)*h.t);
  float mass=M::Helm::mass(v);
  const auto& sample=samples.samples[h.row];
  auto body=AP::properties(air,sample,h.normal);
  float inverse=AP::responseAlong(body,h.normal)+mx(0,1-h.normal.y*h.normal.y)/mass;
  Materials::Strike strike(1.f/inverse,h.incoming);
  float thickness=clamp(h.thickness,.04f,3.2f);
  float stock=mx(.05f,h.resistance);
  bool fuselage=!sample.part&&!sample.body;
  float footprint=fuselage?mx(h.r,fleet[air.model].spec.radius):mn(h.r,1.4f);
  float radius=mn(6.f,strike.radius(mx(.18f,footprint),thickness,stock));
  float cost=Materials::perforation(radius,thickness,stock);
  float spentSpeed=-1;
  // Open a passage before resolving the impulse. Each subsequent panel
  // consumes more energy; an intact plate still takes a full contact.
  if(h.incoming>3.f&&radius>.14f&&strike.energy>cost){
   V dir=M::relative(b,norm(h.relative));
   V centre=local+dir*mn(.45f*radius,thickness*.5f);
   float cutRadius=radius/float(Materials::get(h.flags).reach);
   if(cutRadius>.4f)cutRadius=.4f+(cutRadius-.4f)/.64f;
   if(M::cut(j,centre,cutRadius)){
    float removed=M::Hull::skin(d,v).removedWork;
    spentSpeed=strike.loss(mx(cost,removed*Materials::workPerVolume));
    ++air.perforations;
   }
  }
  V dv=respond(h,mass,spentSpeed);
  M::impulse(b,dv);
  // Below the puncture threshold the plate stays intact. Generic
  // vessel crash damage would bypass the material work calculation.
  return true;
 }
};
static void step(const V* previous,const Attitude* pose){
 if(replay)return;
 if(M::enabled())M::sync(simTick);
 for(int i=0;i<totalPlanes();i++){
  auto& a=at(i);if(!a.exists)continue;
  Bind use(a);
  Pass pass={a,previous[i],pose[i],AP::envelope(a,previous[i])};
  bool hit=false;
  if(user.mode==2&&!active())hit=pass.car(-1);
  int end=streetMode?Actors::endCars():Actors::Passage::berth;
  // What stands still beside something lying still has already touched it.
  const bool rests=mapMode&&naps[i].ticks>=20;
  // A wreck that has lost its speed feels for what stands still every other step,
  // and every fourth once it only slides.
  const float pace2=dot(a.v,a.v);const bool slow=mapMode&&a.crashed&&((pace2<900&&(simTick+i)%2)||(pace2<64&&(simTick+i)%4));
  for(int j=Actors::firstCar();j<end;j++){if(rests||slow){auto& s=Actors::states[j];if(ab(s.speed)<(rests?.6f:4.f))continue;}hit|=pass.car(j);}
  if(M::enabled())for(int j=0;j<M::total();j++)hit|=pass.ship(j);
  if(hit&&i>=2&&i<planes)Airline::release(i-2);
 }
}
} // namespace TrafficImpact
