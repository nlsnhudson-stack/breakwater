// Who is in the cars. Traffic has a driver, and often somebody beside or behind
// them, drawn as the same people who walk the streets. They hold the wheel, look
// about, are thrown forward in a crash, and get out of a car that has been hit.
// Which seats are taken follows from the vehicle, so nobody changes on the way.
namespace CarPeople {
namespace F=Figures;namespace C=Crowd;namespace S=Coach::Street;
constexpr int seatsMost=12;
struct Seat {float x,y,z;};
struct Riders {unsigned short in;B known,order;U seed,hitAt,outAt;int dents;float speed;V p;};
static Riders rider[Cars06::merseySlots];
static int shown,left_,boarded; // for the checks
// Where people can sit, the driver first. The same rows as Builder::cabin.
static int seats(U kind,Seat* q){
 const auto& t=S::plan(kind);const int d=Cars06::design(kind);const U k=S::styleKind(t.kind);const float rise=S::seatRise(t);int n=0;
 if(d==Cars06::Caravan)return 0;
 if(Cars06::bike(kind)){q[n++]={t.seat,t.belt+.054f+rise,0};return n;}
 if(d==Cars06::Tractor){q[n++]={t.seat,S::eyeY(t)-.74f,0};return n;}
 const bool bus=Cars06::bus(kind),van=k==3||t.roof>=2.1f;
 if(bus){
  const bool big=d==Cars06::CoachBus;const float y=(big?1.16f:.88f)+.07f,gap=big?.89f:.952f;const int rows=big?12:10;
  q[n++]={t.seat,mx(y,S::eyeY(t)-.78f),.535f};
  const U h=Phys::mix(kind*977u+5u);
  for(int k=0;n<seatsMost&&k<rows*4;k++){const U m=(h+k*7u)%U(rows*2*(d==Cars06::DoubleDeck?2:1));const int row=int(m>>1)%rows,deck=int(m>>1)/rows,s=m&1?1:-1;
   if((!deck&&row<2)||(s<0&&!deck&&(row==4||row==5)))continue;const Seat at{t.seat-row*gap,y+deck*1.79f,s*.627f};bool had=false;for(int i=1;i<n;i++)had|=ab(q[i].x-at.x)<.1f&&ab(q[i].y-at.y)<.1f&&q[i].z*at.z>0;if(!had)q[n++]=at;}
  return n;
 }
 const float y=t.belt*.559f+.07f+rise;q[n++]={t.seat,y,.407f};q[n++]={t.seat,y,-.407f};
 const bool two=d==Cars06::FireEngine||!(k==7||d==Cars06::Convertible||van||k==8);
 if(two){q[n++]={t.seat-.99f,y,-.407f};q[n++]={t.seat-.99f,y,.407f};}
 if(d==Cars06::Minibus)for(int r=1;r<4;r++)for(int s=-1;s<=1;s+=2)q[n++]={t.seat-r*.965f,y,s*.407f};
 return n;
}
static U jobOf(int d,U seed,bool driver){
 switch(d){
  case Cars06::Police:return F::Police;case Cars06::Ambulance:return F::Medic;case Cars06::FireEngine:return F::Fire;
  case Cars06::DoubleDeck:case Cars06::SingleDeck:case Cars06::CoachBus:return driver?F::Shop:seed%5==0?F::Smartly:F::Civilian;
  case Cars06::Lorry:case Cars06::Van:return F::Worker;case Cars06::Delivery:return F::Postie;case Cars06::Tractor:return F::Farmer;case Cars06::IceCream:return F::Trader;
 }return seed%5==0?F::Smartly:F::Civilian;
}
static U seedOf(U seed,int seat){return Phys::mix(seed+U(seat)*131u+17u);}
static unsigned short fill(U kind,U seed){
 Seat q[seatsMost];const int n=seats(kind,q),d=Cars06::design(kind);if(!n)return 0;unsigned short in=1;const bool bus=Cars06::bus(kind),pair=d==Cars06::Police||d==Cars06::Ambulance||d==Cars06::FireEngine;
 for(int i=1;i<n;i++){const float r=Phys::noise(seedOf(seed,i)+3u);if(r<(bus?.62f:i==1?(pair?1.f:.38f):pair?0.f:.16f))in|=(unsigned short)(1u<<i);}
 if(d==Cars06::Taxi&&(seed>>7)%3){in&=~2u;in|=4u;}
 return in;
}
// What they wear indoors: nothing on their backs, and no tall hats.
static F::Look lookOf(U kind,U seed,int seat){
 const int d=Cars06::design(kind);const U s=seedOf(seed,seat);F::Look l=F::dress(s,jobOf(d,s,!seat));
 l.kit&=~(F::bit(F::Bag)|F::bit(F::Rucksack)|F::bit(F::Shopping)|F::bit(F::MedBag)|F::bit(F::HardHat)|F::bit(F::Peaked)|F::bit(F::Helmet)|F::bit(F::FireHelmet)|F::bit(F::SunHat));
 if(d==Cars06::Motorbike||d==Cars06::Scooter){for(int k=F::Buzz;k<=F::Mohawk;k++)l.kit&=~F::bit(F::Piece(k));l.kit&=~(F::bit(F::Cap)|F::bit(F::Beanie)|F::bit(F::HoodUp));l.kit|=F::bit(F::FireHelmet)|F::bit(F::Buzz);static const U shell[]={0x1b1d22,0xd8dade,0xa82830,0x28508c};l.colour[F::Hat]=shell[s>>5&3];}
 return l;
}
struct Body {V p,f,up,r;V at(V q)const{return p+f*q.x+up*q.y+r*q.z;}};
static Body bodyOf(const Actors::Model& m,float lift=0,float pitch=0,float lean=0){
 Body b;b.f=norm(m.f+V{0,m.pitch+pitch,0});b.r=norm(m.r+V{0,lean,0});b.up=norm(cross(b.r,b.f));b.f=cross(b.up,b.r);b.p=m.p+V{0,lift,0};return b;
}
// One person in one seat. `jolt` is how hard they have just been thrown forward,
// `out` how far gone they are: nothing, or slumped for good.
static void sitIn(const Body& b,U kind,const Seat& q,F::Look look,U seed,bool driver,float steer,float metres,float jolt,bool gone){
 if(F::count>=F::most-40)return;
 const auto& t=S::plan(kind);const int d=Cars06::design(kind);const bool bike=Cars06::bike(kind),pedal=d==Cars06::Bicycle,bus=Cars06::bus(kind);float k=look.tall;const float clock=Actors::clockTime+float(seed%77);
 // Low roofs: sit deeper in the seat, then stoop a little, so no head goes through.
 float seat=q.y;
 if(!bike&&!bus&&d!=Cars06::Tractor&&d!=Cars06::Convertible){
  look.kit&=~F::bit(F::HardHat);const float over=seat+.05f+.87f*k-(t.roof-.11f-(look.kit&(F::bit(F::Cap)|F::bit(F::Beanie)|F::bit(F::Afro)|F::bit(F::HoodUp))?.045f:0));
  if(over>0){const float drop=mn(over,mx(0,seat-.36f));seat-=drop;if(over>drop)k=look.tall=mx(.84f,k-(over-drop)/.87f);}
 }
 const float floor=bike?0.f:mn(seat-.30f,d==Cars06::Tractor?seat-.52f:bus?seat-.46f:.20f),hip=(seat+(bike?.06f:.05f)-floor)/k;
 F::Stance s=F::sit(clock,seed);s.sink=F::hipHigh-hip;
 if(bike){
  for(int i=0;i<2;i++){const float turn=i?0.f:3.14159265f,a=metres*1.88f+turn;const float x=pedal?-.02f+.17f*cosf(a):.02f,y=pedal?.30f+.17f*sinf(a):.34f;F::leg(s,i,(x-q.x)/k,(y+.06f)/k,hip,pedal?-.15f+.2f*sinf(a):.02f);s.splay[i]=.08f;s.out[i]=.04f;}
  s.lean=pedal?.42f:.24f;s.nod=pedal?-.18f:-.08f;s.yaw*=.4f;
 }else{
  for(int i=0;i<2;i++){const float drop=hip-F::ankleHigh,far=.93f*__builtin_sqrtf(mx(.02f,F::stretch*F::stretch-drop*drop));const float x=bus&&!driver?mn(.42f,far):mn(.60f,far)-(driver&&i?0.f:.05f*((seed>>(4+i))&1));F::leg(s,i,x,F::ankleHigh,hip,driver&&i?.30f:.18f);s.splay[i]=.07f;}
  s.lean=bus?-.06f:-.16f;s.nod=.02f;
 }
 if(driver){const float glance=sinf(clock*.31f+seed%19);s.yaw=clamp(-steer*1.1f,-.6f,.6f)+(glance>.93f?.55f:glance<-.95f?-.5f:0);s.gaze*=.3f;s.nod+=.02f;}
 if(!driver&&(seed>>6)%4==0&&!gone&&jolt<.05f){look.kit|=F::bit(F::Phone);F::reach(s,1,{.27f,1.20f,.03f},.3f,.5f,.7f);s.nod=.42f;s.yaw=0;}
 if(jolt>0){s.lean+=.62f*jolt;s.nod+=.5f*jolt;s.mouth=mx(s.mouth,.7f*jolt);s.brow=jolt;}
 if(gone){s.lean=.30f;s.nod=.75f;s.cock=seed&1?.35f:-.35f;s.lids=1;s.yaw=0;s.gaze=0;for(int i=0;i<2;i++){s.arm[i]=.15f;s.bend[i]=.3f;s.wide[i]=.12f;}}
 if((U(clock*60)+seed*7u)%(170u+seed%130u)<8u)s.lids=1;
 F::add(b.at({q.x,floor,q.z}),b.f,b.up,look,s,0);++shown;
 if(driver&&!gone){
  auto& w=*F::latest();w.planted=3;
  for(int i=0;i<2;i++){const float o=i?1.f:-1.f;V at;
   if(bike)at={(pedal?.46f:.50f)-o*.20f*steer,1.08f+.03f,o*.25f};
   else{const float turn=clamp(steer*2.2f,-1.1f,1.1f),c=cosf(turn),n=sinf(turn),r=.150f;const float cx=t.seat+(bus?.702f:.53f)-.235f,cy=bus?t.belt+.387f:t.belt-.038f;at={d==Cars06::Tractor?q.x+.42f:cx,(d==Cars06::Tractor?q.y+.34f:cy)+.02f-o*n*r+.03f*c,q.z+o*c*r};}
   w.wristGoal[i]=b.at(at)-b.f*.05f;w.stance.curl[i]=.95f;w.stance.palm[i]=1.1f;}
 }
}
// The player as others see them at a wheel or in a saddle: the clothes of player06.inc.
static F::Look playerLook(int who){
 F::Look l=F::dress(who?52u:11u,F::Worker);auto& c=l.colour;l.woman=float(who);l.tall=who?.93f:1;l.girth=1;l.belly=0;l.wear=F::Tape|F::Cargo;l.text=0;
 l.kit=F::bit(F::Hands)|F::bit(F::Eyes)|F::bit(who?F::HeadD:F::HeadA)|F::bit(who?F::PonyTail:F::Crop)|F::bit(who?F::Jumper:F::Jacket)|F::bit(F::Trousers)|F::bit(F::Boots);if(!who)l.kit|=F::bit(F::HiVis)|F::bit(F::HardHat);
 c[F::Skin]=who?0xffcba6:0xb97852;c[F::Hair]=c[F::Brow]=who?0x4e362b:0x392e2c;c[F::Top]=who?0xd81b36:0xfb601e;c[F::Bottom]=who?0x333549:0x203349;c[F::Under]=0xfb601e;c[F::Hat]=0xffba21;c[F::Shoe]=who?0x191827:0x81462a;c[F::Trim]=0xd5ec58;
 return l;
}
static void drawPlayer(){
 if(user.mode!=2||carCab06||wheelState.panel.disabled||Flight::active())return;
 const auto& w=wheelState;const auto& t=Road::spec(motorChoice);const V f=forward(user.yaw);Actors::Model m{user.eye-V{0,1.12f,0},f,{-f.z,0,f.x},0};Seat q[seatsMost];if(!seats(t.mesh,q))return;
 sitIn(bodyOf(m,w.tyres.heave,w.pitch,w.tyres.lean),t.mesh,q[0],playerLook(0),7u,true,clamp(w.steer,-.5f,.5f),w.distance,0,false);
}
static bool serving(int d){return d==Cars06::Police||d==Cars06::Ambulance||d==Cars06::FireEngine;}
static bool burning(const Actors::Damage& d){return d.exploded||d.fire>.55f;}
// Somebody opens a door and steps out on the side they sat, if there is room.
static C::Soul* stepOut(const Body& b,U kind,const Seat& q,U seed,int seat){
 const auto& t=S::plan(kind);const float side=q.z>=0?1.f:-1.f;
 for(int go=0;go<4;go++){const float s=go&1?-side:side;const V at=b.p+b.f*(q.x-(go>1?1.1f:0.f))+b.r*(s*(t.w+.42f));const float y=C::under(at+V{0,.6f,0},1.8f);if(y<-900||ab(y-b.p.y)>1.1f)continue;const V p={at.x,y,at.z};if(!C::body(p))continue;
  auto* soul=C::born(p,b.r*s,Phys::mix(seed+simTick),jobOf(Cars06::design(kind),seedOf(seed,seat),!seat));if(!soul)return nullptr;const U keep=soul->seed;soul->look=lookOf(kind,seed,seat);(void)keep;++left_;return soul;}
 return nullptr;
}
static void frighten(C::Soul& s,V from,float fear){
 s.pose=C::Stand;s.threat=from;s.danger=C::Vehicle;s.fear=fear;s.saw=true;s.threatUntil=simTick+60*14;s.state=C::Startled;s.since=simTick;s.until=simTick+20+s.seed%40;
}
// Called when a player gets into a car that has people in it: out they come.
static void turnedOut(int slot){
 if(!mapMode||slot<0||slot>=Cars06::merseySlots)return;auto& r=rider[slot];auto& a=Actors::states[Actors::nRoad+slot];if(!r.in)return;const U kind=Actors::seeds[Actors::nRoad+slot].kind;
 const V f=a.dir*float(a.sign);const Body b=bodyOf({a.p,f,{-f.z,0,f.x},0});Seat q[seatsMost];const int n=seats(kind,q);
 for(int i=0;i<n;i++)if(r.in>>i&1)if(auto* s=stepOut(b,kind,q[i],r.seed,i))frighten(*s,a.p,.75f);
 r.in=0;++boarded;
}
static void step(){
 if(!mapMode||replay)return;
 for(int j=0;j<Cars06::merseySlots;j++){
  const int i=Actors::nRoad+j;auto& a=Actors::states[i];auto& r=rider[j];const auto& d=Actors::dents[i];const U kind=Actors::seeds[i].kind;
  if(a.hidden||Rail::mine(WorldTraffic::role[j])){r={};continue;}
  if(r.known&&len(a.p-r.p)>25)r={};
  r.p=a.p;
  if(a.committed){if(!r.known){r={};r.known=1;r.seed=Phys::mix(U(j)*7919u+91u);r.in=fill(kind,r.seed);r.dents=d.count;r.p=a.p;}r.speed=a.speed;r.outAt=0;}
  if(!r.in)continue;
  if(d.count>r.dents||(r.speed>4&&ab(a.speed)<r.speed*.5f&&!a.committed)){r.hitAt=simTick;r.speed=ab(a.speed);}
  r.dents=d.count;
  if(a.committed)continue;
  // Crews have their own way of getting out, in emergency.inc.
  if(serving(Cars06::design(kind))&&!d.count&&a.speed==0){r.in=0;continue;}
  const bool hurt=d.count||d.disabled||d.fire>0||d.wear>.03f;if(!hurt||burning(d)||ab(a.speed)>.3f||ab(a.cruise)>.3f)continue;
  if(!r.outAt){r.outAt=simTick+70+r.seed%90;continue;}
  if(simTick<int(r.outAt))continue;
  Seat q[seatsMost];const int n=seats(kind,q);const V f=a.dir*float(a.sign);const Body b=bodyOf({a.p,f,{-f.z,0,f.x},0});
  for(int k=0;k<n;k++)if(r.in>>k&1){
   if(C::away(a.p)>160){r.in=0;break;}
   if(auto* s=stepOut(b,kind,q[k],r.seed,k)){frighten(*s,a.p,d.fire>0?.9f:.45f);r.in&=~(1u<<k);}
   r.outAt=simTick+(d.fire>0?16:45)+r.seed%30;break;}
 }
}
// Traffic is drawn by actors.inc; this adds the people, near enough to be seen.
static void draw(){
 shown=0;if(!mapMode)return;drawPlayer();
 for(int j=0;j<Cars06::merseySlots;j++){
  const int i=Actors::nRoad+j;const auto& a=Actors::states[i];const auto& r=rider[j];if(a.hidden||!r.in)continue;
  const U kind=Actors::seeds[i].kind;const bool bus=Cars06::bus(kind);const V v=a.p-camera.eye;const float l=dot(v,v);if(l>(bus?130*130:110*110)||!inView(v,bus?8.5f:5.f,l))continue;
  V f=a.dir*float(a.sign);const V flat=norm(V{f.x,0,f.z});Actors::Model m{a.p,flat,{-flat.z,0,flat.x},0};const auto& d=Actors::dents[i];
  float lift=0,pitch=f.y,lean=0;if(!a.committed){const auto ride=Actors::parkRide06(kind,d.missing);lift=ride.lift();pitch+=ride.pitch;lean=ride.lean;}
  else m.p-=a.dir*(a.speed*(1-clamp(Phys::blend,0,1))/60);
  const Body b=bodyOf(m,lift,pitch,lean);Seat q[seatsMost];const int n=seats(kind,q);const float ago=(simTick-int(r.hitAt))/60.f,jolt=r.hitAt&&ago<1.1f?mn(1,ago*9)*(1-ago/1.1f):0;
  for(int k=0;k<n;k++)if(r.in>>k&1&&(l<55*55||!k||bus))sitIn(b,kind,q[k],lookOf(kind,r.seed,k),seedOf(r.seed,k),!k,a.committed?clamp(a.check,-.5f,.5f):0,a.stride,jolt,burning(d));
 }
}
}
