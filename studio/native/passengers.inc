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
enum How:B {Nobody,Belted,Out,Standing,Loose,Flung,Going_,Crawling}; // Out: slumped for good. Flung: gone, chair and all
struct Catch {V point[2];int seat[2];float age,fatigue,step;U mask,retry;};
struct Rider {Catch hands;int via;U review;bool trapped;U who;B how,hurt,leg,fast,side,free,shot;short still,doll;float fear,loose,wait,stride,pace,toss;U since;V at,f,hold,to,lay;Spin turn;int fitting;B tear,gone;B away,tried;U awayAt;float grit;};
struct Body {int doll,part;V p[3],v;Phys::Basis q[3];};
struct Part {A::Attitude q;V o,v,acc,felt,spin,pull;bool known;float slam,worst;}; // the hull, the tail, and what lay between
struct CabinDrop {V at,v;float floor,size,seed,stop;U born;int part;};
struct Load {CabinDrop spray[128];U nextDrop;const A::State* of;int model,age,n,tears,impacts,crew,forced;U last,jolted,hitAt,edge;bool flown;float fear,bump,jolt,rest,odd;V where;A::Ride ride;Part part[3];Rider r[room];F::Look look[room];Body body[looseMost+walkersMost+24];int bodies;
 B dropped[room],firm[chairsMost],open[240],trolley;float strain[240];U masks;struct Hang {V d,v;} mask[24];V cart;}; // what has come loose: cabin_things.inc
struct Still {bool used;V hips;Spin q[limbs];U gone;V off[4];}; // gone, off: what has come off them, and where it lies
struct Owner {Load* l;int part;};
static Load* load;static Still* still;static Owner owners[loads][3];static Soul heard[6];static Soul one;static int heardN,shown,thrownOut,gotOut,worn_;static double cost;
static Spin spinOf_(const A::Attitude& q){return F::spinOf({q.x,q.y,q.z});}
// Wrecks the player has gone away from: by the time they are back nobody is left inside.
struct Left {const A::State* of;int age;};static Left behind[8];static int behindAt;
static bool leftBehind(const A::State& a){for(auto& q:behind)if(q.of==&a){if(a.crashed&&a.age>=q.age)return true;q.of=nullptr;}return false;}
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
static void forget(Load& l);
static void empty(Load& l){forget(l);for(auto& r:l.r)letGo(r);l.of=nullptr;l.n=0;}
static void clear(){if(load)for(int i=0;i<loads;i++)empty(load[i]);heardN=0;}
static void board(Load& l,const A::State& a,int index){
 for(auto& r:l.r)letGo(r);memset((void*)&l,0,sizeof l);l.of=&a;l.model=a.model;l.age=a.age;l.tears=a.tears;l.impacts=a.impacts;l.n=int(A::chairs[a.model].n);l.last=simTick;l.flown=!a.grounded;
 const U salt=Phys::mix(U(index)*7919u+U(a.model)*31u+U(a.livery)*5u+11u);const float full=l.n<20?.6f:.84f;
 for(int j=0;j<l.n;j++){
  auto& r=l.r[j];r.still=-1;const U h=Phys::mix(salt+U(j)*613u);if(rnd(h)>full)continue;r.who=h|1u;r.how=Belted;r.free=rnd(h+29)<.24f;const V c=A::centreOfSeat[a.model][j];const float w=facing(a.model,j);r.f={0,0,w};r.at={c.x,floorOf(a.model,j),c.z+.035f*w};
  const float k=rnd(h+17);l.look[j]=F::dress(r.who,k<.24f?F::Smartly:F::Civilian,true);l.look[j].kit&=~(bit(F::Shopping)|bit(F::MedBag));
 }
 for(int j=l.n;j<room;j++)l.r[j].still=-1;
 // Two of them at the controls. The one on the left gives up the seat to a player.
 l.crew=0;if(A::fore[a.model].n&&ab(A::fleet[a.model].spec.eye.x)>.2f){const V e=A::fleet[a.model].spec.eye;l.crew=flyers;for(int k=0;k<flyers;k++){auto& r=l.r[l.n+k];const U h=Phys::mix(salt+U(k)*1213u+9u);r.who=h|1u;r.how=k||(!A::has(a,0)&&!A::has(a,1))?Belted:Nobody;r.at={k?-e.x:e.x,e.y-1.195f,e.z+.09f};r.f={0,0,-1};r.to=r.at;l.look[l.n+k]=F::dress(r.who,F::Officer,true);l.look[l.n+k].wear&=~U(F::Wool);}}
 for(int j=0;j<l.n;j++)l.firm[j]=1;
 if(l.n<60)return;
 {const auto& c=A::cabin[a.model];const V h=A::thingHalf[A::Trolley];l.trolley=1;l.cart={0,c.floor+h.y,A::cabinEnd[a.model]-h.z-.12f};}
 float z0=1e9f,z1=-1e9f;int a0=0,a1=0;for(int j=0;j<l.n;j++){const V c=A::centreOfSeat[a.model][j];if(c.z<z0)z0=c.z,a0=j;if(c.z>z1)z1=c.z,a1=j;}
 const float spots[]={z0-.95f,z0+(z1-z0)*.38f,z0+(z1-z0)*.66f,z1+.85f};
 for(int k=0;k<crewMost-flyers;k++){auto& r=l.r[l.n+l.crew+k];const U h=Phys::mix(salt+U(k)*977u+5u);r.who=h|1u;r.how=Standing;const float z=clamp(spots[k],A::cabin[a.model].z0+.35f,A::cabinEnd[a.model]-1.35f);int by=0;float best=1e9f;for(int j=0;j<l.n;j++){const float d=ab(A::centreOfSeat[a.model][j].z-z)+(k&1?A::centreOfSeat[a.model][j].y:-A::centreOfSeat[a.model][j].y)*.01f;if(d<best)best=d,by=j;}r.at={0,floorOf(a.model,by),z};r.to=r.at;r.f={0,0,k&1?-1.f:1.f};l.look[l.n+l.crew+k]=F::dress(r.who,F::Steward,true);}
 (void)a0;(void)a1;l.crew+=crewMost-flyers;
}
// ---- What a loose body in the cabin runs into ----------------------------------
static bool bolted(const A::State& a,int j){for(int t=0;t<a.looseCount;t++)if(a.fittings[t].item==U(j))return false;return !A::cutOut(a,{A::centreOfSeat[a.model][j],0,0});}

// What a seat is made of, where it stands: the cushion, the back with its screen
// and table, the head rest, the arm rests and what it stands on.
struct SeatBox {V c,h;B what;};enum SeatPart:B {Cushion,Back,HeadRest,ArmRest,Stand_};
static int seatBoxes(int m,int j,SeatBox* out){
 const V c=A::centreOfSeat[m][j],e=A::extentOfSeat[m][j];const float to=-facing(m,j),z=c.z-.0315f*to,y=c.y-e.y,w=2*(e.x-.0445f),h=e.y/.57f;int n=0;
 auto put=[&](float x,float y0,float y1,float b0,float b1,float half,B what){out[n++]={{c.x+x,y+(y0+y1)*.5f,z+(b0+b1)*.5f*to},{half,(y1-y0)*.5f,(b1-b0)*.5f},what};};
 put(0,.325f,.482f,-.27f,.20f,w*.49f,Cushion);put(0,.36f*h,1.06f*h,.150f,.334f,w*.485f,Back);put(0,1.04f*h,1.135f*h,.165f,.295f,w*.37f,HeadRest);
 for(int s=-1;s<2;s+=2)put(s*(w*.5f+.022f),.385f,.648f,-.17f,.23f,.0225f,ArmRest);put(0,0,.33f,-.12f,.16f,w*.34f,Stand_);return n;
}
#include "cabin_grip.inc"
#include "cling.inc"
static int pulledIn,killed;
// How much of the front of the cabin has gone with it.

static int fittings(const Dolls::Doll& d,V mid,V half,Dolls::Near* out,int most_){
 const Owner& w=*(const Owner*)d.owner;const Load& l=*w.l;const A::State& a=*l.of;const Part& s=l.part[w.part];const int m=l.model;const V c=s.q.inverse(mid);const float pad=len(half);int n=0;
 const Phys::Basis turn{s.q.x,s.q.y,s.q.z};
 auto put=[&](V p,V h,const Phys::Basis& b,float grip,bool gives=false){if(n>=most_)return;const V at=s.q.rotate(p),v=cross(s.spin,at);out[n++]={at-v*Dolls::dt,h,v,b,false,grip,gives};};
 // The floor under them, or none if that has gone.
 const float fl_=d.deck;
 const float R=A::cabin[m].half,z0=A::cabin[m].z0,z1=a.snapped&&!w.part?mn(a.seam,A::cabinEnd[m]):A::cabinEnd[m],top=fl_+A::cabinAt07(m,{c.x,fl_,c.z}).ceiling;
 // As wide as the hull is there: a deck that stops short of the wall lets people down between the two.
 const float wide=mx(R,mx(A::CabinRush::skin(m,c.z,0),A::CabinRush::skin(m,c.z,3.1416f)))+.2f;
 if(!A::emptySkinOf(a,{c.x,fl_,c.z}))put({0,fl_-.7f,c.z},{wide,.7f,pad+.6f},turn,.55f);
 put({0,top+.55f,c.z},{wide,.6f,pad+.6f},turn,.4f);
 for(int e=-1;e<2;e+=2)for(int k=0;k<5;k++){const float g=(-.75f+.36f*k),x=e*cosf(g),y=sinf(g),skin=mx(.4f,A::CabinRush::skin(m,c.z,atan2f(y,x))-.10f);const V p{x*skin,y*skin,c.z};if(p.y<fl_-.20f*skin||p.y>top+.20f*skin||A::emptySkinOf(a,p))continue;const V r=s.q.rotate({x,y,0}),u=s.q.rotate({-y,x,0});put({x*(skin+.5f),y*(skin+.5f),c.z},{.5f,.21f*skin+.05f,pad+.6f},Phys::Basis{r,u,s.q.z},.4f);}
 if(c.z-pad<z0)put({0,0,z0-.3f},{R,R,.3f},turn,.4f);if(c.z+pad>z1&&!a.snapped)put({0,0,z1+.3f},{R,R,.3f},turn,.4f);
 for(int j=0;j<a.looseCount;j++){const auto& g=a.fittings[j];const auto& b=g.body;if(b.away!=A::inCabin||partOf(a,b.pivot.z)!=w.part||ab(b.p.z-c.z)>pad+.6f||ab(b.p.x-c.x)>pad+.6f||ab(b.p.y-c.y)>pad+.7f)continue;if(d.held){const V o=b.p-s.q.inverse(d.p[0]);if(dot(o,o)<.55f)continue;}
  const auto o=A::together(s.q,b.orient());const V e=A::seatHalf(a,g);const float way=facing(m,int(g.item));auto bit_=[&](V at_,V h){const V at=s.q.rotate(b.p)+o.rotate(at_),v=cross(s.spin,at)+s.q.rotate(b.v+cross(b.omega,b.orient().rotate(at_)));if(n<most_)out[n++]={at-v*Dolls::dt,h,v,{o.x,o.y,o.z},false,.45f,true};};
  if(g.part)bit_({},e*.86f);else{bit_({0,.33f-e.y,.07f*way},{e.x*.8f,.125f,.21f});bit_({0,.79f-e.y,-.225f*way},{e.x*.82f,.37f,.075f});}}
 for(int j=0;j<l.n;j++){const V p=A::centreOfSeat[m][j];if(ab(p.z-c.z)>pad+.4f||ab(p.x-c.x)>pad+.4f||ab(p.y-c.y)>pad+.7f||!bolted(a,j))continue;SeatBox box[6];const int k=seatBoxes(m,j,box);
  for(int q=0;q<k;q++){const V o=Phys::mag(box[q].c-c)-box[q].h;if(mx(o.x,mx(o.y,o.z))<pad+.05f)put(box[q].c,box[q].h,turn,q?.42f:.6f);}}
 // Other people: whoever sits there, and whoever else is being thrown about.
 const int self=int(&d-Dolls::doll)+1;
 for(int j=0;j<l.n;j++){const auto& r=l.r[j];if((r.how!=Belted&&r.how!=Out)||r.doll||ab(r.at.z-c.z)>pad+.3f||ab(r.at.x-c.x)>pad+.3f||ab(r.at.y+.8f-c.y)>pad+.7f)continue;put({r.at.x,r.at.y+.82f,r.at.z-.02f*r.f.z},{.15f,.30f,.09f},turn,.3f,true);put({r.at.x,r.at.y+1.24f,r.at.z},{.075f,.10f,.085f},turn,.3f,true);put({r.at.x,r.at.y+.55f,r.at.z+.20f*r.f.z},{.15f,.05f,.18f},turn,.3f,true);}
 for(int j=0;j<l.bodies;j++){const auto& b=l.body[j];if(b.doll==self||b.part!=w.part)continue;for(int k=0;k<3;k++){const V o=b.p[k]-mid;if(dot(o,o)>(pad+.3f)*(pad+.3f)||n>=most_)continue;constexpr V half_[3]={{.09f,.10f,.13f},{.08f,.17f,.13f},{.08f,.10f,.07f}};out[n++]={b.p[k]-b.v*Dolls::dt,half_[k],b.v,b.q[k],false,.3f,true};}}
 return n;
}
// ---- From sitting to being thrown about, and back --------------------------------
static bool masked(const Load& l,const Rider& r,int i);
static float feltTo(V felt,V dir){return dot(felt,dir)/9.81f;}
static void posture(const Load& l,const Rider& r,int i,float t,F::Stance& k,Kit& held);
static bool loosen(Load& l,int i,int part,float tone,V kick={}){
 auto& r=l.r[i];if(r.doll&&Dolls::alive(r.doll)){auto& d=Dolls::doll[r.doll-1];d.tone=mx(d.tone,tone);for(auto& v:d.v)v+=kick;r.loose=1;return true;}
 F::Seen q{};Kit held=0;const Part& s=l.part[part];q.foot=s.q.rotate(r.at);q.f=s.q.rotate(r.f);q.up=s.q.y;q.look=l.look[i];posture(l,r,i,Actors::clockTime,q.stance,held);
 if(r.hands.mask)graspPose(l,r,i,q.stance);
 // Out of the seat: the feet come in from under the row in front first.
 if(r.how==Loose&&r.free&&i<l.n&&r.toss>0)for(int e=0;e<2;e++)F::leg(q.stance,e,.30f,F::ankleHigh,.475f/l.look[i].tall+.100f,0);
 const int was=r.still;r.doll=short(Dolls::start(q,kick+cross(s.spin,q.foot),r.who+simTick,tone));if(!r.doll)return false;auto& d=Dolls::doll[r.doll-1];d.owner=&owners[&l-load][part];d.swift=len(s.spin)*len(q.foot);d.about=fittings;d.deck=r.at.y;r.loose=1;
 const Spin back_=F::back(spinOf_(s.q));if(was>=0){const auto& u=still[was];Spin w[limbs];for(U b=0;b<limbs;b++)w[b]=spinOf_(s.q)*u.q[b];Dolls::pose(d,s.q.rotate(u.hips),w);d.detached=u.gone;for(int e=0;e<4;e++)if(u.gone>>Dolls::ends[e]&1){const U b=Dolls::ends[e];const V by=s.q.rotate(u.off[e]);d.p[b]+=by;d.was[b]+=by;d.at[b]+=by;}still[was].used=false;r.still=-1;}
 d.held=r.how==Belted||r.how==Out;r.hold=s.q.inverse(d.p[0]);r.turn=back_*d.q[0];if(d.held){d.heldAt=d.p[0];d.heldTurn=d.q[0];}
 // They begin where they were a moment ago, along with everything about them.
 const V back1=cross(s.spin,q.foot)*-Dolls::dt;d.base+=back1;for(U b=0;b<limbs;b++){d.p[b]+=back1;d.was[b]+=back1;}return true;
}
// A body that has come to rest is kept as it lies, and costs nothing more.
static bool keepStill(Load& l,int i,int part){
 auto& r=l.r[i];if(!r.doll||!Dolls::alive(r.doll))return false;int k=-1;for(int j=0;j<stills;j++)if(!still[j].used){k=j;break;}if(k<0)return false;
 const auto& d=Dolls::doll[r.doll-1];const Part& s=l.part[part];const Spin b=F::back(spinOf_(s.q));auto& u=still[k];u.used=true;u.hips=s.q.inverse(Dolls::hipsOf(d));for(U q=0;q<limbs;q++)u.q[q]=b*d.q[q];u.gone=d.detached;for(int e=0;e<4;e++)u.off[e]=u.gone>>Dolls::ends[e]&1?s.q.inverse(Dolls::separation(d,1,Dolls::ends[e])):V{};Dolls::drop(r.doll);r.doll=0;r.still=short(k);return true;
}
// The part they are in has come off. From here on they are seen from there.
static void follow(Load& l,const Rider& r,int part){
 if(!r.doll||!Dolls::alive(r.doll))return;auto& d=Dolls::doll[r.doll-1];const Owner* w=(const Owner*)d.owner;if(!w||w->part==part||!l.part[part].known)return;
 const V by=l.part[w->part].o-l.part[part].o;d.owner=&owners[&l-load][part];d.base+=by;for(U b=0;b<limbs;b++){d.p[b]+=by;d.was[b]+=by;}
}
// Out of the aircraft for good, and into the world with everybody else.
static void eject(Load& l,int i,int part,V push){
 auto& r=l.r[i];const Part& s=l.part[part];const V arm=s.q.rotate(r.at+V{0,.9f,0}),v=s.v+cross(s.spin,arm)+push;const float pace=len(v);if(!r.doll)loosen(l,i,part,.7f);
 const V at=r.doll?s.o+Dolls::hipsOf(Dolls::doll[r.doll-1]):s.o+arm;Soul* n=count<most-20?born(at-V{0,.9f,0},level(s.q.rotate(r.f)+V{.001f,0,0}),Phys::mix(r.who+simTick)&0x3fffffffu|0x20000000u,F::Civilian):nullptr;
 if(n){n->seed=r.who;n->look=l.look[i];n->state=Down;n->hurt=1;n->tilt=1;n->fear=1;n->loose=1;n->threat=l.of->p;n->until=simTick+60*90;n->v=v;n->dead=r.hurt||(pace>13&&!r.away);if(r.gone)n->bleed=4;++fallen;++thrownOut;
  if(r.doll){auto& d=Dolls::doll[r.doll-1];Dolls::toWorld(d,s.o,s.v+push,mx(0,pace-30));d.tone=.7f;n->doll=r.doll;r.doll=0;}}
 letGo(r);r.how=Nobody;r.away=r.tried=0;
}

// The belt has given, out in the open: a body like any other from here on.
static bool unstrap(Load& l,int i,V f){
 auto& r=l.r[i];if(!r.doll||count>=most-20)return false;auto& d=Dolls::doll[r.doll-1];const V at=Dolls::hipsOf(d);Soul* n=born(at-V{0,.9f,0},level(f+V{.001f,0,0}),Phys::mix(r.who+simTick)&0x3fffffffu|0x20000000u,F::Civilian);if(!n)return false;
 n->seed=r.who;n->look=l.look[i];n->state=Down;n->hurt=1;n->tilt=1;n->fear=1;n->loose=1;n->threat=l.of->p;n->until=simTick+60*90;n->v=d.v[0];n->dead=1;++fallen;d.held=false;d.flail=0;n->doll=r.doll;r.doll=0;letGo(r);r.how=Nobody;return true;
}
// The aircraft has been hit there. Whoever is close by feels it, and those beyond them see it.
static void cabinSpray(Load& l,int part,V p,V dir,float floor,U seed);
static void struck(Load& l,V p,float size,bool blast){
 l.hitAt=simTick;l.where=p;l.fear=mx(l.fear,blast?.95f:.62f);
 for(int i=0;i<l.n+l.crew;i++){auto& r=l.r[i];if(r.how==Nobody||r.how==Flung)continue;const V o=r.at+V{0,.95f,0}-p;const float d=len(o);r.fear=mx(r.fear,clamp(1.25f-d*.055f,0,1)*(blast?1.f:.8f));
  if(!blast||r.how==Going_)continue;const float reach=size+.55f;const int part=partOf(*l.of,r.at.z);const V out=norm(o+V{0,.25f,0});
  if(r.away){if(d<reach)r.hurt=1;continue;}
  // Torn out of the seat, but awake: those are the ones who try to hang on.
  if(d<reach&&d>reach*.42f&&!r.hurt&&r.how!=Going_&&!atControls(l,i)&&clingable(l,*l.of)&&rnd(r.who+79)<.62f&&Dolls::awake<Dolls::busiest-3){
   const B was=r.how;r.how=Loose;release(r);r.toss=mx(r.toss,.01f);if(loosen(l,i,part,1.f,l.part[part].q.rotate(V{p.x<0?-1.f:1.f,.25f,0})*(2.2f+1.5f*rnd(r.who+78)))){if(!spared(l.look[i]))bruise(l.look[i],r.who+simTick,3);r.wait=0;r.since=simTick;r.fear=1;continue;}r.how=was;}
  // Right beside it: the belt goes, and an arm or a leg with it. What is left of them is the draught's.
  if(d<reach){const bool open_=r.how==Standing||r.how==Loose||(d<reach*.72f&&rnd(r.who+67)<.75f);if(!r.hurt&&!spared(l.look[i]))r.tear=B(d<reach*.6f?1+U(2.4f*rnd(r.who+68)):rnd(r.who+68)<.5f?1:0);
   if(!spared(l.look[i]))gash(l.look[i],r.who+simTick,3,d<reach*.6f?3:2);
   r.hurt=1;r.how=open_?Loose:Out;cabinSpray(l,part,r.at+V{0,1.05f,0},out,r.at.y,r.who+simTick);if(loosen(l,i,part,.12f,l.part[part].q.rotate(open_&&!l.of->grounded&&!l.of->crashed?V{-out.x,.15f,-out.z}:out)*(4.5f+3*rnd(r.who+simTick))))r.since=simTick;continue;} // in the air it has them out through the hole
  // A few rows off: whoever has no belt on is thrown back, and has to find something to hold.
  const float near_=1-(d-reach)/3.6f;if(near_<=0||r.hurt)continue;if(near_>.45f&&!spared(l.look[i])&&l.look[i].wound[0][3]==0)bruise(l.look[i],r.who+simTick,1+int(2*near_));
  if((r.how==Standing||r.how==Loose||(r.free&&r.how==Belted&&i<l.n))&&!atControls(l,i)&&(r.doll||Dolls::awake<Dolls::busiest-3)){const B was=r.how;r.how=Loose;release(r);r.toss=mx(r.toss,.01f);if(loosen(l,i,part,.9f,l.part[part].q.rotate(out)*(1.6f+5.2f*near_)+l.part[part].q.y*(.8f+near_))){r.wait=0;r.since=simTick;r.fear=1;}else r.how=was;}}
}
static Load* of(const A::State& a){if(load)for(int i=0;i<loads;i++)if(load[i].of==&a)return load+i;return nullptr;}
static void hit(const A::State& a,V p,float size){if(Load* l=mapMode?of(a):nullptr)struck(*l,p,size,size>.5f);}
// A panel that was opened on purpose hurts nobody.
static void noticed(const A::State& a){if(Load* l=mapMode?of(a):nullptr)l->tears=a.tears;}
static int unbelted;constexpr int freeMost=16;
// How much speed taken off them at once each of them lives through, in metres a second.
static float limitOf(const Rider& r){return 9+15*rnd(r.who+61);}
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
  // How much speed was taken off them within a fifth of a second, over what a body shrugs off.
  s.slam=jump||!a.crashed?0:s.slam*.90f+mx(0,dv-.35f);s.worst=mx(s.worst,s.slam);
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
 const bool shaky=rough||l.odd>=.3f;if(!shaky&&!a.crashed)return;
 // What a crash does to them is how suddenly it stopped the part of the aircraft they
 // sat in. Everybody can stand so much of it. A slide on the belly is under that for all of
 // them, a hard one is not for some, and nobody walks away from being flown into the ground.
 const V eye=eyeOf(0);int fresh=0;
 for(int i=0;i<l.n+l.crew;i++){auto& r=l.r[i];if(r.how==Nobody||r.hurt)continue;const int part=partOf(a,r.at.z);const auto& s=l.part[part];if(!s.known||s.slam<6)continue;
  const float nose=a.crush>0?1+.7f*clamp(1-(r.at.z-A::cabin[a.model].z0)/(2.f*a.crush+2),0,1):1,loose_=(r.how==Belted&&!r.free)||r.how==Out||r.how==Flung?1.f:1.45f;if(s.slam*nose*loose_<limitOf(r))continue;
  r.hurt=1;r.fear=1;++killed;++fresh;if(s.slam>22&&!spared(l.look[i])&&rnd(r.who+65)<clamp((s.slam-18)/42,.10f,.75f))r.tear=B(1+(rnd(r.who+66)<(s.slam-30)/40));
  // The belt itself gives, or what it was bolted to.
  if(i<l.n&&r.how==Belted&&!r.doll&&rnd(r.who+63)<clamp((s.slam-32)/50,0,.6f)&&Dolls::awake<Dolls::busiest-4){r.how=Loose;if(loosen(l,i,part,.10f,s.q.rotate(V{(rnd(r.who+64)-.5f)*2,.8f,0})))r.since=simTick;else r.how=Belted;}
  if(r.doll&&Dolls::alive(r.doll)){auto& d=Dolls::doll[r.doll-1];d.tone=mn(d.tone,.12f);d.flail=0;}}
 static float far[room];int inUse=0,dying=0;(void)fresh;for(int i=0;i<l.n+l.crew;i++){auto& r=l.r[i];far[i]=1e9f;if(r.how==Nobody||r.how==Flung||r.how==Going_||r.how==Crawling)continue;if(r.doll){++inUse;if(rough||r.how==Belted)r.since=simTick;continue;}if(aloft_&&!r.hurt&&r.how==Standing)continue;const bool limp=r.hurt&&r.how==Belted&&r.still<0;if(!limp&&(!shaky||r.hurt))continue;if(!rough&&!limp&&r.how==Belted&&(A::shellOwner(a,r.at.z)||l.odd<.45f))continue;if(r.free&&!r.hurt&&r.how==Belted&&i<l.n&&(unbelted>=freeMost||a.age<=90))continue;const Part& p=l.part[partOf(a,r.at.z)];if(!p.known)continue;const V o=p.o+p.q.rotate(r.at+V{0,1,0})-eye;const float d=len(o);if(d<34)far[i]=d*(inView(o,1.2f,d*d)?.5f:1.f)-(r.how==Standing?9:0)-(r.free&&r.how==Belted?7:0)-(limp?6:0);dying+=limp&&d<34;}
 int room_=mn(rough||dying?looseMost-inUse:2,mn(looseMost-inUse,Dolls::busiest-Dolls::awake-4));if(!a.crashed&&a.age<=90)room_-=freeMost;for(int k=0;k<room_;k++){int best=-1;float d=1e8f;for(int i=0;i<l.n+l.crew;i++)if(far[i]<d)d=far[i],best=i;if(best<0)break;far[best]=1e9f;auto& r=l.r[best];if(r.free&&!r.hurt&&r.how==Belted&&best<l.n&&++unbelted>freeMost){++room_;continue;}if(r.how==Standing)r.how=Loose;else if(r.free&&!r.hurt&&r.how==Belted&&best<l.n&&a.age>90){if(aloft_&&!r.hands.mask&&U(simTick)>=r.hands.retry)seekGrip(l,r,l.part[0].pull);r.how=Loose;r.toss=mx(r.toss,.01f);}if(loosen(l,best,partOf(a,r.at.z),r.hurt?.15f:1.1f))r.since=simTick;}
}
// ---- Getting out ---------------------------------------------------------------------
#include "cabin_routes.inc"
// Where there is room to stand in front of a seat: half way to whatever is before it.
static float legRoom(const A::State& a,int j){
 const int m=a.model;const V c=A::centreOfSeat[m][j];const float to=-facing(m,j),z=c.z-.0315f*to;float near_=1.45f;
 for(U k=0;k<A::chairs[m].n;k++){const V o=A::centreOfSeat[m][k]-c;const float ahead=-o.z*to;if(int(k)==j||ab(o.x)>.3f||ab(o.y)>.5f||ahead<.3f||ahead>1.6f||!bolted(a,k))continue;near_=mn(near_,facing(m,k)==facing(m,j)?ahead-.334f:ahead-.27f);}
 return z-to*clamp((near_+.275f)*.5f,.40f,.60f);
}
// How far a line across the cabin at z, out to that side, stays clear of the seats.
static float clearAcross(const A::State& a,float z,float side,float fl_){
 const int m=a.model;float room_=1;for(U k=0;k<A::chairs[m].n;k++){const V c=A::centreOfSeat[m][k];if(c.x*side<0||ab(c.y-fl_-.5f)>.5f||ab(c.z-z)>1.4f||!bolted(a,k))continue;const float to=-facing(m,k),b=(z-(c.z-.0315f*to))*to;room_=mn(room_,b<0?-b-.275f:b-.334f);}return room_;
}
static bool exits(const Load& l,const A::State& a,int part,V from,U who,Exit& e){
 float best=1e9f;const int m=l.model;const Part& s=l.part[part];const float fl_=from.y,R=A::cabin[m].half;
 auto offer=[&](V p,V out,bool steps,int via=0){
  const bool seam=a.snapped&&ab(p.z-a.seam)<.3f;
  const float inside=p.z-out.z*.38f;
  if(partOf(a,inside)!=part||(!seam&&partOf(a,p.z)!=part))return;
  if(!via&&!aisleOpen(a,part,fl_,from.z,inside))return;
  float cost=(via?ab(from.z-A::stairsTo)+A::stairsTo-A::stairsFrom+ab(p.z-A::stairsFrom):ab(p.z-from.z));
  cost+=queued(l,p,who)*2.4f+.55f*rnd(who+U(ab(p.z)*10));
  if(cost>=best)return;
  if(!steps){
   const V q=s.o+s.q.rotate(p+out*1.1f);const float g=groundY(q+V{0,1.3f,0},8.f);
   if(g<-900||g>q.y+.58f||!body({q.x,g,q.z}))return;
   if(q.y-g>2.3f)cost+=28;
  }
  if(cost<best){best=cost;e={p,out,steps,via};}
 };
 const auto& d=A::doorway[m];if(d.kind&&A::doorOpen(a)){
  if(ab(d.sill-fl_)<.5f)offer({-R,fl_,d.z},{-1,0,0},A::stepsDown(a));
  else if(m==7&&fl_>.12f&&ab(d.sill-A::lowDeck)<.5f&&stairOpen(a,part)&&
   aisleOpen(a,part,A::upDeck,from.z,A::stairsTo+.7f)&&aisleOpen(a,part,A::lowDeck,A::stairsFrom,d.z))
   offer({-R,A::lowDeck,d.z},{-1,0,0},A::stepsDown(a),from.z<A::stairsFrom?1:4);
 }
 if(a.crashed){if(a.snapped&&a.seam<A::cabinEnd[m]+.3f)offer({0,fl_,a.seam+(part?.05f:-.05f)},{0,0,part?-1.f:1.f},false);
  for(int i=0;i<a.tears;i++){const auto& h=a.hole[i];if(h.h.y>.62f&&h.h.z>.40f&&ab(h.p.x)>R*.5f&&h.p.y-h.h.y<fl_+.55f&&h.p.y>fl_){const float side=h.p.x<0?-1.f:1.f;float z=h.p.z,room_=-9;for(int k=-6;k<7;k++){const float q=h.p.z+k*.11f*mn(1.2f,h.h.z+.35f),c_=mn(.30f,clearAcross(a,q,side,fl_))-.01f*ab(float(k));if(c_>room_)room_=c_,z=q;}if(room_>.14f)offer({side*R,fl_,z},{side,0,0},false);}}}
 return best<1e8f;
}
// Whoever sits further in waits for those between them and the aisle.
static bool shutIn(const Load& l,int i){const auto& r=l.r[i];if(i>=l.n)return false;for(int j=i>12?i-12:0;j<l.n&&j<i+12;j++){const auto& o=l.r[j];if(j!=i&&o.how==Belted&&!o.hurt&&ab(o.at.z-r.at.z)<.3f&&ab(o.at.y-r.at.y)<.5f&&o.at.x*r.at.x>0&&ab(o.at.x)<ab(r.at.x))return true;}return false;}
static bool wayClear(const Load& l,int self,V p,V dir){
 const auto& me=l.r[self];auto in=[](const Rider& r){return r.leg>0?.25f:ab(r.at.x);};
 // Whoever is playing stands in their way as well, but not for ever: then they squeeze past.
 if(me.loose<2.5f&&me.leg<4)for(auto& u:l.of->walkers)if(u.inside&&!u.outside){const V o=u.local-p;if(ab(o.y)<.9f&&dot(o,o)<.55f*.55f&&dot(o,dir)>.05f)return false;}
 for(int i=0;i<l.n+l.crew;i++){const auto& r=l.r[i];if(i==self||r.leg>3)continue;const bool goes=r.how==Crawling||r.how==Going_&&(r.wait<=0||r.side||i>=l.n);if(!goes&&!(r.how==Standing&&!r.doll))continue;
  const V o=r.at-p;const float d=dot(o,o);if(ab(o.y)>1||d>.58f*.58f||dot(o,dir)<.05f)continue;
  if(goes){const bool mutual=dot(r.leg==0?V{-r.at.x,0,0}:r.f,o)<0;if(mutual&&(in(me)<in(r)-.01f||(ab(in(me)-in(r))<=.01f&&self<i)))continue;}else if(me.fast&&(d>.2f||me.loose>.7f))continue; // the crew flatten themselves against the side
  return false;}
 return true;}
// Everybody waiting for everybody else: after a few seconds first one and then another squeezes past.
static bool pushes(const Load& l,const Rider& r,int i){return r.loose>3.f&&(!l.edge||U(simTick)-l.edge>60)&&(U(simTick)/50u+U(i))%4u==0;}
static void land(Load& l,int i,V p,V f,const A::State& a,bool calm){
 auto& r=l.r[i];Soul* n=count<most-20?born(p,level(f),Phys::mix(r.who+simTick)&0x3fffffffu|0x20000000u,F::Civilian):nullptr;if(!n){r.pace=0;return;}++gotOut;
 if(n){n->seed=r.who;n->look=l.look[i];n->threat=a.p;n->stride=r.stride;if(calm){n->pace=1;n->threat=p+V{60,0,60};toStreet(*n);if(n->state==Leave){n->state=AtPost;n->pose=rnd(r.who)<.5f?Phone:Stand;carry(*n);n->until=simTick+60*60;}}
  else{n->fear=1;n->state=Flee;n->until=simTick+60*(4+U(4*rnd(r.who+3)));n->saved=1;n->speed=2.7f+1.7f*rnd(r.who+5);n->pace=1.2f;if(World::wet&&World::under(p,1.f)>.35f)throwDown(*n,level(f)*1.5f,0);++fled;}}
 letGo(r);r.how=Nobody;
}
#include "cabin_crawl.inc"
static void leave(Load& l,const A::State& a){
 const bool wreck=a.crashed&&l.rest>2.4f,parked=!a.crashed&&a.grounded&&l.flown&&len(a.v)<.6f&&A::stepsDown(a)&&!A::staired(a);int going=0;for(int i=0;i<l.n+l.crew;i++)going+=l.r[i].how==Going_;
 // Whoever was thrown into the aisle is in the way of all the others: they go first, however many are waiting.
 int up_=0;if(wreck)for(int i=0;i<l.n;i++)up_+=l.r[i].how==Standing&&!l.r[i].doll&&!l.r[i].hurt;
 if((wreck||parked)&&going<walkersMost+(up_?12:0)&&simTick%(wreck?11:26)==0){
  const int all=l.n+l.crew,from=up_?0:int(rnd(U(simTick)*3u+7)*all);
  for(int j=0;j<all;j++){const int i=(from+j)%all;auto& r=l.r[i];if(up_&&j<24&&r.how!=Standing)continue;if(r.trapped&&U(simTick)<r.review)continue;if((r.how!=Belted&&r.how!=Standing)||r.doll||r.hurt||shutIn(l,i)||(going&&atControls(l,i)))continue; // the crew sees everybody off first
   const int part=partOf(a,r.at.z);const Part& s=l.part[part];if(!s.known)continue;
   Exit e;if(s.q.y.y>.88f&&exits(l,a,part,r.at,r.who,e)){const bool seated=r.how==Belted;r.how=Going_;r.leg=0;r.side=0;r.loose=0;r.fast=wreck;r.wait=seated?.6f:0;r.pace=0;setExit(r,e);break;}
   if(wreck&&s.q.y.y<=.88f&&Dolls::awake<Dolls::busiest-5){
    const B old=r.how;r.how=Loose;
    if(loosen(l,i,part,.55f)){r.since=simTick;r.trapped=false;break;}
    r.how=old;
   }
   // Trapped people remain aboard, even outside both cameras.
   r.trapped=true;r.review=U(simTick)+90+(r.who%45);
   if(j>40&&!up_)break;}
 }
 if(wreck&&opt("--map-scene")&&simTick%600==0)for(int i=0,n=0;i<l.n+l.crew&&n<4;i++){auto& r=l.r[i];if(r.how==Going_){++n;logline("LEAVE rider %d leg %d side %d at %.2f %.2f %.2f to %.2f %.2f wait %.2f loose %.1f pace %.2f of %d going",i,r.leg,r.side,r.at.x,r.at.y,r.at.z,r.to.x,r.to.z,r.wait,r.loose,r.pace,going);}}
 if(wreck&&opt("--map-scene")&&simTick%900==0)for(int i=0;i<l.n+l.crew;i++){auto& r=l.r[i];if(r.leg==2&&(r.how==Standing||r.how==Going_)&&!r.doll){V foot;const Part& s=l.part[partOf(a,r.at.z)];const V w=s.o+s.q.rotate(r.at);logline("ABOARD %d how %d leg %d side %d at %.1f %.1f %.1f world %.1f %.1f %.1f up %.2f foot %d crush %.2f snapped %d hurt %d",i,r.how,r.leg,r.side,r.at.x,r.at.y,r.at.z,w.x-streetOrigin.x,w.y,w.z-streetOrigin.z,s.q.y.y,A::footIn(a,r.at+V{0,1,0},{0,1,0},foot),a.crush,a.snapped,r.hurt);}}
 // No way out that anyone can walk to: somebody by the wing forces the emergency exit.
 if(wreck&&!going&&l.forced<3&&l.rest>3.4f&&simTick%80==0){const Part& s=l.part[0];Exit e;if(s.known&&s.q.y.y>.8f&&!exits(l,a,0,{0,A::cabin[l.model].floor,-1},1,e)){
  const float zs[]={1.2f,-6.5f,7.5f},half=A::cabin[l.model].half;for(int k=0;k<6;k++){const V p{(k+l.forced)&1?-half:half,A::cabin[l.model].floor+1,zs[k/2]};if(p.z>(a.snapped?a.seam:A::cabinEnd[l.model])-.8f||p.z<A::cabin[l.model].z0+.8f)continue;const V q=s.o+s.q.rotate(p*1.f+V{p.x*.75f,.3f,0});const float g=groundY(q,8);if(g<-900||!body({q.x,g,q.z}))continue;A::openPanel(const_cast<A::State&>(a),p);++l.forced;break;}}}
 for(int i=0;i<l.n+l.crew;i++){auto& r=l.r[i];if(r.how!=Going_)continue;const int part=partOf(a,r.at.z);const Part& s=l.part[part];if(r.leg<3&&((!wreck&&!parked)||(!r.fast&&!A::stepsDown(a)))){if(i<l.n&&r.leg==0){r.how=Belted;const V c=A::centreOfSeat[l.model][i];r.at={c.x,r.at.y,c.z+.035f*facing(l.model,i)};}r.pace=0;if(r.leg)continue;continue;}
  if(r.wait>0){ // up, and a step forward, to where there is room for their legs
   r.wait-=1/60.f;if(i<l.n&&ab(r.at.x)>.1f){r.side=1;const float to=legRoom(a,i);r.at.z+=clamp((to-r.at.z)*.11f,-.022f,.022f);if(r.wait<=0&&ab(to-r.at.z)>.03f)r.wait=.05f;}
   if(r.wait<=0&&!wayClear(l,i,r.at,{r.at.x<0?1.f:-1.f,0,0})&&!pushes(l,r,i)){r.wait=.12f;r.loose=mn(4,r.loose+.12f);}continue;}
  if(r.leg<3&&r.via&&(!stairOpen(a,part)||!A::doorOpen(a))){
   r.pace=0;r.trapped=true;
   if(r.via>=5&&r.at.z<=A::stairsTo&&r.at.z>=A::stairsFrom){
    if(loosen(l,i,part,.8f)){r.how=Loose;r.since=simTick;r.via=0;}
   }else{r.how=Standing;r.via=0;r.review=U(simTick)+20;}
   continue;
  }
  if(r.leg==1&&!r.via&&U(simTick)>=r.review){
   r.review=U(simTick)+90;
   Exit alt;
   if(!exits(l,a,part,r.at,r.who,alt)){r.trapped=true;r.pace=0;}
   else if(r.trapped||r.loose>1||ab(alt.at.z-r.at.z)+3<ab(r.to.z-r.at.z)||r.to.y>.5f&&!A::stepsDown(a))setExit(r,alt);
  }
  if(r.trapped){r.pace=0;continue;}
  const V out=r.hold;const bool steps=r.to.y>.5f;
  if(r.leg==4){ // through the air, or down the steps or the slide
   if(count>=most-20){r.pace=0;continue;}
   if(steps){const auto& d=A::doorway[l.model];const float v=d.kind==2?3.2f:.95f;r.at.x-=v/60;const float y=A::stepsAt(a,{r.at.x,0,d.z});r.pace=d.kind==2?0:v;r.stride+=F::stride(v/60,v,1);if(y>-999)r.at.y=y;if((-r.at.x-d.edge)/d.run>.98f||y<-999){const V w=s.o+s.q.rotate(r.at+V{-.35f,0,0});const float g=groundY(w+V{0,.6f,0},2.5f);land(l,i,{w.x,g>-900?g:w.y,w.z},s.q.rotate({-1,0,0}),a,!r.fast);}continue;}
   r.loose+=1/60.f;const V from=s.o+s.q.rotate(r.at);const float drop=mx(.05f,from.y-r.turn.y),T=.30f+__builtin_sqrtf(2*drop/9.81f);if(r.loose>=T)land(l,i,{r.turn.x,r.turn.y,r.turn.z},s.q.rotate(out),a,false);continue;}
  const V goal=nextLeg(r);V d=goal-r.at;const float dist=len(d);
  if(dist<.05f){
   if(r.leg==1&&r.via){r.at=goal;r.via=r.via==6?0:r.via+1;continue;}
   if(r.leg<2){++r.leg;continue;}
   // A ladder at the edge: down that. None yet, and too far to jump: they wait for one.
   if(!steps){const V sill=s.o+s.q.rotate({r.to.x,r.at.y,r.to.z});if(Emergency::ladderBusy(sill)){r.pace=0;l.edge=simTick;continue;}Soul* n=count<most-20?born(sill,level(s.q.rotate(out)),Phys::mix(r.who+simTick)&0x3fffffffu|0x20000000u,F::Civilian):nullptr;if(n){n->seed=r.who;n->look=l.look[i];n->threat=a.p;if(Emergency::climbOut(*n,sill)){++gotOut;letGo(r);r.how=Nobody;continue;}--count;}
    const float below=groundY(sill+s.q.rotate(out)*1.1f+V{0,.8f,0},9);if(simTick%240==0&&opt("--map-scene"))logline("LEAVE waits at %.1f %.1f %.1f, sill %.1f over %.1f, rested %.0f",r.at.x,r.at.y,r.at.z,sill.y,below,l.rest);if(below>-900&&Emergency::holdOn(a,part,{r.to.x,r.at.y,r.to.z},out,sill,sill.y-below)){r.pace=0;r.loose=0;l.edge=simTick;continue;}}
   if(steps){if(!A::doorOpen(a)||!A::stepsDown(a)){r.leg=0;r.review=0;continue;}r.leg=4;continue;}const V q=s.o+s.q.rotate(r.at+out*(.95f+.7f*rnd(r.who+3))+V{0,1.3f,0}+V{0,0,out.x!=0?.8f*(rnd(r.who+9)-.5f):0});const float g=groundY(q,9);if(g<-900||q.y-1.3f-g>2.3f||!body({q.x,g,q.z})){
    r.leg=0;r.side=0;r.loose=0;r.pace=0;r.review=0;continue;
   }r.leg=4;r.loose=0;r.turn={q.x,g,q.z,1};continue;}
  d=d/dist;
  if(atControls(l,i)&&l.model!=7){
   const float z0=A::cabin[l.model].z0;
   r.at.y+=clamp((r.at.z<z0+.05f?A::fore[l.model].floor:A::cabin[l.model].floor)-r.at.y,-.03f,.03f);
  }
  const float want=r.fast?(r.leg==0?.85f:1.9f+.6f*rnd(r.who)):r.leg==0?.6f:1.05f;
  const bool clear_=wayClear(l,i,r.at,d)||pushes(l,r,i);
  r.loose=clear_?mx(0,r.loose-1/120.f):mn(4,r.loose+1/60.f);
  if(!clear_){r.pace=0;continue;}
  const bool sideways=r.leg==0&&r.side;
  if(!sideways){
   V heading=norm(V{d.x,0,d.z});
   const float along=dot(r.f,heading);
   const float turn=atan2f(cross(r.f,heading).y,along);
   const float angle=clamp(turn,-.13f,.13f);
   r.f=norm(r.f*cosf(angle)+cross(V{0,1,0},r.f)*sinf(angle));
   if(along<.8f){r.pace=0;continue;}
  }
  r.pace+=clamp(want-r.pace,-.12f,.05f);
  const float step_=mn(dist,r.pace/60);
  r.at+=d*step_;
  r.stride+=sideways?step_*11.f:F::stride(step_,mx(.3f,r.pace),1);
 }
}
#include "cabin_things.inc"
// ---- Every tick ------------------------------------------------------------------------
static void meet(Load& l,const A::State& a){
 l.bodies=0;constexpr int room_=sizeof l.body/sizeof *l.body;
 for(int who=0;who<2;who++){const auto& u=a.walkers[who];const int in_=A::pieceOf(a,who),at_=in_==0?0:in_==1?1:2;const Part& s=l.part[at_];if(!u.inside||u.outside||!s.known)continue;A::InPiece as(a,in_);auto& b=l.body[l.bodies++];b.doll=-1000-who;b.part=at_;b.v=s.q.rotate(u.v);const V up=A::stanceUp(a,who),f=norm(cross(up,V{.31f,.17f,.93f})),z=cross(f,up);for(int k=0;k<3;k++){b.p[k]=s.q.rotate(u.local+up*(k==0?.85f:k==1?1.25f:1.62f));b.q[k]={s.q.rotate(f),s.q.rotate(up),s.q.rotate(z)};}}
 for(int i=0;i<l.n+l.crew&&l.bodies<room_;i++){auto& r=l.r[i];
  if((r.how==Going_&&(r.side||r.leg)&&r.leg<4)||(r.how==Standing&&!r.doll&&r.still<0&&i>=l.n)){ // on their feet: whoever is loose or slumped is pushed aside by them
   const int part=partOf(a,r.at.z);const Part& s=l.part[part];if(!s.known)continue;auto& b=l.body[l.bodies++];b.doll=-1-i;b.part=part;b.v=r.how==Going_?s.q.rotate(r.leg||!r.side?r.f*r.pace:V{r.at.x<0?r.pace:-r.pace,0,0}):V{};const V up=s.q.y;for(int k=0;k<3;k++){b.p[k]=s.q.rotate(r.at)+up*(k==0?.92f:k==1?1.28f:1.66f);const V f=norm(s.q.rotate(r.f)),z=cross(f,up);b.q[k]={f,up,z};}
   if(r.how==Going_&&r.leg==0)for(int j=0;j<l.n;j++){auto& o=l.r[j];if(o.how==Out&&o.still>=0&&ab(o.at.z-r.at.z)<.9f&&ab(o.at.x-r.at.x)<.55f&&ab(o.at.y-r.at.y)<.5f&&Dolls::awake<Dolls::busiest-4&&loosen(l,j,part,.12f))o.since=simTick;}
   continue;}
  if(!r.doll||!Dolls::alive(r.doll))continue;const auto& d=Dolls::doll[r.doll-1];if(!d.owner)continue;auto& b=l.body[l.bodies++];b.doll=r.doll;b.part=partOf(a,r.at.z);b.v=d.v[1];for(int k=0;k<3;k++){b.p[k]=d.p[k];b.q[k]={turned(d.q[k],{1,0,0}),turned(d.q[k],{0,1,0}),turned(d.q[k],{0,0,1})};}}
}
// Counted here is how many of those with no belt on are out of their seats: some room is kept for the rest
static void tend(Load& l,const A::State& a){
 readAids();unbelted=0;if(&l==load||!load[0].of)clingers=0;for(int i=0;i<l.n;i++)unbelted+=l.r[i].free&&l.r[i].doll!=0;
 if((simTick&7)==0||a.tears!=l.tears||a.looseCount)for(int j=0;j<l.n;j++)l.firm[j]=bolted(a,j);
 meet(l,a);l.last=simTick;l.age=a.age;const bool changed=a.tears!=l.tears||a.snapped!=(l.part[1].known?1:0)||a.looseCount;feelIt(l,a);leave(l,a);const float t=Actors::clockTime;
 for(int i=0;i<l.n+l.crew;i++){
  auto& r=l.r[i];if(r.how==Nobody)continue;
  // What has been torn off them comes away as soon as there is a body for it to come from.
  if(r.tear&&r.doll&&Dolls::alive(r.doll)&&Stain::much()==2){auto& d=Dolls::doll[r.doll-1];const int part=partOf(a,r.at.z);const auto& s=l.part[part];const bool burst=!a.crashed&&U(simTick)-l.hitAt<60;
   const V from=burst?s.q.rotate(l.where):d.p[F::Trunk]+norm(V{rnd(r.who+69)-.5f,rnd(r.who+70)-.3f,rnd(r.who+72)-.5f})*.8f;const U had=d.detached;
   if(Dolls::tearOff(d,from,r.tear,burst?5.f:3.f)){r.gone=1;for(U e:Dolls::ends)if((d.detached&~had)>>e&1){const V p=s.q.inverse(d.p[e]);cabinSpray(l,part,p,norm(p-s.q.inverse(from)+V{0,.3f,0}),r.at.y,r.who+simTick+e*7u);}}r.tear=0;}
  if((r.hands.mask||r.hands.step!=0)&&(r.hurt||a.grounded||a.crashed))release(r);
  if(r.hurt&&l.look[i].wound[0][3]!=0){
   for(auto& w:l.look[i].wound)if(w[3]>0&&w[3]<.115f)w[3]=mn(.115f,w[3]+.00031f);
  }
  if(r.how==Flung){ // still strapped to a chair that has gone its own way
   const A::Debris* b=nullptr;for(int k=0;k<a.looseCount;k++)if(a.fittings[k].item==U(i))b=&a.fittings[k].body;if(!b||!r.doll||!Dolls::alive(r.doll)){letGo(r);r.how=Nobody;continue;}
   auto& d=Dolls::doll[r.doll-1];Dolls::keep(r.doll);const auto q=b->orient();const float v=len(b->v);
   if(b->away==A::inCabin){ // still aboard: over and over with the seat, until it lies still and somebody can undo the belt
    const int in_=partOf(a,b->pivot.z);follow(l,r,in_);const auto& s=l.part[in_];const auto o=A::together(s.q,q);r.at={b->p.x,r.at.y,b->p.z};d.heldAt=s.q.rotate(b->p+q.rotate(r.hold));d.heldTurn=spinOf_(o)*r.turn;d.pull=s.q.rotate(A::limit(s.pull,200));d.swift=len(s.spin)*ab(b->p.z)+v;d.flail=r.hurt||(a.crashed&&(s.worst>=5||len(s.v)<30))?0:1;d.tone=r.hurt?mn(d.tone,.14f):.8f;
    if(d.jam>2||(!r.hurt&&a.crashed&&l.rest>1.5f&&b->quiet>40)){d.held=false;d.flail=0;r.how=Loose;r.since=simTick;}continue;}
   if(d.owner){const auto& s=l.part[((const Owner*)d.owner)->part];Dolls::toWorld(d,s.o,cross(s.spin,d.p[0])+s.v,v);d.held=true;d.tone=mn(d.tone,.6f);r.hurt=1;++thrownOut;}
d.heldAt=b->p+q.rotate(r.hold);d.heldTurn=spinOf_(q)*r.turn;d.swift=v;d.asleep=b->away==2&&d.age>9;if(d.jam>2)unstrap(l,i,q.rotate(r.f));continue;}
  if(i==l.n&&atControls(l,i)&&r.how==Belted&&!r.hurt&&!r.doll&&a.pilot){ // up, and out to the cabin
   r.how=Standing;r.pace=0;r.at={0,A::cabin[a.model].floor,A::cabin[a.model].z0+.55f};if(a.model==7)r.at={0,A::upDeck,A::cabin[7].z0+4.2f*A::grown};r.to=r.at;r.f={0,0,1};}
  const int part=partOf(a,r.at.z);const Part& s=l.part[part];if(!s.known)continue;follow(l,r,part);
  if(r.how==Crawling){crawlStep(l,a,i,part);continue;}
  if(atControls(l,i)&&(r.how==Belted||r.how==Out)&&A::emptySkinOf(a,r.at+V{0,.55f,0})){eject(l,i,part,s.q.rotate(norm(V{r.at.x,.3f,-.3f}))*(3+4*rnd(r.who+simTick)));continue;}
  if(i<l.n&&(r.how==Belted||r.how==Out)&&(changed||(simTick+i)%8==0)&&!bolted(a,i)){
   int k=-1;for(int j=0;j<a.looseCount;j++)if(a.fittings[j].item==U(i))k=j;
   if(k<0){eject(l,i,part,s.q.rotate(norm(V{r.at.x,.2f,0}))*(3+4*rnd(r.who+simTick)));continue;}
   const auto& b=a.fittings[k].body;if(b.away==A::inCabin){if(!r.hurt&&rnd(r.who+simTick)<.35f)r.hurt=1;if(!r.doll&&!loosen(l,i,part,.8f)){r.hurt=1;if(a.crashed)eject(l,i,part,b.v);continue;}auto& d=Dolls::doll[r.doll-1];d.held=true;r.hold-=A::centreOfSeat[l.model][i];r.how=Flung;const auto q=b.orient();d.heldAt=s.q.rotate(b.p+q.rotate(r.hold));continue;}
   r.hurt=1;if(!r.doll&&!loosen(l,i,part,.5f)){eject(l,i,part,b.v-s.v);continue;}
   // From here on in the world's own terms.
   auto& d=Dolls::doll[r.doll-1];r.hold+=V{}-A::centreOfSeat[l.model][i];Dolls::toWorld(d,s.o,b.v,len(b.v));d.held=true;d.tone=.5f;r.how=Flung;const auto q=b.orient();d.heldAt=b.p+q.rotate(r.hold);d.heldTurn=spinOf_(q)*r.turn;++thrownOut;continue;}
  const float near_=clamp(1.15f-len(r.at-l.where)*.04f,.0f,1)*(l.hitAt&&U(simTick)-l.hitAt<600?.25f:0),nerve=.72f+.5f*rnd(r.who+3),want=clamp((l.fear+near_)*nerve,0,1);r.fear+=(want-r.fear)*(want>r.fear?.045f:.006f);
  if(r.doll){
   if(!Dolls::alive(r.doll)){r.doll=0;continue;}auto& d=Dolls::doll[r.doll-1];Dolls::keep(r.doll);if(r.away){++clingers;if(!outside(l,a,r,d,s))eject(l,i,part,{});continue;}V g=s.pull;if(!part)g+=d.held?A::limit(A::airPull(a,r.at+V{0,1,0})*.45f,32):A::airPull(a,s.q.inverse(d.p[0]));const float w=len(g);if(w>260)g=g*(260/w);d.pull=s.q.rotate(g);d.flail=d.held&&!r.hurt&&(!a.crashed||(s.worst<5&&len(s.v)>30))?mx(l.odd,mn(1,l.jolt*.12f))*F::ramp(.1f,.5f,r.fear+l.odd):0;if(d.flail>.05f)d.tone=mx(d.tone,.8f);if(d.asleep&&len(d.pull-r.lay)>4.5f)Dolls::wake(r.doll);if(!d.asleep)r.lay=d.pull;d.swift=len(s.spin)*ab(r.at.z);const U since=simTick-r.since;if(r.hurt)d.tone=mn(d.tone,.14f);
   if(d.held){d.heldAt=s.q.rotate(r.hold);d.heldTurn=spinOf_(s.q)*r.turn;
    if(r.hurt){r.how=Out;if((since>90&&d.quiet>20)||since>420)keepStill(l,i,part);}
    else if(since>50){r.loose-=1/55.f;if(r.loose<=0){Dolls::drop(r.doll);r.doll=0;}}}
   else{ // on their feet when it happened
    if(!r.hurt&&!a.crashed&&!r.hands.mask)snatch(l,r,d,s);hangOn(l,r,d,s);const V p=s.q.inverse(d.p[0]);const float out=__builtin_sqrtf(p.x*p.x+p.y*p.y);r.at={p.x,r.at.y,p.z};const float skin_=A::CabinRush::skin(a.model,p.z,atan2f(p.y,p.x));const float wall_=skin_>.4f?skin_:A::wallAt(a,p);const bool open_=(a.tears&&out>wall_-.2f&&A::emptySkinOf(a,p*1.f+V{p.x,p.y,0}*(.35f/mx(.3f,out))))||(a.snapped&&(p.z>a.seam)!=(part>0));
    if(!open_&&!d.held&&(out>wall_-.10f||p.y<r.at.y-.5f)&&!(a.tears&&A::emptySkinOf(a,{p.x,r.at.y,p.z}))){ // forced through where nothing is open: back inside
     const float in=mn(1,(wall_-.35f)/mx(.3f,out));const V to{p.x*in,mx(p.y*in,r.at.y+.25f),p.z},by=s.q.rotate(to-p);d.base+=by;for(U b=0;b<limbs;b++){d.p[b]+=by;d.was[b]+=by;d.v[b]=d.v[b]*.2f;}++pulledIn;continue;}
    if(open_&&(!r.hands.mask||out>wall_+.2f)&&!part&&catchRim(l,a,r,d,s))continue;
    if((open_&&!(r.hands.mask&&out<wall_+1.0f))||p.y<r.at.y-1.2f){eject(l,i,part,{});continue;}
    if(!r.hurt&&a.crashed&&l.rest>2.4f&&s.q.y.y<=.88f&&since>35&&(d.asleep||len(d.v[0])<.6f)&&((simTick+i)%10==0)){
     const V up=s.q.inverse({0,1,0});V foot;
     if(A::footIn(a,p+up*.18f,up,foot)&&len(foot-p)<1.05f&&A::roomFor(a,foot,up)){
      letGo(r);r.how=Crawling;r.at=foot;r.review=0;r.stride=0;r.via=0;r.trapped=false;
      r.f=norm(cross(up,V{1,0,.01f})+V{0,.001f,0});continue;
     }
    }
    if(d.jammed>4){r.hurt=1;for(auto& v:d.v)v=v*.2f;if(keepStill(l,i,part))continue;}
    if(d.asleep||since>500||(r.side==2&&since>60)){const bool flat=s.felt.y>.72f*len(s.felt);if(r.hurt&&!l.of->grounded&&!l.of->crashed);else if(r.hurt)keepStill(l,i,part);else if(l.jolt<.4f&&flat&&l.odd<.1f&&(p.y-r.at.y<1.1f)&&ab(p.x)>.20f&&since<1500){ // among the seats: out to the aisle first, on hands and knees
      r.side=2;Dolls::wake(r.doll);d.quiet=0;d.age=mn(d.age,1);d.tone=mx(d.tone,.6f);const V to=s.q.rotate(V{p.x<0?1.f:-1.f,p.y-r.at.y<.75f?.55f:.1f,0});for(U b=0;b<limbs;b++){const float along=dot(d.v[b],to);if(along<.8f)d.v[b]+=to*mn(.12f,.8f-along);}
      // Wedged behind somebody's knees: whoever sits there makes way.
      if(since>260&&d.freeFor<=0){d.slack_=0;d.freeFor=6;}}
     else if(l.jolt<.4f&&flat&&l.odd<.1f&&(p.y-r.at.y<1.1f)){const V f=s.q.inverse(F::turned(d.q[F::Trunk],{1,0,0})),y=s.q.inverse(F::turned(d.q[F::Trunk],{0,1,0}));r.leg=f.y<0;V h=r.leg?y:-y;h.y=0;r.f=norm(h+V{.0001f,0,0});if(keepStill(l,i,part)){r.how=Standing;r.side=0;r.loose=1;r.wait=1;r.to=r.at;}}}}
   continue;}
  // No belt on: thrown out of the seat by whatever would throw anybody off their feet, or drawn out of it.
  if(r.free&&i<l.n&&r.how==Belted&&!r.hurt&&!a.crashed&&!a.grounded&&a.age>90){const V blow=part?V{}:A::airPull(a,r.at+V{0,.9f,0});const float gale=len(blow),side=__builtin_sqrtf(s.felt.x*s.felt.x+s.felt.z*s.felt.z);
   if(steadyFeet(l,r,blow-s.felt,gale>4||s.felt.y<2||side>6)&&s.felt.y>1&&gale<12.5f)continue;
   if((gale>13||s.felt.y<1.5f||side>8.f)&&(gale>16||(unbelted<freeMost&&Dolls::awake<Dolls::busiest-5))&&((r.toss+=1/60.f)>.10f||gale>13)){++unbelted;r.how=Loose;if(loosen(l,i,part,1.f,s.q.rotate(blow)*.02f+s.q.rotate(s.pull*-.03f)+s.q.y*.6f)){r.wait=0;r.since=simTick;r.fear=1;continue;}r.how=Belted;}
   if(gale>4)r.fear=mx(r.fear,.8f);}
  if(r.how==Standing&&!a.crashed&&!a.grounded&&!part){const V blow=A::airPull(a,r.at+V{0,.9f,0});const float gale=len(blow),side=__builtin_sqrtf(s.felt.x*s.felt.x+s.felt.z*s.felt.z);const bool lost_=s.felt.y<3.f||side>.62f*mx(.1f,s.felt.y)+1.2f;
   // Frightened people do not stand about in an aisle: they take hold of a seat and keep hold.
   // Their own weight is on their feet, so it is not what tires their hands.
   const bool holding=steadyFeet(l,r,blow-s.felt+V{0,clamp(s.felt.y,0,9.81f),0},gale>1.5f||lost_||side>4||l.fear>.5f);
   if(r.hands.step!=0){r.fear=mx(r.fear,.62f);continue;}
   if(holding&&((s.felt.y>1.5f&&gale<12)||r.hands.age<.22f))continue;
   if((gale>6||lost_)&&(gale>9||Dolls::awake<Dolls::busiest-3)&&loosen(l,i,part,1.0f,s.q.rotate(blow)*.02f)){r.how=Loose;r.wait=0;r.since=simTick;r.fear=1;continue;}
   if(gale>1.5f)r.fear=mx(r.fear,.8f);}
  // The floor they stood on has gone: they do not stay up there without it.
  if(!r.via&&!r.trapped&&a.crashed&&l.rest>.5f&&(simTick+i)%20==0&&(r.how==Standing||(r.how==Going_&&r.leg<3&&!r.side))&&!r.doll){V foot;if((!A::footIn(a,r.at+V{0,1,0},{0,1,0},foot))){eject(l,i,part,{});continue;}}
  if(r.how==Standing){
   if(r.trapped){r.pace=0;continue;}
   for(int j=0;j<l.n+l.crew;j++){const auto& o=l.r[j];if(j==i||o.doll||(o.how!=Standing&&!(o.how==Loose&&o.still>=0)&&!(o.how==Going_&&o.leg)))continue;const float z=r.at.z-o.at.z;if(ab(z)<.46f&&ab(o.at.y-r.at.y)<1&&ab(o.at.x-r.at.x)<.4f)r.at.z=clamp(r.at.z+(z<0||(z==0&&i<j)?-.012f:.012f),A::cabin[l.model].z0+.35f,A::cabinEnd[l.model]-.35f);}
   if(r.wait>0){r.wait-=1/118.f;if(r.loose>0&&(r.loose-=1/30.f)<=0&&r.still>=0){still[r.still].used=false;r.still=-1;}r.at.x*=.985f;continue;}
   for(auto& u:a.walkers)if(u.inside&&!u.outside&&(A::pieceOf(a,int(&u-a.walkers))>0)==(part>0)){const V o=r.at-u.local;if(ab(o.y)<.9f&&ab(o.x)<.42f&&ab(o.z)<.46f)r.at.z=clamp(r.at.z+(o.z<0?-.03f:.03f),A::cabin[l.model].z0+.35f,A::cabinEnd[l.model]-.35f);}
   // Up and down the aisle while all is well.
   V d=r.to-r.at;d.y=0;const float far=len(d);if(l.fear<.3f&&!a.grounded&&far>.08f){d=d/far;r.pace+=clamp(.75f-r.pace,-.05f,.03f);r.at+=d*(r.pace/60);r.stride+=F::stride(r.pace/60,r.pace,1);r.f=norm(r.f+(d-r.f)*.12f+V{.0002f,0,0});}
   else{r.pace*=.8f;if(ab(r.at.x)>.02f)r.at.x*=.97f;if(l.fear<.3f&&(simTick+r.who)%700==0){const float z=r.at.z+(rnd(r.who+simTick)-.5f)*7;r.to={0,r.at.y,clamp(z,A::cabin[l.model].z0+.5f,A::cabinEnd[l.model]-1.4f)};}}}
 }
 (void)t;
}
// Three of the most frightened nearby are heard, like anyone in the street.
static void cries(){
 heardN=0;if(!load)return;const V e=eyeOf(0);
 for(int k=0;k<loads;k++){auto& l=load[k];if(!l.of||l.fear<.35f)continue;for(int n=0;n<l.n&&heardN<6;n++){const int i=int((U(n)*37u+simTick/40u*11u)%U(l.n));auto& r=l.r[i];if((r.how!=Belted&&!r.away)||r.hurt||r.fear<.45f)continue;const Part& s=l.part[partOf(*l.of,r.at.z)];if(!s.known)continue;const V p=s.o+s.q.rotate(r.at);if(len(p-e)>14)continue;Soul& q=heard[heardN++];q.key=r.who|0x40000000u;q.seed=r.who;q.p=p;q.look=l.look[i];q.state=r.fear>.8f?Startled:Flee;q.since=l.hitAt;q.open=0;}}
}
// Whoever a crash has hurt shows it, and most of those it has not are grazed.
static void marked(Load& l){
 for(int i=int(U(simTick)%16u);i<l.n+l.crew;i+=16){
  auto& r=l.r[i];auto& look=l.look[i];
  if(r.how==Nobody||look.wound[0][3]!=0||spared(look))continue;
  if(!r.hurt&&(!l.of->crashed||l.rest<=0||rnd(r.who+71)>.45f))continue;
  bruise(look,r.who,r.hurt?4:1);
  if(r.hurt&&Stain::much()==2)for(auto& w:look.wound)if(w[3]<0)w[3]*=1.85f;
 }
}
static void step(){
 if(mapMode&&load)for(int k=0;k<loads;k++)if(load[k].of&&(load[k].of->crashed||load[k].of->tears))marked(load[k]);
 if(!mapMode)return;const double t0=now();if(!load){load=(Load*)make<B>(sizeof(Load)*loads);memset((void*)load,0,sizeof(Load)*loads);still=(Still*)make<B>(sizeof(Still)*stills);memset((void*)still,0,sizeof(Still)*stills);for(int i=0;i<loads;i++){for(auto& r:load[i].r)r.still=-1;for(int k=0;k<3;k++)owners[i][k]={load+i,k};}}
 for(int i=0;i<loads;i++)if(load[i].of){auto& l=load[i];const auto& a=*l.of;if(!carries(a)||a.model!=l.model||a.age<l.age||a.age>l.age+4||mn(away(a.p),A::awayFrom(a,eyeOf(0)))>A::length(a.model)+160)empty(l);}
 if(simTick%30==0)for(int i=0;i<A::totalPlanes();i++){const auto& a=A::at(i);if(carries(a)&&a.crashed&&a.crashAge>60*8&&away(a.p)>420&&!leftBehind(a)){behind[behindAt]={&a,a.age};behindAt=(behindAt+1)&7;}}
 // Those the players are aboard first; then whichever stand or fly nearest.
 for(int i=0;i<A::totalPlanes();i++){const auto& a=A::at(i);if(!carries(a))continue;const float d=away(a.p)-A::length(a.model)*.5f;if(d>70||of(a)||leftBehind(a))continue;int k=-1;float far=d;for(int j=0;j<loads;j++){if(!load[j].of){k=j;break;}const float e=len(load[j].of->p-eyeOf(0))-A::length(load[j].model)*.5f;if(e>far+15&&!A::has(*load[j].of,0)&&!A::has(*load[j].of,1)){far=e;k=j;}}if(k<0)continue;if(load[k].of)empty(load[k]);board(load[k],a,i);}
 for(int i=0;i<loads;i++)if(load[i].of)tend(load[i],*load[i].of);stirAll();cries();cost+=1000*(now()-t0);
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
static void slumped(const Load& l,const Rider& r,int i,float back_,float tip,F::Stance& k){
 const float a=rnd(r.who+301)-.5f,b=rnd(r.who+302);k=F::sit(0,r.who,atControls(l,i)?.24f:.475f/l.look[i].tall);
 k.lean=.26f+.30f*b;k.nod=.62f+.25f*rnd(r.who+307);k.cock=.75f*a;k.sway=.34f*a;k.yaw=.5f*a;k.gaze=0;F::feel(k,F::Hurt,0,r.who);k.lids=1;k.mouth=.16f;k.sway-=.30f*tip;k.cock+=.2f*tip;k.lean-=back_<0?.40f*back_:.30f*back_;
 // The hands lie in the lap, wherever the lean has brought the shoulders.
 const float u=clamp(k.lean,-.2f,.8f),c=cosf(u),s=sinf(u);for(int j=0;j<2;j++){const float x=.25f+.05f*b,y=.15f+.03f*rnd(r.who+303+j);F::reach(k,j,{x*c-y*s,.92f+x*s+y*c,.09f+.08f*rnd(r.who+305+j)},.15f,.9f,.4f);}
}
static void posture(const Load& l,const Rider& r,int i,float t,F::Stance& k,Kit& held){
 const F::Look& look=l.look[i];const Part& s=l.part[partOf(*l.of,r.at.z)];const V side=cross(r.f,V{0,1,0});
 const float back_=clamp(feltTo(s.felt,r.f),-1.6f,1.6f),tip=clamp(feltTo(s.felt,side),-1.4f,1.4f),light=feltTo(s.felt,{0,1,0});
 if(r.hurt&&r.how!=Standing&&r.how!=Loose&&r.how!=Going_){slumped(l,r,i,back_,tip,k);return;}
 if(r.how==Standing||r.how==Loose){
  k=r.pace>.1f?F::walk(r.stride,r.pace,.9f,r.who,look.woman>.5f):F::stand(t,r.who);const float f=F::ramp(.22f,.45f,r.fear);
  if(f>0){
   k.yaw=.7f*sinf(t*1.3f+r.who%9);
   F::feel(k,r.fear>.6f?F::Scared:F::Straining,t,r.who);
   if(r.pace<=.1f){
    k.lean=.12f*f;
    for(int j=0;j<2;j++)k.bend[j]=.55f*f;
    // Nothing within reach: down low, feet apart.
    if(r.fear>.55f&&r.how==Standing&&!r.hands.mask){const float w=F::ramp(.55f,.85f,r.fear),hip=F::hipHigh-.20f*w;for(int j=0;j<2;j++){F::leg(k,j,(j?-.17f:.19f)*w,F::ankleHigh,hip,0);k.splay[j]=.16f*w;}k.sink=F::hipHigh-hip;k.lean=.12f*f+.34f*w;k.nod=-.12f*w;}
   }
  }
  k.sway-=.12f*tip;k.lean-=.10f*back_;return;}
 if(atControls(l,i)&&r.at.z<A::cabin[l.model].z0){flying(l,r,i,t,k);k.sway-=.12f*tip;k.cock+=.08f*tip;k.lean+=back_<0?-.25f*back_:0;if(r.hurt){F::feel(k,F::Hurt,t,r.who);k.nod=.7f;k.lids=1;k.lean+=.25f;}(void)light;return;}
 k=F::sit(t,r.who,.475f/look.tall);const U way=r.who>>7&15;const float calm=1-F::ramp(.10f,.30f,r.fear);
 if(calm>.5f&&!(l.dropped[i]&1)){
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
 // Most cannot keep their eyes off it: where the hole is, or where it was hit.
 if(l.hitAt&&U(simTick)-l.hitAt<1500&&r.fear>.12f&&rnd(r.who+41)<.75f){const V d=l.where-r.at;const float far=len(d),turn=atan2f(dot(d,side),dot(d,r.f));if(far<16&&ab(turn)<2.3f){const float w=F::ramp(.12f,.4f,r.fear)*(1-F::ramp(9,16,far))*F::ramp(-.55f,-.2f,sinf(t*.7f+r.who%11));k.yaw+=(clamp(turn,-1.1f,1.1f)-k.yaw)*w;k.gaze+=(clamp(turn,-1.f,1.f)-k.gaze)*w;k.twist+=(clamp(turn,-1.f,1.f)*.35f)*w;}}
 if(light<.35f&&(r.fear>.2f||l.odd>.3f)){F::Stance g=k;for(int j=0;j<2;j++)F::reach(g,j,{.20f+(.05f+.12f*l.odd)*sinf(t*(5+3*l.odd)+j*2.1f+r.who%5),1.80f+(.05f+.13f*l.odd)*sinf(t*(6+3*l.odd)+j*1.7f+r.who%7),.30f+.10f*l.odd*cosf(t*7+j)},1.0f,.4f,.1f);k=F::mix(k,g,F::ramp(.35f,-.3f,light));} // no weight in their arms
 if(masked(l,r,i)){const float s=clamp((simTick-l.masks-70-rnd(r.who+77)*330)/45.f,0,1),b=.006f*sinf(t*3+r.who%7);F::Stance g=k;F::reach(g,r.who&1,{.175f+b,1.60f,.075f},.55f,.9f,.75f);g.nod=.05f;g.lean=mn(g.lean,.12f);g.cock*=.3f;k=F::mix(k,g,F::ramp(0,1,s));}
 if(r.hurt){F::feel(k,F::Hurt,t,r.who);k.nod=.6f;k.lids=1;}
}
static void face(F::Stance& k,const Rider& r,float t){if(r.shot==1){F::feel(k,F::Hurt,t,r.who);k.lids=.52f+.28f*sinf(t*2+r.who%11);k.mouth=.24f+.10f*sinf(t*3);}else if(r.hurt){F::feel(k,F::Hurt,t,r.who);k.lids=1;k.mouth=.22f;}else{F::feel(k,F::Scared,t,r.who);k.mouth=mx(k.mouth,.6f);}}
// Along a row, sideways, in small steps, a hand on the seat in front.
static void sidle(F::Stance& k,const Rider& r,float t){
 k=F::stand(t,r.who);const bool left=(r.at.x<0)==(r.f.z<0)?false:true;const float u=sinf(r.stride),go=clamp(r.pace*2,0,1);for(int j=0;j<2;j++){const float lift=mx(0,j?u:-u)*go;F::leg(k,j,.02f+.05f*lift,F::ankleHigh+.07f*lift,.895f,.25f*lift);k.splay[j]=.02f+.09f*go*(.5f+.5f*(j?u:-u));k.out[j]=.05f;
  F::reach(k,j,{.115f,1.19f,.15f},.2f,1.0f,.5f);}k.sink=F::hipHigh-.895f;k.lean=.03f;k.yaw=(left?-.8f:.8f)*go;k.gaze=k.yaw;if(r.fast)F::feel(k,F::Scared,t,r.who);
}
// Arms do not go through seats either. As far as they would, they are drawn in.
static void tuck(const Load& l,const A::State& a,const Rider& r,const F::Look& look,F::Stance& k){
 SeatBox near_[48];int n=0;const int m=l.model;for(int j=0;j<l.n&&n<42;j++){const V c=A::centreOfSeat[m][j]-r.at;if(ab(c.z)>1.05f||ab(c.x)>1.05f||ab(c.y-.5f)>.6f||!bolted(a,j))continue;n+=seatBoxes(m,j,near_+n);}if(!n)return;
 const int from=l.model*0+16;V b[Dolls::ballN];float rad[Dolls::ballN];Spin sp[limbs];V hips;F::Seen q{};q.foot=r.at;q.f=r.f;q.up={0,1,0};q.look=look;(void)from;
 const F::Stance was=k;F::Stance in=k;for(int j=0;j<2;j++){in.arm[j]=.12f;in.wide[j]=.02f;in.cross[j]=.55f;in.bend[j]=1.15f;in.shrug[j]=0;}
 float share[2]={0,0};for(int pass=0;pass<5;pass++){
  q.stance=k;Dolls::posed(q,hips,sp);Dolls::ballsOf(look,hips,sp,b,rad);bool hit[2]={};
  for(int i=0;i<Dolls::ballN;i++){const int limb=Dolls::build_[0].ball[i].part;if(limb<F::UpperL||limb>F::LowerR)continue;const int j=(limb-F::UpperL)&1;for(int x=0;x<n&&!hit[j];x++){const V g=Phys::mag(b[i]-near_[x].c)-near_[x].h;const V u{mx(0,g.x),mx(0,g.y),mx(0,g.z)};hit[j]=dot(u,u)<rad[i]*rad[i]*.55f;}}
  bool any=false;const float step_=.5f/(1<<pass);for(int j=0;j<2;j++){if(hit[j]&&share[j]<1)share[j]=pass?mn(1,share[j]+step_*2):.5f;else if(!hit[j]&&share[j]>0)share[j]=mx(0,share[j]-step_);any|=share[j]>0;}if(!any)return;
  for(int j=0;j<2;j++){const float s=share[j];auto mid=[&](float x,float y){return x+(y-x)*s;};k.arm[j]=mid(was.arm[j],in.arm[j]);k.wide[j]=mid(was.wide[j],in.wide[j]);k.cross[j]=mid(was.cross[j],in.cross[j]);k.bend[j]=mid(was.bend[j],in.bend[j]);k.shrug[j]=mid(was.shrug[j],in.shrug[j]);}
 }
}
// How one of them is, just now: where the feet are, which way up, and the pose. True if a fallen body.
static bool shape(Load& l,int i,const A::Attitude& Q,V at,float t,float mixing,V& foot,V& f,V& up,F::Stance& k,Kit& held,F::Limp& w){
 auto& r=l.r[i];bool hang=false;
 if(r.how==Crawling){
  up={0,1,0};f=level(Q.rotate(r.f)+V{.0001f,0,0});held=0;
  if(!Moves::take(crawl.get(),r.stride,l.look[i].woman>.5f,k))k=F::stand(t,r.who);
  F::feel(k,r.trapped?F::Scared:F::Straining,t,r.who);return false;
 }
   if(r.how==Going_){
    if(r.leg==4&&r.to.y<.5f){const V to{r.turn.x,r.turn.y,r.turn.z};const float T=.30f+__builtin_sqrtf(2*mx(.05f,foot.y-to.y)/9.81f),u=clamp(r.loose/T,0,1);foot=V{foot.x+(to.x-foot.x)*u,foot.y+(to.y-foot.y)*u*u+.35f*4*u*(1-u)*.5f,foot.z+(to.z-foot.z)*u};f=level(Q.rotate(r.hold));up={0,1,0};k=F::stand(t,r.who);for(int j=0;j<2;j++){F::leg(k,j,.10f+.14f*j,.18f+.06f*j,.80f,-.3f);F::reach(k,j,{.20f,1.55f+.08f*sinf(t*11+j*2),.36f},1,.7f,.1f);}k.sink=.10f;F::feel(k,F::Scared,t,r.who);}
    else if(r.leg==4&&r.pace<.1f){k=F::sit(t,r.who,.10f);k.lean=-.35f;for(int j=0;j<2;j++){F::reach(k,j,{.165f,1.22f,-.06f},.7f,.6f,.45f);k.thigh[j]=1.45f;k.knee[j]=.12f;k.foot[j]=.1f;}f=Q.rotate({-1,0,0});F::feel(k,F::Shocked,t,r.who);}
    else if(r.wait>0){posture(l,r,i,t,k,held);held=0;F::Stance g;if(r.side)sidle(g,r,t);else g=F::stand(t,r.who);k=F::mix(k,g,F::ramp(.6f,.05f,r.wait));}
    else if(r.leg==0&&r.side)sidle(k,r,t);
    else{k=r.pace>.1f?F::walk(r.stride,r.pace,1.1f,r.who,l.look[i].woman>.5f):F::stand(t,r.who);if(r.fast){if(r.pace>1.7f)F::bolt(k,t,r.who,r.stride,l.look[i].woman>.5f);F::feel(k,F::Scared,t,r.who);}}
   }else if(r.how==Standing&&r.wait>0){one.seed=r.who;one.look=l.look[i];one.prone=r.leg;one.f=r.f;V p=r.at,g=r.f,y={0,1,0};k=rising(one,1-r.wait,t,p,g,y);foot=at+Q.rotate(p);f=Q.rotate(g);up=Q.rotate(y);}
   else posture(l,r,i,t,k,held);
   if(r.doll&&Dolls::alive(r.doll)){w=Dolls::shown(r.doll,mixing,F::ramp(0,1,r.loose));w.hips+=at;hang=true;if(r.loose>.5f){face(k,r,t);held=0;}}
   else if(r.still>=0){const auto& u=still[r.still];const Spin z=spinOf_(Q);w.w=r.how==Standing?F::ramp(0,1,r.loose):1;w.hips=at+Q.rotate(u.hips);for(U b=0;b<limbs;b++)w.q[b]=z*u.q[b];hang=true;face(k,r,t);held=0;}
 if(!hang&&!r.hurt&&r.how==Belted&&!atControls(l,i)&&l.fear>.6f&&!l.of->crashed){
  const float w=F::ramp(.6f,.94f,l.fear);Moves::play(k,protect.get(),w,l.look[i].woman>.5f,w);
 }
 if(!hang&&(r.how==Standing||(r.how==Going_&&r.leg<4&&r.wait<=0)))tuck(l,*l.of,r,l.look[i],k);
 if(!hang&&!r.hurt&&r.trapped&&r.how==Standing)Moves::play(k,Moves::signalHelp.get(),.5f+.5f*sinf(t*3),l.look[i].woman>.5f);
 if(!hang&&i>=l.n+flyers&&r.how==Going_&&r.fast&&r.leg==1&&!r.via&&r.pace<=.1f)Moves::play(k,direct.get(),.5f+.5f*sinf(t*3),l.look[i].woman>.5f,.9f,nullptr,r.hold.x<0);
 if(!hang&&r.hands.step!=0){
  const float side=r.hands.step<0?-1.f:1.f;
  k.sway+=side*.18f;k.splay[side*r.f.z>0?0:1]+=.24f;k.yaw=side*.42f;
 }
 if(!hang&&r.hands.mask){held=0;graspPose(l,r,i,k);}
 return hang;
}
#include "passenger_hits.inc"
static U goneOf(const Rider& r){return r.doll&&Dolls::alive(r.doll)?Dolls::doll[r.doll-1].detached:!r.doll&&r.still>=0?still[r.still].gone:0;}
static void draw(){
 Stain::cabinN=0;shown=0;A::nThingsShown=0;if(!mapMode||!load)return;drawThings_();const float t=Actors::clockTime,mixing=clamp(Phys::blend,0,1);
 for(int n=0;n<loads;n++){
  auto& l=load[n];if(!l.of||!l.of->exists)continue;const A::State& a=*l.of;const int m=l.model;const V eye=camera.eye;if(A::awayFrom(a,eye)>A::length(m)*.5f+75)continue;const bool open=a.tears||a.snapped||A::doorOpen(a);
  A::Attitude q[3];V o[3];bool in=false;for(int k=0;k<3;k++){if(!l.part[k].known)continue;const A::CrashFX::Frame f(a,k==0?0:k==1?1:A::aftBay);q[k]=f.q;o[k]=f.offset;const V e=q[k].inverse(eye-o[k]);in|=e.x*e.x+e.y*e.y<(A::cabin[m].half+.35f)*(A::cabin[m].half+.35f)&&e.z>(A::fore[m].n?A::deckFront(m)-.6f:A::cabin[m].z0-2.5f)&&e.z<A::cabinEnd[m]+.6f;}
  drawSpray(l,q,o,eye,mixing);
  for(int i=0;i<l.n+l.crew;i++){
   auto& r=l.r[i];if(r.how==Nobody)continue;
   if(r.how==Flung){if(!r.doll||!Dolls::alive(r.doll))continue;F::Limp w=Dolls::shown(r.doll,mixing,1);if(Dolls::doll[r.doll-1].owner)w.hips+=o[0];const V d=w.hips-eye;const float far=dot(d,d);if(far>150*150||!inView(d,1.4f,far))continue;F::Stance k;face(k,r,t);F::add(w.hips-V{0,.9f,0},{1,0,0},{0,1,0},l.look[i],k,1);F::slack(w);++shown;continue;}
   const bool seen=!in&&atControls(l,i)&&r.at.z<A::cabin[m].z0; // through the windscreen
   if(!in&&!open&&!seen&&!(r.how==Going_&&r.leg==4))continue;const int part=partOf(a,r.at.z);if(!l.part[part].known)continue;
   if(!in&&!a.snapped&&r.leg!=4&&!seen&&!r.away){bool near_=A::doorOpen(a)&&ab(r.at.z-A::doorway[m].z)<3;for(int h=0;h<a.tears&&!near_;h++)near_=ab(a.hole[h].p.z-r.at.z)<a.hole[h].h.z+3.2f&&ab(a.hole[h].p.y-r.at.y-1)<a.hole[h].h.y+2;if(!near_)continue;}
   const auto& Q=q[part];V foot=o[part]+Q.rotate(r.at),f=Q.rotate(r.f),up=Q.y;const V d=foot+up*.95f-eye;const float far=dot(d,d);if(far>(r.away?150.f*150:58.f*58)||!inView(d,1.6f,far))continue;if(len(d+up*.55f)<.42f||far<.30f*.30f)continue;
   F::Stance k;Kit held=0;F::Limp w;const bool hang=shape(l,i,Q,o[part],t,mixing,foot,f,up,k,held,w);
   if((U(simTick)+r.who*7u)%(170u+r.who%130u)<8u)k.lids=1;
   F::Look& look_=l.look[i];const Kit was=look_.kit;look_.kit|=held;grip(k,look_,r.pace);F::add(foot,f,up,look_,k,r.away?1:in?0:.35f);if(hang){const U gone=Stain::much()==2?goneOf(r):0;w.cut=Dolls::cutOf(gone);F::slack(w);for(int e=0;e<4;e++)if(gone>>Dolls::ends[e]&1){const V by=r.doll?Dolls::separation(Dolls::doll[r.doll-1],mixing,Dolls::ends[e]):Q.rotate(still[r.still].off[e]);F::Limp piece=w;piece.cut=-e-1;piece.hips+=by;F::add(foot+by,f,up,look_,k,r.away?1:in?0:.35f);F::slack(piece);}}else if(l.masks&&far<11*11&&masked(l,r,i)){F::Seen s{};s.foot=foot;s.f=f;s.up=up;s.look=look_;s.stance=k;wearMask(l,i,s,Q,o[part]);}look_.kit=was;++shown;
  }}
 worn_=mx(worn_,shown);
}
}
