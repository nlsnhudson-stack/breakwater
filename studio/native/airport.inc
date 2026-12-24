// Original Gatwick service timetable, stock airframes, baggage and tug routes.
// Each scheduled jet advances independently while the runway is occupied.
namespace Apron {
struct Block {V p,h;U color;int wheel;};
constexpr Block stock[]={
#include "airport_stock.inc"
};
constexpr int rows=sizeof(stock)/sizeof(Block);
struct Key {float t;V p,v;};
constexpr Key keys[]={
 {0,{-501,0,4005},{3,0,0}},{19,{114,0,4005},{61,0,0}},{24,{449,26,4005},{73,10,0}},
 {47,{2480,339,4005},{103,13,0}},{69,{4000,529,2460},{0,6,-107}},
 {90,{3110,546,465},{-89,0,-68}},{119,{-125,547,-292},{-127,-1,-3}},
 {146,{-3210,474,51},{-100,-3,50}},{168,{-4700,370,1940},{-8,-5,109}},
 {193,{-3620,214,4005},{87,-5,0}},{230,{-606,13,4005},{72,-4,0}},
 {234,{-327,0,4005},{66,0,0}},{256,{480,0,4005},{7,0,0}},{260,{508,0,4005},{7,0,0}},
 {266,{535,0,4031},{0,0,7}},{269,{535,0,4052},{0,0,7}},{275,{510,0,4077},{-7,0,0}},
 {377,{-510,0,4077},{-7,0,0}},{383,{-535,0,4052},{0,0,-7}},{386,{-535,0,4031},{0,0,-7}},
 {392,{-509,0,4005},{1,0,0}},{396,{-506,0,4005},{.1f,0,0}},{401,{-501,0,4005},{3,0,0}}
};
static bool blocked;
static V sample(float t){
 if(t<0)t+=401;if(t>401)t-=401;
 int i=1;while(i<22&&t>keys[i].t)i++;
 auto& a=keys[i-1];auto& b=keys[i];float dt=b.t-a.t,u=(t-a.t)/dt;
 return a.p+(b.p-a.p)*(u*u*(3-2*u))+(a.v*(1-u)-b.v*u)*(dt*u*(1-u));
}
// Eastbound playable strip. Keep launch, recovery and the service hold
// line in the same world coordinates. The parked jet sits at x = -3560.
constexpr V havenStrip={-2640,0,merseyOrigin.z-3000};
static float centreZ(){if(mapMode)return streetOrigin.z+World::air.z;return merseyMode?havenStrip.z:3990.f;}
static float touchdown(){if(mapMode)return streetOrigin.x+World::air.x-World::air.half*.5f;return merseyMode?havenStrip.x-180.f:-325.f;}
static bool inLane(V p){
 if(mapMode)return World::air.half>0&&ab(p.z-centreZ())<=.5f&&ab(p.x-streetOrigin.x-World::air.x)<=World::air.half;
 return ab(p.z-centreZ())<=.5f&&(merseyMode?ab(p.x-havenStrip.x)<=1110:ab(p.x)<=515);
}
static bool protects(V p){if(mapMode)return World::air.half>0&&p.y<110&&ab(p.z-centreZ())<58&&ab(p.x-streetOrigin.x-World::air.x)<World::air.half+1150;if(merseyMode)return p.y<110&&ab(p.z-havenStrip.z)<49&&ab(p.x-havenStrip.x)<850;return p.y<110&&ab(p.z-3990)<72&&ab(p.x)<1750;}
static float wrap(float a,float n){return a-n*fl(a/n);}
static void terminal(){
 V eye=camera.eye;
 if(ab(eye.z-3900)>780||ab(eye.x)>1100)return;
 float t=simTick/60.f;
 for(int i=0;i<2;i++){
  float phase=t*.041f+i*3.141593f;
  V tug={124+215*cosf(phase),.046f,3904+5.4f*sinf(phase)};
  float yaw=atan2f(-215*sinf(phase),-5.4f*cosf(phase));auto r=basis(yaw,0,0);
  auto part=[&](V p,V s,U c,U mat=4){emit({tug+r.rotate(p),s*.5f,c,mat,-yaw,0});};
  if(len(tug-eye)<720){
   part({0,.62f,0},{2.4f,.69f,3.17f},i?0xd9e1df:0xffc245);
   part({0,1.37f,-.36f},{2.17f,1.05f,1.8f},0x37627b,5);
   part({0,1.96f,-.36f},{2.33f,.16f,1.97f},0xf0efe3);
   part({.61f,2.14f,-.36f},{.21f,.22f,.25f},0xffa300,32772);
   part({0,.39f,5.4f},{.18f,.18f,8},0x373d44);
   constexpr U luggage[]={0x145875,0x842741,0xb69c4c};
   for(int j=0;j<2;j++){
    float z=3.87f+j*4.01f;
    part({0,.54f,z},{2.06f,.2f,3.39f},0x738493);
    for(int side=-1;side<=1;side+=2){
     part({.94f*side,.91f,z},{.13f,.66f,3.38f},0x83929b);
     for(int k=0;k<3;k++)part({side*.43f,1.03f,z+k-1},{.78f,.91f,.86f},luggage[(k+j)%3]);
    }
   }
   constexpr float wheels[]={-.92f,.9f,3,4.7f,7,8.7f};
   for(int side=-1;side<=1;side+=2)for(float z:wheels)part({1.07f*side,.34f,z},{.26f,.58f,.61f},0x1d2531,7);
  }
  for(int side=-1;side<=1;side+=2){
   V centre={64.32f+230*i,1.202f,3800+11.7f*side};
   if(len(centre-eye)>90)continue;
   bool intact=false;query(centre-V{0,.04f,0},{.08f,.08f,.08f},[&](int){intact=true;});
   if(!intact)continue;
   constexpr U cases[]={0x316380,0xac4837,0x2b3b4a,0x37685c};
   for(int k=0;k<4;k++){
    float u=wrap(t*.83f+k*6.25f,25);
    float drop=clamp((u-11.3f)/1.2f,0,1)-clamp((u-23.8f)/1.2f,0,1);
    V p=centre+V{0,-.84f*drop,6.25f-ab(u-12.5f)};
    emit({p+V{0,.314f,0},{.36f,.314f,.455f},cases[(k+i)%4],7,0,0});
    emit({p+V{0,.32f,-.262f},{.37f,.33f,.045f},0xf6ce69,7,0,0});
    emit({p+V{0,.776f,0},{.155f,.026f,.036f},0x17293d,7,0,0});
    for(int s=-1;s<=1;s+=2)emit({p+V{.132f*s,.704f,0},{.024f,.075f,.034f},0x17293d,7,0,0});
   }
  }
 }
}
}
