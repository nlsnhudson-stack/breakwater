// On a map the streets close by stay on the graphics card. Each section is
// sent once, when it is made ready or damaged. The list for a frame is put
// together there out of those sections. Only leaves, which sway, and distant
// or moving things are sent every frame.
namespace PageStore {
using namespace GPU;
// Each rotating destination owns its own record. A block can be reused
// only if it occupied those exact rows on the last use of this buffer.
struct Span {U turn,revision;int start,count;};
struct List {U vao,buffer;int room;Span* spans;U serial;};
static U* revisions;
static List lists[2][3];static int turn[2];
static U spare[256];static int spares;
static void (*copyBuffer)(U,U,size_t,size_t,size_t);
constexpr U FROM=0x8f36,TO=0x8f37;
constexpr size_t each=sizeof(Draw);
static void drop(U buffer){if(!buffer)return;if(spares<256)spare[spares++]=buffer;}
static bool ready(){
 if(!copyBuffer){copyBuffer=(decltype(copyBuffer))glproc("glCopyBufferSubData");if(!copyBuffer)fail("Missing OpenGL call glCopyBufferSubData");Visibility06::StreetPages::dropBuffer=drop;}
 return true;
}
namespace F=Visibility06::FarBlocks;
static U store;
static void prepare(){
 if(!F::usable()||store)return;
 GenBuffers(1,&store);BindBuffer(FROM,store);
 BufferData(FROM,size_t(F::total+1)*each,F::stage,0x88e4);
 BindBuffer(FROM,0);
 if(F::stage){dealloc(F::stage);F::stage=nullptr;}
}
static void transfer(const Draw* list,int count,U& vao,U& buffer){
 using namespace Visibility06;
 ready();const int eye=viewLeft?1:0;auto& l=lists[eye][turn[eye]=(turn[eye]+1)%3];
 if(!l.vao){
  GenVertexArrays(1,&l.vao);GenBuffers(1,&l.buffer);BindVertexArray(l.vao);BindBuffer(ARRAY,l.buffer);
  attribute(0,3,each,0);attribute(1,3,each,12);attribute(2,2,each,24,true);attribute(3,2,each,32);BindBuffer(ELEMENTS,indices);
 }
 vao=l.vao;buffer=l.buffer;BindVertexArray(0);BindBuffer(TO,buffer);
 if(count>l.room){
  int want=l.room+l.room/2;if(want<count)want=count;
  l.room=(want+262143)&~262143;if(l.room>MAX_DRAW)l.room=MAX_DRAW;
  BufferData(TO,l.room*each,nullptr,0x88e8);
  l.serial=0;
 }
 auto send=[&](int a,int b){if(b>count)b=count;if(b>a){BufferSubData(TO,a*each,(b-a)*each,list+a);StreetStream::uploaded+=(b-a)*each;++StreetStream::calls;}};
 if(F::usable()){
  prepare();
  if(!revisions)revisions=make<U>(F::n+1);
  if(!l.spans)l.spans=make<Span>(F::n+1);
  if(!l.serial||l.serial==0xffffffffu){memset(l.spans,0,sizeof(Span)*(F::n+1));l.serial=1;}
  ++l.serial;
  if(F::freshN){BindBuffer(FROM,store);for(int i=0;i<F::freshN;i++){auto& f=F::fresh[i];++revisions[f.block];if(f.count){BufferSubData(FROM,F::all[f.block].start*each,f.count*each,f.rows);StreetStream::uploaded+=f.count*each;}dealloc(f.rows);}F::freshN=0;}
  BindBuffer(FROM,store);
  for(int k=0;k<taskN;k++){
   const Task& t=tasks[k];if(!t.block||t.start>=count)continue;
   const int n=t.start+t.count>count?count-t.start:t.count;if(n<=0)continue;
   const int b=t.block-1;auto& old=l.spans[b];
   if(old.turn!=l.serial-1||old.start!=t.start||old.count<n||old.revision!=revisions[b])
    copyBuffer(FROM,TO,F::all[b].start*each,size_t(t.start)*each,size_t(n)*each);
   old={l.serial,revisions[b],t.start,n};
  }
 }
 struct Run {int a,b;};Run open[layers]={};
 for(int k=0;k<taskN;k++){
  const Task& t=tasks[k];if(t.count<=0||t.start>=count||t.block)continue;
  if(!t.cached){Run& r=open[t.band];if(r.b!=t.start){send(r.a,r.b);r.a=t.start;}r.b=t.start+t.count;continue;}
  auto& c=StreetPages::table[t.key];
  if(!c.buffer){if(spares)c.buffer=spare[--spares];else GenBuffers(1,&c.buffer);c.fresh=true;}
  if(c.fresh){BindBuffer(FROM,c.buffer);BufferData(FROM,size_t(c.count?c.count:1)*each,c.stream,0x88e4);c.fresh=false;StreetStream::uploaded+=c.count*each;}
  const int n=t.start+t.count>count?count-t.start:t.count,leaves=c.foliage<n?c.foliage:n;
  send(t.start,t.start+leaves);
  if(n>leaves){BindBuffer(FROM,c.buffer);copyBuffer(FROM,TO,leaves*each,(t.start+leaves)*each,(n-leaves)*each);}
 }
 for(auto& r:open)send(r.a,r.b);
 send(::staticCount,count);
 BindBuffer(FROM,0);BindBuffer(TO,0);BindVertexArray(vao);BindBuffer(ARRAY,buffer);
}
}
