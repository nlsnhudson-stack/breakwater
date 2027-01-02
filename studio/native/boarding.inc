// Getting on and off the jets at a Studio map's terminal. A jet stops at its stand,
// a flight of steps drives up to the door, some get off and walk in, and then whoever
// heads the nearest gate queue is let out every couple of seconds, so that they cross
// the apron one behind another, climb the steps and go in. The queue moves up behind
// them and people get up from their seats to join it. The steps back away before the
// jet leaves, and it waits for them. Nothing here looks anybody up unless the player
// is at the airport.
namespace Boarding {
using namespace Crowd;namespace A=Flight;namespace L=A::Airline;
constexpr int jets=4,caller=79;enum Leg {ToSteps,Line,Up,In,Down,Away};
struct Steps {
 bool known,docked;float from,till;V top,out,side;float drop,run; // when it stands there; where the door is, and which way the steps go down
 float at;int gate,off,on,quota;U next,join,joins,joinAt;V turn;int ticket;
};
static Steps steps[jets];static bool ready;static int boarded,landed_;
static constexpr float parked=20.f,wide=.62f; // how far back they stand when no jet is in
static void reset(){ready=false;memset((void*)steps,0,sizeof steps);for(auto& s:A::stairAt)s.set=false;for(auto& b:A::stairBusy)b=false;boarded=landed_=0;}
static bool own(int i){return A::doorway[L::live.jets[i].model].kind==1;} // a small jet folds its own steps down
// The time a jet stands still, and where its door is meanwhile, from its own timetable.
static void plan(int i){
 auto& s=steps[i];s={};s.at=1;s.gate=-1;auto& a=L::live.jets[i];auto& d=A::doorway[a.model];if(!d.kind)return;
 float from=-1,till=-1;V p={};for(float t=277;t<L::holdLine-1;t+=1){const V q=L::path(i,t),n=L::path(i,t+1);if(flat2(n-q)<.0004f){if(from<0){from=t;p=q;}till=t;}else if(from>=0)break;}
 if(from<0||till-from<60)return;
 V way_=p-L::path(i,from-7);if(flat2(way_)<.5f)return;way_=level(way_);const float yaw=atan2f(way_.x,-way_.z);auto q=A::basis(yaw,0,0);
 s.known=true;s.from=from+1;s.till=till;s.drop=A::doorDrop(a.model);s.run=d.run;s.out=level(q.rotate({-1,0,0}));s.side=V{-s.out.z,0,s.out.x};s.top=p+V{0,A::fleet[a.model].spec.height,0}+q.rotate({-d.edge,d.sill,d.z});
}
static V along(const Steps& s,float o){return s.top+s.out*o-V{0,s.drop*clamp(o/s.run,0,1),0};}
static V foot(const Steps& s){return along(s,s.run);}
static bool standing(int i){auto& r=L::live.route[i];auto& a=L::live.jets[i];auto& s=steps[i];return s.known&&a.exists&&!r.released&&!a.crashed&&!r.duration&&r.phase>s.from&&r.phase<s.till&&len(a.v)<.06f;}
// One that the player has taken over, or left there, keeps its steps until it moves.
static bool kept(int i){if(steps[i].at>.01f)return false;const auto& t=A::stairAt[i];for(int k=0;k<2;k++)if(auto* a=A::aboard(k))if(A::atStairs(*a,t))return true;for(int k=0;k<A::book.count;k++)if(A::atStairs(A::book.retired[k],t))return true;return A::plane.exists&&A::atStairs(A::plane,t);}
static int climbing(int i,bool down){int n=0;for(int j=0;j<count;j++){auto& q=souls[j];if(q.part==caller&&q.helped==i&&q.state==Board)n+=down?q.held==Down:q.held==Up||q.held==In;}return n;}
static bool queues(int k){return k>=0&&places[k].pose==Queue;}
// Places are laid so that everybody faces the one in front.
static int ahead(int k){const V p=places[k].p,f=aim(places[k].dir*(6.2831853f/256));int best=-1;float d=1.85f*1.85f;near(p,2,[&](int j){if(j==k||!queues(j)||ab(places[j].p.y-p.y)>.5f)return;const V q=places[j].p-p;const float l=flat2(q);if(l<d&&dot(level(q),f)>.6f){d=l;best=j;}});return best;}
// A few steps over open floor, between the benches.
static bool open_(V a,V b){const V d=b-a;const int n=1+int(len(d)/.28f);for(int i=1;i<n;i++)if(!body(a+d*(float(i)/n)))return false;return true;}
static bool held(int k){for(int i=0;i<count;i++)if(souls[i].post==k)return true;return false;}
static int gateFor(const Steps& s){const V p=foot(s);int best=-1;float d=78*78;near(p,78,[&](int j){if(!queues(j)||ab(places[j].p.y-p.y)>1.2f)return;const float l=flat2(places[j].p-p);if(l<d&&ahead(j)<0){d=l;best=j;}});return best;}
// In the queue: up to the next place once it is free, a step at a time.
static void queue(Soul& s){
 if(s.post<0)return;auto& a=places[s.post];V d=a.p-s.p;d.y=0;const float l=len(d);
 if(l>.04f){const V f=level(d);s.pace+=clamp(mn(.75f,.18f+l*1.6f)-s.pace,-.05f,.03f);const float go=mn(l,s.pace/60);s.p+=f*go;s.stride+=F::stride(go,s.pace,s.look.tall);s.f=level(s.f+(f-s.f)*.12f);return;}
 s.pace=mx(0,s.pace-.05f);const V f=aim(a.dir*(6.2831853f/256));s.f=level(s.f+(f-s.f)*.08f);
 if((simTick+s.seed)%23)return;const int k=ahead(s.post);if(k<0||held(k))return;s.post=k;s.key=places[k].key;
}
static void letOut(Soul& s,int i){auto& t=steps[i];s.state=Board;s.part=caller;s.helped=i;s.held=ToSteps;s.patient=U(++t.ticket);s.post=-1;s.key=(Phys::mix(s.key+U(simTick)*7u)&0x1fffffffu)|0x20000000u;s.pose=Stand;carry(s);s.since=simTick;s.trail=0;s.ask=0;s.askedAt=0;s.stuck=false;s.speed=1.12f+.12f*rnd(s.seed+4);s.goal=foot(t)+t.out*1.5f;Paths::want(s,s.goal);++t.on;}
static void board(Soul& s){
 const int i=s.helped;if(U(i)>=U(jets)){s.part=0;s.state=Leave;s.since=simTick;return;}auto& t=steps[i];const bool open=t.at<.01f&&A::doorOpen(L::live.jets[i])&&standing(i);
 if(s.held==Up||s.held==In||s.held==Down){ // on the steps: along them and nowhere else
  s.alert=0;const float way_=s.held==Down?1.f:-1.f;V f=t.out*way_;float o=dot(s.p-t.top,t.out),want=.58f;
  for(int j=0;j<count;j++){auto& q=souls[j];if(&q==&s||q.part!=caller||q.helped!=i||q.state!=Board||q.held!=s.held)continue;const float gap=(dot(q.p-t.top,t.out)-o)*way_;if(gap>0&&gap<.72f)want=mn(want,mx(0,(gap-.48f)*2.4f));}
  s.pace+=clamp(want-s.pace,-.06f,.03f);o+=way_*s.pace/60;const float aside=dot(s.p-t.top,t.side)*.94f;s.p=along(t,o)+t.side*aside;s.floor=s.p.y;s.f=level(s.f+(f-s.f)*.12f);s.stride+=F::stride(s.pace/60*1.15f,s.pace,s.look.tall);
  if(s.held!=Down&&o<-.85f){s.part=99;s.state=Leave;++boarded;}
  if(s.held==Down&&o>t.run+.45f){s.held=Away;s.since=simTick;s.goal=t.gate>=0?places[t.gate].p-aim(places[t.gate].dir*(6.2831853f/256))*1.3f+t.side*1.1f:foot(t)+t.out*40.f;Paths::want(s,s.goal);++landed_;}
  return;
 }
 if(s.held!=Away&&!open){s.held=Away;s.since=simTick;if(t.gate>=0)s.goal=places[t.gate].p-aim(places[t.gate].dir*(6.2831853f/256))*1.5f;Paths::want(s,s.goal);}
 V d=s.goal-s.p;d.y=0;const float l=len(d);
 if(s.held==ToSteps&&l<.45f){s.held=Line;}
 if(s.held==Away&&(l<1.1f||simTick-s.since>60*75)){s.part=0;s.held=0;s.helped=-1;s.open=outdoors(s.p);s.threat=s.p-s.f*40;toStreet(s);return;}
 // Nobody pushes in: whoever was let out first goes first.
 bool wait=false;if(s.held!=Away)for(int j=0;j<count;j++){auto& q=souls[j];if(q.part!=caller||q.helped!=i||q.state!=Board||&q==&s||q.held==Away||q.held==Down||q.patient>=s.patient)continue;const V e=q.p-s.p;if(flat2(e)<1.05f*1.05f&&ab(e.y)<1.2f)wait=true;}
 if(s.held==Line){if(!wait&&!climbing(i,true)){V e=foot(t)+t.out*.2f-s.p;e.y=0;if(flat2(e)<.3f*.3f){s.held=Up;return;}s.f=level(s.f+(level(e)-s.f)*.12f);s.pace+=clamp(.7f-s.pace,-.05f,.03f);s.p+=level(e)*(s.pace/60);s.stride+=F::stride(s.pace/60,s.pace,s.look.tall);footing(s);}
  else{s.pace=mx(0,s.pace-.06f);s.f=level(s.f+(-t.out-s.f)*.06f);footing(s);}return;}
 if(wait||(s.ask&&!s.trail)){s.pace=mx(0,s.pace-.05f);footing(s);return;}
 if(!steer(s,Paths::along(s,s.goal),s.speed,&s.goal)&&!s.ask&&simTick-s.since>60*50){s.part=0;s.held=0;s.open=outdoors(s.p);toStreet(s);return;}
 footing(s);
}
static void alight(int i){
 auto& t=steps[i];if(count>=most-30)return;const U h=Phys::mix(U(i)*977u+U(simTick)*13u);V p=along(t,-.75f);const float r=rnd(h+1);Soul* s=born(p,t.out,(h&0x1fffffffu)|0x20000000u,r<.24f?F::Smartly:F::Civilian);if(!s)return;
 s->state=Board;s->part=caller;s->helped=i;s->held=Down;s->open=1;s->since=simTick;s->speed=1.15f+.25f*rnd(s->seed+4);s->bag=B(rnd(h+5)<.62f?1:2);if(s->bag==2)s->look.kit|=F::bit(F::Rucksack);++t.off;
}
// Steps in somebody's way push them aside, except at the foot, where they can be climbed.
static void solid(User& u,const Steps& t){
 if(u.mode!=1||A::aboard(&u==&guest))return;const float back=t.at*parked;const V p=u.eye-t.top;const float o=dot(p,t.out)-back,a=dot(p,t.side),y=u.eye.y-1.7f;const V f=foot(t);if(o<-.4f||o>t.run+.35f||ab(a)>wide+.55f||y>f.y+t.drop+.3f||y<f.y-.8f)return;
 if(t.at<.01f&&o>t.run-.62f&&ab(a)<wide-.1f)return;const float aside=wide+.55f-ab(a),end=t.run+.35f-o;if(end<aside)u.eye+=t.out*end;else u.eye+=t.side*((a<0?-1.f:1.f)*aside);
}
static void tick(int i){
 auto& t=steps[i];if(!t.known)return;auto& a=L::live.jets[i];const V f=foot(t);const float d=away(f);const bool first=U(simTick)<fresh,here=standing(i);const float left=here?t.till-float(L::live.route[i].phase):0;
 auto& mark_=A::stairAt[i];const bool keep=kept(i);
 if(d>240&&!keep){t.at=1;t.docked=false;mark_.set=false;A::stairBusy[i]=false;if(here&&a.door){a.door=0;a.swing=0;}t.quota=0;return;}
 const bool mine=own(i);
 if(here&&!t.quota){ // just in, or the player just here
  auto& w=A::doorway[a.model];t.top=a.p+a.orient().rotate({-w.edge,w.sill,w.z});const float g=groundY(t.top+t.out*(t.run+1)+V{0,.2f,0},t.top.y+3);if(g>-900)t.drop=t.top.y-g;
  t.gate=gateFor(t);const bool small_=A::chairs[a.model].n<20;t.quota=small_?4:60;t.off=small_?0:3;t.on=0;t.next=simTick+60;t.join=simTick;if(first&&left>40){t.at=0;a.door=1;a.swing=1;t.off=9;}
 }
 if(!here)t.quota=0;
 const int onSteps=climbing(i,false)+climbing(i,true);
 const bool want=(here&&left>20)||keep||onSteps;
 if(mine){t.at=0;}else{
  if(want&&t.at>0)t.at=mx(0,t.at-(1/60.f)/14*F::ramp(-.02f,.12f,t.at)-.00002f);
  else if(!want&&t.at<1&&a.swing<=0)t.at=mn(1,t.at+(1/60.f)/14*F::ramp(-.02f,.10f,t.at)+.00002f);
 }
 if(want&&t.at<.004f)t.at=0;const bool down=t.at<=0;if(down!=t.docked){t.docked=down;if(!mine)SoundScene::tap(6,f,.5f,.8f);}
 mark_={t.top,down&&!mine};A::stairBusy[i]=here&&left<2.5f&&(t.at<.72f&&!mine||a.door||a.swing>0);
 if(!here)return;
 const int open=down&&(left>17||onSteps);if(a.door!=open){a.door=open;SoundScene::tap(open?6:5,t.top,.6f,.85f);}
 A::doorTick(a,1/60.f);
 if(!A::doorOpen(a)||a.swing<.97f)return;
 if(U(simTick)>=t.next){
  if(t.off<9&&left>70&&!climbing(i,false)){t.next=simTick+110+U(60*rnd(U(simTick)));alight(i);if(t.off>=9)t.next=simTick+60*5;}
  else if(t.on<t.quota&&t.gate>=0){t.next=simTick+140+U(50*rnd(U(simTick)+3));const float walk=len(places[t.gate].p-f)*1.25f/1.1f+14;
   if(left>walk+20)for(int j=0;j<count;j++){auto& s=souls[j];if(s.post!=t.gate||s.state!=AtPost||s.pose!=Queue||flat2(s.p-places[t.gate].p)>.1f*.1f||simTick-s.since<60)continue;letOut(s,i);break;}}
 }
 if(t.joins&&t.turn.y)for(int j=0;j<count;j++){auto& s=souls[j];if(s.key==t.joins&&s.state==Going&&flat2(s.p-t.turn)<.7f*.7f){s.goal=places[s.post].p;t.turn={};break;}}
 // Whoever cannot get to the place they set out for gives it up.
 if(t.joins&&simTick-t.joinAt>60*16){for(int j=0;j<count;j++)if(souls[j].key==t.joins&&souls[j].state!=AtPost&&queues(souls[j].post))linger(souls[j],souls[j].p+souls[j].f);t.joins=0;}
 // Somebody sitting nearby sees the queue move, and joins the end of it.
 if(t.gate>=0&&left>60&&!t.joins&&simTick-t.join>170){t.join=simTick;const V g=places[t.gate].p;int end=-1;float best=0; // the very back of it: the front is between barriers
  near(g,8,[&](int k){if(!queues(k)||ab(places[k].p.y-g.y)>.6f)return;const float l=flat2(places[k].p-g);if(l<best)return;bool followed=false;near(places[k].p,2,[&](int m){followed|=m!=k&&queues(m)&&ahead(m)==k;});if(!followed){best=l;end=k;}});if(end>=0&&held(end))end=-1;
  if(end>=0){int who=-1;float l=17*17;V turn={};const V to=places[end].p;for(int j=0;j<count;j++){auto& s=souls[j];if(s.state!=AtPost||s.pose!=Sit||s.resident||s.job==F::Child||simTick-s.since<60*6)continue;V up=s.p+level(s.f)*.60f;const float y=under(up,.5f);up.y=y;if(y<-900||ab(y-s.p.y)>.1f||!body(up))continue;const float q=flat2(s.p-places[end].p);if(q>=l||ab(s.p.y-g.y)>=1)continue;const V one={to.x,up.y,up.z},two={up.x,up.y,to.z};if(open_(up,to))turn={};else if(body(one)&&open_(up,one)&&open_(one,to))turn=one;else if(body(two)&&open_(up,two)&&open_(two,to))turn=two;else continue;l=q;who=j;}
   if(who>=0){auto& s=souls[who];const V was=s.p;s.p+=level(s.f)*.60f;s.slip+=was-s.p;s.was=s.p;s.pose=Stand;carry(s);t.joins=s.key=places[end].key;t.joinAt=simTick;s.post=end;t.turn=turn;s.goal=turn.y?turn:to;s.state=Going;s.since=simTick;s.speed=1.1f;s.trail=0;s.barredFrom=0;s.askedAt=0;}}}
}
static void step(){
 if(!mapMode||!World::air.jets)return;if(!ready){reset();ready=true;for(int i=0;i<jets;i++)if(L::flies(i)&&!L::passes(i))plan(i);}
 if(!placeN)return;for(int i=0;i<jets;i++){tick(i);if(steps[i].known&&!own(i)&&away(foot(steps[i]))<40)for(int k=0;k<1+int(split);k++)solid(k?guest:user,steps[i]);}
}
// ---- How it looks ------------------------------------------------------------------
static void beam(V a,V b,float w,float h,U c,U mat=4){const V d=b-a;const float l=len(d);if(l<.01f)return;::emit({(a+b)*.5f,{l*.5f,h,w},c,mat,atan2f(-d.z,d.x),atan2f(d.y,__builtin_sqrtf(d.x*d.x+d.z*d.z))});}
static void flight_(const Steps& t){
 const V o=t.top+t.out*(t.at*parked),f=t.out,r=t.side,up={0,1,0};const V mid=o+f*(t.run*.5f)-up*(t.drop*.5f),e=mid-camera.eye;const float far=dot(e,e);if(far>420*420||!inView(e,5,far))return;
 constexpr U white_=0xe9ebea,steel_=0x9aa4aa,dark=0x23282b,stripe=0xe0a81f;const float yaw=atan2f(-f.z,f.x);const V b=o-up*t.drop;
 const int n=mx(6,int(t.drop/.19f+.5f));const bool close=far<120*120;
 if(close)for(int i=0;i<n;i++){const float u=(i+.5f)/n;::emit({o+f*(t.run*u)-up*(t.drop*(i+1.f)/n-t.drop/n*.5f+.03f),{t.run/n*.56f,.025f,wide},steel_,4,yaw,0});if(i%4==0)::emit({o+f*(t.run*(i+1.f)/n+.01f)-up*(t.drop*(i+1.f)/n-t.drop/n*.5f+.028f),{.018f,.028f,wide},stripe,4,yaw,0});}
 else beam(o-up*.1f,o+f*t.run-up*(t.drop+.1f),wide,.05f,steel_);
 ::emit({o-f*.06f-up*.06f,{.16f,.04f,wide+.04f},steel_,4,yaw,0});::emit({o-f*.20f-up*.05f,{.05f,.07f,wide+.04f},dark,2,yaw,0}); // the lip and its rubber
 for(int s=-1;s<2;s+=2){const V q=r*(s*(wide+.05f));
  beam(o+q-up*.16f,o+q+f*t.run-up*(t.drop+.02f),.035f,.13f,white_);for(float h=.55f;h<1.1f;h+=.45f)beam(o+q+up*h,o+q+f*t.run-up*(t.drop-h),.022f,.022f,h>.9f?stripe:steel_);
  if(close)for(int i=0;i<5;i++){const float u=i/4.f;const V p=o+q+f*(t.run*u)-up*(t.drop*u);beam(p-up*.1f,p+up*1.0f,.02f,.02f,steel_);}
  for(int k=0;k<2;k++){const float u=k?.62f:.12f;const V p=o+q*.86f+f*(t.run*u);beam(p-up*(t.drop*u+.15f),p-up*(t.drop-.42f),.045f,.045f,steel_);}
  for(int w=0;w<2;w++){const float u=w?.84f:.16f;const V p=b+r*(s*(wide-.02f))+f*(t.run*u)+up*.27f;for(int k=0;k<3;k++)::emit({p,{.235f,.135f,.10f},dark,2,yaw,k*1.0471976f+t.at*parked/.27f});if(close)::emit({p+r*(s*.09f),{.11f,.11f,.03f},steel_,4,yaw,t.at*parked/.27f});}}
 ::emit({b+f*(t.run*.52f)+up*.44f,{t.run*.50f,.11f,wide*.80f},white_,4,yaw,0});::emit({b+f*(t.run*.52f)+up*.36f,{t.run*.505f,.03f,wide*.82f},stripe,4,yaw,0});
 if(t.at>0&&t.at<1&&(simTick/18)&1)::emit({o+f*(t.run+.02f)-up*(t.drop-1.08f)+r*wide,{.05f,.06f,.05f},0xffa21a,32775,yaw,0}); // the lamp flashes while it moves
}
static void suitcase(const Soul& s,V p,V f,bool sits,float pace){
 const V e=p-camera.eye;const float far=dot(e,e);if(far>70*70||s.state>=Fall&&s.state!=Board||s.state==Flee||s.state==Startled||s.state==Cower)return;
 static const U shade[]={0x24303a,0x7c2530,0x2f4a72,0x3d4145,0xb9bcc0,0x4b6b58,0x8a5f9a,0xc98a2a};U colour[F::room]={};colour[F::Prop]=shade[s.seed%8];colour[F::Trim]=0x9aa2a7;colour[F::White]=0x171a1c;colour[F::Sole]=0x171a1c;
 const V r={-f.z,0,f.x};const float w=F::ramp(.02f,.55f,pace);
 V at=p+(f*.12f+r*.40f)*(1-w)+(r*.235f-f*.70f)*w;if(sits)at=p+f*.50f+r*.29f;const float tip=.72f*w;
 if(s.state==Board&&s.part==caller&&s.held>=Up&&s.held<=Down&&U(s.helped)<U(jets)){auto& t=steps[s.helped];at.y=along(t,dot(at-t.top,t.out)).y+.02f;}
 F::addObject(F::Suitcase,at,level(f),norm(V{f.x*sinf(tip),cosf(tip),f.z*sinf(tip)}),colour);
}
static void draw(){if(!mapMode||!ready)return;for(int i=0;i<jets;i++)if(steps[i].known&&!own(i))flight_(steps[i]);}
}
