// A map drawn in Studio. It stands alone.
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
  if(air.jets>10||air.stands>12||air.keys>4000||(air.jets&&!(air.period>280&&air.period<1500&&air.hold>280&&air.hold<air.period&&air.half>200&&air.half<2500)))fail("Map airport");
  jets=(const Jet*)take(air.jets,sizeof(Jet));keys=(const Key*)take(air.keys,sizeof(Key));stands=(const Stand*)take(air.stands,sizeof(Stand));
  for(U i=0;i<air.jets;i++){
   auto& j=jets[i];if((j.model&255u)>7||j.model>511||j.count<8||Q(j.first)+j.count>air.keys||!(j.start>=0&&j.start<air.period)||keys[j.first].t!=0||ab(keys[j.first+j.count-1].t-air.period)>.01f)fail("Map flight");
   for(U k=1;k<j.count;k++)if(!(keys[j.first+k].t>keys[j.first+k-1].t))fail("Map flight");
  }
  for(U i=0;i<air.stands;i++)if(stands[i].model>7)fail("Map aircraft stand");
 }
 rails={};
 if(head.version>4){
  rails=*(const Rails*)take(1,sizeof(Rails));if(rails.lines>16||rails.trains>24||rails.stops>200||rails.points>200000)fail("Map railway");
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
constexpr U Posed=0x80000000u;
static U poseOf(const Copies::Copy& c,int k){const U q=!c.add&&c.roof?c.roof[k]:0;return q>>31?q:0;}
static U pose(int row){const auto& c=Copies::of(row);return poseOf(c,row-c.first);}
// The top of a sheet of land at one spot on it: sheets are tilted to the hill.
static float topAt(int row,float x,float z){
 const auto b=boxes[row];const float top=b.p.y+.5f*b.s.y;const U q=pose(row);if(!(q>>31)||(q&16383u))return top;
 const float t=float(int(((q>>14)&32767u)<<17)>>17)*(1.f/8192.f),lean=b.rgb&0x08000000u?float(int(b.flags)>>16)*(1.f/8192.f):0.f;
 const float ct=cosf(t),cl=cosf(lean);return top+.5f*b.s.y*(1/(ct*cl)-1)+clamp(x-b.p.x,-.5f*b.s.x,.5f*b.s.x)*(sinf(t)/ct)-clamp(z-b.p.z,-.5f*b.s.z,.5f*b.s.z)*(sinf(lean)/(cl*ct));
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
// The horses a map is drawn with stood still, made of blocks. They are found by
// their barrel; horse.inc puts a live one in the same place, and the blocks are
// put out of the way. Their number in the save is unchanged. One more than the coat.
static U horsePart(U part){
 const auto& t=parts[part];if(t.rows!=15)return 0;const Box& b=*(const Box*)(data+t.offset);
 if(ab(b.s.x-.56f)>.004f||ab(b.s.y-.62f)>.004f||ab(b.s.z-1.5f)>.004f||(b.flags&255u)==2)return 0;const U r=b.rgb>>16&255,n=b.rgb>>8&255;
 return r>180&&n>170?3:r>130?2:r<65?4:1;
}
static const Turned& turnPart(U part,U turn){
 Turned& v=turnedParts[4*part+turn];if(v.src)return v;
 auto& t=parts[part];auto* src=(const Box*)(data+t.offset);auto* roof=(const U*)(src+t.rows);auto* key=(const int*)(roof+t.rows);
 Box* out=make<Box>(t.rows);U* caps=nullptr;v.low=1.e9f;v.high=-1.e9f;const bool horse=horsePart(part)!=0;
 for(U k=0;k<t.rows;k++){
  Box& b=out[k];b=src[k];if(turn){b.p=turned(b.p,turn);if(turn&1){float w=b.s.x;b.s.x=b.s.z;b.s.z=w;}}
  if(!(b.s.x>0&&b.s.y>0&&b.s.z>0))fail("Map block");
  if(horse){b.p.y=-1.4f;b.s={.01f,.01f,.01f};b.flags|=16384;}
  if((b.group>=100)!=(t.owners!=0)||(key[k]&itemBits)>int(t.rows))fail("Map block owner");
  if(U q=roof[k];q&&!t.owners&&q>>31){
   if(turn)fail("Map ground turned");
   if(!caps)caps=make<U>(t.rows);caps[k]=q;const V h=poseReach(b,q);v.low=mn(v.low,b.p.z-h.z);v.high=mx(v.high,b.p.z+h.z);
  }else if(q){if(!caps)caps=make<U>(t.rows);caps[k]=turn&1?(q&65535)|((q>>24)<<16)|((q&0xff0000)<<8):q;}
  v.low=mn(v.low,b.p.z-.5f*b.s.z);v.high=mx(v.high,b.p.z+.5f*b.s.z);
 }
 v.roof=caps;v.src=out;return v;
}
// From far off the panels of a wall are too small to draw, but not the floors
// behind them, and a tower would look like a stack of trays. So every storey has
// a plain block just inside its walls, in their colour. It is only drawn from
// far off, where windows are solid, and never in a building that is broken.
struct Backing {int row;V p,h;U rgb,coat;bool glazed;};
static bool glazing(const Box&);
struct Backings {Backing* all;int n;};
static Backings* backings;
static void backPart(int part){
 const auto& t=parts[part];if(!t.owners||t.rows<12)return;
 const Box* src=(const Box*)(data+t.offset);const int* key=(const int*)((const U*)(src+t.rows)+t.rows);const int rows=int(t.rows);
 int floors=0;for(int k=0;k<rows;k++)floors+=src[k].s.x*src[k].s.z>=20&&src[k].s.y<.95f;if(!floors)return;
 int* slab=make<int>(floors);int* wall=make<int>(rows);Backing* out=make<Backing>(floors);int n=0,walls=0,made=0;
 for(int k=0;k<rows;k++){
  const Box& b=src[k];if(b.flags&(16384|2048|1024))continue;
  if(b.s.x*b.s.z>=20&&b.s.y<.95f)slab[n++]=k;
  else if(b.s.y>.25f&&mn(b.s.x,b.s.z)<1.2f&&!(key[k]&indoorBit))wall[walls++]=k;
 }
 for(int i=0;i<n;i++){
  const Box& f=src[slab[i]];const float bottom=f.p.y-.5f*f.s.y;float low=-1e9f;
  for(int j=0;j<n;j++){
   const Box& g=src[slab[j]];const float top=g.p.y+.5f*g.s.y;if(top>bottom-1.6f||top<=low||g.group!=f.group&&g.group/100!=f.group/100)continue;
   const float x=mn(f.p.x+.5f*f.s.x,g.p.x+.5f*g.s.x)-mx(f.p.x-.5f*f.s.x,g.p.x-.5f*g.s.x),z=mn(f.p.z+.5f*f.s.z,g.p.z+.5f*g.s.z)-mx(f.p.z-.5f*f.s.z,g.p.z-.5f*g.s.z);
   if(x>0&&z>0&&x*z>.25f*f.s.x*f.s.z)low=top;
  }
  const float tall=bottom-low;if(tall>8)continue;
  // The walls round its edge: how much of it they close, their colour, and how
  // far in they reach on each side.
  float in[4]={.1f,.1f,.1f,.1f},closed=0,sum=0,tone[3]={},share[8]={},glass=0;
  for(int k=0;k<rows;k++){const Box& g=src[k];if(glazing(g)&&g.p.y>low&&g.p.y<bottom&&g.group/100==f.group/100)glass+=mx(g.s.x,g.s.z);}
  for(int w=0;w<walls;w++){
   const Box& b=src[wall[w]];if(b.group/100!=f.group/100)continue;const float up=mn(bottom,b.p.y+.5f*b.s.y)-mx(low,b.p.y-.5f*b.s.y);if(up<=.05f)continue;
   for(int axis=0;axis<2;axis++){
    const float thin=axis?b.s.z:b.s.x,wide=axis?b.s.x:b.s.z;if(thin>=1.2f||thin>wide*1.3f)continue;
    const float at=axis?b.p.z-f.p.z:b.p.x-f.p.x,edge=.5f*(axis?f.s.z:f.s.x),along=mn(axis?f.p.x+.5f*f.s.x:f.p.z+.5f*f.s.z,axis?b.p.x+.5f*wide:b.p.z+.5f*wide)-mx(axis?f.p.x-.5f*f.s.x:f.p.z-.5f*f.s.z,axis?b.p.x-.5f*wide:b.p.z-.5f*wide);
    if(along<=.02f||ab(ab(at)-edge)>1.6f)continue;
    const int side=axis*2+(at>0);in[side]=mx(in[side],edge-ab(at)+.5f*thin+.08f);
    const float area=along*up;closed+=area;sum+=area;for(int c=0;c<3;c++)tone[c]+=area*float((b.rgb>>(16-8*c))&255);share[(U(key[wall[w]])>>27)&7u]+=area;
   }
  }
  if(closed<.3f*tall*2*(f.s.x+f.s.z)||sum<=0)continue;
  const float x0=f.p.x-.5f*f.s.x+in[0],x1=f.p.x+.5f*f.s.x-in[1],z0=f.p.z-.5f*f.s.z+in[2],z1=f.p.z+.5f*f.s.z-in[3];if(x1-x0<1.5f||z1-z0<1.5f)continue;
  int most=0;for(int c=1;c<8;c++)if(share[c]>share[most])most=c;U rgb=0;for(int c=0;c<3;c++)rgb=rgb<<8|U(clamp(tone[c]/sum,0,255));
  out[made++]={slab[i],{.5f*(x0+x1),.5f*(low+bottom),.5f*(z0+z1)},{.5f*(x1-x0),.5f*tall+.02f,.5f*(z1-z0)},rgb,U(most),glass*6>2*(f.s.x+f.s.z)};
 }
 dealloc(slab);dealloc(wall);
 if(!made){dealloc(out);return;}
 Backing* keep=make<Backing>(made);memcpy(keep,out,sizeof(Backing)*size_t(made));dealloc(out);backings[part]={keep,made};
}
static void backAll(){
 const double t=now();backings=make<Backings>(int(head.parts));parallel(int(head.parts),64,[](int a,int b){for(int k=a;k<b;k++)backPart(k);});
 int n=0;for(U k=0;k<head.parts;k++)n+=backings[k].n;logline("WORLD backings=%d ms=%.1f",n,1000*(now()-t));
}
static const Backing* backing(const Copies::Copy& c,int k){
 if(!c.add||!backings)return nullptr;const auto& all=backings[places[int(&c-Copies::list)-1].part];
 int a=0,b=all.n;while(a<b){const int m=(a+b)/2;if(all.all[m].row<k)a=m+1;else b=m;}
 return a<all.n&&all.all[a].row==k?all.all+a:nullptr;
}
static bool backed(int row){const auto& c=Copies::of(row);return backing(c,row-c.first);}
static Draw backingOf(int row){
 const auto& c=Copies::of(row);const auto& q=*backing(c,row-c.first);const U turn=places[int(&c-Copies::list)-1].owner>>30;
 V p=turn?turned(q.p,turn):q.p,h=q.h;if(turn&1){const float w=h.x;h.x=h.z;h.z=w;}
 return {p+c.move,h,(c.coat&&q.coat?Copies::wear(q.rgb,q.coat,c.coat,false):q.rgb)&0xffffffu,q.glazed?8192u:0u,0,0};
}
static U outTonight(U);static void furnishAll();
static void expand(int first){
 furnishAll();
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
  Copies::list[i+1]={first+row,int(t.rows),t.owners?(owner-1)*100:0,v.src,v.roof,t.owners?key:nullptr,move,nullptr,(a.owner>>19)&2047u,t.owners?outTonight(U(row)*7u+i):0u};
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
 Doors::finish();backAll();
 logline("WORLD name=%s rows=%u buildings=%u different=%u lanes=%u file=%u",head.name,head.rows,head.places,head.parts,head.lanes,size);
}
}
