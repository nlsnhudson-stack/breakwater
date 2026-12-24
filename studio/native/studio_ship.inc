// One private test berth hosts the current project. Restore its stock values
// when the live worker moves back to a library ship.
namespace StudioShip {
 namespace K=Actors::MarineKit;
 namespace H=Actors::Hull;
 namespace M=Live::Marine;
 namespace Helm=Actors::Helm;
 struct Profile {
  Helm::Spec motion;
  float deck,area,volume,aft,split,bow,floor,roof,outer;
  V eye;float half,beam,height,forwardSplit;
 };
 static_assert(sizeof(Profile)==92);
 static Profile stock;
 static void configure(Profile p){
  if(!stock.motion.tonnes){
   auto& h=H::holds[8];
   stock={Helm::hulls[8],H::deck[8],H::planeArea(8),H::volume[8],h.aft,0,h.bow,h.floor,h.roof,h.outer,
    K::bridge(8),K::length[8],K::beam[8],K::height[8]};
  }
  K::custom=p.motion.tonnes>0;
  if(!K::custom)p=stock;
  if(!(p.motion.tonnes>0&&p.motion.ahead>0&&p.motion.astern>0&&p.motion.lag>0&&
       p.area>0&&p.volume>0&&p.split>p.aft&&p.split<p.bow&&p.roof>p.floor&&p.outer>.1f))fail("Ship settings");
  Helm::hulls[8]=p.motion;
  K::helmEye=p.eye;K::length[8]=p.half;K::beam[8]=p.beam;K::height[8]=p.height;
  K::mass[8]=K::custom?clamp(__builtin_sqrtf(p.motion.tonnes)*.19f,.5f,14.f):1.78f;
  H::deck[8]=H::authoredDeck[8]=p.deck;
  H::holds[8]={p.aft,p.bow,p.floor,p.roof,0,p.outer};
  H::bulkhead=p.split;H::forwardBulkhead=p.forwardSplit;H::waterplane=p.area;H::volume[8]=p.volume;
  M::names[8]=K::custom?"Studio vessel":"Fishing trawler";
  for(int i=0;i<6;i++){
   auto& stop=M::OnDeck::stops[2][i];
   if(!K::custom)stop=M::OnDeck::authored[2][i];
   else if(i==5)stop={"Bridge",p.eye-V{0,1.61f,0},0,-.12f};
   else stop={"Main deck",{p.half*(i-2)*.32f,p.deck,i%2?p.outer*.76f:-p.outer*.76f},0,-.14f};
  }
  logline("STUDIO VESSEL custom=%d mass=%.2f speed=%.2f thrust=%.2f area=%.2f bulkhead=%.2f cells=%d aft_m3=%.2f bow_m3=%.2f",
    int(K::custom),Helm::hulls[8].tonnes,Helm::hulls[8].ahead,Helm::hulls[8].thrust,H::planeArea(8),H::division(8),H::bays(8),H::capacity(8,0),H::capacity(8,1));
 }
 static void load(){
  if(!opt("--custom-vessel"))return;
  Profile p;::H f=openf("studio.ship");
  if(!valid(f)||GetFileSize(f,nullptr)!=sizeof p||!get(f,&p,sizeof p)||!(p.motion.tonnes>0))fail("Ship file");
  closef(f);configure(p);
 }
}
