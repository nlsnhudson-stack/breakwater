// Live. Each Thames vessel keeps its original actor, route and panels.
// Passage drives the queue until a pilot, collision or breach takes over.
Camera getCamera();
namespace Thames {
namespace P=Actors::Passage;
namespace M=Marine;
static bool loose(int j){return !streetMode&&M::fleet.boats[j].freeHull;}
// The last east bank tiles end at x=6280. The inner circuit takes the
// broad final reach, turning before the shoal at x=5800. The outer one
// stays entirely at sea. Each circuit is shared by three ships, a third
// of a lap apart. Wrap integer ticks first so a long replay can't lose
// the displacement of a single step to a large floating point phase.
struct Channel {float start,leg,radius,z;int period,offset;};
constexpr Channel channels[]={
 {7440,1680,320,118,39000,720},
 {6090,720,84,-10,34800,28620}
};
static Actors::Helm::Motion crossing(int j,int tick){
 const auto& ship=crossings[j-sailing];
 const auto& c=channels[ship.route];
 int frame=(tick%c.period+c.offset+ship.position*(c.period/3))%c.period;
 float half=c.leg+.5f*M::Helm::tau*c.radius;
 float speed=120.f*half/c.period;
 bool inbound=frame>=c.period/2;
 float s=half*((frame%(c.period/2))*2.f/c.period);
 float sign=inbound?-1.f:1.f;
 V p={s-.5f*c.leg,0,-c.radius},dir={1,0,0};
 float yaw=0;
 if(s>=c.leg){
  float a=(s-c.leg)/c.radius;
  dir={cosf(a),0,sinf(a)};
  p={.5f*c.leg+c.radius*dir.z,0,-c.radius*dir.x};
  yaw=speed/c.radius;
 }
 // Match the free helm's heave phase, forward speed and angular
 // velocity so taking the helm or piercing a hull does not reset it.
 float lag=M::Helm::hulls[M::type(j)].lag;
 float phase=Actors::wrap((tick/60.f)*(1.42f-.25f*lag),M::Helm::tau);
 float y=M::Helm::waterline()+.06f*sinf(phase+ship.vessel);
 return {V{c.start+.5f*c.leg,y,c.z}+p*sign,dir*sign,speed,0,yaw,phase};
}
static Actors::Helm::Motion scheduled(int j,int tick){
 if(j>=sailing)return crossing(j,tick);
 if(j>=first){
  const auto& mooring=quay[j-first];
  // Moored hulls heave at the same phase and rate as the released
  // helm. The first powered step picks up that motion without a jump.
  float lag=M::Helm::hulls[M::type(j)].lag;
  float phase=Actors::wrap((tick/60.f)*(1.42f-.25f*lag),M::Helm::tau);
  float y=M::Helm::waterline()+.06f*sinf(phase+mooring.vessel);
  return {{mooring.x,y,mooring.z},{1,0,0},0,0,0,phase};
 }
 const auto& a=Actors::states[P::berth+j];
 return {a.p,a.dir,a.speed};
}
static void draw(int j,float d2){
 // Keep the actor density and visibility decisions from Actors::draw.
 // Titles are decals on pristine cabins and must not float over a hole.
 M::sync(simTick);
 const auto& b=M::fleet.boats[j];
 auto model=M::model(b);
 if(!loose(j)&&Actors::dents[P::berth+j].count){
  // Legacy BWC saves used traffic dents for disabled river craft.
  model.damage=Actors::dents+P::berth+j;
  P::draw(model,Actors::states[P::berth+j],j,d2);
 }else M::Hull::draw(b.damage,j,model,d2,b.m.speed);
 if(!b.damage.count&&d2<92*92)Actors::shipTitle(model,j);
}
static V deckEye(int id,V local){
 int j=id-P::berth;
 if(loose(j))return M::at(M::fleet.boats[j],local);
 const auto& a=Actors::states[id];
 return a.p+a.dir*local.x+M::Helm::right(a.dir)*local.z+V{0,local.y,0};
}
static void publish(){
 // Passenger service, save/load and actor culling all see the same body.
 // Do not write route distance or boarding timers back onto another ship.
 for(int j=0;j<P::nShips;j++)if(loose(j)){
  const auto& b=M::fleet.boats[j];
  auto& a=Actors::states[P::berth+j];
  a.p=b.m.p;a.dir=b.m.dir;a.hidden=M::Hull::sunk(b.damage);
  a.speed=a.hidden?0:b.m.speed;a.moving=ab(a.speed)>.05f;a.stamp=Actors::clockTime;
  if(Actors::riding!=P::berth+j||replay)continue;
  V foot={Deck::along,Deck::zones[M::type(j)].floor,Deck::side};
  if(a.hidden||M::at(b,foot).y<=M::Helm::waterline()||
     (b.damage.count&&!M::Hull::solid(b.damage,j,foot-V{0,.044f,0}))){
   face(a.p+V{0,8,0}-a.dir*(M::Kit::length[M::type(j)]+9),a.p);
   notice("Deck unsafe    /    Free camera");
  }
 }
}
static bool canPilot(int j){
 if(j<first&&(Actors::dents[P::berth+j].disabled||Actors::states[P::berth+j].hidden))return false;
 const auto& b=M::fleet.boats[j];
 return !M::Hull::sunk(b.damage)&&M::at(b,M::Hull::helm(M::vessel(j))).y>=M::Helm::waterline()-.17f;
}
static int alongside(V eye){
 M::sync(simTick);
 int nearest=-1;float best=4.65f*4.65f;
 for(int j=first;j<count;j++){
  const auto& b=M::fleet.boats[j];
  V p=M::relative(b,eye-b.m.p);int t=M::type(j);
  if(p.y<0||p.y>M::Kit::height[t]+2.f)continue;
  float x=mx(0,ab(p.x)-M::Kit::length[t]),z=mx(0,ab(p.z)-M::Kit::beam[t]);
  float d=x*x+z*z;
  if(d<best&&canPilot(j)){best=d;nearest=j;}
 }
 return nearest;
}
static bool onDeck(){return !streetMode&&Deck::on(Actors::riding);}
static void walk(int j){
 M::release();Deck::board(P::berth+j);
}
// The controller's free-camera Triangle shortcut stays available away
// from vessels. Check a nearby deck or an unobstructed line of sight.
static bool inRange(){
 if(!afloat()||Flight::active()||watching)return false;
 if(!mapMode&&(Deck::nearest(user.eye,4.65f*4.65f)>=0||alongside(user.eye)>=0))return true;
 Camera c=getCamera();float d=190;V n;
 ray(c.eye,c.dir,d,n);
 return M::trace(c.eye,c.dir,d,n)>=0;
}
}
