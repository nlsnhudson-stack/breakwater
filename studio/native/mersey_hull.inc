// Kingshaven and London vessels. Included within Actors after Passage and Model.
// The save contains cuts in the authored panel frame, never world-space mesh
// data. Rendering, subsequent hits and ray casts use the same surviving boxes.
namespace Hull {
constexpr int maxCuts=512,mostLeaks=1536,mostPaths=1024,mostCells=16,mostWalls=22;
// Shorten only the exposed plating. Keep the submerged strakes,
// full cabin heights and deck thickness unchanged.
constexpr float drop(U type){return type==6?.75f:type==7?.60f:0;}
static float authoredDeck[17]={.68f,.68f,1.50f,1.16f,1.57f,1.62f,4.8f,4.f,1.45f};
static float deck[17]={.68f,.68f,1.50f,1.16f,1.57f,1.62f,4.8f-drop(6),4.f-drop(7),1.45f};
// Hulls whose flooding, trim and breaking are worked out from their plating.
static bool large(U type){return type==6||type==7||type>=U(MarineKit::Own::firstType);}
static float seaLevel(){return merseyMode?merseyOrigin.y-1.19f:-4.f;}
static float seaBed(){return mapMode?World::bed():seaLevel()-82.f;}
// World-anchored silt tiles. Keep the bearing surface continuous under
// long hulls. Gravel and ripples are shallow surface dressing only.
static void drawBed(){
 if(camera.eye.y>seaLevel()+2.f)return;
 int cx=int(fl(camera.eye.x/24)),cz=int(fl(camera.eye.z/24));
 float y=seaBed();
 for(int i=-12;i<=12;i++)for(int j=-12;j<=12;j++){
  int x=cx+i,z=cz+j;
  V p={(x+.5f)*24,y-1,(z+.5f)*24};
  V delta=p-camera.eye;
  if(!inView(delta,19,dot(delta,delta)))continue;
  U seed=U(x)*73856093u^U(z)*19349663u;
  auto noise=[&](){seed=seed*1664525u+1013904223u;return float(seed>>8)/16777216.f;};
  U sand=0x676754+U(noise()*6)*0x010101;
  emit({p,{12,1,12},sand,1,0,0});
  if(i*i+j*j>36)continue;
  for(int k=0;k<23;k++){
   float a=p.x+23*(noise()-.5f),b=p.z+23*(noise()-.5f);
   float size=.04f+.21f*noise();
   bool rock=k%4==0;
   V h=rock?V{size,.39f*size,.83f*size}:V{.6f+2*noise(),.012f+.009f*noise(),.07f+.3f*noise()};
   emit({{a,y,b},h,rock?0x494c44u:k%2?0x76725cu:0x595f50u,1,.27f+.35f*noise(),0});
  }
 }
}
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
 float crack[mostWalls]; // surface cracking to 1, then successive perforations
 float water[mostCells]; // how full each compartment is, in the order bayAt gives
 float list,trim,depth,rollRate,trimRate,down,engine;
 U gone;
 // Aft and forward fragments retain independent motion about the fracture.
 Section end[2];
 // After rupture strain stores half the gap and bias its opening speed.
 // Age drives debris only. No clock controls buoyancy or separation.
 float strain,seam,age,bias,hinge;
 U prior; // cut count when the hull parted
};
static_assert(sizeof(Damage)<=4400);
static bool parted(const Damage& d){return d.age>0;}
static float drop(const Damage& d){return d.depth;}
static bool sunk(const Damage& d){return d.gone!=0;}
static float flood(const Damage&,U type);
static float power(const Damage& d,U type){
 // Water in the aft machinery spaces can disable propulsion before
 // the bow loses buoyancy. A broken hull can never take power.
 float aft=.5f*(d.water[0]+d.water[2]);
 if(type>=U(MarineKit::Own::firstType)){const U m=MarineKit::designOf(type).head->machinery;int n=0;aft=0;for(int i=0;i<mostCells;i++)if(m>>i&1){aft+=d.water[i];++n;}if(n)aft/=n;}
 float wet=mx(flood(d,type),aft*.84f);
 return sunk(d)||parted(d)?0:(1-d.engine)*clamp(1.25f-2.18f*wet,0,1);
}
static bool valid(const Damage& d,int vessel){
 if(U(vessel)>=Passage::nShips+MarineKit::oceanCount||d.count>maxCuts||d.gone>1)return false;
 if(!(d.age>=0&&d.age<120&&d.strain>=0&&d.strain<(parted(d)?96.f:2.f)&&ab(d.seam)<=60&&
      ab(d.hinge)<=100&&ab(d.bias)<=12&&d.prior<=d.count))return false;
 if(parted(d)&&(!d.prior||vessel<Passage::nShips||vessel==Passage::nShips+2))return false;
 for(auto& e:d.end)if(!(ab(e.draft)<512&&ab(e.down)<64&&ab(e.tilt)<3.142f&&
                         ab(e.spin)<12&&ab(e.roll)<3.142f&&ab(e.rock)<12))return false;
 for(U i=0;i<d.count;i++){
  auto& c=d.cuts[i];V p=c.point();
  if(c.r<=0||c.radius()>64||ab(p.x)>127||ab(p.y)>64||ab(p.z)>32)return false;
 }
 for(float q:d.crack)if(!(q>=0&&q<=7))return false;
 for(float q:d.water)if(!(q>=0&&q<=1))return false;
 return d.engine>=0&&d.engine<=1&&ab(d.list)<3.142f&&ab(d.trim)<3.142f&&
    ab(d.depth)<512&&ab(d.rollRate)<12&&ab(d.trimRate)<12&&ab(d.down)<64;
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
   x=d.hinge+(bow?1.f:-1.f)*d.strain;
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
 return k<6?eyes[k]:MarineKit::bridge(k)-V{0,drop(k),0};
}
enum Divider:U {none,centreline,transverse};
struct Piece {
 V p,h;
 U rgb,mat;
 Divider divider;
 bool shell,inside;
 B slack; // how far it was drawn from its support, in centimetres
};
#include "hull_shape.inc"
#include "hull_skin_tags.inc"
// Bounds of the internal spaces, inset from the actual shell.
// Clipper floats are separate. Never fill the air between the pontoons.
struct Hold {
 float aft,bow,floor,roof,inner,outer;
};
static Hold holds[17]={
 {-4.26f,2.42f,-.45f,.49f,0,1.185f},
 {-4.26f,2.42f,-.45f,.49f,0,1.185f},
 {-15.8f,10.4f,-.80f,.66f,2.08f,3.96f},
 {-13.92f,9.81f,-.87f,.49f,0,3.355f},
 {-8.29f,5.83f,-1.01f,1.23f,0,2.925f},
 {-21.59f,17.91f,-1.07f,1.21f,0,4.835f},
 {-58.f,45.f,-3.06f,4.50f-drop(6),0,8.52f},
 {-49.f,38.f,-3.06f,3.70f-drop(7),0,7.0f},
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
// The two liners and freighter have port and starboard holds in each
// of three sections. Keep the four original end indices for smaller boats.
constexpr float aftWall=-18.f,foreWall=16.f;
static bool drawn(U t){return t>=U(MarineKit::Own::firstType);}
static const MarineKit::Own::Head& plans(U t){return *MarineKit::designOf(t).head;}
static float stern(U t){return drawn(t)?plans(t).wall[0]:aftWall;}
static float stem(U t){return drawn(t)?plans(t).wall[plans(t).walls-1]:foreWall;}
// Places along the ship where a bulkhead crosses it, and where it could break.
static int joints(U t){return drawn(t)?int(plans(t).walls):2;}
static float joint(U t,int j){return drawn(t)?plans(t).wall[j]:j?foreWall:aftWall;}
static float bulkhead,forwardBulkhead,waterplane;
static bool customHull(U t){return t==8&&MarineKit::custom;}
static bool threeSections(U t){return large(t)||(customHull(t)&&forwardBulkhead>bulkhead);}
static int parts(U t){return drawn(t)?int(plans(t).walls)+1:threeSections(t)?3:2;}
static int bays(U type){return 2*parts(type);}
static bool starboard(int i,U t){return drawn(t)?i&1:i==2||i==3||i==5;}
static float division(U t){return customHull(t)?bulkhead:0.f;}
static float rearLimit(U t){return large(t)?stern(t):division(t);}
static float frontLimit(U t){return large(t)?stem(t):customHull(t)?forwardBulkhead:0.f;}
static int bayAt(U t,V p){
 if(drawn(t)){auto& h=plans(t);int k=0;while(k<int(h.walls)&&p.x>=h.wall[k])++k;return 2*k+(p.z>=0);}
 if(threeSections(t)&&p.x>=rearLimit(t)&&p.x<frontLimit(t))return 4+(p.z>=0);
 return int(p.x>=division(t))+2*int(p.z>=0);
}
static float startX(U t,int i){
 if(drawn(t))return i<2?holds[t].aft:plans(t).wall[i/2-1];
 return i>=4?rearLimit(t):(i&1)?frontLimit(t):holds[t].aft;
}
static float endX(U t,int i){
 if(drawn(t))return i/2>=int(plans(t).walls)?holds[t].bow:plans(t).wall[i/2];
 return i>=4?frontLimit(t):(i&1)?holds[t].bow:rearLimit(t);
}
// A drawn ship: the middle wall of each part in turn, then each bulkhead's two halves.
static int walls(U type){return drawn(type)?3*parts(type)-2:threeSections(type)?7:4;}
static bool longitudinal(int wall,U t){return drawn(t)?wall<parts(t):wall<2||wall==4;}
static int firstBay(int wall,U type=6){
 if(drawn(type)){int k=wall-parts(type);return k<0?2*wall:k;}
 constexpr int starts[]={0,1,0,2,4,4,5};return starts[wall];
}
static int nextBay(int wall,U type=6){
 if(drawn(type)){int k=wall-parts(type);return k<0?2*wall+1:k+2;}
 constexpr int ends[]={2,3,4,5,5,1,3};
 return threeSections(type)?ends[wall]:wall<2?wall+2:wall==2?1:3;
}
static Room room(const Damage& d,U type,int i){
 auto& h=holds[type];bool side=starboard(i,type);
 float lo=startX(type,i),hi=endX(type,i);
 return {{lo+(lo==h.aft?0:.043f),h.floor,side?h.inner+.043f:-h.outer},
         {hi-(hi==h.bow?0:.043f),h.roof,side?h.outer:-h.inner-.043f}};
}
#include "hold_stairs.inc"
static Piece piece(const MarineKit::Own::Plate& q){return {q.p,q.h,q.rgb,q.mat,Divider(q.tags&3),bool(q.tags&4),bool(q.tags&8)};}
static U pieceCount(int v){return MarineKit::own(v)?MarineKit::design(v).head->plates:MarineKit::craft(v).count;}
template<class F>static void original(int vessel,F visit){
 if(MarineKit::own(vessel)){auto& d=MarineKit::design(vessel);for(U i=0;i<d.head->plates;i++)visit(piece(d.plates[i]));return;}
 auto& boat=MarineKit::craft(vessel);
 for(U j=0;j<boat.count;j++){
  const auto& q=MarineKit::panel(vessel,j);
  V p=q.p,h=q.size*.5f;
  if(large(boat.type)){
   auto lower=[&](float y){return y-drop(boat.type)*clamp((y-.2f)/(authoredDeck[boat.type]-.50f),0,1);};
   if(p.y-h.y>=authoredDeck[boat.type]-.301f)p.y-=drop(boat.type);
   else if(p.y+h.y>.20f){
    float a=lower(p.y-h.y),b=lower(p.y+h.y);
    p.y=(a+b)*.5f;h.y=(b-a)*.5f;
   }
  }
  if(boat.type<6&&q.mat==4&&h.x>2&&p.y-h.y<-.3f){
   // River templates used a single solid block for the entire bilge.
   // Preserve its outer dimensions while exposing a real void on cuts.
   for(int sign=-1;sign<=1;sign+=2){
    visit(Piece{p+V{0,sign*(h.y-.05f),0},{h.x,.05f,h.z},q.rgb,q.mat,none,true});
    visit(Piece{p+V{0,0,sign*(h.z-.05f)},{h.x,h.y-.1f,.05f},q.rgb,q.mat,none,true});
    visit(Piece{p+V{sign*(h.x-.05f),0,0},{.05f,h.y-.1f,h.z-.1f},q.rgb,q.mat,none,true});
   }
  }else if(q.mat==5&&h.x>1&&h.z>1&&h.y>.21f){
   // Retain the glazing around an open wheelhouse interior.
   for(int side=-1;side<=1;side+=2){
    visit(Piece{p+V{side*(h.x-.054f),0,0},{.054f,h.y,h.z},q.rgb,q.mat});
    visit(Piece{p+V{0,0,side*(h.z-.054f)},{h.x-.108f,h.y,.054f},q.rgb,q.mat});
   }
  }else{
   if(vessel>=MarineKit::first+4&&(q.mat&(1u<<12)))continue;
   Piece panel={p,h,q.rgb,q.mat,none,vessel>=MarineKit::first+4?bool(q.mat&(1u<<11))&&p.y<deck[boat.type]:exteriorPanel(vessel,j)};
   if(large(boat.type))fitStairs(vessel,panel,visit);else visit(panel);
  }
 }
 auto& hold=holds[boat.type];
 float y=.5f*(hold.floor+hold.roof),height=.5f*(hold.roof-hold.floor);
 if(large(boat.type)){
  addStairs(vessel,visit);
  // Match the three courses of the shell. A rectangular divider either
  // leaves gaps at shoulder height or pokes out through the lower chine.
  bool classic=vessel==MarineKit::first+3;
  float half=MarineKit::length[boat.type]-.18f;
  float w=classic?11.88f:boat.type==7?9.91f:11.9f;
  visit(Piece{{0,y,0},{half,height,.042f},0x46555c,6,centreline});
  constexpr float stations[]={aftWall,foreWall};
  for(float x:stations)for(int sign=-1;sign<=1;sign+=2){
   auto panel=[&](float low,float high,float extent){
    visit(Piece{{x,.5f*(low+high),sign*.5f*extent},
     {.042f,.5f*(high-low),.5f*extent},0x46555c,6,transverse});
   };
   float chine=classic?-1.9f:-1.74f,lip=classic?.18f:.20f;
   panel(hold.floor,chine,w*.66f);
   panel(chine,lip,w*(classic?.85f:.84f));
   panel(lip,hold.roof,w-.18f);
  }
 }else{
  if(!hold.inner)visit(Piece{{.5f*(hold.aft+hold.bow),y,0},
     {.5f*(hold.bow-hold.aft),height,.042f},0x46555c,6,centreline});
  for(int wall=0;wall<(threeSections(boat.type)?2:1);wall++)for(int sign=-1;sign<=1;sign+=2)
   visit(Piece{{wall?frontLimit(boat.type):division(boat.type),y,sign*.5f*(hold.outer+hold.inner)},
      {.042f,height,.5f*(hold.outer-hold.inner)},0x46555c,6,transverse});
 }
}
struct Breach {
 V sill;float height,width;
 int cell;
};
// Integrate discharge over the height of a rectangular opening. Below
// both surfaces the head is constant. Above the lower surface it falls
// to zero at the higher one. Positive discharge enters the vessel.
static float lowerLip(const Breach& hole,const Frame& frame){
 return frame.at(hole.sill).y+mn(0,hole.height*frame.a*frame.c);
}
static float discharge(const Breach& hole,const Frame& frame,float sea,float pool){
 float source=mx(sea,pool),sink=mn(sea,pool);
 float sill=lowerLip(hole,frame);
 if(source<=sill||source-sink<.0001f)return 0;
 float vertical=ab(frame.a*frame.c);
 if(vertical<.001f)return (sea>pool?1.f:-1.f)*.63f*hole.width*hole.height*__builtin_sqrtf(19.62f*(source-mx(sink,sill)));
 float top=mn(source,sill+hole.height*vertical);
 float shared=mx(0,mn(top,sink)-sill);
 float integral=shared*__builtin_sqrtf(source-sink);
 if(top>sink){
  float a=source-mx(sill,sink),b=mx(0,source-top);
  integral+=(2.f/3)*(a*__builtin_sqrtf(a)-b*__builtin_sqrtf(b));
 }
 return (sea>pool?1.f:-1.f)*.63f*hole.width*__builtin_sqrtf(19.62f)*integral/vertical;
}
static bool coveredDeck(int vessel,V p);
struct Skin {
 const Damage* key;int vessel;
 Piece* part;int n,capacity;float removedWork;
 Cut record[maxCuts];
 U edits,prior;float seam;
 // One cut can open either end of either side. Each actual passage
 // through a divider also has a separate sill, width and height.
 Breach leak[mostLeaks],hatch[mostLeaks];int leaks,hatches;
 struct Passageway {B wall;Breach hole;} path[mostPaths];
 int paths;float missing[7];
 Piece debris[36];U fragments;
 // Runtime cache only. A split samples timber from the actual missing
 // strip, separately from the preceding cut's debris reservoir.
 Piece torn[26];U tornCount,released,cabin,loose;
 float checkAt;int scan;
 // Runs of pieces with their bounds, so a look at one place skips the rest.
 struct Block {V lo,hi;};
 static constexpr int run=96;
 Block* block;int blocks;
 // Sections that have come away and wait to be set falling.
 struct Fall {Piece* part;int n;V mid,half;Fall* next;} *fall;
 bool quiet; // being put together again from its list of cuts
 void bound(int first=0){
  blocks=(n+run-1)/run;
  for(int k=first/run;k<blocks;k++){
   V a={1.e6f,1.e6f,1.e6f},b=a*-1.f;int end=(k+1)*run<n?(k+1)*run:n;
   for(int i=k*run;i<end;i++){V h=span(part[i]),lo=part[i].p-h,hi=part[i].p+h;a={mn(a.x,lo.x),mn(a.y,lo.y),mn(a.z,lo.z)};b={mx(b.x,hi.x),mx(b.y,hi.y),mx(b.z,hi.z)};}
   block[k]={a,b};
  }
 }
 // The index of every piece whose bounds meet this box.
 template<class F>void around(V a,V b,F visit)const{
  for(int k=0;k<blocks;k++){
   auto& c=block[k];if(c.lo.x>b.x||c.lo.y>b.y||c.lo.z>b.z||c.hi.x<a.x||c.hi.y<a.y||c.hi.z<a.z)continue;
   int end=(k+1)*run<n?(k+1)*run:n;
   for(int i=k*run;i<end;i++){V h=span(part[i]),p=part[i].p;if(p.x-h.x<=b.x&&p.y-h.y<=b.y&&p.z-h.z<=b.z&&p.x+h.x>=a.x&&p.y+h.y>=a.y&&p.z+h.z>=a.z)visit(i);}
  }
 }
};
// Multiple large ships can share a MarineKit template. Cache by instance,
// and verify the actual cut list on access (a load can reuse an address).
static Skin cache[112];
static U victim;
static void discard(Skin& s){
 if(s.part)dealloc(s.part);
 if(s.block)dealloc(s.block);
 while(s.fall){auto* f=s.fall;s.fall=f->next;dealloc(f->part);dealloc(f);}
 s.part=nullptr;s.block=nullptr;s.key=nullptr;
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
 if(m.n==m.capacity){
  int room=m.capacity+m.capacity/2+4096;
  Piece* more=make<Piece>(room);memcpy(more,m.part,m.n*sizeof(Piece));dealloc(m.part);m.part=more;m.capacity=room;
  auto* bounds=make<Skin::Block>(room/Skin::run+2);
  if(m.block){memcpy(bounds,m.block,m.blocks*sizeof(Skin::Block));dealloc(m.block);}
  m.block=bounds;
 }
 m.part[m.n++]=p;
}
static V minimum(V a,V b){return {mn(a.x,b.x),mn(a.y,b.y),mn(a.z,b.z)};}
static V maximum(V a,V b){return {mx(a.x,b.x),mx(a.y,b.y),mx(a.z,b.z)};}
#include "hull_support.inc"
static void split(Skin& m,Piece q,V lo,V hi,V a,V b,const Facing* turn,Piece* chips,int& nChips){
 // Peel off disjoint slabs around the removed centre. Thin metal slivers
 // break away. Larger edges expose the dark backing of the torn plating.
 auto place=[&](V p,V r){V mid=(p+r)*.5f;return turn?q.p+outof(*turn,mid):mid;};
 auto gone=[&](V p,V r){
  Piece c={place(p,r),(r-p)*.5f,q.rgb,q.mat,none,false,false,q.slack};
  if(nChips<96)chips[nChips]=c;++nChips;return c;
 };
 auto keep=[&](V p,V r,float thickness){
  if(thickness<.036f){if(thickness>.0002f)gone(p,r);return;}
  U tint=q.rgb;
  if(q.divider==none&&thickness<.16f&&q.mat!=5&&tint!=0xffefc9)tint=((tint&0xfefefe)>>1)+0x221d1a;
  append(m,{place(p,r),(r-p)*.5f,tint,q.mat,q.divider,q.shell,q.inside,q.slack});
 };
 keep(lo,{a.x,hi.y,hi.z},a.x-lo.x);
 keep({b.x,lo.y,lo.z},hi,hi.x-b.x);
 keep({a.x,lo.y,lo.z},{b.x,a.y,hi.z},a.y-lo.y);
 keep({a.x,b.y,lo.z},{b.x,hi.y,hi.z},hi.y-b.y);
 keep({a.x,a.y,lo.z},{b.x,b.y,a.z},a.z-lo.z);
 keep({a.x,a.y,b.z},{b.x,b.y,hi.z},hi.z-b.z);
 fragment(m,gone(a,b));
}
static bool carve(Skin& m,Cut cut){

 V p=cut.point();float r=cut.radius();
 // Two intersecting cuts give stepped shoulders instead of deleting an
 // entire 40 metre strip when a single spot on the barge is struck.
 V axes[]={{1,.67f,.79f},{.69f,1,1}};
 m.fragments=0;m.removedWork=0;
 struct Opening {
  V low,high;bool any;
  void add(V a,V b){
   if(b.x<=a.x||b.y<=a.y||b.z<=a.z)return;
   low=any?minimum(low,a):a;high=any?maximum(high,b):b;any=true;
  }
  Breach mouth(int cell)const{
   V s=(low+high)*.5f,span=high-low;s.y=low.y;
   return {s,span.y,mx(span.x,span.z),cell};
  }
 } rim[mostCells]={},hatch[mostCells]={},gate[mostWalls]={};
 U type=MarineKit::craft(m.vessel).type;
 auto& hold=holds[type];
 const int first=m.n;int dead=0,early=0,firstDead=m.n;Piece chips[96];int nChips=0;
 auto kill=[&](int i){m.part[i].h.x=-1;++dead;early+=i<first;if(i<firstDead)firstDead=i;};
 // The pieces that can be reached are found once, in the runs beside the hole.
 const float most=r*Materials::furthest+.05f;int* site=make<int>(first+1);int sites=0;
 m.around(p-V{most,most,most},p+V{most,most,most},[&](int i){site[sites++]=i;});
 for(int k=0;k<sites;k++){Piece q=m.part[site[k]];if(tapered(q.mat)){kill(site[k]);slices(q,.3f,[&](const Piece& s){append(m,s);});}}
 for(V e:axes){
  const int all=sites+m.n-first;
  for(int k=0;k<all;k++){
   const int i=k<sites?site[k]:first+k-sites;
   Piece q=m.part[i];if(q.h.x<=0)continue;
   // A through-cut can cross glazing, metal skin and wooden joinery.
   // Bound the bite separately on each surviving panel.
   V half=e*(r*float(Materials::get(q.mat).reach));
   // A plate at an angle is cut along its own faces, so what is left of it
   // stays exactly in line with what it was.
   const bool angled=turned(q.mat);Facing turn;V centre=p,lo=q.p-q.h,hi=q.p+q.h;
   if(angled){turn=Passage::Rivercraft::facing(q.mat);centre=into(turn,p-q.p);lo=q.h*-1.f;hi=q.h;}
   if(m.prior&&((q.p.x>=m.seam)!=(p.x>=m.seam)))continue;
   V a=maximum(lo,centre-half),b=minimum(hi,centre+half),size=b-a;
   if(size.x<.0001f||size.y<.0001f||size.z<.0001f)continue;
   V boxLo=a,boxHi=b,outLo=lo,outHi=hi;
   if(angled){V mid=q.p+outof(turn,(a+b)*.5f),h=spread(turn,(b-a)*.5f);boxLo=mid-h;boxHi=mid+h;h=spread(turn,q.h);outLo=q.p-h;outHi=q.p+h;}
   // Only structural plating communicates with the sea. Intersect
   // each removed portion separately so a diagonal pair of cuts cannot
   // feed an untouched corner. A damaged deck drains into the hold below.
   auto bounds=[&](int k,V& l,V& h){
    if(drawn(type)){if(k>1)l.x=mx(startX(type,k),l.x);if(k<bays(type)-2)h.x=mn(endX(type,k),h.x);return;}
    if(threeSections(type)){
     if(k>=4||k&1)l.x=mx(startX(type,k),l.x);
     if(k>=4||!(k&1))h.x=mn(endX(type,k),h.x);
    }else if(k&1)l.x=mx(division(type),l.x);else h.x=mn(division(type),h.x);
   };
   if(q.shell)for(int k=0;k<bays(type);k++){
    V l=boxLo,h=boxHi;bounds(k,l,h);
    if(starboard(k,type))l.z=mx(hold.inner,l.z);else h.z=mn(-hold.inner,h.z);
    if(large(type)&&outLo.y>=hold.roof-.035f&&outHi.y<=deck[type]+.01f&&
       coveredDeck(m.vessel,(l+h)*.5f)){
     // Only a cut spanning the entire deck plate opens into the hold.
     if(boxLo.y<=outLo.y+.003f&&boxHi.y>=outHi.y-.003f)hatch[k].add(l,h);
    }else rim[k].add(l,h);
   }
   if(q.divider==centreline&&a.z-lo.z<.036f&&hi.z-b.z<.036f){
    for(int k=0;k<parts(type);k++){
     V l=boxLo,h=boxHi;int cell=k==2?4:k;
     bounds(drawn(type)?2*k:cell,l,h);gate[drawn(type)?k:cell].add(l,h);
    }
   }else if(q.divider==transverse&&a.x-lo.x<.036f&&hi.x-b.x<.036f){
    int wall=threeSections(type)&&q.p.x>.5f*(rearLimit(type)+frontLimit(type))?5:2;
    if(drawn(type)){int near=0;for(int j=1;j<joints(type);j++)if(ab(joint(type,j)-q.p.x)<ab(joint(type,near)-q.p.x))near=j;wall=parts(type)+2*near;}
    gate[wall+(q.p.z>0)].add(boxLo,boxHi);
   }
   m.removedWork+=size.x*size.y*size.z*Materials::get(q.mat).resistance;
   kill(i);
   split(m,q,lo,hi,a,b,angled?&turn:nullptr,chips,nChips);
  }
 }
 dealloc(site);
 if(dead){
  int kept=firstDead;for(int i=firstDead;i<m.n;i++)if(m.part[i].h.x>0){if(kept!=i)m.part[kept]=m.part[i];kept++;}
  m.n=kept;m.bound(firstDead);
 }
 if(!m.fragments)return false;
 for(int k=0;k<bays(type);k++)if(hatch[k].any&&m.hatches<mostLeaks){
  V p=(hatch[k].low+hatch[k].high)*.5f,span=hatch[k].high-hatch[k].low;
  p.y=deck[type];m.hatch[m.hatches++]={p,span.z,span.x,k};
 }
 for(int k=0;k<bays(type);k++)
  if(rim[k].any&&m.leaks<mostLeaks)m.leak[m.leaks++]=rim[k].mouth(k);
 for(int k=0;k<walls(type);k++){
  if(gate[k].any&&m.paths<mostPaths){
   auto port=gate[k].mouth(0);
   m.path[m.paths++]={B(k),port};
   m.missing[k]+=port.width*port.height;
  }
 }
 // What this hole left behind lies at the end of the list.
 if(nChips<=48)supportsNear(m,first-early,chips,nChips);else supports(m);
 return true;
}
// Tear the actual cross section. Cut wide floors into staggered strips
// here, once, so the exposed ribs, deck edges and collision surfaces agree.
static void fracture(Skin& m,float seam){
 m.prior=m.edits;m.seam=seam;
 m.tornCount=0;
 for(int i=m.n-1;i>=0;i--){
  Piece q=m.part[i];V reach=span(q),lo=q.p-reach,hi=q.p+reach;
  if(lo.x>seam+1||hi.x<seam-1)continue;
  // A plate at an angle goes with the end that holds most of it.
  if(turned(q.mat)){if(q.p.x-reach.x<seam-.4f&&q.p.x+reach.x>seam+.4f&&reach.x<.9f)m.part[i]=m.part[--m.n];continue;}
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
    append(m,{{(left+right)*.5f,q.p.y,z},{(right-left)*.5f,q.h.y,w*.5f},q.rgb,q.mat,q.divider,q.shell,q.inside,q.slack});
   }
  }
 }
 m.bound();supports(m);
}
static Skin& skin(const Damage& d,int vessel){
 Skin* m=nullptr;
 for(auto& s:cache)if(s.key==&d&&s.vessel==vessel){m=&s;break;}
 if(!m){
  for(auto& s:cache)if(!s.key){m=&s;break;}
  if(!m){m=&cache[(victim++)%(sizeof(cache)/sizeof(*cache))];discard(*m);}
  m->key=&d;m->vessel=vessel;m->edits=0;
  m->capacity=int(pieceCount(vessel))+4096;
  m->part=(Piece*)alloc(m->capacity*sizeof(Piece));
  m->block=make<Skin::Block>(m->capacity/Skin::run+2);m->blocks=0;m->fall=nullptr;
 }
 bool match=m->edits<=d.count&&m->edits!=0&&(!parted(d)||m->prior||m->edits<=d.prior)&&
   (!m->prior||(m->prior==d.prior&&m->seam==d.seam&&parted(d)));
 for(U i=0;match&&i<m->edits;i++){
  auto a=m->record[i],b=d.cuts[i];match=a.x==b.x&&a.y==b.y&&a.z==b.z&&a.r==b.r;
 }
 if(!match){
  m->prior=m->edits=m->n=m->leaks=m->hatches=0;
  m->released=m->cabin=m->loose=m->tornCount=0;m->checkAt=0;m->scan=0;
  m->paths=0;for(auto& x:m->missing)x=0;
  const B* tie=tiesOf(vessel);int k=0;
  original(vessel,[&](Piece p){p.slack=tie?tie[k]:0;++k;append(*m,p);});m->bound();
 }
 for(;;){
  if(parted(d)&&!m->prior&&m->edits==d.prior)fracture(*m,d.seam);
  if(m->edits>=d.count)break;
  auto cut=d.cuts[m->edits];
  m->quiet=true;carve(*m,cut);m->quiet=false;m->record[m->edits++]=cut;
 }
 return *m;
}
template<class F>static void each(const Damage& d,int vessel,F f){
 if(!d.count){original(vessel,f);return;}
 auto& m=skin(d,vessel);
 for(int i=0;i<m.n;i++)f(m.part[i]);
}
// The pieces near a point. A whole ship drawn in Studio looks only in the
// parts of itself that can reach there.
template<class F>static void near(const Damage& d,int vessel,V p,float reach,F f){
 if(d.count){auto& m=skin(d,vessel);V r={reach,reach,reach};m.around(p-r,p+r,[&](int i){f(m.part[i]);});return;}
 if(!MarineKit::own(vessel)){each(d,vessel,f);return;}
 auto& s=MarineKit::design(vessel);
 for(U i=0;i<s.head->chunks;i++){
  auto& c=s.chunks[i];
  if(p.x<c.lo.x-reach||p.y<c.lo.y-reach||p.z<c.lo.z-reach||p.x>c.hi.x+reach||p.y>c.hi.y+reach||p.z>c.hi.z+reach)continue;
  for(U j=c.first;j<c.first+c.count;j++)f(piece(s.plates[j]));
 }
}
static bool probe(const Damage& d,int vessel,V o,V dir,float& range,V& normal,bool wreck=false){
 if(sunk(d)&&!wreck)return false;
 Frame frame[]={Frame(d,-100),Frame(d,100)};
 V origin[]={frame[0].from(o),frame[1].from(o)};
 V ray[]={frame[0].undo(dir),frame[1].undo(dir)};
 V n;bool found=false;
 if(!d.count&&MarineKit::own(vessel)){
  auto& s=MarineKit::design(vessel);
  for(U i=0;i<s.head->chunks;i++){
   auto& c=s.chunks[i];float reach=range;V side,mid=(c.lo+c.hi)*.5f,half=(c.hi-c.lo)*.5f,off=origin[0]-mid;
   if((ab(off.x)>half.x||ab(off.y)>half.y||ab(off.z)>half.z)&&!rayBox(origin[0],ray[0],mid,half,reach,side))continue;
   for(U j=c.first;j<c.first+c.count;j++)if(struck(piece(s.plates[j]),origin[0],ray[0],range,n)){normal=frame[0].turn(n);found=true;}
  }
  return found;
 }
 if(d.count){
  auto& m=skin(d,vessel);
  for(int k=0;k<m.blocks;k++){
   auto& c=m.block[k];V mid=(c.lo+c.hi)*.5f,half=(c.hi-c.lo)*.5f,side;bool meets=false;
   for(int j=0;j<=int(parted(d));j++){float reach=range;V off=origin[j]-mid;meets|=(ab(off.x)<=half.x&&ab(off.y)<=half.y&&ab(off.z)<=half.z)||rayBox(origin[j],ray[j],mid,half,reach,side);}
   if(!meets)continue;
   for(int i=k*Skin::run;i<m.n&&i<(k+1)*Skin::run;i++){auto& p=m.part[i];int j=parted(d)&&p.p.x>=d.seam;if(struck(p,origin[j],ray[j],range,n)){normal=frame[j].turn(n);found=true;}}
  }
  return found;
 }
 each(d,vessel,[&](const Piece& p){if(struck(p,origin[0],ray[0],range,n)){normal=frame[0].turn(n);found=true;}});
 return found;
}
static bool solid(const Damage& d,int vessel,V q){
 if(sunk(d))return false;
 bool here=false;
 near(d,vessel,q,.1f,[&](const Piece& p){here|=within(p,q,.012f);});
 return here;
}
static bool hit(Damage& d,int vessel,V point,float radius,bool wreck=false){
 if((sunk(d)&&!wreck)||!(radius>0))return false;
 V p=local(d,point);
 // A pulse is its effective range. Only the high-pressure core cuts
 // completely through metal. Direct contact tools retain their full cut.
 float r=clamp(radius<=.4f?radius:.4f+.64f*(radius-.4f),.12f,16);
 if(ab(p.x)>127||ab(p.y)>64||ab(p.z)>32)return false;
 Cut c={int16_t(p.x*256),int16_t(p.y*256),int16_t(p.z*256),int16_t(r*256)};
 Skin& m=skin(d,vessel);
 if(!carve(m,c))return false;
 if(d.count<maxCuts){
  d.cuts[d.count++]=c;m.record[m.edits++]=c;
 }else{
  // The list for the save is full. The ship itself keeps this hole. In the
  // list it takes the place of the smallest one, if it matters more. An old
  // hole never grows and never closes.
  U which=parted(d)&&d.prior<d.count?d.prior:0;
  for(U i=which;i<d.count;i++)if(d.cuts[i].r<d.cuts[which].r)which=i;
  if(c.r>d.cuts[which].r){d.cuts[which]=c;m.record[which]=c;}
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
#include "marine_geometry.inc"
#include "cabin_water.inc"
// Resolve the actual lowest surviving point, including a capsized
// superstructure or an independently rotating half of a broken hull.
static float lowestPanel(const Skin& m,const Frame& f,int half){
 float low=1.e6f;
 for(int i=0;i<m.n;i++){
  auto& q=m.part[i];
  if(half>=0&&int(q.p.x>=m.seam)!=half)continue;
  V h=span(q);float deep=ab(f.s)*h.x+ab(f.a*f.c)*h.y+ab(f.b*f.c)*h.z;
  low=mn(low,f.at(q.p).y-deep);
 }
 return low;
}
#include "hydrostatics.inc"
static bool coveredDeck(int v,V p){
 p.y=deck[MarineKit::craft(v).type];
 return Cabin::plan(v).find(p)>=0;
}
#include "buoyancy.inc"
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
// Keep the external sea plane out of intact air pockets. The renderer
// uses the same station curves to clip the water at the ends of the hull.
static bool inBilge(const Damage& d,int vessel,V p){
 U t=MarineKit::craft(vessel).type;
 if(customHull(t))return p.y>=holds[t].floor-.06f&&p.y<deck[t]&&p.x>=holds[t].aft&&p.x<=holds[t].bow&&ab(p.z)<holds[t].outer;
 if(MarineKit::own(vessel))return p.y>=holds[t].floor-.06f&&p.y<deck[t]-.01f&&ab(p.x)<=MarineKit::length[t]&&ab(p.z)<=MarineKit::design(vessel).breadth(p.x,p.y);
 if(!large(t)||p.y<holds[t].floor-.06f||p.y>=deck[t]-.01f||
    ab(p.x)>MarineKit::length[t])return false;
 if(vessel==MarineKit::first+3)return ab(p.z)<=MarineKit::Meridian::breadth(p.x);
 float u=p.x/(t==7?60.f:71.f);
 float f=mx(0,t==7?(u-.627f)/.373f:(u-.602f)/.398f);
 float a=mx(0,(-u-.795f)/.205f);
 return ab(p.z)<=(t==7?9.91f:11.90f)*(1-.969f*f*f-(t==7?.27f:.57f)*a*a*a);
}
static float bilgeLevel(const Damage& d,int vessel,V p){
 U t=MarineKit::craft(vessel).type;int i=bayAt(t,p);
 if(d.water[i]<=0)return -500.f;
 if(large(t))return MarineGeometry::level(MarineGeometry::profile(vessel).hold[i],Frame(d,p.x),d.water[i]);
 return room(d,t,i).level(Frame(d,p.x),d.water[i]);
}
static bool interiorWater(const Damage& d,int v,const Cabin::Water* cabins,V p,float origin,float& surface){
 surface=seaLevel();
 if(inBilge(d,v,p))surface=origin+bilgeLevel(d,v,p);
 else if(cabins&&v>=MarineKit::first&&Cabin::plan(v).find(p)>=0)
  surface=origin+Cabin::level(*cabins,d,v,p,surface-origin);
 else return false;
 return true;
}
#include "marine_flotsam.inc"
#include "hull_falling.inc"
static void clear(){
 Flotsam::reset();Wreckage::reset();
 for(auto& s:cache)discard(s);
 for(auto& f:flakes)f.key=nullptr;
 cursor=victim=0;
}
#include "meridian_flakes.inc"
static void shed(const Damage& d,int vessel,Model model,float speed,const Cabin::Water* cabins=nullptr){
 if(!d.count)return;
 auto& s=skin(d,vessel);
 auto cut=d.cuts[d.count-1];
 float r=cut.radius();
 V centre=world(model,place(d,cut.point()));
 V localCut=cut.point();
 float sea;bool internal=interiorWater(d,vessel,cabins,localCut,model.p.y,sea);
 U num=s.fragments>36?36:s.fragments;
 if(!num)return;
 U previous=cursor;
 if(!internal)splinters(d,vessel,model,speed,s,num,centre,sea,r);
 Flotsam::chips(previous,cursor);
 Piece source=s.debris[0];
 puff({centre,clamp(r*.76f,.24f,1),source.rgb,source.mat&255,model.f*(speed*.55f)});
 for(U i=0;i<num;i++){
  Piece q=s.debris[i];
  if(internal&&q.divider!=none)continue;
  U seed=hash(i+d.count*83+vessel*1543);
  float u=random01(seed),v=random01(seed+1),w=random01(seed+2);
  V at=world(model,place(d,q.p));
  V direction=norm(at-centre+V{u-.5f,.41f+v,w-.5f});
  float extent=mx(q.h.x,mx(q.h.y,q.h.z));
  V h=q.h*mn(1,(.29f+mn(1.4f,r*.33f)*w)/mx(.01f,extent));
  V vel=model.f*(speed*.78f)+direction*(2.6f+2.1f*v+mn(r,4))+V{0,1.5f+v,0};
  float pool;
  bool enclosed=interiorWater(d,vessel,cabins,q.p,model.p.y,pool);
  float t=(vel.y+__builtin_sqrtf(mx(0,vel.y*vel.y+19.62f*(at.y-pool))))/9.81f;
  if(at.y<pool-.13f)t=0;
  // An underwater offcut that does not float starts sinking right here.
  // Do not send it through a deck to the surface splash animation.
  if(!Flotsam::fragment(d,q,at,h,vel,model.yaw,seed)&&!enclosed)
   flakes[(cursor++)%768]={&d,at,h,vel,model.yaw,(u-.47f)*12,clockTime,pool,mx(t,0),q.rgb,q.mat&255};
  if(i<5)puff({at,.25f,q.rgb,PuffVisualOnly|(q.mat&255),vel});
 }
}
static void flotsam(const Damage& d,int vessel,Model model,const Cabin::Water* cabins){
 auto inside=[&](V p){
  V delta=p-model.p;
  V q=local(d,{dot(model.f,delta),delta.y,dot(model.r,delta)});
  float level;
  return interiorWater(d,vessel,cabins,q,model.p.y,level);
 };
 for(auto& f:flakes){
  if(f.key!=&d)continue;
  float life=clockTime-f.at,wet=life-f.splash;
  bool wood=f.mat==6;
  if(life<0||(f.sea< -300&&life>.42f)||wet>(wood?8.f:2.1f))continue;
  if(f.p.y<f.sea-.13f){
   if(wood)continue; // The buoyant pool is full.
   V p=f.p+f.v*(life/(1+life*4))-V{0,1.35f*life,0};
   if(inside(p))continue;
   emit({p,f.h,f.rgb,f.mat,f.yaw+life*f.spin,life*3.2f});
   continue;
  }
  float t=mn(life,f.splash);
  V p=f.p+f.v*t-V{0,4.905f*t*t,0};
  if(wet>=0){
   p.y=f.sea;if(inside(p))continue;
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
  if(inside(p))continue;
  emit({p,f.h,f.rgb,f.mat,f.yaw+t*f.spin,t*3.2f});
 }
}
// A free surface stays level in world space as the surrounding ship heels.
// The volume calculation uses effective storage dimensions. Render
// out to the actual plating, sharing the water height with the solver.
static Room visibleRoom(const Damage& d,int vessel,int i){
 U type=MarineKit::craft(vessel).type;
 Room r=room(d,type,i);
 if(large(type)){
  float beam=type>=U(MarineKit::Own::firstType)?MarineKit::beam[type]:type==7?9.91f:vessel==MarineKit::first+3?11.88f:11.9f;
  const bool first=drawn(type)?i<2:i<4&&!(i&1),last=drawn(type)?i>=bays(type)-2:i<4&&i&1;
  r.lo.x=first?-MarineKit::length[type]:startX(type,i)-.006f;
  r.hi.x=last?MarineKit::length[type]:endX(type,i)+.006f;
  if(starboard(i,type))r.hi.z=beam;else r.lo.z=-beam;
 }else if(!parted(d)){
  if(i>=4||i&1)r.lo.x=startX(type,i)-.006f;
  if(i>=4||!(i&1))r.hi.x=endX(type,i)+.006f;
 }
 if(!holds[type].inner){if(starboard(i,type))r.lo.z=-.006f;else r.hi.z=.006f;}
 return r;
}
static void poolSurface(Model model,const Frame& f,Room r,float y,float d2,int vessel,bool wet,bool cabin=false){
 V mid=(r.lo+r.hi)*.5f,h=(r.hi-r.lo)*.5f;
 if(h.x<.1f||h.y<.1f||h.z<.1f)return;
 auto axis=[&](V q){
  V v=f.turn(q);
  return model.f*v.x+model.r*v.z+V{0,v.y,0};
 };
 U type=MarineKit::craft(vessel).type;
 float form=cabin?0.f:type>=U(MarineKit::Own::firstType)?float(4+type-MarineKit::Own::firstType):type==7?2.f:type!=6?0.f:vessel==MarineKit::first+3?3.f:1.f;
 Render::GPU::hullWater(world(model,f.at(mid)),axis({1/h.x,0,0}),axis({0,1/h.y,0}),
   axis({0,0,1/h.z}),d2,model.p.y+y,wet?len(h):0,V{mid.x,mid.z,form},cabin&&wet);
}
// Water in the swimming pools of a drawn ship. It lies level however she leans,
// and what stands above the lowest edge of the tank has gone over the side.
static void basins(const Damage& d,int vessel,Model model,float d2){
 if(!MarineKit::own(vessel))return;auto& head=*MarineKit::design(vessel).head;
 for(U i=0;i<head.basins;i++){
  Room r={head.basin[i].lo,head.basin[i].hi};const V mid=(r.lo+r.hi)*.5f;Frame f(d,mid.x);
  float top=1e6f,low=1e6f;for(int k=0;k<4;k++){V q={k&1?r.hi.x:r.lo.x,r.hi.y,k>1?r.hi.z:r.lo.z};top=mn(top,f.at(q).y);q.y=r.lo.y;low=mn(low,f.at(q).y);}
  float level=top-.13f;
  for(U j=0;j<d.count;j++){V p=d.cuts[j].point();float c=d.cuts[j].radius();if(p.x+c>r.lo.x-.3f&&p.x-c<r.hi.x+.3f&&p.y+c>r.lo.y-.2f&&p.y-c<r.hi.y&&p.z+c>r.lo.z-.3f&&p.z-c<r.hi.z+.3f)level=mn(level,f.at(p).y-c);}
  if(level<low+.05f||model.p.y+level<seaLevel())continue;
  const int before=Render::GPU::pools;poolSurface(model,f,r,level,d2,vessel,true,true);
  if(Render::GPU::pools>before)Render::GPU::cabinPool[before].shape.z=1; // clean and still, not floodwater
 }
}
// A submerged opening projects water inward under the difference in head
// between sea and bilge. The jet falls under gravity and stops at the pool.
static void inlet(Model model,const Frame& f,const Breach& hole,float sea,float y,
                  const Room& bay,float rate,int seed,int wall=-1){
 // A puncture feeds a narrow jet, a torn strake a wider curtain.
 V sill=f.at(hole.sill);sill.y=lowerLip(hole,f);
 float vertical=ab(f.c*f.a);
 float wet=mn(hole.height,(sea-sill.y)/mx(.001f,vertical));
 if(wet<=.002f||rate<=.0001f)return;
 V mid=(bay.lo+bay.hi)*.5f;
 V side=hole.sill;if(wall!=7)side.z=mid.z<0?-ab(side.z):ab(side.z);
 float breadth=mn(hole.width,mx(.04f,__builtin_sqrtf(rate)*1.35f));
 int jets=wall>=0&&hole.width<.6f?1:1+int(mn(6,breadth*1.7f));
 bool seam=wall>=0&&wall<7&&hole.width<.45f;
 float width=clamp(breadth/jets,.022f,.73f)*(seam?.53f:1.f);
 for(int k=0;k<jets;k++){
  float jitter=random01(seed+k);
  float offset=breadth*((k+.5f)/jets-.5f);
  bool end=wall==7?mn(ab(side.x-bay.lo.x),ab(side.x-bay.hi.x))<mn(ab(side.z-bay.lo.z),ab(side.z-bay.hi.z)):wall>=2&&wall!=4;
  float elevation=wet*(.87f+.08f*jitter);
  V lip=side+V{end?0:offset,f.c*f.a<0?hole.height-elevation:elevation,end?offset:0};
  lip=maximum(bay.lo,minimum(lip,bay.hi));
  V origin=f.at(lip);if(origin.y>sea)continue;
  V inward=wall<0?f.turn(norm({-lip.x*.048f,.07f,-lip.z})):
     f.turn(!end?V{0,.045f,mid.z>0?1.f:-1.f}:V{mid.x>side.x?1.f:-1.f,.045f,0});
  if(wall==7)inward=f.turn(end?V{side.x<mid.x?1.f:-1.f,.03f,0}:V{0,.03f,side.z<mid.z?1.f:-1.f});
  float head=mn(sea-y,sea-sill.y-wet*vertical*.54f);
  if(head<=.0001f)continue;
  // A narrow fracture sheds a broken stream whose reach varies with head.
  if(seam)inward.y-=.09f+.16f*jitter;
  V velocity=inward*(__builtin_sqrtf(19.62f*head)*(seam?.58f+.14f*jitter:.78f+.19f*jitter));
  auto inside=[&](V p){
   V q=f.from(p);
   return q.x>=bay.lo.x&&q.x<=bay.hi.x&&q.y>=bay.lo.y&&q.y<=bay.hi.y&&q.z>=bay.lo.z&&q.z<=bay.hi.z;
  };
  V impact=origin;
  if(origin.y>y){
   float time=(velocity.y+__builtin_sqrtf(velocity.y*velocity.y+19.62f*(origin.y-y)))/9.81f;
   // Stop the sheet when it reaches plating or a neighbouring compartment.
   for(int j=1;j<=16;j++){
    float t=time*j/16;
    if(!inside(origin+velocity*t-V{0,4.905f*t*t,0})){time=t;break;}
   }
   V flow=model.f*velocity.x+model.r*velocity.z+V{0,velocity.y,0};
   Render::GPU::stream(world(model,origin),flow,time,width,
     model.p.y+mn(sea,sill.y+wet*vertical),model.p.y+mx(y,sill.y),seam?hole.width:0);
   // Advect droplets along separate arcs. Their velocity sets the
   // streak length, and the outer mist fans out as it falls.
   int n=wall>=0&&wall<7?5:9+int(mn(19,time*16+width*9));
   impact=origin+velocity*time-V{0,4.905f*time*time,0};
   V crossFlow=norm(V{-inward.z,0,inward.x});
   for(int j=0;j<n;j++){
    int id=seed*47+k*103+j*7;
    float u=wrap((clockTime/mx(.08f,time))*(.83f+.28f*random01(id))+(j+.5f)/n,1);
    float t=u*time,fan=(random01(id+1)-.5f)*width;
    V v=velocity*(.88f+.23f*random01(id+2));
    V centre=origin+v*t-V{0,4.905f*t*t,0}+crossFlow*(fan*(1+u*.79f));
    if(!inside(centre)||centre.y<y||centre.y>sea)continue;
    V delta=v-V{0,9.81f*t,0};
    float yaw=model.yaw+atan2f(-delta.z,delta.x);
    float pitch=atan2f(delta.y,__builtin_sqrtf(delta.x*delta.x+delta.z*delta.z));
    float size=clamp(width*(.009f+.027f*random01(id+4))*(1-.32f*u),.005f,.023f);
    U tint=j%5==0?0xe3f5efu:j%3==0?0xc5e3e4u:0x96c4c9u;
    emit({world(model,centre),{size+mn(.052f,.008f*len(delta)),size,size*1.28f},tint,7,yaw,pitch});
   }
  }
  // Once covered, a submerged jet only stirs a patch of bubbles.
  float reach=mn(.88f,width*.76f)*clamp(1+(origin.y-y)*.51f,.12f,1);
  for(int j=0;j<16;j++){
   float a=2.4f*j+jitter*6,u=wrap(clockTime*(1.4f+jitter)+j*.0625f,1);
   V p={impact.x+reach*u*cosf(a),y+.012f,impact.z+reach*u*sinf(a)};
   if(!inside(p))continue;
   float size=reach*(.19f-.15f*u);
   if(j%3==0)p.y+=reach*1.65f*u*(1-u);
   if(p.y>sea||!inside(p))continue;
   model.part(p.x,p.y,p.z,size*1.6f,mn(.081f,size),size,j%2?0xd6eae4:0x8bbcb9,7);
  }
 }
}
// Fine fissures on both faces grow out from the centre of the stressed
// web. Clip each mark against the actual cuts so it never bridges a hole.
static void fissures(const Damage& d,U type,Model model){
 if(parted(d)||!large(type))return;
 Frame f(d);
 for(int wall=0;wall<walls(type);wall++){
  float progress=d.crack[wall];if(progress<.025f)continue;
  bool centre=longitudinal(wall,type);
  auto mark=[&](V a,V b,float width){
   V p=(a+b)*.5f;
   for(U i=0;i<d.count;i++){
    V q=p-d.cuts[i].point();float r=d.cuts[i].radius();
    if((ab(q.x)<r&&ab(q.y)<.67f*r&&ab(q.z)<.79f*r)||
       (ab(q.x)<.69f*r&&ab(q.y)<r&&ab(q.z)<r))return;
   }
   V h={ab(a.x-b.x)*.5f+width,ab(a.y-b.y)*.5f+width,ab(a.z-b.z)*.5f+width};
   (centre?h.z:h.x)=.046f;
   emit({world(model,f.at(p)),h,0x08151a1du,4u|(U(int(f.roll*8192))<<16),model.yaw,f.trim});
  };
  float radius=mn(3.25f,progress*3.25f),gauge=.009f+mn(1,progress)*.012f;
  for(int side=-1;side<=1;side+=2){
   V last=fault(type,wall,3);
   for(int k=1;k<=52&&k<=radius*16;k++){
    float t=3+side*k/16.f;
    V p=fault(type,wall,t);
    if(k%16)p.y+=.036f*(random01(wall*113+k)-.5f);
    mark(last,p,gauge);last=p;
    if(k%16==9){
     V q=p;
     for(int j=1;j<=11;j++){
      V a=q;
      (centre?q.x:q.z)+=side*(.014f+.016f*random01(j+k));
      q.y+=(k&16?-.029f:.031f)+.027f*(random01(k*17+j)-.5f);
      mark(a,q,gauge*(1-.055f*j));
     }
    }
   }
  }
 }
}
// Runoff follows gravity from the actual cut to the receiving surface.
// Stop at the first wall on a listing deck, even if the pool is lower.
static void runoff(Model model,const Frame& f,V lip,float width,float rate,Room target,float pool){
 V start=f.at(lip);
 if(start.y<=pool+.015f||rate<.001f)return;
 float speed=clamp(rate/mx(.03f,width*width),.4f,4.2f);
 float duration=(__builtin_sqrtf(speed*speed+19.62f*(start.y-pool))-speed)/9.81f;
 V velocity={0,-speed,0};
 for(int i=1;i<=24;i++){
  float t=duration*i/24;
  V p=f.from(start+velocity*t-V{0,4.905f*t*t,0});
  if(p.x<target.lo.x||p.x>target.hi.x||p.z<target.lo.z||p.z>target.hi.z||p.y<target.lo.y){
   duration=t;break;
  }
 }
 float breadth=mn(width,__builtin_sqrtf(rate)*.61f);
 V flow=model.f*velocity.x+model.r*velocity.z+V{0,velocity.y,0};
 V source=world(model,start);
 Render::GPU::stream(source,flow,duration,breadth,source.y,source.y,0);
}
static void accommodation(const Damage& d,int v,Model model,float d2,const Cabin::Water& water,float sea){
 auto& layout=Cabin::plan(v);
 auto pieces=[&](Room room,auto emitRoom){
  for(int half=0;half<=(parted(d)?1:0);half++){
   Room r=room;
   if(parted(d)){
    if(half)r.lo.x=mx(r.lo.x,d.seam);else r.hi.x=mn(r.hi.x,d.seam);
   }
   if(r.hi.x-r.lo.x>.1f)emitRoom(r,Frame(d,(r.lo.x+r.hi.x)*.5f));
  }
 };
 for(int i=0;i<layout.levels;i++)pieces(layout.storeys[i],[&](Room r,const Frame& f){
  auto g=r.sounding(f);
  if(ab(g.mid-sea)<=g.span()+.4f)poolSurface(model,f,r,sea,d2,v,false,true);
 });
 for(int i=0;i<layout.count;i++){
  pieces(layout.rooms[i],[&](Room r,const Frame& f){
   float fill=Cabin::fraction(water,d,layout,i,(r.lo.x+r.hi.x)*.5f);
   if(fill<=.000001f||(MarineKit::own(v)&&fill>=.9999f))return;
   if(MarineKit::own(v)){V to=world(model,f.at((r.lo+r.hi)*.5f))-camera.eye;float reach=len(r.hi-r.lo)*.5f+58;if(dot(to,to)>reach*reach)return;}
   poolSurface(model,f,r,r.level(f,fill),d2,v,true,true);
  });
 }
 if(d2>145*145)return;
 if(MarineKit::own(v)){
  auto* k=ShipWater::workFor(water,false);if(!k||k->vessel!=v||k->cuts!=d.count)return;
  int left=30;
  for(int n=0;n<k->links&&left;n++){
   auto& l=k->link[n];float rate=ab(l.rate);if(rate<.012f)continue;
   int from=l.rate>0?l.a:l.b,to=l.rate>0?l.b:l.a;if(to<0)continue;
   Frame f(d,l.hole.sill.x);V away=world(model,f.at(l.hole.sill))-camera.eye;if(dot(away,away)>42*42)continue;
   float high=from<0?sea:k->node[from].level,low=k->node[to].level;if(high-low<.05f)continue;
   Room r=to>=ShipWater::holdNode?MarineGeometry::profile(v).hold[to-ShipWater::holdNode].bounds:Cabin::section(d,layout.rooms[to%Cabin::limit],l.hole.sill.x);
   if(l.flat)runoff(model,f,l.hole.sill,l.hole.width,rate,r,low);
   else{Breach hole=l.hole;if(l.door>=0&&!Cabin::passage(v,l.door)){if(!water.latch[l.door])hole.width=.03f;else hole.width*=Cabin::travel(water.latch[l.door]);}inlet(model,f,hole,high,low,r,rate,119+n*73,7);}
   --left;
  }
  return;
 }
 Cabin::Levels level(layout,water,d);
 int budget=d2<60*60?28:12;
 Cabin::drains(layout,d,water,level,[&](int,int b,V lip,float width,float rate){
  if(!budget)return;
  runoff(model,Frame(d,lip.x),lip,width,rate,Cabin::section(d,layout.rooms[b],lip.x),level.at(b,lip.x));
  --budget;
 });
 Cabin::openings(layout,d,v,water,[&](const Cabin::Port& p){
  if(!budget)return;
  int i=p.room,j=p.other;
  float x=p.aperture.sill.x;
  float a=level.at(i,x),b=j<0?sea:level.at(j,x);
  if(b<a&&j>=0){int k=i;i=j;j=k;float h=a;a=b;b=h;}
  if(b<=a||Cabin::fraction(water,d,layout,i,x)>.9999f||(j>=0&&!Cabin::fraction(water,d,layout,j,x)))return;
  Frame f(d,p.aperture.sill.x);
  float rate=discharge(p.aperture,f,b,a);
  if(rate<.004f)return;
  inlet(model,f,p.aperture,b,a,Cabin::section(d,layout.rooms[i],x),rate,119+i*73,7);--budget;
 });
}
// Ships drawn in Studio hold far more than the others. Leave out whatever is
// off screen, too small to see from here, or indoors and out of sight.
static void drawOwn(const Damage& d,int vessel,Model model,float sea,bool lit,const Frame* frame,const U* roll){
 auto& s=MarineKit::design(vessel);bool broken=parted(d);
 // Where the eye is, measured in the ship.
 V delta=camera.eye-model.p,at={dot(model.f,delta),delta.y,dot(model.r,delta)};
 V eye[2]={frame[0].from(at),frame[1].from(at)};
 auto show=[&](const Piece& p,V away){
  float far=dot(away,away),size=mx(p.h.x,mx(p.h.y,p.h.z));
  if(size*size<far*1.6e-6f||(p.inside&&far>58*58&&size<3.f))return;
  int j=broken&&p.p.x>=d.seam;V centre=frame[j].at(p.p);
  if(far>170*170&&centre.y+p.h.x+p.h.y+p.h.z<sea-1)return;
  U mat=p.mat,rgb=p.rgb;
  if(!lit&&(mat&0xffffu)==32775u){mat=5;rgb=((rgb&0xfefefeu)>>1)&0x7f7f7fu;}
  if(mat>>28){Passage::Rivercraft::shaped(Piece{p.p,p.h,rgb,mat},world(model,centre),model.yaw,frame[j]);return;}
  emit({world(model,centre),p.h,rgb|0x08000000u,mat|roll[j],model.yaw,frame[j].trim});
 };
 if(d.count){
  auto& m=skin(d,vessel);
  for(int k=0;k<m.blocks;k++){
   auto& c=m.block[k];V mid=(c.lo+c.hi)*.5f,half=(c.hi-c.lo)*.5f;
   if(!broken){V to=world(model,frame[0].at(mid))-camera.eye;if(!inView(to,len(half),dot(to,to)))continue;}
   for(int i=k*Skin::run;i<m.n&&i<(k+1)*Skin::run;i++){auto& p=m.part[i];show(p,p.p-eye[broken&&p.p.x>=d.seam]);}
  }
  return;
 }
 for(U i=0;i<s.head->chunks;i++){
  auto& c=s.chunks[i];V mid=(c.lo+c.hi)*.5f,half=(c.hi-c.lo)*.5f,off=mid-eye[0];
  V gap={mx(0,ab(off.x)-half.x),mx(0,ab(off.y)-half.y),mx(0,ab(off.z)-half.z)};
  if(c.inside&&dot(gap,gap)>58*58)continue;
  V to=world(model,frame[0].at(mid))-camera.eye;if(!inView(to,len(half),dot(to,to)))continue;
  for(U j=c.first;j<c.first+c.count;j++){auto& q=s.plates[j];show(piece(q),q.p-eye[0]);}
 }
}
static void draw(const Damage& d,int vessel,Model model,float d2,float speed,bool wreck=false,const Cabin::Water* cabins=nullptr){
 if(sunk(d)&&!wreck)return;
 Frame frame[]={Frame(d,-100),Frame(d,100)};U type=MarineKit::craft(vessel).type;
 float half=MarineKit::length[type],beam=MarineKit::beam[type],t=clockTime;
 bool broken=parted(d);
 float sea=seaLevel()-model.p.y;
 float detail=d2>1600*1600?1.25f:d2>800*800?.78f:d2>450*450?.31f:0;
 bool lit=power(d,type)>.05f;
 U roll[]={U(int(frame[0].roll*8192))<<16,U(int(frame[1].roll*8192))<<16};
 if(MarineKit::own(vessel))drawOwn(d,vessel,model,sea,lit,frame,roll);
 else each(d,vessel,[&](const Piece& p){
  if(detail&&mx(p.h.x,mx(p.h.y,p.h.z))<detail)return;
  int j=broken&&p.p.x>=d.seam;
  V centre=frame[j].at(p.p);
  if(d2>170*170&&centre.y+p.h.x+p.h.y+p.h.z<sea-1)return;
  U mat=p.rgb==0xffefc9&&lit?lamp:p.mat;
  if(p.mat>>28){Passage::Rivercraft::shaped(p,world(model,centre),model.yaw,frame[j]);return;}
  emit({world(model,centre),p.h,p.rgb|0x08000000u,mat|roll[j],model.yaw,frame[j].trim});
 });
 if(cabins)Cabin::panels(*cabins,vessel,[&](int id,V p,V h,bool end,int sign){
  int j=broken&&p.x>=d.seam;
  auto leaf=[&](V q,V half,U colour,U mat){
   emit({world(model,frame[j].at(q)),half,colour|0x08000000u,mat|roll[j],model.yaw,frame[j].trim});
  };
  if(MarineKit::own(vessel)){
   V eye=world(model,frame[j].at(p))-camera.eye;if(dot(eye,eye)>70*70)return;
   auto& s=MarineKit::design(vessel);U look=(id<Cabin::leafIds?s.doors[id].style:s.leaves[id-Cabin::leafIds].style)&255;
   constexpr struct {U rgb,mat,trim;} looks[]={{0x9a6a42,6,0xc9ced0},{0x8fb7bf,5,0xc9b27a},{0xdadcd4,4,0xd2a23a},{0xe9e6da,6,0xaeb6b8},{0xc6a765,4,0xf0dfae},{0x7c3b2c,6,0xd9b46a}};
   auto& k=looks[look<6?look:0];leaf(p,h,k.rgb,k.mat);float w=end?h.z:h.x,thick=(end?h.x:h.z)+.006f;if(w<.08f)return;
   auto bar=[&](float along,float up,float half,float tall,U rgb,U mat){leaf(p+V{end?0:along,up,end?along:0},end?V{thick,tall,half}:V{half,tall,thick},rgb,mat);};
   if(look==1||look==4){bar(0,h.y-.05f,w,.05f,k.trim,4);bar(0,-h.y+.07f,w,.07f,k.trim,4);bar(-sign*(w-.05f),0,.045f,h.y,k.trim,4);bar(sign*(w-.05f),0,.045f,h.y,k.trim,4);}
   else if(look==2){for(int n=-1;n<=1;n+=2){bar(n*(w-.08f),.55f,.05f,.1f,k.trim,4);bar(n*(w-.08f),-.55f,.05f,.1f,k.trim,4);}bar(0,.1f,mn(.17f,w*.5f),.03f,k.trim,4);bar(0,.1f,.03f,.17f,k.trim,4);}
   else {bar(-sign*(w-.09f),-.12f,.05f,.02f,k.trim,4);bar(-sign*(w-.09f),.02f,.04f,.06f,0x23282c,4);if(id>=Cabin::leafIds)bar(0,.52f,.075f,.045f,k.trim,4);}
   return;
  }
  bool modern=vessel==MarineKit::first,classic=vessel==MarineKit::first+3;
  leaf(p,h,modern?0x20324a:classic?0x623620:type==7?0x456068:0x673923,6);
  float w=end?h.z:h.x;
  if(w<.08f||d2>180*180)return;
  auto inset=[&](float y,float height,float depth,float margin,U paint,U mat){
   if(w>margin)leaf(p+V{0,y,0},end?V{depth,height,w-margin}:V{w-margin,height,depth},paint,mat);
  };
  if(modern||classic){
   U metal=modern?0xb9cbcf:0xd4ad62;
   inset(.36f,.577f,.052f,.037f,metal,4);
   inset(.36f,.535f,.056f,.073f,modern?0x527e87:0x975832,modern?5:6);
   inset(-.61f,.31f,.052f,.046f,modern?0xf2eee1:0x85452b,6);
   inset(-1.04f,.071f,.056f,.012f,metal,4);
  }else inset(.39f,.42f,.054f,.048f,0xab7748,6);
  float a=-sign*(w-.06f);
  leaf(p+V{end?0:a,-.1f,end?a:0},end?V{.079f,.108f,.024f}:V{.024f,.108f,.079f},0xd4ad62,4);
 });
 if(d2>790*790)return;
 if(d.count&&d2<140*140)fissures(d,type,model);
 model.pitch=0;model.damage=nullptr;
 if(cabins&&d.count&&vessel>=MarineKit::first&&d2<230*230)
  accommodation(d,vessel,model,d2,*cabins,sea);
 if(d2<230*230)basins(d,vessel,model,d2);
 if((d.count||large(type)||customHull(type))&&d2<230*230){
  // Keep the sea out of neighbouring dry spaces while the first fills.
  // The physical pressure and visible inlet use the same local level.
  float y[mostCells];
  for(int i=0;i<bays(type);i++){
   Room r=room(d,type,i);
   y[i]=large(type)&&d.water[i]>0?MarineGeometry::level(MarineGeometry::profile(vessel).hold[i],Frame(d,(r.lo.x+r.hi.x)*.5f),d.water[i]):r.level(frame[0],d.water[i]);
   for(int k=0;k<=(broken?1:0);k++){
    Room clip=visibleRoom(d,vessel,i);
    if(broken){
     if(k)clip.lo.x=mx(clip.lo.x,d.seam);else clip.hi.x=mn(clip.hi.x,d.seam);
     if(clip.hi.x<=clip.lo.x+.01f)continue;
    }
    float x=(clip.lo.x+clip.hi.x)*.5f;
    float level=large(type)?y[i]:Cabin::section(d,r,x).level(frame[k],d.water[i]);
    poolSurface(model,frame[k],clip,level,d2,vessel,d.water[i]>.00001f);
   }
  }
  if(d.count&&d2<165*165){
   auto& s=skin(d,vessel);
   int budget=24;
   // A drawn ship shows these from the true rate of flow in `accommodation`.
   if(!broken&&cabins&&large(type)&&!drawn(type))for(int i=0;i<6+s.hatches&&budget>16;i++){
    Breach h=i<6?Breach{stairHatch(vessel,i),1.6f,stairWidth(vessel,i),i}:s.hatch[i-6];int k=h.cell;
    if(d.water[k]>=1)continue;
    float head=Cabin::level(*cabins,d,vessel,h.sill,sea)-mx(y[k],frame[0].at(h.sill).y);
    if(head<=.001f)continue;
    float rate=.60f*h.width*mn(h.height,head)*__builtin_sqrtf(19.62f*head);
    runoff(model,frame[0],h.sill,h.width,rate,visibleRoom(d,vessel,k),y[k]);--budget;
   }
   // Show the same head-driven jets at a breached internal wall, directed
   // into the lower pool. No flow through an intact or dry partition.
   if(!broken&&!drawn(type))for(int i=s.paths-1;i>=0&&budget>4;i--){
    auto& port=s.path[i];
    int a=firstBay(port.wall,type),b=nextBay(port.wall,type);
    if(y[b]>y[a]){int tmp=a;a=b;b=tmp;}
    if(!d.water[a]||d.water[b]>=1)continue;
    float rate=discharge(port.hole,frame[0],y[a],y[b]);
    if(rate<=.0001f)continue;
    inlet(model,frame[0],port.hole,y[a],y[b],visibleRoom(d,vessel,b),rate,i*71+31,port.wall);--budget;
   }
   for(int i=s.leaks-1;i>=0&&budget;i--){
    auto& hole=s.leak[i];
    int cell=hole.cell;
    if(d.water[cell]>=1)continue;
    auto& f=frame[broken&&hole.sill.x>=d.seam];
    float level=y[cell];
    float rate=discharge(hole,f,sea,level);
    if(rate<=.0001f)continue;
    inlet(model,f,hole,sea,level,Cabin::section(d,visibleRoom(d,vessel,cell),hole.sill.x),rate,i*71+cell*17);--budget;
   }
  }
 }
 if(d.count)flotsam(d,vessel,model,cabins);
 if(wreck)return;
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
 float run=broken?0:clamp(ab(speed)*.135f,0,1)*(1-flood(d,type));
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
 auto& s=skin(d,vessel);
 // An eddy at each wet breach, followed by a broader patch of aerated
 // water where the deck edge submerges. Keep it on the sea plane.
 auto foam=[&](V q,float radius,int seed,int count){
  for(int i=0;i<count;i++){
   float u=wrap(t*.74f+random01(seed+17*i),1);
   float a=i*2.39996f+seed+u*.72f,r=radius*(.23f+.76f*u);
   float w=(1-u)*mn(.49f,.095f+radius*.13f);
   V pos={q.x+r*cosf(a),sea+.102f+.14f*u*(1-u),q.z+r*sinf(a)};
   V p=local(d,pos);
   if(inBilge(d,vessel,p)||(cabins&&vessel>=MarineKit::first&&Cabin::plan(vessel).find(p)>=0))continue;
   model.part(pos.x,pos.y-sea-.055f,pos.z,w*2,.025f,w,
              i%3?0xc5dfd9:0x88b2b4);
  }
 };
 int budget=d2<180*180?12:4;
 for(int i=s.leaks-1;i>=0&&budget;i--){
  auto& hole=s.leak[i];auto& f=frame[broken&&hole.sill.x>=d.seam];
  V q=f.at(hole.sill);
  float head=sea-q.y;
  if(head<=0||head>hole.height*f.a*f.c+1.45f)continue;
  int cell=hole.cell;
  float level=room(d,type,cell).level(f,d.water[cell]);
  if(d.water[cell]>=1||discharge(hole,f,sea,level)<=.0001f)continue;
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
// Give each ship drawn in Studio its place in the tables the built-in hulls
// use: its size, weight, engine, holds and outline.
static void outfit(){
 namespace K=MarineKit;using K::Own::firstType;
 for(int k=0;k<K::Own::count;k++){
  auto& d=K::Own::designs[k];auto& h=*d.head;const int t=firstType+k;
  K::length[t]=h.half;K::beam[t]=h.beam;K::height[t]=h.height;K::mass[t]=h.bob;deck[t]=authoredDeck[t]=h.deck;
  holds[t]={h.hold[0],h.hold[1],h.hold[2],h.hold[3],h.hold[4],h.hold[5]};volume[t]=h.volume;
  Helm::hulls[t]={h.spec[0],h.spec[1],h.spec[2],h.spec[3],h.spec[4],h.spec[5],h.spec[6]};
  auto* parts=K::outline[k]=(Passage::Part*)alloc((h.solids+1)*sizeof(Passage::Part));
  for(U i=0;i<h.solids;i++)parts[i]={d.solids[i].p,d.solids[i].h*2,0xffffff,4};
  K::ocean[K::stock+k]={0,U(t),0,h.solids};
  logline("SHIP DESIGN %d %s pieces=%d rooms=%d doors=%d cabins=%d length=%.0f",k,h.name,int(h.plates),int(h.rooms),int(h.doors),int(h.leaves),h.half*2);
 }
}
} // namespace Hull
