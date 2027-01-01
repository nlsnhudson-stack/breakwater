// How vehicles ride on a Studio map: softer springs, take-offs and landings,
// slides that hold on the throttle, and a launch that suits the weight.
// Bell Street, Haven and city never come here.
namespace Ride {
// roll is how firmly leaning settles: about 1 comes back without rocking.
struct Feel {float spring,damp,lean,leanCap,dive,diveCap,launch,fade,drift,roll;};
// How much more a car turns than it would on a real road. 0 is the old way.
static float sharp=1;
constexpr float fall=13.f;
static float climb,impact;static int air;
// The checks lay humps and debris under a car that stays put.
static float (*road)(V);
static void clear(){climb=impact=0;air=0;}
static bool sporty(U mesh){int d=Cars06::design(mesh);return d==Cars06::Sports||d==Cars06::Supercar||d==Cars06::Convertible||d==Cars06::Police;}
static Feel feel(const Type& t){
 int d=Cars06::design(t.mesh),m=Cars06::mersey(t.mesh)?Cars06::model(t.mesh):-1;auto& p=Coach::Street::plan(t.mesh);
 const bool sport=sporty(t.mesh),bike=Cars06::bike(t.mesh),rough=d==Cars06::Pickup||d==Cars06::FourByFour||d==Cars06::Tractor||p.radius>.6f;
 const float heft=smooth(1.6f,6.f,mass(t.mesh));
 Feel f={10.4f-3.8f*heft,.66f,0,0,0,0,1.02f-.40f*heft,.52f,.62f-.40f*heft,1.15f};
 if(sport){f.spring=13.2f;f.damp=.88f;f.launch=1.12f;f.fade=.40f;f.drift=.95f;}
 else if(rough){f.spring-=2.1f;f.damp=.5f;f.drift=.8f-.4f*heft;}
 if(d==Cars06::Police)f.drift=.8f;
 if(bike){f.spring=11;f.damp=.9f;f.lean=-3.6f;f.leanCap=.36f;f.dive=.035f;f.diveCap=.07f;f.drift=.3f;}
 const float* own=m>=0?Cars06::ride[m]:nullptr;
 if(own&&own[0]>0){
  f.spring=clamp(f.spring/__builtin_sqrtf(own[0]),4.5f,26.f);f.damp=clamp(f.damp/own[1],.24f,2.2f);f.roll=clamp(f.roll/own[1],.5f,2.2f);
  // Bodies stay level. A vehicle made in Studio can be given some lean.
  if(bike){f.lean*=own[2];f.leanCap=mn(.42f,f.leanCap*own[2]);f.dive*=own[2];f.diveCap=mn(.17f,f.diveCap*own[2]);}
  else if(own[2]>1){const float k=own[2]-1;f.lean=2.f*k;f.leanCap=mn(.135f,.15f/p.w)*k;f.dive=.047f*k;f.diveCap=mn(.085f,.25f/p.l)*k;}
f.drift=mn(1.5f,f.drift*own[3]);
 }
 return f;
}
// Pull through the gears: strong off the line, easing towards the top speed.
// Pushing against something always has the whole engine behind it.
static float pull(const Feel& f,float speed,float limit,float load){
 float k=f.launch*(1-f.fade*smooth(.04f,.72f,speed/mx(5.f,limit)));return k+(1-k)*mn(1,load*1.5f);
}
// Where a slide wants to settle. Steering into the bend and the throttle hold
// it, steering out of it or lifting off ends it.
static float slide(const Feel& f,float beta,float steering,float command,float speed){
 float on=smooth(.075f,.20f,ab(beta))*smooth(.66f,.92f,command)*smooth(5.f,9.f,speed);
 float into=-steering*(beta<0?-1.f:1.f);
 return (beta<0?-1.f:1.f)*on*f.drift*mx(0,into>0?.06f+.72f*mn(1,into*1.2f):.06f*(1+1.6f*into));
}
// The height of the chassis, on its wheels or through the air.
static float step(float dt,float y,const float* height,const float* support,float travel,int contacts,Axles& a,float pitch){
 float sum=0,top=-1000;int n=0;
 for(int i=0;i<4;i++)if(height[i]>y-1.4f){sum+=height[i];top=mx(top,height[i]);++n;}
 // Two contacts on one axle cannot hold the car over a sheer drop.
 // Keep support on a crest if the road is still under the chassis.
 if(n==2&&((height[0]>y-1.4f)==(height[1]>y-1.4f))&&!road){
  V centre={user.eye.x,y+.35f,user.eye.z};
  if(level(centre,1.75f)<y-1.4f){contacts=0;n=0;top=-1000;}
 }
 impact=0;
 if(!user.grounded){
  ++air;user.vy=mx(-42.f,user.vy-fall*dt);
  // In deep water a car goes down slowly, to the river bed.
  const V low={user.eye.x,y,user.eye.z};const float in=World::under(low,1.3f),deep=World::depthAt(low);
  if(in>0)user.vy+=(-1.9f-user.vy)*(1-expf(-4.f*in*dt));
  float to=y+user.vy*dt,floor=n>1?mx(sum/n,top-travel*.94f):deep>0?-4.f-deep:-3.85f;
  if(user.vy<=0&&to<=floor){
   // The tyres stop and the body carries on down against the springs.
   impact=-user.vy;user.vy=0;user.grounded=true;climb=0;air=0;
   float drop=0;if(n==4)drop=(height[0]+height[1]-height[2]-height[3])*.5f;
   a.heaveRate-=mn(2.7f,impact*.44f);a.pitchRate+=clamp(-pitch*impact*.5f+drop*.2f,-.9f,.9f);
   return floor;
  }
  if(user.vy>0&&n&&to<top-travel*.94f)to=top-travel*.94f;
  return to;
 }
 if(contacts<2){user.grounded=false;user.vy=mx(0,climb);climb=0;air=0;return y;}
 float change=(support[0]+support[1]+support[2]+support[3])*.25f,rise=mx(change,top-y-travel*.94f);
 // Over the top of a hump at speed the ground drops away faster than the car.
 if(climb>1.25f&&rise/dt<climb*.35f&&ab(user.v)>5.f){
  user.grounded=false;user.vy=mn(7.5f,climb*1.12f);climb=0;air=0;return y+user.vy*dt;
 }
 float move=clamp(rise,-dt*3.4f,dt*6.2f);climb+=(move/dt-climb)*mn(1,dt*8);user.vy=0;
 return y+move;
}
}
