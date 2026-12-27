// A private stochastic stream keeps steering and tyre slip from changing
// impact variation or the existing city engine and environmental mix.
static int tyreBlocks;
struct StreetDrive {
 BedAudio::Engine revs;BedAudio::Loop tyres,skid,treadDetail;
 float rollingRate;
 struct Casing {
  float low,band;
  float ring(float input,float k,float damp){
   band+=k*(input-low-damp*band);low+=k*band;
   return band;
  }
 };
 Casing treadL,treadR,steel,exhaust,block,pipe,axle,lining,throat,deck;
 float spin,lash,suspension,overrun,coast,gravel,cruise,burst;
 float roadJoint,rearJoint,rearBurst,ignition,reverse,inside,cabL,cabR,blip,grain;
 float torqueCut,blipGain;
 Osc camshaft,mesh,gearOvertone;
 Osc crank,fire,manifold,high;
 // All engine components share one firing clock, including the load cut
 // during a shift. Pipes keep their own resonance as the revs change.
 Casing collector,caseRing,snorkel,bodyMount;
 float combustion,charge,cycleLevel,flowL,flowR,roadSpray,fireDrift,backPressure;
 int cylinder;
 float strokes(float hz,float noise,float pedal,float liftOff,float weight,CarState state){
  int cylinders=state.bike?2:state.diesel?6:state.sport?8:4;
  float rate=state.bike?1.18f:state.diesel?.72f:state.sport?1.68f:1;
  float interval=state.bike?(cylinder?.76f:1.24f):1;
  combustion+=hz*rate*SEC*(1+fireDrift)/interval;
  if(combustion>=1){
   combustion-=1;cylinder=(cylinder+1)%cylinders;
   fireDrift=noise*(state.diesel?.042f:.019f);
   cycleLevel=(1+.27f*noise)*(cylinder==0?1.17f:cylinder&1?.89f:1);
  }
  float u=combustion;
  float valve=mx(0,1-u*(state.diesel?10.f:6.f));
  float pulse=valve*valve*mn(1,u*70)*cycleLevel;
  float flow=approach(charge,pulse,.16f);
  float rasp=approach(backPressure,noise,.12f);
  float fire=flow*(.72f+rasp*(1.8f+2.4f*pedal));
  float induction=exhaust.ring(noise*(.37f+flow*2.3f),.013f+.000084f*hz,.58f);
  float blockNoise=block.ring(noise,.012f+.017f*(1-weight),.69f);
  float chest=collector.ring(fire,state.bike?.035f:state.diesel?.010f:state.sport?.020f:.016f,.46f);
  float head=caseRing.ring(fire,state.diesel?.033f:.053f-.014f*weight,.38f);
  float intake=snorkel.ring(flow*noise,.125f+.054f*pedal,.53f);
  float seat=bodyMount.ring(fire,.0095f,.48f);
  float air=state.sport?.72f:state.diesel?.29f:.45f;
  return (.53f*chest+.36f*seat+air*.68f*head+intake*(.23f+.87f*pedal)
          +induction*(.56f+.41f*pedal)+.54f*blockNoise+.073f*fire)
          *(.19f+.36f*pedal+.16f*liftOff);
 }
 U seed;
 int gear;
 float power,load,roll,slip,flutter,note,lift,lowL,lowR,airL,airR;
 float white(){
  seed^=seed<<13;seed^=seed>>17;seed^=seed<<5;
  return (seed>>8)*(1.f/8388608.f)-1;
 }
 void fill(float* l,float* r){
  bool running=road.life>0;
  if(!running&&power<.0001f){if(seed)*this={};return;}
  road.life=mx(0.f,road.life-.01f);
  if(!seed)seed=0x37013c8du;
  auto state=road.state;
  bool firing=running&&!state.disabled;
  float speed=running?road.speed:0,throttle=firing?road.pedal:0;
  float ground=state.airborne?0.f:speed;
  float mass=__builtin_sqrtf(mx(.5f,road.mass));
  float weight=clamp((mass-.72f)*.82f,0,1);
  float motion=clamp((ground-.57f)/5.f,0,1);
  float pace=clamp(ground/39.f,0,1);
  float sliding=clamp((road.slip-1.17f)*.19f,0,1);
  float brake=clamp((road.brake-.62f)*1.74f,0,.61f)*motion;
  float scrub=mx(brake*.62f,sliding)*motion;
  if(scrub>.11f)++tyreBlocks;
  // Gear changes use hysteresis and a short real drop in engine torque.
  constexpr float top[]={11,20,31,45,64,94};
  if(!firing||state.reverse)gear=0;
  else if(!note){while(gear<5&&speed>top[gear])++gear;}
  else if(gear<5&&speed>top[gear]){++gear;lift=1;lash=.53f;}
  else if(gear>0&&speed<.79f*top[gear-1]){
   --gear;lash=.29f;blip=(state.sport?.95f:.53f)*motion;
  }
  float pitch=state.sport?1.26f:clamp(1.19f-.15f*mass,.71f,1.15f);
  float target=(24.f+157.f*clamp(speed/top[gear],0,1)+18.f*throttle)*pitch;
  if(mapMode&&firing){
   // Close ratio upshifts. Do not drive the crank above redline in reverse.
   float ratio=clamp(speed/top[gear],0,1);
   target=(state.bike?43.f:state.diesel?32.f:26.f)+ratio*(state.bike?107.f:state.diesel?105.f:state.sport?212.f:158.f);
   target+=throttle*(state.airborne?48.f:13.f)*(1-.68f*ratio);
  }
  if(!firing)target=14;
  if(!note)note=target;
  float friction=(760.f+269.f*pace+101.f*sliding)*pitch;
  for(int i=0;i<N;i++){
   float x=white(),y=white(),mono=.5f*(x+y);
   float jitter=clamp(approach(flutter,mono,.0018f)*2.21f,-.088f,.088f);
   float master=approach(power,running?1.f:0.f,.00056f);
   float pedal=approach(load,throttle,.00062f);
   float tyre=approach(roll,pace,.00042f);
   float wheel=approach(slip,scrub,scrub>slip?.00082f:.00018f);
   float live=approach(ignition,firing?1.f:0.f,firing?.00048f:.00019f);
   float hz=approach(note,target+blip*29,mapMode?.00024f:.00041f)*(1+jitter*(.064f+.12f*(1-pedal)));
   // Ease the torque cut and rev match in over several milliseconds.
   // A step in gain at the block boundary can click on a loud stroke.
   float shift=1-.64f*approach(torqueCut,lift,.0043f);
   approach(blipGain,blip,.0027f);
   blip=blip>.00001f?blip*.99972f:0;
   lift=lift>.00001f?lift*.99946f:0;
   float engine;
   if(mapMode){
    int bank=state.diesel?BedAudio::TruckLow:state.sport||state.bike?BedAudio::Sport:BedAudio::Idle;
    float rev=clamp((hz-26)/(state.diesel?114.f:state.sport?217.f:state.bike?137.f:167.f),0,1);
    float motor=revs.next(bank,rev,pedal)*(.18f+.18f*pedal+.078f*rev);
    engine=(.12f*strokes(hz,mono,pedal,mx(0,coast-pedal),weight,state)+motor)*shift*live;
    engine+=tyres.next(BedAudio::Tyres,approach(rollingRate,.57f+.73f*tyre,.00039f))*.115f*tyre;
    engine+=treadDetail.next(BedAudio::TreadDetail,.69f+.56f*tyre)*.127f*tyre;
   }else{
   float order=fire.step(hz),pulse=crank.step(hz*.5f);
   float rasp=manifold.step(hz*2.f)+.47f*high.step(hz*3.f);
   float burn=exhaust.ring(mono*(.71f+.39f*order),.019f+.0001f*hz,.41f);
   // Uneven cylinder loading, transfer through the casing and exhaust
   // rasp. A heavy engine idles lower and carries more low-mid pressure.
   float cam=camshaft.step(hz*.2497f);
   float stroke=mx(0,order+.18f*pulse);stroke*=stroke;
   float intake=pipe.ring(y*stroke,.077f+.00028f*hz,.36f);
   float body=block.ring(mono+.68f*stroke,.024f-.011f*weight,.38f);
   // Short exhaust pulses excite a fixed pipe resonance as the firing
   // frequency sweeps past it. Keep the firing interval audible at idle.
   float valve=stroke*stroke*(.76f+.16f*cam+.38f*mono);
   float breathing=throat.ring(valve,state.sport?.112f:.078f-.027f*weight,.46f);
   engine=(.59f*order+.36f*pulse+(state.sport?.4f:.23f)*rasp+burn*3.16f+body*(.87f+.79f*weight)
      +.25f*weight*cam+1.64f*intake+breathing*(.41f+.71f*pedal))
       *(.009f+.028f*pedal+.014f*tyre+.016f*blipGain)*shift*live;
   }
   // Torque lift and downshifts excite a short driveline knock. Expansion
   // joints arrive by distance travelled, not at a looping time interval.
   float before=coast;approach(coast,pedal,.00017f);
   float lifted=approach(overrun,mx(0,before-pedal),.0011f);
   lash=lash>.00001f?lash*.9988f:0;
   // Two axles cross the same joint, even under deceleration. Keep the
   // distance accumulator short to retain precision during long drives.
   spin+=ground*SEC;
   if(spin>roadJoint&&ground>1.2f){
    spin=0;roadJoint=6+12*(1+x);rearJoint=2.41f+1.53f*weight;
    rearBurst=.37f+.29f*y;burst=rearBurst*.74f;
   }
   if(rearJoint>0&&spin>=rearJoint){burst+=rearBurst;rearJoint=0;}
   burst=burst>.00001f?burst*.9981f:0;
   float kick=burst*tyre+live*(lash+lifted);
   float casing=axle.ring(mono*kick,.0127f+.005f*pitch,.26f);
   float joint=approach(suspension,casing,.177f);
   float rasping=approach(gravel,mono,.27f)-approach(cruise,mono,.036f);
   float suspensionNoise=.71f*joint+.047f*rasping*kick;
   // Gear mesh rises with shaft speed even when coasting in reverse.
   float backing=approach(reverse,state.reverse?motion:0.f,.00053f);
   float teeth=63+mn(speed,13.f)*53;
   float whirr=mesh.step(teeth*(1+jitter*.07f))+.37f*gearOvertone.step(teeth*2.01f);
   engine+=backing*(.011f+.009f*pedal)*whirr;
   // A pair of broad, moving tread modes. Tire noise, including the
   // squeal at full lock, follows traction instead of a looping sample.
   float k=friction*TAU*SEC*(1+jitter);
   float a=treadL.ring(x,k,.052f),b=treadR.ring(y,1.044f*k,.059f);
   float s=steel.ring(mono,k*1.57f,.11f);
   if(mapMode)engine+=.32f*wheel*skid.next(BedAudio::Skid,.85f+.23f*tyre);
   float scuff=(mapMode?.018f:.055f)*wheel*(1+jitter*2.4f);
   float groan=lining.ring(y,k*.29f,.167f);
   engine+=suspensionNoise+groan*wheel*.038f;
   float hissL=approach(airL,x,.31f),hissR=approach(airR,y,.29f);
   float texture=clamp(approach(grain,mono,.00052f)*18,-.29f,.32f);
   float wet=approach(roadSpray,mapMode?scene.rain+scene.roof:0,.00013f);
   float tread=(.134f*tyre+.049f*wheel)*(1+texture)*(1+.63f*wet);
   // Door seal noise follows road speed even with a dead engine.
   float stream=clamp(speed/49,0,1.4f);
   float wind=mapMode?.091f*stream*stream:0;
   engine+=mapMode?.014f*wheel*steel.band:0;
   float left=engine+tread*(approach(lowL,hissL,.057f)+.24f*hissL)+scuff*(a+.42f*b+.52f*s);
   float right=engine+tread*(approach(lowR,hissR,.061f)+.24f*hissR)+scuff*(b+.42f*a+.52f*s);
   left+=wind*approach(flowL,x,.18f);right+=wind*approach(flowR,y,.18f);
   // Body-conducted vibration remains in the cabin as the glass cuts hiss.
   float cabin=approach(inside,state.inside?1.f:0.f,.00043f);
   float floor=deck.ring((left+right)*.5f,.0118f,.63f);
   l[i]+=master*(left+cabin*(.62f*approach(cabL,left,.22f)-.71f*left+.19f*floor));
   r[i]+=master*(right+cabin*(.62f*approach(cabR,right,.22f)-.71f*right+.19f*floor));
  }
 }
};
static StreetDrive drivetrain;
