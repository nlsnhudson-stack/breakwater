// Horses: the ones in the fields, and the one under a player. They graze, look up,
// doze and shy away from trouble; anybody can get on. Ridden, they walk, trot and
// gallop, jump, and never go through anything. The fire button is a headbutt, which
// knocks a hole for horse and rider and no more. Poses are in horse_pose.inc.
namespace Horse {
namespace P=HorsePose;namespace F=Figures;namespace C=Crowd;using P::State;
constexpr int most=HorseModel::most;constexpr float gravity_=15.5f;
struct Nag {State s;V home,was;float homeYaw;U coat,seed,next;B mode,rider;bool tack,known,spare;float want,heading,mounting,trotAfter,stuck;V side;V at[HorseModel::bones],old[HorseModel::bones];F::Axes turn[HorseModel::bones],oldTurn[HorseModel::bones];bool posed;};
enum Mode:B {Graze,Look,Stroll,Flee,Ridden,Left};
static Nag nag[most];static int count;static int on[2]={-1,-1};static bool latch[2],found,pressedLast[2];static V eyeWas[2];
static float buttAt[2];static int butts,holes,drawn; // for the checks
constexpr float mountLong=1.3f; // foot in the stirrup, up, and a leg over
static bool riding(int who){return mapMode&&on[who]>=0;}
// The field animals of the map were blocks. Each one's place is taken by a live horse.
static void find(){
 if(found)return;found=true;count=0;if(!HorseModel::build())return;
 for(U i=0;i<World::head.places&&count<most-4;i++){
  const auto& a=World::places[i];if(!World::horsePart(a.part))continue;const U turn=a.owner>>30;auto& h=nag[count++];h={};h.seed=Phys::mix(i*977u+13u);h.home=streetOrigin+a.p;h.homeYaw=turn*-1.5707963f+(Phys::noise(h.seed+2)-.5f)*1.6f;
  h.coat=World::horsePart(a.part)-1u;if(h.seed%5==0)h.coat=5;else if(h.seed%7==0)h.coat=6;h.tack=false;h.s.p=h.home;h.s.yaw=h.homeYaw;
 }
 logline("HORSES fields=%d",count);
}
static void reset(){on[0]=on[1]=-1;latch[0]=latch[1]=false;int n=0;for(int i=0;i<count;i++)if(!nag[i].spare){auto& h=nag[n++]=nag[i];h.known=false;h.rider=0;h.mode=Graze;h.posed=false;h.s={};h.s.p=h.home;h.s.yaw=h.homeYaw;h.next=0;h.want=0;}count=n;}
// ---- What it can and cannot walk into ------------------------------------------------
static float groundAt(V p,float up=.56f,float down=1.9f){const U m=user.mode;user.mode=1;const float y=footing(p+V{0,up,0},up+down);user.mode=m;return y;}
static bool hits(V p,float yaw,V from,bool air,bool rider,int k){
 const V f=P::flat(yaw);static const float xs[]={.66f,.05f,-.60f,1.10f,.02f};if(k==4&&!rider)return false;const float low=air?.34f:.50f;
 const V c=k<3?V{0,(low+1.50f)*.5f,0}:k==3?V{0,1.62f,0}:V{0,2.0f,0},half=k<3?V{.29f,(1.50f-low)*.5f,.29f}:k==3?V{.15f,.30f,.15f}:V{.25f,.50f,.25f};const V at=p+f*xs[k]+c;
 if(blocked(at,half))return true;const V move=p-from;if(len(move)<1e-5f)return false;const V keep=user.eye;user.eye=at-move;const bool car=motorContact(at,half,false);user.eye=keep;return car;
}
static U touching(V p,float yaw,V from,bool air,bool rider){U r=0;for(int k=0;k<5;k++)if(hits(p,yaw,from,air,rider,k))r|=1u<<k;return r;}
// Heights under the fore and hind feet. Nothing when there is nowhere to stand.
struct Under {float y,slope;bool sheer,wet;};
static Under under(V p,float yaw,float up=.56f){
 const V f=P::flat(yaw);const float a=groundAt(p+f*.46f,up),b=groundAt(p-f*.62f,up);Under u{};u.sheer=ab(a-b)>.95f;const float lo=mn(a,b),hi=mx(a,b);
 if(u.sheer){u.y=hi;u.slope=0;if(hi<-900)u.y=-1000;}else{u.slope=clamp((a-b)/1.08f,-.62f,.62f);u.y=(a*.62f+b*.46f)/1.08f;(void)lo;}
 u.wet=World::under({p.x,u.y,p.z},1)>.85f;return u;
}
// A person in the way steps aside. True when one of them cannot.
static bool partPeople(V p,float yaw,float speed){
 const V f=P::flat(yaw),r={-f.z,0,f.x};bool stop=false;const float reach=1.5f+mx(0,speed)*.75f;
 C::around(p+f*.6f,reach+.8f,[&](C::Soul& s){const V d=s.p-p;if(ab(d.y)>1.4f)return;const float x=dot(d,f),z=d.z*f.x-d.x*f.z;if(x<-1.0f||x>reach+.9f||ab(z)>.80f)return;
  const float o=z>=0?1.f:-1.f;if(speed>4&&x>1.4f&&s.state==C::Stroll)CarPeople::frighten(s,p,.35f);if(x>1.75f)return;
  for(int k=0;k<2;k++){const V q=s.p+r*((k?-o:o)*mn(.055f,.85f-ab(z)))+V{0,0,0};if(C::body(q)){s.p=q;return;}}stop=stop||x>.3f;});return stop;
}
static void sounds(Nag& h){
 if(!h.s.landings)return;const float d=len(h.s.p-camera.eye);for(int i=0;i<4;i++)if(h.s.hoof[i].landed&&d<62){
  const V at=h.s.hoof[i].at;const int s=SoundScene::footOn(at);const bool soft=s==Audio::Mixer::TapSoft||s==Audio::Mixer::TapWood&&false;const float v=ab(h.s.speed),loud=(.34f+.055f*mn(11,v))*(i>1?.82f:1);
  SoundScene::tap(soft?Audio::Mixer::TapHoofSoft:Audio::Mixer::TapHoof,at,loud*(soft?.9f:.85f),(i&1?1.f:.94f)*(i>1?.92f:1.03f)*(s==Audio::Mixer::TapWood?.72f:s==Audio::Mixer::TapMetal?1.25f:1));}
 h.s.landings=0;
}
static void pose(Nag& h,float dt){
 if(h.known){memcpy(h.old,h.at,sizeof h.at);memcpy(h.oldTurn,h.turn,sizeof h.turn);}
 const bool near=h.rider||len(h.s.p-camera.eye)<45;P::feet(h.s,dt,[&](int,V at,float plain){if(!near)return plain;const float y=groundAt(at+V{0,plain-at.y,0},.45f,.5f);return y<-900||ab(y-plain)>.5f?plain:y;});
 P::carry(h.s,dt);P::solve(h.s,h.at,h.turn);if(!h.posed){memcpy(h.old,h.at,sizeof h.at);memcpy(h.oldTurn,h.turn,sizeof h.turn);h.posed=true;}sounds(h);
}
static void wake(Nag& h){
 h.known=true;auto& s=h.s;s.seed=h.seed;s.clock=Phys::noise(h.seed)*60;s.p.y+=.0f;const Under u=under(s.p+V{0,.5f,0},s.yaw,1.2f);if(u.y>-900){s.p.y=u.y;s.slope=u.slope;}P::setDown(s);h.mode=Graze;s.graze=s.grazeTo=Phys::noise(h.seed+9)<.75f?1.f:0.f;h.heading=s.yaw;h.next=simTick+120+h.seed%700;
}
// Carry on over the ground by this much, or stop. Says how far it got.
static bool go(Nag& h,V motion,float yaw,bool rider){
 auto& s=h.s;const float l=len(motion);int n=1+int(l/.18f);const V each=motion/float(n);bool any=false;
 const U stuck=touching(s.p,s.yaw,s.p,s.air,rider);
 if(ab(P::turnTo(s.yaw,yaw))>1e-5f){const V f=P::flat(yaw);U t=0;for(int k=0;k<5;k++)if(!(stuck>>k&1)){static const float xs[]={.66f,.05f,-.60f,1.10f,.02f};const V was=P::flat(s.yaw)*xs[k],now=f*xs[k];if(hits(s.p,yaw,s.p-(now-was),s.air,rider,k))t|=1u<<k;}if(!t)s.yaw=yaw;}
 for(int i=0;i<n;i++){
  bool moved=false;for(int a=0;a<3&&!moved;a++){const V d=a==0?each:a==1?V{each.x,0,0}:V{0,0,each.z};if(a&&len(d)<l/n*.30f)continue;V q=s.p+d;
   if(!s.air){const Under u=under(q,s.yaw);if(u.y<-900||u.wet||(u.sheer&&ab(s.speed)<6&&u.y>=s.p.y-.3f))continue;const float rise=u.y-s.p.y;if(rise>.56f)continue;q.y=rise>-.42f?u.y:s.p.y;}
   U t=0;for(int k=0;k<5&&!t;k++)if(!(stuck>>k&1)&&hits(q,s.yaw,s.p,s.air,rider,k))t=1;if(t)continue;s.p={q.x,s.air?s.p.y:mx(s.p.y-.09f,mn(q.y,s.p.y+.09f)),q.z};moved=any=true;}
  if(!moved)break;
 }return any||l<1e-5f;
}
// Loose bits in the way, of a wall it has come through or a chair: shouldered aside.
static void brush(const Nag& h){const auto& s=h.s;const V f=P::flat(s.yaw);for(int k=0;k<2;k++)execute({simTick,-3,s.p+f*(k?.35f:1.05f)+V{0,.9f,0},f},true);
 for(int j=0;j<Phys::bodies.n;j++){auto& b=Phys::bodies[j];if(b.core||(b.pinned&&b.mass>.15f)||b.mass>1.2f||dot(b.v,b.v)>2.5f)continue;const V d=b.p-s.p;const float x=dot(d,f),z=d.z*f.x-d.x*f.z;if(x<.4f||x>1.7f||ab(z)>.75f||d.y<0||d.y>2.4f)continue;
  b.v+=f*1.5f+V{-f.z,.25f,f.x}*(z>=0?1.3f:-1.3f);Phys::changed06(j);b.pinned=false;b.asleep=false;b.rest=b.friction=b.quiet=0;b.anchor=-1;}
}
static void settle(Nag& h,float dt){
 auto& s=h.s;const Under u=under(s.p,s.yaw);
 if(s.air){s.airTime+=dt;const float v0=s.vy;s.vy=mx(-32,v0-gravity_*dt);float y=s.p.y+.5f*(v0+s.vy)*dt;if(v0>0&&h.rider&&blocked(s.p+V{0,2.05f+y-s.p.y,0},{.25f,.50f,.25f})){s.vy=0;y=s.p.y;}
  const float fall=u.y<-900?groundAt(s.p,.3f,60):u.y;if(fall>-900&&y<=fall+.01f&&s.vy<=0){y=fall;s.air=false;const float hard=-s.vy;s.vy=0;s.phase=P::along(P::order_[0],s.gait)+.005f;s.bob=-mn(.16f,.018f*hard);s.slope=u.slope;
   for(int k=0;k<2;k++)SoundScene::tap(SoundScene::footOn(s.p)==Audio::Mixer::TapSoft?Audio::Mixer::TapHoofSoft:Audio::Mixer::TapHoof,s.p+P::flat(s.yaw)*(k?.4f:.6f),.9f,.86f+.1f*k);}
  s.p.y=y;s.slope*=mx(0,1-4*dt);return;}
 if(u.y<-900||u.y<s.p.y-.42f){s.air=true;s.airTime=0;s.vy=0;s.lift0=3;return;}
 s.p.y+=clamp(u.y-s.p.y,-2.6f*dt-.02f*ab(s.speed)*dt*60,3.2f*dt+.02f*ab(s.speed)*dt*60);s.slope=P::chase(s.slope,u.slope,dt*9);
}
// ---- Left to themselves ------------------------------------------------------------------
// A shot, a blast, or people running: what makes a horse bolt.
static bool alarmed(V p,V& from){
 for(int w=0;w<1+int(split);w++){const User& u=w?guest:user;const int tool=w?Toy::guestSelected:Toy::selected;if(u.mode==1&&on[w]<0&&tool!=Arsenal::Sledge&&simTick-kitTick06[w]<7&&len(u.eye-p)<48){from=u.eye;return true;}}
 for(auto& q:C::incidents)if(q.score>0&&U(simTick)-q.last<30&&len(q.p-p)<75){from=q.p;return true;}
 bool any=false;C::around(p,13,[&](C::Soul& s){if(!any&&s.state==C::Flee&&s.threatUntil>U(simTick)){any=true;from=s.threat;}});return any;
}
static bool danger(const Nag& h,V& from){
 const V p=h.s.p;if(alarmed(p,from))return true;
 for(int n=0;n<Actors::nNear;n++){const auto& a=Actors::states[Actors::neighbours[n]];if(a.hidden||ab(a.speed)<4)continue;const V d=p-a.p;const float x=dot(d,a.dir*float(a.sign));if(x>0&&x<ab(a.speed)*1.1f+3&&ab(d.y)<3&&len(d-a.dir*float(a.sign)*x)<2.4f){from=a.p;return true;}}
 if(user.mode==2&&ab(user.v)>3){const V d=p-user.eye;if(len(d)<5+ab(user.v)*.9f&&dot(norm(d),forward(user.yaw)*(user.v>0?1.f:-1.f))>.75f){from=user.eye;return true;}}
 return false;
}
static void alone(Nag& h,float dt){
 auto& s=h.s;const auto& set=HorseSettings::get_();auto rnd=[&](U k){return Phys::noise(h.seed*7u+U(simTick)+k);};const V f=P::flat(s.yaw);V from;
 if(h.mode!=Flee&&(simTick+h.seed)%6==0&&danger(h,from)){h.mode=Flee;const V d=s.p-from;h.heading=atan2f(d.x,-d.z)+(rnd(3)-.5f)*.7f;h.next=simTick+150+U(200*rnd(4));}
 float want=0;
 if(h.mode==Flee){want=h.stuck>.3f?0:mn(set.gallop*.62f,7.2f);s.grazeTo=0;s.upTo=1;s.lookTo=0;if(U(simTick)>h.next){h.mode=Look;h.next=simTick+240+U(300*rnd(5));}}
 else if(h.mode==Stroll){want=1.05f;s.grazeTo=0;s.upTo=0;s.lookTo=0;const V d=h.side-s.p;h.heading=atan2f(d.x,-d.z);if(len(V{d.x,0,d.z})<1.3f||h.stuck>.6f||U(simTick)>h.next){h.mode=Graze;h.next=simTick+500+U(1400*rnd(6));}}
 else{
  V eye=user.eye;const float near=len(eye-s.p);const bool look=h.mode==Look;s.grazeTo=look?0.f:1.f;
  if(look){V d=eye-s.p;if(near<16){const float y=P::turnTo(s.yaw,atan2f(d.x,-d.z));s.lookTo=ab(y)<2.0f?clamp(y,-1.3f,1.3f):0;s.upTo=near<8?.25f:.7f;}else{s.lookTo=.8f*sinf(s.clock*.23f+h.seed%7);s.upTo=.5f+.4f*sinf(s.clock*.31f);}}else{s.lookTo=.25f*sinf(s.clock*.17f+h.seed%5);s.upTo=0;}
  if(U(simTick)>h.next){const float r=rnd(7);if(h.mode==Graze&&r<.5f){h.mode=Look;h.next=simTick+200+U(420*rnd(8));}
   else if(r<.86f||len(s.p-h.home)>14){h.mode=Stroll;const float a=rnd(9)*6.2831853f,l=2.5f+5*rnd(10);h.side=h.home+V{cosf(a)*l,0,sinf(a)*l};if(h.mode==Stroll&&h.rider)h.mode=Look;h.next=simTick+60*16;h.stuck=0;}
   else{h.mode=Graze;h.next=simTick+600+U(1300*rnd(11));}}
  if(h.mode==Graze&&near<2.2f&&user.mode==1){h.mode=Look;h.next=simTick+300;}
 }
 if(s.graze>.25f)want=0;
 s.speed+=clamp(want-s.speed,-5*dt,(h.mode==Flee?5.5f:1.1f)*dt);if(want==0&&ab(s.speed)<.05f)s.speed=0;s.gait=P::chase(s.gait,P::gaitFor(ab(s.speed)),dt*4);
 float turn=0;if(s.speed>.2f)turn=clamp(P::turnTo(s.yaw,h.heading)*2.2f,-1.5f,1.5f);s.turn=P::chase(s.turn,turn,dt*5);const V was=s.p;const bool ok=go(h,f*(s.speed*dt),s.yaw+s.turn*dt,false);
 if(!ok||(s.speed>.5f&&len(s.p-was)<s.speed*dt*.4f)){h.stuck+=dt;if(h.stuck>.18f){h.heading+=dt*3;s.speed=mn(s.speed,1.2f);}if(!ok)s.speed*=.9f;}else h.stuck=mx(0,h.stuck-dt*.5f);
 settle(h,dt);pose(h,dt);
}
// ---- Getting on and off -----------------------------------------------------------------------
static V seatOf(const Nag& h){return P::onBack(h.at,h.turn,{-.015f,h.tack?1.625f:1.555f,0});}
static V saddleEye(const Nag& h,int who){const V f=P::flat(h.s.yaw);const float v=ab(h.s.speed),fold=P::smooth(7,11,v);return seatOf(h)+V{0,(who?.80f:.85f)-.10f*fold,0}+f*(.13f+.20f*fold);}
static void off(int who,bool place){
 if(on[who]<0)return;auto& h=nag[on[who]];on[who]=-1;latch[who]=false;h.rider=0;h.mode=Left;h.next=simTick+900;h.heading=h.s.yaw;h.home=h.s.p;auto& s=h.s;s.upTo=0;s.lookTo=0;
 fallMotion06[who]={};walkEase06[who]=0;if(!place)return;
 const V f=P::flat(s.yaw),r={-f.z,0,f.x};static const float at[][2]={{.1f,-.95f},{.1f,.95f},{-.5f,-1.f},{-.5f,1.f},{-1.75f,0},{1.9f,0},{.9f,-1.1f},{.9f,1.1f}};
 for(auto& a:at){const V q=s.p+f*a[0]+r*a[1];const float y=groundAt(q,1.2f,1.6f);if(y<-900||overlap({q.x,y+.91f,q.z},{.27f,.86f,.27f}))continue;user.eye={q.x,y+1.692f,q.z};user.grounded=true;user.v=user.vy=0;user.mode=1;lastFallEye06[who]=user.eye;return;}
 user.eye=seatOf(h)+V{0,1.7f,0};user.mode=1;user.grounded=false;lastFallEye06[who]=user.eye;
}
static void mount(int who,int i){
 auto& h=nag[i];if(!h.known)wake(h);on[who]=i;latch[who]=false;h.rider=B(who+1);h.mode=Ridden;h.mounting=.0001f;h.side=user.eye;h.want=0;h.trotAfter=0;h.s.grazeTo=0;h.s.lookTo=h.s.upTo=0;h.heading=h.s.yaw;if(!h.posed)pose(h,1/60.f);
 user.grounded=true;user.v=user.vy=0;walkEase06[who]=0;user.pitch=clamp(user.pitch,-.5f,.3f);eyeWas[who]=user.eye;
 notice("L3  Gallop     Cross  Jump     R2  Headbutt     Triangle  Get off");
}
// The get in or out button. True when it was about a horse.
static bool toggle(int who){
 if(!mapMode||replay)return false;User hold=user;const bool swap=who&&split;if(swap)user=guest;bool done=false;
 if(on[who]>=0){if(ab(nag[on[who]].s.speed)<3.4f&&!nag[on[who]].s.air)off(who,true);else{nag[on[who]].want=0;latch[who]=false;notice("Slow down to get off");}done=true;}
 else if(user.mode==1){int best=-1;float near=2.6f;for(int i=0;i<count;i++){auto& h=nag[i];if(h.rider)continue;const V f=P::flat(h.s.yaw),d=user.eye-V{0,1.68f,0}-h.s.p;const float x=clamp(dot(d,f),-.8f,.9f),l=len(d-f*x);if(l<near&&ab(d.y)<1.6f){near=l;best=i;}}
  if(best>=0){mount(who,best);done=true;}}
 if(swap){guest=user;user=hold;Actors::guest=guest.eye;}return done;
}
// ---- The headbutt -----------------------------------------------------------------------------
static void butt(int who){if(on[who]<0)return;auto& s=nag[on[who]].s;if(s.butt>0||s.air||nag[on[who]].mounting>0)return;s.butt=P::buttLong;buttAt[who]=P::buttLong-P::buttHit;++butts;s.ear[0]=s.ear[1]=.6f;}
static void strike_(Nag& h,int who){
 auto& s=h.s;const float big=HorseSettings::get_().strength;const V f=P::flat(s.yaw),r={-f.z,0,f.x};V n;
 {const V from=s.p+V{0,1.25f,0}+f*.5f;float d=1.7f;const int car=Actors::trafficRay(from,f,d,n);if(car>=0){const V p=from+f*d;execute({simTick,-100-car,Actors::localHit(car,p),f,.85f*big},true);SoundScene::tap(Audio::Mixer::TapTyre,p,1.1f,.8f);return;}}
 // How near the wall is, by feeling for it all over the shape of the two of them.
 float near=9;static const float ys[]={.62f,1.15f,1.7f,2.2f};for(float y:ys)for(int k=-1;k<2;k++){float d=2.3f;const int row=ray(s.p+V{0,y,0}+r*(.38f*k),f,d,n);if((row>=0||row==-2)&&ab(n.y)<.6f)near=mn(near,d);}
 if(near>2.25f)return;
 const float R=.665f*big;int cut=0;const V wall=s.p+f*(near+.20f);static const float ups[]={.72f,1.28f,1.84f,2.20f};
 for(float y:ups)cut+=execute({simTick,0,wall+V{0,y*(y<1?1.f:.35f+.65f*big),0},f*7.f,R,.30f,0},true);
 for(int k=-1;k<2;k+=2)cut+=execute({simTick,0,wall+V{0,.40f,0}+r*(.24f*k*big),f*7.f,.43f*big,.30f,0},true);
 if(!cut)return;++holes;
 // And whatever stands just inside it, so there is a way in as well as a hole.
 for(int k=-1;k<2;k++)for(int j=0;j<2;j++)execute({simTick,0,wall+f*.85f+V{0,.45f+.62f*j,0}+r*(.36f*k*big),f*7.f,.46f*big,.30f,0},true);for(int j=0;j<Phys::bodies.n;j++){auto& b=Phys::bodies[j];if(b.pinned||b.asleep)continue;const V d=b.p-wall;if(ab(dot(d,r))<1.0f&&d.y<2.9f&&ab(dot(d,f))<.9f)b.v+=f*2.2f;}
 SoundScene::tap(Audio::Mixer::TapTyre,wall+V{0,1.3f,0},1.5f,.55f);SoundScene::tap(Audio::Mixer::TapBrick,wall+V{0,1.3f,0},1.3f,.6f);
}
// ---- Riding ------------------------------------------------------------------------------------
static void ride(float dt,float fwd,float side,bool boost,bool jump,int who){
 auto& h=nag[on[who]];auto& s=h.s;const auto& set=HorseSettings::get_();dt=mn(dt,.05f);
 if(h.mounting>0){h.mounting+=dt;const float t=clamp(h.mounting/mountLong,0,1);s.speed=P::chase(s.speed,0,dt*6);if(ab(s.speed)<.05f)s.speed=0;settle(h,dt);pose(h,dt);const V to=saddleEye(h,who),from=h.side;const float e=P::ease(t);user.eye={from.x+(to.x-from.x)*e,from.y+(to.y-from.y)*(1-(1-t)*(1-t)),from.z+(to.z-from.z)*e};user.grounded=true;lastFallEye06[who]=user.eye;if(t>=1)h.mounting=0;return;}
 if(tap(64)){latch[who]=!latch[who];}const float push=mn(1,__builtin_sqrtf(fwd*fwd+side*side));const bool pad_=pad.buttons&64;if(push<.15f)latch[who]=false;
 const bool gallop=latch[who]||(boost&&!pad_);
 // The view leads; the horse comes round after it. Turning the stick turns both.
 user.yaw+=side*dt*(ab(s.speed)>6?.75f:1.25f);
 float want=0;if(push>.15f){if(fwd<-.35f)want=s.speed>.6f?0:-1.0f;else{h.heading=user.yaw+side*(fwd>.3f?.45f:1.15f);if(push<.62f)want=set.walk*clamp(push/.55f,.5f,1);else want=gallop?set.gallop:h.trotAfter>.9f?set.trot:set.walk*1.12f;}}
 if(want>set.walk*.9f&&push>.8f)h.trotAfter+=dt;else if(want<=0)h.trotAfter=0;if(s.speed>set.walk*1.3f)h.trotAfter=2;
 if(jump&&!s.air&&s.butt<=0){s.air=true;s.airTime=0;s.vy=s.lift0=__builtin_sqrtf(2*gravity_*set.jump*(s.speed>4?1.f:.72f));s.gather=.08f;if(s.speed>1&&s.speed<4.5f)s.speed=mn(4.5f,s.speed+1);}
 if(s.butt>0){want=mn(want,1.5f);if(buttAt[who]>0&&s.butt<=buttAt[who]){buttAt[who]=0;strike_(h,who);}}
 if(!s.air){const float up=want>s.speed?(gallop?4.6f:2.3f):(want<=0?5.6f:3.6f);s.speed+=clamp(want-s.speed,-up*dt,up*dt);if(want==0&&ab(s.speed)<.06f)s.speed=0;s.gait=P::chase(s.gait,P::gaitFor(ab(s.speed)),dt*4.5f);}
 const float v=ab(s.speed),most_=v<.15f?0.f:(s.air?.5f:2.3f-1.15f*P::smooth(2,10,v));float turn=0;if(push>.15f&&s.speed>0)turn=clamp(P::turnTo(s.yaw,h.heading)*(3.2f-.6f*P::smooth(4,10,v)),-most_,most_);else if(s.speed<0)turn=clamp(P::turnTo(s.yaw,user.yaw)*1.2f,-.6f,.6f);
 s.turn=P::chase(s.turn,turn,dt*8);
 const V was=s.p;if(v>.1f&&partPeople(s.p,s.yaw,s.speed))s.speed=mn(s.speed,.3f);
 const bool ok=go(h,P::flat(s.yaw)*(s.speed*dt),s.yaw+s.turn*dt,true);const float went=dot(s.p-was,P::flat(s.yaw))/mx(.001f,dt);
 if(push>.15f&&went<ab(s.speed)*.5f&&simTick%8==0&&s.speed>.1f)brush(h);
 if(s.speed>1&&went<s.speed*.55f){if(!s.air&&s.speed>6)s.toss=.30f;s.speed=mx(ok?went:0,s.speed-28*dt);if(s.speed<1)latch[who]=latch[who]&&ok;}else if(s.speed<0&&!ok)s.speed=0;
 s.toss=P::chase(s.toss,0,dt*3);const float look=P::turnTo(s.yaw,user.yaw);s.lookTo=v<.3f?clamp(look*.35f,-.45f,.45f):clamp(s.turn*.25f,-.35f,.35f);s.upTo=v<.3f?.15f*sinf(s.clock*.4f):0;
 settle(h,dt);pose(h,dt);
 // The eye keeps level: it follows the seat, without all of its bounce.
 V to=saddleEye(h,who);to.y-=s.bob*.45f;const V prev=eyeWas[who];const float k=1-expf(-22*dt);if(len(to-prev)<2.5f)to.y=prev.y+(to.y-prev.y)*k;user.eye=to;eyeWas[who]=to;
 user.grounded=!s.air;user.v=0;user.vy=0;lastFallEye06[who]=user.eye;walkEase06[who]=0;pace06[who]=0;
}
// Once a tick for everybody near enough to matter.
static void step(){
 about_=0;for(int i=0;i<count&&about_<4;i++)if(nag[i].rider||nag[i].mode==Left){aboutAt[about_]=nag[i].s.p;aboutWay[about_++]=P::flat(nag[i].s.yaw);}
 if(!mapMode||replay)return;find();
 for(int w=0;w<2;w++)if(on[w]>=0){const auto& u=w?guest:user;if(u.mode!=1||(w&&!split)||Flight::aboard(w)||len(V{u.eye.x,0,u.eye.z}-V{nag[on[w]].s.p.x,0,nag[on[w]].s.p.z})>3.5f)off(w,false);}
 for(int i=0;i<count;i++){auto& h=nag[i];if(h.rider)continue;const float d=mn(len(h.s.p-camera.eye),mn(len(h.s.p-user.eye),split?len(h.s.p-guest.eye):1e9f));if(d>170&&!(h.s.speed>.1f&&d<260))continue;if(!h.known)wake(h);if(h.mode==Left&&U(simTick)>h.next){h.mode=Look;h.next=simTick+200;}
  if(h.mode==Left){h.s.grazeTo=0;h.s.speed=P::chase(h.s.speed,0,.08f);if(h.s.speed<.05f)h.s.speed=0;h.s.turn=0;V from;if((simTick+i)%8==0&&danger(h,from)){h.mode=Look;}go(h,P::flat(h.s.yaw)*(h.s.speed/60),h.s.yaw,false);settle(h,1/60.f);pose(h,1/60.f);}else alone(h,1/60.f);}
}
// Start the game on one: saddled, where the player stands.
static bool start(int who){
 find();if(count>=most||!HorseModel::verts)return false;auto& h=nag[count];h={};h.spare=true;h.tack=HorseSettings::get_().tack;h.coat=HorseSettings::get_().coat;h.seed=36;h.s.seed=h.seed;
 const V foot=user.eye-V{0,1.68f,0};for(int k=0;k<120;k++){const float a=k*2.4f,l=k*.14f;const V q=foot+V{cosf(a)*l,0,sinf(a)*l};const Under u=under(q,user.yaw);if(u.y<-900||u.sheer||u.wet||ab(u.y-foot.y)>.5f)continue;const V p={q.x,u.y,q.z};if(touching(p,user.yaw,p,false,true))continue;
  h.s.p=p;h.s.yaw=h.homeYaw=user.yaw;h.home=p;h.was=p;wake(h);h.s.graze=h.s.grazeTo=0;mount(who,count++);h.mounting=0;pose(h,1/60.f);user.eye=eyeWas[who]=lastFallEye06[who]=saddleEye(h,who);user.pitch=-.06f;return true;}
 return false;
}
// ---- Seen ----------------------------------------------------------------------------------------
static void drawRider(const Nag& h,const V* at,const F::Axes* turn,int who,HorseModel::Seen& seen_){
 const auto& s=h.s;F::Look look=CarPeople::playerLook(who);const float k=look.tall,t=h.mounting>0?clamp(h.mounting/mountLong,0,1):1;const V f=P::flat(s.yaw),r={-f.z,0,f.x};
 const float v=ab(s.speed),g=s.gait,tau=6.2831853f,trot=clamp(1-ab(g-1),0,1)*clamp(v-2,0,1),canter=clamp(1-ab(g-2),0,1),fast=clamp(g-2,0,1),air=s.air?1.f:0.f;
 // Up and down to the trot, moving with the canter, out of the saddle at a gallop or over a jump.
 const float post=trot*.11f*(.5f+.5f*cosf(tau*(s.phase-.20f))),rise=post+.085f*fast+.10f*air*clamp(s.vy/5+.6f,0,1);
 const float hit=s.butt>0?1-s.butt/P::buttLong:0,blow=s.butt>0?-.10f*P::smooth(0,.30f,hit)*(1-P::smooth(.34f,.50f,hit))+.42f*P::smooth(.36f,.56f,hit)*(1-P::smooth(.66f,1,hit)):0;
 const V seat=P::onBack(at,turn,{-.015f+.05f*fast,h.tack?1.625f:1.555f,0})+V{0,rise,0};const float legs=h.tack?.655f:.72f,hip=legs/k+.07f;F::Stance q=F::sit(s.clock,11u+who);q.sink=F::hipHigh-hip;
 for(int i=0;i<2;i++){F::leg(q,i,h.tack?.13f-.05f*fast:.10f+.02f*sinf(s.clock*1.2f),F::ankleHigh+(rise>0?-rise*.6f/k:0)+(h.tack?.0f:.02f),hip,h.tack?.16f:-.12f);q.splay[i]=h.tack?.40f:.42f;q.out[i]=-.05f;}
 q.lean=.05f+.18f*trot*(.4f+.6f*post/.11f)+.10f*canter+.82f*fast+.50f*air*clamp(s.vy/5+.5f,0,1)-s.pitch*.5f+blow;q.nod=-q.lean*.55f;const float y=P::turnTo(s.yaw,(who?guest:user).yaw);q.yaw=clamp(y,-1.15f,1.15f);q.twist=q.yaw*.25f;q.gaze=0;q.sway=-s.roll*.5f;
 V foot=seat-V{0,hip*k,0},face=f;float grip=1;if(t<1){
  // A foot in the stirrup, up over it, the other leg back and across behind the saddle, and down.
  const V ground=h.side-V{0,1.68f,0};const int over=dot(h.side-s.p,r)<0?1:0,near=1-over;const float o=near?1.f:-1.f;const float up=P::smooth(.16f,.54f,t),in=P::smooth(.56f,.90f,t),swing=sinf(3.14159f*P::smooth(.48f,.97f,t)),step=P::smooth(0,.16f,t),settled=P::smooth(.80f,1,t);
  face=P::flat(s.yaw+P::turnTo(s.yaw,(who?guest:user).yaw)*(1-P::smooth(0,.22f,t)));const V side={-face.z,0,face.x},iron=P::onBack(at,turn,{.15f,h.tack?.985f:.90f,o*.335f}),high=P::onBack(at,turn,{.04f,1.86f,o*.43f}),low=ground+V{0,F::hipHigh*k,0},sitting=seat+V{0,.05f,0};
  const float bow=.06f*sinf(3.14159f*in);const V by=low+(high-low)*up;const V hips={by.x+(sitting.x-by.x)*in,by.y+(seat.y-by.y)*in+bow,by.z+(sitting.z-by.z)*in};
  F::Stance tall=F::stand(s.clock,11u+who);const V sole=ground+(iron-ground)*step+V{0,.16f*sinf(3.14159f*step),0},d=(sole-hips)/k;
  F::leg(tall,near,dot(d,face),F::hipHigh+d.y*__builtin_sqrtf(1+.5f*dot(d,side)*dot(d,side)/mx(.2f,d.y*d.y))+F::ankleHigh,F::hipHigh,.1f);tall.splay[near]=atan2f(dot(d,side)*o,mx(.25f,-d.y));tall.thigh[over]-=.75f*swing;tall.splay[over]+=1.35f*swing;tall.knee[over]+=.45f*swing;
  const float bend=sinf(3.14159f*P::smooth(.06f,.97f,t));tall.lean+=.62f*bend;tall.nod-=.30f*bend;grip=P::smooth(.02f,.18f,t);tall.yaw=tall.twist=0;q=F::mix(tall,q,settled);foot=hips-V{0,(F::hipHigh-q.sink)*k,0};}
 F::add(foot,face,V{0,1,0},look,q,1);auto& w=*F::latest();const float give=canter*.05f*cosf(tau*(s.phase-.02f))+fast*.07f*cosf(tau*s.phase);
 for(int i=0;i<2;i++){const float o=i?1.f:-1.f;const V goal=h.tack?P::onBack(at,turn,{.37f+.12f*fast+give+.10f*air,1.755f+.03f*trot-.03f*fast,o*.085f}):P::onBack(at,turn,{.44f+.08f*fast,1.735f,o*.055f});{ // elbows in at the sides, hands low in front: the place is turned back into the chest's own, which
   // leans by a share in every part of the back. A rein ends in the palm, wherever the arm has got to.
   const V across={-face.z,0,face.x};auto lean=[&](float a,float x,float y){const float c=cosf(a),n=sinf(a);return V{x*c+y*n,y*c-x*n,0};};
   const V spine=lean(q.lean*.35f,-.004f,.095f)+lean(q.lean*.65f,-.002f,.140f);const V chest=foot+V{0,(.965f-q.sink)*k,0}+(face*spine.x+V{0,spine.y,0})*k;
   const V d=(goal-chest)/k;const V flat_=lean(-q.lean,dot(d,face),d.y);const V from={-.006f,1.42f,.172f};V to={flat_.x-.006f,1.20f+flat_.y,o*dot(d,across)};V arm=to-from;const float l=len(arm);if(l>.535f){arm=arm*(.535f/l);to=from+arm;}
   const float a0=w.stance.arm[i],b0=w.stance.bend[i],c0=w.stance.cross[i],w0=w.stance.wide[i];F::reach(w.stance,i,to,.16f,.25f,.95f);if(grip<1){auto& z=w.stance;z.arm[i]=a0+(z.arm[i]-a0)*grip;z.bend[i]=b0+(z.bend[i]-b0)*grip;z.cross[i]=c0+(z.cross[i]-c0)*grip;z.wide[i]=w0+(z.wide[i]-w0)*grip;}
   const V wrist=lean(q.lean,to.x+.006f,to.y-1.20f);const V held=chest+(face*wrist.x+V{0,wrist.y,0}+across*(o*to.z))*k;const V loose=P::onBack(at,turn,{.40f,1.665f,o*.045f}),palm=held+norm(goal-chest-V{0,.22f*k,0})*(.06f*k)-V{0,.015f,0};seen_.hand[i]=loose+(palm-loose)*P::smooth(.55f,1,grip*t);}
  w.stance.curl[i]=.95f;}
}
static void draw(){
 HorseModel::begin();drawn=0;if(!mapMode||!found)return;const float a=clamp(Phys::blend,0,1);
 for(int i=0;i<count;i++){auto& h=nag[i];const V v=h.s.p+V{0,1,0}-camera.eye;const float l=dot(v,v);if(l>430*430||!inView(v,1.9f,l))continue;if(!h.known||!h.posed){if(!h.known)wake(h);pose(h,1/60.f);}
  auto* s=HorseModel::add();if(!s)return;++drawn;s->p=h.s.p;s->coat=h.coat;s->seed=h.seed;s->tack=h.tack;const float t=h.rider?1:a;
  for(int b=0;b<HorseModel::bones;b++){s->at[b]=h.old[b]+(h.at[b]-h.old[b])*t;const auto&m=h.oldTurn[b],&n=h.turn[b];s->turn[b]={m.x+(n.x-m.x)*t,m.y+(n.y-m.y)*t,m.z+(n.z-m.z)*t};}
  for(int k=0;k<2;k++)s->hand[k]=P::onBack(s->at,s->turn,{.40f,1.665f,k?.045f:-.045f});
  if(h.rider)drawRider(h,s->at,s->turn,h.rider-1,*s);}
}
static const char* hint(int who){
 if(!mapMode)return nullptr;if(on[who]>=0)return "R2  Headbutt    L3 / Shift  Gallop    Cross / Space  Jump";const User& u=who?guest:user;if(u.mode!=1)return nullptr;
 for(int i=0;i<count;i++)if(!nag[i].rider&&len(u.eye-V{0,1.3f,0}-nag[i].s.p)<2.7f)return "Triangle / V   Ride the horse";return nullptr;
}
}
