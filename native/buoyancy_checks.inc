// --test --buoyancy. Use live model panels and a fixed simulation clock.
// Probe isolated hits before combining apertures and overloading partitions.
namespace BuoyancyQA {
namespace H=Actors::Hull;
namespace M=Live::Marine;
using BellQA::check;
using FleetQA::sideOpening;
using FleetQA::wetOnly;
static void simulate(H::Damage& d,int v,int seconds){
 for(int i=0;i<seconds&&!H::sunk(d);i++)H::step(d,v,1);
 check(H::valid(d,v),"finite, saveable hydrostatic state");
}
static void report(const char* tag,const H::Damage& d,int v){
 U type=M::Kit::craft(v).type;
 logline("BUOY %s v=%d cuts=%u bays=%d wet=%.5f,%.5f,%.5f,%.5f,%.5f,%.5f tonnes=%.3f fill=%.5f reserve=%.4f heel=%.3f trim=%.3f depth=%.4f sunk=%d",
  tag,v,d.count,H::bays(type),d.water[0],d.water[1],d.water[2],d.water[3],d.water[4],d.water[5],H::tonnes(d,type),H::flood(d,type),H::reserve(d,type),
  57.29578f*d.list,57.29578f*d.trim,d.depth,int(H::sunk(d)));
}
static void matrix(){
 U tested=0,models=0;
 for(int v=0;v<M::Kit::first+M::Kit::oceanCount;v++){
  U k=M::Kit::craft(v).type;
  bool six=k==6||k==7;
  check(H::bays(k)==(six?6:4)&&H::walls(k)==(six?7:4),"hold and divider count by class");
  if(!six)check(H::firstBay(2,k)==0&&H::nextBay(2,k)==1&&H::firstBay(3,k)==2&&H::nextBay(3,k)==3,
                "small boats retain direct aft-to-bow passages");
  H::Damage d={};
  sideOpening(d,v,-1,.36f,1,.18f);
  simulate(d,v,600);
  if(!(models&(1u<<k))||v>=M::Kit::first||d.count!=1)report("pin600",d,v);
  check(!H::sunk(d)&&!H::parted(d)&&d.water[3]>0&&d.list>0&&d.trim<0&&
        H::reserve(d,k)>0,"a local small hole retains buoyancy");
  check(wetOnly(d,k,1u<<3)&&!d.water[4]&&!d.water[5],"intact adjacent holds stay dry");
  models|=1u<<k;tested++;
 }
 check(models==511,"all nine classes exercised");
 logline("BUOY matrix=%u classes=9",tested);
 H::clear();
}
static void stable(int v){
 U k=M::Kit::craft(v).type;
 H::Damage pin={},hole={},mirror={},aft={};
 sideOpening(pin,v,-1,.36f,1,.18f);sideOpening(hole,v,-1,.36f,1,4);
 sideOpening(mirror,v,-1,.36f,-1,4);sideOpening(aft,v,-1,-.36f,1,4);
 H::step(hole,v,1.f/60);check(H::flood(hole,k)>0&&H::flood(hole,k)<.001f,"no instant flood");
 H::step(hole,v,1-1.f/60);H::step(pin,v,1);
 report("pin1",pin,v);report("large1",hole,v);
 check(H::tonnes(hole,k)>H::tonnes(pin,k)*5,"more submerged area gives faster entry");
 simulate(hole,v,1199);simulate(mirror,v,1200);simulate(aft,v,1200);
 report("forward",hole,v);report("mirrored",mirror,v);report("aft",aft,v);
 auto before=hole;simulate(hole,v,1800);
 check(hole.count==1&&!H::parted(hole)&&!H::sunk(hole)&&hole.water[3]>.25f&&
       wetOnly(hole,k,1u<<3)&&H::reserve(hole,k)>.4f,
       "large local breach can stabilise in one bay");
 check(ab(before.depth-hole.depth)<.002f&&ab(before.list-hole.list)<.0001f&&
       ab(H::flood(before,k)-H::flood(hole,k))<.0001f,"no creep after equalisation");
 check(wetOnly(mirror,k,1u<<1)&&wetOnly(aft,k,1u<<2)&&
       hole.list>.01f&&mirror.list<-.01f&&ab(mirror.list+hole.list)<.005f&&
       hole.trim<0&&aft.trim>0&&H::capacity(k,0)>H::capacity(k,1)&&
       H::tonnes(aft,k)>H::tonnes(hole,k),"signed moments and unequal room volume");
 H::clear();
}
static void middle(int v){
 U k=M::Kit::craft(v).type;
 float total=0;
 for(int i=0;i<6;i++)total+=H::capacity(k,i);
 check(ab(total-H::volume[k])<.01f,"six capacities partition the original volume");
 for(int side=-1;side<=1;side+=2){
  int bay=side>0?5:4;
  H::Damage d={};
  sideOpening(d,v,-1,.035f,side,1.5f);
  check(H::skin(d,v).leaks>0,"middle shell puncture opens an inlet");
  simulate(d,v,1);
  float start=H::contents(d,k);
  check(start>0&&wetOnly(d,k,1u<<bay),"middle shell feeds just the struck bay");
  simulate(d,v,59);report("middle60",d,v);
  check(wetOnly(d,k,1u<<bay)&&H::contents(d,k)>start&&d.list*side>0&&
        ab(H::contents(d,k)-H::capacity(k,bay)*d.water[bay])<.01f&&H::reserve(d,k)>0,
        "isolated midship water contributes volume and signed heel");
 }
 H::clear();
}
static void partitions(int v){
 U k=M::Kit::craft(v).type;
 // These test locations are independent of the geometry lookup. Neither
 // opening reaches the sea, so every cubic metre must stay on board.
 struct Link{int a,b;float x,z;};
 constexpr Link links[]={
  {0,2,-27,0},{1,3,27,0},{0,4,-18,-4.2f},{2,5,-18,4.2f},
  {4,5,-1,0},{4,1,16,-4.2f},{5,3,16,4.2f}
 };
 for(int wall=0;wall<7;wall++){
  auto p=links[wall];int a=p.a,b=p.b;
  check(H::firstBay(wall,k)==a&&H::nextBay(wall,k)==b,"correct adjacent holds");
  H::Damage d={};
  check(H::hit(d,v,{p.x,2.3f,p.z},.45f),"upper divider cut");
  auto& skin=H::skin(d,v);
  check(!skin.leaks&&skin.paths==1&&skin.path[0].wall==wall,"high doorway through the intended divider");
  d.water[a]=.32f;
  float water=H::contents(d,k);simulate(d,v,50);
  check(d.water[a]==.32f&&wetOnly(d,k,1u<<a),"no flow uphill to a dry opening");
  check(H::hit(d,v,H::place(d,{p.x,-1.8f,p.z}),.96f)&&!H::skin(d,v).leaks,"low internal passage");
  simulate(d,v,50);report("through",d,v);
  check(wetOnly(d,k,(1u<<a)|(1u<<b))&&d.water[a]<.32f&&
        ab(water-H::contents(d,k))<.08f,"only connected spaces exchange conserved volume");
  H::clear();
 }
 // Same pressure on each face gives no load. Then isolate the head.
 H::Damage full={};for(int i=0;i<6;i++)full.water[i]=1;
 // Keep the seed cut in the dry aft pair so it cannot drain the
 // middle donor. Isolate pressure from transfer until the wall fails.
 check(H::hit(full,v,{-27,2.3f,0},.26f),"internal upper cut");
 auto& s=H::skin(full,v);
 for(int n=0;n<300;n++)H::pressure(full,v,H::Frame(full),s,k,1.f/30);
 check(full.count==1,"balanced pressure keeps the remaining walls");
 for(float q:full.crack)check(q==0,"balanced walls stay uncracked");
 for(int i=0;i<5;i++)full.water[i]=0;
 float volume=H::contents(full,k);
 int crack=0,n=0;
 while(n<300&&full.count==1){
  ++n;H::pressure(full,v,H::Frame(full),s,k,1.f/30);
  if(full.count==1){
   for(float q:full.crack)if(q>0&&q<1&&!crack)crack=n;
   check(s.paths==1&&!s.leaks,"cracking precedes any new opening");
  }
 }
 logline("BUOY overload v=%d crackFrame=%d leakFrame=%d",v,crack,n);
 check(crack>0&&crack<n&&full.count==2&&s.paths==2&&!s.leaks,
       "progressive cracking opens a local divider leak without puncturing the shell");
 int failed=s.path[1].wall;
 check(failed==3||failed==4||failed==6,"pressure failure borders the flooded middle hold");
 check(full.crack[failed]>=1&&full.cuts[1].radius()<=.30f,"loaded wall develops a small perforation");
 auto saved=full;simulate(full,v,16);report("overload",full,v);
 check(full.water[4]+full.water[2]+full.water[3]>0&&full.water[5]<1&&
       ab(volume-H::contents(full,k))<.08f,"middle hold overload conserves water through failed walls");
 H::clear();simulate(saved,v,16);
 check(!memcmp(&saved,&full,sizeof full),"pressure cut and flows survive reconstruction");
 H::clear();
}
static void trial(){
 int j=Live::Thames::sailing,v=M::vessel(j);auto& b=M::fleet.boats[j];
 auto& d=b.damage;
 M::board(j);
 sideOpening(d,v,j,.36f,1,4);
 simulate(d,v,4);M::follow();
 auto bilge=[&](const char* label){
  BellQA::frame(look(M::at(b,{19.f,2.88f,4.f}),M::at(b,{25.6f,-.76f,9.6f})),label);
 };
 bilge("bilge-inlet");
 simulate(d,v,236);M::follow();
 bilge("bilge-settled");
 check(M::active()&&!H::sunk(d)&&H::power(d,6)>.5f,"still at the helm after a single breach");
 auto shot=[](const char* file,Camera c){
  feedbackUntil=0;render(c,true,0,0);capture(file);SwapBuffers(dc);
  check(!glGetError(),"buoyancy HUD capture");
 };
 shot("bell-stable-list.tga",FleetQA::broadside(j));
 toggleSplit();check(ShipGuest::join(1),"second player on a listing ship");
 shot("bell-stable-split.tga",getCamera());
 toggleSplit();
 // Three separated openings on the same side can eventually overload
 // real centreline plating, admitting water into the formerly dry side.
 sideOpening(d,v,j,-.36f,1,4);
 sideOpening(d,v,j,.035f,1,4);
 U openings=d.count;
 int breach=0,first=0;
 for(int i=1;i<=720&&!H::sunk(d);i++){
  H::step(d,v,1);
  if(!breach&&d.count>openings){
   breach=i;report("first-failure",d,v);
   check(!H::sunk(d)&&!H::parted(d)&&H::skin(d,v).paths>0,"internal tear precedes hull loss");
   M::follow();shot("bell-wall-failure.tga",FleetQA::broadside(j));
  }
  if(!first&&d.water[0]+d.water[1]+d.water[4]>0)first=i;
 }
 report("three-sites",d,v);
 logline("BUOY live overload firstFailure=%d crossflow=%d",breach,first);
 check(breach>1&&first>=breach&&first<breach+4,"pressure opens the next hold after a delay");
}
static void cabins(){
 namespace C=H::Cabin;
 int j=Live::Thames::sailing,v=M::vessel(j);auto& b=M::fleet.boats[j];
 M::board(j);
 auto& d=b.damage;auto& w=b.cabins;
 sideOpening(d,v,j,.36f,1,1.5f);
 b.m.p.y=M::Helm::waterline();d.list=.32f;d.depth=3.3f;
 auto shot=[&](const char* label){
  BellQA::frame(look(M::at(b,{3.1f,5.82f,2.1f}),M::at(b,{3.8f,4.77f,10.3f})),label);
 };
 auto& layout=C::plan(v);int cabin=layout.find({3,4.1f,7}),adjacent=layout.find({9,4.1f,7});
 auto wait=[&](int frames){for(int n=0;n<frames;n++)C::advance(w,d,v,0,1.f/60);};
 check(cabin>0&&adjacent!=cabin&&adjacent>0,"separate cabins");
 wait(180);check(!w.fill[cabin]&&!w.fill[0],"sealed cabins stay dry below sea");
 shot("cabin-dry");
 check(M::cut(j,H::place(d,{4.35f,5.63f,11.84f}),1.04f),"portlight cut");
 wait(90);float start=w.fill[cabin];
 shot("cabin-stream");
 wait(300);logline("CABINS ingress first=%.5f later=%.5f adjacent=%.5f",start,w.fill[cabin],w.fill[adjacent]);
 check(start>0&&w.fill[cabin]>start&&!w.fill[adjacent]&&!w.fill[0],"progressive local flooding");
 shot("cabin-pool");
 // A single flooded room must break its own latch first. Isolate it
 // from exterior flow and test passage volume conservation.
 w={};d.depth=0;d.list=0;
 H::Damage intact={};intact.count=1;intact.cuts[0]={0,-256,0,8};
 int latch=-1;
 for(int i=0;i<layout.doors;i++)if(layout.ports[i].room==cabin)latch=i;
 check(latch>=0,"door to passage");
 w.fill[cabin]=.16f;C::advance(w,intact,v,0,.016f);
 check(!w.latch[latch]&&!w.fill[0],"door holds shallow water");
 w.fill[cabin]=.72f;
 float volume=w.fill[cabin]*C::size(layout.rooms[cabin]);
 for(int n=0;n<80;n++)C::advance(w,intact,v,0,1.f/60);
 check(w.latch[latch]==255&&w.fill[0]>0&&!w.fill[adjacent],"pressure releases only loaded door");
 check(ab(w.fill[cabin]*C::size(layout.rooms[cabin])+w.fill[0]*C::size(layout.rooms[0])-volume)<.01f,"conserved cabin transfer");
 auto view=[&](const char* label){
  BellQA::frame(look(M::at(b,{1.3f,5.7f,-1.2f}),M::at(b,{3.3f,5.1f,1.74f})),label);
 };
 view("cabin-burst");
 w={};view("cabin-shut");
 M::Walker walker={2,{3,4.05f,.64f},1.57079633f,0};
 for(int n=0;n<35;n++){
  check(M::walkDeck(walker,v,d,1,0,1.f/60,false,0,&w),"approach cabin without losing footing");
  wait(1);
 }
 check(walker.foot.z>2.3f,"walk through automatic cabin door");
 check(w.latch[latch]==127&&!C::blocked(w,v,{3,4.05f,1.72f}),"door clears on approach");
 view("cabin-open");
 // Sustain a list until the entrance to the corridor fails. Once the
 // corridor has sufficient head, water can reach the next closed room.
 w={};intact.depth=6.6f;
 for(int n=0;n<1800&&!w.fill[adjacent];n++)C::advance(w,intact,v,0,1.f/60);
 check(w.fill[0]>0&&w.fill[adjacent]>0,"corridor pressure breaks next cabin door");
 logline("CABINS cascade corridor=%.5f next=%.5f",w.fill[0],w.fill[adjacent]);
 w={};d={};M::release();
 logline("CABINS PASS");
}
static void pressureView(){
 int j=Live::Thames::sailing,v=M::vessel(j);U type=M::type(j);M::board(j);
 auto& b=M::fleet.boats[j];auto& d=b.damage;d={};b.cabins={};
 b.m.p.y=Swim::datum();
 check(H::hit(d,v,{-27,2.3f,0},.26f),"seed isolated aft damage");
 auto& skin=H::skin(d,v);
 H::Frame frame(d);
 // Both eyes are below sea level but the first is still in air.
 d.water[4]=.19f;
 V eye={-4.4f,-.68f,-5.4f};
 auto& s=Swim::bath[0];s={};s.wet=true;s.hull=j+1;s.anchor=eye;s.eye=M::at(b,eye);
 check(s.eye.y<Swim::datum()&&!Swim::depthForView(0,s.eye),"dry camera below outside sea");
 float pool=H::room(d,type,4).level(frame,d.water[4]);
 s.anchor.y=pool-.31f;s.eye=M::at(b,s.anchor);
 check(ab(Swim::depthForView(0,s.eye)-.31f)<.005f,"local hold depth matches rendered water");
 Swim::reset();
 auto shot=[&](const char* name){
  BellQA::frame(look(M::at(b,eye),M::at(b,{-1,-.77f,0})),name);
 };
 for(int i=0;i<300;i++)H::pressure(d,v,frame,skin,type);
 check(d.count==1&&d.crack[4]==0,"shallow water leaves intact plating");
 d.water[5]=1;
 for(int i=0;i<120&&d.crack[4]<.84f;i++)H::pressure(d,v,frame,skin,type);
 check(d.crack[4]>.8f&&d.crack[4]<1&&d.count==1,"crack is visible before the first hole");
 shot("hold-cracking");
 for(int i=0;i<480&&d.crack[4]<7;i++)H::pressure(d,v,frame,skin,type);
 int leaks=0;for(int i=0;i<skin.paths;i++)if(skin.path[i].wall==4)leaks++;
 check(leaks==7&&!skin.leaks,"seven distinct perforations without a sea inlet");
 shot("hold-leaks");
 BellQA::frame(look(M::at(b,{-11,1.55f,-3.45f}),M::at(b,{-7,1.65f,-.95f})),"hold-stairs");
 auto rate=[&](float high){
  auto q=d;q.water[5]=high;
  H::transfer(q,type,skin,frame,.1f);
  return (q.water[4]-d.water[4])*H::capacity(type,4)*10;
 };
 float low=rate(.52f),high=rate(1);
 check(rate(.19f)==0&&low>0&&high>low&&high<30,"head controls discharge through pressure holes");
 logline("HOLD PASS holes=%d low=%.3f high=%.3f camera=local",leaks,low,high);
 // A wet stairway is a valid way out of the hold. Approach the
 // half-submerged tread at the middle of this flight.
 d={};check(H::hit(d,v,{-27,2.3f,0},.26f),"isolate stairs");
 V hatch=H::stairHatch(v,4),base=H::stairBase(v,4);
 int hall=H::Cabin::plan(v).find(hatch);
 check(hall>=0,"stairs meet the actual corridor");
 H::Cabin::Load load={};
 H::stairFlow(d,v,b.cabins,9,1.f/60,load);
 check(!H::contents(d,type),"dry corridor excludes exterior sea");
 b.cabins.fill[hall]=.35f;
 H::stairFlow(d,v,b.cabins,0,1.f/60,load);
 check(d.water[4]>0&&ab(H::contents(d,type)+load.volume)<.002f,"stair transfer conserves volume");
 b.cabins={};d.water[4]=.44f;
 V foot=base+V{.85f+15.5f*H::stairGoing,0,0};
 foot.y=H::room(d,type,4).level(frame,d.water[4])+.31f;
 M::release();user.mode=1;user.grounded=false;user.eye=M::at(b,foot);user.pitch=0;
 user.yaw=atan2f(b.m.dir.x,-b.m.dir.z);
 s={};s.wet=s.submerged=true;s.eye=user.eye;s.anchor=foot;s.hull=j+1;
 for(int n=0;n<60&&!M::active();n++)travel(1.f/60,1,0,false,false);
 check(M::pilot()==j&&M::fleet.seat.walk.deck,"swim onto a surviving stair tread");
 logline("HOLD STAIR PASS from water y=%.3f",M::fleet.seat.walk.foot.y);
 d={};M::release();
}
static void run(){
 check(isTest&&!merseyMode&&!streetMode,"buoyancy on the London fleet");
 Menu::open(Menu::NONE);numEdits=0;replay=false;clearWorld();tick();M::sync(simTick);
 stable(M::Kit::first+3);stable(M::Kit::first);stable(M::Kit::first+1);
 for(int i=0;i<4;i++)if(i!=2){middle(M::Kit::first+i);partitions(M::Kit::first+i);}
 matrix();
 pressureView();trial();
 numEdits=0;clearWorld();tick();M::sync(simTick);cabins();
 logline("BUOYANCY PASS");
}
}
