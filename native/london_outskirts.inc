// Short, named residential closes inside existing suburban road loops.
// Surveyed coordinates are at the outer edge of each old carriageway.
// The old road, entries, land, buildings and route tables stay intact.
namespace Outskirts {
namespace K=MerseyKit;
using Infill::scan;
using Infill::mark;
struct Close {int x,z,turn,throat,end;const char* name;};
constexpr Close streets[]={
 {1810,2959,0,8,137,"ALDER RISE"},{2092,3137,3,12,138,"OAK MEWS"},
 {1800,3279,2,10,108,"PIPE GREEN"},{1991,2963,0,5,103,"QUARRY WAY"},
 {2158,2755,3,8,144,"VINE CLOSE"},{1866,2947,2,5,80,"BRIAR WALK"},
 {1922,2239,0,6,132,"THE BEECHES"},{1771,2301,0,10,110,"FURZE HILL"},
 {2094,2383,3,7,85,"CHURCH LEA"},{2122,1957,1,6,129,"BARNETT WAY"},
 {2308,1769,0,6,145,"GROVE MEWS"},{2823,1936,2,5,128,"HILL CLOSE"},
 {2603,1699,1,11,143,"KINGSMERE"},{3053,1718,3,8,139,"FERRY RISE"},
 {-2091,2913,1,20,118,"MILL WAY"},{-1819,2939,0,10,64,"YEW CLOSE"},
 {-2056,2304,0,9,104,"PLOUGH ROW"},{-3331,1585,0,5,125,"ASH COTE"},
 {-2712,1559,0,7,121,"LIME GROVE"},{-2305,1876,3,20,138,"VALE MEWS"},
 {-2562,1840,0,7,98,"BELL RISE"},{-2496,2056,2,5,108,"LOMBARD LEA"},
 {3207,-2202,2,12,80,"CEDAR CLOSE"},{2828,-2122,2,6,141,"SPELTHORNE"},
 {2624,-2302,1,9,101,"BIRCH ROAD"},{2596,-2487,1,4,85,"FOREST WAY"},
 {2848,-2571,2,9,147,"WILLOW LEA"},{2598,-2857,1,23,92,"OXLEY GREEN"},
 {-3313,-2108,2,5,94,"HOLLY WALK"},{-3539,-2319,1,9,142,"SANDY LANE"},
 {-3421,-1705,2,10,126,"CHALK RISE"},{-3660,-1861,1,24,89,"WOODLANDS"},
 {-3038,-1485,3,8,143,"WINTER MEWS"},{-3411,-1508,2,6,99,"THORN ROW"},
 {-2946,-2080,1,6,74,"HARE CLOSE"},{-2924,-1971,1,8,74,"BROOM RISE"},
 {2640,-2648,2,17,77,"CROSS LEA"}
};
constexpr int count=sizeof(streets)/sizeof(Close);
static int roads,houses,perRegion[4],fronts[count];
static F samples[4];
struct Lot {F f;int type,id;float width;};
static F entry(const Close& s){
 // The survey numbers headings clockwise from south. F's +Z runs
 // towards decreasing world Z before rotation.
 return F{{s.x+.5f,0,s.z+.5f},1,0,0,0}.sub(0,0,0,(2-s.turn)&3);
}
static void reserve(F f,float w,float d){
 mark(f.o.x,f.o.z,f.dx?w:d,f.dx?d:w,254);
}
static bool available(F f,float w,float d){
 return Yards::surface(f,w,d)==1&&!Greens::reserved(f.o.x,f.o.z,f.dx?w:d,f.dx?d:w);
}
static void nameplate(F f,const char* name){
 for(int j=-1;j<=1;j+=2)f.b(j*.893f,0,0,.064f,.85f,.082f,iron,metal);
 f.b(0,.42f,0,2.058f,.431f,.088f,iron,metal);
 f.b(0,.45f,-.046f,2,.371f,.022f,chalk,metal);
 f.text(name,0,.554f,-.06f,.151f,ink,1.f,metal);
}
static void roadway(F f,const Close& s,int n){
 // A flush apron meets the old footway. No kerbs, posts or lights enter
 // the manoeuvring envelope. Break long surfaces into short road panels.
 float start=s.throat,last=s.end-10.f;
 f.b(0,-.033f,start*.5f,5.22f,.179f,start,0x67696a,2);
 int blocks=1+int((last-start)/9);float step=(last-start)/blocks;
 for(int k=0;k<blocks;k++){
  F a=f.sub(0,0,start+(k+.5f)*step);
  a.b(0,-.035f,0,5.22f,.171f,step,tint(0x55595a,int(hash(k+n)%5)-2),2);
  for(int j=-1;j<=1;j+=2){
   a.b(j*3.515f,-.012f,0,1.81f,.197f,step,0xb9b1a6);
   a.b(j*2.691f,.184f,0,.162f,.028f,step,0xd0c8bb);
   if((k+n)%3==0){
    a.b(j*2.375f,.135f,-.36f,.321f,.009f,.447f,iron,metal);
    for(int i=-2;i<=2;i++)a.b(j*2.375f,.144f,-.36f+.077f*i,.248f,.007f,.028f,steel,metal);
   }
   if(k%4==2&&j==(k%8==2?1:-1)){
    F l=a.sub(j*2.96f,.185f,0);
    l.b(0,0,0,.132f,5.1f,.132f,0x53645d,metal);
    l.b(0,0,0,.21f,.632f,.21f,iron,metal);
    l.b(-j*.45f,5.015f,0,.938f,.095f,.101f,0x53645d,metal);
    l.b(-j*.952f,4.945f,0,.712f,.152f,.293f,iron,metal);
    l.b(-j*.952f,4.899f,0,.607f,.051f,.249f,0xffdfa1,lamp);
   }
  }
 }
 // Turning head and small green at the end of the close.
 f.b(0,-.032f,last+4.1f,8.84f,.168f,8.2f,0x55595a,2);
 f.b(0,-.027f,last+9.1f,8.84f,.212f,1.8f,0xb9b1a6);
 nameplate(f.sub(-3.405f,.185f,start+1.55f,3),s.name);
 Courts::bench(f.sub(-1.95f,.185f,last+9.24f),n%2?0x846040:0x386155);
 Courts::bed(f.sub(1.7f,.185f,last+9.168f),hash(n));
}
static void build(int index){
 const Close& s=streets[index];F f=entry(s);
 if(!available(f.sub(0,0,(s.throat+s.end)*.5f),4.68f,(s.end-s.throat)*.5f))return;
 Lot site[32];int used=0;
 for(int side=-1;side<=1;side+=2){
  float at=s.throat+3.2f;
  while(at<s.end-10&&used<32){
   U h=hash(index*821+side*191+int(at*10));
   constexpr int forms[]={K::TwoBed,K::Paired,K::ThreeBed,K::TwoBed,K::TownHouse,K::Villa,K::ThreeBed,K::Cottage,K::Bungalow};
   int type=forms[h%9],id=93000+houses+used;
   float width=K::plot(type,id,true).half()+.563f;
   if(at+width*2>s.end-1)break;
   F a=f.sub(side*4.42f,0,at+width,side>0?1:3).owner(id);
   // Survey the full back plot to the enclosing fence, including sheds,
   // the existing garden paths and room for the eaves on both sides.
   if(!available(a.sub(0,0,8.70f),width,8.70f)){at+=1.5f;continue;}
   site[used++]={a,type,id,width};
   at+=width*2+float((h>>10)%8)*.146f;
  }
 }
 if(used<4||houses+used>1000||length+used*5000+256>=londonCapacity)return;
 reserve(f.sub(0,0,s.throat*.5f),2.61f,s.throat*.5f);
 reserve(f.sub(0,0,(s.throat+s.end)*.5f),4.42f,(s.end-s.throat)*.5f);
 roadway(f.item(),s,index);
 int q=int(s.x>0)+2*int(s.z>0);
 if(!perRegion[q])samples[q]=f;
 for(int j=0;j<used;j++){
  auto& house=site[j];F a=house.f;
  reserve(a.sub(0,0,8.7f),house.width,8.7f);
  a.o.y=.185f;
  // As for surveyed infill, put the full foundation first for the
  // frontage index. Plant the rear garden on its own turf.
  a.b(0,-.223f,6.57f,2*house.width,.223f,13.14f,0xb6aea3);
  a.b(0,-.223f,15.195f,2*house.width,.223f,4.11f,0x7b914f,1);
  merseyBuilding(a,house.type,house.id,true);
 }
 perRegion[q]+=used;houses+=used;roads++;fronts[index]=used;
 if(out)logline("LONDON CLOSE %s x=%d z=%d orientation=%d houses=%d",s.name,s.x,s.z,s.turn,used);
}
static void generate(int n){
 if(Infill::plots>1000)return;
 int begin=length;
 Yards::survey(n);
 // Join adjacent sheets of the same level turf across their tile seams.
 // mark never clears an obstacle, route, parking bay or hard surface.
 bool blocked[count]={};
 for(int r=0;r<n;r++){
  const Box& b=boxes[r];V p=b.p,h=ext(b);
  if(!b.group&&b.flags==1&&b.rgb==0x7a9451&&ab(p.y+h.y)<.001f){
   mark(p.x,p.z,h.x,h.z,1);continue;
  }
  if(b.flags&16384||p.y+h.y<.34f||p.y-h.y>4.3f||ab(p.x)<1250||ab(p.z)<1250)continue;
  // Only the short flush apron runs through the reserved approach to
  // the road. Check it against real upright objects, including furniture.
  for(int i=0;i<count;i++){
   const auto& s=streets[i];
   if(blocked[i]||ab(p.x-s.x)>h.x+30||ab(p.z-s.z)>h.z+30)continue;
   F f=entry(s);V v=f.at(0,0,s.throat*.5f);
   float w=2.96f,d=s.throat*.5f+.05f;
   if(ab(p.x-v.x)<h.x+(f.dx?w:d)&&ab(p.z-v.z)<h.z+(f.dx?d:w))blocked[i]=true;
  }
 }
 for(int i=0;i<count;i++){
  if(blocked[i]||length-begin>1580000||fixture>=169995)continue;
  build(i);
 }
 for(int r=0;r<sourceCount;r++)if(boxes[r].flags&16384){
  V p=boxes[r].p;
  if(Infill::plan[scan(p.z)*Infill::width+scan(p.x)]==254)londonBuried[r/8]|=1<<(r%8);
 }
 dealloc(Infill::plan);Infill::plan=nullptr;
 if(length-begin>1650000)fail("London close budget");
 logline("LONDON OUTSKIRTS closes=%d houses=%d NW=%d NE=%d SW=%d SE=%d rows=%d",
         roads,houses,perRegion[0],perRegion[1],perRegion[2],perRegion[3],length-begin);
}
}
