// --test --london-guest. Real seat routing, including simultaneous inputs.
namespace LondonGuestQA {
namespace M=Live::Marine;
namespace G=Live::ShipGuest;
using BellQA::check;
static void sample(int second=0,int first=0,int move=0,int power=0,int guestPower=0){
 pad=prior=host06=hostPrior06={};pad.buttons=second;host06.buttons=first;
 pad.ly=short(move);pad.rt=B(guestPower);host06.rt=B(power);
 inputSample06(1.f/60);pad=prior=host06=hostPrior06={};
}
static void roomKey(int who,int power=0,int other=0){
 pressed[who?'U':'G']=true;sample(0,0,0,power,other);
}
static void roundTrip(int j,bool secondHelm){
 V host=user.eye,other=guest.eye;
 int deck=G::rider.walk.deck,room=M::fleet.seat.walk.deck;
 save();numEdits=0;clearWorld();replayStart(true,true);
 check(replay,"load ship and both players from disk");
 for(int t=0;t<180&&replay;t++)FleetQA::waitFrames(1);
 logline("LONDON GUEST restore ship=%d helm=P%d room=%d/%d delta=%.5f/%.5f",
    j,secondHelm?2:1,room,deck,len(user.eye-host),len(guest.eye-other));
 check(!replay&&G::active()&&G::slot()==j&&M::pilot()==j&&
       G::driving(j)==secondHelm&&G::rider.walk.deck==deck&&M::fleet.seat.walk.deck==room&&
       len(host-user.eye)<.005f&&len(other-guest.eye)<.005f,"split helm and deck restored");
}
static void occupiedHelm(int j){
 auto& b=M::fleet.boats[j];int v=M::vessel(j);
 auto& host=M::fleet.seat.walk;
 auto cutFloor=[&](V foot){
  V floor=foot-V{0,.045f,0};
  check(M::Hull::hit(b.damage,v,M::Hull::place(b.damage,floor),.82f)&&
        !M::Hull::solid(b.damage,v,floor),"guest regression removes real supporting floor");
 };
 auto stillDriving=[&](){
  float power=0,turn=0;bool brake=false;
  G::command(j,power,turn,brake);
  return G::driving(j)&&power>.9f&&(M::pilot()!=j||host.deck);
 };
 check(host.deck==1&&G::driving(j),"P2 driving before damaged landing");
 V before=host.foot;
 cutFloor(M::OnDeck::stops[v-M::Kit::first][1].foot);
 roomKey(0,0,255);
 check(host.deck==1&&len(host.foot-before)<.001f&&stillDriving(),
       "unsafe next landing preserves P1 room and P2 throttle");
 cutFloor(before);sample(0,0,0,0,255);
 for(int n=0;n<16;n++)sample(0,0,0,0,255);
 check(host.deck==1&&host.foot.y<before.y-.3f&&stillDriving(),"P1 falls without taking P2 helm");
 pressed['F']=true;sample(0,0,0,0,255);
 check(!M::active()&&stillDriving(),"P2 keeps steering when P1 leaves");
 Camera c=ThamesQA::sight(j);face(c.eye,c.eye+c.dir);
 pressed['V']=true;sample(0,0,0,0,255);
 check(M::pilot()==j&&host.deck==M::OnDeck::count&&stillDriving(),
       "keyboard boarding cannot displace P2");
 roomKey(0,0,255);
 check(host.deck==M::OnDeck::count&&stillDriving(),"damaged first landing keeps P1 on bridge");
 cutFloor(host.foot);sample(0,0,0,0,255);
 check(M::active()&&host.deck&&stillDriving(),"damaged bridge keeps P1 on foot and P2 steering");
 logline("LONDON GUEST occupied helm PASS");
}
static void matrix(){
 U models=0;int rooms=0;
 for(int j=Thames::first;j<=Thames::sailing;j++){
  numEdits=0;clearWorld();tick();M::sync(simTick);M::board(j);
  models|=1u<<(M::vessel(j)-M::Kit::first);
  Menu::act(Menu::BOARD2);
  auto& w=G::rider.walk;
  check(G::active()&&w.deck==M::OnDeck::count,"join ship from menu");
  for(int stop=1;stop<=M::OnDeck::count;stop++){
   roomKey(1);check(w.deck==stop,"guest deck cycle");
   V p=w.foot;
   for(int i=0;i<7;i++){sample(0,0,32767,255);FleetQA::waitFrames(1);}
   check(w.deck==stop&&len(p-w.foot)>.045f&&M::pilot()==j,"guest can walk each room");
   ++rooms;
  }
  roundTrip(j,false);
  for(int i=0;i<120&&!M::nearWheel(j,w);i++)sample(0,0,32767);
  check(M::nearWheel(j,w),"reach wheel after reload");
  roomKey(0);sample(32768);
  check(G::driving(j)&&M::fleet.seat.walk.deck==1,"switch to P2 helm");
  auto& b=M::fleet.boats[j];
  V start=b.m.p,p=M::fleet.seat.walk.foot;
  for(int i=0;i<35;i++){
   keys['W']=i<7;sample(0,0,0,0,255);FleetQA::waitFrames(1);
  }
  keys['W']=false;
  check(len(start-b.m.p)>.065f&&len(p-M::fleet.seat.walk.foot)>.045f,
        "P2 drives while P1 walks");
  roundTrip(j,true);
  Menu::act(Menu::BOARD1);
  check(G::driving(j)&&M::fleet.seat.walk.deck==M::OnDeck::count,
        "P1 joins P2 bridge without displacing pilot");
  if(j==Thames::sailing){
   roomKey(0);
   occupiedHelm(j);
  }
 }
 check(models==15&&rooms==24,"all large vessels covered");
 logline("LONDON GUEST split saves=8 models=%u rooms=%d",models,rooms);
}
static void fallingJoin(){
 numEdits=0;clearWorld();tick();M::sync(simTick);
 int j=Thames::sailing;M::board(j);auto& b=M::fleet.boats[j];
 auto& host=M::fleet.seat.walk;
 host={1,{-15,M::Hull::deck[6]+3.4f,.48f},0,0};M::follow();
 V start=host.foot;
 check(M::cut(j,start-V{0,.06f,0},2.7f),"create drop for both walkers");
 sample(2);
 check(G::active()&&len(guest.eye-user.eye)<1.2f,"join over missing floor");
 for(int n=0;n<20;n++)sample();
 check(G::active()&&host.foot.y<start.y-.45f&&G::rider.walk.foot.y<start.y-.45f&&
       len(guest.eye-user.eye)<1.2f,"both walkers fall together");
 M::release();G::reset();user.mode=1;user.grounded=false;
 user.eye=b.m.p+M::Helm::right(b.m.dir)*24.f;user.eye.y=Swim::datum()+.31f;
 Swim::enter(0,{},0);sample(2);
 check(Swim::current(1,guest)&&len(guest.eye-user.eye)<1.2f,"join swimming host");
 V before=user.eye;sample(0,2);
 check(Swim::current(0,user)&&len(guest.eye-user.eye)<1.2f&&len(user.eye-before)>.5f,"join swimming guest");
 logline("LONDON GUEST join in air and water PASS");
}
static void run(){
 check(isTest&&!streetMode&&!merseyMode,"private London guest test");
 if(split)toggleSplit();
 Menu::open(Menu::NONE);numEdits=0;replay=false;clearWorld();
 memset(keys,0,sizeof keys);tick();M::sync(simTick);toggleSplit();
 int j=Thames::sailing;M::board(j);
 auto& b=M::fleet.boats[j];auto& w=G::rider.walk;
 sample(2);
 check(G::active()&&G::slot()==j&&w.deck==M::OnDeck::count&&M::pilot()==j,
       "D-pad down joins P1 on bridge");
 roomKey(1);
 check(w.deck==1&&!M::fleet.seat.walk.deck,"guest changes deck independently");
 V foot=w.foot,start=b.m.p;
 for(int i=0;i<21;i++){sample(0,0,i<8?32767:0,255);FleetQA::waitFrames(1);}
 logline("LONDON GUEST walk=%.3f ship=%.3f separation=%.3f",
         len(foot-w.foot),len(b.m.p-start),len(guest.eye-user.eye));
 check(len(foot-w.foot)>.15f&&len(b.m.p-start)>.35f&&M::throttle>.9f,
       "P1 driving and P2 walking together");
 check(len(guestView().eye-M::at(b,w.foot+V{0,1.61f,0}))<.001f&&len(guest.eye-user.eye)>10,
       "guest view stays on moving room");
 feedbackUntil=0;render(getCamera(),true,0,0);capture("bell-london-ship-guest.tga");SwapBuffers(dc);
 V deckEye=guest.eye;
 save();numEdits=0;clearWorld();replayStart(true,true);
 check(replay,"load split crew");
 for(int i=0;i<150&&replay;i++)FleetQA::waitFrames(1);
 check(!replay&&G::active()&&G::slot()==j&&w.deck==1&&M::pilot()==j&&
       len(deckEye-guest.eye)<.005f,"restore walking guest and driving host");
 int previous=Toy::selected=0;Toy::guestSelected=1;radius=1.8f;
 U count=b.damage.count;
 sample(0,0,0,0,255);FleetQA::waitFrames(3);
 check(b.damage.count>count&&Toy::selected==previous&&!M::fleet.seat.walk.deck,
       "guest trigger acts from own camera without changing pilot tool");
 sample(16384);
 check(w.deck==M::OnDeck::count,"guest bridge shortcut");
 for(int i=0;i<100&&!M::nearWheel(j,w);i++)sample(0,0,32767);
 check(M::nearWheel(j,w),"P2 reaches wheel");
 sample(32768);
 check(!G::driving(j)&&!M::fleet.seat.walk.deck,"P2 cannot displace P1");
 int kitBefore=kitTick06[0];
 roomKey(0,255);
 check(M::fleet.seat.walk.deck==1&&kitTick06[0]==kitBefore,
       "P1 steps away without using throttle as tool trigger");
 sample(32768);check(G::driving(j)&&M::fleet.seat.walk.deck==1,"P2 takes vacant wheel");
 sample(0,0,0,0,255);
 float power=0,turn=0;bool stop=false;G::command(j,power,turn,stop);
 check(power>.9f,"independent P2 drive input");
 G::reset();G::recover();check(G::driving(j),"restore P2 driving and P1 walking");
 roomKey(1);check(w.deck==1&&!G::driving(j),"P2 leaves helm");
 float base=w.foot.y;sample(128);check(w.deck==1,"P2 R3 stays put");
 sample(4096);for(int n=0;n<16;n++)sample();
 check(w.foot.y>base+.3f&&!M::OnDeck::motion[1].grounded,"independent guest jump");
 for(int n=0;n<35;n++)sample();
 check(M::OnDeck::motion[1].grounded&&w.deck,"guest lands");
 sample(34);check(!G::active()&&M::pilot()==j,"P2 leaves without ejecting P1");
 sample(2);check(G::active()&&w.deck==M::fleet.seat.walk.deck&&len(guest.eye-user.eye)>.5f,
                 "join P1 elsewhere aboard");
 sample(16384);
 check(w.deck==M::OnDeck::count,"P2 on separate upper deck");
 b.damage.depth=24;for(float& q:b.cabins.fill)q=1;G::advance();
 check(!G::active()&&Swim::current(1,guest)&&Swim::bath[1].submerged&&M::pilot()==j,
       "P2 flood handoff independent of P1");
 matrix();fallingJoin();logline("LONDON GUEST PASS");
}
}
