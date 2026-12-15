// Orthographic plan from the live native generator. Never starts the game.
#define HAVEN_CARTOGRAPHY
#define mainCRTStartup gameMainUnused
#include "london.cpp"
#undef mainCRTStartup
#include "haven-access.inc"
constexpr int S=2160,HtMap=1840;
static U atlas[HtMap][S];
static B layer[HtMap][S];
// Use one emitted point per owner. Survey windows refer to the same
// metre coordinates as drawPlan and exclude landmark and prop owners.
static void surveyUses(int n){
 struct Area{
  const char* name;int x0,z0,x1,z1;
  int homes=0,shops=0,office=0,industrial=0,other=0,types[40]={};
 };
 Area areas[]={
  {"High-Street",-660,-250,-120,250},
  {"Exchange",120,-470,660,220},
  {"Crown-Docks",-1140,3080,-180,3430},
  {"Seafront",180,3320,1140,3450},
  {"West-Mills",-1080,-830,-825,-240},
  {"Eastbank",690,-640,1070,300}
 };
 static bool counted[24000];
 int total=0;
 for(int i=0;i<n;i++){
  auto& b=boxes[i];int k=b.group/100-70000;
  if(U(k)>=24000||counted[k])continue;
  counted[k]=true;total++;
  int t=HighStreet::Haven::cartographicTypes[k];
  float x=b.p.x,z=b.p.z-merseyOrigin.z;
  for(auto& a:areas){
   if(x<a.x0||x>=a.x1||z<a.z0||z>=a.z1)continue;
   a.types[t]++;
   if(t<13)a.homes++;
   else if(t<25)a.shops++;
   else if(t<28)a.office++;
   else if(t>=33&&t<36)a.industrial++;
   else a.other++;
  }
 }
 if(total!=HighStreet::Haven::buildingN)fail("Incomplete survey of Kingshaven plots");
 for(auto& a:areas){
  int variety=0;for(int j=13;j<25;j++)if(a.types[j])variety++;
  logline("DISTRICT %s x=%d..%d z=%d..%d residential=%d retail_food_services=%d retail_kinds=%d offices=%d industry=%d other=%d",
   a.name,a.x0,a.x1,a.z0,a.z1,a.homes,a.shops,variety,a.office,a.industrial,a.other);
 }
}
static void drawPlan(int n,int scale){
 bool city=scale==1;
 memset(layer,0,sizeof layer);
 for(int j=0;j<HtMap;j++)for(int i=0;i<S;i++)atlas[j][i]=0x548da2;
 for(int i=0;i<n;i++){
  auto& b=boxes[i];int id=b.group/100;int m=b.flags&255;
  int priority=0;U c=0;
  if(id>=70000&&id<95000){priority=id>=94000?7:5;c=id>=94000?0xc14b2b:b.p.y>30?0x2d3b4c:0x986b54;}
  else if(m==8){priority=3;c=0x59835f;}
  else if(m==2&&b.p.y>=-1){priority=4;c=0xfff9e4;}
  else if(b.p.y>6.6f&&b.p.y<8.6f&&m==4){priority=6;c=0x593950;}
  else if(id>0){continue;}
  else if(m==1&&b.rgb==0xa18b6a){priority=4;c=0xe3c993;}
  else if(m==1){
   priority=1;
   float y=b.p.y+b.s.y*.5f;
   if(y>1.0f)priority=2;
   U tone=(b.rgb&0x00fefefe)>>1;
   c=tone+0x68765b;
   if(y>1.0f){
    int shade=int(clamp(17-y*.62f,-44,17));
    c=HighStreet::tint(c,shade);
    if(int(y)%10<=1)c=HighStreet::tint(c,-9);
   }
  }
  else if(b.p.y>=-2){priority=2;c=0xd8ceb6;}
  if(!priority)continue;
  if(city&&id>=70000&&id<94000){
   int t=HighStreet::Haven::cartographicTypes[id-70000];
   c=t<13?0xb78162:t<25?0x992e52:t<28?0x31507c:t<33?0x7b52a4:t<=35?0x585d58:0x7b52a4;
  }
  float x=b.p.x,z=b.p.z-merseyOrigin.z,w=b.s.x*.5f,d=b.s.z*.5f;
  float k=(int(b.flags)>>16)/4096.f,sx=k>=2?k-4:0,sz=k<2?k:0;
  if(!city&&((m==2&&b.rgb!=0x76787a)||b.rgb==0x787373||b.rgb==0xa18b6a)&&b.p.y>=-.83f&&b.s.y>.08f)Access::face(x,z,w,d,sx,sz);
  if(city&&(ab(x)>1220||ab(z)>1070))continue;
  int x0=fl((x-w-ab(sx)*d)/scale+1080),x1=fl((x+w+ab(sx)*d)/scale+1080);
  int z0=fl((z-d-ab(sz)*w)/scale+960),z1=fl((z+d+ab(sz)*w)/scale+960);
  for(int v=z0;v<=z1;v++)for(int u=x0;u<=x1;u++){
   if(U(u)>=S||U(v)>=HtMap||layer[v][u]>priority)continue;
   float dx=(u-1079.5f)*scale-x,dz=(v-959.5f)*scale-z;
   if((sx||sz)&&(ab(dx-sx*dz)>w+.5f*scale||ab(dz-sz*dx)>d+.5f*scale))continue;
   layer[v][u]=priority;atlas[v][u]=c;
  }
 }
 H file=openf(city?"centre.raw":"layout.raw",true);put(file,atlas,sizeof atlas);closef(file);
}
extern "C" void mainCRTStartup(){
 initApp();isTest=true;
 int n=HighStreet::countHaven();boxes=make<Box>(n);HighStreet::addHaven(0);
 drawPlan(n,5);drawPlan(n,1);
 surveyUses(n);Access::verify();ExitProcess(0);
}
