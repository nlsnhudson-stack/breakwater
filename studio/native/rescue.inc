// Getting them out. The fire crews look for the easiest way in: an open door, a hole
// at the level of the ground, a ladder against one that is higher, and where there is
// nothing, a panel cut out with a saw, bit by bit, that only falls when the line is
// whole. They fetch the injured, the living before the dead; the paramedics take the
// worst first, cover those past helping, and see the rest to a quiet corner and a
// foil blanket. Part of namespace Emergency (emergency.inc).
enum Task:B {Idle,Fetch,Raise,ToFoot,Up,Sawing,Within,Lifting,Without,DownLadder,Bear,Give,Reach,Beside,PickUp};
struct Way {V sill,foot,out,dir,local;float high,tall,cut;int part;bool open,up,bad;U born,raised;};
struct Rescue {const Flight::State* a;Aboard::Load* l;Way way[2];V bad[6],safe,asked;int ways,bads,brought,given,cuts,climbed;bool mild,placed,judged;U askedAt,noWhen[4];V noAt[4];int noNext;V askLocal,askOut;int askPart;};
static Rescue rescue[callsMost];static void clearRescue(){memset((void*)rescue,0,sizeof rescue);memset((void*)ring,0,sizeof ring);}
static V worldOf(const Aboard::Part& s,V p){return s.o+s.q.rotate(p);}
static bool lies(const Aboard::Rider& r){return r.hurt&&(r.how==Aboard::Out||r.how==Aboard::Belted||r.how==Aboard::Loose||r.how==Aboard::Standing);}
// Some of those who lie there still breathe, unless it was the kind of crash nobody walks away from.
static bool breathes(const Rescue& r,U who){return r.mild&&C::rnd(who+17)<.6f;}
static bool breathes(const Rescue& r,const Aboard::Rider& q){return q.gone||q.tear?false:q.shot?q.shot==1:breathes(r,q.who);}
static int bayOf(int part){return part==2?Flight::aftBay:part;}
static int refused[10];
static bool offer(const Rescue& r,int part,V local,V out,Way& w){
 const auto& s=r.l->part[part];w={};w.part=part;w.local=local;w.sill=worldOf(s,local);V o=s.q.rotate(out);o.y=0;if(len(o)<.5f){++refused[0];return false;}w.out=norm(o);
 for(int k=0;k<r.bads;k++)if(C::flat2(r.bad[k]-w.sill)<1.2f)return false;
 const V q=w.sill+w.out*.9f;float g=groundY(q+V{0,.6f,0},7);if(g<-900){++refused[1];return false;}w.high=w.sill.y-g;if(w.high>5.6f||w.high<-1.1f){++refused[2];return false;}
 const bool steps=w.high>.6f;w.foot=w.sill+w.out*(steps?.30f+.27f*w.high:.75f);w.foot.y=groundY(V{w.foot.x,mx(w.sill.y,g)+.6f,w.foot.z},mx(0,w.high)+2.f);if(w.foot.y<-900||ab(w.foot.y-g)>1.1f){++refused[3];return false;}
 const V stand_=w.foot+w.out*.45f;if(!C::body(V{stand_.x,w.foot.y+.05f,stand_.z})){++refused[4];return false;}if(Flight::wreckOverlap(w.foot+w.out*.45f+V{0,1.04f,0},{.22f,.60f,.22f})){++refused[5];return false;}
 if(steps)for(float t=.15f;t<.8f;t+=.15f){const V p=w.foot+(w.sill-w.foot)*t+w.out*.42f+V{0,.8f,0};if(overlap(p,{.15f,.4f,.15f})){++refused[6];return false;}if(Flight::wreckOverlap(p,{.12f,.35f,.12f})){++refused[7];return false;}}
 const V d=w.sill-w.foot;w.tall=len(d);w.dir=w.tall>.05f?d/w.tall:V{0,1,0};w.up=!steps;w.born=simTick;return true;
}
static int onWay(int k,int w,Task from,Task to,const Soul* but=nullptr);
// The way in that is least trouble: near those who need it, and low.
static void lookForWays(Rescue& r,V from){
 using namespace Aboard;const auto& a=*r.a;auto& l=*r.l;const int m=l.model;const float half=Flight::cabin[m].half,fl_=Flight::cabin[m].floor;
 // Where somebody stands at the edge and cannot get down is where the ladder goes first.
 if(r.askedAt&&simTick-r.askedAt<120){bool there=false;for(int i=0;i<r.ways;i++)there|=!r.way[i].bad&&C::flat2(r.way[i].sill-r.asked)<2.2f;
  if(!there){Way w;if(offer(r,r.askPart,r.askLocal,r.askOut,w)&&ab(w.foot.y-from.y)<4){w.open=true;if(r.ways>1&&!onWay(int(&r-rescue),1,Fetch,DownLadder))r.ways=1;if(r.ways<2){r.way[r.ways++]=w;logline("RESCUE way %d: where they wait, %.1fm up, part %d z %.1f",r.ways,w.high,w.part,w.local.z);}}else{const int j=r.noNext++&3;r.noAt[j]=r.asked;r.noWhen[j]=U(simTick)|1u;r.askedAt=0;}}}
 for(int turn=r.ways;turn<2;turn++){
  Way best;float least=1e9f;bool got=false;
  for(int part=0;part<3;part++){if(!l.part[part].known||l.part[part].q.y.y<.80f||(part&&!a.snapped))continue;
   float lo,hi;{Flight::reachOf(a,bayOf(part),lo,hi);}lo+=.9f;hi-=.7f;
   auto need=[&](float z){float d=1e9f;for(int i=0;i<l.n+l.crew;i++){auto& q=l.r[i];if(q.how==Nobody||q.how==Flung||partOf(a,q.at.z)!=part||q.at.y>fl_+1.4f)continue;const float e=ab(q.at.z-z);d=mn(d,lies(q)?e:e+3);}return d;};
   auto consider=[&](V p,V out,bool open){if(open&&opt("--scene-cut"))return;const float far=need(p.z);if(far>1e8f)return;Way w;if(!offer(r,part,p,out,w)||ab(w.foot.y-from.y)>4)return;w.open=open;
    // A second one is only worth the trouble where the first is a long walk away.
    if(turn&&(r.way[0].bad||r.way[0].part==part)&&ab(r.way[0].local.z-p.z)<7.f)return;
    float c=far*.55f+mx(0,w.high)*1.5f+(open?0:13)+len(w.foot-from)*.06f;if(turn&&!open)c-=6;if(r.askedAt&&simTick-r.askedAt<600&&C::flat2(r.asked-w.sill)<2)c-=14;if(c<least){least=c;best=w;got=true;}};
   const auto& d=Flight::doorway[m];if(!part&&d.kind&&Flight::doorOpen(a)&&!Flight::stepsDown(a))consider({-half,fl_,d.z},{-1,0,0},true);
   if(a.snapped&&a.seam<Flight::cabinEnd[m]+.3f){if(!part)consider({0,fl_,a.seam-.1f},{0,0,1},true);else consider({0,fl_,lo-.8f},{0,0,-1},true);}
   for(float z=lo;z<hi;z+=.45f)for(float side=-1;side<2;side+=2){int open=0;for(int k=0;k<5;k++)for(int j=-1;j<2;j++)open+=Flight::emptySkinOf(a,{side*half,fl_+.3f+.3f*k,z+.22f*j});if(open>0&&open<9)continue;consider({side*half,fl_,z},{side,0,0},open>=9);}
  }
  if(!got||(turn&&!best.open&&least>14))return;
  r.way[r.ways++]=best;logline("RESCUE way %d: %s, %.1fm up, part %d z %.1f",r.ways,best.open?"open":"to be cut",best.high,best.part,best.local.z);
 }
}
static int onWay(int k,int w,Task from,Task to,const Soul* but){int n=0;for(int i=0;i<C::count;i++){auto& o=C::souls[i];n+=&o!=but&&o.task>=from&&o.task<=to&&o.way==w+1&&o.scene==k;}return n;}
static Aboard::Rider* riderOf(Rescue& r,U who){if(r.l&&who)for(int i=0;i<r.l->n+r.l->crew;i++)if(r.l->r[i].who==who&&r.l->r[i].how!=Aboard::Nobody)return r.l->r+i;return nullptr;}
// Who is to be brought out through there next: whoever breathes first.
static Aboard::Rider* nextOut(Rescue& r,const Way& w){
 Aboard::Rider* best=nullptr;float d=1e9f;auto& l=*r.l;for(int i=0;i<l.n+l.crew;i++){auto& q=l.r[i];if(!lies(q)||Aboard::partOf(*r.a,q.at.z)!=w.part||ab(q.at.y-w.local.y)>1.3f)continue;bool other=false;for(int j=0;j<C::count&&!other;j++)other=C::souls[j].task&&C::souls[j].rider==q.who;if(other)continue;
  const float e=ab(q.at.z-w.local.z)+(breathes(r,q)?0:100);if(e<d){d=e;best=&q;}}return best;
}
static bool workLeft(int k){
 auto& r=rescue[k];if(!r.a||!r.l||r.l->of!=r.a)return false;const U age=simTick-calls[k].born;if(age>60*400)return false;
 for(int i=0;i<C::count;i++){auto& o=C::souls[i];if(o.scene==k&&(o.task||(o.unit&&o.patient&&o.part>=Medic&&o.part<=Mate)))return true;if(o.state==C::Down&&o.hurt&&!o.carried&&C::flat2(o.p-calls[k].p)<46*46&&(!o.dead||o.dead<2||age<60*330)&&ab(o.p.y-calls[k].centre.y)<3)return true;}
 for(int w=0;w<r.ways;w++)if(!r.way[w].bad&&nextOut(r,r.way[w]))return true;return false;
}
// A clear corner inside the tape, by the ambulance if there is one.
static bool freeAt(V& p,float up){const float y=C::under(p+V{0,up*.4f,0},up);if(y<-900)return false;p.y=y;return C::body(p)&&C::outdoors(p)&&C::Paths::vehicle(p)<0&&!Flight::wreckOverlap(p+V{0,1,0},{.4f,.7f,.4f});}
static void findCorner(int k){
 auto& r=rescue[k];auto& g=ring[k];if(!g.known)return;V by=calls[k].centre;bool there=false;for(auto& u:T::units)if(u.stage==T::Standing&&u.scene==k&&u.design==Cars06::Ambulance)if(auto* a=carOf(u)){if(C::flat2(a->p-calls[k].p)<75*75)by=a->p-a->dir*7.f;there=true;}
 if(!there&&simTick-calls[k].born<60*70)return;float best=1e9f;
 for(int i=0;i<g.n;i++){auto& q=g.at[i];if(!q.ok)continue;for(float in=3;in<10;in+=2){V p=q.p-q.way*in;if(!freeAt(p,1.6f))continue;int room=0;for(int j=0;j<16;j++){V e=p+C::aim(j*.7854f)*(j<8?2.6f:5.2f);room+=freeAt(e,1.2f);}const float c=len(p-by)*.6f+(16-room)*4;if(c<best){best=c;r.safe=p;r.placed=true;}}}
 if(r.placed)logline("RESCUE quiet corner %.0fm from the ambulance",len(r.safe-by));
}
static bool cornerSpot(int k,int n,V& p){auto& r=rescue[k];const V out=C::level(r.safe-ring[k].mid+V{.01f,0,0}),side=rightOf(out);p=r.safe+side*((n%5-2)*1.25f)-out*((n/5)*1.35f)+V{C::rnd(n+k)*.25f,0,C::rnd(n+9)*.25f};return freeAt(p,1.4f);}
// Check the shoulders, hips and feet, including the low obstacles that a
// standing person's head clears. Repeat at handover in case a vehicle moved.
static bool bedSpace(V p,V side,const Soul* self){
 for(int i=-2;i<=2;i++){
  const V q=p+side*(.43f*i);
  if(ab(C::under(q,.45f)-p.y)>.10f||C::Paths::vehicle(q)>=0||
     ::Live::overlap(q+V{0,.43f,0},{.29f,.31f,.29f}))return false;
 }
 for(int i=0;i<C::count;i++){
  const auto& o=C::souls[i];if(&o==self)continue;
  if(o.state==C::Down&&!o.carried&&C::flat2(o.p-p)<2.6f)return false;
  if((o.task==Bear||o.task==Give)&&C::flat2(o.goal-p)<3.f)return false;
 }
 return true;
}
static bool layBy(int k,V& at,const Soul* self=nullptr){
 auto& r=rescue[k];const V out=C::level(r.safe-ring[k].mid+V{.01f,0,0}),side=rightOf(out);
 for(int n=0;n<14;n++){
  V p=r.safe+side*((n&1?1.f:-1.f)*(4.4f+1.65f*(n/2)))-out*.8f;
  if(self&&self->barredFrom&&C::flat2(self->goal-p)<2)continue;
  if(!freeAt(p,1.4f)||ab(p.y-r.safe.y)>.42f||!bedSpace(p,side,self))continue;
  at=p;return true;
 }
 return false;
}
static float liftPhase(const Soul& s,float mix){
 const float t=clamp((simTick-s.since+mix)/78.f,0,1);
 return s.task==Give?1-t:t;
}
// ---- On the ladder, and along the aisle -----------------------------------------
static V onLadder(const Way& w,float h){const V n=norm(w.out*w.dir.y-V{0,1,0}*dot(w.dir,w.out));return w.foot+w.dir*h+n*.31f;}
static void cradle(Soul& s){if(Soul* h=find(s.patient);h&&h->carried==2){const V r=rightOf(s.f);h->was=h->p;h->carriedPose=1;h->p=s.p+(s.f*.34f+V{0,1.03f,0})*s.look.tall;h->f=r;h->tilt=1;h->v={};h->since=simTick;h->slip={};}}
static bool toward(Soul& s,V& q,V to,float speed){V d=to-q;const float l=len(d);if(l<.03f){s.pace=0;return true;}const float step=mn(l,speed/60);q+=d*(step/l);s.pace=speed;s.stride+=F::stride(step,speed,1);return false;}
// Everything that is done off the ground, by the crews and by those who climb out after
// them. True while it lasts.
static bool aloft(Soul& s){
 if(s.task<Up||s.task>DownLadder)return false;const int k=s.scene;auto& r=rescue[k];auto& w=r.way[s.way?s.way-1:0];s.was=s.p;s.slip={};
 const bool gone=!r.a||!r.a->exists||!r.l||r.l->of!=r.a||!s.way||w.bad;
 if(gone){s.task=Idle;s.way=0;s.state=C::Fall;s.v={};s.since=simTick;s.goal=s.p;s.threat=calls[k].p;s.f=C::level(s.f);if(Soul* h=find(s.patient);h&&h->carried==2){h->carried=0;h->state=C::Down;}s.patient=0;return true;}
 const auto& part=r.l->part[w.part];const V in=C::level(part.q.rotate(V{w.local.x,0,0}*-1.f)+w.out*-.01f);
 switch(s.task){
 case Up:case DownLadder:{
  const bool down=s.task==DownLadder;const float most=w.open?w.tall:mx(0,w.tall-1.05f),v=(s.patient&&down?.42f:.62f)/60;s.f=-w.out;s.pace=0;
  if(w.high<=.6f)s.high=down?0:most;else s.high=clamp(s.high+(down?-v:v),0,most);
  s.p=w.high<=.6f?w.foot+w.out*.2f:onLadder(w,s.high);cradle(s);if(s.patient&&down)if(Soul* h=find(s.patient);h&&h->carried==2)h->p=s.p+w.out*.10f+V{0,.95f,0};
  if(down&&s.high<=0){s.p=w.foot+w.out*.45f;s.p.y=mx(w.foot.y,C::under(s.p+V{0,.2f,0},1.f));s.task=s.unit?(s.patient?Bear:Idle):Idle;s.way=0;s.since=simTick;s.near=false;s.f=w.out;s.floor=s.p.y;s.trail=0;s.barredFrom=0;if(!s.unit){s.state=C::Gaze;s.until=simTick+60*30;s.threat=calls[k].p;}return true;}
  if(!down&&s.high>=most){if(w.open){s.task=Within;++r.climbed;s.lead=w.local;if(!s.unit)s.task=Idle;}else s.task=Sawing;s.since=simTick;}return true;}
 case Sawing:{
  if(w.open){s.task=Within;s.lead=w.local;return true;}s.f=-w.out;s.pace=0;if(simTick-s.since>50)w.cut=mn(1,w.cut+1/(60*15.f));
  if(w.cut>=1){Flight::State& a=const_cast<Flight::State&>(*r.a);{Flight::InPiece here(a,bayOf(w.part));Flight::openPanel(a,{w.local.x,w.local.y+1,w.local.z});}w.open=true;++r.cuts;logline("RESCUE a panel falls after %ds",int(simTick-w.born)/60);s.since=simTick;}
  return true;}
 case Within:case Without:{
  // Across to the aisle, along it, and there they are.
  const bool back=s.task==Without;Aboard::Rider* q=back?nullptr:riderOf(r,s.rider);if(!back&&(!q||!lies(*q))){q=nextOut(r,w);s.rider=q?q->who:0;if(!q){s.task=Without;return true;}}
  const float z=back?w.local.z:clamp(q->at.z,-90.f,90.f);V to=s.lead;to.y=w.local.y;const bool there=ab(s.lead.z-z)<.05f;
  if(!there&&ab(s.lead.x)>.04f&&ab(s.lead.z-z)>.3f)to.x=0;else if(!there)to.z=z;else if(back)to.x=w.local.x;
  const V was=s.lead;const float v=s.patient?.85f:1.25f;const bool done=toward(s,s.lead,to,v);const V go_=part.q.rotate(s.lead-was);if(C::flat2(go_)>1e-7f)s.f=C::level(s.f+(C::level(go_)-s.f)*.2f);
  s.p=worldOf(part,s.lead);cradle(s);
  if(done&&there&&(!back||ab(s.lead.x-w.local.x)<.05f)){s.pace=0;if(back){s.task=DownLadder;s.high=w.tall;}else s.task=Lifting;s.since=simTick;}
  if(simTick-s.since>60*50)s.task=DownLadder,s.high=w.tall,s.since=simTick;return true;}
 case Lifting:{
  s.pace=0;s.p=worldOf(part,s.lead);Aboard::Rider* q=riderOf(r,s.rider);if(!q){s.task=Without;s.since=simTick;return true;}const V d=part.q.rotate(q->at-s.lead);if(C::flat2(d)>.01f)s.f=C::level(s.f+(C::level(d)-s.f)*.12f);
  if(simTick-s.since<60*3)return true;const int i=int(q-r.l->r);const bool alive=breathes(r,*q);
  if(Soul* n=C::count<C::most-8?C::born(s.p,s.f,Phys::mix(q->who+simTick)&0x3fffffffu|0x20000000u,F::Civilian):nullptr){n->seed=q->who;n->look=r.l->look[i];n->state=C::Down;n->hurt=1;n->tilt=1;n->fear=1;n->threat=r.a->p;n->until=simTick+60*600;n->dead=!alive;n->carried=2;n->scene=B(k);s.patient=n->key;++r.brought;}
  Aboard::letGo(*q);q->how=Aboard::Nobody;s.rider=0;s.task=Without;s.since=simTick;return true;}
 default:return false;}
}
// Which of the ladders stands at the place somebody aboard wants to get out of.
static int ladderAt(V sill,int& k){for(k=0;k<callsMost;k++)if(calls[k].on)for(int w=0;w<rescue[k].ways;w++){auto& q=rescue[k].way[w];if(q.up&&q.open&&!q.bad&&q.high>.6f&&C::flat2(q.sill-sill)<1.7f*1.7f&&ab(q.sill.y-sill.y)<1.3f)return w;}return -1;}
// Too far to jump: they wait at the edge and wave while help is on its way.
static bool holdOn(const Flight::State& a,int part,V local,V out,V sill,float drop){if(drop<2.3f)return false;for(int k=0;k<callsMost;k++){auto& c=calls[k];if(!c.on||c.closing||C::flat2(c.p-sill)>70*70||simTick-c.born>60*110)continue;auto& r=rescue[k];if(r.a&&r.a!=&a)continue;{bool no=false;for(int j=0;j<4;j++)no|=r.noWhen[j]&&simTick-r.noWhen[j]<60*60&&C::flat2(r.noAt[j]-sill)<4;if(no)return false;}r.asked=sill;r.askedAt=simTick;r.askLocal=local;r.askOut=out;r.askPart=part;return true;}return false;}
static bool climbOut(Soul& s,V sill){int k;const int w=ladderAt(sill,k);if(w<0||onWay(k,w,Up,Up)||onWay(k,w,DownLadder,DownLadder)>1)return false;s.scene=B(k);s.way=B(w+1);s.task=DownLadder;s.high=rescue[k].way[w].tall;s.saved=1;s.state=C::Gaze;s.pose=C::Stand;s.f=-rescue[k].way[w].out;s.p=s.was=onLadder(rescue[k].way[w],s.high);return true;}
static bool ladderBusy(V sill){int k;const int w=ladderAt(sill,k);return w>=0&&(onWay(k,w,Up,Up)||[&]{for(int i=0;i<C::count;i++){auto& o=C::souls[i];if(o.task==DownLadder&&o.scene==k&&o.way==w+1&&o.high>rescue[k].way[w].tall-1.9f)return true;}return false;}());}
// ---- The fire crews --------------------------------------------------------------
static int helpedUp,walkedWith; // for the checks
// With no ladder to climb there are still people on the ground: those who cannot walk
// are carried to the ambulance, those who can have somebody beside them all the way.
static bool onGround(Soul& s,int k){
 auto& r=rescue[k];if(!r.placed)return false;V at;const bool room=layBy(k,at);Soul* who=nullptr;float best=60*60;
 for(int i=0;i<C::count;i++){auto& o=C::souls[i];if(o.unit||ab(o.p.y-s.p.y)>2.5f)continue;const bool fallen=room&&o.state==C::Down&&o.hurt&&!o.dead&&!o.carried&&simTick-o.since>90&&C::flat2(o.p-r.safe)>14*14,walks=o.saved==2&&o.scene==k&&C::flat2(o.p-o.goal)>8*8;if(!fallen&&!walks)continue;
  const float d=C::flat2(o.p-s.p)*(fallen?.4f:1.f);if(d>=best)continue;bool other=false;for(int j=0;j<C::count&&!other;j++)other=&C::souls[j]!=&s&&C::souls[j].patient==o.key;if(!other){best=d;who=&o;}}
 if(!who)return false;s.patient=who->key;s.task=Reach;s.way=0;s.rider=0;s.near=false;s.since=simTick;return true;
}
static bool firefighter(Soul& s,Call& c,int k,Actors::State* a){
 auto& r=rescue[k];s.scene=B(k);const float back=Coach::Street::plan(Cars06::merseyFirst+int(a-Actors::states)-Actors::nRoad).l;
 switch(s.task){
 case Idle:{
  if((simTick+s.seed)%12)return s.way;s.way=0;if(!r.a||!r.l)return onGround(s,k);
  // Whoever stands nearest does it.
  auto mine=[&](V at){const float d=C::flat2(s.p-at);for(int j=0;j<C::count;j++){auto& o=C::souls[j];if(&o!=&s&&o.unit&&o.job==F::Fire&&o.scene==k&&!o.task&&o.state==C::Attend&&C::flat2(o.p-at)<d-1)return false;}return true;};
  for(int i=0;i<r.ways;i++){auto& w=r.way[i];if(w.bad)continue;
   if(!w.up&&!onWay(k,i,Fetch,Raise)){s.way=B(i+1);s.task=Fetch;s.near=false;s.since=simTick;return true;}
   if(!w.up||C::flat2(s.p-w.foot)>30*30)continue;const int busy=onWay(k,i,ToFoot,DownLadder);
   if((!w.open||nextOut(r,w))&&!mine(w.foot))continue;
   if(!w.open&&!busy){s.way=B(i+1);s.task=ToFoot;s.near=false;s.since=simTick;return true;}
   if(w.open&&busy<3&&!onWay(k,i,ToFoot,Up))if(auto* q=nextOut(r,w)){s.rider=q->who;s.way=B(i+1);s.task=ToFoot;s.near=false;s.since=simTick;return true;}}
  return onGround(s,k);}
 case Fetch:{auto& w=r.way[s.way-1];if(w.bad){s.task=Idle;return true;}if(simTick-s.since>60*120){w.bad=true;if(r.bads<6)r.bad[r.bads++]=w.sill;s.task=Idle;logline("RESCUE nobody gets to way %d",s.way);return true;}
  if(!s.near){if(go(s,a->p-a->dir*(back+.8f),1.4f,3.2f)){stand(s,C::Stand,a->p);if(++s.held>50){s.held=0;s.near=true;}}return true;}
  if(go(s,w.foot+w.out*.7f,.8f,2.5f)){if(C::flat2(s.p-w.foot)>3.2f*3.2f||ab(s.p.y-w.foot.y)>1.3f){w.bad=true;if(r.bads<6)r.bad[r.bads++]=w.sill;s.task=Idle;return true;}s.task=Raise;w.raised=s.since=simTick;}return true;}
 case Raise:{auto& w=r.way[s.way-1];stand(s,C::Stand,w.sill);if(simTick-s.since>100){w.up=true;s.task=Idle;s.way=0;}return true;}
 case ToFoot:{auto& w=r.way[s.way-1];if(w.bad||simTick-s.since>60*60){s.task=Idle;s.way=0;s.rider=0;return true;}if(go(s,w.foot+w.out*.5f,.7f,2.4f)){if(C::flat2(s.p-w.foot)>2.6f*2.6f||ab(s.p.y-w.foot.y)>1.3f){w.bad=true;if(r.bads<6)r.bad[r.bads++]=w.sill;s.task=Idle;return true;}if(onWay(k,s.way-1,Up,Up)||(w.open&&[&]{for(int i=0;i<C::count;i++)if(C::souls[i].task==DownLadder&&C::souls[i].scene==k&&C::souls[i].way==s.way)return true;return false;}())){const V side=w.foot+w.out*.9f-rightOf(w.out)*.95f;if(go(s,side,.4f,1.3f))stand(s,C::Look,w.sill);if(simTick-s.since>60*30)s.since=simTick-60*30;return true;}s.task=Up;s.high=0;s.since=simTick;}return true;}
 case Reach:{Soul* h=find(s.patient);if(!h||h->carried||(h->state!=C::Down&&h->saved!=2)||simTick-s.since>60*25){s.patient=0;s.task=Idle;return true;}
  if(!go(s,h->p,h->state==C::Down?.68f:1.2f,2.7f))return true;
  if(len(s.p-h->p)>1.6f){s.patient=0;s.task=Idle;return true;}
  if(h->state!=C::Down){s.task=Beside;++walkedWith;}else{h->carried=2;h->scene=B(k);h->since=simTick;s.task=PickUp;s.lead=h->p;s.pace=0;++helpedUp;}s.near=false;s.since=simTick;return true;}
 case Beside:{Soul* h=find(s.patient);if(!h||h->saved!=2||simTick-s.since>60*60){s.patient=0;s.task=Idle;return true;}
  const V side=rightOf(h->f)*.52f;if(go(s,h->p+side+h->f*.35f,.22f,1.9f)){s.pace=0;s.f=C::level(s.f+(h->f-s.f)*.1f);C::footing(s);}return true;}
 case PickUp:case Give:{
  Soul* h=find(s.patient);if(!h||h->carried!=2){s.patient=0;s.task=Idle;return true;}
  const bool down=s.task==Give;const float u=liftPhase(s,0);const float blend=u*u*(3-2*u);
  // The ground pose adds .55 m along the casualty's facing direction.
  // Place the body over the centre of the space checked by bedSpace.
  const V side=rightOf(s.f),rest=down?s.goal-side*.55f:s.lead;
  cradle(s);h->p=rest+(h->p-rest)*blend;h->carriedPose=blend;s.pace=0;
  if(simTick-s.since<78)return true;
  if(!down||!bedSpace(s.goal,side,&s)){
   s.task=Bear;s.since=simTick;s.near=false;return true;
  }
  if(h->doll){Dolls::drop(h->doll);h->doll=0;}
  h->loose=h->tumble=h->airTime=0;
  h->carried=0;h->floor=h->p.y;h->was=h->p;h->since=simTick;
  // Hand off to an idle medic in this scene, preserving active treatment.
  for(int i=0;i<C::count;i++){
   auto& m=C::souls[i];if(!m.unit||m.part!=Medic||m.scene!=k||m.patient||m.state!=C::Attend)continue;
   m.patient=h->key;m.goal=h->p;m.since=simTick;break;
  }
  s.patient=0;s.near=false;s.task=Idle;s.since=simTick;return true;
 }
 case Bear:{
  Soul* h=find(s.patient);if(!h||h->carried!=2){s.patient=0;s.task=Idle;return true;}
  if(!s.near){
   V at;const bool planned=r.placed&&layBy(k,at,&s);
   if(!planned){
    V away=C::level(s.p-c.p+V{.01f,0,0});at=s.p+away*3;
    for(int i=0;i<8;i++){
     V d=C::aim(i*.7854f);V p=s.p+d*3;
     if(dot(d,away)<-.1f||!freeAt(p,1.4f)||ab(p.y-s.p.y)>.4f||!bedSpace(p,rightOf(d),&s))continue;
     at=p;break;
    }
   }
   s.near=true;s.goal=at;s.trail=0;s.barredFrom=0;s.since=simTick;
  }
  const bool stop=go(s,s.goal,.62f,1.35f);cradle(s);
  if(!stop&&simTick-s.since<60*40)return true;
  V p=s.p+s.f*(.50f*s.look.tall);
  if(stop&&C::flat2(s.p-s.goal)<.8f&&freeAt(p,.65f)&&ab(p.y-s.p.y)<.18f&&bedSpace(p,rightOf(s.f),&s)){
   s.task=Give;s.goal=p;s.since=simTick;s.pace=0;
  }else{s.near=false;s.barredFrom=simTick;}
  return true;
 }
 default:return false;}
}
// Nothing to fetch just now: one holds the ladder, the rest look on.
static void byTheWay(Soul& s,int k,Call& c,Actors::State* a){
 auto& r=rescue[k];for(int i=0;i<r.ways;i++){auto& w=r.way[i];if(w.bad||s.turnNo!=1+i)continue;const V at=w.foot+w.out*.55f+rightOf(w.out)*(w.up&&w.high>.6f?.75f:2.2f);if(go(s,at,.6f,1.7f))stand(s,w.up&&w.high>.6f?C::Look:C::Point,w.sill);return;}
 const V d=C::level(c.p-a->p);if(go(s,a->p+d*(3.5f+1.4f*s.turnNo)+rightOf(d)*(4.f-1.6f*s.turnNo),1.f,1.8f))stand(s,s.part==Leader?((simTick/300+s.seed)%2?C::Point:C::Look):C::Look,c.p);
}
// ---- Those who came out of it alive -------------------------------------------------
static bool survivor(Soul& s){
 if(s.state!=C::Gaze&&s.state!=C::Stroll&&s.state!=C::Going&&s.state!=C::Leave&&s.state!=C::Cower)return false;
 int k=-1;for(int i=0;i<callsMost;i++)if(calls[i].on&&!calls[i].closing&&C::flat2(calls[i].p-s.p)<130*130)k=i;
 if(k<0||!s.saved){if(s.saved>1||simTick-s.since>60*120){s.saved=0;s.task=Idle;s.state=C::Leave;s.since=simTick;s.speed=1.2f;s.pose=C::Stand;C::carry(s);return true;}return false;}
 auto& r=rescue[k];s.state=C::Gaze;s.until=simTick+60*20;s.watch=0;s.fear=.3f;
 if(!r.placed){stand(s,C::Stand,calls[k].p);return true;}
 if(s.saved==1){int n=0;static bool used[callsMost][20];memset(used[k],0,sizeof used[k]);for(int i=0;i<C::count;i++){auto& o=C::souls[i];if(&o!=&s&&o.saved>1&&o.scene==k&&o.place_<20)used[k][o.place_]=true;}V p;while(n<20&&(used[k][n]||!cornerSpot(k,n,p)))++n;if(n>=20){s.saved=0;s.state=C::Leave;s.since=simTick;s.threat=calls[k].p;return true;}s.scene=B(k);s.place_=short(n);s.goal=p;s.saved=2;s.since=simTick;}
 if(s.saved==2){if(s.pose!=C::Stand){s.pose=C::Stand;C::carry(s);}if(go(s,s.goal,.5f,1.35f)){s.saved=3;s.since=simTick;}return true;}
 const V out=C::level(r.safe-ring[k].mid);const bool pair=s.place_%5==3||s.place_%5==4;stand(s,C::Stand,pair?s.p+rightOf(out)*(s.place_%5==3?5.f:-5.f):s.p-out*5.f+rightOf(out)*(C::rnd(s.seed)-.5f)*6);
 if(!s.foil&&simTick-s.since>60*28){for(auto& u:T::units)if(u.stage==T::Standing&&u.scene==k&&u.design==Cars06::Ambulance){s.foil=1;s.foilAt=simTick;s.look.kit|=F::bit(F::Foil);++r.given;break;}}
 return true;
}
static void handOut(Soul& to,Rescue& r){if(!to.foil){to.foil=1;to.foilAt=simTick;to.look.kit|=F::bit(F::Foil);++r.given;}}
// Round the edge of the panel, from its foot: up, across, down and back along the bottom.
static V cutPoint(int m,const Way& w,float u){
 const float a=.62f,b=1.72f,l=(2*a+b)*2,d=clamp(u,0,1)*l;float z,y;if(d<b){z=-a;y=d;}else if(d<b+2*a){z=-a+d-b;y=b;}else if(d<2*b+2*a){z=a;y=b-(d-b-2*a);}else{z=a-(d-2*b-2*a);y=0;}
 y+=w.local.y+.04f;z+=w.local.z;const float R=Flight::CabinRush::skin(m,z,0);return {(w.local.x<0?-1.f:1.f)*__builtin_sqrtf(mx(.04f,R*R-y*y)),y,z};
}
// How they look at it. True where it is something the crowd has no pose for.
static bool posed(const Soul& s,float t,float mixing,F::Stance& k,V& p,V& f,V& up,F::Kit& held,U& now){
 const bool woman=s.look.woman>.5f;const auto& r=rescue[s.scene&1];const Way* w=s.way?&r.way[(s.way-1)&1]:nullptr;
 auto arms=[&]{F::Stance a;if(Moves::take(Moves::liftCasualty.get(),1,woman,a))Moves::over(k,a,Moves::Arms,1);F::feel(k,F::Straining,t,s.seed,.8f);};
 if(s.task==PickUp||s.task==Give){
  const float u=liftPhase(s,mixing);now=36;
  k=F::stand(t,s.seed);Moves::play(k,Moves::liftCasualty.get(),u,woman);return true;
 }
 if(s.task==Up||s.task==DownLadder){if(!w)return false;now=20;if(w->high<=.6f){k=F::stand(t,s.seed);if(s.patient)arms();return true;}
  const V n=norm(w->out*w->dir.y-V{0,1,0}*dot(w->dir,w->out));f=-n;up=w->dir;k=F::stand(t,s.seed);Moves::play(k,Moves::climb.get(),s.high/.56f,woman);if(s.patient){F::reach(k,1,{.34f,1.18f,.10f},.4f,-1.f,.5f);}return true;}
 if(s.task==Sawing&&w){now=21;held|=F::bit(F::Saw);k=F::stand(t,s.seed);if(w->high>.6f){const V n=norm(w->out*w->dir.y-V{0,1,0}*dot(w->dir,w->out));f=-n;up=norm(w->dir+V{0,.6f,0});F::Stance a=k;Moves::play(k,Moves::climb.get(),s.high/.56f,woman);Moves::play(a,Moves::saw.get(),t/1.5f,woman);Moves::over(k,a,Moves::Arms,1);}else Moves::play(k,Moves::saw.get(),t/1.5f,woman);return true;}
 if(s.task==Lifting){now=22;k=F::stand(t,s.seed);Moves::play(k,Moves::treat.get(),t/5.2f,woman);return true;}
 if(s.task==Within||s.task==Without||s.task==Bear||s.task==Fetch){now=23+(s.pace>.1f);k=s.pace>.1f?F::walk(s.stride,s.pace/s.look.tall,1.f,s.seed,woman,s.look.belly):F::stand(t,s.seed);if(s.patient)arms();else if(s.task==Fetch&&s.near)for(int j=0;j<2;j++)F::reach(k,j,j?V{.22f,1.50f,.16f}:V{.10f,1.46f,-.10f},.7f,.5f,1.f);return true;}
 // An arm round their back, a hand on theirs.
 if(s.task==Beside){now=29+(s.pace>.1f);k=s.pace>.1f?F::walk(s.stride,s.pace/s.look.tall,1.f,s.seed,woman,s.look.belly):F::stand(t,s.seed);F::reach(k,0,{.16f,1.30f,-.42f},.5f,.1f,1.f);F::reach(k,1,{.30f,1.12f,.02f},.6f,-.4f,1.f);k.cock=-.12f;k.nod=.08f;return true;}
 if(s.task==Raise&&w){now=25;const float u=mn(1,(simTick-s.since+mixing)/100.f);k=F::stand(t,s.seed);for(int j=0;j<2;j++)F::reach(k,j,{.40f,1.15f+.45f*u,.17f},.4f,.4f,1.f);k.lean=.22f-.12f*u;F::feel(k,F::Straining,t,s.seed);return true;}
 if(s.unit&&s.pose==C::Kneel&&s.state==C::Attend&&s.pace<.1f&&s.part!=Bearer&&s.part!=Mate){now=22;k=F::stand(t,s.seed);Moves::play(k,Moves::treat.get(),(t+s.seed%5)/5.2f,woman);return true;}
 if(s.saved>=3&&s.state==C::Gaze&&s.pace<.1f){
  const float a=t+float(s.seed%53),cold=.007f*sinf(a*37)*F::ramp(-.3f,.5f,sinf(a*.7f));const bool pair=s.place_%5>=3;k=F::stand(t,s.seed);
  if(pair){ // holding on to whoever is next to them
   bool two=false;for(int i=0;i<C::count&&!two;i++){auto& o=C::souls[i];two=&o!=&s&&o.saved==3&&o.scene==s.scene&&(o.place_^s.place_)<8&&o.place_/5==s.place_/5&&o.place_%5==(s.place_%5==3?4:3);}
   if(two){const V side=rightOf(C::level(r.safe-ring[s.scene&1].mid+V{.01f,0,0}));p+=side*(s.place_%5==3?.43f:-.43f);now=26;for(int j=0;j<2;j++)F::reach(k,j,{.33f,(s.place_%5==3)==bool(j)?1.44f:1.24f,j?.05f:.12f},.8f,.2f,.5f);k.lean=.10f;k.nod=.32f;k.cock=s.place_%5==3?.22f:-.22f;k.sway=.02f*sinf(a*.9f);F::feel(k,F::Sad,t,s.seed);k.lids=.85f;return true;}}
  if(s.foil&&!pair&&simTick-s.foilAt>100){now=27;const float hip=.165f;for(int j=0;j<2;j++){F::leg(k,j,.40f+.05f*(int((s.seed>>j)&1)),F::ankleHigh,hip,0);k.splay[j]=.07f;F::reach(k,j,{.25f,1.17f+cold,.03f},.5f,.8f,.9f);}k.sink=F::hipHigh-hip;k.lean=.30f+cold*2;k.nod=.20f+.06f*sinf(a*.3f);k.shrug[0]=k.shrug[1]=.22f;}
  else{now=28;for(int j=0;j<2;j++)F::reach(k,j,{.21f,1.22f+cold,.02f},.45f,.8f,.8f);k.lean=.10f+cold*2;k.nod=.16f;k.shrug[0]=k.shrug[1]=.20f;}
  // Smoke on the chest: a cough now and then into a fist.
  const float cough=F::beat(a*.043f+(s.seed%7)*.1f,.3f,.02f,.08f,.03f);if(cough>0){const float h=mx(0,sinf(a*15));F::reach(k,1,{.13f,1.52f,.02f},.5f,.8f,1.4f);k.lean+=.14f*h*cough;k.nod+=.16f*h*cough;}
  F::feel(k,s.seed&1?F::Sad:F::Scared,t,s.seed,.8f);k.lids=mx(k.lids,.25f);return true;}
 return false;
}
static void ladder(V foot,V f,V dir,float total){static const U colour[F::room]={0,0,0,0,0,0xb7bcc2,0xc9cdd2};const int n=mx(1,int(total/1.95f+.98f));for(int i=0;i<n;i++)F::addObject(F::Ladder,foot+dir*mn(i*1.95f,mx(0,total-1.95f)),f,dir,colour);}
static void drawRescue(float mixing){
 for(int k=0;k<callsMost;k++){auto& r=rescue[k];if(!calls[k].on||!r.l)continue;
  for(int i=0;i<r.ways;i++){auto& w=r.way[i];if(w.bad||C::away(w.foot)>170)continue;const bool raising=!w.up&&w.raised;
   if(w.high>.6f&&(w.up||raising)){const float u=raising?clamp((simTick-w.raised+mixing)/100.f,0,1):1,e=u*u*(3-2*u);const V dir=norm(w.out*(1-e)+w.dir*mx(.03f,e));const V side=rightOf(w.out),f=norm(cross(dir,side));ladder(w.foot,f,dir,w.tall+(w.open?.9f:.05f));}
   if(w.open||w.cut<=0)continue;const auto& part=r.l->part[w.part];const int all=72,n=int(w.cut*all);V last=worldOf(part,cutPoint(r.l->model,w,0));
   for(int j=1;j<=n;j++){const V q=worldOf(part,cutPoint(r.l->model,w,float(j)/all));Flight::CrashFX::strut(last+w.out*.012f,q+w.out*.012f,.011f,j>n-5?0xffa030:0x0c0c0d,j>n-5?4:3);last=q;}}
 }
 for(int i=0;i<C::count;i++){auto& s=C::souls[i];if(s.part==Gone||C::away(s.p)>150)continue;const V p=s.was+(s.p-s.was)*mixing;
  if(s.task==Fetch&&s.near&&s.way){const float l=mx(1.95f,rescue[s.scene&1].way[(s.way-1)&1].tall*.5f);const V rr=rightOf(s.f);ladder(p+V{0,1.47f,0}+rr*.21f-s.f*(l*.45f),V{0,1,0},s.f,l);}
  if(s.sheet&&s.state==C::Down){static const U white[F::room]={0,0,0,0,0,0xe9ebee};const V d=p-camera.eye;if(inView(d,1.6f,dot(d,d)))F::addObject(F::Sheet,p-(s.carried?V{}:s.f*.30f)+V{0,s.carried?.10f:.015f,0},s.f,{0,1,0},white);}}
}
// ---- Every tick ----------------------------------------------------------------------
static void tendRescue(){
 for(int k=0;k<callsMost;k++){auto& c=calls[k];auto& r=rescue[k];if(!c.on){if(r.a||r.ways||r.placed)r={};continue;}
  if((simTick+k*13)%45==0){if(opt("--map-scene")&&(simTick+k*13)%450==0){logline("RESCUE? a %d l %d rest %.1f loads %d wreck %.0fm",r.a!=nullptr,r.l!=nullptr,r.l?r.l->rest:0.f,Aboard::load?int(Aboard::load[0].of!=nullptr)+int(Aboard::load[1].of!=nullptr):-1,r.a?len(r.a->p-c.p):-1.f);for(int i=0;i<Aboard::loads;i++)if(Aboard::load[i].of)logline("RESCUE?  load %d model %d crashed %d at %.0f",i,Aboard::load[i].model,Aboard::load[i].of->crashed,len(Aboard::load[i].of->p-c.p));}
   if(!r.a||!r.a->exists){r.a=wreckNear(c.p,70);r.ways=0;}r.l=r.a?Aboard::of(*r.a):nullptr;
   if(r.l&&!r.judged&&r.l->rest>3){r.judged=true;int hurt=0,all=r.l->n+r.l->crew,left_=0;for(int i=0;i<all;i++){hurt+=r.l->r[i].how!=Aboard::Nobody&&r.l->r[i].hurt;left_+=r.l->r[i].how!=Aboard::Nobody&&!r.l->r[i].hurt;}r.mild=left_+Aboard::gotOut>mx(2,all/12);logline("RESCUE call %d: %d aboard, %d down inside, %s",k,all,hurt,r.mild?"some still breathe":"nobody survived");}
   bool crews=false;V from=c.centre;for(auto& u:T::units)if(u.stage==T::Standing&&u.scene==k&&u.design==Cars06::FireEngine)if(auto* a=carOf(u)){crews=true;from=a->p;}
   if(crews&&r.judged&&r.l){for(int i=0;i<r.ways;i++)if(r.way[i].bad&&!onWay(k,i,Fetch,DownLadder)){r.way[i]=r.way[--r.ways];for(int j=0;j<C::count;j++)if(C::souls[j].scene==k&&C::souls[j].way==r.ways+1&&C::souls[j].task)C::souls[j].way=B(i+1);break;}
    if((r.ways<2||(r.askedAt&&simTick-r.askedAt<120))&&r.bads<6&&simTick-c.born<60*300){memset(refused,0,sizeof refused);lookForWays(r,from);if(!r.ways&&opt("--map-scene")){auto& p_=r.l->part[0];logline("RESCUE no way in: known %d up %.2f, flat %d ground %d high %d foot %d body %d hull %d column %d hull %d",p_.known,p_.q.y.y,refused[0],refused[1],refused[2],refused[3],refused[4],refused[5],refused[6],refused[7]);}}}
   if(!r.placed)findCorner(k);}
  // Sparks where the disc bites.
  for(int i=0;i<r.ways;i++){auto& w=r.way[i];if(w.open||w.cut<=0||!r.l)continue;bool on=false;for(int j=0;j<C::count;j++)on|=C::souls[j].task==Sawing&&C::souls[j].scene==k&&C::souls[j].way==i+1&&simTick-C::souls[j].since>50;if(!on)continue;const V at=worldOf(r.l->part[w.part],cutPoint(r.l->model,w,w.cut));
   if(simTick%3==0)puff({at+w.out*.03f,.05f,0xffc861u,PuffVisualOnly|PuffSpark|4u,w.out*2.2f+V{0,-1.5f-C::rnd(simTick)*2,0}+rightOf(w.out)*((C::rnd(simTick+5)-.5f)*2.4f)});if(simTick%16==0)Audio::cue(Audio::Scrape,at,.34f);}
 }
}
