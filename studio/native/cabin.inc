// Cabin riders use contacts in the same moving frame as the aircraft.
// Only controls are sampled at display cadence. Gravity, loss of support,
// and crossing an opening advance at the ordinary 60 Hz physics tick.
// People stand along gravity, whatever the airframe is doing. s.yaw is the
// heading from the nose, level with the world.
static Upright::Body standing07[2];static V lastUp07[2];
// Where the feet last stood, so a narrow gap at a sill does not count as a fall.
static float sill07[2],sillAge07[2];
static V worldUp(const Attitude& q){return q.inverse({0,1,0});}
#include "felt.inc"
static float stature(const Seat& s){
 auto& a=currentAir();auto& b=standing07[&s==&a.walkers[1]];float full=mn(cabin[a.model].ceiling-.04f,cabin[a.model].eyes*1.12f);
 if(b.tall>0&&b.tall<full)return b.tall/full;
 if(s.outside||chairs[a.model].n<20)return 1;
 const float under=clamp((ab(s.local.x)-cabin[a.model].half+1.f)*2.6f,0,1);return 1-.10f*under*under*(3-2*under);
}
// Climbing in from outside, the view comes after the feet instead of jumping there.
static struct Glide {V from;U at;} glide[2];static V glided(int who){const float u=(U(simTick)-glide[who].at)/20.f;return u>=1||u<0?V{}:glide[who].from*((1-u)*(1-u)*(1+2*u));}
static V localEyes(const Seat& s){
 auto& a=currentAir();return s.local+glided(&s==&a.walkers[1])+stanceUp(a,&s==&a.walkers[1])*(cabin[a.model].eyes*stature(s)*(standing07[&s==&a.walkers[1]].tall>0?1.f:1-.42f*Gait::body[&s==&a.walkers[1]].low)+standing07[&s==&a.walkers[1]].ease);
}
static Camera cabinCamera(int who){
 auto& a=currentAir();auto& s=currentAir().walkers[who];InPiece in(a,pieceOf(a,who));
 auto q=a.orient(),head=headOf(a,s,s.pitch);
 return {a.p+q.rotate(localEyes(s)),-head.z,head.x,head.y,.67f,(split?W/2:W)/float(Ht)};
}
Camera camera(int who){return cabinCamera(who==1?1:0);}
bool enter(int who,bool teleport){
 auto& a=currentAir();if(U(who)>1||!a.exists)return false;
 auto& c=cabin[a.model];auto& s=currentAir().walkers[who];
 if(s.inside&&!teleport)return true;
 berth[who]={};
 float near=a.model==7?7.15f*grown:who?entryZ[a.model]:(c.z0+.88f);
 bool upper=a.model==7&&teleport&&a.walkers[1-who].inside&&!a.walkers[1-who].outside&&a.walkers[1-who].local.y>=.3f;
 float deckY=upper?upDeck:c.floor;
 auto& host=a.walkers[1-who];
 if(teleport&&host.inside&&!host.outside)near=clamp(host.local.z+1.25f,c.z0+.25f,cabinEnd[a.model]-.15f);
 float safe=near;bool found=false;
 for(int k=0;k<(teleport?180:80);k++){
  float z=near+(k&1?1.f:-1.f)*((k+1)/2)*.49f;
  if(a.model==7&&z>9.6f*grown&&(!upper||z<15.45f*grown))continue;
  if((a.snapped&&z+.19f>=a.seam)||z<c.z0+.18f||z>cabinEnd[a.model]-.1f||emptySkin({0,deckY,z}))continue;
  if(teleport&&(emptySkin({0,deckY,z},{.16f,.04f,.16f})||
     (host.inside&&!host.outside&&ab(z-host.local.z)<.75f)))continue;
  safe=z;found=true;break;
 }
 // Up from the controls: beside the seat, facing the way it was.
 const bool rose=!teleport&&a.pilot==who+1&&fore[a.model].n&&!emptySkin({0,fore[a.model].floor+.05f,fore[a.model].stand});
 if(rose){safe=fore[a.model].stand;deckY=fore[a.model].floor;}
 else if(!found){notice("No intact cabin floor");return false;}
 s={};sillAge07[who]=9;standing07[who]={};stance07[who]={};ride07[who].of=nullptr;weight07[who]=1;lastUp07[who]=worldUp(a.orient());s.inside=s.support=1;
 s.local={0,deckY,safe};s.yaw=teleport&&host.inside?(safe>host.local.z?0:3.14159265f):who?0:3.14159265f;
 if(a.model==7&&!upper)s.yaw=3.14159265f;
 if(rose){
  s.yaw=0;
  // Turn about the middle of the body, keeping it inside the cockpit.
  V up=lastUp07[who];
  if(up.y<.97f){
   float half=fore[a.model].tall*.5f;
   s.local+=(V{0,1,0}-up)*half;
   s.support=0;
  }
 }
 s.lastVelocity=a.v;
 if(a.pilot==who+1){
  a.pilot=0;a.pitchStick=a.bankStick=a.rudder=a.thrust=0;a.braking=0;
  if(!a.crashed&&!a.grounded)a.pitchRate=a.rollRate=a.yawRate=0;
 }
 auto& out=who?guest:user;
 out.eye=a.p+a.orient().rotate(localEyes(s));out.v=out.vy=0;
 if(!who){
  notice(rose?"Cockpit    /    V or Triangle   Take the controls again":a.model==7?"Stairs ahead    /    Upper aisle beside the stair rail":"Cabin    /    R1 kit    R2 use    Cockpit to pilot");
 }
 return true;
}
V leaveSeat(int who){
 auto& a=currentAir();auto& s=currentAir().walkers[who==1?1:0];
 if(!s.inside)return s.exit;
 InPiece in(a,pieceOf(a,who));
 auto q=a.orient();auto cam=cabinCamera(who==1?1:0);
 s.exit=cam.eye;s.exitVelocity=a.v+q.rotate(s.v)+cross(a.omega,q.rotate(s.local));
 s.inside=s.jump=s.cut=0;
 // Same feet in the world as in the cabin. The view eases up to match.
 float rise=1.68f-cabin[a.model].eyes*stature(s);s.exit.y+=rise;standing07[who==1?1:0]={};
 auto& out=who?guest:user;
 out={s.exit,atan2f(cam.dir.x,-cam.dir.z),atan2f(cam.dir.y,__builtin_sqrtf(cam.dir.x*cam.dir.x+cam.dir.z*cam.dir.z)),0,s.exitVelocity.y,1,false};
 fallMotion06[who]={s.exitVelocity.x,0,s.exitVelocity.z};lastFallEye06[who]=out.eye;walkEase06[who]=-rise;
 if(a.pilot==who+1)a.pilot=0;
 return s.exit;
}
bool pilot(int who){
 auto& a=currentAir();if(!a.exists||U(who)>1)return false;
 if(a.walkers[who].inside&&pieceOf(a,who)){notice("The cockpit went the other way");return false;}
 if(a.pilot&&a.pilot!=who+1&&!enter(a.pilot-1))return false;
 currentAir().walkers[who]={};a.pilot=who+1;
 a.viewYaw=a.viewPitch=a.pitchStick=a.bankStick=a.rudder=a.thrust=0;a.braking=0;
 auto& out=who?guest:user;
 out={a.p,a.yaw,a.pitch,0,0,0,a.grounded!=0};
 notice(who?"Player 2    /    Flight deck":"Player 1    /    Flight deck");
 return true;
}
bool takeControls(int who){
 auto& a=currentAir();auto& s=a.walkers[who];auto& f=fore[a.model];
 if(s.outside||(f.n&&(s.local.z>frameEnd(a.model)||!inFore(a.model,s.local)))){
  notice("Return to the cockpit to take control");
  return false;
 }
 return pilot(who);
}
void guestControls(float dt){
 auto& a=currentAir();if(a.pilot!=2||replay||pause||help)return;
 if(tap(32768)&&single[a.model]&&!a.crashed&&!a.grounded&&!(pad.buttons&32)){weapons(a,1,false,true);return;}
 if(pressed['M']||tap(32768)){enter(1);return;}
 if((pressed['O']||(exitPad06()&&!(pad.buttons&8192)))&&!a.grounded&&!a.crashed){enter(1);return;}
 if(pressed['O']||exitPad06()){
  a.pilot=0;a.pitchStick=a.bankStick=a.rudder=a.thrust=0;
  guest={a.p+a.orient().x*(fleet[a.model].spec.radius+1.3f),a.yaw,-.2f,0,a.v.y,1,false};
  return;
 }
 if(pressed['N']||viewPad()){a.cockpit=!a.cockpit;a.viewYaw=a.viewPitch=0;}
 manualLook06(a,dt*(axisPad(pad.rx)*2.68f+(a.crashed?1.9f*(keys[39]-keys[37]):0.f)),
  dt*(axisPad(pad.ry)*2.68f*(invertLook?-1.f:1.f)+(a.crashed?1.65f*(keys[38]-keys[40]):0.f)));
 if(a.crashed)return;
 if((pressed['U']||gearPad())&&!a.grounded&&!a.gearLost){a.gearDown=!a.gearDown;a.assist=0;}
 
 a.bankStick=clamp(keys['L']-keys['J']+axisPad(pad.lx),-1,1);
 a.pitchStick=clamp(keys[40]-keys[38]-axisPad(pad.ly),-1,1);
 a.rudder=clamp(keys[39]-keys[37]+!!(pad.buttons&512)-!!(pad.buttons&256),-1,1);
 a.thrust=clamp(keys['I']-keys['K']+(int(pad.rt)-int(pad.lt))/255.f,-1,1);
 a.braking=keys['K']||!!(pad.buttons&(single[a.model]&&!a.grounded?1:4096|1));
 if(single[a.model])weapons(a,1,pad.buttons&4096,false);
 if(a.braking||ab(a.pitchStick)+ab(a.bankStick)+ab(a.rudder)+ab(a.thrust)>.07f)a.assist=0;
}
void walk(int who,float f,float side,float dx,float dy){
 if(U(who)>1||!currentAir().walkers[who].inside||pause||help||replay)return;
 auto& s=currentAir().walkers[who];
 s.fwd=clamp(f,-1,1);s.side=clamp(side,-1,1);
 s.yaw+=dx;s.pitch=clamp(s.pitch+dy,-1.52f,1.52f);
 s.jump|=!!(pressed[who?'U':32]||tap(4096));
 if((who?pressed['N']:(hitClick||bigClick||pressed['X']))||kitPress06(who)){s.cut=1;kitMotion06(who);}
 s.fast=keys[16]||!!(pad.buttons&64);
 walkMotion06(who,f,side,s.fast,sampleDt06);
}
// Opening volumes use the same airframe-space boxes as impact tears, so
// the cut affects the actual skin, fittings, its shadow and the walkable deck.
#include "cabinKit06.inc"
#include "cabin_air.inc"
#include "seat_loads.inc"
#include "cabin_upright.inc"
// Between two rows of seats a person can leave the aisle and walk to the
// window. The seats stop them, until one has been blown or knocked out.
static bool seatInWay(const State& a,V p,float r=.15f){
 for(U j=0;j<chairs[a.model].n;j++){
  V c=centreOfSeat[a.model][j],e=extentOfSeat[a.model][j];
  if(ab(p.x-c.x)<e.x+r-.06f&&ab(p.z-c.z)<e.z+r-.04f&&p.y>c.y-e.y-.6f&&p.y<c.y+e.y*.6f&&CabinKit06::mounted(a,j))return true;
 }
 return false;
}
static bool inRows(const State& a,V p){
 if(chairs[a.model].n<20)return false; // club seats face each other across a table
 for(U j=0;j<chairs[a.model].n;j++){
  V c=centreOfSeat[a.model][j],e=extentOfSeat[a.model][j];
  if(c.x*p.x>0&&ab(p.z-c.z)<e.z+.47f&&ab(p.x)<ab(c.x)+e.x+.03f&&p.y>c.y-e.y-.6f&&p.y<c.y+e.y)return true;
 }
 return false;
}
static void moveSeat(int who,float dt){
 auto& s=currentAir().walkers[who];if(!s.inside)return;
 auto& a=currentAir();auto& skin=deck[a.model];
 if(s.cut){cutFromSeat(s);s.cut=0;}
 auto q=a.orient();
 feelStance(a,s,who,dt);
 const auto facing=headOf(a,s,0);V wish=limit(facing.x*s.side-facing.z*s.fwd,1)*Gait::pace(who,s.fast!=0);
 V up=stanceUp(a,who);auto& gait=Gait::body[who];gait.down=Gait::wants(who);gait.fresh=false;gait.slide=0;
 Gait::feel(who,dt,s.support?__builtin_sqrtf(s.v.x*s.v.x+s.v.z*s.v.z):0,s.side,s.support!=0);
 if(!s.outside&&(up.y<.97f||pieceNow||(a.snapped&&a.crashed&&(len(a.v)>2.5f||hands[who].on))||inFore(a.model,s.local))){moveTilted(who,wish,dt);return;}
 standing07[who]={};lastUp07[who]=up;
 {V flat=q.inverse(wish);flat.y=0;float size=len(flat);wish=size>.001f?flat*(len(wish)/size):V{};}
 // Stay in the moving frame, including during throttle changes, trim
 // and jumps. Only a wreck can impart an inertial shock to the rider.
 V g=up*(-gravity06*weight07[who]);
 if(a.crashed)g-=q.inverse(limit((a.v-s.lastVelocity)/dt,23.f));
 s.lastVelocity=a.v;
 bool grounded=s.support!=0;
 float grip=clamp((q.y.y-.55f)*3.35f,0,1);
 if(grounded&&!a.crashed){g.x*=1-grip;g.z*=1-grip;}
 float traction=grounded?grip:.16f;
 // The air going out takes people with it. Feet hold against so much of it, lower down against more.
 const V blow=s.outside?V{}:airPull(a,s.local+up*.9f)*(1-.45f*gait.low);const float gale=len(blow);
 if(gale>.5f){const float hold=grounded?mx(0,1-5.5f/gale):1.f;g+=blow*hold;traction*=clamp(1.15f-gale/16,.05f,1);}
 s.v.x=approach(s.v.x,wish.x,dt*18*traction);
 s.v.z=approach(s.v.z,wish.z,dt*18*traction);
 s.v+=g*dt;
 if(grounded){sill07[who]=s.local.y;sillAge07[who]=0;}else sillAge07[who]+=dt;
 bool jump=s.jump&&(grounded||(sillAge07[who]<.1f&&s.v.y<=0));if(!jump&&sillAge07[who]>.1f)s.jump=0;if(jump)s.jump=0;
 V p=s.local+s.v*dt;float oldY=s.local.y,stepY=sillAge07[who]<.4f&&s.v.y<=0?mx(oldY,sill07[who]):oldY;
 // The aft stair is a continuous walking surface over the visible treads.
 // The upper walkway beside it is separated by the rail.
 bool jumbo=a.model==7;
 if(jumbo&&!s.outside){
  // Keep upper-deck walkers at the rail above the lower stair landing.
  if(oldY>.12f&&s.local.z<stairsFrom&&p.z>=stairsFrom&&p.x<.9f*grown){p.z=stairsFrom-.001f;s.v.z=0;}
  if(p.z>=stairsFrom&&p.z<=stairsTo){
   if(s.local.x>stairsSide&&oldY>.12f)p.x=mx(stairsSide+.3f,p.x);
   else p.x=mn(stairsSide-.22f,p.x);
  }
  if(oldY>.12f&&s.local.x>.55f*grown&&s.local.z>=laneFrom-.01f&&s.local.z<=laneTo+.01f&&
     (p.z<laneFrom||p.z>laneTo)&&p.x>.55f*grown&&p.x<=1.72f*grown)
   p.z=clamp(p.z,laneFrom,laneTo);
 }
 Cabin c=cabinAt07(a.model,p);
 if(jumbo&&oldY>=.28f&&!stair07(p)&&p.y>=.1f)c.floor=upDeck;
 float end=a.snapped?mn(a.seam,cabinEnd[a.model]):cabinEnd[a.model],radius=fleet[a.model].spec.radius,above=c.floor+c.ceiling;
 float width=clamp(.188f*c.eyes,.2f,.32f),height=mn(c.ceiling-.04f,c.eyes*1.12f);
 // Sample the same rounded holes as the visible shell. Several overlapping
 // hits can clear a path. Leave room for a small sill below the knees.
 auto clear=[&](V lo,V hi,int axis){
  if(!a.tears)return false;
  // Ragged corners of joined cuts give way to a shoulder. A strip does not.
  int solid=0;
  for(int i=0;i<=8;i++)for(int j=0;j<=4;j++){
   float t=i*.125f,u=j*.25f;
   if(axis!=1&&(i==0||i==8))u=.5f+(u-.5f)*.58f;
   V p={lo.x+(hi.x-lo.x)*u,lo.y+(hi.y-lo.y)*t,lo.z+(hi.z-lo.z)*(axis==1?t:u)};
   if(!emptySkin(p)&&(axis==1||++solid>4))return false;
  }
  return true;
 };
 auto passage=[&](V foot){
  if(foot.y<.12f+cabin[a.model].floor+1&&inDoorway(a,foot,.1f))return true;
  float x=foot.x<0?-c.half:c.half;
  return clear({x,c.floor+.16f,foot.z-width},{x,c.floor+height,foot.z+width},0);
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
  if(a.snapped&&z==a.seam)return true;
  return clear({p.x-width,c.floor+.16f,z},{p.x+width,c.floor+height,z},2);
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
   // The usual jump, with a hand up where a hole or a wing leads higher.
   bool reach=s.outside||hatch(above)||(ab(p.x)>c.aisle&&passage(p));
   float leap=reach?__builtin_sqrtf(2*gravity06*mx(2.1f,2.f*radius+.33f)):jumpSpeed06;
   s.v=V{s.v.x,0,s.v.z}+up*leap;s.support=0;sillAge07[who]=9;stepY=oldY;
   p=s.local+s.v*dt;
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
  // Off the aisle: in among the rows, past whatever seats are still there.
  auto clearSpot=[&](V q){return ab(q.x)<=c.aisle||(!seatInWay(a,q)&&(passage(q)||(ab(q.x)<c.half-.27f&&inRows(a,q))));};
  bool rows=false;
  if(ab(p.x)>c.aisle&&(chairs[a.model].n>=20)){
   if(clearSpot(p))rows=true;
   else if(clearSpot({p.x,p.y,s.local.z})){p.z=s.local.z;s.v.z=0;rows=true;}
   else if(clearSpot({s.local.x,p.y,p.z})){p.x=s.local.x;s.v.x=0;rows=true;}
   else if(clearSpot(s.local)){p.x=s.local.x;p.z=s.local.z;s.v.x=s.v.z=0;rows=true;}
   side=ab(p.x)>c.aisle&&passage(p);
  }
  float limitX=side?radius+.45f:rows?mx(c.aisle,ab(p.x)):c.aisle;
  float right=jumbo&&c.floor>.3f&&p.z>=laneFrom-.01f&&p.z<=laneTo+.01f&&!side?1.70f*grown:limitX;
  // Off the seats and back into the aisle at a walk, not in one step.
  if(ab(p.x)>limitX&&p.x<0||p.x>right){float in=mx(0,ab(s.local.x)-(p.x<0?limitX:right)-3.4f*dt);p.x=clamp(p.x,-limitX-in,right+in);s.v.x=0;}
  if(p.z<c.z0+.1f&&!endDoor(c.z0)){p.z=c.z0+.1f;s.v.z=0;}
  if(p.z>end-.1f&&!endDoor(end)){p.z=end-.1f;s.v.z=0;}
  bool through=jumbo&&above<.35f*grown&&hatch(upDeck);
  if(through)above=topDeck;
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
 if(inDeck&&!s.outside&&oldY>=c.floor-(stepsDown(a)&&inDoorway(a,p,-.04f)?.4f:.12f)&&!hatch(c.floor))support=c.floor;
 // Keep the wing root reachable when a side cut also clips the
 // last strip of cabin floor.
 if(!s.outside&&inDeck&&support<-999&&ab(p.x)>c.aisle&&passage(p)&&wingHere(p)){
  float wing=skin.sample(p,false);
  if(wing<=stepY+.48f)support=wing;
 }
 // A blast by the wing takes the floor panels and leaves the beams under them.
 if(!s.outside&&inDeck&&support<-999&&ab(p.x)>c.aisle*.5f&&oldY>=c.floor-.12f){
  V root={(p.x<0?-1.f:1.f)*(c.half+.35f),c.floor,p.z};const float wing=wingHere(root)?skin.sample(root,false):-1000.f;
  if(wing>c.floor-.9f&&wing<c.floor+1.3f)support=c.floor;
 }
 if(jumbo&&inDeck&&!s.outside&&support<-999&&oldY>=lowDeck-.12f&&!hatch(lowDeck))support=lowDeck;
 // The top step, where the hull curves in below the floor.
 if(!s.outside&&support<-999&&stepsAt(a,p)>-999&&oldY>=stepsAt(a,p)-.45f)support=stepsAt(a,p);
 if(s.outside){
  float wing=skin.sample(p,false),roof=skin.sample(p,true);
  // Step over a low wing root while passing the threshold. High-mounted
  // wings require a jump. Never stand on a missing panel or a cut roof.
  float step=stepY>oldY||(unboarding&&grounded)?.74f:.48f;
  if(wingHere(p)&&wing<=stepY+step)support=wing;
  if(roofHere({p.x,roof,p.z})&&roof<=oldY+.35f)support=mx(support,roof);
  const float tread=stepsAt(a,p);if(tread>-999&&oldY<=tread+.5f&&oldY>=tread-.45f){support=tread;if(doorway[a.model].kind==2&&!staired(a))s.v.x=mn(s.v.x,-3.4f);}
 }
 s.support=0;
 const bool treads=stepsAt(a,p)>-999&&support==stepsAt(a,p);
 if(p.y<=support+(treads?.32f:boarding&&grounded?.79f:jumbo&&grounded?.085f:.035f)&&s.v.y<=.01f&&q.y.y>.055f){
  p.y=support;s.v.y=0;s.support=1;
  if(ab(p.x)>c.half||support>above-.15f)s.outside=1;
 }
 s.local=p;
 // The foot of the steps: the feet are on the ground, so carry on walking there.
 if(treads&&s.support&&a.grounded&&-p.x-doorway[a.model].edge>doorway[a.model].run*.985f&&s.v.x<=0){
  leaveSeat(who);auto& player=who?guest:user;float ground=bed(player.eye,3.f);
  if(ab(ground-(player.eye.y-1.68f))<.9f){player.eye.y=ground+1.692f;lastFallEye06[who]=s.exit=player.eye;player.grounded=true;player.vy=0;}
  return;
 }
 // Release an unsupported walker to world gravity as soon as they clear
 // the wreck. Waiting for the belly can put feet below the street.
 if(a.crashed&&support<-999&&(s.outside||p.y<c.floor-.14f)){
  V eye=a.p+q.rotate(localEyes(s));
  float ground=bed(eye,3.f);
  if(s.outside||ground>=eye.y-c.eyes-.2f||p.y<-radius){
   leaveSeat(who);
   auto& player=who?guest:user;
   if(ground>eye.y-1.69f){
    player.eye.y=ground+1.692f;
    lastFallEye06[who]=s.exit=player.eye;
   }
   return;
  }
 }
 if(!(treads&&s.support)&&(s.outside&&(q.y.y<.34f||p.y<-radius-.42f||ab(p.x)>span(a.model)*.5f+.35f))||
     (p.y<-radius-.6f&&!(treads&&s.support))||p.y>radius+5.f||ab(p.z)>length(a.model)*.52f){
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
 for(int i=0;i<2;i++)if(currentAir().walkers[i].inside){auto& a=currentAir();takeSides(a,i);InPiece in(a,pieceOf(a,i));moveSeat(i,dt);}
}
