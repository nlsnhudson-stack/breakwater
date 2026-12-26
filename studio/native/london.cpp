#include "win.h"
// The new game keeps a folder of its own, marked by this file. Started from
// there it is always the new map, whatever it was started with.
bool ownGame(){static int own=-1;if(own<0){H f=openf("breakwater.game");own=opt("--map")||valid(f);if(valid(f))closef(f);}return own>0;}
#include "screen.inc"
#include "quality.inc"
namespace Terrain{bool hide(int,V);bool ignore(int);}
#define LONDON_PLUS 1
#define LONDON_BOROUGHS 1
constexpr V streetOrigin={0,0,5376};
bool streetMode,merseyMode,skiptonMode;
// A map made in Studio, on its own. Its streets use the engine's street rules
// and Kingshaven's 28 vehicle designs.
bool mapMode;
inline bool cityFleet(){return merseyMode||mapMode;}
constexpr V merseyOrigin={0,0,11264},skiptonOrigin={0,0,-13312};
namespace Figures{static void begin();}
namespace Live{namespace SoundScene{void tap(int kind,V p,float gain,float tone);}namespace Crowd{void alarm(V p,float r,int kind);void blast(V p,float r);void shot(V from,V to);void swing(V eye,V dir);void step();static void clearAll();}}
#include "city.inc"
#if __has_include("streets.inc")
#include "streets.inc"
#include "studio_surface.inc"
#include "highstreet.inc"
// Render-only finish tags. The low 24 bits and all saved paints keep their layout.
static inline U facadeInk(const Box& b){
 U owner=b.group/100;
 if(londonBase&&owner&&owner<94000&&!(b.flags&~511u)&&((b.flags&255)==3||(b.flags&255)==5)){
  namespace L=Details::Joinery06::London;
  const auto& p=L::plots[L::slot(owner)];
  if(p.finish){
   if((b.flags&255)==3)return b.rgb|(U(p.finish)<<28);
   if(b.s.y>1.12f&&b.s.y<2.30f&&mx(b.s.x,b.s.z)>.74f&&mn(b.s.x,b.s.z)<.32f)
    return b.rgb|(U(1+p.pattern)<<28);
  }
 }
 if((b.flags&255)==3&&(b.rgb&0x70000000u))return b.rgb;
 if(owner>=70000&&owner<95000&&(b.flags&255)==3)return b.rgb|(U(1+HighStreet::hash(owner)%6)<<28);
 U i=owner-63000u;
 return (b.flags&255)==3 && i<sizeof(HighStreet::masonry)/sizeof(HighStreet::masonry[0])
   ? b.rgb|(U(1+HighStreet::masonry[i].finish)<<28):b.rgb;
}
#include "street_airfield.inc"
#endif
#include "physics.inc"
static float groundY(V p,float down);
#include "terrain.inc"
// The ground as it is now, craters and all. floorY knows nothing of a road that
// has been dug up: all of that slab counts as gone.
static float groundY(V p,float down){return Terrain::floor(p,down,floorY(p,down));}
namespace StudioView {
 // Items moved outside their original visibility tiles need a separate list.
 static Draw* changes;
 static int changed;
 static void appendChanges(){
  if(changed>MAX_DRAW-submitted)fail("Studio draw limit");
  if(changed){memcpy(visible+submitted,changes,changed*sizeof(Draw));submitted+=changed;}
 }
}
#include "renderer.inc"
#include "figures.inc"
#include "gestures.inc"
#include "furniture.inc"
#include "clutter_houses.inc"
#include "london_boroughs.inc"
#include "coach.inc"
namespace Audio {void parkedFlash(V);}
namespace Live {extern int motorChoice;namespace CarCuts {static void buckle(U,V,V,float);}}
#include "actors.inc"
// Tell the water shader the outline of each ship drawn in Studio.
static void Render::GPU::hullOutlines(){
 namespace K=Actors::MarineKit;
 for(int k=0;k<K::Own::count;k++){
  auto& h=*K::Own::designs[k].head;
  const float low=h.level[1],mid=mn(0,h.deck*.5f);
  for(int i=0;i<K::Own::ribs;i++){float x=h.half*(2.f*i/(K::Own::ribs-1)-1);auto& d=K::Own::designs[k];Uniform3f(250+k*32+i,d.breadth(x,low),d.breadth(x,mid),d.breadth(x,h.deck));}
  Uniform3f(506+k,low,mid,h.deck);Uniform3f(514+k,h.half,h.hold[2],h.hold[3]);
 }
}
void HighStreet::Courts::reserveParking(){
 for(auto& p:Actors::parking)Infill::mark(p.x*.001f,p.z*.001f,3.7f,3.7f,255);
}
#if __has_include("audio.inc")
#include "audio.inc"
#else
namespace Audio {void init(){}void update(Camera,Puff*,int,int,float,float){}void shutdown(){}}
#endif
#include "typography.inc"
#include "game.inc"
// Dynamic actors live outside the masonry density grid. Pass their oriented
// ground footprints in the same per-eye constants as the local light sources.
void Render::GPU::carLighting(Frame& data){
 using namespace Live;
 if(!streetMode&&user.mode==2){
  auto& t=Coach::Street::plan(Road::spec(motorChoice).mesh);V dir=forward(user.yaw);
  data.streetCar[0]={user.eye-V{0,1.132f,0},t.l};
  data.streetCar[1]={{dir.x,wheelState.panel.disabled?0.f:1.f,dir.z},t.w};return;
 }
 if(!Actors::streetInstalled)return;
 int packed=0;for(int j=0;j<Actors::streetCars;j++){
  int i=Actors::nRoad+j;
  auto& a=Actors::states[i];const auto& car=Coach::Street::plan(Actors::seeds[i].kind);
  bool driving=a.hidden&&user.mode==2;
  if(a.hidden&&!driving)continue;
  V foot=driving?user.eye-V{0,1.132f,0}:a.p;
  V dir=driving?forward(user.yaw):a.dir;
  if(len(data.eye-foot)>63.f)continue;
  if(packed>=8)break;
  data.streetCar[2*packed]={foot,car.l};
  data.streetCar[2*(packed++)+1]={{dir.x,driving&&!wheelState.panel.disabled?1.f:0.f,dir.z},car.w};
 }
}
void render(Camera,bool,float,float);
#include "menu.inc"
#include "sound_scene.inc"
using namespace Live;
#include "tests.inc"
#include "flight_checks.inc"
#include "aircraft_traffic_checks.inc"
#include "structure_checks.inc"
#include "cut_checks.inc"
#include "motor_checks.inc"
void targets(){
 using namespace Render::GPU;
 auto read=(void(*)(U,int,U,int*))glproc("glGetTexLevelParameteriv");
 if(!read)fail("get render target");
 int rect[4];glGetIntegerv(0xba2,rect);int xy[6];
 U ids[]={colourTex,zTex,shadowTex};
 for(int i=0;i<3;i++){
  BindTexture(TEX,ids[i]);read(TEX,0,0x1000,xy+i*2);read(TEX,0,0x1001,xy+i*2+1);
 }
 #ifdef CASCADE06
 int wide[2];BindTexture(TEX,wideShadowTex);read(TEX,0,0x1000,wide);read(TEX,0,0x1001,wide+1);
 if(wide[0]!=WIDE_SHADOW||wide[1]!=WIDE_SHADOW)fail("wide shadow pixels");
 logline("SUN wide=%dx%d",wide[0],wide[1]);
 #endif
 BindTexture(TEX,0);
 logline("PIXELS viewport=%dx%d colour=%dx%d depth=%dx%d sun=%dx%d",rect[2],rect[3],xy[0],xy[1],xy[2],xy[3],xy[4],xy[5]);
 // A HUD overlay restores the full output viewport after both half-width framebuffers.
 const int half=(split&&(!Menu::page||Menu::localPanel()))?W/2:W;const bool scaled=Quality::lines()!=Ht;
 const int wideNow=scaled?int(half*Quality::scale()+.5f):half,high=scaled?int(Ht*Quality::scale()+.5f):Ht;
 if((rect[2]!=W&&!(split&&rect[2]==W/2))||rect[3]!=Ht||xy[0]!=wideNow||xy[1]!=high||xy[2]!=wideNow||xy[3]!=high||xy[4]!=SHADOW||xy[5]!=SHADOW||glGetError())fail("target size");
}
float drawTime(){return (simTick-1+Phys::blend)/60.f;}
void ui(float fps,bool clean){if(!clean)Menu::hudPaint(fps);}
struct Measure{const char*stage;double ms,cpu,gpu,physics,cull,draw,trigger,wall,wait;int tick,steps,air,rest,members,towers,contacts,submitted,base,threads,cars,people,fx,backlog,shards,light,panes,grass,furniture,blades,leaves,flakes,activeOwners,queued,headers,jobs,blocks;double joined;};
Measure* trace;int numFrames;
void profileWrite(){
 H out=openf("frames.csv",true);if(!valid(out))fail("trace");
 const char*title="stage,frame,interval_ms,cpu_ms,gpu_ms,simulation_ms,visibility_ms,submission_ms,trigger_ms,wall_s,tick,steps,moving,sleeping,members,owners,contacts,render_rows,static_rows,parallel_peak,vehicles,people,bursts,backlog_ticks,wait_ms,live_shards_upper,local_lights,panes,grass_roots,fitted_props,grass_blades,leaf_clusters,frustum_shards,moving_owners,structural_jobs,header_jobs,job_groups,chunks,join_ms\n";
 put(out,title,U(strlen(title)));
 char line[560];double sec=0;int peak=0;
 for(int i=0;i<numFrames;i++){
  auto&r=trace[i];sec+=r.ms*.001;if(r.air>peak)peak=r.air;
  int n=sprintf(line,"%s,%d,%.4f,%.4f,%.4f,%.4f,%.4f,%.4f,%.4f,%.6f,%d,%d,%d,%d,%d,%d,%d,%d,%d,%d,%d,%d,%d,%d,%.4f,%d,%d,%d,%d,%d,%d,%d,%d,%d,%d,%d,%d,%d,%.4f\n",r.stage,i,r.ms,r.cpu,r.gpu,r.physics,r.cull,r.draw,r.trigger,r.wall,r.tick,r.steps,r.air,r.rest,r.members,r.towers,r.contacts,r.submitted,r.base,r.threads,r.cars,r.people,r.fx,r.backlog,r.wait,r.shards,r.light,r.panes,r.grass,r.furniture,r.blades,r.leaves,r.flakes,r.activeOwners,r.queued,r.headers,r.jobs,r.blocks,r.joined);put(out,line,n);
 }
 closef(out);
 logline("RESULT frames=%d seconds=%.4f sim=%.4f peak=%d moving=%d rest=%d rows=%d hits=%d hash=%08x overflow=%d",numFrames,sec,simTick/60.,peak,Phys::moving,Phys::sleeping,Phys::pieces,toolHits,Phys::digest(),overflowCount);
}
double otherCull06;
// Both listeners may be on one airframe. Pick the strongest real leak
// instead of doubling the level for two seats in the same cabin.
float windMix06(){
 float strength=0,pan=0,weight=0;
 for(int who=0;who<=int(split);who++){
  auto a=Flight::aboard(who);if(!a||!a->tears)continue;
  float size=0,side=0;
  for(int i=0;i<a->tears;i++){
   auto& t=a->hole[i];float area=Flight::openArea06(*a,i);
   // Faint rush for a chip. Saturate on multiple open panels.
   float proximity=a->walkers[who].inside?1.f/(1.f+.063f*len(t.p-a->walkers[who].local)):.45f;
   float influence=mn(5.f,area)*proximity;
   size+=influence;side+=influence*clamp(t.p.x/mx(.15f,Flight::cabin[a->model].half),-1,1);
  }
  float velocity=clamp((len(a->v)-4.f)/111.f,0,1);
  float power=velocity*(size/(size+1.f))*clamp(.94f+.00034f*a->p.y,.91f,1.05f);
  float location=clamp(side/mx(.01f,size),-1,1);
  pan+=power*(split?((who?.42f:-.42f)+.29f*location):.66f*location);
  strength=mx(strength,power);weight+=power;
 }
 Audio::wind06(strength,pan/mx(.001f,weight));return strength;
}
static U vehiclesNear(V p,float reach){
 U h=0;
 for(int i=0;i<Actors::nRoad+Actors::parkCount;i++){
  const auto& a=Actors::states[i];if(a.hidden)continue;
  V d=a.p-p;if(ab(d.x)>reach||ab(d.z)>reach||ab(d.y)>18)continue;
  int k[5]={i+1,int(a.p.x*128),int(a.p.y*128),int(a.p.z*128),int(a.dir.x*512)+4096*int(a.dir.z*512)};
  for(int v:k)h=(h^U(v))*16777619u;
  h|=1u;
 }
 return h;
}
// Boxes round whatever moves, for the steady picture.
static void movers(V eye,bool guest){
 using Render::GPU::Settle::mover;if(!guest)++Render::GPU::Settle::frameNo;
 for(int j=Actors::firstCar(),first=j-700;j<Actors::endCars();j++){
  const auto& a=Actors::states[j];if(a.hidden)continue;const V d=a.p-eye;if(d.x*d.x+d.z*d.z>420*420)continue;
  const int kind=int(Actors::seeds[j].kind);const float h=Actors::shellHeight(kind)*.5f+.2f;mover(j-first,a.p+V{0,h+.04f,0},{Actors::halfLength(kind)+.25f,h,Actors::halfWidth(kind)+.3f},a.dir);
 }
 if(user.mode==2)mover(4020,user.eye+V{0,-.2f,0},{3.4f,.92f,3.4f},{cosf(user.yaw),0,-sinf(user.yaw)});
 static float drawn[2];const float at=drawTime(),step=clamp(at-drawn[guest],0,.1f);drawn[guest]=at;
 for(int q=0;q<Phys::live06.n&&step>0;q++){
  const auto& b=Phys::bodies[Phys::live06[q]];if(b.first<0||b.pinned||dot(b.v,b.v)<.5f)continue;const float r=mx(b.half.x,mx(b.half.y,b.half.z));if(r<.22f)continue;
  const V d=b.p-eye;const float far=dot(d,d);if(far>260*260||far>r*r*90000)continue;const float w=r+.1f;Render::GPU::Settle::moving(b.p,{w,w,w},b.v*step);
 }
 auto plane=[&](int name,const Flight::State& a){if(!a.exists)return;const auto q=a.orient();const V f=q.rotate({0,0,-1});const float s=Flight::span(a.model)*.56f;mover(name,a.p,{s*1.25f,mx(3.f,s*.42f),s*1.1f},f);};
 for(U i=0;i<World::air.jets&&i<4;i++)plane(4000+int(i),Flight::Airline::live.jets[i]);
 for(int k=0;k<2;k++)if(Flight::aboard(guest)!=(k?&Flight::second:&Flight::plane)||third06[guest])plane(4010+k,k?Flight::second:Flight::plane);
}
void scene(Camera cam){
 Render::vehicleMotion=vehiclesNear;
 Render::crewHook=Models06::draw;Render::damageHook=Flight::Feed06::renderFeed;
 otherCull06=0;Flight::windCount06=0;
 StudioView::appendChanges();
 Render::viewLeft=0;
 if(mapMode)movers(cam.eye,false);
 if(mapMode)Render::GPU::Settle::held=Flight::aboard(0)?90.f:user.mode==2?14.f:2.5f;
 Render::frame(cam,split?W/2:W,Ht,visible,submitted,events,eventCount,drawTime());
 if(split){
  Camera other=guestView();if(mapMode)other=Arsenal::shaken(other,1);
  int first=submitted,base=staticCount,car=Actors::vehicles,ped=Actors::people;
  double startCull=now();collect(other,1);Terrain::draw();Details::draw();Furniture::draw();ClutterHouses::draw();Actors::draw();carDraw();
  otherCull06=now()-startCull;
  if(isTest&&overflowCount)fail("second view submission limit");
  Render::viewLeft=W/2;
  if(mapMode)movers(other.eye,true);
  if(mapMode)Render::GPU::Settle::held=Flight::aboard(1)?90.f:2.5f;
  Render::frame(other,W/2,Ht,visible,submitted,events,0,drawTime());
  Render::viewLeft=0;
  submitted+=first;staticCount+=base;Actors::vehicles+=car;Actors::people+=ped;
 }
}
void render(Camera cam,bool showHud,float fps,float dt){
 #ifdef TEST_NATIVE06
 double startCollect=now();
 #endif
 if(mapMode)cam=Arsenal::shaken(cam,0);
 collect(cam);double t0=now();Terrain::draw();Details::draw();Furniture::draw();ClutterHouses::draw();Actors::draw();carDraw();Visibility06::other[0]+=now()-t0;
 #ifdef TEST_NATIVE06
 double afterCollect=now();Monitor06::frame.bursts=eventCount;
 #endif
 scene(cam);
 #ifdef TEST_NATIVE06
 Monitor06::frame.cull=(afterCollect-startCollect+otherCull06)*1000;
 #endif
 if(showHud)ui(fps,false);
 if(Menu::localPanel())Menu::paint();
 #ifdef TEST_NATIVE06
 double soundStart=now();Monitor06::frame.scene=(soundStart-afterCollect-otherCull06)*1000;
 #endif
 if(!isTest){windMix06();Marine::sounds(cam);}
 if(!isTest&&mapMode)SoundScene::gather(cam,dt);
 if(!isTest)Audio::update(cam,events,eventCount,Phys::moving,Flight::active()?Flight::plane.rpm*39:user.mode==2?ab(user.v):0.f,dt);
 #ifdef TEST_NATIVE06
 Monitor06::frame.sound=(now()-soundStart)*1000;
 #endif
 eventCount=0;
}
void drainQuery(int index){Q elapsed=0;getQ(timeQueries[index%8],0x8866,&elapsed);trace[index].gpu=elapsed*.000001;}
static void airApproach(){
 if(!split)toggleSplit();
 int mode=Flight::startMode;Flight::startMode=0;
 Flight::launch(0,2);Flight::launch(1,2);Flight::startMode=mode;
 auto& a=Flight::plane;auto& b=Flight::second;
 a.p={0,230,1876};b.p={0,230,1604};a.yaw=0;b.yaw=3.14159265f;
 a.v={0,0,-107};b.v={0,0,107};user.eye=a.p;guest.eye=b.p;user.yaw=0;guest.yaw=b.yaw;
}
static bool fleetMoving(){
 for(int i=0;i<Flight::totalPlanes();i++){
  auto& a=Flight::at(i);if(!a.exists)continue;
  if(a.crashed&&(len(a.v)>.15f||len(a.omega)>.05f))return true;
  for(int k=0;k<a.looseCount;k++){
   auto& d=a.fittings[k].body;if(d.away==1&&(len(d.v)>.15f||len(d.omega)>.05f))return true;
  }
  for(auto& d:a.piece)if(d.away==1&&(len(d.v)>.15f||len(d.omega)>.05f))return true;
 }
 return false;
}
void drawCase(int count,bool shortRun){
 const bool extreme=opt("--extreme")!=nullptr;
 const bool diagnostics=opt("--diagnose")!=nullptr, oneStep=opt("--one-step")!=nullptr;
 double start=now(),last=start;
 const bool duo=opt("--duo-air")!=nullptr,tour=opt("--tour")!=nullptr,impact=duo||opt("--impact")!=nullptr;
 int startDamage=shortRun?45:720,limit=tour?1500:startDamage+(shortRun?240:3600),quiet=0;
 bool impacted=false,secondary=false,firstHit=false;
 const bool sync=opt("--sync")!=nullptr,street=opt("--breach")!=nullptr;
 logline("TEST owners=%d sync=%d street=%d fixed_hz=60 force_one_step_per_frame=%d",count,sync,street,oneStep);
 trace=make<Measure>(30000);
 while(numFrames<30000){
  pump();if(quitFlag)break;
  Jobs::peak=Jobs::batches=Jobs::blocks=0;Jobs::joinWall=0;triggerCost=0;
  int frame=numFrames;double frameTime=now();
  if(frame>=8)drainQuery(frame-8);
  // Fixed 60 Hz simulation driven by real elapsed time. Preserve excess work.
  double clock=(now()-start)*60;int due=(diagnostics||oneStep)?simTick+1:int(clock)+1;
  int steps=0,contacts=0;double before=now();
  const char *stage=simTick<240?"estate":simTick<480?"westminster":"aerial";
  if(shortRun)stage="aerial";
  if(impacted)stage=(Phys::moving||Phys::queuedStructure()||Phys::hasCutJobs()||quiet<4)?"damage":"settled";
  while(simTick<due&&steps<12){
   if(tour){
    if(simTick<360){
     if(!simTick){Flight::startMode=2;Flight::spawn(2);}
    }else if(simTick<720){
     if(simTick==360){Flight::leave();Render::weather=2;}
     float t=(simTick-360)/360.f;
     face({-543+19*t,1.95f,-415},{-514,4.14f,-416});
    }else if(simTick<960){
     Render::weather=0;
     float t=(simTick-720)/240.f;
     face({488.93f,5.53f,1339.619f},{483,4.9f,1336+t*4});
    }else if(simTick<1200){
     if(simTick==960)spot(9);travel(1.f/60,1,.07f,true,false);
    }else{
     if(simTick==1200)Flight::parkTest(1);
    }
    tick();++steps;contacts+=Phys::contacts;continue;
   }
   if(simTick==0){spot(shortRun?3:1);}
   if(!shortRun){
    if(simTick<240){user.yaw=.53f+.0012f*simTick;user.pitch=.143f;travel(1.f/60,1,.2f,false,false);}
    if(simTick==240){spot(4);stage="westminster";}
    if(simTick>=240&&simTick<480){float s=(simTick-240)/240.f;face({-158-37*s,49-16*s,316-45*s},{-266,24,175});}
    if(simTick==480){
     if(street){face({488,1.8f,1349},{488,1.8f,1341},true);groundUser(user.eye,1);}
     else spot(3);stage="aerial";
    }
    if(street&&simTick>=480&&simTick<startDamage){
     travel(1.f/60,simTick<544?1:0,0,false,false);
    }
   }
   if(simTick==startDamage){
    impacted=true;stage="damage";int priorHits=toolHits;
    if(street){pointCamera(getCamera(),false);if(!strike(2.3f))fail("local break");}
    else if(duo){airApproach();secondary=true;}
    else if(impact){Flight::estateTest(2);secondary=true;}
    else {
     scenario(count);
     if(extreme){bringDown(11573);bringDown(12124);bringDown(12148);}
    }
    logline("TRIGGER tick=%d owners=%d affected=%d moving=%d pieces=%d cost_ms=%.3f",simTick,Phys::towers,toolHits-priorHits,Phys::moving,Phys::pieces,triggerCost);
    if(!impact&&!street&&Phys::towers<count)fail("structures not released");
   }
   if(street&&impacted&&simTick<startDamage+320){
    travel(1.f/60,simTick<startDamage+60?-.55f:0,0,false,false);
    if((simTick-startDamage)%60==30){user.yaw+=.13f;pointCamera(getCamera(),false);strike(3.4f);}
   }
   if(extreme&&simTick>startDamage&&simTick<=startDamage+900&&(simTick-startDamage)%45==0){
    int j=(simTick-startDamage)/45;
    constexpr V marks[]={{493,0,1333},{535,0,1331},{572,0,1320},{565,0,1388},{600,0,1385}};
    V p=marks[j%5];pointCamera(look(p+V{4,88,3},p),false);
    int n=strike(5.7f);quiet=0;
    logline("SUSTAIN tick=%d index=%d hits=%d moving=%d",simTick,j,n,Phys::moving);
   }
   if(!impact&&!shortRun&&simTick==startDamage+320){
    secondary=true;stage="damage";quiet=0;
    Camera cam=street?getCamera():look({494,68,1336},{493,1,1336});pointCamera(cam,false);
    // direct second hit against actual debris
    int result=strike(6.f);logline("RUBBLE retarget %d row=%d h=%.2f affected=%d",simTick,aimRow,aimPoint.y,result);
   }
   tick();++steps;contacts+=Phys::contacts;
   if(impact&&impacted&&!firstHit&&(Flight::plane.impacts||Flight::plane.crashed||Flight::contacts.incidents)){
    firstHit=true;
    logline("TOUCH tick=%d frame=%d impacts=%d incidents=%d moving=%d",simTick,frame,Flight::plane.impacts,Flight::contacts.incidents,Phys::moving);
   }
   if(duo&&simTick>startDamage&&simTick%300==0){
    for(int i=0;i<2;i++){
     auto& f=Flight::at(i);float speed=len(f.v),turn=len(f.omega);int last=0;
     for(int j=1;j<Flight::fragmentCount;j++){auto& d=f.piece[j];if(d.away==1){speed=mx(speed,len(d.v));turn=mx(turn,len(d.omega));if(len(d.v)>.15f||len(d.omega)>.05f)last=j;}}
     logline("FALL tick=%d air=%d y=%.2f hull_speed=%.3f hull_turn=%.3f fastest=%.3f angular=%.3f last=%d rubble=%d",simTick,i,f.p.y,len(f.v),len(f.omega),speed,turn,last,Phys::moving);
    }
   }
   if(impacted&&(!extreme||simTick>startDamage+900)&&(!impact||!fleetMoving())&&(!impact||simTick>startDamage+(duo?700:300))&&Phys::moving==0&&!Phys::queuedStructure()&&!Phys::hasCutJobs())quiet++;else quiet=0;
  }
  if(impact&&impacted&&simTick<startDamage+300)stage="damage";
  if(tour)stage=simTick<=360?"flyby":simTick<=720?"carnaby":simTick<=960?"interior":simTick<=1200?"grass":"skid";
  if(diagnostics){
   eventCount=0;
   if(simTick>=limit||(!shortRun&&secondary&&quiet>=600)){
    logline("DIAG ticks=%d quiet=%d active=%d sleeping=%d members=%d digest=%08x",simTick,quiet,Phys::moving,Phys::sleeping,Phys::pieces,Phys::digest());
    for(int i=0;i<Phys::bodies.n;i++){
     auto&b=Phys::bodies[i];if(b.asleep)continue;
     auto&a=Phys::answers[i];
     logline("body %d at %.2f %.2f %.2f vel %.3f %.3f %.3f angular %.2f %.2f force %.3f offset %.4f n %d floor %d quiet %d rest %d support %d",i,b.p.x,b.p.y,b.p.z,b.v.x,b.v.y,b.v.z,b.spin,b.roll,a.force,len(a.offset),a.count,int(a.floor),b.quiet,b.rest,a.support);
    }
    break;
   }
   continue;
  }
  if(street&&simTick>=480&&!impacted)stage="approach";
  if(street&&impacted&&simTick>startDamage+412&&simTick<startDamage+655){
   float t=clamp((simTick-startDamage-412)/242.f,0,1);
   face({488+98*sinf(t*3.14159265f),8+38*sinf(t*3.14159265f),1362+148*sinf(t*3.14159265f)},{490,5,1336});
   stage="return";
  }
  Phys::blend=oneStep?1.f:clamp(float(clock-simTick+1),0,1);
  double t1=now();Camera cam=impact&&impacted&&!duo?look({535,31,1365},{493,18,1333}):getCamera();pointCamera(cam,false);
  collect(cam);Terrain::draw();Details::draw();Furniture::draw();ClutterHouses::draw();Actors::draw();carDraw();double t2=now();
  if(overflowCount)fail("submission limit");
  int bursts=eventCount;
  startQ(0x88bf,timeQueries[frame%8]);
  scene(cam);eventCount=0;
  ui(frame?float(frame/(last-start)):0,false);
  endQ(0x88bf);double t3=now();if(sync)glFinish();if(!frame)targets();
  if(prevFrame){U status=waitSync(prevFrame,1,5000000000ULL);if(status!=0x911a&&status!=0x911c)fail("GPU fence");freeSync(prevFrame);}
  prevFrame=fenceSync(0x9117,0);
  if(!SwapBuffers(dc))fail("present");double end=now();
  U err=glGetError();if(err){logline("OpenGL %x",err);fail("GL during benchmark");}
  auto&r=trace[numFrames++];r={stage,(end-last)*1000,(t3-frameTime)*1000,0,(t1-before)*1000,(t2-t1+otherCull06)*1000,(t3-t2-otherCull06)*1000,triggerCost,end-start,(t3>t2?(end-t3)*1000:0),simTick,steps,Phys::moving,Phys::sleeping,Phys::pieces,Phys::towers,contacts,submitted,staticCount,Jobs::peak,Actors::vehicles,Actors::people,bursts,due-simTick};
  r.joined=Jobs::joinWall*1000;r.jobs=Jobs::batches;r.blocks=Jobs::blocks;
  r.activeOwners=Phys::activeOwners;r.queued=Phys::queuedStructure();r.headers=Phys::Header::pending.n;
  r.light=Render::GPU::nearLamps;r.panes=Render::GPU::nearPanes;r.grass=Terrain::visibleGrasses;r.furniture=Furniture::fitted;r.blades=Terrain::bladeCount;r.leaves=Terrain::leafCount;r.flakes=Render::GPU::activeFlakes;
  for(int k=0;k<Render::GPU::used;k++){auto&b=Render::GPU::history[k];float age=drawTime()-b.birth;r.shards+=b.mat==257?0:age<1.22f?48:((b.mat&255)==7&&age<2.26f?9:0);}
  last=end;
  if(simTick>=limit||(!shortRun&&secondary&&quiet>=600))break;
 }
 if(diagnostics)return;
 glFinish();for(int j=numFrames>8?numFrames-8:0;j<numFrames;j++)drainQuery(j);
 if(duo){
  auto& a=Flight::plane;auto& b=Flight::second;
  logline("AIR TEST split=%d incidents=%d damaged=%d/%d parts=%d/%d speed=%.3f/%.3f moving=%d",int(split),Flight::contacts.incidents,a.crashed,b.crashed,a.breaks,b.breaks,len(a.v),len(b.v),int(fleetMoving()));
  if(!split||!a.crashed||!b.crashed||!Flight::contacts.incidents)fail("dual impact");
 }
 logline("END quiet_ticks=%d secondary=%d",quiet,secondary);profileWrite();
}
void pictures(){
 auto shot=[&](const char*s,bool hud=false){
  render(getCamera(),hud,0,0);targets();logline("SHOT %s rows=%d people=%d vehicles=%d furniture=%d kit=%d glass=%d lights=%d roof=%d trees=%d grass=%d",s,submitted,Actors::people,Actors::vehicles,Furniture::fitted,Furniture::parts,Render::GPU::nearPanes,Render::GPU::nearLamps,Render::GPU::roofCount,Terrain::nearbyTrees,Terrain::visibleGrasses);capture(s);if(glGetError())fail("capture pipeline");SwapBuffers(dc);
 };
 spot(1);tick();shot("street.tga");spot(2);tick();shot("square.tga");spot(4);tick();shot("thames.tga");face({-270,1.8f,157},{-261,1.28f,166});tick();shot("residents.tga");
 spot(9);tick();shot("park.tga");
 for(int k=0;k<190;k++){travel(1.f/60,1,0,true,false);tick();Render::GPU::impacts(events,eventCount,drawTime());eventCount=0;}
 V dest=user.eye;face(dest+V{4,6,14},dest+V{0,0,6});shot("tracks.tga");clearWorld();numEdits=0;
 face({488.93f,5.53f,1339.619f},{483,4.9f,1338});tick();shot("inside.tga");
 spot(7);tick();shot("lift.tga");spot(8);tick();shot("bus.tga");spot(3);tick();help=true;shot("help.tga",true);help=false;
 simTick=Phys::frame=720;shot("before.tga");toggleSplit();shot("split.tga");toggleSplit();
 scenario(5);
 for(int k=1;k<=450;k++){tick();Render::GPU::impacts(events,eventCount,drawTime());eventCount=0;if(k==28)shot("release.tga");if(k==86)shot("fall.tga");if(k==144)shot("debris.tga");if(k==200)shot("landing.tga");}
 for(int k=450;k<2100&&Phys::moving;k++){tick();Render::GPU::impacts(events,eventCount,drawTime());eventCount=0;}
 shot("after.tga");face({515,21,1371},{518,6,1340});tick();shot("close.tga");
 logline("PICTURES OK owners=%d pieces=%d moving=%d",Phys::towers,Phys::pieces,Phys::moving);
}
void movie(){
 if(W!=1920||Ht!=1080)fail("movie dimensions");
 H out=openf("footage.bgr",true);if(!valid(out))fail("movie");
 B* raw=make<B>(W*Ht*3);
 spot(3);simTick=Phys::frame=660;
 bool recordSound=opt("--mix06")!=nullptr;
 if(recordSound&&!Audio::beginReel(480))fail("building audio setup");
 for(int k=0;k<480;k++){
  if(k==60)scenario(5);
  if(k>=256){
   float t=(k-256)/224.f;t=t*t*(3-2*t);
   face({543-28*t,60-39*t,1489-118*t},{546-28*t,23-17*t,1340});
  }
  if(k==380){pointCamera(look({494,68,1336},{493,1,1336}),false);strike(6.f);}
  tick();if(recordSound){Marine::sounds(getCamera());Audio::reelTick(getCamera(),events,eventCount);}
  Render::GPU::impacts(events,eventCount,drawTime());eventCount=0;
  if(k%2==0){
   render(getCamera(),false,0,0);if(!k)targets();
   glReadPixels(0,0,W,Ht,0x80e0,0x1401,raw);
   if(glGetError()||!put(out,raw,W*Ht*3))fail("movie frame");
   SwapBuffers(dc);
  }
 }
 closef(out);dealloc(raw);logline("MOVIE frames=240 fps=30 members=%d",Phys::pieces);
 if(recordSound&&!Audio::endReel())fail("building audio");
}
void reloadCheck(){
 spot(3);replayStart(true,true);
 if(!replay||!numEdits)fail("no native test save");
 while(replay&&simTick<=stopTick){
  replayCommands();if(!replay)break;
  tick();eventCount=0;
 }
 if(stateHash()!=expected||replay)fail("new process replay mismatch");
 render(getCamera(),false,0,0);targets();capture("reload.tga");
 logline("FRESH RESTORE OK tick=%d edits=%d hash=%08x",simTick,numEdits,expected);
}
#include "showcase.inc"
#include "proof04.inc"
#include "tape_check05.inc"
#define IMPACT05
#include "impact_check05.inc"
#include "airline_check05.inc"
#include "pilot_check05.inc"
#if __has_include("pair_check05.inc")
#include "pair_check05.inc"
#endif
#include "holiday_check.inc"
#include "elf_check.inc"
#include "reel04.inc"
#include "motion05.inc"
#include "motion06.inc"
#include "soundScene06.inc"
#include "xmas_reel.inc"
#include "matched06.inc"
#include "scrape06.inc"
namespace Live {
#include "sony06_checks.inc"
}
#include "respawn06_checks.inc"
#include "camera06_checks.inc"
#include "cabinKit06_checks.inc"
#include "crew06_checks.inc"
#include "crewFlight06_checks.inc"
#include "wingWalk06_checks.inc"
#if __has_include("contact06_checks.inc")
#include "contact06_checks.inc"
#endif
#if __has_include("fracture06_checks.inc")
#include "fracture06_checks.inc"
#endif
#if __has_include("visibility06_checks.inc")
#include "visibility06_checks.inc"
#endif
#include "window06_checks.inc"
#include "mobility06_checks.inc"
#include "cinereel06.inc"
#include "cinema_checks06.inc"
#include "settled06.inc"
#include "paving_checks06.inc"
#include "padTravel_checks06.inc"
#include "deck_checks06.inc"
#include "cabin07_checks.inc"
#include "persistence07_checks.inc"
#include "street_checks.inc"
#include "mersey_checks.inc"
#include "mersey_boat_checks.inc"
#include "thames_checks.inc"
#include "buoyancy_checks.inc"
#include "marine_flow_checks.inc"
#include "london_helm_checks.inc"
#include "london_guest_checks.inc"
#include "london_passenger_checks.inc"
#include "flotsam_checks.inc"
#include "london_escape_checks.inc"
#include "london_entry_checks.inc"
#include "london_kit_checks.inc"
#include "london_borough_checks.inc"
#include "london_edge_checks.inc"
#include "london_light_checks.inc"
#include "london_road_checks.inc"
#include "london_drive_checks.inc"
#include "london_parked_checks.inc"
#include "london_crowd_checks.inc"
#include "london_flee_checks.inc"
#include "showcase_checks.inc"
#include "mersey_santa_checks.inc"
#if __has_include("mersey_air_checks.inc")
#include "mersey_air_checks.inc"
#endif
#if __has_include("mersey_transit_checks.inc")
#include "mersey_transit_checks.inc"
#endif
#if __has_include("mersey_motor_save_checks.inc")
#include "mersey_motor_save_checks.inc"
#endif
#if __has_include("mersey_bearing_checks.inc")
#include "mersey_bearing_checks.inc"
#endif
static void havenReview(){
 using namespace HighStreet::Haven;
 havenTravel();
 if(!merseyMode||!streetMode||user.mode!=1||!user.grounded)fail("Kingshaven spawn");
 tick();Phys::blend=1;
 logline("HAVEN spawn %.2f,%.2f,%.2f owner=%d count=%d",user.eye.x,user.eye.y,user.eye.z,sample[18].owner,nbox);
 Menu::act(Menu::DAY);BellQA::frame(getCamera(),"spawn");
 auto shot=[](V p,V q,const char* file){BellQA::frame(look(merseyOrigin+p,merseyOrigin+q),file);};
 shot({-381,1.81f,1.3f},{-364,3,-9},"parade-day");
 shot({-484,128,530},{300,26,-150},"skyline-day");
 shot({-143,69,134},{346,19,-164},"exchange-day");
 shot({-546,45,413},{-541,7,174},"shopping-day");
 shot({-504,134,3268},{-833,5,3420},"dockyard-day");
 shot({-647,28,3353},{-742,4,3304},"bonded-yard");
 shot({-337,108,-623},{-108,22,32},"river-bend");
 shot({-4572,74,-3723},{-4506,5,-3892},"crofts-day");
 shot({-118,78,92},{310,28,-185},"city-day");
 shot({-64,8,58},{15,9,0},"jubilee-day");
 shot({670,32,3510},{782,4,3488},"pier-day");
 shot({-314,1.8f,64},{-309,2,43},"tube-day");
 shot({-305.55f,-4.88f,42},{-300,-5,54},"tube-platform");
 shot({-2740,39,-2777},{-2640,4,-2855},"airport-day");
 shot({-857,20,3405},{-785,6,3461},"port-day");
 shot({-969,47,3536},{-833,6,3462},"docks");
 shot({-689,11,3524},{-685,3,3483},"quay");
 shot({-2650,94,-2817},{-2640,4,-2600},"airport-landside");
 shot({-442,65,3526},{-470,4,3412},"fish-quay");
 shot({3492,40,-1817},{3540,2,-1866},"dairy-court");
 shot({-3487,38,-10},{-3540,2,-54},"wool-court");
 shot({1427,23,3521},{1490,2,3475},"strand");
 shot({-2740,48,-2754},{-2640,3,-2830},"forecourt");
 shot({-2504,14,-2908},{-2524,2,-2874},"apron");
 shot({-383,26,106},{-310,7,21},"mews-day");
 shot({3528,96,-3182},{3520,90,-3275},"castle-day");
 shot({3870,2,1918},{3878,3,1909},"elmwick");
 shot({3947,49,2005},{3873,3,1933},"pond");
 shot({3952,39,21},{3860,2,-38},"cricket");
 shot({-3847,12,-1843},{-3864,18,-1792},"mill");
 shot({-3908,39,-1969},{-3926,1,-1963},"fell");
 shot({3881,7,-1939},{3877,4,-1968},"barford");
 shot({3974,59,-1793},{3864,0,-1939},"market-town");
 shot({-3991,62,120},{-3886,0,-18},"marlbridge");
 shot({1765,136,-3082},{1620,4,-3460},"dunley");
 shot({-3342,130,-3836},{-3144,3,-4095},"langsett");
 shot({3720,153,-3000},{3520,70,-3280},"castle-fell");
 shot({1860,139,-2509},{3010,21,-3580},"uplands");
 shot({-641,236,-3041},{222,5,-4057},"headwaters");
 shot({268,315,1703},{-94,4,365},"river-town");
 shot({325,237,-268},{-268,10,201},"old-town");
 shot({-3895,2,1919},{-3878,3,1903},"village-day");
 shot({2780,92,499},{2575,0,272},"alder-farm");
 shot({2672,4,317},{2651,5,297},"farm-day");
 shot({3266,42,970},{3443,31,1317},"hills-day");
 BellQA::frame(look(forestSpot+V{5,3.4f,5},forestSpot+V{-4,5,-6}),"forest-day");
 shot({-492,2.1f,173},{-494,1.78f,217},"precinct-day");
 shot({-272,5,3397},{-468,4,3471},"wharf-day");
 shot({719,2,3443},{655,2.38f,3436},"promenade-day");
 shot({-1004,2.1f,723},{-1020,3.2f,710},"homes-day");
 Menu::act(Menu::SUNSET);
 shot({-1004,2.1f,723},{-1020,3.2f,710},"homes-dusk");
 shot({719,2,3443},{655,2.38f,3436},"promenade-dusk");
 shot({-2740,39,-2777},{-2640,4,-2855},"airport-dusk");
 shot({-857,20,3405},{-785,6,3461},"port-dusk");
 shot({3528,96,-3182},{3520,90,-3275},"castle-dusk");
 shot({-381,1.81f,1.3f},{-364,3,-9},"parade-dusk");
 for(int n=0;n<=20;n+=2)if(n==0||n==14||n==18||n==20){
  auto a=sample[n];float depth=HighStreet::MerseyKit::plot(n,a.owner,true).setback();
  char name[36];sprintf(name,"dusk-inside-%02d",n);
  BellQA::frame(look(a.f.at(0,1.64f,depth+.52f),a.f.at(.75f,1.33f,depth+6)),name);
 }
 shot({-484,128,530},{300,26,-150},"skyline-dusk");
 shot({-143,69,134},{346,19,-164},"exchange-dusk");
 shot({-546,45,413},{-541,7,174},"shopping-dusk");
 shot({-504,134,3268},{-833,5,3420},"dockyard-dusk");
 shot({-118,78,92},{310,28,-185},"city-dusk");
 shot({1765,136,-3082},{1620,4,-3460},"dunley-dusk");
 shot({-3342,130,-3836},{-3144,3,-4095},"langsett-dusk");
 shot({-64,8,58},{15,9,0},"jubilee-dusk");
 shot({670,32,3510},{782,4,3488},"pier-dusk");
 // Capture the same real split and high-particle stress scenarios separately
 // from timing so disk reads and GPU readback never lengthen measured frames.
 Menu::act(Menu::DAY);toggleSplit();
 guest={merseyOrigin+V{-337,1.8f,-241.7f},1.93f,.06f,0,0,1,true};Actors::guest=guest.eye;
 shot({-373,1.76f,.51f},{-358,2.77f,-7.3f},"two-player");
 toggleSplit();havenTravel();
 Camera failure=look(merseyOrigin+V{-380,4,8},merseyOrigin+V{-372,3.8f,-12});
 BellQA::frame(failure,"heavy-intact");
 havenStress();
 for(int j=1;j<=122;j++){
  tick();Phys::blend=1;
  if(j==5||j==19||j==47||j==122)BellQA::frame(failure,j==5?"heavy-cut":j==19?"heavy-fall":j==47?"heavy-impact":"heavy-rest");
  else {render(failure,false,0,1.f/60);SwapBuffers(dc);}
 }
 logline("HAVEN REVIEW PASS");
}
static void oldMapChecks(){
 Menu::open(Menu::HOME);Menu::act(Menu::YORK);
 if(!skiptonMode||merseyMode||!streetMode||user.mode!=1||!user.grounded)fail("Skipton spawn");
 tick();BellQA::frame(getCamera(),"yorks");
 Menu::act(Menu::BELL);if(skiptonMode||!streetMode||user.mode!=1)fail("Bell return");
 tick();BellQA::frame(getCamera(),"handoff");
 Menu::place(2);if(streetMode||skiptonMode)fail("London return");
 tick();BellQA::frame(getCamera(),"westminster");
 logline("ORIGINAL MAPS PASS London=%08x Bell=%08x Skipton=%08x",cityHash,streetHash,skiptonHash);
}
// Keep catch-up bounded even if a frame stalls. Do not skip physics ticks.
static void accumulate06(double& debt,double delta){
 if(!pause){debt+=delta*(slow?.22:1.);if(debt>.05)debt=.05;}
}
static constexpr int catchUp06=2;
#ifdef TEST_NATIVE06
#include "monitor_play.inc"
#else
static void studioPlay(){
 spot(3);Menu::open(Menu::HOME);
 if(!opt("--studio-play"))return;
 int ship=option("--studio-ship=",-1),air=option("--studio-air=",-1),car=option("--studio-slot=",-1);
 if(ship>=0&&ship<4){
  Menu::act(Menu::HAVEN);tick();Menu::open(Menu::NONE);
  if(ship==3){Menu::act(Menu::THAMES_HELM+6);tick();Live::Marine::board(Live::Thames::sailing);}
  else Menu::act(Menu::DEST+113+ship);
 }else if(air>=0&&air<8){Menu::start=2;Menu::act(Menu::FLY+air);}
 else{
  Menu::act(Menu::BELL);tick();
  if(car>=0&&car<8)StreetMotor::board(car);
  else{
   H f=openf("camera.dat");V from,to;
   if(valid(f)&&get(f,&from,12)&&get(f,&to,12))face(streetOrigin+from,streetOrigin+to);
   closef(f);
  }
 }
 Menu::open(Menu::NONE);tick();logline("STUDIO PLAY street=%d mode=%d ship=%d car=%d plane=%d",int(streetMode),user.mode,ship,car,air);
}
void play(){
 studioPlay();ShowWindow(win,5);double last=now(),debt=0,sum=0;float fps=0;int n=0;
 while(!quitFlag){
  pump();if(quitFlag)break;if(!W||!Ht){Sleep(50);last=now();continue;}
  double t=now(),delta=t-last;last=t;input(mn(float(delta),.08f));
  if(quitFlag)break;
  if(Menu::page&&!Menu::localPanel()){debt=0;Menu::renderMenu();SwapBuffers(dc);Sleep(8);continue;}
  accumulate06(debt,delta);
  if(replay&&score){
   double until=now()+.066;
   do{
    if(Phys::moving==0&&!Phys::queuedStructure()&&!Phys::hasCutJobs()){
     int skip=Tape::limit(replayIndex<numEdits?edits[replayIndex].tick:stopTick)-simTick;
     simTick+=skip;Phys::frame+=skip;
    }
    replayCommands();if(!replay||!score)break;tick();
   }while(now()<until);
   debt=0;
  }else{
   for(int i=0;!pause&&i<catchUp06&&debt>=1./60;i++){tick();debt-=1./60;}
  }
  Phys::blend=clamp(float(debt*60),0,1);
  Between::enter();Camera cam=getCamera();pointCamera(cam,false);render(cam,true,fps,float(delta));Between::leave();SwapBuffers(dc);
  n++;sum+=delta;if(sum>.36){fps=n/float(sum);sum=0;n=0;}
 }
}
#endif
#include "studio_ship.inc"
#include "light_checks.inc"
#include "door_checks.inc"
#include "studio_view.inc"
#include "world_checks.inc"
#include "sound_scene_checks.inc"
#include "own_ship_checks.inc"
#include "water_checks.inc"
#include "blast_checks.inc"
#include "walk_checks.inc"
#include "lift_checks.inc"
#include "arsenal_checks.inc"
#include "arsenal_heavy_checks.inc"
#include "boom_review.inc"
#include "pad_map_checks.inc"
#include "wing_walk_checks.inc"
#include "map_menu_checks.inc"
#include "boat_checks.inc"
#include "city_checks.inc"
#include "sight_checks.inc"
#include "between_checks.inc"
#include "span_checks.inc"
#include "odds_checks.inc"
#include "doll_checks.inc"
#include "hull_checks.inc"
#include "passenger_checks.inc"
extern "C" void mainCRTStartup(){
 initApp();double load=now();isTest=opt("--test")!=nullptr;
 StudioSurface::load();StudioShip::load();Jobs::init();screen();Quality::read();Quality::applySync();mapMode=ownGame();funCarMode=mapMode;loadCity();if(mapMode){Live::Marine::launch();Live::MapVehicles::open();Live::Arsenal::start();}Details::setup();if(!mapMode)ClutterHouses::prepare();Visibility06::prepare();Terrain::init();Phys::init();Actors::init();if(!Render::init())fail("renderer");Type::init();Coach::init();Coach::Street::init();Live::Road::streetSetup();Live::londonCarSeeds();if(!Flight::init())fail("Aircraft data");Audio::init();Flight::reset();Holiday::reset(false);
 if(opt("--split"))toggleSplit();
 logline("READY load_ms %.2f",1000*(now()-load));
#ifdef TEST_NATIVE06
 if(!isTest||opt("--tracecheck"))Monitor06::run(isTest);
 #else
 if(!isTest)play();
 #endif
 #if __has_include("mersey_air_checks.inc")
 else if(opt("--showcase"))Showcase::run();
 else if(opt("--boroughs"))BoroughQA::run();
 else if(opt("--london-edge"))LondonEdgeQA::run();
 else if(opt("--london-light"))LondonLightQA::run();
 else if(opt("--london-roads"))LondonRoadQA::run();
 else if(opt("--air-traffic")){if(AircraftTrafficChecks::run())fail("aircraft traffic checks");}
 else if(opt("--london-entry"))LondonEntryQA::run();
 else if(opt("--london-kit"))LondonKitQA::run();
 else if(opt("--london-helm"))LondonHelmQA::run();
 else if(opt("--london-guest"))LondonGuestQA::run();
 else if(opt("--london-passengers"))PassengerQA::run();
 else if(opt("--flotsam"))FlotsamQA::run();
 else if(opt("--london-escape"))LondonEscapeQA::run();
 else if(opt("--london-drive"))LondonDriveQA::run();
 else if(opt("--london-parked"))LondonParkedQA::run();
 else if(opt("--london-crowd"))LondonCrowdQA::run();
 else if(opt("--london-flee"))LondonFleeQA::run();
 else if(opt("--thames-boats"))ThamesQA::run();
 else if(opt("--marine-flow"))MarineFlowQA::run();
 else if(opt("--buoyancy"))BuoyancyQA::run();
 else if(opt("--haven-boats"))FleetQA::run();
 else if(opt("--haven-air"))havenAirChecks();
#endif
#if __has_include("mersey_transit_checks.inc")
 else if(opt("--haven-transit"))havenTransitChecks();
#endif
#if __has_include("mersey_motor_save_checks.inc")
 else if(opt("--haven-motor-save"))havenMotorSaveChecks();
#endif
#if __has_include("mersey_bearing_checks.inc")
 else if(opt("--haven-partial"))havenBearingChecks();
#endif
 else if(opt("--haven-clutter"))HavenQA::clutter();
 else if(opt("--haven-santa"))havenSanta();
 else if(opt("--haven-service"))HavenQA::airService();
 else if(opt("--haven-starts"))HavenQA::homeStarts();
 else if(opt("--haven-menu"))HavenQA::menu();
 else if(opt("--haven-fire"))HavenQA::fireSave();
 else if(opt("--haven-slots"))HavenQA::slots();
 else if(opt("--haven-save"))HavenQA::persistence();
 else if(opt("--haven-catalogue"))HavenQA::catalogue();
 else if(opt("--haven-bench")||opt("--borough-bench"))BellQA::benchmark();
 else if(opt("--haven-cars")){
  havenTravel();tick();Phys::blend=1;
  for(int i=0;i<28;i++){char n[32];sprintf(n,"car-%02d",i);BellQA::frame(merseyVehicleView(i),n);}
  for(int i=0;i<28;i++)logline("HAVEN ROAD slot=%d fps=%.2f",i,HavenQA::probe(merseyVehicleView(i)));
  if(!merseyVehicleChecks())fail("Kingshaven driving checks");
 }
 else if(opt("--haven-review"))havenReview();
 else if(opt("--original-maps"))oldMapChecks();
 else if(opt("--studio-live="))StudioView::loop();
 else if(opt("--studio-shot")&&opt("--studio-air=")){
  BellQA::start();
  int n=option("--studio-air=",0);Flight::Bind use(Flight::plane);
  Flight::startMode=0;Flight::startBody(n);auto& a=Flight::plane;
  a.p=streetOrigin+V{112,55,68};a.yaw=-.55f;a.pilot=0;
  float w=mx(Flight::span(n),Flight::length(n));
  auto captureAir=[&](const char* label){
   Camera c=look(a.p+V{w*.75f,w*.36f,-w*.74f},a.p);c.tanHalfY=.39f;
   BellQA::frame(c,label);
  };
  captureAir("studio");
  if(opt("--studio-hit")){
   Flight::airportHit(a.p+a.orient().rotate({1.f,0,-1.f}),w*.22f);
   FleetQA::waitFrames(2);captureAir("impact");FleetQA::waitFrames(28);captureAir("damage");
  }else{Menu::act(Menu::SUNSET);captureAir("evening");}
 }
 else if(opt("--studio-playcheck")){studioPlay();BellQA::frame(getCamera(),"play");}
 else if(opt("--studio-fleet")){
  BellQA::start();
  for(auto& t:Coach::Street::fleet)Coach::Street::Cells::prepare(Coach::streetType(t.kind));
  for(int i=0;i<Cars06::merseyModels;i++)Coach::Street::Cells::prepare(18+i);
  for(int i=0;i<4;i++)Actors::MarineKit::craft(Actors::MarineKit::first+i);
 }
 else if(opt("--studio-shot")&&opt("--studio-ship=")){
  namespace M=Live::Marine;
  int k=option("--studio-ship=",0);
  Menu::act(Menu::HAVEN);Menu::act(Menu::DAY);tick();Phys::blend=1;
  Menu::open(Menu::NONE);M::reset();if(k==3){Menu::act(Menu::THAMES_HELM+6);tick();M::board(Live::Thames::sailing);}else Menu::act(Menu::DEST+113+k);int j=M::pilot();
  if(j<0)fail("Studio helm");
  if(M::vessel(j)!=M::Kit::first+k){
   for(int i=0;i<M::count;i++)if(M::vessel(i)==M::Kit::first+k){j=i;break;}
  }
  if(M::vessel(j)!=M::Kit::first+k)fail("Vessel unavailable");
  BellQA::frame(FleetQA::broadside(j),"studio");
  if(opt("--studio-hit")){
   FleetQA::hole(j,2.6f);BellQA::frame(FleetQA::broadside(j),"impact");
   FleetQA::waitFrames(150);
   auto& b=M::fleet.boats[j];
   logline("STUDIO INGRESS cuts=%d flood=%.5f depth=%.3f",b.damage.count,Actors::Hull::flood(b.damage,M::type(j)),b.damage.depth);
   BellQA::frame(FleetQA::broadside(j),"damage");
  }else{Menu::act(Menu::SUNSET);BellQA::frame(FleetQA::broadside(j),"evening");}
 }
 else if(opt("--studio-shot")&&opt("--studio-car=")){
  BellQA::start();int slot=option("--studio-slot=",0);
  Camera c=streetVehicleView(slot);BellQA::frame(c,"studio");
  if(opt("--studio-hit")){
   int i=Actors::nRoad+slot;V f=Actors::states[i].dir;
   execute({simTick,-100-i,{.37f,.68f,.95f},f,3.3f},true);
   FleetQA::waitFrames(3);BellQA::frame(c,"impact");FleetQA::waitFrames(40);BellQA::frame(c,"damage");
  }else{Menu::act(Menu::SUNSET);BellQA::frame(c,"evening");}
 }
 else if(opt("--map-city"))CityQA::run();
 else if(opt("--map-spans"))SpanQA::run();
 else if(opt("--map-odds"))OddsQA::all();
 else if(opt("--map-between"))BetweenQA::run();
 else if(opt("--map-sight"))SightQA::run();
 else if(opt("--old-speed"))CityQA::old();
 else if(opt("--map-check"))BellQA::mapCheck();
 else if(opt("--map-cars"))BellQA::mapCars();
 else if(opt("--map-made"))BellQA::mapMade();
 else if(opt("--map-drive"))BellQA::mapDrive();
 else if(opt("--map-handling"))BellQA::mapHandling();
 else if(opt("--map-air"))BellQA::mapAir();
 else if(opt("--map-crash"))BellQA::mapCrash();
 else if(opt("--map-shimmer"))BellQA::mapShimmer();
 else if(opt("--map-dent"))BellQA::mapDent();
 else if(opt("--map-dolls"))DollChecks::run();
 else if(opt("--map-riders"))ArsenalQA::riders();
 else if(opt("--map-hull"))ArsenalQA::hulls();
 else if(opt("--map-traffic"))BellQA::trafficCheck();
 else if(opt("--map-ride"))BellQA::mapRide();
 else if(opt("--map-sound"))SoundQA::all();
 else if(opt("--map-people"))BellQA::mapPeople();
 else if(opt("--map-rescue"))BellQA::mapRescue();
 else if(opt("--map-lanes"))BellQA::mapLanes();
   else if(opt("--map-planes"))BellQA::mapPlanes();
   else if(opt("--map-exit"))BellQA::mapExit();
   else if(opt("--map-rest"))BellQA::mapRest();
 else if(opt("--map-rail"))BellQA::mapRail();
 else if(opt("--map-fares"))BellQA::mapFares();
 else if(opt("--map-trains"))BellQA::mapTrains();
 else if(opt("--map-derail"))BellQA::mapDerail();
 else if(opt("--map-cab"))BellQA::mapCab();
 else if(opt("--map-walk"))WalkQA::map();
 else if(opt("--map-lift"))LiftQA::all();
 else if(opt("--map-arms"))ArsenalQA::all();
 else if(opt("--map-menu"))MapMenuQA::all();
 else if(opt("--map-boats"))BoatQA::all();
 else if(opt("--walk06"))WalkQA::world();
 else if(opt("--walk-hull"))WalkQA::hulls();
 else if(opt("--map-ships"))ShipQA::all();
 else if(opt("--ship-cases"))ShipQA::cases();
 else if(opt("--boom-review"))ArsenalQA::review();
 else if(opt("--look-costs"))MapMenuQA::costs();
 else if(opt("--wing-walk"))WingWalkQA::all();
 else if(opt("--controller-map"))PadMapQA::all();
 else if(opt("--heavy-arms"))ArsenalQA::heavy();
 else if(opt("--map-water"))WaterQA::all();
 else if(opt("--map-blast"))BlastQA::all();
 else if(opt("--map-shots"))BellQA::mapShots();
 else if(opt("--studio-tour")){
  BellQA::start();Menu::act(Menu::DAY);
  H f=openf("tour.dat");int count;
  if(!valid(f)||!get(f,&count,4)||count<1||count>80)fail("Architecture tour");
  bool tracing=false;int errors=0;
  for(int i=0;i<count;i++){
   V from,to;float lens;int mode;
   if(!get(f,&mode,4)||!get(f,&from,12)||!get(f,&to,12)||!get(f,&lens,4))fail("Tour record");
   if(mode==0){
    char label[32];sprintf(label,"tour-%d",i);BellQA::pose(label,from,to,lens);
    tracing=false;continue;
   }
   if(mode==1||!tracing)user={streetOrigin+from+V{0,1.692f,0},0,0,0,0,1,true};
   tracing=true;
   V target=streetOrigin+to+V{0,1.692f,0};
   V dir=target-user.eye;dir.y=0;
   int steps=int(len(dir)*60.f/4.6f+.5f);
   if(steps<1||steps>1500)fail("Tour travel range");
   user.yaw=atan2f(dir.x,-dir.z);
   for(int k=0;k<steps;k++)travel(1.f/60,1,0,false,false);
   for(int k=0;k<12;k++)travel(1.f/60,0,0,false,false);
   V delta=user.eye-target;
   bool ok=len(delta)<.22f&&user.grounded;
   logline("STUDIO WALK index=%d ok=%d feet=%.3f,%.3f,%.3f error=%.3f",i,int(ok),user.eye.x,user.eye.y-1.692f,user.eye.z-streetOrigin.z,len(delta));
   if(!ok)++errors;
  }
  closef(f);logline("STUDIO TOUR records=%d errors=%d",count,errors);
 }
 else if(opt("--studio-shot")){
  BellQA::start();
  V from={-17,1.45f,2.7f},to={-14.1f,.65f,5.03f};
  float lens=.38f;
  H f=openf("camera.dat");
  if(valid(f)){if(!get(f,&from,12)||!get(f,&to,12)||!get(f,&lens,4))fail("camera");closef(f);}
  Menu::act(Menu::DAY);
  BellQA::pose("studio",from,to,lens);
  if(opt("--studio-hit")){
   face(streetOrigin+from,streetOrigin+to);pointCamera(getCamera(),false,true);
   logline("STUDIO TARGET row=%d owner=%d distance=%.3f",aimSource,focusOwner,aimDist);
   int editsBefore=numEdits;
   Toy::selected=0;radius=1;consume();pressed['X']=true;inputSample06(1.f/60);consume();
   for(int i=0;i<42;i++){tick();eventCount=0;if(i==4)BellQA::pose("impact",from,to,lens);}
   logline("STUDIO DAMAGE edits=%d pieces=%d",numEdits-editsBefore,Phys::pieces);
   BellQA::pose("damage",from,to,lens);
  }else{
   Menu::act(Menu::SUNSET);BellQA::pose("evening",from,to,lens);
  }
 }
 else if(opt("--bell-rooms"))BellQA::rooms();
 else if(opt("--bell-lights"))BellQA::lights();
 else if(opt("--bell-doors"))BellQA::doorsCheck();
 else if(opt("--bell-motors"))BellQA::motors();
 else if(opt("--bell-shots"))BellQA::gallery();
 else if(opt("--bell-prior-drive"))BellQA::previousDriveCheck();
 else if(opt("--bell-crash-reel"))BellQA::crashReel();
 else if(opt("--bell-crush"))BellQA::crushChecks();
 else if(opt("--bell-car-settings"))BellQA::carSettingsChecks();
 else if(opt("--bell-fun"))BellQA::funChecks();
 else if(opt("--bell-torque"))BellQA::torqueChecks();
 else if(opt("--bell-arcade"))BellQA::arcadeChecks();
 else if(opt("--bell-plough"))BellQA::ploughChecks();
 else if(opt("--bell-rubble-reel"))BellQA::rubbleReel();
 else if(opt("--bell-drive-reel"))BellQA::driveReel();
 else if(opt("--bell-reel"))BellQA::reel();
 else if(opt("--bell-heavy"))BellQA::heavy();
 else if(opt("--bell-collapse"))BellQA::collapse();
 else if(opt("--bell-fire"))BellQA::fire();
 else if(opt("--bell-sound"))BellQA::streetSoundChecks();
 else if(opt("--bell-impacts"))BellQA::streetImpactChecks();
 else if(opt("--bell-input"))BellQA::streetBreakChecks();
 else if(opt("--bell-stream"))BellQA::residency();
 else if(opt("--bell-bench"))BellQA::benchmark();
 else if(opt("--persistence07"))persistence07Checks();
 else if(opt("--cabin07"))cabin07Checks();
 else if(opt("--deck06"))deckChecks06();
 else if(opt("--paving06"))pavingChecks06();
 else if(opt("--padtravel06"))padTravelChecks06();
 else if(opt("--cinereel06"))cineReel06();
 else if(opt("--cinematic06"))cinematic06();
 else if(opt("--settled06"))settled06();
 else if(opt("--dense06"))dense06();
 else if(opt("--windowshots"))windowShots06();
 else if(opt("--mobility06"))mobility06();
 else if(opt("--soundscene06"))soundScene06();
 else if(opt("--soundtools06"))soundTools06();
 else if(opt("--soundroute06"))soundRoute06();
 else if(opt("--matched06"))matched06();
 else if(opt("--scrape06"))scrape06();
 else if(opt("--wingwalk06"))wingWalkChecks06();
 else if(opt("--flow06"))severityChecks06();
 else if(opt("--crewfilm06"))crewFilm06();
 else if(opt("--crew06"))crewChecks06();
 else if(opt("--cabinkit06"))cabinKitChecks06();
 else if(opt("--camera06"))cameraCheck06();
 else if(opt("--respawn06")){if(!sonyCheck06())fail("Sony controller mapping");logline("SONY06 PASS DS4 and DualSense mapping and reconnect");respawnCheck06();}
 #if __has_include("contact06_checks.inc")
 else if(opt("--wing06")){if(checkWing06())fail("wing checks");}
 #endif
 #if __has_include("fracture06_checks.inc")
 else if(opt("--fracture06")){if(fractureChecks06())fail("fracture checks");}
 #endif
 #if __has_include("visibility06_checks.inc")
 else if(opt("--visibility06"))visibilityCheck06();
 #endif
 #if __has_include("pair_check05.inc")
 else if(opt("--pairs"))pairCheck();
#endif
 else if(opt("--pilots"))pilotCheck();
 else if(opt("--airline"))airlineCheck();
 else if(opt("--tape"))tapeCheck();
 else if(opt("--dives"))impactTrial();
 else if(opt("--holiday"))holidayCheck();
 else if(opt("--wind-audio06")){if(!Audio::windCheck06())fail("wind audio");}
 else if(opt("--audio-demo")){if(!Audio::capture())fail("mixer verification");}
 else if(opt("--proof"))proof04();
 else if(opt("--showcase"))showcase();
 else if(opt("--carve"))cutCheck(opt("--shots")!=nullptr);
 else if(opt("--cuts")){if(checkCuts())fail("cut checks");}
 else if(opt("--structure")){if(checkStructure())fail("structural checks");}
 else if(opt("--verify"))verify();
 else if(opt("--extra")){int bad=checkFlight();checkMotors();if(bad)fail("aircraft checks");}
 else if(opt("--pictures"))pictures();
 else if(opt("--reload"))reloadCheck();
 else if(opt("--xmas"))xmasReel();
 else if(opt("--motion06"))motion06();
 else if(opt("--motion05"))motion05();
 else if(opt("--motion04"))motion04();
 else if(opt("--movie"))movie();
 else drawCase((int)clamp(option("--owners=",5),1,5),opt("--short")!=nullptr);
 closeScreen();Audio::shutdown();logline("EXIT complete");closef(logFile);ExitProcess(0);
}

