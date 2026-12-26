namespace Marine {
// Local wheel centres differ from the seated camera. In particular the
// two class-6 liners use different wheelhouses and approach clearances.
static V bridgeWheel(int v){
 if(Kit::custom&&v==Kit::first+2)return Kit::helmEye+V{.61f,-.59f,0};
 constexpr V wheel[]={{39.6f,19.44f,0},{-28.9f,15.24f,0},
                      {6.319f,2.56f,0},{38.23f,19.38f,0}};
 static_assert(sizeof wheel/sizeof wheel[0]==Kit::stock);
 if(Kit::own(v))return Kit::design(v).head->wheel;
 return wheel[v-Kit::first]-V{0,Hull::drop(Kit::craft(v).type),0};
}
// Read the ships drawn in Studio out of the map.
static void launch(){
 for(U i=0;i<World::yardCount;i++)Kit::Own::designs[i]=Kit::Own::read(World::yards[i],World::yardBytes[i]);
 Kit::Own::count=int(World::yardCount);Hull::outfit();
 for(int i=0;i<Kit::Own::count;i++){
  auto& h=*Kit::Own::designs[i].head;names[Kit::Own::firstType+i]=h.name;
  for(int k=0;k<OnDeck::count;k++)OnDeck::stops[Kit::stock+i][k]={h.stop[k].name,h.stop[k].foot,h.stop[k].yaw,h.stop[k].pitch};
 }
}
static bool nearWheel(int j,const Walker& w){
 if(!afloat()||!w.deck)return false;
 int v=vessel(j);
 if(!OnDeck::ocean(v)||!Thames::canPilot(j))return false;
 V centre=bridgeWheel(v),d=centre-w.foot;
 // A stop name alone is not a proximity test. The trawler mess and
 // wheelhouse share a continuous deck, and either approach should work.
 if(d.y<.65f||d.y>1.45f||d.x<-.18f||d.x*d.x+d.z*d.z>1.68f*1.68f)return false;
 auto& damage=fleet.boats[j].damage;
 if(!damage.count||Hull::solid(damage,v,centre))return true;
 // The middle of a spoked wheel is mostly air. What is left close by will do.
 bool left=false;if(Kit::own(v))Hull::near(damage,v,centre,.3f,[&](const Hull::Piece& q){V d=centre-q.p;left|=ab(d.x)<q.h.x+.3f&&ab(d.y)<q.h.y+.3f&&ab(d.z)<q.h.z+.3f;});
 return left;
}
static bool byWheel(){
 return active()&&!ShipGuest::driving(pilot())&&nearWheel(pilot(),fleet.seat.walk);
}
static bool bridgeLanding(int j,Walker& w){
 int v=vessel(j);
 if(!OnDeck::ocean(v)||!Thames::canPilot(j))return false;
 const auto& stop=OnDeck::stops[v-Kit::first][OnDeck::count-1];
 V d=bridgeWheel(v)-stop.foot-V{0,1.61f,0};
 w={OnDeck::count,stop.foot,atan2f(d.z,d.x),atan2f(d.y,__builtin_sqrtf(d.x*d.x+d.z*d.z))};
 const Walker there=w;auto& b=fleet.boats[j];
 if(walkDeck(w,v,b.damage,0,0,0,false,-1,&b.cabins))return true;
 // A small boat has a thinner floor and a tighter cockpit. Any floor under
 // the feet with room to stand will do.
 if(!Kit::own(v)||Hull::sunk(b.damage)||Hull::Cabin::blocked(b.cabins,v,there.foot)||!OnDeck::room(v,b.damage,&b.cabins,there.foot))return false;
 for(int i=0;i<OnDeck::nearby.n;i++){auto& q=OnDeck::nearby.v[i];V d=there.foot-q.p;if(ab(d.x)<=q.h.x&&ab(d.z)<=q.h.z&&ab(d.y-q.h.y)<.05f){w=there;return true;}}
 return false;
}
// Only used to step away from the helm when its usual landing is missing.
static bool recoverFooting(int j,Walker& w){
 int v=vessel(j);auto& b=fleet.boats[j];
 if(!OnDeck::ocean(v)||Hull::sunk(b.damage))return false;
 auto& stops=OnDeck::stops[v-Kit::first];
 if(!w.deck)w={OnDeck::count,stops[OnDeck::count-1].foot,0,-.1f};
 auto find=[&](Walker start,int rings){
  for(int n=0;n<=rings;n++)for(int k=0;k<(n?8:1);k++){
   float a=start.yaw+k*.78539816f;
   Walker test=start;
   test.foot+=V{cosf(a),0,sinf(a)}*(.35f*n);
   if(walkDeck(test,v,b.damage,0,0,0,false,-1,&b.cabins)){w=test;return true;}
  }
  return false;
 };
 if(find(w,6))return true;
 for(int i=OnDeck::count-1;i>=0;i--){
  const auto& s=stops[i];
  if(find({i+1,s.foot,s.yaw,s.pitch},1))return true;
 }
 return false;
}
static bool startBridge(int j){
 if(!afloat()||replay||Flight::active()||U(j)>=U(total())||!ocean(j))return false;
 sync(simTick);
 Walker landing={};
 if(!bridgeLanding(j,landing))return false;
 board(j);
 fleet.seat.walk=landing;follow();
 notice("Bridge    /    Walk to the wheel    /    Triangle or Y to steer");
 return true;
}
#include "map_boats.inc"
static int select(int kind){
 sync(simTick);int best=-1;float range=1.e9f;
 for(int j=0;j<total();j++){
  auto& b=fleet.boats[j];if(type(j)!=kind||Hull::sunk(b.damage))continue;
  if(thamesHere()&&!Thames::canPilot(j))continue;
  float score=len(b.m.p-user.eye)+(b.damage.count?30000:0);
  if(score<range){best=j;range=score;}
 }
 return best;
}
static void visit(int kind){
 if(replay||U(kind)>=9)return;
 if(!mapMode&&(!merseyMode||Flight::active()||user.mode==2))havenTravel();
 HavenLife::reset();
 int j=select(kind);
 if(j<0){notice("All lost    /    Reset city to restore the fleet");return;}
 board(j);
}
static bool wantsBoard(){
 if(active()||user.mode==2||Flight::active()||watching||(merseyMode&&HavenLife::rider.route))return false;
 if(afloat()&&Swim::current(0,user))return false;
 if(!pressed['V']&&!tap(32768))return false;
 if(Thames::onDeck()){
  int j=Actors::riding-Actors::Passage::berth;sync(simTick);
  if(Thames::canPilot(j))board(j);else notice("Helm unavailable");
  return true;
 }
 if(serviceBusy())return false;
 // On foot a controller press belongs to the nearby car before a
 // distant ship. Keep the V shortcut for free-camera sightseeing.
 bool nearbyOnly=afloat()&&(tap(32768)||user.mode==1);
 if(nearbyOnly&&!streetMode&&londonCarInRange())return false;
 Camera c=getCamera();float d=nearbyOnly?4.65f:190.f;V n;
 ray(c.eye,c.dir,d,n);
 int j=trace(c.eye,c.dir,d,n);
 if(thamesHere()&&j<0){
  int actor=Deck::nearest(user.eye,4.65f*4.65f);
  j=actor>=0?actor-Actors::Passage::berth:Thames::alongside(user.eye);
 }else if(j<0){
  float best=4.65f;
  for(int k=0;k<total();k++){
   auto& b=fleet.boats[k];if(Hull::sunk(b.damage))continue;
   V p=relative(b,user.eye-b.m.p);
   if(p.y<0||p.y>Kit::height[type(k)]+2)continue;
   V delta={mx(0,ab(p.x)-Kit::length[type(k)]),0,mx(0,ab(p.z)-Kit::beam[type(k)])};
   if(len(delta)<best){best=len(delta);j=k;}
  }
 }
 if(j<0||station(j).y<Helm::waterline()-.17f||(thamesHere()&&!Thames::canPilot(j)))return false;
 if(thamesHere()&&afloat()&&j>=Thames::first&&user.mode==1)return false;
 // Like getting into a car: straight to the wheel.
 if(mapMode){if(ShipGuest::driving(j)){if(!startBridge(j))notice("P2 is at the wheel");}else board(j);return true;}
 if(afloat()&&ocean(j)&&(tap(32768)||ShipGuest::driving(j))){
  // A small open boat has no bridge to walk on: take the wheel.
  if(!startBridge(j)){if(mapMode)board(j);else notice("Bridge unavailable");}
  return true;
 }
 board(j);return true;
}
// Once clear of the hull, leave the moving frame at the actual exit
// point. Let normal on-foot physics take over, carrying ship momentum.
static bool outside(int j,const Walker& was,const Walker& w){
 auto& d=fleet.boats[j].damage;int t=type(j);
 // On a ship lying over, its side or keel is the ground. Leave room to jump.
 V up=Hull::Frame(d,w.foot.x).undo({0,1,0});
 auto past=[](float over,float lean){return over>.32f&&(lean<.35f||over>2.4f);};
 return past(ab(w.foot.x)-Kit::length[t],w.foot.x<0?-up.x:up.x)||past(ab(w.foot.z)-Kit::beam[t],w.foot.z<0?-up.z:up.z)||past(-3.68f-w.foot.y,-up.y)||
        (Hull::parted(d)&&(was.foot.x>=d.seam)!=(w.foot.x>=d.seam));
}
static void fallAway(int seat,int j,const Walker& was,const Walker& w){
 auto& b=fleet.boats[j];Hull::Frame frame(b.damage,was.foot.x);
 auto& u=seat?guest:user;
 // Same feet, same way up, same view: nothing turns as the ship lets go.
 u.eye=b.m.p+xyz(b,frame.at(w.foot))+V{0,1.68f,0};
 u.yaw=atan2f(b.m.dir.x,-b.m.dir.z)+w.yaw;u.pitch=w.pitch;
 u.mode=1;u.grounded=false;u.v=0;
 V drift=velocity(b)+xyz(b,frame.turn(OnDeck::motion[seat].drift));
 u.vy=drift.y;drift.y=0;
 fallMotion06[seat]=drift;lastFallEye06[seat]=u.eye;walkEase06[seat]=OnDeck::eyeHeight(seat)-1.68f;OnDeck::motion[seat]={};
 Swim::bath[seat]={};third06[seat]=false;
 if(seat)Actors::guest=u.eye;
}
static bool controls(float dt){
 if(!active())return wantsBoard();
 if(Flight::active()||user.mode!=0||watching||len(user.eye-station(pilot()))>1.25f){release();return false;}
 auto& seat=fleet.seat;int j=pilot();auto& b=fleet.boats[j];
 if(mapMode&&!exitPad06()&&Boats::swap())return true;
 if(pressed['F']||exitPad06()){depart(true);return true;}
 if(pressed['V']||tap(32768)){
  if(seat.walk.deck){
   if(afloat()&&ShipGuest::driving(j)){notice("P2 at the helm");return true;}
   if(afloat()&&tap(32768)&&!byWheel()){
    notice("Walk to the wheel    /    C or Square or X for bridge");
    return true;
   }
   OnDeck::motion[0]={};seat.walk={};seat.offset=0;seat.pitch=-.072f;
   if(afloat()&&tap(32768))seat.inside=1;
   follow();notice("At the helm");
  }
  else if(afloat()&&tap(32768)&&OnDeck::ocean(vessel(j))){
   Walker landing={};
   if(bridgeLanding(j,landing)||recoverFooting(j,landing)){
    seat.walk=landing;throttle=rudder=0;brake=false;
    follow();notice(deckName(vessel(j),landing.deck));
   }else if(!Swim::overboard(j))depart(true);
  }else depart(false);
  return true;
 }
 if(pressed['C']||(mapMode&&!seat.walk.deck?viewPad():tap(16384))){
  if(afloat()&&seat.walk.deck){
   Walker landing={};
   if(bridgeLanding(j,landing)){
    OnDeck::motion[0]={};seat.walk=landing;follow();notice("Bridge    /    Walk to the wheel");
   }else notice("Bridge unavailable");
   return true;
  }
  seat.inside=!seat.inside;
 }
 if(thamesHere()&&j<Thames::first&&pressed['G']){Thames::walk(j);return true;}
 bool walkingBefore=seat.walk.deck!=0;
 bool next=type(j)>=6&&pressed['G'];
 float dx=dragX*.0036f*sensitivity+dt*(2.f*(!split)*(keys[39]-keys[37])+2.68f*axisPad(pad.rx));
 float dy=(-dragY*.0036f*sensitivity+dt*2.68f*axisPad(pad.ry))*(invertLook?-1.f:1.f)+dt*1.67f*(!split)*(keys[38]-keys[40]);
 float drive=keys['W']-keys['S']+axisPad(pad.ly),turn=keys['D']-keys['A']+axisPad(pad.lx);
 if(next||seat.walk.deck){
  throttle=rudder=0;brake=false;
  if(afloat()&&next&&seat.walk.deck==OnDeck::count-1){
   Walker landing={};
   if(bridgeLanding(j,landing)){
    OnDeck::motion[0]={};seat.walk=landing;follow();notice("Bridge    /    Walk to the wheel");
   }else notice("Bridge unavailable");
   return true;
  }
  // walkDeck clears its argument on failure. Validate a copy so a cut
  // through a landing cannot silently move the host into P2's seat.
  Walker candidate=seat.walk;
  if(afloat()&&next&&candidate.deck==OnDeck::count)candidate={};
  if(!next){candidate.yaw+=dx;candidate.pitch=clamp(candidate.pitch+dy,-1.45f,1.45f);}
  bool fast=keys[16]||pad.buttons&64;if(!next)walkMotion06(0,drive,turn,fast,dt);
  if(!walkDeck(candidate,vessel(j),b.damage,drive,turn,dt,next,0,&b.cabins,pressed[32]||tap(4096),fast)){
   if(next)notice("Deck unavailable");
   else if(!Swim::floodDeck()){fallAway(0,j,seat.walk,seat.walk);release();}
   return true;
  }
  if(next){OnDeck::motion[0]={};notice(deckName(vessel(j),candidate.deck));}
  else if(outside(j,seat.walk,candidate)){
   fallAway(0,j,seat.walk,candidate);release();return true;
  }
  seat.walk=candidate;
 }else{
  seat.offset+=dx;seat.offset-=Helm::tau*fl((seat.offset+3.14159265f)/Helm::tau);
  seat.pitch=clamp(seat.pitch+dy,-1.29f,1.23f);
  throttle=clamp(drive+(int(pad.rt)-int(pad.lt))/255.f,-1,1);
  rudder=clamp(turn,-1,1);brake=keys[32]||(pad.buttons&4096);
 }
 follow();
 radius=clamp(radius+wheelTicks+float(pressed[221])-float(pressed[219]),.75f,18.f);
 if((!split||mouseX<W/2||(!hitClick&&!bigClick))&&
    (hitClick||bigClick||pressed['X']||(afloat()&&walkingBefore&&seat.walk.deck&&kitPress06(0)))){
  pointCamera(view(),!seat.walk.deck&&(hitClick||bigClick),true);
  if(afloat()&&seat.walk.deck)kitMotion06(0);
  if(!Toy::use(bigClick?mx(radius,13.f):radius))notice("Aim at a surface");
 }
 return true;
}
}
