// Passenger state is separate from the rigid bodies and is reset on a load.
int liftBank=-1,liftHere,liftTarget,liftTravel,liftTicks;
void alight(){
 Actors::riding=-1;liftBank=-1;liftTicks=liftTravel=0;
}
bool serviceBusy(){return liftBank>=0||Actors::riding>=0;}
bool checkStop(Details::Bank& b,int j){
 auto&s=b.stops[j];
 auto test=[&](V p){bool hit=false;query(p,{.004f,.004f,.004f},[&](int r){if(boxes[r].group==s.group)hit=true;});return hit;};
 if(!test(s.pos+V{-b.side*1.109f,1.06f,b.side*.241f})||!test(s.pos+V{b.side*.39f,1.18f,b.side*.108f}))return false;
 bool ground=false;
 query(s.exit-V{0,.074f,0},{.02f,.08f,.02f},[&](int r){const auto& q=boxes[r];if(q.group==s.group&&q.s.y>.139f&&q.p.y+q.s.y*.5f<=s.exit.y+.012f)ground=true;});
 return ground&&!Live::overlap(s.exit+V{0,.926f,0},{.246f,.897f,.246f});
}
void tripMessage(){
 auto& b=Details::banks[liftBank];char s[140];
 sprintf(s,"%.18s   /   %d > %d    PgUp/Dn   Enter",b.name,liftHere,liftTarget);notice(s);feedbackUntil=now()+120;
}
// Frame the rider in vessel-local metres. The same fixed simulation step
// advances the hull and the viewpoint, including through bends and stops.
namespace Thames {static V deckEye(int id,V local);}
namespace Deck {
struct Bounds {float min,max,width,floor;};
constexpr Bounds zones[]={
 {-.56f,1.97f,.68f,.684f}, // open launch
 {-2.91f,1.67f,.59f,.684f}, // enclosed launch
 {-15.25f,-13.26f,3.12f,1.50f}, // clipper aft deck
 {-10.79f,2.67f,.63f,3.691f}, // sightseeing upper aisle
 {-6.82f,-5.15f,1.17f,1.57f}, // tug work deck
 {-11.67f,-11.28f,3.42f,1.62f} // barge crossing
};
float along,side,turn,tilt;bool firstPerson;
bool on(int id){return id>=Actors::Passage::berth&&id<Actors::nCars;}
int type(int id){return Actors::seeds[id].kind-12;}
V right(V f){return {-f.z,0,f.x};}
int nearest(V eye,float cap){
 int best=-1;
 for(int i=Actors::Passage::berth;i<Actors::nCars;i++){
  auto& a=Actors::states[i];auto& d=Actors::dents[i];
  if(d.disabled||a.hidden)continue;
  V q=Actors::localHit(i,eye);
  int k=type(i);
  float x=mx(0,ab(q.x)-Actors::Passage::length[k]);
  float z=mx(0,ab(q.z)-Actors::Passage::beam[k]);
  float y=mx(0,ab(q.y-2.2f)-2.2f);
  float score=x*x+y*y+z*z;
  if(score>=cap||q.y<-.51f||q.y>8.7f)continue;
  // A span over the water must not teleport a walker through the bridge.
  if(q.y>4.8f&&floorY(eye,2)>a.p.y+3.f)continue;
  best=i;cap=score;
 }
 return best;
}
void tick(int id){
 auto& a=Actors::states[id];auto bounds=zones[type(id)];
 float d=2.23f/60.f;
 along=clamp(along+(keys['W']-keys['S'])*d,bounds.min,bounds.max);
 side=clamp(side+(keys['D']-keys['A'])*d,-bounds.width,bounds.width);
 if(!split){
  turn+=(keys[39]-keys[37])*.034f;
  tilt=clamp(tilt+(keys[38]-keys[40])*.024f,-1.29f,1.28f);
 }
 user.eye=Thames::deckEye(id,{along,bounds.floor+1.61f,side});
 user.yaw=atan2f(a.dir.x,-a.dir.z)+turn;user.pitch=tilt;
}
void board(int id){
 auto& z=zones[type(id)];
 along=(z.min+z.max)*.5f;side=turn=0;tilt=-.09f;firstPerson=false;
 Actors::riding=id;user.mode=0;user.v=user.vy=0;user.grounded=false;tick(id);
 notice("Thames   /   WASD deck   V helm   C view   G leave");
}
Camera view(int id){
 auto& a=Actors::states[id];
 V f=forward(user.yaw,user.pitch);
 if(firstPerson)return look(user.eye,user.eye+f);
 float length=Actors::Passage::length[type(id)];
 V o=a.p+V{0,zones[type(id)].floor+1.77f,0};
 V dir=norm(-f+V{0,.43f,0});float back=length*1.48f+6.2f;V normal;
 ray(o,dir,back,normal);
 return look(o+dir*mx(.51f,back-.31f),o+a.dir*(length*.12f)-V{0,.942f,0});
}
void exit(int id){
 auto& a=Actors::states[id];V r=right(a.dir);
 float w=Actors::Passage::beam[type(id)];
 alight();
 // Search both sides for a real pier or quay with headroom. Over open
 // water G returns to the free camera instead of snapping to a riverbed.
 for(int i=0;i<7;i++)for(int sign=-1;sign<=1;sign+=2){
  V landing=a.p+a.dir*along+r*(sign*(w+.69f+.59f*i));
  float y=level(landing+V{0,4.1f,0},4.f);
  if(y< -3.5f||y<a.p.y+.45f)continue;
  landing.y=y;
  if(overlap(landing+V{0,.91f,0},{.264f,.864f,.264f}))continue;
  user.eye=landing+V{0,1.692f,0};user.mode=1;user.grounded=true;
  notice("Left boat   /   Waterfront");return;
 }
 user.eye.y=mx(user.eye.y,a.p.y+Actors::Passage::height[type(id)]+1.82f);
 user.mode=0;user.grounded=false;notice("Left boat   /   Free flight");
}
}
bool railAccess(int id,V eye){
 if(id<Actors::nCars||id>=Actors::nFleet)return true;
 auto& tr=Actors::trains[id-Actors::nCars];
 if(Actors::suspended[Actors::seeds[id].route-Actors::nLanes])return false;
 if(!Phys::pieces)return true;
 int mask=Actors::railDoors(id);
 if(!mask)return true;
 float dist=1.e7f;int nearest=0;auto& a=Actors::states[id];
 for(int k=0;k<6;k++){
  float d=ab(dot(eye-a.p,a.dir)-((k/2-1)*16.25f+(k&1?4.2f:-4.2f)));
  if(d<dist){dist=d;nearest=k;}
 }
 tr.closed=mask;
 return !(mask&(1<<nearest));
}
void useService(){
 if(liftBank>=0){
  if(liftTravel)return;
  auto& b=Details::banks[liftBank];
  if(liftTarget==liftHere){alight();notice("Lift cancelled");return;}
  if(!checkStop(b,liftHere)||!checkStop(b,liftTarget)){alight();notice("Lift landing out of service");return;}
  liftTicks=0;liftTravel=46+ab(float(liftTarget-liftHere))*12;notice("Lift in motion");return;
 }
 if(Actors::riding>=0){
  int id=Actors::riding;auto&a=Actors::states[id];
  if(Deck::on(id)){Deck::exit(id);return;}
  if(!railAccess(id,user.eye)&&!Actors::suspended[Actors::seeds[id].route-Actors::nLanes]){
   notice("Platform damaged   /   Stay aboard");return;
  }
  float off=id>=Actors::nCars?Actors::trains[id-Actors::nCars].side*2.88f:-2.6f;
  V verge=a.p+Deck::right(a.dir)*off+V{0,1,0};
  alight();if(!groundUser(verge,1))user.mode=0;notice("Left service");return;
 }
 if(user.mode==1){
  for(int i=0;i<Details::nBanks;i++){
   auto& b=Details::banks[i];V delta=user.eye-b.stops[0].pos;
   if(ab(delta.x)>3||ab(delta.z)>3.5f)continue;
   for(int j=0;j<b.n;j++){
    V d=user.eye-b.stops[j].pos-V{0,1.68f,0};
    if(ab(d.y)>.72f||d.z*b.side<.2f||dot(d,d)>10.6f)continue;
    if(!checkStop(b,j)){notice("Lift out of service");return;}
    liftBank=i;liftHere=j;liftTarget=j?0:b.n-1;tripMessage();return;
   }
  }
 }
 int id=Actors::followNearest(user.eye);
 float nearest=id<0?36.f:mn(36.f,Actors::sq(user.eye-Actors::states[id].p));
 int ship=Deck::nearest(user.eye,nearest);
 if(ship>=0){Deck::board(ship);return;}
 if(id>=0&&len(user.eye-Actors::states[id].p)<14){
  if(!railAccess(id,user.eye)){notice("Rail access closed");return;}
  Actors::riding=id;user.mode=0;user.v=user.vy=0;
  notice(Actors::seeds[id].kind==1?"Bus    /    G to leave":"Train    /    G to leave");return;
 }
 notice("Stand near a lift, bus, train or boat");
}
void serviceTick(){
 if(Actors::riding>=0){
  int id=Actors::riding;auto&a=Actors::states[id];
  if(Deck::on(id)){Deck::tick(id);return;}
  user.eye=a.p+V{0,Actors::seeds[id].kind==1?3.2f:2.f,0};return;
 }
 if(liftBank<0||!liftTravel)return;
 auto&b=Details::banks[liftBank];auto&q=b.stops[liftTarget];auto&p=b.stops[liftHere];
 if(!checkStop(b,liftTarget)||!checkStop(b,liftHere)){
  if(checkStop(b,liftHere))user.eye=p.exit+V{0,1.69f,0};
  alight();notice("Service interrupted");return;
 }
 float t=clamp(float(++liftTicks-18)/(liftTravel-32),0,1);t=t*t*(3-2*t);
 user.eye=p.exit+(q.exit-p.exit)*t+V{0,1.69f,0};
 if(liftTicks>=liftTravel){alight();notice("Lift arrived");user.yaw=b.side==1?3.14159f:0;user.pitch=0;}
}
Camera passenger(){
 int id=Actors::riding;auto& a=Actors::states[id];
 if(Deck::on(id))return Deck::view(id);
 V o=user.eye,dir=norm(-a.dir+V{0,.39f,0});float back=Actors::seeds[id].kind==1?14:22;V normal;
 ray(o,dir,back,normal);return look(o+dir*mx(.4f,back-.2f),o+a.dir*3.5f-V{0,.75f,0});
}
void serviceControls(){
 if(Deck::on(Actors::riding)){
  if(pressed['C'])Deck::firstPerson=!Deck::firstPerson;
  Deck::turn+=dragX*.0036f;Deck::tilt=clamp(Deck::tilt-dragY*.0036f,-1.29f,1.28f);
 }
 if(pressed['G']||(liftBank>=0&&pressed[13]))useService();
 if(liftBank>=0&&!liftTravel&&(pressed[33]||pressed[34])){
  liftTarget=int(clamp(liftTarget+float(int(pressed[33])-int(pressed[34])),0,Details::banks[liftBank].n-1));
  tripMessage();
 }
}

