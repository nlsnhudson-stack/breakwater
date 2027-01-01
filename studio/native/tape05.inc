// Included inside Live after flight.inc. Only the fixed-step owner touches
// this ring. Slots are post-step images indexed by the completed simTick,
// including both player seats and service clocks. The command journal remains
// the only replay writer for buildings, surface deformation and rubble.
namespace Tape {
struct Flash {V at,velocity;float strength;int material;};
constexpr int flashes=Flight::planes*(Flight::planes+1)/2; // one per body + pair
struct Look06 {int tool,used,zoom;float step,speed;bool third;};
constexpr int capacity=2123; // 35.37 seconds at the fixed simulation rate
// Scheduled aircraft have no walkers. Allocate a debris track for a
// particular service only if it actually sheds a part. Each frame
// independently marks its track as active, including after ring wrap.
struct Parts {Flight::Debris d[Flight::fragmentCount-1];Flight::Fitting seat[Flight::fittingRoom];};
static Parts* parts[Flight::Airline::n];
struct Service07 {
 using State=Flight::State;
 static constexpr int prefix=__builtin_offsetof(State,piece)+sizeof(Flight::Debris);
 static constexpr int mid=__builtin_offsetof(State,hole)+Flight::serviceSlots07*sizeof(Flight::Tear)-__builtin_offsetof(State,spar);
 static constexpr int tail=sizeof(State)-__builtin_offsetof(State,looseCount);
 B head[prefix],core[mid],rest[tail],loose;
 void record(const State& a,int i){
  memcpy(head,&a,prefix);memcpy(core,&a.spar,mid);memcpy(rest,&a.looseCount,tail);
  loose=a.breaks!=0||a.looseCount;
  if(!loose)return;
  if(!parts[i])parts[i]=make<Parts>(capacity);
  auto& t=parts[i][simTick%capacity];memcpy(t.d,a.piece+1,sizeof t.d);memcpy(t.seat,a.fittings,sizeof t.seat);
 }
 void restore(State& a,int i)const{
  a={};memcpy(&a,head,prefix);memcpy(&a.spar,core,mid);memcpy(&a.looseCount,rest,tail);
  if(loose){const auto& t=parts[i][simTick%capacity];memcpy(a.piece+1,t.d,sizeof t.d);memcpy(a.fittings,t.seat,sizeof t.seat);}
 }
};
struct Frame {
 Look06 look[2];Flight::DamageView06 feed[2];
 Flight::State p1,p2;
 Service07 jets[Flight::Airline::n];
 Flight::Airline::Plan route[Flight::Airline::n];int serviceTicks;
 Flight::Contacts pairs;
 User pov[2],car;DriveState parkedCar,drive;int parked;
 int dual,ride,blocked,tick,n,retired;
 Flash flash[flashes];
};
constexpr int bytes=capacity*sizeof(Frame);
static_assert(capacity>=2101&&bytes<144*1024*1024,"flight tape budget");
#include "mersey_motor_tape.inc"
static Marine::TapeTrack<capacity> water;
static Frame* ring;
// Separate lazy tracks keep the original replay duration even after multiple
// replacements. Only airframes which really exist consume a track.
static Flight::State* retired[Flight::retained];
static Frame* writing;
static int first,last=-1,recent=-1,shown=-1;
static bool playing,prefix;
static int playedFlashes;
void reset(){
 // No clearing/copying the whole arena on resets. An empty interval also
 // prevents a subsequent disk load from exposing a previous city's flight.
 first=0;last=recent=shown=-1;playing=prefix=false;writing=nullptr;playedFlashes=0;
}
bool ready(){return ring&&last>first&&last==simTick&&recent>=first;}
static bool flying(){
 if(Marine::relevant())return true;
 if(Flight::plane.exists||Flight::second.exists||passengerCar||Flight::book.parked)return true;
 for(auto& plan:Flight::Airline::live.route)if(plan.released)return true;
 return false;
}
static void record(Frame& frame){
 HavenRoad::record();water.record();
 frame.parked=Flight::book.parked;frame.car=Flight::book.car;frame.parkedCar=Flight::book.carState;
 frame.drive=wheelState;frame.drive.choice=motorChoice;
 frame.retired=Flight::book.count;
 for(int i=0;i<frame.retired;i++){
  if(!retired[i])retired[i]=make<Flight::State>(capacity);
  retired[i][simTick%capacity]=Flight::book.retired[i];
 }
 frame.p1=Flight::plane;frame.p2=Flight::second;
 auto& fleet=Flight::Airline::live;
 for(int i=0;i<Flight::Airline::n;i++)frame.jets[i].record(fleet.jets[i],i);
 memcpy(frame.route,fleet.route,sizeof frame.route);frame.serviceTicks=fleet.ticks;
 frame.pairs=Flight::contacts;
 for(int i=0;i<2;i++)frame.look[i]={i?Toy::guestSelected:Toy::selected,kitTick06[i],zoom06[i],stride06[i],pace06[i],third06[i]};
 frame.feed[0]=Flight::feed06[0];frame.feed[1]=Flight::feed06[1];
 frame.pov[0]=user;frame.pov[1]=guest;
 frame.dual=split;frame.ride=passengerCar;frame.blocked=Flight::Apron::blocked;
 frame.tick=last=simTick;
 if(flying())recent=simTick;
 if(last-first>=capacity)first=last-capacity+1;
}
void before(){
 // The circular recording is allocated only on entry to the first flight.
 if(last<0&&!flying())return;
 if(!ring)ring=make<Frame>(capacity);
 playing=prefix=false;
 if(last<0||last!=simTick){
  reset();first=simTick;
  auto& frame=ring[simTick%capacity];frame.n=0;record(frame);
 }
 writing=&ring[(simTick+1)%capacity];writing->n=0;
}
void flash(V at,V velocity,float strength,int material){
 if(!writing||replay||writing->n>=flashes)return;
 writing->flash[writing->n++]={at,velocity,strength,material};
}
static void show(){
 if(!playing||shown==simTick||simTick<first||simTick>last)return;
 const auto& frame=ring[simTick%capacity];if(frame.tick!=simTick)return;
 shown=simTick;HavenRoad::show();water.show();
 Flight::book.parked=frame.parked;Flight::book.car=frame.car;Flight::book.carState=frame.parkedCar;
 wheelState=frame.drive;motorChoice=wheelState.choice;
 Flight::book.count=frame.retired;
 for(int i=0;i<frame.retired;i++)Flight::book.retired[i]=retired[i][simTick%capacity];
 Flight::plane=frame.p1;Flight::second=frame.p2;
 auto& fleet=Flight::Airline::live;
 for(int i=0;i<Flight::Airline::n;i++)frame.jets[i].restore(fleet.jets[i],i);
 memcpy(fleet.route,frame.route,sizeof frame.route);fleet.ticks=frame.serviceTicks;
 Flight::contacts=frame.pairs;
 Flight::Apron::blocked=frame.blocked;
 for(int i=0;i<2;i++){auto& view=frame.look[i];(i?Toy::guestSelected:Toy::selected)=view.tool;kitTick06[i]=view.used;zoom06[i]=view.zoom;stride06[i]=view.step;pace06[i]=view.speed;third06[i]=view.third;}
 Flight::feed06[0]=frame.feed[0];Flight::feed06[1]=frame.feed[1];
 user=frame.pov[0];guest=frame.pov[1];passengerCar=frame.ride;
 split=Actors::secondView=frame.dual;Actors::guest=guest.eye;
 // Emit only flight-specific presentation. No Flight::step, body contact,
 // pair test, terrain write or wheel rut is run a second time.
 for(int j=0;j<frame.n;j++){
  auto& f=frame.flash[j];
  Flight::crashFlash(f.at,f.velocity,f.strength,f.material);++playedFlashes;
 }
 for(int i=0;i<Flight::totalPlanes();i++){
  auto& a=Flight::at(i);
  if(a.exists&&a.impactTick)Flight::crashTrail(a);
 }
}
void begin(bool load,bool fast){
 if(load){reset();return;} // disk restores use the existing final snapshot
 writing=nullptr;shown=-1;playedFlashes=0;
 playing=!fast&&ring&&last>first&&last==stopTick&&recent>=first;
 prefix=playing&&first>simTick;
 if(prefix)score=1;else show();
}
int limit(int target){return prefix&&first<target?first:target;}
void cue(){
 // A long session rebuilds its older world commands using the usual fast
 // replay, then returns to real-time on the first retained frame.
 if(prefix&&simTick>=first){prefix=false;score=0;show();}
}
void after(bool live){
 if(live){if(writing)record(*writing);writing=nullptr;}
 else if(replay)show();
}
} // namespace Tape
