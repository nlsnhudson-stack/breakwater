// Original Airport service timetable, stock airframes, baggage and tug routes.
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
}
