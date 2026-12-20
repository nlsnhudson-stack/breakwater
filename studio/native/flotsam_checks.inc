namespace FlotsamQA {
namespace H=Actors::Hull;
namespace F=H::Flotsam;
namespace M=Live::Marine;
using BellQA::check;
static void opening(){
 H::Piece ceiling[96]={};
 ceiling[0]={{0,1.6f,0},{2,.08f,2},0x354653,4};
 H::Skin room={};room.part=ceiling;room.capacity=96;room.n=1;
 F::Item chair={};chair.h={.34f,.53f,.29f};
 for(int i=0;i<3;i++){
  // Reuse the trapped chair and widen the panel with the real cutter.
  int16_t radius=i==0?0:i==1?60:186;
  if(i)check(H::carve(room,{0,410,0,radius}),"ceiling cut");
  room.edits=i;F::index(room);
  for(int k=0;k<120;k++)F::move(chair,room,{.00024f,.024f,.0001f});
  logline("FLOTSAM hatch width=%.2f travel=%.3f",float(radius)/128,chair.local.y);
  check(i<2?chair.local.y<1:chair.local.y>2.5f,"chair clearance");
 }
 F::reset();
 V p={-250,H::seaLevel(),547};
 for(int i=0;i<2;i++)F::spawn(p,{.28f,.32f,.28f},{},0,0x777777,6,i);
 for(int i=0;i<24;i++)F::step(1.f/60);
 check(len(F::items[0].p-F::items[1].p)>.74f,"floating chairs separate");
 F::reset();
}
static void run(){
 if(!isTest||streetMode)fail("London private flotsam test only");
 Menu::open(Menu::NONE);Menu::act(Menu::DAY);replay=false;numEdits=0;clearWorld();
 opening();
 M::sync(simTick);int j=-1;
 for(int i=0;i<M::total();i++)if(M::vessel(i)==M::Kit::first){j=i;break;}
 check(j>=0,"London liner");
 auto& b=M::fleet.boats[j];int v=M::vessel(j);
 b.freeHull=1;b.m.speed=0;
 check(M::cut(j,{46.15f,0,11.3364f},1),"actual liner skin");
 F::reset();auto& d=b.damage;
 d.gone=1;d.depth=31;d.engine=1;
 auto& skin=H::skin(d,v);int panels=skin.n;
 F::hull(d,v,M::model(b),0,1.f/60);
 int seats=0,lost=0;
 for(int i=0;i<F::count;i++){lost+=F::items[i].pieces;seats+=F::items[i].pieces==3;}
 logline("FLOTSAM release seats=%d objects=%d panels=%d removed=%d",seats,F::count,lost,panels-skin.n);
 check(seats>0&&lost==panels-skin.n,"liner chair release with original panels removed");
 int initial=F::count;
 for(int i=0;i<1400;i++){
  F::step(1.f/60);F::hull(d,v,M::model(b),0,1.f/60);
 }
 int wet=0,held=0,focus=-1,chairs=0;
 for(int i=0;i<F::count;i++){
  auto& a=F::items[i];if(a.parent&&a.p.y<H::seaLevel()-1)held++;
  if(ab(a.p.y-H::seaLevel())<.27f){
   wet++;if(a.pieces==3)chairs++;
   if(!a.parent&&(focus<0||a.pieces==3))focus=i;
  }
 }
 logline("FLOTSAM rise afloat=%d chairs=%d trapped=%d original=%d current=%d",wet,chairs,held,initial,F::count);
 check(chairs>0&&held>0&&initial==F::count&&focus>=0,"surface and trapped furnishings");
 auto& a=F::items[focus];V p=a.p;
 BellQA::frame(look(p+V{3.1f,1.95f,3.5f},p),"flotsam");
 auto boat=M::model(b);boat.p=p-boat.r;
 V old=a.v;
 F::wake(boat,v,5,.1f);check(len(old-a.v)>.05f,"wake changes drift");
 for(int i=0;i<145;i++)F::step(1.f/60);
 check(len(a.p-p)>.055f&&ab(a.p.y-H::seaLevel())<.27f,"buoyant drift");
 // A fresh underwater cut can free timber long after the boat sank.
 int hit=-1;
 for(int i=0;i<skin.n;i++)if(H::Flotsam::floats(skin.part[i])&&skin.part[i].h.x>.4f&&skin.part[i].h.z>.2f){hit=i;break;}
 check(hit>=0,"surviving submerged timber");
 V at=H::place(d,skin.part[hit].p);
 int oldCount=F::count;
 check(M::cut(j,at,.26f)&&F::count>oldCount,"submerged cut releases wood");
 check(F::items[oldCount].p.y<H::seaLevel()-.25f,"wood starts below water");
 for(int i=0;i<700;i++)F::spawn(p,{.1f,.1f,.1f},{},0,0xcfa551,6,i);
 check(F::count==F::capacity,"debris budget");
 clearWorld();check(!F::count,"flotsam cleared");
 logline("FLOTSAM PASS capacity=%d",F::capacity);
}
}
