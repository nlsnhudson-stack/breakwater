// A wing is a long spring. In the air it carries the aircraft, so it bows up with
// the load on it; on the ground it hangs under its own weight and its fuel. Each
// swings at its own pace: an airliner's slowly, a fighter's hardly at all. Bumps
// in the air, a hard touchdown and a hit all set it swinging, and nothing else does.
struct WingKind {float bow,beat,settle;}; // tip rise for each g, of the half span; swings a second; how fast they die
static constexpr WingKind wingKinds[]={{.004f,7.5f,.30f},{.0085f,4.2f,.30f},{.011f,3.4f,.30f},{.014f,2.8f,.30f},{.010f,3.8f,.30f},{.003f,9.0f,.32f},{.004f,6.0f,.30f},{.013f,2.6f,.30f}};
static float wave(float x){return sinf(x)+.62f*sinf(x*1.87f+1.3f)+.41f*sinf(x*3.31f+4.1f);}
// How bumpy the air is here: more low down over the land and in a wind, a little everywhere.
static float bumpy(const State& a){return .11f+.12f*(1-Road::smooth(60,900,a.p.y))+.05f*(1-Road::smooth(0,140,a.p.y));}
static float gustAt(const State& a,float x){
 const V p=a.p+a.orient().x*x;return bumpy(a)*wave((p.x*.83f+p.z*.56f)*.085f+p.y*.03f)*(.6f+.4f*sinf((p.x-p.z)*.0047f));
}
static V bowUnder(const State& a,int k,float load){
 const auto& w=wingKinds[a.model];const float half=.5f*span(a.model),v=len(a.v)/speed(a.model),side=k==2?-1.f:1.f;const auto& s=a.spar[k];
 const float tip=w.bow*half,held=a.crashed?0:a.grounded?clamp(v*v*3.2f,0,.75f):1.f;
 float g=-.28f*(1-held)*(a.crashed?.6f:1.f);
 if(held>0){const float roll=clamp(a.bankStick*.68f+a.rollRate*.34f,-1,1);
  g+=held*(load+side*roll*.8f+gustAt(a,side*half*.6f)*.45f*clamp(v*v*1.6f,0,1.4f));
  // What has been shot about bends further, and shakes when it is flown fast.
  const float soft=1-clamp(s.health/mx(.2f,s.area),0,1);g*=1+.9f*soft;if(soft>.12f&&!a.grounded)g+=soft*v*v*.5f*sinf(a.age/60.f*6.2832f*w.beat*1.9f+k);}
 g*=clamp(s.area,.15f,1);if(g>2.4f)g=2.4f+(g-2.4f)*.4f; // the last of it is hard to get
 return V{-.022f*w.bow/.05f*g-.020f*side*clamp(a.rollRate,-1,1)*held,tip*g,.10f*tip*mx(0,g)};
}
static V wingBow(const State& a,int k){return bowUnder(a,k,a.grounded||a.crashed?1:clamp(harmOf(a).g,-1.5f,4.2f));}
// The same bumps under the whole aircraft: a nudge up or down, one wing before the other.
static void bump(State& a,float dt){const float v=len(a.v)/speed(a.model),q=clamp(v*v*1.6f,0,1.4f),h=span(a.model)*.3f,heavy=1/(1+span(a.model)*.018f);a.v.y+=gustAt(a,0)*9.81f*.38f*heavy*q*dt;a.rollRate+=(gustAt(a,-h)-gustAt(a,h))*.55f*heavy*q*dt;a.pitchRate+=gustAt(a,0)*.10f*heavy*q*dt;}
static float wingSpring(const State& a){const float w=6.2831853f*wingKinds[a.model].beat;return w*w;}
static float wingDamping(const State& a){return 2*wingKinds[a.model].settle*6.2831853f*wingKinds[a.model].beat;}
// The wheels stop going down before the wings do.
static void wingsLand(State& a,float down){if(!mapMode)return;for(auto& w:a.wings)w.rate.y-=mn(down,9.f)*(1.1f+.05f*span(a.model)*.5f*.25f)*mn(1,wingKinds[a.model].bow*34);}
// Aircraft on their round are moved along a path, but their wings are the same.
static void wingsOnRound(State& a,float dt,float down){
 const float load=1/mx(.5f,cosf(a.bank))+clamp(a.pitchRate*len(a.v)/9.81f,-.4f,.8f);if(down>0)wingsLand(a,down);
 for(int k=2;k<=3;k++){auto& f=a.wings[k-2];if(a.piece[k].away)continue;f.prior=f.bend;f.rate+=(f.set+bowUnder(a,k,load)-f.bend)*(wingSpring(a)*dt);f.rate=f.rate/(1+dt*wingDamping(a));f.bend=limit(f.bend+f.rate*dt,span(a.model)*.045f);f.bend.x=clamp(f.bend.x,-.32f,.32f);}
}
