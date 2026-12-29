// Aircraft sweeps are read-only. Resolve afterwards so building cuts can
// compact or move the rigid arrays without invalidating any contact reference.
struct Contact {
 V point,sample,local,normal,size,relative;
 float r,t,incoming,depth,resistance,thickness;
 int row,group;U flags;
 bool found;
 int rigidId; // one-based, zero for a static map surface
};
struct Sweep {V pos,delta,c,h,local;float radius;};
static float hardness(U flags){
 return Materials::get(flags).resistance;
}
static bool testBox(Contact& best,const Sweep& s,int row,V centre,V half,
                    const Phys::Basis& axes,V drift,U flags,int group){
 V start=axes.back(s.pos-centre),path=axes.back(s.delta-drift);
 float r=s.radius,enter=best.found?mn(1.00001f,best.t+.002f):1.00001f;
 V n;
 if(!rayBox(start,path,{},half+V{r,r,r},enter,n))return false;
 // Refine against the rounded edges of the swept sphere. A near pass
 // through an expanded AABB corner must not sever a wing or scar a facade.
 V local,nearest;float depth=0;
 for(int i=0;;++i){
  local=start+path*enter;
  nearest=Phys::least(half,Phys::most(-half,local));
  V delta=local-nearest;float distance=len(delta);depth=r-distance;
  if(distance>1.e-5f)n=delta/distance;
  else {
   V d=half-Phys::mag(local);int axis=d.y<d.x?1:0;
   if(d.z<Phys::axis(d,axis))axis=2;
   float a=Phys::axis(local,axis),dir=Phys::axis(path,axis);
   n={};(&n.x)[axis]=a>.0001f?1.f:a<-.0001f?-1.f:dir>0?-1.f:1.f;
   nearest+=n*Phys::axis(d,axis);depth+=Phys::axis(d,axis);
  }
  if(depth>-.0004f)break;
  float closing=-dot(n,path);
  if(closing<=.00001f||i==6)return false;
  enter-=depth/closing;
  if(enter>1.f||(best.found&&enter>best.t+.001f))return false;
 }
 V rel=(s.delta-drift)*60.f,normal=axes.turn(n);
 float incoming=mx(0,-dot(normal,rel));
 if(incoming<.012f&&(depth<.004f||dot(normal,rel)>.25f))return false;
 if(best.found&&enter>=best.t-.001f&&incoming+mn(depth,.5f)<=best.incoming+mn(best.depth,.5f))return false;
 V size=half*2,mag=Phys::mag(n);int axis=mag.y>mag.x?1:0;if(mag.z>Phys::axis(mag,axis))axis=2;
 best={centre+axes.turn(nearest)+drift*enter,s.pos+s.delta*enter,s.local,normal,size,rel,r,enter,
       incoming,mx(0,depth),hardness(flags),Phys::axis(size,axis),row,group,flags,true,0};
 return true;
}
// Retained pieces of a cut wall and falling storeys are real obstacles.
// Skip fine ejecta travelling away from the incision. Build one envelope
// per component, then use its candidates for all the probes in that group.
static bool firmer(const Contact& a,const Contact& best){
 return a.found&&(!best.found||a.t<best.t-.001f||a.incoming+mn(a.depth,.5f)>best.incoming+mn(best.depth,.5f));
}
// A swept part and its landing probes usually search the same patch.
// Retain conservative candidates across those tests. Only an overlapping
// edit invalidates a static patch. Rigid pages are handled separately.
struct AirPatch {
 V centre,half;
 U edits,world;
 Phys::Pool<int> rows;
 bool valid(V p,V h)const{
  if(world!=Phys::worldGeneration||edits>worldEdits||worldEdits-edits>16384)return false;
  if(!Phys::together(centre-p,half-h))return false;
  for(U j=edits;j<worldEdits;j++){
   int row=editRows[j&16383];if(row<0)return false;
   const auto& b=boxes[row];
   if(Phys::together(b.p-centre,b.s*.5f+half))return false;
  }
  return true;
 }
};
static AirPatch airPatches[48];
static U patchAt;
template<class F>static void airQuery(V p,V h,F fn){
 if(!mapMode||steppingPlane<0){query(p,h,fn);return;}
 for(auto& patch:airPatches)if(patch.valid(p,h)){
  patch.edits=worldEdits;
  for(int j=0;j<patch.rows.n;j++){
   int row=patch.rows[j];const auto& b=boxes[row];
   if(!removed[row]&&Phys::together(b.p-p,b.s*.5f+h))fn(row);
  }
  return;
 }
 auto& patch=airPatches[patchAt++%48];
 patch.world=Phys::worldGeneration;patch.edits=worldEdits;patch.centre=p;
 patch.half=h+V{.42f,.42f,.42f};patch.rows.n=0;
 query(p,patch.half,[&](int row){
  const auto& b=boxes[row];if(Terrain::ignore(row))return;
  patch.rows.add(row);
  if(Phys::together(b.p-p,b.s*.5f+h))fn(row);
 });
}
// The hull, wings and detached parts share a shortlist of 32-body pages
// while the aircraft is near the same patch of rubble. Keep the original
// order for the narrow-phase tests and rebuild after a physical edit.
struct AirPages {
 V centre,half;
 U revision,frame;
 Phys::Pool<int> pages;
 void prepare(V p,V h){
  if(frame==simTick&&revision==Phys::boundsRevision&&Phys::together(p-centre,half-h))return;
  frame=simTick;revision=Phys::boundsRevision;centre=p;half=h+V{3,3,3};
  pages.n=0;
  for(int j=0;j<Phys::regions06.n;j++){
   const auto& r=Phys::regions06[j];
   if(!Phys::together(r.p-p,r.h+half))continue;
   for(int i=j*32;i<mn(Phys::spans.n,j*32+32);i++){
    const auto& s=Phys::spans[i];
    if(Phys::together(s.p-p,s.h+half))pages.add(i);
   }
  }
 }
};
static AirPages airPages;
struct Scan {const Sweep* sweeps;int n;V c,h;int part;};
constexpr int scanShares=8;static Scan scans[64];static Contact scanBest[64*(scanShares+1)];
// Share 0 takes the standing blocks and the others a stretch each of the loose.
static void scan(const Scan& q,int share,Contact& best){
 const Sweep* sweeps=q.sweeps;const int n=q.n;const V c=q.c,h=q.h;
 auto visit=[&](int row,V p,V half,const Phys::Basis& axes,V drift,int rigidId=0){
  const auto& src=boxes[row];V ext=axes.extent(half)+Phys::mag(drift)*.5f;
  V centre=p+drift*.5f;
  for(int j=0;j<n;j++){
   auto& s=sweeps[j];
   if(!Phys::together(centre-s.c,ext+s.h))continue;
   if(testBox(best,s,row,p,half,axes,drift,src.flags,int(src.group)))best.rigidId=rigidId;
  }
 };
 if(!share||share==-2){
  auto checkRow=[&](int row){
   const Box& box=boxes[row];
   if(Terrain::ignore(row)||box.p.y+box.s.y*.5f<.28f||(mapMode&&(box.flags&255u)==8u))return;
   visit(row,box.p,box.s*.5f,Phys::flat,{});
  };
  if(share<0)airQuery(c,h,checkRow);else query(c,h,checkRow);
  return;
 }
 auto loose=[&](int i){
  auto& b=Phys::bodies[i];
  // A moving chip already received its impulse in Phys::impact. It must
  // not charge for a second patch as it flies alongside the aircraft.
  if(!b.pinned&&!b.core&&((b.chip&&!b.asleep)||b.age<.145f||b.mass<.14f))return;
  V drift=b.v*(1.f/60.f);
  if(!Phys::together(b.p-c,b.ext+h+Phys::mag(drift)))return;
  for(int k=b.first;k>=0;k=Phys::parts[k].next){
   auto& item=Phys::parts[k];V p=Phys::world(b,item);
   if(Phys::together(p-c,b.r.extent(item.h)+h+Phys::mag(drift)))visit(item.src,p,item.h,b.r,drift,i+1);
  }
 };
 // Something small asks the grid for what is near it.
 if(share<0){Phys::near06(c,h,[&](int i){loose(i);return false;});return;}
 if(mapMode&&airPages.frame==simTick&&airPages.revision==Phys::boundsRevision){
  const int groups=Phys::spans.n;
  const int first=int(Q(groups)*(share-1)/scanShares),last=int(Q(groups)*share/scanShares);
  for(int j=0;j<airPages.pages.n;j++){
   const int i=airPages.pages[j];if(i<first||i>=last)continue;
   const auto& s=Phys::spans[i];
   if(!Phys::together(s.p-c,s.h+h+V{2,2,2}))continue;
   for(int k=i*32;k<mn(Phys::bodies.n,i*32+32);k++)loose(k);
  }
  return;
 }
 const int groups=(Phys::bodies.n+Phys::spanSize-1)/Phys::spanSize;
 const int first=int(Q(groups)*(share-1)/scanShares)*Phys::spanSize,last=mn(int(Q(groups)*share/scanShares)*Phys::spanSize,Phys::bodies.n);
 for(int i=first;i<last;i++){
  if(i%1024==0&&i/1024<Phys::regions06.n){
   const auto& region=Phys::regions06[i/1024];
   if(!Phys::together(region.p-c,region.h+h+V{2,2,2})){i+=1023;continue;}
  }
  if(i%Phys::spanSize==0&&i/Phys::spanSize<Phys::spans.n){
   auto& group=Phys::spans[i/Phys::spanSize];
   if(!Phys::together(group.p-c,group.h+h+V{2,2,2})){i+=Phys::spanSize-1;continue;}
  }
  loose(i);
 }
}
static void scanPart(Contact& best,const Sweep* sweeps,int n,V low,V high){
 const Scan q{sweeps,n,(low+high)*.5f,(high-low)*.5f,0};if(mapMode){scan(q,-2,best);scan(q,-1,best);return;}for(int k=0;k<=scanShares;k++)scan(q,k,best);
}
// All parts of an aircraft at once. What each share found is weighed in the same
// order every time, whichever thread had it.
static void scanParts(Contact* hit,int count){
 // Avoid waking every worker for the tiny sweep of a detached part.
 if(mapMode&&count==1&&scans[0].n<4){
  auto& q=scans[0];Contact& best=hit[q.part];
  scan(q,-2,best);scan(q,-1,best);
  return;
 }
 if(mapMode){
  V lo=scans[0].c-scans[0].h,hi=scans[0].c+scans[0].h;
  for(int i=1;i<count;i++){
   lo=Phys::least(lo,scans[i].c-scans[i].h);
   hi=Phys::most(hi,scans[i].c+scans[i].h);
  }
  airPages.prepare((lo+hi)*.5f,(hi-lo)*.5f+V{2,2,2});
 }
 const int each=scanShares+1;
 parallel(count*each,1,[](int from,int to){for(int k=from;k<to;k++){scanBest[k]={};scan(scans[k/(scanShares+1)],k%(scanShares+1),scanBest[k]);}});
 for(int k=0;k<count*each;k++){Contact& best=hit[scans[k/each].part];if(firmer(scanBest[k],best))best=scanBest[k];}
}
static void survey(Contact* hit,int owner,V before,Attitude previous,V after,Attitude next,V pivot,int only=-1){
 AirTimer probes(owner?5:4);
 auto& a=currentAir();auto& m=fleet[a.model];
 // Single owner thread. Scratch storage avoids large stack frames inside
 // the unconstrained 60 Hz gameplay loop.
 static Sweep sweeps[1024];int n=0,part=-1,begun=0,asked=0;
 V low={1.e8f,1.e8f,1.e8f},high=-low;
 auto flush=[&](){if(n>begun){if(asked==64){scanParts(hit,asked);asked=0;}scans[asked++]={sweeps+begun,n-begun,(low+high)*.5f,(high-low)*.5f,part};}begun=n;low={1.e8f,1.e8f,1.e8f};high=-low;};
 // The authored wreck uses the original contact set once a spar has
 // yielded. Keep the fully interpolated leading edge for intact flight.
 bool sparse=(a.crashed||owner)&&owner<6;
 int count=sparse?int(m.spec.samples):m.n;
 for(int i=0;i<count;i++){
  Probe p=sparse?m.probe[i]:m.samples[i];
  if(only!=-1&&p.part!=only)continue;
  if(sparse)p.r=wing(p.part)?mn(wingRadius[a.model],p.r):p.r*.94f;
  int f=fragment(a,p);
  if((a.piece[f].away?f:0)!=owner||cutOut(a,p))continue;
  int k=owner?0:p.part;
  if(!owner&&a.carrying&&(a.spar[k].due||a.age<a.spar[k].next))continue;
  if(part!=k){flush();part=k;}
  V d=(owner?p.p:probeLocal(a,p))-pivot,old=d;
  if(!owner&&wing(p.part))
   old=p.p+flexOffset(wingGuide(a.model),a.wings[p.part-2].prior,p.p);
  V x=before+previous.rotate(old),delta=after+next.rotate(d)-x;
  float r=a.snapped&&p.part==1?p.r*.31f:p.r;
  V c=x+delta*.5f,h=Phys::mag(delta)*.5f+V{r,r,r};
  sweeps[n++]={x,delta,c,h,p.p,r};low=Phys::least(low,c-h);high=Phys::most(high,c+h);
 }
 // A tip sheared beyond the final authored station still has a solid
 // contact at the centroid of its interpolated samples.
 if(!n&&owner>=6){
  float r=wingRadius[a.model];V c=(before+after)*.5f,h=Phys::mag(after-before)*.5f+V{r,r,r};
  sweeps[n++]={before,after-before,c,h,pivot,r};low=c-h;high=c+h;part=0;
 }
 flush();if(asked)scanParts(hit,asked);
}
static V limit(V v,float speed){
 float length=len(v);return length>speed?v*(speed/length):v;
}
// Integrate the current world-space angular velocity about the body's
// centre. Rebuild a normalized frame so oblique impulses can tumble freely.
static void tumble(float& yaw,float& pitch,float& bank,V w,float dt){
 if(dot(w,w)<1.e-9f)return;
 Attitude q=basis(yaw,pitch,bank);
 V z=norm(q.z+cross(w,q.z)*dt),u=q.y+cross(w,q.y)*dt;
 V x=norm(cross(u,z));
 float next=atan2f(-z.x,z.z);
 pitch=atan2f(-z.y,__builtin_sqrtf(z.x*z.x+z.z*z.z));
 auto level=basis(next,pitch,0);bank=atan2f(-dot(x,level.y),dot(x,level.x));
 yaw=next;
}
#include "flight_breakage.inc"
#include "flight_response.inc"
