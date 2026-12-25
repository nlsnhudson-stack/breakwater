// A map drawn in Studio. It stands alone: no London, Kingshaven or Skipton.
// The file holds each different building once, however many times it is used.
// A place on the map is a building number, a position, a quarter turn and an
// owner number. The turn is kept in the top two bits of the owner.
namespace World {
struct Head {
 U magic,version,rows,parts,places,lanes,points,parked,walks,junctions,doors,pairs;
 V start;float yaw;U traffic,owners;char name[32];
};
struct Part {U rows,doors,pairs,owners,offset;};
struct Place {U part;V p;U owner;};
struct Lane {U first,count;float length,speed;int junction,index;U conflicts;int next[3];};
struct Parked {V p,f;U design,rgb;};
struct Walk {V a,b;};
// Water: squares holding their depth in quarter metres, nought on dry land.
struct Water {float x0,z0,cell;U w,h,bytes,ships,routes,points;};
struct Ship {U kind;int route;float offset,speed,x,z,dx,dz;};
struct Route {U first,count;float length;};
// An airport: where its runway lies (west to east), the round trips its jets
// fly, and the planes left standing for anyone to take.
struct Air {U keys,jets,stands;float period,hold,x,z,half;};
struct Jet {U model,first,count;float start;};
struct Key {float t;V p,v;};
struct Stand {U model;V p;float yaw;};
// Railways: lines, where their trains stop, and the trains. `side` is 1 when the
// platform is on the right of the way the line is drawn.
struct Rails {U lines,points,stops,trains;};
struct RailLine {U first,count;float length;U closed,stop,stops;};
struct Stop {float s;int side;char name[24];};
struct Train {U line,kind,cars;float start,speed;};
// Traffic lights: where one stands, the object it is, its junction and which of
// the two turns there it shows.
struct Signal {V p;U turn,owner,junction,group;};
static U signalCount;static const Signal* signals;
// Ships drawn in Studio, each a block of data the fleet reads (own_ships.inc).
static U yardCount;static const B* yards[8];static U yardBytes[8];
// Where people belong: at tills, desks, tables, stalls and machines.
struct Post {short x,y,z;B dir,pose,wear,chance;};static_assert(sizeof(Post)==10);
static const Post* posts;static const U* postFrom;static U postCount;
static Rails rails;static const RailLine* railLines;static const V* railPoints;static const Stop* stops;static const Train* trains;
static Air air;static const Jet* jets;static const Key* keys;static const Stand* stands;
static Water water;static const B* depths;static const Ship* ships;static const Route* routes;static const V* courses;
static_assert(sizeof(Head)==104&&sizeof(Lane)==40&&sizeof(Parked)==32);
constexpr U magic=0x31575742u,most=100000000u;
static V turned(V p,U n){for(U i=0;i<n;i++)p={p.z,p.y,-p.x};return p;}
static B* data;static U size;
// The middle of the town and how far it reaches from there.
static V middle;static float reach;
static Head head;
static const Part* parts;static const Place* places;static const Lane* lanes;static const V* points;
static const Parked* parked;static const Walk* walks;
static void span(int,float&,float&);
// How deep the water is here. The edge of the map carries on for ever.
static float depthAt(V p){
 if(!wet)return 0;p=p-streetOrigin;
 const int i=int(clamp((p.x-water.x0)/water.cell,0,float(water.w-1))),j=int(clamp((p.z-water.z0)/water.cell,0,float(water.h-1)));
 return depths[U(j)*water.w+U(i)]*.25f;
}
// How much of something this tall is under water, from its lowest point up.
static float under(V low,float tall){return !wet||low.y>-4.f||depthAt(low)<=0?0.f:clamp((-4.f-low.y)/tall,0,1);}
// Where the open sea begins, for its colour. Rivers above it stay brown.
static float coast=1e9f;
// The deepest water on this map, below town level.
static float lowest=-13.1f;
static float bed(){return lowest;}
// An owner number, then eleven bits for the coat it wears, then its turn.
constexpr U ownerBits=0x7ffffu;static_assert(OWNER_MAX<=int(ownerBits)+1);
static int ownerAt(U i){return int(places[i].owner&ownerBits);}
static void open(){
 H f=openf("map.bwworld");if(!valid(f))fail("map.bwworld missing");
 size=GetFileSize(f,nullptr);
 if(size<sizeof(Head)||size>1500000000u)fail("Map size");
 data=make<B>(size);if(!get(f,data,size))fail("Read map");closef(f);
 head=*(const Head*)data;
 if(head.magic!=magic||((head.version<3||head.version>7))||!head.rows||head.rows>most||!head.places||head.places>600000||head.parts>head.places||
    head.lanes>100000||head.points>10000000||head.parked>60000||head.walks>200000)fail("Map header");
 head.name[31]=0;memcpy(worldName,head.name,32);worldHash=2166136261u;
 for(U i=0;i+4<=size;i+=4)worldHash=(worldHash^*(const U*)(data+i))*16777619u;
 const B* at=data+sizeof(Head);
 auto take=[&](U n,U each){const B* p=at;at+=Q(n)*each;if(at>data+size)fail("Map tables");return p;};
 parts=(const Part*)take(head.parts,sizeof(Part));places=(const Place*)take(head.places,sizeof(Place));
 lanes=(const Lane*)take(head.lanes,sizeof(Lane));points=(const V*)take(head.points,sizeof(V));
 parked=(const Parked*)take(head.parked,sizeof(Parked));walks=(const Walk*)take(head.walks,sizeof(Walk));
 water=*(const Water*)take(1,sizeof(Water));wet=water.w&&water.h;
 if(water.w>4096||water.h>4096||water.bytes!=((water.w*water.h+3)&~3u)||water.ships>60||water.routes>60||water.points>200000||(wet&&!(water.cell>=1&&water.cell<=64)))fail("Map water");
 depths=take(water.bytes,1);{B most=0;for(U i=0;i<water.bytes;i++)most=mx(most,depths[i]);lowest=mn(-13.1f,-4.1f-most*.25f);}
 // The first row, from the south, that is not almost all water.
 if(wet){int j=int(water.h)-1;for(;j>0;j--){U n=0;for(U i=0;i<water.w;i++)n+=depths[U(j)*water.w+i]>0;if(n*10<water.w*7)break;}coast=j<int(water.h)-1?water.z0+(j+1)*water.cell:1e9f;}ships=(const Ship*)take(water.ships,sizeof(Ship));routes=(const Route*)take(water.routes,sizeof(Route));courses=(const V*)take(water.points,sizeof(V));
 air={};
 if(head.version>3){
  air=*(const Air*)take(1,sizeof(Air));
  if(air.jets>4||air.stands>12||air.keys>4000||(air.jets&&!(air.period>280&&air.period<1500&&air.hold>280&&air.hold<air.period&&air.half>200&&air.half<2500)))fail("Map airport");
  jets=(const Jet*)take(air.jets,sizeof(Jet));keys=(const Key*)take(air.keys,sizeof(Key));stands=(const Stand*)take(air.stands,sizeof(Stand));
  for(U i=0;i<air.jets;i++){
   auto& j=jets[i];if(j.model>7||j.count<8||Q(j.first)+j.count>air.keys||!(j.start>=0&&j.start<air.period)||keys[j.first].t!=0||ab(keys[j.first+j.count-1].t-air.period)>.01f)fail("Map flight");
   for(U k=1;k<j.count;k++)if(!(keys[j.first+k].t>keys[j.first+k-1].t))fail("Map flight");
  }
  for(U i=0;i<air.stands;i++)if(stands[i].model>7)fail("Map aircraft stand");
 }
 rails={};
 if(head.version>4){
  rails=*(const Rails*)take(1,sizeof(Rails));if(rails.lines>16||rails.trains>16||rails.stops>200||rails.points>200000)fail("Map railway");
  railLines=(const RailLine*)take(rails.lines,sizeof(RailLine));railPoints=(const V*)take(rails.points,sizeof(V));stops=(const Stop*)take(rails.stops,sizeof(Stop));trains=(const Train*)take(rails.trains,sizeof(Train));
  for(U i=0;i<rails.lines;i++){auto& l=railLines[i];if(l.count<3||Q(l.first)+l.count>rails.points||!(l.length>60)||!l.stops||Q(l.stop)+l.stops>rails.stops)fail("Map railway line");}
  for(U i=0;i<rails.stops;i++)if((stops[i].side!=1&&stops[i].side!=-1)||stops[i].name[23]||!(stops[i].s>=0))fail("Map railway stop");
  for(U i=0;i<rails.trains;i++){auto& t=trains[i];if(t.line>=rails.lines||t.kind>2||t.cars<1||t.cars>8||!(t.speed>1&&t.speed<60)||!(t.start>=0))fail("Map train");}
 }
 signalCount=0;
 if(head.version>5){
  signalCount=*(const U*)take(1,4);if(signalCount>4000)fail("Map traffic lights");signals=(const Signal*)take(signalCount,sizeof(Signal));
  for(U i=0;i<signalCount;i++)if(signals[i].turn>3||signals[i].group>1||signals[i].junction>=head.junctions||signals[i].owner>=U(OWNER_MAX))fail("Map traffic light");
 }
 yardCount=0;
 if(head.version>6){
  yardCount=*(const U*)take(1,4);if(yardCount>8)fail("Map ship designs");
  for(U i=0;i<yardCount;i++){yardBytes[i]=*(const U*)take(1,4);if(yardBytes[i]&3)fail("Map ship design");yards[i]=take(yardBytes[i],1);}
 }
 for(U i=0;i<water.ships;i++)if(ships[i].kind>=10+yardCount||ships[i].route>=int(water.routes))fail("Map ship");
 for(U i=0;i<water.routes;i++)if(routes[i].count<3||Q(routes[i].first)+routes[i].count>water.points||!(routes[i].length>1))fail("Map ship route");
 for(U i=0;i<head.parts;i++){
  auto& p=parts[i];Q end=Q(p.offset)+Q(p.rows)*44+Q(p.doors)*32+Q(p.pairs)*8;
  if((p.offset&3)||p.offset<U(at-data)||end>size||!p.rows)fail("Map building");
 }
 if(size>12&&*(const U*)(data+size-12)==0x54534f50u){
  const U n=*(const U*)(data+size-8),at=*(const U*)(data+size-4),table=size-12-4*(head.parts+1);if(at>table||Q(n)*sizeof(Post)>table-at)fail("Map people");
  posts=(const Post*)(data+at);postFrom=(const U*)(data+table);postCount=n;for(U i=0;i<head.parts;i++)if(postFrom[i]>postFrom[i+1])fail("Map people");if(postFrom[head.parts]!=n)fail("Map people");
 }
 U rows=0,doors=0,pairs=0;V low=head.start,high=head.start;
 for(U i=0;i<head.places;i++){
  auto& a=places[i];if(a.part>=head.parts)fail("Map place");
  low={mn(low.x,a.p.x),0,mn(low.z,a.p.z)};high={mx(high.x,a.p.x),0,mx(high.z,a.p.z)};
  auto& p=parts[a.part];rows+=p.rows;doors+=p.doors;pairs+=p.pairs;
  U owner=a.owner&ownerBits;if(p.owners&&(owner<63000||owner+p.owners>U(OWNER_MAX)))fail("Map owner");
 }
 middle=(low+high)*.5f;reach=mx(high.x-low.x,high.z-low.z)*.5f+40;
 if(rows!=head.rows||doors!=head.doors||pairs!=head.pairs)fail("Map totals");
 for(U i=0;i<head.lanes;i++){
  auto& l=lanes[i];
  if(l.count<2||Q(l.first)+l.count>head.points||!(l.length>.1f&&l.length<20000)||l.index>255||l.junction>=int(head.junctions))fail("Map lane");
  for(int n:l.next)if(n>=int(head.lanes))fail("Map lane link");
 }
}
// Lay out the town. Each different building is turned to face each way it is
// used, once. Every copy after that is only a place to stand.
constexpr int blank=64,indoorBit=0x40000000,itemBits=0x07ffffff;
struct Turned {const Box* src;const U* roof;float low,high;};
static Turned* turnedParts; // four for each building
static void span(int i,float& low,float& high){
 if(!i){low=high=0;return;}
 auto& a=places[i-1];auto& t=turnedParts[4*a.part+(a.owner>>30)];const float z=Copies::list[i].move.z;low=t.low+z;high=t.high+z;
}
static U taper(int row){const auto& c=Copies::of(row);const U q=c.roof?c.roof[row-c.first]:0;return !c.add&&q>>31?0:q;}
// Ground can stand at any angle. Its word holds a heading and a gradient. A
// smooth kerb is only for show, and what you stand on is drawn by something
// else: bit 30 marks a block nobody sees, bit 29 one nobody can touch.
constexpr U Posed=0x80000000u,Unseen=0x40000000u,Untouched=0x20000000u;
static U poseOf(const Copies::Copy& c,int k){const U q=!c.add&&c.roof?c.roof[k]:0;return q>>31?q:0;}
static U pose(int row){const auto& c=Copies::of(row);return poseOf(c,row-c.first);}
// The top of a sheet of land at one spot on it: sheets are tilted to the hill.
static float topAt(int row,float x,float z){
 const auto b=boxes[row];const float top=b.p.y+.5f*b.s.y;const U q=pose(row);if(!(q>>31)||(q&16383u))return top;
 const float t=float(int(((q>>14)&32767u)<<17)>>17)*(1.f/8192.f),lean=b.rgb&0x08000000u?float(int(b.flags)>>16)*(1.f/8192.f):0.f;
 return top+clamp(x-b.p.x,-.5f*b.s.x,.5f*b.s.x)*(sinf(t)/cosf(t))-clamp(z-b.p.z,-.5f*b.s.z,.5f*b.s.z)*(sinf(lean)/cosf(lean));
}
static float yawOf(U q){return float(q&16383u)*(6.2831853f/16384.f);}
static float tiltOf(U q){return float(int(((q>>14)&32767u)<<17)>>17)*(1.f/8192.f);}
// How far a turned block reaches from its middle along x, y and z.
static V poseReach(const Box& b,U q){
 const V h=b.s*.5f;const float y=yawOf(q),t=tiltOf(q),cy=ab(cosf(y)),sy=ab(sinf(y)),ct=ab(cosf(t)),st=ab(sinf(t)),lean=b.rgb&0x08000000u?ab(float(int(b.flags)>>16))*(1.f/8192.f):0;
 const float z=h.z+lean*h.y,up=h.y+lean*h.z;return {cy*(ct*h.x+st*up)+sy*z,st*h.x+ct*up,sy*(ct*h.x+st*up)+cy*z};
}
static int item(int row){const auto& c=Copies::of(row);if(!c.key)return 0;int k=c.key[row-c.first]&itemBits;return k>0?k-1+c.first:0;}
// Out of sight from the street, unless through a window or a hole.
static bool indoors(int row){const auto& c=Copies::of(row);return c.key&&(c.key[row-c.first]&indoorBit);}
static const Turned& turnPart(U part,U turn){
 Turned& v=turnedParts[4*part+turn];if(v.src)return v;
 auto& t=parts[part];auto* src=(const Box*)(data+t.offset);auto* roof=(const U*)(src+t.rows);auto* key=(const int*)(roof+t.rows);
 Box* out=make<Box>(t.rows);U* caps=nullptr;v.low=1.e9f;v.high=-1.e9f;
 for(U k=0;k<t.rows;k++){
  Box& b=out[k];b=src[k];if(turn){b.p=turned(b.p,turn);if(turn&1){float w=b.s.x;b.s.x=b.s.z;b.s.z=w;}}
  if(!(b.s.x>0&&b.s.y>0&&b.s.z>0))fail("Map block");
  if((b.group>=100)!=(t.owners!=0)||(key[k]&itemBits)>int(t.rows))fail("Map block owner");
  if(U q=roof[k];q&&!t.owners&&q>>31){
   if(turn)fail("Map ground turned");
   if(!caps)caps=make<U>(t.rows);caps[k]=q;const V h=poseReach(b,q);v.low=mn(v.low,b.p.z-h.z);v.high=mx(v.high,b.p.z+h.z);
  }else if(q){if(!caps)caps=make<U>(t.rows);caps[k]=turn&1?(q&65535)|((q>>24)<<16)|((q&0xff0000)<<8):q;}
  v.low=mn(v.low,b.p.z-.5f*b.s.z);v.high=mx(v.high,b.p.z+.5f*b.s.z);
 }
 v.roof=caps;v.src=out;return v;
}
static void expand(int first){
 Doors::adopt(int(head.doors),int(head.pairs),first,int(head.rows));
 static Box empty[blank];for(auto& b:empty)b={{0,-900,0},{.01f,.01f,.01f},0,0,16384};
 turnedParts=make<Turned>(int(4*head.parts));
 Copies::n=int(head.places)+1;Copies::list=make<Copies::Copy>(Copies::n+1);
 Copies::list[0]={0,blank,0,empty,nullptr,nullptr,{},nullptr,0};
 int row=0,door=0,pair=0;U before=0;
 for(U i=0;i<head.places;i++){
  auto& a=places[i];auto& t=parts[a.part];V move=streetOrigin+a.p;const U turn=a.owner>>30,owner=a.owner&ownerBits;
  if(t.owners?owner<=before:before!=0)fail("Map order");
  if(t.owners)before=owner;
  auto& v=turnPart(a.part,turn);auto* key=(const int*)(data+t.offset+Q(t.rows)*40);
  Copies::list[i+1]={first+row,int(t.rows),t.owners?(owner-1)*100:0,v.src,v.roof,t.owners?key:nullptr,move,nullptr,(a.owner>>19)&2047u};
  auto* raw=(const B*)(key+t.rows);
  for(U k=0;k<t.doors;k++){
   auto& e=Doors::all[door+k];memcpy(&e,raw+32*k,32);
   e.hinge=turned(e.hinge,turn)+move;e.first+=pair;e.owner+=int(owner)-1;
  }
  auto* link=(const Doors::Pair*)(raw+32*t.doors);
  for(U k=0;k<t.pairs;k++){
   if(U(link[k].shut)>=t.rows||U(link[k].open)>=t.rows)fail("Map door");
   Doors::pairs[pair+k]={first+row+link[k].shut,first+row+link[k].open};
  }
  row+=t.rows;door+=t.doors;pair+=t.pairs;
 }
 const int total=first+row;Copies::hint=make<U>((total>>6)+2);
 for(int i=0;i<Copies::n;i++){const auto& c=Copies::list[i];for(int h=(c.first+63)>>6;h<<6<c.first+c.rows;h++)Copies::hint[h]=U(i);}
 Doors::finish();
 logline("WORLD name=%s rows=%u buildings=%u different=%u lanes=%u file=%u",head.name,head.rows,head.places,head.parts,head.lanes,size);
}
}
