// Checks of the ships drawn in Studio, on a map with some of them at anchor:
// how they float, how a hole floods them, and how they go down.
namespace ShipQA {
namespace M=Live::Marine;
static void say(int j,const char* when){
 auto& b=M::fleet.boats[j];auto& d=b.damage;const int t=M::type(j);
 char holds[120];int n=0;for(int i=0;i<Actors::Hull::bays(t);i++)n+=sprintf(holds+n,"%s%.2f",i?"/":"",d.water[i]);
 logline("SHIP %d %s %s depth=%.2f sinking=%.2f trim=%.4f list=%.4f flood=%.2f holds=%s cuts=%d parted=%d gone=%d y=%.2f",j,M::names[t],when,d.depth,d.down,d.trim,d.list,
  Actors::Hull::flood(d,t),holds,int(d.count),int(Actors::Hull::parted(d)),int(d.gone),b.m.p.y);
}
// What each compartment holds, and the holes that let water into it.
static void compartments(int j){
 auto& b=M::fleet.boats[j];const int v=M::vessel(j),t=M::type(j);auto& g=Actors::Hull::MarineGeometry::profile(v);auto& m=Actors::Hull::skin(b.damage,v);
 for(int i=0;i<Actors::Hull::bays(t);i++){auto& s=g.hold[i];int n=0;float area=0;for(int k=0;k<m.leaks;k++)if(m.leak[k].cell==i){++n;area+=m.leak[k].width*m.leak[k].height;}logline("SHIP BAY %d %d holds=%.0f m3 x=%.1f..%.1f z=%.1f..%.1f y=%.1f..%.1f leaks=%d area=%.2f",j,i,s.capacity,s.bounds.lo.x,s.bounds.hi.x,s.bounds.lo.z,s.bounds.hi.z,s.bounds.lo.y,s.bounds.hi.y,n,area);}
}
// How far apart the water stands on two sides of an opening it can pass freely,
// and the most any surface moved in one tick.
static void people(int j){int n=0;for(int k=0;k<10;k++)n+=ShipPeople::tally(j,k);logline("SHIP PEOPLE all=%d know=%d settled=%d walking=%d stairs=%d sliding=%d falling=%d afloat=%d dead=%d lost=%d",n,ShipPeople::tally(j,-1),ShipPeople::tally(j,0),ShipPeople::tally(j,1)+ShipPeople::tally(j,2)+ShipPeople::tally(j,3),ShipPeople::tally(j,4),ShipPeople::tally(j,5),ShipPeople::tally(j,6),ShipPeople::tally(j,7),ShipPeople::tally(j,8),ShipPeople::tally(j,9));ShipPeople::where(j,4);ShipPeople::where(j,5);ShipPeople::where(j,8);}
static float gap,jump;static int gapAt,jumpAt;
static void levels(int j){
 auto& b=M::fleet.boats[j];auto* k=Actors::Hull::ShipWater::workFor(b.cabins,false);if(!k||!b.damage.count)return;
 static float last[Actors::Hull::ShipWater::nodes];static U known;
 for(int i=0;i<k->links;i++){auto& l=k->link[i];if(!l.wide||l.a<0||l.b<0)continue;auto& p=k->node[l.a];auto& q=k->node[l.b];Actors::Hull::Frame f(b.damage,l.hole.sill.x);float sill=f.at(l.hole.sill).y+.05f;if(p.fill<=0||q.fill<=0||p.fill>=1||q.fill>=1||p.level<sill||q.level<sill)continue;float t=ab(p.level-q.level);if(t>gap){gap=t;gapAt=l.a*10000+l.b;}}
 const auto& plan=Actors::Hull::Cabin::plan(k->vessel);
 for(int i=0;i<plan.count;i++){auto& q=k->node[i];if(known==U(j+1)&&q.fill>.05f&&q.fill<.98f&&last[i]>-400){float t=ab(q.level-last[i]);if(t>jump){jump=t;jumpAt=i;}}last[i]=q.fill>.05f&&q.fill<.98f?q.level:-500;}
 known=U(j+1);
}
static int watch=-1;
static void run(int ticks){double worst=0,sum=0;for(int i=0;i<ticks;i++){double t=now();tick();t=1000*(now()-t);if(watch>=0)levels(watch);sum+=t;worst=t>worst?t:worst;eventCount=0;}logline("SHIP TIME ticks=%d mean=%.2f worst=%.1f ms",ticks,sum/ticks,worst);}
// Pictures from beside the ship while it floods. Views are in map metres.
static void shot(int j,const char* name,float far,float up,float side){
 auto& b=M::fleet.boats[j];V p=b.m.p,r=Actors::Helm::right(b.m.dir);const float L=M::Kit::length[M::type(j)];
 V e=p+r*(side*L*far)+b.m.dir*(L*.7f*far)+V{0,up*L,0};user.mode=0;user.eye=e;Camera c=look(e,p+V{0,L*.06f,0});c.tanHalfY=.5f;for(int k=0;k<4;k++){render(c,false,0,0);SwapBuffers(dc);}BellQA::frame(c,name);
}
// Inside a flooding passage and one of its cabins, on the side going under.
static void indoors(int j,const char* name){
 auto& b=M::fleet.boats[j];auto& s=M::Kit::design(M::vessel(j));auto& w=b.cabins;int best=-1;float most=2;
 for(U i=0;i<s.head->rooms;i++)if(w.fill[i]>.08f&&w.fill[i]<.7f&&s.rooms[i].hi.x-s.rooms[i].lo.x>20&&s.rooms[i].hi.z-s.rooms[i].lo.z<2.6f&&ab(w.fill[i]-.4f)<most){best=int(i);most=ab(w.fill[i]-.4f);}
 int n=0;for(U i=0;i<s.head->rooms;i++)n+=w.fill[i]>.01f;logline("SHIP ROOMS %s wet=%d pick=%d fill=%.2f",name,n,best,best<0?0:w.fill[best]);if(best<0)return;
 const auto& r=s.rooms[best];float side=b.damage.list>=0?1:-1;(void)side;const float mid=(r.lo.z+r.hi.z)*.5f;V e={r.lo.x+1.f,r.lo.y+1.75f,mid},to={r.hi.x-.5f,r.lo.y+1.f,mid};
 for(int k=0;k<2;k++){
  // A cabin that is part full, seen from just inside its door.
  if(k){most=2;int in=-1;for(U i=0;i<s.head->doors;i++){auto& q=s.doors[i];float f=w.fill[q.room];auto& c=s.rooms[q.room];if(q.other<0||c.hi.x-c.lo.x>4||f<.02f||ab(f-.3f)>=most)continue;most=ab(f-.3f);in=int(i);}
   if(in<0)continue;auto& q=s.doors[in];float out=s.rooms[q.room].hi.z>q.sill.z+1?1:-1;logline("SHIP CABIN fill=%.2f hall=%.2f latch=%d",w.fill[q.room],w.fill[q.other],int(w.latch[in]));e=q.sill+V{0,1.75f,out*.3f};to=q.sill+V{.3f,.5f,out*5.f};}
  auto put=[&](V p){Actors::Hull::Frame f(b.damage);V q=f.at(p);return b.m.p+b.m.dir*q.x+V{0,q.y,0}+Actors::Helm::right(b.m.dir)*q.z;};
  Camera c=look(put(e),put(to));c.tanHalfY=.9f;user.mode=0;user.eye=c.eye;for(int n=0;n<4;n++){render(c,false,0,0);SwapBuffers(dc);}char label[48];sprintf(label,"%s%s",name,k?"cabin":"hall");BellQA::frame(c,label);
 }
}
// From one place aboard towards another, in the ship's own metres.
static void aboard(int j,const char* name,V e,V to){auto& b=M::fleet.boats[j];auto put=[&](V p){return M::at(b,p);};Camera c=look(put(e),put(to));c.tanHalfY=.85f;user.mode=0;user.eye=c.eye;for(int n=0;n<4;n++){render(c,false,0,0);SwapBuffers(dc);}BellQA::frame(c,name);}
static void all(){
 BellQA::mapStart();const bool pictures=opt("--pictures");int kind=0;
 for(int j=0;j<M::total();j++){
  const int v=M::vessel(j);if(!M::Kit::own(v))continue;
  // One of each kind is enough where a map has many.
  bool had=false;for(int k=0;k<j;k++)had|=M::vessel(k)==v;if(had||(opt("--afloat")&&World::ships[j].route<0))continue;
  // In two halves, for a check that ends in about a minute.
  ++kind;if((opt("--first-ships")&&kind>3)||(opt("--other-ships")&&kind<=3))continue;
  auto& b=M::fleet.boats[j];auto& s=M::Kit::design(v);const float L=s.head->half;
  user.mode=0;user.eye=b.m.p+V{0,L*.3f+4,L*1.4f};
  double t=now();auto& skin=Actors::Hull::skin(b.damage,v);logline("SHIP SKIN %d leaks=%d first=%.1f ms",j,skin.leaks,1000*(now()-t));
  M::sync(simTick);b.freeHull=1;b.m.speed=b.m.sway=b.m.yaw=0;run(600);say(j,"afloat");people(j);
  BellQA::check(ab(b.damage.list)<.02f&&ab(b.damage.trim)<.02f&&ab(b.damage.down)<.35f,"A new ship floats level at its waterline");
  if(opt("--afloat")){
   // Left lying in its own fairway, it is not run down by the rest.
   run(60*150);say(j,"left");BellQA::check(!b.damage.count,"Other ships wait for one that lies in their way");continue;
  }
  // Three holes along one side, below the water.
  const float deep=-mn(1.5f,M::Helm::hulls[M::type(j)].draft*.45f);
  const V hits[]={{-L*.5f,deep,0},{0,deep,0},{L*.45f,deep,0}};
  for(int k=0;k<3;k++){V q=hits[k];q.z=s.breadth(q.x,q.y);t=now();const bool hit=M::cut(j,q,clamp(L*.03f,.5f,3.f));BellQA::check(hit,"A new ship can be holed below the water");logline("SHIP HOLE %d %d hit=%d %.1f ms",j,k,int(hit),1000*(now()-t));t=now();Actors::Hull::skin(b.damage,v);logline("SHIP RESKIN %.1f ms",1000*(now()-t));}
  compartments(j);
  char name[40];if(pictures){for(int k=0;k<4;k++)tick();sprintf(name,"ship%d-0",j);shot(j,name,1,.35f,1);}
  // Watched for eight minutes, or until a wreck has lain dead still for one.
  V rest{};int still=0;
  for(int k=1;k<=32&&(still<4||k<=8||pictures);k++){watch=j;gap=jump=0;run(900);watch=-1;logline("SHIP LEVELS gap=%.3f at %d jump=%.3f at %d",gap,gapAt,jump,jumpAt);{const V lie{b.damage.down,b.damage.list*20,b.damage.trim*20};still=len(lie-rest)<.02f?still+1:0;rest=lie;}char when[24];sprintf(when,"after %d s",k*15);say(j,when);people(j);if(pictures&&(k==2||k==5||k==10||k==20||k==30)){sprintf(name,"ship%d-%d",j,k);shot(j,name,1,.35f,1);}if(pictures&&(k==9||k==13||k==17)){sprintf(name,"in%d-%d",j,k);indoors(j,name);}if(pictures&&L>90&&k==1){aboard(j,"run-hall",{-47.5f,6.7f,6.6f},{-43,6.2f,0});aboard(j,"run-atrium",{-6,6.9f,2.6f},{6,5.6f,-1});aboard(j,"run-boats",{-40.5f,10.4f,12.9f},{-70,9,11.8f});}if(pictures&&L>90&&(k==4||k==14)){aboard(j,k==4?"run-deck4":"run-deck14",{-14,24.2f,5.6f},{-40,21.6f,8.6f});}if(b.damage.gone){if(pictures){sprintf(name,"sea%d",j);shot(j,name,.3f,.09f,1);}break;}}
 }
 logline("MAP SHIPS PASS");
}
// The ways a ship can be broken, one to each ship of a line of them, all at once:
// what floods, how she leans, and whether she goes. A big hole is as wide as a
// door is high; the last ship has only bullet holes.
struct Break {const char* name;int holes;struct {float x,side;} at[3];float wide;};
static void cases(){
 BellQA::mapStart();const double begun=now();const int first=option("--from=",0),last=option("--to=",9),seconds=option("--seconds=",600);const double most=option("--budget=",90);
 // Places are the middles of the aft, midship and forward holds.
 static const Break breaks[]={{"one midship",1,{{0,1}},1},{"two one side",2,{{0,1},{1,1}},1},{"three one side",3,{{-1,1},{0,1},{1,1}},1},{"two at the bow",2,{{1,1},{1,-1}},1},{"two at the stern",2,{{-1,1},{-1,-1}},1},{"bullet holes",3,{{-1,1},{0,1},{1,1}},.045f},{"one at the bow",1,{{1,1}},1}};
 const int kinds=int(sizeof(breaks)/sizeof(breaks[0]));int who[8],n=0;
 for(int j=0;j<M::total()&&j<kinds;j++){
  if(j<first||j>last)continue;auto& b=M::fleet.boats[j];const int v=M::vessel(j);auto& s=M::Kit::design(v);const float L=s.head->half;user.mode=0;user.eye=b.m.p+V{0,L*.3f+4,L*1.4f};M::sync(simTick);b.freeHull=1;b.m.speed=b.m.sway=b.m.yaw=0;who[n++]=j;
 }
 if(option("--centre=",1000)<1000)for(int i=0;i<n;i++)const_cast<float&>(M::Kit::design(M::vessel(who[i])).head->centre)=option("--centre=",0)/10.f;
 run(120);
 for(int i=0;i<n;i++){
  const int j=who[i];auto& b=M::fleet.boats[j];auto& s=M::Kit::design(M::vessel(j));const float L=s.head->half;auto& q=breaks[j];const float deep=-mn(1.5f,M::Helm::hulls[M::type(j)].draft*.45f),r=clamp(L*.03f,.5f,3.f)*q.wide;
  for(int k=0;k<q.holes;k++){const float a=q.at[k].x<0?-L*.6f:q.at[k].x>0?L*.5f:(s.head->wall[0]+s.head->wall[1])*.5f;V p={a,deep,0};p.z=q.at[k].side*s.breadth(p.x,p.y);Actors::Hull::Frame f(b.damage);BellQA::check(M::cut(j,f.at(p),mx(.06f,r)),"A new ship can be holed below the water");}
  logline("CASE %d %s holes of %.2f m",j,q.name,2*mx(.06f,r));compartments(j);
 }
 bool gone[8]={};
 for(int t=15;t<=seconds&&now()-begun<most;t+=15){
  for(auto& q:stepSpent)q=0;run(900);{char s[120];int c=0;for(auto q:stepSpent)c+=sprintf(s+c," %.2f",q/900);logline("CASE TIME parts%s ms",s);}
  for(int i=0;i<n;i++)if(!gone[i]){
   const int j=who[i];auto& b=M::fleet.boats[j];auto& d=b.damage;auto& s=M::Kit::design(M::vessel(j));double inside=0,room=0;int wet=0,burst=0;for(U k=0;k<s.head->rooms;k++){auto& c=s.rooms[k];const double size=double(c.hi.x-c.lo.x)*(c.hi.y-c.lo.y)*(c.hi.z-c.lo.z);inside+=size*b.cabins.fill[k];room+=size;wet+=b.cabins.fill[k]>.02f;}for(U k=0;k<s.head->doors;k++)burst+=b.cabins.latch[k]>=128;
   int gates=0;for(U k=0;k<s.head->gates;k++)gates+=b.cabins.latch[s.head->doors+k]>=128;char walls[120]="";{int c=0;for(int k=0;k<Actors::Hull::walls(M::type(j));k++)c+=sprintf(walls+c,"%s%.1f",k?"/":"",d.crack[k]);}
   char holds[90];int c=0;for(int k=0;k<Actors::Hull::bays(M::type(j));k++)c+=sprintf(holds+c,"%s%2.0f",k?"/":"",100*d.water[k]);
   logline("CASE %d %-16s %3d s lean=%5.1f trim=%5.1f lower=%5.2f m holds=%s rooms wet=%d water=%.0f of %.0f m3 burst=%d gates=%d walls=%s%s",j,breaks[j].name,t,d.list*57.3f,d.trim*57.3f,d.depth,holds,wet,inside,room,burst,gates,walls,d.gone?" GONE":"");gone[i]=d.gone;
   // Pictures of her from both sides, in the holed compartment and in the passages.
   // Any place aboard, in tenths of a metre: --look=1 --ex= --ey= --ez= --tx= --ty= --tz=
   if(option("--look=",0)&&t%option("--look=",0)==0){
    auto at=[](const char* k){return option(k,0)/10.f;};char name[40];sprintf(name,"sink%d-%03d-g",j,t);aboard(j,name,{at("--ex="),at("--ey="),at("--ez=")},{at("--tx="),at("--ty="),at("--tz=")});
   }
   if(opt("--shots=")&&t<=30){
    // The hole itself, from within, while the sea is coming in.
    const float L=s.head->half,deep=-mn(1.5f,M::Helm::hulls[M::type(j)].draft*.45f),a=(s.head->wall[0]+s.head->wall[1])*.5f,wide=s.breadth(a,deep),k=mn(1.f,L/78);char name[40];
    sprintf(name,"sink%d-%03d-e",j,t);aboard(j,name,{a-9*k,deep+1.6f*k,wide*.5f},{a,deep-.3f,wide-.4f});
    sprintf(name,"sink%d-%03d-f",j,t);aboard(j,name,{a-14*k,deep+5*k,wide+13*k},{a,deep,wide});
   }
   if(const int each=option("--shots=",0);each&&t%each==0){
    char name[40];sprintf(name,"sink%d-%03d-a",j,t);shot(j,name,.75f,.16f,1);sprintf(name,"sink%d-%03d-b",j,t);shot(j,name,.8f,.2f,-1);
    auto& h=Actors::Hull::MarineGeometry::profile(M::vessel(j)).hold[3].bounds;const float mid=(h.lo.x+h.hi.x)*.5f,l=h.hi.x-h.lo.x;
    sprintf(name,"sink%d-%03d-c",j,t);aboard(j,name,{mid-l*.32f,h.lo.y+(h.hi.y-h.lo.y)*.72f,h.hi.z*.3f},{mid+l*.3f,h.lo.y+(h.hi.y-h.lo.y)*.3f,h.hi.z*.62f});
    sprintf(name,"sink%d-%03d-d",j,t);indoors(j,name);
   }
   if(opt("--ways"))if(auto* w=Actors::Hull::ShipWater::workFor(b.cabins,false))for(int k=0;k<w->links;k++){auto& l=w->link[k];if(ab(l.rate)>.02f)logline("WAY %d %d to %d door=%d at %.1f %.1f %.1f wide=%.2f tall=%.2f rate=%.2f",j,l.a,l.b,l.door,l.hole.sill.x,l.hole.sill.y,l.hole.sill.z,l.hole.width,l.hole.height,l.rate);}
  }
 }
 logline("SHIP CASES DONE");
}
}
