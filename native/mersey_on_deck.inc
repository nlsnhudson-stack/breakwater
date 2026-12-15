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
  {"Reading room",   {-20.f, 11.6f, 1.15f},  .52f,-.18f},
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

// Transient jump displacement along the deck normal. Keep the supported
// foot and the save format independent of the phase of the jump.
struct Jump {float height,speed;};
static Jump jumps[2];
static void jump(int seat,const Walker& w,int v,const Hull::Damage& damage,float dt,bool press){
 auto& a=jumps[seat];
 if(!w.deck){a={};return;}
 if(press&&!a.height)a.speed=4.2f;
 if(!a.speed&&!a.height)return;
 float prior=a.height;
 a.height+=dt*(a.speed-5.9f*dt);a.speed-=11.8f*dt;
 float floor=0,ceiling=1.e6f;
 Hull::each(damage,v,[&](const Hull::Piece& q){
  V d=w.foot-q.p;
  float x=mx(0,ab(d.x)-q.h.x),z=mx(0,ab(d.z)-q.h.z);
  if(x*x+z*z>=.245f*.245f)return;
  float top=q.h.y-d.y,gap=-d.y-q.h.y-1.79f;
  if(top>.05f&&top<=prior+.002f)floor=mx(floor,top);
  if(gap>=prior-.002f)ceiling=mn(ceiling,mx(0,gap));
 });
 if(a.height>ceiling){a.height=ceiling;a.speed=0;}
 if(a.height<=floor){a.height=floor;a.speed=0;}
}
// A standing cylinder against the surviving railings, door jambs, seats,
// glazing and other panels. Require five points of support across the feet,
// allowing neighbouring floor panels to carry them across a seam.
static bool standing(int vessel,const Hull::Damage& damage,V p,float lift=0,bool wading=false,bool* gap=nullptr){
 if(Hull::place(damage,p).y<(wading?-.32f:.08f)&&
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
 if(gap)*gap=!blocked&&floor!=31;
 return !blocked&&(floor==31||(wading&&lift>0&&gap));
}
}
static const char* deckName(int vessel,int deck){
 return OnDeck::ocean(vessel)&&deck>0&&deck<=OnDeck::count?
   OnDeck::stops[vessel-Kit::first][deck-1].name:"Helm";
}
static bool validWalker(const Walker& w,int vessel){
 if(!w.deck)return w.foot.x==0&&w.foot.y==0&&w.foot.z==0&&w.yaw==0&&w.pitch==0;
 if(!OnDeck::ocean(vessel)||w.deck<1||w.deck>OnDeck::count)return false;
 int k=vessel-Kit::first;
 return ab(w.foot.x)<Kit::length[Kit::craft(vessel).type]&&ab(w.foot.z)<Kit::beam[Kit::craft(vessel).type]&&
  ab(w.foot.y-OnDeck::stops[k][w.deck-1].foot.y)<.005f&&
  ab(w.yaw)<16384&&ab(w.pitch)<=1.571f;
}
static bool walkDeck(Walker& w,int vessel,const Hull::Damage& damage,
                     float forwardInput,float side,float dt,bool next,int seat=-1,Hull::Cabin::Water* water=nullptr){
 auto unsafe=[&](){w={};return false;};
 if(!validWalker(w,vessel)||Hull::sunk(damage))return unsafe();
 if(next){
  if(!OnDeck::ocean(vessel))return unsafe();
  if(w.deck==OnDeck::count){w={};return true;}
  const auto& stop=OnDeck::stops[vessel-Kit::first][w.deck];
  w={w.deck+1,stop.foot,stop.yaw,stop.pitch};
 }
 if(!w.deck)return true;
 // Open a door only on an approach, never just for passing it in the hall.
 V f={cosf(w.yaw),0,sinf(w.yaw)};
 V move=f*forwardInput+V{-f.z,0,f.x}*side;
 if(water&&!next)Hull::Cabin::approach(*water,vessel,w.foot,move);
 float lift=seat>=0&&!next?OnDeck::jumps[seat].height:0;
 bool gap=false;
 auto safe=[&](V p){
  gap=false;
  return (!water||(!Hull::Cabin::blocked(*water,vessel,p,lift)&&
   Hull::place(damage,p).y>Hull::Cabin::level(*water,damage,vessel,p,0)-(next?-.08f:.31f)))&&
   OnDeck::standing(vessel,damage,p,lift,seat>=0&&!next,seat>=0&&!next?&gap:nullptr);
 };
 if(!safe(w.foot))return unsafe();
 if(next||dt<=0||(!forwardInput&&!side))return true;
 if(ab(w.yaw)>6.28318531f)w.yaw-=6.28318531f*fl(w.yaw/6.28318531f);
 move=move*(3.6f*dt/mx(1,len(move)));
 // Substeps stay shorter than a foot so even very thin partitions block
 // a slow frame. Slide along walls without losing diagonal speed in open space.
 int n=1+fl(len(move)/.105f);
 V step=move/float(n);
 for(int i=0;i<n;i++){
  V p=w.foot+step;
  if(safe(p)){w.foot=p;continue;}
  // A cut can take out a strip under a doorway while leaving both
  // sides walkable. Step over a narrow seam only if the whole body
  // clears the surviving pieces. Longer gaps require a jump.
  if(gap&&damage.count){
   V stride=norm(step)*.075f;bool crossed=false;
   for(int k=1;k<=7;k++){
    V ahead=p+stride*k;
    if(safe(ahead)){w.foot=ahead;crossed=true;break;}
    if(!gap)break;
   }
   if(crossed)continue;
  }
  if(!step.x||!step.z)break;
  V along={p.x,p.y,w.foot.z},across={w.foot.x,p.y,p.z};
  if(ab(step.z)>ab(step.x)){V temp=along;along=across;across=temp;}
  if(safe(along))w.foot=along;
  else if(safe(across))w.foot=across;
  else break;
 }
 return true;
}
