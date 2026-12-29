// GPU culling (item 8, split-screen), live in renderer.inc colour pass.
// Compute shader frustum-culls the submitted Draw stream per eye,
// packs each 256 rows in place in per-eye output buffers + indirect args, drawn
// with MultiDrawElementsIndirect. Shadow passes keep the CPU-ordered buffer: atomic
// append would destroy the shadowEnd/wideEnd caster-range semantics.
// Draw records are copied as raw 32-bit words (10 per 40-byte Draw) because
// std430 vec3 alignment does not match the CPU Draw layout.
// Menu toggle: GpuCull06::enabled (Settings > Engine), default on; off
// restores the direct CPU-count instanced draw.
#pragma once
namespace GpuCull06 {
struct IndirectArgs {U count,instanceCount,first,baseVertex,baseInstance;};
static_assert(sizeof(Draw)==40&&sizeof(IndirectArgs)==20);
static bool enabled=true;
constexpr char cullCS[]=R"GLSL(
#version 430
layout(local_size_x=256) in;
layout(std430,binding=0) readonly buffer In{uint wordsIn[];};
layout(std430,binding=1) writeonly buffer Out{uint wordsOut[];};
layout(std430,binding=2) buffer Args{uint orders[];};
uniform vec3 eye;uniform vec3 dir;uniform vec3 right;uniform vec3 up;
uniform float tx,ty,reach;uniform uint total,street;
layout(std430,binding=4) readonly buffer DepthTiles{float depthTiles[];};
uniform vec3 screenSize;
uniform vec3 offset;
shared uint alive[256];
// Query the current depth prepass. Reverse Z means a single empty pixel
// forces the whole tile to remain visible. Bound the full projected box,
// including the subpixel shift, so a newly opened hole shows immediately.
bool hidden(vec3 d,float z,vec3 h,bool rotating,uint flags){
 if(screenSize.x==0.||z<1.||(flags&255u)==4u||(flags&255u)==8u)return false;
 float radius=length(h);
 float dz=rotating?radius:dot(abs(dir),h);
 float front=z-dz;
 if(front<1.)return false;
 vec2 span=rotating?vec2(radius):vec2(dot(abs(right),h),dot(abs(up),h));
 vec2 p=vec2(dot(d,right),dot(d,up));
 vec2 a=(p-span)/vec2(tx,ty),b=(p+span)/vec2(tx,ty);
 vec2 lo=min(a/front,a/(z+dz)),hi=max(b/front,b/(z+dz));
 vec2 scale=screenSize.xy*.5;
 ivec2 start=ivec2(floor(((lo+offset.xy+1.)*scale-2.)/16.));
 ivec2 end=ivec2(floor(((hi+offset.xy+1.)*scale+2.)/16.));
 ivec2 limit=ivec2(ceil(screenSize.xy/16.));
 if(any(lessThan(start,ivec2(0)))||any(greaterThanEqual(end,limit)))return false;
 if((end.x-start.x+1)*(end.y-start.y+1)>16)return false;
 float target=screenSize.z/(front-.15);
 for(int y=start.y;y<=end.y;y++)for(int x=start.x;x<=end.x;x++)
  if(depthTiles[2*(y*limit.x+x)]<=target)return false;
 return true;
}
bool accepted(uint i){
 if(i>=total)return false;
 uint base=i*10u;
 vec3 p=vec3(uintBitsToFloat(wordsIn[base]),uintBitsToFloat(wordsIn[base+1u]),uintBitsToFloat(wordsIn[base+2u]));
 vec3 h=vec3(uintBitsToFloat(wordsIn[base+3u]),uintBitsToFloat(wordsIn[base+4u]),uintBitsToFloat(wordsIn[base+5u]));
 vec3 delta=p-eye; float z=dot(delta,dir);
 if(street==0u){
  float r=length(h)*1.4;
  return z>=-r&&abs(dot(delta,right))<=z*tx+r&&abs(dot(delta,up))<=z*ty+r&&dot(delta,delta)<=reach*reach;
 }
 uint bits=wordsIn[base+7u];
 // These panes are already in the depth-sorted transparent pass.
 if((bits&255u)==5u&&dot(delta,delta)<18496.&&(bits&49152u)!=49152u)return false;
 // Plane support of the original AABB. For rotating debris use a sphere
 // expanded by the exact length of each frustum normal, including ultrawide.
 bool rotating=(wordsIn[base+8u]|wordsIn[base+9u]|(wordsIn[base+6u]&0x08000000u))!=0u;
 if(!rotating&&(bits&49152u)!=49152u){
  float k=float(int(bits)>>16)/4096.;
  if(k>=2.)h.x+=abs(k-4.)*h.z;else h.z+=abs(k)*h.x;
 }
 float r=length(h);
 if(z<-(rotating?r:dot(abs(dir),h)))return false;
 for(int j=0;j<4;j++){
  vec3 n=dir*(j<2?tx:ty)+(j<2?right:up)*(j%2==0?1.:-1.);
  if(dot(delta,n)<-(rotating?r*length(n):dot(abs(n),h)))return false;
 }
 return !hidden(delta,z,h,rotating,bits);
}
void main(){
 uint i=gl_GlobalInvocationID.x;
 // Each group of 256 fills its own stretch, in the order it came. Faces that
 // share a plane then always overlap the same way round, frame after frame.
 uint me=gl_LocalInvocationIndex;bool keep=accepted(i);alive[me]=keep?1u:0u;
 memoryBarrierShared();barrier();
 for(uint step=1u;step<256u;step<<=1){
  uint add=(me&step)!=0u?alive[(me&~(2u*step-1u))+step-1u]:0u;memoryBarrierShared();barrier();
  alive[me]+=add;memoryBarrierShared();barrier();
 }
 uint first=gl_WorkGroupID.x*256u;
 if(me==255u){uint o=gl_WorkGroupID.x*5u;orders[o]=18u;orders[o+1u]=alive[255];orders[o+2u]=0u;orders[o+3u]=0u;orders[o+4u]=first;}
 if(!keep)return;
 uint slot=first+alive[me]-1u,base=i*10u;
 for(uint k=0u;k<10u;k++)wordsOut[slot*10u+k]=wordsIn[base+k];
}
)GLSL";
// Per-eye (channel 0/1) persistent buffers, allocated by renderer init.
static U outBuffer[2],argsBuffer[2],vao[2];
static bool ready;
}
