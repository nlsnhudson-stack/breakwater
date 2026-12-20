// --test --thames-boats. Uses the existing London test save slot.
namespace ThamesQA {
namespace M=Live::Marine;
namespace T=Live::Thames;
namespace P=Actors::Passage;
using BellQA::check;
using FleetQA::press;
using FleetQA::waitFrames;
static Camera sight(int j){
 auto& b=M::fleet.boats[j];
 V eye=b.m.p+M::xyz(b,{.32f,.14f,M::Kit::beam[M::type(j)]+2.75f});
 return look(eye,eye-M::Helm::right(b.m.dir));
}
static void crossing(){
 // Preserve the recorded lane-zero velocities and rotations. Move the
 // entire cruiser track 11 cm west to graze the new curved stem between
 // two clear poses, rather than starting in contact with its rubbing band.
 constexpr V track={-.11f,0,0};
 M::reset();
 M::Helm::Motion before[2]={
  {{-253.103149414f,-4.027521610f,550.344970703f},{.182836503f,0,-.983143330f},15.197578430f,-.000000715f,0,5.806657791f},
  {{-247.941696167f,-3.947784662f,543.662597656f},{.988176823f,0,-.153318346f},8.520000458f}};
 before[0].p+=track;
 auto& a=M::fleet.boats[0];auto& b=M::fleet.boats[1];
 a.freeHull=1;a.m=before[0];b.m=before[1];M::pair(0,1);
 check(!b.freeHull&&len(before[0].p-a.m.p)+len(before[1].p-b.m.p)==0,"crossing starts clear");
 a.m={{-253.056732178f,-4.026324272f,550.095336914f},{.182836503f,0,-.983143330f},15.233203888f,-.000000715f,0,5.828990936f};
 b.m={{-247.801376343f,-3.948174953f,543.640808105f},{.988111019f,0,-.153741851f},8.520000458f};
 a.m.p+=track;
 V p=a.m.p,q=b.m.p;
 M::pair(0,1);check(!b.freeHull&&len(p-a.m.p)+len(q-b.m.p)==0,"crossing finishes clear");
 M::pair(0,1,before);
 float shift=len(p-a.m.p)+len(q-b.m.p);
 logline("THAMES SWEEP shift=%.5f driver=%.3f traffic=%.3f",shift,a.m.speed,b.m.speed);
 check(shift>.19f&&shift<.23f&&b.freeHull&&a.m.speed<9&&b.m.speed>10&&
       M::Helm::clear(a.m,0)&&M::Helm::clear(b.m,1),"glancing hit within one fixed step");
}
static void harbour(){
 numEdits=0;clearWorld();tick();M::sync(simTick);
 for(int j=P::nShips;j<T::sailing;j++){
  auto& b=M::fleet.boats[j];int v=M::vessel(j),k=M::type(j);
  check(k==8-(j-P::nShips)&&M::select(k)==j&&!b.freeHull&&M::Helm::clear(b.m,v),
        "outer Thames mooring, vessel type and full hull clearance");
  auto start=b.m;waitFrames(8);
  check(ab(b.m.p.x-start.p.x)<.0001f&&ab(b.m.p.z-start.p.z)<.0001f,"no drift while moored");
  char name[64];sprintf(name,"thames-harbour-%d",k);
  BellQA::frame(FleetQA::broadside(j,k==7?-1.f:1.f),name);
  auto c=sight(j);face(c.eye,c.eye+c.dir);press('V');
  check(M::active()&&M::pilot()==j&&b.freeHull,"board at mooring");
  press('V');check(!M::active()&&user.mode==1,"step onto Thames bank");
  press('V');check(!M::active(),"no helm shortcut from bank");
  face(c.eye,c.eye+c.dir);press('V');check(M::active()&&M::pilot()==j,"free camera vessel selection");
  int steer=k==7?'A':'D';
  keys['W']=keys[steer]=true;inputSample06(1.f/60);waitFrames(120);
  keys['W']=keys[steer]=false;inputSample06(1.f/60);
  check(M::active()&&len(b.m.p-start.p)>.65f&&ab(b.m.yaw)>.0001f&&M::Helm::clear(b.m,v),
        "mooring released, accelerating and steering");
  for(int stop=1;stop<=M::OnDeck::count;stop++){
   press('G');check(M::fleet.seat.walk.deck==stop&&Actors::riding<0,"Thames onboard room");
   V before=M::fleet.seat.walk.foot;
   keys['W']=true;
   for(int i=0;i<7;i++){inputSample06(1.f/60);waitFrames(1);}
   keys['W']=false;
   check(M::fleet.seat.walk.deck==stop&&len(before-M::fleet.seat.walk.foot)>.045f,"walk inside Thames ship");
  }
  logline("THAMES HARBOUR slot=%d type=%d x=%.1f z=%.2f moved=%.3f yaw=%.4f rooms=%d",
   j,k,start.p.x,start.p.z,len(start.p-b.m.p),b.m.yaw,M::fleet.seat.walk.deck);
  if(j==T::sailing-1){
   auto snapshot=M::fleet;save();M::reset();replayStart(true,true);check(replay,"read Thames berths");
   for(int i=0;i<750&&replay;i++)waitFrames(1);
   check(!replay&&M::pilot()==j&&M::fleet.seat.walk.deck==M::OnDeck::count,
         "Thames bridge seat restored");
   for(int i=P::nShips;i<T::sailing;i++)
    check(!memcmp(&snapshot.boats[i],&M::fleet.boats[i],sizeof b),"all three released hulls restored");
  }
  press('V');check(!M::fleet.seat.walk.deck&&M::active(),"leave room for helm");
  press('F');check(!M::active(),"leave Thames ship");
 }
 // A breach belongs to the mapped marine template, never a rail actor.
 for(int j=P::nShips;j<T::sailing;j++){
  pointCamera(sight(j),false,true);check(aimRow==M::tag(j),"harbour panel hit");
  Toy::selected=1;check(Toy::use(4),"harbour pulse");waitFrames(5);
  check(M::fleet.boats[j].damage.count,"harbour hull damaged");
 }
 auto previous=M::fleet.boats[P::nShips+1];
 Menu::act(Menu::HAVEN);tick();
 check(merseyMode&&M::total()==36&&!M::active(),"independent river fleet");
 Menu::place(4);tick();check(!merseyMode&&!M::active()&&M::fleet.boats[P::nShips+1].damage.count==previous.damage.count,"London wreck retained");
 waitFrames(4);check(Tape::ready(),"Thames has a replay");
 visitStreet();check(!Tape::ready()&&!M::active(),"Bell Street has no Thames tape or helm");
 clearWorld();tick();skiptonTravel();clearWorld();tick();Menu::place(4);tick();
 check(M::fleet.boats[P::nShips+1].damage.count==previous.damage.count,"inland resets preserve Thames damage");
 clearWorld();tick();
 for(int t=0;t<9;t++){
  Menu::act(Menu::THAMES_HELM+t);tick();
  check(M::active()&&M::type(M::pilot())==t,"London helm menu");
 }
 logline("THAMES HARBOUR PASS moorings=3 rooms=18");
}
static void flooding(){
 namespace H=Actors::Hull;
 H::Damage d={};H::Frame f(d);
 H::Breach hole={};hole.sill={1,-.45f,1};hole.height=.6f;hole.width=.4f;
 float dry=H::discharge(hole,f,-.5f,-1),low=H::discharge(hole,f,0,-1);
 float risen=H::discharge(hole,f,0,-.1f);
 check(!dry&&low>risen&&risen>0&&!H::discharge(hole,f,0,0)&&
       H::discharge(hole,f,0,.18f)<0,"sill, partial head, equilibrium and drainage");
 d.list=.35f;d.trim=-.13f;
 for(U k=6;k<=7;k++)for(int i=0;i<H::bays(k);i++){
  auto gauge=H::room(d,k,i).sounding(H::Frame(d));
  for(int n=0;n<=20;n++)
   check(ab(gauge.fraction(gauge.level(n*.05f))-n*.05f)<.0001f,"tilted compartment retains volume");
 }
 for(int i=0;i<2;i++){
  int v=P::nShips+3*i;
  auto ingress=[&](float radius,int ticks){
   d={};FleetQA::sideOpening(d,v,-1,.36f,1,radius);
   for(int t=0;t<ticks;t++)H::step(d,v,1.f/60);
   return H::flood(d,6);
  };
  float small=ingress(.18f,600*60),tonnes=H::tonnes(d,6);
  check(small>0&&small<.04f&&!H::parted(d)&&!H::sunk(d)&&d.list>0&&d.depth>0&&
        FleetQA::wetOnly(d,6,1u<<3),"isolated puncture still afloat after ten minutes");
  // Continue with the same 30 Hz flood substeps, independent of world traffic.
  for(int s=600;s<7200;s++)H::step(d,v,1);
  float stable=H::flood(d,6);
  for(int s=0;s<300;s++)H::step(d,v,1);
  logline("THAMES PIN small=%.6f stable=%.6f later=%.6f",small,stable,H::flood(d,6));
  check(!H::sunk(d)&&!H::parted(d)&&stable>small&&stable<.25f&&H::flood(d,6)>=stable-.0001f&&
        FleetQA::wetOnly(d,6,1u<<3),"local ingress stays bounded below the intact sill");
  float large=ingress(4,60*60);
  check(!H::sunk(d)&&!H::parted(d)&&large>small&&H::tonnes(d,6)>tonnes,"severe ingress with reserve buoyancy");
  logline("THAMES HEAD vessel=%d small600=%.5f tonnes=%.2f stable=%.5f large60=%.5f",v,small,tonnes,stable,large);
  auto lifetime=[&](float scale,float& early){
   d={};H::Cabin::Water cabins={};FleetQA::allSections(d,v,-1,scale);
   int ticks=0;early=0;
   while(!H::sunk(d)&&ticks<400*60){
    auto load=H::Cabin::advance(cabins,d,v,0,1.f/60);
    H::stairFlow(d,v,cabins,0,1.f/60,load);
    H::step(d,v,1.f/60,load,false,&cabins);++ticks;
    if(ticks==5*60){
     early=H::flood(d,6);
     check(FleetQA::wetOnly(d,6,0x3fu),"all six breached compartments admit water");
    }
   }
   logline("THAMES aftermath q=%.4f depth=%.4f settled=%d",H::flood(d,6),d.depth,d.gone);
   check(early>0&&H::flood(d,6)>early&&d.depth>1&&ticks>12*60&&H::valid(d,v),"six real shell openings increase draft and admit water");
   return ticks/60.f;
  };
  float early,earlyWide;
  float narrow=lifetime(.72f,early),wide=lifetime(1.25f,earlyWide);
  // Internal passages can limit both rates once all six holds are wet.
  check(earlyWide>early,"larger submerged apertures admit more water in the first five seconds");
  logline("THAMES BUOYANCY vessel=%d six=%.2f wide=%.2f early=%.5f earlyWide=%.5f",v,narrow,wide,early,earlyWide);
 }
 H::clear();
}
static void seaTrial(){
 numEdits=0;clearWorld();tick();M::sync(simTick);
 int samples=0;
 for(int j=T::sailing;j<T::count;j++){
  int v=M::vessel(j);
  const auto& ship=T::crossings[j-T::sailing];
  int ticks=T::channels[ship.route].period;
  check(v==ship.vessel&&M::type(j)==(v==P::nShips+1?7:6),"ocean template");
  for(int t=0;t<ticks;t+=60){
   auto a=M::scheduled(j,t),b=M::scheduled(j,t+60);
   check(ab(len(a.p-b.p)-a.speed)<.03f&&dot(a.dir,b.dir)>.998f,"continuous turn at sea");
   check(M::Helm::clear(a,v),"clear London shipping channel");
   for(int k=T::sailing;k<T::count;k++)if(k!=j)
    check(len(a.p-M::scheduled(k,t).p)>145,"independent sailing lanes");
   samples++;
  }
  auto& b=M::fleet.boats[j];auto start=b.m;
  char name[64];sprintf(name,"thames-sailing-%d",j);
  BellQA::frame(FleetQA::broadside(j),name);
  waitFrames(30);
  check(!b.freeHull&&len(b.m.p-start.p)>1.5f,"automatic passage");
  auto c=sight(j);face(c.eye,c.eye+c.dir);press('V');
  check(M::pilot()==j&&b.freeHull,"take helm underway");
  keys['W']=keys['D']=true;inputSample06(1.f/60);waitFrames(24);
  keys['W']=keys['D']=false;inputSample06(1.f/60);
  check(b.m.yaw>.0001f&&M::Helm::clear(b.m,v),"ocean steering");
  for(int k=1;k<=M::OnDeck::count;k++){
   press('G');check(M::fleet.seat.walk.deck==k,"deck on moving ocean ship");
  }
  press('F');check(!M::active(),"leave underway");
  FleetQA::hole(j,2.25f);
  check(M::Hull::flood(b.damage,M::type(j))>0,"ocean breach");
  logline("THAMES SAILING slot=%d vessel=%d x=%.1f z=%.1f speed=%.2f",j,v,start.p.x,start.p.z,start.speed);
 }
 // Revisit the offshore Meridian. Restore its own helm and cut record
 // while its sister ship and both cargo hulls retain independent states.
 M::board(T::sailing);press('G');
 check(M::fleet.seat.walk.deck==1,"Meridian deck before save");
 auto snapshot=M::fleet;save();M::reset();replayStart(true,true);
 check(replay,"read extended Thames fleet");
 for(int t=0;t<500&&replay;t++)waitFrames(1);
 check(!replay&&M::pilot()==T::sailing&&M::fleet.seat.walk.deck==1,"Meridian deck restored");
 for(int j=T::sailing;j<T::count;j++)
  check(!memcmp(&snapshot.boats[j],&M::fleet.boats[j],sizeof snapshot.boats[j]),"independent ocean damage restored");
 logline("THAMES SAILING PASS ships=%d samples=%d",T::count-T::sailing,samples);
}
static void run(){
 check(!streetMode&&!merseyMode&&M::total()==T::count&&T::count==P::nShips+9,"London district");
 Menu::open(Menu::NONE);numEdits=0;replay=false;clearWorld();tick();M::sync(simTick);
 U mask=0;
 for(int j=0;j<P::nShips;j++){
  auto& b=M::fleet.boats[j];auto& a=Actors::states[P::berth+j];
  mask|=1u<<M::type(j);
  check(M::vessel(j)==j&&len(a.p-b.m.p)<.001f&&M::Helm::clear(b.m,j),"Thames actor pose and clearance");
  Camera c=sight(j);V n;float d=16;
  check(M::trace(c.eye,c.dir,d,n)==j&&d<10,"Thames panel trace");
 }
 check(mask==63,"six Thames classes");
 int london=0;float best=1e10f;
 for(int i=0;i<P::nShips;i++){
  float near=len(M::fleet.boats[i].m.p-V{-180,-4,165});
  if(near<best){london=i;best=near;}
 }
 Menu::act(Menu::DAY);
 BellQA::frame(FleetQA::broadside(london),"thames-day");
 Menu::act(Menu::SUNSET);
 BellQA::frame(FleetQA::broadside(london),"thames-dusk");
 Menu::act(Menu::DAY);
 if(opt("--boat-perf")){FleetQA::benchmark("thames",london);FleetQA::benchmark("thames-liner",P::nShips+2);return;}
 // Last lane vessel exercises the third word of the lazy replay mask.
 int j=P::nShips-1,id=P::berth+j;
 auto& a=Actors::states[id];auto& b=M::fleet.boats[j];auto& other=Actors::states[P::berth];
 V neighbor=other.p;
 face(a.p+V{0,2.22f,0},a.p+a.dir);press('G');
 check(Actors::riding==id&&serviceBusy()&&!M::active(),"G boards a moving Thames deck");
 press('V');check(M::active()&&M::pilot()==j&&!serviceBusy(),"V takes helm from deck");
 auto start=b.m;
 keys['W']=true;keys['D']=true;inputSample06(1.f/60);waitFrames(32);
 keys['W']=keys['D']=false;inputSample06(1.f/60);
 check(len(a.p-b.m.p)<.001f&&len(a.p-start.p)>1&&b.m.yaw>.001f&&
       len(other.p-neighbor)>1&&M::Helm::clear(b.m,j),"Thames helm, turn and independent traffic");
 press('C');check(M::fleet.seat.inside,"Thames helm view");press('C');
 press('G');check(Actors::riding==id&&!M::active(),"G returns to original passenger deck");
 float before=Deck::along;keys['W']=true;waitFrames(5);keys['W']=false;
 check(Actors::riding==id&&Deck::along>before,"walk aboard drifting vessel");
 press('G');check(!serviceBusy(),"G disembarks");
 Camera c=sight(j);face(c.eye,c.eye+c.dir);press('V');
 check(M::active()&&M::pilot()==j,"V ray-boards drifting vessel");
 press('V');check(!M::active(),"V leaves helm");
 pointCamera(sight(j),false,true);check(aimRow==M::tag(j),"Thames hit uses hull ID");
 Toy::selected=1;check(Toy::use(2.25f),"Thames pulse");waitFrames(14);
 check(b.damage.count&&M::Hull::flood(b.damage,M::type(j))>0,"Thames breach and ingress");
 M::board(j);check(M::active(),"damaged helm");
 auto saved=b;save();M::reset();replayStart(true,true);check(replay,"Thames save readable");
 for(int t=0;t<180&&replay;t++)waitFrames(1);
 check(!replay&&M::pilot()==j&&!memcmp(&saved,&b,sizeof b)&&len(a.p-b.m.p)<.001f,
       "Thames restored actor, pilot, panel damage and bilges");
 BellQA::frame(FleetQA::broadside(j),"thames-damage");
 FleetQA::allSections(b.damage,M::vessel(j),j);
 int elapsed=0;
 while(!M::Hull::sunk(b.damage)&&elapsed<5700){waitFrames(1);elapsed++;if(elapsed==420)BellQA::frame(FleetQA::broadside(j),"thames-flood");}
 check(M::Hull::sunk(b.damage)&&a.hidden&&!M::active()&&!serviceBusy(),"Thames sunk hull and evacuation");
 logline("THAMES PASS ships=%d classes=%u helm=%d sink_s=%.2f",P::nShips,mask,j,elapsed/60.f);
 harbour();flooding();seaTrial();crossing();
}
}
