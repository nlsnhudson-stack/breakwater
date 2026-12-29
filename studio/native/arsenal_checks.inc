// The weapons of Studio maps: what each one does, and pictures of it doing so.
namespace ArsenalQA {
using namespace Arsenal;
static int failed,passed;
static void test(bool ok,const char* what){(ok?passed:failed)++;logline("ARMS %s %s",ok?"PASS":"FAIL",what);}
static bool pictures;
static void snap(const char* name,Camera c){
 if(!pictures){eventCount=0;return;}
 Phys::blend=1;render(c,aim06[0]>.8f,60,0);char path[80];sprintf(path,"bell-arms-%s.tga",name);capture(path);
 BellQA::check(!overflowCount&&!glGetError()&&SwapBuffers(dc),"weapon picture");
}
static void snap(const char* name){snap(name,getCamera());}
static void run(int n){for(int i=0;i<n;i++){tick();Render::GPU::impacts(events,eventCount,drawTime());eventCount=0;}}
static V townP,townN;
// Stand a given distance from a house front, looking square at the wall.
static bool wall(float away,float height=1.68f){
 const bool broad=away<3;
 user.mode=1;user.pitch=0;
 for(U i=0;i<World::head.places;i++){
  int o=World::ownerAt(i);if(!Phys::StreetBreak::building(o))continue;
  for(int turn=0;turn<4;turn++)for(float out=away+4;out<away+17;out+=1.5f){
   V n=World::turned({0,0,1},U(turn)),p=streetOrigin+World::places[i].p,m;p.y=height;
   V from=p+n*out+V{-n.z,0,n.x}*1.1f;float up=60,d=60;
   if(ray(from,{0,1,0},up,m)!=-1)continue;
   int row=ray(from,-n,d,m);if(row<0||d<away||d>away+9||int(boxes[row].group/100)!=o||ab(boxes[row].s.y)<1.2f)continue;
   townP=from-n*d;townN=n;V eye=townP+n*away;eye.y=2;up=60;if(ray(eye,{0,1,0},up,m)!=-1)continue;
   user.eye=eye;user.yaw=atan2f(-n.x,n.z);user.grounded=false;if(!groundUser(eye,1)||len(V{user.eye.x-eye.x,0,user.eye.z-eye.z})>.2f)continue;
   pointCamera(getCamera(),false,true);if(aimRow<0||ab(aimDist-away)>=.4f)continue;
   // As much wall to either side as the four charges need.
   if(broad){bool all=true;const float y=user.yaw;for(int q=-1;q<=1;q+=2){user.yaw=y+q*.62f;pointCamera(getCamera(),false,true);all&=aimRow>=0&&aimDist<away*1.6f;}user.yaw=y;if(!all)continue;}
   return true;
  }
 }
 return false;
}
static void fresh(int tool,float away){
 numEdits=0;replay=false;user.mode=0;clearWorld();visitStreet();consume();eventCount=0;
 BellQA::check(wall(away),"A house front to aim at");Toy::selected=tool;seats[0].picked=-1000;run(2);
}
static bool fire(){pointCamera(getCamera(),false,true);kitMotion06(0);return Toy::use(radius);}
static int spareCar(V at,V dir){
 for(int c=0;c<3;c++){int i=Actors::nRoad+c;auto& a=Actors::states[i];a.hidden=false;a.parked=true;a.p=at;a.dir=dir;a.speed=a.cruise=a.dwell=0;Actors::dents[i]={};if(!Actors::states[i].hidden)return i;}
 return -1;
}
static void all(){
 BellQA::mapStart();pictures=!opt("--quick");
 for(int i=0;i<4;i++){
  fresh(order[i],7);auto* d=WeaponSettings::find(order[i]);test(d!=nullptr,"Studio sight loaded");
  float wide=getCamera().tanHalfY;aim06[0]=1;test(d&&ab(getCamera().tanHalfY*d->zoom-wide)<.001f,"Zoom matches sight");
  char shot[24];sprintf(shot,"sight-%d",i);snap(shot);aim06[0]=0;
 }
 if(opt("--taa")&&pictures){
  fresh(Launcher,16);float start=user.yaw;
  for(int k=0;k<16;k++){
   user.yaw=start+.022f*mn(k,12);run(1);
   if(k==6||k==12||k==15){char shot[24];sprintf(shot,"pan-%d",k);snap(shot);}
   else {render(getCamera(),false,0,0);SwapBuffers(dc);}
  }
  test(Render::GPU::Settle::on()&&!glGetError(),"Launcher pan and stop with temporal filtering");
 }
 // The hand views.
 fresh(Gun,7);test(Toy::selected==Gun&&planted(0)==0,"starts with the machine gun");
 snap("gun");fire();snap("gun-fire");
 int before=numEdits;for(int i=0;i<60;i++){if(ready(0))fire();run(1);}
 logline("ARMS GUN shots=%d cuts=%d row=%d dist=%.1f",seats[0].shots,numEdits-before,aimRow,aimDist);
 test(seats[0].shots>=12&&numEdits-before>=6,"held trigger fires twelve times a second and cuts the wall");snap("gun-wall");
 fresh(Launcher,16);snap("rocket");fire();run(1);snap("rocket-fire");run(6);
 {int live=0;for(auto& r:rockets)live+=r.live;test(live==1,"one rocket in the air");}
 snap("rocket-away");fire();run(1);{int live=0;for(auto& r:rockets)live+=r.live;test(live<=1,"cannot fire again before the reload");}
 int e=numEdits,pieces=Phys::pieces;for(int i=0;i<60&&numEdits==e;i++)run(1);snap("rocket-hit");run(6);snap("rocket-blast");run(34);snap("rocket-load");
 test(numEdits>e&&Phys::pieces>pieces,"rocket breaks the wall");run(60);snap("rocket-hole");
 fresh(Explosives,2.1f);snap("charge");
 float yaw=user.yaw;int laid=0;
 for(int i=0;i<4;i++){user.yaw=yaw+(i-1.5f)*.34f;user.pitch=(i&1)?.10f:-.12f;fire();run(4);if(!i)snap("charge-set");run(18);laid=planted(0);}
 user.yaw=yaw;user.pitch=0;test(laid==4,"four charges planted one after another");
 {V side=norm(cross(townN,{0,1,0}));Camera c=look(townP+townN*3.f+side*2.2f+V{0,.5f,0},townP);c.tanHalfY=.42f;snap("charges",c);
  c=look(townP+townN*.75f+side*.2f+V{0,.1f,0},charges[1].p);c.tanHalfY=.34f;snap("charge-close",c);}
 user.eye+=townN*9.f;run(1);snap("charges-armed");e=numEdits;run(120);test(numEdits==e&&planted(0)==4,"charges wait for the signal");
 test(detonate(0),"detonator");run(6);snap("detonate");run(14);snap("detonate-2");run(40);test(!planted(0)&&numEdits>=e+4,"all four go off");run(80);snap("detonate-after");
 fresh(Sledge,1.5f);snap("sledge");e=numEdits;fire();run(4);snap("sledge-back");test(numEdits==e,"nothing breaks until the head lands");run(8);snap("sledge-hit");
 test(numEdits>e,"sledgehammer breaks the wall");for(int i=0;i<150;i++){if(ready(0))fire();run(1);}snap("sledge-wall");
 fresh(Sledge,6);e=numEdits;fire();run(30);test(numEdits==e,"sledgehammer has a short reach");
 // Vehicles: struck, carried along with the charge on them, thrown by a blast.
 {
  fresh(Gun,9);V along=norm(cross(townN,{0,1,0})),at=townP+townN*8.2f;at.y=0;at.y=floorY(at+V{0,1,0},3);int car=spareCar(at,along);
  user.eye=at+townN*3.4f+V{0,1.68f,0};user.yaw=atan2f(-townN.x,townN.z);user.pitch=-.24f;
  pointCamera(getCamera(),false,true);test(aimRow==-100-car,"a car can be aimed at");
  e=numEdits;for(int i=0;i<40;i++){if(ready(0))fire();run(1);}test(numEdits>e,"bullets mark a car");snap("car-gun");
  Toy::selected=Explosives;seats[0].fired=-1000;run(1);fire();bool on=false;for(auto& c:charges)if(c.live)on=c.base==Charge::Vehicle;test(on,"charge sticks to a car");
  V was={};for(auto& c:charges)if(c.live)was=c.p;Actors::states[car].p+=along*2.f;run(1);float moved=0;for(auto& c:charges)if(c.live)moved=len(c.p-was);test(ab(moved-2)<.2f,"and travels with it");
  user.eye+=townN*7.f;user.pitch=-.12f;V p=Actors::states[car].p;detonate(0);run(24);snap("car-blast");run(80);test(len(Actors::states[car].p-p)>1.2f,"a blast throws a car");snap("car-after");
 }
 // Another player's view of each weapon, by day and at night.
 fresh(Gun,8);
 for(int k=0;k<kinds;k++){
  Toy::selected=order[k];third06[0]=false;V f=forward(user.yaw),r=forward(user.yaw+1.5708f);run(1);
  V feet=user.eye-V{0,1.68f,0};Camera c=look(feet+f*1.9f+r*1.25f+V{0,1.5f,0},feet+V{0,1.15f,0}+f*.2f);c.tanHalfY=.5f;char n[20];sprintf(n,"figure%d",k);snap(n,c);
 }
 Menu::act(Menu::NIGHT);run(2);Toy::selected=Gun;snap("night-gun");fire();snap("night-fire");Toy::selected=Launcher;run(1);snap("night-rocket");
 Menu::act(Menu::DAY);
 // Every weapon also works aboard an airliner, for either player.
 for(int k=0;k<kinds*2;k++){
  int who=k&1,tool=order[k/2];if(split)toggleSplit();numEdits=0;replay=false;clearWorld();visitStreet();Menu::open(Menu::NONE);consume();memset(keys,0,sizeof keys);
  toggleSplit();Flight::startMode=0;Flight::launch06(1-who,2,false);auto& a=Flight::forSeat(1-who);
  {Flight::Bind bind(a);(who?user:guest).eye=a.p;if(!Flight::enter(who)){test(false,"walk about the cabin");continue;}}
  auto& s=a.walkers[who];{float best=-1;for(int j=0;j<40;j++){const float z=-6.5f+j*.1f;float room=9;for(U i=0;i<Flight::chairs[2].n;i++)room=mn(room,ab(Flight::centreOfSeat[2][i].z-z)-Flight::extentOfSeat[2][i].z);if(room>best)best=room,s.local.z=z;}} // looking out between two rows
  s.yaw=1.57079633f;s.pitch=0;pick(who,tool);seats[who].picked=-1000;run(2);
  auto pull=[&](){(who?pad:host06).rt=202;inputSample06(1.f/60);pad=prior=host06=hostPrior06={};};
  int before=seats[who].used;if(!who){char n[24];sprintf(n,"cabin%d",k/2);snap(n);}pull();run(3);if(k==4)snap("cabin-rocket");
  if(tool==Explosives){bool waits=!a.tears;run(60);waits&=!a.tears;(who?pad:host06).buttons=8;inputSample06(1.f/60);pad=prior=host06=hostPrior06={};run(30);test(waits&&a.tears>0,"explosives wait, then open the cabin wall");if(!who)snap("cabin-hole");}
  else{run(45);char what[80];const bool rocket=tool==Launcher||tool==Guided;sprintf(what,"%s %s the cabin wall for player %d",titles[k/2],rocket?"opens":"only dents",who+1);const bool ok=(a.tears>0)==rocket&&seats[who].used>before&&!numEdits;test(ok,what);if(!ok)logline("ARMS   holes %d, used %d of %d, edits %d, loose %d, at %.2f %.2f %.2f",a.tears,seats[who].used,before,numEdits,a.looseCount,s.local.x,s.local.y,s.local.z);}
  if(Flight::active())Flight::leave();
 }
 if(split)toggleSplit();
 // Restoring a save has to rebuild the same damage.
 Menu::act(Menu::DAY);fresh(Launcher,14);fire();run(90);Toy::selected=Gun;for(int i=0;i<40;i++){if(ready(0))fire();run(1);}run(150);
 U hash=stateHash();int ticks=simTick,count=numEdits;save();replayStart(true,true);bool began=replay;for(int i=0;i<=ticks+1&&replay;i++){tick();eventCount=0;}
 logline("ARMS SAVE began=%d replay=%d hash %08x/%08x edits %d/%d",int(began),int(replay),stateHash(),hash,numEdits,count);
 test(began&&!replay&&stateHash()==hash&&numEdits==count,"weapon damage is the same after loading a save");
 // Costs in a long burst and a chain of charges.
 fresh(Gun,8);double slow=0,sum=0;for(int i=0;i<240;i++){double t=now();if(ready(0))fire();tick();t=1000*(now()-t);eventCount=0;slow=mx(float(slow),float(t));sum+=t;}
 logline("ARMS COST gun mean=%.2fms worst=%.2fms edits=%d",sum/240,slow,numEdits);test(sum/240<6,"steady fire is cheap");
 logline("ARMS %s passed=%d failed=%d",failed?"FAIL":"PASS",passed,failed);
 if(failed)fail("weapon checks");
}
}
