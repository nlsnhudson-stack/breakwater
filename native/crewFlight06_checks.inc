void severityChecks06(){
 if(!isTest)fail("isolated aircraft response tests");
 int pass=0,bad=0;
 auto test=[&](bool ok,const char* text){if(ok)pass++;else bad++;logline("FLOW %s %s",ok?"PASS":"FAIL",text);};
 if(split)toggleSplit();
 Menu::open(Menu::NONE);consume();clearWorld();replay=false;numEdits=0;
 Flight::startMode=2;Flight::launch(0,2);joinSplit06();
 auto& a=Flight::plane;Flight::Bind bind(a);a.p={0,405,1730};
 auto& s=a.walkers[1];s.yaw=1.57079633f;s.pitch=0;
 s.local={0,Flight::cabin[2].floor,-5};s.lastVelocity=a.v;
 auto step=[](int frames){while(frames--){tick();Render::GPU::impacts(events,eventCount,drawTime());eventCount=0;}};
 auto snap=[](const char* path){
  Flight::windCount06=0;
  if(!opt("--shots"))return;
  render(getCamera(),true,0,0);targets();capture(path);SwapBuffers(dc);
 };
 step(3);Toy::guestSelected=1;
 snap("flow-closed.tga");test(!Flight::windCount06&&!windMix06(),"sealed shell produces no wind or smoke");
 auto original=a;
 float previousPitch=0,previousRoll=0,previousYaw=0,previousSpeed=0,previousWind=0;
 for(int n=0;n<4;n++){
  a=original;
  for(int i=0;i<n;i++){
   s.local.z=-5-2.6f*i;
   if(!Flight::cutFromSeat(s))fail("flow input");
  }
  float load=Flight::breachLoad06(a);
  float rush=windMix06();
  auto sample=a;sample.pitchStick=.65f;sample.bankStick=.65f;sample.rudder=.65f;
  // Compare at the same speed and neutral rates. Measure actual handling
  // by subtracting the same broken shell's hands-off angular velocities.
  sample.v=original.v;sample.rollRate=sample.pitchRate=sample.yawRate=0;
  auto reference=sample;reference.pitchStick=reference.bankStick=reference.rudder=0;
  auto& spec=Flight::fleet[a.model].spec;
  Flight::airborne(sample,spec,1.f/60);Flight::airborne(reference,spec,1.f/60);
  float pitch=ab(sample.pitchRate-reference.pitchRate);
  float roll=ab(sample.rollRate-reference.rollRate);
  float yaw=ab(sample.yawRate-reference.yawRate);
  auto position=a.p;step(36);float pace=len(a.v);
  logline("FLOW MEASURE openings=%d load=%.4f pitch=%.6f roll=%.6f yaw=%.6f speed=%.4f wind=%.4f",a.tears,load,pitch,roll,yaw,pace,rush);
  test(n==a.tears&&len(a.p-position)>40&&a.pilot==1&&s.inside&&!a.crashed&&pitch>.002f&&roll>.002f&&yaw>.002f&&
    (!n||(previousPitch>pitch&&previousRoll>roll&&previousYaw>yaw&&previousSpeed>pace&&previousWind<rush)),
    "same pitch, bank and yaw commands give progressively reduced response, with continuous flight");
  previousPitch=pitch;previousRoll=roll;previousYaw=yaw;previousSpeed=pace;previousWind=rush;
 }
 a=original;s.local.z=2.5f;s.cut=1;step(1);snap("flow-first.tga");
 int fresh=Flight::windCount06;
 auto eye=getCamera();auto first=a.p;auto target=Flight::Feed06::focus[0];
 step(104);snap("flow-steady.tga");
 if(opt("--shots")){
  logline("FLOW SAMPLES new=%d settled=%d",fresh,Flight::windCount06);
  test(fresh>Flight::windCount06&&Flight::windCount06>0,"short dust plume dissipates while wind continues");
  test(len(Flight::Feed06::focus[0]-target)>140&&len(a.p-first)>140&&len(getCamera().dir-eye.dir)<.1f,
       "live view moves with the breach without steering the pilot camera");
 }
 V v=a.v;a.v={};snap("flow-stop.tga");
 test(!Flight::windCount06&&!windMix06(),"no wind effects or rumble while stationary");
 a.v=v;step(141);
 test(!Flight::Feed06::current(0)&&a.tears&&a.pilot==1,"temporary pilot view closes while the damage remains");
 logline("FLOW checks=%d failed=%d",pass,bad);if(bad)fail("flow checks");
}

void crewFilm06(){
 constexpr int frames=540;
 if(!isTest||W!=1920||Ht!=1080||!Audio::beginReel(frames))fail("crew movie setup");
 H out=openf("crewfilm.bgr",true);if(!valid(out))fail("movie file");
 auto pixels=make<B>(W*Ht*3);
 if(split)toggleSplit();Menu::open(Menu::NONE);consume();clearWorld();numEdits=0;
 Menu::start=4;Menu::act(Menu::GO);joinSplit06();
 guest.eye=user.eye+V{0,0,-2.32f};user.pitch=guest.pitch=-.19f;user.yaw=0;guest.yaw=3.14159265f;
 Toy::guestSelected=5;Toy::selected=7;
 bool outOnWing=false,sawFeed=false;float maxWind=0;
 Pad before={};auto& a=Flight::plane;
 for(int k=0;k<frames;k++){
  Pad action={};Pad host={};
  if(k==73){action.buttons=host.buttons=16384;}
  if(k==120){
   toggleSplit();clearWorld();numEdits=0;Menu::start=2;Menu::choice=2;Menu::act(Menu::GO);joinSplit06();
   a.p={0,312,1710};user.eye=a.p;a.walkers[1].local.z=2.5f;
   Toy::selected=Toy::guestSelected=1;
  }
  if(k>=141&&k<177)action.rx=32320;
  if(k==202)action.rt=255;
  if(k>=257&&k<348)action.ly=31900;
  if(k>=349&&k<395)action.rx=32200;
  if(k==403)action.buttons=16384;
  if(k>=422&&k<452)host.lx=16400;
  if(k>=475&&k<505)host.lx=-17200;
  pad=action;prior=before;before=action;host06=host;hostPrior06={};
  inputSample06(1.f/60);tick();feedbackUntil=0;
  auto cam=getCamera();pointCamera(cam,false);
  maxWind=mx(maxWind,windMix06());
  Audio::reelTick(cam,events,eventCount);Render::GPU::impacts(events,eventCount,drawTime());eventCount=0;
  if(k>=120&&a.walkers[1].outside&&a.walkers[1].support)outOnWing=true;
  if(!(k&1)){
   render(cam,false,0,0);
   if(k>=120&&Flight::Feed06::shown[0])sawFeed=true;
   if(!(k%60))logline("CREW TAKE t=%d opening=%d wing=%d at=%.2f,%.2f,%.2f airborne=%d",k/60,a.tears,a.walkers[1].outside,a.walkers[1].local.x,a.walkers[1].local.y,a.walkers[1].local.z,a.pilot);
   glReadPixels(0,0,W,Ht,0x80e0,0x1401,pixels);
   if(glGetError()||!put(out,pixels,W*Ht*3))fail("crew movie readback");
   SwapBuffers(dc);
  }
 }
 closef(out);dealloc(pixels);
 if(!Audio::endReel()||!sawFeed||!outOnWing||maxWind<.1f||!a.tears||a.pilot!=1)fail("crew movie events");
 logline("CREW MOVIE frames=270 fps=30 onboard=1 wing=%d pilotFeed=%d wind=%.4f",outOnWing,sawFeed,maxWind);
}
