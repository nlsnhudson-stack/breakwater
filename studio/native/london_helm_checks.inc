// --test --london-helm. Drive real pad edges through inputSample06,
// keeping the moving ship simulation active throughout the approach.
namespace LondonHelmQA {
namespace M=Live::Marine;
namespace T=Live::Thames;
using BellQA::check;
static void button(int bit){
 pad=prior={};pad.buttons=bit;inputSample06(1.f/60);pad=prior={};
}
#include "hold_stair_checks.inc"
static void breaches(){
 int j=T::sailing;M::board(j);auto& b=M::fleet.boats[j];auto& w=M::fleet.seat.walk;
 b.damage={};b.cabins={};b.m.speed=b.m.sway=b.m.yaw=0;
 auto move=[](int n,bool forward){
  keys['W']=forward;for(int i=0;i<n;i++)button(0);keys['W']=false;
 };
 auto start=[&](int deck,V foot,float yaw){
  w={deck,foot,yaw,0};M::OnDeck::motion[0]={};M::follow();
 };
 // A real partition away from the opening door. Same inputs before and
 // after the cut, then walk back through the opening from the other side.
 float floor=M::Hull::deck[6];
 start(2,{1.55f,floor,0},1.57079633f);move(44,true);
 check(w.foot.z>2.2f&&w.foot.z<2.5f,"intact partition stops walker");
 check(M::cut(j,{1.55f,floor+1.f,2.72f},1.36f),"remove cabin partition");
 move(36,true);logline("DECK THROUGH z=%.3f y=%.3f",w.foot.z,w.foot.y);
 check(w.foot.z>3.f&&w.foot.y>=floor-.01f,"pass through human sized hole");
 w.yaw=-1.57079633f;move(62,true);
 check(w.foot.z<1.7f,"pass back through opened wall");

 start(1,{-16.8f,floor+3.4f,.48f},0);
 check(M::cut(j,{-15,floor+3.33f,.48f},1.45f),"cut through saloon deck");
 move(29,true);move(70,false);
 logline("DECK LOWER floor=%.3f landed=%.3f x=%.3f",floor,w.foot.y,w.foot.x);
 check(ab(w.foot.y-floor)<.06f&&M::OnDeck::motion[0].grounded&&ab(w.foot.x+15)<1.2f,"walk into hole and land below");
 move(12,true);check(w.foot.x> -14.5f,"walk on lower floor after fall");

 start(2,{2.22f,floor,8.7f},1.57079633f);
 check(M::cut(j,{2.22f,floor+1.f,11.8f},1.35f),"open outer plating");
 move(72,true);move(88,false);
 logline("DECK SEA active=%d mode=%d eye=%.3f swim=%d foot=%.3f",M::active(),user.mode,user.eye.y,Swim::current(0,user),w.foot.z);
 check(!M::active()&&Swim::current(0,user),"walk out of hull into water");
 // Lower the same opening until it is within jumping reach. Approach
 // from sea, with no button other than movement and the jump itself.
 b.m.p.y=Swim::datum();
 auto approach=[&](float height){
  M::release();Swim::reset();b.damage.depth=floor-height;
  user.mode=1;user.grounded=false;user.vy=0;user.pitch=0;
  user.eye=M::at(b,{2.22f,b.damage.depth+.31f,12.41f});
  V dir=-M::Helm::right(b.m.dir);user.yaw=atan2f(dir.x,-dir.z);
 };
 approach(.88f);
 for(int i=0;i<16;i++)travel(1.f/60,1,0,false,false);
 check(!M::active(),"high lip needs jump");
 for(int i=0;i<120&&!M::active();i++){
  V prev=user.eye;travel(1.f/60,i<36?1:0,0,false,!i);
  check(len(user.eye-prev)<.13f,"continuous stroke and landing through the cut");
 }
 logline("LANDING jump active=%d foot=%.3f %.3f %.3f",M::active(),w.foot.x,w.foot.y,w.foot.z);
 // First onto the cut edge of the plating, then down off it to the deck.
 check(M::pilot()==j&&w.deck&&w.foot.y>floor-.2f&&w.foot.y<floor+.3f&&w.foot.z>10.6f,"jump through side onto deck");
 move(24,true);logline("LANDING inboard foot=%.3f %.3f %.3f",w.foot.x,w.foot.y,w.foot.z);
 check(M::pilot()==j&&ab(w.foot.y-floor)<.06f&&w.foot.z<11.2f,"walk in off the cut edge");
 approach(.04f);
 for(int i=0;i<100&&!M::active();i++){
  // Keep swimming at the edge: letting go halfway up slips back in.
  travel(1.f/60,i<60?1:0,0,false,false);
  if(i%15==0){auto& s=Swim::bath[0];logline("WADE %d y=%.3f z=%.3f stance=%.3f",i,s.anchor.y,s.anchor.z,s.stance);}
 }
 logline("LANDING low active=%d foot=%.3f %.3f %.3f",M::active(),w.foot.x,w.foot.y,w.foot.z);
 check(M::pilot()==j&&w.deck&&w.foot.y>floor-.2f&&w.foot.y<floor+.3f&&w.foot.z>10.6f,"swim directly onto low deck");
 M::release();Swim::reset();b.damage.depth=0;
 for(int seat=0;seat<2;seat++){
  user.mode=1;user.grounded=false;user.vy=-2;
  user.eye=M::at(b,{2.22f,floor+1.708f,10.9f});
  // The last few centimetres of the fall take a few ticks.
  auto down=[&]{return seat?ShipGuest::rider.walk.deck>0:M::pilot()==j&&w.deck;};
  int ticks=0;while(ticks<6&&!down()){travel(1.f/60,0,0,false,false,seat);ticks++;}
  logline("LANDING fall seat=%d ticks=%d",seat,ticks);
  check(down(),"landing from above attaches at feet");
  M::release();ShipGuest::reset();
 }
 logline("LANDING PASS low edge, jump and both falling seats");
}
static void run(){
 check(isTest&&!streetMode&&!merseyMode,"private London helm test");
 if(split)toggleSplit();
 Menu::open(Menu::NONE);numEdits=0;replay=false;clearWorld();
 memset(keys,0,sizeof keys);pad=prior={};tick();M::sync(simTick);
 check(!M::startBridge(T::first-1)&&!M::startBridge(T::count),"invalid large ship slot");
 U models=0;
 for(int j=T::first;j<T::count;j++){
  auto& b=M::fleet.boats[j];
  int v=M::vessel(j),model=v-M::Kit::first;
  bool first=(models&(1u<<model))==0;
  models|=1u<<model;
  if(j<T::sailing){
   auto c=ThamesQA::sight(j);face(c.eye,c.eye+c.dir);button(32768);
   check(M::active()&&M::pilot()==j,"nearby pad boarding");
  }else check(M::startBridge(j),"start on moving bridge");
  auto& w=M::fleet.seat.walk;
  check(w.deck==M::OnDeck::count&&!M::byWheel(),"walkable landing outside wheel reach");
  button(32768);check(w.deck==M::OnDeck::count,"no remote helm at landing");
  button(128);check(w.deck==M::OnDeck::count,"R3 stays on bridge");
  FleetQA::press('G');check(w.deck==1,"keyboard room shortcut");
  button(32768);check(w.deck==1&&!M::byWheel(),"no helm from another room");
  button(16384);check(w.deck==M::OnDeck::count,"pad bridge shortcut");
  V start=w.foot;
  int steps=0;
  for(;steps<120&&!M::byWheel();steps++){
   pad.ly=32767;inputSample06(1.f/60);pad=prior={};FleetQA::waitFrames(1);
  }
  float moved=len(start-w.foot);
  logline("LONDON HELM j=%d model=%d steps=%d walked=%.3f foot=%.3f/%.3f/%.3f ready=%d",
          j,model,steps,moved,w.foot.x,w.foot.y,w.foot.z,M::byWheel());
  check(M::byWheel()&&steps>0&&moved>.24f,"wheel reached on foot");
  if(first){
   char name[50];sprintf(name,"london-helm-%d",model);
   BellQA::frame(getCamera(),name);
  }
  button(32768);
  check(M::active()&&M::pilot()==j&&!w.deck&&M::fleet.seat.inside&&!M::byWheel(),"pad takes helm");
  float yaw=b.m.yaw;
  keys['W']=keys['D']=true;inputSample06(1.f/60);FleetQA::waitFrames(36);
  keys['W']=keys['D']=false;inputSample06(1.f/60);
  check(ab(b.m.yaw-yaw)>.00001f&&b.m.speed>.01f,"accepted throttle and steering");
  button(32768);
  check(M::pilot()==j&&w.deck==M::OnDeck::count,"pad releases wheel onto deck");
  float startY=w.foot.y;button(4096);
  for(int i=0;i<16;i++)button(0);
  check(w.foot.y>startY+.3f&&!M::OnDeck::motion[0].grounded,"jump off deck");
  for(int i=0;i<35;i++)button(0);
  check(M::OnDeck::motion[0].grounded&&w.deck,"land on deck");
  // Break the usual bridge landing, then hold RT on the next frame.
  // Losing support must never turn the next tool input into throttle.
  V foot=w.foot;
  check(M::cut(j,M::Hull::place(b.damage,foot-V{0,.06f,0}),.96f),"remove bridge footing");
  pad={};pad.rt=255;inputSample06(1.f/60);pad=prior={};
  check(M::pilot()==j&&w.deck&&M::throttle==0,"RT after floor loss stays on foot");
  for(int i=0;i<16;i++)button(0);
  logline("DECK DROP j=%d start=%.3f now=%.3f xz=%.3f/%.3f",j,foot.y,w.foot.y,w.foot.x-foot.x,w.foot.z-foot.z);
  check(w.foot.y<foot.y-.3f&&ab(w.foot.x-foot.x)<.02f&&ab(w.foot.z-foot.z)<.02f,"fall in place through cut");
  float y=w.foot.y;button(128);
  check(M::pilot()==j&&w.deck&&w.foot.y<y,"R3 cannot teleport out of fall");
  pad.rt=255;inputSample06(1.f/60);pad=prior={};
  check(w.deck&&M::throttle==0,"repeat RT cannot engage helm");
  FleetQA::press('F');check(!M::active(),"leave wheel");
 }
 check(models==15,"both liners, cargo and trawler");
 stairs();breaches();
 logline("LONDON HELM PASS ships=%d models=%u",T::count-T::first,models);
}
}
