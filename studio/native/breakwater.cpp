#include "win.h"
// The new game keeps a folder of its own, marked by this file. Started from
// there it is always the new map, whatever it was started with.
bool ownGame(){static int own=-1;if(own<0){H f=openf("breakwater.game");own=opt("--map")||valid(f);if(valid(f))closef(f);}return own>0;}
#include "screen.inc"
#include "quality.inc"
namespace Terrain{bool hide(int,V);bool ignore(int);}
constexpr V streetOrigin={0,0,5376};
// The engine always runs one town of streets: a map, or Studio's own small
// world round Bell Street. Studio tries its ships on a stretch of open sea.
bool merseyMode;
// A map made in Studio, on its own.
bool mapMode;
constexpr V merseyOrigin={0,0,11264};
namespace Figures{static void begin();}
namespace Live{namespace SoundScene{void tap(int kind,V p,float gain,float tone);}namespace Crowd{void alarm(V p,float r,int kind);void blast(V p,float r);void shot(V from,V to);void swing(V eye,V dir);void step();static void clearAll();}}
#include "city.inc"
#include "paved.inc"
#include "studio_surface.inc"
#include "highstreet.inc"
// Render-only finish tags. The low 24 bits and all saved paints keep their layout.
static inline U facadeInk(const Box& b){
 U owner=b.group/100;
 if((b.flags&255)==3&&(b.rgb&0x70000000u))return b.rgb;
 if(owner>=70000&&owner<95000&&(b.flags&255)==3)return b.rgb|(U(1+HighStreet::hash(owner)%6)<<28);
 U i=owner-63000u;
 return (b.flags&255)==3 && i<sizeof(HighStreet::masonry)/sizeof(HighStreet::masonry[0])
   ? b.rgb|(U(1+HighStreet::masonry[i].finish)<<28):b.rgb;
}
#include "street_airfield.inc"
namespace Live::Park {static void struck(V,float,V,int);}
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
#include "moves.inc"
#include "gestures.inc"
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
#include "audio.inc"
#include "typography.inc"
#include "game.inc"
// Dynamic actors live outside the masonry density grid. Pass their oriented
// ground footprints in the same per-eye constants as the local light sources.
void Render::GPU::carLighting(Frame& data){
 using namespace Live;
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
void targets(){
 using namespace Render::GPU;
 auto read=(void(*)(U,int,U,int*))glproc("glGetTexLevelParameteriv");
 if(!read)fail("get render target");
 int rect[4];glGetIntegerv(0xba2,rect);int xy[6];
 U ids[]={colourTex,zTex,shadowTex};
 for(int i=0;i<3;i++){
  BindTexture(TEX,ids[i]);read(TEX,0,0x1000,xy+i*2);read(TEX,0,0x1001,xy+i*2+1);
 }
 int wide[2];BindTexture(TEX,wideShadowTex);read(TEX,0,0x1000,wide);read(TEX,0,0x1001,wide+1);
 if(wide[0]!=WIDE_SHADOW||wide[1]!=WIDE_SHADOW)fail("wide shadow pixels");
 logline("SUN wide=%dx%d",wide[0],wide[1]);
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
Measure* trace;
int numFrames;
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
void drainQuery(int index){Q elapsed=0;getQ(timeQueries[index%8],0x8866,&elapsed);trace[index].gpu=elapsed*.000001;}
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
 Phys::syncLive06();
 for(int q=0;q<Phys::live06.n&&step>0;q++){
  const auto& b=Phys::bodies[Phys::live06[q]];if(b.first<0||b.pinned||dot(b.v,b.v)<.5f)continue;const float r=mx(b.half.x,mx(b.half.y,b.half.z));if(r<.22f)continue;
  const V d=b.p-eye;const float far=dot(d,d);if(far>260*260||far>r*r*90000)continue;const float w=r+.1f;Render::GPU::Settle::moving(b.p,{w,w,w},b.v*step);
 }
 auto plane=[&](int name,const Flight::State& a){if(!a.exists)return;const auto q=a.orient();const V f=q.rotate({0,0,-1});const float s=Flight::span(a.model)*.56f;mover(name,a.p,{s*1.25f,mx(3.f,s*.42f),s*1.1f},f);};
 for(U i=0;i<World::air.jets&&i<4;i++)plane(4000+int(i),Flight::Airline::live.jets[i]);
 for(int k=0;k<2;k++)if(Flight::aboard(guest)!=(k?&Flight::second:&Flight::plane)||third06[guest])plane(4010+k,k?Flight::second:Flight::plane);
}
#include "first_draw.inc"
void scene(Camera cam){
 Render::vehicleMotion=vehiclesNear;
 Render::crewHook=Models06::draw;Render::stainHook=Live::Stain::draw;Render::sheerHook=[](V eye){Figures::flush(eye,false,true);};Render::damageHook=Flight::Feed06::renderFeed;Render::firstHook=FirstDraw::all;
 otherCull06=0;Flight::windCount06=0;
 StudioView::appendChanges();
 Render::viewLeft=0;
 if(mapMode)movers(cam.eye,false);
 if(mapMode)Render::GPU::Settle::held=Flight::aboard(0)?90.f:user.mode==2?14.f:2.5f;
 Render::frame(cam,split?W/2:W,Ht,visible,submitted,events,eventCount,drawTime());
 if(split){
  Camera other=guestView();if(mapMode)other=Arsenal::shaken(other,1);
  int first=submitted,base=staticCount,car=Actors::vehicles,ped=Actors::people;
  double startCull=now();collect(other,1);Terrain::draw();Details::draw();Actors::draw();carDraw();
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
 collect(cam);double t0=now();Terrain::draw();Details::draw();Actors::draw();carDraw();Visibility06::other[0]+=now()-t0;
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
// A picture nobody sees, so that the first ones they do see come smoothly.
static void firstPicture(){
 if(!mapMode||W<=0||Ht<=0)return;const double t=now();
 const Camera cam=getCamera();collect(cam);Terrain::draw();Details::draw();Actors::draw();carDraw();scene(cam);glFinish();eventCount=0;
 logline("FIRST PICTURE ms=%.0f",1000*(now()-t));
}
#include "street_checks.inc"
#include "check_tools.inc"
#include "ship_tools.inc"
#include "fault.inc"
// Keep catch-up bounded even if a frame stalls. Do not skip physics ticks.
static void accumulate06(double& debt,double delta){
 if(!pause){debt+=delta*(slow?.22:1.);if(debt>.05)debt=.05;}
}
static constexpr int catchUp06=2;
#ifdef TEST_NATIVE06
#include "monitor_play.inc"
#else
static void studioPlay(){
 visitStreet();Menu::open(Menu::HOME);
 if(!opt("--studio-play"))return;
 int ship=option("--studio-ship=",-1),air=option("--studio-air=",-1),car=option("--studio-slot=",-1);
 if(ship>=0&&ship<4){
  goToSea();tick();Menu::open(Menu::NONE);Live::Marine::board(ship);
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
 Menu::open(Menu::NONE);tick();logline("STUDIO PLAY street=%d mode=%d ship=%d car=%d plane=%d",int(true),user.mode,ship,car,air);
}
void play(){
 studioPlay();firstPicture();ShowWindow(win,5);double last=now(),debt=0,sum=0;float fps=0;int n=0;
 while(!quitFlag){
  pump();if(quitFlag)break;if(!W||!Ht){Sleep(50);last=now();continue;}
  if(FaultKey::last>last)last=FaultKey::last;
  double t=now(),delta=t-last;last=t;input(mn(float(delta),.08f));
  if(quitFlag)break;
  if(Menu::page&&!Menu::localPanel()){debt=0;Menu::renderMenu();FaultKey::present(getCamera(),fps);Sleep(8);continue;}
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
  Between::enter();Camera cam=getCamera();pointCamera(cam,false);render(cam,true,fps,float(delta));Between::leave();FaultKey::present(cam,fps);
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
#include "manner_checks.inc"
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
#include "wound_checks.inc"
#include "hull_checks.inc"
#include "passenger_checks.inc"
#include "news_checks.inc"
#include "fault_checks.inc"
#include "speed_checks.inc"
#include "patch_checks.inc"
#include "car_people_checks.inc"
#include "horse_checks.inc"
#include "park_checks.inc"
extern "C" void mainCRTStartup(){
 initApp();double load=now();isTest=opt("--test")!=nullptr;
 StudioSurface::load();StudioShip::load();Jobs::init();screen();Quality::read();Quality::applySync();mapMode=ownGame();funCarMode=mapMode;loadCity();if(mapMode){Live::Marine::launch();Live::MapVehicles::open();Live::Arsenal::start();}Visibility06::prepare();Terrain::init();Phys::init();Actors::init();if(!Render::init())fail("renderer");if(mapMode){
  // Keep mesh uploads, shader compilation and pose decoding out of the first street frame.
  Render::PageStore::prepare();Figures::prepareGpu();Moves::build();Live::Dolls::prepare();if(Live::Stain::much())Live::Stain::ready();}Type::init();Coach::init();Coach::Street::init();Live::Road::streetSetup();if(!Flight::init())fail("Aircraft data");Audio::init();Flight::reset();Holiday::reset(false);
 if(opt("--split"))toggleSplit();
 logline("READY load_ms %.2f",1000*(now()-load));
#ifdef TEST_NATIVE06
 if(!isTest||opt("--tracecheck"))Monitor06::run(isTest);
 #else
 if(!isTest)play();
 #endif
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
  goToSea();Menu::act(Menu::DAY);tick();Phys::blend=1;
  Menu::open(Menu::NONE);M::reset();M::board(k);int j=M::pilot();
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
 else if(opt("--map-seats"))CarPeopleQA::run();
 else if(opt("--map-park"))ParkQA::run();
 else if(opt("--map-horse"))HorseQA::run();
 else if(opt("--map-odds"))OddsQA::all();
 else if(opt("--map-between"))BetweenQA::run();
 else if(opt("--map-sight"))SightQA::run();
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
 else if(opt("--map-wounds"))WoundChecks::run();
 else if(opt("--map-news"))BellQA::mapNews();
 else if(opt("--map-faults"))BellQA::mapFaults();
 else if(opt("--map-speed"))SpeedQA::run();
 else if(opt("--map-patches"))PatchQA::run();
 else if(opt("--map-fault="))BellQA::mapFault();
 else if(opt("--map-riders"))ArsenalQA::riders();
 else if(opt("--map-hull"))ArsenalQA::hulls();
 else if(opt("--map-traffic"))BellQA::trafficCheck();
 else if(opt("--map-rounds"))BellQA::roundaboutCheck();
 else if(opt("--map-ride"))BellQA::mapRide();
 else if(opt("--map-sound"))SoundQA::all();
 else if(opt("--map-people"))BellQA::mapPeople();
 else if(opt("--map-manner"))MannerQA::run();
 else if(opt("--map-rescue"))BellQA::mapRescue();
 else if(opt("--map-boarding"))BellQA::mapBoarding();
 else if(opt("--map-events"))BellQA::mapEvents();
 else if(opt("--map-lanes"))BellQA::mapLanes();
   else if(opt("--map-planes"))BellQA::mapPlanes();
   else if(opt("--map-exit"))BellQA::mapExit();
   else if(opt("--map-deck"))BellQA::mapDeck();
   else if(opt("--map-harm"))BellQA::mapHarm();else if(opt("--map-bump"))BellQA::mapBump();else if(opt("--map-crew"))BellQA::mapCrew();
   else if(opt("--map-loose"))BellQA::mapLoose();else if(opt("--map-cling"))BellQA::mapCling();
   else if(opt("--map-wreck"))BellQA::mapWreck();else if(opt("--map-frame"))BellQA::mapFrame();else if(opt("--map-scene"))BellQA::mapScene();else if(opt("--map-moves"))Moves::check();else if(opt("--map-tail"))BellQA::mapTail();else if(opt("--map-holes"))BellQA::mapHoles();else if(opt("--map-belts"))BellQA::mapBelts();else if(opt("--map-clip"))BellQA::mapClip();else if(opt("--map-things"))BellQA::mapThings();else if(opt("--map-wings"))BellQA::mapWings();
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
 else if(opt("--wind-audio06")){if(!Audio::windCheck06())fail("wind audio");}
 else if(opt("--audio-demo")){if(!Audio::capture())fail("mixer verification");}
 else fail("There is no such check");
 closeScreen();Audio::shutdown();logline("EXIT complete");closef(logFile);ExitProcess(0);
}
