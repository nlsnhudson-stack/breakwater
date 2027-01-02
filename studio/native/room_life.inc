// Consume the same edit journal as aircraft collision. Merge neighbouring
// broken faces before looking up the seats on a floor.
namespace Routine {
struct Breach {int owner;V low,high;bool collapse;};
static Breach damage[512];
static int changes;
static void changedRooms(){
 if(cursor==worldEdits||!places)return;
 if(cursor>worldEdits)cursor=0;
 if(worldEdits-cursor>16384)cursor=worldEdits-16384;
 changes=0;
 for(;cursor!=worldEdits;cursor++){
  int row=editRows[cursor&16383];if(row<0||row>=nbox||!removed[row]||::Doors::owns(row))continue;
  const Box b=boxes[row];const int owner=int(b.group/100)-70000;
  if(owner<0||owner>=25000||head[owner]<0)continue;
  if(b.s.y<.65f&&b.s.x*b.s.z<.9f)continue;
  const V lo=b.p-b.s*.5f,hi=b.p+b.s*.5f;
  int j=changes-1;
  for(;j>=0&&j>=changes-12;j--){
   auto& e=damage[j];
   if(e.owner==owner&&lo.y<=e.high.y+.15f&&hi.y>=e.low.y-.15f&&lo.x<=e.high.x+.6f&&hi.x>=e.low.x-.6f&&lo.z<=e.high.z+.6f&&hi.z>=e.low.z-.6f){
    e.low=Phys::least(e.low,lo);e.high=Phys::most(e.high,hi);break;
   }
  }
  if(j<0||j<changes-12){
   if(changes==512)break;
   damage[changes++]={owner,lo,hi,false};
  }
 }
 if(!changes)return;
 // In a structural failure dozens of separate faces can go in one tick.
 // Check the endangered storeys once per building, without casting a ray
 // for every desk against every piece of rubble.
 if(changes>=24){
  static int regions[25000],first[25000];
  for(int i=0;i<changes;i++)++regions[damage[i].owner];
  int n=0;
  for(int i=0;i<changes;i++){
   auto e=damage[i];int owner=e.owner;
   if(regions[owner]>=24){
    if(first[owner]){
     auto& a=damage[first[owner]-1];
     a.low=Phys::least(a.low,e.low);a.high=Phys::most(a.high,e.high);continue;
    }
    first[owner]=n+1;e.collapse=true;
   }
   damage[n++]=e;
  }
  changes=n;
  for(int i=0;i<n;i++)regions[damage[i].owner]=first[damage[i].owner]=0;
 }
 for(int j=0;j<changes;j++){
  const auto& e=damage[j];
  for(int i=head[e.owner];i>=0;i=places[i].next){
   auto& a=places[i];if(a.unsafe)continue;
   const V p=a.p+V{0,seatPose(a.pose)?.42f:.92f,0};
   if(p.y<e.low.y-2.3f||p.y>e.high.y+1.3f)continue;
   const V contact=Phys::least(e.high,Phys::most(e.low,p));
   if(flat2(contact-p)>8*8)continue;
   // Intact partitions muffle damage in neighbouring rooms.
   if(!e.collapse&&flat2(contact-p)>2.2f*2.2f&&obscured(p,contact))continue;
   a.unsafe=true;
  }
 }
 for(int j=0;j<changes&&j<24;j++){const auto& e=damage[j];if(e.collapse||(e.high.x-e.low.x+e.high.z-e.low.z)*(e.high.y-e.low.y)>3.5f)shaken(e.low,e.high,e.collapse,int(e.owner));}
 for(int i=0;i<count;i++){
  Soul& s=souls[i];
  if((s.state!=AtPost&&s.state!=Going)||s.post<0||s.unit||s.carried)continue;
  auto& a=places[s.post];if(!a.unsafe||s.breach)continue;
  float best=1e9f;V from=a.p;
  for(int j=0;j<changes;j++){
   const auto& e=damage[j];if(U(e.owner)!=(a.address-1)>>16)continue;
   V q=Phys::least(e.high,Phys::most(e.low,s.p+V{0,1,0}));float l=len(q-s.p);
   if(l<best){from=q;best=l;}
  }
  s.chatUntil=0;s.tripUntil=0;s.threat=from;s.danger=Collapse;s.fear=1;
  s.breach=U(simTick)+1;s.threatUntil=simTick+60*40;
  s.alert=U(simTick)+(s.state==AtPost&&seatPose(s.pose)?9:1)+s.seed%5;
  if(s.state==Going&&best>12){s.post=-1;linger(s,from);s.alert=0;continue;}
  if(s.state==AtPost&&under(s.p,1.5f)<s.p.y-.72f){
   s.state=Fall;s.goal=s.p;s.since=simTick;s.post=-1;s.alert=0;s.v={};
  }
 }
}
// A followed resident uses real navigation. A blocked journey can be retried.
static void leaveFor(Soul& s,int destination){
 if(destination<0||destination==s.post||places[destination].unsafe)return;
 auto& a=places[destination];V p;
 if(!fits(a,p))return;
 upFrom(s);s.post=destination;s.pose=Stand;s.state=Going;s.goal=p;
 if(seatPose(a.pose))s.goal.y-=.47f;
 s.since=simTick;s.until=simTick+2700;s.trail=0;s.barredFrom=0;s.ask=0;s.askedAt=0;s.balked=0;s.waits=false;s.nextLook=0;
 s.speed=1.18f+.28f*rnd(s.seed);s.pace=0;carry(s);Paths::want(s,s.goal);
}
static bool chat(const Soul& s){return s.state==AtPost&&!s.alert&&!s.breach&&!s.bleed&&(s.pose==Type||s.pose==Sit||s.pose==Chat);}
static void daily(){
 const int h=hour();
 for(int i=0;i<count;i++){
  Soul& s=souls[i];
  if(s.breach&&simTick>s.threatUntil&&s.open&&s.state!=Flee&&s.state!=Cower)s.breach=0;
  if(s.resident&&!s.bleed&&!s.hurt&&!s.alert&&!s.unit&&!s.breach&&
     (s.state==AtPost||(s.state==Gaze&&simTick-s.since>360))){
   const int j=s.resident-1;
   leaveFor(s,targets[j][target(j,h)]);
  }
  if(!chat(s)||s.far||s.chatUntil>simTick||(s.seed+simTick/24)%32)continue;
  float best=3.4f*3.4f;int other=-1;
  for(int j=0;j<count;j++){
   auto& a=souls[j];if(j==i||!chat(a)||a.chatUntil>simTick||ab(s.p.y-a.p.y)>.52f)continue;
   const V d=a.p-s.p;const float l=flat2(d);
   if(l<.25f||l>best||dot(s.f,d)<-.36f||dot(a.f,d)>.36f)continue;
   if(obscured(s.p+V{0,1.19f,0},a.p+V{0,1.19f,0}))continue;
   best=l;other=j;
  }
  if(other<0)continue;
  auto& a=souls[other];s.partner=a.key;a.partner=s.key;s.chatUntil=a.chatUntil=simTick+300;
  const V dir=level(a.p-s.p);
  s.chatSide=dot(dir,V{-s.f.z,0,s.f.x});a.chatSide=dot(-dir,V{-a.f.z,0,a.f.x});
 }
}
static void interaction(const Soul& s,F::Stance& k,float t){
 if(!chat(s)||s.chatUntil<=simTick)return;
 bool there=false;for(int j=0;j<count;j++)if(souls[j].key==s.partner&&souls[j].partner==s.key&&chat(souls[j])){there=true;break;}
 if(!there)return;
 const float u=(300.f-float(s.chatUntil-simTick))/60.f;
 const float w=F::ramp(0,.36f,u)*F::ramp(5,4.62f,u);
 const bool talking=(u<2.45f)==(s.key<s.partner);
 auto g=k;F::converse(g,u*2.8f,s.seed,s.key<s.partner,s.pose==Type);g.yaw=s.chatSide*.91f;g.gaze=s.chatSide*.56f;g.twist=.21f*s.chatSide;
 g.nod=talking?.04f:.07f+.085f*sinf(u*6.f);if(s.pose==Type)g.lean*=.5f;
 k=F::mix(k,g,w);
}
}
