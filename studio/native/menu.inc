namespace Live::Menu {
using namespace Type;
enum Page {NONE,HOME,PAUSE,KIT,HELP,SETTINGS,MAP,CONFIRM,WHEEL,HANGAR,GARAGE,HARBOUR};
enum Action {GO=1,PREV,NEXT,TOGGLE,OPTIONS,GUIDE,EXIT,BACK,RESUME,SANDBOX,ATLAS,SAVE,LOAD,REPLAY,RESET,TITLE,DAY,SUNSET,NIGHT,FULL,HUD,INVERT,SENSE,WEATHER,SLOW,ACCEPT,VISIT,UP,DOWN,DEMO,BOARD1,BOARD2,PILOT1,PILOT2,SANTA,FLYBY,PLAYER1,PLAYER2,TRAFFIC,FORMATION,ORIGIN1,NEAR1,AIR1,ORIGIN2,NEAR2,AIR2,MERGE_T,LAYERS_T,GPUCULL_T,STREAM_T,FIRE_T,CARS_T,SAVE_T,BELL,WINTERBOURNE,FIELD,FUN_CAR_T,START=60,WEAPON=70,CAR=90,FLY=100,MAP_CAR=1000400,MAP_MADE=1000500,MENU_HANGAR=1000600,MENU_GARAGE,MENU_HARBOUR,MENU_AIRPORT,MENU_ALOFT,MENU_HORSE,MENU_FLY=1000610,MENU_SAIL=1000620,MENU_DRIVE=1000700,PICTURE=1000800,PICTURE_CLOUDS=1000830,PICTURE_MIRRORS,PICTURE_CREASE,PICTURE_GLOW,PICTURE_SMOKE,PICTURE_LINES=1000810,PICTURE_SHADOWS,PICTURE_DISTANCE,PICTURE_PLANTS,PICTURE_LIGHT,PICTURE_SYNC,SOUND_LEVEL,BLOOD,ENGINE_LIST};
static int engineList;static const char* pictureNote="";
static_assert(FUN_CAR_T<START);
int page,stack[8],depth,choice=2,start=0,question,offset;
bool titleMode,guestMap06;int launchFor;
static int owner;
static void begun();static void dialMap();static void wheelMap();static void lookForSave();static bool mapAct(int id);
bool localPanel(){return split&&page&&!titleMode&&!replay;}
bool blocks(int seat){return page&&(!localPanel()||seat==owner);}
constexpr U paper=0xfff8e9,pale=0xc7dbeb,fire=0xff6a30,peach=0xff995e,ink=0x0b1925;
static int madePage;static bool anyMade(){for(int i=Cars06::merseyModels;i<Cars06::offered;i++)if(Cars06::known[i])return true;return false;}
static const char* carLabel(int i){return i==Cars06::DoubleDeck?"London bus":Coach::Street::merseyTune(Cars06::merseyFirst+i).name;}
const char* cars[]={"Sports","Black cab","Estate","SUV","Saloon","Coupe","Van","Police","Bus"};
const char* times[]={"DAYLIGHT","SUNSET","NIGHT"};
const char* kinds[]={"SINGLE PROP","TWIN JET","AIRLINER","WIDEBODY","CARGO","FAST JET","SUPERSONIC","DOUBLE DECKER"};
static_assert(sizeof(kinds)/sizeof(*kinds)==Flight::count);
const char* kindOf(int i){return Flight::kind(i,kinds[i]);}
int timeId(){return Render::daylight>.75f?0:Render::daylight>.1f?1:2;}
struct Button {int id,x,y,w,h;};
Button list[90];int count,focus,lastX,lastY;bool keyboard;
float widthUI,heightUI;
// Never read or replace a player's preference from an automated test.
static const char* bellPrefs(bool temp=false){
 if(isTest)return temp?"Bell-prefs-check.cfg.tmp":"Bell-prefs-check.cfg";
 // Maps start with it on. Turning it off in Bell Street leaves maps alone.
 if(mapMode)return temp?"Map-driving.cfg.tmp":"Map-driving.cfg";
 return temp?"Bell-Street.cfg.tmp":"Bell-Street.cfg";
}
static constexpr char funOn[]="funCarMode=1\r\n",funOff[]="funCarMode=0\r\n";
static bool prefsFailed;
static void readBellPrefs(bool force=false){
 static bool read;
 if((read&&!force)||(isTest&&!opt("--bell-car-settings")))return;
 read=true;funCarMode=mapMode;
 H f=openf(bellPrefs());if(!valid(f)){logline("FUN CARS on=%d as standard",int(funCarMode));return;}
 char data[sizeof(funOn)-1];
 funCarMode=GetFileSize(f,nullptr)==sizeof(data)&&get(f,data,sizeof(data))&&!memcmp(data,funOn,sizeof(data));
 closef(f);logline("FUN CARS on=%d as chosen",int(funCarMode));
}
static bool writeBellPrefs(){
 if(isTest&&!opt("--bell-car-settings"))return true;
 const char* tmp=bellPrefs(true);
 H f=openf(tmp,true);if(!valid(f))return false;
 bool ok=put(f,funCarMode?funOn:funOff,sizeof(funOn)-1)&&FlushFileBuffers(f);
 closef(f);
 return ok&&MoveFileExA(tmp,bellPrefs(),1|8);
}
void open(int to,bool nested=false){
 if(to==HOME||to==SETTINGS)readBellPrefs();
 if(nested&&depth<8)stack[depth++]=page;else depth=0;
 if(!page&&!nested&&to!=WHEEL)owner=split&&!hostInput06()&&!pressed[27]&&!pressed['P']&&!pressed['Z']&&!pressed[9]&&!pressed[114]&&!pressed[115]&&!pressed['R'];
 if(to==KIT)launchFor=split?owner:0;
 if(to==MAP||to==NONE||to==HOME)guestMap06=to==MAP&&split&&!titleMode&&owner;
 if(to==HOME){titleMode=true;if(mapMode)lookForSave();}
 if(to==NONE){
  if(titleMode&&!replay&&!Flight::active()&&!Flight::book.start[0].valid)Flight::storeGround(0);
  titleMode=false;
 }
 page=to;count=0;focus=0;keyboard=true;
}
#include "arcade.inc"
void back(){if(depth){page=stack[--depth];focus=count=0;keyboard=true;}else if(page!=HOME)open(NONE);}
void vehicle(int i){
 if(mapMode){constexpr int types[]={14,7,2,4,1,0,5,11,8};merseySelectCar(types[i]);return;}
 streetSelectCar(i);
}
static void keepPicture(){pictureNote=Quality::write()?"":"Could not save the graphics settings.";}
static void nextLevel(int& level,int of=4){level=(level+1)%of;keepPicture();}
void act(int id){
 if(id>=PICTURE&&id<PICTURE+4){Quality::choose(id-PICTURE);keepPicture();return;}
 switch(id){
 case PICTURE_LINES:Quality::nextLines();keepPicture();return;
 case PICTURE_SHADOWS:nextLevel(Quality::picks.shadows,5);return;
 case PICTURE_DISTANCE:nextLevel(Quality::picks.distance);return;
 case PICTURE_PLANTS:nextLevel(Quality::picks.plants,5);return;
 case PICTURE_LIGHT:nextLevel(Quality::picks.light);return;
 case BLOOD:Quality::picks.blood=(Quality::picks.blood+1)%3;keepPicture();return;
 case SOUND_LEVEL:Quality::picks.sound=Quality::picks.sound>=10?0:Quality::picks.sound+1;keepPicture();return;
 case PICTURE_CLOUDS:Quality::picks.clouds=!Quality::picks.clouds;keepPicture();return;
 case PICTURE_MIRRORS:Quality::picks.mirrors=!Quality::picks.mirrors;keepPicture();return;
 case PICTURE_CREASE:Quality::picks.crease=!Quality::picks.crease;keepPicture();return;
 case PICTURE_GLOW:Quality::picks.glow=!Quality::picks.glow;keepPicture();return;
 case PICTURE_SMOKE:nextLevel(Quality::picks.smoke,3);return;
 case PICTURE_SYNC:Quality::picks.sync=!Quality::picks.sync;Quality::applySync();keepPicture();return;
 case ENGINE_LIST:engineList=(engineList+1)%3;return;
 }
 if(mapMode&&mapAct(id))return;
 if(mapMode&&id>=MAP_CAR&&id<MAP_CAR+Cars06::offered){if(localPanel()&&owner)return;streetSelectCar(id-MAP_CAR);open(NONE);return;}
 if(mapMode&&id==MAP_MADE){madePage=!madePage;return;}
 if(mapMode&&(id==GO||id==BELL||id==WINTERBOURNE||id==FIELD)){
  visitStreet();begun();return;
 }
 if(id>=FLY){
  if(!launchFor&&user.mode==2)streetParkCar();
  choice=id-FLY;Flight::startMode=start<4?start:2;
  Flight::launch(launchFor,choice,launchFor&&Flight::active());open(NONE);return;
 }
 if(id>=CAR){if(localPanel()&&owner)return;vehicle(id-CAR);open(NONE);return;}
 if(id>=WEAPON){auto& picked=split&&launchFor?Toy::guestSelected:Toy::selected;picked=id-WEAPON;notice(Toy::names[picked]);open(NONE);return;}
 if(id>=START){start=id-START;focus=0;keyboard=true;return;}
 switch(id){
 case PLAYER1:case PLAYER2:launchFor=id==PLAYER2;if(launchFor&&!split)toggleSplit();return;
 case FORMATION:if(!split)toggleSplit();Flight::launch(1,choice,true);open(NONE);break;
 case TRAFFIC:{int i=Flight::findTraffic();if(i<0)notice("No airborne services    /    R opens reset options");else Flight::followService(launchFor,choice,i);open(NONE);break;}
 case SANTA:Holiday::find();open(NONE);break;
 case FLYBY:Holiday::flyby();open(NONE);break;
 case PREV:case NEXT:choice=Flight::nextOffered(choice,id==PREV?-1:1);break;
 case ORIGIN1:case NEAR1:case AIR1:case ORIGIN2:case NEAR2:case AIR2:
  if(!replay){recover06(id>=ORIGIN2,(id-ORIGIN1)%3);open(NONE);}break;
 case BELL:case WINTERBOURNE:case FIELD:visitStreet(id-BELL);open(NONE);break;
 case GO:visitStreet();begun();break;
 case BOARD1:case BOARD2:joinVehicle(id==BOARD2);open(NONE);break;
 case PILOT1:case PILOT2:{
  int who=id==PILOT2;auto* p=Flight::aboard(who);
  if(!p)p=Flight::aboard(1-who);
  if(!p)p=&Flight::forSeat(who);
  if(p->exists&&!replay){Flight::Bind use(*p);if(Flight::pilot(who)){passengerCar=false;if(!who){watching=false;}}}
  open(NONE);break;
 }
 case RESUME:open(NONE);break;
 case TITLE:open(HOME);break;
 case EXIT:case RESET:question=id;open(CONFIRM,true);break;
 case ACCEPT:
  if(question==EXIT){requestQuit();break;}
  numEdits=0;replay=false;clearWorld();visitStreet();open(NONE);notice(mapMode?"Good as new":"Bell Street restored");break;
 case OPTIONS:open(SETTINGS,true);break;
 case GUIDE:open(HELP,true);break;
 case BACK:back();break;
 case TOGGLE:joinSplit06();if(split&&!titleMode&&(Flight::active()||Marine::active()||user.mode!=0))startCompanion06();break;
 case SANDBOX:if(!replay)open(KIT,true);break;
 case ATLAS:if(!replay)open(MAP,true);break;
 case SAVE:save();open(NONE);break;
 case LOAD:replayStart(true,true);open(NONE);break;
 case REPLAY:replayStart(false,false);open(NONE);break;
 case DAY:case SUNSET:case NIGHT:if(mapMode)Render::DayClock::jump(id==DAY?0:id==SUNSET?1:2);else Render::daylight=id==DAY?1.f:id==SUNSET?.32f:0.f;break;
 case FULL:toggleFull();break;
 case WEATHER:Render::weather=(Render::weather+1)%4;break;
 case SENSE:sensitivity=sensitivity>=2?.5f:sensitivity+.25f;break;
 case HUD:hud=!hud;break;
 case FUN_CAR_T:funCarMode=!funCarMode;prefsFailed=!writeBellPrefs();break;
 case MERGE_T:Merge06::enabled=!Merge06::enabled;notice(Merge06::enabled?"Greedy merge on":"Greedy merge off");break;
 case LAYERS_T:Layers06::enabled=!Layers06::enabled;notice(Layers06::enabled?"Building layers on":"Building layers off");break;
 case GPUCULL_T:GpuCull06::enabled=!GpuCull06::enabled;notice(GpuCull06::enabled?"GPU culling on":"GPU culling off");break;
 case STREAM_T:Stream06::enabled=!Stream06::enabled;notice(Stream06::enabled?"Tile streaming on":"Tile streaming off");break;
 case FIRE_T:Fire06::enabled=!Fire06::enabled;notice(Fire06::enabled?"Fire spread on":"Fire spread off");break;
 case CARS_T:Cars06::enabled=!Cars06::enabled;notice(Cars06::enabled?"Teardown cars on":"Teardown cars off");break;
 case SAVE_T:Save06::enabled=!Save06::enabled;notice(Save06::enabled?"Save checks on":"Save checks off");break;
 case INVERT:invertLook=!invertLook;break;
 case SLOW:slow=!slow;break;
 }
}
bool under(Button b){
 float x=wheelX(),y=wheelY();
 return x>=b.x&&x<b.x+b.w&&y>=b.y&&y<b.y+b.h;
}
bool hostInput06(){
 if(localPanel())return owner==0;
 if(page==WHEEL)return wheelOwner==0;
 if(!page){
  // A partner jumping, changing view or using a tool cannot swallow an
  // explicit request to open the other seat's menu.
  auto wants=[](Pad p,Pad old){
   int edge=p.buttons&~old.buttons;
   return (edge&16)||((p.buttons&32)?(edge&(8|512)):(edge&(mapMode?1|256:1|4|512)));
  };
  if(wants(host06,hostPrior06))return true;
  if(wants(pad,prior))return false;
 }
 return !!(host06.buttons&~hostPrior06.buttons)||(!pad.buttons&&(ab(axisPad(host06.lx))+ab(axisPad(host06.ly))>.48f));
}
void wheelFor06(int who){chooseWheel(who);}
bool handle(){
 if(joinBySpare06&&!split&&!replay&&page){act(TOGGLE);if(page==HOME)act(GO);else if(page==PAUSE)open(NONE);return true;}
 if(page==WHEEL){if(mapMode)dialMap();else dial();return true;}
 if(!page&&pressed['R']){question=RESET;open(CONFIRM);return true;}
 if(!page&&!replay&&!keys[17]){
  int who=split&&!hostInput06();
  if(pressed[116]||((!Flight::active()&&(user.mode==1||Marine::active()&&Marine::fleet.seat.walk.deck)||Flight::forSeat(0).walkers[0].inside)&&pressed['Q']&&!Swim::current(0,user))){chooseWheel(0);return true;}
  if(split&&pressed[117]){chooseWheel(1);return true;}
  auto a=Flight::aboard(who);
  bool free=!a&&(who?guest:user).mode==0&&!(!who&&Marine::active()&&Marine::fleet.seat.walk.deck);
  if(canKit06(who)&&!(pad.buttons&32)&&(mapMode?!free&&tap(256):tap(4)||(!free&&tap(512)))){
   chooseWheel(who);return true;
  }
  if((pad.buttons&32)&&tap(8)){open(PAUSE);return true;}
  if(canKit06(who)&&!a&&!(mapMode&&Lifts::waiting(who))&&(!(pad.buttons&32)&&(tap(1)||(!split&&!mapMode&&tap(2)))||((pad.buttons&32)&&tap(512)))){open(MAP);guestMap06=who;return true;}
 }
 bool esc=pressed[27]||tap(8192);
 if(!page){
  if(pressed[27]||pressed['P']||tap(16)||(split&&pressed[115]))open(PAUSE);
  else if(pressed[9])open(HELP);
  else if((pressed['Z']||pressed[114])&&!replay)open(KIT);
  else if(pressed[77]&&!split&&!replay)open(MAP);
  return page!=NONE;
 }
 if(esc||(page!=HOME&&tap(16))||(page==PAUSE&&pressed['P'])||(page==HELP&&pressed[9])||(page==KIT&&pressed['Z'])){back();return true;}
 if(pressed[113])act(TOGGLE);
 if(page==HOME){
  if(tap(16)){act(GO);return true;}
  if(tap(256)||pressed['Q'])act(PREV);if(tap(512)||pressed['E'])act(NEXT);
  if(tap(16384)||pressed[9]){act(GUIDE);return true;}
  if(tap(32768)){act(OPTIONS);return true;}
 }
 if(!count)return true;
 if(focus>=count)focus=0;
 if((mouseX!=lastX||mouseY!=lastY)&&(!localPanel()||owner==int(mouseX>=W/2))){keyboard=false;lastX=mouseX;lastY=mouseY;}
 if(hitClick){for(int i=0;i<count;i++)if(under(list[i])){act(list[i].id);return true;}}
 int dx=(pressed[39]||tap(8))-(pressed[37]||tap(4)),dy=(pressed[40]||tap(2))-(pressed[38]||tap(1));
 static int nav;static double repeat;
 float ax=axisPad(pad.lx),ay=axisPad(pad.ly),threshold=nav?.34f:.54f;
 int next=ab(ax)>ab(ay)?(ab(ax)>threshold?(ax>0?1:-1):0):(ab(ay)>threshold?(ay>0?-2:2):0);
 if(next&&(!nav||nav!=next||now()>=repeat)&&!dx&&!dy){
  repeat=now()+(nav==next?.155:.38);
  if(ab(float(next))==1)dx=next;else dy=next/2;
 }
 nav=next;
 if(dx||dy){
  keyboard=true;Button a=list[focus];float best=1e9;int next=-1;
  for(int i=0;i<count;i++){auto b=list[i];float x=b.x-a.x+(b.w-a.w)*.5f,y=b.y-a.y+(b.h-a.h)*.5f;
   float along=x*dx+y*dy,cross=ab(y*dx-x*dy);if(along<1)continue;
   float cost=along+(page==PAUSE&&dy?.80f:2.f)*cross;if(cost<best){best=cost;next=i;}}
  focus=next>=0?next:(focus+(dx+dy<0?count-1:1))%count;
 }
 if(pressed[13]||tap(4096))act(list[focus].id);
 return true;
}
static bool paintingMenu;
void project(){
 paint2d();int viewport=W;float minimum=1600;
 if(localPanel()&&paintingMenu){
  viewport=W/2;
  minimum=page==WHEEL?778:page==HELP?1044:page==PAUSE||page==SETTINGS?1008:862;
  glViewport(owner*viewport,0,viewport,Ht);glEnable(0xc11);glScissor(owner*viewport,0,viewport,Ht);
 }
 widthUI=mx(minimum,900.f*viewport/Ht);heightUI=widthUI*Ht/viewport;
 glMatrixMode(0x1701);glLoadIdentity();glOrtho(0,widthUI,heightUI,0,-1,1);glMatrixMode(0x1700);
}
void button(int id,int x,int y,int w,int h,const char*label,bool active=false,bool primary=false,float size=20){
 Button b={id,x,y,w,h};list[count]=b;bool hi=keyboard?focus==count:under(b);++count;
 U fg=primary?ink:active?peach:paper;
 if(hi&&!primary){quad(x-2,y-2,w+4,h+4,peach);fg=paper;}
 quad(x,y,w,h,primary?(hi?0xff874c:fire):hi?0x243f52:active?0x3b3436:0x192f40,primary||hi?1:.95f);
 if(active&&!primary)quad(x,y+h-3,w,3,fire);
 text(x+w*.5f,y+h*.5f+size*.33f,label,size,fg,primary?COND:BODY,1,w-16);
}
void mark(int x,int y){
 quad(x,y,64,64,ink);
 auto band=[&](U col,int l,int t,int r,int b,int pad){
  color(col);glBegin(7);glVertex2f(x+l,y+t);glVertex2f(x+r,y+t);glVertex2f(x+r-pad,y+b);glVertex2f(x+l+pad,y+b);glEnd();};
 band(fire,5,20,59,29,10);band(fire,18,32,46,40,9);band(fire,29,43,35,47,3);
 color(paper);glBegin(4);for(int s=-1;s<=1;s+=2){glVertex2f(x+32,y+12);glVertex2f(x+32+8*s,y+37);glVertex2f(x+32,y+33);}glEnd();
}
void shade(int x,int w,float a,float b){
 glBegin(7);color(0x04111c,a);glVertex2f(x,0);glVertex2f(x,heightUI);
 color(0x04111c,b);glVertex2f(x+w,heightUI);glVertex2f(x+w,0);glEnd();
}
#include "map_menu.inc"
void home(){
 if(mapMode){homeMap();return;}
 // Studio's own test world: straight in, with none of the game's choices.
 int w=int(widthUI),y=int(heightUI-900)/2,x=94;backdrop();
 heading(x,y+82,"BREAKWATER STUDIO","TEST DRIVE",96);
 line(GO,x,y+262,470,60,"Bell Street");line(OPTIONS,x,y+328,470,60,"Settings");line(GUIDE,x,y+394,470,60,"Controls");line(EXIT,x,y+460,470,60,"Exit");
 skyPicker(w-72,y+812);hintBar(x,y+863,"Cross / A / Enter    Select");
}
void panel(){
 int w=page==HELP?1020:page==PAUSE||page==SETTINGS?972:page==KIT||page==MAP?828:568;
 bool pair=split&&!replay,pilots=pair&&(Flight::plane.exists||Flight::second.exists);
 int h=page==SETTINGS?(mapMode?856:812):page==PAUSE?(pilots?806:pair?746:676):760;
 int x=int(widthUI-w)/2,y=int(heightUI-h)/2;
 quad(0,0,int(widthUI)+1,int(heightUI)+1,0x03101e,.61f);
 quad(x,y,w,h,0x0b1c29,.987f);quad(x,y,66,5,fire);x+=42;y+=34;w-=84;
 bool session=page==PAUSE||page==SETTINGS;
 const char* heading=mapMode?worldName:"BREAKWATER    /    STUDIO";
 text(x,y+(session?16:24),heading,16,peach,MONO);
  text(x+w,y+(session?16:24),localPanel()?(owner?"P2    Stick / D-pad   Move    Cross / A   Select    Circle / B   Back":"P1    Stick / D-pad   Move    Cross / A   Select    Circle / B   Back"):"Stick / D-pad   Move    Cross / A   Select    Circle / B   Back",16,paper,BODY,2,w-240);
 const char* title[]={"","",localPanel()?"MENU":"PAUSED","SANDBOX","CONTROLS","SETTINGS","TRAVEL","CONFIRM",""};
 text(x,y+(session?85:99),page==MAP&&mapMode?"VEHICLES":title[page],session?63:69,paper,HEAD);
 int half=w/2-5;
 if(page==PAUSE){
  // The full-width resume button keeps Down, Right on P1's teleport.
  button(RESUME,x,y+113,w,56,"RESUME",false,true,27);
  text(x+w-19,y+147,"Esc",17,ink,MONO,2);
  button(FULL,x+w-226,y+35,226,49,"");
  text(x+w-208,y+66,fullScreen?"Windowed":"Fullscreen",21,paper);
  text(x+w-17,y+66,"F11",17,pale,MONO,2);
  text(x,y+208,replay?"REPLAY":"RESPAWN",18,peach,MONO);
  if(!replay){
   text(x+w,y+208,"Respawning keeps all map damage.",19,pale,BODY,2);
   for(int i=0;i<(pair?2:1);i++){
    int cy=y+224+i*56;
    text(x,cy+31,i?"P2":"P1",20,paper,MONO);
    if(pair){
     button(ORIGIN1+3*i,x+48,cy,176,48,"Original start");
     button(NEAR1+3*i,x+234,cy,186,48,"Nearby on foot");
     button(AIR1+3*i,x+430,cy,207,48,"Aircraft approach");
     bool cabin=Flight::aboard(1-i)!=nullptr;
     const char* where=i&&Marine::active()?"Join P1 on ship":!i&&ShipGuest::active()?"Join P2 on ship":i?(cabin?"Join P1 in cabin":"Join P1"):(cabin?"Join P2 in cabin":"Join P2");
     button(BOARD1+i,x+647,cy,w-647,48,where);
    }else{
     button(ORIGIN1,x+48,cy,270,48,"Original start");
     button(NEAR1,x+328,cy,270,48,"Nearby on foot");
     button(AIR1,x+608,cy,w-608,48,"Aircraft approach");
    }
   }
  }else text(x,y+253,"Respawn, sandbox and travel are available after the replay.",21,pale);
  int top=y+(pair?382:326),pitch=60,col=(w+12)/3;
  text(x,top-16,"SESSION",18,peach,MONO);
  text(x+w,top-16,"Keyboard shortcuts",18,pale,BODY,2);
  const int ids[]={SANDBOX,ATLAS,TOGGLE,SAVE,LOAD,REPLAY,SLOW,GUIDE,OPTIONS,TITLE,EXIT,RESET};
  const char* names[]={"Sandbox",mapMode?"Vehicles":"Travel",split?"Leave split screen":"Start split screen",
   "Save game","Load game","Replay",slow?"Slow motion on":"Slow motion","Controls","Settings",
   "Main menu","Exit game","Reset map..."};
  const char* keys[]={"Z",split?"":"M","F2","Ctrl+F5","F9","Ctrl+F6","B","Tab","","","","R"};
  for(int i=0;i<12;i++){
   int left=x+i%3*col,cy=top+i/3*pitch;
   button(ids[i],left,cy,col-12,50,"",i==6&&slow);
   U fg=i==11?peach:replay&&i<2?pale:paper;
   text(left+17,cy+32,names[i],21,fg,BODY,0,col-47-width(keys[i],17,MONO));
   text(left+col-29,cy+31,keys[i],17,pale,MONO,2);
  }
  quad(x,top+252,w,1,0x314858);
  if(pair){
   text(x,top+285,"D-pad Down    Join the other player on foot, aboard a ship or in a cabin.",20,pale);
   if(pilots){
    button(PILOT1,x,top+304,half,46,"P1   /   Take controls");
    button(PILOT2,x+half+10,top+304,half,46,"P2   /   Take controls");
   }
  }else text(x,top+285,replay?"Esc resumes the replay.":"On a controller, press Circle or B during play to return to your start or approach.",20,pale,BODY,0,w);
 }else if(page==KIT&&mapMode)kitMap(x,y,w);
 else if(page==HELP&&mapMode)helpMap(x,y,w);
 else if(page==KIT){
  text(x,y+147,split&&launchFor?"01   /   P2 ARCADE TOOLS     +     F6   QUICK WHEEL":"01   /   P1 ARCADE TOOLS     +     F5   QUICK WHEEL",16,peach,MONO);
  for(int i=0;i<toolCount;i++)button(WEAPON+i,x+125*(i%6),y+162+47*(i/6),117,40,Toy::names[i],(split&&launchFor?Toy::guestSelected:Toy::selected)==i);
  button(SANTA,x+450,y+54,142,40,watching?"Free view":"Find Santa");
  button(FLYBY,x+600,y+54,142,40,Sleigh::live.crashed?"Sky patrol":"Santa fly-by");
  text(x,y+330,localPanel()&&owner?"02   /   ROAD VEHICLES":"02   /   PLACE VEHICLE",16,peach,MONO);
  if(localPanel()&&owner)text(x,y+389,"P1 drives. Press D-pad Down to join as passenger.",22,paper);
  else if(mapMode){
   constexpr int most[]={14,7,2,4,0,5,11,8};
   for(int i=0;i<8;i++)button(MAP_CAR+most[i],x+i%4*186,y+346+i/4*48,178,41,carLabel(most[i]),motorChoice==Road::choices+most[i]);
  }else for(int i=0;i<9;i++){
   if(i==4)continue;
   int cell=i-(i>4),columns=4,width=186;
   button(CAR+i,x+cell%columns*width,y+346+cell/columns*48,width-8,41,i==3?"Pickup":i==5?"Hatchback":cars[i],motorChoice==i);
  }
  text(x,y+474,"03   /   FLY    +    CHOOSE PLAYER FOR KIT OR AIRCRAFT",16,peach,MONO);
  for(int i=0;i<Flight::count;i++)button(FLY+i,x+i%4*188,y+489+50*(i/4),179,43,Flight::name(i),choice==i);
  button(ATLAS,x+560,y+591,179,43,mapMode?"All vehicles":"Travel");
  button(PLAYER1,x,y+591,125,43,"Pilot 1",launchFor==0);
  button(PLAYER2,x+131,y+591,125,43,"Pilot 2",launchFor==1);
  button(TRAFFIC,x+262,y+591,140,43,"Find traffic");
  button(FORMATION,x+408,y+591,144,43,"P2 alongside");
  text(x,y+688,"R1 / RB   Wheel      Triangle / Y   Damage",15,pale,MONO);
 }else if(page==MAP&&mapMode){
  text(x,y+150,"01   /   GET INTO A VEHICLE",16,peach,MONO);
  bool mine=madePage&&anyMade();int cell=0;
  for(int i=mine?Cars06::merseyModels:0;i<(mine?Cars06::offered:Cars06::merseyModels);i++)if(Cars06::known[i]){
   const int at=cell++,tall=mine?39:55;button(MAP_CAR+i,x+(at%4)*188,y+173+at/4*tall,180,tall-7,carLabel(i),motorChoice==Road::choices+i,false,19);
  }
  button(BELL,x,y+584,242,46,"Back to the start");
  if(anyMade())button(MAP_MADE,x+251,y+584,242,46,mine?"Standard vehicles":"Your own vehicles");
 }else if(page==MAP){
  button(BELL,x,y+173,242,52,"Bell Street",true);button(WINTERBOURNE,x+251,y+173,242,52,"Winterbourne Road");button(FIELD,x+502,y+173,242,52,"Airfield");
 }else if(page==SETTINGS){
  if(prefsFailed)text(x+w,y+80,"Could not save Fun Car Mode.",20,peach,BODY,2);
  const int column=(w-28)/2,engine=x+w-column;
  auto state=[](int right,int mid,bool on){
   text(right-47,mid+6,on?"ON":"OFF",17,on?peach:pale,MONO,2);
   quad(right-36,mid-8,36,16,on?fire:0x496272);
   quad(right-(on?15:33),mid-5,12,10,on?ink:paper);
  };
  auto row=[&](int id,int left,int top,const char* label,const char* value,bool on=false){
   button(id,left,top,column,46,"");
   text(left+17,top+30,label,21,paper);
   if(value)text(left+column-17,top+30,value,20,pale,BODY,2);
   else state(left+column-17,top+23,on);
  };
  button(FUN_CAR_T,x,y+113,w,76,"");
  text(x+18,y+144,"Fun Car Mode",24,paper);
  text(x+18,y+171,"Your car crumples like any other but keeps going: drive it through walls.",19,pale,BODY,0,w-152);
  state(x+w-18,y+151,funCarMode);
  char heading[40]="TIME & WEATHER";
  if(mapMode)sprintf(heading,"TIME & WEATHER   %02d:%02d",Render::DayClock::hour(),Render::DayClock::ticks/150%60);
  text(x,y+228,heading,18,peach,MONO);
  int third=(column-16)/3;
  for(int i=0;i<3;i++)button(DAY+i,x+i*(third+8),y+244,third,46,times[i],timeId()==i,false,18);
  const char* sky[]={"Bright spells","Low cloud","River drizzle","After rain"};
  row(WEATHER,x,y+298,"Weather",sky[Render::weather]);
  if(mapMode&&!engineList){char loud[16];sprintf(loud,Quality::picks.sound?"%d of 10":"Off",Quality::picks.sound);row(SOUND_LEVEL,engine,y+622,"Sound volume",loud);}
  text(x,y+383,"DISPLAY & CONTROLS",18,peach,MONO);
  row(FULL,x,y+398,"Display",fullScreen?"Fullscreen":"Windowed");
  row(HUD,x,y+452,"HUD",nullptr,hud);
  row(INVERT,x,y+506,"Invert mouse Y",nullptr,invertLook);
  row(TOGGLE,x,y+560,"Split screen",nullptr,split);
  char s[32];sprintf(s,"%.2fx",sensitivity);
  row(SENSE,x,y+614,"Look sensitivity",s);
  if(mapMode){static const char* const gore[]={"Off","Some","Full"};row(BLOOD,x,y+668,"Gore",gore[Quality::picks.blood]);}
  text(engine,y+228,engineList==2?"ENGINE":engineList?"MORE GRAPHICS":"GRAPHICS",18,peach,MONO);
  button(ENGINE_LIST,engine+column-190,y+206,190,30,engineList==2?"Back to graphics":engineList?"Show engine":"More graphics",false,false,17);
  if(!engineList){
   const auto& chosenPicks=Quality::picks;const int four=(column-24)/4,chosen=Quality::preset();
   for(int i=0;i<4;i++)button(PICTURE+i,engine+i*(four+8),y+244,four,46,Quality::names[i],chosen==i,false,20);
   char size[48];const int high=Quality::lines(),wide=int(float(W)*high/Ht+.5f);
   sprintf(size,chosenPicks.lines&&high!=Ht?"%d x %d":"%d x %d (screen)",wide,high);
   row(PICTURE_LINES,engine,y+298,"Resolution",size);
   row(PICTURE_SHADOWS,engine,y+352,"Shadows",Quality::names[chosenPicks.shadows]);
   row(PICTURE_DISTANCE,engine,y+406,"Detail in the distance",Quality::names[chosenPicks.distance]);
   row(PICTURE_PLANTS,engine,y+460,"Grass",Quality::names[chosenPicks.plants]);
   row(PICTURE_LIGHT,engine,y+514,"Light and shade",Quality::names[chosenPicks.light]);
   row(PICTURE_SYNC,engine,y+568,"Match the screen's refresh rate",nullptr,chosenPicks.sync);
   if(!mapMode||*pictureNote)text(engine,y+(mapMode?704:650),*pictureNote?pictureNote:"Low and a smaller resolution run fastest.",16,*pictureNote?peach:pale);
  }else if(engineList==1){
   const auto& p=Quality::picks;const char* much[]={"Least","Half","Full"};
   row(PICTURE_CLOUDS,engine,y+244,"Clouds",nullptr,p.clouds);
   row(PICTURE_MIRRORS,engine,y+298,"Reflections",nullptr,p.mirrors);
   row(PICTURE_CREASE,engine,y+352,"Shading in corners",nullptr,p.crease);
   row(PICTURE_GLOW,engine,y+406,"Glow and sun rays",nullptr,p.glow);
   row(PICTURE_SMOKE,engine,y+460,"Smoke and dust",much[p.smoke]);
   text(engine,y+540,"Turn these off for more speed. The biggest gains:",17,pale);
   text(engine,y+566,"less detail in the distance, no shadows, fewer lines.",17,pale);
  }else{
  const int ids[]={MERGE_T,LAYERS_T,GPUCULL_T,STREAM_T,FIRE_T,CARS_T,SAVE_T};
  const char* labels[]={"Merge adjacent surfaces","Building layers","GPU culling","Tile streaming",
                        "Fire spread","Vehicle damage and handling","Save checks"};
  const bool on[]={Merge06::enabled,Layers06::enabled,GpuCull06::enabled,Stream06::enabled,
                   Fire06::enabled,Cars06::enabled,Save06::enabled};
  for(int i=0;i<7;i++)row(ids[i],engine,y+244+i*53,labels[i],nullptr,on[i]);
  }
  quad(x,y+(mapMode?730:686),w,1,0x314858);
  text(x,y+(mapMode?777:733),"D-pad or stick    Move    /    Cross or A    Select",19,pale);
 }else if(page==HELP){
  const char* lines[]={
   "WASD    Move or drive      Shift    Faster","Right drag or arrows    Look around","F    Walk / fly      Q / E    Down / up      E    Doors","V    Enter or exit car      Space    Jump / brake","G    Bus, boat, train or lift      PgUp / Dn    Floor","Swim    L2 / LT / Q   Dive    Cross / A / E   Rise","F5 / F6   Wheels     Z    Sandbox     M    Map","Click or X    Use tool      Wheel    Size","T    Collapse building      B    Slow motion","Ctrl F5   Save     F9   Load     Ctrl F6   Replay","P / Esc    Pause      F11    Fullscreen",
   "W / S    Throttle      B    Engine","PgUp / PgDn   Climb / dive    A / D   Bank","Q / E    Steer      Space    Brake","G    Gear      C    Cockpit      F    Leave","V   Cabin    Click   Use kit    Space   Jump","P2 Start   Split    D-pad Down   Teleport","IJKL    Move      Arrows    Look around","M    Walk / fly      U / O    Up / down","P2    M   Pilot / walk     N   Use kit     O   Exit","Pad    Triangle   Walk / pilot     R3   Gear","Square   Camera     Cross   Jump / brake"};
  for(int i=0;i<22;i++){
   int col=x+(i/11)*480;if(i%11==0)text(col,y+151,i?"02   /   FLIGHT & SPLIT SCREEN":"01   /   EXPLORE & PLAY",16,peach,MONO);
   text(col,y+195+i%11*40,lines[i],20,paper,BODY,0,443);
  }
  text(x,y+638,"Circle   Restart approach / start      Select   Next landmark",20,peach,BODY,0,w-180);
  text(x,y+673,"R1 / RB   Wheel     Triangle / Y   Damage     R2 / RT   Use",19,paper,BODY,0,w-180);
 }else if(page==CONFIRM){
  text(x,y+197,question==EXIT?"Exit Breakwater?":mapMode?"Put the whole town back together?":"Restore the original city?",32,paper,COND);
  text(x,y+246,"Unsaved changes will be lost.",22,pale);
  button(BACK,x,y+325,w,65,"Cancel");button(ACCEPT,x,y+404,w,65,question==EXIT?"EXIT GAME":mapMode?"RESET TOWN":"RESET CITY",false,true,26);
 }
 if(page!=PAUSE&&page!=CONFIRM)button(BACK,x+w-169,y+(page==SETTINGS?(mapMode?746:702):643),169,48,"Circle / B   Back");
}
void paint(){
 paintingMenu=true;project();count=0;
 if(page==HOME)home();else if(page==HANGAR)hangarMap();else if(page==GARAGE)garageMap();else if(page==HARBOUR)harbourMap();else if(page==WHEEL){if(mapMode)wheelMap();else wheelPaint();}else panel();
 paintingMenu=false;glDisable(0xbe2);glDisable(0xc11);glViewport(0,0,W,Ht);
}
// Keep both lines in the existing 53-unit strip. Each seat reads its
// own ship, including when the other player has already disembarked.
static bool vesselReadout(int j,int deck,int x,int y,char* title){
 namespace Hull=Actors::Hull;
 const auto& b=Marine::fleet.boats[j];const auto& d=b.damage;
 int v=Marine::vessel(j),t=Marine::type(j);
 const char* name=v==Marine::Kit::first+3?"SS Meridian":Marine::names[t];
 const char* state=Hull::power(d,t)<.04f?"Engine out":Marine::deckName(v,deck);
 sprintf(title,"%s    %.1f kn    %d%% flooded    %s",name,b.m.speed*1.94384f,int(.5f+100*Hull::flood(d,t)),state);
 return false;
 float percent=100.f*Hull::flood(d,U(t));
 char amount[24];
 if(percent>0&&percent<.1f)sprintf(amount,"<0.1");
 else if(percent>0&&percent<10)sprintf(amount,"%.1f",percent);
 else sprintf(amount,"%d",int(percent+.5f));
 sprintf(title,"%s    %.1f kn    %s%% flooded    %s",name,b.m.speed*1.94384f,amount,state);
 if(!d.count)return false;
 int wet=0;
 for(float water:d.water)if(water>0)++wet;
 float mass=Hull::aboard(d,v,b.cabins),angle=ab(d.list)*57.29578f;
 char weight[24],heel[36],detail[128];
 if(mass>0&&mass<.1f)sprintf(weight,"<0.1 t");
 else if(mass<10)sprintf(weight,"%.1f t",mass);
 else sprintf(weight,"%d t",int(mass+.5f));
 if(Hull::parted(d))sprintf(heel,"Hull split");
 else if(angle<.05f)sprintf(heel,"Level");
 else sprintf(heel,"%s %.1f deg",d.list>0?"Starboard":"Port",angle);
 int reserve=int(.5f+100*Hull::reserve(d,U(t)));
 sprintf(detail,"%d/%d holds wet   %s   %s   Reserve %d%%",wet,Hull::bays(t),weight,heel,reserve);
 text(x,y,detail,16,reserve<25?peach:pale,MONO,0,511);
 return true;
}
// What the buttons do just now, for whichever of the two is in player 1's hands.
static const char* hint(int kind){
 static constexpr const char* pads[]={"","L1  Weapons    R2  Use    Triangle  Pilot's seat","Triangle  Cabin    R3  View    Square  Gear    Hold Circle  Jump out","Cross  Cannon    Triangle  Missile    R3  View    Square  Gear","R2 / L2  Throttle    Stick  Steer    R3  View    Triangle  Walk about","Triangle  Take the wheel    L1  Weapons    Cross  Jump","Square  Go to the wheel    Triangle  Step ashore    Cross  Jump"};
 static constexpr const char* board[]={"","Q  Weapons    Click  Use    V  Pilot's seat","V / F  Cabin    C  View    G  Gear","Click  Cannon    X  Missile    C  View    G  Gear    F  Cabin","W S  Throttle    A D  Steer    C  View    F  Walk about","F  Take the wheel    Q  Weapons    Space  Jump","C  Go to the wheel    V  Step ashore    Space  Jump"};
 return hasController07[0]?pads[kind]:board[kind];
}
static void optics(){
 const int w=int(widthUI),h=int(heightUI);
 auto draw=[&](int who){
  const int left=who?w/2:0,right=split&&!who?w/2:w,x=(left+right)/2,y=h/2,tool=Arsenal::held(who);
  if(mapMode&&!Flight::aboard(who)&&WeaponSettings::scope(who,tool)&&!Arsenal::guiding(who)){
   const float radius=.385f*mn(h,right-left);
   auto ring=[&](float inner,float outer,U shade,float alpha,bool cover=false){
    color(shade,alpha);glBegin(5);
    for(int k=0;k<=128;k++){
     float angle=k*.049087385f,dx=cosf(angle),dy=sinf(angle);
     float reach=cover?mn((right-left)*.5f/mx(.0001f,ab(dx)),h*.5f/mx(.0001f,ab(dy))):outer;
     glVertex2f(x+dx*inner,y+dy*inner);glVertex2f(x+dx*reach,y+dy*reach);
    }glEnd();
   };
   for(int i=-1;i<=1;i+=2)for(int j=-1;j<=1;j+=2)
    quad(i<0?left:right-int(radius*.4f),j<0?0:h-int(radius*.4f),int(radius*.4f),int(radius*.4f),0x05080c);
   ring(radius,0,0x05080c,1,true);ring(radius-3,radius,0x3a464c,1);
   ring(radius-12,radius-3,0x122028,.25f);
   const U mark=tool==Arsenal::Guided?0x72ffbd:0xff7840;
   int r=int(radius*.73f);
   for(int j=-1;j<=1;j+=2){
    quad(x+(j<0?-r:12),y-1,r-12,2,ink,.94f);
    quad(x-1,y+(j<0?-r:12),2,r-12,ink,.94f);
    for(int k=1;k<6;k++){int d=j*r*k/6;quad(x+d,y-4,1,9,ink);quad(x-4,y+d,9,1,ink);}
   }
   ring(7,9,mark,.95f);quad(x-1,y-1,3,3,mark);return;
  }
 };
 draw(0);if(split)draw(1);
}
void hudPaint(float fps){
 project();if(!hud){optics();glDisable(0xbe2);return;}
 if(localPanel()){glEnable(0xc11);glScissor((1-owner)*(W/2),0,W/2,Ht);}
 int w=int(widthUI),h=int(heightUI);char line[200];
 quad(26,26,334,74,ink,.85f);quad(26,26,4,74,fire);
 text(45,59,"BREAKWATER",31,paper,HEAD);
 text(343,57,mapMode?worldName:merseyMode?"AT SEA":"BELL ST",16,peach,MONO,2,130);
 const char* mode=replay?(score?"RESTORING":"REPLAY"):slow?"SLOW":Flight::active()?"AIR":Marine::active()?(Marine::fleet.seat.walk.deck?"DECK":"HELM"):Swim::current(0,user)?"SWIM":user.mode==2?"DRIVE":user.mode==1?"WALK":"FLY";
 if(fps>0)sprintf(line,"%s    %d FPS    %d moving",mode,int(fps+.5f),Phys::moving);
 else sprintf(line,"%s    %d moving",mode,Phys::moving);
 text(45,85,line,16,pale,MONO,0,296);
 int m=split?w/4:w/2,n=h/2;
 if(split){quad(w/2-1,0,2,h,ink);quad(w/2+22,26,284,38,ink,.85f);text(w/2+38,51,mapMode?(ShipGuest::active()?(ShipGuest::driving(-1)?"P2   R2 / L2  Drive   Triangle  Walk":"P2   Triangle  Wheel   L1  Weapons"):Flight::forSeat(1).pilot==2?"P2   Triangle  Cabin   R3  View":Flight::forSeat(1).walkers[1].inside?"P2   L1  Weapons   Triangle  Pilot":"P2   L1  Weapons   Down  Join P1"):ShipGuest::active()?(ShipGuest::driving(-1)?"P2   RT / LT   Drive    Y   Walk":"P2   Down Join   Y Helm   A Jump   RB Kit"):Flight::forSeat(1).pilot==2?"P2   Triangle  Cabin    Square  View":Flight::forSeat(1).walkers[1].inside?"P2   R1  Kit   R2  Use   Cross  Jump":"P2   R1  Kit   Square  View   Down  Join",16,pale,MONO,0,256);}
 if(split&&Flight::aboard(1)){
  auto& b=Flight::forSeat(1);
  sprintf(line,"%s    %d km/h    %d m    %d%%    %s",Flight::name(b.model),int(len(b.v)*3.6f),int(b.p.y),int(b.throttle*100),b.crashed?"DAMAGED":b.assist?"AUTO":b.gear>.5f?"GEAR DOWN":"GEAR UP");
  quad(w/2+22,h-80,548,53,ink,.9f);quad(w/2+22,h-80,4,53,0x08c9da);
  text(w/2+41,h-47,line,19,paper,BODY,0,511);
 }
 bool guestShip=split&&ShipGuest::active();
 if(guestShip){
  int x=w/2+22;
  quad(x,h-80,548,53,ink,.9f);quad(x,h-80,4,53,0x08c9da);
  bool details=vesselReadout(ShipGuest::slot(),ShipGuest::rider.walk.deck,x+19,h-36,line);
  text(x+19,h-(details?58:47),line,19,paper,BODY,0,511);
 }
 auto crosshair=[&](int who,int x,int y){
  auto* a=Flight::aboard(who);
  if(a&&!a->walkers[who].inside)return;
  if(a&&third06[who]){
   Camera c=Flight::view(who);V target;
   if(Flight::cabinKitTarget06(*a,who,target)){
    V d=target-c.eye;float z=dot(c.dir,d);
    if(z>.05f){float scale=h*.5f/(z*c.tanHalfY);x+=int(scale*dot(c.right,d));y-=int(scale*dot(c.up,d));}
   }
  }
  int left=who?w/2:0,right=split&&!who?w/2:w;
  if(x<left+12||x>right-12||y<12||y>h-12)return;
  int tool=Arsenal::held(who);
  if(mapMode&&aim06[who]>.83f&&WeaponSettings::find(tool)&&!Arsenal::guiding(who))return;
  for(int j=-1;j<=1;j+=2){
   quad(x+j*8-4,y-2,9,4,ink,.6f);quad(x-2,y+j*8-4,4,9,ink,.6f);
   quad(x+j*8-3,y-1,7,2,paper,.97f);quad(x-1,y+j*8-3,2,7,paper,.97f);
  }
  quad(x-1,y-1,3,3,who||a?paper:focusOwner?fire:paper);
 };
 crosshair(0,m,n);if(split)crosshair(1,w*3/4,n);
 // Where the fighter's nose is pointing, and a box round what it can lock on to.
 auto gunsight=[&](int who,int x0,int y0){
  auto* a=Flight::aboard(who);if(!a||a->walkers[who].inside||!Arsenal::fighter(*a)||a->grounded)return;
  Camera c=Flight::view(who);int x,y;const int left=who?w/2:0,right=split&&!who?w/2:w;
  auto place=[&](V p){V d=p-c.eye;float z=dot(c.dir,d);if(z<1)return false;float s=h*.5f/(z*c.tanHalfY);x=x0+int(s*dot(c.right,d));y=y0-int(s*dot(c.up,d));return x>left+30&&x<right-30&&y>30&&y<h-30;};
  if(place(a->p-a->orient().z*900.f)){
   for(int j=-1;j<=1;j+=2){quad(x+j*17-6,y-1,12,3,0x7dffb0,.95f);quad(x-1,y+j*17-6,3,12,0x7dffb0,.95f);}quad(x-1,y-1,3,3,0x7dffb0);
   for(int k=0;k<2;k++)quad(x-15+k*17,y+31,13,4,Arsenal::loaded(*a,k)?0x7dffb0:0x7a5040,.95f);
  }
  int t=Arsenal::lock(*a);if(t<0||!place(Flight::at(t).p))return;
  for(int i=-1;i<=1;i+=2)for(int j=-1;j<=1;j+=2){quad(x+i*24-(i>0?12:0),y+j*24-1,12,3,0xff5a3c,.95f);quad(x+i*24-1,y+j*24-(j>0?12:0),3,12,0xff5a3c,.95f);}
  char gap[24];sprintf(gap,"%d m",int(len(Flight::at(t).p-a->p)));text(x+32,y+6,gap,15,0xff8a70,MONO);
 };
 // Riding a missile: a wide open sight, how fast it goes and what fuel is left.
 // Behind the anti-aircraft gun: a diamond where the shells and the aircraft meet.
 auto heavySight=[&](int who,int x0,int y0){
  if(Arsenal::guiding(who)){
   auto& g=Arsenal::guides[who];if(g.over)return;
   for(int j=-1;j<=1;j+=2)for(int k=-1;k<=1;k+=2){quad(x0+j*46-(j>0?18:0),y0+k*46-1,18,2,0xffffff,.85f);quad(x0+j*46-1,y0+k*46-(k>0?18:0),2,18,0xffffff,.85f);}
   const int low=y0+h/2-196;quad(x0-130,low,260,9,ink,.75f);quad(x0-129,low+1,int(258*clamp(g.fuel,0,1)),7,g.fuel<.2f?0xff5a3c:0xffc247,.95f);
   char s[64];sprintf(s,"%d km/h",int(g.speed*3.6f));text(x0,low-9,s,18,paper,MONO,1);return;
  }
  if(Arsenal::held(who)!=Arsenal::Flak||!canKit06(who)||Flight::aboard(who))return;
  Camera c=who?guestView():getCamera();V at,target;if(!Arsenal::flakLead(who,c,at,target))return;
  const int left=who?w/2:0,right=split&&!who?w/2:w;int x,y;
  auto place=[&](V p){V d=p-c.eye;float z=dot(c.dir,d);if(z<1)return false;float s=h*.5f/(z*c.tanHalfY);x=x0+int(s*dot(c.right,d));y=y0-int(s*dot(c.up,d));return x>left+30&&x<right-30&&y>30&&y<h-30;};
  if(place(target)){for(int i=-1;i<=1;i+=2)for(int j=-1;j<=1;j+=2){quad(x+i*20-(i>0?9:0),y+j*20-1,9,2,0xff8a5c,.8f);quad(x+i*20-1,y+j*20-(j>0?9:0),2,9,0xff8a5c,.8f);}char s[24];sprintf(s,"%d m",int(len(target-c.eye)));text(x+27,y+5,s,14,0xffa884,MONO);}
  if(place(at))for(int i=-6;i<=6;i++){const int k=6-ab(i);quad(x+i-1,y-k-1,3,3,0xf4e06a,1);quad(x+i-1,y+k-1,3,3,0xf4e06a,1);}
 };
 if(mapMode&&!replay){gunsight(0,m,n);heavySight(0,m,n);if(split){gunsight(1,w*3/4,n);heavySight(1,w*3/4,n);}}
 for(int i=0;i<=int(split);i++)if(!replay)if(int d=Live::Doors::facing(i?guest:user);d>=0){
  int x=i?w*3/4:m;sprintf(line,"%s   %s door",i?"; / X":"E / X",::Doors::all[d].now?"Open":"Shut");
  quad(x-86,n+34,172,32,ink,.8f);quad(x-86,n+34,3,32,fire);text(x-68,n+56,line,18,paper,BODY,0,150);
 }
 if(mapMode&&!replay)for(int i=0;i<=int(split);i++)if(!Lifts::riding(i)&&Lifts::facing(i?guest:user)>=0){const int x=i?w*3/4:m;sprintf(line,"%s   Lift",i?"; / X":"E / X");quad(x-86,n+34,172,32,ink,.8f);quad(x-86,n+34,3,32,fire);text(x-68,n+56,line,18,paper,BODY,0,150);}
 if(mapMode&&!replay)if(auto* a=Flight::aboard(0);a?a->walkers[0].inside&&Flight::nearDoor(*a,a->walkers[0]):Flight::doorInReach(user)){
  const bool open=a?a->door:Flight::doorPlane(Flight::doorFrom(user.eye)).door;
  sprintf(line,"E / X   %s",!open?"Open door":a?"Shut door":"Climb aboard");
  quad(m-86,n+34,172,32,ink,.8f);quad(m-86,n+34,3,32,fire);text(m-68,n+56,line,18,paper,BODY,0,150);
 }
 if(mapMode&&!replay){auto* a=Flight::aboard(0);V at;const char* t=nullptr;if(a){Flight::Bind use(*a);Flight::InPiece in(*a,Flight::pieceOf(*a,0));if(a->walkers[0].inside&&!(Flight::nearDoor(*a,a->walkers[0])&&!a->crashed)&&Flight::wallFaced(*a,a->walkers[0],at)&&!Flight::openThere(*a,at))t="Kick the panel out";}else if(!Flight::doorInReach(user)&&Flight::canClimbIn(user))t="Climb in";
  if(t){sprintf(line,"E / X   %s",t);quad(m-86,n+34,190,32,ink,.8f);quad(m-86,n+34,3,32,fire);text(m-68,n+56,line,18,paper,BODY,0,168);}}
 bool vesselDetails=false;
 quad(26,h-80,548,53,ink,.9f);quad(26,h-80,4,53,Flight::active()?fire:Toy::palette[Toy::selected]);
 if(Flight::active()){
  auto& a=Flight::forSeat(0);
  sprintf(line,"%s    %d km/h    %d m    %d%%    %s",Flight::name(a.model),int(len(a.v)*3.6f),int(a.p.y),int(a.throttle*100),a.crashed?"DAMAGED":a.assist?"AUTO":a.gear>.5f?"GEAR DOWN":"GEAR UP");
  quad(26,h-117,548,35,ink,.84f);text(44,h-94,mapMode?hint(Flight::forSeat(0).walkers[0].inside?1:Flight::single[a.model]?3:2):Flight::forSeat(0).walkers[0].inside?"R1 / F5   Kit    R2 / Click   Use    Triangle / V   Pilot":Flight::single[a.model]?"Cross / Click   Cannon    Triangle / X   Missile    V   Cabin    C   View    G   Gear":"Triangle / V   Cabin    Square / C   View    R3 / G   Gear",16,pale,MONO,0,506);
 }else if(Marine::active()){
  int j=Marine::pilot();
  auto& w=Marine::fleet.seat.walk;int t=Marine::type(j);
  vesselDetails=vesselReadout(j,w.deck,45,h-36,line);
  quad(26,h-117,548,35,ink,.84f);
  text(44,h-94,mapMode?hint(!w.deck?4:Marine::byWheel()?5:6):w.deck?"WASD  Walk    G  Next deck    V  Helm    F  Leave":
    t>=6?"RT / LT  Drive    Square / X  View    Y  Exit":"WASD  Drive    Space  Brake    C  View    V  Exit",16,pale,MONO,0,510);
 }else if(user.mode==2)sprintf(line,"%s   %d km/h    %d%% hull    %s    %s   Exit",mapMode&&motorChoice>=9?merseyCarName(motorChoice-9):motorChoice==3?"Pickup":motorChoice==5?"Hatchback":cars[motorChoice],int(len(V{user.v,wheelState.tyres.lateral,0})*3.6f),int(100.5f-100*wheelState.panel.wear),wheelState.panel.disabled?"ENGINE OUT":mapMode&&hasController07[0]?"L2   Brake / reverse    Cross   Handbrake":"S   Brake / reverse    Space   Handbrake",mapMode&&hasController07[0]?"Triangle":"V");
 else if(Swim::current(0,user))sprintf(line,mapMode?"%s    L2 / Ctrl   Dive    Cross / Space   Rise    R2   Use":"%s    LT / L2   Dive    Cross / A   Rise    RT   Use    RB   Wheel",Toy::names[Toy::selected]);
 else if(mapMode)sprintf(line,"%s",Horse::hint(0)?Horse::hint(0):Park::hint(0)?Park::hint(0):armed(0));
 else sprintf(line,"%s    %d%%    R2 / RT   Use    R1 / RB   Wheel    Triangle / Y   Enter",Toy::names[Toy::selected],Toy::power(0,Toy::selected));
 text(45,h-(vesselDetails?58:47),line,19,paper,BODY,0,511);
 for(int i=0;i<=int(split);i++)if(canKit06(i)&&(i||Flight::active())){
  int k=i?Toy::guestSelected:Toy::selected,x=i?w/2+22:26;
  int y=h-((i&&!Flight::aboard(i)&&!guestShip)?80:(i?117:153));
  quad(x,y,220,34,ink,.85f);quad(x,y,4,34,Toy::palette[k]);
  text(x+16,y+23,mapMode&&k==Arsenal::Explosives&&Arsenal::planted(i)?armed(i):Toy::names[k],19,paper,BODY,0,194);
 }
 for(int i=0;i<=int(split);i++)if(auto hit=Flight::Feed06::current(i)){
  auto area=Flight::Feed06::area(W/2,Ht);float sc=float(h)/Ht;
  int x=i*w/2+int(area.x*sc),y=int(area.y*sc),rw=int(area.w*sc),rh=int(area.h*sc);
  quad(x-2,y-27,rw+4,27,ink,.94f);quad(x-2,y,2,rh+2,peach);quad(x+rw,y,2,rh+2,peach);
  quad(x,y+rh,rw,2,peach);quad(x+8,y-16,7,7,fire);
  sprintf(line,"LIVE   /   %s",Flight::Feed06::label(*hit));
  text(x+23,y-7,line,15,paper,MONO,0,rw-26);
 }
 if(feedbackUntil>now()){quad(w/2-265,h-160,530,40,ink,.89f);text(w/2,h-134,message,19,peach,BODY,1,498);}
 optics();glDisable(0xc11);glDisable(0xbe2);
}
void renderMenu(){
 if(localPanel()){render(getCamera(),true,0,0);return;}
 bool keep=split;split=false;const bool staged=titleMode&&page==GARAGE&&showcase(true);
 Camera cam=titleMode?look({-158,86,316},{-270,24,155}):getCamera();
 if(titleMode)cam.tanHalfY=.48f;
 if(titleMode&&mapMode){
  cam=titleMap();
 }
 collect(cam);Terrain::draw();Details::draw();Actors::draw();
 if(titleMode&&(!mapMode||page==HANGAR)){
  float depth=mx(Flight::span(choice),Flight::length(choice))/(cam.tanHalfY*cam.aspect*.82f);
  depth=mx(depth,Flight::length(choice)*1.04f);
  V centre=cam.eye+cam.dir*depth+cam.right*(depth*cam.tanHalfY*cam.aspect*.36f);
  Flight::preview(choice,centre,-2.52f+.048f*sinf(float(now()*.38)));
 }else carDraw();
 Render::viewLeft=0;Render::frame(cam,W,Ht,visible,submitted,events,0,simTick/60.f);
 split=keep;if(staged)showcase(false);paint();
}
}

