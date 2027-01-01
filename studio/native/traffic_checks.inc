// Is there traffic everywhere, does it keep moving, and does nobody notice a
// vehicle becoming a whole one? Town, suburb, country lane and motorway.
static void trafficCheck(){
 using namespace WorldTraffic;namespace A=Actors;
 clearWorld();visitStreet();consume();user.mode=0;check(vast()&&flows>1500,"Traffic for a big map");
 int kinds[merseyModels+maxMade]={};for(int f=0;f<flows;f++)++kinds[flow[f].design];
 logline("TRAFFIC moving=%d parked=%u vans=%d buses=%d lorries=%d taxis=%d",flows,World::head.parked,kinds[Van]+kinds[Delivery],kinds[DoubleDeck]+kinds[SingleDeck]+kinds[CoachBus],kinds[Lorry],kinds[Taxi]);
 // One long stretch of each sort of road, away from the others.
 struct Site {const char* name;float low,high;V p,d;int lane;} sites[]={{"avenue",12,13,{},{},-1},{"street",9.2f,11.5f,{},{},-1},{"main-road",13.5f,14.5f,{},{},-1},{"lane",8.8f,9.2f,{},{},-1},{"motorway",18,99,{},{},-1}};
 for(auto& s:sites){
  float best=0;for(U i=0;i<World::head.lanes;i++){
   auto& l=World::lanes[i];if(l.junction>=0||l.speed<s.low||l.speed>=s.high||l.length<60)continue;const V p=spotAt(int(i),l.length*.5f);const float middle=len(p-(streetOrigin+World::middle));
   const float worth=mn(l.length,400)-(s.low<13?middle*.4f:0);if(s.lane<0||worth>best){best=worth;s.lane=int(i);s.p=p;s.d=sample(int(i),l.length*.5f).f;}
  }
  if(s.lane<0)logline("TRAFFIC no road for %s",s.name);
 }
 static float went[mostFlow];static V was[mostFlow];static int still_[mostFlow];static bool real[mostFlow];
 for(auto& s:sites){
  if(s.lane<0)continue;
  clearWorld();visitStreet();consume();user.mode=0;const V side={-s.d.z,0,s.d.x};user.eye=s.p-side*4.5f+V{0,3.2f,0};user.yaw=atan2f(s.d.x,-s.d.z);
  for(int k=0;k<120;k++){tick();eventCount=0;}
  char name[48];sprintf(name,"traffic-%s",s.name);BellQA::frame(look(user.eye,user.eye+s.d*20-V{0,2,0}),name);
  for(int f=0;f<flows;f++){went[f]=0;was[f]=flow[f].p;still_[f]=0;real[f]=flow[f].slot>=0;}
  int swaps=0,seen=0,passed=0,clash=0,longest=0,stuck=0,ghostNear=0;float jump=0,deep=0;double cost=0,worst=0;
  constexpr int ticks=60*75;
  for(int t=0;t<ticks;t++){
   const double a=now();tick();const double ms=1000*(now()-a);cost+=ms;worst=mx(float(worst),float(ms));eventCount=0;
   for(int f=0;f<flows;f++){
    auto& g=flow[f];const float d=len(g.p-was[f]);if(g.lane<0)continue;
    if((g.slot>=0)!=real[f]){real[f]=!real[f];++swaps;if(d<200)jump=mx(jump,d);}
    if(d<20)went[f]+=d;was[f]=g.p;const float q=A::sq(g.p-user.eye);if(q<60*60&&g.slot<0)++ghostNear;
    still_[f]=g.speed<.3f?still_[f]+1:0;longest=mx(longest,still_[f]);
   }
   if(t%10==0){int n=0;
    for(int i=0;i<merseySlots;i++){auto& x=A::states[A::nRoad+i];if(x.hidden||!x.committed||Rail::mine(role[i])||A::sq(x.p-user.eye)>90*90)continue;++n;
     for(int j=0;j<merseySlots;j++){auto& y=A::states[A::nRoad+j];if(j==i||y.hidden||Rail::mine(role[j])||(j<i&&y.committed)||A::sq(x.p-y.p)>400||ab(x.p.y-y.p.y)>3)continue;const float o=mapOverlap(x,A::seeds[A::nRoad+i].kind,y,A::seeds[A::nRoad+j].kind);if(o>.12f){if(clash++<3)logline("TRAFFIC clash %.2f slots %d %d kinds %d %d at %.0f %.0f from us %.0f",o,i,j,int(slotModel[i]),int(slotModel[j]),x.p.x-streetOrigin.x,x.p.z-streetOrigin.z,len(x.p-user.eye));}deep=mx(deep,o);}}
    seen=mx(seen,n);passed+=n;}
  }
  float sum=0;int moving=0;for(int f=0;f<flows;f++){sum+=went[f];stuck+=still_[f]>45*60;moving+=flow[f].speed>.5f;}
  int whole_=0,kerb_=0;for(int i=0;i<merseySlots;i++){whole_+=role[i]<=Moving&&role[i]>Rail::Role;kerb_+=role[i]>=0;}
  logline("TRAFFIC %s speed=%.0f near=%d most=%d real=%d+%d mean_run=%.0fm going=%d%% stuck=%d longest=%.0fs swaps=%d jump=%.2f shapes_near=%d clashes=%d deepest=%.2f tick=%.2f/%.1fms",s.name,World::lanes[s.lane].speed,passed/(ticks/10),seen,whole_,kerb_,sum/flows,100*moving/flows,stuck,longest/60.f,swaps,jump,ghostNear,clash,deep,cost/ticks,worst);
  sprintf(name,"traffic-%s-later",s.name);BellQA::frame(look(user.eye,user.eye+s.d*20-V{0,2,0}),name);
  check(stuck*20<flows,"Traffic grinds to a halt");check(jump<1.5f,"A vehicle jumps as it becomes a whole one");check(ghostNear*20<ticks,"Only whole vehicles close by");
 }
 // A blast a long way off still finds the vehicle that is only drawn there.
 clearWorld();visitStreet();consume();user.mode=0;for(int k=0;k<60;k++){tick();eventCount=0;}
 for(int kind=0;kind<2;kind++){
  int pick=-1;float best=1e9f;const int n=kind?int(World::head.parked):flows;
  for(int i=0;i<n;i++){if(kind?filled[i]!=0:(flow[i].slot>=0||flow[i].lane<0))continue;const V p=kind?WorldTraffic::spot[i].p:flow[i].p;const float d=ab(len(p-user.eye)-600);if(d<best){best=d;pick=i;}}
  check(pick>=0,"A distant vehicle to hit");const V p=kind?WorldTraffic::spot[pick].p:flow[pick].p;Arsenal::explode(p+V{0,.7f,0},{0,1,0},3.2f,0);for(int k=0;k<30;k++){tick();eventCount=0;}
  int hurt=0;for(int s=0;s<merseySlots;s++){auto& a=A::states[A::nRoad+s];auto& d=A::dents[A::nRoad+s];if(!a.hidden&&A::sq(a.p-p)<400&&(d.count||d.disabled||d.missing))++hurt;}
  logline("TRAFFIC blast %s at %.0f m hurt=%d",kind?"parked":"moving",len(p-user.eye),hurt);check(hurt>0,"A distant blast harms a vehicle");
 }
 // Down the avenue and back at 45 m/s: everything close must be whole.
 clearWorld();visitStreet();consume();user.mode=0;int shapes=0,look_=0;double worst=0,cost=0;int ticks=0;
 for(auto& s:sites)if(s.lane>=0&&s.low<16){
  user.eye=s.p+V{0,2,0};for(int k=0;k<60;k++){tick();eventCount=0;}
  for(int k=0;k<360;k++){user.eye=s.p+s.d*((k<180?k:360-k)*.75f)+V{0,2,0};const double a=now();tick();const double ms=1000*(now()-a);cost+=ms;++ticks;worst=mx(float(worst),float(ms));eventCount=0;
   for(int f=0;f<flows;f++)if(flow[f].lane>=0){const float q=A::sq(flow[f].p-user.eye);if(q<30*30){++look_;shapes+=flow[f].slot<0;}}
   for(U i=0;i<World::head.parked;i++)if(A::sq(WorldTraffic::spot[i].p-user.eye)<30*30&&filled[i]!=3){++look_;shapes+=!filled[i];}
  }
 }
 logline("TRAFFIC at speed: within 30 m seen=%d only drawn=%d tick=%.2f/%.1fms",look_,shapes,cost/mx(1,ticks),worst);check(shapes*100<=look_,"Whole vehicles when you arrive fast");
 logline("MAP TRAFFIC2 PASS");
}
// Do the roundabouts keep moving? Every one on the map for four minutes, first as
// points on lanes and then with whole vehicles round the busiest.
static void roundaboutCheck(){
 using namespace WorldTraffic;namespace A=Actors;
 clearWorld();visitStreet();consume();user.mode=0;check(vast()&&flows>1500,"Traffic for a big map");
 static struct Ring {V p;int arms,lanes;} ring[128];int rings=0;const int lanes=int(World::head.lanes);
 static int ringOf[65536],armOf[65536];check(lanes<65536,"Room for the lanes");
 for(int i=0;i<lanes;i++)ringOf[i]=armOf[i]=-1;
 for(int i=0;i<lanes;i++)if(onRing(i)&&ringOf[i]<0){
  V c{};int n=0;for(int at=i;at>=0&&n<16&&ringOf[at]<0;++n){ringOf[at]=rings;c+=spotAt(at,World::lanes[at].length*.5f);int on=-1;for(int v:World::lanes[at].next)if(v>=0)for(int w:World::lanes[v].next)if(w>=0&&onRing(w))on=w;at=on;}
  check(rings<128&&n>0,"Roundabouts fit");ring[rings++]={c*(1.f/n),0,n};
 }
 for(int i=0;i<lanes;i++)if(World::lanes[i].junction<0&&!onRing(i))for(int v:World::lanes[i].next)if(v>=0)for(int w:World::lanes[v].next)if(w>=0&&ringOf[w]>=0&&armOf[i]<0){armOf[i]=ringOf[w];++ring[ringOf[w]].arms;}
 logline("ROUNDS %d on the map",rings);check(rings>0,"A roundabout on the map");
 static int was[mostFlow],still_[mostFlow];int bad=0;
 for(int pass=0;pass<2;pass++){
  int busiest=0;float near=1e9f;const V marked{2500,0,2915}; // where the player saw one jammed
  for(int r=0;r<rings;r++){const V d=ring[r].p-marked;const float q=d.x*d.x+d.z*d.z;if(q<near){near=q;busiest=r;}}
  clearWorld();visitStreet();consume();user.mode=0;const V at=ring[busiest].p;
  user.eye=pass?at+V{-26,24,26}:at+V{0,900,0};
  for(int f=0;f<flows;f++){was[f]=flow[f].lane;still_[f]=0;}
  static int through[128],waits[128],most[128];memset(through,0,sizeof through);memset(waits,0,sizeof waits);memset(most,0,sizeof most);
  constexpr int ticks=60*240,settled=60*90;int longest=0,samples=0,jammed=0;
  for(int t=0;t<ticks;t++){
   tick();eventCount=0;
   for(int f=0;f<flows;f++){auto& g=flow[f];if(g.lane<0){was[f]=-1;still_[f]=0;continue;}
    if(g.lane!=was[f]){if(t>settled&&was[f]>=0&&ringOf[g.lane]>=0&&World::lanes[was[f]].junction>=0)++through[ringOf[g.lane]];was[f]=g.lane;}
    still_[f]=g.speed<.3f?still_[f]+1:0;
    if(armOf[g.lane]>=0||ringOf[g.lane]>=0){if(t>settled){longest=mx(longest,still_[f]);}}}
   if(t>settled&&t%60==0){++samples;int q[128]={};for(int f=0;f<flows;f++)if(flow[f].lane>=0&&still_[f]>60&&armOf[flow[f].lane]>=0)++q[armOf[flow[f].lane]];for(int r=0;r<rings;r++){waits[r]+=q[r];most[r]=mx(most[r],q[r]);}}
   if(t==ticks-1)for(int f=0;f<flows;f++)jammed+=flow[f].lane>=0&&(armOf[flow[f].lane]>=0||ringOf[flow[f].lane]>=0)&&still_[f]>60*45;
   if(pass&&(t==settled||t==ticks-1)){char name[32];sprintf(name,"rounds-%d",t>settled);BellQA::frame(look(user.eye,at),name);}
  }
  int all=0,queue=0;for(int r=0;r<rings;r++){all+=through[r];queue+=waits[r];if(pass?r==busiest:true)logline("ROUNDS %s %d at %.0f %.0f arms=%d through=%d a minute standing=%.1f most=%d",pass?"whole":"points",r,ring[r].p.x,ring[r].p.z,ring[r].arms,through[r]*60/((ticks-settled)/60),float(waits[r])/mx(1,samples),most[r]);}
  logline("ROUNDS %s all through=%d a minute standing=%.1f longest=%.0fs over 45 s=%d",pass?"whole":"points",all*60/((ticks-settled)/60),float(queue)/mx(1,samples),longest/60.f,jammed);
  // Who stands in the way at one that has stopped.
  for(int r=0,told=0;r<rings&&told<3;r++)if((through[r]*60/((ticks-settled)/60)<20&&waits[r]>5*samples)&&(!pass||r==busiest)){++told;
   for(int i=0;i<lanes;i++){const auto& l=World::lanes[i];bool mine=ringOf[i]==r||armOf[i]==r;if(!mine&&l.junction>=0)for(int j=0;j<lanes&&!mine;j++)if((ringOf[j]==r||armOf[j]==r))for(int v:World::lanes[j].next)mine|=v==i;if(!mine)continue;
    int n=0;for(int f=0;f<flows;f++)n+=flow[f].lane==i;int first=-1;for(int f=0;f<flows;f++)if(flow[f].lane==i&&(first<0||flow[f].t>flow[first].t))first=f;
    if(first<0){logline("ROUND %d lane %d %s j=%d len=%.1f empty",r,i,ringOf[i]==r?"ring":armOf[i]==r?"arm":"way",l.junction,l.length);continue;}auto& g=flow[first];
    const int s=g.slot;logline("ROUND %d lane %d %s j=%d idx=%d conf=%x len=%.1f cars=%d first t=%.1f v=%.1f slot=%d given=%d wait=%.0f next=%d why=%d/%d gap=%.1f load=%d/%.0f",r,i,ringOf[i]==r?"ring":armOf[i]==r?"arm":"way",l.junction,int(l.index),l.conflicts,l.length,n,g.t,g.speed,s,s>=0?Actors::states[Actors::nRoad+s].bay>>2:int(g.given),s>=0?Actors::states[Actors::nRoad+s].cruise:g.wait,follow(i,s>=0?Actors::states[Actors::nRoad+s].bay&3u:g.way),s>=0?why[s].cause:-1,s>=0?why[s].other:-1,s>=0?why[s].gap:0.f,circle(i)>=0?circles[circle(i)].load:-1,circle(i)>=0?circles[circle(i)].length:0.f);}
  }
  bad+=jammed>rings||(pass&&through[busiest]*60/((ticks-settled)/60)<20);
 }
 logline("ROUNDS %s",bad?"FAIL":"PASS");if(bad)fail("roundabouts jam");
}
