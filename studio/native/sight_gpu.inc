// The graphics card's half of sight.inc. Results are collected when they are
// ready, never waited for.
namespace SightGpu {
using namespace ::Sight;
using namespace GPU;
static const char sumCS[]=R"GLSL(
#version 430
layout(local_size_x=8,local_size_y=8) in;
layout(binding=2) uniform sampler2D depthPicture;
layout(std430,binding=0) writeonly buffer Out{float furthest[];};
uniform uint across,down,wide,high;
void main(){
 uvec2 at=gl_GlobalInvocationID.xy;if(at.x>=across||at.y>=down)return;
 float least=1.,most=0.;
 for(int y=0;y<16;y++)for(int x=0;x<16;x++){
  ivec2 p=ivec2(at*16u)+ivec2(x,y);if(p.x>=int(wide)||p.y>=int(high))continue;
  float v=texelFetch(depthPicture,p,0).r;least=min(least,v);most=max(most,v);
 }
 furthest[2u*(at.y*across+at.x)]=least;furthest[2u*(at.y*across+at.x)+1u]=most;
}
)GLSL";
struct Pending {U buffer;H fence;Grid view;int channel;U made;};
static Pending ring[6];static int head,count;static U program06;static int uAcross,uDown,uWide,uHigh;static bool broken;
static H (*fenceSync)(U,U);static U (*waitSync)(H,U,Q);static void (*deleteSync)(H);static void (*readBuffer)(U,size_t,size_t,void*);
static bool prepare(){
 if(program06||broken)return !broken;
 fenceSync=(decltype(fenceSync))glproc("glFenceSync");waitSync=(decltype(waitSync))glproc("glClientWaitSync");deleteSync=(decltype(deleteSync))glproc("glDeleteSync");readBuffer=(decltype(readBuffer))glproc("glGetBufferSubData");
 U shader=CreateShader(0x91b9);const char* src=sumCS;ShaderSource(shader,1,&src,nullptr);CompileShader(shader);int ok=0;GetShaderiv(shader,0x8b81,&ok);
 if(ok){program06=CreateProgram();AttachShader(program06,shader);LinkProgram(program06);GetProgramiv(program06,0x8b82,&ok);}
 DeleteShader(shader);
 // Without it everything is simply drawn, as before.
 if(!ok||!fenceSync||!waitSync||!deleteSync||!readBuffer){broken=true;enabled=false;logline("SIGHT unavailable");return false;}
 uAcross=GetUniformLocation(program06,"across");uDown=GetUniformLocation(program06,"down");uWide=GetUniformLocation(program06,"wide");uHigh=GetUniformLocation(program06,"high");
 for(auto& p:ring){GenBuffers(1,&p.buffer);BindBuffer(0x90d2,p.buffer);BufferData(0x90d2,most*8,nullptr,0x88e9);}
 for(auto& g:grids)g.far=make<float>(most*2);
 BindBuffer(0x90d2,0);return true;
}
static void collectReady(){
 while(count){
  auto& p=ring[head];if(made-p.made<U(late))return;U state=waitSync(p.fence,0,0);if(state!=0x911a&&state!=0x911c)return;
  deleteSync(p.fence);p.fence=nullptr;Grid& g=grids[p.channel];float* keep=g.far;float* wide=g.wide;g=p.view;g.far=keep;g.wide=wide;
  BindBuffer(0x90d2,p.buffer);readBuffer(0x90d2,0,size_t(g.w)*g.h*8,g.far);BindBuffer(0x90d2,0);widen(g);g.ready=true;
  head=(head+1)%6;--count;
 }
}
// Straight after everything solid has been drawn.
static void sum(Camera c,int width,int height,int channel){
 if(!mapMode||!enabled||!prepare())return;
 ++made;collectReady();
 const int w=(width+square-1)/square,h=(height+square-1)/square;if(count==6||w*h>most)return;
 auto& p=ring[(head+count)%6];
 BindFramebuffer(FB,0);UseProgram(program06);ActiveTexture(T0+2);BindTexture(TEX,zTex);BindSampler(2,0);
 Uniform1ui(uAcross,U(w));Uniform1ui(uDown,U(h));Uniform1ui(uWide,U(width));Uniform1ui(uHigh,U(height));
 BindBufferBase(0x90d2,0,p.buffer);DispatchCompute(U(w+7)/8,U(h+7)/8,1);MemoryBarrier(0x200);BindBufferBase(0x90d2,0,0);
 p.fence=fenceSync(0x9117,0);p.view={nullptr,nullptr,w,h,c.eye,c.dir,c.right,c.up,c.tanHalfY*c.aspect,c.tanHalfY,false,worldEdits};p.channel=channel;p.made=made;++count;
 BindTexture(TEX,0);BindFramebuffer(FB,frameFbo);
}
}
