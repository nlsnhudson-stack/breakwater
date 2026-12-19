// Additional London journey data. The native tape is compiled from the
// authored river paths, hull descriptions and venue seating by bake-life.cjs.
namespace Passage {
struct Venue {V from;float yaw,x,z,trip,dwell,phase;U role;};
struct Channel {U first,count,start,crafts,bay,stops;float length,speed;};
struct Mark {float x,z,s;};
struct Craft {U lane,type,first,count;};
struct Part {V p,size;U rgb,mat;};
struct Pier {float s,x,z,heading;};
struct Track {float speed,side;};
struct Title {char name[36];int count;char stop[16][36];};
struct Board {V p;float yaw,pixel;U ink;int route,station;char label[36];};
static_assert(sizeof(Title)==616&&sizeof(Board)==68);
Title* titles;
Board* boards;
struct Landing {U route;float s;V point;float dx,dz;};
Landing* stops;
int firstBay[177];
static_assert(sizeof(Venue)==40&&sizeof(Channel)==32&&sizeof(Part)==32);
Venue* staff;
Channel* lanes;
Mark* marks;
Craft* boats;
Part* panels;
Pier* piers;
Track* tracks;
B* patterns;
constexpr int nShips=66;
constexpr int nStaff=9214;
int berth;
const float beam[]={1.46f,1.47f,4.35f,3.75f,3.53f,5.3f};
const float length[]={4.8f,5.f,16.7f,14.65f,9.5f,22.f};
const float height[]={1.72f,2.03f,5.77f,6.44f,6.71f,7.13f};
const float mass[]={.68f,.76f,1.52f,1.91f,2.1f,3.1f};
const float pace[]={1.13f,1.2f,1.14f,.92f,.86f,.72f};
#include "london_rivercraft.inc"
template<class T>T* section(H file,U n){
 T* p=make<T>(n);
 if(!get(file,p,sizeof(T)*n))fail("London life section");
 return p;
}
void init(){
 H file=openf("life.bin");U h[9];
 if(!valid(file)||!get(file,h,sizeof(h))||h[0]!=0x33464c42||h[1]!=nStaff||h[2]!=11||
  h[3]!=5691||h[4]!=nShips||h[5]!=7834||h[6]!=3||h[7]!=9||h[8]!=U(nAgents-nFleet))fail("Missing or incompatible life.bin");
 staff=section<Venue>(file,h[1]);lanes=section<Channel>(file,h[2]);marks=section<Mark>(file,h[3]);
 boats=section<Craft>(file,h[4]);panels=section<Part>(file,h[5]);piers=section<Pier>(file,h[6]);
 tracks=section<Track>(file,h[7]);patterns=section<B>(file,h[8]);
 titles=section<Title>(file,9);boards=section<Board>(file,582);stops=section<Landing>(file,92);closef(file);
 if(nLanes!=177)fail("Bus lane count");
 int next=0;
 for(U i=0;i<nLanes;i++){
  auto& route=Actors::lanes[i];firstBay[i]=next;
  for(U j=0;j<route.nBays;j++,next++){
   if(next>=92||stops[next].route!=i||ab(lines[route.lines+route.nLights+j].at-stops[next].s)>.002f)fail("Bus stop order");
  }
 }
 if(next!=92)fail("Bus stop count");
 for(int j=0;j<9;j++){
  if(titles[j].count<2||titles[j].count>16)fail("Rail title count");
  titles[j].name[35]=0;
  for(auto& row:titles[j].stop)row[35]=0;
 }
 for(int j=0;j<582;j++){
  auto& b=boards[j];
  if(b.route>=9||(b.route>=0&&(b.station<0||b.station>=titles[b.route].count)))fail("Board route");
  b.label[35]=0;
 }
 for(int j=0;j<11;j++){
  Channel& r=lanes[j];
  if(r.count<2||Q(r.first)+r.count>h[3]||!r.crafts||Q(r.start)+r.crafts>nShips||
     Q(r.bay)+r.stops>h[6]||!(r.length>0&&r.speed>0))fail("Invalid Thames route");
 }
 for(int j=0;j<nShips;j++){
  Craft& c=boats[j];
  if(c.lane>=h[2]||c.type>=6||Q(c.first)+c.count>h[5]||!c.count)fail("Invalid vessel");
  Channel& l=lanes[c.lane];
  if(U(j)<l.start||U(j)>=l.start+l.crafts)fail("Invalid vessel sequence");
 }
 Rivercraft::refit();
 berth=nCars+parkCount+reserveCars;
 logline("LIFE venues=%u ships=%u panels=%u piers=%u channels=%u routes=%u",h[1],h[4],h[5],h[6],h[2],h[7]);
}
V point(const Channel& r,float s){
 s=wrap(s,r.length);U lo=r.first,hi=r.first+r.count-1;
 while(hi-lo>1){U m=(lo+hi)>>1;if(marks[m].s<=s)lo=m;else hi=m;}
 auto& a=marks[lo];auto& b=marks[hi];
 float t=(s-a.s)/mx(.00001f,b.s-a.s);
 return {a.x+(b.x-a.x)*t,-4,a.z+(b.z-a.z)*t};
}
void pose(int j){
 auto& a=states[berth+j];auto& c=boats[j];auto& l=lanes[c.lane];
 a.p=point(l,a.t);a.dir=norm(point(l,a.t+1.8f)-point(l,a.t-1.8f));
 a.p.y+=sinf(clockTime*1.43f/__builtin_sqrtf(mass[c.type])+j)*.041f/mass[c.type]-a.stride*.78f;
}
void launch(int j){
 auto& c=boats[j];auto& r=lanes[c.lane];auto& a=states[berth+j];
 a.t=r.length*(j-r.start+.25f)/r.crafts;a.speed=r.speed;a.sign=1;a.moving=true;a.bay=0;
 pose(j);
}
bool pierOpen(const Pier& p){
 if(!Phys::pieces)return true;
 for(int i=-1;i<=1;i++){
  V at={p.x+i*3.92f,-2.57f,p.z-p.heading*(i?1.27f:.51f)};
  bool solid=false;query(at,{.117f,.117f,.117f},[&](int){solid=true;});
  if(!solid)return false;
 }
 return true;
}
void step(float dt){
 for(int j=0;j<nShips;j++){
  if(Live::Thames::loose(j))continue;
  auto& c=boats[j];auto& l=lanes[c.lane];auto& a=states[berth+j];auto& damage=dents[berth+j];
  // A boat that has left its lane no longer holds a place in the queue.
  int ahead=j;
  do{ahead=ahead+1==int(l.start+l.crafts)?int(l.start):ahead+1;}
  while(ahead!=j&&Live::Thames::loose(ahead));
  float gap=ahead==j?l.length:wrap(states[berth+ahead].t-a.t,l.length)-length[c.type]-length[boats[ahead].type];
  float m=mass[c.type],target=l.speed*pace[c.type],landing=1.e8f;
  if(damage.disabled)target=0;
  if(c.type==2&&l.stops){
   if(a.dwell>clockTime&&a.bay&&a.bay<=l.stops&&!pierOpen(piers[l.bay+a.bay-1]))a.dwell=clockTime;
   if(a.dwell>clockTime)target=0;
   else for(U i=0;i<l.stops;i++){
    const Pier& pier=piers[l.bay+i];
    if(a.bay==i+1&&clockTime<a.dwell+12.f)continue;
    float distance=wrap(pier.s-a.t,l.length);
    if(distance<.08f&&a.speed<.68f&&a.stride<.015f){
     if(!pierOpen(pier))continue;
     a.bay=i+1;a.dwell=clockTime+11.4f;target=0;break;
    }
    landing=mn(landing,distance);
   }
   target=mn(target,__builtin_sqrtf(3.25f*landing));
  }
  if(gap<22*m+8)target=mn(target,mx(0,(gap-6.f)*.36f/__builtin_sqrtf(m)));
  a.speed+=clamp(target-a.speed,-dt*2.8f/m,dt*2.8f/m);
  a.speed=mn(a.speed,mx(0,gap-1.5f)/mx(dt,.05f));
  if(landing<1)a.speed=mn(a.speed,landing/mx(.05f,dt));
  a.stride=mn(damage.disabled?.96f:0.f,a.stride+dt*.41f/__builtin_sqrtf(m));
  a.moving=a.speed>.05f;a.t=wrap(a.t+a.speed*dt,l.length);a.stamp=clockTime;pose(j);
 }
}
bool probe(int j,V o,V d,float& range,V& n){
 auto& c=boats[j];bool hit=false;
 for(U p=0;p<c.count;p++){
  const auto& q=panels[c.first+p];
  if(rayBox(o,d,q.p,q.size*.5f,range,n))hit=true;
 }
 return hit;
}
template<class Model>void draw(Model model,const State& a,int j,float d2){
 auto& c=boats[j];float half=length[c.type],w=beam[c.type];
 model.pitch=.002f*sinf(clockTime*1.43f/__builtin_sqrtf(mass[c.type])+j)-a.stride*.028f;
 for(U p=0;p<c.count;p++){
  const auto& q=panels[c.first+p];auto& s=q.size;
  if(d2>450*450&&mx(mx(s.x,s.y),s.z)<.62f)continue;
  model.part(q.p.x,q.p.y,q.p.z,s.x,s.y,s.z,q.rgb,q.rgb==0xffefc9?lamp:q.mat);
 }
 if(a.speed>.92f&&d2<730*730){
  model.damage=nullptr;model.pitch=0;model.p.y=-3.88f;
  for(int side=-1;side<=1;side+=2)for(int i=0;i<16;i++){
   float t=wrap(i/16.f+clockTime*.55f,1.f),wave=sinf(t*29+side*1.53f+j)*.106f;
   model.part(-half*(.67f+t*2.7f),.046f+wave*.25f,w*side*(.85f+t*1.82f)+wave,
       .134f*half,.018f,.12f+w*.207f*(1.f-t),t>.6f?0x638f90:0xb6d5ce);
  }
 }
}
}

