// --test --london-helm. Drive real pad edges through inputSample06,
// keeping the moving ship simulation active throughout the approach.
namespace LondonHelmQA {
namespace M=Live::Marine;
namespace T=Live::Thames;
using BellQA::check;
static void button(int bit){
 pad=prior={};pad.buttons=bit;inputSample06(1.f/60);pad=prior={};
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
  button(128);check(w.deck==1,"bridge cycles to first room");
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
  button(4096);
  for(int i=0;i<16;i++)button(0);
  check(M::OnDeck::jumps[0].height>.3f&&len(user.eye-M::at(b,w.foot))>1.91f,"jump off deck");
  for(int i=0;i<35;i++)button(0);
  check(!M::OnDeck::jumps[0].height&&w.deck,"land on deck");
  // Break the usual bridge landing, then hold RT on the next frame.
  // Losing support must never turn the next tool input into throttle.
  V foot=w.foot;
  check(M::cut(j,M::Hull::place(b.damage,foot-V{0,.06f,0}),.96f),"remove bridge footing");
  pad={};pad.rt=255;inputSample06(1.f/60);pad=prior={};
  check(M::pilot()==j&&w.deck&&M::throttle==0,"RT after floor loss stays on foot");
  check(M::OnDeck::standing(v,b.damage,w.foot),"regain real support");
  button(128);
  check(M::pilot()==j&&w.deck,"still able to leave bridge");
  pad.rt=255;inputSample06(1.f/60);pad=prior={};
  check(w.deck&&M::throttle==0,"repeat RT cannot engage helm");
  FleetQA::press('F');check(!M::active(),"leave wheel");
 }
 check(models==15,"both liners, cargo and trawler");
 logline("LONDON HELM PASS ships=%d models=%u",T::count-T::first,models);
}
}
