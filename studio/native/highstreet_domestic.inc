// Street-level plans express how the house is being used, including hobbies,
// storage and everyday clutter. Heights and openings match the occupied room.
static void heater(F f){
 f.b(0,.159f,0,1.32f,.625f,.094f,porcelain,metal);
 for(int j=0;j<12;j++)f.b((j-5.5f)*.109f,.202f,-.067f,.056f,.54f,.064f,chalk,metal);
 f.b(-.673f,0,0,.028f,.319f,.028f,steel,metal);
}
static void standardLamp(F f,U color){
 f.b(0,0,0,.36f,.059f,.364f,walnut,wood);
 f.b(0,.059f,0,.049f,1.328f,.052f,brass,metal);
 f.b(0,1.364f,0,.372f,.043f,.365f,ember,lamp);
 f.b(0,1.405f,0,.416f,.322f,.403f,color|woven,wood);
}
static void mantel(F a,U c){
 a.b(0,0,0,1.873f,2.92f,.198f,c);
 a.b(0,.092f,-.171f,1.294f,.996f,.196f,ink,metal);
 a.b(0,0,-.284f,1.997f,.098f,.586f,slate);
 for(int side=-1;side<=1;side+=2){
  a.b(side*.708f,.098f,-.216f,.228f,1.082f,.274f,stone);
  a.b(side*.712f,.135f,-.351f,.104f,.916f,.091f,chalk);
  a.b(side*.711f,1.107f,-.257f,.324f,.127f,.307f,chalk);
 }
 a.b(0,1.159f,-.249f,1.906f,.131f,.42f,chalk);
 a.b(0,1.293f,-.157f,.924f,.124f,.238f,walnut,wood);
 a.b(0,1.392f,-.147f,.662f,.482f,.192f,walnut,wood);
 a.b(0,1.438f,-.267f,.385f,.367f,.064f,cream);
 a.b(-.055f,1.585f,-.308f,.171f,.029f,.032f,iron,wood);
 a.b(0,1.581f,-.307f,.035f,.159f,.032f,iron,wood);
 a.b(0,.13f,-.306f,.893f,.125f,.227f,iron,metal);
 for(int j=-3;j<=3;j++)a.b(j*.112f,.254f,-.311f,.128f,.077f+j%2*.034f,.194f,j%2?0xff9037:0xd7662f,lit);
 pot(a.sub(.67f,1.294f,-.218f),.21f,ox,2);
}
static void radio(F a){
 a.b(0,0,0,.638f,.349f,.239f,0x9e6233,wood);
 a.b(0,.071f,-.126f,.55f,.204f,.042f,ink,metal);
 for(int j=0;j<8;j++)a.b(-.207f+j*.039f,.094f,-.151f,.017f,.163f,.031f,brass,metal);
 for(int j=0;j<2;j++)a.b(.173f,.093f+j*.104f,-.168f,.098f,.062f,.036f,chalk);
}
static void terraceSitting(F f,float r,int n){
 living(f,r,n);
 F a=f.sub(-1.35f,0,4.63f);
 mantel(a,0x426a62);
 bookcase(f.sub(-r+.712f,0,4.493f),.701f,n,5);
 standardLamp(f.sub(-r+.691f,0,1.329f),0xc79751);
 F shelf=f.sub(-r+.553f,0,1.978f,3);
 shelf.b(0,2.073f,0,1.94f,.058f,.338f,walnut,wood);
 books(shelf.sub(-.432f,2.131f,.01f),8,.067f,n);
 radio(shelf.sub(.452f,2.131f,.003f));
 f.b(.176f,0,.843f,.671f,.302f,.515f,0xbfa17c|woven,wood);
 f.b(.176f,.303f,.843f,.699f,.052f,.548f,0xa98466,wood);
 mug(f.sub(.173f,.355f,.849f),navy);
}
static void readingRoom(F f,float r,int n){
 // The music room occupies the front of the townhouse. Upright piano,
 // a score, a reading chair, record console, wall of books and photograph.
 F a=f.sub(-r+.729f,0,2.406f,3);
 a.b(0,0,0,1.794f,1.254f,.52f,0x452b24,wood);
 a.b(0,1.25f,0,1.884f,.096f,.604f,walnut,wood);
 a.b(0,.727f,-.284f,1.844f,.111f,.388f,walnut,wood);
 for(int j=-12;j<=12;j++){
  a.b(.065f*j,.837f,-.394f,.061f,.044f,.247f,porcelain);
  if((j+21)%7!=2&&(j+21)%7!=5)a.b(.065f*j+.033f,.881f,-.356f,.031f,.044f,.169f,ink,wood);
 }
 for(int j=-1;j<=1;j+=2){
  F k=a.sub(j*.136f,.929f,-.291f);
  k.b(0,0,0,.261f,.331f,.026f,cream);
  for(int i=0;i<6;i++)k.b(0,.059f+.038f*i,-.018f,.197f,.009f,.015f,ink,wood);
 }
 seat(a.sub(0,0,-.903f),walnut,false);
 print(a.sub(-.102f,1.56f,.268f),1.699f,.947f,6);
 carpet(f.sub(-.577f,0,2.769f),2.326f,2.736f,0x7c2e30);
 sofa(f.sub(1.147f,0,2.46f,3),1,0x3e6557);
 standardLamp(f.sub(1.482f,0,3.456f),0xd1a854);
 bookcase(f.sub(-r+1.448f,0,4.453f),2.073f,n+4,6);
 bookcase(f.sub(-r+3.341f,0,4.453f),1.702f,n+5,6);
 F t=f.sub(-.558f,0,.816f,2);
 cabinet(t,1.521f,walnut,3);
 radio(t.sub(0,.904f,0));
 pot(t.sub(.54f,.904f,.02f),.261f,teal,5);
}
static void family(F f,float r,int n){
 sofa(f.sub(-1.137f,0,1.134f),3,0x577883);
 carpet(f.sub(-1.16f,0,3.771f),3.49f,2.775f,0xb29560);
 F a=f.sub(-r+.598f,0,3.153f,3);
 bookcase(a.sub(-.305f,0,0),2.577f,n,2);
 for(int j=-1;j<=1;j+=2)print(a.sub(j*.694f,1.233f,.148f),1.091f,1.107f,n+j*7);
 pot(f.sub(-r+.744f,0,1.004f),.639f,teal,3);
 F rug=f.sub(-1.56f,.024f,3.592f);
 // Wooden train track, engine, carriages and a half-built block tower.
 for(int j=-1;j<=1;j+=2){
  rug.b(0,0,j*.671f,1.794f,.032f,.081f,oak,wood);
  rug.b(j*.88f,0,0,.093f,.032f,1.353f,oak,wood);
 }
 for(int i=0;i<4;i++){
  F t=rug.sub(-.639f+i*.374f,.033f,-.67f);
  t.b(0,.043f,0,.306f,.143f,.154f,accent(i*8+11),wood);
  for(int j=-1;j<=1;j+=2)t.b(j*.091f,0,0,.073f,.084f,.192f,ink,wood);
  if(i==0)t.b(.013f,.186f,0,.128f,.095f,.133f,red,wood);
 }
 for(int j=0;j<9;j++)rug.b(.344f+.235f*(j%2),.131f*(j/2),.024f,.189f,.131f,.192f,accent(n+j),wood);
 F t=f.sub(r-2.008f,0,3.805f,1);
 t.b(0,0,0,1.775f,.489f,.431f,walnut,wood);
 t.b(0,.495f,0,.51f,.138f,.249f,ink,metal);
 t.b(0,.631f,0,1.381f,.751f,.091f,ink,wood);
 t.b(0,.663f,-.056f,1.331f,.689f,.022f,glass,23);
}
static void dinner(F f,float r,int n){
 carpet(f.sub(-.827f,0,2.967f),3.689f,2.676f,0x425b5e);
 F a=f.sub(-.827f,.025f,2.967f);
 a.b(0,.738f,0,2.883f,.091f,1.119f,walnut,wood);
 a.b(0,.829f,0,2.88f,.012f,.319f,0xc7925e,wood);
 for(int i=-1;i<=1;i+=2){
  for(int j=-1;j<=1;j+=2)a.b(i*1.215f,0,j*.45f,.11f,.748f,.116f,walnut,wood);
  for(int k=-1;k<=1;k++){
   seat(a.sub(k*.873f,0,i*.836f,i<0?0:2),0x7e9391);
   F t=a.sub(k*.873f,.829f,i*.356f);
   t.b(0,0,0,.432f,.012f,.312f,0x618181,wood);
   t.b(0,.012f,0,.225f,.024f,.221f,chalk);
   t.b(0,.037f,0,.183f,.009f,.176f,stone);
   for(int j=-1;j<=1;j+=2)t.b(.169f*j,.013f,0,.025f,.011f,.224f,steel,metal);
   t.b(.227f,0,-.09f,.067f,.178f,.072f,glass,pane);
  }
 }
 pot(a.sub(0,.841f,0),.321f,cream,n|1);
 F b=f.sub(-r+.737f,0,2.961f,3);
 cabinet(b,3.172f,0x485350,6);
 for(int i=-1;i<=1;i+=2){
  print(b.sub(.773f*i,1.278f,.331f),1.32f,1.159f,n+7*i);
  pot(b.sub(1.284f*i,.904f,.052f),.321f,0xbda674,n+i);
 }
 radio(b.sub(-.126f,.904f,0));
 heater(f.sub(-.627f,0,.393f,2));
}
static void studio(F f,float r,int n){
 F a=f.sub(-r+.693f,0,3.176f,3);
 cabinet(a,4.728f,0x506777,8);
 for(int j=0;j<4;j++){
  a.b(-1.444f+.947f*j,1.531f,.137f,.919f,.765f,.308f,oak,wood);
  a.b(-1.444f+.947f*j,1.613f,-.044f,.308f,.029f,.066f,steel,metal);
 }
 a.b(0,.904f,0,.752f,.033f,.435f,ink,metal);
 for(int j=-1;j<=1;j+=2){
  a.b(j*.166f,.937f,0,.177f,.013f,.176f,steel,metal);
  a.b(j*1.746f,.904f,0,.376f,.296f,.308f,porcelain,metal);
  a.b(j*1.746f,.977f,-.172f,.249f,.169f,.048f,ink,metal);
  mug(a.sub(j*1.004f,.904f,-.157f),teal);
 }
 F island=f.sub(-r+2.836f,0,2.655f,3);
 cabinet(island,2.228f,teal,4);
 for(int j=-1;j<=1;j+=2)seat(island.sub(j*.58f,0,-.524f),oak,false,.633f);
 pot(island.sub(.776f,.904f,.09f),.294f,0xb16a40,n|1);
 mug(island.sub(-.513f,.904f,-.092f),ox);
 sofa(f.sub(.998f,0,1.099f),2,0xcd9548);
 carpet(f.sub(1.124f,0,3.033f),1.96f,1.863f,navy);
 F coffee=f.sub(1.04f,.023f,2.993f);
 coffee.b(0,0,0,1.12f,.344f,.529f,walnut,wood);
 coffee.b(0,.341f,0,1.366f,.055f,.693f,oak,wood);
 coffee.b(.386f,.397f,0,.31f,.038f,.262f,ox,wood);
 mug(coffee.sub(-.321f,.397f,.024f),porcelain);
 bookcase(f.sub(-r+.557f,0,6.563f,3),1.325f,n,5);
 if(r>4.7f)desk(f.sub(1.234f,0,6.475f),n);
}
