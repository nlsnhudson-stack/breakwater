// Real input samples with control changes between fixed ticks.
void cabin07Checks(){
 if(!isTest)fail("isolated cabin checks");
 int good=0,bad=0;
 auto test=[&](bool ok,const char* name){logline("CABIN07 %s %s",ok?"PASS":"FAIL",name);if(ok)++good;else ++bad;};
 auto step=[](int n=1){while(n--){tick();eventCount=0;}};
 auto start=[](int pilot,int model)->Flight::State&{
  if(split)toggleSplit();replay=false;numEdits=0;clearWorld();consume();Menu::open(Menu::NONE);
  pad=prior=host06=hostPrior06={};memset(keys,0,sizeof keys);toggleSplit();
  Flight::startMode=2;Flight::launch(pilot,model);auto& a=Flight::forSeat(pilot);Flight::Bind bind(a);
  a.p={0,350,1550};if(!Flight::enter(1-pilot,true))fail("boarding");
  Toy::selected=Toy::guestSelected=1;
  return a;
 };
 auto snap=[](const char* path){if(opt("--shots")){render(getCamera(),true,0,0);targets();capture(path);SwapBuffers(dc);}};
 auto input=[](int who,int rt,int buttons=0){
  static Pad last[2];Pad next={};next.rt=rt;next.buttons=buttons;
  pad=prior=host06=hostPrior06={};
  (who?pad:host06)=next;(who?prior:hostPrior06)=last[who];last[who]=next;
  inputSample06(1.f/144);
 };
 for(int who=0;who<2;who++){
  auto& a=start(1-who,7);auto& s=a.walkers[who];input(who,0);step();
  s.yaw=1.57079633f;s.pitch=0;
  for(int n=0;n<14;n++){
   s.local.z=-25+2.f*n;
   input(who,214);input(who,0);step();
  }
  logline("CABIN07 player=%d impacts=%d holes=%d pilot=%d",who+1,a.impacts,a.tears,a.pilot);
  test(a.impacts>=14&&a.tears>=14&&s.inside&&a.pilot==2-who,"fresh controls keep damaging intact panels after ten hits");
  if(who)snap("long-cabin.tga");
  int t=simTick,holes=a.tears;save();replayStart(true,true);bool began=replay;step(t);replayCommands();
  test(began&&!replay&&holes>=14&&a.tears==holes&&a.walkers[who].inside&&a.pilot==2-who,"late openings and seats survive save and load");
 }
 {
  auto& a=start(0,2);auto& s=a.walkers[1];input(1,0);s.local.z=3.f;s.yaw=0;s.pitch=-1.52f;
  a.p={-298.125f,34,152.625f};a.yaw=a.pitch=a.bank=0;a.v={0,0,-100};
  input(1,235);step();input(1,0);int initial=a.tears;
  input(1,235);step();input(1,0);step();
  logline("CABIN07 through deck first=%d after=%d world=%d edits=%d",initial,a.tears,Toy::cursor,numEdits);
  test(initial==1&&a.tears==1&&Toy::cursor>0&&numEdits>0,"second Pulse through the broken floor reaches London");
 }
 {
  auto& a=start(0,2);auto& s=a.walkers[1];s.yaw=1.57079633f;s.pitch=0;
  Menu::open(Menu::KIT);Menu::act(Menu::PLAYER2);Menu::act(Menu::WEAPON+2);
  test(Toy::guestSelected==2&&Toy::selected==1,"Sandbox equips the selected passenger only");
  Toy::guestSelected=2;input(1,0);step();
  for(int j=0;j<64;j++){s.local.z=7-.19f*j;input(1,220);step();}
  input(1,0);step(30);
  logline("CABIN07 held Comet hits=%d",a.tears);
  test(a.tears>=2&&a.pilot==1&&s.inside,"held R2 can repeat Comet on separate panels");
 }
 {
  auto& a=start(0,7);auto& s=a.walkers[1];s.local.z=3;s.pitch=1.51f;s.yaw=0;
  input(1,0);input(1,220);step();input(1,0);input(1,220);step();input(1,0);
  test(a.tears==2&&a.hole[0].p.y<1&&a.hole[1].p.y>2.5f&&!Toy::cursor,"lower deck opening leads to upper roof before open air");
 }
 {
  auto& a=start(1,7);auto& s=a.walkers[0];input(0,0);step();
  for(int i=0;i<36;i++){
   s.local.z=-26+1.7f*(i%18);s.yaw=i<18?1.57079633f:-1.57079633f;s.pitch=0;
   input(0,210);step();input(0,0);
  }
  bool open=true;
  for(int i=0;i<36;i++)open&=Flight::cutOut(a,{{i<18?3.15f:-3.15f,-.78f,-26+1.7f*(i%18)},0,0});
  logline("CABIN07 continuous impacts=%d boxes=%d",a.impacts,a.tears);
  test(open&&a.impacts>=36&&a.tears<=Flight::skinSlots07&&a.pilot==2,"continuous damage preserves earlier openings when merging neighbours");
 }
 if(split)toggleSplit();replay=false;numEdits=0;clearWorld();consume();
 logline("CABIN07 checks=%d failed=%d",good,bad);if(bad)fail("cabin actions");
}
