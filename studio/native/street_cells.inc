// The legacy shell remains immutable, including its zone order and ink bytes.
// Each Bell Street type has one car. Only these live blocks carry the engine tag.
constexpr U EngineMetal=0x80000000u;
namespace Cells {
struct Source {
 V p,h,hub; // hub: a wheel's axle, or which way a Studio body panel faces
 float radius,rake;
 int zone,finish;
 U ink;
 int first;
 V bounds() const{return h+V{ab(rake)*h.y,0,0};}
};
// How a block is drawn when its corners are not square: how far each corner is
// moved, in tenths of a millimetre, and which way the true surface faces there.
// Everything that hits or cuts a vehicle still works with the plain block.
struct Bend {short c[24];signed char n[24];unsigned char kind,skip,spare[2];}; // kind 0 square, 1 part of a sheet, 2 on its own
static_assert(sizeof(Bend)==76);
// Keep the actual boundary planes instead of repeatedly rounding centre/extent.
// The source also retains the two inclined planes of a raked windscreen.
struct Piece {
 V lo,hi;
 int src;
 bool intact;
 V centre() const{return (lo+hi)*.5f;}
 V half() const{return (hi-lo)*.5f;}
};
struct Car {
 Phys::Pool<Source> source;
 Phys::Pool<Piece> pieces;
 Shell06 shell;
 Vertex* original;
 bool changed,dirty;
 Phys::Pool<Bend> bend; // one for each source block, or none at all
 Shell06 hull; // the same shape in fewer, larger blocks, for touching things
 Phys::Pool<unsigned char> hide; // faces that touch a neighbour, while undamaged
};
static Car bank[modelCount];
static void prepare(int type);
static void outline(Car& car);
static void index(Car& car){
 auto& shell=car.shell;
 shell.available=0;
 for(auto& zone:shell.zone)zone.n=0;
 for(int j=0;j<car.pieces.n;j++){
  auto& c=car.pieces[j];auto& s=car.source[c.src];
  V at=c.intact?s.p:c.centre();if(Crush::count&&s.zone<Wheel&&&car>=bank&&&car<bank+modelCount)at+=Crush::shift(int(&car-bank),at);
  shell.zone[s.zone].add({at,c.intact?s.bounds():c.half(),s.ink});
  shell.available|=1u<<s.zone;
 }
 outline(car);
}
// Bodywork is made of thousands of small plates. What a vehicle bumps into only
// needs to know where they are to within a hand's breadth, so plates of one part
// that lie together count as one block, never larger than the space they fill.
static void outline(Car& car){
 constexpr float cell=.17f;constexpr int slots=1024;static int key[slots],at[slots];
 auto& hull=car.hull;hull.available=car.shell.available;
 for(int z=0;z<24;z++){
  auto& from=car.shell.zone[z];auto& to=hull.zone[z];to.n=0;if(from.n<40){for(int i=0;i<from.n;i++)to.add(from[i]);continue;}
  for(int& k:key)k=0;
  for(int i=0;i<from.n;i++){
   const auto& b=from[i];if(mx(b.h.x,mx(b.h.y,b.h.z))>cell){to.add(b);continue;}
   const int x=int(b.p.x/cell+64),y=int(b.p.y/cell+64),c=int(b.p.z/cell+64),k=1+x+y*128+c*16384;U s=(U(k)*2654435761u)>>22;int tries=0;
   while(key[s]&&key[s]!=k&&++tries<slots)s=(s+1)&(slots-1);
   if(tries>=slots){to.add(b);continue;}
   if(!key[s]){key[s]=k;at[s]=to.n;to.add(b);continue;}
   auto& q=to[at[s]];const V lo=Phys::least(q.p-q.h,b.p-b.h),hi=Phys::most(q.p+q.h,b.p+b.h);q.p=(lo+hi)*.5f;q.h=(hi-lo)*.5f;
  }
 }
}
static void restore(Car& car){
 car.pieces.n=0;
 for(int j=0;j<car.source.n;j++){
  auto& s=car.source[j];V h=s.bounds();
  car.pieces.add({s.p-h,s.p+h,j,true});
 }
 if(&car>=bank&&&car<bank+modelCount)Crush::clear(int(&car-bank));
 index(car);car.changed=false;car.dirty=true;
}
static bool volume(V lo,V hi){
 return hi.x-lo.x>1.e-6f&&hi.y-lo.y>1.e-6f&&hi.z-lo.z>1.e-6f;
}
static float screenX(const Source& s,float y){return s.p.x+s.rake*(y-s.p.y);}
static bool tighten(const Source& s,Piece& c){
 if(!volume(c.lo,c.hi))return false;
 if(!s.rake)return true;
 // Intersect the clip box with the inclined glass slab before accepting a
 // fragment. This excludes the empty wedges behind and ahead of the screen.
 float a=s.p.y+(c.lo.x-s.h.x-s.p.x)/s.rake,b=s.p.y+(c.hi.x+s.h.x-s.p.x)/s.rake;
 c.lo.y=mx(c.lo.y,mn(a,b));c.hi.y=mn(c.hi.y,mx(a,b));
 float x=screenX(s,c.lo.y),y=screenX(s,c.hi.y);
 c.lo.x=mx(c.lo.x,mn(x,y)-s.h.x);c.hi.x=mn(c.hi.x,mx(x,y)+s.h.x);
 return volume(c.lo,c.hi);
}
static bool overlap(const Source& s,const Piece& c,V lo,V hi,Piece& out){
 if(s.zone>=Wheel)return false; // Rotating tyres leave as complete assemblies.
 out={Phys::most(c.lo,lo),Phys::least(c.hi,hi),c.src,false};
 return tighten(s,out);
}
static void keep(Phys::Pool<Piece>& pieces,const Source& s,Piece c){
 if(!tighten(s,c))return;
 // An adjacent bite often leaves an extension of the previous strip. Join
 // exact matches from the same original box, without bridging a hole.
 for(int j=pieces.n-1;j>=0&&j>=pieces.n-12;j--){
  auto& a=pieces[j];if(a.src!=c.src)break;
  int d=0;
  for(;d<3;d++)if(Phys::axis(a.lo,d)!=Phys::axis(c.lo,d)||Phys::axis(a.hi,d)!=Phys::axis(c.hi,d))break;
  if(d==3)continue;
  int u=(d+1)%3,v=(d+2)%3;
  if(Phys::axis(a.lo,u)!=Phys::axis(c.lo,u)||Phys::axis(a.hi,u)!=Phys::axis(c.hi,u)||
     Phys::axis(a.lo,v)!=Phys::axis(c.lo,v)||Phys::axis(a.hi,v)!=Phys::axis(c.hi,v))continue;
  if(Phys::axis(a.hi,d)!=Phys::axis(c.lo,d)&&Phys::axis(a.lo,d)!=Phys::axis(c.hi,d))continue;
  a.lo=Phys::least(a.lo,c.lo);a.hi=Phys::most(a.hi,c.hi);return;
 }
 pieces.add(c);
}
static void subtract(Phys::Pool<Piece>& pieces,const Source& s,Piece c,const Piece& bite){
 // Peel off two non-overlapping slabs per axis. Each successive pair lies
 // inside the previous pair, leaving exactly the requested volume empty.
 c.intact=false;
 for(int d=0;d<3;d++){
  float a=Phys::axis(bite.lo,d),b=Phys::axis(bite.hi,d);
  if(a>Phys::axis(c.lo,d)){
   Piece end=c;(&end.hi.x)[d]=a;keep(pieces,s,end);(&c.lo.x)[d]=a;
  }
  if(b<Phys::axis(c.hi,d)){
   Piece end=c;(&end.lo.x)[d]=b;keep(pieces,s,end);(&c.hi.x)[d]=b;
  }
 }
}
// Most faces of small blocks lie against the next block of the same part, where
// nothing can see them. Find those once. A vehicle that has been cut draws all
// of its faces, and a part that comes off was never joined to another one.
static void cover(Car& car){
 int n=car.source.n;car.hide.n=0;car.hide.need(n);car.hide.n=n;memset(car.hide.v,0,n);
 static Phys::Pool<int> row;row.n=0;row.need(n);row.n=n;
 float widest=0;
 for(int i=0;i<n;i++){row[i]=i;widest=mx(widest,car.source[i].h.x);}
 // Shell sort by position along the car.
 for(int gap=n/2;gap;gap/=2)for(int i=gap;i<n;i++){int k=row[i],j=i;for(;j>=gap&&car.source[row[j-gap]].p.x>car.source[k].p.x;j-=gap)row[j]=row[j-gap];row[j]=k;}
 struct Rect{float a,b,c,d;};
 for(int i=0;i<n;i++){
  int k=row[i];auto& s=car.source[k];if(car.bend.n&&car.bend[k].kind==2){car.hide[k]=car.bend[k].skip;continue;}if(s.finish==8||s.rake)continue;
  V lo=s.p-s.h,hi=s.p+s.h;Rect left[6][40];int count[6];
  for(int f=0;f<6;f++){int u=(f/2+1)%3,v=(f/2+2)%3;left[f][0]={Phys::axis(lo,u),Phys::axis(hi,u),Phys::axis(lo,v),Phys::axis(hi,v)};count[f]=1;}
  auto test=[&](int q){
   auto& o=car.source[q];if(o.zone!=s.zone||o.finish==8||o.rake||car.bend.n&&car.bend[q].kind==2)return;
   V a=o.p-o.h,b=o.p+o.h;constexpr float e=.0004f;
   if(a.x>hi.x+e||b.x<lo.x-e||a.y>hi.y+e||b.y<lo.y-e||a.z>hi.z+e||b.z<lo.z-e)return;
   for(int f=0;f<6;f++){
    if(!count[f])continue;
    int d=f/2,u=(d+1)%3,v=(d+2)%3;float plane=f&1?Phys::axis(hi,d):Phys::axis(lo,d);
    if(f&1?(Phys::axis(a,d)>plane+e||Phys::axis(b,d)<plane+.004f):(Phys::axis(b,d)<plane-e||Phys::axis(a,d)>plane-.004f))continue;
    float a0=Phys::axis(a,u)-e,a1=Phys::axis(b,u)+e,b0=Phys::axis(a,v)-e,b1=Phys::axis(b,v)+e;
    Rect next[40];int m=0;bool full=false;
    auto put=[&](Rect r){if(r.b-r.a<.0008f||r.d-r.c<.0008f)return;if(m<40)next[m++]=r;else full=true;};
    for(int j=0;j<count[f];j++){Rect r=left[f][j];
     if(a1<=r.a||a0>=r.b||b1<=r.c||b0>=r.d){put(r);continue;}
     if(a0>r.a)put({r.a,a0,r.c,r.d});if(a1<r.b)put({a1,r.b,r.c,r.d});
     float x=mx(a0,r.a),y=mn(a1,r.b);
     if(b0>r.c)put({x,y,r.c,b0});if(b1<r.d)put({x,y,b1,r.d});
    }
    if(!full){memcpy(left[f],next,sizeof(Rect)*m);count[f]=m;}
   }
  };
  for(int j=i-1;j>=0&&car.source[row[j]].p.x>lo.x-widest-.001f;j--)test(row[j]);
  for(int j=i+1;j<n&&car.source[row[j]].p.x<hi.x+widest+.001f;j++)test(row[j]);
  for(int f=0;f<6;f++)if(!count[f])car.hide[k]|=1<<f;
 }
}
static constexpr U order[]={0,1,3,3,2,0};
static void emitBent(const Source& s,const Bend& q,V at,V h,int hidden){
 auto& indices=s.finish==8?panes:solid;
 for(int d=0;d<3;d++)for(int sign=-1;sign<=1;sign+=2){
  if(s.finish==8&&(d!=(s.zone<=Windshield||s.zone>=18?0:2)||sign<0))continue;
  const int a=(d+1)%3,b=(d+2)%3;V p[4],m[4];
  for(int i=0;i<4;i++){
   float k[3]={};k[d]=s.finish==8?0.f:float(sign);k[a]=i&1?1.f:-1.f;k[b]=i&2?1.f:-1.f;
   // Sheets overlap by a hair, so no daylight shows where a long block meets
   // several short ones.
   const V o{at.x+k[0]*h.x,at.y+k[1]*h.y,at.z+k[2]*h.z};float more[3]={};if(q.kind==1){more[a]=k[a]*.0012f;more[b]=k[b]*.0012f;}
   // Where that is in the block as it was made decides how far it moves.
   const float x=clamp((o.x-s.p.x)/s.h.x*.5f+.5f,0,1),y=clamp((o.y-s.p.y)/s.h.y*.5f+.5f,0,1),z=clamp((o.z-s.p.z)/s.h.z*.5f+.5f,0,1);
   V move{},face{};
   for(int c=0;c<8;c++){const float w=(c&1?x:1-x)*(c&2?y:1-y)*(c&4?z:1-z);if(w<=0)continue;
    move+=V{float(q.c[3*c]),float(q.c[3*c+1]),float(q.c[3*c+2])}*(w*.0001f);face+=V{float(q.n[3*c]),float(q.n[3*c+1]),float(q.n[3*c+2])}*w;}
   p[i]=o+move+V{more[0],more[1],more[2]};m[i]=face;
  }
  V flat{d==0?float(sign):0,d==1?float(sign):0,d==2?float(sign):0};
  const V g=cross(p[3]-p[0],p[2]-p[1])*float(sign);const float size=dot(g,g);
  if(size>1.e-14f)flat=g*(1/__builtin_sqrtf(size));
  const U start=U(stream.n);
  for(int i=0;i<4;i++){
   const float l=dot(m[i],m[i]);V shine=flat;
   if(l>100){const V e=m[i]*(1/__builtin_sqrtf(l));if(q.kind==1||s.finish==8||size<1.e-11f||dot(e,flat)>.5f)shine=e;}
   stream.add({mesh(p[i]),mesh(shine),float((s.zone+2)*16+s.finish),float(s.ink&0xffffffu),s.hub,s.radius,0,0});
  }
  if(!(hidden>>(2*d+(sign>0))&1))for(U offset:order)indices.add(start+offset);
 }
}
static void emit(const Source& s,V at,V h,float rake,bool split,int hidden=0,const Bend* bend=nullptr){
 if(bend&&bend->kind){emitBent(s,*bend,at,h,hidden);return;}
 auto& indices=s.finish==8?panes:solid;
 // Original vertex layout, shading and UVs. Each new solid also has faces
 // on its exposed edges. Glass uses only one two-sided layer of tint.
 for(int d=0;d<3;d++)for(int sign=-1;sign<=1;sign+=2){
  if(s.finish==8&&(d!=(s.zone<=Windshield||s.zone>=18?0:2)||sign<0))continue;
  V n={},a={},b={};(&n.x)[d]=float(sign);
  // Small blocks that follow a curve share the light of that curve, so a
  // stepped bonnet shines like one sheet. The blocks stay square.
  bool curved=s.zone<Wheel&&s.finish!=8&&dot(s.hub,s.hub)>.2f&&dot(s.hub,n)>-.02f;
  V shine=curved?norm(n*.08f+s.hub*.92f):rake?norm({1,-rake,0}):n;
  (&a.x)[(d+1)%3]=Phys::axis(h,(d+1)%3);(&b.x)[(d+2)%3]=Phys::axis(h,(d+2)%3);
  V c=s.finish==8?at:at+n*Phys::axis(h,d);
  // Preserve the original edge shading across a subdivided outer panel.
  // Only a freshly exposed internal face receives a new edge of its own.
  bool outer=split&&s.finish!=8&&ab(Phys::axis(c-s.p,d)-sign*Phys::axis(s.h,d))<.000002f;
  U start=U(stream.n);
  for(int i=0;i<4;i++){
   float u=i&1?1.f:-1.f,v=i&2?1.f:-1.f;
   V point=c+a*u+b*v;
   point.x+=rake*(point.y-c.y);
   if(outer){
    u=Phys::axis(point-s.p,(d+1)%3)/Phys::axis(s.h,(d+1)%3);
    v=Phys::axis(point-s.p,(d+2)%3)/Phys::axis(s.h,(d+2)%3);
   }
   stream.add({mesh(point),mesh(shine),float((s.zone+2)*16+s.finish),
               float(s.ink&0xffffffu),s.hub,s.radius,curved?0.f:u,curved?0.f:v});
  }
  if(!(hidden>>(2*d+(sign>0))&1))for(U offset:order)indices.add(start+offset);
 }
}
static void bake(int type){
 auto& car=bank[type];auto& model=cars[type];
 solid.n=panes.n=stream.n=0;
 // A mask per block, only while the whole vehicle is as it was built.
 bool whole=!car.changed&&car.hide.n&&car.hide.n==car.source.n;
 auto hidden=[&](int src){return whole?int(car.hide[src]):0;};
 auto bent=[&](int src)->const Bend*{return car.bend.n?&car.bend[src]:nullptr;};
 for(int i=0;i<car.pieces.n;i++){
  auto& c=car.pieces[i];auto& s=car.source[c.src];
  if(c.intact){
   if(!car.original){
    s.first=stream.n;emit(s,s.p,s.h,s.rake,false,hidden(c.src),bent(c.src));
   }else{
    // Move unchanged runs as one copy, without re-evaluating their hubs,
    // normals or vertex positions. Index order is still solid then glass.
    int start=s.first,end=start;
    for(;;){
     auto& src=car.source[car.pieces[i].src];int mask=hidden(car.pieces[i].src),face=0;
     auto& indices=src.finish==8?panes:solid;
     int stop=end+(src.finish==8?4:24);
     for(;end<stop;end+=4,face++)if(!(mask>>face&1))for(U off:order)indices.add(U(stream.n+end-start)+off);
     if(i+1>=car.pieces.n)break;
     auto& next=car.pieces[i+1];
     if(!next.intact||car.source[next.src].first!=end)break;
     i++;
    }
    stream.need(stream.n+end-start);
    memcpy(stream.v+stream.n,car.original+start,sizeof(Vertex)*(end-start));
    stream.n+=end-start;
   }
   continue;
  }
  V p=c.centre(),h=c.half();
  if(!s.rake){emit(s,p,h,0,true,0,bent(c.src));continue;}
  // Join the centres of the surviving glass cross-sections, so a cut made
  // along X stops exactly at its boundary even on steeply inclined glazing.
  auto mid=[&](float y){
   float x=screenX(s,y);
   return (mx(c.lo.x,x-s.h.x)+mn(c.hi.x,x+s.h.x))*.5f;
  };
  float a=mid(c.lo.y),b=mid(c.hi.y);
  p.x=(a+b)*.5f;
  emit(s,p,h,(b-a)/(c.hi.y-c.lo.y),true);
 }
 if(!car.original&&!car.changed&&stream.n){
  car.original=make<Vertex>(stream.n);
  memcpy(car.original,stream.v,sizeof(Vertex)*stream.n);
 }
 model.count[0]=solid.n;model.count[1]=panes.n;
 for(int j=0;j<panes.n;j++)solid.add(panes[j]);
 car.dirty=false;
}
} // Cells

static Shell06& live(int type){
 static Shell06 empty;
 if(type<0||type>=modelCount)return empty;
 if(type<9)return shells[type];
 Cells::prepare(type);return Cells::bank[type].shell;
}
static Shell06& outline(int type){
 if(type<18||type>=modelCount)return live(type);
 Cells::prepare(type);return Cells::bank[type].hull;
}
static bool cutAway(int type){return type>=9&&type<modelCount&&Cells::bank[type].changed;}
static void resetCuts(){
 for(auto& car:Cells::bank)if(car.changed||Crush::field(int(&car-Cells::bank)))Cells::restore(car);
}
// The net for one vehicle, made the first time it is struck, with the hinges
// of what can swing open: bonnet, boot and the two front doors.
static Crush::Field* bendable(int type){
 if(type<9||type>=modelCount)return nullptr;
 if(auto* f=Crush::field(type))return f;
 Cells::prepare(type);auto& car=Cells::bank[type];if(!car.source.n)return nullptr;
 if(!Crush::bank[type])Crush::bank[type]=make<Crush::Field>(1);
 auto& f=*Crush::bank[type];memset(&f,0,sizeof f);f.on=f.dirty=true;++Crush::count;
 V lo{1e9f,1e9f,1e9f},hi=-lo;V a[4],b[4];constexpr int part[]={Bonnet,Boot,DoorL,DoorR};for(int i=0;i<4;i++){a[i]=lo;b[i]=hi;}
 for(int j=0;j<car.source.n;j++){auto& s=car.source[j];const V h=s.bounds();if(s.zone<Wheel){lo=Phys::least(lo,s.p-h);hi=Phys::most(hi,s.p+h);}
  for(int i=0;i<4;i++)if(s.zone==part[i]){a[i]=Phys::least(a[i],s.p-h);b[i]=Phys::most(b[i],s.p+h);}}
 f.lo=lo-V{.05f,.05f,.05f};f.hi=hi+V{.05f,.05f,.05f};f.size=f.hi-f.lo;
 f.hinge[0]={a[0].x,b[0].y-.03f,0,0};f.hinge[1]={b[1].x,b[1].y-.03f,0,0};
 f.hinge[2]={b[2].x,0,a[2].z+.04f,0};f.hinge[3]={b[3].x,0,b[3].z-.04f,0};
 return &f;
}
// Panels that have come off are drawn just as they looked on the vehicle, bent
// corners and all, and fall as a handful of plain blocks.
struct Loose {int body;Phys::Pool<Vertex> v;Phys::Pool<U> ix;int solid;U vao,vertex,index,colour;bool ready,burnt;};
constexpr int mostLoose=144;static Loose loose[mostLoose];static int nextLoose;
static bool holds(int slot){const int id=loose[slot].body-1;return id>=0&&id<Phys::bodies.n&&Phys::bodies[id].lane==-100-slot&&Phys::bodies[id].first>=0;}
static int shed(int type,U zones,V lo,V hi,U paint){
 Cells::prepare(type);auto& car=Cells::bank[type];
 static Phys::Pool<Cells::Piece> take;take.n=0;
 for(int j=0;j<car.pieces.n;j++){auto& c=car.pieces[j];auto& s=car.source[c.src];if(!(zones>>s.zone&1))continue;Cells::Piece bite;
  if(c.lo.x>=lo.x&&c.lo.y>=lo.y&&c.lo.z>=lo.z&&c.hi.x<=hi.x&&c.hi.y<=hi.y&&c.hi.z<=hi.z)take.add(c);
  else if(s.zone<Wheel&&Cells::overlap(s,c,lo,hi,bite))take.add(bite);}
 if(take.n<2)return -1;
 const int slot=nextLoose;nextLoose=(nextLoose+1)%mostLoose;auto& piece=loose[slot];
 if(holds(slot)){auto& old=Phys::bodies[piece.body-1];old.lane=0;Phys::changed06(piece.body-1);}
 // The shape.
 stream.n=solid.n=panes.n=0;V a{1e9f,1e9f,1e9f},b=-a;
 for(int j=0;j<take.n;j++){auto& c=take[j];auto& s=car.source[c.src];if(s.finish==8)continue;Cells::emit(s,c.intact?s.p:c.centre(),c.intact?s.h:c.half(),s.rake,!c.intact,0,car.bend.n?&car.bend[c.src]:nullptr);}
 for(int j=0;j<stream.n;j++){auto& v=stream[j];V p{-v.p.z,v.p.y,v.p.x};if(!(zones>>Wheel))p+=Crush::shift(type,p);v.p=p;v.n=V{-v.n.z,v.n.y,v.n.x};a=Phys::least(a,p);b=Phys::most(b,p);}
 if(!stream.n)return -1;
 // The blocks it falls as: one for each part of a coarse grid it passes through.
 const V span=b-a;const float cell=mx(.22f,mx(span.x,mx(span.y,span.z))/6.f);struct Box3{V lo,hi;};static Box3 box[7*7*7];static bool used[7*7*7];memset(used,0,sizeof used);
 for(int j=0;j<stream.n;j+=2){const V p=stream[j].p;const int x=int(mn(6,(p.x-a.x)/cell)),y=int(mn(6,(p.y-a.y)/cell)),z=int(mn(6,(p.z-a.z)/cell)),n=(z*7+y)*7+x;
  if(!used[n]){used[n]=true;box[n]={p,p};}else{box[n].lo=Phys::least(box[n].lo,p);box[n].hi=Phys::most(box[n].hi,p);}}
 const int id=Phys::body(0,false);Phys::changed06(id);{auto& r=Phys::bodies[id];r={};r.first=r.anchor=-1;}
 float mass=0;for(int n=0;n<7*7*7;n++)if(used[n]){const V h=Phys::most((box[n].hi-box[n].lo)*.5f,{.012f,.012f,.012f}),c=(box[n].hi+box[n].lo)*.5f;auto& r=Phys::bodies[id];r.first=Phys::parts.add({c,h,0,r.first,(paint&0xffffffu)|(4u<<24)|(paint&0xffffffu?0u:1u)});mass+=8*h.x*h.y*h.z;}
 auto& r=Phys::bodies[id];r.center=(a+b)*.5f;r.half=(b-a)*.5f;r.lane=-100-slot;r.vehicle=r.chip=true;r.material=4;r.mass=clamp(mass*.055f,.02f,.5f);
 for(int j=0;j<stream.n;j++)stream[j].p=stream[j].p-r.center;
 piece.v.n=piece.ix.n=0;piece.v.need(stream.n);piece.v.n=stream.n;memcpy(piece.v.v,stream.v,sizeof(Vertex)*stream.n);
 piece.ix.need(solid.n);piece.ix.n=solid.n;memcpy(piece.ix.v,solid.v,4*solid.n);piece.colour=paint;piece.burnt=Crush::field(type)&&Crush::field(type)->burnt;piece.body=id+1;piece.ready=false;
 return id;
}
static void visitRemoved(int type,V lo,V hi,void (*visit)(int zone,V p,V h,U colour)){
 if(!visit||type<9||type>=modelCount||!Cells::volume(lo,hi))return;
 Cells::prepare(type);auto& car=Cells::bank[type];
 for(int j=0;j<car.pieces.n;j++){
  auto& c=car.pieces[j];auto& s=car.source[c.src];Cells::Piece bite;
  if(Cells::overlap(s,c,lo,hi,bite))visit(s.zone,bite.centre(),bite.half(),s.ink);
 }
}
static void cut(int type,V lo,V hi){
 if(type<9||type>=modelCount||!Cells::volume(lo,hi))return;
 Cells::prepare(type);auto& car=Cells::bank[type];
 static Phys::Pool<Cells::Piece> scratch;
 scratch.n=0;
 bool any=false;
 for(int j=0;j<car.pieces.n;j++){
  auto& c=car.pieces[j];auto& s=car.source[c.src];Cells::Piece bite;
  if(!Cells::overlap(s,c,lo,hi,bite)){if(any)scratch.add(c);continue;}
  if(!any){
   any=true;scratch.need(car.pieces.n);
   for(int k=0;k<j;k++)scratch.add(car.pieces[k]);
  }
  Cells::subtract(scratch,s,c,bite);
 }
 if(!any)return;
 auto old=car.pieces;car.pieces=scratch;scratch=old;
 Cells::index(car);car.changed=car.dirty=true;
}
static void flushCuts(){
 using namespace Render::GPU;
 bool uploaded=false;
 for(int type=9;type<modelCount;type++){
  auto& m=cars[type];
  if(!Cells::bank[type].dirty||!m.vao)continue;
  Cells::bake(type);
  BindVertexArray(m.vao);BindBuffer(ARRAY,m.vertex);
  BufferData(ARRAY,sizeof(Vertex)*stream.n,stream.v,0x88e8);
  BindBuffer(ELEMENTS,m.index);BufferData(ELEMENTS,4*solid.n,solid.v,0x88e8);
  uploaded=true;
 }
 if(uploaded){BindVertexArray(0);BindBuffer(ARRAY,0);}
}

static int nearest(int type,U missing,V p){
 if(type<9||type>=modelCount)return -1;
 Cells::prepare(type);auto& car=Cells::bank[type];
 int result=-1;float best=1.e9f;
 for(int j=0;j<car.pieces.n;j++){
  auto& c=car.pieces[j];auto& s=car.source[c.src];
  if(missing&(1u<<s.zone))continue;
  V q=Phys::most(c.lo,Phys::least(c.hi,p));
  float d=dot(p-q,p-q);
  if(d>best)continue;
  if(s.rake){
   float offset=q.x-Cells::screenX(s,q.y);
   if(ab(offset)>s.h.x){
    // Project onto the nearest sloping edge, bounded by the cut planes.
    float x0=s.p.x+(offset>0?s.h.x:-s.h.x);
    float a=s.p.y+(c.lo.x-x0)/s.rake,b=s.p.y+(c.hi.x-x0)/s.rake;
    float y=s.p.y+((p.y-s.p.y)+s.rake*(p.x-x0))/(1+s.rake*s.rake);
    q.y=clamp(y,mx(c.lo.y,mn(a,b)),mn(c.hi.y,mx(a,b)));
    q.x=x0+s.rake*(q.y-s.p.y);
    d=dot(p-q,p-q);
   }
  }
  if(d<best||(d==best&&s.zone<result)){best=d;result=s.zone;}
 }
 return result;
}
static bool ray(int type,U missing,V p,V dir,float& best,V& n){
 if(type<9||type>=modelCount)return false;
 Cells::prepare(type);auto& car=Cells::bank[type];
 bool hit=false;
 for(int j=0;j<car.pieces.n;j++){
  auto& c=car.pieces[j];auto& s=car.source[c.src];
  if(missing&(1u<<s.zone))continue;
  if(!s.rake){
   if(rayBox(p,dir,c.intact?s.p:c.centre(),c.intact?s.h:c.half(),best,n))hit=true;
   continue;
  }
  // Intersect both the three cut intervals and the glass thickness along
  // the inclined normal. Keep the original ray parameter through the shear.
  float entry=0,exit=best;V normal={};
  auto slab=[&](float o,float v,float lo,float hi,V axis){
   if(ab(v)<1.e-7f)return o>=lo&&o<=hi;
   float a=(lo-o)/v,b=(hi-o)/v;
   if(mn(a,b)>entry){entry=mn(a,b);normal=v>0?-axis:axis;}
   exit=mn(exit,mx(a,b));return exit>=entry;
  };
  if(slab(p.x,dir.x,c.lo.x,c.hi.x,{1,0,0})&&slab(p.y,dir.y,c.lo.y,c.hi.y,{0,1,0})&&
     slab(p.z,dir.z,c.lo.z,c.hi.z,{0,0,1})&&
     slab(p.x-Cells::screenX(s,p.y),dir.x-s.rake*dir.y,-s.h.x,s.h.x,{1,-s.rake,0})&&entry<best){
   best=entry;n=entry>0?norm(normal):-dir;hit=true;
  }
 }
 return hit;
}
