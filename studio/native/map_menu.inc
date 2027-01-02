// The menus of a Studio map. This is the front end of the new game, so it
// holds nothing that belongs to the old towns. The start page is a table:
// a new way to play is one more row and one more case in mapAct.
static bool haveSave;static float slideUI;
static void lookForSave(){H f=openf(saveNames().bin);haveSave=valid(f);if(haveSave)closef(f);}
static bool anyAirport(){return World::air.half>0;}
static bool fromRunway; // the aircraft picked starts on the ground
static bool anyBoat(){for(int i=0;i<Marine::Kit::Own::count;i++)if(Marine::Boats::offered(i))return true;return false;}
struct Row {int id;const char* title;const char* detail;bool (*shown)();};
static bool always(){return true;}
static constexpr Row front[]={
 {LOAD,"Continue","Carry on from your last save, with all its damage",[]{return haveSave;}},
 {GO,"Start on foot","Walk out into the middle of town",always},
 {MENU_HANGAR,"Start in a plane","Pick an aircraft and begin in the air, heading for town",always},
 {MENU_AIRPORT,"Start at the airport","Pick an aircraft and take off from the runway yourself",anyAirport},
 {MENU_GARAGE,"Start in a vehicle","Pick a car, van, bus or bike and drive off",always},
 {MENU_HORSE,"Start on a horse","Saddled and ready. It walks, gallops, jumps and headbutts",always},
 {MENU_HARBOUR,"Start on a boat","Take the wheel of a liner, a container ship, a trawler, a ferry or a launch",[]{return anyBoat();}},
 {TOGGLE,"Split screen","Two players. The second player uses a controller",always},
 {OPTIONS,"Settings","Weather, display, look speed and driving feel",always},
 {GUIDE,"Controls","Keyboard, mouse and controller",always},
 {EXIT,"Exit","Leave the game",always},
};
constexpr int frontRows=sizeof(front)/sizeof(*front);
// One line of a start page. It lights up and moves across when chosen.
static bool line(int id,int x,int y,int w,int h,const char* title,const char* right=nullptr,float size=31){
 Button b={id,x,y,w,h};list[count]=b;bool on=keyboard?focus==count:under(b);++count;
 if(on){
  quad(x,y,w,h,fire,1);quad(x,y,5,h,paper);
  text(x+30,y+h*.5f+size*.34f,title,size,ink,COND,0,w-(right?190:46));
 }else{
  quad(x,y+h-1,w,1,0x3a5264,.55f);
  text(x+18,y+h*.5f+size*.34f,title,size,paper,COND,0,w-(right?178:34));
 }
 if(right)text(x+w-18,y+h*.5f+6,right,16,on?ink:pale,MONO,2,150);
 return on;
}
static void backdrop(){
 shade(0,560,.95f,.80f);shade(560,520,.80f,0);
 int w=int(widthUI),h=int(heightUI);
 for(int i=0;i<6;i++)quad(0,h-170+i*30,w,30,0x04111c,.045f+.05f*i);
}
static void heading(int x,int y,const char* over,const char* title,float size){
 quad(x,y,50,3,fire);text(x+64,y+7,over,15,peach,MONO);
 text(x-4,y+19+size*.78f,title,size,paper,HEAD,0,860);
}
static void hintBar(int x,int y,const char* s){text(x,y,s,17,pale);}
// Time of day belongs on the start page, where the whole town shows it.
static void skyPicker(int right,int y){
 const char* light[]={"Day","Sunset","Night"};
 for(int i=0;i<3;i++)button(DAY+i,right-3*126+i*126,y,118,42,light[i],timeId()==i,false,19);
}
static void card(int right,int y,const char* over,const char* title,const char* detail){
 float w=mx(width(title,46,COND),width(detail,20,BODY))+56;w=clamp(w,430,720);
 quad(int(right-w),y,int(w),124,ink,.86f);quad(right-4,y,4,124,fire);
 text(right-28,y+30,over,15,peach,MONO,2);text(right-28,y+74,title,46,paper,COND,2,w-50);
 text(right-28,y+104,detail,20,pale,BODY,2,w-50);
}
void homeMap(){
 int w=int(widthUI),y=int(heightUI-900)/2,x=94;backdrop();
 quad(x,y+82,50,3,fire);text(x+64,y+89,worldName,17,peach,MONO,0,560);
 text(x-6,y+204,"BREAKWATER",139,paper,HEAD,0,665);
 const Row* at=nullptr;int rows=0;for(auto& r:front)rows+=r.shown();
 int pitch=rows>10?50:rows>9?56:rows>8?62:66,top=y+262;
 for(auto& r:front)if(r.shown()){
  const char* side=r.id==TOGGLE?(split?"On":"Off"):nullptr;
  if(line(r.id,x,top,470,pitch-6,r.title,side))at=&r;top+=pitch;
 }
 if(!at)for(auto& r:front)if(r.shown()){at=&r;break;}
 card(w-72,y+674,times[timeId()],at->title,at->detail);
 skyPicker(w-72,y+812);
 button(FULL,w-72-3*126-178,y+812,168,42,fullScreen?"Windowed":"Fullscreen",false,false,19);
 hintBar(x,y+863,"Stick / Arrows    Choose        Cross / A / Enter    Select");
}
// Choosing a row shows that aircraft over the town. Selecting it takes off.
void hangarMap(){
 int w=int(widthUI),y=int(heightUI-900)/2,x=94;backdrop();
 heading(x,y+82,fromRunway?"ALBION AIRPORT":worldName,"CHOOSE A PLANE",84);
 int top=y+206,lit=-1;char s[120];
 for(int i=0;i<Flight::count;i++)if(Flight::offered(i)){
  if(line(MENU_FLY+i,x,top,470,66,Flight::name(i),kindOf(i),29))lit=i;top+=76;
 }
 if(lit>=0)choice=lit;
 button(BACK,x,y+746,200,48,"Back");
 if(anyAirport()){button(MENU_ALOFT,x+216,y+746,140,48,"In the air",!fromRunway);button(MENU_AIRPORT,x+364,y+746,150,48,"On the runway",fromRunway);}
 sprintf(s,"%d km/h        %.0f m wingspan        %.0f m long",int(Flight::speed(choice)*3.6f+.5f),Flight::span(choice),Flight::length(choice));
 card(w-72,y+674,kindOf(choice),Flight::name(choice),s);text(x,y+646,Flight::blurb(choice),20,pale,BODY,0,560);skyPicker(w-72,y+812);
 hintBar(x,y+863,"Cross / A / Enter    Take off        Circle / B / Esc    Back");
}
static int shownCar=-1;
void garageMap(){
 int w=int(widthUI),y=int(heightUI-900)/2,x=94;backdrop();
 heading(x,y+82,worldName,"CHOOSE A VEHICLE",84);
 int n=0,lit=-1;for(int i=0;i<Cars06::offered;i++)n+=Cars06::known[i];
 // One column while it fits, and the player's own vehicles come first.
 int columns=n>18?3:2,each=(columns==3?640:560)/columns,tall=mn(50,540/((n+columns-1)/columns)),cell=0;
 for(int pass=0;pass<2;pass++)
  for(int i=pass?0:Cars06::merseyModels;i<(pass?Cars06::merseyModels:Cars06::offered);i++)if(Cars06::known[i]&&count<int(sizeof(list)/sizeof(*list))-8){
   if(line(MENU_DRIVE+i,x+cell%columns*(each+8),y+206+cell/columns*tall,each,tall-5,carLabel(i),nullptr,mn(25,tall*.55f)))lit=i;++cell;
  }
 if(lit>=0)shownCar=lit;else if(shownCar<0||!Cars06::known[shownCar])for(int i=0;i<Cars06::merseyModels;i++)if(Cars06::known[i]){shownCar=i;break;}
 button(BACK,x,y+772,200,48,"Back");
 char s[120];auto& t=Coach::Street::merseyTune(Cars06::merseyFirst+shownCar);
 sprintf(s,"%d km/h        %.1f tonnes",int(t.limit*3.6f+.5f),t.mass);
 card(w-72,y+674,shownCar>=Cars06::merseyModels?"MADE IN STUDIO":"VEHICLE",carLabel(shownCar),s);skyPicker(w-72,y+812);
 hintBar(x,y+863,"Cross / A / Enter    Drive        Circle / B / Esc    Back");
}
static int shownBoat=-1;
static float knots(int i){return Marine::Helm::hulls[Marine::Kit::Own::firstType+i].ahead*1.94384f;}
void harbourMap(){
 int w=int(widthUI),y=int(heightUI-900)/2,x=94;backdrop();
 heading(x,y+82,worldName,"CHOOSE A BOAT",84);
 int top=y+206,lit=-1;char s[120];
 // Smallest first.
 for(int size=0;size<5;size++)for(int i=0;i<Marine::Kit::Own::count;i++)if(Marine::Boats::offered(i)&&Marine::Boats::sort(i)==size){
  if(line(MENU_SAIL+i,x,top,470,56,Marine::Boats::name(i),Marine::Boats::kind(i),28))lit=i;top+=62;
 }
 if(lit>=0)shownBoat=lit;else if(!Marine::Boats::offered(shownBoat))for(int i=0;i<Marine::Kit::Own::count;i++)if(Marine::Boats::offered(i)){shownBoat=i;break;}
 button(BACK,x,y+772,200,48,"Back");
 if(!Marine::Boats::offered(shownBoat))return;
 auto& h=Marine::Boats::head(shownBoat);
 sprintf(s,"%d knots        %.0f m long        %.0f tonnes",int(knots(shownBoat)+.5f),h.half*2,h.spec[0]);
 card(w-72,y+674,Marine::Boats::kind(shownBoat),h.name,s);text(x,y+738,Marine::Boats::about(shownBoat),20,pale,BODY,0,560);skyPicker(w-72,y+812);
 hintBar(x,y+863,"Cross / A / Enter    Set sail        Circle / B / Esc    Back");
}
static void begin(){
 visitStreet();third06[0]=third06[1]=carCab06=false;Flight::book.approach[0]={};
}
static void begun(){open(NONE);if(split&&!Flight::aboard(1))startCompanion06();}
static bool mapAct(int id){
 if(id==MENU_AIRPORT||id==MENU_ALOFT){
  fromRunway=id==MENU_AIRPORT;if(page==HANGAR)return true;
  open(HANGAR,true);choice=Flight::inService(choice);focus=0;for(int i=0;i<choice;i++)focus+=Flight::offered(i);return true;
 }
 if(id==MENU_HANGAR||id==MENU_GARAGE){
  if(id==MENU_HANGAR)fromRunway=false;
  open(id==MENU_HANGAR?HANGAR:GARAGE,true);
  if(id==MENU_HANGAR){choice=Flight::inService(choice);focus=0;for(int i=0;i<choice;i++)focus+=Flight::offered(i);}
  return true;
 }
 if(id==MENU_HORSE){begin();if(!Horse::start(0))notice("No room for the horse here");Flight::storeGround(0);begun();return true;}
 if(id==MENU_HARBOUR){open(HARBOUR,true);return true;}
 if(id>=MENU_SAIL&&id<MENU_SAIL+Marine::Kit::Own::count){
  begin();if(!Marine::Boats::start(id-MENU_SAIL))notice("No room on the water for that ship");
  begun();return true;
 }
 if(id>=MENU_FLY&&id<MENU_FLY+Flight::count){
  begin();choice=id-MENU_FLY;Flight::startMode=fromRunway&&anyAirport()?1:2;
  if(Flight::launch06(0,choice,false))Flight::book.start[0]=Flight::book.approach[0];else notice("No room for that aircraft");
  Flight::startMode=2;
  begun();return true;
 }
 if(id>=MENU_DRIVE&&id<MENU_DRIVE+Cars06::offered){
  begin();streetSelectCar(id-MENU_DRIVE);Flight::storeGround(0);begun();return true;
 }
 if(id>=WEAPON&&id<WEAPON+Arsenal::kinds){Arsenal::pick(split&&launchFor,Arsenal::order[id-WEAPON]);open(NONE);return true;}
 // Nothing of the old game answers here.
 if(id==SANTA||id==FLYBY||id==TRAFFIC||(id>=CAR&&id<CAR+9))return true;
 return false;
}
// The pages reached while playing.
static void kitMap(int x,int y,int w){
 int who=split&&launchFor;
 text(x,y+147,who?"PLAYER 2    /    WEAPONS":"WEAPONS",16,peach,MONO);
 for(int i=0;i<Arsenal::kinds;i++){
  int left=x+i*125,tool=Arsenal::order[i];
  button(WEAPON+i,left,y+162,118,58,Arsenal::titles[i],Arsenal::held(who)==tool,false,i==1?14:15);
  quad(left,y+162,118,3,Arsenal::colours[i]);
 }
 text(x,y+262,"VEHICLES",16,peach,MONO);
 if(localPanel()&&owner)text(x,y+308,"Player 1 drives. Press D-pad Down to ride along.",22,paper);
 else{
  constexpr int most[]={14,7,2,4,0,5,11,8};
  for(int i=0;i<8;i++)button(MAP_CAR+most[i],x+i%4*188,y+277+i/4*50,179,43,carLabel(most[i]),user.mode==2&&motorChoice==Road::choices+most[i]);
 }
 text(x,y+416,"AIRCRAFT",16,peach,MONO);
 int plane=0;for(int i=0;i<Flight::count;i++)if(Flight::offered(i)){button(FLY+i,x+plane%4*188,y+431+50*(plane/4),179,43,Flight::name(i),false);++plane;}
 text(x,y+572,"FLOWN BY",16,peach,MONO);
 button(PLAYER1,x,y+587,179,43,"Player 1",launchFor==0);button(PLAYER2,x+188,y+587,179,43,"Player 2",launchFor==1);
 button(ATLAS,x+376,y+587,179,43,"All vehicles");button(FORMATION,x+564,y+587,179,43,"P2 alongside");
 text(x,y+674,"1 to 6   or   mouse wheel   or   R1    change weapon      L1    weapon wheel",17,pale,BODY,0,w-190);
}
static void helpMap(int x,int y,int w){
 struct Key {const char* key;const char* what;const char* pad;};
 static constexpr Key left[]={
  {"W A S D","Move or drive","Left stick"},{"Mouse","Look","Right stick"},{"Shift","Run","L3"},{"Space","Jump / climb / handbrake","Cross / A"},{"Ctrl","Crouch, slide at a run","Circle / B"},
  {"V","Get in or out","Triangle / Y"},{"E","Doors and lifts","Square / X"},{"C","Change view","R3"},
  {"Left click","Use weapon","R2 / RT"},{"Right click","Aim","L2 / LT"},{"1 to 6","Next weapon","R1 / RB"},{"Q","Weapon wheel","L1 / LB"},{"G","Set off explosives","L2"}};
 static constexpr Key right[]={
  {"W / S","Throttle","R2 / L2"},{"Arrows","Climb / dive","Left stick"},{"A / D","Bank","Left stick"},{"Q / E","Steer","L1 / R1"},{"G","Wheels up or down","Square / X"},
  {"V","Leave the pilot's seat","Triangle / Y"},{"F","Cabin in flight","Hold Circle to jump out"},
  {"R","Reset  /  start again","Select"},{"Z / M","Sandbox / vehicles","D-pad Up"},{"P","Pause","Start"},{"B","Slow motion","Select + Left"},{"F12","Save a fault for fixing","D-pad Left"},{"F2","Split screen","Select + Start"},{"Y","P2 joins P1","D-pad Down"},{"F5 / F9","Save / load with Ctrl",""}};
 auto column=[&](const Key* k,int n,int col){
  for(int i=0;i<n;i++){
   int top=y+180+i*(col>x?29:34)+(col>x&&i>6?13:0);
   text(col,top,k[i].key,17,peach,MONO,0,124);text(col+132,top,k[i].what,20,paper,BODY,0,196);text(col+446,top,k[i].pad,17,pale,BODY,2,112);
  }
 };
 text(x,y+146,"ON FOOT AND ON THE ROAD",16,peach,MONO);text(x+484,y+146,"FLYING",16,peach,MONO);
 column(left,13,x);column(right,15,x+484);quad(x+484,y+372,446,1,0x314858);
 quad(x,y+624,w,1,0x314858);
 text(x,y+676,"Boats: W / S throttle, A / D steer, C view, F or Triangle leaves the wheel and takes it.",20,paper,BODY,0,w-190);
 text(x,y+703,"Horses: V or Triangle gets on and off, L3 gallops, Cross jumps, R2 headbutts a hole to ride through.",20,paper,BODY,0,w-190);
 text(x,y+649,"Explosives: plant as many as you like, stand well back, then set them all off.",20,paper,BODY,0,w-190);
}
// Weapon, and what it is doing right now.
static const char* armed(int who){
 static char s[2][120];int k=Arsenal::held(who),n=Arsenal::planted(who);auto& seat=Arsenal::seats[who];char state[60];
 if(Arsenal::guiding(who)){sprintf(s[who],"Guided missile    Fire again to set it off    Shift / Cross  faster    S / L2  slower");return s[who];}
 if(k==Arsenal::Explosives){if(n)sprintf(state,"%d planted    /    G  or  L2  to detonate",n);else sprintf(state,"Click or R2 to plant");}
 else if(k==Arsenal::Launcher||k==Arsenal::Guided)sprintf(state,simTick-seat.fired<Arsenal::wait[Arsenal::index(k)]?"Reloading":"Loaded");
 else sprintf(state,"%s",k==Arsenal::Sledge?"Hold to swing":"Hold to fire");
 sprintf(s[who],"%s    %s",Arsenal::titles[Arsenal::index(k)],state);return s[who];
}
// The weapons in a ring, on the same button as the old wheel.
static void dialMap(){
 bool inside=!localPanel()||(mouseX>=owner*W/2&&mouseX<(owner+1)*W/2);
 if(pressed[27]||tap(8192)||tap(16)){open(NONE);return;}
 float dx=axisPad(pad.rx),dy=-axisPad(pad.ry);if(dx*dx+dy*dy<.1f){dx=axisPad(pad.lx);dy=-axisPad(pad.ly);}
 bool pointing=inside&&(mouseX!=lastX||mouseY!=lastY||hitClick);
 if(pointing){dx=wheelX()-widthUI*.5f;dy=wheelY()-heightUI*.5f;lastX=mouseX;lastY=mouseY;}
 constexpr int n=Arsenal::kinds;constexpr float each=6.28318531f/n;
 if(dx*dx+dy*dy>(pointing?80*80:.1f))sector=(fl(atan2f(dx,-dy)/each+.5f)+n)%n;
 if(pressed[38]||tap(1))sector=0;if(pressed[40]||tap(2))sector=n/2;if(pressed[39]||tap(8))sector=(sector+1)%n;if(pressed[37]||tap(4))sector=(sector+n-1)%n;
 for(int i=0;i<n;i++)if(pressed['1'+i])sector=i;
 sector=(sector-wheelTicks+n*100)%n;
 if((hitClick&&inside)||pressed[13]||tap(4096)||tap(512)||tap(256)||pressed[wheelOwner?117:116]||pressed['Q']||pressed['1']||pressed['2']||pressed['3']||pressed['4']||pressed['5']||pressed['6']){
  Arsenal::pick(wheelOwner,Arsenal::order[sector]);open(NONE);
 }
}
static void wheelMap(){
 float x=widthUI*.5f,y=heightUI*.5f;constexpr int n=Arsenal::kinds;constexpr float each=6.28318531f/n;
 quad(0,0,int(widthUI+1),int(heightUI+1),0x06121f,.45f);
 auto ring=[&](float from,float to,float lo,float hi,U c,float opacity){
  color(c,opacity);glBegin(7);
  for(int j=0;j<32;j++){
   float a=from+(to-from)*j/32,b=from+(to-from)*(j+1)/32;
   glVertex2f(x+lo*sinf(a),y-lo*cosf(a));glVertex2f(x+hi*sinf(a),y-hi*cosf(a));glVertex2f(x+hi*sinf(b),y-hi*cosf(b));glVertex2f(x+lo*sinf(b),y-lo*cosf(b));
  }
  glEnd();
 };
 ring(0,6.28318531f,0,136,0x081827,.97f);
 for(int i=0;i<n;i++){
  float a=i*each,l=a-.485f*each,r=a+.485f*each;bool on=i==sector;float outer=on?336:322;U c=Arsenal::colours[i];
  ring(l,r,146,outer,on?c:0x102638,.95f);ring(l,r,outer-6,outer,c,1);
  float cx=x+236*sinf(a),cy=y-236*cosf(a);char num[4];sprintf(num,"%d",i+1);
  text(cx,cy-16,num,18,on?ink:c,MONO,1);text(cx,cy+14,Arsenal::titles[i],25,on?ink:paper,COND,1,168);
 }
 if(split)text(x,y-48,wheelOwner?"PLAYER 2":"PLAYER 1",15,pale,MONO,1);
 text(x,y+4,Arsenal::titles[sector],33,Arsenal::colours[sector],COND,1,246);
 const char* info[]={"Hold to fire","Shells burst near aircraft","One big blast","You steer it","Plant, then detonate","Smash it up close"};
 text(x,y+38,info[sector],18,pale,BODY,1,232);
 text(x,y+388,"Stick / Mouse   Choose      Cross / A   Equip      Circle / B   Cancel",19,paper,BODY,1,735);
}
// Whichever vehicle is chosen stands at one good place in the street while
// the picture is drawn. The town itself is put back exactly as it was.
static bool showcase(bool on){
 using namespace Actors;
 static V spot,facing;static bool found;static State was;static int car;static int away[256],n;
 if(!on){states[car]=was;for(int i=0;i<n;i++)states[away[i]].hidden=false;return false;}
 if(!found){
  float best=1e9f;V at=streetOrigin+World::head.start;
  for(int i=nRoad;i<nRoad+streetCars;i++){auto& a=states[i];if(a.hidden||a.committed)continue;float q=sq(a.p-at);if(q<best&&q>16){best=q;spot=a.p;facing=a.dir;found=true;}}
  if(!found)return false;
 }
 if(shownCar<0||shownCar>=streetCars)return false;
 car=nRoad+shownCar;was=states[car];n=0;
 for(int i=nRoad;i<nRoad+streetCars&&n<256;i++)if(i!=car&&!states[i].hidden&&sq(states[i].p-spot)<13*13){states[i].hidden=true;away[n++]=i;}
 auto& a=states[car];a.hidden=false;a.parked=true;a.committed=false;a.p=spot;a.dir=facing;a.speed=a.cruise=0;return true;
}
// The town turns slowly behind the start page. A plane flies over it, and a
// vehicle is shown where it stands.
static Camera titleMap(){
 V at=streetOrigin+World::head.start;float t=float(now());
 if(page==GARAGE&&shownCar>=0){
  auto& a=Actors::states[Actors::nRoad+shownCar];
  if(shownCar<Actors::streetCars&&!a.hidden){
   auto& p=Coach::Street::plan(Actors::seeds[Actors::nRoad+shownCar].kind);
   float far=2.2f+p.l*1.75f;V side=Road::sideOf(a.dir);Camera best={};float most=-1;
   // Of eight places to stand, take the one with the clearest view.
   for(int i=0;i<8;i++){
    float q=.62f+i*.785398f;V d=norm(a.dir*cosf(q)+side*sinf(q)+V{0,.30f,0}),c=a.p+V{0,p.roof*.5f,0},n;float reach=far*1.35f;
    ray(c+d*(p.l*.2f),d,reach,n);float score=mn(reach,far*1.35f)-i*.01f;
    if(score>most+.2f){most=score;V eye=c+d*mn(far,reach-.25f);best=look(eye,c);}
   }
   best.tanHalfY=.52f;V shift=best.right*(-p.l*.62f);best.eye+=shift;return best;
  }
 }
 if(page==HARBOUR&&Marine::Boats::offered(shownBoat)){
  // The first of its sort out on the water, seen off the bow.
  static int j,at=-1;static float turn;const auto& h=Marine::Boats::head(shownBoat);const float r=h.half*3.1f+3;
  auto from=[&](int k,float q){auto& b=Marine::fleet.boats[k];return norm((b.m.dir*cosf(q)+Marine::Helm::right(b.m.dir)*sinf(q))*r+V{0,h.height*.55f+1,0});};
  if(at!=shownBoat){
   // The one, and the side of it, with the clearest view over water.
   at=shownBoat;float most=-1;
   for(int k=0;k<Marine::total();k++)if(Marine::vessel(k)==Marine::Kit::first+4+shownBoat)for(int i=0;i<4;i++){
    const float q=(i%2?-1:1)*(i<2?.72f:2.3f);V c=Marine::fleet.boats[k].m.p+V{0,h.height*.30f,0};float score=0;
    for(int s=-1;s<2;s++){V d=from(k,q+s*.2f),n;float reach=r*1.2f;ray(c,d,reach,n);score+=reach/r+(World::depthAt(c+d*r)>0?.5f:0)+(World::depthAt(c+d*(r*.5f))>0?.5f:0);}
    if(World::ships[k].route<0)score-=1;score-=i*.02f;if(score>most){most=score;j=k;turn=q;}
   }
  }
  V c=Marine::fleet.boats[j].m.p+V{0,h.height*.30f,0};Camera v=look(c+from(j,turn+.16f*sinf(t*.09f))*r,c);v.tanHalfY=.52f;V shift=v.right*(-h.half*.85f);v.eye+=shift;return v;
 }
 bool sky=page==HANGAR;
 float a=.62f+.20f*sinf(t*.055f),r=sky?150.f:58.f;
 Camera c=look({at.x-r*sinf(a),sky?92.f:30.f,at.z+r*cosf(a)},{at.x+2,sky?52.f:3.f,at.z-10});c.tanHalfY=.52f;return c;
}
