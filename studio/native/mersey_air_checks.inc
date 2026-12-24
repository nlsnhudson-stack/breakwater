// Exercise the regular imported geometry, control palette and flight model.
// This file is included after BellQA by the private --haven-air test route.
namespace HavenAirQA {
using BellQA::check;
static constexpr float dt=1.f/60;
static Flight::State body(int id){
 Flight::State a={};
 a.exists=a.engine=1;a.model=id;a.throttle=.8f;
 a.p=merseyOrigin+V{-2540,142,-3000};a.v={0,0,-Flight::speed(id)};
 for(auto& s:a.spar){s.area=s.moment=s.health=1;s.reach=Flight::span(id)*.5f;}
 return a;
}
static void flex(Flight::State& a){
 Flight::Bind use(a);
 a.bank=.87f;a.bankStick=.99f;a.rollRate=.84f;
 for(int j=0;j<40;j++){++a.age;Flight::strain(dt);}
}
static void verify(){
 namespace F=Flight;
 namespace S=Flight::Systems;
 int controls=0,attached=0,cells=0;
 for(int id=0;id<F::count;id++){
  auto& m=F::fleet[id];auto a=body(id);F::Bind use(a);
  flex(a);
  check(a.wings[1].bend.y>a.wings[0].bend.y,"unequal lift under load");
  F::schedule(a);
  for(int k=4;k<=(id?5:4);k++){
   V hub=m.joint[k].pivot;
   V expected=F::pylons(id)?F::bentWing(a,k-2,hub):hub;
   V render=F::matrices[k].p+a.orient().rotate(hub);
   V hit=a.p+a.orient().rotate(F::probeLocal(a,{hub,.5f,k}));
   check(len(render-hit)<.002f&&len(hit-a.p-a.orient().rotate(expected))<.002f,"engine mount pose and hit samples");
   if(F::pylons(id)){
    auto snap=a;F::detach(k);
    check(len(render-a.piece[k].p)<.002f,"pod release continuity");
    ++attached;a=snap;
   }
  }
  for(U j=0;j<m.spec.joints;j++)if(m.joint[j].role==3){
   auto snap=a;V moved=S::controlSite(a,j);int part=m.joint[j].parent;
   check(S::closest(a,-1,moved,.125f)==int(j),"hinge selectable at flexed location");
   check(S::breakSurface(a,part,moved,.59f)&&S::lost(a,j),"release selected control");
   F::schedule(a);check(!F::matrices[j].show,"missing hinge hidden");
   if(F::wing(part)){
    auto& skin=F::deck[id];
    for(int i=0;i<skin.nx*skin.nz;i++)if(skin.support[i]==j+1){
     V local={(i%skin.nx-skin.nx/2+.5f)*.1f,0,(i/skin.nx-skin.nz/2+.5f)*.1f};
     V p=F::bentWing(a,part,local);
     check(skin.sample(p,false)<-999,"missing surface no longer supports walker");
     ++cells;break;
    }
   }
   ++controls;a=snap;
  }
 }
 auto delta=body(6);auto& m=F::fleet[6];
 auto pitch=[&](F::State a){a.pitchStick=1;F::dynamics(a,m.spec,dt);return a.pitchRate;};
 float intact=pitch(delta),one=0;int n=0;
 for(U i=0;i<m.spec.joints;i++)if(m.joint[i].role==3&&m.joint[i].pitch){
  S::breakSurface(delta,m.joint[i].parent,S::controlSite(delta,i),.66f);
  if(!n++)one=pitch(delta);
 }
 float none=pitch(delta);
 check(n==2&&one>intact*.29f&&one<intact*.87f&&none<one*.4f,"separate elevons share pitch authority");
 auto jumbo=body(7);S::ignite(jumbo,4);S::ignite(jumbo,5);
 for(int j=0;j<889;j++){++jumbo.age;S::advance(jumbo,dt);}
 F::schedule(jumbo);
 check(!jumbo.spar[4].health&&!jumbo.spar[5].health&&jumbo.engine&&ab(S::thrust(jumbo)-.5f)<.0001f,"outer engines retain power");
 check(!S::intensity(jumbo,4)&&F::matrices[20].y.x>.99f,"shutdown retains soot");
 jumbo.spar[2].reach=20;check(ab(S::thrust(jumbo)-.25f)<.0001f,"one outboard left");
 jumbo.spar[3].reach=20;check(!S::thrust(jumbo),"no remaining engines");
 check(controls==31&&attached==10&&cells==16,"all aircraft covered");
 logline("HAVEN AIR controls=%d wing_mounted_engines=%d unsupported_hinges=%d pitch=%.5f/%.5f/%.5f outer=0.50/0.25/0.00",
         controls,attached,cells,intact,one,none);
 eventCount=0;
}
}
static void havenAirChecks(){
 namespace F=Flight;
 Menu::act(Menu::HAVEN);Menu::act(Menu::DAY);tick();Phys::blend=1;
 BellQA::check(merseyMode&&streetMode,"Kingshaven air context");
 HavenAirQA::verify();
 auto& a=F::plane;F::Bind use(a);auto parked=a;
 a=HavenAirQA::body(7);a.p=merseyOrigin+V{-57,121,164};HavenAirQA::flex(a);auto q=a.orient();
 auto photo=[&](V eye,V target,float fov,const char* label){
  auto c=look(a.p+eye,a.p+target);c.tanHalfY=fov;
  BellQA::frame(c,label);
 };
 photo({17,18,91},{0,2,0},.485f,"air-flex");
 a=parked;q=a.orient();
 BellQA::check(a.exists&&a.model==1,"parked Vector");
 for(int k=0;k<=8;k++){
  V probe=a.p+q.rotate({k*2.f,90,0});
  float top=floorY(probe,100);
  logline("HAVEN runway %d probe x=%.3f y=%.3f z=%.3f top=%.3f",k,probe.x,probe.y,probe.z,top);
  if(!(top>-.21f&&top<.35f))query({probe.x,top,probe.z},{.01f,.05f,.01f},[&](int i){const auto& b=boxes[i];logline("RUNWAY obstruction row=%d owner=%u at=%.3f,%.3f,%.3f size=%.3f,%.3f,%.3f",i,b.group,b.p.x,b.p.y,b.p.z,b.s.x,b.s.y,b.s.z);});
  BellQA::check(top>-.21f&&top<.35f,"clear runway and approach to parked Vector");
 }
 auto hit=[&](V p,float r){return F::airportHit(a.p+q.rotate(p),r);};
 hit({1.05f,.12f,-2.61f},3.5f);hit({1.06f,.09f,-1.47f},2.46f);
 hit({2.16f,.165f,4.48f},3.7f);hit({6.1f,-.102f,1.39f},4.25f);
 for(int i=0;i<75;i++){
  tick();Render::GPU::impacts(events,eventCount,drawTime());eventCount=0;
 }
 BellQA::check(a.tears>=2&&F::Systems::intensity(a,5)>.6f&&a.piece[7].away,"breach, engine fire and tip detachment");
 photo(q.rotate({14.14f,4.37f,-2.3f}),q.rotate({1.37f,.45f,1.82f}),.387f,"air-damage");
 photo(q.rotate({5.34f,1.13f,-3.63f}),q.rotate({.731f,.027f,-2.081f}),.414f,"air-damage-close");
 logline("HAVEN AIR PASS tears=%d wing=%.3f engine=%.3f",a.tears,a.spar[3].area,a.spar[5].health);
}
