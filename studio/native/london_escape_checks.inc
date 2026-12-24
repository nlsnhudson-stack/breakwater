// --test --london-escape. Skip the minutes of flooding by lowering a
// stationary hull. Keep the actual moving-frame panels and control path.
namespace LondonEscapeQA {
namespace M=Live::Marine;
namespace S=Live::Swim;
using BellQA::check;
static void movement(){
 pad=prior=host06=hostPrior06={};
 spot(2);travel(1.f/60,0,0,false,false);
 float base=user.eye.y,land=0;
 for(int i=0;i<55;i++){
  travel(1.f/60,0,0,false,!i);
  land=mx(land,user.eye.y-base);
 }
 check(user.grounded&&land>1.08f&&land<1.12f,"land jump apex and landing");
 // Far from the river traffic, test a fresh turn of each player's pad.
 auto resetSea=[](float y){
  user={};user.eye={8120,S::datum()+y,1470};user.mode=1;
  S::reset();travel(1.f/60,0,0,false,false);
 };
 resetSea(.31f);toggleSplit();guest=user;guest.eye.z+=2;Actors::guest=guest.eye;
 inputSample06(1.f/60);
 check(S::current(0,user)&&S::current(1,guest),"two surface swimmers");
 float peak[2]={};
 for(int seat=0;seat<2;seat++){
  auto& jumper=seat?guest:user;auto& other=seat?user:guest;
  float y=jumper.eye.y;
  for(int i=0;i<85;i++){
   pad=prior=host06=hostPrior06={};
   (seat?pad:host06).buttons=4096;
   if(i)(seat?prior:hostPrior06).buttons=4096;
   inputSample06(1.f/60);
   peak[seat]=mx(peak[seat],jumper.eye.y-y);
   check(S::current(seat,jumper)&&other.eye.y<S::datum()+.6f,"one swimmer jumps independently");
   if(i>54)check(!S::bath[seat].jumping&&jumper.eye.y<S::datum()+.6f,"held rise cannot repeat jump");
  }
  check(ab(peak[seat]-land)<.02f,"swim and land jump match");
 }
 toggleSplit();pad=prior=host06=hostPrior06={};
 float speed[2]={};
 for(int fast=0;fast<2;fast++){
  resetSea(.31f);float z=user.eye.z;
  for(int n=0;n<180;n++)travel(1.f/60,1,0,fast,false);
  speed[fast]=(z-user.eye.z)/3;
 }
 check(speed[0]>2.1f&&speed[0]<2.4f&&speed[1]>5.2f&&speed[1]<5.7f,"normal and fast swimming over three seconds");
 resetSea(-7);user.pitch=1.f;float y=user.eye.y;
 for(int n=0;n<45;n++)travel(1.f/60,1,0,false,false);
 float up=user.eye.y-y;
 check(up>1.f&&up<2.2f,"forward stroke follows upward view");
 y=user.eye.y;
 for(int n=0;n<30;n++)travel(1.f/60,0,1,false,false);
 check(ab(user.eye.y-y)<.01f,"looking up while strafing holds depth");
 logline("LONDON JUMP land=%.3f swim=%.3f/%.3f speed=%.3f/%.3f lookRise=%.3f",
         land,peak[0],peak[1],speed[0],speed[1],up);
}
static void run(){
 check(isTest&&!streetMode&&!merseyMode,"private London swim test");
 if(split)toggleSplit();
 Menu::open(Menu::NONE);numEdits=0;replay=false;clearWorld();
 memset(keys,0,sizeof keys);pad=prior={};tick();M::sync(simTick);
 int j=Live::Thames::sailing;
 auto& b=M::fleet.boats[j];
 check(M::startBridge(j),"board ocean liner at bridge");
 Toy::selected=1;radius=1.8f;
 // Keep the fixed ship pose while the queued tool, contact flash and
 // physical clock advance. Physics frame counts are part of BWC replay.
 auto frame=[](){Phys::tick(1.f/60);++simTick;Toy::step();eventCount=0;};
 auto pulse=[&](){
  U cuts=b.damage.count;
  pad=prior=host06=hostPrior06={};pad.rt=255;
  inputSample06(1.f/60);
  pad=prior={};
  frame();
  return b.damage.count>cuts;
 };
 auto shot=[&](const char* name){
  // Let the short contact flash fade before documenting the opening.
  for(int i=0;i<23;i++)frame();
  hud=true;feedbackUntil=0;
  render(getCamera(),true,0,0);capture(name);SwapBuffers(dc);
  check(!glGetError(),"underwater HUD capture");
 };
 auto arrival=M::fleet.seat.walk;
 for(int seat=0;seat<2;seat++){
  auto test=arrival;float peak=0;M::OnDeck::motion[seat]={};
  for(int n=0;n<55;n++){
   check(M::walkDeck(test,M::vessel(j),b.damage,0,0,1.f/60,false,seat,&b.cabins,!n),"bridge movement");
   peak=mx(peak,test.foot.y-arrival.foot.y);
  }
  logline("LONDON JUMP bridge seat=%d apex=%.3f",seat,peak);
  check(peak>1.08f&&peak<1.12f&&M::OnDeck::motion[seat].grounded,"ship jump apex and landing");
 }
 M::fleet.seat.walk.yaw=3.14159265f;M::fleet.seat.walk.pitch=0;M::follow();
 check(pulse(),"right trigger on dry bridge");
 M::fleet.seat.walk=arrival;M::follow();
 b.m.speed=b.m.sway=b.m.yaw=0;b.m.p.y=S::datum();
 // A rolling and pitching ship intersects the surface at the bridge.
 // Re-enter via travel, walk uphill, then let the deck submerge again.
 b.damage.list=.31f;b.damage.trim=.13f;
 b.damage.depth=M::Hull::place(b.damage,arrival.foot).y-.035f;
 // This bridge has already taken water up to the sea surface.
 auto& plan=M::Hull::Cabin::plan(M::vessel(j));
 int room=plan.find(arrival.foot);
 check(room>=0,"bridge water volume");
 b.cabins.fill[room]=plan.rooms[room].sounding(M::Hull::Frame(b.damage)).fraction(0);
 M::release();S::reset();user.mode=1;user.grounded=false;
 user.eye=M::at(b,arrival.foot+V{0,.31f,0});
 V uphill=-M::Helm::right(b.m.dir);
 user.yaw=atan2f(uphill.x,-uphill.z);
 for(int n=0;n<90&&!M::active();n++){
  V prior=user.eye;travel(1.f/60,0,0,false,false,0);
  check(len(user.eye-prior)<.08f,"gradual support without a boarding snap");
 }
 check(M::pilot()==j&&M::fleet.seat.walk.deck==arrival.deck,"swimmer climbs onto heeled deck");
 V landed=M::fleet.seat.walk.foot;
 check(len(user.eye-M::at(b,landed)-V{0,1.61f,0})<.003f&&len(landed-arrival.foot)<1.1f,"local slope footing");
 auto& walking=M::fleet.seat.walk;
 for(int i=0;i<12;i++)check(M::walkDeck(walking,M::vessel(j),b.damage,1,0,1.f/60,false,0),"move up slope");
 // As far as the stairwell rail, which now stands at z .96.
 check(walking.foot.z<landed.z-.30f,"gain height walking uphill");
 landed=walking.foot;
 b.damage.list+=.012f;M::follow();
 check(!S::floodDeck()&&M::OnDeck::standing(M::vessel(j),b.damage,landed,0,true),"stay attached through roll");
 b.damage.trim=b.damage.list=0;
 // The same surface launch in a partially flooded wheelhouse must
 // stop on the underside of the roof, then settle back into the pool.
 M::release();S::reset();b.damage.depth=arrival.foot.y+2;
 b.cabins.fill[room]=plan.rooms[room].sounding(M::Hull::Frame(b.damage)).fraction(0);
 user.mode=1;user.grounded=false;user.vy=0;
 user.eye=M::at(b,arrival.foot+V{0,2.31f,0});
 float high=user.eye.y,underside=S::datum()+.94f;
 for(int n=0;n<60;n++){
  travel(1.f/60,0,0,false,n==0);high=mx(high,user.eye.y);
 }
 logline("LONDON JUMP sealed head=%.3f roof=%.3f",high,underside);
 check(high>underside-.34f&&high<underside-.23f&&S::current(0,user)&&!S::bath[0].jumping,
       "surface jump trapped by intact overhead");
 S::reset();M::board(j);
 M::fleet.seat.walk=arrival;
 b.damage.depth=24.f;
 // This fixture starts after flooding is complete.
 for(float& q:b.cabins.fill)q=1;
 V eye=M::station(j);
 check(S::floodDeck()&&!M::active()&&S::current(0,user)&&len(user.eye-eye)<.01f,
       "flood transfers player in place");
 check(S::depthForView(0,user.eye)>3,"submerged camera");
 shot("bell-london-escape-cabin.tga");
 auto wait=[](int n){for(int i=0;i<n;i++)travel(1.f/60,0,0,false,false);};
 wait(150);
 float ceiling=S::datum()-b.damage.depth+21.34f-M::Hull::drop(M::type(j));
 logline("LONDON ESCAPE sealed eye=%.3f ceiling=%.3f",user.eye.y,ceiling);
 check(user.eye.y>eye.y+.45f&&user.eye.y<ceiling-.21f&&user.eye.y>ceiling-.3f,
       "submerged swimmer stays below intact ceiling");
 // Restore the wet state from the saved world-space eye.
 S::reset();wait(1);
 check(S::current(0,user)&&S::bath[0].hull==j+1,"reacquire flooded room");
 user.pitch=1.529f;
 pointCamera(getCamera(),false,true);
 check(aimRow==M::tag(j)&&aimDist>.2f&&aimDist<.35f,"inside eye targets nearest surviving ceiling");
 check(pulse(),"trigger opens exit above swimmer");
 float range=1.f;V normal;
 check(M::trace(user.eye,{0,1,0},range,normal)<0,"exit open in hull trace");
 // The hull descends faster than the swimmer's natural rise. The open
 // roof must release the player even while the liner is still sinking.
 for(int i=0;i<300;i++){
  b.m.p+=b.m.dir*.004f;
  if(i<110)b.damage.depth+=.049f;
  wait(1);
 }
 logline("LONDON ESCAPE open eye=%.3f water=%.3f",user.eye.y,S::datum());
 check(S::current(0,user)&&user.eye.y>S::datum()+.12f&&user.eye.y<S::datum()+.62f,
       "float to surface after opening");
 V start=user.eye;user.pitch=0;
 for(int i=0;i<180;i++)travel(1.f/60,0,1,true,false);
 logline("LONDON SWIM sprint distance=%.3f",len(start-user.eye));
 check(len(start-user.eye)>15&&user.eye.y>S::datum()+.1f,"swim clear of upper works");
 // A separate side exit through an intact starboard pane. Swim against
 // it before opening the panel, then continue out with identical input.
 b.damage.depth=24;
 user.eye=M::at(b,{36.68f,19.94f-M::Hull::drop(M::type(j)),6.65f});S::reset();
 V side=M::Helm::right(b.m.dir);
 user.yaw=atan2f(side.x,-side.z);user.pitch=-.67f;
 auto swimOut=[](int n){for(int i=0;i<n;i++)travel(1.f/60,1,0,true,false);};
 swimOut(90);
 float stopped=S::bath[0].anchor.z;
 check(stopped>7.74f&&stopped<7.85f,"sealed side blocks swimmer");
 user.pitch=.67f;
 for(int i=0;i<36;i++)travel(1.f/60,-1,0,false,false);
 user.pitch=0;
 pointCamera(getCamera(),false,true);
 check(aimRow==M::tag(j)&&aimDist>1.f&&aimDist<2.f&&pulse(),"trigger opens side exit");
 shot("bell-london-escape-exit.tga");
 user.pitch=-.67f;swimOut(280);
 float escaped=M::relative(b,user.eye-b.m.p).z;
 wait(330);
 logline("LONDON ESCAPE side contact=%.3f exit=%.3f eye=%.3f",stopped,escaped,user.eye.y);
 check(escaped>12.85f&&user.eye.y>S::datum()+.12f&&!S::bath[0].hull,
       "swim through a breached side and float back to open water");
 // Revisit the same ship after it has settled. Start in open water
 // above another, uncut part of the wheelhouse roof. Drive LT, sticks,
 // RT and A through the live input path without relocating underwater.
 b.damage.depth=30.5f;b.damage.gone=1;b.damage.engine=1;
 check(M::wreck(j),"settled vessel remains accessible");
 user.eye=M::at(b,{36.2f,30.81f,-1.2f});
 user.yaw=atan2f(b.m.dir.x,-b.m.dir.z);user.pitch=-1.529f;
 user.vy=0;S::reset();wait(1);
 auto stroke=[](int n,int vertical,int front=0,int side=0,bool sprint=false){
  pad=prior={};
  for(int i=0;i<n;i++){
   pad={};pad.lt=vertical<0?255:0;pad.buttons=vertical>0?4096:0;
   if(sprint)pad.buttons|=64;
   pad.ly=short(front*32767);pad.lx=short(side*32767);
   inputSample06(1.f/60);prior=pad;
  }
  pad=prior={};
 };
 stroke(220,-1,0,0,true);
 V roof=S::bath[0].anchor;
 logline("LONDON DIVE roof=%.3f tool=%d",roof.y,Toy::selected);
 check(S::bath[0].hull==j+1&&roof.y>21.77f-M::Hull::drop(6)&&roof.y<21.88f-M::Hull::drop(6)&&Toy::selected==1,
       "LT reaches solid roof without changing tool");
 pointCamera(getCamera(),false,true);
 check(aimRow==M::tag(j)&&aimDist<.35f&&pulse()&&M::wreck(j),
       "underwater trigger opens roof of sunken ship");
 stroke(34,-1);
 V cabin=S::bath[0].anchor;
 check(cabin.y>19.45f-M::Hull::drop(6)&&cabin.y<20.4f-M::Hull::drop(6),"descend through new opening");
 user.pitch=-.13f;
 shot("bell-london-escape-wreck.tga");
 V before=user.eye;U cuts=b.damage.count,digest=stateHash();
 save();numEdits=0;clearWorld();replayStart(true,true);
 check(replay,"load diver and wreck");
 for(int i=0;i<250&&replay;i++)FleetQA::waitFrames(1);
 check(!replay&&stateHash()==digest&&M::wreck(j)&&b.damage.count==cuts&&len(user.eye-before)<.002f,
       "submerged disk restore preserves eye and settled ship");
 wait(1);
 range=3;
 check(S::current(0,user)&&S::bath[0].hull==j+1&&M::trace(user.eye,{0,1,0},range,normal)<0,
       "reacquire restored room and cut passage");
 logline("LONDON DIVE restore cuts=%u depth=%.3f",cuts,S::datum()-user.eye.y);
 stroke(20,0,1,0);
 V ahead=S::bath[0].anchor;
 stroke(30,0,0,1);
 V right=S::bath[0].anchor;
 stroke(20,0,-1,0);
 stroke(30,0,0,-1);
 V back=S::bath[0].anchor;
 logline("LONDON DIVE depth=%.3f forward=%.3f side=%.3f return=%.3f drift=%.3f",
          S::datum()-user.eye.y,ahead.x-cabin.x,right.z-ahead.z,len(back-cabin),back.y-cabin.y);
 check(ahead.x>cabin.x+.39f&&right.z>ahead.z+.7f&&len(back-cabin)<.75f&&ab(back.y-cabin.y)<.025f,
       "three dimensional swimming and level lateral turns");
 stroke(90,1);
 check(user.eye.y>S::datum()-5.f&&user.eye.y<S::datum()-1.f,"held A ascends through opening");
 wait(320);
 check(user.eye.y>S::datum()+.12f&&M::wreck(j),"neutral buoyancy resurfaces above persistent wreck");
 toggleSplit();guest=user;guest.eye.z-=1.1f;Actors::guest=guest.eye;
 pad=prior=host06=hostPrior06={};inputSample06(1.f/60);
 check(S::current(1,guest),"guest at surface");
 int guestTool=Toy::guestSelected;
 stroke(69,-1,0,0,true);
 float guestDepth=S::datum()-guest.eye.y;
 check(guestDepth>8.5f&&user.eye.y>S::datum()&&guestTool==Toy::guestSelected,"P2 independent descent");
 stroke(72,1,0,0,true);
 check(guest.eye.y>S::datum()&&user.eye.y>S::datum(),"P2 independent ascent");
 logline("LONDON DIVE split guest=%.3f",guestDepth);
 toggleSplit();
 movement();
 logline("LONDON ESCAPE PASS");
}
}
