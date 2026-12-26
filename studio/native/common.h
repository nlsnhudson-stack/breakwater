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
// Studio maps repeat the same few hundred buildings and objects. Each is held
// once for every way round it stands. A block of the town is looked up in its
// building and moved into place when somebody asks for it, so ten thousand
// buildings cost no more memory than one of each.
namespace Copies {
struct Copy {int first,rows;U add;const Box* src;const U* roof;const int* key;V move;U* tint;U coat;U dark;};
// Which rooms have their lights off differs from one copy to the next. A pane
// and the lamp behind it carry the same number, 1 to 15, in the last bits of
// their colour (rooms.inc); `dark` has a bit for each number that is out.
__attribute__((noinline)) inline U switchedOff(U rgb,U flags,U dark){
 if((flags&255u)==5u)return (rgb&0xfffff0u)==0x92bbc0u&&(dark>>(rgb&15u)&1u)?rgb&~15u:rgb;
 return (rgb&0xff0000u)==0xfd0000u&&(dark>>(rgb&15u)&1u)?(rgb&0xff000000u)|0x6e6a62u:rgb;
}
// Coats: a colour, how far towards it out of 16, and the brickwork (see
// street_masonry.inc). The names are in coats.mjs.
struct Coat {U rgb,far,bond;};
inline constexpr Coat wallCoats[32]={{0,0,0},{0xc9b39c,4,0},{0xd2c2ae,7,0},{0x3a3532,4,0},{0x2e2a29,7,4},{0xa8442c,7,2},{0xc0703c,7,2},{0x6b4634,7,1},
 {0xc4a566,9,1},{0x9b958a,8,1},{0x6a3a3e,7,2},{0xece6d8,13,6},{0xe7d7b0,12,6},{0xa8bfca,12,6},{0x454b50,12,6},{0xd9b3a2,11,6},
 {0xa9b89c,11,6},{0xb5694c,8,2},{0x5a2c2a,9,4},{0x4f6b58,10,3},{0x6a2326,10,3},{0x8a6b4a,9,5},{0xc8bda2,10,5},{0x3b4149,10,4},
 {0xb0806a,7,2},{0xc9a24a,8,1},{0x5f7f69,10,0},{0x4f6f8c,10,0},{0xa2674a,8,0},{0xdedfda,10,0},{0x7d868b,10,0},{0xc8b893,10,0}};
inline constexpr Coat paintCoats[8]={{0,0,0},{0x1e3450,14,0},{0x20483c,14,0},{0x6d2230,14,0},{0x20262a,14,0},{0xe6dcc4,14,0},{0xb98a2f,13,0},{0x2e6b70,14,0}};
inline constexpr Coat roofCoats[8]={{0,0,0},{0x78808a,6,0},{0x2f3439,8,0},{0xa0553c,11,0},{0x5f4636,10,0},{0x5d6b48,6,0},{0x8a5a45,8,0},{0x9a958c,7,0}};
inline U wear(U rgb,U part,U coat,bool brick){
 const Coat& c=part==2?paintCoats[(coat>>5)&7]:part==3?roofCoats[coat>>8]:wallCoats[coat&31];const U q=part==4?c.far/2:c.far;if(!c.far)return rgb;
 U v=rgb&0xff000000u;for(U k=0;k<24;k+=8)v|=((((rgb>>k)&255)*(16-q)+((c.rgb>>k)&255)*q)>>4)<<k;return brick?v|c.bond<<28:v;
}
inline Copy* list;inline U* hint;inline int n;
// The copy a row belongs to. The hint is where to begin for every 64 rows.
__attribute__((always_inline)) inline const Copy& of(int r){const Copy* c=list+hint[r>>6];while(c->first+c->rows<=r)++c;return *c;}
__attribute__((always_inline)) inline Box at(const Copy& c,int k){Box b=c.src[k];b.p.x+=c.move.x;b.p.y+=c.move.y;b.p.z+=c.move.z;b.group+=c.add;if(c.coat){const U part=(U(c.key[k])>>27)&7u;if(part)b.rgb=wear(b.rgb,part,c.coat,(b.flags&255)==3);}if(__builtin_expect((b.flags&0xfdu)==5u,0)&&c.dark){const U q=switchedOff(b.rgb,b.flags,c.dark);if(q!=b.rgb){b.rgb=q;b.flags&=~32768u;}}if(__builtin_expect(c.tint!=nullptr,0))b.rgb|=c.tint[k];return b;}
// The one thing a standing block can change is its shade: a window whose light
// is broken. Only a building with such a window keeps a list.
inline void shade(int r,U bits){Copy& c=const_cast<Copy&>(of(r));if(!c.tint){if(!bits)return;c.tint=(U*)alloc(size_t(c.rows)*4);}c.tint[r-c.first]=bits;}
}
struct Blocks {
 Box* plain; // the old towns, one entry for every block
 __attribute__((always_inline)) inline const Box operator[](int r)const{if(plain)return plain[r];const auto& c=Copies::of(r);return Copies::at(c,r-c.first);}
 Box* operator+(int r)const{return plain+r;}
};
extern Blocks boxes;
// Goes up whenever any standing block is removed, put back or cut.
inline U worldEdits=1;
// Which block each of the last ones was, or -1 for the whole world.
inline int editRows[16384];
inline void edited(int row){editRows[worldEdits&16383]=row;++worldEdits;}
extern int nbox;
extern B *removed; // 0 static, 1 moved, owner thread writes, row ids 0..nbox-1
constexpr int OWNER_MAX=520000;
struct OwnerRows {int* plain,shift;inline int operator[](int i)const{return plain?plain[i]:i+shift;}};
extern int *ownerStart;extern OwnerRows ownerRows; // group/100 below OWNER_MAX. [ownerStart[id],ownerStart[id+1]) offsets in ownerRows
template<class F>void query(V center,V half,F fn); // invoke fn(int row) once per intersecting static box. ignores removed & visual-only. safe parallel reads
float floorY(V p,float down=6.f); // highest static top <=p.y within down at xz, returns -1000 if none
bool rayBox(V o,V dir,V center,V half,float &distance,V &normal); // updates only if nearer, normalized dir
void emit(Draw d); // owner only, I handle culling. dynamic visible list
void puff(Puff p); // owner only
// How much is going on: 1 for a bomb or a building on its way down, next to
// nothing for a car against a bin. Only the former raises clouds of dust. This
// is for the picture alone and never steers what happens.
inline float uproar;inline int puffClock;constexpr U PuffCrisp=1u<<21,PuffBare=1u<<22,PuffSpark=1u<<23; // sparks: thin bright streaks and nothing solid; // broken bits only, no haze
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
