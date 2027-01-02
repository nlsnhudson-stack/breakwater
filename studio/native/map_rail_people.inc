// Passengers. Every seat of every train on a Studio map has somebody in it or
// nobody. At each stop some get up and walk out, those waiting on the platform
// walk in through the doors, and trains nobody can see do the same in one go.
// If a train comes off the rails they hold on, and climb out when it lies still.
// Seats are found by the same sums that place them in studio/trains.mjs.
namespace Fares {
using namespace Crowd;using Rail::flatten;
constexpr int room=84,riders=96,cars=Rail::longest;
struct Slot {float x,z,fx,fz;bool stands;};
struct Plan {Slot s[room];int n;};
struct Fare {U who;B how;}; // 0 empty, 1 there, 2 kept for somebody
struct Mover {int k,car,slot;U who;float x,z,fx,fz,pace,stride,wait;B leg;bool out;V was;};
static Plan plans[6];static Fare fares[Rail::most][cars][room];static F::Look (*dressed)[cars][room];static F::Look walking[riders];
static Mover movers[riders];static int moverN;static bool ready,was[Rail::most];static U fright[Rail::most];static float lain[Rail::most][cars];
static int boarded,alighted,escaped,shown;static Soul one;
static float level_(int k){return World::trains[k].kind?.78f:1.12f;}
static float doorAt(int k){return World::trains[k].kind?3.9f:4.6f;}
static Plan& planFor(int k,int c){return plans[World::trains[k].kind*2+(c&&c+1<int(World::trains[k].cars)?1:0)];}
static void lay(){
 if(!dressed)dressed=(F::Look(*)[cars][room])make<B>(sizeof(F::Look)*Rail::most*cars*room);
 static const float L[]={8.7f,8.f,8.4f},W[]={1.38f,1.31f,1.36f},D[]={4.6f,3.9f,3.9f},G[]={1.5f,1.6f,1.6f};
 for(int d=0;d<6;d++){auto& p=plans[d];p.n=0;const int q=d/2;const bool cab=!(d&1);const float l=L[q],w=W[q],door=D[q],gap=G[q],inner=cab?l-(q?2.05f:2.65f)+.30f:l-.15f;
  const float walls[]={-l+.12f,-door-gap/2,-door+gap/2,door-gap/2,door+gap/2,inner};auto put=[&](float x,float z,float fx,float fz,bool up){if(p.n<room)p.s[p.n++]={x,z,fx,fz,up};};
  for(int i=0;i<6;i+=2){if(walls[i+1]-walls[i]<=.9f)continue;const float a=walls[i]+.12f,b=walls[i+1]-.12f;const int n=int((b-a)/(q?.56f:.88f));
   for(int j=0;j<n;j++){const float x=a+(b-a)*(j+.5f)/n;for(int e=-1;e<2;e+=2){if(q)put(x,e*(w-.38f),0,float(-e),false);else for(int s=-1;s<2;s+=2)put(x-(j&1?-.05f:.05f),e*(w-.55f)+s*.225f,j&1?-1.f:1.f,0,false);}}}
  if(q)for(int e=-1;e<2;e+=2)for(int s=-1;s<2;s+=2)if(e*door+s*.95f<inner)put(e*door+s*.95f,s*e*.34f,s*.35f,s*e*.94f,true);
 }
}
static void sit(int k,int c,int i,U who){auto& f=fares[k][c][i];f.who=who;f.how=1;const float r=rnd(who+17);dressed[k][c][i]=F::dress(who,r<.22f?F::Smartly:r<.27f?F::Worker:r<.30f?F::Nurse:F::Civilian);}
static void fill(int k,float part,U salt){for(int c=0;c<int(World::trains[k].cars);c++){auto& p=planFor(k,c);for(int i=0;i<p.n;i++){auto& f=fares[k][c][i];if(f.how)continue;const U h=Phys::mix(U(k)*7919u+U(c)*613u+U(i)*31u+salt);if(rnd(h)<part*(p.s[i].stands?.45f:1))sit(k,c,i,h|1u);}}}
static float crowded(int k){return .34f+.30f*rnd(U(k)*77u+5);}
static void reset(){ready=false;moverN=0;memset(fares,0,sizeof fares);memset(was,0,sizeof was);memset(fright,0,sizeof fright);memset(lain,0,sizeof lain);}
static Actors::State& cab(int k,int c){return Actors::states[Actors::nRoad+Rail::slots[k][c]];}
static int idOf(int k,int c){return Actors::nRoad+Rail::slots[k][c];}
static V inWorld(int k,int c,V q){return Rail::inside(idOf(k,c),q);}
static int face(int k,int c){return Rail::stopOf(k,Rail::target(cab(k,0).bay)).side*(c&&c+1==int(World::trains[k].cars)?-1:1);}
static float half(int k,int c){return Coach::Street::plan(Cars06::merseyFirst+Rail::slots[k][c]).w;}
static Mover* mover(int k,int c,int i,U who,bool out,float wait){if(moverN>=riders)return nullptr;auto& s=planFor(k,c).s[i];auto& m=movers[moverN];m={k,c,i,who,s.x,s.z,s.fx,s.fz,0,0,wait,0,out,{}};walking[moverN]=dressed[k][c][i];++moverN;return &m;}
// Out on the platform: the next place to stand beside a door, across from the rails.
static bool outside(int k,int c,float x,int side,float gap,V& p){auto& a=cab(k,c);const V r={-a.dir.z,0,a.dir.x};p=a.p+a.dir*x+r*(side*(half(k,c)+gap))+V{0,level_(k)+.45f,0};const float y=groundY(p,1.4f);if(y<p.y-.75f)return false;p.y=y;return body(p);}
static void arrive(int k){
 auto& t=World::trains[k];const U salt=simTick;const V at=cab(k,int(t.cars)/2).p;const bool near_=away(at)<72&&ab(at.y+2.5f-eyeOf(0).y)<9;
 for(int c=0;c<int(t.cars);c++){auto& p=planFor(k,c);for(int i=0;i<p.n;i++){auto& f=fares[k][c][i];if(f.how!=1||rnd(f.who+salt*3u)>.30f)continue;
  if(near_&&mover(k,c,i,f.who,true,.2f+3.2f*rnd(f.who+salt)))++alighted;f.how=0;}}
 if(!near_){fill(k,crowded(k)*.42f,salt);return;}
 // Whoever is waiting for this one goes to the nearest door with a place behind it.
 const int stop=Rail::target(cab(k,0).bay),mark=int(t.line)*64+stop;
 for(int j=0;j<count;j++){Soul& s=souls[j];if(s.part!=78||s.held!=mark||s.state!=AtPost)continue;
  int bc=-1,be=1;float best=12*12;for(int c=0;c<int(t.cars);c++)for(int e=-1;e<2;e+=2){const float d=flat2(cab(k,c).p+cab(k,c).dir*(e*doorAt(k))-s.p);if(d<best){best=d;bc=c;be=e;}}if(bc<0)continue;
  auto& p=planFor(k,bc);int slot=-1;float close=1e9f;for(int i=0;i<p.n;i++)if(!fares[k][bc][i].how){const float d=ab(p.s[i].x-be*doorAt(k))+4*rnd(s.seed+U(i)*13u)+(p.s[i].stands?3:0);if(d<close){close=d;slot=i;}}if(slot<0)continue;
  V q;if(!outside(k,bc,be*doorAt(k)+.36f*(rnd(s.seed)-.5f),face(k,bc),.30f,q))continue;
  fares[k][bc][slot].how=2;fares[k][bc][slot].who=s.seed;s.goal=q;s.helped=k;s.patient=U(bc)<<16|U(slot)<<8|U(be>0);s.state=Board;s.since=simTick;s.until=simTick+60*3+U(90*rnd(s.seed+1));s.speed=1.25f+.35f*rnd(s.seed+4);}
}
// Walking up to a train that has come in: see arrive().
static void board(Soul& s){
 if(s.part==77||s.part==78)return; // at Hudson Land: park_people.inc, park_parade.inc
 const int k=s.helped,c=int(s.patient>>16),slot=int(s.patient>>8&255);auto& f=fares[k][c][slot];
 if(!Rail::open(k)||f.how!=2||f.who!=s.seed){if(f.how==2&&f.who==s.seed)f.how=0;s.state=AtPost;s.pace=0;s.since=simTick;return;}
 V d=s.goal-s.p;d.y=0;if(U(simTick)<s.until&&flat2(d)<1.7f*1.7f){s.pace=0;s.f=level(s.f+(level(d)-s.f)*.1f);footing(s);return;} // let them off first
 if(flat2(d)>.30f*.30f&&simTick-s.since<60*9){steer(s,level(d),mn(s.speed,.35f+1.6f*len(d)));footing(s);return;}
 f.how=0;if(moverN<riders&&flat2(d)<1){dressed[k][c][slot]=s.look;auto* m=mover(k,c,slot,s.seed,false,0);auto& a=cab(k,c);const V q=s.p-a.p,r={-a.dir.z,0,a.dir.x};m->x=dot(q,a.dir);m->z=dot(q,r);m->fx=dot(s.f,a.dir);m->fz=dot(s.f,r);m->stride=s.stride;m->pace=s.pace;f.how=2;f.who=s.seed;++boarded;}s.part=99;s.state=Leave;
}
static void go(){
 for(int i=0;i<moverN;){
  Mover& m=movers[i];auto& a=cab(m.k,m.car);bool done=false;auto& s=planFor(m.k,m.car).s[m.slot];const float door=doorAt(m.k)*(m.x<0?-1.f:1.f);const int side=face(m.k,m.car);
  if(!a.committed||away(a.p)>150){if(!m.out){fares[m.k][m.car][m.slot].who=m.who;fares[m.k][m.car][m.slot].how=1;dressed[m.k][m.car][m.slot]=walking[i];}done=true;}
  else if(m.wait>0)m.wait-=1/60.f;
  else{
   // Too late to get off: sit down again.
   if(m.out&&!Rail::open(m.k)&&ab(m.z)<half(m.k,m.car)-.1f){auto& f=fares[m.k][m.car][m.slot];if(f.how){done=true;}else{m.out=false;m.leg=1;f.how=2;f.who=m.who;}}
   V to;if(m.out)to=m.leg==0?V{s.x+(World::trains[m.k].kind?0:s.fx*.42f),0,0}:m.leg==1?V{door,0,0}:V{door,0,side*(half(m.k,m.car)+.62f)};
   else to=m.leg==0?V{door+(m.x-door)*.7f,0,0}:m.leg==1?V{s.x+(World::trains[m.k].kind?0:s.fx*.42f),0,0}:V{s.x,0,s.z};
   V d=to-V{m.x,0,m.z};const float l=len(d);const float want=l<.5f?.6f:1.15f;m.pace+=clamp(want-m.pace,-.08f,.04f);const float step_=mn(l,m.pace/60);
   if(l>.02f){d=d/l;m.x+=d.x*step_;m.z+=d.z*step_;m.fx+=(d.x-m.fx)*.16f;m.fz+=(d.z-m.fz)*.16f;m.stride+=F::stride(step_,m.pace,1);}
   if(l<.06f&&++m.leg==3){done=true;auto& f=fares[m.k][m.car][m.slot];if(!m.out){f.who=m.who;f.how=1;dressed[m.k][m.car][m.slot]=walking[i];}
    else{V p;if(outside(m.k,m.car,m.x,side,.62f,p)&&count<most-10){const V r={-a.dir.z,0,a.dir.x};Soul* n=born(p,level(r*float(side)),Phys::mix(m.who+simTick)&0x3fffffffu|0x20000000u,F::Civilian);if(n){n->seed=m.who;n->look=walking[i];n->threat=p+V{60,0,60};n->stride=m.stride;n->pace=m.pace;toStreet(*n);if(n->state==Leave){n->state=AtPost;n->pose=Phone;carry(*n);n->until=simTick+60*90;}}}}}
  }
  if(done){movers[i]=movers[--moverN];memcpy(&walking[i],&walking[moverN],sizeof(F::Look));}else ++i;
 }
}
// Some are always waiting where the next train will stop.
static void gather(){
 for(int k=0;k<Rail::count;k++){auto& l=Rail::lineOf(k);if(k&&World::trains[k-1].line==World::trains[k].line)continue;for(U i=0;i<l.stops;i++){
  auto& stop=Rail::stopOf(k,int(i));const V mid=Rail::at(l,stop.s);if(away(mid)>85||ab(mid.y+2.6f-eyeOf(0).y)>9)continue;const int mark=int(World::trains[k].line)*64+int(i);int n=0;for(int j=0;j<count;j++)n+=souls[j].part==78&&souls[j].held==mark;
  const int want=6+int(8*rnd(U(mark)*91u+7));if(n>=want||count>most-60)continue;const U h=Phys::mix(U(mark)*131u+U(simTick)*7u);const float s=Rail::mark(k,int(i))-Rail::pitch(k)*int(rnd(h)*World::trains[k].cars)+(rnd(h+1)<.5f?-1:1)*doorAt(k)+3.4f*(rnd(h+2)-.5f);if(l.closed?false:s<1||s>l.length-1)continue;
  const V q=Rail::at(l,s),f=flatten(Rail::at(l,s+1)-q),r=V{-f.z,0,f.x}*float(stop.side);V p=q+r*(half(k,0)+.85f+1.5f*rnd(h+3))+V{0,level_(k)+.5f,0};p.y=groundY(p,1.2f);if(p.y<-900||ab(p.y-q.y-level_(k))>.4f||!body(p))continue;if(U(simTick)>fresh&&seen(p)&&away(p)<70)continue;
  bool tight=false;for(int j=0;j<count;j++)tight|=flat2(souls[j].p-p)<.55f*.55f&&ab(souls[j].p.y-p.y)<1;if(tight)continue;
  const float w=rnd(h+5);Soul* n_=born(p,-r,h&0x3fffffffu|0x20000000u,w<.2f?F::Smartly:w<.25f?F::Worker:F::Civilian);if(!n_)return;n_->part=78;n_->held=mark;n_->state=AtPost;n_->pose=w<.35f?Phone:w<.55f?Look:Wait;n_->f=n_->go=level(-r+f*(.9f*(rnd(h+6)-.5f)));n_->until=0xffffffffu;carry(*n_);if(rnd(h+7)<.4f)n_->look.kit|=F::bit(F::Shopping);
 }}
}
// Those on a train that has come off climb out once it lies still, and run.
static void flee(int k){
 for(int c=0;c<int(World::trains[k].cars);c++){auto& a=cab(k,c);const int id=idOf(k,c);if(!Rail::lost(id)&&!Rail::adrift(k))continue;
  if(ab(a.speed)+ab(a.cruise)>.3f&&Rail::lost(id)){lain[k][c]=0;continue;}lain[k][c]+=1/60.f;const float t=lain[k][c];if(t<1.6f||away(a.p)>130||(simTick+c*5)%14)continue;
  auto& p=planFor(k,c);const int from=int(rnd(U(simTick)+c)*p.n);for(int j=0;j<p.n;j++){const int i=(from+j)%p.n;auto& f=fares[k][c][i];if(f.how!=1)continue;
   const V d=flatten(a.dir),r={-d.z,0,d.x};bool out=false;for(int n=0;n<4&&!out;n++){const float reach_=ab(sinf(a.panic))*1.5f+half(k,c)+.7f+.5f*(n/2);V q=a.p+d*p.s[i].x+r*((n&1?-1.f:1.f)*(f.who&1?-1.f:1.f)*reach_)+V{0,1.8f,0};const float y=groundY(q,4.2f);if(y<q.y-4.1f)continue;q.y=y;if(!body(q)||count>most-40)continue;
    Soul* s=born(q,level(q-a.p),Phys::mix(f.who+simTick)&0x3fffffffu|0x20000000u,F::Civilian);if(!s)return;s->seed=f.who;s->look=dressed[k][c][i];s->threat=a.p;s->fear=1;out=true;++escaped;
    const float luck=rnd(f.who+91);if(luck<.16f){s->state=Down;s->tilt=1;s->hurt=1;s->until=simTick+60*90;++fallen;}else if(luck<.5f){s->state=Down;s->tilt=1;s->until=simTick+60*(1+U(3*luck));}else{s->state=Flee;s->until=simTick+60*9;s->speed=2.6f+1.6f*rnd(f.who+5);++fled;}}
   if(out)f.how=0;break;}}
}
static void alarm(V p,float r){for(int k=0;k<Rail::count;k++)if(len(cab(k,int(World::trains[k].cars)/2).p-p)<r*.6f+20)fright[k]=simTick+60*7;}
static void step(){
 if(!Rail::count)return;if(!ready){ready=true;lay();for(int k=0;k<Rail::count;k++)fill(k,crowded(k),1);}
 for(int k=0;k<Rail::count;k++){const bool now_=Rail::open(k);if(now_&&!was[k])arrive(k);was[k]=now_;if(Rail::adrift(k))flee(k);}
 go();if(simTick%12==0||U(simTick)<fresh)gather();
}
static void draw(){
 shown=0;if(!Rail::count||!ready)return;const float t=Actors::clockTime;
 for(int k=0;k<Rail::count;k++){const bool wild=Rail::adrift(k)||fright[k]>U(simTick);for(int c=0;c<int(World::trains[k].cars);c++){
  auto& a=cab(k,c);V d=a.p+V{0,1.8f,0}-camera.eye;const float dist=dot(d,d);if(!a.committed||dist>58*58||!inView(d,9.f,dist))continue;const V o=inWorld(k,c,{0,0,0}),X=inWorld(k,c,{1,0,0})-o,Y=inWorld(k,c,{0,1,0})-o,Z=inWorld(k,c,{0,0,1})-o;auto& p=planFor(k,c);
  for(int i=0;i<p.n;i++){auto& f=fares[k][c][i];if(f.how!=1)continue;auto& s=p.s[i];const V q=o+X*s.x+Y*level_(k)+Z*s.z,e=q+Y*.95f-camera.eye;const float far=dot(e,e);if(far>55*55||far<.4f*.4f||!inView(e,1.2f,far))continue;auto& look_=dressed[k][c][i];F::Stance g;
   const float tm=t+float(f.who%61);if(s.stands){g=F::stand(t,f.who);if(!wild){const int h=s.z>0;F::reach(g,h,{.06f+.01f*sinf(tm*1.7f),1.70f,.20f},.7f,.4f,1.2f);g.lean=.02f*sinf(tm*1.1f);}}
   else{one.seed=f.who;one.look=look_;one.pose=Sit;one.seat=World::trains[k].kind?.47f:.49f;one.post=0;one.job=F::Civilian;g=F::sit(t,f.who,one.seat);const U how=f.who>>7&7;if(how<3){F::reach(g,1,{.285f,1.165f,.035f},.30f,-1.15f,.9f);F::reach(g,0,{.27f,1.15f,.05f},.35f,-.8f,.7f);g.nod=.42f;g.yaw=0;}else if(how==3){g.lids=1;g.nod=.30f;g.cock=.16f;g.yaw=0;}}
   if(wild){for(int j=0;j<2;j++)F::reach(g,j,{.05f,1.655f,.09f},.4f,.3f,.55f);g.lean=.62f+.04f*sinf(t*19+f.who);g.nod=.5f;g.lids=f.who&1;}
   if((U(simTick)+f.who*7u)%(170u+f.who%130u)<8u)g.lids=1;F::add(q,X*s.fx+Z*s.fz,Y,look_,g,0);++shown;}
  }}
 for(int i=0;i<moverN;i++){Mover& m=movers[i];const V o=inWorld(m.k,m.car,{0,0,0}),X=inWorld(m.k,m.car,{1,0,0})-o,Y=inWorld(m.k,m.car,{0,1,0})-o,Z=inWorld(m.k,m.car,{0,0,1})-o,q=o+X*m.x+Z*m.z+Y*level_(m.k),e=q+Y*.95f-camera.eye;const float far=dot(e,e);if(far>75*75||far<.35f*.35f||!inView(e,1.2f,far))continue;
  const F::Stance g=m.wait>0?F::sit(t,m.who,.48f):F::walk(m.stride,mx(.12f,m.pace),1,m.who,walking[i].woman>.5f);const float l=__builtin_sqrtf(m.fx*m.fx+m.fz*m.fz)+1e-4f;F::add(q,(X*m.fx+Z*m.fz)*(1/l),Y,walking[i],g,0);++shown;}
}
}
