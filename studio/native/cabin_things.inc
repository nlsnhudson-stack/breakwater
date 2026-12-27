// What is loose in a cabin and nobody is holding: magazines, cups, blankets, the
// bags out of the lockers, the trolley of the crew. Nothing here follows a path.
// Each has a weight, a size and a place in the aircraft, and is pulled by what the
// aircraft's flying makes of gravity, pushed by the air on its way to a hole, and
// stopped by the floor, the roof, the walls, the seats and the people. Out through
// a hole it is in the world, in the wind, and comes down where it comes down.
struct Thing {bool used;B kind,away,wheels;short load;int quiet;float age;V p,v,w,felt;A::Attitude q;float deck;};
constexpr int thingsMost=420;static Thing* things;static int thingTurn,thingsLoose;
struct Weigh {float air,drag,bounce,grip;}; // how the wind takes it aboard, and outside; how it bounces and slides
static Weigh weigh(int k){return k==A::PaperSheet?Weigh{2.2f,1.3f,.05f,.45f}:k==A::Magazine?Weigh{1.1f,.30f,.05f,.45f}:k==A::PaperCup?Weigh{1.6f,.35f,.35f,.30f}:k==A::Blanket?Weigh{1.5f,.55f,.0f,.75f}:k==A::Pillow?Weigh{1.4f,.30f,.20f,.6f}:k==A::Bottle?Weigh{.7f,.04f,.40f,.22f}:k==A::Tablet?Weigh{.45f,.03f,.15f,.35f}:k==A::Trolley?Weigh{.30f,.006f,.12f,.5f}:Weigh{.55f,.012f,.16f,.5f};}
static A::Attitude turnedBy(const A::Attitude& q,V r){
 const float a=len(r);if(a<1e-6f)return q;const V n=r/a;const float c=cosf(a),s=sinf(a);auto rot=[&](V v){return v*c+cross(n,v)*s+n*(dot(n,v)*(1-c));};A::Attitude o{rot(q.x),rot(q.y),rot(q.z)};o.x=norm(o.x);o.y=norm(o.y-o.x*dot(o.x,o.y));o.z=cross(o.x,o.y);return o;
}
static Thing* loose(Load& l,int kind,V p,V v,const A::Attitude& q,float deck){
 Thing* t=nullptr;for(int i=0;i<thingsMost;i++)if(!things[i].used){t=things+i;break;}
 if(!t){thingTurn=(thingTurn+1)%thingsMost;for(int i=0;i<thingsMost;i++){auto& o=things[(thingTurn+i)%thingsMost];if(o.kind<A::RedCase&&(o.quiet>60||o.away)){t=&o;break;}}if(!t)return nullptr;}
 *t={};t->used=true;t->kind=B(kind);t->load=short(&l-load);t->p=p;t->v=v;t->q=q;t->deck=deck;t->wheels=kind==A::Trolley;const U s=Phys::mix(U(t-things)*77u+U(simTick));t->w=V{rnd(s)-.5f,rnd(s+1)-.5f,rnd(s+2)-.5f}*(kind==A::Trolley?0.f:4.f);return t;
}
constexpr A::Attitude plainly{{1,0,0},{0,1,0},{0,0,1}},upended{{1,0,0},{0,0,-1},{0,1,0}}; // a cup is drawn along z
static V thingSize(const Thing& t){return A::thingHalf[t.kind];}
// Whatever somebody had in their hands lands where it lands.
static void letFall(Load& l,int i){
 auto& r=l.r[i];if(l.dropped[i]&1||i>=l.n)return;l.dropped[i]|=1;const U way=r.who>>7&15;const int kind=way<2?(r.who>>13&1?A::Magazine:A::PaperSheet):way<5?A::Tablet:way<8?(r.who>>12&1?A::Pillow:A::Blanket):way==8?A::PaperCup:way==9?A::Bottle:-1;if(kind<0)return;
 const U s=Phys::mix(r.who+U(simTick));const V p=r.at+V{(rnd(s)-.5f)*.16f,1.08f,.30f*r.f.z};loose(l,kind,p,V{(rnd(s+1)-.5f)*1.6f,.6f+rnd(s+2),r.f.z*.8f*rnd(s+3)},kind==A::PaperCup||kind==A::Bottle?upended:plainly,r.at.y);
}
static bool besideHole(const A::State& a,V p,float r){for(int i=0;i<a.tears;i++){const V o=Phys::mag(a.hole[i].p-p)-a.hole[i].h;if(mx(o.x,mx(o.y,o.z))<r)return true;}return false;}
static void openLocker(Load& l,int k,V kick){
 auto& e=A::lockers[l.model][k];l.open[k]=1;const float side=e.p.x<0?-1.f:1.f;const U s=Phys::mix(U(k)*919u+U(l.model)*7u+U(l.of->livery)*131u);const float deck=l.model==7&&e.p.y>.6f?A::upDeck:A::cabin[l.model].floor;const int n=rnd(s)<.25f?0:rnd(s)<.75f?1:2;
 for(int j=0;j<n;j++){const float pick=rnd(s+3+j*7);const int kind=pick<.2f?A::RedCase:pick<.42f?A::BlueCase:pick<.6f?A::GreyCase:pick<.74f?A::GreenPack:pick<.86f?A::YellowPack:A::HandBag;
  const A::Attitude on{{0,-1.f*side,0},{0,0,1},{-side,0,0}};(void)on;const A::Attitude lie=kind<A::GreenPack?A::Attitude{{0,0,1},{-side,0,0},{0,-side,0}}:plainly;const V out{-side,-.35f,0};
  if(Thing* t=loose(l,kind,e.p+V{-side*.16f,-.02f,(j-.5f*(n-1))*.52f},kick+out*(1.0f+1.2f*rnd(s+5+j)),{lie.x,lie.y,cross(lie.x,lie.y)},deck))t->w=t->w*.6f;}
}
// One step of one of them, inside.
static void tumble(Load& l,const A::State& a,Thing& t,V pull,float dt){
 const int m=l.model;const V h=thingSize(t);const Weigh k=weigh(t.kind);const V wind=A::airPull(a,t.p)*k.air;const V g=pull+wind;
 if(t.quiet>45&&len(g-t.felt)<2.2f)return;
 t.v+=g*dt;const float slow=t.kind==A::PaperSheet?2.2f:t.kind==A::Blanket?1.2f:.15f;t.v=t.v/(1+slow*dt);t.w=t.w/(1+(slow*.6f+.5f)*dt);
 if(t.kind<=A::PaperSheet&&len(t.v)>1.2f){const U s=Phys::mix(U(&t-things)+U(simTick)*31u);t.w+=V{rnd(s)-.5f,rnd(s+1)-.5f,rnd(s+2)-.5f}*(60*dt);}
 // Between the seats the arm rests keep it straight.
 if(t.wheels&&t.q.y.y>.85f&&ab(t.p.x)<.19f&&ab(t.q.z.x)<.35f){t.v.x-=(t.p.x*40+t.v.x*7)*dt;t.w.y-=(t.q.z.x*45+t.w.y*8)*dt;}
 const float top=len(t.v);if(top>30)t.v=t.v*(30/top);t.w=A::limit(t.w,14);t.p+=t.v*dt;t.q=turnedBy(t.q,t.w*dt);
 const auto& cab=A::cabin[m];const float end=a.snapped?mn(a.seam,A::cabinEnd[m]):A::cabinEnd[m];const V at{t.p.x,t.deck,t.p.z};const float low=t.deck,high=low+A::cabinAt07(m,at).ceiling;const float in_=1/(.40f*(h.x*h.x+h.y*h.y+h.z*h.z)+.0006f);int touched=0;V fix={};const bool torn=a.tears>0;
 auto meet_=[&](V arm,V n,float deep){
  if(deep<=0)return;++touched;const float now_=dot(fix,n);if(deep>now_)fix+=n*mn(.05f,deep-now_);const V u=t.v+cross(t.w,arm);const float in=-dot(u,n);if(in<=0)return;const V r=cross(arm,n);const float j=in*(in>1.2f?1+k.bounce:1.f)/(1+dot(r,r)*in_);t.v+=n*j;t.w+=r*(j*in_);
  V s=t.v+cross(t.w,arm);s-=n*dot(s,n);float grip=k.grip;
  if(t.wheels&&n.y>.7f&&t.q.y.y>.8f){const V side=t.q.x;const V along=s-side*dot(s,side);s-=along*.96f;} // it rolls the way it points
  const float f=len(s);if(f<1e-4f)return;const V d=s/f,w=cross(arm,d);const float q=mn(f/(1+dot(w,w)*in_),grip*j);t.v-=d*q;t.w-=w*(q*in_);
  if(in>3.2f&&t.kind>=A::RedCase&&simTick%3==0)Audio::cue(Audio::Bend,a.p+a.orient().rotate(t.p),clamp(in*.03f,.05f,.35f));};
 // The seats near it, once.
 SeatBox near_[40];int n=0;const float reach=len(h)+.1f;for(int j=0;j<l.n&&n<34;j++){const V o=A::centreOfSeat[m][j]-t.p;if(ab(o.z)>reach+.4f||ab(o.x)>reach+.4f||ab(o.y)>reach+.7f||!l.firm[j])continue;n+=seatBoxes(m,j,near_+n);}
 for(int c=0;c<8;c++){
  const V arm=t.q.rotate({c&1?h.x:-h.x,c&2?h.y:-h.y,c&4?h.z:-h.z}),p=t.p+arm;
  if(p.y<low&&p.y>low-.7f&&!(torn&&A::emptySkinOf(a,{p.x,low,p.z})))meet_(arm,{0,1,0},low-p.y);if(p.y>high&&p.y<high+.7f&&!(torn&&A::emptySkinOf(a,{p.x,high,p.z})))meet_(arm,{0,-1,0},p.y-high);
  const float r=__builtin_sqrtf(p.x*p.x+p.y*p.y);if(r>cab.half*.9f){const float side=A::wallAt(a,p),e=(side+.1f)/r;if(r>side&&r<side+.7f&&!(torn&&A::emptySkinOf(a,{p.x*e,p.y*e,p.z})))meet_(arm,{-p.x/r,-p.y/r,0},r-side);}
  if(p.z<cab.z0&&p.z>cab.z0-.7f)meet_(arm,{0,0,1},cab.z0-p.z);if(p.z>end&&!a.snapped)meet_(arm,{0,0,-1},p.z-end);
  for(int j=0;j<n;j++){const V o=p-near_[j].c,g_=near_[j].h-Phys::mag(o);if(g_.x<=0||g_.y<=0||g_.z<=0)continue;if(g_.y<=g_.x&&g_.y<=g_.z)meet_(arm,{0,o.y<0?-1.f:1.f,0},g_.y);else if(g_.z<=g_.x)meet_(arm,{0,0,o.z<0?-1.f:1.f},g_.z);else meet_(arm,{o.x<0?-1.f:1.f,0,0},g_.x);}
 }
 // The narrow edges of the seats against its middle, so nothing thin slips into a wide face.
 for(int j=0;j<n&&t.kind>=A::RedCase;j++){const V o=t.p-near_[j].c,g_=near_[j].h+V{h.x,h.x,h.x}*.8f-Phys::mag(o);if(g_.x<=0||g_.y<=0||g_.z<=0)continue;const V n_=g_.y<=g_.x&&g_.y<=g_.z?V{0,o.y<0?-1.f:1.f,0}:g_.z<=g_.x?V{0,0,o.z<0?-1.f:1.f}:V{o.x<0?-1.f:1.f,0,0};meet_(n_*(-h.x*.8f),n_,mn(g_.x,mn(g_.y,g_.z)));}
 // People. A heavy one coming at them knocks them down, or worse.
 const float fast=len(t.v);if(t.kind>=A::RedCase&&fast>.8f){
  for(int j=0;j<l.bodies;j++){const auto& b=l.body[j];if(b.part)continue;for(int q=0;q<3;q++){const V c=l.part[0].q.inverse(b.p[q]);V o=t.p-c;const float d=len(o),want=.15f+h.x*.9f;if(d>=want||d<.01f)continue;o=o/d;const float in=dot(l.part[0].q.inverse(b.v)-t.v,o);if(in>0)t.v+=o*(in*.6f);t.p+=o*mn(.02f,want-d);t.quiet=0;
    if(b.doll<0&&b.doll>-1000&&in>1.6f){const int i=-1-b.doll;if(loosen(l,i,0,.8f,l.part[0].q.rotate(o*(-in*.55f)+V{0,.3f,0}))){auto& r=l.r[i];r.how=Loose;r.wait=0;r.since=simTick;r.fear=1;if(in>7&&rnd(r.who+simTick)<.4f)r.hurt=1;}}break;}}
  if(fast>3)for(int i=0;i<l.n;i++){auto& r=l.r[i];if(r.how!=Belted||r.hurt)continue;const V o=t.p-r.at-V{0,1.05f,0};if(ab(o.x)<.34f&&ab(o.y)<.55f&&ab(o.z)<.36f){r.fear=1;if(fast>9&&rnd(r.who+simTick)<.12f)r.hurt=1;t.v=t.v*.86f+V{0,.2f,-.4f*r.f.z};}}
 }
 for(int who=0;who<2;who++){const auto& u=a.walkers[who];if(!u.inside||u.outside)continue;const V up=A::stanceUp(a,who),c=u.local+up*clamp(dot(t.p-u.local,up),.1f,1.5f);V o=t.p-c;const float d=len(o),want=.20f+mn(h.x,h.z)+.02f;if(d>=want||d<.01f)continue;o=o/d;t.v+=o*mx(0,.9f+dot(u.v-t.v,o))*(t.kind==A::Trolley?.35f:.8f);t.p+=o*mn(.025f,want-d);t.quiet=0;}
 t.p+=fix;if(touched&&len(t.v)<.28f&&len(t.w)<1.f){t.v=t.v*.75f;t.w=t.w*.7f;if(!t.quiet)t.felt=g;++t.quiet;}else if(len(t.v)>.6f)t.quiet=0;
 // Out.
 const float r=__builtin_sqrtf(t.p.x*t.p.x+t.p.y*t.p.y);if(r<A::wallAt(a,t.p)+.30f&&t.p.y>low-.75f&&t.p.z<end+(a.snapped?.3f:2.f)&&t.p.z>cab.z0-1.5f)return;
 const auto& s=l.part[0];const V arm=s.q.rotate(t.p);t.p=s.o+arm;t.v=s.v+s.q.rotate(t.v)+cross(s.spin,arm);t.w=s.spin+s.q.rotate(t.w);t.q=A::together(s.q,t.q);t.away=1;t.quiet=0;t.age=0;
}
static void fallOutside(Thing& t,float dt){
 if(t.quiet>40){return;}const Weigh k=weigh(t.kind);const V h=thingSize(t);t.v.y-=9.81f*dt;const float v=len(t.v);t.v=t.v/(1+k.drag*v*dt);if(k.drag>.2f){const U s=Phys::mix(U(&t-things)*3u+U(simTick)/9u);t.v+=V{rnd(s)-.5f,(rnd(s+1)-.5f)*.4f,rnd(s+2)-.5f}*(5*dt);}
 t.w=t.w/(1+.4f*dt);t.q=turnedBy(t.q,A::limit(t.w,16)*dt);const V was=t.p;t.p+=t.v*dt;const float tall=ab(t.q.x.y)*h.x+ab(t.q.y.y)*h.y+ab(t.q.z.y)*h.z;
 const float drop=mx(0,was.y-t.p.y);const float y=groundY({t.p.x,was.y+.3f,t.p.z},.3f+drop+tall+.05f);if(y<-900||t.p.y-tall>y){if(t.p.y<-60)t.used=false;return;}
 t.p.y=y+tall;const float in=-t.v.y;if(in>0)t.v.y=in>1.5f?in*k.bounce:0;const V flat{t.v.x,0,t.v.z};const float s=len(flat);const float slow=mn(s,(k.grip*(in>0?in:0)+9.81f*k.grip*dt));if(s>.001f){t.v.x-=flat.x/s*slow;t.v.z-=flat.z/s*slow;}
 // It turns the way it slides, until it lies on its widest side.
 V up=t.q.x;float best=h.x;if(h.y<best)best=h.y,up=t.q.y;if(h.z<best)up=t.q.z;if(up.y<0)up=-up;t.w=t.w*.8f+cross(V{0,1,0},t.v)*(-.0f)+cross(up,{0,1,0})*mn(6.f,2+s);if(s<.3f&&in<1.5f)++t.quiet;else t.quiet=0;
}
// ---- What sets them going ------------------------------------------------------------
static void masksDrop(Load& l,const A::State& a){
 const auto* air=A::airOf(a);const float full=clamp(.18f+a.p.y/800.f,0,1);const bool aloft=!a.grounded&&!a.crashed&&(a.tears||a.snapped||a.swing>.1f);
 if(!l.masks&&aloft&&air&&full>.33f&&air->area>.05f&&air->left<full*.62f){l.masks=simTick;for(auto& p:l.mask)p={{0,-.05f,0},{}};}
 if(!l.masks)return;
 // They hang and swing: a weight on a line, twenty-four along the cabin.
 const auto& c=A::cabin[l.model];const float L=.46f*clamp((simTick-l.masks)/22.f,.12f,1);
 for(int i=0;i<24;i++){auto& p=l.mask[i];const float z=c.z0+(A::cabinEnd[l.model]-c.z0)*(i+.5f)/24;const V g=l.part[0].pull+A::airPull(a,{.5f*c.half,c.floor+1.5f,z})*.9f;for(int s=0;s<2;s++){p.v+=g*(1/120.f);p.v=p.v/(1+(1.1f+.2f*(i&3))/120.f);p.d+=p.v*(1/120.f);const float d=len(p.d);if(d>L){const V n=p.d/d;p.d=n*L;const float out=dot(p.v,n);if(out>0)p.v-=n*(out*1.15f);}}}
}
static void stir(Load& l,const A::State& a){
 const auto& s=l.part[0];if(!s.known)return;const float near_=away(a.p)-A::length(a.model)*.5f;if(near_>40)return;
 const V eye=s.q.inverse(eyeOf(0)-s.o);masksDrop(l,a);
 const V pull=s.pull;const float g=len(pull)/9.81f;const auto* air=A::airOf(a);const bool blows=air&&air->n&&len(A::airPull(a,air->gate[0]*.6f))>8;
 // Hands let go when they are needed for something else.
 for(int i=0;i<l.n;i++){auto& r=l.r[i];if(r.how==Nobody||l.dropped[i]&1)continue;if(r.fear>.17f||r.doll||r.how!=Belted)letFall(l,i);}
 if(l.dropped[0]&128&&l.fear<.05f&&!a.crashed){} // what has gone is gone
 // The wind takes what is in the pockets of the seats, the nearest first.
 if(blows)for(int k=0;k<10;k++){const int j=int(rnd(U(simTick)*13u+U(k)*101u)*l.n);if(j>=l.n||l.dropped[j]&2||!l.firm[j])continue;const V c=A::centreOfSeat[l.model][j];const V w=A::airPull(a,c);if(len(w)<7)continue;l.dropped[j]|=2;const U h=Phys::mix(U(j)*71u+3u);loose(l,rnd(h)<.5f?A::Magazine:rnd(h)<.85f?A::PaperSheet:A::PaperCup,c+V{0,.12f,-facing(l.model,j)*.42f},V{(rnd(h+1)-.5f),1.2f,-.3f},plainly,floorOf(l.model,j));}
 // Lockers hold so much. Hanging against the door, or thrown at it, is what opens them.
 if(g>1.25f||s.q.y.y<.8f||a.tears||l.jolt>2)for(int k=0;k<A::lockerN[l.model];k++){
  if(l.open[k])continue;const auto& e=A::lockers[l.model][k];if(a.snapped&&e.p.z>a.seam-.6f){l.open[k]=2;continue;}const float side=e.p.x<0?-1.f:1.f;const U h=Phys::mix(U(k)*337u+U(l.model)*19u+U(a.livery)*41u);
  if(a.tears&&besideHole(a,e.p,.05f)){l.open[k]=2;continue;} // gone, wall and all
  const V load_=pull+A::airPull(a,e.p)*.5f;const float push=dot(load_,norm(V{-side,-.12f,0}))/9.81f,shake=mx(0,g-3)*.35f,holds=.85f+3.f*rnd(h)*rnd(h+1)+(rnd(h+2)<.35f?9.f:0.f);
  l.strain[k]=mx(0,l.strain[k]+(push+shake>holds?.05f:-.01f));if(l.strain[k]>.12f+.5f*rnd(h+3)&&ab(e.p.z-eye.z)<34)openLocker(l,k,V{});
 }
 // The trolley stands at the back with its brake on. It holds up to a point.
 if(l.trolley==1)for(auto& u:a.walkers)if(u.inside&&!u.outside&&ab(u.local.z-l.cart.z)<.62f&&ab(u.local.x)<.4f&&ab(u.local.y-l.cart.y+.52f)<.6f){l.trolley=2;loose(l,A::Trolley,l.cart+V{0,.012f,0},u.v*.4f,plainly,l.cart.y-A::thingHalf[A::Trolley].y);break;}
 if(l.trolley==1){const float along=ab(pull.z),across=ab(pull.x);if(along>4.6f||across>6.5f||pull.y>-3||l.jolt>4||len(A::airPull(a,l.cart))>12){l.trolley=2;loose(l,A::Trolley,l.cart+V{0,.012f,0},{},plainly,l.cart.y-A::thingHalf[A::Trolley].y);}}
}
static void stirAll(){
 if(!things){things=(Thing*)make<B>(sizeof(Thing)*thingsMost);memset((void*)things,0,sizeof(Thing)*thingsMost);}thingsLoose=0;
 for(int i=0;i<loads;i++)if(load[i].of)stir(load[i],*load[i].of);
 for(int i=0;i<thingsMost;i++){auto& t=things[i];if(!t.used)continue;t.age+=1/60.f;++thingsLoose;if(t.away){if(t.age>(t.quiet>40?45.f:25.f)||away(t.p)>400)t.used=false;else fallOutside(t,1/60.f);continue;}
  auto& l=load[t.load];if(!l.of||!l.part[0].known){t.used=false;continue;}const int n=len(t.v)>5?2:1;for(int k=0;k<n&&!t.away;k++)tumble(l,*l.of,t,l.part[0].pull,1/60.f/n);}
}
static void forget(Load& l){if(things)for(int i=0;i<thingsMost;i++)if(things[i].used&&!things[i].away&&things[i].load==&l-load)things[i].used=false;}
// Where the line of a mask starts, over seat j.
static V maskTop(int m,int j){const V c=A::centreOfSeat[m][j];const auto& k=A::cabin[m];return {c.x,(c.y>.4f&&m==7?A::upDeck+2.44f*A::grown:k.floor+k.ceiling)-.545f,c.z-.18f};}
static bool masked(const Load& l,const Rider& r,int i){return l.masks&&i<l.n&&r.how==Belted&&!r.doll&&!r.hurt&&simTick-l.masks>70+U(rnd(r.who+77)*330)&&rnd(r.who+78)<.9f;}
static void line_(V a,V b,float sag,V down){const V m=(a+b)*.5f+down*sag;A::CrashFX::strut(a,m,.0036f,0xe9ecec,0);A::CrashFX::strut(m,b,.0036f,0xe9ecec,0);}
// Over the mouth of whoever has one on.
static void wearMask(const Load& l,int j,const F::Seen& q,const A::Attitude& Q,V o){
 V at[F::bones];F::Axes t[F::bones],s[F::bones];F::place(q,{},at,t,s);const V f=norm(t[F::Head].x),up=norm(t[F::Head].y),mouth=at[F::Head]+t[F::Head].turn({.118f,.052f,0});
 A::showThing(A::AirMask,{norm(cross(up,-f)),up,-f},mouth+f*.012f);A::showThing(A::MaskBag,{cross(Q.y,-f),Q.y,-f},mouth+f*.062f-up*.085f);line_(o+Q.rotate(maskTop(l.model,j)),mouth+f*.05f,.05f,-up);
}
static void drawThings_(){
 A::nThingsShown=0;if(!things)return;const V eye=camera.eye;const float mixing=clamp(Phys::blend,0,1);(void)mixing;
 for(int i=0;i<loads;i++){auto& l=load[i];if(!l.of||!l.of->exists||!l.part[0].known)continue;const auto& a=*l.of;if(A::awayFrom(a,eye)>A::length(l.model)*.5f+45)continue;const A::CrashFX::Frame f(a,0),f1(a,1),f2(a,A::aftBay);
  auto of_=[&](float z)->const A::CrashFX::Frame&{const int k=partOf(a,z);return k==0?f:k==1?f1:f2;};
  for(int k=0;k<thingsMost;k++){const auto& t=things[k];if(!t.used||t.away||t.load!=i)continue;const V p=f.offset+f.q.rotate(t.p),d=p-eye;const float far=dot(d,d);if(far>(t.kind>=A::RedCase?50.f*50:24.f*24)||!inView(d,.6f,far))continue;A::showThing(t.kind,A::together(f.q,t.q),p);}
  const V in=f.q.inverse(eye-f.offset);if(in.x*in.x+in.y*in.y>A::cabin[l.model].half*A::cabin[l.model].half*1.3f&&!a.tears&&!a.snapped)continue;
  for(int k=0;k<A::lockerN[l.model];k++)if(l.open[k]==1){const auto& e=A::lockers[l.model][k];const auto& g=of_(e.p.z);if(ab(e.p.z-g.q.inverse(eye-g.offset).z)>26||A::emptySkinOf(a,e.p))continue;const float s=e.p.x<0?-1.f:1.f;A::showThing(A::OpenLocker,A::together(g.q,{{s,0,0},{0,1,0},{0,0,s}}),g.offset+g.q.rotate(e.p-V{s*.004f,0,0}));}
  if(l.trolley==1&&!(a.snapped&&l.cart.z>a.seam))A::showThing(A::Trolley,f.q,f.offset+f.q.rotate(l.cart));
  if(l.masks)for(int j=0;j<l.n;j++){const V top=maskTop(l.model,j);if(ab(top.z-in.z)>15||(l.r[j].how==Belted&&masked(l,l.r[j],j))||!l.firm[j]&&A::emptySkinOf(a,top))continue;if(a.snapped&&top.z>a.seam||A::emptySkinOf(a,top))continue;
   const float n=rnd(U(j)*37u+5u),u=(float(simTick-l.masks)-n*40)/60.f;if(u<0)continue;const float w=(top.z-A::cabin[l.model].z0)/(A::cabinEnd[l.model]-A::cabin[l.model].z0)*24-.5f;const int b=int(clamp(w,0,22));const auto &p=l.mask[b],&q=l.mask[b+1];const V d0=p.d+(q.d-p.d)*clamp(w-b,0,1);const V d=norm(d0+V{(n-.5f)*.06f,0,(rnd(U(j)*91u)-.5f)*.06f})*(.46f*mn(1,u*3.4f));
   const V from=f.offset+f.q.rotate(top),to=from+f.q.rotate(d),n_=norm(f.q.rotate(d)),x=norm(cross(f.q.z,n_)+V{.0001f,0,0});A::CrashFX::strut(from,to,.0036f,0xe9ecec,0);const V z=n_;const V y=cross(z,x);A::showThing(A::AirMask,{x,y,z},to+n_*.03f);A::showThing(A::MaskBag,{x,-n_,cross(x,-n_)},to-n_*.07f+x*.03f);}
 }
 for(int k=0;k<thingsMost;k++){const auto& t=things[k];if(!t.used||!t.away)continue;const V d=t.p-eye;const float far=dot(d,d);if(far<(t.kind>=A::RedCase?120.f*120:45.f*45)&&inView(d,.6f,far))A::showThing(t.kind,t.q,t.p);}
}
