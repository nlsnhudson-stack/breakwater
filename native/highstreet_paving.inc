// Smaller objects get independent owners. A fallen lamppost therefore never
// brings down the shop next to it or hovers because a neighbour is intact.
static void phone(F a){
 a.b(0,0,0,1.08f,.107f,1.086f,iron,metal);
 a.b(0,.108f,0,1.028f,.114f,1.024f,red,metal);
 for(int i=-1;i<=1;i+=2)for(int j=-1;j<=1;j+=2)a.b(i*.462f,.199f,j*.462f,.116f,2.101f,.117f,red,metal);
 for(int i=0;i<4;i++){
  F f=a.sub(0,0,0,i).sub(0,0,-.467f);
  f.b(0,.199f,0,.824f,.218f,.101f,red,metal);
  f.b(0,.417f,0,.821f,1.731f,.041f,glass,pane);
  f.b(0,2.107f,0,1.011f,.188f,.104f,cream,lit);
  f.text("TELEPHONE",0,2.148f,-.071f,.102f,ink,1.13f,wood);
  for(int j=-1;j<=1;j+=2)f.b(j*.24f,.416f,-.022f,.044f,1.761f,.039f,red,metal);
  for(int j=0;j<=8;j++)f.b(0,.416f+j*.207f,-.044f,.831f,.043f,.067f,red,metal);
 }
 a.b(0,2.293f,0,1.135f,.107f,1.135f,red,metal);
 slope(a,0,2.4f,0,1.11f,.131f,1.11f,.783f,.783f,red,metal);
 slope(a,0,2.53f,0,.787f,.073f,.787f,.387f,.386f,red,metal);
 a.b(.371f,.944f,-.544f,.048f,.247f,.066f,brass,metal);
 a.b(0,1.107f,.316f,.452f,.615f,.227f,steel,metal);
 a.b(-.178f,1.206f,.191f,.079f,.318f,.088f,ink,metal);
 for(int j=-1;j<=1;j+=2)a.b(-.178f,1.319f+j*.124f,.158f,.124f,.075f,.077f,ink,metal);
}
static void refuse(F f,bool domestic,U c){
 if(domestic){
  f.b(0,.049f,0,.492f,.348f,.504f,c,wood);
  f.b(0,.394f,0,.551f,.507f,.564f,c,wood);
  f.b(0,.899f,0,.618f,.063f,.624f,tint(c,13),wood);
  f.b(0,.961f,.181f,.349f,.023f,.071f,iron,wood);
  f.b(0,.623f,-.286f,.192f,.125f,.017f,stone,wood);
  f.b(0,.863f,.324f,.571f,.042f,.061f,ink,metal);
  for(int i=-1;i<=1;i+=2){
   f.b(i*.253f,0,.215f,.063f,.196f,.19f,ink,wood);
   f.b(i*.279f,.052f,.215f,.036f,.092f,.091f,steel,metal);
  }
 }else{
  f.b(0,0,0,.511f,.826f,.496f,iron,metal);
  for(int i=-1;i<=1;i+=2)f.b(i*.212f,.823f,0,.069f,.219f,.482f,iron,metal);
  f.b(0,1.041f,0,.546f,.067f,.532f,ink,metal);
  slope(f,0,1.106f,0,.526f,.089f,.532f,.427f,.427f,iron,metal);
  for(int j=0;j<2;j++)f.b(0,.172f+j*.526f,0,.522f,.026f,.508f,brass,metal);
  f.text("BIN",0,.45f,-.261f,.099f,brass,1,wood);
 }
}
static void bench(F f){
 for(int j=-1;j<=1;j+=2){
  f.b(j*.731f,0,0,.084f,.442f,.453f,iron,metal);
  f.b(j*.73f,.436f,.211f,.067f,.473f,.067f,iron,metal);
  f.b(j*.832f,.422f,-.137f,.04f,.259f,.041f,iron,metal);
  f.b(j*.832f,.68f,0,.075f,.05f,.49f,iron,metal);
 }
 for(int k=0;k<4;k++)f.b(0,.437f,(k-1.5f)*.131f,1.963f,.052f,.116f,tint(oak,k*6),wood);
 for(int k=0;k<3;k++)f.b(0,.557f+k*.128f,.173f,1.94f,.1f,.063f,tint(oak,k*4),wood);
}
static void cycles(F f){
 for(int k=0;k<4;k++){
  F a=f.sub((k-1.5f)*.808f,0,0,1).item();
  for(int j=-1;j<=1;j+=2){
   a.b(j*.366f,0,0,.051f,.699f,.052f,steel,metal);
   a.b(j*.34f,.694f,0,.071f,.065f,.052f,steel,metal);
  }
  a.b(0,.746f,0,.653f,.052f,.052f,steel,metal);
 }
}
static void lantern(F f){
 f.b(0,0,0,.312f,.607f,.31f,iron,metal);
 f.b(0,.607f,0,.243f,.51f,.241f,iron,metal);
 f.b(0,1.11f,0,.135f,4.072f,.135f,iron,metal);
 for(int i=0;i<3;i++)f.b(0,.544f+i*2.166f,0,.221f,.065f,.224f,brass,metal);
 f.b(0,5.162f,0,.253f,.189f,.248f,iron,metal);
 for(int j=-1;j<=1;j+=2){
  f.b(0,5.223f,j*.604f,.112f,.094f,1.151f,iron,metal);
  f.b(0,5.113f,j*1.136f,.476f,.162f,.551f,iron,metal);
  f.b(0,5.048f,j*1.136f,.421f,.069f,.458f,ember,lamp);
  slope(f,0,5.274f,j*1.136f,.524f,.18f,.612f,.188f,.211f,iron,metal);
 }
}
static void shelter(F f){
 for(int i=-1;i<=1;i+=2){
  f.b(i*1.737f,0,.448f,.08f,2.348f,.08f,iron,metal);
  f.b(i*1.737f,0,-.414f,.08f,2.348f,.08f,iron,metal);
  f.b(i*1.739f,.167f,.024f,.041f,2.107f,.851f,glass,pane);
 }
 f.b(0,.114f,.45f,3.41f,2.161f,.037f,glass,pane);
 f.b(0,0,.444f,.081f,2.273f,.08f,iron,metal);
 f.b(0,.497f,.289f,2.816f,.112f,.372f,red,metal);
 f.b(0,1.066f,.442f,3.495f,.067f,.079f,red,metal);
 f.b(0,2.275f,0,3.915f,.185f,1.442f,red,metal);
 f.b(0,2.463f,0,3.943f,.073f,1.457f,steel,metal);
 f.b(0,2.227f,.04f,2.77f,.054f,.232f,cream,lamp);
 f.text("BELL STREET",0,2.319f,-.74f,.106f,cream,1.35f);
 print(f.sub(1.709f,.439f,.024f,1),.776f,1.61f,8);
 F p=f.sub(-2.358f,0,-.256f).item();
 p.b(0,0,0,.091f,2.841f,.091f,iron,metal);
 p.b(0,1.081f,-.084f,.424f,.835f,.101f,porcelain,metal);
 p.b(0,1.785f,-.144f,.419f,.119f,.068f,red,wood);
 for(int k=0;k<9;k++)p.b(0,1.142f+k*.066f,-.144f,.335f,.02f,.062f,k%2?navy:steel,wood);
 for(int j=0;j<2;j++){
  F flag=p.sub(0,0,0,j*2);
  flag.b(0,2.184f,-.054f,.648f,.901f,.039f,chalk);
  flag.b(0,2.184f,-.081f,.65f,.241f,.038f,red,wood);
  flag.text("24 73",0,2.249f,-.116f,.109f,chalk,1.13f);
  flag.b(0,2.658f,-.082f,.411f,.232f,.047f,red,wood);
  flag.b(0,2.578f,-.081f,.253f,.39f,.051f,red,wood);
  flag.b(0,2.664f,-.111f,.236f,.218f,.042f,chalk);
  flag.b(0,2.708f,-.155f,.5f,.112f,.051f,red,wood);
  flag.text("BUS",0,2.723f,-.196f,.083f,chalk,1.11f);
 }
}
static void signboard(F f,const char* word){
 for(int j=-1;j<=1;j+=2){
  f.b(j*.293f,0,0,.055f,.213f,.453f,oak,wood);
  f.b(j*.284f,.21f,0,.066f,.816f,.165f,oak,wood);
 }
 f.b(0,.237f,0,.563f,.74f,.106f,0x243335,wood);
 f.b(0,1.016f,0,.688f,.088f,.16f,oak,wood);
 f.b(0,.191f,0,.624f,.069f,.166f,oak,wood);
 for(int j=0;j<2;j++){
  F a=f.sub(0,0,0,j*2);
  a.text(word,0,.747f,-.072f,.105f,cream,1.02f,wood);
  for(int i=0;i<4;i++)a.b(0,.352f+i*.088f,-.064f,.346f+.057f*(i%2),.018f,.027f,i%2?cream:0xe4b958,wood);
 }
}
static void tree(F f,int seed,float s){
 f.b(0,0,0,.84f,.055f,.837f,soil);
 f.b(0,0,0,.286f*s,4.043f*s,.278f*s,0x6b513e,wood);
 f.b(0,.039f,0,.368f*s,.573f*s,.388f*s,0x5a4536,wood);
 if(s<1.25f){
  // Cast iron grilles and a paired tree stake around young pavement trees.
  for(int i=-3;i<=3;i++)if(i){
   f.b(0,.055f,i*.107f,.772f,.024f,.043f,iron,metal);
   f.b(i*.107f,.056f,0,.041f,.025f,.782f,iron,metal);
  }
  for(int j=-1;j<=1;j+=2)f.b(j*.297f,0,0,.065f,1.257f,.064f,0x896443,wood);
  f.b(0,1.079f,0,.643f,.079f,.082f,iron,wood);
 }
 for(int i=0;i<5;i++){
  float ang=2.4f*i+seed,x=sinf(ang)*s,z=cosf(ang)*s,y=s*(2.98f+.244f*i);
  bool along=ab(x)>=ab(z);
  f.b(x*.5f,y,along?0:z,ab(x)+.12f,.143f,.156f,0x65503b,wood);
  f.b(along?x:0,y+.039f,z*.5f,.14f,.132f,ab(z)+.12f,0x65503b,wood);
  f.b(x,y,z,.147f,.755f*s,.141f,0x695442,wood);
  f.b(x,y+.43f*s,z,2.187f*s,1.823f*s,1.972f*s,tint(0x446038,(seed*3+i*7)%32),leaf);
 }
 f.b(0,4.821f*s,0,2.661f*s,1.844f*s,2.303f*s,0x738944,leaf);
}
static void scaffold(F a,float r,float h){
 F f=a.sub(-.881f,0,-1.026f).item();
 float width=2*r-2.22f;
 for(int i=0;i<4;i++){
  float x=(i-1.5f)*width/3;
  for(int j=-1;j<=1;j+=2){
   f.b(x,0,j*.526f,.078f,h+1.181f,.077f,steel,metal);
   f.b(x,0,j*.526f,.219f,.078f,.199f,walnut,wood);
   for(int k=0;k<3;k++)f.b(x,.34f+k*.363f,j*.526f,.109f,.183f,.113f,0xe8ac35,wood);
  }
 }
 for(int j=1;j<=3;j++){
  float y=j*h/3;
  for(int k=0;k<5;k++)f.b(0,y-.089f,(k-2)*.195f,width+.321f,.09f,.189f,tint(oak,3*k),wood);
  f.b(0,y,-.513f,width+.322f,.173f,.062f,0xc09763,wood);
  for(int k=0;k<2;k++)f.b(0,y+.539f+.457f*k,-.53f,width+.319f,.047f,.047f,steel,metal);
  for(int k=0;k<4;k++){
   float x=(k-1.5f)*width/3;
   f.b(x,y-.152f,0,.076f,.073f,1.258f,steel,metal);
   f.b(x,y+.953f,-.527f,.142f,.144f,.148f,iron,metal);
  }
 }
 // Roofers' ladder, stacked slate and open tool chest.
 for(int j=-1;j<=1;j+=2)f.b(-1.36f+j*.252f,0,-.666f,.049f,h+.739f,.066f,steel,metal);
 for(int j=1;j*.305f<h+.74f;j++)f.b(-1.36f,.305f*j,-.656f,.509f,.043f,.07f,steel,metal);
 for(int j=0;j<9;j++)f.b(.59f,h+j*.037f,0,.618f,.036f,.488f,tint(slate,j%3*5));
 f.b(1.526f,h,0,.58f,.305f,.334f,red,metal);
 f.b(1.526f,h+.305f,.158f,.58f,.272f,.064f,ox,metal);
}
static void garden(F a,float r,int n,bool work,int levels){
 float w=2*r-2.434f;
 F wall=a.sub(-1.217f,0,-2.867f).item();
 wall.b(0,0,0,w,.46f,.213f,n%2?0x9f593f:0xb98363,brick);
 wall.b(0,.46f,0,w,.073f,.269f,stone);
 for(int i=-1;i<=1;i+=2){
  wall.b(i*(w*.5f-.157f),0,0,.326f,.794f,.339f,0x96563c,brick);
  wall.b(i*(w*.5f-.157f),.795f,0,.388f,.087f,.399f,stone);
 }
 if(n%3){
  wall.b(0,.53f,0,w-.568f,.43f+.13f*(n%4),.47f,0x395933,leaf);
 }else{
  wall.b(0,.765f,0,w-.209f,.043f,.056f,iron,metal);
  for(float x=-w*.5f+.33f;x<w*.5f-.307f;x+=.177f)wall.b(x,.523f,0,.027f,.321f,.026f,iron,metal);
 }
 a.b(r-1.256f,-.037f,-1.44f,1.419f,.041f,2.889f,0xaaa39b);
 if(!work){
  refuse(a.sub(-r+.607f,0,-1.756f).item(),true,n%2?0x365444:0x2a3949);
  if(n%3)refuse(a.sub(-r+1.333f,0,-1.827f).item(),true,0x315976);
  pot(a.sub(r-2.434f,0,-1.231f).item(),.451f,0xa35c3a,n|1);
 }else scaffold(a,r,levels*storey);
}
struct Lot {int owner;Use type;float x,z,w;int turn,floors;U color;bool work=false;};
static constexpr Lot lots[]={
 {63000,Pub,-12.5f,-8.5f,13,0,3,0xa95c40},
 {63001,Bakery,-24.5f,-8.5f,11,0,3,0xb89167},
 {63002,Florist,-35,-8.5f,10,0,2,0xa7684d},
 {63003,Office,-46,-8.5f,12,0,5,0x936251},
 {63004,Flat,-57,-8.5f,10,0,4,0x95603e},
 {63005,Library,13.5f,-8.5f,15,0,3,0x9d5a3e},
 {63006,Chemist,26.5f,-8.5f,11,0,3,0xbe996c},
 {63007,Market,38.5f,-8.5f,13,0,2,0x966447},
 {63008,Flat,50.5f,-8.5f,11,0,4,0xa9674c},
 {63009,Townhouse,60,-8.5f,8,0,3,0xbd926b},
 {63010,Cinema,0,8.5f,18,2,2,0xb39d80},
 {63011,Barber,-14.5f,8.5f,11,2,3,0x9b694c},
 {63012,Cafe,-26,8.5f,12,2,2,0xbd805d},
 {63013,Chippy,-37.5f,8.5f,11,2,3,0x9b6d50},
 {63014,Flat,-48.5f,8.5f,11,2,4,0xa45e3f},
 {63015,Townhouse,-58,8.5f,8,2,3,0xbf956d},
 {63016,Records,14.5f,8.5f,11,2,3,0x974936},
 {63017,Office,26,8.5f,12,2,4,0x97755a},
 {63018,Bakery,37.5f,8.5f,11,2,2,0xb97552},
 {63019,Flat,48.5f,8.5f,11,2,5,0xa65b41},
 {63020,Townhouse,58,8.5f,8,2,3,0xc09a70},
 {63021,Terrace,-8.5f,-23.5f,7.5f,3,2,0xaa553c},
 {63022,Terrace,-8.5f,-31,7.5f,3,2,0xbd7454,true},
 {63023,Terrace,-8.5f,-38.5f,7.5f,3,2,0x935338},
 {63024,Townhouse,-8.5f,-46.25f,8,3,3,0xb6895f},
 {63025,Townhouse,-8.5f,-54.25f,8,3,3,0xa97a52},
 {63026,Detached,-9.5f,-64.25f,9.5f,3,2,0x8e4435},
 {63027,Semi,8.5f,-24.25f,9,1,2,0xba7952},
 {63028,Semi,8.5f,-33.25f,9,1,2,0xaa6a4a},
 {63029,Townhouse,8.5f,-43.25f,8,1,3,0xbe9c6b,true},
 {63030,Terrace,8.5f,-51,7.5f,1,2,0x98583e},
 {63031,Terrace,8.5f,-58.5f,7.5f,1,2,0xb26542},
 {63032,Terrace,8.5f,-66,7.5f,1,2,0x955840},
 {63033,Detached,0,-74,10.5f,0,2,0xb58361},
};
static F frame(V origin,Lot lot){
 return F{origin,1,0,0,0}.sub(lot.x,.18f,-lot.z,lot.turn).owner(lot.owner);
}
#include "highstreet_masonry.inc"
static void carriageway(F f){
 // Keep the junction as a single clear running surface. The east lane meets
 // the service apron at x=85. The raised footways share the terrain cutter.
 f.b(-3,-.36f,27.5f,176,.333f,137,0x738755,1);
 f.b(2,-.137f,0,166,.137f,8.5f,0x53575c,2);
 f.b(0,-.137f,36.125f,6.2f,.137f,63.75f,0x56595b,2);
 f.b(0,0,-6.375f,138,.14f,4.25f,0xb5afa4);
 for(int i=-1;i<=1;i+=2){
  f.b(i*36.05f,0,6.375f,65.9f,.14f,4.25f,0xb7b2a7);
  f.b(i*5.8f,0,38.25f,5.4f,.14f,59.5f,0xaaa99e);
 }
 f.b(0,0,71,18,.14f,6,0xb5b1a3);
}
#include "highstreet_district.inc"
static void roadside(F f);
static void generate(V origin){
 fixture=63100;F map={origin,1,0,0,0};
 carriageway(map);
 for(const Lot& l:lots){
  F a=frame(origin,l);
  building(a,l.owner,l.type,l.w,l.floors,l.color,l.work);
  if(l.owner==63026)map.b(-9,.0f,64.342f,1,.14f,10.112f,0xb7b2a7);
  if(l.owner>=63021)garden(a.sub(0,-.04f,0),l.w*.5f,l.owner,l.work,l.floors);
 }
 roadside(map);district(map);
}
static void roadside(F f){
 shelter(f.sub(-33,.14f,5.282f).item());
 shelter(f.sub(30,.14f,-5.282f,2).item());
 phone(f.sub(-8.325f,.14f,5.234f).item());
 phone(f.sub(18.722f,.14f,-5.221f,2).item());
 for(int j=0;j<2;j++){
  F a=frame(f.o,lots[j?12:0]).sub(0,-.04f,0);
  for(int i=-1;i<=1;i+=2)table(a.sub(i*3.047f,0,-1.442f,1).item(),oak,j?0:1);
  signboard(a.sub(-1.428f,0,-1.314f).item(),j?"CAFE":"ALES");
 }
 cycles(f.sub(-20,.14f,5.101f));
 cycles(f.sub(13.5f,.14f,5.204f));
 bench(f.sub(-14.1f,.14f,5.033f).item());
 bench(f.sub(11.835f,.14f,-5.117f,2).item());
 for(int i=-1;i<=1;i+=2){
  for(int j=0;j<6;j++){
   float x=-58.7f+j*21.08f;if(j==2)x=-20.f;
   lantern(f.sub(x,.14f,i*4.652f).item());
  }
  for(int j=0;j<5;j++)tree(f.sub(i*(3.798f+.108f*(j%3)),.14f,22.122f+j*11.086f).item(),j*3+i,.84f+.1f*(j%4));
 }
}
