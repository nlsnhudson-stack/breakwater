// Kingshaven vessels. Included within Actors, after Passage and Model.
// The save contains cuts in the authored panel frame, never world-space mesh
// data. Rendering, subsequent hits and ray casts use the same surviving boxes.
namespace Hull {
constexpr int maxCuts=112;
constexpr float deck[]={.68f,.68f,1.50f,1.16f,1.57f,1.62f,4.8f,4.f};
struct Cut {
 int16_t x,y,z,r; // 1/256 metre
 V point()const{return V{float(x),float(y),float(z)}*(1.f/256);}
 float radius()const{return r*(1.f/256);}
};
struct Damage {
 Cut cuts[maxCuts];
 U count;
 float water[4]; // aft/bow, port/starboard
 float list,trim,depth,rollRate,trimRate,down,engine;
 U gone;
};
static_assert(sizeof(Damage)<=1024);
static float flood(const Damage& d){return .25f*(d.water[0]+d.water[1]+d.water[2]+d.water[3]);}
static float drop(const Damage& d){return d.depth;}
static bool sunk(const Damage& d){return d.gone!=0;}
static float power(const Damage& d){
 return sunk(d)?0:(1-d.engine)*clamp(1.25f-2.18f*flood(d),0,1);
}
static bool valid(const Damage& d,int vessel){
 if(U(vessel)>=Passage::nShips+2||d.count>maxCuts||d.gone>1)return false;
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
 float c,s,a,b,h;
 explicit Frame(const Damage& d):c(cosf(d.trim)),s(sinf(d.trim)),
  a(cosf(d.list)),b(sinf(d.list)),h(d.depth){}
 V turn(V q)const{
  float y=a*q.y-b*q.z;
  return {c*q.x-s*y,s*q.x+c*y,b*q.y+a*q.z};
 }
 V undo(V q)const{
  float y=-s*q.x+c*q.y;
  return {c*q.x+s*q.y,a*y+b*q.z,-b*y+a*q.z};
 }
 V at(V q)const{return turn(q)-V{0,h,0};}
 V from(V q)const{return undo(q+V{0,h,0});}
};
static V place(const Damage& d,V panel){return Frame(d).at(panel);}
static V local(const Damage& d,V heading){return Frame(d).from(heading);}
static V helm(int vessel){
 constexpr V eyes[]={{.22f,1.57f,.41f},{1.39f,1.36f,.36f},{8.67f,4.94f,0},
                    {8.39f,4.91f,0},{4.38f,5.02f,0},{-13.81f,5.62f,0}};
 U k=MarineKit::craft(vessel).type;
 return k<6?eyes[k]:MarineKit::bridge(k);
}
struct Piece {
 V p,h;
 U rgb,mat;
};
template<class F>static void original(int vessel,F visit){
 auto& boat=MarineKit::craft(vessel);
 for(U j=0;j<boat.count;j++){
  const auto& q=MarineKit::panel(vessel,j);
  V p=q.p,h=q.size*.5f;
  // Some wheelhouses were modelled as solid glass blocks. Keep their
  // original exterior and leave the intervening volume clear at the helm.
  if(q.mat==5&&h.x>1&&h.z>1&&h.y>.21f){
   for(int side=-1;side<=1;side+=2){
    visit(Piece{p+V{side*(h.x-.054f),0,0},{.054f,h.y,h.z},q.rgb,q.mat});
    visit(Piece{p+V{0,0,side*(h.z-.054f)},{h.x-.108f,h.y,.054f},q.rgb,q.mat});
   }
  }else visit(Piece{p,h,q.rgb,q.mat});
 }
}
struct Breach {V sill;float height,width;};
struct Skin {
 const Damage* key;int vessel;
 Piece* part;int n,capacity;
 Cut record[maxCuts];
 U edits;
 Breach leak[maxCuts];int leaks;
 Piece debris[36];U fragments;
};
// Multiple large ships can share a MarineKit template. Cache by instance,
// and verify the actual cut list on access (a load can reuse an address).
static Skin cache[64];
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
 int links=0,root=0;float largest=-1;
 for(int i=0;i<m.n;i++){
  auto& q=m.part[i];
  float weight=q.h.x*q.h.y*q.h.z*(q.p.y-q.h.y<0?1000.f:1.f);
  if(weight>largest){largest=weight;root=i;}
  bins(q,0,[&](int k){++links;});
 }
 Link* link=(Link*)alloc((links+1)*sizeof(Link)+m.n*(sizeof(int)+1));
 int* queue=(int*)(link+links+1);B* fixed=(B*)(queue+m.n);
 for(int& head:heads)head=0;
 links=0;
 for(int j=0;j<m.n;j++)bins(m.part[j],0,[&](int k){
  link[++links]={j,heads[k]};heads[k]=links;
 });
 int n=1,next=0;fixed[root]=1;queue[0]=root;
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
  append(m,{(p+r)*.5f,(r-p)*.5f,tint,q.mat});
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
 for(V e:axes){
  V half=e*r;
  for(int i=m.n-1;i>=0;i--){
   Piece q=m.part[i];
   V lo=q.p-q.h,hi=q.p+q.h;
   V a=maximum(lo,p-half),b=minimum(hi,p+half),size=b-a;
   if(size.x<.0001f||size.y<.0001f||size.z<.0001f)continue;
   // A tear in the keel or waterline plating admits water. A dry
   // aperture can open later as a second breach lists the vessel.
   if(lo.y<freeboard&&q.mat==4){low=minimum(low,a);high=maximum(high,b);}
   m.part[i]=m.part[--m.n];
   split(m,q,lo,hi,a,b);
  }
 }
 if(!m.fragments)return false;
 if(low.y<high.y&&m.leaks<maxCuts){
  // Several adjacent strakes can open in one impact. Count their
  // combined span once instead of limiting the hole to one panel.
  V sill={clamp(p.x,low.x,high.x),low.y,clamp(p.z,low.z,high.z)};
  m.leak[m.leaks++]={sill,high.y-low.y,mx(high.x-low.x,high.z-low.z)};
 }
 supports(m);
 return true;
}
static Skin& skin(const Damage& d,int vessel){
 Skin* m=nullptr;
 for(auto& s:cache)if(s.key==&d&&s.vessel==vessel){m=&s;break;}
 if(!m){
  for(auto& s:cache)if(!s.key){m=&s;break;}
  if(!m){m=&cache[(victim++)%64];discard(*m);}
  m->key=&d;m->vessel=vessel;m->edits=0;
  m->capacity=int(MarineKit::craft(vessel).count)+4096;
  m->part=(Piece*)alloc(m->capacity*sizeof(Piece));
 }
 bool match=m->edits<=d.count&&m->edits!=0;
 for(U i=0;match&&i<m->edits;i++){
  auto a=m->record[i],b=d.cuts[i];match=a.x==b.x&&a.y==b.y&&a.z==b.z&&a.r==b.r;
 }
 if(!match){
  m->edits=m->n=m->leaks=0;
  original(vessel,[&](Piece p){append(*m,p);});
 }
 while(m->edits<d.count){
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
static bool probe(const Damage& d,int vessel,V o,V dir,float& range,V& normal){
 if(sunk(d))return false;
 Frame frame(d);o=frame.from(o);dir=frame.undo(dir);
 V n;bool found=false;
 each(d,vessel,[&](const Piece& p){if(rayBox(o,dir,p.p,p.h,range,n))found=true;});
 if(found)normal=frame.turn(n);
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
static bool hit(Damage& d,int vessel,V point,float radius){
 if(sunk(d)||!(radius>0))return false;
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
// Four bilges exchange water over their internal sills. Submerged area
// and hydrostatic head are measured in the current attitude, so a hole in
// the dry side can become a second inlet when the opposite end settles.
static void step(Damage& d,int vessel,float dt){
 if(!d.count||sunk(d)||dt<=0)return;
 auto& m=skin(d,vessel);
 if(!m.leaks&&m.n)return;
 U type=MarineKit::craft(vessel).type;
 float beam=MarineKit::beam[type],half=MarineKit::length[type];
 float inertia=__builtin_sqrtf(MarineKit::mass[type]);
 // Effective flooded volume before reserve buoyancy is lost.
 constexpr float volume[]={5.7f,7.6f,38,55,49,104,510,384};
 if(!m.n){
  // Keep the splash and airborne fragments until the last pieces land.
  d.engine=1;d.depth+=dt;
  for(float& q:d.water)q=1;
  if(d.depth>2.3f){d.gone=1;discard(m);}
  return;
 }
 while(dt>0){
  float h=mn(dt,1.f/30);dt-=h;
  float side=0,end=0,total=0,wetSpan=0;Frame frame(d);
  auto ingress=[&](V q,float flow){
   total+=flow;
   side+=flow*clamp(q.z/beam,-1,1);end+=flow*clamp(q.x/half,-1,1);
  };
  for(int i=0;i<m.leaks;i++){
   auto& hole=m.leak[i];
   float head=-frame.at(hole.sill).y;
   if(head<=0)continue;
   float wet=mn(hole.height,head);
   wetSpan+=hole.width*mn(1,wet/.35f);
   float velocity=__builtin_sqrtf(19.62f*(head-.5f*wet));
   ingress(hole.sill,.63f*hole.width*wet*velocity);
  }
  // Water pours over the low gunwale once the deck edge goes under.
  for(int i=0;i<4;i++){
   V rim={half*(i&1?.74f:-.74f),deck[type],beam*(i&2?.89f:-.89f)};
   float head=-frame.at(rim).y;
   if(head>0)ingress(rim,half*head*__builtin_sqrtf(9.81f*head));
  }
  float fill=flood(d);
  if(total<=0&&fill==0)return;
  // The upper limit represents flow past internal partitions. A wide
  // tear or several breaches overwhelm more compartments at once.
  float limitRate=mn(.42f,.126f+.0146f*wetSpan)/(.54f+.86f*inertia);
  float rate=mn(total/volume[type],limitRate);
  if(fill>.76f)rate=mx(rate,.12f/inertia);
  if(total>0){side/=total;end/=total;}
  // A side breach fills the two near compartments first. Cross-flooding
  // is slower than the initial surge, particularly in the twin hulls.
  float mix=(type==2?.145f:.23f)/inertia;
  for(int i=0;i<4;i++){
   float share=(1+(i&1?end:-end))*(1+(i&2?side:-side));
   float flow=rate*share+mix*(fill-d.water[i]);
   d.water[i]=clamp(d.water[i]+h*flow,0,1);
  }
  fill=flood(d);
  float heel=.5f*(d.water[2]+d.water[3]-d.water[0]-d.water[1]);
  float trim=.5f*(d.water[0]+d.water[2]-d.water[1]-d.water[3]);
  float stability=1+1.8f*fill;
  // A broad low cargo deck or twin pontoon resists heeling longer.
  constexpr float heelLimit[]={1.23f,1.17f,.68f,1.04f,.95f,.64f,1.11f,.81f};
  float limit=heelLimit[type],targetRoll=clamp(heel*stability,-.84f,.84f)*limit;
  float targetTrim=clamp(trim*stability*beam/half,-.46f,.46f);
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
  float high=MarineKit::height[type]+beam*ab(sinf(d.list))+half*ab(sinf(d.trim));
  if(d.depth>high+.65f){
   d.gone=1;d.engine=1;discard(m);return;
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
static void clear(){
 for(auto& s:cache)discard(s);
 for(auto& f:flakes)f.key=nullptr;
 cursor=victim=0;
}
static V world(Model m,V p){return m.p+m.f*p.x+m.r*p.z+V{0,p.y,0};}
static void shed(const Damage& d,int vessel,Model model,float speed){
 if(!d.count||sunk(d))return;
 auto& s=skin(d,vessel);
 Frame frame(d);
 auto cut=d.cuts[d.count-1];
 float r=cut.radius();
 V centre=world(model,frame.at(cut.point()));
 float sea=merseyOrigin.y-1.19f;
 U num=s.fragments>36?36:s.fragments;
 if(!num)return;
 Piece source=s.debris[0];
 puff({centre,clamp(r*.76f,.24f,1),source.rgb,source.mat&255,model.f*(speed*.55f)});
 for(U i=0;i<num;i++){
  Piece q=s.debris[i];U seed=hash(i+d.count*83+vessel*1543);
  float u=random01(seed),v=random01(seed+1),w=random01(seed+2);
  V at=world(model,frame.at(q.p));
  V direction=norm(at-centre+V{u-.5f,.41f+v,w-.5f});
  float extent=mx(q.h.x,mx(q.h.y,q.h.z));
  V h=q.h*mn(1,(.29f+mn(1.4f,r*.33f)*w)/mx(.01f,extent));
  V vel=model.f*(speed*.78f)+direction*(2.6f+2.1f*v+mn(r,4))+V{0,1.5f+v,0};
  float t=(vel.y+__builtin_sqrtf(mx(0,vel.y*vel.y+19.62f*(at.y-sea))))/9.81f;
  if(at.y<sea-.13f)t=0;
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
static void draw(const Damage& d,int vessel,Model model,float d2,float speed){
 if(sunk(d))return;
 Frame frame(d);U type=MarineKit::craft(vessel).type;
 float half=MarineKit::length[type],beam=MarineKit::beam[type],t=clockTime;
 U roll=U(int(d.list*8192))<<16;
 each(d,vessel,[&](const Piece& p){
  if(d2>450*450&&mx(p.h.x,mx(p.h.y,p.h.z))<.31f)return;
  U mat=p.rgb==0xffefc9&&power(d)>.05f?lamp:p.mat;
  emit({world(model,frame.at(p.p)),p.h,p.rgb|0x08000000u,mat|roll,model.yaw,d.trim});
 });
 if(d2>790*790)return;
 model.p.y=merseyOrigin.y-1.135f;model.pitch=0;model.damage=nullptr;
 float run=clamp(ab(speed)*.135f,0,1)*(1-flood(d));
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
 for(int i=0;i<s.leaks;i++){
  V q=frame.at(s.leak[i].sill);
  if(q.y<0&&q.y>-4)foam(q,mn(2.8f,.44f+s.leak[i].width*.68f),i*19+vessel,12);
 }
 if(d.depth>.4f&&d.down>.12f){
  for(int i=-3;i<=3;i++)for(int side=-1;side<=1;side+=2){
   V q=frame.at({half*i*.28f,0,beam*side*.85f});
   if(q.y<-.38f)foam(q,mn(3.5f,beam*.58f),side+19*i+vessel,9);
  }
 }
}
} // namespace Hull
