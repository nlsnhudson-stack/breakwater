// Live. A ship owns its people in the same unheeled panel coordinates
// as the player's feet. No road actors, vessel IDs or save rows allocated.
namespace ShipGuest {static const Marine::Walker* deckWalker(int j);}
namespace LondonPassengers {
namespace M=Marine;
namespace H=Actors::Hull;
namespace K=Actors::MarineKit;
constexpr int peopleLimit=30,side=81,area=side*side,mid=side/2,limit=96;
constexpr float pitch=.32f;
struct Person {
 struct Body {V centre,anchor,dir,flow;float tilt,fallSpeed;bool active,wet,free;} body;
 V foot,dir;
 U seed,random;
 float stride,travel;
 int job,wait,n;
 bool alive,moving;
 short route[limit];
};
struct Deck {
 V centre;
 B cells[area];
 Person people[peopleLimit];
 int count;
 V point(int i)const{return centre+V{(i%side-mid)*pitch,0,(i/side-mid)*pitch};}
 int index(V p)const{return mid+fl((p.x-centre.x)/pitch+.5f)+side*(mid+fl((p.z-centre.z)/pitch+.5f));}
 bool open(int i)const{return U(i)<area&&(cells[i]&63)==31;}
};
struct Group {
 Deck floors[M::OnDeck::count];
 int count;
 U cuts;
 bool splitHull,alarm;
};
static Group groups[Thames::count];
static void reset(){memset(groups,0,sizeof groups);}
static float sqr(V p){return dot(p,p);}

// Query the two independent seats once per search, not once per cell.
// A visitor can step into the path after it was planned, so also test
// the next step. Always permit a nearby passenger to move away.
struct Visitors {
 const M::Walker* seats[2];
 explicit Visitors(int j){
  auto& seat=M::fleet.seat;
  seats[0]=seat.driver==j+1&&seat.walk.deck?&seat.walk:nullptr;
  seats[1]=ShipGuest::deckWalker(j);
 }
 bool blocks(V q,float limitSq,const Person* p=nullptr)const{
  for(auto* seat:seats)if(seat){
   float distance=sqr(q-seat->foot);
   if(distance<limitSq&&(!p||distance<sqr(p->foot-seat->foot)))return true;
  }
  return false;
 }
};

// Rasterise only the panels intersecting a landing. Five support samples
// and the standing cylinder match OnDeck. Extra radius covers continuous
// movement between neighbouring samples, including around door posts.
static void survey(Deck& a,int v,int k,const H::Damage& d){
 memset(a.cells,0,sizeof a.cells);
 H::each(d,v,[&](const H::Piece& q){
  V r=q.p-a.centre;
  float top=r.y+q.h.y,base=r.y-q.h.y;
  bool floor=ab(top)<.015f&&q.h.y>.035f;
  if(!floor&&(top<=.05f||base>=4.3f))return;
  constexpr float pad=.30f;
  int x0=mid+fl((r.x-q.h.x-pad)/pitch),x1=mid+fl((r.x+q.h.x+pad)/pitch);
  int z0=mid+fl((r.z-q.h.z-pad)/pitch),z1=mid+fl((r.z+q.h.z+pad)/pitch);
  for(int z=z0<0?0:z0;z<=z1&&z<side;z++)
   for(int x=x0<0?0:x0;x<=x1&&x<side;x++){
    int i=z*side+x;V p=a.point(i),t=p-q.p;
    if(H::parted(d)&&(p.x>=d.seam)!=(q.p.x>=d.seam))continue;
    float dx=ab(t.x)-q.h.x,dz=ab(t.z)-q.h.z;
    B& flags=a.cells[i];
    if(floor){
     if(dz<=.001f){
      if(dx<=.001f)flags|=1;
      if(ab(t.x-.13f)<=q.h.x+.001f)flags|=2;
      if(ab(t.x+.13f)<=q.h.x+.001f)flags|=4;
     }
     if(dx<=.001f){
      if(ab(t.z-.13f)<=q.h.z+.001f)flags|=8;
      if(ab(t.z+.13f)<=q.h.z+.001f)flags|=16;
     }
    }else if(base>=1.79f){if(dx<=0&&dz<=0)flags|=64;}
    else if(mx(0,dx)*mx(0,dx)+mx(0,dz)*mx(0,dz)<pad*pad)flags|=32;
   }
 });
 for(int i=0;i<area;i++)if(a.open(i)){
  V p=a.point(i);
  if(H::parted(d)&&ab(p.x-d.seam)<.42f)a.cells[i]|=32;
  // Each trawler room shares one level. Do not spawn two watches in
  // the same passage or let their independent routes overlap.
  if(M::OnDeck::ocean(v))for(int t=0;t<M::OnDeck::count;t++)if(t!=k){
   V other=M::OnDeck::stops[v-K::first][t].foot;
   if(ab(other.y-p.y)<.01f&&sqr(p-other)<sqr(p-a.centre)+.25f)a.cells[i]|=32;
  }
 }
}
static bool crowd(const Deck& a,const Person* self,V p,float space){
 for(int i=0;i<a.count;i++){
  auto& b=a.people[i];
  if(&b!=self&&b.alive&&sqr(b.foot-p)<space*space&&(!self||sqr(b.foot-p)<sqr(b.foot-self->foot)))return true;
 }
 return false;
}
// One bounded search per new destination. Do not cut diagonally through
// cabin corners. Only queue dry neighbours connected to the current feet.
static short queue[area],parent[area],depth[area];
static int search(const Deck& a,int start,const H::Damage& d,const Person* self,int range,int jShip){
 if(!a.open(start))return 0;
 memset(parent,255,sizeof parent);
 H::Frame frame(d,a.point(start).x);
 Visitors visitors(jShip);
 int n=1;queue[0]=start;parent[start]=start;depth[start]=0;
 for(int h=0;h<n;h++){
  int i=queue[h];
  if(depth[i]>=range)continue;
  int next[]={i-1,i+1,i-side,i+side};
  for(int j:next){
   if(!a.open(j)||parent[j]>=0||ab(float(j%side-i%side))>1)continue;
   V p=a.point(j);
   if(self&&(frame.at(p).y+M::fleet.boats[jShip].m.p.y<M::waterAt(jShip,p)+.10f||crowd(a,self,p,.56f)))continue;
   if(self&&visitors.blocks(p,.72f,self))continue;
   parent[j]=i;depth[j]=depth[i]+1;queue[n++]=j;
  }
 }
 return n;
}
static void spawn(Deck& a,int j,int k,const H::Damage& d,float yaw){
 int t=M::type(j),start=mid*side+mid;
 float best=1.6f;
 for(int i=0;i<area;i++)if(a.open(i)){
  float dist=sqr(a.point(i)-a.centre);
  if(dist<best){best=dist;start=i;if(!dist)break;}
 }
 if(best>=1.6f)return;
 int n=search(a,start,d,nullptr,60,j);
 Visitors visitors(j);
 V f={cosf(yaw),0,sinf(yaw)},r={-f.z,0,f.x};
 constexpr int passengerCount[][6]={{28,24,14,10,20,4},{28,16,17,16,19,4}};
 int target=t==8?1:t==6?passengerCount[M::vessel(j)==K::first+3][k]:t==7?(k==5?3:4):t<4?3:1;
 for(int l=0;l<target;l++){
  U seed=U(j*257+k*11+l+1)*2654435761u;
  float forward=2.45f+.96f*l+float((seed>>12)%14)*.097f;
  float across=(l&1?1.f:-1.f)*(.54f+.078f*((seed>>3)%17));
  V want=a.centre+f*forward+r*across;
  if(l>=4){
   float angle=2.39996f*l+k,radius=3.f+.098f*((seed>>14)%94);
   want=a.centre+(f*cosf(angle)+r*sinf(angle))*radius;
  }
  int pick=-1;float score=1e8f;
  for(int h=0;h<n;h++){
   int i=queue[h];V p=a.point(i);
   if(sqr(p-a.centre)<.66f||crowd(a,nullptr,p,1.f)||visitors.blocks(p,.72f))continue;
   float cost=sqr(want-p);
   if(cost<score){score=cost;pick=i;}
  }
  if(pick<0)break;
  Person& p=a.people[a.count++];
  p.foot=a.point(pick);p.alive=true;
  p.dir=norm((a.centre+f*3.9f-p.foot)+r*.25f);
  if(sqr(p.dir)<.5f)p.dir=f;
  p.random=p.seed=seed;p.stride=.061f*(seed%101);
  p.wait=l?int(p.seed%71):0;
  p.job=(t==7||t==8||t==4||t==5||k==5)?11:(!l&&k==0?12:0);
 }
}
static void route(Deck& a,Person& p,const H::Damage& d,bool alarm,int j){
 int start=a.index(p.foot),n=search(a,start,d,&p,alarm?36:17,j);
 p.random=p.random*1664525u+1013904223u;
 float best=-1e8f;int goal=start;
 H::Frame frame(d,p.foot.x);
 // Prefer an open, high stretch of deck. In enclosed rooms head for
 // the centre passage and favour the end opposite the flooded holds.
 float away=d.water[0]+d.water[2]-d.water[1]-d.water[3];
 if(ab(away)<.00001f)away=p.foot.x<0?1.f:-1.f;
 float sign=away>0?1.f:-1.f;
 for(int h=0;h<n;h++){
  int i=queue[h];V q=a.point(i);
  if(crowd(a,&p,q,.85f))continue;
  float score;
  if(alarm){
   bool enclosed=a.cells[i]&64;
   score=(enclosed?-ab(q.z)*.8f:10.f)+frame.at(q).y*3.f+sign*q.x*.59f-.027f*depth[i];
   score+=float((U(i)*2654435761u^p.seed)>>27)*.012f;
  }else{
   if(depth[i]<4)continue;
   score=float(((U(i)^p.random)*2654435761u)>>16);
  }
  if(score>best){goal=i;best=score;}
 }
 p.n=0;
 for(int i=goal;i!=start;i=parent[i])p.route[p.n++]=i;
 if(sqr(p.foot-a.point(start))>.00001f)p.route[p.n++]=start;
 p.wait=p.n?0:23+int(p.random%34);
}
static void walk(Deck& a,Person& p,const H::Damage& d,bool alarm,int j){
 p.moving=false;
 if(!p.alive)return;
 if(p.wait){--p.wait;return;}
 if(!p.n)route(a,p,d,alarm,j);
 if(!p.n)return;
 V next=a.point(p.route[p.n-1]),delta=next-p.foot;
 float distance=len(delta),speed=(alarm?3.20f:1.02f)+float(p.seed%28)*.01f;
 float move=mn(distance,speed/60.f);
 V dir=distance>.00001f?delta/distance:p.dir;
 V q=p.foot+dir*move;
 if(M::at(M::fleet.boats[j],next).y<M::waterAt(j,next)+.09f||H::Cabin::blocked(M::fleet.boats[j].cabins,M::vessel(j),q)||crowd(a,&p,q,.53f)||Visitors(j).blocks(q,.55f,&p)){
  p.n=0;p.wait=8+int(p.seed%9);return;
 }
 V turn=p.dir*.7f+dir*.3f;p.dir=dot(p.dir,dir)<-.95f?dir:turn/len(turn);
 p.foot=q;p.travel+=move;p.stride+=move*Figures::perMetre(alarm?3.2f:1.05f);p.moving=true;
 if(distance<=move&&!--p.n)p.wait=alarm?32+int(p.seed%31):47+int(p.random%140);
}
// The same surviving panels and two moving frames used by Swim::escape.
// Bodies have no swim input. Buoyancy lifts them relative to a descending
// ceiling only where their swept head, torso and legs can actually pass.
static void beginBody(Person& p,const M::Boat& b,bool wet){
 auto& w=p.body;w={};w.active=true;w.wet=wet;
 w.anchor=p.foot+V{0,.88f,0};w.centre=M::at(b,w.anchor);w.dir=M::xyz(b,p.dir);
 w.flow=p.moving?w.dir*1.45f:V{};
 p.alive=p.moving=false;
 // Start parallel to the deck normal when a steeply listing vessel
 // reaches the water. This keeps the torso inside the original cabin.
 V normal=M::xyz(b,H::Frame(b.damage,p.foot.x).turn({0,1,0}));
 float slope=len(V{normal.x,0,normal.z});
 if(slope>.08f){
  w.tilt=atan2f(slope,normal.y);
  w.dir=V{-normal.x,0,-normal.z}/slope;
 }
}
static void drift(Person& p,int j){
 auto& w=p.body;auto& b=M::fleet.boats[j];auto& d=b.damage;
 H::Frame frames[]={H::Frame(d,-100),H::Frame(d,100)};
 auto& near=Swim::nearPanels;near.n=0;
 float carry=0;
 if(!w.free){
  V carried=M::at(b,w.anchor);
  carry=clamp(carried.y-w.centre.y,-.55f,.55f);w.centre=carried;
  V q=M::relative(b,w.centre-b.m.p);
  V local[]={frames[0].from(q),frames[1].from(q)};
  bool parted=H::parted(d);
  H::each(d,M::vessel(j),[&](const H::Piece& panel){
   int half=parted&&panel.p.x>=d.seam;
   V delta=local[half]-panel.p;
   constexpr float reach=1.69f;
   if(ab(delta.x)<panel.h.x+reach&&ab(delta.y)<panel.h.y+reach&&ab(delta.z)<panel.h.z+reach)
    near.add({panel.p,panel.h,half});
  });
 }
 auto clear=[&](V centre,V dir,float tilt){
  if(!near.n)return true;
  float s=sinf(tilt),c=cosf(tilt);
  V line=M::relative(b,V{0,c,0}-dir*s),right=M::relative(b,V{dir.z,0,-dir.x});
  V q=M::relative(b,centre-b.m.p);
  V pos[]={frames[0].from(q),frames[1].from(q)};
  V axis[]={frames[0].undo(line),frames[1].undo(line)};
  V sideAxis[]={frames[0].undo(right),frames[1].undo(right)};
  for(int i=0;i<near.n;i++){
   auto& panel=near[i];int half=panel.half;
   auto intersects=[&](V r,float radius){
    float x=mx(0,ab(r.x)-panel.h.x),y=mx(0,ab(r.y)-panel.h.y),z=mx(0,ab(r.z)-panel.h.z);
    return x*x+y*y+z*z<radius*radius;
   };
   V r=pos[half]-panel.p;
   for(int n=-2;n<=2;n++)if(intersects(r+axis[half]*(n*.342f),n==2||n==-2?.17f:.227f))return false;
   V shoulder=r+axis[half]*.18f,arm=sideAxis[half]*(.22f+.25f*s);
   if(intersects(shoulder+arm,.118f)||intersects(shoulder-arm,.118f))return false;
  }
  return true;
 };
 constexpr float flat=1.57079633f;
 float tilt=w.tilt+clamp(flat-w.tilt,-.024f,.024f);
 if(clear(w.centre,w.dir,tilt))w.tilt=tilt;
 else if(w.tilt<.04f&&clear(w.centre,-w.dir,tilt)){w.dir=-w.dir;w.tilt=tilt;}
 float water=(w.free?Swim::datum():M::waterAt(j,w.anchor))-.016f+.38f*Swim::swell(w.centre,simTick/60.f);
 // Losing a floor on a dry deck also leaves a physical body. Let it
 // fall until the next surviving surface or the first contact with water.
 if(!w.wet&&w.centre.y-.684f*cosf(w.tilt)-.18f<=water)w.wet=true;
 float t=simTick/60.f+float(p.seed%257);
 V current={.095f+.13f*sinf(.57f*t),0,.147f*cosf(.73f*t)};
 if(!w.free){
  // A local eddy carries a body towards a nearby opening. Do not steer
  // it through a solid wall, or pull it down towards a lower breach.
  float closest=13.f;V pull={};
  for(U i=0;i<d.count;i++){
   const auto& cut=d.cuts[i];if(cut.radius()<.4f)continue;
   V delta=M::at(b,cut.point())-w.centre;
   if(delta.y<-.8f||delta.y>1.6f)continue;
   float dist=sqr(delta);
   if(dist<closest){closest=dist;pull={delta.x,0,delta.z};}
  }
  current+=pull*(.48f/mx(.65f,len(pull)));
 }
 if(w.wet)w.flow+=(current-w.flow)*.024f;
 else w.flow=w.flow*.94f;
 V move=w.flow/60.f;
 if(w.wet)move.y=clamp((water-w.centre.y)*3.f,-1.3f,1.13f)/60.f-carry;
 else{
  w.fallSpeed=mn(19.f,w.fallSpeed+9.81f/60.f);
  move.y=-w.fallSpeed/60.f;
 }
 // Resolve gravity along the deck axes so a blocked normal component
 // still leaves the downhill component free to move.
 if(!w.wet&&!w.free){
  H::Frame f(d,w.anchor.x);
  V local=f.undo(M::relative(b,move));
  int steps=1+int(len(local)/.063f);
  for(int n=0;n<steps;n++)for(int axis=0;axis<3;axis++){
   V part=axis==0?V{0,local.y,0}:axis==1?V{local.x,0,0}:V{0,0,local.z};
   V q=w.centre+M::xyz(b,f.turn(part))/float(steps);
   if(clear(q,w.dir,w.tilt))w.centre=q;
   else if(!axis&&M::OnDeck::walkable(f))w.fallSpeed=0;
  }
  move={};
 }
 int steps=1+int(len(move)/.063f);
 for(int step=0;step<steps;step++)for(int k=0;k<3;k++){
  V q=w.centre;
  if(!k)q.y+=move.y/steps;
  else if(k==1)q.x+=move.x/steps;
  else q.z+=move.z/steps;
  if(q.y>=H::seaBed()+.24f&&clear(q,w.dir,w.tilt)&&(!w.free||M::Helm::thames(q)))w.centre=q;
  else if(!k&&!w.wet)w.fallSpeed=0;
 }
 if(!w.free){
  w.anchor=H::local(d,M::relative(b,w.centre-b.m.p));int k=M::type(j);
  if(ab(w.anchor.x)>K::length[k]+1.1f||ab(w.anchor.z)>K::beam[k]+1.1f||
     w.anchor.y>K::height[k]+1.1f||w.anchor.y< -10)w.free=true;
 }
}
static void drawBody(const Person& p){
 auto& w=p.body;V delta=w.centre-camera.eye;
 float dist=sqr(delta);
 if(dist>145*145||!inView(delta,1.5f,dist)||dist<.18f)return;
 Actors::State s={};s.dir=w.dir;s.sign=1;
 s.light=Actors::Casualties::tag|16u;
 s.p=w.centre-V{0,.84f*cosf(w.tilt)+.166f*sinf(w.tilt),0};
 s.t=.48f*(1.f-__builtin_sqrtf(mx(0,1-w.tilt/1.57079633f)));
 Actors::Seed src={0,4,0,p.seed,0};
 Actors::Model model={s.p,w.dir,{ -w.dir.z,0,w.dir.x },atan2f(-w.dir.z,w.dir.x)};
 int begin=submitted;
 Actors::walkModel(model,src,s,dist<47*47,p.job);
 for(int l=begin;l<submitted&&l<MAX_DRAW;l++)visible[l].rgb|=0x08000000u;
 ++Actors::people;
}
// Pedestrians knocked off the quay already use the persistent casualty
// record. Keep that record, including their original cause of injury.
// Test the actual water footprint so underground routes are unaffected.
static void bank(Actors::State& a){
 float sea=Swim::datum();
 if(a.p.y>sea+.025f||a.p.y<sea-.86f||!Actors::Casualties::down(a)||!Swim::water(a.p))return;
 a.light|=16u;a.parked=true;a.stamp=Actors::clockTime;
 float target=sea-.18f+.38f*Swim::swell(a.p,simTick/60.f);
 a.p.y+=clamp(target-a.p.y,-.03f,.022f);
 a.dwell=0;a.speed*=.962f;a.cruise*=.962f;
 V q=a.p+V{a.speed+.09f,0,a.cruise+.035f}/60.f;
 if(Swim::water(q))a.p=q;
}
static bool hidden(int j){
 return j<Thames::first&&Actors::states[Actors::Passage::berth+j].hidden;
}
static void step(){
 if(streetMode||merseyMode||skiptonMode)return;
 for(int i=Actors::nFleet;i<Actors::nAgents;i++)if(Actors::Casualties::down(i))bank(Actors::states[i]);
 for(auto& a:Actors::Staff06::states)if(Actors::Casualties::down(a))bank(a);
 for(int j=0;j<Thames::count;j++){
  int v=M::vessel(j),t=M::type(j);
  auto& b=M::fleet.boats[j];auto& d=b.damage;
  if(t<2||((H::sunk(d)||hidden(j))&&!M::wreck(j)))continue;
  float range=184.f+K::length[t];
  if(M::pilot()!=j&&sqr(user.eye-b.m.p)>range*range&&(!split||sqr(guest.eye-b.m.p)>range*range))continue;
  Group& g=groups[j];
  bool fresh=!g.count,changed=fresh||d.count!=g.cuts||g.splitHull!=H::parted(d);
  bool alarm=H::flood(d,t)>.000001f||H::parted(d)||d.count!=0;
  bool redirect=changed||alarm!=g.alarm;
  g.count=M::OnDeck::ocean(v)?M::OnDeck::count:1;
  g.cuts=d.count;g.splitHull=H::parted(d);g.alarm=alarm;
  for(int k=0;k<g.count;k++){
   Deck& a=g.floors[k];
   if(changed){
    float yaw=0;
    if(M::OnDeck::ocean(v)){
     auto& s=M::OnDeck::stops[v-K::first][k];
     a.centre=s.foot;yaw=s.yaw;
    }else{
     auto& z=Live::Deck::zones[t];
     a.centre={(z.min+z.max)*.5f,z.floor,0};
    }
    survey(a,v,k,d);
    if(fresh)spawn(a,j,k,d,yaw);
   }
   for(int i=0;i<a.count;i++){
    Person& p=a.people[i];
    if(p.alive){
     bool wet=M::at(b,p.foot).y<=M::waterAt(j,p.foot)+.08f;
     if(wet||!M::OnDeck::walkable(H::Frame(d,p.foot.x))||(changed&&!fresh&&(!a.open(a.index(p.foot))||!M::OnDeck::standing(v,d,p.foot))))
      beginBody(p,b,wet);
    }
    if(p.body.active){drift(p,j);continue;}
    if(redirect&&(!fresh||alarm))p.wait=p.n=0;
    walk(a,p,d,alarm,j);
   }
  }
 }
}
// Use the existing animated people, then compose each limb's local tilt
// with both axes of the vessel's heel, including separated hull sections.
static void draw(){
 if(streetMode||merseyMode||skiptonMode)return;
 for(int j=0;j<Thames::count;j++){
  auto& g=groups[j];auto& b=M::fleet.boats[j];
  if(!g.count||((H::sunk(b.damage)||hidden(j))&&!M::wreck(j))||g.cuts!=b.damage.count)continue;
  float range=153.f+K::length[M::type(j)];
  if(sqr(camera.eye-b.m.p)>range*range)continue;
  for(int k=0;k<g.count;k++){
   Deck& a=g.floors[k];
   for(int i=0;i<a.count;i++){
    Person& p=a.people[i];
    if(p.body.active&&submitted+96<MAX_DRAW){drawBody(p);continue;}
    if(!p.alive||submitted+96>=MAX_DRAW)continue;
    V foot=M::at(b,p.foot),to=foot-camera.eye;
    float dist=sqr(to);
    if(dist>145*145||!inView(to,2,dist)||sqr(to+V{0,1.4f,0})<.44f)continue;
    V f=M::xyz(b,p.dir);
    Actors::State s={};s.p=foot;s.dir=f;s.moving=p.moving;s.stride=p.stride;s.sign=1;
    s.panic=g.alarm?Actors::clockTime+1:0;
    Actors::Seed src={0,4,0,p.seed,0};
    Actors::Model model={foot,f,{-f.z,0,f.x},atan2f(-f.z,f.x)};
    int begin=submitted;
    Actors::walkModel(model,src,s,dist<47*47,p.job);
    ++Actors::people;
    H::Frame frame(b.damage,p.foot.x);
    auto turn=[&](V v){return M::xyz(b,frame.turn(M::relative(b,v)));};
    for(int l=begin;l<submitted&&l<MAX_DRAW;l++){
     Draw& part=visible[l];
     part.rgb|=0x08000000u;
     if(!frame.trim&&!frame.roll)continue;
     part.p=foot+turn(part.p-foot);
     V axis={cosf(part.yaw),0,-sinf(part.yaw)},up={0,1,0};
     float c=cosf(part.tilt),sine=sinf(part.tilt);
     V fwd=turn(axis*c+up*sine),u=turn(up*c-axis*sine),r=cross(fwd,u);
     part.yaw=atan2f(-fwd.z,fwd.x);
     part.tilt=atan2f(fwd.y,__builtin_sqrtf(fwd.x*fwd.x+fwd.z*fwd.z));
     part.mat=(part.mat&65535u)|(U(int(8192*atan2f(-r.y,u.y)))<<16);
    }
   }
  }
 }
}
}
