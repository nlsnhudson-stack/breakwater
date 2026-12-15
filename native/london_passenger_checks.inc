// --test --london-passengers. Use real moving and moored vessels, the
// normal G / R3 room controls, a shell breach and a second, local deck cut.
namespace PassengerQA {
namespace L=Live::LondonPassengers;
namespace M=Live::Marine;
namespace T=Live::Thames;
namespace H=Actors::Hull;
using BellQA::check;
using FleetQA::waitFrames;
static int inspect(int j){
 auto& g=L::groups[j];auto& b=M::fleet.boats[j];
 int people=0;
 for(int k=0;k<g.count;k++){
  auto& a=g.floors[k];
  for(int i=0;i<a.count;i++){
   auto& p=a.people[i];if(!p.alive)continue;
   check(M::OnDeck::standing(M::vessel(j),b.damage,p.foot),"passenger has clear, supported feet");
   V q=M::relative(b,M::at(b,p.foot)-b.m.p);
   check(len(H::Frame(b.damage,p.foot.x).from(q)-p.foot)<.003f,"passenger follows moving ship");
   people++;
  }
 }
 return people;
}
static void run(){
 check(!streetMode&&!merseyMode&&!skiptonMode,"London fleet");
 Menu::open(Menu::NONE);numEdits=0;replay=false;clearWorld();tick();M::sync(simTick);
 for(int t=2;t<6;t++){
  int id=M::select(t);check(id>=0,"river vessel exists");
  M::board(id);tick();
  logline("PASSENGERS river type=%d id=%d count=%d",t,id,inspect(id));
 }
 clearWorld();tick();
 for(int j=T::first;j<=T::sailing;j++){
  M::board(j);tick();
  auto& g=L::groups[j];int rooms=0;
  for(int k=0;k<M::OnDeck::count;k++){
   FleetQA::press('G');
   check(M::pilot()==j&&M::fleet.seat.walk.deck==k+1,"player enters crewed room");
   if(g.floors[k].count)++rooms;
   if(j==T::sailing&&!k)BellQA::frame(M::view(),"london-passenger-saloon");
   if(opt("--passenger-rooms")){
    char label[64];sprintf(label,"london-passenger-%d-%d",j,k+1);
    BellQA::frame(M::view(),label);
   }
  }
  int population=inspect(j);
  logline("PASSENGERS slot=%d rooms=%d people=%d byRoom=%d,%d,%d,%d,%d,%d",j,rooms,population,
    g.floors[0].count,g.floors[1].count,g.floors[2].count,g.floors[3].count,g.floors[4].count,g.floors[5].count);
  check(rooms==M::OnDeck::count&&population>=6&&!g.alarm,"crew on all accessible decks");
 }
 int j=T::sailing,v=M::vessel(j);auto& b=M::fleet.boats[j];auto& g=L::groups[j];
 M::board(j);FleetQA::press('G');
 V start=b.m.p;waitFrames(60);
 check(len(b.m.p-start)>1&&g.floors[0].count&&inspect(j)>6,"passengers travelling in liner");
 float before[6][4]={};int walkers=0;
 for(int k=0;k<g.count;k++)for(int i=0;i<g.floors[k].count;i++){
  auto& p=g.floors[k].people[i];before[k][i]=p.travel;if(p.travel>.5f)++walkers;
 }
 check(walkers>1,"ambient walking before incident");
 V from={1,-.23f,14},normal;float range=14;
 check(H::probe(b.damage,v,from,{0,0,-1},range,normal)&&M::cut(j,from-V{0,0,range},2.8f),"open liner shell");
 for(int t=0;t<60;t++){tick();if(t%8==0)inspect(j);}
 check(H::flood(b.damage)>0&&g.alarm,"flood response");
 BellQA::frame(M::view(),"london-passenger-alarm");
 int runners=0;float fastest=0;
 for(int k=0;k<g.count;k++)for(int i=0;i<g.floors[k].count;i++){
  auto& p=g.floors[k].people[i];float moved=p.travel-before[k][i];
  if(moved>1.8f)++runners;
  fastest=mx(fastest,moved);
 }
 logline("PASSENGERS flood=%.7f walking=%d running=%d fastest=%.2f",H::flood(b.damage),walkers,runners,fastest);
 check(runners>=3&&fastest>2.3f&&fastest<=3.5f,"real evacuation speed");
 auto& feet=g.floors[0].people[0];V target=H::place(b.damage,feet.foot);
 check(feet.alive&&M::cut(j,target,.86f),"damage occupied deck");
 tick();check(!feet.alive&&inspect(j)>0,"no walking across missing floor");
 L::reset();check(!g.count,"clear volatile walkers");
 tick();check(g.alarm&&inspect(j)>0,"repopulate surviving panels while flooded");
 logline("LONDON PASSENGERS PASS");
}
}
