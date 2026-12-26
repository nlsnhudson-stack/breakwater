// Rig stages use the same native meshes, glass passes and shadow hooks as play.
// Local +X is the bow / bonnet, aircraft keep their authored local axes.
namespace Kit=Actors::MarineKit;
namespace Road=Coach::Street;
static constexpr V stage={0,12,7400};
static U activeRig=0;
// Keep the native interior flags and the original moving trim. The packed
// editor stream is pre-classification, while the GPU expects finished vertices.
using AirVertex=Flight::AirFit::Vertex;
struct JointBounds {
 V lo,hi;
 void clear(){lo={1e6f,1e6f,1e6f};hi=-lo;}
 void grow(V p){lo=Phys::least(lo,p);hi=Phys::most(hi,p);}
};
struct AirCopy {
 AirVertex *body,*trim,*scratch;
 JointBounds initial[16];
 U count;
 void measure(const Flight::Model& m,JointBounds* bounds){
  for(int k=0;k<16;k++)bounds[k].clear();
  for(U i=0;i<m.spec.vertices;i++)if((body[i].tag&255)<16)bounds[body[i].tag&255].grow(body[i].p);
 }
 void begin(int slot){
  using namespace Render::GPU;
  auto& m=Flight::fleet[slot];auto& kit=Flight::AirFit::meshes[slot];
  if(!body){
   body=make<AirVertex>(m.spec.vertices);
   BindBuffer(ARRAY,m.vertex);GetBufferSubData(ARRAY,0,32*m.spec.vertices,body);
  }
  if(!body){
   count=kit.interior.start+kit.interior.n;
   trim=make<AirVertex>(count);scratch=make<AirVertex>(count);
   BindBuffer(ARRAY,kit.buffer);GetBufferSubData(ARRAY,0,32*count,trim);
   body=make<AirVertex>(m.spec.vertices);
   BindBuffer(ARRAY,m.vertex);GetBufferSubData(ARRAY,0,32*m.spec.vertices,body);
   measure(m,initial);
  }
  BindBuffer(ARRAY,m.vertex);
 }
 void update(int slot,U row,U n,B* src){
  using namespace Render::GPU;
  auto v=(AirVertex*)src;
  for(U j=0;j<n;j++){
   body[row+j]=v[j];
  }
  BufferSubData(ARRAY,row*32,n*32,src);
 }
 void fit(int slot){
  if(!count)return;
  using namespace Render::GPU;
  JointBounds now[16];measure(Flight::fleet[slot],now);
  for(U i=0;i<count;i++){
   auto& v=scratch[i];v=trim[i];int k=v.tag&255;
   if(k>=16||initial[k].lo.x>initial[k].hi.x)continue;
   for(int j=0;j<3;j++){
    float lo=(&initial[k].lo.x)[j],a=(&initial[k].hi.x)[j]-lo;
    float start=(&now[k].lo.x)[j],b=(&now[k].hi.x)[j]-start;
    if(start==lo&&a==b)continue;
    float ratio=a>.00001f?b/a:1.f;
    (&v.p.x)[j]=start+((&v.p.x)[j]-lo)*ratio;
   }
  }
  BindBuffer(ARRAY,Flight::AirFit::meshes[slot].buffer);
  BufferSubData(ARRAY,0,32*count,scratch);
 }
};
static AirCopy air[8];
static void patchRig(const Request& cmd,B* src){
 using namespace Render::GPU;
 const int slot=cmd.rig-1;
 // A vehicle whose corners are shaped brings the shape along with every block.
 const bool shaped=slot<8&&cmd.rows>>31;static B* rows_;
 const U n=cmd.rows&0x7fffffffu;
 U stride=shaped?136:slot<8?60:32;
 if(!n||(slot<8?n>8192:slot<12?n>Kit::limit:n!=Flight::fleet[slot-12].spec.vertices))
  fail("Rig size");
 if(!cmd.bytes){if(activeRig!=cmd.rig)fail("Missing rig");return;}
 int car=0;
 B* target=nullptr;
 if(slot<8){
  car=Coach::streetType(Road::fleet[slot].kind);
  auto& body=Road::Cells::bank[car];
  body.source.need(n);body.source.n=n;
  if(shaped&&!rows_)rows_=make<B>(136*8192);
  target=shaped?rows_:(B*)body.source.v;
 }else if(slot<12){
  auto k=slot-8;
  Kit::craft(Kit::first+k);
  Kit::ocean[k].count=n;
  target=(B*)Kit::parts[k];
 }else{
  air[slot-12].begin(slot-12);
 }
 U pos=0;
 while(pos<cmd.bytes){
  if(cmd.bytes-pos<8)fail("Rig range");
  U row=((const U*)(src+pos))[0],count=((const U*)(src+pos))[1];pos+=8;
  if(row>=n||!count||count>n-row||count*stride>cmd.bytes-pos)fail("Rig patch");
  if(target)memcpy(target+row*stride,src+pos,count*stride);
  else air[slot-12].update(slot-12,row,count,src+pos);
  pos+=count*stride;
 }
 if(slot<8){
  auto& body=Road::Cells::bank[car];
  body.bend.n=0;if(shaped){body.bend.need(n);body.bend.n=n;for(U j=0;j<n;j++){memcpy((B*)body.source.v+60*j,rows_+136*j,60);memcpy((B*)body.bend.v+76*j,rows_+136*j+60,76);}}
  for(int j=0;j<body.source.n;j++)if(U(body.source[j].zone)>=24)fail("Car zone");
  // A restore reuses the baked vertices unless explicitly invalidated.
  dealloc(body.original);body.original=nullptr;
  if(shaped)Road::Cells::cover(body);
  Road::Cells::restore(body);
 }else if(slot>=12){
  air[slot-12].fit(slot-12);
  BindBuffer(ARRAY,0);
  if(activeRig!=cmd.rig){
   Flight::startMode=0;Flight::startBody(slot-12);
   Flight::plane.p=stage;Flight::plane.pilot=0;
  }
 }
 activeRig=cmd.rig;
 Render::StreetLight::reset();Render::LampShadow::reset();
}
static void isolated(Camera c,const Request& cmd){
 const int slot=int(cmd.rig)-1;
 camera=c;submitted=staticCount=overflowCount=0;
 Visibility06::wideEnd=Visibility06::shadowEnd=0;
 Visibility06::taskN=0;
 auto coach=Render::coachHook;auto aircraft=Render::aircraftHook;auto crew=Render::crewHook;
 Render::coachHook=nullptr;Render::aircraftHook=nullptr;Render::crewHook=nullptr;
 for(int k=0;k<3;k++){Terrain::sprays[k].n=0;Terrain::roots[k].n=0;}
 if(slot<0){
  for(int i=streetFirst;i<streetFirst+HighStreet::built;i++){
   const Box& b=boxes[i];
   if(!removed[i]&&b.group/100==cmd.solo){
    if(submitted>=MAX_DRAW)fail("Solo draw limit");
    visible[submitted++]={b.p,b.s*.5f,facadeInk(b),b.flags|HighStreet::taper(i),0,0};
   }
  }
  appendChanges();
 }else{
  // The ground is a shadow receiver only. Never obscure the underside.
  if(cmd.from.y>cmd.floor)visible[submitted++]={stage+V{0,cmd.floor-.11f,0},{450,.1f,450},0x83898f,0,0,0};
  if(slot<8){
   Coach::begin();Render::coachHook=coach;
   auto& model=Road::fleet[slot];
   Coach::Instance instance={};
   instance.p=stage;instance.fx=1;instance.rgb=float(model.colour);
   instance.pad[1]=model.l/2.35f;
   Coach::cars[Coach::streetType(model.kind)].batch[0].add(instance);++Coach::submittedCars;
  }else if(slot<12){
   static Actors::Hull::Damage intact;
   Actors::Model hull={stage,{1,0,0},{0,0,1},0};
   Actors::Hull::draw(intact,Kit::first+slot-8,hull,0,0);
  }else{
   Flight::drawAll=false;Flight::pending=-1;Flight::queueBody();
   Render::aircraftHook=aircraft;
  }
 }
 Render::viewLeft=0;
 Render::frame(c,W,Ht,visible,submitted,events,0,drawTime());
 Render::coachHook=coach;Render::aircraftHook=aircraft;Render::crewHook=crew;
}
