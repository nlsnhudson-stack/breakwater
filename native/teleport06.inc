// A move is committed only after finding space, without writing the start book.
static bool alongside06(const User& from,User& result){
 bool free=from.mode==0;
 for(int k=0;k<48;k++){
  float angle=from.yaw+(k&1?1.f:-1.f)*(1.5707963f+((k/2)%4)*1.5707963f)+.32f*(k/8);
  float distance=1.36f+.68f*(k/8);
  V at=from.eye+forward(angle)*distance;
  V center,half;
  if(free){
   // Keep free cameras together, even high above the ground.
   if(k>=32)at.y+=1.55f;
   center=at;half={.39f,.39f,.39f};
  }else{
   // Search the same storey first. A ceiling or road several floors below
   // the target is not a good place to arrive.
   float y=level(at+V{0,-.88f,0},1.62f);
   if(y< -4||ab(y+1.692f-from.eye.y)>.79f)continue;
   at.y=y+1.692f;center=at-V{0,.80f,0};half={.29f,.86f,.29f};
  }
  if(overlap(center,half)||!Flight::trafficSpace(center,half))continue;
  result={at,from.yaw,free?from.pitch:0.f,0,0,free?0:1,!free};
  return true;
 }
 return false;
}
static void endRide06(int who){
 if(who){ShipGuest::reset();passengerCar=false;Flight::book.parked=0;}
 else{
  if(!streetMode&&user.mode==2&&!Flight::book.parked)londonParkCar();
  alight();watching=false;
  throttleInput=steeringInput=0;brakeInput=boostInput=false;
 }
}
// Use the map's authored sights without calling spot() or changing either
// start. Each player has a separate itinerary. A visit never runs a scenario.
struct Sight06 {const char* name;V eye,aim;bool aerial;};
static constexpr Sight06 sights06[]={
 {"Westminster   /   The Thames",{-158,49,316},{-270,24,155},true},
 {"Parliament Square",{-267,1.84f,155},{-260,32,191}},
 {"Waterloo",{165,2,291.55f},{165,1.8f,289.4f}},
 {"Eastern City",{624,31,361},{578,6,132},true},
 {"Borough High Street",{614.15f,2,326.4f},{612,1.8f,326.4f}},
 {"Five towers",{543,60,1489},{546,23,1340},true},
 {"Cedar House",{494.61f,2.055f,1338.708f},{494.61f,2,1337.308f}},
 {"Park",{-606,2,-1395},{-606,1.8f,-1420}},
 {"Gatwick Airport",{-66,2,4171},{-66,2,4150}}
};
constexpr int sightCount06=sizeof(sights06)/sizeof(sights06[0]);
static int sightIndex06[2];
static void nextLondon06(int who){
 if(replay||Menu::page||(who&&!split))return;
 User saved=user,other=who?user:guest;
 auto& actor=who?guest:user;
 for(int j=0;j<sightCount06;j++){
  int i=(sightIndex06[who]+j)%sightCount06;
  auto& s=sights06[i];V d=s.aim-s.eye;
  if(len(actor.eye-s.eye)<2)continue;
  User dest={s.eye,atan2f(d.x,-d.z),atan2f(d.y,__builtin_sqrtf(d.x*d.x+d.z*d.z))};
  bool safe=false;
  if(!s.aerial){
   user=dest;safe=groundUser(s.eye,1);dest=user;user=saved;
   if(safe)safe=Flight::trafficSpace(dest.eye-V{0,.8f,0},{.3f,.87f,.3f});
  }else{
   V half={.45f,.45f,.45f};
   for(int k=0;k<20&&!safe;k++){
    dest.eye=s.eye+V{0,k*2.f,0};
    safe=!overlap(dest.eye,half)&&Flight::trafficSpace(dest.eye,half);
   }
  }
  if(!safe)continue;
  if(split&&len(dest.eye-other.eye)<1){
   User beside;if(!alongside06(dest,beside))continue;dest=beside;
  }
  if(!who)Flight::keepPassenger();
  Flight::releaseSeat(who);endRide06(who);actor=dest;
  fallMotion06[who]={};walkEase06[who]=0;
  if(who)Actors::guest=guest.eye;
  sightIndex06[who]=(i+1)%sightCount06;
  char line[100];sprintf(line,"P%d    /    %s    /    %d of %d",who+1,s.name,i+1,sightCount06);notice(line);return;
 }
 notice("No clear viewpoint    /    Position kept");
}
void joinVehicle(int who){
 if(!split||replay||U(who)>1)return;
 if(ShipGuest::join(who))return;
 auto& book=Flight::book;
 auto& to=who?guest:user;
 if(auto* target=Flight::aboard(1-who)){
  auto* old=Flight::aboard(who);
  Flight::Bind use(*target);
  // Reserve an intact part of the actual aisle first. Never call pilot()
  // here, even if the other player has left the controls to walk around.
  if(!Flight::enter(who,true)){notice("No safe cabin floor    /    Position kept");return;}
  if(old&&old!=target){
   if(old->pilot==who+1){old->pilot=0;old->pitchStick=old->bankStick=old->rudder=old->thrust=0;old->braking=0;}
   old->walkers[who]={};
  }
  endRide06(who);to.mode=0;to.grounded=true;
  if(who)Actors::guest=guest.eye;
  notice(who?"P2    /    In P1 cabin":"P1    /    In P2 cabin");return;
 }
 if(who&&user.mode==2){
  Flight::releaseSeat(1);book.parked=0;passengerCar=true;guest=user;guest.mode=0;guest.yaw=guest.pitch=0;
  guestView();Actors::guest=guest.eye;notice("P2    /    Passenger");return;
 }
 if(!who&&passengerCar){
  if(book.parked){
   Flight::releaseSeat(0);endRide06(0);user=book.car;wheelState=book.carState;motorChoice=wheelState.choice;book.parked=0;
   notice("P1    /    Rejoined P2 in the car");
  }else notice("Already in the same car");
  return;
 }
 User from=who?user:guest,safe;
 if(who&&(serviceBusy()||watching)){from.eye=getCamera().eye;from.mode=0;}
 if(!alongside06(from,safe)){notice("No clear space nearby    /    Position kept");return;}
 Flight::releaseSeat(who);endRide06(who);to=safe;
 if(who)Actors::guest=guest.eye;
 notice(who?"P2    /    Beside P1":"P1    /    Beside P2");
}
