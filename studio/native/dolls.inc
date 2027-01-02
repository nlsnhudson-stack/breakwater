// Falling bodies. Eleven weighted parts, held together at the joints, each of
// which bends only the way a person's does. They are thrown by whatever hits
// them, brace a little, go loose, and lie however they land. Nothing here
// touches the town: what is standing and what is rolling about pushes them, and
// they push nothing.
namespace Dolls {
namespace F=Figures;using F::Spin;using F::limbs;using F::turned;using F::Limb;
constexpr int most=160,busiest=40,steps=10,ballN=34;constexpr float dt=1.f/60,h=dt/steps;
struct Ball {B part;V p;float r;};
struct Joint {B a,b;V pa,pb;bool hinge;float out,front,half,twist,tone;Spin rest;}; // hinge: front to half is how far it opens
struct Build {V com[limbs],soft[limbs];float light[limbs];Ball ball[ballN];Joint joint[limbs-1];V hipsAt;};
struct Near {V c,half,v;Phys::Basis r;bool square;float grip;bool gives;};
struct Doll {
 U detached;bool used,asleep,woman,held,wet;B quiet,sunk,strained;float tall,girth,tone,age,knock,air,swift,steady;U seed,kept,born;V pull;
 V p[limbs],v[limbs],w[limbs],was[limbs],lay[limbs],heldAt;Spin q[limbs],wasQ[limbs],aim[limbs-1],heldTurn;
 // The sums are done from a point close by. Out in the map a place is only good to
 // half a millimetre, and that over a six-hundredth of a second is a third of a metre a second.
 V base,at[limbs];
 // What stands about it when that is not the town: an aircraft cabin.
 int (*about)(const Doll&,V mid,V half,Near* out,int room);const void* owner;float deck; // the floor of it they were on
 int slack_,freeFor,jammed; // a limb caught where it would have to break slips past instead: which, and for how long
 int jam; // how long something has been bending them past what they can take, while they are strapped in
 float flail; // how wildly somebody strapped in throws their arms about
};
struct Order {B from[limbs+1],who[ballN];short up[ballN];}; // up: the next one along towards the middle of the body
static Doll doll[most];static Build build_[2];static Order order;static bool ready;static int awake;static double spent;
static float longGap;static float worstGap,worstBend,worstDeep,longBend,longDeep;static int broke,bentAt; // for the checks
static void prepare(){
 if(ready||!F::build())return;ready=true;using namespace F;
 for(int w=0;w<2;w++){
  auto& b=build_[w];const auto& R=rest[w];const float k=w?.955f:1.f;static constexpr U bone[]={Pelvis,Chest,Head,ArmL,ArmR,ForeL,ForeR,ThighL,ThighR,ShinL,ShinR};
  // Every part is described standing up, with the arms straight down.
  auto stood=[&](U part){V o=R[bone[part]];if(part>=UpperL&&part<=LowerR){const int i=(part-UpperL)&1;o=R[ArmL+i];if(part>=LowerL)o.y-=.285f*k;}return o;};
  struct Weigh {float m;V com;float long_,wide;};const Weigh weigh[]={{14,{0,.02f,0},.20f,.13f},{24,{.0f,.07f,0},.34f,.15f},{6,{.01f,.13f,0},.24f,.12f},{2.4f,{0,-.14f,0},.28f,.055f},{2.4f,{0,-.14f,0},.28f,.055f},{2.0f,{0,-.17f,0},.34f,.055f},{2.0f,{0,-.17f,0},.34f,.055f},{8.5f,{0,-.19f,0},.42f,.085f},{8.5f,{0,-.19f,0},.42f,.085f},{4.8f,{0,-.23f,0},.46f,.07f},{4.8f,{0,-.23f,0},.46f,.07f}};
  for(U i=0;i<limbs;i++){auto& a=weigh[i];b.com[i]=a.com;b.light[i]=1/a.m;const float along=a.m*(a.long_*a.long_/12+a.wide*a.wide*.25f)*1.7f,round=a.m*a.wide*a.wide*.9f;b.soft[i]=i==Hips?V{1/along,1/along,1/along}:V{1/along,1/round,1/along};}
  b.hipsAt=R[Pelvis];int n=0;auto put=[&](U part,V at,float r){b.ball[n++]={B(part),at-b.com[part],r};};auto own=[&](U part,V abs_,float r){put(part,abs_-R[bone[part]],r);};
  for(int i=-1;i<2;i+=2)own(Hips,{0,.93f,i*.075f},.105f);own(Hips,{.01f,1.03f,0},.120f);
  own(Trunk,{0,1.15f,0},.120f);for(int i=-1;i<2;i+=2){own(Trunk,{0,1.31f,i*.075f},.110f);own(Trunk,{-.01f,1.41f,i*.10f},.070f);}
  own(Skull,{.025f,1.665f,0},.125f);own(Skull,{-.01f,1.775f,0},.120f);
  for(int i=0;i<2;i++){put(UpperL+i,{0,-.02f,0},.060f);put(UpperL+i,{0,-.15f,0},.052f);put(UpperL+i,{0,-.285f*k,0},.048f);put(LowerL+i,{0,-.13f,0},.044f);put(LowerL+i,{0,-.25f*k,0},.042f);put(LowerL+i,{.01f,-.345f*k,0},.052f);
   put(LegL+i,{0,-.07f,0},.088f);put(LegL+i,{.004f,-.22f,0},.078f);put(CalfL+i,{0,0,0},.062f);put(CalfL+i,{-.012f,-.21f,0},.055f);put(CalfL+i,{-.045f,-.430f,0},.044f);put(CalfL+i,{.085f,-.500f,0},.038f);}
  if(n!=ballN)fail("doll balls");if(!w){int z=0;for(U q=0;q<limbs;q++){order.from[q]=B(z);for(int i=0;i<ballN;i++)if(b.ball[i].part==q)order.who[z++]=B(i);}order.from[limbs]=B(z);static constexpr short lead[]={2,2,-1, 2,3,4,3,6, 3,8};for(int i=0;i<10;i++)order.up[i]=lead[i];for(int i=0;i<2;i++){const int a=10+i*12;order.up[a]=short(5+2*i);for(int k=1;k<6;k++)order.up[a+k]=short(a+k-1);order.up[a+6]=short(i);for(int k=7;k<12;k++)order.up[a+k]=short(a+k-1);}}
  int j=0;auto tie=[&](U a,U c,V at,bool hinge,float front,float out,float half,float twist,float tone){const V oa=stood(a),oc=stood(c);const Axes id={{1,0,0},{0,1,0},{0,0,1}};b.joint[j++]={B(a),B(c),at-oa-b.com[a],at-oc-b.com[c],hinge,out,front,half,twist,tone,spinOf(F::about(F::about(id,2,front),0,out))};};
  tie(Hips,Trunk,{-.005f,1.09f,0},false,-.24f,0,.72f,.60f,70);tie(Trunk,Skull,{-.012f,1.500f,0},false,-.06f,0,.72f,1.05f,16);
  for(int i=0;i<2;i++){const float o=i?1.f:-1.f;tie(Trunk,UpperL+i,stood(UpperL+i),false,1.0f,-o*.75f,1.62f,1.25f,26);}
  for(int i=0;i<2;i++)tie(UpperL+i,LowerL+i,stood(LowerL+i),true,.03f,0,2.35f,0,14);
  for(int i=0;i<2;i++){const float o=i?1.f:-1.f;tie(Hips,LegL+i,R[ThighL+i],false,.76f,-o*.22f,1.05f,.60f,60);}
  for(int i=0;i<2;i++)tie(LegL+i,CalfL+i,R[ShinL+i],true,-2.35f,0,-.03f,0,40);
 }
}
// Being moved out of the way is not the same as being thrown: the start of the step
// moves too, so nothing is gained by it.
static void shiftSpin(Spin& q,V r){const Spin e=Spin{r.x*.5f,r.y*.5f,r.z*.5f,0}*q;q=F::unit({q.x+e.x,q.y+e.y,q.z+e.z,q.w+e.w});}
static V ease(const Doll& d,const Build& b,int i,V x){const V l=turned(F::back(d.q[i]),x);const V& s=b.soft[i];return turned(d.q[i],{l.x*s.x,l.y*s.y,l.z*s.z});}
static void twist(Doll& d,int i,V r){auto& q=d.q[i];const Spin e=Spin{r.x*.5f,r.y*.5f,r.z*.5f,0}*q;q=F::unit({q.x+e.x,q.y+e.y,q.z+e.z,q.w+e.w});}
static V reached(const Doll& d,int i,V l){return d.at[i]+turned(d.q[i],l);}
// The pose a body is in, as eleven parts.
static void posed(const F::Seen& q,V& hips,Spin* out){V at[F::bones];F::Axes t[F::bones],s[F::bones];F::place(q,{},at,t,s,out);hips=at[F::Pelvis];}
// Where the round parts of a body in that pose are, and how big.
static void ballsOf(const F::Look& look,V hips,const Spin* q,V* c,float* r){
 prepare();const Build& b=build_[look.woman>.5f];const float k=look.tall,girth=mn(1.35f,look.girth);V at[limbs];at[0]=hips+turned(q[0],b.com[0])*k;for(auto& j:b.joint)at[j.b]=at[j.a]+(turned(q[j.a],j.pa)-turned(q[j.b],j.pb))*k;
 for(int i=0;i<ballN;i++){auto& a=b.ball[i];r[i]=a.r*k*(a.part<2?girth:1+(girth-1)*.5f);c[i]=at[a.part]+turned(q[a.part],{a.p.x*k,a.p.y*k,a.p.z*k*(a.part<2?girth:1.f)});}
}
static void ballsNow(const Doll& d,V* c,float* r){
 const Build& b=build_[d.woman];const float k=d.tall;for(int i=0;i<ballN;i++){auto& a=b.ball[i];const float fat=a.part<2?d.girth:1+(d.girth-1)*.5f;r[i]=a.r*k*fat;c[i]=d.p[a.part]+turned(d.q[a.part],{a.p.x*k,a.p.y*k,a.p.z*k*(a.part<2?d.girth:1.f)});}
}
static bool alive(int i){return i>0&&i<=most&&doll[i-1].used;}
static void drop(int i){if(alive(i))doll[i-1].used=false;}
// A loose body in the pose it was last seen in. Zero if there is no room for one more.
static int start(const F::Seen& from,V v,U seed,float tone=1){
 prepare();if(!ready||awake>=busiest)return 0;int k=-1;for(int i=0;i<most;i++)if(!doll[i].used){k=i;break;}if(k<0){U old=~0u;for(int i=0;i<most;i++)if(doll[i].asleep&&!doll[i].held&&U(simTick)-doll[i].kept>3&&doll[i].born<old){old=doll[i].born;k=i;}if(k<0)return 0;}
 Doll& d=doll[k];d={};d.used=true;d.kept=d.born=simTick;d.woman=from.look.woman>.5f;d.tall=from.look.tall;d.girth=mn(1.35f,from.look.girth);d.tone=tone;d.seed=seed;d.pull={0,-9.81f,0};V hips;posed(from,hips,d.q);
 const Build& b=build_[d.woman];d.base={float(fl(hips.x)),float(fl(hips.y)),float(fl(hips.z))};d.at[0]=hips-d.base+turned(d.q[0],b.com[0])*d.tall;
 for(auto& j:b.joint)d.at[j.b]=d.at[j.a]+(turned(d.q[j.a],j.pa)-turned(d.q[j.b],j.pb))*d.tall;
 for(U i=0;i<limbs;i++){d.v[i]=v;d.was[i]=d.p[i]=d.base+d.at[i];d.wasQ[i]=d.q[i];}
 for(int j=0;j<int(limbs)-1;j++)d.aim[j]=F::back(d.q[b.joint[j].a])*d.q[b.joint[j].b];++awake;return k+1;
}
static void wake(int i){if(alive(i)&&doll[i-1].asleep){doll[i-1].asleep=false;doll[i-1].quiet=0;doll[i-1].age=mn(doll[i-1].age,4);++awake;}}
// A knock at one place.
static void hit(int i,V at,V change,float reach=.35f){
 if(!alive(i))return;Doll& d=doll[i-1];wake(i);const Build& b=build_[d.woman];int best=0;float near=1e9f;for(U k=0;k<limbs;k++){const float l=len(d.p[k]-at);if(l<near){near=l;best=int(k);}}
 for(U k=0;k<limbs;k++){const float l=len(d.p[k]-at);const float s=int(k)==best?1.f:clamp(1-l/reach,0,1)*.6f;d.v[k]+=change*s;}
 const V arm=at-d.p[best];d.w[best]+=ease(d,b,best,cross(arm,change))*(.4f/b.light[best]);
}
static void burst(int i,V from,float speed,float reach){
 if(!alive(i))return;Doll& d=doll[i-1];wake(i);for(U k=0;k<limbs;k++){const V o=d.p[k]-from;const float l=len(o),s=clamp(1.15f-l/reach,.12f,1)*(.84f+.32f*Phys::noise(d.seed+k*13u+U(simTick)));V n=norm(o+V{0,.45f*l+.25f,0});d.v[k]+=n*(speed*s);const V lever=d.p[k]-d.p[F::Trunk];
  d.w[k]+=cross(lever,n)*(speed*s*.5f);}
 d.tone=mn(d.tone,.5f);
}
static bool plain(int r){const Box& b=boxes[r];const U m=b.flags&255u;return m!=8&&!Terrain::ignore(r)&&!(mapMode&&(b.flags&4096u))&&mx(b.s.x,mx(b.s.y,b.s.z))>.07f;}
static int gather(const Doll& d,V mid,V half,Near* out,int room){
 int n=0;query(mid,half,[&](int r){if(n>=room||!plain(r))return;const Box& b=boxes[r];out[n++]={b.p,b.s*.5f,{},Phys::flat,true,.62f};});
 Phys::near06(mid,half,[&](int i){auto& b=Phys::bodies[i];if(n>=room)return true;if(!Phys::together(b.p-mid,b.ext+half)||(b.mass<5&&!b.pinned))return false;for(int k=b.first;k>=0&&n<room;k=Phys::parts[k].next){auto& a=Phys::parts[k];const U m=Phys::materialOf(a.src);if(m==8||Phys::volume(a.h)<.0012f)continue;const V at=Phys::world(b,a);if(!Phys::together(at-mid,b.r.extent(a.h)+half))continue;out[n++]={at,a.h,b.asleep||b.pinned?V{}:b.v,b.r,false,.6f};}return false;});
 // Cars: the body, and above it the cabin.
 auto car=[&](V foot,V f,float l,float w,float tall,V v){if(n+2>room)return;V m=foot-mid;if(ab(m.x)>half.x+l+w||ab(m.z)>half.z+l+w||ab(m.y)>half.y+tall)return;f=norm(V{f.x,0,f.z});const Phys::Basis r{f,{0,1,0},{-f.z,0,f.x}};const V at=foot-v*dt;
  if(tall>1.72f){out[n++]={at+V{0,(tall+.30f)*.5f,0},{l,(tall-.30f)*.5f,w},v,r,false,.16f};return;}
  out[n++]={at+V{0,.60f,0},{l,.30f,w},v,r,false,.10f};out[n++]={at+V{0,(tall+.9f)*.5f,0}-f*(l*.10f),{l*.50f,(tall-.9f)*.5f,w*.80f},v,r,false,.10f};};
 for(int i=0;i<Actors::nRoad+Actors::streetCars;i++){const auto& a=Actors::states[i];if(a.hidden||ab(a.p.x-mid.x)>16||ab(a.p.z-mid.z)>16)continue;const U k=Actors::seeds[i].kind;if(Cars06::ship(k))continue;const bool moves=a.committed&&!a.parked;car(a.p,a.dir,Actors::halfLength(k),Actors::halfWidth(k),Actors::shellHeight(k),moves?a.dir*(a.speed*float(a.sign?a.sign:1)):V{});}
 for(int i=0;i<1+int(split);i++){auto& u=i?guest:user;if(u.mode!=2)continue;const V q=motorHalf();const V f=forward(u.yaw);car(u.eye-V{0,1.12f,0},f,mx(q.x,q.z),mn(q.x,q.z),mx(1.35f,q.y*2),f*u.v);}
 return n;
}
struct Touch {short ball,box;B axis;float side;};
// Which face of a block the way from one place to another goes in by, if it does.
static bool entry(V from,V to,V h,int& axis,float& side){
 float a=0,b=1;int by=-1;for(int i=0;i<3;i++){const float o=Phys::axis(from,i),v=Phys::axis(to,i)-o,e=Phys::axis(h,i)-.002f;if(ab(v)<1e-7f){if(ab(o)>=e)return false;continue;}const float k=1/v,x=(-e-o)*k,y=(e-o)*k,n=mn(x,y);if(n>a){a=n;by=i;}b=mn(b,mx(x,y));if(b<=a)return false;}
 if(by<0)return false;axis=by;side=Phys::axis(from,by)<0?-1.f:1.f;return true;
}
#include "reflex.inc"
static void run(Doll& d){
 const Build& b=build_[d.woman];const float k=d.tall;
 // A tenth of a kilometre on, the point moves along with it.
 {const V o=d.p[0]-d.base;if(mx(ab(o.x),mx(ab(o.y),ab(o.z)))>96){const V to={float(fl(d.p[0].x)),float(fl(d.p[0].y)),float(fl(d.p[0].z))},by=to-d.base;for(U i=0;i<limbs;i++){d.at[i]-=by;d.lay[i]-=by;}d.base=to;}}
 V from_[limbs];for(U i=0;i<limbs;i++){d.was[i]=d.p[i];from_[i]=d.at[i];d.wasQ[i]=d.q[i];}
 // ---- What is near ---------------------------------------------------------
 Near box[160];Touch touch[900];V lo{1e9f,1e9f,1e9f},hi=-lo,c[ballN];float r[ballN],going=0;
 for(U i=0;i<limbs;i++)going=mx(going,len(d.v[i])+.3f*len(d.w[i]));
 for(int i=0;i<ballN;i++){auto& a=b.ball[i];const float fat=a.part<2?d.girth:1+(d.girth-1)*.5f;r[i]=a.r*k*fat;c[i]=reached(d,a.part,{a.p.x*k,a.p.y*k,a.p.z*k*(a.part<2?d.girth:1.f)});lo=Phys::least(lo,c[i]-V{r[i],r[i],r[i]});hi=Phys::most(hi,c[i]+V{r[i],r[i],r[i]});}
 const float slackness=.03f+going*dt*1.1f;const V mid=(lo+hi)*.5f+d.base,half=(hi-lo)*.5f+V{1,1,1}*slackness;const int n=d.about?d.about(d,mid,half,box,160):gather(d,mid,half,box,160);int m=0;for(int j=0;j<n;j++)box[j].c-=d.base;
 V torso={};{float k_=0;for(int i=0;i<ballN;i++)if(b.ball[i].part<3){torso+=c[i];k_+=1;}torso=torso/k_;}
 for(int j=0;j<n;j++){auto& a=box[j];const float move=len(a.v)*dt;for(int i=0;i<ballN&&m<900;i++){V l=c[i]-a.c;if(!a.square)l=a.r.back(l);const V gap=Phys::mag(l)-a.half;const float reach=r[i]+slackness+move;if(gap.x>reach||gap.y>reach||gap.z>reach)continue;int ax=0;if(gap.y>gap.x)ax=1;if(gap.z>Phys::axis(gap,ax))ax=2;float side=Phys::axis(l,ax)<0?-1.f:1.f;int u=order.up[i];if(u>=0&&d.detached>>b.ball[i].part&1&&b.ball[u].part!=b.ball[i].part)u=-1; // it no longer follows the body it came from
   if(u>=0){V o=c[u]-a.c;if(!a.square)o=a.r.back(o);entry(o,l,a.half,ax,side);}
  // Half of the back one side of something thin and half the other: all of it goes the way most of it is.
  if(d.owner&&b.ball[i].part<3&&gap.x<0&&gap.y<0&&gap.z<0){V o=torso-a.c;if(!a.square)o=a.r.back(o);const V e=Phys::mag(o)-a.half;ax=0;if(e.y>e.x)ax=1;if(e.z>Phys::axis(e,ax))ax=2;side=Phys::axis(o,ax)<0?-1.f:1.f;}
  touch[m++]={short(i),short(j),B(ax),side};}}
 // The ground itself, wherever it is not made of blocks: grass, slopes, dents.
 float floor_[ballN];V lie[ballN];const bool town=!d.owner;int land[128],lands=0;const int landMost=d.detached?128:24; // a limb that has flown off needs its own ground
 if(town&&mapMode)query(mid,half+V{0,.45f,0},[&](int q){if(boxes[q].flags&4096u&&lands<landMost&&!Terrain::ignore(q))land[lands++]=q;});
 if(town)for(int i=0;i<ballN;i++){
  float y=-1e6f,t;lie[i]={0,1,0};const V c_=c[i]+d.base;const float up=.30f+r[i],down=.25f+r[i]+slackness;for(int a=0;a<lands;a++){const int q=land[a];const Box& g=boxes[q];if(ab(c_.x-g.p.x)>g.s.x*.5f+.001f||ab(c_.z-g.p.z)>g.s.z*.5f+.001f)continue;const float e=World::topAt(q,c_.x,c_.z);if(e>y&&e<c_.y+up){y=e;const V s={(World::topAt(q,c_.x+.05f,c_.z)-World::topAt(q,c_.x-.05f,c_.z))*10,0,(World::topAt(q,c_.x,c_.z+.05f)-World::topAt(q,c_.x,c_.z-.05f))*10};lie[i]=norm(V{-s.x,1,-s.z});}}
  const float g=Terrain::floor(c_+V{0,up,0},up+down,-1000);if(g>y&&g<c_.y+up){y=g;lie[i]={0,1,0};}if(Phys::Mound::count&&Phys::Mound::top(c_.x,c_.z,t)&&t>y&&t<c_.y+up){y=t;lie[i]={0,1,0};}floor_[i]=y-d.base.y;if(y<-1e5f)floor_[i]=-1e6f;}
 const float deep=town&&World::wet?World::under(d.p[1]-V{0,.35f,0},.7f):0;d.wet=deep>.05f;
 // Cabin restraints are solved relative to moving seats. In the street the
 // initial brace releases quickly, leaving the limbs free to follow momentum.
 const bool cabin=d.owner||d.held||d.swift>0;
 const bool aloft=cabin&&d.air>.15f;
 float tone=d.tone*(d.held?1.f:cabin?(aloft?.55f:F::ramp(.95f,.10f,d.age)):F::ramp(.82f,.07f,d.age)*(d.air>.12f?.38f:1.f));
 if(aloft&&d.tone>.3f&&!d.held){const float t=d.age*11;const F::Axes id={{1,0,0},{0,1,0},{0,0,1}};for(int i=0;i<2;i++){const float o=i?1.f:-1.f,u=t+i*2.4f+d.seed%7;d.aim[2+i]=F::spinOf(F::about(F::about(id,2,1.7f+.9f*sinf(u)),0,-o*(.7f+.5f*cosf(u))));d.aim[4+i]=F::spinOf(F::about(id,2,.5f+.4f*sinf(u*.8f)));d.aim[6+i]=F::spinOf(F::about(id,2,.5f+.6f*sinf(t*.8f+i*3.1f)));d.aim[8+i]=F::spinOf(F::about(id,2,-.7f-.5f*sinf(t*.8f+i*3.1f+1)));}}
 // Strapped in and out of their wits: the arms go where they can, the legs kick, and whatever pulls on them pulls.
 if(d.held&&d.flail>.05f){const float t=d.age*8.5f,g=d.flail;const F::Axes id={{1,0,0},{0,1,0},{0,0,1}};for(int i=0;i<2;i++){const float o=i?1.f:-1.f,u=t*(i?1.f:1.13f)+i*2.4f+d.seed%7;d.aim[2+i]=F::spinOf(F::about(F::about(id,2,g*(1.9f+.8f*sinf(u))),0,-o*g*(.45f+.45f*cosf(u*.7f))));d.aim[4+i]=F::spinOf(F::about(id,2,g*(.6f+.5f*sinf(u*1.3f+1))));}}
 reflex(d,tone);
 V p0[limbs];Spin q0[limbs];float hard=0,gapWorst=0,bendWorst=0,deepWorst=0;bool landed=false;int bent=0;// What lies on the ground is soon still.
 const float idle=d.air>(cabin?0.f:.065f)||d.held?0:(cabin?F::ramp(1.f,4.5f,d.age):F::ramp(.9f,3.4f,d.age))*F::ramp(3.5f,.8f,len(d.v[0])),slow=1-(.9f+11*idle)*h,drag=1-7*idle*h;
 auto turnBoth=[&](int a,int c_,V by,float compliance,float most_=1e9f){float g=len(by);if(g<1e-6f)return 0.f;const V n=by/g;const V ia=d.held&&a==0?V{}:ease(d,b,a,n),ib=ease(d,b,c_,n);const float w=dot(n,ia)+dot(n,ib);if(w<1e-9f)return g;const float l=mn(g,most_)/(w+compliance);twist(d,a,ia*-l);twist(d,c_,ib*l);
  // A limb put back within its limits stops there. It does not spring back.
  if(most_<1e8f){const float t=l*w,kept=l*mx(0,1-mx(0,-dot(d.w[c_]-d.w[a],n))*h/t);shiftSpin(q0[a],ia*-kept);shiftSpin(q0[c_],ib*kept);}
  return g;};
 for(int s=0;s<steps;s++){
  for(U i=0;i<limbs;i++){p0[i]=d.at[i];q0[i]=d.q[i];d.v[i]+=d.pull*h;if(deep>0){d.v[i].y+=9.81f*h*mn(1.15f,deep*1.7f);const float g=1-2.6f*h*deep;d.v[i]=d.v[i]*g;d.w[i]=d.w[i]*g;}const float l=len(d.v[i]);if(l>38+d.swift)d.v[i]=d.v[i]*((38+d.swift)/l);const float g=len(d.w[i]);if(g>26)d.w[i]=d.w[i]*(26/g);d.w[i]=d.w[i]*slow;if(idle>0)d.v[i]=d.v[i]*drag;d.at[i]+=d.v[i]*h;twist(d,int(i),d.w[i]*h);}
  if(d.held){const float u=float(s+1)/steps;d.at[0]=from_[0]+(d.heldAt-d.base-from_[0])*u;d.q[0]=F::between(d.wasQ[0],d.heldTurn,u);}
  // ---- Joints: how far they bend, then that they hold ------------------------
  for(int j=0;j<int(limbs)-1;j++){
   auto& a=b.joint[j];if(d.detached>>a.b&1)continue;Spin &qa=d.q[a.a],&qb=d.q[a.b];
   if(tone>.01f){const Spin e=qa*d.aim[j]*F::back(qb);const float o=e.w<0?-2.f:2.f;turnBoth(a.a,a.b,V{e.x,e.y,e.z}*o,1/(a.tone*tone*k*h*h));}
   if(a.hinge){
    const float cap=(len(d.w[a.b]-d.w[a.a])+(cabin?160:80))*h;const V za=turned(qa,{0,0,1}),zb=turned(qb,{0,0,1});turnBoth(a.a,a.b,cross(zb,za),0,cap);
    const V xa=turned(qa,{1,0,0}),xb=turned(qb,{1,0,0}),z=turned(qa,{0,0,1});float t=atan2f(dot(cross(xa,xb),z),dot(xa,xb));
    // Bent the wrong way right round is a knee past straight, not one shut tight.
    if(a.half<0&&t>1.9f)t-=6.2831853f;if(a.half>0&&t<-1.9f)t+=6.2831853f;const float over=t<a.front?a.front-t:t>a.half?a.half-t:0;if(over!=0){turnBoth(a.a,a.b,z*over,0,cap);if(s==steps-1&&ab(over)>bendWorst){bendWorst=ab(over);bent=j;}}
   }else{
    const float cap=(len(d.w[a.b]-d.w[a.a])+(cabin?160:80))*h;const Spin mean=qa*a.rest;const V ya=turned(mean,{0,1,0}),yb=turned(qb,{0,1,0});const V x=cross(yb,ya);const float sn=len(x),t=atan2f(sn,dot(ya,yb));if(t>a.half&&sn>1e-4f){turnBoth(a.a,a.b,x*((t-a.half)/sn),0,cap);if(s==steps-1&&t-a.half>bendWorst){bendWorst=t-a.half;bent=j;}}
    Spin e=F::back(d.q[a.a]*a.rest)*d.q[a.b];if(e.w<0)e={-e.x,-e.y,-e.z,-e.w};const float u=2*atan2f(e.y,e.w),over=u<-a.twist?-a.twist-u:u>a.twist?a.twist-u:0;if(over!=0&&t<2.6f)turnBoth(a.a,a.b,turned(d.q[a.b],{0,1,0})*over,0,.12f);
   }
  }
  const int rounds=!cabin&&going>24.f?5:2;
  for(int round=0;round<rounds;round++)for(int j=0;j<int(limbs)-1;j++){
   auto& a=b.joint[j];if(d.detached>>a.b&1)continue;const V ra=turned(d.q[a.a],a.pa*k),rb=turned(d.q[a.b],a.pb*k);const V g=d.at[a.b]+rb-d.at[a.a]-ra;const float l=len(g);if(round==rounds-1&&s==steps-1)gapWorst=mx(gapWorst,l);if(l<1e-6f)continue;const V n=g/l;
   const bool still=d.held&&a.a==0;const V ta=still?V{}:ease(d,b,a.a,cross(ra,n)),tb=ease(d,b,a.b,cross(rb,n));const float wa=still?0:b.light[a.a]+dot(cross(ra,n),ta),wb=b.light[a.b]+dot(cross(rb,n),tb),q=l/(wa+wb);
   if(!still){d.at[a.a]+=n*(q*b.light[a.a]);twist(d,a.a,ta*q);}d.at[a.b]-=n*(q*b.light[a.b]);twist(d,a.b,tb*-q);
  }
  // ---- Out of whatever they have run into -------------------------------------
  auto local=[&](int i){auto& a=b.ball[i];return V{a.p.x*k,a.p.y*k,a.p.z*k*(a.part<2?d.girth:1.f)};};
  auto push=[&](int i,V n,float deep_,float mu,V carried){
   const int q=b.ball[i].part;if(d.held&&q==0)return;const V l=local(i);const V a=turned(d.q[q],l)-n*r[i],before=p0[q]+turned(q0[q],l);const V now=d.at[q]+turned(d.q[q],l);V move=now-before-carried;const float in=mx(0,-dot(move,n));deep_=mn(deep_,in+mn(2.6f*h,mx(0,deep_-in-.002f)*.2f));const float kept=deep_>1e-7f?mx(0,1-in/deep_):0;if(q<3||in/h>hard)hard=mx(hard,in/h);
   const V t=cross(a,n),it=ease(d,b,q,t);const float w=b.light[q]+dot(t,it),g=deep_/w;d.at[q]+=n*(g*b.light[q]);twist(d,q,it*g);p0[q]+=n*(g*kept*b.light[q]);shiftSpin(q0[q],it*(g*kept));landed=true;
   move=d.at[q]+turned(d.q[q],l)-(p0[q]+turned(q0[q],l))-carried;move-=n*dot(move,n);const float s_=len(move);if(s_<1e-7f)return;const V u=move/s_,tu=cross(a,u),iu=ease(d,b,q,tu);const float wu=b.light[q]+dot(tu,iu),f=mn(s_,mu*deep_)/wu;d.at[q]-=u*(f*b.light[q]);twist(d,q,iu*-f);
  };
  for(int e=0;e<m;e++){
   auto& g=touch[e];auto& a=box[g.box];if(d.freeFor>0&&(a.gives||(d.slack_>>b.ball[g.ball].part&1)))continue;const V at=a.c+a.v*(h*(s+1)),cc=reached(d,b.ball[g.ball].part,local(g.ball));V l=cc-at;if(!a.square)l=a.r.back(l);const V gap=Phys::mag(l)-a.half;const float R=r[g.ball];
   if(g.side*Phys::axis(l,g.axis)-Phys::axis(a.half,g.axis)<-.002f){ // round a corner: that is the side it is on now
    int o=g.axis;float best=0;for(int x=0;x<3;x++)if(x!=g.axis&&Phys::axis(gap,x)>best){best=Phys::axis(gap,x);o=x;}if(o!=g.axis){g.axis=B(o);g.side=Phys::axis(l,o)<0?-1.f:1.f;}}
   if((g.axis!=0&&gap.x>R)||(g.axis!=1&&gap.y>R)||(g.axis!=2&&gap.z>R)||g.side*Phys::axis(l,g.axis)-Phys::axis(a.half,g.axis)>R)continue;V n;float depth;const float out=g.side*Phys::axis(l,g.axis)-Phys::axis(a.half,g.axis);
   const bool through=out<-2*Phys::axis(a.half,g.axis)&&(g.axis==0||gap.x<=0)&&(g.axis==1||gap.y<=0)&&(g.axis==2||gap.z<=0);if(through||(gap.x<=0&&gap.y<=0&&gap.z<=0)){n={};(&n.x)[g.axis]=g.side;depth=R-out;}
   else{V q=l-V{clamp(l.x,-a.half.x,a.half.x),clamp(l.y,-a.half.y,a.half.y),clamp(l.z,-a.half.z,a.half.z)};const float o=len(q);if(o>=R||(out<-2*Phys::axis(a.half,g.axis)&&!through))continue;if(out<0&&o<1e-5f){n={};(&n.x)[g.axis]=g.side;depth=R-out;}else{n=q/o;depth=R-o;}}
   if(!a.square)n=a.r.turn(n);deepWorst=mx(deepWorst,s==steps-1&&dot(a.v,a.v)<.01f?depth-.02f:0);push(g.ball,n,depth,a.grip,a.v*h);
   // Nobody rides along on a roof: it is smooth, it sways, and off the side they go.
   if(!a.square&&n.y>.6f&&a.grip<.2f&&dot(a.v,a.v)>4){const int q=b.ball[g.ball].part;d.at[q]+=a.r.z*((l.z<0?-9.f:9.f)*h*h);}
  }
  if(town)for(int i=0;i<ballN;i++){if(floor_[i]<-1e5f)continue;const V cc=reached(d,b.ball[i].part,local(i));const V n=lie[i];const float y=floor_[i]-(n.x*(cc.x-c[i].x)+n.z*(cc.z-c[i].z))/n.y,depth=r[i]-(cc.y-y)*n.y;if(depth>0&&depth<.6f)push(i,n,depth,.68f,{});}
  // ---- Out of each other --------------------------------------------------------
  {static constexpr B pair[][2]={{F::LowerL,F::Trunk},{F::LowerR,F::Trunk},{F::LowerL,F::Hips},{F::LowerR,F::Hips},{F::LowerL,F::Skull},{F::LowerR,F::Skull},{F::UpperL,F::Skull},{F::UpperR,F::Skull},{F::LegL,F::LegR},{F::CalfL,F::CalfR},{F::CalfL,F::LegR},{F::CalfR,F::LegL},{F::LowerL,F::LowerR},{F::LegL,F::Trunk},{F::LegR,F::Trunk},{F::CalfL,F::Hips},{F::CalfR,F::Hips},{F::LowerL,F::LegL},{F::LowerR,F::LegR},{F::CalfL,F::Trunk},{F::CalfR,F::Trunk}};
   V cc[ballN];{for(int i=0;i<ballN;i++)cc[i]=reached(d,b.ball[i].part,local(i));
    for(auto& q:pair){if(dot(d.at[q[0]]-d.at[q[1]],d.at[q[0]]-d.at[q[1]])>.62f*k*k)continue;for(int x=order.from[q[0]];x<order.from[q[0]+1];x++)for(int y=order.from[q[1]];y<order.from[q[1]+1];y++){const int i=order.who[x],j=order.who[y];const V g=cc[i]-cc[j];const float want=(r[i]+r[j])*.86f,l2=dot(g,g);if(l2>=want*want||l2<1e-8f)continue;const float l=__builtin_sqrtf(l2);const V n=g/l;const V ra=turned(d.q[q[0]],local(i))-n*r[i],rb=turned(d.q[q[1]],local(j))+n*r[j];const V ia=ease(d,b,q[0],cross(ra,n)),ib=ease(d,b,q[1],cross(rb,n));const bool still=d.held&&q[1]==0;const float wa=b.light[q[0]]+dot(cross(ra,n),ia),wb=still?0:b.light[q[1]]+dot(cross(rb,n),ib),come=mx(0,-dot(reached(d,q[0],local(i))-reached(d,q[1],local(j))-(p0[q[0]]+turned(q0[q[0]],local(i))-p0[q[1]]-turned(q0[q[1]],local(j))),n)),out_=mn(want-l,come+mn(1.2f*h,mx(0,want-l-come-.004f)*.10f)),f=out_/(wa+wb),kept=out_>1e-7f?mx(0,1-come/out_):0;const V ma=n*(f*b.light[q[0]]);d.at[q[0]]+=ma;p0[q[0]]+=ma*kept;twist(d,q[0],ia*f);shiftSpin(q0[q[0]],ia*(f*kept));if(!still){const V mb=n*(f*b.light[q[1]]);d.at[q[1]]-=mb;p0[q[1]]-=mb*kept;twist(d,q[1],ib*-f);shiftSpin(q0[q[1]],ib*(-f*kept));}}}}}
  for(U i=0;i<limbs;i++){d.v[i]=(d.at[i]-p0[i])/h;Spin e=d.q[i]*F::back(q0[i]);const float o=(e.w<0?-2.f:2.f)/h;d.w[i]={e.x*o,e.y*o,e.z*o};
   // A long thin part keeps its swing, not its rate: spun about its length and then
   // turned over it would otherwise come out of it going harder than it went in.
   {const V& I=b.soft[i];const V was_=turned(F::back(q0[i]),d.w[i]),L={was_.x/I.x,was_.y/I.y,was_.z/I.z};const V l=turned(F::back(d.q[i]),turned(q0[i],L));V n={l.x*I.x,l.y*I.y,l.z*I.z};const float had=dot(was_,L),has=dot(n,l);if(has>had&&has>1e-9f)n=n*__builtin_sqrtf(had/has);d.w[i]=turned(d.q[i],n);}}
  // Stiff as people are, not as string is.
  for(int j=0;j<int(limbs)-1;j++){auto& a=b.joint[j];if(d.detached>>a.b&1)continue;const V g=d.w[a.b]-d.w[a.a];const float f=mn(.5f,(3.2f+6*tone)*h);const float ma=1/b.light[a.a],mb=1/b.light[a.b],t=mb/(ma+mb);if(!(d.held&&a.a==0))d.w[a.a]+=g*(f*t);d.w[a.b]-=g*(f*(1-t));}
 }
 // ---- How it went -----------------------------------------------------------------
 float quick=0;bool sound=true;for(U i=0;i<limbs;i++){const float e=len(d.v[i])+.12f*len(d.w[i]);quick=mx(quick,e);sound=sound&&e<1e4f&&d.at[i].y+d.base.y>-300;}
 if(!sound){for(U i=0;i<limbs;i++){d.at[i]=from_[i];d.q[i]=d.wasQ[i];d.v[i]=d.w[i]={};}d.asleep=true;__atomic_fetch_add(&broke,1,__ATOMIC_RELAXED);return;}
 for(U i=0;i<limbs;i++)d.p[i]=d.base+d.at[i];
 if(d.swift>0&&!d.held)d.swift=landed?0:d.swift*.985f;d.age+=dt;d.air=landed||deep>0?0:d.air+dt;d.knock=mx(d.knock,hard);// Still is when nothing has got anywhere for half a second, whatever it is trembling with.
 bool gone=!landed;for(U i=0;i<limbs&&!gone;i++)gone=len(d.at[i]-d.lay[i])>.028f+.022f*mx(0,mn(5,d.age-4));if(gone){d.quiet=0;for(U i=0;i<limbs;i++)d.lay[i]=d.at[i];}else d.quiet=B(mn(250,d.quiet+1));(void)quick;
 if(d.quiet>27&&!d.held&&!deep){d.asleep=true;for(U i=0;i<limbs;i++){d.v[i]=d.w[i]={};d.was[i]=d.p[i];d.wasQ[i]=d.q[i];}}
 d.jammed=gapWorst>.05f?d.jammed+1:0;if(d.freeFor>0)--d.freeFor;const int caught=b.joint[bent].b;const bool also=bendWorst>.12f&&d.freeFor>0&&!(d.slack_>>caught&1); // one more has caught while the first slips past
 if(d.owner&&bendWorst>.12f&&d.freeFor>0&&d.freeFor<8&&(d.slack_>>caught&1)){d.slack_|=1<<b.joint[bent].a;if(d.freeFor<6)d.freeFor=6;} // and what it hangs from, if that is what is caught
 if(d.owner&&(also||((bendWorst>.18f||gapWorst>.05f||deepWorst>.16f)&&d.freeFor<=0))){d.slack_=(also?d.slack_:0)|1<<caught;for(auto& k:b.joint)if(k.a==caught)d.slack_|=1<<k.b;if(bendWorst<.1f)d.slack_=0x7f8;d.freeFor=12;}

 d.jam=d.held&&(gapWorst>.05f||bendWorst>.2f||deepWorst>.12f)?d.jam+1:d.jam>0?d.jam-1:0;
 if(isTest){if(d.strained==5&&bendWorst>.3f)logline("DOLL strained joint %d angle %.2f age %.2f cabin %d held %d",bent,bendWorst,d.age,int(cabin),int(d.held));if(gapWorst>worstGap)worstGap=gapWorst;if(bendWorst>worstBend){worstBend=bendWorst;bentAt=bent;}if(deepWorst>worstDeep)worstDeep=deepWorst;
  // A knock may give for a few frames. What anyone would see is what stays.
  if(d.jammed>5)longGap=mx(longGap,gapWorst);
  d.sunk=deepWorst>.05f?B(mn(250,d.sunk+1)):B(0);d.strained=bendWorst>.15f?B(mn(250,d.strained+1)):B(0);if(d.sunk>5)longDeep=mx(longDeep,deepWorst);if(d.strained>5){longBend=mx(longBend,bendWorst);}}
}
static int list[most],listN;
static void step(){
 const double t=now();awake=listN=0;for(int i=0;i<most;i++){auto& d=doll[i];if(!d.used)continue;if(U(simTick)-d.kept>3&&d.kept!=U(simTick)){d.used=false;continue;}if(d.asleep){for(U q=0;q<limbs;q++){d.was[q]=d.p[q];d.wasQ[q]=d.q[q];}continue;}list[listN++]=i;++awake;}
 if(listN)parallel(listN,1,[](int from,int to){for(int i=from;i<to;i++)run(doll[list[i]]);});spent+=1000*(now()-t);
}
// Lay a body out just so: where the hips are, and which way every part of it is turned.
static void pose(Doll& d,V hips,const Spin* q){
 const Build& b=build_[d.woman];for(U i=0;i<limbs;i++)d.q[i]=d.wasQ[i]=q[i];d.at[0]=hips-d.base+turned(d.q[0],b.com[0])*d.tall;for(auto& j:b.joint)d.at[j.b]=d.at[j.a]+(turned(d.q[j.a],j.pa)-turned(d.q[j.b],j.pb))*d.tall;
 for(U i=0;i<limbs;i++)d.was[i]=d.p[i]=d.base+d.at[i];for(int j=0;j<int(limbs)-1;j++)d.aim[j]=F::back(d.q[b.joint[j].a])*d.q[b.joint[j].b];
}
// Out of a frame of its own, which is at `o` and going at `v`, and into the world.
static void toWorld(Doll& d,V o,V v,float swift){d.base+=o;d.owner=nullptr;d.about=nullptr;d.held=false;if(d.asleep){d.asleep=false;++awake;}d.quiet=0;d.pull={0,-9.81f,0};d.swift=swift;for(U i=0;i<limbs;i++){d.p[i]+=o;d.was[i]+=o;d.v[i]+=v;}}
static void keep(int i){if(alive(i))doll[i-1].kept=simTick;}
// Where the hips are, for whoever it belongs to.
static V hipsOf(const Doll& d,float mixing=1){const Build& b=build_[d.woman];const V p=d.was[0]+(d.p[0]-d.was[0])*mixing;const Spin q=F::between(d.wasQ[0],d.q[0],mixing);return p-turned(q,b.com[0])*d.tall;}
// How far a limb that has come off lies from where it belongs.
static V separation(const Doll& d,float mix,U limb){
 const auto& b=build_[d.woman];
 for(auto& j:b.joint)if(j.b==limb){
  auto end=[&](U i,V local){return d.was[i]+(d.p[i]-d.was[i])*mix+turned(F::between(d.wasQ[i],d.q[i],mix),local*d.tall);};
  return end(j.b,j.pb)-end(j.a,j.pa);
 }
 return {};
}
// The limbs that can come off, in the order the figures count them: see Limp::cut.
constexpr U ends[]={F::LowerL,F::LowerR,F::CalfL,F::CalfR};
static int cutOf(U gone){int c=0;for(int k=0;k<4;k++)c|=int(gone>>ends[k]&1)<<k;return c;}
// Those nearest to a blast go first. Every one is a bit in Doll::detached.
static int tearOff(Doll& d,V from,int n,float push,bool (*hidden)(V,V)=nullptr){
 int got=0;for(;n>0;n--){
  U best=0;float range=1e5f;for(U i:ends){if(d.detached>>i&1)continue;const float l=len(d.p[i]-from);if(l<range&&!(hidden&&hidden(from,d.p[i]))){range=l;best=i;}}
  if(!best)break;d.detached|=1u<<best;++got;const V dir=norm(d.p[best]-from+V{.003f,.12f,0});d.v[best]+=dir*push;d.w[best]+=V{dir.z,.4f,-dir.x}*(push*1.6f);
 }
 return got;
}
static F::Limp shown(int i,float mixing,float w){F::Limp l;const Doll& d=doll[i-1];l.w=w;l.hips=hipsOf(d,mixing);for(U k=0;k<limbs;k++)l.q[k]=F::between(d.wasQ[k],d.q[k],mixing);return l;}
static void clearAll(){for(auto& d:doll)d.used=false;awake=0;}
}
