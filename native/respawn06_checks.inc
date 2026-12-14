void respawnCheck06(){
 if(!isTest)fail("isolated test required");
 int passed=0,bad=0;
 auto test=[&](bool yes,const char* label){if(yes)passed++;else bad++;logline("RECOVERY %s %s",yes?"PASS":"FAIL",label);};
 auto fresh=[](){if(split)toggleSplit();numEdits=0;replay=false;clearWorld();Menu::open(Menu::NONE);consume();};
 auto step=[](int n){while(n--){tick();Render::GPU::impacts(events,eventCount,drawTime());eventCount=0;}};
 auto snap=[](const char* s){if(!opt("--shots"))return;if(Menu::page)Menu::renderMenu();else render(getCamera(),true,0,0);targets();capture(s);SwapBuffers(dc);};
 auto same=[](V a,V b){return len(a-b)<.002f;};
 auto& b=Flight::book;auto& a=Flight::plane;auto& p=Flight::second;
 // Inject the sampled XInput edge after polling. Nothing here reads a physical
 // controller or sends events to the desktop. Menus have first refusal.
 constexpr int circle=8192,triangle=32768,down=2;
 auto sample=[](int buttons,bool held=false){
  pad=prior={};pad.buttons=buttons;if(held)prior.buttons=buttons;
  inputSample06(1.f/60);
  pad=prior={};
 };
 auto teleport=[](int who){Menu::open(Menu::PAUSE);Menu::act(who?Menu::BOARD2:Menu::BOARD1);};
 fresh();Menu::start=2;Menu::choice=2;Menu::act(Menu::GO);
 V start=a.p;toggleSplit();Flight::launch(1,1,true);V lane=p.p;step(38);
 scenario(1);step(6);puff({user.eye,.42f,0x947740,3});
 int age=simTick,moving=Phys::moving,standing=Phys::sleeping,eventsAt=eventCount,fx=Render::GPU::used,editsAt=numEdits;
 int service=Flight::Airline::live.ticks,holiday=Sleigh::live.age;U h=stateHash();V old=a.p,p2=p.p;
 Menu::open(Menu::PAUSE);snap("recover-menu.tga");
 if(opt("--shots")){
  int buttons[2]={};
  for(int i=0;i<Menu::count;i++){
   buttons[0]+=Menu::list[i].id==Menu::BOARD1;
   buttons[1]+=Menu::list[i].id==Menu::BOARD2;
  }
  test(buttons[0]==1&&buttons[1]==1,"split pause offers one teleport action per player");
 }
 Menu::act(Menu::ORIGIN1);
 test(!Menu::page&&a.pilot==1&&same(start,a.p)&&a.model==2&&p.pilot==2&&same(p.p,p2),"P1 original flyby and P2 keeps own controls and pose");
 test(Phys::moving==moving&&moving>0&&standing==Phys::sleeping&&stateHash()==h&&age==simTick&&numEdits==editsAt,"active collapse and journal unchanged at respawn");
 test(eventsAt==eventCount&&Render::GPU::used==fx&&service==Flight::Airline::live.ticks&&holiday==Sleigh::live.age,"pending effects, service and holiday clocks preserved");
 test(b.count==1&&same(b.retired[0].p,old)&&!b.retired[0].pilot&&Flight::wreckOverlap(old,{3,3,3}),"previous aircraft still solid");
 step(7);
 test(simTick==age+7&&Flight::Airline::live.ticks==service+7&&!same(old,b.retired[0].p)&&!same(p.p,p2)&&stateHash()!=h,"physics, retired airframe, traffic and other pilot continue");
 V first=a.p;Menu::act(Menu::AIR2);
 test(same(a.p,first)&&a.pilot==1&&p.pilot==2&&p.model==1&&b.count==2&&same(p.p,lane),"P2 original approach leaves P1 alone");
 V alt=p.p;Menu::act(Menu::AIR2);
 test(b.count==3&&len(p.p-alt)>20&&p.pilot==2,"blocked approach routes around previous fuselage");
 step(8);int end=simTick;U digest=stateHash();V last=b.retired[0].p,live=p.p;
 save();replayStart(false,false);step(age-1);
 test(replay&&b.count==0&&a.pilot==1&&p.pilot==2,"replay before replacement");
 V tapeA=a.p,tapeP=p.p;sample(circle);
 test(replay&&!b.count&&same(a.p,tapeA)&&same(p.p,tapeP)&&p.pilot==2,"Circle cannot change a replay");
 step(2);test(replay&&b.count==1&&same(a.p,start+a.v*(1.f/60)),"replay retains the original recovery tick");
 step(end-simTick);replayCommands();
 test(!replay&&b.count==3&&same(last,b.retired[0].p)&&same(p.p,live)&&digest==stateHash(),"replay restores displaced aircraft and moving debris");
 fresh();replayStart(true,true);bool loaded=replay;step(end);replayCommands();
 test(loaded&&!replay&&split&&b.count==3&&same(last,b.retired[0].p)&&same(p.p,live)&&same(b.start[0].player.eye,start)&&same(b.approach[1].player.eye,lane)&&stateHash()==digest,"disk restore includes both starts, velocities and physical archive");
 step(3);test(!same(last,b.retired[0].p),"restored aircraft still integrated");
 teleport(1);step(1);V together=a.p;
 test(!Menu::page&&split&&a.walkers[1].inside&&a.pilot==1&&p.exists&&!p.pilot,"shared cabin entered");
 Menu::act(Menu::AIR1);test(a.exists&&same(a.p,together)&&a.walkers[1].inside&&p.pilot==1,"respawn pilot from shared aircraft preserves cabin passenger");
 Menu::act(Menu::NEAR2);test(guest.mode==1&&guest.grounded&&!Flight::aboard(1)&&p.pilot==1,"P2 recovers on solid nearby footing independently");
 snap("recover-split.tga");
 pressed['R']=true;sample(0);
 test(Menu::page==Menu::CONFIRM&&Menu::question==Menu::RESET&&b.count>0&&numEdits>0,"R can only open confirmation");
 snap("recover-confirm.tga");Menu::act(Menu::BACK);test(b.count>0&&numEdits>0,"cancel keeps London");
 Menu::act(Menu::RESET);Menu::act(Menu::ACCEPT);test(!b.count&&!numEdits&&!simTick&&!Phys::pieces&&!Flight::active(),"confirmed reset alone clears world and aircraft");
 fresh();Menu::start=4;Menu::act(Menu::GO);V walk=user.eye;spot(1);Menu::act(Menu::ORIGIN1);
 test(user.mode==1&&len(walk-user.eye)<2&&user.grounded,"original walking start");
 fresh();motorChoice=1;Menu::start=5;Menu::act(Menu::GO);V car=user.eye;toggleSplit();joinVehicle(1);guestView();step(3);
 User ride=guest;user.eye+=V{10,0,0};guestView();ride=guest;Menu::act(Menu::ORIGIN1);guestView();
 test(user.mode==2&&motorChoice==1&&len(car-user.eye)<2,"original vehicle type and place");
 test(b.parked&&passengerCar&&same(guest.eye,ride.eye),"car passenger remains at old position");
 step(5);replayStart(false,false);step(5);guestView();
 test(replay&&b.parked&&passengerCar&&same(ride.eye,guest.eye),"passenger sees retained car during replay");
 step(3);replayCommands();
 V parked=b.car.eye;teleport(0);guestView();
 test(!b.parked&&passengerCar&&user.mode==2&&motorChoice==1&&same(user.eye,parked)&&same(guest.eye,ride.eye)&&
      same(b.start[0].player.eye,car),"P1 rejoins P2 in the retained car without moving its passenger or original start");
 fresh();spot(3);Flight::storeGround(0);toggleSplit();guest=user;V occupied=guest.eye;
 Menu::act(Menu::ORIGIN1);
 test(len(user.eye-occupied)>1&&same(guest.eye,occupied),"free view cannot respawn in the other camera");
 bool blocked=false;
 for(int i=0;i<Actors::nCars&&!blocked;i++)if(!Actors::states[i].hidden)
  blocked=!Flight::trafficSpace(Actors::states[i].p,{.36f,.9f,.36f});
 test(blocked,"distant scheduled traffic excluded from recovery space");
 fresh();Flight::startMode=1;Flight::launch(0,2);V runway=a.p;Menu::act(Menu::AIR1);
 test(a.grounded&&a.gearDown&&a.p.x>runway.x+30&&ab(a.p.z-runway.z)<1&&b.count==1,"occupied runway uses a different clear point on the strip");
 fresh();Flight::startMode=1;Flight::launch(0,1);toggleSplit();
 a.grounded=a.assist=a.gearDown=0;a.gear=0;a.p={0,240,1750};a.v={0,0,-84};user.eye=a.p;
 Flight::launch(1,1,true);V formation=p.p;step(50);V captain=a.p;
 bool returned=recover06(1,2);
 test(returned&&p.pilot==2&&!p.assist&&!p.grounded&&!p.gearDown&&same(p.p,formation)&&same(captain,a.p),"P2 airborne formation recovery after runway departure");
 fresh();spot(1);toggleSplit();int route=Flight::findTraffic();
 if(route>=0)Flight::followService(1,2,route);
 test(route>=0&&p.pilot==2&&same(b.start[1].player.eye,p.p)&&same(b.approach[1].player.eye,p.p),"P2 first traffic intercept stores the actual airborne pose");
 fresh();Flight::parkTest(2);step(240);int scars=Terrain::strikes;U ground=stateHash();V wreck=a.p;
 Menu::act(Menu::AIR1);test(scars>0&&scars==Terrain::strikes&&stateHash()==ground&&b.count==1&&b.retired[0].crashed&&same(b.retired[0].p,wreck),"crater and grounded wreck survive aircraft replacement");
 fresh();Flight::startMode=2;Flight::launch(0,0);
 for(int i=0;i<Flight::retained;i++)Menu::act(Menu::AIR1);
 V full=a.p;int oldCount=b.count;bool more=recover06(0,2);
 test(oldCount==Flight::retained&&!more&&same(a.p,full)&&a.pilot==1&&oldCount==b.count,"bounded full fleet declines replacement without deleting an aircraft");
 fresh();Menu::open(Menu::HOME);Menu::act(Menu::ATLAS);Menu::act(Menu::PLACE+1);
 test(b.start[0].valid&&same(user.eye,b.start[0].player.eye),"direct title travel remembers first start");
 V original=user.eye;int tool=Toy::selected;Toy::selected=12;aimRow=0;aimPoint={493,17,1333};aimDir={0,0,-1};
 bool used=Toy::use(2);Toy::selected=tool;
 test(used&&same(original,b.start[0].player.eye)&&!b.approach[0].valid,"uncrewed plane preserves checkpoint");
 fresh();spot(1);step(65);float savedTime=Actors::clockTime;
 V carPos=Actors::states[0].p;float phase=Actors::trains[0].elapsed;
 save();fresh();replayStart(true,true);if(replay){simTick=Phys::frame=stopTick;replayCommands();}
 test(!replay&&simTick==65&&savedTime==Actors::clockTime&&same(carPos,Actors::states[0].p)&&phase==Actors::trains[0].elapsed,"fast restore retains live traffic and rail clocks across idle skip");
 fresh();spot(3);Flight::storeGround(0);scenario(1);step(1200);
 int resting=Phys::sleeping;U settled=stateHash();spot(1);Menu::act(Menu::ORIGIN1);
 test(resting>0&&Phys::sleeping==resting&&settled==stateHash()&&simTick==1200&&numEdits,"settled debris and elapsed time survive player recovery");
 {
  fresh();Menu::start=2;Menu::choice=2;Menu::act(Menu::GO);
  V home=a.p;step(42);scenario(1);step(3);
  V before=a.p;U city=stateHash();int time=simTick,changes=numEdits;
  Menu::open(Menu::PAUSE);sample(circle);
  test(!Menu::page&&same(a.p,before)&&!b.count&&a.pilot==1,"Circle backs out of pause without recovering");
  sample(circle);
  test(!split&&same(a.p,home)&&a.pilot==1&&!a.walkers[0].inside&&b.count==1&&same(b.retired[0].p,before)&&stateHash()==city,
       "solo Circle returns P1 to the original aircraft start and retains the old plane");
  step(2);V after=a.p;
  sample(circle,true);
  test(b.count==1&&same(a.p,after)&&!same(after,home),"holding Circle cannot repeatedly replace an aircraft");
  test(changes>0&&changes==numEdits&&simTick==time+2&&city!=stateHash()&&Phys::moving>0,"collapse and clock continue through controller recovery");
 }
 {
  fresh();Menu::start=2;Menu::choice=2;Menu::act(Menu::GO);toggleSplit();Flight::launch(1,1,true);
  V home=p.p;step(44);V firstPos=a.p,secondPos=p.p;
  pressed[118]=true;sample(circle);
  test(split&&a.pilot==1&&same(a.p,firstPos)&&p.pilot==2&&same(p.p,home)&&!p.walkers[1].inside&&
       b.count==1&&same(b.retired[0].p,secondPos),"split Circle recovers P2 once even with F7 and leaves P1 flying");
  sample(triangle);
  test(!p.pilot&&p.walkers[1].inside&&a.pilot==1&&b.count==1,"Triangle moves P2 into the cabin without replacing the aircraft");
  sample(triangle);
  test(p.pilot==2&&!p.walkers[1].inside&&a.pilot==1&&b.count==1,"Triangle returns P2 to the flight deck");
  pressed['O']=true;sample(0);
  test(!p.pilot&&!Flight::aboard(1)&&guest.mode==1&&b.count==1&&same(a.p,firstPos),"keyboard O still exits the P2 flight deck");
  guest.mode=0;float height=guest.eye.y;keys['O']=true;sample(0);keys['O']=false;
  test(guest.eye.y<height&&!Flight::aboard(1)&&b.count==1,"held keyboard O still lowers the P2 free camera");
 }
 // Both directions, with the destination player at the controls or on the
 // cabin floor. The source plane must keep flying even when left unpiloted.
 for(int who=0;who<2;who++)for(int walking=0;walking<2;walking++){
  fresh();Menu::start=2;Menu::choice=2;Menu::act(Menu::GO);toggleSplit();Flight::launch(1,1,true);
  V home0=a.p,home1=p.p;step(5);
  auto& src=who?p:a;auto& dst=who?a:p;
  if(walking){Flight::Bind bind(dst);Flight::enter(1-who);}
  V seat=dst.walkers[1-who].local,here=dst.p,there=src.p,velocity=src.v;
  if(!walking&&opt("--shots")){
   sample(16);Menu::renderMenu();
   sample(down);sample(8);if(who)sample(down);
   bool selected=Menu::page==Menu::PAUSE&&Menu::list[Menu::focus].id==(who?Menu::BOARD2:Menu::BOARD1);
   test(selected,who?"D-pad reaches P2 teleport":"D-pad reaches P1 teleport");
   if(selected)sample(4096);else teleport(who);
  }else teleport(who);
  bool host=walking?!dst.pilot&&dst.walkers[1-who].inside&&same(dst.walkers[1-who].local,seat):dst.pilot==2-who;
  bool boarded=dst.walkers[who].inside&&dst.walkers[who].support&&!dst.walkers[who].outside&&
   Flight::aboard(who)==&dst&&Flight::aboard(1-who)==&dst;
  bool intact=src.exists&&!src.pilot&&same(src.p,there)&&same(src.v,velocity)&&same(dst.p,here)&&
   same(home0,b.start[0].player.eye)&&same(home1,b.start[1].player.eye)&&!b.count;
  step(3);
  test(!Menu::page&&split&&host&&boarded&&intact&&!same(src.p,there)&&!same(dst.p,here)&&dst.walkers[who].inside,
       who?(walking?"P2 joins P1 walking in cabin":"P2 joins P1 pilot as passenger"):
           (walking?"P1 joins P2 walking in cabin":"P1 joins P2 pilot as passenger"));
  if(who&&!walking){
   snap("teleport-cabin.tga");
   replayStart(false,false);step(5);
   bool separate=replay&&a.pilot==1&&p.pilot==2;
   step(1);bool togetherAgain=replay&&a.pilot==1&&a.walkers[1].inside&&!p.pilot;
   step(2);replayCommands();
   test(separate&&togetherAgain&&!replay&&split&&a.pilot==1&&a.walkers[1].inside&&same(home1,b.start[1].player.eye),
        "replay shows separate pilots then the cabin transfer at its original tick");
   sample(32|down);
   test(!Flight::aboard(1)&&guest.mode==1&&dst.pilot==1&&!b.count,"View + D-pad Down leaves the shared cabin without displacing the pilot");
  }
 }
 {
  fresh();Menu::start=2;Menu::choice=2;Menu::act(Menu::GO);toggleSplit();Flight::launch(1,1,true);
  V here=a.p,there=p.p;
  {Flight::Bind bind(a);Flight::wound({0,Flight::cabin[a.model].floor,0},{2,.25f,18});}
  teleport(1);
  test(a.pilot==1&&p.pilot==2&&same(a.p,here)&&same(p.p,there)&&!a.walkers[1].inside&&a.tears==1,
       "a missing cabin floor rejects teleport without removing either pilot");
 }
 {
  fresh();Menu::start=4;Menu::act(Menu::GO);toggleSplit();
  V home0=user.eye,home1=guest.eye;scenario(1);step(4);
  for(int who=1;who>=0;who--){
   if(!who){Flight::startMode=2;Flight::launch(0,2);}
   auto& src=who?guest:user;auto& dst=who?user:guest;
   V here=dst.eye,there=src.eye;U city=stateHash();int time=simTick,changes=numEdits;
   teleport(who);
   float gap=len(src.eye-here);
   bool leftPlane=who||(a.exists&&!a.pilot&&same(a.p,there));
   test(!Menu::page&&split&&leftPlane&&src.mode==1&&src.grounded&&same(dst.eye,here)&&len(there-here)>20&&gap>.55f&&gap<6&&
        !Flight::aboard(who)&&!passengerCar&&same(home0,b.start[0].player.eye)&&same(home1,b.start[1].player.eye)&&
        simTick==time&&changes>0&&changes==numEdits&&city==stateHash(),
        who?"P2 arrives beside P1 on foot without changing London or starts":"P1 leaves aircraft intact to join P2 on foot without changing London or starts");
  }
  V foot=user.eye;sample(circle);
  test(same(guest.eye,home1)&&guest.mode==0&&same(user.eye,foot),"P2 Circle after teleport restores the original free camera");
  teleport(0);
  test(!Flight::aboard(0)&&a.exists&&!a.pilot&&user.mode==0&&same(guest.eye,home1)&&len(user.eye-home1)<6&&
       len(user.eye-home1)>.55f,"P1 reaches the P2 free camera instead of retaking a vacant plane");
  spot(1);foot=user.eye;
  toggleSplit();sample(32|down);
  test(user.mode==0&&len(user.eye-foot)<3,"solo View + Down changes from walking to free camera");
  sample(circle);
  logline("RECOVERY WALK mode=%d grounded=%d gap=%.5f edits=%d",user.mode,int(user.grounded),len(user.eye-home0),numEdits);
  test(user.mode==1&&user.grounded&&len(user.eye-home0)<2&&numEdits>0,"solo Circle restores original walking start and keeps damage");
 }
 {
  fresh();Menu::start=5;motorChoice=2;Menu::act(Menu::GO);V home=user.eye;
  spot(4);sample(circle);test(user.grounded&&user.mode==2&&motorChoice==2&&len(user.eye-home)<2,"Circle restores Drive at the selected start");
  sample(16);sample(circle);sample(circle,true);test(user.mode==2&&!Menu::page&&len(user.eye-home)<2,"holding Back after closing Pause does not escape into play");
 }
 logline("RECOVERY checks=%d failed=%d aircraft=%d trackBytes=%d",passed,bad,Flight::retained,int(Tape::capacity*sizeof(Flight::State)));
 if(bad)fail("recovery checks");
}
