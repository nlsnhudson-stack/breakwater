// The tape round a crash, and those on either side of it. It runs from thing to thing:
// a lamp post, a railing, the corner of a shop, a parked car, with a post of its own only
// where there is a gap. The police walk it out post by post, stand along it, lift it for
// the crews and turn back whoever comes under it: first with an arm, then with a push.
// Whoever is playing they leave alone. Those who feel brave come back to it to watch and
// film. Part of namespace Emergency (emergency.inc).
constexpr int callsMost=T::callsMost,ringMost=44;static float sq_(float a){return a*a;}
struct Post {V p;float r;bool ok,tied,set,down;U since;float lift;V way;};
struct Seg {V a,b;B from,to;}; // from and to: the posts it needs; the same twice where it ends at a wall
struct Ring {Post at[ringMost];Seg seg[ringMost*2];int n,segs,felt;bool known,laid,street;V mid,f;float l,w;V end[2],along[2];};static Ring ring[callsMost];
static bool wallAt1(V p){return overlap(p,{.05f,.05f,.05f})||C::Paths::vehicle(p-V{0,1,0},0)>=0;}
static float angleOf(int i,int n){return 6.2831853f*i/n;}
// How far out it should be that way: well clear of the wreck, however that lies.
static float wanted(const Ring& r,V d){const V s=rightOf(r.f);const float x=ab(dot(d,r.f)),z=ab(dot(d,s));const float t=mn(x>.01f?r.l/x:1e9f,z>.01f?r.w/z:1e9f);const float round=1/__builtin_sqrtf(x*x/(r.l*r.l)+z*z/(r.w*r.w));return mn(t,round*1.12f);}
static const Flight::State* wreckNear(V p,float reach,bool landed=false){
 const Flight::State* best=nullptr;float d=reach*reach;for(int i=0;i<Flight::totalPlanes();i++){const auto& a=Flight::at(i);if(!a.exists||!(a.crashed||(landed&&a.grounded&&Flight::Crew::hurt(a)))||len(a.v)>2)continue;const float l=C::flat2(a.p-p);if(l<d){d=l;best=&a;}}return best;
}
// Between buildings most of a ring would lie indoors. There the road is closed instead: wall
// to wall across it, on either side of what happened.
static bool closeStreet(Ring& r,const Call& c){
 if(c.lane[0]<0||C::flat2(c.centre-r.mid)>sq_(r.l+16))return false;const auto& lane=World::lanes[c.lane[0]];Post q_[ringMost];Seg seg_[ringMost*2];int n=0,segs=0;V end[2],along[2];float reach_=0;{const V f=C::level(T::sample(c.lane[0],c.stop[0]).f);reach_=clamp(ab(dot(r.mid-c.centre,f))+ab(dot(r.f,f))*r.l*.6f+13,30,46);}
 for(int e=0;e<2;e++){
  const float t=c.stop[0]+(e?reach_:-reach_),in=clamp(t,.5f,lane.length-.5f);const T::At at=T::sample(c.lane[0],in);const V f=C::level(at.f),side=rightOf(f),out=f*(e?1.f:-1.f);V o=T::spotAt(c.lane[0],in)+f*clamp(t-in,-14,14);
  // To the first wall on either side, or as far as a pavement can be wide.
  V wall[2];bool tied[2];for(int s=0;s<2;s++){const V d=side*(s?1.f:-1.f);float l=13;tied[s]=false;for(float x=2.5f;x<13;x+=.15f){const V p=o+d*x;if(overlap(p+V{0,2.6f,0},{.06f,.9f,.06f})&&overlap(p+V{0,1.f,0},{.06f,.06f,.06f})){l=x-.12f;tied[s]=true;break;}}wall[s]=o+d*l;}
  const V span=wall[1]-wall[0];const float l=len(span);if(l<4)return false;const int m=int(l/4.3f)+1;const int first=n;
  for(int i=0;i<=m&&n<ringMost-1;i++){Post q{};q.way=out;q.r=reach_;const bool edge_=i==0||i==m;const V p=wall[0]+span*(float(i)/m);bool got=false;
   static const float as[]={0,.7f,-.7f,1.4f,-1.4f,2.2f,3},bs[]={0,.5f,-.5f,1.1f,-1.1f};for(float a:as){for(float b:bs){V z=p+out*a+C::level(span)*(edge_?0:b);const float y=C::under(z+V{0,.8f,0},2.6f);if(y<-900||ab(y-o.y)>2)continue;z.y=y;if(edge_&&tied[i?1:0]){q.tied=true;q.p=z;got=true;break;}if(!C::body(z)||C::Paths::vehicle(z)>=0)continue;q.p=z;got=true;break;}if(got)break;}
   if(!got)continue;q.ok=true;if(n>first)seg_[segs++]={q_[n-1].p+V{0,1,0},q.p+V{0,1,0},B(n-1),B(n)};q_[n++]=q;}
  if(n-first<2)return false;end[e]=o;along[e]=out;}
 r.n=n;r.segs=segs;memcpy((void*)r.at,q_,sizeof(Post)*n);memcpy((void*)r.seg,seg_,sizeof(Seg)*segs);for(int e=0;e<2;e++){r.end[e]=end[e];r.along[e]=along[e];}r.street=true;r.felt=n;r.mid=(end[0]+end[1])*.5f;return true;
}
static void measureRing(Call& c,int k){
 auto& r=ring[k];
 if(!r.n){r={};r.mid=c.p;r.f={1,0,0};r.l=r.w=17;if(const auto* a=wreckNear(c.p,70,true)){r.mid=a->p;const V z=a->orient().z;const V f=V{z.x,0,z.z};r.f=C::flat2(f)>.05f?C::level(f):V{1,0,0};const float up=mn(1,len(f));r.l=Flight::length(a->model)*.5f*mx(.35f,up)+10;r.w=mx(12.f,Flight::length(a->model)*.22f+9);}
  // Out in a field the ground is not level with the road they came by.
  r.mid.y=c.centre.y;if(C::flat2(c.centre-r.mid)>60*60){const float y=C::under(r.mid+V{0,1,0},14);if(y>-900)r.mid.y=y;}
  const float round=3.1416f*(r.l+r.w);r.n=int(clamp(round/4.6f,12,float(ringMost)));}
 // A few directions in a tick.
 for(int m=0;m<4&&r.felt<r.n;m++,r.felt++){auto& q=r.at[r.felt];const V d=C::aim(angleOf(r.felt,r.n));const float want=wanted(r,d);q={};q.r=want;q.p=r.mid+d*want;q.way=d;
  static const float more[]={0,.6f,-.6f,1.2f,-1.2f,1.9f,2.6f,-2.f,3.4f,4.4f,5.6f,-3.2f,7.f};for(float e:more){V p=r.mid+d*(want+e);float y=C::under(p,2.6f);if(y<-900)y=C::under(p+V{0,1.4f,0},1.4f);if(y<-900||ab(y-r.mid.y)>3.2f)continue;p.y=y;if(!C::body(p)||C::Paths::vehicle(p)>=0||!C::outdoors(p))continue;q.ok=true;q.p=p;q.r=want+e;break;}
  if(!q.ok)continue;float near=1.8f;V tie={};for(int j=0;j<12;j++){const V o=C::aim(angleOf(j,12));for(float t=.25f;t<near;t+=.12f)if(wallAt1(q.p+o*t+V{0,1,0})){near=t;tie=q.p+o*(t-.13f);break;}}
  if(near<1.75f){q.tied=true;q.p={tie.x,q.p.y,tie.z};}}
 if(r.felt<r.n)return;{int good=0;for(int i=0;i<r.n;i++)good+=r.at[i].ok;if(good<r.n*.6f&&closeStreet(r,c)){r.known=true;logline("TAPE call %d: the street is closed %.0fm apart, %d places, %d lengths",k,len(r.end[1]-r.end[0]),r.n,r.segs);return;}}
 for(int i=0;i<r.n;i++){const int j=(i+1)%r.n;const auto &a=r.at[i],&b=r.at[j];const V up={0,1.f,0};
  auto reach=[&](V p,V q,V& end){const V d=q-p;const float l=len(d);for(float t=.35f;t<l-.3f;t+=.2f)if(wallAt1(p+d*(t/l))){end=p+d*((t-.12f)/l);return false;}end=q;return true;};
  V e;if(a.ok&&b.ok){if(reach(a.p+up,b.p+up,e))r.seg[r.segs++]={a.p+up,b.p+up,B(i),B(j)};else{r.seg[r.segs++]={a.p+up,e,B(i),B(i)};if(!reach(b.p+up,a.p+up,e))r.seg[r.segs++]={b.p+up,e,B(j),B(j)};}}
  else if(a.ok){if(!reach(a.p+up,V{b.p.x,a.p.y+1,b.p.z},e))r.seg[r.segs++]={a.p+up,e,B(i),B(i)};}else if(b.ok){if(!reach(b.p+up,V{a.p.x,b.p.y+1,a.p.z},e))r.seg[r.segs++]={b.p+up,e,B(j),B(j)};}}
 r.known=true;int posts=0,tied=0;for(int i=0;i<r.n;i++){posts+=r.at[i].ok&&!r.at[i].tied;tied+=r.at[i].tied;}logline("TAPE call %d: %d round, %d on posts, %d tied to things, %d lengths",k,r.n,posts,tied,r.segs);
 // The streets it crosses are shut where it crosses them.
 if(T::shutLane)for(U i=0;i<World::head.lanes;i++){auto& l=World::lanes[i];if(l.junction>=0)continue;const V d=streetOrigin+World::points[l.first]-r.mid;const float m=l.length+r.l+4;if(C::flat2(d)>m*m)continue;for(float t=0;t<l.length;t+=3){const V p=T::spotAt(int(i),t)-r.mid;if(ab(p.y)<3&&C::flat2(p)<sq_(wanted(r,C::level(p+V{.001f,0,0}))-2)){T::shutLane[i]|=B(1<<k);break;}}}
}
static float edge(const Ring& r,V p){if(r.street){const V s=C::level(r.end[1]-r.end[0]),q=p-r.mid;return mx(mx(dot(p-r.end[0],r.along[0]),dot(p-r.end[1],r.along[1])),ab(dot(q,rightOf(s)))-15);}V d=p-r.mid;d.y=0;return len(d)-wanted(r,C::level(d+V{.001f,0,0}));} // below nothing is inside
static bool withinTape(V p,float by){for(int k=0;k<callsMost;k++){auto& r=ring[k];if(calls[k].on&&!calls[k].closing&&r.known&&ab(p.y-r.mid.y)<4&&edge(r,p)<-by)return true;}return false;}
static Post* nextPost(Ring& r,V from,U who){
 Post* best=nullptr;float d=1e9f;for(int i=0;i<r.n;i++){auto& q=r.at[i];if(!q.ok||q.set||q.down)continue;bool other=false;for(int j=0;j<C::count&&!other;j++){auto& o=C::souls[j];other=o.unit&&o.key!=who&&o.job==F::Police&&C::flat2(o.goal-q.p)<.05f;}const float l=C::flat2(q.p-from)+(other?900.f:0);if(l<d){d=l;best=&q;}}return best;
}
static bool inTheWay(const Soul& o){return !o.unit&&!o.saved&&!o.carried&&!o.bleed&&!o.hurt&&o.state!=C::Down&&o.state!=C::Rise&&o.state!=C::Crawl&&o.state!=C::Fall&&o.state!=C::Flee&&o.state!=C::Startled&&o.state!=C::Leave&&o.open;}
static int pointed,shoved,watching;static bool allPushy; // the last for the checks
// What a police officer does once out of the car.
static void police(Soul& s,Call& c,int k){
 auto& r=ring[k];if(!r.known){stand(s,C::Hold,s.p+C::level(s.p-c.p)*6);return;}
 // Somebody has come under it.
 Soul* in=find(s.patient);if(in&&(!inTheWay(*in)||edge(r,in->p)>.3f||simTick-s.since>60*20)){in=nullptr;s.patient=0;}
 if(!in&&(simTick+s.seed)%15==0){float best=26*26;for(int i=0;i<C::count;i++){auto& o=C::souls[i];if(!inTheWay(o)||ab(o.p.y-s.p.y)>2.5f||edge(r,o.p)>-.6f)continue;bool other=false;for(int j=0;j<C::count&&!other;j++)other=C::souls[j].unit&&C::souls+j!=&s&&C::souls[j].patient==o.key;const float d=C::flat2(o.p-s.p);if(!other&&d<best){best=d;in=&o;}}if(in){s.patient=in->key;s.since=simTick;s.near=false;}}
 if(in){const V out=C::level(in->p-r.mid);
  if(!s.near){if(go(s,in->p-out*1.1f,.75f,s.speed)||C::flat2(in->p-s.p)<1.9f*1.9f){s.near=true;s.since=simTick;++pointed;}if(s.near)in->minded=simTick;return;}
  stand(s,C::Point,in->p+out*3.f);in->f=C::level(in->f+(C::level(s.p-in->p)-in->f)*.12f);
  const U t=simTick-s.since;const bool stubborn=in->pushy;if(!stubborn&&t>75){in->watch=0;in->state=C::Flee;in->threat=r.mid;in->since=simTick;in->until=simTick+60*8;in->speed=1.7f;in->fear=.2f;in->post=-1;s.patient=0;return;}
  if(stubborn&&t>140){if(C::flat2(in->p-s.p)>1.1f){if(go(s,in->p-out*.75f,.35f,1.6f));if(t<300)return;}
   s.shove=simTick;in->reel=simTick;{const V to=in->p+out*.55f;float y;if(C::way(in->p,out,.55f,y)){in->slip+=in->p-to;in->p={to.x,y,to.z};}}in->pushy=false;in->watch=0;++shoved;s.f=out;if(C::rnd(in->seed+simTick)<.3f)C::throwDown(*in,out*2.3f+V{0,.4f,0},2);else{in->state=C::Flee;in->threat=r.mid;in->since=simTick;in->until=simTick+60*8;in->speed=2.1f;in->fear=.3f;in->post=-1;in->go=out;in->f=-out;}s.patient=0;}
  return;}
 if(s.shove&&simTick-s.shove<60){s.pace=0;C::footing(s);return;}
 if(auto* q=nextPost(r,s.p,s.key)){if(C::flat2(s.goal-q->p)>.05f){s.goal=q->p;s.beganAt=simTick;}
  // A place nobody can get to is left out.
  if(simTick-s.beganAt>60*17){q->ok=false;return;}if(go(s,q->p-q->way*.45f,.85f,2.9f)){if(C::flat2(s.p-q->p)>3.5f*3.5f){q->ok=false;return;}q->set=true;q->since=simTick;}if(s.pose!=C::Stand){s.pose=C::Stand;C::carry(s);}return;}
 // Along it, each to a side.
 int me=0,all=0;for(int i=0;i<C::count;i++){auto& o=C::souls[i];if(o.unit&&o.job==F::Police&&T::units[o.unit-1].scene==k){me+=&o<&s;++all;}}
 if(!s.beat||(U(simTick)+s.seed)%(60u*26u)==0){const int at=(r.n*me/(all?all:1)+int((U(simTick)/(60u*26u)+s.seed)%3u))%r.n;s.beat=1;for(int i=0;i<r.n;i++){auto& q=r.at[(at+i)%r.n];if(q.ok&&!q.down){s.goal=q.p+q.way*(q.tied?-.8f:.9f)+rightOf(q.way)*1.2f;break;}}}
 if(go(s,s.goal,.8f,1.5f))stand(s,(simTick/420+s.seed)%3?C::Guard:C::Hold,s.p+C::level(s.p-r.mid)*9);
}
// ---- Those who come to look ----------------------------------------------------
static bool seat_[callsMost][ringMost*3];
static void crowdRound(){
 if(simTick%20)return;watching=0;memset(seat_,0,sizeof seat_);for(int i=0;i<C::count;i++){auto& s=C::souls[i];if(s.watch){++watching;const int k=(s.watch-1)&1;if(calls[k].on&&!calls[k].closing)seat_[k][s.place_]=true;else if(s.state==C::Gaze){s.watch=0;s.until=simTick+60*(2+U(8*C::rnd(s.seed)));}else s.watch=0;}}
 for(int k=0;k<callsMost;k++){auto& c=calls[k];auto& r=ring[k];if(!c.on||c.closing||!r.known||simTick-c.born<60*20)continue;int some=0;
  for(int i=0;i<C::count&&some<3&&watching<54;i++){auto& s=C::souls[(i+simTick/20*37)%C::count];if(s.unit||s.saved||s.watch||s.kin==1||s.bleed||s.job==F::Jogger||C::spared(s.look)||!s.open)continue;if(!(s.state==C::Stroll||s.state==C::Going||(s.state==C::Gaze&&simTick-s.since>60*4)))continue;if(s.state==C::Going&&s.post>=0)continue;
   const float d=len(V{s.p.x-r.mid.x,0,s.p.z-r.mid.z});if(d>105||ab(s.p.y-r.mid.y)>3.5f||C::rnd(s.seed+c.born)>.55f)continue;
   // The nearest free place along it: three to a post, a step or two back.
   int best=-1;float near=1e9f;V to={};for(int q=0;q<r.n*3;q++){auto& a=r.at[q/3];if(!a.ok||!a.set||a.down||seat_[k][q])continue;const V at=a.p+a.way*(1.1f+.75f*(q%2)+.35f*C::rnd(s.seed+q))+rightOf(a.way)*((q%3-1)*1.05f);const float l=C::flat2(at-s.p)*(.8f+.4f*C::rnd(s.seed+q*7u));if(l<near){near=l;best=q;to=at;}}
   if(best<0)break;to.y=C::under(to,1.2f);if(to.y<-900||!C::body(to)){seat_[k][best]=true;continue;}seat_[k][best]=true;s.watch=B(1+k);s.place_=short(best);s.goal=to;s.state=C::Going;s.since=simTick;s.post=-1;s.speed=1.3f+.4f*C::rnd(s.seed+9);s.pose=C::Stand;C::carry(s);s.barredFrom=0;s.pushy=C::rnd(s.seed+77)<(allPushy?1.f:.14f);++some;++watching;}
 }
}
// They have got there: phones out, or an arm up to point, or a word with whoever is next to them.
static void settleAt(Soul& s){const int k=(s.watch-1)&1;const float r=C::rnd(s.seed+simTick);s.state=C::Gaze;s.pace=0;s.stuck=false;s.trail=0;s.pose=r<.46f?C::Film:r<.60f?C::Point:r<.72f?C::Phone:C::Stand;C::carry(s);s.threat=ring[k].mid+V{0,2,0};s.since=simTick;s.until=simTick+60*(14+U(20*r));s.fear=0;}
static bool watchOn(Soul& s){ // their time is up: another pose, a step nearer, or home
 const int k=(s.watch-1)&1;if(!calls[k].on||calls[k].closing){s.watch=0;return false;}if(s.pushy&&simTick-calls[k].born>60*50&&edge(ring[k],s.p)>-2){const V in=C::level(ring[k].mid-s.p);s.goal=s.p+in*3.6f;s.state=C::Going;s.since=simTick;return true;}
 if(C::rnd(s.seed+simTick)<.14f){s.watch=0;return false;}settleAt(s);return true;
}
// ---- The tape itself -----------------------------------------------------------
static void tendTape(){
 for(int k=0;k<callsMost;k++){if(auto& q=ring[k];q.known&&!q.laid&&simTick%30==0){bool all=true,any=false;for(int i=0;i<q.n;i++){all&=!q.at[i].ok||q.at[i].set||q.at[i].down;any|=q.at[i].set;}if(all&&any){q.laid=true;logline("TAPE call %d closed after %ds",k,int(simTick-calls[k].born)/60);}}
  auto& r=ring[k];if(!r.n&&!calls[k].on)continue;if(!calls[k].on||calls[k].closing){if(!calls[k].on){r.n=0;r.known=false;}for(int i=0;i<r.n;i++)if(r.at[i].set&&(simTick+i*7)%60==0&&(i+simTick/60)%4==0)r.at[i].set=false;continue;}
  if(!r.known){if(simTick-calls[k].born>60*8)measureRing(calls[k],k);continue;}
  for(int i=0;i<r.n;i++){auto& q=r.at[i];if(!q.set||q.down)continue;bool up=false;if((simTick+i)%4==0){for(int j=0;j<C::count&&!up;j++){auto& o=C::souls[j];up=(o.unit||o.saved||o.carried)&&C::flat2(o.p-q.p)<2.6f*2.6f&&o.job!=F::Police;}for(auto& u:T::units)if(!up&&u.stage)if(auto* a=carOf(u))up=C::flat2(a->p-q.p)<11*11&&a->speed>.4f;q.lift+=(up?1.f-q.lift:-q.lift)*.30f;}
   // A post that is driven into goes over; the lengths tied to it go with it.
   if(!q.tied&&(simTick+i)%3==0){for(int w=0;w<1+int(split);w++){auto& who=w?guest:user;if(who.mode==2&&ab(who.v)>1){const V h=motorHalf(),d=q.p-who.eye,f=forward(who.yaw);if(ab(d.y)<2.4f&&ab(dot(d,f))<mx(h.x,h.z)+.2f&&ab(dot(d,rightOf(f)))<mn(h.x,h.z)+.2f){q.down=true;q.since=simTick;q.way=f;}}}
    for(int j=0;j<Actors::streetCars&&!q.down;j++){auto& a=Actors::states[Actors::nRoad+j];if(a.hidden||ab(a.speed)<.6f||C::flat2(a.p-q.p)>49||T::unitIn(j))continue;auto& p=Coach::Street::plan(Cars06::merseyFirst+j);const V d=q.p-a.p;if(ab(dot(d,a.dir))<p.l&&ab(dot(d,rightOf(a.dir)))<p.w+.1f){q.down=true;q.since=simTick;q.way=a.dir;}}}}}
}
static void ribbon(V a,V b,float lift,float t,int salt){
 const float l=len(b-a),far=C::flat2((a+b)*.5f-camera.eye);const V across=rightOf(C::level(b-a+V{.001f,0,0}));const int m=far<30*30?int(clamp(l*2.2f,4,12)):far<70*70?5:2;V last=a;
 for(int k=1;k<=m;k++){const float w=float(k)/m,sag=w*(1-w);V p=a+(b-a)*w+V{0,-.05f*l*sag+1.05f*lift*mn(1,sag*6),0}+across*(sag*(.13f*sinf(t*2.1f+salt+w*4)+.06f*sinf(t*5.3f+salt*2+w*9)));const V mid=(last+p)*.5f,e=p-last;::emit({mid,{len(e)*.5f+.004f,.036f,.004f},k&1?0xe9ebeeu:0x1c4fa8u,3,atan2f(-e.z,e.x),atan2f(e.y,__builtin_sqrtf(e.x*e.x+e.z*e.z))});last=p;}
}
static void drawTape(const U* colour){
 const float t=Actors::clockTime;for(int k=0;k<callsMost;k++){auto& r=ring[k];if(!r.known)continue;
  for(int i=0;i<r.n;i++){auto& q=r.at[i];if((!q.set&&!q.down)||q.tied)continue;const V d=q.p-camera.eye;const float l=dot(d,d);if(l>150*150||!inView(d,1.2f,l))continue;const float n=q.down?mn(1.5f,(simTick-q.since)*.09f):0;F::addObject(F::TapePost,q.p+V{0,.08f*sinf(n),0},q.down?q.way:V{1,0,0},q.down?norm(V{q.way.x*sinf(n),cosf(n),q.way.z*sinf(n)}):V{0,1,0},colour);}
  for(int i=0;i<r.segs;i++){auto& s=r.seg[i];auto &a=r.at[s.from],&b=r.at[s.to];if(!a.set||!b.set||a.down||b.down)continue;const V d=(s.a+s.b)*.5f-camera.eye;const float l=dot(d,d);if(l>160*160||!inView(d,4,l))continue;ribbon(s.a,s.b,mx(a.lift,b.lift),t,i);}}
}
