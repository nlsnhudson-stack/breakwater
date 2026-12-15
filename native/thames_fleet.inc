// Live. Each Thames vessel keeps its original actor, route and panels.
// Passage drives the queue until a pilot, collision or breach takes over.
Camera getCamera();
namespace Thames {
namespace P=Actors::Passage;
namespace M=Marine;
static bool loose(int j){return !streetMode&&M::fleet.boats[j].freeHull;}
static Actors::Helm::Motion scheduled(int j){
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
 return !Actors::dents[P::berth+j].disabled&&!Actors::states[P::berth+j].hidden&&
        !M::Hull::sunk(M::fleet.boats[j].damage)&&M::station(j).y>=M::Helm::waterline()-.17f;
}
static bool onDeck(){return !streetMode&&Deck::on(Actors::riding);}
static void walk(int j){
 M::release();Deck::board(P::berth+j);
}
// The controller's free-camera Triangle shortcut stays available away
// from vessels. Check a nearby deck or an unobstructed line of sight.
static bool inRange(){
 if(streetMode||Flight::active()||watching)return false;
 if(Deck::nearest(user.eye,4.65f*4.65f)>=0)return true;
 Camera c=getCamera();float d=190;V n;
 ray(c.eye,c.dir,d,n);
 return M::trace(c.eye,c.dir,d,n)>=0;
}
}
