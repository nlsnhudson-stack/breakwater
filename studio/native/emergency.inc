// The police, the fire brigade and the ambulance service. Something goes off;
// they drive there in real vehicles with their lights and sirens on, stand
// them across the road, tape it off, put the water on, look after whoever is
// down, and go home. Each part is kept simple enough to add to: a new job is
// one more case in work(), a new vehicle one more line in `sent`. None of it is
// saved or replayed. How the vehicles drive is in emergency_traffic.inc.
namespace SoundScene {static void offer(int id,int type,V p,V v,float p1,float p2,float loud,float reach);}
namespace Emergency {
namespace T=WorldTraffic;namespace C=Crowd;namespace F=Figures;using C::Soul;
enum Part:B {Patrol,Layer,Nozzle,Pump,Leader,Medic,Bearer,Mate,Reporter,Filmer,Suspect,Gone=99};
struct Call {V post[2];bool on,taped[2],closing;B kind; /* 1 only an ambulance, 2 a stolen car with the police behind it */ int incident,lane[2],due,came;float stop[2];U born,quiet;V p,centre,stand,face;};static Call calls[T::callsMost];
struct Prop {V p,v;float yaw,tilt,spin;B kind,line,call;bool set,down;U since;};static Prop props[64];static int propN;
static int answered,arrived,loaded,left_,lost,onAir; // for the checks
static V rightOf(V f){return {-f.z,0,f.x};}
static void clearRescue();static void reset(){News::reset();memset((void*)calls,0,sizeof calls);propN=0;memset((void*)T::units,0,sizeof T::units);clearRescue();T::cordonN=0;if(T::shutLane)memset(T::shutLane,0,World::head.lanes);}
static Actors::State* carOf(const T::Unit& u){const int s=u.stage?T::flow[u.flow].slot:-1;return s>=0?Actors::states+Actors::nRoad+s:nullptr;}
static bool following(const Soul& s){return (s.carried&&s.part!=Gone)||(s.task>=5&&s.task<=9)||(s.unit&&s.part==Mate&&s.near);}
static bool holding(const Soul& s){return (s.part==Bearer||s.part==Mate)&&s.near&&s.pose==C::Stand;}
static bool lights(const T::Unit& u){return u.design!=Cars06::Van&&u.design!=Cars06::Sports&&(u.stage==T::Driving||u.stage==T::Turning||u.stage==T::Standing||(u.stage==T::Homeward&&(u.loaded||simTick-u.since<200)));}
// ---- Who is sent -------------------------------------------------------------
struct Sent {B design,side;float back;U after;bool big;};
// The far side first, then in the order they have to pass each other.
static constexpr Sent sent[]={{Cars06::Police,1,15,150,false},{Cars06::FireEngine,0,9,260,false},{Cars06::Ambulance,0,20,420,false},{Cars06::FireEngine,1,27,520,true},{Cars06::Police,0,32,900,false},{Cars06::Van,0,43,60*62,false}};
constexpr int sentN=int(sizeof sent/sizeof *sent);
static constexpr Sent stolen[]={{Cars06::Sports,0,0,0,false},{Cars06::Police,0,9,0,false},{Cars06::Police,1,10,600,false}};
static int opposite(V at,V f,int but,float reach,float& t_){
 int lane=-1;float near=reach*reach;
 for(U i=0;i<World::head.lanes;i++){auto& l=World::lanes[i];if(l.junction>=0||l.length<14||int(i)==but)continue;const V a=streetOrigin+World::points[l.first];if(C::flat2(a-at)>(l.length+12)*(l.length+12))continue;
  for(float t=1;t<l.length;t+=2){const V q=T::spotAt(int(i),t);const float d=C::flat2(q-at);if(d<near&&ab(q.y-at.y)<2&&dot(T::sample(int(i),t).f,f)<-.7f){near=d;lane=int(i);t_=t;}}}
 return lane;
}
static bool works(int slot){auto& d=Actors::dents[Actors::nRoad+slot];return !(d.disabled||d.missing||d.drop>0||d.fire>0);}
static const Flight::State* wreckNear(V p,float reach,bool landed);
static bool place(Call& c,float reach=95){
 // The road it happened on, or beside, and the lane coming the other way.
 float best=reach*reach;c.lane[0]=c.lane[1]=-1;V at={},f={};
 for(U i=0;i<World::head.lanes;i++){auto& l=World::lanes[i];if(l.junction>=0||l.length<26||l.speed<6.5f)continue;
  const V a=streetOrigin+World::points[l.first],b=streetOrigin+World::points[l.first+l.count-1];const float r=l.length*.5f+mx(70.f,reach);if(C::flat2((a+b)*.5f-c.p)>r*r)continue;
  for(float t=2;t<l.length;t+=3){const V q=T::spotAt(int(i),t);const float d=C::flat2(q-c.p);if(d<best&&q.y-c.p.y<7&&q.y-c.p.y>-90){best=d;c.lane[0]=int(i);c.stop[0]=t;at=q;}}}
 if(c.lane[0]<0)return false;f=T::sample(c.lane[0],c.stop[0]).f;c.centre=at;if(c.p.y>at.y+4)c.p.y=at.y;c.lane[1]=opposite(at,f,c.lane[0],11,c.stop[1]);
 if(c.lane[1]>=0)c.centre=(at+T::spotAt(c.lane[1],c.stop[1]))*.5f;return true;
}
static float stopFor(const Call& c,const Sent& s){
 // On a short road they stand closer together.
 const float l=World::lanes[c.lane[s.side]].length,at=mn(c.stop[s.side],l-3),room=mx(6.f,at-7);const float most=s.side?15.f:32.f;return mx(5.f,at-s.back*mn(1,room/most));
}
static bool send(int k,int which,const Sent* list=sent,int behind=-1){
 auto& c=calls[k];const auto& s=list[which];if(c.lane[s.side]<0||!Cars06::known[s.design])return true;
 T::Unit* u=nullptr;for(auto& q:T::units)if(!q.stage){u=&q;break;}if(!u)return false;
 float*& left=T::roadLeft[k][s.side];const float stop=stopFor(c,s);
 int lane=-1;float at=0,best=1e9f;
 for(U i=0;i<World::head.lanes;i++){auto& l=World::lanes[i];if(l.junction>=0||l.length<30||l.speed<5||left[i]>640||T::shutLane[i])continue;
  for(float t=list==stolen?38:9;t<l.length-9;t+=17){float d=left[i]+l.length-t+stop;if(int(i)==c.lane[s.side]){d=stop-t;if(d<0)continue;}if(d<150||d>640)continue;const V p=T::spotAt(int(i),t);const float eye=C::away(p);if(eye<115||(C::seen(p)&&eye<260))continue;
   const float w=ab(d-250)+70*C::rnd(i*31u+simTick);if(w>=best)continue;bool taken=false;for(int f=0;f<T::flows&&!taken;f++)taken=T::flow[f].lane>=0&&C::flat2(T::flow[f].p-p)<13*13;if(!taken){best=w;lane=int(i);at=t;}}}
 // Close behind the one they are after.
 if(behind>=0){auto& o=T::flow[behind];if(o.lane<0||o.slot>=0||o.t<30)return false;lane=o.lane;at=o.t-23;}
 if(lane<0)return false;
 // Whoever is farthest away lends their place in the traffic.
 int f=-1;float far=450*450;for(int i=0;i<T::flows;i++){auto& g=T::flow[i];if(g.slot>=0||g.lane<0||T::unitOf(i))continue;const float q=T::worth(g.p,false);if(q>far){far=q;f=i;}}
 if(f<0)return false;
 auto& g=T::flow[f];*u={};u->flow=f;u->scene=k;u->side=s.side;u->lane=c.lane[s.side];u->stop=stop;u->design=s.design;u->was=g.design;u->paint=g.paint;u->stage=T::Driving;u->since=simTick;
 u->out=s.design==Cars06::Police?1.5f:s.design==Cars06::FireEngine?.7f:-.1f;u->yaw=s.design==Cars06::Police?1.0f:s.design==Cars06::FireEngine?.22f:0;
 g.design=s.design;g.paint=s.design==Cars06::Van?0xf0f1ef:0;g.t=at;g.speed=13;g.given=0;g.wait=0;T::enter(f,lane);g.p=T::spotAt(lane,at);g.way=B(T::turning(f,lane,0));++answered;++c.came;return true;
}
static void release(T::Unit& u){auto& g=T::flow[u.flow];if(g.slot<0){g.design=u.was;g.paint=u.paint;}u.stage=T::OffDuty;}
// ---- The crews ---------------------------------------------------------------
static Soul* find(U key){if(key)for(int i=0;i<C::count;i++)if(C::souls[i].key==key)return C::souls+i;return nullptr;}
static V doorOf(const Actors::State& a,int n){auto& s=Coach::Street::plan(Cars06::merseyFirst+int(&a-Actors::states)-Actors::nRoad);const V f=a.dir,r=rightOf(f);return a.p+r*((n&1?1.f:-1.f)*(s.w+.55f))+f*(s.l*.35f-1.0f*(n/2));}
static void crew(T::Unit& u,int id){
 auto* a=carOf(u);if(!a)return;auto& c=calls[u.scene];static constexpr B police[]={Patrol,Layer},fire[]={Nozzle,Nozzle,Pump,Leader},medic[]={Medic,Medic},press[]={Reporter,Filmer};const bool news=u.design==Cars06::Van;
 const bool cop=u.design==Cars06::Police,red=u.design==Cars06::FireEngine;const B* part=cop?police:red?fire:news?press:medic;static constexpr B driver[]={Suspect};const bool thief=u.design==Cars06::Sports;if(thief)part=driver;const int n=red?4:thief?1:2;const U crewJob=cop?F::Police:red?F::Fire:news||thief?F::Civilian:F::Medic;
 for(int k=0;k<n;k++)for(int j=0;j<4;j++){const U job=news&&!k?U(F::Smartly):crewJob;V p=doorOf(*a,(k+j)%4);p.y=C::under(p+V{0,.3f,0},1.2f);if(p.y<-900||!C::body(p))continue;
  Soul* s=C::born(p,a->dir,Phys::mix(U(id)*77u+U(k)*13u+u.since)|1u,job);if(!s)return;s->state=C::Attend;s->unit=B(id+1);s->part=part[k];s->turnNo=B(k);s->incident=c.incident;s->threat=c.p;s->goal=p;s->speed=(k?2.6f:3.3f)+.5f*C::rnd(s->seed);s->until=simTick+60*400;if(news){s->look.kit&=~(F::bit(F::Bag)|F::bit(F::Rucksack));C::carry(*s);}++u.crew;break;}
}
// ---- Cones and tape ----------------------------------------------------------
static void layout(Call& c,int k,int side,const T::Unit& u){
 // Posts with tape from wall to wall, and cones on the way up to them.
 // Held up in the queue, they walk on ahead and close it nearer to.
 const auto* car=carOf(u);const bool afar=car&&C::flat2(car->p-c.p)>58*58&&c.lane[side]>=0;const float t=afar?c.stop[side]-19:u.stop-5.2f;const T::At at=T::sample(afar?c.lane[side]:u.lane,mx(1.f,t));const V f=C::level(at.f),r=rightOf(f);const float mid=c.lane[1]>=0?1.6f:0;const float back=mn(0,t-1);
 auto put=[&](V p,int kind,float yaw){if(propN>=64)return;const float y=C::under(p+V{0,.4f,0},1.6f);if(y<-900)return;p.y=y;if(overlap(p+V{0,.62f,0},{.13f,.42f,.13f}))return;props[propN++]={p,{},yaw,0,0,B(kind),B(side),B(k),false,false,0};};
 const V base=at.p+f*back;for(int i=-2;i<=2;i++)put(base+r*(mid+i*1.7f),0,C::rnd(U(i)+9)*6);
 for(int i=0;i<3;i++)put(base-f*(2.2f+2.1f*i)+r*(mid+2.4f-1.9f*i),0,C::rnd(U(i)+simTick)*6);
 if(T::cordonN<8)T::cordons[T::cordonN++]={base+r*mid-f*(c.taped[side]?0.f:1.f),f,4.6f,k};c.taped[side]=true;c.post[side]=base;
}
static Prop* nextProp(int k,int side,V from){Prop* best=nullptr;float d=1e9f;for(int i=0;i<propN;i++){auto& q=props[i];if(q.call!=k||q.line!=side||q.set||q.down)continue;const float l=C::flat2(q.p-from);if(l<d){d=l;best=&q;}}return best;}
static void knock(Prop& q,V v){if(q.down)return;q.down=true;q.v=v+V{0,1.6f+.10f*len(v),0};q.spin=(C::rnd(simTick+U(&q-props))-.5f)*9;}
static void moveProps(){
 for(int i=0;i<propN;){auto& q=props[i];
  if(!calls[q.call].on&&(C::away(q.p)>70||!C::seen(q.p))){props[i]=props[--propN];continue;}
  if(!q.set){if(!calls[q.call].on)props[i]=props[--propN];else ++i;continue;}
  if(!q.down)for(int k=0;k<1+int(split);k++){auto& who=k?guest:user;V d=q.p-who.eye;if(who.mode==2){auto& s=Coach::Street::plan(Road::spec(k?motorChoice:motorChoice).mesh);const V f=forward(who.yaw),r=rightOf(f);if(ab(d.y)<2.4f&&ab(dot(d,f))<s.l+.2f&&ab(dot(d,r))<s.w+.16f)knock(q,f*(who.v*.75f)+r*(dot(d,r)*1.5f));}else if(who.mode==1&&C::flat2(d)<.34f*.34f&&ab(d.y)<2)knock(q,C::level(d)*1.6f);}
  if(!q.down&&(simTick+i)%3==0)for(int j=0;j<Actors::streetCars&&!q.down;j++){auto& a=Actors::states[Actors::nRoad+j];if(a.hidden||ab(a.speed)+ab(a.cruise)<.6f||C::flat2(a.p-q.p)>64)continue;auto& s=Coach::Street::plan(Cars06::merseyFirst+j);const V d=q.p-a.p;if(ab(dot(d,a.dir))<s.l&&ab(dot(d,rightOf(a.dir)))<s.w+.1f)knock(q,a.dir*(a.speed*.7f));}
  if(q.down&&(len(q.v)>.05f||q.tilt<1.5f)){q.v.y-=9.81f/60;V p=q.p+q.v*(1.f/60);const float y=groundY(p+V{0,.4f,0},.5f+mx(0,-q.v.y/30));if(y>-900&&p.y<=y){p.y=y;q.v.y=q.v.y<-1.5f?-.25f*q.v.y:0;q.v.x*=.93f;q.v.z*=.93f;q.spin*=.9f;}if(p.y<-60){props[i]=props[--propN];continue;}q.p=p;q.tilt=mn(1.53f,q.tilt+.07f);q.yaw+=q.spin/60;}
  ++i;}
}
void blast(V p,float r){for(int i=0;i<propN;i++){auto& q=props[i];const V d=q.p-p;const float l=len(d);if(q.set&&l<r*2.2f+1){q.down=false;knock(q,d*(5.f/mx(.6f,l)));}}}
static bool withinTape(V p,float by);static bool inside(V p){return withinTape(p,0);}
static V middle(V p){V at=p;float best=1e9f;for(auto& c:calls)if(c.on){const float d=C::flat2(p-c.p);if(d<best){best=d;at=c.p;}}return at;}
// ---- Water -------------------------------------------------------------------
static bool target(const Call& c,V from,V& at){
 float best=19*19;bool any=false;auto offer=[&](V p){const float d=C::flat2(p-from);if(C::flat2(p-c.p)<30*30&&d<best){best=d;at=p;any=true;}};
 for(int i=0;i<Fire06::nCells;i++)if(Fire06::cells[i].row>=0&&Fire06::cells[i].row<nbox)offer(boxes[Fire06::cells[i].row].p);
 for(int j=0;j<Actors::streetCars;j++){auto& a=Actors::states[Actors::nRoad+j];if(!a.hidden&&Actors::dents[Actors::nRoad+j].fire>0)offer(a.p+a.dir*1.2f+V{0,.6f,0});}
 V wreck;if(News::burning(c.p,34,wreck))offer(wreck);return any;
}
static void douse(V at){News::douse(at);
 for(int i=0;i<Fire06::nCells;i++){auto& q=Fire06::cells[i];if(q.row>=0&&q.row<nbox&&len(boxes[q.row].p-at)<3.2f){q.heat=mx(0,q.heat-.02f);q.fuel-=.03f;}}
 for(int j=0;j<Actors::streetCars;j++){auto& a=Actors::states[Actors::nRoad+j];auto& d=Actors::dents[Actors::nRoad+j];if(!a.hidden&&d.fire>0&&len(a.p-at)<4)d.fire=mx(0,d.fire-.0028f);}
}
// ---- What each of them does --------------------------------------------------
static bool go(Soul& s,V to,float reach,float speed){
 V d=to-s.p;d.y=0;if(C::flat2(d)<reach*reach&&ab(to.y-s.p.y)<2.2f){s.pace=0;s.trail=0;C::footing(s);return true;}
 // As near as anybody can get to it is near enough, once they have been there.
 if(s.barredFrom&&!s.trail&&!s.ask&&C::flat2(s.aim_-to)<4&&simTick-s.barredFrom<60*25){s.pace=0;C::footing(s);return true;}
 if(!C::steer(s,C::Paths::along(s,to),speed,&to)&&s.stuck&&++s.held>600){s.held=0;s.pace=0;C::footing(s);return true;}if(!s.stuck)s.held=0;C::footing(s);return false;
}
static void stand(Soul& s,B pose,V towards){s.pace=0;const V d=C::level(towards-s.p);s.f=C::level(s.f+(d-s.f)*.12f);if(s.pose!=pose){s.pose=C::Pose(pose);C::carry(s);}C::footing(s);}
#include "tape.inc"
#include "rescue.inc"
// The reporter with the wreck behind, and whoever holds the camera a few steps back.
static void report(Soul& s,Call& c,int k,const Actors::State& a){
 if(c.stand.x==0&&c.stand.z==0){auto& r=ring[k];int best=-1;float near=1e9f;if(r.known&&(r.laid||simTick-c.born>60*100))for(int i=0;i<r.n;i++){auto& q=r.at[i];if(!q.ok||!q.set||q.down)continue;const V at=q.p+q.way*2.3f,far=q.p+q.way*5.2f;const float d=C::flat2(at-a.p);if(d<near&&C::body(V{at.x,C::under(at,1.2f),at.z})&&C::body(V{far.x,C::under(far,1.2f),far.z})){near=d;best=i;}}
  if(best>=0){c.stand=r.at[best].p+r.at[best].way*2.3f;c.face=r.at[best].way;}else if(simTick-c.born>60*150){c.face=C::level(a.p-c.p);c.stand=a.p+rightOf(a.dir)*2.6f;}
  else{const V at=doorOf(a,s.part==Reporter?1:3);if(go(s,at,.8f,1.4f))stand(s,C::Stand,c.p);return;}c.stand.y=C::under(c.stand,1.5f);}
 const bool talks=s.part==Reporter;const V at=c.stand+(talks?V{}:c.face*2.7f);if(!go(s,at,.45f,1.5f)){if(s.pose!=C::Stand){s.pose=C::Stand;C::carry(s);}return;}
 // Now and then the camera leaves the reporter for what goes on behind.
 const bool past=(simTick/60+s.unit*7)%34>25;stand(s,talks?(past?C::Look:C::Report):C::Shoot,talks?(past?c.p:c.stand+c.face*6.f):past?c.p+rightOf(c.face)*5.f:c.stand);if(talks)++onAir;
}
// The driver of a stolen car gives up; one officer covers them, the other walks them to the police car.
static bool arrest(Soul& s,Call& c,T::Unit& u,const Actors::State& a){
 const U age=simTick-s.since;if(s.part==Suspect){if(!s.beat){s.beat=1;s.since=simTick;}
  if(s.beat==1){const V out=C::level(s.p-a.p);V to=a.p+out*3.1f;if(age<60*4&&C::flat2(to-s.p)>.5f)go(s,to,.5f,1.5f);else{s.pace=0;C::footing(s);}return true;}
  if(s.beat==3&&go(s,s.goal,.9f,1.15f)){s.part=Gone;c.closing=true;}return true;}
 if(s.part!=Patrol&&s.part!=Layer)return false;
 Soul* who=nullptr;for(int i=0;i<C::count;i++)if(C::souls[i].unit&&C::souls[i].part==Suspect&&T::units[C::souls[i].unit-1].scene==u.scene)who=C::souls+i;
 if(!who){if(simTick-c.born>60*25)stand(s,(simTick/420+s.seed)%3?C::Guard:C::Report==s.pose?C::Guard:C::Hold,c.p);else stand(s,C::Look,c.p);return true;}
 const V away_=C::level(s.p-who->p),r=rightOf(away_);const bool lead=s.part==Patrol&&u.side==0;
 if(who->beat<2){if(go(s,who->p+away_*(lead?1.15f:3.4f)+r*(s.turnNo?.9f:-.2f),.7f,s.speed)){stand(s,lead?C::Hold:C::Point,who->p);if(lead&&++s.held_>60*4){who->beat=3;who->goal=doorOf(a,2);who->trail=0;who->since=simTick;s.held_=0;}}return true;}
 if(lead){const V at=who->p-who->f*.5f+rightOf(who->f)*.62f;if(go(s,at,.25f,1.9f))stand(s,C::Stand,who->p+who->f*3.f);}else if(go(s,who->p+away_*3.4f,.9f,1.4f))stand(s,C::Guard,who->p);return true;
}
static void work(Soul& s){
 auto& u=T::units[s.unit-1];auto& c=calls[u.scene];auto* a=carOf(u);
 // The vehicle has gone, or been taken: they walk off.
 if(!a||u.stage<T::Turning||!works(T::flow[u.flow].slot)){if(simTick-s.since>240){s.unit=0;s.state=C::Leave;s.since=simTick;s.threat=c.p;s.speed=1.4f;s.pose=C::Stand;C::carry(s);return;}stand(s,C::Look,c.p);return;}
 if(c.closing&&s.part!=Bearer&&s.part!=Mate){
  if(s.pose!=C::Stand){s.pose=C::Stand;C::carry(s);}
  if(s.part==Layer)if(Prop* q=nullptr;propN)for(int i=0;i<propN;i++)if(props[i].call==u.scene&&props[i].line==u.side&&props[i].set&&(!q||C::flat2(props[i].p-s.p)<C::flat2(q->p-s.p)))q=props+i,s.goal=q->p;
  if(s.part==Layer)for(int i=0;i<propN;i++)if(props[i].call==u.scene&&props[i].line==u.side&&props[i].set){if(go(s,s.goal,.9f,2.4f)){for(int j=0;j<propN;j++)if(len(props[j].p-s.goal)<.05f){props[j]=props[--propN];break;}}return;}
  if(go(s,doorOf(*a,s.turnNo),.8f,s.part==Layer?2.4f:1.7f)||C::flat2(s.p-a->p)<1){++u.aboard;s.part=Gone;}return;}
 if(c.kind==2&&arrest(s,c,u,*a))return;
 switch(s.part){
 case Patrol:case Layer:police(s,c,u.scene);return;
 case Reporter:case Filmer:report(s,c,u.scene,*a);return;
 case Gone:if(c.taped[u.side]&&C::flat2(a->p-c.post[u.side])>30*30){const V out=C::level(c.post[u.side]-c.p);if(go(s,c.post[u.side]+out*1.8f+rightOf(out)*1.2f,.8f,s.speed))stand(s,(simTick/420+s.seed)%3?C::Hold:C::Guard,s.p+out*9);return;}
 {const V f=rightOf(a->dir)*(dot(rightOf(a->dir),T::sample(u.lane,u.stop).f)>0?-1.f:1.f);const V at=a->p+f*3.2f;if(go(s,at,.7f,s.speed))stand(s,(simTick/420+s.seed)%3?C::Hold:C::Guard,s.p+f*9);return;}
 case Gone-1:if(Prop* q=nextProp(u.scene,u.side,s.p)){if(go(s,q->p,.75f,2.6f)){q->set=true;q->since=simTick;}if(s.pose!=C::Stand){s.pose=C::Stand;C::carry(s);}}
  else{const V out=C::level(a->p-c.p),from=c.taped[u.side]&&C::flat2(a->p-c.post[u.side])>30*30?c.post[u.side]:a->p;if(go(s,from+rightOf(out)*4.4f+out*2.2f,1.f,1.5f))stand(s,C::Guard,s.p+out*8);}return;
 case Pump:case Leader:case Nozzle:{V at=c.p+V{0,.3f,0};const bool burning=target(c,s.p,at)&&s.part==Nozzle;
  // Water is for what burns. The rest of the time there are people to be got out.
  if(s.task||!burning){if(s.look.kit&F::bit(F::Hose)||(s.pose!=C::Stand&&s.task)){s.pose=C::Stand;C::carry(s);}s.water=0;if(!firefighter(s,c,u.scene,a))byTheWay(s,u.scene,c,a);return;}
  const V d=C::level(at-a->p);const float l=len(V{at.x-a->p.x,0,at.z-a->p.z}),in=clamp(l-7.5f,1.5f,660);const V spot=a->p+d*mn(in,mx(2.f,l-4.5f))+rightOf(d)*(s.turnNo?2.4f:-2.4f);
  if(!(s.look.kit&F::bit(F::Hose))){s.pose=C::Spray;C::carry(s);}
  if(C::flat2(s.goal-spot)>9)s.goal=spot;if(!go(s,s.goal,1.f,2.5f)){s.water=0;return;}stand(s,C::Spray,at);
  // On until nothing burns, and a good while longer to damp it down.
  if(burning){s.water=mn(1,s.water+.03f);s.jet=s.jet.x==0&&s.jet.z==0?at:s.jet+(at+V{sinf(simTick*.021f+s.turnNo*2)*1.1f,0,cosf(simTick*.017f+s.turnNo)*1.1f}-s.jet)*.04f;if(s.water>.8f)douse(at);}else s.water=mx(0,s.water-.03f);return;}
 case Medic:{
  Soul* hurt=find(s.patient);if(!hurt||hurt->state!=C::Down||hurt->carried){hurt=nullptr;s.patient=0;}
  s.scene=B(u.scene);
  // The worst first; those past helping after all the others.
  if(!hurt&&(simTick+s.seed)%20==0){float best=1e9f;for(int i=0;i<C::count;i++){auto& o=C::souls[i];if(o.state!=C::Down||(o.dead>1&&(u.loaded||!o.sheet))||simTick-o.since<90||o.carried||C::flat2(o.p-c.p)>46*46||ab(o.p.y-s.p.y)>2.5f)continue;bool other=false;for(int j=0;j<C::count;j++)other|=C::souls+j!=&s&&C::souls[j].patient==o.key;const float d=C::flat2(o.p-s.p)*(o.dead?1.f:.5f)+(o.dead>1?4e4f:o.dead?2e4f:o.bleed>=2?0:o.hurt?1500.f:4000.f);if(!other&&d<best){best=d;hurt=&o;}}if(hurt){s.patient=hurt->key;s.goal=hurt->p;}s.since=simTick;}
  if(!hurt){ // foil for those who sit and shiver
   if(Soul* cold=find(s.held_);cold&&cold->saved==3&&!cold->foil){if(go(s,cold->p+cold->f*.75f,.5f,1.9f)){stand(s,C::Serve,cold->p);if(++s.held>70){s.held=0;s.held_=0;handOut(*cold,rescue[u.scene]);}}return;}
   s.held_=0;for(int i=0;i<C::count&&(simTick+s.seed)%10==0;i++){auto& o=C::souls[i];if(o.saved!=3||o.foil||o.scene!=s.scene)continue;bool other=false;for(int j=0;j<C::count&&!other;j++)other=C::souls[j].held_==o.key;if(!other){s.held_=o.key;s.held=0;return;}}
   if(go(s,a->p-a->dir*4.6f+rightOf(a->dir)*(s.turnNo?.9f:-.9f),.8f,1.6f))stand(s,s.turnNo?C::Look:C::Clip,c.p);return;}
  if(simTick-s.since<60*60&&!s.near&&!go(s,hurt->p,1.05f,s.speed)&&C::flat2(hurt->p-s.p)>2.4f){if(s.pose!=C::Stand){s.pose=C::Stand;C::carry(s);}return;}
  if(!s.near){s.near=true;s.since=simTick;}stand(s,C::Kneel,hurt->p);if(simTick-s.since<(hurt->dead>1?20u:hurt->dead?60u*4:60u*8))return;
  // Bad enough for hospital: one takes each end. The rest get up again.
  Soul* mate=nullptr;for(int i=0;i<C::count;i++){auto& o=C::souls[i];if(&o!=&s&&o.unit==s.unit&&o.part==Medic&&o.state==C::Attend)mate=&o;}
  s.near=false;s.pose=C::Stand;C::carry(s);if(hurt->dead==1){ // nothing to be done: straightened out, and covered
   hurt->dead=2;hurt->sheet=1;if(hurt->doll){Dolls::drop(hurt->doll);hurt->doll=0;}hurt->loose=0;hurt->tilt=1;{const float y=C::under(hurt->p+V{0,.3f,0},1.4f);if(y>-900)hurt->p.y=y;hurt->was=hurt->p;}hurt->f=C::level(hurt->f+V{.001f,0,0});hurt->bleed=0;hurt->until=simTick+60*600;s.patient=0;}
  else if(hurt->hurt&&!u.loaded&&mate&&C::flat2(s.p-a->p)<130*130){hurt->carried=1;hurt->since=simTick;u.loaded=true;s.part=Bearer;s.since=simTick;mate->part=Mate;mate->patient=s.patient;mate->since=simTick;mate->near=false;mate->pose=C::Stand;C::carry(*mate);}
  else{C::bandaged(*hurt);if(hurt->dead){s.patient=0;return;}hurt->state=C::Rise;hurt->hurt=0;hurt->lame=0;hurt->since=simTick;hurt->saved=1;++C::healed;s.patient=0;}return;}
 case Bearer:{
  Soul* hurt=find(s.patient);Soul* mate=nullptr;for(int i=0;i<C::count;i++){auto& o=C::souls[i];if(o.unit==s.unit&&o.part==Mate&&o.state==C::Attend)mate=&o;}
  if(!hurt||hurt->state!=C::Down){s.part=Medic;s.patient=0;return;}s.look.kit&=~F::bit(F::MedBag);
  const V rear=a->p-a->dir*(Coach::Street::plan(Cars06::merseyFirst+int(a-Actors::states)-Actors::nRoad).l+.7f);
  if(!s.near){const V head=hurt->p+C::level(rear-hurt->p)*1.25f;const bool here=go(s,head,.7f,1.6f)||simTick-s.since>60*9;const bool both=!mate||mate->near||simTick-s.since>60*14;if(here)stand(s,C::Kneel,hurt->p);if(here&&both&&simTick-s.since>120){s.near=true;s.pose=C::Stand;C::carry(s);s.since=simTick;}return;}
  const bool there=go(s,rear,1.1f,C::flat2(rear-s.p)>30*30?1.9f:1.3f);s.look.kit&=~F::bit(F::MedBag);
  if(s.pace>.1f){s.lead=C::level(s.lead.x==0&&s.lead.z==0?s.f:s.lead+(s.f-s.lead)*.06f);}else if(s.lead.x==0&&s.lead.z==0)s.lead=s.f;
  const float up=mn(1,(simTick-s.since)/40.f);hurt->was=hurt->p;hurt->p=s.p-s.lead*1.18f;hurt->p.y=s.p.y+.80f*up*up*(3-2*up);hurt->f=s.lead;hurt->tilt=1;hurt->v={};hurt->since=simTick;
  if(mate){V q=s.p-s.lead*2.38f;const float y=C::under(q,.9f);q.y=y>-900?y:s.p.y;mate->was=mate->p;mate->p=q;mate->f=s.lead;mate->pace=s.pace;mate->stride=s.stride+2.6f;mate->pose=C::Stand;}
  if(there||simTick-s.since>60*100){hurt->part=Gone;hurt->carried=1;++loaded;if(++u.trips<6)u.loaded=false;s.part=Medic;s.patient=0;s.near=false;s.since=simTick;if(mate){mate->part=Medic;mate->patient=0;mate->near=false;mate->since=simTick;}}
  return;}
 case Mate:{Soul* lead=nullptr;for(int i=0;i<C::count;i++){auto& o=C::souls[i];if(o.unit==s.unit&&o.part==Bearer&&o.state==C::Attend)lead=&o;}if(!lead){s.part=Medic;s.patient=0;s.near=false;return;}
  s.look.kit&=~F::bit(F::MedBag);if(lead->near)return;Soul* hurt=find(s.patient);if(!hurt)return;const V away=C::level(hurt->p-a->p);if(go(s,hurt->p+away*1.2f,.7f,2.2f)||simTick-s.since>60*8){s.near=true;stand(s,C::Kneel,hurt->p);}return;}
 default:s.pace=0;return;}
}
// ---- From the call to going home ----------------------------------------------
static void drive(T::Unit& u,int id){
 auto& g=T::flow[u.flow];auto& c=calls[u.scene];auto* a=carOf(u);const float age=(simTick-u.since)/60.f;
 switch(u.stage){
 case T::Driving:{
  if(!a){if(g.lane<0||age>150){release(u);++lost;return;}if((simTick+id)%6==0&&C::away(g.p)<300)T::swap(false,u.flow,T::worth(g.p,false),true);
   if(g.lane==u.lane&&g.t>u.stop-3&&C::away(g.p)>330&&age>40){release(u);}return;}
  if(!a->committed){release(u);++lost;return;} // hit on the way
  u.still=a->speed<.3f?u.still+1:0;const bool here=int(a->light)==u.lane,road=a->light<World::head.lanes&&World::lanes[a->light].junction<0;
  // Something in the way: this will have to do.
  const float off=C::flat2(a->p-c.p);if(u.still==60&&opt("--map-rescue"))logline("RESCUE unit %d waits: %.0fm lane=%d/%d t=%.1f/%.1f why=%d/%d gap=%.1f pull=%.1f out=%.1f hold=%d",id,__builtin_sqrtf(off),int(a->light),u.lane,a->t,u.stop,T::why[g.slot].cause,T::why[g.slot].other,T::why[g.slot].gap,T::why[g.slot].pull,a->panic,int(a->hold>Actors::clockTime));
  if(!((here&&a->t>u.stop-1.7f)||(off<30*30&&u.still>(road?70u:150u))||(off<200*200&&u.still>60*7))){if(age>110||u.still>60*22){u.stage=T::Homeward;u.since=simTick;}return;}
  u.stage=T::Turning;u.since=simTick;u.lane=int(a->light);u.stop=a->t;const T::At at=T::sample(u.lane,mn(a->t+3.0f,World::lanes[u.lane].length));const V f=C::level(at.f),r=rightOf(f);u.from=a->p;u.dirFrom=a->dir;u.offset=a->panic;
  const float y=u.yaw;u.dirTo=norm(at.f*cosf(y)+r*sinf(y));u.to=at.p+r*(u.out);bool clear=T::roomFor(u.to,g.slot,Coach::Street::plan(Cars06::merseyFirst+g.slot).l*.55f)&&u.still<60;if(!clear){u.to=u.from;u.dirTo=u.dirFrom;}
  a->committed=false;a->speed=a->cruise=a->dwell=0;a->brake=true;a->moving=false;++arrived;return;}
 case T::Turning:{if(!a){release(u);return;}
  if(u.back){ // the way on is blocked: round in the road and off the way they came
   const float t=mn(1,age/4.2f),k=t*t*(3-2*t);const V f=C::level(u.dirFrom),r=rightOf(C::level(u.dirTo));const V was=a->p;a->p=u.from+(u.to-u.from)*k+f*(2.2f*sinf(3.1416f*t));const float turn=3.1416f*k;a->dir=norm(f*cosf(turn)-r*sinf(turn)+V{0,u.dirTo.y*k,0});a->stride+=len(a->p-was);a->check=.45f*sinf(3.1416f*t);a->speed=a->cruise=a->dwell=0;
   if(t>=1){a->check=0;a->panic=0;a->bay=T::choice(g.slot,u.lane,a->stride);a->light=U(u.lane);a->t=u.stop;a->hold=0;a->committed=a->moving=true;u.stage=T::Homeward;u.since=simTick;++left_;}return;}
 const float t=mn(1,age/1.5f),k=t*t*(3-2*t);const V was=a->p;a->p=u.from+(u.to-u.from)*k;a->dir=norm(u.dirFrom+(u.dirTo-u.dirFrom)*k);a->stride+=len(a->p-was);a->check=.5f*(1-t)*(u.yaw>0);a->speed=a->cruise=a->dwell=0;
  if(t>=1){u.stage=T::Standing;u.since=simTick;a->check=0;if(C::away(a->p)<230)crew(u,id);if(u.design==Cars06::Police&&c.kind!=2){layout(c,u.scene,u.side,u);T::shutLane[u.lane]|=B(1<<u.scene);for(int j=0;j<2;j++)if(c.lane[j]>=0)T::shutLane[c.lane[j]]|=B(1<<u.scene);}}return;}
 case T::Standing:{if(!a||a->committed||!works(g.slot)||(user.mode==2&&motorChoice-Road::choices==g.slot)){u.stage=T::OffDuty;++lost;return;}
  if(!c.closing)return;if(u.design==Cars06::Sports){u.stage=T::OffDuty;return;} // left where it stopped
  if(!u.still)u.still=simTick;if(u.aboard<u.crew&&simTick-u.still<60*30)return;
  // The one in front goes first.
  for(auto& o:T::units)if(&o!=&u&&o.stage==T::Standing&&o.scene==u.scene&&o.lane==u.lane&&o.stop>u.stop)return;
  {const float h=Coach::Street::plan(Cars06::merseyFirst+g.slot).roof;bool shut=false;for(float s=u.stop+6;s<mn(u.stop+44,World::lanes[u.lane].length-1.2f)&&!shut;s+=1.6f)shut=T::blocked(u.lane,s,h,.9f,.42f);
   float at=0;const V f=C::level(T::sample(u.lane,u.stop).f);const int other=shut?opposite(a->p,f,u.lane,9,at):-1;if(other>=0){const T::At q=T::sample(other,at);u.back=true;u.stage=T::Turning;u.since=simTick;u.lane=other;u.stop=at;u.from=a->p;u.to=q.p;u.dirFrom=a->dir;u.dirTo=q.f;return;}}
  const float t=mn(u.stop+3.0f,World::lanes[u.lane].length-.1f);a->light=U(u.lane);a->t=t;const T::At at=T::sample(u.lane,t);a->panic=dot(a->p-at.p,rightOf(at.f));a->dwell=a->cruise=a->speed=0;a->hold=0;a->bay=T::choice(g.slot,u.lane,a->stride);a->committed=a->moving=true;u.stage=T::Homeward;u.since=simTick;++left_;return;}
 case T::Homeward:if(!a||age>600){if(!a)release(u);else u.stage=T::OffDuty;}return;
 default:return;}
}
// A plane that is down, in pieces or only damaged, is called in once, from where it came
// to rest: what it hit on the way was not where anybody is needed.
static void planesDown(){
 static B aloft[Flight::mostPlanes],called[Flight::mostPlanes];static int age[Flight::mostPlanes];
 for(int i=0;i<Flight::totalPlanes()&&i<Flight::mostPlanes;i++){auto& a=Flight::at(i);if(!a.exists||a.age<age[i])aloft[i]=called[i]=0;age[i]=a.exists?a.age:0;if(!a.exists)continue;
  if(!a.grounded&&!a.crashed){aloft[i]=Flight::Crew::hurt(a);called[i]=0;continue;}
  if(a.crashed&&a.crashAge>=10&&a.crashAge<25&&Flight::length(a.model)>18)C::scare(a.p,125);
  if(called[i]||!(a.crashed?a.crashAge>60&&a.crashAge<3600:aloft[i]!=0)||len(a.v)>1.5f)continue;
  called[i]=1;const float size=Flight::length(a.model);C::reported(a.p,a.crashed&&size>18?5.f:size>18?4.6f:2.5f);for(auto& q:C::incidents)if(q.score>0&&q.sent==1&&C::flat2(q.p-a.p)<55*55){q.sent=0;q.p=a.p;}logline("EMERGENCY plane %d down at %.0f %.0f, crashed %d",i,a.p.x-streetOrigin.x,a.p.z-streetOrigin.z,int(a.crashed));}
}
static void begin(){
 planesDown();
 for(int i=0;i<4;i++){auto& q=C::incidents[i];if(q.score<=0||C::away(q.p)>230||simTick-q.first<60)continue;bool known=false;for(auto& c:calls)known|=c.on&&(c.incident==i||C::flat2(c.p-q.p)<80*80);if(known){q.sent=100;continue;}if(q.sent>0)continue;
  int k=-1;for(int j=0;j<T::callsMost;j++){bool busy=calls[j].on;for(auto& u:T::units)busy|=u.stage&&u.stage!=T::Homeward&&u.scene==j;if(!busy)k=j;}if(k<0)return;
  auto& c=calls[k];c={};c.p=q.p;if(!place(c)&&!(wreckNear(c.p,70,true)&&place(c,650))){q.sent=1;logline("EMERGENCY no road near %.0f %.0f %.0f",q.p.x-streetOrigin.x,q.p.y,q.p.z-streetOrigin.z);continue;}
  if(!T::shutLane)T::shutLane=make<B>(World::head.lanes);for(int s=0;s<2;s++)if(c.lane[s]>=0){if(!T::roadLeft[k][s])T::roadLeft[k][s]=make<float>(World::head.lanes);T::measure(T::roadLeft[k][s],c.lane[s]);}
  c.on=true;c.kind=q.kind;c.incident=i;c.born=simTick;q.sent=100;logline("EMERGENCY call at %.0f %.0f lanes=%d/%d",q.p.x-streetOrigin.x,q.p.z-streetOrigin.z,c.lane[0],c.lane[1]);return;}
}
static void step(){
 if(!mapMode||!T::vast()||T::paused||!T::flow)return;if(simTick%15==0)begin();
 for(int k=0;k<T::callsMost;k++){auto& c=calls[k];if(!c.on)continue;auto& q=C::incidents[c.incident];const U age=simTick-c.born;
  // The next to be sent, once the ones before are out of its way.
  // Only what the matter calls for. Should something worse happen there, the rest come after all.
  if(c.kind&&!q.kind)c.kind=0;
  if(c.kind==1){if(!c.closing&&!c.came&&age>60&&simTick%10==0)send(k,2);}
  else if(c.kind==2){if(!c.closing&&age>20&&simTick%10==0){if(!c.came){if(send(k,0,stolen)){int f=-1;for(auto& u:T::units)if(u.stage&&u.scene==k&&u.design==Cars06::Sports)f=u.flow;if(!send(k,1,stolen,f))for(auto& u:T::units)if(u.stage&&u.scene==k)release(u),c.came=0;}}else if(c.came==2&&age>stolen[2].after)send(k,2,stolen);}if(age>60*170)c.closing=true;}
  else if(!c.closing&&c.due<sentN&&age>sent[c.due].after&&simTick%10==0){const auto& s=sent[c.due];bool wait=false;if(s.design==Cars06::Police&&!s.side&&age<60*45)for(auto& u:T::units)wait|=u.stage==T::Driving&&u.scene==k&&!u.side;
   if((s.big&&q.score<4.5f)||(!wait&&(send(k,c.due)||age>sent[c.due].after+60*20)))++c.due;}
  int busy=0,there=0,waiting=0;for(auto& u:T::units)if(u.stage&&u.scene==k&&u.stage!=T::Homeward){++busy;there+=u.stage==T::Standing;}
  for(int i=0;i<C::count;i++){auto& o=C::souls[i];waiting+=o.part==Bearer||(o.scene==k&&o.task>=Fetch)||(o.state==C::Down&&o.hurt&&!o.dead&&!o.carried&&C::flat2(o.p-c.p)<40*40);}
  V fire;const bool burning=target(c,c.p,fire);bool more=false;for(auto& o:C::incidents)more|=o.score>0&&simTick-o.last<60*20&&C::flat2(o.p-c.p)<80*80;if(burning||(waiting&&there)||more||!there||(there&&workLeft(k))||(ring[k].known&&!ring[k].laid&&age<60*150))c.quiet=simTick;
  if(!c.closing&&((there&&simTick-c.quiet>60*38)||age>60*(rescue[k].a?430:240)+(C::flat2(c.centre-c.p)>80*80?60*330:0)||(!busy&&c.due>=sentN)||C::away(c.p)>420)){c.closing=true;for(int j=0;j<T::cordonN;)if(T::cordons[j].scene==k)T::cordons[j]=T::cordons[--T::cordonN];else ++j;if(T::shutLane)for(U i=0;i<World::head.lanes;i++)T::shutLane[i]&=B(~(1<<k));}
  if(c.closing&&!busy){c.on=false;if(c.came)for(auto& o:C::incidents)if(C::flat2(o.p-c.p)<80*80)o.score=0;if(!c.came)q.sent=1;}
 }
 for(int i=0;i<int(sizeof T::units/sizeof *T::units);i++)if(T::units[i].stage)drive(T::units[i],i);
 moveProps();tendTape();crowdRound();tendRescue();News::step();News::look();
}
// ---- What there is to see ------------------------------------------------------
static void draw(){
 const float t=Actors::clockTime;const float mixing=clamp(Phys::blend,0,1);
 // Two quick flashes to one side, then two to the other.
 for(auto& u:T::units){if(!lights(u))continue;auto& g=T::flow[u.flow];auto* a=carOf(u);V p,f;if(a){if(a->hidden)continue;p=a->p;f=a->dir*float(a->sign);}else{if(g.lane<0)continue;const T::At at=T::sample(g.lane,g.t);p=at.p;f=at.f;}
  const V d=p-camera.eye;if(dot(d,d)>1400*1400.f||!inView(d,9,dot(d,d)))continue;auto& s=Coach::Street::MerseyCars::tunes[u.design].shape;const V r=rightOf(C::level(f)),up=norm(cross(r,f));
  const float beat=t*2.6f+u.flow%7*.13f,part=beat-int(beat);const int side=part<.5f?-1:1;const float w=part<.5f?part*2:part*2-1;const float on=w<.22f||(w>.34f&&w<.56f)?1.f:0.f;
  const float x=u.design==Cars06::Police?0.f:u.design==Cars06::Ambulance?1.18f:s.peak-.40f,z=u.design==Cars06::Police?.46f:.64f;
  if(on>0){Render::GPU::blue(p+f*x+up*(s.roof+.15f)+r*(z*side),s.roof+.15f,1);if(u.design!=Cars06::Police)Render::GPU::blue(p-f*(s.l-.25f)+up*(s.roof+.12f)+r*(.80f*side),s.roof+.12f,.8f);if(u.design==Cars06::FireEngine||u.design==Cars06::Police)Render::GPU::blue(p+f*(s.l+.05f)+up*.55f-r*(.55f*side),.55f,.45f);}
 }
 static const U postColour[F::room]={0,0,0,0,0,0xd8dbe0,0xe8e8e4,0,0,0x1c4fa8};drawTape(postColour);drawRescue(mixing);News::draw();
 static const U coneColour[F::room]={0xd84a1a,0,0,0,0,0xe0501c,0xe8e8e4,0,0,0x17191d},bed[F::room]={0,0,0,0,0,0xd8631f,0x20242c,0,0,0x9aa0a4};
 for(int i=0;i<propN;i++){auto& q=props[i];if(!q.set)continue;const V d=q.p-camera.eye;const float l=dot(d,d);if(l>150*150||!inView(d,1.2f,l))continue;const float up=mn(1,(simTick-q.since)/14.f);const V f=C::aim(q.yaw);const float n=sinf(q.tilt);
  F::addObject(q.kind?F::TapePost:F::Cone,q.p+V{0,.10f*n+.05f*(1-up),0},f,norm(V{f.x*n,cosf(q.tilt),f.z*n}),coneColour);
  // Tape to the next post along, in blue and white, stirred by the wind.
  if(q.kind!=1||q.down)continue;for(int j=i+1;j<propN;j++){auto& o=props[j];if(o.call!=q.call||o.line!=q.line||o.kind!=1)continue;if(!o.set||o.down||len(o.p-q.p)>4.6f)break;
   const V a=q.p+V{0,1.0f,0},b=o.p+V{0,1.0f,0},across=rightOf(C::level(b-a));V last=a;const int m=l<40*40?10:5;for(int k=1;k<=m;k++){const float w=float(k)/m,sag=w*(1-w);V p=a+(b-a)*w+V{0,-.30f*sag,0}+across*(sag*(.16f*sinf(t*2.1f+i+w*4)+.07f*sinf(t*5.3f+i*2+w*9)));V mid=(last+p)*.5f,e=p-last;::emit({mid,{len(e)*.5f,.036f,.004f},k&1?0xe9ebeeu:0x1c4fa8u,3,atan2f(-e.z,e.x),atan2f(e.y,__builtin_sqrtf(e.x*e.x+e.z*e.z))});last=p;}break;}}
 for(int i=0;i<C::count;i++){auto& s=C::souls[i];
  if(s.carried==1&&s.part!=Gone&&s.state==C::Down){const V p=s.was+(s.p-s.was)*mixing;F::addObject(F::Stretcher,p+V{0,.075f,0},s.f,{0,1,0},bed);}
  if(!s.unit||s.part!=Nozzle||!(s.look.kit&F::bit(F::Hose)))continue;auto* a=carOf(T::units[s.unit-1]);if(!a)continue;const V p=s.was+(s.p-s.was)*mixing;if(C::away(p)>120)continue;
  // The hose lies slack along the ground from the pump to the hand.
  const V from=a->p-a->dir*1.6f+rightOf(a->dir)*(dot(p-a->p,rightOf(a->dir))>0?1.25f:-1.25f)+V{0,.75f,0},hand=p+V{0,1.02f,0}+s.f*.12f+rightOf(s.f)*.12f;const V flat=hand-from;const float l=len(V{flat.x,0,flat.z});const V side=rightOf(C::level(flat));V last=from;const int m=16;
  for(int k=1;k<=m;k++){const float w=float(k)/m,lie=mn(1,mn(w,1-w)*6.f);V q=from+flat*w+side*(sinf(w*7+s.turnNo*2.3f)*.10f*l*w*(1-w)*2);q.y=q.y*(1-lie)+(a->p.y+(p.y-a->p.y)*w+.045f)*lie;Flight::CrashFX::strut(last,q,.036f,s.turnNo?0xb9a24c:0xa33a2c,3);last=q;}
  if(s.water<=.05f)continue;const V out=p+V{0,1.20f,0}+s.f*.95f-rightOf(s.f)*.02f,to=s.jet;const V d=to-out;const float fly=mx(.25f,len(V{d.x,0,d.z})/14.f);const V v={d.x/fly,d.y/fly+4.9f*fly,d.z/fly};last=out;const int n=int(mx(4.f,12*mn(1,s.water*1.2f)));
  for(int k=1;k<=n;k++){const float w=fly*k/12;V q=out+v*w-V{0,4.9f*w*w,0};const float loose=.02f+.10f*w;q+=V{sinf(t*31+k*2.1f),cosf(t*27+k*1.7f),sinf(t*23+k*2.9f)}*(loose*.35f);Flight::CrashFX::strut(last,q,.022f+.050f*w,k%3?0xdce9f0:0xf2f7fa,5);last=q;}
 }
}
// Heard long before they are seen; quick at junctions and in traffic, slow on the open road.
static void sirens(){
 for(int i=0;i<int(sizeof T::units/sizeof *T::units);i++){auto& u=T::units[i];if(u.design==Cars06::Van||u.design==Cars06::Sports||!(u.stage==T::Driving||(u.stage==T::Homeward&&u.loaded&&simTick-u.since<60*45)))continue;auto& g=T::flow[u.flow];auto* a=carOf(u);const V p=a?a->p:g.p,v=a?a->dir*a->speed:V{};const float d=len(p-user.eye);if(d>620)continue;
  const int lane=a?int(a->light):g.lane;const bool quick=lane>=0&&lane<int(World::head.lanes)&&(World::lanes[lane].junction>=0||(a&&a->speed<9));SoundScene::offer(3000+i,2,p,v,quick?1.f:0.f,u.design==Cars06::Police?1.f:u.design==Cars06::Ambulance?.93f:.84f,1.25f/(1+d*.022f),620);}
}
// Spray where the water lands. Called with the clock, not with the picture.
static void spray(){for(int i=0;i<C::count;i++){auto& s=C::souls[i];if(!s.unit||s.part!=Nozzle||s.water<.7f||C::away(s.p)>110)continue;if((simTick+i*3)%9==0)puff({s.jet+V{0,.10f,0},.09f,0xdfe8ec,PuffVisualOnly|257u,{s.f.x*.8f,.7f,s.f.z*.8f}});}}
}
