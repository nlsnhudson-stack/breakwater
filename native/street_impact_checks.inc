// Exercise real travel(), the fixed step, street rows and in-world vehicles.
// Initial speed is specified in m/s. No camera or test collision proxies.
static void frame(Camera,const char*);
static void streetImpactChecks(){
 check(isTest&&opt("--test"),"street impacts require test slot");
 start();
 struct Case {const char* name;V p,dir;float speed,throttle;int model,ticks;};
 const Case cases[]={
  {"parked",{-22.5f,0,2.86f},{1,0,0},21,0,0,55},
  {"nudge",{-19.85f,0,2.86f},{1,0,0},2.2f,.2f,0,72},
  {"scrape",{-23,0,.06f},{1,0,.179f},19,0,0,39},
  {"bench",{11.835f,0,-2.4f},{0,0,1},15,0,0,34},
  {"tree",{51.689f,0,2.35f},{0,0,-1},21,0,3,27},
  {"shop",{36.14f,0,1.38f},{0,0,-1},24,0,0,38},
  {"rigid",{136,0,0},{-1,0,0},21,.45f,3,76},
  {"reverse",{-21.3f,0,2.86f},{-1,0,0},-9,0,0,48}
 };
 int failures=0,caseId=0;
 for(auto& t:cases){
  numEdits=0;replay=false;clearWorld();visitStreet();consume();
  streetSelectCar(t.model);
  check(user.mode==2&&motorChoice==t.model,"street impact car");
  auto dir=norm(t.dir),run=t.speed<0?-dir:dir;
  V origin=local(t.p+V{0,1.132f,0});
  user.eye=origin;user.v=t.speed;user.yaw=atan2f(dir.x,-dir.z);
  tick();eventCount=0;
  auto& parked=Actors::states[Actors::nRoad];V parkedAt=parked.p;
  auto& target=Actors::dents[Actors::nRoad];
  float clearance=0,closure=0;
  if(caseId==1){
   // Measure the initial bumper gap from the surviving cells. Compare
   // relative travel throughout the push, before the taxi can move away.
   auto from=Road::drivePose(origin-V{0,1.12f,0},user.yaw),to=from;
   to.foot+=run*1.04f;
   U kind=Actors::seeds[Actors::nRoad].kind;
   Road::HullSweep probe(from,to,Road::spec(motorChoice).mesh,wheelState.panel.missing);
   probe.other(Road::parkedPose(parkedAt,parked.dir,kind,target.missing),kind,target.missing,Actors::nRoad);
   if(probe.best.zone>=0)clearance=1.04f*probe.best.fraction;
  }
  int first=-1,updates=0,pulses=0;
  float peak=0,back=0,recoil=0,carry=0,worst=0,lean=0,heave=0;
  for(int j=0;j<t.ticks;j++){
   V old=user.eye;
   float v=user.v;
   travel(1.f/60,t.throttle,0,false,false);
   float ds=dot(user.eye-old,run),distance=dot(user.eye-origin,run);
   float forwardSpeed=user.v*(t.speed<0?-1.f:1.f);
   peak=mx(peak,distance);back=mx(back,peak-distance);recoil=mx(recoil,-forwardSpeed);
   worst=mx(worst,ab(v-user.v));lean=mx(lean,ab(wheelState.pitch));heave=mx(heave,ab(wheelState.tyres.lean));
   if(ab(v-user.v)>1.5f||wheelState.panel.count||target.count){
    if(first<0){first=j;carry=forwardSpeed;}
   }
   if(ds<-.001f)++pulses;
   if(caseId==1)closure=mx(closure,distance-dot(parked.p-parkedAt,run));
   tick();
   if(caseId==1)closure=mx(closure,distance-dot(parked.p-parkedAt,run));
   if(opt("--shots"))Render::GPU::impacts(events,eventCount,(simTick-1+Phys::blend)/60.f);
   eventCount=0;
   if(ab(v-user.v)>1.5f||j==first||j+1==t.ticks){
    if(updates++<10)logline("IMPACT STEP %s frame=%d p=%.3f,%.3f y=%.3f v=%.3f->%.3f side=%.3f damage=%d target=%d bits=%x flags=%x edits=%d",
     t.name,j,user.eye.x,user.eye.z-streetOrigin.z,user.eye.y,v,user.v,wheelState.tyres.lateral,wheelState.panel.count,target.count,wheelState.panel.missing,Road::barrier06,numEdits);
   }
   if(opt("--shots")&&first>=0&&(j==first+3||j==first+14)&&(caseId==0||caseId==3||caseId==5)){
    V at=user.eye+run*1.21f;
    V side={-run.z,0,run.x};
    if(caseId==0)side=-side;
    Camera c=look(at-run*4.35f+side*5.56f+V{0,2.16f,0},at);
    c.tanHalfY=.459f;
    char path[64];sprintf(path,"impact-%s-%d",t.name,j-first);frame(c,path);
   }
  }
  float dist=dot(user.eye-origin,run),shove=len(parked.p-parkedAt);
  int cuts=0,rows=0,glass=0,wood=0;
  for(int i=0;i<numEdits;i++)cuts+=!edits[i].id;
  for(int i=streetFirst;i<nbox;i++)if(removed[i]){
   rows++;glass+=(boxes[i].flags&255)==5;wood+=(boxes[i].flags&255)==6;
  }
  auto& d=wheelState.panel;
  bool ok=recoil<.16f&&back<.045f&&pulses<3;
  switch(caseId){
   case 0:ok&=target.count&&d.count&&d.crumple[0]>.01f&&dist-shove<3.72f&&shove>.5f&&!d.fire&&!target.fire;break;
   case 1:{
    float ahead=dot(parked.p-parkedAt,run);
    logline("IMPACT NUDGE gap=%.4f closure=%.4f ahead=%.4f speed=%.3f",clearance,closure,ahead,user.v);
    ok&=!target.count&&!d.count&&!pulses&&first>=0&&carry>.25f&&carry<t.speed&&
        user.v>.25f&&user.v<4.f&&ahead>.5f&&shove<3.f&&dist>1.f&&
        clearance>0&&closure<=clearance+.025f&&ab(dist-ahead-clearance)<.12f;
    break;
   }
   case 2:ok&=dist>8.2f&&user.v>9&&d.count&&target.count&&back<.01f;break;
   case 3:ok&=rows>0&&dist>6.08f;break;
   case 4:ok&=wood>0&&dist>6.45f;break;
   case 5:ok&=glass>0&&dist>9.6f&&d.count;break;
   case 6:ok&=dist<14.f&&dist>3&&d.count&&ab(user.v)<.25f;break;
   case 7:ok&=d.count&&target.count&&dist-shove<2.48f;break;
  }
  if(caseId==0||caseId==1||caseId==5){
   int frameNumber=simTick,changes=numEdits,bodies=Phys::bodies.n;
   U digest=stateHash(),mask=d.missing,otherMask=target.missing;V userAt=user.eye,carAt=parked.p;
   float coast=parked.speed;
   save();
   bool crc=Save06::verify("native-check.bin",false);
   replayStart(true,true);bool began=replay;
   for(int j=0;j<=frameNumber+1&&replay;j++){tick();eventCount=0;}
   bool restored=crc&&began&&!replay&&frameNumber==simTick&&changes==numEdits&&digest==stateHash()&&
     bodies==Phys::bodies.n&&mask==wheelState.panel.missing&&otherMask==target.missing&&
     len(userAt-user.eye)<.001f&&len(carAt-parked.p)<.001f&&ab(coast-parked.speed)<.001f;
   logline("IMPACT RESTORE %s %s edits=%d tick=%d digest=%08x/%08x bodies=%d/%d shift=%.5f",
     t.name,restored?"PASS":"FAIL",changes,frameNumber,digest,stateHash(),bodies,Phys::bodies.n,len(parked.p-carAt));
   ok&=restored;
  }
  failures+=!ok;
  logline("IMPACT RESULT %s %s first=%d entry=%.2f carry=%.3f dist=%.3f back=%.4f reverse=%.3f pulses=%d loss=%.2f shove=%.3f dmg=%d/%d wear=%.3f crush=%.3f pitch=%.4f roll=%.4f cuts=%d rows=%d glass=%d wood=%d edits=%d",
   t.name,ok?"PASS":"FAIL",first,t.speed,carry,dist,back,recoil,pulses,worst,shove,d.count,target.count,d.wear,d.crumple[0],lean,heave,cuts,rows,glass,wood,numEdits);
  ++caseId;
 }
 // The same tyre model and 60 Hz input used in play, starting from rest
 // on the marked runway. Separate braking input from reverse engagement.
 for(int car=0;car<8;car++){
  numEdits=0;replay=false;clearWorld();visitStreet();
  streetSelectCar(StreetMotor::slots[car].choice);
  V launch=local({180,1.132f,-4.6f});
  user.eye=launch;user.yaw=1.57079633f;
  int launchTicks=0,brakeTicks=0;float oneSecond=0;
  for(;launchTicks<300&&user.v<26.8224f;launchTicks++){
   travel(1.f/60,1,0,false,false);tick();eventCount=0;
   if(launchTicks==59)oneSecond=user.v;
  }
  float speed=user.v,distance=user.eye.x-launch.x;
  V brakes=user.eye;
  for(;brakeTicks<210&&user.v>.04f;brakeTicks++){
   travel(1.f/60,-1,0,false,false);tick();eventCount=0;
  }
  float stop=user.eye.x-brakes.x;
  float stopped=user.v;
  motorReset();user={local({300,1.132f,-7}),1.57079633f,0,13,0,2,true};
  for(int k=0;k<38;k++){
   travel(1.f/60,.35f,.69f,false,false);tick();eventCount=0;
  }
  float angle=user.yaw-1.57079633f,speedOut=user.v;
  float slip=0,roll=0;
  if(car==6){
   for(int k=0;k<21;k++){
    travel(1.f/60,1,.74f,false,true);tick();eventCount=0;
    slip=mx(slip,ab(wheelState.tyres.lateral));roll=mx(roll,ab(wheelState.tyres.lean));
   }
   for(int k=0;k<48;k++){
    travel(1.f/60,.37f,k<12?-.35f:0,false,false);tick();eventCount=0;
   }
   logline("IMPACT DRIFT peak=%.3f residual=%.3f roll=%.4f speed=%.3f",slip,wheelState.tyres.lateral,roll,user.v);
   if(slip<1.5f||ab(wheelState.tyres.lateral)>slip*.81f||user.v<2)++failures;
  }
  bool ok=speed>=26.8224f&&stopped>=-.02f&&stopped<=.04f&&stop>.1f&&stop<43&&angle>.07f&&angle<1.2f&&speedOut>7;
  logline("IMPACT SPRINT car=%d %s one_s=%.3f zero_to_sixty_mph=%.3f distance=%.3f stop_s=%.3f stop_m=%.3f stopped=%.3f turn_deg=%.2f exit=%.3f",
    car,ok?"PASS":"FAIL",oneSecond,launchTicks/60.f,distance,brakeTicks/60.f,stop,stopped,angle*57.29578f,speedOut);
  failures+=!ok;++caseId;
 }
 ++caseId; // Drift exit is assessed separately.
 // Repeated approaches to the same hard stop. Reposition just the driver
 // between runs. Damage, tyre wear, detached bodies and the clock persist.
 {
  numEdits=0;replay=false;clearWorld();visitStreet();streetSelectCar(3);
  auto& d=wheelState.panel;
  bool ok=true;int separations=0;
  for(int round=0;round<8;round++){
   user={local({136,1.132f,0}),-1.57079633f,0,21,0,2,true};
   wheelState.tyres.lateral=wheelState.tyres.rate=0;
   float wear=d.wear;U old=d.missing;int count=d.count;
   for(int j=0;j<44&&ab(user.v)>.5f;j++){
    travel(1.f/60,.45f,0,false,false);tick();eventCount=0;
   }
   if(d.missing!=old)++separations;
   ok&=d.count>count&&d.wear>wear&&d.wear-wear<.17f&&!d.disabled&&!d.fire&&!d.exploded;
   logline("IMPACT WEAR run=%d hits=%d health=%.3f crush=%.3f missing=%x fire=%.3f leak=%.3f usable=%d",
    round+1,d.count,1-d.wear,d.crumple[0],d.missing,d.fire,d.fuel,!d.disabled);
   if(opt("--shots")&&(round==0||round==3||round==7)){
    V at=user.eye+V{-.37f,-.24f,0};
    Camera c=look(at+V{-3.15f,2.19f,-5.83f},at);
    c.tanHalfY=.382f;
    frame(c,round==0?"wear-1":round==3?"wear-4":"wear-8");
   }
  }
  user={local({220,1.132f,0}),1.57079633f,0,0,0,2,true};
  wheelState.tyres.lateral=wheelState.tyres.rate=0;
  for(int k=0;k<72;k++){travel(1.f/60,1,0,false,false);tick();eventCount=0;}
  float speed=user.v;
  ok&=separations>=2&&d.crumple[0]>.35f&&d.wear>.15f&&d.wear<.60f&&speed>6.f;
  for(int k=0;k<360;k++){travel(1.f/60,0,0,false,true);tick();eventCount=0;}
  ok&=!d.disabled&&!d.fire&&!d.exploded;
  logline("IMPACT ENDURANCE %s hits=%d stages=%d health=%.3f launch=%.3f fire=%.3f disabled=%d",
    ok?"PASS":"FAIL",d.count,separations,1-d.wear,speed,d.fire,d.disabled);
  // Crossing with a damaged chassis must work without healing the car.
  U lost=d.missing;
  int sample=-1;
  for(int i=ownerStart[63000];i<ownerStart[63001]&&sample<0;i++){
   int r=ownerRows[i];if((boxes[r].flags&255)==3)sample=r;
  }
  check(sample>=streetFirst,"step source");
  user={local({300,1.132f,5}),1.57079633f,0,11.5f,0,2,true};
  wheelState.tyres.lateral=wheelState.tyres.rate=0;
  float x=user.eye.x;
  Phys::Patch::insertSingle(sample,{x+5,.12f,user.eye.z},{1,.12f,2.f},true,-1);
  Phys::updateCounts();
  float height=0,tyreHeight=0;int before=d.count;
  for(int i=0;i<118;i++){
   travel(1.f/60,1,0,false,false);tick();eventCount=0;
   height=mx(height,user.eye.y-1.132f+wheelState.tyres.heave);
   for(float y:wheelState.tyres.height)tyreHeight=mx(tyreHeight,y);
  }
  bool over=tyreHeight>.21f&&height>.04f&&user.eye.x>x+9&&user.grounded&&d.missing==lost&&d.count==before;
  logline("IMPACT DAMAGED RIDE %s raised=%.3f dist=%.2f missing=%x tyre=%.3f z=%.2f y=%.2f",over?"PASS":"FAIL",height,user.eye.x-x,d.missing,tyreHeight,user.eye.z-streetOrigin.z,user.eye.y);
  ++caseId;failures+=!(ok&&over);
 }
 // Controlled local strikes exercise the exact release and tyre code
 // without relying on a roadside fixture to pick a particular wheel.
 {
  numEdits=0;replay=false;clearWorld();visitStreet();streetSelectCar(0);
  auto& d=wheelState.panel;auto& t=Coach::Street::plan(Road::spec(0).mesh);
  user={local({245,1.132f,0}),1.57079633f,0,0,0,2,true};
  V ground=user.eye-V{0,1.12f,0};
  V points[]={{t.l,.58f,0},{-.4f,.68f,-t.w},{-t.l,.53f,0},{t.front,t.radius,t.track}};
  U before=0;
  for(int k=0;k<4;k++){
   before=d.missing;motorImpact(ground+points[k],k==3?31.f:24.f);
  }
  U wheel=1u<<21;
  int parts=0;
  for(int i=0;i<Phys::bodies.n;i++)parts+=Phys::bodies[i].vehicle;
  bool ok=!(before&wheel)&&(d.missing&wheel)&&(d.missing&(1u<<Coach::Street::Bonnet))&&
    (d.missing&(1u<<Coach::Street::Boot))&&parts>=4&&!d.disabled&&!d.fire;
  for(int k=0;k<62;k++){
   travel(1.f/60,1,0,false,false);tick();eventCount=0;
  }
  auto& a=wheelState.tyres;
  float pull=wheelState.steer,grip=a.grip[1]/mx(.0001f,a.grip[0]),launch=user.v;
  ok&=grip<.25f&&ab(pull)>.006f&&launch>4&&!d.disabled;
  auto old=d;
  streetVehicleToggle();streetSelectCar(0);
  ok&=user.mode==2&&d.missing==old.missing&&d.wear==old.wear&&!d.disabled;
  logline("IMPACT BREAKAWAY %s before=%x after=%x bodies=%d grip=%.3f pull=%.4f launch=%.3f health=%.3f",
    ok?"PASS":"FAIL",before,d.missing,parts,grip,pull,launch,1-d.wear);
  ++caseId;failures+=!ok;
 }
 logline("BELL IMPACTS passed=%d failed=%d",caseId-failures,failures);
 check(!failures,"street impact assertions");
}
