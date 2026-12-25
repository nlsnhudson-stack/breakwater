// Riding the trains of a Studio map. Walk in through an open door, walk about
// inside, and walk out again at the next stop. The train carries you with it.
namespace Rail {
struct Rider {bool on;int train,car;float x,z,yaw;V eye;int said;};
static Rider rider;static double toldAt;
static const Actors::State& carOf(const Rider& r){return Actors::states[Actors::nRoad+slots[r.train][r.car]];}
static const Coach::Street::Plan& planOf(const Rider& r){return Coach::Street::plan(merseyFirst+slots[r.train][r.car]);}
static bool tube(int k){return World::trains[k].kind!=0;}
static float floorOf(int k){return tube(k)?.78f:1.12f;}
static float doorOf(int k){return tube(k)?3.9f:4.6f;}
constexpr float wideOpen=.7f;
static void aboard(){
 auto& a=carOf(rider);const V r={-a.dir.z,0,a.dir.x};const float yaw=atan2f(a.dir.x,-a.dir.z);
 rider.eye=a.p+a.dir*rider.x+norm(r)*rider.z+V{0,floorOf(rider.train)+1.68f,0};
 float turn=yaw-rider.yaw;turn=atan2f(sinf(turn),cosf(turn));user.yaw+=turn;rider.yaw=yaw;user.eye=rider.eye;
}
static void tell(const char* what,int k){char text[96];auto& a=Actors::states[Actors::nRoad+slots[k][0]];sprintf(text,"%s   %s",what,stopOf(k,target(a.cruise>0?aim(k,a.t,dirOf(a.bay)):a.bay)).name);notice(text);}
static bool enter(int k,int car,float x,float z){
 rider={true,k,car,x,z,0,{},-1};auto& a=carOf(rider);rider.yaw=atan2f(a.dir.x,-a.dir.z);
 user.mode=0;user.v=user.vy=0;user.grounded=false;third06[0]=false;aboard();tell("Next stop",k);return true;
}
// The nearest open doorway of a standing train.
static bool doorway(V eye,float deep,int& k,int& car,float& x,float& z){
 for(k=0;k<count;k++){
  if(!open(k))continue;
  for(car=0;car<int(World::trains[k].cars);car++){
   const int s=slots[k][car];auto& a=Actors::states[Actors::nRoad+s];if(!a.committed||Actors::sq(a.p-eye)>14*14)continue;
   const float w=Coach::Street::plan(merseyFirst+s).w;const V d=eye-a.p;x=d.x*a.dir.x+d.z*a.dir.z;z=d.z*a.dir.x-d.x*a.dir.z;
   const int side=stopOf(k,target(Actors::states[Actors::nRoad+slots[k][0]].bay)).side*(car&&car+1==int(World::trains[k].cars)?-1:1);
   if(z*side>0&&ab(z)<w+deep&&ab(ab(x)-doorOf(k))<wideOpen+.12f&&ab(d.y-1.68f-floorOf(k))<.75f)return true;
  }
 }
 return false;
}
static bool leave(float z){
 auto& a=carOf(rider);const float w=planOf(rider).w;const V r=norm(V{-a.dir.z,0,a.dir.x});V p=a.p+a.dir*rider.x+r*((z<0?-1.f:1.f)*(w+.62f));
 const float y=footing(p+V{0,floorOf(rider.train)+.45f,0},1.4f);if(y<p.y-.3f)return false;
 p.y=y;if(overlap(p+V{0,.93f,0},{.25f,.86f,.25f}))return false;
 user.eye=p+V{0,1.696f,0};user.mode=1;user.grounded=true;user.v=user.vy=0;rider={};return true;
}
static void rideTick(){
 if(!count)return;
 if(rider.on){
  if(user.mode||len(user.eye-rider.eye)>.05f||broken(slots[rider.train][rider.car])){
   if(!user.mode&&len(user.eye-rider.eye)<=.05f){user.mode=1;user.grounded=false;notice("The train has been wrecked");}rider={};return;}
  aboard();auto& a=Actors::states[Actors::nRoad+slots[rider.train][0]];const int now=a.cruise>0?-2:target(a.bay);
  if(now!=rider.said){if(now==-2){char text[64];sprintf(text,"%s",stopOf(rider.train,target(a.bay)).name);notice(text);}else tell("Next stop",rider.train);rider.said=now;}
  return;
 }
 if(user.mode!=1||!user.grounded)return;
 int k,car;float x,z;if(doorway(user.eye,.36f,k,car,x,z)){const float w=Coach::Street::plan(merseyFirst+slots[k][car]).w;enter(k,car,x,(z<0?-1.f:1.f)*(w-.5f));return;}
 // On a platform: when the next one is due.
 if(simTick%60||now()<toldAt)return;
 for(k=0;k<count;k++)for(U i=0;i<lineOf(k).stops;i++){
  auto& stop=stopOf(k,int(i));const V p=at(lineOf(k),stop.s);if(Actors::sq(p-user.eye)>55*55||ab(user.eye.y-p.y-2.8f)>1.3f)continue;
  const V d=user.eye-p,f=norm(at(lineOf(k),stop.s+1)-p);const float across=(d.z*f.x-d.x*f.z)*stop.side;if(across<1||across>8||ab(dot(d,f))>span(k)*.5f+12)continue;
  float best=1e9f;for(int j=0;j<count;j++)if(World::trains[j].line==World::trains[k].line)best=mn(best,due(j,int(i)));
  if(best<900){char text[96];sprintf(text,"%s   /   Next train %d s",stop.name,int(best));notice(text);toldAt=now()+7;}return;
 }
}
// Thrown clear of the line.
static void struck(V side,V f,float speed){
 fallMotion06[0]=side*5.5f+f*mn(14.f,speed);user.vy=4.2f;user.grounded=false;lastFallEye06[0]=user.eye;notice("Mind the train");
}
static bool rideInput(float dt){
 if(!count)return false;
 if(rider.on&&(user.mode||len(user.eye-rider.eye)>.05f))rider={};
 const bool use=pressed['V']||tap(32768);
 if(!rider.on){
  if(!use||user.mode!=1)return false;int k,car;float x,z;
  if(doorway(user.eye,2.6f,k,car,x,z)){const float w=Coach::Street::plan(merseyFirst+slots[k][car]).w;return enter(k,car,(x<0?-1.f:1.f)*doorOf(k),(z<0?-1.f:1.f)*(w-.5f));}
  return false;
 }
 if(pressed['F']){rider={};notice("Free flight");return true;}
 user.yaw+=dragX*.0036f*sensitivity+dt*(2.f*(!split)*(keys[39]-keys[37])+2.68f*axisPad(pad.rx));
 user.pitch=clamp(user.pitch+(-dragY*.0036f*sensitivity+dt*2.68f*axisPad(pad.ry))*(invertLook?-1.f:1.f)+dt*1.67f*(!split)*(keys[38]-keys[40]),-1.53f,1.53f);
 const float ahead=clamp(keys['W']-keys['S']+axisPad(pad.ly),-1,1),side=clamp(keys['D']-keys['A']+axisPad(pad.lx),-1,1);
 auto& a=carOf(rider);const V f=forward(user.yaw),wish=(f*ahead+V{-f.z,0,f.x}*side)*(dt*2.6f);
 const float l=planOf(rider).l,w=planOf(rider).w,door=doorOf(rider.train);const int cars=int(World::trains[rider.train].cars);const bool back=rider.car&&rider.car+1==cars,front=!rider.car;
 float x=rider.x+wish.x*a.dir.x+wish.z*a.dir.z,z=rider.z+wish.z*a.dir.x-wish.x*a.dir.z;
 const bool hall=ab(ab(x)-door)<wideOpen;const float aisle=tube(rider.train)?.52f:.3f;
 if(!hall&&ab(z)>aisle){if(ab(rider.z)>aisle+.01f)x=(x<0?-1.f:1.f)*(ab(x)<door?door-wideOpen+.01f:door+wideOpen-.01f);else z=clamp(z,-aisle,aisle);}
 // Out through a door, if it is open and there is somewhere to stand.
 auto& lead=Actors::states[Actors::nRoad+slots[rider.train][0]];
 const int out=stopOf(rider.train,target(lead.bay)).side*(back?-1:1);const float edge=w-.42f;
 if(hall&&ab(z)>edge){
  if(z*out>0&&open(rider.train)){rider.x=x;if(leave(z))return true;notice("No room on the platform");}
  z=clamp(z,-edge,edge);
 }
 if(use){
  if(!open(rider.train))notice("Doors open at the next stop");
  else{const float was=rider.x;rider.x=(x<0?-1.f:1.f)*door;if(leave(float(out)))return true;rider.x=was;}
 }
 // Through the end doors into the next carriage.
 const float end=l-.3f,cab=l-(tube(rider.train)?2.05f:2.65f);
 auto pass=[&](int to,bool atFront){if(!broken(slots[rider.train][to])){const bool last=to+1==cars&&to>0;rider.car=to;x=(atFront?1.f:-1.f)*(last?-1.f:1.f)*(l-.35f);z=0;const float yaw=atan2f(carOf(rider).dir.x,-carOf(rider).dir.z);rider.yaw=yaw;}};
 const int along=back?-1:1;
 if(x*along>end&&!front)pass(rider.car-1,false);else if(x*along<-end&&rider.car+1<cars)pass(rider.car+1,true);
 const bool nose=front||back;x=clamp(x,-end-.01f,nose&&!(cars>1&&false)?cab:end+.01f);
 rider.x=x;rider.z=z;aboard();
 if((!split||mouseX<W/2)&&(hitClick||bigClick||kitPress06(0))){pointCamera(getCamera(),false,true);kitMotion06(0);if(!Toy::use(radius))notice("Aim at a destructible surface");}
 return true;
}
}
