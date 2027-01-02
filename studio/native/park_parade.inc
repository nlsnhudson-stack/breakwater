// The parade of Hudson Land: a band, two floats with somebody on each, and a troupe behind
// them, always on its way round the main walk. Those on foot are ordinary people (part 78),
// so a bang sends them running like anybody; then the floats stand where they were left until
// nobody is looking. The line and the floats come from Studio (parksets.mjs, parkpack.mjs).
namespace Park {
static void put(V p,V h,U c,U mat,const Pose& a);static void tube(V a,V b,float w,float d,U c,U mat);
struct StepRow {float x,z;};struct FloatRow {int shape,shapes;V c,h;int rider,riders;};
static StepRow* paradeRow;static FloatRow* floatRow;static ShapeRow* floatShape;static SeatRow* floatSeat;
static bool paradeTables(H f){return sizes[13]<=4&&table(f,paradeRow,sizes[12])&&table(f,floatRow,sizes[13])&&table(f,floatShape,sizes[14])&&table(f,floatSeat,sizes[15]);}
namespace Parade {
struct March {float back,side;U job;};
// How far behind the head each one walks, and how far to the side.
static constexpr March march[]={{0,-.95f,F::Bugler},{0,.95f,F::Bugler},{1.9f,-.95f,F::Bugler},{1.9f,.95f,F::Bugler},{3.8f,-.95f,F::Drummer},{3.8f,.95f,F::Drummer},
 {17.5f,-1.1f,F::Pirate},{17.5f,1.1f,F::Pirate},{19.9f,-1.2f,F::Cowboy},{19.9f,1.2f,F::Cowboy},{34.f,-1.f,F::Spaceman},{34.f,1.f,F::Spaceman},{36.2f,-1.1f,F::Mascot},{36.2f,1.1f,F::Mascot},{38.2f,0,F::Clown}};
constexpr int marchers=int(sizeof march/sizeof *march),mostFloats=2;constexpr float floatBack[mostFloats]={10.5f,27.f},walkSpeed=.82f,tail=41;
struct Float {Frame now,was;float hurt;bool gone;F::Look look[4];};
static Float float_[mostFloats];static int floats,line;static float head,speed;static bool out,broken;static U brokenAt;static int lost;
static V pointAt(float s){float u=s;u-=fl(u/line)*line;const int i=int(u)%line,j=(i+1)%line;const float t=u-int(u);return V{paradeRow[i].x+(paradeRow[j].x-paradeRow[i].x)*t,streetOrigin.y,paradeRow[i].z+(paradeRow[j].z-paradeRow[i].z)*t}+V{streetOrigin.x,0,streetOrigin.z};}
static V wayAt(float s){const V d=pointAt(s+1.2f)-pointAt(s-1.2f);return norm(V{d.x,0,d.z}+V{1e-5f,0,0});}
static V placeOf(float back,float side){const float s=head-back;const V d=wayAt(s);return pointAt(s)+V{-d.z,0,d.x}*side;}
static void settle(int i,bool start){
 auto& f=float_[i];const float s=head-floatBack[i];const V a=pointAt(s+2.1f),b=pointAt(s-2.1f);V p=(a+b)*.5f;const float y=C::under(p+V{0,.4f,0},1.5f);p.y=y>-900?y:start?streetOrigin.y+.1f:f.now.p.y;if(!start)p.y=f.now.p.y+clamp(p.y-f.now.p.y,-.02f,.02f);
 const V x=norm(V{a.x-b.x,0,a.z-b.z}+V{1e-5f,0,0});f.was=start?Frame{p,x,{0,1,0},cross(x,V{0,1,0})}:f.now;f.now={p,x,{0,1,0},cross(x,V{0,1,0})};
}
static void blank(){out=broken=false;speed=0;lost=0;floats=mn(mostFloats,int(sizes[13]));line=int(sizes[12]);for(auto& f:float_){f.gone=false;f.hurt=0;}}
// Nobody can see any of where it would stand.
static bool unseen(){for(float b=-4;b<tail;b+=5){const V p=placeOf(b,0);if(C::away(p)<90&&(C::away(p)<32||C::seen(p)))return false;}return true;}
static void dress_(){for(int i=0;i<floats;i++)for(int k=0;k<floatRow[i].riders&&k<4;k++)float_[i].look[k]=F::dress(Phys::mix(U(i*17+k)*977u+5u),U(floatSeat[floatRow[i].rider+k].pose));}
static void set(){
 const bool fresh=U(simTick)<C::fresh;V e=C::eyeOf(0);int k=0;float best=1e9f;for(int i=0;i<line;i+=3){const float l=C::flat2(pointAt(float(i))-e);if(l<best){best=l;k=i;}}
 // Coming towards whoever has just walked in, or somewhere else altogether.
 for(int t=0;t<(fresh?1:6);t++){head=fresh?float(k)-16.f:float((k+line/3+t*line/9)%line);if(!fresh&&!unseen())continue;out=true;broken=false;speed=0;dress_();for(int i=0;i<floats;i++){float_[i].gone=false;float_[i].hurt=0;settle(i,true);}return;}
}
static bool marching(const C::Soul& s){return s.part==78&&(s.state==C::Board||s.state==C::AtPost);}
static void stop(){if(!broken){broken=true;brokenAt=U(simTick);}}
// Somebody, or a car, right in front of a float.
static bool held_;static int barPart,barState,barPose,barPost;
static bool barred(){
 for(int i=0;i<floats;i++){auto& f=float_[i];if(f.gone)continue;for(int w=0;w<1+int(split);w++){const auto& u=w?guest:user;if(!u.mode)continue;const V q=f.now.back(u.eye-f.now.p);if(q.x>2.5f&&q.x<5.2f&&ab(q.z)<1.7f&&q.y<3)return true;}
  bool there_=false;C::around(f.now.at({4.4f,0,0}),1.5f,[&](C::Soul& s){if(s.part==99||s.part==78)return;const V q=f.now.back(s.p-f.now.p);if(q.x<3||q.x>5.6f||ab(q.z)>1.15f||ab(q.y)>1.5f)return;there_=true;barPart=s.part;barState=s.state;barPose=s.pose;barPost=s.post;
   // Whoever had stopped there sees it coming and walks on.
   if(s.part==77&&s.turnNo==Roam&&s.state==C::AtPost)choose(s);});if(there_)return true;}
 return false;
}
static void step(){
 if(line<50||!floats)return;if(!awake_){if(out){out=false;for(int i=0;i<C::count;i++)if(C::souls[i].part==78)C::souls[i].part=77;}return;}
 if(!out){if(simTick%20==0||U(simTick)<C::fresh)set();if(!out)return;}
 static int who[marchers];for(int& w:who)w=-1;for(int i=0;i<C::count;i++){auto& s=C::souls[i];if(s.part!=78)continue;
  // Once frightened or hurt they are out of it, and go about the park like anybody else.
  if(s.state!=C::Board&&s.state!=C::AtPost){stop();s.part=77;s.turnNo=Roam;s.held=0;s.patient=0;continue;}if(s.held>=0&&s.held<marchers&&who[s.held]<0)who[s.held]=i;else s.part=77;}
 if(broken){speed=0;for(int i=0;i<floats;i++)float_[i].was=float_[i].now;for(int w:who)if(w>=0){auto& s=C::souls[w];s.part=77;s.turnNo=Roam;s.held=0;choose(s);}
  if(U(simTick)-brokenAt>60*45&&simTick%30==0){bool clear=true;for(auto& f:float_)clear&=f.gone||C::away(f.now.p)>90||(C::away(f.now.p)>32&&!C::seen(f.now.p));if(clear)out=false;}return;}
 // The whole of it waits for whoever has dropped behind, and for anything in the road.
 float behind=0;for(int k=0;k<marchers;k++)if(who[k]>=0)behind=mx(behind,len(C::souls[who[k]].p-placeOf(march[k].back,march[k].side)));
 if(simTick%6==0)held_=barred();const float want=held_||behind>2.2f?0.f:walkSpeed;speed=chase(speed,want,.9f/60);head+=speed/60;if(head>line)head-=line;
 for(int i=0;i<floats;i++)settle(i,false);
 const bool start=U(simTick)<C::fresh;
 for(int k=0;k<marchers;k++){const V to=placeOf(march[k].back,march[k].side);
  if(who[k]<0){if(C::away(to)>140||!(start||C::away(to)>95||(C::away(to)>30&&!C::seen(to)))||C::count>=C::most-20)continue;V p=to;p.y=C::under(p+V{0,.4f,0},1.5f);if(p.y<-900)continue;
   auto* s=C::born(p,wayAt(head-march[k].back),Phys::mix(U(k)*131u+17u+U(simTick))&0x1fffffffu|0x20000000u,march[k].job);if(!s)continue;s->part=78;s->held=k;s->state=C::Board;s->pose=C::Stand;s->since=simTick;s->pace=speed;s->speed=1;continue;}
  auto& s=C::souls[who[k]];s.state=C::Board;s.pose=C::Stand;const V d=wayAt(head-march[k].back+.6f);V gap=to-s.p;gap.y=0;
  // In step with the line, and a little faster or slower to keep a place in it.
  const float along=dot(gap,d),off=dot(gap,V{-d.z,0,d.x});const float v=clamp(speed+along*.9f,0,1.7f);s.pace+=clamp(v-s.pace,-.05f,.05f);const V way=C::level(d*mx(.25f,v)+V{-d.z,0,d.x}*clamp(off*.9f,-.5f,.5f));C::turnTo(s,way,.10f);s.go=way;const float m=s.pace/60;s.p+=way*m;if(m>.0004f)s.stride+=F::stride(m,mx(.3f,s.pace),s.look.tall);C::footing(s);}
 if(C::away(pointAt(head-tail*.5f))>260)return;
}
// Which side to keep to while it goes by; nothing when it is not near.
static V aside(V p){
 if(!out||broken)return {};for(float b=-9;b<tail;b+=3.f){const float s=head-b;const V q=p-pointAt(s);if(q.x*q.x+q.z*q.z>4.2f*4.2f)continue;const V d=wayAt(s);const V r{-d.z,0,d.x};const float o=dot(q,r);return r*(o<0?-1.f:1.f);}return {};
}
static bool near_by(V p,V& at){if(!out||broken)return false;float best=13*13;for(float b=0;b<tail;b+=3.4f){const V q=placeOf(b,0);const float l=C::flat2(q-p);if(l<best){best=l;at=q;}}return best<13*13;}
// ---- Coming to grief -----------------------------------------------------------------------------
static void wreck(int i,V from,float push){
 auto& f=float_[i];if(f.gone)return;f.gone=true;++lost;stop();auto& q=floatRow[i];const V v=f.now.x*speed;const U h=Phys::mix(simTick+U(i)*71u);
 // In three, so it bursts and does not topple as one.
 const int third=(q.shapes+2)/3;for(int k=0;k<3;k++){const int a=k*third,n=mn(third,q.shapes-a);if(n<=0)break;V c=f.now.at(floatShape[q.shape+a].a)-from;c=norm(c+V{0,.7f,0});loosen(f.now,floatShape+q.shape+a,n,v+c*push*(.35f+.3f*k),{2*Phys::noise(h+k)-1,2*Phys::noise(h+k+3)-1,2*Phys::noise(h+k+6)-1},2.2f);}
 Phys::updateCounts();if(!replay)Audio::cue(Audio::CarCrash,f.now.p,.9f);
 for(int k=0;k<q.riders&&k<4;k++){const auto& r=floatSeat[q.rider+k];const V p=f.now.at(r.p);auto* s=C::born(p,f.now.x,Phys::mix(h+U(k)*31u)&0x1fffffffu|0x20000000u,U(r.pose));if(!s)continue;s->look=f.look[k];s->part=77;s->turnNo=Roam;s->fear=1;s->threat=from;const float y=C::under(p,4);s->floor=y>-900?y:p.y;V o=norm(p-from+V{.01f,.8f,0});C::throwDown(*s,v+o*push*.7f,push);}
}
static float apart(int i,V p){auto& f=float_[i];auto& q=floatRow[i];return __builtin_sqrtf(Phys::dist2(f.now.back(p-f.now.p),q.c,q.h));}
static void struck(V p,float reach,bool blast,V v){if(!out)return;for(int i=0;i<floats;i++){auto& f=float_[i];if(f.gone)continue;const float d=apart(i,p);if(d>reach)continue;f.hurt+=blast?3:reach;stop();if(f.hurt>2.2f)wreck(i,blast?p:p-norm(v+V{0,.01f,0})*2.f,blast?9.f:mn(9.f,2+.35f*len(v)));}}
static bool overlap(V p,V half){if(!out)return false;for(int i=0;i<floats;i++){auto& f=float_[i];if(f.gone)continue;auto& q=floatRow[i];const V c=f.now.at(q.c)-p;if(ab(c.x)+ab(c.z)>8)continue;V n;float d;if(Phys::intersect(c,Phys::Basis{f.now.x,f.now.y,f.now.z},q.h,Phys::flat,half,n,d)&&d>.001f)return true;}return false;}
static bool ray(V o,V d,float& dist,V& n){if(!out)return false;bool hit=false;for(int i=0;i<floats;i++){auto& f=float_[i];if(f.gone)continue;auto& w=floatRow[i];const V a=f.now.back(o-f.now.p),b=f.now.back(d);for(int k=0;k<w.shapes;k++){const auto& s=floatShape[w.shape+k];V q;if(!s.kind&&rayBox(a,b,s.a,s.b,dist,q)){n=f.now.turn(q);hit=true;}}}return hit;}
// ---- To be seen ------------------------------------------------------------------------------------
static void draw(float t){
 if(!out)return;for(int i=0;i<floats;i++){auto& w=float_[i];if(w.gone)continue;auto& q=floatRow[i];const Frame f=between(w.was,w.now,t);const V to=f.at(q.c)-camera.eye;const float d=dot(to,to),far=len(to);if(d>430*430||!inView(to,5,d))continue;const Pose a=posed(f.x,f.y,f.z);const float least=far*.00045f;
  for(int k=0;k<q.shapes;k++){auto& s=floatShape[q.shape+k];if(s.kind){if(s.w>least)tube(f.at(s.a),f.at(s.b),s.w,s.d,s.c,s.mat);}else if(mx(s.b.x,mx(s.b.y,s.b.z))>least)put(f.at(s.a),s.b,s.c,s.mat,a);}
  if(d>150*150)continue;for(int k=0;k<q.riders&&k<4;k++){const auto& r=floatSeat[q.rider+k];const float clock=Actors::clockTime+k*1.3f+i;F::Stance z=F::stand(clock,U(k*7+i));const int m=Moves::mascotWave.get();if(m>=0){const float u=clock/Moves::seconds(m);Moves::play(z,m,u-fl(u),w.look[k].woman>.5f,1,nullptr,k&1);}F::feel(z,F::Happy,clock,U(k),.9f);const V face=norm(f.x*.75f+f.z*((k+i)&1?.75f:-.75f));F::add(f.at(r.p),face,{0,1,0},w.look[k],z,1);++shown;}}
}
}
}
