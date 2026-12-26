// Guests and crew aboard ships drawn in Studio. Each has a post the ship's
// designer gave them: a chair, a counter, a bunk, the wheel. They walk between
// posts on their own deck. When they learn the ship is going down they put on a
// lifejacket and climb, by the shortest dry way, to the highest open deck left.
// Everything is kept in the ship's own coordinates and none of it is saved.
namespace ShipPeople {
namespace M=Marine;namespace H=Actors::Hull;namespace K=Actors::MarineKit;
constexpr float pitch=.4f,climb=.27f;
constexpr int decksMost=24,most=640,shut=255,routeMost=64;
constexpr uint16_t unseen=65535;
struct Link {int a,b;V pa,pb;};
// Where a person can stand, worked out once for each design.
struct Nav {
 float x0,z0,y[decksMost];int nx,nz,area,decks,size,links;
 B* up;uint16_t* room; // height over the deck in centimetres; the room, 65535 outdoors, 65534 below decks
 Link link[160];int* reach;
 V point(int i)const{int k=i/area,c=i%area;return {x0+(c%nx)*pitch,y[k]+up[i]*.01f,z0+(c/nx)*pitch};}
 int at(int k,float x,float z)const{int a=fl((x-x0)/pitch+.5f),b=fl((z-z0)/pitch+.5f);return U(a)<U(nx)&&U(b)<U(nz)?k*area+b*nx+a:-1;}
 int deckOf(float h)const{int best=0;for(int k=1;k<decks;k++)if(y[k]<=h+.12f)best=k;return best;}
 bool outdoors(int i)const{return room[i]==65535;}
};
static Nav navs[K::Own::most];
static bool level(const Nav& n,int a,int b){return n.up[a]!=shut&&n.up[b]!=shut&&ab(float(n.up[a])-float(n.up[b]))<=climb*100;}
static void survey(Nav& n,const K::Own::Design& s,const H::Cabin::Plan& plan){
 auto& h=*s.head;
 auto deck=[&](float y){for(int k=0;k<n.decks;k++)if(ab(n.y[k]-y)<.3f)return;if(n.decks==decksMost)return;int k=n.decks++;while(k&&n.y[k-1]>y){n.y[k]=n.y[k-1];--k;}n.y[k]=y;};
 for(int k=0;k<plan.nFloors;k++)deck(plan.floors[k].y);
 for(U i=0;i<s.flights;i++){deck(s.flight[i].foot.y);deck(s.flight[i].head.y);}
 if(!n.decks)deck(h.deck);
 n.nx=int(2*h.half/pitch)+3;n.nz=int(2*(h.beam+2)/pitch)+3;n.x0=-pitch*(n.nx/2);n.z0=-pitch*(n.nz/2);
 n.area=n.nx*n.nz;n.size=n.area*n.decks;n.up=make<B>(n.size);n.room=make<uint16_t>(n.size);
 B* floor=make<B>(n.size); // 0 nothing to stand on yet, else the height plus one
 for(U i=0;i<h.plates;i++){
  auto& q=s.plates[i];const float top=q.p.y+q.h.y,base=q.p.y-q.h.y;U turn=q.mat>>28;
  if(turn==1||turn==3)continue; // rails and braces laid at a slant
  float yaw=turn==2?(int((q.mat>>15)&8191)-4096)/1024.f:0,c=cosf(yaw),v=sinf(yaw);
  for(int k=0;k<n.decks;k++){
   const float t=top-n.y[k],b=base-n.y[k];if(t<-.06f||b>=1.75f)continue;
   const bool tall=t>.34f;const float pad=tall?(t>1.2f?.19f:.1f):.001f;
   const float ex=ab(c)*q.h.x+ab(v)*q.h.z+pad,ez=ab(v)*q.h.x+ab(c)*q.h.z+pad;
   int a0=fl((q.p.x-ex-n.x0)/pitch)+1,a1=fl((q.p.x+ex-n.x0)/pitch),b0=fl((q.p.z-ez-n.z0)/pitch)+1,b1=fl((q.p.z+ez-n.z0)/pitch);
   a0=a0<0?0:a0;b0=b0<0?0:b0;a1=a1>=n.nx?n.nx-1:a1;b1=b1>=n.nz?n.nz-1:b1;
   for(int z=b0;z<=b1;z++)for(int x=a0;x<=a1;x++){
    if(yaw!=0){float dx=n.x0+x*pitch-q.p.x,dz=n.z0+z*pitch-q.p.z;if(ab(c*dx-v*dz)>q.h.x+pad||ab(v*dx+c*dz)>q.h.z+pad)continue;}
    B& f=floor[k*n.area+z*n.nx+x];int cm=t>1.6f?254:int(mx(0,t)*100);if(cm+1>f)f=B(cm+1);
   }
  }
 }
 for(int i=0;i<n.size;i++){n.up[i]=!floor[i]||floor[i]>161?shut:B(floor[i]-1);n.room[i]=n.y[i/n.area]<h.deck-.3f?65534:65535;}
 dealloc(floor);
 for(int r=0;r<plan.count;r++){auto& q=plan.rooms[r];int k=n.deckOf(q.lo.y+.05f);if(ab(n.y[k]-q.lo.y)>.35f)continue;
  int a0=fl((q.lo.x-n.x0)/pitch)+1,a1=fl((q.hi.x-n.x0)/pitch),b0=fl((q.lo.z-n.z0)/pitch)+1,b1=fl((q.hi.z-n.z0)/pitch);
  for(int z=b0<0?0:b0;z<=b1&&z<n.nz;z++)for(int x=a0<0?0:a0;x<=a1&&x<n.nx;x++)n.room[k*n.area+z*n.nx+x]=uint16_t(r);}
}
// The nearest place on foot to somewhere, on the same deck.
static int nearest(const Nav& n,V p,float reach){
 int k=n.deckOf(p.y),best=-1,r=int(reach/pitch)+1;float most_=reach*reach;
 for(;k>=0&&n.y[k]>p.y+.6f;)--k;if(k<0)k=0;
 int c=n.at(k,p.x,p.z);if(c<0)return -1;int cx=(c%n.area)%n.nx,cz=(c%n.area)/n.nx;
 for(int z=mx(0,cz-r);z<=cz+r&&z<n.nz;z++)for(int x=mx(0,cx-r);x<=cx+r&&x<n.nx;x++){
  int i=k*n.area+z*n.nx+x;if(n.up[i]==shut)continue;V d=n.point(i)-p;if(ab(d.y)>.9f)continue;
  // Standing on the furniture is not standing: there must be a way on.
  if((x+1>=n.nx||!level(n,i,i+1))&&(!x||!level(n,i,i-1))&&(z+1>=n.nz||!level(n,i,i+n.nx))&&(!z||!level(n,i,i-n.nx)))continue;
  if(n.up[i]>30&&n.up[i]>p.y-n.y[k]+30)continue;
  float q=d.x*d.x+d.z*d.z+d.y*d.y*9;if(q<most_){most_=q;best=i;}
 }
 return best;
}
static int* fifo;static int fifoSize;
static const Nav& nav(int v){
 int k=v-K::first-4;Nav& n=navs[k];if(n.size)return n;
 auto& s=K::design(v);survey(n,s,H::Cabin::plan(v));
 // Keep to the part of the ship that hangs together, found from the stairs.
 for(U i=0;i<s.flights&&n.links<160;i++){int a=nearest(n,s.flight[i].foot,1.3f),b=nearest(n,s.flight[i].head,1.3f);if(a>=0&&b>=0&&a!=b)n.link[n.links++]={a,b,s.flight[i].foot,s.flight[i].head};}
 if(fifoSize<n.size){if(fifo)dealloc(fifo);fifo=make<int>(n.size);fifoSize=n.size;}
 B* seen=make<B>(n.size);int best=0;B pick=0,mark=0;
 for(int i=0;i<n.size&&mark<250;i+=7)if(n.up[i]<8&&!seen[i]){
  ++mark;int t=0;fifo[t++]=i;seen[i]=mark;
  for(int q=0;q<t;q++){int c=fifo[q],x=(c%n.area)%n.nx,z=(c%n.area)/n.nx;
   auto go=[&](int e){if(!seen[e]&&level(n,c,e)){seen[e]=mark;fifo[t++]=e;}};
   if(x)go(c-1);if(x+1<n.nx)go(c+1);if(z)go(c-n.nx);if(z+1<n.nz)go(c+n.nx);
   for(int l=0;l<n.links;l++){auto& w=n.link[l];int e=w.a==c?w.b:w.b==c?w.a:-1;if(e>=0&&!seen[e]){seen[e]=mark;fifo[t++]=e;}}}
  if(t>best){best=t;pick=mark;}
 }
 for(int i=0;i<n.size;i++)if(seen[i]!=pick)n.up[i]=shut;
 dealloc(seen);
 n.reach=make<int>(s.posts+1);for(U i=0;i<s.posts;i++)n.reach[i]=nearest(n,s.post[i].p,(s.post[i].code&256)?5.5f:1.6f);
 return n;
}
enum State:B {Settled,Rising,Settling,Walking,Stairs,Sliding,Falling,Afloat,Dead,Lost};
struct Person {
 V foot,dir,world,speed;U seed,random,learn;float stride,lift,held;int cell,post,to;short wait,n,stuck,roam;B state,job,link,back;bool knows,vest,moving,seat;
 int route[routeMost];
};
struct Crowd {
 const M::Boat* of;int vessel;Person people[most];int count;U cuts;bool split,alarm;U since;
 B* up;uint16_t* away;B* busy;int phase;U renewed;B shutting[H::Cabin::gates];
};
static Crowd* crowds[40]; // a marina and a busy river have many boats close together
static int working=-1,head_,tail_;static uint16_t* fresh;static int freshSize; // one map of the way out is drawn at a time
static float surfaceOf[H::Cabin::limit],below[H::mostCells];
static void reset(){for(auto*& c:crowds)if(c){if(c->up)dealloc(c->up);if(c->away)dealloc(c->away);if(c->busy)dealloc(c->busy);dealloc(c);c=nullptr;}working=-1;}
static U roll(Person& p){return p.random=p.random*1664525u+1013904223u;}
static float sea(){return M::Helm::waterline();}
static bool taken(const Crowd& c,int post){for(int i=0;i<c.count;i++)if(c.people[i].to==post&&c.people[i].state<Sliding)return true;return false;}
static void populate(Crowd& c,const Nav& n,const K::Own::Design& s){
 // Crew first, one in each working post they can cover, then the guests spread evenly.
 // A working ship sails with a handful of people, whatever room there is.
 bool guests=false;for(U i=0;i<s.posts;i++)guests|=!(s.post[i].code>>4&15);
 for(int pass=0;pass<2;pass++){
  U total=0;for(U i=0;i<s.posts;i++)total+=(((s.post[i].code>>4&15)!=0)==!pass)&&n.reach[i]>=0;
  const float want=pass?mn(float(most-c.count),mx(1,total*.21f)):guests?mn(150.f,mx(1,total*.55f)):mn(total>60?34.f:float(total),mx(1,total*.7f));
  for(U i=0;i<s.posts&&c.count<most;i++){
   auto& q=s.post[i];const int job=q.code>>4&15;if((job!=0)!=!pass||n.reach[i]<0)continue;
   U h=(i*2654435761u)^(i>>3);h^=h>>15;if(float((h*2246822519u)>>8)*(1/16777216.f)>=want/total)continue;
   Person& p=c.people[c.count++];p={};p.seed=(i+1)*2654435761u;p.random=p.seed^0x5bd1e995;p.job=B(job);p.post=p.to=int(i);p.cell=n.reach[i];p.foot=q.p;p.seat=q.code&256;
   constexpr V face[]={{0,0,1},{1,0,0},{0,0,-1},{-1,0,0}};p.dir=face[q.code&3];p.wait=short(120+p.seed%2600);
  }
 }
}
static Crowd* crowdFor(const M::Boat& b,int v,bool create){
 for(auto* c:crowds)if(c&&c->of==&b&&c->vessel==v)return c;
 if(!create)return nullptr;
 for(auto*& c:crowds)if(!c){
  auto& n=nav(v);c=make<Crowd>(1);c->of=&b;c->vessel=v;c->up=make<B>(n.size);memcpy(c->up,n.up,n.size);c->away=make<uint16_t>(n.size);memset(c->away,255,n.size*sizeof(uint16_t));c->busy=make<B>(n.size);
  populate(*c,n,K::design(v));return c;
 }
 return nullptr;
}
static void leave(Crowd* c,int j){for(auto*& q:crowds)if(q==c){dealloc(q->up);dealloc(q->away);dealloc(q->busy);dealloc(q);q=nullptr;}if(working==j)working=-1;}
static bool open(const Crowd& c,int a,int b){return c.up[a]!=shut&&c.up[b]!=shut&&ab(float(c.up[a])-float(c.up[b]))<=climb*100;}
// The next places on foot from one, eight ways, never across a corner.
template<class F>static void around(const Crowd& c,const Nav& n,int i,F f){
 int x=(i%n.area)%n.nx,z=(i%n.area)/n.nx;bool w=x&&open(c,i,i-1),e=x+1<n.nx&&open(c,i,i+1),s=z&&open(c,i,i-n.nx),t=z+1<n.nz&&open(c,i,i+n.nx);
 if(w)f(i-1);if(e)f(i+1);if(s)f(i-n.nx);if(t)f(i+n.nx);
 if(w&&s&&open(c,i-1,i-1-n.nx)&&open(c,i-n.nx,i-1-n.nx))f(i-1-n.nx);if(w&&t&&open(c,i-1,i-1+n.nx)&&open(c,i+n.nx,i-1+n.nx))f(i-1+n.nx);
 if(e&&s&&open(c,i+1,i+1-n.nx)&&open(c,i-n.nx,i+1-n.nx))f(i+1-n.nx);if(e&&t&&open(c,i+1,i+1+n.nx)&&open(c,i+n.nx,i+1+n.nx))f(i+1+n.nx);
}
static bool straight(const Crowd& c,const Nav& n,int a,int b){
 if(a/n.area!=b/n.area)return false;V p=n.point(a),q=n.point(b);float dx=q.x-p.x,dz=q.z-p.z,L=__builtin_sqrtf(dx*dx+dz*dz);int m=1+int(L/.19f),last=a;
 for(int i=1;i<=m;i++){int e=n.at(a/n.area,p.x+dx*i/m,p.z+dz*i/m);if(e<0||!open(c,last,e))return false;last=e;}
 return true;
}
// Draw the way to the highest dry open decks a part at a time.
static void waysOut(int j,Crowd& c,const Nav& n){
 auto& b=M::fleet.boats[j];auto& d=b.damage;const int v=c.vessel;const float water=sea()-b.m.p.y;
 H::Frame frame[]={H::Frame(d,-1000),H::Frame(d,1000)};auto high=[&](V p){return frame[H::parted(d)&&p.x>=d.seam].at(p).y;};
 if(working<0){
  if(simTick-c.renewed<150&&c.renewed)return;
  if(freshSize<n.size){if(fresh)dealloc(fresh);fresh=make<uint16_t>(n.size);freshSize=n.size;}
  memset(fresh,255,n.size*sizeof(uint16_t));head_=tail_=0;
  static H::Cabin::Levels* levels;(void)levels;auto& plan=H::Cabin::plan(v);
  {H::Cabin::Levels l(plan,b.cabins,d);memcpy(surfaceOf,l.surface,sizeof surfaceOf);}
  const U t=M::type(j);for(int i=0;i<H::bays(t);i++){auto& s=H::MarineGeometry::profile(v).hold[i];below[i]=d.water[i]>0?H::MarineGeometry::level(s,frame[H::parted(d)&&s.centroid.x>=d.seam],d.water[i]):-500;}
  float top=-1000;for(int i=0;i<n.size;i+=3)if(c.up[i]!=shut&&n.outdoors(i))top=mx(top,high(n.point(i))-water);
  const float need=clamp(4.6f+2.2f*mx(0,d.depth)+30*ab(d.trim),4.6f,mx(1.2f,top-2.6f));
  for(int i=0;i<n.size;i++)if(c.up[i]!=shut&&n.outdoors(i)&&high(n.point(i))-water>=need){fresh[i]=0;fifo[tail_++]=i;}
  working=j;c.renewed=simTick|1;return;
 }
 if(working!=j)return;
 const U kind=M::type(j);
 for(int left=46000;left&&head_<tail_;--left){
  int i=fifo[head_++];U cost=fresh[i]+1u;if(cost>60000)continue;
  auto go=[&](int e,U price){if(fresh[e]!=unseen)return;V p=n.point(e);U r=n.room[e];float s=r==65535?water:r==65534?below[H::bayAt(kind,p)]:surfaceOf[r];
   if(s-high(p)>1.7f)return;fresh[e]=uint16_t(price);fifo[tail_++]=e;};
  around(c,n,i,[&](int e){go(e,cost);});
  for(int l=0;l<n.links;l++){auto& w=n.link[l];if(w.a==i&&c.up[w.b]!=shut)go(w.b,cost+9);else if(w.b==i&&c.up[w.a]!=shut)go(w.a,cost+9);}
 }
 if(head_>=tail_){memcpy(c.away,fresh,n.size*sizeof(uint16_t));working=-1;}
}
// A calm walk to another post nearby. One search a tick for the whole ship.
static uint16_t* trail;static int trailSize;static int* near_;static U searched;
static bool visit(Crowd& c,const Nav& n,const K::Own::Design& s,Person& p){
 if(searched==simTick)return false;searched=simTick;
 const bool crew=p.job!=0;int pick=-1;const float range=crew?17:46;
 for(int t=0;t<40&&pick<0;t++){
  int q=int((Q(roll(p))*s.posts)>>32);auto& o=s.post[q];
  if(int(o.code>>4&15)!=p.job||n.reach[q]<0||q==p.post||(o.code&512)||n.reach[q]/n.area!=p.cell/n.area)continue;
  V d=o.p-p.foot;if(d.x*d.x+d.z*d.z>range*range||taken(c,q))continue;pick=q;
 }
 if(pick<0)return false;
 if(trailSize<n.area){if(trail)dealloc(trail);trail=make<uint16_t>(n.area);trailSize=n.area;if(near_)dealloc(near_);near_=make<int>(n.area);}
 memset(trail,255,n.area*sizeof(uint16_t));const int goal=n.reach[pick],base=goal/n.area*n.area;int h=0,t=0;near_[t++]=goal;trail[goal-base]=0;
 for(;h<t&&trail[p.cell-base]==unseen;h++){int i=near_[h];if(trail[i-base]>260)break;around(c,n,i,[&](int e){if(trail[e-base]==unseen){trail[e-base]=trail[i-base]+1;near_[t++]=e;}});}
 if(trail[p.cell-base]==unseen)return false;
 // Keep only the corners.
 p.n=0;int at=p.cell,from=at;static int way[routeMost];int m=0;
 while(trail[at-base]&&m<routeMost-1){int next=at;around(c,n,at,[&](int e){if(trail[e-base]<trail[next-base])next=e;});if(next==at)break;if(!straight(c,n,from,next)){way[m++]=at;from=at;}at=next;}
 if(m>=routeMost-1)return false;way[m++]=goal;for(int i=0;i<m;i++)p.route[i]=way[m-1-i];p.n=short(m);p.to=pick;return true;
}
static float depthAt(int j,const Person& p){auto& b=M::fleet.boats[j];return M::waterAt(j,p.foot+V{0,.05f,0})-M::at(b,p.foot).y;}
static void turnTo(Person& p,V dir){float l=__builtin_sqrtf(dir.x*dir.x+dir.z*dir.z);if(l<.0001f)return;V q=V{dir.x/l,0,dir.z/l},t=p.dir*.72f+q*.28f;float m=__builtin_sqrtf(t.x*t.x+t.z*t.z);p.dir=m<.05f?q:V{t.x/m,0,t.z/m};}
static bool toward(Person& p,V goal,float move){V d=goal-p.foot;float l=len(d);if(l<=move){p.foot=goal;return true;}p.foot+=d*(move/l);turnTo(p,d);p.stride+=move*Figures::perMetre(p.knows?3.2f:1.05f);p.moving=true;return false;}
static void overboard(Person& p,const M::Boat& b,V push){p.world=M::at(b,p.foot);p.speed=push;p.dir=M::xyz(b,p.dir);p.state=Falling;p.moving=false;p.seat=false;}
static void moveTo(Crowd& c,Person& p,int cell){if(cell==p.cell||cell<0)return;if(c.busy[p.cell])--c.busy[p.cell];p.cell=cell;if(c.busy[cell]<200)++c.busy[cell];}
static void act(int j,Crowd& c,const Nav& n,const K::Own::Design& s,Person& p,int ticks){
 auto& b=M::fleet.boats[j];auto& d=b.damage;const float dt=ticks/60.f;p.moving=false;
 if(p.state==Falling){
  p.speed.y-=9.8f*dt;p.world+=p.speed*dt;
  if(Swim::water(p.world)&&p.world.y<sea()-1.1f){p.state=Afloat;p.speed={p.speed.x*.3f,mx(-2,p.speed.y*.25f),p.speed.z*.3f};}
  else if(p.world.y<sea()-9)p.state=Lost;
  else if(!Swim::water(p.world)&&p.world.y<floorY(p.world+V{0,1.5f,0},4)+.02f){p.state=Dead;p.speed={};}
  return;
 }
 if(p.state==Afloat){
  // Treading water, and working away from the ship as it goes down.
  V away=p.world-b.m.p;away.y=0;float l=len(away);if(l>.1f)away=away*(1/l);const float reach=M::reach(j)*.6f;
  V want=(l<reach?away*.55f:V{sinf(simTick*.004f+p.seed%99)*.1f,0,cosf(simTick*.0037f+p.seed%77)*.1f});p.speed.x+=(want.x-p.speed.x)*.02f*ticks;p.speed.z+=(want.z-p.speed.z)*.02f*ticks;
  float rest=sea()-1.22f+.38f*Swim::swell(p.world,simTick/60.f);p.speed.y+=((rest-p.world.y)*2.2f-p.speed.y)*mn(1,.06f*ticks);
  V q=p.world+p.speed*dt;if(!Swim::water(q)){q.x=p.world.x;q.z=p.world.z;}p.world=q;p.stride+=.07f*ticks;p.moving=true;if(l<reach)turnTo(p,away);return;
 }
 H::Frame f(d,p.foot.x);
 if(p.state==Dead||p.state==Lost)return;
 // The sea has closed over an open deck, or over all of a small boat: swim for it.
 if(d.count&&p.state!=Stairs&&(n.outdoors(p.cell)||(K::design(c.vessel).head->half<16&&p.seed%4))){
  V w=M::at(b,p.foot);if(w.y+1.1f<sea()&&Swim::water(w)){overboard(p,b,{});p.world.y=mx(w.y,sea()-2.4f);p.knows=true;p.state=Afloat;return;}
 }
 const float depth=d.count?depthAt(j,p):-1;
 if(depth>.05f&&!p.knows){p.knows=true;p.wait=short(p.seed%20);}
 // Deep water lifts them. With no air left under the ceiling they go under.
 if(depth>1.28f){
  p.seat=false;if(p.state==Settled||p.state==Settling){p.state=Rising;}
  if(n.outdoors(p.cell)&&p.foot.y>K::design(c.vessel).head->deck-.3f){overboard(p,b,{0,.2f,0});p.state=Afloat;return;}
  U r=n.room[p.cell];float room=r<65534?H::Cabin::plan(c.vessel).rooms[r].hi.y-H::Cabin::plan(c.vessel).rooms[r].lo.y:3.2f;
  p.lift=mx(0,mn(depth-1.28f,room-1.72f));if(depth>room-.12f)p.held+=dt;else p.held=mx(0,p.held-dt);
  if(p.held>14+p.seed%15){p.state=Dead;p.wait=0;return;}
 }else p.lift=0;
 // Too steep to stand.
 if(f.a*f.c<.80f&&p.state!=Stairs){
  if(p.state!=Sliding){p.state=Sliding;p.speed={};p.seat=false;p.knows=true;}
  V down=f.undo({0,-1,0});p.speed.x+=down.x*6*dt;p.speed.z+=down.z*6*dt;
  V q=p.foot+V{p.speed.x,0,p.speed.z}*dt;int e=n.at(p.cell/n.area,q.x,q.z);
  if(e>=0&&(e==p.cell||open(c,p.cell,e))){moveTo(c,p,e);p.foot=q;p.foot.y+=(n.point(e).y-p.foot.y)*.4f;turnTo(p,{p.speed.x,0,p.speed.z});}
  else{
   // Over the rail once the deck is steep enough, or else held by the wall.
   if(n.outdoors(p.cell)&&f.a*f.c<.70f&&(p.seed>>4)%3){V o=M::xyz(b,{p.speed.x>0?1.6f:-1.6f,0,p.speed.z>0?2.4f:-2.4f});overboard(p,b,o+V{0,1.6f,0});return;}
   p.speed=p.speed*.5f;
  }
  return;
 }
 if(p.state==Sliding){p.state=Walking;p.n=0;p.speed={};}
 if(c.up[p.cell]==shut&&p.state!=Stairs){
  // The floor has gone. Down to whatever is left beneath.
  int k=p.cell/n.area,e=-1;for(int q=k-1;q>=0&&e<0;q--){int t=p.cell-(k-q)*n.area;if(c.up[t]!=shut)e=t;}
  if(e<0){overboard(p,b,{});return;}
  float drop=p.foot.y-n.point(e).y;moveTo(c,p,e);p.foot=n.point(e);p.knows=true;p.state=drop>7?Dead:Walking;p.n=0;p.seat=false;return;
 }
 if(p.state==Stairs){auto& w=n.link[p.link];if(toward(p,p.back?w.pa:w.pb,(p.knows?1.75f:.8f)*dt)){int e=p.back?w.a:w.b;moveTo(c,p,e);p.state=Walking;p.stuck=0;if(p.knows)p.n=0;}return;}
 const float wade=depth>.1f?mx(.35f,1-.5f*depth):1,pace=(p.knows?2.35f+(p.seed>>7)%12*.09f:.95f+(p.seed>>5)%9*.05f)*wade;
 if(p.knows&&!p.vest&&(p.job||(p.seed>>9)%5)&&simTick>p.learn+(p.job?60:200)+p.seed%240)p.vest=true;
 if(p.state==Settled){
  if(p.wait>0){p.wait=short(mx(0,p.wait-ticks));return;}
  if(p.knows){
   // The captain keeps the bridge until it is wet.
   if(p.job==3&&(s.post[p.post].code>>4&15)==3&&ab(p.foot.y+1.65f-K::design(c.vessel).head->eye.y)<.8f&&depth<.05f&&d.depth<9){p.wait=120;return;}
   p.state=Rising;p.seat=false;return;
  }
  if((s.post[p.post].code&512)&&p.seed%5){p.wait=2000;return;} // happy in their own cabin
  if(visit(c,n,s,p)){p.state=Rising;p.seat=false;}else p.wait=short(40+roll(p)%200);
  return;
 }
 if(p.state==Rising){if(toward(p,n.point(p.cell),pace*dt)){p.state=Walking;p.stuck=0;if(c.busy[p.cell]<200)++c.busy[p.cell];}return;}
 if(p.state==Settling){
  if(p.knows){p.state=Rising;return;}
  auto& q=s.post[p.to];if(toward(p,q.p,.8f*dt)){p.post=p.to;p.state=Settled;p.seat=q.code&256;constexpr V face[]={{0,0,1},{1,0,0},{0,0,-1},{-1,0,0}};p.dir=face[q.code&3];p.wait=short(p.job?260+roll(p)%900:900+roll(p)%5200);if(c.busy[p.cell])--c.busy[p.cell];}
  return;
 }
 // On foot.
 if(p.wait>0){p.wait=short(mx(0,p.wait-ticks));return;}
 int next=-1;
 if(p.knows){
  p.n=0;const U here=c.away[p.cell];
  if(here==unseen){p.wait=20;if(roll(p)%3==0)around(c,n,p.cell,[&](int e){if(roll(p)%3==0)next=e;});if(next<0)return;}
  else if(!here){
   // As high as they can get. Climb the slope, then hold on.
   // Spread along the deck, not in a heap by the door.
   if(p.roam<0)p.roam=short(6+(p.seed>>6)%70);
   if(p.roam>0){--p.roam;const float turn=float((p.seed>>11)%628)*.01f+(p.stuck>8?1.7f:0);float most_=-9;V o=n.point(p.cell);
    around(c,n,p.cell,[&](int e){if(c.away[e]||c.busy[e])return;V q=n.point(e)-o;float t=q.x*cosf(turn)*1.6f+q.z*sinf(turn)+float((roll(p)>>8)%100)*.002f;if(t>most_){most_=t;next=e;}});}
   if(next<0){
   V up=f.undo({0,1,0});float best=.02f;V o=n.point(p.cell);const bool steep=up.x*up.x+up.z*up.z>.004f;
   around(c,n,p.cell,[&](int e){if(c.away[e]||c.busy[e])return;V q=n.point(e)-o;float t=steep?-(q.x*up.x+q.z*up.z)*-1:float((roll(p)>>8)%100)*.004f-.24f;if(t>best){best=t;next=e;}});
   if(next<0){p.wait=short(20+roll(p)%90);return;}}
  }else{
   p.roam=-1;U best=here;around(c,n,p.cell,[&](int e){U q=c.away[e];if(q<best||(q==best&&next>=0&&!c.busy[e]&&c.busy[next])){best=q;next=e;}});
   for(int l=0;l<n.links;l++){auto& w=n.link[l];int e=w.a==p.cell?w.b:w.b==p.cell?w.a:-1;if(e>=0&&c.away[e]<best){best=c.away[e];next=e;p.link=B(l);p.back=w.b==p.cell;}}
   if(next<0){p.wait=12;return;}
   if(next/n.area!=p.cell/n.area){V side=p.back?n.link[p.link].pb:n.link[p.link].pa;if(toward(p,side,pace*dt))p.state=Stairs;return;}
   // Look a few steps ahead, so they do not walk in zigzags.
   for(int t=0,q=next;t<4;t++){int m=q;U low=c.away[q];around(c,n,q,[&](int e){if(c.away[e]<low){low=c.away[e];m=e;}});if(m==q||!straight(c,n,p.cell,m))break;q=m;next=q;}
  }
 }else{
  if(!p.n){p.state=Settling;return;}
  next=p.route[p.n-1];if(next==p.cell&&len(n.point(next)-p.foot)<.25f){if(!--p.n)p.state=Settling;return;}
 }
 V goal=n.point(next),dir=goal-p.foot;dir.y=0;float l=__builtin_sqrtf(dir.x*dir.x+dir.z*dir.z);if(l>.001f)dir=dir*(1/l);
 const float move=mn(l,pace*dt);V q=p.foot+dir*move;int e=n.at(p.cell/n.area,q.x,q.z);
 if(e<0||(e!=p.cell&&!open(c,p.cell,e))){// slipped off the line: back to the middle of this place first
  if(toward(p,n.point(p.cell),pace*dt)&&++p.stuck>40){p.n=0;p.stuck=0;p.state=p.knows?Walking:Rising;p.wait=30;if(!p.knows)p.to=p.post;}return;}
 if(e!=p.cell&&c.busy[e]&&p.stuck<(p.knows?5:22)){p.stuck=short(p.stuck+ticks);return;}
 p.stuck=0;p.foot.x=q.x;p.foot.z=q.z;float y=n.point(e).y;p.foot.y+=(y-p.foot.y)*mn(1,.25f*ticks);moveTo(c,p,e);turnTo(p,dir);p.stride+=move*Figures::perMetre(p.knows?3.2f:1.05f);p.moving=true;
}
static void damage(int j,Crowd& c,const Nav& n){
 auto& d=M::fleet.boats[j].damage;
 for(U k=c.cuts;k<d.count;k++){
  V p=d.cuts[k].point();const float r=d.cuts[k].radius()+.12f;
  for(int q=0;q<n.decks;q++){if(n.y[q]+1.7f<p.y-r||n.y[q]-.2f>p.y+r)continue;
   for(float z=p.z-r;z<=p.z+r;z+=pitch)for(float x=p.x-r;x<=p.x+r;x+=pitch){int i=n.at(q,x,z);if(i<0)continue;V t=n.point(i)-p;float y=clamp(0,t.y-.15f,t.y+1.6f);if(t.x*t.x+t.z*t.z+y*y<r*r)c.up[i]=shut;}}
  for(int i=0;i<c.count;i++){Person& a=c.people[i];if(a.state>=Falling)continue;V t=a.foot+V{0,.9f,0}-p;float l=len(t);
   if(l<r+.5f){a.state=Dead;a.seat=false;a.knows=true;a.held=0;}
   // Those nearby see it happen. The rest hear of it.
   else if(!a.knows){U when=simTick+U(l<45?l*7:900+a.seed%900);if(!a.learn||when<a.learn)a.learn=when;}}
 }
 if(H::parted(d)&&!c.split)for(int i=0;i<n.size;i++)if(ab(n.point(i).x-d.seam)<.7f)c.up[i]=shut;
 c.cuts=d.count;c.split=H::parted(d);c.renewed=0;if(working==j)working=-1;
}
static bool guestNear(V p,float range){V a=user.eye-p;if(dot(a,a)<range*range)return true;if(!split)return false;a=guest.eye-p;return dot(a,a)<range*range;}
// Doors with springs: shut again once everybody is clear, unless in a panic.
static void doors(int j,Crowd& c,const Nav&){
 auto& b=M::fleet.boats[j];auto& plan=H::Cabin::plan(c.vessel);
 V me=H::local(b.damage,M::relative(b,user.eye-b.m.p)),you=split?H::local(b.damage,M::relative(b,guest.eye-b.m.p)):me;
 // Once she is holed the bridge shuts the watertight doors. The rest are left.
 for(int i=c.alarm?plan.doors:0;i<plan.total;i++){
  B& latch=b.cabins.latch[i];if(!latch||latch>127){c.shutting[i]=0;continue;}
  if(c.shutting[i]){int t=c.shutting[i]-(simTick&1?3:4);c.shutting[i]=B(t<1?0:t);latch=c.shutting[i];continue;}
  if(latch<127||(simTick+i)%24)continue;
  V p=plan.ports[i].aperture.sill;auto by=[&](V q,float r){V t=q-p;return t.x*t.x+t.z*t.z<r*r&&ab(t.y)<2.6f;};
  bool held=by(me,2.6f)||by(you,2.6f);if(!H::Cabin::wetGate(&b.damage,c.vessel,plan,i))for(int k=0;k<c.count&&!held;k++)held=c.people[k].moving&&by(c.people[k].foot,1.7f);
  if(!held)c.shutting[i]=126;
 }
}
static void step(){
 if(!mapMode||!afloat())return;
 for(int j=0;j<M::total();j++){
  const int v=M::vessel(j);if(!K::own(v)||!K::design(v).posts)continue;
  auto& b=M::fleet.boats[j];auto& d=b.damage;const float range=M::reach(j)+190;
  const bool here=M::pilot()==j||guestNear(b.m.p,range);Crowd* found=crowdFor(b,v,false);
  if(!here&&!found)continue;
  // Out of sight of an unharmed ship: its people make way for another's.
  if(!here&&!d.count){if(!guestNear(b.m.p,range+60))leave(found,j);continue;}
  if(!found&&H::sunk(d))continue;
  if(!found)found=crowdFor(b,v,true);if(!found)continue;
  Crowd& c=*found;auto& n=nav(v);auto& s=K::design(v);
  if(d.count<c.cuts||(!d.count&&c.alarm)){leave(&c,j);continue;}
  if(d.count!=c.cuts||H::parted(d)!=c.split)damage(j,c,n);
  const bool wet=d.count&&(H::flood(d,M::type(j))>.0004f||H::parted(d));
  if(wet&&!c.alarm){c.alarm=true;c.since=simTick;for(int i=0;i<c.count;i++){auto& p=c.people[i];U when=simTick+(p.job?150:420)+p.seed%600;if(!p.knows&&(!p.learn||when<p.learn))p.learn=when;}}
  doors(j,c,n);
  // Seven short blasts and one long: the general emergency signal.
  if(c.alarm&&!H::sunk(d)&&K::design(v).head->half>30){U t=(simTick-c.since)%1500;if(t<74*7?t%74==0:t==74*7)Audio::Mixer::send(Audio::ShipAlarm,M::at(b,{0,K::height[M::type(j)]*.8f,0}),.8f,{},t==74*7);}
  if(H::sunk(d)){for(int i=0;i<c.count;i++){auto& p=c.people[i];if(p.state<Falling||p.state==Dead)p.state=Lost;}}
  if(c.alarm&&!H::sunk(d))waysOut(j,c,n);
  ++c.phase;
  for(int i=0;i<c.count;i++){
   Person& p=c.people[i];if(p.state==Lost||(p.state==Dead))continue;
   if(p.learn&&!p.knows&&simTick>=p.learn){p.knows=true;p.wait=short(p.seed%35);}
   const V at=p.state>=Falling?p.world:M::at(b,p.foot);const int every=guestNear(at,26)?1:guestNear(at,70)?2:4;
   if((c.phase+i)%every)continue;
   act(j,c,n,s,p,every);
   if(p.moving&&p.state<Sliding&&(c.phase+i)%(every*5)<every)H::Cabin::approach(b.cabins,v,p.foot,p.dir,&d);
  }
 }
}
// Somebody who has drowned or fallen, lying face up on the deck or afloat.
static void lying(V centre,V dir,U seed){
 V delta=centre-camera.eye;const float dist=dot(delta,delta);if(dist>145*145||!inView(delta,1.5f,dist)||dist<.18f)return;
 Actors::State s={};s.dir=dir;s.sign=1;s.light=Actors::Casualties::tag|16u;s.p=centre-V{0,.166f,0};s.t=.48f;
 Actors::Model model={s.p,dir,{-dir.z,0,dir.x},atan2f(-dir.z,dir.x)};const int begin=submitted;
 Actors::walkModel(model,{0,4,0,seed,0},s,dist<47*47,0);for(int l=begin;l<submitted&&l<MAX_DRAW;l++)visible[l].rgb|=0x08000000u;++Actors::people;
}
static void draw(){
 if(!mapMode||!afloat())return;
 for(int j=0;j<M::total();j++){
  auto& b=M::fleet.boats[j];const int v=M::vessel(j);if(!K::own(v))continue;Crowd* c=crowdFor(b,v,false);if(!c)continue;auto& n=nav(v);
  V eye=H::local(b.damage,M::relative(b,camera.eye-b.m.p));const bool inside=H::Cabin::plan(v).find(eye)>=0||(eye.y<K::design(v).head->deck&&ab(eye.z)<K::beam[M::type(j)]);
  for(int i=0;i<c->count;i++){
   Person& p=c->people[i];if(p.state==Lost||submitted+96>=MAX_DRAW)continue;
   const bool loose=p.state==Falling||p.state==Afloat;const V foot=loose?p.world:M::at(b,p.foot)+V{0,p.lift,0},to=foot-camera.eye;const float dist=Actors::sq(to);
   const bool out=loose||n.outdoors(p.cell);if(dist>(out?210*210:inside?46*46:38*38)||!inView(to,2,dist)||Actors::sq(to+V{0,1.4f,0})<.3f)continue;
   if(!out&&inside&&ab(p.foot.y-eye.y+1.5f)>7)continue;
   if(p.state==Dead){
    V dir=M::xyz(b,p.dir);float w=M::waterAt(j,p.foot+V{0,.05f,0})-.02f;V r=foot+V{0,.18f,0};r.y=mx(r.y,mn(w,r.y+2.2f));lying(r,dir,p.seed);continue;
   }
   V f=loose?p.dir:M::xyz(b,p.dir);Actors::State s={};s.p=foot;s.dir=f;s.moving=p.moving||p.lift>0;s.stride=p.lift>0?simTick*.12f+p.seed%9:p.stride;s.sign=1;s.panic=p.knows?Actors::clockTime+1:0;
   Actors::Seed src={0,4,0,p.seed,0};Actors::Model model={foot,f,{-f.z,0,f.x},atan2f(-f.z,f.x)};int begin=submitted;
   constexpr int look[]={21,16,17,18,19,20,22,23};
   Actors::walkModel(model,src,s,dist<47*47,look[p.job&7]|(p.vest?256:0)|(p.seat?512:0));++Actors::people;
   if(auto who=Figures::latest()){if(!out)who->open=0;if(loose)continue;H::Frame q(b.damage,p.foot.x);if(q.trim||q.roll)who->up=norm(V{0,.62f,0}+M::xyz(b,q.turn({0,1,0}))*.38f);continue;}
   if(loose)continue;
   H::Frame frame(b.damage,p.foot.x);if(!frame.trim&&!frame.roll){for(int l=begin;l<submitted&&l<MAX_DRAW;l++)visible[l].rgb|=0x08000000u;continue;}
   auto turn=[&](V q){return M::xyz(b,frame.turn(M::relative(b,q)));};
   // Lean back towards upright as anyone would on a slope.
   for(int l=begin;l<submitted&&l<MAX_DRAW;l++){
    Draw& part=visible[l];part.rgb|=0x08000000u;V off=part.p-foot,leant=turn(off);float t=clamp(off.y*.35f,0,.55f);part.p=foot+leant*(1-t)+off*t;
    V axis={cosf(part.yaw),0,-sinf(part.yaw)},up={0,1,0};float cs=cosf(part.tilt),sn=sinf(part.tilt);V fwd=turn(axis*cs+up*sn),u=turn(up*cs-axis*sn),r=cross(fwd,u);
    part.yaw=atan2f(-fwd.z,fwd.x);part.tilt=atan2f(fwd.y,__builtin_sqrtf(fwd.x*fwd.x+fwd.z*fwd.z));part.mat=(part.mat&65535u)|(U(int(8192*atan2f(-r.y,u.y)))<<16);
   }
  }
 }
}
static void where(int j,int state){Crowd* c=crowdFor(M::fleet.boats[j],M::vessel(j),false);if(!c)return;auto& n=nav(M::vessel(j));int m=0;for(int i=0;i<c->count&&m<(state?4:24);i++){auto& p=c->people[i];if(p.state==state){++m;logline("SHIP WHO %d state=%d at %.1f %.1f %.1f deck=%d away=%d link=%d back=%d stuck=%d lift=%.2f",i,state,p.foot.x,p.foot.y,p.foot.z,p.cell/n.area,int(c->away[p.cell]),int(p.link),int(p.back),int(p.stuck),p.lift);}}}
static int tally(int j,int state){Crowd* c=crowdFor(M::fleet.boats[j],M::vessel(j),false);int n=0;if(c)for(int i=0;i<c->count;i++)n+=state<0?c->people[i].knows:c->people[i].state==state;return n;}
}
