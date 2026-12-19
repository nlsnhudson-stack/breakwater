int total=0,miss=0,falseHits=0,real=0,charged=0;
int issueSlots=0,roofMiss=0,tyreMiss=0,sideMiss=0,otherMiss=0;
int overTypes=0;
int historicalBad=0,historicalChecks=0;
struct Result {float left,damage;bool pushed;};
static Result sweep(int choice,V p,V h,float speed,float dir,bool historical=false,int mode=3){
 using namespace Phys;
 parts.n=bodies.n=0;
 Rigid b={};b.p=b.center=b.prev=p;b.ext=b.half=h;b.r=flat;b.anchor=-1;
 b.first=parts.add({p,h,0,-1,0});b.material=3;b.asleep=true;b.mass=8*volume(h)*cutDensity(3);
 bodies.add(b);
 Road::ploughStats={};Audio::mat=-1;
 Command cmd={1,-8,{0,.012f,0},{dir*speed/60,1.57079633f,0},speed,float(choice),mode};
 bool pushed=false;float damage=0;V point;
 replay=historical;
 float ratio=Road::streetPlough(cmd,&pushed,damage,point);
 replay=false;
 return {ratio,damage,pushed};
}
static float clearance(int choice,V p,V h){
 auto mesh=Road::spec(choice).mesh;
 int type=Coach::streetType(mesh);
 auto& shell=Coach::Street::live(type);
 float gap=1.e6f;
 for(U m=shell.available&~CarCuts::past[type].off;m;m&=m-1){
  auto& zone=shell.zone[__builtin_ctz(m)];
  for(int i=0;i<zone.n;i++){
   auto& c=zone[i];
   V center=c.p+V{0,.012f,0};
   V d=Phys::mag(center-p)-c.h-h;
   gap=mn(gap,mx(d.x,mx(d.y,d.z)));
  }
 }
 return gap;
}
void trial(int choice){
 auto mesh=Road::spec(choice).mesh;
 auto& car=Coach::Street::plan(mesh);
 float maxLoss=0,maxGap=0;V badP={},badH={};int phantom=0,cases=0,blocked=0,moves=0;
 for(int dir=-1;dir<=1;dir+=2)for(int i=0;i<11;i++)for(int j=0;j<10;j++)for(int height=0;height<2;height++){
  V h={1.2f,height?.135f:.37f,.53f};
  V p={dir*(car.l+h.x-.102f),h.y+i*car.roof*.08f,j==0?0:car.w*j*.128f+h.z};
  float gap=clearance(choice,p,h);
  if(gap>0&&gap<.025f)continue;
  auto q=sweep(choice,p,h,6,float(dir));
  if(gap>.025f){
   ++total;++cases;
   if(q.pushed){
    ++charged;
    if(q.left<.99999f){
     ++phantom;++falseHits;
     if(1-q.left>maxLoss){maxLoss=1-q.left;maxGap=gap;badP=p;badH=h;}
    }
   }
  }else if(gap<-.012f){
   ++real;++blocked;

   if(!q.pushed){
    ++miss;
    float cabin=(1.f-Road::smooth(car.peak,car.screen,p.x))*Road::smooth(car.tail,car.back,p.x);
    float approxRoof=Cars06::bus(mesh)?car.roof:car.belt+.014f+(car.roof-car.belt-.014f)*cabin;
    float bottom=p.y-h.y-.012f;
    if(p.z-h.z>=car.w+.02f)++sideMiss;else if(bottom>approxRoof+.19f)++roofMiss;
    else if(p.y+h.y<.265f&&ab(ab(p.z)-car.track)<h.z+.106f)++tyreMiss;
    else if(otherMiss++<10)logline("other kind=%d p=(%.2f,%.2f,%.2f) gap=%.3f zclear=%.3f",mesh,p.x,p.y,p.z,gap,p.z-h.z-car.w);
   }else ++moves;
  }
  if(q.pushed){
   auto hist=sweep(choice,p,h,6,float(dir),true);
   historicalChecks++;if(q.damage!=hist.damage||q.left!=hist.left||q.pushed!=hist.pushed)++historicalBad;
  }
 }
 if(phantom)issueSlots++;
 if(choice<37){
  if(phantom)overTypes++;
  logline("choice=%d kind=%d pushes=%d/%d phantom=%d/%d maxloss=%.2f gap=%.3f p=(%.2f,%.2f,%.2f) h=(%.2f,%.2f,%.2f)",choice,mesh,moves,blocked,phantom,cases,maxLoss,maxGap,badP.x,badP.y,badP.z,badH.x,badH.y,badH.z);
 }
}
extern "C" void mainCRTStartup(){
 logFile=openf("sweep.log",true);
 L t;QueryPerformanceFrequency(&t);freq=1./t;
 Road::merseySetup();
 for(int i=0;i<Road::choiceCount();i++)trial(i);
 logline("SLOTS=%d kinds_with_issue=%d slots_with_issue=%d clear=%d pushed=%d false_drag=%d real=%d real_miss=%d replay=%d replaydiff=%d",Road::choiceCount(),overTypes,issueSlots,total,charged,falseHits,real,miss,historicalChecks,historicalBad);
 logline("roofmiss=%d sidemiss=%d tyremiss=%d othermiss=%d",roofMiss,sideMiss,tyreMiss,otherMiss);
 closef(logFile);ExitProcess(historicalBad?1:0);
}
