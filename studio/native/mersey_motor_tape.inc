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
// Keep a full sample every second tick, plus exact visibility and release
// masks at 60 Hz. Retain the latest odd endpoint when its partner isn't
// available yet. Two extra samples straddle a wrapped or partial interval.
struct Pair {int tick,odd;Pose poses[slots];U status[slots];};
constexpr int pairs=(capacity+1)/2+2;
struct Track {Pair frames[pairs];int last;Pose endpoint[slots];};
constexpr int bytes=sizeof(Track);
static_assert(sizeof(Pose)==32&&bytes<9*1024*1024);
static Track* ring;
static B shade(float amount){return B(clamp(amount,0,1)*255.f+.5f);}
static void record(){
 if(!cityFleet()||!Actors::streetInstalled||Actors::streetCars!=slots){
  if(ring){
   auto& pair=ring->frames[simTick/2%pairs];
   (simTick&1?pair.odd:pair.tick)=-1;
  }
  return;
 }
 if(!ring)ring=make<Track>(1);
 auto& pair=ring->frames[simTick/2%pairs];
 bool odd=simTick&1;
 if(odd)pair.odd=ring->last=simTick;else pair.tick=simTick;
 auto* poses=odd?ring->endpoint:pair.poses;
 for(int j=0;j<slots;j++){
  int id=Actors::nRoad+j;
  auto& pose=poses[j];auto& a=Actors::states[id];auto& d=Actors::dents[id];
  pose.p=a.p;pose.stride=a.stride;
  pose.heading=int16_t(atan2f(a.dir.z,a.dir.x)*10000);
  pose.speed=int16_t(clamp(a.speed,-200,200)*128);
  pose.steer=int8_t(clamp(a.check,-1,1)*127);
  pose.missing=d.missing;pose.wear=shade(d.wear);pose.fire=shade(d.fire);
  for(int k=0;k<4;k++)pose.crumple[k]=shade(d.crumple[k]);
  pose.flags=B(a.hidden|a.committed<<1|a.moving<<2|a.brake<<3|d.disabled<<4|d.exploded<<5);
  if(odd)pair.status[j]=d.missing|(U(pose.flags)<<24);
 }
}
static void show(){
 if(!cityFleet()||!ring||!Actors::streetInstalled||Actors::streetCars!=slots)return;
 auto& pair=ring->frames[simTick/2%pairs];
 bool odd=simTick&1;
 if((odd?pair.odd:pair.tick)!=simTick)return;
 auto& next=ring->frames[(simTick/2+1)%pairs];
 auto* first=pair.poses;auto* second=first;
 if(odd){
  if(simTick==ring->last)first=second=ring->endpoint;
  else if(next.tick==simTick+1){
   second=next.poses;
   if(pair.tick!=simTick-1)first=second;
  }else if(pair.tick!=simTick-1)return;
 }
 for(int j=0;j<slots;j++){
  int id=Actors::nRoad+j;
  auto& a=Actors::states[id];auto& d=Actors::dents[id];
  auto& old=first[j];auto& after=second[j];
  U mask=odd?pair.status[j]&0xffffffu:old.missing;
  B flags=odd?B(pair.status[j]>>24):old.flags;
  // A vehicle can be parked anywhere following a drive. Never interpolate
  // from the hidden actor's old location across a transfer.
  auto& pose=(old.flags&1)&&!(flags&1)?after:old;
  float u=first==second||(after.flags&1)||Actors::sq(after.p-pose.p)>9?0.f:.5f;
  float yaw=pose.heading*.0001f,delta=(after.heading-pose.heading)*.0001f;
  if(delta>3.141593f)delta-=6.2831853f;
  if(delta< -3.141593f)delta+=6.2831853f;
  yaw+=delta*u;
  a.p=pose.p+(after.p-pose.p)*u;a.stride=pose.stride+(after.stride-pose.stride)*u;
  a.dir={cosf(yaw),0,sinf(yaw)};
  a.speed=pose.speed/128.f;a.check=pose.steer/127.f;
  a.hidden=flags&1;a.committed=flags&2;a.moving=flags&4;a.brake=flags&8;
  d.disabled=flags&16;d.exploded=flags&32;
  d.missing=mask;d.wear=pose.wear/255.f;d.fire=pose.fire/255.f;
  for(int k=0;k<4;k++)d.crumple[k]=pose.crumple[k]/255.f;
 }
}
}
