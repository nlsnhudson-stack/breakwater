// Riding the trains of a Studio map. Walk in through an open door, walk about
// inside, and walk out again at the next stop. The train carries you with it.
namespace Rail {
struct Rider {bool on;int train,car;float x,z,yaw;V eye;int said;bool outside;float calm;};
static Rider rider;static double toldAt;
static const Actors::State& carOf(const Rider& r){return Actors::states[Actors::nRoad+slots[r.train][r.car]];}
static const Coach::Street::Plan& planOf(const Rider& r){return Coach::Street::plan(merseyFirst+slots[r.train][r.car]);}
static bool tube(int k){return World::trains[k].kind!=0;}
static float floorOf(int k){return tube(k)?.78f:1.12f;}
static float doorOf(int k){return tube(k)?3.9f:4.6f;}
constexpr float wideOpen=.7f;
static void aboard(){
 auto& a=carOf(rider);const V r={-a.dir.z,0,a.dir.x};const float yaw=atan2f(a.dir.x,-a.dir.z);
 const float tallness=driver.train==rider.train?(tube(rider.train)?1.32f:1.52f):1.68f; // sat down at the handle
 rider.eye=a.p+a.dir*rider.x+norm(r)*rider.z+V{0,floorOf(rider.train)+tallness,0};
 const int id=Actors::nRoad+slots[rider.train][rider.car];
 if(lost(id)){
  // Thrown about with the carriage. On its side, you stand on its windows.
  const float s=sinf(a.panic);rider.eye=inside(id,{rider.x,floorOf(rider.train)+1.68f,rider.z})*(1-s*s)+(inside(id,{rider.x,1.95f,0})+V{0,.35f,0})*(s*s);
 }else if(rider.outside&&a.p.y>-3){const V f=a.dir*(rider.car?-1.f:1.f);rider.eye=a.p-f*9.f+norm(r)*5.5f+V{0,6.2f,0};}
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
// Out of a wreck, or a train that has stopped between stations.
static bool climb(){
 auto& a=carOf(rider);const int id=Actors::nRoad+slots[rider.train][rider.car];const bool over=lost(id)&&ab(a.panic)>.6f;const float w=planOf(rider).w,l=planOf(rider).l;const V f=flatten(a.dir),r={-f.z,0,f.x};const float mid=lost(id)?-tall*sinf(a.panic):0;
 for(int n=0;n<18;n++){
  const float x=n<14?rider.x+((n/2+1)/2)*(n/2%2?-2.2f:2.2f):(n&1?l+1.1f:-l-1.1f);if(n<14&&ab(x)>l)continue;const float z=n<14?mid+(n&1?-1.f:1.f)*((over?1.8f:w)+.75f):mid;
  V p=a.p+f*x+r*z+V{0,1.6f,0};const float y=footing(p,n<6?2.6f:9.f);if(y<p.y-(n<6?2.5f:8.9f))continue;p.y=y;if(overlap(p+V{0,.93f,0},{.25f,.86f,.25f}))continue;
  user.eye=p+V{0,1.696f,0};user.mode=1;user.grounded=true;user.v=user.vy=0;rider={};driver.train=-1;return true;}
 // Shut in by a tunnel: along the track, to the first clear place past the wreck.
 {const int k=rider.train;auto& line=lineOf(k);const float s=carOf(k).t;for(int n=1;n<90;n++){float u=s+(n&1?1.f:-1.f)*float(n/2)*1.5f;if(line.closed){if(u<0)u+=line.length;if(u>=line.length)u-=line.length;}else if(u<1||u>line.length-1)continue;V p=at(line,u);bool clear_=true;for(int o=0;o<count;o++)for(int c=0;c<int(World::trains[o].cars);c++){const V d=carAt(o,c).p-p;clear_&=Actors::sq(d)>(l+1.2f)*(l+1.2f);}if(!clear_)continue;
  p.y+=1.2f;const float y=footing(p,2.6f);if(y<p.y-2.5f)continue;p.y=y;if(overlap(p+V{0,.93f,0},{.25f,.86f,.25f}))continue;user.eye=p+V{0,1.696f,0};user.mode=1;user.grounded=true;user.v=user.vy=0;rider={};driver.train=-1;return true;}}
 if(a.p.y<-3){notice("No way out here");return false;}
 user.eye=a.p+V{0,over?3.2f:5.4f,0};user.mode=1;user.grounded=false;user.v=user.vy=0;rider={};driver.train=-1;return true;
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
  if(user.mode||len(user.eye-rider.eye)>.05f){rider={};driver.train=-1;return;}
  if(broken(slots[rider.train][rider.car])){
   auto& c=carOf(rider);if(driver.train==rider.train){driver.train=-1;rider.outside=false;}
   aboard();const bool still=ab(c.speed)+ab(c.cruise)<.15f&&ab(c.stride)<.05f&&Actors::dents[Actors::nRoad+slots[rider.train][rider.car]].drop<=0;rider.calm=still?rider.calm+1/60.f:0;if(rider.calm>.8f&&rider.said!=-9){rider.said=-9;notice("V or Triangle to climb out");}return;}
  if(driver.train==rider.train){
   aboard();auto& lead=carAt(rider.train,0);if(simTick%20==0){char text[128];auto& l=lineOf(rider.train);const U bay=lead.cruise>0?lead.bay:aim(rider.train,lead.t,driver.dir);const float left=away(rider.train,lead.t,mark(rider.train,target(bay)),driver.dir);(void)l;
    if(lead.cruise>0)sprintf(text,"%s   Doors open",stopOf(rider.train,target(bay)).name);else sprintf(text,"%d mph   limit %d      %s  %d m",int(ab(lead.speed)*2.237f+.5f),int(World::trains[rider.train].speed*2.237f+.5f),stopOf(rider.train,target(bay)).name,int(mx(0,left)));notice(text);}
   return;}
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
 if(rider.on&&(user.mode||len(user.eye-rider.eye)>.05f)){rider={};driver.train=-1;}
 if(!rider.on)driver.train=-1;
 const bool use=pressed['V']||tap(32768);
 if(!rider.on){
  if(!use||user.mode!=1)return false;int k,car;float x,z;
  if(doorway(user.eye,2.6f,k,car,x,z)){const float w=Coach::Street::plan(merseyFirst+slots[k][car]).w;return enter(k,car,(x<0?-1.f:1.f)*doorOf(k),(z<0?-1.f:1.f)*(w-.5f));}
  return false;
 }
 if(pressed['F']){rider={};driver.train=-1;notice("Free flight");return true;}
 user.yaw+=dragX*.0036f*sensitivity+dt*(2.f*(!split)*(keys[39]-keys[37])+2.68f*axisPad(pad.rx));
 user.pitch=clamp(user.pitch+(-dragY*.0036f*sensitivity+dt*2.68f*axisPad(pad.ry))*(invertLook?-1.f:1.f)+dt*1.67f*(!split)*(keys[38]-keys[40]),-1.53f,1.53f);
 const float ahead=clamp(keys['W']-keys['S']+axisPad(pad.ly),-1,1),side=clamp(keys['D']-keys['A']+axisPad(pad.lx),-1,1);
 if(broken(slots[rider.train][rider.car])){if(use&&rider.calm>.3f)climb();else if(rider.calm>.3f){const auto& c=carOf(rider);rider.x=clamp(rider.x+ahead*dt*1.8f*dot(forward(user.yaw),c.dir),-planOf(rider).l+1,planOf(rider).l-1);aboard();}return true;}
 // At the handle.
 if(driver.train==rider.train){
  driver.handle=clamp(ahead+(int(pad.rt)-int(pad.lt))/255.f,-1,1);if(pressed['C']||viewPad()){if(carOf(rider).p.y<-3)notice("No outside view in a tunnel");else rider.outside=!rider.outside;}
  if(pressed['H']||tap(64))Audio::cue(Audio::TrainHorn,carOf(rider).p,1);
  if(use){driver.train=-1;rider.outside=false;aboard();notice("The driver takes over");return true;}
  aboard();return true;}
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
 const bool ends=!rider.car||back;const float seat=l-(tube(rider.train)?2.05f:2.65f);
 if(use&&ends&&ab(rider.x)>seat-1.3f&&rider.x>0&&!adrift(rider.train)){
  driver.train=rider.train;driver.dir=rider.car?-1:1;driver.handle=0;driver.served=-1e9f;rider.x=l-(tube(rider.train)?1.15f:1.65f);rider.z=0;aboard();user.pitch=0;user.yaw=rider.yaw;notice("W and S or the triggers to drive   /   H horn   /   C outside view   /   V to stand up");return true;}
 if(use){
  if(!open(rider.train)&&ab(lead.speed)<.05f&&(lead.hold>Actors::clockTime||adrift(rider.train))){climb();return true;}
  if(!open(rider.train))notice("Doors open at the next stop");
  else{const float was=rider.x;rider.x=(x<0?-1.f:1.f)*door;if(leave(float(out)))return true;rider.x=was;}
 }
 // Through the end doors into the next carriage.
 const float end=l-.3f,cab=l-(tube(rider.train)?2.05f:2.65f);
 auto pass=[&](int to,bool atFront){if(!broken(slots[rider.train][to])){const bool last=to+1==cars&&to>0;rider.car=to;x=(atFront?1.f:-1.f)*(last?-1.f:1.f)*(l-.35f);z=0;const float yaw=atan2f(carOf(rider).dir.x,-carOf(rider).dir.z);rider.yaw=yaw;}};
 const int along=back?-1:1;if(ends&&x>seat-1.f&&rider.x<=seat-1.f)notice("V or Triangle to drive");
 if(x*along>end&&!front)pass(rider.car-1,false);else if(x*along<-end&&rider.car+1<cars)pass(rider.car+1,true);
 const bool nose=front||back;x=clamp(x,-end-.01f,nose&&!(cars>1&&false)?cab:end+.01f);
 rider.x=x;rider.z=z;aboard();
 if((!split||mouseX<W/2)&&(hitClick||bigClick||kitPress06(0))){pointCamera(getCamera(),false,true);kitMotion06(0);if(!Toy::use(radius))notice("Aim at a destructible surface");}
 return true;
}
}
