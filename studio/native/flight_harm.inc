// What damage does to the way an aircraft flies. All of it comes from where the
// holes are: they drag on the side they are on, spoil the lift of the wing beside
// them, and take metal out of the tube that carries the tail. Pull too hard on
// what is left, or fly it too fast, and the hole rips further; when too little
// is left to carry the load, the tail goes.
struct Harm {
 const State* of;int model,tears,snapped;V first,last;
 float side,high,spoil,gone;  // drag to the right, to the top, lift lost to the right, most skin missing round any ring
 float weak,at;               // how much of the strength is left where it is weakest, and where that is
 Ride ride;float g,steady;           // the load on it now, in weights
 int torn;bool flew;
};
static Harm harms[24];static int harmAt;
static float breachSize(const State& a){auto& c=cabin[a.model];return mx(4,(cabinEnd[a.model]-c.z0)*c.ceiling*.30f);}
static Harm& harmOf(const State& a){
 Harm* h=nullptr;for(auto& k:harms)if(k.of==&a){h=&k;break;}
 if(!h){h=&harms[harmAt];harmAt=(harmAt+1)%int(sizeof harms/sizeof *harms);*h={};h->of=&a;h->tears=-1;h->g=h->steady=1;}
 if(h->torn>a.age){h->torn=0;h->g=h->steady=1;}
 auto same=[](V x,V y){const V d=x-y;return dot(d,d)<1e-8f;};const V first=a.tears?a.hole[0].p:V{},last=a.tears?a.hole[a.tears-1].p:V{};
 if(h->tears==a.tears&&h->model==a.model&&h->snapped==a.snapped&&same(h->first,first)&&same(h->last,last))return *h;
 if(h->model!=a.model)h->g=h->steady=1;h->model=a.model;h->tears=a.tears;h->snapped=a.snapped;h->first=first;h->last=last;h->side=h->high=h->spoil=h->gone=0;h->weak=1;h->at=0;if(!a.tears)return *h;
 const float r=fleet[a.model].spec.radius,l=length(a.model),size=breachSize(a);float lo=1e9f,hi=-1e9f;
 for(int i=0;i<a.tears;i++){auto& c=a.hole[i];const float face=openArea06(a,i);if(face<=0)continue;const float x=clamp(c.p.x/r,-1,1);h->side+=face*x;h->high+=face*clamp(c.p.y/r,-1,1);h->spoil+=face*x*clamp(1.6f-ab(c.p.z)/(.14f*l),0,1);lo=mn(lo,c.p.z-c.h.z);hi=mx(hi,c.p.z+c.h.z);}
 h->side/=size;h->high/=size;h->spoil/=size;
 // Round the tube, wherever there are holes. Top and bottom carry most of the bending.
 lo=mx(lo,-.42f*l);hi=mn(hi,.36f*l);const float step=mx(.3f,(hi-lo)/60);constexpr int n=40;
 for(float z=lo+step*.5f;z<hi;z+=step){
  float all=0,left=0,skin=0,on=0;for(int k=0;k<n;k++){const float t=k*(6.2831853f/n)-3.14159265f,q=CabinRush::skin(a.model,z,t);if(q<.3f)continue;const V p{cosf(t)*q,sinf(t)*q,z};const float w=q*(.35f+1.3f*sinf(t)*sinf(t));const bool there=!emptySkinOf(a,p);all+=w;skin+=1;if(there)left+=w,on+=1;}
  if(skin<n*.5f)continue;h->gone=mx(h->gone,1-on/skin);
  // The further from the wing, the less hangs on it.
  const float load=powf(clamp(1-ab(z)/(.52f*l),.12f,1),.5f),have=mn(1,powf(left/all,2.2f)/load);if(have<h->weak){h->weak=have;h->at=z;}
 }
 return *h;
}
static float hullLeft(const State& a){return a.tears?harmOf(a).weak:1;}
// Another strip of skin goes, from the edge of the hole that lies nearest to z.
static bool rip(State& a,float z,float size){
 int best=-1;float d=1e9f;for(int i=0;i<a.tears;i++){const float e=ab(a.hole[i].p.z-z)-a.hole[i].h.z;if(e<d)d=e,best=i;}if(best<0)return false;
 const auto h=a.hole[best];const float t=atan2f(h.p.y,h.p.x);const U key=U(a.age)*31u+U(a.tears)*977u+U(a.model);const int from=Phys::noise(key)<.5f?-1:1;
 for(int k=0;k<14;k++){
  // Round the frame first, where the pull is; now and then back along the stringers.
  const float s=(k&1?-from:from)*(.12f+.11f*(k/2)),at=clamp(z+(Phys::noise(key+3)-.5f)*h.h.z*.8f,h.p.z-h.h.z,h.p.z+h.h.z)+(k%5==4?h.h.z*.9f:0);const float w=t+s*3.f,q=CabinRush::skin(a.model,at,w);if(q<.3f)continue;const V p{cosf(w)*q,sinf(w)*q,at};
  if(emptySkinOf(a,p))continue;if(ab(p.x)>.6f*q&&ab(at)<.10f*length(a.model)&&p.y<.2f*q)continue; // not through the wing root
  wound(p,V{size*.62f,size*.62f,size*(.75f+.5f*Phys::noise(key+7))},true);const V at_=a.p+a.orient().rotate(p);Audio::cue(Audio::Tear,at_,.55f);Audio::cue(Audio::Bend,at_,.7f);return true;}
 return false;
}
// Every tick in the air, and once at the moment the wheels meet the ground.
static void suffer(State& a){
 if(!mapMode||a.crashed||a.snapped)return;auto& h=harmOf(a);const float v=len(a.v),pace=v/speed(a.model);
 const V felt=specific(a,h.ride);const float was=h.g;h.g+=(clamp(felt.y/9.81f,-4,6)-h.g)*.25f;h.steady+=(h.g-h.steady)*.05f;(void)was;
 if(a.grounded){h.flew=false;return;}h.flew=true;
 // A wing that has been shot about does not stand much of a pull.
 for(int k=2;k<=3;k++){auto& s=a.spar[k];if(a.piece[k].away||s.due||s.health>.7f)continue;const float over=(ab(h.g)-1)*(1-s.health/mx(.2f,s.area));if(over>.95f){s.station=s.reach*(.38f+.2f*Phys::noise(U(a.age)));s.due=a.age+3;Audio::cue(Audio::Bend,a.p,1);}}
 if(!a.tears)return;
 // A bump in the air is over before a tear has begun to run; a pull is not.
 const float bend=mn(ab(h.g),ab(h.steady)+.35f)/(5.2f*mx(.02f,h.weak)),held=ab(h.steady)/(5.2f*mx(.02f,h.weak)),air=pace*pace*pace*pace*h.gone,ease=.62f-.20f*clamp((ab(h.g)-1.1f)*2,0,1);
 if(bend>1&&h.at>.05f*length(a.model)){if(a.pilot)notice("The tail has broken off");HullSkin::sever(a,h.at);return;}
 if((held>ease||air>.32f)&&a.age-h.torn>=int(clamp(80-90*mx(held-ease,air-.32f),14,80))){h.torn=a.age;if(rip(a,h.at,.34f*fleet[a.model].spec.radius/2+.12f)&&a.pilot)notice(held>ease?"The hull is tearing    /    Ease off":"The hull is tearing    /    Slow down");}
}
static void sufferLanding(State& a,float down){
 if(!mapMode||a.crashed||a.snapped||!a.tears)return;auto& h=harmOf(a);if((1+.42f*down)/(5.2f*mx(.02f,h.weak))>1&&h.at>.05f*length(a.model))HullSkin::sever(a,h.at);
}
static Shake shaken(const State& a,float pace){
 if(!a.tears)return {};auto& h=harmOf(a);const float q=mn(1.8f,pace*pace),open=breachLoad06(a),t=a.age/60.f,rough=mn(1,open*1.5f)*q;
 return {-clamp(h.side,-1.2f,1.2f)*.30f*q+.05f*rough*sinf(t*23+1),clamp(h.high,-1,1)*.10f*q+.085f*rough*(sinf(t*37)+.7f*sinf(t*61+2)),.21f*rough*(sinf(t*29+.6f)+.6f*sinf(t*53)),-clamp(h.spoil,-1,1)*.13f*q};
}
