// Starting at the wheel of every ship a map has: out into open water, sail and
// turn, leave the wheel, walk about, take it again, start again, save and load.
namespace BoatQA {
namespace M=Live::Marine;
static int bad;
static bool test(bool ok,const char* what){if(!ok)++bad;logline("MAPBOATS %s %s",ok?"PASS":"FAIL",what);return ok;}
static int offeredBoats(){int n=0;for(int i=0;i<M::Kit::Own::count;i++)n+=M::Boats::offered(i);return n;}
static void press(int key){consume();pressed[key]=true;M::controls(1.f/60);consume();}
// Held keys, through the same call the game makes.
static float shoal,slip;
static void sail(int n,const char* held){
 for(int i=0;i<n&&M::active();i++){
  for(const char* k=held;*k;k++)keys[int(*k)]=true;M::controls(1.f/60);for(const char* k=held;*k;k++)keys[int(*k)]=false;
  tick();consume();eventCount=0;
  if(M::active()){
   const int j=M::pilot(),t=M::type(j);auto& b=M::fleet.boats[j];const V r=M::Helm::right(b.m.dir);
   for(int u=-2;u<3;u++)for(int s=-1;s<2;s++)shoal=mn(shoal,World::depthAt(b.m.p+b.m.dir*(u*.5f*M::Kit::length[t])+r*(s*M::Kit::beam[t]))-M::Helm::hulls[t].draft);
   slip=mx(slip,ab(b.m.p.y-M::Helm::waterline()));
  }
 }
}
static void picture(const char* name){if(opt("--quick"))return;Phys::blend=1;for(int k=0;k<3;k++){render(getCamera(),true,60,0);SwapBuffers(dc);}render(getCamera(),true,60,0);char path[80];sprintf(path,"boat-%s.tga",name);capture(path);BellQA::check(!glGetError()&&SwapBuffers(dc),"boat picture");}
static void all(){
 BellQA::mapStart();bad=0;char s[160];const int most=M::Kit::Own::count;
 Menu::open(Menu::HOME);Menu::paint();bool row=false;for(int i=0;i<Menu::count;i++)row|=Menu::list[i].id==Menu::MENU_HARBOUR;test(row,"the start page offers boats");
 Menu::act(Menu::MENU_HARBOUR);Menu::paint();int rows=0;for(int i=0;i<Menu::count;i++){int id=Menu::list[i].id;rows+=id>=Menu::MENU_SAIL&&id<Menu::MENU_SAIL+most;}
 logline("MAPBOATS %d designs in the file, %d on the water, %d listed",most,offeredBoats(),rows);test(rows==offeredBoats()&&rows>0,"every ship on the map is listed once");
 for(int i=0,at=0;i<most;i++)if(M::Boats::offered(i)){
  numEdits=0;clearWorld();user={};user.mode=1;user.eye=streetOrigin+World::head.start;tick();
  Menu::open(Menu::HOME);Menu::act(Menu::MENU_HARBOUR);Menu::paint();
  for(int k=0;k<Menu::count;k++)if(Menu::list[k].id==Menu::MENU_SAIL+i){Menu::focus=k;Menu::keyboard=true;}
  if(!opt("--quick")){Menu::renderMenu();Menu::renderMenu();sprintf(s,"boat-menu%d.tga",i);capture(s);SwapBuffers(dc);}
  double t0=now();Menu::act(Menu::MENU_SAIL+i);t0=now()-t0;tick();++at;
  sprintf(s,"start on the %s",M::Boats::name(i));if(!test(!Menu::page&&M::active()&&!M::fleet.seat.walk.deck&&M::vessel(M::pilot())==M::Kit::first+4+i,s))continue;
  const int j=M::pilot(),t=M::type(j);auto& b=M::fleet.boats[j];const V p0=b.m.p,f0=b.m.dir;shoal=1e9f;slip=0;const V place=p0-streetOrigin;
  float run=0;while(run<1500&&World::depthAt(p0+f0*run)>M::Helm::hulls[t].draft+1)run+=10;
  test(run>200,"open water ahead");sprintf(s,"%d-start",i);picture(s);
  press('C');test(M::fleet.seat.inside,"C goes to the view from the bridge");sail(2,"");sprintf(s,"%d-bridge",i);picture(s);press('C');test(!M::fleet.seat.inside,"and back outside");
  sail(600,"W");const V p1=b.m.p;const float straight=b.m.speed;sprintf(s,"%d-under-way",i);picture(s);
  sail(600,"WD");const float turned=ab(atan2f(cross(f0,b.m.dir).y,dot(f0,b.m.dir)));const bool right=dot(M::Helm::right(f0),b.m.dir)>0;
  logline("MAPBOATS %s %s slot %d found in %.0f ms at %.0f/%.0f depth %.1f run %.0f: %.0f m in 10 s, %.1f then %.1f m/s, turned %.2f rad, least water under keel %.1f, bob %.2f, cuts %d",M::Boats::name(i),M::Boats::kind(i),j,1000*t0,place.x,place.z,World::depthAt(p0),run,len(p1-p0),straight,b.m.speed,turned,shoal,slip,int(b.damage.count));
  test(M::active()&&len(p1-p0)>10&&dot(p1-p0,f0)>0,"it sails the way it points");test(turned>(M::Kit::length[t]>60?.08f:.4f),"it turns");test(right||turned>1.5f,"D turns to starboard");
  test(shoal>0,"it never touches the bottom");test(!b.damage.count&&!M::Hull::sunk(b.damage)&&slip<.1f,"it stays afloat and whole");
  const float before=b.m.speed;sail(300,"S");test(b.m.speed<before-.3f,"S slows it");
  // Off the wheel, about the deck and back.
  press('F');auto& w=M::fleet.seat.walk;if(!test(M::active()&&w.deck>0,"F leaves the wheel for the deck"))continue;
    sail(2,"");sprintf(s,"%d-deck",i);picture(s);test(M::byWheel(),"the wheel is in reach from there");const V foot=w.foot;const float yaw=w.yaw;float far=0;
  for(int k=0;k<4&&far<1.2f;k++){w.yaw=yaw+3.14159265f+k*.9f;for(int n=0;n<90;n++){sail(1,"W");if(!M::active())break;far=mx(far,len(w.foot-foot));}}
  logline("MAPBOATS walked %.2f m, on deck %d",far,w.deck);if(!test(M::active()&&w.deck&&far>.7f,"you can walk about"))continue;
  int k=0;for(;k<600&&!M::byWheel();k++){V d=foot-w.foot;w.yaw=atan2f(d.z,d.x);sail(1,"W");}
  if(!M::byWheel())press('C');
  press('F');test(M::active()&&!w.deck,"F by the wheel takes it again");const float v0=b.m.speed;// One that ran up the bank while it was let go has to back off it.
  sail(180,b.damage.count?"S":"W");test(b.damage.count?b.m.speed<-.3f:b.m.speed>v0,b.damage.count?"and it backs off the bank":"and the engine answers");
  // The same again: the first stays where it is.
  const V left=b.m.p;int same=0;for(int q=0;q<M::total();q++)same+=M::vessel(q)==M::Kit::first+4+i;
  circleRespawn06(0);tick();const bool on=M::active()&&M::vessel(M::pilot())==M::Kit::first+4+i;test(on&&!M::fleet.seat.walk.deck,"the restart key gives another start on the same sort");
  if(on&&same>1){test(M::pilot()!=j&&b.freeHull&&len(b.m.p-left)<20,"the first one stays where it was left");}
  if(on){auto& c=M::fleet.boats[M::pilot()];const V q=c.m.p;sail(180,"W");test(len(c.m.p-q)>.5f,"the new one sails");}
 }
 // From the quay to the wheel of a moored ship, and back to the quay.
 {
  numEdits=0;clearWorld();if(split)toggleSplit();int tried=0,on=0,off=0;
  for(int j=0;j<M::total();j++){
   if(World::ships[j].route>=0)continue;M::release();M::sync(simTick);auto& b=M::fleet.boats[j];const int t=M::type(j);
   // Somewhere to stand beside it.
   bool stood=false;for(int side=-1;side<2&&!stood;side+=2)for(int u=-4;u<5&&!stood;u++)for(int k=0;k<6&&!stood;k++){
    V p=b.m.p+b.m.dir*(u*.2f*M::Kit::length[t])+M::Helm::right(b.m.dir)*(side*(M::Kit::beam[t]+.7f+k*.6f));const float y=level(p+V{0,4.3f,0},4);
    if(y<M::Helm::waterline()+.43f||overlap({p.x,y+.97f,p.z},{.32f,.93f,.32f}))continue;V to=b.m.p-p;user={{p.x,y+1.69f,p.z},atan2f(to.x,-to.z),0,0,0,1,true};stood=true;
   }
   if(!stood)continue;++tried;press('V');const bool a=M::active()&&M::pilot()==j&&!M::fleet.seat.walk.deck;on+=a;if(!a)continue;
   sail(2,"");press('F');if(!M::active()||!M::fleet.seat.walk.deck)continue;
   auto& w=M::fleet.seat.walk;for(int turn=0;turn<6&&M::byWheel();turn++){w.yaw+=1.0471976f;for(int n=0;n<60&&M::active()&&M::byWheel();n++)sail(1,"W");}
   if(!M::active())continue;press('V');off+=!M::active()&&user.mode==1&&user.grounded;
  }
  logline("MAPBOATS from the quay: %d ships beside a quay, %d wheels taken, %d times back ashore",tried,on,off);test(tried>3&&on==tried,"V beside a moored ship takes its wheel");test(off>=tried-1,"and V on deck steps ashore again");M::release();
 }
 // Two players: the second comes along, and the picture holds.
 {
  numEdits=0;clearWorld();Menu::open(Menu::HOME);if(!split)toggleSplit();int big=0;for(int i=0;i<most;i++)if(M::Boats::offered(i)&&M::Boats::sort(i)==2)big=i;
  Menu::act(Menu::MENU_SAIL+big);tick();test(split&&M::active(),"start on a boat with two players");logline("MAPBOATS second player aboard=%d, %.1f m away",int(Live::ShipGuest::active()),len(guest.eye-user.eye));
  sail(120,"W");test(M::active()&&Live::ShipGuest::active(),"the second player stands on the same ship");picture("split");toggleSplit();
 }
 // Kept at the wheel, and brought back there.
 {
  numEdits=0;clearWorld();Menu::open(Menu::HOME);int one=0;for(int i=0;i<most;i++)if(M::Boats::offered(i))one=i;Menu::act(Menu::MENU_SAIL+one);sail(300,"WA");const int j=M::pilot();const V p=M::fleet.boats[j].m.p,d=M::fleet.boats[j].m.dir;const float v=M::fleet.boats[j].m.speed;
  save();sail(300,"W");M::release();clearWorld();user.mode=1;user.eye=streetOrigin+World::head.start;tick();test(!M::active(),"a fresh world has nobody at the wheel");
  replayStart(true,true);int k=0;for(;k<40000&&replay;k++){tick();eventCount=0;}auto& b=M::fleet.boats[j];
  logline("MAPBOATS loaded after %d ticks: active=%d pilot %d of %d, %.2f m off, speed %.2f of %.2f",k,int(M::active()),M::pilot(),j,len(b.m.p-p),b.m.speed,v);
  test(!replay&&M::active()&&M::pilot()==j&&!M::fleet.seat.walk.deck&&len(b.m.p-p)<1&&dot(b.m.dir,d)>.999f,"a game saved at the wheel comes back at the wheel");
  const float q=b.m.speed;sail(120,"W");test(b.m.speed>q,"and sails on");circleRespawn06(0);tick();test(M::active()&&M::vessel(M::pilot())==M::Kit::first+4+one,"the restart key still knows the ship");
 }
 logline("MAPBOATS %s, %d wrong",bad?"FAIL":"PASS",bad);if(bad)fail("Boat start checks");
}
}
