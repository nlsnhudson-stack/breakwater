// Included in Live after detached06.inc. Only the new Bell commands call
// these functions. Their inputs come entirely from the command and the
// surviving shell at this point in the edit stream.
namespace StreetChips {
namespace Bits=Phys::Patch::CarBits;
static U allowed,finish;
static bool sever;
static void collect(int zone,V p,V h,U ink){
 if(U(zone)>=24||!(allowed&(1u<<zone)))return;
 ink&=0x7fffffffu; // the engine marker describes attached systems only
 if(!(ink&0xffffffu))ink|=finish;
 bool glass=(ink>>24)==5;
 float span=zone>=20?1.19f:glass?(sever?.255f:.16f):sever?.92f:.43f;
 Bits::add(zone,p,h,ink,span);
}
static void begin(U colour,U zones,bool release){
 Bits::clear();allowed=zones;finish=colour&0xffffffu;sever=release;
}
static void launch(V foot,float yaw,float speed,V centre){
 if(!Bits::cells.n)return;
 auto basis=Phys::rotation(yaw,0);
 Bits::build(-1,[&](int id,const Bits::Cell& c){
  auto& b=Phys::bodies[id];U seed=Phys::mix(id*239u+c.zone*167u+simTick*97u);
  float u=Phys::noise(seed),v=Phys::noise(seed+1),w=Phys::noise(seed+2);
  bool tyre=c.zone>=20,glass=b.material==5;
  V outward=b.center-centre;
  float hand=b.center.z<0?-1.f:1.f;
  // Fan the cut out from the torn edge. Broad panels carry more of the
  // original motion, glass scatters and a wheel keeps rolling on its axle.
  outward=norm(outward+V{(u-.5f)*.37f,.08f+.17f*v,hand*(.29f+.25f*w)});
  b.r=basis;b.yaw=b.oldYaw=yaw;b.ext=basis.extent(b.half);
  b.p=b.prev=foot+basis.turn(b.center+outward*.019f);
  float scale=(sever?.86f:1.f)*clamp(.87f+ab(speed)*.024f,.87f,1.65f);
  float spray=scale*(glass?3.6f+2.1f*u:1.65f+1.57f*u)/(1.f+b.mass);
  V velocity=outward*spray+V{speed*(sever?.87f:.72f),.55f+.82f*w,hand*.41f};
  if(tyre)velocity={speed*.89f,.42f+.8f*w,hand*(1.35f+1.45f*u)};
  b.v=basis.turn(velocity);
  float spin=(glass?13.f:sever?5.f:8.8f)*scale;
  b.spin=(u-.5f)*spin;b.roll=(v-.5f)*spin;
  b.spinPitch=tyre?clamp(-speed*1.56f,-18.f,18.f):(w-.5f)*spin;
  puff({b.p,clamp(.17f+spray*.045f,.16f,.49f),c.ink&0xffffffu,
        PuffVisualOnly|U(b.material),b.v});
 });
 Phys::updateCounts();
}
}
void streetChips(int type,V lo,V hi,V foot,float yaw,float speed,U colour,U missing){
 StreetChips::begin(colour,~missing,false);
 Coach::Street::visitRemoved(type,lo,hi,StreetChips::collect);
 StreetChips::launch(foot,yaw,speed,(lo+hi)*.5f);
}
void streetSevered(int type,V foot,float yaw,float speed,U colour,U zones){
 auto& shell=Coach::Street::live(type);
 StreetChips::begin(colour,zones,true);
 for(U mask=zones&shell.available;mask;mask&=mask-1){
  int zone=__builtin_ctz(mask);auto& cells=shell.zone[zone];
  for(int i=0;i<cells.n;i++){
   auto& c=cells[i];StreetChips::collect(zone,c.p,c.h,c.ink);
  }
 }
 StreetChips::launch(foot,yaw,speed,{0,.73f,0});
}
