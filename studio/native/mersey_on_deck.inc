// Inside Live::Marine. Feet, headings and collision all stay in the
// ship's model frame. Apply Hull::Frame only when placing the camera.
struct Walker {int deck;V foot;float yaw,pitch;};
namespace OnDeck {
struct Landing {const char* name;V foot;float yaw,pitch;};
constexpr Landing authored[Kit::stock][6]={
 {
  {"Dining room",     {-16.5f,4.8f, 1.05f},  .53f,-.16f},
  {"Saloon bar",      {-28.f, 8.2f, 3.1f },  .58f,-.12f},
  {"Port suites",     {  0.f,11.6f,  .65f},-1.57079633f,-.14f},
  {"Starboard suite", { 12.75f,15.f,5.48f},-2.18f,-.25f},
  {"Pool deck",       {-39.f,18.4f,-4.4f },  .34f,-.13f},
  {"Bridge",          { 34.f,18.4f,-2.7f },  .36f,-.14f}
 },{
  {"Engine room",     {-43.f, 4.f,  -.87f},  .81f,-.11f},
  {"Crew mess",       {-38.3f,7.4f,  .5f },  .52f,-.16f},
  {"Crew quarters",   {-34.f,10.8f, 4.75f}, -.23f,-.27f},
  {"Container deck",  {-23.6f,4.f,  0.f  },  0.f,  .04f},
  {"Foredeck",        { 52.f, 4.f,  0.f  },  3.14159265f,.18f},
  {"Bridge",          {-34.f,14.2f,-1.8f },  .31f,-.13f}
 },{
  {"Stern gantry",   {-11.6f,1.45f,0},   .06f, .11f},
  {"Net drums",      { -6.4f,1.45f,0},  2.76f,-.22f},
  {"Fish boxes",     { -3.5f,1.45f,0},  1.57f,-.47f},
  {"Crew mess",      {   .4f,1.45f,0},  -.91f,-.29f},
  {"Foredeck",       { 10.8f,1.45f,0},  3.14f, .08f},
  {"Wheelhouse",     {    4.f,1.45f,0}, 0.f,-.22f}
 },{
  {"Grand saloon",   {-15.f,  8.2f,  .48f},  .22f,-.12f},
  {"Staterooms",     {  0.f,  4.8f,  .64f}, 1.57f,-.18f},
  {"Reading room",   {-18.f, 11.6f, 1.45f},  .52f,-.18f},
  {"Promenade",      { -9.f, 11.6f,-9.36f},  .04f,-.11f},
  {"Boat deck",      { 31.f, 15.f,  -5.9f}, 2.98f, .14f},
  {"Wheelhouse",     { 34.f, 18.4f,  1.6f}, -.29f,-.13f}
 }
};
struct Landings {
 Landing rows[Kit::oceanCount][6]{};
 constexpr Landings(){
  for(int k=0;k<Kit::stock;k++)for(int i=0;i<6;i++){
   rows[k][i]=authored[k][i];
   rows[k][i].foot.y-=Hull::drop(k==3?6:k+6);
  }
 }
};
static Landings landings{};
static auto& stops=landings.rows;
constexpr int count=int(sizeof(stops[0])/sizeof(Landing));
static bool ocean(int vessel){return vessel>=Kit::first && vessel<Kit::first+int(sizeof(stops)/sizeof(stops[0]));}

// Walking is continuous in panel space, standing along gravity. A deck number is a travel
// bookmark, not a floor. Collect only nearby surviving panels, including
// loose ends of split floors, for both lateral and vertical sweeps.
static bool walkable(const Hull::Frame& f){return f.a*f.c>=.788011f /* 38 degrees */;}
// drift is the velocity in the ship's frame, tall the height the space allows.
struct Motion {V drift;bool grounded;V ground;float tall,coyote,want,hang;V jam;float ease;V pace;};
static Motion motion[2];
static Phys::Pool<Upright::Slab> nearby;
constexpr float bodyTall=1.79f,eyeTall=1.61f;
static float eyeHeight(int seat){float t=motion[seat].tall;return eyeTall*(t>0?t/bodyTall:1.f)+motion[seat].ease;}
static Upright::Shape shape(const Hull::Frame& f){
 V up=f.undo({0,1,0});float lean=clamp((.985f-up.y)*9.f,0,1);
 return {up,.24f,bodyTall,.62f,.42f+.1f*lean};
}
static void gather(int v,const Hull::Damage& damage,const Hull::Cabin::Water* water,V foot,float margin=3.2f){
 nearby.n=0;bool splitHull=Hull::parted(damage),bow=foot.x>=damage.seam;
 auto add=[&](V p,V h){
  if(splitHull&&(p.x>=damage.seam)!=bow)return;
  V d=p-foot;if(ab(d.x)<=h.x+margin&&ab(d.y)<=h.y+margin&&ab(d.z)<=h.z+margin)nearby.add({p,h,0});
 };
 Hull::near(damage,v,foot,margin,[&](const Hull::Piece& q){
  if(Hull::tapered(q.mat)){Hull::slices(q,.25f,[&](const Hull::Piece& s){add(s.p,s.h);});return;}
  if(!Hull::turned(q.mat)){add(q.p,q.h);return;}
  if(splitHull&&(q.p.x>=damage.seam)!=bow)return;
  V d=q.p-foot,h=Hull::span(q);if(ab(d.x)>h.x+margin||ab(d.y)>h.y+margin||ab(d.z)>h.z+margin)return;
  auto s=Actors::Passage::Rivercraft::facing(q.mat);nearby.add({q.p,q.h,0,true,s.f,s.u,s.r});
 });
 if(water)Hull::Cabin::panels(*water,v,[&](int,V p,V h,bool,int){add(p,h);});
}
// Is there space for someone to stand here, whichever way the ship lies?
static bool room(int v,const Hull::Damage& damage,const Hull::Cabin::Water* water,V foot){
 gather(v,damage,water,foot);Upright::Slabs w={nearby.v,nearby.n};auto s=shape(Hull::Frame(damage,foot.x));
 return Upright::fits(w,s,foot+s.up*.02f,bodyTall);
}
static int nearestDeck(int v,V foot){
 int best=1;float score=1.e9f;
 for(int i=0;i<count;i++){
  V delta=stops[v-Kit::first][i].foot-foot;
  float distance=ab(delta.y)*1000+len(delta);
  if(distance<score){score=distance;best=i+1;}
 }
 return best;
}
// wish is level with the world: along the bow heading and to starboard.
static void moveFeet(Walker& w,int v,const Hull::Damage& damage,Hull::Cabin::Water* water,
                     V wish,float dt,int seat,bool jump){
 auto& m=motion[seat];dt=clamp(dt,0,.15f);
 const V before=w.foot;V drive=m.pace;const float side=dot(wish,V{-sinf(w.yaw),0,cosf(w.yaw)})/walkSpeed06;
 Gait::body[seat].down=Gait::wants(seat);
 if(m.grounded)Gait::ground(seat,drive,wish,{cosf(w.yaw),0,sinf(w.yaw)},dt);else drive=wish;
 wish=drive;
 Hull::Frame frame(damage,w.foot.x);wish=frame.undo(wish);
 if(water)Hull::Cabin::approach(*water,v,w.foot,wish);
 gather(v,damage,water,w.foot);
 Upright::Slabs slabs={nearby.v,nearby.n};auto s=shape(frame);s.reach=1.25f;
 if(Gait::body[seat].down)s.tall=1.04f;const float fell=-dot(m.drift,s.up);
 Upright::Body b={w.foot,m.drift,m.ground,m.tall,m.coyote,m.want,m.hang,m.grounded,m.jam,m.ease};
 Upright::move(slabs,s,b,wish,dt,jump);
 bool landed=b.grounded&&!m.grounded;w.foot=b.foot;
 m={b.v,b.grounded,b.ground,b.tall,b.coyote,b.want,b.hang,b.jam,b.ease,drive};
 {V went=w.foot-before;went-=s.up*dot(went,s.up);const float speed=len(went)/mx(dt,.001f);
  if(landed)Gait::land(seat,fell);if(speed<len(drive)*.35f)m.pace=drive*.35f;if(!m.grounded)m.pace=frame.turn(m.drift-s.up*dot(m.drift,s.up));
  Gait::feel(seat,dt,speed,side,m.grounded);}
 if(landed&&ab(w.foot.y-stops[v-Kit::first][w.deck-1].foot.y)>.5f)w.deck=nearestDeck(v,w.foot);
}
// A standing cylinder against the surviving railings, door jambs, seats,
// glazing and other panels. Require five points of support across the feet,
// allowing neighbouring floor panels to carry them across a seam.
static bool standing(int vessel,const Hull::Damage& damage,V p,float lift=0,bool wading=false,bool support=true){
 if(support&&Hull::place(damage,p).y<(wading?-.32f:.08f)&&
    (!ocean(vessel)||Hull::Cabin::plan(vessel).find(p)<0))return false;
 constexpr float radius=.245f,stance=.13f;
 U floor=0;bool blocked=false;
 Hull::near(damage,vessel,p,3,[&](const Hull::Piece& part){Hull::upright(part,[&](const Hull::Piece& q){
  if(blocked)return;
  V d=p-q.p;
  float x=ab(d.x)-q.h.x,z=ab(d.z)-q.h.z;
  if(x>radius||z>radius)return;
  float top=q.h.y-d.y;
  if(ab(top)<.015f&&q.h.y>.035f){
   if(z<=.001f){
    if(x<=.001f)floor|=1;
    if(ab(d.x-stance)<=q.h.x+.001f)floor|=2;
    if(ab(d.x+stance)<=q.h.x+.001f)floor|=4;
   }
   if(x<=.001f){
    if(ab(d.z-stance)<=q.h.z+.001f)floor|=8;
    if(ab(d.z+stance)<=q.h.z+.001f)floor|=16;
   }
  }
  // A jump can clear a low coaming but must still fit beneath a lintel.
  if(top<=mx(.05f,lift+.002f)||-q.h.y-d.y>=1.79f+lift)return;
  x=mx(0,x);z=mx(0,z);
  if(x*x+z*z<radius*radius)blocked=true;
 });});
 return !blocked&&(!support||floor==31);
}
}
static const char* deckName(int vessel,int deck){
 return OnDeck::ocean(vessel)&&deck>0&&deck<=OnDeck::count?
   OnDeck::stops[vessel-Kit::first][deck-1].name:"Helm";
}
static bool validWalker(const Walker& w,int vessel){
 if(!w.deck)return w.foot.x==0&&w.foot.y==0&&w.foot.z==0&&w.yaw==0&&w.pitch==0;
 if(!OnDeck::ocean(vessel)||w.deck<1||w.deck>OnDeck::count)return false;
 int type=Kit::craft(vessel).type;
 return ab(w.foot.x)<Kit::length[type]+.6f&&ab(w.foot.z)<Kit::beam[type]+.6f&&
  w.foot.y>=(Kit::own(vessel)?-Kit::design(vessel).head->spec[6]-1:-5)&&w.foot.y<Kit::height[type]+2&&
  ab(w.yaw)<16384&&ab(w.pitch)<=1.571f;
}
static bool walkDeck(Walker& w,int vessel,const Hull::Damage& damage,
                     float forwardInput,float side,float dt,bool next,int seat=-1,Hull::Cabin::Water* water=nullptr,bool jump=false,bool fast=false){
 auto unsafe=[&](){w={};return false;};
 if(!validWalker(w,vessel)||(Hull::sunk(damage)&&(!w.deck||next||seat<0)))return unsafe();
 if(next){
  if(!OnDeck::ocean(vessel))return unsafe();
  if(w.deck==OnDeck::count){w={};return true;}
  const auto& stop=OnDeck::stops[vessel-Kit::first][w.deck];
  w={w.deck+1,stop.foot,stop.yaw,stop.pitch};
 }
 if(!w.deck)return true;
 V f={cosf(w.yaw),0,sinf(w.yaw)};
 V move=f*forwardInput+V{-f.z,0,f.x}*side;
 if(seat>=0&&!next){
  if(ab(w.yaw)>6.28318531f)w.yaw-=6.28318531f*fl(w.yaw/6.28318531f);
  OnDeck::moveFeet(w,vessel,damage,water,move*(Gait::pace(seat,fast)/mx(1,len(move))),dt,seat,jump);
  return true;
 }
 // Only a deliberate deck switch or spawn requires a complete
 // landing. Ordinary movement must never search for intact flooring.
 if(water&&(Hull::Cabin::blocked(*water,vessel,w.foot)||
    Hull::place(damage,w.foot).y<=Hull::Cabin::level(*water,damage,vessel,w.foot,0)+.08f))return unsafe();
 if(!OnDeck::standing(vessel,damage,w.foot))return unsafe();
 return true;
}
