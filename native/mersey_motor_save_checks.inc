#pragma once
// The QA route uses the native-check slot only. Exercise the normal edit,
// save and replay paths. The geometry digest excludes most driver and
// aircraft state, so compare those records independently as well.
namespace HavenMotorQA {
using BellQA::check;
namespace F=Flight;
namespace A=Actors;
constexpr int bus=Cars06::merseyModels,driver=Cars06::merseySlots-1;
static void advance(int frames){
 while(frames--){tick();eventCount=0;}
}
struct Snapshot {
 int frame,commands,choice,parts,bodies;
 U digest,paint;
 float power,grip;
 User player;
 DriveState drive;
 Road::Journal tracks;
 F::State aircraft;
 F::Airline::Fleet services;
 A::State cars[Cars06::merseySlots];
 A::Damage panels[Cars06::merseySlots];
 int pieces[Cars06::merseySlots];
 CarCuts::History history[Cars06::merseySlots];
 void capture(){
  frame=simTick;commands=numEdits;choice=motorChoice;parts=Phys::parts.n;bodies=Phys::bodies.n;
  digest=stateHash();auto& spec=Road::spec(choice);paint=spec.rgb;power=spec.power;grip=spec.mu;
  player=user;drive=wheelState;tracks=Road::track;
  aircraft=F::plane;services=F::Airline::live;
  memcpy(cars,A::states+A::nRoad,sizeof(cars));
  memcpy(panels,A::dents+A::nRoad,sizeof(panels));
  for(int j=0;j<Cars06::merseySlots;j++){
   pieces[j]=Coach::Street::Cells::bank[18+j].pieces.n;
   history[j]=CarCuts::past[18+j];
  }
 }
 void verify(const char* name) const{
  auto& spec=Road::spec(motorChoice);
  logline("HAVEN MOTOR RESTORE %s tick=%d/%d commands=%d/%d hash=%08x/%08x parts=%d/%d bodies=%d/%d slot=%d near=%d",
   name,simTick,frame,numEdits,commands,stateHash(),digest,Phys::parts.n,parts,Phys::bodies.n,bodies,motorChoice,A::nNear);
  check(!replay&&simTick==frame&&numEdits==commands,"motor replay clock and journal");
  check(digest==stateHash()&&parts==Phys::parts.n&&bodies==Phys::bodies.n,"vehicle debris digest");
  check(motorChoice==choice&&spec.rgb==paint&&spec.power==power&&spec.mu==grip,"motor type, paint and handling");
  check(user.mode==player.mode&&len(user.eye-player.eye)<.0001f&&user.yaw==player.yaw&&user.v==player.v,"driver pose");
  check(!memcmp(&drive,&wheelState,sizeof drive),"driver panel, suspension and wheel distances");
  check(tracks.n==Road::track.n&&tracks.cursor==Road::track.cursor&&tracks.smokeAt==Road::track.smokeAt&&
        !memcmp(tracks.strips,Road::track.strips,tracks.n*sizeof(Road::Strip)),"tyre marks");
  check(!memcmp(&aircraft,&F::plane,sizeof aircraft),"aircraft tears, fire, flex and separated components");
  check(!memcmp(&services,&F::Airline::live,sizeof services),"scheduled flight damage and reservations");
  check(!memcmp(cars,A::states+A::nRoad,sizeof cars),"all local poses, velocities, lane progress and hidden slots");
  check(!memcmp(panels,A::dents+A::nRoad,sizeof panels),"traffic crumple, wear, fuel and detached parts");
  for(int j=0;j<Cars06::merseySlots;j++){
   check(pieces[j]==Coach::Street::Cells::bank[18+j].pieces.n,"reconstructed car cells");
   check(!memcmp(&history[j],CarCuts::past+18+j,sizeof(history[j])),"saved structural stress and cuts");
  }
  check(A::nNear>0,"restore first-tick collision candidates");
  check(A::drivenStreetCar()==(player.mode==2?A::nRoad+driver:-1),"one occupied slot");
  check(F::book.start[0].valid&&F::book.start[0].vehicle==choice,"driver recovery vehicle");
 }
};
static void restore(const Snapshot& expected,bool disk){
 if(disk){
  // Replace both the live state and the previous in-memory snapshot so
  // stale records cannot make a missing section look like a successful load.
  numEdits=0;motorChoice=0;user={};clearWorld();motorRemember();F::remember();
  check(!A::dents[A::nRoad+bus].missing&&!F::plane.tears&&!CarCuts::digest(),"reset before disk test");
 }
 replayStart(disk,disk);
 check(replay&&(!disk?Tape::playing:true),"begin vehicle restore");
 int skips=0;
 for(int i=0;i<=expected.frame+2&&replay;i++){
  if(disk&&!Phys::moving&&!Phys::queuedStructure()&&!Phys::hasCutJobs()){
   int skip=Tape::limit(replayIndex<numEdits?edits[replayIndex].tick:stopTick)-simTick;
   check(skip>=0,"monotonic restore clock");simTick+=skip;Phys::frame+=skip;skips+=skip;
  }
  tick();eventCount=0;
  if(!disk&&replay&&simTick==expected.frame){
   auto& sister=A::states[A::nRoad+bus+1];auto& rolled=A::states[A::nRoad+bus];
   logline("HAVEN MOTOR PLAYBACK driver_hidden=%d traffic_error=%.3f bus_error=%.3f lost=%x",
    A::states[A::nRoad+driver].hidden,len(sister.p-expected.cars[bus+1].p),len(rolled.p-expected.cars[bus].p),A::dents[A::nRoad+bus].missing);
   check(A::states[A::nRoad+driver].hidden&&len(sister.p-expected.cars[bus+1].p)<.002f&&
    len(rolled.p-expected.cars[bus].p)<.002f&&A::dents[A::nRoad+bus].missing==expected.panels[bus].missing,"traffic visible during replay");
  }
 }
 if(disk)check(skips>0,"exercise fast restore");
 expected.verify(disk?"disk":"tape");
}
static void airDamage(){
 auto& a=F::plane;check(a.exists&&a.model==1,"Kingshaven parked plane");
 auto hit=[&](V local,float r){return execute({simTick,-7,a.p+a.orient().rotate(local),{},r},true);};
 hit({1.05f,.12f,-2.61f},3.5f);hit({1.06f,.09f,-1.47f},2.46f);
 hit({2.16f,.165f,4.48f},3.7f);hit({6.1f,-.102f,1.39f},4.25f);
 int changed=0;
 for(int j=0;j<F::Airline::n&&!changed;j++){
  auto& scheduled=F::Airline::live.jets[j];
  if(scheduled.p.y<90)continue;
  F::Bind use(scheduled);
  V p=F::probeWorld(F::fleet[scheduled.model].samples[0]);
  changed=execute({simTick,-7,p,{},1.04f},true);
  if(changed)check(F::Airline::released(j),"service released on impact");
 }
 check(changed&&a.tears>=2,"journalled aircraft damage");
}
static void streetDamage(){
 int id=A::nRoad+bus;auto& moving=A::states[id];auto& plan=Coach::Street::plan(A::seeds[id].kind);
 check(moving.committed&&moving.speed>2&&Cars06::bus(plan.kind),"moving double decker");
 V side={-moving.dir.z,0,moving.dir.x};
 execute({simTick,-100-id,CarCuts::hub(plan,0),side,6.81f},true);
 execute({simTick,-100-id,{1.f,plan.belt+.49f,-plan.w},side,5.2f},true);
 check(!moving.committed&&(A::dents[id].missing&(1u<<20))&&A::dents[id].crumple[2]>0,"moving bus wheel and side");
 check(!A::dents[A::nRoad+Cars06::DoubleDeck].count,"sibling bus remains intact");
 // Take over the last moving slot, outside the static vehicle picker. Its
 // ID must survive both the motor snapshot and the recovery origin.
 id=A::nRoad+driver;auto& car=A::states[id];auto& t=Coach::Street::plan(A::seeds[id].kind);
 check(car.committed&&car.speed>2,"moving test car");
 side={-car.dir.z,0,car.dir.x};
 execute({simTick,-100-id,{.19f,.66f,-t.w},side,1.64f},true);
 user={car.p-side*(t.w+.7f)+V{0,1.68f,0},atan2f(side.x,-side.z),-.21f,0,0,1,true};
 streetVehicleToggle();
 check(user.mode==2&&motorChoice==Road::choices+driver&&car.hidden&&!car.committed&&wheelState.panel.count,"take over damaged traffic");
 F::storeGround(0);
 for(int j=0;j<54;j++){
  travel(1.f/60,1,j<31?0:.21f,false,j>=41);advance(1);
 }
 auto& tyre=wheelState.tyres;
 logline("HAVEN MOTOR DRIVE choice=%d speed=%.2f wear=%.4f distance=%.2f marks=%d steering=%.3f",
  motorChoice,user.v,wheelState.panel.wear,tyre.travel[0],Road::track.n,tyre.steering);
 check(tyre.travel[0]>1&&ab(tyre.steering)>.01f&&wheelState.panel.wear>0&&Road::track.n>0,"non-default driver and track state");
}
}
static void havenMotorSaveChecks(){
 using namespace HavenMotorQA;
 check(isTest&&opt("--test")&&opt("--haven-motor-save")&&!replay,"private motor QA slot");
 bool preference=funCarMode;funCarMode=true;
 havenTravel();advance(12);
 check(merseyMode&&A::streetInstalled&&A::streetCars==Cars06::merseySlots,"Kingshaven motor setup");
 airDamage();advance(21);streetDamage();
 check(F::plane.piece[7].away&&F::Systems::intensity(F::plane,5)>.6f,"detached wing tip and live engine fire");
 Snapshot expected={};expected.capture();
 save();check(Save06::verify("native-check.bin",false),"mixed motor CRC");
 funCarMode=false;
 restore(expected,false);restore(expected,true);
 V position=A::states[A::nRoad+bus+1].p;
 streetVehicleToggle();advance(3);
 check(user.mode==1&&A::drivenStreetCar()<0&&A::dents[A::nRoad+driver].count,"park restored driver");
 check(len(A::states[A::nRoad+bus+1].p-position)>.01f&&!A::states[A::nRoad+bus].committed,"unaffected traffic resumes");
 expected.capture();save();check(Save06::verify("native-check.bin",false),"parked CRC");
 restore(expected,true);funCarMode=preference;
 logline("HAVEN MOTOR SAVE PASS slots=%d aircraft_tears=%d damaged_bus=%x tick=%d tape_bytes=%d",A::streetCars,F::plane.tears,A::dents[A::nRoad+bus].missing,simTick,Tape::HavenRoad::bytes);
}
