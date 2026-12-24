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
 Phys::Pool<unsigned char> hide; // faces that touch a neighbour, while undamaged
};
static Car bank[modelCount];
static void prepare(int type);
static void index(Car& car){
 auto& shell=car.shell;
 shell.available=0;
 for(auto& zone:shell.zone)zone.n=0;
 for(int j=0;j<car.pieces.n;j++){
  auto& c=car.pieces[j];auto& s=car.source[c.src];
  shell.zone[s.zone].add({c.intact?s.p:c.centre(),c.intact?s.bounds():c.half(),s.ink});
  shell.available|=1u<<s.zone;
 }
}
static void restore(Car& car){
 car.pieces.n=0;
 for(int j=0;j<car.source.n;j++){
  auto& s=car.source[j];V h=s.bounds();
  car.pieces.add({s.p-h,s.p+h,j,true});
 }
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
  int k=row[i];auto& s=car.source[k];if(s.finish==8||s.rake)continue;
  V lo=s.p-s.h,hi=s.p+s.h;Rect left[6][40];int count[6];
  for(int f=0;f<6;f++){int u=(f/2+1)%3,v=(f/2+2)%3;left[f][0]={Phys::axis(lo,u),Phys::axis(hi,u),Phys::axis(lo,v),Phys::axis(hi,v)};count[f]=1;}
  auto test=[&](int q){
   auto& o=car.source[q];if(o.zone!=s.zone||o.finish==8||o.rake)return;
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
static void emit(const Source& s,V at,V h,float rake,bool split,int hidden=0){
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
 for(int i=0;i<car.pieces.n;i++){
  auto& c=car.pieces[i];auto& s=car.source[c.src];
  if(c.intact){
   if(!car.original){
    s.first=stream.n;emit(s,s.p,s.h,s.rake,false,hidden(c.src));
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
  if(!s.rake){emit(s,p,h,0,true);continue;}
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
static bool cutAway(int type){return type>=9&&type<modelCount&&Cells::bank[type].changed;}
static void resetCuts(){
 for(auto& car:Cells::bank)if(car.changed)Cells::restore(car);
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
