// Reuse the original fleet mesh and its hand-painted colours. The high byte
// of the style field selects a material across the cockpit, skin and cabin.
namespace AirFit {
struct Vertex {V p,n;U paint,tag;};
static_assert(sizeof(Vertex)==32);
static void finishes(const Model& m,B* data,U n){
 auto v=(Vertex*)data;
 for(U j=0;j<n;j++){
  auto& a=v[j];auto& joint=m.joint[a.tag&255];
  U k=joint.parent,c=a.paint,style=a.tag>>8,finish=0;
  if(style==5||style==6)finish=style==5?5:4;
  else if(style==2){
   if(c==0x293e5d||c==0x1f3f70||c==0x303b47)finish=8;
   else if(c==0xc3bdaf)finish=9;
   else if(c==0x253950||c==0x40546b)finish=10;
   else if(c==0x15384a||c==0x478399||c==0x07131b)finish=11;
   else if(c==0xc5d0cd||c==0x8caaae)finish=6;
   else finish=12;
  }else if(joint.role==1){
   finish=(c==0x111b24||c==0x20262b||c==0x1c2328||c==0x07131b)?7:13;
  }else if(joint.role==2)finish=5;
  else if(c==0x0b1a27||c==0x132e40||c==0x45687b||c==0x425465)finish=3;
  else if(c==0x8caaae||c==0xa6b1b5||c==0x83939a||c==0xb9c3ca||c==0xd1dce4||c==0xc5d0cd)finish=6;
  else if(k>=4)finish=4;
  else if(wing(k))finish=1;
  else if(style==1||k==1)finish=2;
  else if(c==0x50f9de||c==0xffb334||c==0x07131b)finish=11;
  a.tag|=finish<<16;
 }
}
static void classify(const Model& m,B* data){
 // The newer fleet carries its finishes in the file.
 if(!ownFleet)finishes(m,data,m.spec.vertices);
 auto v=(Vertex*)data;
 // The exterior pass submits the interior only when the cabin is revealed.
 // Tag the whole interior index span, including lights, rails and ceilings.
 auto ix=(U*)(data+m.spec.vertices*32);
 for(U j=m.spec.indices-m.spec.sections[3];j<m.spec.indices;j++)v[ix[j]].tag|=1u<<24;
}
// Measure the profile from baked wing triangles once. Both the anti-ice
// strips and the live fracture ribs use this table, including the delta.
struct Section {float fore,aft,bottom,top;};
constexpr int stations=64;
static Section sections[count][2][stations+1];
static void profile(Model& m,int id,B* data,int k){
 auto v=(Vertex*)data;
 auto ix=(U*)(data+m.spec.vertices*32);
 U paint=wingPaint[id];
 auto* rows=sections[id][k-2];float half=span(id)*.5f;
 for(int j=0;j<=stations;j++)rows[j]={999,-999,999,-999};
 for(U i=0;i<m.spec.sections[0]+m.spec.sections[1];i+=3){
  if((v[ix[i]].tag&255)!=U(k)||v[ix[i]].paint!=paint)continue;
  for(int edge=0;edge<3;edge++){
   V a=v[ix[i+edge]].p,b=v[ix[i+(edge+1)%3]].p;
   a.x=ab(a.x);b.x=ab(b.x);
   if(ab(a.x-b.x)<.0001f)continue;
   int first=int(clamp(mn(a.x,b.x)*stations/half,0,stations));
   for(int j=first;j<=stations;j++){
    float x=half*float(j)/stations;
    if(x>mx(a.x,b.x)+.001f)break;
    float t=(x-a.x)/(b.x-a.x);if(t<-.0001f||t>1.0001f)continue;
    V p=a+(b-a)*t;auto& s=rows[j];
    s.fore=mn(s.fore,p.z);s.aft=mx(s.aft,p.z);
    s.bottom=mn(s.bottom,p.y);s.top=mx(s.top,p.y);
   }
  }
 }
 for(int j=stations;j>=0;j--){
  if(rows[j].aft>rows[j].fore)continue;
  if(j<stations)rows[j]=rows[j+1];
  else{
   int t=j-1;while(t>=0&&rows[t].fore>=rows[t].aft)--t;
   if(t<0)fail("Missing fleet wing cross section");
   rows[j]=rows[t];
  }
 }
}
static Section section(int id,int k,float x){
 auto* rows=sections[id][k-2];float u=clamp(ab(x)*2*stations/span(id),0,stations-.0001f);
 int j=int(u);float t=u-j;
 auto a=rows[j],b=rows[j+1];
 return {a.fore+(b.fore-a.fore)*t,a.aft+(b.aft-a.aft)*t,
         a.bottom+(b.bottom-a.bottom)*t,a.top+(b.top-a.top)*t};
}
// Extra moving details share the original palette, wound mask, gear
// animation and severed-wing clipping. No per-frame mesh generation.
struct Batch {int start,n;};
struct Mesh {U vao,buffer;Batch all,wing[2],interior,seat[640];};
static Mesh meshes[count];
static Phys::Pool<Vertex> vertices;
static U bone;
static void quad(V a,V b,V c,V d,U paint,U material=6,U style=0){
 V n=norm(cross(b-a,c-a));if(dot(n,n)<.4f)return;
 U tag=bone|(style<<8)|(material<<16);
 auto push=[&](V p){vertices.add({p,n,paint,tag});};
 push(a);push(b);push(c);push(c);push(d);push(a);
}
static void face(V p,V x,V y,U ink,U material=6,U style=0){
 quad(p-x-y,p+x-y,p+x+y,p-x+y,ink,material,style);
}
static void line(V a,V b,float radius,U ink,U material=6){
 V d=norm(b-a);if(dot(d,d)<.5f)return;
 V x=norm(cross(d,ab(d.y)<.9f?V{0,1,0}:V{0,0,1}))*radius,y=cross(d,x);
 for(int i=0;i<4;i++){quad(a-x-y,b-x-y,b+x-y,a+x-y,ink,material);V t=x;x=y;y=-t;}
}
static void engine(int id,int k,const Model& m){
 // Filleted inlet trim, segmented access fasteners, fan vanes and
 // service latches on the nacelle. Propeller aircraft retain their spinner.
 if(id==0||id==6)return;
 constexpr float pod[]={.595f,.61f,1.275f,1.94f,1.34f,.648f,1.31f,2.328f};
 constexpr float depth[]={1.38f,2.795f,5.1f,7.64f,5.26f,4.15f,8.71f,9.168f};
 float r=pod[id],l=depth[id];bone=k;
 V p=m.joint[k].pivot;
 auto coord=[&](float angle,float rad,float z){
  return p+V{r*rad*cosf(angle),r*rad*sinf(angle),z*l};
 };
 for(int j=0;j<48;j++){
  float t=j*.130899694f,u=t+.130899694f;
  quad(coord(t,.84f,-.502f),coord(u,.84f,-.502f),coord(u,.89f,-.498f),coord(t,.89f,-.498f),0xd5dce0);
  quad(coord(t,.84f,-.502f),coord(t,.789f,-.468f),coord(u,.789f,-.468f),coord(u,.84f,-.502f),0x737f8a);
  if(j%3)continue;
  float z=-.24f+((j%2)?.072f:0);
  quad(coord(t,.999f,z),coord(t+.067f,.999f,z),coord(t+.067f,.999f,z+.016f),coord(t,.999f,z+.016f),0x7a8690);
 }
 for(U j=0;j<m.spec.joints;j++)if(m.joint[j].parent==k&&m.joint[j].role==2)bone=j;
 for(int j=0;j<22;j++){
  float t=j*.28559933f;
  quad(coord(t,.195f,-.344f),coord(t+.17f,.195f,-.34f),coord(t+.084f,.742f,-.386f),
       coord(t-.025f,.74f,-.383f),j%2?0x8191a2:0x617382,5);
 }
}
static void gear(int id,int k,const Model& m,const Vertex* v){
 V mount=m.joint[k].pivot;bone=k;
 // Read the actual axle locations from each landing-gear mesh. Main
 // bogies and twin nose tyres have different tracks and wheelbases.
 for(int side=-1;side<=1;side+=2){
  V lo={100,100,100},hi=-lo;
  for(U i=0;i<m.spec.vertices;i++){
   auto& a=v[i];if((a.tag&255)!=U(k)||a.paint!=0x20262b||side*(a.p.x-mount.x)<0)continue;
   lo=Phys::least(lo,a.p);hi=Phys::most(hi,a.p);
  }
  if(hi.x<lo.x)continue;
  float r=(hi.y-lo.y)*.5f;if(r<.025f)continue;
  V p=(lo+hi)*.5f;int n=hi.z-lo.z>2.8f*r?2:1;
  V axle=p;axle.x=mount.x;
  if(side>0){
   V elbow=mount+V{0,-(mount.y-axle.y)*.57f,-1.05f*r};
   line(mount,elbow,.085f*r,0x435465,13);
   line(elbow,axle,.073f*r,0xd4dbdb,13);
   line(elbow+V{0,0,.17f*r},mount+V{0,-.16f*r,.21f*r},.039f*r,0x151d24,13);
  }
  p.x=(side<0?lo.x:hi.x)+side*.008f;
  for(int t=0;t<n;t++){
   V origin=p;origin.z=n==1?p.z:t?hi.z-r:lo.z+r;
   auto at=[&](float angle,float radial,float x){
    return origin+V{side*x*r,radial*r*sinf(angle),radial*r*cosf(angle)};
   };
   for(int j=0;j<20;j++){
    float u=j*.314159265f,w=u+.314159265f;
    auto ring=[&](float a,float b,float c,float d,U ink){
     quad(at(u,a,c),at(w,a,c),at(w,b,d),at(u,b,d),ink,13);
    };
    ring(.4f,.53f,.081f,.012f,0xb2bfc2);
    ring(.16f,.4f,.021f,.081f,j%2?0x42525d:0x283640);
    ring(.001f,.16f,.124f,.062f,0xc7cfd0);
    if(!(j%2))line(at(u,.20f,.07f),at(u,.34f,.091f),r*.034f,0x9fadb2,13);
   }
  }
 }
}
static void skin(int id,int k){
 bone=k;
 float side=k==2?-1.f:1.f,half=.5f*span(id),root=fleet[id].spec.radius;
 float width=clamp(.0048f*half,.035f,.14f);
 auto pt=[&](float x,float lift,float aft){
  auto s=section(id,k,x);
  return V{x*side,(s.top+s.bottom)*.5f+(s.top-s.bottom)*lift,s.fore+aft*width};
 };
 int n=int(clamp(half*1.76f,16,50));
 for(int j=0;j<n;j++){
  float x=root+(half-root)*j/n,y=root+(half-root)*(j+1)/n;
  // Segmented polished anti-ice leading edge, with a narrow seal.
  U ink=j%5==0?0xb8c6ce:0xd2dce3;
  quad(pt(x,-.17f,.38f),pt(y,-.17f,.38f),pt(y,0,-.34f),pt(x,0,-.34f),0x8d9ba5);
  quad(pt(x,0,-.34f),pt(y,0,-.34f),pt(y,.21f,.61f),pt(x,.21f,.61f),ink);
  if(j%4==2){
   V a=pt(x,0,-.374f),b=pt(x,.21f,.64f);
   line(a,b,mn(.009f,width*.1f),0x495d6a);
  }
 }
 auto s=section(id,k,half*.992f);
 V p={side*(half+.014f),.5f*(s.top+s.bottom),.72f*s.fore+.28f*s.aft};
 face(p,{0,width*.53f,0},{0,0,width*1.16f},k==2?0xff2b17:0x21ffa6,6,3);
 face(p+V{0,0,width*1.8f},{0,width*.39f,0},{0,0,width*.52f},0xf5fbff,6,4);
}
static void furniture(int id,int seat){
 auto h=extentOfSeat[id][seat];V p=centreOfSeat[id][seat];bone=0;
 // Recessed entertainment unit, route map and reading strip. The small
 // prop and cargo types use a lighter, unpowered seatback document pocket.
 p.y+=h.y*.41f;p.z+=h.z+.004f;
 V x={h.x*.663f,0,0},y={0,h.y*.167f,0},z={0,0,.0014f};
 face(p,x,y,0x122131,8,2);
 if(id!=0&&id!=4){
  face(p+z,x*.931f,y*.87f,seat%5?0x235376:0x182d4b,14,2);
  face(p+z*2-y*.65f,x*.88f,y*.052f,0x77cfeb,14,2);
  face(p+z*3-x*.36f-y*.65f,x*.5f,y*.052f,0xffac45,14,2);
  for(int j=0;j<4;j++){
   V a=p+z*2+x*(.63f-.39f*j)+y*(.27f*sinf(1.53f*j));
   V b=p+z*2+x*(.63f-.39f*(j+1))+y*(.27f*sinf(1.53f*(j+1)));
   V d=y*.034f;
   quad(a-d,a+d,b+d,b-d,0x9dcad1,14,2);
  }
 }else face(p+z,x*.81f,y*.77f,0x33475d,8,2);
 p.y-=h.y*.58f;p.z-=.01f;
 face(p,x,y*1.15f,0x263444,8,2);
 face(p+z,x*.924f,y,0x74818a,12,2);
 face(p+z*2+y*.92f,x*.21f,y*.127f,0xd8d8c2,6,2);
}
static void build(Model& m,int id,B* data){
 using namespace Render::GPU;
 auto& mesh=meshes[id];vertices.n=0;
 auto record=[&](Batch& batch,auto fn){
  batch.start=vertices.n;fn();batch.n=vertices.n-batch.start;
 };
 record(mesh.all,[&](){
  for(int k=2;k<=3;k++){
   profile(m,id,data,k);
   record(mesh.wing[k-2],[&](){if(!ownFleet)skin(id,k);});
  }
  if(ownFleet)return;
  for(int k=4;k<=5;k++)engine(id,k,m);
  for(U j=0;j<m.spec.joints;j++)if(m.joint[j].role==1)gear(id,j,m,(Vertex*)data);
 });
 record(mesh.interior,[&](){
  if(!ownFleet)for(U j=0;j<chairs[id].n;j++)record(mesh.seat[j],[&](){furniture(id,j);});
 });
 GenVertexArrays(1,&mesh.vao);BindVertexArray(mesh.vao);
 GenBuffers(1,&mesh.buffer);BindBuffer(ARRAY,mesh.buffer);
 BufferData(ARRAY,vertices.n*sizeof(Vertex),vertices.v,0x88e4);
 attribute(0,3,32,0);attribute(1,3,32,12);attribute(2,2,32,24,true);
 for(int j=0;j<3;j++)VertexAttribDivisor(j,0);
 BindVertexArray(m.vao);
 logline("AIRFIT model=%d mesh=%d cabin=%d edge=%.2f..%.2f",id,mesh.all.n/3,mesh.interior.n/3,sections[id][0][32].fore,sections[id][0][32].aft);
}
static void submit(const Mesh& mesh,Batch b,const Model& m){
 if(!b.n)return;
 using namespace Render::GPU;
 BindVertexArray(mesh.vao);DrawArrays(TRIS,b.start,b.n);BindVertexArray(m.vao);
}
} // AirFit
