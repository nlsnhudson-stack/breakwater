// Checks for a map drawn in Studio, and pictures of one for the editor.
namespace BellQA {
// A carriage is a vehicle, but not one of the road's.
static bool onRoad(int slot){return !Rail::mine(WorldTraffic::role[slot]);}
static void mapStart(){
 if(split)toggleSplit();
 check(mapMode,"No map is loaded");check(funCarMode,"Vehicles do not go through things on a map");visitStreet();Menu::open(Menu::NONE);
 check(user.mode==1&&user.grounded&&!Menu::page,"The map has nowhere to stand");
 logline("MAP READY name=%s rows=%d player=%.2f/%.2f/%.2f",World::head.name,streetEnd-streetFirst,user.eye.x-streetOrigin.x,user.eye.y,user.eye.z-streetOrigin.z);
 tick();Phys::blend=1;
}
// Views from map.views: name, light (0 day, 1 dusk, 2 night, 3 rain), eye, target, lens.
static void mapShots(){
 mapStart();H f=openf("map.views");if(!valid(f))fail("map.views missing");
 static char text[8000];U n=mn(7999u,U(GetFileSize(f,nullptr)));get(f,text,n);closef(f);text[n]=0;
 for(char* q=text;*q;){
  char name[40];int light;float v[7];
  if(sscanf(q,"%39s %d %f %f %f %f %f %f %f",name,&light,v,v+1,v+2,v+3,v+4,v+5,v+6)==9){
   Menu::act(light==2?Menu::NIGHT:light==1?Menu::SUNSET:Menu::DAY);Render::weather=light==3?2:0;Render::rain=light==3?1.f:0.f;user.mode=0;user.eye=local({v[0],mx(v[1],1.7f),v[2]});user.yaw=atan2f(v[3]-v[0],v[2]-v[5]);for(int k=0;k<12;k++){user.eye=local({v[0],mx(v[1],1.7f),v[2]});tick();}
   Camera c=look(local({v[0],v[1],v[2]}),local({v[3],v[4],v[5]}));c.tanHalfY=v[6];for(int k=0,most=opt("--taa")?40:6;k<most;k++){if(opt("--live")){tick();Phys::blend=1;eventCount=0;}render(c,false,0,0);SwapBuffers(dc);}frame(c,name);
   if(opt("--panes")){int shown=0;query(c.eye+c.dir*25,{25,12,25},[&](int r){const Box& b=boxes[r];if((b.flags&255)!=5||mx(b.s.x,b.s.z)<.3f||b.p.y<4||shown++>40)return;logline("PANE %s row=%d %.1f %.1f %.1f size=%.2f/%.2f/%.2f rgb=%08x owner=%u",name,r,b.p.x,b.p.y,b.p.z,b.s.x,b.s.y,b.s.z,b.rgb,b.group/100);});}
  }
  while(*q&&*q!='\n')++q;if(*q)++q;
 }
}
// Pictures taken in the middle of moving: flying, turning and driving.
static void mapRide(){
 mapStart();char name[40];
 constexpr int models[]={2,5};for(int m:models){
  clearWorld();visitStreet();consume();Flight::launch06(0,m,false);auto& a=Flight::plane;a.p=local({-900,150,500});a.yaw=2.3f;a.pitch=0;const auto q=a.orient();a.v=q.rotate({0,0,-1})*95;a.throttle=.7f;a.rpm=.7f;a.grounded=0;
  for(int inside=0;inside<2;inside++){a.cockpit=inside;third06[0]=!inside;for(int k=0;k<40;k++){keys['A']=true;tick();render(getCamera(),false,0,0);SwapBuffers(dc);eventCount=0;}keys['A']=false;sprintf(name,"ride%d-%s",m,inside?"in":"out");frame(getCamera(),name);}
 }
 for(int inside=0;inside<2;inside++){clearWorld();visitStreet();consume();user.mode=0;user.eye=local({-262,1.7f,60});user.yaw=0;check(WorldTraffic::bring(0),"Room");StreetMotor::board(0);third06[0]=!inside;carCab06=inside;
  keys['W']=true;for(int k=0;k<150;k++){keys['A']=k>120;tick();render(getCamera(),false,0,0);SwapBuffers(dc);eventCount=0;}keys['W']=keys['A']=false;sprintf(name,"ride-car%d",inside);frame(getCamera(),name);}
}
// How much the picture flickers, standing still, creeping (where nearly all of it
// is flicker and not true movement) and gliding along: what each point does between frames beyond a steady change. --level= and --lines= choose
// the settings, --shot= one view, and --keep saves pictures with the flicker in red.
static void saveTga(const char* name,const B* p,int w,int h){B head[18]={};head[2]=2;head[12]=B(w);head[13]=B(w>>8);head[14]=B(h);head[15]=B(h>>8);head[16]=24;H f=openf(name,true);put(f,head,18);put(f,p,U(w*h*3));closef(f);}
static void mapShimmer(){
 mapStart();Quality::choose(option("--level=",3));Quality::picks.lines=option("--lines=",1440);
 const int w=W&~3,bytes=w*Ht,only=option("--shot=",-1);static B* pic[3];for(auto& p:pic)p=make<B>(bytes);B* heat=make<B>(bytes*3);B* seen=make<B>(bytes*3);
 struct Look {const char* name;V at,to;int light;};
 const Look views[]={{"high-street",{-262,6,62},{-180,2,62},0},{"rooftops",{0,40,60},{-300,2,66},0},{"flying",{0,150,700},{200,20,-200},0},{"road",{0,1.7f,60},{60,2,60},0},{"night",{0,40,60},{-300,2,66},2}};
 logline("SHIMMER level=%d window=%dx%d lines=%d smoothing=%d",option("--level=",3),W,Ht,Quality::lines(),int(Render::GPU::Settle::on()));
 for(int i=0;i<5;i++)if(only<0||only==i)for(int move=0;move<3;move++){
  auto& v=views[i];Menu::act(v.light==2?Menu::NIGHT:Menu::DAY);user.mode=0;user.eye=local(v.at);for(int k=0;k<4;k++)tick();eventCount=0;memset(heat,0,bytes*3);
  double sum=0,bad=0,made=0;const V at=local(v.at),to=local(v.to),go=norm(to-at)*(move?(.03f+.002f*v.at.y)*(move==1?.07f:1.f):0);
  for(int k=0;k<40;k++){
   Camera c=look(at+go*k,to+go*k);c.tanHalfY=.6f;render(c,false,0,0);glReadPixels(0,0,w,Ht,0x1903,0x1401,pic[k%3]);if(k==39)glReadPixels(0,0,w,Ht,0x80e0,0x1401,seen);SwapBuffers(dc);if(k<22)continue;
   const B *a=pic[k%3],*b=pic[(k+2)%3],*d=pic[(k+1)%3];U s=0,big=0;for(int j=0;j<bytes;j++){const int x=int(a[j])-2*int(b[j])+int(d[j]),y=x<0?-x:x;s+=U(y);big+=y>40;if(y>24)heat[j*3+2]=B(mn(255,heat[j*3+2]+y));}sum+=s;bad+=big;made+=bytes;
  }
  logline("SHIMMER %-12s %s mean=%.3f points=%.3f%%",v.name,move?move==1?"creeping":"gliding ":"still   ",sum/made,100*bad/made);
  if(opt("--keep")){char name[70];sprintf(name,"shim-%s-%d.tga",v.name,move);saveTga(name,seen,w,Ht);for(int j=0;j<bytes*3;j++){const int q=seen[j]/3+(j%3==2?heat[j]:0);seen[j]=B(q>255?255:q);}sprintf(name,"shim-%s-%d-heat.tga",v.name,move);saveTga(name,seen,w,Ht);}
 }
 Menu::act(Menu::DAY);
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
 if(WorldTraffic::vast())return; // see traffic_checks.inc
 using namespace Actors;
 user.mode=0;user.eye=local({0,60,0});
 int first=nRoad,last=nRoad+streetCars,cars=0;
 static float went[Cars06::merseySlots];static V was[Cars06::merseySlots];static int stuck[Cars06::merseySlots],worst[Cars06::merseySlots];
 for(int i=first;i<last;i++){cars+=onRoad(i-first)&&!states[i].hidden&&states[i].committed;was[i-first]=states[i].p;}
 int hits=0,joined=0,crossed=0,onRed=0;static U lane[Cars06::merseySlots];for(int i=first;i<last;i++)lane[i-first]=states[i].light;float deep=0,jump=0,turn=0;double time=0,slow=0;
 constexpr int ticks=60*60;
 for(int t=0;t<ticks;t++){
  static V dir[Cars06::merseySlots];for(int i=first;i<last;i++)dir[i-first]=states[i].dir;
  double s=now();tick();s=1000*(now()-s);time+=s;slow=mx(float(slow),float(s));eventCount=0;
  for(int i=first;i<last;i++){
   auto& a=states[i];int k=i-first;if(a.hidden||!a.committed||!onRoad(k))continue;
   if(a.light!=lane[k]&&a.light<World::head.lanes){const auto& l=World::lanes[a.light];if(l.junction>=0&&WorldTraffic::signalled(l)&&len(a.p-was[k])<3){++crossed;if(WorldTraffic::aspect(U(l.junction),l.index>>7&1u)==0){++onRed;logline("MAP RED slot %d t=%d junction=%d group=%u speed=%.2f at %.1f %.1f from lane %u length %.1f red for %.2f",k,t,l.junction,l.index>>7&1u,a.speed,a.p.x-streetOrigin.x,a.p.z-streetOrigin.z,lane[k],halfLength(seeds[i].kind),[&]{float q=clockTime+float(U(l.junction)%7)*5.7f+(l.index>>7&1u?20.f:0.f);q-=40*float(int(q/40));return q-17.5f;}());}}}lane[k]=a.light;
   float d=len(a.p-was[k]);was[k]=a.p;
   // In a big town the ones left far behind join a road nearer the player.
   if(d>20&&World::reach>=520){++joined;check(len(a.p-user.eye)>230,"Nobody appears close by");stuck[k]=0;continue;}
   went[k]+=d;jump=mx(jump,d);turn=mx(turn,1-dot(dir[k],a.dir));
   stuck[k]=d<.001f?stuck[k]+1:0;if(stuck[k]==900)logline("MAP WAIT slot %d kind %d lane %d j=%d t=%.1f/%.1f bay=%d pull=%.2f at %.1f %.1f cause=%d by %d gap=%.2f want=%.2f",k,Cars06::design(seeds[i].kind),a.light,World::lanes[a.light].junction,a.t,World::lanes[a.light].length,a.bay,a.panic,a.p.x-streetOrigin.x,a.p.z-streetOrigin.z,WorldTraffic::why[k].cause,WorldTraffic::why[k].other,WorldTraffic::why[k].gap,WorldTraffic::why[k].pull);worst[k]=mx(worst[k],stuck[k]);
  }
  if(t%10==0)for(int i=first;i<last;i++)if(!states[i].hidden&&onRoad(i-first))for(int j=i+1;j<last;j++)if(!states[j].hidden&&onRoad(j-first)&&(states[i].committed||states[j].committed)&&sq(states[i].p-states[j].p)<400&&ab(states[i].p.y-states[j].p.y)<3){ // not one on a bridge and one under it
   float o=mapOverlap(states[i],seeds[i].kind,states[j],seeds[j].kind);
   if(o>.06f){if(!hits)logline("MAP CLASH t=%d slots %d %d by %.2f at %.1f %.1f  lanes %u/%d %u/%d t %.1f %.1f speed %.1f %.1f pull %.2f %.2f along %.2f kinds %d %d",t,i-first,j-first,o,states[i].p.x-streetOrigin.x,states[i].p.z-streetOrigin.z,states[i].light,World::lanes[states[i].light].junction,states[j].light,World::lanes[states[j].light].junction,states[i].t,states[j].t,states[i].speed,states[j].speed,states[i].panic,states[j].panic,dot(states[i].dir,states[j].dir),Cars06::design(seeds[i].kind),Cars06::design(seeds[j].kind));++hits;deep=mx(deep,o);}
  }
 }
 float least=1e9f,sum=0;int wait=0;
 for(int i=first;i<last;i++)if(!states[i].hidden&&states[i].committed&&onRoad(i-first)){least=mn(least,went[i-first]);sum+=went[i-first];wait=mx(wait,worst[i-first]);}
 logline("MAP LIGHTS poles=%u crossed=%d on_red=%d",World::signalCount,crossed,onRed);check(onRed*20<=crossed,"Drivers go through red lights");
 logline("MAP TRAFFIC cars=%d mean=%.0fm least=%.0fm longest_wait=%.1fs clashes=%d deepest=%.2f step=%.2fm turn=%.4f tick=%.2f/%.2fms joined=%d",cars,sum/mx(1,float(cars)),least,wait/60.f,hits,deep,jump,turn,time/ticks,slow,joined);
 check(cars==int(World::head.traffic),"Every vehicle is on the road");
 if(cars){check(!hits,"Traffic runs into itself");check(least>60,"Traffic gets stuck");check(jump<.4f&&turn<.02f,"Traffic jumps");}
}
// The pages a player sees, clicked as a player would, and a save that comes
// back. Nothing on them may lead to the old towns.
static void mapMenus(){
 using namespace Menu;check(mapIdentity()==worldHash&&worldHash&&worldHash!=streetHash,"A map knows itself");
 auto names=mapSave();check(names.bin[0]=='M'&&names.bin[3]=='-',"A map has its own save file");
 open(HOME);MenuQA::menuShot("map-home");paint();
 for(int i=0;i<Menu::count;i++){int b=list[i].id;check(b==GO||b==LOAD||b==FULL||b==GUIDE||b==OPTIONS||b==EXIT||b==TOGGLE||b==MENU_HANGAR||b==MENU_GARAGE||b==MENU_HARBOUR||b==MENU_AIRPORT||(b>=DAY&&b<=NIGHT),"An old town on the start page");}
 MenuQA::clickMenu(GO);check(page==NONE&&user.mode==1,"Play this map");
 open(PAUSE);MenuQA::menuShot("map-pause");
 open(MAP);MenuQA::menuShot("map-travel");open(KIT);MenuQA::menuShot("map-kit");open(WHEEL);MenuQA::menuShot("map-wheel");open(NONE);
 for(int c=0;c<Cars06::merseyModels;c++){
  user.mode=0;clearWorld();visitStreet();consume();open(MAP);MenuQA::clickMenu(MAP_CAR+c);
  check(page==NONE&&user.mode==2&&motorChoice==Road::choices+c,"Get into every vehicle");
 }
 for(int c=0;c<Flight::count;c++)if(Flight::offered(c)){
  user.mode=0;clearWorld();visitStreet();consume();open(KIT);MenuQA::clickMenu(FLY+c);bool up=Flight::aboard(0);V a=Flight::aboard(0)?Flight::aboard(0)->p:V{};
  for(int k=0;k<60;k++){tick();eventCount=0;}
  V b=up?Flight::aboard(0)->p:V{};logline("MAP FLY %s up=%d at %.0f %.0f %.0f then %.0f %.0f %.0f street=%d",Flight::name(c),int(up),a.x,a.y,a.z-streetOrigin.z,b.x,b.y,b.z-streetOrigin.z,int(true));
  if(c==2)BellQA::frame(getCamera(),"map-fly");if(Flight::active())Flight::leave();
 }
 user.mode=0;clearWorld();visitStreet();consume();
 int before=numEdits;V p{},in{0,0,1};for(U i=0;i<World::head.places;i++)if(Phys::StreetBreak::building(World::ownerAt(i))){p=streetOrigin+World::places[i].p+V{0,1.4f,0};in=-World::turned({0,0,1},World::places[i].owner>>30);break;}
 execute({simTick,0,p,in,1.6f},true);
 for(int k=0;k<20;k++){tick();eventCount=0;}
 U hash=stateHash();int count=numEdits;act(SAVE);clearWorld();numEdits=0;visitStreet();act(LOAD);
 for(int k=0;k<20000&&replay;k++){tick();eventCount=0;}
 logline("MAP SAVED cuts=%d>%d>%d hash=%08x/%08x replay=%d at %.1f %.1f %.1f",before,count,numEdits,hash,stateHash(),int(replay),p.x-streetOrigin.x,p.y,p.z-streetOrigin.z);
 check((count>before||p.y==0)&&numEdits==count&&stateHash()==hash,"A saved map comes back");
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
struct Ram {float least,dist,back,after,wear;int broken;bool off;double worst;float hit,low,body,engine;int parts;float leap;};
// How much of the bodywork is still there, by volume.
static float bodyLeft(int type){
 float whole=0,left=0;
 auto size=[](const Coach::Block06& b){return b.h.x*b.h.y*b.h.z;};
 for(int z=0;z<20;z++){auto& a=Coach::shells[type].zone[z];for(int i=0;i<a.n;i++)whole+=size(a.v[i]);if(wheelState.panel.missing&(1u<<z))continue;auto& b=Coach::Street::live(type).zone[z];for(int i=0;i<b.n;i++)left+=size(b.v[i]);}
 return whole>0?left/whole:1;
}
static Ram ram(int slot,V at,V dir,float speed,int ticks,const char* shot=nullptr){
 numEdits=0;replay=false;user.mode=0;clearWorld();visitStreet();consume();
 for(int i=0;i<Cars06::merseySlots;i++)Actors::states[Actors::nRoad+i].hidden=true;
 user.eye=at+V{0,1.7f,0};user.yaw=atan2f(dir.x,-dir.z);
 check(WorldTraffic::bring(slot),"No room for a test vehicle");StreetMotor::board(slot);
 check(user.mode==2&&motorChoice==Road::choices+slot,"Test driver");
 user.eye=at+V{0,1.132f,0};user.yaw=atan2f(dir.x,-dir.z);user.v=speed;tick();eventCount=0;
 Ram r={100,0,0,0,0,0,false,0,0,100};float far=0;V from=user.eye;int before=0;
 for(int i=streetFirst;i<streetEnd;i++)before+=removed[i]!=0;
 for(int j=0;j<ticks;j++){
  double t=now();float was=user.v;travel(1.f/60,1,0,false,false);tick();r.worst=mx(float(r.worst),float(1000*(now()-t)));Phys::blend=1;
  Render::GPU::impacts(events,eventCount,drawTime());eventCount=0;
  float d=dot(user.eye-from,dir);far=mx(far,d);r.back=mx(r.back,far-d);r.least=mn(r.least,user.v);
  r.leap=mx(r.leap,user.eye.y-from.y);
  if(numEdits&&r.hit<=0)r.hit=was;if(r.hit>0)r.low=mn(r.low,user.v);
  if(shot&&j==ticks*2/5){Camera c=look(from-dir*7.f+V{-dir.z,0,dir.x}*7.f+V{0,6.5f,0},user.eye+V{0,1.5f,0});c.tanHalfY=.62f;frame(c,shot);}
 }
 if(shot){V f=forward(user.yaw);Camera c=look(user.eye+f*(Coach::Street::plan(Cars06::merseyFirst+slot).l+2.4f)+V{-f.z,0,f.x}*2.6f+V{0,.7f,0},user.eye-V{0,.35f,0});c.tanHalfY=.5f;char name[60];sprintf(name,"%s-after",shot);frame(c,name);}
 for(int i=streetFirst;i<streetEnd;i++)r.broken+=removed[i]!=0;
 r.broken-=before;r.dist=far;r.after=user.v;r.wear=wheelState.panel.wear;r.off=wheelState.panel.disabled;
 {int type=Coach::streetType(Cars06::merseyFirst+slot);r.body=bodyLeft(type);r.engine=CarCuts::past[type].engine;r.parts=__builtin_popcount(wheelState.panel.missing);}
 return r;
}
// A ramp and a strip of debris for a car that stays put. See Ride::road.
static float roadGone,roadFrom;
static float rampRoad(V p){float x=roadGone+p.x-roadFrom;return x>6&&x<13?mn(1.3f,(x-6)*.2f):0;}
static float debrisRoad(V p){float x=roadGone+p.x-roadFrom;if(x<3)return 0;x-=3;int i=int(x/1.3f);x-=1.3f*i;return x<.32f?.07f+.05f*(i*7%5):0;}
// Every aircraft in the air: it holds level, turns both ways, its cabin can be
// walked and its seats are where they were drawn. Then the fighter's weapons.
static void mapPlanes(){
 using namespace Flight;mapStart();const V over=streetOrigin+World::middle+V{0,420,0};char name[40];int bad=0;auto test=[&](bool ok,const char* what){if(!ok){++bad;logline("FAIL %s",what);}return ok;};
 auto fly=[&](int t){for(int k=0;k<t;k++){tick();eventCount=0;}Phys::blend=1;};
 for(int c=0;c<count;c++)if(offered(c)){
  user.mode=0;clearWorld();visitStreet();consume();launch06(0,c,false);auto& a=plane;if(!test(active()&&a.model==c,"Every aircraft takes off"))continue;
  a.p=over;a.yaw=.6f;a.v=forward(.6f)*speed(c);a.gear=a.gearDown=0;a.throttle=.8f;const float high=a.p.y;fly(180);
  logline("PLANE %s level=%.1f speed=%.0f of %.0f pitch=%.2f bank=%.2f points=%d",Flight::name(c),a.p.y-high,len(a.v),speed(c),a.pitch,a.bank,fleet[c].n);
  test(ab(a.p.y-high)<60&&!a.crashed&&len(a.v)>speed(c)*.5f,"An aircraft left alone flies level");
  float way[2];for(int s=0;s<2;s++){a.bank=0;a.bankStick=s?1:-1;const float was=a.yaw;for(int k=0;k<90;k++){a.bankStick=s?1:-1;fly(1);}a.bankStick=0;way[s]=a.yaw-was;if(s==1){auto q=a.orient();Camera v=look(a.p+q.rotate(V{length(c)*.75f,length(c)*.3f,-length(c)*.85f}),a.p);v.tanHalfY=.55f;sprintf(name,"plane%d-turn",c);frame(v,name);}fly(80);}
  test(way[0]*way[1]<0&&ab(way[0])>.05f,"An aircraft turns the way it is asked");
  a.pitch=a.bank=0;a.cockpit=1;a.viewYaw=a.viewPitch=0;fly(1);sprintf(name,"plane%d-deck",c);frame(Flight::view(0),name);
  a.viewYaw=.7f;a.viewPitch=-.5f;sprintf(name,"plane%d-side",c);frame(Flight::view(0),name);a.cockpit=0;a.viewYaw=a.viewPitch=0;fly(1);sprintf(name,"plane%d-chase",c);frame(Flight::view(0),name);
  if(!test(enter(0),"The cabin can be entered"))continue;auto& w=a.walkers[0];w.yaw=0;w.pitch=-.12f;w.local.z=mx(cabinEnd[c]-2.2f,cabin[c].z0+.3f);fly(1);sprintf(name,"plane%d-cabin",c);frame(Flight::view(0),name);
  w.yaw=3.14159f;w.local.z=mn(cabin[c].z0+2.2f,cabinEnd[c]-.2f);fly(1);sprintf(name,"plane%d-aft",c);frame(Flight::view(0),name);
  if(c==7){w.local={1.05f,.4f,-20};w.yaw=3.5f;fly(1);frame(Flight::view(0),"plane7-upper");w.local={0,-2.4f,8.4f};w.yaw=3.14159f;w.pitch=.1f;fly(1);frame(Flight::view(0),"plane7-stairs");}
  // Down the aisle from one end to the other without being pushed out of it.
  w.local={0,cabin[c].floor,cabinEnd[c]-(single[c]?.2f:1.6f)};w.yaw=0;w.pitch=0;const float from=w.local.z;for(int k=0;k<200;k++){walk(0,1,0,0,0);fly(1);}
  logline("PLANE %s walked %.1f inside=%d x=%.2f",Flight::name(c),from-w.local.z,w.inside,w.local.x);test(w.inside&&!w.outside&&from-w.local.z>(single[c]?3:4),"The aisle is clear");
 }
 // The fighter: a missile at a building, a missile at another plane, the cannon.
 if(offered(5)){
  V at{};float best=0;for(U i=0;i<World::head.places;i++)if(Phys::StreetBreak::building(World::ownerAt(i))){V p=streetOrigin+World::places[i].p;V n;float down=160;if(ray(p+V{0,150,0},{0,-1,0},down,n)<0)continue;float h=150-down;if(h>best&&h<60){best=h;at=p+V{0,h-.6f,0};}}
  user.mode=0;clearWorld();visitStreet();consume();launch06(0,5,false);auto& a=plane;a.gear=a.gearDown=0;
  logline("PLANE target at %.0f %.0f %.0f",at.x-streetOrigin.x,at.y,at.z-streetOrigin.z);V d=norm(V{.8f,.16f,.6f});a.p=at+d*620;V f=-d;a.yaw=atan2f(f.x,-f.z);a.pitch=atan2f(f.y,len(V{f.x,0,f.z}));a.bank=0;a.v=f*speed(5);
  const int before=numEdits;weapons(a,0,false,true);for(auto& r:Arsenal::rockets)if(r.live){logline("PLANE missile aim %.1f m off, lock %d",len(r.aim-at),r.target);r.target=-1;at=r.aim;}int j=Arsenal::railJoint(a,0);test(Systems::lost(a,U(j)),"The missile has left its rail");fly(24);{auto q=a.orient();Camera v=look(a.p+q.rotate(V{9,4,16}),a.p+f*40);v.tanHalfY=.6f;frame(v,"plane5-missile");}
  a.p=at+d*620+V{0,160,0};a.pitch=0;a.v=V{f.x,0,f.z}*speed(5);int t=0;while(t<600&&numEdits==before){fly(1);++t;}{V h=Arsenal::blasts[(Arsenal::blastAt+11)%12].p;logline("PLANE missile struck %.1f m from its mark",len(h-at));for(int k=0;k<45;k++)tick();Phys::blend=1;frame(look(h+V{d.x*45,14,d.z*45},h),"plane5-strike");eventCount=0;}
  logline("PLANE missile hit after %d ticks edits=%d rails=%d",t,numEdits-before,int(Systems::lost(a,U(j))));test(numEdits>before&&len(Arsenal::blasts[(Arsenal::blastAt+11)%12].p-at)<16,"A missile hits what it was aimed at");
  fly(220);test(!Systems::lost(a,U(j)),"The rail is loaded again");
  a.p=over;a.pitch=a.bank=0;a.yaw=0;a.v=forward(0)*speed(5);State b=a;b.model=6;b.p=a.p+V{40,20,-600};b.pilot=0;b.v=forward(.2f)*90;for(auto& k:b.spar){k={};k.health=k.area=k.moment=1;k.reach=span(6)*.5f;}second=b;
  const int hits=second.impacts;weapons(a,0,false,true);t=0;while(t<500&&second.impacts==hits&&!second.tears&&!second.crashed){fly(1);++t;}logline("PLANE missile at Concorde ticks=%d impacts=%d tears=%d crashed=%d",t,second.impacts,second.tears,second.crashed);
  test(second.impacts>hits||second.tears||second.crashed,"A missile follows another plane");fly(3);frame(look(second.p+V{60,20,60},second.p),"plane5-air");second={};
  user.mode=0;clearWorld();visitStreet();consume();launch06(0,5,false);a.p=at+d*420;a.yaw=atan2f(f.x,-f.z);a.pitch=atan2f(f.y,len(V{f.x,0,f.z}));a.bank=0;a.v=f*speed(5)*.6f;a.gear=a.gearDown=0;const int cuts=numEdits;double t0=now();
  for(int k=0;k<70;k++){weapons(a,0,true,false);fly(1);if(k==30)frame(Flight::view(0),"plane5-cannon");}logline("PLANE cannon edits=%d worst avg %.2fms",numEdits-cuts,1000*(now()-t0)/70);test(numEdits>cuts,"The cannon marks a building");
 }
 if(bad)fail("The aircraft are not right");logline("MAP PLANES DONE");
}
#include "deck_checks.inc"
#include "harm_checks.inc"
#include "bump_checks.inc"
#include "crew_checks.inc"
#include "loose_checks.inc"
#include "cling_checks.inc"
#include "wreck_checks.inc"
#include "scene_checks.inc"
#include "town_checks.inc"
#include "tail_checks.inc"
#include "plane_hole_checks.inc"
#include "plane_people_checks.inc"
#include "clip_checks.inc"
#include "things_checks.inc"
#include "wing_checks.inc"
#include "exit_checks.inc"
#include "rest_checks.inc"
// Flies aircraft into buildings: head on, low into a terrace and with one wing
// tip. It says how far each gets, what it loses and what a tick costs.
// --crash=N does one, --crash-shots takes pictures.
struct CrashRun {const char* name;int model;V at;float yaw,pitch,side,bank,ratio,back;};
static void mapCrash(){
 using namespace Flight;mapStart();char name[60];
 static const CrashRun runs[]={
  {"a320-tower",2,{263,92,60},0,0,0,0,1},{"a380-tower",7,{263,92,60},0,0,0,0,1},{"concorde-tower",6,{263,92,60},0,0,0,0,1},
  {"jet-tower",1,{263,92,60},0,0,0,0,1},{"f35-tower",5,{263,92,60},0,0,0,0,1},{"a320-offices",2,{457,16,-6},-1.5708f,0,0,0,1},
  {"a380-offices",7,{457,18,-6},-1.5708f,0,0,0,1},{"jet-offices",1,{457,16,-6},-1.5708f,0,0,0,1},
  {"a320-terrace",2,{2300,1,2417},3.14159f,-.1f,0,0,1},{"jet-terrace",1,{2300,0,2417},3.14159f,-.1f,0,0,1},{"a380-terrace",7,{2300,2,2417},3.14159f,-.1f,0,0,1},
  {"a320-tip",2,{263,92,60},0,0,32.f,0,1},{"a380-tip",7,{263,92,60},0,0,-52.f,0,1},{"jet-tip",1,{263,92,60},0,0,-25.f,0,1},{"concorde-tip",6,{263,92,60},0,0,28.f,0,1},{"f35-tip",5,{263,92,60},0,0,22.f,0,1},
  {"a320-halfwing",2,{263,92,60},0,0,26.f,0,1},{"a320-slow",2,{263,92,60},0,0,0,0,.45f},
  {"a320-noseup",2,{263,92,60},0,.30f,0,0,.8f},{"f35-noseup",5,{263,92,60},0,.35f,0,0,.7f},{"a380-crawl",7,{263,92,60},0,.12f,0,0,.30f},{"jet-crawl",1,{263,92,60},0,.12f,0,0,.28f},{"concorde-noseup",6,{263,92,60},0,.25f,0,0,.7f,150},
  {"a320-keep",2,{16,12,-2945},0,0,0,0,1},{"a380-keep",7,{16,12,-2945},0,0,0,0,1},{"jet-keep",1,{16,12,-2945},0,0,0,0,1}};
 static float reach[32],jerk[32],cost[32];for(int i=0;i<32;i++)reach[i]=jerk[i]=cost[i]=0;
 const int only=option("--crash=",-1),n=int(sizeof runs/sizeof *runs);const bool shots=opt("--crash-shots");
 for(int i=0;i<n;i++){
  if(only>=0&&i!=only)continue;auto& r=runs[i];if(!offered(r.model))continue;
  user.mode=0;clearWorld();visitStreet();consume();launch06(0,r.model,false);auto& a=plane;V f=forward(r.yaw,r.pitch),right=norm(cross(f,V{0,1,0})),goal=streetOrigin+r.at+right*r.side;if(i>=23)goal.y+=level({goal.x,200,goal.z},300);
  a.p=goal-f*((r.back>0?r.back:speed(r.model)*r.ratio*1.6f+20)+length(r.model)*.5f);a.yaw=r.yaw;a.pitch=r.pitch;a.bank=r.bank;a.v=f*(speed(r.model)*r.ratio);a.gear=a.gearDown=0;a.throttle=.8f;
  Plough::tunnelMass=Plough::tunnelSize=0;int hit=-1;float rose=0,hop=0,gap=-1;V high{};double total=0,worst=0,first=0;float last=0;V where{},went=f;float was=0;const int edits=numEdits;int at=0;
  auto photo=[&](int k){if(!shots)return;Phys::blend=1;V c=where+went*(k>60?14.f:4.f);const float w=mx(span(r.model),40)*(k>200?1.5f:1.15f);const float face=opt("--crash-back")?-1.f:1.f;Camera v=look(c-right*w*(r.side>0?-.95f:.95f)-went*(w*.75f*face)+V{0,w*.35f,0},c-V{0,k>200?w*.35f:0.f,0});v.tanHalfY=.62f;sprintf(name,"crash-%s-%03d",r.name,k);BellQA::frame(v,name);};
  for(int k=0;k<620&&(hit<0||at<420);k++){
   if(hit<0){last=was=len(a.v);where=a.p;went=norm(a.v);}user.mode=0;Flight::view(0);
   const double t=now();tick();const double ms=1000*(now()-t);if(shots){Phys::blend=1;Render::GPU::impacts(events,eventCount,drawTime());}eventCount=0;
   if(hit<0&&(a.impacts||a.crashed||a.cutCount))hit=k;
   if(hit<0)continue;
   if(hit==k){V n;gap=14;const V nose=where+went*-Plough::tip(r.model);if(!Live::ray(nose-went*6.f,went,gap,n,&a))gap=26;gap-=6;}
   // Rising with hardly any way on it is climbing the wall.
   if(hit==k)rose=hop=0,high=a.p;else if(k-hit<400){const V d=a.p-high;if(d.y>0&&d.y>(mx(0,went.y)+.5f)*__builtin_sqrtf(d.x*d.x+d.z*d.z)){if(a.impactTick&&a.p.y<Flight::length(a.model)*.5f+6)hop+=d.y;else rose+=d.y;}high=a.p;}
   if(opt("--crash-view")&&(k-hit==1||k-hit==15||k-hit==45||k-hit==120||k-hit==300)){Phys::blend=1;user.mode=0;Camera c=Flight::view(0);char label[60];sprintf(label,"%s-view%03d",r.name,k-hit);frame(c,label);
    if(k-hit==1){const float w=mx(9.f,span(r.model)*.3f);const V nose=where+went*-Plough::tip(r.model);Camera s=look(nose+right*w+V{0,w*.25f,0},nose);s.tanHalfY=.6f;sprintf(label,"%s-nose",r.name);frame(s,label);}eventCount=0;}
   {const float v=len(a.v);if(k-hit<60&&!a.impactTick)jerk[i]=mx(jerk[i],(last-v)/mx(30,was));last=v;}
   at=k-hit;total+=ms;worst=mx(worst,ms);if(at<60)first+=ms;
   if(at==120)reach[i]=dot(a.p-where,went);
   if(at==4||at==12||at==30||at==75||at==180||at==419)photo(at);
   if(at==6||at==15||at==30||at==60||at==120||at==240||at==419)
    logline("CRASH %s +%d went=%.1f side=%.1f drop=%.1f speed=%.0f/%.0f crashed=%d wings=%.2f/%.2f tail=%d snapped=%d tears=%d edits=%d bodies=%d",r.name,at,dot(a.p-where,went),dot(a.p-where,right),where.y-a.p.y,len(a.v),was,a.crashed,a.piece[2].away?0.f:a.spar[2].reach/(span(r.model)*.5f),a.piece[3].away?0.f:a.spar[3].reach/(span(r.model)*.5f),!a.piece[1].away,a.snapped,a.tears,numEdits-edits,Phys::bodies.n);
  }
  logline("CRASH %s hit=%d edits=%d first second %.2f ms, all %.2f ms, worst %.1f ms, hardest %.2f",r.name,hit,numEdits-edits,first/60,total/mx(1,at),worst,jerk[i]);cost[i]=float(worst);
  logline("CRASH %s building density %.2f t/m3 over %.0f m3",r.name,Plough::tunnelMass/mx(1,Plough::tunnelSize),Plough::tunnelSize);
  logline("CRASH %s nose to wall at the hit %.2f m, one tick of flight %.2f m, climbed the wall %.2f m, rolled or bounced up %.2f m",r.name,gap,was/60,rose,hop);
  // Nothing stops an aircraft dead, and no crash holds the game up.
  if(!shots){check(hit>=0,"The aircraft reaches the building");check(jerk[i]<.34f||jerk[i]*mx(30,was)<11,"No building is a brick wall"); // a crawl may simply come to rest
   check(cost[i]<70,"A crash keeps the game moving");check(rose<1.5f,"No aircraft climbs the building it hits");check(hop<3.2f,"No wreck bounces off the ground");}
  if(!shots&&(i==0||only>=0)){U hash=stateHash();const int ticks=simTick,count=numEdits;save();replayStart(true,true);const bool began=replay;for(int j=0;j<=ticks+1&&replay;j++){tick();eventCount=0;}logline("CRASH %s replay began=%d same=%d edits=%d/%d",r.name,began,hash==stateHash(),count,numEdits);check(began&&hash==stateHash(),"A crash plays back the same");}
 }
 if(only<0){check(reach[1]>reach[0]&&reach[0]>reach[3],"A heavier aircraft goes further in");check(reach[2]>reach[0]&&reach[0]>reach[17],"A faster aircraft goes further in");}
 logline("MAP CRASH DONE");
}
// The people of the map: that they are where they belong, get about without
// walking into things, run when something goes off, and cost next to nothing.
// --people=N does one place, --people-shots takes pictures.
static void mapPeople(){
 namespace C=Live::Crowd;namespace F_=Figures;mapStart();char name[60];
 if(opt("--routines")){
  namespace R=C::Routine;
  clearWorld();visitStreet();consume();user.mode=0;C::survey();C::clearAll();
  bool ok=R::size>0&&R::targets[0][1]>=0&&R::targets[0][0]>=0;
  if(!ok){logline("MAP PEOPLE FAIL missing pilot roster");return;}
  const int home=R::targets[0][0],office=R::targets[0][1];
  auto& desk=C::places[office];auto& seat=C::places[home];
  namespace Clock=Render::DayClock;
  Clock::jump(0);
  if(opt("--guards")){
   int pairs=0,valid=0;
   for(int i=0;i<C::placeN;i++){
    auto& a=C::places[i];if(a.pose!=C::Guard||!a.address)continue;
    for(int j=R::head[(a.address-1)>>16];j>=0;j=C::places[j].next){
     auto& b=C::places[j];if(i>=j||b.pose!=C::Guard||ab(len(a.p-b.p)-7.88f)>.03f)continue;
     ++pairs;V p,q;if(!C::fits(a,p)||!C::fits(b,q))continue;
     if(++valid>1)continue;
     if(opt("--people-shots")){
      for(int k=R::head[(a.address-1)>>16];k>=0;k=C::places[k].next){
       auto& work=C::places[k];if(!R::desk(work)||work.p.y-a.p.y>8||!R::active(work,10))continue;
       const V dir=C::aim(work.dir*(6.2831853f/256)),side={dir.z,0,-dir.x};
       user.eye=work.p-dir*1.75f+side*1.6f+V{0,1.15f,0};camera=look(user.eye,work.p+V{0,.55f,0});camera.tanHalfY=.57f;
       for(int n=0;n<20;n++)tick();
       BellQA::frame(camera,"shift-floor");C::clearAll();break;
      }
     }
     auto mid=(p+q)*.5f;auto f=C::aim(a.dir*(6.2831853f/256));
     user.eye=mid+f*3.2f+V{0,1.65f,0};camera=look(user.eye,mid+V{0,1,0});camera.tanHalfY=.85f;
     for(int k=0;k<20;k++)tick();
     int on=0;for(int k=0;k<C::count;k++)on+=C::souls[k].post==i||C::souls[k].post==j;
     logline("SHIFT guards on duty %d",on);ok=ok&&on==2;
     if(opt("--people-shots")){
      BellQA::frame(camera,"gate-duty");
      for(int preset=0;preset<3;preset++){
       Clock::jump(preset);Camera sky=look(mid+V{0,75,-100},mid+V{0,35,0});
       BellQA::frame(sky,preset==0?"shift-day":preset==1?"shift-dusk":"shift-night");
      }
      Clock::jump(0);
     }
    }
   }
   logline("SHIFT gates %d clear %d",pairs,valid);ok=ok&&pairs&&pairs==valid;C::clearAll();
  }
  for(int i=0;i<Clock::period;i++)Clock::step();
  ok=ok&&Clock::hour()==10&&Render::daylight==1;
  user.eye=desk.p+V{0,1.3f,-20};camera=look(user.eye,desk.p+V{0,15,0});
  for(int i=0;i<18;i++)tick();
  int workers=0,night=0,possible=0,live=0,dupes=0;float bottom=1e5f,top=-1e5f;
  for(int i=R::head[(desk.address-1)>>16];i>=0;i=C::places[i].next){
   auto& p=C::places[i];if(!R::desk(p))continue;
   ++possible;workers+=R::active(p,10);night+=R::active(p,22);
  }
  for(int i=0;i<C::count;i++){
   auto& s=C::souls[i];if(s.post<0||!R::desk(C::places[s.post]))continue;
   for(int j=0;j<i;j++)dupes+=s.key==C::souls[j].key;
   ++live;bottom=mn(bottom,s.p.y);top=mx(top,s.p.y);
  }
  logline("SHIFT desks %d day %d night %d live %d span %.1f duplicate %d",possible,workers,night,live,top-bottom,dupes);
  ok=ok&&workers>night&&live>6&&top-bottom>9&&!dupes;
  for(int j=0;j<R::size;j++){
   const int pause=R::targets[j][2],work=R::targets[j][1];if(!R::shifts[j].where[2])continue;
   if(pause<0||work<0){ok=false;continue;}
   auto& start=C::places[work];
   C::clearAll();user.eye=start.p+V{0,1,2};camera=look(user.eye,start.p);
   auto& worker=*C::born(start.p,{1,0,0},start.key,start.wear);worker.resident=B(j+1);C::settle(worker,start,work);
   for(int leg=0;leg<2;leg++){
    Clock::set((R::shifts[j].lunch+leg)*Clock::perHour);R::daily();
    int n=0;for(;n<1800&&worker.state==C::Going;n++){
     ++simTick;C::looks=44;C::live(worker);C::Paths::run();
    }
    const int goal=leg?work:pause;
    const bool reached=worker.state==C::AtPost&&worker.post==goal;
    logline("SHIFT lunch %d leg %d reached %d state %d distance %.2f ticks %d",j,leg,int(reached),int(worker.state),len(worker.p-C::places[goal].p),n);
    ok=ok&&reached;if(!reached)break;
   }
  }
  if(opt("--commute")){
   C::clearAll();Clock::jump(2);user.eye=desk.p+V{0,1,2};
   auto& worker=*C::born(desk.p,{1,0,0},desk.key,desk.wear);
   worker.resident=1;C::settle(worker,desk,office);
   for(int n=0;n<18000;n++){
    ++simTick;Live::Doors::step();user.eye=worker.p+V{0,1,2};C::looks=44;
    if(n%24==0)R::daily();
    C::live(worker);C::Paths::run();
    if(worker.state==C::AtPost&&worker.post==home)break;
    if(n%900==0){
     if(worker.state==C::Gaze||worker.stuck){
      V p=worker.p+V{0,1.04f,0};int rows=0;
      query(p,{.6f,.66f,.6f},[&](int i){auto& b=boxes[i];V d=b.p-p,h=b.s*.5f;
       if(rows>=5||ab(d.y)>h.y+.66f||ab(d.x)>h.x+.45f||ab(d.z)>h.z+.45f)return;
       logline("SHIFT near %.2f %.2f %.2f half %.2f %.2f %.2f door %d",d.x,d.y,d.z,h.x,h.y,h.z,int(::Doors::owns(i)));++rows;
      });
     }
     V corner=worker.goal;int held=C::Paths::held(worker);
     if(held>=0&&worker.corner<C::Paths::route_[held].n)corner=C::Paths::route_[held].p[worker.corner];
     logline("SHIFT commute %d state %d p %.2f %.2f %.2f left %.2f corner %.2f %.2f doors %d ask %d held %d stuck %d barred %d best %.1f nodes %d",n,int(worker.state),worker.p.x,worker.p.y,worker.p.z,len(worker.p-seat.p),corner.x,corner.z,Live::numEdits,int(worker.ask),held,int(worker.stuck),int(worker.barredFrom),C::Paths::job.best,C::Paths::nodeN);
    }
   }
   ok=ok&&worker.state==C::AtPost&&worker.post==home;
  }
  C::clearAll();Clock::jump(2);user.eye=seat.p+V{0,1,2};camera=look(user.eye,seat.p);
  C::manage();int who=-1;
  for(int i=0;i<C::count;i++)if(C::souls[i].post==home)who=i;
  if(who<0){logline("MAP PEOPLE FAIL empty pilot seat %.1f %.1f %.1f",seat.p.x,seat.p.y,seat.p.z);return;}
  auto& s=C::souls[who];int wall=-1;float nearest=8.f;
  query(seat.p,V{8,2,8},[&](int row){
   const Box b=boxes[row];if(b.group/100!=70000+((seat.address-1)>>16)||removed[row]||::Doors::owns(row)||b.s.y<1.1f||mx(b.s.x,b.s.z)<.85f)return;
   V hit=Phys::least(b.p+b.s*.5f,Phys::most(b.p-b.s*.5f,seat.p));float d=len(hit-seat.p);
   if(d<nearest&&!C::obscured(seat.p+V{0,.72f,0},hit)){wall=row;nearest=d;}
  });
  if(wall<0){logline("MAP PEOPLE FAIL no living room wall");return;}
  removed[wall]=1;edited(wall);R::changedRooms();const U first=s.alert;
  for(int i=0;i<20;i++){++simTick;C::live(s);}
  ok=ok&&seat.unsafe&&first&&s.state!=C::AtPost&&!R::active(seat,22)&&seat.key==desk.key;
  logline("SHIFT wall %.2f unsafe %d alert %u state %d home %u work %u",nearest,int(seat.unsafe),first,int(s.state),seat.key,desk.key);
  const V origin=s.p;
  for(int i=0;i<360;i++){++simTick;C::looks=44;C::live(s);C::Paths::run();}
  logline("SHIFT escape state %d moved %.2f post %d",int(s.state),len(origin-s.p),s.post);
  ok=ok&&s.post!=home&&s.state!=C::AtPost;
  namespace Transit=Live::Transit06;
  Clock::set(Clock::period-1);R::missing[0]=true;Transit::remember();
  H file=openf("shift-check.tmp",true);bool saved=valid(file)&&Transit::write(file);if(valid(file))closef(file);
  Clock::step();ok=ok&&Clock::hour()==0&&Render::daylight==0;
  seat.unsafe=false;R::missing[0]=false;memset(R::records,0,sizeof R::records);
  file=openf("shift-check.tmp");saved=saved&&valid(file)&&Transit::read(file);if(valid(file))closef(file);
  if(saved)Transit::restore();
  logline("SHIFT save %d time %d injury %d displacement %d",int(saved),Clock::ticks,int(R::missing[0]),int(seat.unsafe));
  ok=ok&&saved&&Clock::ticks==Clock::period-1&&R::missing[0]&&seat.unsafe;
  removed[wall]=0;edited(wall);logline("MAP PEOPLE %s routines",ok?"PASS":"FAIL");return;
 }
 struct Spot {const char* name;V p,to;bool bang;};
 static const Spot spots[]={
  {"harrowby",{-2244,1.7f,-2612},{-2270,1,-2640},true},{"station",{-957,1.7f,10},{-957,2,40},false},{"market",{2641,1.7f,-2580},{2650,1,-2612},true},
  {"museum",{-126,1.7f,30},{-100,2,-10},false},{"shops",{-262,1.7f,58},{-230,2,71},true},{"hospital",{-465,1.7f,530},{-440,2,556},false},
  {"school",{2030,1.7f,2360},{2040,2,2389},false},{"offices",{205,1.7f,20},{262,6,50},true},{"suburb",{3431,1.7f,850},{3440,2,900},false},{"depot",{453,1.7f,-985},{440,2,-1010},false}};
 const int only=option("--people=",-1),n=int(sizeof spots/sizeof *spots);const bool shots=opt("--people-shots");int busiest=0;
 static const char* titles[]={"stroll","post","going","startled","flee","cower","gaze","fall","down","rise","hands","attend","leave","board","crawl"};
 for(int i=0;i<n;i++){
  if(only>=0&&i!=only)continue;auto& q=spots[i];clearWorld();visitStreet();consume();user.mode=0;V eye=streetOrigin+q.p,to=streetOrigin+q.to;const float g=floorY(eye+V{0,6,0},12);if(g>-900)eye.y=g+1.7f;user.eye=eye;V f=norm(to-eye);user.yaw=atan2f(-f.z,f.x);user.pitch=0;
  auto tell=[&](const char* when){int s[C::states]={};int in=0,wall=0;for(int k=0;k<C::count;k++){auto& a=C::souls[k];++s[a.state];in+=!a.open;if(a.state!=C::AtPost&&a.state!=C::Down&&a.state!=C::Rise&&overlap(a.p+V{0,1.04f,0},{.13f,.66f,.13f})){++wall;int row=-1;query(a.p+V{0,1.04f,0},{.2f,.66f,.2f},[&](int r){const Box& b=boxes[r];const V d=b.p-a.p-V{0,1.04f,0},h=b.s*.5f+V{.2f,.66f,.2f};if(!Terrain::ignore(r)&&ab(d.x)<h.x&&ab(d.y)<h.y&&ab(d.z)<h.z)row=r;});const Box b=boxes[row<0?0:row];logline("PEOPLE wall: %s at %.2f %.2f %.2f, row %d of %u at %.2f %.2f %.2f size %.2f %.2f %.2f flags %x",titles[a.state],a.p.x-streetOrigin.x,a.p.y,a.p.z-streetOrigin.z,row,b.group,b.p.x-streetOrigin.x,b.p.y,b.p.z-streetOrigin.z,b.s.x,b.s.y,b.s.z,b.flags);}}char b[300];int at=0;for(int k=0;k<C::states;k++)if(s[k])at+=sprintf(b+at," %s=%d",titles[k],s[k]);b[at]=0;logline("PEOPLE %s %s all=%d indoors=%d in_walls=%d%s",q.name,when,C::count,in,wall,b);return wall;};
  auto photo=[&](const char* tag,Camera v){if(!shots)return;Phys::blend=1;v.tanHalfY=.62f;sprintf(name,"people-%s-%s",q.name,tag);BellQA::frame(v,name);};
  auto run=[&](int ticks){for(int k=0;k<ticks;k++){user.eye=eye;tick();if(shots)Render::GPU::impacts(events,eventCount,drawTime());eventCount=0;}};
  if(opt("--people-faces")){
   F_::refreshFaces();
   camera=look(eye,to);run(20);Phys::blend=1;
   const V ahead=C::level(to-eye),right={-ahead.z,0,ahead.x};
   const F_::Mood moods[]={F_::Calm,F_::Scared,F_::Hurt,F_::Shocked,F_::Cross,F_::Sad,F_::Happy,F_::Laughing};
   for(int row=0;row<8;row++)for(int group=0;group<2;group++){
    C::count=0;
    for(int j=0;j<3;j++){
     const int h=3*group+j;const U seed=F_::portraits[h].seed;
     auto* s=C::born(eye+ahead*2+right*((j-1)*.435f)-V{0,1.67f,0},-ahead,h,F_::Civilian);
     s->seed=seed;s->look=F_::dress(seed,F_::Civilian);s->look.tall=1;
     check((s->look.kit&F_::bit(F_::Piece(F_::HeadA+h)))!=0,"Studio head matches the game");
     if(opt("--faces-side"))s->f=norm(-ahead+right*.88f);
     s->state=C::AtPost;s->pose=C::Stand;s->drawn=Actors::clockTime;
     // Freeze the start of the crowd's transition for a reproducible close-up.
     s->fade=0;s->from=F_::Stance{};F_::feel(s->from,moods[row],1,seed);s->now=s->from;
    }
    Camera v=look(eye,eye+ahead);v.tanHalfY=.18f;sprintf(name,"faces-%d-%d",row,group);BellQA::frame(v,name);
   }
   logline("MAP PEOPLE PASS faces");return;
  }
  if(opt("--people-poses")){if(opt("--late"))Menu::act(Menu::NIGHT); // everything anybody does, in rows, seen from the front and from one side
   camera=look(eye,to);run(20);const V ahead=C::level(to-eye),right={-ahead.z,0,ahead.x};static const C::State states_[]={C::AtPost,C::Stroll,C::Flee,C::Cower,C::Startled,C::Surrender,C::Fall,C::Down,C::Down,C::Down,C::Rise,C::Rise};
   for(int side=0;side<2;side++){C::count=0;for(int k=0;k<C::poses+11;k++){const int row=k/12,col=k%12;V p=eye+ahead*(4.6f+row*2.3f)+right*((col-5.5f)*1.05f+(row&1)*.5f);p.y=floorY(p+V{0,1,0},4);auto* s=C::born(p,side?right:-ahead,Phys::mix(k*77u+5u),k==C::Drive?F_::Civilian:k==C::Toil||k==C::Spray?F_::Fire:k==C::Hold||k==C::Guard?F_::Police:k==C::Cook?F_::Chef:F_::Civilian);if(!s)break;s->state=C::AtPost;s->pose=C::Stand;s->seat=.46f;s->drawn=-9;s->was=s->p;
     if(k<C::poses){s->pose=B(k);C::carry(*s);}else{const int j=k-C::poses+1;s->state=states_[j];s->since=simTick-30;if(s->state==C::Stroll||s->state==C::Flee){s->pace=j==1?1.3f:4;s->stride=2;}s->tilt=j==7?.3f:j==8?.6f:j==9?1:j==10?.7f:.35f;if(s->state==C::Fall)s->p.y+=.5f,s->was=s->p;}}
    Phys::blend=1;for(int half=0;half<2;half++){Camera v=look(eye+V{0,1.1f,0}+right*(half?2.7f:-2.7f)+ahead*.6f,eye+ahead*7.5f+right*(half?3.f:-3.f)-V{0,1.1f,0});v.tanHalfY=.42f;sprintf(name,"people-poses-%d",side*2+half);BellQA::frame(v,name);}}
   logline("MAP PEOPLE PASS poses");return;}
  if(opt("--parade")){camera=look(eye,to);run(20);photo("a",look(eye,to));for(int k=0;k<8;k++){Camera v=look(eye-V{0,.05f,0},eye-V{0,k<6?.06f:.5f,0}+C::aim(C::yawOf(C::level(to-eye))+(k<6?.62f-k*.25f:k==6?.4f:-.4f)));Phys::blend=1;v.tanHalfY=k<6?.115f:.30f;sprintf(name,"people-near-%d",k);BellQA::frame(v,name);}logline("MAP PEOPLE PASS parade");return;}
  camera=look(eye,to);run(100);const int first=C::count;tell("start");photo("a",look(eye,to));photo("b",look(eye,eye*2-to));
  if(opt("--people-who")){
   // One close picture of everybody with a job, wherever there is room to stand back.
   static bool done[Figures::jobs][C::poses];static int shot=0;
   for(int k=0;k<C::count&&shot<60;k++){
    auto& a=C::souls[k];if(a.state!=C::AtPost||done[a.job][a.pose])continue;const V c=a.p+V{0,1.0f,0};V from{};float far=1.5f;
    for(int j=-3;j<4;j++){const V d=C::aim(C::yawOf(a.f)+j*.5f);V n;float r=5;const bool met=::ray(c+V{0,.45f,0},d,r,n)!=-1;const float l=mn(3.4f,(met?r:5)-.3f);if(l>far){far=l;from=c+V{0,.45f,0}+d*l;}}
    if(far<1.7f)continue;done[a.job][a.pose]=true;user.eye=eye;Phys::blend=1;Camera v=look(from,c-V{0,.1f,0});v.tanHalfY=.62f;sprintf(name,"who-%02d-%d-%d",shot++,a.job,a.pose);BellQA::frame(v,name);
    if(opt("--people-cars"))for(int j=0;j<Actors::nRoad+Actors::streetCars;j++){auto& o=Actors::states[j];if(!o.hidden&&len(o.p-a.p)<6)logline("NEAR %s car %d of %d kind=%d parked=%d at %.1f %.1f",name,j,Actors::nRoad,Actors::seeds[j].kind,o.parked,o.p.x-streetOrigin.x,o.p.z-streetOrigin.z);}
   }
   continue;
  }
  C::spent=0;C::worst=0;for(auto& x:C::share)x=0;run(480);const int walls=tell("after 8s");const float each=float(C::spent/480),peak=C::worst;photo("c",look(eye+V{0,6,0},to));busiest=mx(busiest,first);
  logline("PEOPLE %s cost=%.3fms worst=%.2fms who=%.3f hazards=%.3f moving=%.3f",q.name,each,peak,C::share[0]/480,C::share[1]/480,C::share[2]/480);
  if(!shots){check(walls<=2,"People keep out of the walls");check(each<1.2f,"People cost next to nothing");}
  if(!q.bang||C::count<8)continue;
  // Something goes off in the middle of them. Whoever has run indoors is safe, however near the door.
  V at={};float best=1e9f;for(int k=0;k<C::count;k++){auto& a=C::souls[k];if(!a.open||a.state==C::AtPost)continue;const float d=len(a.p-(eye+f*24));if(d<best){best=d;at=a.p+V{2.2f,.6f,1.f};}}
  static V was[C::most];static U keys[C::most];int m=0;for(int k=0;k<C::count;k++)if(len(C::souls[k].p-at)<45&&C::souls[k].open){was[m]=C::souls[k].p;keys[m++]=C::souls[k].key;}
  Arsenal::explode(at,{0,1,0},3.2f,0);run(24);tell("blast");photo("d",look(eye+V{0,3,0},at));run(70);tell("1.5s");photo("e",look(eye+V{0,3,0},at));run(330);tell("7s");photo("f",look(eye+V{0,5,0},at));
  int moved=0,there=0;for(int j=0;j<m;j++)for(int k=0;k<C::count;k++)if(C::souls[k].key==keys[j]){++there;auto& a=C::souls[k];moved+=a.state==C::Down||a.state==C::Cower||a.state==C::Gaze||a.state==C::Attend||(a.state==C::Flee&&!a.open)||len(a.p-at)>len(was[j]-at)+4;}
  logline("PEOPLE %s near the blast=%d still about=%d got away or down=%d",q.name,m,there,moved);if(!shots)check(m<4||moved>=there*.7f,"People run from an explosion");
  run(1500);tell("32s");photo("g",look(eye+V{0,3,0},at));
  if(!shots&&(only>=0||i==0)){U hash=stateHash();const int ticks=simTick,count=numEdits;save();replayStart(true,true);const bool began=replay;for(int j=0;j<=ticks+1&&replay;j++){tick();eventCount=0;}logline("PEOPLE replay began=%d same=%d edits=%d/%d",began,int(stateHash()==hash),numEdits,count);check(began&&stateHash()==hash,"People never change a replay");}
 }
 if(only<0)check(busiest>60,"The busiest place is full of people");logline("MAP PEOPLE PASS busiest=%d",busiest);
}
// Every lane on the map, end to end: is there anything standing in it, or no road?
static void mapLanes(){
 namespace T=Live::WorldTraffic;mapStart();int bad=0,looked=0;
 for(U i=0;i<World::head.lanes;i++){auto& l=World::lanes[i];int n=0;float first=-1,last=0;for(float t=.2f;t<l.length;t+=1.4f){++looked;if(T::blocked(int(i),t,2.9f,.98f)){++n;if(n<9){const T::At q=T::sample(int(i),t+1.15f);const V f=norm(V{q.f.x,0,q.f.z}),r={-f.z,0,f.x};int told=0;query(q.p+V{0,1.6f,0},{1.7f,1.25f,1.7f},[&](int k){if(told>1||removed[k])return;auto& b=boxes[k];const V d=b.p-q.p;const float s=dot(d,r),x=dot(d,f),hs=.5f*(b.s.x*ab(r.x)+b.s.z*ab(r.z)),hx=.5f*(b.s.x*ab(f.x)+b.s.z*ab(f.z));if(ab(s)-hs>1.0f||ab(x)-hx>1.2f||b.p.y+b.s.y*.5f<q.p.y+.35f)return;++told;logline("  lane %u at %.1f %.1f: side=%.2f+-%.2f up=%.2f..%.2f size %.2f %.2f %.2f rgb=%06x flags=%x group=%u",i,q.p.x-streetOrigin.x,q.p.z-streetOrigin.z,s,hs,b.p.y-b.s.y*.5f-q.p.y,b.p.y+b.s.y*.5f-q.p.y,b.s.x,b.s.y,b.s.z,b.rgb,b.flags,b.group);});if(!told)logline("  lane %u at %.1f %.1f: nothing, floor=%.2f road=%.2f",i,q.p.x-streetOrigin.x,q.p.z-streetOrigin.z,groundY(q.p+V{0,.5f,0},1.2f),q.p.y);}if(first<0)first=t;last=t;}}
  if(!n)continue;++bad;const V a=T::spotAt(int(i),first+1.15f)-streetOrigin,b=T::spotAt(int(i),last+1.15f)-streetOrigin;logline("LANE %u junction=%d speed=%.1f length=%.1f blocked=%d from %.1f %.1f to %.1f %.1f y=%.2f floor=%.2f",i,l.junction,l.speed,l.length,n,a.x,a.z,b.x,b.z,a.y,groundY(streetOrigin+a+V{0,.5f,0},1.2f));}
 logline("MAP LANES looked=%d blocked=%d of %u",looked,bad,World::head.lanes);
}
// The emergency services: they drive there, close the road, see to the hurt and
// the fire, and go home again, while the rest of the traffic finds a way round.
// --rescue=N does one place, --rescue-shots takes pictures.
static void mapRescue(){
 namespace C=Live::Crowd;namespace E=Live::Emergency;namespace T=Live::WorldTraffic;mapStart();char name[60];
 struct Spot {const char* name;V p,to;};
 static const Spot spots[]={{"harrowby",{-2244,1.7f,-2612},{-2270,1,-2640}},{"shops",{-262,1.7f,58},{-230,2,71}},{"offices",{205,1.7f,20},{262,6,50}},{"suburb",{3431,1.7f,850},{3440,2,900}},{"market",{2641,1.7f,-2580},{2650,1,-2612}}};
 const int only=option("--rescue=",-1),n=int(sizeof spots/sizeof *spots);const bool shots=opt("--rescue-shots");if(opt("--late"))Menu::act(Menu::NIGHT);
 static const char* stages[]={"off","driving","turning","standing","home"};
 for(int i=0;i<n;i++){
  if(only>=0&&i!=only)continue;auto& q=spots[i];clearWorld();visitStreet();consume();user.mode=0;V eye=streetOrigin+q.p,to=streetOrigin+q.to;const float g=floorY(eye+V{0,6,0},12);if(g>-900)eye.y=g+1.7f;const V f=norm(to-eye);user.eye=eye;user.yaw=atan2f(-f.z,f.x);user.pitch=0;camera=look(eye,to);
  auto run=[&](int ticks){for(int k=0;k<ticks;k++){user.eye=eye;tick();if(shots)Render::GPU::impacts(events,eventCount,drawTime());eventCount=0;}};
  auto photo=[&](const char* tag,V from,V at,float wide=.62f){if(!shots)return;Phys::blend=1;Camera v=look(from,at);v.tanHalfY=wide;sprintf(name,"rescue-%s-%s",q.name,tag);BellQA::frame(v,name);};
  auto car=[&](const T::Unit& u)->Actors::State*{const int s=u.stage?T::flow[u.flow].slot:-1;return s<0?nullptr:Actors::states+Actors::nRoad+s;};
  run(100);E::answered=E::arrived=E::loaded=E::left_=E::lost=0;C::healed=0;const int flows=T::flows;
  // In the road, among whoever is about.
  V at=eye+f*22;float best=1e9f;for(U k=0;k<World::head.lanes;k++){auto& l=World::lanes[k];if(l.junction>=0||l.length<26)continue;for(float t=2;t<l.length;t+=2){const V p=T::spotAt(int(k),t);const float d=len(p-(eye+f*24))+(len(p-eye)<11?50:0);if(d<best){best=d;at=p;}}}
  int crowd=0;for(int k=0;k<C::count;k++)crowd+=len(C::souls[k].p-at)<30;
  for(int k=0;k<3;k++)Arsenal::explode(at+V{k*1.5f,.6f,k*1.f},{0,1,0},2.6f,0);
  // A few of them badly.
  for(int j=0,m=0;j<C::count&&m<3;j++){auto& a=C::souls[j];if(a.state!=C::Down&&a.open&&a.state!=C::AtPost&&len(a.p-at)<34&&ab(a.p.y-at.y)<2){C::throwDown(a,{0,1,0},9);++m;}}
  const V back=eye+V{0,7,0};const U born=simTick;int first=0,taped=0,crew=0,waters=0;double spent=0;float worst=0;bool walked=false,drove=false,rode=false;
  for(int k=0;k<60*270;k++){
   const double z=now();run(1);const float ms=float(1000*(now()-z));spent+=ms;worst=mx(worst,ms);
   const int s=k/60;int there=0;for(auto& u:T::units)there+=u.stage==T::Standing;if(there&&!first)first=s;
   int people=0,wet=0;for(int j=0;j<C::count;j++){auto& a=C::souls[j];people+=a.unit&&a.part!=E::Gone;wet+=a.unit&&a.part==E::Nozzle&&a.water>.8f;}crew=mx(crew,people);waters=mx(waters,wet);if(!taped&&T::cordonN)taped=s;
   if(k%600==0){char b[400];int m=0;b[0]=0;for(auto& u:T::units)if(u.stage){auto* a=car(u);auto& g_=T::flow[u.flow];const V p=a?a->p:g_.p;m+=sprintf(b+m," [%s%d %s %.0fm%s v=%.0f]",u.design==Cars06::Police?"police":u.design==Cars06::Ambulance?"medic":"fire",u.side,stages[u.stage],len(p-at),a?"":"*",a?a->speed:g_.speed);}int down=0;for(int j=0;j<C::count;j++)down+=C::souls[j].state==C::Down;logline("RESCUE %s %ds crew=%d water=%d props=%d down=%d healed=%d loaded=%d%s",q.name,s,people,wet,E::propN,down,C::healed,E::loaded,b);}
   // Pictures when there is something to see.
   if(shots)for(auto& u:T::units){auto* a=car(u);if(a&&u.stage==T::Driving&&u.still==90&&len(a->p-at)<90){char tag[20];sprintf(tag,"stuck%d",int(&u-T::units));photo(tag,a->p-a->dir*11+V{0,7.f,0},a->p+a->dir*9);}}
   if(!drove)for(auto& u:T::units){auto* a=car(u);if(u.stage==T::Driving&&a&&len(a->p-at)<85&&a->speed>8){const V r={-a->dir.z,0,a->dir.x};photo("a",a->p+a->dir*13-r*3.f+V{0,1.8f,0},a->p+V{0,1.1f,0});drove=true;break;}}
   if(k==60*75)photo("b",back,at);if(k==60*78)for(auto& u:T::units){auto* a=car(u);if(a&&u.stage==T::Standing&&u.design==Cars06::Police){const V out=C::level(a->p-at),r={-out.z,0,out.x};photo(u.side?"c":"d",a->p+out*13+r*2.f+V{0,2.0f,0},at+V{0,1,0});}}
   if(k==60*80)for(auto& u:T::units){auto* a=car(u);if(a&&u.stage==T::Standing&&u.design==Cars06::FireEngine&&!u.side){const V r={-a->dir.z,0,a->dir.x};photo("e",a->p+a->dir*15+r*7.f+V{0,3.4f,0},a->p+a->dir*3.f+V{0,1,0});}}
   if(!walked)for(int j=0;j<C::count;j++){auto& s_=C::souls[j];if(s_.part==E::Bearer&&s_.near&&s_.pace>.5f&&simTick-s_.since>120){const V r={-s_.lead.z,0,s_.lead.x};photo("f",s_.p+r*3.6f+s_.lead*1.6f+V{0,1.7f,0},s_.p-s_.lead*1.2f+V{0,.9f,0});walked=true;break;}}
   if(!rode&&E::left_>1){photo("g",back,at);rode=true;}
   if(opt("--rescue-save")&&k==60*75){ // saved with everybody at work, then played on from there
    int there=0;for(auto& u:T::units)there+=u.stage==T::Standing;const U hash=stateHash();const int ticks=simTick;save();replayStart(true,true);const bool began=replay;for(int j=0;j<=ticks+1&&replay;j++){tick();eventCount=0;}
    int out=0;for(auto& u:T::units)out+=u.stage!=0;const bool same=stateHash()==hash;run(1);int left=0;for(int s=Cars06::merseyModels;s<Cars06::merseySlots;s++){auto& a=Actors::states[Actors::nRoad+s];const int d=Cars06::slotModel[s];left+=T::role[s]<=T::Moving&&!Rail::mine(T::role[s])&&!a.hidden&&!a.committed&&T::whole(s)&&(d==Cars06::Police||d==Cars06::Ambulance||d==Cars06::FireEngine);}
    run(600);logline("RESCUE saved with %d there: began=%d same=%d units=%d left standing=%d tapes=%d props=%d flows=%d",there,began,same,out,left,T::cordonN,E::propN,T::flows);check(there>1&&began&&same&&!left&&T::flows==flows,"A game saved during a callout loads clean");break;}
   bool busy=false;for(auto& c:E::calls)busy|=c.on;if(k>60*60&&!busy)break;
  }
  if(opt("--rescue-save"))continue;
  const float took=(simTick-born)/60.f;run(600);int stuck=0,moving=0;for(int j=0;j<Actors::streetCars;j++){auto& a=Actors::states[Actors::nRoad+j];if(a.hidden||!a.committed)continue;moving+=a.speed>1;stuck+=a.speed<.1f;}
  int shut=0;for(U k=0;k<World::head.lanes;k++){int on=0;for(int j=0;j<T::callsMost;j++)on|=(E::calls[j].on&&!E::calls[j].closing)<<j;shut+=T::shutLane&&(T::shutLane[k]&~on);} // a second call may still be going on
  int atWork=0,tapes=0;for(auto& u:T::units)atWork+=u.stage&&E::calls[u.scene].on;for(int j=0;j<T::cordonN;j++)tapes+=!E::calls[T::cordons[j].scene].on;
  logline("RESCUE %s near=%d sent=%d arrived=%d first=%ds taped=%ds crew=%d water=%d healed=%d loaded=%d left=%d lost=%d took=%.0fs after: moving=%d still=%d shut=%d tapes=%d flows=%d/%d tick=%.2f/%.1fms",q.name,crowd,E::answered,E::arrived,first,taped,crew,waters,C::healed,E::loaded,E::left_,E::lost,took,moving,stuck,shut,T::cordonN,flows,T::flows,spent/(took*60),worst);
  if(!shots){check(E::arrived>=3,"The emergency services arrive");check(crew>=6&&taped,"The crews get to work and close the road");check(E::left_>=E::arrived-1-E::lost-atWork,"They go home again");check(!shut&&!tapes&&flows==T::flows,"The road opens again");}
 }
 logline("MAP RESCUE PASS");
}
// Two whole days at the airport: every jet lands, stops at its own gate, leaves
// again and takes off, and every plane left standing can be got into.
static void mapAir(){
 using namespace Flight;mapStart();int n=0;while(n<int(World::air.jets)&&!Airline::passes(n))++n;check(n>0,"The map has jets that fly");
 user.mode=0;user.eye=streetOrigin+V{World::air.x,1.7f,World::air.z+260};
 static float gate[4],rest[4],spin[4],low[4];static int stays[4];for(int i=0;i<4;i++){gate[i]=low[i]=1e9f;rest[i]=spin[i]=0;stays[i]=0;}
 const int ticks=int(World::air.period*120);double time=now();
 for(int t=0;t<ticks;t++){
  static float was[4];for(int i=0;i<n;i++)was[i]=Airline::live.jets[i].yaw;user.mode=0;tick();eventCount=0;
  for(int i=0;i<n;i++){auto& a=Airline::live.jets[i];float d=a.yaw-was[i];d=ab(atan2f(sinf(d),cosf(d)));if(t)spin[i]=mx(spin[i],d*60);
   if(a.p.y<9&&len(a.v)<.05f){rest[i]+=1/60.f;if(ab(a.p.z-streetOrigin.z-World::air.z)>120)++stays[i];}
   for(int j=i+1;j<n;j++)low[i]=mn(low[i],len(a.p-Airline::live.jets[j].p));}
 }
 int ups=0,downs=0;for(int i=0;i<n;i++){auto& r=Airline::live.route[i];ups+=r.departures;downs+=r.landings;
  logline("MAP JET %d model=%d landed=%d left=%d waits=%d missed=%d lost=%d still=%.0fs at_gate=%.0fs turn=%.2f nearest=%.0f",i,Airline::live.jets[i].model,r.landings,r.departures,r.waits,r.missed,int(r.released),rest[i],stays[i]/60.f,spin[i],low[i]);
  check(r.landings>0&&r.departures>0&&!r.released,"Every jet lands and leaves");check(stays[i]>60*60,"Every jet stops at its gate");}
 logline("MAP AIRPORT up=%d down=%d tick=%.2fms",ups,downs,1000*(now()-time)/ticks);
 for(U i=0;i<World::air.stands;i++){
  user.mode=0;clearWorld();visitStreet();consume();auto& s=World::stands[i];user.mode=0;user.eye=streetOrigin+s.p+V{0,1.7f,0};bool in=climbIn();
  for(int k=0;k<30;k++){tick();eventCount=0;}auto* a=aboard(0);logline("MAP STAND %u model=%u in=%d moved=%.2f high=%.2f",i,s.model,int(in&&a),a?len(a->p-streetOrigin-s.p):-1.f,a?a->p.y-s.p.y:0);
  check(in&&a&&a->model==Flight::inService(int(s.model))&&!a->crashed,"A standing plane can be flown");if(active())leave();
 }
 logline("MAP AIR DONE");
}
// The railway: a clear line with a floor all the way, a platform at every door,
// trains that call at every stop, and a ride on each kind of train.
static void mapRail(){
 using namespace Rail;mapStart();check(count>0,"The map has trains");int bad=0;
 auto where=[&](const char* what,V p){if(++bad<16)logline("MAP RAIL ERROR %s at %.1f %.1f %.1f",what,p.x-streetOrigin.x,p.y,p.z-streetOrigin.z);};
 for(int k=0;k<count;k++){auto& t=World::trains[k];auto& l=lineOf(k);if(k&&World::trains[k-1].line==t.line)continue;
  for(float s=2;s<l.length-2;s+=2){const V p=at(l,s);if(floorY(p+V{0,.5f,0},1.7f)<p.y-1.1f)where("no floor",p);const V top=p+V{0,t.kind?1.75f:2.2f,0},h={1.f,t.kind?1.f:1.4f,1.f};if(overlap(top,h))where("something on the line",p);}
  const float w=Coach::Street::plan(merseyFirst+slots[k][0]).w;
  for(U i=0;i<l.stops;i++)for(int c=0;c<int(t.cars);c++)for(int e=-1;e<2;e+=2){const float s=stopOf(k,int(i)).s+span(k)*.5f-pitch(k)*c+e*doorOf(k);const V p=at(l,s),f=norm(at(l,s+.5f)-at(l,s-.5f)),q=p+V{-f.z,0,f.x}*(float(stopOf(k,int(i)).side)*(w+.62f));const float y=footing(q+V{0,floorOf(k)+.45f,0},1.4f);
   if(ab(y-p.y-floorOf(k))>.16f)where("no platform at a door",q);else if(overlap(V{q.x,y+.93f,q.z},{.25f,.86f,.25f}))where("a door is blocked",q);}
  logline("MAP LINE %u length=%.0f stops=%u closed=%u first=%s",t.line,l.length,l.stops,l.closed,stopOf(k,0).name);
 }
 // Twelve minutes of trains.
 static int calls[most];static U seen[most];static float held[most],fast[most];static bool stood[most];double time=now();const int ticks=60*720;
 for(int j=0;j<ticks;j++){user.mode=0;Rail::step(1/60.f);++simTick;
  for(int k=0;k<count;k++){auto& a=Actors::states[Actors::nRoad+slots[k][0]];const bool at=a.cruise>0;if(at&&!stood[k]){calls[k]++;seen[k]|=1u<<target(a.bay);}stood[k]=at;if(!at&&ab(a.speed)<.05f)held[k]+=1/60.f;fast[k]=mx(fast[k],ab(a.speed));}}
 for(int k=0;k<count;k++){logline("MAP TRAIN %d line=%u kind=%u calls=%d stops=%x/%u waited=%.1fs top=%.1f",k,World::trains[k].line,World::trains[k].kind,calls[k],seen[k],lineOf(k).stops,held[k],fast[k]);check(calls[k]>2&&seen[k]==(1u<<lineOf(k).stops)-1&&held[k]<20,"Every train calls at every stop");}
 logline("MAP RAIL tick=%.3fms",1000*(now()-time)/ticks);
 // One ride on each kind.
 for(int kind=0;kind<2;kind++)for(int k=0;k<count;k++){if(int(World::trains[k].kind)!=kind)continue;
  auto& a=Actors::states[Actors::nRoad+slots[k][0]];auto turn=[&](){tick();eventCount=0;Phys::blend=1;};
  auto shot=[&](const char* n,int c,float along,float out,float up,float tan){auto& v=Actors::states[Actors::nRoad+slots[k][c]];const int side=stopOf(k,target(a.bay)).side*(c&&c+1==int(World::trains[k].cars)?-1:1);const V r={-v.dir.z*side,0,v.dir.x*side};Camera cam=look(v.p+v.dir*along+r*out+V{0,up,0},v.p-v.dir*4.f+V{0,floorOf(k)+1.f,0});cam.tanHalfY=tan;char name[40];sprintf(name,"rail-%s-%d",n,kind);frame(cam,name);};
  int j=0;user.mode=0;user.eye=a.p+V{0,6,0};for(;j<60*200&&!open(k);j++)turn();check(open(k),"A train opens its doors");
  const int c=1,stop=target(a.bay);auto& v=Actors::states[Actors::nRoad+slots[k][c]];const int side=stopOf(k,stop).side*(c+1==int(World::trains[k].cars)?-1:1);const float w=Coach::Street::plan(merseyFirst+slots[k][c]).w;const V r={-v.dir.z*side,0,v.dir.x*side};
  shot("stop",0,11,5.2f,3.f,.75f);shot("near",0,-1.5f,2.9f,2.6f,.9f);
  const V door=v.p+v.dir*doorOf(k);V p=door+r*(w+1.5f);p.y=footing(p+V{0,floorOf(k)+.6f,0},1.6f)+1.696f;user.eye=p;user.mode=1;user.grounded=true;user.v=user.vy=0;user.yaw=atan2f(-r.x,r.z);turn();
  check(user.mode==1&&ab(user.eye.y-p.y)<.1f,"Standing on the platform");for(j=0;j<60&&!rider.on;j++){user.eye=user.eye-r*.04f;turn();}
  check(rider.on&&rider.train==k&&rider.car==c,"Walking in through an open door");rider.z*=.2f;
  for(j=0;j<60*200&&open(k);j++)turn();for(j=0;j<240;j++)turn();check(rider.on&&ab(a.speed)>1,"Carried off by the train");{Camera cam=getCamera();frame(cam,kind?"rail-ride-1":"rail-ride-0");}
  const V from=user.eye;for(;j<60*300&&!open(k);j++)turn();check(rider.on&&open(k)&&len(user.eye-from)>60,"Carried to the next stop");
  const int now=target(a.bay);rider.x=doorOf(k);const int out=stopOf(k,now).side*(c+1==int(World::trains[k].cars)?-1:1);check(leave(float(out))&&user.mode==1,"Out onto the platform");for(j=0;j<40;j++)turn();
  logline("MAP RIDE kind=%d from=%s to=%s y=%.2f grounded=%d",kind,stopOf(k,stop).name,stopOf(k,now).name,user.eye.y,int(user.grounded));check(user.grounded&&user.mode==1,"Standing after the ride");
  {V eye=user.eye;user.mode=0;shot("there",int(World::trains[k].cars)-1,3,3.2f,2.7f,.85f);user.eye=eye;}
  break;
 }
 logline("MAP RAIL %s errors=%d",bad?"FAIL":"PASS",bad);
}
// Passengers: some wait, some get on, some get off, and after a wreck they climb out.
static void mapFares(){
 using namespace Rail;namespace P=Live::Fares;namespace C=Live::Crowd;mapStart();int bad=0;auto want=[&](bool ok,const char* what){logline("  %s %s",ok?"PASS":"FAIL",what);bad+=!ok;};
 for(int kind=0;kind<2;kind++){int k=0;while(k<count&&int(World::trains[k].kind)!=kind)k++;if(k>=count)continue;
  user.mode=0;clearWorld();visitStreet();consume();user.mode=0;auto& a=carOf(k);auto& l=lineOf(k);const int stop=l.closed?1:int(l.stops)/2;const V mid=at(l,stopOf(k,stop).s),f=norm(at(l,stopOf(k,stop).s+1)-mid),r=V{-f.z,0,f.x}*float(stopOf(k,stop).side);
  a.t=mark(k,stop)-(kind?120:200);if(l.closed&&a.t<0)a.t+=l.length;a.bay=aim(k,a.t,1);a.cruise=0;a.speed=0;halted[k]=0;Rail::pose(k);user.eye=mid+r*4.2f+V{0,floorOf(k)+1.7f,0}-f*13.f;P::boarded=P::alighted=P::escaped=0;
  int waiting=0,most_=0,riding=0,j=0;double worst=0,sum=0;auto turn=[&](){user.mode=0;const double w=now();P::step();const double ms=1000*(now()-w);worst=mx(worst,ms);sum+=ms;tick();eventCount=0;Phys::blend=1;};
  auto pic=[&](const char* n,V from,V to,float tan){char name[40];sprintf(name,"fares-%s-%d",n,kind);Camera cam=look(from,to);cam.tanHalfY=tan;frame(cam,name);};
  for(;j<60*12;j++)turn();for(int i=0;i<C::count;i++)waiting+=C::souls[i].part==78;pic("wait",user.eye,mid+r*2.6f+V{0,floorOf(k)+1.f,0}+f*4.f,.7f);
  for(;j<60*120&&!open(k);j++)turn();want(open(k),"A train comes in");int step_=0;for(;j<60*200&&open(k);j++,step_++){turn();most_=mx(most_,P::moverN);if(step_==110||step_==260||step_==430){char n[16];sprintf(n,"stop%d",step_);const V d=carAt(k,1).p+carAt(k,1).dir*doorOf(k);pic(n,d+r*4.6f+f*3.2f+V{0,floorOf(k)+1.9f,0},d+V{0,floorOf(k)+.9f,0},.75f);}}
  for(int i=0;i<240;i++)turn();for(int c=0;c<int(World::trains[k].cars);c++)for(auto& q:P::fares[k][c])riding+=q.how==1;const int c=1,id=Actors::nRoad+slots[k][c];
  pic("ride",inside(id,{-reach(k)+1.2f,floorOf(k)+1.62f,.2f}),inside(id,{reach(k),floorOf(k)+.9f,0}),.75f);pic("seat",inside(id,{-1.9f,floorOf(k)+1.62f,.3f}),inside(id,{.8f,floorOf(k)+.6f,-1.3f}),.75f);
  logline("FARES kind=%d waiting=%d on=%d off=%d walking=%d riding=%d drawn=%d step=%.3fms worst=%.3fms",kind,waiting,P::boarded,P::alighted,most_,riding,P::shown,sum/j,worst);
  want(waiting>2,"People wait on the platform");want(P::boarded>1,"Some get on");want(P::alighted>1,"Some get off");want(riding>20,"Most seats have somebody in them");
  if(kind)continue;
  // Off the rails, they climb out.
  for(int i=0;i<60*25;i++)turn();a.speed=28;derail(k,0,28,.8f);for(int i=0;i<60*28;i++){user.eye=carAt(k,1).p+r*24.f+V{0,9,0};turn();if(i==60||i==60*20){const V q=carAt(k,0).p;pic(i==60?"wreck":"out",q+r*17.f+V{0,6,0}-f*6.f,q,.7f);}}
  logline("FARES climbed out=%d",P::escaped);want(P::escaped>4,"They climb out of a wreck");
 }
 logline("MAP FARES %s bad=%d",bad?"FAIL":"PASS",bad);
}
// Each kind of carriage stood out in the open to be looked at.
static void mapTrains(){
 using namespace Rail;mapStart();user.mode=0;auto& l=lineOf(0);const V spot=at(l,1500);user.eye=spot+V{0,6,0};for(int i=0;i<20;i++){tick();eventCount=0;}Phys::blend=1;
 for(int kind=0;kind<3;kind++)for(int k=0;k<count;k++){if(int(World::trains[k].kind)!=kind)continue;
  using namespace Actors;for(int j=0;j<count;j++)for(U i=0;i<World::trains[j].cars;i++)states[nRoad+slots[j][i]].p.y=-300;
  auto& a=states[nRoad+slots[k][0]];auto& b=states[nRoad+slots[k][1]];const float s=1500;auto put_=[&](State& v,int slot,float c){auto& car=Coach::Street::plan(merseyFirst+slot);const V p=at(l,c+car.front),q=at(l,c-car.rear);v.p=(p+q)*.5f;v.dir=norm(p-q);v.hidden=false;v.committed=true;};put_(a,slots[k][0],s);put_(b,slots[k][1],s-pitch(k));
  const V f=a.dir,r={-f.z,0,f.x};const float fl=floorOf(k),len_=reach(k);auto pic=[&](const char* n,V from,V to,float tan){char name[40];sprintf(name,"train-%s-%d",n,kind);Camera cam=look(a.p+f*from.x+r*from.z+V{0,from.y,0},a.p+f*to.x+r*to.z+V{0,to.y,0});cam.tanHalfY=tan;frame(cam,name);};
  pic("front",{len_+6.5f,2.2f,5.f},{len_-1.5f,1.7f,0},.42f);pic("side",{0,2.4f,13},{0,1.7f,0},.55f);pic("top",{len_+3,7.5f,-7},{2,2,0},.6f);pic("bogie",{-doorOf(k)-3.4f,1.7f,3.6f},{-doorOf(k),1.4f,0},.6f);pic("join",{-len_-2.5f,1.9f,4.6f},{-len_-.2f,1.8f,0},.5f);
  pic("inside",{-len_+1.2f,fl+1.62f,.25f},{len_,fl+.9f,0},.75f);pic("cab",{len_-(kind?1.15f:1.65f),fl+(kind?1.32f:1.52f),0},{len_+30,fl+1.f,0},.75f);pic("seats",{-1.9f,fl+1.62f,.3f},{.8f,fl+.6f,-1.3f},.7f);break;}
 logline("MAP TRAINS PASS");
}
// Trains thrown off the line in a few places and ways, one after another.
static void mapDerail(){
 using namespace Rail;mapStart();const int only=option("--derail=",-1);const bool shots=opt("--derail-shots");int bad=0;
 {int gone=0,looked=0;for(int k=0;k<count;k++){auto& l=lineOf(k);if(k&&World::trains[k-1].line==World::trains[k].line)continue;int n=0;V first{};for(float s=1;s<l.length-1;s+=.7f){++looked;if(!railed(k,s)){if(!n++)first=at(l,s);}}if(n)logline("DERAIL line %u: %d of %.0f places without a rail, first %.1f %.1f %.1f",World::trains[k].line,n,l.length/.7f,first.x-streetOrigin.x,first.y,first.z-streetOrigin.z);gone+=n;}logline("DERAIL rails looked=%d missing=%d",looked,gone);if(gone)++bad;}
 struct Case {const char* name;int train;float s;int way;};static const Case cases[]={{"country",0,1500,0},{"viaduct",0,2500,1},{"bridge",2,700,0},{"tube",9,-1,0},{"car",0,2400,2},{"rocket",1,1500,3}};
 for(int c=0;c<int(sizeof cases/sizeof *cases);c++){
  if(only>=0&&only!=c)continue;auto& q=cases[c];numEdits=0;user.mode=0;clearWorld();visitStreet();consume();user.mode=0;const int k=q.train,cars=int(World::trains[k].cars);auto& lead=carOf(k);auto& l=lineOf(k);
  const float s0=q.s<0?mark(k,0)+150:q.s;lead.t=s0-(q.s<0?100:190);lead.bay=aim(k,lead.t,1);lead.cruise=0;lead.speed=World::trains[k].speed;halted[k]=lead.speed;Rail::pose(k);const V spot=at(l,s0),f=flatten(at(l,s0+1)-spot),r={-f.z,0,f.x};
  user.eye=spot+r*20.f+V{0,7.f,0};for(int i=0;i<10;i++){tick();eventCount=0;}
  if(q.way==0){for(int j=0;j<4&&railed(k,s0);j++)execute({simTick,0,spot+r*(j&1?.72f:-.72f)+V{0,-.05f,0},{0,-1,0},1.1f,0,2},true);}
  if(q.way==1)for(int j=-2;j<3;j++)execute({simTick,0,at(l,s0+j*2.6f)+V{0,-.6f,0},{0,-1,0},4.4f,0,2},true);
  if(q.way==2){check(WorldTraffic::bring(0),"A car for the line");int id=-1;float near=1e9f;for(int j=0;j<Cars06::merseySlots;j++){auto& a=Actors::states[Actors::nRoad+j];if(a.hidden||a.committed||mine(WorldTraffic::role[j]))continue;const float d=len(a.p-user.eye);if(d<near){near=d;id=Actors::nRoad+j;}}auto& a=Actors::states[id];a.p=spot;a.dir=r;a.committed=false;a.parked=true;}
  logline("DERAIL %s rail there=%d edits=%d",q.name,int(railed(k,s0)),numEdits);
  if(opt("--track-shot")){Arsenal::explode(at(l,s0-9)+V{0,.1f,0},{0,1,0},3.2f,0);Arsenal::explode(at(l,s0+12)+V{0,.1f,0},{0,1,0},1.2f,0);for(int i=0;i<150;i++){user.mode=0;Phys::tick(1/60.f);++simTick;eventCount=0;}logline("  sheets=%d flakes=%d snaps=%d",Terrain::sheets.n,Terrain::flakes.n,Terrain::snaps.n);Terrain::eachTrack(spot,8,[&](int row,int part){auto& b=boxes[row];if(part==1)logline("  rail %d at %.2f %.2f %.2f size %.2f %.3f %.3f pose=%x cut=%d",row,b.p.x-spot.x,b.p.y-spot.y,b.p.z-spot.z,b.s.x,b.s.y,b.s.z,World::pose(row),int(Terrain::cut[row>>3]>>(row&7)&1));});for(int i=0;i<Terrain::sheets.n;i++){auto& s=Terrain::sheets[i];auto& b=boxes[s.row];if(b.s.y<.15f||b.s.z>.09f)continue;logline("  sheet %d size %.2f at %.2f %.2f %.2f",s.row,b.s.x,b.p.x-spot.x,b.p.y-spot.y,b.p.z-spot.z);for(int k=s.head;k>=0;k=Terrain::flakes[k].next)logline("    %.2f..%.2f lift %.2f",Terrain::flakes[k].x,Terrain::flakes[k].X,Terrain::flakes[k].lift);}
   
char name[40];sprintf(name,"track-%s",q.name);Camera cam=look(spot+r*(k==9?2.f:9.f)-f*(k==9?14.f:4.f)+V{0,k==9?2.5f:6.f,0},spot);cam.tanHalfY=.75f;frame(cam,name);
continue;}
  float fastest=0,roll=0,wide=0;int off=0,first=-1,still=0;V top=spot;double cost=now(),worst=0;int t=0,pic=0;const float want[]={.35f,1.1f,2.2f,4.5f,99};
  for(;t<60*40;t++){user.mode=0;const double w=now();tick();eventCount=0;worst=mx(worst,now()-w);
   if(q.way==3&&t==60){const V aim_=carAt(k,1).p+V{0,.8f,0};Arsenal::explode(aim_+r*1.5f,-r,3.2f,0);}
   int n=0;float quick=0;for(int i=0;i<cars;i++){auto& a=carAt(k,i);n+=!a.committed;roll=mx(roll,a.committed?0:ab(a.panic));const float v=a.committed?ab(a.speed):len(Road::parkedVelocity(a));quick=mx(quick,v);if(!a.committed){const V d=a.p-at(l,clamp(lead.t-pitch(k)*i,0,l.length));wide=mx(wide,ab(d.x*r.x+d.z*r.z));}if(!(len(a.p)<30000)||!(len(a.dir)<1.1f)){logline("DERAIL broke at %d car %d",t,i);++bad;t=1<<20;break;}}
   if(n&&first<0){first=t;fastest=quick;top=carAt(k,0).p;}off=n;
   if(first>=0&&shots&&pic<5&&(t-first)/60.f>=want[pic]){V mid{};for(int i=0;i<mn(4,cars);i++)mid+=carAt(k,i).p*(1.f/mn(4,cars));char name[40];sprintf(name,"derail-%s-%c",q.name,'a'+pic);Camera cam=look(mid+r*(pic&1?26.f:-24.f)+f*(pic<2?20.f:6.f)+V{0,q.way==0&&k==9?2.f:13.f,0},mid);if(k==9)cam=look(carAt(k,0).p+f*16.f+V{0,2.2f,0},carAt(k,0).p+V{0,1,0});cam.tanHalfY=.75f;frame(cam,name);++pic;}
   if(first>=0&&(t-first)%180==179)logline("  after %.0fs quick=%.2f",(t-first)/60.f,quick);
   if(first>=0&&quick<.1f){if(++still>90)break;}else still=0;if(first<0&&t>60*14)break;}
  const float took=first<0?0:(t-first-90)/60.f;const V end=carAt(k,0).p;
  if(shots&&first>=0){for(int i=0;i<240;i++){user.mode=0;tick();eventCount=0;}V mid{};for(int i=0;i<cars;i++)mid+=carAt(k,i).p*(1.f/cars);char name[40];sprintf(name,"derail-%s-f",q.name);Camera cam=look(mid+r*34.f+f*12.f+V{0,k==9?2.f:20.f,0},mid);if(k==9)cam=look(carAt(k,0).p+f*16.f+V{0,2.2f,0},carAt(k,0).p+V{0,1,0});cam.tanHalfY=.75f;frame(cam,name);}
  for(int i=0;i<cars;i++){auto& a=carAt(k,i);const V d=a.p-spot;logline("  car %d off=%d along=%.1f across=%.1f y=%.2f floor=%.2f lean=%.2f nose=%.2f missing=%x crumple=%.2f",i,int(!a.committed),dot(d,f),dot(d,r),a.p.y,groundY(a.p+V{0,1.5f,0},60),a.committed?0:a.panic,a.dir.y,Actors::dents[Actors::nRoad+slots[k][i]].missing,Actors::dents[Actors::nRoad+slots[k][i]].crumple[0]);}
  logline("DERAIL %s off=%d/%d at %.1f m/s, slid %.0f m in %.1fs, lean=%.2f wide=%.1f edits=%d mean=%.2fms worst=%.1fms",q.name,off,cars,fastest,first<0?0.f:len(end-top),took,roll,wide,numEdits,1000*(now()-cost)/mx(1,float(t)),1000*worst);
  if((q.way!=2&&!off)||took>30)++bad;
  // What is left comes back from a save the same, and nobody else runs into it.
  if(q.way==0&&c==0){float put[8][3];for(int i=0;i<cars;i++){auto& a=carAt(k,i);put[i][0]=a.p.x;put[i][1]=a.p.y;put[i][2]=a.panic;}const U hash=stateHash();save();const int ticks=simTick;replayStart(true,true);for(int j=0;j<=ticks+1&&replay;j++){tick();eventCount=0;}float drift=0;for(int i=0;i<cars;i++){auto& a=carAt(k,i);drift=mx(drift,ab(put[i][0]-a.p.x)+ab(put[i][1]-a.p.y)+ab(put[i][2]-a.panic));}logline("DERAIL saved same=%d drift=%.3f",int(stateHash()==hash),drift);if(stateHash()!=hash||drift>.05f)++bad;}
 }
 logline("MAP DERAIL %s bad=%d",bad?"FAIL":"PASS",bad);if(bad)fail("map derail");
}
// Someone takes the handle: a stop at a station, the horn, a bend too fast, and what is in front.
static void mapCab(){
 using namespace Rail;mapStart();int bad=0;auto turn=[&]{rideInput(1/60.f);memset(pressed,0,sizeof pressed);tick();eventCount=0;};auto expect=[&](bool ok,const char* what){logline("CAB %s %s",ok?"PASS":"FAIL",what);if(!ok)++bad;};
 for(int kind=0;kind<2;kind++){const int k=kind?9:0;numEdits=0;user.mode=0;clearWorld();visitStreet();consume();rider={};driver.train=-1;memset(keys,0,sizeof keys);auto& lead=carOf(k);
  auto board=[&](float t,float speed){int n=0;for(int o=0;o<count;o++)if(o!=k&&World::trains[o].line==World::trains[k].line){auto& b=carOf(o);b.t=t-420*++n;if(b.t<0)b.t+=lineOf(k).length;b.bay=aim(o,b.t,1);b.cruise=0;Rail::pose(o);}lead.t=t;lead.bay=aim(k,t,1);lead.cruise=0;lead.speed=speed;halted[k]=speed;Rail::pose(k);const float l=Coach::Street::plan(merseyFirst+slots[k][0]).l;enter(k,0,l-(tube(k)?2.05f:2.65f),0);user.yaw=rider.yaw;pressed['V']=true;turn();};
  board(mark(k,0)+40,5);expect(driver.train==k,"Taking the handle in the cab");keys['W']=1;for(int j=0;j<60*9;j++)turn();logline("CAB train %d speed %.1f limit %.1f",k,lead.speed,World::trains[k].speed);expect(lead.speed>9,"It pulls away");
  {Camera cam=getCamera();frame(cam,kind?"cab-in-1":"cab-in-0");}pressed['C']=true;turn();{Camera cam=getCamera();frame(cam,kind?"cab-out-1":"cab-out-0");}pressed['C']=true;pressed['H']=true;turn();
  // Bring it to rest at the next stop by hand.
  float peak=0;bool stopped=false;for(int j=0;j<60*400&&!stopped;j++){const U bay=aim(k,lead.t,1);const float left=away(k,lead.t,mark(k,target(bay)),1),v=lead.speed;const bool brake=v*v>2*2.0f*mx(0,left-3.f)||v>World::trains[k].speed;keys['W']=!brake&&v<World::trains[k].speed-1;keys['S']=brake;if(v<.8f&&left>4&&left<900){keys['W']=1;keys['S']=0;}turn();peak=mx(peak,v);stopped=lead.cruise>0;if(adrift(k))break;}
  keys['W']=keys['S']=0;logline("CAB stop t=%.1f speed=%.2f left=%.1f clear=%.1f adrift=%d hold=%.1f",lead.t,lead.speed,away(k,lead.t,mark(k,target(aim(k,lead.t,1))),1),clear(k,1),int(adrift(k)),lead.hold-Actors::clockTime);expect(stopped,"Stopped by hand at a platform");for(int j=0;j<150;j++)turn();expect(open(k),"Its doors open");keys['W']=1;for(int j=0;j<60*6;j++)turn();expect(!open(k)&&lead.speed>2,"Doors shut before it goes");
  // Flat out, until something gives.
  float top=0;int j=0;for(;j<60*240&&!adrift(k);j++){turn();top=mx(top,lead.speed);}logline("CAB flat out %.1f m/s, off the line=%d after %.0f s",top,int(adrift(k)),j/60.f);keys['W']=0;if(kind)expect(adrift(k),"A bend too fast throws it off");
  if(adrift(k)){expect(rider.on&&driver.train<0,"Still aboard the wreck");for(int q=0;q<60;q++)turn();{Camera cam=getCamera();frame(cam,kind?"cab-wreck-1":"cab-wreck-0");}for(int q=0;q<60*30&&rider.calm<1;q++){turn();if(q%60==0)logline("CAB lie %d on=%d mode=%d eye=%.1f %.1f %.1f car=%.1f %.1f %.1f calm=%.1f v=%.2f %.2f",q/60,int(rider.on),user.mode,user.eye.x-streetOrigin.x,user.eye.y,user.eye.z-streetOrigin.z,carOf(k).p.x-streetOrigin.x,carOf(k).p.y,carOf(k).p.z-streetOrigin.z,rider.calm,carOf(k).speed,carOf(k).cruise);}const V p=carOf(k).p;pressed['V']=true;turn();for(int q=0;q<120;q++){turn();if(q%15==0)logline("CAB free %d mode=%d eye=%.1f %.2f %.1f",q,user.mode,user.eye.x-streetOrigin.x,user.eye.y,user.eye.z-streetOrigin.z);}
   expect(user.mode==1&&!rider.on&&len(user.eye-p)<16,"Climbed out");logline("CAB out at %.1f %.1f %.1f from it, grounded=%d",user.eye.x-p.x,user.eye.y-p.y,user.eye.z-p.z,int(user.grounded));{Camera cam=getCamera();frame(cam,kind?"cab-free-1":"cab-free-0");}}
 }
 // Into the back of another train.
 {numEdits=0;user.mode=0;clearWorld();visitStreet();consume();rider={};driver.train=-1;memset(keys,0,sizeof keys);const int k=9,o=10;if(World::trains[o].line==World::trains[k].line){auto& b=carOf(o);b.t=mark(o,1)+60;b.speed=0;b.cruise=60;halted[o]=0;Rail::pose(o);
   auto& lead=carOf(k);lead.t=b.t-span(o)-reach(o)-reach(k)-90;lead.bay=aim(k,lead.t,1);lead.cruise=0;lead.speed=14;halted[k]=14;Rail::pose(k);enter(k,0,Coach::Street::plan(merseyFirst+slots[k][0]).l-2.05f,0);user.yaw=rider.yaw;pressed['V']=true;turn();keys['W']=1;int j=0;for(;j<60*20&&!adrift(k);j++)turn();keys['W']=0;for(int q=0;q<240;q++)turn();
   expect(adrift(k)&&adrift(o),"Two trains wrecked together");for(int i=0;i<3;i++)logline("CAB crumple %.2f %.2f",Actors::dents[Actors::nRoad+slots[k][i]].crumple[0],Actors::dents[Actors::nRoad+slots[o][i]].crumple[0]);}}
 logline("MAP CAB %s bad=%d",bad?"FAIL":"PASS",bad);if(bad)fail("map cab");
}
// How each vehicle drives, in numbers. The road runs under a car that stays
// put, so any street will do.
#include "handling_checks.inc"
static void mapDrive(){
 mapStart();int errors=0;
 for(int c=0;c<Cars06::offered;c++){
  if(!Cars06::known[c])continue;
  auto& a=wheelState.tyres;V at=streetOrigin;
  auto fresh=[&](float v,float up=0){
   numEdits=0;replay=false;user.mode=0;clearWorld();visitStreet();consume();for(int i=0;i<Cars06::merseySlots;i++)Actors::states[Actors::nRoad+i].hidden=true;
   user.eye=at+V{0,1.7f,0};user.yaw=1.5707963f;check(WorldTraffic::bring(c),"Room to test a vehicle");StreetMotor::board(c);check(user.mode==2&&motorChoice==Road::choices+c,"Test driver");
   user.eye=at+V{0,1.132f,0};user.yaw=1.5707963f;user.v=0;for(int k=0;k<20;k++)travel(1.f/60,0,0,false,false),++simTick;
   user.v=v;user.eye.x=at.x;user.eye.z=at.z;user.eye.y+=up;if(up)user.grounded=false;eventCount=0;};
  auto go=[&](float throttle,float side,bool hand){travel(1.f/60,throttle,side,false,hand);++simTick;user.eye.x=at.x;user.eye.z=at.z;eventCount=0;return atan2f(a.lateral,mx(.5f,user.v));};
  auto roll=[&](float throttle){go(throttle,0,false);roadGone+=user.v/60;return user.eye.y-1.132f-at.y;};
  const float top=Road::spec(motorChoice=Road::choices+c).limit,cruise=mn(15.f,top*.45f);
  // Flat out, then a stop.
  fresh(0);float one=0,three=0,squat=0,dive=0,stop=0;
  for(int k=0;k<180;k++){go(1,0,false);squat=mx(squat,wheelState.pitch);if(k==59)one=user.v;}three=user.v;
  fresh(cruise);for(int k=0;k<240&&user.v>.2f;k++){go(-1,0,false);dive=mn(dive,wheelState.pitch);stop+=user.v/60;}
  // A fast bend, then the wheel let go.
  fresh(cruise);float lean=0,turn=0,sway=0,grab=0;int swings=0;float was=0;
  for(int k=0;k<90;k++){go(.6f,1,false);if(ab(a.lean)>ab(lean))lean=a.lean;turn=mx(turn,ab(a.rate));grab=mx(grab,ab(a.lateral));}
  for(int k=0;k<90;k++){go(.6f,0,false);if(k>5&&a.leanRate*was<0&&ab(a.leanRate)>.004f)++swings;was=a.leanRate;sway=k>70?mx(sway,ab(a.lean)):sway;}
  // How tight a bend it can hold at town speeds, before and after.
  for(int way=0;way<2;way++){
   Road::Ride::sharp=float(way);float wide[3]={},ahead[3]={},skid=0;const float at_[]={6,11,17};
   for(int j=0;j<3;j++){const float v=mn(at_[j],top*.8f);fresh(v);float yaw=user.yaw,sum=0,out=0;for(int k=0;k<90;k++){skid=mx(skid,ab(go(user.v<v?.6f:0,1,false)));if(k<45){sum+=user.v/60;if(!out&&ab(user.yaw-yaw)>.7854f)out=sum;}else wide[j]+=user.v/mx(.01f,ab(a.rate))/45;}ahead[j]=out;}
   logline("MAP TURN %s sharp=%d radius at 6/11/17 m/s = %.1f %.1f %.1f m, metres to turn 45 degrees %.1f %.1f %.1f, most slide %.2f",Coach::Street::merseyTune(Cars06::merseyFirst+c).name,way,wide[0],wide[1],wide[2],ahead[0],ahead[1],ahead[2],skid);
  }
  // A slide started on the handbrake, held on the throttle, then caught.
  fresh(cruise*1.2f);float slide=0,held=0,caught=0,kept=0,spin=0,yaw0=user.yaw;
  for(int k=0;k<30;k++)slide=mx(slide,ab(go(.4f,1,true)));
  for(int k=0;k<60;k++){float b=ab(go(1,.55f,false));if(k>=30)held+=b/30;}
  kept=user.v;for(int k=0;k<75;k++){float b=go(.7f,clamp(1.9f*atan2f(a.lateral,mx(2.f,user.v)),-1,1),false);caught=ab(b);}spin=ab(user.yaw-yaw0);
  // Dropped from a height, as if off a ramp.
  fresh(cruise,1.5f);float sink=0,rise=0,shake=0;int air=0,landed=0,bounces=0;was=0;
  for(int k=0;k<150;k++){go(.5f,0,false);if(!user.grounded&&!landed)++air;else{if(!landed)landed=k;sink=mn(sink,a.heave);rise=mx(rise,a.heave);if(k<landed+75&&a.heaveRate*was<0&&ab(a.heave)>.004f)++bounces;was=a.heaveRate;if(k>landed+75)shake=mx(shake,ab(a.heave));}}
  // Off the end of a ramp, then over loose bricks a few centimetres to a foot high.
  fresh(cruise);roadGone=0;roadFrom=at.x;Road::Ride::road=rampRoad;float jump=0,far=0,left=0;int flew=0;Camera leapt{};char shot[40];
  for(int k=0;k<200;k++){float y=roll(.7f);if(!user.grounded){if(!flew++)left=roadGone;far=roadGone-left;}if(y>jump){jump=y;leapt=look(user.eye+V{1.5f,.4f,6.f+Coach::Street::plan(Cars06::merseyFirst+c).l},user.eye+V{0,-.3f,0});}
   if(k==(c==8?80:48)&&(c==0||c==8||c==14||c==18||c==25)){Camera s=look(user.eye+V{2.f,.5f,4.5f+1.6f*Coach::Street::plan(Cars06::merseyFirst+c).l},user.eye+V{0,.1f,0});s.tanHalfY=.5f;sprintf(shot,"leap%d",c);frame(s,shot);}}
  bool down=user.grounded;
  fresh(mn(6.f,cruise));roadGone=0;Road::Ride::road=debrisRoad;float slow=100,jolt=0;
  for(int k=0;k<200;k++){roll(.35f);slow=mn(slow,user.v);jolt=mx(jolt,ab(a.heave)+ab(wheelState.pitch));}
  float over=roadGone;for(int k=0;k<40&&!user.grounded;k++)roll(.35f);
  const bool rests=user.grounded;Road::Ride::road=nullptr;(void)leapt;
  if(c==0||c==8||c==14||c==18||c==25){fresh(cruise);for(int k=0;k<34;k++)go(.6f,1,false);V f=forward(user.yaw);auto& p=Coach::Street::plan(Cars06::merseyFirst+c);Camera s=look(user.eye+f*(p.l*2.f+3.2f)+V{0,.5f,0},user.eye+V{0,-.1f,0});s.tanHalfY=.5f;sprintf(shot,"bend%d",c);frame(s,shot);
   fresh(cruise);for(int k=0;k<14;k++)go(-1,0,false);s=look(user.eye+V{0,.1f,p.l*1.7f+3.f},user.eye+V{0,-.2f,0});s.tanHalfY=.5f;sprintf(shot,"brake%d",c);frame(s,shot);}
  bool ok=flew>6&&down&&over>10&&slow>1&&one>0&&caught<.35f&&spin<6.3f&&sway<.03f&&shake<.02f&&rests;errors+=!ok;
  if(!ok)logline("MAP DRIVE why flew=%d down=%d sway=%.3f shake=%.3f end=%d",flew,int(down),sway,shake,int(user.grounded));
  logline("MAP DRIVE %s %-17s 1s=%.1f 3s=%.1f stop=%.0fm squat=%.3f dive=%.3f lean=%.3f turn=%.2f swings=%d slide=%.2f held=%.2f caught=%.2f kept=%.1f spun=%.1f air=%d sink=%.3f rise=%.3f bounces=%d jump=%.2f/%.2fs/%.1fm debris=%.1fm slowest=%.1f jolt=%.2f",ok?"PASS":"FAIL",Coach::Street::merseyTune(Cars06::merseyFirst+c).name,one,three,stop,squat,dive,lean,turn,swings,slide,held,caught,kept,spin,air,sink,rise,bounces,jump,flew/60.f,far,over,slow,jolt);
 }
 logline("MAP DRIVE %s errors=%d",errors?"FAIL":"PASS",errors);
}
// Vehicles that were changed or made in Studio. Each is chosen from its page,
// driven flat out, driven through a house, and saved in the wreckage.
static void mapMade(){
 using namespace Menu;mapStart();int errors=0,tried=0;
 int kinds[Cars06::merseyModels+Cars06::maxMade]={},moving=0;
 for(int s=0;s<Cars06::merseySlots;s++){kinds[Cars06::slotModel[s]]++;if(WorldTraffic::role[s]<=WorldTraffic::Moving&&Cars06::slotModel[s]>=Cars06::merseyModels)++moving;}
 V door{},way{};for(U i=0;i<World::head.places;i++){int o=World::ownerAt(i);auto& p=World::parts[World::places[i].part];if(!Phys::StreetBreak::building(o)||p.rows>3500||p.rows<1100)continue;
  // Where there is level, open ground to come at it from.
  const V f=World::turned({0,0,1},World::places[i].owner>>30),at=streetOrigin+World::places[i].p;bool open=true;
  for(float d=4;d<15&&open;d+=5)open=ab(footing({at.x+f.x*d,at.y+2.5f,at.z+f.z*d},4)-at.y)<.4f&&!blocked({at.x+f.x*d,at.y+1.3f,at.z+f.z*d},{2.6f,.9f,2.6f});if(!open)continue;
  door=at;way=-f;break;}
 V side={-way.z,0,way.x};
 auto clean=[&]{numEdits=0;replay=false;user.mode=0;clearWorld();visitStreet();consume();for(int i=0;i<Cars06::merseySlots;i++)Actors::states[Actors::nRoad+i].hidden=true;};
 auto drive=[&](int c,V p,V dir,float v){
  user.mode=0;user.eye=p+V{0,1.7f,0};user.yaw=atan2f(dir.x,-dir.z);check(WorldTraffic::bring(c),"Room for a made vehicle");StreetMotor::board(c);
  check(user.mode==2&&motorChoice==Road::choices+c,"Made vehicle driver");user.eye=p+V{0,1.132f,0};user.yaw=atan2f(dir.x,-dir.z);user.v=v;tick();eventCount=0;};
 frame(getCamera(),"made-street");
 madePage=1;open(MAP);MenuQA::menuShot("made-page");
 for(int c=0;c<Cars06::offered;c++){
  if(!Cars06::known[c]||(c<Cars06::merseyModels&&c!=0&&c!=7&&c<25))continue;
  ++tried;const auto& t=Coach::Street::merseyTune(Cars06::merseyFirst+c);auto& p=Coach::Street::plan(Cars06::merseyFirst+c);bool bike=Cars06::bike(Cars06::merseyFirst+c);
  user.mode=0;clearWorld();visitStreet();consume();madePage=c>=Cars06::merseyModels;open(MAP);MenuQA::clickMenu(MAP_CAR+c);bool picked=page==NONE&&user.mode==2&&motorChoice==Road::choices+c;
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
 logline("MAP MADE %s tried=%d errors=%d parked=%d moving=%d monsters=%d",errors||(anyMade()&&!moving)?"FAIL":"PASS",tried,errors,parked,moving,kinds[Cars06::merseyModels]);
}
static void mapCars(){
 mapStart();int errors=0;
 // Two house fronts, found from the map itself.
 V door[2]={},way[2]={};int n=0;
 for(U i=0;i<World::head.places&&n<2;i++){
  int o=World::ownerAt(i);auto& p=World::parts[World::places[i].part];if(!Phys::StreetBreak::building(o)||p.rows>3500||p.rows<1100)continue;
  V f=World::turned({0,0,1},World::places[i].owner>>30);if(n&&ab(f.x)==ab(way[0].x))continue;
  {const V at=streetOrigin+World::places[i].p;if(ab(footing({at.x+f.x*5,2.5f,at.z+f.z*5},4)-at.y)>.4f||blocked({at.x+f.x*5.5f,at.y+1.3f,at.z+f.z*5.5f},{2.6f,.9f,2.6f}))continue;}
  door[n]=streetOrigin+World::places[i].p;door[n].y=0;way[n++]=-f;
 }
 check(n>0,"A house to drive into");
 V lamp{},lampWay{1,0,0};bool found=false;
 for(int i=streetFirst;i<streetEnd&&!found;i++)if((boxes[i].flags&49152u)==32768u&&boxes[i].group/100>=95001&&boxes[i].p.y>4&&ab(boxes[i].p.x-streetOrigin.x)<34&&ab(boxes[i].p.z-streetOrigin.z)<6){lamp=boxes[i].p;lamp.y=0;found=true;}
 auto say=[&](const char* name,int slot,float v,const Ram& r,float need,float floor){
  bool ok=r.back<.12f&&r.dist>=need&&r.after>=floor;errors+=!ok;
  logline("MAP RAM %s %s %s v=%.0f hit at %.1f down to %.1f went=%.1f after=%.1f back=%.2f broke=%d wear=%.2f stopped=%d body=%.0f%% engine=%.2f off=%d leap=%.2f worst=%.1fms",ok?"PASS":"FAIL",name,Coach::Street::merseyTune(Cars06::merseyFirst+slot).name,v,r.hit,r.low,r.dist,r.after,r.back,r.broken,r.wear,int(r.off),100*r.body,r.engine,r.parts,r.leap,r.worst);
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
 // Over a real heap: the front of a house lying in the road.
 for(int j=0;j<7;j++){
  const int c=j<6?cars[j]:25;auto& p=Coach::Street::plan(Cars06::merseyFirst+c);V side={-way[0].z,0,way[0].x};int id=0;
  for(U i=0;i<World::head.places;i++){V d=streetOrigin+World::places[i].p-door[0];d.y=0;if(Phys::StreetBreak::building(World::ownerAt(i))&&dot(d,d)<.01f)id=int(World::ownerAt(i));}
  numEdits=0;replay=false;user.mode=0;clearWorld();visitStreet();consume();for(int i=0;i<Cars06::merseySlots;i++)Actors::states[Actors::nRoad+i].hidden=true;
  bellFrontage(id);for(int k=0;k<200;k++){tick();eventCount=0;}
  V at=door[0]-way[0]*(p.w+.7f)-side*(p.l+7.f);user.eye=at+V{0,1.7f,0};user.yaw=atan2f(side.x,-side.z);check(WorldTraffic::bring(c),"Room by the heap");StreetMotor::board(c);
  user.eye=at+V{0,1.132f,0};user.yaw=atan2f(side.x,-side.z);user.v=6;float leap=0,low=100,back=0,most=0;int air=0;char name[40];
  for(int k=0;k<200;k++){travel(1.f/60,.6f,0,false,false);tick();Phys::blend=1;Render::GPU::impacts(events,eventCount,drawTime());eventCount=0;float d=dot(user.eye-at,side);most=mx(most,d);back=mx(back,most-d);leap=mx(leap,user.eye.y-at.y-1.132f);low=mn(low,user.v);air+=!user.grounded;
   if(k==48){Camera s=look(user.eye-way[0]*(p.l+5.5f)+side*3.f+V{0,1.6f,0},user.eye);s.tanHalfY=.55f;sprintf(name,"heap%d",c);frame(s,name);}}
  bool ok=most>14&&back<.12f&&low>1.5f;errors+=!ok;
  logline("MAP HEAP %s %s went=%.1f slowest=%.1f climbed=%.2f air=%d back=%.2f wear=%.2f body=%.0f%% parts=%d",ok?"PASS":"FAIL",Coach::Street::merseyTune(Cars06::merseyFirst+c).name,most,low,leap,air,back,wheelState.panel.wear,100*bodyLeft(Coach::streetType(Cars06::merseyFirst+c)),__builtin_popcount(wheelState.panel.missing));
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
  clean();put(1,at+x*(l+1.2f),x);drive(c,at,x,0);tell("jammed-together",c,go(x,120,1,0),c==8?4.f:8.f,25);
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
  if(!ok)logline("MAP RESTORE why sound=%d began=%d replay=%d count=%d/%d eye=%.4f",sound,began,replay,count,numEdits,len(user.eye-at));
  logline("MAP RESTORE %s %s edits=%d ticks=%d/%d digest=%08x/%08x parts=%d/%d lost=%x/%x",ok?"PASS":"FAIL",Coach::Street::merseyTune(Cars06::merseyFirst+c).name,count,ticks,simTick,hash,stateHash(),parts,Phys::parts.n,lost,wheelState.panel.missing);
 }
 logline("MAP CARS %s errors=%d",errors?"FAIL":"PASS",errors);
}
#include "dent_checks.inc"
#include "traffic_checks.inc"
}
