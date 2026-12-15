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
constexpr Spec hulls[]={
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
// London uses the cut banks in london.bin. The final bank tiles end
// at different east and west coordinates. Limit navigation at the ends
// of the modelled river, even though the water shader extends further.
constexpr float west=-5960,east=6280,north=-320,south=800;
static bool thames(V p){return p.x>west&&p.x<east&&p.z>north&&p.z<south;}
static float mass(int vessel){return hulls[MarineKit::craft(vessel).type].tonnes;}
static float top(int vessel){return hulls[MarineKit::craft(vessel).type].ahead;}
static bool valid(const Motion& m,int vessel){
 // Disk records can precede restoration of their own world edits.
 V at=m.p-merseyOrigin;
 namespace Lines=HighStreet::Haven::Lines;
 bool bounds=merseyMode?U(vessel)<MarineKit::first+3&&ab(at.x)<Lines::westEast&&
   at.z> -Lines::northLimit&&at.z<Lines::southLimit:U(vessel)<MarineKit::first+3&&thames(m.p);
 return bounds&&ab(m.p.y-waterline())<.08f&&
   ab(m.dir.y)<.001f&&ab(dot(m.dir,m.dir)-1)<.002f&&ab(m.speed)<=45&&ab(m.sway)<=20&&
   ab(m.yaw)<=3&&m.phase>=0&&m.phase<tau;
}
static V right(V f){return {-f.z,0,f.x};}
struct Contact {V normal,local;float depth;};
static bool blocked(V p,V f,U type,Contact& hit){
 V r=right(f),at=p-merseyOrigin;
 float l=MarineKit::length[type],w=MarineKit::beam[type];
 // Use the full range of bob in the clearance test so a stationary boat
 // cannot become trapped under a deck as the rendered waterline changes.
 float hi=MarineKit::height[type]+.06f,lo=-hulls[type].draft-.06f;
 V extent={ab(f.x)*l+ab(r.x)*w,(hi-lo)*.5f,ab(f.z)*l+ab(r.z)*w};
 V centre={p.x,waterline()+(hi+lo)*.5f,p.z};
 hit={};
 query(centre,extent,[&](int row){
  const Box& b=boxes[row];
  V h=b.s*.5f,d=p-b.p;
  // Separating axes of the static box and the rotated hull. The bounds
  // query alone would snag a diagonal vessel metres away from a pier.
  float depth=1.e6f;V normal={};
  auto axis=[&](V n,float reach){
   float side=dot(d,n),overlap=reach-ab(side);
   if(overlap<=0)return false;
   if(overlap<depth){depth=overlap;normal=side<0?-n:n;}
   return true;
  };
  if(!axis({1,0,0},extent.x+h.x)||!axis({0,0,1},extent.z+h.z)||
     !axis(f,l+ab(f.x)*h.x+ab(f.z)*h.z)||!axis(r,w+ab(r.x)*h.x+ab(r.z)*h.z)||
     depth<=hit.depth)return;
  // On parallel faces use the nearest point on the pier. On an oblique
  // approach the support corner is the first part to touch.
  V nearPoint={clamp(d.x,-h.x,h.x)-d.x,0,clamp(d.z,-h.z,h.z)-d.z};
  auto station=[&](V axis,float half){
   float n=dot(normal,axis);
   return ab(n)<.001f?clamp(dot(nearPoint,axis),-half,half):(n>0?-half:half);
  };
  hit={normal,{station(f,l),clamp(.16f,-h.y-d.y,h.y-d.y),station(r,w)},depth};
 });
 if(hit.depth>0)return true;
 if(!merseyMode){
  // The query above covers both banks, pilings and the underside of
  // each bridge. At the open map edges test the entire rotated hull.
  auto edge=[&](V n,float depth){
   if(depth<0)return false;
   auto arm=[](float d,float size){return d>0?-size:d<0?size:0.f;};
   hit={n,{arm(dot(n,f),l),.16f,arm(dot(n,r),w)},depth};
   return true;
  };
  return edge({1,0,0},west+extent.x-p.x)||edge({-1,0,0},p.x+extent.x-east)||
         edge({0,0,1},north+extent.z-p.z)||edge({0,0,-1},p.z+extent.z-south);
 }
 // Water is a map-local mask. Sample the perimeter, including both ends
 // of the longest hull, even where a destructible quay has been removed.
 using HighStreet::Haven::Lines::navigable;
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
static bool clear(const Motion& m,int vessel){
 Contact hit;
 return valid(m,vessel)&&!blocked(m.p,m.dir,MarineKit::craft(vessel).type,hit);
}
static Impact step(Motion& m,int vessel,float throttle,float rudder,bool brake,float power,float dt){
 U type=MarineKit::craft(vessel).type;
 const Spec& s=hulls[type];
 Impact impact={};
 float accel=s.thrust/s.tonnes,drive=brake?0:clamp(throttle,-1,1)*clamp(power,0,1);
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
  float stop=h*(drag+(brake?accel*1.23f:drive==0?.09f:0));
  m.speed-=clamp(m.speed,-stop,stop);
  m.speed+=h*accel*drive*(drive<0?.64f:1.f);
  // Rudder authority follows water flow, including when coasting astern.
  float flow=clamp(m.speed/(s.ahead*.42f),-1,1);
  float target=s.turn*clamp(rudder,-1,1)*flow;
  m.yaw+=(target-m.yaw)*h/(s.lag+h);
  float angle=h*m.yaw;
  V f=norm(m.dir*cosf(angle)+right(m.dir)*sinf(angle)),r=right(f);
  // Rotate the hull underneath its momentum. Cross-flow decays faster
  // than forward motion, but the stern still swings wide during a turn.
  V velocity=m.dir*m.speed+right(m.dir)*m.sway;
  velocity-=r*(dot(velocity,r)*h/(s.lag*.52f+h));
  V next=m.p+velocity*h;
  Contact hit;
  if(blocked(next,f,type,hit)){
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
   if(blocked(next,f,type,hit)){
    // Two simultaneous faces at a corner. Retain the last safe pose.
    next=m.p;f=m.dir;r=right(f);velocity={};m.yaw=0;
   }
  }
  m.p=next;m.dir=f;m.speed=dot(velocity,f);m.sway=dot(velocity,r);
 }
 return impact;
}
}
