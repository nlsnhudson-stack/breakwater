// Use the real fixed-step estate collision. Input enters after hardware polling.
void cameraCheck06(){
 if(!isTest)fail("isolated camera test required");
 int passed=0,bad=0;
 auto test=[&](bool ok,const char* label){if(ok)passed++;else bad++;logline("CAMERA %s %s",ok?"PASS":"FAIL",label);};
 auto& a=Flight::plane;
 auto start=[](int who){
  if(split)toggleSplit();
  numEdits=0;replay=false;clearWorld();Menu::open(Menu::NONE);consume();
  Flight::estateTest(2);
  if(who){
   // Transfer the same approach to P2. P1 has a different aircraft, so
   // sharing an input or always updating the first airframe is detectable.
   toggleSplit();Flight::releaseSeat(0);Flight::pilot(1);
   Flight::startMode=2;Flight::launch(0,1);
  }
 };
 auto sample=[](int x=0,int y=0,int dx=0,int dy=0,int buttons=0){
  pad=prior={};pad.rx=x;pad.ry=y;pad.buttons=buttons;dragX=dx;dragY=dy;
  inputSample06(1.f/60);pad=prior={};
 };
 auto step=[](){tick();Render::GPU::impacts(events,eventCount,drawTime());eventCount=0;};
 auto snap=[&](const char* name){
  auto c=split?guestView():getCamera();
  logline("CAMERA FRAME %s tick=%d pilot=%d hits=%d speed=%.3f yaw=%.5f pitch=%.5f look=%.5f,%.5f eye=%.3f,%.3f,%.3f dir=%.5f,%.5f,%.5f",
   name,simTick,a.pilot,a.impacts,len(a.v),a.yaw,a.pitch,a.viewYaw,a.viewPitch,c.eye.x,c.eye.y,c.eye.z,c.dir.x,c.dir.y,c.dir.z);
  if(!opt("--shots"))return;
  render(getCamera(),true,0,0);targets();capture(name);SwapBuffers(dc);
 };
 // Obstructions can shorten the arm. Check its requested world direction
 // independently of that distance, as well as the actual rendered viewpoint.
 auto orbit=[&](){return forward(a.yaw+a.viewYaw,a.pitch*.68f-.24f+a.viewPitch);};
 for(int who=0;who<2;who++){
  start(who);
  auto camera=[&](){return who?guestView():getCamera();};
  logline("CAMERA CASE pilot=%d split=%d",who+1,int(split));
  sample(0,0,0,0,32768);
  V aisle=camera().dir;
  for(int i=0;i<6;i++){sample(28000,-24000);step();}
  auto& walker=a.walkers[who];
  test(walker.inside&&ab(walker.pitch)>.04f&&len(camera().dir-aisle)>.09f&&
       len(camera().eye-a.p-a.orient().rotate(Flight::localEyes(walker)))<.005f,
       "right stick looks around from the moving cabin floor");
  sample(0,0,0,0,32768);
  V ahead=camera().eye-a.p;
  for(int i=0;i<7;i++){sample(27000,-17000);step();}
  test(a.pilot==who+1&&!a.crashed&&!a.cockpit&&ab(a.viewYaw)>.09f&&ab(a.viewPitch)>.025f&&
       len(camera().eye-a.p-ahead)>.5f&&!a.bankStick&&!a.pitchStick&&!a.rudder,
       "right stick orbits before contact without steering the aircraft");
  if(!who){
   V before=orbit();sample(0,0,45,-12);
   test(len(orbit()-before)>.08f,"mouse drag orbits before contact");
  }
  V approach=orbit();
  while(!a.crashed&&simTick<90){sample();step();}
  int hit=simTick;
  test(a.crashed&&a.pilot==who+1&&!a.cockpit&&a.impacts>0&&numEdits>0&&hit>20&&hit<90&&len(orbit()-approach)<.01f,
       "building impact preserves the chosen exterior orbit and pilot");
  if(!who)snap("camera-hit.tga");
  V initial=orbit(),arm=camera().eye-a.p;
  for(int i=0;i<24;i++){sample(31600,-17300);step();}
  test(len(orbit()-initial)>.38f&&len(camera().eye-a.p-arm)>1&&a.pilot==who+1&&a.crashed,
       "sustained right-stick orbit still changes the live camera during breakup");
  snap(who?"camera-split.tga":"camera-orbit.tga");
  V held=orbit(),hull=forward(a.yaw,a.pitch);
  float drift=0,turn=0;int quiet=0;
  while(simTick<(who?210:960)&&quiet<20){
   sample();step();
   drift=mx(drift,len(orbit()-held));turn=mx(turn,len(forward(a.yaw,a.pitch)-hull));
   quiet=a.grounded&&len(a.v)<.2f&&len(a.omega)<.05f?quiet+1:0;
  }
  logline("CAMERA TRACK pilot=%d firstHit=%d tick=%d peakHullDelta=%.7f peakOrbitDelta=%.7f quietTicks=%d speed=%.5f spin=%.5f",
   who+1,hit,simTick,turn,drift,quiet,len(a.v),len(a.omega));
  test(turn>.01f&&drift<.001f&&a.pilot==who+1,"released exterior look holds its world direction as the wreck rotates");
  if(who){
   auto& other=Flight::second;
   test(split&&other.pilot==1&&!other.cockpit&&ab(other.viewYaw)+ab(other.viewPitch)<.001f,
        "P2 camera inputs never rotate the other pilot's view");
   sample(0,0,80,-24);
   test(ab(other.viewYaw)>.12f&&len(orbit()-held)<.001f,"P1 mouse can orbit independently of P2 after collision");
  }else{
   test(quiet>=20,"estate wreck has settled for twenty consecutive ticks");
   V eye=camera().eye;sample(0,0,-218,53);
   test(len(orbit()-held)>.4f&&len(camera().eye-eye)>.5f&&a.crashed&&a.pilot==1,
        "mouse still controls the exterior camera at rest");
   snap("camera-settled.tga");
  }
 }
 // A cockpit should follow the damaged fuselage. Holding the exterior
 // heading in this mode would detach the player's gaze from the windows.
 start(0);sample(0,0,0,0,16384);
 for(int i=0;i<7;i++){sample(-26500,16500);step();}
 V head=a.orient().inverse(getCamera().dir),body=forward(a.yaw,a.pitch);
 float error=0,rotation=0;
 while(simTick<145){
  sample();step();
  auto c=getCamera();
  error=mx(error,len(a.orient().inverse(c.dir)-head));
  rotation=mx(rotation,len(forward(a.yaw,a.pitch)-body));
  if(simTick==78)snap("camera-cockpit.tga");
 }
 logline("CAMERA COCKPIT peakHullDelta=%.7f peakLocalLookDelta=%.7f",rotation,error);
 test(a.cockpit&&a.crashed&&a.pilot==1&&a.impacts&&rotation>.01f&&error<.001f&&
      len(getCamera().eye-a.p-a.orient().rotate(Flight::fleet[a.model].spec.eye))<.005f,
      "cockpit keeps its local head direction and seat through a real building impact");
 V before=getCamera().dir;
 for(int i=0;i<8;i++)sample(26500,-24000);
 V stick=getCamera().dir;sample(0,0,-85,45);
 test(a.cockpit&&len(stick-before)>.1f&&len(getCamera().dir-stick)>.12f,
      "right stick and mouse both turn the damaged cockpit view");
 clearWorld();Menu::start=5;Menu::act(Menu::GO);
 V carEye=getCamera().eye;float carYaw=user.yaw;
 for(int i=0;i<14;i++)sample(30500,-18000);
 V after=getCamera().eye;sample();
 test(user.mode==2&&user.yaw==carYaw&&len(after-carEye)>.5f&&len(after-getCamera().eye)<.01f,"driving camera can orbit without steering or springing back");
 logline("CAMERA checks=%d failed=%d",passed,bad);
 if(bad)fail("camera checks");
}
