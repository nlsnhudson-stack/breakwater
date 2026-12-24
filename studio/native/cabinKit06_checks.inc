// Isolated integration checks. Route actions through the ordinary display
// input sampler; only fixed ticks can change a flight or open the shell.
void cabinKitChecks06(){
 if(!isTest)fail("cabin kit checks require isolated mode");
 int old0=Toy::selected,old1=Toy::guestSelected,mode=Flight::startMode;
 float oldRadius=radius;radius=4;
 int pass=0,bad=0;
 auto test=[&](bool ok,const char* what){
  logline("CABINKIT %s %s",ok?"PASS":"FAIL",what);
  if(ok)++pass;else ++bad;
 };
 auto step=[](int n){
  while(n-->0){
   tick();if(opt("--shots"))Render::GPU::impacts(events,eventCount,drawTime());
   eventCount=0;
  }
 };
 auto snap=[](const char* path){
  if(!opt("--shots"))return;
  render(getCamera(),true,0,0);targets();capture(path);SwapBuffers(dc);
 };
 auto start=[](int who,float z)->Flight::State&{
  if(split)toggleSplit();
  numEdits=0;replay=false;clearWorld();Menu::open(Menu::NONE);consume();
  memset(keys,0,sizeof keys);pad=prior=host06=hostPrior06={};
  toggleSplit();Flight::startMode=0;Flight::launch(1-who,2);
  auto& a=Flight::forSeat(1-who);Flight::Bind bind(a);
  a.p={0,340,1720};(who?user:guest).eye=a.p;
  if(!Flight::enter(who))fail("cabin kit board");
  auto& s=a.walkers[who];s.local.z=z;s.yaw=1.57079633f;s.pitch=0;
  Toy::selected=Toy::guestSelected=12;
  return a;
 };
 auto use=[](int who,int kit,bool trigger=false){
  (who?Toy::guestSelected:Toy::selected)=kit;
  if(trigger)(who?pad:host06).rt=202;
  else if(who)pressed['N']=1;
  else hitClick=true;
  inputSample06(1.f/60);
  pad=prior=host06=hostPrior06={};
 };
 auto pending=[](const Flight::State& a,int kind){
  int n=0;Flight::CabinKit06::Mark m;
  for(int i=a.tears;i<Flight::skinSlots07;i++)if(Flight::CabinKit06::read(a.hole[i],m)&&m.kind==kind)++n;
  return n;
 };
 constexpr int waits[]={0,0,30,135,23,68,45,0,0,4,22,61,0};
 for(int k=0;k<13;k++){
  int who=k&1;
  auto& a=start(who,-5);auto& w=a.walkers[who];V p=a.p;
  step(2);use(who,k);
  bool queued=w.cut&&!a.tears;
  step(1);
  int reserved=pending(a,k),armed=simTick;
  bool timed=!waits[k]||!a.tears;
  if(k==7||k==8){
   step(17);timed&=!a.tears;
   (who?pad:host06).buttons=8;inputSample06(1.f/60);pad=host06=prior=hostPrior06={};
   step(4);timed&=!a.tears;step(1);
  }else if(waits[k]){
   if(k!=5&&k!=11){step(waits[k]-1);timed&=!a.tears;step(1);}
   else step(waits[k]);
  }
  bool actual=k==12?!a.tears&&!a.impacts&&a.model==2:
    a.tears>0&&a.impacts>0&&a.spar[0].health<1&&len(a.v)<106.98f;
  if(k==0)actual&=a.hole[0].h.z<.3f&&!a.looseCount;
  if(k==1)actual&=a.hole[0].h.z>1&&a.looseCount>0;
  if(k==5||k==9||k==11)actual&=a.tears>=4;
  if(k==9){
   logline("CABINKIT BATCH armed=%d released=%d reserved=%d tears=%d pending=%d",armed,simTick,reserved,a.tears,pending(a,9));
   test(reserved==6&&timed&&simTick==armed+4&&a.tears==reserved&&!pending(a,9),
        "all Scatter marks on the Atlas side release on the same fourth tick");
  }
  for(int i=0;i<a.tears;i++){
   auto& h=a.hole[i];
   actual&=h.p.x>h.h.x&&h.h.y>0&&h.h.z>0&&ab(h.p.z+5)<2;
  }
  logline("CABINKIT TOOL id=%d passenger=%d pilot=%d step=%d tears=%d seats=%d motion=%.4f velocity=%.4f health=%.4f queued=%d timed=%d",
   k,who+1,a.pilot,simTick,a.tears,a.looseCount,len(a.p-p),len(a.v),a.spar[0].health,queued,timed);
  logline("CABINKIT HOLE inside=%d crashed=%d edits=%u at %.2f %.2f %.2f half %.2f %.2f %.2f",w.inside,a.crashed,U(numEdits),a.hole[0].p.x,a.hole[0].p.y,a.hole[0].p.z,a.hole[0].h.x,a.hole[0].h.y,a.hole[0].h.z);
  test(queued&&timed&&actual&&a.pilot==2-who&&w.inside&&!a.crashed&&len(a.p-p)>3&&
       !Flight::opposite(a).exists&&!numEdits,Toy::names[k]);
 }
 {
  auto& a=start(1,-5);step(1);
  use(1,9);step(1);
  a.walkers[1].yaw=-1.57079633f;
  use(1,7);step(1);step(3);
  bool full=a.tears==6&&!pending(a,9)&&pending(a,7)==1&&Flight::cabinKitRemote06(a);
  step(5);
  test(full&&a.tears==7&&!pending(a,7)&&a.hole[6].p.x<0,
       "simultaneous cuts relocate a waiting star without releasing or losing it");
 }
 {
  auto& a=start(1,2.4f);Flight::Bind bind(a);step(3);
  auto& s=a.walkers[1];int first=-1;float near=100;
  // Pick the actual right-hand aisle seat in this row by its imported
  // dimensions. Two further seats lie between this mount and the wall.
  for(U i=0;i<Flight::chairs[a.model].n;i++){
   V p=Flight::centreOfSeat[a.model][i];
   if(p.x<=0||ab(p.z-s.local.z)>.35f||p.x>=near)continue;
   near=p.x;first=int(i);
  }
  if(first<0)fail("cabin kit seat reference");
  V target=Flight::centreOfSeat[a.model][first];s.local.z=target.z;
  V eye=Flight::localEyes(s),d=norm(target-eye);
  s.pitch=atan2f(d.y,d.x);V before=a.v;
  use(1,0);
  V projected={};bool marked=Flight::cabinKitTarget06(a,1,projected);
  V local=a.orient().inverse(projected-a.p);
  test(marked&&len(local-eye)<len(target-eye)&&len(cross(local-eye,d))<.001f&&
       Phys::together(local-target,Flight::extentOfSeat[a.model][first]+V{.001f,.001f,.001f}),
       "reticle points at the near face of the selected chair");
  step(1);
  auto& b=a.fittings[0].body;
  bool released=a.looseCount==1&&a.fittings[0].item==U(first)&&len(b.pivot-target)<.001f&&
    !Flight::CabinKit06::mounted(a,first)&&!a.tears&&a.impacts==1&&a.spar[0].health==1;
  float delta=len(a.v-before);
  step(12);
  float travel=len(b.p-a.p-a.orient().rotate(target));
  logline("CABINKIT SEAT expected=%d actual=%u local=%.3f,%.3f,%.3f relative=%.3f reaction=%.6f holes=%d",
   first,a.fittings[0].item,target.x,target.y,target.z,travel,delta,a.tears);
  test(released&&travel>.25f&&delta>.001f&&Flight::wreckOverlap(b.p,{.025f,.025f,.025f})&&
       s.inside&&s.support&&a.pilot==1&&!a.crashed&&Flight::validateAir(a),
       "Hammer frees only the targeted aisle chair and leaves the wall and floor intact");
 }
 for(int who=0;who<2;who++){
  auto& a=start(who,2.5f);Flight::Bind bind(a);
  auto& s=a.walkers[who];auto& c=Flight::cabin[a.model];
  step(3);V eye=Flight::localEyes(s),before=a.v;
  (who?Toy::guestSelected:Toy::selected)=1;
  if(who)snap("cabin-kit-before.tga");
  int turn=who?'D':'L';keys[turn]=true;
  use(who,1,true);
  V projected={};
  test(Flight::cabinKitTarget06(a,who,projected)&&
       len(a.orient().inverse(projected-a.p)-V{c.half,eye.y,eye.z})<.001f,
       "reticle uses the passenger's own aircraft and intact side panel");
  step(1);
  if(opt("--shots")){
   auto saved=Flight::view(1-who);
   snap(who?"pilot-live-first.tga":"pilot-two-live.tga");
   auto after=Flight::view(1-who);
   test(Flight::Feed06::shown[1-who]&&Flight::Feed06::lastTick[1-who]==simTick&&!Flight::Feed06::shown[who]&&
     len(saved.dir-after.dir)<.0001f&&len(saved.eye-after.eye)<.0001f,"pilot alone sees the opening on the same tick without overriding look");
  }
  bool loaded=a.spar[3].strikes>0&&a.spar[3].health<1&&a.spar[2].health==1;
  bool local=Flight::emptySkin({c.half,eye.y,eye.z})&&!Flight::emptySkin({-c.half,eye.y,eye.z})&&
             !Flight::emptySkin(s.local)&&a.looseCount&&a.fittings[0].body.pivot.x>0;
  logline("CABINKIT INFLIGHT passenger=%d slot=%d bankInput=%.3f pilot=%d dv=%.4f wing=%.5f opposite=%.5f seats=%d yawRate=%.6f",
   who+1,int(&a==&Flight::second),a.bankStick,a.pilot,len(a.v-before),a.spar[3].health,a.spar[2].health,a.looseCount,a.yawRate);
  test(local&&loaded&&a.pilot==2-who&&a.bankStick>.95f&&s.inside&&len(a.v-before)>.2f&&
       Flight::aboard(0)==&a&&Flight::aboard(1)==&a&&a.tears==1,
       who?"P2 trigger opens the starboard wall while P1 banks":"P1 trigger opens the starboard wall while P2 banks");
  keys[turn]=false;inputSample06(1.f/60);step(10);
  if(who){snap("cabin-kit-open.tga");a.cockpit=1;snap("pilot-live-cockpit.tga");a.cockpit=0;}
  auto& b=a.fittings[0].body;
  test(a.pilot==2-who&&ab(a.bank)>.0002f&&len(b.p-a.p-a.orient().rotate(b.pivot))>.2f&&
       Flight::wreckOverlap(b.p,{.035f,.035f,.035f}),"freed chair keeps moving and remains a solid body");
  // Aim through the existing gap. A real surviving wing sample must
  // receive the second hit, without cutting the same wall a second time.
  auto& model=Flight::fleet[a.model];V aim={};float delta=1.e6f;
  for(int i=0;i<model.n;i++){
   auto& probe=model.samples[i];if(probe.part!=3)continue;
   float d=len(probe.p-V{11,0,4.3f});if(d<delta){delta=d;aim=Flight::probeLocal(a,probe);}
  }
  V dir=norm(aim-Flight::localEyes(s));
  s.yaw=atan2f(dir.x,-dir.z);s.pitch=atan2f(dir.y,__builtin_sqrtf(dir.x*dir.x+dir.z*dir.z));
  int strikes=a.spar[3].strikes;float health=a.spar[3].health;
  if(who){
   // Use a separate state image so the follow-up also runs with normal
   // free capacity. Fill every reservation over an exposed assembly.
   Flight::State busy=a;Flight::Bind full(busy);
   auto& w=busy.walkers[who];Toy::guestSelected=7;
   V exposed={};bool targeted=Flight::cabinKitTarget06(busy,who,exposed)&&
     busy.orient().inverse(exposed-busy.p).x>c.half;
   bool accepted=true;
   for(int i=busy.tears;i<Flight::skinSlots07;i++)accepted&=Flight::cutFromSeat(w);
   auto beforeFull=busy;
   bool star=Flight::cutFromSeat(w);
   Toy::guestSelected=2;
   bool comet=Flight::cutFromSeat(w);
   test(targeted&&accepted&&Flight::CabinKit06::room(busy)<0&&!star&&!comet&&
        !__builtin_memcmp(&beforeFull,&busy,sizeof busy)&&busy.spar[3].strikes==strikes,
        "full reservation pool rejects delayed wing actions without an instant hit");
  }
  use(who,2);step(31);
  logline("CABINKIT EXPOSED passenger=%d prior=%d strikes=%d health=%.5f scar=%.3f delay=%d tears=%d",
          who+1,strikes,a.spar[3].strikes,a.spar[3].health,a.wings[1].scar.x,a.spar[3].due,a.tears);
  test(a.tears==1&&a.spar[3].strikes>strikes&&a.spar[3].health<health&&a.wings[1].scar.x>c.half&&
       a.spar[2].health==1&&!a.crashed&&a.pilot==2-who,"an exposed wing takes the follow-up hit through the opening");
  step(12);
  if(who)snap("cabin-kit-wing.tga");
 }
 {
  auto& a=start(1,-5);step(3);
  use(1,7);step(4);snap("cabin-kit-star.tga");
  bool reserved=a.tears==0&&a.impacts==0;V then=a.p;
  save();int saved=simTick;replayStart(true,true);bool loading=replay;step(saved);replayCommands();
  test(loading&&reserved&&!replay&&a.pilot==1&&a.walkers[1].inside&&!a.tears&&len(then-a.p)<.001f&&
       Flight::cabinKitRemote06(a),"pending star survives save and load without becoming a hole");
  step(4);bool wait=!a.tears;step(1);
  test(wait&&a.tears==1&&ab(a.hole[0].p.z+5)<.01f&&a.pilot==1&&len(then-a.p)>7,
       "star release follows the moving airframe at its original location");
  V after=a.p;int finalTick=simTick;
  replayStart(false,false);bool began=replay;step(finalTick-1);
  bool earlier=replay&&!a.tears&&a.pilot==1;step(1);replayCommands();
  test(began&&earlier&&!replay&&a.tears==1&&a.pilot==1&&a.walkers[1].inside&&len(after-a.p)<.001f,
       "flight tape restores the opening at the release tick without applying a second impulse");
 }
 {
  auto& a=start(1,-5);Flight::Bind bind(a);
  auto& s=a.walkers[1];Toy::guestSelected=7;
  for(int i=0;i<Flight::skinSlots07;i++){s.local.z=-12+1.32f*(i%16);s.yaw=i<16?1.57079633f:-1.57079633f;Flight::cutFromSeat(s);}
  bool full=!Flight::cutFromSeat(s)&&a.tears==0;
  Flight::wound({-.8f,1.1f,-13.6f},{.18f,.2f,.18f});
  bool willRelease=Flight::cabinKitRemote06(a);
  step(8*Flight::skinSlots07+5);
  bool valid=a.tears==Flight::skinSlots07&&a.hole[0].p.x==-.8f;
  for(int j=0;j<a.tears;j++)valid&=a.hole[j].h.x>0;
  test(full&&willRelease&&valid&&Flight::validateAir(a)&&a.pilot==1,
       "a real collision wins a full reservation pool and all surviving openings stay valid");
 }
 Toy::selected=old0;Toy::guestSelected=old1;Flight::startMode=mode;radius=oldRadius;
 if(split)toggleSplit();numEdits=0;replay=false;clearWorld();consume();
 logline("CABINKIT checks=%d failed=%d",pass,bad);
 if(bad)fail("cabin kit checks");
}
