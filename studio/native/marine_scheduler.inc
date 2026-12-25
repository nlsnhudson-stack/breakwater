// Runtime-only. Serial setup owns the shared geometry caches. Each job
// then operates exclusively on one ship and its already allocated skin.
namespace MarineJobs {
static bool resting[capacity],whole[capacity];
static int pending[capacity],count;
static void integrate(int first,int last){
 for(int n=first;n<last;n++){
  int j=pending[n],v=vessel(j);auto& b=fleet.boats[j];auto& state=sleepState[j];
  auto& d=b.damage;auto& w=b.cabins;
  float sea=Helm::waterline()-b.m.p.y;
  float start=Hull::flood(d,type(j));
  auto before=d;auto rooms=w;
  int ticks=state.ticks;
  while(state.ticks>0){
   int frames=state.ticks>1?2:1;state.ticks-=frames;
   float h=frames/60.f;
   auto load=Hull::Cabin::advance(w,d,v,sea,h);
   Hull::stairFlow(d,v,w,sea,h,load);
   Hull::step(d,v,h,load,resting[j],&w,sea,state.bed);
   if(!resting[j]&&Hull::sunk(d)){state.ticks=0;break;}
  }
  entering[j]=clamp((Hull::flood(d,type(j))-start)*720.f/ticks,0,1);
  bool still=before.count==d.count&&!memcmp(&rooms,&w,sizeof w)&&
     !memcmp(d.water,before.water,sizeof d.water)&&!memcmp(d.crack,before.crack,sizeof d.crack)&&
     (resting[j]||(!memcmp(d.end,before.end,sizeof d.end)&&ab(d.down)+ab(d.rollRate)+ab(d.trimRate)<.00005f));
  state.quiet=still?state.quiet+ticks:0;
  state.sleeping=state.quiet>=120;
 }
}
static void schedule(){
 count=0;
 for(int j=0;j<total();j++){
  auto& b=fleet.boats[j];if(!b.freeHull)continue;
  auto& d=b.damage;auto& s=sleepState[j];
  resting[j]=Hull::sunk(d);whole[j]=!Hull::parted(d);
  int v=vessel(j);
  if(!d.count){
   if(OnDeck::ocean(v))Hull::Cabin::advance(b.cabins,d,v,0,1.f/60);
   continue;
  }
  if(resting[j]&&(!wreck(j)||!OnDeck::ocean(v)))continue;
  if(s.cuts!=d.count){
   s={};s.cuts=d.count;
  }
  // Re-sample terrain as a sinking vessel drifts off the shelf.
  if(!resting[j]){
   float level=Helm::waterline();
   float floor=floorY({b.m.p.x,level-4,b.m.p.z},82);
   s.bed=mx(Hull::seaBed(),floor)-b.m.p.y;
  }
  bool occupied=pilot()==j||ShipGuest::slot()==j;
  if(s.sleeping){
   bool wake=occupied;
   if(OnDeck::ocean(v))for(B latch:b.cabins.latch)if(latch&&(latch&127)!=127)wake=true;
   if(!wake)continue;
   s.sleeping=false;s.quiet=0;
  }
  V away=user.eye-b.m.p;
  bool far=dot(away,away)>400*400&&!occupied&&(!split||dot(guest.eye-b.m.p,guest.eye-b.m.p)>400*400);
  ++s.ticks;
  if(far&&s.ticks<4&&(simTick+j)%4)continue;
  if(OnDeck::ocean(v))Hull::Cabin::plan(v);
  if(Kit::own(v))Hull::ShipWater::workFor(b.cabins,true);
  if(Hull::large(type(j)))Hull::MarineGeometry::profile(v);
  Hull::skin(d,v);
  pending[count++]=j;
 }
 if(count>1)parallel(count,1,integrate);
 else if(count)integrate(0,1);
}
}
