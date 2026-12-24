// Distinct domestic plans share joinery and fittings. All reserve a 1.3 m
// straight flight against the right party wall, with landings at both ends.
enum Use {Terrace,Townhouse,Semi,Detached,Flat,Pub,Bakery,Florist,Office,Library,
          Chemist,Market,Cafe,Barber,Cinema,Records,Chippy};
static void carpet(F f,float w,float d,U c){
 f.b(0,0,0,w,.018f,d,c|pile,wood);
 for(int i=-1;i<=1;i+=2){
  f.b(0,.018f,i*(d*.5f-.1f),w-.16f,.007f,.05f,stone|pile,wood);
  f.b(i*(w*.5f-.1f),.018f,0,.05f,.007f,d-.16f,stone|pile,wood);
 }
}
static void sofa(F f,int n,U c){
 FurnitureTag item(f.group);
 float w=n*.7f+.18f;
 for(int i=-1;i<=1;i+=2){
  f.b(i*(w*.5f-.09f),.12f,0,.18f,.51f,.91f,c|woven,wood);
  for(int j=-1;j<=1;j+=2)f.b(i*(w*.5f-.15f),0,j*.34f,.1f,.14f,.1f,walnut,wood);
 }
 f.b(0,.14f,0,w-.36f,.182f,.89f,c|woven,wood);
 for(int i=0;i<n;i++){
  float x=(i-(n-1)*.5f)*.7f;
  f.b(x,.316f,.075f,.692f,.16f,.724f,tint(c,15)|woven,wood);
  f.b(x,.316f,-.366f,.69f,.54f,.2f,tint(c,7)|woven,wood);
  if(i!=1)f.b(x,.47f,-.175f,.434f,.35f,.19f,(i?stone:0xe4af62)|woven,wood);
 }
}
static void partition(F f,float lo,float hi,float door,float via=1.05f){
 float a=door-via*.5f,b=door+via*.5f;
 if(a>lo)f.b((lo+a)*.5f,0,0,a-lo,2.92f,.126f,0xe1d9c9|plastered,wood);
 if(b<hi)f.b((b+hi)*.5f,0,0,hi-b,2.92f,.126f,0xe1d9c9|plastered,wood);
 f.b(door,2.16f,0,via,.76f,.126f,0xe1d9c9|plastered,wood);
 for(int i=-1;i<=1;i+=2)f.b(door+i*.5f*via,0,0,.066f,2.16f,.158f,oak,wood);
 f.b(door,2.14f,0,via+.066f,.064f,.158f,oak,wood);
}
static void bed(F f,float w,U c){
 FurnitureTag item(f.group);
 f.b(0,0,0,w,.305f,2,walnut,wood);
 f.b(0,.3f,0,w,.205f,2,porcelain|woven);
 f.b(0,.48f,-.27f,w+.06f,.149f,1.54f,c|woven,wood);
 f.b(0,.63f,.371f,w+.033f,.033f,.26f,chalk|woven);
 f.b(0,.63f,-.805f,w+.031f,.022f,.3f,tint(c,-24)|woven,wood);
 // Woven check duvet and the folded foot throw.
 for(int i=-2;i<=2;i++){
  f.b(i*w*.197f,.633f,-.216f,.024f,.007f,.875f,tint(c,75)|woven,wood);
  f.b(0,.641f,i*.175f-.216f,w,.006f,.024f,tint(c,61)|woven,wood);
 }
 for(int j=-1;j<=1;j+=2)f.b(0,.652f,-.805f+j*.087f,w-.031f,.007f,.023f,cream|woven,wood);
 f.b(0,.286f,.987f,w+.13f,.76f,.112f,oak,wood);
 for(int j=-1;j<=1;j+=2)f.b(j*w*.231f,.507f,.698f,w*.413f,.136f,.39f,cream|woven,wood);
}
static void cabinet(F f,float w,U c,int n){
 FurnitureTag item(f.group);
 f.b(0,0,0,w,.84f,.598f,c,wood);
 f.b(0,.84f,0,w,.064f,.645f,0xe5d3b3);
 for(int i=0;i<n;i++){
  float x=(i-(n-1)*.5f)*w/n;
  f.b(x,.071f,-.304f,w/n-.015f,.72f,.048f,tint(c,9),wood);
  f.b(x,.646f,-.351f,.196f,.027f,.044f,brass,metal);
 }
}
static void bathroom(F f){
 // 2.1 m square, door at front.
 f.b(-.623f,0,.63f,.47f,.396f,.62f,porcelain|enamel);
 f.b(-.623f,.396f,.593f,.485f,.056f,.542f,chalk|enamel);
 f.b(-.623f,.453f,.593f,.318f,.009f,.33f,0x96bacc,pane);
 f.b(-.623f,.451f,.93f,.481f,.368f,.18f,porcelain|enamel);
 f.b(-.623f,.82f,.93f,.077f,.015f,.054f,steel,metal);
 f.b(.47f,0,.43f,1,.103f,1.048f,porcelain|enamel);
 f.b(.038f,.103f,.43f,.042f,1.96f,1.04f,glass,pane);
 f.b(.825f,.804f,.944f,.05f,1.25f,.049f,steel,metal);
 f.b(.825f,2,.808f,.15f,.055f,.31f,steel,metal);
 for(int i=0;i<3;i++)f.b(.202f+i*.11f,.1f,.85f,.085f,.17f,.09f,accent(i),wood);
 F a=f.sub(-.764f,0,-.43f,3);
 a.b(0,0,0,.615f,.828f,.432f,teal|satin,wood);
 a.b(0,.825f,0,.69f,.117f,.454f,porcelain|enamel);
 a.b(0,.943f,0,.484f,.014f,.314f,steel,metal);
 a.b(0,.942f,.158f,.046f,.173f,.036f,steel,metal);
 a.b(0,1.24f,.193f,.611f,.785f,.058f,0xbfd5d6,metal);
}
static void kitchen(F f,float r,U c,bool island){
 // Base run, hob with extractor, sink, stocked worktop, fridge with magnets.
 float x=-r+2.512f;
 F a=f.sub(x,0,9.753f);
 cabinet(a,4.28f,c,7);
 for(int j=0;j<3;j++){
  a.b(-1.62f+j*.65f,1.54f,.125f,.64f,.729f,.334f,c,wood);
  a.b(-1.62f+j*.65f,1.606f,-.055f,.196f,.031f,.035f,brass,metal);
  a.b(1.83f-j*.181f,.904f,.126f,.13f,.18f,.14f,accent(15+j),wood);
  a.b(1.83f-j*.181f,1.084f,.126f,.142f,.032f,.147f,walnut,wood);
 }
 a.b(.633f,.904f,0,.83f,.03f,.508f,steel,metal);
 a.b(.633f,.934f,.202f,.053f,.261f,.053f,steel,metal);
 a.b(.633f,1.17f,.099f,.053f,.048f,.221f,steel,metal);
 a.b(-1.186f,.894f,0,.75f,.048f,.552f,ink,metal);
 for(int i=0;i<4;i++)a.b(-1.186f+(i&1?.183f:-.183f),.942f,i&2?.114f:-.114f,.168f,.01f,.172f,steel,metal);
 a.b(-1.186f,.113f,-.359f,.626f,.605f,.042f,ink,metal);
 a.b(-1.186f,.58f,-.394f,.55f,.041f,.05f,steel,metal);
 a.b(-1.186f,1.43f,.024f,.83f,.114f,.555f,steel,metal);
 F fridge=f.sub(-r+.77f,0,8.83f,3);
 fridge.b(0,0,0,.81f,1.93f,.71f,porcelain,metal);
 fridge.b(0,.59f,-.37f,.814f,.037f,.066f,steel,metal);
 fridge.b(.324f,.77f,-.408f,.032f,.67f,.069f,iron,metal);
 for(int j=0;j<5;j++)fridge.b(-.218f+.071f*j,1.1f+.13f*(j%3),-.38f,.091f,.112f,.056f,accent(j+10),wood);
 if(island){
  F islandF=f.sub(-.5f,0,7.4f);
  cabinet(islandF,2.27f,c,4);
  for(int k=-1;k<=1;k+=2)seat(islandF.sub(k*.604f,0,-.536f),oak,false,.64f);
  pot(islandF.sub(.58f,.904f,0),.225f,teal,5);
 }else table(f.sub(-r+2.015f,0,7.165f),oak);
}
static void living(F f,float r,int n){
 U c=accent(n+11);
 sofa(f.sub(-r+.87f,0,2.53f,1),3,c);
 print(f.sub(-r+.366f,1.222f,2.47f,3),1.74f,.91f,n);
 float m=-.735f;
 carpet(f.sub(m,0,2.61f),2.2f,2.73f,tint(c,-26));
 F t=f.sub(m,.027f,2.55f,1);
 t.b(0,0,0,1.24f,.34f,.574f,walnut,wood);
 t.b(0,.339f,0,1.364f,.051f,.69f,oak,wood);
 mug(t.sub(.42f,.39f,0),porcelain);
 t.b(-.235f,.39f,0,.383f,.042f,.255f,ox,wood);
 t.b(.174f,.39f,.157f,.162f,.032f,.066f,iron,metal);
 F a=f.sub(r-2.1f,0,2.93f,1);
 a.b(0,0,0,1.96f,.469f,.46f,oak,wood);
 a.b(0,.086f,-.239f,.94f,.249f,.045f,ink,metal);
 a.b(0,.469f,0,.613f,.112f,.278f,iron,metal);
 a.b(0,.581f,0,1.39f,.844f,.081f,ink,metal);
 a.b(0,.607f,-.052f,1.335f,.79f,.025f,0x385375,23);
 pot(f.sub(-r+.799f,0,.821f),.47f,stone,n);
 if(r>4.38f)sofa(f.sub(-1.1f,0,.9f),2,tint(c,18));
}
static void sleeping(F f,float r,int n){
 float L=-r+.32f,R=r-1.7f,M=(L+R)*.5f;
 partition(f.sub(0,0,4.37f),L,M,M-.796f);
 partition(f.sub(0,0,4.37f),M,R,M+.796f);
 f.b(M,0,2.35f,.112f,2.92f,4.06f,0xd7d5ca|plastered,wood);
 for(int i=-1;i<=1;i+=2){
  float x=i<0?L+.72f:R-.73f;
  bed(f.sub(x,0,1.474f,2),1.038f,accent(n+i));
  F beside=f.sub(x-i*.891f,0,.893f,2);
  beside.b(0,0,0,.535f,.483f,.486f,oak,wood);
  for(int j=0;j<2;j++){
   beside.b(0,.05f+.207f*j,-.249f,.46f,.165f,.036f,0xb98552,wood);
   beside.b(0,.117f+.207f*j,-.275f,.085f,.041f,.037f,brass,metal);
  }
  beside.b(0,.477f,0,.575f,.068f,.515f,walnut,wood);
  beside.b(.084f,.541f,0,.167f,.026f,.169f,brass,metal);
  beside.b(.084f,.563f,0,.034f,.314f,.034f,brass,metal);
  beside.b(.084f,.812f,0,.241f,.024f,.238f,ember,lamp);
  beside.b(.084f,.835f,0,.253f,.187f,.255f,0xe3ad63|woven,wood);
  beside.b(-.168f,.555f,0,.111f,.041f,.21f,teal,wood);
  F wall=f.sub(i<0?L+.062f:R-.068f,0,1.63f,i<0?3:1);
  print(wall.sub(.426f,1.295f,0),.929f,.793f,n+i*5);
  wall.b(-.716f,1.339f,-.094f,1.12f,.062f,.266f,oak,wood);
  books(wall.sub(-.731f,1.402f,-.105f),9,.081f,n*3+i);
  pot(wall.sub(-1.174f,1.401f,-.091f),.18f,teal,n|1);
  carpet(f.sub(x-i*1.233f,0,2.479f),.862f,1.635f,tint(accent(n+i),-16));
  cabinet(f.sub(x,0,3.954f),1.104f,oak,2);
  pot(f.sub(x,.904f,3.96f),.18f,teal,i);
  mount(f.sub(M+i*1.26f,0,2.37f),2.92f,ember);
 }
 desk(f.sub(L+1.095f,0,4.982f,2),n);
 bookcase(f.sub(L+.232f,0,6.82f,3),1.227f,n,4);
 carpet(f.sub(M,0,6.651f),1.96f,1.103f,ox);
 partition(f.sub(0,0,7.947f),L,R,R-.81f);
 f.b(R,0,9.022f,.1f,2.92f,2.206f,stone|plastered,wood);
 bed(f.sub(L+1.64f,0,9.063f),1.57f,accent(n+30));
 cabinet(f.sub(L+.441f,0,9.663f),.729f,walnut,1);
 // White porcelain vanity and bath off the landing.
 F bath=f.sub(r-1,0,9.715f);
 bath.b(0,0,0,1.234f,.446f,.807f,porcelain|enamel);
 bath.b(0,.447f,0,.995f,.009f,.592f,0x7096a7,metal);
 bath.b(.52f,.446f,0,.052f,.14f,.07f,steel,metal);
 bath.b(.447f,.573f,0,.188f,.042f,.046f,steel,metal);
}
#include "highstreet_domestic.inc"
static void domestic(F f,Use type,int level,float r,int n){
 if((type==Townhouse&&level==2)||(type==Terrace&&level==1)||
    ((type==Detached||type==Semi)&&level==1)){sleeping(f,r,n);return;}
 if(type==Flat){
  studio(f,r,n);
  partition(f.sub(0,0,7.66f),-r+.32f,-.46f,-1.21f);
  f.b(-.46f,0,8.93f,.126f,2.92f,2.53f,stone,wood);
  bed(f.sub(-r+1.57f,0,9.029f),1.47f,accent(n+2));

  F a=f.sub(1.21f,0,9.05f);
  for(int side=-1;side<=1;side+=2)a.b(side*1.085f,0,0,.11f,2.92f,2.083f,stone,wood);
  partition(a.sub(0,0,-1.032f),-1.1f,1.1f,0);
  bathroom(a);
  if(r>4.75f)table(f.sub(-1.645f,0,5.665f),oak);
  else cabinet(f.sub(.25f,0,6.91f),1.38f,teal,2);
  return;
 }
 if(type==Townhouse&&level==1){
  desk(f.sub(-r+1.68f,0,1.56f,2),n);
  bookcase(f.sub(-r+.576f,0,3.647f,3),1.728f,n);
  partition(f.sub(0,0,5),-r+.32f,r-1.7f,r-2.623f);
  carpet(f.sub(-1.17f,0,7.54f),2.76f,3.47f,teal);
  sofa(f.sub(-r+1.052f,0,7.55f,1),3,ox);
  sofa(f.sub(-1.12f,0,9.57f,2),2,ox);
  return;
 }
 if(type==Terrace)terraceSitting(f,r,n);
 else if(type==Townhouse)readingRoom(f,r,n);
 else if(type==Semi)family(f,r,n);
 else dinner(f,r,n);
 if(type==Terrace||type==Townhouse)partition(f.sub(0,0,4.81f),-r+.32f,r-1.7f,r-2.61f);
 if(type==Terrace||type==Semi)bookcase(f.sub(-r+.563f,0,5.64f,3),1.21f,n,3);
 if(type==Townhouse){
  f.b(-r+.55f,0,5.754f,.41f,.96f,1.118f,walnut,wood);
  for(int i=0;i<13;i++)f.b(-r+.858f,.724f,5.27f+i*.078f,.216f,.062f,.07f,i%3?porcelain:ink,wood);
  seat(f.sub(-r+1.245f,0,5.76f),ox,false);
 }
 if(type==Detached){sofa(f.sub(-r+1.037f,0,6.418f,1),2,0x935039);standardLamp(f.sub(-r+.764f,0,5.29f),0xe7b663);}
 if(type==Semi)desk(f.sub(.205f,0,5.508f),n);
 kitchen(f,r,type==Semi?0xbe9872:type==Terrace?teal:type==Detached?navy:0x848267,type==Detached||type==Townhouse);
}
