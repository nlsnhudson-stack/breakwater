// People in cars: who sits where, that a car's own people stay the same, that they
// get out after a crash, and pictures of several kinds. --map --map-seats
namespace CarPeopleQA {
static void run(){
 using namespace Live;namespace P=CarPeople;BellQA::mapStart();char name[60];clearWorld();visitStreet();consume();user.mode=0;
 const V home=user.eye;auto turn=[&](int n){for(int k=0;k<n;k++){user.mode=0;tick();eventCount=0;}};turn(60);
 int cars=0,empty=0,people=0;for(int j=0;j<Cars06::merseySlots;j++){auto& a=Actors::states[Actors::nRoad+j];if(a.hidden||!a.committed||Rail::mine(WorldTraffic::role[j])||Cars06::design(Actors::seeds[Actors::nRoad+j].kind)==Cars06::Caravan)continue;++cars;empty+=!(P::rider[j].in&1);people+=__builtin_popcount(P::rider[j].in);}
 logline("SEATS cars=%d without a driver=%d people=%d",cars,empty,people);if(!cars||empty)fail("A moving car without a driver");
 // One of each kind, as it is found in traffic.
 bool had[Cars06::merseyModels]={};int shots=0,best=-1;
 for(int j=0;j<Cars06::merseySlots;j++){const int i=Actors::nRoad+j;auto& a=Actors::states[i];if(a.hidden||!a.committed||Rail::mine(WorldTraffic::role[j]))continue;const int d=Cars06::design(Actors::seeds[i].kind);if(had[d])continue;had[d]=true;++shots;
  user.eye=a.p+V{0,3,0};turn(3);if(a.hidden||!a.committed)continue;Phys::blend=1;const auto& t=Coach::Street::plan(Actors::seeds[i].kind);const V f=a.dir*float(a.sign),r={-f.z,0,f.x};const float y=Coach::Street::eyeY(t);const V at=a.p+f*t.seat+V{0,y-.1f,0};
  const bool big=Cars06::bus(Actors::seeds[i].kind);user.eye=at+f*3+r*2;camera=look(at+f*(big?6.f:3.1f)+r*(big?4.f:2.0f)+V{0,.35f,0},at);sprintf(name,"seat-%d",d);BellQA::frame(camera,name);
  camera=look(at+r*(big?5.f:2.6f)+V{0,.15f,0},at);sprintf(name,"side-%d",d);BellQA::frame(camera,name);
  logline("SEATS design=%d drawn=%d in=%x",d,P::shown,P::rider[j].in);if(!P::shown)fail("Nobody drawn in a car close by");if(best<0&&d==Cars06::Saloon)best=j;}
 logline("SEATS kinds=%d",shots);
 if(best>=0){ // hit it, and they get out
  const int i=Actors::nRoad+best;auto& a=Actors::states[i];user.eye=a.p+V{0,3,6};turn(5);const int in=__builtin_popcount(P::rider[best].in),was=P::left_;execute({simTick,-100-i,{1.9f,.7f,0},a.dir,2.2f},true);turn(12);
  camera=look(a.p+a.dir*3.5f+V{-a.dir.z*2.4f,1.6f,a.dir.x*2.4f},a.p+V{0,.9f,0});BellQA::frame(camera,"seat-hit");turn(60*8);camera=look(a.p+a.dir*6.f+V{-a.dir.z*5.f,2.6f,a.dir.x*5.f},a.p+V{0,.9f,0});BellQA::frame(camera,"seat-out");
  logline("SEATS crash in=%d got out=%d left=%d",in,P::left_-was,__builtin_popcount(P::rider[best].in));if(P::left_==was)fail("Nobody got out of a car that was hit");
 }
 // The player at the wheel, from behind.
 static const int mine[]={1,25,27};for(int c:mine){clearWorld();visitStreet();consume();user.mode=0;user.eye=home;if(!WorldTraffic::bring(c))fail("Room");StreetMotor::board(c);third06[0]=true;for(int k=0;k<30;k++){tick();eventCount=0;}const V f=forward(user.yaw);camera=look(user.eye+f*3.2f+V{-f.z*2.2f,.7f,f.x*2.2f},user.eye+V{0,0,0});render(camera,false,0,0);targets();sprintf(name,"bell-wheel-%d.tga",c);capture(name);SwapBuffers(dc);}
 logline("MAP SEATS PASS");
}
}
