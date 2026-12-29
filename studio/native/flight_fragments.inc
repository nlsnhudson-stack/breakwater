// Detached airframe sections and seats use the same solver. A swept strike
// determines the first obstacle. A small contact manifold then resolves all
// resting edges and supports, including the transformed members of rubble.
namespace LooseAir {
constexpr int cap=22;
// Loose chips are absent from flight sweeps while moving. When one settles
// against a wing it still has finite mass. Record its impulse because the
// aircraft tape restores poses, while only the edit journal drives rubble.
static bool lightChip(const Phys::Rigid& r){
 return r.chip&&!r.core&&!r.pinned&&!r.vehicle&&r.mass>0&&r.mass<.14f&&len(r.half)<.84f;
}
int applyChipKick(const Command& cmd,bool remember){
 if(!(cmd.energy>=0&&cmd.energy<1000000&&cmd.energy<Phys::bodies.n&&cmd.energy==int(cmd.energy)&&
      len(cmd.d)>.02f&&len(cmd.d)<=8.01f&&cmd.strength==0))return 0;
 int id=int(cmd.energy);auto& r=Phys::bodies[id];
 if(cmd.mode==2){
  if(r.pinned||r.core||r.vehicle||!r.asleep||r.mass<=0||
     len(cmd.p-r.p)>len(r.half)+.55f)return 0;
 }else if(!lightChip(r)||!r.asleep||!(len(cmd.p-r.p)<1.95f))return 0;
 if(remember){
  // Reserve the journal for primary gameplay even in a prolonged collapse.
  int total=0,tick=0;
  if(replay||numEdits>=7936)return 0;
  for(int i=numEdits-1;i>=0;--i){
   auto& e=edits[i];if(e.id!=-3||!e.mode)continue;
   if(++total>=192||(e.tick==cmd.tick&&++tick>=4)||(e.energy==cmd.energy&&cmd.tick-e.tick<30))return 0;
  }
  edits[numEdits++]=cmd;
 }
 Phys::changed06(id);r.asleep=false;r.anchor=-1;r.rest=r.quiet=r.friction=0;
 r.v=cmd.d;
 V spin=limit(cross(cmd.p-r.p,cmd.d)*(1.5f/mx(.036f,dot(r.half,r.half))),6.f);
 r.spin=spin.y;r.roll=dot(spin,r.r.z);r.spinPitch=dot(spin,r.r.x);
 {AirTimer kick(8);Phys::updateCounts(true);}
 return 1;
}
struct Pad {V arm;float radius;};
struct Shape {
 Pad pad[cap];int n;
 V inverse;float radius;
 void add(V arm,float r){if(n<cap)pad[n++]={arm,r};}
 void finish(){
  V moment={};radius=.01f;
  for(int i=0;i<n;i++){
   V p=pad[i].arm;
   float r=pad[i].radius;radius=mx(radius,len(p)+r);
   float common=dot(p,p)+.4f*r*r;
   moment+=V{common-p.x*p.x,common-p.y*p.y,common-p.z*p.z};
  }
  inverse={n/mx(moment.x,.037f*n),n/mx(moment.y,.037f*n),n/mx(moment.z,.037f*n)};
 }
 V turn(const Attitude& q,V torque)const{
  V v=q.inverse(torque);
  return q.rotate({v.x*inverse.x,v.y*inverse.y,v.z*inverse.z});
 }
 // The end of a long cylindrical part is not moving at |w| times
 // the length of the cylinder when it spins about its long axis.
 float rimSpeed(const Attitude& q,V omega)const{
  V w=q.inverse(omega);float rate=len(w),rim=0;
  for(int i=0;i<n;i++)rim=mx(rim,len(cross(w,pad[i].arm))+rate*pad[i].radius);
  return rim;
 }
};
static const Shape* given; // a piece of skin brings its own shape, and never pushes the town about
static void build(Shape& shape,const Debris& b,int body,int seat){
 if(given){shape=*given;return;}
 auto& a=currentAir();auto& m=fleet[a.model];shape.n=0;
 if(!body){
  // Rounded corners of the actual seat box, measured from its vertices.
  V half=extentOfSeat[a.model][seat];
  float r=mn(.165f,.72f*mn(half.x,mn(half.y,half.z)));
  half=half-V{r,r,r};
  for(int i=0;i<8;i++)shape.add({(i&1)?half.x:-half.x,(i&2)?half.y:-half.y,(i&4)?half.z:-half.z},r);
  shape.add({},mn(.29f,mn(half.x,half.z)+r));
 }else{
  // Keep all authored stations on compact parts. Long panels get a
  // distributed subset plus the four planar extrema for tipping leverage.
  static int index[768];int count=0,edge[4]={};float far[4]={-1e5f,-1e5f,-1e5f,-1e5f};
  for(int i=0;i<m.n;i++){
   auto& p=m.samples[i];if(fragment(a,p)!=body||cutOut(a,p))continue;
   index[count++]=i;
   float d[]={p.p.x,p.p.z,-p.p.x,-p.p.z};
   for(int k=0;k<4;k++)if(d[k]>far[k]){far[k]=d[k];edge[k]=i;}
  }
  auto add=[&](int i){
   auto& p=m.samples[i];V local=p.p-b.pivot;
   float r=(a.snapped&&p.part==1)?.31f*p.r:p.r;
   shape.add(local,r);
  };
  if(count<=cap){for(int i=0;i<count;i++)add(index[i]);}
  else{
   for(int i=0;i<cap-4;i++)add(index[i*(count-1)/(cap-5)]);
   for(int i:edge)add(i);
  }
  if(!shape.n)shape.add({},.22f);
 }
 shape.finish();
}
struct Foot {
 V centre,n,velocity;
 float r,depth;
 U material;int rigid;
};
// Large aircraft parts used to visit all 32 bodies on each intersecting
// page, even when only two distant corners made that page span the wing.
// Cache the ordered bit set for this patch. A moved or cut page gets a
// fresh mask before use, even if a hit edited it earlier in this tick.
struct Neighbours {
 struct Mask {U revision,bits;};
 Phys::Pool<Mask> masks;
 V centre,half;U generation;
 V mid,extent;
 void select(int first,int last){
  for(int j=first;j<last;j++){
   const auto& region=Phys::regions06[j];
   if(!Phys::together(region.p-mid,region.h+extent))continue;
   for(int i=j*32;i<mn(Phys::spans.n,j*32+32);i++){
    auto& m=masks[i];const auto& span=Phys::spans[i];
    if(m.revision==Phys::pages[i].revision||!Phys::together(span.p-mid,span.h+extent))continue;
    m.revision=Phys::pages[i].revision;m.bits=0;
    for(int k=i*32;k<mn(Phys::bodies.n,i*32+32);k++){
     const auto& b=Phys::bodies[k];
     if(Phys::together(b.p-centre,b.ext+half))m.bits|=1u<<(k%32);
    }
   }
  }
 }
 template<class F>void each(V p,V h,F fn){
  if(generation!=Phys::worldGeneration||!masks.n||!Phys::together(p-centre,half-h)){
   generation=Phys::worldGeneration;centre=p;half=h+V{.65f,.65f,.65f};
   masks.n=0;
  }
  masks.need(Phys::pages.n);
  while(masks.n<Phys::pages.n)masks.add({});
  // Only fill disjoint masks in parallel. Resolve contacts in their
  // original order so identical pressures select the same support.
  mid=p;extent=h;
  if(Phys::regions06.n>24){
   static Neighbours* job;job=this;
   parallel(Phys::regions06.n,2,[](int a,int b){job->select(a,b);});
  }else select(0,Phys::regions06.n);
  for(int j=0;j<Phys::regions06.n;j++){
   const auto& region=Phys::regions06[j];
   if(!Phys::together(region.p-p,region.h+h))continue;
   for(int i=j*32;i<mn(Phys::spans.n,j*32+32);i++){
    auto& m=masks[i];const auto& span=Phys::spans[i];
    if(!Phys::together(span.p-p,span.h+h))continue;
    for(U bits=m.bits;bits;bits&=bits-1)fn(i*32+__builtin_ctz(bits));
   }
  }
 }
};
static Neighbours nearby[fragmentCount];
struct Ground {
 int slot;
 Foot pad[cap];
 int n,probes;bool cradle;
 V lo,hi;
 void record(Foot& f,V normal,float depth,V motion,U mat,int rigid=-1){
  if(depth<-.014f)return;
  // A round nacelle can bear on two sides of a rubble trough. Keeping
  // just the deepest face alternates the impulse back and forth each tick.
  // Keep distinct normals for a slow motor, merging redundant coplanar hits.
  Foot* target=&f;
  if(cradle&&f.depth>-.015f&&dot(f.n,normal)<.978f){
   int i=probes;
   while(i<n&&(dot(pad[i].centre-f.centre,pad[i].centre-f.centre)>.000001f||dot(pad[i].n,normal)<.978f))++i;
   if(i<n)target=&pad[i];
   else if(n<cap){target=&pad[n++];*target=f;target->depth=-1e6f;}
  }
  float score=depth+.018f*mx(0,normal.y);
  if(score<=target->depth+.018f*mx(0,target->n.y))return;
  target->n=normal;target->depth=depth;target->velocity=motion;target->material=mat;target->rigid=rigid;
 }
 void test(V p,V half,const Phys::Basis& axes,V motion,U material,V spin={},V centre={},int rigid=-1){
  const V extent=axes.extent(half);
  for(int i=0;i<probes;i++){
   Foot& f=pad[i];const V relative=f.centre-p;float limit=f.r+.014f;
   if(!Phys::together(relative,extent+V{limit,limit,limit}))continue;
   V local=axes.back(relative);
   if(!Phys::together(local,half+V{limit,limit,limit}))continue;
   V delta=local-Phys::least(half,Phys::most(-half,local));
   float d2=dot(delta,delta);if(d2>=limit*limit)continue;
   if(d2>.000001f){
    float d=__builtin_sqrtf(d2);
    V normal=axes.turn(delta/d);
    record(f,normal,f.r-d,motion+cross(spin,f.centre-normal*f.r-centre),material,rigid);
   }else{
    V margin=half-Phys::mag(local);
    int axis=margin.y<margin.x?1:0;
    if(margin.z<Phys::axis(margin,axis))axis=2;
    V normal=axes.col(axis)*(Phys::axis(local,axis)<0?-1.f:1.f);
    record(f,normal,f.r+Phys::axis(margin,axis),motion+cross(spin,f.centre-normal*f.r-centre),material,rigid);
   }
  }
 }
 void gather(const Shape& s,Attitude q,V p,int pierced,bool multi=false){
  AirTimer gatherTime(6);
  lo={1e7f,1e7f,1e7f};hi=-lo;n=probes=s.n;cradle=multi;
  for(int i=0;i<probes;i++){
   auto& f=pad[i];f={};f.depth=-1e6f;
   f.centre=p+q.rotate(s.pad[i].arm);f.r=s.pad[i].radius;
   float r=f.r+.016f;V h={r,r,r};
   lo=Phys::least(lo,f.centre-h);hi=Phys::most(hi,f.centre+h);
   if(f.centre.y-r<.31f){
    // Sample the edited column, including the depression under a heavy
    // strike. A terrace step must not become an artificial vertical wall.
    float surface=mx(-4,runway({f.centre.x,1,f.centre.z},10));
    record(f,{0,1,0},surface-f.centre.y+f.r,{},surface<-3.95f?1:2);
   }
  }
  V mid=(lo+hi)*.5f,h=(hi-lo)*.5f;
  airQuery(mid,h,[&](int row){
   const auto& block=boxes[row];
   if(row==pierced||Terrain::ignore(row)||block.p.y+.5f*block.s.y<=.28f)return;
   test(block.p,block.s*.5f,Phys::flat,{},block.flags&255);
  });
  // Traverse the grouped rigid index once, rather than performing an
  // independent floor query for each end of the same wing.
  auto touch=[&](int i){
   const auto& slab=Phys::bodies[i];
   if(!Phys::together(slab.p-mid,slab.ext+h))return;
   if(!slab.pinned&&!slab.core&&!slab.asleep&&(slab.chip||slab.mass<.14f))return;
   V spin={};
   if(!slab.asleep&&!slab.pinned){
    // Phys::rotation composes yaw, local Z tilt, then local X pitch.
    spin=V{0,slab.spin,0}+slab.r.x*slab.spinPitch;
    if(slab.roll)spin+=(slab.pitch?V{sinf(slab.yaw),0,cosf(slab.yaw)}:slab.r.z)*slab.roll;
   }
   for(int j=slab.first;j>=0;j=Phys::parts[j].next){
    auto& member=Phys::parts[j];
    if(member.src==pierced)continue;
    V loc=Phys::world(slab,member);
    if(!Phys::together(loc-mid,slab.r.extent(member.h)+h))continue;
    test(loc,member.h,slab.r,slab.asleep||slab.pinned?V{}:slab.v,boxes[member.src].flags&255,spin,slab.p,i);
   }
  };
  if(mapMode){
   if(slot>0){
    V loose{.4f,.4f,.4f};
    auto a=Phys::cell(mid-h-loose),b=Phys::cell(mid+h+loose);
    if((b.x-a.x+1)*(b.y-a.y+1)*(b.z-a.z+1)>96){
     nearby[slot].each(mid,h,touch);return;
    }
   }
   // A body spanning four cells is still one obstacle. Avoid repeating
   // the same pad tests for each cell membership.
   static Phys::Pool<U> seen;
   static U stamp;
   while(seen.n<Phys::bodies.n)seen.add(0);
   ++stamp;
   Phys::near06(mid,h,[&](int i){
    if(seen[i]!=stamp){seen[i]=stamp;touch(i);}
    return false;
   });
   return;
  }
  for(int i=0;i<Phys::bodies.n;i++){
   if(i%Phys::spanSize==0&&i/Phys::spanSize<Phys::spans.n){
    auto& span=Phys::spans[i/Phys::spanSize];
    if(!Phys::together(span.p-mid,span.h+h)){i+=Phys::spanSize-1;continue;}
   }
   touch(i);
  }
 }
};
// Contact velocity includes rotation about the fragment centre. Angular
// impulse is weighted by inverse inertia in the part's own rotated axes.
// The normal load caps tangential friction, even across multiple pads.
static float impulse(Debris& b,const Shape& s,const Attitude& q,V arm,V normal,V surface,float bounce,float friction,float* load=nullptr){
 V rel=b.v+cross(b.omega,arm)-surface;
 float inward=-dot(rel,normal);
 if(inward<=.00001f)return 0;
 V torque=cross(arm,normal),spin=s.turn(q,torque);
 float kick=(1+bounce)*inward/(1+dot(spin,torque));
 if(load&&normal.y>.45f)*load+=normal.y*kick;
 b.v+=normal*kick;b.omega+=spin*kick;
 rel=b.v+cross(b.omega,arm)-surface;
 V slide=rel-normal*dot(rel,normal);float slip=len(slide);
 if(slip>.0001f){
  V along=slide/slip;torque=cross(arm,along);spin=s.turn(q,torque);
  float drag=mn(friction*kick,slip/(1+dot(spin,torque)));
  b.v-=along*drag;b.omega-=spin*drag;
 }
 return inward;
}
static bool balanced(const Ground& ground,V origin){
 // A lone wingtip cannot support the centre of a wide panel. Test the
 // support polygon in horizontal directions before allowing sleep.
 constexpr V directions[]={{1,0,0},{0,0,1},{.7071f,0,.7071f},{.7071f,0,-.7071f}};
 for(V axis:directions){
  float low=1e5f,high=-low;
  for(int i=0;i<ground.n;i++){
   const auto& f=ground.pad[i];if(f.depth<-.014f||f.n.y<.36f)continue;
   float u=dot(f.centre-origin-f.n*f.r,axis);
   float patch=.045f+.2f*f.r;
   low=mn(low,u-patch);high=mx(high,u+patch);
  }
  if(low>0||high<0)return false;
 }
 return true;
}
// Evaluate sleep and wake using the same corrected pose. A contact that
// was projected away cannot support the fragment. An unbalanced panel
// needs another surface bracing it before it can qualify as wedged.
static bool stable(const Ground& ground,V p,int quiet){
 int supports=0,braces=0;bool touching=false;
 for(int i=0;i<ground.n;i++){
  auto& f=ground.pad[i];if(f.depth<-.014f)continue;
  if(dot(f.velocity,f.velocity)>.0025f||f.depth>.041f)return false;
  if(f.n.y>.45f){++supports;touching|=f.depth>=-.004f;}
  else if(f.depth>-.004f)++braces;
 }
 return touching&&(balanced(ground,p)||(quiet>84&&braces&&supports));
}
// A part can tremble on two edges for ever without ever being quite still.
// One that has gone nowhere in a second lies where it is.
struct Track {V p,z;int tick;};static Track tracks[mostPlanes][fragmentCount+fittingRoom];
constexpr int laid=200;
static bool lies(V p,const Attitude& q,int slot){
 if(!mapMode||given||U(steppingPlane)>=U(mostPlanes))return false;
 auto& t=tracks[steppingPlane][slot];const int gone=simTick-t.tick;
 if(gone>=0&&gone<60)return false;
 const bool here=gone==60&&len(p-t.p)<.12f&&dot(q.z,t.z)>.997f;
 t={p,q.z,simTick};return here;
}
static bool held(const Ground& ground){
 for(int i=0;i<ground.n;i++)if(ground.pad[i].depth>-.05f&&ground.pad[i].n.y>.3f)return true;
 return false;
}
struct ContactMemory {
 U edits,tick,generation;V p,reach;
 struct Support {int id;U revision;};
 Support under[cap];int count;
 void remember(const Ground& g,V at){
  edits=worldEdits;tick=simTick;generation=Phys::worldGeneration;p=at;
  reach=Phys::most(at-g.lo,g.hi-at)+V{.1f,.1f,.1f};count=0;
  for(int i=0;i<g.n;i++){
   const Foot& f=g.pad[i];
   if(f.depth<-.05f||f.rigid<0)continue;
   if(f.rigid>=Phys::links06.n){generation=~generation;return;}
   under[count++]={f.rigid,Phys::links06[f.rigid].revision};
  }
 }
 bool disturbed(V at){
  if(generation!=Phys::worldGeneration||tick>simTick||edits>worldEdits||worldEdits-edits>16384||
     dot(at-p,at-p)>.0001f)return true;
  for(int i=0;i<count;i++){
   const auto& s=under[i];
   if(s.id>=Phys::links06.n||!Phys::bodies[s.id].asleep||Phys::links06[s.id].revision!=s.revision)return true;
  }
  for(U j=edits;j<worldEdits;j++){
   const int row=editRows[j&16383];if(row<0)return true;
   const auto& src=boxes[row];
   if(Phys::together(src.p-p,src.s*.5f+reach))return true;
  }
  edits=worldEdits;
  return simTick-tick>=30;
 }
};
static ContactMemory lastContact[mostPlanes][fragmentCount+fittingRoom];
static void simulate(Debris& b,int body,int seat,float dt,int slot=0){
 auto& a=currentAir();const bool chair=!body,motor=body==4||body==5;
 // Resting fragments retain their support and wake if it is cut, slides
 // away or the park / road under them is excavated by another vehicle.
 const bool cached=U(steppingPlane)<U(mostPlanes)&&U(slot)<U(fragmentCount+fittingRoom);
 if(b.away==2&&cached){
  auto& last=lastContact[steppingPlane][slot];
  if(!last.disturbed(b.p))return;
 }else if(b.away==2&&(a.age+body+seat)%16)return;
 Shape shape;build(shape,b,body,seat);
 Ground manifold;manifold.slot=body;
 if(b.away==2){
  manifold.gather(shape,b.orient(),b.p,-1,motor);
  if(b.quiet==laid?held(manifold):stable(manifold,b.p,b.quiet)){
   if(cached)lastContact[steppingPlane][slot].remember(manifold,b.p);
   return;
  }
  b.quiet=0;b.away=1;
 }
 Attitude old=b.orient();V before=b.p;
 float drag=chair?.012f:motor?.0012f:body==1?.0021f:.0032f;
 b.v.y-=9.81f*dt;b.v=b.v/(1+dt*len(b.v)*drag);
 b.omega=b.omega/(1+dt*(chair?.58f:.33f));
 tumble(b.yaw,b.pitch,b.bank,b.omega,dt);
 Attitude q=b.orient();V dest=before+b.v*dt;
 float speed=len(b.v),tip=speed+len(b.omega)*shape.radius;
 int pierced=-1;
 Contact h={};
 if(tip>1.7f){
  if(!chair)survey(&h,body,before,old,dest,q,b.pivot);
  else{
   Sweep probes[9];V lo={1e7f,1e7f,1e7f},hi=-lo;
   for(int i=0;i<shape.n;i++){
    auto& pad=shape.pad[i];V start=before+old.rotate(pad.arm),end=dest+q.rotate(pad.arm);
    V c=(end+start)*.5f,half=Phys::mag(end-start)*.5f+V{pad.radius,pad.radius,pad.radius};
    probes[i]={start,end-start,c,half,pad.arm,pad.radius};
    lo=Phys::least(lo,c-half);hi=Phys::most(hi,c+half);
   }
   scanPart(h,probes,shape.n,lo,hi);
  }
 }
 if(h.found){
  int part=body==aftBay?1:body<6?body:2+(body&1);
  if(!given&&displace(h,b.mass,b.v,dest)){
   pierced=h.row;
  }else if(!chair&&breach(h,body,part,before,b.mass,b.v,b.omega)){
   // The part has paid for this opening. Continue at its reduced speed
   // for the rest of the tick instead of bouncing off the removed face.
   dest+=(b.v-(dest-before)/dt)*(dt*(1-h.t));pierced=h.row;
  }else{
   V local=chair?h.local:h.local-b.pivot;
   V arm=q.rotate(local)-h.normal*h.r;
   V surface=b.v+(q.rotate(local)-old.rotate(local))/dt-h.relative;
   surface=limit(surface,70);
   V prior=b.v;
   impulse(b,shape,q,arm,h.normal,surface,h.incoming>3?(motor?.23f:.105f):0,.43f);
   dest+=(b.v-prior)*(dt*(1-h.t));
   float through=dot(dest-before+q.rotate(local)-old.rotate(local),h.normal);
   float face=dot(surface*dt,h.normal);
   dest+=h.normal*clamp(h.depth+(1-h.t)*(face-through),0,h.rigidId?.018f:.12f);
   if(!chair&&h.incoming>3&&h.normal.y>.56f)roof(h,b.mass,prior);
  }
 }
 // A lodged outer panel can be braced on the underside and at the
 // edge of the same opening. Keep both contacts as it slows.
 bool braced=body>=6&&tip<2.f;
 manifold.gather(shape,q,dest,pierced,braced||(motor&&tip<1.3f));
 int contacts=0;bool support=false,moving=false;V correction={};
 float hardest=0,load=0;V strike={};U material=1;
 for(int pass=0;pass<(manifold.cradle?8:4);pass++){
  for(int j=0;j<manifold.n;j++){
   int i=pass&1?manifold.n-j-1:j;auto& f=manifold.pad[i];
   // The broad contact cache is also used to test the support polygon.
   // Apply impulses only at touch, leaving its outer margin for changes
   // in penetration during projection and the subsequent wake check.
   if(f.depth<-.002f)continue;
   V arm=f.centre-dest-f.n*f.r;
   float share=1;
   if(f.rigid>=0){
    auto& chip=Phys::bodies[f.rigid];
    if(!chip.core&&!chip.pinned&&!chip.vehicle&&chip.mass<b.mass){
     // A chip can touch several pads, but becomes mobile on the first
     // actual kick. Resolve once using relative speed and angular inertia.
     if(!chip.asleep&&lightChip(chip))continue;
     float ratio=chip.mass/b.mass;
     share=ratio/(1+ratio);
     if(!pass){
      float into=-dot(f.n,b.v+cross(b.omega,arm));
      V angular=shape.turn(q,cross(arm,f.n));
      float inertia=1+dot(angular,cross(arm,f.n));
      float kick=mn(8,into/(1+ratio*inertia));
      if(!given&&chip.asleep&&kick>.38f&&execute({simTick,-3,dest+arm,-f.n*kick,0,float(f.rigid),lightChip(chip)?1:2},true)){
       b.v+=f.n*(kick*ratio);b.omega+=angular*(kick*ratio);
       continue;
      }
     }
    }
   }
   if(!pass){
    ++contacts;
    support|=f.n.y>.45f;
    moving|=dot(f.velocity,f.velocity)>.0025f;
    float overlap=f.depth-.003f-dot(correction,f.n);
    if(overlap>0)correction+=f.n*mn(overlap*share,f.rigid>=0?.018f:.09f);
   }
   float inbound=-dot(f.n,b.v+cross(b.omega,arm)-f.velocity);
   float bounce=!pass&&inbound>3?motor?.22f:chair?.16f:.095f:0;
   // Once loose rubble is moving, do not solve every pad against it
   // as if it were an immovable wall.
   if(share<1.f&&pass)continue;
   V priorV=b.v,priorSpin=b.omega;
   float vn=impulse(b,shape,q,arm,f.n,f.velocity,bounce,motor?.29f:chair?.65f:braced?.76f:.52f,&load);
   if(share<1.f){
    b.v=priorV+(b.v-priorV)*share;
    b.omega=priorSpin+(b.omega-priorSpin)*share;
   }
   if(vn>hardest){hardest=vn;strike=f.centre-f.n*f.r;material=f.material;}
  }
 }
 b.p=dest+limit(correction,.095f);
 if(hardest>5.5f)puff({strike,clamp(hardest*.018f,.17f,.7f),material==4?0xb6aca2u:0x968372u,material});
 if(contacts){
  float rolling=motor?.86f:chair?2.35f:1.74f;
  b.omega=b.omega/(1+dt*rolling);
  if(support&&!moving&&load>0){
   // Tangential point friction vanishes in a pure roll. Apply a finite
   // rolling loss proportional to supported load, capped at two gravity
   // steps so a violent impact cannot cancel the exit velocity.
   float rim=shape.rimSpeed(q,b.omega);
   float speed=mx(rim,__builtin_sqrtf(b.v.x*b.v.x+b.v.z*b.v.z));
   float loss=mn(load,19.62f*dt)*(motor?.115f:chair?.16f:braced?.18f:.085f);
   float keep=mx(0,1-loss/mx(.0001f,speed));
   // A single off-centre edge can resist yaw, but must not cancel the
   // torque tipping an overhanging panel down onto its next support.
   b.v.x*=keep;b.v.z*=keep;
   if(motor||balanced(manifold,dest))b.omega=b.omega*keep;
   else b.omega.y*=keep;
  }
 }
 b.omega=limit(b.omega,chair?7.f:5.f);
 // Keep a short rest counter across alternating corners. Only freeze on
 // actual stationary support; wedged pieces need a longer quiet interval.
 // In a stable cradle use static friction once slip falls below a single
 // gravity step. Re-evaluate the final projected contact patch first.
 bool checked=false;
 if(manifold.cradle&&support&&!moving&&dot(b.v,b.v)<.02f&&shape.rimSpeed(q,b.omega)<.145f){
  manifold.gather(shape,q,b.p,-1,true);checked=true;
  if(stable(manifold,b.p,0))b.v=b.omega={};
 }
 bool quiet=support&&!moving&&dot(b.v,b.v)<.0289f&&shape.rimSpeed(q,b.omega)<.23f;
 if(quiet){
  if(b.quiet<90)++b.quiet;
  if(b.quiet>=16){
   if(!checked&&(pierced>=0||dot(correction,correction)>1.e-10f))manifold.gather(shape,q,b.p,-1,motor||body>=6);
   if(stable(manifold,b.p,b.quiet)){b.v=b.omega={};b.away=2;}
  }
 }else b.quiet=0;
 if(b.away==1&&support&&lies(b.p,q,slot)){b.v=b.omega={};b.away=2;b.quiet=laid;}
 if(cached&&b.away==2)lastContact[steppingPlane][slot].remember(manifold,b.p);
 // Use the actual contact point and relative approach speed. A sliding
 // or resting panel cannot simply disintegrate from its forward speed.
 if(isTest&&body&&b.away==1&&((a.impactTick&&(a.age-a.impactTick==410||a.age-a.impactTick==580)&&opt("--dives"))||
   (motor&&simTick>1500&&(simTick+1)%300==0&&opt("--diagnose")))){
  manifold.gather(shape,q,b.p,-1,motor||body>=6);
  int pads=0;float depth=-1,nearest=999;
  for(int k=0;k<manifold.n;k++){
   auto& f=manifold.pad[k];depth=mx(depth,f.depth);
   if(f.depth<-.014f||f.n.y<.45f)continue;
   V arm=f.centre-f.n*f.r-b.p;arm.y=0;
   nearest=mn(nearest,len(arm));++pads;
  }
  logline("LOOSE model=%d t=%d body=%d y=%.3f v=%.4f spin=%.4f rim=%.4f contacts=%d pads=%d nearest=%.4f moving=%d balance=%d quiet=%d depth=%.4f load=%.4f",
   a.model,a.age-a.impactTick,body,b.p.y,len(b.v),len(b.omega),shape.rimSpeed(q,b.omega),contacts,pads,nearest,moving,balanced(manifold,b.p),b.quiet,depth,load);
 }
}
} // namespace LooseAir
// A wing or an engine that has come off does not swing back through the aircraft: the
// body, and the tail if that has gone its own way, are as hard to it as a wall.
namespace CrashFX {static V section(const Model&,float);}
static float tailFrom(const State& a){return a.piece[aftBay].away?mx(a.seam,a.piece[aftBay].hi):a.seam;}
// `own` is what asks: a tail is not kept out of itself, and where two broken ends
// meet it is the ends that part, not the sides.
static float insideBody(const State& a,V at,float r,V& out,V& speed,int own=0){
 float most=0;const float l=length(a.model)*.5f;const bool ends=own==1||own==aftBay;
 for(int k=0;k<(a.snapped&&a.piece[1].away?2:1);k++){if(k&&own==1)continue;
  const Attitude q=k?a.piece[1].orient():a.orient();const V from=k?a.piece[1].p-q.rotate(a.piece[1].pivot):a.p;const V p=q.inverse(at-from);
  if(k?p.z<tailFrom(a):p.z>(a.snapped?a.seam:l*.9f))continue;if(p.z<-l*.92f+a.crush||p.z>l*.9f)continue;
  const V s=CrashFX::section(fleet[a.model],p.z);V d{p.x-s.x,p.y-s.y,0};const float far=len(d);if(s.z<.3f||far>s.z+r)continue;
  // Under the floor there is some give: that is where the wings were fixed.
  const float hard=p.y<cabin[a.model].floor?s.z*.72f:s.z*.97f;float in=hard+r-far;if(in<=most)continue;out=q.rotate(far>.05f?d/far:V{at.x<a.p.x?-1.f:1.f,0,0});
  if(ends){const float end=k?p.z-tailFrom(a):a.seam-p.z;if(end<in){in=end;if(in<=most)continue;out=q.z*(k?-1.f:1.f);}}
  most=in;speed=k?a.piece[1].v+cross(a.piece[1].omega,at-a.piece[1].p):a.v;
 }
 return most;
}
static void offTheBody(int k,float dt){
 AirTimer separate(7);
 auto& a=currentAir();auto& b=a.piece[k];if(b.away==2&&(a.age+k)%16)return;
 if(a.impactTick&&a.age-a.impactTick>1500)return; // whatever is still wedged by then stays
 LooseAir::Shape shape;LooseAir::build(shape,b,k,0);const Attitude q=b.orient();V shift={};bool met=false;
 for(int pass=0;pass<3;pass++){
  float most=.02f;V n={},arm={},speed={};
  for(int i=0;i<shape.n;i++){const V at=q.rotate(shape.pad[i].arm);V o,v;const float in=insideBody(a,b.p+shift+at,k==1||k==aftBay?0:mn(.25f,shape.pad[i].radius*.5f),o,v,k);if(in>most){most=in;n=o;arm=at;speed=v;}}
  // And the broken end of what it came off, which may have gone into it.
  if((k==1||k==aftBay)&&a.impactTick){
   const auto fq=a.orient();const float z1=k==1?length(a.model)*.40f:b.hi,z0=k==1?tailFrom(a):a.seam;
   for(int i=0;i<11;i++)for(int j=0;j<12;j++){
    const float z=a.seam-.1f-i*.9f;if(z<-length(a.model)*.45f+a.crush)break;const V m=CrashFX::section(fleet[a.model],z);const float an=j*.5235988f;const V p=a.p+fq.rotate({m.x+cosf(an)*m.z*.95f,m.y+sinf(an)*m.z*.95f,z});
    const V l=q.inverse(p-b.p-shift)+b.pivot;if(l.z<z0||l.z>z1)continue;const V s=CrashFX::section(fleet[a.model],l.z);V d{l.x-s.x,l.y-s.y,0};const float far=len(d);float in=s.z*.97f-far;if(in<=most)continue;
    V o=q.rotate(far>.05f?d/far:V{0,1,0});if(l.z-z0<in){in=l.z-z0;if(in<=most)continue;o=q.z*-1.f;}
    most=in;n=o*-1.f;arm=p-b.p-shift;speed=a.v;}}
  if(most<=.02f)break;met=true;
  shift+=n*mn(.07f,(most-.02f)*.35f);const float into=-dot(n,b.v+cross(b.omega,arm)-speed);
  if(into>0){const V turn=shape.turn(q,cross(arm,n));const float j=1.05f*into/(1+dot(turn,cross(arm,n)));b.v+=n*j;b.omega=limit(b.omega+turn*j,5.f);}
 }
 if(!met||dot(shift,shift)<1e-6f)return;b.p+=shift;if(b.away==2&&dot(shift,shift)>.0004f){b.away=1;b.quiet=0;}(void)dt;
}
static void loose(float dt){
 auto& a=currentAir();
 // A child born at the end of this step has already travelled with
 // its parent. Do not integrate it twice on the frame of separation.
 U active=0;
 for(int j=1;j<fragmentCount;j++)if(a.piece[j].away)active|=1u<<j;
 for(int j=1;j<fragmentCount;j++)if(active&(1u<<j))
  LooseAir::simulate(a.piece[j],j,0,dt,j);
 if(mapMode)for(int j=2;j<wingEnd;j++)if(active&(1u<<j))offTheBody(j,dt);
 // Nor does the tail end up standing through the rest of it.
 if(mapMode&&a.snapped&&!opt("--tail-through"))for(int j=1;j<=aftBay;j+=aftBay-1)if(active&(1u<<j))offTheBody(j,dt);
}
static void tumbleChair(Debris& b,float dt){
 auto& a=currentAir();
 for(int i=0;i<a.looseCount;i++)if(&a.fittings[i].body==&b){
  LooseAir::simulate(b,0,int(a.fittings[i].item),dt,fragmentCount+i);return;
 }
}
