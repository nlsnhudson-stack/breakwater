// Live. Each Thames vessel keeps its original actor, route and panels.
// Passage drives the queue until a pilot, collision or breach takes over.
Camera getCamera();
namespace Thames {
namespace P=Actors::Passage;
namespace M=Marine;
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
static bool canPilot(int j){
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
// The controller's free-camera Triangle shortcut stays available away
// from vessels. Check a nearby deck or an unobstructed line of sight.
static bool inRange(){
 if(!afloat()||Flight::active()||watching)return false;
 if(!mapMode&&alongside(user.eye)>=0)return true;
 Camera c=getCamera();float d=190;V n;
 ray(c.eye,c.dir,d,n);
 return M::trace(c.eye,c.dir,d,n)>=0;
}
}
