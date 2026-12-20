// London. Flooding takes the player out of the dry-deck controller at
// the current position. Swimming never warps them through a bulkhead.
static bool floodPlayer(int seat,int j,const M::Walker& w,V eye){
 if(streetMode||!M::OnDeck::ocean(M::vessel(j))||replay)return false;
 auto& b=M::fleet.boats[j];
 if(!b.damage.count&&!w.deck)return false;
 bool lost=M::Hull::sunk(b.damage);
 float surface=M::waterAt(j,w.deck?w.foot:M::Hull::helm(M::vessel(j)));
 float footY=w.deck?M::at(b,w.foot).y:eye.y-1.61f;
 if(w.deck&&(surface< -300||surface-footY<.83f)&&(!lost||M::wreck(j)))return false;
 if(!w.deck&&(!lost&&eye.y>surface+.22f||eye.y>datum()+1.8f))return false;
 auto& s=bath[seat];s={};s.wet=s.submerged=true;
 s.eye=eye;s.entry={eye.x,surface,eye.z};
 if(!lost||M::wreck(j)){
  s.hull=j+1;s.riding=true;
  s.anchor=M::Hull::local(b.damage,M::relative(b,eye-b.m.p));
 }
 if(w.deck)s.velocity=M::xyz(b,M::Hull::Frame(b.damage,w.foot.x).turn(M::OnDeck::motion[seat].drift));
 auto& u=seat?guest:user;third06[seat]=false;
 // Keep the actual view direction when the sloping cabin stops being
 // the player's reference frame.
 if(w.deck){
  V look=M::xyz(b,M::Hull::Frame(b.damage,w.foot.x).turn({cosf(w.yaw)*cosf(w.pitch),sinf(w.pitch),sinf(w.yaw)*cosf(w.pitch)}));
  u.yaw=atan2f(look.x,-look.z);
  u.pitch=atan2f(look.y,__builtin_sqrtf(look.x*look.x+look.z*look.z));
 }
 u.eye=lastFallEye06[seat]=eye;u.mode=1;u.v=u.vy=0;u.grounded=false;
 fallMotion06[seat]={};walkEase06[seat]=0;
 notice("Flooded deck    /    Look and swim through an opening");
 return true;
}
static bool floodDeck(){
 if(!M::active()||!floodPlayer(0,M::pilot(),M::fleet.seat.walk,M::station(M::pilot())))return false;
 M::release();return true;
}

// Gather nearby surviving panels once per input frame. Each half of a
// split ship has its own moving coordinate system. Keep the swept head
// and shoulders inside these boundaries until a real opening is clear.
struct WetPanel {V p,h;int half;};
static Phys::Pool<WetPanel> nearPanels;
static constexpr float swimRadius=.234f;
static int wetHull(V eye,V& local,bool diving){
 int best=0;float distance=1.e9f;
 for(int j=diving?0:Thames::first;j<M::total();j++){
  auto& b=M::fleet.boats[j];
  if((!diving&&!b.damage.count&&j<Thames::first)||(M::Hull::sunk(b.damage)&&!M::wreck(j)))continue;
  V d=eye-b.m.p;
  if(ab(d.x)>120||ab(d.z)>120)continue;
  int k=M::type(j);
  V p=M::Hull::local(b.damage,M::relative(b,d));
  if(M::Hull::parted(b.damage)&&len(M::at(b,p)-eye)>.025f)continue;
  if(ab(p.x)>M::Kit::length[k]+.55f||ab(p.z)>M::Kit::beam[k]+.55f||
     p.y< -9||p.y>M::Kit::height[k]+.55f)continue;
  if(dot(d,d)<distance){best=j+1;distance=dot(d,d);local=p;}
 }
 return best;
}
// Land in the ship's own frame and retain the approach heading. A pilot
// already aboard keeps control when the other player lands.
static bool takeFooting(int seat,int j,V foot){
 auto& b=M::fleet.boats[j];int v=M::vessel(j);
 int deck=M::OnDeck::nearestDeck(v,foot);
 V aim=M::Hull::Frame(b.damage,foot.x).undo(M::relative(b,forward(user.yaw,user.pitch)));
 M::Walker w={deck,foot,atan2f(aim.z,aim.x),atan2f(aim.y,__builtin_sqrtf(aim.x*aim.x+aim.z*aim.z))};
 bath[seat]={};walkEase06[seat]=0;fallMotion06[seat]={};third06[seat]=false;
 if(seat){
  // travel() has temporarily bound user to the guest.
  ShipGuest::reboard(j,w);user=guest;
 }else{
  if(M::wreck(j)){M::release();M::fleet.seat.driver=j+1;}
  else M::board(j);
  M::fleet.seat.walk=w;M::follow();
 }
 M::OnDeck::motion[seat]={{},true};
 lastFallEye06[seat]=user.eye;notice("On deck");return true;
}
// A step from the quay or the downward sweep of a jump. No search
// sideways, no requirement to hit a named deck or use a vehicle key.
static bool landOnHull(int seat,V feet,float drop,float ground){
 if(streetMode||replay||user.vy>0)return false;
 M::sync(simTick);
 for(int j=merseyMode?0:Thames::first;j<M::total();j++){
  if(!M::OnDeck::ocean(M::vessel(j)))continue;
  auto& b=M::fleet.boats[j];V d=feet-b.m.p;
  if(ab(d.x)>135||ab(d.z)>135||M::Hull::sunk(b.damage))continue;
  int v=M::vessel(j),t=M::type(j);
  V p=M::Hull::local(b.damage,M::relative(b,d));
  if(ab(p.x)>M::Kit::length[t]+.1f||ab(p.z)>M::Kit::beam[t]+.1f||
     p.y>M::Kit::height[t]+drop+1||p.y< -4)continue;
  M::Hull::Frame f(b.damage,p.x);
  if(!M::OnDeck::walkable(f))continue;
  float top=-500,step=user.grounded?.26f:.035f;
  M::Hull::each(b.damage,v,[&](const M::Hull::Piece& q){
   float y=q.p.y+q.h.y;
   if(y<=top||y>p.y+step||y<p.y-drop-.025f||q.h.y<.008f||
      ab(p.x-q.p.x)>q.h.x+.001f||ab(p.z-q.p.z)>q.h.z+.001f)return;
   top=y;
  });
  if(top< -400)continue;
  V foot={p.x,top,p.z};float y=M::at(b,foot).y;
  if(y<ground-.025f||y<M::waterAt(j,foot)-.68f||
     M::Hull::Cabin::blocked(b.cabins,v,foot)||
     !M::OnDeck::standing(v,b.damage,foot,.20f,true,false))continue;
  if(overlap(M::at(b,foot+V{0,.91f,0}),{.22f,.86f,.22f}))continue;
  return takeFooting(seat,j,foot);
 }
 return false;
}
// Use only support under the current stroke. The lower part of the swimming
// body can contact a rising bottom. The eye then rises as the legs extend.
struct WetFooting {int ship;V foot,eye;bool found;};
constexpr float wadeDepth=.68f;
constexpr float sprayEye=.31f;
constexpr float walkEye=1.692f;
static WetFooting shoreFooting(V eye,float stance,bool landing){
 float reach=mx(swimRadius,stance);
 float ceiling=eye.y-reach+(landing?.022f:.13f);
 float y=level({eye.x,ceiling,eye.z},1.41f);
 if(y<datum()-wadeDepth||y<-300||overlap({eye.x,y+.912f,eye.z},{soleWidth,.866f,soleWidth}))return {};
 return {-1,{eye.x,y,eye.z},{eye.x,y+walkEye,eye.z},true};
}
static WetFooting deckFooting(int j,V eye,float stance,bool landing){
 auto& b=M::fleet.boats[j];int v=M::vessel(j);
 if(!M::OnDeck::ocean(v))return {};
 V p=M::Hull::local(b.damage,M::relative(b,eye-b.m.p));
 M::Hull::Frame f(b.damage,p.x);
 if(!M::OnDeck::walkable(f))return {};
 float reach=mx(swimRadius,stance),top=-500;
 int half=M::Hull::parted(b.damage)&&p.x>=b.damage.seam;
 for(int n=0;n<nearPanels.n;n++){
  const auto& q=nearPanels[n];float y=q.p.y+q.h.y;
  if(q.half!=half||y<=top||y>p.y-reach+(landing?.022f:stance>0?.21f:.13f)||y<p.y-1.65f||
     ab(p.x-q.p.x)>q.h.x+.001f||ab(p.z-q.p.z)>q.h.z+.001f)continue;
  top=y;
 }
 if(top< -400)return {};
 V foot={p.x,top,p.z};
 if(M::at(b,foot).y<M::waterAt(j,foot+V{0,.04f,0})-wadeDepth||
    M::Hull::Cabin::blocked(b.cabins,v,foot)||!M::OnDeck::standing(v,b.damage,foot,.21f,true,false))
  return {};
 return {j,foot,M::at(b,foot+V{0,1.61f,0}),true};
}
static bool supportStroke(int seat,Swimmer& s,const WetFooting& contact,float dt){
 if(!contact.found){s.stance=0;return false;}
 V rise=contact.eye-user.eye;
 float remaining=len(rise),advance=2.35f*dt;
 if(remaining>advance){
  user.eye+=rise*(advance/remaining);
  s.stance=mx(swimRadius,(contact.ship<0?walkEye:1.61f)-remaining+advance);
  s.jumping=false;s.launch=s.kick=s.velocity.y=user.vy=0;
  if(contact.ship>=0)s.velocity={};
  s.riding=contact.ship>=0;
  return false;
 }
 user.eye=contact.eye;
 if(contact.ship>=0)return takeFooting(seat,contact.ship,contact.foot);
 user.grounded=true;user.v=user.vy=0;
 lastFallEye06[seat]=user.eye;fallMotion06[seat]={};walkEase06[seat]=0;s={};
 return true;
}
static bool stroke(int seat,float dt,V wish,bool fast,bool jump,float kick){
 auto& s=bath[seat];
 float dive=clamp(diveAxis(seat),-1,1);
 if(dive<-.08f||jump)s.stance=0;
 if(!s.hull)s.hull=wetHull(user.eye,s.anchor,true);
 const M::Boat* boat=s.hull?&M::fleet.boats[s.hull-1]:nullptr;
 if(boat&&M::Hull::sunk(boat->damage)&&!M::wreck(s.hull-1)){boat=nullptr;s.hull=0;s.riding=false;}
 static const M::Hull::Damage empty={};
 const auto& damage=boat?boat->damage:empty;
 M::Hull::Frame frame[]={M::Hull::Frame(damage,-100),M::Hull::Frame(damage,100)};
 nearPanels.n=0;
 float verticalCarry=0;
 float localWater=datum();
 if(boat){
  int j=s.hull-1,v=M::vessel(j);
  V carry=M::at(*boat,s.anchor)-user.eye;
  if(s.riding&&len(carry)<.70f){
   verticalCarry=carry.y;
   user.eye+=carry;
  }
  V q=M::relative(*boat,user.eye-boat->m.p);
  V p[]={frame[0].from(q),frame[1].from(q)};
  bool splitHull=M::Hull::parted(damage);
  s.anchor=M::Hull::local(damage,q);
  bool interior=M::Hull::interiorWater(damage,v,&boat->cabins,s.anchor,boat->m.p.y,localWater);
  s.riding=interior||s.stance>0;
  float margin=2.f+dt*11.f+ab(verticalCarry);
  auto add=[&](V pos,V h){
   int half=splitHull&&pos.x>=damage.seam;
   V d=p[half]-pos;
   if(ab(d.x)<h.x+margin&&ab(d.y)<h.y+margin&&ab(d.z)<h.z+margin)nearPanels.add({pos,h,half});
  };
  M::Hull::each(damage,v,[&](const M::Hull::Piece& panel){add(panel.p,panel.h);});
  auto& water=M::fleet.boats[j].cabins;
  M::Hull::Cabin::approach(water,v,s.anchor,M::Hull::Frame(damage,s.anchor.x).undo(M::relative(*boat,wish)));
  M::Hull::Cabin::panels(water,v,[&](int,V pos,V h,bool,int){add(pos,h);});
 }
 auto clear=[&](V q){
  if(boat&&nearPanels.n){
   V at=M::relative(*boat,q-boat->m.p);
   V p[]={frame[0].from(at),frame[1].from(at)};
   for(int i=0;i<nearPanels.n;i++){
    const auto& panel=nearPanels[i];V d=p[panel.half]-panel.p;
    float x=mx(0,ab(d.x)-panel.h.x),y=mx(0,ab(d.y)-panel.h.y),z=mx(0,ab(d.z)-panel.h.z);
    if(x*x+y*y+z*z<swimRadius*swimRadius)return false;
   }
  }
  return q.y>=M::Hull::seaBed()+swimRadius&&!overlap(q,{swimRadius,swimRadius,swimRadius});
 };
 float waterEye=localWater+sprayEye+(localWater==datum()?.72f:.06f)*swell(user.eye,simTick/60.f);
 if(localWater< -300)waterEye=user.eye.y-1.5f;
 if(jump&&localWater> -300)launch(s,localWater);
 bool deep=s.submerged||dive<-.08f||user.eye.y<localWater-.10f;
 float input=len(wish);
 float speed=(fast?(deep?3.65f:3.4f)*sprintSwim:(deep?2.37f:1.94f))*swimGain*kick;
 if(s.stance>0)speed+=(3.15f-speed)*clamp(s.stance/1.5f,0,1);
 V target=wish*(speed/mx(1,input));
 float lift=clamp(dot(wish,forward(user.yaw)),0,1)*clamp((sinf(user.pitch)-.1f)/.9f,0,1);
 if(s.jumping||s.stance>0)s.velocity.y=0;
 else if(dive<-.08f)target.y=dive*swimGain*(fast?5.7f*sprintSwim:3.65f);
 else if(s.kick>.08f&&dive<=.08f)target.y=mn((waterEye-user.eye.y)*9.f,s.kick);
 else if(dive>.08f)target.y=mn((waterEye-user.eye.y)*5.f,dive*swimGain*(fast?6.2f*sprintSwim:4.3f));
 else if(lift>.01f&&user.eye.y<waterEye)target.y=mn((waterEye-user.eye.y)*5.f,lift*speed);
 else if(deep&&input>.035f&&user.eye.y<localWater)s.velocity.y=0;
 else target.y=clamp((waterEye-user.eye.y)*(deep?4.f:7.5f),-1.55f,1.47f);
 s.kick*=expf(-3.1f*dt);
 float response=s.jumping?14.f:deep?6.1f:3.9f;
 s.velocity+=(target-s.velocity)*(1-expf(-response*dt));
 if(!deep&&!s.jumping&&s.stance<=0){
  user.vy+=((waterEye-user.eye.y)*85.f-15.f*user.vy)*dt;
  s.velocity.y=user.vy;
 }
 float dy=s.jumping?airborne(s,dt):s.velocity.y*dt;
 // All three directions are swept in both air and water. An overhead
 // edge stops a jump, and a stem or wall stops a stroke in the same place.
 int steps=1+int((len(s.velocity)*dt+ab(verticalCarry)+ab(dy))/.079f);
 for(int i=0;i<steps;i++)for(int axis=0;axis<3;axis++){
  float& speedAxis=axis==0?s.velocity.x:axis==1?s.velocity.z:s.velocity.y;
  float moveAxis=axis==2?dy-verticalCarry:speedAxis*dt;
  if(!moveAxis)continue;
  V q=user.eye;
  (axis==0?q.x:axis==1?q.z:q.y)+=moveAxis/steps;
  if(clear(q))user.eye=q;
  else{
   // Roll up a submerged nosing only when the adjacent tread really
   // supports us. Limit the lift per stroke and sweep both positions.
   if(boat&&axis!=2&&!s.jumping&&dive>=-.08f&&input>.05f){
    V local=M::Hull::local(damage,M::relative(*boat,q-boat->m.p));
    M::Hull::Frame slope(damage,local.x);
    if(M::OnDeck::walkable(slope)){
     V up=M::xyz(*boat,slope.turn({0,1,0}));
     V ahead=q+norm(wish)*swimRadius;
     auto tread=deckFooting(s.hull-1,ahead+up*.21f,s.stance,false);
     if(tread.found&&tread.foot.y<=local.y-swimRadius+.211f){
      V lift=up*(2.35f*dt/(2*steps));
      if(clear(user.eye+lift)){user.eye+=lift;dy=verticalCarry;user.vy=0;continue;}
     }
    }
   }
   // A rising head glances off the lip. Slide tangentially by at
   // most the current substep, without searching for a landing.
   if(boat&&axis==2&&moveAxis>0&&s.jumping&&input>.05f){
    V away=norm(wish)*(-moveAxis/steps);
    bool slide=false;
    for(int n=1;n<=6;n++){
     V shift=away*(n/6.f);
     if(!clear(user.eye+shift))break;
     if(clear(q+shift)){user.eye=q+shift;slide=true;break;}
    }
    if(slide)continue;
   }
   speedAxis=0;
   if(axis==2){
    dy=verticalCarry;user.vy=0;
    if(s.jumping&&moveAxis>0)s.launch=0;
   }
  }
 }
 if(dive>=-.08f&&(!s.jumping||s.launch<=0)){
  WetFooting support=boat?deckFooting(s.hull-1,user.eye,s.stance,s.jumping):WetFooting{};
  if(!support.found&&!boat)support=shoreFooting(user.eye,s.stance,s.jumping);
  if(supportStroke(seat,s,support,dt))return true;
 }
 if(s.jumping)splash(s,waterEye);
 if(boat){
  int k=M::type(s.hull-1);
  V q=M::Hull::local(damage,M::relative(*boat,user.eye-boat->m.p));s.anchor=q;
  if((M::Hull::parted(damage)&&len(M::at(*boat,q)-user.eye)>.025f)||
     ab(q.x)>M::Kit::length[k]+.69f||ab(q.z)>M::Kit::beam[k]+.69f||
     q.y>M::Kit::height[k]+.69f||q.y< -9.2f){s.hull=0;s.riding=false;}
 }
 s.submerged=dive<-.08f||user.eye.y<localWater+.15f;
 s.eye=lastFallEye06[seat]=user.eye;
 if(deep)user.vy=0;
 return true;
}
