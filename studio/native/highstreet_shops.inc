// Shop interiors face the pavement. A public aisle runs through the centre,
// and the stairs at the extreme right connect to the occupied floors above.
static void board(F a,const char *title,float w,U bg,U fg){
 a.b(0,0,0,w,.77f,.075f,bg,wood);
 a.text(title,0,.47f,-.052f,.173f,fg,.79f);
 for(int i=0;i<3;i++){
  a.b(-.102f,.12f+i*.09f,-.045f,w*(.55f+.071f*(i%2)),.025f,.019f,fg,wood);
  a.b(w*.356f,.12f+i*.09f,-.045f,.178f,.025f,.02f,fg,wood);
 }
}
static void bottles(F f,int n,int seed){
 constexpr U drinks[]={0x7c4324,0x275e4a,0x4c7c90,0x996032,0x66412d,0x1d4a3a};
 for(int i=0;i<n;i++){
  U v=hash(i+seed);float x=(i-(n-1)*.5f)*.134f,h=.18f+.012f*(v%6);
  f.b(x,0,0,.091f,h,.09f,drinks[v%6],wood);
  f.b(x,h,0,.041f,.091f,.042f,drinks[v%6],wood);
  f.b(x,.054f,-.05f,.078f,.077f,.014f,(v&2)?cream:red,wood);
 }
}
static void pub(F f,float r){
 // Victorian back bar in walnut with bottle shelves, etched mirror and beer engines.
 F wall=f.sub(-.68f,0,9.826f);
 wall.b(0,0,0,8.32f,2.92f,.352f,walnut,wood);
 wall.b(0,1,-.205f,7.856f,1.669f,.074f,0x79948b,metal);
 for(int i=-2;i<=2;i++){
  float x=i*1.97f;
  wall.b(x,0,-.27f,.182f,2.83f,.166f,oak,wood);
  wall.b(x,2.52f,-.27f,.333f,.235f,.226f,brass,metal);
 }
 for(int i=0;i<3;i++){
  wall.b(0,1+i*.515f,-.35f,8,.076f,.316f,oak,wood);
  for(int j=-2;j<2;j++)bottles(wall.sub((j+.5f)*1.97f,1.076f+.515f*i,-.396f),10,i*19+j*17);
 }
 wall.text("THE FOX",0,2.71f,-.199f,.17f,brass,1.28f);
 F bar=f.sub(-.96f,0,7.776f);
 bar.b(0,0,0,7,1.032f,.74f,walnut,wood);
 for(int i=-3;i<=3;i++){
  bar.b(i,.166f,-.398f,.854f,.707f,.069f,0x874d2b,wood);
  bar.b(i,.223f,-.439f,.735f,.579f,.036f,walnut,wood);
  if(i%2)seat(bar.sub(i,0,-.86f),ox,false,.765f);
 }
 bar.b(0,1,0,7.221f,.121f,.932f,oak,wood);
 bar.b(0,.244f,-.519f,6.938f,.04f,.041f,brass,metal);
 bar.b(-3.18f,0,-1.11f,.643f,1.018f,1.528f,walnut,wood);
 bar.b(-3.18f,1,-1.11f,.852f,.121f,1.528f,oak,wood);
 for(int i=-2;i<=2;i++){
  float x=.28f*i;
  bar.b(x,1.121f,0,.066f,.45f,.066f,brass,metal);
  bar.b(x,1.429f,.092f,.081f,.068f,.224f,brass,metal);
  bar.b(x,1.49f,-.047f,.146f,.156f,.063f,accent(37+i),wood);
  bar.b(x,1.637f,0,.057f,.116f,.057f,walnut,wood);
 }
 monitor(bar.sub(2.459f,1.12f,0,2),.505f,3);
 for(int i=-1;i<=1;i+=2){
  for(int j=0;j<2;j++){
   F a=f.sub(i<0?-r+2.062f:r-2.995f,0,1.948f+j*2.973f);
   table(a,walnut,1);
   mount(a,3.57f,0xa97637,true);
  }
  F w=f.sub(i<0?-r+.388f:r-1.789f,0,3.857f,i<0?3:1);
  w.b(0,0,0,6.25f,1.125f,.08f,teal,wood);
  w.b(0,1.124f,0,6.25f,.08f,.117f,brass,metal);
  for(int j=-1;j<=1;j++)print(w.sub(j*1.85f,1.56f,-.046f),1.33f,.92f,13+j*5+i);
 }
 carpet(f.sub(-.5f,0,4.087f),2.162f,4.158f,ox);
 board(f.sub(-r+.476f,1.542f,8.278f,3),"ALES",1.527f,teal,cream);
}
static void provisions(F f,int seed,bool drugs,int n=9,int levels=4){
 float width=.192f*n+.13f;
 f.b(0,0,.197f,width,.403f*levels+.211f,.048f,porcelain,metal);
 for(int i=-1;i<=1;i+=2)f.b(i*(width*.5f-.027f),0,0,.054f,.403f*levels+.211f,.456f,steel,metal);
 for(int j=0;j<=levels;j++){
  float y=.151f+.403f*j;
  f.b(0,y,0,width,.047f,.482f,porcelain,metal);
  f.b(0,y,-.254f,width,.042f,.031f,drugs?teal:navy,wood);
  if(j==levels)continue;
  for(int i=0;i<n;i++){
   float x=(i-(n-1)*.5f)*.192f,h=.187f+.024f*(hash(seed+i/3+j*8)%5);
   U c=accent(seed+i/3+j*11);
   f.b(x,y+.047f,-.076f,.178f,h,.235f,drugs?porcelain:c,wood);
   f.b(x,y+.088f,-.199f,.158f,h*.356f,.022f,drugs?c:cream,wood);
   if(i%3==0)f.b(x,y+.004f,-.279f,.112f,.048f,.016f,cream,wood);
  }
 }
}
static void bakery(F f,float r){
 U c=0x134681;
 F hot=f.sub(-1.45f,0,5.134f);
 hot.b(0,0,0,4.597f,.72f,.921f,c,wood);
 hot.b(0,.712f,0,4.658f,.081f,1,porcelain);
 hot.b(0,.79f,-.458f,4.584f,.723f,.047f,glass,pane);
 hot.b(0,1.5f,0,4.689f,.077f,1,steel,metal);
 hot.b(0,1.48f,-.316f,4.442f,.031f,.076f,ember,lit);
 for(int j=-1;j<=1;j++)hot.b(j*2.26f,.786f,0,.059f,.72f,.998f,steel,metal);
 for(int j=0;j<2;j++){
  hot.b(0,.792f+.325f*j,0,4.432f,.036f,.818f,steel,metal);
  for(int i=0;i<6;i++){
   F t=hot.sub((i-2.5f)*.728f,.828f+.325f*j,0);
   t.b(0,0,0,.685f,.028f,.678f,iron,metal);
   for(int a=0;a<3;a++)for(int k=-1;k<=1;k+=2){
    float x=(a-1)*.206f,z=k*.158f;
    t.b(x,.028f,z,.157f,.078f,.263f,tint(0xcf8538,(i*19+j*9+a*2)%48),wood);
    t.b(x,.106f,z,.115f,.025f,.205f,i==4?0xe9e0cd:0xebac65,wood);
   }
   t.b(0,.041f,-.364f,.176f,.078f,.025f,chalk);
  }
 }
 till(f.sub(1.637f,0,5.135f),1.6f,c);
 cabinet(f.sub(-.56f,0,9.756f),6.68f,steel,8);
 for(int j=-1;j<=1;j++){
  float x=j*2.28f-.56f;
   f.b(x,.904f,9.666f,1.7f,1.195f,.715f,slate,metal);
   for(int q=0;q<3;q++){
    f.b(x,1.027f+q*.339f,9.304f,1.496f,.272f,.062f,ink,metal);
    f.b(x,1.088f+q*.339f,9.27f,1.263f,.089f,.037f,0xe68632,lit);
   }
  board(f.sub(x,2.318f,9.493f),(j<0?"BAKES":j?"ROLLS":"COFFEE"),2.163f,c,cream);
 }
 provisions(f.sub(-r+.635f,0,2.286f,3),3,false,12);
 table(f.sub(r-2.73f,0,1.833f),oak);
}
static void grocer(F f,float r,bool drugs){
 for(int j=0;j<4;j++)provisions(f.sub(-r+.632f,0,1.694f+j*2.295f,3),j+1,drugs,11,5);
 for(int i=-1;i<=1;i+=2){
  float x=i<0?-r+3.082f:1.834f;
  for(int j=0;j<2;j++){
   if(drugs&&i>0)continue;
   provisions(f.sub(x,0,4.1f+j*1.947f,i<0?3:1),i*15+11+j,drugs,9,3);
   provisions(f.sub(x+i*.46f,0,4.1f+j*1.947f,i<0?1:3),i*7+8+j,drugs,9,3);
  }
 }
 for(int k=-1;k<=1;k++){
  provisions(f.sub(k*2.582f-.51f,0,9.857f),k+43,drugs,12,5);
 }
 if(drugs){
  till(f.sub(1.796f,0,5.668f),2.419f,teal);
  f.b(1.814f,2.468f,7.702f,3.158f,.495f,.135f,teal,wood);
  f.text("PHARMACY",1.806f,2.583f,7.617f,.264f,chalk,1.3f);
  for(int i=-1;i<=1;i+=2)f.b(1.8f+i*1.3f,2.961f,7.702f,.027f,.609f,.03f,steel,metal);
  seat(f.sub(2.4f,0,2.133f,3),teal);
  seat(f.sub(2.4f,0,2.786f,3),teal);
  pot(f.sub(2.504f,0,1.122f),.506f,porcelain,3);
 }else{
  till(f.sub(2.643f,0,2.048f),2.223f,navy);
  for(int k=0;k<2;k++){
   F a=f.sub(-r+2.19f+1.585f*k,0,1.732f);
   a.b(0,0,0,1.538f,.714f,.936f,teal,wood);
   a.b(0,.714f,0,1.553f,.12f,.932f,oak,wood);
   for(int i=0;i<28;i++)a.b((i%7-3)*.2f,.834f,(i/7-1.5f)*.2f,.169f,.159f,.175f,tint(k?0xe7b143:0x9dba4f,i*9%23),wood);
  }
 }
}
static void coffee(F f,float r){
 F a=f.sub(-r+.978f,0,5.326f,3);
 cabinet(a,5.817f,teal,8);
 a.b(0,.904f,0,1.096f,.649f,.604f,0x9e4538,metal);
 a.b(0,1.008f,-.317f,.906f,.348f,.155f,ink,metal);
 for(int i=-1;i<=1;i+=2){
  a.b(i*.211f,1.276f,-.381f,.101f,.093f,.114f,brass,metal);
  mug(a.sub(i*.211f,.958f,-.488f),porcelain);
  board(a.sub(i*1.261f,1.969f,.535f),"COFFEE",2.243f,ink,chalk);
 }
 for(int j=0;j<8;j++)a.b((j-3.5f)*.123f,1.553f,0,.094f,.11f,.091f,porcelain);
 till(f.sub(-r+2.058f,0,2.397f),2.579f,teal);
 for(int i=0;i<3;i++){
  F b=f.sub(r-2.978f,0,2.2f+3.27f*i);
  table(b,oak);mount(b,3.57f,brass,true);
 }
 table(f.sub(-1.83f,0,8.415f),oak);
 pot(f.sub(-r+.947f,0,1.111f),.609f,0xac623b,1);
 print(f.sub(-r+.425f,1.056f,8.324f,3),1.55f,1.206f,8);
}
static void library(F f,float r,int level){
 for(int j=0;j<5;j++)bookcase(f.sub(-r+.533f,0,1.478f+j*1.881f,3),1.812f,j+8*level,6);
 for(int i=0;i<4;i++)bookcase(f.sub(-r+2.821f+2.124f*i,0,9.814f),2.028f,i+33,5);
 for(int j=0;j<3;j++){
  F a=f.sub(-r+3.232f,0,2.256f+j*2.62f);
  bookcase(a,3.08f,level+j*2,4);
  bookcase(a.sub(0,0,.401f,2),3.08f,level+j*5,4);
  desk(f.sub(r-3.992f,0,2.556f+j*2.61f),j);
 }
 if(!level)till(f.sub(-1.542f,0,5.12f),2.307f,walnut);
 carpet(f.sub(.293f,0,4.56f),1.493f,6.3f,ox);
}
static void business(F f,float r,int level){
 for(int j=-1;j<=1;j+=2)for(int i=0;i<3;i++){
  float x=j<0?-r+2.26f:r-3.45f,z=2.347f+i*2.833f;
  if(!level&&j<0&&i==0)sofa(f.sub(x,0,z,1),3,navy);
  else desk(f.sub(x,0,z,j==1?1:3),i+level);
 }
 if(!level){
  till(f.sub(-.566f,0,5.143f),2.346f,navy);
  pot(f.sub(-2.074f,0,5.119f),.6f,steel,2);
 }
 for(int j=0;j<4;j++){
  F a=f.sub(-r+1.556f+j*.87f,0,9.714f);
  a.b(0,0,0,.779f,1.47f,.611f,slate,metal);
  for(int k=0;k<4;k++){
   a.b(0,.06f+.344f*k,-.326f,.732f,.33f,.047f,steel,metal);
   a.b(0,.286f+.344f*k,-.362f,.226f,.033f,.037f,iron,metal);
  }
 }
 print(f.sub(-r+.38f,1.152f,4.953f,3),1.955f,1.125f,4);
}
static void specialist(F f,float r,Use type){
 if(type==Barber){
  for(int i=0;i<3;i++){
   F a=f.sub(-r+.503f,0,2.057f+2.691f*i,3);
   cabinet(a,2.172f,walnut,3);
   a.b(0,1,.087f,1.443f,1.493f,.091f,brass,metal);
   a.b(0,1.067f,.031f,1.305f,1.358f,.044f,0xd2dfed,metal);
   for(int j=-1;j<=1;j+=2){
    a.b(j*.928f,1.217f,.04f,.076f,1.074f,.118f,ember,lit);
    a.b(j*.772f,.904f,-.125f,.101f,.198f,.095f,accent(j+i*6),wood);
   }
   F chair=a.sub(0,0,-1.358f);
   chair.b(0,0,0,.672f,.064f,.67f,steel,metal);
   chair.b(0,.064f,0,.178f,.417f,.181f,iron,metal);
   chair.b(0,.481f,0,.655f,.167f,.59f,ox|leather,wood);
   chair.b(0,.606f,-.271f,.627f,.604f,.138f,ox|leather,wood);
   for(int j=-1;j<=1;j+=2){
    chair.b(j*.346f,.511f,.041f,.068f,.295f,.064f,steel,metal);
    chair.b(j*.346f,.801f,0,.095f,.068f,.483f,ink,wood);
   }
   chair.b(0,.331f,.558f,.48f,.038f,.241f,steel,metal);
   chair.b(0,.114f,.362f,.09f,.307f,.201f,steel,metal);
  }
  sofa(f.sub(r-2.462f,0,3.84f,3),3,walnut);
  till(f.sub(1.572f,0,7.774f),1.71f,walnut);
  return;
 }
 bool flowers=type==Florist;
 for(int j=0;j<3;j++){
  F a=f.sub(-r+.792f,0,1.966f+j*2.797f,3);
  cabinet(a,2.55f,flowers?teal:walnut,4);
  if(flowers){
   for(int i=0;i<5;i++){
    pot(a.sub((i-2)*.483f,.904f,0),.377f,0xb36747,j*5+i);
    pot(a.sub((i-2)*.495f,0,-.835f),.416f,stone,i+1);
   }
  }else{
   // Sleeves, wall display and listening station.
   for(int k=0;k<3;k++){
    F art=a.sub((k-1)*.684f,1.518f,.341f);
    art.b(0,0,0,.59f,.59f,.052f,accent(j*7+k),wood);
    art.b(0,.122f,-.047f,.326f,.326f,.057f,ink,wood);
    art.b(0,.19f,-.056f,.458f,.189f,.033f,ink,wood);
    art.b(0,.223f,-.08f,.137f,.137f,.05f,accent(k+j+9),wood);
   }
   for(int i=0;i<6;i++)for(int k=0;k<7;k++)
    a.b((i-2.5f)*.399f,.904f,(k-3)*.063f,.359f,.358f+.013f*(k%2),.051f,accent(i+j+k*11),wood);
  }
 }
 till(f.sub(r-2.937f,0,5.708f),1.925f,flowers?teal:ox);
 if(flowers){
  for(int j=0;j<3;j++){
   F a=f.sub(r-2.872f,0,1.118f+j*1.325f);
   pot(a,.761f,0x985b3a,j+1);
   pot(f.sub(-r+2.662f+j*1.495f,0,9.364f),.844f,stone,j);
  }
 }else{
  F a=f.sub(1.937f,0,2.585f);
  cabinet(a,1.692f,navy,3);
  a.b(0,.904f,0,.612f,.103f,.457f,steel,metal);
  a.b(0,1.007f,0,.343f,.033f,.352f,ink,wood);
  a.b(0,1.04f,0,.124f,.016f,.119f,brass,metal);
  for(int j=-1;j<=1;j+=2){
   a.b(j*.642f,.904f,0,.33f,.62f,.368f,walnut,wood);
   a.b(j*.642f,1.01f,-.184f,.241f,.24f,.039f,ink,wood);
   a.b(j*.642f,1.321f,-.184f,.112f,.116f,.039f,ink,wood);
  }
  sofa(f.sub(-.576f,0,9.197f,2),3,0xc7842f);
  carpet(f.sub(-.438f,0,8.041f),3.61f,1.98f,navy);
 }
}
static void cinema(F f,float r,int level){
 if(!level){
  // Foyer, popcorn counter, illuminated film posters and ticket kiosks.
  F a=f.sub(-r+3.43f,0,5.766f);
  till(a,4.921f,ox);
  for(int i=-1;i<=1;i+=2){
   F p=a.sub(i*1.546f,1.07f,0);
   p.b(0,0,0,1.039f,.11f,.728f,red,metal);
   p.b(0,.11f,0,.979f,.788f,.624f,glass,pane);
   p.b(0,.898f,0,1.074f,.136f,.763f,red,metal);
   p.b(0,.107f,0,.881f,.24f,.606f,0xe7c16d,wood);
   for(int j=0;j<6;j++)p.b((j-2.5f)*.14f,.348f,0,.144f,.074f+.054f*(j%2),.469f,cream);
   p.b(0,.809f,0,.84f,.096f,.519f,ember,lamp);
  }
  board(a.sub(0,2.16f,4.24f),"TICKETS",3.06f,ox,cream);
  carpet(f.sub(.375f,0,5.483f),2.971f,8.53f,ox);
  for(int i=0;i<3;i++){
   F b=f.sub(r-3.171f,0,2.998f+2.048f*i,1);
   b.b(0,0,0,.915f,1.922f,.565f,ink,metal);
   b.b(0,.91f,-.303f,.77f,.868f,.061f,glass,22);
   b.b(0,.73f,-.312f,.252f,.073f,.085f,brass,metal);
   b.b(0,1.922f,0,.847f,.082f,.392f,ember,lamp);
   print(f.sub(-r+.407f,.726f,1.479f+3.731f*i,3),1.44f,2.114f,i);
  }
  sofa(f.sub(.937f,0,9.52f,2),3,ox);
  return;
 }
 F screen=f.sub(-.728f,0,9.845f);
 screen.b(0,.107f,0,7.269f,2.696f,.306f,ink,wood);
 screen.b(0,.249f,-.192f,6.982f,2.386f,.121f,0xc4c8bc,23);
 for(int i=-1;i<=1;i+=2){
  for(int j=0;j<11;j++)screen.b(i*(3.798f+j*.237f),0,-.258f-.085f*(j%2),.238f,2.893f,.26f,tint(ox,j%2?0:-31),wood);
  screen.b(i*3.446f,.086f,-.275f,.259f,.177f,.124f,ember,lamp);
 }
 for(int j=0;j<5;j++)for(int i=-1;i<=1;i+=2){
  F row=f.sub(-.725f+i*2.626f,0,2.16f+j*1.247f);
  for(int k=0;k<5;k++){
   F a=row.sub((k-2)*.716f,0,0);
   a.b(0,0,0,.432f,.429f,.447f,ink,metal);
   a.b(0,.381f,0,.588f,.155f,.556f,ox|woven,wood);
   a.b(0,.43f,-.28f,.601f,.68f,.211f,ox|woven,wood);
   a.b(.328f,.346f,0,.082f,.327f,.537f,ink,wood);
  }
  row.b(i*1.74f,0,0,.081f,.148f,.377f,ember,lit);
 }
}
#include "highstreet_displays.inc"
static void interior(F f,Use t,int level,float r,int n){
 shopDetails(f,t,level,r);
 if(t==Cinema)cinema(f,r,level);
 else if(t==Office)business(f,r,level);
 else if(t==Library)library(f,r,level);
 else if(t<=Flat||level>0)domestic(f,t>Flat?Flat:t,level,r,n);
 else if(t==Pub)pub(f,r);
 else if(t==Bakery)bakery(f,r);else if(t==Chippy)fishShop(f,r);
 else if(t==Market||t==Chemist)grocer(f,r,t==Chemist);
 else if(t==Cafe)coffee(f,r);
 else specialist(f,r,t);
}
