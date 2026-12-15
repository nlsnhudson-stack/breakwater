// Fixed input runs on an actual London paved surface. Isolate acceleration
// and steering at one point before checking continuous rolling tyre marks.
static void checkTyres(){
 constexpr float dt=1.f/60;
 const V apron{488.f,1.8f,1349.f};
 int sky=Render::weather;float rain=Render::rain;
 auto start=[&](int choice){
  face(apron,apron+V{0,0,-1});
  if(!groundUser(apron,2))fail("Tyre fixture apron");
  motorChoice=choice;motorReset();Render::weather=0;Render::rain=0;
 };
 auto pull=[&](int choice,bool wet){
  start(choice);Render::weather=wet?2:0;
  for(int j=0;j<45;j++)motorDrive(dt,1,0,true,false);
  if(user.v<1||user.v>Road::spec(choice).limit)fail("Driven vehicle acceleration");
  return user.v;
 };
 float dry=pull(0,false),wet=pull(0,true),bus=pull(8,false);
 for(int i=1;i<8;i++)pull(i,false);
 if(!(dry>bus&&dry>wet+.5f))fail("Per-model and wet grip");
 logline("TYRES PASS nine vehicles dry=%.3f wet=%.3f bus=%.3f",dry,wet,bus);
 start(0);
 for(int j=0;j<10;j++)motorDrive(dt,-1,0,false,false);
 if(user.v<-.01f||wheelState.tyres.reverse)fail("Brake before reverse");
 for(int j=0;j<20;j++)motorDrive(dt,-1,0,false,false);
 if(user.v>=-.1f||!wheelState.tyres.reverse)fail("Held reverse");
 start(0);user.v=21;
 for(int j=0;j<18;j++)motorDrive(dt,0,1,true,false);
 if(user.yaw<.002f||ab(wheelState.tyres.lateral)<.001f||wheelState.tyres.rate<=0)fail("Vehicle momentum through turn");
 logline("TYRES PASS brake reverse yaw=%.4f rate=%.4f lateral=%.4f",user.yaw,wheelState.tyres.rate,wheelState.tyres.lateral);
 start(0);user.v=15;
 for(int j=0;j<13;j++)user.eye+=motorDrive(dt,0,0,true,true)*dt;
 int count=Road::track.n;
 if(!count||wheelState.tyres.skid[1]<.9f||wheelState.tyres.travel[2]>=wheelState.tyres.travel[0])fail("Rear lock travel and marks");
 motorRemember();motorReset();motorRestore();
 if(Road::track.n!=count||wheelState.tyres.hand<.9f)fail("Rear lock replay snapshot");
 user.grounded=false;
 for(int j=0;j<5;j++)user.eye+=motorDrive(dt,0,0,true,true)*dt;
 if(Road::track.n!=count)fail("Airborne tyre marks");
 logline("TYRES PASS skid marks=%d retry=%d no airborne marks",count,Road::track.n);
 // A narrow surviving member just beyond the rear corner of a bus.
 // The vehicle must stop on the side and when turning into it, but may
 // move away. Isolate it vertically from the existing map and traffic.
 float flank=Coach::Street::plan(1).w+.04f;
 V foot{0,650,0},post=foot+V{flank+.10f,2.f,4.8f};
 user.eye=foot+V{0,1.12f,0};user.yaw=0;motorChoice=8;motorReset();
 Phys::Patch::insertSingle(0,post,{.10f,.8f,.10f},true,-1);Phys::updateCounts();
 if(motorSideContact(foot,0)||!motorSideContact(foot+V{.06f,0,0},0))fail("Bus rear corner");
 V witness=motorWitness({});
 if(ab(witness.x-flank)>.002f||witness.z<4.69f||!motorSideContact(foot,-.08f))fail("Bus rear witness and turn");
 user.eye.x=.06f;
 if(motorSideContact(foot+V{.04f,0,0},0))fail("Bus can separate from a side contact");
 motorChoice=0;
 if(motorSideContact(foot,-.08f))fail("Shorter vehicle clears rear contact");
 logline("TYRES PASS bus rear corner and turn, witness=(%.2f %.2f %.2f), escape and smaller vehicle",witness.x,witness.y,witness.z);
 Render::weather=sky;Render::rain=rain;motorChoice=0;numEdits=0;replay=false;clearWorld();
}
// Cars06: semantic parts shed first, crumple folds, fuel leaks, engine
// fire explodes. Uses the baked saloon shell and the production tear path.
static void checkCars06(){
 using namespace Actors;
 Damage glass{};tear06(glass,0,{0,1.3f,.8f},12);
 if(!(glass.missing&(1u<<15)))fail("Window zone shatters first");
 Damage door{};tear06(door,0,{0,.6f,.9f},20);
 if(!(door.missing&(1u<<5)))fail("Door zone tears off");
 Damage bonnet{};tear06(bonnet,0,{2.2f,.7f,.3f},24);
 if(!(bonnet.missing&((1u<<8)|(1u<<9)))||bonnet.crumple[0]<=0)
  fail("Bonnet sheds and nose crumples");
 Damage wheel{};wheel.wear=.5f;tear06(wheel,0,{1.44f,.36f,.9f},40);
 if(!(wheel.missing&(1u<<21)))fail("Front wheel torn off when wrecked");
 Damage rear{};tear06(rear,0,{-2.3f,.6f,0},60);
 if(rear.fuel<=.22f||rear.crumple[1]<=0)fail("Hard rear hit leaks fuel");
 Damage burning{};
 for(int i=0;i<6&&burning.fire<=0;i++)tear06(burning,7,{2.2f,.7f,.3f},28);
 if(burning.fire<=0)fail("Repeated frontal hits ignite engine");
 burning.fuel=.6f;
 int event=Cars06::FireNone;
 for(int i=0;i<3600&&!event;i++)event=stepCarFire06(burning,1.f/60);
 if(event!=Cars06::FireExploded||!burning.exploded||!burning.disabled)
  fail("Fuel fire explodes");
 U mask=explode06(burning,7);
 if(mask&((1u<<22)|(1u<<23)))fail("Explosion keeps rear wheels on wreck");
 logline("CARS06 PASS window/door/bonnet/wheel shed, crumple, leak, fire, explosion mask=%06x",mask);
}
// Production paths, real traffic seeds and current road geometry.
void checkMotors(){
 numEdits=0;replay=false;clearWorld();
 if(!Actors::nCars)fail("No London traffic");
 checkTyres();
 checkCars06();
 int target=-1;
 for(int i=0;i<Actors::nCars;i++)if(Actors::seeds[i].kind==7){target=i;break;}
 if(target<0)fail("No sports car seed");
 const V start=Actors::states[target].p;
 face(start+V{0,11,0},start+V{0,0,1});
 for(int i=0;i<38;i++)tick();
 // Pick a travelling vehicle with clear space in front, avoiding ambiguous
 // ray results at intersections. Do not reposition or unhide any traffic.
 int car=-1;
 V hit={},heading={};
 for(int j=0;j<Actors::nNear;j++){
  int i=Actors::neighbours[j];
  auto& a=Actors::states[i];
  if(a.hidden||!a.moving||a.speed<1||Actors::seeds[i].kind==1||Actors::seeds[i].kind==3)continue;
  V o=a.p+a.dir*3.59f+V{0,.58f,0},n={};
  float range=4;
  if(Actors::trafficRay(o,-a.dir,range,n)!=i||range<1.f||range>1.45f||dot(n,a.dir)<.99f)continue;
  car=i;heading=a.dir;hit=o-a.dir*range;break;
 }
 if(car<0)fail("Moving car ray");
 auto& a=Actors::states[car];
 V local=Actors::localHit(car,hit);
 if(ab(local.x-Actors::halfLength(Actors::seeds[car].kind))>.02f||ab(local.z)>.02f)fail("Traffic local hit");
 float limit=.44f;
 V normal={};
 if(Actors::trafficRay(a.p+a.dir*3.59f+V{0,.58f,0},-heading,limit,normal)>=0||limit!=.44f)fail("Traffic ignored nearer obstruction");
 logline("MOTORS PASS moving traffic ray car=%d speed=%.3f local_x=%.3f",car,a.speed,local.x);
 if(!execute({simTick,-100-car,local,-heading,1.f},true)||Actors::dents[car].count!=1||a.speed!=0||!a.brake)fail("Traffic local damage");
 V mid=a.p+heading*3.08f+V{0,.747f,0};
 face(mid+heading+V{0,.373f,0},mid);
 motorChoice=3;motorReset();user.mode=2;user.v=25;user.grounded=true;
 motorDrive(1.f/60,0,.5f,false,false);
 if(!(wheelState.distance>0&&wheelState.steer>0))fail("Wheel spin and steer");
 if(motorContact(mid+V{0,10,0},{.94f,.585f,.94f},true))fail("Above car contact");
 // London now slices the driver's live Bell mesh. This records -10 cuts
 // instead of forcing a whole panel off for every traffic collision.
 U clean=CarCuts::digest();
 if(!motorContact(mid,{.94f,.585f,.94f},true))fail("Motor contact missing");
 int releases=0,cuts=0;
 for(int i=0;i<numEdits;i++){releases+=edits[i].id==-9;cuts+=edits[i].id==-10;}
 U damaged=CarCuts::digest(),missing=wheelState.panel.missing;
 logline("MOTORS impact releases=%d cuts=%d actor=%x live=%x shell=%08x/%08x",releases,cuts,Actors::dents[car].missing,missing,clean,damaged);
 U shed=Actors::dents[car].missing;
 bool engineLost=(shed&(1u<<Coach::Street::Engine))!=0;
 if(user.v!=0||wheelState.panel.count!=1||!cuts||!releases||clean==damaged||
    Actors::dents[car].count!=2||!shed||Actors::dents[car].disabled!=engineLost)fail("Motor contact without rebound");
 logline("MOTORS PASS relative collision brake=1 stopped=%.3f hits=%d",user.v,numEdits);
 for(int i=0;i<9;i++)tick();
 const V end=a.p;
 save();
 for(int load=0;load<2;load++){
  if(load){numEdits=0;replay=false;clearWorld();motorChoice=0;}
  replayStart(load,true);
  if(!replay)fail("Car replay start");
  for(int i=0;i<100&&simTick<stopTick;i++)tick();
  replayCommands();
  if(replay||motorChoice!=3||wheelState.panel.count!=1||Actors::dents[car].count!=2||
     Actors::dents[car].missing!=shed||wheelState.panel.missing!=missing||CarCuts::digest()!=damaged||
     Actors::dents[car].disabled!=engineLost||len(a.p-end)>.001f||user.mode!=2)fail("Car replay persistence");
  logline("MOTORS PASS %s car=%d dents=%d driven=%d",load?"disk":"replay",car,Actors::dents[car].count,wheelState.panel.count);
 }
 numEdits=0;replay=false;clearWorld();motorChoice=0;
 if(Actors::dents[car].count||wheelState.panel.count)fail("Car restore");
 logline("MOTORS PASS reset traffic and bodywork");
 int movingStaff=0,looks=0;
 for(int i=0;i<Actors::Passage::nStaff;i++){
  auto& seat=Actors::Passage::staff[i];
  if(seat.role>>8)++looks;
  if(seat.trip<=0)continue;
  Actors::State temp={};
  V at=Actors::staffPose(seat,seat.trip*.5f-seat.phase,temp);
  if(!temp.moving||len(at-(seat.from+V{seat.x,seat.from.y,seat.z})*.5f)>.005f)fail("Staff route midpoint");
  ++movingStaff;
 }
 if(movingStaff!=2757||looks!=7||Actors::nCars-Actors::nRoad!=1307+Actors::reserveCars)fail("London venue and fleet totals");
 logline("LIFE PASS venues=9214 walking=%d local_looks=%d parking=1241 reserve=%d",movingStaff,looks,Actors::reserveCars);
 int ship=Actors::Passage::berth,train=Actors::nCars;
 V launch=Actors::states[ship].p,station=Actors::states[train].p;
 if(!Actors::trains[0].opening||Actors::trains[0].visits!=16)fail("Rail at first station");
 int changes=0;char displayText[80];
 for(int j=0;j<582;j++){
  auto& board=Actors::Passage::boards[j];
  if(board.route<0)continue;
  Actors::departure(board.route,board.station,displayText);
  if(!displayText[0]||displayText[0]=='S'&&displayText[1]=='E')fail("Missing station service");
  ++changes;
 }
 if(changes!=92)fail("Live rail board count");
 logline("LIFE PASS rail boards 490 static, %d live, 92 bus bays",changes);
 Actors::Passage::step(.25f);
 if(len(Actors::states[ship].p-launch)<.2f)fail("Thames navigation");
 Actors::trainStep(train,5.f);
 if(len(Actors::states[train].p-station)>.04f)fail("Station dwell");
 Actors::trainStep(train,3.8f);
 float distance=len(Actors::states[train].p-station);
 if(distance<6.7f||distance>7.1f||Actors::trains[0].opening!=0)fail("Rail acceleration");
 logline("LIFE PASS river 66 ships, rail 23 trains dwell, doors and acceleration metres=%.3f",distance);
 numEdits=0;replay=false;clearWorld();
 auto& vessel=Actors::states[ship];
 face(vessel.p+V{0,2.22f,0},vessel.p+vessel.dir);
 useService();
 if(Actors::riding!=ship||!serviceBusy())fail("Thames boarding");
 V beforeDeck=user.eye;
 for(int j=0;j<42;j++)tick();
 if(len(user.eye-beforeDeck)<1||Actors::riding!=ship)fail("Boat passenger movement");
 Deck::firstPerson=true;
 if(len(getCamera().eye-user.eye)>.002f)fail("Boat deck viewpoint");
 Deck::firstPerson=false;
 useService();
 if(serviceBusy()||Actors::riding!=-1)fail("Thames leave");
 if(!execute({simTick,-100-ship,{0,.63f,1.06f},vessel.dir,6},true)||!Actors::dents[ship].disabled)fail("Thames vessel damage");
 tick();
 if(vessel.speed>.01f||vessel.stride<=0)fail("Thames disabled hull");
 logline("LIFE PASS boat deck boarding, passenger travel, onboard view, leaving, damaged hull");
 numEdits=0;replay=false;clearWorld();
 // Temporarily remove the actual platform support under one door. Restore
 // every edited test row immediately before checking the undamaged state.
 bool tested=false;
 for(int id=Actors::nCars;id<Actors::nFleet&&!tested;id++){
  auto& carriage=Actors::states[id];auto& schedule=Actors::trains[id-Actors::nCars];
  for(int door=0;door<6&&!tested;door++){
   V probe=carriage.p+carriage.dir*((door/2-1)*16.25f+(door&1?4.2f:-4.2f))
          +Deck::right(carriage.dir)*(schedule.side*2.41f)+V{0,.45f,0};
   int ids[64],count=0;
   query(probe,{.135f,.135f,.135f},[&](int row){if(count<64)ids[count++]=row;});
   if(!count||count==64)continue;
   for(int n=0;n<count;n++)removed[ids[n]]=1;
   bool closed=Actors::railDoors(id)&(1<<door);
   for(int n=0;n<count;n++)removed[ids[n]]=0;
   if(!closed||Actors::railDoors(id))fail("Station support closure");
   tested=true;
  }
 }
 if(!tested)fail("Station support sample");
 logline("LIFE PASS actual station door support loss and restoration");
 numEdits=0;replay=false;clearWorld();
}
