// Normal cuttable rows, in the shell's local right / up / inward frame.
// Append only after the existing plots. No changes to aircraft IDs, service
// routes, terrain, source furniture or the historical order of landmark rows.
// Passenger flow references: Gatwick's Checking In and Airport Maps guides,
// Liverpool John Lennon Airport's terminal map and Assisted Travel Guide.
namespace AirportRooms {
constexpr U yellow=0xffd33f, night=0x101f31, frost=0xeaf4f2, sea=0x007979,
 plum=0x542353, blue=0x005c92, aqua=0x56d9cc, copper=0xba683e;

// The underside of each suspended unit stays above the walking envelope.
// A second face gives the reverse journey its own instructions.
static void header(F a,float roof,const char* front,const char* back,float w,U c=yellow){
 FurnitureTag tag(a.group);
 float y=roof>6?3.46f:mn(2.76f,roof-.952f);
 a.b(0,y,0,w,.779f,.165f,c,metal);
 for(int j=-1;j<=1;j+=2){
  a.b(j*w*.39f,y+.779f,0,.049f,roof-y-.779f,.049f,steel,metal);
  F face=a.sub(0,y,0,j>0?0:2);
  const char* line=j>0?front:back;
  U type=c==yellow?night:frost;
  float h=mn(.405f,(w-.89f)*1.27f/strlen(line));
  face.text(line,.315f,(.779f-h)*.5f,-.097f,h,type,.84f);
  // Straight-ahead arrow on the left, black edge stripe below the legend.
  float x=.426f-w*.5f;
  face.b(x,.154f,-.09f,.069f,.448f,.024f,type,metal);
  for(int i=1;i<=3;i++)for(int k=-1;k<=1;k+=2)
   face.b(x+k*i*.05f,.546f-i*.047f,-.09f,.064f,.071f,.024f,type,metal);
  face.b(0,.025f,-.089f,w-.05f,.038f,.022f,night,metal);
 }
}
static void flights(F a,float roof,bool regional,U colour){
 FurnitureTag tag(a.group);
 float y=roof>6?2.57f:2.31f;
 for(int j=-1;j<=1;j+=2)
  a.b(2.48f*j,y+1.992f,0,.064f,roof-y-1.992f,.071f,steel,metal);
 F b=a.sub(0,y,0);
 b.b(0,0,0,6.4f,1.992f,.18f,night,metal);
 b.b(0,1.51f,-.095f,6.31f,.431f,.025f,colour,metal);
 b.text("DEPARTURES",-1.762f,1.599f,-.123f,.255f,frost,1);
 b.text("GATE",.901f,1.621f,-.123f,.185f,frost);
 b.text("STATUS",2.221f,1.621f,-.123f,.185f,frost);
 constexpr const char* times[]={"1105","1121","1137","1148"};
 constexpr const char* local[]={"DUBLIN","PARIS","MADRID","ROME"};
 constexpr const char* longHaul[]={"LISBON","TENERIFE","ATHENS","TORONTO"};
 constexpr const char* state[]={"BOARDING","GO TO GATE","ON TIME","WAIT"};
 for(int i=0;i<4;i++){
  float h=1.188f-i*.36f;
  if(i%2)b.b(0,h-.061f,-.097f,6.31f,.332f,.025f,0x1e384a,metal);
  b.text(times[i],-2.594f,h,-.124f,.206f,yellow,.99f);
  b.text(regional?local[i]:longHaul[i],-.977f,h,-.124f,.206f,frost,1.02f);
  char gate[]={char('1'+i),0};
  b.text(gate,.901f,h,-.124f,.206f,yellow,1.01f);
  b.text(state[i],2.221f,h+.018f,-.124f,.17f,i==0?aqua:i==1?yellow:frost,.96f);
 }
 b.b(0,.02f,-.096f,6.31f,.021f,.017f,steel,metal);
}
// Full-height bag tag printer, recessed document reader and projecting stub.
static void kiosk(F a,U c,const char* label="BAGS"){
 FurnitureTag tag(a.group);
 a.b(0,0,0,.699f,.075f,.604f,iron,metal);
 a.b(0,.075f,.034f,.497f,1.222f,.418f,frost,metal);
 a.b(0,.16f,-.18f,.484f,.324f,.026f,c,metal);
 a.b(0,.667f,-.187f,.399f,.164f,.052f,night,metal);
 a.b(0,.677f,-.246f,.353f,.027f,.172f,steel,metal);
 a.b(-.06f,.731f,-.272f,.192f,.012f,.152f,cream,wood);
 a.b(-.06f,.737f,-.327f,.191f,.013f,.026f,c,lit);
 a.b(0,.93f,-.085f,.602f,.055f,.522f,steel,metal);
 a.b(0,.985f,-.231f,.316f,.022f,.18f,ink,metal);
 a.b(0,1.007f,-.231f,.258f,.009f,.145f,aqua,lit);
 a.b(0,1.093f,-.057f,.623f,.499f,.284f,night,metal);
 a.b(0,1.135f,-.204f,.547f,.416f,.02f,c,lit);
 a.text(label,0,1.39f,-.226f,.093f,frost,1);
 for(int i=-1;i<=1;i+=2)
  a.b(i*.125f,1.201f,-.22f,.203f,.104f,.022f,i<0?yellow:frost,lit);
 a.b(0,1.592f,-.057f,.597f,.028f,.242f,aqua,lit);
}
static void line(F f,int n,U c){
 FurnitureTag tag(f.group);
 for(int i=0;i<=n;i++){
  float z=1.605f*i;
  f.b(0,0,z,.305f,.049f,.305f,iron,metal);
  f.b(0,.049f,z,.065f,.861f,.065f,steel,metal);
  f.b(0,.91f,z,.116f,.145f,.116f,ink,metal);
  if(i)f.b(0,.934f,z-.8025f,.028f,.079f,1.546f,c,wood);
 }
}
static void cart(F f,U colour,bool full){
 FurnitureTag tag(f.group);
 for(int j=-1;j<=1;j+=2){
  for(int i=-1;i<=1;i+=2)f.b(.238f*j,0,.333f*i,.075f,.141f,.14f,iron,metal);
  f.b(.24f*j,.14f,0,.054f,.067f,.96f,steel,metal);
  f.b(.24f*j,.207f,-.401f,.046f,.798f,.047f,steel,metal);
  f.b(.24f*j,.207f,.45f,.047f,.118f,.047f,steel,metal);
 }
 for(int i=0;i<5;i++)f.b(0,.157f,.175f*i-.332f,.48f,.046f,.042f,steel,metal);
 f.b(0,.995f,-.401f,.619f,.054f,.061f,colour,metal);
 f.b(0,.565f,-.401f,.491f,.231f,.051f,colour,metal);
 f.b(0,.299f,.45f,.52f,.05f,.046f,steel,metal);
 if(full){
  f.b(0,.207f,0,.524f,.293f,.686f,plum,wood);
  f.b(.142f,.203f,0,.054f,.303f,.692f,yellow,wood);
  f.b(0,.5f,.045f,.492f,.222f,.55f,navy,wood);
  f.b(0,.572f,.337f,.17f,.062f,.038f,iron,metal);
 }
}
// Island with a lowered approach, open knees, removable terminals and leaflets.
static void information(F f,U c){
 FurnitureTag tag(f.group);
 f.b(-.558f,0,0,2.161f,1.01f,.786f,c,wood);
 f.b(-.558f,1.01f,0,2.244f,.078f,.89f,oak,wood);
 f.b(1.611f,0,0,.077f,.717f,.751f,c,wood);
 f.b(1.088f,.716f,0,1.198f,.072f,.886f,oak,wood);
 f.text("HELP",-.558f,.396f,-.407f,.262f,frost,1.15f);
 monitor(f.sub(-.35f,1.088f,.062f,2),.565f,8);
 for(int i=0;i<4;i++){
  f.b(-1.298f+.116f*i,1.088f,-.17f,.104f,.172f,.054f,i%2?yellow:frost,wood);
  f.b(-1.298f+.116f*i,1.201f,-.201f,.102f,.028f,.016f,c,wood);
 }
 f.b(1.259f,.788f,0,.278f,.015f,.204f,porcelain,wood);
 seat(f.sub(-.4f,0,.901f,2),c);
}
static void charge(F f,U c){
 FurnitureTag tag(f.group);
 f.b(0,0,0,.483f,.093f,.473f,slate,metal);
 f.b(0,.093f,0,.31f,1.095f,.281f,c,metal);
 f.b(0,.748f,-.036f,.624f,.059f,.524f,oak,wood);
 f.b(0,1.188f,0,.335f,.03f,.306f,aqua,lit);
 for(int j=0;j<2;j++){
  F b=f.sub(0,0,0,2*j);
  b.b(0,.878f,-.146f,.26f,.159f,.032f,frost,metal);
  for(int i=-1;i<=1;i+=2)b.b(i*.059f,.933f,-.167f,.071f,.031f,.017f,ink,metal);
 }
 f.b(0,.807f,-.166f,.093f,.013f,.168f,ink,metal);
 f.b(0,.82f,-.166f,.079f,.007f,.136f,glass,lit);
}
static void boarding(F f,int gate,U c){
 FurnitureTag tag(f.group);
 f.b(0,0,0,1.762f,.983f,.639f,c,metal);
 f.b(0,.983f,0,1.854f,.084f,.738f,porcelain,metal);
 f.b(-.719f,1.067f,.279f,.066f,1.251f,.066f,steel,metal);
 f.b(-.719f,2.318f,.279f,1.219f,.796f,.133f,night,metal);
 char code[]={char('1'+gate),0};
 f.text(code,-.719f,2.429f,.198f,.572f,yellow,1.13f);
 f.text("GATE",0,.409f,-.335f,.193f,frost,1.14f);
 monitor(f.sub(-.206f,1.067f,0,2),.492f,gate);
 f.b(.534f,1.067f,-.16f,.361f,.114f,.308f,ink,metal);
 f.b(.534f,1.181f,-.16f,.302f,.013f,.228f,aqua,lit);
 f.b(.534f,1.194f,-.179f,.171f,.008f,.089f,cream,wood);
}

// Rubber slats return around two stepped end caps. This short regional
// reclaim island is separate from the two animated Gatwick belts.
static void reclaim(F f){
 FurnitureTag tag(f.group);
 f.b(0,0,0,8.47f,.386f,2.661f,slate,metal);
 f.b(0,.386f,0,8.511f,.109f,2.705f,steel,metal);
 f.b(0,.495f,0,8.33f,.196f,.789f,steel,metal);
 for(int j=-1;j<=1;j+=2){
  for(int i=-20;i<=20;i++)
   f.b(i*.206f,.495f,j*.847f,.196f,.066f,.904f,i%3?iron:night,metal);
  for(int i=0;i<5;i++){
   float x=j*(4.36f+i*.196f),d=2.47f-i*i*.098f;
   f.b(x,0,0,.196f,.495f,d,steel,metal);
   f.b(x,.495f,0,.184f,.066f,d-.088f,ink,metal);
  }
  for(int i=0;i<3;i++){
   F b=f.sub(j*(i*2.98f-2.29f),.561f,j*.854f,j==1?2:0);
   b.b(0,0,0,.767f,.316f,.477f,accent(i*4+j+13),wood);
   b.b(.154f,0,0,.065f,.323f,.488f,i==2?red:yellow,wood);
   b.b(-.1f,.151f,-.264f,.212f,.048f,.061f,ink,metal);
   b.b(-.18f,.073f,-.288f,.078f,.159f,.018f,cream,wood);
  }
  f.b(j*1.648f,.691f,0,.094f,1.185f,.086f,steel,metal);
  Marks::panel(f.sub(0,1.876f,j*.063f,j>0?2:0),"RECLAIM 1",3.674f,.655f,navy);
 }
}
// Espresso kiosk with a stepped hardwood fascia, portafilters, cups, chilled
// sandwiches, pastry trays, menu and a clear staff opening at either end.
static void espressoBar(F f,U c){
 FurnitureTag tag(f.group);
 f.b(0,0,0,5.81f,.947f,.861f,c,wood);
 f.b(0,.947f,0,5.97f,.079f,.972f,oak,wood);
 for(int i=-22;i<=22;i++)f.b(i*.128f,.093f,-.447f,.044f,.76f,.041f,walnut,wood);
 f.b(0,.188f,-.488f,2.234f,.533f,.061f,c,wood);
 f.text("COFFEE",0,.331f,-.531f,.238f,cream,1.23f);
 f.b(-1.816f,1.026f,.065f,1.462f,.071f,.596f,steel,metal);
 f.b(-1.816f,1.097f,.227f,1.462f,.421f,.271f,iron,metal);
 f.b(-1.816f,1.436f,.057f,1.493f,.226f,.638f,copper,metal);
 for(int i=0;i<3;i++){
  float x=-2.215f+.404f*i;
  f.b(x,1.363f,-.107f,.117f,.075f,.093f,ink,metal);
  f.b(x,1.364f,-.244f,.044f,.054f,.264f,iron,metal);
  f.b(x,1.518f,-.27f,.081f,.081f,.02f,aqua,lit);
  mug(f.sub(x,1.097f,-.107f),porcelain);
  for(int j=0;j<=i;j++)f.b(x,1.662f+j*.072f,.087f,.101f,.071f,.101f,cream);
 }
 monitor(f.sub(-.252f,1.026f,.129f,2),.479f,2);
 f.b(-.204f,1.026f,-.281f,.183f,.064f,.241f,iron,metal);
 f.b(-.204f,1.09f,-.281f,.149f,.01f,.115f,aqua,lit);
 for(int k=0;k<3;k++){
  float y=1.026f+k*.263f;
  f.b(1.634f,y,-.051f,2.126f,.032f,.682f,steel,metal);
  if(k==2)break;
  for(int i=0;i<7;i++){
   float x=.761f+.288f*i;
   f.b(x,y+.032f,-.07f,.246f,.057f,.391f,k?0xd6964a:0xe9cf92,wood);
   f.b(x,y+.089f,-.07f,.234f,.038f,.386f,k?walnut:i%2?0x749343:ox,wood);
   f.b(x,y+.127f,-.07f,.242f,.051f,.392f,k?0xe3ae59:cream,wood);
   f.b(x,y-.005f,-.403f,.126f,.058f,.019f,cream,wood);
  }
 }
 f.b(1.634f,1.055f,-.371f,2.121f,.502f,.021f,glass,pane);
 for(int j=-1;j<=1;j+=2){
  f.b(1.634f+j*1.04f,1.055f,-.05f,.037f,.5f,.641f,iron,metal);
  f.b(j*2.808f,1.026f,.32f,.088f,1.756f,.094f,oak,wood);
  f.b(j*2.727f,0,1.89f,.116f,2.782f,.118f,walnut,wood);
  F menu=f.sub(j*1.382f,1.23f,1.874f);
  menu.b(0,0,0,2.63f,1.457f,.119f,night,wood);
  menu.text(j<0?"LATTE  3 20":"BUN  2 60",0,.925f,-.073f,.183f,cream,1.14f);
  menu.text(j<0?"TEA  2 40":"TOAST  3 10",0,.409f,-.073f,.183f,cream,1.14f);
  // The physical stroke font has no punctuation.
  menu.b(j<0?.536f:.358f,.925f,-.073f,.031f,.031f,.032f,cream,lit);
  menu.b(j<0?.358f:.536f,.409f,-.073f,.031f,.031f,.032f,cream,lit);
 }
 f.b(0,2.782f,.988f,6.01f,.159f,2.412f,c,wood);
 for(int i=-1;i<=1;i++)mount(f.sub(i*1.85f,0,.151f),2.782f,cream);
 Marks::panel(f.sub(0,2.941f,-.096f),"COFFEE AND BAKES",5.951f,.586f,c);
}
// Travel essentials. A slatted back, stocked wall bays and end caps with
// separate stock colours for reading material, cosmetics and bottled drinks.
static void shop(F f,U c,int seed){
 FurnitureTag tag(f.group);
 for(int k=-1;k<=1;k++){
  F a=f.sub(k*2.02f,0,0);
  a.b(0,0,.28f,2.02f,2.23f,.107f,c,wood);
  for(int j=-1;j<=1;j+=2)a.b(.984f*j,0,0,.051f,2.261f,.58f,oak,wood);
  for(int i=0;i<5;i++){
   float y=.172f+i*.412f;
   a.b(0,y,0,1.954f,.043f,.654f,porcelain,metal);
   a.b(0,y-.003f,-.337f,1.954f,.054f,.025f,night,metal);
   for(int p=-3;p<=3;p++){
    float x=p*.264f,h=.196f+.036f*((p+seed+4)%3);
    U cover=accent(seed+i*7+p+5);
    if(!k){
     a.b(x,y+.043f,-.087f,.153f,.223f,.163f,i%2?sea:blue,wood);
     a.b(x,y+.266f,-.087f,.089f,.056f,.092f,steel,metal);
    }else{
     a.b(x,y+.043f,-.087f,.214f,h,.137f,k<0?cover:i%2?cream:ink,wood);
     a.b(x,y+.056f,-.164f,.175f,.084f,.024f,k<0?frost:cover,wood);
    }
    if(p%2==0)a.b(x,y+.004f,-.355f,.142f,.035f,.012f,yellow,wood);
   }
  }
  Marks::panel(a.sub(0,2.23f,0),k==0?"DRINKS":k<0?"READS":"TRAVEL",2.017f,.361f,c);
 }
}
static void workshop(F f,int n){
 FurnitureTag tag(f.group);
 U c=n%2?0xa4352f:blue;
 f.b(0,.09f,0,3.648f,.822f,.749f,c,metal);
 f.b(0,.912f,0,3.776f,.092f,.821f,oak,wood);
 f.b(0,1.004f,.341f,3.648f,1.103f,.083f,slate,metal);
 for(int i=-1;i<=1;i++){
  float x=i*1.183f;
  f.b(x,0,0,.927f,.09f,.676f,iron,metal);
  for(int k=0;k<4;k++){
   f.b(x,.126f+k*.193f,-.384f,1.139f,.178f,.04f,c,metal);
   f.b(x,.246f+k*.193f,-.415f,.791f,.03f,.052f,steel,metal);
  }
 }
 for(int i=0;i<9;i++){
  float x=-1.544f+i*.184f,h=.199f+.03f*i;
  f.b(x,1.81f-h,.272f,.036f,h,.059f,steel,metal);
  f.b(x,1.81f,.262f,.084f,.084f,.064f,steel,metal);
  f.b(x,1.781f-h,.24f,.061f,.11f,.081f,yellow,wood);
 }
 for(int i=0;i<4;i++){
  f.b(.437f+i*.301f,1.004f,0,.242f,.303f,.253f,accent(n+i),metal);
  f.b(.437f+i*.301f,1.307f,0,.104f,.063f,.111f,ink,metal);
 }
 mount(f.sub(0,0,.133f),2.107f,frost);
 f.b(0,2.107f,.316f,3.713f,.143f,.914f,iron,metal);
 for(int i=-1;i<=1;i+=2){
  F b=f.sub(3.267f*i,0,0);
  for(int j=-1;j<=1;j+=2)b.b(0,0,.384f*j,2.049f,.118f,.178f,oak,wood);
  for(int j=0;j<7;j++)b.b(.295f*(j-3),.118f,0,.238f,.043f,1.113f,oak,wood);
  for(int j=0;j<2+(n+i)%2;j++){
   b.b(0,.161f+j*.452f,0,1.906f,.449f,1.024f,tint(stone,j*9),wood);
   for(int k=-1;k<=1;k+=2)b.b(k*.57f,.161f+j*.452f,0,.05f,.452f,1.039f,sea,metal);
   b.b(0,.247f+j*.452f,-.519f,.281f,.18f,.027f,cream,wood);
  }
 }
}

// Paired boarding pass pedestals. A clear central lane also accommodates
// luggage. A yellow chevron and a glass fin delimit each outer edge.
static void passage(F f,U c){
 for(int j=-1;j<=1;j+=2){
  F a=f.sub(j*1.577f,0,0);
  FurnitureTag tag(a.group);
  a.b(0,0,0,.377f,.971f,1.504f,steel,metal);
  a.b(0,.971f,0,.415f,.087f,1.552f,night,metal);
  a.b(0,1.058f,-.498f,.264f,.034f,.362f,aqua,lit);
  a.b(0,.105f,-.762f,.309f,.772f,.04f,c,metal);
  for(int i=-2;i<=2;i++)a.b(.048f*i,.63f-.046f*ab(float(i)),-.79f,.053f,.078f,.026f,yellow,lit);
  a.b(j*.227f,.328f,0,.063f,1.197f,1.11f,glass,pane);
  a.b(j*.227f,1.525f,0,.069f,.047f,1.122f,steel,metal);
 }
}
static void kingshaven(){
 // Read both registered frames after city() so a plot move or rotation
 // carries its entire fit-out. The landmark has a raised deck, the east
 // terminal begins at its own shopfront setback.
 F a=Haven::sample[43].f.sub(0,.088f,39);
 header(a.sub(0,0,-10.723f),7.807f,"DEPARTURES","WAY OUT",5.92f);
 header(a,7.807f,"GATES 1 TO 4","CHECK IN",5.92f);
 passage(a.sub(0,0,3.612f),navy);
 flights(a.sub(-16.8f,0,-10.723f),7.807f,true,blue);
 header(a.sub(16.8f,0,-10.723f),7.807f,"BAG DROP","WAY OUT",5.42f,navy);
 // Keep both side doors and the axial entrance to apron route open.
 for(int j=-1;j<=1;j+=2){
  for(int i=0;i<3;i++)kiosk(a.sub(j*(4.75f+i*1.525f),0,-12.74f),blue);
  for(int i=0;i<4;i++){
   float x=j*(4.9f+i*6.58f);
   line(a.sub(x-1.76f,0,-9.91f),2,blue);
   charge(a.sub(x-2.397f,0,7.77f),navy);
  }
  cart(a.sub(28.47f*j,0,-12.08f,1),blue,j<0);
  cart(a.sub(28.47f*j,0,-13.07f,1),blue,false);
  pot(a.sub(3.635f*j,0,-15.436f),.703f,slate,j+9);
  // Narrow acoustical baffles and suspended light strips under the arches.
  for(int k=0;k<3;k++){
   F p=a.sub(j*(5.31f+k*10.321f),0,0);
   for(int i=-1;i<=1;i++){
    p.b(i*.318f,7.522f,0,.114f,.291f,29.65f,oak,wood);
    for(int s=-1;s<=1;s+=2)
     p.b(i*.318f,7.481f,s*6.355f,.085f,.042f,9.423f,cream,lamp);
   }
  }
 }
 information(a.sub(-26.35f,0,-13.231f,2),sea);
 Marks::seats(a.sub(-14.804f,0,-14.645f,2),5,sea);
 charge(a.sub(-12.791f,0,-14.645f),sea);
 Marks::panel(a.sub(-14.804f,1.159f,-15.094f,2),"ASSISTANCE",3.782f,.515f,sea);
 for(int j=-1;j<=1;j+=2)a.b(-14.804f+1.424f*j,0,-15.094f,.052f,1.159f,.051f,steel,metal);
 shop(a.sub(20.41f,0,-15.901f,2),navy,14);
 // The west pier handles arrivals, the east pier has boarding and coffee.
 reclaim(a.sub(-17.958f,0,12.779f));
 for(int i=0;i<3;i++)cart(a.sub(-26.91f+i*.859f,0,13.652f,2),navy,i==0);
 for(int i=0;i<4;i++){
  F gate=a.sub(5.074f+6.568f*i,0,12.491f);
  boarding(gate,i,blue);line(gate.sub(1.467f,0,-1.929f),1,navy);
 }
 espressoBar(a.sub(21.017f,0,4.031f,2),0x623d31);
 for(int i=0;i<2;i++)table(a.sub(26.682f+i*1.834f,0,4.132f),oak,1);
 header(a.sub(-17.63f,0,0),7.807f,"RECLAIM","ARRIVALS",4.95f,navy);
 for(int j=-1;j<=1;j+=2){
  F hangar=Haven::sample[43].f.sub(j*63,.088f,42,2);
  workshop(hangar.sub(j*8.074f,0,12.982f),4+j);
  workshop(hangar.sub(-j*13.02f,0,1.03f,j>0?3:1),8+j);
 }
 auto& east=Haven::sample[38];
 F e=east.f.sub(0,0,MerseyKit::plot(MerseyKit::Terminal,east.owner,true).setback());
 header(e.sub(0,0,3.898f),5.11f,"BAG DROP","WAY OUT",4.012f,navy);
 kiosk(e.sub(2.096f,0,1.35f),blue);
 charge(e.sub(2.785f,0,6.97f),blue);
 cart(e.sub(5.312f,0,8.946f),blue,true);
 cart(e.sub(4.378f,0,8.946f),blue,false);
 pot(e.sub(-5.55f,0,9.58f),.627f,slate,14);
}

// Existing London halls are 140 x 51 m with 5 m storeys. Local +Z is
// north, the flight of stairs runs east along +11, and floor plates have a
// stair opening between +8.8 and +13.2. Keep new fixtures off that entire slot.
static void londonHall(F a,bool east){
 U c=east?plum:blue;
 header(a.sub(0,0,-19.55f),4.56f,"CHECK IN","WAY OUT",6.63f);
 header(a.sub(0,0,4.643f),4.56f,"DEPARTURES","ARRIVALS",5.61f);
 passage(a.sub(0,0,-.107f),c);
 for(int j=-1;j<=1;j+=2){
  float x=j*20.f;
  flights(a.sub(x,0,-6.371f),4.56f,!east,c);
  header(a.sub(j*40.f,0,-19.55f),4.56f,j<0?"BAG DROP":"CHECK IN","WAY OUT",5.79f);
  F zone=a.sub(x,0,-15.362f);
  header(zone,4.56f,j<0?"ZONE A":"ZONE B","WAY OUT",4.78f,c);
  for(int i=-1;i<=1;i+=2){
   F p=zone.sub(3.518f*i,0,0);
   FurnitureTag tag(p.group);
   p.b(0,0,0,.847f,.082f,.562f,night,metal);
   p.b(0,.082f,0,.686f,2.293f,.291f,c,metal);
   p.b(0,1.436f,-.151f,.688f,.728f,.027f,yellow,metal);
   p.text(j<0?"A":"B",0,1.569f,-.177f,.456f,night,1.246f);
   p.text("BAGS",0,1.043f,-.161f,.146f,frost,1.067f);
   p.b(0,.854f,-.154f,.421f,.024f,.028f,frost,metal);
   p.b(0,2.375f,0,.712f,.042f,.317f,frost,lit);
  }
  for(int i=0;i<4;i++){
   kiosk(a.sub(x+(i-1.5f)*1.573f,0,-6.371f),c);
   line(a.sub(x+(i-1.5f)*1.573f,0,-10.683f),2,c);
  }
  for(int i=0;i<3;i++){
   cart(a.sub(j*(12.729f+i*.896f),0,-21.442f,2),c,i==1);
   cart(a.sub(j*(55.393f+i*.876f),0,21.592f),c,i==2);
  }
  for(int i=0;i<3;i++){
   // Furnish the waiting islands between the source check-in banks.
   F seats=a.sub(j*(19.238f+i*20.f),0,18.785f);
   if(i<2){
    Marks::seats(seats,5,c);
    charge(seats.sub(-1.976f,0,0),c);
    Marks::luggage(seats.sub(1.965f,0,-.065f),accent(9+i+j));
   }
   pot(a.sub(j*(16.322f+i*20),0,-22.738f),.731f,slate,i+12);
  }
  information(a.sub(j*5.014f,0,-14.251f),c);
  // Freestanding service totems, framed for each side of the entrance.
  F totem=a.sub(j*5.014f,0,-12.531f);
  totem.b(0,0,0,2.18f,.087f,.57f,slate,metal);
  totem.b(0,.087f,0,1.974f,2.797f,.164f,c,metal);
  totem.text("INFO",0,2.21f,-.095f,.336f,frost,1.22f);
  for(int i=0;i<4;i++)totem.b(0,1.31f+.152f*i,-.093f,1.332f-i*.105f,.069f,.038f,i?frost:yellow,metal);
 }
 header(a.sub(58.48f,0,0,1),4.56f,"RECLAIM","CHECK IN",4.58f,c);
 for(int i=-1;i<=1;i+=2){
  cart(a.sub(57.681f,0,4.771f*i,1),c,i>0);
  cart(a.sub(57.681f,0,5.768f*i,1),c,false);
 }
 // Occupied service spine to the west. Turn the bar around in the other
 // hall and alternate the independent newsstand and assistance positions.
 F west=a.sub(-38.151f,0,0,east?2:0);
 espressoBar(west.sub(2.347f,0,2.829f),east?0x78334a:0x235443);
 for(int i=0;i<3;i++)table(west.sub(1.231f+2.122f*i,0,-3.644f),oak,i%2);
 shop(west.sub(-9.441f,0,-4.052f,2),c,9+east);
 header(a.sub(-8.124f,0,4.933f),4.56f,"STAIRS","CHECK IN",4.586f);
 // Departure lounge. Keep the gate lanes separate from the existing
 // back-to-back seating and leave the east-west centre aisle unobstructed.
 F lounge=Marks::level(a.sub(0,5,0),1);
 flights(lounge.sub(0,0,-5.334f),4.56f,!east,c);
 for(int i=0;i<4;i++){
  constexpr float gates[]={-32,-15,15,32};float x=gates[i];
  F gate=lounge.sub(x,0,-20.784f,2);
  boarding(gate,i,c);
  line(gate.sub(1.675f,0,-2.087f),1,c);
  line(gate.sub(3.476f,0,-2.087f),1,c);
  Marks::luggage(gate.sub(-1.726f,0,.036f),accent(i+3));
 }
 for(int j=-1;j<=1;j+=2){
  header(lounge.sub(j*26.122f,0,-2.371f,2),4.56f,j<0?"GATES 1 2":"GATES 3 4","LOUNGE",5.411f);
  for(int i=0;i<3;i++){
   float x=j*(18.97f+i*20);
   Marks::seats(lounge.sub(x,0,4.53f),5,i==1?sea:c);
   charge(lounge.sub(x+2.048f,0,4.53f),c);
   Marks::luggage(lounge.sub(x-2.068f,0,4.53f),accent(i+10+j));
  }
  shop(lounge.sub(j*33.288f,0,21.858f),c,east?3:7);
  pot(lounge.sub(j*29.332f,0,21.77f),.752f,slate,5);
 }
 information(lounge.sub(east?12.676f:-12.676f,0,3.176f),sea);
 // Top floor dining, quiet work counters and an island newsagent.
 F food=Marks::level(a.sub(0,10,0),2);
 header(food.sub(0,0,4.634f,2),4.56f,"FOOD HALL","STAIRS",5.463f);
 for(int j=-1;j<=1;j+=2){
  float x=31.462f*j;
  if((j>0)==east)espressoBar(food.sub(x,0,3.205f),east?navy:teal);
  else shop(food.sub(x,0,4.318f),c,7);
  for(int i=0;i<4;i++)table(food.sub(x+(i-1.5f)*2.177f,0,-3.054f),oak,i%2);
  for(int i=0;i<3;i++){
   F b=food.sub(j*(12.601f+i*2.45f),0,22.119f);
   desk(b,i+6);
   if(i==1)charge(b.sub(1.125f,0,0),c);
  }
  header(food.sub(j*15.115f,0,19.693f),4.56f,"WORK ZONE","FOOD HALL",4.873f,c);
 }
}

static F origin(float x,float y,float z,int owner){
 return {{x,y,z},1,0,U(owner*100),512}; // room contents on the original owner
}
static void gatwick(){
 londonHall(origin(0,.44f,3800,6),false);
 londonHall(origin(230,.44f,3800,12),true);
 // Service hangars retain the full central apron approach and bay doors.
 for(int i=0;i<6;i++){
  F bay=i==5?origin(-224,.23f,3807,13):origin(304-i*148,.23f,4171,7+i);
  for(int j=-1;j<=1;j+=2){
   workshop(bay.sub(j*24.455f,0,9.468f,j<0?3:1),i+2+j);
   workshop(bay.sub(j*24.455f,0,-9.468f,j<0?3:1),i+6-j);
  }
 }
 // Adjacent lodgings, staff tower, multi-storey parking and transfer hall.
 for(int i=0;i<7;i++){
  F lobby=origin(i<3?117-210*i:327-210*(i-3),.34f,i<3?3720:4260,i+14);
  information(lobby.sub(-14.127f,0,4.194f),i%2?navy:teal);
  for(int k=0;k<2;k++)cart(lobby.sub(-17.193f-k*.96f,0,4.128f),navy,k==0);
  Marks::seats(lobby.sub(14.67f,0,-4.812f,2),4,teal);
  charge(lobby.sub(16.477f,0,-4.812f),teal);
 }
 F tower=origin(333,.44f,3866,5);
 kiosk(tower.sub(4.784f,0,-3.673f,2),blue,"CREW");
 F parking=origin(-107,.22f,3577,317);
 for(int j=-1;j<=1;j+=2){
  F rank=parking.sub(j*54.51f,0,-31,2);
  for(int i=0;i<5;i++)cart(rank.sub(i*.851f,0,0),blue,i==1);
  header(rank.sub(1.702f,0,1.132f),3.5f,"TROLLEYS","CAR PARK",4.511f,navy);
 }
 F transfer=origin(315,.24f,3720,318);
 for(int j=-1;j<=1;j+=2){
  F lane=transfer.sub(j*11.13f,0,12.123f);
  for(int i=-1;i<=1;i++)kiosk(lane.sub(i*1.401f,0,0),sea);
  header(lane,3.52f,"CHECK IN","WAY OUT",4.895f,sea);
  cart(transfer.sub(j*7.74f,0,-5.792f),blue,j<0);
 }
}
}
