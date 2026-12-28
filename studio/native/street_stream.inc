// Persistent per-view draw stores. Collision rows remain CPU resident. Upload
// only changed ranges, even when a cut undoes one merge in a static block.
// Compare actual bytes, including pose and material, never a lossy hash.
namespace StreetStream {
using namespace GPU;
struct Cache {U vao,buffer;Draw* mirror;int used,capacity;};
static Cache eyes[2];
static Q requested,uploaded;
static int calls;
static bool enabled=true;
static void transfer(bool street,Draw* list,int count,U& vao,U& buffer){
 const size_t stride=sizeof(Draw);
 requested+=count*stride;
 if(!street||!enabled){
  BindVertexArray(vao);BindBuffer(ARRAY,buffer);
  if(count){BufferSubData(ARRAY,0,count*stride,list);uploaded+=count*stride;++calls;}
  return;
 }
 auto& c=eyes[viewLeft!=0];
 if(!c.vao){
  GenVertexArrays(1,&c.vao);GenBuffers(1,&c.buffer);
  BindVertexArray(c.vao);BindBuffer(ARRAY,c.buffer);
  attribute(0,3,stride,0);attribute(1,3,stride,12);
  attribute(2,2,stride,24,true);attribute(3,2,stride,32);
  BindBuffer(ELEMENTS,indices);
 }
 vao=c.vao;buffer=c.buffer;
 BindVertexArray(vao);BindBuffer(ARRAY,buffer);
 if(count>c.capacity){
  int want=c.capacity+c.capacity/2;if(want<count)want=count;
  c.capacity=(want+32767)&~32767;if(c.capacity>MAX_DRAW)c.capacity=MAX_DRAW;
  if(c.mirror)dealloc(c.mirror);
  c.mirror=make<Draw>(c.capacity);c.used=0;
  BufferData(ARRAY,c.capacity*stride,nullptr,0x88e8);
 }
 auto flush=[&](int start,int end){
  size_t bytes=(end-start)*stride;
  BufferSubData(ARRAY,start*stride,bytes,list+start);
  memcpy(c.mirror+start,list+start,bytes);uploaded+=bytes;++calls;
 };
 int first=-1;
 for(int i=0;i<count;i+=256){
  int n=count-i>256?256:count-i;
  bool changed=(i+n>c.used)||memcmp(list+i,c.mirror+i,n*stride);
  if(changed){if(first<0)first=i;}
  else if(first>=0){flush(first,i);first=-1;}
 }
 if(first>=0)flush(first,count);
 c.used=count;
}
}
