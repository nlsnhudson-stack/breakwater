// Whatever moves must go by evenly between the steps, and be put back after.
namespace BetweenQA {
using namespace Live;
static void run(){
 BellQA::mapStart();int bad=0;user.mode=0;const V o=streetOrigin;
 // A plane under way, seen at a quarter of a step at a time.
 Flight::launch06(0,2,false);auto& a=Flight::plane;a.p=o+V{0,300,0};a.yaw=.4f;a.pitch=a.bank=0;a.v=forward(.4f)*180.f;a.gear=a.gearDown=0;a.throttle=.8f;
 auto view=[&](const char* name,auto place){
  float least=1e9f,most=0,off=0;V last{};bool first=true;V real_;
  for(int k=0;k<60;k++){tick();eventCount=0;for(int q=1;q<=4;q++){Phys::blend=q*.25f;const V was=place();Between::enter();const V p=place();Between::leave();real_=place();off=mx(off,len(real_-was));if(k>1||(k&&q>1)){const float d=len(p-last);if(!first){least=mn(least,d);most=mx(most,d);}}last=p;first=k<1;}}
  const bool ok=off<1e-6f&&most>0&&least>.6f*most;bad+=!ok;logline("BETWEEN %s: each quarter step goes %.3f to %.3f m, put back within %.6f %s",name,least,most,off,ok?"PASS":"FAIL");
 };
 view("plane",[&]{return a.p;});view("pilot's eye",[&]{return getCamera().eye;});
 clearWorld();user.mode=0;user.eye=Rail::at(Rail::lineOf(0),1500)+V{0,6,0};int best=-1;static V was[Cars06::merseySlots];
 for(int k=0;k<3600&&best<0;k++){for(int s=0;s<Cars06::merseySlots;s++)was[s]=Actors::states[Actors::nRoad+s].p;tick();eventCount=0;if(k%30)continue;
  for(int s=0;s<Cars06::merseySlots;s++){auto& c=Actors::states[Actors::nRoad+s];const float d=len(c.p-was[s]);if(!c.hidden&&Rail::mine(WorldTraffic::role[s])&&d>.1f&&d<2){best=s;break;}}}
 if(best>=0)view("train",[&]{return Actors::states[Actors::nRoad+best].p;});else logline("BETWEEN no train was moving nearby");
 int boat=-1;for(int j=0;j<Marine::total()&&boat<0;j++)if(ab(Marine::fleet.boats[j].m.speed)>2)boat=j;
 if(boat>=0)view("boat",[&]{return Marine::fleet.boats[boat].m.p;});else logline("BETWEEN no boat was moving");
 logline("BETWEEN %s bad=%d",bad?"FAIL":"PASS",bad);
}
}
