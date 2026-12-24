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
static_assert(sizeof(Head)==104&&sizeof(Lane)==40&&sizeof(Parked)==32);
constexpr U magic=0x31575742u,most=16000000u;
static V turned(V p,U n){for(U i=0;i<n;i++)p={p.z,p.y,-p.x};return p;}
static B* data;static U size;
// The middle of the town and how far it reaches from there.
static V middle;static float reach;
static Head head;
static const Part* parts;static const Place* places;static const Lane* lanes;static const V* points;
static const Parked* parked;static const Walk* walks;
static int ownerAt(U i){return int(places[i].owner&0x3fffffff);}
static void open(){
 H f=openf("map.bwworld");if(!valid(f))fail("map.bwworld missing");
 size=GetFileSize(f,nullptr);
 if(size<sizeof(Head)||size>1500000000u)fail("Map size");
 data=make<B>(size);if(!get(f,data,size))fail("Read map");closef(f);
 head=*(const Head*)data;
 if(head.magic!=magic||head.version!=1||!head.rows||head.rows>most||!head.places||head.places>200000||head.parts>head.places||
    head.lanes>20000||head.points>2000000||head.parked>2000||head.walks>40000)fail("Map header");
 head.name[31]=0;memcpy(worldName,head.name,32);worldHash=2166136261u;
 for(U i=0;i+4<=size;i+=4)worldHash=(worldHash^*(const U*)(data+i))*16777619u;
 const B* at=data+sizeof(Head);
 auto take=[&](U n,U each){const B* p=at;at+=Q(n)*each;if(at>data+size)fail("Map tables");return p;};
 parts=(const Part*)take(head.parts,sizeof(Part));places=(const Place*)take(head.places,sizeof(Place));
 lanes=(const Lane*)take(head.lanes,sizeof(Lane));points=(const V*)take(head.points,sizeof(V));
 parked=(const Parked*)take(head.parked,sizeof(Parked));walks=(const Walk*)take(head.walks,sizeof(Walk));
 for(U i=0;i<head.parts;i++){
  auto& p=parts[i];Q end=Q(p.offset)+Q(p.rows)*44+Q(p.doors)*32+Q(p.pairs)*8;
  if((p.offset&3)||p.offset<U(at-data)||end>size||!p.rows)fail("Map building");
 }
 U rows=0,doors=0,pairs=0;V low=head.start,high=head.start;
 for(U i=0;i<head.places;i++){
  auto& a=places[i];if(a.part>=head.parts)fail("Map place");
  low={mn(low.x,a.p.x),0,mn(low.z,a.p.z)};high={mx(high.x,a.p.x),0,mx(high.z,a.p.z)};
  auto& p=parts[a.part];rows+=p.rows;doors+=p.doors;pairs+=p.pairs;
  U owner=a.owner&0x3fffffff;if(p.owners&&(owner<63000||owner+p.owners>170000))fail("Map owner");
 }
 middle=(low+high)*.5f;reach=mx(high.x-low.x,high.z-low.z)*.5f+40;
 if(rows!=head.rows||doors!=head.doors||pairs!=head.pairs)fail("Map totals");
 for(U i=0;i<head.lanes;i++){
  auto& l=lanes[i];
  if(l.count<2||Q(l.first)+l.count>head.points||!(l.length>.1f&&l.length<20000)||l.index>31||l.junction>=int(head.junctions))fail("Map lane");
  for(int n:l.next)if(n>=int(head.lanes))fail("Map lane link");
 }
}
static void expand(int first,Box* out,U* tapers,int* keys){
 Doors::adopt(int(head.doors),int(head.pairs),first,int(head.rows));
 int row=0,door=0,pair=0;
 for(U i=0;i<head.places;i++){
  auto& a=places[i];auto& t=parts[a.part];V move=streetOrigin+a.p;const U turn=a.owner>>30,owner=a.owner&0x3fffffff;
  auto* src=(const Box*)(data+t.offset);auto* roof=(const U*)(src+t.rows);auto* key=(const int*)(roof+t.rows);
  for(U k=0;k<t.rows;k++){
   Box& b=out[row+k];b=src[k];if(turn){b.p=turned(b.p,turn);if(turn&1){float w=b.s.x;b.s.x=b.s.z;b.s.z=w;}}b.p+=move;
   if(b.group>=100)b.group+=(owner-1)*100;
   keys[row+k]=key[k]>0?key[k]-1+row+first:0;
  }
  if(turn&1)for(U k=0;k<t.rows;k++){U q=roof[k];tapers[row+k]=q?(q&65535)|((q>>24)<<16)|((q&0xff0000)<<8):0;}
  else memcpy(tapers+row,roof,4*t.rows);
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
 Doors::finish();
 logline("WORLD name=%s rows=%u buildings=%u different=%u lanes=%u file=%u",head.name,head.rows,head.places,head.parts,head.lanes,size);
}
}
