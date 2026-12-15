// Live. A ship owns its people in the same unheeled panel coordinates
// as the player's feet. No road actors, vessel IDs or save rows allocated.
namespace LondonPassengers {
namespace M=Marine;
namespace H=Actors::Hull;
namespace K=Actors::MarineKit;
constexpr int side=57,area=side*side,mid=side/2,limit=96;
constexpr float pitch=.32f;
struct Person {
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
 Person people[4];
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
 int n=1;queue[0]=start;parent[start]=start;depth[start]=0;
 for(int h=0;h<n;h++){
  int i=queue[h];
  if(depth[i]>=range)continue;
  int next[]={i-1,i+1,i-side,i+side};
  for(int j:next){
   if(!a.open(j)||parent[j]>=0||ab(float(j%side-i%side))>1)continue;
   V p=a.point(j);
   if(frame.at(p).y<.10f||(self&&crowd(a,self,p,.56f)))continue;
   auto& seat=M::fleet.seat;
   if(self&&seat.driver==jShip+1&&seat.walk.deck&&sqr(p-seat.walk.foot)<.72f&&
      sqr(p-seat.walk.foot)<sqr(self->foot-seat.walk.foot))continue;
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
  if(dist<best&&H::place(d,a.point(i)).y>.10f){best=dist;start=i;if(!dist)break;}
 }
 if(best>=1.6f)return;
 int n=search(a,start,d,nullptr,32,j);
 V f={cosf(yaw),0,sinf(yaw)},r={-f.z,0,f.x};
 int target=t==8?1:t==6?(k==5?2:4):t==7?2:t<4?3:1;
 for(int l=0;l<target;l++){
  U seed=U(j*257+k*11+l+1)*2654435761u;
  float forward=2.45f+.96f*l+float((seed>>12)%14)*.097f;
  float across=(l&1?1.f:-1.f)*(.54f+.078f*((seed>>3)%17));
  V want=a.centre+f*forward+r*across;
  int pick=-1;float score=1e8f;
  for(int h=0;h<n;h++){
   int i=queue[h];V p=a.point(i);
   if(sqr(p-a.centre)<.66f||crowd(a,nullptr,p,1.f))continue;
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
 int start=a.index(p.foot),n=search(a,start,d,&p,alarm?limit-1:17,j);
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
 if(H::place(d,p.foot).y<.08f){p.alive=false;return;}
 if(p.wait){--p.wait;return;}
 if(!p.n)route(a,p,d,alarm,j);
 if(!p.n)return;
 V next=a.point(p.route[p.n-1]),delta=next-p.foot;
 float distance=len(delta),speed=(alarm?3.20f:1.02f)+float(p.seed%28)*.01f;
 float move=mn(distance,speed/60.f);
 V dir=distance>.00001f?delta/distance:p.dir;
 V q=p.foot+dir*move;
 auto& seat=M::fleet.seat;
 if(H::place(d,next).y<.09f||crowd(a,&p,q,.53f)||
    (seat.driver==j+1&&seat.walk.deck&&sqr(q-seat.walk.foot)<.55f&&sqr(q-seat.walk.foot)<sqr(p.foot-seat.walk.foot))){
  p.n=0;p.wait=8+int(p.seed%9);return;
 }
 V turn=p.dir*.7f+dir*.3f;p.dir=dot(p.dir,dir)<-.95f?dir:turn/len(turn);
 p.foot=q;p.travel+=move;p.stride+=move*(alarm?5.4f:6.3f);p.moving=true;
 if(distance<=move&&!--p.n)p.wait=alarm?32+int(p.seed%31):47+int(p.random%140);
}
static bool hidden(int j){
 return j<Thames::first&&Actors::states[Actors::Passage::berth+j].hidden;
}
static void step(){
 if(streetMode||merseyMode||skiptonMode)return;
 for(int j=0;j<Thames::count;j++){
  int v=M::vessel(j),t=M::type(j);
  auto& b=M::fleet.boats[j];auto& d=b.damage;
  if(t<2||H::sunk(d)||hidden(j))continue;
  float range=184.f+K::length[t];
  if(M::pilot()!=j&&sqr(user.eye-b.m.p)>range*range&&(!split||sqr(guest.eye-b.m.p)>range*range))continue;
  Group& g=groups[j];
  bool fresh=!g.count,changed=fresh||d.count!=g.cuts||g.splitHull!=H::parted(d);
  bool alarm=H::flood(d)>.000001f||H::parted(d)||d.count!=0;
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
    if(changed&&!fresh&&p.alive&&(!a.open(a.index(p.foot))||!M::OnDeck::standing(v,d,p.foot)))p.alive=false;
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
  if(!g.count||H::sunk(b.damage)||hidden(j)||g.cuts!=b.damage.count)continue;
  float range=153.f+K::length[M::type(j)];
  if(sqr(camera.eye-b.m.p)>range*range)continue;
  for(int k=0;k<g.count;k++){
   Deck& a=g.floors[k];
   for(int i=0;i<a.count;i++){
    Person& p=a.people[i];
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
