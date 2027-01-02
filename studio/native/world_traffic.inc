// Vehicles on a map drawn in Studio. Every road the map maker draws brings its
// lanes with it: polylines with their length and speed, and the lanes that
// follow on. A lane inside a junction also lists the others that cross it.
// Nothing here depends on where a road goes, so changing the map is enough.
// Actors::State::light is the lane, t the metres along it. bay holds the choice
// at the end (0..2), plus 4 once the way through the junction is granted.
// panic is how far it has pulled out to pass something at the kerb, and dwell
// how sharply it is steering to do so. cruise is seconds spent at a junction.
namespace WorldTraffic {
using namespace Cars06;
enum {Free=-1,Moving=-2};
static int role[merseySlots],moving;static bool assigned;
static bool onRails(int id);
}
namespace MapVehicles {static float length(int design);static bool traffic[Cars06::merseyModels+Cars06::maxMade];}
namespace Rail {static void assign(int (&)[Cars06::merseySlots]);static bool mine(int);static void place(int);constexpr int Role=-100000;}
namespace WorldTraffic {
// A big map marks far more places to park than there are cars. The nearest
// ones are kept filled, and a car left far behind is used again ahead.
constexpr U standing=120;
static bool kerbs;static B* filled;
static bool usable(int d){return d!=Tractor&&d!=Caravan&&d!=Bicycle;}
constexpr U heavy=9;
static bool big(U i){const U d=World::parked[i].design;return d<U(merseyModels+maxMade)&&MapVehicles::length(int(d))>3.4f;}
// A bus waits in a bus bay and a lorry in a lorry bay.
static bool omnibus(int d){d=d>=0&&d<merseyModels+maxMade?modelBase[d]:0;return d>=DoubleDeck&&d<=CoachBus;}
static void settle();static bool vast();
static void assign(){
 if(assigned)return;
 assigned=true;for(int& r:role)r=Free;
 // One of each design stands first. They are the ones in the car picker.
 int unplaced=0,made=0,list[maxMade];
 for(int m=merseyModels;m<railModel;m++)if(known[m]&&MapVehicles::traffic[m])list[made++]=m;
 kerbs=World::head.parked>standing;if(kerbs&&!filled)filled=make<B>(World::head.parked);
 for(U i=0;i<(kerbs?0u:World::head.parked);i++){
  int want=int(World::parked[i].design),at=-1;if(U(want)>=U(merseyModels+maxMade)||!known[want]){++unplaced;continue;}
  for(int s=0;s<merseySlots&&at<0;s++)if(role[s]==Free&&slotModel[s]==want)at=s;
  // No more of that kind: a spare one from the far end becomes one.
  for(int s=merseySlots-1;s>=merseyModels+maxMade&&at<0;s--)if(role[s]==Free){at=s;slotModel[s]=want;}
  if(at<0)++unplaced;else role[at]=int(i);
 }
 if(World::rails.trains)Rail::assign(role);
 if(vast()){logline("WORLD places to park=%u",World::head.parked);return;} // see traffic_flow.inc
 for(int s=merseyModels;s<merseySlots&&moving<int(World::head.traffic);s++){
  if(role[s]!=Free||(slotModel[s]==s))continue;
  // Every fifth one on the road is a made vehicle, if any are for traffic.
  if(made&&moving%5==2)slotModel[s]=list[moving/5%made];
  else if(!usable(design(merseyFirst+s)))continue;
  role[s]=Moving-moving;++moving;
 }
 // What is left stands at the kerb, in the mix of kinds the map asks for.
 int pool=0;if(kerbs){
  // Buses and lorries first: a long bay is never filled with a small car.
  U longs[2]={};for(U i=0;i<World::head.parked;i++)if(big(i))++longs[omnibus(int(World::parked[i].design))];
  for(int kind=0;kind<2;kind++)for(U j=0,n=0,i=0,step=mx(1,int(longs[kind]/heavy));i<World::head.parked&&n<heavy;i++){
   if(!big(i)||omnibus(int(World::parked[i].design))!=(kind==1)||j++%step)continue;const int want=int(World::parked[i].design);if(!known[want])continue;
   int at=-1;for(int s=merseyModels;s<merseySlots&&at<0;s++)if(role[s]==Free&&slotModel[s]==want&&s!=want)at=s;
   for(int s=merseySlots-1;s>=merseyModels&&at<0;s--)if(role[s]==Free&&slotModel[s]!=s){at=s;slotModel[s]=want;}
   if(at>=0){role[at]=int(i);filled[i]=1;++pool;++n;}
  }
  int spare=0;for(int s=merseyModels;s<merseySlots;s++)spare+=role[s]==Free&&slotModel[s]!=s;
  for(int j=0;j<spare;j++){
   const U i=U(Q(j)*World::head.parked/U(spare));int want=int(World::parked[i].design),at=-1;if(U(want)>=U(merseyModels+maxMade)||!known[want]||filled[i])continue;
   for(int s=merseyModels;s<merseySlots&&at<0;s++)if(role[s]==Free&&slotModel[s]==want&&s!=want)at=s;
   for(int s=merseySlots-1;s>=merseyModels&&at<0;s--)if(role[s]==Free&&slotModel[s]!=s){at=s;slotModel[s]=want;}
   if(at>=0){role[at]=int(i);filled[i]=1;++pool;}
  }
 }
 logline("WORLD places to park=%u cars for them=%d",World::head.parked,pool);
 logline("WORLD vehicles parked=%u moving=%d made=%d unplaced=%d",World::head.parked,moving,made,unplaced);
}
struct At {V p,f;float bend;};
static At sample(int lane,float t){
 auto& l=World::lanes[lane];const V* p=World::points+l.first;
 float step=l.length/(l.count-1);t=clamp(t,0,l.length);
 int i=int(mn(t/step,float(l.count-2)));float u=t/step-i;
 // Points are evenly spaced. Headings turn smoothly from one to the next.
 V a=p[i],b=p[i+1],f=norm(b-a),in=i?norm(a-p[i-1]):f,out=i+2<int(l.count)?norm(p[i+2]-b):f;
 V from=norm(in+f),to=norm(f+out);
 return {streetOrigin+a+(b-a)*u,norm(from+(to-from)*u),(from.x*to.z-from.z*to.x)/step};
}
static int follow(int lane,U pick){
 auto& l=World::lanes[lane];int n=0,list[3];
 for(int v:l.next)if(v>=0)list[n++]=v;
 return n?list[pick%n]:-1;
}
static U choice(int slot,int lane,float stride){return HighStreet::hash(U(slot)*7919u+U(lane)*104729u+U(stride*.1f))%6u%3u;}
static void place(int slot,Actors::State& a){
 assign();if(!slot&&vast())settle();
 a={};a.sign=1;a.parked=true;
 int r=role[slot];
 if(Rail::mine(r)){a.committed=a.moving=true;a.p=streetOrigin+V{0,-500,0};a.dir={1,0,0};return;}
 if(r>=0){
  // The map marks a point on the kerb. Two wheels stand up on it, as they do
  // in a narrow street, which leaves room for others to pass.
  auto& b=World::parked[r];V side={-b.f.z,0,b.f.x};a.dir=b.f;
  a.p=streetOrigin+b.p+side*(Coach::Street::plan(merseyFirst+slot).w-.3f);
 }else if(r<=Moving&&World::head.lanes){
  float total=0;for(U i=0;i<World::head.lanes;i++)if(World::lanes[i].junction<0)total+=World::lanes[i].length;
  float at=(Moving-r+.5f)*total/mx(1,float(moving));U lane=0;
  for(;lane+1<World::head.lanes;lane++){
   auto& l=World::lanes[lane];if(l.junction>=0)continue;
   if(at<l.length)break;at-=l.length;
  }
  while(lane&&World::lanes[lane].junction>=0)--lane;
  a.light=lane;a.t=clamp(at,0,World::lanes[lane].length);a.bay=choice(slot,lane,0);
  auto s=sample(lane,a.t);
  // Do not start on top of something parked.
  for(int k=0;k<40;k++){
   bool near=false;for(U j=0;j<(kerbs?0u:World::head.parked);j++)near|=Actors::sq(streetOrigin+World::parked[j].p-s.p)<13*13;
   if(kerbs)for(int r:role)if(r>=0)near|=Actors::sq(streetOrigin+World::parked[r].p-s.p)<22*22;
   if(!near)break;
   a.t+=3;if(a.t>World::lanes[lane].length){a.t=0;do lane=(lane+1)%World::head.lanes;while(World::lanes[lane].junction>=0);a.light=lane;}
   s=sample(lane,a.t);
  }
  a.p=s.p;a.dir=s.f;a.committed=a.moving=true;a.speed=World::lanes[lane].speed*.7f;
 }else{a.hidden=true;a.p=streetOrigin+V{0,-500,0};a.dir={1,0,0};}
}
// What each driver is waiting for, for the checks: 1 the way through a
// junction, 2 the vehicle in front, 3 something in the road, 4 oncoming.
static struct {int cause,other;float gap,pull;} why[merseySlots];
// A driver not watching the road, and the vehicle in front they have not seen. See events.inc.
static int dozing=-1,unseen=-1;
// People part of the way over a road, near the player. Drivers wait for them. Kept by crowd.inc.
constexpr int walkersMost=32;static V walkers[walkersMost];static int walkersN,plainN; // crews and the police come after the others
// In a big town the traffic keeps the player company. A vehicle left far behind
// joins a road ahead, too far off or too well out of view to be noticed.
constexpr float leftBehind=430,joinsFrom=240,joinsTo=390;
static float idle[merseySlots]; // seconds spent standing still, away from a junction
static int roads[4096],roadN;static float roadLength;static V roadsFrom{1e9f,0,0};
static void company(){
 using namespace Actors;
 if(World::reach<520||simTick%3)return;
 const V eye=user.eye;const float dx=eye.x-roadsFrom.x,dz=eye.z-roadsFrom.z;
 if(dx*dx+dz*dz>40*40){
  roadsFrom=eye;roadN=0;roadLength=0;
  for(U i=0;i<World::head.lanes;i++){
   auto& l=World::lanes[i];if(l.junction>=0||l.length<12)continue;
   const V a=streetOrigin+World::points[l.first],b=streetOrigin+World::points[l.first+l.count-1];V d=b-a;const float n=dot(d,d),t=n>0?clamp(((eye.x-a.x)*d.x+(eye.z-a.z)*d.z)/n,0,1):0;
   const float x=a.x+d.x*t-eye.x,z=a.z+d.z*t-eye.z;if(x*x+z*z>joinsTo*joinsTo)continue;
   if(roadN<4096){roads[roadN++]=int(i);roadLength+=mn(l.length,2*joinsTo);}
  }
 }
 if(!roadN)return;
 // Not more than the roads here have room for.
 int here=0,stray=-1;const int start=int(HighStreet::hash(U(simTick))%merseySlots);
 for(int k=0;k<merseySlots;k++){
  const int s=(start+k)%merseySlots;auto& a=states[nRoad+s];if(a.hidden||!a.committed||role[s]>Moving||Rail::mine(role[s]))continue;
  const float x=a.p.x-eye.x,z=a.p.z-eye.z,q=x*x+z*z;const bool lost=idle[s]>40&&q>90*90;if(q<leftBehind*leftBehind&&!lost){++here;continue;}
  if(secondView&&sq(a.p-Actors::guest)<leftBehind*leftBehind)continue;
  if(dents[nRoad+s].disabled||dents[nRoad+s].missing||dents[nRoad+s].drop>0)continue;
  if(stray<0)stray=s;
 }
 if(stray<0||here>=int(roadLength/65))return;
 for(int k=0;k<6;k++){
  const U h=HighStreet::hash(U(simTick)*31u+U(k)*7919u+U(stray));const int lane=roads[h%U(roadN)];auto& l=World::lanes[lane];
  if(l.length<44)continue;
  // Clear of the junctions at both ends, with room to stop.
  const float t=9+(l.length-33)*float((h>>12)&1023)/1023.f;const At s=sample(lane,t);const V d=s.p-eye;const float q=d.x*d.x+d.z*d.z;
  if(q<joinsFrom*joinsFrom||q>joinsTo*joinsTo)continue;
  const V f=forward(user.yaw);if(q<330*330&&(d.x*f.x+d.z*f.z)>.35f*__builtin_sqrtf(q))continue;
  if(secondView&&sq(s.p-Actors::guest)<joinsFrom*joinsFrom)continue;
  bool taken=false;
  for(U j=0;j<(kerbs?0u:World::head.parked)&&!taken;j++)taken=sq(streetOrigin+World::parked[j].p-s.p)<24*24;
  // Nobody close by, and nobody out in the road to pass something.
  for(int j=0;j<merseySlots&&!taken;j++){auto& o=states[nRoad+j];const float clear=o.panic>.1f?60.f:26.f;taken=!o.hidden&&j!=stray&&sq(o.p-s.p)<clear*clear;}
  if(taken)continue;
  auto& a=states[nRoad+stray];a.light=U(lane);a.t=t;a.bay=choice(stray,lane,a.stride);a.panic=a.dwell=a.cruise=0;a.p=s.p;a.dir=s.f;a.speed=l.speed*.7f;a.moving=true;idle[stray]=0;return;
 }
}
static int spots[4096],spotN;static V spotsFrom{1e9f,0,0},lastEye{1e9f,0,0};
static void kerbside(){
 using namespace Actors;
 if(!kerbs)return;
 const V eye=user.eye;const bool jumped=sq(V{eye.x-lastEye.x,0,eye.z-lastEye.z})>160*160;lastEye=eye;
 if(!jumped&&simTick%4)return;
 constexpr float around=330;
 if(sq(V{eye.x-spotsFrom.x,0,eye.z-spotsFrom.z})>30*30){
  for(int k=0;k<spotN;k++)if(filled[spots[k]]==2)filled[spots[k]]=0;
  spotsFrom=eye;spotN=0;for(U i=0;i<World::head.parked&&spotN<4096;i++){const V p=streetOrigin+World::parked[i].p;const float x=p.x-eye.x,z=p.z-eye.z;if(x*x+z*z<around*around)spots[spotN++]=int(i);}
 }
 const V f=forward(user.yaw);
 for(int turn=jumped?merseySlots:1;turn-->0;){
  // The nearest empty place that nobody is watching.
  int want=-1;float least=around*around;
  for(int k=0;k<spotN;k++){
   const int i=spots[k];if(filled[i])continue;const V p=streetOrigin+World::parked[i].p;const float x=p.x-eye.x,z=p.z-eye.z,q=x*x+z*z;
   if(q>=least)continue;
   if(!jumped&&(q<24*24||(q<170*170&&x*f.x+z*f.z>.2f*__builtin_sqrtf(q))))continue;
   if(secondView&&sq(p-Actors::guest)<120*120)continue;
   least=q;want=i;
  }
  if(want<0)return;
  const V at=streetOrigin+World::parked[want].p;const float room=MapVehicles::length(int(World::parked[want].design))+.4f;
  // The car standing farthest away, of the right kind if there is one.
  int best=-1;float far=0;bool taken=user.mode==2&&sq(eye-at)<49;
  for(int s=0;s<merseySlots&&!taken;s++){
   auto& a=states[nRoad+s];if(a.hidden)continue;if(sq(a.p-at)<(a.committed?22*22:5.2f*5.2f)){taken=true;break;}
   if(role[s]<0||a.committed||s<merseyModels)continue;
   if(Coach::Street::plan(merseyFirst+s).l>room||(big(U(want))&&(Coach::Street::plan(merseyFirst+s).l<3.2f||omnibus(slotModel[s])!=omnibus(int(World::parked[want].design)))))continue;
   if(secondView&&sq(a.p-Actors::guest)<around*around)continue;
   const float x=a.p.x-eye.x,z=a.p.z-eye.z,q=x*x+z*z;const float worth=q*(slotModel[s]==int(World::parked[want].design)?1.6f:1.f);
   if(worth>far&&(q>around*around||__builtin_sqrtf(q)>1.3f*__builtin_sqrtf(least)+45)&&(jumped||q>150*150||x*f.x+z*f.z<0)){far=worth;best=s;}
  }
  if(taken){filled[want]=2;continue;}
  if(best<0&&big(U(want))){filled[want]=2;continue;}
  if(best<0)return;
  if(role[best]>=0)filled[role[best]]=0;
  role[best]=want;filled[want]=1;dents[nRoad+best]={};place(best,states[nRoad+best]);
 }
}
// Something solid ahead, or nothing to drive on. A hill is neither.
static bool blocked(int lane,float t,float h,float w,float over=0){
 const At a=sample(lane,t),b=sample(lane,t+1.15f);V p=b.p;const float run=mx(.3f,len(V{b.p.x-a.p.x,0,b.p.z-a.p.z})),rise=mn(.45f,ab(b.p.y-a.p.y)/run);
 if(groundY(p+V{0,.27f+rise,0},.68f+rise+over)<p.y-.19f-rise*.5f-over)return true;
 // Nobody brakes for the leaves of a tree over the road.
 h=mn(h,3.4f);const float low=.27f+rise*1.5f+over;const float x=ab(b.f.x),z=ab(b.f.z),tall=mx(.1f,(h-low)*.5f);V half={x*1.12f+z*w,tall,z*1.12f+x*w};
 if(!barred(p+V{0,low+half.y,0},half))return false;if(mn(x,z)<.12f)return true;
 // Round a bend that box takes in the corners too, and with them the posts at
 // the kerb. Look again in small ones that follow the turn.
 const V f=norm(V{b.f.x,0,b.f.z}),r={-f.z,0,f.x};const float c=w/3;for(int i=-1;i<2;i++)for(int j=-1;j<2;j++){const V q=p+f*(j*.74f)+r*(i*c*2*.92f);if(barred(q+V{0,low+tall,0},{c*.8f,tall,c*.8f}))return true;}
 return false;
}
// Traffic lights. Bit 6 of a lane's index says that its junction has them and
// bit 7 whose turn it goes in. 0 red, 1 red and amber, 2 green, 3 amber.
constexpr float half=20,round=2*half;
static int aspect(U junction,U group){
 float t=Actors::clockTime+float(junction%7)*5.7f+(group?half:0);t-=round*float(int(t/round));
 return t<14.5f?2:t<17.5f?3:t>round-1.4f?1:0;
}
static bool signalled(const World::Lane& l){return l.index&64u;}
static bool halted(const World::Lane& l){return signalled(l)&&aspect(U(l.junction),l.index>>7&1u)!=2;}
// Amber means stop, unless the car is too close to, or will be past the line
// before it turns red. A car that has to slow down for its turn takes longer.
static bool goes(const World::Lane& l,float gap,float speed){
 if(!halted(l))return true;
 if(aspect(U(l.junction),l.index>>7&1u)!=3)return false;
 float t=Actors::clockTime+float(U(l.junction)%7)*5.7f+(l.index>>7&1u?half:0);t-=round*float(int(t/round));
 return gap<speed*speed*.085f||gap<(17.3f-t)*.5f*(speed+mn(speed,l.speed));
}
// The lamps. One that has been knocked about stays dark.
static void lamps(){
 static B dark[4000];static U next;
 for(U n=0;n<24&&World::signalCount;n++){
  const U i=next++%World::signalCount;const int o=int(World::signals[i].owner);dark[i]=0;
  for(int k=ownerStart[o];k<ownerStart[o+1]&&!dark[i];k++)dark[i]=removed[ownerRows[k]]!=0;
 }
 for(U i=0;i<World::signalCount;i++){
  auto& s=World::signals[i];const V p=streetOrigin+s.p,d=p-camera.eye;const float far=Actors::sq(d);
  if(dark[i]||far>300*300||!inView(d,4,far))continue;
  const int c=aspect(s.junction,s.group);
  for(int face=0;face<2;face++){
   const float yaw=float(s.turn+2*U(face))*1.5707963f;const V f={sinf(yaw),0,cosf(yaw)};if(dot(f,d)>0)continue;
   Actors::Model m{p,f,{-f.z,0,f.x},atan2f(-f.z,f.x)};
   for(int j=0;j<3;j++)if(j==0?c<2:j==1?(c&1):c==2)m.part(.222f,2.92f-.36f*j,0,.02f,.2f,.2f,j==0?0xff2012u:j==1?0xffa510u:0x16fa71u,Actors::lamp);
  }
 }
}
// A link of a roundabout between two of its arms. Nothing else has its speed.
static bool onRing(int lane){if(lane<0)return false;auto& l=World::lanes[lane];return l.junction<0&&l.speed>6.9f&&l.speed<7.1f&&l.next[0]>=0&&World::lanes[l.next[0]].junction>=0;}
static float reach(int slot){return Coach::Street::plan(merseyFirst+slot).l;}
}
#include "traffic_flow.inc"
namespace WorldTraffic {
static void step(float dt){
 using namespace Actors;
 if(!World::head.lanes)return;
 // Who holds each junction, worked out afresh from the drivers themselves.
 static U (*busy)[32];static int held[2*merseySlots],holds;
 const int junctions=int(World::head.junctions);
 if(!busy)busy=(U(*)[32])alloc(size_t(junctions+1)*sizeof busy[0]);
 for(int i=0;i<holds;i++)memset(busy[held[i]],0,sizeof busy[0]);
 holds=0;
 countRings();if(vast()){flowing(dt);neighbours();survey();}else{company();kerbside();}
 int cars[merseySlots],n=0,still[merseySlots],stills=0;
 for(int s=0;s<merseySlots;s++){
  auto& a=states[nRoad+s];
  if(a.hidden||(Rail::mine(role[s])&&a.committed))continue;
  if(!a.committed){if(!Rail::mine(role[s]))a.panic=0;if(!(dents[nRoad+s].missing&(1u<<Coach::Street::Floor)))still[stills++]=nRoad+s;continue;}
  if(a.light>=World::head.lanes){a.committed=false;a.cruise=0;continue;}
  cars[n++]=s;
  int hold=World::lanes[a.light].junction>=0?int(a.light):(a.bay&4)?follow(a.light,a.bay&3):-1;
  if(hold>=0){auto& l=World::lanes[hold];if(l.junction>=0&&l.junction<junctions){++busy[l.junction][l.index&31u];held[holds++]=l.junction;}}
 }
 // Leave the middle free: go only when there is room on the far side.
 auto room=[&](int slot,int way){
  auto& me=states[nRoad+slot];auto& through=World::lanes[way];int out=follow(way,choice(slot,way,me.stride));
  if(out>=0)for(int j=0;j<n;j++){
   auto& o=states[nRoad+cars[j]];if(cars[j]==slot)continue;
   float at=int(o.light)==out?o.t:int(o.light)==way&&o.speed<3?o.t-through.length:1e9f;
   if(at-reach(cars[j])+o.speed*o.speed*.1f<2*reach(slot)+2.5f)return false;
  }
  return true;
 };
 for(int c=0;c<n;c++){
  int slot=cars[c],id=nRoad+slot;auto& a=states[id];auto& d=dents[id];U k=seeds[id].kind;
  if(d.disabled||d.drop>0||d.missing||d.fire>0){a.committed=false;a.brake=true;a.check=a.cruise=0;continue;}
  auto& car=Coach::Street::plan(k);const auto& lane=World::lanes[a.light];Unit* const unit=vast()?unitIn(slot):nullptr;const bool blue=called(unit);
  float left=lane.length-a.t,brisk=.92f+.02f*((slot*7)%8);
  float target=lane.speed*brisk*(bus(k)?.86f:1.f),gap=100;auto& reason=why[slot];reason={};
  auto limit=[&](float g,int cause,int other){if(g<gap){gap=g;reason.cause=cause;reason.other=other;}};
  if(blue)target=mx(target,mn(24,lane.speed*(lane.junction<0?1.65f:1.25f)));
  int next=follow(a.light,a.bay&3);
  const bool round=onRing(int(a.light));
  // The exit is full: once more round.
  if(round&&!blue&&!(a.bay&4)&&next>=0&&circle(next)<0&&left<12&&!room(slot,next)){a.bay=B((a.bay&~3)|roundAgain(int(a.light),a.bay&3u));next=follow(a.light,a.bay&3);}
  if(blue&&int(a.light)==unit->lane)gap=mx(.3f,unit->stop-a.t+1.2f);
  // Slow down in time for the bend ahead, or stop at the line for others.
  if(next<0)gap=mn(gap,left);
  else{
   auto& ahead=World::lanes[next];
   target=mn(target,__builtin_sqrtf(ahead.speed*ahead.speed*(blue?1.5f:1.f)+6.2f*mx(0,left-1)));
   // Held up on the way to the line, and now it is red: leave to go has lapsed.
   if(lane.junction<0&&ahead.junction>=0&&(a.bay&4)&&!blue&&!goes(ahead,left-car.l,a.speed)&&left-car.l>.6f+a.speed*a.speed*.09f)a.bay&=~4;
   if(lane.junction<0&&ahead.junction>=0&&!(a.bay&4)&&left<3+a.speed*a.speed*.16f+car.l){
    bool clear=ahead.junction<junctions;
    // Red means stop, and so does amber if there is still room to.
    if(!blue&&!goes(ahead,left-car.l,a.speed))clear=false;
    // Only the first in the queue may ask.
    if(!blue)for(int j=0;j<n&&clear;j++)if(j!=c&&states[nRoad+cars[j]].light==a.light&&states[nRoad+cars[j]].t>a.t)clear=false;
    if(clear)for(int j=0;j<32;j++)if((ahead.conflicts>>j&1u)&&busy[ahead.junction][j]&&!(blue&&a.cruise>1.5f)){clear=false;break;}
    // A bus or lorry swings wide on a turn and needs the junction to itself.
    auto swings=[&](int s,const World::Lane& l){return l.speed<9&&reach(s)>4.4f;};
    if(clear&&!blue&&!round){
     const bool wide=swings(slot,ahead);
     for(int j=0;j<n&&clear;j++)if(j!=c){
      auto& o=states[nRoad+cars[j]];const int in=World::lanes[o.light].junction>=0?int(o.light):(o.bay&4)?follow(o.light,o.bay&3):-1;
      if(in>=0&&World::lanes[in].junction==ahead.junction&&!(a.cruise>12&&o.speed<.2f)&&(wide||swings(cars[j],World::lanes[in])))clear=false;
     }
    }
    // Going round they close up; the circle is never let fill, so there is always a gap to move into.
    // Whoever stands out in the road at the line is in the way of those leaving, and goes first.
    clear=clear&&(blue||(round&&circle(next)>=0)||(room(slot,next)&&(circleOpen(next)||(a.cruise>6&&a.panic>.25f))));
    // Bit 5 of the index marks the road with the right of way: the main road,
    // or traffic already going round. Everyone else looks along it first.
    const bool major=ahead.index&32u;
    if(clear&&!major&&!blue)for(int j=0;j<n&&clear;j++)if(j!=c){
     auto& o=states[nRoad+cars[j]];if(World::lanes[o.light].junction>=0||o.speed<.6f)continue;
     const int way=follow(o.light,o.bay&3);if(way<0||World::lanes[way].junction!=ahead.junction||!(World::lanes[way].index&32u))continue;
     if(halted(World::lanes[way]))continue;
     if((ahead.conflicts>>(World::lanes[way].index&31u)&1u)&&World::lanes[o.light].length-o.t<5+o.speed*(1.1f+ahead.length/mx(4.f,ahead.speed)))clear=false;
    }
    // Whoever has waited much longer goes first, if there is room for them.
    if(clear&&!blue&&!round)for(int j=0;j<n;j++){
     auto& o=states[nRoad+cars[j]];if(j==c||o.cruise<a.cruise+(major?25:5)||(o.bay&4))continue;
     int way=follow(o.light,o.bay&3);if(way<0||World::lanes[way].junction!=ahead.junction||halted(World::lanes[way]))continue;
     if((ahead.conflicts>>(World::lanes[way].index&31u)&1u)&&room(cars[j],way)){clear=false;break;}
    }
    if(clear){a.bay|=4;a.cruise=0;if(!round)joined(next);++busy[ahead.junction][ahead.index&31u];held[holds++]=ahead.junction;}
    else{limit(left-car.l-.4f,1,ahead.junction);if(a.speed<.3f)a.cruise=mn(a.cruise+dt,190);}
   }
  }
  // The vehicle in front, on this lane or the next. With the siren on they are
  // passed down the middle, slowly while they move over.
  float past=0,outMost=2.05f;
  if(blue){ // between two rows of parked cars nobody gets by: everyone drives on ahead instead
   const V along=sample(a.light,a.t).f,side={-along.z,0,along.x},line=a.p-side*a.panic;
   for(int j=0;j<stills;j++){auto& o=states[still[j]];const V rel=o.p-line;if(sq(rel)>40*40)continue;auto& t=Coach::Street::plan(seeds[still[j]].kind);const float f=dot(rel,along),s=dot(rel,side),same=ab(dot(o.dir,along)),wide=same*t.w+(1-same)*t.l,deep=same*t.l+(1-same)*t.w;if(s>1.2f&&f>-(car.l+deep+1)&&f<34)outMost=mn(outMost,s-wide-car.w-.2f);}
   unit->narrow=outMost<1.45f;unit->room=mx(0,outMost);}
  for(int j=0;j<n;j++){
   if(j==c||(slot==dozing&&cars[j]==unseen))continue;
   auto& o=states[nRoad+cars[j]];
   float to=o.light==a.light?o.t-a.t:int(o.light)==next?left+o.t:-1;
   if(blue&&(!unit->narrow||outMost-o.panic>car.w+Coach::Street::plan(seeds[nRoad+cars[j]].kind).w+.08f)&&!called(unitIn(cars[j]))&&(lane.junction>=0||o.panic<.6f)){if(to>-8&&to<46){past=outMost;if(to<18)target=mn(target,9+.3f*mx(0,to));}continue;}
   if(to>0||(to==0&&cars[j]>slot))limit(to-car.l-reach(cars[j])-(lane.speed<4||World::lanes[o.light].speed<4?.2f+.5f*mx(car.l,reach(cars[j])):0.f),2,cars[j]);
  }
  if(vast()&&role[slot]<=Moving&&!paused&&!blue&&slot!=dozing){const float g=ahead(Moving-role[slot],next,left);if(g<1e8f)limit(g,2,-3);}
  // Look along the lane, not along a body that is leaning to pull out.
  V along=sample(a.light,a.t).f,side={-along.z,0,along.x},line=a.p-side*a.panic;float pull=past;
  auto obstacle=[&](V q,V f,float l,float w,int other){
   V rel=q-a.p;float ahead=dot(rel,along);
   if(ahead<=0||ahead>41||ab(rel.y)>car.roof+1.83f)return;
   float across=ab(dot(rel,side)),parallel=ab(dot(along,f)),cross=ab(dot(side,f));
   if(across>=car.w+parallel*w+cross*l+.126f)return;
   limit(ahead-car.l-parallel*l-cross*w,3,other);
  };
  if(!blue)for(int q=0;q<cordonN;q++)obstacle(cordons[q].p,cordons[q].f,.35f,cordons[q].w,-4);
  if(slot!=dozing)for(int q=0;q<(blue?plainN:walkersN);q++)obstacle(walkers[q],along,.45f,1.0f,-7);
  for(int q=0;q<Live::Horse::about_;q++)obstacle(Live::Horse::aboutAt[q],Live::Horse::aboutWay[q],1.55f,.75f,-6); // nobody drives into a horse
  // The road is known to be shut further on. Whoever is not among the first keeps
  // back far enough to turn round.
  if(blockN&&vast())for(int k=0;k<2;k++){const int on=k?next:int(a.light);const Block* b=barAhead(on,k?-1.f:a.t);if(!b)continue;if(b->kind==Tape&&unit)continue;limit(mx(.3f,b->t0-a.t+(k?lane.length:0)-car.l-1.2f),3,-5);break;}
  if(placeIn[slot]>queueMost&&reason.cause==2&&!blue)limit(gap-(car.l>3.3f?0.f:4.5f),2,reason.other);
  // Pull out round anything standing at the kerb, if that leaves the other
  // side of the road free. Otherwise wait behind it.
  constexpr float reachOut=1.96f;
  // A long one steers out gently: its front corner swings wider than its path.
  const float steer=mn(.24f,.93f/car.l),runUp=mx(5.4f,1.15f/steer);
  auto oncoming=[&](float ahead,float out,bool leaning=false){
   out=mx(reachOut,out+car.l*steer);
   for(int j=0;j<n;j++)if(j!=c){
    auto& o=states[nRoad+cars[j]];if(leaning&&o.panic<.1f)continue;V rel=o.p-line;float f=dot(rel,along),s=dot(rel,side);
    // Anyone coming round a turning head will be oncoming in a moment.
    auto& way=World::lanes[o.light];if(way.speed<4&&o.t>way.length*.35f&&f>-4&&f<ahead&&s<9)return true;
    // Two drivers waiting for each other: one of them goes first.
    if(o.speed<.2f&&o.panic<.1f&&slot<cars[j])continue;
    if(dot(o.dir,along)<-.7f&&f>-4&&f<ahead+o.speed*(leaning?5.f:1.5f)&&s>1&&s<6.5f&&s-out-Coach::Street::plan(seeds[nRoad+cars[j]].kind).w-car.w<.12f+(o.panic>.1f?o.panic:0))return true;
   }
   return false;
  };
  for(int j=0;j<stills;j++){
   auto& o=states[still[j]];if(sq(o.p-a.p)>42*42)continue;
   auto& t=Coach::Street::plan(seeds[still[j]].kind);V rel=o.p-line;
   float f=dot(rel,along),s=dot(rel,side),same=ab(dot(o.dir,along)),wide=same*t.w+(1-same)*t.l,deep=same*t.l+(1-same)*t.w;
   float need=s+wide+car.w+.2f;
   if(s<0&&need<=0)continue; // well clear at the kerb
   if(blue&&need<2.6f&&f<34){pull=mx(pull,need);if(a.panic>need-.35f)continue;}
   if(s<.4f&&need<=reachOut&&lane.junction<0&&lane.speed>7&&same>.9f){
    if(f<-(car.l+deep+1.2f))continue;
    if(f>16+a.speed*1.1f+car.l)continue;
    // Start only with room to get right past, so nobody stops halfway.
    float past=f+deep+car.l+2.5f;bool room=a.panic>need-.25f||f<deep||(need<2.15f-car.w&&!oncoming(f+34+a.speed*2,need,true));
    if(!room){
     room=!oncoming(f+34+a.speed*2,need);
     for(int q=0;q<n&&room;q++)if(q!=c){
      auto& v=states[nRoad+cars[q]];V r=v.p-line;float at=dot(r,along)-reach(cars[q]);
      if(ab(dot(r,side))<2&&dot(v.dir,along)>.7f&&at>0&&at+v.speed*v.speed*.1f-car.l<past)room=false;
     }
    }
    if(room){pull=mx(pull,need);if(a.panic<need-.12f)limit(mx(.34f,f-car.l-deep-.8f),3,still[j]-nRoad);continue;}
    // Room is needed to steer out from a standstill.
    limit(mx(.34f,f-car.l-deep-need*runUp-1),4,still[j]-nRoad);continue;
   }
   obstacle(o.p,o.dir,t.l,t.w,still[j]-nRoad);
  }
  // Give way to someone already out in the road.
  if(a.panic<.3f)for(int j=0;j<n;j++)if(j!=c){
   auto& o=states[nRoad+cars[j]];if(o.panic<2.2f-Coach::Street::plan(seeds[nRoad+cars[j]].kind).w)continue;
   V rel=o.p-line;float f=dot(rel,along),s=dot(rel,side);auto& t=Coach::Street::plan(seeds[nRoad+cars[j]].kind);
   if(f>0&&f<45&&dot(o.dir,along)<-.7f&&s>0&&s<car.w+t.w+.15f)limit(mx(.3f,f-car.l-t.l-9),4,cars[j]);
  }
  // Somebody is coming through: over to the left and nearly stop.
  // Between rows of parked cars they go up on the kerb, where there is nothing on it.
  bool aside=false;if(!blue&&vast())for(auto& u:units)if(u.stage==Driving&&flow[u.flow].slot>=0){
   auto& o=states[nRoad+flow[u.flow].slot];const V rel=o.p-a.p;const float f=dot(rel,along),s=ab(dot(rel,side));if(s>7||f>90||f<-150||ab(rel.y)>4)continue;
   if(dot(o.dir,along)>.6f?f<6:f>-6&&dot(o.dir,along)<-.6f){
    const float tight=f<0&&u.narrow?mn(1.75f,car.w+Coach::Street::plan(merseyFirst+flow[u.flow].slot).w+.2f-u.room):0;float over=mx(.62f,tight);
    if(over>.7f&&(barred(line-side*over+along*1.2f+V{0,1.15f,0},{car.w*.9f,.5f,car.w*.9f})||barred(line-side*over-along*1.2f+V{0,1.15f,0},{car.w*.9f,.5f,car.w*.9f})))over=.62f;
    for(int j=0;j<stills&&over>.7f;j++){auto& q=states[still[j]];const V r=q.p-line;if(sq(r)<90&&dot(r,side)<0&&ab(dot(r,along))<car.l+Coach::Street::plan(seeds[still[j]].kind).l+1)over=.62f;}
    // With nowhere to go to, they drive on until there is.
    const bool stay=u.narrow&&f<0&&over<tight-.1f;target=mn(target,lane.junction>=0?6.f:f<-90?9.f:f<-26||f>32?5.f:stay?8.f:2.2f);if(pull<=0&&lane.junction<0){pull=-over;aside=f>-60;}}
  }
  if(user.mode==2){
   auto& driver=Coach::Street::plan(Road::spec(motorChoice).mesh);
   obstacle(user.eye-V{0,1.12f,0},forward(user.yaw),driver.l,driver.w,-1);
  }else if(user.mode==1)obstacle(user.eye-V{0,1.65f,0},a.dir,.39f,.38f,-2);
  if(secondView)obstacle(Actors::guest-V{0,1.65f,0},a.dir,.39f,.38f,-2);
  if((simTick+slot)%8==0){
   float ahead=car.l+.22f+mn(2.1f,a.speed*.155f);
   const float over=unit?.42f:0; // they take what is strewn about in their stride
   if(ahead<left||next<0?blocked(int(a.light),a.t+ahead,car.roof,car.w*.82f,over):blocked(next,ahead-left,car.roof,car.w*.82f,over))a.hold=clockTime+.32f;
   // And as far as it takes to stop, a little farther along each time.
   if(vast()&&a.speed>3){const float stop=car.l+2+a.speed*a.speed*.115f,t=ahead+(stop-ahead)*(.34f+.33f*float((simTick+slot)/8%3));const int on=t<left||next<0?int(a.light):next;const float s=on==next&&t>=left?t-left:a.t+t;if(s<World::lanes[on].length&&!barAhead(on,s-3)&&blocked(on,s,car.roof,car.w*.70f,over))note(on,s+.6f,s+1.7f,Lying);}
  }
  if(slot==dozing)target=mn(target,6.2f);
  if(a.hold>clockTime)target=0;
  reason.gap=gap;reason.pull=pull;
  if(gap<36)target=mn(target,__builtin_sqrtf(mx(0,9.1f*(gap-1.27f))));
  float speed=Road::approach(a.speed,target,dt*(a.speed>target?5.6f:bus(k)?1.85f:3.15f));
  if(a.hold>clockTime)speed=mn(speed,mx(0,a.speed-dt*25));
  speed=mn(speed,mx(0,(gap-.33f)/dt));
  a.brake=speed<a.speed-.002f||speed<.17f;a.moving=speed>.031f;a.speed=speed;
  a.t+=speed*dt;a.stride+=speed*dt;
  if(a.t>=lane.length){
   if(next<0){a.t=lane.length;a.speed=0;}
   else{a.t-=lane.length;a.light=U(next);a.bay=vast()&&role[slot]<=Moving?turning(Moving-role[slot],U(next),choice(slot,next,a.stride)):choice(slot,next,a.stride);}
  }
  auto to=sample(a.light,a.t);
  // Steer out and back over a car's length or two, never on the spot.
  idle[slot]=speed>.05f||reason.cause==1?0:idle[slot]+dt;
  // Someone who has stood behind a parked car for a while edges round it.
  const float edge=idle[slot]>5&&reason.cause>=3?dt*.3f:aside&&speed<2?dt*.8f:0;
  float slide=clamp(pull-a.panic,-speed*dt*.19f-edge*.5f,speed*dt*steer+edge);a.panic+=slide;
  V across={-to.f.z,0,to.f.x};float lean=speed*dt>.0005f?slide/(speed*dt):0;
  // A long one keeps in towards the corner, clear of anyone waiting there.
  const auto& on=World::lanes[a.light];float tuck=0;
  if(car.l>4.4f&&on.junction>=0&&on.speed<9){
   const V in=sample(a.light,0).f,out=sample(a.light,on.length).f;
   tuck=clamp(in.x*out.z-in.z*out.x,-1,1)*.36f*mn(1,mn(a.t,on.length-a.t)*.8f);
  }
  a.p=to.p+across*(a.panic+tuck);const V was=a.dir,now=norm(to.f+across*(a.dwell=Road::approach(a.dwell,lean,dt*.55f)));
  // Where one road joins another the corner is taken over a few moments.
  a.dir=dot(was,now)<.9985f&&dot(was,now)>.5f?norm(was*.65f+now*.35f):now;
  // The back of a long one follows its wheels round instead of swinging out.
  if(car.l>4.4f&&dot(was,now)>.5f)a.dir=norm(was+(now-was)*mn(1,speed*dt*1.4f));
  a.check=clamp(atan2f((car.front+car.rear)*to.bend,1.f)+a.dwell*.8f,-.7f,.7f);
 }
}
// A car picked from the menu arrives beside the player, wherever it was.
static bool bring(int slot){
 using namespace Actors;
 int id=nRoad+slot;auto& a=states[id];
 if(dents[id].disabled||(!a.hidden&&sq(a.p-user.eye)<20*20))return !a.hidden;
 int was=motorChoice;motorChoice=Road::choices+slot;bool found=false;V f=forward(user.yaw);
 for(int j=0;j<240&&!found;j++){
  float turn=j*2.4f,r=2+j*.14f;V p=user.eye+V{r*sinf(turn),1.2f,r*cosf(turn)};
  p.y=level(p,9.f);if(p.y<user.eye.y-4||!motorFits(p,user.yaw))continue;
  a={};a.sign=1;a.parked=true;a.p=p;a.dir=f;a.stamp=clockTime;dents[id]={};found=true;
 }
 motorChoice=was;return found;
}
}
