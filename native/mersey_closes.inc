// The through road is the old coach route. These closes are side streets
// with two entrances. Their gardens, verges and sheds use the same parcel
// mask as the town, after the old streets and their occupants are fixed.
namespace Closes {
namespace K=MerseyKit;
struct Road {
 Bend p[12];int n;float width;
 // Reserve at metre intervals before granting any frontage, including
 // at the two mouths of a side street and on the outside of a bend.
 void lay(bool existing=false)const{
  if(!existing)lane(p,n,width,width>6?2:0);
  float r=width*.5f+(existing?1.7f:width>6?3.7f:1.4f);
  for(int i=0;i<n-1;i++){
   int m=1+fl(chord(knot(p,n,i,1)-knot(p,n,i,0)));
   for(int j=0;j<=m;j++){
    V a=knot(p,n,i,float(j)/m);
    Parish::reserve(a.x,a.z,r,r);
   }
  }
 }
 void front(int id,int ribbonId)const{
  bool town=id==1||id==3,coast=id==6;
  // Two continuous passes so the shops and their gardens do not get
  // displaced by a tree on an adjoining plot.
  for(int pass=0;pass<2;pass++)for(int i=0;i<n-1;i++){
   int m=1+fl(chord(knot(p,n,i,1)-knot(p,n,i,0))/3.8f);
   for(int j=0;j<m;j++)for(int s=-1;s<=1;s+=2){
    float t=(j+.5f)/m;
    V a=knot(p,n,i,t),d=norm(knot(p,n,i,t+.002f)-knot(p,n,i,t-.002f));
    V v={s*d.z,0,-s*d.x};
    int face=ab(v.x)>ab(v.z)?(v.x>0?1:3):v.z>0?2:0;
    U seed=hash((id+13)*37177+i*231+ribbonId*719+j*137+s);
    int type;
    if(coast){
     constexpr int marine[]={K::Bistro,K::ThreeBed,K::Chips,K::Hotel,K::TownHouse,K::Pier,K::TeaRoom,K::TownHouse,K::Villa,K::Paired};
     type=marine[seed%10];
    }else if(town){
     constexpr int parade[]={K::TwoBed,K::TownHouse,K::ThreeBed,K::Practice,K::Council,K::Corner,K::TeaRoom,K::ThreeBed,K::Paired,K::TwoBed,K::Chips,K::TownHouse};
     type=parade[seed%12];
    }else{
     constexpr int fold[]={K::Cottage,K::TwoBed,K::ThreeBed,K::Cottage,K::Paired,K::Bungalow,K::Villa,K::Farmhouse,K::Corner,K::Cottage,K::Barn,K::TwoBed};
     type=fold[seed%12];
    }
    float half=K::plans[type].half+1;
    float along=mx(ab(v.x),ab(v.z)),across=mn(ab(v.x),ab(v.z));
    float span=width*.5f+(width>9?10.61f:width>6?6.43f:4.39f);
    float back=(span+across*half)/along;
    F f=site(a.x,a.z,face).sub(0,0,back);
    bool treeOnly=pass!=0;
    if(treeOnly){
     if(seed%7>1)continue;
     f=site(a.x,a.z,face).sub(0,0,(span+across*3)/along);
    }
    V c=f.at(0,0,treeOnly?0:6.6f)-merseyOrigin;
    float w=treeOnly?3.51f:face&1?8.44f:half,h=treeOnly?3.51f:face&1?half:8.44f;
    if(coast){
     if(c.x-w<1373||c.z+h>3425||c.z-h<3110)continue;
    }else if(ab(c.x)-w<3410||ab(c.x)+w>3661||ab(c.z-1920*fl(c.z/1920+.5f))+h>136)continue;
    if(Parish::area(c.x,c.z,w,h))continue;
    Parish::reserve(c.x,c.z,w,h);
    if(treeOnly){
     if(seed%5)tree(f.sub(0,-.05f,0).item(),seed%191,1.11f+.076f*(seed%6));
     else lantern(f.sub(0,-.05f,0).item());
     continue;
    }
    bool home=type<=K::Manor;
    f.b(0,-.126f,6.5f,2*half-.31f,.148f,16.1f,home?0x7d904b:0xb8ae9f,home?1:0);
    // The garden gate or shop door faces a run of flags to the verge.
    float entry=home?K::plot(type,70000+buildingN,true).half()-1.256f:0;
    // Project the actual offset gate back to the near road edge.
    float run=mx(2,back+(entry*(f.dx*v.x+f.dz*v.z)-width*.5f)/along);
    // Narrow lanes have no pavement. On a tight bend the verge at the
    // garden gate can be further away than the tangent at the plot centre.
    // Measure the remaining grassy gap against the same chords as lane().
    if(home&&width<5){
     V gate=f.at(entry,0,0)-merseyOrigin;
     float edge=run+1.5f;
     for(int k=0;k<n-1;k++){
      V q=knot(p,n,k,0);
      int pieces=1+fl(chord(knot(p,n,k,1)-q)/6);
      for(int m=1;m<=pieces;m++){
       V b=knot(p,n,k,float(m)/pieces),e=b-q,g=gate-q;
       q=b;
       float x=e.x*f.dx+e.z*f.dz;
       if(ab(x)<.01f)continue;
       float len=chord(e);
       float r=(g.x*e.z-g.z*e.x)/x-.5f*width*len/ab(x);
       V foot=g-V{float(f.dz),0,float(-f.dx)}*r;
       float t=dot(foot,e);
       if(t>=0&&t<=len*len&&r>0)edge=mn(r,edge);
      }
     }
     if(edge>run+.8f&&edge<run+1.5f)run=edge;
    }
    f.b(entry,-.095f,-run*.5f+.41f,home?1.53f:3.81f,.129f,run+.91f,0xb7a990);
    plot(f.sub(0,.022f,0),type);
    if(!home){
     F q=f.sub(-half+1.44f,.022f,-.48f).item();
     if(seed%3==0)Props::bicycle(q,accent(seed));
     else if(seed%3==1)bench(q);
     else pot(q,.74f,teal,seed);
    }
   }
  }
 }
};
// Slatted trading booths. The open side, painted counter, striped awning,
// trays of wares and pitched roof are physical parts of a single booth.
static void kiosk(F f,const char* title,U c,int stock){
 f=f.item();
 f.b(0,-.087f,0,4.1f,.218f,3.18f,oak,wood);
 f.b(0,.131f,1.43f,4,2.79f,.154f,c,wood);
 for(int s=-1;s<=1;s+=2){
  f.b(s*1.94f,.131f,0,.147f,2.79f,2.9f,c,wood);
  f.b(s*1.91f,.131f,-1.49f,.178f,2.79f,.171f,cream,wood);
  for(int i=-4;i<=4;i++)f.b(s*2.022f,.14f,i*.31f,.048f,2.78f,.067f,cream,wood);
 }
 f.b(0,.131f,-1.39f,3.8f,.916f,.17f,c,wood);
 f.b(0,1.044f,-1.45f,4.19f,.12f,.81f,cream,wood);
 for(int i=-6;i<=6;i++){
  f.b(.31f*i,.14f,-1.49f,.051f,.898f,.04f,cream,wood);
  f.b(.337f*i,2.49f,-1.956f,.337f,.105f,1.311f,i&1?c:cream,wood);
  f.b(.337f*i,2.288f,-2.571f,.337f,.231f,.088f,i&1?c:cream,wood);
 }
 slope(f,0,2.9f,0,4.48f,1.03f,3.53f,4.47f,.11f,slate,wood);
 Marks::panel(f.sub(0,2.57f,-1.624f),title,4.08f,.615f,c);
 for(int j=0;j<3;j++){
  F shelf=f.sub(0,.91f+.59f*j,1.09f);
  shelf.b(0,0,0,3.81f,.073f,.56f,oak,wood);
  for(int i=-6;i<=6;i++){
   U hue=accent(stock*37+j*11+i/4);
   float h=.213f+.057f*((i+j+7)%4);
   shelf.b(i*.249f,.073f,0,.185f,h,.272f,hue,wood);
   shelf.b(i*.249f,.088f+h*.4f,-.138f,.179f,.092f,.025f,cream,wood);
  }
 }
 for(int j=-1;j<=1;j++){
  F tray=f.sub(1.12f*j,1.164f,-1.33f);
  tray.b(0,0,0,.97f,.073f,.561f,walnut,wood);
  for(int i=-2;i<=2;i++)tray.b(.166f*i,.071f,0,.146f,.136f,.39f,accent(stock*61+j+1),wood);
 }
}
static void court(int id,Villages::Parish p,int side){
 constexpr const char* trade[]={"APPLE PRESS","MARKET DAIRY","WREN CYCLES","LOOM AND WOOL","ELM NURSERY","FELL TIMBER"};
 constexpr U colour[]={0x9d442d,0x26627b,0xa2273b,0x633e67,0x417638,0x96602e};
 float z=side*54.f;
 Parish::reserve(p.x,p.z+z,23,15);
 Parish::reserve(p.x,p.z+side*47,4,60);
 p.road({{0,-side*11.f},{0,side*26.f},{0,z},{0,side*94.f}},3.25f,3);
 p.walk({{-21,z},{-9,z},{0,z},{12,z},{21,z}},3.04f);
 Villages::lawn(p.at(0,z),46,29,0xb3a37f);
 int face=side>0?2:0;
 F g=p.at(0,z,face,.02f);
 kiosk(g.sub(10,0,6),trade[id],colour[id],id);
 bench(g.sub(-8,0,-4,2).item());bench(g.sub(8,0,-4,2).item());
 Props::flags(g.sub(0,0,-8).item(),id);
 for(int s=-1;s<=1;s+=2){
  tree(g.sub(17*s,-.06f,-6).item(),id+s,1.44f);
  lantern(g.sub(20*s,-.06f,4).item());
 }
 // Openings align with both paths. Give the green a low perimeter,
 // with raised kitchen beds, fruit trees and a pair of market carts.
 for(int s=-1;s<=1;s+=2){
  for(int k=-1;k<=1;k+=2){
   F edge=g.sub(12.4f*s,0,13.52f*k).item();
   edge.b(0,0,0,18.9f,.62f,.488f,0x847b65,brick);
   for(int j=-7;j<=7;j++)edge.b(j*1.25f,.62f,0,1.228f,.118f,.538f,tint(stone,3*j),brick);
   F corner=g.sub(19.4f*s,0,9.5f*k).item();
   tree(corner,113+id*72+k+7*s,1.52f);
  }
  for(int j=0;j<3;j++){
   F bed=g.sub(s*(6.5f+3.22f*j),0,-9.99f).item();
   bed.b(0,0,0,2.3f,.289f,4.14f,oak,wood);
   bed.b(0,.289f,0,2.119f,.079f,3.96f,soil);
   for(int a=-1;a<=1;a++)for(int r=-2;r<=2;r++)
    bed.b(a*.61f,.368f,r*.77f,.44f,.29f+.055f*(hash(id+j+47*r+a)%4),.56f,tint(j==1?0x588043:0x406433,r*7),leaf);
  }
  Props::stall(g.sub(16*s,0,5.81f).item(),id+s);
 }
 F yard=g.sub(-10,0,6);
 if(id==0){
  Farmland::wagon(yard.item(),colour[id]);
  for(int i=-1;i<=1;i++)tree(yard.sub(i*5,-.05f,4).item(),i+37,.81f);
 }else if(id==1){
  Farmland::dairy(yard.item());Props::stall(yard.sub(-4,0,0).item(),id);
 }else if(id==2){
  for(int i=-2;i<=2;i++)Props::bicycle(yard.sub(i*1.51f,0,0,1).item(),accent(i+id));
 }else if(id==3){
  for(int i=-1;i<=1;i++){
   F reel=yard.sub(i*2.13f,0,0).item();
   for(int s=0;s<2;s++)reel.b(0,1.39f*s,0,1.63f,.129f,1.62f,oak,wood);
   for(int j=0;j<11;j++)reel.b(0,.128f+j*.115f,0,1.29f,.115f,1.31f,tint(accent(i),j%2?7:-7),wood);
  }
 }else if(id==4){
  for(int i=-3;i<=3;i++)for(int j=-1;j<=1;j++)pot(yard.sub(i*1.52f,0,j*1.41f).item(),.88f,Marks::tile,i+31*j);
 }else{
  for(int i=0;i<6;i++)for(int j=0;j<4;j++)yard.item().b(0,.269f*i,.41f*j,6.31f,.268f,.39f,tint(oak,4*i),wood);
  Farmland::gate(yard.sub(-5,0,0,1).item());
 }
}
static void parishes(){
 // Ashbury, Barford Market, Wrenford, Marlbridge, Elmwick, Crag Fell.
 // The two northern villages use the actual knots on their winding B-road.
 constexpr Bend pins[][9]={
  {{-114,0},{-104,41},{-70,64},{-29,70},{0,94},{41,104},{97,81},{119,44},{104,0}},
  {{-140,0},{-118,56},{-84,99},{-36,106},{0,94},{44,76},{76,74},{103,52},{128,0}},
  {{-119,0},{-99,54},{-75,74},{-48,104},{0,94},{49,108},{70,91},{84,41},{119,0}},
  {{-100,0},{-115,42},{-88,83},{-51,84},{0,94},{36,109},{93,106},{112,48},{100,0}},
  {{-95,0},{-111,59},{-90,100},{-54,105},{0,94},{41,76},{78,88},{103,52},{123,0}},
  {{-140,0},{-97,39},{-68,83},{-31,79},{0,94},{45,107},{103,86},{112,37},{128,0}}
 };
 for(int i=0;i<6;i++){
  int before=buildingN;
  bool north=i==1||i==5,town=i==1||i==3;
  float sign=i==0||i==3||i==5?-1:1;
  int side=i==2||i==3||i==5?-1:1;
  float x=3540*sign,z=north?-1920:i==0||i==4?1920:0;
  Road close={{},9,town?6.28f:4.71f};
  for(int j=0;j<9;j++)close.p[j]={x+sign*pins[i][j].x,z+side*pins[i][j].z};
  Road spine={{{3400*sign,z},{3486*sign,z+(north?21*sign:0)},{3572*sign,z-(north?19*sign:0)},{3668*sign,z},{3760*sign,z}},5,north?7.1f:10.f};
  close.lay();spine.lay(true);
  court(i,{x,z},side);
  Road back={{{3486*sign,spine.p[1].z},{3446*sign,z-57*side},{3482*sign,z-91*side},
    {3551*sign,z-84*side},{3622*sign,z-106*side},{3644*sign,z-66*side},{3668*sign,z}},7,5.31f};
  if(town)back.lay();
  spine.front(i,0);close.front(i,1);
  if(town)back.front(i,2);
  if(out)logline("HAVEN parish x=%.0f z=%.0f added_plots=%d",x,z,buildingN-before);
 }
}
#include "mersey_strand.inc"
#include "mersey_rows.inc"
static void generate(){
 int start=length,plots=buildingN,walks=Villages::footCount;
 parishes();strand();
 rows();
 if(out)logline("HAVEN parish and strand rows=%d plots=%d walks=%d",length-start,buildingN-plots,Villages::footCount-walks);
}
}
