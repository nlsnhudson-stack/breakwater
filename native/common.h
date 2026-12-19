#pragma once
#include <stdint.h>
#include <stddef.h>
using U=uint32_t;
using I=int32_t;
using B=unsigned char;
using Q=uint64_t;
struct V{float x,y,z;};
inline V operator+(V a,V b){return {a.x+b.x,a.y+b.y,a.z+b.z};}
inline V operator-(V a,V b){return {a.x-b.x,a.y-b.y,a.z-b.z};}
inline V operator-(V a){return {-a.x,-a.y,-a.z};}
inline V operator*(V a,float b){return {a.x*b,a.y*b,a.z*b};}
inline V operator*(float b,V a){return a*b;}
inline V operator/(V a,float b){return a*(1/b);}
inline V& operator+=(V&a,V b){a=a+b;return a;}
inline V& operator-=(V&a,V b){a=a-b;return a;}
inline float dot(V a,V b){return a.x*b.x+a.y*b.y+a.z*b.z;}
inline V cross(V a,V b){return {a.y*b.z-a.z*b.y,a.z*b.x-a.x*b.z,a.x*b.y-a.y*b.x};}
inline float len(V a){return __builtin_sqrtf(dot(a,a));}
inline V norm(V a){float d=len(a);return d>.000001f?a/d:V{};}
inline float mn(float a,float b){return a<b?a:b;}
inline float mx(float a,float b){return a>b?a:b;}
inline float clamp(float a,float l,float h){return mx(l,mn(a,h));}
inline float ab(float a){return __builtin_fabsf(a);}
inline int fl(float v){return (int)v-(v<(int)v);}
extern "C" float sinf(float),cosf(float),tanf(float),atan2f(float,float),powf(float,float);
void* alloc(size_t bytes); // zeroed. abort if OOM
void dealloc(void*);
void logline(const char*fmt,...); // printf, newline automatic
double now(); // seconds
void parallel(int count,int grain,void(*job)(int first,int end)); // [first,end), joins, owner only
struct Box {V p,s;U rgb,group,flags;}; // center and FULL size. group = owner*100+floor. low 8 material. 256 post,512 room,1024 street,2048 vegetation,4096 permanent,8192 lift,16384 visual-only
struct Draw {V p,h;U rgb,mat;float yaw,tilt;}; // center HALF size radians, Z tilt FIRST then Y yaw RH, mat low byte, +flags
struct Camera{V eye,dir,right,up;float tanHalfY,aspect;};
constexpr U PuffVisualOnly=1u<<16; // Render the low-byte material without another acoustic hit.
struct Puff{V p;float strength;U rgb,mat;V velocity;}; // immediate impact, strength 0.1 to 1
extern Box *boxes;
extern int nbox;
extern B *removed; // 0 static, 1 moved, owner thread writes, row ids 0..nbox-1
constexpr int OWNER_MAX=200000;
extern int *ownerStart,*ownerRows; // group/100 below OWNER_MAX. [ownerStart[id],ownerStart[id+1]) offsets in ownerRows
template<class F>void query(V center,V half,F fn); // invoke fn(int row) once per intersecting static box. ignores removed & visual-only. safe parallel reads
float floorY(V p,float down=6.f); // highest static top <=p.y within down at xz, returns -1000 if none
bool rayBox(V o,V dir,V center,V half,float &distance,V &normal); // updates only if nearer, normalized dir
void emit(Draw d); // owner only, I handle culling. dynamic visible list
void puff(Puff p); // owner only
namespace Phys{
 void init();void reset(); // I clear removed[] before reset
 int hit(V point,float radius,V direction); // incl repeat impact; returns changed count. radius 1..20m
 void tick(float dt); // 1/60
 void draw(); // call emit per dynamic member incl settled
 bool ray(V o,V dir,float &distance,V &normal); // update if nearer
 bool overlap(V p,V half); // walk AABB, standing touches excluded
 float floor(V p,float down); // dynamic floor <=p.y within down else -1000
 extern int moving,sleeping,towers,pieces,contacts; // current counts
}
void* glproc(const char*);
namespace Render{
 bool init();
 void frame(Camera cam,int width,int height,Draw*list,int count,Puff*events,int nevents,float simTime); // no swap; draw to default buffer. Caller measures, captures and renders HUD
 void reset(); // clear effects
}
