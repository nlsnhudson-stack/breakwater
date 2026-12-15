// London's street centre-lines, addresses, landmark owners and the original
// terrain stream are immutable. New lots are chosen on actual road edges.
#include "london_dress.inc"
namespace HighStreet {
#include "london_palace.inc"
#include "london_greens.inc"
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
  if(v==255)memset(row+l,255,1+r-l);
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
  if(h>=254||h==0)return false;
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
  // A clear path must reach the existing kerb across the entire setback.
  V access=f.at(0,0,-1.21f-k*1.2f);float sy;
  float g=1.09f+k*1.2f;
  if(!level(access,f.dx?1.04f:g,f.dx?g:1.04f,sy))continue;
  if(palace&&venues&&len(f.o-cinema.o)<970)continue;
  f=f.owner(id);f.o.y=y;
  mark(c.x,c.z,a,b,254);
  mark(access.x,access.z,f.dx?1.04f:g,f.dx?g:1.04f,254);
  f.b(0,-y-.08f,d,2*w,y+.08f,d*2,0xafa797,0);
  f.b(0,-y-.08f,-g,2.07f,y+.083f,g*2,0xbab4a6,0);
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
 survey(n);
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
void appendLondon(){
 if(isTest&&opt("--legacy-boroughs"))return;
 int savedLength=length,savedFirst=firstRow,savedFixture=fixture;
 auto before=out;auto savedTags=furnitureKeys;auto savedTapers=tapers;
 londonBase=firstRow=nbox;length=0;fixture=160000;
 out=boxes+firstRow;londonTapers=tapers=make<U>(londonCapacity);
 londonKeys=furnitureKeys=make<int>(londonCapacity);
 londonDress(nbox);londonGreens(nbox);
 londonLots=nbox+length;
 Infill::generate(londonLots);
 if(length>londonCapacity||fixture>=170000)fail("London extension reservation");
 londonRows=length;nbox+=length;
 logline("LONDON EXTENSION rows=%d first=%d lots=%d",length,firstRow,londonLots);
 length=savedLength;firstRow=savedFirst;fixture=savedFixture;
 out=before;furnitureKeys=savedTags;tapers=savedTapers;
}
}
