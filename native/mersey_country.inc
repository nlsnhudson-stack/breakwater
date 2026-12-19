#include "mersey_villages.inc"
namespace Farmland {
struct Holding {float x,z,turnoff,bow;int yard;const char* name;};
// Vehicle access is measured off the live carriageway. The last two
// holdings join the small lanes beyond the turnpike instead.
static constexpr Holding farms[]={
 {2655,304,342,39,0,"ALDER FARM"}, {2909,604,591,-43,2,"HEATH END"},
 {-2606,456,344,38,1,"GABLE FARM"},
 {2472,-1290,-1204,28,3,"INGLE FOLD"},{-2802,-1239,-1296,-51,1,"MONKS DAIRY"},
 {2960,-1638,-1677,46,2,"HIGH TOR"},{-2494,-1662,-1600,25,3,"BECK FARM"},
 {2723,-511,-513,-58,1,"LOW MOOR"},{-2881,-649,-658,51,2,"ROSE FOLD"},
 {-2538,-307,-282,-34,3,"FIR BANK"},
 {2495,1261,1235,31,2,"PIKE END"},{-2822,1528,1587,-76,0,"MANOR FARM"},
 {2835,1619,1596,-63,1,"WINDY EDGE"},
 {2620,2375,2255,-31,3,"MEADOW BARN"},{-2654,2533,2429,49,2,"APPLE FARM"},
 {4562,-152,38,21,0,"NORTH FOLD"},{-4753,144,22,-27,1,"BANK FARM"}
};
struct Acre {float x,z,rx,rz,skew;int crop;};
// Endpoints of the old field strips drift with their boundaries. A mix
// of grazing, cut hay, root crops and grain survives between the woods.
static constexpr Acre acres[]={
 {2790,231,69,66,17,0},{2918,247,45,83,-13,3},{2426,213,116,73,21,1},
 {2575,492,159,73,-32,2},{2780,679,94,60,14,0},{3081,529,83,121,28,1},
 {-2790,335,69,112,30,2},{-2797,582,108,91,-26,0},{-2440,615,117,90,13,3},
 {-2487,225,103,69,-12,1},{-3132,491,84,166,-39,3},
 {2628,-1296,84,126,-17,0},{2362,-1461,83,72,10,2},{2783,-1744,92,57,-27,1},
 {3124,-1535,64,133,18,2},{-2965,-1188,85,87,21,3},{-2642,-1147,99,54,-27,0},
 {-2564,-1479,98,74,12,3},{-2646,-1691,70,81,22,0},{-2381,-1748,85,51,14,1},
 {2866,-549,74,146,-26,1},{2534,-358,109,97,-42,0},{2672,-764,99,56,12,3},
 {-3011,-681,50,91,-14,0},{-2691,-772,103,58,23,2},{-2685,-294,77,88,-29,1},
 {-2428,-450,91,59,14,3},{2732,1223,121,94,22,3},{2481,1410,118,74,-11,1},
 {3008,1659,99,111,-26,0},{2716,1735,82,56,16,2},{-2579,1324,136,87,-31,0},
 {-3012,1490,109,161,13,1},{-2688,1675,134,67,-26,3},
 {2412,2156,125,67,42,1},{2816,2422,109,131,21,0},{2501,2567,127,85,-17,3},
 {-2483,2310,148,110,-28,0},{-2846,2479,117,133,17,2},{-2517,2658,92,66,19,1},
 {4719,-153,81,63,-18,0},{4411,-169,47,63,14,1},{-4893,145,68,61,-16,3}
};
#include "mersey_husbandry.inc"
static void straw(F f,int layers,int seed){
 for(int i=0;i<layers;i++){
  float h=i*.746f;
  f.b(0,h,0,1.877f,.746f,1.057f,tint(0xc8a454,int(hash(i+seed)%27)-9),wood);
  for(int j=-1;j<=1;j+=2)f.b(j*.51f,h,0,.051f,.761f,1.089f,0x886336,wood);
 }
}
static void fieldEdge(V a,V b,U seed,bool stonework,int opening=0){
 int n=1+int(len(b-a)/4.9f);V v=(b-a)/n;
 F f=site(a.x,a.z);
 for(int i=0;i<n;i++){
  if(i%8==0)f=f.item();
  V p=a+v*i;
  if(opening&&i==n/2){
   if(clearance.clear(p+v*.5f,10))fieldGate(f,p,p+v,opening,seed);
   continue;
  }
  U h=hash(seed+97*i);
  bool gap=!clearance.clear(p+v*.5f,6.9f);
  if(!gap){
   if(stonework)drystone(f,p+V{0,.013f,0},p+v+V{0,.013f,0},h);
   else{
    chord(f,p,p+v,.86f,.473f,0x625b3a,1);
    V crown=p+V{0,.456f,0};
    chord(f,crown,crown+v,1.235f,.629f+.034f*(h%15),tint(0x4b6834,int(h%29)-16),leaf);
   }
  }
  if(h%23==5){
   // Suppressed trees still consume their original owner number.
   F t=site(p.x,p.z).item();
   if(gap||!clearance.clear(p,6.7f)||(opening&&ab(float(i-n/2))<=1))continue;
   float y=.76f+.04f*(h%8);
   t.b(0,-.08f,0,.461f,4.71f,.422f,walnut,wood);
   for(int k=-1;k<=1;k++)t.b(1.087f*k,3.15f+(!k?1.51f:0),.83f*k,3.26f*y,3.659f*y,3.91f*y,tint(0x4e7237,k*9),leaf);
  }
 }
}
static void cultivate(Acre a,int id){
 // A cross section through each strip gives a jogged headland and a
 // nearly straight plough line. Keep the crown and bank on the cut path.
 clearance.select(a);
 float lean=.135f*sinf(id*5.12f);
 auto end=[&](float u,int side){
  float z=a.z+a.rz*(.937f*side+lean*u-.106f*side*u*u+.034f*sinf(2.76f*u+id+side));
  float x=a.x+a.rx*u+a.skew*(z-a.z)/a.rz;
  return V{x,-.063f,z};
 };
 constexpr U soilColour[]={0xb7a058,0xb7a264,0x839b49,0x906f48};
 constexpr U cropColour[]={0xc5ab56,0xaf934f,0x7a9049,0x7c983c};
 int count=1+int(a.rx*.69f);
 float w=a.rx*2/count;
 for(int j=0;j<count;j++){
  float u=(j+.5f)*2/count-1;
  V lo=end(u,-1),hi=end(u,1);
  U mix=hash(643*j+id);
  float across=w*(hi.z-lo.z)/len(hi-lo);
  clearance.strips(lo,hi,[&](V start,V finish){
   chord(site(a.x,a.z),start,finish,across+.006f,.132f,tint(soilColour[a.crop],int(mix%7)-3),1);
   if(a.crop==2)return;
   float h=a.crop==1?.021f:a.crop==3?.232f:.509f;
   float cover=a.crop==1?.29f:a.crop==3?.63f:.84f;
   V margin=(finish-start)*.039f,lift={0,.13f,0};
   chord(site(a.x,a.z),start+margin+lift,finish-margin+lift,across*cover,h*(.93f+.017f*(mix%9)),tint(cropColour[a.crop],int(mix%15)-7),a.crop==1?1:leaf);
  });
 }
 for(int side=-1;side<=1;side+=2){
  bool stoneEnd=id>=100?side==1:id%5==0;
  for(int i=0;i<5;i++)fieldEdge(end(.4f*i-1,side),end(.4f*(i+1)-1,side),89*i+id,stoneEnd);
  bool gateSide=side==(id%2?1:-1);
  fieldEdge(end(float(side),-1),end(float(side),1),137*id+side,id>=100||a.crop==2||id%4==1,gateSide?-side:0);
 }
 if(a.crop==1)for(int i=0;i<7;i++){
  auto m=end(.69f*sinf(i*2.65f),-1);
  float d=a.rz*(1+.64f*cosf(i*3.63f));
  float x=m.x+a.skew*d/a.rz,z=m.z+d;
  F bale=site(x,z,i%2,.068f).item();
  if(clearance.clear({x,0,z},7.3f))straw(bale,1,i);
 }
}
// Wheelwright's cart, churn stand and a five-bar gate. Each body and
// each stack has its own physical owner separate from the house.
static void wagon(F f,U c){
 for(int i=-1;i<=1;i+=2){
  Props::wheel(f.sub(0,.04f,i*.889f),.51f);
  f.b(0,.531f,i*.89f,.113f,.13f,.174f,iron,metal);
  f.b(1.603f,.585f,i*.58f,3.39f,.135f,.137f,walnut,wood);
  f.b(3.072f,.01f,i*.58f,.125f,.606f,.123f,iron,metal);
  for(int j=-1;j<=1;j++)f.b(j*1.31f,.697f,i*.714f,.11f,.87f,.098f,walnut,wood);
  for(int j=0;j<3;j++)f.b(0,.781f+j*.282f,i*.641f,2.771f,.194f,.081f,c,wood);
 }
 f.b(0,.47f,0,.183f,.17f,1.854f,iron,metal);
 f.b(0,.668f,0,2.799f,.108f,1.431f,oak,wood);
 f.b(-1.331f,.757f,0,.136f,.753f,1.31f,c,wood);
 straw(f.sub(-.19f,.776f,0),1,24);
}
static void dairy(F f){
 for(int i=-1;i<=1;i+=2)for(int j=-1;j<=1;j+=2)
  f.b(i*.973f,-.048f,j*.343f,.166f,.67f,.182f,walnut,wood);
 f.b(0,.593f,0,2.37f,.124f,.986f,oak,wood);
 for(int i=-1;i<=1;i++){
  F t=f.sub(i*.69f,.717f,0).item();
  t.b(0,0,0,.449f,.5f,.442f,steel,metal);
  t.b(0,.49f,0,.38f,.094f,.378f,0x98adb4,metal);
  t.b(0,.573f,0,.271f,.159f,.267f,steel,metal);
  t.b(0,.727f,0,.347f,.05f,.339f,iron,metal);
  t.b(0,.77f,0,.144f,.061f,.056f,steel,metal);
  for(int j=-1;j<=1;j+=2)t.b(j*.232f,.376f,0,.087f,.092f,.174f,iron,metal);
 }
}
static void gate(F f){
 for(int i=-1;i<=1;i+=2){
  f.b(2.302f*i,-.083f,0,.253f,1.534f,.245f,walnut,wood);
  f.b(2.302f*i,1.45f,0,.271f,.094f,.278f,steel,metal);
  f.b(2.064f*i,.17f,0,.173f,1.138f,.183f,oak,wood);
  f.b(i*2.174f,.276f,0,.437f,.092f,.211f,iron,metal);
 }
 f.b(0,.187f,0,.138f,1.106f,.121f,walnut,wood);
 for(int i=0;i<5;i++)f.b(0,.167f+.259f*i,-.093f,4.235f,.121f,.081f,i==4?walnut:oak,wood);
 Marks::bar(f,{-2,.251f,.087f},{2,1.198f,.087f},.103f,0x976342,wood);
}
#include "mersey_farmstead.inc"
static void approach(Holding h){
 float s=h.x>0?1.f:-1.f;
 Drive d=drive(h);
 lane(d.p,d.n,h.x>4000?4.31f:h.x< -4000?4.41f:4.45f,1);
 if(ab(h.x)<4000){
  passingPlace(d,2,hash(int(h.x)));
  Bend start=d.p[0];
  // The opening into each lane is set behind the motorway shoulder.
  F board=site(start.x+33*s,start.z+8,s>0?1:3).item();
  for(int i=-1;i<=1;i+=2)board.b(.98f*i,-.086f,0,.153f,1.923f,.147f,walnut,wood);
  Marks::panel(board.sub(0,1.026f,0),h.name,2.76f,.743f,teal);
 }
}
static void farm(Holding h,int id){
 Villages::Parish p={h.x,h.z};
 approach(h);
 int s=h.x<0?-1:1;
 int house=70000+buildingN;
 float step=1.15f*(id%4);
 if(h.yard==0)p.homes({{0,-6,0,7},{20,-6-step,0,35},{-21,7+step,2,35}});
 if(h.yard==1)p.homes({{2,9+step,2,7},{-15,-12+step,0,35},{17,-11,0,35}});
 if(h.yard==2)p.homes({{-19,-9,0,7},{12,9,2,35},{19,-8-step,0,0}});
 if(h.yard==3)p.homes({{18,-9-step,0,7},{-17,11,2,35}});
 F door=h.yard==0?p.at(0,-6):h.yard==1?p.at(2,9+step,2):h.yard==2?p.at(-19,-9):p.at(18,-9-step);
 bootPorch(door.sub(0,.021f,0),house,id);
 shippon(h.yard==1?p.at(0,-15):p.at(0,17,2),id);
 Villages::lawn(p.at(0,0),71,27,0x9e9077,18);
 // Two gravel spurs meet the working doors, leaving the centre open
 // for the arriving vehicle. A stile and water trough border the paddock.
 p.road({{-24,1},{-8,-2},{4,0},{22,-2}},6,3);
 for(int i=-1;i<=1;i+=2){
  p.road({{i*17.f,-11},{i*17.f,11}},5.9f,3);
  p.boundary({{-39.f*s,i*4.f},{-40.f*s,i*22.f},{-26.f*s,i*37.f},{-1,i*34.f},{29.f*s,i*31.f},{39.f*s,i*18.f},{39.f*s,i*2.36f}},true);
 }
 gate(p.at(39*s,0,1).item());
 if(h.yard==0||h.yard==3){
  p.boundary({{-32,-8},{-29,-25},{-19,-28},{-8,-26}},false);
  p.trees({{-34,-16},{-32,-24},{-27,-30},{-11,-30},{-5,-28},{12,-28},{31,-20},{29,18},{10,29},{-12,29},{-33,21}});
 }else{
  p.boundary({{-31,11},{-30,24},{-22,29},{-14,29}},false);
  p.trees({{-36,9},{-35,15},{-22,32},{2,31},{18,28},{34,15},{30,-25},{12,-28},{-7,-26},{-23,-30}});
 }
 F trough=p.at(33*s,5).item();
 trough.b(0,-.055f,0,2.714f,.213f,1.263f,stone,brick);
 trough.b(0,.141f,0,2.619f,.276f,1.19f,0x699092,pane);
 for(int i=-1;i<=1;i+=2){
  trough.b(i*1.285f,.151f,0,.144f,.41f,1.217f,stone,brick);
  trough.b(0,.151f,i*.576f,2.659f,.41f,.11f,stone,brick);
 }
 if(h.yard!=1)wagon(p.at(h.yard==2?-8:6,7,0,.026f).item(),id%2?ox:teal);
 if(h.yard==1||h.yard==0)dairy(p.at(-9,h.yard==0?-5:6).item());
 for(int j=0;j<5;j++){
  straw(p.at((h.yard==1?27:-26)+j*1.16f,h.yard==1?8:-5,1,.038f).item(),1+hash(37*id+j)%3,j);
 }
}
// Stretches of broadleaf coppice with open glades are interleaved with
// smaller stands of dark spruce. Use actual stems and separate crown tiers.
static void woods(){
 // Keep stems apart where two stands join. The scratch grid is reset
 // on each pass so the counts match the emitted geometry.
 U occupied[2][1300][9]={};
 for(int i=0;i<264;i++){
  U h=hash(2548*i+7);
  float s=i%2?-1.f:1.f;
  float x=s*(2325+h%914),z=int(hash(h)%4500)-1800;
  if(ab(z)<97||ab(z-1920)<182||ab(z-840)<98||ab(z-960)<104||ab(z+960)<105)continue;
  float rx=61.f+hash(h+63)%53,rz=59.f+hash(h+51)%67,skew=.0043f*(int(h%155)-74);
  for(int j=0;j<253;j++){
   U r=hash(h+j*43);
   float a=j*2.399963f+.001f*(h%3700);
   float t=__builtin_sqrtf((j+.25f)/253.f)*(.89f+.12f*sinf(3*a)+.07f*cosf(5*a));
   float u=x+t*(rx*cosf(a)+rz*skew*sinf(a))+.13f*(int((r>>12)%23)-11);
   float v=z+t*rz*sinf(a)+.09f*(int((r>>23)%23)-11);
   if(ab(u)<2247||ab(u)>3284||ab(v-1920)<125||ab(v-840)<61||ab(v-960)<87||ab(v+960)<87||ab(v)<89||ab(v+1920)<96)continue;
   bool clear=true;
   for(auto& f:farms)if(u*f.x>0&&ab(u)<ab(f.x)+59&&ab(v-f.z)<ab(f.z-f.turnoff)+ab(f.bow)+57){clear=false;break;}
   if(!clear)continue;
   for(auto& b:acres)if(ab(v-b.z)<b.rz+4&&ab(u-b.x-b.skew*(v-b.z)/b.rz)<b.rx+5){clear=false;break;}
   if(!clear||((u-2603)*(u-2603)*.2f+(v-201)*(v-201)<2750))continue;
   int ix=fl((ab(u)-2230)/3.81f),iz=fl((v+1940)/3.81f);
   auto& mask=occupied[u<0];
   for(int q=ix-1;q<=ix+1;q++)for(int w=iz-1;w<=iz+1;w++)
    if(mask[w][q>>5]&(1u<<(q&31)))clear=false;
   if(!clear)continue;
   mask[iz][ix>>5]|=1u<<(ix&31);
   float size=1.273f+.0124f*(r%128);
   bool fir=h%7<=1||r%23==8;
   F f=site(u,v).item();
   f.b(0,-.098f,0,.371f*size,(fir?5.784f:4.459f)*size,.393f*size,r%7?0x594337:0xb8ac9a,wood);
   for(int k=0;k<5;k++){
    float angle=k*1.257f+.017f*(r%173),w=(fir?2.42f-k*.372f:2.084f+.014f*((r+k)%53))*size;
    float xk=k&&!fir?size*cosf(angle):0,zk=k&&!fir?size*sinf(angle):0;
    float y=fir?1.963f+k*.993f:k?2.479f+.147f*k:4.087f;
    f.b(xk,y*size,zk,w,fir?1.464f*size:w*.978f,w,tint(fir?0x294e36:h%3==1?0x597338:0x406531,int((r+k*7)%33)-11),leaf);
   }
   ++forestN;
   if(out&&forestN==1244)forestSpot=f.o;
  }
 }
}
}
static void countryside(){
 Villages::places();
 Villages::rise(site(2603,201),101,48,9.21f,157);
 int i=0;
 Farmland::clearance.survey();
 for(auto& a:Farmland::acres)Farmland::cultivate(a,++i);
 i=0;
 for(auto& h:Farmland::farms)Farmland::farm(h,i++);
 Farmland::woods();
 if(out)logline("HAVEN forest=%d total buildings=%d",forestN,buildingN);
}
