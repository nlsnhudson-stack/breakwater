// Caller never rewinds the simulation. Validate placement before changing the
// selected seat, so a blocked attempt leaves both players exactly as they were.
namespace Marine {namespace Boats {static bool start(int);static int startedOn(const Flight::Origin&);}}
bool recover06(int who,int action){
 if(replay||(who&&!split))return false;
 auto& book=Flight::book;
 auto origin=action==2?book.approach[who]:book.start[who];
 auto& actor=who?guest:user;
 if(!who&&!action&&Marine::Boats::startedOn(origin)>=0){if(Marine::Boats::start(Marine::Boats::startedOn(origin)))return true;notice("No room on the water");return false;}
 if(!origin.valid&&action==2){
  auto* old=Flight::aboard(who);
  int model=old?old->model:2;
  int previous=Flight::startMode;Flight::startMode=0;
  bool ok=Flight::launch06(who,model,false);Flight::startMode=previous;return ok;
 }
 if(action!=1&&origin.valid&&origin.mode<4){
  int previous=Flight::startMode;Flight::startMode=origin.mode;
  bool ok=Flight::launch06(who,origin.vehicle,false,&origin);
  Flight::startMode=previous;
  return ok;
 }
 bool nearby=action==1||!origin.valid;
 User dest=nearby?actor:origin.player;
 if(nearby&&Flight::aboard(who))dest.eye=Flight::view(who).eye;
 int kind=nearby?1:dest.mode;
 int choice=kind==2&&!who?origin.vehicle:motorChoice;
 // A driving start reuses its own parked sandbox slot. Every other
 // parked vehicle must still block a recovery at this position.
 int homeCar=kind==2&&!streetMode&&!who?Actors::reserveStart()+Actors::fixtureCount+choice:-1;
 User backup=user;int prior=motorChoice;user=dest;motorChoice=choice;
 bool clear=false;
 if(!kind){
  for(int i=0;i<32&&!clear;i++){
   user.eye=dest.eye+V{0,float(i),0};
   V box={.49f,.49f,.49f};
   clear=!overlap(user.eye,box)&&Flight::trafficSpace(user.eye,box)&&(!split||len(user.eye-(who?backup:guest).eye)>1);
  }
 }else{
  V top=dest.eye;
  // Try the actual ground below an airborne camera instead of the cabin roof.
  if(nearby&&Flight::aboard(who))top.y=mn(top.y,Flight::forSeat(who).p.y-Flight::fleet[Flight::forSeat(who).model].spec.radius-3);
  top.y=clamp(top.y,1.8f,380);
  for(int i=0;i<12&&!clear;i++){
   float a=i*2.4f,r=i?10.f+i*2.5f:0;
   clear=groundUser(top+V{r*sinf(a),0,r*cosf(a)},kind);
   if(clear){
    float w=kind==2?motorNose()+.86f:.34f;
    clear=Flight::trafficSpace(user.eye-V{0,.53f,0},{w,.89f,w},homeCar);
   }
   if(clear&&split){
    auto& other=who?backup:guest;
    if(len(user.eye-other.eye)<(kind==2?4.f:.8f))clear=false;
   }
  }
 }
 User safe=user;user=backup;motorChoice=prior;
 if(!clear){notice("No safe space here    /    Try another start");return false;}
 Flight::releaseSeat(who);
 if(!who){
  alight();watching=false;
  if(passengerCar&&!book.parked)Flight::keepPassenger();
  throttleInput=steeringInput=0;brakeInput=boostInput=false;
  if(!streetMode&&user.mode==2&&!book.parked)londonParkCar();
  if(kind==2){
   driveLookYaw=driveLookPitch=0;motorChoice=choice;wheelState={};wheelState.choice=choice;
   if(homeCar>=0){
    Actors::states[homeCar]=Actors::dormantCar();Actors::dents[homeCar]={};motorReset();
   }
  }
 }else{passengerCar=false;book.parked=false;}
 actor=safe;
 if(who)Actors::guest=guest.eye;
 notice(nearby?"Back on foot    /    City kept":len(dest.eye-safe.eye)>1?"Start occupied    /    Moved to clear ground":"Original start    /    City kept");
 return true;
}
void chooseGround06(int who){
 // A walking or driving preset ends a temporary flight from a ground
 // start. A controller sightseeing stop leaves the selected flight intact.
 auto& b=Flight::book;
 if(!replay&&b.start[who].valid&&b.start[who].mode>=4)b.approach[who]={};
}
void circleRespawn06(int who){
 // The aircraft picker may have replaced the original title-screen choice.
 // Keep the pause menu's original-start action distinct from this shortcut.
 auto& approach=Flight::book.approach[who];
 recover06(who,approach.valid?2:0);
}
