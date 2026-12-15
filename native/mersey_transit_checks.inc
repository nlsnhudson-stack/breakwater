// Private --haven-transit checks. Exercise the actual route functions,
// world queries, walking solver, train doors and player service controls.
namespace HavenTransitQA {
namespace Lines=HighStreet::Haven::Lines;
namespace Ride=Live::HavenLife;
using BellQA::check;
static void paths(){
 int points=0,landings=0;
 for(int route=7;route<Lines::trains;route++){
  int n=route==7?int(Lines::circuit):route==8?3840:Lines::central(route)?1812:1416;
  for(int j=0;j<=n;j++){
   V p=merseyOrigin+(route==7?Lines::ring(float(j)):Lines::point(route,j*float(Lines::stops(route)-1)/n));
   bool clear=true;
   query(p+V{0,1.75f,0},{1.49f,1.51f,1.49f},[&](int row){logline("RAIL clearance route=%d sample=%d row=%d owner=%d x=%.2f z=%.2f",route,j,row,boxes[row].group/100,p.x,p.z-merseyOrigin.z);clear=false;});
   check(clear,"rail corridor clearance");++points;
  }
  if(route==7)continue;
  for(int k=0;k<Lines::stops(route);k++)for(int door=0;door<6;door++){
   V foot;
   check(Ride::landing(route,k,door,foot),"platform level and clearance at every door");
   ++landings;
  }
 }
 for(int route=0;route<Lines::trains;route++){
  auto last=Lines::train(route,0);
  float peak=route<8?21:route==8?480.f/17:Lines::central(route)?906.f/36:1416.f/52;
  for(int j=1;j<=12400;j++){
   auto q=Lines::train(route,j*.05f);
   for(int car=-1;car<=1;car++){
    float x=car*16.25f;
    check(len(q.at(x)-last.at(x))<.05f*peak+.006f,"no train jumps at reversal or wrap");
    if(car)check(ab(len(q.at(x)-q.at())-16.25f)<.06f,"carriage spacing through curves and on grades");
   }
   if(q.open)check(len(q.at()-Lines::point(route,float(q.stop)))<.004f,"only open doors alongside a platform");
   last=q;
  }
 }
 logline("HAVEN rail checks routes=%d samples=%d platform_doors=%d continuity=620s",Lines::trains,points,landings);
}
static void sailing(){
 using namespace Actors::Passage;
 V previous[Lines::boats]={};
 float extent[Lines::boats]={},minGap=1000;
 for(int i=0;i<Lines::boats;i++){
  auto& b=boats[Lines::vessel(i)];
  for(U j=0;j<b.count;j++){
   auto& p=panels[b.first+j];V d={ab(p.p.x)+p.size.x*.5f,0,ab(p.p.z)+p.size.z*.5f};
   extent[i]=mx(extent[i],len(d));
  }
 }
 for(int t=0;t<=1800;t++){
  for(int i=0;i<Lines::boats;i++){
   auto q=Lines::ship(i,float(t));V p=q.p;
   check(!t||len(p-previous[i])<10.02f,"no ship jumps at turns or wrap");
   check(ab(len(q.dir)-1)<.001f,"ship heading");
   check((ab(p.x)+extent[i]<60&&p.z-extent[i]>2890&&p.z+extent[i]<3380)||p.z-extent[i]>3600,"hull entirely on navigable water");
   for(int j=0;j<i;j++)minGap=mn(minGap,len(p-previous[j])-extent[i]-extent[j]);
   previous[i]=p;
  }
 }
 check(minGap>22,"vessel separation including clearance between samples");
 logline("HAVEN ships=%d sampled_seconds=1800 minimum_hull_gap=%.2f",Lines::boats,minGap);
}
static void walk(){
 auto old=user;
 for(int i=-4;i<=4;i++){
  V entry=merseyOrigin+V{-309,1.746f,i*480.f+55};
  user={entry,0,0,0,0,1,true};
  for(int j=0;j<340;j++)travel(1.f/60,1,0,false,false);
  check(user.grounded&&ab(user.eye.y+4.878f)<.03f&&user.eye.z<entry.z-25,"walk down to platform");
  for(int j=0;j<340;j++)travel(1.f/60,-1,0,false,false);
  check(user.grounded&&len(user.eye-entry)<.03f,"walk back to pavement");
 }
 for(int i=9;i<Lines::trains;i++)for(int k=Lines::central(i)?1:0;k<Lines::stops(i);k++){
  V base=Ride::edge(i,k,52,5.23f);
  base.y=1.642f;V d=Ride::edge(i,k,51,5.23f)-base;
  user={base,atan2f(d.x,-d.z),0,0,0,1,true};
  for(int j=0;j<360;j++)travel(1.f/60,1,0,false,false);
  check(user.grounded&&ab(user.eye.y-9.582f)<.04f,"walk up to raised platform");
  for(int j=0;j<360;j++)travel(1.f/60,-1,0,false,false);
  check(user.grounded&&len(user.eye-base)<.03f,"walk down from raised platform");
 }
 for(int s=-1;s<=1;s+=2){
  user={merseyOrigin+V{-780.f+9*s,1.778f,452},0,0,0,0,1,true};
  for(int j=0;j<330;j++)travel(1.f/60,1,0,false,false);
  for(int j=0;j<26;j++)travel(1.f/60,0,-s,false,false);
  check(user.grounded&&ab(user.eye.y-2.331f)<.03f,"walk from concourse onto boarding strip");
 }
 logline("HAVEN underground entrances=9 elevated=8 central=2 walks=36");
 user=old;
}
static void rides(){
 auto old=user;int oldTick=simTick,journeys=0;
 auto key=[](){
  pressed['G']=true;bool ok=Ride::rideInput(1.f/60);pressed['G']=false;
  check(ok,"Kingshaven platform input");
 };
 for(int route=8;route<Lines::trains;route++)for(int k=0;k<Lines::stops(route);k++){
  Ride::reset();simTick=15*60;
  V foot;check(Ride::landing(route,k,2,foot),"boarding position");
  user={foot+V{0,1.692f,0},0,0,0,0,1,true};
  key();check(Ride::waiting==route&&!Ride::rider.route,"show departure time and offer wait skip");
  key();auto run=Ride::service(route);
  check(Ride::rider.route==route&&run.stop==k&&run.open>.72f,"board correct train");
  simTick+=10*60;key();check(Ride::rider.requested,"request next stop");
  simTick+=int((Lines::headway(route)-10)*60);
  Ride::rideTick();
  check(!Ride::rider.route&&user.grounded&&user.mode==1,"exit to next platform");
  check(Ride::landing(route,run.next,2,foot)&&len(user.eye-foot-V{0,1.692f,0})<.01f,"correct exit and destination");
  ++journeys;
 }
 Ride::reset();simTick=oldTick;user=old;
 logline("HAVEN board, request and alight journeys=%d",journeys);
}
static void verify(){paths();sailing();walk();rides();}
}
static void havenTransitChecks(){
 Menu::act(Menu::HAVEN);Menu::act(Menu::DAY);tick();Phys::blend=1;
 BellQA::check(merseyMode&&streetMode,"Kingshaven transit context");
 HavenTransitQA::verify();
 auto photo=[](V p,V q,const char* file,float fov=.48f){
  auto cam=look(merseyOrigin+p,merseyOrigin+q);cam.tanHalfY=fov;
  BellQA::frame(cam,file);
 };
 simTick=3*60;
 photo({-314,2.37f,62},{-309,1.96f,49},"metro-entrance");
 photo({-305.68f,-4.83f,42},{-301.78f,-5.04f,54},"metro-platform",.591f);
 photo({-771.8f,2.23f,447.4f},{-776.57f,1.92f,430},"central-train");
 simTick=int((HighStreet::Haven::Lines::across+52)*60/21);
 photo({1539,54,-1708},{1474,8,-1659},"ring-turn",.415f);
 simTick=71*60;
 auto ferry=HighStreet::Haven::Lines::ship(11,simTick/60.f);
 photo(ferry.p+V{23,12,38},ferry.p+V{0,2,0},"estuary",.344f);
 logline("HAVEN TRANSIT PASS");
}
