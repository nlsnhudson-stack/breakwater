// Near-field decisions are staggered across the crowd. The route finder still
// handles longer detours. Keep reservations by identity, never by array index.
// Shared by all route probes, including parallel walkers. Refresh on the
// main thread before handing out work. Each walker keeps its own arrival time.
namespace RouteRisks {
struct Fire {V p,extent;};
struct Car {V p,dir;float speed;bool burning,moving;};
static Fire fires[Fire06::MAX_CELLS];static Car cars[Actors::nCars];static int flames,traffic;static bool shared;
static void collect(){
 flames=traffic=0;
 for(int i=0;i<Fire06::nCells;i++){
  const int row=Fire06::cells[i].row;if(row<0||row>=nbox)continue;
  const auto& b=boxes[row];fires[flames++]={b.p,{2+b.s.x*.5f,3+b.s.y*.5f,2+b.s.z*.5f}};
 }
 for(int i=Actors::nRoad;i<Actors::endCars();i++){
  const auto& a=Actors::states[i];if(a.hidden)continue;
  const bool burning=Actors::dents[i].fire>0,moving=a.committed&&a.speed>=2;
  if(burning||moving)cars[traffic++]={a.p,a.dir*float(a.sign),a.speed,burning,moving};
 }
}
}
static bool unsafeAt(V p,float eta){
 namespace R=RouteRisks;
 // Direct probes outside the crowd update must see the live world.
 if(!R::shared)R::collect();
 for(int i=0;i<R::flames;i++){
  const auto& f=R::fires[i];const V e=p-f.p;
  if(ab(e.y)<f.extent.y&&ab(e.x)<f.extent.x&&ab(e.z)<f.extent.z)return true;
 }
 V wreck;if(News::burning(p,4,wreck))return true;
 for(int i=0;i<R::traffic;i++){
  const auto& a=R::cars[i];if(ab(a.p.y-p.y)>3)continue;
  const V d=p-a.p;if(a.burning&&flat2(d)<25)return true;
  if(!a.moving)continue;
  const float x=dot(d,a.dir);
  if(ab(x-a.speed*eta)<3+.3f*a.speed&&flat2(d)-x*x<2.4f*2.4f)return true;
 }
 return user.mode==2&&ab(user.v)>2&&flat2(user.eye-p)<7*7;
}
static Soul* partner(Soul& s){
 if(!s.kin)return nullptr;
 const U key=s.key^0x40000000u;
 if(s.mate>=0&&s.mate<count&&souls[s.mate].key==key&&souls[s.mate].kin)return &souls[s.mate];
 for(int j=0;j<count;j++)if(souls[j].key==key&&souls[j].kin){s.mate=j;return &souls[j];}
 return nullptr;
}
static void rememberTrip(Soul& s){
 if(s.unit||s.watch||s.saved||s.bleed||s.tripUntil>simTick)return;
 if(s.state!=AtPost&&s.state!=Going&&s.state!=Stroll)return;
 s.tripUntil=simTick+60*100;s.tripKey=s.post>=0?places[s.post].key:0;
 s.trip=s.post>=0?places[s.post].p:s.state==Stroll?(s.back?s.route.a:s.route.b):s.goal;
 s.tripSpeed=s.speed;
}
static bool resumeTrip(Soul& s){
 if(s.tripUntil<=simTick||s.unit||s.watch||s.bleed||s.hurt||s.saved||sharing)return false;
 int post=-1;V p=s.trip;
 if(s.tripKey){
  near(p,2,[&](int i){if(places[i].key==s.tripKey)post=i;});
  if(post<0||!Routine::active(places[post],Routine::hour()))return false;
  for(int i=0;i<count;i++)if(&souls[i]!=&s&&souls[i].post==post)return false;
  p=places[post].p;
 }
 if(flat2(p-s.p)>100*100||Emergency::inside(p)||unsafeAt(p,0)||
    (simTick<s.threatUntil&&flat2(p-s.threat)<22*22))return false;
 s.tripUntil=0;s.goal=p;s.state=Going;s.post=post;s.pose=Stand;s.speed=s.tripSpeed;
 s.since=simTick;s.until=simTick+1800;s.trail=0;s.barredFrom=0;s.waits=false;carry(s);return true;
}
static bool sheltered(V source,V p){
 return obscured(source+V{0,.26f,0},p+V{0,1.08f,0});
}
static bool clearRun(V from,V to,float pace){
 const float d=len(to-from);if(d<.2f)return !unsafeAt(to,0);
 V prev=from;
 for(int i=1;i<=3;i++){
  V p=from+(to-from)*(i/3.f);p.y=under(p,.85f);
  if(ab(p.y-prev.y)>.53f||!body(p)||Paths::vehicle(p)>=0||unsafeAt(p,mn(2.f,d*i/(3*pace))))return false;
  prev=p;
 }
 return !obscured(from+V{0,.86f,0},to+V{0,.86f,0});
}
static void seekSafety(Soul& s,V& want,float& speed,bool routed){
 if(s.far||s.bleed||s.unit||sharing||s.threatUntil<=simTick)return;
 Soul* mate=partner(s);
 if(mate&&(mate->dead||mate->carried||ab(mate->p.y-s.p.y)>2.2f||flat2(mate->p-s.p)>22*22))mate=nullptr;
 const bool gun=s.danger==Shot;

 const float far=len(s.p-s.threat);
 if(!routed&&simTick>=s.consider){
  static U last;static int left;if(last!=simTick){last=simTick;left=4;}
  if(left>0){
   --left;s.consider=simTick+31+s.seed%17;
   const bool had=s.refugeUntil>simTick;
   s.refugeUntil=0;s.covered=false;float best=-1e6f;
   const V out=level(s.p-s.threat),side={-out.z,0,out.x};
   for(int i=-2;i<5;i++){
    V p;
    if(i==-2){if(!had)continue;p=s.refuge;}
    else if(i==-1){if(!mate||mate->refugeUntil<=simTick)continue;p=mate->refuge+side*(s.kin==1?.85f:-.85f);}
    else{float angle=(i-2)*.68f;p=s.p+(out*cosf(angle)+side*sinf(angle))*(i==2?7.f:5.f);}
    p.y=under(p,.85f);
    if(ab(p.y-s.p.y)>.75f||Emergency::inside(p)||!clearRun(s.p,p,mx(1,speed)))continue;
    float gain=len(p-s.threat)-far;if(gain<-.6f)continue;
    bool cover=gun&&sheltered(s.threat,p);
    if(!gun&&s.open&&!outdoors(p))continue;
    float score=gain+(cover?12.f:0)+(i==-2?2.f:i==-1?4.f:0);
    if(s.otherUntil>simTick)score+=clamp(len(p-s.other)-len(s.p-s.other),-6,3);
    if(score>best){best=score;s.refuge=p;s.covered=cover;s.refugeUntil=simTick+86;}
   }
  }
 }
 if(!routed&&s.refugeUntil>simTick){
  V d=s.refuge-s.p;
  if(flat2(d)>.68f)want=level(d);
  else if(s.covered&&sheltered(s.threat,s.p)&&!unsafeAt(s.p,0)){
   s.state=Cower;s.since=simTick;s.until=simTick+165;s.pace=0;return;
  }else s.refugeUntil=0;
 }
 if(mate&&!spared(s.look)&&!routed&&far>14&&mate->state==Down&&
    !mate->unit&&!mate->saved&&!spared(mate->look)&&flat2(s.p-mate->p)<25&&
    simTick-mate->since>90&&(simTick+s.seed)%64==0&&!unsafeAt(mate->p,1)&&
    !obscured(s.p+V{0,1.3f,0},mate->p+V{0,.35f,0})){
  s.state=Gaze;s.pose=Stand;s.since=simTick-91;s.until=simTick+150;s.pace=0;s.restUntil=0;carry(s);return;
 }
 if(mate&&!routed&&far>12&&mate->state==Flee){
  V offset=mate->p-s.p;
  if(flat2(offset)>2.25f&&dot(offset,want)<0){
   speed=mn(speed,mx(1.f,mate->pace*.87f));s.checkBack=simTick+15;
  }
 }
}
