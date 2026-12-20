// Private, fixed-tick London scene. The crossing is on the same original
// carriageway as LondonDriveQA. Hold two local walkers in place to make
// contact and clearance reproducible. No test calls the injury handler.
namespace LondonCrowdQA {
namespace Body=Actors::Casualties;
static void run(){
 using BellQA::check;
 check(isTest,"Private London crowd test only");
 if(split)toggleSplit();
 if(streetMode)leaveStreet();
 Menu::open(Menu::NONE);
 check(!streetMode&&!merseyMode&&!skiptonMode,"London crowd map");
 constexpr float dt=1.f/60;
 constexpr V start={-332.f,1.8f,150.f},forwardLane={1,0,0};
 int failures=0;
 auto verify=[&](bool ok,const char* label){
  logline("LONDON CROWD %s %s",ok?"PASS":"FAIL",label);
  failures+=!ok;
 };
 auto step=[](){tick();eventCount=0;};
 auto reset=[&](){
  replay=false;numEdits=0;motorChoice=0;
  clearWorld();memset(keys,0,sizeof keys);
  Menu::act(Menu::DAY);Render::weather=0;Render::rain=0;
  face(start,start+forwardLane);
  check(groundUser(start,2)&&ab(user.eye.x-start.x)<.01f&&ab(user.eye.z-start.z)<.01f,
        "London crowd road fixture");
  motorReset();step();
 };
 reset();
 int who=-1,other=-1;
 for(int i=Actors::nFleet;i<Actors::nAgents;i++){
  auto& a=Actors::states[i];
  if(a.hidden||Actors::seeds[i].kind!=4||len(a.p-start)>174.f||ab(a.p.y)>.95f)continue;
  if(who<0)who=i;else{other=i;break;}
 }
 check(other>=0,"London crowd visible pedestrians");
 auto& subject=Actors::states[who];
 auto place=[](int id,V p){
  p.y=level(p+V{0,.45f,0},1.2f,true);
  check(p.y>-.25f&&p.y<.65f,"London crowd road surface");
  auto& a=Actors::states[id];
  a.p=p;a.dir={1,0,0};a.sign=1;a.moving=a.hidden=false;
  a.bay=0;a.panic=a.dwell=a.speed=a.cruise=0;a.hold=Actors::clockTime+6.f;
 };
 auto crossing=[&](float ahead,float beside){
  V p=user.eye+V{ahead,-1.132f,0};
  place(who,p);place(other,p+V{0,0,beside});
  check(!Body::down(who)&&!Body::down(other),"London crowd reset");
  return subject.p;
 };
 auto report=[&](const char* name,V from){
  logline("LONDON CROWD %s id=%d tick=%d down=%d dead=%d mask=%x settled=%d moved=%.3f pos=%.3f/%.3f/%.3f other=%d",
   name,who,simTick,Body::down(who),Body::dead(who),Body::missing(who),subject.parked,
   len(subject.p-from),subject.p.x,subject.p.y,subject.p.z,Body::down(other));
 };
 auto shot=[&](const char* name,V offset){
  V focus=subject.p+V{0,.37f,0};
  if(Body::missing(subject)){
   V lo=Phys::least(subject.p,Body::limb(subject));
   V hi=Phys::most(subject.p,Body::limb(subject));
   if(auto part=Body::second(subject)){lo=Phys::least(lo,part->p);hi=Phys::most(hi,part->p);}
   focus=(lo+hi)*.5f+V{0,.17f,0};
   offset=norm(offset)*mx(len(offset),1.2f*len(hi-lo)+3.1f);
  }
  auto cam=look(focus+offset,focus);cam.tanHalfY=.394f;
  Phys::blend=1;BellQA::frame(cam,name);
 };
 // First move comes from a real motor tick. Start outside the nose,
 // including the pedestrian radius. Keep a second person clear to one side.
 float nose=Actors::halfLength(Road::spec(motorChoice).mesh);
 // Check the accepted vehicle displacement, not a call to the body code.
 // Low force knocks the walker down intact. Opposing shoulder contacts
 // on the same road should separate opposite trouser legs.
 for(int test=0;test<3;test++){
  reset();V contact=crossing(nose+.225f,5.62f);
  subject.p.z+=test==1?.33f:-.33f;
  user.v=test?16.5f:7.5f;travel(dt,0,0,false,false);
  report(test?"side contact":"low force",contact);
  U expected=test==1?4u:8u;
  if(test)verify(Body::cause(subject)==Body::Vehicle&&Body::missing(subject)==expected&&
                  Body::dead(subject)&&!Body::second(subject),"local side-specific vehicle contact");
  else verify(Body::down(subject)&&!Body::dead(subject)&&!Body::missing(subject),
              "low speed contact leaves clothing and limbs intact");
 }
 reset();
 V from=crossing(nose+.395f,5.62f),driver=user.eye;
 user.v=33.f;
 travel(dt,0,0,false,false);step();
 report("car",from);
 bool struck=Body::down(who)&&Body::cause(subject)==Body::Vehicle;
 verify(struck&&Body::dead(who)&&user.eye.x-driver.x>.25f,"driven vehicle contact");
 verify(Body::second(subject)&&Body::valid(subject)&&(Body::missing(who)&3)&&
        (Body::missing(who)&12),"severe vehicle contact releases two independent parts");
 verify(!Body::down(other),"adjacent pedestrian clear of moving vehicle");
 if(struck){
  V firstStart=Body::limb(subject);
  V otherStart=Body::second(subject)?Body::second(subject)->p:V{};
  // Carry the car out of frame. Continue ordinary simulation to rest.
  for(int i=0;i<225;i++){
   if(i<31)travel(dt,0,0,false,false);
   else if(i==31){user.mode=0;user.v=0;}
   step();
   if(i==10){
    auto q=Body::second(subject);
    verify(q&&len(Body::limb(subject)-firstStart)>.35f&&len(q->p-otherStart)>.35f&&
           len(q->p-Body::limb(subject))>.85f&&q->speed!=subject.bay,"distinct ballistic paths");
   }
  }
  report("rest",from);
  float support=level(subject.p+V{0,.43f,0},1.4f,true);
  verify(subject.parked&&ab(subject.p.y-support)<.085f&&len(subject.p-from)>.15f,
         "vehicle response settles on ground");
  shot("london-crowd-crossing",{-2.58f,2.26f,4.35f});
  // The simulation digest omits walker poses. Check the actual transit
  // snapshot, including any detached part, after clearing the live world.
  auto prior=subject;
  Body::Loose loose=Body::second(subject)?*Body::second(subject):Body::Loose{};
  verify(Body::second(subject)&&!loose.speed&&!subject.bay&&
         len(loose.p-Body::limb(subject))>1.f,"both loose parts settle separately");
  int stop=simTick;
  save();numEdits=0;clearWorld();
  verify(!Body::down(who)&&!Body::extra.n,"world reset releases pedestrian and parts");
  replayStart(true,true);bool loaded=replay;
  for(int i=0;i<stop&&replay;i++)step();
  replayCommands();
  bool same=loaded&&!replay&&simTick==stop&&Body::dead(who)&&
    prior.light==subject.light&&prior.bay==subject.bay&&prior.parked==subject.parked&&
    ab(prior.t-subject.t)<.0001f&&len(prior.p-subject.p)<.0001f&&len(prior.dir-subject.dir)<.0001f;
  if(same&&Body::missing(who))same=len(Body::limb(prior)-Body::limb(subject))<.0001f;
  auto restoredPart=Body::second(subject);
  same=same&&restoredPart&&len(restoredPart->p-loose.p)<.0001f&&restoredPart->speed==loose.speed;
  verify(same,"disk restore of pose and damage");
  if(same){
   for(int i=0;i<15;i++)step();
   verify(Body::dead(who)&&len(subject.p-prior.p)<.03f,"no snap back to authored route");
   shot("london-crowd-restored",{3.43f,2.78f,-2.94f});
  }
 }
 // Release a block of London masonry from rest. Confirm both a free fall
 // before contact and the absence of any hit outside the falling column.
 reset();user.mode=0;from=crossing(6.2f,5.62f);
 // A large slab leaves room to attempt to run before contact.
 place(other,from+V{6,0,0});
 constexpr int brick=3338748;
 check(brick<nbox&&(boxes[brick].flags&255)==3,"London crowd masonry source");
 int id=Phys::Patch::insertSingle(brick,from+V{0,10.5f,0},{2.46f,.218f,2.46f},false,-1);
 Phys::updateCounts();
 float speed=0;
 for(int i=0;i<100&&!Body::down(who);i++){
  step();speed=mx(speed,-Phys::bodies[id].v.y);
 }
 float height=Phys::bodies[id].p.y-from.y;
 logline("LONDON CROWD masonry dy=%.3f speed=%.3f",height,speed);
 report("masonry",from);
 verify(Body::down(who)&&Body::cause(subject)==Body::Debris&&height<2.45f&&speed>8.f,
        "falling masonry contact under gravity");
 verify((Body::missing(who)&3)&&Body::valid(subject),"heavy overhead slab releases a sleeve");
 verify(!Body::down(other),"masonry misses adjacent pedestrian");
 // Route both tools through the production edit dispatcher. The bystander
 // stands on the same road, beyond the physical blast radius.
 reset();user.mode=0;from=crossing(6.2f,5.62f);
 V point=from+V{0,.96f,.21f};
 int touched=execute({simTick,0,point,forwardLane*8.f,.58f},true);
 report("direct",from);
 verify(touched>0&&Body::dead(who)&&Body::cause(subject)==Body::Direct&&!Body::down(other),
        "local tool contact and clearance");
 verify(!Body::missing(who),"moderate direct contact does not split");
 reset();user.mode=0;
 from=crossing(6.2f,5.62f);
 int local=execute({simTick,0,from+V{-.64f,.90f,0},{},2.1f,.82f,2},true);
 report("small blast",from);
 verify(local>0&&Body::cause(subject)==Body::Blast&&(Body::missing(subject)&3)&&
        !Body::second(subject)&&!Body::down(other),"small local burst separates one sleeve only");
 reset();user.mode=0;
 from=crossing(6.2f,5.62f);
 place(other,from+V{2.65f,0,0});
 int burst=execute({simTick,0,from+V{-.53f,.74f,0},{},4.f,.82f,2},true);
 report("blast",from);
 verify(burst>0&&Body::down(who)&&Body::cause(subject)==Body::Blast,"blast command contact");
 verify(Body::second(subject)&&Body::valid(subject),"blast separates multiple parts at close range");
 verify(Body::down(other)&&!Body::dead(other)&&!Body::missing(other),
        "outer blast falloff leaves limbs attached");
 if(Body::down(who)){
  for(int i=0;i<126;i++)step();
  shot("london-crowd-aftermath",{-3.69f,2.65f,4.54f});
 }
 // Real, unmodified venue coordinates from life.bin. Use a pair close
 // enough for one to witness the incident while outside the contact area.
 reset();user.mode=0;
 namespace Staff=Actors::Staff06;
 constexpr int staffIndex=4488,witness=4489;
 static_assert(witness<Actors::Passage::nStaff);
 auto& worker=Staff::states[staffIndex];
 auto& neighbour=Staff::states[witness];
 V origin=Actors::Passage::staff[staffIndex].from;
 check(Staff::ready&&len(worker.p-origin)<.05f&&len(neighbour.p-worker.p)>2&&
       len(neighbour.p-worker.p)<10,"London venue pair");
 face(origin+V{2.8f,1.65f,2.5f},origin+V{0,1,0});
 int direct=execute({simTick,0,worker.p+V{0,1.06f,0},forwardLane*8.f,.58f},true);
 bool staffHit=direct>0&&Body::dead(worker)&&Body::cause(worker)==Body::Direct;
 verify(staffHit,"direct command at original London venue occupant");
 verify(!Body::down(neighbour)&&neighbour.panic>Actors::clockTime,"venue witness reaction");
 if(staffHit){
  for(int i=0;i<48;i++)step();
  auto savedWorker=worker,savedNeighbour=neighbour;
  int end=simTick;
  save();numEdits=0;clearWorld();
  verify(!Body::down(worker),"venue reset clears impact");
  replayStart(true,true);bool loaded=replay;
  for(int i=0;i<end&&replay;i++)step();
  replayCommands();
  bool restored=loaded&&!replay&&simTick==end&&Body::dead(worker)&&worker.light==savedWorker.light&&
    len(worker.p-savedWorker.p)<.0001f&&ab(worker.t-savedWorker.t)<.0001f&&
    len(neighbour.p-savedNeighbour.p)<.0001f&&ab(neighbour.panic-savedNeighbour.panic)<.0001f;
  verify(restored,"disk restore of venue impact and witness");
  verify(restored&&!Body::extra.n,"legacy-size NPC record loads without optional parts");
  if(restored){
   bool found=false;
   Staff::nearby(worker.p,.32f,[&](Actors::State&,int i){if(i==staffIndex)found=true;});
   verify(found,"venue lookup rebuilt after restore");
  }
  logline("LONDON CROWD venue id=%d role=%u displacement=%.3f witness=%.3f",staffIndex,
   Actors::Passage::staff[staffIndex].role,len(savedWorker.p-origin),
   len(savedNeighbour.p-Actors::Passage::staff[witness].from));
 }
 // Use the real venue pair and a small local burst. Save during flight,
 // then compare the restored positions and subsequent trajectory.
 reset();user.mode=0;
 face(origin+V{2.8f,1.65f,2.5f},origin+V{0,1,0});
 int count=execute({simTick,0,worker.p+V{.03f,1.03f,0},{},2.1f,.82f,2},true);
 bool pair=count&&Body::cause(worker)==Body::Blast&&Body::second(worker)&&Body::valid(worker);
 verify(pair&&!Body::missing(neighbour),"venue burst releases parts only at the local contact");
 if(pair){
  for(int j=0;j<6;j++)step();
  int end=simTick;auto pose=worker;auto loose=*Body::second(worker);
  save();
  for(int j=0;j<7;j++)step();
  auto later=worker;auto next=*Body::second(worker);
  numEdits=0;clearWorld();replayStart(true,true);bool loaded=replay;
  for(int j=0;j<end&&replay;j++)step();
  replayCommands();
  auto p=Body::second(worker);
  bool exact=loaded&&!replay&&simTick==end&&p&&worker.light==pose.light&&
             worker.bay==pose.bay&&len(Body::limb(worker)-Body::limb(pose))<.0001f&&
             p->speed==loose.speed&&len(p->p-loose.p)<.0001f;
  verify(exact&&loose.speed,"save restores both moving venue parts");
  if(exact){
   for(int j=0;j<7;j++)step();
   p=Body::second(worker);
   verify(p&&len(worker.p-later.p)<.025f&&len(Body::limb(worker)-Body::limb(later))<.025f&&
          len(p->p-next.p)<.025f,"venue parts continue on restored trajectories");
  }
 }
 logline("LONDON CROWD failures=%d",failures);
 check(!failures,"London pedestrian impacts");
}
} // namespace LondonCrowdQA
