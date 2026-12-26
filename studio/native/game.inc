extern "C" float expf(float);
namespace Phys{int ownerHit(int);U digest();}
#ifdef TEST_NATIVE06
#define SAVE_SLOT06 "TEST-06-cinema"
#else
#define SAVE_SLOT06 "London-06-cinema"
#endif
namespace Live{
constexpr int towerIDs[]={10749,10750,10751,10754,10755};
struct User{
 V eye;float yaw,pitch,v,vy;
 int mode; // free, foot, car
 bool grounded;
};
User user,guest;
V fallMotion06[2],lastFallEye06[2];
float walkEase06[2];
bool split,passengerCar;
// Bell Street driver preference. Physical edits record the effect at impact.
bool funCarMode=false;
bool third06[2],carCab06;int zoom06[2],kitTick06[2]={-100,-100};float stride06[2],pace06[2];

float sampleDt06=1.f/60;
float radius=4.f;bool pause,slow,hud=true,help=false;
int simTick,toolHits,focusOwner,aimRow,aimSource;float aimDist;
V aimNormal,aimDir,aimPoint;
namespace Arsenal {static void motion(int who);}
void kitMotion06(int who){kitTick06[who]=simTick;if(mapMode)Arsenal::motion(who);}
double feedbackUntil;
char message[160];
struct Command{int tick,id;V p,d;float strength,energy;int mode;};
namespace Flight { namespace LooseAir { int applyChipKick(const Command&,bool); } }
struct Record {U tag,hash,count,ticks;User user;U digest;User guest;int dual,riding;};
// A town takes many more knocks than one street does.
Command edits[65536];inline int maxEdits(){return mapMode?65536:8192;}int numEdits,replayIndex,stopTick;bool replay;
User destination,guestDestination;bool dualDestination,rideDestination;
U expected;int score;
double triggerCost;
void notice(const char*s){sprintf(message,"%s",s);feedbackUntil=now()+2.7;}
V forward(float y,float pitch=0){return {sinf(y)*cosf(pitch),sinf(pitch),-cosf(y)*cosf(pitch)};}
Camera look(V from,V to){
 V f=norm(to-from),r=norm(cross(f,{0,1,0}));return {from,f,r,cross(r,f),.615f,(split?W/2:W)/float(Ht)};
}
namespace Tape {void reset();bool ready();void begin(bool load,bool fast);void before();void after(bool live);void flash(V,V,float,int);int limit(int target);void cue();}
namespace Flight {struct State;bool airportRay(V,V,float&,V&,const State* skip=nullptr);int airportHit(V,float);bool wreckOverlap(V,V);float wreckFloor(V,float);extern int startMode;bool active(); Camera view(); void reset();void step(float);void draw();void leave();void spawn(int);void controls(float);bool writeState(H);bool readState(H,bool);void remember();void restore();}
bool watching;
namespace Rail {bool lost(int);Phys::Basis lying(int);bool struckBy(int,V,float);}
namespace Sleigh {bool overlap(V,V);float floor(V,float);bool ray(V,V,float&,V&);int hit(V,V,float);Camera chase(bool);}
namespace Holiday {void reset(bool);void step();void find();bool write(H);bool read(H);void remember();void restore();}
namespace Menu {bool blocks(int);bool localPanel();void wheelFor06(int);bool hostInput06();bool handle();extern int page;}
namespace Toy {int power(int who,int tool);extern int selected,guestSelected;extern U palette[];extern const char* names[];void clear();bool use(float,User* who=nullptr,const Camera* source=nullptr);void step();void draw();}
// Weapons of the Studio maps, which carry none of the old toys.
namespace Arsenal {
static bool ready(int who);static bool use(User* who,const Camera* source);static bool detonate(int who);static int planted(int who);
static int cabinTool(int tool);static void pick(int who,int tool);static int next(int tool,int step);static bool trigger(int who);static void spent(int who);
static void start();static void clear();static void step();static void draw();static Camera shaken(Camera c,int who);
static bool guiding(int who);static Camera guideView(int who);static const User& standing(int who);static void guideInput(int who,float dx,float dy,bool boost,bool brake,bool fire,bool swap);static void homeward(int who);
}
int motorChoice=0;
float driveLookYaw,driveLookPitch;
bool motorContact(V,V,bool);
int motorAdvance(V foot,V& motion,float dt);
static void streetRide(float dt,V prior);
static bool streetDriveStep(V& dx,float dt);
static bool londonDriveStep(V& dx,float dt);
static void streetSlideCars(float dt);
static void londonSlideCars(float dt);
float motorPush(const Command& cmd,bool* pushed=nullptr);
void londonParkCar();void londonClaimSandbox();void streetVehicleReset();void streetVehicleToggle();void streetParkCar();Camera streetCarCamera(float);Camera streetChase(float);
void leaveStreet();
V motorDrive(float,float,float,bool,bool);void motorRoad();V motorHalf();float motorNose();V motorWitness(V);bool motorFits(V,float);bool motorSideContact(V,float);void motorReset();void motorImpact(V,float);
bool motorWrite(H);bool motorRead(H);void motorRemember();void motorRestore();
float sensitivity=1;bool invertLook;
void alight();
namespace Marine {static void release();}
void face(V from,V to,bool feet=false){
 if(!streetMode&&user.mode==2)londonParkCar();
 watching=false;alight();Marine::release();
 V d=to-from;user={from,atan2f(d.x,-d.z),atan2f(d.y,__builtin_sqrtf(d.x*d.x+d.z*d.z)),0,0,feet?1:0,false};
}
bool groundUser(V,int);
void chooseGround06(int);
void visitStreet(int);
void spot(int id){
 if(mapMode){visitStreet(0);return;}
 if(streetMode)leaveStreet();
 if(Flight::active())Flight::leave();
 if(id==1||id==2||id==7||id==9)chooseGround06(0);
 if(id==9){face({-606,1.205f,-1395},{-606,1.205f,-1420});groundUser(user.eye,2);motorReset();londonClaimSandbox();notice("Park   /   Shift + W    Accelerate");}
 if(id==7){face({494.61f,2.055f,1338.708f},{494.61f,2,1337.308f},true);notice("Cedar House    /    G to call lift");}
 if(id==8){int id=Actors::followNearest({-267,1.8f,155});if(id>=0){auto&a=Actors::states[id];face(a.p+V{4,2,4},a.p);Actors::riding=id;notice("On board    /    G to leave");}}
 if(id==1){face({481,1.8f,1416},{454,7,1342},true);notice("London   /   Estate walk");}
 if(id==2){
  face({-267,1.84f,155},{-260,32,191},true);
  // Save the actual pavement height, retaining the authored view up the clock tower.
  float pitch=user.pitch;groundUser(user.eye,1);user.pitch=pitch;
  notice("Westminster   /   Parliament Square");
 }
 if(id==3){face({543,60,1489},{546,23,1340});notice("London   /   Five towers");}
 if(id==4){face({-158,49,316},{-270,24,155});notice("The Thames   /   Westminster");}
 if(id==6){face({624,31,361},{578,6,132});notice("Central London   /   Aerial");}
}
bool overlap(V p,V h){
 bool found=false;
 query(p,h,[&](int i){if(Terrain::ignore(i))return;const auto& b=boxes[i];if(ab(b.p.y-p.y)+.001f<b.s.y*.5f+h.y&&ab(b.p.x-p.x)+.001f<b.s.x*.5f+h.x&&ab(b.p.z-p.z)+.001f<b.s.z*.5f+h.z)found=true;});
 return found||Terrain::overlap(p,h)||Phys::overlap(p,h)||Flight::wreckOverlap(p,h)||Sleigh::overlap(p,h);
}
// What stops a vehicle: everything but leaves, which it brushes aside.
static bool barred(V p,V h){
 bool found=false;
 query(p,h,[&](int i){const auto& b=boxes[i];if((b.flags&255u)==8||Terrain::ignore(i))return;if(ab(b.p.y-p.y)+.001f<b.s.y*.5f+h.y&&ab(b.p.x-p.x)+.001f<b.s.x*.5f+h.x&&ab(b.p.z-p.z)+.001f<b.s.z*.5f+h.z)found=true;});
 return found||Terrain::overlap(p,h)||Phys::overlap(p,h)||Flight::wreckOverlap(p,h)||Sleigh::overlap(p,h);
}
// What a person on foot runs into: all that stands, and of loose rubble only what
// is chest high. The rest is climbed.
static bool caught; // in among loose pieces already: they give way
bool blocked(V p,V h){
 if(!mapMode||!Phys::pieces)return overlap(p,h);
 bool found=false;
 query(p,h,[&](int i){if(Terrain::ignore(i))return;const auto& b=boxes[i];if(ab(b.p.y-p.y)+.001f<b.s.y*.5f+h.y&&ab(b.p.x-p.x)+.001f<b.s.x*.5f+h.x&&ab(b.p.z-p.z)+.001f<b.s.z*.5f+h.z)found=true;});
 if(found||Terrain::overlap(p,h)||Phys::overlap(p,h,Phys::Standing)||Flight::wreckOverlap(p,h)||Sleigh::overlap(p,h))return true;
 if(caught)return false;
 const float low=mx(p.y-h.y,p.y+h.y-.74f),high=p.y+h.y;
 return Phys::overlap({p.x,.5f*(low+high),p.z},{h.x*.8f,.5f*(high-low),h.z*.8f},Phys::Loose);
}
float level(V p,float depth,bool fixedOnly=false){return mx(mx(Sleigh::floor(p,depth),Flight::wreckFloor(p,depth)),Terrain::floor(p,depth,mx(floorY(p,depth),Phys::floor(p,depth,fixedOnly))));}
constexpr float soleWidth=.255f,stepHeight=.52f,stepDown=.46f;
constexpr float londonClimb=.28f;
float footing(V p,float down){
 // The chassis centre follows solid ground. Loose fragments under one
 // wheel belong to the contact patch, never a new floor for the whole car.
 if(user.mode==2)return level(p,down,true);
 // The toe reaches a kerb before the eye is above it. Use the same
 // footprint for climbing, landing and leaving the trailing edge.
 V center=p-V{0,down*.5f,0},half={soleWidth-.001f,down*.5f,soleWidth-.001f};
 float top=mx(Sleigh::floor(p,down),Flight::wreckFloor(p,down));
 auto support=[&](int,const Box& b){
  float y=b.p.y+b.s.y*.5f;
  if(y<=p.y+.0001f&&y>top)top=y;
 };
 query(center,half,[&](int i){if(!Terrain::ignore(i))support(i,boxes[i]);});
 Phys::soilQuery(center,half,support);
 if(!Phys::pieces)return top;
 // Sweep the entire sole from above. A narrow chip can lie between all
 // point samples. The occupied interval grows monotonically downwards.
 const float width=soleWidth;
 auto contact=[&](float y){return Phys::overlap({p.x,(p.y+y)*.5f,p.z},{width,(p.y-y)*.5f,width},mapMode?Phys::Standing:Phys::Any);};
 float lo=mx(p.y-down,top),hi=p.y;
 // A tall slab intersecting the top of the sweep is a wall, not a tread.
 if(contact(lo)&&!contact(p.y-.004f)){
  for(int k=0;k<10;k++){float mid=.5f*(lo+hi);if(contact(mid))lo=mid;else hi=mid;}
  top=hi;
 }
 return top;
}
namespace Swim {static bool drop(V);}
bool groundUser(V p,int kind){
 if(kind==1&&Swim::drop(p))return true;
 float height=kind==1?1.68f:1.12f;
 V h=kind==1?V{.26f,.863f,.26f}:V{.9f,.64f,.9f};
 for(int j=0;j<161;j++){
  float a=j*2.4f,r=j?j*.16f:0;
  V foot=p+V{r*sinf(a),3,r*cosf(a)};foot.y=level(foot,400);
  if(foot.y<(mapMode?-30:merseyMode?-9:-4)||overlap(foot+V{0,h.y+.03f,0},h))continue;
  if(kind==2&&!motorFits(foot,user.yaw))continue;
  user.eye=foot+V{0,height+.012f,0};user.mode=kind;user.grounded=true;user.v=user.vy=0;user.pitch=0;
  return true;
 }
 return false;
}
int ray(V o,V dir,float &dist,V &normal,const Flight::State* skip=nullptr){
 int row=-1;
 // Traverse by short ascending segments to avoid querying an entire diagonal rectangle.
 float end=dist;
 for(float a=0;a<end&&a<dist;a+=10){
  float b=mn(end,a+10);V half=dir*((b-a)*.5f);
  query(o+dir*a+half,{ab(half.x)+.002f,ab(half.y)+.002f,ab(half.z)+.002f},[&](int i){
   if(Terrain::ignore(i))return;const auto& p=boxes[i];if(rayBox(o,dir,p.p,p.s*.5f,dist,normal))row=i;
  });
 }
 if(Phys::ray(o,dir,dist,normal))row=-2;
 if(Terrain::ray(o,dir,dist,normal))row=-3;
 if(Flight::airportRay(o,dir,dist,normal,skip))row=-4;
 if(Sleigh::ray(o,dir,dist,normal))row=-6;
 return row;
}
#include "services.inc"
#include "save06.inc"
namespace ShipGuest {
 static bool active();static int slot();static bool join(int);static void reset();static void advance();static Camera view();
 static void recover();static bool driving(int);static void command(int,float&,float&,bool&);
}
namespace Swim {static bool floodDeck();}
// 1.33 m unconstrained rise. Integrate acceleration over the step so
// launch height is shared across shore, moving decks and the surface.
constexpr float jumpSpeed06=7.1f,gravity06=19.f;
constexpr float walkSpeed06=5.f,runSpeed06=9.8f;
#include "gait.inc"
#include "upright.inc"
#include "mersey_fleet.inc"
#include "london_people.inc"
#include "thames_fleet.inc"
namespace ShipGuest {static void reboard(int,const Marine::Walker&);static void follow();}
static float diveAxis(int seat);
#include "water_swim.inc"
static bool inPlane06(int who);
Camera walkView06(Camera eye,int who,float range=3.05f){
 // Feet follow the surface immediately. Ease the eye independently,
 // and shorten upward offsets underneath a low ceiling.
 auto& walker=who?guest:user;
 if(walker.mode==1&&walkEase06[who]!=0&&
    len(eye.eye-lastFallEye06[who])<.01f&&!replay){
  float off=walkEase06[who];
  if(off>0&&overlap(eye.eye+V{0,off*.5f,0},{.04f,off*.5f+.045f,.04f}))off=0;
  eye.eye.y+=off;
 }
 if(walker.mode==1&&!replay&&!inPlane06(who)&&!Swim::current(who,walker))eye=Gait::lens(eye,who,true);
 if(!third06[who])return eye;
 // Keep the crosshair on the actual eye ray. Narrow corridors shorten
 // the arm before a wall can appear between the eye and the walker.
 V d=-eye.dir+eye.right*.255f+eye.up*.093f,n;
 d=norm(d);
 ray(eye.eye,d,range,n);
 if(Swim::current(who,walker)){
  Marine::trace(eye.eye,d,range,n);
  if(d.y<0)range=mn(range,mx(0,(eye.eye.y-Swim::datum()-.24f)/-d.y));
 }
 if(range>.77f)eye.eye+=d*(range-.14f);
 return eye;
}
static float aim06[2]; // how far each player has the sights up
Camera getCamera(){
 if(Flight::active())return Flight::view();
 if(mapMode&&Arsenal::guiding(0))return Arsenal::guideView(0);
 if(watching)return Sleigh::chase(true);
 if(Marine::active())return Marine::view();
 if(Actors::riding>=0)return passenger();
 V aim=forward(user.yaw,user.pitch);
 if(user.mode!=2){Camera c=walkView06(look(user.eye,user.eye+aim),0);c.tanHalfY*=1-.42f*aim06[0];return c;}
 float heading=user.yaw+driveLookYaw;
 if(carCab06)return streetCarCamera(heading);
 return streetChase(heading);
}
void pointCamera(Camera cam,bool cursor,bool vehicles=false,const Flight::State* skip=nullptr){
 aimDir=cam.dir;
 if(cursor&&mouseX>0&&mouseY>0)aimDir=norm(aimDir+(cam.right*((2.f*mouseX/(split?W/2:W)-1)*cam.aspect)+cam.up*(1-2.f*mouseY/Ht))*cam.tanHalfY);
 aimDist=385;aimRow=ray(cam.eye,aimDir,aimDist,aimNormal,skip);
 if(vehicles){int car=Actors::trafficRay(cam.eye,aimDir,aimDist,aimNormal);if(car>=0)aimRow=-100-car;
  int boat=Marine::trace(cam.eye,aimDir,aimDist,aimNormal);if(boat>=0)aimRow=Marine::tag(boat);
  if(People::pick(cam.eye,aimDir,aimDist,aimNormal))aimRow=-13;
 }
 aimPoint=cam.eye+aimDir*aimDist;aimSource=aimRow==-2?Phys::raySource:aimRow;focusOwner=aimSource>=0?int(boxes[aimSource].group/100):0;
}
#include "fire06.inc"
namespace WorldTraffic {static void attend(V,float);static void rewind();static bool write(H);static bool read(H,const char*);static bool vast();}
namespace CarCuts {static void reset();static void sever(int,V,V,float,U);}
namespace HavenLife {static void reset();static void rideTick();}
namespace LondonPassengers {static void step();static void draw();static void reset();}
namespace ShipPeople {static void step();static void draw();static void reset();}
void clearWorld(bool restoring=false){
 LondonPassengers::reset();ShipPeople::reset();
 HavenLife::reset();Marine::reset();ShipGuest::reset();
 Swim::reset();
 CarCuts::reset();
 if(!restoring)Tape::reset();
 fallMotion06[0]=fallMotion06[1]={};walkEase06[0]=walkEase06[1]=0;Gait::reset();
 carCab06=false;for(int i=0;i<2;i++){third06[i]=false;zoom06[i]=0;kitTick06[i]=-100;pace06[i]=stride06[i]=0;}
 Holiday::reset(restoring);Audio::reset();Fire06::reset();
 Flight::reset();motorReset();Toy::clear();passengerCar=false;
 edited(-1);memset(removed,0,nbox);Doors::reset();Phys::reset();Phys::dirty=true;Terrain::reset();alight();Render::reset();Actors::reset();
 if(!streetMode)Actors::Staff06::reset();
 if(streetMode)streetVehicleReset();
 simTick=toolHits=eventCount=0;totalEvents=0;pause=slow=false;
}
#include "detached06.inc"
#include "street_chips.inc"
#include "street_damage.inc"
#include "london_parked.inc"
#include "door_use.inc"
int execute(Command cmd,bool remember);
#include "greenery.inc"
int execute(Command cmd,bool remember){
 if(remember&&(numEdits>=maxEdits()||replay)){notice("Reset or exit replay to edit");return 0;}
 double at=now();
 int n=0;
 if(cmd.id==-12||cmd.id==-13)return LondonParked::apply(cmd,remember);
 if(cmd.id==-14)return Doors::apply(cmd,remember);
 if(cmd.id==-15)return Greenery::apply(cmd,remember);
 if(cmd.id==-9){detached06(cmd);return 1;}
 if(cmd.id==-10||cmd.id==-11){CarCuts::apply(cmd);return 1;}
 if(cmd.id<=-100&&((remember&&streetMode)||cmd.mode==6||cmd.mode==7)){
  return CarCuts::parked(cmd,remember);
 }
 Actors::shed06.n=0;
 if(cmd.id==-8){motorPush(cmd);return 1;}
 if(cmd.id==-3&&(cmd.mode==1||cmd.mode==2))return Flight::LooseAir::applyChipKick(cmd,remember);
 if(cmd.id==-3){
  int moved=Phys::nudge(cmd.p,cmd.d);
  if(moved&&remember)edits[numEdits++]=cmd;
  return moved;
 }
 if(cmd.id==-4){
  Phys::roofLoad(int(cmd.d.x),cmd.p,cmd.strength,cmd.d.y);
  if(remember)edits[numEdits++]=cmd;
  return 1;
 }
 if(cmd.id==-1||cmd.id==-5){
  float drag=cmd.id==-1&&cmd.mode?Terrain::press06(cmd.d,cmd.p,cmd.strength,cmd.energy,cmd.mode):cmd.id==-5?Terrain::airTouch(cmd.d,cmd.p,cmd.strength):Terrain::touch(cmd.d,cmd.p,cmd.strength,0);
  if(drag>0&&remember){edits[numEdits++]=cmd;user.v*=clamp(1-drag,.4f,1);}
  return drag>0;
 }
 if(mapMode&&!cmd.id&&(cmd.mode==5?0:cmd.mode==4?cmd.strength:cmd.strength*(cmd.mode==2?2.f:1.f))>1.1f)uproar=1;
 if(mapMode&&!cmd.id&&cmd.strength>.25f)WorldTraffic::attend(cmd.p,mn(16,1.5f+2.6f*cmd.strength));
 if(cmd.id==-7)n=Flight::airportHit(cmd.p,cmd.strength);
 else if(cmd.id==-6)n=Sleigh::hit(cmd.p,cmd.d,cmd.strength);
 else if(cmd.id<=-100)n=Actors::trafficHit(-100-cmd.id,cmd.p,cmd.strength,streetMode&&(cmd.mode==1||cmd.mode==2),streetMode&&cmd.mode==1);
 else if(cmd.id>0&&cmd.id<OWNER_MAX)n=Phys::ownerHit(cmd.id);
 else if(!cmd.id)n=Phys::impact(cmd.p,cmd.strength,cmd.d,cmd.energy,cmd.mode)+(cmd.energy<=0?Flight::airportHit(cmd.p,cmd.strength):0);
 if(!cmd.id&&(cmd.mode==2||(cmd.mode==1&&cmd.energy>=.7f)))n+=Terrain::burst06(cmd.p,cmd.strength);
 if(mapMode&&!cmd.id)n+=Terrain::trackHit(cmd.p,cmd.strength,cmd.mode,len(cmd.d));
 if(!cmd.id)n+=People::impact(cmd);
 if(mapMode&&!cmd.id&&cmd.strength>.3f)Crowd::alarm(cmd.p,18+7*mn(6,cmd.strength),cmd.mode==2?1:3);
 if(n){
  if(remember)edits[numEdits++]=cmd;
  toolHits+=n;
  // A bumper breaking a fence is not a blast: it does not tear at the cars around.
  if(cmd.id>-100)Actors::react(cmd.p,cmd.id?56:mapMode&&cmd.mode==5?mn(9.9f,cmd.strength+9):cmd.strength+9);
  if(remember)for(int j=0;j<Actors::shed06.n;j++){
   auto& s=Actors::shed06[j];release06(s.p,s.dir,s.speed,s.kind,s.mask,s.colour);
  }
 }else if(!isTest&&cmd.energy<=0)notice("No movable material here");
 triggerCost+=1000*(now()-at);
 return n;
}
int bringDown(int id){
 if(id<1||id>=OWNER_MAX||ownerStart[id]==ownerStart[id+1])return 0;
 V p=boxes[ownerRows[ownerStart[id]]].p;
 return execute({simTick,id,p,{},0},true);
}
int strike(float r){
 if(aimRow==-1)return 0;
 if(Marine::tagged(aimRow))return Marine::hit(aimRow,aimPoint,r);
 if(aimRow<=-100)return execute({simTick,aimRow,Actors::localHit(-100-aimRow,aimPoint),aimDir,r},true);
 return execute({simTick,0,aimPoint,aimDir,r},true);
}
static int bellFrontage(int owner){
 // Use the same journalled edit path as the rest of the sandbox.
 return Phys::StreetBreak::frontage(owner,[](V p,float r,V d,float energy,int mode){
  return execute({simTick,0,p,d,r,energy,mode},true);
 });
}
void scenario(int n){
 for(int i=0;i<n;i++)bringDown(towerIDs[i]);
}
U stateHash(){return Phys::digest()^Terrain::digest()^CarCuts::digest();}
// The Skipton map is named skipton.bin. Windows folds filename case.
// Save, recovery and the temporary transaction always use a distinct stem.
struct SlotNames { const char *bin,*bak,*tmp; };
static constexpr SlotNames districtSaves[]={
 {SAVE_SLOT06 ".bin",SAVE_SLOT06 ".bak",SAVE_SLOT06 ".tmp"},
 {"Bell-Street.bin","Bell-Street.bak","Bell-Street.tmp"},
 {"Kingshaven.bin","Kingshaven.bak","Kingshaven.tmp"},
 {"Skipton-player.bin","Skipton-player.bak","Skipton-player.tmp"},
 {"native-check.bin","native-check.bak","native-check.tmp"}
};
// Every map has a save file of its own, found by the map's name.
static SlotNames mapSave(){
 static char names[3][24];U h=2166136261u;for(const char* c=worldName;*c;c++)h=(h^B(*c))*16777619u;
 const char* ends[]={"bin","bak","tmp"};for(int i=0;i<3;i++)sprintf(names[i],"Map-%08x.%s",h,ends[i]);
 return {names[0],names[1],names[2]};
}
static SlotNames saveNames(){if(mapMode&&!isTest)return mapSave();return districtSaves[isTest?4:activeDistrict()];}
void save(){
 if(replay)return;
 // BWC8: BWC7 payload + fire section + CRC footer (Save06). Installed
 // atomically with the previous save kept as .bak for recovery.
 Record data={0x42574338,mapIdentity(),U(numEdits),U(simTick),mapMode?Arsenal::standing(0):user,stateHash(),mapMode?Arsenal::standing(1):guest,int(split),int(passengerCar)};
 auto files=saveNames();const char *tmp=files.tmp,*bin=files.bin,*bak=files.bak;
 H f=openf(tmp,true);
 bool ok=valid(f)&&put(f,&data,sizeof data)&&put(f,edits,numEdits*sizeof(Command))&&Flight::writeState(f)&&motorWrite(f)&&Holiday::write(f)&&Fire06::write(f)&&People::write(f)&&(!mapMode||WorldTraffic::write(f))&&Marine::write(f)&&FlushFileBuffers(f);
 closef(f);
 if(ok)ok=Save06::appendFooter(tmp);
 if(ok)ok=Save06::install(tmp,bin,bak);
 if(ok)logline("SAVE tag=BWC8 edits=%d tick=%d fire=%d crc=footer backup=kept",numEdits,simTick,Fire06::nCells);
 notice(!ok?"Save unavailable":mapMode?"Game saved":merseyMode?"Saved Kingshaven":skiptonMode?"Saved Skipton":streetMode?"Saved Bell Street":"Saved London damage and player");
}
void replayStart(bool load,bool fast){
 if(replay)return;
 Marine::checkpoint={};People::recorded=false;
 Record data={0x42574337,cityHash,U(numEdits),U(simTick),user,stateHash(),guest,int(split),int(passengerCar)};
 if(load){
  // Try the current save, then the .bak rotated in by the last save.
  // BWC8 must carry a valid CRC footer; BWC6/BWC7 load unverified.
  auto attempt=[&](const char* path)->bool{
   bool footerOk=Save06::verify(path,false);
   if(!footerOk&&!Save06::verify(path,true))return false;
   H f=openf(path);Command *temp=make<Command>(65536);
   bool ok=valid(f)&&get(f,&data,sizeof data)&&
    (data.tag==0x42574336||data.tag==0x42574337||data.tag==0x42574338)&&
    (data.tag==0x42574338?footerOk:true)&&
    (data.hash==mapIdentity()
    #ifdef LONDON_BOROUGHS
     ||(!streetMode&&londonBase&&(data.hash==oldLondonHash||
        (londonOldEnd>londonBase&&data.hash==previousLondonHash)))
    #endif
    )&&data.count<=U(maxEdits())&&data.ticks<6048000&&
    get(f,temp,data.count*sizeof(Command))&&
    Flight::readState(f,data.tag==0x42574336)&&motorRead(f)&&Holiday::read(f)&&
    (data.tag!=0x42574338||(Fire06::readPending(f)&&People::read(f,path)&&(!mapMode||WorldTraffic::read(f,path))&&Marine::read(f,path)));
   closef(f);
   for(U i=0;ok&&i<data.count;i++){
    auto& e=temp[i];
    if(Actors::oldPopulation&&e.id<=-100-Actors::reserveStart()&&e.id> -100-(Actors::nCars-Actors::reserveCars))e.id-=Actors::reserveCars;
    ok=(e.id>=-1||e.id==-8||e.id==-7||e.id==-6||e.id==-3||e.id==-4||e.id==-5||(e.id<=-100&&e.id> -100-Actors::nCars))&&e.id<OWNER_MAX&&e.tick>=0&&U(e.tick)<=data.ticks&&(i==0||e.tick>=temp[i-1].tick)&&ab(e.p.x)<15000&&ab(e.p.y)<15000&&ab(e.p.z)<(skiptonMode?21000:17000)&&e.strength>=0&&e.strength<=((e.id==-5||e.id==-4)?1000:100)&&((e.mode>=0&&e.mode<=2)||(e.id==-8&&(e.mode==5||e.mode==9||((e.mode==3||e.mode==4||e.mode>=6&&e.mode<=8)&&(mapMode||e.p.z>4992.f))))||(!e.id&&(e.mode==4||(mapMode&&e.mode>=8&&e.mode<72))&&e.strength<=1.0f&&e.energy>0)||(!e.id&&e.mode==5&&e.strength<=4&&e.energy>0))&&e.energy>=0&&e.energy<1e6f&&(e.id==-4?(e.d.x>0&&e.d.x<OWNER_MAX*100.f&&e.d.y>=0&&e.d.y<=700):len(e.d)<=(e.id<0?17000.f:mapMode&&e.mode>=8?6000.f:1000.f));
    if(e.id==-15)ok=mapMode&&e.tick>=0&&U(e.tick)<=data.ticks&&(!i||e.tick>=temp[i-1].tick);
    else if(e.id==-12||e.id==-13)ok=e.tick>=0&&U(e.tick)<=data.ticks&&(!i||e.tick>=temp[i-1].tick)&&LondonParked::valid(e);
    if(e.id==-14)ok=e.tick>=0&&U(e.tick)<=data.ticks&&(!i||e.tick>=temp[i-1].tick)&&Doors::valid(e);
    if(e.id==-10||e.id==-11)ok=e.tick>=0&&U(e.tick)<=data.ticks&&(!i||e.tick>=temp[i-1].tick)&&CarCuts::valid(e);
    if(e.id<=-100&&(e.mode==6||e.mode==7))ok=e.tick>=0&&U(e.tick)<=data.ticks&&(!i||e.tick>=temp[i-1].tick)&&
     e.id<=-100-Actors::nRoad&&e.id> -100-Actors::nRoad-Actors::streetCars&&len(e.p)<26&&len(e.d)<17000&&e.strength>0&&e.strength<=100;
    if(e.id==-9)ok=e.tick>=0&&U(e.tick)<=data.ticks&&(!i||e.tick>=temp[i-1].tick)&&len(e.p)<18000&&
     ab(e.d.x)<3.15f&&ab(e.d.y)<=100&&e.d.z>=0&&e.d.z<(cityFleet()?Coach::modelCount:18)&&int(e.d.z)==e.d.z&&int(e.d.z)!=7&&int(e.d.z)!=16&&
     e.energy>=1&&e.energy<=16777215&&U(e.energy)==e.energy&&U(e.mode)<=0xffffff&&e.strength==0;
    if(e.id==-8)ok=ok&&e.energy<(cityFleet()?9+Cars06::merseySlots:9)&&e.energy==int(e.energy)&&ab(e.d.x)<=.161f&&ab(e.d.z)<=.161f&&
     (((e.mode==0||e.mode==5||e.mode==9)&&e.strength>0)||(e.mode>=1&&e.mode<=8&&e.mode!=5&&(mapMode||e.p.z>4992.f)&&ab(e.d.y)<3.15f&&
       ((e.mode!=4&&e.mode!=8)||(e.strength>.012f&&(e.d.x!=0||e.d.z!=0)))&&
       (e.strength>0||(e.d.x==0&&e.d.z==0))));
   }
   if(ok)ok=len(data.user.eye)<(skiptonMode?22000:18000)&&data.user.mode>=0&&data.user.mode<=2&&ab(data.user.yaw)<1e6f&&ab(data.user.pitch)<6.32f&&ab(data.user.v)<1000&&ab(data.user.vy)<1000;
   if(ok)ok=U(data.dual)<=1&&U(data.riding)<=1&&U(data.guest.mode)<=2&&len(data.guest.eye)<(skiptonMode?22000:18000)&&ab(data.guest.pitch)<6.32f&&ab(data.guest.yaw)<1.e6f;
   if(ok){numEdits=data.count;memcpy(edits,temp,numEdits*sizeof(Command));}
   dealloc(temp);
   if(!ok)Fire06::clearPending();
   return ok;
  };
  auto files=saveNames();const char *bin=files.bin,*bak=files.bak;
  bool ok=attempt(bin);
  if(!ok&&attempt(bak)){ok=true;logline("SAVE recovered from backup %s",bak);
   notice("Recovered backup save");}
  if(!ok){notice("No compatible native save");return;}
 }
 if(!numEdits&&!load&&!Tape::ready()){notice("Make a change first");return;}
 if(!load){Marine::checkpoint=Marine::fleet;People::remember();Flight::remember();motorRemember();Holiday::remember();Fire06::clearPending();}else Holiday::reset(false);
 guestDestination=data.guest;dualDestination=data.dual;rideDestination=data.riding;
 destination=data.user;expected=data.digest;stopTick=data.ticks;replayIndex=0;
 clearWorld(true);if(mapMode)WorldTraffic::rewind();replay=true;score=fast?1:0;if(load)user=destination;
 if(!fast&&numEdits){user.mode=0;user.v=0;}
 feedbackUntil=0;Tape::begin(load,fast);
}
void replayCommands(){
 if(!replay)return;
 Tape::cue();
 while(replayIndex<numEdits&&edits[replayIndex].tick<=simTick)execute(edits[replayIndex++],false);
 if(simTick>=stopTick){
  U digest=stateHash();logline("REPLAY tick=%d edits=%d hash=%08x expected=%08x match=%d",simTick,numEdits,digest,expected,digest==expected);
  notice(digest==expected?"Damage restored":"Replay differs from recording");
  user=destination;replay=false;Flight::restore();motorRestore();Holiday::restore();Fire06::applyPending();Marine::restore();People::restore();
  guest=guestDestination;passengerCar=rideDestination;split=Actors::secondView=dualDestination;Actors::guest=guest.eye;ShipGuest::recover();
 }
}
void travel(float,float,float,bool,bool,int who=0);
namespace Rail {static void rideTick();}
namespace Lifts {static void step();static bool use(int);static bool input(float,int);static bool waiting(int);}
// The world moves sixty times a second and the picture whenever it is ready. A
// driven car is drawn part of the way between its last two places, so the road
// goes by evenly at any frame rate. Nothing but the picture sees this.
namespace Between {
static User from,real;static int at=-1;static bool on;
static void enter(){
 on=mapMode&&user.mode==2&&from.mode==2&&!replay&&!pause&&at==simTick-1&&!Flight::active();if(!on)return;
 V d=user.eye-from.eye;if(dot(d,d)>9){on=false;return;}
 real=user;const float t=clamp(Phys::blend,0,1);float turn=user.yaw-from.yaw;while(turn>3.14159265f)turn-=6.2831853f;while(turn<-3.14159265f)turn+=6.2831853f;
 user.eye=from.eye+d*t;user.yaw=from.yaw+turn*t;
}
static void leave(){if(on)user=real;on=false;}
}
void walkMotion06(int,float,float,bool,float);
float throttleInput,steeringInput;bool boostInput,brakeInput;
// Milliseconds spent on movement, physics, traffic, fires and doors, then people.
static double stepSpent[6];
void tick(){
 double clock=now();auto lap=[&](int k){const double t=now();stepSpent[k]+=1000*(t-clock);clock=t;};
 bool live=!replay;replayCommands();if(!live&&!replay)return;
 if(live){
  Tape::before();Between::from=user;Between::at=simTick;
  if(!isTest&&user.mode==2&&!Flight::active()&&!serviceBusy())travel(1.f/60,throttleInput,steeringInput,boostInput,brakeInput);
  if(streetMode)streetSlideCars(1.f/60);else londonSlideCars(1.f/60);
  Flight::step(1.f/60);Toy::step();if(merseyMode||(mapMode&&World::wet))Marine::advance();
 }
 if(live||replay)Holiday::step();
 if(live||replay)Terrain::trackTick();
 lap(0);
 #ifdef TEST_NATIVE06
 double beforePhysics=now();
 #endif
 Phys::tick(1.f/60);
 #ifdef TEST_NATIVE06
 double afterPhysics=now();
 Monitor06::frame.physics+=1000*(afterPhysics-beforePhysics);
 Monitor06::frame.contacts+=Phys::contacts;
 #endif
 lap(1);Actors::update(1.f/60,user.eye);lap(2);
 if(!streetMode)Actors::Staff06::tick(1.f/60);
 if(live&&!streetMode){Marine::advance();LondonPassengers::step();}
 Fire06::step(1.f/60,simTick);Doors::step();lap(3);
 #ifdef TEST_NATIVE06
 Monitor06::frame.traffic+=1000*(now()-afterPhysics);
 #endif
 serviceTick();++simTick;if(merseyMode&&live)HavenLife::rideTick();if(mapMode&&live){Rail::rideTick();ShipPeople::step();Lifts::step();}lap(4);if(mapMode)Crowd::step();lap(5);Tape::after(live);
}
struct Pad{U serial;unsigned short buttons;B lt,rt;short lx,ly,rx,ry;};
#include "sony06.inc"
#include "pads06.inc"
static float diveAxis(int seat){
 return float(!!(pad.buttons&4096)||keys[seat?'U':'E'])-mx(float(keys[seat?'O':'Q']),pad.lt/255.f);
}
void driveCrash(V p,float speed);
// A jump pressed a moment early or late still counts.
static float jumpWant06[2],jumpGrace06[2];
// Pull up onto something in front that a jump alone does not clear: a wall, a
// sill, a van roof. The hands reach a little above the waist, so with the
// jump that is a ledge up to about two and a half metres.
static bool haul(int who,V toward){
 const float h=1.68f,foot=user.eye.y-h;auto& g=Gait::body[who];V half={soleWidth,.843f,soleWidth};
 V ahead=user.eye+toward*.34f;ahead.y=foot+.62f;if(!blocked(ahead,{.2f,.3f,.2f}))return false;
 for(float out=.5f;out<.95f;out+=.2f){
  V q=user.eye+toward*out;q.y=foot+1.42f;
  const float top=footing(q,1.0f);if(top<foot+.42f||top>foot+1.38f)continue;
  // Room to rise beside it, and room to be there, bent double if need be.
  const float lift=top+.02f;bool low=false;
  if(blocked({user.eye.x,lift+.5f,user.eye.z},{soleWidth*.8f,.42f,soleWidth*.8f}))continue;
  if(blocked({q.x,lift+half.y+.03f,q.z},half)){low=true;if(blocked({q.x,lift+.51f,q.z},{soleWidth,.48f,soleWidth}))continue;}
  if(low)g.down=true;
  g.from=user.eye;g.to={q.x,lift+h,q.z};g.climbTime=.17f+.15f*(lift-foot);g.climb=.0001f;user.vy=0;user.grounded=false;return true;
 }
 return false;
}
void travel(float dt,float fwd,float side,bool boost,bool jump,int who){
 if(dt<=0)return;
 auto& gait=Gait::body[who];if(user.mode!=1)gait.climb=gait.slide=0;
 float h=user.mode==1?1.68f:1.12f;
 V dir=forward(user.yaw),right={-dir.z,0,dir.x};
 // Water stops a car, and its engine once the bonnet is under.
 if(user.mode==2&&mapMode){const float in=World::under(user.eye-V{0,1.13f,0},1.3f);if(in>0){user.v*=expf(-2.2f*in*dt);if(in>.6f){if(fwd&&simTick%300==0)notice("Engine flooded    /    V   Get out");fwd=side=0;boost=jump=false;}}}
 if(user.mode==0){
  V d=forward(user.yaw,user.pitch)*fwd+right*side+V{0,float(keys['E']-keys['Q']+!!(pad.buttons&512)-!!(pad.buttons&256)),0};
  user.eye+=d*(dt*(boost?77:15));user.eye.y=clamp(user.eye.y,mapMode?-30.f:merseyMode?-9.f:-4.f,680);return;
 }
 bool car=user.mode==2;
 if(!car&&Swim::move(who,dt,dir*fwd+right*side,boost,jump))return;
 bool continued=!car&&len(user.eye-lastFallEye06[who])<.01f,follow=continued&&user.grounded;
 V priorFoot=user.eye-V{0,h,0};float entrySpeed=ab(user.v);
 if(!car&&gait.climb>0){
  if(!continued){gait.climb=0;}else{
   gait.climb+=dt;const float t=clamp(gait.climb/gait.climbTime,0,1),up=1-(1-t)*(1-t),on=t*t*(3-2*t);
   user.eye={gait.from.x+(gait.to.x-gait.from.x)*on,gait.from.y+(gait.to.y-gait.from.y)*up,gait.from.z+(gait.to.z-gait.from.z)*on};user.vy=0;
   if(t>=1){gait.climb=0;user.grounded=true;V go=gait.to-gait.from;go.y=0;fallMotion06[who]=fwd>0?norm(go)*mn(walkSpeed06,len(go)*6):V{};Gait::land(who,3);}
   walkEase06[who]=0;lastFallEye06[who]=user.eye;Gait::feel(who,dt,0,0,true);return;
  }
 }
 if(!car){
  // Up again only where there is headroom.
  const bool want=Gait::wants(who);
  if(want)gait.down=true;
  else if(gait.down&&!blocked({user.eye.x,user.eye.y-h+.879f,user.eye.z},{soleWidth,.843f,soleWidth}))gait.down=false;
 }
 V pace=dir*fwd+right*side;pace=pace*((car?walkSpeed06:Gait::pace(who,boost))/mx(1,len(pace)));
 V motion=car?motorDrive(dt,fwd,side,boost,keys[32]||jump):V{};
 if(car&&mapMode)Greenery::car(dt);
 // A departing rider inherits the moving deck's horizontal velocity.
 // A teleport cannot carry that momentum to a different spawn.
 auto& drift=fallMotion06[who];
 if(car||len(user.eye-lastFallEye06[who])>.02f){drift={};jumpWant06[who]=jumpGrace06[who]=0;}
 if(!car){
  float& want=jumpWant06[who];float& grace=jumpGrace06[who];
  want=jump?.13f:mx(0,want-dt);grace=user.grounded?.1f:mx(0,grace-dt);
  if(user.grounded){
   Gait::ground(who,drift,pace,dir,dt);
  }
  if(want>0&&(user.grounded||grace>0)){user.vy=jumpSpeed06;user.grounded=false;want=grace=0;if(gait.slide>0){gait.slide=0;gait.rest=.25f;}}
  // In the air the body keeps its speed. The keys can bend it, not stop it dead.
  if(!user.grounded){
   float speed=len(pace);
   if(speed>.01f){V aim=pace/speed;drift+=Upright::most(aim*mx(speed,dot(drift,aim))-drift,30*dt);
    if(!replay&&fwd>0&&dot(aim,dir)>.5f&&user.vy<5.2f&&user.vy>-9.f&&haul(who,aim)){lastFallEye06[who]=user.eye;return;}
   }
  }
  motion=drift;
 }
 if(car)dir=forward(user.yaw);
 float range=len(motion)*dt;
 int n=1+int(range/.16f);motion=motion*(dt/n);
 V half=car?motorHalf():V{soleWidth,gait.down?.482f:.843f,soleWidth};
 if(!car&&mapMode){const float up=Phys::Mound::risen(user.eye-V{0,h,0});if(up>.02f)user.eye.y+=up<3?mn(up,.10f):up;}
 caught=false;if(!car&&mapMode&&Phys::pieces){V p=user.eye-V{0,h-half.y-.036f,0};caught=Phys::overlap({p.x,p.y+half.y-.37f,p.z},{half.x*.8f,.37f,half.z*.8f},Phys::Loose);}
 for(int step=0;step<n;step++){
  // Cars sweep the actual displacement once. The padded pedestrian
  // probe would otherwise rebound before the oriented hull ever touches.
  if(car){
   if(!(streetMode?streetDriveStep(motion,dt/n):londonDriveStep(motion,dt/n)))break;
   continue;
  }
  for(int a=0;a<2;a++){
   V dx=a?V{0,0,motion.z}:V{motion.x,0,0};
   if(!dx.x&&!dx.z)continue;
   V p=user.eye+dx,foot=p-V{0,h,0};
   V pos=foot+V{0,half.y+.036f,0};
   if(motorContact(pos,half,false))continue;
   if(!blocked(pos,half)){
    // Up a heap no faster than it can be climbed, and not where it is sheer.
    if(mapMode&&Phys::pieces&&user.grounded){
     const float up=Phys::slope(foot,foot.y-.6f)-foot.y;if(up>.40f)continue;
     if(up>.03f)p=user.eye+dx*clamp(1-1.9f*up,.35f,1.f);
    }
    user.eye=p;continue;
   }
   if(user.grounded){
    float y=footing(foot+V{0,stepHeight+.01f,0},stepHeight+.45f);
    float lift=y-foot.y+.016f;
    if(y>=foot.y-.1f&&!blocked(pos+V{0,lift,0},half)&&
       (lift<=0||!blocked(user.eye+V{0,half.y+.036f-h+lift,0},half))){
     user.eye=p;user.eye.y=y+h+.016f;continue;
    }
   }
   if(!replay&&len(dx)>.00001f&&Phys::pieces)execute({simTick,-3,pos,norm(dx),0},true);
  }
 }
 if(car){
  People::drive(priorFoot,dt,entrySpeed);
  streetRide(dt,priorFoot);
  return;
 }
 float v0=user.vy;
 user.vy=mx(-42,v0-gravity06*dt);float foot=user.eye.y-h;
 float rise=(v0>0?.5f*(v0+user.vy):user.vy)*dt;
 V q=user.eye;q.y=foot+(car?londonClimb-.012f:.39f);
 float floor=footing(q,1.0f+ab(user.vy*dt));
 if(!car&&mapMode&&Phys::pieces)floor=Phys::slope({user.eye.x,foot,user.eye.z},floor);
 if(!car&&Swim::landOnHull(who,{user.eye.x,foot,user.eye.z},mx(0,-rise),floor))return;
 if(!car&&user.vy<=0&&foot+dt*user.vy<=Swim::datum()+.18f&&foot>Swim::datum()-1.68f&&
    floor<Swim::datum()-.83f&&Swim::region(user.eye)){
  user.eye.y=foot+h+dt*user.vy;
  Swim::enter(who,motion*(n/dt),-user.vy);return;
 }
 if(!mapMode&&floor<(merseyMode?-9.f:-4.f))floor=-3.85f;
 float next=foot+rise;
 // Follow short descending steps while walking. At a ledge or after
 // jumping, keep the normal gravity and landing trajectory.
 // The London tyre contact patch follows small drops off paint and
 // paver joints. Keep genuine kerbs and ledges on the gravity path.
 bool descend=user.grounded&&foot-floor<=(car?.045f:stepDown+.012f);
 if((next<=floor+.018f||descend)&&user.vy<=0){
  if(car&&!replay){float strength=mx(ab(user.v),-2*user.vy);if(strength>6){V surface={user.eye.x,floor,user.eye.z};if(execute({simTick,-1,surface,priorFoot,strength},true))floor=level(q,4.f,true);}}
  next=floor+.012f;user.vy=0;user.grounded=true;}else user.grounded=false;
 if(rise>0&&(car?overlap:blocked)({user.eye.x,foot+half.y+.024f+rise*.5f,user.eye.z},half+V{0,rise*.5f,0})){
  next=foot;user.vy=0;
 }
 user.eye.y=next+h;
 if(user.grounded){
  // Whatever stopped the feet stops the body: no pushing on into a wall.
  if(v0<-2&&!descend)Gait::land(who,-v0);
  const V went=(user.eye-priorFoot)/dt;
  if(ab(went.x)<ab(drift.x)*.35f)drift.x=went.x;if(ab(went.z)<ab(drift.z)*.35f)drift.z=went.z;
 }else drift=drift*mx(0,1-.25f*dt);
 {V went=user.eye-priorFoot;went.y=0;Gait::feel(who,dt,len(went)/dt,side,user.grounded);}
 float change=priorFoot.y-next;
 walkEase06[who]=follow&&user.grounded&&ab(change)<.56f?
    clamp((walkEase06[who]+change)*expf(-16*dt),mn(-.21f,walkEase06[who]),.21f):
    // Off the ground: let a view that was still catching up finish.
    continued?walkEase06[who]*expf(-9*dt):0;
 if(ab(walkEase06[who])<.001f)walkEase06[who]=0;
 lastFallEye06[who]=user.eye;
}
#include "motoring.inc"
#include "london_driver_contacts.inc"
#include "flight.inc"
static bool inPlane06(int who){return Flight::aboard(who)!=nullptr;}
#include "tape05.inc"
#include "respawn06.inc"
#include "sleigh_flight.inc"
#include "sleigh_art.inc"
#include "elf_art.inc"
#include "elves.inc"
#include "toys.inc"
#include "arsenal.inc"
#include "strike.inc"
#include "arsenal_mesh.inc"
#include "arsenal_models.inc"
#include "arsenal_heavy.inc"
#include "arsenal_draw.inc"
#include "london_passengers.inc"
#include "ship_people.inc"
#include "models06.inc"
#include "street_life.inc"
#include "crowd.inc"
#include "map_rail_people.inc"
#include "emergency.inc"
#include "mersey_life.inc"
#include "skipton_life.inc"
void carDraw(){if(merseyMode)HavenLife::draw();else if(!skiptonMode)StreetLife::draw();
 else SkiptonLife::draw();
 if(!streetMode)LondonPassengers::draw();
 if(mapMode&&afloat()){Marine::draw();ShipPeople::draw();}
 motorRoad();if(Flight::book.parked){
  auto& p=Flight::book;motorBody(p.carState.choice,p.car.eye-V{0,1.12f,0},p.car.yaw,&p.carState);
 }if(user.mode==2)motorDraw(motorChoice);Flight::draw();Flight::details();Toy::draw();Sleigh::draw();Elves::draw();}

Camera guestView(){
 if(Flight::aboard(1))return Flight::view(1);
 if(mapMode&&Arsenal::guiding(1))return Arsenal::guideView(1);
 if(ShipGuest::active())return ShipGuest::view();
 if(passengerCar&&(user.mode==2||Flight::book.parked)){
  auto& driver=Flight::book.parked?Flight::book.car:user;
  V from=driver.eye+forward(driver.yaw+1.57079633f)*.38f+V{0,.17f,0};
  guest.eye=from;
  return look(from,from+forward(driver.yaw+guest.yaw,guest.pitch));
 }
 Camera c=walkView06(look(guest.eye,guest.eye+forward(guest.yaw,guest.pitch)),1);c.tanHalfY*=1-.42f*aim06[1];return c;
}
#include "teleport06.inc"
// Bell Street is a separate destination in the same world. Travel preserves
// damage. The explicit reset command is the only way to clear it.
void leaveStreet(){
 if(!streetMode||mapMode)return;
 Tape::reset(); // Live recording belongs to the departing district.
 if(user.mode==2)streetParkCar();
 Marine::release();
 bool holidayTown=merseyMode;Marine::region(false);streetMode=false;streetVehicleReset();merseyMode=skiptonMode=false;Flight::reset();passengerCar=false;
 if(holidayTown)Holiday::reset(false);
 if(split){guest={{-158,49,316},-.59f,-.17f,0,0,0,false};Actors::guest=guest.eye;}
}
void visitStreet(int spotId=0){
 if(merseyMode||skiptonMode)leaveStreet();
 if(user.mode==2)streetParkCar();
 if(!streetMode){Tape::reset();Marine::release();streetMode=true;Flight::reset();streetVehicleReset();}
 if(Flight::active())Flight::leave();
 if(mapMode){
  V eye=streetOrigin+World::head.start;float a=World::head.yaw;
  face(eye,eye+V{sinf(a),0,-cosf(a)});groundUser(user.eye,1);
  third06[0]=third06[1]=carCab06=passengerCar=false;Flight::storeGround(0);
  if(split){if(Flight::aboard(1))Flight::releaseSeat(1);if(!alongside06(user,guest))guest=user;Actors::guest=guest.eye;Flight::storeGround(1);}
  notice(World::head.name);return;
 }
 V eye=streetOrigin+(spotId==2?V{105,1.8f,7}:spotId==1?V{1,1.8f,-9}:V{-20,1.8f,2.9f});
 V dir=spotId==2?V{11,1,-7}:spotId==1?V{-.29f,.12f,-1}:V{.84f,.075f,-.55f};
 face(eye,eye+dir);groundUser(user.eye,1);user.pitch=atan2f(dir.y,len(V{dir.x,0,dir.z}));
 third06[0]=third06[1]=carCab06=passengerCar=false;
 Flight::storeGround(0);
 if(split){
  if(Flight::aboard(1))Flight::releaseSeat(1);
  if(!alongside06(user,guest))guest=user;
  Actors::guest=guest.eye;Flight::storeGround(1);
 }
 notice(spotId==2?"Airfield   /   V near the aircraft":spotId==1?"Winterbourne Road   /   M for travel":"Bell Street    /    V vehicle    M travel    5 collapse");
}
static void visitRegion(bool yorkshire,V eye,V toward,const char* name){
 if(mapMode){visitStreet();return;}
 bool change=yorkshire?!skiptonMode:!merseyMode;
 if(Flight::active())Flight::leave();
 if(change){
  leaveStreet();Tape::reset();Marine::region(!yorkshire);skiptonMode=yorkshire;merseyMode=!yorkshire;streetMode=true;
  if(merseyMode)Holiday::reset(false);
  Flight::reset();streetVehicleReset();
 }else if(user.mode==2)streetParkCar();
 face(eye,toward);
 if(!groundUser(eye,1))face(eye,toward);
 third06[0]=third06[1]=carCab06=passengerCar=false;Flight::storeGround(0);
 if(split){
  if(Flight::aboard(1))Flight::releaseSeat(1);
  if(!alongside06(user,guest))guest=user;
  Actors::guest=guest.eye;Flight::storeGround(1);
 }
 notice(name);
}
static void havenTravel(int i=-1){
 using namespace HighStreet::Haven;
 V p=merseyOrigin+V{-381,1.82f,1.3f},q=p+V{17,1.23f,-10.3f};
 if(i>=0&&i<55){
  auto f=sample[i].f;float d=i==41?12.f:i<40?3.1f:6.6f;
  p=f.at(0,1.74f,-d);q=f.at(0,2.2f,3);
 }else if(i>=83){
  constexpr V places[]={{-3568,1.8f,-2993},{-305.55f,-4.89f,44},{-313,1.7f,56},{3870,1.74f,1918},{2650,1.7f,302},{904,1.78f,3458},{-340,1.73f,-243},{2085,1.74f,20},{-367,1.8f,1.2f},{302,1.79f,-241.f},{-780,1.78f,475},{-540,1.78f,235},{-790,1.75f,3404},{1668,1.79f,-3441},{-3077,1.78f,-4069},{3882,1.77f,-1920},{-3880,1.77f,0},{-3895,1.74f,1919}};
  if(i<101){p=merseyOrigin+places[i-83];q=p+(i==83?V{8,1,-7}:i==84?V{6,-.29f,12}:i==88?V{-90,6,23}:V{8,.28f,-9});
   if(i>=91){
    constexpr V views[]={{19,1,-8},{12,18,-21},{0,3,-38},{-1,2,-22},{4,6,37},{-9,1.2f,-19},{6,1,23},{-5,1,-14},{-9,1,19},{17,1,-16}};
    q=p+views[i-91];
   }
  }
 }
 visitRegion(false,p,q,"Kingshaven   /   M   Travel and tests");
 if(i>=55&&i<83)merseySelectCar(i-55);
 if(i==47||i==84||i==85)notice("G / Triangle on the platform to ride");
}
static void havenStress(){
 for(int i=0;i<3;i++)bringDown(70000+i);
}
static void skiptonTravel(int i=0){
 constexpr V stop[]={{84,2,-164},{-78.9f,2,-136.3f},{166,2,-371},{-523.1f,2,136},{116,2,-335},{-123.5f,2,-62}};
 constexpr float yaw[]={-.176f,-.93f,.11f,2.93f,-.135f,1.31f};
 V p=skiptonOrigin+stop[i];visitRegion(true,p,p+forward(yaw[i]),"Skipton   /   M travel");
}
void toggleSplit(){
 ShipGuest::reset();
 passengerCar=false;Flight::book.parked=0;
 if(split){
  auto* other=Flight::aboard(1);auto* first=Flight::aboard(0);
  if(other){
   bool transfer=other->pilot==2&&!first;
   Flight::releaseSeat(1);
   if(transfer){Flight::Bind use(*other);Flight::pilot(0);}
  }
 }
 split=!split;Actors::secondView=split;
 if(split){guest={{-158,49,316},-.59f,-.17f,0,0,0,false};if(streetMode&&!alongside06(user,guest))guest=user;Actors::guest=guest.eye;if(!Flight::book.start[1].valid)Flight::storeGround(1);}
 notice(split?"Player 2    /    Controller or IJKL":"One player");
}
void startCompanion06(){
 if(!split||Flight::aboard(1))return;
 joinVehicle(1);
 if(ShipGuest::active())return;
 if(Flight::aboard(1)){
  auto& book=Flight::book;
  if(book.approach[0].valid)book.start[1]=book.approach[1]=book.approach[0];
 }else if(!passengerCar&&guest.mode==1){Flight::book.approach[1]={};Flight::storeGround(1);}
 else if(passengerCar){auto origin=Flight::book.start[0];origin.mode=4;origin.player.mode=1;Flight::book.start[1]=origin;Flight::book.approach[1]={};}
}
void joinSplit06(){
 toggleSplit();
 if(split&&!Menu::page&&(Flight::active()||Marine::active()||user.mode!=0))startCompanion06();
}
#include "london_vehicle.inc"
#include "playPad06.inc"
#include "mersey_controls.inc"
#include "london_ship_guest.inc"
#include "map_rail_ride.inc"
#include "lifts.inc"
// Both sticks, or the mouse, fly the missile.
static void steerMissile(int who,float dt){
 if(pause||help)return;const bool own=!who;const float back=invertLook?-1.f:1.f;
 const float x=2.1f*clamp(axisPad(pad.rx)+axisPad(pad.lx),-1,1),y=1.9f*clamp(axisPad(pad.ry)+axisPad(pad.ly),-1,1)*back;
 const float kx=own?2.f*(keys['D']-keys['A']+(!split)*(keys[39]-keys[37])):2.f*(keys[39]-keys[37]),ky=own?(!split)*1.7f*(keys[38]-keys[40]):1.7f*(keys[38]-keys[40]);
 Arsenal::guideInput(who,(own?dragX*.0036f*sensitivity:0)+dt*(x+kx),(own?-dragY*.0036f*sensitivity*back:0)+dt*(y+ky),
  own&&(keys[16]||keys['W'])||(pad.buttons&(4096|64|512)),own&&keys['S']||pad.lt>90,
  own&&(hitClick||bigClick||pressed['G'])||!own&&pressed['N']||(pad.rt>=74&&prior.rt<74)||tap(8192),own&&pressed['C']||viewPad());
}
void inputGuest(float dt){
 if(!split)return;
 auto&g=guest;
 auto done=[](){Actors::guest=guest.eye;pad=prior={};};
 if(replay){done();return;}
 if(mapMode&&Arsenal::guiding(1)){steerMissile(1,dt);done();return;}
 if(pressed['Y']){joinVehicle(1);done();return;}
 if((!ShipGuest::driving(-1)||tap(2))&&control06(1)){done();return;}
 if(ShipGuest::controls(dt)){done();return;}
 Flight::Bind use(Flight::forSeat(1));
 if(Flight::currentAir().pilot==2){Flight::guestControls(dt);done();return;}
 if(Flight::currentAir().walkers[1].inside){
  if(pressed['M']||tap(32768)){if(tap(32768)&&Flight::currentAir().pilot)notice("Pilot seat occupied");else Flight::pilot(1);}
  else if(pressed['O']||exitPad06())Flight::leaveSeat(1);
  else Flight::walk(1,keys['I']-keys['K']+axisPad(pad.ly),keys['L']-keys['J']+axisPad(pad.lx),
   dt*(2.f*(keys[39]-keys[37])+2.68f*axisPad(pad.rx)),dt*(1.67f*(keys[38]-keys[40])+2.68f*axisPad(pad.ry)*(invertLook?-1.f:1.f)));
  done();return;
 }
 if(mapMode&&Lifts::input(dt,1)){done();return;}
 if(tap(32768)&&!passengerCar){joinVehicle(1);done();return;}
 g.yaw+=steady06(1)*dt*(2.f*(keys[39]-keys[37])+2.68f*axisPad(pad.rx));
 g.pitch=clamp(g.pitch+steady06(1)*dt*(1.67f*(keys[38]-keys[40])+2.68f*axisPad(pad.ry)*(invertLook?-1.f:1.f)),-1.53f,1.53f);
 if(passengerCar){
  if((user.mode!=2&&!Flight::book.parked)||pressed['M']||tap(32768)){passengerCar=false;guest.eye+=forward((Flight::book.parked?Flight::book.car.yaw:user.yaw)+1.5708f)*1.7f;Flight::book.parked=0;}
  else guestView();
  done();return;
 }
 if(pressed['M']||exitPad06()){User temp=user;user=g;if(g.mode==1)user.mode=0;else groundUser(g.eye,1);g=user;user=temp;}
 float f=clamp(keys['I']-keys['K']+axisPad(pad.ly),-1,1),s=clamp(keys['L']-keys['J']+axisPad(pad.lx),-1,1);
 if(g.mode==1){walkMotion06(1,f,s,keys[16]||pad.buttons&64,dt);User temp=user;user=g;travel(dt,f,s,keys[16]||pad.buttons&64,pressed['U']||tap(4096),1);g=user;user=temp;}
 else{
  V add=forward(g.yaw,g.pitch)*f+forward(g.yaw+1.5707963f)*s+V{0,float(keys['U']-keys['O']+!!(pad.buttons&512)-!!(pad.buttons&256)),0};
  g.eye+=add*(dt*((keys[16]||pad.buttons&64)?77:15));g.eye.y=clamp(g.eye.y,-4,680);
 }
 Actors::guest=g.eye;
 if((pressed[186]||tap(16384))&&!pause&&!help&&!Lifts::use(1))Doors::use(g);
 if(!pause&&!help&&(pressed['N']||pressed['B']&&keys[17]||kitPress06(1))){
  pointCamera(guestView(),false,true);
  if(keys[17])bringDown(focusOwner);else {
   int k=Toy::selected;Toy::selected=Toy::guestSelected;
   kitMotion06(1);Toy::use(radius,&g);Toy::selected=k;
  }
 }
 pad=prior={};
}
void consume(){dragX=dragY=wheelTicks=0;hitClick=bigClick=false;memset(pressed,0,sizeof pressed);}
void inputSample06(float dt){
 sampleDt06=dt;curve06(pad);curve06(prior);curve06(host06);curve06(hostPrior06);
 if(pressed[122])toggleFull();
 if(!Menu::page&&!replay){
  auto chord=[](const Pad& p,const Pad& before,int key){return (p.buttons&32)&&(p.buttons&key)&&!(before.buttons&key);};
  bool start=chord(pad,prior,16)||chord(host06,hostPrior06,16)||joinBySpare06||pressed[113];
  bool cabin=split&&(chord(pad,prior,32768)||chord(host06,hostPrior06,32768));
  bool freeze=chord(pad,prior,128)||chord(host06,hostPrior06,128);
  if(start||cabin||freeze){
   viewTap06[0]=viewTap06[1]=false;
   if(start)joinSplit06();
   else if(cabin){
    int who=chord(pad,prior,32768)?1:0;
    if((who&&Marine::active())||(!who&&ShipGuest::active())||Swim::current(1-who,who?user:guest))joinVehicle(who);
    else if(!Flight::aboard(1-who))notice("The other player needs a ship or aircraft");
    else if(Flight::aboard(1-who)!=Flight::aboard(who))joinVehicle(who);
   }
   else{pause=!pause;notice(pause?"Frozen    /    Create + R3 to resume":"Resumed");}
   consume();return;
  }
 }
 stopTrigger06(split?1:0);
 if(split){Pad g=pad,old=prior;pad=host06;prior=hostPrior06;stopTrigger06(0);host06=pad;pad=g;prior=old;}
 if(routeMenu06()){
  if(!Menu::localPanel()||pause){mouseFiring=false;viewTap06[0]=viewTap06[1]=false;consume();return;}
  int blocked=Menu::blocks(0)?0:1;
  if(!blocked||!hasController07[1]){mouseFiring=false;consume();}
  if(auto* a=Flight::aboard(blocked);a&&a->pilot==blocked+1){
   a->pitchStick=a->bankStick=a->rudder=a->thrust=0;a->braking=0;
  }
  if(Menu::blocks(0)){
   viewTap06[0]=false;throttleInput=steeringInput=0;boostInput=brakeInput=false;
   Marine::throttle=Marine::rudder=0;Marine::brake=false;
   bool held[256];memcpy(held,keys,sizeof keys);memset(keys,0,sizeof keys);
   if(!mapMode&&tap(8192))circleRespawn06(1);else inputGuest(dt);
   memcpy(keys,held,sizeof keys);
   consume();return;
  }
  viewTap06[1]=false;pad=prior={};
 }
 if(!Menu::blocks(0)&&mouseFiring&&!pause&&!replay&&(mapMode?Toy::selected!=7&&Toy::selected!=4&&Arsenal::ready(0):Toy::selected==15&&simTick-kitTick06[0]>=5))hitClick=true;
 if(pause&&!replay){if(tap(4096)||tap(128)||((host06.buttons&~hostPrior06.buttons)&(4096|128)))pause=false;consume();return;}
 if(mapMode&&!split&&!replay&&!pause&&Arsenal::guiding(0)){steerMissile(0,dt);if(pressed['H'])hud=!hud;consume();return;}
 bool recovered=!replay&&!mapMode&&tap(8192);
 if(recovered){viewTap06[split?1:0]=false;circleRespawn06(split?1:0);}
 if(recovered){if(!split){consume();return;}pad=prior={};}
 if(pressed[118]&&!replay&&!recovered){
  if(!split)toggleSplit();
  auto* lead=Flight::aboard(0);
  Flight::launch(1,lead?lead->model:2,true);consume();return;
 }
 if(split&&!replay&&!recovered&&!Menu::blocks(1))inputGuest(dt);
 if(split){pad=host06;prior=hostPrior06;}
 if(Menu::blocks(0)){consume();return;}
 if(mapMode&&split&&!replay&&!pause&&Arsenal::guiding(0)){steerMissile(0,dt);consume();return;}
 if(split&&!mapMode&&!replay&&tap(8192)){viewTap06[0]=false;circleRespawn06(0);consume();return;}
 if(!replay&&control06(0)){consume();return;}
 if(pressed['C']&&Flight::forSeat(0).walkers[0].inside)third06[0]=!third06[0];
 if(pressed['C']&&!Flight::active()&&!Marine::active()){if(user.mode==2)carCab06=!carCab06;else third06[0]=!third06[0];}

 if(pressed['H'])hud=!hud;
 if(pressed['B']&&!keys[17]&&!Flight::active())slow=!slow;
 if(pressed[116]&&keys[17])save();if(pressed[120])replayStart(true,true);if(pressed[117]&&keys[17])replayStart(false,false);
 if(replay){consume();return;}
 if(pressed['0']&&!mapMode)Holiday::find();
 if(watching){Camera c=Sleigh::chase(true);user.eye=c.eye;if(keys['W']||keys['S']||keys['A']||keys['D']||pressed['F']||pressed['V']||dragX||dragY)Holiday::find();}
 if(mapMode){
  // One to four choose a weapon, the wheel steps through them.
  bool piloting=Flight::active()&&!Flight::forSeat(0).walkers[0].inside;
  if(!piloting&&user.mode!=2&&!pause&&!help){
   constexpr int slots[]={15,3,2,4,7,0};
   for(int i=0;i<6;i++)if(pressed['1'+i])Arsenal::pick(0,slots[i]);
   if(wheelTicks)Arsenal::pick(0,Arsenal::next(Toy::selected,wheelTicks>0?-1:1));
   if(pressed['G']&&Arsenal::planted(0)){Arsenal::detonate(0);pressed['G']=false;}
  }
  for(int k='5';k<='9';k++)pressed[k]=false;
  wheelTicks=0;pressed['1']=pressed['2']=pressed['3']=pressed['4']=pressed[219]=pressed[221]=false;
 }
 if(pressed['1'])spot(1);if(pressed['2'])spot(2);if(pressed['3'])spot(3);if(pressed['4'])spot(4);if(pressed['6'])spot(6);if(pressed['7'])spot(7);if(pressed['8'])spot(8);if(pressed['9'])spot(9);
 if(Flight::active()){if(!replay)Flight::controls(dt);consume();return;}
 if(!pause&&!help&&((keys[16]&&pressed['V'])||((pad.buttons&64)&&tap(32768)))&&
    (Marine::active()||Thames::onDeck())){
  Swim::overboard(Marine::active()?Marine::pilot():Actors::riding-Actors::Passage::berth);
  consume();return;
 }
 if(Marine::enabled()&&!pause&&!help&&Marine::controls(dt)){consume();return;}
 if(merseyMode&&HavenLife::rideInput(dt)){consume();return;}
 if(mapMode&&!pause&&!help&&!Flight::active()&&!Marine::active()&&(Lifts::input(dt,0)||Rail::rideInput(dt))){consume();return;}
 if(!streetMode&&user.mode==1&&!serviceBusy()&&tap(32768)&&londonVehicleToggle(false)){
  throttleInput=steeringInput=0;boostInput=brakeInput=false;consume();return;
 }
 if(tap(32768)&&(user.mode==1||serviceBusy())){
  bool busy=serviceBusy();useService();if(serviceBusy()||busy){consume();return;}
 }
 if(!pause&&!help&&!replay)serviceControls();
 if(serviceBusy()){dragX=dragY=wheelTicks=0;hitClick=bigClick=false;memset(pressed,0,sizeof pressed);return;}
 if(pressed['5']&&!replay&&!pause&&!help){
  if(merseyMode){havenTravel();havenStress();consume();return;}
  if(skiptonMode){skiptonTravel(1);consume();return;}
  if(mapMode){
   // The building in view, or the nearest one.
   int id=focusOwner;float best=90*90;
   if(!Phys::StreetBreak::building(id)){id=0;for(U i=0;i<World::head.places;i++){auto& a=World::places[i];V d=streetOrigin+a.p-user.eye;float q=dot(d,d);if(q<best&&Phys::StreetBreak::building(World::ownerAt(i))){best=q;id=int(World::ownerAt(i));}}}
   if(id&&numEdits<maxEdits()-64){bellFrontage(id);notice("Front wall cut away");}
   consume();return;
  }
  if(streetMode){
   if(numEdits>maxEdits()-64){notice("Reset to make room for more edits");consume();return;}
   if(user.mode==2)streetParkCar();
   face(streetOrigin+V{-23.6f,3.92f,6.7f},streetOrigin+V{-22.f,4.15f,-8.5f});
   for(int id=63000;id<63003;id++)bellFrontage(id);
   notice("Bell Street    /    Three shopfronts");
   consume();return;
  }
  spot(3);scenario(5);notice("Five towers   /   Live collapse");
 }
 if((pressed['E']||tap(16384))&&!pause&&!help&&!Swim::current(0,user)&&!Flight::boardDoor(user)&&!Lifts::use(0))Doors::use(user);
 if(pressed['F']||exitPad06()){
  if(user.mode==2)streetParkCar();
  if(user.mode==0){if(!groundUser(user.eye,1))notice("No safe footing");}
  else{user.mode=0;user.eye.y+=1.7f;notice("Free flight");}
 }
 if(pressed['V']||tap(32768)){
  if(streetMode)streetVehicleToggle();
  else londonVehicleToggle();
  throttleInput=steeringInput=0;boostInput=brakeInput=false;consume();return;
 }
 float step=(pause||help)&&user.mode!=0?0:dt;
 if(user.mode!=2){
  const float still=steady06(0);
  user.yaw+=still*(dragX*.0036f*sensitivity)+still*step*(2.f*(!split)*(keys[39]-keys[37])+2.68f*axisPad(pad.rx));
  user.pitch=clamp(user.pitch-still*dragY*.0036f*sensitivity*(invertLook?-1.f:1.f)+still*step*(1.67f*(!split)*(keys[38]-keys[40])+2.68f*axisPad(pad.ry)*(invertLook?-1.f:1.f)),-1.53f,1.53f);
 }else{
  driveLookYaw+=dragX*.0036f*sensitivity+step*axisPad(pad.rx)*2.68f;
  driveLookPitch=clamp(driveLookPitch+(-dragY*.0036f*sensitivity+step*axisPad(pad.ry)*2.68f)*(invertLook?-1.f:1.f),-.98f,.52f);
 }
 radius=clamp(radius+wheelTicks+float(pressed[221])-float(pressed[219]),.75f,18.f);
 bool boost=keys[16]||pad.buttons&64;
 float forwardInput=keys['W']-keys['S']+(user.mode==2?0:axisPad(pad.ly));
 if(user.mode==2)forwardInput+=(int(pad.rt)-int(pad.lt))/255.f;
 throttleInput=clamp(forwardInput,-1,1);steeringInput=clamp(keys['D']-keys['A']+axisPad(pad.lx),-1,1);
 boostInput=boost;brakeInput=keys[32]||(pad.buttons&4096);
 if(user.mode==1&&step>0)Flight::climbSteps(user,throttleInput);
 if(Flight::aboard(0)){consume();return;}
 if(user.mode==1)walkMotion06(0,throttleInput,steeringInput,boost,step);
 if(user.mode!=2)travel(step,throttleInput,steeringInput,boost,pressed[32]||tap(4096));
 if(!pause&&!help&&(!split||mouseX<W/2||(!hitClick&&!bigClick))&&(hitClick||bigClick||pressed['T']||pressed['X']||(kitPress06(0)&&user.mode!=2))){
  // Handheld toys follow the HUD reticle for both seats. Retain
  // free cursor targeting in the overhead driving view.
  pointCamera(getCamera(),user.mode==2&&(hitClick||bigClick),true);
  if(!pressed['T'])kitMotion06(0);
  if(pressed['T']){if(!bringDown(focusOwner))notice("Aim at a supported building");}
  else if(!Toy::use(bigClick?mx(radius,13.f):radius))notice("Aim at a destructible surface");
 }
 dragX=dragY=wheelTicks=0;hitClick=bigClick=false;memset(pressed,0,sizeof pressed);
}
// L2 or the right mouse button looks down the sights.
static void aiming06(float dt){
 for(int who=0;who<2;who++){
  const Pad& p=who||!split?pad:host06;const int tool=Arsenal::held(who);
  const bool on=mapMode&&(who?split:true)&&!Menu::page&&!pause&&!replay&&canKit06(who)&&!Flight::aboard(who)&&!Arsenal::guiding(who)&&!Swim::current(who,who?guest:user)&&
   tool!=Arsenal::Explosives&&tool!=Arsenal::Sledge&&(p.lt>90||(!who&&captured06&&dragging));
  aim06[who]+=((on?1.f:0.f)-aim06[who])*mn(1.f,dt*13);if(aim06[who]<.002f)aim06[who]=0;
 }
}
// While playing, the mouse looks about by itself: no button to hold, and the
// pointer stays out of the way until a menu opens.
static void mouseLook06(){
 static bool settled;const bool want=mapMode&&!isTest&&win&&!quitFlag&&GetForegroundWindow()==win&&!Menu::page&&!pause;
 if(want!=captured06){captured06=want;settled=false;ShowCursor(!want);if(want)dragX=dragY=0;}
 if(!captured06)return;
 Point at,mid={W/2,Ht/2};ClientToScreen(win,&mid);
 if(GetCursorPos(&at)){if(settled){dragX+=at.x-mid.x;dragY+=at.y-mid.y;}settled=true;if(at.x!=mid.x||at.y!=mid.y)SetCursorPos(mid.x,mid.y);}
 mouseX=split?W/4:W/2;mouseY=Ht/2;
}
void input(float dt){
 getInput();mouseLook06();aiming06(dt);
 inputSample06(dt);
}
}
