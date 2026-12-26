// How the player's car pulls, grips and turns on a Studio map. An arcade car
// with weight: gears that pull less the higher they are, tyres whose grip
// builds up with the angle they slip at and eases off past it, a steering lock
// that narrows with speed so a held key asks for all the grip and no more, and
// a handbrake that really locks the back wheels.
namespace Handling {
// What each vehicle is like, worked out from its power, grip and top speed, so
// a change made to it in Studio is felt here too.
struct Feel {float launch,top,full,slip,tail,rearDrive,power,quick;};
static Feel feel(const Type& t,const Ride::Feel& r,bool heavy,bool rearDrive){
 Feel f;const float heft=smooth(1.6f,6.f,mass(t.mesh));
 f.launch=.375f*t.power*(1-.30f*heft);        // pull from a standstill, m/s2
 f.top=t.limit*(t.limit<25?.74f:.80f-.02f*heft);
 f.full=.29f*f.top;                           // up to here first gear pulls all it can
 f.slip=heavy?.125f:.150f-.012f*clamp((t.mu-1.4f)*2,0,1); // angle of most grip
 f.tail=clamp(r.drift,0,1.4f);
 f.rearDrive=rearDrive?1.f:0.f;
 f.power=smooth(23.f,36.f,t.power);
 f.quick=clamp(t.response*.92f,2.6f,5.6f);
 return f;
}
// The same speeds the engine note changes gear at. Between two of them the pull
// sags a little, and for a moment at each the clutch is down.
static float gears(float speed){
 constexpr float at[]={11,20,31,45,64};float from=0,to=94,k=1;
 for(int i=0;i<5;i++){if(speed>=at[i])from=at[i];else{to=at[i];break;}}
 k=1.07f-.13f*clamp((speed-from)/(to-from),0,1);
 if(from>0&&speed<from+.55f)k*=.42f+.58f*smooth(.25f,.55f,speed-from);
 return k;
}
// Share of the most grip at this slip, 1 being the best angle.
static float bite(float x){const float a=ab(x);return (x<0?-1.f:1.f)*(a<1?a*(1.5f-.5f*a*a):1-.17f*smooth(1.f,3.2f,a));}
struct Out {float front,back,lock,spin;};
struct In {float dt,throttle,side,command,shove;bool boost,parking,braking,bike,heavy;};
static Out drive(Axles& a,const Type& t,const Feel& f,const In& in,float& u,float& v,float power,float bend){
 constexpr float G=9.81f;const float base=t.front+t.rear,lf=base*(1-t.weight),lr=base*t.weight;
 const float speed=ab(u),high=smooth(12,38,speed),motion=__builtin_sqrtf(u*u+v*v);
 // The keys are all or nothing, so the wheel takes a moment to follow them. It
 // comes back, and crosses over, faster than it goes on.
 const float want=clamp(in.side*(.82f+.18f*ab(in.side)),-1,1);
 const bool off=want*a.steering<0||ab(want)<ab(a.steering);
 a.steering=approach(a.steering,want,in.dt*f.quick*(off?1.75f:1.15f-.42f*high));
 // Grip under each axle: the ground, lost wheels, and the weight that moves
 // back under power and forward under the brakes.
 const float balance=clamp(t.weight-.6f*a.accel*t.height/(base*G),.32f,.68f);
 a.transfer=clamp(a.sideAccel*t.height/(t.track*G),-.73f,.73f);
 const float mu=t.mu*G*(in.bike?.92f:1.04f)*(1.14f-.14f*smooth(8,19,speed));
 const float cf=mu*balance*.5f*(a.grip[0]+a.grip[1]),cr=mu*(1-balance)*.5f*(a.grip[2]+a.grip[3])*1.03f,cap=cf+cr;
 // How far the wheels can turn, and at speed no further than the tyres can use.
 const float beta=motion>2?atan2f(v,mx(2.f,speed)):0;
 const float tight=mn(t.lock*1.06f,atan2f(base*mx(cap,2.f)*1.02f,mx(1.f,u*u))+f.slip*(1.04f+.10f*high));
 // Into a slide the front wheels run with the car by themselves, most of the
 // way. The player's hands do the rest.
 const float self=u>4?clamp(beta,-.7f,.7f)*smooth(.10f,.26f,ab(beta))*(in.heavy?.45f:.62f):0;
 const float lock=clamp(a.steering*tight+self+bend,-.86f,.86f);
 // The engine. Up against something it can use all of it, whatever the gear.
 float pull=0;
 if(in.command>0){
  const float go=mx(.5f,speed),shape=mn(1.f,f.full/go)-(f.full/f.top)*(speed/f.top)*(speed/f.top);
  pull=in.command*f.launch*power*(in.boost?1.12f:1.f)*shape*gears(speed)+.38f*in.command;
  if(speed>f.top)pull=mn(pull,0);
 }else if(in.command<0)pull=in.command*mn(6.2f,f.launch*.62f)*power*(u<(in.heavy?-6.f:-10.5f)?0.f:1.f);
 pull*=(1-a.pedal)*(1-a.hand);
 const float sliding=smooth(.12f,.30f,ab(beta));
 // Driven wheels keep something back for the bend, unless the car is one that
 // likes to step out and the driver keeps his foot in it.
 const float stepped=f.rearDrive*f.tail*smooth(.72f,.96f,in.command)*((.12f+1.05f*f.power)*smooth(.35f,.85f,ab(a.steering))*smooth(3.f,8.f,speed)*(1-.75f*smooth(17.f,30.f,speed))+(.35f+.25f*f.power)*sliding);
 // Any car thrown sideways stays there while the wheel is kept over and the foot
 // down, and gathers itself up as soon as either is let go.
 const float held=in.heavy||in.bike?0.f:sliding*smooth(.55f,.85f,in.command)*smooth(5.f,9.f,speed)*smooth(.15f,.6f,ab(in.side))*(in.side*v<0?1.f:0.f);
 const float hung=(f.rearDrive>0?.46f:.36f)*(.55f+.45f*ab(in.side)); // how far out it is held
 const float loose=mx(stepped,.75f*held);
 const float driven=f.rearDrive>0?cr:cap,spin=mx(0,pull/mx(.5f,driven)-.86f);
 pull=clamp(pull,-.8f*driven,(.86f+.10f*mn(1,loose))*driven);
 const float use=ab(pull)/mx(.5f,driven),brake=a.pedal*.94f;
 float fg=cf*__builtin_sqrtf(1-.55f*brake*brake-(f.rearDrive>0?0.f:.30f*use*use));
 float rg=cr*__builtin_sqrtf(1-.62f*brake*brake-(f.rearDrive>0?.42f:.30f)*use*use)*(1-.56f*mn(1.f,loose));
 // Braking into a bend lightens the tail, and brings the nose round.
 if(!in.heavy)rg*=1-.24f*a.pedal*ab(a.steering)*smooth(9.f,17.f,speed);
 Out o{};o.lock=lock;o.spin=clamp(spin*2.2f+(loose>.4f?.35f*loose:0),0,1)*smooth(.5f,1.f,in.command)*(1-smooth(6.f,17.f,speed)*(1-sliding));
 const float k2=lf*lr*(in.heavy?1.55f:1.22f)+.12f;
 const float before=u;float across=0;
 constexpr int parts=4;const float dt=in.dt/parts;
 for(int i=0;i<parts;i++){
  const float s=ab(u),flow=mx(3.2f,s),way=u<0?-1.f:1.f;
  const float front=lock*way-atan2f(v+lf*a.rate,flow),back=-atan2f(v-lr*a.rate,flow);
  float fy=fg*bite(front/f.slip),fx=0,ry=rg*bite(back/f.slip)*(1-a.hand);
  if(a.hand>0){
   // Locked wheels drag straight back against wherever the tail is going.
   const float w=v-lr*a.rate,m=mx(.6f,__builtin_sqrtf(u*u+w*w)),d=.72f*cr*a.hand;
   fx-=d*u/m;ry-=d*w/m;
  }
  const float slow=smooth(1.6f,5.2f,ab(u)+.4f*ab(v));
  const float fc=cosf(lock);
  across=fy*fc+ry;
  float turn=(lf*fy*fc-lr*ry)/k2;
  // Hands off the tail: it swings back by itself, quicker the wider it is, and
  // never keeps spinning. The handbrake and a foot hard down let it hang.
  const float hang=mn(1.f,loose+.85f*a.hand);
  if(u>3){
   const float plain=turn;turn-=a.rate*(.9f+3.4f*sliding*(1-hang)+(in.side*v>0?1.6f*sliding:0));
   turn+=beta*7.f*sliding*(1-hang);
   turn+=a.steering*a.hand*smooth(5,11,speed)*(in.heavy?.5f:2.2f);
   const float most=in.heavy?1.1f:2.5f;turn-=9.f*(a.rate-clamp(a.rate,-most,most));
   // On the throttle alone a slide settles at about twenty-five degrees.
   const float wide=mx(0,ab(beta)-(in.heavy?.45f:.36f+.59f*a.hand));turn+=(beta<0?-1.f:1.f)*wide*(14.f+16.f*a.hand);
   // Held out, it turns as fast as its path does, and the wheel sets how far.
   if(held>0){const float to=in.side<0?-1.f:1.f,path=across/mx(5.f,motion)+to*clamp((hung-ab(beta))*2.6f,-1.f,1.f);turn+=(plain*.25f+(path-a.rate)*9.f-turn)*held;}
  }else turn-=a.rate*.9f;
  // Walking pace is rolling, not sliding.
  const float rolled=u*tanf(clamp(lock,-.75f,.75f))/base;
  a.rate+=dt*turn*slow;a.rate+=(rolled-a.rate)*(1-slow)*mn(1,dt*16);
  v+=dt*across*slow;v+=(lr*rolled-v)*(1-slow)*mn(1,dt*18);
  const float ease=in.command==0&&!in.braking?.75f:.1f;
  const float roll=.28f+ease+a.rough*1.25f*(a.grass?.35f+.65f*smooth(0,3.2f,motion):1);
  u+=dt*(pull+in.shove+fx-G*a.rise-fy*sinf(lock)*.72f);
  u=approach(u,0,dt*(roll+brake*cap*(in.heavy?.72f:.80f)));
 }
 if(in.braking&&before*u<0)u=0;
 if(motion<.14f&&(in.braking||in.parking)&&in.shove==0){u=v=0;a.rate*=.7f;}
 u=mn(u,f.top*1.12f);
 a.accel+=((u-before)/in.dt-a.accel)*mn(1,in.dt*10);a.sideAccel+=(across-a.sideAccel)*mn(1,in.dt*10);
 const float flow=mx(3.2f,ab(u));o.front=lock-atan2f(v+lf*a.rate,flow);o.back=-atan2f(v-lr*a.rate,flow);
 return o;
}

// The camera hangs behind on a spring. It looks where the car is going rather
// than where the nose points, falls back a little under power, and lets a look
// round with the mouse or stick go again once left alone.
struct Chase {float yaw,was,rate,back,backWas,room;int tick,behind,quiet;float lookYaw,lookPitch;};
static Chase chase;
static float wrap(float x){while(x>3.14159265f)x-=6.2831853f;while(x<-3.14159265f)x+=6.2831853f;return x;}
static void follow(float dt){
 auto& c=chase;const auto& a=wheelState.tyres;const float u=user.v;
 c.behind=u<-3.2f?mn(c.behind+1,90):u>-.5f?0:mx(0,c.behind-2);
 const float slip=u>2?atan2f(a.lateral,mx(6.f,u))*smooth(2,9,u):0;
 const float aim=user.yaw+clamp(slip*.62f,-.62f,.62f)+(c.behind>42?3.14159265f:0.f);
 if(simTick-c.tick>3||simTick<c.tick||c.tick==0){c.yaw=c.was=aim;c.rate=0;c.back=c.backWas=0;c.room=99;}
 else{
  c.was=c.yaw;const float w=5.2f+3.2f*smooth(3,24,ab(u))-(c.behind>42?2.2f:0);
  const float off=wrap(aim-c.yaw);c.rate+=dt*(off*w*w-1.9f*w*c.rate);c.yaw+=c.rate*dt;
 }
 c.backWas=c.back;c.back+=(clamp(a.accel*.075f,-.55f,.75f)-c.back)*mn(1,dt*3.2f);c.tick=simTick;
 // Let go of a look round.
 if(ab(c.lookYaw-driveLookYaw)>.0004f||ab(c.lookPitch-driveLookPitch)>.0004f)c.quiet=0;else ++c.quiet;
 if(c.quiet>75&&ab(u)>2.5f){driveLookYaw=wrap(driveLookYaw);const float k=mn(1,dt*3.4f);driveLookYaw-=driveLookYaw*k;driveLookPitch-=driveLookPitch*k;}
 c.lookYaw=driveLookYaw;c.lookPitch=driveLookPitch;
}
}
