// Included in Live. Bell -8 commands record the intended foot pose,
// heading, displacement, speed and vehicle choice. No live car state or
// camera is consulted by the impulse solver, including after map travel.
namespace Road {
struct PloughStats {
 int calls,hits,sleepers,moving,lifts,carried,buried,rolled;
 float mass,loss,peakHeight,maxKick,sideImpulse,peakSide;
};
static PloughStats ploughStats;
// The surviving-cell filter changes which fragments share an impulse,
// independently of the recorded throttle. Decode Bell -8 commands only.
static int ploughMode(int mode){return mode>=6&&mode<=8?mode-4:mode;}
static bool streetRubble(const Phys::Rigid& b){
 return !b.pinned&&!b.core&&b.first>=0;
}
static bool streetNearRubble(V foot,float yaw){
 if(!Phys::bodies.n)return false;
 const auto& car=Coach::Street::plan(spec(motorChoice).mesh);
 V h={car.l+.18f,.5f*(car.roof+.44f),car.w+.18f};
 return visitBodies(foot+V{0,h.y,0},axes(yaw).extent(h),[](int,const Phys::Rigid& b){
  return streetRubble(b);
 });
}
static float streetPlough(const Command& cmd,bool* pushed,float& damage,V& point,bool* filtered=nullptr){
 using namespace Phys;
 damage=0;point=cmd.p;if(pushed)*pushed=false;
 auto& stats=ploughStats;++stats.calls;
 auto mesh=spec(int(cmd.energy)).mesh;
 const auto& car=Coach::Street::plan(mesh);
 Basis basis=axes(cmd.d.y);
 V delta={cmd.d.x,0,cmd.d.z},dir=norm(delta);
 float speed=cmd.strength;
 int type=Coach::streetType(mesh);
 const U gone=cmd.mode>=2?CarCuts::past[type].off:0;
 bool chipped=cmd.mode>=2&&(gone||Coach::Street::cutAway(type));
 bool parked=speed<.012f||dot(dir,dir)<.5f;
 // The first Bell journal stores mode 1. Keep its exact response when
 // loading, even across a return to London. New sweeps record whether
 // the engine is pulling in the direction of travel in the command.
 // The command, rather than the current menu setting, selects the extra
 // tractive effort. It is never active on a stationary or coasting sweep.
 // Only sweeps that excluded an otherwise charged candidate require the
 // new journal variant. Old records retain their aggregate pile response.
 const bool exact=filtered||cmd.mode>=6;
 const int mode=ploughMode(cmd.mode);
 const bool powered=mode==4&&!parked;
 const bool wedge=mode>=2&&!parked,driven=(mode==3&&!parked)||powered;
 if(parked){dir=basis.x;speed=0;}
 V side={-dir.z,0,dir.x};
 float forward=dot(dir,basis.x),weight=mass(mesh);
 const float pushingMass=powered?funMass*weight:weight;
 const float lowGear=powered?smooth(.44f,.90f,ab(forward))*(1-smooth(1.7f,6.f,speed)):0;
 float width=car.w+.02f,bottom=.047f;
 V nominal={car.l,.5f*(car.roof+.38f-bottom),width};
 V centre=cmd.p+V{0,nominal.y+bottom,0};
 struct Hit {
  int id;
  float mass,closing,offset,top;
  V pos;
  bool launch,ride,tyre;
 };
 static Phys::Pool<Hit> hits;hits.n=0;
 float load=0,momentum=0,blockedArea=0,strongest=0;
 float contactMassTotal=0,largest=0;
 // Only journal a live sweep when something actually needs moving.
 // Preserve the aggregate response of accepted sweeps, including mixed
 // piles and all previously saved commands, for deterministic restores.
 bool confirmed=(!exact&&replay)||!wedge;
 int material=0;
 // An older command was recorded only if this first pass produced a
 // hit. Keep its full pile response. When that pass has no hits, a
 // second pass can safely recover a protruding fender or high rear
 // corner, on both a live drive and a restore, without a format change.
 for(int pass=0;pass<=(wedge?1:0)&&!hits.n;++pass){
 V half=pass?nominal+V{.22f,0,.21f}:nominal;
 visitBodies(centre,basis.extent(half)+mag(delta),[&](int id,Rigid& b){
  // The engine can make several .16 m substeps per fixed tick. One
  // aggregate contact per fragment avoids repeatedly charging for it.
  if(!streetRubble(b)||b.sweptAt==Phys::frame+1||(parked&&b.asleep))return false;
  float volumeMass=0,score=0,area=0;
  Hit best{};
  for(int k=b.first;k>=0;k=parts[k].next){
   const auto& part=parts[k];
   volumeMass+=8.f*Phys::volume(part.h)*cutDensity(b.material);
   V p=world(b,part),local=basis.back(p-cmd.p);
   V radius={dot(mag(b.r.back(basis.x)),part.h),dot(mag(b.r.back(basis.y)),part.h),
             dot(mag(b.r.back(basis.z)),part.h)};
   float floor=local.y-radius.y;
   if(local.y+radius.y<=bottom||ab(local.x)>=half.x+radius.x||ab(local.z)>=half.z+radius.z)continue;
   bool front=!Cars06::bus(mesh)&&local.x>car.screen-.043f;
   float cabin=(1.f-smooth(car.peak,car.screen,local.x))*smooth(car.tail,car.back,local.x);
   float top=Cars06::bus(mesh)?car.roof:car.belt+.014f+(car.roof-car.belt-.014f)*cabin;
   // A second pass is only for pieces previously outside the nominal
   // outline. Never retry a separating contact or an axle roll-off.
   if(pass&&ab(local.x)<nominal.x+radius.x&&ab(local.z)<nominal.z+radius.z&&
      (chipped||floor<=top+.19f+mn(.17f,mx(0,-b.v.y/60))))continue;
   if(chipped||pass){
    // Find metal only where the damaged body still exists. An open bay
    // lets a brick fall into the cabin or through a torn-off corner.
    auto& shell=Coach::Street::outline(type);
    top=-1.f;
    bool touches=false;
    for(U mask=shell.available&~gone;mask;mask&=mask-1){
     auto& group=shell.zone[__builtin_ctz(mask)];
     for(int j=0;j<group.n;j++){
      auto& cell=group[j];
      if(ab(cell.p.x-local.x)>cell.h.x+radius.x||ab(cell.p.z-local.z)>cell.h.z+radius.z)continue;
      float y=cell.p.y+cell.h.y;
      if(cell.p.y-cell.h.y>local.y+radius.y+.015f)continue;
      if(pass){
       V normal;float depth;
       if(y<floor||!intersect(p-cmd.p-basis.turn(cell.p),b.r,part.h,basis,cell.h,normal,depth))continue;
      }
      top=mx(top,y);
      if(y>floor-.016f)touches=true;
     }
    }
    if(top<0||(!touches&&floor>top+.19f))continue;
   }
   bool rider=b.hoodUntil>Phys::frame;
   bool overhead=floor>top-.142f&&ab(local.z)<width;
   if(floor>top+.19f+mn(.17f,mx(0,-b.v.y/60)))continue;
   if(rider&&b.v.y>1.3f&&!b.asleep)continue;
   V n;float depth;
   if(!Phys::intersect(p-centre,b.r,part.h,basis,half,n,depth)||depth<.0001f)continue;
   // Leave a low brick under the tyre until the axle has crossed it.
   // Measure from solid road at the tyre, independently of body heave,
   // so a stack of bricks cannot become a staircase through the bumper.
   bool tyre=false;
   if(wedge&&ab(forward)>.62f&&local.y+radius.y<.53f&&
      ab(ab(local.z)-car.track)<radius.z+.106f){
    V sample=cmd.p+basis.x*local.x+basis.z*(local.z<0?-car.track:car.track);
    sample.y+=.264f;
    float road=Terrain::floor(sample,.86f,floorY(sample,.86f));
    if(p.y+radius.y<=road+.265f&&p.y-radius.y<=road+.09f){
     float past=forward>0?car.front-local.x:car.rear+local.x;
     if(past<.018f||past>.21f+radius.x||(b.sweptAt>0&&b.sweptAt+14>Phys::frame))continue;
     tyre=true;
    }
   }
   float speedIn=dot(b.v,dir),fall=mx(0,-b.v.y);
   bool ride=overhead&&(rider||fall>1.3f||floor<top+.04f);
   if(parked&&!ride){
    // An item alongside an idle car only transfers a closing impulse.
    // Do not repeatedly record its tangential motion or a separating pair.
    V away=p-cmd.p;away.y=0;
    if(dot(b.v,norm(away))>-.24f||(b.sweptAt>0&&b.sweptAt+6>Phys::frame))continue;
   }
   if(!ride){
    float before;
    // A reversing bumper should be able to separate from an existing
    // contact. A block dropping from above can still touch the car.
    if(!parked&&dot(p-cmd.p,dir)<-.1f&&fall<1.f&&
       Phys::intersect(p-centre+delta,b.r,part.h,basis,half,n,before)&&depth<=before+.0001f)continue;
    if(!parked&&speedIn>=speed-.012f&&fall<1)continue;
   }
   float closing=ride?fall:parked?len(b.v):clamp(speed-speedIn,0,speed+8);
   if(!ride&&closing<.012f)continue;
   float rank=tyre?.00009f:depth+(ride?3.f:0.f);
   if(rank<=score)continue;
   // At any height, confirm contact against a surviving cell. The
   // nominal bonnet can extend well beyond the front wheel of a bike.
   // Retain axle roll-off, and support fragments already lifted onto
   // the bonnet while their vertical velocity is settling.
   if(exact||!confirmed){
    bool contact=pass||tyre||(ride&&rider);
    if(!contact){
     auto& shell=Coach::Street::outline(type);
     for(U mask=shell.available&~gone;mask&&!contact;mask&=mask-1){
      auto& cells=shell.zone[__builtin_ctz(mask)];
      for(int j=0;j<cells.n;j++){
       auto& c=cells[j];V h=c.h+V{.012f,.012f,.012f};
       if(!together(local-c.p,radius+h))continue;
       V normal;float gap;
       if(intersect(p-cmd.p-basis.turn(c.p),b.r,part.h,basis,h,normal,gap)){
        contact=true;break;
       }
      }
     }
    }
    if(exact&&(!contact||(b.material==8&&!b.vehicle))){
     if(filtered)*filtered=true;
     continue;
    }
    confirmed|=contact;
   }
   score=rank;
   float offset=dot(p-cmd.p,side);
   float cover=mn(width,offset+radius.z)-mx(-width,offset-radius.z);
   area=mx(0,cover)*mx(0,mn(car.roof,local.y+radius.y)-mx(bottom,floor));
   bool launch=!ride&&front&&!rider&&forward>.74f&&closing>6.1f&&ab(offset)<width*.73f&&
      b.mass<.38f&&len(b.half)<.56f&&local.y<top-.023f&&local.x>car.l-.36f;
   best={id,0,closing,offset,cmd.p.y+top+radius.y-p.y,p,launch,ride,tyre};
  }
  if(score<=0){
   // When reversing out from under a resting fragment the new hull can
   // already be clear. The old support still has to wake the load.
   if(!parked&&b.asleep&&b.hoodUntil==-1){
    V old=basis.back(b.p-(cmd.p-delta));
    if(ab(old.x)<=car.l+b.ext.x+b.ext.z&&ab(old.z)<=width+b.ext.x+b.ext.z){
     hits.add({id,0,0,0,0,b.p,false,false,false});
     confirmed=true;
    }
   }
   return false;
  }
  // The contact solver has a small numerical mass floor. Do not let
  // hundreds of tiny glass slivers acquire the weight of large blocks.
  float m=b.vehicle?b.mass:mn(b.mass,mx(.00005f,volumeMass));
  if(!b.asleep&&b.chip&&b.age<.46f)m*=.24f+.76f*smooth(.08f,.46f,b.age);
  best.mass=m;hits.add(best);
  if(!best.ride){
   float fractional=clamp(best.closing/mx(.4f,speed),.06f,1.f);
   float contactMass=m*(best.launch?.62f:1.f);
   if(best.tyre){contactMass*=.09f;area*=.09f;}
   load+=contactMass*fractional;
   momentum+=contactMass*best.closing;
   blockedArea+=area*fractional;
   if(powered&&!best.tyre){
    // Use actual mass for the shared impulse budget, even on fresh chips
    // whose initial resistance has already been paid by the fracture.
    contactMassTotal+=b.mass;largest=mx(largest,b.mass);
   }
  }
  float impulse=best.closing*m;
  if(best.tyre)impulse*=.09f;
  if(impulse>strongest){
   strongest=impulse;point=best.pos;
   material=b.vehicle&&b.lane>=0?4:b.material;
  }
  return false;
 });
 }
 if(!hits.n||!confirmed)return 1;
 // No new impulses can be saved at capacity. Only an actual load can
 // block the wheels. Never change a resting body without a journal entry.
 if(!replay&&numEdits>=maxEdits())return load>0?0.f:1.f;
 if(pushed)*pushed=true;
 float packed=clamp(blockedArea/(1.8f*width),0,1)*smooth(.18f,1.3f,load/weight);
 float resistance=(momentum+load*(.43f+1.72f*packed))/(weight+load);
 float remain=mx(0,speed-resistance-2.33f*packed);
 if(remain<.035f)remain=0;
 // The bumper takes the full blow even when the driveline keeps pulling.
 // Split a loose row sideways instead of accelerating the entire row to
 // road speed. As the face fills with mass the wedge jams and the pile
 // can still absorb the vehicle's remaining momentum without rebound.
 const float impactLoss=speed-remain;
 float jam=0;
 if(wedge&&load>0){
  // Extra gearing changes the work the wheels can do after impact. Keep
  // damage and sound tied to the original collision energy above.
  if(powered){
   packed=clamp(blockedArea/(1.8f*width),0,1)*smooth(.18f,1.3f,load/pushingMass);
   resistance=(momentum+load*(.43f+1.72f*packed))/(pushingMass+load);
  }
  float wall=clamp(blockedArea/(1.46f*width),0,1);
  jam=smooth(.19f,.72f,load/pushingMass)*wall;
  float share=driven?.31f:.47f;
  float drag=(momentum*share+load*(driven?.05f:.25f))/(pushingMass+load);
  float pushedLoss=drag+(resistance-drag)*jam+2.33f*packed;
  if(driven){
   // Crawl on the torque available in this tick. No minimum velocity
   // is added, so a dead throttle or a blocked nose cannot move itself.
   pushedLoss=mn(pushedLoss,speed*clamp(.19f+.72f*jam+.39f*packed,0,1));
  }
  if(powered){
   // Let the vehicle follow the row it is moving. A monolithic slab or
   // several vehicle masses of rubble can still bring it to a full stop.
   float slab=smooth(.35f,1.25f,largest/pushingMass);
   float pile=smooth(.84f,2.15f,load/pushingMass)*wall;
   float obstruction=mx(slab,pile);
   float lossLimit=.065f+.25f*jam+.22f*packed;
   float relief=lowGear*(1-obstruction);
   pushedLoss-=relief*mx(0,pushedLoss-speed*lossLimit);
   pushedLoss=mx(pushedLoss,speed*obstruction);
  }
  remain=mx(0,speed-pushedLoss);
  if(remain<(powered?.006f:.035f))remain=0;
 }
 float fraction=parked?1:clamp(remain/speed,0,1);
 if(!parked&&load>0&&(packed>.55f||fraction<.19f))++stats.buried;
 stats.mass+=load;stats.loss+=speed-remain;
 // Share one bounded low-gear shove across the whole face. It applies in
 // the signed travel direction, so the rear bumper can also clear a path.
 float thrust=lowGear*mn(1,.54f*pushingMass/mx(.001f,contactMassTotal));
 bool wake=false;
 for(int j=0;j<hits.n;j++){
  const auto& hit=hits[j];auto& b=bodies[hit.id];V before=b.v;
  ++stats.hits;if(b.asleep)++stats.sleepers;else ++stats.moving;
  stats.peakHeight=mx(stats.peakHeight,b.p.y-cmd.p.y);
  U key=Phys::mix(hit.id*473u+b.base*13u);
  float hand=ab(hit.offset)>.033f?(hit.offset<0?-1.f:1.f):(key&1u?1.f:-1.f);
  float sweep=hand*(.31f+.51f*noise(key));
  bool lift=hit.launch&&remain>5.6f&&packed<.47f;
  if(wedge&&load>.094f&&ab(hit.offset)>width*.34f)lift=false;
  if(hit.ride){
   // Hold the real lower surface against a moving support while it is
   // above it. With no lateral weld, inertia carries the load off when
   // braking, cornering or passing the edge. Only inward velocity binds.
   ++stats.carried;
   float slip=dot(b.v,dir)-remain,across=dot(b.v,side);
   b.v+=dir*clamp((-.38f-slip)*.37f,-.24f,.51f)
       +side*(clamp(-.21f*across,-.17f,.17f)+hand*.029f);
   b.v.y=clamp(hit.top*33.f+.218f,-2.1f,3.4f);
   b.spin*=.89f;b.roll*=.81f;b.spinPitch*=.81f;
  }else if(hit.tyre){
   // A tyre rolling off a loose edge squirts it outboard. The chassis
   // has already travelled over the piece, so there is little forward kick.
   ++stats.rolled;
   float roll=mn(4.7f,.34f*hit.closing)/(1+2.5f*hit.mass);
   b.v+=side*(hand*roll)+dir*(.12f*roll);
   b.v.y+=.23f*roll;b.roll+=hand*roll*.72f;
  }else if(lift){
   ++stats.lifts;
   float rise=mx(.12f,hit.top+.064f);
   float up=__builtin_sqrtf(26.f*rise)+.45f;
   float lag=clamp(8.6f*mx(.18f,car.l-car.screen)/up,.71f,2.72f);
   b.v=dir*(remain-lag)+side*(sweep*.69f)+V{0,up,0};
   b.hoodUntil=Phys::frame+47;
   b.roll+=sweep*2.8f;b.spinPitch-=hand*1.77f;
  }else{
   float kick=mn(34.f,hit.closing*pushingMass/(pushingMass+load));
   if(parked){
    V away=hit.pos-cmd.p;away.y=0;away=norm(away);
    b.v+=away*mx(0,-dot(b.v,away));
   }else if(wedge){
    // Aim for an outward speed instead of stacking lateral impulses on
    // every substep. The shoulder casts wider and the centre drives ahead.
    float flank=smooth(0,width,ab(hit.offset));
    float share=(.67f+.26f*flank+.18f*noise(key))/(1+.81f*hit.mass/pushingMass);
    float shove=kick*share;
    float pull=0;
    if(powered&&hit.closing>0){
     // The extra force must survive a full jam. Target a finite outward
     // velocity so repeated contacts cannot wind up a trapped fragment.
     pull=thrust*(1-smooth(.09f,.68f,b.mass/pushingMass))*share;
     shove+=pull*(3.45f+1.37f*flank);
    }else if(driven&&hit.closing>0){
     float traction=smooth(.03f,.3f,speed)*(1-smooth(.5f,3.6f,speed));
     shove+=traction*(1-jam)*2.32f*share;
    }
    float outward=dot(b.v,side)*hand;
    float lateral=clamp(mn(14.8f,shove)-outward,0,shove*1.17f);
    float ahead=kick*(.86f-.27f*flank);
    if(pull>0){
     float target=remain+pull*(2.42f-.85f*flank);
     ahead=mx(ahead,clamp(target-dot(b.v,dir),0,2.52f*pull));
    }
    b.v+=dir*ahead+side*(hand*lateral);
    float hop=mn(3.36f,.27f*kick+.16f*lateral)/(1+hit.mass);
    b.v.y+=mx(0,hop-mx(b.v.y,0));
    b.spin+=clamp(-hand*lateral*.76f,-5.3f,5.3f);
    b.roll+=clamp((.29f*kick+.13f*lateral)*hand,-4.6f,4.6f);
   }else{
    float deflect=sweep*(.48f+.42f*smooth(.08f,width,ab(hit.offset)));
    b.v+=dir*kick+side*(deflect*kick);
    b.v.y+=mn(2.93f,.19f*kick)/(1+hit.mass);
    b.spin+=clamp(-deflect*kick,-4.8f,4.8f);
    b.roll+=clamp(.23f*kick*hand,-3.4f,3.4f);
   }
  }
  // A stationary roof is a temporary support. Let the incoming piece
  // lose vertical motion and tangential slip, then sleep on that plane.
  // An ordinary moving sweep includes sleeping bodies and picks it up
  // again, with the same support loss propagation as other sleeping loads.
  bool sleeping=false;
  if(parked&&hit.ride){
   if(b.hoodUntil>=0)b.hoodUntil=-Phys::frame-32;
   b.v.x*=.67f;b.v.z*=.67f;
   bool stable=dot(b.v,b.v)<.36f&&ab(b.roll)+ab(b.spin)+ab(b.spinPitch)<.97f;
   // Debris wedged between a parked roof and a heavier load can be
   // unable to reach the nominal surface. Rest at the actual contact
   // after half a second. The next movement still wakes that support.
   bool timedOut=Phys::frame>=-b.hoodUntil;
   if(cmd.mode>=2&&timedOut&&ab(hit.top)>=.052f&&hit.top>0){
    b.prev=b.p;b.v={};b.roll=b.spin=b.spinPitch=0;
    b.hoodUntil=-1;sleeping=true;
   }else if((stable||timedOut)&&ab(hit.top)<.052f){
    b.p.y+=hit.top;b.prev=b.p;b.v={};b.roll=b.spin=b.spinPitch=0;
    b.hoodUntil=-1;sleeping=true;
   }
  }else if(b.hoodUntil<0)b.hoodUntil=0;
  if(!parked&&!hit.ride){
   stats.sideImpulse+=hand*dot(b.v-before,side)*hit.mass;
   stats.peakSide=mx(stats.peakSide,hand*dot(b.v,side));
  }
  stats.maxKick=mx(stats.maxKick,len(b.v-before));
  b.sweptAt=Phys::frame+1;
  changed06(hit.id);wake|=b.asleep||sleeping;
  b.asleep=sleeping;b.anchor=-1;b.rest=b.quiet=b.friction=0;
 }
 if(wake)updateCounts();
 damage=mx(.62f*__builtin_sqrtf(impactLoss*speed),mn(23.f,strongest/(weight+.2f)));
 if(!replay&&damage>1.41f)Audio::streetCarImpact(point,damage,.17f*speed,material,weight);
 return fraction;
}
}
