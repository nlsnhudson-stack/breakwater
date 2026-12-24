// Keep the immutable source rows as collision and persistence IDs. The
// three parked planes use one shared curved mesh.
// Only a change to a particular plane's damage mask rebuilds its index stream.
namespace AirportMesh {
constexpr unsigned short ownerPerFace[]={
#include "airport_faces.inc"
};
constexpr U indexCount=3*sizeof(ownerPerFace)/sizeof(ownerPerFace[0]);
constexpr int source[3]={527492,528086,528680};
U base[indexCount],copy[indexCount];
bool submit;
struct Slice {
 B previous[Apron::rows];
 U count,index;
 bool ready;
};
Slice craft[3];
bool init(Model& model,B* data){
 if(model.spec.sections[0]+model.spec.sections[1]!=indexCount)return false;
 memcpy(base,data+model.spec.vertices*32,sizeof base);
 for(int k=0;k<3;k++){
  int first=source[k];
  if(nbox<first+Apron::rows)return false;
  V delta=boxes[first].p-Apron::stock[0].p;
  for(int j=0;j<Apron::rows;j++){
   const auto& p=boxes[first+j];
   if(p.group/100!=319+k||len(p.p-Apron::stock[j].p-delta)>.025f)return false;
  }
  memset(Details::hidden+first,1,Apron::rows);
 }
 return true;
}
static void update(Slice& s,const B* mask){
 using namespace Render::GPU;
 if(s.ready&&!__builtin_memcmp(mask,s.previous,Apron::rows))return;
 memcpy(s.previous,mask,Apron::rows);s.ready=true;
 bool intact=true;for(int i=0;i<Apron::rows;i++)if(mask[i]){intact=false;break;}
 if(intact){s.count=indexCount;return;}
 U len=0;
 for(U i=0;i<indexCount;i+=3)if(!mask[ownerPerFace[i/3]]){
  copy[len]=base[i];copy[len+1]=base[i+1];copy[len+2]=base[i+2];len+=3;
 }
 s.count=len;
 if(!s.index)GenBuffers(1,&s.index);
 BindBuffer(ELEMENTS,s.index);
 if(len)BufferData(ELEMENTS,len*4,copy,STREAM);
}
static void pass(bool shadow){
 using namespace Render::GPU;
 auto& model=fleet[2];
 for(int k=0;k<3;k++){
  V position=boxes[source[k]].p-Apron::stock[0].p;
  V d=position-camera.eye;float dist2=dot(d,d);
  if(dist2>2400*2400||(shadow&&dist2>255*255)||(!inView(d,29,dist2)&&(!shadow||dist2>160*160)))continue;
  auto& item=craft[k];
  BindVertexArray(model.vao);
  update(item,removed+source[k]);
  if(!item.count){BindBuffer(ELEMENTS,model.index);continue;}
  Attitude q=basis(0,0,0);
  constexpr U marks[]={0xce2841,0xf16629,0x18aeb4,0xce2841,0x1c9a9e};
  Transform pose[24]={};
  for(U j=0;j<model.spec.joints;j++){
   auto& joint=model.joint[j];
   V offset={0,3.42f*1.273f,0};float visible=1;
   if(joint.role==1){
    float side=joint.pivot.x;
    offset.x=side<0?1.295f:side>0?-1.295f:0;
    offset.z=side?.29f:-2.75f;
   }
   pose[j]={q.x*1.063f,0,q.y*1.273f,0,q.z*.984f,0,position+q.rotate(offset),visible};
  }
  auto c=marks[k];pose[22].x={float(c>>16)/255.f,float((c>>8)&255)/255.f,float(c&255)/255.f};pose[22].damage=1;
  BindBuffer(UBO,palette);BufferData(UBO,sizeof pose,pose,STREAM);BindBufferBase(UBO,2,palette);
  UseProgram(shadow?depth:shade);Disable(CULL);
  BindBuffer(ELEMENTS,item.count==indexCount?model.index:item.index);
  DrawElementsInstanced(TRIS,item.count,UINT32,nullptr,1);
  BindBuffer(ELEMENTS,model.index);
 }
 if(!shadow)submit=false;
}
}

