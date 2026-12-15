// Kingshaven. All dimensions in metres. +Z is south in world space.
// World-space civil coordinates here, frontage-space authoring in shop recipes.
// Each interval names the first physical example of a catalogue object.
// The count pass never records examples. Capture ranges in the real map,
// including nested props like the crate and its pallet, before spatial indexing.
struct PropRange {int begin,end;};
static PropRange propRows[39];
struct PropTag {
 int id,first;
 explicit PropTag(int kind):id(kind),first(length){}
 ~PropTag(){if(out&&length>first&&!propRows[id].end)propRows[id]={firstRow+first,firstRow+length};}
};
#include "mersey_buildings.inc"
#include "mersey_marks.inc"
namespace Haven {
constexpr float sea=3480,river=60;
static V forestSpot;
static F site(float x,float z,int turn=0,float y=0){
 return F{merseyOrigin+V{x,y,z},1,0,0,0}.sub(0,0,0,turn);
}
static void block(float x,float y,float z,float w,float h,float d,U c,U mat=1){
 site(x,z).b(0,y,0,w,h,d,c,mat);
}
static float hill(float x,float z){
 float q=mx(ab(x-3520)-60,ab(z+3280)-60);
 float p=mx(ab(x+1740)-60,ab(z-1500)-60);
 return mx(0,mx(86-.274f*mx(0,q),26-.2f*mx(0,p)));
}
#include "mersey_curves.inc"
#include "mersey_ribbons.inc"
#include "mersey_land.inc"
#include "mersey_roads.inc"
#include "mersey_rail.inc"
#include "mersey_props.inc"
#include "mersey_districts.inc"
#include "mersey_quarters.inc"
#include "mersey_country.inc"
#include "mersey_grounds.inc"
#include "mersey_greens.inc"
#include "mersey_pastures.inc"
#include "mersey_freight.inc"
#include "mersey_closes.inc"
static void terrain(){
 banks();
 for(int j=-80;j<58;j++)for(int i=-88;i<88;i++){
  if(i>=-(j< -33?9:4)&&i<(j< -33?9:4))continue;
  float x=30+60*i,z=30+60*j;
  U s=hash(i*719+j*3571);
  bool central=ab(x)<1460&&ab(z)<1460;
  if(ab(x)>1420&&z+30>shore(x)-80){
   for(int c=-7;c<=7;c++){
    float u=x+4*c,end=shore(u),d=mn(60,end-z+30);
    if(d>.01f)block(u,-6,z-30+d*.5f,4,5.95f,d,end-z<85?0xd4be89:pasture(u,z));
   }
   continue;
  }
  bool beach=z>shore(x)-96&&x>60;
  bool centre=(ab(x+52)<705&&ab(z)<502)||(ab(x-1631)<273&&ab(z+3430)<181)||
    (ab(x+3110)<250&&ab(z+4048)<175)||(x< -225&&x> -1190&&z>2618&&z<3410);
  U ground=beach?0xd5bf89:centre?tint(0x968f85,int(s%11)-5):central?0x808953:pasture(x,z);
  // Cut the deep line out of the actual ground. Its roof and pavement
  // at access stairs are built independently, leaving a walkable opening.
  bool tube=(i==-6||i==-5)&&j>=-32&&j<40;
  if(tube){
   block(i==-6?-336:-264,-7.4f,z,48,7.35f,60,ground);
   if(i==-6){
    block(-300,-8.55f,z,24,1.2f,60,0x5f574a);
    bool stairs=(j%8==0);
    if(stairs){
     block(-295,-1,z,14,.95f,60,ground);
     block(-307,-1,z-14,10,.95f,32,ground);
     block(-307,-1,z+26,10,.95f,8,ground);
    }else block(-300,-1,z,24,.95f,60,ground);
   }
  }else block(x,-6,z,60,5.95f,60,tint(ground,int(s%7)-3));
  if(beach||tube)continue;
  if(z< -2050&&ab(x)<3960)upland(x,z);
  // Outer hill belts leave the through roads and village terraces at grade.
  if(ab(x)>3300&&ab(z)<2650&&ab(z)>270&&ab(ab(z)-1920)>210&&ab(ab(x)-4020)>190){
   // Eight-metre turf benches follow long, crossing ridgelines. Shade
   // changes by pasture, not by individual column. Keep roads at grade.
   for(int a=-3;a<=3;a++)for(int b=-3;b<=3;b++){
    float u=x+a*(60.f/7),v=z+b*(60.f/7);
    float edge=mn(mn(ab(u)-3300,ab(ab(u)-4020)-190),mn(ab(v)-270,ab(ab(v)-1920)-210));
    edge=mn(edge,Villages::cutting(u,v));
    float h=mn(mn(.216f*edge,.24f*(2650-ab(v))),53+29*sinf(u*.0037f)+17*cosf(v*.0048f)+7*sinf((u+v)*.014f));
    if(h<.21f)continue;
    U seed=hash(119*int(u)+743*int(v));
    if(Farmland::gradeBench(u,v,h)){if(seed%211==2)++fixture;continue;}
    block(u,-.053f,v,60.f/7,h,60.f/7,tint(0x798f47,int(s%15)-7));
    if(seed%211==2)tree(site(u,v,0,h-.053f).item(),seed%79,1.71f);
   }
  }
 }
 // Stepped limestone outcrops with turf ledges and a broad ascending walk.
 for(int k=0;k<2;k++){
  float x=k?-1740:3520,z=k?1500:-3280,height=k?26:86;
  for(int q=0;q<int(height);q++){
   float radius=60+(height-q-1)*3.45f;
   for(float t=-radius;t<radius;t+=5){
    float r=mx(0,ab(t)-60);
    float half=60+__builtin_sqrtf(mx(0,(radius-60)*(radius-60)-r*r));
    float offset=(radius-60)*(.077f*sinf(t*.042f)+.061f*cosf(t*.067f));
    float w=half*(1+.033f*cosf(t*.171f+q*.051f));
    block(x+offset,q-.05f,z+t+2.5f,2*w,1.f,mn(5.f,radius-t),tint(q%16<2?0x857e64:0x76854c,(q*17)%13));
   }
  }
  for(int j=0;j<int(height*5);j++)block(x,-.04f,z+60+(height*5-j)*.73f,4,.2f*(j+1),.78f,0xa99c82,0);
 }
}
}
#include "airport_interiors.inc"
static void generateHaven(){fixture=95000;for(auto& pair:propRows)pair={};Haven::terrain();Haven::roads();Haven::transport();Haven::city();Haven::neighbourhoods();Haven::embankment();Haven::seaside();Haven::grounds();Haven::greens();
 Haven::outfarms();Haven::fellWoods();Haven::marshalling();Haven::courtyard();Haven::freight();Haven::stationPlazas();
 Haven::bridgeheads();Haven::Sites::generate();Haven::Closes::generate();
 AirportRooms::kingshaven();
 if(out)logline("HAVEN elevations homes=%d duplicate=%d works=%d",Haven::houses,Haven::identical,Haven::repairs);
 if(out)logline("HAVEN total plots=%d details=%d",Haven::buildingN,Haven::detailRows);}
