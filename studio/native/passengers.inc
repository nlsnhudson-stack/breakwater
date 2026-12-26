// Those who fly. Most seats of an airliner have somebody in them, reading,
// asleep, talking or looking out, and a crew stands in the aisle. They feel
// every bank and every bump. When something hits the aircraft they look round,
// then grab the arm rests, then there is no holding them; when it comes down
// they are thrown about in their belts, and those who can get out, do.
// Everything about them is worked out in the frame of the piece of aircraft
// they are sitting in, however fast that is going.
namespace Aboard {
using namespace Crowd;namespace A=Flight;using F::Spin;using F::limbs;using F::Kit;using F::bit;
constexpr int loads=5,chairsMost=640,crewMost=6,flyers=2,room=chairsMost+crewMost,stills=320,walkersMost=26,looseMost=32;
enum How:B {Nobody,Belted,Out,Standing,Loose,Flung,Going_}; // Out: slumped for good. Flung: gone, chair and all
struct Rider {U who;B how,hurt,leg,fast;short still,doll;float fear,loose,wait,stride,pace;U since;V at,f,hold,to,lay;Spin turn;int fitting;};
struct Part {A::Attitude q;V o,v,acc,felt,spin,pull;bool known;}; // the hull, the tail, and what lay between
struct Load {const A::State* of;int model,age,n,tears,impacts,crew;U last,jolted,hitAt;bool flown;float fear,bump,jolt,rest,odd;V where;A::Ride ride;Part part[3];Rider r[room];F::Look look[room];};
struct Still {bool used;V hips;Spin q[limbs];};
struct Owner {Load* l;int part;};
static Load* load;static Still* still;static Owner owners[loads][3];static Soul heard[6];static Soul one;static int heardN,shown,thrownOut,gotOut,worn_;static double cost;
static Spin spinOf_(const A::Attitude& q){return F::spinOf({q.x,q.y,q.z});}
static bool carries(const A::State& a){return a.exists&&!A::single[a.model]&&A::chairs[a.model].n>0;}
static float floorOf(int m,int j){return A::centreOfSeat[m][j].y-A::extentOfSeat[m][j].y;}
static bool atControls(const Load& l,int i){return i>=l.n&&i<l.n+flyers&&l.crew>=flyers;}
// Whoever is still able to fly it, once nobody else has hold of the controls.
static int partOf(const A::State& a,float z){const int k=A::shellOwner(a,z);return k==0?0:k==1?1:2;}
// Every seat looks at the nose, but in a private jet they face each other over a table.
static float facing(int m,int j){
 const auto& c=A::chairs[m];if(c.n>=20)return -1;const V p=A::centreOfSeat[m][j];float best=1.7f,way=-1;for(U k=0;k<c.n;k++){const V o=A::centreOfSeat[m][k]-p;if(int(k)!=j&&ab(o.x)<.3f&&ab(o.z)<best){best=ab(o.z);way=o.z<0?-1.f:1.f;}}return way;
}
static Load* of(const A::State& a);
static int ableToFly(const A::State& a){const Load* l=of(a);if(!l||l->crew<flyers)return 1;int n=0;for(int k=0;k<flyers;k++){auto& r=l->r[l->n+k];n+=r.how==Belted&&!r.hurt;}return n;}
static void letGo(Rider& r){if(r.doll){Dolls::drop(r.doll);r.doll=0;}if(r.still>=0){still[r.still].used=false;r.still=-1;}}
static void empty(Load& l){for(auto& r:l.r)letGo(r);l.of=nullptr;l.n=0;}
static void clear(){if(load)for(int i=0;i<loads;i++)empty(load[i]);heardN=0;}
static void board(Load& l,const A::State& a,int index){
 for(auto& r:l.r)letGo(r);memset((void*)&l,0,sizeof l);l.of=&a;l.model=a.model;l.age=a.age;l.tears=a.tears;l.impacts=a.impacts;l.n=int(A::chairs[a.model].n);l.last=simTick;l.flown=!a.grounded;
 const U salt=Phys::mix(U(index)*7919u+U(a.model)*31u+U(a.livery)*5u+11u);const float full=l.n<20?.6f:.84f;
 for(int j=0;j<l.n;j++){
  auto& r=l.r[j];r.still=-1;const U h=Phys::mix(salt+U(j)*613u);if(rnd(h)>full)continue;r.who=h|1u;r.how=Belted;const V c=A::centreOfSeat[a.model][j];const float w=facing(a.model,j);r.f={0,0,w};r.at={c.x,floorOf(a.model,j),c.z+.035f*w};
  const float k=rnd(h+17);l.look[j]=F::dress(r.who,k<.24f?F::Smartly:F::Civilian);l.look[j].kit&=~(bit(F::Shopping)|bit(F::MedBag));
 }
 for(int j=l.n;j<room;j++)l.r[j].still=-1;
 // Two of them at the controls. The one on the left gives up the seat to a player.
 l.crew=0;if(A::fore[a.model].n&&ab(A::fleet[a.model].spec.eye.x)>.2f){const V e=A::fleet[a.model].spec.eye;l.crew=flyers;for(int k=0;k<flyers;k++){auto& r=l.r[l.n+k];const U h=Phys::mix(salt+U(k)*1213u+9u);r.who=h|1u;r.how=k||(!A::has(a,0)&&!A::has(a,1))?Belted:Nobody;r.at={k?-e.x:e.x,e.y-1.195f,e.z+.09f};r.f={0,0,-1};r.to=r.at;l.look[l.n+k]=F::dress(r.who,F::Officer);l.look[l.n+k].wear&=~U(F::Wool);}}
 if(l.n<60)return;
 float z0=1e9f,z1=-1e9f;int a0=0,a1=0;for(int j=0;j<l.n;j++){const V c=A::centreOfSeat[a.model][j];if(c.z<z0)z0=c.z,a0=j;if(c.z>z1)z1=c.z,a1=j;}
 const float spots[]={z0-.95f,z0+(z1-z0)*.38f,z0+(z1-z0)*.66f,z1+.85f};
 for(int k=0;k<crewMost-flyers;k++){auto& r=l.r[l.n+l.crew+k];const U h=Phys::mix(salt+U(k)*977u+5u);r.who=h|1u;r.how=Standing;const float z=clamp(spots[k],A::cabin[a.model].z0+.35f,A::cabinEnd[a.model]-.35f);int by=0;float best=1e9f;for(int j=0;j<l.n;j++){const float d=ab(A::centreOfSeat[a.model][j].z-z)+(k&1?A::centreOfSeat[a.model][j].y:-A::centreOfSeat[a.model][j].y)*.01f;if(d<best)best=d,by=j;}r.at={0,floorOf(a.model,by),z};r.to=r.at;r.f={0,0,k&1?-1.f:1.f};l.look[l.n+l.crew+k]=F::dress(r.who,F::Steward);}
 (void)a0;(void)a1;l.crew+=crewMost-flyers;
}
// ---- What a loose body in the cabin runs into ----------------------------------
static bool bolted(const A::State& a,int j){for(int t=0;t<a.looseCount;t++)if(a.fittings[t].item==U(j))return false;return !A::cutOut(a,{A::centreOfSeat[a.model][j],0,0});}
static int fittings(const Dolls::Doll& d,V mid,V half,Dolls::Near* out,int most_){
 const Owner& w=*(const Owner*)d.owner;const Load& l=*w.l;const A::State& a=*l.of;const Part& s=l.part[w.part];const int m=l.model;const V c=s.q.inverse(mid);const float pad=len(half);int n=0;
 const Phys::Basis turn{s.q.x,s.q.y,s.q.z};
 auto put=[&](V p,V h,const Phys::Basis& b,float grip,bool gives=false){if(n>=most_)return;const V at=s.q.rotate(p),v=cross(s.spin,at);out[n++]={at-v*Dolls::dt,h,v,b,false,grip,gives};};
 // The floor under them, or none if that has gone.
 const float fl_=d.deck;
 const float R=A::cabin[m].half,z0=A::cabin[m].z0,z1=a.snapped&&!w.part?mn(a.seam,A::cabinEnd[m]):A::cabinEnd[m],top=fl_+A::cabinAt07(m,{c.x,fl_,c.z}).ceiling;
 if(!A::emptySkinOf(a,{c.x,fl_,c.z}))put({0,fl_-.7f,c.z},{R+.2f,.7f,pad+.6f},turn,.55f);
 put({0,top+.55f,c.z},{R+.2f,.6f,pad+.6f},turn,.4f);
 for(int e=-1;e<2;e+=2)for(int k=0;k<5;k++){const float g=(-.75f+.36f*k),x=e*cosf(g),y=sinf(g),skin=mx(.4f,A::CabinRush::skin(m,c.z,atan2f(y,x))-.10f);const V p{x*skin,y*skin,c.z};if(p.y<fl_-.3f||p.y>top+.4f||A::emptySkinOf(a,p))continue;const V r=s.q.rotate({x,y,0}),u=s.q.rotate({-y,x,0});put({x*(skin+.5f),y*(skin+.5f),c.z},{.5f,.21f*skin+.05f,pad+.6f},Phys::Basis{r,u,s.q.z},.4f);}
 if(c.z-pad<z0)put({0,0,z0-.3f},{R,R,.3f},turn,.4f);if(c.z+pad>z1&&!a.snapped)put({0,0,z1+.3f},{R,R,.3f},turn,.4f);
 if(!w.part)for(int j=0;j<a.looseCount;j++){const auto& g=a.fittings[j];const auto& b=g.body;if(b.away!=A::inCabin||ab(b.p.z-c.z)>pad+.6f||ab(b.p.x-c.x)>pad+.6f||ab(b.p.y-c.y)>pad+.7f)continue;if(d.held){const V o=b.p-s.q.inverse(d.p[0]);if(dot(o,o)<.55f)continue;}
  const auto o=A::together(s.q,b.orient());const V e=A::seatHalf(a,g);const float way=facing(m,int(g.item));auto bit_=[&](V at_,V h){const V at=s.q.rotate(b.p)+o.rotate(at_),v=cross(s.spin,at)+s.q.rotate(b.v+cross(b.omega,b.orient().rotate(at_)));if(n<most_)out[n++]={at-v*Dolls::dt,h,v,{o.x,o.y,o.z},false,.45f,true};};
  if(g.part)bit_({},e*.86f);else{bit_({0,.33f-e.y,.07f*way},{e.x*.8f,.125f,.21f});bit_({0,.79f-e.y,-.225f*way},{e.x*.82f,.37f,.075f});}}
 for(int j=0;j<l.n;j++){const V p=A::centreOfSeat[m][j];if(ab(p.z-c.z)>pad+.4f||ab(p.x-c.x)>pad+.4f||ab(p.y-c.y)>pad+.7f||!bolted(a,j))continue;const float w_=facing(m,j),f=floorOf(m,j),x=A::extentOfSeat[m][j].x;const float z=p.z+.03f*w_;put({p.x,f+.33f,z+.04f*w_},{x*.80f,.125f,.21f},turn,.6f,true);put({p.x,f+.79f,z-.255f*w_},{x*.82f,.37f,.075f},turn,.45f,true);}
 return n;
}
// ---- From sitting to being thrown about, and back --------------------------------
static float feltTo(V felt,V dir){return dot(felt,dir)/9.81f;}
static void posture(const Load& l,const Rider& r,int i,float t,F::Stance& k,Kit& held);
static bool loosen(Load& l,int i,int part,float tone,V kick={}){
 auto& r=l.r[i];if(r.doll&&Dolls::alive(r.doll)){auto& d=Dolls::doll[r.doll-1];d.tone=mx(d.tone,tone);for(auto& v:d.v)v+=kick;r.loose=1;return true;}
 F::Seen q{};Kit held=0;const Part& s=l.part[part];q.foot=s.q.rotate(r.at);q.f=s.q.rotate(r.f);q.up=s.q.y;q.look=l.look[i];posture(l,r,i,Actors::clockTime,q.stance,held);
 const int was=r.still;r.doll=short(Dolls::start(q,kick+cross(s.spin,q.foot),r.who+simTick,tone));if(!r.doll)return false;auto& d=Dolls::doll[r.doll-1];d.owner=&owners[&l-load][part];d.swift=len(s.spin)*len(q.foot);d.about=fittings;d.deck=r.at.y;r.loose=1;
 const Spin back_=F::back(spinOf_(s.q));if(was>=0){const auto& u=still[was];Spin w[limbs];for(U b=0;b<limbs;b++)w[b]=spinOf_(s.q)*u.q[b];Dolls::pose(d,s.q.rotate(u.hips),w);still[was].used=false;r.still=-1;}
 d.held=r.how==Belted||r.how==Out;r.hold=s.q.inverse(d.p[0]);r.turn=back_*d.q[0];if(d.held){d.heldAt=d.p[0];d.heldTurn=d.q[0];}
 // They begin where they were a moment ago, along with everything about them.
 const V back1=cross(s.spin,q.foot)*-Dolls::dt;d.base+=back1;for(U b=0;b<limbs;b++){d.p[b]+=back1;d.was[b]+=back1;}return true;
}
// A body that has come to rest is kept as it lies, and costs nothing more.
static bool keepStill(Load& l,int i,int part){
 auto& r=l.r[i];if(!r.doll||!Dolls::alive(r.doll))return false;int k=-1;for(int j=0;j<stills;j++)if(!still[j].used){k=j;break;}if(k<0)return false;
 const auto& d=Dolls::doll[r.doll-1];const Part& s=l.part[part];const Spin b=F::back(spinOf_(s.q));auto& u=still[k];u.used=true;u.hips=s.q.inverse(Dolls::hipsOf(d));for(U q=0;q<limbs;q++)u.q[q]=b*d.q[q];Dolls::drop(r.doll);r.doll=0;r.still=short(k);return true;
}
// Out of the aircraft for good, and into the world with everybody else.
static void eject(Load& l,int i,int part,V push){
 auto& r=l.r[i];const Part& s=l.part[part];const V arm=s.q.rotate(r.at+V{0,.9f,0}),v=s.v+cross(s.spin,arm)+push;const float pace=len(v);if(!r.doll)loosen(l,i,part,.7f);
 const V at=r.doll?s.o+Dolls::hipsOf(Dolls::doll[r.doll-1]):s.o+arm;Soul* n=count<most-20?born(at-V{0,.9f,0},level(s.q.rotate(r.f)+V{.001f,0,0}),Phys::mix(r.who+simTick)&0x3fffffffu|0x20000000u,F::Civilian):nullptr;
 if(n){n->seed=r.who;n->look=l.look[i];n->state=Down;n->hurt=1;n->tilt=1;n->fear=1;n->loose=1;n->threat=l.of->p;n->until=simTick+60*90;n->v=v;++fallen;++thrownOut;
  if(r.doll){auto& d=Dolls::doll[r.doll-1];Dolls::toWorld(d,s.o,s.v+push,mx(0,pace-30));d.tone=.7f;n->doll=r.doll;r.doll=0;}}
 letGo(r);r.how=Nobody;
}
// The belt has given, out in the open: a body like any other from here on.
static bool unstrap(Load& l,int i,V f){
 auto& r=l.r[i];if(!r.doll||count>=most-20)return false;auto& d=Dolls::doll[r.doll-1];const V at=Dolls::hipsOf(d);Soul* n=born(at-V{0,.9f,0},level(f+V{.001f,0,0}),Phys::mix(r.who+simTick)&0x3fffffffu|0x20000000u,F::Civilian);if(!n)return false;
 n->seed=r.who;n->look=l.look[i];n->state=Down;n->hurt=1;n->tilt=1;n->fear=1;n->loose=1;n->threat=l.of->p;n->until=simTick+60*90;n->v=d.v[0];++fallen;d.held=false;d.flail=0;n->doll=r.doll;r.doll=0;letGo(r);r.how=Nobody;return true;
}
// The aircraft has been hit there. Whoever is close by feels it, and those beyond them see it.
static void struck(Load& l,V p,float size,bool blast){
 l.hitAt=simTick;l.where=p;l.fear=mx(l.fear,blast?.95f:.62f);
 for(int i=0;i<l.n+l.crew;i++){auto& r=l.r[i];if(r.how==Nobody||r.how==Flung)continue;const V o=r.at+V{0,.95f,0}-p;const float d=len(o);r.fear=mx(r.fear,clamp(1.25f-d*.055f,0,1)*(blast?1.f:.8f));
  if(blast&&d<size+.55f&&r.how!=Going_){r.hurt=1;const int part=partOf(*l.of,r.at.z);const V out=norm(o+V{0,.25f,0});if(r.how==Standing||r.how==Loose)r.how=Loose;else r.how=Out;if(loosen(l,i,part,.12f,l.part[part].q.rotate(out)*(4.5f+3*rnd(r.who+simTick))))r.since=simTick;}}
}
static Load* of(const A::State& a){if(load)for(int i=0;i<loads;i++)if(load[i].of==&a)return load+i;return nullptr;}
static void hit(const A::State& a,V p,float size){if(Load* l=mapMode?of(a):nullptr)struck(*l,p,size,size>.5f);}
// ---- Feeling it --------------------------------------------------------------------
static void feelIt(Load& l,const A::State& a){
 bool rough=false;float worst_=0;
 for(int k=0;k<3;k++){
  auto& s=l.part[k];if(k&&!a.snapped){s.known=false;continue;}const int at=k==0?0:k==1?1:A::aftBay;if(k==2&&!a.piece[at].away){s.known=false;continue;}
  const A::CrashFX::Frame f(a,at);const V v=k?a.piece[at].v:a.v,was=s.v;const bool jump=!s.known||len(f.offset-s.o)>60;// How it is turning is seen from how it has turned: not everything that flies is spun by its own weight.
  if(jump)s.spin={};else{const Spin e=spinOf_(f.q)*F::back(spinOf_(s.q));const float w=(e.w<0?-120.f:120.f);s.spin=V{e.x,e.y,e.z}*w;const float g=len(s.spin);if(g>9)s.spin=s.spin*(9/g);}
  s.q=f.q;s.o=f.offset;s.v=v;
  s.acc=jump?V{}:(v-was)*60;s.known=true;const V g=s.q.inverse(s.acc+V{0,9.81f,0});if(jump)s.felt=g;else{V c=g;const float w=len(c);if(w>34)c=c*(34/w);s.felt+=(c-s.felt)*.14f;}s.pull=g*-1.f;
  const float dv=len(s.acc)/60;if(!jump){worst_=mx(worst_,dv);}
 }
 // In the air it is what the aircraft's flying makes of gravity, as it is for a player on board.
 const bool aloft_=!a.grounded&&!a.crashed;{auto& s=l.part[0];if(aloft_){const V g=A::specific(a,l.ride);if(l.ride.of){s.pull=g*-1.f;V c=g;const float w=len(c);if(w>34)c=c*(34/w);s.felt+=(c-s.felt)*.20f;}}else l.ride.of=nullptr;}
 // Off the floor, over on its side or upside down: how wrong it is.
 {const V g=l.part[0].felt;const float w=len(g)/9.81f;l.odd=aloft_?mx(clamp((.55f-g.y/9.81f)*1.6f,0,1),mx(clamp((w-2.1f)*.8f,0,1),clamp((__builtin_sqrtf(g.x*g.x+g.z*g.z)/9.81f-.75f)*1.6f,0,1))):0;}
 l.jolt=l.jolt*.80f+mx(0,worst_-1.0f);rough=l.jolt>2.6f;l.bump+=(clamp((worst_*60-7)/45,0,1)-l.bump)*(worst_*60>12?.5f:.05f);
 // What there is to be afraid of.
 float want=0;const auto& s=l.part[0];const bool up=!a.grounded&&!a.crashed;const float sink=-a.v.y,over=s.q.y.y;
 if(up){want=mx(want,clamp((.72f-over)*1.15f,0,1));want=mx(want,clamp((sink-24)/38,0,1));want=mx(want,clamp((ab(len(s.felt)/9.81f-1)-.7f)*.7f,0,.8f));if(!a.engine)want=mx(want,.42f);
  if(sink>9){float low=user.eye.y;const float g=groundY(a.p,120);if(g>-900){low=a.p.y-g;want=mx(want,clamp((sink*3.2f-low)/60,0,1)*.95f);}}
  for(int k=1;k<8;k++)if(a.piece[k].away)want=mx(want,.92f);if(a.tears)want=mx(want,.55f);if(a.snapped)want=1;}
 else if(a.crashed)want=l.rest<4?1:.72f;else if(a.tears)want=.30f;
 if(a.tears>l.tears){const auto& h=a.hole[a.tears-1];struck(l,h.p,mx(h.h.y,h.h.z)*.9f,mx(h.h.y,h.h.z)>.45f);}
 if(a.impacts>l.impacts)l.fear=mx(l.fear,.60f);l.tears=a.tears;l.impacts=a.impacts;l.flown|=up;
 l.fear=mx(l.fear,mn(1,l.fear+(want>l.fear?.03f:0)));if(want<l.fear)l.fear+=(want-l.fear)*.0035f;
 l.rest=a.crashed&&len(a.v)<.6f&&(!a.snapped||len(a.piece[1].v)<.8f)?l.rest+1/60.f:0;if(rough)l.jolted=simTick;
 if(!rough&&l.odd<.3f)return;
 // The belts hold them; nothing holds the rest of them. The nearest are done in full.
 const float hard=rough?clamp((l.jolt-5)/42,0,.55f):0;const V eye=eyeOf(0);
 for(int i=0;i<l.n+l.crew;i++){auto& r=l.r[i];if(r.how==Nobody||r.how==Flung||r.how==Out)continue;if((simTick&3)==0&&rnd(r.who+simTick*7u)<hard*.22f){r.hurt=1;}}
 static float far[room];int inUse=0;for(int i=0;i<l.n+l.crew;i++){auto& r=l.r[i];far[i]=1e9f;if(r.how==Nobody||r.how==Flung||r.how==Going_)continue;if(r.doll){++inUse;if(rough||r.how==Belted)r.since=simTick;continue;}if(!rough&&r.how==Belted&&(A::shellOwner(a,r.at.z)||l.odd<.45f))continue;const Part& p=l.part[partOf(a,r.at.z)];if(!p.known)continue;const V o=p.o+p.q.rotate(r.at+V{0,1,0})-eye;const float d=len(o);if(d<34)far[i]=d*(inView(o,1.2f,d*d)?.5f:1.f)-(r.how==Standing?9:0);}
 const int room_=mn(rough?looseMost-inUse:2,mn(looseMost-inUse,Dolls::busiest-Dolls::awake-4));for(int k=0;k<room_;k++){int best=-1;float d=1e8f;for(int i=0;i<l.n+l.crew;i++)if(far[i]<d)d=far[i],best=i;if(best<0)break;far[best]=1e9f;auto& r=l.r[best];if(r.how==Standing)r.how=Loose;if(loosen(l,best,partOf(a,r.at.z),r.hurt?.15f:1.1f))r.since=simTick;}
}
// ---- Getting out ---------------------------------------------------------------------
struct Exit {V at,out;bool steps;};
static bool exits(const Load& l,const A::State& a,int part,V from,U who,Exit& e){
 float best=1e9f;const int m=l.model;const Part& s=l.part[part];const float fl_=from.y,R=A::cabin[m].half;
 auto offer=[&](V p,V out,bool steps){if(partOf(a,p.z-(part?0:.02f))!=part&&!(a.snapped&&ab(p.z-a.seam)<.3f))return;const float d=ab(p.z-from.z)+1.5f*rnd(who+U(ab(p.z)*10));if(d>=best)return;if(!steps){const V q=s.o+s.q.rotate(p+out*1.1f);const float g=groundY(q+V{0,1.3f,0},8.f);if(g<-900||!body({q.x,g,q.z}))return;}best=d;e={p,out,steps};};
 const auto& d=A::doorway[m];if(d.kind&&A::doorOpen(a)&&ab(d.sill-fl_)<.5f)offer({-R,fl_,d.z},{-1,0,0},A::stepsDown(a));
 if(a.crashed){if(a.snapped&&a.seam<A::cabinEnd[m]+.3f)offer({0,fl_,a.seam+(part?.05f:-.05f)},{0,0,part?-1.f:1.f},false);
  for(int i=0;i<a.tears;i++){const auto& h=a.hole[i];if(h.h.y>.62f&&h.h.z>.40f&&ab(h.p.x)>R*.5f&&h.p.y-h.h.y<fl_+.55f&&h.p.y>fl_)offer({h.p.x<0?-R:R,fl_,h.p.z},{h.p.x<0?-1.f:1.f,0,0},false);}}
 return best<1e8f;
}
// Whoever sits further in waits for those between them and the aisle.
static bool shutIn(const Load& l,int i){const auto& r=l.r[i];if(i>=l.n)return false;for(int j=i>12?i-12:0;j<l.n&&j<i+12;j++){const auto& o=l.r[j];if(j!=i&&o.how==Belted&&!o.hurt&&ab(o.at.z-r.at.z)<.3f&&ab(o.at.y-r.at.y)<.5f&&o.at.x*r.at.x>0&&ab(o.at.x)<ab(r.at.x))return true;}return false;}
static bool wayClear(const Load& l,int self,V p,V dir){for(int i=0;i<l.n+l.crew;i++)if(i!=self&&l.r[i].how==Going_&&l.r[i].wait<=0&&l.r[i].leg<4&&(l.r[i].leg>0||l.r[self].leg==0)&&dot(l.r[i].f,dir)>-.4f){const V o=l.r[i].at-p;if(ab(o.y)<1&&dot(o,o)<.62f*.62f&&dot(o,dir)>.05f)return false;}return true;}
static void land(Load& l,int i,V p,V f,const A::State& a,bool calm){
 auto& r=l.r[i];Soul* n=count<most-20?born(p,level(f),Phys::mix(r.who+simTick)&0x3fffffffu|0x20000000u,F::Civilian):nullptr;++gotOut;
 if(n){n->seed=r.who;n->look=l.look[i];n->threat=a.p;n->stride=r.stride;if(calm){n->pace=1;n->threat=p+V{60,0,60};toStreet(*n);if(n->state==Leave){n->state=AtPost;n->pose=rnd(r.who)<.5f?Phone:Stand;carry(*n);n->until=simTick+60*60;}}
  else{n->fear=1;n->state=Flee;n->until=simTick+60*10;n->speed=2.7f+1.7f*rnd(r.who+5);n->pace=1.2f;if(World::wet&&World::under(p,1.f)>.35f)throwDown(*n,level(f)*1.5f,0);else if(rnd(r.who+91)<.22f)throwDown(*n,level(f)*2.2f+V{0,.4f,0},3);++fled;}}
 letGo(r);r.how=Nobody;
}
static void leave(Load& l,const A::State& a){
 const bool wreck=a.crashed&&l.rest>2.4f,parked=!a.crashed&&a.grounded&&l.flown&&len(a.v)<.6f&&A::stepsDown(a);int going=0;for(int i=0;i<l.n+l.crew;i++)going+=l.r[i].how==Going_;
 if((wreck||parked)&&going<walkersMost&&simTick%(wreck?11:26)==0){
  const int all=l.n+l.crew,from=int(rnd(U(simTick)*3u+7)*all);
  for(int j=0;j<all;j++){const int i=(from+j)%all;auto& r=l.r[i];if((r.how!=Belted&&r.how!=Standing)||r.doll||r.hurt||shutIn(l,i)||(going&&atControls(l,i)))continue; // the crew sees everybody off first
   const int part=partOf(a,r.at.z);const Part& s=l.part[part];if(!s.known)continue;
   Exit e;if(s.q.y.y>.88f&&exits(l,a,part,r.at,r.who,e)){r.how=Going_;r.leg=0;r.fast=wreck;r.wait=.6f;r.pace=0;r.to={e.at.x,e.steps?1.f:0.f,e.at.z};r.hold=e.out;break;}
   // No way through that anyone could walk: they climb out where they can, and nobody has to watch it done.
   if(wreck&&!A::has(a,0)){const V o=s.o+s.q.rotate(r.at+V{0,1,0});const V side=level(s.q.x*(r.at.x<0?-1.f:1.f)+V{.001f,0,0});for(int k=0;k<4;k++){V q=o+side*((k&1?-1.f:1.f)*(A::cabin[l.model].half+.9f+.6f*(k/2)));const float y=groundY(q+V{0,1.5f,0},7);if(y<-900)continue;q.y=y;if(!body(q))continue;r.fast=1;land(l,i,q,q-o,a,false);return;}}
   if(j>40)break;}
 }
 for(int i=0;i<l.n+l.crew;i++){auto& r=l.r[i];if(r.how!=Going_)continue;const int part=partOf(a,r.at.z);const Part& s=l.part[part];if(r.leg<3&&((!wreck&&!parked)||(!r.fast&&!A::stepsDown(a)))){if(i<l.n&&r.leg==0){r.how=Belted;}r.pace=0;if(r.leg)continue;continue;}
  if(r.wait>0){r.wait-=1/60.f;if(r.wait<=0&&!wayClear(l,i,{r.at.x*.4f,r.at.y,r.at.z},{-r.at.x,0,.01f}))r.wait=.25f;continue;}
  const V out=r.hold;const bool steps=r.to.y>.5f;
  if(r.leg==4){ // through the air, or down the steps or the slide
   if(steps){const auto& d=A::doorway[l.model];const float v=d.kind==2?3.2f:.95f;r.at.x-=v/60;const float y=A::stepsAt(a,{r.at.x,0,d.z});r.pace=d.kind==2?0:v;r.stride+=F::stride(v/60,v,1);if(y>-999)r.at.y=y;if((-r.at.x-d.edge)/d.run>.98f||y<-999){const V w=s.o+s.q.rotate(r.at+V{-.35f,0,0});const float g=groundY(w+V{0,.6f,0},2.5f);land(l,i,{w.x,g>-900?g:w.y,w.z},s.q.rotate({-1,0,0}),a,!r.fast);}continue;}
   r.loose+=1/60.f;const V from=s.o+s.q.rotate(r.at);const float drop=mx(.05f,from.y-r.turn.y),T=.30f+__builtin_sqrtf(2*drop/9.81f);if(r.loose>=T)land(l,i,{r.turn.x,r.turn.y,r.turn.z},s.q.rotate(out),a,false);continue;}
  const V goal=r.leg==0?V{0,r.at.y,r.at.z}:r.leg<=1?V{0,r.at.y,r.to.z}:V{out.x!=0?r.to.x+out.x*.15f:0,r.at.y,r.to.z+out.z*.15f};V d=goal-r.at;d.y=0;const float dist=len(d);
  if(dist<.05f){if(r.leg<2){++r.leg;continue;}
   if(steps){r.leg=4;continue;}const V q=s.o+s.q.rotate(r.at+out*(.95f+.7f*rnd(r.who+3))+V{0,1.3f,0}+V{0,0,out.x!=0?.8f*(rnd(r.who+9)-.5f):0});const float g=groundY(q,9);if(g<-900){r.how=i<l.n?Belted:Standing;continue;}r.leg=4;r.loose=0;r.turn={q.x,g,q.z,1};continue;}
  d=d/dist;if(atControls(l,i)&&l.model!=7){const float z0=A::cabin[l.model].z0;r.at.y+=clamp((r.at.z<z0+.05f?A::fore[l.model].floor:A::cabin[l.model].floor)-r.at.y,-.03f,.03f);}const float want=r.fast?(r.leg==0?.9f:1.9f+.6f*rnd(r.who)):1.05f;const bool clear_=wayClear(l,i,r.at,d);r.pace+=clamp((clear_?want:0)-r.pace,-.12f,.05f);const float step_=mn(dist,r.pace/60);r.at+=d*step_;r.stride+=F::stride(step_,mx(.3f,r.pace),1);V f=r.f+(d-r.f)*.16f;r.f=norm(f+V{.0001f,0,0});}
}
// ---- Every tick ------------------------------------------------------------------------
static void tend(Load& l,const A::State& a){
 l.last=simTick;l.age=a.age;const bool changed=a.tears!=l.tears||a.snapped!=(l.part[1].known?1:0)||a.looseCount;feelIt(l,a);leave(l,a);const float t=Actors::clockTime;
 for(int i=0;i<l.n+l.crew;i++){
  auto& r=l.r[i];if(r.how==Nobody)continue;
  if(r.how==Flung){ // still strapped to a chair that has gone its own way
   const A::Debris* b=nullptr;for(int k=0;k<a.looseCount;k++)if(a.fittings[k].item==U(i))b=&a.fittings[k].body;if(!b||!r.doll||!Dolls::alive(r.doll)){letGo(r);r.how=Nobody;continue;}
   auto& d=Dolls::doll[r.doll-1];Dolls::keep(r.doll);const auto q=b->orient();const float v=len(b->v);
   if(b->away==A::inCabin){ // still aboard: over and over with the seat, until it lies still and somebody can undo the belt
    const auto& s=l.part[0];const auto o=A::together(s.q,q);r.at={b->p.x,r.at.y,b->p.z};d.heldAt=s.q.rotate(b->p+q.rotate(r.hold));d.heldTurn=spinOf_(o)*r.turn;d.pull=s.q.rotate(A::limit(s.pull,200));d.swift=len(s.spin)*ab(b->p.z)+v;d.flail=r.hurt?0:1;d.tone=r.hurt?mn(d.tone,.14f):.8f;
    if(d.jam>2||(!r.hurt&&a.crashed&&l.rest>1.5f&&b->quiet>40)){d.held=false;d.flail=0;r.how=Loose;r.since=simTick;}continue;}
   if(d.owner){const auto& s=l.part[0];Dolls::toWorld(d,s.o,cross(s.spin,d.p[0])+s.v,v);d.held=true;d.tone=mn(d.tone,.6f);r.hurt=1;++thrownOut;}
d.heldAt=b->p+q.rotate(r.hold);d.heldTurn=spinOf_(q)*r.turn;d.swift=v;d.asleep=b->away==2&&d.age>9;if(d.jam>2)unstrap(l,i,q.rotate(r.f));continue;}
  if(i==l.n&&atControls(l,i)&&r.how==Belted&&!r.hurt&&!r.doll&&a.pilot){ // up, and out to the cabin
   r.how=Standing;r.pace=0;r.at={0,A::cabin[a.model].floor,A::cabin[a.model].z0+.55f};if(a.model==7)r.at={0,.4f,A::cabin[7].z0+4.2f};r.to=r.at;r.f={0,0,1};}
  const int part=partOf(a,r.at.z);const Part& s=l.part[part];if(!s.known)continue;
  if(atControls(l,i)&&(r.how==Belted||r.how==Out)&&A::emptySkinOf(a,r.at+V{0,.55f,0})){eject(l,i,part,s.q.rotate(norm(V{r.at.x,.3f,-.3f}))*(3+4*rnd(r.who+simTick)));continue;}
  if(i<l.n&&(r.how==Belted||r.how==Out)&&(changed||(simTick+i)%8==0)&&!bolted(a,i)){
   int k=-1;for(int j=0;j<a.looseCount;j++)if(a.fittings[j].item==U(i))k=j;
   if(k<0){eject(l,i,part,s.q.rotate(norm(V{r.at.x,.2f,0}))*(3+4*rnd(r.who+simTick)));continue;}
   const auto& b=a.fittings[k].body;if(b.away==A::inCabin&&!part){if(!r.hurt&&rnd(r.who+simTick)<.35f)r.hurt=1;if(!r.doll&&!loosen(l,i,part,.8f)){letGo(r);r.how=Nobody;continue;}auto& d=Dolls::doll[r.doll-1];d.held=true;r.hold-=A::centreOfSeat[l.model][i];r.how=Flung;const auto q=b.orient();d.heldAt=s.q.rotate(b.p+q.rotate(r.hold));continue;}
   r.hurt=1;if(!r.doll&&!loosen(l,i,part,.5f)){letGo(r);r.how=Nobody;continue;}
   // From here on in the world's own terms.
   auto& d=Dolls::doll[r.doll-1];r.hold+=V{}-A::centreOfSeat[l.model][i];Dolls::toWorld(d,s.o,b.v,len(b.v));d.held=true;d.tone=.5f;r.how=Flung;const auto q=b.orient();d.heldAt=b.p+q.rotate(r.hold);d.heldTurn=spinOf_(q)*r.turn;++thrownOut;continue;}
  const float near_=clamp(1.15f-len(r.at-l.where)*.04f,.0f,1)*(l.hitAt&&U(simTick)-l.hitAt<600?.25f:0),nerve=.72f+.5f*rnd(r.who+3),want=clamp((l.fear+near_)*nerve,0,1);r.fear+=(want-r.fear)*(want>r.fear?.045f:.006f);
  if(r.doll){
   if(!Dolls::alive(r.doll)){r.doll=0;continue;}auto& d=Dolls::doll[r.doll-1];Dolls::keep(r.doll);V g=s.pull;if(!part&&!d.held)g+=A::airPull(a,s.q.inverse(d.p[0]));const float w=len(g);if(w>260)g=g*(260/w);d.pull=s.q.rotate(g);d.flail=d.held&&!r.hurt?mx(l.odd,mn(1,l.jolt*.12f))*F::ramp(.1f,.5f,r.fear+l.odd):0;if(d.flail>.05f)d.tone=mx(d.tone,.8f);if(d.asleep&&len(d.pull-r.lay)>4.5f)Dolls::wake(r.doll);if(!d.asleep)r.lay=d.pull;d.swift=len(s.spin)*ab(r.at.z);const U since=simTick-r.since;if(r.hurt)d.tone=mn(d.tone,.14f);
   if(d.held){d.heldAt=s.q.rotate(r.hold);d.heldTurn=spinOf_(s.q)*r.turn;
    if(r.hurt){r.how=Out;if((since>90&&d.quiet>20)||since>420)keepStill(l,i,part);}
    else if(since>50){r.loose-=1/55.f;if(r.loose<=0){Dolls::drop(r.doll);r.doll=0;}}}
   else{ // on their feet when it happened
    const V p=s.q.inverse(d.p[0]);const float out=__builtin_sqrtf(p.x*p.x+p.y*p.y);r.at={p.x,r.at.y,p.z};const float wall_=A::wallAt(a,p);if(out>wall_+.65f||(a.tears&&out>wall_-.2f&&A::emptySkinOf(a,p*1.f+V{p.x,p.y,0}*(.35f/mx(.3f,out))))||(a.snapped&&(p.z>a.seam)!=(part>0))||p.y<r.at.y-1.2f){eject(l,i,part,{});continue;}
    if(d.jammed>4){r.hurt=1;for(auto& v:d.v)v=v*.2f;if(keepStill(l,i,part))continue;}
    if(d.asleep||since>500){const bool flat=s.felt.y>.72f*len(s.felt);if(r.hurt&&!l.of->grounded&&!l.of->crashed);else if(r.hurt)keepStill(l,i,part);else if(l.jolt<.4f&&flat&&l.odd<.1f&&(p.y-r.at.y<1.1f)){const V f=s.q.inverse(F::turned(d.q[F::Trunk],{1,0,0})),y=s.q.inverse(F::turned(d.q[F::Trunk],{0,1,0}));r.leg=f.y<0;V h=r.leg?y:-y;h.y=0;r.f=norm(h+V{.0001f,0,0});if(keepStill(l,i,part)){r.how=Standing;r.loose=1;r.wait=1;r.to=r.at;}}}}
   continue;}
  if(r.how==Standing&&!a.crashed&&!a.grounded&&!part){const V blow=A::airPull(a,r.at+V{0,.9f,0});const float gale=len(blow),side=__builtin_sqrtf(s.felt.x*s.felt.x+s.felt.z*s.felt.z);const bool lost_=s.felt.y<3.f||side>.62f*mx(.1f,s.felt.y)+1.2f;
   if((gale>6||lost_)&&(gale>9||Dolls::awake<Dolls::busiest-3)&&loosen(l,i,part,1.0f,s.q.rotate(blow)*.02f)){r.how=Loose;r.wait=0;r.since=simTick;r.fear=1;continue;}
   if(gale>1.5f)r.fear=mx(r.fear,.8f);}
  if(r.how==Standing){
   if(r.wait>0){r.wait-=1/118.f;if(r.loose>0&&(r.loose-=1/30.f)<=0&&r.still>=0){still[r.still].used=false;r.still=-1;}if(r.wait<=0)r.at.x=r.at.x*.5f;continue;}
   // Up and down the aisle while all is well.
   V d=r.to-r.at;d.y=0;const float far=len(d);if(l.fear<.3f&&!a.grounded&&far>.08f){d=d/far;r.pace+=clamp(.75f-r.pace,-.05f,.03f);r.at+=d*(r.pace/60);r.stride+=F::stride(r.pace/60,r.pace,1);r.f=norm(r.f+(d-r.f)*.12f+V{.0002f,0,0});}
   else{r.pace*=.8f;if(ab(r.at.x)>.02f)r.at.x*=.97f;if(l.fear<.3f&&(simTick+r.who)%700==0){const float z=r.at.z+(rnd(r.who+simTick)-.5f)*7;r.to={0,r.at.y,clamp(z,A::cabin[l.model].z0+.5f,A::cabinEnd[l.model]-.5f)};}}}
 }
 (void)t;
}
// Three of the most frightened nearby are heard, like anyone in the street.
static void cries(){
 heardN=0;if(!load)return;const V e=eyeOf(0);
 for(int k=0;k<loads;k++){auto& l=load[k];if(!l.of||l.fear<.35f)continue;for(int n=0;n<l.n&&heardN<6;n++){const int i=int((U(n)*37u+simTick/40u*11u)%U(l.n));auto& r=l.r[i];if(r.how!=Belted||r.hurt||r.fear<.45f)continue;const Part& s=l.part[partOf(*l.of,r.at.z)];if(!s.known)continue;const V p=s.o+s.q.rotate(r.at);if(len(p-e)>14)continue;Soul& q=heard[heardN++];q.key=r.who|0x40000000u;q.seed=r.who;q.p=p;q.look=l.look[i];q.state=r.fear>.8f?Startled:Flee;q.since=l.hitAt;q.open=0;}}
}
static void step(){
 if(!mapMode)return;const double t0=now();if(!load){load=(Load*)make<B>(sizeof(Load)*loads);memset((void*)load,0,sizeof(Load)*loads);still=(Still*)make<B>(sizeof(Still)*stills);memset((void*)still,0,sizeof(Still)*stills);for(int i=0;i<loads;i++){for(auto& r:load[i].r)r.still=-1;for(int k=0;k<3;k++)owners[i][k]={load+i,k};}}
 for(int i=0;i<loads;i++)if(load[i].of){auto& l=load[i];const auto& a=*l.of;if(!carries(a)||a.model!=l.model||a.age<l.age||a.age>l.age+4||away(a.p)>A::length(a.model)+160)empty(l);}
 // Those the players are aboard first; then whichever stand or fly nearest.
 for(int i=0;i<A::totalPlanes();i++){const auto& a=A::at(i);if(!carries(a))continue;const float d=away(a.p)-A::length(a.model)*.5f;if(d>70||of(a))continue;int k=-1;float far=d;for(int j=0;j<loads;j++){if(!load[j].of){k=j;break;}const float e=len(load[j].of->p-eyeOf(0))-A::length(load[j].model)*.5f;if(e>far+15&&!A::has(*load[j].of,0)&&!A::has(*load[j].of,1)){far=e;k=j;}}if(k<0)continue;if(load[k].of)empty(load[k]);board(load[k],a,i);}
 for(int i=0;i<loads;i++)if(load[i].of)tend(load[i],*load[i].of);cries();cost+=1000*(now()-t0);
}
// ---- What they look like doing it ---------------------------------------------------------
// Hands on the controls, eyes ahead and now and then on the other seat.
static void flying(const Load& l,const Rider& r,int i,float t,F::Stance& k){
 k=F::sit(t,r.who,.475f/l.look[i].tall);const bool yoke=l.model==1||l.model==6;const float in=r.at.x<0?1.f:-1.f; // the other seat is that way
 const float pull=l.of->pitchRate,turn=l.of->rollRate,shake=.012f*l.bump*sinf(t*31+i);
 if(yoke)for(int j=0;j<2;j++)F::reach(k,j,{.18f,1.13f+(j?1.f:-1.f)*.05f*clamp(turn,-1,1)+shake,.56f-.05f*clamp(pull,-1,1)},.4f,.1f,.95f);
 else{const int out=in>0?0:1;F::reach(k,out,{.40f,1.09f+shake,.50f},.35f,1.2f,.95f);if(r.fear>.35f)F::reach(k,1-out,{.30f,1.12f,.54f},.35f,1.2f,.9f);}
 for(int j=0;j<2;j++)k.shrug[j]=.02f*r.fear;k.lean=.03f+.10f*r.fear;k.nod=.06f+.12f*(sinf(t*.23f+r.who%7)>.55f);const float look=sinf(t*.17f+r.who%11);
 k.yaw=look>.72f?in*-.0f+(in>0?.75f:-.75f):.10f*sinf(t*.6f+r.who%5);k.gaze=k.yaw;if(r.fear>.25f)F::feel(k,r.fear>.7f?F::Scared:F::Straining,t,r.who);
}
static void posture(const Load& l,const Rider& r,int i,float t,F::Stance& k,Kit& held){
 const F::Look& look=l.look[i];const Part& s=l.part[partOf(*l.of,r.at.z)];const V side=cross(r.f,V{0,1,0});
 const float back_=clamp(feltTo(s.felt,r.f),-1.6f,1.6f),tip=clamp(feltTo(s.felt,side),-1.4f,1.4f),light=feltTo(s.felt,{0,1,0});
 if(r.how==Standing||r.how==Loose){
  k=r.pace>.1f?F::walk(r.stride,r.pace,.9f,r.who,look.woman>.5f):F::stand(t,r.who);const float f=F::ramp(.22f,.45f,r.fear);
  if(f>0){F::Stance g=k;const float hip=.80f-.16f*r.fear;for(int j=0;j<2;j++){F::leg(g,j,j?-.16f:.20f,F::ankleHigh,hip,0);g.splay[j]=.12f;F::reach(g,j,{.10f+.03f*sinf(t*3+j),1.14f,.42f},.7f,1.2f,1.1f);}g.sink=F::hipHigh-hip;g.lean=.22f+.03f*sinf(t*7);g.yaw=.7f*sinf(t*1.3f+r.who%9);F::feel(g,r.fear>.6f?F::Scared:F::Straining,t,r.who);k=F::mix(k,g,f);}
  k.sway-=.12f*tip;k.lean-=.10f*back_;return;}
 if(atControls(l,i)&&r.at.z<A::cabin[l.model].z0){flying(l,r,i,t,k);k.sway-=.12f*tip;k.cock+=.08f*tip;k.lean+=back_<0?-.25f*back_:0;if(r.hurt){F::feel(k,F::Hurt,t,r.who);k.nod=.7f;k.lids=1;k.lean+=.25f;}(void)light;return;}
 k=F::sit(t,r.who,.475f/look.tall);const U way=r.who>>7&15;const float calm=1-F::ramp(.10f,.30f,r.fear);
 if(calm>.5f){
  if(way<2){F::read(k,t,r.who);held|=bit(F::Paper);}
  else if(way<5){F::reach(k,1,{.285f,1.165f,.035f},.30f,-1.15f,.9f);k.nod=.42f;k.yaw=0;held|=bit(F::Phone);}
  else if(way<8){k.nod=.34f+.03f*sinf(t*1.1f+r.who%7);k.cock=(r.who>>12&1?.24f:-.24f);k.yaw=0;F::feel(k,F::Asleep,t,r.who);for(int j=0;j<2;j++)F::reach(k,j,{.205f,1.075f,.03f},.3f,1.1f,.6f);}
  else if(way==8){F::sip(k,t,r.who,{.27f,1.09f,.13f});held|=bit(F::Cup);}
  else if(way==9){F::bite(k,t,r.who,{.27f,1.10f,.12f});held|=bit(F::Snack);}
  else if(way<13){const bool first=(r.at.x>0)==(r.who>>13&1);F::converse(k,t,U(ab(r.at.z)*10)+3,first,true);k.yaw=first?.8f:-.8f;k.gaze=k.yaw;}
  else if(way==13){k.yaw=r.at.x*(-r.f.z)>0?.95f:-.95f;k.gaze=k.yaw;k.lean=.03f;} // the view
 }
 // Leaning as the aircraft leans, pressed back or hung forward.
 k.sway-=.17f*tip;k.cock+=.12f*tip;k.lean+=back_>0?-.05f*back_:-.38f*back_;k.nod+=back_<0?-.25f*back_:0;
 if(r.fear>.08f)F::seatPanic(k,t,r.who,r.fear,l.bump);
 if(light<.35f&&(r.fear>.2f||l.odd>.3f)){F::Stance g=k;for(int j=0;j<2;j++)F::reach(g,j,{.12f+(.05f+.16f*l.odd)*sinf(t*(5+3*l.odd)+j*2.1f+r.who%5),1.80f+(.05f+.13f*l.odd)*sinf(t*(6+3*l.odd)+j*1.7f+r.who%7),.30f+.10f*l.odd*cosf(t*7+j)},1.0f,.4f,.1f);k=F::mix(k,g,F::ramp(.35f,-.3f,light));} // no weight in their arms
 if(r.hurt){F::feel(k,F::Hurt,t,r.who);k.nod=.6f;k.lids=1;}
}
static void face(F::Stance& k,const Rider& r,float t){if(r.hurt){F::feel(k,F::Hurt,t,r.who);k.lids=1;k.mouth=.22f;}else{F::feel(k,F::Scared,t,r.who);k.mouth=mx(k.mouth,.6f);}}
static void draw(){
 shown=0;if(!mapMode||!load)return;const float t=Actors::clockTime,mixing=clamp(Phys::blend,0,1);
 for(int n=0;n<loads;n++){
  auto& l=load[n];if(!l.of||!l.of->exists)continue;const A::State& a=*l.of;const int m=l.model;const V eye=camera.eye;if(len(a.p-eye)>A::length(m)*.5f+75)continue;const bool open=a.tears||a.snapped||A::doorOpen(a);
  A::Attitude q[3];V o[3];bool in=false;for(int k=0;k<3;k++){if(!l.part[k].known)continue;const A::CrashFX::Frame f(a,k==0?0:k==1?1:A::aftBay);q[k]=f.q;o[k]=f.offset;const V e=q[k].inverse(eye-o[k]);in|=e.x*e.x+e.y*e.y<(A::cabin[m].half+.35f)*(A::cabin[m].half+.35f)&&e.z>(A::fore[m].n?A::deckFront(m)-.6f:A::cabin[m].z0-2.5f)&&e.z<A::cabinEnd[m]+.6f;}
  for(int i=0;i<l.n+l.crew;i++){
   auto& r=l.r[i];if(r.how==Nobody)continue;
   if(r.how==Flung){if(!r.doll||!Dolls::alive(r.doll))continue;F::Limp w=Dolls::shown(r.doll,mixing,1);if(Dolls::doll[r.doll-1].owner)w.hips+=o[0];const V d=w.hips-eye;const float far=dot(d,d);if(far>150*150||!inView(d,1.4f,far))continue;F::Stance k;face(k,r,t);F::add(w.hips-V{0,.9f,0},{1,0,0},{0,1,0},l.look[i],k,1);F::slack(w);++shown;continue;}
   const bool seen=!in&&atControls(l,i)&&r.at.z<A::cabin[m].z0; // through the windscreen
   if(!in&&!open&&!seen&&!(r.how==Going_&&r.leg==4))continue;const int part=partOf(a,r.at.z);if(!l.part[part].known)continue;
   if(!in&&!a.snapped&&r.leg!=4&&!seen){bool near_=A::doorOpen(a)&&ab(r.at.z-A::doorway[m].z)<3;for(int h=0;h<a.tears&&!near_;h++)near_=ab(a.hole[h].p.z-r.at.z)<a.hole[h].h.z+3.2f&&ab(a.hole[h].p.y-r.at.y-1)<a.hole[h].h.y+2;if(!near_)continue;}
   const auto& Q=q[part];V foot=o[part]+Q.rotate(r.at),f=Q.rotate(r.f),up=Q.y;const V d=foot+up*.95f-eye;const float far=dot(d,d);if(far>58*58||!inView(d,1.25f,far))continue;if(len(d+up*.55f)<.42f||far<.30f*.30f)continue;
   F::Stance k;Kit held=0;const F::Limp* hang=nullptr;F::Limp w;
   if(r.how==Going_){
    if(r.leg==4&&r.to.y<.5f){const V to{r.turn.x,r.turn.y,r.turn.z};const float T=.30f+__builtin_sqrtf(2*mx(.05f,foot.y-to.y)/9.81f),u=clamp(r.loose/T,0,1);foot=V{foot.x+(to.x-foot.x)*u,foot.y+(to.y-foot.y)*u*u+.35f*4*u*(1-u)*.5f,foot.z+(to.z-foot.z)*u};f=level(Q.rotate(r.hold));up={0,1,0};k=F::stand(t,r.who);for(int j=0;j<2;j++){F::leg(k,j,.10f+.14f*j,.18f+.06f*j,.80f,-.3f);F::reach(k,j,{.20f,1.55f+.08f*sinf(t*11+j*2),.36f},1,.7f,.1f);}k.sink=.10f;F::feel(k,F::Scared,t,r.who);}
    else if(r.leg==4&&r.pace<.1f){k=F::sit(t,r.who,.10f);k.lean=-.35f;for(int j=0;j<2;j++){F::reach(k,j,{.165f,1.22f,-.06f},.7f,.6f,.45f);k.thigh[j]=1.45f;k.knee[j]=.12f;k.foot[j]=.1f;}f=Q.rotate({-1,0,0});F::feel(k,F::Shocked,t,r.who);}
    else if(r.wait>0){posture(l,r,i,t,k,held);held=0;const F::Stance g=F::stand(t,r.who);k=F::mix(k,g,F::ramp(.6f,.05f,r.wait));}
    else{k=r.pace>.1f?F::walk(r.stride,r.pace,1.1f,r.who,l.look[i].woman>.5f):F::stand(t,r.who);if(r.fast){F::bolt(k,t,r.who,r.stride);F::feel(k,F::Scared,t,r.who);}}
   }else if(r.how==Standing&&r.wait>0){one.seed=r.who;one.look=l.look[i];one.prone=r.leg;one.f=r.f;V p=r.at,g=r.f,y={0,1,0};k=rising(one,1-r.wait,t,p,g,y);foot=o[part]+Q.rotate(p);f=Q.rotate(g);up=Q.rotate(y);}
   else posture(l,r,i,t,k,held);
   if(r.doll&&Dolls::alive(r.doll)){w=Dolls::shown(r.doll,mixing,F::ramp(0,1,r.loose));w.hips+=o[part];hang=&w;if(r.loose>.5f){face(k,r,t);held=0;}}
   else if(r.still>=0){const auto& u=still[r.still];const Spin z=spinOf_(Q);w.w=r.how==Standing?F::ramp(0,1,r.loose):1;w.hips=o[part]+Q.rotate(u.hips);for(U b=0;b<limbs;b++)w.q[b]=z*u.q[b];hang=&w;face(k,r,t);held=0;}
   if((U(simTick)+r.who*7u)%(170u+r.who%130u)<8u)k.lids=1;
   F::Look& look_=l.look[i];const Kit was=look_.kit;look_.kit|=held;grip(k,look_,r.pace);F::add(foot,f,up,look_,k,in?0:.35f);if(hang)F::slack(*hang);look_.kit=was;++shown;
  }}
 worn_=mx(worn_,shown);
}
}
