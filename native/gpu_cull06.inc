// GPU culling (item 8, split-screen), live in renderer.inc colour pass.
// Compute shader frustum-culls the submitted Draw stream per eye,
// atomic-append into per-eye output buffers + indirect args, drawn with
// DrawElementsIndirect. Shadow passes keep the CPU-ordered buffer: atomic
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
layout(std430,binding=2) buffer Args{uint count;uint instanceCount;uint first;uint baseVertex;uint baseInstance;};
uniform vec3 eye;uniform vec3 dir;uniform vec3 right;uniform vec3 up;
uniform float tx,ty,reach;uniform uint total;
void main(){
 uint i=gl_GlobalInvocationID.x; if(i>=total)return;
 uint base=i*10u;
 vec3 p=vec3(uintBitsToFloat(wordsIn[base]),uintBitsToFloat(wordsIn[base+1u]),uintBitsToFloat(wordsIn[base+2u]));
 vec3 h=vec3(uintBitsToFloat(wordsIn[base+3u]),uintBitsToFloat(wordsIn[base+4u]),uintBitsToFloat(wordsIn[base+5u]));
 vec3 delta=p-eye; float z=dot(delta,dir);
 float r=length(h)*1.4;
 if(z<-r||abs(dot(delta,right))>z*tx+r||abs(dot(delta,up))>z*ty+r)return;
 if(dot(delta,delta)>reach*reach)return;
 uint slot=atomicAdd(instanceCount,1u);
 for(uint k=0u;k<10u;k++)wordsOut[slot*10u+k]=wordsIn[base+k];
}
)LONDON";
// Per-eye (channel 0/1) persistent buffers, allocated by renderer init.
static U outBuffer[2],argsBuffer[2],vao[2];
static bool ready;
}
