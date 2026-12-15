// Included inside Actors. A walker keeps its route clock while it detours.
// The pedestrian's unused road-bay field records a quarter-metre incident
// location, so the existing population snapshot includes its escape bearing.
extern bool secondView;
extern V guest;
namespace LondonFlee {
static V flat(V p){p.y=0;return p;}
static V origin(const State& a){
 return {(int(a.bay&65535)-32768)*.25f,a.p.y,(int(a.bay>>16)-32768)*.25f};
}
static void alert(int id,V p,float seconds){
 auto& a=states[id];
 if(Casualties::down(id))return;
 if(a.bay&&a.panic>clockTime&&sq(a.p-origin(a))<sq(flat(a.p-p))*.65f)return;
 auto pack=[](float v){return U(clamp(fl(v*4+.5f)+32768.f,1,65535));};
 a.bay=pack(p.x)|(pack(p.z)<<16);
 a.panic=mx(a.panic,clockTime+seconds*(.85f+.01f*(seeds[id].seed%33)));
 a.speed=a.cruise=a.dwell=a.hold=a.check=0;
}
// Notify pedestrians only. Calling the general damage reaction from a
// casualty would trigger fresh vehicle hits and more casualties.
static void alarm(V p,float radius){
 if(streetMode||!states)return;
 for(int i=nFleet;i<nAgents;i++){
  auto& a=states[i];
  if(!a.hidden&&sq(a.p-p)<radius*radius&&ab(a.p.y-p.y)<4.6f)alert(i,p,3.75f);
 }
}
// Compact, transient broad phase. Rebuilt after traffic moves and before
// walkers advance. Each cell contains only vehicles and approaching chunks
// intersecting this 8 m square. No transient pointers survive a reset.
struct Link {int item,next;U key;};
static Link links[32768];
static int head[4096],used;
static U key(int x,int z){return (U(x)&65535u)|(U(z)<<16);}
static int slot(U k){return int(Phys::mix(k)&4095);}
static void add(int item,V p,V h){
 int left=fl((p.x-h.x)*.125f),right=fl((p.x+h.x)*.125f);
 int front=fl((p.z-h.z)*.125f),back=fl((p.z+h.z)*.125f);
 for(int x=left;x<=right;x++)for(int z=front;z<=back;z++){
  if(used>=32768)return;
  U k=key(x,z);int& first=head[slot(k)];
  links[used]={item,first,k};first=used++;
 }
}
static bool nearby(V p,float range){
 return sq(p-observer)<range*range||(secondView&&sq(p-guest)<range*range);
}
static void prepare(){
 used=0;memset(head,255,sizeof head);
 for(int j=0;j<nNear;j++){
  int id=neighbours[j];auto& a=states[id];
  if(id>=Passage::berth||a.hidden)continue;
  U type=seeds[id].kind;
  V flank={-a.dir.z,0,a.dir.x},lead=a.dir*(a.moving?mn(9.f,a.speed*.58f):0);
  add(id,a.p+lead*.5f,Phys::mag(a.dir)*halfLength(type)+Phys::mag(flank)*halfWidth(type)+
      Phys::mag(lead)*.5f+V{1.4f,0,1.4f});
 }
 if(!Phys::moving)return;
 for(int i=0;i<Phys::live06.n&&used<32768;i++){
  int j=Phys::live06[i];auto& b=Phys::bodies[j];
  if(b.pinned||b.asleep||b.mass<.012f||!nearby(b.p,118)||sq(b.v)<5.f)continue;
  V lead=b.v*mn(.4f,9.f/len(b.v));
  add(~j,b.p+lead*.5f,Phys::least(b.ext,V{25,25,25})+Phys::mag(lead)*.5f+V{1.8f,0,1.8f});
 }
}
template<class F>static bool visit(V p,F fn){
 U k=key(fl(p.x*.125f),fl(p.z*.125f));
 for(int j=head[slot(k)];j>=0;j=links[j].next)
  if(links[j].key==k&&fn(links[j].item))return true;
 return false;
}
static bool dangerAt(int id){
 auto& a=states[id];
 return visit(a.p,[&](int item){
  if(item>=0){
   const auto& car=states[item];
   if(!car.moving||car.speed<3.f||ab(a.p.y-car.p.y)>1.f)return false;
   U type=seeds[item].kind;
   V d=a.p-car.p,side={-car.dir.z,0,car.dir.x};
   float across=dot(side,d),along=dot(car.dir,d),edge=halfWidth(type),front=halfLength(type);
   if(ab(across)>edge+.24f||along<-front)return false;
   if(along<front+.16f&&ab(across)<edge+.14f&&car.speed>=4.f){
    return Casualties::hit(id,a.p+V{0,.76f,0}-side*clamp(across,-.18f,.18f),
                           car.dir*car.speed,car.speed,Casualties::Vehicle);
   }
   if(along>0&&along-front<mn(9.f,car.speed*.57f)){
    // A sideways escape clears the lane faster than running ahead.
    float sign=across<0?-1.f:1.f;
    alert(id,a.p-side*(sign*1.5f),1.26f);
   }
   return false;
  }
  const auto& b=Phys::bodies[~item];
  V torso=a.p+V{0,.86f,0},d=torso-b.p;
  float t=clamp(dot(d,b.v)/sq(b.v),0,.4f);
  if(!Phys::together(d-b.v*t,b.ext+V{1.1f,1.78f,1.1f})&&
     !Phys::together(d,b.ext+V{.24f,.85f,.24f}))return false;
  float force=len(b.v)*clamp(__builtin_sqrtf(b.mass*4),.12f,1.6f);
  if(force<2.4f)return false;
  for(int n=b.first;n>=0;n=Phys::parts[n].next){
   auto& part=Phys::parts[n];V q=Phys::world(b,part),h=b.r.extent(part.h);
   if(force>=4&&Phys::together(q-torso,h+V{.19f,.84f,.19f})){
    V normal;float depth;
    if(Phys::intersect(q-torso,b.r,part.h,Phys::flat,{.19f,.84f,.19f},normal,depth))
     return Casualties::hit(id,Casualties::debrisContact(a,q),b.v,force,Casualties::Debris);
   }
   if(t>0&&Phys::together(torso-q-b.v*t,h+V{.83f,1.52f,.83f}))alert(id,q+b.v*t,2.87f);
  }
  return false;
 });
}
// A proposed step must have support and headroom. Ignore grass proxies
// while retaining ordinary kerbs, walls, deformed ground and loose rubble.
static bool clear(V from,V& q){
 float ground=-1000;
 bool blocked=false;
 V center=q+V{0,.70f,0},h={.19f,1.13f,.19f};
 auto test=[&](int,const Box& b){
  if((b.flags&16384)||(b.flags&255)==8)return;
  float top=b.p.y+.5f*b.s.y;
  if(top<=from.y+.295f){
   if(ab(q.x-b.p.x)<=.5f*b.s.x&&ab(q.z-b.p.z)<=.5f*b.s.z)ground=mx(ground,top);
  }else if(b.p.y-.5f*b.s.y<from.y+1.68f)blocked=true;
 };
 query(center,h,[&](int i){if(!Terrain::ignore(i))test(i,boxes[i]);});
 if(blocked)return false;
 Phys::soilQuery(center,h,test);
 if(blocked)return false;
 if(ground<from.y-.39f&&Phys::pieces)ground=Phys::floor(q+V{0,.29f,0},.68f,true);
 if(ground<from.y-.39f)return false;
 q.y=ground;
 if(Phys::pieces&&Phys::overlap(q+V{0,.954f,0},{.178f,.739f,.178f}))return false;
 if((sq(flat(q-observer))<.32f&&sq(q-observer)<6&&sq(flat(q-observer))<sq(flat(from-observer)))||
    (secondView&&sq(flat(q-guest))<.32f&&sq(q-guest)<6&&sq(flat(q-guest))<sq(flat(from-guest))))return false;
 return !visit(q,[&](int id){
  if(id<0)return false;
  auto& car=states[id];V d=q-car.p;
  if(ab(d.y)>1.21f)return false;
  V side={-car.dir.z,0,car.dir.x};
  float x=dot(d,car.dir),z=ab(dot(d,side)),w=halfWidth(seeds[id].kind)+.29f;
  float l=halfLength(seeds[id].kind)+.24f;
  if(z>=w||x< -l||x>l+(car.moving?mn(5.f,car.speed*.38f):0))return false;
  // A walker already in the path may keep moving out of it.
  return z<=ab(dot(from-car.p,side))+.0001f||x<l;
 });
}
// Don't advance route time during a detour. Rejoin the nearest safe segment
// on that same route, even when the original stopping point was destroyed.
static void rejoin(State& a,const Route& route){
 V heading=a.dir;bool moving=false;
 float best=sq(a.p-sample(route,a.t,heading,moving));
 auto* points=frames+route.first;
 for(U i=1;i<route.count;i++){
  V p=points[i-1].pos,d=points[i].pos-p;
  float mix=clamp(dot(a.p-p,d)/mx(.0001f,sq(d)),0,1);
  V q=p+d*mix;
  if(ab(q.y-a.p.y)>.58f||sq(q-a.p)>=best)continue;
  a.t=points[i-1].t+(points[i].t-points[i-1].t)*mix;
  best=sq(q-a.p);
 }
}
static bool step(int id,float elapsed){
 auto& a=states[id];
 if(a.hidden)return false;
 if(nearby(a.p,103.f)&&dangerAt(id))return true;
 if(!a.bay)return false;
 auto& route=routes[seeds[id].route];
 bool flee=a.panic>clockTime;
 V dir=a.dir;bool walk=false;
 if(!flee&&a.dwell==0){
  rejoin(a,route);a.dwell=clockTime;a.check=0;
 }
 V target=flee?origin(a):sample(route,a.t,dir,walk);
 V delta=flat(flee?a.p-target:target-a.p);
 if(!flee&&sq(delta)<.0121f&&ab(target.y-a.p.y)<.39f){
  a.bay=0;a.speed=a.cruise=a.dwell=a.hold=a.check=0;
  a.dir=dir;return false;
 }
 V wish=norm(delta),f=a.dir*float(a.sign);
 if(sq(wish)<.5f)wish=f;
 float dt=mn(elapsed,.041f);
 float speed=flee?3.55f+.038f*(seeds[id].seed%37):1.67f;
 float stride=mn(speed*dt,flee?1.f:len(delta));
 if(a.check>clockTime&&a.moving){
  V next=a.p+f*stride;
  if(clear(a.p,next)){
   a.p=next;a.stride+=dt*(flee?16.f:8.f);return true;
  }
 }else if(a.check>clockTime)return true;
 // Try the exit bearing, then a pair of progressively wider turns.
 // Stable seed parity breaks symmetry in a crowd and around a barrier.
 V side={-wish.z,0,wish.x};
 if(seeds[id].seed&1)side=-side;
 constexpr float along[]={1,.799f,.799f,.259f,.259f,-.45f,-.45f};
 constexpr float across[]={0,.601f,-.601f,.966f,-.966f,.893f,-.893f};
 for(int k=0;k<7;k++){
  V heading=wish*along[k]+side*across[k];
  V peek=a.p+heading*(flee?.40f:mn(.28f,len(delta)));
  V next=a.p+heading*stride;
  if(!clear(a.p,peek)||!clear(a.p,next))continue;
  a.p=next;a.dir=heading*float(a.sign);a.moving=true;a.brake=false;
  a.stride+=dt*(flee?16.f:8.f);
  a.check=clockTime+(flee?.14f:.087f);
  return true;
 }
 a.moving=false;a.brake=true;a.check=clockTime+.145f;
 return true;
}
} // namespace LondonFlee
