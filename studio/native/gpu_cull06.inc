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
constexpr char cullCS[]=R"LONDON(
#version 430
layout(local_size_x=256) in;
layout(std430,binding=0) readonly buffer In{uint wordsIn[];};
layout(std430,binding=1) writeonly buffer Out{uint wordsOut[];};
layout(std430,binding=2) buffer Args{uint orders[];};
uniform vec3 eye;uniform vec3 dir;uniform vec3 right;uniform vec3 up;
uniform float tx,ty,reach;uniform uint total,street;
shared uint alive[256];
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
 return true;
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
)LONDON";
// Per-eye (channel 0/1) persistent buffers, allocated by renderer init.
static U outBuffer[2],argsBuffer[2],vao[2];
static bool ready;
}
