// London. Flooding takes the player out of the dry-deck controller at
// the current position. Swimming never warps them through a bulkhead.
static bool floodPlayer(int seat,int j,const M::Walker& w,V eye){
 if(!afloat()||!M::OnDeck::ocean(M::vessel(j))||replay)return false;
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
  u.yaw=atan2f(b.m.dir.x,-b.m.dir.z)+w.yaw;u.pitch=w.pitch;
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
static bool takeFooting(int seat,int j,V foot,V speed={},bool landed=true,float tall=0){
 auto& b=M::fleet.boats[j];int v=M::vessel(j);
 int deck=M::OnDeck::nearestDeck(v,foot);
 M::Walker w={deck,foot,user.yaw-atan2f(b.m.dir.x,-b.m.dir.z),user.pitch};
 w.yaw-=6.28318531f*fl(w.yaw/6.28318531f+.5f);
 speed=landed?V{}:M::Hull::Frame(b.damage,foot.x).undo(M::relative(b,speed-M::velocity(b)));
 bath[seat]={};walkEase06[seat]=0;fallMotion06[seat]={};third06[seat]=false;
 if(seat){
  // travel() has temporarily bound user to the guest.
  ShipGuest::reboard(j,w);user=guest;
 }else{
  if(M::wreck(j)){M::release();M::fleet.seat.driver=j+1;}
  else M::board(j);
  M::fleet.seat.walk=w;M::follow();
 }
 M::OnDeck::motion[seat]={speed,landed,{},tall};if(seat)ShipGuest::follow(),user=guest;else M::follow();
 lastFallEye06[seat]=user.eye;notice("On deck");return true;
}
// Feet that meet a hull from outside: a step from the quay, a jump or a fall.
// The hull is solid at any list. Ground to stand on takes the player aboard, a
// slope too steep to stand on carries them down it, and a side stops them.
static bool landOnHull(int seat,V feet,float drop,float ground){
 if(!afloat()||replay)return false;
 M::sync(simTick);
 for(int j=!thamesHere()?0:Thames::first;j<M::total();j++){
  if(!M::OnDeck::ocean(M::vessel(j)))continue;
  auto& b=M::fleet.boats[j];V d=feet-b.m.p;
  if(ab(d.x)>135||ab(d.z)>135||M::Hull::sunk(b.damage))continue;
  int v=M::vessel(j),t=M::type(j);
  V p=M::Hull::local(b.damage,M::relative(b,d));float near=drop+2.f;
  if(ab(p.x)>M::Kit::length[t]+near||ab(p.z)>M::Kit::beam[t]+near||
     p.y>M::Kit::height[t]+near||p.y< -4-near)continue;
  M::OnDeck::gather(v,b.damage,&b.cabins,p,drop+2.2f);if(!M::OnDeck::nearby.n)continue;
  M::Hull::Frame f(b.damage,p.x);auto s=M::OnDeck::shape(f);
  Upright::Slabs hull={M::OnDeck::nearby.v,M::OnDeck::nearby.n};
  float lift=user.grounded?.26f:.035f,y=M::at(b,p).y;
  if(y<M::waterAt(j,p)-.68f)continue;
  Upright::Body body={};body.tall=M::OnDeck::bodyTall;body.foot=p;body.ground=s.up;
  // Up against a side or a bulwark first, so nobody is put down inside it.
  V n;float depth;bool side=false;
  for(int i=0;i<6&&Upright::deepest(hull,s,body.foot+s.up*lift,body.tall,.001f,n,depth);i++){
   V out=n-s.up*dot(n,s.up);float q=dot(out,out);if(q<.2f)break;
   body.foot+=out*(depth/q);side=true;
  }
  if(side){V out=M::xyz(b,f.turn(body.foot-p));out.y=0;
   if(len(out)<.5f&&!overlap(user.eye+out-V{0,.75f,0},{soleWidth,.84f,soleWidth})){user.eye+=out;feet+=out;V a=norm(out);float in=dot(fallMotion06[seat],a);if(in<0)fallMotion06[seat]-=a*in;}
   else body.foot=p;}
  if(user.vy>0)continue;
  V start=body.foot;body.foot+=s.up*lift;
  if(!Upright::fits(hull,s,body.foot,body.tall)){if(user.grounded)continue;body.foot=start;}
  bool landed=Upright::settle(hull,s,body,drop+lift+.03f);
  if(landed){
   if(M::at(b,body.foot).y<ground-.025f||overlap(M::at(b,body.foot)+V{0,.95f,0},{.22f,.82f,.22f}))continue;
   return takeFooting(seat,j,body.foot);
  }
  if(user.grounded||y-drop<ground)continue;
  // Too steep to stand on, but it still carries weight.
  if(Upright::deepest(hull,s,start-s.up*drop,body.tall,.001f,n,depth)&&dot(n,s.up)>.12f&&Upright::fits(hull,s,start,body.tall))
   return takeFooting(seat,j,start,fallMotion06[seat]+V{0,user.vy,0},false);
 }
 return false;
}
// Use only support under the current stroke. The lower part of the swimming
// body can contact a rising bottom. The eye then rises as the legs extend.
struct WetFooting {int ship;V foot,eye;bool found;float tall;};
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
 M::Hull::Frame f(b.damage,p.x);auto s=M::OnDeck::shape(f);
 float reach=mx(swimRadius,stance),slack=landing?.022f:stance>0?.21f:.13f;
 int half=M::Hull::parted(b.damage)&&p.x>=b.damage.seam;
 auto each=[&](V c,float size,auto out){for(int n=0;n<nearPanels.n;n++){const auto& q=nearPanels[n];V a;float d;if(q.half==half&&Upright::against(c,size,q.p,q.h,a,d))out(a,d);}};
 V foot,shift={};bool found=false;
 // Straight down from the eye to the first thing under the swimmer.
 constexpr float r=.045f;int nudges=0;
 for(float d=mx(0,reach-slack-r);d<2.f&&!found;d+=.05f){
  V c=p+shift-s.up*d;float depth=0;V n;each(c,r,[&](V a,float q){if(q>depth){depth=q;n=a;}});
  if(depth<=0)continue;
  float up=dot(n,s.up);
  if(up<Upright::walkSlope){
   // Slip past the nose of the next step, but never down through a steep side.
   V side=n-s.up*up;float q=dot(side,side);if(q<.1f)return {};
   shift+=side*(depth/q+.002f);if(len(shift)>.14f||++nudges>12)return {};
   d-=.05f;continue;
  }
  foot=c-s.up*(r-depth/up);found=true;
 }
 if(!found||dot(p-foot,s.up)<reach-slack)return {};
 if(M::at(b,foot).y<M::waterAt(j,foot+s.up*.04f)-wadeDepth)return {};
 // Rest the round of the body on a slope rather than its point in it.
 V probe=foot;
 for(int i=0;i<8;i++){V n;float depth=.0005f;bool hit=false;each(foot+s.up*s.radius,s.radius,[&](V a,float q){if(q>depth){depth=q;n=a;hit=true;}});if(!hit)break;float up=dot(n,s.up);foot+=up>.3f?s.up*(depth/up):n*depth;}
 if(dot(p-foot,s.up)>1.66f)return {};
 // Too thin a ledge under a wall: the body is squeezed back off it.
 {V d=foot-probe;d-=s.up*dot(d,s.up);if(len(d)>.18f)return {};}
 // The next tread up is a step, not a wall.
 // Where there is no room to stand, climb out crouched.
 float tall=M::OnDeck::bodyTall;
 for(float h=s.radius+.23f;h<1.6f&&tall>=M::OnDeck::bodyTall;h+=.1f){bool blocked=false;each(foot+s.up*h,s.radius-.012f,[&](V a,float){if(dot(a,s.up)<Upright::walkSlope)blocked=true;});if(blocked)tall=h+s.radius-.1f;}
 if(tall<s.crawl+.04f)return {};
 return {j,foot,M::at(b,foot)+V{0,M::OnDeck::eyeTall*tall/M::OnDeck::bodyTall,0},true,tall};
}
static bool supportStroke(int seat,Swimmer& s,const WetFooting& contact,float dt){
 if(!contact.found){s.stance=0;return false;}
 V rise=contact.eye-user.eye;
 float remaining=len(rise),advance=2.35f*dt;
 if(remaining>advance){
  user.eye+=rise*(advance/remaining);
  s.stance=mx(swimRadius,(contact.ship<0?walkEye:1.61f*contact.tall/M::OnDeck::bodyTall)-remaining+advance);
  s.jumping=false;s.launch=s.kick=s.velocity.y=user.vy=0;
  if(contact.ship>=0)s.velocity={};
  s.riding=contact.ship>=0;
  return false;
 }
 user.eye=contact.eye;
 if(contact.ship>=0)return takeFooting(seat,contact.ship,contact.foot,{},true,contact.tall);
 user.grounded=true;user.v=user.vy=0;
 lastFallEye06[seat]=user.eye;fallMotion06[seat]={};walkEase06[seat]=0;s={};
 return true;
}
// Swim up against a quay or a lock wall and keep going: hand over hand up the
// stones, over any railing, and onto the top. Letting go drops back in.
static bool scale(int seat,Swimmer& s,V wish,float dt){
 V d={wish.x,0,wish.z};const float r=swimRadius;
 if(!mapMode||s.hull||s.jumping||len(d)<.5f){s.climbing=false;return false;}
 d=norm(d);
 if(!s.climbing){
  if(user.eye.y<datum()-.25f||!overlap(user.eye+d*.16f,{r,r,r}))return false;
  bool found=false;
  for(float far=.5f;far<1.75f&&!found;far+=.2f){
   V q=user.eye+d*far;const float top=level({q.x,datum()+6.6f,q.z},6.4f);
   if(top<datum()+.35f||overlap({q.x,top+.912f,q.z},{soleWidth,.866f,soleWidth}))continue;
   const float up=(top+walkEye-user.eye.y)*.5f;if(up<=0||overlap(user.eye+V{0,up,0},{r-.02f,up,r-.02f}))continue;
   s.ledge={q.x,top+walkEye,q.z};found=true;
  }
  if(!found)return false;
  s.climbing=true;notice("Climbing out");
 }
 V to=s.ledge-user.eye;to.y=0;
 if(dot(to,d)<-.1f||user.eye.y>s.ledge.y+1.7f){s.climbing=false;return false;}
 const float go=mn(len(to),2.2f*dt);V q=user.eye+norm(to)*go;
 if(user.eye.y<s.ledge.y+.01f||overlap(q-V{0,.76f,0},{r,.84f,r}))user.eye.y+=1.75f*dt;
 else user.eye=q;
 s.velocity={};s.kick=s.launch=s.stance=0;s.submerged=false;user.v=user.vy=0;user.grounded=false;fallMotion06[seat]={};
 s.eye=lastFallEye06[seat]=user.eye;
 to=s.ledge-user.eye;to.y=0;if(len(to)<.03f){s={};walkEase06[seat]=0;}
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
  M::Hull::each(damage,v,[&](const M::Hull::Piece& panel){V d=p[M::Hull::parted(damage)&&panel.p.x>=damage.seam]-panel.p,h=M::Hull::span(panel);if(ab(d.x)<h.x+margin&&ab(d.y)<h.y+margin&&ab(d.z)<h.z+margin)M::Hull::upright(panel,[&](const M::Hull::Piece& q){add(q.p,q.h);});});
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
    {
     constexpr V up={0,1,0};
     V ahead=q+norm(wish)*swimRadius;
     auto tread=deckFooting(s.hull-1,ahead+up*.21f,s.stance,false);
     if(tread.found&&M::at(*boat,tread.foot).y<=q.y-swimRadius+.211f){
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
