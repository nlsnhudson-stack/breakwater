// GPU culling foundation (item 8, split-screen). Compute shader culls the
// Draw instance stream per eye (frustum + rank reach mirroring selectRows),
// atomic-append into per-eye buffers + indirect args. Integration: renderer
// supplies GL loaders (DispatchCompute, BindBufferBase SSBO, DrawElementsIndirect)
// and swaps boxStream upload for culled buffer; CPU path remains fallback.
// Not yet wired into renderer.inc — foundation + documented integration point.
#pragma once
namespace GpuCull06 {
struct IndirectArgs {U count,instanceCount,first,baseVertex,baseInstance;};
static_assert(sizeof(Draw)==40&&sizeof(IndirectArgs)==20);
constexpr char cullCS[]=R"LONDON(
#version 430
layout(local_size_x=256) in;
struct Draw{vec3 p;vec3 h;uint rgb;uint mat;float yaw;float tilt;};
layout(std430,binding=0) readonly buffer In{Draw draws[];};
layout(std430,binding=1) writeonly buffer Out{Draw kept[];};
layout(std430,binding=2) buffer Args{uint count;uint instanceCount;uint first;uint baseVertex;uint baseInstance;};
uniform vec3 eye;uniform vec3 dir;uniform vec3 right;uniform vec3 up;
uniform float tx,ty,reach;uniform uint total;
void main(){
 uint i=gl_GlobalInvocationID.x; if(i>=total)return;
 Draw d=draws[i]; vec3 delta=d.p-eye; float z=dot(delta,dir);
 float r=length(d.h);
 if(z<-r||abs(dot(delta,right))>z*tx+r*1.4||abs(dot(delta,up))>z*ty+r*1.4)return;
 if(dot(delta,delta)>reach*reach)return;
 uint slot=atomicAdd(instanceCount,1u); kept[slot]=d;
}
)LONDON";
// Per-eye (channel 0/1) persistent buffers keyed to Visibility06 tiles.
static U inBuffer[2],outBuffer[2],argsBuffer[2];
static bool ready[2];
}
