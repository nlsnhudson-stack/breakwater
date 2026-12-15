// The fish shop has its own tiled fryer's range and wrapping bench.
static void fishShop(F f,float r){
 U tile=0x247075;
 F a=f.sub(-1.85f,0,5.012f);
 a.b(0,0,0,4.927f,.983f,1.145f,0xefe2c9);
 for(int j=-1;j<=1;j+=2)a.b(0,.496f+.365f*j,-.591f,4.922f,.117f,.068f,tile);
 for(int j=-3;j<=3;j++){
  a.b(j*.684f,.307f,-.592f,.322f,.272f,.049f,tile);
  a.b(j*.684f,.389f,-.615f,.479f,.107f,.039f,tile);
 }
 a.b(0,.972f,0,5.107f,.121f,1.255f,steel,metal);
 a.b(0,1.095f,-.535f,4.991f,.567f,.065f,glass,pane);
 for(int j=-1;j<=1;j++){
  F tray=a.sub(j*1.625f,1.084f,-.03f);
  tray.b(0,0,0,1.532f,.111f,.858f,ink,metal);
  for(int i=0;i<6;i++){
   float x=(i-2.5f)*.233f;
   tray.b(x,.116f,0,.207f,.086f,.619f,0xd38c39,wood);
   tray.b(x,.201f,.051f,.151f,.054f,.459f,0xe7a243,wood);
  }
 }
 for(int j=-1;j<=1;j+=2)a.b(j*2.411f,1.086f,0,.106f,.631f,1.178f,steel,metal);
 a.b(0,1.666f,0,5.148f,.247f,1.209f,steel,metal);
 a.b(0,1.622f,-.334f,4.898f,.056f,.18f,ember,lamp);
 a.b(0,1.904f,.122f,4.757f,.352f,.945f,slate,metal);
 a.b(0,2.229f,.16f,1.164f,1.341f,.866f,steel,metal);
 a.text("FRESH COD",0,1.727f,-.627f,.128f,navy,1.361f,wood);
 till(f.sub(1.655f,0,5.1f),2.185f,tile);
 F run=f.sub(-.53f,0,9.681f);
 cabinet(run,7.956f,0xbad0c9,11);
 run.b(0,1.057f,.398f,8.651f,1.833f,.112f,0x294c52,wood);
 for(int j=0;j<3;j++){
  F sign=run.sub((j-1)*2.735f,2.006f,.295f);
  board(sign,j==0?"FISH":j==1?"CHIPS":"SIDES",2.568f,0x203842,cream);
  sign.b(0,.784f,0,2.68f,.075f,.14f,ember,lamp);
  run.b((j-1)*2.34f,.905f,.059f,1.717f,.098f,.589f,steel,metal);
  for(int k=0;k<2;k++){
   run.b((j-1)*2.34f+k*.56f-.28f,1.004f,.044f,.471f,.244f,.434f,slate,metal);
   run.b((j-1)*2.34f+k*.56f-.28f,1.205f,-.341f,.055f,.064f,.475f,ink,metal);
  }
 }
 F ledge=f.sub(-r+.682f,0,2.4f,3);
 ledge.b(0,.952f,0,3.444f,.115f,.608f,oak,wood);
 ledge.b(0,1.065f,.256f,3.441f,.573f,.114f,tile);
 for(int j=0;j<3;j++){
  seat(ledge.sub(j*1.008f-1,0,-.67f),tile,false,.68f);
  ledge.b((j-1)*1.005f,1.067f,.013f,.109f,.203f,.117f,ox,wood);
 }
 for(int j=0;j<2;j++)print(ledge.sub(-.767f+1.537f*j,1.806f,.302f),1.334f,.911f,j+2);
}
static void lobby(F f,float r){
 F a=f.sub(0,0,10.022f);
 a.b(0,0,0,2*r-.709f,3.56f,.192f,0x302538,wood);
 a.b(0,.12f,-.114f,2*r-.722f,.573f,.099f,ox,wood);
 for(int j=0;j<4;j++){
  F p=a.sub(-2.242f+j*2.489f,.883f,-.201f);
  p.b(0,0,0,1.941f,2.333f,.117f,brass,metal);
  p.b(0,.065f,-.079f,1.819f,2.208f,.113f,0x28212e,wood);
  p.b(0,.16f,-.149f,1.689f,1.825f,.067f,accent(j*5+9),wood);
  p.b(j%2?.392f:-.392f,1.214f,-.192f,.53f,.541f,.033f,j%2?0xea9d44:0xf8d58c,lit);
  for(int k=0;k<7;k++){
   float h=.794f+.136f*(hash(k*5+j*13)%6);
   p.b((k-3)*.235f,.157f,-.221f,.239f,h,.029f,tint(ink,k*6),wood);
  }
  const char* title=j==0?"FROST":j==1?"SOL":"EMBER";
  p.text(j==3?"MOON":title,0,.428f,-.253f,.261f,cream,1.14f);
  p.b(0,2.237f,-.186f,1.877f,.053f,.261f,ember,lit);
 }
 // Brass posts and queue barriers, with a through aisle to the stairs.
 for(int j=0;j<2;j++){
  F q=f.sub(-2.973f+j*4.256f,0,2.614f);
  for(int i=0;i<3;i++){
   q.b(0,0,i*1.926f,.252f,.062f,.256f,ink,metal);
   q.b(0,.062f,i*1.926f,.064f,.814f,.066f,brass,metal);
   q.b(0,.857f,i*1.926f,.132f,.126f,.129f,brass,metal);
   if(i<2)q.b(0,.736f,i*1.926f+.967f,.046f,.094f,1.926f,red,wood);
  }
 }
 for(int j=-1;j<=1;j+=2)pot(a.sub(.927f+j*1.724f,0,-.836f),.626f,brass,j);
 f.b(-5.183f,0,3.298f,4.391f,.016f,1.826f,0x7d3434,wood);
}
static void vinyl(F f){
 F a=f.sub(-.047f,0,9.998f);
 a.b(0,.1f,0,7.532f,2.816f,.181f,0x342942,wood);
 a.text("ROUGH CUT",0,1.735f,-.115f,.442f,0xffcc6d,1.289f);
 for(int i=-1;i<=1;i+=2){
  a.b(0,1.943f+i*.399f,-.12f,4.613f,.041f,.061f,0xd46551,lit);
  F s=a.sub(i*2.992f,0,-.51f);
  s.b(0,0,0,.852f,1.633f,.761f,walnut,wood);
  s.b(0,.053f,-.389f,.753f,1.522f,.082f,ink,wood);
  for(int j=0;j<2;j++){
   s.b(0,.271f+.806f*j,-.431f,.514f,.439f,.034f,0x60676a,metal);
   s.b(0,.377f+.806f*j,-.455f,.275f,.228f,.043f,ink,metal);
  }
 }
 for(int i=0;i<2;i++){
  F shelf=f.sub(-1.878f,0,3.21f+i*2.661f);
  shelf.b(0,0,0,2.538f,.705f,.892f,0x8d5735,wood);
  shelf.b(0,.68f,0,2.653f,.177f,.948f,oak,wood);
  for(int j=-2;j<=2;j++){
   for(int k=0;k<10;k++){
    F b=shelf.sub(j*.496f,.85f,.078f*(k-4.5f));
    b.b(0,0,0,.403f,.417f+.037f*(k%3),.064f,accent(170*i+j*3+k),wood);
    if(k==0)b.b(0,.082f,-.055f,.222f,.182f,.064f,ink,wood);
   }
  }
  shelf.b(0,.882f,.318f,1.038f,.671f,.072f,iron,wood);
  shelf.text(i?"SOUL":"JAZZ",0,1.344f,.267f,.144f,cream,1.459f);
 }
}
static void cafeDetails(F f,float r){
 F a=f.sub(0,0,10.004f);
 a.b(0,0,0,2*r-.72f,1.263f,.227f,teal,wood);
 a.b(0,1.211f,-.069f,2*r-.669f,.077f,.261f,brass,metal);
 for(int j=0;j<4;j++){
  F art=a.sub((j-1.5f)*2.411f,1.553f,-.077f);
  print(art,1.904f,1.295f,j*8+4);
 }
 sofa(a.sub(-r+2.141f,0,-.759f,2),3,0x8f5b39);
 table(f.sub(-r+1.897f,0,7.818f),oak);
 table(f.sub(.644f,0,5.282f),walnut);
 table(f.sub(1.314f,0,2.346f),walnut);
 pot(f.sub(-.126f,0,6.873f),.634f,0xb26842,1);
 pot(f.sub(-r+.813f,0,8.654f),.512f,0x9c5934,5);
 F cakes=f.sub(-r+2.078f,0,4.401f,3);
 cakes.b(0,0,0,2.353f,.814f,.841f,teal,wood);
 cakes.b(0,.819f,0,2.338f,.75f,.796f,glass,pane);
 for(int i=0;i<2;i++){
  cakes.b(0,.819f+.351f*i,0,2.258f,.061f,.741f,oak,wood);
  for(int j=-2;j<=2;j++){
   cakes.b(j*.417f,.88f+.351f*i,0,.335f,.16f,.346f,0xc67e43,wood);
   cakes.b(j*.417f,1.04f+.351f*i,0,.335f,.054f,.346f,j%2?cream:walnut,wood);
  }
 }
 cakes.b(0,1.568f,0,2.434f,.069f,.911f,walnut,wood);
}
static void barberDetails(F f){
 F a=f.sub(-1.217f,0,9.715f);
 cabinet(a,5.122f,0x385770,7);
 for(int j=-1;j<=1;j+=2){
  F k=a.sub(.998f*j,.904f,0);
  k.b(0,0,0,.866f,.157f,.607f,porcelain);
  k.b(0,.157f,.024f,.646f,.009f,.459f,steel,metal);
  k.b(0,.157f,.224f,.049f,.314f,.052f,iron,metal);
  k.b(0,.412f,.097f,.061f,.054f,.286f,iron,metal);
  k.b(0,.66f,.366f,1.68f,1.105f,.106f,walnut,wood);
  k.b(0,.736f,.316f,1.527f,.944f,.126f,0xbacacb,metal);
  seat(k.sub(0,-.904f,-1.118f),ox);
  for(int i=0;i<4;i++)k.b(j*.719f,.13f*i,-.09f,.41f,.119f,.262f,porcelain,wood);
 }
 a.text("LEN BARBERS",0,2.811f,.419f,.29f,brass,1.244f);
 F c=f.sub(.711f,0,4.16f);
 c.b(0,0,0,.566f,.391f,1.45f,walnut,wood);
 c.b(0,.39f,0,.784f,.078f,1.609f,oak,wood);
 for(int i=0;i<3;i++){
  c.b((i-1)*.112f,.469f,(i-1)*.415f,.267f,.047f,.336f,accent(i*33),wood);
  c.b((i-1)*.112f,.519f,(i-1)*.415f,.191f,.006f,.166f,chalk);
 }
 carpet(f.sub(-1.23f,0,4.284f),1.981f,6.869f,0x334754);
 board(f.sub(3.416f,1.576f,5.996f,1),"CUTS",1.814f,navy,cream);
}
static void flowerDetails(F f){
 F table=f.sub(-1.517f,0,4.866f);
 cabinet(table,2.177f,0x679279,4);
 for(int j=0;j<5;j++){
  pot(table.sub((j-2)*.415f,.904f,0),.339f,tint(0xad7650,7*j),2*j+1);
  pot(table.sub((j-2)*.416f,0,-.564f),.311f,0xb17b58,j+8);
 }
 f.b(0,1.521f,10.048f,8.781f,.119f,.361f,oak,wood);
 for(int j=-4;j<=4;j++)pot(f.sub(j*.964f,1.639f,9.925f),.33f,0xb97557,21+j);
 f.text("IRIS",-.085f,2.618f,10.121f,.434f,cream,1.571f);
 for(int i=0;i<3;i++){
  F a=f.sub(-1.698f+i*1.533f,0,2.877f);
  a.b(0,2.635f,0,.025f,.935f,.026f,iron,metal);
  pot(a.sub(0,2.297f,0),.411f,teal,i+3);
 }
}
static void stocked(F f,Use t){
 if(t==Market){
  f.b(-.352f,2.484f,9.963f,7.871f,.558f,.256f,navy,wood);
  f.text("EVERYDAY",-.352f,2.609f,9.816f,.288f,cream,1.351f);
  for(int i=0;i<2;i++){
   F a=f.sub(i?-2.913f:2.171f,0,3.798f);
   a.b(0,2.265f,0,1.851f,.467f,.073f,red,wood);
   for(int j=-1;j<=1;j+=2)a.b(j*.707f,2.725f,0,.033f,.855f,.034f,steel,metal);
   a.text(i?"FOOD":"MILK",0,2.388f,-.055f,.223f,cream,1.112f);
  }
  F fruit=f.sub(-.071f,0,7.414f);
  cabinet(fruit,2.041f,teal,4);
  for(int i=0;i<21;i++)fruit.b((i%7-3)*.236f,.904f,(i/7-1)*.19f,.2f,.187f,.182f,i%4?0x9ab54c:0xce6135,wood);
 }else{
  F a=f.sub(-.73f,0,2.657f);
  a.b(0,0,0,.917f,.863f,.674f,porcelain);
  a.b(0,.851f,0,.944f,.124f,.746f,teal,wood);
  for(int i=-2;i<=2;i++)a.b(i*.158f,.975f,0,.121f,.277f,.166f,accent(i+9),wood);
  f.b(0,2.427f,10.073f,7.515f,.489f,.156f,teal,wood);
  f.text("PRESCRIPTIONS",0,2.547f,9.978f,.25f,cream,1.126f);
 }
}
static void offices(F f,float r,int level){
 if(!level){
  f.b(0,1.783f,10.072f,6.789f,1.149f,.138f,navy,wood);
  f.text("HART AND CO",0,2.168f,9.984f,.41f,brass,1.309f);
  carpet(f.sub(-.553f,0,3.477f),2.273f,2.286f,0x58687a);
 }
 F a=f.sub(r-2.146f,0,9.624f);
 a.b(0,0,0,.651f,.983f,.641f,porcelain);
 a.b(0,.572f,-.334f,.417f,.27f,.078f,steel,metal);
 a.b(0,.983f,0,.447f,.598f,.447f,0x648db7,pane);
 a.b(0,1.583f,0,.323f,.092f,.323f,0x316398,wood);
 pot(f.sub(r-1.291f,0,9.574f),.648f,slate,4);
}
static void shopDetails(F f,Use t,int level,float r){
 if(t==Office)offices(f,r,level);
 if(level)return;
 switch(t){
  case Cinema:lobby(f,r);break;
  case Records:vinyl(f);break;
  case Cafe:cafeDetails(f,r);break;
  case Barber:barberDetails(f);break;
  case Florist:flowerDetails(f);break;
  case Market:case Chemist:stocked(f,t);break;
  case Pub:
   board(f.sub(r-2.034f,1.323f,10.015f),"TONIGHT",2.071f,teal,cream);
   pot(f.sub(r-1.188f,0,9.528f),.67f,oak,1);
   break;
  case Library:
   f.b(.018f,2.35f,10.044f,6.981f,.671f,.168f,walnut,wood);
   f.text("BELL LIBRARY",0,2.49f,9.936f,.342f,brass,1.331f);
   pot(f.sub(r-1.003f,0,9.51f),.713f,0xb35e36,4);
   break;
  case Bakery:{
   F hot=f.sub(-1.45f,0,4.62f);
   hot.text("GREGGS",0,.231f,0,.234f,cream,1.15f);
   for(int j=0;j<4;j++)hot.b(-.927f+.138f*(j%2),.234f+.131f*(j/2),0,.112f,.113f,.057f,0xf8b137,lit);
   F rack=f.sub(-2.436f,0,2.304f);
   provisions(rack,61,false,8,2);
   rack.b(0,1.054f,.19f,1.619f,.413f,.047f,navy,wood);
   rack.text("SNACKS",0,1.173f,.149f,.196f,cream,1.223f);
   board(f.sub(-r+.39f,1.923f,5.81f,3),"SOUP",1.802f,navy,cream);
   break;
  }
  default:break;
 }
}
