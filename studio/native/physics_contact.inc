namespace Broadphase {static bool cached;static void transform(int i);}
static void advance(int start,int end){
 for(int ix= start;ix<end;++ix){int i=live06[ix];
  Rigid& b=bodies[i];if(b.asleep)continue;
  b.prev=b.p;b.oldYaw=b.yaw;b.oldTilt=b.tilt;b.oldPitch=b.pitch;b.age+=delta;
  if(b.core){
   auto& w=fronts[b.group];
   // All bonded floors use a single centre, acceleration and orientation.
   // Delaying gravity, or twisting overlapping lanes independently before
   // their joints fail, jams the upper floors against the lower ones.
   // The floor-by-floor front changes the joint failure time (freeAt).
   // A local bearing tear travels upwards. The lower bay leaves first,
   // then the storey above tips into the exposed gap.
   float age=StreetBreak::building(b.owner)?mx(0,b.age-b.delay):b.age;
   float tt=age*age,slope=2*age;
   float rate=w.pitch,dt2=tt,rateTime=slope;
   if(w.eccentric){
    rate*=1.52f;dt2=tt+.5f*age;rateTime=slope+.5f;
   }
   float rotZ=-w.lean.x*rate,rotX=w.lean.z*rate;
   if(rotZ==0&&rotX==0)rotZ=w.pitch;
   b.tilt=rotZ*dt2;b.pitch=rotX*dt2;b.yaw=w.yaw*tt;
   b.roll=rotZ*rateTime;b.spinPitch=rotX*rateTime;b.spin=w.yaw*slope;
   b.r=rotation(b.yaw,b.tilt,b.pitch);b.p=w.pivot+b.r.turn(b.center-w.pivot);b.p.y-=6.5f*tt;
   b.v=(b.p-b.prev)/delta;
   if(b.age>=b.freeAt){
    b.core=false;
    U k=i*973u;
    V out=norm(V{b.p.x-w.pivot.x,0,b.p.z-w.pivot.z});
    bool street=StreetBreak::building(b.owner);
    if(street){
     V side={w.lean.z,0,-w.lean.x};
     out=norm(out*.74f+w.lean*1.06f+side*((noise(k+41)-.5f)*1.89f));
    }
    // Redirect a fraction of the downward momentum as a storey sheds
    // its outer panels. Heavy plates retain more of the original motion.
    float speed=mx(0,-b.v.y),fragile=b.material==5?1.32f:1.f;
    float share=fragile*(.12f+.53f*noise(k))/(1.f+.21f*__builtin_sqrtf(b.mass));
    if(street)share=mn(.79f,share+.16f);
    b.v+=out*((street?1.05f:.37f)+speed*share);b.v.y+=speed*(1.f-__builtin_sqrtf(1-share*share));
    float tumble=clamp(1.2f/(1.f+b.mass*.25f),.085f,1);
    b.spin+=(noise(k+3)-.5f)*4.4f*tumble;b.roll+=(noise(k+9)-.5f)*5.2f*tumble;
    b.spinPitch+=(noise(k+8)-.5f)*4.3f*tumble;
   }
  }else{
   b.v.y-=13*delta;b.p+=b.v*delta;
   b.tilt+=b.roll*delta;b.yaw+=b.spin*delta;b.pitch+=b.spinPitch*delta;b.r=rotation(b.yaw,b.tilt,b.pitch);
  }
  b.ext=b.r.extent(b.half);
  if(Broadphase::cached)Broadphase::transform(i);
 }
}
struct Cell {int x,y,z;};
struct Run {Cell lo,hi;};
struct Entry {Cell c;int body,next,prev,sibling;};
static Pool<Entry> entries;
static Pool<Run> ranges;
static int heads[65536];
static U address(Cell c){return (U(c.x)*73856093u^U(c.y)*19349663u^U(c.z)*83492791u)&65535;}
static Cell cell(V p){return {fl(p.x*.25f),fl(p.y*.25f),fl(p.z*.25f)};}
template<class F>static void visit(Run r,F fn){
 for(int z=r.lo.z;z<=r.hi.z;z++)for(int y=r.lo.y;y<=r.hi.y;y++)for(int x=r.lo.x;x<=r.hi.x;x++)fn(Cell{x,y,z});
}
// Cache static narrow-phase lists in 16 m tiles, each with 64 subcells.
// A reset restores previously removed rows and invalidates the cache.
// Removed rows between releases are checked against the live removal bit.
struct Tile {Cell c;int row[64];int next,made,used;};
constexpr int tileMost=4096,refMost=3<<20;
struct Link {int row,next;};
static Tile tiles[tileMost];
static int tilesUsed,lookup[4096];
static Pool<Link> refs;
static int freeRef,freeTile,making=1,renewAt;
static void forget(){
 for(auto& i:lookup)i=0;
 tilesUsed=refs.n=freeRef=freeTile=renewAt=0;++making;
 // Room for all of them at once: growing it in the middle of a fall takes time.
 if(mapMode)refs.need(refMost+4096);
}
// A lot of rows have gone. Lists that still name them stay right, since every
// row is looked up before it is touched, but they are longer than they need be.
// So on a map they are renewed a few at a time instead of all in one step.
static void invalidate(){
 if(mapMode){++making;return;}
 forget();
}
static Cell parent(Cell c){return {c.x>>2,c.y>>2,c.z>>2};}
static int slot(Cell c){return (c.x&3)+((c.y&3)<<2)+((c.z&3)<<4);}
static Tile* findTile(Cell c){
 for(int i=lookup[address(c)&4095];i;i=tiles[i-1].next){
  auto& t=tiles[i-1];if(t.c.x==c.x&&t.c.y==c.y&&t.c.z==c.z)return &t;
 }
 return nullptr;
}
static int refer(int row,int next){
 if(!freeRef)return refs.add({row,next})+1;
 const int at=freeRef;freeRef=refs[at-1].next;refs[at-1]={row,next};return at;
}
static void list(Tile& item){
 const Cell c=item.c;item.made=making;
 V from{c.x*16.f,c.y*16.f,c.z*16.f},to=from+V{16,16,16};
 query(from+V{8,8,8},{8,8,8},[&](int row){
  const auto& s=boxes[row];V h=s.s*.5f;
  auto lo=cell(most(from,s.p-h)),hi=cell(least(to-V{.001f,.001f,.001f},s.p+h));
  visit({lo,hi},[&](Cell sub){
   int& node=item.row[slot(sub)];node=refer(row,node);
  });
 });
}
static void cache(Cell c){
 if(Tile* known=findTile(c)){known->used=frame;return;}
 if((tilesUsed>=tileMost&&!freeTile)||(refs.n>refMost&&!freeRef))return;
 int& key=lookup[address(c)&4095];int at=freeTile;
 if(at)freeTile=tiles[at-1].next;else at=++tilesUsed;
 auto& item=tiles[at-1];item={};item.c=c;item.used=frame;item.next=key;key=at;list(item);
}
static void unlist(Tile& t){
 for(int& first:t.row)while(first){const int n=refs[first-1].next;refs[first-1].next=freeRef;freeRef=first;first=n;}
}
static void renew(int most){
 for(int k=0;k<tilesUsed&&k<512&&most>0;k++){
  if(renewAt>=tilesUsed)renewAt=0;
  const int at=++renewAt;Tile& t=tiles[at-1];if(!t.made)continue;
  // Nothing has moved there for a while: give the place up.
  if(t.used<frame-150){
   unlist(t);int* link=&lookup[address(t.c)&4095];while(*link!=at)link=&tiles[*link-1].next;*link=t.next;
   t.made=0;t.next=freeTile;freeTile=at;--most;continue;
  }
  if(t.made==making)continue;
  unlist(t);list(t);--most;
 }
}
template<class F>static void localQuery(V p,V h,F fn){
 Run r{cell(p-h),cell(p+h)};
 Cell lo=parent(r.lo),hi=parent(r.hi);
 bool good=true;visit({lo,hi},[&](Cell c){if(!findTile(c))good=false;});
 if(!good){query(p,h,fn);return;}
 visit(r,[&](Cell c){
  auto& t=*findTile(parent(c));
  for(int cur=t.row[slot(c)];cur;cur=refs[cur-1].next){
   int row=refs[cur-1].row;if(removed[row])continue;
   const auto& s=boxes[row];V e=s.s*.5f;
   if(!together(p-s.p,e+h))continue;
   Cell base=cell(s.p-e);
   if((r.lo.x<c.x&&base.x<c.x)||(r.lo.y<c.y&&base.y<c.y)||(r.lo.z<c.z&&base.z<c.z))continue;
   fn(row);
  }
 });
}
namespace Broadphase {
// During an active collapse the same part can be tested against dozens of
// neighbours. Transform it once in the lane that owns its rigid body. Part
// chains are disjoint and remain immutable until the solve barrier.
struct Bound {V center,extent;};
static Pool<Bound> transformed;
static void transform(int i){
 const Rigid& b=bodies[i];
 int left=b.lane>=StreetBreak::sectionLane&&!b.pinned?StreetBreak::bearers:1<<30;
 for(int k=b.first;k>=0&&left--;k=parts[k].next){
  const Part& p=parts[k];transformed[k]={world(b,p),b.r.extent(p.h)};
 }
}
template<bool Cache>static Bound bounds(int index,const Rigid& b,const Part& p){
 if constexpr(Cache)return transformed[index];
 return {world(b,p),b.r.extent(p.h)};
}
}
#include "grid06.inc"
// Separating axis test including all nine pairs of box edges.
static bool intersect(V d,const Basis& a,V h,const Basis& r,V k,V& n,float& depth){
 depth=1.e8f;
 auto test=[&](V v){
  float length2=dot(v,v);if(length2<.000001f)return true;
  float side=dot(d,v),dist=dot(mag(a.back(v)),h)+dot(mag(r.back(v)),k)-ab(side);
  if(dist<=0)return false;
  if(dist*dist<depth*depth*length2){
   float inv=1.f/__builtin_sqrtf(length2);
   depth=dist*inv;n=v*(side<0?-inv:inv);
  }
  return true;
 };
 for(int i=0;i<3;i++)if(!test(a.col(i))||!test(r.col(i)))return false;
 for(int i=0;i<3;i++)for(int j=0;j<3;j++)if(!test(cross(a.col(i),r.col(j))))return false;
 return true;
}
// Sections and lumps of a fallen building meet through their largest parts.
static int bearing(const Rigid& b){return b.lane>=StreetBreak::sectionLane&&!b.pinned?StreetBreak::bearers:1<<30;}
static void constrain(const Rigid& b,Answer& a,V n,float depth,int other,int row,V at,V extent){
 // A section still bound to its neighbours is let go only by what it falls on.
 if(b.core&&b.lane>=StreetBreak::sectionLane){
  const float closing=dot((other<0||bodies[other].asleep?V{}:bodies[other].v)-b.v,n);
  if(n.y<.45f||closing<mx(2.4f,-.62f*b.v.y))return;
 }
 // Tiny intersections are common at the fracture seam. A projecting
 // trim edge on its own cannot arrest a whole storey pulling away.
 if(b.core&&fronts[b.group].eccentric){
  bool parent=other>=0?bodies[other].owner==b.owner:row>=0&&int(boxes[row].group/100)==b.owner;
  if(parent&&b.age<.28f&&depth<.10f&&dot(n,b.v)>-1.4f)return;
 }
 bool fixed=other<0||bodies[other].asleep;
 float share=fixed?1.f:bodies[other].mass/(b.mass+bodies[other].mass);
 V v=fixed?V{}:bodies[other].v;
 float speed=dot(v-b.v,n),approach=dot(v-a.velocity,n);
 ++a.count;
 // A near-vertical side contact cannot carry the weight of a pile.
 if(n.y>.55f){
  // When several faces touch, prefer a support that is already rooted.
  if(!a.floor||other<0||(fixed&&a.support>=0&&!bodies[a.support].asleep))
   a.support=other<0&&row>=0?-2-row:other;
  a.floor=true;
 }
 if(speed>a.force){
  a.force=speed;a.normal=n;a.struck=row;a.wake=other;
  // Use the touching constituent. The centre of an assembly can be
  // metres away, or over a hole in the adjacent roof.
  a.impact=at-n*dot(mag(n),extent);
  if(row>=0){
   const auto& src=boxes[row];V h=src.s*.5f;
   a.impact=least(most(a.impact,src.p-h),src.p+h);
  }else if(other>=0&&bodies[other].pinned){
   auto& t=bodies[other];a.impact=least(most(a.impact,t.p-t.ext),t.p+t.ext);
  }
 }
 if(approach>0){
  float bounce=speed>3.f?mn(speed*(b.material==4?.26f:.15f),2.9f):0;
  a.velocity+=n*((approach+bounce)*share);
 }
 if(speed>1.5f||depth>.08f)a.release=true;
 a.offset+=n*(mn(depth,other>=0?.17f:.28f)*share);
}
#ifdef LONDON_PLUS
// Defined after Terrain's storage in terrain.inc. The ordinary static
// cache is immutable and continues to hold the original source row IDs.
template<class F>static void soilQuery(V p,V h,F fn);
#endif
template<bool Cache>static void solveContacts(int start,int end){
 for(int ix=start;ix<end;ix++){int i=live06[ix];
  const auto& b=bodies[i];Answer& a=answers[i];a={};
  if(b.asleep)continue;
  a.wake=a.support=a.struck=-1;a.velocity=b.v;
  if(b.core&&StreetBreak::building(b.owner)&&b.age<=b.delay)continue;
  V step=b.p-b.prev;
  float minY=-1.e7f;int foundation=-1;
  V scan=b.p-step*.5f,bounds=b.ext+mag(step)*.5f;
  auto staticContact=[&](int row,const Box& s){
   V h=s.s*.5f;
   int left=bearing(b);
   for(int k=b.first;k>=0&&left--;k=parts[k].next){
    auto& m=parts[k];auto box=Broadphase::bounds<Cache>(k,b,m);
    V d=box.center-s.p,e=box.extent+h,n;float depth;
    if(ab(d.x)>=e.x||ab(d.z)>=e.z)continue;
    if(!s.group&&(s.flags&255)==1&&e.y>d.y&&(d.y>=0||d.y-step.y>=e.y-.002f)){
     bool bearing=ab(d.x)+e.x-h.x<h.x&&ab(d.z)+e.z-h.z<h.z;
     if(!bearing&&s.s.y>.55f){
      // A deep London soil row becomes adjacent narrow columns after a
      // cut. A body wider than a column will never fit wholly inside one.
      // Its lowest oriented point still has a unique supporting surface.
      // Resolve vertically there before SAT can choose the buried side
      // of a column and let a trapped body fall between neighbouring cells.
      auto low=[](float y,float r){return y>0?-r:y<0?r:0.f;};
      V sole=box.center+b.r.turn({low(b.r.x.y,m.h.x),low(b.r.y.y,m.h.y),low(b.r.z.y,m.h.z)});
      bearing=ab(sole.x-s.p.x)<=h.x+.00013f&&ab(sole.z-s.p.z)<=h.z+.00013f;
     }
     if(bearing){
      constrain(b,a,{0,1,0},e.y-d.y,-1,row,box.center,box.extent);
      if(e.y-d.y>minY){minY=e.y-d.y;foundation=-2-row;}continue;
     }
    }
    if(step.y<-.08f&&d.y<e.y&&d.y-step.y>=e.y-.002f){
     // Include a fast sweep through thin floor plates.
     V probe=d;probe.y=e.y-.003f;
     if(intersect(probe,b.r,m.h,flat,h,n,depth)&&n.y>.55f){
      constrain(b,a,{0,1,0},e.y-d.y,-1,row,box.center,box.extent);
      if(e.y-d.y>minY){minY=e.y-d.y;foundation=-2-row;}continue;
     }
    }
    if(ab(d.y)<e.y&&intersect(d,b.r,m.h,flat,h,n,depth)){
     constrain(b,a,n,depth,-1,row,box.center,box.extent);
     if(n.y>.99f&&depth>minY){minY=depth;foundation=-2-row;}
    }
   }
  };
  localQuery(scan,bounds,[&](int row){
   if(b.group>=slipping&&b.age<.4f)return;
#ifdef LONDON_PLUS
   if(Terrain::ignore(row))return;
#endif
   staticContact(row,boxes[row]);
  });
#ifdef LONDON_PLUS
  // A raised lip or lowered thin turf can be outside the old box and
  // even outside its original grid cells. Query it independently.
  soilQuery(scan,bounds,staticContact);
#endif
  if(Mound::count){
   int left=bearing(b);
   for(int k=b.first;k>=0&&left--;k=parts[k].next){
    const V q=Mound::lowest(b,parts[k]);float y;V n;
    if(!Mound::top(q.x,q.z,y,&n))continue;const float depth=y-Mound::sunk-q.y;
    if(depth>0&&depth<1.6f+ab(step.y))constrain(b,a,n,mn(depth,.3f)*n.y,-1,-2,q+V{0,dot(mag(V{0,1,0}),b.r.extent(parts[k].h)),0},b.r.extent(parts[k].h));
   }
  }
  if(b.p.y-b.ext.y< -128.f){
   minY=mx(minY,b.ext.y-b.p.y-128.f);constrain(b,a,{0,1,0},minY,-1,-1,b.p,b.ext);
  }
  auto r=ranges[i];
  visit(r,[&](Cell c){
   Dense06::each(c,b,[&](int e){
    auto& link=entries[e-1];int j=link.body;
    if(j==i||link.c.x!=c.x||link.c.y!=c.y||link.c.z!=c.z)return;
    auto lo=ranges[j].lo;
    // Resolve once per directed pair at the first shared cell.
    if((r.lo.x<c.x&&lo.x<c.x)||(r.lo.y<c.y&&lo.y<c.y)||(r.lo.z<c.z&&lo.z<c.z))return;
    auto& t=bodies[j];
    if(!b.core&&b.age<b.freeAt&&removed[b.base]==2&&(b.base==t.base||(!t.pinned&&b.age==t.age&&t.freeAt==b.freeAt&&removed[t.base]==2)))return;
    if(b.group>=slipping&&b.group==t.group&&!t.asleep&&b.age<b.freeAt)return;
    if((b.core&&t.core&&b.group==t.group)||!together(b.p-t.p,b.ext+t.ext))return;
    float deepest=0;V direction{},surface{},size{};
    int left=bearing(b);const int others=bearing(t);
    for(int k=b.first;k>=0&&left--;k=parts[k].next){
     auto& m=parts[k];auto box=Broadphase::bounds<Cache>(k,b,m);
     V p=box.center,h=box.extent;
     if(!together(p-t.p,h+t.ext))continue;
     int more=others;
     for(int q=t.first;q>=0&&more--;q=parts[q].next){
      auto& u=parts[q];auto other=t.asleep?Broadphase::bounds<false>(q,t,u):Broadphase::bounds<Cache>(q,t,u);
      V d=p-other.center,n;float depth;
      if(together(d,h+other.extent)&&intersect(d,b.r,m.h,t.r,u.h,n,depth))
       if(depth>deepest){deepest=depth;direction=n;surface=p;size=h;}
     }
    }
    if(deepest>0)constrain(b,a,direction,deepest,j,-1,surface,size);
   });
  });
  if(a.count>1)a.offset=a.offset*(.88f/a.count);
  // Damp small contact corrections in compressed piles. Don't let a
  // depenetration step throw a wedged body against the opposite wall.
  // A single vertical face is not a compressed pile. Damping free fall
  // here gave loose masonry a 0.385 m/s terminal speed down the facade.
  bool sliding=!a.floor;
  if(!sliding&&b.friction>=10&&a.count&&a.force<4.5f){
   float size=len(a.offset);if(size>.018f)a.offset=a.offset*(.018f/size);
   a.velocity=a.velocity*.64f;
  }
  if(minY>0){
   a.offset.y=mx(a.offset.y,minY);a.velocity.y=mx(0,a.velocity.y);a.support=foundation;
  }
 }
}
#ifdef PHYS_TIMINGS
static double advanceMs,indexMs,solveMs;
#endif
static void solve(int start,int end){
 if(Broadphase::cached)solveContacts<true>(start,end);
 else solveContacts<false>(start,end);
}
#ifdef LONDON_PLUS
// A cut slab can be lower than the original box, or higher at a raised
// rim. Only the rebuilt pieces can actually carry a resting body.
static int terrainSupport06(const Rigid& b,int only){
 V skin{.016f,.016f,.016f};
 for(int k=b.first;k>=0;k=parts[k].next){
  const Part& a=parts[k];V p=world(b,a),half=a.h+skin;
  int match=-1;
  soilQuery(p,b.r.extent(half),[&](int row,const Box& s){
   if(match>=0||(only>=0&&row!=only)||s.p.y>b.p.y)return;
   V n;float depth;
   if(intersect(p-s.p,b.r,half,flat,s.s*.5f,n,depth))match=row;
  });
  if(match>=0)return match;
 }
 return -1;
}
#endif
// Do not let two falling pieces put each other to sleep. Verify the
// final pose, including the last contact correction, and root the sleep
// chain in an immobile support before committing to it.
static bool restingContact(const Rigid& b){
 if(b.anchor==-1)return b.p.y-b.ext.y<-127.96f||Mound::carries(b);
 V skin{.004f,.004f,.004f},n;float depth;
 if(b.anchor<-1){
  int row=-2-b.anchor;if(removed[row])return false;
  #ifdef LONDON_PLUS
  if(Terrain::ignore(row))return terrainSupport06(b,row)>=0;
  #endif
  const auto& s=boxes[row];
  for(int k=b.first;k>=0;k=parts[k].next){
   auto& a=parts[k];
   if(intersect(world(b,a)-s.p,b.r,a.h+skin,flat,s.s*.5f,n,depth)&&n.y>.55f)return true;
  }
  return false;
 }
 auto& t=bodies[b.anchor];if(!t.asleep)return false;
 for(int k=b.first;k>=0;k=parts[k].next){
  auto& a=parts[k];V p=world(b,a);
  for(int q=t.first;q>=0;q=parts[q].next){
   auto& other=parts[q];
   if(intersect(p-world(t,other),b.r,a.h+skin,t.r,other.h,n,depth)&&n.y>.55f)return true;
  }
 }
 return false;
}
static bool rooted(Rigid& b,int index){
 if(restingContact(b))return true;
 if(b.quiet<12||b.rest<10)return false;
 // A pile often touches several supports. Recheck current contacts rather
 // than requiring the last solver pair to be the one carrying its weight.
 int saved=b.anchor;
 bool anchored=false;
 localQuery(b.p,b.ext+V{.02f,.02f,.02f},[&](int row){
  if(anchored||boxes[row].p.y>b.p.y)return;
  #ifdef LONDON_PLUS
  if(Terrain::ignore(row))return;
  #endif
  b.anchor=-2-row;anchored=restingContact(b);
 });
 #ifdef LONDON_PLUS
 if(!anchored&&b.p.y-b.ext.y<1.f){
  int row=terrainSupport06(b,-1);
  if(row>=0){b.anchor=-2-row;anchored=true;}
 }
 #endif
 if(!anchored)visit(ranges[index],[&](Cell c){
  for(int e=heads[address(c)];e&&!anchored;e=entries[e-1].next){
   int j=entries[e-1].body;auto& t=bodies[j];
   if(!t.asleep||t.p.y-t.ext.y>b.p.y||!together(b.p-t.p,b.ext+t.ext+V{.02f,.02f,.02f}))continue;
   b.anchor=j;anchored=restingContact(b);
  }
 });
 if(!anchored)b.anchor=saved;return anchored;
}
// Wedged between others that lie still, with no one of them squarely beneath.
static bool settled(Rigid& b,const Answer& a){
 if(a.wake>=0&&bodies[a.wake].asleep){b.anchor=a.wake;return true;}
 if(a.support>=0?bodies[a.support].asleep:a.support<-1&&!removed[-2-a.support]){b.anchor=a.support;return true;}
 if(a.struck>=0&&!removed[a.struck]){b.anchor=-2-a.struck;return true;}
 return false;
}
// Called after the contact workers join, independently of the visual dust
// budget. force is the closing speed along the normal, so a sideways slam
// counts but fast travel tangential to a wall contributes no energy.
static void recordLanding(int i,const Rigid& b,const Answer& a){
 if(a.wake<0&&a.struck==-1)return; // out-of-world catch plane
 if(b.friction>=10&&a.force<4.5f)return;
 float mass=b.mass;
 bool chip=b.chip;
 if(a.wake>=0){
  const Rigid& other=bodies[a.wake];
  Answer empty{};
  const Answer& peer=(pages[a.wake/32].awake&(1u<<(a.wake%32)))?answers[a.wake]:empty;
  // The solver checks both directions. Only skip a duplicate when this
  // pair was also the other body's strongest contact. A sleeping body has
  // a zeroed answer, even when its index or ours is zero.
  if(peer.count&&peer.wake==i&&(peer.force>a.force||(peer.force==a.force&&a.wake<i)))return;
  if(!other.asleep||peer.count){
   mass*=other.mass/(mass+other.mass);
   chip|=other.chip;
  }
 }
 // The rigid solver gives even a tiny chip a minimum mass for stability.
 // Keep the aggregate of many chips below a comparable slab impact.
 float energy=mass*a.force*a.force*(chip?.12f:1.f);
 if(energy<.4f)return;
 LandingSound* weakest=landings;
 for(auto& s:landings){
  if(!s.count){s={a.impact,energy,energy,b.material,1};return;}
  V d=s.at-a.impact;
  if(dot(d,d)<=16.f*16.f){
   s.energy+=energy;++s.count;
   // Keep one contrasting material per cluster without allocating a
   // separate landing for every chip. A new leader displaces the old one.
   if(LandingSound::family(b.material)!=LandingSound::family(s.material)){
    if(energy>s.peak){s.secondPeak=s.peak;s.secondMaterial=s.material;}
    else if(energy>s.secondPeak){s.secondPeak=energy;s.secondMaterial=b.material;}
   }
   if(energy>s.peak){s.at=a.impact;s.peak=energy;s.material=b.material;}
   return;
  }
  if(s.energy<weakest->energy)weakest=&s;
 }
 // Preserve distinct source positions even at capacity.
 if(energy>weakest->energy)*weakest={a.impact,energy,energy,b.material,1};
}
// Milliseconds spent on breaking up, motion, grid, contacts, results and lists.
static double spent[6];
void tick(float dt){
 ++frame;contacts=0;double clock=now();
 auto lap=[&](int k){const double t=now();spent[k]+=1000*(t-clock);clock=t;};
 #ifdef TEST_NATIVE06
 double structureStart=now();
 #endif
 stepStructure();stepCuts();Structure::exhaust06();
 #ifdef TEST_NATIVE06
 Monitor06::frame.structure+=1000*(now()-structureStart);
 #endif
 lap(0);
 if(mapMode){Mound::step();Mound::review();}
 lap(5);
 #ifdef STREET_KIT
 Terrain::reindex06();
 #endif
 if(moving==0||dt<=0)return;
 delta=dt;int count=live06.n;
 answers.need(bodies.n);answers.n=bodies.n;
 Broadphase::cached=moving>=1800&&parts.n<=524288;
 if(Broadphase::cached){Broadphase::transformed.need(parts.n);Broadphase::transformed.n=parts.n;}
#ifdef PHYS_TIMINGS
 double t=now();
 parallel(count,64,advance);advanceMs=1000*(now()-t);t=now();
 indexBodies();Dense06::prepare();indexMs=1000*(now()-t);t=now();
 parallel(count,12,solve);solveMs=1000*(now()-t);
 #ifdef TEST_NATIVE06
 Monitor06::frame.advance+=advanceMs;Monitor06::frame.index+=indexMs;Monitor06::frame.solve+=solveMs;
 #endif
#else
 parallel(count,64,advance);lap(1);indexBodies();Dense06::prepare();lap(2);parallel(count,12,solve);lap(3);
#endif
 const int load=StreetBreak::active?0:moving>12000?2:moving>3600?1:0;
 int dust=0,plumes=0,trails=0,tails=0;bool smoky=false;
 // On a map one great cloud stands for what lands and what comes down, and only
 // a fair sample of the pieces raise a puff of their own.
 static float landed,falling;static V landAt[3],landFrom[3],fallAt[2],fallBy[2];
 const float share=mapMode&&count>260?260.f/count:1.f;
 auto sampled=[&](int i,U salt){return share>=1||noise(U(i)*173u+U(frame)*37u+salt)<share;};
 #ifdef STREET_KIT
 int hardRow=-1;V hardPoint{};float hardEnergy=1200.f;
 #endif
 for(int ix=0;ix<count;ix++){int i=live06[ix];
  auto& b=bodies[i];if(b.asleep)continue;
  auto& a=answers[i];contacts+=a.count;
  bool local=StreetBreak::building(b.owner);
  if(local&&b.freeAt>0&&!b.chip&&b.v.y<-3.f&&b.age<2.8f){
   if(b.mass>.14f&&b.v.y<-4.2f){
    #ifdef LONDON_PLUS
    if(b.owner>=70000)StreetBreak::partSeam(b);
    #endif
    StreetBreak::signal(StreetBreak::Descending,b.p,b.material,clamp(-b.v.y*.047f+b.mass*.28f,.11f,.97f),b.v);
    if(mapMode){const float w=b.mass*-b.v.y;falling+=w;for(int q=0;q<2;q++)if(noise(U(i)*61u+U(frame)*29u+q*7u)*falling<w){fallAt[q]=b.p;fallBy[q]=b.v;}}
    if((frame+i*3)%11==0&&trails<16&&sampled(i,3)){
     ++trails;
     puff({b.p,.22f+.19f*noise(i),boxes[b.base].rgb,PuffVisualOnly|262144u|U(b.material),b.v*.59f});
     ++StreetBreak::trail;
    }
   }
  }
  // What is thrown clear draws its own dust after it, the big pieces most, and
  // black smoke where something burnt. Small ones are only seen to fly.
  if(mapMode&&b.chip&&!a.count&&tails<9&&b.age<3.2f&&(frame+i*5)%(b.mass>.7f?3:6)==0){
   const float quick=dot(b.v,b.v),wide=longest(b.half);
   if(quick>42&&wide>.22f&&uproar>.3f&&sampled(i,9)){
    const float dusty=Materials::ways(b.material).dust;const bool fiery=Structure::burnt(b.p);
    if((dusty>.1f&&!fiery)||(fiery&&wide>.34f&&!smoky&&(frame+i)%4<2)){++tails;smoky|=fiery;puff({b.p,fiery?clamp(.08f+.12f*wide,.1f,.26f):clamp(.12f+.34f*wide,.15f,.7f)*(.5f+.5f*dusty),fiery?0x4b4640:boxes[b.base].rgb,PuffVisualOnly|1048576u|(fiery?1u:3u),b.v*.16f+V{0,.4f,0}});}
   }
  }
  if(trackLandings&&a.force>2.f)recordLanding(i,b,a);
  #ifdef STREET_KIT
  // Use the strongest actual downward contact of this step. The normal
  // speed excludes fast lateral scraping and the mass gate rejects chips.
  if(a.struck>=0&&a.force>14.f&&a.normal.y>.8f&&!b.chip&&b.mass>=1.4f){
   float energy=mn(b.mass,16.f)*a.force*a.force;
   const auto& src=boxes[a.struck];
   if(energy>hardEnergy&&(Terrain::paved06(src)||(!src.group&&(src.flags&255)==1))){
    hardEnergy=energy;hardRow=a.struck;hardPoint=a.impact;
   }
  }
  #endif
  if(a.count&&a.force<4.5f&&dot(a.velocity,a.velocity)<6.25f){
   ++b.friction;
   if(b.friction>=10){b.spinPitch*=.75f;b.roll*=.75f;b.spin*=.75f;}
  }else b.friction=0;
  bool peel=b.core&&(a.release||a.floor);
  if(peel&&fronts[b.group].eccentric&&a.force<2.f&&b.age<.34f&&b.p.y>fronts[b.group].pivot.y+3.f&&len(a.offset)<.08f){
   // Keep the first angular impulse on glancing contacts. Higher-energy
   // contacts still release the actual subassembly immediately.
   peel=false;b.rest=b.quiet=0;
  }
  if(peel)b.core=false;
  b.p+=a.offset;b.v=a.velocity;
  if(peel){
   auto& w=fronts[b.group];V out=norm(V{b.p.x-w.pivot.x,0,b.p.z-w.pivot.z});
   if(local)out=norm(out+w.lean*.79f);
   float e=mn(10.f,mx(-b.v.y,a.force)*.51f),fraction=noise(i*127u);
   b.v+=out*(e*(.22f+.75f*fraction));b.v.y+=mx(-b.v.y,0)*.09f*fraction;
   b.roll+=(noise(177u*i)-.5f)*3.6f;b.spin+=(noise(51u*i)-.5f)*3.5f;
  }
  // Contacts in a compressed pile may alternate sides every tick. Let
  // these settle only while still supported and within a small envelope.
  V drift=b.p-b.restPoint;
  if(dot(drift,drift)>.0144f||dot(b.v,b.v)>3.2f||a.force>2.f||!a.count){
   b.restPoint=b.p;b.quiet=0;
  }else ++b.quiet;
  if(a.floor){
   if(a.support<0||b.v.y>-1.3f){
    float drag=b.rest<10?.95f:Materials::get(b.material).drag;
    b.v.x*=drag;b.v.z*=drag;b.spinPitch*=drag;b.roll*=drag;b.spin*=drag;
   }
   b.anchor=a.support;b.rest+=2;
   bool tipping=local&&StreetBreak::tip(b,a);
   if(!tipping&&((b.rest>=20&&dot(b.v,b.v)<.14f)||(b.rest>72&&dot(b.v,b.v)<1.f)||b.quiet>=25)&&(rooted(b,i)||(mapMode&&b.quiet>60&&settled(b,a)))&&!(mapMode&&StreetBreak::lodged(b))){
    b.asleep=true;b.v={};b.spinPitch=b.spin=b.roll=0;
    if(b.anchor>=0)b.restPoint=bodies[b.anchor].p;
    if(local){
     if(mapMode&&!b.vehicle&&b.owner>=70000&&noise(U(i)*977u+U(b.base))<StreetBreak::ground(b)){Mound::swallow(i,1);continue;}
     if(mapMode&&Mound::judge(i))continue;
     StreetBreak::signal(StreetBreak::Scattering,b.p,b.material,.19f+mn(.67f,b.mass*.89f));
     ++StreetBreak::settles;
    }
   }
  }else if(a.count&&b.rest>0&&dot(b.v,b.v)<1.f)b.rest--;
  else b.rest=0;
  if(mapMode&&local&&a.floor&&a.force>5){const float w=b.mass*a.force;landed+=w;for(int q=0;q<3;q++)if(noise(U(i)*31u+U(frame)*17u+q*5u)*landed<w){landAt[q]=a.impact;landFrom[q]=b.group>=0&&b.group<fronts.n?fronts[b.group].pivot:b.p-b.v;}}
  if(a.floor&&a.force>9&&b.mass>(local?.42f:1.2f)&&(mapMode?plumes<6&&sampled(i,1):streetMode||plumes<3)){
   // Pressure rolls out along the ground, following the landing's tangent.
   V sweep=b.v-a.normal*dot(a.normal,b.v);
   if(len(sweep)<1)sweep={noise(i)*2-1,0,noise(i+5)*2-1};
   float power=clamp(a.force*.033f+b.mass*.024f,.43f,1.f);
   puff({a.impact,power,boxes[b.base].rgb,U(b.material)|PuffVisualOnly|131072u|(local?262144u:0u),norm(sweep)*(16*power)});
   ++plumes;
  }
  if(a.force>5.f&&(!mapMode||longest(b.half)>.09f)&&(mapMode?dust<18&&sampled(i,2):streetMode||dust<16-3*load)){
   const auto& src=boxes[b.base];
   puff({a.impact,mn(1.f,a.force*.056f)*(mapMode?clamp(longest(b.half)*2.2f,.25f,1):1.f),src.rgb,(src.flags&255)|PuffVisualOnly|(local?262144u:0u),b.v*.41f+a.normal*mn(8.f,a.force*.24f)});
   if(local)++StreetBreak::contacts;
   dust++;
  }
 }
 if(mapMode){
  {puffClock=frame;const float stir=landed*.2f+falling*.12f;uproar=mx(uproar*.985f,clamp((stir-40)/160.f,0,1));
  }
  if(frame%5==0){
   if(landed>9&&uproar>.12f){
    // A house raises one cloud at a time, a tower three, and larger ones.
    const float power=clamp(.10f+.047f*__builtin_sqrtf(landed),.16f,3.1f);if(power>.4f)Live::Crowd::alarm(landAt[0],22+26*power,2);if(power>1.3f){slammed=power;slamAt=landAt[0];}
    for(int q=0;q<(power>1.5f?3:power>.85f?2:1);q++){
     V out{landAt[q].x-landFrom[q].x,0,landAt[q].z-landFrom[q].z};out=norm(out+V{noise(U(frame)+q*3u)*2-1,0,noise(U(frame)+7u+q*3u)*2-1}*mx(1.f,.45f*len(out)));
     puff({landAt[q]+V{0,.35f,0},power,0x8b8072,PuffVisualOnly|1048576u|3u,out*(3.5f+9.5f*mn(power,1.7f))});
    }
   }
   landed=0;
  }
  if(frame%8==3){
   if(falling>60&&uproar>.12f){const float power=clamp(.07f+.015f*__builtin_sqrtf(falling),.14f,2.7f);if(power>.7f){rushing=power;rushAt=fallAt[0];}for(int q=0;q<(power>1?2:1);q++)puff({fallAt[q],power,0x94897a,PuffVisualOnly|1048576u|3u,V{fallBy[q].x*.5f,fallBy[q].y*.34f,fallBy[q].z*.5f}});}
   falling=0;
  }
 }
 // Wake only after every velocity has committed. Traversal order never
 // depends on lane scheduling. Dynamic storage may grow in the last pass.
 for(int ix=0;ix<count;ix++){int i=live06[ix];
  auto& a=answers[i];auto& b=bodies[i];
  if(a.count&&a.wake>=0&&a.force>6.f){
   auto& t=bodies[a.wake];
   if(t.asleep&&!t.pinned&&t.mass<b.mass*5.f){
    changed06(a.wake);t.asleep=false;t.rest=t.quiet=0;t.v-=a.normal*mn(3.f,.25f*a.force*b.mass/(b.mass+t.mass));
   }
  }
 }
 int breaks=0;
 for(int ix=0;ix<count&&breaks<6-2*load;ix++){int i=live06[ix];
  auto& a=answers[i];if(a.force<7)continue;
  auto& b=bodies[i];if(b.chip||b.mass<.24f||b.age<.15f)continue;
  int pin=a.wake>=0&&bodies[a.wake].pinned?a.wake:-1;
  int row=pin<0?a.struck:bodies[pin].base;
  if(row<0)continue;
  const auto& target=boxes[row];int other=target.group/100,storey=target.group%100;
  if(!other||target.flags&(512|2048|4096|16384))continue;
  if(other==b.owner&&(storey>=b.story||a.normal.y<.48f))continue;
  // Only the normal component can break the bearing. An intact slab can
  // catch a panel that would drive straight through glass or a cut lintel.
  float depth=dot(mag(a.normal),pin<0?target.s:bodies[pin].half*2);
  float resistance=(.24f+mn(depth,1.6f))*hardness06(row);
  float energy=mn(b.mass,12.f)*a.force*a.force;
  if(energy<resistance*175.f)continue;
  float radius=clamp(.28f+.024f*__builtin_sqrtf(energy/mx(.14f,resistance)),.33f,1.46f);
  if(mapMode&&other!=b.owner&&StreetBreak::building(other)&&materialOf(row)!=5&&StreetBreak::spared(other,a.normal.y<.6f))continue;
  const bool broke=breakRow(row,a.impact,-a.normal*mn(10.f,.34f*a.force),radius,pin);
  if(StreetBreak::grazed){StreetBreak::grazed=false;breaks+=broke;continue;}
  if(broke){
   ++breaks;structureShock(other,storey,clamp(energy*.00067f,.12f,.92f));
  }
 }
 // Recut after both contact passes. Never reallocate a body under a worker.
 int chips=0;
 for(int ix=0;ix<count;ix++){int i=live06[ix];
  auto& a=answers[i];
  if(mapMode&&bodies[i].lane>=StreetBreak::sectionLane&&(StreetBreak::unhook(i,a)||StreetBreak::shatter(i,a)||moving>2600))continue;
  if(a.force>3.8f&&StreetBreak::building(bodies[i].owner)&&StreetBreak::crush(i,a))continue;
  if(a.force<8)continue;
  auto& b=bodies[i];
  if(a.floor&&b.owner>0&&b.story>0&&b.freeAt>0&&!(b.lane&7)&&!b.chip&&b.mass>1.5f)
   structureShock(b.owner,b.story-1,clamp(a.force*.018f,.12f,.84f));
  if(chips<5-2*load&&a.force>14+load*3&&b.mass>.28f+.48f*load&&!b.core&&!b.pinned&&!b.chip&&b.age>.22f){
   V pt=a.impact;
   if(fractureBody(i,pt,-a.normal*a.force,clamp(a.force*.023f,.23f,.94f)))++chips;
  }
 }
 #ifdef STREET_KIT
 // Terrain can wake sleepers and reallocate body storage. Commit only
 // after the last pass using live06 and answers, before refreshing links.
 if(hardRow>=0)Terrain::landing06(hardRow,hardPoint,hardEnergy);
 #endif
 lap(4);assess();updateCounts();lap(5);
}
float blend=1.f;
static Pool<Draw> models;
static bool dirty=true;
#ifdef LONDON_PLUS
#include "batch06.inc"
#include "street_rubble.inc"
#ifdef LONDON_BOROUGHS
// Taper is measured on the original roof panel. A surviving strip in
// the middle of that panel must not acquire another pair of sloped edges.
// Refit at the bottom and top of the retained interval, in rest space.
// Return a direction code for the shader only on asymmetric cuts.
static U cutSlope(float radius,float& centre,float& half,float bottom,float top,U& ratio){
 if(ratio==255u)return 0;
 float loss=radius*(1.f-ratio/255.f);
 float base=radius-loss*bottom,cap=radius-loss*top;
 float left=mx(centre-half,-base),right=mn(centre+half,base);
 if(right-left<.002f){ratio=255u;return 0;}
 float low=mx(left,-cap),high=mn(right,cap);
 centre=(left+right)*.5f;half=(right-left)*.5f;
 ratio=U(clamp(.5f+255.f*(high-low)/(2*half),0,255));
 if(ratio==255u)return 0;
 if(left>=-cap)return 2; // right edge retreats
 if(right<=cap)return 1; // left edge retreats
 return 0;
}
static void cutRoof(Draw& draw,const Box& source,const Part& part,const Basis& axes){
 V original=source.s*.5f;
 if(part.h.x>=original.x-.001f&&part.h.z>=original.z-.001f&&part.h.y>=original.y-.001f)return;
 V offset=part.at-source.p,fitted=offset;
 float bottom=clamp((offset.y-part.h.y+original.y)/source.s.y,0,1);
 float top=clamp((offset.y+part.h.y+original.y)/source.s.y,0,1);
 U x=draw.mat>>16&255,z=draw.mat>>24;
 U side=cutSlope(original.x,fitted.x,draw.h.x,bottom,top,x);
 side+=3*cutSlope(original.z,fitted.z,draw.h.z,bottom,top,z);
 draw.p+=axes.turn(fitted-offset);
 draw.mat=(draw.mat&65535u)|(x<<16)|(z<<24);
 if(side)draw.rgb=(draw.rgb&0x0fffffffu)|((side+7u)<<28);
}
#endif
#endif
static void transforms(int lo,int hi){
 for(int ix=lo;ix<hi;ix++){int i=paint06[ix];
  auto& b=bodies[i];float yaw=b.yaw,tilt=b.tilt,pitch=b.pitch;V p=b.p;Basis r=b.r;
  if(!b.asleep&&blend<1){
   p=b.prev+(b.p-b.prev)*blend;
   yaw=b.oldYaw+(b.yaw-b.oldYaw)*blend;tilt=b.oldTilt+(b.tilt-b.oldTilt)*blend;
   pitch=b.oldPitch+(b.pitch-b.oldPitch)*blend;r=rotation(yaw,tilt,pitch);
  }
  int previous=-1;
  // Walls keep their square edges until the section they are in breaks up.
  const bool whole=b.lane==StreetBreak::sectionLane&&b.core;
  for(int k=b.first;k>=0;k=parts[k].next){
   #ifdef LONDON_PLUS
   if(streetMode||StreetBreak::active){
    StreetBreak::dress[k]=B(b.asleep&&!b.pinned&&!b.vehicle&&StreetBreak::building(b.owner));
    if(!StreetBreak::rawRubble)StreetBreak::finish[k]={};
   }
   if(previous!=k/256){previous=k/256;__atomic_store_n(&view06[previous].changed,1,__ATOMIC_RELAXED);}
   #endif
   auto& a=parts[k];const auto& src=boxes[a.src];
   if(b.lane<=-100&&b.vehicle){models[k]={};continue;}
   U flags=a.paint?a.paint>>24:src.flags;
   U bare=src.rgb;if(!a.paint)RoomPower::debris(src,a.h,b.pinned,bare,flags);
   #ifdef LONDON_PLUS
   if(!a.paint&&a.src<detailRows)flags|=Details::tapers[a.src];
   if(!a.paint&&((londonBase&&a.src>=londonBase&&a.src<streetFirst)||((b.pinned||whole)&&StreetBreak::building(b.owner))))flags|=HighStreet::taper(a.src);
   if(!a.paint&&Details::rotated(a.src)&&ab(a.h.x-.5f*src.s.x)<.001f&&ab(a.h.z-.5f*src.s.z)<.001f){
    auto& q=Details::pose(a.src);
    models[k]={p+r.turn(a.at-b.center),q.h,(bare&0xffffffu)|(b.pinned?0x03000000u:0x01000000u),flags,yaw+q.yaw,tilt+q.tilt};continue;
   }
   #endif
   U tint=(a.paint?a.paint&0xffffffu:bare!=src.rgb?bare:facadeInk(src)&~RoomPower::cutBits)|(b.pinned?0x03000000u:0x01000000u)|(b.chip?0x04000000u:0);
   if(!b.pinned&&!whole&&StreetBreak::building(b.owner)&&((flags&255)==0||(flags&255)==3))tint|=0x04000000u;
   if(pitch!=0&&!(flags>>16)&&(flags&49152u)!=49152u){
    float angle=pitch-6.28318531f*fl((pitch+3.14159265f)/6.28318531f);
    tint|=0x08000000u;flags|=U(int(angle*8192.f))<<16;
   }
   models[k]={p+r.turn(a.at-b.center),a.h,tint,flags,yaw,tilt};
   #ifdef LONDON_BOROUGHS
   if((flags&49152u)==49152u&&!a.paint&&a.src<streetFirst&&!b.chip)cutRoof(models[k],src,a,r);
   #endif
  }
 }
}
// Each core works out its own stretch of them. They are drawn in order.
constexpr int edgeShares=16;static Pool<Draw> edgeOwn[edgeShares];
static void edges06(int share){
 auto& out=edgeOwn[share];out.n=0;
 for(int k=int(Q(Patch::seams.n)*share/edgeShares),last=int(Q(Patch::seams.n)*(share+1)/edgeShares);k<last;k++){
  const auto& e=Patch::seams[k];const Draw& m=models[e.part];
  V local=e.from-parts[e.part].at;
  #ifdef LONDON_PLUS
  // Most are too far off to be seen, wherever on the piece they are.
  {const V d=m.p-camera.eye;const float most=(e.kind?105.f:64.f)+ab(local.x)+ab(local.y)+ab(local.z);if(dot(d,d)>most*most)continue;}
  #endif
  if(!Patch::present(e))continue;
  float pitch=(m.rgb&0x08000000u)?(int(m.mat)>>16)/8192.f:0;
  auto basis=rotation(m.yaw,m.tilt,pitch);
  V p=m.p+basis.turn(local);
  #ifdef LONDON_PLUS
  V d=p-camera.eye;float sq=dot(d,d);
  if(sq>(e.kind?105.f*105:64.f*64)||!inView(d,1,sq))continue;
  #endif
  V run=basis.turn(e.run),bend=basis.turn(e.bend);
  float progress=clamp((frame-e.born+blend)*.13f,.08f,1);
  auto line=[&](V from,V to,float r,U colour,U material){
   V span=to-from;float length=len(span);if(length<.005f)return;
   float flatLength=__builtin_sqrtf(span.x*span.x+span.z*span.z);
   out.add({(from+to)*.5f,{length*.5f+.002f,r,r},colour,material,atan2f(-span.z,span.x),atan2f(span.y,flatLength)});
  };
  if(e.kind){
   bool wood=e.kind==2;U colour=wood?0xbf9165:0x684837,material=wood?6:4;
   V elbow=p+run*.53f;
   line(p,elbow,wood?.015f:.011f,colour,material);
   line(elbow,p+run+bend*progress,wood?.008f:.011f,wood?0xd2a779:0x7e5b43,material);
  }else{
   bool glass=(m.mat&255)==5;
   U colour=glass?0xadc6cd:0x302925;
   V edge=p;
   for(int j=1;j<=5;j++){
    float t=mn(progress,j*.2f);
    V tip=p+run*t+bend*(noise(e.part*913u+j)*1.9f-.95f);
    line(edge,tip,.011f-.00134f*j,colour,7);
    if(j==2&&t>.37f)line(tip,p+run*.51f-bend*.93f,.0038f,colour,7);
    edge=tip;if(t>=progress)break;
   }
  }
 }
}
static void drawEdges06(){
 if(!Patch::seams.n)return;
 parallel(edgeShares,1,[](int from,int to){for(int k=from;k<to;k++)edges06(k);});
 for(auto& a:edgeOwn)for(int i=0;i<a.n;i++)emit(a[i]);
}
void draw(){
 models.need(parts.n);models.n=parts.n;paint06.n=0;
 for(auto& k=StreetBreak::spareSeen;k<StreetBreak::spare.n;k++)models[StreetBreak::spare[k]].h={};
 for(int p=0;p<pages.n;p++){
  auto& pg=pages[p];U mask=pg.paint|pg.awake;
  for(;mask;mask&=mask-1)paint06.add(32*p+__builtin_ctz(mask));
  pg.paint=0;
 }
 #ifdef LONDON_PLUS
 int count=(parts.n+255)/256;
 view06.need(count);view06.n=count;
 if(streetMode||StreetBreak::active){
  StreetBreak::dress.need(parts.n);StreetBreak::dress.n=parts.n;
  if(!StreetBreak::rawRubble){StreetBreak::finish.need(parts.n);StreetBreak::finish.n=parts.n;}
 }
 if(paint06.n)parallel(paint06.n,128,transforms);
 parallel(count,4,select06);
 for(int j=0;j<count;j++){auto& b=view06[j];b.start=submitted;submitted+=b.n;}
 if(submitted>MAX_DRAW){overflowCount+=submitted-MAX_DRAW;submitted=MAX_DRAW;}
 parallel(count,4,submit06);
 boughN=0;for(int j=0;j<count;j++){auto& b=view06[j];for(int i=0;i<b.greens&&boughN<600;i++)if(b.start+b.green[i]<submitted){boughRow[boughN]=256*j+b.slots[b.green[i]];boughs[boughN++]=b.start+b.green[i];}}
 if(streetMode)StreetBreak::drawResting(count);
 if(mapMode)Mound::draw();
 for(int j=0;j<count;j++)for(int i=0;i<view06[j].details;i++){
  int k=256*j+view06[j].dress[i];Details::Joinery06::fragments(parts[k].src,parts[k].at,models[k]);
 }
 #else
 parallel(paint06.n,128,transforms);
 for(int k=0;k<models.n;k++)emit(models[k]);
 #endif
 dirty=false;
 drawEdges06();
}
static int raySource=-1;
bool ray(V o,V dir,float& distance,V& normal){
 raySource=-1;
 bool found=Mound::ray(o,dir,distance,normal);
 for(int i=0;i<bodies.n;i++){
  V n;
  if(i%spanSize==0){auto& s=spans[i/spanSize];float end=distance;if(!rayBox(o,dir,s.p,s.h,end,n)){i+=spanSize-1;continue;}}
  auto& b=bodies[i];float end=distance;
  if(!rayBox(o,dir,b.p,b.ext+V{.002f,.002f,.002f},end,n))continue;
  V p=b.center+b.r.back(o-b.p),d=b.r.back(dir);
  for(int k=b.first;k>=0;k=parts[k].next){
   auto& a=parts[k];
   if(rayBox(p,d,a.at,a.h,distance,n)){raySource=a.paint?-1:a.src;normal=b.r.turn(n);found=true;}
  }
 }
 return found;
}
// A boot or shin can displace loose light rubble. Character motion remains
// blocked until the contact separates. Large or attached pieces do not move.
int nudge(V p,V direction){
 int n=0;V h={.29f,.85f,.29f};
 for(int i=0;i<bodies.n;i++){
  if(i%spanSize==0){auto& s=spans[i/spanSize];if(!together(s.p-p,s.h+h)){i+=spanSize-1;continue;}}
  auto& b=bodies[i];if(!together(b.p-p,b.ext+h)||b.core||b.pinned||b.mass>.18f||len(b.half)>.53f||dot(b.v,b.v)>1.5f)continue;
  V diff=b.p-p;float side=direction.x*diff.z-direction.z*diff.x>=0?1.f:-1.f;
  V out=V{-direction.z*side,.36f,direction.x*side};
  b.v+=direction*1.7f+out*(1.4f+.85f*noise(i));b.spin+=side*2.3f;
  changed06(i);b.asleep=false;b.rest=b.friction=b.quiet=0;b.anchor=-1;++n;
 }
 if(n)updateCounts();return n;
}
// Everything near a place, found through the grid the contacts already keep.
// A town full of people asks this hundreds of times a tick, and a fallen tower
// is fifty thousand pieces. Moving ones may be a tick out of date in it.
template<class F>static void near06(V p,V h,F fn){
 const V loose{.4f,.4f,.4f};const Run r{cell(p-h-loose),cell(p+h+loose)};
 if((r.hi.x-r.lo.x+1)*(r.hi.y-r.lo.y+1)*(r.hi.z-r.lo.z+1)<=96){
  for(int z=r.lo.z;z<=r.hi.z;z++)for(int y=r.lo.y;y<=r.hi.y;y++)for(int x=r.lo.x;x<=r.hi.x;x++)for(int e=heads[address({x,y,z})];e;e=entries[e-1].next){
   const auto& q=entries[e-1];if(q.c.x==x&&q.c.y==y&&q.c.z==z&&q.body<bodies.n&&fn(q.body))return;
  }
  return;
 }
 for(int i=0;i<bodies.n;i++){
  if(i%spanSize==0){auto& s=spans[i/spanSize];if(!together(s.p-p,s.h+h)){i+=spanSize-1;continue;}}
  if(fn(i))return;
 }
}
#include "heap_pieces.inc"
#include "heap_balance.inc"
// Of a building that still stands, or anything lying loose.
enum Which {Any,Standing,Loose};
static bool wanted(const Rigid& b,int which){return which==Any||(b.pinned||b.core)==(which==Standing);}
bool overlap(V p,V half,int which){
 if(which!=Standing&&Mound::count&&Mound::hits(p,half))return true;
 bool found=false;
 near06(p,half,[&](int i){
  auto& b=bodies[i];if(!together(b.p-p,b.ext+half)||!wanted(b,which))return false;
  for(int k=b.first;k>=0;k=parts[k].next){
   auto& a=parts[k];V n;float depth;
   // Leaves and broken glass stop nobody.
   if(mapMode&&!b.pinned&&materialOf(a.src)==8)continue;
   if(which==Loose&&mapMode&&(materialOf(a.src)==5||volume(a.h)<.0015f))continue;
   if(intersect(world(b,a)-p,b.r,a.h,flat,half,n,depth)&&depth>.001f)return found=true;
  }
  return false;
 });
 return found;
}
bool overlap(V p,V half){return overlap(p,half,Any);}
float floorOf(V p,float down,int which){
 float top=-1000;if(Mound::count){float y;if(Mound::top(p.x,p.z,y)&&y<=p.y+.0001f&&y>=p.y-down)top=y;}
 near06(p-V{0,down*.5f,0},{0,down*.5f,0},[&](int i){
  auto& b=bodies[i];
  if(!wanted(b,which))return false;
  if(ab(p.x-b.p.x)>b.ext.x||ab(p.z-b.p.z)>b.ext.z||b.p.y+b.ext.y<p.y-down||b.p.y-b.ext.y>p.y)return false;
  V q=b.center+b.r.back(p-b.p),d=b.r.back({0,1,0});
  for(int k=b.first;k>=0;k=parts[k].next){
   auto& a=parts[k];float lo=-1.e8f,hi=1.e8f;if(mapMode&&!b.pinned&&materialOf(a.src)==8)continue;
   for(int j=0;j<3;j++){
    float x=axis(q-a.at,j),h=axis(a.h,j),u=axis(d,j);
    if(ab(u)<.000001f){if(ab(x)>h){lo=1;hi=-1;break;}continue;}
    float c=-x/u,w=h/ab(u);lo=mx(lo,c-w);hi=mn(hi,c+w);
   }
   if(hi>=lo&&hi<=.0001f&&hi>=-down)top=mx(top,p.y+hi);
  }
  return false;
 });
 return top;
}
float floor(V p,float down,bool fixedOnly){return floorOf(p,down,fixedOnly?Standing:Any);}
float floor(V p,float down){return floorOf(p,down,Any);}
// The slope of a heap, as somebody climbing it finds it. A foot spans the gaps
// and passes over a stick on end, so take the middle of nine places close by.
// Where there is no heap the answer is the ground given.
float slope(V foot,float ground){
 float y[9];int n=0,met=0;
 for(int k=0;k<9;k++){
  const float a=k*.7853982f,r=k==8?0:k&1?.62f:.40f;
  const float t=floorOf(foot+V{sinf(a)*r,1.2f,cosf(a)*r},2.4f,Loose);met+=t>ground+.03f;
  const float v=mx(ground,t);int j=n++;while(j&&y[j-1]>v){y[j]=y[j-1];--j;}y[j]=v;
 }
 return met<3?ground:(y[2]+y[3]+y[4]*1.5f+y[5]*1.5f+y[6])/6.f;
}
U digest(){
 U hash=2166136261u;
 auto feed=[&](U u){hash=(hash^u)*16777619u;};
 auto real=[&](float f){U u;__builtin_memcpy(&u,&f,sizeof(U));feed(u);};
 feed(frame);feed(pieces);feed(towers);real(float(Mound::heaped));feed(Mound::buried);
 for(int i=0;i<bodies.n;i++){
  auto& b=bodies[i];feed(b.base);feed(b.rest);feed(b.anchor);feed(b.core+2*b.asleep+4*b.pinned);
  real(b.p.x);real(b.p.y);real(b.p.z);real(b.v.x);real(b.v.y);real(b.v.z);
  real(b.pitch);real(b.spinPitch);real(b.tilt);real(b.yaw);real(b.spin);real(b.roll);
 }
 return hash;
}
