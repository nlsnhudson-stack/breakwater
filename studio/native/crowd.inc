// The people of a Studio map. Those near a player are alive: they walk the
// footways, turn corners, cross over, stop for their phones, take a seat at a
// cafe, serve, cook, dig and drive. When something goes off they look, run,
// hide, watch from where it feels safe, and drift back. Police, firefighters
// and paramedics come running. None of it touches the town itself, so what a
// saved game or a replay holds is the same with or without them.
namespace Crowd {
namespace F=Figures;
enum Pose:B {Stand,Sit,Type,Serve,Wait,Browse,Lounge,Toil,Sweep,Chat,Fish,Drive,Train,Swing,Kneel,Look,Clip,Guard,Phone,Cook,Dance,Play,Film,Hold,Spray,Point,poses};
enum State:B {Stroll,AtPost,Going,Startled,Flee,Cower,Gaze,Fall,Down,Rise,Surrender,Attend,Leave,Board,states};
struct Place {V p;U key;B dir,pose,wear,chance;bool room;};
struct Soul {
 bool far;V p,was,f,go,threat,v,goal;U nextLook,nextFoot;float stride,pace,speed,fear,floor,seat,turn,tilt;State state;B pose,job,open,hurt,kin;bool stuck,left;U trod,seed,key,since,until,alert,aimed;int post,helped,incident;
 StreetLife::Route route;bool back;float side;F::Look look;F::Stance now,from;float drawn,fade;U doing;
 // On duty with a vehicle: which one, what part they play in it, and what they have in hand.
 B unit,part,turnNo,carried;bool near;int held;U patient;float water;V jet,lead;
};
}
namespace Emergency {static void work(Crowd::Soul& s);static bool inside(V p);static V middle(V p);static void step();static void spray();static void draw();static void reset();static void blast(V p,float r);static bool following(const Crowd::Soul& s);static bool holding(const Crowd::Soul& s);}
namespace Fares {static void step();static void draw();static void reset();static void board(Crowd::Soul& s);static void alarm(V p,float r);}
namespace Crowd {
constexpr int most=600,strollers=320,seated=250;
static Soul souls[most];static int count;
static Place* places;static int placeN;static U* cellAt;static int cellsX,cellsZ;static V corner;constexpr float cell=16;
static U gone[128],goneAt[128];static int goneN;
struct Incident {V p;float score;U first,last;int sent;};static Incident incidents[4];
static V lastEye[2]={{1e9f,0,0},{1e9f,0,0}};static U fresh;static int fled,fallen,healed;
static float rnd(U a){return Phys::noise(a);}
static float flat2(V a){return a.x*a.x+a.z*a.z;}
static V level(V a){a.y=0;return norm(a);}
static float yawOf(V f){return atan2f(-f.z,f.x);}
static V aim(float yaw){return {cosf(yaw),0,-sinf(yaw)};}
static void clearAll(){count=0;goneN=0;memset(gone,0,sizeof gone);memset(incidents,0,sizeof incidents);fresh=simTick+40;Emergency::reset();Fares::reset();}
// ---- Where they belong --------------------------------------------------------
static void survey(){
 if(places)return;int n=0;const U few=World::postCount;
 if(few)for(U i=0;i<World::head.places;i++){auto& a=World::places[i];n+=int(World::postFrom[a.part+1]-World::postFrom[a.part]);}
 Place* loose=make<Place>(n+1);places=make<Place>(n+1);V low{1e9f,0,1e9f},high{-1e9f,0,-1e9f};
 if(few)for(U i=0;i<World::head.places;i++){
  auto& a=World::places[i];const U turn=a.owner>>30;const int owner=World::ownerAt(i);
  for(U k=World::postFrom[a.part];k<World::postFrom[a.part+1];k++){
   auto& q=World::posts[k];if(q.pose>=poses||q.wear>=F::jobs)continue;const U key=0x80000000u|(Phys::mix(U(owner)*331u+(k-World::postFrom[a.part])*7u)&0x7fffffffu);
   if(rnd(key)*255>q.chance)continue; // the same few chairs stay empty
   V p=streetOrigin+a.p+World::turned({q.x*.02f,q.y*.02f,q.z*.02f},turn);loose[placeN++]={p,key,B(q.dir+turn*64),q.pose,q.wear,q.chance,owner>=70000&&owner<95001};
   low={mn(low.x,p.x),0,mn(low.z,p.z)};high={mx(high.x,p.x),0,mx(high.z,p.z)};
  }}
 if(!placeN){corner={};cellsX=cellsZ=1;}else{corner=low;cellsX=int((high.x-low.x)/cell)+1;cellsZ=int((high.z-low.z)/cell)+1;}
 cellAt=make<U>(U(cellsX)*cellsZ+1);auto of=[&](V p){return U(int((p.z-corner.z)/cell))*cellsX+U(int((p.x-corner.x)/cell));};
 for(int i=0;i<placeN;i++)++cellAt[of(loose[i].p)+1];for(U i=0;i<U(cellsX)*cellsZ;i++)cellAt[i+1]+=cellAt[i];
 U* to=make<U>(U(cellsX)*cellsZ+1);memcpy(to,cellAt,sizeof(U)*(U(cellsX)*cellsZ+1));for(int i=0;i<placeN;i++)places[to[of(loose[i].p)]++]=loose[i];dealloc(to);dealloc(loose);
 logline("CROWD places=%d of %d",placeN,n);
}
template<class Fn> static void near(V p,float r,Fn&& fn){
 if(!placeN)return;const int x0=int(mx(0,(p.x-r-corner.x)/cell)),x1=int(mn(float(cellsX-1),(p.x+r-corner.x)/cell)),z0=int(mx(0,(p.z-r-corner.z)/cell)),z1=int(mn(float(cellsZ-1),(p.z+r-corner.z)/cell));
 if(p.x+r<corner.x||p.z+r<corner.z)return;
 for(int z=z0;z<=z1;z++)for(U i=x0<=x1?cellAt[z*cellsX+x0]:0,e=x0<=x1?cellAt[z*cellsX+x1+1]:0;i<e;i++)fn(int(i));
}
static bool body(V p){return !overlap(p+V{0,1.04f,0},{.2f,.66f,.2f});}
static float under(V p,float drop=1.2f){float y=groundY(p+V{0,.5f,0},.5f+drop),t;if(Phys::Mound::count&&Phys::Mound::top(p.x,p.z,t)&&t>y&&t<=p.y+.5f)y=t;return y;}
// Is there a way on from here? Kerbs, steps and thresholds are nothing.
static bool sharing; // many are being moved on at once, each by itself
static int looks; // how many more may feel their way in this tick; the rest keep to their course
static bool way(V p,V dir,float reach,float& floor){
 if(!sharing)--looks;
 V q=p+dir*reach;const float y=under(q,.75f);if(y<-900||ab(y-p.y)>.56f)return false;q.y=y;if(!body(q))return false;floor=y;return true;
}
static bool outdoors(V p){return !overlap(p+V{0,9.f,0},{.05f,6.8f,.05f});}
static bool taken(U key){for(U g:gone)if(g==key)return true;return false;}
static V eyeOf(int i){return i?guest.eye:user.eye;}
static float away(V p){float d=len(p-eyeOf(0));if(split)d=mn(d,len(p-eyeOf(1)));return d;}
static bool seen(V p){V d=p+V{0,1,0}-camera.eye;return split||inView(d,1.6f,dot(d,d));}
static Soul* born(V p,V f,U key,U job){
 if(count>=most)return nullptr;Soul& s=souls[count++];memset((void*)&s,0,sizeof s);s.p=s.was=p;s.f=f;s.go=f;s.key=key;s.seed=Phys::mix(key*7u+3u);s.job=B(job);s.look=F::dress(s.seed,job);s.floor=p.y;s.speed=1.12f+.42f*rnd(s.seed+5);s.post=-1;s.helped=s.incident=-1;s.open=1;s.since=simTick;s.look.wear|=0;s.now=F::stand(0,s.seed);return &s;
}
static void carry(Soul& s){
 using namespace F;auto& k=s.look.kit;k&=~(bit(F::Phone)|bit(Cup)|bit(Broom)|bit(F::Clip)|bit(Hose));
 const Pose q=Pose(s.pose);if(q==Phone||q==Film)k|=bit(F::Phone);if(q==Clip)k|=bit(F::Clip);if(q==Spray)k|=bit(Hose);if(q==Sweep)k|=bit(Broom);if((q==Chat||q==Wait)&&s.seed%5==0)k|=bit(Cup);
}
static bool seatPose(int q){return q==Sit||q==Type||q==Lounge||q==Drive||q==Swing;}
static void settle(Soul& s,const Place& a,int i){
 s.post=i;s.state=AtPost;s.pose=a.pose;s.p=s.was=a.p;s.f=s.go=aim(a.dir*(6.2831853f/256));s.since=simTick;s.until=simTick+60*(50+U(120*rnd(s.seed+simTick)));
 if(seatPose(a.pose)){float g=groundY(a.p-V{0,.14f,0},1.3f);if(g<-900)g=a.p.y-.47f;s.seat=clamp(a.p.y-g,.12f,.9f);s.p.y=s.floor=g;if(a.pose==Drive||a.pose==Swing){s.p.y=s.floor=a.p.y-.46f;s.seat=.46f;}}
 else s.floor=s.p.y;
 s.was=s.p;s.open=!a.room||outdoors(s.p);carry(s);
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
 int walking=0,placed=0;
 for(int i=0;i<count;){
  Soul& s=souls[i];const float d=away(s.p);const bool calm=s.state==Stroll||s.state==AtPost||s.state==Leave;const float reach=s.post>=0&&s.state==AtPost&&places[s.post].room&&!s.open?56.f:s.state==Attend?260.f:165.f;
  bool drop=d>reach||(s.state==Leave&&!seen(s.p)&&d>18)||(s.state==Cower&&simTick>s.until&&!seen(s.p))||(s.state==Down&&s.hurt&&simTick-s.since>60*90&&!seen(s.p));if(calm&&s.p.y<eye.y-60)drop=true;if(s.part==99)drop=true;
  if(drop){if(!calm||s.hurt){gone[goneN%128]=s.key;goneAt[goneN++%128]=simTick;}s=souls[--count];continue;}
  live[slot(s.key)]=s.key;walking+=s.post<0;placed+=s.post>=0;++i;
 }
 for(int i=0;i<128;i++)if(gone[i]&&simTick-goneAt[i]>60*150)gone[i]=0;
 const bool start=U(simTick)<fresh;
 // The nearest empty places first, a few at a time once the street is full.
 struct Pick {float d;int i;};static Pick picks[4096];int n=0;
 near(eye,112,[&](int i){auto& a=places[i];const float d=len(a.p-eye);if(d>(a.room?50.f:110.f)||n>=4096)return;if(a.room&&ab(a.p.y+1.4f-eye.y)>6.5f)return;if(live[slot(a.key)]||(!start&&d<(a.room?34.f:80.f)&&seen(a.p)))return;picks[n++]={d,i};});
 int budget=start?90:14;while(budget>0&&n&&placed<seated&&count<most-20){
  int b=0;for(int j=1;j<n;j++)if(picks[j].d<picks[b].d)b=j;const auto k=picks[b];picks[b]=picks[--n];auto& a=places[k.i];const U h=slot(a.key);--budget;if(live[h]||taken(a.key))continue;V p;if(!fits(a,p))continue;bool scared=false;for(auto& q:incidents)scared|=q.score>0&&simTick-q.last<60*80&&len(q.p-p)<70;if(scared)continue;
  Soul* s=born(p,{1,0,0},a.key,a.wear);if(!s)break;settle(*s,a,k.i);if(!seatPose(a.pose)){s->p.y=s->was.y=s->floor=p.y;}live[h]=a.key;++placed;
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
void alarm(V p,float r,int kind){
 if(!mapMode)return;Fares::alarm(p,r);if(!count)return;
 if((kind==Blast||kind==Collapse)&&r>38){
  int k=-1;for(int i=0;i<4;i++)if(incidents[i].score>0&&len(incidents[i].p-p)<55)k=i;if(k<0){k=0;for(int i=1;i<4;i++)if(incidents[i].last<incidents[k].last||incidents[i].score<=0)k=i;incidents[k]={p,0,U(simTick),U(simTick),0};}
  auto& q=incidents[k];q.score+=r*.02f;q.last=simTick;
 }
 for(int i=0;i<count;i++){
  Soul& s=souls[i];const float d=len(s.p-p);if(d>r||s.state==Down||s.state==Fall||s.state==Rise)continue;const float fear=clamp(1.25f-d/r,.15f,1)*(kind==Overhead?.5f:1);
  if(s.state==Attend){s.alert=simTick;continue;}
  if(s.state==Flee||s.state==Startled||s.state==Cower){if(d<len(s.threat-s.p)+6)s.threat=p;s.fear=mx(s.fear,fear);if(s.state==Cower&&d<14)s.until=simTick;continue;}
  const U wait=2+U(d*.18f)+U(26*rnd(s.seed+simTick));if(s.alert>simTick&&s.fear>=fear)continue;s.threat=p;s.fear=fear;s.alert=simTick+wait;
 }
}
static void throwDown(Soul& s,V v,float force){
 if(s.state==Down&&s.hurt&&force<6)return;if(s.state==AtPost&&s.post>=0&&seatPose(s.pose))s.p.y=mx(s.p.y,s.floor);
 s.state=Down;s.since=simTick;s.v=v;s.hurt=B(s.hurt||force>7.5f);s.until=simTick+60*(3+U(4*rnd(s.seed+simTick)));s.tilt=0;if(flat2(v)>.05f)s.f=-level(v);s.post=-1;++fallen;
 puff({s.p+V{0,1,0},.08f,s.look.colour[F::Top],PuffVisualOnly|3u,v*.2f});
}
void blast(V p,float r){
 if(!mapMode)return;Emergency::blast(p,r);for(int i=0;i<count;i++){Soul& s=souls[i];V d=s.p+V{0,.9f,0}-p;const float l=len(d);if(l>r*1.7f+.8f)continue;const float k=clamp(1.25f-l/(r*1.7f+.8f),.15f,1);V out=norm(V{d.x,0,d.z}+V{.01f,0,0});throwDown(s,out*(3+8*k)+V{0,2+4.5f*k,0},14*k);}
 alarm(p,70+r*13,Blast);
}
void shot(V from,V to){
 if(!mapMode)return;V d=to-from;const float l=len(d);if(l<.01f)return;d=d/l;
 for(int i=0;i<count;i++){Soul& s=souls[i];if(s.state==Down)continue;const float h=s.look.tall*(s.state==Cower?.55f:1);const V c=s.p+V{0,.9f*h,0}-from;const float t=dot(c,d);if(t<.4f||t>l+.3f)continue;V m=c-d*t;if(ab(m.y)<.92f*h&&flat2(m)<.27f*.27f)throwDown(s,V{d.x,0,d.z}*2.4f+V{0,.5f,0},9);}
 alarm(from,85,Shot);if(l>25)alarm(to,30,Shot);
}
void swing(V eye,V dir){if(mapMode)for(int i=0;i<count;i++){Soul& s=souls[i];V d=s.p-eye;d.y=0;if(s.state!=Down&&flat2(d)<2.3f*2.3f&&dot(level(d),level(dir))>.72f&&ab(s.p.y+1.6f-eye.y)<1.4f){throwDown(s,level(dir)*4.4f+V{0,1.6f,0},6);alarm(s.p,22,Shot);}}}
// ---- Getting about ------------------------------------------------------------
// Turn towards `want`, round whatever is in the way.
static bool steer(Soul& s,V want,float speed){
 // In a crowd that is running all at once each looks a little less often, and
 // nobody runs further than they have looked.
 const bool due=U(simTick)>=s.nextLook;if(due&&!sharing&&looks<=0&&U(simTick)>s.nextLook+9){s.pace=0;return !s.stuck;}
 if(due&&(sharing||looks>0)){
  s.nextLook=U(simTick)+(s.far?14:s.stuck?7:speed<2?9:5);
  static const float turns[]={0,.5f,-.5f,1.0f,-1.0f,1.55f,-1.55f,2.2f,-2.2f};const float base=yawOf(want);const bool was=s.stuck;s.stuck=true;
  // Hemmed in, look a couple of ways at a time.
  const U turn=(simTick+s.seed)/7u;const bool shut=was&&speed>2;for(int n=0;n<(shut?3:9);n++){const int k=shut&&n?int((turn*4u+n*5u)%9u):n;float y;const float a=turns[k]*(s.left?-1:1);V dir=aim(base+a);if(way(s.p,dir,.55f,y)&&(speed<2.4f||k>6||way({s.p.x+dir.x*.55f,y,s.p.z+dir.z*.55f},dir,.65f,y))){if(k>2)s.left=a<0;s.go=dir;s.stuck=false;break;}}
 }
 if(s.stuck){s.pace=0;if((simTick+s.seed)%50==0)s.left=!s.left;return false;}
 speed=s.pace+clamp(speed-s.pace,-.16f,.075f); // nobody is at full tilt at once
 V dir=level(s.f+(s.go-s.f)*(speed>2?.25f:.14f));if(flat2(dir)<.5f)dir=s.go;s.f=dir;s.p+=s.go*(speed/60);s.pace=speed;s.stride+=F::stride(speed/60,speed,s.look.tall);return true;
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
 for(float t=.8f;t<l;t+=.8f){V q=s.p+d*(t/l);q.y=under(q,.6f);if(q.y<-900||!body(q))return false;}
 s.route=r;s.back=bestBack;s.goal=a;s.state=Going;s.since=simTick;s.post=-1;return true;
}
static void toStreet(Soul& s){
 // The nearest footway to go back to, if there is one.
 float best=60*60;int bk=-1,bj=0;bool be=false;for(int k=0;k<StreetLife::towns;k++)for(int j=0;j<StreetLife::town[k].n;j++){auto& r=StreetLife::town[k].r[j];for(int e=0;e<2;e++){V a=e?r.b:r.a;const float l=flat2(a-s.p),t=flat2(a-s.threat);if(l<best&&t>18*18){best=l;bk=k;bj=j;be=e;}}}
 s.pose=Stand;carry(s);if(bk<0){s.state=Leave;s.since=simTick;return;}s.route=StreetLife::town[bk].r[bj];s.back=be;s.goal=be?s.route.b:s.route.a;s.state=Going;s.since=simTick;s.post=-1;s.until=simTick+60*30;
}
static void brave(Soul& s){
 // What each makes of it: most run, a few drop where they are, and those a good way off stop and stare.
 const float d=len(s.p-s.threat),r=rnd(s.seed+simTick/97);s.post=-1;s.pose=Stand;carry(s);s.look.kit&=~F::bit(F::Shopping);
 if(s.job==F::Police||s.job==F::Fire||s.job==F::Medic){if(d>16){s.state=Attend;s.incident=-1;s.goal=s.threat+level(s.p-s.threat)*(s.job==F::Police?15.f:9.f);s.since=simTick;s.until=simTick+60*70;return;}}
 if(s.fear<.32f&&d>30){s.state=Gaze;s.pose=r<.45f?Film:r<.65f?Point:Stand;carry(s);s.since=simTick;s.until=simTick+60*(6+U(9*r));return;}
 if(r<(s.open?.06f:.30f)){s.state=Cower;s.since=simTick;s.until=simTick+60*(7+U(9*r*3));return;}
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
  if(s.helped>=count||(s.helped>=0&&souls[s.helped].state!=Down))s.helped=-1;
  if(s.helped<0&&(simTick+s.seed)%24==0){float best=45*45;for(int i=0;i<count;i++){auto& o=souls[i];if(o.state!=Down||simTick-o.since<90)continue;bool other=false;for(int j=0;j<count;j++)other|=souls+j!=&s&&souls[j].state==Attend&&souls[j].helped==i;const float d=flat2(o.p-s.p);if(!other&&ab(o.p.y-s.p.y)<2.5f&&d<best){best=d;s.helped=i;}}s.since=simTick;}
  if(s.helped>=0){auto& o=souls[s.helped];V d=o.p-s.p;if(flat2(d)>1.0f){if(steer(s,level(d),s.speed)||flat2(d)<3){s.since=simTick;s.pose=Stand;}if(flat2(d)<2.2f)goto tend;footing(s);return;}
   tend:s.pace=0;s.f=level(s.f+(level(d)-s.f)*.2f);s.pose=Kneel;if(simTick-s.since>60*9){o.state=Rise;o.hurt=0;o.since=simTick;++healed;s.helped=-1;s.pose=Stand;}footing(s);return;}
 }
 V d=s.goal-s.p;d.y=0;const bool there=flat2(d)<1.4f*1.4f||(s.stuck&&simTick-s.since>90);
 if(!there&&simTick-s.since<60*40){if(!steer(s,level(d),s.speed)&&(simTick-s.since)>240)s.goal=s.p;footing(s);return;}
 s.pace=0;V at=s.incident>=0?incidents[s.incident].p:s.threat,look=level(at-s.p);if(s.job==F::Police)look=-look;s.f=level(s.f+(look-s.f)*.12f);
 s.pose=s.job==F::Police?Hold:s.job==F::Fire?Spray:Clip;carry(s);footing(s);
 if(s.job==F::Fire&&(simTick+s.seed)%7==0&&away(s.p)<90){V h=s.p+s.f*.75f+V{0,1.15f,0};puff({h,.16f,0xd9e6ee,PuffVisualOnly|257u,s.f*11.f+V{0,3.1f,0}});}
 if(simTick>s.until||(s.incident>=0&&incidents[s.incident].score<=0)){s.state=Leave;s.since=simTick;s.threat=at;s.pose=Stand;s.speed=1.4f;}
}
// ---- What can hurt ------------------------------------------------------------
static U* bucket;static short* chain;static bool hashed;
static U cellOf(int x,int z){return (U(x)*73856093u^U(z)*19349663u)&1023u;}
static void hashSouls(){if(hashed)return;hashed=true;if(!bucket){bucket=make<U>(1024);chain=make<short>(most);}memset(bucket,0,4096);for(int i=0;i<count;i++){const U c=cellOf(fl(souls[i].p.x*.25f),fl(souls[i].p.z*.25f));chain[i]=short(bucket[c])-1;bucket[c]=U(i+1);}}
template<class Fn> static void around(V p,float r,Fn&& fn){
 hashSouls();const int x0=fl((p.x-r)*.25f),x1=fl((p.x+r)*.25f),z0=fl((p.z-r)*.25f),z1=fl((p.z+r)*.25f);
 if((x1-x0+1)*(z1-z0+1)>200){for(int i=0;i<count;i++)fn(souls[i]);return;}
 for(int z=z0;z<=z1;z++)for(int x=x0;x<=x1;x++)for(int i=int(bucket[cellOf(x,z)])-1;i>=0;i=chain[i])if(fl(souls[i].p.x*.25f)==x&&fl(souls[i].p.z*.25f)==z)fn(souls[i]);
}
static void traffic(V p,V f,float l,float w,float v,bool wild){
 if(ab(v)<2.6f)return;if(v<0){f=-f;v=-v;}const V r={-f.z,0,f.x};const float reach=l+mn(16,v*.85f);
 around(p+f*(reach*.5f),reach*.5f+2,[&](Soul& s){
  if(s.state==Down||s.state==Fall||ab(s.p.y-p.y)>1.6f)return;V d=s.p-p;const float x=dot(d,f),z=dot(d,r);if(x<-l-.4f||x>reach||ab(z)>w+(wild?1.1f:.35f))return;
  if(x<l+.35f&&ab(z)<w+.22f){if(v>3.2f)throwDown(s,f*(v*.62f)+r*(z>0?1.6f:-1.6f)+V{0,mn(5,1.2f+v*.16f),0},v);if(wild)alarm(p,30,Vehicle);return;}
  // Jump clear, whichever side is nearer.
  if(s.state!=Flee||simTick-s.since>20){s.post=-1;s.state=Flee;s.pose=Stand;carry(s);s.since=simTick;s.until=simTick+60*(2+U(3*rnd(s.seed)));s.threat=p+f*(x*.8f)-r*(z>0?2.f:-2.f);s.fear=.6f;s.speed=4.6f;s.go=s.f=r*(z>0?1.f:-1.f);++fled;}
 });
}
static void hazards(){
 for(int j=0;j<Actors::streetCars;j++){const int i=Actors::nRoad+j;auto& a=Actors::states[i];if(!a.hidden&&!a.committed&&mapMode&&Rail::lost(i)&&away(a.p)<170){const V v=Road::parkedVelocity(a);if(len(v)>2)traffic(a.p,norm(V{v.x,0,v.z}),6.5f,3.f,len(v),true);continue;}if(a.hidden||!a.committed||a.speed<1||away(a.p)>170)continue;traffic(a.p,a.dir*float(a.sign),Actors::halfLength(Actors::seeds[i].kind),Actors::halfWidth(Actors::seeds[i].kind),a.speed,false);}
 for(int i=0;i<1+int(split);i++){auto& u=i?guest:user;if(u.mode==2){V h=motorHalf();traffic(u.eye-V{0,1.12f,0},forward(u.yaw),mx(h.x,h.z),mn(h.x,h.z),u.v,true);if(ab(u.v)>17&&simTick%12==0)around(u.eye,11,[&](Soul& s){if(s.state==Stroll||s.state==AtPost){s.threat=u.eye;s.fear=mx(s.fear,.3f);if(s.alert<=simTick)s.alert=simTick+3;}});}}
 for(int k=0;k<Phys::live06.n;k++){auto& b=Phys::bodies[Phys::live06[k]];if(b.asleep||b.mass<6)continue;const float v=len(b.v);if(v<2.4f)continue;const float r=mx(b.ext.x,b.ext.z)+.3f;
  around(b.p,r+.3f,[&](Soul& s){if(s.state==Down&&simTick-s.since<20)return;V d=Phys::mag(s.p+V{0,.9f,0}-b.p);if(d.x>b.ext.x+.26f||d.z>b.ext.z+.26f||d.y>b.ext.y+.85f)return;throwDown(s,V{b.v.x*.5f,mx(0,b.v.y*.1f),b.v.z*.5f}+level(s.p-b.p)*1.4f,v*mn(1.6f,.5f+b.mass*.01f));});}
 for(int i=0;i<2;i++){auto& a=i?Flight::second:Flight::plane;if(!a.exists)continue;const float v=len(a.v);if(v<28)continue;const float high=a.p.y-user.eye.y;
  if((simTick+i*5)%10==0&&high<70)for(int k=0;k<count;k++){Soul& s=souls[k];V d=a.p-s.p;if(flat2(d)<75*75&&d.y<48&&d.y>-3&&(s.state==Stroll||s.state==AtPost)&&s.alert<=simTick){s.threat=a.p;s.fear=d.y<22?.75f:.34f;s.alert=simTick+2+U(14*rnd(s.seed+simTick));}}
  if(v>12)around(a.p,9,[&](Soul& s){if(s.state!=Down&&ab(s.p.y+.9f-a.p.y)<2.6f&&flat2(s.p-a.p)<5*5)throwDown(s,V{a.v.x*.3f,4,a.v.z*.3f},12);});}
}
// ---- A tick in the life -------------------------------------------------------
static void live(Soul& s){
 if(!Emergency::following(s))s.was=s.p;if((simTick+s.seed)%32==0)s.far=away(s.p)>48;
 // Whoever is on duty goes back to it. Everyone else keeps behind the tape.
 if(s.unit){if(s.state==Gaze||s.state==Going||s.state==Stroll||s.state==Cower){s.state=Attend;s.near=false;s.pose=Stand;carry(s);}}
 else if(!sharing&&s.open&&(simTick+s.seed)%45==0&&(s.state==Stroll||s.state==Gaze||s.state==Going||s.state==AtPost)&&Emergency::inside(s.p)){s.threat=Emergency::middle(s.p);s.fear=.2f;s.post=-1;s.pose=Stand;carry(s);s.state=Flee;s.since=simTick;s.until=simTick+60*7;s.speed=1.9f+.5f*rnd(s.seed);}
const bool calm=s.state==Stroll||s.state==AtPost||s.state==Going||s.state==Leave||s.state==Gaze||s.state==Board;
 if(s.alert==simTick&&(calm||s.state==Surrender)){s.state=Startled;s.since=simTick;s.until=simTick+14+U(32*rnd(s.seed+simTick));s.pace=0;}
 if(s.state<Fall&&(simTick+s.seed)%(s.far?240:80)==0&&s.post<0)s.open=outdoors(s.p);
 switch(s.state){
 case AtPost:{
  if((simTick+s.seed)%(s.far?40:16)==0&&s.post>=0){auto& a=places[s.post];const bool sits=seatPose(a.pose);const float y=sits?groundY(a.p+V{0,.12f,0},.8f):under(s.p,.9f);if(y<-900||(!sits&&y<s.p.y-.4f)){s.post=-1;s.threat=s.p-s.f;s.fear=1;s.state=Fall;s.v={};s.goal=s.p;s.since=simTick;return;}}
  // Tea breaks: those with nowhere to be get up and go, and the place is free again.
  if(simTick>s.until&&s.open&&s.job==F::Civilian&&(s.pose==Sit||s.pose==Wait||s.pose==Browse||s.pose==Chat||s.pose==Phone||s.pose==Look)){if((simTick+s.seed)%120==0){s.f=level(s.f);V p=s.p+(seatPose(s.pose)?aim(yawOf(s.f)+1.57f)*.55f:V{});float y=under(p,.5f);if(y>-900&&body({p.x,y,p.z})){p.y=y;s.p=p;s.threat=s.p-s.f*40;const U key=s.key;toStreet(s);gone[goneN%128]=key;goneAt[goneN++%128]=simTick;s.key=Phys::mix(key+simTick)&0x7fffffffu;s.speed=1.1f+.4f*rnd(s.seed);}else s.until=simTick+60*60;}}
  return;}
 case Stroll:{
  const V f=s.back?-s.route.f:s.route.f,r={-f.z,0,f.x},end=s.back?s.route.a:s.route.b,from=s.back?s.route.b:s.route.a;const float left=dot(end-s.p,f);
  if(s.pose!=Stand){s.pace=0;if(simTick>s.until){s.pose=Stand;carry(s);s.until=simTick+60*(14+U(60*rnd(s.seed+simTick)));}else return;}
  if(left<.25f){if(!onward(s)){s.back=!s.back;}return;}
  if(simTick>s.until&&!s.kin&&s.job!=F::Jogger){s.pose=rnd(s.seed+simTick)<.6f?Phone:Look;carry(s);s.until=simTick+60*(4+U(9*rnd(s.seed+simTick+1)));return;}
  if((simTick+s.seed)%(s.far?26:12)==0){float y;s.stuck=!way(s.p,f,.6f,y)||(Emergency::inside(s.p+f*1.5f)&&!Emergency::inside(s.p));}
  if(s.stuck){s.back=!s.back;s.stuck=false;return;}
  for(int i=0;i<1+int(split);i++){V d=eyeOf(i)-s.p;d.y=0;if((i?guest:user).mode==1&&flat2(d)<1.0f&&dot(d,f)>0){s.pace=0;s.p-=level(d)*.012f;s.f=level(s.f+f*.1f);return;}}
  // Everybody keeps to their left, so two streams pass.
  const float across=dot(s.p-from,r);V go=level(f+r*clamp(((s.kin==1?.32f:-.30f)-across)*.5f,-.25f,.25f));
  s.f=level(s.f+(go-s.f)*.1f);s.pace+=clamp(s.speed-s.pace,-.10f,.045f);s.p+=go*(s.pace/60);s.stride+=F::stride(s.pace/60,s.pace,s.look.tall);footing(s);return;}
 case Going:{
  V d=s.goal-s.p;d.y=0;if(flat2(d)<.6f*.6f){if(s.post>=0){settle(s,places[s.post],s.post);return;}s.state=Stroll;s.stuck=false;return;}
  if((simTick+s.seed)%15==0&&simTick-s.since<60*20){V next=s.p+level(d)*3.f;const float road=under(next,.5f);if(road<s.p.y-.09f&&carsNear(s.p,next)){s.until=simTick+15;s.pace=0;s.aimed=simTick+16;}}
  if(s.aimed>simTick){s.pace=0;s.f=level(s.f+(level(d)-s.f)*.1f);return;}
  if(!steer(s,level(d),s.speed)&&simTick-s.since>60*6){s.state=Leave;s.since=simTick;}if(simTick-s.since>60*45)s.state=Leave;footing(s);return;}
 case Startled:{V d=level(s.threat-s.p);s.f=level(s.f+(d-s.f)*.18f);s.pace=0;if(simTick>=s.until)brave(s);return;}
 case Flee:{
  V d=s.p-s.threat;d.y=0;const float far=len(d);V want=level(level(d)+s.go*.55f+level(V{rnd(s.seed+simTick/50)-.5f,0,rnd(s.seed+simTick/50+9)-.5f})*.35f);
  if(!steer(s,want,s.speed)&&simTick-s.since>70&&(simTick+s.seed)%30==0&&rnd(s.seed+simTick)<.5f){s.state=Cower;s.since=simTick;s.until=simTick+60*(8+U(10*rnd(s.seed+simTick)));return;}
  footing(s);if(s.state!=Flee)return;if(simTick>s.until||far>45+55*s.fear){const float r=rnd(s.seed+simTick);s.state=Gaze;s.pace=0;s.pose=r<.40f?Film:r<.55f?Point:r<.7f?Hold:Stand;if(s.pose==Hold)s.pose=Stand;carry(s);s.since=simTick;s.until=simTick+60*(7+U(16*r));}return;}
 case Cower:{footing(s);s.pace=0;if(s.state==Cower&&simTick>s.until){if(len(s.p-s.threat)<26){s.state=Flee;s.since=simTick;s.until=simTick+60*8;s.speed=3.4f;}else toStreet(s);}return;}
 case Gaze:{V d=level(s.threat-s.p);s.f=level(s.f+(d-s.f)*.09f);s.pace=0;footing(s);if(s.state==Gaze&&simTick>s.until){s.fear=0;s.speed=1.1f+.4f*rnd(s.seed+3);toStreet(s);}return;}
 case Fall:{s.v.y-=9.81f/60;V q=s.p+s.v*(1.f/60);const float y=groundY({q.x,s.p.y+.35f,q.z},.4f+mx(.1f,-s.v.y/60*2));if(y>q.y-.02f&&y>-900){q.y=y;const float drop=s.goal.y-y;s.p=q;s.floor=y;if(drop>2.1f)throwDown(s,{s.v.x,0,s.v.z},drop*2.2f);else{s.state=Startled;s.since=simTick;s.until=simTick+10;s.pace=0;s.threat=s.p-s.f*2;s.fear=mx(s.fear,.8f);}return;}
  if(overlap(q+V{0,1.04f,0},{.2f,.6f,.2f}))q.x=s.p.x,q.z=s.p.z,s.v.x=s.v.z=0;s.p=q;if(q.y<-60)s.state=Leave;return;}
 case Down:{if(s.carried){s.tilt=1;s.pace=0;if(s.part!=99&&simTick-s.since>60*18)s.carried=0;return;}s.tilt=mn(1,s.tilt+1/34.f);
  // Lying still, the ground is only felt for now and then.
  if(s.tilt>=1&&flat2(s.v)<.01f&&ab(s.v.y)<.25f&&(simTick+s.seed)%16){s.pace=0;if(!s.hurt&&simTick>s.until){s.state=Rise;s.since=simTick;}return;}
  s.v.y-=9.81f/60;V q=s.p+s.v*(1.f/60);if(overlap(q+V{0,.62f,0},{.18f,.3f,.18f})){s.v.x*=-.2f;s.v.z*=-.2f;q.x=s.p.x;q.z=s.p.z;}const float y=groundY({q.x,s.p.y+.4f,q.z},.45f+mx(.05f,-s.v.y/60*2));if(y>-900&&q.y<=y){q.y=y;s.v.y=0;s.v.x*=.90f;s.v.z*=.90f;}s.p=q;s.pace=0;s.floor=q.y;if(!s.hurt&&simTick>s.until&&ab(s.v.y)<.3f){s.state=Rise;s.since=simTick;}return;}
 case Rise:{s.tilt=mx(0,s.tilt-1/105.f);s.pace=0;footing(s);if(s.tilt<=0&&s.state==Rise){s.speed=2.1f;if(len(s.threat-s.p)<40&&s.fear>.2f){s.state=Flee;s.since=simTick;s.until=simTick+60*9;}else toStreet(s);}return;}
 case Surrender:{V d=level(eyeOf(0)-s.p);s.f=level(s.f+(d-s.f)*.15f);s.pace=0;if(simTick>s.until){s.threat=eyeOf(0);s.fear=.7f;s.state=Flee;s.since=simTick;s.until=simTick+60*9;s.speed=4;}return;}
 case Attend:attend(s);return;
 case Board:Fares::board(s);return;
 case Leave:{V d=s.p-s.threat;d.y=0;if(!steer(s,level(d+s.go*.5f),mx(1.2f,mn(s.speed,1.6f)))&&simTick-s.since>400){s.state=Cower;s.until=simTick+60;s.since=simTick;}else footing(s);return;}
 default:return;}
}
static double spent,share[4];static float worst;
static void stepAll();
void step(){if(!mapMode)return;const double t=now();stepAll();const float ms=float(1000*(now()-t));spent+=ms;worst=mx(worst,ms);}
static void stepAll(){
 hashed=false;Emergency::step();Fares::step();double t=now(),u;auto lap=[&](int k){u=now();share[k]+=1000*(u-t);t=u;};if(simTick%8==0||simTick+1<fresh)manage();lap(0);if(!count)return;respond();hazards();lap(1);
 // A gun in the face.
 if(user.mode==1&&simTick%6==0&&Arsenal::ready(0)&&Arsenal::index(Toy::selected)<4){V d=forward(user.yaw,user.pitch);around(user.eye,9,[&](Soul& s){V q=s.p+V{0,1.2f,0}-user.eye;const float l=len(q);if((s.state==Stroll||s.state==AtPost||s.state==Gaze)&&dot(q,d)>.985f*l&&!seatPose(s.pose)){if(s.aimed>1000000)s.aimed=0;if(++s.aimed>4){s.aimed=0;s.post=-1;s.state=Surrender;s.pose=Stand;carry(s);s.since=simTick;s.until=simTick+60*(2+U(3*rnd(s.seed)));}}});}
 looks=44;
 // On the way somewhere, and not about to take the place.
 auto nearly=[](const Soul& s){V d=s.goal-s.p;d.y=0;return flat2(d)<1.2f;};
 // Those who run, walk home or crouch touch nobody but themselves, so every core takes a
 // few. Anyone beside an aircraft in use, and all the rest, go one after another.
 static B apart[most];static int alone[most];static int aloneN;aloneN=0;Flight::placeWrecks();
 for(int i=0;i<count;i++){const auto& s=souls[i];apart[i]=(s.state==Flee||s.state==Cower||(s.state==Going&&s.alert!=simTick&&!s.unit&&(simTick+s.seed)%45!=0&&!nearly(s)))&&!Flight::planeBeside(s.p,(simTick+s.seed)%80?4:18);if(apart[i])alone[aloneN++]=i;}
 sharing=true;parallel(aloneN,4,[](int from,int to){for(int k=from;k<to;k++)live(souls[alone[k]]);});sharing=false;Flight::leaveWrecks();
 for(int i=0,at=int(U(simTick)*37u%U(count));i<count;i++){if(!apart[at])live(souls[at]);if(++at>=count)at=0;}Emergency::spray();lap(2);
}
// ---- How it looks -------------------------------------------------------------
static F::Stance act(const Soul& s,float t){
 using namespace F;const float a=t+float(s.seed%53),w=sinf(a*2.1f),q=sinf(a*5.3f);Stance k;
 switch(s.pose){
 case Sit:k=sit(t,s.seed,s.seat);if(s.seed%4==1){const float u=ramp(.2f,.9f,sinf(a*.45f));k.nod+=.10f;reach(k,1,V{.27f,1.10f,.10f}*(1-u)+V{.20f,1.42f,.045f}*u,.3f,.2f,.9f);}else if(s.seed%4==2){const float u=ramp(0,.8f,sinf(a*.6f));reach(k,0,V{.26f,1.08f,.11f}+V{.06f+.02f*q,.13f+.03f*q,.03f}*u,.3f,1.1f-1.4f*u,.3f);k.yaw=.45f;}return k;
 case Type:k=sit(t,s.seed,s.seat);k.lean=.05f;for(int i=0;i<2;i++){reach(k,i,{.30f,1.115f+.004f*sinf(a*(9+i*2)),.095f+.012f*sinf(a*1.3f+i)},.35f,1.35f,.35f+.10f*sinf(a*(17+i*3)));}k.nod=.14f+.05f*sinf(a*.7f);k.yaw*=.3f;return k;
 case Drive:k=sit(t,s.seed,s.seat);k.lean=-.16f;for(int i=0;i<2;i++)reach(k,i,{.40f,1.21f+.015f*w*(i?1.f:-1.f),.155f},.35f,.25f,1.1f);k.yaw=.5f*sinf(a*.5f);return k;
 case Swing:{k=sit(t,s.seed,s.seat);const float u=sinf(a*2.2f);for(int i=0;i<2;i++){reach(k,i,{.12f,1.52f,.25f},.7f,-.3f,1.4f);k.knee[i]=1.1f-.7f*u;}k.lean=-.15f*u;return k;}
 case Lounge:k=sit(t,s.seed,s.seat);k.lean=-.85f;k.nod=-.1f;for(int i=0;i<2;i++){k.thigh[i]=1.42f-.10f*i;k.knee[i]=.62f+.35f*i;k.foot[i]=-.35f;k.splay[i]=.08f;}reach(k,0,{.17f,1.13f,.03f},.6f,1.2f);reach(k,1,s.seed&1?V{-.06f,1.62f,.13f}:V{.10f,1.02f,.20f},1.1f,.8f);return k;
 case Kneel:leg(k,0,.30f,ankleHigh,.47f,0);k.thigh[1]=.10f;k.knee[1]=1.62f;k.foot[1]=-.30f;k.toe[1]=.9f;k.sink=hipHigh-.47f;k.lean=.50f+.06f*w;k.nod=.25f;for(int i=0;i<2;i++)reach(k,i,{.37f,1.05f+.035f*sinf(a*4.5f),.045f},.3f,1.2f,.4f);return k;
 case Toil:{const float u=.5f+.5f*sinf(a*1.9f);const float hip=.80f-.10f*u;leg(k,0,.30f,ankleHigh,hip,0);leg(k,1,-.22f,ankleHigh+.03f,hip,-.35f,.35f);k.sink=hipHigh-hip;k.lean=.25f+.50f*u;k.twist=.18f*w;reach(k,1,{.30f+.10f*u,1.10f-.12f*u,-.02f},.5f,.4f,1.2f);reach(k,0,{.40f+.08f*u,.98f-.10f*u,.10f},.4f,.4f,1.2f);k.nod=-.05f;return k;}
 case Train:{const float u=.5f-.5f*cosf(a*2.6f);const float hip=.893f-.42f*u;for(int i=0;i<2;i++){leg(k,i,-.02f+.05f*u,ankleHigh,hip,0);k.splay[i]=.06f+.10f*u;k.out[i]=.30f;reach(k,i,V{.03f,.98f,.23f}*(1-u)+V{.44f,1.36f,.12f}*u,.3f,1.2f,.2f);}k.sink=hipHigh-hip;k.lean=.42f*u;k.nod=-.15f*u;return k;}
 default:break;}
 k=stand(t,s.seed);const bool busy_=s.look.kit&(bit(F::Shopping)|bit(MedBag)|bit(Hose)|bit(F::Cup)|bit(Broom));
 switch(s.pose){
 case Serve:{const float u=ramp(-.2f,.7f,sinf(a*.9f));reach(k,0,{.26f+.03f*w,1.08f,.10f},.35f,1.1f);reach(k,1,V{.26f,1.08f,.10f}*(1-u)+V{.42f,1.14f+.02f*q,.10f}*u,.35f,1.0f-.6f*u);k.nod=.14f-.10f*u;k.yaw*=.5f;k.lean=.03f+.07f*u;break;}
 case Cook:reach(k,0,{.31f+.03f*q,1.10f,.10f},.4f,.5f,1.0f);reach(k,1,{.31f-.05f*sinf(a*4.1f),1.14f+.02f*q,.02f+.05f*cosf(a*4.1f)},.5f,.7f,1.1f);k.nod=.34f;k.lean=.10f;k.yaw*=.3f;break;
 case Browse:{const float u=ramp(.1f,.8f,sinf(a*.7f));const int h=(s.seed>>3)&1;idle(k,(s.seed&~0x1c0u)|0x80u*3,t,busy_);if(!busy_||h==0)reach(k,h,V{.06f,.97f,.25f}*(1-u)+V{.46f,1.30f+.12f*((s.seed>>9)%3),.08f}*u,.3f,.35f,.35f);k.lean=.02f+.08f*u;k.nod=.12f;k.yaw=.35f*sinf(a*.45f);break;}
 case Chat:{idle(k,s.seed,t,busy_);const float u=ramp(.1f,.7f,sinf(a*.5f));if(u>.01f){Stance g=k;reach(g,1,{.27f+.03f*q,1.20f+.05f*sinf(a*3.1f),.09f+.05f*w},.4f,-.35f+.5f*sinf(a*1.7f),.25f);if(s.seed&16)reach(g,0,{.27f-.02f*q,1.17f+.05f*sinf(a*2.7f+1),.10f+.04f*w},.4f,-.3f,.25f);if(!busy_)k=mix(k,g,u);}k.nod=.03f+.07f*sinf(a*2.6f)*(1-u);k.yaw*=.25f;k.cock+=.05f*sinf(a*.8f);break;}
 case Phone:if(s.seed%3==0){reach(k,1,{.045f,1.525f,.135f},.8f,-.1f,.9f);k.cock=.10f;k.nod=.04f;if(s.seed&8)reach(k,0,{.165f,1.17f,-.04f},.6f,.6f,.5f);}else{reach(k,1,{.265f,1.235f,.035f},.30f,-1.15f,.9f);if(s.seed&8)reach(k,0,{.255f,1.225f,.050f},.35f,-.8f,.7f);k.nod=.40f;k.yaw=0;k.lean=.03f;}break;
 case Look:if(s.post>=0&&s.job!=F::Civilian){k.lean=.18f;k.nod=.05f;for(int i=0;i<2;i++)reach(k,i,{.33f,1.12f,.03f},.7f,.7f);}else{idle(k,s.seed,t,busy_);k.nod=-.10f;}break;
 case Clip:reach(k,0,{.24f,1.13f,.070f},.35f,-1.2f,.9f);reach(k,1,{.30f+.012f*q,1.21f,-.055f+.02f*w},.5f,.9f,.9f);k.nod=w>-.3f?.30f:-.02f;k.yaw*=w>-.3f?.1f:1;break;
 case Guard:for(int i=0;i<2;i++){reach(k,i,{-.130f,1.000f,.075f},.45f,-.6f,.6f);k.splay[i]=.06f;}k.yaw=.45f*sinf(a*.3f);k.nod=0;break;
 case Sweep:{k.lean=.18f;k.twist=.28f*w;k.nod=.22f;reach(k,1,{.24f+.05f*w,1.02f,.06f},.5f,-.2f,1.1f);reach(k,0,{.20f+.05f*w,1.27f,-.06f},.5f,-.2f,1.1f);break;}
 case Film:reach(k,1,{.36f,1.52f,.005f},.55f,-.1f,.8f);reach(k,0,{.355f,1.51f,.045f},.55f,-.1f,.7f);k.yaw=0;k.nod=-.02f;break;
 case Point:reach(k,1,{.44f,1.50f+.02f*w,.17f},.3f,.5f,.1f);reach(k,0,{.085f,1.50f,.045f},.6f,.4f,.3f);k.yaw=.2f*w;break;
 case Hold:for(int i=0;i<2;i++){reach(k,i,{.30f+.06f*w*(i?1.f:-1.f),1.30f,.34f},.7f,1.0f,.05f);k.splay[i]=.07f;}k.yaw=.6f*sinf(a*.6f);break;
 case Spray:leg(k,0,.32f,ankleHigh,.80f,0);leg(k,1,-.26f,ankleHigh+.02f,.80f,-.20f,.20f);k.sink=hipHigh-.80f;k.lean=.16f;reach(k,1,{.24f,1.04f,.10f},.5f,.1f,1.1f);reach(k,0,{.44f,1.13f,-.02f},.35f,.1f,1.1f);k.yaw=0;break;
 case Wait:idle(k,s.seed,t,busy_);if(s.look.kit&bit(F::Cup)){const float u=ramp(.6f,.95f,sinf(a*.4f));reach(k,1,V{.23f,1.17f,.09f}*(1-u)+V{.165f,1.47f,.050f}*u,.4f,.05f,.9f);}break;
 default:if(s.post<0)idle(k,s.seed,t,busy_);break;}
 return k;
}
// Anything held closes the hand round it.
static void grip(F::Stance& k,const F::Look& l,float pace){
 using namespace F;const uint64_t right=bit(F::Phone)|bit(F::Cup)|bit(Broom)|bit(Hose),left=bit(F::Clip)|bit(F::Shopping)|bit(MedBag);
 if(l.kit&right)k.curl[1]=mx(k.curl[1],l.kit&bit(F::Phone)?.85f:1.0f);if(l.kit&left)k.curl[0]=mx(k.curl[0],1.35f);
 if(pace>.1f&&l.kit&(bit(F::Shopping)|bit(MedBag))){k.arm[0]*=.25f;k.bend[0]=.10f+.5f*(k.bend[0]>1);k.wide[0]=.17f;k.cross[0]=0;k.palm[0]=.1f;}
}
static void draw(){
 if(!placeN&&!count&&simTick<2)manage();const float t=Actors::clockTime,mixing=clamp(Phys::blend,0,1);
 for(int i=0;i<count;i++){
  Soul& s=souls[i];if(s.part==99)continue;V p=s.was+(s.p-s.was)*mixing,d=p+V{0,.9f,0}-camera.eye;const float dist=dot(d,d);if(dist>150*150||!inView(d,1.6f,dist)||dist<.30f*.30f)continue;
  if(user.mode!=2&&s.state!=Down&&flat2(p-camera.eye)<.40f*.40f&&ab(p.y+1.6f-camera.eye.y)<.6f)continue;
  F::Stance k;V up={0,1,0},f=s.f;U now=1+s.state*64u+s.pose;const float since=(simTick-s.since)/60.f;
  if(s.state==Down||s.state==Rise){
   // Knees give, the arms go out, and they land on their back or side; up again
   // by way of sitting and a crouch.
   const float left=1-s.tilt,fallen_=s.state==Down?1-left*left:s.tilt*s.tilt*(3-2*s.tilt),a=1.5708f*fallen_,c=cosf(a),n=sinf(a);const int side=int(s.seed%3)-1;up={-f.x*n,c,-f.z*n};p+=s.f*(.55f*n+(s.carried?.30f:0))+V{0,.115f*n+(s.carried?.07f:0),0};f={s.f.x*c,n,s.f.z*c};
   F::Stance lie;lie.yaw=.7f*side;lie.lids=s.hurt?1.f:0.f;lie.nod=-.05f;for(int j=0;j<2;j++){lie.arm[j]=.05f+.12f*((s.seed>>j)&3);lie.wide[j]=.30f+.22f*((s.seed>>(j*2+3))&3);lie.bend[j]=.25f+.35f*((s.seed>>(j*2+7))&3);lie.cross[j]=-.3f;lie.palm[j]=-.6f;lie.splay[j]=.09f+.05f*((s.seed>>(j+11))&1);lie.out[j]=.5f;lie.foot[j]=-.45f;lie.curl[j]=.6f;}const int bent=s.seed&1;lie.thigh[bent]=.45f;lie.knee[bent]=.95f;lie.splay[bent]=.28f;lie.foot[bent]=-.3f;
   F::Stance fold;const float hip=.52f;for(int j=0;j<2;j++){F::leg(fold,j,.16f+.10f*j,F::ankleHigh,hip,0);fold.splay[j]=.12f;if(s.state==Down){F::reach(fold,j,{.34f,1.38f+.06f*sinf(t*9+j*2),.32f},.9f,.6f,.2f);}else F::reach(fold,j,j?V{-.20f,1.00f,.26f}:V{.24f,1.02f,.14f},.7f,1.2f,.1f);}fold.sink=F::hipHigh-hip;fold.lean=s.state==Down?.10f:.55f;fold.nod=s.state==Down?.25f:.15f;
   const F::Stance up_=F::stand(t,s.seed);const float m=s.tilt;k=m<.5f?F::mix(up_,fold,F::ramp(0,.5f,m)):F::mix(fold,lie,F::ramp(.5f,1,m));now=2;
  }else if(s.state==Fall){for(int j=0;j<2;j++){const float u=t*9+j*3.14f;F::leg(k,j,.12f+.18f*sinf(u),.20f+.10f*cosf(u),.88f,-.4f);F::reach(k,j,{.22f+.12f*sinf(t*11+j*2.6f),1.52f+.12f*cosf(t*11+j*2.6f),.40f},1.0f,.8f,.05f);}k.lean=.12f;k.nod=.35f;k.sink=0;}
  else if(s.state==Cower){const float shake=.010f*sinf(t*23+s.seed);for(int j=0;j<2;j++){F::leg(k,j,j?.10f:.24f,F::ankleHigh+(j?.045f:0),.36f,j?-.55f:0,j?.55f:0);k.splay[j]=.10f;F::reach(k,j,{.045f+shake,1.660f,.085f},.35f,.3f,.55f);}k.sink=F::hipHigh-.36f;k.lean=.72f+shake;k.nod=.45f;k.shrug[0]=k.shrug[1]=.25f;k.lids=sinf(t*.9f+s.seed)>-.2f?1.f:0.f;}
  else if(s.state==Startled){k=F::stand(t,s.seed);const float u=F::ramp(0,.16f,since);F::Stance g=k;for(int j=0;j<2;j++){F::leg(g,j,j?-.10f:.12f,F::ankleHigh,.80f,0);F::reach(g,j,{.25f,1.36f,.14f},.55f,.7f,.15f);}g.sink=F::hipHigh-.80f;g.lean=-.06f;g.nod=.05f;g.shrug[0]=g.shrug[1]=.28f;g.yaw=0;k=F::mix(k,g,u);}
  else if(s.state==Surrender){k=F::stand(t,s.seed);for(int j=0;j<2;j++)F::reach(k,j,{.10f+.008f*sinf(t*13+j),1.66f,.27f},1.2f,1.4f,.05f);k.yaw=0;k.shrug[0]=k.shrug[1]=.15f;}
  else if(s.pace>.1f){k=F::walk(s.stride,s.pace/s.look.tall,s.job==F::Child?1.25f:.85f+.3f*(s.seed%7)/7,s.seed,s.look.woman>.5f);now=1;
   if(s.state==Flee){if(s.seed%4==0)for(int j=0;j<2;j++){F::Stance g=k;F::reach(g,j,{.03f,1.68f,.095f},.6f,.3f,.5f);k=F::mix(k,g,.85f);}if((simTick+s.seed)%150<30)k.yaw=1.05f*(s.seed&1?1:-1)*sinf(((simTick+s.seed)%150)*.1047f);}
   if(s.look.kit&F::bit(F::Phone)){F::reach(k,1,{.265f,1.235f,.035f},.30f,-1.15f,.9f);k.nod=.34f;}else if(s.look.kit&F::bit(F::Hose)&&s.pace>.1f)F::reach(k,1,{.22f,1.08f,.10f},.5f,.1f,1.1f);
   if(s.state==Stroll){const float g=t*.21f+s.seed%31,glance=sinf(g)+.45f*sinf(g*2.7f+1);k.yaw+=.45f*F::ramp(.5f,1.1f,ab(glance))*(glance<0?-1:1);}}
  else if(s.state==AtPost&&s.pose==Play){const float pace=2.4f,a=t*pace/.95f+s.seed%7;p+=V{cosf(a),0,-sinf(a)}*.95f;f={-sinf(a),0,-cosf(a)};k=F::walk(t*pace/s.look.tall*F::perMetre(pace/s.look.tall)+s.seed%5,pace/s.look.tall,1.25f,s.seed);now=1;}
  else k=act(s,t);
  grip(k,s.look,s.pace);
  if(s.unit&&Emergency::holding(s))for(int j=0;j<2;j++){k.arm[j]=s.part==5?.10f:-.10f;k.bend[j]=.06f;k.wide[j]=.13f;k.cross[j]=0;k.curl[j]=1.3f;}
  if((U(simTick)+s.seed*7u)%(170u+s.seed%130u)<8u)k.lids=1;
  if(s.state==AtPost&&s.pose==Swing){const float a=.62f*sinf(t*2.2f+s.seed%53);const V hang=p+V{0,2.3f,0};up=norm(V{-f.x*sinf(a),cosf(a),-f.z*sinf(a)});p=hang-up*2.3f;f=norm(cross(cross(up,s.f),up));}
  // From one thing to the next in a third of a second; once there, nothing lags.
  const float dt=t-s.drawn;s.drawn=t;if(dt<0||dt>.25f){s.fade=1;s.doing=now;}
  if(s.doing!=now){s.from=s.now;s.fade=0;s.doing=now;}s.fade=mn(1,s.fade+clamp(dt,0,.25f)*(s.state==Startled||s.state==Down||s.state==Flee?6.f:3.2f));
  s.now=s.fade<1?F::mix(s.from,k,F::ramp(0,1,s.fade)):k;
  F::add(p,f,up,s.look,s.now,s.open);++Actors::people;
  if(dist<90*90)Render::GPU::Settle::mover(i,p+up*.93f,{.55f,.92f,.55f},f);
 }
 Emergency::draw();Fares::draw();
}
}
