// Uses the shipping renderer, menu actions, street rows and fixed tick. All
// entry points are behind --test and run on the private desktop (Guard.ps1).
namespace BellQA {
static V local(V p){return streetOrigin+p;}
static Camera view(V from,V to,float fov=.615f){
 auto c=look(local(from),local(to));c.tanHalfY=fov;return c;
}
static Camera collapseView(){return view({-1.5f,2.25f,5.5f},{-10.5f,5,-8.5f});}
static void check(bool ok,const char* reason){if(!ok)fail(reason);}
static void start(){
 if(split)toggleSplit();
 Menu::open(Menu::HOME);Menu::act(Menu::BELL);
 check(streetMode&&user.mode==1&&user.grounded&&!Menu::page,"Bell Street spawn");
 check(streetView(user.eye)&&len(user.eye-local({-20,1.692f,2.9f}))<.2f,"Bell Street entrance");
 check(GpuCull06::ready,"compute culling unavailable");
 Merge06::enabled=!opt("--unmerged");GpuCull06::enabled=!opt("--direct");
 Render::GPU::dustLookup=!opt("--math-noise");
 Stream06::enabled=!opt("--uncached");Render::StreetStream::enabled=!opt("--reupload");
 logline("BELL READY first=%d rows=%d hash=%08x player=%.2f/%.2f/%.2f particles=HIGH events=%d history=%d merge=%d compute=%d stream=%d persistent=%d",
  streetFirst,havenFirstRow-streetFirst,streetHash,user.eye.x,user.eye.y,user.eye.z,MAX_EVENTS,Render::GPU::CAP,
  Merge06::enabled,GpuCull06::enabled,Stream06::enabled,Render::StreetStream::enabled);
 tick();Phys::blend=1;
}
#include "street_break_checks.inc"
static void frame(Camera c,const char* name){
 User previous=user;
 if(!split&&user.mode==1&&!opt("--swim-check"))user.mode=0; // free camera for the gallery
 render(c,false,0,0);targets();user=previous;
 char path[96];sprintf(path,"bell-%s.tga",name);capture(path);
 logline("BELL SHOT %s count=%d static=%d lights=%d panes=%d cars=%d merge=%d debris=%d flakes=%d moving=%d",
 name,submitted,staticCount,Render::GPU::nearLamps,Render::GPU::nearPanes,Actors::vehicles,
 Visibility06::StreetPages::savings,Phys::pieces,Render::GPU::activeFlakes,Phys::moving);
 check(!overflowCount&&!glGetError()&&SwapBuffers(dc),"street capture");
}
#include "street_impact_checks.inc"
#include "street_sound_checks.inc"
static void pose(const char* name,V p,V to,float fov=.51f){
 Camera c=view(p,to);c.tanHalfY=fov;frame(c,name);
}
#include "street_fire_checks.inc"
static void guestPose(float t){
 V p=local({.4f,1.77f,-10.f-12*t}),q=local({-3.8f,3.05f,-27.f-9*t});V d=q-p;
 guest={p,atan2f(d.x,-d.z),atan2f(d.y,len({d.x,0,d.z})),0,0,1,true};Actors::guest=p;
}
static void gallery(){
 spot(3);Menu::open(Menu::HOME);Menu::renderMenu();capture("bell-menu.tga");SwapBuffers(dc);
 start();
 frame(getCamera(),"spawn");
 for(int dusk=0;dusk<2;dusk++){
  Menu::act(dusk?Menu::SUNSET:Menu::DAY);
  pose(dusk?"dusk":"day",{-23.1f,2.06f,.32f},{-2.8f,3.08f,-4.59f},.46f);
  pose(dusk?"homes-dusk":"homes-day",{1.04f,2.1f,-10.4f},{-5.6f,3.1f,-28.8f},.49f);
  pose(dusk?"crossing-dusk":"crossing-day",{14,2.06f,2.3f},{-4,3.23f,-3.9f},.42f);
 }
 Menu::act(Menu::DAY);
 pose("junction",{-31,26,13},{-3,2,-18},.55f);
 pose("roof-work",{1.47f,10.1f,-32.32f},{-10.91f,5.43f,-31.6f},.43f);
 pose("residential",{-1.01f,3.14f,-62.7f},{8.5f,3.41f,-48.5f},.56f);
 pose("shops",{12.7f,2.21f,-1.28f},{34.5f,2.86f,-8.5f},.45f);
 pose("shelter",{24.2f,1.79f,-.11f},{30.3f,1.35f,5.52f},.44f);
 pose("market",{32.1f,1.98f,-1.25f},{38.2f,2.12f,-8.73f},.48f);
 pose("terraces",{2.3f,1.8f,-31.7f},{-8.51f,3.7f,-40.39f},.49f);
 pose("houses",{-3.25f,1.87f,-40.8f},{8.5f,3.4f,-45.32f},.55f);
 pose("pub-bar",{-16.84f,1.72f,-9.84f},{-13,1.45f,-15.7f},.58f);
 Menu::act(Menu::TOGGLE);guestPose(.4f);
 frame(view({-20.f,1.76f,.22f},{-9,3.12f,-5.f}),"split");
 Menu::act(Menu::TOGGLE);
 Menu::act(Menu::WINTERBOURNE);check(user.grounded,"residential entry");
 Menu::act(Menu::FIELD);check(user.grounded,"airfield entry");frame(getCamera(),"airfield");
 Menu::act(Menu::BELL);
 Menu::start=4;Menu::act(Menu::GO);check(!streetMode&&!streetView(user.eye)&&user.eye.z<400.f,"London return");
 Menu::act(Menu::BELL);check(streetMode&&user.grounded,"street return");
 logline("BELL MENU PASS entry travel split London reentry");
}
static void motors(){
 start();bool ok=streetVehicleChecks();
 const char* labels[]={"taxi","bus","police","hatchback","estate","van","sports","pickup","jet","crumple","jet-damage","wing-flex","drift","breakaway","cab"};
 for(int i=0;i<15;i++)frame(streetVehicleView(i),labels[i]);
 check(ok,"street vehicle assertions");
}
static void rooms(){
 start();bool audit=HighStreet::audit();int seen[17]={},buildings=0,doors=0,stairs=0,stairsPassed=0;
 const char* names[]={"terrace","townhouse","semi","detached","flat","pub","greggs","florist","office",
 "library","chemist","tesco","cafe","barber","cinema","records","chippy"};
 for(auto lot:HighStreet::lots){
  auto f=HighStreet::frame(streetOrigin,lot);
  float r=lot.w*.5f,door=lot.type>=HighStreet::Pub?0:r-1.256f;
  int rows=ownerStart[lot.owner+1]-ownerStart[lot.owner];
  auto walk=[&](V origin,V target,int steps,float y){
   V d=norm(target-origin);
   user={origin+V{0,1.692f,0},atan2f(d.x,-d.z),0,0,0,1,true};
   for(int k=0;k<steps;k++)travel(1.f/60,1,0,false,false);
   V delta=user.eye-target;
   bool ok=dot(delta,d)>-.15f&&ab(user.eye.y-y)<.28f;
   if(!ok)logline("BELL WALK BLOCKED owner=%d moved=%.3f need=%.3f eye=%.3f expected=%.3f x=%.3f z=%.3f",
      lot.owner,dot(user.eye-origin,d),len(target-origin),user.eye.y,y,user.eye.x,user.eye.z-streetOrigin.z);
   return ok;
  };
  ++buildings;
  bool entered=walk(f.at(door,0,-1.89f),f.at(door,0,1.05f),41,f.o.y+1.692f);
  doors+=entered;float height=0;
  for(int k=1;k<lot.floors;k++){
   float rise=k==1&&lot.type>=HighStreet::Pub?HighStreet::shopRise:HighStreet::storey;
   ++stairs;
   if(walk(f.at(r-.979f,height,1.95f),f.at(r-.979f,height,7.13f),70,f.o.y+height+rise+1.692f))++stairsPassed;
   height+=rise;
  }
  logline("BELL LOT id=%d use=%s floors=%d rows=%d entered=%d",lot.owner,names[lot.type],lot.floors,rows,entered);
  if(seen[lot.type]++)continue;
  bool home=lot.type<HighStreet::Pub;
  auto interior=[&](const char* name,V p,V q,float fov=.595f){
   Camera cam=look(f.at(p.x,p.y,p.z),f.at(q.x,q.y,q.z));cam.tanHalfY=fov;
   user={cam.eye,0,0,0,0,0,false};frame(cam,name);
  };
  interior(names[lot.type],home?V{door-.11f,1.51f,1.26f}:V{.18f,1.54f,.84f},
    home?V{-r*.53f,1.19f,3.61f}:V{-.97f,1.31f,6.58f});
  if(lot.type==HighStreet::Cinema)interior("auditorium",{-.74f,5.53f,.81f},{-.72f,5.02f,8.82f},.5f);
  if(lot.type==HighStreet::Terrace){
   interior("kitchen",{r-2.f,1.42f,5.43f},{-.89f,1.05f,9.68f});
   interior("bedroom",{-1.22f,4.61f,3.7f},{-r+1.05f,4.21f,1.45f});
  }
 }
 int types=0;for(int n:seen)types+=n>0;
 logline("BELL ACCESS entrances=%d/%d stairs=%d/%d distinct=%d",doors,buildings,stairsPassed,stairs,types);
 check(audit,"construction audit");
 check(doors==buildings&&stairs==stairsPassed&&types==17,"street access and interiors");
}
static void collapse(){
 start();
 int ticks=480;Camera cam=collapseView();
 frame(cam,"intact");
 check(Audio::beginReel(ticks),"offline mixer");
 int hits=Phys::StreetBreak::trigger(63000,local({-7.5f,1.6f,-8.5f}));
 logline("BELL corner cut changed=%d",hits);
 for(int k=0;k<ticks;k++){
  tick();Audio::reelTick(cam,events,eventCount);
  const char* label=k==4?"breach":k==25?"breaking":k==54?"fall":k==92?"landing":k==161?"dust":k==ticks-1?"settled":nullptr;
  if(label)frame(cam,label);
  else{Render::GPU::impacts(events,eventCount,drawTime());eventCount=0;}
 }
 bool audio=Audio::endReel();
 pose("rubble",{-2.4f,1.65f,.2f},{-8.42f,.91f,-10.34f},.56f);
 logline("BELL mixer=%d events=%u overflow=%d",int(audio),totalEvents,overflowCount);
 check(Phys::StreetBreak::report(63000),"load bearing checks");
 check(audio,"mix checks");
}
static Camera wideCollapse(){return view({-23.6f,3.92f,6.7f},{-22.f,4.15f,-8.5f});}
static void stress(){
 int a=bellFrontage(63000),b=bellFrontage(63001),c=bellFrontage(63002);
 logline("BELL HEAVY pub=%d bakery=%d florist=%d",a,b,c);
 check(a&&b&&c,"three shopfronts");
}
static void heavy(){
 start();Camera cam=wideCollapse();frame(cam,"row");stress();
 for(int i=1;i<=480;i++){
  tick();const char* name=i==27?"row-fail":i==51?"row-fall":i==91?"row-dust":i==480?"row-settled":nullptr;
  if(name)frame(cam,name);
  else{Render::GPU::impacts(events,eventCount,drawTime());eventCount=0;}
 }
 bool pass=true;for(int i=0;i<3;++i)pass&=Phys::StreetBreak::report(63000+i);
 check(pass,"frontage tests");
}
// Lossless BGR frames and the deterministic stereo mixer, one frame per
// simulation tick. Readback and disk writes are outside the FPS benchmark.
static void reel(){
 start();check(isTest&&W==1920&&Ht==1080,"reel resolution");
 constexpr int frames=600;
 constexpr int bytes=1920*1080*3;
 H file=openf("bell-row.bgr",true);
 check(valid(file)&&Audio::beginReel(frames),"street movie setup");
 B* data=make<B>(bytes);user.mode=0;
 for(int j=0;j<frames;j++){
  float t=j/float(frames),rise=t*t*(3-2*t);
  Camera c=view({-23.45f-1.69f*t,3.64f+1.01f*rise,6.62f-.45f*rise},{-21.71f-.26f*t,4.93f-1.96f*rise,-8.5f});
  if(j==96)stress();
  tick();Audio::reelTick(c,events,eventCount);
  render(c,false,0,0);eventCount=0;
  glReadPixels(0,0,W,Ht,0x80e0,0x1401,data);
  check(!overflowCount&&!glGetError()&&put(file,data,bytes)&&SwapBuffers(dc),"reel output");
 }
 closef(file);dealloc(data);
 check(Audio::endReel(),"reel audio");
 logline("BELL REEL frames=%d ticks=60 impact=96 moving=%d",frames,Phys::moving);
}
#include "street_drive_reel.inc"
#include "street_arcade_checks.inc"
#include "street_torque_checks.inc"
#include "street_fun_checks.inc"
#include "street_car_settings_checks.inc"
#include "street_recut_checks.inc"
#include "street_crush_checks.inc"
#include "street_crash_reel.inc"
#include "street_plough_checks.inc"
#include "street_plough_reel.inc"
static void residency(){
 start();
 namespace P=Visibility06::StreetPages;
 Camera here=view({-20,1.7f,2.9f},{-13,2.3f,-9}),away=view({601,2,0},{645,1,0});
 auto sample=[](Camera cam,int channel){
  collect(cam,channel);
  check(!overflowCount,"stream page overflow");
 };
 sample(here,0);
 int key=pageOf(local({-12,0,-10}));
 check(P::table[key].ids&&P::savings>0,"residency with merge");
 int initial=P::table[key].count,raw=P::table[key].live,merged=P::savings;
 sample(here,0);check(P::hits>0,"cache hit");
 Merge06::enabled=false;sample(here,0);
 check(!P::savings&&P::table[key].count==raw,"original rows without merge");
 Merge06::enabled=true;sample(here,0);check(P::table[key].count==initial,"merge rebuild");
 sample(away,0);check(!P::table[key].ids&&P::evictions>0,"evict on runway");
 sample(here,0);check(P::table[key].count==initial,"repopulate after teleport");
 toggleSplit();sample(away,1);check(P::table[key].ids,"split retention");
 sample(here,0);
 int changed=Phys::StreetBreak::trigger(63000,local({-7.5f,1.6f,-8.5f}));
 for(int n=0;n<18;n++){tick();eventCount=0;}
 sample(here,0);
 int cut=P::table[key].live;check(changed>0&&cut<raw,"damage invalidation");
 sample(away,1);sample(away,0);check(!P::table[key].ids,"evict damaged page");
 sample(here,0);check(P::table[key].live==cut,"damage after eviction");
 sample(here,1);toggleSplit();sample(away,0);check(!P::table[key].ids,"retire split view");
 clearWorld();sample(here,0);check(P::table[key].live==raw,"reset restores page");
 logline("BELL RESIDENCY PASS raw=%d afterDamage=%d greedySaved=%d loads=%d evictions=%d rebuilds=%d peakKiB=%.3f",
 raw,cut,merged,int(P::loads),int(P::evictions),int(P::rebuilds),P::peak/1024.);
}
struct ProcStats {Q cpu,ram;};
static ProcStats stats(){
 H kernel=GetModuleHandleA("kernel32.dll");
 auto times=(int(*)(H,Q*,Q*,Q*,Q*))GetProcAddress(kernel,"GetProcessTimes");
 auto mem=(int(*)(H,void*,U))GetProcAddress(kernel,"K32GetProcessMemoryInfo");
 Q begin=0,end=0,sys=0,app=0;
 struct Memory {U cb,faults;Q peak,resident,fields[7];} m{};m.cb=sizeof m;
 check(times&&times((H)-1,&begin,&end,&sys,&app)&&mem&&mem((H)-1,&m,sizeof m),"process sample");
 return {sys+app,m.resident};
}
static void benchmark(){
 bool haven=opt("--haven-bench")!=nullptr;
 bool london=opt("--borough-bench")!=nullptr;
 start();if(london){Menu::place(10);tick();eventCount=0;}
 if(haven){havenTravel();tick();eventCount=0;logline("HAVEN BENCH high=1 actors=%d",Actors::streetCars);}
 trace=make<Measure>(100000);
 const double duration=clamp(float(option("--seconds=",5)),2,12);
 const char* stages[]={"day","dusk","split","homes","indoor","car","jet","collapse","fire","plough","crash","reverse","fun",
  "homes-outside","home-inside","retail","metro","airport","docks","seafront","bridge","forest","aerial","central","office","castle","mews","market","farm","cathedral","seaside-dusk","port-dusk","airport-dusk","dunley","langsett","crofts","village","exchange","freight","shopping"};
 bool districts=haven&&opt("--districts");
 bool corner=haven&&opt("--corner");
 auto localShop=HighStreet::Haven::sample[18];
 auto localPlan=HighStreet::MerseyKit::plot(18,localShop.owner,true);
 auto front=localShop.f.sub(0,0,localPlan.setback());float radius=localPlan.half();
 if(corner)stages[7]="corner";
 Visibility06::portalCull=!opt("--plain-tunnel");
 for(int part=districts?13:0;part<(districts?int(sizeof(stages)/sizeof(*stages)):13);++part){
  if(districts&&opt("--metro-only")&&part!=16)continue;
  if((haven||london)&&!districts&&part>2&&part!=7)continue;
  bool backing=part==11;
  bool ram=part==10||part==12;
  if(opt("--reverse-only")&&!backing)continue;
  if(opt("--fun-only")&&part!=12)continue;
  funCarMode=part==12;
  if((opt("--load-only")&&part!=7)||(opt("--walk-only")&&part))continue;
  if(split!=(part==2))toggleSplit();
  Menu::act(part==1||(part>=30&&part<=32)?Menu::SUNSET:Menu::DAY);
  if(part>=5&&!districts){
   numEdits=0;replay=false;clearWorld();user.mode=0;if(london)spot(3);else if(haven)havenTravel();else visitStreet(part==6?2:0);
   if(ram){
    streetSelectCar(0);user.eye=local({-6.28f,1.132f,1.34f});user.yaw=0;user.v=38;
   }
   if(part==9||backing){
    streetSelectCar(0);user.eye=local({-8.53f,1.132f,3.27f});user.yaw=0;user.v=22;
    tick();eventCount=0;check(bellFrontage(63000)>0,"timed pub frontage");
    for(int i=0;i<479;i++){tick();eventCount=0;}
    if(backing){
     for(int j=0;j<98;j++){travel(1.f/60,0,0,false,false);tick();eventCount=0;}
     check(ab(user.v)<.5f&&!wheelState.panel.disabled,"reverse test starts at rest");
    }
    Road::ploughStats={};
   }
   if(part==8){
    Menu::act(Menu::SUNSET);
    auto& engine=Actors::dents[Actors::nRoad];engine.fire=.28f;engine.fuel=.57f;engine.wear=.56f;
   }
   if(part==5){
    streetSelectCar(0);check(user.mode==2,"sports car driver");
    user.eye=local({-39.f,1.132f,-.34f});user.yaw=1.57079633f;user.v=8;
   }
   if(part==6){
    streetVehicleToggle();check(Flight::active(),"runway boarding");
    Flight::plane.thrust=Flight::plane.pitchStick=1;
   }
   tick();eventCount=0;
  }
  auto position=[&](float t){
   if(london){
    if(part==7)return look({543+18*t,58,1470},{546,19,1340});
    return look({175-14*t,1.96f,302},{166-5*t,2.28f,286});
   }
   if(districts){
    using namespace HighStreet::Haven;
    auto path=[&](V a,V b,V delta){V u=merseyOrigin+delta*t;return look(u+a,u+b);};
    if(part==14||part==15||part==24){
     int n=part==14?3:part==15?14:26;
     auto a=sample[n];float z=HighStreet::MerseyKit::plot(n,a.owner,true).setback();
     return look(a.f.at(.3f*t,1.71f,z+.81f+2*t),a.f.at(.38f,1.39f,z+7));
    }
    switch(part){
    case 13:return path({-1004,2.1f,723},{-1020,3.2f,710},{-15,0,0});
    case 16:return path({-305.55f,-4.88f,42},{-300,-5,54},{0,0,5});
    case 17:case 32:return path({-2740,39,-2777},{-2640,4,-2855},{65,-23,0});
    case 18:case 31:return path({-857,20,3405},{-785,6,3461},{30,0,0});
    case 19:case 30:return path({715,2,3447},{655,2.38f,3436},{-14,0,0});
    case 20:return path({-65,5,23},{15,9,0},{21,1,1});
    case 21:return look(forestSpot+V{5-3*t,3.4f,5},forestSpot+V{-4,5,-6});
    case 22:return path({-484,128,530},{300,26,-150},{104,-13,-100});
    case 23:return path({-786,2.1f,414},{-780,4,366},{0,0,-8});
    case 25:return path({3528,96,-3182},{3520,90,-3275},{-9,-3,-28});
    case 26:return path({-383,26,106},{-310,7,21},{63,-12,0});
    case 27:return path({-492,2.1f,173},{-494,1.78f,217},{0,0,18});
    case 28:return path({2672,4,317},{2651,5,297},{-14,0,0});
    case 33:return path({1765,136,-3082},{1620,4,-3460},{-83,-34,-119});
    case 34:return path({-3342,130,-3836},{-3144,3,-4095},{112,-33,-72});
    case 35:return path({-4572,74,-3723},{-4506,5,-3892},{92,-18,-63});
    case 36:return path({3947,49,2005},{3873,3,1933},{-25,-21,-30});
    case 37:return path({-143,69,134},{346,19,-164},{23,-13,-41});
    case 38:return path({-504,134,3268},{-833,5,3420},{-292,-65,-26});
    case 39:return path({-546,45,413},{-541,7,174},{22,-13,-70});
    default:return path({292,3,-231},{300,17,-198},{12,0,-6});
    }
   }
   if(haven){
    if(split){guest={merseyOrigin+V{-343+12*t,1.8f,-241.7f},1.93f,.06f,0,0,1,true};Actors::guest=guest.eye;}
    if(part==7&&corner){
     auto view=look(front.at(-radius-4.18f,3.718f,-11.424f),front.at(-.846f,3.52f,1.321f));
     view.tanHalfY=.548f;return view;
    }
    if(part==7)return look(merseyOrigin+V{-380,4,8},merseyOrigin+V{-372,3.8f,-12});
    float x=-383+19*t;return look(merseyOrigin+V{x,1.76f,.51f},merseyOrigin+V{x+15,2.77f,-9.13f+2.3f*sinf(t*5.65f)});
   }
   if(split)guestPose(t);
   if(part==3)return view({1.04f,1.85f,-10.4f-19*t},{-5.6f,3.1f,-28.8f-19*t});
   if(part==4)return view({-16.84f+3*t,1.72f,-9.84f},{-13,1.45f,-15.7f});
   if(part==5)return getCamera();
   // A high pitch during rotation can point the cockpit entirely at sky.
   // Track from the front quarter to keep the runway and buildings in view.
   if(part==6){
    V p=Flight::plane.p;
    auto c=look(p+V{15.7f,6.62f,20.8f},p);c.tanHalfY=.4f;return c;
   }
   if(part==7)return wideCollapse();
   if(ram)return view({-.74f,3.81f+1.2f*t,-2.1f},{-6.28f,1.39f,-8.15f});
   if(part==9||backing){
    Camera c=look(user.eye+V{6.33f,2.25f,1.79f+t*.66f},user.eye+V{0,-.33f,-1.29f});c.tanHalfY=.45f;return c;
   }
   if(part==8)return view({-20.8f+1.3f*t,1.71f,-3.1f},{-15.71f,1.92f,2.84f});
   float x=-21+16.7f*t;
   return view({x,1.73f+.024f*sinf(41*t),.12f},{x+13,2.78f,-5.7f+3.2f*sinf(t*5.65f)});
  };
  if(london){
   user.eye=position(0).eye;user.mode=0;
   if(split){guest={{-158,49,316},-.59f,-.17f,0,0,0,false};Actors::guest=guest.eye;}
   frame(position(0),part==0?"london-walk":part==1?"london-dusk":part==2?"london-split":"london-towers");
  }
  if(districts){user.eye=position(0).eye;user.mode=0;
   for(int j=0;j<=10;j++){Camera pose=position(.1f*j);if(overlap(pose.eye,{.048f,.048f,.048f}))logline("HAVEN BLOCKED stage=%s step=%d",stages[part],j);}
   if(part==16&&opt("--metro-only"))simTick=180;
  }
  float startZ=user.eye.z;
  // Allocate targets, prime shader variants, then start the timed walk.
  for(int j=0;j<24;j++){render(position(0),true,0,0);SwapBuffers(dc);}
  targets();glFinish();
  int base=numFrames,baseTick=simTick;U baseFx=totalEvents;
  using namespace Render::StreetStream;
  requested=uploaded=0;calls=0;Render::StreetLight::uploads=0;
  ProcStats entry=stats();Q peak=entry.ram;
  double begin=now(),last=begin;
  while(numFrames<100000){
   int f=numFrames;
   pump();check(!quitFlag,"isolated run interrupted");
   if(f-base>=8)drainQuery(f-8);
   double before=now(),clock=before-begin;
   if(part==7&&f==base){
    if(corner){
     auto f=front;float r=radius;
     execute({simTick,0,f.at(-r+.728f,1.347f,.563f),f.at(.12f,.3f,8)-f.o,1.94f,.7f,0},true);
     execute({simTick,0,f.at(-r+.187f,1.421f,2.932f),f.at(7,.08f,0)-f.o,1.62f,.64f,0},true);
    }else if(london)scenario(5);else if(haven)havenStress();else stress();
   }
   int due=int(clock*60)+baseTick+1,steps=0,contacts=0;
   while(simTick<due&&steps<12){
    float age=(simTick-baseTick)/60.f;
    if(backing)travel(1.f/60,age<1.45f?-1.f:0.f,0,false,age>=1.45f);
    if((part==9||ram)&&user.mode==2)travel(1.f/60,ram&&age>=14.f/60&&age<.72f?1.f:0.f,0,false,false);
    if(part==5)travel(1.f/60,user.v<13?1.f:0.f,0,false,false);
    if(part==6){
     auto& a=Flight::plane;a.thrust=1;
     // Ease the controls towards an 18 degree climb after rotation.
     a.pitchStick=a.grounded?1.f:clamp(2.7f*(.314f-a.pitch)-.49f*a.pitchRate,.046f,.52f);
     a.bankStick=!a.grounded&&age>4.38f?.39f:0;
    }
    tick();++steps;contacts+=Phys::contacts;
   }
   Phys::blend=clamp(float(clock*60+baseTick-simTick+1),0,1);
   Camera cam=position(float(clock/duration));pointCamera(cam,false);
   double t1=now();
   collect(cam);Terrain::draw();Details::draw();Furniture::draw();ClutterHouses::draw();Actors::draw();carDraw();
   check(!overflowCount,"street overflow");
   double t2=now();
   startQ(0x88bf,timeQueries[f%8]);
   scene(cam);ui(float((f-base)/mx(.001f,float(clock))),false);
   endQ(0x88bf);
   double t3=now();
   if(prevFrame){
    U status=waitSync(prevFrame,1,5000000000ULL);
    check(status==0x911a||status==0x911c,"street GPU fence");freeSync(prevFrame);
   }
   prevFrame=fenceSync(0x9117,0);
   check(SwapBuffers(dc)&&!glGetError(),"street present");
   double end=now();
   auto& r=trace[numFrames++];
   r={stages[part],(end-last)*1000,(t3-before)*1000,0,(t1-before)*1000,(t2-t1+otherCull06)*1000,(t3-t2-otherCull06)*1000,0,end-begin,(end-t3)*1000,
    simTick,steps,Phys::moving,Phys::sleeping,Phys::pieces,Phys::towers,contacts,submitted,staticCount,Jobs::peak,Actors::vehicles,Actors::people,eventCount,due-simTick};
   r.light=Render::GPU::nearLamps;r.panes=Render::GPU::nearPanes;r.flakes=Render::GPU::activeFlakes;r.queued=Phys::queuedStructure();
   eventCount=0;last=end;
   if((f-base)%16==0){auto s=stats();if(s.ram>peak)peak=s.ram;}
   if(end-begin>=duration)break;
  }
  glFinish();for(int j=numFrames-8>base?numFrames-8:base;j<numFrames;j++)drainQuery(j);
  ProcStats exit=stats();if(exit.ram>peak)peak=exit.ram;
  if(GpuCull06::enabled){
   using namespace Render::GPU;
   MemoryBarrier(0x200); // GL_BUFFER_UPDATE_BARRIER_BIT, outside timer
   U drawn[2]={};
   for(int e=0;e<=int(split);e++){
    GpuCull06::IndirectArgs args{};
    BindBuffer(0x8f3f,GpuCull06::argsBuffer[e]);
    GetBufferSubData(0x8f3f,0,sizeof(args),&args);drawn[e]=args.instanceCount;
    if(!drawn[e]||args.count!=18||drawn[e]>U(submitted))
     logline("BELL CULL invalid stage=%s eye=%d count=%u drawn=%u submitted=%d",stages[part],e,args.count,drawn[e],submitted);
    check(args.count==18&&drawn[e]>0&&drawn[e]<=U(submitted),"GPU cull result");
   }
   BindBuffer(0x8f3f,0);
   logline("BELL INDIRECT stage=%s total=%d left=%u right=%u",stages[part],submitted,drawn[0],drawn[1]);
  }
  double seconds=last-begin;
  int frames=numFrames-base;check(frames>0,"benchmark capacity");
  double cpu=0,gpu=0;int moving=0,flakes=0;
  for(int i=base;i<numFrames;i++){
   auto& r=trace[i];cpu+=r.cpu;gpu+=r.gpu;
   if(r.air>moving)moving=r.air;if(r.flakes>flakes)flakes=r.flakes;
  }
  if(part==9){
   auto& p=Road::ploughStats;
   logline("BELL TIMED PLOUGH hits=%d sleeping=%d lifts=%d speed=%.2f",p.hits,p.sleepers,p.lifts,user.v);
   check(p.hits&&p.sleepers&&user.v<.5f,"timed plough verified");
  }
  if(backing){
   logline("BELL TIMED REVERSE dist=%.3f hits=%d",user.eye.z-startZ,Road::ploughStats.hits);
   check(user.eye.z>startZ+5.f&&Road::ploughStats.hits>0,"reverse clear of the pub");
  }
  if(ram){
   auto& a=CarCuts::past[Coach::streetType(7)];
   logline("BELL TIMED CRASH cuts=%d engine=%.3f moving=%d",a.cuts,a.engine,moving);
   check(a.cuts>0&&moving>50,"timed car fracture");
  }
  if(districts&&part==16&&opt("--metro-only")){int previous=simTick;simTick=180;frame(position(.5f),Visibility06::portalCull?"tube-culled":"tube-untrimmed");simTick=previous;}
  if(haven&&part==7){check(moving>100,"haven bearing collapse");frame(position(1),corner?"corner-settled":"settled");}
  if(london&&part==7){check(moving>100,"London tower collapse");frame(position(1),"london-collapse");}
  if(!london&&!haven&&part==7)for(int i=0;i<3;++i)check(Phys::StreetBreak::report(63000+i),"benchmark partial collapse");
  if(part==5||part==6)frame(position(1),part==5?"drive":"departure");
  if(part==5)logline("BELL RUN car_x=%.3f speed=%.3f",user.eye.x,user.v);
  if(part==6){
   auto& a=Flight::plane;
   logline("BELL FLIGHT end_x=%.3f altitude=%.3f speed=%.3f grounded=%d crash=%d pitch=%.3f bank=%.3f",a.p.x,a.p.y,len(a.v),a.grounded,a.crashed,a.pitch,a.bank);
   check(!a.crashed&&(duration<5||!a.grounded),"flight benchmark");
  }
  namespace Pages=Visibility06::StreetPages;
  logline("BELL PERF stage=%s frames=%d ticks=%d seconds=%.4f fps=%.2f cpu_submit_ms=%.3f gpu_ms=%.3f process_cores=%.2f rssMiB=%.2f peakMiB=%.2f peakMoving=%d peakFlakes=%d events=%u",
   stages[part],frames,simTick-baseTick,seconds,frames/seconds,cpu/frames,gpu/frames,(exit.cpu-entry.cpu)*1.e-7/seconds,exit.ram/1048576.,peak/1048576.,moving,flakes,totalEvents-baseFx);
  logline("BELL CACHE stage=%s requestedKB=%.2f uploadedKB=%.2f calls=%d cacheKiB=%.2f loads=%d evictions=%d rebuilds=%d hits=%d merged=%d aoUploads=%d",
   stages[part],requested/1024./frames,uploaded/1024./frames,calls,Pages::bytes/1024.,int(Pages::loads),int(Pages::evictions),int(Pages::rebuilds),Pages::hits,Pages::savings,Render::StreetLight::uploads);
 }
 profileWrite();
}
}
