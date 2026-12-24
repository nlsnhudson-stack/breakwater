#include "win.h"
#include "city.inc"
#define PHYS_TIMINGS
#include "physics.inc"
using namespace Phys;
static double times[7200];
static int cmp(const void* p,const void* q){
 double a=*(const double*)p,b=*(const double*)q;return a>b?1:a<b?-1:0;
}
// Untimed independent check for detached rubble islands after the simulation.
static int* islands;
static int island(int x){
 int q=x;while(q!=islands[q])q=islands[q];
 while(x!=q){int j=islands[x];islands[x]=q;x=j;}
 return q;
}
static int air(){
 constexpr V pad{.035f,.035f,.035f};
 islands=make<int>(bodies.n+1);
 for(int i=0;i<=bodies.n;i++)islands[i]=i;
 indexBodies();
 for(int i=0;i<bodies.n;i++){
  auto& b=bodies[i];
  if(b.pinned)islands[island(i)]=bodies.n;
  localQuery(b.p,b.ext+pad,[&](int row){
   const auto& s=boxes[row];V n;float dep;
   for(int k=b.first;k>=0;k=parts[k].next){
    auto& m=parts[k];V d=world(b,m)-s.p;
    if(intersect(d,b.r,m.h,flat,s.s*.5f+pad,n,dep)){islands[island(i)]=bodies.n;break;}
   }
  });
  visit({cell(b.p-b.ext-pad),cell(b.p+b.ext+pad)},[&](Cell c){
   for(int e=heads[address(c)];e;e=entries[e-1].next){
    auto& link=entries[e-1];int j=link.body;
    if(j>=i||link.c.x!=c.x||link.c.y!=c.y||link.c.z!=c.z)continue;
    auto& t=bodies[j];if(!together(t.p-b.p,b.ext+t.ext+pad)||island(i)==island(j))continue;
    bool done=false;
    for(int k=b.first;k>=0&&!done;k=parts[k].next){
     auto& m=parts[k];V p=world(b,m),h=b.r.extent(m.h);
     if(!together(p-t.p,h+t.ext+pad))continue;
     for(int q=t.first;q>=0;q=parts[q].next){
      auto& u=parts[q];V d=p-world(t,u),n;float depth;
      if(together(d,h+t.r.extent(u.h)+pad)&&intersect(d,b.r,m.h,t.r,u.h+pad,n,depth)){
       int a=island(i),f=island(j);if(a==bodies.n)islands[f]=a;else islands[a]=f;done=true;break;
      }
     }
    }
   }
  });
 }
 int missing=0;for(int i=0;i<bodies.n;i++)if(island(i)!=bodies.n){
  auto& b=bodies[i];if(missing<10)logline("airborne %d %.2f %.2f %.2f anchor=%d drift=%.3f",i,b.p.x,b.p.y,b.p.z,b.anchor,b.anchor<0?0.:len(bodies[b.anchor].p-b.restPoint));
  if(missing<3&&b.anchor<-1){const auto& src=boxes[-b.anchor-2];logline("static %.3f %.3f %.3f size %.3f %.3f %.3f flags %d removed=%d",src.p.x,src.p.y,src.p.z,src.s.x,src.s.y,src.s.z,src.flags,int(removed[-b.anchor-2]));}
  missing++;
 }
 return missing;
}
extern "C" void mainCRTStartup(){
 initApp();Jobs::init();loadCity();Phys::init();
 int ids[]={10749,10750,10751,10754,10755};
 int count=option("--owners=",5),ticks=int(clamp(option("--ticks=",600),1,7200));
 double t=now();int hits=0;
 if(count>0){
  for(int i=0;i<count&&i<5;i++)hits+=ownerHit(ids[i]);
 }else{
  hits=hit({488.f,2.f,1342.5f},2.3f,{0,.1f,-1});
 }
 logline("hit %d %.3f ms; initial towers %d, bodies %d, members %d",hits,(now()-t)*1000,towers,bodies.n,pieces);
 if(!hits||!moving)fail("hit");
 auto& src=bodies[0];auto& p=parts[src.first];V normal;float raydist=3;
 if(!Phys::ray(p.at+V{0,1,0},{0,-1,0},raydist,normal)||!overlap(p.at,{.01f,.02f,.01f})||Phys::floor(p.at+V{0,p.h.y+.01f,0},1)<p.at.y+p.h.y-.01f)fail("collision");
 int peak=0;double total=0;
 for(int i=0;i<ticks;i++){
  eventCount=0;t=now();Phys::tick(1.f/60);double elapsed=(now()-t)*1000;
  times[i]=elapsed;total+=elapsed;if(contacts>peak)peak=contacts;
  if(i<2||i%30==29||i==ticks-1){
   float maxspeed=0,low=1.e8f,high=-low;
   for(int j=0;j<bodies.n;j++){
    auto& b=bodies[j];float speed=len(b.v);
    if(!(speed<1.e4f&&len(b.p)<1.e5f))fail("unstable");
    maxspeed=mx(speed,maxspeed);low=mn(low,b.p.y-b.ext.y);high=mx(high,b.p.y+b.ext.y);
   }
   logline("%d: %.3f ms move %.3f index %.3f solve %.3f total_avg %.3f n %d moving %d sleep %d contacts %d speed %.2f y %.2f...%.2f",i+1,elapsed,advanceMs,indexMs,solveMs,total/(i+1),bodies.n,moving,sleeping,contacts,maxspeed,low,high);
  }
 }
 qsort(times,ticks,sizeof(double),cmp);
 int floorCount=0,cnt=0,unstable=0,weak=0,free=0,near=0,resting=0;
 float low=1e8f,fast=0;
 for(int i=0;i<bodies.n;i++){
  auto& b=bodies[i];auto& a=answers[i];
  for(int k=b.first;k>=0;k=parts[k].next){
   low=mn(low,world(b,parts[k]).y-b.r.extent(parts[k].h).y);
  }
  if(b.asleep)continue;
  if(moving<24)logline("active %d %.2f %.2f %.2f vel %.2f %.2f %.2f rest %d anchor %d force %.3f bias %.4f n %d f %d",i,b.p.x,b.p.y,b.p.z,b.v.x,b.v.y,b.v.z,b.rest,b.anchor,a.force,len(a.offset),a.count,int(a.floor));
  if(a.floor)floorCount++;
  if(a.count>0)cnt++;
  if(len(b.v)>.5f)unstable++;
  if(b.anchor>=0&&!bodies[b.anchor].asleep)weak++;
  if(!a.count)free++;
  if(b.rest>8)resting++;
  if(len(a.offset)<.02f)near++;
  fast=mx(fast,len(a.offset));
 }
 logline("floor=%d contacts=%d speed>.5=%d weak=%d free=%d rest>8=%d near=%d biggest-offset=%.3f actual-min-y=%.4f",floorCount,cnt,unstable,weak,free,resting,near,fast,low);
 logline("ticks=%d workers=%d peak=%d hits=%d moving=%d pieces=%d mean=%.3f p50=%.3f p95=%.3f p99=%.3f max=%.3f hash=%08x",ticks,Jobs::n,Jobs::peak,peak,moving,pieces,total/ticks,times[ticks/2],times[ticks*95/100],times[ticks*99/100],times[ticks-1],digest());
 if(!moving)logline("grounded graph missing=%d",air());
 if(count==0){
  V pos=world(bodies[0],parts[bodies[0].first]);
  if(!hit(pos,.65f,{1,.1f,0})||bodies[0].asleep)fail("re-impact");
  logline("re-impact OK");
 }
 ExitProcess(0);
}
