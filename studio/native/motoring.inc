// Fixed-step tyre, brake, suspension and steering model from Godot 1.9.3
// road_dynamics.gd. Local forward and right are positive. Native yaw grows
// clockwise, hence lateral velocity is the negative of the original slip.
namespace Road {
constexpr int choices=9;
static_assert(choices+Cars06::merseySlots<=256&&Coach::modelCount<=256);
static int choiceCount(){return cityFleet()?choices+Cars06::merseySlots:choices;}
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
static void grip(Axles& a,const Type& t,V p,V f,V right){
 V h{};int row[4];float highest=-1000;
 for(int i=0;i<4;i++){
  V off=f*(i<2?t.front:-t.rear)+right*((i&1)?t.track:-t.track);
  h=Phys::most(h,Phys::mag(off));a.foot[i]=p+off;
  a.height[i]=-1000;row[i]=-1;
 }
 surface(a,t,p,f,right,h,row);
 for(int i=0;i<4;i++)highest=mx(highest,a.height[i]);
 constexpr float wetness[]={0,.04f,.87f,.64f};
 float wet=wetness[U(Render::weather)<4?Render::weather:0];
 a.wet=wet+(.87f-wet)*clamp(Render::rain,0,1);
 float road=1-.295f*a.wet,base=t.front+t.rear,correction[4];
 a.grass=0;a.rough=0;
 for(int i=0;i<4;i++){
  float top=a.height[i];
  correction[i]=clamp(top-p.y,-.19f,.19f);
  if(top<highest-.39f||top< -3||!user.grounded||top<p.y-.4f){a.grip[i]=0;continue;}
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
 if(!streetMode)CarCuts::replaceLondon(Road::spec(motorChoice).mesh);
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
// Legacy bumper loads use a size limit. Bell identifies fragments separately
// so the solver can lift, shove or arrest a pile by its actual mass.
static bool movable(const Phys::Rigid& b){
 return !b.core&&!b.pinned&&b.mass<4.5f&&(len(b.half)<2.65f||LondonParked::car(b));
}
// A long, light section of railing is loose material just like a brick.
// Leave foundations, structural assemblies and massive slabs in the hard sweep.
static bool londonLoose(const Phys::Rigid& b){
 return movable(b)||(!b.core&&!b.pinned&&b.mass<1.8f&&len(b.half)<4.75f);
}
static V londonStrike;
static float londonLoad;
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
static bool blocked(V foot,float yaw,bool placement,bool* loose=nullptr){
 if(streetMode)return streetBlocked(foot,yaw,placement,loose);
 const bool commit=loose&&!placement;
 if(commit){sweep={};hasWitness=false;}
 const auto& t=spec(motorChoice);auto basis=axes(yaw),oldBasis=axes(user.yaw);
 const auto& kit=Coach::Street::plan(t.mesh);
 float l=kit.l,w=kit.w;
 float low=.162f,high=kit.roof;
 V h{l,.5f*(high-low),w},ext=basis.extent(h);
 V c=foot+V{0,h.y+low,0},old=user.eye+V{0,h.y+low-1.12f,0};
 auto blockedBy=[&](V p,const Phys::Basis& orient,V half){
  V n{};float depth;
  if(!Phys::intersect(p-c,orient,half,basis,h,n,depth)||depth<=.001f)return false;
  V toward=n;
  if(!placement){
   float before;
   if(Phys::intersect(p-old,orient,half,oldBasis,h,n,before)&&before>0&&depth<=before+.0001f)return false;
  }
  if(!placement){
   V local=orient.back(c-p);
   witness=p+orient.turn(Phys::least(Phys::most(local,-half),half));
   hasWitness=true;
   if(commit){
    // Use the first face of the oriented hull. Preserve the normal of
    // this sweep even if a subsequent step-up or steering query fails.
    // The minimum overlap at the end can be a narrow cross-bar on the
    // far side of a post. Use the axis that closed the gap last instead.
    float latest=-1;
    auto entry=[&](V axis){
     float limit=dot(Phys::mag(basis.back(axis)),h)+dot(Phys::mag(orient.back(axis)),half);
     float d=dot(p-old,axis),gap=ab(d)-limit;
     V facing=axis*(d<0?-1.f:1.f);
     float travel=dot(c-old,facing);
     if(gap>=-.001f&&travel>.000001f&&gap/travel>latest){
      latest=gap/travel;toward=facing;
     }
    };
    entry(basis.x);entry(basis.z);entry(orient.x);entry(orient.z);
    toward.y=0;
    V nearPoint=orient.back(c+basis.turn(Phys::least(Phys::most(basis.back(p-c),-h),h))-p);
    V at=p+orient.turn(Phys::least(Phys::most(nearPoint,-half),half));
    at.y=witness.y;
    sweep={len(toward)>.1f?norm(toward):V{},at};
   }
  }
  return true;
 };
 bool found=false;
 auto fixed=[&](int row,const Box& b){
  if(found||(b.flags&16384))return;
  // A low sill or floor extends under the tyres. Let the suspension
  // follow the surface instead of carving a trench through the room.
  if((b.flags&255u)==8)return; // Leaf and grass proxies have no rigid trunk.
  if(!placement&&!(b.flags&256)&&b.p.y+b.s.y*.5f<=foot.y-.012f+londonClimb)return;
  if(blockedBy(b.p,Phys::flat,b.s*.5f)){
   if(commit){sweep.flags=b.flags;sweep.row=row;}
   barrier06=b.flags;found=true;
  }
 };
 query(c,ext,[&](int row){if(!Terrain::ignore(row))fixed(row,boxes[row]);});
 // Ruts replace the original row with many columns. Use their real
 // height, orientation and separating test, just like an intact kerb.
 if(!found)Phys::soilQuery(c,ext,fixed);
 if(found)return true;
 if(visitBodies(c,ext,[&](int i,Phys::Rigid& body){
  if(body.material==8&&!body.vehicle)return false;
  for(int j=body.first;j>=0;j=Phys::parts[j].next){
   auto& part=Phys::parts[j];
   if(!placement&&body.pinned&&!(boxes[body.base].flags&256)&&Phys::world(body,part).y+body.r.extent(part.h).y<=foot.y-.012f+londonClimb)continue;
   if(!blockedBy(Phys::world(body,part),body.r,part.h))continue;
   if(!londonLoose(body)||placement){
    barrier06=body.pinned?boxes[body.base].flags:4096u;
    if(commit){sweep.flags=barrier06;sweep.row=body.pinned?body.base:-1;}
    return true;
   }
   if(loose)*loose=true;
   break;
  }
  return false;
 }))return true;
 // One oriented query covers the bumper and both flanks. A shed bay no
 // longer occupies its original bounding box. Its fragments are above.
 for(int k=0;k<Actors::nNear;k++){
  int id=Actors::neighbours[k];
  auto& a=Actors::states[id];if(a.hidden||Actors::riding==id)continue;
  U type=Actors::seeds[id].kind;if(type>=12||type==4)continue;
  float reach=l+Actors::halfLength(type)+3;
  if(Actors::sq(a.p-c)>reach*reach)continue;
  Phys::Basis other{a.dir,{0,1,0},{-a.dir.z,0,a.dir.x}};
  float height=Actors::shellHeight(type)*.5f;
  auto& shell=Coach::shells[Coach::streetType(type)];
  U lost=Actors::dents[id].missing;
  bool hit=false;
  if(lost==0xffffffu)continue;
  if(lost&&shell.available){
   for(U mask=shell.available&~lost;mask&&!hit;mask&=mask-1){
    auto& cells=shell.zone[__builtin_ctz(mask)];
    for(int j=0;j<cells.n&&!hit;j++)hit=blockedBy(a.p+other.turn(cells[j].p),other,cells[j].h);
   }
  }else hit=blockedBy(a.p+V{0,height,0},other,{Actors::halfLength(type),height,Actors::halfWidth(type)});
  if(hit){
   if(commit){sweep.car=id;sweep.flags=65536u|4u;}
   return true;
  }
 }
 // Parked airframes have only an axis-aligned overlap API.
 if(Flight::wreckOverlap(c,ext)){
  int count=t.mesh==1?7:3;
  V half=basis.extent({h.x/count,h.y,h.z});
  for(int j=0;j<count;j++){
   V p=c+basis.x*(h.x*((2.f*j+1)/count-1));
   if(Flight::wreckOverlap(p,half)){
    if(commit)sweep={{},p+basis.x*(user.v>=0?h.x/count:-h.x/count)};
    return true;
   }
  }
 }
 return false;
}
}
#include "street_car_rubble.inc"
// A single replay command describes one committed bumper sweep. Use the
// recorded pose and displacement so loading never depends on the live car.
float motorPush(const Command& cmd,bool* pushed){
 using namespace Road;
 if((cmd.mode>=1&&cmd.mode<=4)||(cmd.mode>=6&&cmd.mode<=8)){
  float damage=0;V point{};
  return streetPlough(cmd,pushed,damage,point);
 }
 int choice=int(cmd.energy);
 const bool loaded=cmd.mode==9,london=cmd.mode==5||loaded;
 // Modes zero and five retain their original dimensions, mass and impulses.
 auto& t=spec(choice);auto basis=axes(cmd.d.y);
 V dx={cmd.d.x,0,cmd.d.z},dir=norm(dx),side={-dir.z,0,dir.x};
 float low=.162f,speed=cmd.strength;
 V h={Actors::halfLength(t.mesh),.5f*(Actors::shellHeight(t.mesh)-low),
      mx(vehicleHalf(choice).x,Actors::halfWidth(t.mesh))};
 if(cmd.mode==0&&!Cars06::mersey(t.mesh)){
  // Original London journals predate block-built coach dimensions.
  // Replay their actual bumper, even when loaded from Bell Street.
  U k=t.mesh;
  float roof=k==1?4.26f:k==3?2.84f:k==8?1.95f:k==10||k==2||k==9?1.83f:k==7?1.36f:k==11?1.48f:1.56f;
  h={k==1?5.24f:k==3?2.55f:2.37f,.5f*(roof-low),mx(vehicleHalf(choice).x,k==1?1.22f:.97f)};
 }
 V c=cmd.p+V{0,h.y+low,0};
 // Mass is in the solver's equivalent volume of concrete.
 float vehicle=t.mesh==1?6.7f:t.mesh==3?2.1f:t.mesh==8?1.68f:.72f;
 if(loaded){vehicle=mass(t.mesh);londonLoad=0;}
 struct Hit {int id;float closing,offset;};
 static Phys::Pool<Hit> hits;hits.n=0;
 float load=0,momentum=0;
 visitBodies(c,basis.extent(h),[&](int i,Phys::Rigid& b){
  if(!(loaded?londonLoose(b):movable(b))||(london&&(b.sweptAt==Phys::frame+1||(b.material==8&&!b.vehicle))))return false;
  for(int j=b.first;j>=0;j=Phys::parts[j].next){
   auto& part=Phys::parts[j];V d=Phys::world(b,part)-c,n;
   float depth,before;
   if(!Phys::intersect(d,b.r,part.h,basis,h,n,depth)||depth<=.001f)continue;
   if(Phys::intersect(d+dx,b.r,part.h,basis,h,n,before)&&depth<=before+.0001f)continue;
   float closing=clamp(speed-dot(dir,b.v),0,speed+4.f);
   if(closing>0){
    hits.add({i,closing,dot(d,side)});
    // Material just torn free has already cost the car deformation
    // energy. Its glancing contact costs less than a settled pile.
    float mass=b.mass;
    if(london&&!b.vehicle){
     float volume=0;
     for(int k=b.first;k>=0;k=Phys::parts[k].next)volume+=8.f*Phys::volume(Phys::parts[k].h);
     mass=mn(mass,mx(.00005f,volume*Phys::cutDensity(b.material)));
    }
    if(b.chip&&!b.asleep&&b.age<.52f)mass*=.12f+.88f*smooth(.13f,.52f,b.age);
    if(loaded){
     // The tyre rolls a low fragment out from under the chassis. A
     // full-height barrier or parked car couples its full mass instead.
     float top=d.y+h.y+low+b.r.extent(part.h).y;
     if(!b.vehicle&&!LondonParked::car(b)&&b.mass<.32f)
      mass*=.22f+.78f*smooth(.18f,.50f,top);
     if(!LondonParked::car(b)&&mass*closing>londonLoad){
      londonLoad=mass*closing;
      londonStrike=c+basis.turn(Phys::least(Phys::most(basis.back(d),-h),h));
     }
    }
    load+=mass;momentum+=mass*closing;
   }
   break;
  }
  return false;
 });
 if(!hits.n)return 1;
 if(london&&!replay&&numEdits>=maxEdits())return 0;
 // Share momentum across the whole contacting row, independent of order.
 // Ground friction and wedging in a pile can absorb the remaining speed.
 float loss=(momentum+(loaded?mn(.34f,speed*.085f):.54f)*load)/(vehicle+load);
 if(london&&load<vehicle*.36f)loss=mn(loss,speed*.56f*load/(load+.18f*vehicle));
 float remain=mx(0,speed-loss);
 if(remain<(london&&load<vehicle*.36f?.002f:.045f))remain=0;
 if(speed<.35f&&remain==0)return 0;
 if(pushed)*pushed=true;
 bool woke=false;
 for(int j=0;j<hits.n;j++){
  auto& hit=hits[j];auto& b=Phys::bodies[hit.id];
  float sign=hit.offset<0?-1.f:1.f;
  float kick=mn(32,hit.closing*vehicle/(vehicle+load));
  float deflect=clamp(ab(hit.offset)*.55f,.12f,.66f)*sign;
  if(loaded){
   if(LondonParked::car(b))deflect*=.24f;
   else if(b.mass<.24f)deflect*=1.25f;
   kick/=__builtin_sqrtf(1.f+deflect*deflect);
  }
  b.v+=dir*kick+side*(deflect*kick);
  if(!loaded||!LondonParked::car(b))b.v.y+=mn(2.25f,.135f*kick)/(1+b.mass);
  b.spin+=clamp(-deflect*kick,-4,4);
  if(london)b.sweptAt=Phys::frame+1;
  Phys::changed06(hit.id);woke|=b.asleep;b.asleep=false;b.rest=b.quiet=b.friction=0;b.anchor=-1;
 }
 if(woke)Phys::updateCounts();
 return remain/speed;
}
// 1 accepts translation, 0 rests against a pile, -1 is a hard contact.
int motorAdvance(V foot,V& motion,float dt){
 bool loose=false;Road::barrier06=4096u;
 if(Road::blocked(foot,user.yaw,false,&loose))return -1;
 if(!loose&&(!streetMode||!Road::streetNearRubble(foot,user.yaw)))return 1;
 // At the save limit, a nearby pile is not necessarily in our path.
 // Bell can still query a separating sweep without changing the world.
 bool bell=streetMode&&(mapMode||foot.z>4992.f);
 if(replay){user.v=wheelState.tyres.lateral=0;return 0;}
 float speed=mn(100,len(motion)/dt);
 Command cmd={simTick,-8,foot,{motion.x,user.yaw,motion.z},speed,float(motorChoice)};
 bool pushed=false;float damage=0;V point{};
 if(bell){
  // Record whether the wheels were pulling at contact. Replay never samples live controls.
  bool pulling=Road::drivePower>.12f&&speed>.012f;
  cmd.mode=pulling?(funCarMode&&user.grounded?4:3):2;
  cmd.d.y=atan2f(sinf(user.yaw),cosf(user.yaw));
 }
 if(!bell)cmd.mode=streetMode?5:9;
 bool filtered=false;
 float fraction=bell?Road::streetPlough(cmd,&pushed,damage,point,&filtered):motorPush(cmd,&pushed);
 if(filtered)cmd.mode+=4;
 if(pushed)edits[numEdits++]=cmd;
 if(!streetMode&&pushed&&Road::londonLoad>0){
  // Reuse Bell's short contact-energy window. A carried brick which
  // already matches the vehicle speed adds no further damage.
  damage=mn(speed*.68f,(1-fraction)*speed);
  point=Road::londonStrike;
 }
 // Record the physical shove before releasing any damaged panel. A row of
 // fragments swept in several substeps is one blow to the suspension.
 // Several small blows along a row of bricks can buckle the same seam.
 // Integrate their energy over a short contact, excluding gentle rolls,
 // carried loads, and the idle pushes that support a resting fragment.
 if((bell||!streetMode)&&pushed&&damage>=.47f&&speed>2&&simTick>=Road::nextRubbleStrike){
  int sign=user.v<0?-1:1;
  int elapsed=simTick-Road::workTick;
  if(sign!=Road::workDirection||elapsed>16||elapsed<0)Road::rubbleWork=0;
  else for(int i=0;i<elapsed;i++)Road::rubbleWork*=.90f;
  Road::workTick=simTick;Road::workDirection=sign;
  Road::rubbleWork+=damage*damage;
  damage=mx(damage,mn(6.f,__builtin_sqrtf(Road::rubbleWork)));
 }
 if((bell||!streetMode)&&pushed&&damage>=2.46f&&simTick>=Road::nextRubbleStrike&&numEdits<maxEdits()){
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
   if(streetMode)release06(p,f,event==Cars06::FireExploded?17.f:3.f,t.mesh,mask,t.rgb);
   else{
    int type=Coach::streetType(t.mesh);
    CarCuts::LondonShell owner(type,true);
    U keep=event==Cars06::FireExploded?0x3fffffu:0xffc00u;
    mask=Coach::Street::live(type).available&keep&~CarCuts::past[type].off;
    state.panel.missing=CarCuts::past[type].off|mask;
    CarCuts::sever(type,p,f,event==Cars06::FireExploded?17.f:3.f,mask);
   }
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
 grip(a,t,p,f,right);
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
 power*=1-.47f*(streetMode?CarCuts::past:CarCuts::londonPast)[Coach::streetType(t.mesh)].engine;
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
    if(streetMode&&funCarMode)drive*=1+1.33f*load*smooth(.24f,.85f,ab(command));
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
 drivePower=streetMode&&!state.panel.disabled&&!parking?command*(user.v<0?-1:1):0;
 if(design!=Cars06::Bicycle)Audio::streetTyres(motion,mx(ab(a.lateral),a.skid[1]*speed*.57f),
      state.panel.disabled?0:ab(command),mx(a.pedal,a.hand),mass(t.mesh),
      {bool(state.panel.disabled),user.v<-.24f,sport,!user.grounded,carCab06&&!Cars06::bike(t.mesh)});
 if(mapMode)Handling::follow(dt);
 f=forward(user.yaw);return f*user.v+V{-f.z,0,f.x}*a.lateral;
}

#include "street_ride.inc"
void motorImpact(V p,float speed){
 if(!streetMode&&!replay&&ab(speed)>4.f)Actors::LondonFlee::alarm(p,14.f);
 V f=forward(user.yaw),r={-f.z,0,f.x};
 V q=p-user.eye;
 auto& spec=Road::spec(motorChoice);
 const auto& kit=Coach::Street::plan(spec.mesh);
 CarCuts::LondonShell owner(Coach::streetType(spec.mesh),!streetMode);
 V at=Road::hullZone>=0?Road::hullLocal:V{dot(q,f),q.y+1.132f,dot(q,r)};
 if(!streetMode&&Road::hullZone<0){
  // London can report the centre of a broad wall or parked-car face.
  // Locate the bumper on our own shell, including its current heave.
  at.x=clamp(at.x,-kit.l,kit.l);at.z=clamp(at.z,-kit.w,kit.w);
  at.y-=wheelState.tyres.heave+at.x*wheelState.pitch+at.z*wheelState.tyres.lean;
  if(ab(at.x)<kit.l-.37f&&ab(at.z)<kit.w*.73f)at.x=speed>0?kit.l:-kit.l;
  at.y=clamp(at.y,.28f,ab(at.x)>kit.l-.37f?kit.belt:kit.roof);
 }
 auto& panel=wheelState.panel;
 bool disabled=panel.disabled;
 float fireBefore=panel.fire,fuelBefore=panel.fuel;
 U previous=panel.missing;
 CarCuts::hit(panel,spec.mesh,user.eye-V{0,1.132f,0},f,at,speed,false,
              Road::hullOverhead,Road::hullLip,Road::hullSpan,streetMode&&funCarMode);
 U loss=panel.missing&~previous;
 if(panel.fire>fireBefore&&fireBefore<=0)notice("Engine fire   V to get out");
 else if(panel.fuel>.22f&&fuelBefore<=.22f)notice("Fuel leak");
 else if(panel.disabled&&!disabled)notice("Engine out   V to leave");
 V impact=user.eye+f*at.x+r*at.z+V{0,at.y-1.12f,0};
 if(!streetMode)Audio::streetCarImpact(impact,ab(speed),ab(wheelState.tyres.lateral),Road::barrier06,Road::mass(spec.mesh));
 // On a map one blow throws its bits once, however many steps it lasts.
 static int thrown;const bool fresh=!mapMode||simTick<thrown||simTick-thrown>14;if(fresh)thrown=simTick;
 if(fresh)puff({impact,clamp(.028f*ab(speed),.32f,1),0xb1b8be,4});
 if(fresh&&ab(speed)>16)puff({impact-f*(speed>0?.63f:-.63f)+V{0,.41f,0},.52f,0x85afc8,5});
 if(loss&0xffc00u)puff({impact,.46f,0x9fc4d4,5});   // window glass went
}
#include "street_driving.inc"
// Spend the normal component on material actually removed. A surviving
// bearing arrests that component even if nearby cladding was torn away.
// Subsequent sweeps must still clear all remaining piers and loose bodies.
static V londonCrash(const Road::Contact& h,V velocity,V n,float inward,int pass){
 using namespace Road;
 V tangent=velocity-n*inward;
 float along=len(tangent);
 if(along>.001f)tangent=tangent*mx(0,1.f-.16f*inward/along);
 float weight=mass(spec(motorChoice).mesh);
 float root=__builtin_sqrtf(weight);
 bool post=(h.flags&256u)!=0;
 U m=h.flags&255u;
 bool light=(h.flags&1024u)||m==5||m==6||m==7;
 bool fixed=h.row<0||h.row>=nbox||Phys::Patch::immune(h.row);
 float threshold=(post?8.2f:m==5?2.8f:light?3.7f:6.4f)/__builtin_sqrtf(root);
 float left=0,stress=inward;
 if(!fixed&&inward>threshold&&!replay&&numEdits<maxEdits()-7){
  // Smaller cuts after breakthrough pay only for additional material.
  float cap=post?.61f:pass?1.24f:light?1.94f:2.26f;
  float radius=mn(cap,.53f+.079f*inward*mn(1.6f,root));
  int hit=execute({simTick,0,h.point,velocity,radius,.66f,5},true);
  auto loss=Phys::lastDamage;
  if(hit&&loss.rows&&!post&&!(loss.posts&&loss.work>3.f*weight)){
   float resistance=Phys::hardnessForFlags(h.flags);
   float spent=(.45f+1.12f*resistance+.74f*loss.work+1.54f*loss.posts)/root;
   spent=mn(inward,mx(spent,inward*(light?.045f:.095f)));
   left=inward-spent;
   stress=mn(inward,spent*1.17f+inward*(light?.20f:.43f));
  }
  if(isTest&&opt("--london-drive"))
   logline("LONDON RAM row=%d inward=%.3f rows=%d work=%.3f posts=%d carry=%.3f",h.row,inward,loss.rows,loss.work,loss.posts,left);
 }
 if((!pass||!left)&&inward>2.5f&&!replay&&numEdits<maxEdits()-4){
  barrier06=h.flags;
  motorImpact(h.point,(user.v<0?-1.f:1.f)*mn(60.f,stress));
 }
 V after=tangent+n*left;
 if(inward>1.95f)transfer(velocity,after,h.point-user.eye);
 return after;
}
// London parking slots do not have a cruising route. Push a contacted
// car only into verified room, never through a wall, another car or rubble.
static bool londonShove(int id,V shift,int* otherCar=nullptr){
 using namespace Actors;
 auto& a=states[id];U k=seeds[id].kind;
 if(a.hidden||!a.parked||!dents[id].count||len(shift)>.161f)return false;
 Phys::Basis basis={a.dir,{0,1,0},Road::sideOf(a.dir)};
 V h={halfLength(k),shellHeight(k)*.5f-.13f,halfWidth(k)};
 V c=a.p+shift+V{0,h.y+.26f,0},extent=basis.extent(h);
 bool blocked=Flight::wreckOverlap(c,extent);
 auto solid=[&](V p,const Phys::Basis& r,V half){
  V n;float depth;
  return Phys::intersect(p-c,r,half,basis,h,n,depth)&&depth>.001f;
 };
 Phys::soilQuery(c,extent,[&](int,const Box& b){
  if(b.p.y+b.s.y*.5f>a.p.y+londonClimb&&solid(b.p,Phys::flat,b.s*.5f))blocked=true;
 });
 query(c,extent,[&](int row){
  const auto& b=boxes[row];
  if(!(b.flags&16384)&&(b.flags&255)!=8&&!Terrain::ignore(row)&&
     ((b.flags&256)||b.p.y+b.s.y*.5f>a.p.y+londonClimb)&&solid(b.p,Phys::flat,b.s*.5f))blocked=true;
 });
 if(blocked||Road::visitBodies(c,extent,[&](int,Phys::Rigid& b){
  for(int i=b.first;i>=0;i=Phys::parts[i].next){
   auto& part=Phys::parts[i];V p=Phys::world(b,part);
   if(!solid(p,b.r,part.h))continue;
   // Detached panels begin within their donor's envelope. Permit the
   // car to move clear, but never deepen contact or cross another body.
   if(b.vehicle&&b.chip&&!b.pinned){
    V n;float oldDepth,depth;
    if(Phys::intersect(p-c+shift,b.r,part.h,basis,h,n,oldDepth)&&
       Phys::intersect(p-c,b.r,part.h,basis,h,n,depth)&&depth<=oldDepth+.0001f)continue;
   }
   if(isTest&&opt("--london-drive"))logline("LONDON SHOVE blocked actor=%d rigid=%d/%d mass=%.4f p=%.3f/%.3f/%.3f shift=%.3f/%.3f",id,int(b.vehicle),int(b.chip),b.mass,p.x-a.p.x,p.y-a.p.y,p.z-a.p.z,shift.x,shift.z);
   return true;
  }
  return false;
 }))return false;
 for(int j=0;j<nNear;j++){
  int other=neighbours[j];auto& b=states[other];U mesh=seeds[other].kind;
  if(other==id||b.hidden||mesh>=12||mesh==4)continue;
  float height=shellHeight(mesh)*.5f;
  if(solid(b.p+V{0,height,0},{b.dir,{0,1,0},Road::sideOf(b.dir)},{halfLength(mesh),height,halfWidth(mesh)})){
   if(otherCar)*otherCar=other;
   return false;
  }
 }
 a.p+=shift;a.stride+=dot(shift,a.dir);dents[id].check=true;
 return true;
}
static V londonVelocity(const Actors::State& a){
 return a.moving?(a.parked?Road::parkedVelocity(a):a.dir*a.speed):V{};
}
static void londonCoast(Actors::State& a,V v){
 a.parked=true;a.moving=len(v)>.015f;a.dwell=Actors::clockTime;
 Road::giveVelocity(a,a.moving?v:V{});
}
// A shunted car can strike the next vehicle in the queue. Apply one
// inelastic normal impulse to both bodies. Recheck the clearance next
// tick, never recursively translate an entire queue through a barrier.
static V londonChain(int first,int second,V v){
 using namespace Actors;
 auto& a=states[first];auto& b=states[second];
 V rel=b.p-a.p;rel.y=0;
 if(a.hidden||b.hidden||len(rel)<.1f||replay||numEdits>maxEdits()-8)return {};
 V n=norm(rel),other=londonVelocity(b);
 float closing=dot(v-other,n);
 if(closing<.13f)return {};
 float ma=Road::mass(seeds[first].kind),mb=Road::mass(seeds[second].kind);
 float impulse=closing*ma/(ma+mb);
 auto hit=[&](int id,V direction,float amount){
  U k=seeds[id].kind;
  V side=Road::sideOf(states[id].dir);
  float along=dot(direction,states[id].dir),across=dot(direction,side);
  float reach=mn(halfLength(k)/mx(.01f,ab(along)),halfWidth(k)/mx(.01f,ab(across)));
  V q={reach*along,.56f,reach*across};
  execute({simTick,-100-id,q,direction,clamp(amount*.31f,.1f,10)},true);
 };
 if(closing>2.6f)hit(first,n,closing-impulse);
 if(closing>2.6f||!dents[second].count)hit(second,-n,impulse);
 londonCoast(b,other+n*impulse);
 V next=v-n*(closing-impulse);
 return dot(next,v)>0?next:V{};
}
// A disabled engine cannot absorb body momentum. Carry the impulse in the same
// velocity fields that the street-mode solver and the save already use.
// The contact substeps have already moved the struck car on the hit tick.
static void londonSlideCars(float dt){
 using namespace Actors;
 for(int k=0;k<nNear;k++){
  int id=neighbours[k];if(id>=Passage::berth)continue;
  auto& a=states[id];
  if(!a.parked||a.hidden||!a.moving||!dents[id].count)continue;
  V v=Road::parkedVelocity(a);float speed=len(v);
  if(speed>.05f&&a.dwell!=clockTime&&dents[id].drop<=0){
   int n=1+int(speed*dt/.145f);V delta=v*(dt/n);
   for(int j=0;j<n;j++){
    if(user.mode==2&&dot(delta,a.p-user.eye)<0&&sq(a.p-user.eye)<64){speed=0;break;}
    int other=-1;
    if(!londonShove(id,delta,&other)){
     v=other>=0?londonChain(id,other,v):V{};
     speed=len(v);break;
    }
   }
  }
  float drag=dt*(5.8f+.15f*speed);
  a.moving=speed>drag+.05f;
  Road::giveVelocity(a,a.moving?v*(1.f-drag/speed):V{});
 }
}
static bool londonDriveStep(V& dx,float dt){
 using namespace Road;
 int shoved[4],shovedCount=0;
 for(int pass=0;pass<4&&len(dx)>.000001f;pass++){
  V foot=user.eye-V{0,1.12f,0};
  int result=motorAdvance(foot+dx,dx,dt);
  if(result>=0){if(result)user.eye+=dx;return result!=0;}
  Contact h=sweep;
  V velocity=dx/dt,n=h.toward;
  n.y=0;n=len(n)>.01f?norm(n):norm(dx);
  float inward=mx(0,dot(velocity,n));
  V slide=velocity-n*inward;
  if(h.row>=0&&LondonParked::release(h.row,h.point,inward)){
   if(inward>4.5f&&numEdits<maxEdits()-3)motorImpact(h.point,(user.v>=0?1.f:-1.f)*mn(50,inward));
   continue;
  }
  if(h.car>=0){
   int id=h.car;auto& a=Actors::states[id];U type=Actors::seeds[id].kind;
   // A second panel can protrude after a dent. Keep the transferred
   // velocity, but never apply another translation to this car this step.
   for(int j=0;j<shovedCount;j++)if(shoved[j]==id){
    float lo=0,hi=1;
    for(int test=0;test<6;test++){
     float k=.5f*(lo+hi);
     if(motorSideContact(foot+dx*k,user.yaw))hi=k;else lo=k;
    }
    V leg=dx*lo;
    if(lo>0&&motorAdvance(foot+leg,leg,dt)>0)user.eye+=leg;
    return false;
   }
   V flank=sideOf(a.dir),offset=a.p-foot;
   auto basis=axes(user.yaw);U mesh=spec(motorChoice).mesh;
   float across=dot(offset,flank);
   float overlap=Actors::halfWidth(type)+ab(dot(basis.x,flank))*Actors::halfLength(mesh)
                +ab(dot(basis.z,flank))*mx(motorHalf().x,Actors::halfWidth(mesh))-ab(across);
   // Ease a grazing corner outboard. Re-sweep both legs and shorten
   // the tangent to keep the displacement within the current step.
   if(overlap<.42f&&ab(dot(norm(dx),flank))<.32f){
    V away=flank*(across<0?1.f:-1.f);
    V aside=away*mn(mx(.004f,overlap+.003f),len(dx)*.26f);
    if(motorAdvance(foot+aside,aside,dt)>0){
     user.eye+=aside;
     V tangent=dx-flank*dot(dx,flank);
     float room=__builtin_sqrtf(mx(0,dot(dx,dx)-dot(aside,aside)));
     V leg=norm(tangent)*mn(room,len(tangent));
     V base=foot+aside;
     float lo=0,hi=1;
     if(!motorSideContact(base+leg,user.yaw))lo=1;
     else for(int j=0;j<6;j++){
      float k=.5f*(lo+hi);
      if(motorSideContact(base+leg*k,user.yaw))hi=k;else lo=k;
     }
     dx=tangent*.98f;setMotion(dx/dt);
     if(lo>0){
      leg=leg*lo;
      if(motorAdvance(base+leg,leg,dt)>0)user.eye+=leg;
     }
     return true;
    }
   }
   V otherV=londonVelocity(a);
   float toward=dot(otherV,n);
   float closing=mx(0,inward-toward);
   float own=mass(mesh),other=mass(type);
   float shared=clamp(inward-closing*other/(own+other),0,inward);
   bool nudge=!Actors::dents[id].count&&closing>.12f;
   bool strike=closing>3.25f;
   if((strike||nudge)&&!replay&&numEdits<maxEdits()-7){
    V local=Actors::localHit(id,h.point);
    float delta=closing*own/(own+other);
    execute({simTick,-100-id,local,n,clamp(.32f*delta,.1f,10)},true);
    if(strike)motorImpact(h.point,(user.v>=0?1.f:-1.f)*mn(50,1.63f*(closing-delta)));
    if(Actors::dents[id].count){
     V pushed=otherV+n*delta;
     // Do not send an oncoming vehicle through the driver's bumper.
     if(dot(pushed,n)<0)pushed-=n*dot(pushed,n);
     londonCoast(a,pushed);
    }
   }
   int otherCar=-1;
   if(a.parked&&!replay&&shared>.01f&&londonShove(id,n*(shared*dt),&otherCar)){
    // Keep the momentum already transferred on earlier substeps.
    // Applying the full stationary mass again here caused instant stops.
    shoved[shovedCount++]=id;
    float carry=mx(toward,shared);
    londonCoast(a,otherV+n*(carry-toward));
    slide+=n*shared;
   }
   else if(otherCar>=0){
    V next=londonChain(id,otherCar,otherV+n*(shared-toward));
    londonCoast(a,next);
    slide+=n*clamp(dot(next,n),0,shared);
    shoved[shovedCount++]=id;
   }
   else if(!a.parked&&toward>0)slide+=n*mn(inward,toward);
   if(isTest&&opt("--london-drive"))logline("DRIVE CONTACT pass=%d normal=%.2f toward=%.2f share=%.3f final=%.3f",pass,inward,toward,shared,len(slide));
   if(!pass&&closing>1.95f)transfer(velocity,slide,h.point-user.eye);
   setMotion(slide);dx=slide*dt;
   // A route-controlled vehicle moves on its own tick. Never advance
   // into its current hull even when the two speeds already match.
   if(!a.parked&&toward>0)return false;
  }else{
   if(inward<.0001f){setMotion({});return false;}
   V after=londonCrash(h,velocity,n,inward,pass);
   if(len(after)<.075f){setMotion({});return false;}
   setMotion(after);dx=after*dt;
  }
 }
 return false;
}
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
  if(Actors::sq(rel)>92||a.hidden||Actors::riding==i)continue;
  U kind=Actors::seeds[i].kind;
  if(streetMode&&Actors::dents[i].missing==Coach::shells[Coach::type06(kind)].available)continue;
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
   user.v=streetMode&&ab(speed)>1?-speed*.19f:0;
  }
  return true;
 }
 return false;
}
void motorBody(int choice,V ground,float yaw,DriveState* d){
 const auto& t=Road::spec(choice);
 V f=forward(yaw);
 if(!streetMode){
  // Traffic uses the untouched kit. Only the player submits a live cut
  // mesh, with the same wheel paths, material passes and scars as Bell.
  const auto& plan=Coach::Street::plan(t.mesh);
  int type=Coach::streetType(t.mesh);
  CarCuts::LondonShell owner(type,true);
  auto& active=Coach::Street::Cells::bank[type];
  auto& bell=CarCuts::londonCells[type]; // swapped out during this scope
  // Bell's pass clears its dirty bit after restoring its own GPU mesh.
  // Restore our mesh once on return and after each real geometry edit.
  if(!bell.dirty)active.dirty=true;
  if(active.dirty){
   Coach::Street::flushCuts();
   bell.dirty=true;
  }
  U paint=d&&Actors::londonDriver>=0?Actors::colour06(Actors::seeds[Actors::londonDriver]):plan.colour;
  Coach::Instance inst{ground,f.x,f.z,float(paint)};
  inst.pad[1]=plan.l/2.35f;inst.pad[2]=active.changed?-1.f:Coach::belt06(type);
  if(d){
   auto& a=d->tyres;auto& panel=d->panel;
   inst.p.y+=a.heave;inst.tilt=d->pitch;inst.bank=a.lean;inst.turn=d->steer;
   inst.brake=float(a.pedal>.035f||a.hand>.13f);
   inst.pad[0]=float(panel.missing);inst.crumple=Cars06::packCrumple(panel.crumple);
   for(int i=0;i<4;i++){inst.paths[i]=a.travel[i];inst.offsets[i]=a.offset[i];}
   int n=panel.count<5?panel.count:5;
   inst.count=float(n+16*(panel.exploded?15:int(mn(14.f,panel.wear*15.f+.5f)))+256*int(panel.fire*15.f+.5f));
   for(int i=0;i<n;i++){
    auto& hit=panel.dent[i];V q=hit.centre;
    inst.hits[i]={{q.z,q.y,-q.x},hit.radius};
   }
  }
  Coach::cars[type].batch[0].add(inst);++Coach::submittedCars;
  if(mapMode&&d&&!d->panel.disabled){const V at=Coach::Street::lampAt[Cars06::slotModel[type-18]];if(at.x>0)Render::GPU::beam(inst.p,f,at,inst.brake>.5f);}
  return;
 }
 Actors::Model model={ground,f,{-f.z,0,f.x},atan2f(-f.z,f.x)};
 Actors::Seed src={0,t.mesh,t.rgb,931u,0};
 Actors::State state={};
 if(d){
  auto& a=d->tyres;
  model.damage=&d->panel;model.pitch=d->pitch;model.steer=d->steer;
  model.r.y=a.lean;model.p.y+=a.heave;
  model.travel=a.travel;model.offset=a.offset;
  if(Cars06::bike(t.mesh)&&!carCab06&&!d->panel.disabled)Actors::havenDriver(model,t.mesh,d->distance);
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
 if(cityFleet()){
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
  bool local=streetMode&&i>=Actors::nRoad&&i<Actors::nRoad+Actors::streetCars;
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
 Actors::londonDriver=-1;
 if(!streetMode&&user.mode==2)for(int i=0;i<Actors::Passage::berth;i++){
  auto& a=Actors::states[i];
  if(a.parked&&a.hidden&&a.stride==-1.f&&Actors::seeds[i].kind==Road::spec(motorChoice).mesh){Actors::londonDriver=i;break;}
 }
 // Input drives before the first post-load Actors::update. Prime the
 // collision list now, including the second seat's potential location.
 if(cityFleet()&&streetMode&&Actors::streetInstalled){
  Actors::nNear=0;Actors::observer=user.eye;
  for(int j=0;j<Actors::streetCars;j++)Actors::neighbours[Actors::nNear++]=Actors::nRoad+j;
 }else if(!streetMode&&Actors::states){
  using namespace Actors;
  nNear=0;observer=user.eye;
  for(int i=firstCar();i<endCars();i++)if(sq(states[i].p-user.eye)<140.f*140.f||
   (secondView&&sq(states[i].p-Actors::guest)<140.f*140.f))neighbours[nNear++]=i;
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
  if(Actors::oldPopulation&&entry.id>=Actors::reserveStart()){
   if(entry.id>=Actors::nCars-Actors::reserveCars)return false;
   entry.id+=Actors::reserveCars;
  }
  if(U(entry.id)>=U(Actors::nCars)||(j&&entry.id<=damagedState[j-1].id)||!motorValid(entry.damage))return false;
  U route=Actors::seeds[entry.id].route;
  auto& l=Actors::lanes[route];auto& a=entry.state;
  bool water=entry.id>=Actors::Passage::berth;
  bool traffic=cityFleet()&&entry.id>=Actors::nRoad&&entry.id<Actors::nRoad+Actors::streetCars;
  float limit=traffic&&mapMode?20000.f:traffic?HavenTraffic::travelLimit(entry.id-Actors::nRoad):water?Actors::Passage::lanes[Actors::Passage::boats[entry.id-Actors::Passage::berth].lane].length:Actors::routes[route].duration;
  if(!(((mapMode&&traffic&&a.light<=World::head.lanes&&a.bay<(Rail::mine(WorldTraffic::role[entry.id-Actors::nRoad])?256u:8u))||(a.light<=l.nLights&&a.bay<=(water?3u:l.nBays)))&&a.t>=0&&a.t<=limit&&Actors::sq(a.p)<2.8e8f&&
       Actors::sq(a.dir)<1.01f&&a.sign==1&&ab(a.speed)<200&&ab(a.cruise)<200&&ab(a.stamp)<110000&&ab(a.hold)<110000&&
       ab(a.check)<110000&&ab(a.dwell)<110000&&ab(a.stride)<1.e7f))return false;
 }
 // The first city release patched only the original 124 street slots.
 // Its remaining population entries contain inactive London parking poses.
 // Fill only the new slots a compatible older record did not supply.
 if(merseyMode){
  U next=0;
  for(int slot=Cars06::originalSlots;slot<Actors::streetCars;slot++){
   int id=Actors::nRoad+slot;
   while(next<savedCount&&damagedState[next].id<id)++next;
   auto* patch=next<savedCount&&damagedState[next].id==id?damagedState+next:nullptr;
   if(patch&&patch->state.p.z>4992.f)continue;
   auto& a=Transit06::population[id];HavenTraffic::place(slot,a);a.stamp=Transit06::saved.time;
   if(patch)*patch={id,a,{}};
  }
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
