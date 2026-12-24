// Modern liner only. Authored Y is the top of the uncompressed deck plate.
// The upper accommodation follows the same vertical correction as the hull.
// All fittings are marine panel records, including the textiles and ceramics.
static constexpr U petrol=0x18494e,oxblood=0x852b33,oak=0x915438,
 ivory=0xffefda,seafoam=0x8bc7bd,apricot=0xdf8d54,leaf=0x387557;
void palm(float x,float y,float z,float h=1.4f){
 box(x,y,z,.58f,.52f,.58f,porcelain,7);
 box(x,y+.46f,z,.64f,.1f,.64f,brass);
 box(x,y+.56f,z,.51f,.03f,.51f,walnut,6);
 for(int i=-2;i<=2;i++){
  float t=h-.2f*ab(i);
  box(x+.11f*i,y+.59f,z+.1f*(i%2),.152f,t,.19f,i%2?leaf:0x658648,8);
 }
}
void sideLamp(float x,float y,float z){
 box(x,y,z,.34f,.06f,.34f,brass);
 box(x,y+.06f,z,.045f,.37f,.045f,brass);
 box(x,y+.39f,z,.36f,.26f,.36f,warm,lamp);
}
void casework(float x,float y,float z,float l,int side){
 box(x,y,z,l,.88f,.68f,petrol,6);
 box(x,y+.88f,z,l+.08f,.079f,.74f,porcelain,7);
 int n=int(l/.62f);
 for(int j=0;j<n;j++){
  float a=x+l*((j+.5f)/n-.5f);
  box(a,y+.084f,z-side*.36f,l/n-.027f,.73f,.044f,oak,6);
  box(a,y+.7f,z-side*.41f,.23f,.033f,.075f,brass);
 }
}
void portHole(float x,float y,float z,int side,U hue){
 box(x,y,z,.89f,.91f,.063f,hue);
 for(int i=-3;i<=3;i++){
  float t=i/3.55f,h=.74f*__builtin_sqrtf(1-t*t);
  box(x+i*.104f,y+.455f-h*.5f,z-side*.044f,.104f,h,.042f,sea,5);
 }
}
#include "cruise_details.inc"
void suite(const PassengerDeck& p,int j,int d,int s,float y){
 float x=p.centre(j),a=p.aisle,b=p.beam,r=p.pitch()*.5f;
 int id=2*j+(s>0);bool premium=d==3,twin=!premium&&j%3==1;
 U cloth=premium?(j%2?oxblood:petrol):(j%2?navy:0x287e84);
 frontage(x,y,s*a,2*r,p.entry,0,false,false);
 frontage(x,y,s*b,2*r,p.veranda,p.offset,true,false);
 if(j)box(x-r,y,s*(a+b)*.5f,.16f,3.19f,b-a,cream,6);
 auto fit=[&](float u,float h,float v,float l,float H,float w,U col,U mat=6){
  box(x+u,y+h,s*(a+v),l,H,w,col,mat);
 };
 // Recessed door number, a warm threshold light and a luggage wardrobe.
 fit(-1.43f,1.44f,-.117f,.78f,.37f,.06f,cloth);
 char room[4]={char('1'+d),char('0'+(id+1)/10),char('0'+(id+1)%10),0};
 lettering(x-1.43f,y+1.504f,s*(a-.164f),s,false,room,.049f,ivory);
 cabinTouches(x,y,s,r,id,cloth);
 fit(0,2.86f,.72f,.66f,.052f,.22f,warm,lamp);
 fit(1.27f,.01f,1.41f,.62f,2.72f,2.42f,oak);
 for(int i=0;i<3;i++){
  fit(.94f,.11f,.63f+i*.79f,.045f,2.5f,.76f,i==1?seafoam:walnut);
  fit(.89f,1.07f,.37f+i*.79f,.074f,.43f,.043f,brass,4);
 }
 // Bathroom with a real side entrance, shower, drain, vanity and WC.
 float v=r-1.35f;
 fit(v,0,1.64f,2.43f,.03f,2.96f,0xa3c0bd,7);
 fit(1.63f,0,1.54f,.105f,3.19f,2.97f,ivory);
 fit(r-.67f,0,3.02f,1.07f,3.19f,.12f,ivory);
 fit(r-.66f,.03f,1.93f,.92f,.06f,1.82f,porcelain,7);
 fit(r-1.15f,.09f,1.52f,.053f,2.13f,1.02f,glass,5);
 fit(r-.23f,.99f,1.55f,.08f,1.22f,.066f,chrome,4);
 fit(r-.39f,2.18f,1.55f,.4f,.07f,.31f,chrome,4);
 fit(r-.65f,.09f,1.54f,.11f,.01f,.11f,iron,4);
 fit(v,.03f,.52f,1.29f,.79f,.66f,oak);
 fit(v,.82f,.52f,1.36f,.11f,.71f,white,7);
 fit(v,.93f,.48f,.56f,.041f,.4f,seafoam,7);
 fit(v,.95f,.27f,.061f,.21f,.086f,chrome,4);
 fit(v,1.23f,.16f,1.24f,.82f,.071f,glass,5);
 fit(2.05f,.03f,1.59f,.58f,.46f,.78f,white,7);
 fit(2.05f,.49f,1.28f,.55f,.4f,.19f,white,7);
 fit(2.05f,.49f,1.72f,.35f,.02f,.34f,chrome,7);
 lampStrip(x+v,y+3.19f,s*(a+1.3f),1.7f,chrome);
 float bed=-r+1.88f;
 if(!twin)bunk(x+bed,y,s*(a+1.38f),s,id);
 else for(int t=-1;t<=1;t+=2){
  float l=bed+.69f*t;
  fit(l,0,1.41f,1.07f,.41f,2.15f,oak);fit(l,.41f,1.41f,1.09f,.26f,2.14f,white);
  fit(l,.67f,.67f,.79f,.15f,.38f,ivory);fit(l,.67f,2,1.09f,.062f,.61f,cloth);
  fit(l,0,.27f,1.15f,1.22f,.12f,cloth);
 }
 fit(bed,1.45f,.145f,2.45f,.92f,.07f,brass,4);
 fit(bed,1.52f,.192f,2.29f,.79f,.04f,seafoam,7);
 fit(bed,1.52f,.22f,2.29f,.34f,.04f,sea,7);
 fit(bed-.6f,1.97f,.22f,.19f,.19f,.04f,apricot,7);
 fit(bed,0,2.97f,2.03f,.45f,.62f,cloth);
 fit(bed-.3f,.45f,2.97f,.97f,.33f,.54f,id%3?walnut:navy);
 for(int k=-1;k<=1;k+=2)fit(bed-.3f+.31f*k,.45f,2.97f,.059f,.344f,.55f,tan);
 lampStrip(x+bed,y+3.19f,s*(a+2.71f),2.49f,brass);
 // Window sitting area, work desk, coffee tray and entertainment wall.
 float z=s*(b-2.09f);
 fit(-1.14f,0,5.18f,4.41f,.025f,2.85f,cloth);
 fit(-1.14f,.025f,5.18f,4.19f,.01f,2.61f,tan);
 seat(x-r+1.04f,y+.035f,z,1,cloth,2.41f);
 for(int t=-1;t<=1;t+=2)fit(-r+1.14f,.575f,5.18f+t*.78f,.21f,.4f,.45f,t==1?apricot:ivory);
 float t=-r+2.31f;
 fit(t,.035f,5.18f,.26f,.46f,.55f,brass,4);fit(t,.495f,5.18f,.93f,.084f,1.56f,walnut);
 journal(x+t,y+.579f,z-.24f,cloth);cup(x+t,y+.579f,z+.41f,white);
 fit(r-.53f,0,5.1f,.66f,.8f,2.77f,oak);
 fit(r-.53f,.8f,5.1f,.74f,.091f,2.84f,walnut);
 fit(r-.218f,1.29f,5.18f,.102f,1.01f,1.85f,ink,4);
 fit(r-.273f,1.38f,5.18f,.033f,.84f,1.69f,0x294352,5);
 cup(x+r-.58f,y+.891f,z,white);
 fit(r-.5f,.891f,4.08f,.43f,.46f,.55f,iron,4);
 if(premium){
  seat(x-.91f,y+.035f,z,-1,tan,.95f);
  fit(-r+.79f,0,3.67f,.65f,.66f,.58f,oak);
  sideLamp(x-r+.79f,y+.66f,s*(a+3.67f));
  palm(x+.58f,y,s*9.37f,.91f);
 }
 for(int i=0;i<4;i++)fit(-r+.37f+i*.16f,.05f,7.01f,.17f,2.91f,.22f+.08f*(i%2),i%2?cloth:tan);
 lampStrip(x-.63f,y+3.19f,z,2.76f,brass);
 float deck=s*10.91f;
 seat(x-2.97f,y,deck,1,cloth,.77f);seat(x-.91f,y,deck,-1,cloth,.77f);
 box(x-1.94f,y,deck,.13f,.61f,.12f,white);
 box(x-1.94f,y+.61f,deck,.77f,.065f,.66f,teak,6);
 cup(x-1.94f,y+.675f,deck,white);
 box(x-r,y,s*10.86f,.12f,1.97f,1.73f,glass,5);
}

// Service counters face the dining room. A clear aisle runs between the
// plating pass and the hot line, with returns for dirty dishes at the end.
void galley(float x,float y,int s){
 auto g=[&](float u,float h,float z,float l,float H,float w,U c,U m=4){
  box(x+u,y+h,s*z,l,H,w,c,m);
 };
 g(0,0,6.91f,12.76f,.024f,5.88f,0x72938d,7);
 for(int edge=-1;edge<=1;edge+=2){
  g(edge*6.4f,0,8.11f,.16f,3.19f,3.56f,porcelain);
  g(edge*6.4f,0,4.41f,.16f,3.19f,.93f,porcelain);
  g(edge*6.4f,2.32f,5.61f,.16f,.87f,1.5f,navy);
  g(edge*5.72f,.024f,7.26f,1.09f,2.25f,1.72f,chrome);
  for(int k=-1;k<=1;k+=2){
   g(edge*5.15f,.13f,7.26f+.418f*k,.057f,2.03f,.8f,grey);
   g(edge*5.08f,.72f,7.26f+.15f*k,.075f,.81f,.051f,ivory);
  }
 }
 g(0,0,4,12.82f,1.04f,.76f,petrol,6);
 g(0,1.04f,4,12.96f,.09f,.86f,porcelain);
 g(0,2.23f,4,12.88f,.96f,.28f,navy);
 g(0,2.23f,3.85f,12.9f,.061f,.042f,brass);
 lettering(x,y+2.54f,s*3.84f,s,false,s<0?"GALLEY":"GRILL",.095f,ivory);
 for(int j=-5;j<=5;j++){
  g(j*1.09f,.12f,3.589f,.98f,.84f,.08f,oak,6);
  g(j*1.09f,1.13f,4,.58f,.042f,.46f,white,7);
  g(j*1.09f,1.172f,4,.35f,.12f,.29f,j%3?apricot:leaf,7);
  if(!(j%2)){
   g(j*1.09f,1.89f,4,.39f,.14f,.41f,brass);
   g(j*1.09f,2.03f,4,.059f,.2f,.06f,iron);
   g(j*1.09f,1.85f,4,.33f,.04f,.33f,warm,lamp);
  }
 }
 g(0,.024f,9.15f,11.76f,.9f,1.02f,chrome);
 g(0,.924f,9.15f,11.85f,.09f,1.11f,slate);
 g(-1.62f,2.35f,9,7.83f,.49f,1.4f,grey);
 g(-1.62f,2.84f,9,6.75f,.35f,.79f,iron);
 for(int j=-4;j<=1;j++){
  float a=j*1.17f;
  g(a,.17f,8.61f,1.07f,.54f,.095f,ink);
  g(a,.21f,8.55f,.89f,.42f,.041f,glass,5);
  for(int k=-1;k<=1;k++){
   g(a+.24f*k,.78f,8.57f,.099f,.091f,.086f,k?slate:red);
   g(a+.24f*k,2.32f,8.87f,.14f,.034f,.93f,ink);
  }
  g(a,1.014f,9.1f,.63f,.045f,.61f,ink);
  if(j%2){
   g(a,1.059f,9.1f,.54f,.38f,.54f,grey);g(a,1.439f,9.1f,.58f,.037f,.58f,chrome);
   g(a,1.476f,9.1f,.159f,.075f,.094f,ink);g(a,1.31f,9.1f,.79f,.081f,.12f,iron);
  }
 }
 for(int j=0;j<2;j++){
  float a=2.99f+1.39f*j;
  g(a,1.014f,9.11f,1.08f,.046f,.78f,chrome);
  g(a,1.06f,9.11f,.92f,.01f,.64f,iron);
  g(a,1.014f,9.52f,.08f,.58f,.079f,grey);g(a,1.54f,9.33f,.08f,.062f,.42f,grey);
 }
 for(int i=-1;i<=1;i+=2){
  float a=i*2.12f;
  g(a,.024f,6.68f,3.16f,.86f,.93f,grey);g(a,.884f,6.68f,3.28f,.07f,1.03f,porcelain);
  lampStrip(x+a,y+3.19f,s*6.6f,3.6f,iron);
  for(int j=-2;j<=2;j++){
   float u=a+j*.56f;
   g(u,.954f,6.68f,.5f,.074f,.69f,i<0?teak:iron);
   for(int k=-1;k<=1;k++)g(u,1.028f,6.68f+k*.176f,.31f,.107f,.158f,i>0?white:j%2?leaf:apricot,7);
  }
 }
}
void concierge(float x,float y,int s){
 casework(x,y,s*5.81f,7.12f,s);
 box(x,y+.96f,s*5.81f,7.45f,.16f,.89f,walnut,6);
 for(int j=-1;j<=1;j++){
  float a=x+j*2.26f;
  box(a,y+1.12f,s*5.81f,.29f,.19f,.22f,iron);
  box(a,y+1.31f,s*5.81f,.76f,.45f,.086f,ink);
  box(a,y+1.35f,s*5.86f,.67f,.37f,.026f,blue,7);
  journal(a+.71f,y+1.12f,s*5.81f,petrol);
  box(a,y,s*7.41f,.49f,.46f,.49f,slate);
  box(a,y+.46f,s*7.41f,.79f,.144f,.73f,walnut,6);
  box(a,y+.51f,s*7.75f,.79f,.83f,.12f,walnut,6);
 }
 box(x,y,s*9.21f,7.63f,3.19f,.49f,petrol,6);
 lettering(x,y+2.68f,s*8.934f,s,false,"RECEPTION",.076f,ivory);
 for(int row=0;row<5;row++){
  box(x,y+.91f+row*.34f,s*8.9f,6.99f,.055f,.24f,brass);
  for(int i=-7;i<=7;i++)if((i+row*3)%4)box(x+i*.46f,y+.965f+row*.34f,s*8.9f,.347f,.164f,.16f,(row+i)%3?cream:tan,7);
 }
 for(int i=-1;i<=1;i+=2){palm(x+i*4.38f,y,s*6);sideLamp(x+i*3.3f,y+1.12f,s*5.8f);}
}
void libraryBay(float x,float y,int s,int n){
 float z=s*8.83f;
 box(x,y,z,4.89f,2.77f,.55f,walnut,6);
 for(int j=0;j<5;j++){
  float h=y+.26f+j*.471f;
  box(x,h,z-s*.21f,4.93f,.057f,.49f,oak,6);
  for(int i=-10;i<=10;i++){
   int f=(i+11+3*j+n)%7;
   box(x+i*.216f,h+.057f,z-s*.31f,.198f,.28f+.019f*f,.29f,f==0?tan:f<3?petrol:f<5?ruby:navy,6);
  }
 }
 for(int j=-1;j<=1;j+=2){
  float a=x+j*1.33f;
  box(a,y,s*6.3f,.36f,.72f,.57f,brass);
  box(a,y+.72f,s*6.3f,1.18f,.09f,1.34f,walnut,6);
  journal(a,y+.81f,s*6.1f,tan);sideLamp(a,y+.81f,s*6.71f);
  seat(a+j*.88f,y,s*6.3f,-j,mossGreen,.85f);
 }
}
void gymBay(float x,float y,int s){
 for(int j=-1;j<=1;j++){
  float z=s*(6.65f+1.52f*j);
  box(x,y,z,3.42f,.055f,1.48f,slate,6);
  box(x,y+.055f,z,2.42f,.21f,1.02f,grey);
  box(x,y+.265f,z,2.18f,.048f,.88f,ink,6);
  for(int i=-1;i<=1;i+=2){
   box(x+.99f,y+.26f,z+i*.51f,.13f,1.22f,.11f,iron);
   box(x+.47f,y+1.27f,z+i*.51f,1.16f,.078f,.088f,slate);
  }
  box(x+.95f,y+1.35f,z,.21f,.43f,1.12f,ink);
  box(x+.836f,y+1.42f,z,.046f,.29f,.64f,seafoam,7);
  box(x+.8f,y+1.44f,z,.044f,.05f,.46f,petrol,7);
 }
 lampStrip(x,y+3.19f,s*6.5f,3,chrome);
}
void theatre(float y,int s){
 // A small, stepped cabaret house with a clear cross aisle behind row four.
 box(39.96f,y,s*6.34f,4.62f,.18f,5.62f,walnut,6);
 box(42.1f,y+.18f,s*6.34f,.18f,3.01f,5.65f,ink);
 for(int t=-1;t<=1;t+=2)for(int j=0;j<4;j++)
  box(41.82f-.08f*(j%2),y+.18f,s*6.34f+t*(2.67f-.16f*j),.22f,2.91f,.194f,oxblood,6);
 box(41.98f,y+.66f,s*6.34f,.12f,2.12f,3.99f,ivory,7);
 box(41.909f,y+.67f,s*6.34f,.033f,.53f,3.97f,sea,7);
 for(int j=-3;j<=3;j++)box(41.87f,y+1.2f,s*6.34f+.41f*j,.035f,.94f-.21f*ab(j),.42f,0x396060,7);
 box(41.88f,y+2.12f,s*5.13f,.04f,.4f,.4f,apricot,7);
 for(int r=0;r<5;r++){
  float u=36.03f-r*1.38f;
  box(u,y,s*6.44f,1.38f,.04f+.084f*r,5.23f,navy,6);
  for(int j=-2;j<=2;j++)seat(u,y+.04f+.084f*r,s*6.44f+j*.953f,1,r%2?oxblood:ruby,.87f);
  box(u-.57f,y+.04f+.084f*r,s*3.91f,.19f,.015f,.09f,warm,lamp);
 }
}

void grandCourt(float x,float y,U c){
 // The opening occupies x +/- 3.4. Keep 2.1 m above every step,
 // including the landing. Light falls through the well onto the runners.
 for(int side=-1;side<=1;side+=2){
  float z=side*2.54f;
  for(int j=-1;j<=1;j++){
   float a=x+j*3.35f;
   box(a,y,z,.33f,6.58f,.33f,ivory);
   for(int level=0;level<2;level++){
    float h=y+3.4f*level;
    box(a,h,z,.48f,.68f,.48f,walnut,6);
    box(a,h+.68f,z,.52f,.087f,.52f,brass);
    box(a,h+2.88f,z,.56f,.31f,.56f,oak,6);
    box(a,h+2.84f,z,.59f,.06f,.59f,brass);
    for(int k=-1;k<=1;k++)box(a+.09f*k,h+.78f,z-side*.18f,.032f,2.02f,.04f,tan);
    box(a-.194f,h+1.87f,z,.09f,.49f,.17f,warm,lamp);
   }
  }
  box(x,y+3.04f,z,6.86f,.29f,.54f,c,6);
  box(x,y+3.13f,z,6.92f,.05f,.56f,brass);
  for(int j=-6;j<=6;j++)box(x+.5f*j,y+3.47f,side*2.28f,.41f,.84f,.057f,glass,5);
  float a=x-3.23f;
  box(a,y,side*2.04f,.42f,1.19f,.42f,walnut,6);
  box(a,y+1.19f,side*2.04f,.48f,.092f,.48f,brass);
  box(a,y+1.282f,side*2.04f,.26f,.34f,.26f,warm,lamp);
  for(int j=-1;j<=1;j++){
   box(a-.21f,y+.23f,side*2.04f+j*.087f,.038f,.77f,.038f,tan);
  }
  // Glazed return and a clock above the point where the flights start.
  box(x-3.39f,y+3.4f,side*1.65f,.106f,1.12f,1.19f,c,6);
 }
 box(x-3.46f,y+3.29f,0,.15f,1.33f,2.14f,walnut,6);
 roundDial(x-3.56f,y+3.955f,0,.569f,-1,ivory,walnut);
 roundDial(x-3.27f,y+3.955f,0,.569f,1,ivory,walnut);
 float u=x-1.38f;
 box(u,y+5.86f,0,.09f,.73f,.09f,brass);
 for(int tier=0;tier<3;tier++){
  int n=18-tier*4;float r=1.35f-tier*.39f;
  for(int j=0;j<n;j++){
   float theta=j*6.283185f/n,ax=u+r*cosf(theta),z=r*sinf(theta),h=y+5.95f-.37f*tier;
   box(ax,h,z,.35f,.089f,.35f,brass);
   box(ax,h-.47f,z,.14f,.47f,.14f,j%3?0xc0e5e4:warm,j%3?5:lamp);
   if(!(j%3))box(ax,h+.089f,z,.023f,y+6.59f-h-.089f,.023f,brass);
  }
 }
}
void divider(float x,float y,int s,float w){
 box(x,y,s*(w+5.09f)*.5f,.14f,1.03f,w-5.09f,petrol,6);
 box(x,y+1.03f,s*(w+5.09f)*.5f,.18f,.078f,w-5.09f,brass);
 for(int j=0;j<7;j++)box(x,y+1.108f,s*(5.2f+j*.29f),.16f,2.082f,.107f,oak,6);
 picture(x-.12f,y+1.33f,s*(w-1.2f),-1,brass,3);
 box(x,y+1.108f,s*(w-1.18f),.14f,2.082f,2.16f,walnut,6);
}
void cafe(float x,float y,int s){
 casework(x,y,6.33f*s,4.66f,s);
 casework(x,y,8.65f*s,4.69f,s);
 for(int j=-1;j<=1;j++){
  float a=x+1.48f*j;
  box(a,y+.959f,s*8.66f,1.19f,.85f,.61f,j?chrome:oxblood);
  box(a,y+1.08f,s*8.34f,.91f,.44f,.078f,ink);
  for(int i=-1;i<=1;i++){
   box(a+.34f*i,y+1.41f,s*8.26f,.076f,.19f,.13f,brass);
   cup(a+.34f*i,y+1.09f,s*8.21f,ivory);
  }
  box(a,y+.96f,s*6.33f,1.42f,.61f,.66f,glass,5);
  for(int level=0;level<2;level++){
   float h=y+.96f+level*.285f;
   box(a,h,s*6.33f,1.42f,.041f,.68f,chrome);
   for(int j=-2;j<=2;j++){
    box(a+.239f*j,h+.041f,6.33f*s,.215f,.13f,.355f,level?tan:walnut,7);
    box(a+.239f*j,h+.171f,6.33f*s,.216f,.044f,.359f,j%2?cream:apricot,7);
   }
  }
 }
}
void cruisePublic(int d,float y,int s){
 const auto& p=cruisePlan[d];
 for(int i=0;i<p.bays;i++){
  float x=p.centre(i);
  frontage(x,y,s*p.beam,p.pitch(),p.landing(i)?p.veranda:0,0,true,false);
  if(!p.landing(i)&&ab(x+29)>5&&ab(x-13)>5&&(d||!(s<0?x>=-42&&x<=-28:x>=20&&x<=33))){
   float z=3.95f*s;
   box(x,y,z,.29f,3.19f,.29f,ivory);
   box(x,y,z,.38f,.51f,.38f,petrol);
   box(x,y+2.87f,z,.53f,.32f,.53f,walnut);
   box(x,y+2.81f,z,.59f,.06f,.59f,brass);
  }
  lampStrip(x,y+3.19f,s*2.99f,3.91f,oak);
  box(x,y+.003f,s*2.93f,p.pitch(),.012f,.079f,brass);
  if(!d&&p.landing(i))continue;
  lampStrip(x,y+3.19f,s*7.14f,3.87f,brass);
 }
 // Main dining deck. Three outward exits per side have full-width cross aisles.
 if(!d){
  heads(y,s);
  diningCart(-8.52f,y,s);
  if(s<0)galley(-35.36f,y,s);
  else for(int j=0;j<4;j++)tableService(-40.8f+3.34f*j,y,s*7.1f,false,j);
  for(int j=0;j<6;j++){
   float x=-26.52f+j*3.44f;
   tableService(x,y,s*6.97f,s<0,j);
   if(j%2==0)pendantDrum(x,y,s*6.97f,s<0);
  }
  divider(-7.14f,y,s,p.beam);
  palm(-8.24f,y,s*7.05f);
  if(s>0)concierge(4.1f,y,s);
  else{lounge(2.92f,y,-6.97f,true,1);lounge(8.17f,y,-6.97f,true,2);}
  divider(10.95f,y,s,p.beam);
  if(s>0)galley(26.53f,y,s);
  else{
   for(int j=0;j<6;j++)tableService(20.61f+j*3.14f,y,-7.05f,true,j);
   for(int j=0;j<3;j++)pendantDrum(22.1f+j*6.28f,y,-6.98f,true);
  }
  for(int j=0;j<2;j++)tableService(13.33f+j*3.3f,y,s*7.03f,true,j);
  if(s>0)lounge(35.82f,y,6.95f,false,1);
  lounge(44.31f,y,s*6.8f,false,s);
  palm(46.94f,y,8.72f*s);
  return;
 }
 // Entertainment deck. The bar and reading room overlook the aft stair.
 if(s<0){
  cafe(-50.2f,y,s);
  for(int j=0;j<3;j++)libraryBay(-44.52f+5.31f*j,y,s,j);
  divider(-31.5f,y,s,p.beam);
  for(int i=0;i<3;i++)lounge(-28.36f+i*5.46f,y,-6.41f,true,i);
  divider(-14.42f,y,s,p.beam);
  for(int i=0;i<3;i++)gymBay(-11.69f+i*5.01f,y,s);
  divider(1.49f,y,s,p.beam);
  counter(5.41f,y,s,p.beam,true,false);
  for(int j=0;j<3;j++)lounge(11.76f+j*5.79f,y,-6.59f,false,j);
  divider(26.32f,y,s,p.beam);
  theatre(y,s);
  lounge(45.1f,y,-6.61f,true,0);
 }else{
  for(int i=0;i<4;i++)lounge(-50.79f+i*5.42f,y,6.41f,false,i);
  counter(-28,y,s,p.beam,true,true);
  for(int j=0;j<4;j++)tableService(-22.94f+j*3.47f,y,6.73f,false,j);
  divider(-10.1f,y,s,p.beam);
  box(-5.71f,y,6.62f,5.74f,.147f,4.74f,walnut,6);
  piano(-5.29f,y+.147f,6.62f);
  pendantDrum(-5.62f,y,6.62f,true);
  for(int i=0;i<3;i++)lounge(.25f+i*5.31f,y,6.41f,true,i);
  divider(13.92f,y,s,p.beam);cafe(17.48f,y,s);
  for(int j=0;j<5;j++)tableService(22.29f+j*3.4f,y,6.62f,false,j);
  divider(38.73f,y,s,p.beam);counter(42.12f,y,s,p.beam,true,false);
  palm(46.11f,y,7.05f);
 }
}
void cruiseHotel(){
 for(int d=0;d<4;d++){
  const auto& p=cruisePlan[d];
  float y=4.8f+3.4f*d;
  if(d<3)box(.5f*(p.fore+p.aft),y+3.19f,0,p.fore-p.aft,.21f,23.78f,0xc29970,6);
  endFrame(p.aft,y,p.beam,false);endFrame(p.fore,y,p.beam,false);
  directory(p.aft,y,-1,d==0?"DINING":d==1?"LOUNGE":d==2?"DECK 3":"SUITES");
  directory(p.fore,y,1,d==0?"DINING":d==1?"THEATRE":d==2?"DECK 3":"SUITES");
  if(d==0){compassRose(0,y);compassRose(-16.52f,y);}
  if(d==1)compassRose(-4.6f,y);
  if(d>0)weatherDeck(p,y,false,d);
  for(int s=-1;s<=1;s+=2){
   if(d<2)cruisePublic(d,y,s);
   else{
    for(int j=0;j<p.bays;j++){
     suite(p,j,d,s,y);
     lampStrip(p.centre(j),y+3.19f,s*1.83f,4.11f,brass);
    }
    for(int j=1;j<p.bays;j++){
     float a=p.aft+j*p.pitch()+1.76f;
     if(j==2||j==p.bays-2)rescue(a,y,s,p.aisle-.216f);
     else shipboardArt(a,y,s,p.aisle,j);
    }
    box(-3,y,s*1.63f,83.82f,.026f,1.215f,d==2?petrol:oxblood,6);
    for(int side=-1;side<=1;side+=2)box(-3,y+.026f,s*(1.63f+.51f*side),83.82f,.008f,.061f,tan,6);
   }
  }
 }
 grandCourt(-28.9f,4.8f,oxblood);grandCourt(12.7f,4.8f,petrol);
}
void lido(){
 float y=18.4f;
 // Raised tiled lap pool with inset shallow steps at the aft end. The
 // rippled glass skin and contrasting underwater lane strips are cuttable.
 box(-30,y,0,13.6f,.12f,7.31f,0x5ba9af,7);
 for(int j=-6;j<=6;j++)box(-30+j*.97f,y+.12f,0,.91f,.028f,6.6f,j%2?0x459aaf:0x489fb3,7);
 for(int lane=-1;lane<=1;lane++)box(-30,y+.149f,lane*1.84f,12.12f,.013f,.133f,navy,7);
 box(-30,y+.17f,0,12.9f,.48f,6.54f,0x208fba,5);
 for(int j=-13;j<=13;j++)box(-30+j*.463f,y+.65f,.33f*cosf(j*2.7f),.044f,.021f,4.64f+.81f*sinf(j*4.13f),0x98e3da,5);
 for(int s=-1;s<=1;s+=2){
  for(int j=-8;j<=8;j++){
   box(-30+j*.79f,y,3.47f*s,.787f,.8f,.32f,j%2?sea:aqua,7);
   box(-30+j*.79f,y+.8f,3.47f*s,.79f,.092f,.5f,ivory,7);
  }
  box(-30+6.6f*s,y,0,.37f,.81f,6.78f,sea,7);
  box(-30+6.6f*s,y+.81f,0,.44f,.09f,6.78f,ivory,7);
  if(s<0)for(int i=0;i<4;i++){
   box(-37.96f+.33f*i,y,0,.34f,.18f*(i+1),3.18f,teak,6);
   box(-36.21f+.35f*i,y+.14f,0,.35f,.59f-i*.14f,3.18f,seafoam,7);
  }
  for(int j=0;j<7;j++)box(-38.01f+.41f*j,y+.04f,1.55f*s,.059f,.98f+.193f*(3-ab(j-3)),.064f,chrome);
  for(int j=0;j<2;j++)stay({-38.01f+1.23f*j,y+1.01f+.57f*j,s*1.55f},{-36.78f+1.23f*j,y+1.58f-.57f*j,s*1.55f},.067f,chrome);
  for(int i=0;i<18;i++){
   float x=-40.3f+3.76f*i;
   for(int k=-1;k<=1;k+=2){
    float a=x+k*.61f;
    box(a,y,7.53f*s,.85f,.31f,2.26f,teak,6);
    box(a,y+.31f,7.53f*s,.84f,.13f,2.23f,ivory,6);
    box(a,y+.44f,8.25f*s,.84f,.43f,.37f,i%2?petrol:aqua,6);
    box(a,y+.44f,6.94f*s,.78f,.077f,.54f,(i+k)%3?seafoam:apricot,6);
   }
   if(i%2==0){
    box(x+1.84f,y,s*7.63f,.142f,.62f,.14f,white);
    box(x+1.84f,y+.62f,s*7.63f,.71f,.06f,.72f,teak,6);
    cup(x+1.84f,y+.68f,s*7.63f,white);
   }
  }
  // Separate towel stations flank the forward companionway.
  casework(15.46f,y,s*4.92f,4.12f,s);
  for(int j=-2;j<=2;j++)for(int k=0;k<3+(j&1);k++)
   box(15.46f+j*.68f,y+.959f+.112f*k,s*4.92f,.61f,.11f,.52f,k%2?seafoam:white,6);
 }
 // Open-air juice kiosk in the sheltered space between the uptakes.
 for(int i=-1;i<=1;i+=2){
  casework(-2.53f,y,1.77f*i,5.6f,i);
  for(int j=-2;j<=2;j++){
   box(-2.53f+j*1.1f,y,2.69f*i,.23f,.67f,.25f,chrome);
   box(-2.53f+j*1.1f,y+.67f,2.69f*i,.53f,.13f,.53f,aqua,6);
   cup(-2.53f+j*1.1f,y+.959f,i*1.77f,white);
  }
  for(int j=-1;j<=1;j+=2)box(-2.53f+j*2.54f,y,i*1.49f,.098f,2.81f,.098f,teak,6);
 }
 for(int j=-5;j<=5;j++)box(-2.53f+j*.61f,y+2.81f,0,.61f,.13f,4.86f,j%2?cream:aqua,6);
}
