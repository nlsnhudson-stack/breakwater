// Resolve impacts in the plane of the road. The collision normal is the
// inward sweep direction, so a parallel scrape only sheds a small amount
// of tangential speed. All geometry changes go through the edit journal.
namespace Road {
static float mass(U mesh){
 if(Cars06::mersey(mesh))return Coach::Street::merseyTune(mesh).mass;
 return mesh==1?6.7f:mesh==3?2.1f:mesh==8?1.68f:mesh==2?1.16f:mesh==11?.72f:mesh==7?.88f:1.04f;
}
static V sideOf(V f){return {-f.z,0,f.x};}
// On a Studio map a vehicle goes through what it hits. It pays for what it
// breaks with some of its speed, and while the engine pulls it keeps at least
// a crawl. Heavy vehicles crawl faster. Bell Street keeps its own handling.
// Fun Car Mode is built for this: it charges on at a good road speed.
static float crawl(float weight){const float v=clamp(2.4f+.62f*__builtin_sqrtf(weight),3.f,6.2f);return funCarMode?v*1.7f:v;}
// A parked actor has no route or dwell clock. Keep longitudinal, lateral
// and spin velocities in its existing snapshot, including during a save.
static V parkedVelocity(const Actors::State& a){return a.dir*a.speed+sideOf(a.dir)*a.cruise;}
static void giveVelocity(Actors::State& a,V v){
 a.speed=dot(a.dir,v);a.cruise=dot(sideOf(a.dir),v);
}
static bool coastFits(int id,V p,V f,bool cars=true){
 using namespace Actors;
 auto& t=Coach::Street::plan(seeds[id].kind);
 auto& old=states[id];
 U missing=dents[id].missing;
 HullSweep scan(parkedPose(old.p,old.dir,t.kind,missing),parkedPose(p,f,t.kind,missing),t.kind,missing);
 scan.fixed(p.y+.19f,nullptr);
 Phys::Basis r=scan.to.b;
 V h={t.l,(t.roof-.19f)*.5f,t.w},c=p+V{0,.19f+h.y,0},ext=r.extent(h);
 if(scan.best.zone>=0||Terrain::overlap(c,ext)||Flight::wreckOverlap(c,ext))return false;
 for(int j=nRoad;cars&&j<nRoad+streetCars;j++){
  if(j==id||states[j].hidden)continue;
  auto& a=states[j];U k=seeds[j].kind,lost=dents[j].missing;
  HullPose pose=parkedPose(a.p,a.dir,k,lost);if(mapMode&&Rail::lost(j))pose.b=Rail::lying(j);scan.other(pose,k,lost,j);
  if(scan.best.zone>=0)return false;
 }
 if(user.mode==2&&cars){
  scan.other(drivePose(user.eye-V{0,1.12f,0},user.yaw),spec(motorChoice).mesh,wheelState.panel.missing,id);
 }
 return scan.best.zone<0;
}
static void bump(Actors::State& a,V v,float yaw){
 if(cityFleet())a.committed=false;
 const float most=mapMode?3.1f:1.48f;giveVelocity(a,v);a.dwell=clamp(a.dwell+yaw,-most,most);
 a.moving=true;a.brake=true;
}
static void setMotion(V v){
 V f=forward(user.yaw);
 user.v=dot(f,v);wheelState.tyres.lateral=dot(sideOf(f),v);
}
static void transfer(V velocity,V after,V arm,bool car=false){
 auto basis=axes(user.yaw);auto& t=wheelState.tyres;
 V change=basis.back(after-velocity),r=basis.back(arm);float m=mass(spec(motorChoice).mesh)*(streetMode&&funCarMode?funMass:1.f);
 float lever=(r.x*change.z-r.z*change.x)/mx(1.6f,m*1.2f);
 // Caught on one corner by another car, the nose is pulled round.
 const float k=car&&mapMode?.55f:.058f,most=car&&mapMode?1.5f:.58f;
 t.rate=clamp(t.rate+clamp(k*lever,-most,most),-2.52f,2.52f);
 t.pitchRate=clamp(t.pitchRate+.125f*change.x,-2.1f,2.1f);
 t.leanRate=clamp(t.leanRate+.11f*change.z,-1.87f,1.87f);
 t.heaveRate=clamp(t.heaveRate-.032f*len(change),-.78f,.78f);
}
}
#include "mersey_cars_routes.inc"
#include "world_traffic.inc"
#include "map_vehicles.inc"
#include "map_rail.inc"
// How fast a push away from the middle turns a car round, for each metre off
// centre. A long vehicle is much harder to turn.
static float whirl(U mesh){if(!mapMode)return .081f;auto& t=Coach::Street::plan(mesh);return .8f/(.62f+.33f*(t.l*t.l+t.w*t.w));}
static bool WorldTraffic::onRails(int id){const int s=id-Actors::nRoad;return s>=0&&s<Cars06::merseySlots&&Rail::mine(role[s]);}
static void makeWay(int id,V step,float force,int depth=0);
// The vehicles near a fallen length of bridge look again at what they stand on.
static void lostRoad(V p,float r){for(int i=Actors::nRoad;i<Actors::nRoad+Actors::streetCars;i++){auto& a=Actors::states[i];const V d=a.p-p;if(!a.hidden&&ab(d.y)<9&&d.x*d.x+d.z*d.z<r*r)Actors::dents[i].check=true;}}
static void streetSlideCars(float dt){
 if(merseyMode)HavenTraffic::step(dt);
 if(mapMode){WorldTraffic::step(dt);Rail::step(dt);}
 using namespace Road;
 for(int i=Actors::nRoad;i<Actors::nRoad+Actors::streetCars;i++){
  auto& a=Actors::states[i];
  if(a.hidden||!a.parked||(mapMode&&WorldTraffic::onRails(i))||(cityFleet()&&a.committed)||(!a.speed&&!a.cruise&&!a.dwell))continue;
  V v=parkedVelocity(a);float speed=len(v),spin=a.dwell;
  int n=1+int((speed+ab(spin)*5.3f)*dt/.12f);
  for(int j=0;j<n;j++){
   V p=a.p+v*(dt/n),f=norm(a.dir+sideOf(a.dir)*(spin*dt/n));
   if(!coastFits(i,p,f)){
    // Turned by whoever is pushing it, it needs a few centimetres to swing.
    if(mapMode&&ab(spin)>.05f&&user.mode==2){
     V off=a.p-user.eye;off.y=0;
     if(len(off)<9){off=norm(off);bool swung=false;for(int go=1;go<4&&!swung;go++)if(coastFits(i,p+off*(.022f*go),f)){p+=off*(.022f*go);swung=true;}
      if(swung){a.stride+=dot(p-a.p,f);a.p=p;a.dir=f;continue;}}
    }
    spin=0;f=a.dir;
    if(!coastFits(i,p,f)){
     // On a map a thrown car goes through what it meets and pays in speed.
     if(mapMode&&len(v)>2.4f){makeWay(i,v*(dt/n),speed*.7f);v=v*.93f;p=a.p;continue;}
     v={};break;
    }
   }
   a.stride+=dot(p-a.p,f);a.p=p;a.dir=f;
  }
  float drag=4.9f+2.3f*ab(a.cruise)/mx(.3f,speed);
  giveVelocity(a,v*mx(0,1-drag*dt/mx(.01f,speed)));
  a.dwell=approach(spin,0,(mapMode?3.4f:2.55f)*dt);a.moving=ab(a.speed)+ab(a.cruise)>.001f;
  Actors::dents[i].check=true;
 }
}
// One pushed vehicle runs into the next: that one is dented, thrown on and
// turned as if the first had hit it.
static void shunted(int id,int by,V dir,float force){
 using namespace Road;if(!mapMode||WorldTraffic::onRails(id))return;
 auto& b=Actors::states[id];const U k=Actors::seeds[id].kind,m=Actors::seeds[by].kind;const V v=parkedVelocity(b),d=b.p-Actors::states[by].p;
 const float gain=(force*.9f-dot(v,dir))*mass(m)/(mass(m)+mass(k))*1.5f;if(gain<1.2f)return;
 const V at=b.p-d*(Actors::halfLength(k)/(Actors::halfLength(k)+Actors::halfLength(m))),arm=at-b.p;
 if(gain>2.6f&&!replay&&numEdits<maxEdits()-6){V hit=Actors::localHit(id,at+V{0,.6f,0});execute({simTick,-100-id,hit,dir,clamp(.16f*gain,.6f,4.f),0,2},true);}
 bump(b,v+dir*gain,(arm.x*dir.z-arm.z*dir.x)*gain*whirl(k));
}
// A vehicle that is struck always gives way. It shunts whatever vehicle is
// behind it, and is driven through a wall rather than holding the driver up.
static void makeWay(int id,V step,float force,int depth){
 using namespace Road;auto& a=Actors::states[id];
 if(!a.parked&&!a.committed)return;
 if(coastFits(id,a.p+step,a.dir)){a.p+=step;return;}
 auto& t=Coach::Street::plan(Actors::seeds[id].kind);V dir=norm(step);
 for(int j=Actors::nRoad;depth<3&&j<Actors::nRoad+Actors::streetCars;j++){
  auto& b=Actors::states[j];if(j==id||b.hidden||Actors::sq(b.p-a.p)>144||dot(b.p-a.p,dir)<.2f)continue;
  auto& u=Coach::Street::plan(Actors::seeds[j].kind);V gap=b.p-a.p;
  if(ab(gap.y)<2&&len(gap)<t.l+u.l+.4f){if(cityFleet()){if(mapMode&&b.committed)b.cruise=0;b.committed=false;}shunted(j,id,dir,force);makeWay(j,step,force*.8f,depth+1);}
 }
 // Only a wall is broken open. In a row of cars they just push one another.
 if(!coastFits(id,a.p+step,a.dir,false)&&!replay&&force>1.5f&&numEdits<maxEdits()-6){
  auto r=axes(atan2f(a.dir.x,-a.dir.z));float reach=ab(dot(r.x,dir))*t.l+ab(dot(r.z,dir))*t.w;
  execute({simTick,0,a.p+dir*(reach+.15f)+V{0,.95f,0},dir*mx(4.f,force),clamp(t.w+.35f,1.1f,1.7f),.62f,5},true);
 }
 a.p+=step;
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
  // Still held after sliding along it twice, so drive at it squarely.
  if(ploughing()&&iteration>1)n=dir;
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
   if(overlap<.55f&&ab(dot(dir,side))<.38f&&!(ploughing()&&iteration>1)){
    n=side*(shift<0?-1.f:1.f);
    deflect=mn(mx(.025f,overlap+.006f),mn(len(dx),dt*5.4f));
   }
  }
  float impact=mx(0,dot(velocity,n));
  V slide=velocity-n*impact;
  float tangential=len(slide),approachSpeed=impact;
  if(ploughing()&&h.car<0&&!replay&&numEdits<maxEdits()-3&&dot(n,dir)>.42f&&(h.row<0||!Phys::Patch::immune(h.row))){
   U mat=h.flags&255;bool post=h.flags&256,fixture=h.flags&1024,glass=mat==5,light=h.row>=0&&(fixture||glass||mat==6||mat==7||mat==8);
   float least=pulling?crawl(weight):0,force=mx(impact,least),heft=clamp(__builtin_sqrtf(weight),1.2f,3.2f);
   if(force>(light?1.2f:post&&!pulling?4.f:2.6f)){
    // Open a hole the size of the vehicle, not a scratch in the wall. What is
    // struck high up only has to clear the roof.
    auto& body=Coach::Street::plan(specNow.mesh);
    float wide=mn(body.w*1.12f,1.42f),radius=clamp(wide+force*.018f*heft,.9f,fixture?1.5f:2.1f);
    if(strike.overhead)radius=mn(radius,1.25f);
    int hits=0;float work=0,posts=0;
    for(int go=0;go<2&&!hits;go++){
     hits=execute({simTick,0,h.point+dir*(.12f+.3f*go),velocity*(force/mx(.5f,impact)),radius*(1+.45f*go),.62f,5},true);
     if(hits){work=Phys::lastDamage.work;posts=Phys::lastDamage.posts;if(!Phys::lastDamage.rows&&h.row>=0)hits=0;}
    }
    if(hits){
     // Brick and concrete cost more than glass and wood, and a light car
     // feels it more than a bus. No single hit takes more than about a quarter.
     float cost=(.8f+1.7f*work+1.6f*posts)/__builtin_sqrtf(weight);
     cost=mn(cost,impact*(light?.07f:clamp(.44f/__builtin_sqrtf(weight),.09f,.27f)));
     if(funCarMode)cost*=.45f;
     float speed=mx(impact-cost,mn(impact,least));
     V next=slide+n*speed;
     float hurt=(light?.45f:1.5f)*impact;
     if(!iteration){
      Audio::streetCarImpact(h.point,impact,len(slide),h.flags,weight);
      if(hurt>1.9f){strike.overhead=false;hitHull(strike,mn(hurt,27.f)*(user.v<0?-1.f:1.f));}
      transfer(velocity,next,h.point-user.eye);
     }
     setMotion(next);dx=next*dt;
     if(iteration<4)continue;
     return false;
    }
   }
  }
  // A low lintel can strip a roof without chewing a hole through the
  // bridge. Pay for each shear, then repeat the same sweep on the newly
  // exposed structure. A trapped seat or surviving pillar can still stop it.
  if(strike.overhead&&h.car<0&&impact>10.f&&!replay&&numEdits<maxEdits()-3&&iteration<4){
   float chip=scoreLintel(strike,velocity,impact,weight);
   hitHull(strike,impact*(user.v<0?-1.f:1.f));
   float cost=(.74f+.037f*impact+chip)/__builtin_sqrtf(weight);
   V next=velocity-n*mn(impact,cost);
   Audio::streetCarImpact(h.point,impact,tangential,4u,weight);
   transfer(velocity,next,h.point-user.eye);
   setMotion(next);dx=next*dt;
   continue;
  }
  bool edit=!iteration&&!replay&&numEdits<maxEdits()-3;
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
    bump(a,v+n*push,spin*push*whirl(k));
   }
   float shared=clamp(toward+(edit?push:0),0,impact);
   moved=shared>.09f;
   after=slide+n*(shared*(funCarMode?.975f:.89f));
   damage=severity*clamp(.92f+.21f*(other-weight),.76f,1.23f);
  }else if(!strike.overhead&&!replay&&numEdits<maxEdits()-3&&h.row>=0&&!Phys::Patch::immune(h.row)){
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
   transfer(velocity,after,h.point-user.eye,h.car>=0);
  }
  if(ploughing()&&h.car>=0&&!replay&&deflect<=0){
   // Even a hatchback shunts a row of cars along at a fair pace.
   float least=pulling?4+crawl(weight):0;
   if(dot(after,n)<least)after+=n*mx(0,mn(least,impact)-mx(0,dot(after,n)));
   setMotion(after);dx=after*dt;
   makeWay(h.car,n*mx(.004f,dot(dx,n)+.002f),len(after));
   if(iteration<4)continue;
   return false;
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
namespace Greenery {
// A car clears what its body goes through, not the crown over its roof.
static void car(float dt){
 if(user.mode!=2||ab(user.v)<2.2f)return;
 const auto& body=Coach::Street::plan(Road::spec(motorChoice).mesh);const V f=forward(user.yaw),r{-f.z,0,f.x};
 const float up=(body.roof-.35f)*.5f;const Shape s{{(user.v>0?.12f:-.12f)*body.l+user.v*dt,.35f+up-1.12f,0},{body.l*.9f,up*.8f,body.w*.95f}};
 const float felt=brush(user.eye,f,r,{0,1,0},&s,1,f*user.v,body.l+3.2f,10);
 if(felt>0){const float k=1-mn(.025f,.0035f*felt/__builtin_sqrtf(mx(.3f,Road::mass(Road::spec(motorChoice).mesh))));user.v*=k;wheelState.previous*=k;}
}
}
