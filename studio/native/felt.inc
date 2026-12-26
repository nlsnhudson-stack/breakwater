// What somebody aboard feels as down. It comes from how the aircraft really
// moves: gravity, less whatever the floor under them is doing. The turning in
// this game is far quicker than any airliner's, so the part of the motion that
// is plain steering is taken out and put back at the strength it would have:
// a banked turn presses straight into the floor, a hard pull nearly doubles
// their weight, a hard push lifts them off it, and upside down is upside down.
struct Ride {V swing,was,at;const State* of;int age;};
static V specific(const State& a,Ride& r,float dt=1/60.f){
 const auto q=a.orient();const bool fresh=r.of!=&a||a.age<r.age||a.age>r.age+3||len(a.v-r.was)>200||len(a.p-r.at)>40;
 V acc=fresh?V{}:(a.v-r.was)*(1/dt);r.of=&a;r.age=a.age;r.was=a.v;r.at=a.p;
 if(!a.grounded&&!a.crashed){
  const float v=len(a.v),cruise=speed(a.model),rate=fleet[a.model].spec.rate,authority=clamp(v/(cruise*.49f),.23f,1)*(1-.46f*breachLoad06(a));
  V spin=q.rotate({a.pitchRate,-a.yawRate,-a.rollRate});spin.y+=q.x.y*rate*.864f*authority;
  // The path follows the nose a moment later, and so does this.
  const V turn=cross(spin,-q.z*v);if(fresh)r.swing=turn;else r.swing+=(turn-r.swing)*(1-expf(-dt*6.42f*rate));
  acc-=r.swing;acc+=q.y*(clamp(a.pitchRate/(1.048f*rate),-1.2f,1.2f)*15.5f);
  // Engines and air brake here are several times as strong as real ones.
  const V nose=-q.z;const float along=dot(acc,nose);if(ab(along)<45)acc-=nose*(along-along/(1+ab(along)*.34f));
  V level{q.x.x,0,q.x.z};const float l=len(level);if(l>.05f)acc-=level*(9.81f/l*clamp(q.x.y/mx(.3f,q.y.y),-2.5f,2.5f)*Road::smooth(0,.35f,q.y.y));
 }else r.swing={};
 const float most=len(acc);if(most>330)acc=acc*(330/most);
 return q.inverse(acc+V{0,9.81f,0});
}
// The same for each player aboard: which way is up, in the frame of the aircraft,
// and how heavy they are. On the ground and in a wreck it is plain gravity.
static Ride ride07[2];static V stance07[2];static float weight07[2]={1,1};
static V stanceUp(const State& a,int who){return dot(stance07[who],stance07[who])>.25f?stance07[who]:a.orient().inverse({0,1,0});}
// Ahead is where the nose points, along the ground they stand on.
static V aheadOf(V up){V f=V{0,0,-1}+up*up.z;if(dot(f,f)<.0004f)f=V{0,1,0}-up*up.y;return norm(f);}
static void feelStance(State& a,Seat& s,int who,float dt){
 const V plain=a.orient().inverse({0,1,0}),old=stanceUp(a,who);V up;
 if(a.crashed||a.grounded){ride07[who].of=nullptr;up=plain;weight07[who]=1;if(dot(old,up)<.995f){V d=old+(up-old)*.2f;up=len(d)>.05f?norm(d):up;}}
 else{const V g=specific(a,ride07[who],dt);const float w=len(g)/9.81f;weight07[who]+=(clamp(w,0,2.2f)-weight07[who])*.16f;up=old;if(w>.22f){V to=g/(w*9.81f);if(dot(to,old)<-.98f)to=norm(to+V{.2f,0,.1f});up=norm(old+(to-old)*(.11f*mn(1,w*1.6f)));}}
 // Whatever they were looking at, they go on looking at.
 const V f=aheadOf(old),r=cross(f,old);V look=f*cosf(s.yaw)+r*sinf(s.yaw);look-=up*dot(look,up);
 if(dot(look,look)>.01f&&dot(old,up)<.999999f){look=norm(look);const V g=aheadOf(up),h=cross(g,up);const float yaw=atan2f(dot(look,h),dot(look,g));s.yaw+=yaw-s.yaw-6.2831853f*fl((yaw-s.yaw+3.14159265f)/6.2831853f);}
 stance07[who]=up;
}
// Their head, in the world: right, up and back.
static Attitude headOf(const State& a,const Seat& s,float pitch){
 const V up=stanceUp(a,&s==&a.walkers[1]),f=aheadOf(up),r=cross(f,up),d=f*cosf(s.yaw)+r*sinf(s.yaw),side=cross(d,up);const auto q=a.orient();
 const V look=d*cosf(pitch)+up*sinf(pitch);return {q.rotate(side),q.rotate(cross(side,look)),q.rotate(-look)};
}
