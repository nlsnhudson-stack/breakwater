// Lamps cast real shadows. Each nearby fitting owns one layer of a depth
// array, seen straight down through a wide lens. A layer is drawn again only
// when something under that lamp changes, so a quiet street costs nothing.
// Light above or beside the lens still uses the voxel volume.
namespace LampShadow {
using namespace GPU;
constexpr int EDGE=1024,EACH=12,LAYERS=2*EACH,CASTERS=14000,LOOSE=2600;
constexpr U STACK=0x8c1a;
constexpr float LENS=2.6f,FAR=15.f;
struct Slot {
 V p;float below,reach;
 U vao,stream;int statics;U motion;
 int cuts,fronts,bodies,doors;U used;bool drawn;
};
static Slot slots[LAYERS];
static U depth,buffers[LAYERS],dynVao,dynStream,stamp;
static Draw *scratch,*loose[LAYERS];
static int looseN[LAYERS],redraws,active,first;
static bool enabled=true;
static void instances(U& vao,U& stream){
 GenVertexArrays(1,&vao);BindVertexArray(vao);
 GenBuffers(1,&stream);BindBuffer(ARRAY,stream);
 attribute(0,3,sizeof(Draw),0);attribute(1,3,sizeof(Draw),12);
 attribute(2,2,sizeof(Draw),24,true);attribute(3,2,sizeof(Draw),32);
 BindBuffer(ELEMENTS,indices);
}
static void reset(){for(auto& s:slots){s.drawn=false;s.p={1.e8f,0,0};s.used=0;s.cuts=-1;}}
static bool init(){
 if(opt("--no-lamp-shadows")){enabled=false;}
 GenTextures(1,&depth);ActiveTexture(T0+11);BindTexture(STACK,depth);
 TexParameteri(STACK,0x2800,0x2601);TexParameteri(STACK,0x2801,0x2601);
 TexParameteri(STACK,0x2802,0x812f);TexParameteri(STACK,0x2803,0x812f);
 TexParameteri(STACK,0x884c,0x884e);TexParameteri(STACK,0x884d,0x0203);
 TexImage3D(STACK,0,0x81a6,EDGE,EDGE,LAYERS,0,0x1902,UINT32,nullptr);
 GenFramebuffers(LAYERS,buffers);
 for(int i=0;i<LAYERS;i++){
  BindFramebuffer(FB,buffers[i]);FramebufferTextureLayer(FB,DEPTH,depth,0,i);
  DrawBuffer(0);ReadBuffer(0);
  if(CheckFramebufferStatus(FB)!=0x8cd5){logline("Lamp shadow layer %d incomplete",i);return false;}
 }
 BindFramebuffer(FB,0);
 for(auto& s:slots)instances(s.vao,s.stream);
 instances(dynVao,dynStream);
 scratch=make<Draw>(CASTERS);for(auto& l:loose)l=make<Draw>(LOOSE);
 ActiveTexture(T0);reset();return true;
}
static U digest(U h,const void* data,size_t bytes){
 auto p=(const U*)data;for(size_t i=0;i<bytes/4;i++)h=(h^p[i])*16777619u;return h;
}
// Assign the brightest fittings to layers. A lamp keeps its layer for as
// long as it stays in the list, whatever its place in the order.
static void choose(){
 ++stamp;active=0;
 // Each player keeps a separate set of layers in split screen.
 first=viewLeft?EACH:0;
 for(auto& t:lighting.lampTile)t={};
 if(!enabled)return;
 int want[LAMPS],n=0;
 for(int j=0;j<nearLamps&&n<EACH;j++){
  const Scaled& l=lighting.lamps[j*2];float role=lighting.lamps[j*2+1].w;
  if(role<0||role>2.5f||l.w<.05f)continue;
  want[n++]=j;
  for(int i=first;i<first+EACH;i++)if(len(slots[i].p-l.xyz)<.004f){slots[i].used=stamp;break;}
 }
 for(int k=0;k<n;k++){
  int j=want[k],at=-1;const Scaled& l=lighting.lamps[j*2];float role=lighting.lamps[j*2+1].w;
  for(int i=first;i<first+EACH;i++)if(slots[i].used==stamp&&len(slots[i].p-l.xyz)<.004f){at=i;break;}
  if(at<0){
   for(int i=first;i<first+EACH;i++)if(slots[i].used!=stamp&&(at<0||slots[i].used<slots[at].used))at=i;
   if(at<0)continue;
   auto& s=slots[at];s.p=l.xyz;s.used=stamp;s.cuts=-1;s.drawn=false;
   s.below=clamp(lighting.lampShape[j].xyz.y+.05f,.07f,.42f);
   s.reach=role>1.5f?12.8f:role>.5f?9.4f:7.2f;
  }
  lighting.lampTile[j]={{float(at),slots[at].below,1.f},0};++active;
 }
}
static void render(Camera cam,const Draw* list,int count,bool mobile){
 redraws=0;int doorWork=0;
 if(!active)return;
 for(int& n:looseN)n=0;
 if(mobile)for(int i=::staticCount;i<count;i++){
  const Draw& d=list[i];U kind=d.mat&255u;
  if(kind==5||(d.mat&(16384u|32768u)))continue;
  float r=d.h.x+d.h.y+d.h.z;
  for(int k=first;k<first+EACH;k++){
   auto& s=slots[k];if(s.used!=stamp)continue;
   V q=d.p-s.p;
   if(q.y>r||ab(q.x)>s.reach+r||ab(q.z)>s.reach+r||q.y<-FAR||looseN[k]>=LOOSE)continue;
   loose[k][looseN[k]++]=d;
  }
 }
 float keepMode=lighting.wideData.xyz.y;
 bool bound=false;
 for(int k=first;k<first+EACH;k++){
  auto& s=slots[k];if(s.used!=stamp)continue;
  bool stale=s.cuts!=Phys::carvings||s.fronts!=Phys::fronts.n||s.bodies!=Phys::bodies.n;
  if(!stale&&s.doors!=Doors::moveN){
   // Up to three lamps a frame look again after a door moves near them.
   if(!Doors::stirred(s.doors,s.p,{s.reach+1,16,s.reach+1}))s.doors=Doors::moveN;
   else if(doorWork<3){++doorWork;stale=true;}
  }
  if(stale){
   s.doors=Doors::moveN;
   s.cuts=Phys::carvings;s.fronts=Phys::fronts.n;s.bodies=Phys::bodies.n;
   int n=lampCasters(s.p,s.reach,s.below,scratch,CASTERS);
   s.statics=n;s.drawn=false;
   BindBuffer(ARRAY,s.stream);BufferData(ARRAY,sizeof(Draw)*size_t(n?n:1),scratch,0x88e8);
  }
  U motion=digest(2166136261u,loose[k],sizeof(Draw)*size_t(looseN[k]));
  U cars=vehicleMotion?vehicleMotion(s.p,s.reach+2.5f):0;
  motion=(motion^cars)*16777619u;
  bool person=crewHook&&len(cam.eye-s.p)<s.reach+1.f;
  if(person){V e=cam.eye*64.f;int at[3]={int(e.x),int(e.y),int(e.z)};motion=digest(motion,at,12);}
  if(s.drawn&&s.motion==motion)continue;
  s.drawn=true;s.motion=motion;++redraws;bound=true;
  lighting.wideData.xyz.y=2.f;lighting.lampView={s.p,s.below};
  BindBuffer(UBO,params);BufferData(UBO,sizeof lighting,&lighting,STREAM);BindBufferBase(UBO,0,params);
  BindFramebuffer(FB,buffers[k]);Viewport(0,0,EDGE,EDGE);Clear(0x0100);
  UseProgram(depthProgram);
  if(s.statics){BindVertexArray(s.vao);DrawElementsInstanced(TRIS,18,0x1401,nullptr,s.statics);}
  if(looseN[k]){
   BindVertexArray(dynVao);BindBuffer(ARRAY,dynStream);
   BufferData(ARRAY,sizeof(Draw)*size_t(looseN[k]),loose[k],STREAM);
   DrawElementsInstanced(TRIS,18,0x1401,nullptr,looseN[k]);
  }
  if(cars&&coachHook)coachHook(true);
  if(person)crewHook(cam,viewLeft?1:0,true);
 }
 lighting.wideData.xyz.y=keepMode;
 if(bound)Enable(CULL);
}
}
