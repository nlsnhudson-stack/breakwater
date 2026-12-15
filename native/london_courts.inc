// Small communal spaces on the existing estate paving. Included in HighStreet
// after Infill. Nothing below changes an address, raises a road or moves a tree.
namespace Courts {
using Infill::mark;
using Infill::scan;
enum Use {Play,Hoops,Bays,Orchard,Garden,Cycles,Seat,Uses};
struct Size {float w,d;};
constexpr Size size[Uses]={{5.1f,3.65f},{6.4f,3.95f},{4.3f,3.2f},
 {4.42f,2.12f},{3.1f,1.52f},{2.61f,1.34f},{2.1f,.72f}};
static F sample[Uses],aprons[12000];
static int total[Uses];
static void reserveParking(); // defined after actors.inc

static void bench(F f,U c){
 for(int s=-1;s<=1;s+=2){
  f.b(.714f*s,0,0,.104f,.41f,.412f,iron,metal);
  f.b(.714f*s,.4f,.22f,.067f,.48f,.069f,iron,metal);
  f.b(.714f*s,.42f,-.178f,.056f,.207f,.056f,iron,metal);
  f.b(.714f*s,.62f,0,.058f,.053f,.434f,iron,metal);
 }
 for(int i=-1;i<=1;i++)f.b(0,.41f,i*.148f,1.795f,.063f,.131f,c,wood);
 for(int i=0;i<2;i++)f.b(0,.571f+i*.174f,.159f,1.795f,.151f,.064f,c,wood);
}
static void tree(F f,U h){
 // Brick seat edge around a raised bed with underplanting.
 U brickwork=(h&1)?0x9e5841:0x96674f;
 f.b(0,0,0,1.91f,.32f,1.91f,brickwork,brick);
 f.b(0,.32f,0,1.99f,.074f,1.99f,stone,brick);
 f.b(0,.394f,0,1.68f,.044f,1.68f,soil,1);
 f.b(0,.438f,0,.246f,2.75f,.254f,walnut,wood);
 U leafage=(h%5==1)?0x87603b:(h%5==3)?0x597342:0x62823b;
 for(int i=0;i<4;i++){
  F a=f.sub(0,0,0,i);
  a.b(.28f,.438f,.54f,.969f,.361f,.472f,tint(0x496036,i*6),leaf);
  a.b(.18f,.795f,.55f,.408f,.083f,.261f,h&2?0xe69358:0xb580af,leaf);
  a.b(.374f,1.74f+i*.205f,0,.692f,.163f,.174f,walnut,wood);
  a.b(.624f,1.855f+i*.205f,0,.176f,.968f,.163f,walnut,wood);
  a.b(.904f,2.522f+i*.125f,.253f,1.36f,1.018f,1.77f,tint(leafage,i*4-14),leaf);
  a.b(1.08f,3.54f+i*.125f,.253f,.781f,.359f,1.024f,tint(leafage,i*4),leaf);
 }
 f.b(0,3.165f,0,2.18f,1.167f,2.12f,leafage,leaf);
 f.b(.174f,4.33f,.1f,1.33f,.423f,1.425f,tint(leafage,14),leaf);
}
static void bed(F f,U h){
 f.b(0,0,0,1.62f,.396f,.874f,h&2?0x845441:0x476152,wood);
 f.b(0,.396f,0,1.684f,.068f,.925f,oak,wood);
 f.b(0,.464f,0,1.556f,.03f,.79f,soil,1);
 for(int s=-1;s<=1;s+=2){
  f.b(.685f*s,0,-.444f,.062f,.41f,.056f,iron,metal);
  f.b(.34f*s,.494f,0,.72f,.305f,.746f,tint(0x4e7438,int(h%10)*s),leaf);
 }
 constexpr U flowers[]={0xf1c956,0xc85560,0xb493c2,0xe8dac0};
 for(int k=-2;k<=2;k++)f.b(.282f*k,.795f,(k%2)*.195f,.191f,.139f,.176f,flowers[(h+(k&1))%4],leaf);
}
static void cycles(F f){
 // Rain shelter, translucent roof and back screen, steel Sheffield stands.
 f.b(0,0,0,4.93f,.045f,2.45f,0x938f83,brick);
 for(int s=-1;s<=1;s+=2){
  f.b(s*2.286f,.045f,.997f,.117f,2.229f,.117f,teal,metal);
  f.b(s*2.286f,2.18f,0,.114f,.098f,2.48f,teal,metal);
  f.b(0,2.216f,s*1.152f,4.96f,.118f,.122f,teal,metal);
 }
 f.b(0,.343f,.988f,4.56f,1.87f,.053f,glass,pane);
 f.b(0,1.126f,.959f,4.56f,.099f,.042f,teal,metal);
 f.b(0,2.28f,0,5.08f,.079f,2.53f,glass,pane);
 for(int i=-2;i<=2;i++){
  f.b(i*.918f,2.22f,0,.073f,.067f,2.31f,steel,metal);
  for(int s=-1;s<=1;s+=2)f.b(i*.893f,.045f,-.172f+s*.447f,.064f,.815f,.065f,iron,metal);
  f.b(i*.893f,.856f,-.172f,.064f,.065f,.951f,iron,metal);
 }
}
static void play(F f,U c){
 // Two swings, a low stepper trail and a hopscotch lane on rubber tiles.
 for(int i=-2;i<=2;i++)for(int j=-1;j<=1;j++)
  f.b(2*i,0,2.36f*j,2,.058f,2.36f,((i+j)&1)?0x577f78:0x517a73,lit);
 f=f.sub(0,.058f,0);
 F swing=f.sub(-2.22f,0,.82f);
 for(int s=-1;s<=1;s+=2){
  swing.b(1.94f*s,0,0,.168f,2.51f,.168f,brass,metal);
  swing.b(1.94f*s,0,0,.256f,.21f,.262f,iron,metal);
  swing.b(.872f*s,.517f,0,.578f,.082f,.344f,c,lit);
  for(int t=-1;t<=1;t+=2)swing.b(.872f*s+t*.262f,.591f,0,.036f,1.92f,.036f,steel,metal);
 }
 swing.b(0,2.506f,0,4.226f,.181f,.183f,c,metal);
 for(int i=0;i<6;i++){
  float x=1.021f+1.29f*(i%3),z=.63f+(i/3)*1.34f,y=.141f+.091f*((i+1)%3);
  f.b(x,0,z,.437f,y,.432f,walnut,wood);
  f.b(x,y,z,.528f,.061f,.528f,i%2?brass:c,lit);
 }
 for(int i=-3;i<=3;i++){
  int n=(i&1)?0:1;
  for(int k=-n;k<=n;k+=2){
   f.b(1.71f+i*.556f,0,-1.713f+k*.284f,.518f,.015f,.511f,cream,lit);
   f.b(1.71f+i*.556f,.015f,-1.713f+k*.284f,.449f,.012f,.437f,k?brass:c,lit);
  }
 }
 bench(f.sub(-3.29f,0,-2.88f,2),oak);
}
static void court(F f,U c){
 // A small estate ball court. Open touchlines and two rebound walls.
 for(int i=-2;i<=2;i++)
  f.b(2.5f*i,0,0,2.5f,.047f,7.71f,ab(i)==2?0x975341:0x47756d,lit);
 f=f.sub(0,.047f,0);
 f.b(0,0,0,.078f,.014f,6.85f,chalk,lit);
 for(int s=-1;s<=1;s+=2){
  f.b(0,0,s*3.42f,11.09f,.014f,.077f,chalk,lit);
  F a=f.sub(0,0,0,s==1?0:2);
  a.b(5.52f,0,0,.078f,.014f,6.85f,chalk,lit);
  a.b(2.51f,0,0,.076f,.014f,2.87f,chalk,lit);
  for(int t=-1;t<=1;t+=2){
   a.b(4,0,1.431f*t,3.02f,.014f,.076f,chalk,lit);
   a.b(5.966f,0,t*2.62f,.101f,1.415f,.108f,teal,metal);
  }
  for(int i=0;i<5;i++)a.b(5.966f,.073f+.273f*i,0,.076f,.227f,5.218f,teal,metal);
  a.b(5.966f,0,0,.136f,3.11f,.147f,iron,metal);
  a.b(5.622f,2.861f,0,.703f,.131f,.13f,iron,metal);
  a.b(5.212f,2.451f,0,.132f,.962f,1.622f,chalk,metal);
  a.b(5.134f,2.572f,0,.042f,.462f,.66f,c,metal);
  a.b(5.111f,2.628f,0,.027f,.347f,.542f,chalk,metal);
  for(int k=-1;k<=1;k+=2){
   a.b(4.847f,2.55f,.233f*k,.606f,.052f,.052f,red,metal);
   a.b(4.845f+k*.275f,2.55f,0,.052f,.052f,.49f,red,metal);
   for(int j=-1;j<=1;j++)a.b(4.845f+j*.19f,2.288f,.233f*k,.022f,.263f,.022f,chalk,lit);
  }
 }
}
static void parking(F f){
 for(int i=-1;i<=1;i++){
  f.b(i*2.715f,0,0,2.715f,.045f,6.23f,0x505655,lit);
  f.b(i*2.715f,.045f,2.36f,1.695f,.139f,.17f,stone,brick);
  for(int j=-1;j<=1;j+=2)f.b(i*2.715f+.536f*j,.181f,2.36f,.24f,.016f,.173f,brass,lit);
 }
 for(int i=-3;i<=3;i+=2)f.b(i*1.339f,.045f,0,.084f,.017f,5.874f,chalk,lit);
 f.b(0,.045f,2.91f,8.04f,.017f,.081f,chalk,lit);
 f.b(3.838f,.045f,2.61f,.079f,2.031f,.083f,steel,metal);
 f.b(3.838f,1.608f,2.537f,.614f,.649f,.087f,0x205382,metal);
 f.text("P",3.838f,1.723f,2.485f,.42f,chalk);
}
static void build(F f,Use use,U h){
 U c=h&1?0xc44f39:0x2f6485;
 if(use==Play)play(f,c);
 if(use==Hoops)court(f,c);
 if(use==Bays)parking(f);
 if(use==Orchard){
  for(int s=-1;s<=1;s+=2)tree(f.sub(2.62f*s,0,0),h+s);
  bench(f.sub(0,0,.69f),oak);bench(f.sub(0,0,-.69f,2),oak);
 }
 if(use==Garden){
  bed(f.sub(0,0,.815f),h);bench(f.sub(0,0,-.081f),h&4?oak:teal);
  for(int s=-1;s<=1;s+=2)bed(f.sub(s*2.31f,0,.141f,s),h+s);
 }
 if(use==Cycles)Courts::cycles(f);
 if(use==Seat){bed(f.sub(-1.14f,0,0),h);bench(f.sub(1.017f,0,0),h&4?oak:teal);}
}

// The actor system starts after the city. Read just the route tables and
// actor indices now so the reservations also cover unmarked access paths.
static void paths(bool checkGreens){
 struct Route {U first,count;float duration,radius;V centre;};
 struct Key {V p;float t;};
 struct Actor {U route,kind,rgb,seed;float start;};
 H file=openf("actors.bin");U h[8];
 if(!valid(file)||!get(file,h,sizeof h)||h[0]!=0x31414e4c||h[1]!=2||
    h[2]>100000||h[3]>2000000||h[4]>150000||h[6]>h[4])fail("London courtyard routes");
 auto r=make<Route>(h[2]);auto k=make<Key>(h[3]);auto a=make<Actor>(h[6]);
 if(!get(file,r,h[2]*sizeof(Route))||!get(file,k,h[3]*sizeof(Key))||
    !get(file,a,h[6]*sizeof(Actor)))fail("London courtyard path data");
 closef(file);
 auto traffic=make<B>(h[2]);
 for(U i=0;i<h[6];i++)if(a[i].route<h[2])traffic[a[i].route]=1;
 for(U i=0;i<h[2];i++){
  auto route=r[i];float gap=traffic[i]?4.35f:.93f;
  if(!route.count||Q(route.first)+route.count>h[3])fail("London courtyard route index");
  V from=k[route.first+route.count-1].p;
  for(U j=0;j<route.count;j++){
   V to=k[route.first+j].p,d=to-from;
   if((from.y> -1||to.y> -1)&&(from.y<6||to.y<6)){
    // Bound the entire swept segment, subdividing diagonals for tighter fits.
    int n=1+int(mn(ab(d.x),ab(d.z))*.73f);
    for(int t=0;t<n;t++){
     V p=from+d*((t+.5f)/n);
     if(checkGreens){
      // Keep the same actor routes clear when selecting park furniture.
      // Test the proposed footprints before the final plots are emitted.
      float pad=traffic[i]?1.59f:.44f;
      Greens::nearby(p.x,p.z,pad+.5f*ab(d.x)/n,pad+.5f*ab(d.z)/n,[](Greens::Plot& plot){
       plot.blocked=true;
       return false;
      });
     }
     mark(p.x,p.z,gap+.5f*ab(d.x)/n,gap+.5f*ab(d.z)/n,checkGreens?253:255);
    }
   }
   from=to;
  }
 }
 dealloc(traffic);dealloc(a);dealloc(k);dealloc(r);
}
static void survey(int count){
 Infill::plan=make<B>(Infill::width*Infill::width);
 for(int i=0;i<count;i++){
  const Box& b=boxes[i];V p=b.p,h=ext(b);float top=p.y+h.y;
  if(p.y-h.y>5.24f||top<-.002f||ab(p.x)-h.x>3990||ab(p.z)-h.z>3600)continue;
  // Raised pavement strips have a half-cell edge that can overhang a
  // lower courtyard. Preserve the entire strip as a pedestrian route.
  if(!b.group&&b.flags==0&&b.rgb!=0xb5ac9c&&top>=.101f&&top<.246f&&h.x>1.9f&&h.z>1.9f){
   // Only wholly supported cells on broad estate slabs, millimetre heights.
   mark(p.x,p.z,h.x-.999f,h.z-.999f,B(1+fl(top*1000+.5f)));
   continue;
  }
  if(!b.group&&b.flags==1&&top<.1f)continue;
  float gap=b.group?1.32f:(b.flags&255)==2?1.74f:.42f;
  mark(p.x,p.z,h.x+gap,h.z+gap,255);
 }
 for(auto& s:ClutterHouses::shops)mark(s.x,s.z,4.8f,4.8f,255);
 for(auto& p:ClutterHouses::landmarks)mark(p.x,p.z,p.radius,p.radius,255);
 for(auto& a:ClutterHouses::ownerStats)if(a.rows&&a.doorRow>=0){
  Box b=boxes[a.doorRow];bool x=b.s.x<b.s.z;
  mark(b.p.x,b.p.z,x?6:1.45f,x?1.45f:6,255);
 }
 paths();
 reserveParking();
}
static bool propose(F f,Use use,U h){
 float w=f.dx?size[use].w:size[use].d,d=f.dx?size[use].d:size[use].w;
 V p=f.o;if(ab(p.x)+w>=3980||ab(p.z)+d>=3575)return false;
 int l=scan(p.x-w),r=scan(p.x+w),t=scan(p.z-d),b=scan(p.z+d);
 int y=Infill::plan[t*Infill::width+l];
 if(!y||y==255)return false;
 for(int j=t;j<=b;j++)for(int i=l;i<=r;i++)if(Infill::plan[j*Infill::width+i]!=y)return false;
 // Parking may only face a wide unobstructed run of the same estate paving.
 if(use==Bays){
  V q=f.at(0,0,-5.56f);float a=f.dx?4.1f:2.33f,c=f.dx?2.33f:4.1f;
  for(int j=scan(q.z-c);j<=scan(q.z+c);j++)for(int i=scan(q.x-a);i<=scan(q.x+a);i++)
   if(Infill::plan[j*Infill::width+i]!=y)return false;
  if(total[Bays]>=12000)fail("London parking ledger");
  aprons[total[Bays]]=f;
  mark(q.x,q.z,a,c,255);
 }
 f.o.y=(y-1)*.001f;
 mark(p.x,p.z,w+2.94f,d+2.94f,255);
 build(f,use,h);if(!total[use]++)sample[use]=f;
 return true;
}
static bool plot(F side,float frontage,Use use,U seed){
 for(int rot=0;rot<2;rot++)for(int lane=0;lane<7;lane++){
  float offset=lane==0?0:lane==1?-.53f:lane==2?.53f:lane==3?-.97f:lane==4?.97f:lane==5?-1.4f:1.4f;
  for(int i=0;i<9;i++){
   float distance=(rot?size[use].w:size[use].d)+1.94f+i*1.686f;
   if(propose(side.sub(frontage*offset,0,-distance,2+rot),use,seed))return true;
  }
 }
 return false;
}
static void address(F f,float half,float depth,U id,int stop){
 U h=hash(id+1099);
 int remaining=2;
 for(int k=0;k<4&&length<stop;k++){
  int j=k==0?0:1+(k-1+h%3)%3;
  F side=j==0?f:j==2?f.sub(0,0,depth,2):f.sub(j==1?-half:half,0,depth*.5f,j);
  float wide=(j&1)?depth*.5f:half;
  U key=hash(h+j);
  Use use=Use(key%4);
  if(plot(side,wide,use,key)||(use!=Orchard&&plot(side,wide,Orchard,key))||
     plot(side,wide,Use(Garden+(key>>9)%2),key)||plot(side,wide,Seat,key)){
   if(!--remaining)return;
  }
 }
}
}
static void londonCourts(int originalCount){
 using namespace Courts;
 int start=length,stop=(start+320000<londonCapacity?start+320000:londonCapacity)-192;
 for(int& n:total)n=0;
 Courts::survey(originalCount);
 // New lots begin with a full foundation and a front-door access strip.
 for(int i=londonLots;i+1<originalCount&&length<stop;i++){
  const Box& b=boxes[i];U id=b.group/100;
  if(id<92000||id>=94000||(i>londonLots&&boxes[i-1].group/100==id))continue;
  V v=boxes[i+1].p-b.p;int turn=ab(v.x)>ab(v.z)?(v.x<0?1:3):(v.z<0?2:0);
  F f=F{b.p,1,0,0,street}.sub(0,0,0,turn);
  float d=f.dx?b.s.z:b.s.x;
  address(f.sub(0,0,-.5f*d),.5f*(f.dx?b.s.x:b.s.z),d,id,stop);
 }
 // Visit original addresses in a permutation, spreading the budget citywide.
 for(int i=0;i<18000&&length<stop;i++){
  int id=1000+i*4513%18000;
  const auto& a=ClutterHouses::ownerStats[id];
  if(!a.rows||a.doorRow<0||a.hi.y<3)continue;
  Box door=boxes[a.doorRow];V c=(a.lo+a.hi)*.5f;
  bool x=door.s.x<door.s.z;
  int turn=x?(door.p.x<c.x?1:3):(door.p.z<c.z?2:0);
  float d=x?a.hi.x-a.lo.x:a.hi.z-a.lo.z,w=x?a.hi.z-c.z:a.hi.x-c.x;
  if(w<2||w>65||d>95)continue;
  F f=F{c,1,0,0,street}.sub(0,0,0,turn);
  address(f.sub(0,0,-.5f*d),w,d,id,stop);
 }
 dealloc(Infill::plan);Infill::plan=nullptr;
 if(length-start>320000)fail("London courtyard budget");
 logline("LONDON COURTS rows=%d play=%d hoops=%d parking=%d trees=%d gardens=%d shelters=%d seats=%d",
         length-start,total[Play],total[Hoops],total[Bays],total[Orchard],total[Garden],total[Cycles],total[Seat]);
}
