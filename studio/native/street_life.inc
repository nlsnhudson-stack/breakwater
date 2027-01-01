// Reuse the old city's walk rig. Find continuous, unobstructed lengths of actual
// footway so a newly placed shelter, hedge or cafe never clips a walk cycle.
namespace Crowd{static void draw();}
namespace StreetLife {
struct Route {V a,b,f;int role;U seed;};
static Route routes[2048];static int count;
static float sq2(V v){return dot(v,v);}
static bool clear(V p){
 return !overlap(p+V{0,.93f,0},{.27f,.848f,.27f});
}
static void pavement(V start,V dir,int steps,U salt,int longest=61,int most=48){
 int begin=-1;float last=0;
 for(int j=0;j<=steps;++j){
  V q=start+dir*(.3f*j);
  q.y=floorY({q.x,.49f,q.z},.53f);
  bool ok=j<steps&&q.y>.07f&&q.y<.22f&&clear(q);
  if(begin>=0&&(!ok||ab(last-q.y)>.095f||j-begin>=longest)){
   if(j-begin>=19&&count<most){
    V a=start+dir*(.3f*(begin+1)),b=start+dir*(.3f*(j-2));a.y=b.y=last;
    routes[count++]={a,b,dir,0,Phys::mix(salt+j)};
   }
   begin=-1;
  }
  if(begin<0&&ok)begin=j;
  last=q.y;
 }
}
// On a map, people are kept for the footways round whoever is looking. Each
// footway is dealt with in stretches of 91 m that are always the same, so the
// same people are there when you come back.
struct Stretch {int walk,side,part,n,used;Route r[8];};
constexpr int span=303,room=400;constexpr float nearby=190;
static Stretch town[room];static int towns,looks;static V stood{1e9f,0,0};
struct Due {int walk,side,part;float away;};
static Due due[room];static int dues;
static Stretch fresh[8];static float felt[8][span+1];static B firm[8][span+1];
static void feel(int from,int end){
 for(int m=from;m<end;m++){
  const int k=m/(span+1),i=m%(span+1);const Stretch& s=fresh[k];const auto& w=World::walks[s.walk];const V d=w.b-w.a;const float l=len(d);const V f=d/l,out={-f.z*.36f,0,f.x*.36f};
  const float skip=s.side>0?14.f:0.f;const V start=streetOrigin+w.a+out*float(s.side)+f*skip;const int steps=int((l-skip)/.3f),a=s.part*span,b=mn(steps,a+span);
  if(a+i>b){firm[k][i]=0;continue;}
  V q=start+f*(.3f*(a+i));const float expected=q.y;q.y=floorY({q.x,expected+.22f,q.z},.44f);felt[k][i]=q.y;firm[k][i]=a+i<b&&ab(q.y-expected)<.22f&&clear(q);
 }
}
static void survey(int from,int end){
 for(int k=from;k<end;k++){
  Stretch& s=fresh[k];auto& w=World::walks[s.walk];V d=w.b-w.a;float l=len(d);V f=d/l,out={-f.z*.36f,0,f.x*.36f};
  const float skip=s.side>0?14.f:0.f;const V start=streetOrigin+w.a+out*float(s.side)+f*skip;const int steps=int((l-skip)/.3f);
  const int a=s.part*span,b=mn(steps,a+span);int begin=-1;float last=0;
  for(int j=a;j<=b;++j){
   V q=start+f*(.3f*j);q.y=felt[k][j-a];const bool ok=firm[k][j-a];
   if(begin>=0&&(!ok||ab(last-q.y)>.095f||j-begin>=101)){
    if(j-begin>=19&&s.n<8){V u=start+f*(.3f*(begin+1)),v=start+f*(.3f*(j-2));u.y=felt[k][begin+1-a];v.y=felt[k][j-2-a];s.r[s.n++]={u,v,f,0,Phys::mix(U(s.walk*7+202+(s.side>0?5003:0)+j))};}
    begin=-1;
   }
   if(begin<0&&ok)begin=j;
   last=q.y;
  }
 }
}
static void around(V eye){
 ++looks;
 if(dues||sq2(eye-stood)>20*20){
  // Which stretches are wanted here, nearest first.
  stood=eye;dues=0;
  for(U i=0;i<World::head.walks;i++){
   auto& w=World::walks[i];V a=streetOrigin+w.a,d=w.b-w.a;float l=len(d);if(l<6)continue;V f=d/l;V to=eye-a;to.y=0;
   float along=clamp(dot(to,f),0,l),off2=sq2(to-f*along);if(off2>nearby*nearby)continue;
   for(int side=-1;side<=1;side+=2){
    const float skip=side>0?14.f:0.f;const int steps=int((l-skip)/.3f);if(steps<20)continue;
    const float most=__builtin_sqrtf(nearby*nearby-off2),at=dot(to,f)-skip;
    for(int part=int(mx(0,(at-most)/(.3f*span)));part*span<steps&&part*.3f*span<at+most;part++){
     bool have=false;for(int k=0;k<towns&&!have;k++)if(town[k].walk==int(i)&&town[k].side==side&&town[k].part==part){town[k].used=looks;have=true;}
     if(!have&&dues<room)due[dues++]={int(i),side,part,ab(at-(part+.5f)*.3f*span)+__builtin_sqrtf(off2)};
    }
   }
  }
 }
 const int now=mn(dues,2);if(!now)return;
 for(int k=0;k<now;k++){
  int best=0;for(int j=1;j<dues;j++)if(due[j].away<due[best].away)best=j;
  fresh[k]={due[best].walk,due[best].side,due[best].part,0,looks,{}};due[best]=due[--dues];
 }
 parallel(now*(span+1),8,feel);survey(0,now);
 for(int k=0;k<now;k++){
  int to=towns;if(towns<room)++towns;else{to=0;for(int j=1;j<room;j++)if(town[j].used<town[to].used)to=j;}
  town[to]=fresh[k];
 }
 count=0;for(int k=0;k<towns;k++)count+=town[k].n;
}
static void prepare(){
 if(mapMode){around(camera.eye);return;}
 if(count)return;
 for(int side=-1;side<=1;side+=2){
  pavement(streetOrigin+V{-58,0,side*5.637f},{1,0,0},390,side+202);
  pavement(streetOrigin+V{side*4.64f,0,-12},{0,0,-1},179,side+299);
 }
 int walkers=count;
 for(auto lot:HighStreet::lots){
  if(lot.type<HighStreet::Pub||count>=72)continue;
  auto f=HighStreet::frame(streetOrigin,lot);
  float x=0,z=0;
  switch(lot.type){
   case HighStreet::Pub:x=.29f;z=8.71f;break;
   case HighStreet::Bakery:case HighStreet::Chippy:x=1.37f;z=6.01f;break;
   case HighStreet::Market:x=2.3f;z=2.91f;break;
   case HighStreet::Cafe:x=-lot.w*.5f+2.35f;z=3.28f;break;
   case HighStreet::Library:x=-1.85f;z=6.01f;break;
   case HighStreet::Chemist:x=1.53f;z=6.56f;break;
   case HighStreet::Cinema:x=-lot.w*.5f+3.71f;z=6.7f;break;
   case HighStreet::Office:x=-.79f;z=6.03f;break;
   default:continue;
  }
  V q=f.at(x,0,z);if(!clear(q))continue;
  routes[count++]={q,q,f.at(x,0,z-1)-q,lot.type==HighStreet::Bakery?12:1,Phys::mix(lot.owner)};
 }
 logline("BELL LIFE pavement=%d staff=%d",walkers,count-walkers);
}
static void walker(const Route& r);
// Everyone the wardrobe can dress, stood in rows before the camera.
static void parade(){
 namespace F=Figures;static V f;if(f.x*f.x+f.z*f.z<.5f)f=norm(V{camera.dir.x,0,camera.dir.z});const V r={-f.z,0,f.x};const float t=Actors::clockTime;
 for(int row=0;row<4;row++)for(int i=0;i<13;i++){
  const U seed=Phys::mix(U(row*31+i*7+5));V p=camera.eye+f*(3.2f+row*1.5f)+r*((i-6+.5f*(row&1))*.82f);p.y=floorY(p,3.f);
  const U job=row==0?U(F::Civilian):row==1?U(i)+1:row==2?U(i)+13:U(F::Civilian);
  F::Look look=F::dress(seed,job<U(F::jobs)?job:F::Civilian);const bool moves=opt("--parade-walk");const bool go=moves?row<2:row==3;
  F::Stance s=go?F::walk(i*.5f,(moves?row==0:i<7)?1.4f:3.8f,1,seed,look.woman>.5f):moves&&row==2?F::sit(t+i,seed):F::stand(t+i*3,seed);
  F::add(p,go?r:-f,{0,1,0},look,s,1);
 }
}
static void draw(){
 if(isTest&&opt("--parade")){parade();return;}
 prepare();
 if(mapMode){Crowd::draw();return;for(int k=0;k<towns;k++)for(int i=0;i<town[k].n;i++)walker(town[k].r[i]);return;}
 for(int i=0;i<count;i++)walker(routes[i]);
}
static void walker(const Route& r){
 {
  Actors::State a={};
  // Most of the people of a map are far away: rule those out first.
  if(mapMode){const V span=r.b-r.a,mid=(r.a+r.b)*.5f-camera.eye;const float room=130+.5f*(ab(span.x)+ab(span.z));if(sq2(mid)>room*room)return;}
  float t=Actors::clockTime*(.95f+.43f*Phys::noise(r.seed))+37*Phys::noise(r.seed+1);
  float path=len(r.b-r.a),leg=path+2.f;float at=t-2*leg*fl(t/(2*leg));
  if(mapMode&&sq2(r.a+r.f*(path*.5f)-camera.eye)>(path*.5f+130)*(path*.5f+130))return;
  bool reverse=at>leg;if(reverse)at-=leg;
  float dist=clamp(at,0,path);
  V p=r.a+r.f*(reverse?path-dist:dist),v=p-camera.eye;
  if(!inView(v,2,dot(v,v)))return;
  if(Phys::pieces&&(!clear(p)||groundY(p+V{0,.13f,0},.53f)<p.y-.15f))return;
  if(len(p-user.eye)<.56f||len(p-camera.eye)<.49f)return;
  float angle=atan2f(-r.f.z,r.f.x);
  if(path>0){
   angle+=reverse?3.141593f:0.f;
   angle+=3.141593f*clamp((at-path-.66f)/1.16f,0,1);
  }else angle+=.27f*sinf(1.64f*t);
  a.p=p;a.moving=at<path;a.dir={cosf(angle),0,-sinf(angle)};a.stride=dist*5.61f;
  Actors::Model m={p,a.dir,{-a.dir.z,0,a.dir.x},angle};
  Actors::walkModel(m,{0,4,0,r.seed,0},a,true,r.role);++Actors::people;
 }
}
}
