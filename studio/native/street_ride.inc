// Integrate the sprung body after the horizontal sweep. The collision datum
// follows the axle contacts. Render heave and wheel compression are relative
// to that datum. All dynamic state already travels in the drive snapshot.
static void streetRide(float dt,V prior){
 using namespace Road;
 auto& state=wheelState;auto& a=state.tyres;const Type& t=spec(motorChoice);
 V p=user.eye-V{0,1.132f,0},f=forward(user.yaw),r={-f.z,0,f.x};
 HullPose before=drivePose(p+V{0,.012f,0},user.yaw);
 int row[4]={};V h={};
 for(int i=0;i<4;i++){
  V arm=f*(i<2?t.front:-t.rear)+r*(i&1?t.track:-t.track);
  a.foot[i]=p+arm;a.height[i]=-1000;h=Phys::most(h,Phys::mag(arm));
 }
 float belly;
 const bool centreSupported=mapMode&&Phys::Mound::count&&bankHeight(p,climbHeight(t),belly)&&belly>p.y-.12f;
 const bool heap=surface(a,t,p,f,r,h,row)||centreSupported;
 int contacts=0;float sum=0,support[4],top=-1000;
 float travel=clamp(Coach::Street::plan(t.mesh).radius*.65f,.202f,.285f);
 for(int i=0;i<4;i++){
  float y=a.height[i];
  bool lost=Cars06::wheelMask(t.mesh,state.panel.missing)&(1u<<(20+i));
  if(lost)y-=mn(.302f,travel*1.19f);
  if(y>p.y-.33f){++contacts;top=mx(top,y);}
  support[i]=clamp(y-p.y,-travel*(lost?1.28f:1.f),climbHeight(t));
  sum+=support[i];
 }
 float change=sum*.25f,ground=p.y;
 const Ride::Feel feel=mapMode?Ride::feel(t):Ride::Feel{};
 float grade=0,crossSlope=0;
 if(heap&&user.grounded&&(contacts||centreSupported)){
  // Fit the bank through both axles. Do not balance the whole car on
  // its highest tyre. Let the belly bridge hollows and clear the crest.
  float y[4];for(int i=0;i<4;i++)y[i]=mx(a.height[i],p.y-3.f);
  grade=clamp(.5f*(y[0]+y[1]-y[2]-y[3])/(t.front+t.rear),-.52f,.52f);
  crossSlope=clamp(.25f*(y[1]+y[3]-y[0]-y[2])/t.track,-.16f,.16f);
  float floor=p.y-3.f,mid;
  for(int i=0;i<4;i++)floor=mx(floor,y[i]-grade*(i<2?t.front:-t.rear)-crossSlope*(i&1?t.track:-t.track)-travel*.7f);
  for(int j=-4;j<=4;j++){
   const float along=j*.25f*(j<0?t.rear:t.front);
   if(bankHeight(p+f*along,climbHeight(t),mid))floor=mx(floor,mid-grade*along);
  }
  ground=p.y+clamp(floor-p.y,-dt*6.2f,dt*7.f);
  Ride::impact=Ride::climb=user.vy=0;
 }else if(mapMode)ground=Ride::step(dt,p.y,a.height,support,travel,contacts,a,state.pitch);
 else if(contacts>=2&&user.vy<=.1f){
  // A tyre supports the chassis at a corner even while the opposite wheel
  // is hanging free. Keep the underside clear on a cross-axle crest.
  float rise=mx(change,top-p.y-travel*.94f);
  ground+=clamp(rise,-dt*3.4f,dt*4.65f);
  user.vy=0;user.grounded=true;
 }else{
  user.vy=mx(-42.f,user.vy-15.5f*dt);ground+=user.vy*dt;
  float stop=-3.85f;
  for(int i=0;i<4;i++)stop=mx(stop,a.height[i]-.19f);
  if(ground<=stop){ground=stop;user.vy=0;user.grounded=true;}else user.grounded=false;
 }
 float base=t.front+t.rear;
 float bank=(support[1]+support[3]-support[0]-support[2])*.25f/t.track;
 float ramp=(support[0]+support[1]-support[2]-support[3])*.5f/base;
 float pitch=clamp(ramp,-.18f,.18f)+clamp(a.accel*t.height/base*.025f,-.065f,.065f);
 float lean=clamp(bank,-.145f,.145f)+clamp(a.transfer*.163f,-.091f,.091f);
 float spring=9.f+.76f*t.spring,drag=0,most=.22f;
 if(mapMode){
  spring=feel.spring;drag=feel.damp;most=mx(.22f,feel.leanCap+.03f);
  pitch=clamp(ramp,-.18f,.18f)+clamp(a.accel*t.height/base*feel.dive,-feel.diveCap,feel.diveCap);
  lean=clamp(bank,-.145f,.145f)+clamp(a.transfer*.163f*feel.lean,-feel.leanCap,feel.leanCap);
  if(heap&&user.grounded){pitch=grade;lean=crossSlope;most=.30f;spring=18.f;drag=1.6f;}
  // Nose up on the way up and down on the way down.
  if(!user.grounded){pitch=clamp(user.vy*.016f,-.12f,.13f);lean=a.lean;}
 }
 auto damp=[&](float x,float aim,float& velocity,float stiffness,float drag){
  velocity+=dt*((aim-x)*stiffness*stiffness-drag*stiffness*velocity);
  return x+velocity*dt;
 };
 const float pitchLimit=heap?.52f:.22f;
 state.pitch=clamp(damp(state.pitch,pitch,a.pitchRate,mapMode&&!user.grounded?4.f:spring,drag>0?drag:1.23f),-pitchLimit,pitchLimit);
 a.lean=clamp(damp(a.lean,lean,a.leanRate,spring,drag>0?feel.roll:1.26f),-most,most);
 if(mapMode){
  // The body floats on the wheels, rests on its stops and drops them in the air.
  float low=-.60f*travel,high=.72f*travel;
  if(user.grounded&&Ride::impact<=0)a.heave=p.y+a.heave-ground;
  a.heave=damp(a.heave,user.grounded?0:.5f*high,a.heaveRate,user.grounded?spring:7.f,user.grounded?drag:1.4f);
  if(a.heave<low){a.heave=low;a.heaveRate=mn(1.1f,-.34f*a.heaveRate);}
  if(a.heave>high){a.heave=high;a.heaveRate=mn(0,a.heaveRate);}
  if(Ride::impact>3.2f&&!replay){
   for(int i=0;i<4;i++)puff({a.foot[i]+V{0,.09f,0},clamp(.035f*Ride::impact,.12f,.4f),0xa8a49a,257});
   Audio::streetCarImpact(p,mn(7.f,.62f*Ride::impact),ab(user.v)*.2f,4u,mass(t.mesh));
  }
 }else if(user.grounded){
  float stretch=p.y+a.heave-ground;
  float sprung=damp(stretch,0,a.heaveRate,spring*1.16f,1.29f);
  a.heave=clamp(sprung,-.149f,.18f);
 }else{
  a.heave*=mx(0,1-10*dt);a.heaveRate=0;
 }
 // Check sprung movement separately. The wheel patches may lift just one
 // corner under an overhang, even when no horizontal step was requested.
 HullPose after=drivePose({p.x,ground+.012f,p.z},user.yaw);
 auto& plan=Coach::Street::plan(t.mesh);
 float rise=after.foot.y+after.heave-before.foot.y-before.heave+
            plan.l*ab(after.pitch-before.pitch)+plan.w*ab(after.lean-before.lean);
 if(rise>.00008f){
  for(int pass=0;pass<3;pass++){
   HullSweep scan(before,after,t.mesh,state.panel.missing,false,true);
   scan.fixed(p.y+climbHeight(t),nullptr);
   auto& hit=scan.best;
   if(hit.zone<0)break;
   V q=hit.local;
   float closing=(after.at(q,hit.zone).y-before.at(q,hit.zone).y)/dt;
   float blow=closing+.68f*ab(user.v);
   if(pass<2&&blow>10.f&&closing>.08f&&!replay&&numEdits<maxEdits()-3){
    float chip=scoreLintel(hit,f*user.v+V{0,closing,0},blow,mass(t.mesh));
    hitHull(hit,blow*(user.v<0?-1.f:1.f));
    Audio::streetCarImpact(hit.contact.point,closing,ab(user.v),4u,mass(t.mesh));
    user.v=approach(user.v,0,.67f+.028f*blow+chip);
    continue;
   }
   float k=mx(0,hit.fraction-.002f);
   ground=p.y+(ground-p.y)*k;
   a.heave=before.heave+(after.heave-before.heave)*k;
   state.pitch=before.pitch+(after.pitch-before.pitch)*k;
   a.lean=before.lean+(after.lean-before.lean)*k;
   a.heaveRate=mn(0,a.heaveRate);a.pitchRate*=k;a.leanRate*=k;
   user.vy=mn(0,user.vy);
   break;
  }
 }
 a.lastY=ground;a.sampled=true;
 int dragging=0;float speed=ab(user.v);
 for(int i=0;i<4;i++){
  float arm=i<2?t.front:-t.rear,side=i&1?t.track:-t.track;
  float offset=a.height[i]-ground-a.heave-arm*state.pitch-side*a.lean;
  a.offset[i]=clamp(offset,-travel,travel);
  if(!(Cars06::wheelMask(t.mesh,state.panel.missing)&(1u<<(20+i)))||!user.grounded||offset<travel*.46f)continue;
  // A snapped hub bears on its own contact patch. Spark direction follows
  // travel, so reversing off the obstruction sprays towards the grille.
  ++dragging;
  if(speed>2.4f&&!replay&&(simTick+3*i)%6==0){
   V contact={a.foot[i].x,a.height[i]+.045f,a.foot[i].z};
   V sparks=f*(-.49f*user.v)+r*(side*1.06f-a.lateral*.3f)+V{0,1.52f,0};
   puff({contact,clamp(.023f*speed,.115f,.48f),0xffbf5a,PuffVisualOnly|4u,sparks});
   Audio::streetCarImpact(contact,.74f,speed,4u,mass(t.mesh));
  }
 }
 if(dragging){
  float drag=dt*dragging*(.93f+.105f*speed);
  user.v=approach(user.v,0,drag);a.lateral=approach(a.lateral,0,drag*.56f);
  // Rolling friction is internal. Keep it out of the load-sensitive
  // gearing's estimate of external resistance on the following tick.
  state.previous=approach(state.previous,0,drag);
 }
 // Preserve deformable soil events. Only a contacting wheel can rut soil.
 if(user.grounded&&!replay&&a.grass&&ab(user.v)>6){
  V hit={p.x,ground,p.z};
  execute({simTick,-1,hit,prior,ab(user.v)},true);
 }
 // Paving and tarmac take cars all day. Only one that comes down from a good
 // five metres up cracks them.
 if(mapMode&&user.grounded&&!replay&&!a.grass&&Ride::impact>9.5f){
  const V hit={p.x,ground,p.z};
  execute({simTick,-1,hit,prior,Ride::impact*clamp(.8f+.14f*mass(t.mesh),.8f,2.f),0,1},true);
 }
 user.eye.y=ground+1.132f;
 if((state.panel.missing&(1u<<Coach::Street::Floor))&&state.panel.disabled){
  streetVehicleToggle();notice("Chassis lost");
 }
}
