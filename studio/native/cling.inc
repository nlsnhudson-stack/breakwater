// Out through the hole, but not gone yet. Whoever is awake catches at the torn edge as
// they go by and hangs there in the wind until the hands give, one and then the other. What
// is behind them on the way is the wing: some fetch up against the front of it, slide over it,
// and hang on to the back. Then they are gone. All of it is worked out in the frame of the
// aircraft, so it makes no difference how fast that is. Part of namespace Aboard.
enum Away:B {Inside,OnRim,Blown,OnWing};
static int clung,winged,slipped,lostHold,clingers;static float clingGap,clingLongest,clingStep;constexpr int clingMost=7;
// The wing as far as a hand or a back is concerned: where it starts and ends, and how high it is, every so far out.
struct WingLine {float lead,trail,top,low;bool there;};
static WingLine wingLine[A::count][2][28];static bool wingLined[A::count];
static float wingStep(int m){return A::span(m)*.5f/28;}
static void lineWings(int m){
 if(wingLined[m])return;wingLined[m]=true;const auto& f=A::fleet[m];const float w=wingStep(m);
 for(int s=0;s<2;s++)for(int k=0;k<28;k++){
  auto& q=wingLine[m][s][k];q={1e6f,-1e6f,-1e6f,1e6f,false};const float x=(k+.5f)*w;
  for(int i=0;i<f.n;i++){const auto& p=f.samples[i];if(p.part!=2+s||ab(ab(p.p.x)-x)>w*.5f+p.r)continue;
   q.there=true;q.lead=mn(q.lead,p.p.z-p.r);q.trail=mx(q.trail,p.p.z+p.r);q.top=mx(q.top,p.p.y+p.r);q.low=mn(q.low,p.p.y-p.r);}
  if(q.there){const float mid=(q.top+q.low)*.5f,thick=mn((q.top-q.low)*.5f,.32f);q.top=mid+thick;q.low=mid-thick;}
 }
}
static bool wingAt(const A::State& a,float x,WingLine& out){
 const int s=x<0?0:1,k=int(ab(x)/wingStep(a.model));if(k<0||k>=28||a.piece[2+s].away||ab(x)>a.spar[2+s].reach-.2f)return false;
 lineWings(a.model);out=wingLine[a.model][s][k];if(!out.there)return false;
 const V by=A::bentWing(a,2+s,{x,(out.top+out.low)*.5f,(out.lead+out.trail)*.5f})-V{x,(out.top+out.low)*.5f,(out.lead+out.trail)*.5f};out.top+=by.y;out.low+=by.y;out.lead+=by.z;out.trail+=by.z;return true;
}
// What they run into out there: the outside of the hull, and the wing.
static int beyond(const Dolls::Doll& d,V mid,V half,Dolls::Near* out,int most_){
 const Owner& w=*(const Owner*)d.owner;const auto& a=*w.l->of;const Part& s=w.l->part[w.part];const V c=s.q.inverse(mid);const float pad=len(half);int n=0;
 auto put=[&](V p,V h,const Phys::Basis& b,float grip){if(n>=most_)return;const V at=s.q.rotate(p),v=cross(s.spin,at);out[n++]={at-v*Dolls::dt,h,v,b,false,grip,false};};
 const float g0=atan2f(c.y,c.x);
 for(int k=-3;k<=3;k++){const float g=g0+k*.24f,x=cosf(g),y=sinf(g),R=A::CabinRush::skin(a.model,c.z,g);if(R<.4f||A::emptySkinOf(a,{x*R,y*R,c.z}))continue;
  put({x*(R-.40f),y*(R-.40f),c.z},{.40f,.13f*R+.03f,pad*.6f+.3f},Phys::Basis{s.q.rotate({x,y,0}),s.q.rotate({-y,x,0}),s.q.z},.12f);}
 const float step_=wingStep(a.model);
 for(int k=-2;k<=2;k++){const float x=c.x+k*step_;WingLine q;if(x*c.x<=0||!wingAt(a,x,q)||c.z+pad<q.lead||c.z-pad>q.trail||c.y-pad>q.top||c.y+pad<q.low)continue;
  put({x,(q.top+q.low)*.5f,(q.lead+q.trail)*.5f},{step_*.5f+.02f,(q.top-q.low)*.5f,(q.trail-q.lead)*.5f},Phys::Basis{s.q.x,s.q.y,s.q.z},.16f);}
 return n;
}
static V wristOf(const Dolls::Doll& d,int j){const int k=F::LowerL+j;return d.p[k]+F::turned(d.q[k],{0,-.17f*d.tall,0});}
static bool armless(const Dolls::Doll& d,int j){return (d.detached>>(F::LowerL+j)&1)!=0;}
static float clearBelow(const A::State& a){const float y=groundY(a.p,160);return y>-900?a.p.y-y:160;}
// Could anybody hang on to this aircraft just now?
static bool clingable(const Load& l,const A::State& a){return !a.grounded&&!a.crashed&&!a.snapped&&clingers<clingMost&&clearBelow(a)>28&&l.part[0].known;}
static void take(Rider& r,int kind){r.away=B(kind);r.awayAt=simTick;r.grit=kind==OnRim?2.1f+3.6f*rnd(r.who+81):1.5f+2.6f*rnd(r.who+82);r.hands.age=0;r.fear=1;}
// Going by the edge: whichever hands can reach it take hold.
static bool catchRim(Load& l,const A::State& a,Rider& r,Dolls::Doll& d,const Part& s){
 if(r.hurt||rnd(r.who+80)>.80f||!clingable(l,a))return false;
 float best[2]={.95f,.95f};V at[2];U got=0;
 for(int j=0;j<2;j++){if(armless(d,j))continue;const V wrist=s.q.inverse(wristOf(d,j));
  for(int i=0;i<a.tears;i++){const auto& h=a.hole[i];if(mx(h.h.y,h.h.z)<.35f||ab(h.p.z-wrist.z)>h.h.z+1.3f)continue;
   for(int k=0;k<20;k++){const float t=k*.31416f,z=h.p.z+sinf(t)*(h.h.z*1.04f+.05f),y=h.p.y+cosf(t)*(h.h.y*1.04f+.05f);const float g=atan2f(y,h.p.x),R=A::CabinRush::skin(a.model,z,g);if(R<.4f)continue;const V p{cosf(g)*(R+.02f),sinf(g)*(R+.02f),z};
    // The front and top edges leave them trailing across the hole, where they are seen.
    const float l_=len(p-wrist)+(z>h.p.z?.10f:0);if(l_>=best[j]||A::emptySkinOf(a,p)||(j&&(got&1)&&len(p-at[0])<.20f))continue;best[j]=l_;at[j]=p;got|=1u<<j;}}}
 if(!got)return false;
 r.hands={};r.hands.mask=got;for(int j=0;j<2;j++){r.hands.point[j]=at[j];r.hands.seat[j]=-1;}
 for(auto& v:d.v)v=v*.30f;d.about=beyond;take(r,OnRim);++clung;return true;
}
static void letLoose(Rider& r){if(r.hands.mask)++lostHold;r.hands={};r.away=Blown;r.awayAt=simTick;}
// Against the wing: over the front of it, or the last of it going by.
static bool catchWing(const A::State& a,Rider& r,const Dolls::Doll& d,const Part& s,V p,V v){
 WingLine q;if(!wingAt(a,p.x,q)||p.y>q.top+1.15f||p.y<q.low-1.15f)return false;const bool front=p.z<q.lead+.75f&&p.z>q.lead-1.0f,back_=p.z>q.trail-.55f&&p.z<q.trail+.80f;if(!front&&!back_)return false;
 const U which=front?1u:2u;if(r.tried&which)return false;r.tried|=B(which);
 ++winged;if(len(v)>24){r.hurt=1;r.fear=1;return false;}if(rnd(r.who+84+which)>(front?.72f:.85f))return false;
 r.hands={};for(int j=0;j<2;j++){if(armless(d,j))continue;const float x=p.x+(j?-.22f:.22f);WingLine e;if(!wingAt(a,x,e))continue;r.hands.point[j]={x,front?e.top:(e.top+e.low)*.5f,front?e.lead+.10f:e.trail-.06f};r.hands.seat[j]=-1;r.hands.mask|=1u<<j;}
 if(!r.hands.mask)return false;take(r,OnWing);return true;
}
// One tick of somebody outside. False once they belong to the world.
static bool outside(Load& l,const A::State& a,Rider& r,Dolls::Doll& d,const Part& s){
 const V p=s.q.inverse(d.p[F::Hips]);const float aft=A::length(a.model)*.5f,out=__builtin_sqrtf(p.x*p.x+p.y*p.y);const float age=(simTick-r.awayAt)/60.f;
 r.at={p.x,p.y-.9f,p.z};r.fear=1;d.about=beyond;Dolls::wake(r.doll);
 if(a.grounded||a.crashed||a.snapped||((simTick+r.who)%15==0&&clearBelow(a)<12)||p.z>aft+2||out>A::span(a.model)*.5f+6||(r.away==Blown&&age>5))return false;
 // Their weight, and the wind the aircraft makes, buffeting as it goes by.
 const V wind=s.q.inverse(a.v)*-1.f,vel=s.q.inverse(d.v[F::Trunk]),rel=wind-vel;V g=s.pull+A::limit(rel*(.0034f*len(rel)),r.away==Blown?46.f:30.f);
 const float beat=simTick*.19f+r.who%17;const float gust=mn(9,.10f*len(wind));g+=V{gust*sinf(beat*1.7f),gust*(.55f+.6f*sinf(beat)),0};d.pull=s.q.rotate(g);d.swift=24;
 d.tone=r.hurt?mn(d.tone,.14f):.95f;
 if(r.hurt&&r.away!=Blown)letLoose(r);
 if(r.away==Blown){catchWing(a,r,d,s,p,vel);return true;}
 auto& h=r.hands;h.age+=1/60.f;const float load_=len(g);h.fatigue+=mx(.35f,load_/17)/60;
 if(r.away==OnRim){for(int j=0;j<2;j++)if(h.mask>>j&1&&A::emptySkinOf(a,h.point[j]))h.mask&=~(1u<<j);} // the edge has gone as well
 else{WingLine q;if(!wingAt(a,h.point[0].x,q))h.mask=0;}
 // One hand first. They look at it, they look at the other.
 if(h.mask==3&&h.fatigue>r.grit*.58f){h.mask&=rnd(r.who+86)<.5f?~1u:~2u;++slipped;}
 if(!h.mask||h.fatigue>r.grit){clingLongest=mx(clingLongest,age);letLoose(r);return true;}
 float gap=0;
 for(int j=0;j<2;j++)if(h.mask>>j&1){
  const V to=s.q.rotate(h.point[j]),spin_=cross(s.spin,to);const int k=F::LowerL+j;const V o=to-wristOf(d,j);gap=mx(gap,len(o));
  const V tug=A::limit(o*26.f+(spin_-d.v[k])*.70f,5.f);d.v[k]+=tug;if(!(d.detached>>(F::UpperL+j)&1))d.v[F::UpperL+j]+=tug*.55f; // the whole arm takes it, not the wrist alone
  // The arm is as long as it is. What hangs from it stops when it is straight.
  const V n_=d.p[F::Trunk]-to;const float far=len(n_),most_=.74f*d.tall;if(far>most_){const V n=n_/far;const float away_=mx(0,dot(d.v[F::Trunk]-spin_,n));const V by=n*-(away_+mn(5.f,(far-most_)*22));for(int b=0;b<int(limbs);b++)if(b<3||b==F::UpperL+j)d.v[b]+=by;else if(b>=F::LegL)d.v[b]+=by*.55f;}
 }
 // A hand pulled off its hold has let go of it, and nobody hangs on by an arm coming out of its joint.
 if((gap>.36f&&age>.30f)||d.jammed>3)letLoose(r);else if(age>.35f)clingGap=mx(clingGap,gap);
 return true;
}
