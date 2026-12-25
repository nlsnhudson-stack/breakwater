// Kingshaven and Thames boats. Coordinates follow Actors::Model, +X forward,
// +Z starboard. Keep all momentum here so a tape restore resumes the turn.
namespace Helm {
struct Motion {V p,dir;float speed,sway,yaw,phase;};
struct Impact {float speed;V local;};
struct Spec {
 float tonnes,ahead,astern,thrust,turn,lag,draft;
};
// Displacement, limits (m/s), bollard thrust (kN), full rudder (rad/s),
// time to pick up helm (s), draft (m). Passage::mass is a bobbing scale.
static Spec hulls[17]={
 {  3.2f,18.f,6.2f, 17.6f,.91f,.23f, .55f}, // open
 {  5.4f,22.f,6.6f, 25.4f,.76f,.32f, .55f}, // launch
 { 96.f, 16.f,5.6f,225.f, .34f,.62f, .90f}, // clipper
 {135.f, 11.f,4.5f,216.f, .28f,.82f, .97f}, // sightseer
 { 88.f,  9.f,6.8f,236.f, .57f,.46f,1.11f}, // tug
 {410.f,  8.f,3.8f,365.f, .18f,1.2f,1.17f}, // barge
 {14500, 12.f,5.f, 7685, .067f,2.3f,3.5f},  // cruise liner
 {11000,  9.f,4.f, 4620, .052f,2.9f,3.5f},  // cargo ship
 { 82.f, 11.f,5.f,170.f, .36f,.71f,1.50f}   // trawler
};
constexpr float waterY=-1.19f,tau=6.283185307f;
static float waterline(){return merseyMode?merseyOrigin.y+waterY:-4.f;}
// The last eastern bank tile in london.bin ends at x=6280. Beyond
// it the same sea plane continues, well clear of neighbouring maps.
constexpr float west=-5960,mouth=6280,north=-320,south=800;
constexpr float east=10800,offshore=2400;
static bool thames(V p){
 if(mapMode)return World::depthAt(p)>0;
 return p.x>west&&p.x<east&&((p.z>north&&p.z<south)||(p.x>mouth&&ab(p.z)<offshore));
}
static float mass(int vessel){return hulls[MarineKit::craft(vessel).type].tonnes;}
static float top(int vessel){return hulls[MarineKit::craft(vessel).type].ahead;}
static bool valid(const Motion& m,int vessel){
 // Disk records can precede restoration of their own world edits.
 V at=m.p-merseyOrigin;
 namespace Lines=HighStreet::Haven::Lines;
 bool bounds=merseyMode?U(vessel)<MarineKit::first+3&&ab(at.x)<Lines::westEast&&
   at.z> -Lines::northLimit&&at.z<Lines::southLimit:U(vessel)<MarineKit::first+MarineKit::oceanCount&&thames(m.p);
 return bounds&&ab(m.p.y-waterline())<.08f&&
   ab(m.dir.y)<.001f&&ab(dot(m.dir,m.dir)-1)<.002f&&ab(m.speed)<=45&&ab(m.sway)<=20&&
   ab(m.yaw)<=3&&m.phase>=0&&m.phase<tau;
}
static V right(V f){return {-f.z,0,f.x};}
struct Contact {V normal,local;float depth;};
// Damaged craft share the surviving, transformed contact panels used
// for ship-to-ship impacts. Intact craft use the static yard geometry.
struct Block {V p,h;};
struct Plates {const Block* leaves;U count;Block bounds;};
static bool blocked(V p,V f,int vessel,Contact& hit,V travel={},Plates plates={}){
 const auto& craft=MarineKit::craft(vessel);
 U type=craft.type;
 V r=right(f),at=p-merseyOrigin;
 float l=MarineKit::length[type],w=MarineKit::beam[type];
 // Use the full range of bob in the clearance test so a stationary boat
 // cannot become trapped under a deck as the rendered waterline changes.
 float hi=MarineKit::height[type]+.06f,lo=-hulls[type].draft-.06f;
 if(plates.leaves){
  V centre=plates.bounds.p,radius=plates.bounds.h;
  hi=centre.y+radius.y+.06f;lo=centre.y-radius.y-.06f;
  l=ab(centre.x)+radius.x;w=ab(centre.z)+radius.z;
 }
 V extent={ab(f.x)*l+ab(r.x)*w,(hi-lo)*.5f,ab(f.z)*l+ab(r.z)*w};
 V centre={p.x,waterline()+(hi+lo)*.5f,p.z};
 hit={};
 // The cuboid is for the query only. The bow tapers, and most of the
 // air under a bridge has nothing to hit. Sweep each actual panel over
 // the substep, including a mast or a railing thinner than the travel.
 V motion={travel.x,0,travel.z};
 V extra={ab(motion.x)*.5f,0,ab(motion.z)*.5f};
 query(centre-motion*.5f,extent+extra,[&](int row){
  const Box& b=boxes[row];
  V h=b.s*.5f,d=p-b.p;
  float along=dot(d,f),across=dot(d,r);
  float alongH=ab(f.x)*h.x+ab(f.z)*h.z,acrossH=ab(r.x)*h.x+ab(r.z)*h.z;
  float dx=dot(motion,f),dz=dot(motion,r);
  if(ab(along-.5f*dx)>=l+alongH+.5f*ab(dx)||ab(across-.5f*dz)>=w+acrossH+.5f*ab(dz))return;
  float y=waterline()-b.p.y;
  // A ship that is going down settles on the bed. The bed does not stop it
  // from the side.
  if(plates.leaves&&MarineKit::own(vessel)&&b.p.y+h.y<waterline()+lo+3.f)return;
  U count=plates.leaves?plates.count:craft.count;
  // Leaves sit above their parents in one block, so whole parts of a big
  // ship are passed over at once.
  U open[64];int held=0;U next=0;
  const auto* tree=plates.leaves?plates.leaves-count:nullptr;
  if(tree)open[held++]=1;
  for(;;){
   U j;
   if(tree){
    if(!held)break;
    U at=open[--held];
    auto& c=tree[at];
    if(ab(y+c.p.y)>=h.y+c.h.y+.06f||ab(along+c.p.x-.5f*dx)>=c.h.x+alongH+.5f*ab(dx)||ab(across+c.p.z-.5f*dz)>=c.h.z+acrossH+.5f*ab(dz))continue;
    if(at<count){open[held++]=at*2;open[held++]=at*2+1;continue;}
    j=at-count;
   }else{if(next>=count)break;j=next++;}
   V q,k;
   if(plates.leaves){q=plates.leaves[j].p;k=plates.leaves[j].h;}
   else{
    auto& panel=MarineKit::panel(vessel,j);
    q=panel.p;k=panel.size*.5f;
   }
   if(ab(y+q.y)>=h.y+k.y+.06f||
      ab(along+q.x-.5f*dx)>=k.x+alongH+.5f*ab(dx)||
      ab(across+q.z-.5f*dz)>=k.z+acrossH+.5f*ab(dz))continue;
   V delta=d+f*q.x+r*q.z;
   float enter=-1.f,leave=1.f,inside=1.e6f;
   V normal={},embedded={};
   auto axis=[&](V n,float end,float shift,float reach){
    float start=end-shift;
    float overlap=reach-ab(end);
    if(overlap<inside){inside=overlap;embedded=end<0?-n:n;}
    if(ab(start)>=reach){
     float sign=start<0?-1.f:1.f;
     if(sign*end>=reach)return false;
     float at=(sign*reach-start)/shift;
     if(at>enter){enter=at;normal=n*sign;}
    }
    if(ab(end)>=reach)leave=mn(leave,((end<0?-reach:reach)-start)/shift);
    return enter<leave;
   };
   if(!axis(f,along+q.x,dx,k.x+alongH)||!axis(r,across+q.z,dz,k.z+acrossH)||
      !axis({1,0,0},delta.x,motion.x,h.x+ab(f.x)*k.x+ab(r.x)*k.z)||
      !axis({0,0,1},delta.z,motion.z,h.z+ab(f.z)*k.x+ab(r.z)*k.z))continue;
   // For a previously embedded face, allow an unobstructed retreat.
   if(enter<0)normal=embedded;
   float depth=enter<0?inside:-(1-enter)*dot(normal,motion);
   if(depth<=hit.depth)continue;
   V at=delta-motion*(enter<0?0.f:1.f-enter);
   V nearPoint={clamp(at.x,-h.x,h.x)-at.x,0,clamp(at.z,-h.z,h.z)-at.z};
   auto station=[&](V axis,float half){
    float n=dot(normal,axis);
    return ab(n)<.001f?clamp(dot(nearPoint,axis),-half,half):(n>0?-half:half);
   };
   hit={normal,{q.x+station(f,k.x),clamp(-d.y,q.y-k.y,q.y+k.y),q.z+station(r,k.z)},depth};
  }
 });
 if(hit.depth>0)return true;
 if(thamesHere()){
  // The query above covers both banks, pilings and the underside of
  // each bridge. At the open map edges test the entire rotated hull.
  auto edge=[&](V n,float depth){
   if(depth<0)return false;
   auto arm=[](float d,float size){return d>0?-size:d<0?size:0.f;};
   hit={n,{arm(dot(n,f),l),.16f,arm(dot(n,r),w)},depth};
   return true;
  };
  if(edge({1,0,0},west+extent.x-p.x)||edge({-1,0,0},p.x+extent.x-east)||
     edge({0,0,1},extent.z-p.z-offshore)||edge({0,0,-1},p.z+extent.z-offshore))return true;
  // At a corner of the channel, resolve along the shallower face.
  // Keep the entire envelope in bounds even when approaching from sea.
  float x=mouth+extent.x-p.x;
  float a=north+extent.z-p.z,b=p.z+extent.z-south;
  if(x<0||mx(a,b)<0)return false;
  if(x<mx(a,b))return edge({1,0,0},x);
  return a>b?edge({0,0,1},a):edge({0,0,-1},b);
 }
 // Water is a map-local mask. Sample the perimeter, including both ends
 // of the longest hull, even where a destructible quay has been removed.
 // Damage swells the box around what is left. Measured by that, a ship with
 // its bow on the bank would stand inside the bank for good.
 if(mapMode&&plates.leaves){l=mn(l,MarineKit::length[type]);w=mn(w,MarineKit::beam[type]);}
 const float draught=mapMode?hulls[type].draft+.3f:0;
 auto navigable=[&](float x,float z){return mapMode?World::depthAt({merseyOrigin.x+x,0,merseyOrigin.z+z})>draught:HighStreet::Haven::Lines::navigable(x,z);};
 auto dry=[&](float x,float z){
  V q=at+f*x+r*z;
  if(navigable(q.x,q.z))return false;
  // Estimate the wet side at a curved bank, or at the edge of the map.
  V n={};
  for(int i=-1;i<=1;i++)for(int j=-1;j<=1;j++)
   if(navigable(q.x+i*.8f,q.z+j*.8f))n+=V{float(i),0,float(j)};
  hit={norm(dot(n,n)>0?n:at-q),{x,.16f,z},0};
  return true;
 };
 int along=1+fl(l),across=1+fl(w);
 for(int i=0;i<=along;i++){
  float x=l*(2.f*i/along-1);
  if(dry(x,-w)||dry(x,w))return true;
 }
 for(int i=1;i<across;i++){
  float z=w*(2.f*i/across-1);
  if(dry(-l,z)||dry(l,z))return true;
 }
 return dry(0,0);
}
static bool clear(const Motion& m,int vessel,Plates plates={}){
 Contact hit;
 return valid(m,vessel)&&!blocked(m.p,m.dir,vessel,hit,{},plates);
}
static Impact step(Motion& m,int vessel,float throttle,float rudder,bool brake,float power,float dt,float flooding=0,Plates plates={}){
 U type=MarineKit::craft(vessel).type;
 const Spec& s=hulls[type];
 Impact impact={};
 // Added water increases displacement and drag. The propeller can
 // brake only while the engine is running. Residual flow still steers.
 float wet=clamp(flooding,0,1);
 power=clamp(power,0,1);
 float accel=s.thrust/(s.tonnes*(1+.74f*wet)),drive=brake?0:clamp(throttle,-1,1)*power;
 // Subdivide slow frames so even thin piles cannot pass through the hull.
 while(dt>0){
  float h=mn(dt,1.f/60);dt-=h;
  m.phase+=h*(1.42f-.25f*s.lag);
  if(m.phase>=tau)m.phase-=tau;
  m.p.y=waterline()+.06f*sinf(m.phase+vessel);
  // Linear drag near rest and wave drag at speed. Reverse gear provides
  // less thrust. Braking counters present motion without selecting reverse.
  float ratio=ab(m.speed)/(m.speed<0?s.astern:s.ahead);
  float drag=accel*(m.speed<0?.64f:1.f)*ratio*(.32f+.68f*ratio);
  float stop=h*(drag*(1+2.7f*wet)+(brake?accel*1.23f*power:0)+(drive==0?.09f:0)+wet*.34f);
  m.speed-=clamp(m.speed,-stop,stop);
  m.speed+=h*accel*drive*(drive<0?.64f:1.f);
  // Rudder authority follows water flow, including when coasting astern.
  float flow=clamp(m.speed/(s.ahead*.42f),-1,1);
  float target=s.turn*clamp(rudder,-1,1)*flow*mx(0,1-1.25f*wet);
  m.yaw+=(target-m.yaw)*h/(s.lag*(1+wet)+h);
  float angle=h*m.yaw;
  V f=norm(m.dir*cosf(angle)+right(m.dir)*sinf(angle)),r=right(f);
  // Rotate the hull underneath its momentum. Cross-flow decays faster
  // than forward motion, but the stern still swings wide during a turn.
  V velocity=m.dir*m.speed+right(m.dir)*m.sway;
  velocity-=r*(dot(velocity,r)*h/(s.lag*.52f+h));
  V next=m.p+velocity*h;
  Contact hit;
  if(blocked(next,f,vessel,hit,next-m.p,plates)){
   V n=hit.normal;
   float spin=m.yaw*dot(n,r*hit.local.x-f*hit.local.z);
   float inward=mn(0,dot(velocity,n)),closing=-dot(velocity,n)-spin;
   if(closing>impact.speed)impact={closing,hit.local};
   // Lose most normal velocity and some speed along the quay. Remove
   // only the yaw driving into the obstruction, leaving steering out.
   V slide=velocity-n*inward;
   velocity=slide*mx(0,1+.29f*inward/mx(.001f,len(slide)))-n*(.12f*inward);
   if(spin<0)m.yaw*=.16f;
   float push=hit.depth>0?hit.depth:mx(0,closing)*h;
   next+=n*(mn(.85f,push)+.006f);
   if(blocked(next,f,vessel,hit,{},plates)){
    // Two simultaneous faces at a corner. Retain the last safe pose.
    next=m.p;f=m.dir;r=right(f);velocity={};m.yaw=0;
   }
  }
  m.p=next;m.dir=f;m.speed=dot(velocity,f);m.sway=dot(velocity,r);
 }
 return impact;
}
}
