// New Map Studio. Mono IMA ADPCM, 32 kHz, 1024-byte WAVE blocks.
// Expand before opening the device. No filesystem, allocation or decoding
// in the worker. Each voice owns its cursor, including the two stereo taps.
namespace BedAudio {
struct Entry {int offset,frames;};
#include "effects/soundbank.inc"
static_assert(Drive==Idle+1&&Fast==Idle+2&&SportMid==Sport+1&&SportHigh==Sport+2);
static_assert(Diesel==TruckLow+1&&TruckHigh==TruckLow+2);
static_assert(JetMid==JetLow+1&&Turbine==JetLow+2&&FighterMid==FighterLow+1&&FighterHigh==FighterLow+2);
extern "C" const B bw_bank[],bw_bank_end[];
asm(".section .rdata,\"dr\"\n.balign 4\n.globl bw_bank\nbw_bank:\n"
    ".incbin \"effects/soundbank.ima\"\n.globl bw_bank_end\nbw_bank_end:\n.text\n");
static int16_t* pcm[Total];
static void prepare(){
 if(pcm[0])return;
 constexpr int shift[]={-1,-1,-1,-1,2,4,6,8};
 constexpr int steps[]={7,8,9,10,11,12,13,14,16,17,19,21,23,25,28,31,34,37,41,45,
  50,55,60,66,73,80,88,97,107,118,130,143,157,173,190,209,230,253,279,307,
  337,371,408,449,494,544,598,658,724,796,876,963,1060,1166,1282,1411,1552,
  1707,1878,2066,2272,2499,2749,3024,3327,3660,4026,4428,4871,5358,5894,
  6484,7132,7845,8630,9493,10442,11487,12635,13899,15289,16818,18500,20350,
  22385,24623,27086,29794,32767};
 int total=0;
 for(int i=0;i<Total;i++){
  auto e=entries[i];
  if(e.frames<2||e.offset<0||Q(e.offset+1024*((e.frames+2040)/2041))>Q(bw_bank_end)-Q(bw_bank))fail("sound bank size");
  auto* dest=pcm[i]=make<int16_t>(e.frames+1);
  int at=0;
  for(const B* p=bw_bank+e.offset;at<e.frames;p+=1024){
   int sample=int16_t(p[0]|(p[1]<<8)),index=p[2];
   if(index>88)fail("sound bank step");
   dest[at++]=int16_t(sample);
   for(int j=0;j<2040&&at<e.frames;j++){
    int code=(p[4+j/2]>>(4*(j&1)))&15;
    int change=((2*(code&7)+1)*steps[index])>>3;
    sample+=code&8?-change:change;
    sample=sample>32767?32767:sample< -32768?-32768:sample;
    index+=shift[code&7];index=index<0?0:index>88?88:index;
    dest[at++]=int16_t(sample);
   }
  }
  dest[at]=dest[0];total+=at+1;
 }
 logline("AUDIO BANK clips=%d packed=%d decoded=%d",int(Total),int(Q(bw_bank_end)-Q(bw_bank)),total*2);
}
static float read(int id,float position){
 int i=int(position);const int16_t* a=pcm[id]+i;
 return (a[0]+(a[1]-a[0])*(position-i))*(1.f/32768);
}
// Audio-only choices. The history belongs to a family, not to a voice
// slot, so rapid events on different channels cannot repeat a take.
static int previous[Total];
static int choose(int first,int count=4){
 int next=int(roll()*(count-1));
 if(next>=previous[first])++next;
 previous[first]=next;
 return first+next;
}
struct Loop {
 float pos;
 float next(int id,float rate){
  float length=float(entries[id].frames);
  if(pos>=length)pos=0;
  float s=read(id,pos);
  pos+=rate*(2.f/3);
  if(pos>=length)pos-=length;
  return s;
 }
};
// Separate from gameplay randomness. Stagger simultaneous sources of the same kind.
static U layerSeed;
static float startFrame(int id){
 layerSeed=1664525u*layerSeed+1013904223u;
 return float(layerSeed>>16)*(1.f/65536)*entries[id].frames;
}
// Three overlapping recordings. Pitch correction is relative to the
// centre of each band, so an upshift unloads the high band smoothly.
struct Engine {
 Loop low,mid,high;
 float next(int first,float rev,float load){
  float v=clamp(rev+.08f*load,0,1);
  float a=low.next(first,.81f+.82f*rev);
  float b=mid.next(first+1,.62f+.77f*rev);
  float c=high.next(first+2,.51f+.66f*rev);
  float x=mn(1,2*v),y=mx(0,2*v-1);
  return a*__builtin_sqrtf(1-x)+b*__builtin_sqrtf(x-y)+c*__builtin_sqrtf(y);
 }
};
struct Layer {
 Loop a,b;float left,right,speed;
 void fill(float* l,float* r,int id,float gain,float rate,float width=.38f,float pan=0){
  if(gain<.00001f&&left+right<.00002f)return;
  if(!speed){speed=rate;a.pos=startFrame(id);b.pos=startFrame(id);}
  float pl=gain*__builtin_sqrtf(1-.9f*pan),pr=gain*__builtin_sqrtf(1+.9f*pan);
  for(int i=0;i<N;i++){
   speed+=(rate-speed)*.00046f;
   left+=(pl-left)*.00039f;right+=(pr-right)*.00039f;
   float u=a.next(id,speed),v=b.next(id,speed*1.0147f);
   l[i]+=left*(u+width*(v-u)*.32f);
   r[i]+=right*(u+width*(v-u));
  }
 }
};
}
