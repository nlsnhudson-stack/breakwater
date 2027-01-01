// Out of each aircraft by its door and back in again, on the ground and in the air.
static void mapExit(){
 using namespace Flight;mapStart();int bad=0;char name[60];
 auto test=[&](bool ok,const char* what){if(!ok){++bad;logline("FAIL %s",what);}return ok;};
 auto go=[&](int n){while(n--){tick();eventCount=0;}Phys::blend=1;};
 for(int c=0;c<count;c++)if(offered(c)){
  auto& d=doorway[c];if(!test(d.kind!=0,"Every aircraft has a door"))continue;
  user.mode=0;clearWorld();visitStreet();consume();Flight::reset();
  if(!test(book.count>0,"There are aircraft at the airport"))break;
  State b=book.retired[0];b.model=c;for(auto& k:b.spar)k.reach=span(c)*.5f;b.yaw=0;b.p.y=streetOrigin.y+World::stands[0].p.y+fleet[c].spec.height+.03f;b.pilot=1;plane=b;book.count=0;user.mode=1;go(5);
  auto& a=plane;auto& s=a.walkers[0];test(a.grounded&&!a.crashed,"It stands on the ground");
  auto from=[&](float x,float y,float z,V t){return look(a.p+a.orient().rotate({x,y,z}),a.p+a.orient().rotate(t));};
  const float r=mx(3.2f,d.run*1.35f);auto outside=[&](const char* n){Camera v=from(-d.edge-r*1.25f,d.sill+1.5f,d.z-r*1.05f,{-d.edge-d.run*.4f,d.sill-doorDrop(c)*.32f+.4f,d.z});v.tanHalfY=.62f;sprintf(name,"exit%d-%s",c,n);frame(v,name);};
  outside("shut");
  if(!test(enter(0),"The seat leads to the cabin"))continue;
  s.local={0,cabin[c].floor,d.z};s.yaw=-1.5707963f;s.pitch=-.1f;go(2);sprintf(name,"exit%d-in-shut",c);frame(Flight::view(0),name);
  for(int k=0;k<50;k++){walk(0,1,0,0,0);go(1);}test(s.inside&&!s.outside&&ab(s.local.x)<cabin[c].half,"A shut door keeps you in");
  test(nearDoor(a,s),"The door is in reach");walk(0,0,0,0,0);s.local.x=0;s.v={};useDoor(0);go(35);outside("half");go(60);test(doorOpen(a)&&stepsDown(a),"The door opens and the way down is ready");
  sprintf(name,"exit%d-in-open",c);frame(Flight::view(0),name);outside("open");
  int t=0;float leap=0;V eye=user.eye;while(s.inside&&t<500){walk(0,1,0,0,0);go(1);leap=mx(leap,len(user.eye-eye));eye=user.eye;if(t==(d.kind==1?20:46)&&s.inside)outside("walk");++t;}
  V feet=a.orient().inverse(user.eye-V{0,1.68f,0}-a.p);float high=feet.y+fleet[c].spec.height;
  logline("EXIT %s out after %d ticks, %.1f from the door, feet %.2f above the ground, biggest step %.2f, mode %d",Flight::name(c),t,-feet.x-d.edge,high,leap,user.mode);
  test(!s.inside&&user.mode==1&&ab(high)<.5f&&-feet.x>d.edge,"You walk out onto the ground");test(leap<.45f,"Nothing jumps on the way");
  keys['W']=true;for(int k=0;k<50;k++){travel(1.f/60,1,0,false,false);go(1);}keys['W']=false;test(!Flight::aboard(0)&&user.mode==1,"Walking on takes you away");
  // Back again: up the steps on foot, or by the key at the foot of the slide.
  user.yaw=1.5707963f;t=0;V at=a.p+a.orient().rotate({-d.edge-d.run-.7f,0,d.z});user.eye.x=at.x;user.eye.z=at.z;go(1);test(doorInReach(user),"The door can be reached from outside");
  if(d.kind==1){while(!Flight::aboard(0)&&t<200){climbSteps(user,1);if(Flight::aboard(0))break;travel(1.f/60,1,0,false,false);go(1);++t;}test(Flight::aboard(0)!=nullptr,"Walking at the steps climbs them");while(s.inside&&s.outside&&t<600){walk(0,1,0,0,0);go(1);++t;}}
  else test(boardDoor(user),"The key at the slide takes you aboard");
  go(2);logline("EXIT %s back in after %d ticks inside=%d outside=%d support=%d y=%.3f vy=%.3f age=%d grounded=%d up=%.3f",Flight::name(c),t,s.inside,s.outside,s.support,s.local.y-cabin[c].floor,s.v.y,a.age,a.grounded,a.orient().y.y);test(s.inside&&!s.outside&&s.support,"You are back in the cabin");
  walk(0,0,0,0,0);s.local.x=0;s.v={};useDoor(0);go(90);test(a.swing==0&&!doorOpen(a),"The door shuts");test(pilot(0)&&a.pilot==1,"And the controls can be taken");
  // In the air
  a.p=streetOrigin+World::middle+V{0,600,0};a.grounded=0;a.gear=a.gearDown=0;a.throttle=.8f;a.v=forward(0)*speed(c)*.7f;go(3);enter(0);walk(0,0,0,0,0);s.local={0,cabin[c].floor,d.z};s.yaw=-1.5707963f;useDoor(0);go(90);
  test(doorOpen(a)&&!stepsDown(a),"It opens in the air as well");Camera v=from(-d.edge-9,d.sill+2.5f,d.z-7,{-d.edge,d.sill+.6f,d.z});sprintf(name,"exit%d-air",c);frame(v,name);
  t=0;while(s.inside&&t<200){walk(0,1,0,0,0);go(1);++t;}test(!s.inside&&user.mode==1&&user.eye.y>300,"You can jump out");
  user.mode=0;
 }
 // Keeping and bringing back: today's form with a door open, and the form from before there were doors.
 {
  static H f_;user.mode=0;clearWorld();visitStreet();consume();Flight::reset();book.retired[1].door=1;book.retired[1].swing=1;const int n=book.count;const V p1=book.retired[1].p;const float yaw=book.retired[2].yaw;const int model=book.retired[n-1].model;
  for(int old=0;old<4;old++){ // 1 before the doors, 2 before there was room for more than ten loose seats, 3 before the flights passing over
   auto put_=[&](const State& j){if(old==3)return put(f_,&j,sizeof j);constexpr int from=__builtin_offsetof(State,looseCount);const int end=old==2?sizeof(State):__builtin_offsetof(State,door);bool ok=put(f_,&j,holes32)&&put(f_,&j.walkers,__builtin_offsetof(State,fittings)-pastHoles);for(int i=0;i<10;i++)ok=ok&&put(f_,&j.fittings[i],__builtin_offsetof(Fitting,part));return ok&&put(f_,(const B*)&j+from,end-from);};const char* file="exit-check.tmp";H f=openf(file,true);f_=f;bool ok=valid(f);
   static ContactsThen zero;static B none[holdThen];
   if(!old)ok=ok&&writeState(f);
   else{
    ok=ok&&put(f,old==3?&fourJets:old==2?&beforeSeats:&beforeDoors,4)&&put_(plane)&&put_(second);for(int i=0;i<jetsThen;i++)ok=ok&&put_(Airline::live.jets[i]);
    ok=ok&&put(f,&Airline::live.route,jetsThen*sizeof(Airline::Plan))&&put(f,&Airline::live.ticks,4)&&put(f,&zero,sizeof zero)&&put(f,&book,__builtin_offsetof(FlightBook,retired));
    for(auto& j:book.retired)ok=ok&&put_(j);ok=ok&&put(f,&book.count,__builtin_offsetof(FlightBook,hold)-afterRetired)&&put(f,none,holdThen);
   }
   const U mark=0x5afe5afe;ok=ok&&put(f,&mark,4);closef(f);f=openf(file);U got=0;ok=ok&&readState(f,false)&&get(f,&got,4);closef(f);
   auto& k=savedBook;logline("EXIT saved form %d read=%d end=%d count=%d of %d door=%d",old,int(ok),int(got==mark),k.count,n,k.retired[1].door);
   test(ok&&got==mark&&k.count==n&&len(k.retired[1].p-p1)<.001f&&k.retired[2].yaw==yaw&&k.retired[n-1].model==model&&k.retired[1].door==(old==1?0:1),old==3?"A game saved before the flights passing over still loads":old==2?"A game saved before the seats came loose still loads":old?"A game saved before the doors still loads":"An open door is saved with the game");
  }
 }
 if(bad)fail("The way out of an aircraft is not right");logline("MAP EXIT PASS");
}
