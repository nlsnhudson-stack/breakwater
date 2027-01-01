#include "hangar06.inc"
static bool scheduled07(const State& a){
 for(auto& jet:Airline::live.jets)if(&jet==&a)return true;
 return false;
}
struct Contacts{
 int cooldown[planes][planes],pairs,incidents,blocked;
} contacts,savedContacts;
State savedSecond;
static void unbind(int who,State* except=nullptr){
 State* p=aboard(who);if(!p||p==except)return;
 auto& a=*p;
 if(a.pilot==who+1){a.pilot=0;a.pitchStick=a.bankStick=a.rudder=a.thrust=0;a.braking=0;}
 a.walkers[who]={};
}
void releaseSeat(int who){unbind(who);}
void reset(){
 feed06[0]=feed06[1]={};book={};plane={};second={};pending=-1;contacts={};Airline::reset();
 // Planes left at the airport of a map, with their engines off.
 if(mapMode)for(U i=0;i<World::air.stands;i++){
  auto& s=World::stands[i];auto& a=book.retired[book.count++];a={};a.model=inService(int(s.model));a.exists=1;
  for(auto& k:a.spar){k.health=k.area=k.moment=1;k.reach=span(a.model)*.5f;}
  a.yaw=s.yaw;a.gear=1;a.gearDown=a.grounded=a.braking=1;a.livery=int(i&1);
  a.p=streetOrigin+s.p+V{0,fleet[a.model].spec.height+.03f,0};
 }
}
void remember(){savedBook=book;snapshot=plane;savedSecond=second;Airline::saved=Airline::live;contacts.blocked=Apron::blocked;savedContacts=contacts;}
void restore(){book=savedBook;plane=snapshot;second=savedSecond;Airline::live=Airline::saved;contacts=savedContacts;Apron::blocked=contacts.blocked;}
// Start of an aircraft payload was previously the finite float plane.p.x.
// A quiet NaN tag cannot be the start of a valid old payload.
static constexpr U aircraftPayload=0x7fc24115u,fourJets=0x7fc24114u,beforeHoles=0x7fc24113u,beforeSeats=0x7fc24112u,beforeDoors=0x7fc24111u;
bool writeState(H f){
 contacts.blocked=Apron::blocked;
 return put(f,&aircraftPayload,sizeof aircraftPayload)&&put(f,&plane,sizeof plane)&&put(f,&second,sizeof second)&&put(f,&Airline::live,sizeof Airline::live)&&put(f,&contacts,sizeof contacts)&&put(f,&book,sizeof book);
}
// A plane saved before the fleet was redrawn has other seats and other wings.
static void modernise(State& a){
 if(!a.exists||U(a.model)>=U(count))return;
 bool swapped=!offered(a.model);a.model=inService(a.model);
 for(int i=0;i<a.looseCount&&i<fittingRoom;i++)if(a.fittings[i].item>=chairs[a.model].n)a.looseCount=i;
 if(swapped){a.looseCount=a.tears=0;for(auto& k:a.spar)k.reach=span(a.model)*.5f;for(auto& w:a.walkers)w={};}
}
static bool validateAir(const State& a){
 float mask=a.spar[1].station;
 if(!(mask>=0&&mask<=65535&&mask==float(U(mask))))return false;
 for(int k=4;k<=5;k++)if(!(a.spar[k].station>=0&&a.spar[k].station<=14))return false;
 if(U(a.model)>=count||U(a.exists)>1||U(a.pilot)>2u*U(a.exists)||!(len(a.p)<17000&&len(a.v)<780&&ab(a.pitch)<2&&ab(a.yaw)<1e6f&&ab(a.bank)<8&&ab(a.gear)<=1&&ab(a.throttle)<=1))return false;
 if(U(a.livery)>1||U(a.door)>1||!(a.swing>=0&&a.swing<=1))return false;
 for(auto& w:a.wings)if(!(len(w.bend)<100&&len(w.rate)<1000&&len(w.set)<100&&len(w.scar)<200&&w.depth>=0&&w.depth<=1))return false;
 for(auto& b:a.piece)if(U(b.away)>2||(b.away&&!(len(b.p)<18000&&len(b.v)<980&&len(b.omega)<100&&len(b.pivot)<100&&b.mass>0&&b.mass<500)))return false;
 if(a.piece[0].away||(a.snapped&&!a.piece[1].away)||U(a.looseCount)>fittingRoom)return false;
 for(int i=6;i<wingEnd;i++)if(a.piece[i].away){
  auto& p=a.piece[i];
  if(!(p.lo>0&&p.lo<p.hi&&p.hi<=.561f*span(a.model))||(i>=8&&!a.piece[i-2].away))return false;
 }
 auto& bay=a.piece[aftBay];
 if(bay.away&&!(a.snapped&&bay.lo==a.seam&&bay.lo>0&&bay.hi>bay.lo&&bay.hi<length(a.model)*.5f))return false;
 for(int i=0;i<a.looseCount;i++){
  auto& f=a.fittings[i];if(f.item>=chairs[a.model].n||!(len(f.body.p)<18000&&len(f.body.v)<960)||f.part>2||(i&&(f.item<a.fittings[i-1].item||(f.item==a.fittings[i-1].item&&f.part<=a.fittings[i-1].part))))return false;
 }
 if(U(a.tears)>skinSlots07||U(a.braceCount)>24||!(len(a.omega)<100&&a.crush>=0&&a.crush<14&&len(a.impactV)<820&&len(a.impactSite)<18000))return false;
 for(auto& s:a.walkers)if(U(s.inside)>1||!(len(s.local)<160&&len(s.v)<780&&ab(s.pitch)<2&&ab(s.yaw)<1.e6f))return false;
 return !(a.pilot&&a.walkers[a.pilot-1].inside);
}
// There used to be room for ten loose seats, and all of them were out in the world.
static bool tenSeats(H f,State& a,int end){
 struct {Debris body;U item;} old[10];if(!get(f,old,sizeof old))return false;for(int i=0;i<10;i++){a.fittings[i].body=old[i].body;a.fittings[i].item=old[i].item;}
 constexpr int from=__builtin_offsetof(State,looseCount);return get(f,(B*)&a+from,end-from);
}
// And there was room for only thirty two holes.
constexpr int holes32=__builtin_offsetof(State,hole)+32*sizeof(Tear),pastHoles=__builtin_offsetof(State,walkers);
static_assert(pastHoles==__builtin_offsetof(State,hole)+sizeof(State::hole));
static bool oldHead(H f,State& a,int end){return get(f,&a,holes32)&&get(f,(B*)&a+pastHoles,end-pastHoles);}
static bool fewHoles(H f,State& a){a={};return oldHead(f,a,sizeof(State));}
static bool fewSeats(H f,State& a){a={};return oldHead(f,a,__builtin_offsetof(State,fittings))&&tenSeats(f,a,sizeof(State));}
// The same, before the aircraft had doors.
static bool doorless(H f,State& a){a={};return oldHead(f,a,__builtin_offsetof(State,fittings))&&tenSeats(f,a,__builtin_offsetof(State,door));}
// Before the extra fracture slots, every airframe stored ten Debris
// entries. The oldest records also had only ten cabin tears.
static bool legacyPlane07(H f,State& a,bool legacy,const U* first=nullptr){
 a={};
 constexpr int head=__builtin_offsetof(State,piece)+oldPieces*sizeof(Debris);
 constexpr int spar=__builtin_offsetof(State,spar);
 constexpr int tail=__builtin_offsetof(State,walkers);
 int end=legacy?__builtin_offsetof(State,hole)+10*sizeof(Tear):holes32;
 if(first)memcpy(&a,first,sizeof(U));
 int used=first?sizeof(U):0;
 return get(f,(B*)&a+used,head-used)&&get(f,&a.spar,end-spar)&&get(f,&a.walkers,__builtin_offsetof(State,fittings)-tail)&&tenSeats(f,a,__builtin_offsetof(State,door))&&
        U(a.tears)<=U(legacy?10:32);
}
// Until the flights that only pass over there were four airliners, and the
// tables of who touched whom were that much smaller. The others start afresh.
constexpr int jetsThen=4,planesThen=jetsThen+2,roomThen=planesThen+retained;
struct ContactsThen {int cooldown[planesThen][planesThen],pairs,incidents,blocked;};
constexpr int afterRetired=__builtin_offsetof(FlightBook,count),holdThen=(roomThen*roomThen+3)/4*4;
template<class One> static bool restThen(H f,One one){
 static Airline::Fleet now_;now_=Airline::live;const bool shut=Apron::blocked;Airline::reset();Airline::saved=Airline::live;Airline::live=now_;Apron::blocked=shut;
 for(int i=0;i<jetsThen;i++)if(!one(Airline::saved.jets[i]))return false;
 ContactsThen old;if(!get(f,Airline::saved.route,jetsThen*sizeof(Airline::Plan))||!get(f,&Airline::saved.ticks,sizeof(int))||!get(f,&old,sizeof old)||!get(f,&savedBook,__builtin_offsetof(FlightBook,retired)))return false;
 savedContacts={};savedContacts.pairs=old.pairs;savedContacts.incidents=old.incidents;savedContacts.blocked=old.blocked;for(int i=0;i<planesThen;i++)for(int j=0;j<planesThen;j++)savedContacts.cooldown[i][j]=old.cooldown[i][j];
 for(auto& a:savedBook.retired)if(!one(a))return false;
 static B hold[holdThen];if(!get(f,&savedBook.count,__builtin_offsetof(FlightBook,hold)-afterRetired)||!get(f,hold,holdThen))return false;
 memset(savedBook.hold,0,sizeof savedBook.hold);auto place_=[](int i){return i<planesThen?i:i-planesThen+planes;};for(int i=0;i<roomThen;i++)for(int j=0;j<roomThen;j++)savedBook.hold[place_(i)][place_(j)]=hold[i*roomThen+j];
 return true;
}
bool readState(H f,bool legacy){
 U first;if(!get(f,&first,sizeof first))return false;
 if(!legacy&&(first==beforeDoors||first==beforeSeats||first==beforeHoles||first==fourJets)){
  auto one=[&](State& a){return first==fourJets?get(f,&a,sizeof a):first==beforeHoles?fewHoles(f,a):first==beforeSeats?fewSeats(f,a):doorless(f,a);};
  if(!one(snapshot)||!one(savedSecond)||!restThen(f,one))return false;
 }else if(legacy||first!=aircraftPayload){
  auto one=[&](State& a){return legacyPlane07(f,a,legacy);};
  if(!legacyPlane07(f,snapshot,legacy,&first)||!one(savedSecond)||!restThen(f,one))return false;
 }else if(!get(f,&snapshot,sizeof snapshot)||!get(f,&savedSecond,sizeof savedSecond)||!get(f,&Airline::saved,sizeof Airline::saved)||!get(f,&savedContacts,sizeof savedContacts)||!get(f,&savedBook,sizeof savedBook))return false;
 modernise(snapshot);modernise(savedSecond);for(auto& a:Airline::saved.jets)modernise(a);for(int i=0;i<mn(int(retained),savedBook.count);i++)modernise(savedBook.retired[i]);
 if(U(savedBook.count)>retained||U(savedBook.parked)>1)return false;
 if(savedBook.parked&&(!(len(savedBook.car.eye)<16000&&ab(savedBook.car.yaw)<1e6f)||U(savedBook.carState.choice)>=Road::choiceCount()||!motorValid(savedBook.carState.panel)))return false;
 for(int i=0;i<2;i++)if(!originValid(savedBook.start[i])||!originValid(savedBook.approach[i])||(savedBook.approach[i].valid&&savedBook.approach[i].mode>=4))return false;
 for(int i=0;i<savedBook.count;i++){
  auto& a=savedBook.retired[i];if(!a.exists||!validateAir(a)||a.pilot||a.walkers[0].inside||a.walkers[1].inside)return false;
 }
 if(!validateAir(snapshot)||!validateAir(savedSecond)||!Airline::valid(Airline::saved))return false;
 for(auto& a:Airline::saved.jets)if(!validateAir(a)||a.tears>serviceSlots07||a.pilot||a.walkers[0].inside||a.walkers[1].inside)return false;
 for(int i=0;i<2;i++)if(has(snapshot,i)&&has(savedSecond,i))return false;
 return true;
}
bool launch06(int who,int model,bool alongside,const Origin* target=nullptr){
 auto* partner=aboard(1-who);
 auto& slot=partner?opposite(*partner):(who?second:plane);
 if(slot.exists&&book.count>=retained){notice("Aircraft limit reached    /    Previous flights kept");return false;}
 State a={};
 auto& other=opposite(slot);
 Bind use(a);const int startWas=startMode;const bool strip=mapMode&&startMode==1&&World::air.half>0;if(mapMode)startMode=2;startBody(model);startMode=startWas;a.pilot=who+1;
 if(strip){
  // Lined up at the end of the runway, engines turning over, facing the town.
  Airline::makeWay();a.yaw=1.57079633f;a.pitch=a.bank=0;a.v={};a.gear=a.gearDown=1;a.throttle=0;a.rpm=.19f;a.grounded=1;
  a.p={streetOrigin.x+World::air.x-World::air.half+12+.5f*length(a.model),.3f,Apron::centreZ()};
  a.p.y=mx(-4.f,runway({a.p.x,2.f,a.p.z},6))+fleet[a.model].spec.height+.07f;
  notice(single[a.model]?"Runway    /    W   Throttle    Down arrow   Lift off":"Runway    /    W   Throttle    Down arrow   Lift off    V   Cabin");
 // Otherwise come in over the town, already flying.
 }else if(mapMode){a.p=streetOrigin+World::head.start+(World::air.jets?V{0,340,1500}:V{0,95,560});a.v=V{0,0,-1}*mx(len(a.v),speed(model)*.5f);a.yaw=a.pitch=a.bank=0;}
a.livery=(&slot==&second);
 if(target){
  a.p=target->player.eye;a.yaw=target->player.yaw;a.pitch=target->player.pitch;
  a.bank=target->bank;a.v=target->velocity;
 }else{
 if(alongside&&other.exists&&!other.crashed&&!other.grounded&&other.p.y>32){
  auto q=other.orient();float lane=mx(24,.5f*(span(a.model)+span(other.model))+12);
  a.p=other.p+q.x*(lane*(who?1.f:-1.f))+q.z*(.57f*length(other.model))+V{0,4,0};
  a.v=other.v;a.yaw=other.yaw;a.pitch=other.pitch;a.bank=other.bank;
  a.gear=a.gearDown=a.assist=a.grounded=0;a.engine=1;
  a.throttle=clamp((len(a.v)/speed(a.model)-.16f)*6/7,.16f,1);a.rpm=.18f+.82f*a.throttle;
 }else if(other.exists&&len(other.p-a.p)<mx(72,span(a.model)+span(other.model))){
  if(a.grounded)a.p.x+=98;
  else if(a.assist){a.p.x-=280;a.p.y+=16;}
  else a.p+=a.orient().x*(who?68.f:-68.f)+V{0,18,0};
 }
 for(int j=2;j<planes;j++)if(len(a.p-at(j).p)<.53f*(span(a.model)+span(at(j).model))+8){
  if(a.grounded)a.p.x+=106;else a.p.y+=67;
 }
 }
 V intended=a.p;
 if((slot.exists||target||Phys::pieces||book.count)&&!findRoom06(a,who)){notice("Start obstructed   /   Try a nearby respawn");return false;}
 unbind(who);
 if(slot.exists){
  int index=planes+book.count;
  book.retired[book.count++]=slot;
  for(int j=0;j<index;j++)book.hold[j][index]=0;
 }
 if(!who){watching=false;}
 if(!who){
  keepPassenger();
 }else{ShipGuest::reset();passengerCar=false;book.parked=0;}
 slot=a;
 if(!target)storeAir(who,slot);
 int id=(&slot==&plane?0:1);
 for(int j=0;j<planes;j++)contacts.cooldown[id][j]=0;
 for(int j=planes;j<totalPlanes();j++)book.hold[id][j]=0;
 contacts.cooldown[0][1]=0;
 auto& u=who?guest:user;u={a.p,a.yaw,a.pitch,0,0,0,bool(a.grounded)};
 if(who){Actors::guest=u.eye;notice("P2   /   Flight deck    I K throttle    J L roll    Arrows pitch + yaw");}
 if(len(a.p-intended)>.1f)notice("Start occupied   /   Nearest clear flight path");
 return true;
}
// Get into a plane that is standing about. The one you had is left where it is.
static bool take(int who,int best);
bool climbIn(){
 int best=-1;float nearest=1e9f;
 for(int k=0;k<book.count;k++){
  auto& b=book.retired[k];if(!b.exists||b.crashed||len(b.v)>4)continue;
  const V l=b.orient().inverse(user.eye-b.p);const float side=mx(0,ab(l.x)-fleet[b.model].spec.radius),along=mx(0,ab(l.z)-length(b.model)*.5f);
  const float d=side+along;if(ab(l.y)>12||d>7||d>=nearest)continue;nearest=d;best=k;
 }
 if(best<0||!take(0,best))return false;
 plane.pilot=1;plane.braking=0;plane.engine=1;plane.livery=0;
 user={plane.p,plane.yaw,plane.pitch,0,0,0,bool(plane.grounded)};storeAir(0,plane);
 notice("W   Throttle    Down arrow   Lift off    A/D   Roll    F   Exit");
 return true;
}
// Brings a standing aircraft into the player's own place and puts theirs in its stead.
static bool take(int who,int best){
 if(aboard(1)==&plane)return false;
 static State kept;kept=book.retired[best];
 if(plane.exists)book.retired[best]=plane;else{book.retired[best]=book.retired[book.count-1];--book.count;}
 for(int j=0;j<capacity06;j++)for(int k=planes;k<capacity06;k++)book.hold[j][k]=0;
 for(int j=0;j<planes;j++)contacts.cooldown[0][j]=0;
 watching=passengerCar=false;plane=kept;plane.livery=0;return true;
}
#include "plane_board.inc"
#include "wreck_ways.inc"
void launch(int who,int model,bool alongside){launch06(who,model,alongside);}
void spawn(int index){launch(0,index);}
void followService(int who,int model,int service){
 bool first=!book.start[who].valid||(who&&!book.approach[who].valid);int mode=startMode;startMode=2;bool ok=launch06(who,model,false);startMode=mode;if(!ok)return;
 auto& a=forSeat(who);auto& jet=Airline::live.jets[service];
 auto q=jet.orient();float lane=.5f*(span(jet.model)+span(model))+9;
 a.p=jet.p+q.rotate({who?-lane:lane,9,68});a.yaw=jet.yaw;a.pitch=jet.pitch;
 float pace=mx(speed(model)*.52f,len(jet.v)+14);
 a.v=-q.z*pace;a.throttle=clamp((pace/speed(model)-.16f)*6/7,.2f,1);
 storeAir(who,a);if(first)book.start[who]=book.approach[who];auto& u=who?guest:user;u.eye=a.p;u.yaw=a.yaw;u.pitch=a.pitch;
 notice("Traffic in sight   /   C cockpit    Right drag to look");
}
int findTraffic(){
 int best=-1;float score=1e9f;
 for(int i=0;i<Airline::n;i++){
  auto& a=Airline::live.jets[i];if(Airline::released(i)||a.p.y<80||len(a.v)<48)continue;
  float d=len(a.p);if(d<score){score=d;best=i;}
 }
 return best;
}
#include "hull_pieces.inc"
#include "plane_dents.inc"
#include "solid_hull.inc"
#include "flight_harm.inc"
#include "wing_life.inc"
constexpr U liveries[]={0xffac2e,0x08c9da,0xea2822,0x55b6bd,0x8c49c6,0x62ad52,0xffac2e,0xea2822,0x55b6bd,0x08c9da,0x8c49c6,0xffac2e};
// Collect once per view. The mesh pass uploads a separate skin palette
// for each visible body. The camera's own instruments are always last.
void renderAircraft(bool shadow){
 using namespace Render::GPU;
 if(!drawAll){if(pending>=0)renderSingle(shadow);return;}
 if(!shadow)drawAll=false;
 int focus=-1;
 for(int j=0;j<2;j++){auto& a=at(j);if(a.exists&&a.cockpit&&len(::camera.eye-a.p-a.orient().rotate(pilotEye(a)))<.15f)focus=j;}
 for(int j=totalPlanes()-1;j>=-1;j--){
  if(j==focus||(j<0&&focus<0))continue;
  int i=j==-1?focus:j;auto& a=at(i);
  if(!a.exists||(!a.breaks&&len(a.p-::camera.eye)>(shadow?370:2450)))continue;
  Bind use(a);pending=-1;queueBody();if(pending<0)continue;
  int colour=i<planes?i:a.livery;if(colour){U c=liveries[colour];matrices[22].x={float(c>>16)/255.f,float(c>>8&255)/255.f,float(c&255)/255.f};matrices[22].damage=-1;
   for(int t=0;t<nslices;++t)slices[t].pose[22]=matrices[22];
  }
  renderSingle(shadow);
 }
 HullSkin::draw(shadow,liveries);
 if(!shadow)drawThings();
 Enable(CULL);BindVertexArray(boxVao);BindBufferBase(UBO,2,0);pending=-1;
}
static bool closeTo(State& a,V p,float r){
 if(!a.exists)return false;
 if(const Hulk* w=known(a)){
  auto meets=[&](const V& lo,const V& hi){return p.x+r>=lo.x&&p.x-r<=hi.x&&p.y+r>=lo.y&&p.y-r<=hi.y&&p.z+r>=lo.z&&p.z-r<=hi.z;};
  if(!meets(w->low,w->high))return false;
  // Parts lie far apart: near one of them, not just somewhere in between.
  for(int k=0;k<(w->n+7)>>3;k++)if(meets(w->lo[k],w->hi[k]))return true;
  for(int j=0;j<a.looseCount;j++)if(a.fittings[j].body.away!=3&&len(a.fittings[j].body.p-p)<r+1)return true;
  return false;
 }
 if(len(a.p-p)<r+mx(length(a.model),span(a.model)))return true;
 if(a.breaks)for(auto& d:a.piece)if(d.away&&len(d.p-p)<r+length(a.model))return true;
 for(int j=0;j<a.looseCount;j++)if(a.fittings[j].body.away!=3&&len(a.fittings[j].body.p-p)<r+1)return true;
 return false;
}
// Work out where every wreck lies, before many ask at once.
static void placeWrecks(){
 placed06=true;
 for(int i=0;i<totalPlanes();i++){auto& a=at(i);if(!a.exists||!a.crashed)continue;if(a.pilot&&hulks)for(int k=0;k<64;k++)if(hulks[k].of==&a)hulks[k].tick=-1;Bind use(a);hulk();}
}
static void leaveWrecks(){placed06=false;}
// An aircraft that has not been placed: only one may ask about it at a time.
static bool planeBeside(V p,float r){for(int i=0;i<totalPlanes();i++)if(!known(at(i))&&closeTo(at(i),p,r))return true;return false;}
bool wreckOverlap(V p,V h){
 for(int i=0;i<totalPlanes();i++){auto& a=at(i);if(closeTo(a,p,len(h))&&bodyOverlap(a,p,h))return true;}
 return News::over(p,h);
}
// Where wrecks and what came off them have come to rest, for the roads.
int wreckSpots(V* p,float* r,int most){
 int n=0;for(int i=0;i<totalPlanes();i++){auto& a=at(i);if(!a.exists||!a.crashed||a.crashAge<90||len(a.v)>.8f)continue;if(n<most){p[n]=a.p;r[n++]=mx(length(a.model),span(a.model))*.55f;}
  if(a.breaks)for(auto& d:a.piece)if(d.away&&len(d.v)<.8f&&len(d.p-a.p)>length(a.model)*.3f&&n<most){p[n]=d.p;r[n++]=length(a.model)*.4f;}}return n+News::spots(p+n,r+n,most-n);
}
float wreckFloor(V p,float down,float sole){
 float top=-1000;
 for(int i=0;i<totalPlanes();i++){auto& a=at(i);if(!closeTo(a,p,down+sole))continue;Bind use(a);top=mx(top,bodyFloor(p,down,sole));}
 return mx(top,News::floor(p,down,sole));
}
static float skinRay(const State& a,V eye,V dir,float reach,V& normal){
 const float R=fleet[a.model].spec.radius*1.45f,L=length(a.model)*.5f;
 // The stretch of the line that lies within a tube round the fuselage.
 const float A=dir.x*dir.x+dir.y*dir.y,B_=eye.x*dir.x+eye.y*dir.y,C=eye.x*eye.x+eye.y*eye.y-R*R;float t0=0,t1=reach;
 if(A<1e-9f){if(C>0)return reach;}else{const float D=B_*B_-A*C;if(D<=0)return reach;const float s=__builtin_sqrtf(D);t0=mx(t0,(-B_-s)/A);t1=mn(t1,(-B_+s)/A);}
 if(ab(dir.z)>1e-6f){const float u=(-L-eye.z)/dir.z,v=(L-eye.z)/dir.z;t0=mx(t0,mn(u,v));t1=mn(t1,mx(u,v));}else if(ab(eye.z)>L)return reach;
 if(t1<=t0)return reach;
 auto out=[&](float t){V p=eye+dir*t;const float r=CabinRush::skin(a.model,p.z,atan2f(p.y,p.x));return r<.12f?1.f:__builtin_sqrtf(p.x*p.x+p.y*p.y)-r;};
 float was=out(t0),at=t0;const float step=mx(.07f,(t1-t0)/420);
 for(float t=t0+step;;t+=step){const bool end=t>=t1;if(end)t=t1;const float now_=out(t);
  if((was>0)!=(now_>0)){float lo=at,hi=t;for(int k=0;k<9;k++){const float m=(lo+hi)*.5f;if((out(m)>0)==(was>0))lo=m;else hi=m;}const V p=eye+dir*lo;
   if(!(a.snapped&&p.z>=a.seam)&&!emptySkinOf(a,p)){normal=norm(V{p.x,p.y,0});if(was<=0)normal=-normal;return lo;}}
  if(end)return reach;was=now_;at=t;}
}
bool airportRay(V o,V d,float& reach,V& normal,const State* skip){
 bool seen=News::ray(o,d,reach,normal);
 for(int j=0;j<totalPlanes();j++){
  auto& a=at(j);if(&a==skip||!a.exists||(!a.breaks&&len(a.p-o-d*clamp(dot(d,a.p-o),0,reach))>length(a.model)))continue;
  if(len(o-a.p)<2*fleet[a.model].spec.radius&&a.pilot)continue;
  Bind use(a);auto& m=fleet[a.model];
  auto basis=a.orient();
  V eye=basis.inverse(o-a.p),dir=basis.inverse(d);
  for(U k=0;k<m.spec.joints;k++){
   auto& bone=m.joint[k];
   if(bone.role!=3||a.piece[bone.parent].away||Systems::lost(a,k))continue;
   auto& s=Systems::surfaces[a.model][k];
   if(wing(bone.parent)&&ab(s.p.x)>a.spar[bone.parent].reach)continue;
   V n,centre=wing(bone.parent)?bentWing(a,bone.parent,s.p):s.p;
   if(rayBox(eye,dir,centre,s.h,reach,n)){seen=true;normal=basis.rotate(n);}
  }
  // The fuselage is met where its skin is, not where a row of balls would put it.
  if(mapMode){const auto basis=a.orient();const V eye=basis.inverse(o-a.p),dir=basis.inverse(d);V n;const float t=skinRay(a,eye,dir,reach,n);if(t<reach){reach=t;normal=basis.rotate(n);seen=true;}}
  for(int k=0;k<m.n;k++){
   auto& p=m.samples[k];if(cutOut(a,p)||(mapMode&&!p.part&&!a.piece[fragment(a,p)].away))continue;
   V delta=probeWorld(p)-o;float mid=dot(delta,d);
   float radius=wreckRadius(p),discr=radius*radius-dot(delta-d*mid,delta-d*mid);
   if(discr<0||mid<=0)continue;
   float t=mid-__builtin_sqrtf(discr);
   if(!p.part&&t>0&&t<reach&&emptySkin(a.orient().inverse(o+d*t-a.p)))continue;
   if(t>0&&t<reach){reach=t;normal=norm(d*t-delta);seen=true;}
  }
 }
 return seen;
}
static void streetAirHit(State& a,int part,V local,V point,float radius){
 auto& m=fleet[a.model];auto q=a.orient();
 auto& s=a.spar[part];float force=clamp(radius*.31f,.08f,2.4f);
 bool surface=part>=1&&part<=3&&Systems::breakSurface(a,part,local,force);
 if(surface)force*=.18f;
 if(wing(part)){
  // Score, deflect, then separate at the actual spanwise station.
  Contact h={};h.point=point;h.local=local;h.relative=a.v;h.r=wingRadius[a.model];h.flags=4;
  stressWing(a,part,h,q.rotate({0,-.76f,1}),force,0,0);
  s.health=mx(.01f,s.health-.075f*force);
  if(radius>6.1f&&!s.due){s.station=0;s.due=a.age+3;}
 }else if(part==0){
  // Limit penetration depth. A side hit may open the cabin without
  // also deleting the intact opposite wall, seats or neighbouring wing.
  float r=m.spec.radius,size=clamp((.185f+.273f*radius)*(radius>1?grown:1.f),.2f,2.08f*r); // as big a share of the hull as it ever was
  // The middle of a hole is in the skin itself.
  if(mapMode){const float s=CabinRush::skin(a.model,local.z,atan2f(local.y,local.x)),l=__builtin_sqrtf(local.x*local.x+local.y*local.y);if(s>.3f&&l>.1f&&ab(l-s)<.8f){local.x*=s/l;local.y*=s/l;}}
  V ext={size,size*.89f,size*1.16f};
  if(ab(local.x)>r*.56f)ext.x=clamp(size,.36f,r*.91f);
  else if(ab(local.y)>r*.56f)ext.y=clamp(size,.36f,r*.91f);
  wound(local,ext);++s.strikes;s.health=mx(.04f,s.health-.139f*force);
  if(force>.72f)loosenSeat(local,a.v+q.rotate(norm(local)*6.1f));
  if(radius>8.5f||s.health<.12f)crash(point,a.grounded,false);
 }else{
  ++s.strikes;
  if(part>=4){
   if(radius>.61f||s.strikes>=3)Systems::ignite(a,part);
   s.health=mx(mn(s.health,.015f),s.health-force*.34f);
   s.strain+=force;
   if(s.strain>2.17f&&!s.due)s.due=a.age+4;
  }else{
   s.health=mx(.01f,s.health-force*.28f);s.strain+=force*.79f;
   if(s.strain>1.42f&&!s.due)s.due=a.age+6;
  }
 }
 a.assist=0;++a.impacts;
 Audio::cue(Audio::Bend,point,clamp(.2f+force*.4f,.18f,.95f));
 puff({point,.16f+.21f*force,0xb3bac1,4,a.v});
}
int airportHit(V p,float r){
 if(mapMode?World::air.half>0&&ab(p.x-streetOrigin.x-World::air.x)<World::air.half&&ab(p.z-Apron::centreZ())<20+r&&ab(p.y)<r:ab(p.x)<550&&ab(p.z-4005)<8+r&&ab(p.y)<r)Apron::blocked=1;
 int n=News::hit(p,r);
 for(int i=0;i<totalPlanes();i++){
  auto& a=at(i);if(!a.exists||len(a.p-p)>length(a.model)+r)continue;
  Bind use(a);auto& m=fleet[a.model];float best=r;int id=-1;
  for(int j=0;j<m.n;j++){
   auto& b=m.samples[j];if(cutOut(a,b)||a.piece[fragment(a,b)].away)continue;
   float d=len(probeWorld(b)-p)-b.r;if(d<=best){best=d;id=j;}
  }
  V local=a.orient().inverse(p-a.p);
  int control=Systems::closest(a,-1,local,.26f);
  // A shot at the skin counts, however far off the nearest ball is.
  if(id<0&&control<0&&mapMode){const float s=CabinRush::skin(a.model,local.z,atan2f(local.y,local.x));if(s>.3f&&ab(__builtin_sqrtf(local.x*local.x+local.y*local.y)-s)<r+.12f&&!emptySkinOf(a,local))for(int j=0;j<m.n&&id<0;j++)if(!m.samples[j].part)id=j;}
  if(id<0&&control<0)continue;
  int part=control>=0?m.joint[control].parent:m.samples[id].part;
  if(i>=2&&i<planes)Airline::release(i-2);
  streetAirHit(a,part,local,p,r);++n;continue;
  if(id<0)continue;
  auto& b=m.samples[id];
  if(i>=2)Airline::release(i-2);
  if(!b.part||r>=2.4f)wound(local,V{r,r,r}*.82f);
  if(r>1.75f)crash(p,a.grounded,false);
  Contact h={};h.point=p;h.local=b.p;h.incoming=r*14;h.r=b.r;h.resistance=1;
  tear(b.part,h,norm(a.p-p+V{0,.6f,0})*(r*16));
  if(r>1.3f&&b.part&&!a.piece[b.part].away)detach(b.part);
  ++a.impacts;++n;
 }
 return n;
}
#include "flight_traffic_impacts.inc"
void step(float dt){
 V prior[capacity06];Attitude pose[capacity06];
 for(int i=0;i<totalPlanes();i++){auto& a=at(i);prior[i]=a.p;pose[i]=a.orient();}
 Airline::advance(dt,plane,second);
 for(int i=0;i<totalPlanes();i++){
  auto& a=at(i);if(a.exists&&a.tears){Bind use(a);HullSkin::settle(a);}if(!a.exists||(i>=2&&i<planes&&!Airline::released(i-2)))continue;
  noteRest(a,i);if(a.crashed&&naps[i].ticks==40)a.v=a.omega={};if(asleep(a,i))continue;
  Bind use(a);steppingPlane=i;const bool beat=a.crashed&&naps[i].ticks>=40;auto& nap=naps[i];
  if(beat&&!nap.trial){nap.at=a.p;nap.lay={a.yaw,a.pitch,a.bank};const int broken=worldEdits+Phys::carvings;nap.trial=1;
   if(nap.broken!=broken){nap.broken=broken;const float r=.6f*length(a.model);Phys::near06(a.p,{r,r,r},[&](int k){const auto& b=Phys::bodies[k];if(b.asleep||b.pinned)return false;nap.trial=14;return true;});}}
  bodyStep(dt);
  if(beat&&!--nap.trial){
   if(len(a.p-nap.at)<.02f&&len(a.v)<.12f&&len(a.omega)<.06f){a.p=nap.at;a.yaw=nap.lay.x;a.pitch=nap.lay.y;a.bank=nap.lay.z;a.v=a.omega={};nap.ticks=mx(nap.ticks,40);}
   else nap.ticks=0; // what held it has gone
  }else if(beat)nap.ticks=mx(nap.ticks,40);
  steppingPlane=-1;
  if(a.impactTick)crashTrail(a);
 }
 if(mapMode)HullSkin::step(dt);
 TrafficImpact::step(prior,pose);
 for(int i=0;i<totalPlanes();i++)for(int j=i+1;j<totalPlanes();j++){
  auto& a=at(i);auto& b=at(j);
  if(j<planes){int& cool=contacts.cooldown[i][j];if(cool>0){--cool;continue;}}
  else if(book.hold[i][j]){--book.hold[i][j];continue;}
  if(!a.exists||!b.exists||(!a.breaks&&!b.breaks&&len(a.p-b.p)>length(a.model)+length(b.model)+20))continue;
  bool wreckA=a.crashed,wreckB=b.crashed;V incomingA=a.v,incomingB=b.v;
  if(!pairContact(a,b,prior[i],pose[i],prior[j],pose[j]))continue;
  ++contacts.pairs;if(j<planes)contacts.cooldown[i][j]=7;else book.hold[i][j]=7;
  if(lastPair.closing>3.5f){
   if(i>=2)Airline::release(i-2);if(j>=2)Airline::release(j-2);
   if(!wreckA&&a.crashed&&!lastPair.partA&&!lastPair.bodyA)airFracture(a,lastPair.point,incomingA);
   if(!wreckB&&b.crashed&&!lastPair.partB&&!lastPair.bodyB)airFracture(b,lastPair.point,incomingB);
   ++contacts.incidents;crashFlash(lastPair.point,incomingA-incomingB,clamp(lastPair.closing/130,.14f,1),4);
  }
 }
 if(split)Actors::guest=guest.eye;
}
void details(){
 if(mapMode)HullSkin::bones();
 for(int i=0;i<totalPlanes();i++){
  auto& a=at(i);if(a.exists)cabinKitDraw06(a);if(!a.exists||(!a.crashed&&!a.tears&&!a.breaks&&!a.wings[0].tick&&!a.wings[1].tick))continue;
  Bind use(a);wreckDetail(a);
 }
}
