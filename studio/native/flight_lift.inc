// Regular airborne flight uses the 1.9.3 balance and stall model. Apply
// the world yaw about up and the three control rotations in local axes.
// A detached tip removes proportionally more roll authority than lift.
// Individual panel openings disrupt flow and weaken the remaining shell.
// Normalise area by this model's dimensions. Existing per-wing, engine
// and tail losses are applied independently, including after separation.
static float openArea06(const State& a,int i){
 const auto& t=a.hole[i];V h=t.h;
 if(a.snapped&&t.p.z>=a.seam)return 0;
 float face=4*mx(h.z*h.y,mx(h.z*h.x,h.x*h.y));
 float cover=1;
 auto fraction=[](float distance,float now,float old){
  return clamp(mn(2*mn(old,now),old+now-ab(distance))/(2*mx(.025f,now)),0,1);
 };
 for(int j=0;j<i;j++){
  auto& old=a.hole[j];V gap=t.p-old.p;
  if(a.snapped&&old.p.z>=a.seam)continue;
  cover*=1-fraction(gap.x,h.x,old.h.x)*fraction(gap.y,h.y,old.h.y)*fraction(gap.z,h.z,old.h.z);
 }
 return face*cover;
}
static float breachLoad06(const State& a){
 if(!a.tears)return 0;
 float panel=0;auto& c=cabin[a.model];
 for(int i=0;i<a.tears;i++)panel+=openArea06(a,i);
 float area=mx(4,(cabinEnd[a.model]-c.z0)*c.ceiling*.30f);
 return clamp(.61f*(1-a.spar[0].health)+.62f*panel/(area+.32f*panel),0,1);
}
struct Shake {float yaw,pitch,roll,bias;};
static Shake shaken(const State& a,float pace);
static void bump(State& a,float dt);
static void airborne(State& a,const Spec& s,float dt){
 float v=len(a.v),cruise=speed(a.model),rate=s.rate;
 auto& lw=a.spar[2];auto& rw=a.spar[3];
 auto moment=[](const Spar& w){return w.moment*mn(1,w.health/mx(.001f,w.area));};
 float loss=2-lw.health-rw.health,left=moment(lw),right=moment(rw),bias=right-left;
 float balance=.5f*(left+right),tail=a.spar[1].health;
 float engines=a.engine?(a.model?.5f*(a.spar[4].health+a.spar[5].health):a.spar[4].health):0;
 float asym=a.model?a.spar[5].health-a.spar[4].health:0;
 engines=a.engine?Systems::thrust(a):0;
 asym=a.model&&a.engine?(Systems::power(a,5)-Systems::power(a,4))*a.throttle:0;
 // Outboard turbines stay with their wing panel. A shed outer panel
 // retains the inboard engine until its own pylon fails.
 if(a.model==7){
  float leftPod=a.piece[2].away?0:clamp((lw.reach-23.9f*grown)/(4.4f*grown),0,1);
  float rightPod=a.piece[3].away?0:clamp((rw.reach-23.9f*grown)/(4.4f*grown),0,1);
  // Systems::thrust already includes both outer engines, on the runway
  // as well as in flight. Longer lever arms increase the yaw moment.
  asym=.4f*asym+(a.engine?.6f*a.throttle*(rightPod-leftPod):0.f);
 }
 float breach=breachLoad06(a);
 float authority=clamp(v/(cruise*.49f),.23f,1)*(1-.46f*breach);
 float stall=clamp(((a.model==6?.288f:.335f)/__builtin_sqrtf(mx(.09f,1-.5f*loss))-v/cruise)/.202f,0,1);
 a.held.x=ab(a.pitchStick)>.001f?mn(1,a.held.x+dt*1.92f):0;
 a.held.y=ab(a.rudder)>.001f?mn(1,a.held.y+dt*2.32f):0;
 a.held.z=ab(a.bankStick)>.001f?mn(1,a.held.z+dt*2.73f):0;
 auto q=a.orient();
 // A pilot inspecting the cabin leaves the current bank, climb and power set.
 // Damage, gravity, speed loss and asymmetric moments still act normally.
 const bool crewed=Crew::flying(a);
 bool inspecting=!crewed&&!a.pilot&&(a.walkers[0].inside||a.walkers[1].inside);
 float rollTrim=!crewed&&!inspecting&&ab(a.bankStick)<.05f&&q.y.y>-.6f?-1.92f*q.x.y:0;
 // An unoccupied launch is trimmed to its selected approach angle.
 float pitchTrim=ab(a.pitchStick)<.04f&&a.pilot?
   clamp(q.z.y*2.18f,-.76f,.76f)*q.y.y:0;
 float pitch=(a.pitchStick*(.352f+.696f*a.held.x)*authority*rate+pitchTrim)*(.22f+.78f*tail)-stall*.69f-(1-tail)*.49f;
 float yaw=-a.rudder*(.216f+.649f*a.held.y)*rate*authority*(.14f+.86f*tail)+asym*.307f;
 pitch=pitch*(1-loss*.39f)-loss*.11f;
 yaw+=bias*.135f*authority;
 float ailerons=.5f*(powf(left,1.42f)+powf(right,1.42f));
 // The actual missing hinge controls this axis, independent of overall
 // tail or wing health. Partial loss still allows a cross-controlled turn.
 auto& m=fleet[a.model];
 float pitchTotal=0,pitchLost=0;
 for(U i=0;i<m.spec.joints;i++){
  auto& j=m.joint[i];
  if(j.role!=3)continue;
  bool severed=wing(j.parent)&&(a.piece[j.parent].away||
    ab(Systems::surfaces[a.model][i].p.x)>a.spar[j.parent].reach);
  // The delta has two independent elevons. Losing just one cannot
  // remove the same pitch authority as losing a single main elevator.
  pitchTotal+=ab(j.pitch);
  if(!severed&&!Systems::lost(a,i))continue;
  pitchLost+=ab(j.pitch);
  if(j.yaw!=0)yaw+=a.rudder*(.216f+.649f*a.held.y)*rate*authority*(.14f+.86f*tail)*.94f;
  if(j.bank!=0){
   ailerons=mx(0,ailerons-.49f*powf(j.parent==2?left:right,1.42f));
   if(!severed)bias+=(j.parent==2?1.f:-1.f)*.087f;
  }
 }
 if(pitchTotal>0&&pitchLost>0){
  float fraction=pitchLost/pitchTotal;
  pitch=pitch*(1-.87f*fraction)-.078f*fraction;
 }
 // What the holes do, each where it is.
 const Shake harm=mapMode?shaken(a,v/cruise):Shake{};pitch+=harm.pitch;yaw+=harm.yaw;bias=clamp(bias+harm.bias,-1.6f,1.6f);
 if(mapMode&&inspecting&&!Aboard::ableToFly(a)){rollTrim=.42f*q.x.y+.05f;pitch-=.075f;} // nobody has hold of it
 float trim=balance*(1-.67f*ab(bias))*(1-.36f*breach);if(mapMode&&inspecting)trim=1;
 float roll=-a.bankStick*(.925f+.935f*a.held.z)*authority*rate*ailerons+rollTrim*trim+
            bias*authority*(1.17f+.83f*ab(bias))*(.57f+.43f*rate);
 roll+=harm.roll;
 float gain=1-powf(2.71828183f,-dt*8.2f*rate*(1-.42f*breach));
 a.pitchRate=approach(a.pitchRate,pitch,gain);
 a.rollRate=approach(a.rollRate,-roll,gain);
 a.yawRate=approach(a.yawRate,-yaw,gain);
 V spin=q.rotate({a.pitchRate,-a.yawRate,-a.rollRate});spin.y+=q.x.y*rate*.864f*authority;
 tumble(a.yaw,a.pitch,a.bank,spin,dt);
 V f=forward(a.yaw,a.pitch);
 float desired=cruise*(.16f+a.throttle*(7.f/6.f))*(.09f+.91f*engines)*(1-a.gear*.116f);
 if(a.model==6&&a.gear<.02f){
  float g=clamp((a.throttle-.82f)/.18f,0,1);
  desired+=cruise*.299f*g*g*(3-2*g)*engines;
 }
 float acceleration=(desired-v)*.428f*response[a.model]-8.7f*f.y-(a.braking?21.f:0)-loss*5;
 acceleration-=breach*(1.5f+.078f*v);
 v=clamp(v+acceleration*dt,cruise*.082f,cruise*1.66f);
 float descent=3.1f*breach*breach+stall*17+loss*13+(1-tail)*4.3f+mx(0,-q.y.y)*6;
 descent+=(1-balance)*mx(0,1-q.y.y)*9.8f+loss*loss*2.1f;
 a.sink=approach(a.sink,descent,1-powf(2.71828183f,-dt*1.18f));
 a.v+=(f*v-V{0,a.sink,0}-a.v)*(1-powf(2.71828183f,-dt*6.42f*rate));
 if(a.sink<.01f)a.v=norm(a.v)*v;
 if(mapMode)bump(a,dt);
}
