// --test --buoyancy. Use live model panels and a fixed simulation clock.
// Probe isolated hits before combining apertures and overloading partitions.
namespace BuoyancyQA {
namespace H=Actors::Hull;
namespace M=Live::Marine;
using BellQA::check;
using FleetQA::sideOpening;
static void simulate(H::Damage& d,int v,int seconds){
 for(int i=0;i<seconds&&!H::sunk(d);i++)H::step(d,v,1);
 check(H::valid(d,v),"finite, saveable hydrostatic state");
}
static void report(const char* tag,const H::Damage& d,int v){
 U type=M::Kit::craft(v).type;
 logline("BUOY %s v=%d cuts=%u wet=%.5f,%.5f,%.5f,%.5f tonnes=%.3f fill=%.5f reserve=%.4f heel=%.3f trim=%.3f depth=%.4f sunk=%d",
  tag,v,d.count,d.water[0],d.water[1],d.water[2],d.water[3],H::tonnes(d,type),H::flood(d,type),H::reserve(d,type),
  57.29578f*d.list,57.29578f*d.trim,d.depth,int(H::sunk(d)));
}
static void matrix(){
 U tested=0,models=0;
 for(int v=0;v<M::Kit::first+M::Kit::oceanCount;v++){
  U k=M::Kit::craft(v).type;
  H::Damage d={};
  sideOpening(d,v,-1,.36f,1,.18f);
  simulate(d,v,600);
  if(!(models&(1u<<k))||v>=M::Kit::first||d.count!=1)report("pin600",d,v);
  check(!H::sunk(d)&&!H::parted(d)&&d.water[3]>0&&d.list>0&&d.trim<0&&
        H::reserve(d,k)>0,"a local small hole retains buoyancy");
  check(!d.water[0]&&!d.water[1]&&!d.water[2],"intact adjacent holds stay dry");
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
       hole.water[0]+hole.water[1]+hole.water[2]==0&&H::reserve(hole,k)>.4f,
       "large local breach can stabilise in one bay");
 check(ab(before.depth-hole.depth)<.002f&&ab(before.list-hole.list)<.0001f&&
       ab(H::flood(before,k)-H::flood(hole,k))<.0001f,"no creep after equalisation");
 check(hole.list>.01f&&mirror.list<-.01f&&ab(mirror.list+hole.list)<.005f&&
       hole.trim<0&&aft.trim>0&&H::capacity(k,0)>H::capacity(k,1)&&
       H::tonnes(aft,k)>H::tonnes(hole,k),"signed moments and unequal room volume");
 H::clear();
}
static void partitions(int v){
 H::Damage d={};
 U k=M::Kit::craft(v).type;
 // No shell cuts. Water can move only through an internal opening.
 V high={0,2.3f,4.2f},low={0,-1.8f,4.2f};
 check(H::hit(d,v,high,.45f)&&!H::skin(d,v).leaks,"high doorway is not a sea leak");
 d.water[3]=.32f;
 float water=H::contents(d,k);simulate(d,v,50);
 check(d.water[3]==.32f&&d.water[2]==0,"no flow uphill to a dry opening");
 check(H::hit(d,v,H::place(d,low),.96f),"low passage");
 simulate(d,v,50);report("through",d,v);
 check(d.water[2]>0&&d.water[3]<.32f&&d.water[0]+d.water[1]==0&&
       ab(water-H::contents(d,k))<.08f,"only connected spaces exchange conserved volume");
 H::clear();
 // Same pressure on each face gives no load. Then isolate the head.
 H::Damage full={};full.water[0]=full.water[1]=full.water[2]=full.water[3]=1;
 check(H::hit(full,v,high,.26f),"internal upper cut");
 auto& s=H::skin(full,v);H::pressure(full,v,H::Frame(full),s,k);
 check(full.count==1,"balanced pressure keeps the remaining walls");
 full.water[0]=full.water[1]=full.water[2]=0;
 H::pressure(full,v,H::Frame(full),s,k);
 check(full.count==2&&s.paths>=2&&!s.leaks,"overload tears a real divider without puncturing the shell");
 auto saved=full;simulate(full,v,16);report("overload",full,v);
 check(full.water[1]+full.water[2]>0&&full.water[3]<1,"water flows through a failed wall");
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
 // Two separated openings on the same side can eventually overload
 // real centreline plating, admitting water into the formerly dry side.
 sideOpening(d,v,j,-.36f,1,4);
 int breach=0,first=0;
 for(int i=1;i<=720&&!H::sunk(d);i++){
  H::step(d,v,1);
  if(!breach&&d.count>2){
   breach=i;report("first-failure",d,v);
   check(!H::sunk(d)&&!H::parted(d)&&H::skin(d,v).paths>0,"internal tear precedes hull loss");
   M::follow();shot("bell-wall-failure.tga",FleetQA::broadside(j));
  }
  if(!first&&d.water[0]+d.water[1]>0)first=i;
 }
 report("two-sites",d,v);
 logline("BUOY live overload firstFailure=%d crossflow=%d",breach,first);
 check(breach>1&&first>=breach&&first<breach+4,"pressure opens the next hold after a delay");
}
static void run(){
 check(isTest&&!merseyMode&&!streetMode,"buoyancy on the London fleet");
 Menu::open(Menu::NONE);numEdits=0;replay=false;clearWorld();tick();M::sync(simTick);
 stable(M::Kit::first+3);stable(M::Kit::first);stable(M::Kit::first+1);
 partitions(M::Kit::first+3);
 matrix();
 trial();
 logline("BUOYANCY PASS");
}
}
