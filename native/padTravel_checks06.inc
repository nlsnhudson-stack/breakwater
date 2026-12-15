// Synthetic controller reports go through the same connection filter,
// player assignment, menu and gameplay handlers as a foreground poll.
void padTravelChecks06(){
 if(!isTest)fail("isolated controller travel checks required");
 int good=0,bad=0;
 auto test=[&](bool ok,const char* name){
  if(ok)++good;else ++bad;
  logline("PADTRAVEL %s %s",ok?"PASS":"FAIL",name);
 };
 auto same=[](V a,V b){return len(a-b)<.005f;};
 auto step=[](int n){while(n--){tick();Render::GPU::impacts(events,eventCount,drawTime());eventCount=0;}};
 auto& b=Flight::book;
 PadRouter06 r={};
 Sony06::Caps caps={};caps.vendor=0x054c;caps.product=0x0ce6;caps.axes=6;caps.buttons=14;
 caps.flags=31;caps.xmax=caps.ymax=caps.zmax=caps.rmax=caps.umax=caps.vmax=65535;
 auto fresh=[&](int mode,bool title=false){
  if(split)toggleSplit();
  replay=false;numEdits=0;clearWorld();consume();memset(keys,0,sizeof keys);
  r={};pad=prior=host06=hostPrior06={};joinBySpare06=false;
  viewTap06[0]=viewTap06[1]=false;sightIndex06[0]=sightIndex06[1]=0;
  Menu::start=mode;Menu::choice=2;Menu::open(Menu::HOME);
  if(!title)Menu::act(Menu::GO);
 };
 // XInput owner in slot 3. Guest is the first native WinMM Sony device.
 auto report=[&](int x=0,int sony=0,U pov=65535){
  Sony06::Sample s={};s.x=s.y=s.z=s.r=32768;s.buttons=sony;s.pov=pov;
  Pad state[21]={};state[3].buttons=x;state[5]=Sony06::decode(caps,s);
  r.sample(state,0x14);inputSample06(1.f/60);
 };
 fresh(2,true);report();report(0,512);report();
 test(split&&!Menu::page&&r.seats.id[0]==3&&r.seats.id[1]==5&&Flight::plane.pilot==1&&
      Flight::plane.walkers[1].inside,"second Sony Options from home launches the selected flight in split");
 auto& a=Flight::plane;auto& p=Flight::second;
 step(44);scenario(1);step(2);
 int time=simTick,changes=numEdits;U city=stateHash();V p1=a.p,home=b.approach[1].player.eye;
 report(0,4);report(0,4);report();
 test(same(a.p,p1)&&a.pilot==1&&p.pilot==2&&same(p.p,home)&&!a.walkers[1].inside&&
      !b.count&&time==simTick&&changes>0&&changes==numEdits&&stateHash()==city,
      "P2 Circle from cabin starts one aircraft and preserves P1 and active damage");
 report(0,0,18000);report();
 test(a.pilot==1&&a.walkers[1].inside&&a.walkers[1].support&&p.exists&&!p.pilot&&same(a.p,p1),
      "Sony Down joins P1 in flight and leaves the guest aircraft alive");
 step(44);report(0,4);report();
 test(p.pilot==2&&b.count==1&&a.pilot==1,"P2 Circle replaces only its unoccupied slot");
 V p2=p.p;report(2);report();
 test(p.pilot==2&&p.walkers[0].inside&&p.walkers[0].support&&!a.pilot&&same(p.p,p2),
      "XInput Down moves P1 into P2's cabin without taking the controls");
 report(8192);report();
 test(a.pilot==1&&p.pilot==2&&same(p2,p.p)&&b.count==2,"P1 B leaves the shared cabin and keeps P2 flying");
 report(16);report();int n=b.count;report(8192);report();
 test(!Menu::page&&n==b.count&&a.pilot==1&&p.pilot==2,"host B backs out of pause");
 bool show=hud;V pilot=a.p;
 report(0,256);report(0,256);
 test(p.pilot==2&&same(p.p,p2),"holding Create does not travel");
 report();
 test(!Flight::aboard(1)&&same(a.p,pilot)&&a.pilot==1&&p.exists&&!p.pilot&&
      sightIndex06[1]==1&&!sightIndex06[0]&&hud==show,"Create release moves only P2 to Westminster");
 V sight=guest.eye;report(32);report();
 test(!Flight::aboard(0)&&same(guest.eye,sight)&&len(user.eye-sight)>.75f&&len(user.eye-sight)<7&&
      sightIndex06[0]==1&&changes==numEdits,"Back visits P1's first sight alongside P2 without a scripted collapse");
 report(32);report(32|128);report();report(4096);report();
 test(!pause&&sightIndex06[0]==1,"a two-stage Back plus R3 chord never advances the tour");
 report(0,256);report(0,256,18000);report();
 test(sightIndex06[1]==1&&!Flight::aboard(1),"Create plus Down keeps the exit shortcut");
 U seen=0;int visits=0;bool unchanged=true;V partner=guest.eye;
 // Westminster is above the Thames. Create + Down drops P2 into the
 // river and the camera heaves each frame even at rest. Compare with
 // those same two neutral inputs, including the damped water motion.
 for(int i=0;i<sightCount06;i++){
  if(Swim::current(1,guest)){
   User keep=user,actual=guest;auto wet=Swim::bath[1];V fall=lastFallEye06[1];
   user=guest;
   for(int f=0;f<2;f++)travel(1.f/60,0,0,false,false,1);
   partner=user.eye;user=keep;guest=actual;Swim::bath[1]=wet;lastFallEye06[1]=fall;
  }
  V from=user.eye;report(32);report();
  U bit=1u<<sightIndex06[0];
  if(!(seen&bit)){seen|=bit;visits++;}
  unchanged&=same(guest.eye,partner)&&!same(from,user.eye)&&changes==numEdits&&simTick==time+44;
  logline("PADTRAVEL SIGHT next=%d eye=%.2f,%.2f,%.2f",sightIndex06[0],user.eye.x,user.eye.y,user.eye.z);
 }
 test(unchanged&&visits>=6,"Select cycles distinct safe locations without moving P2 or starting a collapse");
 step(3);test(simTick==time+47&&stateHash()!=city,"simulation continues after input recovery");
 fresh(4);V walk=user.eye;report();
 test(same(user.eye,walk)&&same(walk,b.start[0].player.eye)&&user.grounded,
      "walking start records the actual standing height before the first input");
 Flight::startMode=2;Flight::launch(0,1,false);V latest=b.approach[0].player.eye;step(55);
 report(32);report();report(8192);report();
 logline("PADTRAVEL RECOVER pilot=%d model=%d airgap=%.5f groundgap=%.5f mode=%d",a.pilot,a.model,
         len(a.p-latest),len(walk-b.start[0].player.eye),b.approach[0].mode);
 test(a.model==1&&a.pilot==1&&same(a.p,latest)&&same(walk,b.start[0].player.eye),
      "B uses the latest chosen flight even after travel from an on-foot title start");
 step(55);V displaced=a.p;report(8192);report();
 test(a.model==1&&a.pilot==1&&same(a.p,latest)&&b.count==2&&same(b.retired[1].p,displaced),
      "solo pilot B repeats the latest flight and keeps the displaced aircraft");
 Menu::start=4;Menu::act(Menu::GO);walk=user.eye;report(32);report();report(8192);report();
 test(!Flight::active()&&user.mode==1&&len(user.eye-walk)<3,"choosing a new walking start cancels stale flight recovery");
 fresh(4);report();report(16,512);report();
 test(!split&&Menu::page==Menu::PAUSE,"mirrored virtual and physical Start reports cannot join twice");
 report(8192);report();report(0,512);report();
 test(split&&!Menu::page&&user.mode==1&&guest.mode==1&&len(guest.eye-user.eye)<6,"spare Options joins during play on foot");
 fresh(4);
 auto xreport=[&](U mask,int newcomer){
  Pad state[21]={};state[1].buttons=newcomer;r.sample(state,mask);inputSample06(1.f/60);
 };
 xreport(4,0);xreport(5,16);
 test(!split&&!Menu::page,"Options held on reconnection requires release");
 xreport(5,0);xreport(5,16);xreport(5,0);
 test(split&&r.seats.id[0]==3&&r.seats.id[1]==1&&!Menu::page,
      "second XInput Start retains P1 when the newcomer has a lower slot number");
 logline("PADTRAVEL checks=%d failed=%d",good,bad);if(bad)fail("controller travel");
}
