// Kingshaven and London vessels. Included within Actors after Passage and Model.
// The save contains cuts in the authored panel frame, never world-space mesh
// data. Rendering, subsequent hits and ray casts use the same surviving boxes.
namespace Hull {
constexpr int maxCuts=112;
constexpr float deck[]={.68f,.68f,1.50f,1.16f,1.57f,1.62f,4.8f,4.f,1.45f};
static bool large(U type){return type==6||type==7;}
static float seaLevel(){return merseyMode?merseyOrigin.y-1.19f:-4.f;}
struct Cut {
 int16_t x,y,z,r; // 1/256 metre
 V point()const{return V{float(x),float(y),float(z)}*(1.f/256);}
 float radius()const{return r*(1.f/256);}
};
struct Section {
 float draft,down,tilt,spin,roll,rock;
};
struct Damage {
 Cut cuts[maxCuts];
 U count;
 float water[4]; // aft/bow, port/starboard
 float list,trim,depth,rollRate,trimRate,down,engine;
 U gone;
 // Aft and forward fragments retain independent motion about the fracture.
 Section end[2];
 float strain,seam,age,bias,hinge;
 U prior; // cut count when the hull parted
};
static_assert(sizeof(Damage)<=1024);
static bool parted(const Damage& d){return d.age>0;}
static float flood(const Damage& d){return .25f*(d.water[0]+d.water[1]+d.water[2]+d.water[3]);}
static float drop(const Damage& d){return d.depth;}
static bool sunk(const Damage& d){return d.gone!=0;}
static float power(const Damage& d){
 // Water in the aft machinery spaces can disable propulsion before
 // the bow loses buoyancy. A broken hull can never take power.
 float aft=.5f*(d.water[0]+d.water[2]);
 float wet=mx(flood(d),aft*.84f);
 return sunk(d)||parted(d)?0:(1-d.engine)*clamp(1.25f-2.18f*wet,0,1);
}
static bool valid(const Damage& d,int vessel){
 if(U(vessel)>=Passage::nShips+MarineKit::oceanCount||d.count>maxCuts||d.gone>1)return false;
 if(!(d.age>=0&&d.age<120&&d.strain>=0&&d.strain<2&&ab(d.seam)<=24&&
      ab(d.hinge)<=24&&ab(d.bias)<=1&&d.prior<=d.count))return false;
 if(parted(d)&&(!d.prior||vessel<Passage::nShips||vessel==Passage::nShips+2))return false;
 for(auto& e:d.end)if(!(e.draft>=-14&&e.draft<155&&ab(e.down)<8&&ab(e.tilt)<1.56f&&
                         ab(e.spin)<4&&ab(e.roll)<1.56f&&ab(e.rock)<4))return false;
 for(U i=0;i<d.count;i++){
  auto& c=d.cuts[i];V p=c.point();
  if(c.r<=0||c.radius()>64||ab(p.x)>108||ab(p.y)>64||ab(p.z)>32)return false;
 }
 for(float q:d.water)if(!(q>=0&&q<=1))return false;
 return d.engine>=0&&d.engine<=1&&ab(d.list)<1.6f&&ab(d.trim)<.8f&&
    d.depth>=0&&d.depth<96&&ab(d.rollRate)<4&&ab(d.trimRate)<4&&ab(d.down)<6;
}
// Match the renderer's X roll, Z tilt, then model yaw. Positive list
// immerses starboard. Positive trim raises the bow.
struct Frame {
 float c,s,a,b,h,x,pivot,trim,roll;
 explicit Frame(const Damage& d,float panelX=0):h(d.depth),x(0),pivot(0),trim(d.trim),roll(d.list){
  if(parted(d)){
   bool bow=panelX>=d.seam;
   const Section& e=d.end[bow];
   trim=e.tilt;roll=e.roll;h=e.draft;pivot=d.seam;
   x=d.hinge+(bow?1.f:-1.f)*mn(11.f,d.age*1.22f);
  }
  c=cosf(trim);s=sinf(trim);a=cosf(roll);b=sinf(roll);
 }
 V turn(V q)const{
  float y=a*q.y-b*q.z;
  return {c*q.x-s*y,s*q.x+c*y,b*q.y+a*q.z};
 }
 V undo(V q)const{
  float y=-s*q.x+c*q.y;
  return {c*q.x+s*q.y,a*y+b*q.z,-b*y+a*q.z};
 }
 V at(V q)const{q.x-=pivot;return turn(q)+V{x,-h,0};}
 V from(V q)const{V r=undo(q-V{x,-h,0});r.x+=pivot;return r;}
};
static V place(const Damage& d,V panel){return Frame(d,panel.x).at(panel);}
static V local(const Damage& d,V heading){
 if(!parted(d))return Frame(d).from(heading);
 V aft=Frame(d,-100).from(heading),bow=Frame(d,100).from(heading);
 if(aft.x<d.seam&&bow.x>=d.seam)return ab(aft.y-5)<ab(bow.y-5)?aft:bow;
 if(aft.x<d.seam)return aft;
 if(bow.x>=d.seam)return bow;
 return heading.x<d.hinge?aft:bow;
}
static V helm(int vessel){
 constexpr V eyes[]={{.22f,1.57f,.41f},{1.59f,1.27f,.62f},{8.43f,4.84f,.51f},
                    {8.39f,4.91f,.63f},{4.38f,5.02f,.48f},{-13.81f,5.62f,0}};
 U k=MarineKit::craft(vessel).type;
 return k<6?eyes[k]:MarineKit::bridge(k);
}
enum Divider:U {none,centreline,transverse};
struct Piece {
 V p,h;
 U rgb,mat;
 Divider divider;
};
// Bounds of the four internal spaces, inset from the actual shell.
// Clipper floats are separate. Never fill the air between the pontoons.
struct Hold {
 float aft,bow,floor,roof,inner,outer;
};
constexpr Hold holds[]={
 {-4.26f,2.42f,-.45f,.49f,0,1.185f},
 {-4.26f,2.42f,-.45f,.49f,0,1.185f},
 {-15.8f,10.4f,-.80f,.66f,2.08f,3.96f},
 {-13.92f,9.81f,-.87f,.49f,0,3.355f},
 {-8.29f,5.83f,-1.01f,1.23f,0,2.925f},
 {-21.59f,17.91f,-1.07f,1.21f,0,4.835f},
 {-58.f,45.f,-3.06f,4.50f,0,8.52f},
 {-49.f,38.f,-3.06f,3.70f,0,7.0f},
 {-10.27f,8.27f,-1.30f,1.24f,0,2.17f}
};
// Volume below a horizontal plane in a heeled rectangular compartment.
// Height is a sum of three uniform distances along the projected axes.
// Integrate over the two short axes and use symmetry above half full.
struct Sounding {
 float mid,a,b,c;
 Sounding(V centre,V size,const Frame& f):mid(f.at(centre).y),
  a(ab(f.s)*size.x),b(ab(f.c*f.a)*size.y),c(ab(f.c*f.b)*size.z){
  auto order=[](float& x,float& y){if(x<y){float t=x;x=y;y=t;}};
  order(a,b);order(b,c);order(a,b);
 }
 float span()const{return .5f*(a+b+c);}
 float fraction(float y)const{
  float t=span()-ab(y-mid);
  if(t<=0)return y>mid?1:0;
  float value;
  if(t>=b+c)value=(t-.5f*(b+c))/a;
  else{
   // Average the quadratic ramp over the shortest axis. A zero
   // projection is the upright limit, without division by zero.
   auto curve=[&](float x){
    if(x<=0)return 0.f;
    if(x<c)return x*x*x/(3*c);
    return x*(x-c)+c*c/3;
   };
   value=(curve(t)-curve(t-b)-curve(t-a))/(2*a*b);
  }
  value=clamp(value,0,.5f);
  return y>mid?1-value:value;
 }
 float level(float fill)const{
  if(fill<=0)return mid-span();
  if(fill>=1)return mid+span();
  float linear=mid+a*(fill-.5f);
  if(ab(linear-mid)<=a-span())return linear;
  float lo=mid-span(),hi=mid+span();
  for(int i=0;i<16;i++){
   float y=(lo+hi)*.5f;
   if(fraction(y)<fill)lo=y;else hi=y;
  }
  return (lo+hi)*.5f;
 }
};
struct Room {
 V lo,hi;
 Sounding sounding(const Frame& f)const{return Sounding((lo+hi)*.5f,hi-lo,f);}
 float level(const Frame& f,float amount)const{return sounding(f).level(amount);}
};
static Room room(const Damage& d,U type,int i){
 auto& h=holds[type];
 float cut=parted(d)?d.seam:0,lip=parted(d)?.95f:.043f;
 return {{i&1?cut+lip:h.aft,h.floor,i&2?h.inner+.043f:-h.outer},
         {i&1?h.bow:cut-lip,h.roof,i&2?h.outer:-h.inner-.043f}};
}
template<class F>static void original(int vessel,F visit){
 auto& boat=MarineKit::craft(vessel);
 for(U j=0;j<boat.count;j++){
  const auto& q=MarineKit::panel(vessel,j);
  V p=q.p,h=q.size*.5f;
  if(boat.type<6&&q.mat==4&&h.x>2&&p.y-h.y<-.3f){
   // River templates used a single solid block for the entire bilge.
   // Preserve its outer dimensions while exposing a real void on cuts.
   for(int sign=-1;sign<=1;sign+=2){
    visit(Piece{p+V{0,sign*(h.y-.05f),0},{h.x,.05f,h.z},q.rgb,q.mat});
    visit(Piece{p+V{0,0,sign*(h.z-.05f)},{h.x,h.y-.1f,.05f},q.rgb,q.mat});
    visit(Piece{p+V{sign*(h.x-.05f),0,0},{.05f,h.y-.1f,h.z-.1f},q.rgb,q.mat});
   }
  }else if(q.mat==5&&h.x>1&&h.z>1&&h.y>.21f){
   // Retain the glazing around an open wheelhouse interior.
   for(int side=-1;side<=1;side+=2){
    visit(Piece{p+V{side*(h.x-.054f),0,0},{.054f,h.y,h.z},q.rgb,q.mat});
    visit(Piece{p+V{0,0,side*(h.z-.054f)},{h.x-.108f,h.y,.054f},q.rgb,q.mat});
   }
  }else visit(Piece{p,h,q.rgb,q.mat});
 }
 // Internal dividers use a non-shell material. Damaging a partition
 // alone must not create a connection to the sea.
 auto& hold=holds[boat.type];
 float y=.5f*(hold.floor+hold.roof),height=.5f*(hold.roof-hold.floor);
 if(!hold.inner)visit(Piece{{.5f*(hold.aft+hold.bow),y,0},
    {.5f*(hold.bow-hold.aft),height,.042f},0x46555c,6,centreline});
 for(int sign=-1;sign<=1;sign+=2)
  visit(Piece{{0,y,sign*.5f*(hold.outer+hold.inner)},
     {.042f,height,.5f*(hold.outer-hold.inner)},0x46555c,6,transverse});
}
struct Breach {
 V sill;float height,width;
 float bow,starboard;
 float share(int i)const{return (i&1?bow:1-bow)*(i&2?starboard:1-starboard);}
};
// Integrate discharge over the height of a rectangular opening. Below
// both surfaces the head is constant. Above the lower surface it falls
// to zero at the higher one. Positive discharge enters the vessel.
static float discharge(const Breach& hole,const Frame& frame,float sea,float pool){
 float source=mx(sea,pool),sink=mn(sea,pool);
 float sill=frame.at(hole.sill).y;
 if(source<=sill||source-sink<.0001f)return 0;
 float vertical=mx(.001f,frame.a*frame.c);
 float top=mn(source,sill+hole.height*vertical);
 float shared=mx(0,mn(top,sink)-sill);
 float integral=shared*__builtin_sqrtf(source-sink);
 if(top>sink){
  float a=source-mx(sill,sink),b=mx(0,source-top);
  integral+=(2.f/3)*(a*__builtin_sqrtf(a)-b*__builtin_sqrtf(b));
 }
 return (sea>pool?1.f:-1.f)*.63f*hole.width*__builtin_sqrtf(19.62f)*integral/vertical;
}
struct Skin {
 const Damage* key;int vessel;
 Piece* part;int n,capacity;
 Cut record[maxCuts];
 U edits,prior;float seam;
 Breach leak[maxCuts];int leaks;
 float across[2],along[2]; // height of the lowest passage through each divider
 Piece debris[36];U fragments;
 // Runtime cache only. A split samples timber from the actual missing
 // strip, separately from the preceding cut's debris reservoir.
 Piece torn[26];U tornCount,released,cabin,loose;
 float checkAt;
};
// Multiple large ships can share a MarineKit template. Cache by instance,
// and verify the actual cut list on access (a load can reuse an address).
static Skin cache[112];
static U victim;
static void discard(Skin& s){
 if(s.part)dealloc(s.part);
 s.part=nullptr;s.key=nullptr;
}
static U hash(U a){a^=a>>16;a*=0x7feb352du;a^=a>>15;a*=0x846ca68bu;return a^(a>>16);}
static float random01(U a){return float(hash(a)&65535)/65535;}
static void fragment(Skin& m,Piece p){
 // Reservoir sample the newly lost material. A long split can expose
 // hundreds of different pieces, but only a bounded number need to fly.
 U i=m.fragments++;
 if(i>=36)i=hash(i+m.edits*271u)%(i+1);
 if(i<36)m.debris[i]=p;
}
static void append(Skin& m,Piece p){
 if(m.n<m.capacity)m.part[m.n++]=p;
 else fragment(m,p);
}
static V minimum(V a,V b){return {mn(a.x,b.x),mn(a.y,b.y),mn(a.z,b.z)};}
static V maximum(V a,V b){return {mx(a.x,b.x),mx(a.y,b.y),mx(a.z,b.z)};}
static bool touches(Piece p,Piece q){
 V delta=p.p-q.p,h=p.h+q.h;
 // The original lifeboat davits and ceiling fittings have clearance
 // around their mounts. Allow that clearance while following a support.
 constexpr float gap=.265f;
 return ab(delta.x)<=h.x+gap&&ab(delta.y)<=h.y+gap&&ab(delta.z)<=h.z+gap;
}
// Follow load paths from the largest piece of keel. Rails, masts, glazing,
// cargo and even a severed bow can separate when their last support goes.
template<class F>static void bins(const Piece& q,float pad,F visit){
 V h=q.h+V{pad,pad,pad};
 auto cell=[](float x,int middle,int count){return int(clamp(fl(x*.5f)+middle,0,count-1));};
 V a=q.p-h,b=q.p+h;
 int x0=cell(a.x,48,96),x1=cell(b.x,48,96);
 int y0=cell(a.y,6,32),y1=cell(b.y,6,32);
 int z0=cell(a.z,12,24),z1=cell(b.z,12,24);
 for(int x=x0;x<=x1;x++)for(int y=y0;y<=y1;y++)for(int z=z0;z<=z1;z++)
  visit((x*32+y)*24+z);
}
static void supports(Skin& m){
 if(!m.n)return;
 // Local bins keep the search bounded on ships with thousands of rooms
 // and fittings. Each connected node leaves its candidate lists once.
 struct Link{int id,next;};
 static int heads[96*32*24];
 int links=0,root=0,keel[]={-1,-1};float largest=-1,span[]={0,0};
 U type=MarineKit::craft(m.vessel).type;
 float reach=MarineKit::length[type]*.35f;
 for(int i=0;i<m.n;i++){
  auto& q=m.part[i];
  float weight=q.h.x*q.h.y*q.h.z*(q.p.y-q.h.y<0?1000.f:1.f);
  if(weight>largest){largest=weight;root=i;}
  // Each end of an oceangoing hull has its own buoyant keel. A cut
  // through the middle must never discard the entire other half.
  int j=q.p.x>0;
  if(large(type)&&ab(q.p.x)>reach&&q.p.y<0&&weight>span[j]){span[j]=weight;keel[j]=i;}
  bins(q,0,[&](int k){++links;});
 }
 Link* link=(Link*)alloc((links+1)*sizeof(Link)+m.n*(sizeof(int)+1));
 int* queue=(int*)(link+links+1);B* fixed=(B*)(queue+m.n);
 for(int& head:heads)head=0;
 links=0;
 for(int j=0;j<m.n;j++)bins(m.part[j],0,[&](int k){
  link[++links]={j,heads[k]};heads[k]=links;
 });
 int n=0,next=0;
 for(int j:keel)if(j>=0){fixed[j]=1;queue[n++]=j;}
 if(!n){fixed[root]=1;queue[n++]=root;}
 while(next<n&&n<m.n){
  auto& a=m.part[queue[next++]];
  bins(a,.265f,[&](int k){
   int* at=heads+k;
   while(*at){
    auto& e=link[*at];int j=e.id;
    if(!fixed[j]&&touches(a,m.part[j])){fixed[j]=1;queue[n++]=j;}
    if(fixed[j])*at=e.next;else at=&e.next;
   }
  });
 }
 if(n!=m.n){
  int kept=0;
  for(int j=0;j<m.n;j++){
   if(fixed[j])m.part[kept++]=m.part[j];
   else fragment(m,m.part[j]);
  }
  m.n=kept;
 }
 dealloc(link);
}
static void split(Skin& m,Piece q,V lo,V hi,V a,V b){
 // Peel off disjoint slabs around the removed centre. Thin metal slivers
 // break away. Larger edges expose the dark backing of the torn plating.
 auto keep=[&](V p,V r,float thickness){
  if(thickness<.036f)return;
  U tint=q.rgb;
  if(thickness<.16f&&q.mat!=5&&tint!=0xffefc9)tint=((tint&0xfefefe)>>1)+0x221d1a;
  append(m,{(p+r)*.5f,(r-p)*.5f,tint,q.mat,q.divider});
 };
 keep(lo,{a.x,hi.y,hi.z},a.x-lo.x);
 keep({b.x,lo.y,lo.z},hi,hi.x-b.x);
 keep({a.x,lo.y,lo.z},{b.x,a.y,hi.z},a.y-lo.y);
 keep({a.x,b.y,lo.z},{b.x,hi.y,hi.z},hi.y-b.y);
 keep({a.x,a.y,lo.z},{b.x,b.y,a.z},a.z-lo.z);
 keep({a.x,a.y,b.z},{b.x,b.y,hi.z},hi.z-b.z);
 fragment(m,{(a+b)*.5f,(b-a)*.5f,q.rgb,q.mat});
}
static bool carve(Skin& m,Cut cut){
 V p=cut.point();float r=cut.radius();
 // Two intersecting cuts give stepped shoulders instead of deleting an
 // entire 40 metre strip when a single spot on the barge is struck.
 V axes[]={{1,.67f,.79f},{.69f,1,1}};
 m.fragments=0;
 float freeboard=deck[MarineKit::craft(m.vessel).type];
 V low={128,128,128},high={-128,-128,-128};
 float lost=0,bow=0,starboard=0;
 for(V e:axes){
  V half=e*r;
  for(int i=m.n-1;i>=0;i--){
   Piece q=m.part[i];
   V lo=q.p-q.h,hi=q.p+q.h;
   if(m.prior&&((q.p.x>=m.seam)!=(p.x>=m.seam)))continue;
   V a=maximum(lo,p-half),b=minimum(hi,p+half),size=b-a;
   if(size.x<.0001f||size.y<.0001f||size.z<.0001f)continue;
   // A tear in the keel or waterline plating admits water. A dry
   // aperture can open later as a second breach lists the vessel.
   if(lo.y<freeboard&&(q.mat&255)==4){
    low=minimum(low,a);high=maximum(high,b);
    // Weight by stripped plating. A through-cut may punch a much
    // smaller opening in the opposite side of a narrow launch.
    float volume=size.x*size.y*size.z;
    lost+=volume;
    bow+=volume*clamp(b.x/size.x,0,1);
    starboard+=volume*clamp(b.z/size.z,0,1);
   }
   if(q.divider!=none){
    auto& hold=holds[MarineKit::craft(m.vessel).type];
    float sill=clamp((a.y-hold.floor)/(hold.roof-hold.floor),0,1);
    for(int j=0;j<2;j++){
     if(q.divider==centreline&&(j?b.x>0:a.x<0))m.across[j]=mn(m.across[j],sill);
     if(q.divider==transverse&&(j?b.z>0:a.z<0))m.along[j]=mn(m.along[j],sill);
    }
   }
   m.part[i]=m.part[--m.n];
   split(m,q,lo,hi,a,b);
  }
 }
 if(!m.fragments)return false;
 if(low.y<high.y&&m.leaks<maxCuts){
  // Several adjacent strakes can open in one impact. Count their
  // combined span once instead of limiting the hole to one panel.
  V sill={clamp(p.x,low.x,high.x),low.y,clamp(p.z,low.z,high.z)};
  m.leak[m.leaks++]={sill,high.y-low.y,mx(high.x-low.x,high.z-low.z),
                     bow/lost,starboard/lost};
 }
 supports(m);
 return true;
}
// Tear the actual cross section. Cut wide floors into staggered strips
// here, once, so the exposed ribs, deck edges and collision surfaces agree.
static void fracture(Skin& m,float seam){
 m.prior=m.edits;m.seam=seam;
 m.tornCount=0;
 for(int i=m.n-1;i>=0;i--){
  Piece q=m.part[i];V lo=q.p-q.h,hi=q.p+q.h;
  if(lo.x>seam+1||hi.x<seam-1)continue;
  m.part[i]=m.part[--m.n];
  int strips=1+int(q.h.z*.57f);
  float w=2*q.h.z/strips;
  for(int j=0;j<strips;j++){
   float z=lo.z+(j+.5f)*w;
   U seed=U(int(z*31))*73u+U(int(q.p.y*13))*911u;
   float lip0=.1f+.85f*random01(seed),lip1=.1f+.85f*random01(seed+1);
   float a=mx(lo.x,seam-lip0),b=mn(hi.x,seam+lip1);
   if(q.divider==none&&(q.mat&255)==6&&b-a>.045f){
    U j=m.tornCount++;
    if(j>=26)j=hash(seed)%(j+1);
    if(j<26)m.torn[j]={{(a+b)*.5f,q.p.y,z},{(b-a)*.5f,q.h.y,w*.5f},q.rgb,6};
   }
   for(int side=0;side<2;side++){
    float lip=.1f+.85f*random01(seed+side);
    float left=side?mx(seam+lip,lo.x):lo.x;
    float right=side?hi.x:mn(seam-lip,hi.x);
    if(right-left<.055f)continue;
    append(m,{{(left+right)*.5f,q.p.y,z},{(right-left)*.5f,q.h.y,w*.5f},q.rgb,q.mat,q.divider});
   }
  }
 }
 supports(m);
}
static Skin& skin(const Damage& d,int vessel){
 Skin* m=nullptr;
 for(auto& s:cache)if(s.key==&d&&s.vessel==vessel){m=&s;break;}
 if(!m){
  for(auto& s:cache)if(!s.key){m=&s;break;}
  if(!m){m=&cache[(victim++)%(sizeof(cache)/sizeof(*cache))];discard(*m);}
  m->key=&d;m->vessel=vessel;m->edits=0;
  m->capacity=int(MarineKit::craft(vessel).count)+4096;
  m->part=(Piece*)alloc(m->capacity*sizeof(Piece));
 }
 bool match=m->edits<=d.count&&m->edits!=0&&(!parted(d)||m->prior||m->edits<=d.prior)&&
   (!m->prior||(m->prior==d.prior&&m->seam==d.seam&&parted(d)));
 for(U i=0;match&&i<m->edits;i++){
  auto a=m->record[i],b=d.cuts[i];match=a.x==b.x&&a.y==b.y&&a.z==b.z&&a.r==b.r;
 }
 if(!match){
  m->prior=m->edits=m->n=m->leaks=0;
  m->released=m->cabin=m->loose=m->tornCount=0;m->checkAt=0;
  for(int i=0;i<2;i++){
   U type=MarineKit::craft(vessel).type;
   m->across[i]=large(type)?.82f:type==2?.67f:.36f;
   m->along[i]=large(type)?.85f:.42f;
  }
  original(vessel,[&](Piece p){append(*m,p);});
 }
 for(;;){
  if(parted(d)&&!m->prior&&m->edits==d.prior)fracture(*m,d.seam);
  if(m->edits>=d.count)break;
  auto cut=d.cuts[m->edits];
  carve(*m,cut);m->record[m->edits++]=cut;
 }
 return *m;
}
template<class F>static void each(const Damage& d,int vessel,F f){
 if(!d.count){original(vessel,f);return;}
 auto& m=skin(d,vessel);
 for(int i=0;i<m.n;i++)f(m.part[i]);
}
static bool probe(const Damage& d,int vessel,V o,V dir,float& range,V& normal,bool wreck=false){
 if(sunk(d)&&!wreck)return false;
 Frame frame[]={Frame(d,-100),Frame(d,100)};
 V origin[]={frame[0].from(o),frame[1].from(o)};
 V ray[]={frame[0].undo(dir),frame[1].undo(dir)};
 V n;bool found=false;
 each(d,vessel,[&](const Piece& p){
  int j=parted(d)&&p.p.x>=d.seam;
  if(rayBox(origin[j],ray[j],p.p,p.h,range,n)){normal=frame[j].turn(n);found=true;}
 });
 return found;
}
static bool solid(const Damage& d,int vessel,V q){
 if(sunk(d))return false;
 bool here=false;
 each(d,vessel,[&](const Piece& p){
  V t=q-p.p;
  if(ab(t.x)<p.h.x+.012f&&ab(t.y)<p.h.y+.012f&&ab(t.z)<p.h.z+.012f)here=true;
 });
 return here;
}
static bool hit(Damage& d,int vessel,V point,float radius,bool wreck=false){
 if((sunk(d)&&!wreck)||!(radius>0))return false;
 V p=local(d,point);
 // A pulse is its effective range. Only the high-pressure core cuts
 // completely through metal. Direct contact tools retain their full cut.
 float r=clamp(radius<=.4f?radius:.4f+.64f*(radius-.4f),.12f,16);
 if(ab(p.x)>108||ab(p.y)>64||ab(p.z)>32)return false;
 Cut c={int16_t(p.x*256),int16_t(p.y*256),int16_t(p.z*256),int16_t(r*256)};
 Skin& m=skin(d,vessel);
 if(!carve(m,c))return false;
 if(d.count<maxCuts){
  d.cuts[d.count++]=c;m.record[m.edits++]=c;
 }else{
  // Bound the save even after sustained chipping. Enlarge the closest
  // previous cut enough to contain both stepped profiles. Never patch
  // an old hole back in by recycling its slot.
  int which=0;float best=128;
  for(int i=0;i<maxCuts;i++){
   V q=p-d.cuts[i].point();
   float need=r+mx(ab(q.x),mx(ab(q.y),ab(q.z)))*1.51f;
   if(need<best){best=need;which=i;}
  }
  auto& old=d.cuts[which];old.r=int16_t(mn(64,mx(old.radius(),best+.01f))*256);
  m.edits=0;skin(d,vessel);
 }
 U kind=MarineKit::craft(vessel).type;
 float length=MarineKit::length[kind],beam=MarineKit::beam[kind];
 // Transom motors on launches, a lower machinery space on heavier craft.
 V motor={-length*(kind<2?.93f:.68f),.12f,clamp(p.z,-beam*.41f,beam*.41f)};
 float reach=r+beam*.19f;
 float force=clamp(1-len(p-motor)/reach,0,1);
 d.engine=mn(1,d.engine+force*mn(1.65f,r/(.29f*MarineKit::mass[kind])));
 return true;
}
// A heavy, flooded end pulls down the unsupported span. A cut through
// transverse plating lowers the bending moment needed to tear it open.
static void bend(Damage& d,const Skin& m,float h,float half,float beam,float fill){
 if(fill<.18f)return;
 Frame frame(d);
 float weakness=0,worst=0,lever=0,seam=d.trim<0?-half*.09f:half*.09f;
 for(int i=0;i<m.leaks;i++){
  auto& q=m.leak[i];
  if(frame.at(q.sill).y<0)lever=mx(lever,ab(q.sill.x)/half);
  float lost=clamp(q.width/(beam*1.4f),0,1)*clamp(q.height/5,0,1);
  lost*=clamp((.40f-ab(q.sill.x)/half)*5,0,1);
  weakness+=lost;
  if(lost>worst){worst=lost;seam=clamp(q.sill.x,-half*.28f,half*.28f);}
 }
 // A ship capsizing on a midships leak has little longitudinal load.
 // Long unsupported ends or a torn cross section can still fail.
 float stress=2.6f*ab(d.trim)*clamp(lever*1.8f,0,1)+.67f*mn(1,weakness)-.31f;
 d.strain=mx(0,d.strain+h*stress);
 if(d.strain<1)return;
 d.engine=1;d.seam=seam;d.hinge=seam*cosf(d.trim);d.age=.0001f;d.prior=d.count;
 d.bias=clamp(-5*d.trim,-1,1);
 for(auto& e:d.end)e={d.depth-seam*sinf(d.trim),d.down,d.trim,d.trimRate,d.list,d.rollRate};
}
// Both torn ends take water freely. The lighter fragment initially
// pivots about its flooded break, lifting its intact end clear of the sea.
static void plunge(Damage& d,U type,float h,float half,float beam){
 d.age+=h;
 bool above=false;
 for(int j=0;j<2;j++){
  Section& e=d.end[j];
  float side=j?1.f:-1.f,bias=side*d.bias;
  float heavy=mx(0,bias),light=mx(0,-bias);
  float fall=clamp((d.age-2.6f)/6,0,1);
  float lever=half-side*d.seam;
  for(int i=j;i<4;i+=2){
   float flow=(.19f+.09f*heavy-.095f*light)*(1-d.water[i]);
   d.water[i]=mn(1,d.water[i]+h*flow);
  }
  float wet=.5f*(d.water[j]+d.water[j+2]);
  float target=side*(-.48f-.70f*heavy+light*(.98f+.43f*fall));
  float heel=d.list*(1+.19f*heavy-.23f*light)+side*.22f*fall;
  auto rotate=[&](float& angle,float& rate,float aim,float w){
   rate+=h*(w*w*(aim-angle)-1.68f*w*rate);
   angle=clamp(angle+h*rate,-1.45f,1.45f);
  };
  rotate(e.tilt,e.spin,target,.66f-.09f*heavy);
  rotate(e.roll,e.rock,clamp(heel,-1.26f,1.26f),.69f);
  float speed=(.56f+3.92f*wet+.68f*heavy)*(1-light*(.79f-.64f*fall));
  e.down+=h*.81f*(speed-e.down);
  e.draft=mn(146,e.draft+h*e.down);
  float top=mx(0,side*lever*sinf(e.tilt))+
   cosf(e.tilt)*(MarineKit::height[type]*cosf(e.roll)+beam*ab(sinf(e.roll)));
  if(e.draft<top+1)above=true;
 }
 d.down=mn(d.end[0].down,d.end[1].down);
 d.depth=clamp(mn(d.end[0].draft,d.end[1].draft),0,95);
 if(!above)d.gone=1;
}
// Effective floodable cubic metres, divided between four bilges. Keep
// water fractions on disk, deriving added tonnes on demand.
// The two deep-sea classes have ~13,300 and ~8,200 cubic metres
// inside their hold envelopes. Allow for taper, decks and machinery.
constexpr float volume[]={5.7f,7.6f,38,55,49,104,10800,6750,42};
static float tonnes(const Damage& d,U type){return flood(d)*volume[type]*1.025f;}
// Four bilges exchange water over their internal sills. Submerged area
// and hydrostatic head are measured in the current attitude, so a hole in
// the dry side can become a second inlet when the opposite end settles.
static void step(Damage& d,int vessel,float dt){
 if(!d.count||sunk(d)||dt<=0)return;
 auto& m=skin(d,vessel);
 if(!m.leaks&&m.n&&!parted(d))return;
 U type=MarineKit::craft(vessel).type;
 float beam=MarineKit::beam[type],half=MarineKit::length[type];
 float inertia=__builtin_sqrtf(MarineKit::mass[type]);
 if(!m.n){
  // Keep the splash and airborne fragments until the last pieces land.
  d.engine=1;d.depth+=dt;
  for(float& q:d.water)q=1;
  if(d.depth>2.3f)d.gone=1;
  return;
 }
 while(dt>0){
  float h=mn(dt,1.f/30);dt-=h;
  if(parted(d)){
   // A separated ocean hull has substantial residual displacement.
   plunge(d,type,h*.46f,half,beam);
   if(sunk(d))return;
   continue;
  }
  float total=0,wetSpan=0,opening=0,flow[4]={},level[4],balance[4];Frame frame(d);
  for(int i=0;i<4;i++){
   auto gauge=room(d,type,i).sounding(frame);
   level[i]=gauge.level(d.water[i]);balance[i]=gauge.fraction(0);
  }
  // Split each opening by its actual overlap with the partitions.
  // Averaging the locations of two unrelated leaks would also flood
  // the two dry corners and lose the direction of the initial list.
  for(int j=0;j<m.leaks;j++){
   auto& hole=m.leak[j];
   float sill=frame.at(hole.sill).y;
   float wet=mn(hole.height,mx(0,-sill)/mx(.01f,frame.c*frame.a));
   wetSpan+=hole.width*mn(1,wet/.35f);
   if(wet>0)opening+=hole.width*hole.height;
   for(int i=0;i<4;i++){
    if(hole.share(i)<=0)continue;
    flow[i]+=hole.share(i)*discharge(hole,frame,0,level[i]);
   }
  }
  // Water pours directly into the low side when it loses freeboard.
  for(int i=0;i<4;i++){
   V rim={half*(i&1?.74f:-.74f),deck[type],beam*(i&2?.89f:-.89f)};
   float head=-frame.at(rim).y;
   if(head>0&&level[i]<0&&d.water[i]<1)
    flow[i]+=half*head*__builtin_sqrtf(9.81f*mn(head,-level[i]));
   total+=ab(flow[i]);
  }
  float fill=flood(d);
  if(total<=0&&fill==0)return;
  float limitRate=mn(.42f,.126f+.0146f*wetSpan)/(.54f+.86f*inertia);
  // Narrow punctures remain pressure limited. A torn side admits
  // water much faster, then air vents and internal obstructions bound
  // the rate at which it can spread through a long machinery space.
  if(large(type))limitRate=mn(.017f,.00085f+.00128f*wetSpan);
  float scale=4*mn(1/volume[type],limitRate/mx(.001f,total));
  for(int i=0;i<4;i++){
   // A large hole in a small boat can equalise within a single step.
   // Prevent overshoot, including when the boat rolls back and drains.
   float change=h*flow[i]*scale,diff=balance[i]-d.water[i];
   d.water[i]+=clamp(change,mn(0,diff),mx(0,diff));
  }
  // Spill over a bulkhead or through a damaged divider. Each transfer
  // is bounded by the donor and receiver and conserves the stored water.
  auto spill=[&](int a,int b,float sill,float rate){
   if(d.water[a]<d.water[b]){int swap=a;a=b;b=swap;}
   float over=d.water[a]-mx(sill,d.water[b]);
   if(over<=0)return;
   float amount=over*mn(.5f,h*rate/inertia);
   d.water[a]-=amount;d.water[b]+=amount;
  };
  // Deep-sea hulls hold an isolated leak behind higher watertight
  // doors. Extensive shell loss opens lower service passages. A cut
  // through the divider itself always takes priority over these sills.
  float reserve=large(type)?clamp((4-opening)/3.4f,0,1):0;
  for(int i=0;i<2;i++){
   // Residual openings are above the engine beds. A catamaran's
   // transfer path across the two floats is higher and narrower.
   spill(i,i+2,large(type)?mn(m.across[i],.36f+.46f*reserve):m.across[i],type==2?.38f:.79f);
   spill(2*i,2*i+1,mn(m.along[i],.42f+.43f*reserve),.61f);
  }
  fill=flood(d);
  float heel=.5f*(d.water[2]+d.water[3]-d.water[0]-d.water[1]);
  float trim=.5f*(d.water[0]+d.water[2]-d.water[1]-d.water[3]);
  float stability=1+1.8f*fill;
  // A broad low cargo deck or twin pontoon resists heeling longer.
  constexpr float heelLimit[]={1.23f,1.17f,.68f,1.04f,.95f,.64f,1.11f,.81f,.89f};
  float limit=heelLimit[type],targetRoll=clamp(heel*stability,-.84f,.84f)*limit;
  if(large(type))targetRoll*=1-.52f*ab(trim);
  float targetTrim=clamp(trim*stability*beam/half*(large(type)?1.92f:1.f),-.46f,.46f);
  // Intact outboard spaces resist roll and trim. A single pinhole
  // can reach hydrostatic balance below the next compartment sill.
  targetRoll*=1-.78f*reserve;
  targetTrim*=1-.84f*reserve;
  // After the freeboard is gone, the vessel keeps the low side and
  // plunges instead of abruptly levelling as the last spaces flood.
  if(fill>.70f){
   float f=clamp((fill-.70f)*9,0,1);
   targetRoll+=(clamp(1.12f*d.list,-limit,limit)-targetRoll)*f;
   targetTrim+=(clamp(1.15f*d.trim,-.52f,.52f)-targetTrim)*f;
  }
  auto damp=[&](float& value,float& speed,float goal,float frequency){
   float w=frequency/inertia;
   speed+=h*(w*w*(goal-value)-1.44f*w*speed);
   value+=speed*h;
  };
  damp(d.list,d.rollRate,targetRoll,2.35f);
  damp(d.trim,d.trimRate,targetTrim,1.93f);
  if(fill<.77f){
   damp(d.depth,d.down,deck[type]*fill*1.16f,2.48f);
  }else{
   float terminal=mn(4.1f,.74f+.17f*inertia+beam*.18f);
   d.down+=h*(terminal-d.down)*1.3f/inertia;
   d.depth+=d.down*h;
  }
  d.depth=mx(0,d.depth);
  if(large(type))bend(d,m,h,half,beam,fill);
  float high=MarineKit::height[type]+beam*ab(sinf(d.list))+half*ab(sinf(d.trim));
  if(d.depth>high+.65f){
   d.gone=1;d.engine=1;return;
  }
 }
}
// Ejected parts are a bounded visual effect. They inherit ship velocity
// at the instant of detachment and no longer turn with the parent ship.
// Neither generating them nor advancing their splashes mutates Phys.
struct Flake {
 const Damage* key;
 V p,h,v;
 float yaw,spin,at,sea,splash;
 U rgb,mat;
};
static Flake flakes[768];static U cursor;
static V world(Model m,V p){return m.p+m.f*p.x+m.r*p.z+V{0,p.y,0};}
#include "marine_flotsam.inc"
static void clear(){
 Flotsam::reset();
 for(auto& s:cache)discard(s);
 for(auto& f:flakes)f.key=nullptr;
 cursor=victim=0;
}
#include "meridian_flakes.inc"
static void shed(const Damage& d,int vessel,Model model,float speed){
 if(!d.count)return;
 auto& s=skin(d,vessel);
 auto cut=d.cuts[d.count-1];
 float r=cut.radius();
 V centre=world(model,place(d,cut.point()));
 float sea=seaLevel();
 U num=s.fragments>36?36:s.fragments;
 if(!num)return;
 U previous=cursor;
 splinters(d,vessel,model,speed,s,num,centre,sea,r);
 Flotsam::chips(previous,cursor);
 Piece source=s.debris[0];
 puff({centre,clamp(r*.76f,.24f,1),source.rgb,source.mat&255,model.f*(speed*.55f)});
 for(U i=0;i<num;i++){
  Piece q=s.debris[i];U seed=hash(i+d.count*83+vessel*1543);
  float u=random01(seed),v=random01(seed+1),w=random01(seed+2);
  V at=world(model,place(d,q.p));
  V direction=norm(at-centre+V{u-.5f,.41f+v,w-.5f});
  float extent=mx(q.h.x,mx(q.h.y,q.h.z));
  V h=q.h*mn(1,(.29f+mn(1.4f,r*.33f)*w)/mx(.01f,extent));
  V vel=model.f*(speed*.78f)+direction*(2.6f+2.1f*v+mn(r,4))+V{0,1.5f+v,0};
  float t=(vel.y+__builtin_sqrtf(mx(0,vel.y*vel.y+19.62f*(at.y-sea))))/9.81f;
  if(at.y<sea-.13f)t=0;
  // An underwater offcut that does not float starts sinking right here.
  // Do not send it through a deck to the surface splash animation.
  if(!Flotsam::fragment(d,q,at,h,vel,model.yaw,seed))
   flakes[(cursor++)%768]={&d,at,h,vel,model.yaw,(u-.47f)*12,clockTime,sea,mx(t,0),q.rgb,q.mat&255};
  if(i<5)puff({at,.25f,q.rgb,PuffVisualOnly|(q.mat&255),vel});
 }
}
static void flotsam(const Damage& d){
 for(auto& f:flakes){
  if(f.key!=&d)continue;
  float life=clockTime-f.at,wet=life-f.splash;
  bool wood=f.mat==6;
  if(life<0||wet>(wood?8.f:2.1f))continue;
  if(f.p.y<f.sea-.13f){
   if(wood)continue; // The buoyant pool is full.
   V p=f.p+f.v*(life/(1+life*4))-V{0,1.35f*life,0};
   emit({p,f.h,f.rgb,f.mat,f.yaw+life*f.spin,life*3.2f});
   continue;
  }
  float t=mn(life,f.splash);
  V p=f.p+f.v*t-V{0,4.905f*t*t,0};
  if(wet>=0){
   p.y=f.sea;
   if(wet<.44f){
    float wave=wet/.44f;
    for(int k=0;k<4;k++){
     float a=k*1.57079633f+f.yaw;
     V q=p+V{cosf(a)*(.12f+wet),.094f+.61f*wave*(1-wave),sinf(a)*(.12f+wet)};
     emit({q,V{.105f,.07f,.045f}*(1-wave),0xcae3de,7,-a+1.57f,0});
    }
   }
   p+=V{f.v.x,0,f.v.z}*(wet/(1+wet*3));
   p.y+=wood?.07f*sinf(4*wet+f.yaw)-mx(0,wet-6):-.86f*wet;
  }
  emit({p,f.h,f.rgb,f.mat,f.yaw+t*f.spin,t*3.2f});
 }
}
// A free surface stays level in world space as the surrounding ship heels.
// Clip horizontal strips against the rotated bilge, in heading coordinates.
static void poolSurface(Model model,const Frame& f,V low,V high,float y,float d2){
 V mid=(low+high)*.5f,h=(high-low)*.5f,p=f.at(mid);
 if(h.x<.1f||h.y<.1f||h.z<.1f)return;
 V axisX=f.turn({1,0,0}),axisY=f.turn({0,1,0}),axisZ=f.turn({0,0,1});
 float dx=ab(axisX.x)*h.x+ab(axisY.x)*h.y+ab(axisZ.x)*h.z;
 float dy=ab(axisX.y)*h.x+ab(axisY.y)*h.y+ab(axisZ.y)*h.z;

 auto axis=[&](V v){return model.f*v.x+model.r*v.z+V{0,v.y,0};};
 if(y<seaLevel()-model.p.y-.06f)
  Render::GPU::hullWater(world(model,p),axis(axisX/h.x),axis(axisY/h.y),axis(axisZ/h.z),d2);
 if(y<=p.y-dy+.001f||y>p.y+dy)return;
 V across=f.undo({0,0,1});
 int n=d2<120*120?24:10;
 float w=2*dx/n;
 for(int i=0;i<n;i++){
  float x=p.x-dx+(i+.5f)*w,z0=-80,z1=80;
  auto clip=[&](float q,float v,float a,float b){
   if(ab(v)<.0001f){if(q<a||q>b)z1=-81;return;}
   float l=(a-q)/v,r=(b-q)/v;
   z0=mx(z0,mn(l,r));z1=mn(z1,mx(l,r));
  };
  for(int j=-1;j<=1;j+=2){
   V q=f.from({x+j*w*.4999f,y,0});
   clip(q.x,across.x,low.x,high.x);
   clip(q.y,across.y,low.y,high.y);
   clip(q.z,across.z,low.z,high.z);
  }
  float span=z1-z0;
  if(span<.035f)continue;
  model.part(x,y-.055f,(z0+z1)*.5f,w,.11f,span,i%3?0x327579:0x386e72,7);
  float u=wrap(clockTime*.16f+random01(i*87),1);
  model.part(x,y+.004f,z0+(.13f+.74f*u)*span,w*.74f,.008f,span*.061f,
   u>.2f&&u<.8f?0x76a6a3:0x4a8587,7);
 }
}
// A submerged opening projects water inward under the difference in head
// between sea and bilge. The jet falls under gravity and stops at the pool.
static void inlet(Model model,const Frame& f,const Breach& hole,float sea,float y,
                  const Room& bay,float rate,int seed){
 // A puncture feeds a narrow jet, a torn strake a wider curtain.
 V sill=f.at(hole.sill);
 float wet=mn(hole.height,(sea-sill.y)/mx(.001f,f.c*f.a));
 if(wet<=.002f||rate<=.0001f)return;
 V mid=(bay.lo+bay.hi)*.5f;
 V side=hole.sill;side.z=mid.z<0?-ab(side.z):ab(side.z);
 float breadth=mn(hole.width,mx(.04f,__builtin_sqrtf(rate)*1.35f));
 int jets=1+int(mn(6,breadth*1.7f));
 float width=clamp(breadth/jets,.022f,.73f);
 for(int k=0;k<jets;k++){
  float jitter=random01(seed+k);
  V lip=side+V{breadth*((k+.5f)/jets-.5f),wet*(.48f+.36f*jitter),0};
  lip=maximum(bay.lo,minimum(lip,bay.hi));
  V origin=f.at(lip);
  V inward=f.turn(norm({-lip.x*.048f,.07f,-lip.z}));
  float head=mn(sea-y,sea-sill.y-wet*f.c*f.a*.54f);
  if(head<=.0001f)continue;
  V velocity=inward*(__builtin_sqrtf(19.62f*head)*(.78f+.19f*jitter));
  auto inside=[&](V p){
   V q=f.from(p);
   return q.x>=bay.lo.x&&q.x<=bay.hi.x&&q.y>=bay.lo.y&&q.y<=bay.hi.y&&q.z>=bay.lo.z&&q.z<=bay.hi.z;
  };
  V impact=origin;
  if(origin.y>y){
   float time=(velocity.y+__builtin_sqrtf(velocity.y*velocity.y+19.62f*(origin.y-y)))/9.81f;
   // Align connected strips to the ballistic arc. Highlights travel
   // from the opening towards the impact point on the rising pool.
   int n=5+int(mn(8,time*9));
   for(int j=1;j<=n;j++){
    float t=time*j/n;
    V p=origin+velocity*t-V{0,4.905f*t*t,0};
    V delta=p-impact,centre=(p+impact)*.5f;
    if(!inside(centre))break;
    float u=wrap(jitter+(clockTime-t)*3.6f,1);
    float h=width*(.16f+.085f*u);
    float yaw=model.yaw+atan2f(-delta.z,delta.x);
    float pitch=atan2f(delta.y,__builtin_sqrtf(delta.x*delta.x+delta.z*delta.z));
    emit({world(model,centre),{len(delta)*.54f,h,width*.49f},
          u<.16f?0xc5e7dfu:u<.51f?0x609da5u:0x88bbc0u,7,yaw,pitch});
    impact=p;
   }
  }
  // Once covered, a submerged jet only stirs a patch of bubbles.
  float reach=mn(.88f,width*.76f)*clamp(1+(origin.y-y)*.51f,.12f,1);
  for(int j=0;j<6;j++){
   float a=2.4f*j+jitter*6,u=wrap(clockTime*(1.4f+jitter)+j*.167f,1);
   V p={impact.x+reach*u*cosf(a),y+.012f,impact.z+reach*u*sinf(a)};
   if(!inside(p))continue;
   float size=reach*(.52f-.39f*u);
   model.part(p.x,p.y,p.z,size*1.6f,mn(.081f,size),size,j%2?0xd6eae4:0x8bbcb9,7);
  }
 }
}
static void draw(const Damage& d,int vessel,Model model,float d2,float speed,bool wreck=false){
 if(sunk(d)&&!wreck)return;
 Frame frame[]={Frame(d,-100),Frame(d,100)};U type=MarineKit::craft(vessel).type;
 float half=MarineKit::length[type],beam=MarineKit::beam[type],t=clockTime;
 bool broken=parted(d);
 float sea=seaLevel()-model.p.y;
 float detail=d2>1600*1600?1.25f:d2>800*800?.78f:d2>450*450?.31f:0;
 bool lit=power(d)>.05f;
 U roll[]={U(int(frame[0].roll*8192))<<16,U(int(frame[1].roll*8192))<<16};
 each(d,vessel,[&](const Piece& p){
  if(detail&&mx(p.h.x,mx(p.h.y,p.h.z))<detail)return;
  int j=broken&&p.p.x>=d.seam;
  V centre=frame[j].at(p.p);
  if(d2>170*170&&centre.y+p.h.x+p.h.y+p.h.z<sea-1)return;
  U mat=p.rgb==0xffefc9&&lit?lamp:p.mat;
  if(p.mat>>28){Passage::Rivercraft::shaped(p,world(model,centre),model.yaw,frame[j]);return;}
  emit({world(model,centre),p.h,p.rgb|0x08000000u,mat|roll[j],model.yaw,frame[j].trim});
 });
 if(wreck||d2>790*790)return;
 model.pitch=0;model.damage=nullptr;
 if(d.count&&d2<230*230){
  auto& s=skin(d,vessel);
  // Keep the sea out of the three dry spaces while the first fills.
  // The physical pressure and visible inlet use the same local level.
  float y[4];
  for(int i=0;i<4;i++){
   Room r=room(d,type,i);
   auto& f=frame[i&1];
   y[i]=r.level(f,d.water[i]);
   if(y[i]<sea-.06f||d.water[i]>.0001f)poolSurface(model,f,r.lo,r.hi,y[i],d2);
  }
  if(d2<165*165){
   int budget=6;
   for(int i=s.leaks-1;i>=0&&budget;i--){
    auto& hole=s.leak[i];
    for(int cell=0;cell<4&&budget;cell++){
     if(hole.share(cell)<=0||d.water[cell]>=1)continue;
     auto& f=frame[cell&1];
     float rate=hole.share(cell)*discharge(hole,f,sea,y[cell]);
     if(rate<=.0001f)continue;
     inlet(model,f,hole,sea,y[cell],room(d,type,cell),rate,i*71+cell*17);--budget;
    }
   }
  }
 }
 if(broken&&d.age<2.8f&&d2<360*360){
  // Torn fasteners and plating leave the break with the separation impulse.
  for(int i=0;i<38;i++){
   float u=d.age-random01(i)*.43f;if(u<0)continue;
   int j=i&1;
   V q=frame[j].at({d.seam,deck[type]+random01(i+53)*8,beam*(random01(i+97)-.5f)*1.88f});
   q+=V{(j?-1.f:1.f)*u*(1+random01(i+14)),u*(3.4f-4.905f*u),u*(random01(i+73)-.5f)*5};
   if(q.y<sea)continue;
   emit({world(model,q),{.36f,.092f,.19f},i%3?0x544c42u:0x9d8b74u,4,model.yaw+u*3+i,u*5});
  }
 }
 model.p.y=seaLevel()+.055f;
 float run=broken?0:clamp(ab(speed)*.135f,0,1)*(1-flood(d));
 if(run>.055f){
  float stern=speed>=0?-1.f:1.f;
  for(int side=-1;side<=1;side+=2)for(int i=0;i<17;i++){
   float u=wrap(i/17.f+t*(.16f+.31f*run),1);
   float wave=sinf(31*u+1.83f*side+vessel)*.121f;
   float x=stern*half*(.75f+u*run*(type<2?1.75f:2.37f));
   float z=side*beam*(.88f+1.87f*u*run)+wave;
   model.part(x,.036f+wave*.29f,z,half*.14f*run,.026f,
      run*(.15f+beam*.24f*(1-u)),u>.71f?0x608b8c:u>.34f?0x86afab:0xc6e1df);
  }
 }
 if(!d.count)return;
 flotsam(d);
 auto& s=skin(d,vessel);
 // An eddy at each wet breach, followed by a broader patch of aerated
 // water where the deck edge submerges. Keep it on the sea plane.
 auto foam=[&](V q,float radius,int seed,int count){
  for(int i=0;i<count;i++){
   float u=wrap(t*.74f+random01(seed+17*i),1);
   float a=i*2.39996f+seed+u*.72f,r=radius*(.23f+.76f*u);
   float w=(1-u)*mn(.49f,.095f+radius*.13f);
   model.part(q.x+r*cosf(a),.047f+.14f*u*(1-u),q.z+r*sinf(a),w*2,.025f,w,
              i%3?0xc5dfd9:0x88b2b4);
  }
 };
 int budget=d2<180*180?12:4;
 for(int i=s.leaks-1;i>=0&&budget;i--){
  auto& hole=s.leak[i];auto& f=frame[broken&&hole.sill.x>=d.seam];
  V q=f.at(hole.sill);
  float head=sea-q.y;
  if(head<=0||head>hole.height*f.a*f.c+1.45f)continue;
  q+=f.turn({0,1,0})*mn(hole.height,head/mx(.015f,f.a*f.c));
  foam(q,mn(2.8f,.44f+hole.width*.68f),i*19+vessel,d2<180*180?12:5);--budget;
 }
 if((d.depth>.4f&&d.down>.12f)||broken){
  int steps=d2<240*240&&large(type)?9:3;
  for(int i=-steps;i<=steps;i++)for(int side=-1;side<=1;side+=2){
   float x=half*i*.84f/steps;
   auto& f=frame[broken&&x>=d.seam];
   V q=f.at({x,0,beam*side*.90f});
   float y=(sea-q.y)/mx(.015f,f.a*f.c);
   if(y<-.22f||y>MarineKit::height[type])continue;
   q+=f.turn({0,y,0});
   foam(q,mn(3.5f,beam*.58f),side+19*i+vessel,d2<240*240?9:4);
  }
 }
}
} // namespace Hull
