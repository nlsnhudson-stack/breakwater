// Airport service on the playable Flight::State airframes. Apron::sample
// is the 401 s timetable from gatwick_service.gd. Keep a private clock per
// service so a queue, diversion or broken airframe cannot move another one.
bool extraRunway();
static void wingsOnRound(State& a,float dt,float down);
namespace Airline {
// Four use the runway. The rest only pass over, see `passing` in airfield.mjs.
constexpr int n=10;
constexpr int models[n]={2,3,1,4,2,2,2,2,2,2};
constexpr float initial[n]={361,119,217,21.7f};
constexpr float turnoff=269.f;
// A map's own airport has a longer day: its jets stop at the terminal.
static float holdLine=377.f,period=401.f;
static int modelOf(int i){return U(i)<World::air.jets?inService(int(World::jets[i].model&255u)):models[i];}
static bool passes(int i){return mapMode&&U(i)<World::air.jets&&(World::jets[i].model&256u);}
static bool flies(int i){return mapMode&&U(i)<World::air.jets;}
struct Plan {
 double phase,elapsed;
 V origin,tangent;
 float duration,rate;
 int released,hold,waits,missed,cycles,landings,departures;
};
struct Fleet {
 State jets[n];
 Plan route[n];
 int ticks;
};
Fleet live,saved;
bool released(int i){return U(i)<n&&live.route[i].released!=0;}
void release(int i){
 if(U(i)>=n||released(i))return;
 auto& r=live.route[i];auto& a=live.jets[i];
 r.released=1;r.hold=0;
 // Ownership passes in place. Preserve the exact pose, momentum, control
 // surfaces, wheel deployment, cuts, passengers and spar damage.
 a.assist=0;a.braking=0;
}
static float ease(float a,float b,float x){
 float f=clamp((x-a)/(b-a),0,1);return f*f*(3-2*f);
}
static float cruise(float t){return ease(49,84,t)*(1-ease(154,190,t));}
// A map's flight, straight from its table.
static V mapPath(int i,float t){
 auto& j=World::jets[i];auto* k=World::keys+j.first;t=Apron::wrap(t,period);
 int a=0,b=int(j.count)-1;while(b-a>1){int m=(a+b)/2;if(k[m].t<=t)a=m;else b=m;}
 auto& p=k[a];auto& q=k[b];const float dt=q.t-p.t,u=clamp((t-p.t)/dt,0,1);
 return streetOrigin+p.p+(q.p-p.p)*(u*u*(3-2*u))+(p.v*(1-u)-q.v*u)*(dt*u*(1-u));
}
static V path(int i,float t){
 if(mapMode)return mapPath(i,t);
 V p=Apron::sample(t);
 if(merseyMode){
  // The same aircraft, independent reservations and actual damage model.
  // Expand the airborne circuit over harbour while retaining contact
  // speeds, taxi turns and rotation positions on the new 2.4 km strip.
  float w=cruise(t);
  p=merseyOrigin+V{p.x-2640+2150*w,p.y,-3000+(4005-p.z)*(t>=260?-1.f:1.f)};
 }
 // Different tracks over city. Blend them to a common centre line only
 // outside the terminal area. Derivatives remain continuous at both ends.
 constexpr V offset[n]={{0,0,0},{-110,118,383},{92,-119,-341},{-73,-49,186}};
 return p+offset[i]*cruise(t);
}
static V divert(int i,const Plan& r,float elapsed){
 // Hermite tangents are in metres per second, rather than per path unit.
 // Matching the two endpoints avoids a snap on both entry and rejoin.
 float u=clamp(elapsed/r.duration,0,1),v=1-u;
 V end=path(i,47);
 V exit=(path(i,47.1f)-path(i,46.9f))*5;
 V p=r.origin+(end-r.origin)*(u*u*(3-2*u))+(r.tangent*v-exit*u)*(r.duration*u*v);
 p.y+=3120*u*u*v*v;
 return p;
}
static V position(int i,const Plan& r,float dt){
 if(!r.duration)return path(i,float(r.phase)+dt);
 float t=float(r.elapsed)+dt;
 if(t<0)return path(i,float(r.phase)+t);
 if(t>r.duration)return path(i,47+t-r.duration);
 return divert(i,r,t);
}
static void waveOff(int i){
 auto& r=live.route[i];
 r.origin=path(i,float(r.phase));
 r.tangent=(position(i,r,.1f)-position(i,r,-.1f))*5;
 r.duration=(path(i,47).x-r.origin.x)/92.f;r.elapsed=0;
 r.missed++;r.hold=0;r.rate=1;
}
static float deckHeight(V p,float yaw,const Spec& s){
 auto q=basis(yaw,0,0);
 p.y=.32f;
 float y=runway(p,3.5f);
 for(int k=-1;k<=1;k+=2)y=mx(y,runway(p+q.z*s.axle+q.x*(k*s.track),3.5f));
 // The departure lift and arrival flare start beyond the runway edge.
 // Off-map ground is never allowed to pull an airborne jet below datum.
 return clamp(y,-.62f,.28f);
}
static void place(int i,float dt,bool initialPose){
 auto& a=live.jets[i];auto& r=live.route[i];
 auto& spec=fleet[a.model].spec;
 float t=float(r.phase),sample=.185f;
 V p=position(i,r,0),before=position(i,r,-sample),after=position(i,r,sample);
 V tangent=(after-before)*(.5f/sample);
 float yaw=atan2f(tangent.x,-tangent.z);
 float groundSpeed=__builtin_sqrtf(tangent.x*tangent.x+tangent.z*tangent.z);
 // Standing at the terminal there is no way it is going. Keep the nose still.
 if(mapMode&&groundSpeed<.12f){yaw=a.yaw;if(initialPose)for(int k=1;k<int(period);k++){V d=path(i,t+k)-p;if(ab(d.x)+ab(d.z)>1.5f){yaw=atan2f(d.x,-d.z);break;}}}
 float pitch=atan2f(tangent.y,mx(groundSpeed,1));
 float right=dot(after+before-p*2,V{cosf(yaw),0,sinf(yaw)})/(sample*sample);
 float bank=clamp(atan2f(right*r.rate*r.rate,9.81f),-.48f,.48f)*ease(8,102,p.y);
 const bool over=passes(i);
 bool down=!over&&!r.duration&&(t<=19||t>=234);
 // Rotate on the main wheels before lift, then relax into a level roll.
 if(!r.duration&&!over){
  float lift=ease(16.15f,19.72f,t)*(1-ease(19.72f,22.7f,t));
  float flare=ease(227,233,t)*(1-ease(233,236.8f,t));
  pitch=pitch*(1-flare)+flare*.064f+lift*.091f;
 }
 if(initialPose){a.yaw=yaw;a.bank=bank;a.pitch=pitch;}
 else{
  float d=yaw-a.yaw;
  float change=clamp(atan2f(sinf(d),cosf(d)),-1.08f*dt,1.08f*dt);
  float oldBank=a.bank,oldPitch=a.pitch;
  a.yaw+=change;if(a.yaw>3.141593f)a.yaw-=6.28318531f;if(a.yaw< -3.141593f)a.yaw+=6.28318531f;
  a.yawRate=change/dt;
  a.bank+=clamp(bank-a.bank,-.51f*dt,.51f*dt);
  a.pitch+=clamp(pitch-a.pitch,-.32f*dt,.32f*dt);
  a.rollRate=(a.bank-oldBank)/dt;a.pitchRate=(a.pitch-oldPitch)/dt;
 }
 if(mapMode){const bool met=down&&!a.grounded&&!initialPose;a.grounded=down;wingsOnRound(a,mx(dt,1/240.f),met?1.6f:0.f);}
 a.grounded=down;
 a.gear=1-ease(21,89,p.y);a.gearDown=a.gear>.5f;
 a.braking=!over&&(r.hold||(!r.duration&&t>=234&&t<255));
 a.throttle=over?.73f:r.duration?.96f:t<35?.98f:t<181?.73f:t<234?.36f:r.hold?.05f:.19f;
 a.rpm=initialPose?a.throttle:a.rpm+clamp(a.throttle-a.rpm,-dt*.45f,dt*.65f);
 a.phase+=a.rpm*(a.model?8:47)*dt;if(a.phase>=6.28318531f)a.phase-=6.28318531f;
 a.bankStick=clamp(a.rollRate*1.32f,-1,1);
 a.pitchStick=clamp(a.pitchRate*2.4f,-1,1);
 a.rudder=clamp(a.yawRate*(down?1.8f:.47f),-1,1);
 a.v=tangent*r.rate;
 if(down)a.v.y=0;
 float datum=0;
 if(p.y<4){
  float ground=deckHeight(p,a.yaw,spec);
  datum=(ground+mx(0,sinf(a.pitch))*spec.axle)*(1-ease(.7f,4,p.y));
 }
 a.p=p+V{0,spec.height+datum,0};
 if(merseyMode&&!initialPose){Bind binding(a);strain(dt);}
}
// Test/capture locator; normal traffic only calls it on creation.
void seek(int i,float phase){
 if(U(i)>=n)return;
 auto& a=live.jets[i];auto& r=live.route[i];r={};a={};
 a.exists=a.engine=1;a.model=modelOf(i);
 for(auto& part:a.spar){part.health=part.area=part.moment=1;part.reach=.5f*span(a.model);}
 r.phase=Apron::wrap(phase,period);r.rate=1;
 place(i,0,true);
}
void reset(){
 live={};Apron::blocked=false;
 if(mapMode){holdLine=World::air.jets?World::air.hold:377.f;period=World::air.jets?World::air.period:401.f;}
 else{holdLine=377.f;period=401.f;}
 for(int i=0;i<n;i++){if(flies(i))seek(i,mapMode?World::jets[i].start:initial[i]);else if(!mapMode&&i<4)seek(i,initial[i]);else{live.jets[i].model=models[i];live.route[i].released=1;live.route[i].rate=1;}}
}


// Somebody is about to start from the runway. Whatever is on it, or about to
// be, is put well out on its way round instead.
static void makeWay(){
 for(int i=0;i<n;i++){
  if(released(i)||passes(i)||live.route[i].duration)continue;const float t=float(live.route[i].phase);
  if(!(t<40||t>=holdLine-2||(t>=185&&t<258)))continue;
  float best=60,most=-1;
  for(float to=60;to<150;to+=10){float gap=period;for(int j=0;j<n;j++)if(j!=i&&!released(j)&&!passes(j)){const float d=Apron::wrap(float(live.route[j].phase)-to,period);gap=mn(gap,mn(d,period-d));}if(gap>most+.5f){most=gap;best=to;}}
  seek(i,best);
 }
}
// Runway reservation boundaries are schedule times. Aircraft retain the
// strip through rollout until their tails clear the first taxiway bend.
static bool claimed(const Plan& r){
 // A following arrival at 223 is 11 seconds from touchdown. A departing
 // aircraft at 16 is already rolling and three seconds from lift-off.
 return !r.duration&&!r.released&&(r.phase>=holdLine||r.phase<16||(r.phase>=223&&r.phase<turnoff));
}
static bool incoming(const State& a){
 if(!a.exists)return false;
 if(Apron::protects(a.p))return true;
 if(a.p.y>235||a.v.y>1.5f||ab(a.p.z-Apron::centreZ())>120)return false;
 V q=a.p+a.v*11;
 return Apron::protects(q);
}
static bool crewOnStrip(const State& first,const State& second){
 return Apron::blocked||extraRunway()||incoming(first)||incoming(second)||
  Apron::protects(user.eye)||(split&&Apron::protects(guest.eye));
}
static bool traffic(int i){
 for(int j=0;j<n;j++)if(i!=j){
  auto& r=live.route[j];if(passes(j)&&!released(j))continue;
  if(released(j)){
   if(incoming(live.jets[j]))return true;
  }else if(claimed(r))return true;
 }
 return false;
}
static float taxiRate(int i,const State& first,const State& second,bool occupied){
 auto& a=live.jets[i];auto& r=live.route[i];
 float t=float(r.phase);
 // Start braking before the hold line. The protected side cannot be
 // entered by integrating a fraction of a tick across the line.
 float target=1;
 if(stairBusy[i]&&len(a.v)<.06f)return 0; // the steps are still at its door
 if(t<=holdLine&&occupied)target=clamp((holdLine-t)*.52f,0,1);
 if(t>holdLine&&t<period&&crewOnStrip(first,second))target=0;
 V along=-a.orient().z;
 auto avoid=[&](V p,float extent){
  V rel=p-a.p;
  float d=dot(rel,along);
  if(d<=0||d>131||ab(rel.y)>17||ab(dot(rel,a.orient().x))>span(a.model)*.5f+extent)return;
  float clearance=length(a.model)*.5f+extent+9;
  target=mn(target,clamp((d-clearance)/21,0,1));
 };
 avoid(user.eye,1.2f);if(split)avoid(guest.eye,1.2f);
 if(first.exists)avoid(first.p,.5f*length(first.model));
 if(second.exists)avoid(second.p,.5f*length(second.model));
 for(int j=0;j<n;j++)if(j!=i){
  auto& next=live.jets[j];
  // One standing at its gate on a map is never in the way: the routes past it
  // were measured when the map was made.
  if(mapMode&&!released(j)&&len(next.v)<.05f&&ab(next.p.z-streetOrigin.z-World::air.z)>120)continue;
  avoid(next.p,.5f*length(next.model));
 }
 return target;
}
static float cruiseRate(int i){
 // Meter downwind legs when a diverted service rejoins. Do not change
 // the timetable speed of aircraft in a flare or on a go-around.
 auto& r=live.route[i];
 float nearest=period;
 for(int j=0;j<n;j++)if(i!=j&&!released(j)&&!passes(j)&&!live.route[j].duration){
  float gap=Apron::wrap(float(live.route[j].phase-r.phase),period);
  if(gap>0)nearest=mn(nearest,gap);
 }
 float adjusted=clamp((nearest-47)*.009f,-.21f,0);
 return 1+adjusted*cruise(float(r.phase));
}
// A map's service carries on after a crash: once the wreck is out of mind,
// another jet joins the far side of the circuit in its place.
static int gone[n];
static void relieve(int i){
 auto& a=live.jets[i];
 if(!(a.crashed||a.gearLost||a.grounded)||len(user.eye-a.p)<900||(split&&len(guest.eye-a.p)<900)){gone[i]=0;return;}
 if(++gone[i]<60*40)return;
 // One that only passes over comes back on its own line, out of everybody's sight.
 if(passes(i)){const V p=path(i,float(live.route[i].phase));if(len(p-user.eye)<2600||(split&&len(p-guest.eye)<2600)){live.route[i].phase=Apron::wrap(float(live.route[i].phase)+1/60.f,period);return;}gone[i]=0;seek(i,float(live.route[i].phase));return;}
 for(int j=0;j<n;j++)if(j!=i&&!released(j)&&!passes(j)&&!live.route[j].duration){float gap=Apron::wrap(float(live.route[j].phase)-119,period);if(gap<35||gap>period-35)return;}
 gone[i]=0;seek(i,119);
}
void advance(float dt,const State& first,const State& second){
 if(dt<=0)return;
 if(mapMode)for(int i=0;i<n;i++)if(released(i)&&flies(i))relieve(i);
 ++live.ticks;
 const bool occupied=crewOnStrip(first,second);
 // One owner thread, stable order when two services need the same strip.
 for(int i=0;i<n;i++){
  if(released(i))continue;
  auto& r=live.route[i];auto& a=live.jets[i];
  if(a.crashed||a.breaks||a.gearLost){release(i);continue;}
  ++a.age;
  if(passes(i)){r.phase+=dt;if(r.phase>=period){r.phase-=period;r.cycles++;}place(i,dt,false);continue;}
  bool busy=occupied||traffic(i);
  if(!r.duration&&r.phase>=(occupied?207:223)&&r.phase<233.85&&busy)waveOff(i);
  if(r.duration){
   r.elapsed+=dt;
   if(r.elapsed>=r.duration){
    r.phase=47+r.elapsed-r.duration;
    r.elapsed=0;r.duration=0;
   }
  }else{
   bool taxi=r.phase>=255;
   float target=taxi?taxiRate(i,first,second,busy):cruiseRate(i);
   r.rate+=clamp(target-r.rate,-dt*.74f,dt*.39f);
   if(r.rate<.004f&&target<.004f)r.rate=0;
   auto last=r.phase;
   r.phase+=r.rate*dt;
   if(busy&&last<=holdLine&&r.phase>=holdLine){
    r.phase=holdLine-.0001;r.rate=0;
   }
   if(!r.hold&&taxi&&!r.rate)r.waits++;
   r.hold=taxi&&!r.rate;
   if(last<19&&r.phase>=19)r.departures++;
   if(last<234&&r.phase>=234)r.landings++;
   if(r.phase>=period){r.phase-=period;r.cycles++;}
  }
  place(i,dt,false);
 }
}
// Validate fields used as table indices or divisors before restoring a
// stored route. The released body's damage arrays are checked by Flight.
bool valid(const Fleet& f){
 if(f.ticks<0)return false;
 for(int i=0;i<n;i++){
  auto& r=f.route[i];auto& a=f.jets[i];
  if(a.model!=modelOf(i)||(!a.exists&&flies(i))||U(r.released)>1||U(r.hold)>1)return false;
  if(!(r.phase>=0&&r.phase<period&&r.rate>=0&&r.rate<=1.01f))return false;
  if(!(r.duration==0||(r.duration>=20&&r.duration<80&&r.elapsed>=0&&r.elapsed<r.duration)))return false;
  if(!(len(a.p)<1.e6f&&len(a.v)<1.e5f&&ab(a.yaw)<1.e6f&&ab(a.pitch)<1.e6f&&ab(a.bank)<1.e6f))return false;
  if(r.duration&&!(len(r.origin)<20000&&len(r.tangent)<300))return false;
 }
 return true;
}
} // namespace Airline
