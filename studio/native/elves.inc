// A single festive encounter. Until commitment the escort can form up
// alongside the player. The final pass is ballistic, so a pilot can evade it.
namespace Elves {
constexpr int Catch=160, Salute=365, Pass=405, Away=573;
struct State {
 V p,v,aim,entry,escape;
 float yaw,pitch,bank;
 // The original model word had a zero high half. Keep the on-disk size
 // and use that half to remember the target airframe across a seat swap.
 int t,k;U modelId:16,slot:16;int age,touched,done;
 Flight::Attitude frame()const{return Flight::basis(yaw,pitch,bank);}
};
static_assert(sizeof(State)==96);
State live,saved;
static float ease(float t){t=clamp(t,0,1);return t*t*(3-2*t);}
static V beside(const Flight::State& a,int t,int side){
 float w=Flight::span(a.model)*.5f;
 float u=ease(float(t)/Catch),beat=t*.036f;
 V local{side*(w+8.5f+(1-u)*14),2.8f+1.1f*sinf(beat)+14*(1-u),175*(1-u)-u*(5+2.4f*cosf(beat)+.22f*Flight::length(a.model))};
 return a.p+a.orient().rotate(local);
}
static bool intact(const Flight::State& a,int k){
 return !a.piece[k].away&&a.spar[k].reach>2&&!a.spar[k].due;
}
static V wingPoint(const Flight::State& a,int k){
 auto& m=Flight::fleet[a.model];
 float best=1e6f,w=a.spar[k].reach;
 V target={w*(k==2?-.72f:.72f),0,0};
 for(int i=0;i<m.n;i++){
  auto& b=m.samples[i];float dist=ab(ab(b.p.x)-w*.74f);
  if(b.part!=k||dist>=best||Flight::fragment(a,b)!=k||Flight::cutOut(a,b))continue;
  best=dist;target=b.p;
 }
 return a.p+a.orient().rotate(target);
}
static void touch(Flight::State& a,V prior,Flight::Attitude oldQ){
 auto& s=live;auto& m=Flight::fleet[a.model];auto q=a.orient();
 if(!intact(a,s.k))return;
 // Two main planes, cowl and landing gear. Transform before and after
 // positions into the player frame and sweep against surviving samples.
 constexpr V body[]={{0,0,-3},{0,0,-1},{0,-.95f,-1},{-5,.84f,-.5f},{-3,.84f,-.5f},{3,.84f,-.5f},{5,.84f,-.5f},{0,.3f,1.4f}};
 float earliest=2;int id=-1;
 for(auto x:body){
  V p=q.inverse(prior+oldQ.rotate(x)-a.p+a.v*(1.f/60));
  V delta=q.inverse(s.p+s.frame().rotate(x)-a.p)-p;
  float dd=mx(dot(delta,delta),1e-8f);
  for(int i=0;i<m.n;i++){
   auto& b=m.samples[i];
   if(b.part!=s.k||Flight::fragment(a,b)!=s.k||Flight::cutOut(a,b))continue;
   float t=clamp(dot(b.p-p,delta)/dd,0,1),r=b.r+(ab(x.x)>1?.42f:.74f);
   V d=p+delta*t-b.p;
   if(dot(d,d)<=r*r&&t<earliest){earliest=t;id=i;}
  }
 }
 if(id<0)return;
 V at=a.p+q.rotate(m.samples[id].p);
 Flight::Bind use(a);Sleigh::clipWing(s.k,at,s.v);
 s.touched=1;Audio::cue(Audio::Tear,at,.94f);notice("Naughty elves   /   Wing contact");
}
#include "mersey_santa.inc"
static void depart(){auto& s=live;s.escape=s.v;s.t=Pass;}
void step(){
 auto& s=live;
 if(!Sleigh::live.crashed||s.done)return;
 if(merseyMode){Noel::patrol();return;}
 if(s.t&&s.t<Salute){
  auto& prior=Flight::at(s.slot);if(prior.exists&&prior.age==1&&!prior.crashed)s={};
 }
 if(!s.t){
  auto eligible=[](const Flight::State& p){
   return p.exists&&!p.grounded&&!p.crashed&&p.p.y>=24&&len(p.v)>=24&&
          (p.pilot||p.walkers[0].inside||p.walkers[1].inside)&&(intact(p,3)||intact(p,2));
  };
  // Follow the aircraft that actually hit the team. For a ground-triggered
  // encounter prefer the first player's aircraft if both are airborne.
  int target=Sleigh::striker>=0?Sleigh::striker:Flight::aboard(0)==&Flight::second?1:0;
  if(!eligible(Flight::at(target)))target^=1;
  if(!eligible(Flight::at(target)))return;
  s.slot=target;
 }
 auto& a=Flight::at(s.slot);
 if(!s.t){
  s.k=intact(a,3)?3:2;
  s.modelId=a.model;s.age=a.age-1;s.p=beside(a,0,s.k==2?-1:1);
  s.yaw=a.yaw;s.pitch=a.pitch;s.v=a.v;
  notice("Sleigh down    /    Something behind you");
 }
 if(s.t<Pass&&(!a.exists||a.age!=s.age+1||a.crashed||a.grounded||a.model!=s.modelId))depart();
 s.age=a.age;int t=++s.t,side=s.k==2?-1:1;
 V prev=s.p;auto oldQ=s.frame();
 if(t<=Salute){
  V target=beside(a,t,side);
  V adjust=target-s.p;
  s.p+=Flight::limit(adjust,(len(a.v)+121)/60);s.v=(s.p-prev)*60;
  if(t==Catch)notice(side>0?"Naughty elves    /    Look right":"Naughty elves    /    Look left");
  if(t==Salute){
   s.entry=s.p;
   s.aim=wingPoint(a,s.k)+a.v*((Pass-Salute)/60.f);
  }
 }else if(t<=Pass){
  float u=float(t-Salute)/(Pass-Salute);
  s.p=s.entry+(s.aim-s.entry)*u;s.v=(s.p-prev)*60;
 }else{
  float u=ease((t-Pass)/81.f);
  V right=Flight::basis(s.yaw,0,0).x;
  s.v=s.escape+right*(side*55*u)+V{0,19+49*u,0};
  s.p+=s.v*(1.f/60);
  if(t>=Away)s.done=1;
 }
 s.yaw=atan2f(s.v.x,-s.v.z);
 s.pitch=atan2f(s.v.y,__builtin_sqrtf(s.v.x*s.v.x+s.v.z*s.v.z));
 s.bank=side*(t>Pass?.73f:t>Salute?-.41f:.15f*sinf(.04f*t));
 if(t>Salute&&t<=Pass){
  touch(a,prev,oldQ);
  if(s.touched||t==Pass)depart();
 }
}
void draw(){
 auto& s=live;if(!s.t||s.done)return;
 if(merseyMode)Noel::streak();
 V d=s.p-camera.eye;
 if(inView(d,10,dot(d,d)))model(s.p,s.frame(),s.t*.513f);
}
}
namespace Holiday {
struct Sample{int tick;Sleigh::State sled;Elves::State escort;};
Sample history[3000];int count,next;
void reset(bool preserve){
 Sleigh::reset();Elves::live={};watching=false;next=0;if(!preserve)count=0;
}
void step(){
 if(replay){
  Sleigh::replayStep();
  while(next<count&&history[next].tick<=simTick){
   Sleigh::live=history[next].sled;Elves::live=history[next++].escort;
  }
  return;
 }
 Sleigh::step(1.f/60);Elves::step();
 auto& s=Sleigh::live;auto& e=Elves::live;
 if((s.disturbed&&!s.grounded)||(e.t&&!e.done)||(!count&&s.grounded)||
    (count&&(s.grounded!=history[count-1].sled.grounded||e.done!=history[count-1].escort.done))){
  if(count==3000){memmove(history,history+1000,2000*sizeof(Sample));count=2000;}
  history[count++]={simTick,s,e};
 }
}
void remember(){Sleigh::remember();Elves::saved=Elves::live;}
void restore(){Sleigh::restore();Elves::live=Elves::saved;}
bool write(H f){return Sleigh::write(f)&&put(f,&Elves::live,sizeof(Elves::State));}
bool read(H f){
 Elves::State s;
 if(!Sleigh::read(f)||!get(f,&s,sizeof s)||U(s.t)>U(merseyMode?Elves::Noel::leave:Elves::Away)||U(s.modelId)>=Flight::count||s.slot>1||
   (s.t&&s.k!=2&&s.k!=3)||U(s.done)>1||U(s.touched)>1||U(s.age)>6048010||
   !(len(s.p)<19000&&len(s.v)<1100&&len(s.entry)<19000&&len(s.aim)<19000&&len(s.escape)<1100&&
   ab(s.yaw)<10&&ab(s.bank)<10&&ab(s.pitch)<10))return false;
 Elves::saved=s;return true;
}
void find(){
 if(Flight::active()){notice("Leave the flight deck or cabin first");return;}
 auto c=Sleigh::chase(true);
 bool nextWatch=!watching;face(c.eye,c.eye+c.dir);watching=nextWatch;
 if(watching)notice("Sleigh cam    /    0 to release    /    Z for fly-by");
}
void flyby(){
 auto& s=Sleigh::live;
 // launch() reserves the other player's current body and removes P1
 // from a shared seat before allocating an independent aircraft.
 bool first=!Flight::book.start[0].valid;int old=Flight::startMode;Flight::startMode=0;Flight::Origin local{};
 if(merseyMode){
  local.player.eye=merseyOrigin+V{-354,368,1895};local.velocity={0,0,-Flight::speed(2)};
 }
 bool placed=Flight::launch06(0,2,false,merseyMode?&local:nullptr);Flight::startMode=old;if(!placed)return;
 auto& a=Flight::forSeat(0);
 if(!s.crashed){
  // Arrange the two paths to graze near the outboard wing. The pilot
  // can turn clear. Match expected altitude without relying on pitch trim.
  constexpr float lead=92.f/60;
  V expected=s.disturbed?s.p+s.v*lead:Sleigh::route(s.age+92);
  float course=s.yaw;
  auto q=Flight::basis(course,0,0);
  a.p=expected+q.z*(Flight::speed(2)*lead-5.f)+q.x*15.85f;
  a.yaw=course;a.pitch=0;
  a.v=-q.z*Flight::speed(2);notice("Santa fly-by    /    Steer to pass clear");
 }else{
  if(merseyMode){
   a.yaw=a.bank=a.pitch=0;a.v=local.velocity;
   Elves::live={};notice("Kingshaven    /    Keep an eye out");
  }else{a.p={0,260,1740};notice("London    /    Keep an eye out");}
 }
 Flight::storeAir(0,a);if(first)Flight::book.start[0]=Flight::book.approach[0];
 user.eye=a.p;user.yaw=a.yaw;
}
}
