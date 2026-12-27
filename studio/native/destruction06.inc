// The sounds are prepared locally once. Each recording is an independently
// excited set of solids and noise bands. The live mixer does short interpolated
// reads, with no synthesis, file IO or memory allocation on impact.
namespace Rubble {
enum Sound { Stone,Brick,Earth,Wood,Metal,Pane,Slab,Shock,Strain,Rip,Grind,Flurry,Pass,Shards,Roll,Crackle,
 Mortar,Joists,AirRush,Gravel,Fender,Chassis,Pleat,Glazing,Bonnet,Rail,Kerb,Splinter,
 Plating,BreakingSea,Keel,WakeAir,Thump,Deluge,AirframeFold,Afterfall,
 Shot,Motor,Tone,Whirl,Boom,Horn,LongHorn,Brush,CrushBrick,CrushMetal,CrushConcrete,Count };
constexpr int versions=6;
struct Sample {float* wave;int frames,clip;};
static Sample bank[Count][versions];
static U state;
static float random01(){
 state^=state<<13;state^=state>>17;state^=state<<5;
 return float(state>>8)*(1.f/16777216.f);
}
static float range(float a,float b){return a+random01()*(b-a);}
static float white(){return 2.f*random01()-1.f;}
static float pole(float hz){return hz*TAU/(RATE+hz*TAU);}
struct Build {
 float* data;int size;
 // Short, differently damped modes for each actual chunk, with a random
 // excitation point. Higher modes die before the body of a broken block.
 void resonances(float at,float hz,float volume,float tail,int count,float ratio=1.6f){
  int offset=int(RATE*at);
  for(int k=0;k<count;k++){
   float f=hz*range(.83f,1.19f);
   if(f>13000)break;
   float loss=tail*range(.67f,1.21f);
   float r=decay(loss),w=f*TAU/RATE,c=cosf(w)*r,s=sinf(w)*r;
   float x=(random01()>.5f?volume:-volume)*range(.58f,1.1f),y=0;
   int end=offset+int(RATE*loss*6.f);if(end>size)end=size;
   for(int i=offset;i<end;i++){
    float v=c*x-s*y;y=s*x+c*y;x=v;data[i]+=y;
   }
   volume*=.82f;tail*=.84f;hz*=range(1.18f,ratio);
  }
 }
 // A pressure wave and its reflected/scattered returns have no fixed
 // note. Parallel low passes give each packet a prescribed frequency range.
 void packet(float at,float attack,float tail,float low,float high,float gain,float grit=.23f){
  float a=pole(low),b=pole(high),amp=gain*__builtin_sqrtf(2.f/b);
  float slow=0,fast=0,bottom=0,env=0,texture=0;
  float up=1.f/mx(1,attack*RATE),fall=decay(tail),mod=pole(range(12,64));
  int offset=int(RATE*at),end=offset+int(RATE*(attack+6.2f*tail));
  if(end>size)end=size;
  for(int i=offset;i<end;i++){
   float n=white()+white();
   fast+=(n-fast)*b;slow+=(fast-slow)*b;bottom+=(slow-bottom)*a;
   texture+=(white()-texture)*mod;
   float ripple=clamp(1.f+texture*grit*24.f,.13f,2.25f);
   data[i]+=(slow-bottom)*amp*env*ripple;
   if(env<1)env=mn(1,env+up);else amp*=fall;
  }
 }
 // Irregular first fractures and smaller, rapidly muted rebounds. Use an
 // independent time, surface, and set of partials for every constituent.
 void chip(Sound type,float at,float scale,float gain){
  float hz=type==Pane?1950:type==Metal?238:type==Wood?247:type==Brick?416:type==Earth?125:224;
  hz*=scale*range(.7f,1.36f);
  bool hard=type==Pane||type==Metal;
  float loss=(type==Pane?.017f:type==Metal?.042f:type==Wood?.023f:.012f)/scale;
  packet(at,.0003f,loss*.54f,hz*.52f,mn(11500,hz*range(3.1f,7.8f)),gain);
  if(type!=Earth)resonances(at,hz,gain*(hard?.58f:.46f),loss,hard?8:5,hard?1.72f:1.56f);
  if(type!=Pane)packet(at,.0006f,.019f/scale,70,590*scale,gain*.66f);
 }
 void bits(Sound type,int count,float after,float span,float amount,float scale=1.f){
  for(int i=0;i<count;i++){
   float u=(i+random01())/count,t=after+span*(.19f*u+.81f*u*u);
   float tune=scale*range(.64f,1.85f),level=amount*(1.f-.68f*u)*range(.22f,1.26f);
   chip(type,t,tune,level);
   if(i%3==0){
    float dt=range(.026f,.097f);
    chip(type,t+dt,tune*1.06f,level*.54f);
    chip(type,t+1.62f*dt,tune,level*.26f);
   }
  }
 }
 void body(float t,float size,float gain){
  float hz=range(63,116)/size;
  packet(t,.0014f,.031f*size,83,1170/size,gain*1.28f);
  packet(t+.001f,.0021f,.087f*size,38,312/size,gain*1.54f);
  packet(t+.006f,.007f,.19f*size,23,113/size,gain*2.15f);
  resonances(t,hz,gain*.42f,.047f*size,7);
 }
 void bend(float length,float gain,float tune){
  // Strain advances in little catches. Re-excite the same few modes of
  // the buckling member with increasing intensity, then let it spring free.
  float fundamental=range(58,81)*tune;
  for(float at=0;at<length;){
   float u=at/length,stress=mn(1,u*5+.1f)*(1-u*.65f);
   float f=fundamental*(1-.22f*u+.055f*white());
   float level=gain*stress*range(.46f,1.25f);
   resonances(at,f,level,.056f,7,1.76f);
   packet(at,.003f,.034f,120,1270,level*1.35f);
   at+=range(.014f,.079f)*(1.3f-u);
  }
 }
 // A vibrating sheet slips and catches on a buckled seam. Vary the
 // intervals of the excitations instead of sweeping a clean pitched tone.
 void buckle(float duration,float pitch,float gain){
  float span=range(69,98)*pitch;
  for(int k=0;k<4;k++){
   float hz=span*range(.93f,1.08f),a=0,b=0,v=0,noise=0,slip=0;
   float c=2.f*sinf(.5f*TAU*hz/RATE),wear=.028f+.006f*k;
   int n=int(duration*RATE);if(n>size)n=size;
   for(int i=0;i<n;i++){
    float t=float(i)/n;noise+=(white()-noise)*.0028f;
    v+=range(.78f,1.23f)*.00255f*(1.45f-t+noise*4);
    slip*=.965f;
    if(v>1){slip=range(.41f,1.31f);v-=1;}
    float w=c*(1.05f-.185f*t+.4f*noise);
    b+=w*(white()*slip-a-wear*b);a+=b*w;
    data[i]+=a*gain*mn(1.f,t*16)*mn(1.f,(1-t)*4);
   }
   span*=range(1.43f,1.87f);gain*=.79f;
  }
 }
 #include "street_waves.inc"
 #include "sound_layers.inc"
 void create(Sound type){
  switch(type){
   case AirframeFold:case Afterfall:
   case Plating:case BreakingSea:case Keel:case WakeAir:case Thump:case Deluge:
    effects(type);break;
   case Fender:case Chassis:case Pleat:case Glazing:case Bonnet:case Rail:case Kerb:case Splinter:
    coach(type);break;
   case Stone:case Brick:case Earth:case Wood:case Metal:{
    float pitch=type==Earth?.66f:type==Metal?.83f:type==Brick?1.39f:1.f;
    body(0,range(.43f,.69f)/pitch,type==Brick?.39f:type==Metal?.37f:.77f);
    chip(type,0,.66f,1.62f);
    if(type==Wood||type==Metal)resonances(.002f,type==Wood?164:345,1.54f,type==Wood?.042f:.115f,9);
    if(type==Earth)packet(.006f,.008f,.078f,44,804,1.5f);
    if(type==Stone||type==Brick)packet(.013f,.006f,.074f,350,2830,.69f,.86f);
    bits(type,type==Earth?10:19,.006f,range(.23f,.43f),.72f,pitch);
    break;
   }
   case Pane:
    body(0,.34f,.68f);packet(0,.001f,.059f,780,5400,1.06f,.84f);
    bits(Pane,64,.002f,.64f,.52f);bits(Brick,8,.01f,.48f,.37f);break;
   case Shock:
    body(0,1.48f,1.48f);
    packet(.001f,.0006f,.044f,136,3510,1.62f);
    packet(.007f,.011f,.44f,22,74,2.86f);
    packet(.027f,.045f,.32f,48,211,1.47f);
    packet(.063f,.067f,.25f,134,902,.83f,.72f);
    for(int i=0;i<6;i++)body(range(.027f,.42f),range(.72f,1.51f),range(.13f,.46f));
    break;
   case Slab:
    body(0,range(.94f,1.47f),1.02f);
    packet(.004f,.001f,.058f,190,2440,1.17f);
    packet(.009f,.015f,.204f,90,646,.83f,.78f);
    packet(.058f,.025f,.31f,26,122,1.65f,.52f);
    for(int i=0;i<5;i++)body(range(.014f,.31f),range(.49f,.93f),range(.14f,.53f));
    bits(Stone,44,.013f,.74f,.63f);bits(Brick,19,.005f,.42f,.42f);break;
   case Strain:
    buckle(.91f,1.68f,5.11f);bend(.84f,.65f,.96f);packet(.036f,.09f,.36f,48,233,1.83f,.56f);
    packet(.076f,.086f,.19f,175,575,1.3f,.83f);
    bits(Wood,15,.072f,.53f,.46f);break;
   case Rip:
    body(0,.58f,.55f);buckle(.46f,3.65f,6.73f);bend(.34f,.75f,1.66f);
    resonances(.004f,423,1.45f,.091f,11,1.62f);
    for(int i=0;i<8;i++){
     float t=range(.005f,.29f);
     packet(t,.0009f,range(.01f,.046f),274,range(1050,4210),range(.51f,1.19f),.78f);
     chip(Metal,t,range(.56f,1.11f),.83f);
    }
    bits(Metal,15,.014f,.43f,.63f);break;
   case Grind:
    packet(0,.012f,.24f,73,511,1.4f,.74f);
    packet(.008f,.04f,.16f,291,1951,.91f,1.08f);
    bits(Metal,20,.005f,.36f,.44f);bits(Stone,33,.017f,.46f,.72f);break;
   case Flurry:
    packet(.003f,.038f,.22f,93,782,.92f,.88f);
    bits(Stone,61,.005f,.92f,.86f);bits(Brick,38,.03f,.77f,.73f);
    bits(Earth,16,.046f,.72f,.93f,.77f);break;
   case Shards:
    // A spray of grit and hard edges, without pitching the entire wall.
    // Use separate fragments for light returns and for the last bounce.
    for(int i=0;i<39;i++){
     float t=random01(),when=.004f+.58f*t*t;
     float amp=(1.f-.77f*t)*range(.42f,1.39f);
     float hz=range(480,2880);
     packet(when,.00025f,range(.002f,.009f),hz*.42f,hz*2.7f,amp,.41f);
     resonances(when,hz*.49f,amp*.53f,range(.005f,.019f),6,1.9f);
    }
    break;
   case Roll:
    // Low, diffuse air displacement between floor strikes.
    packet(0,.094f,.52f,22,96,2.5f,.51f);
    packet(.045f,.076f,.45f,61,353,1.32f,.63f);
    packet(.012f,.17f,.26f,272,1920,.48f,.97f);
    for(int i=0;i<13;i++){
     float t=range(.05f,.92f);
     packet(t,.012f,.14f,46,range(176,515),.57f,.72f);
    }
    bits(Brick,59,.026f,.94f,.51f);break;
   case Pass:
    packet(0,.071f,.068f,187,1690,.83f,.2f);
    packet(.03f,.051f,.047f,94,547,1.25f,.22f);break;
   case Mortar:
    // A short advancing line of brittle cracks before a bearing parts.
    for(int k=0;k<8;k++){
     float u=k/8.f,t=.148f*u*u;
     packet(t,.00035f,.008f,425,4850,.41f+.45f*u);
     resonances(t,range(311,580),.79f,.018f,5);
    }
    packet(.026f,.004f,.077f,74,332,.92f,.74f);bits(Brick,13,.13f,.34f,.52f,1.16f);break;
   case Joists:
    bend(.39f,.55f,1.34f);
    for(int j=0;j<4;j++){
     float at=.039f+.082f*j+range(0,.035f);
     chip(Wood,at,range(.5f,.95f),1.31f);
     packet(at,.00037f,.041f,173,2370,.93f,.79f);
     resonances(at,range(63,130),1.12f,.057f,8);
    }
    bits(Wood,23,.093f,.51f,.51f);break;
   case AirRush:
    // Displaced air and grit travelling down the elevation before impact.
    packet(0,.139f,.21f,34,162,1.42f,.67f);
    packet(.028f,.091f,.16f,173,813,.86f,.41f);
    packet(.049f,.16f,.2f,879,4250,.28f,.73f);
    bits(Brick,24,.035f,.36f,.22f,1.49f);break;
   case Gravel:
    for(int k=0;k<16;k++){
     float t=range(.001f,.51f),pitch=range(1.28f,2.92f);
     for(int j=0;j<3;j++){
      chip(Brick,t,pitch,(.53f-.17f*j)*(1-t));
      t+=range(.025f,.058f)/(j+1);
     }
    }
    packet(.007f,.034f,.22f,422,3450,.18f,.93f);break;
   case Crackle:
    // Persistent fire: low roar bed under irregular wood pops. Pops are
    // short resonant chips at random offsets, never a steady loop tone.
    packet(0,.16f,.62f,42,420,1.15f,.62f);
    packet(.05f,.22f,.55f,180,1500,.5f,.9f);
    for(int i=0;i<46;i++){
     float t=range(.01f,1.55f);
     chip(Wood,t,range(1.5f,3.4f),range(.18f,.72f));
     if(i%4==0)packet(t,.0004f,range(.004f,.012f),900,5200,range(.2f,.5f),.8f);
    }
    bits(Wood,12,.08f,1.2f,.3f,1.7f);break;
   case Shot:
    // Crack of the round, the bolt slamming home and a short street echo.
    packet(0,.00015f,.0045f,1500,11500,2.9f,.2f);packet(.0004f,.0008f,.021f,210,3100,2.6f);
    packet(.001f,.002f,.046f,58,330,2.5f);packet(.036f,.0004f,.007f,900,5200,.52f);
    resonances(.037f,1240,.16f,.008f,4);packet(.052f,.02f,.11f,120,1300,.36f,.6f);break;
   case Motor:
    // The launch charge, then the motor tearing away down the street.
    packet(0,.0005f,.03f,160,4600,2.3f);packet(.002f,.006f,.16f,30,170,2.6f);
    packet(.03f,.05f,.34f,240,2600,1.7f,1.1f);packet(.10f,.16f,.42f,700,6200,1.05f,.8f);packet(.05f,.10f,.36f,60,420,1.3f,.7f);break;
   case Tone:
    // Two keyed pips from the firing unit.
    for(int k=0;k<2;k++){int at=int(RATE*(.004f+.085f*k)),n=int(RATE*.052f);
     for(int i=0;i<n&&at+i<size;i++){float t=float(i)/n;data[at+i]+=.8f*mn(1,mn(t*18,(1-t)*18))*(sinf(TAU*2350*i/RATE)+.22f*sinf(TAU*7050*i/RATE));}}
    packet(0,.0003f,.004f,900,5200,.7f);break;
   case Whirl:
    packet(0,.085f,.055f,170,980,1.2f,.35f);packet(.04f,.06f,.04f,620,2600,.5f,.3f);break;
   case Boom:
    // Pressure front, a deep body and rubble-filled returns off the walls.
    packet(0,.0004f,.028f,240,6800,2.6f);packet(.002f,.004f,.12f,34,420,3.2f);
    packet(.008f,.012f,.62f,17,66,4.6f);packet(.05f,.05f,.55f,44,240,2.2f,.8f);
    packet(.16f,.09f,.62f,80,720,1.0f,1.1f);packet(.38f,.16f,.7f,36,300,.9f,.9f);
    for(int i=0;i<4;i++)body(range(.01f,.3f),range(1.1f,1.9f),range(.3f,.7f));
    bits(Stone,46,.18f,1.7f,.34f);break;
   case Brush:
    packet(0,.016f,.104f,250,1900,.67f,.91f);
    for(int j=0;j<43;j++){
     float t=range(0,.31f);
     packet(t,.002f,.019f,1100,range(3400,10400),range(.19f,.68f)*(1-2*t),.74f);
     if(j%11==0)chip(Wood,t,range(1.7f,3.2f),.24f);
    }
    break;
   case Horn:case LongHorn:{
    // A ship's whistle: three reeds a little out of tune, with air in it.
    const float on=type==Horn?.72f:3.7f;const int n=int(RATE*on);constexpr float reeds[]={138.6f,174.6f,207.7f};
    for(int i=0;i<n&&i<size;i++){float t=float(i)/RATE,env=mn(1,t*14)*mn(1,(on-t)*9),y=0;
     for(float f:reeds)for(int h=1;h<7;h++)y+=sinf(TAU*f*h*t+.6f*h)*(h==1?.6f:h==2?1.f:.62f/h);
     data[i]+=env*y*.3f*(1+.05f*sinf(TAU*21*t));}
    packet(0,.03f,on*.7f,400,2600,.35f,.8f);break;}
   default: break;
  }
  // Equalise by the loudest short interval. Leave dynamic range within a
  // sound, and ramp both ends to zero even on a truncated decay.
  float energy=0,peak=0,hp=0;
  for(int i=0;i<size;i++){
   float y=data[i];hp+=(y-hp)*.00265f;y-=hp;
   data[i]=y*mn(1.f,i/14.f)*mn(1.f,(size-1-i)/1800.f);
   energy+=(y*y-energy)*.00122f;peak=mx(peak,energy);
  }
  float scale=.36f/__builtin_sqrtf(mx(.00001f,peak));
  for(int i=0;i<size;i++){
   float x=data[i]*scale;data[i]=x/__builtin_sqrtf(1.f+.25f*x*x);
  }
 }
};
// Recorded families share decoded samples. No per-voice allocation.
// Each contact still has its own spatial path, scatter and physical timing.
static int recording(Sound type){
 using namespace BedAudio;
 switch(type){
  case Stone:case Brick:case Mortar:case Kerb:return Masonry0;
  case Flurry:case Earth:case Gravel:case Roll:case Brush:return Gravel0;
  case Shards:return GlassBits0;
  case Slab:case Afterfall:return Slab0;
  case Metal:case Rail:case Plating:case Bonnet:case Pleat:return Plate0;
  case Pane:case Glazing:return Pane0;
  case Wood:case Joists:case Splinter:return Timber0;
  case Shock:return Fracture0;
  case Strain:case Keel:return Splitting0;
  case AirframeFold:case Rip:return RipSteel0;
  case Grind:return Rake0;
  case Chassis:case Fender:return Body0;
  case Thump:return SoftHit0;
  case Deluge:case BreakingSea:return Splash0;
  case Whirl:case Pass:case AirRush:case WakeAir:return Air0;
  case Tone:return Key0;
  case Horn:return Steam0;
  case LongHorn:return Ship0;
  case Motor:return Launch0;
  case Crackle:return Fire0;
  case Boom:return Blast0;
  case Shot:return Shot0;
  case CrushBrick:return CrushBrick0;
  case CrushMetal:return CrushMetal0;
  case CrushConcrete:return CrushConcrete0;
  default:return -1;
 }
}
static void prepare(){
 static bool initialized;
 if(initialized)return;
 initialized=true;
 state=0x16b86a79u;
 constexpr float lengths[Count]={.73f,.71f,.76f,.68f,.84f,.86f,1.63f,2.32f,1.55f,.94f,1.14f,1.26f,.46f,.75f,2.55f,1.9f,
  .68f,.97f,1.05f,.93f,.39f,.72f,.82f,1.28f,.97f,1.04f,.49f,.82f,
  1.34f,1.83f,2.42f,.54f,1.21f,2.23f,1.42f,3.27f,.42f,1.62f,.22f,.38f,2.9f,.95f,4.1f,.66f};
 for(int i=0;i<Count;i++)for(auto& sample:bank[i]){
  int family=recording(Sound(i));
  if((mapMode&&family>=0)||i>=CrushBrick){
   sample.clip=family+int(&sample-bank[i])%4;
   sample.frames=BedAudio::entries[sample.clip].frames;
   continue;
  }
  sample.frames=int(lengths[i]*RATE);sample.wave=make<float>(sample.frames+1);
  Build{sample.wave,sample.frames}.create(Sound(i));

 }
}
// Dedicated heavy slots mean a shower of small fragments can never hide
// the first structural failure, a floor arriving or an aircraft impact.
// Scope obstruction to layers originating from this one event.
static bool obstruct;
struct SourcePath {
 bool old;
 SourcePath(bool wall):old(obstruct){obstruct=wall;}
 ~SourcePath(){obstruct=old;}
};
struct Channel {
 const Sample* sample;
 V pos,motion;
 float index,ratio,gain,left,right,filter,priority,spliceL,spliceR;
 int wait;
 bool heavy,blocked;
 void start(Sound type,V at,float amplitude,float after,float pitch,float score,bool large,V velocity){
  if(sample){spliceL+=filter*left;spliceR+=filter*right;}
  int first=recording(type);
  static int last[Count];
  int pick;
  if(!bank[type][0].wave)pick=BedAudio::choose(first)-first;
  else{pick=int(roll()*(versions-1));if(pick>=last[type])++pick;last[type]=pick;}
  sample=&bank[type][pick];pos=at;motion=velocity;
  index=filter=left=right=0;
  wait=int((len(view.eye-at)/343.f+after)*RATE);
  blocked=obstruct;gain=amplitude*(blocked?.48f:1.f)*(.94f+.12f*roll());ratio=pitch*(.946f+.108f*roll())*(sample->wave?1.f:2.f/3);priority=score;heavy=large;
 }
 void render(float* l,float* r){
  if(!sample)return;
  if(spliceL||spliceR){
   for(int j=0;j<96;j++){float x=1.f-j*(1.f/96.f);l[j]+=spliceL*x;r[j]+=spliceR*x;}
   spliceL=spliceR=0;
  }
  if(wait>=N){wait-=N;return;}
  V v=pos-view.eye;
  float distance=mx(.5f,len(v)),pan=clamp(dot(v,view.right)/distance,-1,1);
  float back=clamp(-dot(v,view.dir)/distance,0,1);
  float amp=gain*(1-.21f*back)/(1+distance*(heavy?.014f:.031f)+distance*distance*.000025f);
  float a=amp*__builtin_sqrtf(.5f-.424f*pan),b=amp*__builtin_sqrtf(.5f+.424f*pan);
  if(index==0){left=a;right=b;}
  float dl=(a-left)/(N-wait),dr=(b-right)/(N-wait);
  float smooth=.95f/(1.f+.011f*distance+.48f*back+(blocked?4.3f:0));
  float step=ratio*clamp(1-dot(motion,v)/(distance*343.f),.71f,1.29f);
  for(int j=wait;j<N;j++){
   int i=int(index);
   if(i>=sample->frames){sample=nullptr;break;}
   const float* x=sample->wave;
   float input=x?x[i]+(index-i)*(x[i+1]-x[i]):BedAudio::read(sample->clip,index);
   float y=approach(filter,input,smooth);
   l[j]+=y*left;r[j]+=y*right;left+=dl;right+=dr;index+=step;
  }
  pos+=motion*((N-wait)*SEC);wait=0;priority*=.941f;
 }
};
static Channel channels[VOICES];
static int started[Count],dropped,blocking[9];
static int dropCount,slams,largest,rolling,heavyDrops;static float peakEnergy;
static Sound surface(int mat){
 constexpr Sound types[]={Stone,Earth,Brick,Metal,Pane,Wood};
 return types[Phys::LandingSound::family(mat)];
}
// Destruction audio material layers (item 5): a primary impact plus a
// quieter, slightly delayed secondary that carries the material's tail —
// brick sheds stone grit, wood splinters, glass showers shards, metal
// grinds, earth thuds. Menu toggle: Rubble::layered (default on).
static bool layered=true;
struct Layer {Sound sound;float gain,delay,pitch;};
static Layer layerFor(Sound primary){
 switch(primary){
  case Brick:return {Gravel,.42f,.03f,1.15f};
  case Stone:return {Flurry,.36f,.045f,.9f};
  case Wood:return {Splinter,.5f,.018f,.72f};
  case Pane:return {Shards,.55f,.025f,1.35f};
  case Metal:return {Grind,.34f,.05f,1.1f};
  case Earth:return {Stone,.3f,.04f,.62f};
  case Slab:return {Flurry,.44f,.06f,.85f};
  default:return {primary,0.f,0.f,1.f};
 }
}
static bool play(Sound id,V p,float gain,float delay=0,float pitch=1,bool heavy=false,V motion={}){
 float d=len(p-view.eye);if(d>490||gain<.006f)return false;
 float rank=gain/(1+d*.026f);
 Channel* slot=nullptr;
 for(int j=heavy?0:18;j<(heavy?18:VOICES);j++){
  auto& c=channels[j];
  if(!c.sample){slot=&c;break;}
  if((c.index>RATE*.083f||c.priority<.15f*rank)&&c.priority<rank*.82f&&(!slot||slot->priority>c.priority))slot=&c;
 }
 if(!slot){++dropped;if(heavy)++heavyDrops;return false;}
 slot->start(id,p,gain,delay,pitch,rank,heavy,motion);
 ++started[id];return true;
}
struct Arrival {
 Phys::LandingSound loud;
 float score;
 int hold;
 void offer(const Phys::LandingSound& s,float dist){
  if(dist>440)return;
  float weight=__builtin_sqrtf(s.energy)/(1+.026f*dist);
  if(weight>score){loud=s;score=weight;}
 }
 void advance(){
  if(hold>0){--hold;return;}
  if(!loud.count)return;
  SourcePath path(loud.blocked);
  V p=loud.at;
  float energy=loud.energy;
  bool heavy=energy>820.f||loud.peak>490.f;
  float size=__builtin_sqrtf(energy/(energy+1550.f));
  float tune=1.16f-.34f*size;
  Sound kind=surface(loud.material);
  bool masonry=kind==Brick||kind==Stone;
  if(!rolling&&masonry&&energy>600.f&&loud.count>8){
   play(Roll,p,.49f+.61f*size,0,tune,true);
   rolling=24+int(roll()*22);
   if(mapMode&&heavy&&layered&&loud.count>12)play(Afterfall,p,.32f*size,.19f,tune);
  }
  if(heavy){
   // Reserve concrete slab impacts for actual masonry. Heavy objects
   // retain the material that contributed the most energy to the fall.
   Sound strike=masonry?Slab:kind==Wood?Joists:kind==Metal?Strain:kind==Pane?Glazing:Thump;
   float gain=(.15f+.74f*size)*(.49f+.8f*roll());
   if(play(strike,p,gain*(kind==Pane?.54f:1.f),0,tune,true))++slams;
   if(loud.count>3){
    Sound pieces=masonry?(roll()>.48f?Flurry:Gravel):kind==Wood?Splinter:
                  kind==Metal?Grind:kind==Pane?Shards:Gravel;
    play(pieces,p+view.right*((roll()-.5f)*16),(.18f+.39f*size)*(masonry?1.f:.58f),.023f+.071f*roll(),tune);
   }
  }
  float intensity=__builtin_sqrtf(energy/(energy+68.f));
  if(kind==Pane&&loud.count>4&&!heavy)kind=Shards;
  // A small landing is quieter, but still sounds like its source.
  float level=kind==Pane?.13f:kind==Metal?.31f:kind==Shards?.29f:.34f;
  play(kind,p,level*intensity,heavy?.018f:0,1.2f-.35f*intensity);
  if(layered){
   // Keep the strongest contrasting material audible under the main
   // arrival. Never duplicate a surface shared by two material codes.
   Sound other=surface(loud.secondMaterial);
   if(loud.secondPeak>0&&other!=surface(loud.material)){
    float amount=__builtin_sqrtf(loud.secondPeak/(loud.secondPeak+68.f));
    play(other,p,(other==Pane?.10f:.18f)*amount,heavy?.032f:.014f,1.22f-.31f*amount);
   }
   Layer layer=layerFor(kind);
   if(layer.gain>0)play(layer.sound,p+view.right*((roll()-.5f)*5.f),
     level*intensity*layer.gain,(heavy?.018f:0)+layer.delay,
     (1.2f-.35f*intensity)*layer.pitch);
  }
  hold=mapMode?(heavy?7:4)+int(roll()*6):(heavy?14:6)+int(roll()*(heavy?25:12));
  loud={};score=0;
 }
};
static Arrival impacts[8];
static void take(const Phys::LandingSound& s){
 V v=s.at-view.eye;float d=len(v);
 if(d>440)return;
 dropCount+=s.count;if(s.count>largest)largest=s.count;
 peakEnergy=mx(peakEnergy,s.energy);
 int sector=dot(v,view.right)<0?0:1;
 if(mapMode)sector+=(dot(v,view.dir)<0?2:0)+(d>36?4:0);
 impacts[sector].offer(s,d);
}
static void silence(){
 memset(channels,0,sizeof channels);rolling=0;
 memset(blocking,0,sizeof blocking);memset(impacts,0,sizeof impacts);
}
static void reset(){
 memset(started,0,sizeof started);
 peakEnergy=0;dropCount=slams=largest=dropped=heavyDrops=0;
}
static void run(float* l,float* r){
 if(rolling)--rolling;
 for(int& n:blocking)if(n)--n;
 for(auto& group:impacts)group.advance();
 for(auto& c:channels)c.render(l,r);
}
}
static int cooldown[KindCount],accepted[KindCount];
#include "street_impacts.inc"
static void accent(Kind kind,const Signal& s){
 using namespace Rubble;
 SourcePath path(s.blocked);
  static constexpr int spacing[KindCount]={9,23,27,13,18,24,12,35,21,27,54,11,26,18,15,0,11,74,4,14,7,12,8,6,20};
 if(kind==StreetContact){if(s.power>0)StreetImpact::contact(s);return;}
 float d=len(view.eye-s.p);
 if(s.power<=0||cooldown[kind]>0||d>490)return;
 float strength=clamp(s.power,.055f,1.f),tune=1.12f-.17f*strength;
 float side=roll()<.5f?-1.f:1.f;
 int starts=0;
 auto emit=[&](Sound type,float gain,float after=0,float pitch=1.f,float spread=0.f,bool heavy=false,V motion=V{}){
  V pos=s.p+view.right*(spread*side);
  starts+=play(type,pos,gain*strength,after,pitch*tune,heavy,motion);
 };
 switch(kind){
  case HullImpact:case HullSplit:{
   bool split=kind==HullSplit;
   float root=__builtin_sqrtf(mx(1,s.v.x)),size=root/(root+13);
   float pitch=1.22f-.47f*size,spread=1.46f+5.38f*size;
   if(split){
    // A long tear crosses the hull and ends in two different splashes.
    emit(Keel,1.11f,0,pitch,0,true);
    emit(Rip,.41f,.091f,pitch*.74f,-spread);
    emit(Plating,.44f,.291f,pitch*.77f,spread,true);
    emit(BreakingSea,.61f,.392f,pitch,-spread);
    emit(BreakingSea,.46f,.68f,pitch*.91f,spread);
   }else{
    emit(Plating,.89f,0,pitch,0,true);
    emit(BreakingSea,.46f,.049f,pitch,-spread*.42f);
    if(strength>.43f)emit(Thump,.33f,.014f,pitch*.81f,spread*.31f);
   }
   break;}
  case GunShot:starts+=play(Shot,s.p,1.05f*strength,0,.97f+.06f*roll(),true);break;
  case RocketFire:starts+=play(Motor,s.p,(mapMode?1.31f:1.5f)*strength,0,.96f+.08f*roll(),true);starts+=play(Thump,s.p,mapMode?.31f*strength:.5f,.004f,1.2f,true);break;
  case FlakShot:starts+=play(Shot,s.p,1.25f*strength,0,.58f+.04f*roll(),true);starts+=play(Thump,s.p,.62f*strength,.002f,1.5f,true);break;
  case MissileRun:if(mapMode)break; // Scene tracks continuous exhaust.
   starts+=play(Motor,s.p,.42f*strength,0,.62f+.05f*roll(),true);break;
  case ChargeSet:starts+=play(Tone,s.p,.5f*strength,0,1);break;
  case TrainHorn:starts+=play(Horn,s.p,1.03f*strength,0,mapMode?.97f:2.02f,true);starts+=play(Horn,s.p,.94f*strength,.39f,mapMode?.81f:1.6f,true);break;
  case ShipAlarm:starts+=play(s.material?LongHorn:Horn,s.p,1.3f*strength,0,1,true);break;
  case HammerSwing:starts+=play(Whirl,s.p,.8f*strength,0,.92f+.16f*roll());break;
  case HammerHit:{
   Sound face=surface(s.material);
   emit(Thump,face==Pane?.12f:.33f,0,1.16f,0,true);
   emit(face,face==Pane?.48f:.81f,.002f,1.17f);
   break;}
  case BigBlast:starts+=play(Boom,s.p,1.9f*strength,0,.93f+.14f*roll(),true);starts+=play(Flurry,s.p,.6f,.34f,.9f);break;
  case Burst:
   emit(Shock,1.02f,0,1.14f,0,true);
   emit(Thump,.53f,.007f,.86f,0,true);
   emit(Shards,.53f,.026f,1.22f,-1.53f);emit(Flurry,.55f,.068f,1.07f,2.4f);break;
  case CarCrash:
   if(mapMode)emit(CrushMetal,.96f,0,.94f,0,true);
   emit(Chassis,mapMode?.52f:.91f,0,1.02f,0,true);emit(Pleat,.71f,.006f,1.14f);
   emit(Pane,.32f,.021f,1,-2);emit(Grind,.34f,.11f,.95f,2);break;
  case PlaneCrash:{
   // Ground contact stays at the impact. Panels and the grinding fuselage
   // carry on downrange, with the usual Doppler and distance loss.
   bool soil=s.material==1,air=s.material==4;
   V track=s.v;if(!air)track.y=0;
   V trail=track*mn(.29f,34.f/mx(1,len(track)));
   float severe=clamp((strength-.32f)*1.8f,0,1);
   if(mapMode){
    emit(CrushMetal,.84f+.36f*severe,.013f,.68f,1.4f,true,trail*.37f);
    emit(Shock,.47f+.29f*severe,0,.91f,0,true);
   }else emit(Shock,.91f+.61f*severe,0,.87f,0,true);
   emit(AirframeFold,mapMode?.46f:1.19f,.009f,1.06f,1.2f,true,trail*.31f);
   if(!air)emit(soil?Earth:Slab,soil?.96f:.88f,.017f,soil?.73f:1.12f,-2);
   emit(Rip,.76f,.039f,1.17f,2.3f,false,trail);
   emit(Strain,.46f+.42f*severe,.098f,.94f,-3,false,trail*.51f);
   if(severe>0)emit(Pane,.39f*severe,.037f,.96f,3.4f);
   if(!air)emit(soil?Gravel:Grind,soil?.57f:.71f,.13f,.81f,2,false,trail*.72f);
   emit(Shards,.61f,.196f,1.09f,4,false,trail*.93f);
   if(severe>0)emit(air?Metal:soil?Earth:Flurry,.62f*severe,.33f,.79f,-4,false,trail*.26f);
   break;}
  case Tear:emit(Rip,.74f);emit(Metal,.31f,.026f,.75f,2);emit(Pleat,.18f,.095f,.83f,-1.27f);break;
  case Scrape:emit(Grind,.53f,0,.88f);emit(Rail,.19f,.053f,1.04f,.78f);break;
  case Collapse:{
   if(mapMode){
    // A release is not a landing. The solver schedules the heavy impact.
    emit(AirRush,.43f,0,.84f);
    emit(Strain,.53f,.007f,.72f,-1.7f);
    emit(Joists,.42f,.117f,.87f,1.3f);
    emit(Mortar,.32f,.024f,1.07f,1.3f);
    break;
   }
   // The support lets go first. Separate the floor strike from the
   // strain, then let lighter material settle across the site.
   float spread=1.8f+4.3f*strength,drop=.093f+.126f*strength;
   emit(Strain,1.14f,0,.97f,0,true);emit(Stone,.69f,.011f,.74f,-2);
   emit(Shards,.52f,.057f,1.08f,-spread*.65f);
   emit(AirRush,.53f,.036f,.86f,spread*.52f);
   emit(Slab,1.f,drop,.81f,0,true);
   emit(Deluge,.73f,drop+.089f,.88f,-spread*.79f);
   if(layered&&strength>.48f)emit(Afterfall,.48f,drop+.29f,.94f,spread);
   break;}
  case Flyby:
   emit(Pass,.27f,0,s.material==5?1.43f:.9f,0,false,s.v);
   if(s.material!=5)emit(WakeAir,.26f,.026f,.93f,.56f,false,s.v);
   break;
  case Bend:emit(Strain,.83f,0,.95f);emit(Grind,.21f,.071f,.91f);break;
  case Settle:{
   Sound primary=surface(s.material);
   emit(primary,s.material==5?.081f:.18f,.04f,1.32f,1.44f);
   if(layered){Layer layer=layerFor(primary);
    if(layer.gain>0)emit(layer.sound,.18f*layer.gain,.04f+layer.delay,
      1.32f*layer.pitch,-1.44f);}
   break;}
  case Tinkle:
   emit(Pane,.34f);
   if(layered)emit(Shards,.16f,.03f,1.4f,1.2f);
   break;
  case Fire:
   emit(Crackle,mapMode?.28f:.62f,0,.92f,0,false);
   if(layered)emit(Wood,.14f,.12f,.8f,2.2f);
   break;
  case BearingCrack:case BeamShear:{
   Sound base=surface(s.material);
   bool shear=kind==BeamShear;
   Sound snap=base==Metal?(shear?Rip:Strain):base==Wood?(shear?Joists:Splinter):
              base==Pane?Pane:base==Earth?Earth:Mortar;
   emit(snap,shear?.78f:.84f,shear?.016f:0,shear?.91f:1.04f,0,true);
   if(shear)emit(base==Pane?Shards:base,.38f,.105f,.84f,-1.4f);
   else if(base==Metal)emit(Metal,.42f,.037f,.82f,1.5f);
   break;}
  case FallRush:
   emit(AirRush,.64f,0,.92f,0,false,s.v);
   emit(surface(s.material),.17f,.063f,1.1f,-.54f,false,s.v*.53f);break;
  case RubbleTail:
   emit(Gravel,.39f,0,1.03f,.39f);
   if(s.material==4||s.material==5||s.material==6)emit(surface(s.material),.17f,.046f,1.28f,-.72f);
   break;
  default:break;
 }
 if(starts){++accepted[kind];cooldown[kind]=spacing[kind];}
}

