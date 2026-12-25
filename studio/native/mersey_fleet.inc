// One fleet owns ship traffic, the helm, moving interiors and flood damage.
// Included in Live after ray and service controls, before the edit dispatcher.
namespace Thames {
// Berths have no road-traffic IDs. Keep the original Passage array
// untouched so every saved car, ship and rail actor retains its identity.
constexpr int first=Actors::Passage::nShips;
struct Berth {int vessel;float x,z;};
constexpr Berth quay[]={
 {first+2,4900,-76},     // trawler, north bank
 {first+1,4700,70.75f}, // cargo, south bank
 {first,4610,-65}       // liner, north bank
};
// Slots below sailing are the two original save layouts (66 and 69).
// The new slots are marine-only, never indices into the actor tape.
constexpr int sailing=first+int(sizeof(quay)/sizeof(quay[0]));
struct Crossing {int vessel,route,position;};
constexpr Crossing crossings[]={
 {first+3,0,0},{first+3,1,0}, // SS Meridian, offshore and inward bound
 {first,0,1},{first+1,0,2},   // cruise and cargo offshore
 {first+1,1,1},{first,1,2}    // cargo and cruise at the river mouth
};
constexpr int count=sailing+int(sizeof(crossings)/sizeof(crossings[0]));
static Actors::Helm::Motion scheduled(int j,int tick);
static void publish();
}
namespace Marine {
namespace Lines=HighStreet::Haven::Lines;
namespace Kit=Actors::MarineKit;
namespace Helm=Actors::Helm;
namespace Hull=Actors::Hull;
#include "mersey_on_deck.inc"
constexpr int count=Lines::boats+4;
constexpr int capacity=count>Thames::count?count:Thames::count;
static_assert(capacity<=80,"marine hit IDs must precede car IDs");
static bool enabled(){return merseyMode||afloat();}
static int total(){return mapMode?int(World::water.ships):merseyMode?count:Thames::count;}
static const char* names[17]={"Open launch","Motor cruiser","River clipper","Tour boat","Harbour tug","Freight barge","Cruise liner","Cargo ship","Fishing trawler"};
static int vessel(int j){
 // A Studio map names the sort of ship. Take a different hull of that sort
 // each time where the river has more than one.
 if(mapMode){
  static signed char known[capacity];if(known[j])return known[j]-1;
  const U kind=World::ships[j].kind;int v=Kit::first+int(kind)-6; // from ten up, the ships drawn in Studio
  if(kind<6){int n=0;for(int k=0;k<Thames::first;k++)n+=Actors::Passage::boats[k].type==kind;if(!n)fail("Map ship kind");int want=j%n;for(int k=0;k<Thames::first;k++)if(Actors::Passage::boats[k].type==kind&&!want--){v=k;break;}}
  known[j]=(signed char)(v+1);return v;
 }
 if(!merseyMode){
  if(j<Thames::first)return j;
  if(j<Thames::sailing)return Thames::quay[j-Thames::first].vessel;
  static_assert(Kit::oceanCount>=4,"London crossings require the classic liner");
  return Thames::crossings[j-Thames::sailing].vessel;
 }
 return (j==21||j==24)?Kit::first+2:j<Lines::boats?Lines::vessel(j):Kit::first+(j>=Lines::boats+2);
}
static int type(int j){return Kit::craft(vessel(j)).type;}
struct Boat {
 Helm::Motion m;
 Hull::Damage damage;
 int freeHull,delay;
 Hull::Cabin::Water cabins;
};
// A ship as it was saved while the list of cuts held no more than 112 and no
// hull had more than six compartments.
struct OldBoat {
 Helm::Motion m;
 struct {Hull::Cut cuts[112];U count;float crack[7],water[6],list,trim,depth,rollRate,trimRate,down,engine;U gone;Hull::Section end[2];float strain,seam,age,bias,hinge;U prior;} damage;
 int freeHull,delay;
 Hull::Cabin::Water cabins;
 void renew(Boat& b,int v)const{
  b.m=m;b.freeHull=freeHull;b.delay=delay;b.damage={};b.cabins=cabins;
  // The ships drawn in Studio are new designs, so an older one's holes and
  // rooms would be in the wrong places. They come back sound.
  if(Kit::own(v)){b.cabins={};return;}
  auto& q=b.damage;auto& o=damage;memcpy(q.cuts,o.cuts,sizeof o.cuts);q.count=o.count;memcpy(q.crack,o.crack,sizeof o.crack);memcpy(q.water,o.water,sizeof o.water);
  q.list=o.list;q.trim=o.trim;q.depth=o.depth;q.rollRate=o.rollRate;q.trimRate=o.trimRate;q.down=o.down;q.engine=o.engine;q.gone=o.gone;q.end[0]=o.end[0];q.end[1]=o.end[1];
  q.strain=o.strain;q.seam=o.seam;q.age=o.age;q.bias=o.bias;q.hinge=o.hinge;q.prior=o.prior;
 }
};
struct Seat {
 int driver,inside;
 Walker walk;
 float offset,pitch;
};
struct Fleet {Seat seat;Boat boats[capacity];};
static Fleet fleet,checkpoint;
struct SleepState {int ticks,quiet;bool sleeping;float bed;U cuts;};
static SleepState sleepState[capacity];
static float late[capacity],held[capacity]; // see giveWay
// The gone flag retires steering, shipping traffic and wakes. Keep the
// cut geometry in its final pose for a diver without creating a new hull.
static bool wreck(int j){
 if(!enabled()||U(j)>=U(total()))return false;
 auto& b=fleet.boats[j];
 return b.freeHull&&Hull::sunk(b.damage)&&b.damage.count;
}
static float reach(int j){
 auto& d=fleet.boats[j].damage;
 float extra=Hull::parted(d)?mx(ab(d.end[0].draft),ab(d.end[1].draft))+ab(d.seam)+ab(d.hinge)+d.strain:ab(d.depth);
 return Kit::length[type(j)]+Kit::height[type(j)]+extra+6.f;
}
static int stamp=-1;
static float throttle,rudder;
static float entering[capacity];
static bool brake;
static int pilot(){return fleet.seat.driver-1;}
static bool active(){return enabled()&&fleet.seat.driver;}
static bool relevant(){
 if(!enabled())return false;
 for(auto& b:fleet.boats)if(b.freeHull||b.damage.count)return true;
 return false;
}
static void release(){OnDeck::motion[0]={};fleet.seat={};throttle=rudder=0;brake=false;}
// London and Kingshaven use different lane IDs. Store the inactive
// fleet while travelling so no wreck or driver crosses a map boundary.
static Fleet inactive;
static bool inHaven;
static void region(bool haven){
 if(inHaven==haven)return;
 release();Fleet previous=fleet;fleet=inactive;inactive=previous;
 inHaven=haven;stamp=-1;Hull::clear();memset(sleepState,0,sizeof sleepState);
}
static void reset(){
 release();
 // The non-marine maps borrow London's storage without owning it.
 if(enabled())fleet={};
 stamp=-1;Hull::clear();memset(sleepState,0,sizeof sleepState);
 for(int j=0;j<capacity;j++)late[j]=held[j]=0;
}
// How long a ship has waited for something lying in its way, in ticks, and how
// far it is slowed down at present. Nobody runs a stopped or sinking boat down.
// A ship on a Studio map: at its mooring, or somewhere along its round trip.
static Helm::Motion sailing(int j,int tick){
 const auto& s=World::ships[j];int v=vessel(j);
 float lag=Helm::hulls[type(j)].lag,phase=Actors::wrap((tick/60.f)*(1.42f-.25f*lag),Helm::tau),y=Helm::waterline()+.06f*sinf(phase+v);
 if(s.route<0)return {streetOrigin+V{s.x,y,s.z},norm(V{s.dx,0,s.dz}),0,0,0,phase};
 const auto& r=World::routes[s.route];const V* p=World::courses+r.first;const int n=int(r.count);
 // Whole laps are taken off in ticks, so a long session loses no precision.
 const int lap=mx(1,int(r.length/s.speed*60));const float speed=r.length*60/lap;
 auto at=[&](float d){d=Actors::wrap(d,r.length);int i=int(clamp(d/r.length*(n-1),0,float(n-2)));while(i&&p[i].y>d)--i;while(i<n-2&&p[i+1].y<=d)++i;float t=(d-p[i].y)/mx(.001f,p[i+1].y-p[i].y);V q=p[i]+(p[i+1]-p[i])*t;q.y=0;return q;};
 const float d=s.offset+speed*(tick%lap-late[j])/60.f;V a=at(d-4),b=at(d+4),c=at(d);const V f=norm(b-a),g=norm(at(d+6)-at(d+2)),h=norm(at(d-2)-at(d-6));
 return {streetOrigin+c+V{0,y,0},f,speed*(1-held[j]),0,(h.x*g.z-h.z*g.x)*speed*(1-held[j])/8,phase};
}
static Helm::Motion scheduled(int j,int tick){
 if(mapMode)return sailing(j,tick);
 if(!merseyMode)return Thames::scheduled(j,tick);
 float t=tick/60.f;
 if(j<Lines::boats){
  auto a=Lines::ship(j,t);
  return {a.p+merseyOrigin,a.dir,Lines::shipSpeed(j)};
 }
 // Separate offshore lanes. Arc lengths include the semicircular turns.
 int k=j-Lines::boats;
 constexpr float r=208,leg=3600,half=leg+Lines::pi*r;
 float speed=k<2?9.7f:6.55f;
 float s=Lines::phase(speed*t+((k&1)?half:0)+(k<2?3270.f:330.f),half*2);
 float sign=1;if(s>=half){s-=half;sign=-1;}
 float a=(s-leg)/r;
 V p=s<leg?V{s-leg*.5f,0,-r}:V{leg*.5f+r*sinf(a),0,-r*cosf(a)};
 V f=s<leg?V{1,0,0}:V{cosf(a),0,sinf(a)};
 return {merseyOrigin+V{k<2?-2250.f:2250.f,-1.19f+.036f*sinf(t*.92f+j),4730}+p*sign,f*sign,speed};
}
static void giveWay(){
 for(int j=0;j<total();j++){
  auto& a=fleet.boats[j];const auto& s=World::ships[j];if(a.freeHull||s.route<0){held[j]=0;continue;}
  const float l=Kit::length[type(j)],w=Kit::beam[type(j)];bool stop=false;
  for(int k=0;k<total()&&!stop;k++){
   auto& b=fleet.boats[k];if(k==j||wreck(k)||(!b.freeHull&&World::ships[k].route<0))continue;
   const V d=b.m.p-a.m.p;const float room=l+Kit::length[type(k)]+16+s.speed*4,ahead=dot(d,a.m.dir);if(ahead<=0||ahead>room)continue;
   // One that sails the other way on its own side is no hindrance.
   if(!b.freeHull&&dot(a.m.dir,b.m.dir)<.3f)continue;
   const float across=ab(dot(Helm::right(a.m.dir),d)),turned=ab(dot(Helm::right(a.m.dir),b.m.dir));
   stop=across<w+Kit::beam[type(k)]+turned*Kit::length[type(k)]+2;
  }
  held[j]=clamp(held[j]+(stop?1.f:-1.f)/150,0,1);late[j]+=held[j];
  const float lap=mx(1.f,float(int(World::routes[s.route].length/s.speed*60)));if(late[j]>lap)late[j]-=lap;
 }
}
static void sync(int tick){
 if(stamp==tick)return;
 for(int j=0;j<total();j++)if(!fleet.boats[j].freeHull)fleet.boats[j].m=scheduled(j,tick);
 stamp=tick;
}
static V xyz(const Boat& b,V p){return b.m.dir*p.x+V{0,p.y,0}+Helm::right(b.m.dir)*p.z;}
static V relative(const Boat& b,V d){return {dot(b.m.dir,d),d.y,dot(Helm::right(b.m.dir),d)};}
// Use the same tilted plane as the rendered hold for the eye, feet,
// floaters and swimmers. An empty hold below sea level still contains air.
static float waterAt(int j,V p){
 auto& b=fleet.boats[j];auto& d=b.damage;
 float surface;Hull::interiorWater(d,vessel(j),&b.cabins,p,b.m.p.y,surface);
 return surface;
}
static V at(const Boat& b,V panel){return b.m.p+xyz(b,Hull::place(b.damage,panel));}
static Actors::Model model(const Boat& b){
 V f=b.m.dir;return {b.m.p,f,Helm::right(f),atan2f(-f.z,f.x)};
}
static void draw(){
 sync(simTick);
 Hull::drawBed();
 Hull::Flotsam::draw();Hull::Wreckage::draw();
 // Passage craft use the actor density loop. Keep the big ships visible
 // across the full offshore run, including the approach from the quays.
 for(int j=!thamesHere()||camera.eye.y<Helm::waterline()?0:Thames::first;j<total();j++){
  auto& b=fleet.boats[j];
  if(Hull::sunk(b.damage)){
   if(!wreck(j)||camera.eye.y>Helm::waterline()+.5f||dot(b.m.p-camera.eye,b.m.p-camera.eye)>280*280)continue;
   Hull::draw(b.damage,vessel(j),model(b),dot(b.m.p-camera.eye,b.m.p-camera.eye),0,true,&b.cabins);
   continue;
  }
  if(thamesHere()&&j<Thames::first)continue;
  V p=b.m.p;float d=dot(p-camera.eye,p-camera.eye);
  float range=mapMode?(OnDeck::ocean(vessel(j))?4400.f:1500.f):!merseyMode&&j>=Thames::sailing?4400.f:3100.f;
  if(d>range*range||!inView(p-camera.eye,reach(j)+6,d))continue;
  Hull::draw(b.damage,vessel(j),model(b),d,b.m.speed,false,&b.cabins);++Actors::vehicles;
 }
}
// Small negative hit IDs never overlap cars, structure owners or terrain.
static int tag(int j){return -20-j;}
static bool tagged(int row){return row<=-20&&row> -20-total();}
static int slot(int row){return -20-row;}
static int trace(V o,V d,float& limit,V& normal,bool ignoreDriver=false){
 if(!enabled())return -1;
 sync(simTick);
 int nearest=-1;
 for(int j=0;j<total();j++){
  if(ignoreDriver&&j==pilot())continue;
  auto& b=fleet.boats[j];bool settled=Hull::sunk(b.damage);
  if(settled&&(!wreck(j)||o.y>Helm::waterline()+.65f))continue;
  V delta=o-b.m.p;
  float extent=reach(j);
  V near=delta+d*clamp(-dot(delta,d),0,limit);
  if(dot(near,near)>extent*extent)continue;
  V n;
  Hull::Cabin::panels(b.cabins,vessel(j),[&](int,V p,V h,bool,int){
   Hull::Frame f(b.damage,p.x);
   if(rayBox(f.from(relative(b,delta)),f.undo(relative(b,d)),p,h,limit,n)){
    normal=xyz(b,f.turn(n));nearest=j;
   }
  });
  if(Hull::probe(b.damage,vessel(j),relative(b,delta),relative(b,d),limit,n,settled)){
   normal=xyz(b,n);nearest=j;
  }
 }
 return nearest;
}
static bool cut(int j,V q,float radius){
 if(!enabled()||replay||U(j)>=U(total()))return false;
 auto& b=fleet.boats[j];int v=vessel(j);
 sleepState[j]={};
 bool door=Hull::Cabin::breakDoor(b.cabins,v,Hull::local(b.damage,q),radius);
 if(!Hull::hit(b.damage,v,q,radius,wreck(j))){
  if(door){b.freeHull=1;++toolHits;Audio::marineHit(b.m.p+xyz(b,q),.32f,Helm::mass(v));}
  return door;
 }
 b.freeHull=1;Hull::shed(b.damage,v,model(b),b.m.speed,&b.cabins);
 Audio::marineHit(b.m.p+xyz(b,q),clamp(radius*.21f,.21f,1.f),Helm::mass(v));
 ++toolHits;
 return true;
}
static bool hit(int row,V p,float radius){
 if(!tagged(row)||!enabled())return false;
 int j=slot(row);auto& b=fleet.boats[j];
 return cut(j,relative(b,p-b.m.p),radius);
}
static void blast(V p,float radius){
 if(!enabled()||replay||radius<.5f)return;
 sync(simTick);
 for(int j=0;j<total();j++){
  auto& b=fleet.boats[j];V d=p-b.m.p;
  if(len(d)<reach(j)+radius)
   cut(j,relative(b,d),radius);
 }
}
static V velocity(const Boat& b){return b.m.dir*b.m.speed+Helm::right(b.m.dir)*b.m.sway;}
static void impulse(Boat& b,V dv){
 b.m.speed=clamp(b.m.speed+dot(dv,b.m.dir),-39,39);
 b.m.sway=clamp(b.m.sway+dot(dv,Helm::right(b.m.dir)),-16,16);
 b.m.yaw*=.6f;b.freeHull=1;
}
static void crash(int j,V local,float speed){
 auto& b=fleet.boats[j];
 if(speed<2.4f||b.delay>0)return;
 b.delay=20;
 float half=Kit::length[type(j)],beam=Kit::beam[type(j)];
 // Keep the actual height and location of a panel strike. A mast
 // hitting a bridge should not punch a new hole at the waterline.
 // Only map-edge and tapered-corner contacts need projection to metal.
 if(!Hull::solid(b.damage,vessel(j),Hull::local(b.damage,local))){
  V start={local.x*1.15f,local.y,local.z*1.15f};
  V dir={-start.x,0,-start.z};float d=half+beam;V n;
  if(dot(dir,dir)>.001f&&Hull::probe(b.damage,vessel(j),start,norm(dir),d,n))
   local=start+norm(dir)*d;
 }
 if(!cut(j,local,clamp((speed-1)*.41f,.55f,7.f)))
  Audio::marineHit(b.m.p+xyz(b,local),clamp(speed*.08f,.32f,1),Helm::mass(vessel(j)));
}
// Body-frame bounds over surviving panels. The two halves may translate,
// pitch and flood independently. Keep broad parents over consecutive yard
// panels, so the contact pass needs neither heap storage nor sorting.
namespace BerthContact {
using Block=Helm::Block;
constexpr int capacity=Kit::limit+4096;
struct Axes {
 V dir[3];
 float reach(V normal,V h)const{
  return ab(dot(dir[0],normal))*h.x+ab(dot(dir[1],normal))*h.y+ab(dot(dir[2],normal))*h.z;
 }
};
struct Panel {V h;int end;};
struct Tree {
 Block cells[capacity*2];int n;
 Axes axes[2];Panel panel[capacity];bool tilted;
 Helm::Plates plates()const{
  return n?Helm::Plates{cells+n,U(n),cells[1]}:Helm::Plates{};
 }
 void build(const Boat& boat,int id){
  n=0;auto& d=boat.damage;
  Hull::Frame frame[]={Hull::Frame(d,-100),Hull::Frame(d,100)};
  tilted=false;
  for(int i=0;i<2;i++){
   auto& pose=frame[i];
   tilted|=pose.s!=0||pose.b!=0;
   axes[i]={{xyz(boat,pose.turn({1,0,0})),xyz(boat,pose.turn({0,1,0})),xyz(boat,pose.turn({0,0,1}))}};
  }
  const bool own=Kit::own(id);
  Hull::each(d,id,[&](const Hull::Piece& cell){
   int end=Hull::parted(d)&&cell.p.x>=d.seam;
   auto& pose=frame[end];
   // Conservative half extents in the yaw frame for list and trim.
   V k=Hull::span(cell);
   float y=ab(pose.a)*k.y+ab(pose.b)*k.z;
   V h={ab(pose.c)*k.x+ab(pose.s)*y,ab(pose.s)*k.x+ab(pose.c)*y,ab(pose.b)*k.y+ab(pose.a)*k.z};
   // Fittings inside a large ship never touch another.
   if(own&&(cell.inside||(!cell.shell&&mx(cell.h.x,mx(cell.h.y,cell.h.z))<.9f)||n>=capacity))return;
   if(n>=capacity)fail("Ship contact panel limit");
   if(tilted)panel[n]={k,end};
   cells[capacity+n++]={pose.at(cell.p),h};
  });
  // Leaves use [n,2*n), parents [1,n). Moving down in memory is safe.
  for(int i=0;i<n;i++)cells[n+i]=cells[capacity+i];
  for(int i=n-1;i>0;i--){
   auto a=cells[i*2],b=cells[i*2+1];
   V lo=Hull::minimum(a.p-a.h,b.p-b.h),hi=Hull::maximum(a.p+a.h,b.p+b.h);
   cells[i]={(lo+hi)*.5f,(hi-lo)*.5f};
  }
 }
};
static Tree one,two;
struct Test {
 V d,f,r,g,s;
 float c,t,depth;
 V n,first,second;
 // A tilted rail's enclosing box can extend metres into empty air.
 // Only surviving leaf pairs need the six face and nine edge axes.
 bool plates(int u,int v,V delta,float& penetration,V& axis)const{
  auto a=one.tilted?one.panel[u-one.n]:Panel{one.cells[u].h,0};
  auto b=two.tilted?two.panel[v-two.n]:Panel{two.cells[v].h,0};
  auto& x=one.axes[a.end];auto& y=two.axes[b.end];
  auto check=[&](V dir){
   if(dot(dir,dir)<1.e-9f)return true;
   float side=dot(dir,delta),gap=x.reach(dir,a.h)+y.reach(dir,b.h)-ab(side);
   if(gap<=0)return false;
   // Pair response only translates on the water. A vertical axis can
   // reject a contact, but it must never generate a horizontal shove.
   float horizontal=dir.x*dir.x+dir.z*dir.z;
   if(horizontal>1.e-9f&&gap*gap<penetration*penetration*horizontal){
    float scale=1.f/__builtin_sqrtf(horizontal);
    penetration=gap*scale;
    if(penetration<=depth)return false;
    axis=V{dir.x,0,dir.z}*(side<0?-scale:scale);
   }
   return true;
  };
  for(V i:x.dir)if(!check(i))return false;
  for(V j:y.dir)if(!check(j))return false;
  for(V i:x.dir)for(V j:y.dir)if(!check(cross(i,j)))return false;
  return true;
 }
 void visit(int u,int v){
  auto& x=one.cells[u];auto& y=two.cells[v];
  if(ab(d.y+y.p.y-x.p.y)>=x.h.y+y.h.y)return;
  V delta=d+g*y.p.x+s*y.p.z-f*x.p.x-r*x.p.z;
  float penetration=1.e6f;V axis={};
  auto test=[&](V dir,float reach){
   float side=dot(dir,delta),gap=reach-ab(side);
   if(gap<=depth)return false;
   if(gap<penetration){penetration=gap;axis=side<0?-dir:dir;}
   return true;
  };
  if(!test(f,x.h.x+c*y.h.x+t*y.h.z)||!test(r,x.h.z+t*y.h.x+c*y.h.z)||
     !test(g,y.h.x+c*x.h.x+t*x.h.z)||!test(s,y.h.z+t*x.h.x+c*x.h.z))return;
  bool left=u<one.n,right=v<two.n;
  if(left&&(!right||x.h.x+x.h.z>y.h.x+y.h.z)){
   visit(u*2,v);visit(u*2+1,v);return;
  }
  if(right){visit(u,v*2);visit(u,v*2+1);return;}
  if(one.tilted||two.tilted){
   delta.y+=y.p.y-x.p.y;
   if(!plates(u,v,delta,penetration,axis))return;
  }
  depth=penetration;n=axis;
  float contactY=clamp(0,mx(x.p.y-x.h.y,d.y+y.p.y-y.h.y),mn(x.p.y+x.h.y,d.y+y.p.y+y.h.y));
  first={x.p.x+clamp(dot(f,delta),-x.h.x,x.h.x),contactY,x.p.z+clamp(dot(r,delta),-x.h.z,x.h.z)};
  second={y.p.x-clamp(dot(g,delta),-y.h.x,y.h.x),contactY-d.y,y.p.z-clamp(dot(s,delta),-y.h.z,y.h.z)};
 }
};
 // Time interval where a pair of upright boxes can overlap during this tick.
 // Interpolate signed face distances to find a candidate only. Rotating
 // panels must still overlap at an actual common pose before any response.
struct Sweep {
 Test from,to,hit;
 float earliest=1;
 void visit(int u,int v){
  auto& x=one.cells[u];auto& y=two.cells[v];
  float enter=0,leave=1;
  V normal={};
  auto clip=[&](float a,float b,V axis){
   if(a<=0){
    if(b<=0)return false;
    float time=a/(a-b);
    if(time>=leave||time>=earliest)return false;
    if(time>=enter){enter=time;normal=axis;}
   }else if(b<=0){
    leave=mn(leave,a/(a-b));
    if(leave<=enter)return false;
   }
   return true;
  };
  auto slab=[&](float p,float q,float a,float b,V axis){
   return clip(a-p,b-q,axis)&&clip(a+p,b+q,-axis);
  };
  float h=x.h.y+y.h.y,z=y.p.y-x.p.y;
  if(!slab(from.d.y+z,to.d.y+z,h,h,{}))return;
  auto delta=[&](const Test& p){return p.d+p.g*y.p.x+p.s*y.p.z-p.f*x.p.x-p.r*x.p.z;};
  V a=delta(from),b=delta(to);
  auto face=[&](V f,V g,float base,float l,float w){
   return slab(dot(f,a),dot(g,b),base+from.c*l+from.t*w,base+to.c*l+to.t*w,f);
  };
  if(!face(from.f,to.f,x.h.x,y.h.x,y.h.z)||!face(from.r,to.r,x.h.z,y.h.z,y.h.x)||
     !face(from.g,to.g,y.h.x,x.h.x,x.h.z)||!face(from.s,to.s,y.h.z,x.h.z,x.h.x))return;
  bool left=u<one.n,right=v<two.n;
  if(left&&(!right||x.h.x+x.h.z>y.h.x+y.h.z)){
   visit(u*2,v);visit(u*2+1,v);return;
  }
  if(right){visit(u,v*2);visit(u,v*2+1);return;}
  float approach=dot(from.d-to.d,normal);
  if(approach<=0)return;
  float time=(enter+leave)*.5f;
  auto mix=[&](V a,V b){return a+(b-a)*time;};
  V f=norm(mix(from.f,to.f)),g=norm(mix(from.g,to.g)),r=Helm::right(f);
  Test sample={mix(from.d,to.d),f,r,g,Helm::right(g),ab(dot(f,g)),ab(dot(r,g))};
  sample.visit(u,v);
  if(sample.depth<=0)return;
  earliest=enter;hit=sample;hit.n=normal;hit.depth=approach*(1-enter);
 }
};
}
static void pair(int i,int j,Helm::Motion* before=nullptr){
 auto& a=fleet.boats[i];auto& b=fleet.boats[j];
 if((!a.freeHull&&!b.freeHull)||Hull::sunk(a.damage)||Hull::sunk(b.damage))return;
 V d=b.m.p-a.m.p;
 int ta=type(i),tb=type(j);
 auto radius=[](int type,const Hull::Damage& damage){
  float reach=Kit::length[type]+Kit::beam[type];
  if(damage.count)reach+=Kit::height[type]+4;
  if(Hull::parted(damage))reach+=ab(damage.hinge)+ab(damage.seam)+damage.strain;
  return reach;
 };
 float range=radius(ta,a.damage)+radius(tb,b.damage);
 if(before&&!a.damage.count&&!b.damage.count)range+=2;
 if(ab(d.x)>range||ab(d.z)>range)return;
 bool swept=false;
 V f=a.m.dir,r=Helm::right(f),g=b.m.dir,s=Helm::right(g);
 float c=ab(dot(f,g)),t=ab(dot(r,g));
 if(!a.damage.count&&!b.damage.count){
  float l=Kit::length[ta],w=Kit::beam[ta],L=Kit::length[tb],W=Kit::beam[tb];
  float extra=0;
  if(before){
   auto& p=before[i];auto& q=before[j];
   V da=a.m.p-p.p,db=b.m.p-q.p,shift=da-db;
   if(dot(shift,shift)>.0001f&&dot(da,da)<.64f&&dot(db,db)<.64f&&
      dot(f,p.dir)>.999f&&dot(g,q.dir)>.999f){
    extra=len(shift)+(l+w)*len(f-p.dir)+(L+W)*len(g-q.dir);
    swept=true;
   }
  }
  if(ab(dot(f,d))>=l+c*L+t*W+extra||ab(dot(r,d))>=w+t*L+c*W+extra||
     ab(dot(g,d))>=L+c*l+t*w+extra||ab(dot(s,d))>=W+t*l+c*w+extra)return;
 }
 else{
  // As she lies now. Two long ships side by side are not near each other
  // because one is as long as the gap between them.
  auto size=[&](int type,const Hull::Damage& q,float& l,float& w){
   l=Kit::length[type]+1;w=Kit::beam[type]+1;if(!q.count)return;const float h=Kit::height[type]+4;
   auto lean=[&](float roll,float trim){l=mx(l,Kit::length[type]+1+h*ab(sinf(trim)));w=mx(w,Kit::beam[type]+1+h*ab(sinf(roll)));};
   lean(q.list,q.trim);if(!Hull::parted(q))return;
   for(auto& e:q.end)lean(e.roll,e.tilt);const float gap=ab(q.hinge)+ab(q.seam)+q.strain;l+=gap;w+=gap;
  };
  float l,w,L,W;size(ta,a.damage,l,w);size(tb,b.damage,L,W);
  if(ab(dot(f,d))>=l+c*L+t*W||ab(dot(r,d))>=w+t*L+c*W||ab(dot(g,d))>=L+c*l+t*w||ab(dot(s,d))>=W+t*l+c*w)return;
 }
 BerthContact::one.build(a,vessel(i));BerthContact::two.build(b,vessel(j));
 if(!BerthContact::one.n||!BerthContact::two.n)return;
 BerthContact::Test contact={d,f,r,g,s,c,t};
 contact.visit(1,1);
 if(contact.depth<=0&&swept){
  auto& start=before[i];auto& other=before[j];
  V u=start.dir,v=other.dir,w=Helm::right(u);
  BerthContact::Test from={other.p-start.p,u,w,v,Helm::right(v),ab(dot(u,v)),ab(dot(w,v))};
  from.visit(1,1);
  if(from.depth>0)return; // Do not catch hulls already separating.
  BerthContact::Sweep pass={from,contact};
  pass.visit(1,1);contact=pass.hit;
 }
 if(contact.depth<=0)return;
 if(before)before[i].dir=before[j].dir={}; // A correction ends the original path.
 V n=contact.n;float depth=contact.depth;
 float closing=dot(velocity(a)-velocity(b),n);
 float m=Helm::mass(vessel(i))+Hull::aboard(a.damage,vessel(i),a.cabins);
 float M=Helm::mass(vessel(j))+Hull::aboard(b.damage,vessel(j),b.cabins),share=M/(m+M);
 auto slide=[&](Boat& q,V shift,int v,const BerthContact::Tree& tree){
  auto test=q.m;test.p+=shift;
  if(Helm::clear(test,v,q.damage.count?tree.plates():Helm::Plates{}))q.m.p=test.p;
 };
 slide(a,-n*((depth+.006f)*share),vessel(i),BerthContact::one);
 slide(b,n*((depth+.006f)*(1-share)),vessel(j),BerthContact::two);
 if(closing<=0)return;
 impulse(a,-n*(1.12f*closing*share));impulse(b,n*(1.12f*closing*(1-share)));
 crash(i,contact.first,closing*(.34f+share));
 crash(j,contact.second,closing*(1.34f-share));
}
static V station(int j){
 auto& b=fleet.boats[j];auto& w=fleet.seat.walk;
 return w.deck?at(b,w.foot)+V{0,OnDeck::eyeHeight(0),0}:at(b,Hull::helm(vessel(j)));
}
static void follow(){
 int j=pilot();if(j<0)return;
 auto& b=fleet.boats[j];auto& seat=fleet.seat;
 user.eye=station(j);user.yaw=atan2f(b.m.dir.x,-b.m.dir.z)+(seat.walk.deck?seat.walk.yaw:seat.offset);
 user.pitch=seat.walk.deck?seat.walk.pitch:seat.pitch;user.mode=0;user.grounded=false;user.v=user.vy=0;
}
#include "marine_scheduler.inc"
static void advance(){
 if(!enabled())return;
 constexpr float dt=1.f/60;
 Hull::Flotsam::step(dt);Hull::Wreckage::step(dt);if(Hull::Wreckage::noise.loud>0){Audio::marineHit(Hull::Wreckage::noise.p,Hull::Wreckage::noise.loud,60);Hull::Wreckage::noise.loud=0;}
 sync(simTick);
 if(active()&&(user.mode!=0||Flight::active()||watching||len(user.eye-station(pilot()))>1.25f))release();
 Helm::Motion before[capacity];
 for(int j=0;j<total();j++)before[j]=fleet.boats[j].m;
 if(mapMode)giveWay();
 sync(simTick+1);
 MarineJobs::schedule();
 for(int j=0;j<total();j++){
  auto& b=fleet.boats[j];if(!b.freeHull)continue;
  bool resting=MarineJobs::resting[j];
  if(resting&&(!wreck(j)||!OnDeck::ocean(vessel(j))))continue;
  if(b.delay)b.delay--;
  int v=vessel(j);
  bool driving=j==pilot()&&!fleet.seat.walk.deck;
  bool whole=MarineJobs::whole[j];
  if(resting)continue;
  if(Hull::sunk(b.damage)||(whole&&Hull::parted(b.damage)))Hull::Flotsam::release(b.damage,v,model(b),b.m.speed);

  if(whole&&Hull::parted(b.damage))
   Audio::marineHit(b.m.p+xyz(b,{b.damage.seam,0,0}),1,Helm::mass(v),true);
  if(!Hull::sunk(b.damage)){
   if(sleepState[j].sleeping&&!driving&&!ShipGuest::driving(j)&&ab(b.m.speed)+ab(b.m.yaw)+ab(b.m.sway)<.0001f)continue;
   Helm::Plates plates={};
   if(b.damage.count){
    BerthContact::one.build(b,v);
    if(!BerthContact::one.n)continue; // Only detached debris remains.
    plates=BerthContact::one.plates();
   }
   float wet=Hull::parted(b.damage)?1.f:Hull::flood(b.damage,type(j));
   float drive=driving?throttle:0,turn=driving?rudder:0;bool stop=driving&&brake;
   ShipGuest::command(j,drive,turn,stop);
   auto hit=Helm::step(b.m,v,drive,turn,stop,
                       Hull::power(b.damage,type(j)),dt,wet,plates);
   if(b.damage.count&&Hull::large(type(j)))b.m.p.y=Helm::waterline();
   if(hit.speed>0){before[j].dir={};crash(j,hit.local,hit.speed);}
  }
 }
 for(int i=0;i<total();i++)if(fleet.boats[i].freeHull)
  for(int j=0;j<total();j++)if(i!=j&&(j>i||!fleet.boats[j].freeHull))pair(i,j,before);
 for(int j=0;j<total();++j){
  auto& b=fleet.boats[j];
  if(b.damage.count&&(!sleepState[j].sleeping||Hull::Flotsam::attached(b.damage)))Hull::Flotsam::hull(b.damage,vessel(j),model(b),b.m.speed,dt,&b.cabins);
  if(b.damage.count){Hull::Wreckage::take(b.damage,vessel(j),model(b),b.m.speed);if(Hull::Wreckage::count)Hull::Wreckage::over(b.damage,vessel(j),model(b),dt);}
  if(Hull::Flotsam::count&&!Hull::sunk(b.damage))Hull::Flotsam::wake(model(b),vessel(j),b.m.speed,dt);
 }
 if(thamesHere())Thames::publish();
 ShipGuest::advance();
 if(active()){
  int j=pilot();auto& b=fleet.boats[j];
  if(Swim::floodDeck())return;
  if(!fleet.seat.walk.deck&&((Hull::sunk(b.damage)&&!wreck(j))||station(j).y<waterAt(j,Hull::helm(vessel(j)))-.35f)){
   V p=b.m.p;release();face(p+V{0,8,0}-b.m.dir*(Kit::length[type(j)]+9),p);
   notice(merseyMode?"Vessel lost    /    M   Boats":"Vessel lost    /    Free camera");
  }else follow();
 }
}
static void board(int j){
 sync(simTick);if(U(j)>=U(total())||Hull::sunk(fleet.boats[j].damage))return;
 alight();release();watching=false;third06[0]=false;
 fleet.seat.driver=j+1;fleet.seat.pitch=-.072f;fleet.boats[j].freeHull=1;
 follow();if(mapMode){notice("W / S   Throttle      A / D   Steer      C   View      F   Walk about");return;}
 notice(thamesHere()&&j<Thames::first?"Thames   /   WASD helm   G deck   C view   V leave":
  type(j)>=6?"WASD   Helm     G   Explore decks     C   View     V   Leave":"WASD   Helm     Space   Brake     C   View     V   Leave");
}
static void depart(bool freeView){
 int j=pilot();auto& b=fleet.boats[j];
 release();third06[0]=false;
 if(!freeView)for(int k=0;k<9;k++)for(int side=-1;side<=1;side+=2){
  V p=b.m.p+Helm::right(b.m.dir)*(side*(Kit::beam[type(j)]+1.f+k*.56f));
  float y=level(p+V{0,4.3f,0},4);
  if(y<Helm::waterline()+.43f||overlap({p.x,y+.97f,p.z},{.32f,.93f,.32f}))continue;
  user.eye={p.x,y+1.69f,p.z};user.mode=1;user.grounded=true;notice("Ashore");return;
 }
 float r=Kit::length[type(j)];
 V eye=b.m.p+Helm::right(b.m.dir)*(r*.68f+6)+V{0,Kit::height[type(j)]*.91f+2,0};
 face(eye,b.m.p);notice("Free camera    /    V   Board again");
}
static void sounds(Camera cam){
 if(!enabled()||replay)return;
 for(int j=0;j<total();j++){
  auto& b=fleet.boats[j];if(Hull::sunk(b.damage))continue;
  V delta=b.m.p-cam.eye;
  float distance=len(delta);
  bool aboard=active()&&pilot()==j;
  if(!aboard&&distance>175)continue;
  float gain=aboard?(fleet.seat.inside||fleet.seat.walk.deck?.72f:1.f):
   .62f/(1+.033f*mx(0,distance-Kit::length[type(j)]));
  int v=vessel(j);float drive=aboard?throttle:b.m.speed/Helm::top(v);
  Audio::marine(b.m.speed,drive*Hull::power(b.damage,type(j)),Helm::mass(v),Hull::flood(b.damage,type(j)),
    b.damage.count?entering[j]:0,gain,aboard?0:dot(cam.right,delta)/mx(1,distance),1+j);
 }
}
static Camera view(){
 int j=pilot();auto& b=fleet.boats[j];auto& a=fleet.seat;
 if(a.walk.deck||a.inside){
  // The ship may lean. Whoever stands in it does not.
  float yaw=a.walk.deck?a.walk.yaw:a.offset;
  float pitch=a.walk.deck?a.walk.pitch:a.pitch;
  V right=xyz(b,{-sinf(yaw),0,cosf(yaw)});
  V target=xyz(b,{cosf(yaw)*cosf(pitch),sinf(pitch),sinf(yaw)*cosf(pitch)});
  Camera c={user.eye,target,right,cross(right,target),.639f,(split?W/2:W)/float(Ht)};
  return a.walk.deck&&!replay?Gait::lens(c,0,false):c;
 }
 float l=Kit::length[type(j)],h=Kit::height[type(j)];
 V aim=b.m.p+V{0,h*.48f,0},n;
 V back=-forward(user.yaw,clamp(a.pitch-.235f,-1.39f,-.067f));
 float range=2.12f*l+6.4f;
 ray(aim,back,range,n);
 if(range<l*1.1f+1.f)return look(user.eye,user.eye+forward(user.yaw,a.pitch));
 return look(aim+back*(range-.37f),aim+b.m.dir*(l*.12f));
}
}
namespace Marine {
// Optional BWC8 extension. Static ship models are never serialised.
constexpr U signature=0x314e5641;
// Only the active district's slots go on disk. Kingshaven's original
// records retain their size even when Thames needs a larger live array.
static U bytes(){return U(sizeof(Seat)+sizeof(Boat)*total());}
static bool write(H f){
 if(!enabled()||(!merseyMode&&!relevant()))return true;
 sync(simTick);
 U header[]={signature,bytes(),U(total())};
 return put(f,header,sizeof header)&&put(f,&fleet,bytes());
}
static bool read(H f,const char* path){
 checkpoint={};
 if(Save06::atPayloadEnd(f,path))return true;
 U header[3];
 if(!enabled()||!get(f,header,sizeof header)||header[0]!=signature)return false;
 // Older Thames snapshots end at the last route actor or the last quay.
 // The remaining slots start clean and follow the restored clock.
 U slots=header[2];
 bool legacy=thamesHere()&&(slots==Thames::first||slots==Thames::sailing);
 if(slots!=U(total())&&!legacy)return false;
 // Four-hold snapshots predate both the crack history and middle pair.
 constexpr U extra=9*sizeof(float);
 // Up to version 7 of the map no ship had more than 64 rooms.
 struct Few {float fill[64];B latch[128];float bow[64];U separated;} few;
 constexpr U body=__builtin_offsetof(OldBoat,cabins),part=__builtin_offsetof(Few,bow);
 constexpr U legacySize=body+part;
 constexpr U priorSize=legacySize-extra,oldSize=priorSize-part;
 constexpr U fewSize=(body+sizeof(Few)+alignof(OldBoat)-1)/alignof(OldBoat)*alignof(OldBoat);
 const bool newest=header[1]==sizeof(Seat)+slots*sizeof(Boat),wasFew=header[1]==sizeof(Seat)+slots*fewSize;
 const bool wasShort=header[1]==sizeof(Seat)+slots*sizeof(OldBoat);
 static OldBoat o;
 auto rooms=[&](OldBoat& b,U size){
  few={};if(!get(f,&few,size))return false;
  memcpy(b.cabins.fill,few.fill,sizeof few.fill);memcpy(b.cabins.latch,few.latch,sizeof few.latch);memcpy(b.cabins.bow,few.bow,sizeof few.bow);b.cabins.separated=few.separated;return true;
 };
 bool oldest=header[1]==sizeof(Seat)+slots*oldSize;
 if(oldest||header[1]==sizeof(Seat)+slots*priorSize){
  if(!get(f,&checkpoint.seat,sizeof(Seat)))return false;
  constexpr U prefix=__builtin_offsetof(OldBoat,damage)+__builtin_offsetof(decltype(o.damage),crack);
  for(U j=0;j<slots;j++){
   o={};auto& d=o.damage;
   if(!get(f,&o,prefix)||!get(f,d.water,4*sizeof(float))||
      !get(f,&d.list,oldSize-prefix-4*sizeof(float))||(!oldest&&!rooms(o,part)))return false;
   if(Hull::large(type(j)))for(int s=0;s<2;s++)
    d.water[4+s]=(-Hull::aftWall*d.water[2*s]+Hull::foreWall*d.water[2*s+1])/(Hull::foreWall-Hull::aftWall);
   o.renew(checkpoint.boats[j],vessel(j));
  }
 }else if(header[1]==sizeof(Seat)+slots*legacySize){
  if(!get(f,&checkpoint.seat,sizeof(Seat)))return false;
  for(U j=0;j<slots;j++){o={};if(!get(f,&o,body)||!rooms(o,part))return false;o.renew(checkpoint.boats[j],vessel(j));}
 }else if(wasFew){
  if(!get(f,&checkpoint.seat,sizeof(Seat)))return false;
  for(U j=0;j<slots;j++){o={};if(!get(f,&o,body)||!rooms(o,fewSize-body))return false;o.renew(checkpoint.boats[j],vessel(j));}
 }else if(wasShort){
  if(!get(f,&checkpoint.seat,sizeof(Seat)))return false;
  for(U j=0;j<slots;j++){if(!get(f,&o,sizeof o))return false;o.renew(checkpoint.boats[j],vessel(j));}
 }else if(!newest||!get(f,&checkpoint,header[1]))return false;
 if(!Save06::atPayloadEnd(f,path))return false;
 auto& s=checkpoint.seat;
 // Aboard one of the ships since redrawn, they come back on its bridge.
 if(!newest&&s.driver>0&&U(s.driver)<=slots&&Kit::own(vessel(s.driver-1))){auto& stop=Kit::design(vessel(s.driver-1)).head->stop[5];s.walk={};s.walk.deck=6;s.walk.foot=stop.foot;s.walk.yaw=stop.yaw;}
 // Existing BWC saves may still use the taller original plating.
 if(header[1]==sizeof(Seat)+slots*oldSize&&s.driver>0&&U(s.driver)<=slots&&s.walk.deck>0&&s.walk.deck<=OnDeck::count){
  int v=vessel(s.driver-1);
  if(OnDeck::ocean(v)&&ab(s.walk.foot.y-OnDeck::authored[v-Kit::first][s.walk.deck-1].foot.y)<.005f)
   s.walk.foot.y=OnDeck::stops[v-Kit::first][s.walk.deck-1].foot.y;
 }
 if(U(s.driver)>slots||U(s.inside)>1||!(ab(s.offset)<12&&ab(s.pitch)<1.58f)||
    !validWalker(s.walk,s.driver?vessel(s.driver-1):0))return false;
 for(int j=0;j<int(slots);j++){
  auto& b=checkpoint.boats[j];int v=vessel(j);
  if(!newest&&!wasShort&&!wasFew&&Hull::parted(b.damage)){
   b.damage.strain=mn(11.f,1.22f*b.damage.age);b.damage.bias=0;
   b.cabins.separated=1;memcpy(b.cabins.bow,b.cabins.fill,sizeof b.cabins.fill);
  }
  if(b.cabins.separated>1)return false;
  for(float q:b.cabins.bow)if(!(q>=0&&q<=2))return false;
  for(float q:b.cabins.fill)if(!(q>=0&&q<=2))return false;
  if(U(b.freeHull)>1||U(b.delay)>20||!Hull::valid(b.damage,v))return false;
  if(!b.freeHull&&(s.driver==j+1||b.damage.count||Hull::sunk(b.damage)))return false;
  // Original London saves can contain already disabled traffic below
  // the waterline. Scheduled actors come from Transit06 during restore.
  if((b.freeHull||merseyMode)&&!Helm::valid(b.m,v))return false;
  if(s.driver==j+1&&Hull::sunk(b.damage)&&(!s.walk.deck||!b.damage.count||merseyMode))return false;
 }
 return true;
}
static void restore(){
 if(!enabled())return;
 OnDeck::motion[0]={};Hull::clear();fleet=checkpoint;stamp=-1;sync(simTick);
 if(thamesHere())Thames::publish();
 follow();
}
// The big ships, which have decks and a bridge to walk to.
static bool ocean(int j){return mapMode?OnDeck::ocean(vessel(j)):j>=Thames::first;}
// Lazy tracks, one only for each vessel that has left its scheduled route.
// Unchanged ships are recovered exactly from the fixed clock.
template<int N>struct TapeTrack {
 struct Frame{int stamp,region;U mask[(capacity+31)/32];Seat seat;};
 Frame frames[N];Boat* history[capacity];
 void record(){
  int i=simTick%N;auto& f=frames[i];f={};f.stamp=simTick;
  if(!enabled())return;
  f.region=mapMode?3:merseyMode?2:1;
  f.seat=fleet.seat;
  for(int j=0;j<total();j++)if(fleet.boats[j].freeHull){
   if(!history[j])history[j]=make<Boat>(N);
   history[j][i]=fleet.boats[j];f.mask[j/32]|=1u<<(j%32);
  }
 }
 void show(){
  if(!enabled())return;
  int i=simTick%N;auto& f=frames[i];if(f.stamp!=simTick||f.region!=(mapMode?3:merseyMode?2:1))return;
  fleet.seat=f.seat;
  for(int j=0;j<total();j++){
   if(f.mask[j/32]&(1u<<(j%32)))fleet.boats[j]=history[j][i];
   else if(fleet.boats[j].freeHull)fleet.boats[j]={};
  }
  stamp=-1;sync(simTick);
  if(thamesHere())Thames::publish();
 }
};
}
