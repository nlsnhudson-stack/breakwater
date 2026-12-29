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
   logline("COST %s %d motion %.2f physics %.2f people %.2f dolls %.2f moving %d parts %d",name,s,
    (stepSpent[0]-movement)/ticks,(stepSpent[1]-physics)/ticks,(stepSpent[5]-people)/ticks,
    (Dolls::spent-dolls)/ticks,Phys::moving,Phys::pieces);
  }
  logline("FPS %s %02d fps %.0f worst %.0f ms ticks %d each %.1f slowest %.0f picture %.1f people %d",name,s,frames/sum,1000*worst,ticks,tk/mx(1,ticks),slow,1000*pic/frames,Crowd::count);
 }
 pace.report(name);
}
static void fly(int model,V at,V to,float pace){using namespace Flight;launch06(0,model,false);auto& a=plane;V f=norm(to-at);a.p=at;a.yaw=atan2f(f.x,-f.z);a.pitch=atan2f(f.y,__builtin_sqrtf(f.x*f.x+f.z*f.z));a.bank=0;a.v=f*(speed(model)*pace);a.gear=a.gearDown=0;a.throttle=.8f;}
static void run(){
 using namespace Flight;BellQA::mapStart();auto& p=Quality::picks;Quality::choose(option("--level=",3));p.lines=option("--lines=",1440);p.sync=0;Quality::applySync();
 const V o=streetOrigin,tower=o+V{263,92,60};user.mode=0;clearWorld();visitStreet();consume();
 if(opt("--street")){ // into the shops, then watched from the pavement
  fly(2,o+V{-232,120,560},o+V{-232,6,59},.8f);drive("crash",9);if(Flight::aboard(0))Flight::leave();user.mode=0;V eye=o+V{-250,1.7f,92};const float g=floorY(eye+V{0,30,0},60);if(g>-900)eye.y=g+1.7f;user.eye=eye;const V f=norm(o+V{-232,2,59}-eye);user.yaw=atan2f(-f.z,f.x);user.pitch=0;drive("street",option("--long=",70));logline("FPS DONE");return;}
 fly(2,tower+V{0,60,900},tower+V{0,60,0},.6f);drive("before",4);
 fly(2,tower+V{0,0,330},tower,1);drive("crash",option("--long=",30));
 fly(2,o+V{-1800,340,-1500},o+V{-3000,340,-2400},.6f);drive("away",8);logline("FPS DONE");
}
}
