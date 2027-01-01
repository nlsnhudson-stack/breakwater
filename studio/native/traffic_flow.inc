// The traffic of a whole country. Every road of a big map has its share of
// vehicles and every place to park is taken, thousands in all, but only the
// nearest are whole ones that can be driven, hit and cut up. The rest keep
// going as a point on a lane: they stop for each other, for red lights and for
// whoever has the junction. As one comes near it takes over a real vehicle
// from the far end of town, at the same spot, speed, shape and paint.
namespace WorldTraffic {
struct Flow {int lane,slot,front;float t,speed,wait,stride;U way;B given,design;U paint;V p;};
constexpr int mostFlow=6000;
static Flow* flow;static int flows,*tail;static U *held,*holding;
static struct Spot {V p,f;U paint;B design;}* spot;
static bool paused; // while a recording is played back everyone keeps their own
static bool vast(){return kerbs&&World::reach>=520&&World::head.lanes>200;}
static bool vacant(int s){return vast()&&role[s]==Free;}
// ---- What people drive
static U paintOf(int design,U h){
 const int d=modelBase[design];if(design>=merseyModels||!(d<=Pickup||d==Van||d==Classic||d==Sports||d==FourByFour||d==Supercar||d==Convertible))return 0;
 constexpr U coat[]={0xdfe2e1,0xe6e5de,0xd9dcda,0x1a1d20,0x24272b,0x16181c,0x5b6167,0x777d82,0x494e54,0xa9afb3,0xb8bcbd,0x2b3f63,0x1f4f86,0x3a5a7c,0x8e2024,0xa8322c,0x1f4a3c,0x6d7a66,0xc9bda4,0xc96a27,0x0f7f88,0x6f2740,0xd9b62f,0x3e2f2a};
 return coat[h%(d==Van?7u:24u)]; // vans are white, grey or black
}
static int drives(U h,float speed){
 constexpr B town[]={Hatch,Saloon,SUV,Van,Hatch,Estate,Taxi,SUV,DoubleDeck,Hatch,Delivery,Saloon,FourByFour,Van,Hatch,Minibus,SUV,Estate,Taxi,Saloon,Van,Pickup,Hatch,SingleDeck,SUV,Lorry,Classic,Saloon,Motorbike,Van,Convertible,Hatch,SUV,Sports,Estate,Police,Taxi,Delivery,Hatch,Ambulance};
 constexpr B open[]={Hatch,Van,Saloon,Lorry,SUV,Estate,Hatch,Van,FourByFour,Lorry,Saloon,SUV,Pickup,CoachBus,Hatch,Estate,Delivery,Saloon,Lorry,SUV,Motorhome,Van,Sports,Hatch,Convertible,FourByFour,Motorbike,Saloon,Lorry,Supercar};
 static int made[maxMade],n=-1;if(n<0){n=0;for(int m=merseyModels;m<railModel;m++)if(known[m]&&MapVehicles::traffic[m])made[n++]=m;}
 if(n&&h%11==3)return made[(h>>8)%U(n)];
 return speed>13.5f?open[(h>>4)%sizeof open]:town[(h>>4)%sizeof town];
}
// ---- Where everybody starts
static void enter(int f,int lane){auto& a=flow[f];a.lane=lane;a.front=tail[lane];tail[lane]=f;}
static V spotAt(int lane,float t){
 auto& l=World::lanes[lane];const V* p=World::points+l.first;const float step=l.length/(l.count-1);t=clamp(t,0,l.length);
 const int i=int(mn(t/step,float(l.count-2)));return streetOrigin+p[i]+(p[i+1]-p[i])*(t/step-i);
}
#include "roundabouts.inc"
#include "emergency_traffic.inc"
static bool whole(int s);
#include "roadblocks.inc"
static bool anyShut(){return blockN>0;}
static void populate(){clearBlocks();findRings();
 memset((void*)units,0,sizeof units);cordonN=0;if(shutLane)memset(shutLane,0,World::head.lanes);
 const int lanes=int(World::head.lanes),junctions=int(World::head.junctions);
 if(!flow){
  flow=make<Flow>(mostFlow);tail=make<int>(lanes);held=make<U>(junctions+1);holding=make<U>(junctions+1);
  spot=make<Spot>(World::head.parked);
  for(U i=0;i<World::head.parked;i++){
   auto& b=World::parked[i];auto& s=spot[i];const U h=HighStreet::hash(i*2654435761u+17);
   s.design=b.design<U(merseyModels+maxMade)&&known[b.design]?B(b.design):B(Hatch);s.paint=b.rgb<0x1000000u?b.rgb:paintOf(s.design,h>>5);
   const V side={-b.f.z,0,b.f.x};s.f=b.f;s.p=streetOrigin+b.p+side*(Coach::Street::MerseyCars::tunes[s.design].shape.w-.3f);
  }
 }
 for(int i=0;i<lanes;i++)tail[i]=-1;
 memset(held,0,4*size_t(junctions+1));memset(holding,0,4*size_t(junctions+1));flows=0;float owed=.4f;
 for(int i=0;i<lanes;i++){
  auto& l=World::lanes[i];if(l.junction>=0||l.length<16)continue;
  // Main roads busiest, back lanes and closes quietest.
  const float apart=l.speed>18?36.f:l.speed>15?42.f:l.speed>13.2f?30.f:l.speed>12?40.f:l.speed>10?52.f:l.speed>9.2f?36.f:l.speed>8.7f?75.f:l.speed>7?100.f:200.f;
  // One lane round takes far less than the roads that come to it could bring.
  float thin=1;if(onRing(i))thin=1.6f;else for(int v:l.next)if(v>=0&&circle(v)>=0)thin=l.speed>13.2f?2.2f:1.6f;
  owed+=l.length/(apart*thin);const int n=int(mn(owed,l.length/15));owed-=n;
  for(int k=n-1;k>=0&&flows<mostFlow;k--){
   const U h=HighStreet::hash(U(i)*7919u+U(k)*31u+5u);const int f=flows++;auto& a=flow[f];a={};a.slot=-1;
   a.t=l.length*(k+.25f+.5f*float(h&255)/255.f)/n;a.speed=l.speed*.8f;a.design=B(drives(h,l.speed));a.paint=paintOf(a.design,h>>17);a.stride=float(h>>20);a.way=(h>>3)%3;
   enter(f,i);a.p=spotAt(i,a.t);
  }
 }
}
static void settle(){
 // Which slots there are to go round, and nobody in them yet.
 static int first[merseySlots];static B was[merseySlots];static bool kept;
 if(!kept){kept=true;for(int s=0;s<merseySlots;s++){first[s]=role[s];was[s]=slotModel[s];}}
 for(int s=0;s<merseySlots;s++){if(first[s]!=role[s])role[s]=first[s];if(slotModel[s]!=was[s])Coach::Street::refit(s,was[s],0);idle[s]=0;}
 memset(filled,0,World::head.parked);populate();
}
// ---- Real vehicles and the rest
static void refit(int s,int design,U paint){
 Coach::Street::refit(s,design,paint);CarCuts::forget(18+s);Road::respec(s);
 auto& e=Actors::seeds[Actors::nRoad+s];e.rgb=Coach::Street::MerseyCars::city.cars[s].colour;
}
static void take(int s,int f){
 auto& g=flow[f];auto& a=Actors::states[Actors::nRoad+s];refit(s,g.design,g.paint);Actors::dents[Actors::nRoad+s]={};
 a={};a.sign=1;a.parked=true;a.committed=a.moving=true;a.light=U(g.lane);a.t=g.t;a.speed=g.speed;a.bay=g.way|(g.given?4u:0u);a.stride=g.stride;a.stamp=Actors::clockTime;
 const At at=sample(g.lane,g.t);a.p=at.p;a.dir=at.f;g.slot=s;role[s]=Moving-f;idle[s]=0;
}
static void fill(int s,int i){
 auto& g=spot[i];auto& a=Actors::states[Actors::nRoad+s];refit(s,g.design,g.paint);Actors::dents[Actors::nRoad+s]={};
 a={};a.sign=1;a.parked=true;a.p=g.p;a.dir=g.f;a.stamp=Actors::clockTime;role[s]=i;filled[i]=1;idle[s]=0;
}
static bool whole(int s){auto& d=Actors::dents[Actors::nRoad+s];return !(d.count||d.disabled||d.missing||d.drop>0||d.fire>0||Coach::Street::cutAway(18+s));}
// Back to a point on its lane or a shape at the kerb. A wreck is simply gone.
static void leave(int s){
 auto& a=Actors::states[Actors::nRoad+s];const int r=role[s];
 if(r>=0)filled[r]=whole(s)&&Actors::sq(a.p-spot[r].p)<.04f?0:3;
 else if(r<=Moving){
  auto& g=flow[Moving-r];g.slot=-1;
  if(a.committed&&a.light<World::head.lanes){if(g.lane!=int(a.light))enter(Moving-r,int(a.light));g.t=a.t;g.speed=a.speed;g.way=a.bay&3u;g.given=(a.bay&4)!=0;g.stride=a.stride;g.wait=0;g.p=a.p;}
  else{
   // Somebody else sets out, a long way off, from the start of a clear road.
   g.lane=-1;const U h=HighStreet::hash(U(simTick)*31u+U(s));
   for(U k=0;k<400&&g.lane<0;k++){const int i=int((h+k*37u)%World::head.lanes);auto& l=World::lanes[i];if(l.junction>=0||l.length<40)continue;const int o=tail[i];if(o>=0&&flow[o].lane==i&&flow[o].t<16)continue;const V p=streetOrigin+World::points[l.first];if(Actors::sq(p-user.eye)<700*700)continue;g.t=0;g.speed=0;g.given=0;enter(Moving-r,i);g.p=p;}
  }
 }
 role[s]=Free;a={};a.sign=1;a.hidden=true;a.p=streetOrigin+V{0,-500,0};a.dir={1,0,0};Actors::dents[Actors::nRoad+s]={};
}
// Metres that count: something parked matters less than something moving.
constexpr float still=2.4f,reachOut=430;
static float worth(V p,bool parked){
 float q=Actors::sq(p-user.eye);if(Actors::secondView)q=mn(q,Actors::sq(p-Actors::guest));
 return parked?q*still*still:q;
}
static bool roomFor(V p,int slot,float r){
 for(int s=0;s<merseySlots;s++){auto& a=Actors::states[Actors::nRoad+s];if(s==slot||a.hidden)continue;const float d=r+reach(s)+.8f;if(Actors::sq(a.p-p)<d*d)return false;}
 return true;
}
static int kerb[4096],kerbN;static V kerbFrom{1e9f,0,0};
static void nearKerbs(V eye){
 if(Actors::sq(V{eye.x-kerbFrom.x,0,eye.z-kerbFrom.z})<25*25)return;
 kerbFrom=eye;kerbN=0;constexpr float r=reachOut/still+30;
 for(U i=0;i<World::head.parked&&kerbN<4096;i++){const V d=spot[i].p-eye;if(d.x*d.x+d.z*d.z<r*r)kerb[kerbN++]=int(i);}
}
static bool pooled(int s){return s>=merseyModels+maxMade||(s>=merseyModels&&slotModel[s]!=s);}
// The slot whose vehicle matters least, or -1 if all are nearer than that.
static int farthest(float than,bool wrecks){
 int best=-1;float most=than;
 for(int s=merseyModels;s<merseySlots;s++){
  if(!pooled(s)||Rail::mine(role[s]))continue;auto& a=Actors::states[Actors::nRoad+s];
  if(role[s]==Free){if(Live::motorChoice-Road::choices!=s)return s;continue;}
  if(a.hidden||(Live::motorChoice-Road::choices==s&&user.mode==2))continue;
  const bool good=whole(s)&&(role[s]<0?a.committed:Actors::sq(a.p-spot[role[s]].p)<.04f);
  float q=worth(a.p,role[s]>=0);if(!good){if(!wrecks||q<600*600)continue;}
  if(q>most){most=q;best=s;}
 }
 return best;
}
static bool swap(bool parked,int i,float q,bool must){
 const float d=__builtin_sqrtf(q),beyond=must?0:d*1.12f+14;
 int s=farthest(beyond*beyond,false);if(s<0)s=farthest(beyond*beyond,true);if(s<0)return false;
 if(!parked){
  auto& g=flow[i];const float r=MapVehicles::length(g.design);
  if(!roomFor(g.p,s,r)){if(d>45)return false;g.lane=-1;return false;} // two in one place: this one was never there
 }else if(!roomFor(spot[i].p,s,mn(MapVehicles::length(spot[i].design),1.2f))){filled[i]=2;return false;}
 if(role[s]!=Free)leave(s);
 if(parked)fill(s,i);else take(s,i);
 return true;
}
static void neighbours(){
 if(paused)return;
 static V before{1e9f,0,0};const V eye=user.eye;const bool jumped=Actors::sq(eye-before)>120*120;before=eye;nearKerbs(eye);
 constexpr int batch=6;
 for(int turn=jumped?40:1;turn-->0;){
  struct {float q;int i;} next[batch];int n=0;
  auto offer=[&](float q,int i){
   if(n==batch&&q>=next[n-1].q)return;int k=n<batch?n++:n-1;for(;k&&next[k-1].q>q;k--)next[k]=next[k-1];next[k]={q,i};
  };
  constexpr float limit=reachOut*reachOut;
  for(int f=0;f<flows;f++){auto& g=flow[f];if(g.slot>=0||g.lane<0)continue;const float q=worth(g.p,false);if(q<limit)offer(q,f);}
  for(int k=0;k<kerbN;k++){const int i=kerb[k];if(filled[i])continue;const float q=worth(spot[i].p,true);if(q<limit)offer(q,-1-i);}
  int done=0;for(int k=0;k<n;k++)done+=swap(next[k].i<0,next[k].i<0?-1-next[k].i:next[k].i,next[k].q,false);
  if(!done)break;
 }
}
// Something is about to happen over there: whoever stands there is real.
static void attend(V p,float r){
 if(!vast()||paused||!flow)return;
 const float limit=(r+3)*(r+3);
 for(int f=0;f<flows;f++){auto& g=flow[f];if(g.slot<0&&g.lane>=0&&Actors::sq(g.p-p)<limit)swap(false,f,worth(g.p,false),true);}
 for(U i=0;i<World::head.parked;i++)if(!filled[i]&&Actors::sq(spot[i].p-p)<limit)swap(true,int(i),worth(spot[i].p,true),true);
}
// A shot may hit one of them before it hits anything else.
static void meet(V from,V dir,float far){
 if(!vast()||paused||!flow)return;
 far=mn(far,170);auto near=[&](V p){const V v=p+V{0,.8f,0}-from;const float d=dot(v,dir);return d>-3&&d<far+3&&Actors::sq(v)-d*d<9;};
 for(int f=0;f<flows;f++){auto& g=flow[f];if(g.slot<0&&g.lane>=0&&near(g.p))swap(false,f,worth(g.p,false),true);}
 for(int k=0;k<kerbN;k++){const int i=kerb[k];if(!filled[i]&&near(spot[i].p))swap(true,i,worth(spot[i].p,true),true);}
}
// ---- Everybody keeps moving
static float ahead(int f,int next,float left){
 auto& g=flow[f];int o=g.front;float gap=1e9f;
 if(o>=0&&flow[o].lane==g.lane&&flow[o].t>g.t)gap=flow[o].t-g.t;
 else if(next>=0){o=tail[next];if(o>=0&&o!=f&&flow[o].lane==next)gap=left+flow[o].t;else o=-1;}else o=-1;
 return o<0?1e9f:gap-MapVehicles::length(g.design)-MapVehicles::length(flow[o].design);
}
static void flowing(float dt){
 if(paused)return;
 const int junctions=int(World::head.junctions);
 {U* was=held;held=holding;holding=was;memset(holding,0,4*size_t(junctions+1));}
 for(int f=0;f<flows;f++){
  auto& g=flow[f];Unit* const u=unitOf(f);const bool blue=called(u);
  if(g.slot>=0){
   auto& a=Actors::states[Actors::nRoad+g.slot];if(!a.committed||a.light>=World::head.lanes){g.lane=-1;g.p=a.p;continue;}
   if(g.lane!=int(a.light)){g.t=a.t;if(g.lane<0||a.t>12)joinLane(f,int(a.light));else enter(f,int(a.light));}g.t=a.t;g.speed=a.speed;g.p=a.p;
   auto& l=World::lanes[g.lane];if(l.junction>=0&&l.junction<junctions)holding[l.junction]|=1u<<(l.index&31u);
   continue;
  }
  if(g.lane<0){if((f+simTick)%240==0){const U h=HighStreet::hash(U(simTick)+U(f)*977u);for(U k=0;k<40&&g.lane<0;k++){const int i=int((h+k*37u)%World::head.lanes);auto& l=World::lanes[i];const V p=streetOrigin+World::points[l.first];const int o=tail[i];if(l.junction>=0||l.length<40||(o>=0&&flow[o].lane==i&&flow[o].t<16)||Actors::sq(p-user.eye)<700*700)continue;g.t=0;g.speed=0;g.given=0;g.p=p;enter(f,i);}}continue;}
  const auto& l=World::lanes[g.lane];float left=l.length-g.t;const int next=follow(g.lane,g.way);const float length=MapVehicles::length(g.design);
  float target=blue?mx(14,l.speed*1.5f):l.speed*(.90f+.02f*float(f&7)),gap=blue?1e9f:ahead(f,next,left);if(blue&&g.lane==u->lane)gap=mn(gap,mx(0,u->stop-g.t));
  if(blockN&&!blue)if(const Block* b=barAhead(g.lane,g.t))gap=mn(gap,mx(0,b->t0-g.t-length-1));
  if(next<0)gap=mn(gap,left-1);
  else{
   auto& n=World::lanes[next];target=mn(target,__builtin_sqrtf(n.speed*n.speed*(blue?1.6f:1.f)+6.2f*mx(0,left-1)));
   if(blue)g.given=1;
   if(l.junction<0&&n.junction>=0&&n.junction<junctions&&!g.given&&left<3+g.speed*g.speed*.16f+length){
    bool clear=goes(n,left-length,g.speed);
    const bool round=onRing(g.lane),joins=!round&&circle(next)>=0;
    if(round&&circle(next)<0&&!flowRoom(f,next)){g.way=roundAgain(g.lane,g.way);clear=false;} // exit full: once more round
    if(clear&&joins&&(!circleOpen(next)||!flowRoom(f,next)||comingRound(n)))clear=false;
    if(clear&&(g.wait<14||round||joins)&&((held[n.junction]|holding[n.junction])&n.conflicts))clear=false;
    if(clear){g.given=1;if(joins)joined(next);}else{gap=mn(gap,left-length-.4f);if(g.speed<.3f)g.wait+=halted(n)?0:dt;}
   }
   if(g.given&&n.junction>=0&&n.junction<junctions)holding[n.junction]|=1u<<(n.index&31u);
  }
  if(l.junction>=0&&l.junction<junctions)holding[l.junction]|=1u<<(l.index&31u);
  if(gap<36)target=mn(target,__builtin_sqrtf(mx(0,9.1f*(gap-1.27f))));
  g.speed=mn(Road::approach(g.speed,target,dt*(g.speed>target?5.6f:2.6f)),mx(0,(gap-.33f)/dt));
  g.t+=g.speed*dt;g.stride+=g.speed*dt;
  if(g.t>=l.length){
   if(next<0){g.t=l.length;g.speed=0;g.wait+=dt;if(g.wait>4&&Actors::sq(g.p-user.eye)>300*300)g.lane=-1;}
   else{g.t-=l.length;enter(f,next);g.given=0;g.wait=0;g.way=turning(f,next,choice(f&1023,next,g.stride));}
  }
  if(g.lane>=0)g.p=spotAt(g.lane,g.t);
 }
}
// ---- Drawing the rest of them
static void shape(V p,V f,int design,U paint,float turn,float stride,bool stands,bool brake,float d2){
 using namespace Coach;Instance v{};auto& s=Street::MerseyCars::tunes[design].shape;
 v.p=p;const float flat_=__builtin_sqrtf(mx(.01f,f.x*f.x+f.z*f.z));v.fx=f.x/flat_;v.fz=f.z/flat_;v.rgb=float(paint?paint:s.colour);v.turn=turn;v.tilt=f.y;v.brake=float(brake);v.parked=float(stands);
 v.pad[1]=s.l/2.35f;for(float& w:v.paths)w=stride;
 if(d2<Street::farFrom*Street::farFrom)cars[18+design].batch[0].add(v);
 else Street::distant[d2>Street::farther*Street::farther][design].batch.add(v);
 ++submittedCars;
}
static void lights(V p,V f,int design,bool brake){Render::GPU::beam(p,f,Coach::Street::lampAt[design],brake);}
static void drawRest(){
 if(!vast()||!flow)return;
 for(int s=merseyModels;s<merseySlots;s++)if(role[s]<=Moving&&!Rail::mine(role[s])){
  auto& a=Actors::states[Actors::nRoad+s];auto& d=Actors::dents[Actors::nRoad+s];
  if(!a.hidden&&!d.disabled&&inView(a.p-camera.eye,24,Actors::sq(a.p-camera.eye)))lights(a.p,a.dir*float(a.sign),slotModel[s],a.brake);
 }
 const float high=clamp((camera.eye.y-20)/60,0,1),away=1300+1500*high,kerbside_=800+1500*high;
 for(int f=0;f<flows;f++){
  auto& g=flow[f];if(g.slot>=0||g.lane<0)continue;const V v=g.p-camera.eye;const float q=Actors::sq(v);
  if(q>away*away||!inView(v,5,q))continue;
  At at=sample(g.lane,g.t);at.p-=at.f*(g.speed*(1-clamp(Phys::blend,0,1))/60);shape(at.p,at.f,g.design,g.paint,0,g.stride,false,g.speed<.2f,q);lights(at.p,at.f,g.design,g.speed<.2f);
 }
 for(U i=0;i<World::head.parked;i++){
  if(filled[i])continue;const V v=spot[i].p-camera.eye;const float q=Actors::sq(v);
  if(q>kerbside_*kerbside_||!inView(v,4,q))continue;
  shape(spot[i].p,spot[i].f,spot[i].design,spot[i].paint,0,0,true,false,q);
 }
}
// ---- Kept with a saved game, and put back when it is loaded or played again
static struct Keep {U tag,slots,flows,spots;int role[merseySlots];B design[merseySlots];U paint[merseySlots];} keep;
static Flow* keptFlow;static B* keptSpots;
constexpr U keepTag=0x4f4c4632;
static void remember(){
 keep.tag=0;if(!vast()||!flow)return;
 if(!keptFlow){keptFlow=make<Flow>(mostFlow);keptSpots=make<B>(World::head.parked);}
 keep.tag=keepTag;keep.slots=merseySlots;keep.flows=U(flows);keep.spots=World::head.parked;
 for(int s=0;s<merseySlots;s++){keep.role[s]=role[s];keep.design[s]=slotModel[s];keep.paint[s]=Coach::Street::MerseyCars::city.cars[s].colour;}
 memcpy(keptFlow,flow,sizeof(Flow)*flows);memcpy(keptSpots,filled,World::head.parked);
}
// Before the damage is done again: each slot holds what it held then.
static void rewind(){
 if(!vast()||!flow)return;
 paused=true;clearBlocks();if(keep.tag!=keepTag)return;
 memset((void*)units,0,sizeof units);cordonN=0;if(shutLane)memset(shutLane,0,World::head.lanes);
 for(int s=merseyModels;s<merseySlots;s++)if(pooled(s)&&!Rail::mine(keep.role[s])){role[s]=keep.role[s];refit(s,keep.design[s],keep.paint[s]);}
 memcpy(flow,keptFlow,sizeof(Flow)*flows);memcpy(filled,keptSpots,World::head.parked);
 for(U i=0;i<World::head.lanes;i++)tail[i]=-1;
 for(int f=0;f<flows;f++)flow[f].front=-1;
}
static void restored(){
 if(!vast()||!flow)return;paused=false;
 if(keep.tag==keepTag){memcpy(flow,keptFlow,sizeof(Flow)*flows);memcpy(filled,keptSpots,World::head.parked);}
 if(keep.tag!=keepTag)for(int s=merseyModels;s<merseySlots;s++)if(pooled(s)&&role[s]==Free)Actors::states[Actors::nRoad+s].hidden=true;
 // Who follows whom, from the way they stand.
 static int* order;if(!order)order=make<int>(mostFlow);int n=0;for(int f=0;f<flows;f++)if(flow[f].lane>=0)order[n++]=f;
 for(int gap=n/2;gap;gap/=2)for(int i=gap;i<n;i++){const int k=order[i];int j=i;for(;j>=gap&&flow[order[j-gap]].t<flow[k].t;j-=gap)order[j]=order[j-gap];order[j]=k;}
 for(U i=0;i<World::head.lanes;i++)tail[i]=-1;
 for(int i=0;i<n;i++)enter(order[i],flow[order[i]].lane);
 // A crew that was at work when the game was saved has gone home.
 for(int s=merseyModels;s<merseySlots;s++){auto& a=Actors::states[Actors::nRoad+s];const int d=slotModel[s];if(role[s]<=Moving&&!Rail::mine(role[s])&&!a.hidden&&!a.committed&&whole(s)&&(d==Police||d==Ambulance||d==FireEngine)&&Live::motorChoice-Road::choices!=s)leave(s);}
}
static bool write(H file){
 if(!vast()||keep.tag!=keepTag)return true;
 return put(file,&keep,sizeof keep)&&put(file,keptFlow,sizeof(Flow)*keep.flows)&&put(file,keptSpots,keep.spots);
}
static bool read(H file,const char* path){
 keep.tag=0;if(!vast()||Save06::atPayloadEnd(file,path))return true;
 if(!keptFlow){keptFlow=make<Flow>(mostFlow);keptSpots=make<B>(World::head.parked);}
 // A game saved before there was this much traffic goes straight on to the ships.
 const U pos=SetFilePointer(file,0,nullptr,1);U tag=0;if(pos==0xffffffffu||!get(file,&tag,4)||SetFilePointer(file,long(pos),nullptr,0)!=pos)return false;
 if(tag!=keepTag)return true;
 if(!get(file,&keep,sizeof keep)){keep.tag=0;return false;}
 if(keep.slots!=merseySlots||keep.flows!=U(flows)||keep.spots!=World::head.parked||!get(file,keptFlow,sizeof(Flow)*keep.flows)||!get(file,keptSpots,keep.spots))return false;
 for(int s=0;s<merseySlots;s++)if(keep.role[s]>=int(keep.spots)||(keep.role[s]<=Moving&&keep.role[s]>Rail::Role&&Moving-keep.role[s]>=flows)||keep.design[s]>=merseyModels+maxMade||!known[keep.design[s]])return false;
 for(U f=0;f<keep.flows;f++){auto& g=keptFlow[f];if(g.lane>=int(World::head.lanes)||g.lane<-1||g.slot<-1||g.slot>=merseySlots||g.design>=merseyModels+maxMade||!known[g.design]||g.way>2||!(g.t>=0&&g.t<20000)||!(g.speed>=0&&g.speed<200)||!(Actors::sq(g.p)<4e8f)||!(ab(g.stride)<1e9f)||!(g.wait>=0&&g.wait<1e6f))return false;}
 return true;
}
}
