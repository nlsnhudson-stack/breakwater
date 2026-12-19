// London. Flooding takes the player out of the dry-deck controller at
// the current position. Swimming never warps them through a bulkhead.
static bool floodPlayer(int seat,int j,const M::Walker& w,V eye){
 if(streetMode||j<Thames::first||replay)return false;
 auto& b=M::fleet.boats[j];
 if(!b.damage.count&&!w.deck)return false;
 bool lost=M::Hull::sunk(b.damage);
 float surface=M::waterAt(j,w.deck?w.foot:M::Hull::helm(M::vessel(j)));
 // Hand over while the player can still see the water rising around
 // them: waist-deep in a cabin, or eye near the surface on deck.
 // A dry air pocket carried below the sea stays local to the hull;
 // it must never be resolved by teleporting the player outside.
 float footY=w.deck?M::at(b,w.foot).y:eye.y-1.61f;
 bool wading=surface>-300&&footY<surface-.55f;
 bool airPocket=lost&&w.deck&&surface<=-300&&eye.y<datum()-.2f;
 if((!lost||(M::wreck(j)&&w.deck))&&!wading&&!airPocket&&eye.y>surface+.22f&&(!w.deck||footY>surface-.24f))return false;
 if(lost&&!w.deck&&eye.y>datum()+1.8f)return false;
 auto& s=bath[seat];s={};s.wet=s.submerged=true;
 s.eye=eye;s.entry={eye.x,surface,eye.z};
 if(!lost||M::wreck(j)){
  s.hull=j+1;s.anchor=M::Hull::local(b.damage,M::relative(b,eye-b.m.p));
 }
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
 M::OnDeck::motion[seat].grounded=true;
 lastFallEye06[seat]=user.eye;notice("On deck");return true;
}
// A step from the quay or the downward sweep of a jump. No search
// sideways, no requirement to hit a named deck or use a vehicle key.
static bool landOnHull(int seat,V feet,float drop,float ground){
 if(streetMode||replay||user.vy>0)return false;
 M::sync(simTick);
 for(int j=Thames::first;j<M::total();j++){
  auto& b=M::fleet.boats[j];V d=feet-b.m.p;
  if(ab(d.x)>135||ab(d.z)>135||M::Hull::sunk(b.damage))continue;
  int v=M::vessel(j),t=M::type(j);
  V p=M::Hull::local(b.damage,M::relative(b,d));
  if(ab(p.x)>M::Kit::length[t]+.1f||ab(p.z)>M::Kit::beam[t]+.1f||
     p.y>M::Kit::height[t]+drop+1||p.y< -4)continue;
  M::Hull::Frame f(b.damage,p.x);
  if(f.c*f.a<.54f)continue;
  float top=-500,step=user.grounded?.26f:.035f;
  M::Hull::each(b.damage,v,[&](const M::Hull::Piece& q){
   float y=q.p.y+q.h.y;
   if(y<=top||y>p.y+step||y<p.y-drop-.025f||q.h.y<.008f||
      ab(p.x-q.p.x)>q.h.x+.001f||ab(p.z-q.p.z)>q.h.z+.001f)return;
   top=y;
  });
  if(top< -400)continue;
  V foot={p.x,top,p.z};float y=M::at(b,foot).y;
  if(y<ground-.025f||y<M::waterAt(j,foot)-.12f||
     M::Hull::Cabin::blocked(b.cabins,v,foot)||
     !M::OnDeck::standing(v,b.damage,foot,0,true,false))continue;
  if(overlap(M::at(b,foot+V{0,.91f,0}),{.22f,.86f,.22f}))continue;
  return takeFooting(seat,j,foot);
 }
 return false;
}
// A swimmer on the exposed side of a listing deck can stand again.
// Project onto the real panel plane, in the moving half's local frame.
// Check the whole rise and approach so a ceiling cannot become a ladder.
static bool regainDeck(int seat,int j,V wish,bool jump){
 auto& b=M::fleet.boats[j];int v=M::vessel(j);
 if(!M::OnDeck::ocean(v)||user.eye.y<M::waterAt(j,bath[seat].anchor)-.14f)return false;
 V p=M::Hull::local(b.damage,M::relative(b,user.eye-b.m.p));
 M::Hull::Frame f(b.damage,p.x);
 if(f.a*f.c<.54f)return false;
 // A door may lead from a flooded cabin to a dry passage below sea
 // level. Stand on a surviving floor, or resume falling over a cut.
 int id=M::Hull::Cabin::plan(v).find(p);
 if(id>=0&&!bath[seat].jumping){
  V foot=p;foot.y=-500;
  for(int n=0;n<nearPanels.n;n++){
   auto& q=nearPanels[n];float top=q.p.y+q.h.y;
   if(M::Hull::parted(b.damage)&&q.half!=(p.x>=b.damage.seam))continue;
   if(top>p.y||top<=foot.y||p.y-top>1.68f||q.h.y<.008f)continue;
   if(M::OnDeck::under(p,{q.p,q.h}))foot.y=top;
  }
  bool air=M::waterAt(j,p)<-300;
  if(air&&foot.y< -400)foot.y=p.y-1.61f;
  if(foot.y> -400&&(air||M::at(b,foot).y>=M::waterAt(j,p)-.17f)&&
     !M::Hull::Cabin::blocked(b.cabins,v,foot)&&M::OnDeck::standing(v,b.damage,foot,0,true,false))
   return takeFooting(seat,j,foot);
 }
 if(M::Hull::sunk(b.damage))return false;
 V step=f.undo(M::relative(b,len(wish)>.01f?norm(wish):forward(user.yaw)));
 step.y=0;step=norm(step);
 if(M::Hull::inBilge(b.damage,v,p)){
  // The stairs are real treads, not named landings. Find the highest
  // surviving step directly under the swimmer's shoulders.
  V foot=p;foot.y=-500;
  for(int n=0;n<nearPanels.n;n++){
   const auto& q=nearPanels[n];float top=q.p.y+q.h.y;
   if(top>p.y||top<foot.y||p.y-top>.81f)continue;
   if(M::OnDeck::under(p,{q.p,q.h}))foot.y=top;
  }
  if(foot.y> -400&&M::at(b,foot).y>=M::waterAt(j,foot)-.17f&&
     M::OnDeck::standing(v,b.damage,foot,0,true,false))
   return takeFooting(seat,j,foot);
  return false;
 }
 // Probe real, surviving tops in front of the player. A surface jump
 // can catch a higher lip only after the eye clears its edge.
 float water=M::waterAt(j,p);
 for(int i=0;i<=(jump?5:2);i++){
  V foot=p+step*(.16f*i);
  if(M::Hull::parted(b.damage)&&(foot.x>=b.damage.seam)!=(p.x>=b.damage.seam))continue;
  float top=-500;
  for(int n=0;n<nearPanels.n;n++){
   const auto& q=nearPanels[n];float y=q.p.y+q.h.y;
   if(y<=top||y>p.y+.003f||y<p.y-1.53f||q.h.y<.008f||
      ab(foot.x-q.p.x)>q.h.x+.001f||ab(foot.z-q.p.z)>q.h.z+.001f)continue;
   top=y;
  }
  if(top< -400)continue;
  foot.y=top;float elevation=M::at(b,foot).y;
  if(elevation<M::waterAt(j,foot)-.12f||elevation-water>(jump?1.12f:.4f))continue;
  if(M::Hull::Cabin::blocked(b.cabins,v,foot)||!M::OnDeck::standing(v,b.damage,foot,0,true,false))continue;
  bool blocked=false;
  for(int n=0;n<nearPanels.n&&!blocked;n++){
   auto& panel=nearPanels[n];
   if(panel.p.y+panel.h.y<=top+.05f||panel.p.y-panel.h.y>=top+1.80f)continue;
   for(int h=0;h<i;h++){
    V d=p+step*(h*.16f)-panel.p;
    if(ab(d.x)<panel.h.x+.24f&&ab(d.z)<panel.h.z+.24f){blocked=true;break;}
   }
  }
  if(!blocked)return takeFooting(seat,j,foot);
 }
 return false;
}
static bool escape(int seat,float dt,V wish,bool fast,bool jump,float kick){
 auto& s=bath[seat];
 float dive=clamp(diveAxis(seat),-1,1);
 if(jump)dive=1;
 bool diving=s.submerged||dive<-.08f;
 if(!s.hull)s.hull=wetHull(user.eye,s.anchor,diving||jump||s.jumping);
 if(!s.hull&&!diving)return false;
 s.submerged=true;
 const M::Boat* boat=s.hull?&M::fleet.boats[s.hull-1]:nullptr;
 if(boat&&M::Hull::sunk(boat->damage)&&!M::wreck(s.hull-1)){boat=nullptr;s.hull=0;}
 static const M::Hull::Damage empty={};
 const auto& damage=boat?boat->damage:empty;
 M::Hull::Frame frame[]={M::Hull::Frame(damage,-100),M::Hull::Frame(damage,100)};
 nearPanels.n=0;
 float verticalCarry=0;
 if(boat){
  // Carry a swimmer inside the volume with the ship, including roll
  // and pitch. Ignore discontinuities from a reset or a restored tape.
  V carried=M::at(*boat,s.anchor);
  if(len(carried-user.eye)<2.4f){
   verticalCarry=clamp(carried.y-user.eye.y,-.52f,.52f);
   user.eye=carried;
  }
  V q=M::relative(*boat,user.eye-boat->m.p);
  V p[]={frame[0].from(q),frame[1].from(q)};
  bool splitHull=M::Hull::parted(damage);
  int ship=M::vessel(s.hull-1);
  bool dry=ship>=M::Kit::first&&M::Hull::Cabin::plan(ship).find(s.anchor)>=0&&M::waterAt(s.hull-1,s.anchor)<-300;
  bool climbing=dry||dive>=-.08f&&(dive>.08f||jump||len(wish)>.08f)&&user.eye.y>=M::waterAt(s.hull-1,s.anchor)-.14f;
  float margin=swimRadius+mx(climbing?2.f:.64f,dt*11.f)+ab(verticalCarry);
  M::Hull::each(damage,M::vessel(s.hull-1),[&](const M::Hull::Piece& panel){
   int half=splitHull&&panel.p.x>=damage.seam;
   V d=p[half]-panel.p;
   if(ab(d.x)<panel.h.x+margin&&ab(d.y)<panel.h.y+margin&&ab(d.z)<panel.h.z+margin)
    nearPanels.add({panel.p,panel.h,half});
  });
  if(!M::Hull::sunk(damage)||M::wreck(s.hull-1)){
   auto& water=M::fleet.boats[s.hull-1].cabins;
   int v=M::vessel(s.hull-1);
   M::Hull::Cabin::approach(water,v,s.anchor,M::Hull::Frame(damage,s.anchor.x).undo(M::relative(*boat,wish)));
   M::Hull::Cabin::panels(water,v,[&](int,V pos,V h,bool,int){
    int half=splitHull&&pos.x>=damage.seam;
    if(len(p[half]-pos)<4)nearPanels.add({pos,h,half});
   });
  }
  if(climbing&&regainDeck(seat,s.hull-1,wish,s.jumping||jump||dive>.08f))return true;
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
  return q.y>=datum()-220.f&&M::Helm::thames(q)&&!overlap(q,{swimRadius,swimRadius,swimRadius});
 };
 // A deliberate upward look lifts a forward stroke. Reverse and lateral
 // strokes stay level, and explicit dive or rise always takes priority.
 float localWater=boat?M::waterAt(s.hull-1,s.anchor):datum();
 float waterEye=localWater+.31f+(localWater==datum()?.72f:.06f)*swell(user.eye,simTick/60.f);
 if(localWater< -300)waterEye=user.eye.y;
 if(jump&&localWater> -300)launch(s,localWater);
 float speed=(fast?3.65f*sprintSwim:2.37f)*swimGain*kick,input=len(wish);
 V target=wish*(speed/mx(1,input));
 float rise=clamp((waterEye-user.eye.y)*4,-1.55f,1.47f);
 float lift=clamp(dot(wish,forward(user.yaw)),0,1)*clamp((sinf(user.pitch)-.1f)/.9f,0,1);
 if(s.jumping)s.velocity.y=0;
 else if(dive<-.08f)target.y=dive*swimGain*(fast?5.7f*sprintSwim:3.65f);
 else if(dive>.08f)target.y=mn((waterEye-user.eye.y)*5.f,dive*swimGain*(fast?6.2f*sprintSwim:4.3f));
 else if(lift>.01f&&user.eye.y<waterEye)target.y=mn((waterEye-user.eye.y)*5.f,lift*speed);
 else if(input>.035f&&user.eye.y<localWater)s.velocity.y=0;
 else target.y=rise;
 s.velocity+=(target-s.velocity)*(1-expf(-6.1f*dt));
 // A descending ceiling can take the player down, but open water
 // must not travel downwards with a foundering ship. Sweep the relative
 // rise too so this cancellation only succeeds through a clear opening.
 float dy=s.jumping?airborne(s,dt):s.velocity.y*dt;
 int steps=1+int((len(s.velocity)*dt+ab(verticalCarry)+ab(dy))/.079f);
 for(int i=0;i<steps;i++)for(int axis=0;axis<3;axis++){
  float& speedAxis=axis==0?s.velocity.x:axis==1?s.velocity.z:s.velocity.y;
  float moveAxis=axis==2?dy-verticalCarry:speedAxis*dt;
  if(!moveAxis)continue;
  V q=user.eye;
  (axis==0?q.x:axis==1?q.z:q.y)+=moveAxis/steps;
  if(clear(q))user.eye=q;
  else{
   // At a hull lip the swimmer's head can catch the projecting trim
   // while pressing forward. Slide out by at most one handspan, checking
   // every intermediate position. A solid overhead still stops the jump.
   if(boat&&axis==2&&moveAxis>0&&s.jumping&&input>.05f){
    V away=norm(wish)*-.025f;
    bool passed=false;
    for(int n=1;n<=7;n++){
     V shift=away*n;
     if(!clear(user.eye+shift))break;
     if(clear(q+shift)){user.eye=q+shift;passed=true;break;}
    }
    if(passed)continue;
   }
   speedAxis=0;
   if(axis==2){
    dy=verticalCarry;
    if(s.jumping){if(moveAxis>0)s.launch=0;else s.jumping=false;}
   }
  }
 }
 if(s.jumping)splash(s,waterEye);
 if(boat){
  int k=M::type(s.hull-1);
  V q=M::Hull::local(damage,M::relative(*boat,user.eye-boat->m.p));s.anchor=q;
  if((M::Hull::parted(damage)&&len(M::at(*boat,q)-user.eye)>.025f)||
     ab(q.x)>M::Kit::length[k]+.69f||ab(q.z)>M::Kit::beam[k]+.69f||
     q.y>M::Kit::height[k]+.69f||q.y< -9.2f)s.hull=0;
 }
 if(!s.jumping&&!s.hull&&dive>=-.08f&&user.eye.y>=datum()+.15f){
  s.submerged=false;s.velocity.y=0;
 }
 s.eye=lastFallEye06[seat]=user.eye;user.vy=0;
 return true;
}
