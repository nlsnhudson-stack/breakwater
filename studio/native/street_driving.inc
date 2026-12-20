// Resolve impacts in the plane of the road. The collision normal is the
// inward sweep direction, so a parallel scrape only sheds a small amount
// of tangential speed. All geometry changes go through the edit journal.
namespace Road {
static float mass(U mesh){
 if(Cars06::mersey(mesh))return Coach::Street::merseyTune(mesh).mass;
 return mesh==1?6.7f:mesh==3?2.1f:mesh==8?1.68f:mesh==2?1.16f:mesh==11?.72f:mesh==7?.88f:1.04f;
}
static V sideOf(V f){return {-f.z,0,f.x};}
// A parked actor has no route or dwell clock. Keep longitudinal, lateral
// and spin velocities in its existing snapshot, including during a save.
static V parkedVelocity(const Actors::State& a){return a.dir*a.speed+sideOf(a.dir)*a.cruise;}
static void giveVelocity(Actors::State& a,V v){
 a.speed=dot(a.dir,v);a.cruise=dot(sideOf(a.dir),v);
}
static bool coastFits(int id,V p,V f){
 using namespace Actors;
 auto& t=Coach::Street::plan(seeds[id].kind);
 auto& old=states[id];
 U missing=dents[id].missing;
 HullSweep scan(parkedPose(old.p,old.dir,t.kind,missing),parkedPose(p,f,t.kind,missing),t.kind,missing);
 scan.fixed(p.y+.19f,nullptr);
 Phys::Basis r=scan.to.b;
 V h={t.l,(t.roof-.19f)*.5f,t.w},c=p+V{0,.19f+h.y,0},ext=r.extent(h);
 if(scan.best.zone>=0||Terrain::overlap(c,ext)||Flight::wreckOverlap(c,ext))return false;
 for(int j=nRoad;j<nRoad+streetCars;j++){
  if(j==id||states[j].hidden)continue;
  auto& a=states[j];U k=seeds[j].kind,lost=dents[j].missing;
  scan.other(parkedPose(a.p,a.dir,k,lost),k,lost,j);
  if(scan.best.zone>=0)return false;
 }
 if(user.mode==2){
  scan.other(drivePose(user.eye-V{0,1.12f,0},user.yaw),spec(motorChoice).mesh,wheelState.panel.missing,id);
 }
 return scan.best.zone<0;
}
static void bump(Actors::State& a,V v,float yaw){
 if(merseyMode)a.committed=false;
 giveVelocity(a,v);a.dwell=clamp(a.dwell+yaw,-1.48f,1.48f);
 a.moving=true;a.brake=true;
}
static void setMotion(V v){
 V f=forward(user.yaw);
 user.v=dot(f,v);wheelState.tyres.lateral=dot(sideOf(f),v);
}
static void transfer(V velocity,V after,V arm){
 auto basis=axes(user.yaw);auto& t=wheelState.tyres;
 V change=basis.back(after-velocity),r=basis.back(arm);float m=mass(spec(motorChoice).mesh)*(streetMode&&funCarMode?funMass:1.f);
 float lever=(r.x*change.z-r.z*change.x)/mx(1.6f,m*1.2f);
 t.rate=clamp(t.rate+clamp(.058f*lever,-.58f,.58f),-2.52f,2.52f);
 t.pitchRate=clamp(t.pitchRate+.125f*change.x,-2.1f,2.1f);
 t.leanRate=clamp(t.leanRate+.11f*change.z,-1.87f,1.87f);
 t.heaveRate=clamp(t.heaveRate-.032f*len(change),-.78f,.78f);
}
}
#include "mersey_cars_routes.inc"
static void streetSlideCars(float dt){
 if(merseyMode)HavenTraffic::step(dt);
 using namespace Road;
 for(int i=Actors::nRoad;i<Actors::nRoad+Actors::streetCars;i++){
  auto& a=Actors::states[i];
  if(a.hidden||!a.parked||(merseyMode&&a.committed)||(!a.speed&&!a.cruise&&!a.dwell))continue;
  V v=parkedVelocity(a);float speed=len(v),spin=a.dwell;
  int n=1+int((speed+ab(spin)*5.3f)*dt/.12f);
  for(int j=0;j<n;j++){
   V p=a.p+v*(dt/n),f=norm(a.dir+sideOf(a.dir)*(spin*dt/n));
   if(!coastFits(i,p,f)){
    spin=0;f=a.dir;
    if(!coastFits(i,p,f)){v={};break;}
   }
   a.stride+=dot(p-a.p,f);a.p=p;a.dir=f;
  }
  float drag=4.9f+2.3f*ab(a.cruise)/mx(.3f,speed);
  giveVelocity(a,v*mx(0,1-drag*dt/mx(.01f,speed)));
  a.dwell=approach(spin,0,2.55f*dt);a.moving=ab(a.speed)+ab(a.cruise)>.001f;
  Actors::dents[i].check=true;
 }
}
// dx is one substep of at most 16 cm. Re-test the opening after fracture
// before committing any translation. A blocked tangent remains blocked.
static bool streetDriveStep(V& dx,float dt){
 using namespace Road;
 if(len(dx)<.000001f){
  // A falling lintel can strike an idle car. Don't record a contact when
  // the pile is simply resting alongside it.
  V foot=user.eye-V{0,1.12f,0};
  if(Phys::moving&&streetNearRubble(foot,user.yaw)){
   V still{};motorAdvance(foot,still,dt);
  }
  return false;
 }
 const auto& specNow=spec(motorChoice);
 // Only the player's occupied vehicle gains inertia. A parked car still
 // has its own normal mass, even if the player drove it a moment ago.
 float weight=mass(specNow.mesh)*(funCarMode?funMass:1.f);
 bool pulling=drivePower>.12f&&user.grounded&&!wheelState.panel.disabled;
 for(int iteration=0;iteration<5;iteration++){
  V foot=user.eye+dx-V{0,1.12f,0};
  int result=motorAdvance(foot,dx,dt);
  if(result>=0){if(result)user.eye+=dx;return result!=0;}
  Contact h=sweep;HullHit strike=streetHit;
  if(user.grounded&&h.car<0&&!strike.overhead){
   float y=footing(foot+V{0,.22f,0},.66f),lift=y-foot.y+.016f;
   if(lift>.012f&&lift<=.229f&&!motorSideContact(foot+V{0,lift,0},user.yaw)){
    user.eye+=dx+V{0,lift,0};return true;
   }
  }
  V velocity=dx/dt,dir=norm(velocity);
  V n=h.toward;
  n.y=0;if(len(n)>.001f)n=norm(n);
  if(len(n)<.4f||dot(n,dir)<.001f)n=dir;
  float deflect=0;
  if(h.car>=0){
   auto& a=Actors::states[h.car];auto& t=Coach::Street::plan(specNow.mesh);
   auto side=sideOf(a.dir);auto r=axes(user.yaw);
   float shift=dot(a.p-user.eye,side);
   float overlap=Actors::halfWidth(Actors::seeds[h.car].kind)+ab(dot(r.x,side))*t.l+
                 ab(dot(r.z,side))*t.w-ab(shift);
   // A clipped corner, not a head-on hit. Move out along the nearer
   // flank over several substeps, checking clearance at each advance.
   // A real contact may be outside either nominal width. The clipped
   // grille, mirror or tyre shoulder must keep sliding alongside the
   // other flank even as the main door skins separate.
   if(overlap<.55f&&ab(dot(dir,side))<.38f){
    n=side*(shift<0?-1.f:1.f);
    deflect=mn(mx(.025f,overlap+.006f),mn(len(dx),dt*5.4f));
   }
  }
  float impact=mx(0,dot(velocity,n));
  V slide=velocity-n*impact;
  float tangential=len(slide),approachSpeed=impact;
  // A low lintel can strip a roof without chewing a hole through the
  // bridge. Pay for each shear, then repeat the same sweep on the newly
  // exposed structure. A trapped seat or surviving pillar can still stop it.
  if(strike.overhead&&h.car<0&&impact>10.f&&!replay&&numEdits<8189&&iteration<4){
   float chip=scoreLintel(strike,velocity,impact,weight);
   hitHull(strike,impact*(user.v<0?-1.f:1.f));
   float cost=(.74f+.037f*impact+chip)/__builtin_sqrtf(weight);
   V next=velocity-n*mn(impact,cost);
   Audio::streetCarImpact(h.point,impact,tangential,4u,weight);
   transfer(velocity,next,h.point-user.eye);
   setMotion(next);dx=next*dt;
   continue;
  }
  bool edit=!iteration&&!replay&&numEdits<8189;
  V after=slide;
  bool moved=false;
  float damage=impact;
  if(h.car>=0){
   auto& a=Actors::states[h.car];auto k=Actors::seeds[h.car].kind;
   V v=parkedVelocity(a);float other=mass(k),toward=dot(v,n);
   approachSpeed=mx(0,impact-toward);
   // A powered bumper keeps transferring force from rest. Subtract
   // rolling drag in streetSlideCars once, not again at every contact.
   float push=approachSpeed>3.6f?(approachSpeed-1.65f)*weight/(weight+other):0;
   if(pulling&&a.parked&&!funCarMode)
    push=mx(push,approachSpeed*weight/(weight+other));
   if(funCarMode&&(pulling||approachSpeed>3.6f))
    push=mx(0,approachSpeed-(pulling?0:.46f))*weight/(weight+other);
   // Sliding paint contact leaves a crease on both cars, without
   // delivering the full tangent as a head-on impact to either nose.
   float scrape=approachSpeed>1.95f?mn(tangential*.163f,3.1f):0;
   float severity=approachSpeed+scrape;
   if(edit&&severity>5.1f){
    V local=Actors::localHit(h.car,h.point);
    execute({simTick,-100-h.car,local,dir,clamp((funCarMode?.18f:.14f)*severity,.6f,10.f),0,2},true);
   }
   if(push>0&&edit){
    V arm=h.point-a.p;
    float spin=arm.x*n.z-arm.z*n.x;
    bump(a,v+n*push,spin*push*.081f);
   }
   float shared=clamp(toward+(edit?push:0),0,impact);
   moved=shared>.09f;
   after=slide+n*(shared*(funCarMode?.975f:.89f));
   damage=severity*clamp(.92f+.21f*(other-weight),.76f,1.23f);
  }else if(!strike.overhead&&!replay&&numEdits<8189&&h.row>=0&&!Phys::Patch::immune(h.row)){
   U mat=h.flags&255;
   bool post=h.flags&256,fixture=h.flags&1024,glass=mat==5,light=fixture||glass||mat==6||mat==7||mat==8;
   float haul=clamp(__builtin_sqrtf(weight),1,2.4f);
   float threshold=(post?14.f:glass?2.5f:light?4.1f:7.8f)/__builtin_sqrtf(haul);
   if(funCarMode)threshold*=.72f;
   if(impact>threshold){
    float radius=clamp(.57f+impact*.085f*haul,.68f,fixture?1.98f:2.34f+(haul-1)*.85f);
    if(iteration)radius=mn(radius,1.07f+.57f*(haul-1));
    if(post)radius=mn(radius,.54f+.014f*impact);
    if(funCarMode)radius=mn(3.75f,radius*(post?1.43f:1.12f));
    int hits=execute({simTick,0,h.point,velocity,radius,.66f,5},true);
    auto loss=Phys::lastDamage;
    if(hits&&loss.rows){
     float resistance=Phys::hardnessForFlags(h.flags);
     float spent=(.65f+1.13f*resistance+loss.work*.58f+loss.posts*1.59f)/__builtin_sqrtf(weight);
     if(funCarMode)spent*=.64f;
     spent=mn(impact,mx(spent,impact*(light?.058f:.12f)*(funCarMode?.55f:1.f)));
     float left=impact-spent;
     if(post)left*=funCarMode?.84f:.49f;
     if(left>.53f)after+=n*left;
     damage=mn(impact,impact*(light?.28f:.63f)+spent*1.27f);
    }
   }
  }
  float friction=mn(tangential,approachSpeed*.21f);
  if(tangential>.01f)after-=slide*(friction/tangential);
  if(edit&&(approachSpeed>.62f||tangential>2.6f))
   Audio::streetCarImpact(h.point,approachSpeed,tangential,h.flags,weight);
  if(edit&&approachSpeed>1.95f){
   // A crawling roof contact leaves a crease. The overhead cutting
   // operation is reserved for the faster shearing branch above.
   if(strike.overhead){strike.overhead=false;damage=mn(5.f,damage);}
   if(damage>4.6f)hitHull(strike,damage*(user.v<0?-1.f:1.f));
   transfer(velocity,after,h.point-user.eye);
  }
  setMotion(after);dx=after*dt;
  if(len(after)<.09f){setMotion({});return false;}
  if(deflect>0){
   // Let the caught corner turn the chassis parallel to the flank.
   // Fit as much of the tangential step as the actual clearance allows,
   // so brushing a corner cannot replace all forward travel with a jolt.
   V base=user.eye-V{0,1.12f,0};
   V f=forward(user.yaw);
   float yaw=user.yaw-clamp(dot(f,n)*dot(sideOf(f),n),-3.75f*dt,3.75f*dt);
   if(!motorSideContact(base,yaw)){
    user.yaw=yaw;setMotion(after);
   }
   V tangent=dx-n*dot(dx,n);
   float room=len(tangent);
   if(room>.0001f){
    float bend=mn(deflect,room*.24f);
    V aside=-n*bend;
    tangent=tangent*(__builtin_sqrtf(mx(0,room*room-bend*bend))/room);
    if(!motorSideContact(base+aside,user.yaw)){
     float lo=0,hi=1;
     if(!motorSideContact(base+aside+tangent,user.yaw))lo=1;
     else for(int pass=0;pass<6;pass++){
      float test=(lo+hi)*.5f;
      if(motorSideContact(base+aside+tangent*test,user.yaw))hi=test;else lo=test;
     }
     user.eye+=aside+tangent*lo;return true;
    }
   }
  }
  if(moved)return false; // The pushed car advances once per fixed tick.
  if(iteration&&len(velocity-after)<.0001f)break;
 }
 return false;
}
