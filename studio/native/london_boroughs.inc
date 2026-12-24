// London's street centre-lines, addresses, landmark owners and the original
// terrain stream are immutable. New lots are chosen on actual road edges.
#include "london_dress.inc"
namespace HighStreet {
#include "london_palace.inc"
#include "london_greens.inc"
namespace Courts {static void reserveParking();static void paths(bool checkGreens=false);}
namespace Infill {
namespace K=MerseyKit;
constexpr int radius=3990,width=radius*2;
static B* plan;

static int plots,venues,homes,trades,regions[4];
static F cinema,parade,residence,district[4];
static int scan(float x){return int(clamp(fl(x)+radius,0,width-1));}
static void mark(float x,float z,float w,float d,B v){
 int l=scan(x-w),r=scan(x+w),t=scan(z-d),b=scan(z+d);
 for(int j=t;j<=b;j++){
  B* row=plan+j*width;
  if(v==255||v==253)memset(row+l,v,1+r-l);
  else for(int i=l;i<=r;i++)if(row[i]<v)row[i]=v;
 }
}
static void survey(int count){
 plan=make<B>(width*width);
 for(int i=0;i<count;i++){
  const Box& b=boxes[i];V p=b.p,h=ext(b);
  if((b.flags&16384)||p.y+h.y<.012f||p.y-h.y>32||ab(p.x)-h.x>radius||ab(p.z)-h.z>radius)continue;
  U mat=b.flags&255;
  if(b.group||p.y+h.y>.41f||mat==2||(b.flags&2048)){
   // Roofs and projecting canopies also reserve their actual footprints.
   // Do not treat buried foundation sheets as roads.
   if(b.group||p.y+h.y>.13f||mat==2)
    mark(p.x,p.z,h.x+.17f,h.z+.17f,255);
  }else if(mat<=1&&b.s.x>1&&b.s.z>1)
   mark(p.x,p.z,h.x,h.z,B(1+fl(100*(p.y+h.y))));
 }
 // Preserve the approach, the Royal Parks, the Thames approaches and
 // pavements at the named doors. No road or traffic route is generated.
 for(auto& s:ClutterHouses::shops)mark(s.x,s.z,4.8f,4.8f,255);
 for(auto& p:ClutterHouses::landmarks)mark(p.x,p.z,p.radius,p.radius,255);
}
static bool level(V c,float w,float d,float& y){
 if(ab(c.x)+w>radius-1||ab(c.z)+d>radius-1||c.z>3580)return false;
 int l=scan(c.x-w),r=scan(c.x+w),t=scan(c.z-d),b=scan(c.z+d),hi=0,lo=255;
 for(int j=t;j<=b;j++)for(int i=l;i<=r;i++){
  int h=plan[j*width+i];
  if(h>=253||h==0)return false;
  if(h>hi)hi=h;
  if(h<lo)lo=h;
 }
 if(hi-lo>28||Greens::reserved(c.x,c.z,w+.75f,d+.75f))return false;
 y=.01f*hi+.01f;return true;
}
static void grant(F kerb,int type){
 bool palace=type<0;
 int id=92000+plots;
 if(id>=94000||length>=londonCapacity-48000)return;
 float w=palace?11.21f:K::plot(type,id,true).half()+.38f;
 float d=palace?13.72f:7.17f;
 for(int k=0;k<3;k++){
  F f=kerb.sub(0,0,2.6f+2.4f*k);
  V c=f.at(0,0,d);
  float a=f.dx?w:d,b=f.dx?d:w,y;
  if(!level(c,a,b,y))continue;
  if(type>=0&&type<=K::Manor){
   // The rear garden extends 2.56 m beyond the paved footprint. Keep
   // its fences clear of routes without requiring a paved rear garden.
   V rear=f.at(0,0,15.62f);
   float hw=f.dx?w:1.28f,hd=f.dx?1.28f:w;
   int l=scan(rear.x-hw),r=scan(rear.x+hw),t=scan(rear.z-hd),b=scan(rear.z+hd);
   bool busy=false;
   for(int j=t;j<=b&&!busy;j++)for(int i=l;i<=r;i++)if(plan[j*width+i]==253){busy=true;break;}
   if(busy)continue;
  }
  // A clear path must reach the existing kerb across the entire setback.
  float gate=type>=0&&type<=K::Manor?w-.38f-1.256f:0;
  V access=f.at(gate,0,-1.21f-k*1.2f);float sy;
  float g=1.09f+k*1.2f;
  if(!level(access,f.dx?1.04f:g,f.dx?g:1.04f,sy))continue;
  if(palace&&venues&&len(f.o-cinema.o)<970)continue;
  f=f.owner(id);f.o.y=y;
  mark(c.x,c.z,a,b,254);
  mark(access.x,access.z,f.dx?1.04f:g,f.dx?g:1.04f,254);
  f.b(0,-y-.08f,d,2*w,y+.08f,d*2,0xafa797,0);
  f.b(gate,-y-.08f,-g-.055f,2.07f,y+.083f,g*2+.12f,0xbab4a6,0);
  if(palace){
   if(!venues)cinema=f;
   picturePalace(f,id);venues++;
   logline("LONDON CINEMA id=%d x=%.2f z=%.2f face=%d,%d",id,f.o.x,f.o.z,f.dx,f.dz);
  }else{
   merseyBuilding(f,type,id,true);
   if(type<K::Council){if(!homes)residence=f;homes++;}
   else if(type>=K::Corner&&type<=K::Agent){if(!trades)parade=f;trades++;}
  }
  int q=int(c.x>0)+2*int(c.z>0);
  if(!(regions[q]%63))district[q]=f;
  plots++;regions[q]++;return;
 }
}
static void generate(int n){
 survey(n);Courts::reserveParking();Courts::paths(true);
 emitLondonGreens();londonLots=nbox+length;
 for(int pass=0;pass<2;pass++)for(int i=0;i<n&&plots<2000;i++){
  const Box& b=boxes[i];if(b.flags!=2||b.group||b.p.y>.27f||b.p.y<-.05f)continue;
  bool along=b.s.x>b.s.z;
  float run=along?b.s.x:b.s.z,road=along?b.s.z:b.s.x;
  if(road<4.65f||road>26||run<10||run>480||(!pass&&(road<7||venues>=4)))continue;
  if(ab(b.p.x)>3650||ab(b.p.z)>3560)continue;
  // The survey also includes vehicular forecourts. Ignore service pads.
  if(run<1.74f*road)continue;
  for(int s=-1;s<=1;s+=2){
   F f=F{b.p,1,0,0,0}.sub(0,0,0,along?(s>0?0:2):(s>0?1:3));f.o.y=0;
   int steps=1+int(run/(pass?4.5f:7.5f));
   for(int j=0;j<steps;j++){
    U h=hash(i*431+U(j)*767+s*29);
    constexpr int shop[]={K::Corner,K::Greggs,K::Bistro,K::Practice,K::TeaRoom,K::Chips,K::Lofts,K::Local,K::Agent,K::Charity};
    constexpr int residential[]={K::TwoBed,K::ThreeBed,K::TownHouse,K::Paired,K::Villa,K::Council,K::Apartments};
    int type=h%100<(road>=9?54:17)?shop[(h/100)%10]:residential[(h/100)%7];
    if(pass||venues<4)grant(f.sub(run*((j+.5f)/steps-.5f),0,.5f*road+1.74f),pass?type:-1);
   }
  }
 }
 // Continue the existing building line on the two sides of actual
 // front doors. The area reservation vetoes occupied sites, roadways,
 // mature trees, step changes and the paths to previous property.
 for(int id=1;id<19000&&plots<2000;id++){
  auto& o=ClutterHouses::ownerStats[id];
  if(!o.rows||o.doorRow<0||o.hi.y>32||o.hi.y<4)continue;
  Box door=boxes[o.doorRow];if(door.flags>>16)continue;
  V centre=(o.hi+o.lo)*.5f;bool x=door.s.x<door.s.z;
  int turn=x?(door.p.x<centre.x?1:3):(door.p.z<centre.z?2:0);
  float half=x?o.hi.z-centre.z:o.hi.x-centre.x;
  if(half<2.3f||half>46)continue;
  F g=F{x?V{door.p.x,0,centre.z}:V{centre.x,0,door.p.z},1,0,0,0}.sub(0,0,0,turn);
  for(int side=-1;side<=1;side+=2){
   for(int gap=6;gap<=31;gap+=3){
    U h=hash(id+side*2117+gap*87);
    int t=h%9==2?K::Corner:h%11==0?K::TeaRoom:h%7==1?K::Lofts:h%5==0?K::TownHouse:h%3==1?K::ThreeBed:K::TwoBed;
    grant(g.sub(side*(half+gap),0,-5.31f),t);
   }
  }
 }
 // Hide only the original grass clumps under the new foundations.
 // Keep all terrain, tree, damage and save addresses stable.
 londonBuried=make<B>((sourceCount+7)/8);int grass=0;
 for(int r=0;r<sourceCount;r++)if(boxes[r].flags&16384){
  V p=boxes[r].p;
  if(plan[scan(p.z)*width+scan(p.x)]==254){londonBuried[r/8]|=1<<(r%8);grass++;}
 }
 logline("LONDON roots beneath new plots=%d",grass);
 dealloc(plan);plan=nullptr;
 logline("LONDON INFILL plots=%d cinemas=%d houses=%d shops=%d NW=%d NE=%d SW=%d SE=%d",
  plots,venues,homes,trades,regions[0],regions[1],regions[2],regions[3]);
}
}
#include "london_courts.inc"
#include "london_wharves.inc"
#include "london_yards.inc"
#include "london_outskirts.inc"
#include "london_landmarks.inc"
#include "london_retail.inc"
#include "london_terminal.inc"
#include "london_parades.inc"
#include "london_destinations.inc"
#include "london_westminster.inc"
#include "london_churches.inc"
#include "london_royal.inc"
#include "london_tower.inc"
#include "london_villages.inc"
#include "london_fields.inc"
#include "london_junctions.inc"
#include "london_markings.inc"
// A seeded corner of a property's overall bounds can lie beyond the roof
// (especially over a porch). Anchor each stack to an actual roof panel on
// the house instead. Its crown and pots share the roof's destruction group.
static void londonStacks(int count){
 namespace C=ClutterHouses;
 struct Anchor {V preferred,site;U group;float cost;int pots;};
 auto a=make<Anchor>(OWNER_MAX);
 int wanted=0,installed=0,relocated=0;
 for(int i=1;i<OWNER_MAX;i++){
  auto& o=C::ownerStats[i];
  if(o.doorRow<0||boxes[o.doorRow].flags>>16||!C::isHouseStyle(C::styleOf(i)))continue;
  auto p=C::houseParams(i,C::styleOf(i));if(!p.chimneyPots)continue;
  auto& q=a[i];q.cost=1e10f;q.pots=p.chimneyPots;wanted++;
  q.preferred={C::rand01(p.seed,40)<.5f?o.lo.x+1.1f:o.hi.x-1.1f,o.hi.y,
               C::rand01(p.seed,41)<.5f?o.lo.z+1.1f:o.hi.z-1.1f};
 }
 for(int r=0;r<count;r++){
  const auto& b=boxes[r];U id=b.group/100;
  if(!id||id>=OWNER_MAX||!a[id].pots||(b.flags&~511u)||b.s.x<1.2f||b.s.z<.92f||
     b.s.y>1.45f||(b.flags&255)==5)continue;
  auto& q=a[id];V d=q.preferred-b.p;
  float drop=d.y-.5f*b.s.y;
  if(drop>2.9f||q.preferred.y-drop<3.4f)continue;
  float x=.5f*b.s.x-.594f,z=.5f*b.s.z-.451f;
  V p=b.p+V{clamp(d.x,-x,x),.5f*b.s.y,clamp(d.z,-z,z)};
  float cost=dot(p-q.preferred,p-q.preferred)+9*drop*drop;
  if(cost<q.cost){q.cost=cost;q.site=p;q.group=b.group;}
 }
 for(int i=1;i<OWNER_MAX;i++)if(a[i].group){
  auto& q=a[i];F f={q.site,1,0,q.group,0};
  auto p=C::houseParams(i,C::styleOf(i));U colour=C::shade(p.facade,.92f);
  f.b(0,-.012f,0,1.05f,1.3f,.72f,colour,brick);
  f.b(0,1.156f,0,1.126f,.09f,.81f,C::shade(colour,.82f),brick);
  f.b(0,1.288f,0,1.18f,.14f,.84f,p.trim);
  for(int j=0;j<q.pots;j++){
   float x=(j-(q.pots-1)*.5f)*.27f;
   f.b(x,1.426f,0,.205f,.418f,.205f,0xb47455,brick);
   f.b(x,1.801f,0,.241f,.072f,.241f,0x965334,brick);
  }
  installed++;relocated+=len(q.site-q.preferred)>.23f;
 }
 dealloc(a);logline("LONDON STACKS house=%d supported=%d shifted=%d",wanted,installed,relocated);
}
void appendLondon(){
 if(isTest&&opt("--legacy-boroughs"))return;
 int savedLength=length,savedFirst=firstRow,savedFixture=fixture;
 auto before=out;auto savedTags=furnitureKeys;auto savedTapers=tapers;
 londonBase=firstRow=nbox;length=0;fixture=160000;
 out=boxes+firstRow;londonTapers=tapers=make<U>(londonCapacity);
 londonKeys=furnitureKeys=make<int>(londonCapacity);
 londonDress(nbox);planLondonGreens(nbox);
 Infill::generate(nbox+length);
 londonCourts(nbox+length);
 londonWharves(nbox+length);
 londonStacks(nbox);
 londonOldEnd=nbox+length;
 // The legacy journals address stable row IDs. Fingerprint the actual
 // legacy prefixes before any road repair translates a source fixture.
 // The current save fingerprint still includes the final geometry.
 U legacy=2166136261u;
 for(int i=0;i<londonOldEnd;i++){
  if(i==londonBase)oldLondonHash=legacy;
  const auto& b=boxes[i];
  legacy=(legacy^b.group^b.flags^b.rgb^U(int(b.p.x*10)))*16777619u;
 }
 previousLondonHash=legacy;
 Yards::generate(nbox+length);
 Outskirts::generate(nbox+length);
 LondonVillages::generate(nbox+length);
 LondonFields::generate(nbox+length);
 londonLandmarks(nbox);
 AirportRooms::gatwick();
 Retail::generate(nbox+length);
 Churches::generate(nbox+length);
 Royal::generate(nbox+length);
 Tower::generate(nbox+length);
 Westminster::generate(nbox+length);
 Destinations::generate(nbox+length);
 Terminal::generate(nbox+length);
 Parades::generate(nbox+length);
 Outskirts::gardensAndCars(nbox+length);
 Junctions::generate(nbox+length);
 Markings::generate(nbox+length);
 if(Junctions::keep){dealloc(Junctions::keep);Junctions::keep=nullptr;}
 if(length>londonCapacity||fixture>=170000)fail("London extension reservation");
 londonRows=length;nbox+=length;
 logline("LONDON EXTENSION rows=%d first=%d lots=%d",length,firstRow,londonLots);
 length=savedLength;firstRow=savedFirst;fixture=savedFixture;
 out=before;furnitureKeys=savedTags;tapers=savedTapers;
}
}
