// CPU fixture for Test-KingshavenRoads.ps1. The native application entry
// is discarded by the linker. Build the live world and collision index
// in memory, without opening a window, loading assets or touching saves.
#define mainCRTStartup unusedApp
#include "london.cpp"
#undef mainCRTStartup

namespace Uplands {
using namespace Live;
using namespace HighStreet::Haven;
static bool pass=true;
static V centre[75000];
static int count;
static void append(const Bend *points,int n,bool backwards=false,int start=0,int stop=100){
 for(int s=start;s+1<n&&s<stop;s++){
  int j=backwards?n-2-s:s;
  int pieces=fl(chord(knot(points,n,j,1)-knot(points,n,j,0))/.13f)+1;
  for(int i=count?1:0;i<=pieces;i++){
   float t=i/float(pieces);V a=knot(points,n,j,backwards?1-t:t);
   if(count>=int(sizeof(centre)/sizeof(*centre)))fail("grade route overflow");
   if(count&&len(centre[count-1]-a)>.4f)fail("Discontinuous test route");
   centre[count++]=a;
  }
 }
}
template<int N> static void append(const Bend (&pts)[N],bool backwards=false,int start=0,int stop=100){
 append(pts,N,backwards,start,stop);
}
static V path(int i,int sign,float offset){
 int a=i?i-1:0,b=i+1<count?i+1:count-1;
 V f=norm(centre[b]-centre[a]);
 return merseyOrigin+centre[i]+V{f.z,0,-f.x}*(offset*sign);
}
// Compare the centre and each left lane with the actual support boxes.
static void measure(int id){
 for(int sign=-1;sign<=1;sign++){
  float previous=-1.e6f,step=0,grade=0,peak=0,dist=0;
  int cliffs=0,noRoad=0,bad=0;bool blocked=false;
  V worst={},incline={};
  for(int i=0;i<count;i++){
   V p=path(i,sign,1.55f);
   float y=ridge(p.x,p.z-merseyOrigin.z);
   p.y=y;
   float top=-1.e4f,tar=-1.e4f;
   query(p,{.001f,5,.001f},[&](int row){
    auto& b=boxes[row];
    float t=b.p.y+b.s.y*.5f;
    if(t<y-5||t>y+5)return;
    top=mx(top,t);if((b.flags&255)==2)tar=mx(tar,t);
   });
   if(tar<y-4)noRoad++;
   peak=mx(peak,top);
   if(i){
    dist+=len(centre[i]-centre[i-1]);
    float dy=ab(top-previous);
    if(dy>step){step=dy;worst=p;}
    if(dy>Road::climbHeight(Road::spec(Road::choices+Cars06::Hatch))){
     if(cliffs++<5)logline("STEP id=%d lane=%d xz=%.2f %.2f from %.3f to %.3f expected=%.3f surface=%.3f",id,sign,p.x,p.z-merseyOrigin.z,previous,top,y,tar);
    }
   }
   if(i>20&&i<count-20){
    V a=centre[i-20],b=centre[i+20];
    float d=ab(ridge(a.x,a.z)-ridge(b.x,b.z))/len(a-b);
    if(d>grade){grade=d;incline=p;}
   }
   bool obstruction=top>tar+.2f||top<y-.4f;
   if(!blocked&&obstruction&&++bad<4)logline("BLOCK id=%d lane=%d pos=%.2f %.2f expected=%.2f top=%.2f road=%.2f",id,sign,p.x,p.z-merseyOrigin.z,y,top,tar);
   blocked=obstruction;previous=top;
  }
  if(cliffs||bad||noRoad)pass=false;
  logline("GRADE id=%d lane=%d points=%d length=%.2f peak=%.2f maxgrade=%.2f%% at=%.2f %.2f step=%.3f at %.2f %.2f cliffs=%d barriers=%d bare=%d",id,sign,count,dist,peak,100*grade,incline.x,incline.z-merseyOrigin.z,step,worst.x,worst.z-merseyOrigin.z,cliffs,bad,noRoad);
 }
}
// Drive a production hatchback with closed-loop throttle and steering.
// Use the ordinary engine, static collision sweep and suspension. A
// collision fails the run immediately, before the car can break through
// an obstacle. Disable edit recording and remove other road users.
static bool run(int id,int sign,int model,float offset,float speed){
 simTick=eventCount=0;user={};motorChoice=Road::choices+model;motorReset();replay=true;Actors::nNear=0;
 int cursor=sign>0?0:count-1,finish=sign>0?count-1:0;
 auto position=[&](int i){return path(i,sign,offset);};
 V start=position(cursor),f=norm(position(cursor+sign*3)-start);
 start.y=floorY(start+V{0,5,0},10);
 user={start+V{0,1.132f,0},atan2f(f.x,-f.z),0,0,0,2,true};
 int still=0,air=0;float error=0;
 constexpr float dt=1.f/60;
 for(;simTick<90000;simTick++){
  V p=user.eye;p.y=0;
  int next=cursor;
  for(int k=1;k<72;k++){
   int j=cursor+k*sign;if((finish-j)*sign<0)break;
   if(len(position(next)-p)>len(position(j)-p))next=j;
  }
  cursor=next;
  float dist=len(position(cursor)-p);error=mx(error,dist);
  if((finish-cursor)*sign<12&&dist<.75f&&!air){
   logline("DRIVE PASS id=%d sign=%d model=%d offset=%.2f speed=%.1f ticks=%d max_error=%.3f air=0 hits=0",id,sign,model,offset,speed,simTick,error);
   return true;
  }
  int target=cursor;
  while(target!=finish&&len(position(target)-p)<7.f)target+=sign;
  V ahead=position(target)-p,forwardDir=forward(user.yaw),right={-forwardDir.z,0,forwardDir.x};
  float turn=clamp(atan2f(dot(ahead,right),dot(ahead,forwardDir))*1.75f,-1,1);
  float throttle=clamp((speed-user.v)*.35f+.05f,-.47f,.81f);
  V prior=user.eye-V{0,1.12f,0};
  V motion=motorDrive(dt,throttle,turn,false,false)*dt;
  bool loose=false;
  if(Road::streetBlocked(prior+motion,user.yaw,false,&loose)){
   auto& s=Road::sweep;
   int row=s.row;Box b=row>=0?boxes[row]:Box{};
   logline("HIT id=%d sign=%d model=%d xz=%.2f %.2f pitch=%.3f speed=%.2f y=%.2f row=%d mat=%u xyztop=%.2f %.2f %.2f %.3f",id,sign,model,p.x,p.z-merseyOrigin.z,wheelState.pitch,user.v,prior.y-.012f,row,b.flags&255,b.p.x,b.p.y,b.p.z-merseyOrigin.z,b.p.y+b.s.y*.5f);
   break;
  }
  user.eye+=motion;
  streetRide(dt,prior);
  if(!user.grounded)++air;
  if(simTick>120&&user.v<.1f)still++;else still=0;
  if(still>90||dist>2.6f||!user.grounded&&air>200)break;
 }
 logline("DRIVE FAIL id=%d sign=%d model=%d offset=%.2f speed=%.1f tick=%d progress=%d/%d xz=%.2f %.2f y=%.3f err=%.3f air=%d",id,sign,model,offset,speed,simTick,cursor,count,user.eye.x,user.eye.z-merseyOrigin.z,user.eye.y-1.132f,error,air);
 return false;
}
static void drive(int id){
 measure(id);
 for(int sign=-1;sign<=1;sign+=2)if(!run(id,sign,Cars06::Hatch,1.55f,7.2f))pass=false;
}
// Centre lines from Parish::markets() and parkland(). Keep these
// independent of the renderer so routing changes need to pass the scan.
static void test(){
 logline("UPLAND 0=Dunley-motorway 1=Dunley-northeast 2=Dunley-city 3=Castle");
 count=0;append({{1890,-3360},{2105,-3091},{2100,-2780}});drive(0);
 count=0;append({{1440,-3380},{1582,-3356},{1692,-3372},{1890,-3360},{2065,-3417},{2217,-3332}},false,3,4);
 append({{4020,-3840},{3748,-3992},{3311,-3942},{3086,-3682},{2570,-3639},{2376,-3471},{2065,-3417}},true);drive(1);
 count=0;append({{3520,-2901},{3664,-2886},{3761,-2967},{3905,-2922},{4022,-3022}});drive(3);
 count=0;append({{1550,-3245},{1464,-2985},{1193,-2752},{1080,-2380},{810,-2212},{720,-1920}});drive(2);
}
}
extern "C" void mainCRTStartup(){
 using namespace Live;
 using namespace Actors;
 using namespace Cars06;
 logFile=openf("haven-roads-cpu.log",true);if(!valid(logFile))ExitProcess(2);
 args="--test";isTest=true;streetMode=merseyMode=true;streetInstalled=true;streetCars=merseySlots;
 nRoad=0;nCars=nAgents=nFleet=merseySlots;W=1920;Ht=1080;
 states=make<State>(nCars);seeds=make<Seed>(nCars);dents=make<Damage>(nCars);neighbours=make<int>(nCars);
 nbox=HighStreet::countHaven();boxes=make<Box>(nbox);HighStreet::addHaven(0);
 gridStart=make<int>(GRID+1);removed=make<B>(nbox);
 for(int pass=0;pass<2;pass++){
  int* temp=make<int>(GRID+1);
  for(int i=0;i<nbox;i++){
   auto& b=boxes[i];if(b.flags&16384)continue;
   int x1=cell(b.p.x+.5f*b.s.x),z1=cellZ(b.p.z+.5f*b.s.z);
   for(int z=cellZ(b.p.z-.5f*b.s.z);z<=z1;z++)for(int x=cell(b.p.x-.5f*b.s.x);x<=x1;x++){
    int key=z*AX+x;if(!pass)gridStart[key]++;else gridRows[gridStart[key]+temp[key]++]=i;
   }
  }
  if(!pass)gridRows=make<int>(prefix(gridStart,GRID));
  dealloc(temp);
 }
 Road::merseySetup();
 for(int i=0;i<merseySlots;i++){
  int type=i+18;
  Coach::Street::Cells::prepare(type);
  if(i<merseyModels){Coach::Street::Cells::bake(type);Coach::cars[type].vao=1;}
  auto& spec=Road::spec(i+9);seeds[i]={0,spec.mesh,spec.rgb,U(i),0};
  HavenTraffic::place(i,states[i]);neighbours[nNear++]=i;
 }
 user={merseyOrigin+V{-366,1.76f,-6.7f},1.5707963f,0,0,0,1,true};
 // Bake mesh counts without a graphics context. The sentinel VAOs serve
 // only as readiness flags for the existing motor checks.
 logline("TRAFFIC actors=%d moving=%d circuits=%d",merseySlots,merseySlots-merseyModels,HavenTraffic::circuits);
 bool pass=merseyVehicleChecks();
 for(int l=0;l<HavenTraffic::circuits;l++){
  auto& loop=HavenTraffic::routes[l];
  int spans=0,issues=0,off=0;
  float h=0,w=0,dist=0,fastest=0,slowest=1.e4f,turnRate=0;
  int bare=0;
  auto prior=HavenTraffic::sample(loop,0);
  for(int a=0;a<HavenTraffic::roster.size[l];a++){
   auto& body=Coach::Street::plan(merseyFirst+HavenTraffic::roster.slots[l][a]);
   h=mx(h,body.roof);w=mx(w,body.w);
  }
  bool before=false;
  for(float d=0;d<loop.length();d+=.5f){
   auto q=HavenTraffic::sample(loop,d);auto p=q.p;
   if(d>0){
    dist+=len(p-prior.p);
    fastest=mx(fastest,len(p-prior.p)*2);
    slowest=mn(slowest,len(p-prior.p)*2);
    turnRate=mx(turnRate,len(q.f-prior.f)*2);
    prior=q;
   }
   bool hit=HavenTraffic::blocked(p,q.f,h,w*.82f);
   float y=floorY(p+V{0,.27f,0},.68f);
   if(y<-.011f)off++;
   if(y<-.032f){
    if(bare++<2)logline("BARE lane=%d d=%.2f pos %.2f %.2f floor=%.2f",l,d,p.x,p.z-merseyOrigin.z,y);
   }
   if(hit)issues++;
   if(hit&&!before&&++spans<=7){
    logline("BLOCKED lane %d dist=%.1f xz=%.2f %.2f heading=%.2f %.2f y=%.2f",l,d,p.x,p.z-merseyOrigin.z,q.f.x,q.f.z,y);
    V ahead=p+q.f*1.15f;
    V half={ab(q.f.x)*1.12f+ab(q.f.z)*w*.82f,h*.5f-.154f,ab(q.f.z)*1.12f+ab(q.f.x)*w*.82f};
    V c=ahead+V{0,.27f+half.y,0};int n=0;
    query(c,half,[&](int i){
     if(n++>=2)return;
     auto& b=boxes[i];
     logline("BLOCK owner=%u row=%d centre=%.2f %.2f %.2f size=%.2f %.2f %.2f flags=%u",b.group/100,i,b.p.x,b.p.y,b.p.z-merseyOrigin.z,b.s.x,b.s.y,b.s.z,b.flags);
    });
   }
   if(!hit&&before&&spans<=7)logline("clear lane %d dist=%.1f xz=%.2f %.2f",l,d,p.x,p.z-merseyOrigin.z);
   before=hit;
  }
  if(issues||off)pass=false;
  logline("ROAD lane %d length=%.1f true=%.1f map=%.3f..%.3f curvature=%.3f obstructions=%d samples=%d off=%d bare=%d",l,loop.length(),dist,slowest,fastest,turnRate,spans,issues,off,bare);
 }

 // Sample pairwise oriented hull separation every fourth tick. Check
 // motion at 60 Hz to catch short stops that a snapshot would miss.
 int closeTurns=0;bool previously[merseySlots]={};int stops=0,halt[merseySlots]={};
 L raw;QueryPerformanceFrequency(&raw);freq=1./raw;double start=now(),stepSeconds=0;
 for(int i=0;i<48000;i++){
  double stepStart=now();HavenTraffic::step(1.f/60);stepSeconds+=now()-stepStart;clockTime+=1.f/60;simTick++;
  for(int j=merseyModels;j<merseySlots;j++)if(states[j].speed<=.2f) {
   if(!halt[j]&&stops<14)logline("HALT j=%d t=%.1f pos=%.1f %.1f",j,i/60.f,states[j].p.x,states[j].p.z-merseyOrigin.z);
   ++halt[j];++stops;
  }
  if(!(i%4))for(int j=merseyModels;j<merseySlots;j++){
   auto& a=states[j];bool hit=false;
   auto& car=Coach::Street::plan(seeds[j].kind);
   for(int n=j+1;n<merseySlots;n++){
    auto& b=states[n];V rel=b.p-a.p;
    if(sq(rel)>154)continue;
    auto& other=Coach::Street::plan(seeds[n].kind);
    V V1={-a.dir.z,0,a.dir.x},V2={-b.dir.z,0,b.dir.x};
    auto separated=[&](V axis){
     return ab(dot(axis,rel))>ab(dot(a.dir,axis))*car.l+ab(dot(V1,axis))*car.w+ab(dot(b.dir,axis))*other.l+ab(dot(V2,axis))*other.w;
    };
    if(separated(a.dir)||separated(V1)||separated(b.dir)||separated(V2))continue;
    hit=true;
    if(!previously[j]&&++closeTurns<=12)logline("Overlap %d / %d time %.2f p=(%.2f;%.2f) q=(%.2f;%.2f)",j,n,i/60.f,a.p.x,a.p.z-merseyOrigin.z,b.p.x,b.p.z-merseyOrigin.z);
   }
   previously[j]=hit;
  }
  if((i%6000)==0){
   int moving=0;for(int j=merseyModels;j<merseySlots;j++)if(states[j].speed>1)++moving;
   logline("sim t=%d moving=%d",i/60,moving);
  }
 }
 for(int j=merseyModels;j<merseySlots;j++)if(states[j].speed<1)logline("Stopped %d pos %.2f %.2f dir %.2f %.2f hold=%.2f",j,states[j].p.x,states[j].p.z-merseyOrigin.z,states[j].dir.x,states[j].dir.z,states[j].hold-clockTime);
 logline("TRAFFIC ticks=48000 stopped_ticks=%d overlaps=%d elapsed=%.2f step_us=%.2f",stops,closeTurns,now()-start,stepSeconds*1e6/48000);
 if(stops||closeTurns)pass=false;
 Uplands::test();
 pass=pass&&Uplands::pass;
 logline("HAVEN ROADS CPU %s",pass?"PASS":"FAIL");
 closef(logFile);ExitProcess(pass?0:1);
}