// Inside Hull. Deck plans share the model's station coordinates. Separate
// room volumes communicate only at door sills and through removed plating.
namespace Cabin {
constexpr int limit=64;
struct Water {float fill[limit];B latch[128];float bow[limit];U separated;};
struct Load {float volume,roll,pitch;};
struct Port {int room,other;Breach aperture;};
struct Plan {
 Room rooms[limit],storeys[6];
 Port ports[128];
 int count,levels,doors;
 struct Well {V lip;float width,length;};
 Well wells[24];int nWells;
 void well(V lip,float width,float length){
  if(nWells<24)wells[nWells++]={lip,width,length};
 }
 int add(float a,float b,float y,float z0,float z1,float height){
  rooms[count]={{a,y,z0},{b,y+height,z1}};
  return count++;
 }
 int storey(float a,float b,float y,float width,float h){
  int i=add(a,b,y,-width,width,h);
  storeys[levels++]=rooms[i];return i;
 }
 void door(int i,float x,float z,float width,int other=-1){
  if(doors>=128)fail("Marine door capacity");
  ports[doors++]={i,other,{{x,rooms[i].lo.y,z},2.32f,width}};
 }
 void ends(int i,float width){
  door(i,rooms[i].lo.x,0,width);door(i,rooms[i].hi.x,0,width);
 }
 void suites(bool classic,float y){
  float a=classic?-54.f:-45.f,b=classic?42.f:39.f;
  float w=classic?11.88f:9.99f,c=2.55f;
  int hall=storey(a,b,y,w,3.19f);
  rooms[hall].lo.z=-c;rooms[hall].hi.z=c;ends(hall,2.24f);
  for(int s=-1;s<=1;s+=2)for(float x=a+3;x<b;x+=6){
   int i=add(x-3,x+3,y,s<0?-w:c,s<0?-c:w,3.19f);
   door(i,x,s*c,classic?1.48f:1.6f,hall);
   if(!classic)door(i,x+1.95f,s*w,1.8f);
  }
 }
 void build(int k){
  float y=deck[k==3?6:6+k];
  if(k==3){
   suites(true,y);
   for(int d=0;d<2;d++){
    float w=d?7.52f:9.95f;
    int n=d?7:8,i=storey(-6*n,6*n-6,y+3.4f*(d+1),w,3.19f);
    for(int s=-1;s<=1;s+=2){
     door(i,9-6*n,s*w,1.84f);door(i,6*n-15,s*w,1.84f);door(i,3,s*w,1.84f);
    }
   }
   int i=storey(30.68f,41.31f,y+13.6f,8.11f,2.94f);
   door(i,30.68f,0,2.34f);
   int lobby=storey(30.6f,41.32f,y+10.2f,4.55f,3.19f);
   door(lobby,30.6f,0,2.4f);
  }else if(k==0){
   for(int d=0;d<2;d++)ends(storey(-54,48,y+d*3.4f,d?9.3f:9.99f,3.22f),2.44f);
   suites(false,y+6.8f);suites(false,y+10.2f);
   int i=storey(30,42,y+13.6f,9.33f,3.01f);door(i,30,0,2.04f);
  }else if(k==1){
   for(int d=0;d<3;d++)ends(storey(-46,-26,y+3.4f*d,7,3.18f),2.4f);
   int i=storey(-35.5f,-26.5f,y+10.2f,8.15f,3.01f);door(i,-35.5f,0,1.76f);
  }else{
   int mess=storey(-1.114f,2.916f,y,2.208f,2.673f);
   int helm=storey(2.916f,7.642f,y,2.208f,2.673f);
   door(mess,-1.114f,0,1.4f);door(helm,2.916f,0,1.4f,mess);
  }
 }
 int find(V p)const{
  for(int i=0;i<count;i++){
   auto& r=rooms[i];
   if(p.y>=r.lo.y-.01f&&p.y<=r.hi.y+.01f&&p.x>=r.lo.x&&p.x<=r.hi.x&&p.z>=r.lo.z&&p.z<=r.hi.z)return i;
  }
  return -1;
 }
 bool importModel(int v){
  using namespace MarineGeometry;
  auto* panels=make<Panel>(MarineKit::limit);int n=0;
  auto& craft=MarineKit::craft(v);
  for(U j=0;j<craft.count;j++){
   auto& q=MarineKit::panel(v,j);
   if(q.mat&(pressureMaterial|closureMaterial))panels[n++]={q.p,q.size*.5f,q.mat};
  }
  bool ok=detect(*this,panels,n);dealloc(panels);return ok;
 }
};
static bool bowRoom(const Damage& d,const Plan& layout,int i,float x){
 const Room& r=layout.rooms[i];
 return parted(d)&&x>=d.seam&&r.lo.x<d.seam&&r.hi.x>d.seam;
}
static float fraction(const Water& w,const Damage& d,const Plan& layout,int i,float x){
 return w.separated&&bowRoom(d,layout,i,x)?w.bow[i]:w.fill[i];
}
static const Plan& plan(int v){
 static Plan plans[MarineKit::oceanCount];
 int k=v-MarineKit::first;auto& p=plans[k];
 if(!p.count){
  if(k<4){
   p.build(k);
   // Append connections after existing door IDs for saved latch state.
   if(k==0||k==3)for(int i=1;i<p.count;i++){
    auto& r=p.rooms[i];
    float x=r.lo.x+3;
    if(ab(r.hi.x-r.lo.x-6)>.01f||!MarineKit::connectedSuite(k==3,x))continue;
    p.door(i,r.lo.x,r.lo.z<0?-8.68f:8.68f,1.6f,i-1);
   }
   upperFlights(v,[&](V lip,float width,float length){p.well(lip,width,length);});
  }else if(!p.importModel(v))fail("Marine room topology");
 }
 return p;
}
// Door leaves slide into the jambs. 1..127 is the travel of a manual
// opening, 128..255 is a failed latch. Both stay open after release.
static bool endDoor(const Room& r,V p){return ab(p.x-r.lo.x)<.01f||ab(p.x-r.hi.x)<.01f;}
static float travel(B b){return float(b&127)/127.f;}
static void approach(Water& w,int v,V foot,V motion){
 if(v<MarineKit::first||v==MarineKit::first+2||dot(motion,motion)<.001f)return;
 auto& layout=plan(v);
 for(int i=0;i<layout.doors;i++){
  auto& port=layout.ports[i];auto& a=port.aperture;
  V d=a.sill-foot;
  if(w.latch[i]||d.y>.15f||d.y< -2.32f)continue;
  bool end=endDoor(layout.rooms[port.room],a.sill);
  float along=end?d.x:d.z,across=end?d.z:d.x,vel=end?motion.x:motion.z;
  if(ab(along)<1.16f&&ab(across)<a.width*.5f+.12f&&vel*along>.001f)w.latch[i]=1;
 }
}
template<class F>static void panels(const Water& w,int v,F visit){
 if(v<MarineKit::first||v==MarineKit::first+2)return;
 auto& layout=plan(v);
 for(int i=0;i<layout.doors;i++){
  auto& port=layout.ports[i];auto& a=port.aperture;
  float t=travel(w.latch[i]);if(t>=1)continue;
  bool end=endDoor(layout.rooms[port.room],a.sill);
  for(int sign=-1;sign<=1;sign+=2){
   float half=a.width*.25f*(1-t),off=sign*(a.width*.5f-half);
   V p=a.sill+V{end?0:off,1.155f,end?off:0};
   V h=end?V{.047f,1.155f,half}:V{half,1.155f,.047f};
   visit(i,p,h,end,sign);
  }
 }
}
static bool blocked(const Water& w,int v,V foot,float lift=0){
 bool hit=false;
 panels(w,v,[&](int,V p,V h,bool,int){
  V d=foot-p;
  if(d.y+lift<h.y&&d.y+lift+1.79f>-h.y&&ab(d.x)<h.x+.24f&&ab(d.z)<h.z+.24f)hit=true;
 });
 return hit;
}
static bool breakDoor(Water& w,int v,V q,float radius){
 bool hit=false;
 panels(w,v,[&](int i,V p,V h,bool,int){
  V d=q-p;
  if(ab(d.x)<h.x+radius&&ab(d.y)<h.y+radius&&ab(d.z)<h.z+radius){
   w.latch[i]=255;hit=true;
  }
 });
 return hit;
}
static float size(Room r){
 V h=r.hi-r.lo;
 return .82f*h.x*h.y*h.z; // furniture and fittings displace part of the water
}
// Only the portion still attached to this half contributes to its water plane.
static Room section(const Damage& d,Room r,float x){
 if(parted(d)&&d.seam>r.lo.x&&d.seam<r.hi.x){
  if(x>=d.seam)r.lo.x=d.seam;else r.hi.x=d.seam;
 }
 return r;
}
static float level(const Water& water,const Damage& d,int v,V p,float sea){
 if(v<MarineKit::first)return sea;
 auto& layout=plan(v);int i=layout.find(p);
 if(i<0)return sea;
 float q=fraction(water,d,layout,i,p.x);if(q<=0)return -500;
 float y=section(d,layout.rooms[i],p.x).level(Frame(d,p.x),q);
 return q>=1?mx(y,sea):y;
}
// A cut through the side can reach the sea. A cut through a shared
// partition communicates with the adjacent room instead. Sample both
// faces of the actual cut so a broken table never becomes an inlet.
template<class F>static void openings(const Plan& layout,const Damage& d,int v,const Water& w,F visit){
 for(int i=0;i<layout.doors;i++){
  Port p=layout.ports[i];
  if(v!=MarineKit::first+2){
   if(w.latch[i])p.aperture.width*=travel(w.latch[i]);
   else if(p.other>=0)p.aperture.height=.012f; // ordinary door undercut
   else continue; // weather-tight exterior closure
  }
  if(p.aperture.width>0)visit(p);
 }
 for(int i=0;i<layout.count;i++){
  auto& r=layout.rooms[i];
  if(parted(d)&&r.lo.x<d.seam&&r.hi.x>d.seam)
   for(int side=-1;side<=1;side+=2)
    visit(Port{i,-1,{{d.seam+side*.001f,r.lo.y,(r.lo.z+r.hi.z)*.5f},r.hi.y-r.lo.y,r.hi.z-r.lo.z}});
  for(U j=0;j<d.count;j++){
   V p=d.cuts[j].point();float radius=d.cuts[j].radius();
   float bottom=mx(r.lo.y,p.y-radius),top=mn(r.hi.y,p.y+radius);
   if(top<=bottom||p.x<r.lo.x-radius||p.x>r.hi.x+radius||
      p.z<r.lo.z-radius||p.z>r.hi.z+radius)continue;
   auto face=[&](bool side,int sign){
    V edge=sign>0?r.hi:r.lo;
    float dist=ab(side?edge.z-p.z:edge.x-p.x)+.07f;
    if(dist>=radius)return;
    float span=dist>radius*.79f?radius*.69f:radius;
    float low=side?mx(r.lo.x,p.x-span):mx(r.lo.z,p.z-span);
    float high=side?mn(r.hi.x,p.x+span):mn(r.hi.z,p.z+span);
    if(high<=low)return;
    float a=(low+high)*.5f;
    V sill=side?V{a,bottom,edge.z}:V{edge.x,bottom,a};
    V beyond=sill+(side?V{0,0,sign*.16f}:V{sign*.16f,0,0});
    int other=layout.find(beyond);
    if(other>=0&&other<=i)return;
    visit(Port{i,other,{sill,top-bottom,high-low}});
   };
   for(int s=-1;s<=1;s+=2){face(true,s);face(false,s);}
  }
 }
}
struct Levels {
 float surface[limit];
 const Plan& layout;const Water& w;const Damage& d;
 float at(int i,float x)const{
  if(!parted(d))return surface[i];
  return section(d,layout.rooms[i],x).level(Frame(d,x),fraction(w,d,layout,i,x));
 }
 Levels(const Plan& plan,const Water& water,const Damage& damage):layout(plan),w(water),d(damage){
  for(int i=0;i<plan.count;i++){
   auto& r=plan.rooms[i];
   surface[i]=r.level(Frame(damage,(r.lo.x+r.hi.x)*.5f),water.fill[i]);
  }
 }
};
// Sample both faces of a floor cut. A cut that stops in the floor,
 // or a missing fitting above it, cannot connect two rooms.
template<class F>static void drains(const Plan& layout,const Damage& d,const Water& water,const Levels& levels,F visit){
 auto passage=[&](V lip,float width,float length,float reach){
  int a=layout.find(lip),b=layout.find(lip-V{0,.39f,0});
  if(a<0||b<0||a==b||lip.y-reach>layout.rooms[b].hi.y)return;
  if(levels.at(a,lip.x)<levels.at(b,lip.x)){int t=a;a=b;b=t;}
  if(!fraction(water,d,layout,a,lip.x)||fraction(water,d,layout,b,lip.x)>=1)return;
  float head=levels.at(a,lip.x)-mx(Frame(d,lip.x).at(lip).y,levels.at(b,lip.x));
  if(head<=.0001f)return;
  visit(a,b,lip,width,.61f*width*mn(length,head)*__builtin_sqrtf(19.62f*head));
 };
 for(int n=0;n<layout.nWells;n++){
  auto& w=layout.wells[n];
  for(int j=0;j<4;j++)passage(w.lip+V{w.length*((j+.5f)*.25f-.5f),0,0},w.width,w.length*.25f,.4f);
 }
 for(U n=0;n<d.count;n++){
  auto& cut=d.cuts[n];V p=cut.point();float r=cut.radius();
  for(int k=1;k<layout.levels;k++){
   float y=layout.storeys[k].lo.y;
   if(p.y+r<=y||p.y-r>=y-.16f)continue;
   passage({p.x,y,p.z},mn(1.38f*r,3.f),2*r,y-p.y+r);
  }
 }
}
static Load advance(Water& water,const Damage& d,int v,float sea,float dt){
 Load load={};
 if(v<MarineKit::first)return load;
 auto& layout=plan(v);
 for(int i=0;i<layout.doors;i++){
  auto& latch=water.latch[i];
  if(!latch||(latch&127)==127)continue;
  int n=(latch&127)+int(mx(1,dt*(latch>=128?1260:395)+.5f));
  latch=B((latch&128)|(n>=127?127:n));
 }
 if(!d.count)return load;
 if(parted(d)&&!water.separated){
  for(int i=0;i<layout.count;i++){
   Room r=layout.rooms[i];
   if(r.lo.x>=d.seam||r.hi.x<=d.seam)continue;
   // On rupture intersect the pre-break free surface with both parts.
   Damage prior={};prior.depth=d.depth;prior.trim=d.trim;prior.list=d.list;
   Frame old(prior);float y=r.level(old,water.fill[i]);
   water.bow[i]=section(d,r,r.hi.x).sounding(old).fraction(y);
   water.fill[i]=section(d,r,r.lo.x).sounding(old).fraction(y);
  }
  water.separated=1;
 }
 if(d.depth+MarineKit::beam[MarineKit::craft(v).type]*ab(d.list)+
    MarineKit::length[MarineKit::craft(v).type]*ab(d.trim)+sea<layout.rooms[0].lo.y*.6f&&!parted(d)){
  bool dry=true;for(float q:water.fill)if(q>0)dry=false;
  if(dry)return load;
 }
 Levels levels(layout,water,d);
 float delta[2*limit]={};
 auto index=[&](int i,float x){return i+(bowRoom(d,layout,i,x)?limit:0);};
 auto give=[&](int i,float y,float x){
  auto& r=layout.rooms[i];
  auto gauge=section(d,r,x).sounding(Frame(d,x));
  return (gauge.fraction(y)-fraction(water,d,layout,i,x))*size(section(d,r,x))-delta[index(i,x)];
 };
 if(v!=MarineKit::first+2)for(int i=0;i<layout.doors;i++){
  if(water.latch[i])continue;
  auto& door=layout.ports[i];V lip=door.aperture.sill;
  float sill=lowerLip(door.aperture,Frame(d,lip.x));
  float inside=mx(0,levels.at(door.room,lip.x)-sill);
  float outside=mx(0,(door.other<0?sea:levels.at(door.other,lip.x))-sill);
  // Compare both heads. Two equally flooded rooms do not break a door.
  float head=door.other<0?1.15f:.72f;
  if(ab(inside-outside)>head)water.latch[i]=129;
 }
 openings(layout,d,v,water,[&](const Port& port){
  int i=port.room,j=port.other;
  auto& hole=port.aperture;
  Frame f(d,hole.sill.x);
  float x=hole.sill.x;
  float a=levels.at(i,x),b=j<0?sea:levels.at(j,x);
  if(b<a){float t=b;b=a;a=t;int k=i;i=j;j=k;}
  if((j>=0&&!fraction(water,d,layout,j,x))||b<=lowerLip(hole,f)||b-a<.0001f)return;
  float flow=dt*discharge(hole,f,b,a);
  if(i>=0)flow=mn(flow,give(i,b,x));
  if(j>=0)flow=mn(flow,-give(j,mx(a,lowerLip(hole,f)),x));
  if(flow<=0)return;
  if(i>=0)delta[index(i,x)]+=flow;
  if(j>=0)delta[index(j,x)]-=flow;
 });
 drains(layout,d,water,levels,[&](int a,int b,V lip,float,float rate){
  float y=Frame(d,lip.x).at(lip).y;
  float flow=mn(rate*dt,mn(-give(a,mx(y,levels.at(b,lip.x)),lip.x),give(b,levels.at(a,lip.x),lip.x)));
  if(flow>0){delta[index(a,lip.x)]-=flow;delta[index(b,lip.x)]+=flow;}
 });
 for(int i=0;i<layout.count;i++){
  auto& whole=layout.rooms[i];bool split=bowRoom(d,layout,i,whole.hi.x);
  for(int side=0;side<=(split?1:0);side++){
   Room r=section(d,whole,side?whole.hi.x:whole.lo.x);
   float capacity=size(r);if(capacity<=0)continue;
   float& q=side?water.bow[i]:water.fill[i];
   q=clamp(q+delta[i+side*limit]/capacity,0,1);
   if(!q)continue;
   V mid=(r.lo+r.hi)*.5f;
   float volume=q*capacity;
   load.volume+=volume;load.roll+=volume*mid.z;load.pitch-=volume*mid.x;
  }
 }
 return load;
}
}
