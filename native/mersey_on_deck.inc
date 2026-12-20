// Inside Live::Marine. Feet, headings and collision all stay in the
// ship's model frame. Apply Hull::Frame only when placing the camera.
struct Walker {int deck;V foot;float yaw,pitch;};
namespace OnDeck {
struct Landing {const char* name;V foot;float yaw,pitch;};
constexpr Landing authored[Kit::oceanCount][6]={
 {
  {"Dining room",     {-16.5f,4.8f, 1.05f},  .53f,-.16f},
  {"Saloon bar",      {-28.f, 8.2f, 3.1f },  .58f,-.12f},
  {"Port suites",     {  0.f,11.6f,  .65f},-1.57079633f,-.14f},
  {"Starboard suite", { 12.6f,15.f, 6.95f},-2.18f,-.25f},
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
  {"Staterooms",     {  3.f,  4.8f,  .64f}, 1.57f,-.18f},
  {"Reading room",   {-18.f, 11.6f, 1.45f},  .52f,-.18f},
  {"Promenade",      { -9.f, 11.6f,-9.36f},  .04f,-.11f},
  {"Boat deck",      { 31.f, 15.f,  -5.9f}, 2.98f, .14f},
  {"Wheelhouse",     { 34.f, 18.4f,  1.6f}, -.29f,-.13f}
 }
};
struct Landings {
 Landing rows[Kit::oceanCount][6]{};
 constexpr Landings(){
  for(int k=0;k<Kit::oceanCount;k++)for(int i=0;i<6;i++){
   rows[k][i]=authored[k][i];
   rows[k][i].foot.y-=Hull::drop(k==3?6:k+6);
  }
 }
};
constexpr Landings landings{};
constexpr auto& stops=landings.rows;
constexpr int count=int(sizeof(stops[0])/sizeof(Landing));
static bool ocean(int vessel){return vessel>=Kit::first && vessel<Kit::first+int(sizeof(stops)/sizeof(stops[0]));}

// Walking is continuous in panel space. A deck number is a travel
// bookmark, not a floor. Collect only nearby surviving panels, including
// loose ends of split floors, for both lateral and vertical sweeps.
static bool walkable(const Hull::Frame& f){return f.a*f.c>=.788011f /* 38 degrees */;}
struct Motion {V drift;bool grounded;};
static Motion motion[2];
struct Obstacle {V p,h;};
static Phys::Pool<Obstacle> nearby;
static bool under(V p,const Obstacle& q){
 float x=mx(0,ab(p.x-q.p.x)-q.h.x),z=mx(0,ab(p.z-q.p.z)-q.h.z);
 return x*x+z*z<.245f*.245f;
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
static void moveFeet(Walker& w,int v,const Hull::Damage& damage,Hull::Cabin::Water* water,
                     V wish,float dt,int seat,bool jump){
 auto& state=motion[seat];auto& speed=state.drift;
 dt=clamp(dt,0,.15f);
 V& foot=w.foot;
 if(water)Hull::Cabin::approach(*water,v,foot,wish);
 nearby.n=0;
 bool splitHull=Hull::parted(damage),bow=foot.x>=damage.seam;
 auto add=[&](V p,V h){
  if(splitHull&&(p.x>=damage.seam)!=bow)return;
  V d=p-foot;
  if(ab(d.x)<=h.x+2.5f&&ab(d.z)<=h.z+2.5f&&d.y<h.y+7.f&&d.y> -h.y-4.f)
   nearby.add({p,h});
 };
 Hull::each(damage,v,[&](const Hull::Piece& q){add(q.p,q.h);});
 if(water)Hull::Cabin::panels(*water,v,[&](int,V p,V h,bool,int){add(p,h);});
 // A sole may overhang a cut. With no support, gravity takes over
 // immediately, even when no movement key or stick is held.
 auto floorAt=[&](V p,float limit){
  float floor=-1.e6f;
  for(int i=0;i<nearby.n;i++){
   auto& q=nearby[i];float y=q.p.y+q.h.y;
   if(y>floor&&y<=limit&&under(p,q))floor=y;
  }
  return floor;
 };
 auto clear=[&](V p){
  for(int i=0;i<nearby.n;i++){
   auto& q=nearby[i];
   if(q.p.y+q.h.y>p.y+.002f&&q.p.y-q.h.y<p.y+1.789f&&under(p,q))return false;
  }
  return true;
 };
 float floor=floorAt(foot,foot.y+.05f);
 Hull::Frame frame(damage,foot.x);
 state.grounded=speed.y<=0&&floor>=foot.y-.005f;
 if(state.grounded){
  foot.y=floor;if(walkable(frame))speed={};else{speed.y=0;speed=speed*mx(0,1-.65f*dt);state.grounded=false;}
  if(jump&&state.grounded){speed=frame.undo({0,jumpSpeed06,0});state.grounded=false;}
 }
 V walk=walkable(frame)?wish*(3.6f/mx(1,len(wish))):V{};
 V gravity=frame.undo({0,-gravity06,0});
 int n=1+int(dt*(len(walk)+len(speed)+2.5f)/.085f);
 float h=dt/n;
 for(int k=0;k<n;k++){
  V step=(walk+speed+gravity*(state.grounded?0.f:.5f*h))*h;
  // Slide tangentially against intact edges. Step over shallow lips
  // only with head clearance and actual support on the far side.
  for(int axis=0;axis<2;axis++){
   float dx=axis?step.z:step.x;if(!dx)continue;
   V p=foot;if(axis)p.z+=dx;else p.x+=dx;
   if(!clear(p)){
    float top=floorAt(p,foot.y+.225f);
    if(!state.grounded||top<=foot.y||!clear({p.x,top,p.z})||!clear({foot.x,top,foot.z})){
     (axis?speed.z:speed.x)=0;continue;
    }
    p.y=top;
   }
   foot=p;
  }
  if(splitHull&&(foot.x>=damage.seam)!=bow)return;
  V change=gravity*h;
  float y=foot.y+h*(speed.y+.5f*change.y);
  speed+=change;
  if(y>foot.y){
   for(int i=0;i<nearby.n;i++){
    auto& q=nearby[i];float ceiling=q.p.y-q.h.y-1.79f;
    if(ceiling>=foot.y-.002f&&ceiling<y&&under(foot,q)){
     y=ceiling;speed.y=0;
    }
   }
   state.grounded=false;
  }else{
   float landing=floorAt(foot,foot.y+.002f);
   bool landed=y<=landing||(state.grounded&&walkable(frame)&&foot.y-landing<=.225f);
   if(landed){
    if(!state.grounded&&ab(landing-stops[v-Kit::first][w.deck-1].foot.y)>.5f)
     w.deck=nearestDeck(v,{foot.x,landing,foot.z});
    y=landing;if(walkable(frame))speed={};else speed.y=0;
   }
   state.grounded=landed&&walkable(frame);
  }
  foot.y=y;
 }
}
// A standing cylinder against the surviving railings, door jambs, seats,
// glazing and other panels. Require five points of support across the feet,
// allowing neighbouring floor panels to carry them across a seam.
static bool standing(int vessel,const Hull::Damage& damage,V p,float lift=0,bool wading=false,bool support=true){
 if(support&&Hull::place(damage,p).y<(wading?-.32f:.08f)&&
    (!ocean(vessel)||Hull::Cabin::plan(vessel).find(p)<0))return false;
 constexpr float radius=.245f,stance=.13f;
 U floor=0;bool blocked=false;
 Hull::each(damage,vessel,[&](const Hull::Piece& q){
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
 });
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
  w.foot.y>=-5&&w.foot.y<Kit::height[type]+2&&
  ab(w.yaw)<16384&&ab(w.pitch)<=1.571f;
}
static bool walkDeck(Walker& w,int vessel,const Hull::Damage& damage,
                     float forwardInput,float side,float dt,bool next,int seat=-1,Hull::Cabin::Water* water=nullptr,bool jump=false){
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
  OnDeck::moveFeet(w,vessel,damage,water,move,dt,seat,jump);
  return true;
 }
 // Only a deliberate deck switch or spawn requires a complete
 // landing. Ordinary movement must never search for intact flooring.
 if(water&&(Hull::Cabin::blocked(*water,vessel,w.foot)||
    Hull::place(damage,w.foot).y<=Hull::Cabin::level(*water,damage,vessel,w.foot,0)+.08f))return unsafe();
 if(!OnDeck::standing(vessel,damage,w.foot))return unsafe();
 return true;
}
