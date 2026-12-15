// Two separate jump presses from the same input and player. The first
// press passes through to ordinary walking immediately, with no delay.
struct JumpPair06 {
 double until;
 int mode,button;
 bool take(int state,int source,double stamp){
  bool toggle=until>0&&stamp<=until&&mode==state&&button==source;
  until=toggle?0:stamp+.34;mode=state;button=source;
  return toggle;
 }
};
static JumpPair06 jumpPair06[2];
static bool jumpFlight06(int who){
 auto& u=who?guest:user;
 if(pause||help||replay||Menu::blocks(who)||Flight::aboard(who)||!canKit06(who)||
    (u.mode!=0&&u.mode!=1)||Swim::current(who,u)||(pad.buttons&32)||
    (who?ShipGuest::active():Marine::active()||serviceBusy()||(merseyMode&&HavenLife::rider.route))){
  jumpPair06[who]={};return false;
 }
 int source=tap(4096)?1:pressed[who?'U':32]?2:0;
 if(!source||!jumpPair06[who].take(u.mode,source,now()))return false;
 if(u.mode==1){
  u.mode=0;u.v=u.vy=0;u.grounded=false;u.eye.y+=.42f;
  notice("Flying    /    Sprint to fly faster    /    Double jump to land");
 }else{
  // groundUser uses the active user slot for both walking and swimming.
  User old=user;if(who)user=guest;
  V p=user.eye;
  // Stay within level()'s 400 m downward search even at maximum altitude.
  if(p.y>390)p.y=390;
  bool landed=groundUser(p,1);
  if(who){guest=user;user=old;}
  notice(landed?"On foot":"No safe landing here");
 }
 fallMotion06[who]={};walkEase06[who]=pace06[who]=0;
 lastFallEye06[who]=u.eye;return true;
}
