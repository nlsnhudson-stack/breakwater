// Authored pressure geometry in vessel-local coordinates.
namespace MarineGeometry {
struct Panel { V centre,half;U mat; };
struct Portal { int room,other;V centre,half;int axis; };
static float axis(V q,int i){return i==0?q.x:i==1?q.y:q.z;}
static V unit(int i){return i==0?V{1,0,0}:i==1?V{0,1,0}:V{0,0,1};}
static V low(V a,V b){return {mn(a.x,b.x),mn(a.y,b.y),mn(a.z,b.z)};}
static V high(V a,V b){return {mx(a.x,b.x),mx(a.y,b.y),mx(a.z,b.z)};}
static bool inside(Room r,V p){
 return p.x>=r.lo.x&&p.y>=r.lo.y&&p.z>=r.lo.z&&p.x<=r.hi.x&&p.y<=r.hi.y&&p.z<=r.hi.z;
}
static float measure(Room r){
 V s=r.hi-r.lo;return mx(0,s.x)*mx(0,s.y)*mx(0,s.z);
}
struct Shape {
 Panel p;
 V axes[3],extent;
 explicit Shape(Panel source):p(source),axes{{1,0,0},{0,1,0},{0,0,1}},extent(source.half){
  U kind=p.mat>>28;
  if(kind==5){auto f=Passage::Rivercraft::facing(p.mat);axes[0]=f.f;axes[1]=f.u;axes[2]=f.r;}
  if((kind<1||kind>3)&&kind!=5)return;
  float a=(int((p.mat>>15)&8191)-4096)*(1.f/1024);
  float c=cosf(a),s=sinf(a);
  if(kind==1){axes[0]={c,s,0};axes[1]={-s,c,0};}
  if(kind==2){axes[0]={c,0,-s};axes[2]={s,0,c};}
  if(kind==3){axes[1]={0,c,s};axes[2]={0,-s,c};}
  extent={};
  for(int j=0;j<3;j++){
   V v=axes[j];extent+=V{ab(v.x),ab(v.y),ab(v.z)}*axis(p.half,j);
  }
 }
 float halfWidth(float x)const{
  if(p.mat>>28!=4)return p.half.z;
  float s=p.mat&0x01000000u?-1.f:1.f;
  float t=clamp(.5f+.5f*s*x/p.half.x,0,1);
  return p.half.z*(1-t*((p.mat>>16)&255)/255.f);
 }
 // Ray interval at a fixed station and height, with true local box axes.
 bool span(float x,float y,float& lo,float& hi)const{
  V v={x-p.centre.x,y-p.centre.y,0};
  if(ab(v.x)>extent.x+.0001f||ab(v.y)>extent.y+.0001f)return false;
  if(p.mat>>28==4){
   float w=halfWidth(v.x);lo=p.centre.z-w;hi=p.centre.z+w;return hi>lo;
  }
  lo=-1e6f;hi=1e6f;
  for(int j=0;j<3;j++){
   float k=axes[j].z,a=dot(v,axes[j]),h=axis(p.half,j);
   if(ab(k)<.00001f){if(ab(a)>h+.0001f)return false;continue;}
   float u=(-h-a)/k,w=(h-a)/k;
   lo=mx(lo,mn(u,w));hi=mn(hi,mx(u,w));
   if(hi<=lo)return false;
  }
  lo+=p.centre.z;hi+=p.centre.z;return true;
 }
 bool touchesCell(V centre,float halfCell)const{
  V q=centre-p.centre;
  for(int j=0;j<3;j++){
   V n=axes[j];float pad=halfCell*(ab(n.x)+ab(n.y)+ab(n.z));
   float half=j==2?halfWidth(dot(q,axes[0])-halfCell*(p.mat&0x01000000u?-1.f:1.f)):axis(p.half,j);
   if(ab(dot(q,n))>=half+pad-.0001f)return false;
  }
  return true;
 }
};
struct Slice {
 Room* wet;
 int count;
 float capacity;
 V centroid;
 Room bounds;
 float share; // of it that water can take: the rest is engines, tanks and cargo
};
// What a hull weighs when it floats level, and what each side of a joint carries.
struct Ballast {float v;V m;};
struct Profile {
 Room* wet;
 int count;
 Slice hold[mostCells];
 mutable Ballast hull,ahead[mostCells];mutable bool weighed;
};
static Room clipped(Room r,float xmin,float xmax){
 r.lo.x=mx(r.lo.x,xmin);r.hi.x=mn(r.hi.x,xmax);return r;
}
static bool contains(const Slice& slice,V p){
 if(!inside(slice.bounds,p))return false;
 for(int i=0;i<slice.count;i++)if(inside(slice.wet[i],p))return true;
 return false;
}
static float volume(const Slice& slice,const Frame& frame,float y,float xmin=-1e6f,float xmax=1e6f){
 float sum=0;
 for(int i=0;i<slice.count;i++){
  Room r=clipped(slice.wet[i],xmin,xmax);float size=measure(r)*slice.share;
  if(size>0)sum+=r.sounding(frame).fraction(y)*size;
 }
 return sum;
}
// How much of a space lies below each of many heights, worked out in one go for
// one attitude of the ship. Every question about its water then asks this.
struct Curve {
 static constexpr int steps=48;
 float lo,each,v[steps+1];
 void build(const Slice& slice,const Frame& frame,float xmin=-1e6f,float xmax=1e6f){
  const bool whole=xmin<=slice.bounds.lo.x&&xmax>=slice.bounds.hi.x;
  auto extent=(whole?slice.bounds:clipped(slice.bounds,xmin,xmax)).sounding(frame);
  lo=extent.mid-extent.span();each=mx(.0001f,2*extent.span()/steps);float full[steps+2];for(int i=0;i<=steps;i++)v[i]=full[i]=0;full[steps+1]=0;
  for(int i=0;i<slice.count;i++){
   Room r=whole?slice.wet[i]:clipped(slice.wet[i],xmin,xmax);const float size=measure(r)*slice.share;if(size<=0)continue;
   auto g=r.sounding(frame);const float s=g.span();int a=int(clamp((g.mid-s-lo)/each,0,float(steps))),b=int(clamp((g.mid+s-lo)/each,0,float(steps)))+1;
   for(int k=a;k<=steps&&k<=b;k++)v[k]+=size*g.fraction(lo+each*k);
   if(b+1<=steps)full[b+1]+=size;
  }
  for(int i=1;i<=steps;i++){full[i]+=full[i-1];v[i]+=full[i];}
 }
 float below(float y)const{float t=(y-lo)/each;if(t<=0)return 0;if(t>=steps)return v[steps];int i=int(t);return v[i]+(v[i+1]-v[i])*(t-i);}
 // The height that much water comes up to, and how wide its surface is there.
 float height(float amount,float* area=nullptr)const{
  int a=0,b=steps;while(b-a>1){int c=(a+b)/2;if(v[c]<=amount)a=c;else b=c;}
  const float step=mx(.00001f,v[a+1]-v[a]);if(area)*area=step/each;
  return lo+each*(a+clamp((amount-v[a])/step,0,1));
 }
};
static float volume(const Slice& slice,float xmin,float xmax){
 if(xmin<=slice.bounds.lo.x&&xmax>=slice.bounds.hi.x)return slice.capacity;
 float sum=0;
 for(int i=0;i<slice.count;i++)sum+=measure(clipped(slice.wet[i],xmin,xmax));
 return sum*slice.share;
}
static float fraction(const Slice& slice,const Frame& frame,float y,float xmin=-1e6f,float xmax=1e6f){
 float capacity=volume(slice,xmin,xmax);
 return capacity>0?clamp(volume(slice,frame,y,xmin,xmax)/capacity,0,1):0;
}
static float level(const Slice& slice,const Frame& frame,float fill,float xmin=-1e6f,float xmax=1e6f){
 if(slice.count>24&&fill>0){Curve c;c.build(slice,frame,xmin,xmax);return c.height(clamp(fill,0,1)*c.v[Curve::steps]);}
 float target=fill*volume(slice,xmin,xmax);
 if(target<=0){auto g=slice.bounds.sounding(frame);return g.mid-g.span();}
 Sounding extent=clipped(slice.bounds,xmin,xmax).sounding(frame);
 float lo=extent.mid-extent.span(),hi=extent.mid+extent.span();
 for(int i=0;i<16;i++){
  float y=(lo+hi)*.5f;
  if(volume(slice,frame,y,xmin,xmax)<target)lo=y;else hi=y;
 }
 return (lo+hi)*.5f;
}
static bool adjacent(float a,float b){return ab(a-b)<.001f;}
static void append(Slice& slice,Room r,int budget){
 float capacity=measure(r);
 if(capacity<=.000001f)return;
 slice.bounds=slice.count?Room{low(slice.bounds.lo,r.lo),high(slice.bounds.hi,r.hi)}:r;
 slice.centroid+=(r.lo+r.hi)*(.5f*capacity);
 slice.capacity+=capacity;
 for(int i=slice.count-1;i>=0;i--){
  Room& q=slice.wet[i];
  if(adjacent(q.hi.x,r.lo.x)&&adjacent(q.lo.y,r.lo.y)&&adjacent(q.hi.y,r.hi.y)&&
     adjacent(q.lo.z,r.lo.z)&&adjacent(q.hi.z,r.hi.z)){
   q.hi.x=r.hi.x;
   return;
  }
 }
 if(slice.count>=budget)fail("Marine pressure volume budget");
 slice.wet[slice.count++]=r;
}
struct Span {float lo,hi;};
static void add(Span* spans,int& count,float lo,float hi){
 if(hi<=lo)return;
 int i=0;
 while(i<count&&spans[i].hi<lo-.007f)++i;
 int j=i;
 while(j<count&&spans[j].lo<=hi+.007f){
  lo=mn(lo,spans[j].lo);hi=mx(hi,spans[j].hi);++j;
 }
 if(i==j){
  for(int k=count;k>i;k--)spans[k]=spans[k-1];
  ++count;
 }else{
  int removed=j-i-1;
  for(int k=j;k<count;k++)spans[k-removed]=spans[k];
  count-=removed;
 }
 spans[i]={lo,hi};
}
static void addHeight(float* values,int& count,float y){
 int i=0;
 while(i<count&&values[i]<y-.003f)++i;
 if(i<count&&ab(values[i]-y)<=.003f)return;
 for(int j=count;j>i;j--)values[j]=values[j-1];
 values[i]=y;++count;
}
static void cacheSlice(Slice& slice){
 if(!slice.count){dealloc(slice.wet);slice.wet=nullptr;return;}
 slice.centroid=slice.centroid/slice.capacity;
 auto* boxes=(Room*)alloc(slice.count*sizeof(Room));
 for(int i=0;i<slice.count;i++)boxes[i]=slice.wet[i];
 dealloc(slice.wet);slice.wet=boxes;
}
// Sample each plate course independently. The keel cross-section splits
// separate pontoons, while opposing pressure faces enclose the floodable air.
static Profile buildProfile(int vessel){
 const U type=MarineKit::craft(vessel).type;
 int count=0;float xmin=1e6f,xmax=-1e6f;
 original(vessel,[&](Piece q){if(q.shell)++count;});
 auto* panels=(Shape*)alloc(count*sizeof(Shape));
 int panelCount=0;
 original(vessel,[&](Piece q){
  if(!q.shell)return;
  Shape s({q.p,q.h,q.mat});panels[panelCount++]=s;
  xmin=mn(xmin,q.p.x-s.extent.x);xmax=mx(xmax,q.p.x+s.extent.x);
 });
 if(count==0){dealloc(panels);return {};}
 constexpr int budget=4096;
 Slice envelope={};envelope.wet=(Room*)alloc(budget*sizeof(Room));
 Profile result={};
 for(int i=0;i<bays(type);i++)result.hold[i].wet=(Room*)alloc(budget*sizeof(Room));
 auto* local=(int*)alloc(count*sizeof(int));
 auto* heights=(float*)alloc((2*count+4)*sizeof(float));
 auto* keel=(Span*)alloc(count*sizeof(Span));
 auto* walls=(Span*)alloc(count*sizeof(Span));
 int stations=int(clamp((xmax-xmin)*1.5f,12,type>=U(MarineKit::Own::firstType)?72.f:48.f));
 for(int j=0;j<stations;j++){
  float a=xmin+(xmax-xmin)*j/stations,b=xmin+(xmax-xmin)*(j+1)/stations;
  float x=(a+b)*.5f,floor=1e6f;
  int nearby=0,n=0;
  for(int i=0;i<count;i++){
   const auto& s=panels[i];
   if(ab(s.p.centre.x-x)>s.extent.x+.0001f)continue;
   local[nearby++]=i;
   floor=mn(floor,s.p.centre.y-s.extent.y);
   if(drawn(type))continue;
   addHeight(heights,n,mn(deck[type],s.p.centre.y-s.extent.y));
   addHeight(heights,n,mn(deck[type],s.p.centre.y+s.extent.y));
  }
  // The plates of a drawn hull lean every way. Take even slices of it instead.
  if(drawn(type)&&nearby){const float base=-plans(type).spec[6];for(;n<=9;n++)heights[n]=base+.03f+(deck[type]-base-.03f)*n/9;}
  if(n<2)continue;
  int groups=0;
  for(int i=0;i<nearby;i++){
   float lo,hi;
   if(panels[local[i]].span(x,floor+.026f,lo,hi))add(keel,groups,lo,hi);
  }
  if(!groups)continue;
  for(int k=0;k<n-1;k++){
   float y0=heights[k],y1=heights[k+1],y=(y0+y1)*.5f;
   int spans=0;
   for(int i=0;i<nearby;i++){
    float lo,hi;
    if(panels[local[i]].span(x,y,lo,hi))add(walls,spans,lo,hi);
   }
   for(int group=0;group<groups;group++){
    float zlo=group?.5f*(keel[group-1].hi+keel[group].lo):-1e6f;
    float zhi=group+1<groups?.5f*(keel[group].hi+keel[group+1].lo):1e6f;
    float outerLo=1e6f,outerHi=-1e6f,innerHi=-1e6f;
    for(int i=0;i<spans;i++){
     float lo=mx(zlo,walls[i].lo),hi=mn(zhi,walls[i].hi);
     if(hi<=lo)continue;
     if(innerHi>-1e5f&&lo>innerHi+.007f){
      // Bulkheads keep their original save indices, including sections
      // whose true hull extends beyond the old rectangular hold.
      for(int bay=0;bay<bays(type);bay++){
       float stopA=bay>=4?stern(type):bay&1?(large(type)?stem(type):0):xmin;
       float stopB=bay>=4?stem(type):bay&1?xmax:large(type)?stern(type):0;
       if(drawn(type)){stopA=bay<2?xmin:startX(type,bay);stopB=bay>=bays(type)-2?xmax:endX(type,bay);}
       float left=starboard(bay,type)?mx(0,innerHi):innerHi;
       float right=starboard(bay,type)?lo:mn(0,lo);
       append(result.hold[bay],{{mx(a,stopA),y0,left},{mn(b,stopB),y1,right}},budget);
      }
     }
     outerLo=mn(outerLo,lo);outerHi=mx(outerHi,hi);innerHi=hi;
    }
    append(envelope,{{a,y0,outerLo},{b,y1,outerHi}},budget);
   }
  }
 }
 dealloc(walls);dealloc(keel);dealloc(heights);dealloc(local);dealloc(panels);
 for(int i=0;i<bays(type);i++){
  auto& hold=result.hold[i];
  if(!hold.count){
   // An old solid model can still carry its original authored bay.
   Damage intact={};append(hold,room(intact,type,i),budget);
  }
  cacheSlice(hold);hold.share=!drawn(type)?1.f:MarineKit::length[type]>30?.62f:.86f;hold.capacity*=hold.share;
 }
 cacheSlice(envelope);envelope.share=1;result.wet=envelope.wet;result.count=envelope.count;
 return result;
}
static const Profile& profile(int vessel){
 // River traffic reuses the same nine authored designs across many instances.
 static Profile cache[6+MarineKit::oceanCount];static bool ready[6+MarineKit::oceanCount];
 U t=MarineKit::craft(vessel).type;
 U model=vessel>=MarineKit::first?6+vessel-MarineKit::first:t;
 if(!ready[model]){cache[model]=buildProfile(vessel);ready[model]=true;}
 return cache[model];
}
// Optional material metadata for new modular interiors. Closed leaves act
// as separators during the bake, even when they will start open in play.
constexpr U pressureMaterial=1u<<11,closureMaterial=1u<<12;
template<class Plan>static bool detect(Plan& layout,const Panel* panels,int n){
 if(!n)return false;
 V lo=panels[0].centre,hi=lo;
 for(int i=0;i<n;i++){
  Shape s(panels[i]);lo=low(lo,s.p.centre-s.extent);hi=high(hi,s.p.centre+s.extent);
 }
 constexpr float h=.25f;
 lo-=V{1,1,1};
 int nx=int((hi.x-lo.x)/h)+5,ny=int((hi.y-lo.y)/h)+5,nz=int((hi.z-lo.z)/h)+5;
 if(nx>1600||ny>400||nz>600||nx*ny*nz>12000000)return false;
 int plane=nx*ny,total=plane*nz;
 B* cells=make<B>(total);int* queue=make<int>(total);
 memset(cells,0,total);
 auto point=[&](int j){return lo+V{float(j%nx),float(j/nx%ny),float(j/plane)}*h;};
 for(int i=0;i<n;i++){
  Shape s(panels[i]);V a=(s.p.centre-s.extent-lo)/h,b=(s.p.centre+s.extent-lo)/h;
  for(int z=int(a.z);z<=b.z+1;z++)for(int y=int(a.y);y<=b.y+1;y++)for(int x=int(a.x);x<=b.x+1;x++){
   int j=x+y*nx+z*plane;
   if(s.touchesCell(point(j),h*.5f))cells[j]=255;
  }
 }
 bool ok=true;
 for(int seed=0;seed<total;seed++)if(!cells[seed]){
  int first=0,last=1;queue[0]=seed;
  B label=seed?layout.count+2:1;cells[seed]=label;
  V a=point(seed),b=a;
  while(first<last){
   int j=queue[first++];V p=point(j);a=low(a,p);b=high(b,p);
   auto addCell=[&](int k){if(!cells[k]){cells[k]=label;queue[last++]=k;}};
   if(j%nx)addCell(j-1);if(j%nx<nx-1)addCell(j+1);
   if(j/nx%ny)addCell(j-nx);if(j/nx%ny<ny-1)addCell(j+nx);
   if(j>=plane)addCell(j-plane);if(j<total-plane)addCell(j+plane);
  }
  if(!seed)continue;
  if(layout.count>=64){ok=false;break;}
  V pad={h*.5f,h*.5f,h*.5f};a-=pad;b+=pad;
  // Refuse concave spaces instead of flooding through their bounding walls.
  if(measure({a,b})>last*h*h*h*1.04f){ok=false;break;}
  layout.add(a.x,b.x,a.y,a.z,b.z,b.y-a.y);
 }
 for(int i=0;ok&&i<n;i++)if(panels[i].mat&closureMaterial){
  auto p=panels[i];V r=p.half;
  int axisId=r.y<mn(r.x,r.z)?1:r.x<r.z?0:2;
  V side=unit(axisId)*(axis(r,axisId)+h);
  int a=layout.find(p.centre+side),b=layout.find(p.centre-side);
  if(a<0){int t=a;a=b;b=t;}
  if(a<0||a==b||layout.doors>=128){ok=false;break;}
  if(axisId==1)layout.well({p.centre.x,layout.rooms[a].lo.y,p.centre.z},2*r.z,2*r.x);
  else{
   layout.door(a,p.centre.x,p.centre.z,2*(axisId==0?r.z:r.x),b);
   auto& door=layout.ports[layout.doors-1].aperture;
   door.sill.y=p.centre.y-r.y;door.height=2*r.y;
  }
 }
 dealloc(cells);dealloc(queue);
 return ok&&layout.count;
}
}
