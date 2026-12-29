// Included inside Phys. Nothing is indexed, cut or added to the world at
// load time. After a bearing is hit, inspect only its building. The sampling
// grid measures support, it is never used as a mesh or a list of bodies.
namespace StreetBreak {
constexpr int firstOwner=63000, ownerCount=95000-firstOwner, side=32, area=side*side, levels=100;
struct Damage {
 int due,first,checks,waves,releases,highest,standing,broken,seam,kept;
 float foot;
 float weight,volume,largest;
 V point;
};
static Damage owners[ownerCount];
static int queued,firstDue=ownerCount,lastDue=-1;
// Who waits for a look, in order of their numbers.
static Pool<int> dueList,dueRound;
static void await(int ix){int k=dueList.n;dueList.add(ix);for(;k>0&&dueList[k-1]>ix;k--)dueList[k]=dueList[k-1];dueList[k]=ix;}
enum Phase { Cracking,Shearing,Descending,Scattering,PhaseCount };
struct Cue {V p,v;float power;int material;};
static Cue sounds[PhaseCount];
static int triggers[PhaseCount],vents,trail,contacts,settles,secondary,tears;
static int fixtureDue[OWNER_MAX-63100],looseFixtures;
static Pool<int> fixtures;
struct ItemCheck {int first,due;};
static Pool<ItemCheck> furniture;
static int furnitureKey(int row){
 return HighStreet::furnitureKey(row);
}
static void markFurniture(int key){
 for(int i=0;i<furniture.n;i++)if(furniture[i].first==key)return;
 furniture.add({key,frame+2});
}
static void signal(Phase phase,V p,int m,float strength,V velocity={}){
 ++triggers[phase];auto& s=sounds[phase];
 if(strength>s.power)s={p,velocity,mn(1,strength),m};
}
static void clearFinish();
static bool rawRubble,plainTransition;
static int seamDust,seamSounds;
namespace Hanging {static void touch(int owner);static void step();static void reset();static int waiting();}
static void reset(){
 Hanging::reset();
 clearFinish();
 // Pair the same executable, map and input journal with and without
 // the two settling optimisations. Ignore the switch outside --test.
 rawRubble=isTest&&opt("--raw-rubble");
 plainTransition=isTest&&opt("--plain-transition");
 seamDust=seamSounds=0;
 if(rawRubble)logline("RUBBLE TEST raw=1 cached_surfaces=0 trivial_support_skip=0");
 active=false;
 for(int j=firstDue;j<=lastDue;j++)owners[j]={};
 firstDue=ownerCount;lastDue=-1;dueList.n=0;
 for(auto& a:sounds)a={};
 for(auto& n:triggers)n=0;
 for(auto& n:fixtureDue)n=0;
 furniture.n=fixtures.n=looseFixtures=0;
 queued=vents=trail=contacts=settles=secondary=tears=0;
}
static int pendingCount(){return queued+fixtures.n+furniture.n+Hanging::waiting();}
static void markFixture(int owner){
 active=true;
 int& at=fixtureDue[owner-63100];
 if(!at){at=frame+2;fixtures.add(owner);}
}
static bool grazed; // the hole being cut now is a bruise, and carries no load away
static void wound(int row,V hit,float amount){
 active=true;
 const auto& b=boxes[row];
 Hanging::touch(b.group/100);
 if(int key=furnitureKey(row)){markFurniture(key);return;}
 if(!(b.flags&256)||grazed)return;
 auto& a=owners[b.group/100-firstOwner];
 int level=int(b.group%100);
 if(!a.due){
  int ix=int(&a-owners);if(ix<firstDue)firstDue=ix;if(ix>lastDue)lastDue=ix;
  a.due=frame+8;a.first=level;a.point=hit;a.weight=0;++queued;await(ix);
 }
 if(level<a.first){a.first=level;a.point=hit;a.weight=0;}
 if(level==a.first){
  a.weight+=amount;a.point+=(hit-a.point)*(amount/a.weight);
  signal(Cracking,hit,materialOf(row),.19f+mn(.78f,1.7f*__builtin_sqrtf(a.weight)));
 }
}

struct Cell {
 float reference,live,cut;
 bool failed;
};
struct Storey {
 Cell cell[area];
 int seats[area],count;
 float base,top;
};
static Storey plan[levels];
static int nx,nz;
static float dx,dz;
static V lo,hi;
static int col(float x){return int(clamp(fl((x-lo.x)/dx),0,nx-1));}
static int rowZ(float z){return int(clamp(fl((z-lo.z)/dz),0,nz-1));}
static V at(int j){return {lo.x+dx*((j%nx)+.5f),0,lo.z+dz*((j/nx)+.5f)};}
static int pinHead[2048];
struct Pin {int id,next;};
static Pool<Pin> pins;
struct Event {float y,delta;};
static Pool<Event> ends;
// Sweep the actual surviving cross section from foot to head. Even a very
// thin through-cut between two samples must disconnect a pier. Side walls
// get separate tests along their length, so a door-sized wound cannot
// knock out a sound rear corner or get averaged away by a ten-metre wall.
static float section(int row,V low,V high,float& seat){
 if(!removed[row])return 1;
 ends.n=0;
 for(int k=pinHead[mix(row)&2047];k;k=pins[k-1].next){
  const auto& b=bodies[pins[k-1].id];if(b.base!=row)continue;
  V a=most(low,b.p-b.half),c=least(high,b.p+b.half);
  if(a.x>=c.x||a.z>=c.z||a.y>=c.y)continue;
  float value=(c.x-a.x)*(c.z-a.z);
  ends.add({a.y,value});ends.add({c.y,-value});
 }
 if(!ends.n)return 0;
 qsort(ends.v,ends.n,sizeof(Event),[](const void* a,const void* b){
  float d=((const Event*)a)->y-((const Event*)b)->y;return d<0?-1:d>0?1:0;
 });
 float full=(high.x-low.x)*(high.z-low.z),weak=full,span=0,last=low.y;
 for(int k=0;k<=ends.n;k++){
  float y=k==ends.n?high.y:ends[k].y;
  if(y-last>.001f&&span<weak){weak=span;seat=last;}
  if(k<ends.n)span+=ends[k].delta;
  last=y;
 }
 return clamp(weak/full,0,1);
}
static void bearing(int row,Damage& a){
 const auto& b=boxes[row];int level=b.group%100;
 auto& floor=plan[level];V low=b.p-b.s*.5f,high=b.p+b.s*.5f;
 floor.base=mn(floor.base,low.y);floor.top=mx(floor.top,high.y);
 for(int z=rowZ(low.z);z<=rowZ(high.z);z++)for(int x=col(low.x);x<=col(high.x);x++){
  int i=z*nx+x;auto& c=floor.cell[i];
  V l=most(low,{lo.x+x*dx,low.y,lo.z+z*dz}),h=least(high,{lo.x+(x+1)*dx,high.y,lo.z+(z+1)*dz});
  if(l.x+.002f>=h.x||l.z+.002f>=h.z)continue;
  float seat=clamp(a.point.y,l.y,h.y);
  float fraction=section(row,l,h,seat),area=(h.x-l.x)*(h.z-l.z);
  if(!c.reference){floor.seats[floor.count++]=i;c.cut=seat;}
  else c.cut=mn(c.cut,seat);
  c.reference+=area;
  c.live+=area*powf(fraction,(b.flags&255)==4?.93f:1.46f);
 }
}
// Compare with the as-built span at each position. An undamaged shop
// opening is already carried by its lintel. Redistribution is bounded by
// both the added cantilever and the surviving seats on opposite sides.
static void resolve(int level,int top,Damage& a){
 auto& floor=plan[level];float required=.245f+.029f*mn(12,top-level);
 int intact=0,available=0;
 for(int j=0;j<floor.count;j++){
  int i=floor.seats[j];auto& c=floor.cell[i];
  if(level&&plan[level-1].cell[i].failed)c.live=0;
  c.live/=c.reference;
  if(c.live>=required){++a.standing;++available;}else ++a.broken;
  if(c.live==1.f)++intact;
 }
 // All-intact bearings preserve every original span. No bearing means
 // every span is lost, except on a non-bearing storey such as a roof.
 // These two cases need no per-cell nearest-neighbour search and are
 // common above a full ground-floor failure on the tall blocks.
 if(!rawRubble&&(intact==floor.count||!available)){
  bool missing=floor.count&&!available;
  for(int i=0;i<nx*nz;i++){
   auto& c=floor.cell[i];c.failed=missing;
   if(!c.reference)c.cut=clamp(a.point.y,floor.base,floor.top);
  }
  return;
 }
 for(int i=0;i<nx*nz;i++){
  auto& c=floor.cell[i];
  if(c.live>=required)continue;
  V p=at(i);
  float before=1.e8f,after=1.e8f,negX=100,posX=100,negZ=100,posZ=100;
  for(int k=0;k<floor.count;k++){
   int j=floor.seats[k];auto& support=floor.cell[j];
   V d=at(j)-p;float distance=len(d);
   before=mn(before,distance);
   if(support.live<required)continue;
   float reach=distance+.9f*(1-support.live);
   after=mn(after,reach);
   if(ab(d.z)<.67f){float& side=d.x<0?negX:posX;side=mn(side,reach);}
   if(ab(d.x)<.67f){float& side=d.z<0?negZ:posZ;side=mn(side,reach);}
  }
  bool bridge=mn(negX+posX,negZ+posZ)<4.35f;
  // A partly torn deck has lost continuity on one side. Do not stack
  // the full as-built cantilever on top of another failed cantilever.
  bool torn=level&&plan[level-1].cell[i].failed;
  float allowance=torn?.45f:1.13f-.064f*mn(12,top-level);
  c.failed=floor.count&&after>mx(torn?.76f:1.15f,before+allowance)&&!bridge;
  if(!c.reference)c.cut=clamp(a.point.y,floor.base,floor.top);
 }
}

// The failure boundary is cut into the original member or an existing
// pinned offcut. Pack contiguous rectangles on the retained side. Split
// only falling material, with independently seeded, bounded dimensions.
struct Span {V p,h;bool fall;};
static Pool<Span> strips;
static int wave;
static Damage* current;
static float grain=1; // a big building breaks into bigger slabs
static bool masonry(int row){
 const auto& src=boxes[row];
 const int m=materialOf(row);
 return (m==0||m==3)&&!(src.flags&(512|1024|4096|16384));
}
static void releasedMaterial(int row,V h){
 if(masonry(row))fronts[wave].masonry+=8*volume(h);
}
static void piece(int row,V p,V h,int& slot,U seed,int depth=0){
 int m=materialOf(row);
 V limit={1.38f,m==3?.90f:1.16f,1.38f};
 if(m==0&&h.y<.19f)limit={1.08f,.42f,1.08f};
 if(m==5)limit={.8f,.96f,.8f};
 if(m==4||m==6)setAxis(limit,majorAxis(h),2.12f);
 if(grain>1){limit=limit*grain;}
 V scale={2*h.x/limit.x,2*h.y/limit.y,2*h.z/limit.z};
 if(longest(scale)>1&&depth<16){
  int k=majorAxis(scale);float t=.36f+.28f*noise(seed);
  V first=h;setAxis(first,k,axis(h,k)*t);
  V second=h;setAxis(second,k,axis(h,k)*(1-t));
  piece(row,p-h+first,first,slot,seed*43+1,depth+1);
  piece(row,p+h-second,second,slot,seed*71+17,depth+1);return;
 }
 if(wave<0){
  int id=boxes[row].group/100;
  if(!lost[id]){lost[id]=1;++towers;}
  ++Structure::waves;++current->waves;
  V lean=current->point-(lo+hi)*.5f;lean.y=0;
  wave=fronts.add({current->point,.073f,.022f*(noise(seed)-.5f),norm(lean),true});
  signal(Shearing,p,m,.95f);
 }
 int id=Patch::insertSingle(row,p,h,false,slot);slot=-1;
 int level=boxes[row].group%100;
 float delay=.094f*(level-current->first)+.046f*noise(seed+34);
 Structure::startMotion(id,wave,0,delay);
 auto& b=bodies[id];b.freeAt=delay+.19f+.26f*noise(seed+21);
 releasedMaterial(row,h);current->volume+=8*volume(h);current->releases++;
 if(level>current->highest)current->highest=level;
 current->largest=mx(current->largest,2*longest(h));
 if(volume(h)>.008f&&(!mapMode||(noise(seed+61)<.16f/(grain*grain)&&Structure::jets06.n<700))){
  V dir=fronts[wave].lean;
  Structure::jets06.add({frame+1+int(delay*60),p,dir*(4+9*noise(seed+2)),.26f+.24f*noise(seed+3)});
  ++vents;
 }
}
// Small things from one spot fall as one handful, not as hundreds of bodies.
struct Heap {U key;int id,n;};
static Heap heap[8192];static Pool<int> bundled;
static void heaps(){__builtin_memset(heap,0,sizeof heap);bundled.n=0;}
static void heaviestFirst(int id);
static void heaped(){for(int i=0;i<bundled.n;i++){seal(bundled[i]);if(bodies[bundled[i]].lane==64)heaviestFirst(bundled[i]);}bundled.n=0;}
static void topple(int row,V p,V h,int slot,U seed){
 if(!mapMode||slot>=0||wave<0||longest(h)>.8f*grain||volume(h)>.0055f*grain){piece(row,p,h,slot,seed);return;}
 const int level=boxes[row].group%100;const float s=.92f*grain;
 // Crumbs of a large building go up in the dust.
 if(grain>1.15f&&longest(h)<.075f*grain){current->volume+=8*volume(h);return;}
 const U key=(mix(U(fl(p.x/s))*7211u+U(fl(p.y/s))*937u+U(fl(p.z/s))*131u+U(level)*65537u)|1u);
 auto& b=heap[key&8191];
 if(b.key!=key||b.n>=int(14*grain)){
  b={key,body(row,false),0};bundled.add(b.id);
  const float delay=.094f*mx(0,level-current->first)+.046f*noise(seed+34);Structure::startMotion(b.id,wave,0,delay);bodies[b.id].freeAt=delay+.19f+.26f*noise(seed+21);
  ++current->releases;
 }
 ++b.n;attach(b.id,p,h,row);releasedMaterial(row,h);current->volume+=8*volume(h);
}
static float grainOf(int owner){return clamp(__builtin_sqrtf((ownerStart[owner+1]-ownerStart[owner])/9000.f),1,1.9f);}
#include "sections.inc"
// A mathematical bearing contour is not a visible cut. At a newly exposed
// face, strip the last few courses independently. Keep the complementary
// stepped edge on the retained part, including its collision and recuts.
static void ragged(int row){
 int m=materialOf(row);if(m!=0&&m!=3&&m!=6)return;
 int n=strips.n;
 auto add=[](V a,V b,bool free){
  V h=(b-a)*.5f;if(h.x<=.0001f||h.y<=.0001f||h.z<=.0001f)return;
  strips.add({a+h,h,free});
 };
 for(int i=0;i<n;i++){
  auto s=strips[i];if(s.fall)continue;
  V low=s.p-s.h,high=s.p+s.h,from{},to{};
  float best=0;int k=-1;bool plus=false;
  for(int j=0;j<n;j++){
   auto q=strips[j];if(!q.fall)continue;
   V a=most(low,q.p-q.h),b=least(high,q.p+q.h),d=b-a;
   int a0=minorAxis(d);if(a0==1||ab(axis(d,a0))>.001f||axis(s.h,a0)<.085f)continue;
   float score=d.y*axis(d,2-a0);
   if(d.y<.048f||axis(d,2-a0)<.046f||score<.021f||score<=best)continue;
   k=a0;best=score;from=a;to=b;plus=axis(q.p-s.p,k)>0;
  }
  if(k<0)continue;
  int t=2-k,u=to.y-from.y>axis(to-from,t)?1:t;
  float step=u==1?(m==3?.108f:.175f):.234f;
  float extent=axis(to-from,u);
  int count=int(clamp(ceilCut(extent/step),1,36));
  if(count==1&&axis(s.h,k)<.36f)continue;
  float length=mn(1.2f*axis(s.h,k),m==3?.39f:m==6?.23f:.47f);
  float face=axis(plus?high:low,k),inside=face+(plus?-length:length);
  V l=low,h=high;
  setAxis(plus?h:l,k,inside);
  strips[i]={(l+h)*.5f,(h-l)*.5f,false};
  l=low;h=high;setAxis(plus?l:h,k,inside);
  // Retain the portions of the ledge outside the shared face.
  for(int d=0;d<2;d++){
   int a=d?t:1;V start=h,end=l;
   setAxis(start,a,axis(from,a));setAxis(end,a,axis(to,a));
   add(l,start,false);add(end,h,false);
   setAxis(l,a,axis(from,a));setAxis(h,a,axis(to,a));
  }
  for(int j=0;j<count;j++){
   U key=mix(row*397u+i*29u+j*11u);
   float loss=m==3?(.24f+.34f*float(j&1)+.33f*noise(key)):(.12f+.84f*noise(key));
   V a=l,b=h;
   setAxis(a,u,axis(l,u)+extent*j/count);setAxis(b,u,axis(l,u)+extent*(j+1)/count);
   V retained=a,retainedTop=b;float cut=face+(plus?-1:1)*length*loss;
   setAxis(plus?retainedTop:retained,k,cut);setAxis(plus?a:b,k,cut);
   add(retained,retainedTop,false);add(a,b,true);++tears;
  }
 }
}
static void split(int row,V p,V h,int slot){
 int level=boxes[row].group%100;
 if(level<current->first||level>=levels)return;
 V low=p-h,high=p+h;
 int left=col(low.x),right=col(high.x),near=rowZ(low.z),far=rowZ(high.z);
 // Empty cell edges can arise from a prior cut on exactly the same plane.
 // Clamp outlying eaves and signs to their nearest wall bearing.
 strips.n=0;
 auto add=[](V l,V r,bool falls){
  if(l.x>=r.x||l.y>=r.y||l.z>=r.z)return;
  V p=(l+r)*.5f,h=(r-l)*.5f;
  for(int i=strips.n-1;i>=0&&i>=strips.n-96;i--){
   Span& s=strips[i];if(s.fall!=falls)continue;
   if(ab(s.p.x-p.x)<.00025f&&ab(s.h.x-h.x)<.00025f&&ab(s.p.y-p.y)<.00025f&&
      ab(s.h.y-h.y)<.00025f&&ab(s.p.z+s.h.z-l.z)<.00055f){
    float from=s.p.z-s.h.z;s.h.z=.5f*(r.z-from);s.p.z=from+s.h.z;return;
   }
  }
  strips.add({p,h,falls});
 };
 auto bottom=[&](int x,int z){
  int i=z*nx+x;
  if(level&&plan[level-1].cell[i].failed)return low.y;
  auto& c=plan[level].cell[i];
  return c.failed?clamp(c.cut,low.y,high.y):high.y;
 };
 bool any=false;
 for(int z=near;z<=far;z++){
  for(int x=left;x<=right;){
   int end=x;float seat=bottom(x,z);
   while(end<right&&ab(bottom(end+1,z)-seat)<.00025f)++end;
   V l{x==left?low.x:lo.x+x*dx,low.y,z==near?low.z:lo.z+z*dz};
   V r{end==right?high.x:lo.x+(end+1)*dx,high.y,z==far?high.z:lo.z+(z+1)*dz};
   if(seat>l.y)add(l,{r.x,seat,r.z},false);
   if(seat<r.y&&l.x<r.x&&l.z<r.z){add({l.x,seat,l.z},r,true);any=true;}
   x=end+1;
  }
 }
 if(!any)return;
 // A skin a few millimetres thick left standing where the rest fell goes with it.
 if(mapMode)for(int i=0;i<strips.n;i++)if(mn(strips[i].h.x,mn(strips[i].h.y,strips[i].h.z))<.006f&&2*mn(h.x,mn(h.y,h.z))>.04f)strips[i].fall=true;
 ragged(row);
 if(slot<0){dropSupport06(-2-row);anchored[row]=0;}
 else anchored[row]=mx(0,anchored[row]-8*volume(h));
 for(int i=0;i<strips.n;i++){
  auto& s=strips[i];if(s.fall)continue;
  anchored[row]+=8*volume(s.h);
  int id=Patch::insertSingle(row,s.p,s.h,true,slot);slot=-1;
  int mat=materialOf(row);
  if(mat!=0&&mat!=3&&mat!=6)continue;
  for(int j=0;j<strips.n;j++){
   auto& q=strips[j];if(!q.fall)continue;
   V l=most(s.p-s.h,q.p-q.h),r=least(s.p+s.h,q.p+q.h);
   V shared=r-l;int k=minorAxis(shared);
   if(ab(axis(shared,k))>.001f||axis(shared,(k+1)%3)<.05f||axis(shared,(k+2)%3)<.05f)continue;
   V edge=flat.col(k)*(axis(q.p-s.p,k)<0?-1.f:1.f);
   int tangent=majorAxis(shared);
   int count=1+int(longest(shared)/.34f);
   for(int t=0;t<count;t++){
    float jitter=noise(row*333u+j*11u+t);
    V root=(l+r)*.5f+flat.col(tangent)*(longest(shared)*((t+.5f)/count-.5f));
    if(mat==3){
     int normal=minorAxis(s.h);if(normal==k)continue;
     for(int face=-1;face<=1;face+=2){
      setAxis(root,normal,axis(s.p,normal)+face*(axis(s.h,normal)+.001f));
      Patch::lip(bodies[id].first,root,-edge*mn(axis(s.h,k),.17f+.35f*jitter),flat.col(tangent)*.065f,0);
     }
    }else Patch::lip(bodies[id].first,root,edge*(.12f+.29f*jitter),{0,-.14f*jitter,0},mat==6?2:1);
   }
  }
 }
 for(int i=0;i<strips.n;i++){
  auto& s=strips[i];if(!s.fall)continue;
  const U seed=mix(row*109u+i*37u+frame*413u);
  if(inSections&&slot<0){section(row,s.p,s.h,seed);continue;}
  topple(row,s.p,s.h,slot,seed);if(slot>=0)slot=-1;
 }
 edited(row);removed[row]=anchored[row]>.000001f?2:1;
}

// A small, low discharge at the exposed bearing itself. The existing jets
// follow the falling pieces higher up. Leave room for physical impacts.
static void discharge(V p,V dir,float power){
 if(eventCount>=MAX_EVENTS/2)return;
 puff({p,power,0xb59b80,PuffVisualOnly|131072u|262144u|3u,dir});
 ++seamDust;
}
static void openSeam(Damage& a){
 a.seam=0;
 if(plainTransition||!a.standing||a.highest<=a.first)return;
 auto& floor=plan[a.first];float best=4.f;
 V vent{},out{};
 for(int k=0;k<floor.count;k++){
  int i=floor.seats[k],x=i%nx,z=i/nx;
  if(!floor.cell[i].failed)continue;
  V normal{float((x==nx-1)-(x==0)),0,float((z==nz-1)-(z==0))};
  if(!dot(normal,normal))continue;
  V p=at(i);p.y=floor.cell[i].cut;
  V d=p-a.point;float r=dot(d,d);if(r>=best)continue;
  best=r;out=norm(normal+fronts[wave].lean*.47f);vent=p+out*.29f;
 }
 if(!dot(out,out))return;
 a.seam=wave+1;
 discharge(vent,out*18.f,.48f);
 discharge(vent+V{0,.38f,0},out*11.f,.29f);
}
// The first heavy piece descending from above the cut tears the joint
// once. Keep the initial shear and the existing landing gravel separate.
static void partSeam(const Rigid& b){
 auto& a=owners[b.owner-firstOwner];
 if(!a.seam||a.seam-1!=b.group||b.story<=a.first||b.age<.30f)return;
 a.seam=0;
 signal(Shearing,b.p,b.material,.56f);++seamSounds;
 discharge(b.p,fronts[b.group].lean*16.f,.39f);
}
static bool inspect(int owner,Damage& a){
 ++a.checks;a.standing=a.broken=0;
 int start=ownerStart[owner],end=ownerStart[owner+1],top=0;
 lo={1.e8f,1.e8f,1.e8f};hi=-lo;
 for(int k=start;k<end;k++){
  const auto& b=boxes[ownerRows[k]];
  if(b.flags&Structure::fixedFlags)continue;
  int level=b.group%100;if(level>=levels)return false;
  if(level>top)top=level;
  if(!(b.flags&256))continue;
  lo=least(lo,b.p-b.s*.5f);hi=most(hi,b.p+b.s*.5f);
 }
 if(hi.x<=lo.x||hi.z<=lo.z)return false;
 a.foot=lo.y;
 nx=int(clamp(ceilCut((hi.x-lo.x)/.60f),1,side));nz=int(clamp(ceilCut((hi.z-lo.z)/.60f),1,side));
 dx=(hi.x-lo.x)/nx;dz=(hi.z-lo.z)/nz;
 for(int k=0;k<=top;k++){plan[k]={};plan[k].base=1.e7f;}
 for(int& head:pinHead)head=0;
 pins.n=0;
 for(int i=0;i<bodies.n;i++){
  if(noPins06(i)){i+=31;continue;}
  auto& b=bodies[i];if(!b.pinned||b.owner!=owner)continue;
  int& head=pinHead[mix(b.base)&2047];head=pins.add({i,head})+1;
 }
 for(int k=start;k<end;k++){
  int row=ownerRows[k];if((boxes[row].flags&256)&&!(boxes[row].flags&Structure::fixedFlags))bearing(row,a);
 }
 for(int k=0;k<=top;k++)resolve(k,top,a);
 if(!a.broken)return false;
 current=&a;wave=-1;heaps();
 grain=mapMode?clamp(__builtin_sqrtf((end-start)/9000.f),1,1.9f):1;
 inSections=mapMode&&top>0&&end-start>1500&&!opt("--old-collapse");
 if(inSections){const float w=clamp((hi.y-lo.y)*.075f,3.6f,6.4f);sectionsX=int(clamp(fl((hi.x-lo.x)/w+.5f),1,60));sectionsZ=int(clamp(fl((hi.z-lo.z)/w+.5f),1,60));}
 // Snapshot the inputs before any new pinned remnants are added.
 for(int i=0;i<pins.n;i++){
  int id=pins[i].id;const auto& b=bodies[id];
  if(b.pinned)split(b.base,b.p,b.half,id);
 }
 for(int k=start;k<end;k++){
  int row=ownerRows[k];const auto& b=boxes[row];
  if(!removed[row]&&!(b.flags&Structure::fixedFlags))split(row,b.p,b.s*.5f,-1);
 }
 heaped();Hanging::touch(owner);
 if(wave<0)return false;
 // The initial strike frees chips just before the bearings give way.
 // Give only fresh masonry from this building the same settling rules.
 // Keep the flight and exit impulses. Later cuts stay independent.
 if(owner>=70000&&fronts[wave].masonry>=32.f){
  for(int page=0;page<pages.n;page++)for(U bits=pages[page].awake;bits;bits&=bits-1){
   auto& b=bodies[page*32+__builtin_ctz(bits)];
   if(b.owner==owner&&b.chip&&!b.collapse&&b.age<.5f&&masonry(b.base))b.collapse=wave+1;
  }
 }
 if(owner>=70000)openSeam(a);
 invalidate();return true;
}
// A lamp, bench or litter bin is supported through its feet, not by its
// owner ID. Search the surviving connected components after the edit.
// Keep contiguous loose fittings together on a single physical body.
struct Fitting {V p,h;int row,id,root,body;};
static Pool<Fitting> fittings;
static int component(int i){
 while(fittings[i].root!=i){
  fittings[i].root=fittings[fittings[i].root].root;i=fittings[i].root;
 }
 return i;
}
static bool freeFixture(int owner,int key=0){
 float bed=1.e7f;
 fittings.n=0;fittings.add({}); // root zero is the pavement
 for(int j=ownerStart[owner];j<ownerStart[owner+1];j++){
  int row=ownerRows[j];const auto& b=boxes[row];
  if(b.flags&Structure::fixedFlags)continue;
  if(key?furnitureKey(row)!=key:!(b.flags&1024))continue;
  bed=mn(bed,b.p.y-.5f*b.s.y);
  if(!removed[row])fittings.add({b.p,b.s*.5f,row,-1,fittings.n,-1});
 }
 for(int i=0;i<bodies.n;i++){
  if(noPins06(i)){i+=31;continue;}
  auto& b=bodies[i];if(!b.pinned||b.owner!=owner)continue;
  if(key&&furnitureKey(b.base)!=key)continue;
  fittings.add({b.p,b.half,b.base,i,fittings.n,-1});
 }
 for(int i=1;i<fittings.n;i++){
  auto& a=fittings[i];if(a.p.y-a.h.y<=bed+.004f)a.root=0;
  for(int j=1;j<i;j++){
   auto& b=fittings[j];
   float epsilon=a.row==b.row?.0011f:.018f;
   if(!together(a.p-b.p,a.h+b.h+V{epsilon,epsilon,epsilon}))continue;
   int x=component(i),y=component(j);
   if(x<y)fittings[y].root=x;else fittings[x].root=y;
  }
 }
 bool released=false;
 auto fall=[&](int i){
  auto& b=bodies[i];U key=mix(owner*163u+b.base*97u+frame);
  b.asleep=b.pinned=false;b.anchor=-1;b.quiet=b.rest=b.friction=0;
  b.v={.29f*(noise(key)-.5f),-.32f,.29f*(noise(key+1)-.5f)};
  b.roll=(noise(key+2)-.5f)*1.63f;b.spinPitch=(noise(key+3)-.5f)*1.81f;
  signal(Scattering,b.p,b.material,.49f);++looseFixtures;
 };
 for(int i=1;i<fittings.n;i++){
  auto& a=fittings[i];int root=component(i);if(!root)continue;
  released=true;
  if(a.id>=0){
   anchored[a.row]=mx(0,anchored[a.row]-8*volume(a.h));
   changed06(a.id);fall(a.id);
  }else{
   edited(a.row);dropSupport06(-2-a.row);removed[a.row]=1;anchored[a.row]=0;
   int& id=fittings[root].body;if(id<0)id=body(a.row,false);
   attach(id,a.p,a.h,a.row);
  }
 }
 for(int i=1;i<fittings.n;i++){
  int id=fittings[i].body;if(id>=0){seal(id);fall(id);}
 }
 return released;
}
static void step(){
 if(!pendingCount())return;
 Hanging::step();
 bool changed=false;
 int keep=0;
 for(int j=0;j<fixtures.n;j++){
  int owner=fixtures[j];int& at=fixtureDue[owner-63100];
  if(at>frame){fixtures[keep++]=owner;continue;}
  at=0;changed|=freeFixture(owner);
 }
 fixtures.n=keep;
 keep=0;
 for(int i=0;i<furniture.n;i++){
  auto item=furniture[i];
  if(item.due>frame){furniture[keep++]=item;continue;}
  changed|=freeFixture(boxes[item.first].group/100,item.first);
 }
 furniture.n=keep;
 dueRound.n=0;for(int j=0;j<dueList.n;j++)dueRound.add(dueList[j]);dueList.n=0;
 for(int j=0;j<dueRound.n;j++){
  const int i=dueRound[j];auto& a=owners[i];if(!a.due)continue;if(a.due>frame){await(i);continue;}
  // The stump of a fallen building is looked at again once the dust is settling.
  if(mapMode&&a.waves&&moving>2600&&frame-a.due<300){await(i);continue;}
  a.due=0;--queued;changed|=inspect(firstOwner+i,a);
 }
 
 if(changed)updateCounts();
}
// The original contact solver damped all three angular speeds regardless
// of the moment arm. A single corner on flat paving could go to sleep.
// Turn a loaded face into the stationary supporting plane. In a jammed
// pile several contacts can carry an inclined part, so leave those alone.
static bool tip(Rigid& b,const Answer& a){
 if(b.core||a.force>5.8f||dot(b.v,b.v)>12||b.age<.06f)return false;
 V n{0,1,0};
 bool level=a.support< -1||(a.support==-1&&a.struck==-2);
 if(a.support>=0){
  const Rigid& seat=bodies[a.support];
  if(!seat.asleep)return false;
  level=seat.pinned;
  if(!level){
   if(a.count>=3||b.rest>62||b.age>3.8f)return false;
   V up=seat.r.back(n);int d=majorAxis(mag(up));
   n=seat.r.col(d)*(axis(up,d)<0?-1.f:1.f);
   if(n.y<.68f)return false;
   // Slide off the edge of a narrow contact before bracing against a
   // second surface. Never move a fragment after it has gone to sleep.
   V arm=b.p-seat.p;arm.y=0;
   if(a.count==1&&len(arm)>mx(.16f,.63f*mx(seat.ext.x,seat.ext.z))){
    b.v+=norm(arm)*.32f;return true;
   }
  }
 }else if(a.support==-1&&a.struck!=-2)return false;
 if(a.count>=3&&b.rest>36)return false;
 V u=b.r.back(n),score=mag(u);
 for(int k=0;k<3;k++)setAxis(score,k,(axis(score,k)+.12f)/(.048f+axis(b.half,k)));
 int d=majorAxis(score);
 V face=b.r.col(d)*(axis(u,d)<0?-1.f:1.f);
 V torque=cross(face,n);
 float angle=len(torque);if(angle<.008f)return false;
 float gain=mn(12.f,(level?3.28f:2.05f)/angle);
 b.roll=dot(torque,rotation(b.yaw,0).z)*gain;
 b.spinPitch=dot(torque,b.r.x)*gain;
 if(!level)b.spin=torque.y*gain;
 return true;
}
// Redistribute a hard landing into a few independently rolling pieces.
// Partition the actual part in rest space, preserving its full volume and
// inherited angular motion. This is one secondary event per bonded piece.
static void crushPart(V p,V h,const Rigid& parent,int& reuse,float force,U seed,int depth=0){
 int k=majorAxis(h);
 float size=axis(h,k)*2;
 if(depth<3&&size>Materials::get(parent.material).fragmentSize){
  float t=.36f+.28f*noise(seed);
  V left=h;setAxis(left,k,axis(h,k)*t);
  V right=h;setAxis(right,k,axis(h,k)*(1-t));
  crushPart(p-h+left,left,parent,reuse,force,seed*31u+1,depth+1);
  crushPart(p+h-right,right,parent,reuse,force,seed*19u+13,depth+1);return;
 }
 int id=Patch::insertSingle(parent.base,p,h,false,reuse);reuse=-1;
 Patch::remap(id,parent);auto& b=bodies[id];
 b.chip=true;b.freeAt=.052f;
 V arm=b.p-parent.p;arm.y=0;
 V spray=norm(arm+V{.35f*(noise(seed)-.5f),0,.35f*(noise(seed+1)-.5f)});
 float speed=mn(3.75f,force*(.12f+.22f*noise(seed+2)));
 b.v+=spray*speed+V{0,.22f+speed*.32f,0};
 b.roll+=(noise(seed+3)-.5f)*3.1f;
 b.spinPitch+=(noise(seed+4)-.5f)*3.4f;
}
static int crushed,crushedAt;
static bool crush(int i,const Answer& a){
 // Only so many can break again in one tick, and fewer once much is moving.
 if(mapMode){if(crushedAt!=frame){crushedAt=frame;crushed=0;}if(crushed>=(moving>9000?3:moving>3000?10:28))return false;}
 Rigid parent=bodies[i];int m=parent.material;
 if(!building(parent.owner)||!a.floor||parent.core||parent.chip||parent.asleep||parent.pinned||
   parent.age<.22f||!parent.freeAt||parts[parent.first].next>=0||!Materials::get(m).crushSpeed)return false;
 float span=2*longest(parent.half);
 if(span<(m==5?.43f:.70f)||a.force<Materials::get(m).crushSpeed)return false;
 ++crushed;int reuse=i;crushPart(parent.center,parent.half,parent,reuse,a.force,mix(i*193u+frame*19u));
 ++secondary;
 puff({a.impact,clamp(a.force*.043f,.24f,.79f),boxes[parent.base].rgb,U(m)|PuffVisualOnly|262144u,parent.v});
 signal(Scattering,a.impact,m,mn(.99f,.071f*a.force));
 return true;
}
// The existing T shortcut brings down the selected building. Cut a real
// band in each ground bearing, including surviving pieces from prior edits,
// then let inspection decide which parts break free. There is no separate
// shortcut-only animation and no whole-wall rigid body.
static int takeDown(int owner){
 int count=0;
 lastDamage={};
 auto notch=[&](int row,V p,V h,int id){
  const auto& box=boxes[row];
  if((box.flags&256)==0||box.group%100||Patch::immune(row))return;
  float foot=box.p.y-.5f*box.s.y;
  float low=mx(p.y-h.y,foot+.63f),high=mn(p.y+h.y,foot+1.03f);
  if(high-low<.001f)return;
  V wound={p.x,.5f*(low+high),p.z};
  auto event=Patch::event(wound,{.19f,-.71f,.24f},1.43f,.53f,0);
  auto w=Patch::request(row,p,h,wound,event.r,0,false,id,id>=0?bodies[id].first:-1);
  Patch::Leaf cuts[3];Patch::Operation op{w,cuts,0};
  V from=p-h,to=p+h;
  op.strip(from,{to.x,low,to.z});
  op.strip({from.x,low,from.z},{to.x,high,to.z},true);
  op.strip({from.x,high,from.z},to);
  count+=Patch::commit(w,cuts,op.count,event);
 };
 for(int i=0,n=bodies.n;i<n;i++){
  if(noPins06(i)){i+=31;continue;}
  const auto& b=bodies[i];
  if(b.pinned&&b.owner==owner)notch(b.base,b.p,b.half,i);
 }
 for(int j=ownerStart[owner];j<ownerStart[owner+1];j++){
  int row=ownerRows[j];const auto& b=boxes[row];
  if(!removed[row])notch(row,b.p,b.s*.5f,-1);
 }
 if(count){assess();updateCounts();}
 return count;
}
// The repeatable scene uses the public cut path. No command releases a
// building directly. Two intersecting breaches undercut a facade corner.
static int trigger(int owner,V p){
 if(!building(owner))return 0;
 float nearest=1.e8f;V corner{},center{};int n=0;
 for(int k=ownerStart[owner];k<ownerStart[owner+1];k++){
  const auto& b=boxes[ownerRows[k]];
  if(!(b.flags&256)||b.group%100||b.s.y<1.4f)continue;
  center+=b.p;++n;
  if(b.s.x>1.1f||b.s.z>1.1f)continue;
  float d=len(b.p-p);if(d<nearest){nearest=d;corner=b.p;}
 }
 if(!n||nearest>4)return 0;
 center=center/float(n);
 float sx=center.x>corner.x?1.f:-1.f,sz=center.z>corner.z?1.f:-1.f;
 corner.y=p.y;
 int changed=impact(corner+V{sx*.59f,0,sz*.47f},1.94f,{0,.3f,sz*8},.7f,0);
 changed+=impact(corner+V{0,.08f,sz*2.84f},1.62f,{sx*7,0,0},.64f,0);
 return changed;
}
// Stress scenario for the north row of shops. Cut all front piers together
// plus the returns at both corners. The rear and party walls still carry
// their bays, and the result is decided by the normal inspection eight
// fixed ticks later, even when several shopfronts are hit in one tick.
template<class Hit>static int frontage(int owner,Hit cut){
 if(!building(owner))return 0;
 float front=-1.e8f,left=1.e8f,right=-1.e8f;
 int begin=ownerStart[owner],end=ownerStart[owner+1],hits=0;
 for(int i=begin;i<end;i++){
  const auto& b=boxes[ownerRows[i]];
  if((b.flags&256)&&!(b.group%100)&&b.s.y>2.5f)front=mx(front,b.p.z);
 }
 for(int i=begin;i<end;i++){
  const auto& b=boxes[ownerRows[i]];
  if(!(b.flags&256)||b.group%100||b.s.y<2.5f||b.p.z<front-.15f||b.s.x>1.2f)continue;
  hits+=cut({b.p.x,1.72f,b.p.z},1.58f,{0,.4f,-7.2f},.73f,0);
  left=mn(left,b.p.x);right=mx(right,b.p.x);
 }
 if(left<right){
  hits+=cut({left,1.59f,front-2.39f},1.56f,{6.2f,.18f,0},.69f,0);
  hits+=cut({right,1.72f,front-2.54f},1.65f,{-6.2f,.12f,0},.71f,0);
 }
 return hits;
}
static bool report(int owner){
 if(!building(owner))return false;
 auto& a=owners[owner-firstOwner];
 int standing=0,falling=0,resting=0;double intact=0,total=0;
 for(int k=ownerStart[owner];k<ownerStart[owner+1];k++){
  int row=ownerRows[k];const auto& b=boxes[row];if(!(b.group%100)||b.flags&Structure::fixedFlags)continue;
  total+=volume(b.s);intact+=removed[row]?anchored[row]:volume(b.s);
  if(!removed[row])standing++;
 }
 for(int i=0;i<bodies.n;i++){
  const auto& b=bodies[i];if(b.owner!=owner||b.pinned)continue;
  if(b.asleep)++resting;else{
   ++falling;
   if(falling<=12&&b.age>4){
    const auto answer=i<answers.n?answers[i]:Answer{};
    logline("STREET MOTION id=%d owner=%d material=%d p=%.2f/%.2f/%.2f speed=%.4f spin=%.4f age=%.3f rest=%d quiet=%d contacts=%d floor=%d anchor=%d",
     i,owner,b.material,b.p.x,b.p.y,b.p.z,len(b.v),len({b.roll,b.spin,b.spinPitch}),b.age,b.rest,b.quiet,answer.count,int(answer.floor),b.anchor);
   }
  }
 }
 double left=total?intact/total:0;
 bool ok=a.waves&&a.broken&&a.standing&&a.highest>0&&left>.2&&left<.999&&a.largest<=2.13f;
 logline("STREET FRACTURE secondary=%d course_cuts=%d loose_fittings=%d",secondary,tears,looseFixtures);
 logline("STREET BREAK owner=%d tick=%d checks=%d supported=%d lost=%d waves=%d released=%d highest=%d fall_m3=%.3f max_chunk_m=%.3f upper_intact_pct=%.3f intact_rows=%d falling=%d settled=%d vents=%d trails=%d impacts=%d settle_cues=%d sounds=%d/%d/%d/%d partial=%d",
  owner,frame,a.checks,a.standing,a.broken,a.waves,a.releases,a.highest,a.volume,a.largest,100*left,standing,falling,resting,vents,trail,contacts,settles,triggers[0],triggers[1],triggers[2],triggers[3],ok);
 return ok;
}
}
