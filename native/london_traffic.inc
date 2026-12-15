// London route and parking actors only. Their seeds, actor slots, Damage,
// and recorded commands retain the original layout. Never read the driver's
// mutable Cells::pieces or submit to the driver's cuttable VAO.
namespace LondonTraffic {
namespace Kit=Coach::Street;
struct Pose {
 ParkRide06 support;
 float pitch,lean,steer;
 float lift()const{return support.lift();}
};
static Pose ride(const Seed& src,const State& a,const Damage& d){
 const auto& t=Kit::plan(src.kind);
 auto base=parkRide06(src.kind,d.missing);
 Pose p={base,base.pitch,base.lean,0};
 if(a.parked||!a.moving||a.speed<.05f||d.disabled)return p;
 // Use actual axle stations along the route. Its arc length is already
 // persisted, so suspension and steering agree on split views and reload.
 const auto& path=routes[src.route];
 V f,r;
 V nose=roadPoint(path,wrap(a.t+t.front,path.duration),f);
 V tail=roadPoint(path,wrap(a.t-t.rear,path.duration),r);
 float wheelbase=t.front+t.rear;
 float grade=clamp((nose.y-tail.y)/wheelbase,-.19f,.19f);
 float turn=clamp(r.x*f.z-r.z*f.x,-.47f,.47f);
 float g=clamp(turn*a.speed*a.speed/(9.81f*wheelbase),-.85f,.85f);
 float roll=-g*(src.kind==1?.047f:.064f);
 float dive=(a.brake?-.017f:.006f)*clamp(a.speed*.34f,0,1);
 p.pitch+=grade+dive;p.lean+=roll;p.steer=turn;
 for(int w=0;w<4;w++){
  float arm=w<2?t.front:-t.rear,side=w&1?t.track:-t.track;
  p.support.offset[w]-=arm*dive+side*roll;
 }
 return p;
}
static auto& sources(U kind){
 int id=Coach::streetType(kind);
 Kit::Cells::prepare(id);
 return Kit::Cells::bank[id].source;
}
static bool ray(const Seed& src,const State& a,const Damage& d,V p,V v,float& best,V& normal){
 auto pose=ride(src,a,d);
 v.y-=v.x*pose.pitch+v.z*pose.lean;
 auto& cells=sources(src.kind);
 bool found=false;
 for(int i=0;i<cells.n;i++){
  auto& s=cells[i];
  if(d.missing&(1u<<s.zone))continue;
  V centre=s.p,n,origin=p,dir=v;
  if(s.zone>=Kit::Wheel)centre.y+=pose.support.offset[s.zone-Kit::Wheel];
  origin.x-=s.rake*(origin.y-centre.y);dir.x-=s.rake*dir.y;
  if(!rayBox(origin,dir,centre,s.h,best,n))continue;
  found=true;n.y-=s.rake*n.x;
  normal=norm({n.x-pose.pitch*n.y,n.y,n.z-pose.lean*n.y});
 }
 return found;
}

// Match hits to actual authored zones, including the narrow windscreen and
// each door's pane. All actors share the recipe but keep independent masks.
static U tear(Damage& d,U kind,V q,float energy,float toughness){
 auto hit=Cars06::assessHit(q.x,q.y,q.z,energy,toughness,d.wear,d.crumple[0],d.crumple[1],d.fuel);
 float before=d.wear;
 d.wear=mn(1,before+hit.wearAdd);
 if(Cars06::enabled){
  for(int i=0;i<4;i++)d.crumple[i]=mn(1,d.crumple[i]+hit.crumpleAdd[i]);
  d.fuel=mn(1,d.fuel+hit.fuelAdd);
  if(hit.ignite&&!d.exploded)Cars06::ignite(d.fire);
 }
 auto& cells=sources(kind);
 U remaining=Coach::shells[Coach::streetType(kind)].available&~d.missing;
 float distance[24];
 for(float& r:distance)r=1.e10f;
 for(int i=0;i<cells.n;i++){
  auto& s=cells[i];if(!(remaining&(1u<<s.zone)))continue;
  V local=q;local.x-=s.rake*(q.y-s.p.y);
  distance[s.zone]=mn(distance[s.zone],Phys::dist2(local,s.p,s.h));
 }
 U lost=0;
 int count=int(d.wear*14)-int(before*14);
 if(energy>=18&&count<1)count=1;
 if(Cars06::enabled&&energy>=8.5f&&count<1)count=1;
 if(d.wear>=1){count+=4;d.disabled=true;}
 for(int n=0;n<count&&n<7;n++){
  int zone=-1;float best=1.e9f;
  for(U mask=remaining&~lost;mask;mask&=mask-1){
   int j=__builtin_ctz(mask);
   float dist=distance[j];
   if(dist>2.25f&&d.wear<.88f)continue;
   if((j==Kit::Floor||j==Kit::Cabin)&&d.wear<.83f&&dist>.002f)continue;
   if(j>=Kit::Wheel&&d.wear<.38f&&dist>.016f)continue;
   if(dist<best){best=dist;zone=j;}
  }
  if(zone<0)break;
  float threshold=Cars06::detachDamage(Cars06::component(zone,true));
  if(energy<threshold&&int(d.wear*14)==int(before*14)&&d.wear<1)break;
  lost|=1u<<zone;
  if(zone>=Kit::RearL&&zone<=Kit::DoorR)lost|=remaining&(1u<<(zone+10));
  if(zone==Kit::Engine||zone==Kit::Floor)d.disabled=true;
 }
 d.missing|=lost;
 if(__builtin_popcount(d.missing&0xf00000u)>=2)d.disabled=true;
 return lost;
}
static U burn(Damage& d,U kind,bool explosion){
 sources(kind);
 U remaining=Coach::shells[Coach::streetType(kind)].available&~d.missing;
 U lost=remaining&(explosion?0x3fffffu:0xffc00u);
 d.missing|=lost;d.wear=1;d.disabled=true;
 if(explosion)for(float& x:d.crumple)x=mn(1,x+.55f);
 return lost;
}

// Separate immutable instanced banks, indexed by the eight Bell designs.
// Keep transparent glazing, lamp finishes, tyre hubs and the original
// per-vertex component numbers in every LOD, including shadow geometry.
struct Mesh {U vao,vertex,index,opaque,glass;Phys::Pool<Coach::Instance> batch;};
static Mesh bank[9][3];
static void geometry(int id,int lod,Mesh& m){
 auto& cells=Kit::Cells::bank[id].source;
 Kit::solid.n=Kit::panes.n=Kit::stream.n=0;
 for(int i=0;i<cells.n;i++){
  auto& s=cells[i];
  // Even the narrow end strips make up the tyre's rolling circumference.
  bool tread=s.zone>=Kit::Wheel&&s.h.z>.08f;
  if(lod&&!tread&&s.finish!=8&&s.finish!=1&&s.finish!=2){
   V h=s.h;
   float area=mx(h.x*h.y,mx(h.x*h.z,h.y*h.z));
   if(area<(lod==1?.005f:.024f))continue;
  }
  Kit::Cells::emit(s,s.p,s.h,s.rake,false);
 }
 m.opaque=Kit::solid.n;m.glass=Kit::panes.n;
 for(int j=0;j<Kit::panes.n;j++)Kit::solid.add(Kit::panes[j]);
}
static void upload(int id,int lod,Mesh& m){
 using namespace Render::GPU;
 Kit::Cells::prepare(id);geometry(id,lod,m);
 GenVertexArrays(1,&m.vao);BindVertexArray(m.vao);
 GenBuffers(1,&m.vertex);BindBuffer(ARRAY,m.vertex);
 BufferData(ARRAY,sizeof(Kit::Vertex)*Kit::stream.n,Kit::stream.v,0x88e4);
 attribute(0,3,56,0);attribute(1,3,56,12);attribute(2,2,56,24);
 attribute(3,4,56,32);attribute(4,2,56,48);
 // GPU::attribute defaults every slot to instanced. Positions, normals,
 // swatches, axles and panel UVs must advance with the indexed vertex.
 for(int a=0;a<5;a++)VertexAttribDivisor(a,0);
 BindBuffer(ARRAY,Coach::instances);
 for(int a=0;a<11;a++){attribute(5+a,4,sizeof(Coach::Instance),16*a);VertexAttribDivisor(5+a,1);}
 GenBuffers(1,&m.index);BindBuffer(ELEMENTS,m.index);
 BufferData(ELEMENTS,4*Kit::solid.n,Kit::solid.v,0x88e4);
}
static void pass(bool shadow){
 using namespace Render::GPU;
 Coach::pass(shadow);
 if(streetMode)return;
 static int framesLogged=0;
 const bool trace=isTest&&!shadow&&framesLogged<3;
 int submitted=0,parked=0,meshes=0,triangles=0;
 if(trace)logline("LONDON TRAFFIC frame=%d coach=%d",++framesLogged,Coach::submittedCars);
 if(!Coach::submittedCars)return;
 Disable(CULL);UseProgram(shadow?Coach::depth:Coach::shade);
 for(int i=0;i<9;i++)for(int lod=0;lod<3;lod++){
  auto& m=bank[i][lod];auto& batch=m.batch;
  if(!batch.n)continue;
  if(!m.vao)upload(i+9,lod,m);
  if(trace){
   int still=0;
   for(int j=0;j<batch.n;j++)still+=batch[j].parked>0;
   parked+=still;submitted+=batch.n;meshes++;
   triangles+=int((m.opaque+m.glass)/3)*batch.n;
   logline("LONDON TRAFFIC mesh=%d lod=%d vao=%u vbo=%u ebo=%u opaqueIndices=%u glassIndices=%u instances=%d parked=%d",
           i+9,lod,m.vao,m.vertex,m.index,m.opaque,m.glass,batch.n,still);
  }
  BindVertexArray(m.vao);BindBuffer(ARRAY,Coach::instances);
  BufferData(ARRAY,sizeof(Coach::Instance)*batch.n,batch.v,STREAM);
  DrawElementsInstanced(TRIS,m.opaque,UINT32,nullptr,batch.n);
  if(!shadow&&m.glass){
   Enable(BLEND);BlendFunc(0x0302,0x0303);DepthMask(0);
   DrawElementsInstanced(TRIS,m.glass,UINT32,(const void*)(size_t(m.opaque)*4),batch.n);
   DepthMask(1);Disable(BLEND);
  }
 }
 BindVertexArray(boxVao);Enable(CULL);
 if(trace)logline("LONDON TRAFFIC batches=%d road=%d parked=%d triangles=%d",meshes,submitted-parked,parked,triangles);
}
static void begin(){
 if(streetMode){
  if(Render::coachHook==pass)Render::coachHook=Coach::pass;
  return;
 }
 if(Render::coachHook==Coach::pass)Render::coachHook=pass;
 for(auto& model:bank)for(auto& m:model)m.batch.n=0;
}
static void submit(const Seed& src,const State& a,const Damage& d,U paint,float distance2){
 auto pose=ride(src,a,d);
 auto& t=Kit::plan(src.kind);
 Coach::Instance v{};
 v.p=a.p;v.p.y+=pose.lift();v.fx=a.dir.x;v.fz=a.dir.z;
 v.rgb=float(paint&0xffffffu);v.turn=pose.steer;
 v.crumple=Cars06::packCrumple(d.crumple);
 v.tilt=pose.pitch;v.bank=pose.lean;v.brake=float(a.brake);v.parked=float(a.parked);
 v.pad[0]=float(d.missing);v.pad[1]=t.l/2.35f;v.pad[2]=t.belt;
 int count=d.count<5?d.count:5;
 v.count=float(count+16*int(d.wear*15+.5f)+256*int(d.fire*15+.5f));
 for(int j=0;j<count;j++){
  auto& h=d.dent[j];v.hits[j]={{h.centre.z,h.centre.y,-h.centre.x},h.radius};
 }
 for(int j=0;j<4;j++){
  v.paths[j]=a.parked?a.stride:a.t;v.offsets[j]=pose.support.offset[j];
 }
 float size=src.kind==1?1.85f:1.f;
 int lod=(d.missing||distance2<52*52*size)?0:distance2<134*134*size?1:2;
 bank[Coach::streetType(src.kind)-9][lod].batch.add(v);
 ++Coach::submittedCars;
}
}
