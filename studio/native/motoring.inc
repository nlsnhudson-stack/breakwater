// Fixed-step tyre, brake, suspension and steering model from Godot 1.9.3
// road_dynamics.gd. Local forward and right are positive. Native yaw grows
// clockwise, hence lateral velocity is the negative of the original slip.
namespace Road {
constexpr int choices=9;
static_assert(choices+Cars06::merseySlots<=256&&Coach::modelCount<=256);
static int choiceCount(){return mapMode?choices+Cars06::merseySlots:choices;}
// Collision mass only. Engine output on a clear road, tyre forces and
// gear limits stay the same. Replay captures powered sweeps in mode 4.
constexpr float funMass=3.75f;
struct Type {
 U mesh,rgb;
 float front,rear,track,lock,height,mu,spring,weight,response,limit,power;
};
// Existing menu indices preserved. The extra cab shares the estate chassis.
constexpr Type specs[choices]={
 {7,0xff863a,1.48f,1.417f,.927f,.60f,.385f,1.265f,16,.48f,5,72,15.7f},
 {2,0x171f27,1.44f,1.48f,.895f,.555f,.565f,1.025f,11,.555f,3.8f,46,9.5f},
 {10,0x28517b,1.44f,1.48f,.895f,.555f,.565f,1.025f,11,.555f,3.8f,46,9.5f},
 {8,0x597261,1.492f,1.462f,.923f,.59f,.69f,1.01f,10.5f,.535f,3.65f,44,8.96f},
 {0,0x632438,1.44f,1.48f,.895f,.58f,.51f,1.08f,12,.56f,4.1f,49,10.1f},
 {11,0x21558b,1.44f,1.48f,.895f,.605f,.46f,1.14f,13,.52f,4.55f,54,10.92f},
 {3,0xeee6da,1.431f,1.476f,.914f,.57f,.83f,.925f,9.5f,.575f,3.15f,37,7.12f},
 {9,0xeef3f9,1.44f,1.48f,.895f,.59f,.57f,1.16f,13,.54f,4.45f,58,11.91f},
 {1,0xc71d2f,3.05f,3.33f,1.193f,.61f,1.41f,.875f,7.8f,.445f,2.58f,31,6.5f}
};
static Type streetSpecs[choices+Cars06::merseySlots];
static const Type& spec(int i){
 int index=U(i)<choiceCount()?i:0;
 if(streetSpecs[0].mesh)return streetSpecs[index];
 return specs[index<choices?index:0];
}
static void streetSetup(){
 for(int i=0;i<choices;i++){
  auto& t=streetSpecs[i];t=specs[i];
  auto& p=Coach::Street::plan(t.mesh);
  t.rgb=p.colour;t.front=p.front;t.rear=p.rear;t.track=p.track;
  // Short town launches. The compact has a quick rack, the coupe a
  // long top gear, the utility vehicles trade lateral bite for inertia.
  constexpr float power[]={31,18,21,22,20,21,16,27,12};
  constexpr float grip[]={1.83f,1.38f,1.46f,1.43f,1.4f,1.61f,1.33f,1.73f,1.15f};
  constexpr float top[]={78,54,62,53,57,60,48,71,39};
  t.power=power[i];t.mu=grip[i];t.limit=top[i];
  t.response*=i==5?1.46f:i==8?1.18f:1.33f;t.lock*=i==8?1.09f:1.14f;
 }
}
static void respec(int slot){
 {
  int mesh=Cars06::merseyFirst+slot;
  auto& plan=Coach::Street::plan(mesh);
  auto& tune=Coach::Street::merseyTune(mesh);
  auto& t=streetSpecs[choices+slot];t=streetSpecs[tune.handling];
  t.mesh=mesh;t.rgb=plan.colour;t.front=plan.front;t.rear=plan.rear;t.track=plan.track;
  t.power=tune.power;t.limit=tune.limit;t.mu=tune.grip;
  if(Cars06::bike(mesh)){t.height=.407f;t.response=4.9f;t.lock=.51f;t.spring=14;}
  if(Cars06::design(mesh)==Cars06::Tractor){t.height=1.17f;t.lock=.734f;}
  if(Cars06::drawn){float k=Cars06::steer[Cars06::model(mesh)];if(k>0)t.lock*=k;}
 }
}
static void merseySetup(){streetSetup();for(int slot=0;slot<Cars06::merseySlots;slot++)respec(slot);}
static float smooth(float a,float b,float x){float t=clamp((x-a)/(b-a),0,1);return t*t*(3-2*t);}
static float approach(float x,float y,float step){return x+clamp(y-x,-step,step);}
static float tyre(float angle,float cap,float stiffness){
 float v=angle*stiffness;
 float response=2/(1+expf(clamp(-2*v,-20,20)))-1;
 return cap*response*(1-.155f*smooth(.132f,.47f,ab(angle)));
}
struct Axles {
 float lateral,rate,hand,pedal,steering,shift;
 float lean,heave,pitchRate,leanRate,heaveRate;
 float rise,bank,lastY,accel,sideAccel,transfer,rough,wet;
 float skid[2],grip[4],height[4],travel[4],offset[4];
 V foot[4],last[4];
 int grass,tracking;
 bool reverse,sampled;
};
struct Strip {V p;float length,yaw,slope,opacity;int at;};
constexpr int limit=768;
struct Journal {
 Strip strips[limit];int n,cursor,smokeAt;
};
static Journal track,archive;
static V witness;
static bool hasWitness;
static U barrier06;
static float mass(U mesh);
static bool streetRubble(const Phys::Rigid& b);
static bool streetNearRubble(V foot,float yaw);
static int nextRubbleStrike;
static float drivePower,rubbleWork;
// Vehicles on a Studio map go through what they hit, see streetDriveStep.
static bool ploughing(){return mapMode&&funCarMode;}
static int workTick,workDirection;
struct Contact {V toward,point;int car=-1,row=-1;U flags=4096;};
static Contact sweep;
static void clear(){drivePower=rubbleWork=0;workTick=workDirection=0;hasWitness=false;track.n=track.cursor=track.smokeAt=nextRubbleStrike=0;}
#include "map_ride.inc"
#include "street_suspension.inc"
// Resolve all four tyre supports in one static query, then include moving
// pieces and the tops of deformed soil spans. A wheel in air has no grip.
static bool grip(Axles& a,const Type& t,V p,V f,V right){
 V h{};int row[4];float highest=-1000;
 for(int i=0;i<4;i++){
  V off=f*(i<2?t.front:-t.rear)+right*((i&1)?t.track:-t.track);
  h=Phys::most(h,Phys::mag(off));a.foot[i]=p+off;
  a.height[i]=-1000;row[i]=-1;
 }
 const bool heap=surface(a,t,p,f,right,h,row);
 for(int i=0;i<4;i++)highest=mx(highest,a.height[i]);
 constexpr float wetness[]={0,.04f,.87f,.64f};
 float wet=wetness[U(Render::weather)<4?Render::weather:0];
 a.wet=wet+(.87f-wet)*clamp(Render::rain,0,1);
 float road=1-.295f*a.wet,base=t.front+t.rear,correction[4];
 a.grass=0;a.rough=0;
 for(int i=0;i<4;i++){
  float top=a.height[i];
  correction[i]=clamp(top-p.y,-.19f,.19f);
  if((!heap&&top<highest-.39f)||top< -3||!user.grounded||top<p.y-.4f){a.grip[i]=0;continue;}
  float kerb=smooth(.04f,.18f,ab(top-highest));
  int j=row[i],mat=j<0?-1:int(boxes[j].flags&255);
  float surface=road;
  if(mat==1&&Terrain::eligible(boxes[j])){
   a.grass|=1<<i;
   float rut=mx(0,boxes[j].p.y+boxes[j].s.y*.5f-top);
   surface=(.63f-.2f*a.wet)*(1-.39f*smooth(.015f,.26f,rut));
   a.rough+=.25f*(1.2f+mn(rut*4,1));
  }else if(j==-2||mat==3||mat==5||mat==6||mat==7){
   surface*=.65f;a.rough+=.21f;
  }else if(mat==0)surface*=.937f;
  a.grip[i]=surface*(1-.36f*kerb);a.rough+=.28f*kerb;
 }
 a.rise=clamp((correction[0]+correction[1]-correction[2]-correction[3])*.5f/base,-.19f,.19f);
 a.bank=(correction[1]+correction[3]-correction[0]-correction[2])*.25f/t.track;
 return heap;
}
static void marks(Axles& a,bool bus){
 float strongest=0;V patch{};
 for(int i=0;i<4;i++){
  float strength=a.skid[i>>1];
  if(!user.grounded||(a.grass&(1<<i))||strength<.10f||a.grip[i]<=0){a.tracking&=~(1<<i);continue;}
  V p=a.foot[i];p.y=a.height[i]+.010f;
  V q=a.last[i];a.last[i]=p;
  if(!(a.tracking&(1<<i))){a.tracking|=1<<i;continue;}
  V delta=p-q;float size=len(delta);
  if(size>1.7f||size<.016f||ab(delta.y)>.074f)continue;
  float flat=__builtin_sqrtf(delta.x*delta.x+delta.z*delta.z);
  if(flat<.01f)continue;
  track.strips[track.cursor++]={(p+q)*.5f,(size+.008f)*(bus?-1:1),atan2f(-delta.z,delta.x),atan2f(delta.y,flat),strength*(1-.58f*a.wet),simTick};
  if(track.cursor==limit)track.cursor=0;if(track.n<limit)track.n++;
  if(strength>strongest){strongest=strength;patch=p;}
 }
 if(strongest>.15f&&simTick>=track.smokeAt){
  float vapour=strongest*(1-.7f*a.wet);
  puff({patch+V{0,.088f,0},.13f+.31f*vapour,0x9ea4ac,257});
  track.smokeAt=simTick+5;
 }
}
}
struct DriveState {
 Actors::Damage panel;
 float distance,steer,pitch,previous;
 int choice;
 Road::Axles tyres;
};
DriveState wheelState,returnCar;
namespace Road {
#include "car_handling.inc"
}
void motorReset(){
 driveLookYaw=driveLookPitch=0;Road::Ride::clear();Road::Handling::chase={};
 wheelState={};wheelState.choice=motorChoice;
 Road::clear();
}
static V vehicleHalf(int choice){
 U body=Road::spec(choice).mesh;
 if(Cars06::mersey(body)){auto& t=Coach::Street::plan(body);return {t.w,t.roof*.5f,t.w};}
 return body==1?V{1.27f,2.08f,1.27f}:body==3?V{1.04f,1.27f,1.04f}:body==8?V{1.015f,.906f,1.015f}:V{.94f,.585f,.94f};
}
V motorHalf(){return vehicleHalf(motorChoice);}
float motorNose(){
 U m=Road::spec(motorChoice).mesh;if(Cars06::mersey(m))return mx(.1f,Coach::Street::plan(m).l-motorHalf().x);return m==1?3.97f:m==3?1.48f:1.f;
}
namespace Road {
// One oriented hull for the body including the back corners. Test both the
// proposed and the previous pose so a vehicle can reverse clear of debris
// newly dropped against it. A movement deeper into that debris still stops.
static Phys::Basis axes(float yaw){
 V f=forward(yaw);return {f,{0,1,0},{-f.z,0,f.x}};
}
template<class F>static bool visitBodies(V center,V ext,F visit){
 for(int i=0;i<Phys::bodies.n;i++){
  if(i%Phys::spanSize==0&&i/Phys::spanSize<Phys::spans.n){
   auto& span=Phys::spans[i/Phys::spanSize];
   if(!Phys::together(span.p-center,span.h+ext)){i+=Phys::spanSize-1;continue;}
  }
  auto& b=Phys::bodies[i];
  if(Phys::together(b.p-center,b.ext+ext)&&visit(i,b))return true;
 }
 return false;
}
#include "street_hull.inc"
static bool blocked(V foot,float yaw,bool placement,bool* loose=nullptr){return streetBlocked(foot,yaw,placement,loose);}
}
#include "street_car_rubble.inc"
// A single replay command describes one committed bumper sweep. Use the
// recorded pose and displacement so loading never depends on the live car.
float motorPush(const Command& cmd,bool* pushed){
 if(!((cmd.mode>=1&&cmd.mode<=4)||(cmd.mode>=6&&cmd.mode<=8)))return 1;
 float damage=0;V point{};
 return Road::streetPlough(cmd,pushed,damage,point);
}
// 1 accepts translation, 0 rests against a pile, -1 is a hard contact.
int motorAdvance(V foot,V& motion,float dt){
 bool loose=false;Road::barrier06=4096u;
 if(Road::blocked(foot,user.yaw,false,&loose))return -1;
 if(!loose&&(!Road::streetNearRubble(foot,user.yaw)))return 1;
 // At the save limit, a nearby pile is not necessarily in our path.
 // Bell can still query a separating sweep without changing the world.
 if(replay){user.v=wheelState.tyres.lateral=0;return 0;}
 float speed=mn(100,len(motion)/dt);
 Command cmd={simTick,-8,foot,{motion.x,user.yaw,motion.z},speed,float(motorChoice)};
 bool pushed=false;float damage=0;V point{};
 // Record whether the wheels were pulling at contact. Replay never samples live controls.
 bool pulling=Road::drivePower>.12f&&speed>.012f;
 cmd.mode=pulling?(funCarMode&&user.grounded?4:3):2;
 cmd.d.y=atan2f(sinf(user.yaw),cosf(user.yaw));
 bool filtered=false;
 float fraction=Road::streetPlough(cmd,&pushed,damage,point,&filtered);
 if(filtered)cmd.mode+=4;
 if(pushed)edits[numEdits++]=cmd;
 // Record the physical shove before releasing any damaged panel. A row of
 // fragments swept in several substeps is one blow to the suspension.
 // Several small blows along a row of bricks can buckle the same seam.
 // Integrate their energy over a short contact, excluding gentle rolls,
 // carried loads, and the idle pushes that support a resting fragment.
 if(pushed&&damage>=.47f&&speed>2&&simTick>=Road::nextRubbleStrike){
  int sign=user.v<0?-1:1;
  int elapsed=simTick-Road::workTick;
  if(sign!=Road::workDirection||elapsed>16||elapsed<0)Road::rubbleWork=0;
  else for(int i=0;i<elapsed;i++)Road::rubbleWork*=.90f;
  Road::workTick=simTick;Road::workDirection=sign;
  Road::rubbleWork+=damage*damage;
  damage=mx(damage,mn(6.f,__builtin_sqrtf(Road::rubbleWork)));
 }
 if(pushed&&damage>=2.46f&&simTick>=Road::nextRubbleStrike&&numEdits<maxEdits()){
  Road::rubbleWork=0;
  Road::nextRubbleStrike=simTick+8;
  float strike=mn(30.f,damage*1.65f)*(user.v<0?-1.f:1.f);
  auto& t=wheelState.tyres;
  t.pitchRate=clamp(t.pitchRate-.039f*strike,-1.9f,1.9f);
  t.heaveRate=clamp(t.heaveRate-.027f*damage,-.65f,.65f);
  motorImpact(point,strike);
 }
 if(fraction<1){
  user.v*=fraction;wheelState.tyres.lateral*=fraction;
  motion=motion*fraction;
 }
 return fraction>0?1:0;
}

V motorWitness(V fallback){
 if(!Road::hasWitness)return fallback;
 Road::hasWitness=false;return Road::witness;
}
bool motorSideContact(V foot,float yaw){return Road::blocked(foot,yaw,false);}
bool motorFits(V foot,float yaw){
 if(Road::blocked(foot,yaw,true))return false;
 const auto& t=Road::spec(motorChoice);auto basis=Road::axes(yaw);int contacts=0;
 for(int i=0;i<4;i++){
  V q=foot+basis.x*(i<2?t.front:-t.rear)+basis.z*((i&1)?t.track:-t.track);
  float y=level(q+V{0,.22f,0},.8f);
  if(y>foot.y-.42f&&y<foot.y+.21f)++contacts;
 }
 return contacts>=3;
}
void motorRoad(){
 using namespace Road;
 for(int i=0;i<track.n;i++){
  auto& m=track.strips[i];int age=simTick-m.at;
  if(age<0||age>=1320)continue;
  float alpha=m.opacity*(1-smooth(970,1320,float(age)));
  if(alpha<.025f)continue;
  U shade=U(51-32*alpha);
  emit({m.p,{ab(m.length)*.5f,.0018f,m.length<0?.115f:.096f},shade*0x010101u,2,m.yaw,m.slope});
 }
}

V motorDrive(float dt,float throttle,float side,bool boost,bool parking){
 using namespace Road;
 if(wheelState.choice!=motorChoice)motorReset();
 auto& state=wheelState;auto& a=state.tyres;
 const auto& t=spec(motorChoice);
 int design=Cars06::design(t.mesh);
 const bool bus=Cars06::bus(t.mesh)||design==Cars06::FireEngine||design==Cars06::Lorry;
 const bool sport=t.mesh==7||design==Cars06::Sports||design==Cars06::Supercar||design==Cars06::Convertible;
 const bool rearDrive=sport||t.mesh==8||design==Cars06::Pickup||Cars06::bike(t.mesh);
 V f=forward(user.yaw),right{-f.z,0,f.x},p=user.eye-V{0,1.132f,0};
 // Cars06: engine fire / fuel leak progression for the driven car. Fire
 // fades power (below), then explodes if fuel is leaking or burns out.
 if(Cars06::enabled&&(state.panel.fire>0||state.panel.fuel>0)){
  bool wasDisabled=state.panel.disabled;
  int event=Actors::stepCarFire06(state.panel,dt);
  if(state.panel.disabled&&!wasDisabled&&event==Cars06::FireNone)
   notice("Engine fire   V to get out");
  if(simTick%3==0&&state.panel.fire>0){
   Actors::enginePlume(p,f,f*user.v+right*a.lateral,t.mesh,state.panel,simTick);
  }
  if(simTick%9==0&&state.panel.fuel>.22f&&state.panel.fire<=0)
   puff({p-f*Actors::halfLength(t.mesh)*.82f+V{0,.16f,0},.13f,0x191b12,
         PuffVisualOnly|4u,f*user.v*.25f});
  if(event==Cars06::FireExploded||event==Cars06::FireBurnedOut){
   if(event==Cars06::FireExploded)CarCuts::buckle(t.mesh,p,f,1);
   U mask=event==Cars06::FireExploded?Actors::explode06(state.panel,t.mesh)
                                      :Actors::burnOut06(state.panel,t.mesh);
   release06(p,f,event==Cars06::FireExploded?17.f:3.f,t.mesh,mask,t.rgb);
   if(event==Cars06::FireExploded){
    Actors::engineFlash(p);
    puff({p+V{0,.9f,0},1.f,0xff8a2a,4u,V{0,5.f,0}});
    for(int k=0;k<22;k++){
     float ang=k*2.39996f,rad=1.2f+.24f*(k%5);
     puff({p+V{cosf(ang)*rad,.6f+.16f*(k%4),sinf(ang)*rad},
           .55f+.4f*((k*37)%10)*.1f,k%3?0xf07818u:0x35302a,
           PuffVisualOnly|4u,V{cosf(ang)*7.f,4.5f+(k%5),sinf(ang)*7.f}});
    }
    Audio::cue(Audio::Burst,p+V{0,.8f,0},1.f);
    user.v*=.35f;a.lateral*=.4f;
    notice("Fuel tank exploded   V to leave the wreck");
   }else notice("Burned out   V to leave the wreck");
  }
 }
 const bool heap=grip(a,t,p,f,right);
 float u=user.v,v=a.lateral,speed=ab(u),motion=__builtin_sqrtf(u*u+v*v);
 const bool arcade=Cars06::enabled;
 const Ride::Feel feel=mapMode?Ride::feel(t):Ride::Feel{};
 // The signed shift clock can only be in one gear at a time. Positive
 // seconds are the existing reverse latch. Negative seconds hold low gear
 // for a short, throttle-controlled drive out of a real handbrake slide.
 float hold=arcade?mx(0,-a.shift):0;
 if(arcade){
  if(!user.grounded||u<4.f||throttle<-.03f||state.panel.disabled)hold=0;
  else if(parking){
   float slip=smooth(.055f,.21f,ab(v)/mx(5.f,u));
   hold=mn(.44f,hold+dt*1.86f*slip*smooth(.12f,.56f,ab(a.rate)));
  }else hold=mx(0,hold-dt);
  // Preserve full lock, with finer aim around the analogue stick centre.
  side*=.84f+.16f*ab(side);
  a.shift=mx(0,a.shift);
 }
 if(!boost&&throttle>0)throttle*=1-.23f*smooth(21,37,speed);
 constexpr float gravity=9.81f;
 float base=t.front+t.rear;
 // Use a short reverse gear when the car has debris under or beside it.
 // Keep a deliberate stop between forward and reverse, even on a slope.
 bool inRubble=arcade&&throttle<-.03f&&!parking&&user.grounded&&!state.panel.disabled&&
               motion<6.f&&streetNearRubble(p,user.yaw);
 float recovery=inRubble?(1-smooth(1.4f,6.f,motion))*smooth(.14f,.86f,-throttle):0;
 if(u>.12f)a.reverse=false;
 if(parking||throttle>=-.03f){
  a.shift=0;if(u>=-.02f)a.reverse=false;
 }else if(!a.reverse){
  bool stopped=motion<.12f||(inRubble&&speed<.12f&&ab(v)<.65f);
  a.shift=stopped?a.shift+dt:0;a.reverse=a.shift>=.19f-.10f*recovery;
 }
 if(hold>0)a.shift=-hold;
 bool braking=(throttle<0&&!a.reverse)||(throttle>0&&u<-.04f);
 a.hand=approach(a.hand,parking?1.f:0.f,dt*(parking?11.f:6.8f));
 a.pedal=approach(a.pedal,braking?ab(throttle):0,dt*16.f);
 float command=braking||parking?0:throttle;
 float front=0,back=0,lock=0,prior=a.rate,spinning=0;
 if(mapMode){
  float power=state.panel.disabled?0.f:(1-.72f*smooth(.25f,1,state.panel.wear))*(1-.47f*CarCuts::past[Coach::streetType(t.mesh)].engine)*(1-.55f*state.panel.fire);
  if(state.panel.fuel>.45f)power*=.84f+.16f*sinf(simTick*.9f);
  int gone=0;for(int i=0;i<4;i++)if(Cars06::wheelMask(t.mesh,state.panel.missing)&(1u<<(20+i))){++gone;a.grip[i]*=.35f;}
  // Bent bodywork and a lost front wheel drag the steering to one side.
  float bend=(state.panel.crumple[3]-state.panel.crumple[2])*.03f;
  if(state.panel.missing&(1u<<21))bend+=.035f;
  if(state.panel.missing&(1u<<20))bend-=.035f;
  bend*=smooth(2.f,9.f,speed);
  a.rough+=.28f*(state.panel.crumple[0]*.35f+state.panel.crumple[1]*.2f+gone*.5f);
  // Against rubble or a wall the engine has far more to give than on the road:
  // held back, the wheels dig in with no speed floor.
  const float resisted=(command>0?state.previous:-state.previous)-speed;
  const float load=command!=0?smooth(.7f*dt,12.f*dt,resisted)*(1-smooth(5.f,19.f,speed)):0;
  const bool haul=bus||mass(t.mesh)>1.65f;
  float shove=0;
  if(command>0)shove=load*command*power*mn(t.power,.9f*t.mu*gravity)*(funCarMode?1.9f:1.f)*(haul?1.84f:1.61f);
  else if(command<0)shove=load*command*power*7.f+command*recovery*3.f;
  const auto f2=Handling::feel(t,feel,bus,rearDrive);
  if(user.grounded){
   const auto o=Handling::drive(a,t,f2,{dt,throttle,side,command,shove,boost,parking,braking,Cars06::bike(t.mesh),bus},u,v,power,bend);
   front=o.front;back=o.back;lock=o.lock;spinning=o.spin;state.steer=lock;
  }else{
   // Off the ground the wheel still turns the car a little, as a cat turns.
   a.steering=approach(a.steering,clamp(side,-1,1),dt*4);a.rate+=dt*2.6f*a.steering;a.rate-=a.rate*mn(1.f,.7f*dt);a.rate=clamp(a.rate,-1.7f,1.7f);
   lock=state.steer=a.steering*t.lock*.7f;
  }
 }else{
 // Arcade throttle curve: strong initial punch, same full-throttle power.
 if(Cars06::enabled&&command>0)command*=1.22f-.22f*command;
 float high=smooth(23,40,speed);
 float rate=t.response*((side*a.steering<0||ab(side)<ab(a.steering))?1.26f:1.f)*(1+.82f*high);
 if(Cars06::enabled)rate*=1.18f;   // quicker rack, faster counter-steer
 if(arcade){
  // Fast taps should still be small corrections on the straight. Taking
  // lock back off, or countersteering a slide, gets the quicker rack.
  bool unwind=side*a.steering<0||ab(side)<ab(a.steering)||side*v>0;
  rate*=unwind?1.30f-.18f*high:1.12f-.52f*high;
 }
 if(mapMode)rate*=1+.3f*Ride::sharp;
 a.steering=approach(a.steering,clamp(side,-1,1),rate*dt);
 // On a map the wheel keeps more of its lock as the speed rises.
 const float sharp=mapMode&&!Cars06::bike(t.mesh)?Ride::sharp:0;
 float rack=t.lock/(1+.0118f*speed*speed*(2.92f-1.45f*sharp)/base)+.108f*smooth(7,29,speed);
 if(Cars06::enabled)rack*=1.07f;
 if(a.steering*v>0)rack+=.32f*smooth(.04f,.37f,ab(v)/mx(speed,4));
 state.steer=a.steering*rack;
 // Damage pull: folded sides and a missing front wheel drag the steering.
 if(Cars06::enabled){
  float pull=(state.panel.crumple[3]-state.panel.crumple[2])*.045f;
  if(state.panel.missing&(1u<<21))pull+=.035f;
  if(state.panel.missing&(1u<<20))pull-=.035f;
  state.steer+=pull*smooth(2.f,9.f,speed);
 }
 // Weight transfer and per-wheel grip allow kerbs, wet surfaces and
 // one-sided grass to influence braking and the available lateral force.
 float balance=clamp(t.weight-a.accel*t.height/(base*gravity),.245f,.76f);
 a.transfer=clamp(a.sideAccel*t.height/(t.track*gravity),-.73f,.73f);
 float left=.5f+.5f*a.transfer,mu=t.mu*gravity*(1-.105f*a.transfer*a.transfer)*(1+.073f*high)*(1+.42f*sharp*ab(a.steering));
 for(int i=0;i<4;i++){
  if(Cars06::wheelMask(t.mesh,state.panel.missing)&(1u<<(20+i)))a.grip[i]*=.08f;
  // Lateral weight transfer loads the outside tyres and unloads the inside.
  if(Cars06::enabled)a.grip[i]*=.86f+.28f*((i&1)?1-left:left);
 }
 float cf=mu*balance*(a.grip[0]*left+a.grip[1]*(1-left));
 float cr=mu*(1-balance)*(a.grip[2]*left+a.grip[3]*(1-left));
 float cap=cf+cr;
 float power=state.panel.disabled?0:t.power*(1-.72f*smooth(.25f,1,state.panel.wear)),minimum=bus?-7.f:-11.f;
 power*=1-.47f*(CarCuts::past)[Coach::streetType(t.mesh)].engine;
 if(Cars06::enabled){
  power*=1-.55f*state.panel.fire;                    // fire chokes the engine
  if(state.panel.fuel>.45f)                          // leaking fuel sputters
   power*=.84f+.16f*sinf(simTick*.9f);
 }
 float drive=clamp(command*power*(command>0?1.f:.49f+.33f*recovery),-.9f*cap,.9f*cap)*(1-a.pedal)*(1-a.hand);
 if(u<minimum&&drive<0)drive=0;
 float service=a.pedal*.98f,tail=v-base*t.weight*a.rate;
 float drag=a.hand*cr*.93f/mx(.02f,__builtin_sqrtf(u*u+tail*tail)),handForce=drag*speed;
 float use=ab(drive)/mx(.01f,cap);
 float frontUse=mx(service,use*(rearDrive?.79f:1.02f)),rearUse=mx(service,use*(rearDrive?1.04f:.87f));
 if(arcade&&!braking){
  // Keep some cornering grip at full throttle, especially on a tight
  // street turn. Give a loaded front axle priority over wheelspin.
  float reserve=(.28f-.13f*smooth(12.f,31.f,speed))*ab(a.steering);
  frontUse=mx(service,frontUse*(1-reserve));
 }
 cf*=__builtin_sqrtf(mx(.083f,1-frontUse*frontUse));
 cr*=__builtin_sqrtf(mx(.083f,1-rearUse*rearUse))*(1-.91f*a.hand);
 float lf=base*(1-t.weight),lr=base*t.weight,norm=mx(4.2f,speed);lock=state.steer;
 front=lock*clamp(u/4.2f,-1,1)-atan2f(v+lf*a.rate,norm);back=-atan2f(tail,norm);
 float fy=tyre(front,cf,(sport?11.2f:9.8f)*(1+.23f*high));
 // Arcade drift: rear-drive power oversteer and handbrake break the rear
 // loose progressively instead of as an on/off grip cliff.
 float driftGrip=1;
 if(Cars06::enabled){
  float steerLoad=ab(a.steering)*smooth(6,14,speed);
  if(rearDrive&&command>.55f)driftGrip-=.40f*smooth(.55f,1,command)*steerLoad;
  if(a.hand>.35f)driftGrip-=.28f*a.hand*smooth(5,12,speed);
  if(mapMode)driftGrip-=.34f*feel.drift*smooth(.09f,.24f,ab(atan2f(v,norm)))*smooth(.66f,.92f,command);
  driftGrip=mx(mapMode?.34f:.40f,driftGrip);
 }
 float rear=tyre(back,cr*1.055f*driftGrip,12.2f)-drag*tail*(1-service);
 float across=fy*cosf(lock),lateral=across+rear;
 float turn=(lf*across-lr*rear)/(base*base*(rearDrive?.245f:.297f));
 float beta=atan2f(v,norm),assist=smooth(.024f,.28f,ab(beta))*(1-(Cars06::enabled?.45f:.84f)*a.hand),sign=u>0?1.f:u<0?-1.f:0.f;
 const float hang=mapMode&&u>0?Ride::slide(feel,beta,a.steering,command,speed):0;
 turn+=((beta-hang)*(Cars06::enabled?8.6f:7.6f)*sign-a.rate*2.6f*(hang!=0?.35f:1.f))*assist;
 if(a.steering*v>0&&u>0)turn+=a.steering*6.2f*assist;
 // The nose follows the wheel straight away, but turns no faster than the
 // tyres can carry the car round, so it holds its line. The handbrake, or a
 // powerful car kept on the throttle, can still break it loose.
 if(sharp>0&&u>0){
  const float most=.94f*cap/mx(4.f,speed),want=clamp(u*tanf(lock)/base,-most,most),loose=mn(1.f,feel.drift)*smooth(.66f,.92f,command)*smooth(.14f,.30f,ab(beta));
  turn+=sharp*8.f*(want-a.rate)*smooth(3.f,8.f,speed)*(1-a.hand)*(1-loose);
 }
 // Handbrake turn-in: rotate toward the steering while the rear is loose.
 if(Cars06::enabled&&u>0)turn+=a.steering*a.hand*smooth(6,16,speed)*2.1f;
 if(arcade&&u>0){
  // A short handbrake stab rotates into the bend. After release, steer
  // into the skid to catch it, with gentle recovery at extreme slip.
  float slide=smooth(.15f,.62f,ab(beta));
  turn+=smooth(4,13,speed)*(a.steering*a.hand*(bus?.37f:1.38f)
        +slide*((beta-hang)*5.9f-a.rate*(hang!=0?.3f:1.46f))*(1-.76f*a.hand));
  // A tap starts rotation. As soon as the driver unwinds the wheel,
  // arrest excess yaw, with enough lateral slip left to link another turn.
  float catchSlide=smooth(.075f,.26f,ab(beta))*(1-a.hand);
  if(side*v>0||ab(side)<.09f)turn-=a.rate*(hang!=0?.4f:1.93f)*catchSlide;
  float limit=(bus?.82f+.3f*sharp:1.65f+.55f*sharp)-.44f*high;
  turn-=6.f*(a.rate-clamp(a.rate,-limit,limit));
 }
 turn+=a.pedal*(1-a.hand)*(beta*4.5f*sign-a.rate*.85f);
 turn-=a.rate*(.66f+.95f*a.pedal+.49f*smooth(17,37,speed));
 float previous=u;
 if(user.grounded&&cap>.001f){
  a.rate+=dt*turn;
  float kinematic=1-smooth(2.2f,6.2f,motion),target=u*tanf(lock)/base;
  a.rate+=(target-a.rate)*kinematic*mn(1,dt*14);a.rate*=smooth(.02f,.8f,motion);
  v+=lateral*dt;v+=(lr*target-v)*kinematic*mn(1,dt*15);
  float soil=a.grass?.35f+.65f*smooth(0,3.2f,motion):1;
  float rolling=(bus?1.12f:.68f)+.0026f*speed*speed+a.rough*1.25f*soil;
  if(Cars06::enabled){
   int goneWheels=0;
   for(int i=0;i<4;i++)if(state.panel.missing&(1u<<(20+i)))goneWheels++;
   rolling+=state.panel.crumple[0]*.35f+state.panel.crumple[1]*.2f+goneWheels*.24f;
  }
  {
   // Keep punch reserve past the first bend. Limit simultaneous forward
   // and lateral force when the driver asks for full steering lock.
   if(drive>0)drive*=1+(boost?.49f:.22f)*(1-.78f*ab(a.steering));
   if(arcade&&drive!=0){
    // Previous is the speed before contact resolution. Short gearing
    // supplies extra wheel torque only under load, with a smooth fade
    // as the car clears an obstruction. A short reverse gear can pull
    // against debris while the wheels are loaded, with no speed floor.
    float resisted=(command>0?state.previous:-state.previous)-speed;
    float load=smooth(.7f*dt,12.f*dt,resisted)*(1-smooth(5.f,19.f,speed));
    bool haul=bus||t.mesh==8||t.mesh==3||mass(t.mesh)>1.65f;
    if(drive<0)drive*=1+.25f*recovery;
    if(funCarMode)drive*=1+1.33f*load*smooth(.24f,.85f,ab(command));
    if(mapMode&&drive>0)drive*=Ride::pull(feel,speed,t.limit,load);
    drive*=1+load*smooth(.34f,.8f,ab(command))*(haul?.84f:.61f)*(drive>0?1.f:.62f+.48f*recovery);
    if(hold>0&&drive>0){
     float release=smooth(.015f,.18f,hold)*(1-a.hand);
     float catchWheel=side*v>0?1.f:1-.78f*ab(a.steering);
     drive*=1+release*catchWheel*(sport?.56f:haul?.31f:.47f);
    }
   }
   rolling-=.00086f*speed*speed;
  }
  float decel=rolling+service*cap*1.25f+handForce*(1-service);
  u+=dt*(drive-gravity*a.rise-fy*sinf(lock));u=approach(u,0,decel*dt);
  if(braking&&previous*u<0)u=0;
  if(motion<.12f&&(braking||parking))u=v=0;
  a.accel+=((u-previous)/dt-a.accel)*mn(1,dt*10);a.sideAccel+=(lateral-a.sideAccel)*mn(1,dt*10);
 }
 if(previous>=minimum)u=mx(minimum,u);u=mn(u,t.limit);
 }
 float delta=(a.rate+prior)*.5f*dt;
 if(ab(delta)>.000001f&&motorSideContact(user.eye-V{0,1.12f,0},user.yaw+delta)){
  // Stop only the obstructed part of a turn, not the straight motion.
  float lo=0,hi=1;
  for(int i=0;i<5;i++){
   float blend=.5f*(lo+hi);
   if(motorSideContact(user.eye-V{0,1.12f,0},user.yaw+delta*blend))hi=blend;else lo=blend;
  }
  delta*=lo;a.rate*=lo;
 }
 hasWitness=false;
 user.yaw+=delta;
 user.v=u*cosf(delta)+v*sinf(delta);a.lateral=v*cosf(delta)-u*sinf(delta);
 a.skid[0]=smooth(.13f,.33f,ab(front))*smooth(2.7f,7,motion);
 a.skid[1]=mx(a.hand,smooth(.092f,.285f,ab(back)))*smooth(2.7f,7,motion);
 if(mapMode){
  // Grip is at its best near .15, so rubber only shows past that.
  a.skid[0]=mx(smooth(.17f,.40f,ab(front)),.8f*smooth(.8f,1.f,a.pedal)*smooth(9,16,motion))*smooth(3,8,motion);
  a.skid[1]=mx(mx(a.hand*smooth(2.7f,7,motion),smooth(.17f,.38f,ab(back))*smooth(3,8,motion)),spinning);
 }
 // Limit the climb to what the suspension can follow on a steep heap.
 if(heap&&user.grounded){
  float cap=7.f+10.f*(1-smooth(.05f,.16f,ab(a.rise)));
  user.v=clamp(user.v,-cap,cap);
 }
 marks(a,bus);
 // streetRide resolves all four mounts at the final swept pose.
 for(int i=0;i<4;i++){
  float side=(i&1)?t.track:-t.track,arm=i<2?t.front:-t.rear;
  float path=(user.v-a.rate*side)*dt;
  if(i<2)path=path*cosf(lock)+(a.lateral+a.rate*arm)*dt*sinf(lock);
  else path*=1-a.hand;
  if(user.grounded)a.travel[i]+=path*(1-.068f*a.pedal);
 }
 state.distance=.5f*(a.travel[0]+a.travel[1]);state.previous=user.v;
 drivePower=!state.panel.disabled&&!parking?command*(user.v<0?-1:1):0;
 if(design!=Cars06::Bicycle)Audio::streetTyres(motion,mx(ab(a.lateral),a.skid[1]*speed*.57f),
      state.panel.disabled?0:ab(command),mx(a.pedal,a.hand),mass(t.mesh),
      {bool(state.panel.disabled),user.v<-.24f,sport,!user.grounded,carCab06&&!Cars06::bike(t.mesh),bus,Cars06::bike(t.mesh)});
 if(mapMode)Handling::follow(dt);
 f=forward(user.yaw);return f*user.v+V{-f.z,0,f.x}*a.lateral;
}

#include "street_ride.inc"
void motorImpact(V p,float speed){
 V f=forward(user.yaw),r={-f.z,0,f.x};
 V q=p-user.eye;
 auto& spec=Road::spec(motorChoice);
 V at=Road::hullZone>=0?Road::hullLocal:V{dot(q,f),q.y+1.132f,dot(q,r)};
 auto& panel=wheelState.panel;
 bool disabled=panel.disabled;
 float fireBefore=panel.fire,fuelBefore=panel.fuel;
 U previous=panel.missing;
 CarCuts::hit(panel,spec.mesh,user.eye-V{0,1.132f,0},f,at,speed,false,
              Road::hullOverhead,Road::hullLip,Road::hullSpan,funCarMode);
 U loss=panel.missing&~previous;
 if(panel.fire>fireBefore&&fireBefore<=0)notice("Engine fire   V to get out");
 else if(panel.fuel>.22f&&fuelBefore<=.22f)notice("Fuel leak");
 else if(panel.disabled&&!disabled)notice("Engine out   V to leave");
 V impact=user.eye+f*at.x+r*at.z+V{0,at.y-1.12f,0};
 // On a map one blow throws its bits once, however many steps it lasts.
 static int thrown;const bool fresh=!mapMode||simTick<thrown||simTick-thrown>14;if(fresh)thrown=simTick;
 if(fresh)puff({impact,clamp(.028f*ab(speed),.32f,1),0xb1b8be,4});
 if(fresh&&ab(speed)>16)puff({impact-f*(speed>0?.63f:-.63f)+V{0,.41f,0},.52f,0x85afc8,5});
 if(loss&0xffc00u)puff({impact,.46f,0x9fc4d4,5});   // window glass went
}
#include "street_driving.inc"
bool motorContact(V mid,V half,bool car){
 if(replay)return false;
 V motion=car?forward(user.yaw)*(user.v>=0?1.f:-1.f):mid-user.eye;
 motion.y=0;
 if((!car&&Actors::sq(motion)<1.e-12f)||(car&&ab(user.v)<.001f))return false;
 // The approach-side check lets a player move away from a stopped bus.
 // The fixed-step neighbourhood already includes both active viewpoints.
 for(int n=0;n<Actors::nNear;n++){
  int i=Actors::neighbours[n];
  const auto& a=Actors::states[i];
  V rel=mid-a.p;
  if(Actors::sq(rel)>92||a.hidden)continue;
  U kind=Actors::seeds[i].kind;
  if(Actors::dents[i].missing==Coach::shells[Coach::type06(kind)].available)continue;
  float h=Actors::shellHeight(kind),l=Actors::halfLength(kind),w=Actors::halfWidth(kind);
  if(rel.y-half.y>=h||rel.y+half.y<.14f)continue;
  V q=Actors::localHit(i,mid);
  float along=dot(motion,a.dir),across=motion.z*a.dir.x-motion.x*a.dir.z;
  float pad=half.x;
  if(mapMode&&Rail::lost(i)){
   // On its side: as wide as it was tall.
   const float roll=a.panic,s=sinf(roll),c=ab(cosf(roll));const V f=norm(V{a.dir.x,0,a.dir.z});q={rel.x*f.x+rel.z*f.z,rel.y,rel.z*f.x-rel.x*f.z+h*.5f*s};w=w*c+h*.5f*ab(s);h=h*c+2*w*0+2*Actors::halfWidth(kind)*ab(s);if(rel.y-half.y>=h-Actors::halfWidth(kind)*ab(s))continue;
  }
  float dx=ab(q.x)-l-pad-(car?ab(along)*.39f:0);
  float dz=ab(q.z)-w-pad-(car?ab(across)*.39f:0);
  if(dx>=0||dz>=0||(dx>dz?along*q.x:across*q.z)>=0)continue;
  if(car){
   float speed=user.v;
   if(ab(speed)>6){
    V panel={clamp(q.x,-l,l),clamp(q.y,.22f,h),clamp(q.z,-w,w)};
    execute({simTick,-100-i,panel,motion,clamp(.211f*ab(speed),1.f,10.f)},true);
    motorImpact(mid,speed);
   }
   user.v=ab(speed)>1?-speed*.19f:0;
  }
  return true;
 }
 return false;
}
void motorBody(int choice,V ground,float yaw,DriveState* d){
 const auto& t=Road::spec(choice);
 V f=forward(yaw);
 Actors::Model model={ground,f,{-f.z,0,f.x},atan2f(-f.z,f.x)};
 Actors::Seed src={0,t.mesh,t.rgb,931u,0};
 Actors::State state={};
 if(d){
  auto& a=d->tyres;
  model.damage=&d->panel;model.pitch=d->pitch;model.steer=d->steer;
  model.r.y=a.lean;model.p.y+=a.heave;
  model.travel=a.travel;model.offset=a.offset;
  if(!mapMode&&Cars06::bike(t.mesh)&&!carCab06&&!d->panel.disabled)Actors::havenDriver(model,t.mesh,d->distance);
  state.t=d->distance;state.brake=a.pedal>.035f||a.hand>.13f;
 }
 Actors::coach(model,src,state,src.rgb,true,true);
}
void motorPreview(int choice,V ground,float yaw){motorBody(choice,ground,yaw,nullptr);}
void motorDraw(int choice){motorBody(choice,user.eye-V{0,1.12f,0},user.yaw,&wheelState);}
Camera streetChase(float heading){
 const auto& a=wheelState.tyres;
 float speed=Road::smooth(5,38,ab(user.v));
 // Keep the road in view on power slides. A small change in focal length
 // conveys speed without moving the camera through walls on acceleration.
 float slip=atan2f(a.lateral,mx(7.f,ab(user.v)))*Road::smooth(3,12,user.v);
 float trail=heading+clamp(slip*.48f,-.26f,.26f);
 float bus=motorChoice==8?1.f:0.f;
 if(mapMode){
  auto& car=Coach::Street::plan(Road::spec(motorChoice).mesh);
  bus=clamp(mx((car.l-2.48f)*.31f,(car.roof-1.81f)*.41f),0,1.15f);
 }
 V centre=user.eye+V{0,a.heave*.67f,0};
 auto& follow=Road::Handling::chase;
 if(mapMode&&simTick-follow.tick<=2&&simTick>=follow.tick&&follow.tick){
  const float t=clamp(Phys::blend,0,1),yaw=follow.was+(follow.yaw-follow.was)*t+heading-user.yaw,back=follow.backWas+(follow.back-follow.backWas)*t;
  const V pivot=centre+V{0,.62f+2.05f*bus,0},dir=-forward(yaw,driveLookPitch-.262f-.05f*bus+.03f*speed);
  float range=6.75f+8.93f*bus+.55f*speed+back;V normal;ray(pivot,dir,range,normal);
  // In at once when something is in the way, out again gently.
  range=mx(.5f,range-.28f);follow.room=range=mn(range,follow.room+.10f);
  Camera c=look(pivot+dir*range,centre+V{0,.30f,0}+forward(yaw)*(3.8f+speed*2.6f));
  c.tanHalfY=.570f+.135f*speed;return c;
 }
 V pivot=centre+V{0,.59f+2.11f*bus,0};
 V dir=-forward(trail,driveLookPitch-.374f+.035f*speed);
 float range=7.07f+8.93f*bus+.42f*speed;V normal;
 ray(pivot,dir,range,normal);
 Camera c=look(pivot+dir*mx(.5f,range-.28f),centre+forward(heading+slip*.24f)*(3.8f+speed*2.2f));
 c.tanHalfY=.566f+.105f*speed;
 return c;
}
Camera streetCarCamera(float heading){
 auto& p=Coach::Street::plan(Road::spec(motorChoice).mesh);
 V f=forward(user.yaw),r={-f.z,0,f.x};
 float seatZ=Cars06::bike(p.kind)||Cars06::design(p.kind)==Cars06::Tractor?0.f:.405f;
 float y=Coach::Street::eyeY(p)+wheelState.tyres.heave+p.seat*wheelState.pitch+seatZ*wheelState.tyres.lean;
 V eye=user.eye+f*p.seat+r*seatZ+V{0,y-1.12f,0};
 return look(eye,eye+forward(heading,driveLookPitch+wheelState.pitch*.68f-(Cars06::bus(p.kind)?.136f:.057f)));
}

// Traffic reacting to a moving player cannot be reconstructed from building
// commands alone. Keep a sparse final snapshot of damaged traffic, so F9 and
// replay return to the same cars in the same places without saving the fleet.
struct CarPatch {int id;Actors::State state;Actors::Damage damage;};
CarPatch* damagedState;
U savedCount;
#include "transit06.inc"
namespace WorldTraffic {static void remember();static void restored();}
void motorRemember(){
 if(mapMode)WorldTraffic::remember();
 Transit06::remember();
 returnCar=wheelState;returnCar.choice=motorChoice;Road::archive=Road::track;
 if(!damagedState)damagedState=make<CarPatch>(Actors::nCars);
 savedCount=0;
 for(int i=0;i<Actors::nCars;i++){
  auto& d=Actors::dents[i];
  // A street slot stores the parked pose even after a damage-free drive.
  // Preserve the hidden slot of the active driver as well, so a load
  // cannot leave a duplicate car at its original parking space.
  bool local=i>=Actors::nRoad&&i<Actors::nRoad+Actors::streetCars;
  if(!local&&!d.count&&!d.disabled&&!d.drop&&!d.fire&&!d.fuel)continue;
  damagedState[savedCount++]={i,Actors::states[i],d};
 }
}
void motorRestore(){
 Transit06::restore();
 wheelState=returnCar;motorChoice=wheelState.choice;Road::track=Road::archive;
 for(int i=0;i<Actors::nCars;i++){
  auto& d=Actors::dents[i];
  if(d.count||d.disabled||d.drop||d.fire||d.fuel)d={};
 }
 for(U j=0;j<savedCount;j++){
  auto& patch=damagedState[j];
  Actors::states[patch.id]=patch.state;
  Actors::dents[patch.id]=patch.damage;
 }
 if(mapMode)WorldTraffic::restored();
 // Input drives before the first post-load Actors::update. Prime the
 // collision list now, including the second seat's potential location.
 if(mapMode&&Actors::streetInstalled){
  Actors::nNear=0;Actors::observer=user.eye;
  for(int j=0;j<Actors::streetCars;j++)Actors::neighbours[Actors::nNear++]=Actors::nRoad+j;
 }
}
bool motorWrite(H file){
 motorRemember();
 return Transit06::write(file)&&put(file,&returnCar,sizeof(returnCar))&&put(file,&savedCount,sizeof(savedCount))&&
        (!savedCount||put(file,damagedState,savedCount*sizeof(CarPatch)))&&
        put(file,&Road::archive.n,sizeof(int))&&put(file,&Road::archive.cursor,sizeof(int))&&put(file,&Road::archive.smokeAt,sizeof(int))&&
        (!Road::archive.n||put(file,Road::archive.strips,Road::archive.n*sizeof(Road::Strip)));
}
bool motorValid(const Actors::Damage& d){
 if(!(d.wear>=0&&d.wear<=1)||d.missing>0xffffffu)return false;
 if(!(d.fuel>=0&&d.fuel<=1)||!(d.fire>=0&&d.fire<=1))return false;
 for(int i=0;i<4;i++)if(!(d.crumple[i]>=0&&d.crumple[i]<=1))return false;
 if(d.count<0||d.count>10000000||!(d.drop>=0&&d.drop<2000))return false;
 for(int j=0;j<d.count&&j<5;j++)if(!(Actors::sq(d.dent[j].centre)<700&&d.dent[j].radius>0&&d.dent[j].radius<3))return false;
 return true;
}
bool motorRead(H file){
 if(!Transit06::read(file)||!get(file,&returnCar,sizeof(returnCar))||!get(file,&savedCount,sizeof(savedCount))||savedCount>U(Actors::nCars))return false;
 if(!(returnCar.choice>=0&&returnCar.choice<Road::choiceCount()&&ab(returnCar.distance)<1.e7f&&ab(returnCar.steer)<1&&ab(returnCar.pitch)<1&&
      ab(returnCar.previous)<150&&motorValid(returnCar.panel)))return false;
 if(!damagedState)damagedState=make<CarPatch>(Actors::nCars);
 if(savedCount&&!get(file,damagedState,savedCount*sizeof(CarPatch)))return false;
 for(U j=0;j<savedCount;j++){
  auto& entry=damagedState[j];
  if(U(entry.id)>=U(Actors::nCars)||(j&&entry.id<=damagedState[j-1].id)||!motorValid(entry.damage))return false;
  auto& a=entry.state;
  bool traffic=mapMode&&entry.id>=Actors::nRoad&&entry.id<Actors::nRoad+Actors::streetCars;
  float limit=20000.f;
  if(!(((mapMode&&traffic&&a.light<=World::head.lanes&&a.bay<(Rail::mine(WorldTraffic::role[entry.id-Actors::nRoad])?256u:8u))||(!mapMode&&!a.light&&!a.bay))&&a.t>=0&&a.t<=limit&&Actors::sq(a.p)<2.8e8f&&
       Actors::sq(a.dir)<1.01f&&a.sign==1&&ab(a.speed)<200&&ab(a.cruise)<200&&ab(a.stamp)<110000&&ab(a.hold)<110000&&
       ab(a.check)<110000&&ab(a.dwell)<110000&&ab(a.stride)<1.e7f))return false;
 }
 // Reject non-finite tyre state or invalid contact data before updating
 // the active car. Tracks are cosmetic, with a bounded replay snapshot.
 const auto& a=returnCar.tyres;
 if(!(ab(a.lateral)<150&&ab(a.rate)<60&&a.hand>=0&&a.hand<=1&&a.pedal>=0&&a.pedal<=1&&
      ab(a.steering)<=1&&ab(a.shift)<1&&ab(a.lean)<1&&ab(a.heave)<.5f&&ab(a.pitchRate)<100&&
      ab(a.leanRate)<100&&ab(a.heaveRate)<100&&ab(a.lastY)<17000&&ab(a.accel)<200&&ab(a.sideAccel)<200))return false;
 for(int i=0;i<4;i++)if(!(ab(a.travel[i])<1.e7f&&ab(a.offset[i])<1&&len(a.last[i])<17000))return false;
 auto& r=Road::archive;
 if(!get(file,&r.n,sizeof(r.n))||!get(file,&r.cursor,sizeof(r.cursor))||!get(file,&r.smokeAt,sizeof(r.smokeAt)))return false;
 if(U(r.n)>Road::limit||U(r.cursor)>=Road::limit||r.cursor>r.n||U(r.smokeAt)>6048020)return false;
 if(r.n&&!get(file,r.strips,r.n*sizeof(Road::Strip)))return false;
 for(int i=0;i<r.n;i++){
  auto& m=r.strips[i];if(!(len(m.p)<17000&&ab(m.length)<2&&ab(m.yaw)<4&&ab(m.slope)<2&&m.opacity>=0&&m.opacity<=1&&U(m.at)<=6048000))return false;
 }
 return true;
}
