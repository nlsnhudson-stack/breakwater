// Vehicles seen from a distance. Each design is looked at from its six sides on
// a coarse grid, and what shows is kept as flat plates: a few hundred
// triangles up to the end of the street, a few dozen across town. Paint,
// lamps and glass stay what they are, so nothing changes as you come nearer.
struct Far {U vao,vertex,index;int count;Phys::Pool<Instance> batch;};
static Far distant[2][Cars06::merseyModels+Cars06::maxMade];
constexpr float farFrom=85,farther=300;
static V lampAt[Cars06::merseyModels+Cars06::maxMade]; // half length, height, half apart
static void farMesh(int design,int step){
 using namespace Render::GPU;
 constexpr int most=96;static float reach[most*most];static int seen[most*most];static bool done[most*most];
 Cells::prepare(18+design);auto& source=Cells::bank[18+design].source;if(!source.n)return;
 V lo{1e9f,1e9f,1e9f},hi{-1e9f,-1e9f,-1e9f};
 for(int i=0;i<source.n;i++){auto& s=source[i];lo=Phys::least(lo,s.p-s.bounds());hi=Phys::most(hi,s.p+s.bounds());}
 if(!step){
  // Where the headlamps are: pale lit pieces low on the front.
  V sum{};float n=0;for(int i=0;i<source.n;i++){auto& s=source[i];const U c=s.ink&0xffffffu;
   if((s.finish==9||s.finish==1)&&s.p.x>hi.x-.7f&&s.p.y<1.5f&&ab(s.p.z)>hi.z*.3f&&(c>>16)>200&&((c>>8)&255)>190){sum+=V{0,s.p.y,ab(s.p.z)};++n;}}
  lampAt[design]=n?V{hi.x,sum.y/n,sum.z/n}:V{hi.x,.68f,hi.z*.68f};
 }
 const float cell=step?mx(.36f,(hi.x-lo.x)/14):mx(.13f,(hi.x-lo.x)/60);
 stream.n=solid.n=0;
 for(int d=0;d<3;d++)for(int sign=-1;sign<=1;sign+=2){
  if(d==1&&sign<0)continue; // nobody sees the floor
  const int u=(d+1)%3,v=(d+2)%3;const float u0=Phys::axis(lo,u),v0=Phys::axis(lo,v),du=Phys::axis(hi,u)-u0,dv=Phys::axis(hi,v)-v0;
  const int w=int(clamp(du/cell+.5f,1,most)),h=int(clamp(dv/cell+.5f,1,most));const float cu=du/w,cv=dv/h;
  for(int k=0;k<w*h;k++){reach[k]=-1e9f;seen[k]=-1;done[k]=false;}
  for(int i=0;i<source.n;i++){
   auto& s=source[i];const V b=s.bounds(),a=s.p-b,e=s.p+b;
   const int i0=int(mx(0,(Phys::axis(a,u)-u0)/cu+.45f)),i1=int(mn(float(w),(Phys::axis(e,u)-u0)/cu+.55f)),j0=int(mx(0,(Phys::axis(a,v)-v0)/cv+.45f)),j1=int(mn(float(h),(Phys::axis(e,v)-v0)/cv+.55f));
   for(int y=j0;y<j1;y++)for(int x=i0;x<i1;x++){
    float at=sign*Phys::axis(sign>0?e:a,d);
    if(s.rake){V q{};(&q.x)[u]=u0+(x+.5f)*cu;(&q.x)[v]=v0+(y+.5f)*cv;
     if(d==0)at=sign*(s.p.x+s.rake*(q.y-s.p.y))+s.h.x;else if(d==1)at=clamp(s.p.y+(q.x-s.p.x)/s.rake,a.y,e.y);}
    float& r=reach[y*w+x];if(at>r){r=at;seen[y*w+x]=i;}
   }
  }
  const float unit=cell*.5f;auto level=[&](int k){return int(__builtin_floorf(reach[k]/unit+.5f));};
  auto finish=[&](int i){return source[i].finish==8?4:source[i].finish;};
  auto ink=[&](int i){U c=source[i].finish==8?0x1b242cu:source[i].ink&0xffffffu;return step&&c?c&0xf0f0f0u:c;};
  auto same=[&](int a,int b){return seen[b]>=0&&!done[b]&&level(a)==level(b)&&finish(seen[a])==finish(seen[b])&&ink(seen[a])==ink(seen[b]);};
  for(int y=0;y<h;y++)for(int x=0;x<w;x++){
   const int k=y*w+x;if(seen[k]<0||done[k])continue;
   int x1=x+1,y1=y+1;while(x1<w&&same(k,y*w+x1))++x1;
   for(;y1<h;y1++){bool all=true;for(int q=x;q<x1&&all;q++)all=same(k,y1*w+q);if(!all)break;}
   for(int b=y;b<y1;b++)for(int a=x;a<x1;a++)done[b*w+a]=true;
   V n{};(&n.x)[d]=float(sign);const U start=U(stream.n);
   for(int c=0;c<4;c++){V p{};(&p.x)[d]=sign*level(k)*unit;(&p.x)[u]=u0+(c&1?x1:x)*cu;(&p.x)[v]=v0+(c&2?y1:y)*cv;
    stream.add({mesh(p),mesh(n),float(32+finish(seen[k])),float(ink(seen[k])),{},0,0,0});}
   for(U o:Cells::order)solid.add(start+o);
  }
 }
 auto& m=distant[step][design];m.count=solid.n;
 GenVertexArrays(1,&m.vao);BindVertexArray(m.vao);
 GenBuffers(1,&m.vertex);BindBuffer(ARRAY,m.vertex);BufferData(ARRAY,sizeof(Vertex)*stream.n,stream.v,0x88e4);
 attribute(0,3,56,0);attribute(1,3,56,12);attribute(2,2,56,24);attribute(3,4,56,32);attribute(4,2,56,48);
 for(int a=0;a<5;a++)VertexAttribDivisor(a,0);
 BindBuffer(ARRAY,instances);for(int a=0;a<11;a++)attribute(5+a,4,sizeof(Instance),16*a);
 GenBuffers(1,&m.index);BindBuffer(ELEMENTS,m.index);BufferData(ELEMENTS,4*solid.n,solid.v,0x88e4);
}
static void farMeshes(){
 if(distant[0][0].vao)return;
 int near=0,away=0,n=0;const double t=now();
 for(int i=0;i<Cars06::merseyModels+Cars06::maxMade;i++)if(Cars06::known[i]){farMesh(i,0);farMesh(i,1);near+=distant[0][i].count/3;away+=distant[1][i].count/3;++n;}
 logline("DISTANT vehicles=%d triangles=%d and %d each, %.0f ms",n,int(near/mx(1,n)),int(away/mx(1,n)),1000*(now()-t));
}
static void farPass(bool shadow){
 using namespace Render::GPU;
 for(int step=0;step<(shadow?1:2);step++)for(auto& m:distant[step]){
  if(!m.batch.n)continue;
  BindVertexArray(m.vao);BufferData(ARRAY,sizeof(Instance)*m.batch.n,m.batch.v,STREAM);
  DrawElementsInstanced(TRIS,m.count,UINT32,nullptr,m.batch.n);
 }
}
// Doors, bumpers and wheels lying about, each with a small mesh of its own.
static void loosePass(){
 using namespace Render::GPU;
 for(int i=0;i<mostLoose;i++){
  if(!holds(i))continue;auto& m=loose[i];auto& b=Phys::bodies[m.body-1];
  V p=b.p;Phys::Basis r=b.r;
  if(!b.asleep&&Phys::blend<1){const float t=Phys::blend;p=b.prev+(b.p-b.prev)*t;r=Phys::rotation(b.oldYaw+(b.yaw-b.oldYaw)*t,b.oldTilt+(b.tilt-b.oldTilt)*t,b.oldPitch+(b.pitch-b.oldPitch)*t);}
  const V d=p-camera.eye;const float l=dot(d,d);if(l>150.f*150||!inView(d,2.5f,l))continue;
  if(!m.ready){
   m.ready=true;const bool first=!m.vao;if(first){GenVertexArrays(1,&m.vao);GenBuffers(1,&m.vertex);GenBuffers(1,&m.index);}
   BindVertexArray(m.vao);BindBuffer(ARRAY,m.vertex);BufferData(ARRAY,sizeof(Vertex)*m.v.n,m.v.v,0x88e4);
   if(first){attribute(0,3,56,0);attribute(1,3,56,12);attribute(2,2,56,24);attribute(3,4,56,32);attribute(4,2,56,48);for(int a=0;a<5;a++)VertexAttribDivisor(a,0);
    BindBuffer(ARRAY,instances);for(int a=0;a<11;a++)attribute(5+a,4,sizeof(Instance),16*a);}
   BindBuffer(ELEMENTS,m.index);BufferData(ELEMENTS,4*m.ix.n,m.ix.v,0x88e4);
  }
  Instance q{p,1,0,float(m.colour&0xffffffu)};q.hits[0].hit=r.x;q.hits[1].hit=r.y;q.hits[2].hit=r.z;q.pad[1]=1;q.pad[2]=m.burnt?-1.31f:-1.25f;
  BindVertexArray(m.vao);BindBuffer(ARRAY,instances);BufferData(ARRAY,sizeof(Instance),&q,STREAM);DrawElementsInstanced(TRIS,m.ix.n,UINT32,nullptr,1);
 }
}
// Another design in the same slot. What had been cut off it belonged to the
// vehicle that stood here before.
static void refit(int slot,int design,U paint){
 const int type=18+slot,base=18+design;auto& car=Cells::bank[type];
 auto& shape=MerseyCars::city.cars[slot];
 if(Cars06::slotModel[slot]!=design){
  Cells::prepare(base);Cars06::slotModel[slot]=(unsigned char)design;shape=MerseyCars::tunes[design].shape;shape.kind=slot+Cars06::merseyFirst;
  shells[type]=shells[base];car.source=Cells::bank[base].source;car.original=Cells::bank[base].original;car.bend=Cells::bank[base].bend;car.changed=true;
 }
 if(car.changed||Crush::field(type)){const bool cut=car.changed;Cells::restore(car);car.dirty=cut&&cars[type].vao!=0;}
 shape.colour=paint?paint:MerseyCars::tunes[design].shape.colour;
}
