// How fast a plane crash plays. Real time, at most two ticks a frame and a picture after
// every step, as in play:  --map-speed [--street] [--long=30] [--lines=1440] [--level=3]
namespace SpeedQA {
using namespace Live;
// Read back only finished timers. Keep frame numbers attached across
// transitions so a delayed result never gets charged to a new scene.
struct Timing {
 int id;double total,pumpMs,simulation,draw,swap,gpu;
};
struct Pending {int id;bool busy;};
static Pending pending[8];static int sequence;
struct Pace {
 int first,bins[1001],frames,slow,samples;double gpuMax;Timing worst;
 double last[6],lastDraw[6],sim[6],scene[6];
 int percentile(int p)const{
  int n=(frames*p+99)/100;
  for(int i=0;i<=1000;i++)if((n-=bins[i])<=0)return i;
  return 1000;
 }
 void collect(int slot){
  auto& q=pending[slot];if(!q.busy)return;
  Q ready=0;getQ(timeQueries[slot],0x8867,&ready);if(!ready)return;
  Q ns=0;getQ(timeQueries[slot],0x8866,&ns);q.busy=false;
  if(q.id<=first)return;
  const double ms=ns*.000001;++samples;if(ms>gpuMax)gpuMax=ms;
  if(q.id==worst.id)worst.gpu=ms;
 }
 void record(Timing f){
  ++frames;if(f.total>50)++slow;
  ++bins[f.total>=1000?1000:int(f.total+.5)];
  if(f.total>worst.total){
   worst=f;
   for(int i=0;i<6;i++){sim[i]=stepSpent[i]-last[i];scene[i]=1000*(Visibility06::other[i]-lastDraw[i]);}
  }
 }
 void report(const char* name){
  for(int i=0;i<8;i++)collect(i);
  logline("COST %s frame=%d physics=%.2f people=%.2f lights=%.2f constants=%.2f upload=%.2f shadows=%.2f",name,worst.id,sim[1],sim[5],scene[1],scene[2],scene[3],scene[4]);
  logline("PACE %s frames=%d p95_ms=%d p99_ms=%d over50=%d gpu_samples=%d gpu_max_ms=%.2f",name,frames,percentile(95),percentile(99),slow,samples,gpuMax);
  logline("HITCH %s frame=%d ms=%.2f pump=%.2f ticks=%.2f render=%.2f swap=%.2f gpu=%.2f",name,worst.id,worst.total,worst.pumpMs,worst.simulation,worst.draw,worst.swap,worst.gpu);
 }
};
static void drive(const char* name,int seconds){
 Pace pace={};pace.first=sequence;
 double last=now(),debt=0;
 for(int s=0;s<seconds;s++){
  double movement=stepSpent[0],physics=stepSpent[1],people=stepSpent[5],dolls=Dolls::spent;
  const double sweep=Flight::airSpent[2],parts=Flight::airSpent[3],hull=Flight::airSpent[1];
  double frames=0,sum=0,worst=0,pic=0,tk=0;int ticks=0;float slow=0;const double start=now();
  while(now()-start<1){
   const double begin=now();const int id=++sequence,slot=id&7;
   for(int i=0;i<6;i++){pace.last[i]=stepSpent[i];pace.lastDraw[i]=Visibility06::other[i];}
   pace.collect(slot);const bool measure=!pending[slot].busy;
   const double inputStart=now();pump();const double t=now(),d=t-last;last=t;frames++;sum+=d;if(d>worst)worst=d;accumulate06(debt,mn(float(d),.08f));
   for(int i=0;i<catchUp06&&debt>=1./60;i++){const double a=now();tick();const float ms=float(1000*(now()-a));tk+=ms;if(ms>slow)slow=ms;ticks++;debt-=1./60;}
   Phys::blend=clamp(float(debt*60),0,1);const double r=now();Camera cam=getCamera();
   if(measure)startQ(0x88bf,timeQueries[slot]);
   render(cam,false,0,float(d));
   if(measure){endQ(0x88bf);pending[slot]={id,true};}
   const double drawn=now();pic+=drawn-r;SwapBuffers(dc);const double done=now();
   // GPU work overlaps CPU work. A negative GPU time means unavailable.
   pace.record({id,1000*(done-begin),1000*(t-inputStart),1000*(r-t),1000*(drawn-r),1000*(done-drawn),-1});
  }
  if(ticks&&opt("--timings")){
   logline("AIR %s %d sweep %.2f parts %.2f hull %.2f",name,s,
    (Flight::airSpent[2]-sweep)/ticks,(Flight::airSpent[3]-parts)/ticks,(Flight::airSpent[1]-hull)/ticks);
   logline("COST %s %d motion %.2f physics %.2f people %.2f dolls %.2f moving %d parts %d",name,s,
    (stepSpent[0]-movement)/ticks,(stepSpent[1]-physics)/ticks,(stepSpent[5]-people)/ticks,
    (Dolls::spent-dolls)/ticks,Phys::moving,Phys::pieces);
  }
  logline("FPS %s %02d fps %.0f worst %.0f ms ticks %d each %.1f slowest %.0f picture %.1f people %d",name,s,frames/sum,1000*worst,ticks,tk/mx(1,ticks),slow,1000*pic/frames,Crowd::count);
 }
 pace.report(name);
}
static void fly(int model,V at,V to,float pace){using namespace Flight;launch06(0,model,false);auto& a=plane;V f=norm(to-at);a.p=at;a.yaw=atan2f(f.x,-f.z);a.pitch=atan2f(f.y,__builtin_sqrtf(f.x*f.x+f.z*f.z));a.bank=0;a.v=f*(speed(model)*pace);a.gear=a.gearDown=0;a.throttle=.8f;}
// Test the bank left by this run rather than relying on an older save.
// Start from a clear patch on the street and head towards the greatest
// concentration of settled building material below the flight path.
static void approachFall(V tower){
 if(Flight::aboard(0))Flight::leave();
 user.mode=0;
 static float mass[64][64];memset(mass,0,sizeof mass);
 V goal={};float best=0;
 for(int i=0;i<Phys::bodies.n;i++){
  const auto& b=Phys::bodies[i];
  if(!b.asleep||b.pinned||b.buried||b.vehicle||b.p.y<0||b.p.y>20||!Phys::StreetBreak::building(b.owner))continue;
  int x=32+fl((b.p.x-tower.x)/5),z=32+fl((b.p.z-tower.z)/5);
  if(U(x)>=64||U(z)>=64)continue;
  float& total=mass[x][z];total+=b.mass;
  if(total>best){best=total;goal={b.p.x,0,b.p.z};}
 }
 // A major collapse transfers most of its mass into the height field.
 // Aim at its summit instead of the heaviest remaining loose object.
 float summit=0;
 for(int j=0;j<Phys::Mound::count;j++){
  const auto& t=*Phys::Mound::all[j];
  for(int k=0;k<1024;k++){
   const auto& cell=t.spot[k];if(cell.h<=mx(summit,2.25f))continue;
   summit=cell.h;
   goal={(t.x*32+(k&31)+.5f)*Phys::Mound::cellSize,0,(t.z*32+(k>>5)+.5f)*Phys::Mound::cellSize};
  }
 }
 V from={},dir={};float score=-1;
 for(int i=0;i<128;i++){
  V f{cosf(i*.049087385f),0,sinf(i*.049087385f)};
  for(int d=18;d<=42;d+=4){
   V p=goal-f*d;
   float y=floorY(p+V{0,2,0},4);if(ab(y)>.8f)continue;
   p.y=y;
   if(blocked(p+V{0,1.5f,0},{2.6f,1.25f,2.6f}))continue;
   float peak=0,previous=y;
   for(int k=0;k<d;k++){
    V q=p+f*k;
    float h=y;
    if(summit>0)Phys::Mound::top(q.x,q.z,h);
    else h=Phys::floor(q+V{0,6,0},7,false);
    if(summit>0&&h>previous+1.1f)break;
    previous=h;
    V body={q.x,mx(h,y)+1,q.z};
    bool wall=false;query(body,{1,.7f,1},[&](int row){if(!Terrain::ignore(row))wall=true;});
    if(wall||Phys::overlap(body,{1,.7f,1},Phys::Standing))break;
    if(k<4&&h>p.y+.15f)break;
    peak=mx(peak,h);
   }
   if(peak>score){score=peak;from=p;dir=f;}
  }
 }
 logline("BANK mass=%.1f peak=%.1f at=%.1f %.1f from=%.1f %.1f",best,score,goal.x,goal.z,from.x,from.z);
 if((best<=0&&summit<=0)||score<0)return;
 for(int drive=0;drive<=1;drive++){
  user.mode=0;user.eye=from+V{0,1.7f,0};user.yaw=atan2f(dir.x,-dir.z);user.pitch=0;user.v=0;
  if(drive){
   if(!WorldTraffic::bring(0)){logline("BANK No car space");return;}
   StreetMotor::board(0);if(user.mode!=2){logline("BANK Cannot board");return;}
   user.eye=from+V{0,1.132f,0};user.yaw=atan2f(dir.x,-dir.z);
  }else user.mode=1;
  const V start=user.eye;float up=0,jump=0,travelled=0,inside=0;
  auto sideView=[&](){
   const V side={dir.z,0,-dir.x};
   V best=user.eye+V{0,3,0};
   float clearance=0;
   for(int sign=-1;sign<=1;sign+=2){
    const V ray=norm(side*float(sign)+V{0,.24f,0}-dir*.28f);
    float distance=4.7f;
    V normal;
    ::Live::ray(user.eye,ray,distance,normal);
    if(distance>clearance){clearance=distance;best=user.eye+ray*(distance-.16f);}
   }
   return look(best,user.eye-V{0,.42f,0});
  };
  for(int k=0;k<900;k++){
   float last=user.eye.y;travel(1.f/60,1,0,false,false);tick();eventCount=0;
   up=mx(up,user.eye.y-start.y);jump=mx(jump,ab(user.eye.y-last));
   float top;if(drive&&Phys::Mound::top(user.eye.x,user.eye.z,top)){
    const float depth=top-user.eye.y+1.132f;
    if(depth>inside+.05f){
     logline("BANK crest tick=%d depth=%.2f speed=%.2f grounded=%d",k,depth,user.v,user.grounded);
    }
    inside=mx(inside,depth);
   }
   if(up>1&&user.eye.y-last>0&&user.eye.y-start.y>=up&&up-(user.eye.y-last)<=1)
    BellQA::frame(sideView(),drive?"car-rise":"foot-rise");
   travelled=dot(user.eye-from,dir);if(travelled>len(goal-from)+8)break;
  }
  logline("BANK drive=%d distance=%.2f up=%.2f jump=%.2f inside=%.2f",drive,travelled,up,jump,inside);
  BellQA::frame(sideView(),drive?"car-bank":"foot-bank");
 }
}
// Compare the same fall at the same ticks. Keep the camera independent
// of the wreck so the cost of a different view cannot mask a regression.
static void fixedTower(V tower){
 for(int floor=0;floor<100;floor++){
  const float delay=Phys::StreetBreak::sectionDelay(120.f,floor,1);
  if(delay!=Phys::StreetBreak::sectionDelay(120.f,floor,3456)||delay<0||delay>.055f||
     (!floor&&delay!=0)||(floor>=10&&delay!=.055f))fail("Tower storey timing");
 }
 logline("TOWER timing PASS shared storey start, maximum 55 ms");
 using namespace Flight;
 for(int i=0;i<240;i++){tick();eventCount=0;}
 fly(2,tower+V{0,0,330},tower,1);
 Camera c=look(tower+V{66,-60,82},tower-V{0,53,0});
 for(int s=1;s<=option("--long=",20);s++){
  const double motion=stepSpent[0],physics=stepSpent[1],start=now();
  int contacts=0,slept=0,woke=0,ejected=0;
  for(int i=0;i<60;i++){
   int before=Phys::sleeping;
   tick();eventCount=0;
   contacts+=Phys::contacts;
   int change=Phys::sleeping-before;
   if(change>0)slept+=change;else woke-=change;
  }
  const double ms=1000*(now()-start)/60;
  int sections=0,lumps=0,chips=0,supported=0,slow=0;
  Phys::syncLive06();
  for(int k=0;k<Phys::live06.n;k++){
   const auto& b=Phys::bodies[Phys::live06[k]];
   sections+=b.lane==64;lumps+=b.lane==128;chips+=b.chip;
   supported+=b.rest>0;slow+=dot(b.v,b.v)<1;
   ejected+=b.p.z<tower.z-25&&b.v.z<-3&&b.p.y>tower.y-25;
  }
  logline("TOWER %d ms=%.2f motion=%.2f physics=%.2f moving=%d sections=%d lumps=%d chips=%d supported=%d slow=%d contacts=%d sleepGain=%d sleepLoss=%d exit=%d edits=%d hash=%08x heap=%.2f",
   s,ms,(stepSpent[0]-motion)/60,(stepSpent[1]-physics)/60,Phys::moving,sections,lumps,chips,supported,slow,contacts,slept,woke,ejected,numEdits,stateHash(),Phys::Mound::heaped);
  if(s==4||s==8||s==10||s==14||s==18){
   Phys::blend=1;
   for(int i=0;i<4;i++){render(c,false,0,0);SwapBuffers(dc);}
   if(opt("--passes")){
    Render::Passes::on=true;
    for(int i=0;i<12;i++){render(c,false,0,0);SwapBuffers(dc);}
    Render::Passes::on=false;Render::Passes::report("tower");
   }
   if(opt("--overhead")){
    Camera top=look(tower+V{22,85,24},tower+V{0,-76,-38});
    char name[32];sprintf(name,"fall-%d",s);BellQA::frame(top,name);
   }
   if(opt("--shots")){char name[32];sprintf(name,"tower-%d",s);BellQA::frame(c,name);}
   logline("TOWER DRAW %d submitted=%d static=%d",s,submitted,staticCount);
  }
 }
 if(opt("--drive-bank"))approachFall(tower);
 logline("FPS DONE");
}
static void run(){
 using namespace Flight;BellQA::mapStart();auto& p=Quality::picks;Quality::choose(option("--level=",3));p.lines=option("--lines=",1440);p.sync=0;Quality::applySync();
 const V o=streetOrigin,tower=o+V{263,92,60};user.mode=0;clearWorld();visitStreet();consume();
 if(opt("--a380-offices")){
  const V goal=o+V{457,18,-6};
  fly(7,goal-V{speed(7)*3,0,0},goal,1);
  drive("offices",option("--long=",20));
  const auto& a=plane;
  const Camera view=Flight::view(0);
  auto surface=[](V p){
   const float y=mx(p.y+5,5.f);
   return runway({p.x,y,p.z},y+12);
  };
  const float ground=surface(a.p);
  const float cameraGround=surface(view.eye);
  logline("OFFICES crashed %d aircraft %.2f above %.2f camera %.2f above %.2f",a.crashed,a.p.y,ground,view.eye.y,cameraGround);
  if(!a.crashed||ground<-900||cameraGround<-900||a.p.y<ground||view.eye.y<cameraGround)fail("A380 office crash or ground clearance");
  logline("FPS DONE");return;
 }
 if(opt("--street")){ // into the shops, then watched from the pavement
  fly(2,o+V{-232,120,560},o+V{-232,6,59},.8f);drive("crash",9);if(Flight::aboard(0))Flight::leave();user.mode=0;V eye=o+V{-250,1.7f,92};const float g=floorY(eye+V{0,30,0},60);if(g>-900)eye.y=g+1.7f;user.eye=eye;const V f=norm(o+V{-232,2,59}-eye);user.yaw=atan2f(-f.z,f.x);user.pitch=0;drive("street",option("--long=",70));logline("FPS DONE");return;}
 fly(2,tower+V{0,60,900},tower+V{0,60,0},.6f);if(opt("--fixed-tower")){fixedTower(tower);return;}drive("before",4);
 fly(2,tower+V{0,0,330},tower,1);drive("crash",option("--long=",30));
 fly(2,o+V{-1800,340,-1500},o+V{-3000,340,-2400},.6f);drive("away",8);logline("FPS DONE");
}
}
