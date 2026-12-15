// Live::Tape. These images are for visible rewind only. Disk loads and
// the last replay tick restore exact actor records through motorRestore.
// Street chips and structural cuts continue to come from the edit journal.
namespace HavenRoad {
constexpr int slots=Cars06::merseySlots;
struct Pose {
 V p;float stride;
 int16_t heading,speed;
 U missing;
 B wear,fire,crumple[4],flags;
 int8_t steer;
};
struct Image {int tick;Pose cars[slots];};
constexpr int bytes=capacity*sizeof(Image);
static_assert(sizeof(Pose)==32&&bytes<9*1024*1024);
static Image* ring;
static B shade(float amount){return B(clamp(amount,0,1)*255.f+.5f);}
static void record(){
 if(!merseyMode||!Actors::streetInstalled||Actors::streetCars!=slots){
  if(ring)ring[simTick%capacity].tick=-1;
  return;
 }
 if(!ring)ring=make<Image>(capacity);
 auto& frame=ring[simTick%capacity];frame.tick=simTick;
 for(int j=0;j<slots;j++){
  int id=Actors::nRoad+j;
  auto& pose=frame.cars[j];auto& a=Actors::states[id];auto& d=Actors::dents[id];
  pose.p=a.p;pose.stride=a.stride;
  pose.heading=int16_t(atan2f(a.dir.z,a.dir.x)*10000);
  pose.speed=int16_t(clamp(a.speed,-200,200)*128);
  pose.steer=int8_t(clamp(a.check,-1,1)*127);
  pose.missing=d.missing;pose.wear=shade(d.wear);pose.fire=shade(d.fire);
  for(int k=0;k<4;k++)pose.crumple[k]=shade(d.crumple[k]);
  pose.flags=B(a.hidden|a.committed<<1|a.moving<<2|a.brake<<3|d.disabled<<4|d.exploded<<5);
 }
}
static void show(){
 if(!merseyMode||!ring||!Actors::streetInstalled||Actors::streetCars!=slots)return;
 auto& frame=ring[simTick%capacity];if(frame.tick!=simTick)return;
 for(int j=0;j<slots;j++){
  int id=Actors::nRoad+j;
  auto& pose=frame.cars[j];auto& a=Actors::states[id];auto& d=Actors::dents[id];
  float yaw=pose.heading*.0001f;
  a.p=pose.p;a.stride=pose.stride;a.dir={cosf(yaw),0,sinf(yaw)};
  a.speed=pose.speed/128.f;a.check=pose.steer/127.f;
  a.hidden=pose.flags&1;a.committed=pose.flags&2;a.moving=pose.flags&4;a.brake=pose.flags&8;
  d.disabled=pose.flags&16;d.exploded=pose.flags&32;
  d.missing=pose.missing;d.wear=pose.wear/255.f;d.fire=pose.fire/255.f;
  for(int k=0;k<4;k++)d.crumple[k]=pose.crumple[k]/255.f;
 }
}
}
