// Included inside HighStreet. All dimensions use its local right/up/in frame.
// Retain the lot owner on *all* rows including garden furniture and roof work.
// The count pass and the emission pass must make exactly the same decisions.
namespace MerseyKit {
enum Form {
 Cottage,TwoBed,ThreeBed,TownHouse,Paired,Villa,Bungalow,Farmhouse,Manor,
 Council,DelBoy,Apartments,Lofts,Corner,Greggs,Tesco,Currys,Shell,Local,
 TeaRoom,Bistro,Chips,Charity,Agent,Garage,Practice,Tower,Sky,Hotel,
 Hospital,School,Police,Fire,Warehouse,Factory,Barn,Church,Rail,Terminal,Pier,Count
};
struct Spec {
 float half; int floors; float ground;
 U clay,band;const char* title;
};
static constexpr Spec plans[]={
 {4.06f,1,storey,0xd3c8aa,teal,""},
 {3.76f,2,storey,0xb36547,ox,""},
 {4.08f,2,storey,0x934130,navy,""},
 {4.32f,3,storey,0xc09764,iron,""},
 {4.78f,2,storey,0xab5036,walnut,""},
 {5.21f,2,storey,0xe2d6c0,teal,""},
 {5.76f,1,storey,0xb07b51,walnut,""},
 {5.38f,2,storey,0xb1a086,ox,""},
 {6.48f,3,storey,0xd7c3a2,slate,""},
 {6.11f,4,shopRise,0x97513a,0x325f65,"ROSE COURT"},
 {6.27f,16,shopRise,0xbdb7a6,0x615a4e,"NELSON HOUSE"},
 {5.91f,6,shopRise,0xd9d5cc,0x39454b,"THE QUAYS"},
 {6.42f,4,shopRise,0x8c4235,0x252d2c,"BOND LOFTS"},
 {5.11f,2,shopRise,0x9e513d,0x166848,"LONDIS"},
 {5.49f,2,shopRise,0xb58863,0x084b93,"GREGGS"},
 {6.49f,1,shopRise,0xab5a3a,0xf5f0df,"TESCO"},
 {6.51f,1,5.3f,0x828a94,0x502184,"CURRYS"},
 {5.31f,1,shopRise,0xd0cec4,0xffca1a,"SHELL"},
 {6.47f,2,shopRise,0x984232,0x174739,"THE FOX"},
 {5.65f,2,shopRise,0xb99177,0x7c2932,"COSTA"},
 {6.01f,2,shopRise,0xbaa384,0x183b39,"THE NET LOFT"},
 {5.19f,1,shopRise,0xa5604d,0x205477,"FISH AND CHIPS"},
 {5.33f,2,shopRise,0xb48159,0x468822,"OXFAM"},
 {5.44f,2,shopRise,0x99624e,0x173c63,"PEEL ESTATES"},
 {6.58f,1,5.52f,0x825345,0x274372,"QUAYSIDE MOT"},
 {5.66f,3,shopRise,0xb38d68,navy,"HART AND CO"},
 {6.19f,13,shopRise,0x626878,0x284453,"ATLANTIC"},
 {6.51f,40,shopRise,0x8194a0,0x203441,"ONE KINGSWAY"},
 {6.32f,6,shopRise,0xc89e6e,0x493039,"ROYAL HOTEL"},
 {6.52f,4,shopRise,0xd0cfcb,0x005eb8,"NHS  ST ANNES"},
 {6.29f,2,shopRise,0x9d513c,0x272e52,"TIDEMILL SCHOOL"},
 {5.93f,2,shopRise,0xbb9572,0x173973,"POLICE"},
 {6.54f,2,5.22f,0x9a5342,0xb32027,"FIRE STATION"},
 {6.61f,1,6.25f,0x825640,0x435457,"DOCK SHED 9"},
 {6.56f,1,6.16f,0x93432f,0x22434a,"MERSEY WORKS"},
 {6.02f,1,4.86f,0x9e7256,0x614637,""},
 {5.77f,1,6.54f,0xa5957a,0x49372b,"ST MARYS"},
 {6.37f,1,5.23f,0x9d5133,0x153e66,"KINGSHAVEN"},
 {6.55f,1,5.29f,0xb7c0c8,0x193959,"DEPARTURES"},
 {6.34f,1,4.82f,0xf0d29b,0xa02543,"PIER ARCADE"}
};
static_assert(sizeof(plans)/sizeof(*plans)==Count);
struct Plot {
 int t,n; Spec p; U trim; bool rich; bool shortYard=false;
 bool house()const{return t<=Manor;}
 bool tower()const{return t==Tower||t==Sky;}
 bool shed()const{return t==Garage||t==Fire||t==Warehouse||t==Factory||t==Barn;}
 bool pitched()const{
  return house()||t==Council||t==Lofts||t==Corner||t==Greggs||t==Local||
         (t>=TeaRoom&&t<=Agent)||t==Practice||t==Hotel||t==School||t==Police||
         t==Fire||t==Church||t==Barn||t==Rail;
 }
 float half()const{return p.half;}
 float height()const{return p.ground+(p.floors-1)*storey;}
 float setback()const{return house()?2.64f:t==Shell?6.16f:t==Local?2.025f:1.82f;}
 bool works()const{return house()&&(n%17==2||n%29==1);}
};
static Plot plot(int type,int seed,bool rich){
 int n=int(hash(U(seed)^U(type*197))%1000000)+11;
 Spec p=plans[type];
 // Use an independent seed stream for the skyline so width and height
 // vary separately, with identical envelopes in both levels of detail.
 if(type==Sky)p.floors=20+int(hash(U(seed)^2303u)%9);
 if(type==Tower)p.floors=10+int(hash(U(seed)^6601u)%5);
 if(type==Practice)p.floors=3+int(hash(U(seed)^914u)%3);
 if(type==Apartments)p.clay=n%4==0?0xac5941:n%4==1?0xc9aa7b:n%4==2?0xd4c2a5:0x9f674e;
 if(type==Council)p.clay=n%3?0x994a37:0xb78657;
 if(type==Practice)p.clay=n%3?0xbb935f:0x974631;
 if(type==Hospital)p.clay=0x9d5135;
 if(type==Currys)p.clay=0x885846;
 if(type==DelBoy)p.clay=n%2?0xb7afa2:0xbc9c87;
 // Branches keep the same stock and lettering. Their bay widths, joinery,
 // end displays and the state of the surrounding masonry follow the site.
 p.half+=.018f*(int(hash(n+27)%21)-10);
 p.clay=tint(p.clay,int(hash(n+97)%39)-19);
 if(type<=Manor&&n%4==1)p.clay=blendPaint(p.clay,accent(n+8),1);
 U trim=n%5==0?0x3a5149:n%5==1?0x463e38:n%5==2?cream:chalk;
 return {type,n,p,trim,rich};
}
#include "mersey_buildings_homes.inc"
#include "mersey_buildings_shops.inc"
#include "mersey_buildings_civic.inc"
#include "mersey_frontage.inc"
#include "mersey_buildings_roofs.inc"
#include "mersey_buildings_shell.inc"
#include "mersey_buildings_details.inc"
static void fit(F f,const Plot& a,int level,float h){
 int t=a.t,n=a.n+level*37;float r=a.half();
 if(a.house())homeRooms(f,a,level);
 else if(!level&&(t==Council||t==Apartments))residentialLobby(f,a);
 else if(!level&&a.tower())towerLobby(f,a);
 else if(t<=Lofts)apartment(f,a,level);
 else if(t<=Agent){
  if(!level)trading(f,a);
  else if(t==Agent)business(f,r,level);
  else apartment(f,a,level);
 }else if(a.shed())works(f,a,level);
 else publicRooms(f,a,level);
 if(!level)groundDetails(f,a);
 bool pendant=t==Local||t==Bistro||t==Church||(a.house()&&n%3);
 for(int j=-1;j<=1;j+=2)for(int i=0;i<2;i++){
  if(t==Sky&&level%4&&i)continue;
  float x=(r-1.19f)*.57f*j-.43f;
  mount(f.sub(x,0,i?7.49f:2.66f),h,pendant?brass:t==Hospital?0xd9f4ff:0xffe6c5,pendant);
 }
}
static void construct(F base,const Plot& a){
 F front=base.sub(0,0,a.setback());
 int t=a.t;float y=0,r=a.half();
 for(int level=0;level<a.p.floors;level++){
  F f=front.sub(0,y,0);f.group+=level;
  float rise=level?storey:a.p.ground,h=rise-.18f;
  U deck=t==Local||t==Church?0x8e5a40:t<Tesco||t==Hotel?0xb99976:0xc5c1b7;
  floorPlate(f,r,level&&a.rich,deck);
  envelope(f,a,level,h);
  if(a.rich){
   if(t==Fire&&!level)longFlight(f,r,rise);
   else stairs(f,r,rise,a.house()?oak:stone,level+1<a.p.floors,level!=0);
   fit(f,a,level,h);
  }
  y+=rise;
 }
 F top=front.sub(0,y,0);top.group+=a.p.floors;
 floorPlate(top,r,false,slate);
 skyline(top,a);
 if(a.house())yard(front,a);
 if(t==Shell)forecourt(base,a);
 if(t==Rail)platform(base,a);
}
}
static void merseyBuilding(F f,int type,int seed,bool rich){
 if(type<0||type>=MerseyKit::Count)return;
 MerseyKit::construct(f,MerseyKit::plot(type,seed,rich));
}
