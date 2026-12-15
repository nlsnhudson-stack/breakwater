// London. Flooding takes the player out of the dry-deck controller at
// the current position. Swimming never warps them through a bulkhead.
static bool floodPlayer(int seat,int j,const M::Walker& w,V eye){
 if(streetMode||j<Thames::first||replay)return false;
 auto& b=M::fleet.boats[j];
 if(!b.damage.count&&!w.deck)return false;
 bool lost=M::Hull::sunk(b.damage);
 float surface=M::waterAt(j,w.deck?w.foot:M::Hull::helm(M::vessel(j)));
 if(!lost&&eye.y>surface+.22f&&(!w.deck||M::at(b,w.foot).y>surface-.24f))return false;
 if(lost&&eye.y>datum()+1.8f)return false;
 auto& s=bath[seat];s={};s.wet=s.submerged=true;
 s.eye=eye;s.entry={eye.x,surface,eye.z};
 if(!lost||M::wreck(j)){
  s.hull=j+1;s.anchor=M::Hull::local(b.damage,M::relative(b,eye-b.m.p));
 }
 auto& u=seat?guest:user;third06[seat]=false;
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
  if((!diving&&!b.damage.count)||(M::Hull::sunk(b.damage)&&!M::wreck(j)))continue;
  V d=eye-b.m.p;
  if(ab(d.x)>120||ab(d.z)>120)continue;
  int k=M::type(j);
  V p=M::Hull::local(b.damage,M::relative(b,d));
  if(ab(p.x)>M::Kit::length[k]+.55f||ab(p.z)>M::Kit::beam[k]+.55f||
     p.y< -9||p.y>M::Kit::height[k]+.55f)continue;
  if(dot(d,d)<distance){best=j+1;distance=dot(d,d);local=p;}
 }
 return best;
}
// A swimmer on the exposed side of a listing deck can stand again.
// Project onto the real panel plane, in the moving half's local frame.
// Check the whole rise and approach so a ceiling cannot become a ladder.
static bool regainDeck(int seat,int j,V wish,bool jump){
 auto& b=M::fleet.boats[j];int v=M::vessel(j);
 if(!M::OnDeck::ocean(v)||M::Hull::sunk(b.damage)||user.eye.y<M::waterAt(j,bath[seat].anchor)-.14f)return false;
 V p=M::Hull::local(b.damage,M::relative(b,user.eye-b.m.p));
 M::Hull::Frame f(b.damage,p.x);
 if(f.a*f.c<.54f)return false;
 V step=f.undo(M::relative(b,len(wish)>.01f?norm(wish):forward(user.yaw)));
 step.y=0;step=norm(step);
 auto stand=[&](int deck,V foot){
  M::Walker w={deck,foot,user.yaw-atan2f(b.m.dir.x,-b.m.dir.z),user.pitch};
  bath[seat]={};walkEase06[seat]=0;fallMotion06[seat]={};third06[seat]=false;
  if(seat){
   // travel() has temporarily bound user to the guest.
   ShipGuest::reboard(j,w);user=guest;
  }else{
   M::board(j);M::fleet.seat.walk=w;M::follow();
  }
  lastFallEye06[seat]=user.eye;notice("Back on deck");return true;
 };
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
   return stand(M::OnDeck::nearestDeck(v,foot),foot);
  return false;
 }
 const auto& stops=M::OnDeck::stops[v-M::Kit::first];
 for(int k=0;k<M::OnDeck::count;k++){
  float y=stops[k].foot.y;
  if(y>p.y+.002f||p.y-y>.81f)continue;
  for(int i=0;i<=(jump?5:2);i++){
   V foot=p+step*(.19f*i);foot.y=y;
   if(M::Hull::parted(b.damage)&&(foot.x>=b.damage.seam)!=(p.x>=b.damage.seam))continue;
   float freeboard=M::at(b,foot).y-M::waterAt(j,foot);
   if(freeboard<-.075f||freeboard>(jump?1.13f:.52f))continue;
   if(M::Hull::Cabin::blocked(b.cabins,v,foot)||!M::OnDeck::standing(v,b.damage,foot,0,true))continue;
   bool blocked=false;
   for(int n=0;n<nearPanels.n&&!blocked;n++){
    auto& panel=nearPanels[n];
    if(panel.p.y+panel.h.y<=y+.05f||panel.p.y-panel.h.y>=y+1.80f)continue;
    for(int h=0;h<i;h++){
     V d=p+step*(h*.19f)-panel.p;
     if(ab(d.x)<panel.h.x+.24f&&ab(d.z)<panel.h.z+.24f){blocked=true;break;}
    }
   }
   if(blocked)continue;
   return stand(k+1,foot);
  }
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
  bool climbing=!s.jumping&&dive>=-.08f&&(dive>.08f||jump||len(wish)>.08f)&&user.eye.y>=M::waterAt(s.hull-1,s.anchor)-.14f;
  float margin=swimRadius+mx(climbing?2.f:.64f,dt*11.f)+ab(verticalCarry);
  M::Hull::each(damage,M::vessel(s.hull-1),[&](const M::Hull::Piece& panel){
   int half=splitHull&&panel.p.x>=damage.seam;
   V d=p[half]-panel.p;
   if(ab(d.x)<panel.h.x+margin&&ab(d.y)<panel.h.y+margin&&ab(d.z)<panel.h.z+margin)
    nearPanels.add({panel.p,panel.h,half});
  });
  if(!M::Hull::sunk(damage)){
   auto& water=M::fleet.boats[s.hull-1].cabins;
   int v=M::vessel(s.hull-1);
   M::Hull::Cabin::approach(water,v,s.anchor,M::Hull::Frame(damage,s.anchor.x).undo(M::relative(*boat,wish)));
   M::Hull::Cabin::panels(water,v,[&](int,V pos,V h,bool,int){
    int half=splitHull&&pos.x>=damage.seam;
    if(len(p[half]-pos)<4)nearPanels.add({pos,h,half});
   });
  }
  if(climbing&&regainDeck(seat,s.hull-1,wish,jump||dive>.08f))return true;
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
  if(ab(q.x)>M::Kit::length[k]+.69f||ab(q.z)>M::Kit::beam[k]+.69f||
     q.y>M::Kit::height[k]+.69f||q.y< -9.2f)s.hull=0;
 }
 if(!s.jumping&&!s.hull&&dive>=-.08f&&user.eye.y>=datum()+.15f){
  s.submerged=false;s.velocity.y=0;
 }
 s.eye=lastFallEye06[seat]=user.eye;user.vy=0;
 return true;
}
