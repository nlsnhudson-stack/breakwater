// Inside Hull. Deck plans share the model's station coordinates. Separate
// room volumes communicate only at door sills and through removed plating.
namespace Cabin {
// Every cabin is a room of its own, with its own door. A Studio liner has
// hundreds, so the rooms of a large plan are kept in order of deck.
constexpr int limit=1000,gates=1400,holdBase=2*limit;
struct Water {float fill[limit];B latch[gates];float bow[limit];U separated;};
struct Load {float volume,roll,pitch;};
struct Port {int room,other;Breach aperture;};
struct Plan {
 Room rooms[limit],storeys[16];
 Port ports[gates];
 struct Floor {float y,top;int first,last;};
 Floor floors[16];int nFloors; // only for a ship drawn in Studio
 // Ports from `doors` up to `total` join two compartments below the main deck.
 int count,levels,doors,total;B across[gates];
 struct Well {V lip;float width,length;};
 Well wells[40];int nWells;
 void well(V lip,float width,float length){
  if(nWells<40)wells[nWells++]={lip,width,length};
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
 void passenger(const MarineKit::PassengerDeck& plan,float y,bool classic){
  float w=plan.beam,c=plan.aisle;
  int hall=storey(plan.aft,plan.fore,y,w,3.19f);
  ends(hall,plan.ends);
  if(plan.privateRooms){rooms[hall].lo.z=-c;rooms[hall].hi.z=c;}
  for(int s=-1;s<=1;s+=2)for(int j=0;j<plan.bays;j++){
   float x=plan.centre(j),r=.5f*plan.pitch();
   if(plan.privateRooms){
    int i=add(x-r,x+r,y,s<0?-w:c,s<0?-c:w,3.19f);
    door(i,x,s*c,plan.entry,hall);
    if(!classic)door(i,x+plan.offset,s*w,plan.veranda);
   }else if(plan.landing(j))door(hall,x,s*w,plan.veranda);
  }
 }
 void build(int k){
  float y=deck[k==3?6:6+k];
  if(k==3){
   for(int d=0;d<3;d++)passenger(MarineKit::packetPlan[d],y+3.4f*d,true);
   int i=storey(30.68f,41.31f,y+13.6f,8.11f,2.94f);
   door(i,30.68f,0,2.34f);
   int lobby=storey(30.6f,41.32f,y+10.2f,4.55f,3.19f);
   door(lobby,30.6f,0,2.4f);
  }else if(k==0){
   for(int d=0;d<4;d++)passenger(MarineKit::cruisePlan[d],y+3.4f*d,false);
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
 // A ship drawn in Studio brings its own rooms, doors and stair wells.
 void drawn(const MarineKit::Own::Design& d){
  auto& h=*d.head;count=h.rooms;levels=h.storeys;doors=h.doors;total=h.doors+h.gates;
  for(int i=0;i<count;i++)rooms[i]={d.rooms[i].lo,d.rooms[i].hi};
  for(int i=0;i<levels;i++)storeys[i]={d.storeys[i].lo,d.storeys[i].hi};
  for(int i=0;i<total;i++){auto& q=d.doors[i];ports[i]={q.room,q.other,{q.sill,q.height,q.width}};if(i>=doors){ports[i].room+=holdBase;ports[i].other+=holdBase;across[i]=q.style>>8&1;}else across[i]=ab(q.sill.x-rooms[q.room].lo.x)<.01f||ab(q.sill.x-rooms[q.room].hi.x)<.01f;}
  for(U i=0;i<h.wells;i++)well(d.wells[i].lip,d.wells[i].width,d.wells[i].length);
  for(int i=0;i<count;i++){
   if(!nFloors||ab(floors[nFloors-1].y-rooms[i].lo.y)>.01f){if(nFloors==16)fail("Ship design decks");floors[nFloors++]={rooms[i].lo.y,rooms[i].hi.y,i,i};}
   auto& f=floors[nFloors-1];f.last=i+1;f.top=mx(f.top,rooms[i].hi.y);
  }
 }
 // The rooms a height could be in, one deck at a time.
 template<class F>void between(float low,float high,F visit)const{
  if(!nFloors){for(int i=0;i<count;i++)visit(i);return;}
  for(int k=0;k<nFloors;k++)if(floors[k].y<=high&&floors[k].top>=low)for(int i=floors[k].first;i<floors[k].last;i++)visit(i);
 }
 bool holds(int i,V p)const{auto& r=rooms[i];return p.y>=r.lo.y-.01f&&p.y<=r.hi.y+.01f&&p.x>=r.lo.x&&p.x<=r.hi.x&&p.z>=r.lo.z&&p.z<=r.hi.z;}
 int find(V p)const{
  if(!nFloors){for(int i=0;i<count;i++)if(holds(i,p))return i;return -1;}
  for(int k=0;k<nFloors;k++)if(p.y>=floors[k].y-.01f&&p.y<=floors[k].top+.01f)for(int i=floors[k].first;i<floors[k].last;i++)if(holds(i,p))return i;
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
 return mn(1.f,w.separated&&bowRoom(d,layout,i,x)?w.bow[i]:w.fill[i]);
}
static const Plan& plan(int v){
 static Plan plans[MarineKit::oceanCount];
 int k=v-MarineKit::first;auto& p=plans[k];
 if(k==2&&MarineKit::custom){static Plan empty;return empty;}
 if(!p.count){
  if(MarineKit::own(v))p.drawn(MarineKit::design(v));
  else if(k<4){
   p.build(k);
   upperFlights(v,[&](V lip,float width,float length){p.well(lip,width,length);});
  }else if(!p.importModel(v))fail("Marine room topology");
 }
 return p;
}
// Door leaves slide into the jambs. 1..127 is the travel of a manual
// opening, 128..255 is a failed latch. Both stay open after release.
static bool endDoor(const Room& r,V p){return ab(p.x-r.lo.x)<.01f||ab(p.x-r.hi.x)<.01f;}
static int swinging(int v,const Plan& p){return MarineKit::own(v)?p.total:p.doors;}
static bool ends(int v,const Plan& p,int i){return MarineKit::own(v)?p.across[i]:endDoor(p.rooms[p.ports[i].room],p.ports[i].aperture.sill);}
static float travel(B b){return float(b&127)/127.f;}
// Cabin doors on ships drawn in Studio. There are too many to flood one by
// one, so the water takes a whole passage of cabins as one room and these only
// open and shut. How far each has gone is not saved.
constexpr int openAlways=255,leafIds=4000;
struct Ajar {const Water* of;B open[1500];};
static Ajar ajar[12];static int nextAjar;
static Ajar* ajarFor(const Water& w,bool make=false){
 for(auto& a:ajar)if(a.of==&w)return &a;
 if(!make)return nullptr;
 auto& a=ajar[nextAjar++%12];memset(&a,0,sizeof a);a.of=&w;return &a;
}
static bool passage(int v,int i){return MarineKit::own(v)&&MarineKit::design(v).doors[i].style==U(openAlways);}
// The ship's own people never open a watertight door with water behind it.
static bool wetGate(const Damage* d,int v,const Plan& layout,int i){
 if(!d||!d->count||!MarineKit::own(v)||i<layout.doors)return false;
 const int a=layout.ports[i].room-holdBase,b=layout.ports[i].other-holdBase;
 return (a>=0&&a<mostCells&&d->water[a]>.004f)||(b>=0&&b<mostCells&&d->water[b]>.004f);
}
static void approach(Water& w,int v,V foot,V motion,const Damage* folk=nullptr){
 if(v<MarineKit::first||v==MarineKit::first+2||dot(motion,motion)<.001f)return;
 auto& layout=plan(v);
 if(MarineKit::own(v)){
  auto& s=MarineKit::design(v);Ajar* a=ajarFor(w);
  for(U i=0;i<s.head->leaves;i++){
   auto& q=s.leaves[i];V d=q.sill-foot;if(ab(d.x)>1.6f||ab(d.z)>1.6f||d.y>.15f||d.y<-2.2f)continue;
   bool end=q.style&256;float along=end?d.x:d.z,across=end?d.z:d.x,vel=end?motion.x:motion.z;
   if(ab(along)<1.05f&&ab(across)<q.width*.5f+.14f&&vel*along>.001f){if(!a)a=ajarFor(w,true);if(!a->open[i])a->open[i]=1;}
  }
 }
 for(int i=0;i<swinging(v,layout);i++){
  auto& port=layout.ports[i];auto& a=port.aperture;
  V d=a.sill-foot;
  if(w.latch[i]||passage(v,i)||d.y>.15f||d.y< -2.32f)continue;
  bool end=ends(v,layout,i);
  float along=end?d.x:d.z,across=end?d.z:d.x,vel=end?motion.x:motion.z;
  if(ab(along)<1.16f&&ab(across)<a.width*.5f+.12f&&vel*along>.001f&&!wetGate(folk,v,layout,i))w.latch[i]=1;
 }
}
template<class F>static void panels(const Water& w,int v,F visit){
 if(v<MarineKit::first||v==MarineKit::first+2)return;
 auto& layout=plan(v);
 for(int i=0;i<swinging(v,layout);i++){
  auto& port=layout.ports[i];auto& a=port.aperture;
  if(passage(v,i))continue;
  float t=travel(w.latch[i]);if(t>=1)continue;const float tall=MarineKit::own(v)?a.height*.5f:1.155f;
  bool end=ends(v,layout,i);
  for(int sign=-1;sign<=1;sign+=2){
   float half=a.width*.25f*(1-t),off=sign*(a.width*.5f-half);
   V p=a.sill+V{end?0:off,tall,end?off:0};
   V h=end?V{.047f,tall,half}:V{half,tall,.047f};
   visit(i,p,h,end,sign);
  }
 }
 if(!MarineKit::own(v))return;
 auto& s=MarineKit::design(v);const Ajar* list=ajarFor(w);
 for(U i=0;i<s.head->leaves;i++){
  auto& q=s.leaves[i];float t=list?travel(list->open[i]):0;if(t>=1)continue;
  bool end=q.style&256;float half=q.width*.5f*(1-t),off=q.width*.5f*t;
  visit(leafIds+int(i),q.sill+V{end?0:off,q.height*.5f,end?off:0},end?V{.022f,q.height*.5f,half}:V{half,q.height*.5f,.022f},end,1);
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
   if(i>=leafIds)ajarFor(w,true)->open[i-leafIds]=255;else w.latch[i]=255;hit=true;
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
  if(v!=MarineKit::first+2&&!passage(v,i)){
   if(w.latch[i])p.aperture.width*=travel(w.latch[i]);
   else if(p.other>=0)p.aperture.height=.012f; // ordinary door undercut
   else continue; // weather-tight exterior closure
  }
  if(p.aperture.width>0)visit(p);
 }
 auto torn=[&](int i,V p,float radius){
   auto& r=layout.rooms[i];
   float bottom=mx(r.lo.y,p.y-radius),top=mn(r.hi.y,p.y+radius);
   if(top<=bottom||p.x<r.lo.x-radius||p.x>r.hi.x+radius||
      p.z<r.lo.z-radius||p.z>r.hi.z+radius)return;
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
 };
 for(int i=0;i<layout.count;i++){
  auto& r=layout.rooms[i];
  if(parted(d)&&r.lo.x<d.seam&&r.hi.x>d.seam)
   for(int side=-1;side<=1;side+=2)
    visit(Port{i,-1,{{d.seam+side*.001f,r.lo.y,(r.lo.z+r.hi.z)*.5f},r.hi.y-r.lo.y,r.hi.z-r.lo.z}});
  if(!layout.nFloors)for(U j=0;j<d.count;j++)torn(i,d.cuts[j].point(),d.cuts[j].radius());
 }
 if(layout.nFloors)for(U j=0;j<d.count;j++){V p=d.cuts[j].point();float radius=d.cuts[j].radius();layout.between(p.y-radius,p.y+radius,[&](int i){torn(i,p,radius);});}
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
   if(plan.nFloors&&!water.fill[i]){surface[i]=-500;continue;}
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
 if(MarineKit::own(v))if(Ajar* a=ajarFor(water))for(U i=0;i<MarineKit::design(v).head->leaves;i++){
  B& q=a->open[i];if(!q||(q&127)==127)continue;int n=(q&127)+int(mx(1,dt*420+.5f));q=B((q&128)|(n>=127?127:n));
 }
 for(int i=0;i<swinging(v,layout);i++){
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
   Frame old(prior);float y=r.level(old,mn(1.f,water.fill[i]));
   water.bow[i]=section(d,r,r.hi.x).sounding(old).fraction(y);
   water.fill[i]=section(d,r,r.lo.x).sounding(old).fraction(y);
  }
  water.separated=1;
 }
 if(MarineKit::own(v))return load; // ship_water.inc moves the water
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
  if(water.latch[i]||passage(v,i))continue;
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
