// Kingshaven uses the existing 96-byte escort record, including snapshots
// mid-flight. Entry, aim and escape store one arcade tracer and its step.
// Leave the older London sleigh and the elves' contact pass intact.
namespace Noel {
constexpr int parade=600,chase=714,turn=1020,leave=1180,beat=21,flight=12;
static bool open(const Flight::State& a){
 return a.exists&&!a.crashed&&!a.grounded&&(a.pilot||a.walkers[0].inside||a.walkers[1].inside);
}
static V star(const Flight::State& a,int wing,bool tip){
 auto& m=Flight::fleet[a.model];float best=1e6f;
 float station=tip?a.spar[wing].reach*.72f:m.spec.radius;
 V point{};
 for(int i=0;i<m.n;i++){
  auto& b=m.samples[i];
  if(b.part!=wing||Flight::fragment(a,b)!=wing||Flight::cutOut(a,b))continue;
  float dist=ab(ab(b.p.x)-station);
  if(dist<best){best=dist;point=b.p;}
 }
 return a.p+a.orient().rotate(point);
}
static void contact(Flight::State& a,V last,V pos){
 auto& s=live;if(a.piece[s.k].away||a.spar[s.k].due)return;
 // Sweep only surviving wing material. A turn after the flash can evade it.
 auto& m=Flight::fleet[a.model];auto q=a.orient();
 V start=q.inverse(last-a.p+a.v*(1.f/60)),d=q.inverse(pos-a.p)-start;
 float dd=mx(dot(d,d),1.e-7f),first=2;int row=-1;
 for(int i=0;i<m.n;i++){
  auto& b=m.samples[i];
  if(b.part!=s.k||Flight::fragment(a,b)!=s.k||Flight::cutOut(a,b))continue;
  float u=clamp(dot(b.p-start,d)/dd,0,1),r=b.r+.46f;V delta=start+d*u-b.p;
  if(dot(delta,delta)<=r*r&&u<first){first=u;row=i;}
 }
 if(row<0)return;
 V p=a.p+q.rotate(m.samples[row].p);
 Flight::Bind bind(a);
 Sleigh::clipWing(s.k,p,s.escape);
 Audio::cue(Audio::Tear,p,.68f);s.touched=1;s.escape={};
}
static void patrol(){
 auto& s=live;
 if(!s.t){
  s.slot=Sleigh::striker>=0?Sleigh::striker:(Flight::aboard(0)==&Flight::second?1:0);
  if(!open(Flight::at(s.slot))&&open(Flight::at(s.slot^1)))s.slot^=1;
  s.k=intact(Flight::at(s.slot),3)?3:2;
  s.yaw=user.yaw;watching=false;
  notice("Naughty!");
 }
 auto& a=Flight::at(s.slot);
 bool pilot=open(a);
 int t=++s.t;
 int side=s.k==3?1:-1;
 V prev=s.p;
 if(t<turn){
  // Make a ten-second sweeping pass, roll behind the player, then follow.
  float u=clamp(t/float(parade),0,1),b=ease((t-parade)/float(chase-parade));
  if(pilot){
   s.age=a.age;s.modelId=a.model;
   float span=Flight::span(a.model)*.5f;
   V local={side*(span+8+11*cosf(u*6.283f)+16*(1-u)),6+3*sinf(u*6.283f),117-199*u};
   local.x=side*mx(ab(local.x),span+6.25f);
   local=local*(1-b)+V{side*(span+3.2f),5.63f+1.36f*sinf(t*.046f),34.4f}*b;
   V target=a.p+a.orient().rotate(local);
   s.p=t==1?target:s.p+Flight::limit(target-s.p,(len(a.v)+124)/60.f);
   s.v=t==1?a.v:(s.p-prev)*60;
  }else if(s.age){s.t=turn;s.escape={};}
  else{
   // A ground or free-camera knock gets its own visible low pass.
   if(t==1){s.entry=user.eye;s.modelId=0;s.age=0;}

   if(t<=parade){
    if(t==1){
     s.escape=Flight::basis(user.yaw,0,0).x;
     s.aim=s.entry+forward(user.yaw,user.pitch)*49-s.escape*125;
     s.aim.y=mx(s.aim.y,6);
    }
    float theta=(t-1)*.01049f;
    V axis=s.escape,across={-axis.z,0,axis.x};
    s.p=s.aim+axis*(250*u)+across*(9*(1+cosf(theta)))+V{0,4*sinf(u*3.14159f),0};
    s.v=t==1?axis*25:(s.p-prev)*60;
   }else{
    s.p+=s.v*(1.f/60)+V{0,.12f,0};
    if(t==parade+1)notice("Z   /   Sky patrol to take to the air");
    if(t>parade+165)s.done=1;
   }
  }
  if(t==parade&&pilot)notice("Santa is on your tail");
  if(pilot&&t>=chase&&!a.piece[s.k].away){
   int phase=(t-chase)%beat;
   if(!phase){
    s.entry=s.p+a.orient().rotate({side*2.43f,-.36f,-1.41f});
    s.aim=star(a,s.k,!s.touched)+a.v*(flight/60.f);
    s.escape=(s.aim-s.entry)*(60.f/flight);
    puff({s.entry,.19f,0xffd352,4});
    Audio::cue(Audio::Tear,s.entry,.16f);
   }
   if(dot(s.escape,s.escape)>.001f){
    V start=s.entry;s.entry+=s.escape*(1.f/60);contact(a,start,s.entry);
    if(phase>=flight+1)s.escape={};
   }
  }
  if(pilot&&t>chase&&a.piece[s.k].away){s.t=turn;s.escape={};}
 }else{
  float u=(t-turn)/float(leave-turn);
  s.v.y=mx(s.v.y,19+u*42);s.p+=s.v*(1.f/60);
  if(t>=leave)s.done=1;
 }
 if(len(s.v)>.5f){
  s.yaw=atan2f(s.v.x,-s.v.z);
  s.pitch=atan2f(s.v.y,__builtin_sqrtf(s.v.x*s.v.x+s.v.z*s.v.z));
 }
 s.bank=side*(t>=turn?.72f:t>=parade&&t<chase?-.55f:.19f*sinf(.031f*t));
}
static void streak(){
 auto& s=live;
 if(s.t<chase||s.t>=turn||!s.age||dot(s.escape,s.escape)<.001f)return;
 V d=norm(s.escape);
 auto q=s.frame();
 using namespace Sleigh::Art;
 Workshop w{s.entry,q,angles(q.x,q.y,q.z),true,true,true,true,0,0};
 V v=q.inverse(d);
 for(int i=0;i<8;i++){
  float r=.18f-i*.014f;
  w.bun(v*(-.45f*i),{r,r,r},i%2?gold:white,lit);
 }
}
}
