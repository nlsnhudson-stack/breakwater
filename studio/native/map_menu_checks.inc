// The front end of a Studio map: every row works and nothing old is left on it.
namespace MapMenuQA {
static int passed,failed;
static void test(bool ok,const char* what){(ok?passed:failed)++;logline("MAPMENU %s %s",ok?"PASS":"FAIL",what);}
static bool pictures;
static void shot(const char* name){
 if(!pictures)return;
 Menu::renderMenu();Menu::renderMenu();char path[80];sprintf(path,"bell-menu-%s.tga",name);capture(path);BellQA::check(!glGetError()&&SwapBuffers(dc),"menu picture");
}
static void shotPlay(const char* name){
 if(!pictures)return;
 Phys::blend=1;render(getCamera(),true,60,0);char path[80];sprintf(path,"bell-menu-%s.tga",name);capture(path);BellQA::check(!glGetError()&&SwapBuffers(dc),"play picture");
}
// Old towns, tools and services must not be on any page.
static bool clean(){
 Menu::paint();
 for(int i=0;i<Menu::count;i++){
  int id=Menu::list[i].id;auto& b=Menu::list[i];
  if(id==Menu::SANTA||id==Menu::FLYBY||id==Menu::TRAFFIC||
     id==Menu::WINTERBOURNE||id==Menu::FIELD||(id>=Menu::FLY+Flight::count&&id<Menu::MAP_CAR)||(id>=Menu::WEAPON+Arsenal::kinds&&id<Menu::FLY)||(id>=Menu::START&&id<Menu::WEAPON)){logline("MAPMENU OLD id=%d page=%d",id,Menu::page);return false;}
  if(b.x<0||b.y<0||b.x+b.w>Menu::widthUI+1||b.y+b.h>Menu::heightUI+1){logline("MAPMENU OUTSIDE id=%d page=%d at %d/%d",id,Menu::page,b.x,b.y);return false;}
  for(int j=0;j<i;j++){auto& o=Menu::list[j];if(b.x<o.x+o.w&&o.x<b.x+b.w&&b.y<o.y+o.h&&o.y<b.y+b.h){logline("MAPMENU OVERLAP %d %d page=%d",id,o.id,Menu::page);return false;}}
 }
 return Menu::count>0;
}
static void press(int key){consume();pressed[key]=true;Menu::handle();consume();}
static void home(){if(split)toggleSplit();numEdits=0;replay=false;clearWorld();Menu::open(Menu::HOME);Menu::paint();}
static void all(){
 BellQA::mapStart();test((displayStyle(true)&displayStyle(false)&0x10000000u)!=0,"Both display modes keep the window visible");pictures=!opt("--quick");
 Menu::act(Menu::DAY);home();test(clean(),"start page");shot("home");
 int first=Menu::list[0].id;test(first==Menu::GO||first==Menu::LOAD,"the first row plays");
 press(40);test(Menu::focus==1,"arrows move down the list");shot("home-plane");
 Menu::act(Menu::NIGHT);shot("home-night");Menu::act(Menu::SUNSET);shot("home-sunset");Menu::act(Menu::DAY);
 Menu::act(Menu::GO);tick();test(!Menu::page&&!Menu::titleMode&&user.mode==1&&user.grounded,"start on foot");shotPlay("foot");
 // Aircraft.
 home();Menu::act(Menu::MENU_HANGAR);test(Menu::page==Menu::HANGAR&&clean(),"plane page");shot("hangar");
 press(40);press(40);Menu::paint();test(Menu::choice==6,"moving the choice changes the aircraft");shot("hangar-2");
 Menu::focus=4;Menu::act(Menu::NIGHT);shot("hangar-night");Menu::act(Menu::DAY);
 press(27);test(Menu::page==Menu::HOME&&Menu::titleMode,"Esc goes back to the start page");
 for(int i=0,row=0;i<Flight::count;i++)if(Flight::offered(i)){
  home();Menu::act(Menu::MENU_HANGAR);Menu::focus=row++;Menu::paint();press(13);tick();auto& a=Flight::plane;
  V to=streetOrigin+World::head.start-a.p;to.y=0;bool ok=!Menu::page&&Flight::active()&&a.exists&&a.model==i&&a.pilot==1&&a.p.y>40&&dot(norm(to),norm(a.v))>.9f;
  for(int k=0;k<120;k++)tick();ok=ok&&!a.crashed&&a.p.y>25;
  if(!ok)logline("MAPMENU PLANE %d active=%d model=%d y=%.1f crashed=%d",i,int(Flight::active()),a.model,a.p.y,int(a.crashed));
  char what[60];sprintf(what,"start in the %s",Flight::name(i));test(ok,what);
  if(pictures){
   // With the plane taken away the same view must look different.
   Phys::blend=1;Camera c=look(a.p+a.orient().rotate(V{Flight::length(i)*.8f,Flight::length(i)*.35f,-Flight::length(i)*.9f}),a.p);
   auto grab=[&](){render(c,false,0,0);targets();static B px[64*64*4];glReadPixels(W/2-32,Ht/2-32,64,64,0x1908,0x1401,px);U h=2166136261u;for(B q:px)h=(h^q)*16777619u;return h;};
   U with=grab();if(i==2||i==6){render(c,false,0,0);targets();char n[40];sprintf(n,"bell-menu-plane%d.tga",i);capture(n);}SwapBuffers(dc);
   a.exists=false;U without=grab();a.exists=true;SwapBuffers(dc);test(with!=without,"the plane can be seen");
  }
  if(i==2||i==5){char n[20];sprintf(n,"fly%d",i);shotPlay(n);}
 }
 // From the airport: standing on the runway, then off it under the player's own hands.
 if(World::air.half>0){
  home();Menu::act(Menu::MENU_AIRPORT);test(Menu::page==Menu::HANGAR&&clean(),"airport page");shot("airport");
  for(int i=0,row=0;i<Flight::count;i++)if(Flight::offered(i)){
   home();Menu::act(Menu::MENU_AIRPORT);Menu::focus=row++;Menu::paint();press(13);tick();auto& a=Flight::plane;const V from=a.p;
   bool stood=Flight::active()&&a.model==i&&a.pilot==1&&a.grounded&&len(a.v)<.5f;for(int k=0;k<90;k++){tick();eventCount=0;}
   stood=stood&&!a.crashed&&len(V{a.p.x-from.x,0,a.p.z-from.z})<1;if(i==2)shotPlay("runway");
   float off=0;int k=0;keys['W']=true;for(;k<2400&&!a.crashed;k++){keys[40]=len(a.v)>.42f*Flight::speed(i)&&a.pitch<.20f;inputSample06(1.f/60);tick();eventCount=0;if(!off&&!a.grounded&&a.p.y>from.y+3)off=a.p.x-from.x;if(a.p.y>from.y+60)break;if(i==2&&k==420)shotPlay("runway-roll");}
   keys['W']=keys[40]=false;consume();char what[90];sprintf(what,"%s takes off from the runway after %.0f m",Flight::name(i),off);
   logline("MAPMENU RUNWAY %d stood=%d off=%.0f high=%.1f speed=%.0f after %d crashed=%d",i,stood,off,a.p.y-from.y,len(a.v),k,int(a.crashed));test(stood&&off>60&&off<1240&&!a.crashed&&a.p.y>from.y+40,what);
  }
 }
 // Flying into the town breaks both the plane and what it hits.
 {
  home();Menu::act(Menu::MENU_FLY+2);tick();auto& a=Flight::plane;V at={};
  for(U i=0;i<World::head.places;i++)if(Phys::StreetBreak::building(World::ownerAt(i))){at=streetOrigin+World::places[i].p;break;}
  a.p=at+V{0,7,170};a.v={0,0,-100};a.yaw=a.pitch=a.bank=0;int k=0;for(;k<420&&!a.crashed;k++){tick();eventCount=0;}
  for(int j=0;j<40;j++){tick();eventCount=0;}
  logline("MAPMENU CRASH after=%d crashed=%d cuts=%d pieces=%d",k,int(a.crashed),numEdits,Phys::pieces);test(a.crashed&&numEdits>0,"a plane crashes into a building");
  if(pictures){Phys::blend=1;render(look(at+V{46,30,62},at+V{0,4,6}),false,0,0);targets();capture("bell-menu-crash.tga");SwapBuffers(dc);}
 }
 // Vehicles.
 const int showing[]={8,13,20,27};
 home();Menu::act(Menu::MENU_GARAGE);test(Menu::page==Menu::GARAGE&&clean(),"vehicle page");shot("garage");
 const Actors::State before=Actors::states[Actors::nRoad+8];
 for(int i:showing){Menu::focus=i;Menu::paint();char n[20];sprintf(n,"garage-%d",i);shot(n);}
 {auto& a=Actors::states[Actors::nRoad+8];test(len(a.p-before.p)<.001f&&a.hidden==before.hidden,"looking at a vehicle does not move it");}
 int cars=0,good=0;
 for(int i=0;i<Cars06::offered;i++)if(Cars06::known[i]){
  home();Menu::act(Menu::MENU_DRIVE+i);tick();++cars;bool ok=!Menu::page&&user.mode==2&&motorChoice==Road::choices+i;good+=ok;if(!ok)logline("MAPMENU CAR %d mode=%d choice=%d",i,user.mode,motorChoice);
 }
 logline("MAPMENU cars %d of %d",good,cars);test(cars>8&&good==cars,"start in every vehicle");shotPlay("drive");
 // Boats. Each start is sailed in the --map-boats check.
 home();Menu::act(Menu::MENU_HARBOUR);test(Menu::page==Menu::HARBOUR&&clean(),"boat page");press(27);test(Menu::page==Menu::HOME,"Esc goes back from the boats");
 // The pages used while playing.
 home();Menu::act(Menu::GO);tick();
 const int pages[]={Menu::PAUSE,Menu::KIT,Menu::MAP,Menu::HELP,Menu::SETTINGS,Menu::CONFIRM};const char* names[]={"pause","sandbox","vehicles","controls","settings","confirm"};
 for(int i=0;i<6;i++){Menu::question=Menu::RESET;Menu::open(pages[i]);char what[60];sprintf(what,"%s page",names[i]);test(clean(),what);shot(names[i]);Menu::open(Menu::NONE);}
 for(int i=0;i<Arsenal::kinds;i++){Menu::open(Menu::KIT);Menu::act(Menu::WEAPON+i);if(Toy::selected!=Arsenal::order[i]||Menu::page)break;if(i==Arsenal::kinds-1)test(true,"sandbox page picks each weapon");}
 bool wheel=true;
 for(int i=0;i<Arsenal::kinds;i++){const int key[]={'1','2','3','4','5','6'};Menu::chooseWheel(0);press(key[i]);wheel&=Menu::sector==i;if(i==1)shot("wheel");press(13);wheel&=!Menu::page&&Toy::selected==Arsenal::order[i];}
 test(wheel,"weapon wheel picks each weapon");
 int edits=numEdits;V where=user.eye;
 const int old[]={Menu::SANTA,Menu::FLYBY,Menu::TRAFFIC,Menu::CAR+2};for(int id:old)Menu::act(id);
 test(numEdits==edits&&len(user.eye-where)<.01f&&user.mode==1,"old services do nothing");
 // Two players, each with a weapon of their own.
 home();Menu::act(Menu::TOGGLE);test(split,"split screen from the start page");Menu::paint();shot("home-split");Menu::act(Menu::GO);tick();
 test(split&&!Menu::page&&len(guest.eye-user.eye)<8,"both players start together");Arsenal::pick(0,Arsenal::Launcher);Arsenal::pick(1,Arsenal::Sledge);tick();
 test(Toy::selected==Arsenal::Launcher&&Toy::guestSelected==Arsenal::Sledge,"each player has their own weapon");shotPlay("split");toggleSplit();
 // The picture: presets, single parts, resolution, and all of it kept.
 {
  using namespace Quality;const Picks as=picks;auto same=[](const Picks& p,const Picks& q){return p.shadows==q.shadows&&p.distance==q.distance&&p.plants==q.plants&&p.light==q.light&&p.lines==q.lines&&p.sync==q.sync&&p.clouds==q.clouds&&p.mirrors==q.mirrors&&p.crease==q.crease&&p.glow==q.glow&&p.smoke==q.smoke;};
  home();Menu::act(Menu::OPTIONS);test(Menu::page==Menu::SETTINGS&&clean(),"settings page");shot("settings");
  Menu::act(Menu::ENGINE_LIST);test(clean(),"more graphics options");shot("settings-more");Menu::act(Menu::ENGINE_LIST);test(clean(),"engine options");shot("settings-engine");Menu::act(Menu::ENGINE_LIST);
  for(int i=0;i<4;i++){Menu::act(Menu::PICTURE+i);test(preset()==i,names[i]);Menu::renderMenu();test(!glGetError(),"the picture is drawn at this level");}
  Menu::act(Menu::PICTURE);Menu::act(Menu::PICTURE_LIGHT);test(preset()<0&&picks.light==MEDIUM&&picks.shadows==LOW,"one part can differ");shot("settings-own");
  int sizes=0;do{Menu::act(Menu::PICTURE_LINES);Menu::renderMenu();++sizes;if(picks.lines&&(lines()!=picks.lines||lines()>Ht+Ht/2))sizes=99;}while(picks.lines&&sizes<20);
  test(sizes>1&&sizes<12&&!glGetError(),"every resolution is drawn and it comes back to the screen's own");
  picks={LOW,HIGH,MEDIUM,ULTRA};picks.lines=900;picks.sync=false;picks.clouds=false;picks.smoke=1;const Picks want=picks;
  if(opt("--picture-settings")){
   test(write(),"the choice is saved");picks={};read();test(same(picks,want),"and read back");
   H f=openf(file(),true);put(f,"picture=9999\r\n",14);closef(f);picks={};read();test(same(picks,Picks{}),"a damaged file is ignored");write();
  }
  picks=as;home();
 }
 // Saving puts Continue at the top.
 save();home();Menu::paint();test(Menu::list[0].id==Menu::LOAD,"Continue is offered after a save");shot("home-continue");
 press(13);for(int i=0;i<400&&replay;i++)tick();test(!Menu::page&&!Menu::titleMode,"Continue returns to play");
 if(opt("--test-display")){
  auto visible=(int(*)(H))GetProcAddress(GetModuleHandleA("user32.dll"),"IsWindowVisible");
  home();
  for(int i=0;i<4;i++){
   Menu::act(Menu::FULL);pump();Menu::renderMenu();
   test(visible&&visible(win)&&fullScreen==!(i&1)&&W>0&&Ht>0&&SwapBuffers(dc)&&!glGetError(),"Fullscreen round trip stays visible and draws");
  }
 }
 logline("MAPMENU %s passed=%d failed=%d",failed?"FAIL":"PASS",passed,failed);if(failed)fail("map menu checks");
}
// What each part of the picture costs in a busy street, from the ground.
static void costs(){
 using namespace Quality;BellQA::mapStart();pictures=true;user.mode=0;const V eye=streetOrigin+V{float(option("--x=",-318)),1.8f,float(option("--z=",419))},to=eye+V{60,3,-20};user.eye=eye;user.yaw=1.2f;for(int i=0;i<60;i++){tick();eventCount=0;}
 Camera c=look(eye,to);c.tanHalfY=.62f;double base=0;
 auto measure=[&](const char* name){for(int k=0;k<6;k++){render(c,false,0,0);SwapBuffers(dc);}glFinish();const double t=now();for(int k=0;k<40;k++){render(c,false,0,0);SwapBuffers(dc);}glFinish();const double ms=1000*(now()-t)/40;if(base==0)base=ms;
  logline("COST %-22s %.2f ms, saves %.2f",name,ms,base-ms);test(!glGetError(),name);char p[80];sprintf(p,"bell-cost-%s.tga",name);render(c,false,0,0);capture(p);SwapBuffers(dc);};
 auto from=[&](int level){choose(level);applySync();};
 from(ULTRA);measure("warm");base=0;measure("ultra");
 picks.shadows=Quality::OFF;measure("no-shadows");from(ULTRA);picks.plants=Quality::OFF;measure("no-grass");from(ULTRA);picks.clouds=false;measure("no-clouds");from(ULTRA);picks.mirrors=false;measure("no-reflections");
 from(ULTRA);picks.crease=false;measure("no-corners");from(ULTRA);picks.glow=false;measure("no-glow");from(ULTRA);picks.light=LOW;measure("light-low");from(ULTRA);picks.distance=LOW;measure("distance-low");
 from(HIGH);measure("high");from(MEDIUM);measure("medium");from(LOW);measure("low");picks.shadows=picks.plants=Quality::OFF;picks.clouds=picks.crease=false;measure("least");
 picks.lines=1080;measure("least-1080");picks={};logline("COST done failed=%d",failed);
}
}
