// Checks for a map drawn in Studio, and pictures of one for the editor.
namespace BellQA {
static void mapStart(){
 if(split)toggleSplit();
 check(mapMode,"No map is loaded");visitStreet();Menu::open(Menu::NONE);
 check(streetMode&&user.mode==1&&user.grounded&&!Menu::page,"The map has nowhere to stand");
 check(streetView(user.eye),"Street view on a map");
 logline("MAP READY name=%s rows=%d player=%.2f/%.2f/%.2f",World::head.name,havenFirstRow-streetFirst,user.eye.x-streetOrigin.x,user.eye.y,user.eye.z-streetOrigin.z);
 tick();Phys::blend=1;
}
// Views from map.views: name, light (0 day, 1 dusk, 2 night), eye, target, lens.
static void mapShots(){
 mapStart();H f=openf("map.views");if(!valid(f))fail("map.views missing");
 static char text[8000];U n=mn(7999u,U(GetFileSize(f,nullptr)));get(f,text,n);closef(f);text[n]=0;
 for(char* q=text;*q;){
  char name[40];int light;float v[7];
  if(sscanf(q,"%39s %d %f %f %f %f %f %f %f",name,&light,v,v+1,v+2,v+3,v+4,v+5,v+6)==9){
   Menu::act(light==2?Menu::NIGHT:light?Menu::SUNSET:Menu::DAY);Render::weather=0;Render::rain=0;for(int k=0;k<2;k++)tick();
   Camera c=look(local({v[0],v[1],v[2]}),local({v[3],v[4],v[5]}));c.tanHalfY=v[6];frame(c,name);
  }
  while(*q&&*q!='\n')++q;if(*q)++q;
 }
}
// How far one vehicle's body reaches into another's.
static float mapOverlap(const Actors::State& a,U ka,const Actors::State& b,U kb){
 auto& p=Coach::Street::plan(ka);auto& q=Coach::Street::plan(kb);
 V sa={-a.dir.z,0,a.dir.x},sb={-b.dir.z,0,b.dir.x},d=b.p-a.p;float least=100;
 V axis[]={a.dir,sa,b.dir,sb};
 for(V n:axis){
  float r=p.l*ab(dot(a.dir,n))+p.w*ab(dot(sa,n))+q.l*ab(dot(b.dir,n))+q.w*ab(dot(sb,n))-ab(dot(d,n));
  least=mn(least,r);
 }
 return least;
}
static void mapTraffic(){
 using namespace Actors;
 user.mode=0;user.eye=local({0,60,0});
 int first=nRoad,last=nRoad+streetCars,cars=0;
 static float went[Cars06::merseySlots];static V was[Cars06::merseySlots];static int stuck[Cars06::merseySlots],worst[Cars06::merseySlots];
 for(int i=first;i<last;i++){cars+=!states[i].hidden&&states[i].committed;was[i-first]=states[i].p;}
 int hits=0,junctions=0;float deep=0,jump=0,turn=0;double time=0,slow=0;
 constexpr int ticks=60*60;
 for(int t=0;t<ticks;t++){
  static V dir[Cars06::merseySlots];for(int i=first;i<last;i++)dir[i-first]=states[i].dir;
  double s=now();tick();s=1000*(now()-s);time+=s;slow=mx(float(slow),float(s));eventCount=0;
  for(int i=first;i<last;i++){
   auto& a=states[i];int k=i-first;if(a.hidden||!a.committed)continue;
   float d=len(a.p-was[k]);went[k]+=d;jump=mx(jump,d);was[k]=a.p;turn=mx(turn,1-dot(dir[k],a.dir));
   stuck[k]=d<.001f?stuck[k]+1:0;if(stuck[k]==900)logline("MAP WAIT slot %d kind %d lane %d j=%d t=%.1f/%.1f bay=%d pull=%.2f at %.1f %.1f cause=%d by %d gap=%.2f want=%.2f",k,Cars06::design(seeds[i].kind),a.light,World::lanes[a.light].junction,a.t,World::lanes[a.light].length,a.bay,a.panic,a.p.x-streetOrigin.x,a.p.z-streetOrigin.z,WorldTraffic::why[k].cause,WorldTraffic::why[k].other,WorldTraffic::why[k].gap,WorldTraffic::why[k].pull);worst[k]=mx(worst[k],stuck[k]);
  }
  if(t%10==0)for(int i=first;i<last;i++)if(!states[i].hidden)for(int j=i+1;j<last;j++)if(!states[j].hidden&&(states[i].committed||states[j].committed)&&sq(states[i].p-states[j].p)<400){
   float o=mapOverlap(states[i],seeds[i].kind,states[j],seeds[j].kind);
   if(o>.06f){if(!hits)logline("MAP CLASH t=%d slots %d %d by %.2f at %.1f %.1f",t,i-first,j-first,o,states[i].p.x-streetOrigin.x,states[i].p.z-streetOrigin.z);++hits;deep=mx(deep,o);}
  }
 }
 float least=1e9f,sum=0;int wait=0;
 for(int i=first;i<last;i++)if(!states[i].hidden&&states[i].committed){least=mn(least,went[i-first]);sum+=went[i-first];wait=mx(wait,worst[i-first]);}
 logline("MAP TRAFFIC cars=%d mean=%.0fm least=%.0fm longest_wait=%.1fs clashes=%d deepest=%.2f step=%.2fm turn=%.4f tick=%.2f/%.2fms",cars,sum/mx(1,float(cars)),least,wait/60.f,hits,deep,jump,turn,time/ticks,slow);
 (void)junctions;
 check(cars==int(World::head.traffic),"Every vehicle is on the road");
 if(cars){check(!hits,"Traffic runs into itself");check(least>60,"Traffic gets stuck");check(jump<.4f&&turn<.02f,"Traffic jumps");}
}
// The pages a player sees, clicked as a player would, and a save that comes
// back. Nothing on them may lead to the old towns.
static void mapMenus(){
 using namespace Menu;check(mapIdentity()==worldHash&&worldHash&&worldHash!=streetHash,"A map knows itself");
 auto names=mapSave();check(names.bin[0]=='M'&&names.bin[3]=='-',"A map has its own save file");
 open(HOME);HavenQA::menuShot("map-home");paint();
 for(int i=0;i<Menu::count;i++){int b=list[i].id;check(b==GO||b==LOAD||b==FULL||b==GUIDE||b==OPTIONS||b==EXIT,"An old town on the start page");}
 HavenQA::clickMenu(GO);check(page==NONE&&streetMode&&user.mode==1,"Play this map");
 open(PAUSE);HavenQA::menuShot("map-pause");
 open(MAP);HavenQA::menuShot("map-travel");open(KIT);HavenQA::menuShot("map-kit");open(WHEEL);HavenQA::menuShot("map-wheel");open(DIRECTORY);HavenQA::menuShot("map-directory");open(NONE);
 for(int c=0;c<Cars06::merseyModels;c++){
  user.mode=0;clearWorld();visitStreet();consume();open(MAP);HavenQA::clickMenu(MAP_CAR+c);
  check(page==NONE&&user.mode==2&&motorChoice==Road::choices+c,"Get into every vehicle");
 }
 for(int c=0;c<Flight::count;c++){
  user.mode=0;clearWorld();visitStreet();consume();open(KIT);HavenQA::clickMenu(FLY+c);bool up=Flight::aboard(0);V a=Flight::aboard(0)?Flight::aboard(0)->p:V{};
  for(int k=0;k<60;k++){tick();eventCount=0;}
  V b=up?Flight::aboard(0)->p:V{};logline("MAP FLY %s up=%d at %.0f %.0f %.0f then %.0f %.0f %.0f street=%d",Flight::name(c),int(up),a.x,a.y,a.z-streetOrigin.z,b.x,b.y,b.z-streetOrigin.z,int(streetMode));
  if(c==2)BellQA::frame(getCamera(),"map-fly");if(Flight::active())Flight::leave();
 }
 user.mode=0;clearWorld();visitStreet();consume();
 int before=numEdits;V p{},in{0,0,1};for(U i=0;i<World::head.places;i++)if(Phys::StreetBreak::building(World::ownerAt(i))){p=streetOrigin+World::places[i].p+V{0,1.4f,0};in=-World::turned({0,0,1},World::places[i].owner>>30);break;}
 execute({simTick,0,p,in,1.6f},true);
 for(int k=0;k<20;k++){tick();eventCount=0;}
 U hash=stateHash();int count=numEdits;act(SAVE);clearWorld();numEdits=0;visitStreet();act(LOAD);
 for(int k=0;k<20000&&replay;k++){tick();eventCount=0;}
 check(count>before&&numEdits==count&&stateHash()==hash,"A saved map comes back");
 open(NONE);numEdits=0;replay=false;user.mode=0;clearWorld();visitStreet();consume();
 logline("MAP MENUS PASS save=%s name=%s identity=%08x",names.bin,worldName,worldHash);
}
static void mapCheck(){
 mapStart();mapTraffic();mapMenus();
 StreetLife::prepare();logline("MAP PEOPLE routes=%d",StreetLife::count);check(StreetLife::count>0||!World::head.walks,"Nobody can walk here");
 // The nearest building loses its front, and only that one.
 Menu::act(Menu::DAY);visitStreet();
 int id=0;float best=1e9f;for(U i=0;i<World::head.places;i++){auto& a=World::places[i];if(!Phys::StreetBreak::building(World::ownerAt(i)))continue;V d=local(a.p)-user.eye;if(dot(d,d)<best){best=dot(d,d);id=int(World::ownerAt(i));}}
 check(id,"A map with buildings");
 auto standing=[&](int o){int n=0;for(int k=ownerStart[o];k<ownerStart[o+1];k++)n+=!removed[ownerRows[k]];return n;};
 int before=standing(id),others=0,after=0;for(U i=0;i<World::head.places;i++){int o=World::ownerAt(i);if(o&&o!=id)others+=standing(o);}
 double t=now();int cut=bellFrontage(id);double first=1000*(now()-t),worst=0;
 for(int k=0;k<360;k++){t=now();tick();t=1000*(now()-t);worst=mx(float(worst),float(t));Render::GPU::impacts(events,eventCount,drawTime());eventCount=0;}
 for(U i=0;i<World::head.places;i++){int o=World::ownerAt(i);if(o&&o!=id)after+=standing(o);}
 logline("MAP BREAK owner=%d cut=%d stood=%d stands=%d others=%d/%d first=%.1fms worst=%.1fms moving=%d",id,cut,before,standing(id),after,others,first,worst,Phys::moving);
 check(cut&&standing(id)<before,"A map building breaks");
 frame(getCamera(),"map-break");
 // Speed at eye level.
 user.mode=0;for(int k=0;k<30;k++)render(getCamera(),false,0,0),SwapBuffers(dc);glFinish();
 t=now();for(int k=0;k<300;k++){render(getCamera(),false,0,0);SwapBuffers(dc);}glFinish();
 logline("MAP SPEED fps=%.0f",300/(now()-t));
 logline("MAP CHECK PASS");
}
// Drive each kind of vehicle at a house, a lamp post, a parked car and a
// heap of rubble. Nothing may throw it backwards, and with the throttle down
// it must keep going, slowed by what it breaks.
struct Ram {float least,dist,back,after,wear;int broken;bool off;double worst;float hit,low;};
static Ram ram(int slot,V at,V dir,float speed,int ticks,const char* shot=nullptr){
 numEdits=0;replay=false;user.mode=0;clearWorld();visitStreet();consume();
 for(int i=0;i<Cars06::merseySlots;i++)Actors::states[Actors::nRoad+i].hidden=true;
 user.eye=at+V{0,1.7f,0};user.yaw=atan2f(dir.x,-dir.z);
 check(WorldTraffic::bring(slot),"No room for a test vehicle");StreetMotor::board(slot);
 check(user.mode==2&&motorChoice==Road::choices+slot,"Test driver");
 user.eye=at+V{0,1.132f,0};user.yaw=atan2f(dir.x,-dir.z);user.v=speed;tick();eventCount=0;
 Ram r={100,0,0,0,0,0,false,0,0,100};float far=0;V from=user.eye;int before=0;
 for(int i=streetFirst;i<havenFirstRow;i++)before+=removed[i]!=0;
 for(int j=0;j<ticks;j++){
  double t=now();float was=user.v;travel(1.f/60,1,0,false,false);tick();r.worst=mx(float(r.worst),float(1000*(now()-t)));Phys::blend=1;
  Render::GPU::impacts(events,eventCount,drawTime());eventCount=0;
  float d=dot(user.eye-from,dir);far=mx(far,d);r.back=mx(r.back,far-d);r.least=mn(r.least,user.v);
  if(numEdits&&r.hit<=0)r.hit=was;if(r.hit>0)r.low=mn(r.low,user.v);
  if(shot&&j==ticks*2/5){Camera c=look(from-dir*7.f+V{-dir.z,0,dir.x}*7.f+V{0,6.5f,0},user.eye+V{0,1.5f,0});c.tanHalfY=.62f;frame(c,shot);}
 }
 for(int i=streetFirst;i<havenFirstRow;i++)r.broken+=removed[i]!=0;
 r.broken-=before;r.dist=far;r.after=user.v;r.wear=wheelState.panel.wear;r.off=wheelState.panel.disabled;return r;
}
// Vehicles that were changed or made in Studio. Each is chosen from its page,
// driven flat out, driven through a house, and saved in the wreckage.
static void mapMade(){
 using namespace Menu;mapStart();funCarMode=true;int errors=0,tried=0;
 int kinds[Cars06::merseyModels+Cars06::maxMade]={},moving=0;
 for(int s=0;s<Cars06::merseySlots;s++){kinds[Cars06::slotModel[s]]++;if(WorldTraffic::role[s]<=WorldTraffic::Moving&&Cars06::slotModel[s]>=Cars06::merseyModels)++moving;}
 V door{},way{};for(U i=0;i<World::head.places;i++){int o=World::ownerAt(i);auto& p=World::parts[World::places[i].part];if(!Phys::StreetBreak::building(o)||p.rows>3500)continue;
  door=streetOrigin+World::places[i].p;door.y=0;way=-World::turned({0,0,1},World::places[i].owner>>30);break;}
 V side={-way.z,0,way.x};
 auto clean=[&]{numEdits=0;replay=false;user.mode=0;clearWorld();visitStreet();consume();for(int i=0;i<Cars06::merseySlots;i++)Actors::states[Actors::nRoad+i].hidden=true;};
 auto drive=[&](int c,V p,V dir,float v){
  user.mode=0;user.eye=p+V{0,1.7f,0};user.yaw=atan2f(dir.x,-dir.z);check(WorldTraffic::bring(c),"Room for a made vehicle");StreetMotor::board(c);
  check(user.mode==2&&motorChoice==Road::choices+c,"Made vehicle driver");user.eye=p+V{0,1.132f,0};user.yaw=atan2f(dir.x,-dir.z);user.v=v;tick();eventCount=0;};
 frame(getCamera(),"made-street");
 madePage=1;open(MAP);HavenQA::menuShot("made-page");
 for(int c=0;c<Cars06::merseyModels+Cars06::maxMade;c++){
  if(!Cars06::known[c]||(c<Cars06::merseyModels&&c!=0&&c!=7&&c<25))continue;
  ++tried;const auto& t=Coach::Street::merseyTune(Cars06::merseyFirst+c);auto& p=Coach::Street::plan(Cars06::merseyFirst+c);bool bike=Cars06::bike(Cars06::merseyFirst+c);
  user.mode=0;clearWorld();visitStreet();consume();madePage=c>=Cars06::merseyModels;open(MAP);HavenQA::clickMenu(MAP_CAR+c);bool picked=page==NONE&&user.mode==2&&motorChoice==Road::choices+c;
  // Two seconds flat out down the road, then a look from the side.
  clean();V at=streetOrigin+V{-46,0,2.1f},x={1,0,0};drive(c,at,x,0);double worst=0;float dip=0;
  for(int k=0;k<120;k++){double w=now();travel(1.f/60,1,0,false,false);tick();eventCount=0;worst=mx(float(worst),float(1000*(now()-w)));dip=mx(dip,ab(wheelState.tyres.heave));}
  float quick=user.v;V ground=user.eye-V{0,1.12f,0};char name[40];sprintf(name,"made%d",c);
  Camera cam=look(ground+x*(p.l+2.4f)+V{0,p.roof*.6f+.7f,p.l*1.1f+3.4f},ground+V{0,p.roof*.45f,0});cam.tanHalfY=.5f;frame(cam,name);
  carCab06=true;Camera seat=getCamera();sprintf(name,"cab%d",c);frame(seat,name);carCab06=false;
  float eye=seat.eye.y-ground.y;
  // Through a house, and back again from a save.
  clean();drive(c,door-way*(p.l+4)+side*.9f,way,14);V from=user.eye;float back=0,far=0;
  for(int k=0;k<200;k++){travel(1.f/60,1,0,false,false);tick();Phys::blend=1;Render::GPU::impacts(events,eventCount,drawTime());eventCount=0;float d=dot(user.eye-from,way);far=mx(far,d);back=mx(back,far-d);}
  U hash=stateHash();int ticks=simTick,count=numEdits;V stop=user.eye;save();replayStart(true,true);bool began=replay;for(int j=0;j<=ticks+1&&replay;j++){tick();eventCount=0;}
  bool same=began&&!replay&&hash==stateHash()&&count==numEdits&&motorChoice==Road::choices+c&&len(user.eye-stop)<.001f;
  bool ok=picked&&quick>1.5f&&quick<=t.limit+.5f&&(bike||far>12)&&back<.12f&&same&&dip<.6f&&eye>.3f;errors+=!ok;
  logline("MAP MADE %s %s model=%d base=%d mass=%.2f pull=%.1f after2s=%.1f house=%.1f back=%.2f end=%.1f wear=%.2f eye=%.2f picked=%d restored=%d worst=%.1fms",ok?"PASS":"FAIL",t.name,c,Cars06::modelBase[c],t.mass,t.power,quick,far,back,user.v,wheelState.panel.wear,eye,int(picked),int(same),worst);
 }
 int parked=0;for(U i=0;i<World::head.parked;i++)parked+=World::parked[i].design>=U(Cars06::merseyModels);
 logline("MAP MADE %s tried=%d errors=%d parked=%d moving=%d monsters=%d",errors||!moving?"FAIL":"PASS",tried,errors,parked,moving,kinds[Cars06::merseyModels]);
}
static void mapCars(){
 mapStart();funCarMode=true;int errors=0;
 // Two house fronts, found from the map itself.
 V door[2]={},way[2]={};int n=0;
 for(U i=0;i<World::head.places&&n<2;i++){
  int o=World::ownerAt(i);auto& p=World::parts[World::places[i].part];if(!Phys::StreetBreak::building(o)||p.rows>3500)continue;
  V f=World::turned({0,0,1},World::places[i].owner>>30);if(n&&ab(f.x)==ab(way[0].x))continue;
  door[n]=streetOrigin+World::places[i].p;door[n].y=0;way[n++]=-f;
 }
 check(n>0,"A house to drive into");
 V lamp{},lampWay{1,0,0};bool found=false;
 for(int i=streetFirst;i<havenFirstRow&&!found;i++)if((boxes[i].flags&49152u)==32768u&&boxes[i].group/100>=95001&&boxes[i].p.y>4&&ab(boxes[i].p.x-streetOrigin.x)<34&&ab(boxes[i].p.z-streetOrigin.z)<6){lamp=boxes[i].p;lamp.y=0;found=true;}
 auto say=[&](const char* name,int slot,float v,const Ram& r,float need,float floor){
  bool ok=r.back<.12f&&r.dist>=need&&r.after>=floor;errors+=!ok;
  logline("MAP RAM %s %s %s v=%.0f hit at %.1f down to %.1f went=%.1f after=%.1f back=%.2f broke=%d wear=%.2f stopped=%d worst=%.1fms",ok?"PASS":"FAIL",name,Coach::Street::merseyTune(Cars06::merseyFirst+slot).name,v,r.hit,r.low,r.dist,r.after,r.back,r.broken,r.wear,int(r.off),r.worst);
 };
 const int cars[]={0,14,7,5,19,8};
 for(int j=0;j<6;j++){
  const int c=cars[j];
  bool heavy=Road::mass(Cars06::merseyFirst+c)>4;V side={-way[0].z,0,way[0].x};float l=Coach::Street::plan(Cars06::merseyFirst+c).l;
  char name[40];sprintf(name,"ram%d",c);
  say("house",c,16,ram(c,door[0]-way[0]*(l+3)+side*.9f,way[0],16,240,name),heavy?16.f:12.f,2);
  say("house-slow",c,5,ram(c,door[0]-way[0]*(l+2)+side*.9f,way[0],5,300),heavy?13.f:9.f,2);
 }
 // Street things: a lamp post, a parked car, then each design at the house.
 for(int j=0;j<6;j++){
  const int c=cars[j];float l=Coach::Street::plan(Cars06::merseyFirst+c).l;
  if(found)say("lamp",c,14,ram(c,lamp-lampWay*(l+4),lampWay,14,90),12,6);
 }
 for(int c=0;c<Cars06::merseyModels;c++){
  float l=Coach::Street::plan(Cars06::merseyFirst+c).l;V side={-way[0].z,0,way[0].x};bool bike=c>=25;
  if(!bike)say("any",c,12,ram(c,door[0]-way[0]*(l+3)+side*.9f,way[0],12,240),9,1.5f);
 }
 // Shove a standing car down the road with everything from a hatchback to a bus.
 for(int j=0;j<6;j++){
  const int c=cars[j];numEdits=0;user.mode=0;clearWorld();visitStreet();consume();
  V at=streetOrigin+V{-30,0,2.1f},dir={1,0,0};
  for(int i=0;i<Cars06::merseySlots;i++)Actors::states[Actors::nRoad+i].hidden=true;
  auto put=[&](int slot,V p){user.mode=0;user.eye=p+V{0,1.7f,0};user.yaw=atan2f(dir.x,-dir.z);check(WorldTraffic::bring(slot),"Room for a car to shove");
   auto& a=Actors::states[Actors::nRoad+slot];a.p=p+V{0,a.p.y-streetOrigin.y,0};a.dir=dir;return Actors::nRoad+slot;};
  int other=put(1,at+dir*16.f);put(c,at);StreetMotor::board(c);
  user.eye=at+V{0,1.132f,0};user.yaw=atan2f(dir.x,-dir.z);user.v=15;tick();eventCount=0;
  float low=100,start=Actors::states[other].p.x,x0=user.eye.x;
  for(int k=0;k<150;k++){travel(1.f/60,1,0,false,false);tick();eventCount=0;low=mn(low,user.v);}
  float shoved=Actors::states[other].p.x-start;bool ok=low>4&&shoved>3&&Actors::dents[other].count>0&&user.eye.x-x0>14;errors+=!ok;
  logline("MAP SHOVE %s %s slowest=%.1f shoved=%.1f went=%.1f dents=%d",ok?"PASS":"FAIL",Coach::Street::merseyTune(Cars06::merseyFirst+c).name,low,shoved,user.eye.x-x0,Actors::dents[other].count);
 }
 // Awkward cases. In each the vehicle must keep moving under power.
 auto clean=[&]{numEdits=0;replay=false;user.mode=0;clearWorld();visitStreet();consume();for(int i=0;i<Cars06::merseySlots;i++)Actors::states[Actors::nRoad+i].hidden=true;};
 auto put=[&](int slot,V p,V dir){user.mode=0;user.eye=p+V{0,1.7f,0};user.yaw=atan2f(dir.x,-dir.z);check(WorldTraffic::bring(slot),"Room for a test car");
  auto& a=Actors::states[Actors::nRoad+slot];a.p=p+V{0,a.p.y-streetOrigin.y,0};a.dir=dir;return Actors::nRoad+slot;};
 auto drive=[&](int slot,V p,V dir,float v){put(slot,p,dir);StreetMotor::board(slot);check(motorChoice==Road::choices+slot,"Test driver");
  user.eye=p+V{0,1.132f,0};user.yaw=atan2f(dir.x,-dir.z);user.v=v;tick();eventCount=0;};
 struct Go {float went,least;int still;};
 // Longest spell, in ticks, with the wheels turning and no progress.
 auto go=[&](V dir,int ticks,float pedal,float steer){Go g={0,100,0};V from=user.eye,last=user.eye;int run=0;
  for(int k=0;k<ticks;k++){travel(1.f/60,pedal,steer,false,false);tick();Phys::blend=1;Render::GPU::impacts(events,eventCount,drawTime());eventCount=0;
   if(ab(user.v)>1&&len(user.eye-last)<.008f){if(++run>g.still)g.still=run;}else run=0;last=user.eye;g.least=mn(g.least,ab(user.v));}
  g.went=dot(user.eye-from,dir);return g;};
 auto tell=[&](const char* what,int c,const Go& g,float need,int wait){bool ok=g.went>need&&g.still<=wait;errors+=!ok;
  logline("MAP HARD %s %s %s went=%.1f slowest=%.1f held=%d ticks dents=%d lost=%d wear=%.2f stopped=%d",ok?"PASS":"FAIL",what,Coach::Street::merseyTune(Cars06::merseyFirst+c).name,g.went,g.least,g.still,wheelState.panel.count,__builtin_popcount(wheelState.panel.missing),wheelState.panel.wear,int(wheelState.panel.disabled));};
 V side={-way[0].z,0,way[0].x};
 const int few[]={0,7,8};
 for(int j=0;j<3;j++){
  const int c=few[j];float l=Coach::Street::plan(Cars06::merseyFirst+c).l;char name[40];
  // A house brought down first, then driven over.
  clean();int home=0;for(U i=0;i<World::head.places;i++)if(len(streetOrigin+World::places[i].p-door[0]-V{0,World::places[i].p.y,0})<1)home=World::ownerAt(i);
  bringDown(home);for(int k=0;k<360;k++){tick();eventCount=0;}
  drive(c,door[0]-way[0]*(l+4)+side*.9f,way[0],10);sprintf(name,"rubble%d",c);
  tell("over-a-fallen-house",c,go(way[0],100,1,0),7,30);frame(look(user.eye-way[0]*9.f+side*5.f+V{0,4.f,0},user.eye),name);
  // Three cars nose to tail.
  clean();V at=streetOrigin+V{-34,0,2.1f},x={1,0,0};put(1,at+x*13.f,x);put(2,at+x*18.6f,x);put(3,at+x*24.4f,x);
  drive(c,at,x,14);sprintf(name,"row%d",c);tell("three-parked-cars",c,go(x,150,1,0),22,3);frame(look(user.eye+V{-6.f,7.5f,8.f},user.eye+x*7.f),name);
  // A car standing against a house front.
  clean();put(1,door[0]-way[0]*1.5f+side*.9f,side);drive(c,door[0]-way[0]*(l+9)+side*.9f,way[0],12);
  tell("car-against-a-house",c,go(way[0],240,1,0),14,3);
  // What the vehicle looks like after a house.
  clean();drive(c,door[0]-way[0]*(l+4)+side*.9f,way[0],16);tell("wreck",c,go(way[0],150,1,0),14,3);go(way[0],25,0,0);sprintf(name,"wreck%d",c);frame(look(user.eye+way[0]*(l+3.5f)+side*(c==8?5.f:3.f)+V{0,c==8?2.4f:1.1f,0},user.eye+V{0,c==8?1.f:0,0}),name);
  // At a slant into the wall, steering along it.
  clean();drive(c,door[0]-way[0]*(l+3)-side*3.f,norm(way[0]+side),9);tell("slanted",c,go(norm(way[0]+side),200,1,.35f),8,6);
  // Backwards.
  clean();drive(c,door[0]-way[0]*(l+4)+side*.9f,-way[0],-3);tell("reversing",c,go(way[0],300,-1,0),9,25);
  // Two vehicles already jammed into each other.
  clean();put(1,at+x*(l+1.2f),x);drive(c,at,x,0);tell("jammed-together",c,go(x,120,1,0),8,25);
  // Side on.
  clean();put(1,at+x*14.f,{0,0,1});drive(c,at,x,16);tell("side-on",c,go(x,120,1,0),18,3);
 }
 // Save in the middle of the wreckage and play it back.
 for(int c=0;c<9;c+=8){
  float l=Coach::Street::plan(Cars06::merseyFirst+c).l;clean();put(1,door[0]-way[0]*1.5f+side*.9f,side);drive(c,door[0]-way[0]*(l+5)+side*.9f,way[0],14);go(way[0],150,1,0);
  U hash=stateHash(),lost=wheelState.panel.missing;int ticks=simTick,count=numEdits,parts=Phys::parts.n;V at=user.eye;
  save();bool sound=Save06::verify("native-check.bin",false);replayStart(true,true);bool began=replay;
  for(int j=0;j<=ticks+1&&replay;j++){tick();eventCount=0;}
  bool ok=sound&&began&&!replay&&ticks==simTick&&count==numEdits&&hash==stateHash()&&Phys::parts.n==parts&&wheelState.panel.missing==lost&&len(user.eye-at)<.001f;errors+=!ok;
  logline("MAP RESTORE %s %s edits=%d ticks=%d/%d digest=%08x/%08x parts=%d/%d lost=%x/%x",ok?"PASS":"FAIL",Coach::Street::merseyTune(Cars06::merseyFirst+c).name,count,ticks,simTick,hash,stateHash(),parts,Phys::parts.n,lost,wheelState.panel.missing);
 }
 logline("MAP CARS %s errors=%d",errors?"FAIL":"PASS",errors);
}
}
