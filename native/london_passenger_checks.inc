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
static void buoyancy(int j){
 auto& b=M::fleet.boats[j];auto& g=L::groups[j];
 b.m.speed=b.m.sway=b.m.yaw=0;b.m.p.y=Swim::datum();
 b.damage.depth=24;for(float& q:b.cabins.fill)q=1;b.damage.list=b.damage.trim=0;
 auto& p=g.floors[5].people[0];p.foot=M::OnDeck::stops[3][5].foot;
 p.dir={1,0,0};p.alive=true;
 check(b.damage.count&&!H::sunk(b.damage),"flooded bridge test hull");
 L::step();check(p.body.wet&&!p.alive&&!p.moving,"first water contact ends walking");
 for(int t=0;t<148;t++)L::drift(p,j);
 auto& w=p.body;
 float ceiling=Swim::datum()-b.damage.depth+21.34f-H::drop(M::type(j));
 logline("PASSENGERS ceiling=%.3f body=%.3f tilt=%.3f",ceiling,w.centre.y,w.tilt);
 check(w.centre.y<ceiling-.18f&&w.centre.y>ceiling-.38f&&!w.free,"solid overhead traps floating body");
 BellQA::frame(look(w.centre+M::xyz(b,{.6f,-.89f,-2.6f}),w.centre),"london-passenger-ceiling");
 b.damage.gone=1;b.damage.engine=1;
 check(M::wreck(j),"retained wreck");
 b.damage.depth+=.18f;
 L::drift(p,j);check(w.centre.y<ceiling-.35f,"sinking ceiling carries trapped body");
 V opening=w.anchor;opening.y=21.4f-H::drop(M::type(j));
 check(M::cut(j,H::place(b.damage,opening),2.6f),"open ceiling on settled wreck");
 for(int t=0;t<315;t++){
  if(t<60)b.damage.depth+=.040f;
  L::drift(p,j);
 }
 logline("PASSENGERS water=%.3f body=%.3f tilt=%.3f",Swim::datum(),w.centre.y,w.tilt);
 check(ab(w.centre.y-Swim::datum())<.17f&&w.tilt>1.5f,"body floats out and settles at surface");
 L::step();BellQA::frame(look(w.centre+M::xyz(b,{1.2f,1.85f,2.36f}),w.centre),"london-passenger-surface");
 // Compare identical wash against the intact side and a window opening.
 L::Person swept={};swept.dir={1,0,0};swept.foot={36.68f,18.95f-H::drop(M::type(j)),6.65f};
 L::beginBody(swept,b,true);
 auto& side=swept.body;side.tilt=1.57079633f;
 V wash=M::xyz(b,{0,0,2.5f});side.flow=wash;
 for(int t=0;t<66;t++)L::drift(swept,j);
 float stopped=side.anchor.z;
 logline("PASSENGERS wall stop=%.3f y=%.3f",stopped,side.anchor.y);
 check(stopped>7.1f&&stopped<7.94f,"intact wall stops drifting body");
 V breach=side.anchor;breach.z=8.01f;
 check(M::cut(j,H::place(b.damage,breach),2.8f),"open side of wreck");
 side.flow=wash;
 for(int t=0;t<72;t++)L::drift(swept,j);
 logline("PASSENGERS wall open=%.3f y=%.3f",side.anchor.z,side.anchor.y);
 check(side.anchor.z>8.3f,"same wash carries body through opening");
 // A knocked-down walker uses its normal persistent State at the river.
 auto& a=Actors::states[Actors::nFleet];auto prior=a;
 a={};a.p=b.m.p;a.dir={1,0,0};a.sign=1;
 check(Actors::Casualties::hit(a,a.p,{2,0,0},6,Actors::Casualties::Debris)&&
       !Actors::Casualties::dead(a),"non-fatal knockdown");
 a.dwell=-2;tick();check(Actors::Casualties::dead(a),"water contact is fatal for pedestrian");
 waitFrames(60);
 check(Actors::Casualties::valid(a)&&ab(a.p.y-Swim::datum()+.18f)<.12f,"pedestrian body rests on water");
 a=prior;
}
static void guestSpace(int j){
 clearWorld();tick();M::board(j);
 if(!split)toggleSplit();
 check(ShipGuest::join(1)&&ShipGuest::active(),"guest aboard bridge");
 auto* w=ShipGuest::deckWalker(j);
 check(w&&w->deck==M::OnDeck::count&&!ShipGuest::deckWalker(j-1),"guest belongs to one ship");
 L::reset();L::step();
 auto& deck=L::groups[j].floors[w->deck-1];
 // P1 is at the helm. P2 alone occupies the bridge landing.
 check(!M::fleet.seat.walk.deck&&L::Visitors(j).blocks(w->foot,.55f)&&
       !L::Visitors(j-1).blocks(w->foot,.55f),"guest clearance stays ship-local");
 for(int i=0;i<deck.count;i++)check(len(deck.people[i].foot-w->foot)>.73f,"no spawn on guest");
 // Give a passenger an old route through the newly occupied landing.
 L::Deck test=deck;test.count=0;
 int centre=test.index(w->foot),offset=0;
 int steps[]={1,-1,L::side,-L::side};
 for(int step:steps)if(test.open(centre+step)&&test.open(centre+2*step)){offset=step;break;}
 check(offset!=0,"supported approach to guest");
 L::Person p={};p.alive=true;p.foot=test.point(centre+2*offset);
 p.dir=norm(w->foot-p.foot);p.n=1;p.route[0]=centre+offset;
 L::walk(test,p,M::fleet.boats[j].damage,false,j);
 check(!p.moving&&!p.n&&p.wait>0,"stale route stops before guest");
 check(!L::Visitors(j).blocks(test.point(centre+3*offset),1.f,&p),"passenger may step away");
 toggleSplit();
}
static void run(){
 check(!streetMode&&!merseyMode&&!skiptonMode,"London fleet");
 Menu::open(Menu::NONE);numEdits=0;replay=false;clearWorld();tick();M::sync(simTick);
 for(int t=2;t<6;t++){
  int id=M::select(t);check(id>=0,"river vessel exists");
  M::board(id);tick();
  logline("PASSENGERS river type=%d id=%d count=%d",t,id,inspect(id));
  check(inspect(id)>0,"river passenger or working crew");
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
  if(M::type(j)==6)check(population>=95,"liner passenger complement");
  check(rooms==M::OnDeck::count&&population>=6&&!g.alarm,"crew on all accessible decks");
 }
 int j=T::sailing,v=M::vessel(j);auto& b=M::fleet.boats[j];auto& g=L::groups[j];
 M::board(j);FleetQA::press('G');
 V start=b.m.p;waitFrames(60);
 check(len(b.m.p-start)>1&&g.floors[0].count&&inspect(j)>6,"passengers travelling in liner");
 float before[6][L::peopleLimit]={};int walkers=0;
 for(int k=0;k<g.count;k++)for(int i=0;i<g.floors[k].count;i++){
  auto& p=g.floors[k].people[i];before[k][i]=p.travel;if(p.travel>.5f)++walkers;
 }
 check(walkers>1,"ambient walking before incident");
 V from={1,-.23f,14},normal;float range=14;
 check(H::probe(b.damage,v,from,{0,0,-1},range,normal)&&M::cut(j,from-V{0,0,range},2.8f),"open liner shell");
 for(int t=0;t<60;t++){tick();if(t%8==0)inspect(j);}
 check(H::flood(b.damage,M::type(j))>0&&g.alarm,"flood response");
 BellQA::frame(M::view(),"london-passenger-alarm");
 int runners=0;float fastest=0;
 for(int k=0;k<g.count;k++)for(int i=0;i<g.floors[k].count;i++){
  auto& p=g.floors[k].people[i];float moved=p.travel-before[k][i];
  if(moved>1.8f)++runners;
  fastest=mx(fastest,moved);
 }
 logline("PASSENGERS flood=%.7f walking=%d running=%d fastest=%.2f",H::flood(b.damage,M::type(j)),walkers,runners,fastest);
 check(runners>=3&&fastest>2.3f&&fastest<=3.5f,"real evacuation speed");
 auto& feet=g.floors[0].people[0];V target=H::place(b.damage,feet.foot);
 check(feet.alive&&M::cut(j,target,.86f),"damage occupied deck");
 tick();check(!feet.alive&&feet.body.active&&!feet.body.wet&&inspect(j)>0,"dry deck casualty remains visible");
 float y0=feet.body.anchor.y;
 for(int k=0;k<14;k++)L::drift(feet,j);
 float drop=y0-feet.body.anchor.y;
 check(drop>.1f&&drop<.6f&&!feet.body.wet,"unsupported body falls into deck opening");
 float depth=b.damage.depth;
 b.damage.depth=12;for(float& q:b.cabins.fill)q=1;
 L::drift(feet,j);check(feet.body.wet&&!feet.alive,"fallen passenger floats when water arrives");
 logline("PASSENGERS dry deck fall=%.3f wet=%d",drop,feet.body.wet);
 b.damage.depth=depth;b.cabins={};
 L::reset();check(!g.count,"clear volatile walkers");
 tick();check(g.alarm&&inspect(j)>0,"repopulate surviving panels while flooded");
 buoyancy(j);
 guestSpace(j);
 logline("LONDON PASSENGERS PASS");
}
}
