// Original generated effects, edited to mono signed PCM16 LE at 48 kHz.
// Linked into the engine so Studio builds and standalone games use identical audio.
// The assembler resolves paths from native/ (build.ps1).
namespace Hybrid {
#define EFFECT(id) \
 extern "C" const int16_t bw_##id[],bw_##id##_end[]; \
 asm(".section .rdata,\"dr\"\n.balign 2\n.globl bw_" #id "\nbw_" #id ":\n" \
     ".incbin \"effects/" #id ".pcm\"\n.globl bw_" #id "_end\nbw_" #id "_end:\n.text\n"); \
 static const Clip id={bw_##id,bw_##id##_end};
struct Clip {
 const int16_t *data,*end;
 int size()const{return int((Q(end)-Q(data))/2);}
 float at(float t)const{
  int i=int(t);
  if(i+1>=size())return 0;
  return (data[i]+(data[i+1]-data[i])*(t-i))/32768.f;
 }
};
EFFECT(blast)
EFFECT(glass)
EFFECT(fall)
#undef EFFECT
// Bake the textures into existing voices once. The simulated modes, chip
// timings and excitation remain different in each version.
static void blend(float* data,int frames,const Clip& clip,int version,float dry,float wet){
 const float rate=.90f+.041f*version;
 for(int i=0;i<frames;i++){
  float fade=mn(1.f,(frames-1-i)/2400.f);
  data[i]=dry*data[i]+wet*fade*clip.at(i*rate);
 }
}
}
