void crewChecks06(){
 if(!isTest)fail("isolated controller test required");
 int passed=0,bad=0;
 auto test=[&](bool good,const char* detail){if(good)passed++;else bad++;logline("CREW %s %s",good?"PASS":"FAIL",detail);};
 auto start=[](int mode){
  if(split)toggleSplit();Menu::open(Menu::NONE);numEdits=0;replay=false;clearWorld();consume();
  pad=prior=host06=hostPrior06={};memset(keys,0,sizeof keys);
  Menu::start=mode;Menu::choice=2;Menu::act(Menu::GO);
  Toy::selected=Toy::guestSelected=1;
 };
 auto step=[](int n=1){while(n-->0){tick();Render::GPU::impacts(events,eventCount,drawTime());eventCount=0;}};
 Pad last={},other={};
 auto send=[&](Pad g={},Pad h={}){
  pad=g;prior=last;host06=h;hostPrior06=other;last=g;other=h;
  inputSample06(1.f/60);pad=prior=host06=hostPrior06={};
 };
 auto button=[](int mask){Pad p={};p.buttons=mask;return p;};
 auto press=[&](int mask,int other=0){send(button(mask),button(other));send();};
 auto snap=[&](const char* file,bool ui=true){
  if(!opt("--shots"))return;
  feedbackUntil=0;
  auto cam=getCamera();pointCamera(cam,false);
  if(Menu::page)Menu::renderMenu();else render(cam,ui,0,0);
  targets();capture(file);SwapBuffers(dc);
  logline("CREW FRAME %s tick=%d split=%d users=%d,%d kit=%d",file,simTick,int(split),Models06::bodyCount[0],Models06::bodyCount[1],Models06::heldCount);
 };
 auto& a=Flight::plane;
 Seats06 seats={};seats.assign(4,false);
 test(seats.id[0]==3&&!seats.id[1],"solo finds a controller even if slot zero is empty");
 seats.assign(4,true);test(!seats.id[0]&&seats.id[1]==3,"one pad routes to P2 alongside keyboard");
 seats.assign(5,true);test(seats.id[0]==1&&seats.id[1]==3,"second pad fills P1 without shifting P2");
 seats.assign(1,true);test(seats.id[0]==1&&!seats.id[1],"disconnect leaves P1 on original pad");
 seats.assign(0,true);seats.assign(0x30,true);
 test(seats.id[0]==5&&seats.id[1]==6&&sonyCheck06(),"two Sony slots and all DS4 and DualSense decoding");
 Pad noisy={};noisy.lx=3000;noisy.ly=3000;noisy.rx=32767;noisy.ry=-32768;noisy.lt=12;curve06(noisy);
 test(!noisy.lx&&!noisy.ly&&!noisy.lt&&noisy.rx>23000&&noisy.rx<23200&&noisy.ry< -23000,"Godot circular deadzone, diagonal normalization and trigger rest");
 start(2);send();int gear=a.gearDown,engine=a.engine;
 press(16384);test(a.cockpit&&a.engine==engine&&a.pilot==1,"Square changes camera without switching engine or seats");
 press(16384);press(128);test(!a.cockpit&&a.gearDown!=gear&&a.pilot==1,"R3 changes gear only");
 send(button(4096));test(a.braking&&a.gearDown!=gear,"Cross brakes without moving gear");send();press(128);
 send(button(256));test(a.rudder<-.98f&&!Menu::page,"L1 yaw left while piloting");
 send(button(512));test(a.rudder>.98f&&!Menu::page,"R1 yaw right while piloting");send();
 press(64);test(zoom06[0]==1,"L3 adjusts chase zoom");
 Pad gas={};gas.rt=250;
 a.pitch=.073f;a.bank=.091f;a.v=forward(a.yaw,a.pitch)*105;
 send(gas);step();gas.buttons=32768;float thrust=a.throttle,theta=a.pitch,bank=a.bank;V here=a.p;
 send(gas);step();gas.buttons=0;send(gas);step();
 test(!a.pilot&&a.walkers[0].inside&&a.tears==0&&a.throttle==thrust,"Triangle leaves the controls, held R2 never makes a hole");
 send();float z=a.walkers[0].local.z;
 for(int i=0;i<42;i++){Pad p={};p.ly=28000;send(p);step();}
 logline("CREW FLIGHT ticks=44 travelled=%.3f throttle=%.4f->%.4f pitch=%.5f->%.5f bank=%.5f->%.5f aisle=%.4f->%.4f",len(a.p-here),thrust,a.throttle,theta,a.pitch,bank,a.bank,z,a.walkers[0].local.z);
 test(ab(a.walkers[0].local.z-z)>1&&len(a.p-here)>60&&ab(theta-a.pitch)<.01f&&ab(bank-a.bank)<.01f&&ab(a.throttle-thrust)<.001f&&a.engine,"walk the aisle at speed with bank, climb and throttle retained");
 send();snap("crew-walk.tga");press(16384);snap("crew-aisle.tga");
 test(a.walkers[0].inside&&third06[0]&&!a.cockpit,"Square third person in the moving cabin");
 press(16384);press(32768);test(a.pilot==1&&!a.walkers[0].inside,"Triangle returns to vacant pilot controls");
 press(32|16);test(split&&a.walkers[1].inside&&a.pilot==1,"Create + Options joins P2 in the moving aircraft");
 press(32768);test(a.pilot==1&&a.walkers[1].inside,"Triangle cannot displace an occupied pilot");
 press(512);test(Menu::page==Menu::WHEEL&&Menu::wheelOwner==1,"P2 R1 opens the wheel in the moving cabin");
 snap("crew-wheel.tga");
 press(8);press(4096);test(!Menu::page&&Toy::guestSelected==2&&Toy::selected==1,"P2 Cross equips independently");
 press(256);test(Toy::guestSelected==1,"P2 L1 cycles backwards");
 Pad lt={};lt.lt=219;send(lt);send(lt);send();
 test(Toy::guestSelected==2,"P2 L2 changes forward once per pull");
 press(256);Pad stick={};stick.rx=32000;Pad pilot={};pilot.lx=-31500;pilot.rt=238;
 for(int i=0;i<6;i++){send(stick,pilot);step();}
 test(a.pilot==1&&a.bankStick<-.8f&&a.thrust>.8f&&a.walkers[1].yaw>.17f&&ab(a.viewYaw)<.001f,"simultaneous P1 steering and P2 independent look");
 send();press(0,32768);test(!a.pilot&&a.walkers[0].inside&&a.walkers[1].inside,"host Triangle enters cabin alongside P2");
 press(0,512);test(Menu::page==Menu::WHEEL&&Menu::wheelOwner==0,"host R1 opens P1 wheel independently");
 press(0,8192);test(!Menu::page&&!a.pilot,"Circle cancels the right wheel without respawning");
 press(32768);test(a.pilot==2&&a.walkers[0].inside&&!a.walkers[1].inside,"P2 takes the vacant controls without removing P1");
 press(32|32768);test(a.pilot==2&&a.walkers[0].inside,"join chord preserves an occupied shared plane");
 send();start(4);send();step(3);test(user.mode==1,"on foot start");
 int changes=numEdits;press(16384);test(third06[0]&&changes==numEdits,"Square on foot changes camera without demolition");
 snap("crew-operator.tga");press(16384);user.pitch=-.12f;
 if(opt("--shots")){
  for(int i=0;i<13;i++){
   Toy::selected=i;char file[64];sprintf(file,"crew-item-%02d.tga",i);
   snap(file,false);test(Models06::heldCount>100&&Models06::bodyCount[0]>500,"first-person hands, selected model and body submitted");
  }
 }
 Toy::selected=1;user.pitch=-1.44f;snap("crew-feet.tga",false);user.pitch=0;
 press(32|16);test(split&&guest.mode==1&&len(user.eye-guest.eye)<4,"controller joins beside P1 on foot");
 V home=user.eye;guest.eye=home+V{0,0,-2.45f};guest.yaw=3.14159f;guest.pitch=user.pitch=-.23f;user.yaw=0;
 Toy::guestSelected=0;snap("crew-hammer.tga",false);Toy::guestSelected=5;snap("crew-pair.tga",false);
 if(opt("--shots"))test(Models06::bodyCount[0]>5000&&Models06::bodyCount[1]>500&&Models06::heldCount>100,"other operator and P2 first-person render together");
 Toy::selected=7;guest.eye.z=home.z-1.26f;user.pitch=guest.pitch=-.08f;snap("crew-portrait.tga",false);
 guest.eye.z=home.z-2.85f;Toy::selected=1;guest.pitch=user.pitch=-.22f;press(16384,16384);snap("crew-both.tga",false);
 test(third06[0]&&third06[1],"Square can change both independent cameras on the same frame");
 press(16384,16384);guest.pitch=-1.46f;snap("crew-shoes.tga",false);guest.pitch=-.1f;
 press(4);test(Menu::page==Menu::WHEEL&&Menu::wheelOwner==1,"D-pad Left opens the walking wheel");press(8192);
 V hostAt=user.eye;press(1);
 test(Menu::page==Menu::MAP&&Menu::guestMap06,"P2 opens their own travel map");
 Menu::act(Menu::PLACE+1);
 test(len(user.eye-hostAt)<.001f&&len(guest.eye-hostAt)>100&&guest.mode==1,"P2 map leaves P1 at the original place");
 press(8192);test(guest.mode==1&&len(guest.eye-hostAt)<7,"P2 Circle restores the actual shared walking start");
 press(32|128);test(pause,"Create + R3 freezes the world");press(4096);test(!pause,"Cross resumes");
 send();start(3);send();press(32768);step(40);
 test(a.assist&&a.walkers[0].inside&&!a.crashed,"assisted landing keeps its autopilot in cabin mode");
 start(5);send();send(button(4096));test(brakeInput,"Cross applies the handbrake in car");send();
 Pad gasCar={};gasCar.rt=252;send(gasCar);gasCar.buttons=32768;int use=kitTick06[0];send(gasCar);
 gasCar.buttons=0;send(gasCar);send();
 test(user.mode==1&&kitTick06[0]==use&&!throttleInput,"Triangle leaves the car without converting R2 throttle into a kit action");
 logline("CREW checks=%d failed=%d",passed,bad);if(bad)fail("crew checks");
}
