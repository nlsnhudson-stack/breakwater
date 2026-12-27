// Roads that are shut. A wreck across a street, a wall come down on it or a line of
// tape is noted against the lanes it lies on, and every driver on the map knows of it,
// whether they are drawn as a car or are a point on the far side of town. The first few
// to get there wait and look; whoever comes after them turns round in the road, and
// whoever has not turned in yet goes another way. Part of namespace WorldTraffic.
enum BlockKind:B {Lying,WreckLies,Tape};
struct Block {int lane;float t0,t1;U seen,born;B kind;};
constexpr int blocksMost=128;static Block block_[blocksMost];static int blockN;
static B *barsLane,*queue_; // for every lane: something lies on it; how many wait there
constexpr int queueMost=3;
static struct Swing {int slot,lane;float t;V from,to,f,g;U since;} swing[10];static int swingN,swung,turnedAway; // turning round in the road
static int placeIn[merseySlots];static B stood[merseySlots]; // 1 is first in the queue; 0 for nobody in one
static const Block* barAhead(int lane,float t){const Block* best=nullptr;if(blockN&&lane>=0&&barsLane[lane])for(int i=0;i<blockN;i++){auto& b=block_[i];if(b.lane==lane&&b.t1>t&&(!best||b.t0<best->t0))best=&b;}return best;}
static void note(int lane,float t0,float t1,B kind){
 for(int i=0;i<blockN;i++){auto& b=block_[i];if(b.lane!=lane||(b.kind==Tape)!=(kind==Tape)||t0>b.t1+3||t1<b.t0-3)continue;b.t0=mn(b.t0,t0);b.t1=mx(b.t1,t1);b.seen=simTick;if(kind==WreckLies)b.kind=kind;return;}
 if(blockN<blocksMost){block_[blockN++]={lane,t0,t1,U(simTick),U(simTick),kind};barsLane[lane]=1;}
}
static void clearBlocks(){blockN=swingN=0;if(barsLane){memset(barsLane,0,World::head.lanes);memset(queue_,0,World::head.lanes);}memset(placeIn,0,sizeof placeIn);memset(stood,0,sizeof stood);}
// Full: whoever has the choice does not go that way.
static bool shutOff(int lane){return (shutLane&&shutLane[lane])||(blockN&&barsLane[lane]&&queue_[lane]>=queueMost);}
// The lane coming the other way beside this place.
static int besideOf(V at,V f,int but,float reach,float& t_){
 int lane=-1;float near=reach*reach;
 for(U i=0;i<World::head.lanes;i++){auto& l=World::lanes[i];if(l.junction>=0||l.length<14||int(i)==but)continue;const V d=streetOrigin+World::points[l.first]-at;if(d.x*d.x+d.z*d.z>(l.length+12)*(l.length+12))continue;
  for(float t=1;t<l.length;t+=2){const V q=spotAt(int(i),t);const float x=q.x-at.x,z=q.z-at.z,e=x*x+z*z;if(e<near&&ab(q.y-at.y)<2&&dot(sample(int(i),t).f,f)<-.7f){near=e;lane=int(i);t_=t;}}}
 return lane;
}
// Into a lane somewhere along it, in the right order; and out of one the same way.
static void leaveLane(int f){auto& g=flow[f];if(g.lane<0)return;for(int i=0;i<flows;i++)if(flow[i].front==f&&i!=f)flow[i].front=g.front;if(tail[g.lane]==f)tail[g.lane]=g.front>=0&&flow[g.front].lane==g.lane?g.front:-1;g.lane=-1;}
static void joinLane(int f,int lane){auto& g=flow[f];int c=tail[lane],last=-1;for(int k=0;k<400&&c>=0&&flow[c].lane==lane&&flow[c].t<g.t;k++){last=c;c=flow[c].front;}g.lane=lane;g.front=c;if(last<0)tail[lane]=f;else flow[last].front=f;}
static void lieOf(V c,float r,bool wreck){ // every lane that passes under it
 for(U i=0;i<World::head.lanes;i++){auto& l=World::lanes[i];const V d=streetOrigin+World::points[l.first]-c;if(d.x*d.x+d.z*d.z>(l.length+r)*(l.length+r))continue;
  float t0=-1,t1=0;for(float t=0;t<=l.length;t+=1.4f){const V p=spotAt(int(i),t);const float x=p.x-c.x,z=p.z-c.z;const bool on=x*x+z*z<r*r&&ab(p.y-c.y)<r+3&&(wreck?Flight::wreckOverlap(p+V{0,1.05f,0},{.95f,.60f,.95f}):blocked(int(i),mx(0,t-1.15f),1.6f,.75f,.25f));if(on){if(t0<0)t0=t;t1=t;}else if(t0>=0){note(int(i),t0,t1,wreck?WreckLies:Lying);t0=-1;}}
  if(t0>=0)note(int(i),t0,t1,wreck?WreckLies:Lying);}
}
static void turnRound(int slot){
 using namespace Actors;auto& a=states[nRoad+slot];auto& car=Coach::Street::plan(merseyFirst+slot);if(swingN>=10||car.l>3.3f)return;
 const At here=sample(int(a.light),a.t);const V f=norm(V{here.f.x,0,here.f.z}),r={-f.z,0,f.x};float t;const int lane=besideOf(here.p,here.f,int(a.light),9,t);if(lane<0||barsLane[lane]&&barAhead(lane,t)&&barAhead(lane,t)->t0-t<25)return;
 if(t>World::lanes[lane].length-3)return;const V to=spotAt(lane,t),mid=(a.p+to)*.5f+f*2.2f;
 for(int s=0;s<merseySlots;s++){auto& o=states[nRoad+s];if(o.hidden||s==slot)continue;const V d=o.p-to;const float near=car.l+reach(s)+1.2f;if(sq(d)<near*near)return;if(sq(o.p-mid)<(1.5f+reach(s))*(1.5f+reach(s))&&dot(o.p-a.p,f)>-1)return;
  if(o.committed&&int(o.light)==lane&&o.t<t&&t-o.t<reach(s)+car.l+4+o.speed*3.2f)return;}
 if(barred(mid+V{0,1.05f,0},{1.5f,.5f,1.5f})||barred(to+V{0,1.05f,0},{1.2f,.5f,1.2f}))return;
 swing[swingN++]={slot,lane,t,a.p,to,f,sample(lane,t).f,U(simTick)};a.committed=false;a.speed=a.cruise=a.dwell=0;placeIn[slot]=stood[slot]=0;++swung;(void)r;
}
static void turnTurners(){
 using namespace Actors;for(int i=0;i<swingN;){auto& s=swing[i];auto& a=states[nRoad+s.slot];
  if(a.hidden||a.committed||!whole(s.slot)||role[s.slot]>Moving||(user.mode==2&&Live::motorChoice-Road::choices==s.slot)){swing[i]=swing[--swingN];continue;}
  const float t=mn(1,(U(simTick)-s.since)/252.f),k=t*t*(3-2*t);const V r={-s.f.z,0,s.f.x};const V was=a.p;a.p=s.from+(s.to-s.from)*k+s.f*(2.2f*sinf(3.1416f*t));const float turn=3.1416f*k;a.dir=norm(s.f*cosf(turn)+r*sinf(turn)+V{0,s.g.y*k,0});a.stride+=len(a.p-was);a.check=.45f*sinf(3.1416f*t);a.speed=a.cruise=a.dwell=0;a.moving=true;
  if(t>=1){a.check=a.panic=0;a.light=U(s.lane);a.t=s.t;a.hold=0;a.bay=turning(Moving-role[s.slot],s.lane,choice(s.slot,s.lane,a.stride));a.committed=a.moving=true;swing[i]=swing[--swingN];continue;}
  ++i;}
}
// What lies where, and who waits for it. Twice a second.
static void survey(){
 using namespace Actors;if(!vast()||!flow||paused)return;if(!barsLane){barsLane=make<B>(World::head.lanes);queue_=make<B>(World::head.lanes);clearBlocks();}
 turnTurners();if(simTick%30!=7)return;
 {static V at[24];static float r[24];static int next;const int n=Flight::wreckSpots(at,r,24);if(n){next=(next+1)%n;lieOf(at[next],r[next],true);}}
 for(int i=0;i<blockN;)if(block_[i].kind==Tape)block_[i]=block_[--blockN];else ++i;
 for(int c=0;c<cordonN;c++){auto& q=cordons[c];const V side={-q.f.z,0,q.f.x};for(U i=0;i<World::head.lanes;i++){auto& l=World::lanes[i];const V d=streetOrigin+World::points[l.first]-q.p;if(d.x*d.x+d.z*d.z>(l.length+6)*(l.length+6))continue;for(float t=0;t<l.length;t+=.9f){const V o=spotAt(int(i),t)-q.p;if(ab(o.y)<2.5f&&ab(dot(o,q.f))<.7f&&ab(dot(o,side))<q.w){note(int(i),t,t+.6f,Tape);break;}}}}
 // Is it still there?
 static int look;for(int k=0;k<5&&blockN;k++){look=(look+1)%blockN;auto& b=block_[look];if(b.kind==Tape||U(simTick)-b.born<60)continue;float t0=-1,t1=0;for(float t=mx(0,b.t0-1.2f);t<=b.t1+1.2f&&t<=World::lanes[b.lane].length;t+=1.1f)if(blocked(b.lane,mx(0,t-1.15f),1.6f,.75f,.25f)){if(t0<0)t0=t;t1=t;}if(t0<0)block_[look]=block_[--blockN];else{b.t0=t0;b.t1=t1;b.seen=simTick;}}
 memset(barsLane,0,World::head.lanes);memset(queue_,0,World::head.lanes);for(int i=0;i<blockN;i++)barsLane[block_[i].lane]=1;
 memset(placeIn,0,sizeof placeIn);if(!blockN&&!cordonN){memset(stood,0,sizeof stood);return;}
 for(int f=0;f<flows;f++){auto& g=flow[f];if(g.lane<0||unitOf(f))continue;const Block* b=barAhead(g.lane,g.t);
  if(!b){ // not there yet: another way, if there is one
   if(!g.given&&!(g.slot>=0&&(states[nRoad+g.slot].bay&4))&&World::lanes[g.lane].junction<0){U way=g.slot>=0?states[nRoad+g.slot].bay&3u:g.way;if(leadsIn(g.lane,way)){const U to=turning(f,g.lane,way);if(to!=way){++turnedAway;if(g.slot>=0)states[nRoad+g.slot].bay=B(to);else g.way=to;}}}
   if(g.slot>=0)stood[g.slot]=0;continue;}
  int before=0;for(int i=0;i<flows;i++)before+=i!=f&&flow[i].lane==g.lane&&flow[i].t>g.t&&flow[i].t<b->t1;queue_[g.lane]=B(mn(200,mx(int(queue_[g.lane]),before+1)));
  if(g.slot>=0){const int s=g.slot;auto& a=states[nRoad+s];placeIn[s]=before+1;if(!a.committed||a.speed>.3f||b->t0-a.t>95||World::lanes[a.light].junction>=0){stood[s]=0;continue;}stood[s]=B(mn(250,stood[s]+1));if(stood[s]>(before>=queueMost?3:80+int(HighStreet::hash(U(s)*77u)%90u)))turnRound(s);continue;}
  if(g.speed<.3f&&World::lanes[g.lane].junction<0&&before>=queueMost-1&&sq(g.p-user.eye)>130*130&&(U(f)+simTick/30)%4==0){float t;const int from=g.lane,o=besideOf(g.p,sample(from,g.t).f,from,9,t);if(o>=0){leaveLane(f);g.t=t;g.speed=0;g.given=0;g.wait=0;joinLane(f,o);g.way=turning(f,o,choice(f&1023,o,g.stride));++swung;}}
 }
}
