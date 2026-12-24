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
static F samples[4],heads[count];
struct Lot {F f;int type,id;float width;};
static Lot issued[1000];static int backRow[1000],prior;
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
// Fit the boundaries after every close has reserved its road and plots.
// Work inwards from the far corner, stopping short of the first frontage.
// The last 2.5 m at either side and the centre beyond the seat stay open.
static void boundary(F a,float run,U h){
 reserve(a,.5f*run+.18f,.35f);
 if(h%3==0){Yards::wall(a,run,h&7,false);return;}
 a.b(0,-.032f,0,run,.163f,.544f,soil,1);
 int n=1+int(run/.57f);float w=run/n;
 for(int k=0;k<n;k++){
  float x=(k+.5f)*w-run*.5f;
  U key=hash(h+97*k);
  U green=tint(h&1?0x436333:0x38563b,int(key%21)-10);
  float height=.47f+.028f*((key>>6)%6);
  a.b(x,.131f,0,w+.002f,height,.523f,green,leaf);
  a.b(x,.131f+height,0,w*.91f,.09f+.021f*(key%4),.401f,tint(green,10),leaf);
 }
}
static void returns(int i){
 F f=heads[i];
 for(int side=-1;side<=1;side+=2){
  U seed=hash(7361+i*31+side);
  F end=f.sub(side*2.61f,0,10.98f);
  if(available(end,1.62f,.39f))boundary(end,2.82f,seed);
  for(float run=6.5f;run>1.4f;run-=.5f){
   F edge=f.sub(side*5.06f,0,7.26f-run*.5f,1);
   if(!available(edge,.5f*run+.29f,.43f))continue;
   boundary(edge,run,hash(seed));break;
  }
 }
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
 // A shared turning apron. Keep the entire original 8.84 x 8.20 m
 // unobstructed, with a shallow overrun edge on each side. The paving
 // stays inside the boundary even where a foundation abuts it directly.
 F t=heads[n]=f.sub(0,0,last);
 t.b(0,-.032f,4.1f,5.92f,.168f,8.2f,0x55595a,2);
 for(int side=-1;side<=1;side+=2){
  t.b(side*3.04f,-.032f,4.1f,.16f,.183f,8.2f,0xd0c8bb);
  t.b(side*3.77f,-.032f,4.1f,1.30f,.199f,8.2f,0xb9b1a6);
 }
 t.b(0,-.032f,8.28f,5.92f,.192f,.16f,0xd0c8bb);
 for(int side=-1;side<=1;side+=2)
  t.b(side*3.69f,-.032f,8.28f,1.46f,.207f,.16f,0xb9b1a6);
 t.b(0,-.027f,9.18f,8.84f,.212f,1.64f,0xb9b1a6);
 // Keep the whole sign beyond the beacons and flush with the back of the footway.
 nameplate(f.sub(-4.24f,.185f,mx(12.8f,start+1.55f),3),s.name);
 Courts::bench(t.sub(-1.95f,.185f,9.643f),n%2?0x846040:0x386155);
 Courts::bed(t.sub(1.95f,.185f,9.504f),hash(n));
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
  int token=houses+j,path=length;
  issued[token]=house;issued[token].f=a;backRow[token]=-1;
  merseyBuilding(a,house.type,house.id,true);
  V back=a.at(0,.44f,16.761f);
  for(int k=path;k<length;k++)if(out[k].rgb==0x875f45&&len(out[k].p-back)<.01f)backRow[token]=k;
 }
 perRegion[q]+=used;houses+=used;roads++;fronts[index]=used;
 if(out)logline("LONDON CLOSE %s x=%d z=%d orientation=%d houses=%d",s.name,s.x,s.z,s.turn,used);
}
static void generate(int n){
 prior=n;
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
 for(int i=0;i<count;i++)if(fronts[i])returns(i);
 for(int r=0;r<sourceCount;r++)if(boxes[r].flags&16384){
  V p=boxes[r].p;
  if(Infill::plan[scan(p.z)*Infill::width+scan(p.x)]==254)londonBuried[r/8]|=1<<(r%8);
 }
 dealloc(Infill::plan);Infill::plan=nullptr;
 if(length-begin>1650000)fail("London close budget");
 logline("LONDON OUTSKIRTS closes=%d houses=%d NW=%d NE=%d SW=%d SE=%d rows=%d",
         roads,houses,perRegion[0],perRegion[1],perRegion[2],perRegion[3],length-begin);
}
// Installed after villages so the public building line always has priority.
static int parked,bays,gardens,allotments,glasshouses;
// Only these dedicated street fixtures may become rolling car bodies.
// Preserve both the source row indices and the global fixture sequence.
struct ParkingRows {int first,end;};
static ParkingRows parkingRows[10000];
// Stable dense indexes for dormant actor slots. The ordinary fixture
// sequence also contains planters, bay markings and garden furniture.
struct ParkingBay {int owner,kind;V foot,dir;};
static ParkingBay parkingBays[256];
static void park(F a,int turn,int seed){
 int start=length;
 // Use the cuttable parked fleet, not an actor on a stopped route. Keep
 // the two smaller silhouettes and scale the track for the residential bays.
 while(hash(seed)%3==2)seed++;
 F car=a.sub(0,0,0,turn).item();
 Haven::Grounds::parked(car,seed);
 if(fixture<=160000||fixture>=170000)fail("London parking owner");
 if(parked>=int(sizeof parkingBays/sizeof *parkingBays))fail("London parking capacity");
 // Grounds uses positive local z for the headlamps and white plate.
 parkingBays[parked]={fixture,hash(seed)%3==0?11:0,car.o,{float(car.dz),0,-float(car.dx)}};
 parkingRows[fixture-160000]={firstRow+start,firstRow+length};
 for(int r=start;r<length;r++){
  auto& b=out[r];
  if(a.dx){b.p.x=a.o.x+(b.p.x-a.o.x)*.91f;b.s.x*=.91f;}
  else{b.p.z=a.o.z+(b.p.z-a.o.z)*.91f;b.s.z*=.91f;}
 }
 parked++;
}
static void parking(int k){
 const auto& s=streets[k];F f=entry(s);
 // Scalloped groups of two along alternating kerbs. Leave the first
 // ten metres, turning head and a full changeover length unobstructed.
 int side=(k&1)?-1:1;
 for(float z=s.throat+16.6f;z+7.f<s.end-14.f;z+=26.f){
  U key=hash(k*197+int(z));F g=f.sub(side*1.554f,.136f,z).item();
  g.b(0,0,0,2.062f,.007f,11.72f,0x636364,2);
  for(int i=-6;i<=6;i++)g.b(-side*1.011f,.007f,i*.92f,.078f,.007f,.52f,0xe6e3d3,lit);
  for(int i=-1;i<=1;i++)g.b(0,.007f,i*5.806f,2.062f,.007f,.085f,0xe6e3d3,lit);
  for(int j=-1;j<=1;j+=2){
   F stop=g.sub(0,.007f,j*6.377f);
   stop.b(0,0,0,1.93f,.125f,.95f,0xbdb8a9);
   stop.b(0,.125f,0,1.61f,.034f,.687f,soil,1);
   for(int i=-2;i<=2;i++)stop.b(i*.291f,.159f,0,.36f,.267f+.039f*((i+3+k)%4),.485f,
        tint(0x486332,6*(i+1)),leaf);
   stop.b(-side*.825f,.125f,0,.089f,.684f,.089f,iron,metal);
   stop.b(-side*.825f,.727f,0,.097f,.075f,.097f,0xe7ca68,lit);
   int seed=int(hash(key+j)&0x7ffffffu);
   if(j<0||key%3)park(g.sub(0,.008f,j*2.89f+.024f*(seed%11-5)),(seed&16)?0:2,seed);
   bays++;
  }
  side=-side;
 }
}
static void beds(F a,U h){
 // Runner-bean canes and two rows of brassicas on sleeper-edged beds.
 for(int j=-1;j<=1;j+=2){
  F b=a.sub(j*.696f,0,0);
  b.b(0,0,0,1.01f,.164f,2.64f,walnut,wood);
  b.b(0,.164f,0,.918f,.021f,2.534f,soil,1);
  for(int i=-2;i<=2;i++)for(int s=-1;s<=1;s+=2){
   U c=tint(s<0?0x608543:0x48683a,int(hash(h+i*j+s)%27)-13);
   b.b(s*.206f,.185f,i*.476f,.323f,.183f+.039f*(i+2),.372f,c,leaf);
   b.b(s*.206f,.361f+.039f*(i+2),i*.476f,.187f,.085f,.23f,tint(c,32),leaf);
  }
  if(j>0){
   for(int i=-1;i<=1;i++)b.b(0,.178f,1.188f*i,.047f,1.366f,.048f,oak,wood);
   for(int i=0;i<3;i++)b.b(0,.68f+i*.411f,0,.044f,.038f,2.42f,oak,wood);
  }
 }
 allotments++;
}
static void greenhouse(F a){
 a.b(0,0,0,2.047f,.242f,2.633f,0x96533e,brick);
 for(int j=-1;j<=1;j+=2){
  F side=a.sub(j*.993f,0,0);
  side.b(0,.242f,0,.034f,1.492f,2.61f,0x98b5ac,pane);
  side.b(0,1.727f,0,.086f,.065f,2.71f,0x49665b,metal);
  for(int i=-2;i<=2;i++)side.b(0,.232f,i*.641f,.067f,1.511f,.049f,0x49665b,metal);
  a.b(j*.73f,.242f,-1.289f,.464f,1.479f,.031f,glass,pane);
  a.b(j*.497f,.242f,-1.289f,.051f,1.494f,.064f,iron,metal);
  a.b(j*.714f,.639f,0,.475f,.055f,2.385f,oak,wood);
  for(int i=-2;i<=2;i++)a.b(j*.714f,.694f,.431f*i,.247f,.19f,.223f,0xb86e40,brick);
 }
 a.b(0,.242f,1.289f,1.974f,1.48f,.033f,glass,pane);
 slope(a,0,1.732f,0,2.146f,.433f,2.717f,.089f,2.717f,0x709495,metal);
 a.b(0,2.155f,0,.133f,.079f,2.791f,iron,metal);
 glasshouses++;
}
static void extend(int j){
 auto& lot=issued[j];F a=lot.f;U h=hash(lot.id*991);
 if(backRow[j]<0)return;
 float width=lot.width-.67f;
 for(float run=10.6f+(h%7)*.58f;run>=5.9f;run-=2.36f){
  F centre=a.sub(0,0,17.25f+run*.5f);
  if(!available(centre,width+.126f,run*.5f))continue;
  // Earlier lots may end back-to-back, behind a different street.
  bool overlap=false;
  for(int k=0;k<houses;k++)if(k!=j){
   auto& b=issued[k];V d=centre.o-b.f.at(0,0,8.7f);
   if(ab(d.x)<(b.f.dx?b.width:8.7f)+(a.dx?width:run*.5f)&&
      ab(d.z)<(b.f.dx?8.7f:b.width)+(a.dx?run*.5f:width)){overlap=true;break;}
  }
  if(overlap)continue;
  reserve(centre,width+.126f,run*.5f);
  // Open an actual gate in the existing low rear fence. Preserve its
  // original row, group and finish, and return the opposite panel.
  Box& old=out[backRow[j]];
  float r=.5f*mx(old.s.x,old.s.z),span=r-.66f;
  old.p=a.at(-(r+.66f)*.5f,.44f,16.761f);
  if(a.dx)old.s.x=span;else old.s.z=span;
  a.b((r+.66f)*.5f,0,16.761f,span,.88f,.124f,old.rgb,wood);
  centre.b(0,-.22f,0,width*2,.22f,run,0x708e47,1);
  for(int side=-1;side<=1;side+=2){
   F edge=centre.sub(side*width,0,-.235f,1);
   if(h%3==1){
    edge.b(0,0,0,run+.47f,.91f,.234f,0x46613a,leaf);
   }else Yards::wall(edge,run+.47f,h+side,true);
  }
  Yards::wall(centre.sub(0,0,run*.5f-.15f),width*2,h,true);
  for(int k=0;k<run-1;k++)a.b(0,.001f,17.6f+.895f*k,.714f,.023f,.629f,tint(stone,k%3*4),0);
  int sign=h&1?1:-1;
  F shed=centre.sub(sign*(width-1.57f),0,run*.5f-1.914f);
  if(h%5==2)greenhouse(shed);
  else if(h%3==0)Yards::shed(shed,h);
  else Courts::tree(shed,h);
  F veg=centre.sub(-sign*(width-1.67f),0,run*.5f-2.137f);
  if(h%4)beds(veg,h);
  else{Courts::bench(veg,oak);Courts::bed(veg.sub(0,0,.832f),h);}
  if(run>9.72f)Courts::bed(centre.sub(sign*(width-1.587f),0,-run*.5f+1.29f),h+124);
  gardens++;return;
 }
}
static void gardensAndCars(int n){
 int first=length;
 Yards::survey(prior);
 for(int i=0;i<n;i++){
  const auto& b=boxes[i];V p=b.p,h=ext(b);
  if(b.flags&16384||p.y+h.y<.001f||p.y-h.y>15.f){
   if(!b.group&&b.flags==1&&b.rgb==0x7a9451&&ab(p.y+h.y)<.001f)mark(p.x,p.z,h.x,h.z,1);
   continue;
  }
  int id=b.group/100;
  if(id>=93000&&id<93000+houses)continue;
  if(i>=prior||p.y-h.y>6.9f)mark(p.x,p.z,h.x+.33f,h.z+.33f,255);
 }
 for(int j=0;j<houses;j++)extend(j);
 for(int k=0;k<count;k++)if(fronts[k]&&fixture<169950)parking(k);
 for(int r=0;r<sourceCount;r++)if(boxes[r].flags&16384){
  V p=boxes[r].p;
  if(Infill::plan[scan(p.z)*Infill::width+scan(p.x)]==254)londonBuried[r/8]|=1<<(r%8);
 }
 dealloc(Infill::plan);Infill::plan=nullptr;
 logline("LONDON CLOSE LIFE bays=%d parked=%d gardens=%d vegetables=%d glasshouses=%d rows=%d fixture=%d",
         bays,parked,gardens,allotments,glasshouses,length-first,fixture);
}
}
