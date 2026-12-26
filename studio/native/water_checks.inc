// Checks of getting wet on a map: swimming, a car driven into deep water,
// steering and walking about each new ship, and saving a holed ship.
namespace WaterQA {
namespace M=Live::Marine;
namespace Swim=Live::Swim;
using BellQA::check;
static int failed;
static void test(bool ok,const char* what){failed+=!ok;logline("MAPWATER %s %s",ok?"PASS":"FAIL",what);}
static void steps(int n,float fwd=0,float side=0,bool jump=false){for(int i=0;i<n;i++){travel(1.f/60,fwd,side,false,jump&&!i);tick();eventCount=0;}}
// Open water this deep all round, nearest the start and clear of ships.
static bool deep(V& out,float room,float least){
 for(float r=20;r<4200;r+=20)for(int k=0,n=8+int(r/16);k<n;k++){
  const float a=k*6.2831853f/n;V p=streetOrigin+World::head.start+V{r*sinf(a),0,r*cosf(a)};p.y=Swim::datum();
  bool ok=true;for(int q=0;ok&&q<9;q++)ok=World::depthAt(p+V{room*float(q%3-1),0,room*float(q/3-1)})>=least;
  for(int j=0;ok&&j<M::total();j++)ok=len(M::fleet.boats[j].m.p-p)>M::Kit::length[M::type(j)]+room+60;
  if(ok&&Swim::water(p)){out=p;return true;}
 }
 return false;
}
static void swimming(){
 V p;if(!deep(p,14,4)){test(false,"open water to swim in");return;}
 M::release();Swim::reset();user={};user.mode=1;user.eye=p+V{0,6,0};lastFallEye06[0]=user.eye;fallMotion06[0]={};
 steps(240);test(Swim::current(0,user)&&ab(user.eye.y-Swim::datum())<1.f,"a fall into the river ends in a swim");
 V a=user.eye;steps(300,1);V d=user.eye-a;d.y=0;logline("MAPWATER swam %.1f m in 5 s, eye %.2f over the water",len(d),user.eye.y-Swim::datum());
 test(len(d)>4&&len(d)<20,"swimming forward");test(user.eye.y>Swim::datum()-.4f,"the head stays up");
 // Make for the nearest edge and keep going.
 float best=150,aim=0;for(int k=0;k<64;k++){float q=k*.0981748f;for(float r=4;r<best;r+=2)if(!Swim::region(user.eye+forward(q)*r)){best=r;aim=q;break;}}
 user.yaw=aim;user.pitch=0;int k=0;
 {V q=user.eye-streetOrigin,d=forward(aim);logline("MAPWATER from %.1f/%.1f heading %.2f/%.2f",q.x,q.z,d.x,d.z);for(float r=0;r<best+14;r+=.5f){V e=user.eye+d*r;const bool in=overlap(e,{.23f,.23f,.23f});static bool was;if(in!=was)logline("MAPWATER  %.1f m on: solid=%d depth=%.2f top=%.2f",r,int(in),World::depthAt(e),level({e.x,Swim::datum()+6.6f,e.z},7.f));was=in;}}
for(;k<60*120&&Swim::current(0,user);k++)steps(1,1,0,k%50==0);
 for(int i=0;i<60;i++)steps(1,1);logline("MAPWATER bank %.0f m away, out=%d after %.0f s, y %.2f",best,int(!Swim::current(0,user)),k/60.f,user.eye.y);
 // A quay needs its ladder or steps; a bank must let you out. Either way nobody goes through it.
 if(Swim::current(0,user)){V q=user.eye-streetOrigin,d=forward(aim);logline("MAPWATER held at %.1f/%.1f aim %.2f,%.2f depth %.2f climbing=%d",q.x,q.z,d.x,d.z,World::depthAt(user.eye),int(Swim::bath[0].climbing));
  for(float r=0;r<4;r+=.25f){V e=user.eye+d*r;logline("MAPWATER  %.2f on: solid=%d top=%.2f",r,int(overlap(e,{.23f,.23f,.23f})),level({e.x,Swim::datum()+6.6f,e.z},7.f));}}
 test(!Swim::current(0,user)&&user.grounded&&user.eye.y>Swim::datum()+1&&user.eye.y<Swim::datum()+9,"you can climb out at the edge of the river");
}
static void driving(){
 V p;if(!deep(p,14,4)){test(false,"open water for a car");return;}
 numEdits=0;replay=false;clearWorld();visitStreet();consume();user.mode=0;user.eye=streetOrigin+World::head.start+V{0,1.7f,0};user.yaw=0;
 int slot=-1;for(int c=0;c<Cars06::offered&&slot<0;c++)if(Cars06::known[c]&&WorldTraffic::bring(c))slot=c;
 if(slot<0){test(false,"a car to drive");return;}
 StreetMotor::board(slot);user.eye=p+V{0,3,0};user.v=12;user.vy=0;user.grounded=false;lastFallEye06[0]=user.eye;
 float low=1e9f;for(int i=0;i<360;i++){steps(1,1);low=mn(low,user.eye.y);}
 const float depth=Swim::datum()-user.eye.y;V a=user.eye;steps(240,1);V d=user.eye-a;d.y=0;
 logline("MAPWATER car mode=%d eye %.1f m under, bed %.1f, drove %.1f m in 4 s on the bottom",user.mode,depth,World::depthAt(p),len(d));
 test(user.mode!=2||depth>0,"a car goes under in deep water");test(depth<World::depthAt(p)+1.5f,"it stops at the river bed");test(user.mode!=2||len(d)<3,"a drowned engine does not drive on");
 if(user.mode==2)streetVehicleToggle();logline("MAPWATER out of the car mode=%d eye %.1f under",user.mode,Swim::datum()-user.eye.y);
 test(user.mode==1,"you can get out of a sunk car");
 for(int i=0;i<900;i++)steps(1,0,0,i%30==0);
 test(user.mode==1&&Swim::current(0,user)&&user.eye.y>Swim::datum()-.5f,"and swim up to the air");logline("MAPWATER after 15 s eye %.2f",user.eye.y-Swim::datum());
}
// A standing car pushed into the river goes to the bottom too.
static void shoved(){
 V p;if(!deep(p,14,4))return;numEdits=0;replay=false;clearWorld();visitStreet();consume();user.mode=0;user.eye=streetOrigin+World::head.start+V{0,1.7f,0};user.yaw=0;
 int slot=-1;for(int c=0;c<Cars06::offered&&slot<0;c++)if(Cars06::known[c]&&WorldTraffic::bring(c))slot=c;if(slot<0)return;
 auto& a=Actors::states[Actors::nRoad+slot];a.p={p.x,streetOrigin.y,p.z};a.speed=6;user.eye=p+V{0,9,14};for(int i=0;i<600;i++){tick();eventCount=0;}
 logline("MAPWATER pushed in: %.2f m under after 10 s, depth %.2f, hidden=%d",Swim::datum()-a.p.y,World::depthAt(a.p),int(a.hidden));test(a.hidden||a.p.y<Swim::datum()-1.5f,"a car pushed into the river sinks");
}
// Every ship moored on the map must be able to leave under its own power.
static void berths(){
 int stuck=0,n=0;for(int j=0;j<M::total();j++){auto& b=M::fleet.boats[j];if(World::ships[j].route>=0)continue;++n;float best=0;
  for(int way=1;way>=-1;way-=2){numEdits=0;clearWorld();M::release();user={};user.mode=0;user.eye=b.m.p+V{0,8,0};M::sync(simTick);M::board(j);V a=b.m.p;for(int i=0;i<60*6&&M::active();i++){keys[way>0?'W':'S']=true;M::controls(1.f/60);keys['W']=keys['S']=false;tick();consume();eventCount=0;}best=mx(best,len(b.m.p-a));if(best>1.5f)break;}
  if(best<=1.5f){++stuck;{numEdits=0;clearWorld();M::release();M::sync(simTick);M::Helm::Contact c;for(int way=-1;way<2;way++){const bool hit=M::Helm::blocked(b.m.p+b.m.dir*(way*.4f),b.m.dir,M::vessel(j),c,b.m.dir*(way*.4f));V at=M::at(b,c.local)-streetOrigin;logline("MAPWATER  way %d hit=%d at ship %.1f/%.1f/%.1f map %.1f/%.1f/%.1f normal %.1f/%.1f",way,int(hit),c.local.x,c.local.y,c.local.z,at.x,at.y,at.z,c.normal.x,c.normal.z);}}const int t=M::type(j);V q=b.m.p-streetOrigin;V f=b.m.dir,r=M::Helm::right(f);float L=M::Kit::length[t],w=M::Kit::beam[t];logline("MAPWATER stuck %s at %.0f/%.0f moved %.2f draught %.1f+.3, depth mid %.1f ends %.1f %.1f sides %.1f %.1f",M::names[t],q.x,q.z,best,M::Helm::hulls[t].draft,World::depthAt(b.m.p),World::depthAt(b.m.p+f*L),World::depthAt(b.m.p-f*L),World::depthAt(b.m.p+r*w),World::depthAt(b.m.p-r*w));}}
 logline("MAPWATER moored ships %d, stuck %d",n,stuck);test(!stuck,"every moored ship can leave");M::release();
}
static void ships(){
 bool seen[64]={};numEdits=0;replay=false;clearWorld();
 for(int j=0;j<M::total();j++){
  const int v=M::vessel(j);if(!M::Kit::own(v)||seen[v&63])continue;seen[v&63]=true;const int t=M::type(j);auto& b=M::fleet.boats[j];char what[120];
  M::release();user={};user.mode=0;user.eye=b.m.p+V{0,8,0};M::sync(simTick);
  if(M::ocean(j)&&M::Kit::length[t]>6){
   const bool on=M::startBridge(j);sprintf(what,"the bridge of the %s can be reached",M::names[t]);test(on,what);
   if(on){
    auto& w=M::fleet.seat.walk;V a=w.foot;float far=0;
    for(int turn=0;turn<4;turn++){for(int i=0;i<70;i++){keys['W']=true;M::controls(1.f/60);keys['W']=false;tick();consume();eventCount=0;if(M::active())far=mx(far,len(w.foot-a));}w.yaw+=1.5708f;}
    logline("MAPWATER %s walk deck=%d %.2f/%.2f/%.2f went %.2f m, still aboard=%d",M::names[t],w.deck,w.foot.x,w.foot.y,w.foot.z,far,int(M::active()));
    sprintf(what,"walking about the bridge of the %s",M::names[t]);test(M::active()&&far>.6f,what);
   }
  }
  M::release();user.mode=0;M::board(j);sprintf(what,"the wheel of the %s can be taken",M::names[t]);test(M::active()&&M::pilot()==j,what);if(!M::active())continue;
  // Out in open water, along the clearest line.
  V p;if(deep(p,mx(60.f,M::Kit::length[t]*1.1f+10),M::Helm::hulls[t].draft+1)){float best=0;for(int k=0;k<24;k++){V d=forward(k*.2618f);float r=0;while(r<700&&World::depthAt(p+d*r)>M::Helm::hulls[t].draft+1)r+=10;if(r>best){best=r;b.m.dir=d;}}b.m.p=p;b.m.speed=b.m.sway=b.m.yaw=0;b.freeHull=1;M::follow();}else logline("MAPWATER no open water for the %s",M::names[t]);
  V a=b.m.p,f=b.m.dir;float fast=0,turned=0;int held=0;
  for(int i=0;i<60*24;i++){keys['W']=true;keys['D']=i>60*8;held+=M::controls(1.f/60);keys['W']=keys['D']=false;tick();consume();eventCount=0;fast=mx(fast,ab(b.m.speed));turned=mx(turned,ab(atan2f(cross(f,b.m.dir).y,dot(f,b.m.dir))));if(!M::active())break;}
  logline("MAPWATER %s steered %.1f s: %.1f m/s, went %.0f m, turned %.2f rad, afloat y %.2f",M::names[t],held/60.f,fast,len(b.m.p-a),turned,b.m.p.y-Swim::datum());
  sprintf(what,"the %s answers its throttle and wheel",M::names[t]);test(M::active()&&fast>.5f&&turned>.01f,what);
  M::release();
 }
}
static void saving(){
 numEdits=0;replay=false;clearWorld();visitStreet();consume();M::sync(simTick);
 int j=-1;for(int k=0;k<M::total()&&j<0;k++)if(M::Kit::own(M::vessel(k))&&M::ocean(k))j=k;
 if(j<0){test(false,"a new ship to save");return;}
 auto& b=M::fleet.boats[j];auto& s=M::Kit::design(M::vessel(j));const float L=s.head->half;V q={0,-1.5f,0};q.z=s.breadth(q.x,q.y);
 test(M::cut(j,q,clamp(L*.03f,.5f,3.f)),"a hole in a new ship");for(int i=0;i<60*40;i++){tick();eventCount=0;}
 V at=streetOrigin+World::head.start;execute({simTick,0,at+V{0,.1f,3},{0,-1,0},.8f},true);for(int i=0;i<240;i++){tick();eventCount=0;}
 user.mode=1;V me=user.eye;const int cuts=b.damage.count,edits=numEdits;const float deepIn=b.damage.depth,list=b.damage.list,flood=Actors::Hull::flood(b.damage,M::type(j));V p=b.m.p;
 save();test(Save06::verify("native-check.bin",false),"the save file is whole");
 numEdits=0;replay=false;clearWorld();M::sync(simTick);test(!b.damage.count,"a fresh world has sound ships");
 replayStart(true,true);test(replay,"the save opens");int k=0;for(;k<40000&&replay;k++){tick();eventCount=0;}M::sync(simTick);
 logline("MAPWATER saved ship %d cuts %d/%d depth %.2f/%.2f list %.3f/%.3f flood %.3f/%.3f moved %.2f, edits %d/%d, player %.2f m off, %d ticks",j,cuts,int(b.damage.count),deepIn,b.damage.depth,list,b.damage.list,flood,Actors::Hull::flood(b.damage,M::type(j)),len(b.m.p-p),edits,numEdits,len(user.eye-me),k);
 test(!replay&&numEdits==edits,"every change to the town comes back");test(b.damage.count==cuts&&ab(b.damage.depth-deepIn)<.3f&&ab(b.damage.list-list)<.03f,"the holed ship comes back as it was");
 test(len(b.m.p-p)<3,"and where it was");test(len(user.eye-me)<1,"the player comes back where they stood");
}
static void all(){
 BellQA::mapStart();check(World::wet,"This map has no water");failed=0;swimming();driving();shoved();berths();ships();saving();
 logline("MAPWATER done, %d wrong",failed);if(failed)fail("Water checks");
}
}
