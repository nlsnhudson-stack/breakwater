// Additional London exhibits and working rooms, in metres on the authored slabs.
// This file is included inside HighStreet. Every fitting is a normal physical
// row of the original owner and level, including lettering and instruments.
namespace Landmarks {
constexpr U gild=0xe6bc68, rose=0x8a2438, viridian=0x1a5849, mahogany=0x582d24,
  pewter=0x607782, vellum=0xf0deb3, onyx=0x21212a, ivory=0xffedc9;
static F sample[5400];
enum Piece {Movement,Reading,Organ,Piano,Gallery,Press,Engine,Rostrum,Bar,
            Garden,Viewer,Meeting,Commode,Library,Serving,Dealing,Sofa,Models,Dining,Suite};
static void frame(F f,float w,float d,float h,U c){
 for(int i=-1;i<=1;i+=2)for(int j=-1;j<=1;j+=2){
  F q=f.sub(i*(w*.5f-.12f),0,j*(d*.5f-.12f));
  q.b(0,0,0,.105f,h,.105f,c,wood);
  for(int s=0;s<2;s++)q.b(0,.035f+(h-.15f)*s,0,.15f,.081f,.15f,gild,metal);
 }
 f.b(0,h-.18f,0,w-.14f,.135f,d-.14f,c,wood);
 f.b(0,h-.065f,0,w-.05f,.04f,d-.05f,gild,metal);
 f.b(0,h-.03f,0,w,.03f,d,c,wood);
}
static void folio(F f,U c){
 f.b(0,0,0,.494f,.046f,.34f,c,wood);
 for(int s=-1;s<=1;s+=2){
  f.b(s*.117f,.046f,0,.226f,.028f,.31f,vellum,wood);
  for(int j=0;j<7;j++)f.b(.119f*s,.074f,.107f-.034f*j,j%3?.174f:.127f,.004f,.009f,walnut,wood);
 }
 f.b(.014f,.074f,-.09f,.02f,.005f,.222f,ox,wood);
}
static void lampStand(F f,U c){
 f.b(0,0,0,.24f,.033f,.183f,brass,metal);
 f.b(0,.032f,0,.044f,.409f,.044f,brass,metal);
 f.b(0,.385f,0,.446f,.083f,.203f,c,metal);
 f.b(0,.465f,0,.37f,.047f,.149f,c,metal);
 f.b(0,.363f,0,.354f,.022f,.164f,ember,lamp);
}
static void reading(F f,bool lords){
 U felt=lords?rose:viridian;
 frame(f,3.46f,1.31f,.8f,mahogany);
 f.b(0,.8f,0,3.23f,.016f,1.13f,gild,metal);
 f.b(0,.816f,0,3.174f,.009f,1.074f,felt,wood);
 for(int s=-1;s<=1;s+=2){
  F place=f.sub(s*.82f,.825f,0);
  seat(f.sub(s*.82f,0,-.906f),felt);
  folio(place.sub(0,0,-.192f),ink);
  lampStand(place.sub(0,0,.31f),felt);
  for(int k=0;k<3;k++){
   F file=place.sub(.492f*s,.064f*k,-.087f+.026f*k);
   file.b(0,0,0,.31f,.064f,.409f,k==1?mahogany:felt,wood);
   file.b(.016f,.008f,-.208f,.277f,.042f,.01f,vellum,wood);
  }
 }
 F dispatch=f.sub(0,.825f,.04f);
 dispatch.b(0,0,0,.676f,.236f,.386f,0x973339,wood);
 dispatch.b(0,.234f,0,.69f,.044f,.399f,0xbc433a,wood);
 for(int s=-1;s<=1;s+=2)dispatch.b(.264f*s,0,0,.044f,.281f,.406f,brass,metal);
 dispatch.b(0,.14f,-.197f,.077f,.101f,.023f,gild,metal);
 dispatch.b(0,.275f,0,.167f,.032f,.035f,brass,metal);
}
static void wheel(F f,float r,U c,bool toothed){
 for(int i=0;i<32;i++){
  float a=i*.19634954f,x=r*cosf(a),y=r*sinf(a);
  f.b(x,y-.116f*r,0,.232f*r,.232f*r,.12f,c,metal);
  if(toothed&&!(i%2))f.b(x*1.16f,y*1.16f-.065f*r,0,.133f*r,.133f*r,.09f,gild,metal);
  if(!(i%8))f.b(.5f*x,.5f*y-.5f*ab(y)-.035f,0,ab(x)+.07f,ab(y)+.07f,.091f,c,metal);
 }
 f.b(0,-.118f,0,.236f,.236f,.308f,brass,metal);
 f.b(0,-.06f,-.169f,.12f,.12f,.051f,iron,metal);
}
// Elizabeth Tower clock display, with the three trains picked out in
// gold on a blue iron bed. The bridge has a steam plant exhibit instead.
static void machinery(F f,bool bridge){
 U c=bridge?0x246f64:0x234871;
 f.b(0,0,0,4.23f,.18f,1.56f,onyx);
 f.b(0,.18f,0,4.13f,.07f,1.48f,brass,metal);
 for(int s=-1;s<=1;s+=2){
  for(int i=-1;i<=1;i++){
   float x=i*1.69f;
   f.b(x,.25f,s*.471f,.153f,1.29f,.154f,c,metal);
   f.b(x,.25f,s*.471f,.282f,.213f,.282f,c,metal);
   f.b(x,1.42f,s*.471f,.265f,.14f,.255f,gild,metal);
  }
  f.b(0,.62f,s*.47f,3.92f,.178f,.172f,c,metal);
 }
 f.b(0,1.157f,.235f,3.8f,.076f,.076f,steel,metal);
 if(bridge){
  wheel(f.sub(-.75f,1.33f,-.228f),.88f,0xb54936,false);
  for(int k=0;k<2;k++){
   F ram=f.sub(.67f+k*.76f,.25f,.091f);
   ram.b(0,0,0,.537f,1.22f,.578f,c,metal);
   for(int j=0;j<4;j++)ram.b(0,.02f+.37f*j,0,.615f,.069f,.654f,brass,metal);
   ram.b(0,1.22f,0,.102f,.74f,.102f,steel,metal);
   ram.b(0,1.92f,0,.42f,.12f,.312f,0xb54936,metal);
  }
 }else{
  for(int j=-1;j<=1;j++){
   wheel(f.sub(1.23f*j,1.24f,-.13f),j?.417f:.57f,gild,true);
   wheel(f.sub(1.23f*j,1.81f,.16f),.302f,brass,true);
   f.b(j*1.23f,1.11f,.24f,.083f,.71f,.086f,c,metal);
   f.b(j*1.23f,1.18f,0,.062f,.072f,.56f,steel,metal);
  }
 }
 f.b(0,.271f,-.678f,2.46f,.311f,.119f,c,metal);
 f.text(bridge?"STEAM POWER":"GREAT CLOCK",0,.345f,-.748f,.171f,ivory);
}
static void keys(F f,int n){
 for(int i=0;i<n;i++){
  float x=(i-.5f*(n-1))*.031f;
  f.b(x,0,0,.029f,.034f,.184f,ivory,wood);
  if(i<n-1&&i%7!=2&&i%7!=6)f.b(x+.015f,.034f,.038f,.018f,.03f,.113f,onyx,wood);
 }
}
static void piano(F f){
 // Gilded grand with a tapered tail, music desk, pedals and brocade stool.
 frame(f.sub(0,0,-.16f),1.72f,.93f,.763f,brass);
 for(int i=0;i<8;i++){
  float w=1.68f-.129f*i;
  F q=f.sub(-.061f*i,.715f,.406f+.142f*i);
  q.b(0,0,0,w,.253f,.143f,brass,metal);
  q.b(0,.248f,0,w+.042f,.036f,.145f,gild,metal);
  q.b(0,.281f,0,w-.086f,.014f,.145f,0xb15537,wood);
 }
 f.b(-.402f,0,1.28f,.13f,.761f,.13f,brass,metal);
 keys(f.sub(0,.763f,-.521f),49);
 f.b(0,.763f,-.062f,1.715f,.221f,.714f,gild,metal);
 f.b(0,.987f,-.24f,.736f,.326f,.062f,mahogany,wood);
 for(int s=-1;s<=1;s+=2){
  f.b(.174f*s,.995f,-.281f,.322f,.296f,.022f,ivory,wood);
  for(int i=0;i<8;i++)f.b(.174f*s,1.027f+i*.032f,-.294f,.27f,.007f,.007f,walnut,wood);
  f.b(.111f*s,.089f,-.231f,.035f,.52f,.05f,gild,metal);
  f.b(.111f*s,.069f,-.328f,.055f,.041f,.256f,brass,metal);
 }
 frame(f.sub(0,0,-1.07f),.885f,.456f,.422f,brass);
 f.b(0,.422f,-1.07f,.872f,.093f,.442f,rose,wood);
}
static void organ(F f,bool paul){
 U c=paul?mahogany:0x72452a;
 f.b(0,0,.25f,3.76f,1.17f,.88f,c,wood);
 f.b(0,1.16f,.58f,3.72f,2.29f,.127f,c,wood);
 for(int i=-2;i<=2;i++){
  float x=i*.862f;
  f.b(x,1.16f,.24f,.18f,2.31f,.698f,c,wood);
  for(int j=0;j<3;j++)f.b(x,1.17f+j*1.104f,.223f,.285f,.122f,.796f,gild,metal);
  f.b(x,3.5f,.24f,.134f,.324f,.171f,brass,metal);
  if(i==2)continue;
  for(int j=0;j<6;j++){
   float height=1.284f+.127f*((i&1)?j:5-j);
   F pipe=f.sub(x+.158f+.111f*j,1.25f,.164f);
   pipe.b(0,0,0,.093f,height,.14f,paul?0xb8c8cd:gild,metal);
   pipe.b(0,.291f,-.078f,.067f,.092f,.022f,iron,metal);
   pipe.b(0,height-.113f,0,.11f,.088f,.153f,brass,metal);
  }
 }
 for(int j=0;j<3;j++){
  f.b(0,.742f+.103f*j,-.374f+.088f*j,1.687f,.059f,.411f,c,wood);
  keys(f.sub(0,.8f+.103f*j,-.461f+.088f*j),48);
 }
 for(int s=-1;s<=1;s+=2)for(int j=0;j<5;j++)for(int k=0;k<3;k++)
  f.b(s*(.951f+.107f*j),.785f+.111f*k,-.232f,.064f,.066f,.104f,ivory);
 frame(f.sub(0,0,-.941f),1.61f,.41f,.48f,c);
}

// Original miniature Thames landscapes. Reflections, barges, the sun and
// lanterns are separate solid strokes. Both sides of the screen are hung.
static void painting(F f,U seed){
 U skies[]={0x96738a,0x789ca8,0x345776,0xcd8468};
 U sky=skies[seed%4],water=tint(sky,-45),town=tint(water,-45);
 f.b(0,0,0,3.294f,1.92f,.082f,mahogany,wood);
 f.b(0,.052f,-.044f,3.19f,1.82f,.059f,gild,metal);
 f.b(0,.129f,-.076f,3.04f,1.669f,.032f,walnut,wood);
 f.b(0,.167f,-.103f,2.96f,1.59f,.031f,brass,metal);
 f.b(0,.211f,-.129f,2.87f,1.5f,.031f,sky,wood);
 f.b(0,.211f,-.152f,2.87f,.489f,.021f,water,wood);
 float sun=seed%2?.827f:-.672f;
 for(int j=-4;j<=4;j++)
  f.b(sun,1.312f+.038f*j,-.161f,.341f-.014f*j*j,.039f,.023f,ivory,wood);
 for(int j=0;j<23;j++){
  float x=.124f*(j-11),h=.097f+.043f*(hash(seed+j)%8);
  f.b(x,.699f,-.181f,.125f,h,.019f,town,wood);
  if(!(j%5)){
   f.b(x,.694f+h,-.184f,.041f,.165f,.017f,town,wood);
   f.b(x,.754f,-.201f,.038f,.043f,.021f,ember,wood);
  }
  f.b(x,.584f-h*.324f,-.177f,.082f,h*.411f,.021f,tint(water,-16),wood);
 }
 float ship=-sun;
 f.b(ship,.393f,-.197f,.462f,.082f,.019f,onyx,wood);
 f.b(ship,.47f,-.204f,.024f,.489f,.019f,mahogany,wood);
 for(int j=0;j<7;j++){
  f.b(sun+.046f*(j%3),.253f+.057f*j,-.203f,.085f+j*.021f,.019f,.021f,0xf4ae73,wood);
  f.b(ship-.109f+.013f*j,.511f+j*.062f,-.222f,.173f-.026f*j,.063f,.017f,vellum,wood);
 }
}
static void gallery(F f,U seed){
 U damask=seed%3==0?0x294c4f:seed%3==1?0x663649:0x942c39;
 f.b(0,0,0,4.31f,.162f,.883f,mahogany,wood);
 f.b(0,.162f,0,4.21f,3.088f,.256f,damask,wood);
 f.b(0,3.25f,0,4.321f,.086f,.404f,gild,metal);
 f.b(0,3.332f,0,4.421f,.104f,.511f,mahogany,wood);
 for(int s=-1;s<=1;s+=2){
  f.b(s*2.027f,.119f,0,.182f,3.131f,.399f,mahogany,wood);
  f.b(s*2.027f,.246f,0,.06f,2.951f,.433f,brass,metal);
  F face=f.sub(0,0,-s*.126f,s>0?0:2);
  painting(face.sub(0,.956f,0),seed+(s>0));
  face.b(0,.703f,-.034f,.698f,.164f,.051f,gild,metal);
  face.b(0,.753f,-.069f,.474f,.023f,.021f,walnut,wood);
  face.b(0,.803f,-.069f,.315f,.019f,.021f,walnut,wood);
  for(int j=-1;j<=1;j+=2)face.b(j*.612f,2.998f,-.183f,.043f,.055f,.371f,brass,metal);
  face.b(0,2.954f,-.354f,1.637f,.105f,.119f,brass,metal);
  face.b(0,2.933f,-.354f,1.508f,.024f,.083f,ember,lamp);
 }
}
static void mint(F f){
 frame(f,2.921f,1.24f,.817f,walnut);
 F a=f.sub(-.674f,.817f,.041f);
 a.b(0,0,0,.957f,.157f,.786f,iron,metal);
 for(int s=-1;s<=1;s+=2){
  a.b(s*.372f,.152f,0,.125f,1.08f,.176f,iron,metal);
  for(int r=0;r<3;r++)a.b(s*.372f,.211f+.39f*r,0,.179f,.081f,.218f,brass,metal);
 }
 a.b(0,1.181f,0,1.012f,.143f,.364f,iron,metal);
 a.b(0,.413f,0,.139f,1.298f,.137f,steel,metal);
 for(int r=0;r<14;r++)a.b(0,.533f+.078f*r,0,.168f,.026f,.171f,pewter,metal);
 a.b(0,.376f,0,.287f,.154f,.292f,iron,metal);
 a.b(0,1.656f,0,1.319f,.073f,.079f,mahogany,wood);
 for(int s=-1;s<=1;s+=2)a.b(.647f*s,1.597f,0,.174f,.183f,.179f,brass,metal);
 F coins=f.sub(.709f,.817f,.232f);
 coins.b(0,0,0,1.159f,.078f,.618f,rose,wood);
 for(int i=0;i<7;i++)for(int j=0;j<3;j++){
  F coin=coins.sub((i-3)*.147f,.078f,(j-1)*.168f);
  coin.b(0,0,0,.113f,.021f,.114f,j==0?gild:j==1?steel:0xb77243,metal);
  coin.b(0,.021f,0,.073f,.008f,.066f,j==1?porcelain:brass,metal);
 }
 folio(f.sub(.715f,.817f,-.349f),mahogany);
 f.b(0,.491f,-.617f,1.545f,.212f,.058f,navy,metal);
 f.text("ROYAL MINT",0,.536f,-.662f,.131f,gild);
}
static void rostrum(F f){
 // Lutine Bell and the open loss book on its own reading stand.
 f.b(0,0,0,3.695f,.112f,1.64f,mahogany,wood);
 f.b(0,.112f,0,3.403f,.113f,1.439f,oak,wood);
 F dais=f.sub(-.571f,.225f,.072f);
 dais.b(0,0,0,1.527f,.946f,1.021f,mahogany,wood);
 for(int j=-4;j<=4;j++)dais.b(j*.166f,.107f,-.531f,.113f,.751f,.062f,oak,wood);
 dais.b(0,.937f,0,1.65f,.11f,1.152f,brass,metal);
 for(int s=-1;s<=1;s+=2){
  dais.b(s*.626f,1.035f,0,.121f,1.205f,.161f,mahogany,wood);
  for(int j=0;j<2;j++)dais.b(s*.626f,1.067f+j*.957f,0,.207f,.136f,.22f,brass,metal);
 }
 dais.b(0,2.196f,0,1.611f,.146f,.204f,mahogany,wood);
 dais.b(0,1.169f,0,.072f,1.044f,.072f,brass,metal);
 dais.b(0,1.113f,0,.136f,.159f,.142f,brass,metal);
 for(int j=0;j<9;j++){
  float w=.814f-.054f*j;
  dais.b(0,1.353f+j*.077f,0,w,.079f,w,j==2?brass:gild,metal);
 }
 F record=f.sub(.911f,.225f,-.071f);
 record.b(0,0,0,.586f,.841f,.43f,mahogany,wood);
 record.b(0,.84f,0,.853f,.072f,.637f,oak,wood);
 folio(record.sub(0,.912f,0),ox);
 record.b(0,.416f,-.232f,.932f,.292f,.057f,ink,metal);
 record.text("LOSS BOOK",0,.49f,-.275f,.141f,ivory,.78f);
}
static void drinks(F f,U seed,bool tea){
 U c=tea?0x48665a:0x232839;
 f.b(0,0,0,3.536f,.976f,.873f,c,wood);
 for(int j=-14;j<=14;j++)
  f.b(.117f*j,.071f,-.461f,.074f,.833f,.052f,j%3? tint(c,13):brass,j%3?wood:metal);
 f.b(0,.964f,0,3.741f,.109f,1.12f,tea?ivory:stone);
 f.b(0,.951f,0,3.723f,.044f,1.105f,brass,metal);
 for(int s=-1;s<=1;s+=2){
  f.b(s*1.513f,0,.737f,.087f,2.311f,.103f,brass,metal);
  f.b(s*1.513f,.523f,.615f,.088f,.074f,.464f,brass,metal);
 }
 for(int r=0;r<3;r++){
  F shelf=f.sub(0,1.184f+r*.471f,.701f);
  shelf.b(0,0,0,3.202f,.053f,.324f,walnut,wood);
  shelf.b(0,-.024f,-.116f,2.987f,.024f,.046f,ember,lamp);
  for(int i=-7;i<=7;i++){
   U k=hash(seed+i+r*51),colour=tea?(i%2==0?ivory:teal):accent(k%39);
   float h=tea?.19f:.199f+.018f*(k%4);
   F b=shelf.sub(i*.185f,.053f,0);
   b.b(0,0,0,.122f,h,.12f,colour,tea?wood:pane);
   b.b(0,h*.303f,-.064f,.112f,.076f,.014f,vellum,wood);
   b.b(0,h,0,tea?.123f:.052f,tea?.025f:.091f,tea?.123f:.052f,tea?brass:colour,metal);
   b.b(0,h+(tea?.025f:.091f),0,.06f,.027f,.06f,gild,metal);
  }
 }
 for(int j=0;j<3;j++){
  seat(f.sub((j-1)*.782f,0,-.846f),c,false,.692f);
  F p=f.sub((j-1)*.782f,1.073f,-.211f);
  p.b(0,0,0,.34f,.023f,.24f,tea?teal:mahogany,wood);
  if(tea)mug(p.sub(0,.023f,0),porcelain);
  else {
   p.b(0,.023f,0,.108f,.011f,.11f,steel,metal);
   p.b(0,.034f,0,.022f,.11f,.022f,steel,metal);
   p.b(0,.142f,0,.122f,.111f,.117f,glass,pane);
   p.b(0,.244f,0,.119f,.016f,.115f,0xebac68,wood);
  }
 }
 pot(f.sub(1.416f,1.073f,0),.414f,brass,seed|1);
}
static void winter(F f,U seed){
 f.b(0,0,0,3.44f,.63f,1.385f,iron,metal);
 f.b(0,.602f,0,3.599f,.11f,1.497f,oak,wood);
 f.b(0,.71f,0,3.38f,.026f,1.323f,soil);
 for(int i=0;i<28;i++)f.b(.12f*(i-13.5f),.053f,-.711f,.094f,.534f,.059f,tint(walnut,i%4*10),wood);
 for(int j=-1;j<=1;j++){
  F stem=f.sub(1.061f*j,.736f,.043f);
  float h=j==0?1.341f:.672f;
  stem.b(0,0,0,.105f,h,.092f,oak,wood);
  for(int i=0;i<11;i++){
   float a=i*2.41f+seed%4,x=cosf(a),z=sinf(a);
   for(int k=0;k<4;k++){
    float r=.178f*k;
    stem.b(r*x,h+.046f*i-.013f*k*k*k,r*z,.227f,.182f,.221f,tint(i%2?0x386443:0x537530,k*7),leaf);
   }
  }
 }
 for(int i=-4;i<=4;i++)pot(f.sub(.348f*i,.731f,-.432f),.261f,0x454f2c,seed+i);
}
static void viewer(F f,U seed){
 f.b(0,0,0,.749f,.073f,.758f,ink,metal);
 f.b(0,.072f,0,.179f,1.137f,.184f,steel,metal);
 for(int i=0;i<3;i++)f.b(0,.109f+.467f*i,0,.263f,.067f,.262f,brass,metal);
 f.b(0,1.207f,0,.514f,.103f,.228f,iron,metal);
 for(int s=-1;s<=1;s+=2){
  f.b(s*.23f,1.306f,0,.074f,.306f,.141f,iron,metal);
  f.b(s*.101f,1.418f,0,.168f,.169f,.611f,pewter,metal);
  f.b(s*.101f,1.437f,-.325f,.135f,.133f,.083f,ink,metal);
  f.b(s*.101f,1.463f,-.371f,.076f,.075f,.02f,glass,pane);
  f.b(s*.101f,1.409f,.311f,.187f,.189f,.116f,iron,metal);
  f.b(s*.101f,1.426f,.372f,.142f,.145f,.026f,glass,pane);
 }
 F map=f.sub(0,.708f,-.221f);
 map.b(0,0,0,.776f,.374f,.102f,navy,metal);
 for(int i=-7;i<=7;i++)map.b(.045f*i,.053f,-.056f,.042f,.046f+.021f*(hash(i+seed)%9),.019f,glass,lit);
 map.b(0,.028f,-.06f,.719f,.021f,.029f,gild,metal);
}
static void board(F f,U seed){
 frame(f,3.872f,1.334f,.773f,seed%2?oak:walnut);
 f.b(0,.773f,0,3.437f,.014f,.212f,iron,metal);
 for(int i=-1;i<=1;i++)for(int s=-1;s<=1;s+=2){
  F a=f.sub(1.179f*i,.773f,-.424f*s,s==1?0:2);
  seat(a.sub(0,-.773f,-.537f),seed%2?navy:slate);
  a.b(0,0,0,.487f,.025f,.313f,ink,metal);
  a.b(0,.022f,.144f,.487f,.304f,.036f,slate,metal);
  a.b(0,.039f,.121f,.451f,.269f,.014f,0x326389,lit);
  for(int j=0;j<7;j++)a.b((j-3)*.054f,.062f,.109f,.042f,.041f+.021f*(hash(j+i+seed)%9),.013f,j<4?glass:ember,lit);
  for(int j=0;j<4;j++)a.b(0,.025f,.077f-j*.041f,.421f,.006f,.033f,pewter,metal);
  mug(a.sub(.402f,0,0),porcelain);
  a.b(-.384f,0,.019f,.193f,.016f,.243f,chalk,wood);
  a.b(-.368f,.016f,.019f,.017f,.014f,.197f,navy,wood);
 }
}

// Brass rails and a proper marquetry front on the service consoles. Narrow
// enough to fit the rooms in the palace wings, and the Shard's upper suites.
static void sideboard(F f,U seed){
 U lacquer=seed%2?viridian:navy;
 frame(f,2.39f,.78f,.877f,mahogany);
 f.b(0,.157f,0,2.202f,.574f,.655f,walnut,wood);
 for(int j=-1;j<=1;j++)for(int k=0;k<3;k++){
  F drawer=f.sub(.699f*j,.184f+.174f*k,-.349f);
  drawer.b(0,0,0,.685f,.166f,.073f,gild,metal);
  drawer.b(0,.018f,-.043f,.639f,.131f,.044f,mahogany,wood);
  for(int s=-1;s<=1;s+=2)drawer.b(s*.184f,.064f,-.074f,.078f,.037f,.03f,brass,metal);
 }
 for(int s=-1;s<=1;s+=2){
  F vase=f.sub(s*.795f,.877f,0);
  for(int j=0;j<11;j++){
   float diam=.18f+.017f*(j<5?j:j<9?10-j:2);
   vase.b(0,.054f*j,0,diam,.054f,diam,j%5==0?gild:j%3==0?ivory:lacquer,wood);
  }
  for(int i=-2;i<=2;i++){
   float h=.319f-.039f*ab(i);
   vase.b(i*.032f,.594f,0,.021f,h,.022f,viridian,leaf);
   vase.b(i*.032f,.59f+h,0,.08f,.083f,.087f,i&1?rose:ivory,wood);
  }
 }
 F clock=f.sub(0,.877f,.014f);
 clock.b(0,0,0,.669f,.103f,.357f,gild,metal);
 clock.b(0,.098f,0,.506f,.516f,.313f,mahogany,wood);
 clock.b(0,.61f,0,.579f,.082f,.317f,brass,metal);
 clock.b(0,.139f,-.171f,.393f,.397f,.061f,ivory);
 for(int j=0;j<12;j++){
  float a=.523599f*j;
  clock.b(.156f*cosf(a),.323f+.156f*sinf(a),-.207f,.022f,.022f,.015f,iron,metal);
 }
 clock.b(-.047f,.327f,-.217f,.115f,.019f,.022f,iron,metal);
 clock.b(0,.327f,-.217f,.019f,.148f,.022f,iron,metal);
}
static void archive(F f,U seed){
 for(int s=-1;s<=1;s+=2)bookcase(f.sub(s*.954f,0,0),1.902f,seed+(s+1)*10,6);
 f.b(0,2.384f,0,3.92f,.106f,.523f,mahogany,wood);
 f.b(0,2.304f,-.192f,3.864f,.061f,.039f,gild,metal);
 for(int s=-1;s<=1;s+=2)f.b(s*1.874f,0,.056f,.112f,.116f,.884f,mahogany,wood);
}

// The public rooms use the same owner as their fittings. Keep the finishes
// (carpets, ceilings and wall panelling) on that storey when objects move.
static void carpet(F f,float width,float depth,U cloth,U edge){
 f.b(0,0,0,width,.021f,depth,cloth,wood);
 for(int s=-1;s<=1;s+=2){
  for(int k=0;k<3;k++){
   float d=.129f+.109f*k,t=k==1?.051f:.024f;
   f.b(s*(width*.5f-d),.021f,0,t,.008f,depth-d*2,edge,wood);
   f.b(0,.021f,s*(depth*.5f-d),width-d*2,.008f,t,edge,wood);
  }
  for(int i=-4;i<=4;i++)for(int j=-2;j<=2;j++){
   float a=.103f-.026f*ab(j);
   f.b(i*(width-.79f)*.104f+j*.044f,.022f,s*(depth*.5f-.239f)-a*.5f,.045f,.009f,a,edge,wood);
   f.b(s*(width*.5f-.239f)-a*.5f,.022f,i*(depth-.79f)*.104f+j*.044f,a,.009f,.045f,edge,wood);
  }
 }
}

// The trading floors, hotel lounges, public gardens and observation decks
// use different furniture families. Colour is tied to the address while
// the use of each bay is selected from a storey-specific sequence.
static void lounge(F f,U colour,U seed){
 for(int s=-1;s<=1;s+=2){
  F a=f.sub(0,0,1.147f*s,s>0?0:2);
  a.b(0,0,0,2.712f,.132f,.824f,iron,metal);
  a.b(0,.132f,0,2.874f,.204f,.943f,colour,wood);
  a.b(0,.313f,.371f,2.873f,.721f,.196f,tint(colour,-18),wood);
  for(int i=-1;i<=1;i++){
   a.b(.807f*i,.334f,-.102f,.793f,.146f,.725f,tint(colour,13),wood);
   a.b(.807f*i,.481f,.212f,.791f,.495f,.144f,colour,wood);
  }
  for(int i=-1;i<=1;i+=2){
   a.b(1.336f*i,.311f,.045f,.221f,.391f,.846f,tint(colour,-12),wood);
   a.b(.941f*i,.488f,.029f,.415f,.405f,.207f,accent(seed+i),wood);
   a.b(.941f*i,.652f,-.077f,.41f,.056f,.019f,ivory,wood);
  }
 }
 f.b(0,0,0,1.211f,.056f,.601f,iron,metal);
 for(int i=-1;i<=1;i+=2)f.b(i*.531f,.056f,0,.054f,.344f,.55f,brass,metal);
 f.b(0,.397f,0,1.576f,.055f,.751f,walnut,wood);
 pot(f.sub(-.497f,.452f,0),.246f,ivory,seed);
 folio(f.sub(.18f,.452f,0),colour);
 mug(f.sub(.596f,.452f,.09f),ivory);
}
static void trading(F f,U c,U seed){
 f.b(0,.715f,0,3.812f,.069f,1.487f,c,wood);
 for(int side=-1;side<=1;side+=2){
  F row=f.sub(0,0,.361f*side,side<0?0:2);
  row.b(0,0,.341f,3.561f,1.084f,.101f,iron,metal);
  row.b(0,1.078f,.339f,3.563f,.041f,.097f,steel,metal);
  for(int j=-1;j<=1;j+=2){
   F a=row.sub(.916f*j,0,0);
   a.b(j*.807f,0,0,.139f,.734f,.586f,iron,metal);
   a.b(0,.784f,0,.531f,.026f,.425f,slate,metal);
   a.b(0,.81f,.159f,.071f,.711f,.077f,pewter,metal);
   a.b(0,1.18f,.113f,1.28f,.068f,.093f,steel,metal);
   for(int k=-1;k<=1;k+=2){
    F panel=a.sub(k*.406f,1.017f,.039f);
    panel.b(0,0,0,.782f,.471f,.054f,ink,metal);
    panel.b(0,.025f,-.034f,.732f,.421f,.017f,0x102838,lit);
    panel.b(0,.37f,-.046f,.718f,.046f,.012f,0x288ba7,lit);
    for(int q=-5;q<=5;q++){
     U val=hash(seed+47*q+j*11+k*9+side);
     panel.b(.061f*q,.059f,-.048f,.043f,.021f+.021f*(val%13),.015f,(val&1)?0x3fc392:0xea6c68,lit);
    }
   }
   seat(a.sub(0,0,-.721f),slate);
   a.b(0,.786f,-.224f,.546f,.031f,.183f,ink,metal);
   a.b(.407f,.784f,-.239f,.074f,.037f,.132f,steel,metal);
   mug(a.sub(-.636f,.784f,-.16f),ivory);
  }
 }
}
static void maquette(F f,U seed,int id){
 // Scale models on a gridded drawing table. The glass taper at London
 // Bridge, the wedge of Leadenhall and the neighbouring City blocks.
 f.b(0,0,0,2.35f,.771f,1.195f,ink,metal);
 f.b(0,.749f,0,2.462f,.059f,1.306f,brass,metal);
 f.b(0,.804f,0,2.642f,.091f,1.492f,stone);
 f.b(0,.895f,0,2.423f,.024f,.201f,0x568498,pane);
 for(int i=-4;i<=4;i++)for(int j=-1;j<=1;j+=2){
  F a=f.sub(i*.259f,.895f,j*.403f);
  a.b(0,0,0,.221f,.026f,.519f,ivory);
  for(int h=0;h<2;h++){
   if(!i)continue;
   float height=.103f+.068f*(hash(seed+i+j*19+h)%6);
   a.b(0,.026f,(h-.5f)*.261f,.176f,height,.186f,ivory);
   a.b(0,.026f+height,(h-.5f)*.261f,.104f,.034f,.117f,steel,metal);
  }
 }
 for(int j=0;j<21;j++){
  float w=.219f-j*.008f;
  if(id==234)w=.221f;
  f.b(0,.921f+.056f*j,.391f,w,.057f,.397f-j*.014f,j%3?0x7faabc:iron,metal);
 }
 f.b(0,.924f,-.41f,.192f,.45f,.184f,glass,pane);
 f.b(0,.501f,-.612f,1.741f,.19f,.062f,iron,metal);
 f.text(id==234?"LEADENHALL":id==316?"LONDON BRIDGE":"CITY OF LONDON",0,.542f,-.654f,.111f,ivory);
}
static void meals(F f,U c,U seed){
 f.b(0,0,0,.742f,.076f,.707f,brass,metal);
 f.b(0,.076f,0,.217f,.66f,.219f,iron,metal);
 f.b(0,.718f,0,1.586f,.086f,1.195f,walnut,wood);
 f.b(0,.804f,0,1.481f,.018f,1.129f,c,wood);
 for(int s=-1;s<=1;s+=2){
  seat(f.sub(0,0,s*.867f,s>0?2:0),c);
  F place=f.sub(0,.822f,.326f*s,s>0?2:0);
  place.b(0,0,0,.282f,.031f,.291f,porcelain);
  place.b(0,.031f,0,.241f,.021f,.221f,0xe6c98b,wood);
  for(int i=0;i<4;i++)place.b(.108f-.068f*i,.053f,0,.053f,.052f,.109f,i%2?0x79a041:0xbb6344,wood);
  for(int q=-1;q<=1;q+=2)place.b(.226f*q,0,0,.024f,.018f,.237f,steel,metal);
  place.b(.359f,0,.112f,.114f,.021f,.111f,steel,metal);
  place.b(.359f,.021f,.112f,.019f,.12f,.021f,steel,metal);
  place.b(.359f,.141f,.112f,.116f,.119f,.113f,glass,pane);
 }
 pot(f.sub(-.517f,.822f,0),.242f,cream,seed|1);
}
static void botanical(F f,U seed){
 // The planting screen grows over a small pastry and tea kiosk. Clear
 // glazed views remain between the green wall and the garden seating.
 f.b(0,0,0,3.531f,.951f,.768f,0x21544b,wood);
 for(int i=-14;i<=14;i++)
  f.b(i*.118f,.049f,-.403f,.067f,.856f,.053f,tint(0x287566,i%4*7),wood);
 f.b(0,.948f,0,3.672f,.119f,.917f,ivory);
 for(int s=-1;s<=1;s+=2){
  f.b(s*1.698f,.963f,.24f,.12f,1.687f,.129f,brass,metal);
  for(int i=0;i<5;i++)pot(f.sub(1.646f*s,1.082f+i*.302f,.129f),.277f,teal,i*13+s);
 }
 f.b(0,2.479f,.172f,3.604f,.122f,.673f,walnut,wood);
 for(int i=-7;i<=7;i++){
  F basket=f.sub(i*.214f,2.583f,.134f);
  basket.b(0,0,0,.214f,.123f,.593f,0x193c36,wood);
  U h=hash(seed+i);
  for(int k=0;k<5;k++){
   float L=.238f+.046f*((h>>(k*3))&7);
   basket.b(.067f*(k%3-1),.106f,(k-2)*.131f,.142f,L,.156f,tint(k%2?0x38733c:0x5f9239,i%4*7),leaf);
   if(k==0||k==4)basket.b(.074f*(k%3-1),.089f+L,(k-2)*.131f,.114f,.119f,.128f,i%3?ivory:0xff8885,wood);
  }
  if(ab(i)>4)for(int k=0;k<4;k++)
   basket.b(.053f*(k%2),-.152f-.162f*k,-.384f,.169f,.177f,.176f,k%2?0x317745:0x57803a,leaf);
 }
 f.b(0,2.042f,.046f,2.187f,.451f,.105f,brass,metal);
 f.b(0,2.073f,-.026f,2.114f,.391f,.056f,0x193c36,wood);
 f.text("SKY GARDEN",0,2.161f,-.071f,.194f,ivory);
 for(int i=-1;i<=1;i+=2)f.b(i*.815f,2.464f,.043f,.035f,.039f,.061f,brass,metal);
 F pastry=f.sub(-.609f,1.067f,0);
 for(int i=0;i<3;i++){
  pastry.b(0,i*.228f,0,1.36f,.038f,.538f,brass,metal);
  if(i==2)break;
  for(int j=-2;j<=2;j++){
   F cake=pastry.sub(.249f*j,.038f+i*.228f,-.039f);
   cake.b(0,0,0,.174f,.062f,.227f,0xb8713c,wood);
   cake.b(0,.061f,0,.174f,.028f,.223f,ivory,wood);
   cake.b(0,.088f,0,.174f,.039f,.224f,i?0xdd9841:0x673620,wood);
   cake.b(0,.126f,0,.049f,.039f,.049f,red,wood);
  }
 }
 for(int s=-1;s<=1;s+=2)pastry.b(s*.65f,0,0,.027f,.466f,.533f,glass,pane);
 F machine=f.sub(.884f,1.067f,.083f);
 machine.b(0,0,0,.816f,.093f,.423f,steel,metal);
 machine.b(0,.091f,.139f,.81f,.476f,.137f,teal,metal);
 machine.b(0,.392f,0,.832f,.196f,.454f,0xb8734c,metal);
 for(int s=-1;s<=1;s+=2){
  machine.b(.201f*s,.342f,-.096f,.084f,.084f,.09f,steel,metal);
  mug(machine.sub(.2f*s,.094f,-.118f),ivory);
  mug(machine.sub(.2f*s,.588f,.067f),teal);
 }
}


// The bell rostrum is a timber enclosure with a rail and a carved screen,
// open towards the central aisle. The loss book sits beneath a separate lamp.
static void underwriting(F f){
 carpet(f,6.82f,5.779f,0x533037,0xcdaf64);
 F wall=f.sub(0,0,1.171f);
 wall.b(0,0,0,4.879f,3.436f,.162f,mahogany,wood);
 for(int j=-3;j<=3;j++){
  F bay=wall.sub(.669f*j,.142f,-.112f);
  bay.b(0,0,0,.611f,3.196f,.084f,oak,wood);
  bay.b(0,.065f,-.046f,.515f,3.062f,.039f,walnut,wood);
  bay.b(0,.163f,-.082f,.432f,2.865f,.04f,mahogany,wood);
 }
 wall.b(0,3.418f,0,5.132f,.164f,.39f,oak,wood);
 wall.b(0,3.564f,0,5.243f,.106f,.48f,brass,metal);
 wall.b(0,2.69f,-.254f,3.956f,.556f,.086f,brass,metal);
 wall.b(0,2.724f,-.316f,3.862f,.479f,.062f,ink,wood);
 wall.text("LUTINE BELL",0,2.821f,-.363f,.283f,ivory);
 for(int s=-1;s<=1;s+=2){
  for(int j=0;j<2;j++){
   F q=f.sub(s*2.208f,0,1.014f-j*1.941f);
   q.b(0,0,0,.157f,1.178f,.164f,mahogany,wood);
   q.b(0,1.17f,0,.232f,.091f,.236f,gild,metal);
   q.b(0,1.256f,0,.162f,.149f,.151f,brass,metal);
  }
  f.b(s*2.21f,1.023f,.042f,.135f,.117f,1.984f,oak,wood);
  for(int j=0;j<7;j++)f.b(s*2.21f,0,-.712f+j*.246f,.052f,1.047f,.052f,brass,metal);
  wall.b(s*1.887f,2.104f,-.318f,.173f,.792f,.211f,gild,metal);
  wall.b(s*1.887f,2.37f,-.444f,.221f,.418f,.219f,ember,lamp);
 }
 lampStand(f.sub(1.221f,1.137f,.132f),viridian);
}
static void steelBar(F f){
 // A suspended brass rack with inverted glasses, mirrors and a
 // refrigerated counter. Blue and silver echo the circular curtain wall.
 f.b(0,1.009f,.994f,3.141f,1.577f,.063f,0x415568,metal);
 f.b(0,2.569f,.413f,3.394f,.082f,1.224f,ink,metal);
 f.b(0,2.633f,.413f,3.506f,.069f,1.319f,brass,metal);
 for(int s=-1;s<=1;s+=2){
  f.b(1.52f*s,2.294f,.742f,.094f,.308f,.096f,brass,metal);
  f.b(1.379f*s,2.509f,-.082f,.409f,.064f,.107f,ember,lamp);
 }
 for(int k=-5;k<=5;k++){
  F wine=f.sub(.205f*k,2.205f,-.114f);
  wine.b(0,.326f,0,.108f,.041f,.121f,steel,metal);
  wine.b(0,.154f,0,.022f,.184f,.021f,steel,metal);
  wine.b(0,0,0,.138f,.159f,.123f,glass,pane);
 }
 f.b(0,.279f,-.496f,2.011f,.47f,.082f,brass,metal);
 f.b(0,.304f,-.547f,1.958f,.414f,.037f,navy,metal);
 f.text("THE GHERKIN",0,.413f,-.582f,.192f,ivory);
}
static void overnight(F f,U c,U seed){
 frame(f,1.931f,.698f,.782f,c);
 lampStand(f.sub(.526f,.782f,0),ivory);
 f.b(-.321f,.782f,0,.893f,.042f,.533f,oak,wood);
 f.b(-.526f,.824f,.071f,.244f,.296f,.196f,pewter,metal);
 f.b(-.526f,1.119f,.071f,.249f,.047f,.199f,ink,metal);
 f.b(-.684f,.874f,.071f,.077f,.197f,.072f,iron,metal);
 mug(f.sub(-.17f,.824f,-.076f),ivory);
 f.b(.017f,.824f,.129f,.141f,.112f,.145f,teal,wood);
 f.b(.017f,.936f,.129f,.15f,.019f,.153f,gild,metal);
 for(int i=0;i<2;i++){
  F bag=f.sub(.423f,.202f*i,-.016f);
  bag.b(0,0,0,.705f,.201f,.51f,accent(seed+i),wood);
  for(int s=-1;s<=1;s+=2)bag.b(.223f*s,0,0,.062f,.204f,.521f,walnut,wood);
  bag.b(0,.071f,-.274f,.167f,.046f,.061f,brass,metal);
 }
}

static void makePiece(F f,Piece k,U seed){
 int id=f.group/100;
 U livery=id==232?0x215974:id==233?0x25694f:id==234?0x9a4431:id==235?0x2f415b:id==263?0x653d2d:id==316?0x685879:accent(id);
 switch(k){
 case Dealing:trading(f,livery,seed);break;
 case Sofa:lounge(f,livery,seed);break;
 case Models:maquette(f,seed,id);break;
 case Dining:meals(f,livery,seed);break;
 case Suite:overnight(f,livery,seed);break;
 case Movement:case Engine:machinery(f,k==Engine);break;
 case Reading:reading(f,f.o.z>300);break;
 case Organ:organ(f,f.group/100==231);break;
 case Piano:piano(f);break;
 case Gallery:gallery(f,seed);break;
 case Press:mint(f);break;
 case Rostrum:rostrum(f);underwriting(f);break;
 case Bar:case Serving:
  if(id==233&&f.o.y>155&&k==Bar)botanical(f,seed);
  else {drinks(f,seed,k==Serving);if(id==232)steelBar(f);}
  break;
 case Garden:winter(f,seed);break;
 case Viewer:viewer(f,seed);break;
 case Meeting:board(f,seed);break;
 case Commode:sideboard(f,seed);break;
 case Library:archive(f,seed);break;
 }
}
// Dimensions in the local frame, including seats and overhangs. In addition
// to the footprint, keep a clear band all round and a 2 m standing space.
static constexpr V envelope[]={
 {4.26f,2.42f,1.59f},{3.5f,1.48f,2.34f},{3.87f,3.84f,2.38f},
 {1.84f,1.37f,2.99f},{4.44f,3.48f,.99f},{2.95f,2.74f,1.36f},
 {4.26f,2.42f,1.59f},{5.31f,3.71f,2.95f},{3.79f,3.38f,2.22f},
 {3.63f,2.74f,1.53f},{.83f,1.7f,.91f},{3.93f,1.22f,2.43f},
 {2.43f,1.93f,.92f},{3.97f,2.51f,1.05f},{3.79f,2.75f,2.22f},
 {3.89f,1.55f,2.77f},{3.02f,1.1f,3.36f},{2.72f,2.22f,1.61f},{1.69f,1.53f,2.31f},{2.01f,1.32f,.81f}};
struct Index {int head[50];};
static Index* indexById;
static int* next;
static int places,storeys;
static bool included(int id){
 return (id>=1&&id<=4)||id==203||id==204||id==213||id==216||id==219||id==220||id==224||
  (id>=230&&id<=235)||(id>=246&&id<=248)||(id>=259&&id<=263)||
  id==273||id==274||id==275||id==285||(id>=314&&id<=316)||id==467||
  id==5075||id==5148||id==5189||id==5217||id==5236||id==5356;
}
struct Room {
 int id,level,start;
 float y;
 struct Site {V p,h;} prior[96];
 int n;
 Room(int owner,int floor,float height):id(owner),level(floor),start(length),y(height),n(0){}
 ~Room(){if(n)++storeys;}
 // Test the actual source geometry. Keep lift landings, the gap around
 // a stairwell and raised platforms open. Reject unsupported corners.
 bool free(V& p,V h,float aisle)const{
  int support=0;
  for(int i=0;i<n;i++){
   auto q=prior[i];
   if(ab(q.p.x-p.x)<q.h.x+h.x+1.32f&&ab(q.p.z-p.z)<q.h.z+h.z+1.32f)return false;
  }
  for(int a=level>0?level-1:0;a<=level+1;a++){
   for(int row=indexById[id].head[a];row;row=next[row-1]){
    const Box& b=boxes[row-1];V r=b.s*.5f;
    float top=b.p.y+r.y;
    if(top<y-.004f||b.p.y-r.y>y+h.y)continue;
    float dx=b.p.x-p.x,dz=b.p.z-p.z;
    float buffer=(b.flags&8192)?2.6f:aisle;
    if(ab(dx)>r.x+h.x+buffer||ab(dz)>r.z+h.z+buffer)continue;
    // Thin woven carpets, parquet edging and inlaid paving are part
    // of the walking surface. Raise the base only on a full-width rug.
    if(top>y+.004f){
     if(top>y+.086f||b.s.y>.086f)return false;
     if(ab(dx)+h.x<r.x&&ab(dz)+h.z<r.z)p.y=mx(p.y,top);
     continue;
    }
    if(ab(top-y)>.004f||b.s.y<.137f)continue;
    for(int i=0;i<9;i++)
     if(ab(dx-(i%3-1)*h.x)<r.x+.001f&&ab(dz-(i/3-1)*h.z)<r.z+.001f)support|=1<<i;
   }
  }
  return support==511;
 }
 bool put(Piece k,float x,float z,int turn=0,float aisle=1.18f){
  if(n>=96)return false;
  V full=envelope[k],p={x,y,z},h={full.x*.5f,mx(full.y,2.03f),full.z*.5f};
  if(turn&1)h={h.z,h.y,h.x};
  if(!free(p,h,aisle))return false;
  F f=F{p,1,0,U(id*100+level),0}.sub(0,0,0,turn);
  int first=length;
  makePiece(f,k,hash(f.group*257+n));
  if(!sample[id].group||k==Rostrum||(k==Organ&&id==231)||
     (id==233&&k==Bar&&f.o.y>155&&f.o.x<828)|| (id==316&&k==Garden&&level==42&&z<106))sample[id]=f;
  for(int j=first;j<length;j++)furnitureKeys[j]=firstRow+first;
  prior[n++]={p,h};places++;
  #ifdef LANDMARK_SURVEY
  logline("FIT %u %d %.3f %.3f %.3f %d %d %d",f.group,k,x,p.y,z,turn,first,length);
  #endif
  return true;
 }
};
static void state(){
 // The Elizabeth Tower stairs rise down one side. Keep the long axis
 // through both doors free and give the clock its own top-floor display.
 for(int l=0;l<12;l++){
  Room r(203,l,.34f+l*5);
  r.put(l==0||l==11?Movement:l%2?Reading:Gallery,-255,l==0?185.8f:191.f);
  r.put(l%3?Commode:Library,-255,197.1f,2);
 }
 for(int l=0;l<5;l++){
  Room r(204,l,.34f+l*5);
  // Commons and Lords already have their own fitted chambers and dais.
  // Extend the green/red schemes to the adjacent members' reading rooms.
  for(int s=-1;s<=1;s+=2)for(int wing=-1;wing<=1;wing+=2){
   float z=300+wing*81,x=-277+s*18;
   r.put(Reading,x,z);
   r.put(Reading,x+s*6,z);
   r.put(Library,x,z+wing*7,wing>0?2:0);
   r.put(Gallery,x+s*6,z+wing*7,wing>0?2:0);
   for(int j=0;j<6;j++){
    float y=300+wing*(13+11*j);
    if(s<0&&ab(y-264)<10)continue; // independent west tower intrusion
    r.put(j%3==0?Commode:j%3==1?Reading:Gallery,-277+24*s,y,s>0?1:3);
   }
  }
 }
 // Paired cases stand clear of the processional route. Do not overlay
 // the existing choir stalls or the tiled pavement under the dome.
 {
  Room r(213,0,.34f);
  for(int s=-1;s<=1;s+=2){
   r.put(Organ,-441,274+s*7.31f,s>0?2:0,.913f);
   r.put(Organ,-410,274+s*12,s>0?2:0);
   for(int j=1;j<6;j++)r.put(j%2?Reading:Library,-542+j*17,274+s*18,s>0?2:0,.93f);
  }
 }
 for(int l=0;l<4;l++){
  Room r(216,l,.34f+l*5);
  for(int s=-1;s<=1;s+=2){
   r.put(Piano,-869+17*s,89.4f);
   r.put(Gallery,-869+17*s,77.5f);
   r.put(Commode,-869+20*s,109.6f,2);
   for(int room=0;room<4;room++){
    float z=room==0?42:room==1?59:room==2?140:157;
    r.put(Commode,-869+12*s,z);
    r.put(Gallery,-869+21*s,z);
   }
  }
  for(int id=219;id<=220;id++){
   Room wing(id,l,.34f+l*5);
   float z=id==219?48.58f:161.42f;
   for(int s=-1;s<=1;s+=2){
    wing.put(s<0?Gallery:Piano,-821+5.7f*s,z-4.8f,1,.924f);
    wing.put(s<0?Commode:Serving,-821+5.7f*s,z+4.8f,1,.924f);
   }
  }
 }
 for(int l=0;l<3;l++){
  Room r(224,l,.34f+l*5);
  for(int s=-1;s<=1;s+=2)for(int i=0;i<8;i++){
   float x=-475+s*(11+i*9.36f);
   for(int j=-1;j<=1;j+=2)
    r.put(i%4==2?Commode:Gallery,x,-302+j*5.55f,j>0?2:0);
  }
 }
 {
  Room r(231,0,.74f);
  for(int s=-1;s<=1;s+=2){
   r.put(Organ,340+s*23,-260);
   r.put(Organ,340+s*24,-236.5f);
   for(int j=0;j<3;j++)r.put(j==1?Reading:Library,340+s*24,-252+j*7,s>0?1:3);
   for(int j=0;j<3;j++)r.put(j==1?Reading:Commode,340+s*20,-184+j*9,s>0?1:3);
  }
 }
}
static void fortress(){
 for(int l=0;l<4;l++){
  Room r(262,l,.43f+l*7.22f);
  for(int s=-1;s<=1;s+=2){
   r.put(l==0?Press:l==1?Organ:l==2?Reading:Gallery,1060+s*9,-220);
   r.put(l==0?Gallery:l==2?Library:Commode,1060+s*14,-193,2);
   r.put(l==0?Press:Gallery,1060+s*6,-194,2,.91f);
   r.put(l==0?Library:l==1?Organ:l==2?Press:Gallery,1060+s*5.8f,-219,0,.926f);
   r.put(l==2?Reading:Commode,1060+s*17.3f,-213,0,.91f);
  }
 }
 for(int i=0;i<6;i++){
  int id=(i<3?246:259)+i%3;
  Room r(id,0,.48f);
  float x=i<3?1017.19f:1102.81f,z=-225.41f+19.41f*(i%3);
  r.put(i%3==0?Press:i%3==1?Serving:Library,x+4.25f,z+4.38f,0,.844f);
  r.put(i%3==1?Commode:Reading,x-4.25f,z+4.45f,2,.82f);
 }
 for(int id=314;id<=315;id++)for(int l=0;l<10;l++){
  Room r(id,l,.34f+l*4.6f);
  float z=id==314?-9:57;
  for(int s=-1;s<=1;s+=2){
   // Separate pier rooms flank the road. Leave the line from the doorway
   // to the stairs clear in each one, on both sides of the carriageway.
   float x=940+s*(l==0?14.64f:14.2f); // clear the bridge parapet
   r.put(l==0?Engine:l>7?Viewer:l%3==0?Reading:Gallery,x,z-7.45f,0,.918f);
   r.put(l>=8?Viewer:Commode,x+2.38f,z+7.63f,1,.921f);
  }
 }
}

// Project the footprint from the actual floor panels. The Gherkin and Shard
// taper in both axes. Leadenhall retreats on only one, and Canary Wharf steps
// back in stages. Do not extend a ground-floor preset through the glazing.
static void tower(int id,int last){
 for(int l=last;l>=0;l--){
  int group=id==233&&l==31?30:l;
  float y=1e5f;
  for(int i=indexById[id].head[group];i;i=next[i-1]){
   const Box& b=boxes[i-1];V s=b.s;
   if(s.x*s.z<12||s.y>.71f||s.y<.2f||(b.flags&8192))continue;
   float t=b.p.y+s.y*.5f;
   if(t<.1f||(id==233&&l==31&&t<155))continue;
   y=mn(y,t);
  }
  // The Sky Garden's structural terrace is above a second set of
  // panels grouped with floor 30 rather than the lift's stop 31.
  if(id==233&&l==31)y=155.67f;
  if(y>9999)continue;
  float x0=1e5f,z0=1e5f,x1=-1e5f,z1=-1e5f;
  for(int i=indexById[id].head[group];i;i=next[i-1]){
   const Box& b=boxes[i-1];V p=b.p,h=b.s*.5f;
   if(ab(p.y+h.y-y)>.003f||h.y<.095f||h.x*h.z<2)continue;
   x0=mn(x0,p.x-h.x);x1=mx(x1,p.x+h.x);z0=mn(z0,p.z-h.z);z1=mx(z1,p.z+h.z);
  }
  Room r(id,group,y);
  float x=(x0+x1)*.5f,z=(z0+z1)*.5f,w=(x1-x0)*.5f,d=(z1-z0)*.5f;
  if(id==263&&l==0){
   r.put(Rostrum,499,-272);
   r.put(Reading,515,-272);
  }
  if(id==232&&(l==32||l==33)){
   r.put(l==33?Bar:Serving,677,-240,0,.968f);
   r.put(l==33?Bar:Serving,677,-220,2,.968f);
  }
  if(id==233&&l==31){
   for(int s=-1;s<=1;s+=2){
    r.put(Bar,828+s*2.89f,-206.47f,0,.91f);
    r.put(Garden,828+s*2.914f,-161.5f,2,.904f);
    for(int j=-2;j<=2;j++)r.put(Garden,828+s*12,-184+j*7,s>0?1:3,.91f);
   }
  }
  bool gherkin=id==232&&l>=32,shard=id==316&&l>=18;
  bool special=gherkin||shard||(id==233&&l==31);
  Piece use=Meeting;
  if(!l)use=id==4?Gallery:Garden;
  if(id==1&&l)use=Commode;
  if(id==4&&l%4)use=Gallery;
  if(id==467)use=l<2?Bar:l==2?Serving:Commode;
  if(id==232&&l>=32)use=l==32?Serving:l==33?Bar:Viewer;
  if(id==233&&l==31)use=Garden;
  if(id==316&&l>=18)use=l<21?Bar:l<40?Commode:l<42?Serving:l<44?Garden:l==45?Bar:Viewer;
  if(id>=5000&&l==last)use=Serving;
  if(id==235&&l==last)use=Viewer;
  if(id==316&&l>=44){
   // The central bay on each side is a stop on the visitor route.
   // Place viewers outboard of the standing positions on the north side.
   for(int s=-1;s<=1;s+=2){
    r.put(Viewer,x+s*3.15f,z-d+2.342f,0,.73f);

   }
   continue;
  }
  // Offices retain their existing desks, stairs and landings. Each tenant
  // has a different balance of workstations, samples and informal seating.
  const Piece city[]={Dealing,Meeting,Sofa,Models,Library,Gallery,Garden};
  bool work=use==Meeting&&l>0,room=id==316&&l>=21&&l<40;
  bool food=(id==316&&((l>=18&&l<21)||(l>=40&&l<42)))||gherkin;
  if(work||food||!l||id==467){
   U phase=hash(id*271+l*311);
   int cap=w*d>520?16:w*d>230?9:5;
   for(int j=0;j<6&&r.n<cap;j++){
    for(int corner=0;corner<4&&r.n<cap;corner++){
     int s=(corner&1)?1:-1,t=(corner&2)?1:-1;
     int face=j%2?(s>0?1:3):(t>0?2:0);
     float u[]={.341f,.77f,.664f,.75f,.33f,.52f};
     float v[]={.824f,.436f,.724f,.171f,.521f,.26f};
     float ax=x+s*w*u[j],az=z+t*d*v[j];
     Piece pick=city[(phase+corner*3+j*5)%7];

     if(food||id==467)pick=(j%3==1?Garden:Dining);
     if(!l)pick=j==0?Models:j==1?Sofa:j%2?Garden:Gallery;
     if(id==263&&l==0)pick=j%3?Dealing:Library;
     if(id==234&&work&&j==0)pick=Models;
     if(id==235&&work&&j==1)pick=Dealing;
     if(id==316&&l>=21)continue;
     if(id==285&&!l&&j==0&&t<0&&s>0)continue; // station apron
     r.put(pick,ax,az,face,1.062f);
    }
   }
  }
  if(id==316&&l>=18&&l<44){
   for(int s=-1;s<=1;s+=2){
    int face=s>0?2:0;
    float far=z+s*(d-3.37f);
    if(room){
     r.put(l%2?Sofa:Suite,x,far,face,.924f);
     r.put(Suite,x+1.88f,far-3.411f*s,face,.953f);
    }else{
     r.put(l>=42?Garden:Dining,x,far,face,.956f);
     r.put(l>=42?Viewer:Dining,x-3.37f,far,face,.912f);
    }
   }
  }
  // Mirrored pairs face inward from opposite edges. Occupied bays drop
  // out before emission rather than shifting through a partition.
  for(int j=0;j<4;j++)for(int sign=-1;sign<=1;sign+=2){
   int cap=special||l==0||id==467?9:4;
   if(r.n>=cap)break;
   float sx=sign,sz=j%2?1.f:-1.f;
   float px=x+sx*w*(j<2?.586f:.774f),pz=z+sz*d*(j<2?.679f:.344f);
   int face=j<2?(sz>0?2:0):(sx>0?1:3);
   Piece item=r.n>=2&&use==Garden?Serving:r.n>=2&&use==Bar?Garden:use;
   if(use==Meeting&&r.n==1)item=l%3?Models:Garden;
   if(use==Meeting&&!r.n&&l%5==2)item=Gallery;
   if(id==263&&l==0)item=Reading;

   if(!r.put(item,px,pz,face,1.031f)&&r.n==0){
    if(!r.put(item,px,pz,face+1,.917f)&&special)
     r.put(use==Garden?Garden:Viewer,px,pz,face,.921f);
   }
  }
 }
}
static void capsules(){
 // Retain the timber bench and the clear boarding side in all 32 pods.
 // Mount a riverside skyline key on the opposite end of each cabin.
 for(int i=indexById[230].head[0];i;i=next[i-1]){
  const Box& b=boxes[i-1];
  if(ab(b.s.x-5.52f)>.002f||ab(b.s.y-.42f)>.002f||ab(b.s.z-5.8f)>.002f)continue;
  F f=F{b.p,1,0,23000,0}.sub(.04f,.562f,-2.613f);
  int first=length;
  for(int s=-1;s<=1;s+=2){
   f.b(s*.666f,.713f,0,.054f,.368f,.074f,steel,metal);
   bool brace=b.p.z>159.f;
   f.b(s*.666f,.674f,brace?-.05f:-.14f,.193f,.052f,brace?.142f:.326f,ink,metal);
  }
  f.b(0,.925f,0,1.678f,.508f,.095f,navy,metal);
  f.b(0,.946f,-.058f,1.626f,.016f,.021f,brass,metal);
  f.text("THAMES",0,1.262f,-.063f,.123f,ivory);
  for(int k=-13;k<=13;k++){
   float h=.053f+.016f*(hash(k+91)%10);
   f.b(k*.058f,1.014f,-.059f,.055f,h,.019f,glass,lit);
   if(!(k%6))f.b(k*.058f,1.014f+h,-.06f,.017f,.07f,.019f,gild,metal);
  }
  f.b(0,.986f,-.06f,1.588f,.021f,.02f,0x2595C8,lit);
  if(b.p.y<4)sample[230]=f;
  for(int j=first;j<length;j++)furnitureKeys[j]=firstRow+first;
  places++;
 }
 ++storeys;
}
static void generate(int count){
 int start=length;
 // The city grid is built after appendLondon. Reuse the immutable baked
 // group addresses here, keyed by building and storey, then release them.
 indexById=make<Index>(5400);
 next=make<int>(count);
 for(int i=0;i<count;i++){
  U group=boxes[i].group;
  if(group>=540000||!included(group/100)||group%100>=49)continue;
  auto& first=indexById[group/100].head[group%100];
  next[i]=first;first=i+1;
 }
 state();fortress();capsules();
 static const int sites[][2]={{1,16},{2,12},{3,23},{4,13},{232,34},{233,31},{234,40},
  {235,44},{263,14},{273,25},{274,12},{275,33},{285,13},{316,47},{467,3},{5075,45},
  {5148,31},{5189,28},{5217,36},{5236,22},{5356,22}};
 for(auto& s:sites)tower(s[0],s[1]);
 dealloc(next);dealloc(indexById);next=nullptr;indexById=nullptr;
 int owners=0;
 for(int i=0;i<5400;i++)owners+=sample[i].group!=0;
 logline("LONDON LANDMARKS owners=%d storeys=%d fittings=%d rows=%d",owners,storeys,places,length-start);
}
}
static void londonLandmarks(int count){Landmarks::generate(count);}
