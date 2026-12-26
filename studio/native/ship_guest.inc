// Independent split-screen seat. Never borrow the first player's
// camera, walker, tool origin or control inputs to move the second.
namespace ShipGuest {
namespace M=Marine;
struct Rider {
 int vessel;
 M::Walker walk;
 V eye;
 float throttle,rudder;
 bool brake;
};
static Rider rider;
static int slot(){return rider.vessel-1;}
static void reset(){M::OnDeck::motion[1]={};rider={};}
static bool active(){
 return rider.vessel&&split&&afloat()&&!replay&&!passengerCar&&!Flight::aboard(1)&&
        len(guest.eye-rider.eye)<.05f;
}
static bool driving(int j){return active()&&!rider.walk.deck&&(j<0||slot()==j);}
static const M::Walker* deckWalker(int j){
 return slot()==j&&rider.walk.deck&&active()?&rider.walk:nullptr;
}
static void command(int j,float& drive,float& turn,bool& stop){
 if(!driving(j)||Menu::blocks(1)||(M::pilot()==j&&!M::fleet.seat.walk.deck))return;
 drive=rider.throttle;turn=rider.rudder;stop=rider.brake;
}
static V eyeNow(){
 auto& b=M::fleet.boats[slot()];const auto& w=rider.walk;
 return w.deck?M::at(b,w.foot)+V{0,M::OnDeck::eyeHeight(1),0}:M::at(b,M::Hull::helm(M::vessel(slot())));
}
static void follow(){
 auto& b=M::fleet.boats[slot()];auto& w=rider.walk;
 rider.eye=guest.eye=Actors::guest=eyeNow();
 guest.mode=w.deck?1:0;guest.grounded=false;guest.v=guest.vy=0;
 guest.yaw=atan2f(b.m.dir.x,-b.m.dir.z)+w.yaw;guest.pitch=w.pitch;
}
static void reboard(int j,const M::Walker& walk){
 reset();rider.vessel=j+1;rider.walk=walk;follow();
}
// Keep the saved eye height even when the floor below it is missing.
static void recover(){
 reset();
 if(!split||!afloat()||passengerCar||Flight::aboard(1)||guest.grounded||guest.mode>1)return;
 for(int j=mapMode?0:Thames::first;j<M::total();j++){
  auto& b=M::fleet.boats[j];int v=M::vessel(j);
  if(!b.freeHull||(M::Hull::sunk(b.damage)&&(!guest.mode||!M::wreck(j)))||!M::OnDeck::ocean(v))continue;
  V p=M::Hull::local(b.damage,M::relative(b,guest.eye-b.m.p));
  M::Walker w={};
  if(!guest.mode){
   if(len(p-M::Hull::helm(v))>.025f||(M::pilot()==j&&!M::fleet.seat.walk.deck))continue;
  }else{
   w.foot=M::Hull::local(b.damage,M::relative(b,guest.eye-V{0,M::OnDeck::eyeTall,0}-b.m.p));
   w.deck=M::OnDeck::nearestDeck(v,w.foot);
   if(!M::validWalker(w,v))continue;
   // A saved swimmer can also be inside a broken ship.
   if(M::at(b,w.foot).y<=M::waterAt(j,w.foot)-.24f)continue;
  }
  w.yaw=guest.yaw-atan2f(b.m.dir.x,-b.m.dir.z);w.pitch=guest.pitch;
  rider.vessel=j+1;rider.walk=w;follow();return;
 }
}
static Camera view(){
 auto& b=M::fleet.boats[slot()];auto& w=rider.walk;
 V f=M::xyz(b,{cosf(w.yaw)*cosf(w.pitch),sinf(w.pitch),sinf(w.yaw)*cosf(w.pitch)});
 V right=M::xyz(b,{-sinf(w.yaw),0,cosf(w.yaw)});
 Camera c={guest.eye,f,right,cross(right,f),.639f,(W/2)/float(Ht)};
 return w.deck&&!replay?Gait::lens(c,1,false):c;
}
static void advance(){
 if(!rider.vessel||replay)return;
 if(!active()){reset();return;}
 int j=slot();auto& b=M::fleet.boats[j];
 if(Swim::floodPlayer(1,j,rider.walk,eyeNow())){
  Actors::guest=guest.eye;reset();return;
 }
 if(M::Hull::sunk(b.damage)&&!(rider.walk.deck&&M::wreck(j))){guest.mode=0;reset();return;}
 follow();
}
static bool beside(int j,const M::Walker& source,M::Walker& out){
 int v=M::vessel(j);auto& b=M::fleet.boats[j];
 M::Walker origin=source;
 if(!origin.deck){
  origin.deck=M::OnDeck::count;
  origin.foot=M::Hull::helm(v);
  origin.foot.y=M::OnDeck::stops[v-M::Kit::first][origin.deck-1].foot.y;
 }
 for(int i=0;i<12;i++){
  float a=source.yaw+(i+3)*M::Helm::tau/12;
  out=origin;out.foot+=V{cosf(a),0,sinf(a)}*.91f;
  if(!M::Hull::Cabin::blocked(b.cabins,v,out.foot)&&
     M::OnDeck::room(v,b.damage,&b.cabins,out.foot))return true;
 }
 return false;
}
static bool join(int who){
 if(!split||!afloat()||replay)return false;
 auto& from=who?user:guest;
 if(Swim::current(1-who,from)){
  auto s=Swim::bath[1-who];
  for(int k=0;k<12;k++){
   V eye=from.eye+forward(from.yaw+(k+3)*M::Helm::tau/12)*.91f;
   if(!Swim::water(eye)||overlap(eye,{.24f,.24f,.24f}))continue;
   if(s.hull){
    auto& b=M::fleet.boats[s.hull-1];int v=M::vessel(s.hull-1);
    V p=M::Hull::local(b.damage,M::relative(b,eye-b.m.p));
    bool clear=true;
    M::Hull::each(b.damage,v,[&](const M::Hull::Piece& q){
     V d=p-q.p;
     if(ab(d.x)<q.h.x+.24f&&ab(d.y)<q.h.y+.24f&&ab(d.z)<q.h.z+.24f)clear=false;
    });
    if(!clear||M::Hull::Cabin::blocked(b.cabins,v,p-V{0,.87f,0}))continue;
    s.anchor=p;
   }
   Flight::releaseSeat(who);endRide06(who);if(!who)M::release();
   auto& to=who?guest:user;to=from;to.eye=s.eye=lastFallEye06[who]=eye;
   Swim::bath[who]=s;third06[who]=false;fallMotion06[who]={};walkEase06[who]=0;
   if(who)Actors::guest=eye;
   return true;
  }
  notice("No space beside swimmer");return true;
 }
 int j=who?M::pilot():slot();
 if(j<(mapMode?0:Thames::first)||(!who&&!active())||(who&&!M::active()))return false;
 M::sync(simTick);
 M::Walker w={};
 if(!beside(j,who?M::fleet.seat.walk:rider.walk,w)){
  notice("No space beside player");return true;
 }
 Flight::releaseSeat(who);endRide06(who);third06[who]=false;
 Swim::bath[who]={};fallMotion06[who]={};walkEase06[who]=0;
 if(who){
  reset();rider.vessel=j+1;rider.walk=w;follow();
 }else{
  M::board(j);M::fleet.seat.walk=w;M::follow();
 }
 notice(who?"P2    /    Aboard P1 ship":"P1    /    Aboard P2 ship");
 return true;
}
static void leave(bool swim){
 int j=slot();auto& b=M::fleet.boats[j];
 if(swim){
  for(int sign=-1;sign<=1;sign+=2){
   V q=b.m.p+M::Helm::right(b.m.dir)*(sign*(M::Kit::beam[M::type(j)]+.97f));
   q.y=Swim::datum()+2.14f;
   if(!Swim::water(q)||overlap(q-V{0,.66f,0},{soleWidth,.95f,soleWidth}))continue;
   V speed={};bool occupied=false;Swim::contact(q,speed,&occupied);
   if(occupied)continue;
   guest.eye=lastFallEye06[1]=q;guest.mode=1;guest.v=guest.vy=0;guest.grounded=false;
   fallMotion06[1]=M::velocity(b)*.47f;Swim::bath[1]={};reset();return;
  }
  notice("P2    /    No open water alongside");return;
 }
 guest.mode=0;guest.grounded=false;reset();notice("P2    /    Free camera");
}
static bool controls(float dt){
 if(!active())return false;
 if(pause||help)return true;
 int j=slot(),v=M::vessel(j);auto& w=rider.walk;auto& b=M::fleet.boats[j];
 if(exitPad06()||pressed['O']){leave(false);return true;}
 if(tap(32768)&&(pad.buttons&64)){leave(true);return true;}
 bool cycle=pressed['U'];
 bool bridge=tap(16384)&&w.deck;
 float f=keys['I']-keys['K']+axisPad(pad.ly),s=keys['L']-keys['J']+axisPad(pad.lx);
 if(tap(32768)||pressed['M']){
  if(!w.deck)bridge=true;
  else if(M::pilot()==j&&!M::fleet.seat.walk.deck){
   notice("P1 at the helm");return true;
  }else if(!M::nearWheel(j,w)){
   notice("P2    /    Walk to the wheel");return true;
  }else{
   M::OnDeck::motion[1]={};w={};w.pitch=-.072f;follow();notice("P2    /    At the helm");return true;
  }
 }
 if(cycle||bridge){
  M::Walker next=w;
  if(!next.deck||next.deck==M::OnDeck::count)next={};
  if(bridge||next.deck==M::OnDeck::count-1){
   if(!M::bridgeLanding(j,next)){
    if(w.deck){notice("Bridge unavailable");return true;}
    if(!M::recoverFooting(j,next)){leave(true);if(active())leave(false);return true;}
   }
  }else if(!M::walkDeck(next,v,b.damage,0,0,0,true,-1,&b.cabins)){
   notice("Deck unavailable");return true;
  }
  M::OnDeck::motion[1]={};w=next;rider.throttle=rider.rudder=0;rider.brake=false;
  third06[1]=false;follow();notice(M::deckName(v,w.deck));return true;
 }
 w.yaw+=dt*(2.f*(keys[39]-keys[37])+2.68f*axisPad(pad.rx));
 w.pitch=clamp(w.pitch+dt*(1.67f*(keys[38]-keys[40])+2.68f*axisPad(pad.ry)*(invertLook?-1.f:1.f)),-1.45f,1.45f);
 if(!w.deck){
  rider.throttle=clamp(f+(int(pad.rt)-int(pad.lt))/255.f,-1,1);
  rider.rudder=clamp(s,-1,1);rider.brake=pad.buttons&4096;
  follow();return true;
 }
 M::Walker next=w;bool fast=keys[16]||pad.buttons&64;walkMotion06(1,f,s,fast,dt);
 if(!M::walkDeck(next,v,b.damage,f,s,dt,false,1,&b.cabins,pressed[190]||tap(4096),fast)){
  advance();if(active()){M::fallAway(1,j,w,w);reset();}
  return true;
 }
 if(M::outside(j,w,next)){M::fallAway(1,j,w,next);reset();return true;}
 w=next;follow();
 if(pressed['N']||kitPress06(1)){
  Camera c=view();pointCamera(c,false,true);
  int saved=Toy::selected;Toy::selected=Toy::guestSelected;
  kitMotion06(1);Toy::use(radius,&guest,&c);Toy::selected=saved;
 }
 return true;
}
}
