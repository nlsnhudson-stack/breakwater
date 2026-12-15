namespace Marine {
static int select(int kind){
 sync(simTick);int best=-1;float range=1.e9f;
 for(int j=0;j<total();j++){
  auto& b=fleet.boats[j];if(type(j)!=kind||Hull::sunk(b.damage))continue;
  if(!merseyMode&&!Thames::canPilot(j))continue;
  float score=len(b.m.p-user.eye)+(b.damage.count?30000:0);
  if(score<range){best=j;range=score;}
 }
 return best;
}
static void visit(int kind){
 if(replay||U(kind)>=9)return;
 if(!merseyMode||Flight::active()||user.mode==2)havenTravel();
 HavenLife::reset();
 int j=select(kind);
 if(j<0){notice("All lost    /    Reset city to restore the fleet");return;}
 board(j);
}
static bool wantsBoard(){
 if(active()||user.mode==2||Flight::active()||watching||(merseyMode&&HavenLife::rider.route))return false;
 if(!pressed['V']&&!tap(32768))return false;
 if(Thames::onDeck()){
  int j=Actors::riding-Actors::Passage::berth;sync(simTick);
  if(Thames::canPilot(j))board(j);else notice("Helm unavailable");
  return true;
 }
 if(serviceBusy())return false;
 Camera c=getCamera();float d=190;V n;
 ray(c.eye,c.dir,d,n);
 int j=trace(c.eye,c.dir,d,n);
 if(!merseyMode&&j<0){
  int actor=Deck::nearest(user.eye,4.65f*4.65f);
  j=actor>=0?actor-Actors::Passage::berth:Thames::alongside(user.eye);
 }else if(j<0){
  float best=4.65f;
  for(int k=0;k<count;k++){
   auto& b=fleet.boats[k];if(Hull::sunk(b.damage))continue;
   V p=relative(b,user.eye-b.m.p);
   if(p.y<0||p.y>Kit::height[type(k)]+2)continue;
   V delta={mx(0,ab(p.x)-Kit::length[type(k)]),0,mx(0,ab(p.z)-Kit::beam[type(k)])};
   if(len(delta)<best){best=len(delta);j=k;}
  }
 }
 if(j<0||station(j).y<Helm::waterline()-.17f||(!merseyMode&&!Thames::canPilot(j)))return false;
 board(j);return true;
}
static bool controls(float dt){
 if(!active())return wantsBoard();
 if(Flight::active()||user.mode!=0||watching||len(user.eye-station(pilot()))>1.25f){release();return false;}
 auto& seat=fleet.seat;int j=pilot();auto& b=fleet.boats[j];
 if(pressed['F']||exitPad06()){depart(true);return true;}
 if(pressed['V']||tap(32768)){
  if(seat.walk.deck){seat.walk={};follow();notice("Back at the helm");}
  else depart(false);
  return true;
 }
 if(pressed['C']||tap(16384))seat.inside=!seat.inside;
 if(!merseyMode&&j<Thames::first&&(pressed['G']||tap(128))){Thames::walk(j);return true;}
 bool next=type(j)>=6&&(pressed['G']||tap(128));
 float dx=dragX*.0036f*sensitivity+dt*(2.f*(!split)*(keys[39]-keys[37])+2.68f*axisPad(pad.rx));
 float dy=(-dragY*.0036f*sensitivity+dt*2.68f*axisPad(pad.ry))*(invertLook?-1.f:1.f)+dt*1.67f*(!split)*(keys[38]-keys[40]);
 float drive=keys['W']-keys['S']+axisPad(pad.ly),turn=keys['D']-keys['A']+axisPad(pad.lx);
 if(next||seat.walk.deck){
  throttle=rudder=0;brake=false;
  if(!next){seat.walk.yaw+=dx;seat.walk.pitch=clamp(seat.walk.pitch+dy,-1.45f,1.45f);}
  if(!walkDeck(seat.walk,vessel(j),b.damage,drive,turn,dt,next))notice("Deck unsafe    /    Back at the helm");
  else if(next)notice(deckName(vessel(j),seat.walk.deck));
 }else{
  seat.offset+=dx;seat.offset-=Helm::tau*fl((seat.offset+3.14159265f)/Helm::tau);
  seat.pitch=clamp(seat.pitch+dy,-1.29f,1.23f);
  throttle=clamp(drive+(int(pad.rt)-int(pad.lt))/255.f,-1,1);
  rudder=clamp(turn,-1,1);brake=keys[32]||(pad.buttons&4096);
 }
 follow();
 radius=clamp(radius+wheelTicks+float(pressed[221])-float(pressed[219]),.75f,18.f);
 if((!split||mouseX<W/2||(!hitClick&&!bigClick))&&(hitClick||bigClick||pressed['X'])){
  pointCamera(view(),hitClick||bigClick,true);
  if(!Toy::use(bigClick?mx(radius,13.f):radius))notice("Aim at a surface");
 }
 return true;
}
}
