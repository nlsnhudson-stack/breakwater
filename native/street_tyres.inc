// A private stochastic stream keeps steering and tyre slip from changing
// impact variation or the existing London engine and environmental mix.
static int tyreBlocks;
struct StreetDrive {
 struct Casing {
  float low,band;
  float ring(float input,float k,float damp){
   band+=k*(input-low-damp*band);low+=k*band;
   return band;
  }
 };
 Casing treadL,treadR,steel,exhaust,block,pipe,axle,lining;
 float spin,lash,suspension,overrun,coast,gravel,cruise,burst;
 int roadJoint;
 Osc camshaft;
 Osc crank,fire,manifold,high;
 U seed;
 int gear;
 float power,load,roll,slip,flutter,note,lift,lowL,lowR,airL,airR;
 float white(){
  seed^=seed<<13;seed^=seed>>17;seed^=seed<<5;
  return (seed>>8)*(1.f/8388608.f)-1;
 }
 void fill(float* l,float* r){
  bool running=road.life>0;
  if(!running&&power<.0001f)return;
  road.life=mx(0.f,road.life-.01f);
  if(!seed)seed=0x37013c8du;
  float speed=running?road.speed:0,throttle=running?road.pedal:0;
  float mass=__builtin_sqrtf(mx(.5f,road.mass));
  float motion=clamp((speed-.57f)/5.f,0,1);
  float pace=clamp(speed/39.f,0,1);
  float sliding=clamp((road.slip-1.17f)*.19f,0,1);
  float brake=clamp((road.brake-.62f)*1.74f,0,.61f)*motion;
  float scrub=running?mx(brake,sliding)*motion:0;
  if(scrub>.11f)++tyreBlocks;
  // Gear changes use hysteresis and a short real drop in engine torque.
  constexpr float top[]={11,20,31,45,64,94};
  if(gear<5&&speed>top[gear]){++gear;lift=1;lash=.73f;}
  else if(gear>0&&speed<.79f*top[gear-1]){--gear;lash=.37f;}
  float pitch=clamp(1.19f-.15f*mass,.71f,1.15f);
  float target=(24.f+157.f*clamp(speed/top[gear],0,1)+18.f*throttle)*pitch;
  if(!note)note=target;
  float friction=(760.f+269.f*pace+101.f*sliding)*pitch;
  for(int i=0;i<N;i++){
   float x=white(),y=white(),mono=.5f*(x+y);
   float jitter=clamp(approach(flutter,mono,.0018f)*2.21f,-.088f,.088f);
   float master=approach(power,running?1.f:0.f,.00056f);
   float pedal=approach(load,throttle,.00062f);
   float tyre=approach(roll,pace,.00042f);
   float wheel=approach(slip,scrub,scrub>slip?.00082f:.00018f);
   float hz=approach(note,target,.00041f)*(1+jitter*.061f);
   float shift=1-.64f*lift;lift*=.99946f;
   float order=fire.step(hz),pulse=crank.step(hz*.5f);
   float rasp=manifold.step(hz*2.f)+.47f*high.step(hz*3.f);
   float burn=exhaust.ring(mono*(.71f+.39f*order),.019f+.0001f*hz,.41f);
   // Uneven cylinder loading, transfer through the casing and exhaust
   // rasp. A heavy engine idles lower and carries more low-mid pressure.
   float weight=clamp((mass-.72f)*.82f,0,1);
   float cam=camshaft.step(hz*.2497f);
   float stroke=mx(0,order+.18f*pulse);stroke*=stroke;
   float intake=pipe.ring(y*stroke,.077f+.00028f*hz,.36f);
   float body=block.ring(mono+.68f*stroke,.024f-.011f*weight,.38f);
   float engine=(.71f*order+.43f*pulse+.29f*rasp+burn*3.42f+body*(.94f+.82f*weight)
      +.28f*weight*cam+1.64f*intake)*(.009f+.029f*pedal+.014f*tyre)*shift;
   // Torque lift and downshifts excite a short driveline knock. Expansion
   // joints arrive by distance travelled, not at a looping time interval.
   float before=coast;approach(coast,pedal,.00017f);
   float lifted=approach(overrun,mx(0,before-pedal),.0011f);
   lash*=.9988f;
   spin+=speed*SEC;
   if(spin>roadJoint&&tyre>.032f){roadJoint=int(spin)+5+int(12*(1+x));burst=.43f+.37f*y;}
   burst*=.9981f;
   float casing=axle.ring(mono*(burst*tyre+lash+lifted),.0127f+.005f*pitch,.26f);
   float joint=approach(suspension,casing,.177f);
   float rasping=approach(gravel,mono,.27f)-approach(cruise,mono,.036f);
   float suspensionNoise=.71f*joint+.047f*rasping*(lifted+lash+burst*tyre);
   // A pair of broad, moving tread modes. Tire noise, including the
   // squeal at full lock, follows traction instead of a looping sample.
   float k=friction*TAU*SEC*(1+jitter);
   float a=treadL.ring(x,k,.052f),b=treadR.ring(y,1.044f*k,.059f);
   float s=steel.ring(mono,k*1.57f,.11f);
   float scuff=.055f*wheel*(1+jitter*2.4f);
   float groan=lining.ring(y,k*.29f,.167f);
   engine+=suspensionNoise+groan*wheel*.038f;
   float hissL=approach(airL,x,.31f),hissR=approach(airR,y,.29f);
   float tread=.118f*tyre+.049f*wheel;
   l[i]+=master*(engine+tread*(approach(lowL,hissL,.057f)+.24f*hissL)+scuff*(a+.42f*b+.52f*s));
   r[i]+=master*(engine+tread*(approach(lowR,hissR,.061f)+.24f*hissR)+scuff*(b+.42f*a+.52f*s));
  }
 }
};
static StreetDrive drivetrain;
