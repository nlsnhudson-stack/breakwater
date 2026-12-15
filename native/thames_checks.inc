// --test --thames-boats. Uses the existing London test save slot.
namespace ThamesQA {
namespace M=Live::Marine;
namespace P=Actors::Passage;
using BellQA::check;
using FleetQA::press;
using FleetQA::waitFrames;
static Camera sight(int j){
 auto& b=M::fleet.boats[j];
 V eye=b.m.p+M::xyz(b,{.32f,.14f,M::Kit::beam[M::type(j)]+2.75f});
 return look(eye,eye-M::Helm::right(b.m.dir));
}
static void run(){
 check(!streetMode&&!merseyMode&&M::total()==P::nShips,"London district");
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
 if(opt("--boat-perf")){FleetQA::benchmark("thames",london);return;}
 // Last vessel exercises the third word of the lazy replay mask.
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
 check(b.damage.count&&M::Hull::flood(b.damage)>0,"Thames breach and ingress");
 M::board(j);check(M::active(),"damaged helm");
 auto saved=b;save();M::reset();replayStart(true,true);check(replay,"Thames save readable");
 for(int t=0;t<180&&replay;t++)waitFrames(1);
 check(!replay&&M::pilot()==j&&!memcmp(&saved,&b,sizeof b)&&len(a.p-b.m.p)<.001f,
       "Thames restored actor, pilot, panel damage and bilges");
 BellQA::frame(FleetQA::broadside(j),"thames-damage");
 int elapsed=0;
 while(!M::Hull::sunk(b.damage)&&elapsed<5700){waitFrames(1);elapsed++;if(elapsed==420)BellQA::frame(FleetQA::broadside(j),"thames-flood");}
 check(M::Hull::sunk(b.damage)&&a.hidden&&!M::active()&&!serviceBusy(),"Thames sunk hull and evacuation");
 logline("THAMES PASS ships=%d classes=%u helm=%d sink_s=%.2f",P::nShips,mask,j,elapsed/60.f);
}
}
