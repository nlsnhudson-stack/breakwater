// Include after win.h. The game thread publishes only small snapshots.
// All driver calls, including opening and preparing the device, run on a
// dedicated worker. No sample assets or changes to Windows volume.
#pragma once
namespace Live {namespace Flight {V sound();}}
namespace Audio {
// Copy only the audible controls. The worker never reads live vehicle data.
struct CarState {bool disabled,reverse,sport,airborne,inside,diesel,bike;};
enum Kind { Burst,CarCrash,PlaneCrash,Tear,Scrape,Collapse,Flyby,Tinkle,Bend,Settle,Fire,
 BearingCrack,BeamShear,FallRush,RubbleTail,StreetContact,HullImpact,HullSplit,
 GunShot,RocketFire,ChargeSet,HammerSwing,HammerHit,BigBlast,ShipAlarm,FlakShot,MissileRun,TrainHorn,KindCount };
namespace Mixer {
struct Signal {V p,v;float power;int material;bool blocked;};
static bool obstructed(V eye,V source);
constexpr int RATE=48000, N=480, BUFFERS=5, VOICES=52, QUEUE=128;
constexpr float SEC=1.f/RATE, TAU=6.28318530718f;
#pragma pack(push,1)
struct Format {
 uint16_t format,channels;
 U rate,bytesPerSec;
 uint16_t blockAlign,bitsPerSample,extra;
};
#pragma pack(pop)
struct Header {
 int16_t* data;
 U bytes,recorded;
 Q user;
 volatile U flags;
 U loops;
 Header* next;
 Q reserved;
};
static_assert(sizeof(Format)==18&&sizeof(Header)==48);
struct WinMM {
 H library,device;
 U (*open)(H*,U,const Format*,Q,Q,U);
 U (*prepare)(H,Header*,U);
 U (*unprepare)(H,Header*,U);
 U (*write)(H,Header*,U);
 U (*reset)(H);
 U (*close)(H);
 int (*unload)(H);
 bool load(){
  auto kernel=GetModuleHandleA("kernel32.dll");
  auto systemDir=(U(*)(char*,U))GetProcAddress(kernel,"GetSystemDirectoryA");
  unload=(int(*)(H))GetProcAddress(kernel,"FreeLibrary");
  if(!systemDir||!unload)return false;
  char path[1024];
  U size=systemDir(path,sizeof path);
  constexpr char leaf[]="\\winmm.dll";
  if(!size||size>sizeof(path)-sizeof(leaf))return false;
  memcpy(path+size,leaf,sizeof leaf);
  library=LoadLibraryA(path);
  if(!library)return false;
  #define BW_AUDIO_LOAD(id,name) id=(decltype(id))GetProcAddress(library,"waveOut" #name);if(!id)return false
  BW_AUDIO_LOAD(open,Open);BW_AUDIO_LOAD(prepare,PrepareHeader);
  BW_AUDIO_LOAD(unprepare,UnprepareHeader);BW_AUDIO_LOAD(write,Write);
  BW_AUDIO_LOAD(reset,Reset);BW_AUDIO_LOAD(close,Close);
  #undef BW_AUDIO_LOAD
  return true;
 }
};
static H wake,worker;
static U stopping,readAt,writeAt;
static int status;
static bool reported;
static float elapsed;
struct WindRequest {float strength,pan;};
// Producer only. The consumer takes a copy through the normal snapshot queue.
static WindRequest requestedWind;
struct Drivetrain {
 float speed,slip,pedal,brake,mass,life;
 CarState state;
};
static Drivetrain requestedDrive;
static Drivetrain road;
struct BoatSound {
 float speed,drive,tonnes,flood,ingress,gain,pan;
 int identity;
};
// Only these two candidates cross the snapshot queue, even at a busy quay.
struct MarinePair {BoatSound boat[2];};
static MarinePair requestedBoats,boats;
static int boatAge;
static U sceneId,busId;
struct Scene;
struct Update {
 U scene;
 Signal accents[KindCount];
 Phys::LandingSound falls[16];
 Camera view;
 int moving;
 float speed,enclosure;
 V flight;
 WindRequest opening;
 Drivetrain drive;
 MarinePair marine;
 float strength[18];
 Puff hits[18];
};
static Update frames[QUEUE];
static float roll01();
static int underruns;
static Header headers[BUFFERS];
static int16_t output[BUFFERS][2*N];
static U rng;
static float roll(){
 rng^=rng<<13;rng^=rng>>17;rng^=rng<<5;
 return (rng>>8)*(1.f/16777216.f);
}
static float roll01(){static U s=0x6a09e667u;s^=s<<13;s^=s>>17;s^=s<<5;return (s>>8)*(1.f/16777216.f);}
static float noise(){return roll()*2.f-1.f;}
static float approach(float& old,float target,float coeff){
 old+=(target-old)*coeff;
 if(ab(old)<1.e-18f)old=0;
 return old;
}
static float decay(float time){return 1.f-SEC/time;}
static bool inAircraftCabin(V flight){return ab(flight.z)>.1f&&ab(flight.z)<.78f;}
static Camera view;
static float speed,activity,nearby,enclosure;static V airframe;
static int vehicleAge;
#include "hybrid.inc"
#include "sound_bank.inc"
#include "destruction06.inc"
struct Candidate {Puff hit;float rank;};
// The moving cabin's rush has its own random stream. Opening a window never
// changes which pitch, timing or material the next impact voice receives.
struct CabinWind {
  BedAudio::Loop opening;
 WindRequest goal;
 int stale;
 U seed;
 float port,starboard,edge,core,deep,air,whisper,gust,cover;
 float white(){
  seed^=seed<<13;seed^=seed>>17;seed^=seed<<5;
  return (seed>>8)*(1.f/8388608.f)-1.f;
 }
 void fill(float* l,float* r){
  // Long menu pauses stop publishing snapshots. Let the air die away,
  // including in a frozen scene, without choking on individual frame stalls.
  if(stale<28)++stale;else goal={};
  if(goal.strength==0&&port<.00002f&&starboard<.00002f){port=starboard=0;return;}
  if(!seed)seed=0x892ef37bu;
  float left=goal.strength*__builtin_sqrtf(.5f-.41f*goal.pan);
  float right=goal.strength*__builtin_sqrtf(.5f+.41f*goal.pan);
  for(int i=0;i<N;i++){
   // Smooth the two ear gains, including changes in heading. A 56 ms
   // attack and 116 ms release keep a ragged edge from clicking.
   float a=approach(port,left,left>port?.00037f:.00018f);
   float b=approach(starboard,right,right>starboard?.00037f:.00018f);
   float flow=(a+b)*.707107f,x=white(),y=white();
   float ripple=clamp(approach(gust,y,.00067f)*14,-.24f,.24f);
   // Low turbulent pressure and a softer band of edge hiss both brighten
   // as flow rises. A small diffuse side channel gives the cabin width.
   float fast=approach(edge,x,.091f+flow*.121f);
   float body=approach(core,fast,.028f+flow*.024f);
   float buffeting=body-approach(deep,body,.0067f);
   float jet=(.31f*buffeting+.097f*(fast-body))*(1+ripple);
   if(mapMode)jet=.8f*jet+.28f*opening.next(BedAudio::Breach,.73f+.31f*flow)*(1+ripple);
   float high=approach(air,y,.215f);
   float width=.024f*(high-approach(whisper,high,.072f));
   // Only the new layer yields to a nearby crash. Never scale the impact,
   // its reflections or the existing engine and street mix.
   float event=mn(1.f,(ab(l[i])+ab(r[i]))*1.7f);
   float headroom=1-.48f*approach(cover,event,event>cover?.012f:.00018f);
   l[i]+=(jet+width)*a*headroom;r[i]+=(jet-width)*b*headroom;
  }
 }
};
static CabinWind cabinWind;
static constexpr int optionsPerKind=6;
static Signal pending[KindCount][optionsPerKind];
static V previousEar;
static float relevance(const Signal& s,V eye){
 if(s.power<=0)return 0;
 float dist=len(s.p-eye);return dist>(mapMode?4200:490)?0:s.power/(1+.026f*dist);
}
static void resetBus();
#include "sound_world.inc"
static Scene scenes[QUEUE];
static void receive(){
 U index=__atomic_load_n(&readAt,__ATOMIC_RELAXED);
 U end=__atomic_load_n(&writeAt,__ATOMIC_ACQUIRE);
 Candidate chosen[18]={};Signal cues[KindCount]={};
 int moving=0;
 if(index==end){
  // Pausing publication must not leave the last aircraft or road motor
  // at full power. Their normal envelopes take care of the release.
  if(vehicleAge<28&&++vehicleAge==28){
    airframe={};speed=0;
    for(auto& a:scene.jets)a.gain=0;
    for(auto& a:scene.cars)a.gain=0;
    for(auto& a:scene.trains)a.gain=0;
   }
  return;
 }
 vehicleAge=0;
 const Update& latest=frames[(end-1)&(QUEUE-1)];
 if(latest.scene!=busId){resetBus();busId=latest.scene;}
 while(index!=end){
  const Update& msg=frames[index&(QUEUE-1)];
  if(msg.scene!=busId){++index;continue;}
  for(int j=0;j<KindCount;j++)if(msg.accents[j].power&&relevance(msg.accents[j],latest.view.eye)>relevance(cues[j],latest.view.eye))cues[j]=msg.accents[j];
  view=msg.view;enclosure=msg.enclosure;moving=msg.moving;speed=msg.speed;airframe=msg.flight;
  road=msg.drive;
  boats=msg.marine;boatAge=0;
  if(road.life>0)speed=0;
  for(auto& s:msg.falls)if(s.count){Rubble::take(s);nearby=mx(nearby,mn(1.f,s.energy/2500.f)/(1+.031f*len(s.at-view.eye)));}
  if(mapMode)World3::take(scenes[index&(QUEUE-1)]);
  cabinWind.goal=msg.opening;cabinWind.stale=0;
  for(int i=0;i<18;i++)if(msg.strength[i]>chosen[i].rank)chosen[i]={msg.hits[i],msg.strength[i]};
  index++;
 }
 __atomic_store_n(&readAt,index,__ATOMIC_RELEASE);
 activity=moving>0?float(moving)/(190.f+moving):0.f;
 // A street car has a single primary contact. Keep independently broken
 // panes, but do not repeat the same impact on each newly cut wall cell.
 if(cues[StreetContact].power>0){
  accent(StreetContact,cues[StreetContact]);cues[StreetContact]={};
 }
 for(int j=0;j<KindCount;j++){
  if((j==Settle||j==CarCrash)&&StreetImpact::covered(cues[j].p))continue;
  if(mapMode&&cues[j].power>0&&j==BigBlast){
   World3::boom(cues[j].p,cues[j].power,cues[j].blocked);
   continue;
  }
  if(mapMode&&cues[j].power>0&&(j==Burst||j==PlaneCrash)&&len(cues[j].p-view.eye)>490)
   World3::boom(cues[j].p,cues[j].power*.65f,cues[j].blocked);
  accent(Kind(j),cues[j]);
 }
 for(auto& hit:chosen)if(hit.rank>0&&StreetImpact::covered(hit.hit.p)){
  if((hit.hit.mat&255)==5&&!StreetImpact::previous.pane){
   StreetImpact::glass(hit.hit.p,hit.hit.strength*.67f);
  }
  hit.rank=0;
 }
 // A pane is one brief shatter. Decorative particles never enter this
 // selection. Never double the attack with a second sustained glass voice.
 int glass=chosen[5].rank>chosen[14].rank?5:14;
 if(chosen[glass].rank>.015f){
  const Puff& e=chosen[glass].hit;
  accent(Tinkle,{e.p,{},e.strength*(moving>160?.4f:1.f),5});
 }
 chosen[5].rank=chosen[14].rank=0;
 // Select contacts by material and proximity, leaving the heavy bank for
 // structural releases and mass-weighted impacts. Keep isolated hits crisp.
 for(int k=0;k<3;k++){
  int best=-1;
  for(int i=0;i<18;i++)if(chosen[i].rank>.001f&&
     !Rubble::blocking[i%9]&&(best<0||chosen[i].rank>chosen[best].rank))best=i;
  if(best<0)break;
  auto& c=chosen[best];int material=best%9;
  auto& e=c.hit;float power=clamp(e.strength,.025f,1.f);
  nearby=mx(nearby,c.rank);
  float level=material==8?.11f:material==7?.31f:material==4?.52f:.83f;
  float detail=moving>200?.22f:moving>40?.45f:1.f;
  if(moving>0&&cooldown[Burst]>0)detail=mx(detail,.74f);
  Rubble::play(Rubble::surface(material),e.p,power*level*detail,0,1.21f-.31f*power);
  Rubble::blocking[material]=(moving>40?11:6)+int(roll()*7);
 }
}
// Two unequally timed, damped reflections give concrete surfaces a short
// stereo return without feeding the wind or distant traffic back into it.
// Long paths across the street. The four independent paths diffuse the
// impulse on each return. Loss in the feedback damps the upper end first.
template<int span>struct Return {
 float samples[span],air;int pos;
 float read(){return approach(air,samples[pos],.236f);}
 void feed(float v){samples[pos]=v;if(++pos==span)pos=0;}
};
struct Facades {
 Return<4517> nearL;Return<6823> nearR;Return<8171> farL;Return<9613> farR;
 void scatter(float& l,float& r){
  float a=nearL.read(),b=nearR.read(),c=farL.read(),d=farR.read();
  float same=.238f*(a+b),side=.238f*(a-b),back=.238f*(c+d),diff=.238f*(c-d);
  nearL.feed(l+same+back);nearR.feed(r+side+diff);
  farL.feed(.75f*r+same-back);farR.feed(.75f*l+side-diff);
  l+=.104f*(a+.74f*c+.57f*d);r+=.104f*(b+.76f*d+.53f*c);
 }
};
struct Echo {
 Facades reflections;
 float lineL[2459],lineR[3571],a,b,inside,softL,softR,wallL[743],wallR[977];int wi,wj;
 int i,j;
 void add(float& l,float& r){
  float x=approach(a,lineL[i],.41f),y=approach(b,lineR[j],.37f);
  lineL[i]=l+.34f*y;lineR[j]=r+.29f*x;
  if(++i==2459)i=0;
  if(++j==3571)j=0;
  l+=.163f*y+.066f*x;r+=.163f*x+.066f*y;
  reflections.scatter(l,r);
  // Early reflections in a room or a closed cabin. Smooth transitions across
  // windows, wounds and doorways instead of switching the filter abruptly.
  approach(inside,enclosure,.00047f);
  float u=wallL[wi],v=wallR[wj];
  wallL[wi]=l+.27f*v;wallR[wj]=r+.31f*u;
  if(++wi==743)wi=0;
  if(++wj==977)wj=0;
  l+=inside*(.21f*u+.11f*v+.53f*(approach(softL,l,.14f)-l));
  r+=inside*(.21f*v+.11f*u+.53f*(approach(softR,r,.14f)-r));
 }
};
struct Osc {
 float phase;
 float step(float hz){
  phase+=hz*SEC;
  if(phase>=1.f)phase-=1.f;
  float t=phase*2.f-1.f;
  float s=t*(4.f-4.f*ab(t));
  return s*(.775f+.225f*ab(s));
 }
};
struct Bed {
 float tyre,engineSpeed,deep,body,low,airL,airR,hissL,hissR,bass,crossing,pass,interval,busNoise,roadLevel,startup;
 Osc engine,passing,order,chirp,compressor,fanA,fanB,propeller;
 float spool,rush,jet,prop,fanL,fanR;
 // A turbine has independent low and high spools. A piston aircraft
 // pulses on blade passage even before airspeed builds at take-off.
 Osc spoolA,spoolB,propHarmonic,shaft;
 float lp,corona,wander,turbulence,baseRev,motorCase,airbox;
 float compressorLow,compressorBand,propLow,propBand;
 float exhaustLow,exhaustBand,skinLow,skinBand,ventLow,ventBand;
 float glass,glassL,glassR,flutter;
 static float resonator(float x,float& low,float& band,float k,float loss){
  band+=k*(x-low-loss*band);low+=k*band;return band;
 }
 void fill(float* l,float* r){
  // A quiet city floor, an occasional passing diesel and a short distant
  // pedestrian crossing cycle. Thin out the street layer at altitude.
  float street=1.f/(1.f+mx(0.f,view.eye.y-4.f)*.022f);
  float central=1.f/(1.f+.00000051f*(view.eye.x*view.eye.x+view.eye.z*view.eye.z));
  float rumble=activity*nearby;
  nearby=nearby>1.e-6f?nearby*.987f:0.f;
  float desired=clamp(speed,0.f,82.f);
  // Flight::sound sends signed gain (0.52 inside, 1 outside). Keep the
  // broken-window rush on its own path, on the listener's side of the glass.
  float seated=inAircraftCabin(airframe)?1.f:0.f;
  float gear=mn(5.f,float(int(engineSpeed/10.f)));
  float hz=42.f+3.3f*engineSpeed/(1.f+.36f*gear);
  for(int i=0;i<N;i++){
   float x=noise(),y=noise(),m=(x+y)*.5f;
   float a=approach(airL,x,.048f),b=approach(airR,y,.051f);
   float highL=x-approach(hissL,x,.49f),highR=y-approach(hissR,y,.47f);
   approach(roadLevel,street,.00018f);
   float sl=(.028f*a+.00166f*highL)*roadLevel;
   float sr=(.028f*b+.00166f*highR)*roadLevel;
   // Irregular pass-by with a short pneumatic exhale on the receding side.
   if(interval<=0.f){interval=13.f+roll()*16.f;pass=0.f;}
   interval-=SEC;pass+=SEC;
   if(pass<8.5f){
    float travel=(pass-4.25f)*.64f;
    float spread=travel/(1.f+ab(travel));
    float proximity=mx(0.f,1.f/(1.f+travel*travel)-.119f);
    float engineNote=passing.step(84.f-8.f*spread);
    float bus=.0084f*engineNote+.037f*approach(busNoise,m,.105f);
    float brake=mx(0.f,1.f-ab(pass-5.39f)*2.31f);
    bus+=.016f*brake*brake*(highL+highR);
    bus*=proximity*roadLevel;
    sl+=bus*(1.f-spread);sr+=bus*(1.f+spread);
   }
   if(crossing<=0.f)crossing=28.f+roll()*20.f;
   crossing-=SEC;
   if(crossing<1.75f&&crossing>0.f){
    float f=crossing*5.f;
    float edge=mx(0.f,1.f-ab((f-int(f))-.5f)*2.9f);
    float pulse=chirp.step(1030.f)*.00295f*edge*roadLevel*central*mn(1.f,(1.75f-crossing)*9.f);
    sl+=pulse;sr+=.52f*pulse;
   }
   float rpm=approach(spool,airframe.x,.0003f);
   float turbine=approach(jet,mx(0,airframe.z),.00047f);
   float piston=approach(prop,mx(0,-airframe.z),.00047f);
   float wind=approach(rush,clamp(airframe.y*.0084f,0,1)*ab(airframe.z),.00035f);
   if(wind+turbine+piston>.0001f){
    float left=approach(fanL,a,.092f),right=approach(fanR,b,.081f);
    float drift=clamp(approach(wander,m,.00071f),-.024f,.024f);
    float fuel=clamp(rpm,0,1.16f);
    float rev=approach(lp,fuel,fuel>lp?.000095f:.000065f);
    float fan=(1+drift*.21f)*(39+126*rev);
    float core=fanA.step(fan),harmonic=fanB.step(fan*2.018f);
    float whistle=(279+1365*fuel)*(1+drift*.14f);
    float whine=compressor.step(whistle)*.0046f;
    float hum=spoolA.step(.508f*fan),twin=spoolB.step(fan*1.026f);
    float bladeRate=(16+58*fuel)*(1+drift*.58f);
    float blade=propeller.step(bladeRate),beat=propHarmonic.step(2*bladeRate);
    float cycle=shaft.step(.5f*bladeRate);
    float gust=clamp(1+approach(turbulence,x,.00055f)*11,.63f,1.42f);
    float turbineNoise=resonator(m,compressorLow,compressorBand,.031f+rev*.067f,.48f);
    // Blade passages pulse the air. A narrow firing pulse excites the
    // engine case at a fixed frequency, alternating on the two banks.
    float stroke=mx(0,blade);stroke*=stroke;
    float propWash=(.38f+1.47f*stroke)*(1+.16f*cycle);
    float pressure=resonator(m*propWash,propLow,propBand,.019f+fuel*.016f,.23f);
    float firing=resonator(stroke*stroke*(1+.25f*cycle)+m*stroke,exhaustLow,exhaustBand,.049f,.41f);
    float pistonMotor=piston*fuel*(.031f*blade+.014f*beat+.013f*cycle+.17f*pressure+.043f*firing);
    // A loaded fan develops a sharper harmonic edge. Turbulent exhaust
    // builds later than the compressor and spools down on its own.
    float edge=mx(0,core);edge*=edge;
    float buzz=edge*edge-.1875f;
    float efflux=resonator(m*(1+.38f*core),ventLow,ventBand,.008f+.006f*rev,.48f);
    float jetMotor=turbine*(fuel*(whine+.093f*turbineNoise)
       +rev*(.011f*core+.006f*harmonic+.014f*hum+rev*(.018f*buzz+.41f*efflux)));
    float intake=approach(corona,m,.29f)-approach(airbox,m,.074f);
    float roar=.13f*wind+.31f*rev*turbine+.22f*fuel*piston*propWash;
    float hiss=(.069f*turbine+.062f*piston*propWash)*fuel*intake;
    float motor=jetMotor+pistonMotor+hiss;
    float outL=motor+.009f*twin*turbine*rev+left*roar+gust*wind*(.021f*highL+.117f*a);
    float outR=motor+.009f*core*turbine*rev+right*roar+gust*wind*(.021f*highR+.117f*b);
    float cabin=approach(glass,seated,.00037f);
    float flex=clamp(approach(flutter,y,.00029f)*22,-.38f,.49f);
    float skin=resonator(m,skinLow,skinBand,.0123f+.0037f*flex,.19f);
    float frame=wind*(1+flex)*skin*.27f;
    sl+=outL+cabin*(.97f*approach(glassL,outL,.084f)-.85f*outL+frame);
    sr+=outR+cabin*(.97f*approach(glassR,outR,.084f)-.85f*outR+frame);
   }else lp=glass=0;
   approach(engineSpeed,desired,.00035f);
   float drive=approach(tyre,clamp((desired-.3f)*.099f,0.f,1.f),.00021f);
   float wheel=drive*mn(1.f,engineSpeed*.029f);
   float rev=approach(baseRev,hz,.00045f)*(1+.069f*approach(motorCase,m,.0024f));
   float firing=engine.step(rev),pair=order.step(rev*2.006f);
   float motor=(.018f*firing+.0076f*pair+.035f*a*(.54f+.41f*firing))*drive;
   sl+=motor+wheel*(a*.089f+highL*.017f);
   sr+=motor+wheel*(b*.089f+highR*.017f);
   float power=approach(bass,rumble,rumble>bass?.00038f:.000048f);
   approach(body,m,.018f);approach(low,body,.013f);approach(deep,low,.0036f);
   float weight=(low-deep)*power*1.71f;
   startup=mn(1.f,startup+.000054f);
   l[i]+=startup*(sl+weight);r[i]+=startup*(sr+weight);
  }
 }
};
#include "street_tyres.inc"
#include "mersey_audio.inc"
// Link the two ears. An overloaded crowd of events drops only its
// excess level. The existing bounded transfer clips no individual sample.
// There is no makeup gain, look-ahead latency or gain riding on quiet beds.
struct Bus {
 float energy,excess;
 void shape(float& a,float& b){
  float peak=mx(ab(a),ab(b));
  float pressure=approach(energy,peak*peak,.0021f);
  float above=mx(0,pressure-.135f);
  if(above==0&&excess<.00001f){excess=0;return;}
  float hot=approach(excess,above,above>excess?.0041f:.000159f);
  float gain=1/__builtin_sqrtf(1+hot*2.26f);
  a*=gain;b*=gain;
 }
};
static Bus masterBus;
static Echo room;
static Bed ambience;
static void resetBus(){
 // Run only on the mixer side of the snapshot queue. A reset, unlike
 // respawning a player, ends the old city's delayed impacts and reflections.
 Rubble::silence();memset(cooldown,0,sizeof cooldown);
 StreetImpact::previous={};StreetImpact::friction={};
 road={};drivetrain={};
 boats={};boatAge=0;harbour={};masterBus={};
 memset(&room,0,sizeof room);memset(&ambience,0,sizeof ambience);
 ambience.interval=3.f;ambience.pass=9.f;ambience.crossing=16.2f;
 nearby=activity=speed=enclosure=0;airframe={};vehicleAge=0;cabinWind={};
 if(mapMode)World3::silence();
}
static int16_t limit(float x){return int16_t(27200.f*x/__builtin_sqrtf(1.f+x*x));}
#include "sound_mix.inc"
static void mixBlock(int16_t* target){
 if(mapMode){World3::mix(target);return;}
 float l[N]={},r[N]={};
 for(int& c:cooldown)if(c>0)--c;
 StreetImpact::step();
 receive();
 Rubble::run(l,r);
 StreetImpact::friction.fill(l,r);
 for(int i=0;i<N;i++)room.add(l[i],r[i]);
 cabinWind.fill(l,r);
 ambience.fill(l,r);
 drivetrain.fill(l,r);
 harbour.fill(l,r);
 for(int i=0;i<N;i++){
  masterBus.shape(l[i],r[i]);
  target[2*i]=limit(l[i]);
  target[2*i+1]=limit(r[i]);
 }
}

static int stream(WinMM& api){
 if(!api.load())return -1;
 const Format pcm={1,2,RATE,RATE*4,4,16,0};
 // WAVE_MAPPER / CALLBACK_EVENT. No callback into code or graphics threads.
 U rc=api.open(&api.device,0xffffffffu,&pcm,(Q)wake,0,0x00050000u);
 if(rc)return -2;
 int prepared=0,result=0;
 for(int j=0;j<BUFFERS;j++){
  auto& block=headers[j];
  block.data=output[j];block.bytes=sizeof output[j];
  if(api.prepare(api.device,&block,sizeof block)){result=-3;break;}
  ++prepared;
 }
 if(prepared==BUFFERS){
  int index=0,primed=0;
  while(!__atomic_load_n(&stopping,__ATOMIC_ACQUIRE)){
   auto& block=headers[index];
   if(primed==BUFFERS&&!(block.flags&1u)){
    WaitForSingleObject(wake,28);
    continue;
   }
   mixBlock(block.data);
   if(primed==BUFFERS){int left=0;for(auto& h:headers)left+=!(h.flags&1u);if(left==BUFFERS)++underruns;}
   if(api.write(api.device,&block,sizeof block)){result=-4;break;}
   index=(index+1)%BUFFERS;
   if(primed<BUFFERS&&++primed==BUFFERS)__atomic_store_n(&status,1,__ATOMIC_RELEASE);
  }
 }
 api.reset(api.device);
 for(int j=0;j<prepared;j++)api.unprepare(api.device,&headers[j],sizeof(Header));
 api.close(api.device);
 return result;
}
static U run(H){
 // Never wait behind the game for a turn: a late block is a click.
 {auto kernel=GetModuleHandleA("kernel32.dll");auto rank=(int(*)(H,int))GetProcAddress(kernel,"SetThreadPriority");auto me=(H(*)())GetProcAddress(kernel,"GetCurrentThread");if(rank&&me)rank(me(),15);}
 WinMM api={};
 int result=stream(api);
 if(api.library&&api.unload)api.unload(api.library);
 __atomic_store_n(&status,result,__ATOMIC_RELEASE);
 return 0;
}
// Single producer. All state below is owned by the gameplay thread. Mixing
// happens on the worker, or synchronously in offline mode with no device.
static int frontsSeen,scanCursor,lastBody=-1,avoidTicks;
static bool offline;
static void send(Kind kind,V point,float strength,V v={},int material=0){
 if((!worker&&!offline)||U(kind)>=KindCount||strength<=0)return;
 Signal next={point,v,clamp(strength,0,1),material};
 // Preserve contenders until the game thread has this frame's actual
 // listener. Only use the previous ear if all six positions are occupied.
 Signal* weakest=pending[kind];float low=2.f;
 for(auto& s:pending[kind]){
  if(!s.power){s=next;return;}
  float rank=relevance(s,previousEar);
  if(rank<low){low=rank;weakest=&s;}
 }
 if(relevance(next,previousEar)>low)*weakest=next;
}
static void listen(Camera cam){
 constexpr Kind stages[]={BearingCrack,BeamShear,FallRush,RubbleTail};
 for(int k=0;k<Phys::StreetBreak::PhaseCount;k++){
  auto& s=Phys::StreetBreak::sounds[k];
  if(s.power)send(stages[k],s.p,s.power,s.v,s.material);
  s={};
 }
 if(frontsSeen>Phys::fronts.n)frontsSeen=0;
 for(;frontsSeen<Phys::fronts.n;frontsSeen++){
  const auto& wave=Phys::fronts[frontsSeen];
  float d=len(cam.eye-wave.pivot);
  if(d<460)send(Collapse,wave.pivot,.69f+.31f*clamp(Phys::moving/1600.f,0,1));
 }
 if(avoidTicks>0)--avoidTicks;
 if(!Phys::moving||!Phys::bodies.n)return;
 // Rotate a bounded sample of live bodies. Use closest approach to choose
 // just one actual passing piece rather than whistling every emitted chip.
 int n=Phys::bodies.n,limit=n<256?n:256,best=-1;
 for(int j=0;j<limit;j++){
  if(scanCursor>=n)scanCursor=0;
  int i=scanCursor++;
  auto& b=Phys::bodies[i];if(b.asleep||b.pinned||b.core||(i==lastBody&&avoidTicks))continue;
  V d=b.p-cam.eye;float speed2=dot(b.v,b.v);
  if(speed2<130||dot(d,d)>484)continue;
  float t=-dot(d,b.v)/speed2;
  if(t<.02f||t>.21f)continue;
  float miss=len(d+b.v*t);
  if(miss>5)continue;
  float power=clamp((1-miss*.18f)*(__builtin_sqrtf(speed2)/28),0,1);
  if(power<=pending[Flyby][0].power)continue;
  send(Flyby,b.p,power,b.v,b.material);best=i;
 }
 if(best>=0){lastBody=best;avoidTicks=18;}
}
static void clear(){
 underruns=0;stopping=readAt=writeAt=0;status=0;reported=false;elapsed=.01f;
 rng=0xf224e4d7;
 if(mapMode)BedAudio::prepare();
 Rubble::prepare();Rubble::reset();sceneId=busId=0;previousEar={};
 memset(Phys::landings,0,sizeof Phys::landings);Phys::trackLandings=true;
 memset(headers,0,sizeof headers);memset(accepted,0,sizeof accepted);
 resetBus();memset(pending,0,sizeof pending);requestedWind={};requestedDrive={};view={};
 requestedBoats={};
 StreetImpact::acceptedSlides=StreetImpact::acceptedGlass=StreetImpact::suppressed=tyreBlocks=0;
 frontsSeen=scanCursor=avoidTicks=0;lastBody=-1;
}
} // Mixer

void reset(){
 using namespace Mixer;
 frontsSeen=scanCursor=avoidTicks=0;lastBody=-1;
 requestedWind={};requestedDrive={};++sceneId;elapsed=.01f;
 requestedBoats={};
 memset(Phys::landings,0,sizeof Phys::landings);
 for(auto& s:Phys::StreetBreak::sounds)s={};
 memset(pending,0,sizeof pending);
}
// Called on the game thread using the current breach area, listener and
// airspeed. Silent by default for intact, parked or unoccupied aircraft.
void wind06(float strength,float pan){
 Mixer::requestedWind={clamp(strength,0,1),clamp(pan,-1,1)};
}
void cue(Kind kind,V position,float intensity){
 Mixer::send(kind,position,intensity);
}
void airImpact(V point,float strength,V velocity,int surface=0){
 using namespace Mixer;
 if((!offline&&!worker)||strength<=0)return;
 // The initial failure and the recorded contact flash can describe the
 // same hit. Keep the stronger attack and the flash's surface and velocity.
 for(auto& s:pending[PlaneCrash]){
  if(!s.power)break;
  V d=point-s.p;
  if(dot(d,d)>1.f)continue;
  if(surface||!s.material){s.material=surface;s.v=velocity;}
  s.power=mx(s.power,mn(1,strength));return;
 }
 send(PlaneCrash,point,strength,velocity,surface);
}
// Capture the resolved impact before speed loss and before any cell or
// panel split. The snapshot queue coalesces simultaneous bumper contacts.
void parkedFlash(V p){cue(Burst,p,1.f);}
void streetCarImpact(V at,float normalMS,float slideMS,U flags,float effectiveMass){
 float n=clamp(ab(normalMS),0.f,95.f),s=clamp(ab(slideMS),0.f,95.f);
 if(n<.58f&&s<2.3f)return;
 float mass=clamp(effectiveMass,.48f,8.f);
 float speed=n*__builtin_sqrtf(mass)+.19f*s;
 Mixer::send(StreetContact,at,speed/(speed+11.f),{n,s,mass},int(flags));
}
void streetTyres(float speedMS,float slipMS,float throttle,float brake,float mass,CarState state={}){
 Mixer::requestedDrive={clamp(ab(speedMS),0,95),clamp(ab(slipMS),0,55),
  clamp(ab(throttle),0,1),clamp(ab(brake),0,1),clamp(mass,.48f,8),mapMode?.4f:.083f,state};
}
// Transients travel in the event queue, independently of the two
// loudest motors. Payload x is the vessel displacement in tonnes.
void marineHit(V world,float strength,float tonnes,bool split=false){
 Mixer::send(split?HullSplit:HullImpact,world,strength,{clamp(tonnes,1,30000),0,0});
}
// One call per audible vessel before update. Gain includes distance and
// camera attenuation. Positive pan is to the listener's right.
void marine(float speedMS,float drive,float tonnes,float flooding,float ingress,float gain,float pan,int identity=0){
 using namespace Mixer;
 if((!worker&&!offline)||!(gain>0&&tonnes>0))return;
 BoatSound next={clamp(speedMS,-45,45),clamp(drive,-1,1),clamp(tonnes,1,30000),
  clamp(flooding,0,1),clamp(ingress,0,1),mn(gain,1),clamp(pan,-1,1),identity};
 auto& q=requestedBoats.boat;
 if(next.gain>q[0].gain){q[1]=q[0];q[0]=next;}
 else if(next.gain>q[1].gain)q[1]=next;
}
void init(){
 using namespace Mixer;
 if(worker||offline||opt("--mute")||opt("--test")||opt("--physics")||opt("--audio-demo"))return;
 clear();
 wake=CreateEventA(nullptr,0,0,nullptr);
 if(wake)worker=CreateThread(nullptr,1024*1024,Mixer::run,nullptr,0,nullptr);
 if(!worker){
  if(wake)CloseHandle(wake);
  wake=nullptr;Phys::trackLandings=false;
  logline("Audio unavailable: no worker");
 }
}
namespace Mixer {
static void submit(Camera camera,Puff* events,int count,int moving,float speed,float dt,V aircraft,bool game){
 using namespace Mixer;
 if(!worker&&!offline)return;
 int state=__atomic_load_n(&status,__ATOMIC_ACQUIRE);
 if(state&&!reported){
  if(state>0)logline("Audio: WinMM stereo 48 kHz, %d voices, %d x %d frames",VOICES,BUFFERS,N);
  else logline("Audio unavailable: WinMM stage %d",state);
  reported=true;
 }
 if(state<0){Phys::trackLandings=false;return;}
 elapsed+=mx(0.f,dt);
 if(!count&&elapsed<.005f&&!pending[StreetContact][0].power&&!pending[HullImpact][0].power&&!pending[HullSplit][0].power){requestedBoats={};return;}
 previousEar=camera.eye;
 if(game)listen(camera);
 auto drive=requestedDrive.life>0?requestedDrive:Drivetrain{};
 requestedDrive.life=mx(0.f,requestedDrive.life-elapsed);
 elapsed=0;
 U slot=__atomic_load_n(&writeAt,__ATOMIC_RELAXED);
 if(slot-__atomic_load_n(&readAt,__ATOMIC_ACQUIRE)>=QUEUE){requestedBoats={};return;}
 auto& msg=frames[slot&(QUEUE-1)];
 // Probe the present, edited ceiling only on the simulation thread.
 float ceiling=floorY(camera.eye+V{0,5,0},4.94f);
 bool cabin=inAircraftCabin(aircraft)||drive.state.inside;
 msg.enclosure=game?(cabin?1.f:ceiling>camera.eye.y?.77f:0.f):0.f;
 msg.view=camera;msg.flight=aircraft;msg.speed=msg.flight.z?0:ab(speed);msg.moving=moving;
 msg.opening=requestedWind;msg.drive=drive;
 msg.marine=requestedBoats;requestedBoats={};
 memcpy(msg.falls,Phys::landings,sizeof msg.falls);memset(Phys::landings,0,sizeof Phys::landings);
 msg.scene=sceneId;scenes[slot&(QUEUE-1)]=requestedScene;requestedScene.tapN=0;
 for(int j=0;j<KindCount;++j){
  float best=0;msg.accents[j]={};
  for(auto& s:pending[j]){
   if(!s.power)break;
   float score=relevance(s,camera.eye);
   if(score>best){best=score;msg.accents[j]=s;}
  }
 }
 if(mapMode&&game){
  // Bound geometry work on the game thread. No live world access while mixing.
  constexpr Kind obstructionKinds[]={BigBlast,Burst,PlaneCrash,HammerHit,GunShot,Tinkle};
  for(Kind kind: obstructionKinds){
   auto& cue=msg.accents[kind];
   if(cue.power)cue.blocked=obstructed(camera.eye,cue.p);
  }
  int budget=3;
  for(auto& f:msg.falls)if(f.count&&f.energy>60&&budget>0){
   f.blocked=obstructed(camera.eye,f.at);--budget;
  }
 }
 memset(pending,0,sizeof pending);
 memset(msg.strength,0,sizeof msg.strength);
 // Preserve a leading hit of each material to either side. Dropping
 // inaudible transients never changes physical state or event ordering.
 for(int i=0;i<count;i++){
  const Puff& e=events[i];
  // Haze, decorative sparks and dust that already has a physical landing.
  if(e.mat==257u||(e.mat&PuffVisualOnly))continue;
  V relative=e.p-camera.eye;
  float range=dot(relative,relative);
  if(range>420.f*420.f)continue;
  int mat=int(e.mat&255u);
  int k=(mat<=8?mat:0)+(dot(camera.right,relative)<0?9:0);
  float power=clamp(e.strength,.0f,1.f)/(1.f+.00036f*range);
  if(game&&moving>0&&moving<96&&mat!=5&&power>.16f)
   if(power>msg.accents[Settle].power)msg.accents[Settle]={e.p,{},power,mat};
  if(power<=msg.strength[k])continue;
  msg.strength[k]=power;msg.hits[k]=e;
 }
 __atomic_store_n(&writeAt,slot+1,__ATOMIC_RELEASE);
}
} // Mixer
void update(Camera camera,Puff* events,int count,int moving,float speed,float dt){
 if(!Mixer::worker&&!Mixer::offline)return;
 Mixer::submit(camera,events,count,moving,speed,dt,Live::Flight::sound(),true);
 Mixer::requestedWind={};
}
namespace Mixer {
#pragma pack(push,1)
struct WaveFile {
 U riff,size,wave,fmt,block;
 uint16_t pcm,channels;
 U rate,bytes;
 uint16_t align,bits;
 U data,length;
};
#pragma pack(pop)
static_assert(sizeof(WaveFile)==44);
static bool writeWave(const char* path,int16_t* pcm,int count){
 U size=count*4;
 WaveFile h={0x46464952,size+36,0x45564157,0x20746d66,16,1,2,RATE,RATE*4,4,16,0x61746164,size};
 H file=openf(path,true);
 bool ok=valid(file)&&put(file,&h,sizeof h)&&put(file,pcm,size);
 closef(file);return ok;
}
static int16_t* reel;
static int total,at,available;
static void offlineBlock(int count){
 while(count>0){
  if(!available){mixBlock(output[0]);available=N;}
  int n=count<available?count:available;
  memcpy(reel+2*at,output[0]+2*(N-available),n*4);
  count-=n;available-=n;at+=n;
 }
}
static U measure(const char* label,int16_t* samples,int count){
 U hash=2166136261u;double sum=0,diff=0;int peak=0;
 for(int j=0;j<count*2;j++){
  int x=samples[j];hash=(hash^uint16_t(x))*16777619u;
  int amplitude=x<0?-x:x;if(amplitude>peak)peak=amplitude;
  sum+=double(x)*x;
  if(j&1){double d=x-samples[j-1];diff+=d*d;}
 }
 float rms=__builtin_sqrtf(float(sum/(count*2)));
 logline("AUDIO %s frames=%d rate=%d peak=%d RMS=%.1f stereoDelta=%.1f hash=%08x bursts=%d cars=%d aircraft=%d tears=%d scrapes=%d collapses=%d flybys=%d glass=%d bends=%d settle=%d fire=%d",label,count,RATE,peak,rms,__builtin_sqrtf(float(diff/count)),hash,accepted[Burst],accepted[CarCrash],accepted[PlaneCrash],accepted[Tear],accepted[Scrape],accepted[Collapse],accepted[Flyby],accepted[Tinkle],accepted[Bend],accepted[Settle],accepted[Fire]);
 if(accepted[HullImpact]||accepted[HullSplit])logline("MARINE AUDIO hits=%d splits=%d",accepted[HullImpact],accepted[HullSplit]);
 logline("STREET AUDIO bearing=%d shear=%d air=%d gravel=%d",accepted[BearingCrack],accepted[BeamShear],accepted[FallRush],accepted[RubbleTail]);
 logline("STREET MOTOR hits=%d scrapes=%d glass=%d duplicates=%d bumpers=%d hulls=%d folds=%d metal=%d masonry=%d tyreBlocks=%d",
 accepted[StreetContact],StreetImpact::acceptedSlides,StreetImpact::acceptedGlass,StreetImpact::suppressed,
 Rubble::started[Rubble::Fender],Rubble::started[Rubble::Chassis],Rubble::started[Rubble::Pleat],
 Rubble::started[Rubble::Rail],Rubble::started[Rubble::Kerb],tyreBlocks);
 logline("RUBBLE contacts=%d largestGroup=%d peakEnergy=%.1f slabs=%d slams=%d folds=%d afterfalls=%d stone=%d brick=%d metal=%d pane=%d ground=%d wood=%d shock=%d strain=%d rip=%d grind=%d loose=%d dropped=%d heavyDrops=%d rolling=%d grit=%d",Rubble::dropCount,Rubble::largest,Rubble::peakEnergy,Rubble::started[Rubble::Slab],Rubble::slams,Rubble::started[Rubble::AirframeFold],Rubble::started[Rubble::Afterfall],Rubble::started[Rubble::Stone],Rubble::started[Rubble::Brick],Rubble::started[Rubble::Metal],Rubble::started[Rubble::Pane],Rubble::started[Rubble::Earth],Rubble::started[Rubble::Wood],Rubble::started[Rubble::Shock],Rubble::started[Rubble::Strain],Rubble::started[Rubble::Rip],Rubble::started[Rubble::Grind],Rubble::started[Rubble::Flurry],Rubble::dropped,Rubble::heavyDrops,Rubble::started[Rubble::Roll],Rubble::started[Rubble::Shards]);
 return peak>0&&peak<30000&&rms>1&&diff>0?hash:0;
}
}
bool beginReel(int ticks){
 using namespace Mixer;
 if(worker||offline||ticks<1||ticks>36000)return false;
 clear();total=ticks*(RATE/60);at=available=0;
 reel=make<int16_t>(total*2);offline=true;
 return true;
}
void reelTick(Camera cam,Puff* events,int count){
 using namespace Mixer;
 if(!offline||at+RATE/60>total)return;
 update(cam,events,count,Phys::moving,0,1.f/60);
 offlineBlock(RATE/60);
}
bool endReel(const char* path="soundtrack.wav"){
 using namespace Mixer;
 if(!offline)return false;
 int fade=at>480?480:at;
 for(int i=0;i<fade;i++)for(int j=0;j<2;j++)reel[2*(at-i-1)+j]=int16_t(reel[2*(at-i-1)+j]*float(i)/fade);
 bool ok=at==total&&measure("reel",reel,at)&&writeWave(path,reel,at);
 dealloc(reel);reel=nullptr;offline=false;Phys::trackLandings=false;return ok;
}
// Isolated demonstration. Compare against the same motor, street, tear and
// bend with the opening silenced. The residue tests the actual stereo mixer,
// including queue publication and the limiter, without opening a sound device.
bool windCheck06(const char* path="wind-check.wav"){
 using namespace Mixer;
 if(worker||offline)return false;
 constexpr int blocks=560,framesPerTake=blocks*N;
 int16_t* base=make<int16_t>(framesPerTake*2);
 int16_t* open=make<int16_t>(framesPerTake*2);
 Camera cam{{0,245,0},{0,0,-1},{1,0,0},{0,1,0},1,1};
 bool ok=true;U reference=0;
 for(int pass=0;pass<3;pass++){
  clear();offline=true;
  int16_t* pcm=pass?open:base;
  for(int k=0;k<blocks;k++){
   float strength=k<40?0:k<120?.33f:clamp((390-k)/50.f,0,1);
   float pan=clamp((k-245)*.09f,-.9f,.9f);
   wind06(pass?strength:0,pan);
   if(k==118)send(Tear,{-2,245,-1},.81f);
   if(k==259)send(Bend,{3,244,-4},.63f);
   submit(cam,nullptr,0,0,0,.01f,{.72f,102,.57f},false);
   mixBlock(pcm+k*2*N);
  }
  offline=false;
  U hash=measure(pass==0?"closed":pass==1?"open":"open-repeat",pcm,framesPerTake);
  ok&=hash&&accepted[Tear]==1&&accepted[Bend]==1;
  if(pass==1)reference=hash;
  if(pass==2)ok&=hash==reference;
 }
 auto rms=[&](int start,int end,int ear){
  double energy=0;
  for(int i=start*N;i<end*N;i++){
   double d=open[2*i+ear]-base[2*i+ear];energy+=d*d;
  }
  return __builtin_sqrtf(float(energy/((end-start)*N)));
 };
 float sealed=rms(0,40,0)+rms(0,40,1),light=rms(76,117,0);
 float leftL=rms(183,231,0),leftR=rms(183,231,1);
 float rightL=rms(300,339,0),rightR=rms(300,339,1);
 float stopped=rms(525,560,0)+rms(525,560,1);
 ok&=sealed==0&&light>10&&leftL>1.7f*light&&leftL>1.6f*leftR&&rightR>1.6f*rightL&&
     leftL<1800&&rightR<1800&&stopped<.2f;
 // Gentle master fade only on the exported demonstration, after comparison.
 for(int i=0;i<2*N;i++){
  int j=2*framesPerTake-1-i;open[j]=int16_t(open[j]*float(i/2)/N);
 }
 if(ok&&path)ok=writeWave(path,open,framesPerTake);
 logline("WIND06 %s deltaRMS sealed=%.3f small=%.1f port=%.1f,%.1f starboard=%.1f,%.1f stopped=%.3f hash=%08x playback=0",
         ok?"PASS":"FAIL",sealed,light,leftL,leftR,rightL,rightR,stopped,reference);
 dealloc(open);dealloc(base);clear();return ok;
}
// Offline demonstration drives the same event reduction, voice admission,
// filters, distance delays and limiter. Render twice to catch state leaks.
bool capture(){
 using namespace Mixer;
 if(worker||offline)return false;
 constexpr int blocks=1200,framesPerTake=blocks*N;
 int16_t* samples=make<int16_t>(framesPerTake*2);
 Camera cam{{0,2,0},{0,0,-1},{1,0,0},{0,1,0},1,1};
 U prior=0;bool ok=true;double t=now();
 for(int take=0;take<2;take++){
  clear();offline=true;frontsSeen=Phys::fronts.n;
  for(int j=0;j<blocks;j++){
   Puff p[3];int n=0;
   auto contact=[&](V point,U mat,float strength){p[n++]={point,strength,0,mat};};
   if(j==12)contact({-4,2,-3},3,.91f);
   if(j==48)contact({3,4,-5},5,.86f);
   if(j==90)send(Flyby,{-5,3,-2},.93f,{40,-2,4},5);
   if(j==124){send(Burst,{1,2,-8},.91f);contact({0,2,-7},0,.55f);}
   if(j==204){send(CarCrash,{-6,1,-6},.96f);contact({-5,1,-5},4,.71f);}
   if(j==237||j==257)send(Scrape,{-3,0,-2},.63f);
   if(j==311)send(Bend,{5,4,-6},.8f);
   if(j==686)send(Settle,{3,1,-6},.68f);
   if(j==560)send(Fire,{-2,2,-7},.8f);
   if(j==336){send(PlaneCrash,{9,6,-12},1);contact({8,5,-10},4,.85f);}
   if(j==362||j==398)send(Tear,{6,5,-8},.81f);
   if(j==466)send(Collapse,{0,5,-23},1);
   if(j==716)streetCarImpact({-3,1,-5},17.f,3,65540u,1.37f);
   if(j==817)marineHit({2,1,-6},.82f,82);
   if(j==949)marineHit({-7,0,-12},1,14500,true);
   if(j==443)send(BearingCrack,{0,2,-15},.75f,{},3);
   if(j==466)send(BeamShear,{0,6,-15},.95f,{},6);
   if(j==523)send(FallRush,{-1,6,-12},.72f,{0,-8,1},3);
   if(j==665)send(RubbleTail,{1,1,-14},.6f,{},3);
   if(j>=487&&j<685&&j%13==0){
    int k=(j/13)%5;
    contact({float(5*k-10),4,-16},U(k==2?5:k==1?3:0),.54f+.08f*k);
   }
   int flying=j>464&&j<692?1800:0;
   submit(cam,p,n,flying,0,.01f,{},false);
   mixBlock(samples+j*2*N);
  }
  offline=false;
  U hash=measure(take?"repeat":"demo",samples,framesPerTake);
  if(!hash||(take&&hash!=prior))ok=false;
  for(int i=0;i<(GunShot);i++)if(!accepted[i])ok=false;
  prior=hash;
 }
 if(ok)ok=writeWave("sound-check.wav",samples,framesPerTake);
 logline("AUDIO offline identical=%d doubleRenderMs=%.2f playback=0",ok,1000*(now()-t));
 dealloc(samples);return ok;
}
void shutdown(){
 using namespace Mixer;
 Phys::trackLandings=false;if(!worker)return;
 __atomic_store_n(&stopping,1u,__ATOMIC_RELEASE);
 SetEvent(wake);
 // An audio driver can stall in reset/unprepare/close after its stop signal.
 // Process exit releases its remaining resources; never keep the game open
 // indefinitely waiting for that driver, or close a wake handle still in use.
 if(WaitForSingleObject(worker,500)!=0){
  logline("EXIT audio worker timed out; releasing it with process exit");
  return;
 }
 CloseHandle(worker);CloseHandle(wake);worker=wake=nullptr;
}
} // Audio
