// Fixed-step tyre, brake, suspension and steering model from Godot 1.9.3
// road_dynamics.gd. Local forward and right are positive. Native yaw grows
// clockwise, hence lateral velocity is the negative of the original slip.
namespace Road {
constexpr int choices=9;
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
static const Type& spec(int i){return specs[U(i)<choices?i:0];}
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
static void clear(){hasWitness=false;track.n=track.cursor=track.smokeAt=0;}
// Resolve all four tyre supports in one static query, then include moving
// pieces and the tops of deformed soil spans. A wheel in air has no grip.
static void grip(Axles& a,const Type& t,V p,V f,V right){
 V h{};int row[4];float highest=-1000;
 for(int i=0;i<4;i++){
  V off=f*(i<2?t.front:-t.rear)+right*((i&1)?t.track:-t.track);
  h=Phys::most(h,Phys::mag(off));a.foot[i]=p+off;
  a.height[i]=-1000;row[i]=-1;
 }
 h.y=1.15f;h.x+=.003f;h.z+=.003f;
 query(p+V{0,-.87f,0},h,[&](int j){
  auto& b=boxes[j];if(b.flags&16384)return;
  float y=b.p.y+b.s.y*.5f;
  if(y>p.y+.28f&&!Terrain::ignore(j))return;
  for(int i=0;i<4;i++){
   V v=a.foot[i]-b.p;
   if(ab(v.x)>.5f*b.s.x||ab(v.z)>.5f*b.s.z)continue;
   float top=Terrain::topAt(j,a.foot[i]);
   if(top>p.y+.28f||top<=a.height[i])continue;
   a.height[i]=top;row[i]=j;
  }
 });
 for(int i=0;i<4;i++){
  V q=a.foot[i]+V{0,.28f,0};
  if(Phys::pieces){
   float top=Phys::floor(q,2.3f);
   if(top>a.height[i]){a.height[i]=top;row[i]=-2;}
  }
  highest=mx(highest,a.height[i]);
 }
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
void motorReset(){
 driveLookYaw=driveLookPitch=0;
 wheelState={};wheelState.choice=motorChoice;
 Road::clear();
}
static V vehicleHalf(int choice){
 U body=Road::spec(choice).mesh;
 return body==1?V{1.27f,2.08f,1.27f}:body==3?V{1.04f,1.27f,1.04f}:body==8?V{1.015f,.906f,1.015f}:V{.94f,.585f,.94f};
}
V motorHalf(){return vehicleHalf(motorChoice);}
float motorNose(){
 U m=Road::spec(motorChoice).mesh;return m==1?3.97f:m==3?1.48f:1.f;
}
namespace Road {
// One oriented hull for the body including the back corners. Test both the
// proposed and the previous pose so a vehicle can reverse clear of debris
// newly dropped against it. A movement deeper into that debris still stops.
static Phys::Basis axes(float yaw){
 V f=forward(yaw);return {f,{0,1,0},{-f.z,0,f.x}};
}
// Only loose, detached rubble can yield. Placement, steering and clearance
// probes still see every part and never modify a body.
static bool movable(const Phys::Rigid& b){
 return !b.core&&!b.pinned&&b.mass<4.5f&&len(b.half)<2.65f;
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
static bool blocked(V foot,float yaw,bool placement,bool* loose=nullptr){
 const auto& t=spec(motorChoice);auto basis=axes(yaw),oldBasis=axes(user.yaw);
 float l=Actors::halfLength(t.mesh),w=mx(motorHalf().x,Actors::halfWidth(t.mesh));
 float low=.162f,high=Actors::shellHeight(t.mesh);
 V h{l,.5f*(high-low),w},ext=basis.extent(h);
 V c=foot+V{0,h.y+low,0},old=user.eye+V{0,h.y+low-1.12f,0};
 auto blockedBy=[&](V p,const Phys::Basis& orient,V half){
  V n{};float depth;
  if(!Phys::intersect(p-c,orient,half,basis,h,n,depth)||depth<=.001f)return false;
  if(!placement){
   float before;
   if(Phys::intersect(p-old,orient,half,oldBasis,h,n,before)&&before>0&&depth<=before+.0001f)return false;
  }
  if(!placement){
   V local=orient.back(c-p);
   witness=p+orient.turn(Phys::least(Phys::most(local,-half),half));
   hasWitness=true;
  }
  return true;
 };
 bool found=false;
 query(c,ext,[&](int row){
  auto& b=boxes[row];if(found||(b.flags&16384)||Terrain::ignore(row))return;
  // A low sill or floor extends under the tyres. Let the suspension
  // follow the surface instead of carving a trench through the room.
  if(!placement&&(b.flags&511)==0&&b.p.y+b.s.y*.5f<=foot.y+.345f)return;
  if(blockedBy(b.p,Phys::flat,b.s*.5f)){barrier06=b.flags;found=true;}
 });
 if(found)return true;
 if(visitBodies(c,ext,[&](int i,Phys::Rigid& body){
  for(int j=body.first;j>=0;j=Phys::parts[j].next){
   auto& part=Phys::parts[j];
   if(!placement&&body.pinned&&body.material==0&&!(boxes[body.base].flags&256)&&body.p.y+body.ext.y<=foot.y+.345f)continue;
   if(!blockedBy(Phys::world(body,part),body.r,part.h))continue;
   if(!loose||!movable(body)){barrier06=body.pinned?boxes[body.base].flags:4096u;return true;}
   *loose=true;break;
  }
  return false;
 }))return true;
 // The traffic contact routine handles the leading face and applies panel
 // damage. Include the rest of the vehicle when turning or pulling away.
 for(int k=0;k<Actors::nNear;k++){
  int id=Actors::neighbours[k];
  auto& a=Actors::states[id];if(a.hidden||Actors::riding==id)continue;
  U type=Actors::seeds[id].kind;if(type>=12||type==4)continue;
  float reach=l+Actors::halfLength(type)+3;
  if(Actors::sq(a.p-c)>reach*reach)continue;
  Phys::Basis other{a.dir,{0,1,0},{-a.dir.z,0,a.dir.x}};
  float height=Actors::shellHeight(type)*.5f;
  if(blockedBy(a.p+V{0,height,0},other,{Actors::halfLength(type),height,Actors::halfWidth(type)}))return true;
 }
 // Terrain and parked airframes have only an axis-aligned overlap API.
 // Refine their broad-phase hits with shorter stations along the chassis.
 if(Terrain::overlap(c,ext)||Flight::wreckOverlap(c,ext)){
  int count=t.mesh==1?7:3;
  V half=basis.extent({h.x/count,h.y,h.z});
  for(int j=0;j<count;j++){
   V p=c+basis.x*(h.x*((2.f*j+1)/count-1));
   if(Terrain::overlap(p,half)||Flight::wreckOverlap(p,half))return true;
  }
 }
 return false;
}
}
// A single replay command describes one committed bumper sweep. Use the
// recorded pose and displacement so loading never depends on the live car.
float motorPush(const Command& cmd,bool* pushed){
 using namespace Road;
 int choice=int(cmd.energy);
 auto& t=spec(choice);auto basis=axes(cmd.d.y);
 V dx={cmd.d.x,0,cmd.d.z},dir=norm(dx),side={-dir.z,0,dir.x};
 float low=.162f,speed=cmd.strength;
 V h={Actors::halfLength(t.mesh),.5f*(Actors::shellHeight(t.mesh)-low),
      mx(vehicleHalf(choice).x,Actors::halfWidth(t.mesh))};
 V c=cmd.p+V{0,h.y+low,0};
 // Mass is in the solver's equivalent volume of concrete.
 float vehicle=t.mesh==1?6.7f:t.mesh==3?2.1f:t.mesh==8?1.68f:.72f;
 struct Hit {int id;float closing,offset;};
 static Phys::Pool<Hit> hits;hits.n=0;
 float load=0,momentum=0;
 visitBodies(c,basis.extent(h),[&](int i,Phys::Rigid& b){
  if(!movable(b))return false;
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
    if(b.chip&&!b.asleep&&b.age<.52f)mass*=.12f+.88f*smooth(.13f,.52f,b.age);
    load+=mass;momentum+=mass*closing;
   }
   break;
  }
  return false;
 });
 if(!hits.n)return 1;
 // Share momentum across the whole contacting row, independent of order.
 // Ground friction and wedging in a pile can absorb the remaining speed.
 float loss=(momentum+.54f*load)/(vehicle+load);
 float remain=mx(0,speed-loss);
 if(remain<.045f)remain=0;
 if(speed<.35f&&remain==0)return 0;
 if(pushed)*pushed=true;
 bool woke=false;
 for(int j=0;j<hits.n;j++){
  auto& hit=hits[j];auto& b=Phys::bodies[hit.id];
  float sign=hit.offset<0?-1.f:1.f;
  float kick=mn(32,hit.closing*vehicle/(vehicle+load));
  float deflect=clamp(ab(hit.offset)*.55f,.12f,.66f)*sign;
  b.v+=dir*kick+side*(deflect*kick);
  b.v.y+=mn(2.25f,.135f*kick)/(1+b.mass);
  b.spin+=clamp(-deflect*kick,-4,4);
  Phys::changed06(hit.id);woke|=b.asleep;b.asleep=false;b.rest=b.quiet=b.friction=0;b.anchor=-1;
 }
 if(woke)Phys::updateCounts();
 return remain/speed;
}
// 1 accepts translation, 0 rests against a pile, -1 is a hard contact.
int motorAdvance(V foot,V& motion,float dt){
 bool loose=false;Road::barrier06=4096u;
 if(Road::blocked(foot,user.yaw,false,&loose))return -1;
 if(!loose)return 1;
 if(replay||numEdits>=8192){user.v=wheelState.tyres.lateral=0;return 0;}
 float speed=mn(100,len(motion)/dt);
 Command cmd={simTick,-8,foot,{motion.x,user.yaw,motion.z},speed,float(motorChoice)};
 bool pushed=false;float fraction=motorPush(cmd,&pushed);
 if(pushed)edits[numEdits++]=cmd;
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
 const bool bus=t.mesh==1,sport=t.mesh==7,rearDrive=sport||t.mesh==11;
 V f=forward(user.yaw),right{-f.z,0,f.x},p=user.eye-V{0,1.132f,0};
 // Cars06: engine fire / fuel leak progression for the driven car. Fire
 // fades power (below), then explodes if fuel is leaking or burns out.
 if(Cars06::enabled&&(state.panel.fire>0||state.panel.fuel>0)){
  bool wasDisabled=state.panel.disabled;
  int event=Actors::stepCarFire06(state.panel,dt);
  if(state.panel.disabled&&!wasDisabled&&event==Cars06::FireNone)
   notice("Engine fire   V to get out");
  if(simTick%3==0&&state.panel.fire>0){
   V nose=p+f*Actors::halfLength(t.mesh)*.72f+V{0,.85f,0};
   puff({nose,.30f+.52f*state.panel.fire,0xf07818,PuffVisualOnly|4u,
         V{0,2.6f+3.2f*state.panel.fire,0}+f*user.v*.3f});
   puff({nose+V{0,.55f,0},.34f+.5f*state.panel.fire,0x2b2926,257,
         V{0,3.4f,0}+f*user.v*.22f});
  }
  if(simTick%9==0&&state.panel.fuel>.22f&&state.panel.fire<=0)
   puff({p-f*Actors::halfLength(t.mesh)*.82f+V{0,.16f,0},.13f,0x191b12,
         PuffVisualOnly|4u,f*user.v*.25f});
  if(event==Cars06::FireExploded||event==Cars06::FireBurnedOut){
   U mask=event==Cars06::FireExploded?Actors::explode06(state.panel,t.mesh)
                                      :Actors::burnOut06(state.panel,t.mesh);
   release06(p,f,event==Cars06::FireExploded?17.f:3.f,t.mesh,mask,t.rgb);
   if(event==Cars06::FireExploded){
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
 if(!boost&&throttle>0)throttle*=1-.23f*smooth(21,37,speed);
 float base=t.front+t.rear;
 if(u>.12f)a.reverse=false;
 if(parking||throttle>=-.03f){
  a.shift=0;if(u>=-.02f)a.reverse=false;
 }else if(!a.reverse){
  a.shift=motion<.12f?a.shift+dt:0;a.reverse=a.shift>=.19f;
 }
 bool braking=(throttle<0&&!a.reverse)||(throttle>0&&u<-.04f);
 a.hand=approach(a.hand,parking?1.f:0.f,dt*(parking?11.f:6.8f));
 a.pedal=approach(a.pedal,braking?ab(throttle):0,dt*(braking?7.4f:11.f));
 float command=braking||parking?0:throttle;
 // Arcade throttle curve: strong initial punch, same full-throttle power.
 if(Cars06::enabled&&command>0)command*=1.22f-.22f*command;
 float high=smooth(23,40,speed);
 float rate=t.response*((side*a.steering<0||ab(side)<ab(a.steering))?1.26f:1.f)*(1+.82f*high);
 if(Cars06::enabled)rate*=1.18f;   // quicker rack, faster counter-steer
 a.steering=approach(a.steering,clamp(side,-1,1),rate*dt);
 float rack=t.lock/(1+.0118f*speed*speed*2.92f/base)+.108f*smooth(7,29,speed);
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
 constexpr float gravity=9.81f;
 float balance=clamp(t.weight-a.accel*t.height/(base*gravity),.245f,.76f);
 a.transfer=clamp(a.sideAccel*t.height/(t.track*gravity),-.73f,.73f);
 float left=.5f+.5f*a.transfer,mu=t.mu*gravity*(1-.105f*a.transfer*a.transfer)*(1+.073f*high);
 for(int i=0;i<4;i++){
  if(state.panel.missing&(1u<<(20+i)))a.grip[i]*=.28f;
  // Lateral weight transfer loads the outside tyres and unloads the inside.
  if(Cars06::enabled)a.grip[i]*=.86f+.28f*((i&1)?1-left:left);
 }
 float cf=mu*balance*(a.grip[0]*left+a.grip[1]*(1-left));
 float cr=mu*(1-balance)*(a.grip[2]*left+a.grip[3]*(1-left));
 float cap=cf+cr;
 float power=state.panel.disabled?0:t.power*(1-.72f*smooth(.25f,1,state.panel.wear)),minimum=bus?-7.f:-11.f;
 if(Cars06::enabled){
  power*=1-.55f*state.panel.fire;                    // fire chokes the engine
  if(state.panel.fuel>.45f)                          // leaking fuel sputters
   power*=.84f+.16f*sinf(simTick*.9f);
 }
 float drive=clamp(command*power*(command>0?1.f:.49f),-.9f*cap,.9f*cap)*(1-a.pedal)*(1-a.hand);
 if(u<minimum&&drive<0)drive=0;
 float service=a.pedal*.98f,tail=v-base*t.weight*a.rate;
 float drag=a.hand*cr*.93f/mx(.02f,__builtin_sqrtf(u*u+tail*tail)),handForce=drag*speed;
 float use=ab(drive)/mx(.01f,cap);
 float frontUse=mx(service,use*(rearDrive?.79f:1.02f)),rearUse=mx(service,use*(rearDrive?1.04f:.87f));
 cf*=__builtin_sqrtf(mx(.083f,1-frontUse*frontUse));
 cr*=__builtin_sqrtf(mx(.083f,1-rearUse*rearUse))*(1-.91f*a.hand);
 float lf=base*(1-t.weight),lr=base*t.weight,norm=mx(4.2f,speed),lock=state.steer;
 float front=lock*clamp(u/4.2f,-1,1)-atan2f(v+lf*a.rate,norm),back=-atan2f(tail,norm);
 float fy=tyre(front,cf,(sport?11.2f:9.8f)*(1+.23f*high));
 // Arcade drift: rear-drive power oversteer and handbrake break the rear
 // loose progressively instead of as an on/off grip cliff.
 float driftGrip=1;
 if(Cars06::enabled){
  float steerLoad=ab(a.steering)*smooth(6,14,speed);
  if(rearDrive&&command>.55f)driftGrip-=.40f*smooth(.55f,1,command)*steerLoad;
  if(a.hand>.35f)driftGrip-=.28f*a.hand*smooth(5,12,speed);
  driftGrip=mx(.40f,driftGrip);
 }
 float rear=tyre(back,cr*1.055f*driftGrip,12.2f)-drag*tail*(1-service);
 float across=fy*cosf(lock),lateral=across+rear;
 float turn=(lf*across-lr*rear)/(base*base*(rearDrive?.245f:.297f));
 float beta=atan2f(v,norm),assist=smooth(.024f,.28f,ab(beta))*(1-(Cars06::enabled?.45f:.84f)*a.hand),sign=u>0?1.f:u<0?-1.f:0.f;
 turn+=(beta*(Cars06::enabled?8.6f:7.6f)*sign-a.rate*2.6f)*assist;
 if(a.steering*v>0&&u>0)turn+=a.steering*6.2f*assist;
 // Handbrake turn-in: rotate toward the steering while the rear is loose.
 if(Cars06::enabled&&u>0)turn+=a.steering*a.hand*smooth(6,16,speed)*2.1f;
 turn+=a.pedal*(1-a.hand)*(beta*4.5f*sign-a.rate*.85f);
 turn-=a.rate*(.66f+.95f*a.pedal+.49f*smooth(17,37,speed));
 float prior=a.rate,previous=u;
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
  float decel=rolling+service*cap+handForce*(1-service);
  u+=dt*(drive-gravity*a.rise-fy*sinf(lock));u=approach(u,0,decel*dt);
  if(braking&&previous*u<0)u=0;
  if(motion<.12f&&(braking||parking))u=v=0;
  a.accel+=((u-previous)/dt-a.accel)*mn(1,dt*10);a.sideAccel+=(lateral-a.sideAccel)*mn(1,dt*10);
 }
 if(previous>=minimum)u=mx(minimum,u);u=mn(u,t.limit);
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
 marks(a,bus);
 // Independent wheel travel and damped chassis response.
 float pitch=a.rise+clamp(a.accel*t.height/base*(Cars06::enabled?.027f:.019f),-.07f,.064f);
 float lean=a.bank+clamp(a.transfer*(Cars06::enabled?.172f:.134f),-.095f,.095f),spring=t.spring;
 a.pitchRate+=dt*((pitch-state.pitch)*spring*spring-(Cars06::enabled?1.30f:1.48f)*spring*a.pitchRate);
 a.leanRate+=dt*((lean-a.lean)*spring*spring-(Cars06::enabled?1.24f:1.4f)*spring*a.leanRate);
 state.pitch+=a.pitchRate*dt;a.lean+=a.leanRate*dt;
 if(user.grounded&&a.sampled){
  a.heave=clamp(a.heave+a.lastY-p.y,-.083f,.12f);
  a.heaveRate-=dt*(a.heave*spring*spring+1.41f*spring*a.heaveRate);a.heave+=dt*a.heaveRate;
 }else a.heave=a.heaveRate=0;
 a.sampled=true;a.lastY=p.y;
 for(int i=0;i<4;i++){
  float side=(i&1)?t.track:-t.track,arm=i<2?t.front:-t.rear;
  float path=(user.v-a.rate*side)*dt;
  if(i<2)path=path*cosf(lock)+(a.lateral+a.rate*arm)*dt*sinf(lock);
  else path*=1-a.hand;
  if(user.grounded)a.travel[i]+=path*(1-.068f*a.pedal);
  a.offset[i]=clamp(clamp(a.height[i]-p.y,-.19f,.19f)-a.heave-arm*state.pitch-side*a.lean,-.16f,.16f);
 }
 state.distance=.5f*(a.travel[0]+a.travel[1]);state.previous=user.v;
 f=forward(user.yaw);return f*user.v+V{-f.z,0,f.x}*a.lateral;
}

void motorImpact(V p,float speed){
 V f=forward(user.yaw),r={-f.z,0,f.x};
 V q=p-user.eye;
 float nose=Actors::halfLength(Road::spec(motorChoice).mesh)-.21f;
 wheelState.tyres.lateral*=.38f;wheelState.tyres.rate*=.66f;
 float along=clamp(dot(q,f),-nose,nose);
 float width=Actors::halfWidth(Road::spec(motorChoice).mesh);
 float side=clamp(dot(q,r),-width,width);
 if(ab(along)<nose-.16f&&ab(side)<width*.73f)along=speed>0?nose:-nose;
 V at={along,clamp(q.y+1.12f,.37f,Actors::shellHeight(Road::spec(motorChoice).mesh)-.08f),side};
 auto& panel=wheelState.panel;
 bool disabled=panel.disabled;
 float fireBefore=panel.fire,fuelBefore=panel.fuel;
 panel.add(at,clamp(.32f+.036f*ab(speed),.45f,1.68f));panel.disabled=disabled;
 auto& spec=Road::spec(motorChoice);
 float strain=ab(speed)*(.74f+ab(speed)*.013f);
 U loss=Actors::tear06(panel,spec.mesh,at,strain);
 release06(user.eye-V{0,1.12f,0},f,speed,spec.mesh,loss,spec.rgb);
 if(panel.fire>fireBefore&&fireBefore<=0)notice("Engine fire   V to get out");
 else if(panel.fuel>.22f&&fuelBefore<=.22f)notice("Fuel leak");
 else if(panel.disabled&&!disabled)notice("Engine out   V to leave");
 V impact=user.eye+f*at.x+r*at.z+V{0,at.y-1.12f,0};
 Audio::cue(Audio::CarCrash,impact,clamp(ab(speed)/27.f,.13f,1));
 puff({impact,clamp(.028f*ab(speed),.32f,1),0xb1b8be,4});
 if(ab(speed)>16)puff({impact-f*(speed>0?.63f:-.63f)+V{0,.41f,0},.52f,0x85afc8,5});
 if(loss&0xffc00u)puff({impact,.46f,0x9fc4d4,5});   // window glass went
}
void driveCrash(V p,float speed){
 float v=ab(speed);U barrier=Road::barrier06;
 bool rigid=barrier&(256u|4096u);
 float armour=Actors::toughness06(Road::spec(motorChoice).mesh);
 V d=forward(user.yaw)*(speed>=0?1.f:-1.f);
 user.v=v>1?-speed*.19f:0;
 if(v<=6||replay||numEdits>=8192)return;
 float radius=clamp(v*.19f,.78f,1.91f+mn(1.35f,.015f*v+(armour-135)*.0013f));
 if(rigid)radius=mn(radius,.57f);
 int hit=execute({simTick,0,p,d*v,radius,.66f,v>=12?5:0},true);
 auto loss=Phys::lastDamage;
 if(isTest&&opt("--cinematic06"))logline("RAM tick=%d speed=%.2f hard=%d flags=%x at=%.3f %.3f %.3f radius=%.2f hits=%d rows=%d posts=%d work=%.2f",simTick,speed,rigid,barrier,p.x,p.y,p.z,radius,hit,loss.rows,loss.posts,loss.work);
 motorImpact(p,speed*(rigid?1.32f:1.f));
 if(v<12||rigid||!hit||!loss.rows||wheelState.panel.disabled)return;
 // The next hull sweep checks the actual opening, including any surviving
 // piers and the mass of rubble. Never teleport through the obstacle.
 float carry=clamp(armour/195.f,.68f,3.6f);
 float resistance=Phys::hardness06(barrier);
 float spent=(2.2f+resistance*3.6f+loss.work*.36f+loss.posts*2.1f)/__builtin_sqrtf(carry);
 if(v>spent+2)user.v=(speed>0?1.f:-1.f)*mn(v*.89f,v-spent);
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
  float h=Actors::shellHeight(kind),l=Actors::halfLength(kind),w=Actors::halfWidth(kind);
  if(rel.y-half.y>=h||rel.y+half.y<.14f)continue;
  V q=Actors::localHit(i,mid);
  float along=dot(motion,a.dir),across=motion.z*a.dir.x-motion.x*a.dir.z;
  float pad=half.x;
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
  state.t=d->distance;state.brake=a.pedal>.035f||a.hand>.13f;
 }
 Actors::coach(model,src,state,src.rgb,true,true);
}
void motorPreview(int choice,V ground,float yaw){motorBody(choice,ground,yaw,nullptr);}
void motorDraw(int choice){motorBody(choice,user.eye-V{0,1.12f,0},user.yaw,&wheelState);}

// Traffic reacting to a moving player cannot be reconstructed from building
// commands alone. Keep a sparse final snapshot of damaged traffic, so F9 and
// replay return to the same cars in the same places without saving the fleet.
struct CarPatch {int id;Actors::State state;Actors::Damage damage;};
CarPatch* damagedState;
U savedCount;
#include "transit06.inc"
void motorRemember(){
 Transit06::remember();
 returnCar=wheelState;returnCar.choice=motorChoice;Road::archive=Road::track;
 if(!damagedState)damagedState=make<CarPatch>(Actors::nCars);
 savedCount=0;
 for(int i=0;i<Actors::nCars;i++){
  auto& d=Actors::dents[i];
  if(!d.count&&!d.disabled&&!d.drop&&!d.fire&&!d.fuel)continue;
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
 if(!(returnCar.choice>=0&&returnCar.choice<Road::choices&&ab(returnCar.distance)<1.e7f&&ab(returnCar.steer)<1&&ab(returnCar.pitch)<1&&
      ab(returnCar.previous)<150&&motorValid(returnCar.panel)))return false;
 if(!damagedState)damagedState=make<CarPatch>(Actors::nCars);
 if(savedCount&&!get(file,damagedState,savedCount*sizeof(CarPatch)))return false;
 for(U j=0;j<savedCount;j++){
  auto& entry=damagedState[j];
  if(U(entry.id)>=U(Actors::nCars)||(j&&entry.id<=damagedState[j-1].id)||!motorValid(entry.damage))return false;
  U route=Actors::seeds[entry.id].route;
  auto& l=Actors::lanes[route];auto& a=entry.state;
  bool water=entry.id>=Actors::Passage::berth;
  float limit=water?Actors::Passage::lanes[Actors::Passage::boats[entry.id-Actors::Passage::berth].lane].length:Actors::routes[route].duration;
  if(!(a.light<=l.nLights&&a.bay<=(water?3u:l.nBays)&&a.t>=0&&a.t<=limit&&Actors::sq(a.p)<2.8e8f&&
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
