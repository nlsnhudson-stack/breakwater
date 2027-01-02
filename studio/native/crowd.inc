// The people of a Studio map. Those near a player are alive: they walk the
// footways, turn corners, cross over, stop for their phones, take a seat at a
// cafe, serve, cook, dig and drive. When something goes off they look, run,
// hide, watch from where it feels safe, and drift back. Police, firefighters
// and paramedics come running. None of it touches the town itself, so what a
// saved game or a replay holds is the same with or without them.
namespace Crowd {
namespace F=Figures;
enum Pose:B {Stand,Sit,Type,Serve,Wait,Browse,Lounge,Toil,Sweep,Chat,Fish,Drive,Train,Swing,Kneel,Look,Clip,Guard,Phone,Cook,Dance,Play,Film,Hold,Spray,Point,Report,Shoot,Queue,Act,poses};
enum State:B {Stroll,AtPost,Going,Startled,Flee,Cower,Gaze,Fall,Down,Rise,Surrender,Attend,Leave,Board,Crawl,states};
// look: which of the 2048 people in their line of work, plus one, if Studio chose them.
struct Place {V p;U key;B dir,pose,wear,chance;bool room;unsigned short look;U address;int next;B person;bool unsafe,flying;};
struct Soul {
 U breach,partner,chatUntil;float chatSide;B resident;
 bool far;V p,was,f,go,threat,v,goal;U nextLook,nextFoot;float stride,pace,speed,fear,floor,seat,turn,tilt;State state;B pose,job,open,hurt,kin;bool stuck,left;U trod,seed,key,since,until,alert,aimed;int post,helped,incident;
 StreetLife::Route route;bool back;float side;F::Look look;F::Stance now,from;float drawn,fade;U doing;
 // On duty with a vehicle: which one, what part they play in it, and what they have in hand.
 B dropped,unit,part,turnNo,carried;bool near;int held;U patient;float water;V jet,lead;
 // Fallen: which loose body is theirs, how much of the pose is still its own, and which way up they landed.
 int doll;float loose,carriedPose;bool prone;
 // Past helping, and then once somebody has made sure of it.
 B dead;
 float tumble,spin,airTime,recoilPitch,recoilRoll,recoilTurn;
 // The way round (paths.inc): the route they hold and the corner of it they make for, whether they have asked, and for what.
 short trail;B corner,ask,astray;U askedAt,barredFrom;V aim_;
 // Turned back lately, and how often; and a step aside that is still being taken.
 B flips;U flipAt;V slip;
 // Hurt: which arms and legs are no use to them, how fast they bleed (4 is past stopping), how
 // much they have lost, and how the arm that hangs is swinging (wounds.inc). Lame: not up to standing.
 B armOff,legOff,bleed,lame;
 V refuge,other,trip;U threatUntil,otherUntil,refugeUntil,consider,tripKey,tripUntil,checkBack,aimTick;int mate;float tripSpeed;B focus;bool saw,covered;
 U struckAt,buckleAt,printAt,restUntil,helpUntil,aidKey;int aidIndex;B danger;V lastPrint;
 // At a crash (tape.inc, rescue.inc): come to watch it, at which place along the tape, and whether they
 // will not be told; when somebody minded them, gave them a push, and when they reeled from one.
 B watch,saved,beat;bool pushy;short place_;U minded,shove,reel;
 // Being got out (rescue.inc): what they are doing about it, by which way and at which call, how far up the
 // ladder, whom they fetch or hand a blanket to; and whether they have one, or a sheet over them.
 B task,way,scene,foil,sheet,balked;bool waits;V askedFrom;float high;U rider,held_,foilAt,beganAt;
 float lost,armA[2][2],armV[2][2],paceWas;
 // How they carry themselves, and how shaken they are (manner.inc, fear.inc): which way they faced and how
 // fast they went a tick ago; how far they give way to others; what has their eye; and what they hold on to.
 V faced;float paced,turnRate,swivel,surge,hill,dodge,giving,dread;V heed;int heedFrom,heedUntil,barged;U sawKey;bool above;
 V hold,holdN,brace;int holdRow,holdFrom,holdEnd,holdMiss;B holdArm;
 B bag; // 1 a case on wheels beside or behind them, 2 a rucksack for the journey
};
}
namespace Emergency {static void work(Crowd::Soul& s);static bool inside(V p);static V middle(V p);static void step();static void spray();static void draw();static void reset();static void blast(V p,float r);static bool following(const Crowd::Soul& s);static bool holding(const Crowd::Soul& s);static void settleAt(Crowd::Soul& s);static bool watchOn(Crowd::Soul& s);
static bool aloft(Crowd::Soul& s);static bool survivor(Crowd::Soul& s);static bool climbOut(Crowd::Soul& s,V sill);static bool ladderBusy(V sill);static bool holdOn(const Flight::State& a,int part,V local,V out,V sill,float drop);
static bool posed(const Crowd::Soul& s,float t,float mixing,Figures::Stance& k,V& p,V& f,V& up,Figures::Kit& held,U& now);}
namespace Fares {static void step();static void draw();static void reset();static void board(Crowd::Soul& s);static void alarm(V p,float r);}
namespace Boarding {static void step();static void draw();static void reset();static void board(Crowd::Soul& s);static void queue(Crowd::Soul& s);static void suitcase(const Crowd::Soul& s,V p,V f,bool sits,float pace);}
namespace Events {static void step();static void reset();static void board(Crowd::Soul& s);static void pose(const Crowd::Soul& s,Figures::Stance& k,float t);}
namespace Aboard {static void step();static void draw();static void clear();}
namespace Crowd {
constexpr int most=600,strollers=320,seated=250;
static Soul souls[most];static int count;
static Place* places;static int placeN;static U* cellAt;static int cellsX,cellsZ;static V corner;constexpr float cell=16;
static U gone[128],goneAt[128];static int goneN;
struct Incident {V p;float score;U first,last;int sent;B kind;};static Incident incidents[4];
static V lastEye[2]={{1e9f,0,0},{1e9f,0,0}};static U fresh;static int fled,fallen,healed;
static float rnd(U a){return Phys::noise(a);}
static float flat2(V a){return a.x*a.x+a.z*a.z;}
static V level(V a){a.y=0;return norm(a);}
static float yawOf(V f){return atan2f(-f.z,f.x);}
static V aim(float yaw){return {cosf(yaw),0,-sinf(yaw)};}
#include "routines.inc"
static void clearPaths();
static void clearAll(){Routine::reset();count=0;Stain::clear();Aboard::clear();Dolls::clearAll();goneN=0;memset(gone,0,sizeof gone);memset(incidents,0,sizeof incidents);fresh=simTick+40;Emergency::reset();Fares::reset();Boarding::reset();Events::reset();clearPaths();}
// ---- Where they belong --------------------------------------------------------
static void survey(){
 if(places)return;Routine::load();int n=0;const U few=World::postCount;
 if(few)for(U i=0;i<World::head.places;i++){auto& a=World::places[i];n+=int(World::postFrom[a.part+1]-World::postFrom[a.part]);}
 Place* loose=make<Place>(n+1);places=make<Place>(n+1);V low{1e9f,0,1e9f},high{-1e9f,0,-1e9f};
 // Whoever is in a building with a boarding queue has somewhere to fly to.
 static bool travels[25000];if(few)for(U i=0;i<World::head.places;i++){auto& a=World::places[i];const U b=U(World::ownerAt(i)-70000);if(b<25000u)for(U k=World::postFrom[a.part];k<World::postFrom[a.part+1];k++)if(!(World::posts[k].wear&128)&&World::posts[k].pose==Queue)travels[b]=true;}
 if(few)for(U i=0;i<World::head.places;i++){
  auto& a=World::places[i];const U turn=a.owner>>30;const int owner=World::ownerAt(i);
  for(U k=World::postFrom[a.part];k<World::postFrom[a.part+1];k++){
   auto q=World::posts[k];unsigned short look=0;if(q.wear&128){look=(unsigned short)(1+q.chance+(q.pose>>5)*256);q.pose&=31;q.wear&=127;q.chance=255;}
   if(q.pose>=poses||q.wear>=F::jobs)continue;const bool room=owner>=70000&&owner<95000;
   const U address=room?((U(owner)-70000u)<<16)+(k-World::postFrom[a.part])+1:0;
   const U key=room?0x80000000u|address:0xe0000000u|(Phys::mix(U(owner)*331u+(k-World::postFrom[a.part])*7u)&0x0fffffffu);
   if(!(room&&q.pose==Type&&q.wear==F::Smartly)&&rnd(key)*255>q.chance){
    bool reserved=false;
    if(address)for(int i=0;i<Routine::size&&!reserved;i++)for(U a:Routine::shifts[i].where)reserved|=a==address;
    if(!reserved)continue;
   }
   V p=streetOrigin+a.p+World::turned({q.x*.02f,q.y*.02f,q.z*.02f},turn);loose[placeN++]={p,key,B(q.dir+turn*64),q.pose,q.wear,q.chance,room,look,address,-1,0,false,room&&travels[owner-70000]};
   low={mn(low.x,p.x),0,mn(low.z,p.z)};high={mx(high.x,p.x),0,mx(high.z,p.z)};
  }}
 if(!placeN){corner={};cellsX=cellsZ=1;}else{corner=low;cellsX=int((high.x-low.x)/cell)+1;cellsZ=int((high.z-low.z)/cell)+1;}
 cellAt=make<U>(U(cellsX)*cellsZ+1);auto of=[&](V p){return U(int((p.z-corner.z)/cell))*cellsX+U(int((p.x-corner.x)/cell));};
 for(int i=0;i<placeN;i++)++cellAt[of(loose[i].p)+1];for(U i=0;i<U(cellsX)*cellsZ;i++)cellAt[i+1]+=cellAt[i];
 U* to=make<U>(U(cellsX)*cellsZ+1);memcpy(to,cellAt,sizeof(U)*(U(cellsX)*cellsZ+1));for(int i=0;i<placeN;i++)places[to[of(loose[i].p)]++]=loose[i];dealloc(to);dealloc(loose);
 Routine::index();logline("CROWD places=%d of %d",placeN,n);
}
template<class Fn> static void near(V p,float r,Fn&& fn){
 if(!placeN)return;const int x0=int(mx(0,(p.x-r-corner.x)/cell)),x1=int(mn(float(cellsX-1),(p.x+r-corner.x)/cell)),z0=int(mx(0,(p.z-r-corner.z)/cell)),z1=int(mn(float(cellsZ-1),(p.z+r-corner.z)/cell));
 if(p.x+r<corner.x||p.z+r<corner.z)return;
 for(int z=z0;z<=z1;z++)for(U i=x0<=x1?cellAt[z*cellsX+x0]:0,e=x0<=x1?cellAt[z*cellsX+x1+1]:0;i<e;i++)fn(int(i));
}
static int struck;
static bool body(V p){return !overlap(p+V{0,1.04f,0},{.2f,.66f,.2f});}
static float under(V p,float drop=1.2f){float y=mx(groundY(p+V{0,.5f,0},.5f+drop),Flight::wreckFloor(p+V{0,.5f,0},.5f+drop,.196f)),t;if(Phys::Mound::count&&Phys::Mound::top(p.x,p.z,t)&&t>y&&t<=p.y+.5f)y=t;return y;}
// Is there a way on from here? Kerbs, steps and thresholds are nothing.
static bool sharing; // many are being moved on at once, each by itself
static V eyeOf(int i){return i?guest.eye:user.eye;}
static float away(V p){float d=len(p-eyeOf(0));if(split)d=mn(d,len(p-eyeOf(1)));return d;}
static bool seatPose(int q);
#include "paths.inc"
static int looks; // how many more may feel their way in this tick; the rest keep to their course
static bool way(V p,V dir,float reach,float& floor){
 if(!sharing)--looks;
 V q=p+dir*reach;const float y=under(q,.75f);if(y<-900||ab(y-p.y)>.56f)return false;q.y=y;if(!body(q))return false;if(const int c=Paths::vehicle(q);c>=0&&Paths::vehicle(p,-.05f)!=c)return false;floor=y;return true;
}
static bool outdoors(V p){return !overlap(p+V{0,9.f,0},{.05f,6.8f,.05f});}
static bool taken(U key){for(U g:gone)if(g==key)return true;return false;}
static bool seen(V p){V d=p+V{0,1,0}-camera.eye;return split||inView(d,1.6f,dot(d,d));}
static Soul* born(V p,V f,U key,U job){
 if(count>=most)return nullptr;Soul& s=souls[count++];memset((void*)&s,0,sizeof s);s.p=s.was=p;s.f=f;s.go=f;s.key=key;s.seed=Phys::mix(key*7u+3u);s.job=B(job);s.look=F::dress(s.seed,job);s.floor=p.y;s.speed=1.12f+.42f*rnd(s.seed+5);s.post=-1;s.helped=s.incident=-1;s.open=1;s.since=simTick;s.look.wear|=0;s.now=F::stand(0,s.seed);return &s;
}
static void carry(Soul& s){
 using namespace F;auto& k=s.look.kit;k&=~(bit(F::Phone)|bit(Cup)|bit(Broom)|bit(F::Clip)|bit(Hose)|bit(F::Basket)|bit(F::Paper)|bit(Snack)|bit(F::Mic)|bit(F::Camera));if(s.pose==Report)k|=bit(F::Mic);if(s.pose==Shoot)k|=bit(F::Camera);
 const Pose q=Pose(s.pose);if(q==Phone||q==Film)k|=bit(F::Phone);if(q==Clip)k|=bit(F::Clip);if(q==Spray)k|=bit(Hose);if(q==Sweep)k|=bit(Broom);if((q==Chat||q==Wait||q==Queue)&&s.seed%5==0)k|=bit(Cup);
 if(q==Sit){const int pick=s.seed%6;if(pick==0||pick==3)k|=bit(Cup);if(pick==1&&s.seed%12==1)k|=bit(F::Paper);if(pick==2)k|=bit(Snack);if(pick==5)k|=bit(F::Phone);}
 if(q==Browse&&s.post>=0&&!s.open&&s.seed%4&&!(k&bit(F::Shopping)))k|=bit(F::Basket);
}
static bool seatPose(int q){return q==Sit||q==Type||q==Lounge||q==Drive||q==Swing;}
static void settle(Soul& s,const Place& a,int i){
 s.post=i;s.state=AtPost;s.pose=a.pose;s.p=s.was=a.p;s.f=s.go=aim(a.dir*(6.2831853f/256));s.since=simTick;s.until=simTick+60*(50+U(120*rnd(s.seed+simTick)));
 if(seatPose(a.pose)){float g=groundY(a.p-V{0,.14f,0},1.3f);if(g<-900)g=a.p.y-.47f;s.seat=clamp(a.p.y-g,.12f,.9f);s.p.y=s.floor=g;if(a.pose==Drive||a.pose==Swing){s.p.y=s.floor=a.p.y-.46f;s.seat=.46f;}}
 else s.floor=s.p.y;
 s.was=s.p;s.open=!a.room||outdoors(s.p);carry(s);
 if(a.flying&&!s.bag&&(s.job==F::Civilian||s.job==F::Smartly)){const float r=rnd(s.seed+41);s.bag=r<.58f?1:r<.86f?2:3;if(s.bag==2)s.look.kit|=F::bit(F::Rucksack);if(s.bag==3)s.look.kit|=F::bit(F::Bag);}
}
static bool fits(const Place& a,V& p){
 p=a.p;if(seatPose(a.pose)){const float g=groundY(a.p+V{0,.10f,0},.7f);return g>a.p.y-.5f&&!overlap(a.p+V{0,.62f,0}+aim(a.dir*(6.2831853f/256))*.06f,{.12f,.36f,.12f});}
 const float g=under(p,a.room?.7f:1.f);if(g<-900||ab(g-p.y)>.6f)return false;if(!a.room&&(a.pose==Wait||a.pose==Phone||a.pose==Look||a.pose==Chat)&&g<p.y-.06f)return false; // off the kerb
 p.y=g;return body(p);
}
static float busy(V p){int n=0;near(p,26,[&](int i){n+=places[i].room&&(places[i].pose==Serve||places[i].pose==Wait||places[i].pose==Browse)&&ab(places[i].p.y-p.y)<3;});return clamp(n/16.f,0,1);}
// ---- Who is about -------------------------------------------------------------
static void manage(){
 survey();const bool other=split&&(simTick/64&1);const V eye=eyeOf(other);auto& last=lastEye[other];if(len(eye-last)>60){fresh=simTick+30;}last=eye;StreetLife::around(eye);
 static U live[2048];memset(live,0,sizeof live);auto slot=[&](U key){U h=Phys::mix(key)&2047;while(live[h]&&live[h]!=key)h=(h+1)&2047;return h;};
 const int hour=Routine::hour();int walking=0,placed=0;
 for(int i=0;i<count;){
  Soul& s=souls[i];const float d=away(s.p);const bool calm=s.state==Stroll||s.state==AtPost||s.state==Leave;const float reach=s.post>=0&&s.state==AtPost&&places[s.post].room&&!s.open?(Routine::desk(places[s.post])?136.f:56.f):s.state==Attend?260.f:165.f;
  bool drop=d>reach||(s.state==Leave&&!seen(s.p)&&d>18)||(s.state==Cower&&simTick>s.until&&!seen(s.p))||(s.state==Down&&s.hurt&&simTick-s.since>60*90&&!seen(s.p));if(calm&&s.p.y<eye.y-60&&!split&&!(s.post>=0&&Routine::desk(places[s.post])))drop=true;
  if(s.state==AtPost&&s.post>=0&&!places[s.post].unsafe&&!Routine::active(places[s.post],hour)&&!seen(s.p)&&d>12)drop=true;
  if(calm&&d<150&&seen(s.p)&&!split)drop=false;
  if(s.resident&&(s.dead||s.bleed||s.hurt))Routine::missing[s.resident-1]=true;if(s.part==99)drop=true;
  if(drop){if(!calm||s.hurt){gone[goneN%128]=s.key;goneAt[goneN++%128]=simTick;}s=souls[--count];continue;}
  live[slot(s.key)]=s.key;walking+=s.post<0;placed+=s.post>=0;++i;
 }
 for(int i=0;i<128;i++)if(gone[i]&&simTick-goneAt[i]>60*150)gone[i]=0;
 const bool start=U(simTick)<fresh;
 // The nearest empty places first, a few at a time once the street is full.
 struct Pick {float d;int i;};static Pick picks[4096];int n=0;
 near(eye,124,[&](int i){
  auto& a=places[i];const float d=len(a.p-eye);const bool work=Routine::desk(a);
  if(n>=4096||d>(work?122.f:a.room?50.f:110.f)||!Routine::active(a,hour))return;
  if(a.room&&!work&&ab(a.p.y+1.4f-eye.y)>6.5f)return;
  if(work&&d>32&&!split&&!inView(a.p+V{0,1,0}-camera.eye,14,d*d))return;
  if(live[slot(a.key)]||(!start&&d<(a.room?34.f:80.f)&&seen(a.p)))return;
  picks[n++]={d+(work&&d>28?18.f:0.f)-(a.person?30.f:0.f),i};
 });
 int budget=start?90:14;while(budget>0&&n&&placed<seated&&count<most-20){
  int b=0;for(int j=1;j<n;j++)if(picks[j].d<picks[b].d)b=j;const auto k=picks[b];picks[b]=picks[--n];auto& a=places[k.i];const U h=slot(a.key);--budget;if(live[h]||taken(a.key))continue;V p;if(!fits(a,p))continue;bool scared=false;for(auto& q:incidents)scared|=q.score>0&&simTick-q.last<60*80&&len(q.p-p)<70;if(scared)continue;
  Soul* s=born(p,{1,0,0},a.key,a.wear);if(!s)break;s->resident=a.person;if(a.look)s->look=F::dress(Phys::mix((a.look-1u)*7u+3u),a.wear);settle(*s,a,k.i);if(!seatPose(a.pose)){s->p.y=s->was.y=s->floor=p.y;}live[h]=a.key;++placed;
 }
 int more=start?300:10;
 for(int ring=0;ring<2;ring++)for(int k=0;k<StreetLife::towns&&more>0;k++)for(int j=0;j<StreetLife::town[k].n&&more>0;j++){
  auto& r=StreetLife::town[k].r[j];const V mid=(r.a+r.b)*.5f;const float d=len(mid-eye),long_=len(r.b-r.a);if(d>140||(d<62)==(ring==1))continue;if(!r.role)r.role=1+int(99*busy(mid));
  const float want=long_*(.034f+.25f*(r.role-1)*.01f);int people=int(want+rnd(r.seed));
  for(int q=0;q<people&&walking<strollers&&count<most-20;q++){
   const U key=(Phys::mix(r.seed*31u+U(q)*977u)&0x7fffffffu)|1u;const U h=slot(key);if(live[h]||taken(key))continue;
   const float u=rnd(key+11),along=long_*u;V p=r.a+r.f*along;if(!start&&(len(p-eye)<75&&seen(p)))continue;if(!start&&len(p-eye)<20)continue;
   U job=F::Civilian;const float roll=rnd(key+17);if(roll<.10f)job=F::Smartly;else if(roll<.13f)job=F::Jogger;else if(roll<.17f&&r.role>25)job=F::Police;else if(roll<.19f)job=F::Postie;else if(roll<.215f)job=F::Worker;else if(roll<.235f)job=F::Nurse;
   p.y=under(p,.6f);if(p.y<-900||!body(p))continue;Soul* s=born(p,r.f,key,job);if(!s)break;s->route=r;s->back=rnd(key+3)<.5f;s->f=s->go=s->back?-r.f:r.f;s->side=.30f;s->state=Stroll;s->until=simTick+60*(8+U(50*rnd(key+23)));if(job==F::Jogger)s->speed=2.9f;live[h]=key;++walking;--more;
   // Now and then somebody has company: a friend, or a child by the hand.
   if(job==F::Civilian&&rnd(key+29)<.24f&&count<most-20){const bool child=rnd(key+31)<.4f;const U other=key^0x40000000u;if(!live[slot(other)]){Soul* w=born(p,r.f,other,child?F::Child:F::Civilian);if(w){const float keep=s->speed=child?1.05f:s->speed;w->route=r;w->back=s->back;w->f=w->go=s->f;w->side=-.30f;w->state=Stroll;w->until=s->until;w->speed=keep;w->kin=1;s->kin=2;live[slot(other)]=other;++walking;}}}
  }
 }
}
// ---- Alarm --------------------------------------------------------------------
enum Kind {Shot,Blast,Collapse,Vehicle,Overhead};
static bool obscured(V from,V to){
 V d=to-from,n;float l=len(d);if(l<.18f)return false;
 V dir=d*(1/l);l-=.14f;return ray(from+dir*.07f,dir,l,n)!=-1;
}
static bool seeEvent(const Soul& s,V p){
 const V eyes=s.p+V{0,1.59f*s.look.tall,0},d=p-eyes;
 return dot(s.f,d)>-.12f*len(d)&&!obscured(eyes,p);
}
// What the services hear about. Two within a street of each other are one.
static void reported(V p,float score){
  int k=-1;for(int i=0;i<4;i++)if(incidents[i].score>0&&len(incidents[i].p-p)<55)k=i;if(k<0){k=0;for(int i=1;i<4;i++)if(incidents[i].last<incidents[k].last||incidents[i].score<=0)k=i;incidents[k]={p,0,U(simTick),U(simTick),0,0};}
  auto& q=incidents[k];q.kind=0;q.score+=score;q.last=simTick;
}
static void scare(V p,float r,int kind=Collapse){
 Fares::alarm(p,r);
 for(int i=0;i<count;i++){
  Soul& s=souls[i];const float d=len(s.p-p);if(d>r||s.state==Down||s.state==Fall||s.state==Rise)continue;const float fear=clamp(1.25f-d/r,.15f,1)*(kind==Overhead?.5f:1);
  if(s.state==Attend){s.alert=simTick;continue;}
  // A sound gives a sector. Only a clear view identifies the source exactly.
  const bool urgent=s.state==Flee||s.state==Startled||s.state==Cower;
  if(urgent&&d>len(s.threat-s.p)+6&&fear<=s.fear){s.other=p+aim(6.283f*rnd(s.seed+simTick/120))*mn(6.f,d*.25f);s.otherUntil=simTick+240;continue;}
  if(!urgent&&s.alert>simTick&&s.fear>=fear)continue;
  static U last;static int budget;if(last!=simTick){last=simTick;budget=24;}
  const bool seen=!s.far&&budget>0&&(--budget,seeEvent(s,p));
  const bool same=s.threatUntil>simTick&&flat2(s.threat-p)<6*6;
  const V estimate=p+aim(6.283f*rnd(s.seed+simTick/120))*mn(6.f,d*.25f);
  if(!same){s.other=s.threat;s.otherUntil=s.threatUntil;s.covered=false;s.refugeUntil=0;s.consider=0;s.trail=0;}
  s.saw=seen||(same&&s.saw);s.threat=seen?p:s.saw?s.threat:estimate;
  s.danger=B(kind);s.threatUntil=simTick+60*(kind==Shot?12:18);
  const float alarmFear=fear*(s.saw?1.f:.82f);
  s.fear=urgent?mx(s.fear,alarmFear):alarmFear;
  if(urgent){if(s.state==Cower&&(!same||d<14)&&!s.covered)s.until=simTick;continue;}
  const U when=simTick+2+U(d*.18f)+U(26*rnd(s.seed+simTick));
  if(!s.alert||s.alert<simTick||s.alert>when)s.alert=when;
 }
}
void alarm(V p,float r,int kind){
 if(!mapMode)return;if(count&&(kind==Blast||kind==Collapse)&&r>38)reported(p,r*.02f);scare(p,r,kind);
}
// How anybody is standing, sitting or running at this moment.
static F::Stance crawlPose(const Soul&,float,V&,V&,V&);
// A support stroke advances exactly as far back as the pelvis travels forward.
static void plantHands(const Soul& s,F::Seen& q,V base){
 const float k=s.look.tall;V side={-s.f.z,0,s.f.x};
 for(int i=0;i<2;i++)if(!(s.armOff>>i&1)){
  const float t=s.stride/6.2831853f+.5f*i,u=t-fl(t),returning=F::ramp(.59f,1,u);
  V p=base+s.f*((.766f-.68f*(u-returning))*k)+side*((i?1:-1)*.244f*k);
  float floor=s.far?base.y:groundY(p+V{0,.32f,0},.72f);
  if(ab(floor-base.y)>.29f)floor=base.y;
  p.y=floor+k*((s.look.woman>.5f?.023f:.027f)+.084f*4*returning*(1-returning));
  q.wristGoal[i]=p;q.planted|=1u<<i;
 }
}
static F::Seen posture(const Soul& s){F::Seen q{};q.foot=s.p;q.f=s.f;q.up={0,1,0};q.look=s.look;
 if(s.state==Crawl){q.stance=crawlPose(s,Actors::clockTime,q.foot,q.f,q.up);plantHands(s,q,s.p);return q;}
 q.stance=ab(Actors::clockTime-s.drawn)<.5f?s.now:F::stand(0,s.seed);return q;}
static bool limp(const Soul& s){return s.doll&&Dolls::alive(s.doll);}
static void bruise(F::Look& l,U seed,int n);
static void brace(Soul& s){
 if(!limp(s))return;
 auto& d=Dolls::doll[s.doll-1];
 if(s.dead){d.tone=0;return;}
 if(s.armOff||s.carried||d.held)return;
 auto q=posture(s);
 Moves::play(q.stance,Moves::fallBrace.get(),.88f,d.woman,1,nullptr,s.seed&1);
 F::Spin target[F::limbs];V hips;Dolls::posed(q,hips,target);
 const auto& build=Dolls::build_[d.woman];
 for(int j=0;j<int(F::limbs)-1;j++){
  const auto& joint=build.joint[j];
  if(joint.b>=F::UpperL&&joint.b<=F::LowerR)d.aim[j]=F::back(target[joint.a])*target[joint.b];
 }
}
static bool spared(const F::Look&);
static void throwDown(Soul& s,V v,float force){
 if(s.state==Down&&limp(s)&&!s.carried){Dolls::hit(s.doll,Dolls::doll[s.doll-1].p[F::Trunk],v*.8f,.9f);s.hurt=B(s.hurt||(force>7.5f&&!spared(s.look)));return;}
 if(s.state==Down&&s.hurt&&force<6)return;if(s.state==AtPost&&s.post>=0&&seatPose(s.pose))s.p.y=mx(s.p.y,s.floor);
 s.tumble=s.airTime=0;s.spin=clamp(len(v)*.45f,.8f,6.f)*(s.seed&1?-1.f:1.f);
 s.state=Down;s.since=simTick;s.v=v;s.hurt=B(s.hurt||(force>7.5f&&!spared(s.look)));s.until=simTick+60*(3+U(4*rnd(s.seed+simTick)));s.tilt=0;s.doll=0;s.loose=0;if(away(s.p)<78){s.doll=Dolls::start(posture(s),v,s.seed+simTick);s.loose=1;if(force>3)brace(s);}if(s.doll&&!s.dead&&!s.hurt&&force<9)Dolls::doll[s.doll-1].steady=clamp(1.25f-.06f*force-.07f*len(v),0,1);if(!s.doll&&flat2(v)>.05f)s.f=-level(v);s.post=-1;++fallen;if(force>7.5f){bruise(s.look,s.seed+simTick,2+int(force>11));}
 puff({s.p+V{0,1,0},.08f,s.look.colour[F::Top],PuffVisualOnly|3u,v*.2f});
}
#include "manner.inc"
static bool steer(Soul& s,V want,float speed,const V* to=nullptr);static void footing(Soul& s);
#include "wounds.inc"
// Far more than there is in anybody: heavy drops, splashes on the ground all round and on
// whatever stands behind them.
static void drench(Soul& s,V p,V dir,float k){
 if(Stain::much()!=2||away(p)>110)return;const U key=s.seed+simTick*3u;
 for(int i=0;i<int(10+14*k);i++){const U h=Phys::mix(key+U(i)*61u);Stain::fling(p,dir*(1.5f+5.f*rnd(h)*k)+V{rnd(h+1)-.5f,.35f+.9f*rnd(h+2),rnd(h+3)-.5f}*(2.6f+1.6f*k),.016f+.034f*rnd(h+4)*rnd(h+5),h);}
 const float y0=s.p.y;for(int i=0;i<int(3+4*k);i++){const U h=Phys::mix(key+U(i)*173u+9u);const float a=6.283f*rnd(h),r=.25f+2.1f*rnd(h+1);const V q=s.p+V{cosf(a)*r,0,sinf(a)*r}+V{dir.x,0,dir.z}*(1.1f*k);const float y=groundY({q.x,y0+.5f,q.z},1.1f);if(y>-900)Stain::put({q.x,y,q.z},{0,1,0},.13f+.30f*rnd(h+2)*k,Stain::Splat);}
 for(float t=.4f;t<4.2f;t+=.08f){const V q=p+dir*t;if(!overlap(q,{.02f,.02f,.02f}))continue;if(ab(dir.y)>.75f)break;const V n=ab(dir.x)>ab(dir.z)?V{dir.x>0?-1.f:1.f,0,0}:V{0,0,dir.z>0?-1.f:1.f};Stain::put(q-dir*.06f,n,.30f+.35f*rnd(key+5),Stain::Splat);break;}
}
static void dismember(Soul& s,V origin,int n,float push){
 if(!limp(s)||Stain::much()!=2||spared(s.look))return;auto& d=Dolls::doll[s.doll-1];const U had=d.detached;
 if(!Dolls::tearOff(d,origin,n,push,obscured))return;
 for(U i:Dolls::ends)if((d.detached&~had)>>i&1){const V dir=norm(d.p[i]-origin+V{0,.3f,0});Stain::spray(d.p[i],dir,3.6f,14,s.seed+simTick+i);Stain::spray(d.p[i],norm(V{dir.z,.9f,-dir.x}),2.2f,7,s.seed+simTick+i*31u);}
}
static void blastInjury(Soul& s,V origin,float strength){
 if(s.carried||spared(s.look)||strength<.96f||obscured(origin,s.p+V{0,.91f,0}))return;
 s.dead=1;s.hurt=1;s.bleed=4;s.lame=0;
 if(!limp(s))return;
 auto& d=Dolls::doll[s.doll-1];d.tone=0;
 drench(s,d.p[F::Trunk],norm(d.p[F::Trunk]-origin),clamp(strength-.7f,.25f,1));
 for(int i=0;i<3;i++){const U h=Phys::mix(s.seed+simTick+U(i)*71u);const V dir=norm(d.p[F::Trunk+h%3]-origin);const Met m=meets(s,origin,dir,14);if(m.limb>=0){F::Limp l;const auto q=posed(s,l);impactMark(s.look,q,m,dir,h);}}
 gash(s.look,s.seed+simTick,strength>1.13f?3:2,strength>1.13f?3:2);
 if(strength<1.13f||Stain::much()!=2)return;
 dismember(s,origin,1+(strength>1.25f)+(strength>1.36f)+(strength>1.46f),2.f+2.5f*(strength-1.13f));
}
// Bits of whatever was blown up, in those it did not kill: in an arm they hold it, in a leg
// they crawl, and in the body they lie there until somebody comes.
static void shrapnel(Soul& s,V origin,float k){
 if(s.carried||s.dead||spared(s.look)||!limp(s)||obscured(origin,s.p+V{0,.91f,0}))return;
 const int n=1+int(2.6f*k+rnd(s.seed+simTick+40));
 for(int i=0;i<n;i++){
  const auto& d=Dolls::doll[s.doll-1];const U h=Phys::mix(s.seed+simTick+U(i)*97u);const V dir=norm(d.p[F::Trunk+h%(F::limbs-1)]-origin);
  const Met m=meets(s,origin,dir,14);if(m.limb<0)continue;
  F::Limp l;const auto q=posed(s,l);impactMark(s.look,q,m,dir,h);if(!s.look.torn)s.look.torn=1;Stain::spray(m.at,dir,2.4f,8,h);
  if(m.limb>=F::LegL){s.legOff|=B(1<<sideOf(m.limb));s.bleed=mx(s.bleed,2);}else if(m.limb>=F::UpperL){s.armOff|=B(1<<sideOf(m.limb));s.bleed=mx(s.bleed,1);}else{s.bleed=3;s.hurt=B(s.hurt||rnd(h+3)<.5f);}
 }
 if(s.bleed&&!s.hurt){s.lame=1;s.until=simTick+80+int(60*rnd(s.seed+simTick));}
}
void blast(V p,float r){
 if(!mapMode)return;Emergency::blast(p,r);
 for(int i=0;i<count;i++){
  Soul& s=souls[i];V d=s.p+V{0,.9f,0}-p;const float l=len(d);
  if(l>r*1.7f+.8f||spared(s.look)||s.carried||s.part==99)continue;
  const float k=clamp(1.25f-l/(r*1.7f+.8f),.15f,1);
  V out=norm(V{d.x,0,d.z}+V{.01f,0,0});const bool had=s.state==Down&&limp(s);
  if(!had)throwDown(s,out*(3+8*k)+V{0,2+4.5f*k,0},14*k);
  if(limp(s)){
   if(!had)for(auto& q:Dolls::doll[s.doll-1].v)q=s.f*s.pace;
   Dolls::burst(s.doll,p,(2.6f+6.4f*k)*mn(1.23f,.71f+r*.068f),r*1.7f+.8f);
   s.hurt=B(s.hurt||k>.5f);s.since=simTick;
  }
  // The standard rocket has a 3.5 m radius. Use the distance to the
  // impact for its closest hits, retaining the falloff for wider blasts.
  float strength=k*mn(1.5f,r*.15f);
  if(r>=3)strength=mx(strength,1.55f-.7f*l/r);
  blastInjury(s,p,strength);if(r>=3)shrapnel(s,p,k);
 }
 alarm(p,70+r*13,Blast);
}
// Whoever is first in the way of it, and the part of them it meets.
static bool intercept(V from,V to,V& point){
 if(!mapMode)return false;V d=to-from;const float l=len(d);if(l<.01f)return false;d=d/l;int who=-1;Met hit={-1,l,{}};
 for(int i=0;i<count;i++){Soul& s=souls[i];if(s.part==99||spared(s.look))continue;const V c=s.p+V{0,.9f,0}-from;const float t=dot(c,d);if(t<-1||t>l+1.5f||dot(c-d*t,c-d*t)>1.7f*1.7f)continue;const Met m=meets(s,from,d,hit.t);if(m.limb>=0){hit=m;who=i;}}
 if(who>=0){wounded(souls[who],hit,d);point=hit.at;}
 alarm(from,85,Shot);if(l>25&&who<0)alarm(to,30,Shot);
 return who>=0;
}
void shot(V from,V to){
 V point;intercept(from,to,point);
}
void swing(V eye,V dir){if(mapMode)for(int i=0;i<count;i++){Soul& s=souls[i];V d=s.p-eye;d.y=0;if(s.state!=Down&&flat2(d)<2.3f*2.3f&&dot(level(d),level(dir))>.72f&&ab(s.p.y+1.6f-eye.y)<1.4f){throwDown(s,level(dir)*4.4f+V{0,1.6f,0},6);alarm(s.p,22,Shot);}}}
// ---- Getting about ------------------------------------------------------------
// Turn towards `want`, round whatever is in the way.
// `to` is where they are bound, if anywhere: when the straight way fails they ask for another.
static bool steer(Soul& s,V want,float speed,const V* to){
 // In a crowd that is running all at once each looks a little less often, and
 // nobody runs further than they have looked.
 // Shut in, and another way is being thought of: they stop and look about them until it is.
 if(to&&s.waits){if(s.ask&&!s.trail&&U(simTick)-s.askedAt<60*6){s.pace=0;s.stuck=false;return true;}s.waits=false;}
 const bool due=U(simTick)>=s.nextLook;if(due&&!sharing&&looks<=0&&U(simTick)>s.nextLook+9){s.pace=0;return !s.stuck;}
 if(due&&(sharing||looks>0)){
  const bool routed=s.resident&&s.state==Going&&s.trail&&flat2(s.goal-s.p)>100;
  s.nextLook=U(simTick)+(routed?2:s.far?14:s.stuck?7:speed<2?9:5);
  static const float turns[]={0,.5f,-.5f,1.0f,-1.0f,1.55f,-1.55f,2.2f,-2.2f};const float base=yawOf(want);const bool was=s.stuck;s.stuck=true;
  // Hemmed in, look a couple of ways at a time.
  const U turn=(simTick+s.seed)/7u;const bool shut=was&&speed>2;for(int n=0;n<(shut?3:9);n++){const int k=shut&&n?int((turn*4u+n*5u)%9u):n;float y;const float a=turns[k]*(s.left?-1:1);V dir=aim(base+a);if((!s.resident||body(s.p+dir*.05f))&&way(s.p,dir,routed?.055f:.55f,y)&&((s.state!=Flee&&s.state!=Going)||routed||body(s.p+dir*.245f))&&(speed<2.4f||k>6||way({s.p.x+dir.x*.55f,y,s.p.z+dir.z*.55f},dir,.65f,y))){if(k>2)s.left=a<0;s.go=dir;s.stuck=false;if(to)Paths::strayed(s,*to,k?k>2?3:1:-1);break;}}
  if(s.stuck&&to)Paths::strayed(s,*to,4);
 }
 if(s.stuck){s.pace=0;if((simTick+s.seed)%50==0)s.left=!s.left;return false;}
 if(s.state!=Crawl)speed*=speed>2.4f?.62f+.38f*F::ramp(-.6f,.5f,dot(s.f,s.go)):.30f+.70f*F::ramp(-.3f,.75f,dot(s.f,s.go)); // nobody runs backwards
 if(s.legOff&&s.state!=Crawl)speed=mn(speed,.95f);speed=s.pace+clamp(speed-s.pace,-.16f,.075f); // nobody is at full tilt at once
 // A steering decision can span several steps. Do not carry a stale
 // direction through a chair or railing while waiting for the next query.
 if((s.state==Flee||s.state==Going)&&!body(s.p+s.go*(speed/60))&&body(s.p)){
  if(s.resident&&to)Paths::strayed(s,*to,4);s.nextLook=simTick;s.stuck=true;s.pace=0;s.refugeUntil=0;return false;
 }
 turnTo(s,s.go,speed>2?.16f:.085f);s.p+=s.go*(speed/60);s.pace=speed;if(s.state!=Crawl)s.stride+=s.legOff?speed/60/(.92f*s.look.tall)*6.2831853f:F::stride(speed/60,speed,s.look.tall);return true;
}
// Nowhere to go for now: they stand about for a while, and then try somewhere else.
static void linger(Soul& s,V look){s.state=Gaze;s.stuck=false;s.trail=0;s.flips=0;s.pose=s.dread>.12f?Stand:rnd(s.seed+simTick)<.5f?Phone:Look; // nobody takes their phone out in a wrecked room
 carry(s);s.threat=look;s.fear=0;s.post=-1;s.since=simTick;s.until=simTick+60*(9+U(22*rnd(s.seed+simTick+3)));}
static bool turnedAgain(Soul& s){s.flips=simTick-s.flipAt<60*14?s.flips+1:1;s.flipAt=simTick;return s.flips>2;}
// Up out of a chair: to the side of it, or whichever way there is room.
static void upFrom(Soul& s){
 if(s.post<0||!seatPose(s.pose))return;const V f=level(s.f),r={-f.z,0,f.x};static const float side[][2]={{0,.55f},{0,-.55f},{.55f,0},{.45f,.5f},{.45f,-.5f},{-.65f,0},{-.5f,.55f},{-.5f,-.55f},{0,.85f},{0,-.85f},{.85f,0}};
 for(auto& a:side){V p=s.p+f*a[0]+r*a[1];const float y=under(p,.8f);if(y<-900||ab(y-s.p.y)>.55f)continue;p.y=y;if(!body(p)||obscured(s.p+V{0,1.32f,0},p+V{0,1.32f,0}))continue;s.slip+=s.p-p;s.p=p;s.was=p;s.floor=y;break;}s.post=-1;s.pose=Stand;carry(s);
}
static void footing(Soul& s){
 if(U(simTick)>=s.nextFoot&&(sharing||looks>-30)){s.nextFoot=U(simTick)+(s.far?14:5);if(!sharing)--looks;s.floor=under(s.p,1.4f);}
 if(s.floor<-900||s.floor<s.p.y-.75f){s.state=Fall;s.v={s.f.x*s.pace,0,s.f.z*s.pace};s.since=simTick;s.goal=s.p;s.post=-1;return;}
 s.p.y+=(s.floor-s.p.y)*.28f;
}
static bool carsNear(V p,V to){
 const V mid=(p+to)*.5f;for(int j=0;j<Actors::streetCars;j++){auto& a=Actors::states[Actors::nRoad+j];if(a.hidden||!a.committed||a.speed<.4f||flat2(a.p-mid)>26*26)continue;V d=mid-a.p;V f=a.dir*float(a.sign);if(dot(d,f)>-3)return true;}
 return user.mode==2&&ab(user.v)>2&&flat2(user.eye-mid)<26*26;
}
// The next stretch of footway: on round the corner or over the road.
static bool onward(Soul& s){
 const V end=s.back?s.route.a:s.route.b;const V f=s.back?-s.route.f:s.route.f;int bestK=-1,bestJ=0;bool bestBack=false;float best=.18f;
 for(int k=0;k<StreetLife::towns;k++)for(int j=0;j<StreetLife::town[k].n;j++){auto& r=StreetLife::town[k].r[j];if(r.seed==s.route.seed)continue;for(int e=0;e<2;e++){V a=e?r.b:r.a,d=a-end;const float l=flat2(d);if(l>17*17||ab(d.y)>1.5f)continue;V g=e?-r.f:r.f;float w=(.35f+.65f*rnd(s.seed+r.seed+simTick))*(1.15f+dot(g,f))*(1-l/(20*20));if(s.kin)w=(1.15f+dot(g,f))*(1-l/(20*20));if(w>best){best=w;bestK=k;bestJ=j;bestBack=e;}}}
 if(bestK<0)return false;auto r=StreetLife::town[bestK].r[bestJ];const V a=bestBack?r.b:r.a;V d=a-s.p;const float l=len(d);
 // A shelter can interrupt a pavement without cutting off the next stretch.
 bool detour=false;
 for(float t=.4f;t<l;t+=.4f){V q=s.p+d*(t/l);q.y=under(q,.6f);if(q.y<-900||!body(q)){detour=true;break;}}
 if(detour){Paths::want(s,a);if(!s.ask)return false;}
 s.route=r;s.back=bestBack;s.goal=a;s.state=Going;s.since=simTick;s.post=-1;return true;
}
static void shaken(V low,V high,bool collapse,int owner);static bool horrified(Soul& s);static Soul* partner(Soul& s);
static void linger(Soul& s,V look);
// Those who work upstairs go back to what they were at: their own place, or any free one on the same floor.
static bool toPost(Soul& s){
 float best=16*16;int k=-1;if(sharing)return false;near(s.p,16,[&](int i){if(!Routine::active(places[i],Routine::hour())||places[i].person!=s.resident||places[i].pose==Queue)return;const V d=places[i].p-s.p;const float l=flat2(d);if(l>=best||ab(d.y)>1.2f)return;for(int j=0;j<count;j++)if((souls[j].post==i||souls[j].key==places[i].key)&&souls+j!=&s)return;best=l;k=i;});
 if(k<0)return false;s.pose=Stand;carry(s);s.post=k;s.key=places[k].key;s.goal=places[k].p;s.goal.y=s.p.y;s.state=Going;s.since=simTick;s.speed=1.2f;s.barredFrom=0;return true;
}
#include "crowd_choices.inc"
static void toStreet(Soul& s){
 if(resumeTrip(s))return;
 // The nearest footway to go back to, if there is one.
 float best=60*60;int bk=-1,bj=0;bool be=false;for(int k=0;k<StreetLife::towns;k++)for(int j=0;j<StreetLife::town[k].n;j++){auto& r=StreetLife::town[k].r[j];for(int e=0;e<2;e++){V a=e?r.b:r.a;const float l=flat2(a-s.p),t=flat2(a-s.threat);if(l<best&&t>18*18){best=l;bk=k;bj=j;be=e;}}}
 if(!s.open&&(bk<0||s.p.y-(be?StreetLife::town[bk].r[bj].b.y:StreetLife::town[bk].r[bj].a.y)>1.9f)){if(s.flips>1||!toPost(s))linger(s,s.p+s.f*4.f);return;}
 s.pose=Stand;carry(s);if(bk<0){s.state=Leave;s.since=simTick;return;}s.route=StreetLife::town[bk].r[bj];s.back=be;s.goal=be?s.route.b:s.route.a;s.state=Going;s.since=simTick;s.post=-1;s.until=simTick+60*30;
}
static void brave(Soul& s){
 // What each makes of it: most run, a few drop where they are, and those a good way off stop and stare.
 const float d=len(s.p-s.threat),r=rnd(s.seed+simTick/97);s.post=-1;s.pose=Stand;carry(s);s.look.kit&=~F::bit(F::Shopping);
 if(horrified(s))return;
 if(s.job==F::Police||s.job==F::Fire||s.job==F::Medic){if(d>16){s.state=Attend;s.incident=-1;s.goal=s.threat+level(s.p-s.threat)*(s.job==F::Police?15.f:9.f);s.since=simTick;s.until=simTick+60*70;return;}}
 if(s.fear<.32f&&d>30){s.state=Gaze;s.pose=r<.45f?Film:r<.65f?Point:Stand;carry(s);s.since=simTick;s.until=simTick+60*(6+U(9*r));return;}
 if(s.danger==Blast&&s.open&&d>5&&s.fear>.68f&&s.seed%5==1&&!s.bleed&&!s.hurt&&!spared(s.look)){
  const V out=level(s.p-s.threat);
  if(!overlap(s.p+out+V{0,.75f,0},{.36f,.64f,.36f})&&ab(under(s.p+out)-s.p.y)<.25f){
   throwDown(s,out*2.35f+V{0,.32f,0},2);s.until=simTick+95;return;
  }
 }
 if(!s.breach&&r<(s.open?.06f:.30f)){s.state=Cower;s.since=simTick;s.until=simTick+60*(7+U(9*r*3));return;}
 s.state=Flee;s.since=simTick;s.until=simTick+60*(7+U(8*s.fear+4*r));s.speed=3.1f+1.5f*rnd(s.seed+41)-(s.look.tall<.85f?.7f:0);++fled;
}
static void respond(){
 for(int k=0;k<4;k++){
  auto& q=incidents[k];if(q.score<=0)continue;if(simTick-q.last>60*200){q.score=0;continue;}
  if(simTick-q.first<60*16||simTick-q.last>60*110||away(q.p)>220||(simTick+k*17)%45)continue;const int want=mn(12,3+int(q.score*2));if(q.sent>=want||count>=most)continue;
  // They come from round the corner, out of sight.
  int bk=-1,bj=0;float best=1e9f;for(int i=0;i<StreetLife::towns;i++)for(int j=0;j<StreetLife::town[i].n;j++){auto& r=StreetLife::town[i].r[j];const float d=len(r.a-q.p);if(d<34||d>110||(seen(r.a)&&len(r.a-camera.eye)<90))continue;const float w=ab(d-55)+30*rnd(r.seed+simTick);if(w<best){best=w;bk=i;bj=j;}}
  if(bk<0)continue;V p=StreetLife::town[bk].r[bj].a;p.y=under(p,.6f);if(p.y<-900||!body(p))continue;static const B crew[]={F::Police,F::Fire,F::Medic,F::Police,F::Fire,F::Fire};const U job=crew[q.sent%6];
  Soul* s=born(p,level(q.p-p),Phys::mix(U(q.first)*13u+U(q.sent)+k*7u)|1u,job);if(!s)continue;const float a=2.4f*q.sent+rnd(q.first)*6,ring=job==F::Police?17.f+3*rnd(s->seed):job==F::Fire?8.f+3*rnd(s->seed):10.f;s->state=Attend;s->incident=k;s->goal=q.p+V{cosf(a)*ring,0,sinf(a)*ring};s->speed=3.5f+.6f*rnd(s->seed+9);s->until=simTick+60*150;++q.sent;
 }
}
static void attend(Soul& s){
 if(s.unit){Emergency::work(s);return;}
 // A paramedic goes to whoever is down; the others take their places.
 if(s.job==F::Medic){
  if(s.helped>=count||(s.helped>=0&&(souls[s.helped].state!=Down||souls[s.helped].dead>1)))s.helped=-1;
  if(s.helped<0&&(simTick+s.seed)%24==0){float best=45*45;for(int i=0;i<count;i++){auto& o=souls[i];if(o.state!=Down||o.dead>1||simTick-o.since<90)continue;bool other=false;for(int j=0;j<count;j++)other|=souls+j!=&s&&souls[j].state==Attend&&souls[j].helped==i;const float d=flat2(o.p-s.p);if(!other&&ab(o.p.y-s.p.y)<2.5f&&d<best){best=d;s.helped=i;}}s.since=simTick;}
  if(s.helped>=0){auto& o=souls[s.helped];V d=o.p-s.p;if(flat2(d)>1.0f){if(steer(s,Paths::along(s,o.p),s.speed,&o.p)||flat2(d)<3){s.since=simTick;s.pose=Stand;}if(flat2(d)<2.2f)goto tend;footing(s);return;}
   tend:s.pace=0;s.f=level(s.f+(level(d)-s.f)*.2f);s.pose=Kneel;if(simTick-s.since>60*9){if(o.dead)o.dead=2;else{o.state=Rise;o.hurt=0;o.lame=0;bandaged(o);o.since=simTick;++healed;}s.helped=-1;s.pose=Stand;}footing(s);return;}
 }
 V d=s.goal-s.p;d.y=0;const bool there=flat2(d)<1.4f*1.4f||(s.barredFrom&&!s.trail&&!s.ask);
 if(!there&&simTick-s.since<60*40){if(!steer(s,Paths::along(s,s.goal),s.speed,&s.goal)&&(simTick-s.since)>900&&!s.ask)s.goal=s.p;footing(s);return;}
 s.pace=0;V at=s.incident>=0?incidents[s.incident].p:s.threat,look=level(at-s.p);if(s.job==F::Police)look=-look;s.f=level(s.f+(look-s.f)*.12f);
 s.pose=s.job==F::Police?Hold:s.job==F::Fire?Spray:Clip;carry(s);footing(s);
 if(s.job==F::Fire&&(simTick+s.seed)%7==0&&away(s.p)<90){V h=s.p+s.f*.75f+V{0,1.15f,0};puff({h,.16f,0xd9e6ee,PuffVisualOnly|257u,s.f*11.f+V{0,3.1f,0}});}
 if(simTick>s.until||(s.incident>=0&&incidents[s.incident].score<=0)){s.state=Leave;s.since=simTick;s.threat=at;s.pose=Stand;s.speed=1.4f;}
}
// ---- What can hurt ------------------------------------------------------------
static U* bucket;static short* chain;static bool hashed;
static U cellOf(int x,int z){return (U(x)*73856093u^U(z)*19349663u)&1023u;}
static void clearPaths(){Paths::clearAll();}
static void hashSouls(){if(hashed)return;hashed=true;if(!bucket){bucket=make<U>(1024);chain=make<short>(most);}memset(bucket,0,4096);for(int i=0;i<count;i++){const U c=cellOf(fl(souls[i].p.x*.25f),fl(souls[i].p.z*.25f));chain[i]=short(bucket[c])-1;bucket[c]=U(i+1);}}
template<class Fn> static void around(V p,float r,Fn&& fn){
 hashSouls();const int x0=fl((p.x-r)*.25f),x1=fl((p.x+r)*.25f),z0=fl((p.z-r)*.25f),z1=fl((p.z+r)*.25f);
 if((x1-x0+1)*(z1-z0+1)>200){for(int i=0;i<count;i++)fn(souls[i]);return;}
 for(int z=z0;z<=z1;z++)for(int x=x0;x<=x1;x++)for(int i=int(bucket[cellOf(x,z)])-1;i>=0;i=chain[i])if(fl(souls[i].p.x*.25f)==x&&fl(souls[i].p.z*.25f)==z)fn(souls[i]);
}
static void traffic(V p,V f,float l,float w,float v,bool wild,float height=1.5f){
 if(ab(v)<2.6f)return;if(v<0){f=-f;v=-v;}const V r={-f.z,0,f.x};const float reach=l+mn(16,v*.85f);
 around(p+f*(reach*.5f),reach*.5f+2,[&](Soul& s){
  if(s.state==Fall||ab(s.p.y-p.y)>1.6f)return;V d=s.p-p;const float x=dot(d,f),z=dot(d,r);if(s.state==Down){if(limp(s)&&ab(x)<l+1.3f&&ab(z)<w+.9f)Dolls::wake(s.doll);return;}if(x<-l-.4f||x>reach||ab(z)>w+(wild?1.1f:.35f))return;
  if(x<l+.35f&&ab(z)<w+.22f){if(v>3.2f&&!spared(s.look)){throwDown(s,f*(v*.62f)+r*(z>0?1.6f:-1.6f)+V{0,mn(5,1.2f+v*.16f),0},v);
   // The bumper takes the legs; what the rest of them does is up to the bonnet.
   if(limp(s)){auto& q=Dolls::doll[s.doll-1];for(U i=0;i<F::limbs;i++){const float high=q.p[i].y-s.p.y,front=F::ramp(1.72f,2.2f,height);q.v[i]=s.f*s.pace+f*(v*(.55f*F::ramp(1.05f,.40f,high)*(1-front)+.98f*front))+r*(front*(z>0?1.f:-1.f)*mn(3.f,.2f*v))+V{0,mn(2.4f,v*.10f),0};}const float side=clamp(z/w,-1,1);
   const U leg=side>0?F::CalfL:F::CalfR;
   if(height<=1.72f)Dolls::hit(s.doll,q.p[leg]-f*.055f+r*(side*.08f),f*mn(4.f,v*.16f)+r*(side*v*.09f),.45f);
   q.tone*=.55f;}}if(wild)alarm(p,30,Vehicle);return;}
  // Jump clear, whichever side is nearer.
  if(s.state!=Flee||simTick-s.since>20){s.post=-1;s.state=Flee;s.pose=Stand;carry(s);s.since=simTick;s.until=simTick+60*(2+U(3*rnd(s.seed)));s.threat=p+f*(x*.8f)-r*(z>0?2.f:-2.f);s.fear=.6f;s.speed=4.6f;s.go=s.f=r*(z>0?1.f:-1.f);++fled;}
 });
}
static void hazards(){
 // Now and then somebody who is running for it goes headlong.
 if(simTick%30==0)for(int i=0;i<count;i++){Soul& s=souls[i];if(s.state==Flee&&s.pace>3.4f&&!s.far&&rnd(s.seed+simTick)<.0022f){const V go=s.f*s.pace;throwDown(s,go+V{0,.8f,0},0);if(limp(s)){auto& q=Dolls::doll[s.doll-1];q.v[F::CalfL]=q.v[F::CalfR]=go*.15f;q.tone=1.4f;s.until=simTick+50;}}}
 for(int j=0;j<Actors::streetCars;j++){const int i=Actors::nRoad+j;auto& a=Actors::states[i];if(!a.hidden&&!a.committed&&mapMode&&Rail::lost(i)&&away(a.p)<170){const V v=Road::parkedVelocity(a);if(len(v)>2)traffic(a.p,norm(V{v.x,0,v.z}),6.5f,3.f,len(v),true);continue;}if(a.hidden||!a.committed||a.speed<1||away(a.p)>170)continue;traffic(a.p,a.dir*float(a.sign),Actors::halfLength(Actors::seeds[i].kind),Actors::halfWidth(Actors::seeds[i].kind),a.speed,false,Actors::shellHeight(Actors::seeds[i].kind));}
 for(int i=0;i<1+int(split);i++){auto& u=i?guest:user;if(u.mode==2){V h=motorHalf();traffic(u.eye-V{0,1.12f,0},forward(u.yaw),mx(h.x,h.z),mn(h.x,h.z),u.v,true,h.y*2);if(ab(u.v)>17&&simTick%12==0)around(u.eye,11,[&](Soul& s){if(s.state==Stroll||s.state==AtPost){s.threat=u.eye;s.fear=mx(s.fear,.3f);if(s.alert<=simTick)s.alert=simTick+3;}});}}
 Phys::syncLive06();
 for(int k=0;k<Phys::live06.n;k++){auto& b=Phys::bodies[Phys::live06[k]];if(b.asleep||b.mass<6)continue;const float v=len(b.v);if(v<2.4f)continue;const float r=mx(b.ext.x,b.ext.z)+.3f;
  around(b.p,r+.3f,[&](Soul& s){
   if(spared(s.look)||s.carried||s.part==99)return;
   const V centre=s.state==Down&&limp(s)?Dolls::doll[s.doll-1].p[F::Trunk]:s.p+V{0,.9f,0};
   const V d=Phys::mag(centre-b.p);
   if(d.x>b.ext.x+.26f||d.z>b.ext.z+.26f||d.y>b.ext.y+.85f)return;
   // A falling slab must actually reach the person. A building's bounds include empty rooms.
   if(!s.dead&&!spared(s.look)&&b.v.y< -5.f&&b.mass>180){
    for(int a=b.first,left=64;a>=0&&left-->0;a=Phys::parts[a].next){
     const auto& part=Phys::parts[a];const V gap=Phys::mag(b.r.back(centre-Phys::world(b,part)))-part.h;
     if(gap.x>.18f||gap.y>.26f||gap.z>.18f||Phys::volume(part.h)<.09f)continue;
     s.dead=s.hurt=1;s.lame=0;break;
    }
   }
   if(s.state==Down&&limp(s)){Dolls::wake(s.doll);if(v*b.mass>400&&!spared(s.look))s.hurt=1;return;}
   if(s.state==Down&&simTick-s.since<20)return;
   throwDown(s,V{b.v.x*.5f,mx(0,b.v.y*.1f),b.v.z*.5f}+level(s.p-b.p)*1.4f,v*mn(1.6f,.5f+b.mass*.01f));
  });}
 for(int i=0;i<2;i++){auto& a=i?Flight::second:Flight::plane;if(!a.exists)continue;const float v=len(a.v);if(v<28)continue;const float high=a.p.y-user.eye.y;
  if((simTick+i*5)%10==0&&high<70)for(int k=0;k<count;k++){Soul& s=souls[k];V d=a.p-s.p;if(flat2(d)<75*75&&d.y<48&&d.y>-3&&(s.state==Stroll||s.state==AtPost)&&s.alert<=simTick){s.threat=a.p;s.fear=d.y<22?.75f:.34f;s.alert=simTick+2+U(14*rnd(s.seed+simTick));}}
  if(v>12)around(a.p,9,[&](Soul& s){if(s.state!=Down&&ab(s.p.y+.9f-a.p.y)<2.6f&&flat2(s.p-a.p)<5*5){throwDown(s,V{a.v.x*.3f,4,a.v.z*.3f},12);if(v>26&&!spared(s.look)){s.dead=s.hurt=1;s.bleed=4;s.lame=0;if(limp(s))Dolls::doll[s.doll-1].tone=0;if(v>34)dismember(s,s.p+V{0,.8f,0}-level(a.v),1+int(2*rnd(s.seed+9)),3);}}});}
}
// ---- A tick in the life -------------------------------------------------------
// One nearby witness can stop and signal. Leave treatment and physical handling to rescue.
static bool witness(Soul& s){
 if(s.state!=Gaze||s.watch||s.unit||s.saved||s.bleed||s.hurt||s.far||!s.open||s.alert>simTick||spared(s.look)||(!s.kin&&s.seed%3))return false;
 const bool helping=s.helpUntil>simTick;
 if(!helping&&((simTick+s.seed)%64||simTick-s.since<90||s.restUntil>simTick))return false;
 Soul* target=nullptr;float best=5.f*5.f;
 const bool cached=helping&&s.aidIndex>=0&&s.aidIndex<count&&souls[s.aidIndex].key==s.aidKey;
 for(int i=cached?s.aidIndex:0;i<(cached?s.aidIndex+1:count);i++){
  Soul& a=souls[i];if(s.kin&&a.key!=(s.key^0x40000000u))continue;if((helping&&a.key!=s.aidKey)||a.dead||a.carried||a.unit||a.saved||!a.open||spared(a.look)||a.state!=Down||simTick-a.since<90||ab(a.p.y-s.p.y)>.42f)continue;
  const float d=flat2(a.p-s.p);if(d>=best||flat2(a.p-s.threat)<144||Emergency::inside(a.p))continue;
  if(!helping){bool taken=false;for(int j=0;j<count;j++)if(souls[j].helpUntil>simTick&&souls[j].aidKey==a.key){taken=true;break;}if(taken||carsNear(s.p,a.p))continue;}
  best=d;target=&a;s.aidIndex=i;
 }
 if(target&&(!helping||(simTick+s.seed)%12==0))for(int j=0;j<count;j++)if(souls[j].state==Attend&&souls[j].helped==s.aidIndex)return false;
 if(!target||((!helping||(simTick+s.seed)%18==0)&&(obscured(s.p+V{0,1.2f,0},target->p+V{0,.34f,0})||unsafeAt(target->p,.65f))))return false;
 if(!helping){s.aidKey=target->key;s.helpUntil=simTick+390;s.until=s.helpUntil;s.pose=Stand;carry(s);}
 V d=target->p-s.p;
 if(best>1.42f){s.pose=Stand;steer(s,Paths::along(s,target->p),1.68f,&target->p);}
 else{s.pace=0;s.pose=Kneel;s.f=level(s.f+(level(d)-s.f)*.16f);
  // Encourage a responsive person to rise. Keep the normal settling and collision checks.
  if(!target->lame&&!target->hurt&&!target->bleed&&simTick-target->since>150&&target->until>simTick+32)
   target->until=simTick+32;}
 footing(s);return true;
}
// Somebody in a shop takes what they chose to the till, pays, and goes out with it in a bag.
static int shopped;
static bool till(const Place& a){bool any=false;near(a.p,2.3f,[&](int i){auto& b=places[i];any|=b.room&&b.pose==Serve&&(b.wear==F::Shop||b.wear==F::Trader)&&ab(b.p.y-a.p.y)<.6f;});return any;}
static bool shopper(Soul& s){
 const Place& a=places[s.post];const U t=simTick-s.since;
 if(a.pose==Wait){if(t<60*(13+U(16*rnd(s.seed+3)))||!till(a))return false;
  s.look.kit&=~F::bit(F::Basket);s.look.kit|=F::bit(F::Shopping);gone[goneN%128]=s.key;goneAt[goneN++%128]=simTick;s.key=(Phys::mix(s.key+simTick)&0x1fffffffu)|0x20000000u;s.threat=s.p-s.f*40;s.speed=1.1f+.3f*rnd(s.seed);toStreet(s);++shopped;return true;}
 if(a.pose!=Browse||simTick<s.until)return false;int k=-1;float best=15*15;near(s.p,15,[&](int i){auto& b=places[i];if(!b.room||b.pose!=Wait||b.unsafe||ab(b.p.y-s.p.y)>.7f)return;const float d=flat2(b.p-s.p);if(d>=best||!till(b))return;for(int j=0;j<count;j++)if(souls[j].post==i||souls[j].key==b.key)return;best=d;k=i;});
 if(k<0){s.until=simTick+60*(12+U(20*rnd(s.seed+simTick)));return false;}
 s.pose=Stand;s.post=k;s.key=places[k].key;s.goal=places[k].p;s.state=Going;s.since=simTick;s.speed=1.1f;s.trail=0;s.askedAt=0;s.barredFrom=0;Paths::want(s,s.goal);return true;
}
#include "room_life.inc"
#include "fear.inc"
#include "acts.inc"
static void live(Soul& s){
 if(!Emergency::following(s))s.was=s.p;if((simTick+s.seed)%32==0)s.far=away(s.p)>48;
 if(s.task&&s.state!=Down&&Emergency::aloft(s))return;
 if(s.saved&&!s.unit&&!sharing&&Emergency::survivor(s))return;
 // Whoever is on duty goes back to it. Everyone else keeps behind the tape.
 if(s.unit){if(s.state==Gaze||s.state==Going||s.state==Stroll||s.state==Cower){s.state=Attend;s.near=false;s.pose=Stand;carry(s);}}
 else if(!sharing&&s.open&&(simTick+s.seed)%45==0&&(s.state==Stroll||s.state==Gaze||s.state==Going||s.state==AtPost)&&!s.watch&&!s.saved&&Emergency::inside(s.p)){s.threat=Emergency::middle(s.p);s.fear=.2f;s.post=-1;s.pose=Stand;carry(s);s.state=Flee;s.since=simTick;s.until=simTick+60*7;s.speed=1.9f+.5f*rnd(s.seed);}
const bool calm=s.state==Stroll||s.state==AtPost||s.state==Going||s.state==Leave||s.state==Gaze||s.state==Board;
 // A seat or moved prop can occupy the original standing position. Ease
 // sideways onto adjacent clear ground, keeping the feet on the same level.
 if(!s.unit&&!s.carried&&!s.saved&&!s.bleed&&(simTick+s.seed)%24==0&&
    (s.state==Flee||s.state==Gaze||s.state==Going||s.state==Cower)&&!body(s.p)){
  for(int i=0;i<40;i++){
   const V d=aim(yawOf(s.f)+i*.78539816f)*(.18f+.19f*(i/8));V p=s.p+d;
   p.y=groundY(p+V{0,.24f,0},.49f);if(ab(p.y-s.p.y)>.16f||!body(p)||Paths::vehicle(p)>=0||
     obscured(s.p+V{0,1.49f,0},p+V{0,1.49f,0}))continue;
   s.slip+=s.p-p;s.was=s.p=p;s.floor=p.y;s.nextLook=simTick;break;
  }
 }
 if(flat2(s.slip)>.0001f||ab(s.slip.y)>.01f)s.slip=s.slip*.90f;else s.slip={};
 if(!sharing&&!s.far&&s.state==Stroll&&!s.unit&&s.alert<simTick&&!s.bleed&&(s.seed+simTick)%73==0){
  // Seeing a rush of people is cause to pause and look, not knowledge of the source.
  int runners=0;V centre={};
  around(s.p,7,[&](Soul& a){if(a.state==Flee&&a.pace>2&&dot(s.f,a.p-s.p)>0){centre+=a.p;++runners;}});
  if(runners>=3){centre=centre*(1.f/runners);if(seeEvent(s,centre+V{0,1,0})){
   rememberTrip(s);s.state=Gaze;s.pose=Stand;s.threat=centre;s.since=simTick;s.until=simTick+96;carry(s);
  }}
 }
 if(s.alert&&s.alert<=simTick&&simTick-s.alert<10&&(calm||s.state==Surrender)){s.alert=0;if(!s.breach)rememberTrip(s);upFrom(s);s.pose=Stand;carry(s);s.state=Startled;s.since=simTick;s.until=simTick+14+U(32*rnd(s.seed+simTick))+(s.danger==Shot&&s.seed%5==0?42:0)+(s.threat.y-s.p.y>5||s.above?34:0);}
 if(s.state<Fall&&(simTick+s.seed)%(s.far?240:80)==0&&s.post<0)s.open=outdoors(s.p);
 if(s.bleed){bleeding(s);
  // Nobody goes shopping with a hole in them: down on the ground, holding it, until somebody comes.
  if(!s.unit&&(s.state==Stroll||s.state==Going||s.state==Gaze||s.state==Leave)){s.state=Cower;s.since=simTick;s.until=simTick+60*40;s.pace=0;s.pose=Stand;carry(s);}}
 if(!sharing&&witness(s))return;
 if(s.helpUntil){s.helpUntil=0;if(s.state==Gaze){s.pose=Stand;s.until=simTick;}}
 switch(s.state){
 case AtPost:{
  if(s.pose==Queue)Boarding::queue(s);
  if((simTick+s.seed)%(s.far?40:16)==0&&s.post>=0){auto& a=places[s.post];const bool sits=seatPose(a.pose);const float y=sits?groundY(a.p+V{0,.12f,0},.8f):under(s.p,.9f);if(y<-900||(!sits&&y<s.p.y-.4f)){s.post=-1;s.threat=s.p-s.f;s.fear=1;s.state=Fall;s.v={};s.goal=s.p;s.since=simTick;return;}}
  if(s.post>=0&&!s.resident&&!s.open&&!s.far&&s.job==F::Civilian&&(s.pose==Browse||s.pose==Wait)&&(simTick+s.seed)%60==0&&shopper(s))return;
  // Tea breaks: those with nowhere to be get up and go, and the place is free again.
  if(!s.resident&&simTick>s.until&&s.open&&s.job==F::Civilian&&(s.pose==Sit||s.pose==Wait||s.pose==Browse||s.pose==Chat||s.pose==Phone||s.pose==Look)){if((simTick+s.seed)%120==0){s.f=level(s.f);V p=s.p+(seatPose(s.pose)?aim(yawOf(s.f)+1.57f)*.55f:V{});float y=under(p,.5f);if(y>-900&&body({p.x,y,p.z})){p.y=y;s.p=p;s.threat=s.p-s.f*40;const U key=s.key;toStreet(s);gone[goneN%128]=key;goneAt[goneN++%128]=simTick;s.key=Phys::mix(key+simTick)&0x7fffffffu;s.speed=1.1f+.4f*rnd(s.seed);}else s.until=simTick+60*60;}}
  return;}
 case Stroll:{
  const V f=s.back?-s.route.f:s.route.f,r={-f.z,0,f.x},end=s.back?s.route.a:s.route.b,from=s.back?s.route.b:s.route.a;const float left=dot(end-s.p,f);
  if(s.pose!=Stand){coast(s);footing(s);if(s.state!=Stroll)return;if(simTick>s.until){s.pose=Stand;carry(s);s.until=simTick+60*(14+U(60*rnd(s.seed+simTick)));}else return;}
  if(left<.25f){if(!onward(s)){s.back=!s.back;if(turnedAgain(s))linger(s,s.p+f*6.f);}return;}
  if(simTick>s.until&&!s.kin&&s.job!=F::Jogger&&s.dread<.15f){s.pose=rnd(s.seed+simTick)<.6f?Phone:Look;carry(s);s.until=simTick+60*(4+U(9*rnd(s.seed+simTick+1)));return;}
  if((simTick+s.seed)%(s.far?26:12)==0){float y;s.stuck=!way(s.p,f,.6f,y)||(Emergency::inside(s.p+f*1.5f)&&!Emergency::inside(s.p));}
  if(s.stuck){s.stuck=false;if(turnedAgain(s)){linger(s,s.p+f*6.f);return;}
   // Something lies across the pavement: round it, if that is not far.
   if(s.flips==1&&!Emergency::inside(s.p+f*1.5f)&&left>2.5f){s.goal=s.p+f*mn(left,9.f)+r*(-.3f-dot(s.p-from,r));s.state=Going;s.since=simTick;s.post=-1;s.barredFrom=0;s.askedAt=0;Paths::want(s,s.goal);return;}s.back=!s.back;return;}
  for(int i=0;i<1+int(split);i++){V d=eyeOf(i)-s.p;d.y=0;if((i?guest:user).mode==1&&flat2(d)<.34f&&dot(d,f)>0){s.pace=0;s.p-=level(d)*.012f;return;}}
  // Everybody keeps to their left, so two streams pass.
  const float across=dot(s.p-from,r);V go=level(f+r*clamp(((s.kin==1?.32f:-.30f)+s.dodge-across)*.62f,-.42f,.42f));
  if(!s.far&&(simTick+s.seed)%4==0)foresee(s,f);
  {const float facing=turnTo(s,go,.075f);s.pace+=clamp(strolling(s,f)*F::ramp(.1f,.85f,facing)-s.pace,-.055f,.032f);s.p+=s.f*(s.pace/60);}s.stride+=F::stride(s.pace/60,s.pace,s.look.tall);footing(s);return;}
 case Going:{
  V d=s.goal-s.p;d.y=0;if((s.post<0||ab(s.p.y-s.goal.y)<.72f)&&flat2(d)<(s.watch?.9f*.9f:s.resident&&s.post>=0&&seatPose(places[s.post].pose)?.82f*.82f:.6f*.6f)){if(s.watch){Emergency::settleAt(s);return;}if(s.post>=0){auto& a=places[s.post];V p;if(!Routine::active(a,Routine::hour())||ab(s.p.y-s.goal.y)>.7f||!fits(a,p)){linger(s,s.p+s.f);return;}const V before=s.p;
   if(s.resident&&obscured(before+V{0,1.35f,0},s.goal+V{0,1.35f,0})){linger(s,s.goal);return;}
   settle(s,a,s.post);if(s.resident||a.pose==Queue)s.slip+=before-s.p;return;}s.state=Stroll;s.stuck=false;return;}
  if((!s.resident||s.open)&&(simTick+s.seed)%15==0&&simTick-s.since<60*20){V next=s.p+level(d)*3.f;const float road=under(next,.5f);if(road<s.p.y-.09f&&carsNear(s.p,next)){s.until=simTick+15;s.pace=0;s.aimed=simTick+16;}}
  if(s.barredFrom&&!s.trail&&!s.ask){s.barredFrom=0;const bool again=turnedAgain(s);if(s.flips<2)s.flips=2;(void)again;const B n=s.flips;linger(s,s.goal);s.flips=n;return;}
  if(s.ask&&!s.trail){s.pace=mx(0,s.pace-.09f);s.f=level(s.f+(level(d)-s.f)*.04f);footing(s);return;}
  if(s.aimed>simTick){s.pace=0;s.f=level(s.f+(level(d)-s.f)*.1f);return;}
  const V next=Paths::along(s,s.goal);
  if(s.resident&&s.trail&&!replay&&U(simTick)>=s.nextLook&&!body(s.p+next*.85f)){
   User reach={};reach.mode=1;reach.eye=s.p+V{0,1.58f,0};reach.yaw=atan2f(next.x,-next.z);
   const int i=Doors::facing(reach);
   if(i>=0&&::Doors::all[i].now&&!Doors::blocked(::Doors::all[i],false)){
    Command c={};c.tick=simTick;c.id=-14;c.p=::Doors::all[i].mid;c.mode=i;
    if(execute(c,true)){
     const auto& door=::Doors::all[i];
     // Paired leaves share a threshold. Open the second only if its swing
     // is clear and it meets the first at the centre.
     ::Doors::near(door.mid,2,[&](int j){
      auto& b=::Doors::all[j];if(!b.now||b.owner!=door.owner||door.swing*b.swing>=0||ab(door.mid.y-b.mid.y)>.06f)return;
      V gap=b.mid-door.mid;
      if(ab(ab(gap.x)-door.half.x-b.half.x)>.22f||ab(ab(gap.z)-door.half.z-b.half.z)>.22f||len(gap)>1.4f||::Doors::broken(b)||Doors::blocked(b,false))return;
      c.mode=j;c.p=b.mid;execute(c,true);
     });
     s.pace=0;s.aimed=simTick+::Doors::duration(door);
     s.trail=0;s.askedAt=0;Paths::want(s,s.goal);return;
    }
   }
  }
  if(!steer(s,next,s.speed,&s.goal)&&simTick-s.since>60*20&&!s.ask){if(s.resident){linger(s,s.goal);return;}s.state=Leave;s.since=simTick;}if(simTick-s.since>60*45){if(s.resident&&s.pace>.3f)s.since=simTick;else if(s.resident)linger(s,s.goal);else s.state=Leave;}footing(s);return;}
 case Startled:{V d=level(s.threat-s.p);coast(s,.12f);turnTo(s,d,.13f);if(simTick>=s.until)brave(s);return;}
 case Flee:{
  V d=s.p-s.threat;d.y=0;const float far=len(d);V want=level(level(d)+s.go*.55f+level(V{rnd(s.seed+simTick/50)-.5f,0,rnd(s.seed+simTick/50+9)-.5f})*.35f);const bool knows=Paths::escape(s,want);
  float escapeSpeed=s.speed;
  if(s.legOff)escapeSpeed=mn(escapeSpeed,1.08f)*(.86f+.14f*sinf(s.stride));
  else if(s.armOff)escapeSpeed=mn(escapeSpeed,2.65f);
  else if(simTick-s.since>360)escapeSpeed*=.77f;
  seekSafety(s,want,escapeSpeed,knows);if(s.state!=Flee)return;
  if(!steer(s,want,escapeSpeed,&s.threat)&&!knows&&!s.ask&&simTick-s.since>170&&(simTick+s.seed)%30==0&&rnd(s.seed+simTick)<.5f){s.state=Cower;s.since=simTick;s.until=simTick+60*(8+U(10*rnd(s.seed+simTick)));return;}
  footing(s);if(s.state!=Flee)return;
  if(s.bleed&&(simTick>s.until||far>45+55*s.fear)){s.state=Cower;s.since=simTick;s.until=simTick+2400;s.pace=0;return;}
  if(simTick>s.until||far>45+55*s.fear){
   if(s.threatUntil>simTick&&(far<22||unsafeAt(s.p,0))){s.until=simTick+90;return;}
   const float r=rnd(s.seed+simTick);s.restUntil=simTick-s.since>360?simTick+178:0;s.state=Gaze;s.pose=s.restUntil||s.dread>.55f?Stand:r<.40f?Film:r<.55f?Point:r<.7f?Hold:Stand;if(s.pose==Hold)s.pose=Stand;carry(s);s.since=simTick;s.until=simTick+60*(7+U(16*r));}return;}
 case Cower:{footing(s);s.pace=0;if(s.state==Cower&&s.covered&&(simTick+s.seed)%24==0&&(!sheltered(s.threat,s.p)||unsafeAt(s.p,0))){s.covered=false;s.until=simTick-1;}if(s.state==Cower&&simTick>s.until){if(s.covered&&s.threatUntil>simTick&&sheltered(s.threat,s.p)&&!unsafeAt(s.p,0)){s.until=simTick+75;return;}
  if(len(s.p-s.threat)<26&&(!s.covered||s.threatUntil>simTick)){s.state=Flee;s.since=simTick;s.until=simTick+60*8;s.speed=3.4f;}else toStreet(s);}return;}
 case Gaze:{V d=level(s.threat-s.p);if(!toHold(s)){coast(s);turnTo(s,d,s.dread>.3f?.09f:.065f);}footing(s);if(s.state==Gaze&&simTick>s.until){if(s.watch&&Emergency::watchOn(s))return;s.fear=0;s.speed=1.1f+.4f*rnd(s.seed+3);toStreet(s);}return;}
 case Fall:{if(simTick-s.since>9&&s.goal.y-s.p.y>.12f&&away(s.p)<78){throwDown(s,s.v,0);if(limp(s)){auto& d=Dolls::doll[s.doll-1];d.tone=1.2f;d.steady=0;return;}}s.v.y-=9.81f/60;V q=s.p+s.v*(1.f/60);const float y=groundY({q.x,s.p.y+.35f,q.z},.4f+mx(.1f,-s.v.y/60*2));if(y>q.y-.02f&&y>-900){q.y=y;const float drop=s.goal.y-y;s.p=q;s.floor=y;if(drop>2.1f)throwDown(s,{s.v.x,0,s.v.z},drop*2.2f);else{s.state=Startled;s.since=simTick;s.until=simTick+10;s.pace=0;s.threat=s.p-s.f*2;s.fear=mx(s.fear,.8f);}return;}
  if(overlap(q+V{0,1.04f,0},{.2f,.6f,.2f}))q.x=s.p.x,q.z=s.p.z,s.v.x=s.v.z=0;s.p=q;if(q.y<-60)s.state=Leave;return;}
 case Down:{
  if(limp(s)){
   Dolls::keep(s.doll);auto& d=Dolls::doll[s.doll-1];if(s.dead)d.tone=0;s.pace=0;s.tilt=1;
   if(s.carried){s.loose-=1/34.f;if(s.loose<=0||s.part==99){Dolls::drop(s.doll);s.doll=0;}}
   else{
    const V q=Dolls::hipsOf(d);s.p={q.x,q.y-.13f*s.look.tall,q.z};
    // Peak contact includes the fall itself. Blasts, vehicles and blood
    // loss still incapacitate survivors independently of that peak.
    if(d.knock>20&&s.hurt&&!s.dead&&!spared(s.look))s.dead=1;if(d.knock>7.5f&&!s.lame&&!spared(s.look))s.hurt=1;
    if(!d.asleep||(simTick+s.seed)%16==0){const float y=groundY(q+V{0,.12f,0},1.f);if(y>-900)s.p.y=s.floor=y;if(d.asleep&&(y<-900||ab(y-(q.y-.13f*s.look.tall))>.45f)&&!d.wet)Dolls::wake(s.doll);}
    if(!s.hurt&&s.lame&&simTick>s.until&&(d.asleep||d.age>1.6f)&&!d.wet){const V up=F::turned(d.q[F::Trunk],{0,1,0});V to=s.p-s.threat;to.y=0;s.prone=true;s.f=s.go=level(V{up.x,0,up.z}+V{.001f,0,0});s.go=level(to);if(dot(s.f,s.go)<-.6f)s.f=s.go;s.state=Crawl;s.since=simTick;s.loose=1;s.stuck=false;s.nextLook=0;s.speed=.5f;for(U i=0;i<F::limbs;i++){d.was[i]=d.p[i];d.wasQ[i]=d.q[i];}return;}
    if(!s.hurt&&!s.lame&&simTick>s.until&&(d.asleep||(d.age>2&&d.quiet>4))&&!d.wet){
     const V up=F::turned(d.q[F::Trunk],{0,1,0}),face=F::turned(d.q[F::Trunk],{1,0,0});s.prone=face.y<0;V lay=V{up.x,0,up.z};if(flat2(lay)<.02f)lay=V{face.x,0,face.z}*(s.prone?1.f:-1.f);lay=level(lay);s.f=s.prone?lay:-lay;s.state=Rise;s.since=simTick;s.loose=1;s.v={};
     for(U i=0;i<F::limbs;i++){d.was[i]=d.p[i];d.wasQ[i]=d.q[i];}}
    return;}
   if(s.carried)return;}
  s.doll=0;if(s.carried){s.tilt=1;s.pace=0;if(s.part!=99&&simTick-s.since>60*18)s.carried=0;return;}s.tilt=mn(1,s.tilt+1/34.f);
  // The ragdoll budget can be full in a crowd. A grounded survivor still
  // gets the same escape behaviour when using the cheaper fall pose.
  if(s.lame&&!s.hurt&&!s.dead&&simTick>s.until&&ab(s.v.y)<.3f&&ab(s.p.y-s.floor)<.15f){
   s.state=Crawl;s.prone=true;s.go=s.f=level(s.p-s.threat);s.since=simTick;
   s.loose=0;s.stuck=false;s.nextLook=0;s.pace=0;return;
  }
  // Lying still, the ground is only felt for now and then.
  if(ab(s.tumble)<.01f&&s.tilt>=1&&flat2(s.v)<.01f&&ab(s.v.y)<.25f&&(simTick+s.seed)%16){s.pace=0;if(!s.hurt&&simTick>s.until){s.state=Rise;s.since=simTick;}return;}
  s.v.y-=9.81f/60;V q=s.p+s.v*(1.f/60);if(overlap(q+V{0,.62f,0},{.18f,.3f,.18f})){s.v.x*=-.2f;s.v.z*=-.2f;q.x=s.p.x;q.z=s.p.z;}const float y=groundY({q.x,s.p.y+.4f,q.z},.45f+mx(.05f,-s.v.y/60*2));if(y>-900&&q.y<=y){q.y=y;s.v.y=0;s.v.x*=.90f;s.v.z*=.90f;s.airTime=0;s.tumble-=6.283185f*fl(s.tumble/6.283185f+.5f);s.tumble*=.68f;}
  else{s.airTime+=1.f/60;s.tumble+=s.spin/60;s.spin*=.994f;}
  s.p=q;s.pace=0;s.floor=q.y;if(!s.hurt&&simTick>s.until&&ab(s.v.y)<.3f){s.state=Rise;s.since=simTick;}return;}
 case Rise:{if(limp(s)){Dolls::keep(s.doll);Dolls::doll[s.doll-1].asleep=true;s.loose-=1/30.f;if(s.loose<=0){Dolls::drop(s.doll);s.doll=0;}}else s.doll=0;if(s.loose<.7f||!s.doll)s.tilt=mx(0,s.tilt-1/118.f);s.pace=0;footing(s);if(s.tilt<=0&&s.state==Rise){s.speed=2.1f;if(len(s.threat-s.p)<40&&s.fear>.2f){s.state=Flee;s.since=simTick;s.until=simTick+60*9;}else toStreet(s);}return;}
 case Surrender:{V d=level(eyeOf(0)-s.p);s.f=level(s.f+(d-s.f)*.15f);s.pace=0;if(simTick>s.until){s.threat=eyeOf(0);s.fear=.7f;s.state=Flee;s.since=simTick;s.until=simTick+60*9;s.speed=4;}return;}
 case Crawl:crawling(s);return;
 case Attend:attend(s);return;
 case Board:if(s.part==79)Boarding::board(s);else if(s.part>=80&&s.part<=82)Events::board(s);else Fares::board(s);return;
 case Leave:{V d=s.p-s.threat;d.y=0;V out=level(d+s.go*.5f);Paths::escape(s,out);if(!steer(s,out,mx(1.2f,mn(s.speed,1.6f)),&s.threat)&&!s.ask&&simTick-s.since>400){s.state=Cower;s.until=simTick+60;s.since=simTick;}else footing(s);return;}
 default:return;}
}
// Nobody walks through anybody. Two who meet each give way to their left; whoever stands is walked round.
static void elbows(){
 hashed=false;for(int i=int(U(simTick)%2u);i<count;i+=2){
  Soul& s=souls[i];if(s.far||s.state>=Fall||s.state==AtPost||s.pace<.1f||s.carried||Emergency::following(s)||Emergency::holding(s))continue;const V r={-s.f.z,0,s.f.x};V push={};
  around(s.p,.9f,[&](Soul& o){if(&o==&s||ab(o.p.y-s.p.y)>1.2f||o.carried||(s.kin&&o.kin&&(s.key^o.key)==0x40000000u))return;V d=s.p-o.p;d.y=0;const float l=len(d),near_=o.state==Down?.62f:.52f;if(l>near_)return;const float side=dot(d,r);push+=(l>.02f?d/l:r)*((near_-l)*.5f)+r*((side<-.02f?-1.f:side>.02f?1.f:-1.f)*(near_-l)*.7f);});
  if(flat2(push)<.0001f)continue;const float l=len(push);push=push*(mn(l,.030f)/l);float y;if(way(s.p,push/mn(l,.030f),.24f,y)){s.p+=push;}
 }
}
static double spent,share[4];static float worst;
static void stepAll();
// Drops on their way down, and what they land on.
static void stains(){if(mapMode)for(int i=int(simTick%16u);i<Stain::used;i+=16)if(Stain::mark[i].used&&away(Stain::mark[i].p)>330)Stain::mark[i].used=false; // nobody comes back to old blood
 Stain::step([](V p,float drop){return groundY(p,drop);},[](V p){return overlap(p,{.02f,.02f,.02f});});}
void step(){if(!mapMode)return;const double t=now();Aboard::step();Dolls::step();stepAll();stains();const float ms=float(1000*(now()-t));spent+=ms;worst=mx(worst,ms);}
// Down off one kerb and not yet up the other: traffic gives way to them.
static void crossers(){
 using namespace WorldTraffic;walkersN=plainN=0;for(int pass=0;pass<2;pass++){for(int i=0;i<count&&walkersN<walkersMost;i++){auto& s=souls[i];const bool duty=s.unit||(s.state==Board&&(s.part==80||s.part==81));if(duty!=(pass>0)||away(s.p)>150)continue;
  if(!duty&&((s.state!=Going&&s.state!=Flee)||s.goal.y-s.p.y<.07f||s.goal.y-s.p.y>1.5f))continue;walkers[walkersN++]=s.p;}if(!pass)plainN=walkersN;}
}
static void stepAll(){
 if(simTick%4==0)crossers();
 hashed=false;Emergency::step();Fares::step();Boarding::step();Events::step();double t=now(),u;auto lap=[&](int k){u=now();share[k]+=1000*(u-t);t=u;};Routine::changedRooms();if(simTick%8==0||simTick+1<fresh)manage();if(simTick%24==0)Routine::daily();lap(0);if(!count)return;respond();hazards();lap(1);
 // A gun in the face.
 if(user.mode==1&&simTick%6==0&&Arsenal::ready(0)&&Arsenal::index(Toy::selected)<4){V d=forward(user.yaw,user.pitch);around(user.eye,9,[&](Soul& s){V q=s.p+V{0,1.2f,0}-user.eye;const float l=len(q);if((s.state==Stroll||s.state==AtPost||s.state==Gaze)&&dot(q,d)>.985f*l&&!seatPose(s.pose)&&seeEvent(s,user.eye)){
   if(simTick-s.aimTick>6)s.focus=0;s.aimTick=simTick;
   if(++s.focus>4){s.focus=0;rememberTrip(s);s.post=-1;s.state=Surrender;s.pose=Stand;carry(s);s.since=simTick;s.until=simTick+60*(2+U(3*rnd(s.seed)));}}});}
 looks=44;Paths::vehicles();RouteRisks::collect();RouteRisks::shared=true;
 // On the way somewhere, and not about to take the place.
 auto nearly=[](const Soul& s){V d=s.goal-s.p;d.y=0;return flat2(d)<1.2f;};
 // Those who run, walk home or crouch touch nobody but themselves, so every core takes a
 // few. Anyone beside an aircraft in use, and all the rest, go one after another.
 static B apart[most];static int alone[most];static int aloneN;aloneN=0;Flight::placeWrecks();
 for(int i=0;i<count;i++){const auto& s=souls[i];apart[i]=(s.state==Flee||s.state==Cower||(s.state==Going&&(!s.alert||s.alert>simTick||simTick-s.alert>=10)&&!s.unit&&(simTick+s.seed)%45!=0&&!nearly(s)))&&!Flight::planeBeside(s.p,(simTick+s.seed)%80?4:18);if(apart[i])alone[aloneN++]=i;}
 sharing=true;parallel(aloneN,4,[](int from,int to){for(int k=from;k<to;k++)live(souls[alone[k]]);});sharing=false;Flight::leaveWrecks();
 for(int i=0,at=int(U(simTick)*37u%U(count));i<count;i++){if(!apart[at])live(souls[at]);if(++at>=count)at=0;}RouteRisks::shared=false;Emergency::spray();Paths::run();elbows();feelings();lap(2);
}
// ---- How it looks -------------------------------------------------------------
// `held` is whatever turns up in the hand for a moment.
static F::Stance act(const Soul& s,float t,F::Kit& held){
 using namespace F;const float a=t+float(s.seed%53),w=sinf(a*2.1f),q=sinf(a*5.3f);Stance k;const U seed=s.seed;const int pick=seed%6;
 switch(s.pose){
 case Sit:{k=sit(t,seed,s.seat);
  if(pick==0||pick==3){sip(k,t,seed,{.285f,1.110f,.110f});if(pick==3)converse(k,t,seed,s.key&1,false);}
  else if(pick==1){if(s.look.kit&bit(F::Paper))read(k,t,seed);else converse(k,t,seed,true,true);}
  else if(pick==2)bite(k,t,seed,{.285f,1.110f,.090f});
  else if(pick==4)converse(k,t,seed,false,true);
  else{reach(k,1,{.265f,1.215f,.050f},.35f,-1.05f,.9f);reach(k,0,{.275f,1.150f,-.010f},.45f,-.6f,.6f);glance(k,.05f*sinf(a),.36f);k.above=-.5f;feel(k,Happy,t,seed,beat(a*.05f,.3f,.04f,.14f,.06f));}
  return k;}
 case Type:{k=sit(t,seed,s.seat);k.lean=.05f;for(int i=0;i<2;i++)reach(k,i,{.30f,1.115f+.010f*mx(0,sinf(a*(11+i*2))),.095f+.018f*sinf(a*1.3f+i)},.35f,1.35f,.35f+.22f*mx(0,sinf(a*(17+i*3))));k.nod=.12f+.04f*sinf(a*.7f);k.yaw*=.2f;k.gaze=.45f*sinf(a*1.1f);
  const float u=a*.045f,think=beat(u,.30f,.04f,.12f,.04f),stretch_=beat(u,.68f,.05f,.08f,.06f);
  if(think>0){Stance g=k;reach(g,1,{.175f,1.500f,.045f},.35f,.3f,.8f);reach(g,0,{.24f,1.13f,.02f},.6f,1.1f,.5f);g.cock=.12f;g.nod=.02f;g.above=.5f;k=mix(k,g,think);feel(k,Curious,t,seed,think*.6f);}
  if(stretch_>0){Stance g=k;for(int i=0;i<2;i++)reach(g,i,{-.05f,1.80f,.26f},1.1f,.4f,.9f);g.lean=-.28f;g.nod=-.18f;k=mix(k,g,stretch_);k.mouth=.75f*stretch_;k.lids=stretch_;}
  return k;}
 case Drive:k=sit(t,seed,s.seat);k.lean=-.16f;for(int i=0;i<2;i++)reach(k,i,{.40f,1.21f+.022f*w*(i?1.f:-1.f),.155f},.35f,.25f,1.1f);k.yaw=.5f*sinf(a*.5f);k.gaze=k.yaw;if(pick==0){k.nod+=.08f*sinf(a*7);feel(k,Talking,t,seed,.8f);}return k;
 case Swing:{k=sit(t,seed,s.seat);const float u=sinf(a*2.2f);for(int i=0;i<2;i++){reach(k,i,{.12f,1.52f,.25f},.7f,-.3f,1.4f);k.knee[i]=1.1f-.7f*u;}k.lean=-.15f*u;feel(k,Laughing,t,seed,.8f);k.lids=.1f;return k;}
 case Lounge:{k=sit(t,seed,s.seat);k.lean=-.85f;k.nod=-.1f;for(int i=0;i<2;i++){k.thigh[i]=1.42f-.10f*i;k.knee[i]=.62f+.35f*i;k.foot[i]=-.35f+(i?.12f*sinf(a*2.4f):0);k.splay[i]=.08f;}reach(k,0,{.17f,1.13f,.03f},.6f,1.2f);reach(k,1,seed&1?V{-.06f,1.66f,.15f}:V{.10f,1.02f,.20f},1.1f,.8f);if(pick<2)feel(k,Asleep,t,seed);else feel(k,Happy,t,seed,.6f);k.shrug[0]=k.shrug[1]=.03f*sinf(a*1.2f);return k;}
 case Kneel:{leg(k,0,.30f,ankleHigh,.47f,0);k.thigh[1]=.10f;k.knee[1]=1.62f;k.foot[1]=-.30f;k.toe[1]=.9f;k.sink=hipHigh-.47f;const float u=a*.12f,press=beat(u,.0f,.05f,.50f,.05f),listen=beat(u,.66f,.05f,.16f,.06f);k.lean=.50f+.06f*w;k.nod=.25f;
  for(int i=0;i<2;i++)reach(k,i,{.37f,1.05f+.055f*sinf(a*(4.5f+6*press)),.045f},.3f,1.2f,.4f);k.lean+=.05f*press*sinf(a*10.5f);if(listen>0){Stance g=k;reach(g,1,{.42f,1.18f,.02f},.4f,1.0f,.3f);reach(g,0,{.075f,1.60f,.150f},.8f,.3f,.8f);g.cock=-.25f;g.lean=.62f;k=mix(k,g,listen);}feel(k,Straining,t,seed,.7f);feel(k,Talking,t,seed,.6f*listen);return k;}
 case Toil:{const float c=a*.30f,u=.5f-.5f*cosf((c-fl(c))*6.2831853f),hip=.80f-.12f*u,heave=beat(c,.45f,.10f,.05f,.2f);leg(k,0,.30f,ankleHigh,hip,0);leg(k,1,-.22f,ankleHigh+.03f,hip,-.35f,.35f);k.sink=hipHigh-hip;k.lean=.22f+.52f*u-.16f*heave;k.twist=.30f*sinf((c-fl(c))*6.2831853f);reach(k,1,{.30f+.12f*u,1.12f-.16f*u,-.02f},.5f,.4f,1.2f);reach(k,0,{.42f+.08f*u,1.00f-.14f*u,.10f},.4f,.4f,1.2f);k.nod=-.05f;
  const float wipe=beat(a*.047f,.55f,.04f,.10f,.05f);if(wipe>0){Stance g=stand(t,seed);reach(g,1,{.125f,1.755f,.02f+.07f*sinf(a*5)},.8f,1.0f,.5f);reach(g,0,{.02f,1.045f,.21f},1.1f,1.2f,.6f);k=mix(k,g,wipe);feel(k,Sad,t,seed,wipe*.4f);k.mouth+=.3f*wipe;}else feel(k,Straining,t,seed,.4f+.6f*heave);return k;}
 case Train:{const float u=.5f-.5f*cosf(a*2.6f);const float hip=.893f-.42f*u;for(int i=0;i<2;i++){leg(k,i,-.02f+.05f*u,ankleHigh,hip,0);k.splay[i]=.06f+.10f*u;k.out[i]=.30f;reach(k,i,V{.03f,.98f,.23f}*(1-u)+V{.44f,1.36f,.12f}*u,.3f,1.2f,.2f);}k.sink=hipHigh-hip;k.lean=.42f*u;k.nod=-.15f*u;feel(k,Straining,t,seed,.4f+.6f*u);k.mouth=.35f*(1-u);return k;}
 case Dance:F::dance(k,t,seed);return k;
 case Act:return perform(s,t,held);
 default:break;}
 k=stand(t,seed);const bool busy_=bool(s.look.kit&(bit(F::Shopping)|bit(MedBag)|bit(Hose)|bit(F::Cup)|bit(Broom)|bit(F::Basket)));
 switch(s.pose){
 case Serve:{const float c=a*.11f,scan=beat(c,.05f,.04f,.34f,.04f),give=beat(c,.55f,.07f,.10f,.08f),x=.13f*sinf(a*3.2f);k.nod=.16f;k.yaw*=.4f;k.lean=.05f;
  reach(k,0,{.27f,1.090f,.10f-.5f*x*scan},.35f,1.1f);reach(k,1,{.29f+.03f*scan,1.095f+.03f*scan*ab(sinf(a*3.2f)),.10f+x*scan},.35f,1.0f);
  if(give>0){Stance g=k;reach(g,1,{.46f,1.20f,.05f},.35f,-.6f,.4f);g.lean=.16f;glance(g,0,-.02f);k=mix(k,g,give);if(seed&1)held|=bit(Snack);}feel(k,Happy,t,seed,.35f+.6f*give);feel(k,Talking,t,seed,beat(c,.74f,.04f,.14f,.04f));break;}
 case Cook:{const float c=a*.09f,taste=beat(c,.62f,.05f,.06f,.06f);reach(k,0,{.31f+.03f*q,1.10f,.10f},.4f,.5f,1.0f);reach(k,1,{.32f-.07f*sinf(a*4.1f),1.14f+.02f*q,.02f+.07f*cosf(a*4.1f)},.5f,.7f,1.1f);k.nod=.32f;k.lean=.10f;k.yaw*=.3f;if(taste>0){Stance g=k;reach(g,1,{.215f,1.545f,.050f},.55f,.2f,.8f);g.nod=-.04f;k=mix(k,g,taste);}feel(k,Chewing,t,seed,beat(c,.74f,.02f,.08f,.03f));feel(k,Happy,t,seed,beat(c,.84f,.03f,.08f,.04f));break;}
 case Browse:if(shop(k,t,seed,bool(s.look.kit&bit(F::Basket))))held|=bit(Snack);break;
 case Chat:idle(k,seed,t,busy_);if(s.look.kit&bit(F::Cup))sip(k,t,seed,{.25f,1.18f,.10f});converse(k,t,seed,s.key&1,!busy_);break;
 case Phone:if(seed%3==0){reach(k,1,{.060f,1.585f,.180f},.8f,-.1f,.9f);k.cock=.10f;k.nod=.04f;const float wave_=ramp(.1f,.6f,sinf(a*.6f));Stance g=k;reach(g,0,{.27f+.04f*q,1.20f+.06f*sinf(a*3.3f),.12f},.5f,-.5f+.5f*w,.2f);k=mix(k,g,wave_);k.twist+=.12f*sinf(a*.5f);feel(k,pick&1?Talking:Laughing,t,seed,ramp(-.3f,.2f,sinf(a*.47f)));}
  else{reach(k,1,{.265f,1.255f,.035f},.30f,-1.15f,.9f);if(seed&8)reach(k,0,{.255f,1.245f,.050f},.35f,-.8f,.7f);glance(k,.04f*w,.38f);k.above=-.5f;k.curl[1]=.9f+.10f*mx(0,sinf(a*9));k.lean=.03f;feel(k,Happy,t,seed,beat(a*.06f,.4f,.03f,.12f,.05f));feel(k,Shocked,t,seed,.6f*beat(a*.031f,.8f,.02f,.05f,.04f));}break;
 case Look:if(s.post>=0&&s.job!=F::Civilian){k.lean=.18f;k.nod=.05f;for(int i=0;i<2;i++)reach(k,i,{.33f,1.12f,.03f},.7f,.7f);}else{idle(k,seed,t,busy_);k.nod=-.10f;const float u=beat(a*.055f,.4f,.05f,.18f,.06f);if(u>0&&!busy_){Stance g=k;reach(g,1,{.140f,1.735f,.085f},.95f,1.3f,.05f);g.nod=-.14f;k=mix(k,g,u);}feel(k,Curious,t,seed,.4f+.4f*u);}break;
 case Clip:reach(k,0,{.24f,1.13f,.070f},.35f,-1.2f,.9f);reach(k,1,{.30f+.012f*q,1.21f,-.055f+.02f*w},.5f,.9f,.9f);k.nod=w>-.3f?.30f:-.02f;k.yaw*=w>-.3f?.1f:1;feel(k,Curious,t,seed,ramp(0,-.6f,w)*.6f);break;
 case Guard:for(int i=0;i<2;i++){reach(k,i,{-.130f,1.000f,.075f},.45f,-.6f,.6f);k.splay[i]=.06f;}k.yaw=.45f*sinf(a*.3f);k.gaze=k.yaw*1.5f;k.nod=0;k.lean=-.03f;feel(k,Cross,t,seed,.22f);k.mouth=0;break;
 case Sweep:{const float r=beat(a*.05f,.70f,.04f,.14f,.05f);k.lean=.18f*(1-r);k.twist=.32f*w*(1-r);k.nod=.22f*(1-r);k.shift+=.02f*w*(1-r);reach(k,1,{.24f+.07f*w*(1-r),1.02f+.10f*r,.06f},.5f,-.2f,1.1f);reach(k,0,{.20f+.07f*w*(1-r),1.27f+.05f*r,-.06f},.5f,-.2f,1.1f);feel(k,Talking,t,seed,.7f*r);break;}
 case Film:reach(k,1,{.36f,1.585f,.005f},.55f,-.1f,.8f);reach(k,0,{.355f,1.575f,.045f},.55f,-.1f,.7f);k.yaw=.10f*sinf(a*.7f);k.nod=-.02f;feel(k,Shocked,t,seed,.75f);if(seed&2)feel(k,Talking,t,seed,.8f);break;
 case Report:{idle(k,seed,t,busy_);reach(k,1,{.185f,1.455f,.045f},.45f,.4f,1.f);const float say=ramp(-.3f,.3f,sinf(a*.9f));Stance g=k;reach(g,0,{.30f,1.16f+.07f*q,-.16f},.5f,-.4f+.3f*w,.2f);k=mix(k,g,say);k.nod=.02f*q;k.yaw*=.25f;feel(k,Talking,t,seed,.95f);break;}
 case Shoot:reach(k,1,{.20f,1.545f,.170f},.75f,.4f,.9f);reach(k,0,{.300f,1.530f,.165f},.65f,-.3f,.9f);k.yaw=.05f*sinf(a*.4f);k.lean=.02f;k.nod=0;for(int i=0;i<2;i++)k.splay[i]=.08f;break;
 case Point:{const float jab=mx(0,sinf(a*6.f))*ramp(0,.5f,sinf(a*.9f));reach(k,1,{.42f+.05f*jab,1.50f+.02f*w,.17f},.3f,.5f,.1f);reach(k,0,seed&4?V{.165f,1.565f,.045f}:V{.10f,1.03f,.21f},.8f,.5f,.35f);k.yaw=.45f*mx(0,sinf(a*.8f))*(seed&8?1:-1);k.lean=.05f;feel(k,Shocked,t,seed);feel(k,Talking,t,seed,.7f*ramp(-.2f,.4f,sinf(a*.8f)));break;}
 case Hold:for(int i=0;i<2;i++){reach(k,i,{.30f+.09f*w*(i?1.f:-1.f),1.32f+.05f*q,.34f},.7f,1.0f,.05f);k.splay[i]=.07f;}k.yaw=.6f*sinf(a*.6f);k.gaze=k.yaw;feel(k,Cross,t,seed,.8f);break;
 case Spray:leg(k,0,.32f,ankleHigh,.80f,0);leg(k,1,-.26f,ankleHigh+.02f,.80f,-.20f,.20f);k.sink=hipHigh-.80f;k.lean=.16f+.010f*sinf(a*31);k.twist=.10f*sinf(a*.8f);reach(k,1,{.24f,1.04f+.006f*sinf(a*29),.10f},.5f,.1f,1.1f);reach(k,0,{.44f,1.13f+.008f*sinf(a*33),-.02f},.35f,.1f,1.1f);k.yaw=.08f*w;feel(k,Straining,t,seed,.8f);break;
 case Fish:{const float bite_=beat(a*.04f,.6f,.02f,.10f,.05f),tug=bite_*sinf(a*14);reach(k,1,{.30f-.10f*bite_,1.13f+.12f*bite_+.02f*tug,.04f},.45f,.1f,1.1f);reach(k,0,{.22f-.05f*bite_,1.05f+.08f*bite_,.04f},.45f,.1f,1.1f);k.lean=.04f-.20f*bite_;k.nod=.14f;feel(k,bite_>.3f?Straining:Calm,t,seed);feel(k,Happy,t,seed,beat(a*.04f,.76f,.02f,.10f,.05f));break;}
 case Queue:case Wait:idle(k,seed,t,busy_);if(s.look.kit&bit(F::Cup))sip(k,t,seed,{.25f,1.17f,.10f});else if(!busy_)kill(k,t,seed);break;
 default:if(s.post<0)idle(k,seed,t,busy_);break;}
 return k;
}
// Up off the ground, from whichever side they were lying on: `u` from flat out to standing.
static F::Stance rising(const Soul& s,float u,float t,V& p,V& f,V& up){
 using namespace F;Stance key[4];float tip[4]={1.52f,.38f,0,0},high[4]={.125f,.150f,.47f,.9615f};key[3]=stand(t,s.seed);
 if(!s.prone){ // sit up, get the feet under, push off a knee
  for(int i=0;i<2;i++){auto& a=key[0];a.thigh[i]=.10f+.25f*i;a.knee[i]=.15f+.45f*i;a.foot[i]=-.4f;a.wide[i]=.45f;a.bend[i]=.5f;a.palm[i]=-.5f;
   auto& b=key[1];b.thigh[i]=1.75f-.10f*i;b.knee[i]=1.45f-.20f*i;b.foot[i]=.05f;b.splay[i]=.12f;reach(b,i,{-.26f,1.03f,.25f},.5f,1.2f,.1f);
   auto& c=key[2];leg(c,i,.10f+.10f*i,ankleHigh+(i?0:.035f),.42f,i?0:-.45f,i?0:.45f);c.splay[i]=.14f;reach(c,i,i?V{.28f,1.05f,.13f}:V{.22f,.93f,.26f},.5f,1.2f,.2f);}
  key[0].nod=.1f;key[1].lean=.30f;key[1].nod=.25f;key[2].lean=.62f;key[2].sink=hipHigh-.42f;
 }else{ // on to hands and knees, one foot forward, up
  tip[0]=-1.52f;tip[1]=-1.22f;high[1]=.520f;high[2]=.55f;
  for(int i=0;i<2;i++){auto& a=key[0];a.thigh[i]=-.05f;a.knee[i]=.10f+.2f*i;a.foot[i]=-1.1f;reach(a,i,{.12f,1.36f,.33f},1.2f,1.3f,.1f);
   auto& b=key[1];b.thigh[i]=1.18f+.16f*i;b.knee[i]=1.50f;b.foot[i]=-.9f;b.arm[i]=1.30f;b.bend[i]=.12f;b.wide[i]=.08f;b.wrist[i]=.0f;b.palm[i]=.9f;}
  key[0].yaw=.5f;key[1].nod=-.45f;auto& c=key[2];leg(c,0,.27f,ankleHigh,.50f,0);c.thigh[1]=.02f;c.knee[1]=1.50f;c.foot[1]=-.5f;c.toe[1]=.9f;c.sink=hipHigh-.50f;c.lean=.38f;reach(c,0,{.32f,1.10f,.13f},.5f,1.2f,.3f);reach(c,1,{.26f,1.02f,.15f},.5f,1.2f,.3f);
 }
 static constexpr float when[]={0,.34f,.66f,1};int i=0;while(i<2&&u>when[i+1])++i;const float w=ramp(when[i],when[i+1],u),a=tip[i]+(tip[i+1]-tip[i])*w,hold=sinf(3.14159f*clamp(u,0,1));Stance k=mix(key[i],key[i+1],w);
 const float c=cosf(a),n=sinf(a),tall=s.look.tall,y=high[i]+(high[i+1]-high[i])*w;const V g=s.f;up={-g.x*n,c,-g.z*n};f={g.x*c,n,g.z*c};p=p+V{0,y*tall,0}-up*((.965f-k.sink)*tall);
 feel(k,Straining,t,s.seed,.4f+.6f*hold);k.sway+=.05f*sinf(u*9);k.yaw+=.35f*sinf(u*11)*ramp(.75f,.9f,u);return k;
}
// Anything held closes the hand round it.
static void grip(F::Stance& k,const F::Look& l,float pace){
 using namespace F;const Kit right=bit(F::Phone)|bit(F::Cup)|bit(Broom)|bit(Hose)|bit(Snack),left=bit(F::Clip)|bit(F::Shopping)|bit(MedBag)|bit(F::Basket)|bit(F::Paper);
 if(l.kit&right)k.curl[1]=mx(k.curl[1],l.kit&bit(F::Phone)?.85f:1.0f);if(l.kit&left)k.curl[0]=mx(k.curl[0],1.35f);
 if(pace>.1f&&l.kit&(bit(F::Shopping)|bit(MedBag))){k.arm[0]*=.25f;k.bend[0]=.10f+.5f*(k.bend[0]>1);k.wide[0]=.17f;k.cross[0]=0;k.palm[0]=.1f;}
}
static void draw(){
 if(!placeN&&!count&&simTick<2)manage();const float t=Actors::clockTime,mixing=clamp(Phys::blend,0,1);
 for(int i=0;i<count;i++){
  Soul& s=souls[i];if(s.part==99||(s.sheet&&s.state==Down))continue;V p=s.was+(s.p-s.was)*mixing+s.slip,d=p+V{0,.9f,0}-camera.eye;const float dist=dot(d,d);if(dist>150*150||!inView(d,1.6f,dist)||dist<.30f*.30f)continue;
  if(user.mode!=2&&s.state!=Down&&flat2(p-camera.eye)<.40f*.40f&&ab(p.y+1.6f-camera.eye.y)<.6f)continue;
  F::Stance k;F::Kit held=0;V up={0,1,0},f=s.f;U now=1+s.state*64u+s.pose;const float since=(simTick-s.since)/60.f;
  if((s.task|s.saved|s.unit)&&Emergency::posed(s,t,mixing,k,p,f,up,held,now));
  else if(s.state==Crawl){k=crawlPose(s,t,p,f,up);now=3;}
  else if(s.state==Rise){k=rising(s,1-s.tilt,t,p,f,up);now=2;}
  else if(s.state==Down&&limp(s)&&!s.carried){
   // Whatever the fall made of them. Only the face is theirs.
   const auto& d=Dolls::doll[s.doll-1];for(int j=0;j<2;j++){k.foot[j]=-.5f;k.curl[j]=.45f+.25f*((s.seed>>j)&1);k.palm[j]=-.2f;}
   if(d.asleep||d.age>2.2f){F::feel(k,F::Hurt,t,s.seed);if(s.hurt){k.lids=1;k.mouth=.25f+.05f*sinf(t*2.2f);}else k.lids=.5f+.5f*sinf(t*3+s.seed);}else if(d.wet)F::feel(k,F::Scared,t,s.seed);else{F::feel(k,s.hurt&&d.age>.5f?F::Hurt:F::Scared,t,s.seed);if(d.age<.5f){k.mouth=1;k.brow=1;k.lids=-.35f;}}now=2;
  }else if(s.state==Down&&s.carried==2){
   // The saved point follows the rescuer's arms. Centre the hips between
   // the two hands, with the back supported and the knees bent.
   up=-s.f;f={0,1,0};
   p+=s.f*(.55f+(.86f*s.look.tall-.55f)*s.carriedPose)+V{0,.115f,0};
   k=F::stand(t,s.seed);Moves::play(k,Moves::supported.get(),s.carriedPose,s.look.woman>.5f);
   now=35;
  }else if(s.state==Down){
   // Knees give, the arms go out, and they land on their back or side; up again
   // by way of sitting and a crouch.
   const float left=1-s.tilt,fallen_=s.state==Down?1-left*left:s.tilt*s.tilt*(3-2*s.tilt),a=1.5708f*fallen_+s.tumble,c=cosf(a),n=sinf(a);const int side=int(s.seed%3)-1;up={-f.x*n,c,-f.z*n};p+=s.f*(.55f*n+(s.carried?.30f:0))+V{0,.115f*n+(s.carried?.07f:0),0};f={s.f.x*c,n,s.f.z*c};
   F::Stance lie;lie.yaw=.7f*side;lie.lids=s.hurt?1.f:0.f;lie.nod=-.05f;for(int j=0;j<2;j++){lie.arm[j]=.05f+.12f*((s.seed>>j)&3);lie.wide[j]=.30f+.22f*((s.seed>>(j*2+3))&3);lie.bend[j]=.25f+.35f*((s.seed>>(j*2+7))&3);lie.cross[j]=-.3f;lie.palm[j]=-.6f;lie.splay[j]=.09f+.05f*((s.seed>>(j+11))&1);lie.out[j]=.5f;lie.foot[j]=-.45f;lie.curl[j]=.6f;}const int bent=s.seed&1;lie.thigh[bent]=.45f;lie.knee[bent]=.95f;lie.splay[bent]=.28f;lie.foot[bent]=-.3f;
   F::Stance fold;const float hip=.52f;for(int j=0;j<2;j++){F::leg(fold,j,.16f+.10f*j,F::ankleHigh,hip,0);fold.splay[j]=.12f;if(s.state==Down){F::reach(fold,j,{.34f,1.38f+.06f*sinf(t*9+j*2),.32f},.9f,.6f,.2f);}else F::reach(fold,j,j?V{-.20f,1.00f,.26f}:V{.24f,1.02f,.14f},.7f,1.2f,.1f);}fold.sink=F::hipHigh-hip;fold.lean=s.state==Down?.10f:.55f;fold.nod=s.state==Down?.25f:.15f;
   F::feel(fold,s.state==Down?F::Shocked:F::Straining,t,s.seed);F::feel(lie,F::Hurt,t,s.seed);if(!s.hurt)lie.lids=.3f;const F::Stance up_=F::stand(t,s.seed);const float m=s.tilt;k=m<.5f?F::mix(up_,fold,F::ramp(0,.5f,m)):F::mix(fold,lie,F::ramp(.5f,1,m));now=2;
   if(s.airTime>0){
    const float motion=F::ramp(0,.16f,s.airTime);
    p.y+=motion*(.62f+.22f*ab(c));
    for(int j=0;j<2;j++){
     const float lag=sinf(s.tumble*.83f+j*2.1f)*motion;
     k.arm[j]+=.86f*lag;k.bend[j]=clamp(k.bend[j]+.52f*lag,.08f,2.2f);
     k.thigh[j]-=.42f*lag;k.knee[j]=clamp(k.knee[j]+.56f*lag,.06f,2.1f);
    }
   }
  }else if(s.state==Fall||s.state==Cower||s.state==Startled){
   const bool crouched=s.state==Cower;
   const int move=s.state==Fall?Moves::fallBrace.get():crouched?Moves::coverPose.get():Moves::flinch.get();
   float u=since/mx(.1f,Moves::seconds(move));
   u=crouched?u-fl(u):mn(1,u);
   k=F::stand(t,s.seed);
   Moves::play(k,move,u,s.look.woman>.5f,1,nullptr,s.seed&1);
   if(crouched)k.lean+=.012f*sinf(t*3.6f+s.seed%31);
  }
  else if(s.state==Surrender){k=F::stand(t,s.seed);for(int j=0;j<2;j++)F::reach(k,j,{.10f+.008f*sinf(t*13+j),1.66f,.27f},1.2f,1.4f,.05f);k.yaw=0;k.shrug[0]=k.shrug[1]=.15f;for(int j=0;j<2;j++){k.knee[j]+=.03f*sinf(t*19+j);}F::feel(k,F::Scared,t,s.seed);}
  else if(s.pace>.1f){k=F::walk(s.stride,s.pace/s.look.tall,s.job==F::Child?1.35f:.95f+.4f*(s.seed%7)/7,s.seed,s.look.woman>.5f,s.look.belly);now=1;
   if(s.state==Flee){if(s.speed>2.4f)F::bolt(k,t,s.seed,s.stride,s.look.woman>.5f);else F::feel(k,F::Sad,t,s.seed,.6f);}else if(s.state==Attend)F::feel(k,F::Straining,t,s.seed,.6f);else if(s.job==F::Jogger){F::feel(k,F::Straining,t,s.seed,.3f);k.mouth=.30f+.15f*sinf(s.stride);}else if(s.kin)F::converse(k,t,s.seed,s.kin==2,false);
   if(s.part==78)marchPose(s,k,t,held);
   if(s.look.kit&F::bit(F::Phone)){F::reach(k,1,{.265f,1.235f,.035f},.30f,-1.15f,.9f);k.nod=.34f;}else if(s.look.kit&F::bit(F::Hose)&&s.pace>.1f)F::reach(k,1,{.22f,1.08f,.10f},.5f,.1f,1.1f);
   if(!s.far&&!s.unit&&!s.bleed&&(s.state==Stroll||s.state==Going||s.state==Flee)){
    // Eyes lead a turn, followed by the shoulders. Bank into a fast corner.
    const float turn=clamp(s.f.x*s.go.z-s.f.z*s.go.x,-.8f,.8f);
    k.yaw+=.37f*turn;k.gaze=clamp(k.gaze+.66f*turn,-1,1);
    k.twist+=.12f*turn;k.sway+=mn(.15f,.041f*s.pace)*turn;
   }
   if(s.state==Stroll){const float g=t*.21f+s.seed%31,glance=sinf(g)+.45f*sinf(g*2.7f+1);k.yaw+=.45f*F::ramp(.5f,1.1f,ab(glance))*(glance<0?-1:1);k.gaze=clamp(k.gaze+.9f*F::ramp(.3f,.8f,ab(glance))*(glance<0?-1:1),-1,1);}}
  else if(s.state==AtPost&&s.pose==Play){const float pace=2.4f,a=t*pace/.95f+s.seed%7;p+=V{cosf(a),0,-sinf(a)}*.95f;f={-sinf(a),0,-cosf(a)};k=F::walk(t*pace/s.look.tall*F::perMetre(pace/s.look.tall)+s.seed%5,pace/s.look.tall,1.25f,s.seed);if(s.seed&1)for(int j=0;j<2;j++)F::reach(k,j,{.05f,1.50f+.10f*sinf(t*5+j*3),.42f},1.0f,1.2f,.05f);F::feel(k,F::Laughing,t,s.seed);k.lids=0;now=1;}
  else{k=act(s,t,held);if(s.state==Gaze)F::stare(k,t,s.seed,len(s.p-s.threat),s.pose==Stand&&!(s.look.kit&(F::bit(F::Shopping)|F::bit(F::Basket)|F::bit(F::MedBag))));}
  if(s.armOff|s.legOff|s.bleed){if(s.pace>.1f&&s.state!=Crawl&&s.state!=Rise&&s.state!=Down)lamely(s,k);if(s.state!=Down&&s.state!=Crawl)F::feel(k,F::Hurt,t,s.seed,.8f);k.lids=mn(k.lids,.3f);}
  if(!s.far&&!s.dead){
   const bool female=s.look.woman>.5f;
   auto loop=[&](Moves::Named& m,float period,float weight,bool flip=false){float u=t/period+(s.seed%31)/31.f;Moves::play(k,m.get(),u-fl(u),female,weight,nullptr,flip);};
   if(s.state==Startled&&s.seed%3==1)Moves::play(k,Moves::shield.get(),mn(1,since/.72f),female,1,nullptr,s.seed&1);
   else if(s.state==Flee&&s.armOff&&s.armOff!=3)loop(Moves::guard,1.43f,F::ramp(0,14,float(simTick-s.struckAt)),s.armOff==2);
   else if(s.state==Gaze&&s.helpUntil>simTick&&s.pose==Kneel)loop(Moves::signalHelp,2.15f,.93f,s.seed&1);
   else if(s.state==Gaze&&s.restUntil>simTick)loop(Moves::rest,1.5f,F::ramp(0,.34f,since)*F::ramp(0,28,float(s.restUntil-simTick)));
   if(s.state==Stroll||s.state==Gaze||s.state==AtPost){
    const float breath=sinf(t*(1.32f+.06f*(s.seed%9))+s.seed%23);
    k.lean+=.009f*breath;k.nod-=.014f*breath;for(auto& shoulder:k.shrug)shoulder+=.022f*breath;
   }
  }
  if(s.pace>.1f&&s.pace<.62f&&(s.state==Stroll||s.state==Gaze||s.state==Going))k=F::mix(F::stand(t,s.seed),k,F::ramp(.02f,.62f,s.pace));
  if(s.state==Startled)duck(s,k,since);
  if(!s.dead&&!s.far&&!s.unit&&s.state<Fall)carriage(s,k);
  if(!s.far)showFear(s,k,t,p);
  if(s.shove&&simTick-s.shove<57)Moves::play(k,Moves::shove.get(),(simTick-s.shove+mixing)/57.f,s.look.woman>.5f);
  if(s.reel&&simTick-s.reel<50&&s.state!=Down){const float u=(simTick-s.reel)/50.f,w=F::ramp(0,.15f,u)*F::ramp(1,.45f,u);k.lean-=.38f*w;for(int j=0;j<2;j++){k.arm[j]+=1.1f*w;k.wide[j]+=.5f*w;}F::feel(k,F::Shocked,t,s.seed,w);}
  // A stranger who comes close gets a look, and sometimes a smile.
  if(user.mode==1&&dist<6*6&&(s.state==Stroll||s.state==AtPost||s.state==Going)&&!s.unit){const V e=camera.eye-p-V{0,1.62f*s.look.tall-(seatPose(s.pose)&&s.state==AtPost?.42f:0),0};const float l=__builtin_sqrtf(flat2(e))+.01f,side=atan2f(e.z*s.f.x-e.x*s.f.z,e.x*s.f.x+e.z*s.f.z),u=F::ramp(4.6f,2.6f,l)*F::ramp(1.75f,1.25f,ab(side))*F::ramp(-.5f,.1f,sinf(t*.31f+s.seed%17));F::lookTo(k,side,atan2f(e.y,l),u);if(s.seed%3==0)F::feel(k,F::Happy,t,s.seed,u);}
  if(s.state==Flee&&s.checkBack>simTick){float turn=F::ramp(0,15,float(s.checkBack-simTick));k.yaw+=(.75f*(s.kin==1?1:-1)-k.yaw)*turn;k.gaze=k.yaw;}
  if(s.bag==1&&s.pace>.1f&&(s.state<Flee||s.state==Leave||s.state==Board)){const float w=F::ramp(.1f,.5f,s.pace);F::Stance g=k;F::reach(g,1,{-.10f,.80f,.235f},.25f,.1f,1.1f);k=F::mix(k,g,w);k.curl[1]=1.2f;}
  if(s.state!=Crawl&&s.state!=Flee&&s.state!=Startled&&s.state!=Cower)grip(k,s.look,s.pace);
  if(s.unit&&Emergency::holding(s))for(int j=0;j<2;j++){k.arm[j]=s.part==5?.10f:-.10f;k.bend[j]=.06f;k.wide[j]=.13f;k.cross[j]=0;k.curl[j]=1.3f;}
  if(s.part==77)prizePose(s,k);Events::pose(s,k,t);
  Routine::interaction(s,k,t);
  if(s.state==AtPost&&s.breach&&s.alert){
   const float u=F::ramp(0,7,float(simTick+1-s.breach));
   Moves::play(k,Moves::shield.get(),u*.32f,s.look.woman>.5f,u,nullptr,s.seed&1);
   F::feel(k,F::Shocked,t,s.seed,u);
  }
  if(!s.dead&&s.struckAt&&simTick-s.struckAt<34&&s.state!=Down){
   const float u=(simTick-s.struckAt+mixing)/34.f;
   const float kick=F::ramp(0,.12f,u)*F::ramp(1,.14f,u);
   k.twist+=kick*s.recoilTurn;k.lean+=kick*s.recoilPitch;k.sway+=kick*s.recoilRoll;
   k.nod+=.24f*kick;k.sink+=.075f*kick;
   F::feel(k,F::Hurt,t,s.seed,kick);
  }
  if(s.state==Startled){
   const float focus=F::ramp(.09f,.26f,since);
   const V to=level(s.threat-s.p);
   const float glance=dot(to,V{-f.z,0,f.x});
   k.gaze+=(glance-k.gaze)*focus;k.yaw+=.46f*focus*glance;
   k.lids+= (1-k.lids)*F::ramp(.0f,.05f,since)*F::ramp(.155f,.075f,since);
   k.lids-=.26f*focus;k.brow+=.22f*focus;k.slant+=.16f*focus;
  }
  if(s.dead){k.lids=1;k.mouth=.12f;k.brow=k.smile=k.slant=k.twistFace=k.clench=k.gaze=k.above=0;}
  if(!s.dead){const float blink=float((U(simTick)+s.seed*7u)%(160u+s.seed%152u))+mixing;
   k.lids+=(1-k.lids)*F::ramp(0,3,blink)*F::ramp(10,4,blink);}
  if(s.state==AtPost&&s.pose==Swing){const float a=.62f*sinf(t*2.2f+s.seed%53);const V hang=p+V{0,2.3f,0};up=norm(V{-f.x*sinf(a),cosf(a),-f.z*sinf(a)});p=hang-up*2.3f;f=norm(cross(cross(up,s.f),up));}
  // From one thing to the next in a third of a second; once there, nothing lags.
  const float dt=t-s.drawn;s.drawn=t;if(dt<0||dt>.25f){s.fade=1;s.doing=now;}
  if(s.doing!=now){s.from=s.now;s.fade=0;s.doing=now;}s.fade=mn(1,s.fade+clamp(dt,0,.25f)*(s.state==Startled||s.state==Down||s.state==Flee?6.f:3.2f));
  s.now=s.fade<1?F::mix(s.from,k,F::ramp(0,1,s.fade)):k;
  if(s.armOff&&s.state!=Down&&s.state!=Crawl)hang(s,s.now,dt);
  F::add(p,f,up,s.look,s.now,s.open);F::latest()->look.kit|=held;if(F::latest())showHold(s,*F::latest());if((s.pose==Act&&s.state==AtPost||s.part==78&&s.job==F::Cowboy)&&dist<90*90)actProps(s,*F::latest(),t);if(s.part==77&&dist<90*90)prizeDraw(s,F::Seen(*F::latest()),t);if(s.state==Crawl)plantHands(s,*F::latest(),s.was+(s.p-s.was)*mixing+s.slip);++Actors::people;
  if(s.bag==1)Boarding::suitcase(s,p,f,s.state==AtPost&&seatPose(s.pose),s.pace);
  if(s.carried!=2&&(s.state==Down||s.state==Rise||s.state==Crawl)&&limp(s)){const float w=clamp(s.loose,0,1);
   auto body=Dolls::shown(s.doll,mixing,w*w*(3-2*w));
   auto& d=Dolls::doll[s.doll-1];
   if(Stain::much()==2)body.cut=Dolls::cutOf(d.detached);
   F::slack(body);
   for(int k=0;k<4;k++)if(body.cut>0&&(d.detached>>Dolls::ends[k]&1)&&F::count<F::most&&F::limpN+1<F::most){
    const V offset=Dolls::separation(d,mixing,Dolls::ends[k]);auto piece=body;piece.cut=-k-1;piece.hips+=offset;
    F::add(p+offset,f,up,s.look,s.now,s.open);F::slack(piece);
   }}
  if(dist<90*90&&s.state!=Crawl&&s.state!=Down&&s.state!=Rise)Render::GPU::Settle::mover(i,p+up*.93f,{.55f,.92f,.55f},f);
 }
 Emergency::draw();Fares::draw();Boarding::draw();Aboard::draw();
}
}
