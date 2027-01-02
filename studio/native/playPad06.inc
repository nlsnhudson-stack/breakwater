bool canKit06(int who){
 if(Horse::riding(who)||Park::riding(who))return false;
 if(who&&ShipGuest::active())return !ShipGuest::driving(-1);
 if(!who&&Marine::active())return Marine::fleet.seat.walk.deck!=0;
 auto* a=Flight::aboard(who);
 if(a)return a->walkers[who].inside;
 return who?!passengerCar:!watching&&user.mode!=2;
}
#include "jump_flight.inc"
static bool viewTap06[2];
static void stopTrigger06(int who){
 // Mode boundaries can occur with either trigger down. A throttle input
 // must never become a cut, or vice versa, until the trigger comes back.
 static bool left[2],right[2],confirm[2];
 // Holding A / Cross to pick a start must not immediately apply the
 // aircraft brake and cancel landing assist. A fresh press still brakes.
 if(Menu::blocks(who))confirm[who]=!!(pad.buttons&4096);
 else if(!(pad.buttons&4096))confirm[who]=false;
 else if(confirm[who])pad.buttons&=~4096;
 static int previous[2];
 auto a=Flight::aboard(who);
 int state=Menu::blocks(who)||replay||pause?1:a?(a->pilot==who+1?2:3):who?(passengerCar?4:5):(user.mode==2?4:5);
 if(state==5&&(who?ShipGuest::driving(-1):Marine::active()&&!Marine::fleet.seat.walk.deck))state=6;
 if(state!=previous[who]){
  jumpPair06[who]={};
  left[who]=prior.lt>15;right[who]=prior.rt>15;previous[who]=state;
 }
 if(pad.lt<15)left[who]=false;if(pad.rt<15)right[who]=false;
 if(left[who])pad.lt=0;if(right[who])pad.rt=0;
}
void Gait::ask(int who){
 auto& b=body[who];
 if(tap(mapMode?8192:128)&&!(pad.buttons&32)){b.latched=!b.latched;if(b.latched)b.fresh=true;}
 if(mapMode&&b.latched&&tap(64))b.latched=false; // starting to run stands up
 if(!who&&pressed[17])b.fresh=true;
}
void walkMotion06(int who,float forward,float side,bool fast,float dt){
 if(Horse::riding(who)||Park::riding(who)){pace06[who]=0;return;}
 Gait::ask(who);if(Gait::body[who].down)fast=false;
 float speed=mn(1,__builtin_sqrtf(forward*forward+side*side));
 pace06[who]=speed;
 stride06[who]+=speed*dt*(Gait::body[who].slide>0?0.f:fast?13.6f:Gait::body[who].down?5.6f:9.2f);
 if(stride06[who]>6.283185f)stride06[who]-=6.283185f;
}
bool control06(int who){
 if(jumpFlight06(who))return true;
 auto a=Flight::aboard(who);
 auto& u=who?guest:user;
 bool walking=canKit06(who),free=!a&&walking&&u.mode==0&&(who||!Marine::active());
 if(tap(32))viewTap06[who]=true;
 if(pad.buttons&~32)viewTap06[who]=false;
 // Select is also the modifier for the exit, pause, map and join chords.
 // Travel only on a clean release, never when a chord has been consumed.
 if((prior.buttons&32)&&!(pad.buttons&32)&&viewTap06[who]){
  viewTap06[who]=false;if(mapMode)circleRespawn06(who);return true;
 }
 if(mapMode&&Lifts::waiting(who))return false; // the d-pad chooses the floor
 if(mapMode&&a&&a->pilot==who+1){
  static int held[2];if(tap(8192)){held[who]=simTick;notice("Hold Circle to jump out");}
  if((pad.buttons&8192)&&held[who]&&simTick-held[who]>30){held[who]=0;pad.buttons|=34;prior.buttons&=~2;return false;}
  if(!(pad.buttons&8192))held[who]=0;
 }
 if(tap(2)&&!(pad.buttons&32)){
  if(split)joinVehicle(who);
  else if(a)notice(mapMode?"Triangle   Cabin     Hold Circle   Jump out":"Triangle   Cabin     Create + Down   Exit");
  return true;
 }
 if(!a&&free&&!(!who&&(Marine::active()||(tap(32768)&&(merseyMode||Thames::inRange()))))&&(tap(16384)||tap(32768))){
  pad.buttons&=~(16384|32768);
  pad.buttons|=34; // Square and Triangle leave free camera.
 }
 if(viewPad()&&(who||!Marine::active())){
  if(!mapMode&&a&&a->walkers[who].inside&&Flight::nearDoor(*a,a->walkers[who])){} // Square works the door there
  else if(!mapMode&&walking&&!a&&!who&&Flight::doorInReach(u)){}
  else if(walking)third06[who]=!third06[who];
  else if(!a&&!who&&user.mode==2)carCab06=!carCab06;
 }
 if((pad.buttons&32)&&tap(4))slow=!slow;
 else if(tap(4)&&!mapMode&&!walking)slow=!slow; // on the map d-pad left keeps a fault
 if(a&&a->pilot==who+1&&tap(64)&&!a->cockpit)zoom06[who]=(zoom06[who]+1)%3;
 if(mapMode&&walking&&Arsenal::planted(who)&&Arsenal::held(who)==Arsenal::Explosives&&pad.lt>=128&&prior.lt<128){Arsenal::detonate(who);return true;}
 if(mapMode){if(walking&&!free&&tap(512)){pad.rt=0;Arsenal::pick(who,Arsenal::next(Arsenal::held(who),1));return false;}}
 else if(walking&&!free&&(tap(256)||(pad.lt>=128&&prior.lt<128&&!Swim::current(who,u)))){
  auto& tool=who?Toy::guestSelected:Toy::selected;
  tool=(tool+(tap(256)?Toy::size-1:1))%Toy::size;pad.rt=0;kitTick06[who]=simTick;notice(Toy::names[tool]);
 }
 // Keyboard-only seats emulate D-pad Right without borrowing a partner's pad.
 bool keyboardRight=!hasController07[who]&&pressed[119]&&int(split&&keys[16])==who;
 if(tap(8)||keyboardRight){
  bool ready=Toy::release07(who);
  for(int i=0;i<Flight::totalPlanes();i++)ready|=Flight::cabinKitRemote06(Flight::at(i),who);
  if(ready)return true;
  if(keyboardRight)return false;
  if(Menu::page)return false;
  if(mapMode){if(walking)notice("No explosives planted");return true;}
  if(walking)Menu::wheelFor06(who);
  else if(!replay&&Tape::ready())replayStart(false,false);
  return Menu::page||replay;
 }
 return false;
}
bool routeMenu06(){
 if(!split)return Menu::handle();
 // Keep the wheel attached to its opener. Use the host pad for a host
 // command or the host wheel, never mix analog sticks across players.
 bool host=Menu::hostInput06();
 if(!host){
  // Keep keyboard/mouse gameplay on P1 when the guest is using a pad.
  if(Menu::localPanel()&&hasController07[1]){
   bool oldKeys[256];memcpy(oldKeys,pressed,sizeof pressed);memset(pressed,0,sizeof pressed);
   int wheel=wheelTicks;bool hit=hitClick,big=bigClick;
   wheelTicks=0;hitClick=bigClick=false;
   bool handled=Menu::handle();
   memcpy(pressed,oldKeys,sizeof pressed);wheelTicks=wheel;hitClick=hit;bigClick=big;
   return handled;
  }
  return Menu::handle();
 }
 Pad g=pad,old=prior;pad=host06;prior=hostPrior06;
 bool handled=Menu::handle();pad=g;prior=old;return handled;
}

