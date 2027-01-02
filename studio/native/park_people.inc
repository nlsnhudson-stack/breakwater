// The people of Hudson Land. Visitors walk about, stop to look, join a queue, shuffle up,
// go through the gate, climb in, ride, climb out and wander off. Each is an ordinary Soul
// (part 77), so a bang sends them running like anybody else. While they ride they are a
// seat's Look; when a car comes down hard they are Souls again, thrown from where it hit.
namespace Park {
enum Doing:B {Roam,Join,Queue_,Gate,Aboard_,Off,Out,Away};
static V drive_[2];static int wait_[2]={-1,-1},seatOn[2];static float lookYaw[2],lookPitch[2],lastYaw[2],lastPitch[2];static U bail[2];
static uint8_t (*hop)[mostNodes];static int boarded,alighted,joined,rode;
namespace Parade {static V aside(V p);static bool near_by(V p,V& at);}
static int lineOf[mostRides];static U spotTaken[512];
static float rnd(U a){return Phys::noise(a);}
static U some(U n){return n?n:1;}
static V local(const Ride& r,V p){return r.base.back(p-r.base.p);}
static V pointOf(const Ride& r,int k){return pointRows[r.d->point+k];} // the queue, then the gate on, the gate off and the way out
constexpr float rink[2]={9.2f,5.6f};
static bool close_(){return near_(C::eyeOf(0),150)||(split&&near_(C::eyeOf(1),150));}
static bool close_(const Ride& r){return C::away(r.base.p)<125;}
// The shortest way from every crossing to every other.
static void paths(){
 if(hop)return;const int n=int(sizes[8]);hop=(uint8_t(*)[mostNodes])make<B>(mostNodes*mostNodes);static float far_[mostNodes][mostNodes];for(int i=0;i<n;i++)for(int j=0;j<n;j++){far_[i][j]=i==j?0:1e8f;hop[i][j]=uint8_t(j);}
 for(U k=0;k<sizes[9];k++){const auto& l=linkRows[k];const float d=len(V{nodeRows[l.a].x-nodeRows[l.b].x,0,nodeRows[l.a].z-nodeRows[l.b].z});far_[l.a][l.b]=far_[l.b][l.a]=d;}
 for(int k=0;k<n;k++)for(int i=0;i<n;i++)for(int j=0;j<n;j++)if(far_[i][k]+far_[k][j]<far_[i][j]){far_[i][j]=far_[i][k]+far_[k][j];hop[i][j]=hop[i][k];}
}
static V nodeAt(int i){return {nodeRows[i].x,streetOrigin.y,nodeRows[i].z};}
static int nearest(V p){int k=0;float best=1e9f;for(U i=0;i<sizes[8];i++){const V d=nodeAt(int(i))-p;const float l=C::flat2(d);if(l<best){best=l;k=int(i);}}return k;}
// ---- Seats ------------------------------------------------------------------------------------
static V seatAt(const Ride& r,int k,int i,const Frame& f){(void)r;(void)k;return f.at(place_(r,i).p);}
static Frame carFrame(const Ride& r,int k,float t){const auto& c=car[r.car0+k];return between(c.was,c.now,t);}
static void seated(const Ride& r,int n,int& k,int& i){const int q=n-r.seat0;k=q/r.d->seats;i=q%r.d->seats;}
static int ringed(const Ride& r){const int t=r.d->type;return t==Gallopers||t==Chairs||t==Waltzer||t==Tower;}
static float ringAt(const Ride& r){switch(r.d->type){case Gallopers:return 6.9f;case Chairs:return 6.5f;case Waltzer:return 6.75f;case Tower:return 3.1f;}return 0;}
// Where they stand to get into it, in the ride's own frame.
static V standBy(const Ride& r,int k,int i){
 const V s=local(r,seatAt(r,k,i,car[r.car0+k].now));switch(r.d->type){
  case Comet:return {s.x,0,1.55f};case Wheel:return {clamp(s.x,-.35f,.35f),0,1.15f};case Ship:return {s.x,0,1.95f};
  case Dodgems:{const V f=r.base.back(car[r.car0+k].now.z);const float o=dot(V{s.x,0,s.z},f)>0?-1.f:1.f;return {s.x+f.x*.95f*o,0,s.z+f.z*.95f*o};}
  case Tower:{const bool x=ab(s.x)>ab(s.z);return x?V{s.x+(s.x>0?.75f:-.75f),0,s.z}:V{s.x,0,s.z+(s.z>0?.75f:-.75f)};}}
 const float l=mx(.1f,len(V{s.x,0,s.z}));return V{s.x,0,s.z}*((l+.62f)/l);
}
static int most_(const Ride& r){return int(mn(80.f,r.long_/r.d->pace*.72f));} // how many its lanes hold in comfort
static float laneEnd(const Ride& r){return local(r,pointOf(r,r.d->queue-1)).z-3.5f;}
static float soulSpeed(const C::Soul& s){return .95f+.35f*rnd(s.seed+4);}
// A few steps towards a place, feet on whatever is there. True when they have come to it.
static bool stepTo(C::Soul& s,V to,float speed,float near=.12f){
 V d=to-s.p;d.y=0;const float l=len(d);if(l<near){s.pace=mx(0,s.pace-.05f);return true;}d=d/l;C::turnTo(s,d,.14f);s.go=d;const float facing=clamp(dot(s.f,d),0,1);s.pace+=clamp(mn(speed,.35f+2*l)*(.25f+.75f*facing)-s.pace,-.08f,.05f);const float m=mn(l,s.pace/60);s.p+=d*m;s.stride+=F::stride(m,mx(.3f,s.pace),s.look.tall);C::footing(s);return false;
}
// On the deck: round the machine, not through it.
static bool deckTo(C::Soul& s,const Ride& r,V goal,float speed){
 if(ringed(r)){const V p=local(r,s.p);const float R=ringAt(r),l=len(V{p.x,0,p.z}),a=atan2f(p.x,p.z),b=atan2f(goal.x,goal.z);float d=b-a;d-=6.2831853f*fl((d+3.14159265f)/6.2831853f);
  if(ab(d)>.22f&&l<R+2.2f){const float c=a+(d>0?1:-1)*mn(ab(d),l<R-.35f?0.f:.34f);stepTo(s,r.base.at({sinf(c)*R,0,cosf(c)*R}),speed,.01f);return false;}}
 // A wheel stands on legs with feet beside the platform: along the front, then in between them.
 if(r.d->type==Wheel){const V p=local(r,s.p);const float front=r.d->zf-.5f;if(goal.z<front-.6f){if(ab(p.x)>1){stepTo(s,r.base.at({p.x>0?.8f:-.8f,0,front}),speed);return false;}}else if(ab(p.x)<1.4f&&p.z<front-.25f){stepTo(s,r.base.at({p.x,0,front}),speed);return false;}}
 return stepTo(s,r.base.at(goal),speed);
}
static bool gateNear(const Ride& r){const int t=r.d->type;return t==Wheel||t==Comet;}
// The cars that are at the platform now: first and how many.
static bool bay(const Ride& r,int& first,int& n){
 if(r.d->type==Comet){for(int i=0;i<2;i++)if(!train[i].running&&ab(train[i].s-stopAt)<.6f){first=i*4;n=4;return true;}return false;}
 if(r.d->type==Wheel){first=r.stop;n=1;return true;}first=0;n=r.d->cars;return true;
}
// The front seat of each train is left for the player.
static bool kept(const Ride& r,int k,int i){return r.d->type==Comet&&!(k&3)&&!i;}
static int freeSeat(const Ride& r,U seed,bool front=false){
 int first,n;if(!bay(r,first,n))return -1;const int m=n*r.d->seats;const int from=front?0:int(seed%U(m));for(int q=0;q<m;q++){const int j=(from+q*(front?1:7))%m,k=first+j/r.d->seats;if(car[r.car0+k].off)continue;const int id=r.seat0+k*r.d->seats+j%r.d->seats;if(!front&&kept(r,k,j%r.d->seats))continue;if(!seat[id].how)return id;}
 if(!front&&r.d->type==Comet)return -1;
 for(int q=0;q<m;q++){const int k=first+q/r.d->seats;if(!car[r.car0+k].off&&!seat[r.seat0+first*r.d->seats+q].how)return r.seat0+first*r.d->seats+q;}return -1;
}
static void occupy(Seat& s,U who){s={};s.who=who;s.how=1;s.blend=1;s.since=simTick;s.look=F::dress(who,who%6==0?F::Child:F::Civilian);}
static void fillBay(const Ride& r,float part){int first,n;if(!bay(r,first,n))return;for(int k=first;k<first+n;k++)if(!car[r.car0+k].off)for(int i=0;i<r.d->seats;i++){auto& s=seatOf(r,k,i);if(s.how||kept(r,k,i))continue;const U h=Phys::mix(U(&s-seat)*713u+simTick*31u)|1u;if(rnd(h)<part)occupy(s,h);}}
static int inBay(const Ride& r,int how){int first,n,c=0;if(!bay(r,first,n))return 0;for(int k=first;k<first+n;k++)for(int i=0;i<r.d->seats;i++)c+=seatOf(r,k,i).how==how;return c;}
// Everybody already in their places when somebody first comes by.
static void wake(){
 awake_=true;for(int i=0;i<rides;i++){auto& r=ride[i];for(int k=0;k<r.d->cars;k++){if(car[r.car0+k].off)continue;const bool loading=r.phase==Load&&(r.d->type==Wheel?k==r.stop:r.d->type==Comet?k<4:true);for(int j=0;j<r.d->seats;j++){auto& s=seatOf(r,k,j);const U h=Phys::mix(U(r.seat0+k*r.d->seats+j)*977u+simTick)|1u;if(!s.how&&!kept(r,k,j)&&rnd(h)<(loading?.35f:.84f))occupy(s,h);}}}
}
static void sleep(){awake_=false;for(int i=0;i<seats;i++)if(seat[i].how!=3)seat[i]={};}
// ---- Coming off it -----------------------------------------------------------------------------
static void thrownOut(Seat& q,V p,V v,float force,U salt){
 if(q.how!=1&&q.how!=4){if(q.how==2)q.how=0;return;}const F::Look look=q.look;const U who=q.who;q.how=0;const bool child=C::spared(look);++thrown_;
 auto* s=C::born(p,len(V{v.x,0,v.z})>.2f?C::level(v):V{1,0,0},Phys::mix(who+salt)&0x1fffffffu|0x20000000u,child?F::Child:F::Civilian);if(!s)return;s->seed=who;s->look=look;s->part=77;s->turnNo=Roam;s->fear=1;s->threat=p;const float y=C::under(p,3);s->floor=y>-900?y:p.y;
 if(child){C::throwDown(*s,v*.35f,3.f);s->hurt=0;return;}C::throwDown(*s,v,force);if(force>15){s->dead=1;s->hurt=1;s->bleed=4;s->lame=0;s->until=simTick+60*400;}
}
static void throwRiders(Ride& r,int k,V from,float force){
 auto& c=car[r.car0+k];for(int i=0;i<r.d->seats;i++){auto& q=seatOf(r,k,i);const U h=Phys::mix(U(&q-seat)*131u+simTick);V p=seatAt(r,k,i,c.now);V out=p-from;out=norm(out+V{.01f,0,0});const V v=c.v*.75f+out*mn(7.f,force*.45f)+V{(rnd(h)-.5f)*2,1.5f+2*rnd(h+1),(rnd(h+2)-.5f)*2};
  if(q.how==3){for(int w=0;w<2;w++)if(on[w]>=0&&seatOn[w]==int(&q-seat)){auto& u=w?guest:user;on[w]=-1;u.eye=p+V{0,1.1f,0};u.grounded=false;u.vy=mn(6.f,v.y);fallMotion06[w]={v.x,0,v.z};lastFallEye06[w]=u.eye;walkEase06[w]=0;}q.how=0;continue;}
  thrownOut(q,p+V{0,.1f,0},v,force,simTick+U(i));}
}
// Cars that have come off: followed until they hit something.
static void loose(){
 for(int i=0;i<rides;i++){auto& r=ride[i];for(int k=0;k<r.d->cars;k++){auto& c=car[r.car0+k];if(!c.off||c.age<0)continue;const auto& b=Phys::bodies[c.body];c.was=c.now;c.now={b.p-b.r.turn(b.center),b.r.x,b.r.y,b.r.z};c.age+=1/60.f;const float hit=len(b.v-c.vWas);c.v=b.v;bool any=false;for(int j=0;j<r.d->seats;j++)any|=seatOf(r,k,j).how!=0;if(!any){c.age=-1;continue;}
   const float y=c.now.p.y-streetOrigin.y;if((c.age>.06f&&hit>3.2f)||c.age>6||(c.age>.5f&&(b.asleep||len(b.v)<.6f))){const float was=len(c.vWas);c.v=c.vWas*.45f;throwRiders(r,k,c.now.p-c.vWas*.05f-V{0,.4f,0},mx(hit,was*.8f));c.age=-1;if(!replay)Audio::cue(Audio::CarCrash,c.now.p,clamp(was/14,.3f,1));}else c.vWas=b.v;(void)y;}}
}
// ---- Into the seats and out of them ---------------------------------------------------------------
static void letOn(Ride& r,C::Soul& s){
 const int id=freeSeat(r,s.seed+simTick);if(id<0)return;seat[id]={};seat[id].how=2;seat[id].who=s.seed;seat[id].since=simTick;s.patient=U(id);s.turnNo=Gate;s.state=C::Board;s.pose=C::Stand;C::carry(s);s.since=simTick;
}
static void getOff(Ride& r,int k,int i){auto& q=seatOf(r,k,i);if(q.how!=1)return;q.how=4;q.since=simTick;const V to=standBy(r,k,i);V p=r.base.at(to);p.y=C::under({p.x,r.base.p.y+r.d->high+.2f,p.z},1.2f);if(p.y<-900)p.y=r.base.p.y+r.d->high;q.from=p;V f=p-seatAt(r,k,i,car[r.car0+k].now);f.y=0;q.face=len(f)>.05f?norm(f):r.base.z;}
static bool coming(U who){for(int i=0;i<C::count;i++){auto& s=C::souls[i];if(s.seed==who&&s.part==77&&(s.turnNo==Gate||s.turnNo==Aboard_))return s.state==C::Board;}return false;}
static void seatsStep(Ride& r){
 for(int k=0;k<r.d->cars;k++){if(car[r.car0+k].off)continue;for(int i=0;i<r.d->seats;i++){auto& q=seatOf(r,k,i);
  if(q.how==2&&(simTick-q.since>60*22||(simTick-q.since>40&&(simTick+U(k*7+i))%40==0&&!coming(q.who))))q.how=0;if(q.how==1||q.how==3)q.blend=mn(1.f,q.blend+1/54.f);
  if(q.how==4){q.blend-=1/50.f;if(q.blend<=0){q.how=0;++alighted;auto* s=C::count<C::most-12?C::born(q.from,q.face,Phys::mix(q.who+simTick)&0x1fffffffu|0x20000000u,C::spared(q.look)?F::Child:F::Civilian):nullptr;if(s){s->seed=q.who;s->look=q.look;s->part=77;s->held=int(&r-ride);s->turnNo=Off;s->state=C::Board;s->since=simTick;s->pace=.2f;s->speed=soulSpeed(*s);}}}}}
}
// Loading and unloading, the same for every ride: who is at the platform gets out, one after
// another, and then the front of the queue is let through until it is full.
static bool unloaded(Ride& r){
 int first,n;if(!bay(r,first,n))return true;if(!close_(r)){for(int k=first;k<first+n;k++)for(int i=0;i<r.d->seats;i++){auto& q=seatOf(r,k,i);if(q.how&&q.how!=3)q.how=0;}return true;}
 const int every=r.d->cars*r.d->seats>20&&r.d->type!=Wheel&&r.d->type!=Comet?7:16;if(simTick%every==0)for(int k=first,done=0;k<first+n&&!done;k++)for(int i=0;i<r.d->seats&&!done;i++)if(seatOf(r,k,i).how==1&&!car[r.car0+k].off){getOff(r,k,i);done=1;}
 return !inBay(r,1)&&!inBay(r,4);
}
static bool loaded(Ride& r){ // full, or nobody else coming
 if(!close_(r)){if(awake_)fillBay(r,.8f);return true;}const int first=inBay(r,2);if(first)return false;int a,n;if(!bay(r,a,n))return false;const int have=inBay(r,1)+inBay(r,3),room=n*r.d->seats;const bool mine=(on[0]>=0&&&ride[on[0]]==&r)||(on[1]>=0&&&ride[on[1]]==&r);const float long_=r.d->type==Wheel?(mine?4.5f:9.f):mine?12.f:26.f;return have>=room-(r.d->type==Comet)||r.t>long_||(r.t>(r.d->type==Wheel?3.5f:9.f)&&!lineOf[&r-ride]);
}
static C::Soul* frontOf(int i){C::Soul* best=nullptr;for(int j=0;j<C::count;j++){auto& s=C::souls[j];if(s.part==77&&s.held==i&&s.turnNo==Queue_&&s.place_==0&&(s.state==C::Board||s.state==C::AtPost))best=&s;}return best;}
static bool takeSeat(int who,int i);
static void admit(Ride& r){
 const int i=int(&r-ride);for(int w=0;w<2;w++)if(wait_[w]==i)takeSeat(w,i);const int every=gateNear(r)?22:17;if(r.closed||simTick%every)return;int a,n;if(!bay(r,a,n)||r.t>24)return;auto* s=frontOf(i);if(s&&s->water<.5f)letOn(r,*s);
}
// ---- Visitors walking about ------------------------------------------------------------------------
static void rest(C::Soul& s,int pose,U until){s.state=C::AtPost;s.post=-1;s.pose=B(pose);s.until=0xffffffffu;s.tripUntil=until;s.pace=0;C::carry(s);s.since=simTick;}
static void go(C::Soul& s,V to,int kind){s.goal=to;s.tripKey=U(kind);s.turnNo=Roam;s.state=C::Board;s.pose=C::Stand;C::carry(s);s.since=simTick;s.patient=U(nearest(s.p));s.place_=short(nearest(to));s.stuck=false;
 // Not back to the crossing behind them.
 const int a=int(s.patient),b=s.place_;if(a!=b){const int n=hop[a][b];const V q=nodeAt(n)-nodeAt(a),d=s.p-nodeAt(a);if(dot(d,q)>0)s.patient=U(n);}}
// What they do where they stop: a place with 4 on it is in front of somebody performing.
static int poseAt_(int k,U seed){static const B how[]={C::Look,C::Chat,C::Film,C::Wait},watch[]={C::Look,C::Film,C::Look,C::Look,C::Chat};return k>3?watch[(seed>>5)%5]:how[k&3];}
static U stay_(int k,U h){return U(simTick)+60u*(k>3?20u+U(45*rnd(h+3)):5u+U(24*rnd(h+3)));}
constexpr int roaming=130;static int afoot;
static void choose(C::Soul& s){
 const U h=Phys::mix(s.seed*31u+simTick);s.speed=soulSpeed(s);if((s.tripSpeed>6&&rnd(h+9)<.35f)||(afoot>roaming+90&&s.tripSpeed>1&&rnd(h+9)<.4f)){const V gate=nodeAt(nearest(parkMid+V{(rnd(h+5)-.5f)*260,0,1500}));go(s,gate,2);return;}s.tripSpeed+=1;
 if(s.tripKey!=4&&rnd(h+21)<.45f)for(int t=0;t<40;t++){const U j=Phys::mix(h+U(t)*29u)%some(sizes[10]);const auto& q=spotRows[j];if(q.k<4||spotTaken[j]>U(simTick)||len(V{q.x-s.p.x,0,q.z-s.p.z})>60)continue;spotTaken[j]=simTick+60*80;go(s,{q.x,streetOrigin.y,q.z},4);s.airTime=float(j);return;} // somebody performing
 if(rnd(h)<(afoot>roaming?.84f:.66f)){ // a ride that is running, and not too long a wait
  int k=-1;float best=-1;for(int i=0;i<rides;i++){auto& r=ride[i];if(r.closed||r.fallen)continue;const float room=most_(ride[i])-lineOf[i];if(room<=0)continue;const float w=(.3f+rnd(h+U(i)*7u))*(.2f+mn(2.5f,room/14))*(r.d->type==Comet?1.3f:1)*(60/(60+len(r.base.p-s.p)));if(w>best){best=w;k=i;}}
  if(k>=0){s.held=k;const auto& d=*ride[k].d;go(s,pointOf(ride[k],d.queue-1)+V{(rnd(h+3)-.5f)*1.2f,0,.8f+1.2f*rnd(h+4)},1);return;}}
 for(int t=0;t<12;t++){const U j=Phys::mix(h+U(t)*17u)%some(sizes[10]);if(spotTaken[j]>U(simTick))continue;spotTaken[j]=simTick+60*70;const auto& q=spotRows[j];go(s,{q.x,streetOrigin.y,q.z},0);s.airTime=float(j);return;}
 go(s,nodeAt(int(h%some(sizes[8]))),3);
}
static V along(const Ride& r,float d,V& way){ // d back from the gate
 const auto& k=*r.d;for(int i=1;i<k.queue;i++){const V a=pointOf(r,i-1),b=pointOf(r,i);const float l=len(b-a);if(d<=l||i+1==k.queue){way=(a-b)/mx(.01f,l);return a+(b-a)*(d/mx(.01f,l));}d-=l;}way={0,0,1};return pointOf(r,0);
}
static void queueing(C::Soul& s){
 auto& r=ride[s.held];if(r.closed){s.turnNo=Out;s.state=C::Board;s.pose=C::Stand;C::carry(s);return;}const float want=s.place_*r.d->pace+.12f*rnd(s.seed+s.place_);const float gap=s.water-want;
 if(gap<(s.state==C::AtPost?.34f:.04f)){if(s.state!=C::AtPost){static const B how[]={C::Wait,C::Look,C::Phone,C::Wait,C::Stand,C::Chat,C::Look};rest(s,how[(s.seed>>4)%7],0);}
  V way;along(r,s.water,way);V face=way;if(s.pose==C::Chat&&s.place_&1)face=-way;const float n=sinf(simTick*.004f+s.seed%50);face=C::level(face+V{-way.z,0,way.x}*(.35f*n));C::turnTo(s,face,.03f);return;}
 if(s.state==C::AtPost){if((simTick+s.seed)%9)return;s.state=C::Board;s.pose=C::Stand;C::carry(s);}
 const float v=mn(mn(s.speed,1.15f),.3f+1.6f*gap);s.pace+=clamp(v-s.pace,-.06f,.04f);const float m=mn(gap,s.pace/60);s.water-=m;V way;const V to=along(r,s.water,way);s.f=C::level(s.f+(way-s.f)*.12f);const V d=to-s.p;s.p.x+=clamp(d.x,-.035f,.035f);s.p.z+=clamp(d.z,-.035f,.035f);s.stride+=F::stride(m,mx(.3f,s.pace),s.look.tall);C::footing(s);
}
static void person(C::Soul& s){
 switch(s.turnNo){
  case Queue_:queueing(s);return;
  case Gate:{auto& r=ride[s.held];auto& q=seat[s.patient];if(q.how!=2||q.who!=s.seed||(r.closed&&!gateNear(r))){if(q.how==2&&q.who==s.seed)q.how=0;s.turnNo=Out;return;}if(stepTo(s,pointOf(r,r.d->queue)+V{.5f*rnd(s.seed),0,0},1.25f,.35f)){s.turnNo=Aboard_;s.since=simTick;}return;}
  case Aboard_:{auto& r=ride[s.held];const int id=int(s.patient);auto& q=seat[id];int k,i;seated(r,id,k,i);if(q.how!=2||q.who!=s.seed||car[r.car0+k].off){if(q.how==2&&q.who==s.seed)q.how=0;s.turnNo=Off;return;}
   if(deckTo(s,r,standBy(r,k,i),1.35f)){q.how=1;q.blend=0;q.from=s.p;q.face=s.f;q.look=s.look;q.since=simTick;++boarded;s.part=99;s.state=C::Leave;}return;}
  case Off:{auto& r=ride[s.held];const V off=local(r,pointOf(r,r.d->queue+1));if(deckTo(s,r,off,1.3f)||simTick-s.since>60*25){s.turnNo=Out;s.since=simTick;}return;}
  case Out:{auto& r=ride[s.held];const V p=local(r,s.p);V to=pointOf(r,r.d->queue+2);if(p.z<laneEnd(r)&&p.x<2.4f&&p.x>-7){ // still in the lanes: back out the way they came in
    V way;s.water=mn(r.long_,s.water+s.pace/60+.004f);to=along(r,s.water,way);if(s.water>=r.long_-.1f)to=pointOf(r,r.d->queue+2);}
   if(stepTo(s,to,s.speed,.5f)&&(s.water>=r.long_-.2f||p.x>2.4f||p.z>laneEnd(r)))choose(s);else if(simTick-s.since>60*60)choose(s);return;}
  default:{
   if(s.state==C::AtPost){if(U(simTick)<s.tripUntil){V q;if(s.tripKey!=4&&Parade::near_by(s.p,q))C::turnTo(s,C::level(q-s.p),.05f);return;}choose(s);return;}
   const bool last=int(s.patient)==s.place_;V to=s.goal;if(!last){to=nodeAt(int(s.patient));to.x+=(rnd(s.seed+s.patient*3u)-.5f)*3.2f;to.z+=(rnd(s.seed+s.patient*5u)-.5f)*3.2f;}
   {const V by=Parade::aside(s.p);to+=by*3.1f;} // over to the side while the parade goes by
   V d=to-s.p;d.y=0;const float l=len(d);if(!last&&l<1.6f){s.patient=hop[s.patient][s.place_];return;}
   if(last&&l<(s.tripKey==1?1.5f:s.tripKey==2?2.5f:s.tripKey==3?1.3f:.55f)){if(s.tripKey==1){auto& r=ride[s.held];if(!r.closed&&lineOf[s.held]<most_(r)+4){s.turnNo=Queue_;s.place_=short(lineOf[s.held]++);s.water=r.long_+.3f;s.state=C::Board;++joined;return;}choose(s);return;}
    if(s.tripKey==2){s.part=0;s.turnNo=0;s.held=0;s.patient=0;s.place_=0;s.tripKey=0;s.tripSpeed=0;s.threat=s.p-V{0,0,40};C::toStreet(s);return;} // home along Hudson Way
    if(s.tripKey==0||s.tripKey==4){const auto& q=spotRows[U(s.airTime)%some(sizes[10])];s.airTime=0;rest(s,poseAt_(q.k,s.seed),stay_(q.k,Phys::mix(s.seed+U(simTick))));s.f=s.go=V{cosf(q.a),0,sinf(q.a)};if(q.k==3)s.look.kit|=F::bit(F::Snack);return;}choose(s);return;}
   if(l>60)s.patient=U(nearest(s.p));V way=d/mx(.01f,l);if(!s.far&&(simTick+s.seed)%5==0){V push{};C::around(s.p,.85f,[&](C::Soul& o){if(&o==&s||o.part==99||ab(o.p.y-s.p.y)>1)return;V q=s.p-o.p;q.y=0;const float m=len(q);if(m<.75f&&m>.02f)push+=(q/m+V{-way.z,0,way.x}*.5f)*((.75f-m)*.05f);});if(C::flat2(push)>0&&C::body(s.p+push+C::level(push)*.1f))s.p+=push;}
   if(!C::steer(s,way,mn(s.speed,.45f+1.3f*l))&&s.stuck&&(simTick+s.seed)%180==0)choose(s);C::footing(s);if(simTick-s.since>60*150)choose(s);}}
}
static C::Soul* visitor(V p,U h){auto* s=C::born(p,C::level(V{rnd(h)-.5f,0,rnd(h+1)-.5f}),(h&0x1fffffffu)|0x20000000u,h%6==0?F::Child:F::Civilian);if(!s)return nullptr;s->part=77;s->held=0;s->speed=soulSpeed(*s);s->tripSpeed=float(h%5);return s;}
static void visitors(){
 static int mine[C::most];int n=0;memset(lineOf,0,sizeof lineOf);static B held[mostRides][128];memset(held,0,sizeof held);
 for(int i=0;i<C::count;i++){auto& s=C::souls[i];if(s.part!=77)continue;C::prizeStep(s);if(n<C::most)mine[n++]=i;if(s.turnNo==Queue_&&(s.state==C::Board||s.state==C::AtPost)&&s.held<rides)held[s.held][s.place_&127]=1;}
 static B rank[mostRides][128];for(int r=0;r<rides;r++){int k=0;for(int j=0;j<128;j++){rank[r][j]=B(k);k+=held[r][j];}lineOf[r]=k;}
 C::looks=160;C::hashed=false;int walking=0;const U tick=U(simTick);
 for(int j=0;j<n;j++){auto& s=C::souls[mine[j]];walking+=s.turnNo!=Queue_;if(s.turnNo==Queue_&&(s.state==C::Board||s.state==C::AtPost))s.place_=short(rank[s.held][s.place_&127]);
  // Frightened ones come back to it once they have calmed down.
  if(s.state==C::Board||(s.state==C::AtPost&&s.post<0)){if(s.unit||s.alert)continue;person(s);}
  else if((s.state==C::Stroll||s.state==C::Gaze||s.state==C::Going||s.state==C::Leave)&&!s.hurt&&!s.bleed&&!s.watch&&!s.saved&&!s.unit&&(tick+s.seed)%90==0&&near_(s.p,10)&&!s.alert&&s.dread<.15f){s.post=-1;choose(s);}}
 afoot=walking;if(tick%8||!close_())return;
 // New ones: where nobody is looking, or all at once when the player has just come.
 const bool start=tick<C::fresh;if(start&&!n)memset(spotTaken,0,sizeof spotTaken);int budget=start?400:3;auto far_=[&](V p){return start||C::away(p)>95||(!C::seen(p)&&C::away(p)>30);};
 for(int i=0;i<rides&&budget>0;i++){auto& r=ride[i];const int want=int(most_(r)*(.5f+.4f*rnd(U(i)*77u+3)));if(r.closed||C::away(r.base.p)>140)continue;
  while(lineOf[i]<want&&budget>0&&C::count<C::most-60){const float d=lineOf[i]*r.d->pace;V way;V p=along(r,d,way);if(!far_(p))break;p.y=C::under(p+V{0,.3f,0},1.5f);if(p.y<-900)break;--budget;auto* s=visitor(p,Phys::mix(U(i)*131u+U(lineOf[i])*7u+tick));if(!s)return;s->held=i;s->turnNo=Queue_;s->place_=short(lineOf[i]++);s->water=d;s->f=way;rest(*s,(s->seed>>4)&1?C::Wait:C::Look,0);}}
 for(int t=0;t<budget*2&&walking<roaming&&C::count<C::most-60;t++){const U h=Phys::mix(tick*613u+U(t)*31u+U(walking));V p;const bool stand=start&&t%2;int j=-1;if(stand){j=int(h%some(sizes[10]));if(t%4==1)for(int e=0;e<12&&(spotRows[j].k<4||spotTaken[j]>tick||C::away({spotRows[j].x,streetOrigin.y,spotRows[j].z})>90);e++)j=int(Phys::mix(h+U(e)*13u)%some(sizes[10]));if(spotTaken[j]>tick)continue;p={spotRows[j].x,streetOrigin.y,spotRows[j].z};}else{const auto& l=linkRows[h%some(sizes[9])];p=nodeAt(l.a)+(nodeAt(l.b)-nodeAt(l.a))*rnd(h+1)+V{(rnd(h+2)-.5f)*3,0,(rnd(h+3)-.5f)*3};}
  if(C::away(p)>150||!far_(p))continue;p.y=C::under(p+V{0,.3f,0},1.5f);if(p.y<-900||!C::body(p))continue;auto* s=visitor(p,h);if(!s)return;++walking;if(stand){spotTaken[j]=tick+60*70;rest(*s,poseAt_(spotRows[j].k,s->seed),stay_(spotRows[j].k,h));s->turnNo=Roam;s->f=s->go=V{cosf(spotRows[j].a),0,sinf(spotRows[j].a)};}else choose(*s);}
}
// ---- The player rides --------------------------------------------------------------------------------
static bool riding(int who){return mapMode&&on[who]>=0;}
static Frame seatFrame(int who,float t){const auto& r=ride[on[who]];int k,i;seated(r,seatOn[who],k,i);Frame f=carFrame(r,k,t);const auto& q=place_(r,i);const V x=faceOf(f,q.face);return {f.at(q.p),x,f.y,cross(x,f.y)};}
static float eyeUp(int who){return who?.70f:.76f;}
static Camera view(int who){
 const Frame f=seatFrame(who,replay?1:clamp(Phys::blend,0,1));const float b=seat[seatOn[who]].blend,cp=cosf(lookPitch[who]);const V d=norm((f.x*cosf(lookYaw[who])+f.z*sinf(lookYaw[who]))*cp+f.y*sinf(lookPitch[who]));V eye=f.p+f.y*eyeUp(who)+f.x*.06f;if(b<1){const float u=soft(0,1,b);eye=seat[seatOn[who]].from+(eye-seat[seatOn[who]].from)*u;}
 Camera c=look(eye,eye+d);{const V r=cross(d,f.y);if(len(r)>.15f){const V side=norm(norm(r)*.8f+c.right*.2f);c.right=norm(side-d*dot(side,d));c.up=cross(c.right,d);}}
 if(third06[who]){V back=-d+V{0,.28f,0},n;float range=5.5f;back=norm(back);range=mn(range,6.f);ray(eye,back,range,n);if(range>.8f)c.eye=eye+back*(range-.15f);}return c;
}
static void lookAs(int who){const Camera c=view(who);user.yaw=lastYaw[who]=atan2f(c.dir.x,-c.dir.z);user.pitch=lastPitch[who]=atan2f(c.dir.y,__builtin_sqrtf(mx(1e-6f,1-c.dir.y*c.dir.y)));}
static void ride_(float dt,float fwd,float side,int who){
 float d=user.yaw-lastYaw[who];d-=6.2831853f*fl((d+3.14159265f)/6.2831853f);lookYaw[who]+=d;lookYaw[who]-=6.2831853f*fl((lookYaw[who]+3.14159265f)/6.2831853f);lookPitch[who]=clamp(lookPitch[who]+user.pitch-lastPitch[who],-1.3f,1.3f);
 drive_[who]={side,0,fwd};lookAs(who);const Frame f=seatFrame(who,1);user.eye=f.p+f.y*eyeUp(who);user.v=user.vy=0;user.grounded=true;fallMotion06[who]={};walkEase06[who]=0;lastFallEye06[who]=user.eye;pace06[who]=0;(void)dt;
}
static bool takeSeat(int who,int i){ // user is whoever it is for, or is not touched
 auto& r=ride[i];if(r.phase!=Load||r.closed)return false;const int id=freeSeat(r,0,true);if(id<0)return false;User& u=who?guest:user;if(u.mode!=1||Flight::aboard(who)){wait_[who]=-1;return false;}
 auto& q=seat[id];q={};q.how=3;q.who=U(who+1);q.since=simTick;q.from=u.eye;q.blend=0;q.look=CarPeople::playerLook(who);on[who]=i;seatOn[who]=id;wait_[who]=-1;lookYaw[who]=0;lookPitch[who]=.02f;++rode;const User keep=user;if(who)user=guest;lookAs(who);if(who)guest=user;if(who)user=keep;
 notice(r.d->type==Dodgems?"Stick  Drive     Triangle / V  Get off":"Hold tight     Triangle / V  Get off");return true;
}
static int atRide(const User& u,bool wide){int best=-1;float near=1e9f;const V foot=u.eye-V{0,1.68f,0};for(int i=0;i<rides;i++){auto& r=ride[i];if(r.fallen)continue;const V p=local(r,foot);const float w=(r.d->type==Comet?15.f:r.d->type==Dodgems?10.f:8.f)+(wide?6:0);if(ab(p.x)>w||p.z<-9||p.z>laneEnd(r)+(wide?6.f:.6f)||ab(p.y)>2.6f)continue;const float d=ab(p.x)*.3f+ab(p.z-r.d->zf);if(d<near){near=d;best=i;}}return best;}
static void dismount(int who,bool jump){
 auto& r=ride[on[who]];int k,i;seated(r,seatOn[who],k,i);const auto& c=car[r.car0+k];const V v=c.v,eye=user.eye;V p=jump?c.now.p:r.base.at(standBy(r,k,i));const V at=seatAt(r,k,i,c.now);seat[seatOn[who]].how=0;on[who]=-1;user.mode=1;user.v=user.vy=0;walkEase06[who]=0;fallMotion06[who]={};
 if(!jump){static const float off[][2]={{0,0},{.5f,0},{-.5f,0},{0,.6f},{0,-.6f},{1,0},{-1,0},{0,1.2f}};for(auto& o:off){V q=p+V{o[0],0,o[1]};const float y=C::under({q.x,at.y,q.z},2.4f);if(y<-900||overlap({q.x,y+.91f,q.z},{.27f,.86f,.27f}))continue;user.eye={q.x,y+1.692f,q.z};user.grounded=true;lastFallEye06[who]=user.eye;return;}}
 V out=r.base.at({at.x,0,40})-at;out=C::level(at-r.base.p+r.base.z*.5f);user.eye=eye+out*.5f+V{0,.75f,0};user.grounded=false;user.vy=mn(7.f,v.y+2);fallMotion06[who]={v.x+out.x*2,0,v.z+out.z*2};lastFallEye06[who]=user.eye;
}
static bool toggle(int who){
 if(!mapMode||replay||!there)return false;User hold_=user;const bool swap=who&&split;if(swap)user=guest;bool done=false;
 if(on[who]>=0){done=true;auto& r=ride[on[who]];int k,i;seated(r,seatOn[who],k,i);auto& c=car[r.car0+k];const float high=seatAt(r,k,i,c.now).y-r.base.p.y;
  if(!c.off&&len(c.v)<.5f&&high<2.6f)dismount(who,false);else if(U(simTick)<bail[who])dismount(who,true);else{bail[who]=simTick+120;r.sent=1;notice("Still moving    /    Press again to jump");}}
 else if(user.mode==1){const int i=atRide(user,false);if(i>=0){done=true;auto& r=ride[i];if(r.closed)notice("This ride is closed");else if(wait_[who]==i){wait_[who]=-1;notice("Left the queue");}else{wait_[who]=i;r.sent=1;if(swap)guest=user;if(!takeSeat(who,i))notice("You are next    /    Wait here for it to stop");if(swap)user=guest;else hold_=user;}}}
 if(swap){guest=user;user=hold_;Actors::guest=guest.eye;}return done;
}
static const char* hint(int who){
 if(!mapMode||!there)return nullptr;const User& u=who?guest:user;if(on[who]>=0)return ride[on[who]].d->type==Dodgems?"Stick / WASD   Drive    Triangle / V   Get off":"Look around    Triangle / V   Get off";if(u.mode!=1||!near_(u.eye,2))return nullptr;const int i=atRide(u,wait_[who]>=0);if(i<0)return nullptr;if(ride[i].closed)return "This ride is closed";static char say[2][64];if(wait_[who]==i)sprintf(say[who],"%s   You are next",titles[i]);else sprintf(say[who],"Triangle / V   Ride %s",titles[i]);return say[who];
}
}
