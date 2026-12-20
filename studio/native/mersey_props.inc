// Pavement furniture uses small independent physical owners. Cut away the
// feet and the supported sign, canopy, shop display or seat can fall.
namespace Props {
static void wheel(F f,float r){
 for(int i=0;i<20;i++){
  float a=i*.31415926f;
  f.b(r*sinf(a),r*(1+cosf(a)),0,r*.294f,r*.294f,.054f,ink,wood);
  if(i%2==0)for(int k=1;k<=5;k++)f.b(k*r*.185f*sinf(a),r+k*r*.185f*cosf(a),0,.022f,.025f,.022f,steel,metal);
 }
 f.b(0,r-.03f,0,.063f,.066f,.126f,iron,metal);
}
static void bicycle(F f,U c){
 PropTag object(24);
 wheel(f.sub(-.53f,.02f,0),.291f);wheel(f.sub(.53f,.02f,0),.291f);
 for(int i=0;i<12;i++){
  float u=i/11.f;
  f.b(-.53f+.54f*u,.3f-.062f*u,0,.063f,.056f,.043f,iron,metal);
  f.b(.53f-.14f*u,.3f+.69f*u,0,.057f,.074f,.049f,c,metal);
  f.b(.4f*u,.241f+.45f*u,0,.054f,.057f,.046f,c,metal);
  f.b(-.53f+.39f*u,.3f+.51f*u,0,.063f,.059f,.048f,c,metal);
  f.b(-.124f*u,.243f+.553f*u,0,.051f,.056f,.054f,c,metal);
 }
 f.b(.14f,.67f,0,.551f,.044f,.045f,c,metal);
 f.b(-.143f,.801f,0,.253f,.072f,.146f,walnut,wood);
 f.b(.395f,.982f,0,.053f,.058f,.59f,iron,metal);
 f.b(.459f,.857f,0,.082f,.086f,.066f,ember,lamp);
}
static void buggy(F f,bool cart){
 PropTag object(cart?26:25);
 U c=cart?steel:navy;
 for(int i=-1;i<=1;i+=2)for(int s=-1;s<=1;s+=2){
  f.b(i*.33f,0,s*.225f,.145f,.135f,.06f,ink,metal);
  f.b(i*.33f,.125f,s*.225f,.043f,.76f,.046f,c,metal);
 }
 f.b(0,.383f,0,.77f,.091f,.51f,c,metal);
 for(int i=-1;i<=1;i+=2){
  f.b(0,.813f,i*.244f,.777f,.044f,.047f,c,metal);
  f.b(-.397f,.841f,i*.22f,.039f,.202f,.041f,iron,metal);
  if(cart){
   for(int j=-5;j<=5;j++)f.b(.066f*j,.447f,i*.244f,.021f,.366f,.022f,steel,metal);
   for(int j=-3;j<=3;j++)f.b(i*.34f,.447f,.072f*j,.022f,.366f,.022f,steel,metal);
   f.b(0,.639f,i*.244f,.724f,.024f,.022f,steel,metal);
  }else f.b(0,.469f,i*.24f,.724f,.308f,.069f,navy,wood);
 }
 if(!cart){
  f.b(0,.458f,0,.7f,.18f,.49f,cream,wood);
  f.b(.32f,.626f,0,.116f,.36f,.52f,c,wood);
  slope(f,.157f,.895f,0,.534f,.211f,.552f,.29f,.421f,c,wood);
 }
 f.b(-.398f,1.026f,0,.086f,.067f,.577f,cart?red:iron,wood);
}
static void cargo(F f,int kind){
 if(kind==0){
  {PropTag pallet(19);for(int i=-1;i<2;i++)f.b(0,0,i*.417f,1.23f,.134f,.138f,walnut,wood);
  for(int i=-3;i<=3;i++)f.b(i*.18f,.134f,0,.149f,.057f,1.018f,oak,wood);}
  PropTag crate(18);
  for(int j=-1;j<=1;j+=2){
   for(int i=-1;i<=1;i+=2)f.b(i*.269f,.19f,j*.316f,.078f,.627f,.067f,walnut,wood);
   for(int q=0;q<4;q++){
    f.b(0,.195f+.146f*q,j*.345f,.777f,.115f,.043f,oak,wood);
    f.b(j*.357f,.195f+.146f*q,0,.045f,.115f,.668f,oak,wood);
   }
  }
 }else if(kind==1){
  PropTag barrel(20);
  for(int j=-1;j<=1;j++){
   f.b(0,0,j*.213f,.667f-.113f*ab(j),.92f,.216f,ox,metal);
   for(int i=0;i<3;i++)f.b(0,.067f+.376f*i,j*.213f,.689f-.107f*ab(j),.05f,.231f,iron,metal);
  }
  f.b(.177f,.92f,.089f,.078f,.03f,.094f,brass,metal);
 }else{
  PropTag skip(22);f.b(0,0,0,2.82f,.172f,1.67f,0xe0882e,metal);
  for(int j=-1;j<=1;j+=2){
   f.b(0,.16f,j*.824f,2.78f,1.07f,.12f,0xe49131,metal);
   f.b(0,1.22f,j*.805f,2.94f,.12f,.183f,iron,metal);
   f.b(j*1.36f,.156f,0,.128f,.92f,1.6f,0xda7320,metal);
   for(int i=-2;i<=2;i++)f.b(i*.49f,.21f,j*.905f,.082f,.971f,.076f,0xf4b54b,metal);
  }
  for(int i=0;i<22;i++)f.b(.49f*(i%5-2),.18f+(i/5)*.206f,.341f*((i*7)%4-1.5f),.466f,.226f,.389f,i%3?stone:walnut,i%3?brick:wood);
 }
}
static void parasol(F f,U c){
 PropTag object(11);
 f.b(0,0,0,.59f,.129f,.59f,iron,metal);
 f.b(0,.124f,0,.072f,2.69f,.073f,oak,wood);
 for(int j=-4;j<=4;j++){
  float d=2.57f-.21f*ab(j);
  slope(f,j*.285f,2.07f+.074f*(4-ab(j)),0,.297f,.285f,d,.263f,d*.43f,j&1?c:cream,wood);
  for(int k=-1;k<=1;k+=2)f.b(j*.285f,2.016f+.074f*(4-ab(j)),k*d*.47f,.289f,.11f,.091f,j&1?c:cream,wood);
 }
}
static void stall(F f,int seed){
 PropTag object(27);
 U c=accent(seed);
 for(int i=-1;i<=1;i+=2)for(int j=-1;j<=1;j+=2)f.b(i*1.28f,0,j*.698f,.085f,2.34f,.084f,oak,wood);
 f.b(0,.821f,0,2.69f,.121f,1.49f,oak,wood);
 f.b(0,.07f,-.657f,2.59f,.761f,.073f,c,wood);
 for(int i=-5;i<=5;i++){
  slope(f,.255f*i,2.28f,0,.256f,.44f,1.861f,.256f,.31f,i&1?c:chalk,wood);
  f.b(.255f*i,2.07f,-.876f,.256f,.229f,.067f,i&1?c:chalk,wood);
  for(int j=-2;j<=2;j++)f.b(.216f*i,.945f,.235f*j,.186f,.121f+(j&1)*.057f,.186f,i< -2?0xe88c37:i<2?0x8baf47:0xb54f34,wood);
 }
 f.text(seed%2?"FRESH FRUIT":"LOCAL VEG",0,.36f,-.723f,.213f,cream);
}
static void works(F f){
 PropTag object(23);
 for(int k=-3;k<=3;k++){
  F a=f.sub(k,0,.31f*(k&1)).item();
  a.b(0,0,0,.419f,.062f,.419f,iron,wood);
  slope(a,0,.062f,0,.31f,.248f,.31f,.225f,.225f,0xf35d21,wood);
  slope(a,0,.31f,0,.225f,.153f,.225f,.161f,.161f,chalk,wood);
  slope(a,0,.463f,0,.161f,.256f,.161f,.066f,.066f,0xf35d21,wood);
 }
 F a=f.sub(0,0,.94f).item();
 for(int i=-1;i<=1;i+=2){
  a.b(i*.99f,0,0,.288f,.118f,.473f,iron,wood);
  a.b(i*.99f,.1f,0,.085f,.987f,.076f,red,metal);
 }
 for(int i=-4;i<=4;i++)a.b(.237f*i,.57f,0,.24f,.349f,.122f,i&1?red:chalk,metal);
 a.b(0,.16f,0,2.06f,.083f,.053f,red,metal);
}
static void cameraPost(F f,bool speed){
 PropTag object(speed?30:29);
 f.b(0,0,0,.149f,4.2f,.147f,steel,metal);
 f.b(0,.08f,0,.241f,.53f,.24f,iron,metal);
 if(speed){
  f.b(0,3.45f,0,.593f,.897f,.646f,0xf3c43b,metal);
  for(int i=0;i<2;i++)f.b(0,3.56f+.365f*i,-.326f,.294f,.211f,.032f,ink,metal);
 }else for(int i=-1;i<=1;i+=2){
  f.b(i*.286f,4,0,.643f,.077f,.08f,iron,metal);
  f.b(i*.556f,3.97f,0,.227f,.241f,.53f,chalk,metal);
  f.b(i*.556f,4.196f,-.072f,.275f,.05f,.705f,chalk,metal);
  f.b(i*.556f,4,-.263f,.182f,.175f,.156f,ink,pane);
 }
}
static void publicArt(F f,bool fountain){
 PropTag object(fountain?38:37);
 for(int i=0;i<3;i++)f.b(0,.143f*i,0,2.84f-.36f*i,.144f,2.84f-.36f*i,stone,brick);
 if(fountain){
  f.b(0,.425f,0,1.73f,.079f,1.73f,0x76b3c0,pane);
  slope(f,0,.48f,0,.71f,1.24f,.7f,.273f,.272f,0x568a7a,metal);
  slope(f,0,1.72f,0,.52f,.27f,.51f,1.17f,1.17f,0x568a7a,metal);
  for(int i=0;i<16;i++)for(int j=0;j<7;j++){
   float a=i*.393f,r=.53f+.048f*j;
   f.b(sinf(a)*r,1.96f-j*j*.031f,cosf(a)*r,.046f,.063f+.048f*j,.046f,0x81bdcf,pane);
  }
 }else{
  f.b(0,.423f,0,1.16f,1.53f,1.163f,0xa59780,brick);
  f.b(0,.82f,-.598f,.748f,.531f,.051f,brass,metal);
  U bronze=0x486c60;
  for(int j=-1;j<=1;j+=2){f.b(.19f*j,1.94f,0,.26f,1.12f,.297f,bronze,metal);f.b(.445f*j,3.08f,0,.198f,.626f,.23f,bronze,metal);}
  slope(f,0,2.9f,0,.688f,.894f,.436f,.861f,.553f,bronze,metal);
  f.b(0,3.79f,0,.439f,.491f,.414f,bronze,metal);f.b(0,4.24f,0,.652f,.094f,.63f,bronze,metal);
  f.b(.419f,3.57f,-.263f,.208f,.211f,.529f,bronze,metal);
 }
}
static void flags(F f,int seed){
 PropTag object(28);
 for(int s=-1;s<=1;s+=2)f.b(9*s,0,0,.089f,4.61f,.089f,iron,metal);
 for(int i=-15;i<=15;i++){
  float y=3.32f+.0054f*i*i;
  f.b(i*.58f,y,0,.621f,.047f,.039f,iron,metal);
  if(!(i%2))slope(f,i*.58f,y-.423f,0,.047f,.423f,.046f,.407f,.052f,accent(i+seed),wood);
 }
}
static void railing(F f,int n){
 PropTag object(16);
 for(int i=-1;i<=1;i+=2)f.b(0,.711f+i*.341f,0,n,.079f,.079f,teal,metal);
 for(int i=0;i<=n;i++)f.b(i-n*.5f,0,0,.076f,1.118f,.08f,iron,metal);
}
static void billboard(F f,U seed){
 PropTag posters(36);
 for(int s=-1;s<=1;s+=2)f.b(s*.53f,0,0,.079f,2.15f,.111f,iron,metal);
 f.b(0,.46f,0,1.19f,1.74f,.086f,navy,metal);
 for(int k=0;k<2;k++){
  F p=f.sub(0,0,0,k*2);bool live=(seed+k)&1;
  U bg=live?0x1c555d:0x8f363d;
  p.b(0,.52f,-.055f,1.09f,1.61f,.026f,cream,wood);
  p.b(0,.77f,-.075f,1.02f,1.32f,.021f,bg,wood);
  p.text(live?"GIGS":"RIDES",0,1.775f,-.104f,.226f,cream,.92f,wood);
  p.text(live?"FRI 7PM":"THE PIER",0,.589f,-.084f,.132f,navy,.93f,wood);
  for(int i=-4;i<=4;i++){
   float h=.74f-.025f*i*i;
   p.b(i*.099f,1.251f-h*.5f,-.101f,.101f,h,.025f,brass,wood);
   p.b(i*.099f,1.12f+.077f*sinf(i*1.43f),-.121f,.101f,.07f,.025f,cream,wood);
  }
 }
}
static void tag(F f,U seed){
 // Local football colours and a sprayed wave on bonded brick.
 f.b(0,0,0,5.3f,1.74f,.24f,0x965e49,brick);
 f.b(0,1.74f,0,5.47f,.12f,.29f,stone);
 for(int j=0;j<10;j++)f.b(0,.164f+.163f*j,-.123f,5.27f,.011f,.013f,0xc09878);
 PropTag paint(35);
 U c=(seed&1)?0x47c2b8:0xdf7730;
 f.text("KHFC",.052f,.674f,-.156f,.84f,ink,1.17f,brick);
 f.text("KHFC",0,.729f,-.184f,.84f,c,1.17f,brick);
 for(int i=-22;i<=22;i++){
  float y=.36f+.168f*sinf(i*.19f)+.019f*ab(i);
  f.b(i*.101f,y,-.162f,.107f,.093f,.038f,cream,brick);
  if(!(hash(seed+i)%6))f.b(i*.101f,y-.146f,-.161f,.021f,.157f,.04f,c,brick);
 }
}
static void puddle(F f,U seed){
 PropTag wet(34);
 for(int k=-6;k<=6;k++){
  float d=1.04f-.018f*k*k+.033f*(hash(k+seed)%6);
  f.b(k*.233f,.002f,.122f*sinf(k),.234f,.012f,d,0x34414e,metal);
  if((k+1)%4==0)f.b(k*.229f,.014f,-d*.33f,.211f,.004f,.018f,0x93a4aa,metal);
 }
}
static void streetscape(F f,U seed,int style){
 for(int i=-4;i<=4;i++){
  PropTag manhole(33);F a=f.sub(i*22.75f,.002f,-6.05f).item();
  a.b(0,0,0,.449f,.012f,.533f,0x373a3d,metal);
  for(int q=-2;q<3;q++)a.b(q*.071f,.011f,0,.023f,.006f,.482f,0x53595b,metal);
 }
 F u=f.sub(0,.14f,0);
 for(int j=0;j<6;j++){
  PropTag bollard(17);F a=u.sub(-32-j*1.8f,0,-2.6f).item();
  a.b(0,0,0,.177f,.738f,.177f,ink,metal);
  a.b(0,.645f,0,.192f,.07f,.192f,brass,metal);
 }
 if(seed%3)puddle(f.sub(-7,.001f,-4.11f).item(),seed);
 if(!style){
  billboard(u.sub(-14,0,-2.45f).item(),seed);
  bicycle(u.sub(70,0,-2.33f).item(),accent(seed));
  buggy(u.sub(26,0,-2.38f).item(),false);
  buggy(u.sub(-47,0,-2.24f).item(),true);
  cameraPost(u.sub(34,0,-2.52f).item(),false);
  flags(u.sub(-67,0,-2.75f).item(),seed);
 }else if(style==3||style==2)cameraPost(u.sub(-19,0,-2.52f).item(),true);
 if(style==5||style==7){
  tag(u.sub(88,0,-2.43f).item(),seed);
  for(int j=0;j<6;j++)cargo(u.sub(66+j*2,0,.44f).item(),j%2);
  cargo(u.sub(-33,0,1.32f).item(),2);works(u.sub(-38,0,-.3f));
 }
}
}
