// Private deterministic checks for the London walking solver. The first
// pass uses the live population. The following contacts use a clear lane and
// controlled actors so an unrelated bus cannot obscure the tested result.
namespace LondonFleeQA {
static void run(){
 namespace A=Actors;
 namespace F=Actors::LondonFlee;
 namespace C=Actors::Casualties;
 using BellQA::check;
 check(isTest,"London pedestrian test mode");
 if(streetMode)leaveStreet();
 Menu::open(Menu::NONE);numEdits=0;replay=false;clearWorld();
 V road={-314,.16f,153};
 face(road+V{0,3,8},road);
 auto advance=[](){tick();eventCount=0;};
 for(int i=0;i<3;i++)advance();
 int nearest=-1;float best=200*200.f;
 for(int i=A::nFleet;i<A::nAgents;i++){
  auto& a=A::states[i];float d=A::sq(a.p-road);
  if(!a.hidden&&!C::down(i)&&d<best){nearest=i;best=d;}
 }
 check(nearest>=0,"London pedestrians present");
 V incident=A::states[nearest].p;
 F::alarm(incident,17.f);
 int count=0,escaped=0;
 V* before=make<V>(A::nAgents-A::nFleet);
 for(int i=A::nFleet;i<A::nAgents;i++)before[i-A::nFleet]=A::states[i].p;
 for(int j=0;j<45;j++)advance();
 for(int i=A::nFleet;i<A::nAgents;i++){
  V p=before[i-A::nFleet];auto& a=A::states[i];
  if(C::down(i)||a.hidden||a.panic<=A::clockTime||len(p-incident)>17.f)continue;
  ++count;if(len(a.p-incident)>len(p-incident)+.5f)escaped++;
 }
 logline("LONDON FLEE active=%d escaped=%d nearest=%d",count,escaped,nearest);
 dealloc(before);
 check(count&&escaped,"London pedestrians leave the scene");
 clearWorld();
 constexpr float dt=1.f/60;
 int walker=A::nFleet,witness=walker+1,slot=A::nRoad;
 auto& a=A::states[walker];auto& other=A::states[witness];auto& car=A::states[slot];
 auto place=[](A::State& p,V at){
  p={};p.p=at;p.dir={1,0,0};p.sign=1;
 };
 A::observer=road+V{0,2,10};
 A::nNear=0;place(a,road);place(other,road+V{0,0,3});
 F::prepare();
 // A stationary walker must turn round when danger is straight ahead.
 A::react(road+V{2,0,0},1.f);
 auto walk=[&](int ticks){
  for(int j=0;j<ticks;j++){
   A::clockTime+=dt;
   check(F::step(walker,dt),"escape overrides route dwell");
  }
 };
 walk(16);V mid=a.p;motorRemember();
 walk(15);V end=a.p;
 motorRestore();F::prepare();
 check(len(a.p-mid)<.001f,"saved escape position");
 walk(15);
 logline("LONDON FLEE run=%.3f restored=%.5f",road.x-end.x,len(a.p-end));
 check(road.x-end.x>1.4f&&len(a.p-end)<.001f,"deterministic escape after restore");
 place(a,road);place(car,road-V{6,0,.38f});
 car.speed=12;car.moving=true;A::neighbours[0]=slot;A::nNear=1;
 F::prepare();walk(15);
 float flank=road.z-car.p.z,escapedFlank=a.p.z-car.p.z;
 logline("LONDON FLEE lateral offset=%.3f -> %.3f",flank,escapedFlank);
 check(!C::down(a)&&flank*escapedFlank>0&&ab(escapedFlank)>ab(flank)+.55f,"sidestep out of traffic lane");
 place(a,road);place(other,road+V{0,0,3});
 car.p=road-V{1.5f,0,0};F::prepare();
 check(F::step(walker,dt)&&C::cause(a)==C::Vehicle&&other.panic>A::clockTime,"vehicle hit alerts bystander");
 auto fallen=a;A::react(road,.3f);
 check(C::down(a)&&a.bay==fallen.bay&&a.check==fallen.check&&a.hold==fallen.hold&&a.panic==fallen.panic,
       "repeat warning preserves casualty state");
 // Falling masonry, first approaching from above and then contacting.
 A::nNear=0;place(a,road);
 int id=Phys::Patch::insertSingle(3338748,road+V{.25f,3.9f,0},{.31f,.27f,.32f},false,-1);
 auto& slab=Phys::bodies[id];slab.v={0,-14,0};slab.mass=.36f;Phys::updateCounts();
 F::prepare();walk(4);check(!C::down(a)&&a.p.x<road.x-.1f,"dodge projected debris");
 slab.p=road+V{0,1.1f,0};F::prepare();
 check(F::step(walker,dt)&&C::cause(a)==C::Debris,"physical debris contact");
 clearWorld();place(a,road);A::nNear=0;
 int wall=Phys::Patch::insertSingle(3338748,road+V{-.82f,1,0},{.10f,1,.84f},true,-1);
 Phys::updateCounts();F::prepare();F::alert(walker,road+V{2,0,0},3);
 float deviation=0;
 for(int j=0;j<43;j++){
  walk(1);
  deviation=mx(deviation,ab(a.p.z-road.z));
  auto d=a.p-Phys::bodies[wall].p;
  check(ab(d.x)>.275f||ab(d.z)>1.014f,"runner respects solid obstacle");
 }
 logline("LONDON FLEE wall deviation=%.3f",deviation);
 check(deviation>.75f,"route around obstruction");
 logline("LONDON FLEE PASS destruction, saved detour, traffic avoidance, impacts, witness and wall");
}
} // namespace LondonFleeQA
