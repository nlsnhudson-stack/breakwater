// Forecourts, service roads and freight berths. All props use the same
// static rows, owners, collision and fracture path as the surrounding city.
// They remain on the ground when a different aircraft takes the runway.
namespace Grounds {
constexpr U ochre=0xfcb931,orange=0xef6b24,signal=0xe8eef0,blue=0x106398,
 sea=0x137d82,rubber=0x1a2024,shadow=0x354652,taxi=0x171c24;
static void tyre(F f,float r,float width,int side){
 for(int i=-2;i<=2;i++){
  float d=(i?ab(i)==1?1.81f:1.24f:2)*r;
  f.b(0,r*(1+i*.4f-.2f),0,width,r*.4f,d,rubber,metal);
 }
 f.b(side*width*.5f,r*.5f,0,.046f,r,1.04f*r,steel,metal);
 f.b(side*(width*.5f+.027f),r*.69f,0,.031f,.62f*r,.62f*r,shadow,metal);
}
static void axle(F f,float half,float r){
 for(int s=-1;s<=1;s+=2)tyre(f.sub(s*half,0,0),r,.661f*r,s);
}
// Grounded variants of the local fleet. Dimensions follow the Kingshaven
// hatchback, saloon, estate and black cab, each in a marked 3.047 m bay.
static void parked(F f,int seed,bool cab=false){
 constexpr U finishes[]={0xffb331,0x92304c,0x1b775e,0x38649b,0x242429,0xdfdfd6,0x607383,
                         0xe8e8eb,0x993732,0x383d47,0x0a9eaa,0xbac2c4,0x4f565c,0x5e8f8d};
 U h=hash(seed);int style=cab?3:h%3;
 U coat=cab?taxi:finishes[(h>>8)%14];
 constexpr float dims[][5]={
  {1.91f,.899f,1.46f,.91f,.307f},{2.34f,.936f,1.47f,.95f,.327f},
  {2.46f,.956f,1.6f,.994f,.342f},{2.4f,1.01f,1.91f,1.11f,.369f}};
 auto d=dims[style];
 float l=d[0],w=d[1],roof=d[2],belt=d[3],r=d[4];
 float mid=style==1?-.127f:-.345f,half=style==1?1.42f:l-.615f,top=cab?half-.28f:half-.445f;
 f.b(0,.205f,0,2*w-.38f,.223f,2*l-.215f,shadow,metal);
 f.b(0,.354f,0,2*w-.115f,belt-.354f,2*l-.03f,coat,metal);
 slope(f,0,belt,mid,2*w-.12f,roof-belt-.068f,2*half,2*w-.336f,2*top,0x344653,metal);
 slope(f,0,roof-.068f,mid,2*w-.317f,.068f,2*top+.032f,2*w-.419f,2*top-.108f,coat,metal);
 for(int s=-1;s<=1;s+=2){
  axle(f.sub(0,0,l*.633f*s),w-.107f,r);
  f.b(0,.269f,s*(l-.06f),2*w-.128f,.157f,.137f,iron,metal);
  f.b(0,.416f,s*l,.502f,.127f,.054f,s>0?chalk:ochre,metal);
  f.b(s*(w-.246f),belt-.229f,l,.318f,.134f,.076f,signal,metal);
  f.b(s*(w-.215f),belt-.28f,-l,.237f,.224f,.061f,red,metal);
  f.b(s*(w-.096f),belt,mid,.082f,roof-belt-.024f,.128f,rubber,metal);
  f.b(s*(w+.023f),belt-.025f,mid+top,.211f,.101f,.169f,coat,metal);
  for(int j=-1;j<=1;j+=2){
   f.b(s*(w-.048f),belt-.097f,mid+j*top*.62f,.039f,.041f,.167f,steel,metal);
   for(int k=0;k<5;k++){
    float dh=(roof-belt)/5;
    f.b(s*(w-.082f-k*.019f),belt+k*dh,mid+j*(half-(half-top)*(k+.5f)*.2f),
        .086f,dh+.002f,(half-top)*.2f+.079f,coat,metal);
   }
  }
 }
 f.b(0,.59f,l,.806f,.18f,.032f,rubber,metal);
 for(int j=-2;j<=2;j++)f.b(j*.137f,.6f,l+.022f,.051f,.154f,.014f,steel,metal);
 if(cab){
  f.b(0,roof,0,.712f,.237f,.169f,ochre,metal);
  f.sub(0,0,0,2).text("TAXI",0,roof+.043f,-.098f,.144f,ink,.81f,metal);
 }
}
static void shuttle(F f,bool express){
 U paint=express?0x057b82:navy;
 f.b(0,.307f,0,2.15f,.451f,9.81f,iron,metal);
 for(int s=-1;s<=1;s+=2){
  axle(f.sub(0,0,s*3.11f),1.053f,.446f);
  f.b(0,.578f,4.991f*s,2.376f,.607f,.224f,paint,metal);
  f.b(0,1.185f,s*5.016f,2.331f,1.364f,.097f,glass,pane);
  f.b(0,2.549f,s*5.014f,2.37f,.331f,.134f,paint,metal);
  f.b(s*.831f,.763f,5.119f,.39f,.223f,.079f,chalk,metal);
  f.b(s*.958f,.681f,-5.125f,.205f,.384f,.081f,red,metal);
  f.b(s*1.141f,.57f,0,.12f,.714f,9.82f,paint,metal);
  f.b(s*1.144f,1.284f,0,.124f,.119f,9.82f,ochre,metal);
  f.b(s*1.141f,2.555f,0,.12f,.34f,9.83f,paint,metal);
  for(int j=-4;j<=4;j++){
   F bay=f.sub(0,0,j*1.099f);
   bay.b(1.138f*s,1.403f,0,.078f,1.152f,1.084f,glass,pane);
   bay.b(1.142f*s,1.39f,.536f,.121f,1.18f,.071f,ink,metal);
   bay.b(.752f*s,.76f,0,.639f,.381f,.53f,blue,wood);
   bay.b(.752f*s,1.136f,-.224f,.61f,.539f,.098f,blue,wood);
  }
 }
 f.b(0,2.871f,0,2.403f,.115f,10.209f,signal,metal);
 f.b(0,2.985f,-1.68f,1.62f,.198f,3.16f,steel,metal);
 F sign=f.sub(0,2.392f,5.126f,2);
 Marks::panel(sign,express?"A1 AIRPORT":"P1 PARKING",2.056f,.403f,rubber,ochre);
}
static void flood(F f,float h){
 f.b(0,0,0,.63f,.734f,.63f,stone);
 f.b(0,.734f,0,.233f,h-.732f,.238f,steel,metal);
 f.b(0,h-.2f,0,3.323f,.24f,.352f,iron,metal);
 for(int k=-2;k<=2;k++){
  f.b(.66f*k,h,0,.628f,.88f,.49f,iron,metal);
  f.b(.66f*k,h+.054f,-.261f,.536f,.77f,.086f,signal,lamp);
  f.b(.66f*k,h-.085f,-.204f,.525f,.113f,.434f,cream,lamp);
 }
 f.b(0,h+.88f,0,.145f,.181f,.148f,red,lamp);
}
static void fence(F line,int n,float pitch=6){
 for(int i=0;i<n;i++){
  F f=line.sub(i*pitch,0,0).item();
  f.b(0,-.111f,0,.136f,2.52f,.143f,shadow,metal);
  for(int j=0;j<5;j++)f.b(pitch*.5f,.14f+j*.491f,0,pitch-.117f,.064f,.062f,steel,metal);
  for(int j=1;j<10;j++)f.b(pitch*.1f*j,.143f,0,.033f,2,.04f,shadow,metal);
 }
 line.sub(n*pitch,0,0).item().b(0,-.11f,0,.136f,2.52f,.143f,shadow,metal);
}
static void bollard(F f){
 f.b(0,0,0,.172f,.889f,.169f,steel,metal);
 f.b(0,.663f,0,.18f,.127f,.18f,ochre,metal);
 f.b(0,.884f,0,.174f,.072f,.176f,ink,metal);
}
static void meadow(F f,int trees,int seed){
 for(int j=0;j<trees;j++){
  F a=f.sub(j*6,0,0).item();
  a.b(0,-.103f,0,6,.153f,4,0x778851,1);
  a.b(0,.048f,1.91f,6,.169f,.18f,stone);
  a.b(0,.048f,-1.91f,6,.169f,.18f,stone);
  tree(a.sub(0,.05f,.26f),seed+7*j,.91f+hash(seed+j)%12*.04f);
  for(int k=0;k<6;k++){
   float x=(k-2.5f)*.982f;
   a.b(x,.05f,-1.24f,1,.672f+hash(seed+j+k)%27*.01f,.94f,tint(0x507138,int(hash(j*72+k)%21)-10),leaf);
  }
 }
}
static void shelter(F f,const char* label,U color){
 f.b(0,0,.871f,6.71f,2.44f,.11f,glass,pane);
 for(int s=-1;s<=1;s+=2){
  f.b(s*3.34f,0,0,.11f,2.44f,1.7f,glass,pane);
  for(int k=-1;k<=1;k+=2)f.b(s*3.34f,0,.86f*k,.144f,2.47f,.148f,color,metal);
  bench(f.sub(1.43f*s,0,.374f));
 }
 f.b(0,2.42f,0,7,.191f,2.239f,color,metal);
 Marks::panel(f.sub(0,2.216f,-1.158f),label,6.82f,.689f,color);
 mount(f.sub(0,0,.15f),2.42f,chalk);
}
static void forecourt(F a){
 // Marked drop off and pick up loop joins the arrivals kerb and the
 // pre-existing northbound access road. Keep a clear six metre entrance.
 F d=a.sub(-7,.009f,8.75f);
 d.b(0,-.141f,0,50,.141f,13.6f,0x4b5257,2);
 d.b(0,.002f,6.42f,49,.011f,.134f,ochre,2);
 for(int j=-11;j<=11;j++)d.b(j*2,.002f,-.485f,.986f,.009f,.116f,chalk,2);
 for(int j=-1;j<=1;j+=2)d.b(j*22.02f,-.14f,-6.29f,5.91f,.14f,10.38f,0x51585e,2);
 d.b(0,-.139f,9.977f,50,.236f,6.287f,0xb4afa6);
 for(int j=-2;j<=2;j++){
  d.b(7+j*.78f,.017f,0,.42f,.011f,13.26f,chalk,2);
  d.b(7+j*.78f,.096f,7.163f,.433f,.01f,.772f,0xd8bf8b);
 }
 for(int k=-8;k<=7;k++)if(ab(k*3.09f-7)>3.5f)bollard(d.sub(k*3.09f,.097f,7.154f).item());
 for(int j=0;j<3;j++)parked(d.sub(-1.85f-j*5.92f,0,4.62f,1).item(),j+8,true);
 parked(d.sub(14.4f,0,4.74f,1).item(),19);
 shuttle(d.sub(-8.71f,0,-3.48f,3).item(),true);
 for(int j=0;j<4;j++){
  F pad=d.sub(-20.22f+j*6.1f,.097f,11.92f).item();
  for(int k=0;k<3;k++)Marks::luggage(pad.sub(k*.651f,0,0),accent(j*4+k));
 }
 for(int j=-1;j<=1;j+=2){
  for(int i=0;i<3;i++)for(int k=0;k<15;k++){
   int seed=(j+1)*417+47*i+k;
   if(hash(seed)%100<23||(!k&&!i)||(i==1&&k==7))continue;
   float x=j*(40.5235f+k*3.047f),z=3.705f+8.047f*i;
   parked(a.sub(x,-.05f,z,hash(seed+4)%2?0:2).item(),seed);
  }
  F pay=a.sub(j*39.99f,-.047f,4.16f).item();
  pay.b(0,0,0,1.12f,1.979f,.657f,navy,metal);
  pay.b(0,1.124f,-.333f,.765f,.472f,.052f,0x579089,lit);
  pay.b(0,.88f,-.37f,.697f,.086f,.116f,steel,metal);
  Marks::panel(pay.sub(0,1.961f,0),"PAY HERE",1.472f,.417f,navy);
  for(int k=0;k<5;k++)Props::buggy(a.sub(j*35.5f,-.05f,2.56f+k*1.119f,1).item(),true);
  meadow(a.sub(j*95,-.04f,4,3),8,20+j);
  fence(a.sub(j*93,-.05f,54,3),5);
  boards(a.sub(j*45,-.05f,-.31f),j>0?"SHORT STAY":"CAR HIRE",navy);
 }
 a.b(-48,-.143f,-8.99f,84,.143f,17.94f,0x555a61,2);
 way(a.sub(-89,0,-6),89,8,false);
 a.b(-50,-.082f,-15.69f,75,.176f,4.37f,0xb0ada4);
 for(int j=0;j<4;j++){
  float x=-25-j*17.44f;
  shelter(a.sub(x,.094f,-15.64f,2).item(),j%2?"PARK AND RIDE":"AIRPORT EXPRESS",j%2?navy:blue);
  if(j!=2)shuttle(a.sub(x,0,-11.65f,3).item(),j==0);
  Marks::lampPost(a.sub(x-5,.094f,-16.766f).item(),5.24f,navy);
  for(int k=0;k<2;k++)a.b(x-6.85f+k*13.7f,.006f,-11.608f,.104f,.014f,3.098f,ochre,2);
 }
 meadow(a.sub(-105,-.05f,-21.46f),16,94);
 meadow(a.sub(14,-.05f,-16.23f),20,7);
 for(int k=0;k<5;k++)Marks::flag(a.sub(17+11*k,-.05f,-11.1f).item(),6.5f,k%2?blue:sea);
}
// Service carts with baggage dollies, ground power trolleys and rolling
// passenger stairs. All wheels and loads are separate cuttable pieces.
static void tug(F f,int n){
 axle(f.sub(0,0,-.91f),.781f,.309f);
 axle(f.sub(0,0,.96f),.781f,.309f);
 f.b(0,.287f,0,1.632f,.571f,2.96f,ochre,metal);
 f.b(0,.849f,-.316f,1.624f,1.206f,1.586f,glass,pane);
 for(int s=-1;s<=1;s+=2)for(int k=-1;k<=1;k+=2)
  f.b(s*.794f,.84f,k*.77f-.316f,.114f,1.217f,.112f,rubber,metal);
 f.b(0,2.05f,-.316f,1.817f,.196f,1.828f,signal,metal);
 f.b(.45f,2.216f,0,.19f,.227f,.19f,orange,lamp);
 for(int j=0;j<n;j++){
  F tray=f.sub(0,0,-3.47f-3.506f*j).item();
  tray.b(0,.377f,1.713f,.142f,.129f,1.27f,iron,metal);
  tray.b(0,.342f,0,1.774f,.177f,2.326f,steel,metal);
  for(int k=-1;k<=1;k+=2){
   axle(tray.sub(0,0,.808f*k),.745f,.231f);
   tray.b(0,.514f,k*1.137f,1.77f,.781f,.095f,blue,metal);
   tray.b(k*.849f,.518f,0,.085f,.239f,2.252f,blue,metal);
  }
  for(int k=0;k<5;k++)for(int s=-1;s<=1;s+=2)
   Marks::luggage(tray.sub(.367f*s,.519f,.397f*(k-2)),accent(77*n+91*j+k*16+s));
 }
}
static void stairs(F f){
 for(int j=-1;j<=1;j+=2){
  axle(f.sub(0,0,3+j*1.883f),.799f,.272f);
  f.b(j*.81f,.376f,2.883f,.14f,.198f,4.98f,iron,metal);
  f.b(j*.81f,.576f,5.27f,.164f,2.343f,.16f,iron,metal);
  f.b(j*.81f,.576f,4.29f,.164f,2.343f,.16f,iron,metal);
  Marks::rail(f.sub(j*.841f,3.08f,4.885f,1),1.322f,ochre,3);
 }
 Marks::flight(f,1.778f,3.08f,4.228f,signal,16,metal);
 for(int k=0;k<16;k++)for(int j=-1;j<=1;j+=2){
  f.b(.853f*j,.191f*k,(k+.5f)*.26425f,.089f,1.02f,.073f,steel,metal);
  f.b(.853f*j,.191f*k+.956f,(k+.5f)*.26425f,.103f,.232f,.269f,ochre,metal);
 }
 f.b(0,2.893f,4.889f,1.793f,.187f,1.326f,signal,metal);
}
static void jetway(F f,int gate){
 for(int j=0;j<4;j++){
  F p=f.sub(0,0,2.24f+4.48f*j);
  p.b(0,3.051f,0,3.212f,.403f,4.48f,steel,metal);
  p.b(0,6.091f,0,3.43f,.271f,4.48f,signal,metal);
  for(int s=-1;s<=1;s+=2){
   p.b(s*1.534f,3.454f,0,.146f,.769f,4.48f,blue,metal);
   p.b(s*1.534f,4.223f,0,.087f,1.868f,4.48f,glass,pane);
   for(int i=-1;i<=1;i++)p.b(s*1.534f,4.22f,i*1.478f,.145f,1.875f,.125f,signal,metal);
   if(j==1||j==3)p.b(s*1.21f,.0f,0,.288f,3.051f,.289f,iron,metal);
  }
  mount(p,6.091f,cream);
 }
 f.b(0,3.273f,18.04f,3.569f,3.243f,.248f,shadow,metal);
 f.b(0,3.619f,18.174f,2.808f,2.55f,.145f,navy,metal);
 char number[]={'G',char('0'+gate),0};
 Marks::panel(f.sub(0,4.215f,18.271f,2),number,1.93f,1.286f,ink,ochre);
}
// Two local maintenance stands. These are parked, cuttable workshop
// airframes, mechanically separate from the four scheduled flights.
static void regional(F f,U stripe){
 for(int k=0;k<46;k++){
  float z=-10.24f+(k+.5f)*.445f;
  float r=mn(1.242f,mn(.263f+.134f*k,.164f+.242f*(45-k)));
  float y=2.6f+mx(0,-5-z)*.176f;
  f.b(0,y-r,z,1.128f*r,2*r,.447f,signal,metal);
  f.b(0,y-r*.791f,z,1.70f*r,1.58f*r,.447f,signal,metal);
  f.b(0,y-r*.456f,z,2*r,.92f*r,.447f,k>38?stripe:signal,metal);
  f.b(0,y-r*.651f,z,1.897f*r,.178f*r,.448f,stripe,metal);
  if(k>8&&k<37&&k%2)for(int s=-1;s<=1;s+=2)
   f.b(s*r,y+.131f,z,.067f,.343f,.263f,shadow,metal);
  if(k>=38&&k<43){
   f.b(0,y+.161f,z,2.036f*r,.29f,.448f,shadow,metal);
   f.b(0,y+.44f,z,1.762f*r,.212f,.448f,shadow,metal);
  }
 }
 for(int k=0;k<19;k++){
  float h=.31f*k;
  f.b(0,3.61f+h,-7.65f-.107f*k,.309f,.314f,4.29f-.133f*k,k%9==3?ochre:stripe,metal);
 }
 for(int j=-1;j<=1;j+=2){
  for(int k=0;k<27;k++){
   float q=k/26.f;
   f.b(j*(.926f+k*.413f),2.031f+q*.476f,-.58f-2.758f*q,.419f,.413f-.245f*q,4.57f-3.464f*q,signal,metal);
   f.b(j*(.926f+k*.413f),2.028f+q*.476f,-2.817f-1.026f*q,.418f,.417f-.245f*q,.117f,steel,metal);
  }
  f.b(j*11.688f,2.54f,-3.329f,.156f,1.152f,1.103f,stripe,metal);
  f.b(j*11.699f,3.694f,-2.949f,.201f,.136f,.246f,j>0?red:0x48db8c,lamp);
  for(int k=0;k<12;k++)
   f.b(j*(.17f+.334f*k),7.648f,-8.861f-.082f*k,.344f,.212f,2.338f-.123f*k,signal,metal);
  // Small underwing turbofans and their struts.
  F e=f.sub(j*4.145f,.823f,.719f);
  e.b(0,.78f,-.912f,.39f,.894f,2.628f,steel,metal);
  for(int k=-3;k<=3;k++){
   float dy=.219f*k,wide=1.659f*__builtin_sqrtf(1-dy*dy/.679f);
   e.b(0,dy+.658f,0,wide,.221f,2.854f,stripe,metal);
   e.b(0,dy+.658f,1.423f,wide,.221f,.187f,steel,metal);
   if(k&&ab(k)==3)continue;
   e.b(0,dy+.658f,1.539f,wide*.818f,.223f,.083f,rubber,metal);
  }
  for(int k=0;k<12;k++)e.b(.375f*sinf(k*.524f),.713f+.377f*cosf(k*.524f),1.613f,.073f,.127f,.076f,steel,metal);
  e.b(0,.635f,1.59f,.23f,.212f,.218f,steel,metal);
  f.b(j*2.133f,.481f,-1.18f,.192f,1.642f,.192f,iron,metal);
  axle(f.sub(j*2.133f,0,-1.18f),.206f,.419f);
 }
 f.b(0,.421f,6.56f,.162f,1.165f,.169f,steel,metal);
 axle(f.sub(0,0,6.56f),.177f,.386f);
}
static void airfield(F a){
 for(int j=-1;j<=1;j+=2){
  a.b(j*116,-.164f,34,48,.159f,44,0x7f8384,2);
  a.b(j*116,-.165f,6,48,.161f,12,0x545d61,2);
  fence(a.sub(j*140,-.05f,1,3),9);
  flood(a.sub(j*87,-.05f,51,2).item(),11.82f);
  flood(a.sub(j*150,0,58,2).item(),11.82f);
  flood(a.sub(j*38,-.048f,56,2).item(),9.84f);
  F stand=a.sub(j*116,-.002f,71,2);
  for(int k=0;k<3;k++){
   stand.b(0,.011f,-12+7*k,24.73f,.013f,.111f,ochre,2);
   for(int s=-1;s<=1;s+=2)stand.b(s*13.49f,.011f,-9+k*9,.125f,.012f,7.676f,signal,2);
  }
  regional(stand.item(),j>0?blue:ox);
  stairs(stand.sub(-6.97f,0,5.76f,1).item());
  for(int k=-2;k<=2;k++)bollard(a.sub(j*136,-.002f,70+k*4).item());
  for(int k=0;k<8;k++){
   F wall=a.sub(j*135,-.04f,18+k*4.75f).item();
   Marks::container(wall,k%2?steel:blue,false);
   if(!(k%3))Marks::container(wall.sub(0,2.6f,0),signal,false);
  }
  tug(a.sub(j*125,-.005f,35).item(),3);
  for(int k=0;k<4;k++)stairs(a.sub(j*(99+4.75f*k),-.005f,37).item());
  for(int k=0;k<5;k++)for(int i=0;i<4;i++)
   Props::cargo(a.sub(j*(101+3.52f*k),-.005f,18+1.38f*i).item(),i%2);
  jetway(a.sub(j*24.7f,0,56.134f).item(),j>0?2:1);
  tug(a.sub(j*15,0,74).item(),3);
  tug(a.sub(j*42,0,71,j>0?1:3).item(),4);
  stairs(a.sub(j*53,0,64).item());
  shuttle(a.sub(j*77,0,73,j>0?1:3).item(),true);
  for(int k=-2;k<=2;k++){
   F g=a.sub(j*63,0,42);
   Props::cargo(g.sub(j*15.935f,0,k*4.016f).item(),k%2?1:0);
   Props::cargo(g.sub(-j*15.731f,0,k*4.212f).item(),k==1?1:0);
  }
  // Rolling platform, tool carts and a dismounted wing in each hangar.
  F g=a.sub(j*63,0,42);
  for(int s=-1;s<=1;s+=2){
   stairs(g.sub(s*9,0,-4.85f).item());
   till(g.sub(s*9,0,5).item(),3.67f,iron);
   for(int k=-1;k<=1;k++)Props::cargo(g.sub(6*s,0,k*3).item(),0);
  }
  F wing=g.item();
  for(int k=0;k<8;k++)wing.b(0,1.73f+.07f*k,-8+k*.51f,22-k*.97f,.206f,.523f,k%4?signal:steel,metal);
  for(int k=-1;k<=1;k++){
   F support=wing.sub(k*6,0,-6);
   support.b(0,0,0,.136f,1.75f,4.216f,steel,metal);
   support.b(0,1.744f,0,.624f,.138f,4.216f,iron,metal);
  }
  for(int k=0;k<11;k++){
   a.b(j*63,.004f,60+k*2.314f,2.04f,.014f,.109f,ochre,2);
   a.b(j*37,.002f,60+k*2.317f,.156f,.014f,.984f,signal,2);
  }
 }
 // Clear taxiway and runway. The furthest apron equipment is at z=86 m
 // from the terminal frontage. The parallel perimeter runs beyond the strip.
 fence(a.sub(-1200,-.05f,266),400);
 for(int j=-30;j<=30;j++){
  if(j%4)continue;
  F h=a.sub(j*39.1f,-.05f,259).item();
  h.b(0,0,0,.094f,.654f,.092f,steel,metal);
  h.b(0,.653f,0,.192f,.131f,.191f,red,lamp);
 }
}
// Portside freight. Articulated wagons, pipe racks, covered sheds and two
// new working berths flank the original warehouse and container cranes.
static void wagon(F f,U coat,U box){
 f.b(0,.36f,-.2f,2.08f,.47f,9.14f,iron,metal);
 for(int j=0;j<3;j++)axle(f.sub(0,0,j==2?3.091f:-3.61f+1.14f*j),1.048f,.457f);
 f.b(0,.75f,3.159f,2.411f,1.019f,2.658f,coat,metal);
 f.b(0,1.769f,3.176f,2.284f,1.146f,2.457f,glass,pane);
 f.b(0,2.903f,3.18f,2.415f,.514f,2.648f,coat,metal);
 f.b(0,3.417f,2.74f,2.251f,.281f,1.752f,signal,metal);
 f.b(0,.631f,4.462f,2.447f,.315f,.216f,shadow,metal);
 for(int s=-1;s<=1;s+=2){
  for(int k=0;k<2;k++)f.b(s*1.114f,1.744f,1.966f+k*2.381f,.125f,1.174f,.132f,coat,metal);
  f.b(s*1.259f,2.17f,4.244f,.171f,.397f,.091f,ink,metal);
  f.b(s*1.169f,2.476f,4.242f,.298f,.073f,.079f,ink,metal);
  f.b(s*.911f,1.073f,4.506f,.419f,.238f,.084f,chalk,metal);
  f.b(s*.98f,.746f,-4.806f,.282f,.161f,.18f,red,metal);
 }
 for(int k=0;k<5;k++)f.b(0,1.034f+.133f*k,4.508f,1.19f,.08f,.051f,shadow,metal);
 f.b(0,.826f,-1.572f,2.434f,.262f,6.318f,steel,metal);
 Marks::container(f.sub(0,1.088f,-1.573f,1),box,false);
}
static void store(F f,const char* name,U panels){
 f.b(0,-.137f,0,48,.149f,31,0x9a948a);
 for(int i=-1;i<=1;i+=2){
  f.b(i*23.81f,0,0,.38f,8.79f,30.98f,panels,metal);
  for(int j=-4;j<=4;j++){
   float z=j*3.396f;
   f.b(i*24.06f,0,z,.166f,8.843f,.147f,iron,metal);
   f.b(i*24.05f,5.962f,z,.143f,1.574f,3.226f,glass,pane);
  }
  F wall=f.sub(0,0,15.305f*i,i>0?2:0);
  for(int k=-1;k<=1;k++){
   F bay=wall.sub(k*15.98f,0,0);
   bay.b(0,5.318f,0,15.98f,3.481f,.369f,panels,metal);
   for(int s=-1;s<=1;s+=2){
    bay.b(s*6.362f,0,0,3.252f,5.32f,.368f,Marks::tile,brick);
    bay.b(s*4.636f,0,-.161f,.209f,5.342f,.278f,ochre,metal);
    for(int j=1;j<6;j++)bay.b(s*4.634f,j*.425f,-.292f,.215f,.183f,.038f,ink,metal);
   }
   for(int j=0;j<6;j++)bay.b(0,4.983f+j*.211f,-.205f,9.141f,.207f,.138f,steel,metal);
   bay.b(0,6.28f,-.707f,10.92f,.178f,1.916f,steel,metal);
   mount(bay.sub(0,0,-1.269f),6.28f,chalk);
  }
  Marks::panel(wall.sub(0,6.822f,-.248f),name,21,1.418f,navy);
 }
 for(int j=-2;j<=2;j++){
  F row=f.sub(0,0,j*6.12f);
  row.b(0,8.426f,0,48,.376f,.378f,iron,metal);
  for(int s=-1;s<=1;s+=2){
   F rack=row.sub(8.13f*s,0,0).item();
   for(int i=-1;i<=1;i+=2)for(int k=-1;k<=1;k+=2)
    rack.b(i*1.581f,0,k*2.537f,.121f,8.43f,.124f,blue,metal);
   for(int k=0;k<4;k++){
    rack.b(0,1.694f*k,0,3.256f,.14f,5.282f,ochre,metal);
    for(int i=-1;i<=1;i++){
     F b=rack.sub(0,.14f+1.694f*k,i*1.596f);
     b.b(0,0,0,2.857f,1.342f,1.446f,i==k?oak:accent(i+47*k+j),wood);
     for(int x=-1;x<=1;x+=2)b.b(x*1.009f,0,0,.085f,1.348f,1.457f,steel,metal);
    }
   }
  }
  for(int k=-1;k<=1;k++)mount(row.sub(k*15,0,0),8.426f,chalk);
 }
 for(int j=-2;j<=2;j++){
  F ridge=f.sub(j*9.595f,8.781f,0);
  for(int k=0;k<13;k++){
   float h=(k+.5f)*.215f;
   ridge.b((k-6)*.74f,h-.1075f,0,.75f,.306f,31.41f,steel,metal);
   for(int s=-1;s<=1;s+=2)ridge.b((k-6)*.74f,0,s*15.401f,.74f,h,.174f,panels,metal);
  }
  ridge.b(4.624f,0,0,.177f,2.839f,31.26f,glass,pane);
  for(int k=-4;k<=4;k++)ridge.b(4.71f,0,k*3.556f,.133f,2.87f,.102f,iron,metal);
 }
}
static void tank(F f,float r,float height,U c){
 for(int i=-9;i<=9;i++){
  float w=2*r*__builtin_sqrtf(1-i*i/(9.6f*9.6f));
  float z=i*r/9.5f;
  f.b(0,0,z,w,height,r/9.5f+.002f,c,metal);
  f.b(0,height,z,w,.191f,r/9.5f+.002f,steel,metal);
  for(int k=0;k<4;k++)
   f.b(0,.29f+(height-.7f)*k/3,z,w+.162f,.216f,r/9.5f+.057f,k==2?ox:shadow,metal);
 }
 f.b(0,height,0,.674f,.717f,.674f,ink,metal);
 f.b(0,height+.705f,0,.841f,.138f,.841f,steel,metal);
 for(int j=-1;j<=1;j+=2)f.b(j*.43f,0,-r-.071f,.084f,height+1.175f,.137f,ochre,metal);
 int n=int(height/.337f)+3;
 for(int j=0;j<n;j++)f.b(0,.318f*j+.376f,-r-.108f,.854f,.062f,.164f,steel,metal);
}
static void oilYard(F f){
 for(int i=-1;i<=1;i++)for(int j=-1;j<=1;j++){
  F cell=f.sub(i*13,0,j*12).item();
  tank(cell,4.823f,15-(j+1)*3.03f,i==1?signal:0xb2b4b2);
 }
 for(int j=-1;j<=1;j++){
  F pipe=f.sub(0,0,j*12+5.32f).item();
  for(int i=-2;i<=2;i++){
   pipe.b(i*8.32f,0,0,.203f,1.455f,.191f,iron,metal);
   pipe.b(i*8.32f,1.355f,0,.228f,.106f,1.135f,iron,metal);
  }
  for(int k=-1;k<=1;k++)pipe.b(0,1.461f,.319f*k,38,.239f,.228f,k?steel:ox,metal);
  for(int i=-1;i<=1;i++){
   pipe.b(i*13,1.693f,0,.201f,.72f,.201f,ochre,metal);
   pipe.b(i*13,2.413f,-.637f,.201f,.207f,1.47f,ochre,metal);
  }
 }
 for(int j=-1;j<=1;j+=2)fence(f.sub(j*20.8f,0,-18,3),6);
}
static void bollards(F f){
 for(int k=-7;k<=7;k++){
  F b=f.sub(k*8,0,55.711f).item();
  b.b(0,-5.15f,0,8,5.23f,.582f,Marks::ashlar,brick);
  b.b(0,.079f,-.192f,.492f,.611f,.51f,ink,metal);
  b.b(0,.688f,-.192f,.739f,.166f,.667f,ochre,metal);
  for(int j=-1;j<=1;j+=2){
   b.b(j*2,-2.481f,.459f,1.23f,2.502f,.358f,rubber,metal);
   b.b(j*2,-2.404f,.651f,1.1f,2.301f,.037f,slate,metal);
  }
 }
}
static void railGap(F f,float half,float entry){
 for(int j=-1;j<=1;j+=2){
  float end=j*half,w=ab(entry-end)-1.514f;
  Marks::rail(f.sub(end-j*w*.5f,0,0),w,signal,int(w/1.78f));
 }
}
// The gangway runs from the quay at local z=56 to an opening in the
// ship's rail. The oil carrier and the pilot tug use different hull forms.
static void berth(F quay,bool tanker){
 float half=tanker?33.f:14.f,r=tanker?7.3f:4.77f,y=tanker?2.319f:1.319f;
 float gap=tanker?-21.f:7.f;
 U c=tanker?0x356861:0x25375b;
 F ship=quay.sub(0,y,60+r).item();
 for(int i=-1;i<=1;i+=2){
  ship.b(0,-5.412f,i*(r-.165f),2*half,3.338f,.33f,0x842f29,metal);
  ship.b(0,-2.103f,i*(r-.165f),2*half,1.85f,.33f,c,metal);
  ship.b(0,-1.803f,i*r,2*half,.147f,.159f,cream,metal);
  ship.b(i*(half-.185f),-5.412f,0,.37f,5.131f,2*r-.652f,c,metal);
  int n=i<0?5:11;
  for(int k=0;k<n;k++){
   float w=2*r*(1-(k+.5f)/n*(i>0?.95f:.38f));
   float x=i*(half+.767f*(k+.5f)),rise=i>0?.069f*k:0;
   F section=ship.sub(x,0,0);
   section.b(0,-4.73f,0,.769f,4.442f,w,c,metal);
   section.b(0,-.288f,0,.769f,.288f+rise,w,shadow,metal);
   for(int j=-1;j<=1;j+=2){
    section.b(0,rise,j*(w*.5f-.107f),.773f,.86f,.218f,signal,metal);
    section.b(0,rise+.86f,j*(w*.5f-.107f),.778f,.132f,.232f,ink,metal);
   }
  }
  for(int k=-1;k<=1;k++){
   F bit=ship.sub(i*(half-1.7f),0,k*(r-1.41f));
   bit.b(0,0,0,1.26f,.113f,.676f,shadow,metal);
   for(int j=-1;j<=1;j+=2)bit.b(.369f*j,.113f,0,.309f,.536f,.311f,ochre,metal);
  }
 }
 ship.b(0,-.313f,0,2*half,.313f,2*r,0x707878,metal);
 Marks::rail(ship.sub(0,0,r-.112f),2*half,signal,int(half));
 railGap(ship.sub(0,0,-r+.112f),half,gap);
 Marks::panel(ship.sub(half-5,-1.524f,-r-.068f),tanker?"SANDPIPER":"CURLEW",8.71f,1.173f,c);
 F ramp=quay.sub(gap,.033f,56).item();
 int steps=tanker?12:8;
 Marks::flight(ramp,2.48f,y-.033f,4.01f,steel,steps,metal);
 for(int j=-1;j<=1;j+=2)for(int k=0;k<steps;k++){
  F b=ramp.sub(j*1.174f,(k+1)*(y-.033f)/steps,(k+.5f)*4/steps);
  b.b(0,0,0,.072f,1.094f,.074f,signal,metal);
  b.b(0,.994f,0,.089f,.214f,4.f/steps+.017f,ochre,metal);
 }
 F house=ship.sub(tanker?-23:-2,0,.42f);
 float width=tanker?13.f:8.f,depth=tanker?8.1f:5.06f;
 int floors=tanker?3:1;
 for(int n=0;n<floors;n++){
  F deck=house.sub(0,n*3.4f,0);
  for(int k=0;k<4;k++){
   float dist=k%2?width:depth;
   F wall=deck.sub(0,0,0,k).sub(0,0,-.5f*dist+.107f);
   Marks::curtain(wall,k%2?depth:width,3.174f,3,k==0?1.95f:0,n==floors-1?signal:cream);
  }
  deck.b(0,3.174f,0,width+1.812f,.226f,depth+1.515f,n==floors-1?c:steel,metal);
  for(int k=-1;k<=1;k++)desk(deck.sub(1.91f*k,0,depth*.5f-.66f),k+6*n);
  for(int k=-1;k<=1;k+=2)bench(deck.sub(k*(width*.5f-.9f),0,-1.14f,k==1?1:3));
  mount(deck,3.174f,cream);
 }
 F bridge=house.sub(0,floors*3.4f,0);
 bridge.b(-1.93f,0,0,1.732f,3.361f,2.229f,red,metal);
 bridge.b(-1.93f,3.361f,0,1.826f,.938f,2.31f,rubber,metal);
 bridge.b(1.241f,0,0,.228f,6.71f,.231f,signal,metal);
 bridge.b(1.241f,5.36f,0,4.873f,.142f,.341f,signal,metal);
 bridge.b(1.241f,6.71f,0,.319f,.21f,.334f,red,lamp);
 Marks::flag(bridge.sub(width*.389f,0,-1.738f),3.46f,c);
 if(tanker){
  for(int j=-1;j<=1;j+=2){
   for(int k=0;k<8;k++){
    F hatch=ship.sub(-11+k*5.304f,0,j*3.39f);
    hatch.b(0,0,0,4.769f,.293f,3.915f,iron,metal);
    hatch.b(0,.293f,0,4.481f,.247f,3.774f,sea,metal);
    hatch.b(.297f,.54f,0,1.272f,.186f,1.113f,steel,metal);
    hatch.b(.297f,.726f,0,.271f,.322f,.27f,ochre,metal);
    hatch.b(.297f,1.048f,0,.785f,.074f,.144f,ox,metal);
   }
   for(int k=0;k<10;k++)ship.b(-12+k*4.31f,0,j*.862f,.207f,1.457f,.198f,iron,metal);
   Marks::rail(ship.sub(7.38f,1.457f,j*.862f),39.14f,signal,24);
   ship.b(7.38f,.684f,j*.493f,39.36f,.368f,.389f,j==1?ochre:ox,metal);
  }
  ship.b(7.38f,1.373f,0,39.22f,.089f,1.88f,steel,metal);
  for(int k=0;k<10;k++)ship.b(-12+k*4.31f,.528f,0,.207f,.164f,1.753f,steel,metal);
  Marks::flight(ship.sub(-15.882f,0,0,1),1.65f,1.457f,3.69f,steel,8,metal);
  Marks::flight(ship.sub(30.641f,0,0,3),1.65f,1.457f,3.69f,steel,8,metal);
  ship.b(12.64f,0,2.283f,.537f,10.75f,.527f,signal,metal);
  ship.b(12.64f,10.75f,2.283f,5.36f,.22f,.286f,signal,metal);
  ship.b(12.64f,10.97f,2.283f,.399f,.336f,.386f,red,lamp);
 }else{
  for(int j=-1;j<=1;j+=2){
   for(int k=-3;k<=3;k++)tyre(ship.sub(k*3.63f,-1.44f,j*(r+.09f),j>0?1:3),.493f,.286f,1);
   ship.b(-9.84f,0,j*1.399f,.399f,2.469f,.336f,ochre,metal);
   ship.b(-10.53f,0,j*1.396f,1.806f,.279f,.493f,shadow,metal);
   ship.b(9.23f,0,j*.64f,.315f,1.109f,.324f,steel,metal);
  }
  ship.b(-9.84f,2.32f,0,.526f,.429f,3.212f,ochre,metal);
  ship.b(-9.84f,.773f,0,1.03f,1.112f,2.625f,red,metal);
  ship.b(9.23f,1.109f,0,.371f,.214f,2.181f,steel,metal);
 }
}
static void port(F a){
 constexpr U colors[]={ox,navy,sea,ochre,orange,0x9ca5a0,0x674259,0x3274a2};
 for(int k=-8;k<=8;k++){
  F yard=a.sub(k*23,0,-14.5f);
  yard.b(0,-.157f,0,23,.19f,29,0x707474,2);
  yard.b(0,.036f,-13.85f,23,.012f,.139f,ochre,2);
  for(int j=-1;j<=1;j++)yard.b(j*7.67f,.035f,0,2.94f,.013f,.132f,chalk,2);
 }
 for(int s=-1;s<=1;s+=2){
  for(int i=0;i<5;i++)a.b(s*(83.45f+24.9f*i),-.156f,28,24.9f,.189f,56,0x707474,2);
  bollards(a.sub(s*128,0,0));
  for(int i=0;i<5;i++)flood(a.sub(s*(24+37*i),.033f,-3.3f,2).item(),13.54f);
  fence(a.sub(s*195,.033f,-28,3),14);
  fence(a.sub(s*5.618f,.033f,-28,s<0?2:0),31);
  for(int j=0;j<5;j++){
   F bay=a.sub(s*(22+j*19),.033f,-20.88f);
   bay.b(0,.001f,0,15.1f,.016f,.13f,signal,2);
   for(int u=-1;u<=1;u+=2)bay.b(u*7.45f,.001f,-1.992f,.117f,.017f,4,ochre,2);
   if((s+j)%3)wagon(bay.sub(0,0,-2.11f,s>0?1:3).item(),colors[j],colors[7-j]);
  }
  for(int j=-1;j<=1;j+=2){
   F gate=a.sub(5.99f*s,.033f,-13+7*j).item();
   gate.b(0,0,0,.273f,4.91f,.23f,steel,metal);
   gate.b(-3*s,4.578f,0,6.115f,.313f,.244f,steel,metal);
   gate.b(0,1.84f,0,.516f,.904f,.41f,shadow,metal);
   gate.b(0,2.36f,-.204f,.263f,.227f,.095f,red,lamp);
   gate.b(0,1.961f,-.207f,.263f,.231f,.095f,0x40ce7e,lamp);
  }
 }
 Marks::panel(a.sub(0,4.529f,-20.149f).item(),"CROWN DOCKS",12.31f,1.36f,navy);
 for(int j=0;j<3;j++){
  shelter(a.sub(-14-j*8.3f,.033f,-5,0).item(),j==0?"CUSTOMS":j==1?"DRIVERS":"OFFICE",navy);
  parked(a.sub(-14-j*8.3f,.033f,-9.33f).item(),19+9*j);
 }
 F office=a.sub(14,.033f,-4.7f).item();
 office.b(0,0,0,6.1f,.928f,4.938f,navy,metal);
 for(int i=0;i<4;i++)Marks::curtain(office.sub(0,.928f,0,i).sub(0,0,i%2?-2.967f:-2.369f),i%2?4.92f:6.12f,2.5f,3,0,steel);
 office.b(0,3.43f,0,6.842f,.244f,5.513f,signal,metal);
 // Longshore storage lanes. Leave a clear through way along their rear
 // and open several boxes at the ends for close inspection.
 for(int row=0;row<6;row++)for(int i=0;i<13;i++){
  U h=hash(i*747+row*1749);
  if(!(h%7))continue;
  float x=80+i*8.57f,z=4+row*5.079f;
  int count=1+h%4;
  F stack=a.sub(x,.033f,z,row%2?2:0).item();
  for(int k=0;k<count;k++)Marks::container(stack.sub(0,k*2.6f,0),colors[(h/9+k)%8],!k&&i==0);
  for(int s=-1;s<=1;s+=2)stack.b(0,.004f,s*1.618f,6.72f,.012f,.124f,signal,2);
 }
 Marks::gantry(a.sub(119,.033f,48).item());
 Marks::gantry(a.sub(167,.033f,48).item());
 for(int i=0;i<6;i++)flood(a.sub(65+i*23,.033f,36.8f).item(),14.44f);
 for(int i=0;i<3;i++)wagon(a.sub(15+i*22,.033f,15,2).item(),i?ink:ochre,colors[1+i]);
 for(int s=-1;s<=1;s+=2)for(int j=0;j<2;j++)
  a.b(s*4.08f+7+j*41,.034f,46.768f,.312f,.057f,15.38f,steel,metal);
 berth(a.sub(116,0,0),true);
 berth(a.sub(-104,0,0),false);
 store(a.sub(-103,.033f,16.73f).item(),"COLD STORE",teal);
 oilYard(a.sub(-161,.033f,21));
 for(int j=0;j<5;j++){
  F goods=a.sub(-161+j*10.8f,.033f,-22.38f);
  for(int k=-2;k<=2;k++)for(int i=0;i<4;i++){
   F load=goods.sub(1.54f*k,0,i*1.418f).item();
   Props::cargo(load,(i+j+k)%3?0:1);
  }
 }
 for(int i=0;i<4;i++){
  F goods=a.sub(-40-i*19,.033f,44.13f);
  if(i==3)continue;
  for(int k=-2;k<=2;k++)for(int j=0;j<3;j++)
   Props::cargo(goods.sub(1.55f*k,0,j*1.6f).item(),j%2?1:0);
  tug(goods.sub(-5.54f,0,2.54f,1).item(),2);
 }
 for(int i=0;i<5;i++){
  F shed=a.sub(-117-i*15,.033f,46.436f);
  for(int j=-2;j<=2;j++)Props::cargo(shed.sub(j*1.511f,0,0).item(),0);
  flood(shed.sub(-5,0,2).item(),9);
 }
 for(int k=-1;k<=1;k++)for(int j=0;j<5;j++){
  F b=a.sub(-68+k*1.053f,.033f,j*2.298f+9).item();
  Props::cargo(b,1);
 }
}
}
#include "mersey_sites.inc"
static void grounds(){
 int start=length,first=fixture;
 F a=site(-2640,-2806);Grounds::forecourt(a);Grounds::airfield(a);
 int port=length;Grounds::port(site(-790,3424,2));
 if(out)logline("HAVEN forecourt=%d docks=%d fixtures=%d",port-start,length-port,fixture-first);
}
