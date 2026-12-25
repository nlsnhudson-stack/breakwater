// Keep the saved actor IDs stable. Only the active map's parking spaces
// are swapped in place, leaving the routes, ships and pedestrian IDs intact.
namespace StreetMotor {
struct Slot {float x,z;V f;int choice;};
constexpr Slot slots[]={
 {-14.5f,2.86f,{-1,0,0},1},{-33,-2.92f,{1,0,0},8},
 {1.83f,-21,{0,0,-1},7},{-1.83f,-37,{0,0,1},5},
 {1.83f,-56,{0,0,-1},2},{42,2.86f,{1,0,0},6},
 {-25.5f,2.86f,{1,0,0},0},{29,-2.86f,{-1,0,0},3}
};
static_assert(sizeof(slots)/sizeof(slots[0])==8);
struct Space {Actors::State state;Actors::Damage damage;};
static Space london[Cars06::merseySlots],bell[8],haven[Cars06::merseySlots];
static Flight::State jet,havenJet;
static void board(int slot){
 using namespace Actors;
 int i=nRoad+slot;auto& state=states[i];
 if(dents[i].disabled){notice("Wrecked vehicle    /    Try another car");return;}
 if(Flight::active())Flight::leave();
 if(user.mode==2)streetParkCar();
 if(state.hidden)return;
 alight();watching=passengerCar=carCab06=false;
 motorChoice=cityFleet()?Road::choices+slot:slots[slot].choice;motorReset();
 if(cityFleet()){
  state.committed=false;
  // A menu transfer can cover kilometres. Rebuild the local collision
  // candidates before the first steering input at the destination.
  nNear=0;
  for(int j=nRoad;j<nRoad+streetCars;j++)if(sq(states[j].p-state.p)<140*140)neighbours[nNear++]=j;
 }
 wheelState.panel=dents[i];
 user={state.p+V{0,1.132f,0},atan2f(state.dir.x,-state.dir.z),0,state.speed,0,2,true};
 auto ride=parkRide06(seeds[i].kind,dents[i].missing);
 user.eye.y+=ride.drop;wheelState.pitch=ride.pitch;wheelState.tyres.lean=ride.lean;
 for(int w=0;w<4;w++)wheelState.tyres.offset[w]=ride.offset[w];
 wheelState.tyres.lateral=state.cruise;wheelState.tyres.rate=state.dwell;
 state.speed=state.cruise=state.dwell=0;
 state.hidden=true;
 notice("WASD    Drive     Space    Drift     C    Cab     V    Exit");
}
}
void streetVehicleReset(){
 using namespace Actors;using namespace StreetMotor;
 if(!states)return;
 if(skiptonMode){streetCars=nNear=0;streetInstalled=false;motorChoice=0;motorReset();return;}
 auto& stored=merseyMode?merseyStored:streetStored;
 auto* cache=merseyMode?haven:bell;
 auto& planeCache=merseyMode?havenJet:jet;
 if(!streetMode){
  if(!streetInstalled)return;
  for(int j=0;j<streetCars;j++){
   int i=nRoad+j;
   cache[j]={states[i],dents[i]};
   states[i]=london[j].state;dents[i]=london[j].damage;
   seeds[i]={0,parking[j].kind,parking[j].rgb,U(j)*2654435761u,0};
  }
  planeCache=Flight::plane;planeCache.pilot=0;planeCache.walkers[0]=planeCache.walkers[1]={};
  planeCache.pitchStick=planeCache.rudder=planeCache.bankStick=planeCache.thrust=0;
  stored=true;streetInstalled=false;nNear=0;streetCars=8;
  if(merseyMode){motorChoice=0;motorReset();}
  return;
 }
 streetCars=cityFleet()?Cars06::merseySlots:8;
 if(cityFleet())Road::merseySetup();else Road::streetSetup();
 Coach::Street::init();nNear=0;
 for(int j=0;j<streetCars;j++){
  int i=nRoad+j,choice=cityFleet()?Road::choices+j:slots[j].choice;
  auto& spec=Road::spec(choice);
  if(!streetInstalled)london[j]={states[i],dents[i]};
  seeds[i]={0,spec.mesh,spec.rgb,U(j)*2654435761u,0};
  if(stored){states[i]=cache[j].state;dents[i]=cache[j].damage;}
  else if(merseyMode){dents[i]={};HavenTraffic::place(j,states[i]);}
  else if(mapMode){
   dents[i]={};WorldTraffic::place(j,states[i]);int r=WorldTraffic::role[j];
   if(r>=0&&World::parked[r].rgb<0x1000000u)seeds[i].rgb=World::parked[r].rgb;
  }
  else{
   auto& pose=slots[j];
   states[i]={};dents[i]={};states[i].parked=true;states[i].sign=1;
   states[i].p=streetOrigin+V{pose.x,0,pose.z};states[i].dir=pose.f;
  }
  states[i].stamp=clockTime;neighbours[nNear++]=i;
 }
 if(mapMode&&!stored)for(int k=0;k<Rail::count;k++)Rail::place(k);
 streetInstalled=true;
 auto& a=Flight::plane;
 if(mapMode)a={};
 else if(stored)a=planeCache;
 else{
  Flight::Bind use(a);int old=Flight::startMode;Flight::startMode=1;
  Flight::startBody(1);Flight::startMode=old;
  float h=Flight::fleet[1].spec.height+.016f;
  a.p=merseyMode?merseyOrigin+V{-3560,h,-3000}:streetOrigin+V{116,h,0};a.yaw=1.570796327f;
  a.pilot=a.engine=0;a.rpm=0;a.braking=1;
 }
}
void streetParkCar(){
 if(!streetMode){londonParkCar();return;}
 using namespace Actors;
 int id=drivenStreetCar();
 if(id<0||user.mode!=2)return;
 auto& a=states[id];V f=forward(user.yaw);
 a.p=user.eye-V{0,1.132f,0};a.dir=f;a.hidden=false;a.stamp=clockTime;
 if(wheelState.panel.missing&0xf00000u){
  float road=level(a.p+V{0,.39f,0},.92f,true);
  if(ab(road-a.p.y)<.39f)a.p.y=road;
  else a.p.y-=parkRide06(seeds[id].kind,wheelState.panel.missing).drop;
 }
 dents[id]=wheelState.panel;dents[id].check=true;
 passengerCar=carCab06=false;
}
static const char* merseyCarName(int slot){
 if(U(slot)>=Cars06::merseySlots)return "Vehicle";
 if(mapMode&&Cars06::model(Cars06::merseyFirst+slot)==Cars06::DoubleDeck)return "London bus";
 return Coach::Street::merseyTune(Cars06::merseyFirst+slot).name;
}
static void merseySelectCar(int index){
 if(!cityFleet()||!Actors::streetInstalled||U(index)>=U(mapMode?Cars06::offered:Cars06::merseyModels)||(mapMode&&!Cars06::known[index]))return;
 if(mapMode){
  if(user.mode==2)streetParkCar();
  if(!WorldTraffic::bring(index)){notice("No room for that vehicle here");return;}
 }
 StreetMotor::board(index);
}
void streetSelectCar(int choice){
 if(skiptonMode)return;
 if(cityFleet()){merseySelectCar(choice);return;}
 if(choice==4)choice=2;
 for(int j=0;j<8;j++)if(StreetMotor::slots[j].choice==choice){StreetMotor::board(j);return;}
}
void streetVehicleToggle(){
 using namespace Actors;
 if(user.mode==2){
  streetParkCar();V f=forward(user.yaw),r={-f.z,0,f.x};
  float w=Road::spec(motorChoice).track+.83f;
  // Check pavement and carriageway before resorting to free camera.
  for(int j=0;j<4;j++){
   V q=user.eye+r*(j%2?-w:w)+f*(j>=2?.95f:0.f);
   float y=level(q+V{0,.23f,0},2.7f);
   if(y<q.y-2.5f||y>q.y-.34f||overlap({q.x,y+.91f,q.z},{.273f,.86f,.273f}))continue;
   user={{q.x,y+1.692f,q.z},user.yaw,-.13f,0,0,1,true};return;
  }
  // Out of a sunk car the driver swims.
  if(mapMode&&World::under(user.eye-V{0,1.13f,0},1.3f)>.3f){
   for(int j=0;j<5;j++){V q=user.eye+(j<4?r*(j%2?-w:w)+f*(j>=2?.95f:0.f):V{0,1.9f,0});if(overlap(q,{.25f,.25f,.25f}))continue;user={q,user.yaw,0,0,0,1,false};return;}
  }
  user.mode=0;user.eye.y+=2;return;
 }
 auto& a=Flight::plane;
 if(a.exists&&!a.pilot&&len(user.eye-a.p)<15.5f){
  if(a.crashed){notice("Aircraft wrecked");return;}
  alight();watching=passengerCar=false;
  a.pilot=1;a.braking=0;a.engine=int(a.spar[4].health+a.spar[5].health>0);
  user={a.p,a.yaw,a.pitch,0,0,0,bool(a.grounded)};Flight::storeAir(0,a);
  notice("W   Throttle    Down arrow   Lift off    A/D   Roll    F   Exit");return;
 }
 if(mapMode&&Flight::climbIn())return;
 int choice=-1;float nearest=4.15f;
 for(int j=0;j<streetCars;j++){
  int i=nRoad+j;auto& s=states[i];
  if(s.hidden||dents[i].disabled||(mapMode&&Rail::mine(WorldTraffic::role[j]))||(cityFleet()&&s.committed&&s.speed>2.5f))continue;
  auto& p=Coach::Street::plan(seeds[i].kind);V q=localHit(i,user.eye);
  float range=__builtin_sqrtf(Phys::dist2(q,{0,p.roof*.5f,0},{p.l,p.roof*.5f,p.w}));
  V delta=s.p-user.eye;
  range+=.72f*(1-dot(norm(delta),forward(user.yaw,user.pitch)));
  if(range<nearest){nearest=range;choice=j;}
 }
 if(choice>=0){StreetMotor::board(choice);return;}
 notice(cityFleet()?"Move closer to a vehicle":"Move closer to a parked vehicle");
}


#include "mersey_cars_checks.inc"

// The test gallery uses live parked objects and the normal damage functions.
// Capture the eight intact cars before the destructive views.
static Camera streetVehicleView(int id){
 auto lens=[](V p,V q,float field){auto c=look(p,q);c.tanHalfY=field;return c;};
 auto advance=[](int n){
  for(int i=0;i<n;i++){
   tick();Render::GPU::impacts(events,eventCount,(simTick-1+Phys::blend)/60.f);eventCount=0;
  }
 };
 if(id==12){
  streetSelectCar(7);
  user.eye=streetOrigin+V{-14.5f,1.132f,-1.62f};user.yaw=1.57079633f;user.v=19;
  for(int k=0;k<44;k++){
   travel(1.f/60,1,.91f,false,k>8);advance(1);
  }
  auto& t=wheelState.tyres;
  logline("BELL DRIFT speed=%.3f slip=%.3f roll=%.4f rear=%.3f strips=%d",
          user.v,t.lateral,t.lean,t.skid[1],Road::track.n);
  V mid=user.eye-V{0,.31f,0};
  return lens(mid+V{-4.1f,2.08f,5.6f},mid+V{-.46f,0,0},.364f);
 }
 if(id==13){
  if(user.mode==2)streetVehicleToggle();
  int i=Actors::nRoad;auto& pose=Actors::states[i];auto& plan=Coach::Street::fleet[0];
  V f=pose.dir,r={-f.z,0,f.x},p=pose.p;
  int first=Phys::bodies.n;
  V targets[]={{.37f,.68f,.95f},{plan.front,plan.radius,plan.track},{1.65f,1.14f,0}};
  for(V q:targets){
   execute({simTick,-100-i,q,f,3.3f},true);
  }
  advance(14);
  logline("BELL BREAKAWAY bodies=%d missing=%x",Phys::bodies.n-first,Actors::dents[i].missing);
  return lens(p+f*4.4f+r*5.69f+V{0,2.65f,0},p+f*1.12f+r*.6f+V{0,1.05f,0},.42f);
 }
 if(id==14){
  streetSelectCar(8);carCab06=true;
  return getCamera();
 }
 if(id<8||id==9){
  int slot=id==9?6:id,i=Actors::nRoad+slot;
  auto& pose=Actors::states[i];auto& plan=Coach::Street::fleet[slot];
  if(id==9){
   auto hit=[&](V p,float force){execute({simTick,-100-i,p,pose.dir,force},true);};
   hit({1.66f,.739f,0},4.1f);hit({.31f,.611f,-.974f},2.63f);
   hit({plan.front,plan.radius,-plan.track},4.22f);hit({2.28f,.394f,0},4.82f);
   advance(95);
  }
  V f=pose.dir,r={-f.z,0,f.x};
  V mid=pose.p+V{0,plan.roof*.485f,0};
  float side=dot(r,pose.p-streetOrigin)>0?-1.f:1.f;
  V eye=mid+f*(plan.l*1.56f)+r*(side*(slot==1?6.39f:slot==5?4.85f:3.86f))+V{0,slot==1?1.77f:1.12f,0};
  return lens(eye,mid+(id==9?f*.81f+V{0,.42f,0}:V{}),slot==1?.452f:slot==5?.423f:id==9?.522f:.383f);
 }
 auto& jet=Flight::plane;Flight::Bind use(jet);
 if(id==8)return lens(jet.p+V{16,4.7f,17},jet.p,.39f);
 if(id==10){
  auto hit=[&](V p,float radius){Flight::airportHit(jet.p+jet.orient().rotate(p),radius);};
  hit({1.05f,.12f,-2.61f},3.5f);
  hit({1.06f,.09f,-1.47f},2.46f);
  hit({2.16f,.165f,4.48f},3.7f);
  hit({6.1f,-.102f,1.39f},4.25f);
  advance(75);
  return lens(jet.p+V{2.3f,4.37f,14.14f},jet.p+V{-1.82f,.45f,1.37f},.387f);
 }
 auto& a=Flight::plane;
 int mode=Flight::startMode;Flight::startMode=0;Flight::startBody(1);Flight::startMode=mode;
 a.p=streetOrigin+V{115,55,49};a.pilot=0;a.bank=.85f;a.bankStick=1;a.rollRate=.77f;
 a.yaw=-1.93f;a.v=forward(a.yaw)*Flight::speed(a.model);
 for(int j=0;j<40;j++){++a.age;Flight::strain(1.f/60);}
 auto q=a.orient();
 return lens(a.p+q.z*18+V{2,5,1},a.p+V{0,1,0},.52f);
}

static bool streetVehicleChecks(){
 if(!streetMode||!Actors::streetInstalled)return false;
 using namespace Actors;
 User saved=user;DriveState driven=wheelState;int choice=motorChoice;
 auto savedAir=Flight::plane;auto origin=Flight::book.approach[0];
 int count=numEdits,rigids=Phys::bodies.n,pieces=Phys::parts.n;
 bool ok=true;
 auto verify=[&](bool v,const char* label){if(!v){logline("BELL VEHICLE FAILURE %s",label);ok=false;}};
 U models=0;
 for(int j=0;j<8;j++){
  int i=nRoad+j;auto& t=Coach::Street::fleet[j];
  auto original=states[i];auto damage=dents[i];auto& a=states[i];
  int type=Coach::type06(t.kind);models|=1u<<type;auto& shell=Coach::shells[type];
  verify(!a.hidden&&a.parked&&seeds[i].kind==t.kind&&shell.available,"street slot");
  V side={-a.dir.z,0,a.dir.x};
  user={a.p+side*(t.w+.75f)+V{0,1.68f,0},atan2f(-side.x,side.z),-.2f,0,0,1,true};
  streetVehicleToggle();
  verify(user.mode==2&&motorChoice==StreetMotor::slots[j].choice&&a.hidden,"enter parked vehicle");
  if(j==0){
   motorRemember();a.hidden=false;motorRestore();
   verify(drivenStreetCar()==i,"save driver ownership");
  }
  for(int step=0;step<12;step++)travel(1.f/60,1,0,false,false);
  float speed=user.v;
  verify(speed>.23f&&len(user.eye-original.p-V{0,1.132f,0})>.02f,"drive off on tyre supports");
  streetVehicleToggle();verify(!a.hidden&&user.mode==1&&len(a.p-original.p)>.02f,"park and dismount");
  if(j==0){
   auto parked=a;motorRemember();a=original;motorRestore();
   verify(!a.hidden&&len(a.p-parked.p)<.005f,"save parking position");
  }
  a=original;dents[i]=damage;
  float reach=7;V normal;
  V origin=a.p+a.dir*t.front+V{0,t.radius,0}-side*(t.track+1.1f);
  int id=trafficRay(origin,side,reach,normal);
  verify(id==i,"front wheel ray");
  U detached=0;
  constexpr int required[]={0,4,5,8,11,14,15,20,21,22,23};
  for(int zone:required){
   Damage d={};auto& cells=shell.zone[zone];
   for(int k=0;k<cells.n;k++){
    V pt=cells[k].p;
    if(Coach::Street::nearest(type,0,pt)!=zone)continue;
    detached|=tear06(d,t.kind,pt,32);break;
   }
   verify(detached&(1u<<zone),"component targeting");
  }
  Damage damageTest={};
  for(int k=0;k<16;k++)tear06(damageTest,t.kind,{t.l,.48f,0},58);
  verify(damageTest.missing==shell.available&&damageTest.crumple[0]>.8f&&damageTest.fire>0,"complete destruction and fire");
  for(int step=0;step<1200;step++)stepCarFire06(damageTest,1.f/60);
  verify(damageTest.disabled&&damageTest.exploded,"fire terminates");
  if(id==i){
   V q=localHit(i,origin+side*reach);
   execute({simTick,-100-i,q,side,4.21f},true);
   verify((dents[i].missing&(1u<<20))&&Phys::bodies.n>rigids&&Phys::bodies[rigids].vehicle,"physical wheel release");
   Phys::bodies.n=rigids;Phys::parts.n=pieces;Phys::updateCounts();
   numEdits=count;dents[i]=damage;a=original;
  }
  logline("BELL CAR id=%d kind=%u mesh=%d triangles=%u detach=%x all=%x drive=%.2f",j,t.kind,type,
    Coach::cars[type].count[0]/3,detached,shell.available,speed);
 }
 verify(__builtin_popcount(models)==8,"eight different models");
 motorChoice=0;motorReset();
 user={streetOrigin+V{226,1.132f,-6},1.5707963f,0,19,0,2,true};
 float slip=0,transfer=0,roll=0,skid=0;
 for(int k=0;k<37;k++){
  travel(1.f/60,1,.89f,false,k>9);
  auto& t=wheelState.tyres;slip=mx(slip,ab(t.lateral));transfer=mx(transfer,ab(t.transfer));
  roll=mx(roll,ab(t.lean));skid=mx(skid,t.skid[1]);
 }
 verify(slip>.8f&&transfer>.03f&&roll>.003f&&skid>.6f,"arcade side slip and suspension");
 logline("BELL HANDLING slip=%.3f transfer=%.3f roll=%.4f skid=%.3f",slip,transfer,roll,skid);
 auto& a=Flight::plane;Flight::Bind use(a);
 user={streetOrigin+V{105,1.69f,7},0,0,0,0,1,true};streetVehicleToggle();
 verify(a.pilot&&a.engine&&a.grounded,"walk up to aircraft");
 Flight::leave();
 verify(!Flight::active()&&user.mode==1&&user.grounded,"aircraft dismount");
 streetVehicleToggle();
 verify(a.pilot&&a.engine&&a.grounded,"reboard aircraft");
 auto& m=Flight::fleet[a.model];
 a.thrust=a.pitchStick=1;
 for(int k=0;k<330&&!a.crashed;k++)Flight::bodyStep(1.f/60);
 verify(!a.crashed&&!a.grounded&&a.p.y>m.spec.height+.3f,"takeoff on street runway");
 logline("BELL TAKEOFF model=%d altitude=%.3f speed=%.3f grounded=%d crash=%d",a.model,a.p.y,len(a.v),a.grounded,a.crashed);
 a=savedAir;a.p.y=90;a.pilot=a.engine=1;a.gear=a.gearDown=a.grounded=a.braking=0;
 a.throttle=.87f;a.v=forward(a.yaw)*Flight::speed(a.model);auto pristine=a;
 a.bank=.86f;a.bankStick=.94f;a.rollRate=.7f;
 for(int i=0;i<41;i++){++a.age;Flight::strain(1.f/60);}
 verify(a.wings[1].bend.y>.28f&&a.wings[1].bend.y-a.wings[0].bend.y>.25f,"turning wing flex");
 logline("BELL WING FLEX port=%.3f starboard=%.3f",a.wings[0].bend.y,a.wings[1].bend.y);
 auto hit=[&](V p,float radius){return Flight::airportHit(a.p+a.orient().rotate(p),radius);};
 a=pristine;
 int strikes=hit({1.06f,.12f,-2.14f},2.5f);
 verify(strikes&&a.tears&&Flight::cutOut(a,{{1.06f,.12f,-2.14f},0,0})&&!Flight::cutOut(a,{{1.06f,.85f,-1.35f},0,0}),"rounded skin perforation");
 for(int i=0;i<64;i++)Flight::dynamics(a,m.spec,1.f/60);
 verify(!a.crashed&&Flight::breachLoad06(a)>.01f&&a.sink>0,"breached flight penalty");
 a=pristine;
 hit(m.joint[4].pivot,3.8f);
 verify(Flight::Systems::intensity(a,4)>0&&a.spar[4].health<1&&!a.piece[4].away,"nacelle fire");
 for(int i=0;i<320;i++){++a.age;Flight::Systems::advance(a,1.f/60);}
 Flight::dynamics(a,m.spec,1.f/60);
 verify(a.spar[4].health==0&&a.spar[5].health==1&&ab(a.yawRate)>.01f,"single engine failure yaw");
 hit(m.joint[4].pivot,.84f);
 verify(a.spar[4].health==0,"failed engine stays failed");
 hit(m.joint[5].pivot,3.8f);
 for(int i=0;i<320;i++){++a.age;Flight::Systems::advance(a,1.f/60);}
 verify(!a.engine&&Flight::Systems::thrust(a)==0,"dual failure");
 int surfaces=0;
 for(U j=0;j<m.spec.joints;j++)if(m.joint[j].role==3){
  auto& joint=m.joint[j];a=pristine;
  V pt=Flight::Systems::surfaces[a.model][j].p;
  hit(pt,1.3f);
  verify(Flight::Systems::lost(a,j),"individual hinge");
  auto healthy=pristine;
  auto response=[&](Flight::State& craft){
   craft.bankStick=joint.bank?1.f:0.f;craft.pitchStick=joint.pitch?1.f:0.f;craft.rudder=joint.yaw?1.f:0.f;
   Flight::dynamics(craft,m.spec,1.f/60);
   return ab(joint.bank?craft.rollRate:joint.pitch?craft.pitchRate:craft.yawRate);
  };
  float good=response(healthy),bad=response(a);
  verify(bad<good*.92f,"lost flight control authority");surfaces++;
  logline("BELL CONTROL joint=%u intact=%.4f damaged=%.4f",j,good,bad);
 }
 verify(surfaces>=4,"control set");
 a=pristine;hit({6.1f,-.102f,1.393f},4.35f);
 for(int j=0;j<12;j++){++a.age;Flight::strain(1.f/60);}
 verify(a.piece[7].away&&a.spar[3].area<.97f&&a.spar[2].area==1&&!a.crashed,"one wing outer panel separates");
 Flight::dynamics(a,m.spec,1.f/60);
 verify(ab(a.rollRate)>.025f&&a.sink>0,"roll and lift degradation");
 float partial=a.spar[3].area;
 hit({1.59f,-.43f,.20f},7.3f);
 for(int j=0;j<12;j++){++a.age;Flight::strain(1.f/60);}
 verify(a.piece[3].away&&a.spar[3].area==0&&a.spar[2].area==1,"full wing loss");
 logline("BELL FLIGHT DAMAGE outer=%.3f remaining=%.3f detached=%d",partial,a.spar[3].area,a.breaks);
 a=savedAir;Flight::book.approach[0]=origin;
 user=saved;wheelState=driven;motorChoice=choice;Road::clear();eventCount=0;
 logline("BELL VEHICLES %s",ok?"PASS":"FAIL");
 return ok;
}
