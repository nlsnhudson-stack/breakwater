namespace MarineFlowQA {
namespace H=Actors::Hull;
namespace M=Live::Marine;
using BellQA::check;
static void topology(){
 namespace G=H::MarineGeometry;
 for(int k=0;k<2;k++){
  float x=k?4:3;
  G::Panel panels[]={
   {{0,0,0},{x,.06f,2},0},{{0,3,0},{x,.06f,2},0},
   {{-x,1.5f,0},{.06f,1.5f,2},0},{{x,1.5f,0},{.06f,1.5f,2},0},
   {{0,1.5f,-2},{x,1.5f,.06f},0},{{0,1.5f,2},{x,1.5f,.06f},0},
   {{0,1.5f,-1.3f},{.06f,1.5f,.7f},0},{{0,1.5f,1.3f},{.06f,1.5f,.7f},0},
   {{0,2.6f,0},{.06f,.4f,.6f},0},{{0,1.1f,0},{.06f,1.1f,.6f},G::closureMaterial}};
  H::Cabin::Plan plan={};
  check(G::detect(plan,panels,10)&&plan.count==2&&plan.doors==1&&plan.ports[0].other>=0,"detect two sealed rooms and a connecting door");
  check(plan.find({x-.5f,1,0})>=0&&plan.find({x+.5f,1,0})<0,"geometry follows hull length");
 }
}
static void run(){
 Menu::open(Menu::NONE);clearWorld();tick();M::sync(simTick);
 topology();
 auto start=now();
 for(int i=0;i<100000;i++)M::MarineJobs::schedule();
 check(!M::MarineJobs::count,"flyover schedules no detailed vessel jobs");
 logline("DORMANT us per fleet=%.4f",(now()-start)*10);
 int slot=Live::Thames::sailing;
 for(int j=slot;j<slot+2;j++){
  auto& b=M::fleet.boats[j];b.freeHull=1;
  FleetQA::sideOpening(b.damage,M::vessel(j),-1,.36f,1,1);
 }
 for(int i=0;i<60;i++)M::MarineJobs::schedule();
 for(int j=slot;j<slot+2;j++)check(M::fleet.boats[j].damage.water[3]>0,"both active vessels flood");
 M::reset();M::sync(simTick);
 for(int k=0;k<4;k++){
  if(k==2)continue;
  int v=M::Kit::first+k;auto& p=H::MarineGeometry::profile(v);
  logline("PROFILE %d n=%d capacities %.0f %.0f %.0f %.0f %.0f %.0f",k,p.count,p.hold[0].capacity,p.hold[1].capacity,p.hold[2].capacity,p.hold[3].capacity,p.hold[4].capacity,p.hold[5].capacity);
  for(int scenario=0;scenario<4;scenario++){
   H::Damage d={};H::Cabin::Water w={};
   FleetQA::sideOpening(d,v,-1,.36f,1,scenario?4:.18f);
   if(scenario==2||scenario==3){
    FleetQA::sideOpening(d,v,-1,-.36f,1,4);FleetQA::sideOpening(d,v,-1,.035f,1,4);
   }
   if(scenario==3)for(int j=-1;j<=1;j++)FleetQA::sideOpening(d,v,-1,j*.36f,-1,4);
   float maxList=0,volume=0;
   for(int step=0;step<3600&&!d.gone;step++){
    auto load=H::Cabin::advance(w,d,v,0,1.f/30);
    H::stairFlow(d,v,w,0,1.f/30,load);
    H::step(d,v,1.f/30,load,false,&w);
    maxList=mx(maxList,ab(d.list));volume=mx(volume,load.volume);
    if(!H::valid(d,v)){logline("INVALID %d %.3f %.3f %.4f",step,d.depth,d.list,d.trim);fail("invalid physics");}
   }
   if(!scenario)check(!d.gone&&FleetQA::wetOnly(d,M::Kit::craft(v).type,8),"isolated breach remains afloat and local");
   if(scenario==1)check(d.list>0&&d.trim<0&&!d.gone,"forward starboard load heels and lowers bow");
   if(scenario>=2)check(volume>0,"progressive cabin ingress");
   if(k==1&&scenario==2)check(maxList>1.57f,"physical capsize past ninety degrees");
   logline("SIM type=%d case=%d maxRoll=%.1f list=%.2f trim=%.3f depth=%.3f wet=%.3f cabins=%.2f split=%d settled=%d",k,scenario,maxList*57.296f,d.list,d.trim,d.depth,H::flood(d,M::Kit::craft(v).type),volume,int(H::parted(d)),d.gone);
  }
 }
 logline("MARINE FLOW PASS");
}
}
