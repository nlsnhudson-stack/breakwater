// Moving, powered aircraft and real cabin inputs. No user input, saves or
// frame-time measurements are touched by this isolated check.
void wingWalkChecks06(){
 if(!isTest)fail("wing walk checks require isolated mode");
 int passed=0,bad=0,old0=Toy::selected,old1=Toy::guestSelected,oldMode=Flight::startMode;
 float oldRadius=radius;radius=4;
 auto test=[&](bool ok,const char* label){
  logline("WINGWALK %s %s",ok?"PASS":"FAIL",label);
  if(ok)++passed;else ++bad;
 };
 auto step=[](int n){
  while(n-->0){tick();if(opt("--shots"))Render::GPU::impacts(events,eventCount,drawTime());eventCount=0;}
 };
 auto shot=[](const char* path){
  if(!opt("--shots"))return;
  render(getCamera(),true,0,0);targets();capture(path);SwapBuffers(dc);
 };
 auto start=[](int who,int model,int side,float z)->Flight::State&{
  if(split)toggleSplit();
  numEdits=0;replay=false;clearWorld();Menu::open(Menu::NONE);consume();
  memset(keys,0,sizeof keys);pad=prior=host06=hostPrior06={};
  toggleSplit();Flight::startMode=0;Flight::launch(1-who,model);
  auto& a=Flight::forSeat(1-who);Flight::Bind bind(a);
  a.p={0,480,1900};a.throttle=a.rpm=1;
  a.v=forward(a.yaw)*Flight::speed(model)*1.326f;
  auto& pilot=who?user:guest;pilot.eye=a.p;
  if(!Flight::enter(who))fail("wing walk board");
  auto& s=a.walkers[who];s.local.z=z;s.yaw=side*1.57079633f;s.pitch=0;
  (who?Toy::guestSelected:Toy::selected)=1;
  return a;
 };
 auto hit=[&](int who){
  if(who)pressed['N']=true;else hitClick=true;
  inputSample06(1.f/60);step(1);
 };
 auto move=[&](int who,float fwd,float side,int ticks,int still){
  ticks=int(ticks*3.95f/walkSpeed06+.5f); // the same distance at the speed people now walk everywhere
  Flight::walk(who,fwd,side,0,0);step(ticks);
  Flight::walk(who,0,0,0,0);step(still);
 };
 auto trace=[](const char* label,int who,const Flight::State& a){
  auto& s=a.walkers[who];
  logline("WINGWALK TRACK %s tick=%d model=%d passenger=%d pilot=%d speed=%.3f bank=%.4f pitch=%.4f local=%.4f,%.4f,%.4f contact=%d exterior=%d aboard=%d tears=%d",
   label,simTick,a.model,who+1,a.pilot,len(a.v),a.bank,a.pitch,s.local.x,s.local.y,s.local.z,s.support,s.outside,s.inside,a.tears);
 };
 auto active=[](const Flight::State& a,int who){
  return a.pilot==2-who&&a.engine&&!a.crashed&&!a.grounded&&a.walkers[who].inside&&
     Flight::aboard(0)==&a&&Flight::aboard(1)==&a;
 };
 for(int who=0;who<2;who++){
  int side=who?1:-1;
  auto& a=start(who,2,side,2.5f);Flight::Bind bind(a);
  auto& s=a.walkers[who];step(3);hit(who);
  move(who,1,0,72,25);trace("out",who,a);
  float skin=Flight::deck[2].sample(s.local,false);
  test(active(a,who)&&s.outside&&s.support&&a.tears==1&&s.local.x*side>4.4f&&ab(s.local.y-skin)<.01f&&len(a.v)>120,
       who?"P2 crosses a full Pulse opening to the powered starboard wing":"P1 crosses a full Pulse opening to the powered port wing");
  V prior=s.local,origin=a.p;float velocity=len(a.v);
  a.thrust=-.67f;a.bankStick=.14f;a.pitchStick=.12f;step(8);
  a.bankStick=a.pitchStick=0;step(39);a.thrust=0;step(65);
  float drift=len(V{s.local.x-prior.x,0,s.local.z-prior.z});
  logline("WINGWALK DRIFT side=%d speedDelta=%.5f journey=%.3f drift=%.7f",side,len(a.v)-velocity,len(a.p-origin),drift);
  test(active(a,who)&&s.support&&s.outside&&drift<.002f&&len(a.p-origin)>210&&ab(len(a.v)-velocity)>1,
       "no drift at rest through speed, trim and light steering changes");
  Flight::walk(who,0,0,side*2.14f,-.52f);
  auto view=Flight::view(who);V eye=a.p+a.orient().rotate(Flight::localEyes(s));
  test(len(view.eye-eye)<.001f&&len(view.dir-forward(a.yaw+s.yaw,s.pitch))<.001f&&ab(view.right.y)<.001f,
       "the walking camera follows the wing contact and stays upright");
  shot(who?"wing-walk-starboard.tga":"wing-walk-port.tga");
  Flight::walk(who,0,0,-side*2.14f,.52f);
  move(who,0,side,16,21);trace("along",who,a);
  test(active(a,who)&&s.support&&s.outside&&s.local.z>3.45f,"can walk lengthwise along the exterior");
  move(who,-1,0,53,10);trace("blocked",who,a);
  test(s.outside&&s.inside&&s.support&&ab(s.local.x)>=Flight::cabin[2].half,
       "an intact neighboring panel blocks re-entry");
  move(who,1,0,18,20);move(who,0,-side,16,21);
  move(who,-1,0,45,20);trace("return",who,a);
  test(active(a,who)&&s.support&&!s.outside&&ab(s.local.x)<.45f&&ab(s.local.y-Flight::cabin[2].floor)<.001f,
       "can walk back inside through the opening without snagging or taking control");
  if(who)shot("wing-walk-return.tga");
 }
 {
  auto& a=start(1,2,1,2.5f);Flight::Bind bind(a);auto& s=a.walkers[1];
  Toy::guestSelected=0;hit(1);move(1,1,0,46,12);
  test(s.inside&&!s.outside&&s.support&&a.tears==1&&ab(s.local.x)<=Flight::cabin[2].aisle+.001f,
       "a small Hammer chip cannot admit a person");
  // Two tall narrow slits have sufficient total width, but material at
  // their centre still blocks the path until the third cut joins them.
  auto strip=[&](float z,float half){Flight::wound({1.87f,.25f,z},{1.2f,1.5f,half});}; // cuts are round, so tall ones
  strip(2.2f,.25f);strip(2.8f,.25f);move(1,1,0,36,8);
  test(s.inside&&!s.outside&&s.support&&ab(s.local.x)<.37f,"a surviving middle strip blocks the gap");
  strip(2.5f,.3f);move(1,1,0,53,10);trace("joined",1,a);
  test(active(a,1)&&s.outside&&s.support&&s.local.x>3,"contiguous cuts form one passable opening");
  Flight::detach(3);step(1);
  bool unsupported=!s.support&&s.v.y<0;
  step(58);trace("lost",1,a);
  test(unsupported&&!s.inside&&!guest.grounded&&guest.mode==1&&a.pilot==1,
       "a separated wing cannot supply invisible support");
 }
 {
  auto& a=start(0,5,-1,1);Flight::Bind bind(a);auto& s=a.walkers[0];
  hit(0);move(0,1,0,38,14);trace("swift",0,a);
  test(active(a,0)&&s.support&&s.outside&&s.local.x<-2&&s.local.y>-.3f,
       "Swift passenger steps over the higher low-wing root");
 }
 {
  auto& a=start(1,0,1,-.2f);Flight::Bind bind(a);auto& s=a.walkers[1];
  auto& c=Flight::cabin[0];s.jump=1;bool under=true;
  for(int i=0;i<24;i++){step(1);under&=s.inside&&!s.outside&&s.local.y+c.eyes<=c.floor+c.ceiling;}
  test(under&&s.support,"an intact roof blocks a jump from the cabin");
  hit(1);Flight::walk(1,1,0,0,0);step(10);s.jump=1;move(1,1,0,20,105);trace("high",1,a);
  float wing=Flight::deck[0].sample(s.local,false);
  logline("WINGWALK HIGH surface=%.4f aboveFloor=%.4f",wing,wing-c.floor);
  test(active(a,1)&&s.support&&s.outside&&s.local.x>1.5f&&wing-c.floor>1.4f&&ab(wing-s.local.y)<.001f,
       "a jump reaches the raised Kestrel wing");
 }
 {
  auto& a=start(1,2,1,2.5f);Flight::Bind bind(a);auto& s=a.walkers[1];
  auto& c=Flight::cabin[2];
  // Holes are round, so stand where this one has not reached the roof.
  hit(1);move(1,1,0,7,24);
  float roof=Flight::deck[2].sample(s.local,true),peak=s.local.y+c.eyes;
  bool intact=a.tears==1&&Flight::emptySkin({s.local.x,c.floor+c.ceiling,s.local.z})&&
      Flight::roofHere({s.local.x,roof,s.local.z})&&s.local.x>.4f;
  logline("WINGWALK LINER start x=%.3f y=%.3f ceilingCut=%d roofWhole=%d support=%d",s.local.x,s.local.y,Flight::emptySkin({s.local.x,c.floor+c.ceiling,s.local.z}),Flight::roofHere({s.local.x,roof,s.local.z}),s.support);
  s.jump=1;
  for(int i=0;i<36;i++){step(1);peak=mx(peak,s.local.y+c.eyes);intact&=s.inside&&!s.outside;}
  logline("WINGWALK LINER x=%.4f ceiling=%.4f roof=%.4f peakEye=%.4f",s.local.x,c.floor+c.ceiling,roof,peak);
  test(intact&&peak<roof&&s.support,"an open side panel cannot admit a jump through the intact curved roof");
 }
 for(int axis=0;axis<2;axis++){
  auto& a=start(1,2,1,2.5f);Flight::Bind bind(a);auto& s=a.walkers[1];
  hit(1);move(1,1,0,53,7);
  if(!axis){
   s.jump=1;s.yaw=-1.57079633f;move(1,1,0,44,60);trace("roof",1,a);
   test(active(a,1)&&s.support&&s.outside&&s.local.y>1.2f,"jump from the wing to the actual roof mesh");
   s.pitch=-.48f;shot("wing-walk-roof.tga");
  }
  V old=s.local;float& angle=axis?a.pitch:a.bank;
  angle=1.02f;
  // Sample on the same held incline long enough to distinguish sliding
  // from an immediate launch, then exceed the exterior release threshold.
  for(int j=0;j<10;j++){angle=1.02f;step(1);}
  float slip=axis?s.local.z-old.z:s.local.x-old.x;
  bool slid=s.inside&&s.outside&&slip>.035f;
  angle=1.43f;step(1);trace("fall",1,a);
  V expected=a.v+a.orient().rotate(s.v)+cross(a.omega,a.orient().rotate(s.local));
  logline("WINGWALK RELEASE axis=%d slip=%.5f speed=%.4f error=%.6f",axis,slip,len(s.exitVelocity),len(expected-s.exitVelocity));
  test(slid&&!s.inside&&a.pilot==1&&guest.mode==1&&!guest.grounded&&
       len(s.exitVelocity-expected)<.001f&&len(s.exitVelocity)>80&&len(s.exit-guest.eye)<.001f&&ab(guest.vy-s.exitVelocity.y)<.001f,
       axis?"pitch causes downhill slip then a fall with inherited motion":"bank causes downhill slip then a fall with inherited motion");
 }
 if(split)toggleSplit();numEdits=0;replay=false;clearWorld();consume();
 Flight::startMode=oldMode;Toy::selected=old0;Toy::guestSelected=old1;radius=oldRadius;
 logline("WINGWALK checks=%d failed=%d",passed,bad);
 if(bad)fail("wing walk checks");
}
