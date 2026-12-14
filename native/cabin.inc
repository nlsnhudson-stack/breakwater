// Cabin riders use contacts in the same moving frame as the aircraft.
// Only controls are sampled at display cadence. Gravity, loss of support,
// and crossing an opening advance at the ordinary 60 Hz physics tick.
static V localEyes(const Seat& s){
 return s.local+V{0,cabin[currentAir().model].eyes,0};
}
static Camera cabinCamera(int who){
 auto& a=currentAir();auto& s=currentAir().walkers[who];
 auto q=a.orient(),head=basis(s.yaw,s.pitch,0);
 return {a.p+q.rotate(localEyes(s)),-q.rotate(head.z),q.rotate(head.x),q.rotate(head.y),.67f,(split?W/2:W)/float(Ht)};
}
Camera camera(int who){return cabinCamera(who==1?1:0);}
bool enter(int who,bool teleport){
 auto& a=currentAir();if(U(who)>1||!a.exists)return false;
 auto& c=cabin[a.model];auto& s=currentAir().walkers[who];
 if(s.inside&&!teleport)return true;
 float near=a.model==7?7.15f:who?entryZ[a.model]:(c.z0+.88f);
 bool upper=a.model==7&&teleport&&a.walkers[1-who].inside&&!a.walkers[1-who].outside&&a.walkers[1-who].local.y>=.3f;
 float deckY=upper?.4f:c.floor;
 auto& host=a.walkers[1-who];
 if(teleport&&host.inside&&!host.outside)near=clamp(host.local.z+1.25f,c.z0+.25f,cabinEnd[a.model]-.15f);
 float safe=near;bool found=false;
 for(int k=0;k<(teleport?180:80);k++){
  float z=near+(k&1?1.f:-1.f)*((k+1)/2)*.49f;
  if(a.model==7&&z>9.6f&&(!upper||z<15.45f))continue;
  if(z<c.z0+.18f||z>cabinEnd[a.model]-.1f||emptySkin({0,deckY,z}))continue;
  if(teleport&&((a.snapped&&z+.19f>=a.seam)||emptySkin({0,deckY,z},{.16f,.04f,.16f})||
     (host.inside&&!host.outside&&ab(z-host.local.z)<.75f)))continue;
  safe=z;found=true;break;
 }
 if(!found)return false;
 s={};s.inside=s.support=1;
 s.local={0,deckY,safe};s.yaw=teleport&&host.inside?(safe>host.local.z?0:3.14159265f):who?0:3.14159265f;
 if(a.model==7&&!upper)s.yaw=3.14159265f;
 s.lastVelocity=a.v;
 if(a.pilot==who+1){
  a.pilot=0;a.pitchStick=a.bankStick=a.rudder=a.thrust=0;a.braking=0;
  if(!a.crashed&&!a.grounded)a.pitchRate=a.rollRate=a.yawRate=0;
 }
 auto& out=who?guest:user;
 out.eye=a.p+a.orient().rotate(localEyes(s));out.v=out.vy=0;
 if(!who){
  notice(a.model==7?"Stairs ahead    /    Upper aisle beside the stair rail":"Cabin    /    R1 kit    R2 use    Triangle to pilot");
 }
 return true;
}
V leaveSeat(int who){
 auto& a=currentAir();auto& s=currentAir().walkers[who==1?1:0];
 if(!s.inside)return s.exit;
 auto q=a.orient();auto cam=cabinCamera(who==1?1:0);
 s.exit=cam.eye;s.exitVelocity=a.v+q.rotate(s.v)+cross(a.omega,q.rotate(s.local));
 s.inside=s.jump=s.cut=0;
 auto& out=who?guest:user;
 out={s.exit,atan2f(cam.dir.x,-cam.dir.z),atan2f(cam.dir.y,__builtin_sqrtf(cam.dir.x*cam.dir.x+cam.dir.z*cam.dir.z)),0,s.exitVelocity.y,1,false};
 fallMotion06[who]={s.exitVelocity.x,0,s.exitVelocity.z};lastFallEye06[who]=out.eye;
 if(a.pilot==who+1)a.pilot=0;
 return s.exit;
}
bool pilot(int who){
 auto& a=currentAir();if(!a.exists||U(who)>1)return false;
 if(a.pilot&&a.pilot!=who+1&&!enter(a.pilot-1))return false;
 currentAir().walkers[who]={};a.pilot=who+1;
 a.viewYaw=a.viewPitch=a.pitchStick=a.bankStick=a.rudder=a.thrust=0;a.braking=0;
 auto& out=who?guest:user;
 out={a.p,a.yaw,a.pitch,0,0,0,a.grounded!=0};
 notice(who?"Player 2    /    Flight deck":"Player 1    /    Flight deck");
 return true;
}
void guestControls(float dt){
 auto& a=currentAir();if(a.pilot!=2||replay||pause||help)return;
 if(pressed['M']||tap(32768)){if(!enter(1))notice("No intact cabin floor");return;}
 if(pressed['O']||exitPad06()){
  a.pilot=0;a.pitchStick=a.bankStick=a.rudder=a.thrust=0;
  guest={a.p+a.orient().x*(fleet[a.model].spec.radius+1.3f),a.yaw,-.2f,0,a.v.y,1,false};
  return;
 }
 if(pressed['N']||tap(16384)){a.cockpit=!a.cockpit;a.viewYaw=a.viewPitch=0;}
 manualLook06(a,dt*(axisPad(pad.rx)*2.68f+(a.crashed?1.9f*(keys[39]-keys[37]):0.f)),
  dt*(axisPad(pad.ry)*2.68f*(invertLook?-1.f:1.f)+(a.crashed?1.65f*(keys[38]-keys[40]):0.f)));
 if(a.crashed)return;
 if((pressed['U']||(tap(128)&&!(pad.buttons&32)))&&!a.grounded&&!a.gearLost){a.gearDown=!a.gearDown;a.assist=0;}
 
 a.bankStick=clamp(keys['L']-keys['J']+axisPad(pad.lx),-1,1);
 a.pitchStick=clamp(keys[40]-keys[38]-axisPad(pad.ly),-1,1);
 a.rudder=clamp(keys[39]-keys[37]+!!(pad.buttons&512)-!!(pad.buttons&256),-1,1);
 a.thrust=clamp(keys['I']-keys['K']+(int(pad.rt)-int(pad.lt))/255.f,-1,1);
 a.braking=keys['K']||!!(pad.buttons&(4096|1));
 if(a.braking||ab(a.pitchStick)+ab(a.bankStick)+ab(a.rudder)+ab(a.thrust)>.07f)a.assist=0;
}
void walk(int who,float f,float side,float dx,float dy){
 if(U(who)>1||!currentAir().walkers[who].inside||pause||help||replay)return;
 auto& s=currentAir().walkers[who];
 s.fwd=clamp(f,-1,1);s.side=clamp(side,-1,1);
 s.yaw+=dx;s.pitch=clamp(s.pitch+dy,-1.52f,1.52f);
 s.jump|=!!(pressed[who?'U':32]||tap(4096));
 if((who?pressed['N']:(hitClick||pressed['X']))||kitPress06(who)){s.cut=1;kitMotion06(who);}
 s.fast=keys[16]||!!(pad.buttons&64);
 walkMotion06(who,f,side,s.fast,sampleDt06);
}
// Opening volumes use the same airframe-space boxes as impact tears, so
// the cut affects the actual skin, fittings, its shadow and the walkable deck.
#include "cabinKit06.inc"
static void moveSeat(int who,float dt){
 auto& s=currentAir().walkers[who];if(!s.inside)return;
 auto& a=currentAir();auto& skin=deck[a.model];
 if(s.cut){cutFromSeat(s);s.cut=0;}
 auto q=a.orient();
 V wish=limit(forward(s.yaw)*s.fwd+forward(s.yaw+1.57079633f)*s.side,1)*(s.fast?6.6f:3.95f);
 // Stay in the moving frame, including during throttle changes, trim
 // and jumps. Only a wreck can impart an inertial shock to the rider.
 V g=q.inverse({0,-9.81f,0});
 if(a.crashed)g-=q.inverse(limit((a.v-s.lastVelocity)/dt,23.f));
 s.lastVelocity=a.v;
 bool grounded=s.support!=0;
 float grip=clamp((q.y.y-.55f)*3.35f,0,1);
 if(grounded&&!a.crashed){g.x*=1-grip;g.z*=1-grip;}
 float traction=grounded?grip:.16f;
 s.v.x=approach(s.v.x,wish.x,dt*18*traction);
 s.v.z=approach(s.v.z,wish.z,dt*18*traction);
 s.v+=g*dt;
 bool jump=s.jump&&grounded;s.jump=0;
 V p=s.local+s.v*dt;float oldY=s.local.y;
 // The aft stair is a continuous walking surface over the visible treads.
 // The upper walkway beside it is separated by the rail.
 bool jumbo=a.model==7;
 if(jumbo&&!s.outside){
  // Keep upper-deck walkers at the rail above the lower stair landing.
  if(oldY>.12f&&s.local.z<10&&p.z>=10&&p.x<.9f){p.z=9.999f;s.v.z=0;}
  if(p.z>=10&&p.z<=15){
   if(s.local.x>.67f&&oldY>.12f)p.x=mx(.97f,p.x);
   else p.x=mn(.45f,p.x);
  }
  if(oldY>.12f&&s.local.x>.55f&&s.local.z>=8.39f&&s.local.z<=17.21f&&
     (p.z<8.4f||p.z>17.2f)&&p.x>.55f&&p.x<=1.72f)
   p.z=clamp(p.z,8.4f,17.2f);
 }
 Cabin c=cabinAt07(a.model,p);
 if(jumbo&&oldY>=.28f&&!stair07(p)&&p.y>=.1f)c.floor=.4f;
 float end=cabinEnd[a.model],radius=fleet[a.model].spec.radius,above=c.floor+c.ceiling;
 float width=clamp(.188f*c.eyes,.2f,.32f),height=mn(c.ceiling-.04f,c.eyes*1.12f);
 // Is the entire body rectangle open on this face? At each strip, extend
 // a continuous run across one axis, then advance to its lowest upper
 // edge. Each strip consumes at least one edge of the ten real openings.
 // Adjacent cuts can form a doorway, but a surviving rail still blocks it.
 auto clear=[&](V lo,V hi,int axis){
  int u=(axis+1)%3,v=(axis+2)%3;
  float wall=Phys::axis(lo,axis),begin=Phys::axis(lo,u),finish=Phys::axis(hi,u);
  float y=Phys::axis(lo,v),top=Phys::axis(hi,v);
  for(int strip=0;strip<a.tears;strip++){
   float next=top,x=begin;
   for(int span=0;span<a.tears&&x<finish;span++){
    float right=x,high=y;
    for(int j=0;j<a.tears;j++){
     const auto& h=a.hole[j];
     if(ab(Phys::axis(h.p,axis)-wall)>Phys::axis(h.h,axis))continue;
     V l=h.p-h.h,r=h.p+h.h;
     if(Phys::axis(l,u)>x+.001f||Phys::axis(l,v)>y+.001f||Phys::axis(r,v)<=y)continue;
     if(Phys::axis(r,u)>right){right=Phys::axis(r,u);high=Phys::axis(r,v);}
    }
    if(right<=x)return false;
    x=right;next=mn(next,high);
   }
   if(x<finish)return false;
   if(next>=top)return true;
   y=next;
  }
  return false;
 };
 auto passage=[&](V foot){
  float x=foot.x<0?-c.half:c.half;
  return clear({x,c.floor+.055f,foot.z-width},{x,c.floor+height,foot.z+width},0);
 };
 auto hatch=[&](float h){
  return clear({p.x-width,h,p.z-width},{p.x+width,h,p.z+width},1);
 };
 auto roofPassage=[&](){
  if(!hatch(above))return false;
  // A full side gap may reach the cabin liner but leave the curved
  // exterior roof unbroken directly overhead.
  float y=skin.sample(p,true);
  return y<-999.f||!roofHere({p.x,y,p.z});
 };
 auto endDoor=[&](float z){
  return clear({p.x-width,c.floor+.055f,z},{p.x+width,c.floor+height,z},2);
 };
 // Buffer a running jump at a high wing until the feet leave the sill.
 // Jumping too early would strike the low cabin roof and kill the climb.
 // Release the request immediately on stopping or leaving the opening.
 if(jump){
  V root={p.x<0?-c.half:c.half,c.floor,p.z};
  if(!s.outside&&ab(p.x)>c.aisle&&ab(p.x)<=c.half&&p.x*wish.x>.01f&&
     p.x*s.v.x>.01f&&passage(p)&&wingHere(root)&&skin.sample(root,false)>c.floor+.74f)
   s.jump=1;
  else{
   s.v.y=__builtin_sqrtf(19.62f*mx(2.1f,2.f*radius+.33f));s.support=0;
   p.y=oldY+s.v.y*dt;
  }
 }
 bool boarding=false,unboarding=false;
 if(!s.outside){
  bool side=ab(p.x)>c.aisle&&passage(p);
  // A diagonal movement hitting the edge of the opening stops against
  // the frame instead of teleporting the rider back to the aisle.
  if(!side&&ab(p.x)>c.aisle&&ab(s.local.x)>c.aisle&&passage(s.local)){
   p.z=s.local.z;s.v.z=0;side=true;
  }
  float limitX=side?radius+.45f:c.aisle;
  float right=jumbo&&c.floor>.3f&&p.z>=8.39f&&p.z<=17.21f&&!side?1.70f:limitX;
  if(ab(p.x)>limitX&&p.x<0||p.x>right){p.x=clamp(p.x,-limitX,right);s.v.x=0;}
  if(p.z<c.z0+.1f&&!endDoor(c.z0)){p.z=c.z0+.1f;s.v.z=0;}
  if(p.z>end-.1f&&!endDoor(end)){p.z=end-.1f;s.v.z=0;}
  bool through=jumbo&&above<.35f&&hatch(.4f);
  if(through)above=2.98f;
  bool skylight=p.y+c.eyes>above-.05f&&roofPassage();
  if(!skylight&&p.y+c.eyes>above-.05f){p.y=above-.05f-c.eyes;s.v.y=mn(0,s.v.y);}
  unboarding=side&&ab(p.x)>c.half;
  if(unboarding||p.z<c.z0||p.z>end||(skylight&&p.y>above))s.outside=1;
 }else{
  bool along=p.z>=c.z0&&p.z<=end;
  if(along&&ab(p.x)<c.half&&p.y<above-.03f&&p.y>=c.floor-.34f){
   if(ab(s.local.x)>=c.half){
    if(passage(p)&&p.y<c.floor+.79f&&s.v.y<=.01f){s.outside=0;boarding=true;}
    else {p.x=s.local.x;s.v.x=0;}
   }else if(s.local.z<c.z0||s.local.z>end){
    if(endDoor(s.local.z<c.z0?c.z0:end))s.outside=0;
    else {p.z=s.local.z;s.v.z=0;}
   }else if(roofPassage())s.outside=0;
  }
 }
 float support=-1000;
 bool inDeck=p.z>=c.z0&&p.z<=end&&ab(p.x)<=c.half+.06f;
 if(inDeck&&!s.outside&&oldY>=c.floor-.12f&&!hatch(c.floor))support=c.floor;
 if(jumbo&&inDeck&&!s.outside&&support<-999&&oldY>=-2.52f&&!hatch(-2.4f))support=-2.4f;
 if(s.outside){
  float wing=skin.sample(p,false),roof=skin.sample(p,true);
  // Step over a low wing root while passing the threshold. High-mounted
  // wings require a jump. Never stand on a missing panel or a cut roof.
  float step=unboarding&&grounded?.74f:.48f;
  if(wingHere(p)&&wing<=oldY+step)support=wing;
  if(roofHere({p.x,roof,p.z})&&roof<=oldY+.35f)support=mx(support,roof);
 }
 s.support=0;
 if(p.y<=support+(boarding&&grounded?.79f:jumbo&&grounded?.085f:.035f)&&s.v.y<=.01f&&q.y.y>.055f){
  p.y=support;s.v.y=0;s.support=1;
  if(ab(p.x)>c.half||support>above-.15f)s.outside=1;
 }
 s.local=p;
 if((s.outside&&(q.y.y<.34f||p.y<-radius-.42f||ab(p.x)>span(a.model)*.5f+.35f))||
     p.y<-radius-.6f||p.y>radius+5.f||ab(p.z)>length(a.model)*.52f){
  // Wrecks already supply their angular momentum in leaveSeat. Include
  // the tangential velocity of a rotating, still flying wing as well.
  if(!a.crashed)s.v+=cross({a.pitchRate,-a.yawRate,-a.rollRate},s.local);
  leaveSeat(who);return;
 }
 auto& out=who?guest:user;
 out.eye=a.p+q.rotate(localEyes(s));out.grounded=s.support!=0;
}
static void seatTick(float dt){
 cabinKitStep06(currentAir());
 for(int i=0;i<2;i++)if(currentAir().walkers[i].inside)moveSeat(i,dt);
}
