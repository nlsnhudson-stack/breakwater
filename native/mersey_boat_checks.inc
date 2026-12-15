// Actual player menu, controls, moving geometry, impact dispatcher and
// disk restore. Run with --test --haven-boats on a private desktop.
namespace FleetQA {
namespace M=Live::Marine;
namespace Hull=Actors::Hull;
using BellQA::check;
static void press(int key){
 pressed[key]=1;inputSample06(1.f/60);
}
static void waitFrames(int n){
 for(int i=0;i<n;i++){tick();eventCount=0;}
}
static Camera broadside(int j,float sign=1){
 auto& b=M::fleet.boats[j];float l=M::Kit::length[M::type(j)],h=M::Kit::height[M::type(j)];
 V p=b.m.p;
 Camera c=look(p+M::xyz(b,{l*.68f,h+2+l*.23f,sign*(l*1.46f+2)}),p+V{0,h*.37f,0});
 c.tanHalfY=.48f;return c;
}
static void benchmark(const char* name,int j,bool deck=false){
 for(int i=0;i<15;i++){tick();render(deck?getCamera():broadside(j),false,0,1.f/60);SwapBuffers(dc);}
 glFinish();double start=now();int frames=0;float maxMs=0;int slow=0;
 do{
  double t=now();tick();render(deck?getCamera():broadside(j),false,0,1.f/60);SwapBuffers(dc);glFinish();
  float ms=float(1000*(now()-t));maxMs=mx(maxMs,ms);slow+=ms>16.667f;frames++;
 }while(now()-start<2.4&&frames<800);
 double time=now()-start;
 logline("BOAT RENDER %s frames=%d seconds=%.4f fps=%.2f peak_ms=%.2f slow=%d rows=%d",name,frames,time,frames/time,maxMs,slow,submitted);
 check(!overflowCount&&!glGetError(),"boat frame error");
}
static void hole(int j,float r){
 auto& b=M::fleet.boats[j];int k=M::type(j);
 V e=b.m.p+M::xyz(b,{1,.132f,M::Kit::beam[k]+3.6f});
 Camera sight=look(e,e-Actors::Helm::right(b.m.dir));
 pointCamera(sight,false,true);
 logline("BOAT RAY %d slot=%d result=%d distance=%.3f",k,j,aimRow,aimDist);
 check(aimRow==M::tag(j),"marine aim selects live hull");
 Toy::selected=1;check(Toy::use(r),"play pulse");waitFrames(3);
 check(b.damage.count&&b.freeHull,"vessel now damaged");
}
// Exercise the real panels, including all 66 authored Thames variants.
static void bilges(int v){
 int k=M::Kit::craft(v).type;
 float x=M::Kit::length[k]*.36f,z=M::Kit::beam[k]+1;
 auto puncture=[&](Hull::Damage& d,int sign,float height){
  V p={sign*x,height,sign*z},dir={0,0,-float(sign)},normal;
  float range=z;
  return Hull::probe(d,v,p,dir,range,normal)&&Hull::hit(d,v,p+dir*range,.18f);
 };
 Hull::Damage dry={},wet={};
 check(puncture(dry,1,.38f),"dry plating");
 Hull::step(dry,v,1);
 check(Hull::flood(dry)==0,"opening clear of water");
 check(puncture(wet,1,-.23f),"submerged starboard bow opening");
 Hull::step(wet,v,.4f);
 check(wet.water[3]>0&&wet.water[0]+wet.water[1]+wet.water[2]==0&&wet.list>0&&wet.trim<0,
       "only the breached compartment fills and drops");
 check(puncture(wet,-1,-.23f),"opposite quarter opening");
 Hull::step(wet,v,.2f);
 check(wet.water[0]>0&&wet.water[1]+wet.water[2]==0,"two independent breaches");
 auto resumed=wet;
 Hull::step(wet,v,.5f);Hull::clear();Hull::step(resumed,v,.5f);
 check(Hull::valid(wet,v)&&!memcmp(&resumed,&wet,sizeof wet),"rebuild inlets and resume identically");
}
// Compress the slower loss of buoyancy into the existing 40 second reel.
// Keep the first five seconds at normal speed for the strike and spray.
// The recorded camera moves around the mapped liner, without posing it.
static void foundering(){
 check(isTest&&!streetMode&&W==1280&&Ht==720,"Thames reel settings");
 Menu::open(Menu::NONE);Menu::act(Menu::DAY);numEdits=0;clearWorld();tick();M::sync(simTick);
 int j=M::select(6);check(j>=0&&M::type(j)==6,"Thames liner");
 auto& b=M::fleet.boats[j];constexpr int ticks=2400,bytes=1280*720*3;
 H file=openf("foundering.bgr",true);B* data=make<B>(bytes);
 check(valid(file)&&Audio::beginReel(ticks),"Thames reel audio");
 bool splitSeen=false;float peak=0;
 for(int k=0;k<ticks;k++){
  if(k==90)check(M::cut(j,{46.15f,0,11.3364f},4),"liner bow breach");
  for(int step=0;step<(k<300?1:3);step++)tick();
  Phys::blend=1;
  float t=k/60.f;
  float half=M::Kit::length[6];
  V focus=b.m.p;float s=clamp((t-9.f)/12.f,0.f,1.f);
  s=s*s*(3-2*s);
  float x=half*(.72f-.031f*t),y=half*(.414f+.158f*sinf(t*.16f));
  V eye=focus+M::xyz(b,{x,y,half*(1.47f-.39f*s)});
  V aim=focus+M::xyz(b,{-half*.267f*s,6.1f+7.4f*sinf(clamp((t-7)*.135f,0,3.14f)),0});
  auto c=look(eye,aim);c.tanHalfY=.468f;
  M::sounds(c);Audio::reelTick(c,events,eventCount);
  if(!(k&1)){
   render(c,false,0,0);
   glReadPixels(0,0,W,Ht,0x80e0,0x1401,data);
   check(!overflowCount&&!glGetError()&&put(file,data,bytes)&&SwapBuffers(dc),"liner capture");
  }
  eventCount=0;
  if(!splitSeen&&Hull::parted(b.damage)){
   splitSeen=true;logline("LINER split=%.2f reel=%.2f",(simTick-91)/60.f,t);
  }
  peak=mx(peak,Hull::place(b.damage,{-half*.94f,3,0}).y);
 }
 closef(file);dealloc(data);
 check(Audio::endReel("foundering.wav"),"liner reel sound");
 logline("LINER REEL stern=%.2f split=%d sunk=%d",peak,splitSeen,int(Hull::sunk(b.damage)));
 check(peak>10&&splitSeen&&Hull::sunk(b.damage),"liner foundering");
}
static void swimCheck(){
 for(int map=0;map<2;map++){
  if(map)Menu::act(Menu::HAVEN);
  Menu::act(Menu::DAY);Menu::open(Menu::NONE);numEdits=0;clearWorld();tick();M::sync(simTick);
  int j=M::select(6);check(j>=0,"swim test vessel");
  M::board(j);check(M::active(),"swim test helm");
  keys[16]=true;press('V');keys[16]=false;
  check(!M::active()&&user.mode==1,"go overboard");
  third06[0]=true;
  for(int i=0;i<64;i++){inputSample06(1.f/60);tick();}
  check(Swim::current(0,user),"afloat after entry");
  V start=user.eye;auto& b=M::fleet.boats[j];
  V away=norm(start-b.m.p);
  user.yaw=atan2f(away.x,-away.z);user.pitch=-.12f;
  keys['W']=keys[16]=true;
  for(int i=0;i<55;i++){inputSample06(1.f/60);tick();}
  keys['W']=keys[16]=false;
  logline("SWIM map=%d travel=%.3f height=%.3f",map,len(user.eye-start),user.eye.y-Swim::datum());
  check(Swim::current(0,user)&&len(user.eye-start)>1.1f,"swim away from the hull");
  BellQA::frame(getCamera(),map?"swim-haven":"swim-thames");
  V d=norm(b.m.p-user.eye);user.yaw=atan2f(d.x,-d.z);user.pitch=.13f;
  third06[0]=false;
  BellQA::frame(getCamera(),map?"swim-haven-hull":"swim-thames-hull");
  press('V');check(M::active()&&M::pilot()==j,"retake helm from water");
  press('F');
 }
 logline("SWIM PASS London and Kingshaven");
}
static void run(){
 if(opt("--foundering")){foundering();return;}
 if(opt("--swim-check")){swimCheck();return;}
 Menu::act(Menu::HAVEN);Menu::act(Menu::DAY);tick();Phys::blend=1;
 Menu::open(Menu::MAP);Menu::act(Menu::CATALOGUE);Menu::act(Menu::TABGROUP+5);
 HavenQA::menuShot("boats-menu");
 Menu::open(Menu::NONE);
 BellQA::frame(look(merseyOrigin+V{51,20,124},merseyOrigin+V{1,2,16}),"boats-aven");
 for(int v=0;v<M::Kit::first+M::Kit::oceanCount;v++)bilges(v);
 int sampled=0;
 for(int j=0;j<M::count;j++){
  int v=M::vessel(j);auto& m=M::fleet.boats[j].m;
  check(M::Helm::valid(m,v),"scheduled motion valid");
  check(M::Helm::clear(m,v),"initial hull clearance");
  if(j>=M::Lines::boats)for(int t=0;t<1450;t++){
   auto a=M::scheduled(j,t*60),b=M::scheduled(j,(t+1)*60);
   check(ab(len(a.p-b.p)-a.speed)<.05f&&dot(a.dir,b.dir)>.997f,"ocean turning arc");
   check(M::Helm::clear(a,v),"ocean clearance");sampled++;
  }
 }
 logline("BOAT PATH traffic=%d ocean_checks=%d",M::count,sampled);
 if(opt("--boat-perf")){
  Menu::act(Menu::DEST+113);int j=M::pilot();benchmark("liner",j);
  press('G');benchmark("dining",j,true);press('V');press('V');hole(j,9);
  benchmark("liner-damage",j);
  Menu::act(Menu::DEST+114);j=M::pilot();benchmark("cargo",j);
  Menu::act(Menu::DEST+108);benchmark("river",M::pilot(),true);
  logline("BOAT PERFORMANCE PASS");return;
 }
 for(int k=0;k<9;k++){
  M::reset();Menu::act(Menu::DEST+107+k);int j=M::pilot();
  check(j>=0&&M::type(j)==k&&M::active(),"menu to live vessel");
  auto& b=M::fleet.boats[j];int v=M::vessel(j);char f[64];
  sprintf(f,"boat-%d",k);BellQA::frame(broadside(j),f);
  sprintf(f,"boat-%d-drive",k);BellQA::frame(getCamera(),f);
  press('C');check(M::fleet.seat.inside,"helm view");
  sprintf(f,"boat-%d-helm",k);BellQA::frame(getCamera(),f);press('C');
  auto start=b.m;keys['W']=true;keys['D']=true;inputSample06(.016f);
  waitFrames(39);keys['W']=keys['D']=false;inputSample06(.016f);
  logline("BOAT HELM type=%d id=%d mass=%.2f max=%.2f speed=%.3f start=%.3f distance=%.3f yaw=%.6f",k,j,M::Helm::mass(v),M::Helm::top(v),b.m.speed,start.speed,len(b.m.p-start.p),b.m.yaw);
  check(M::active()&&len(b.m.p-start.p)>1.f&&b.m.yaw>.0001f,"live steering");
  if(k>=6){
   for(int stop=1;stop<=6;stop++){
    press('G');check(M::fleet.seat.walk.deck==stop,"deck access");
    sprintf(f,"boat-%d-room-%d",k,stop);BellQA::frame(getCamera(),f);
    auto old=M::fleet.seat.walk.foot;
    keys['W']=1;for(int i=0;i<7;i++){inputSample06(.016f);tick();eventCount=0;}keys['W']=0;
    float distance=len(M::fleet.seat.walk.foot-old);
    logline("BOAT WALK type=%d deck=%d metres=%.3f",k,stop,distance);
    check(M::fleet.seat.walk.deck==stop&&distance>.045f,"walk on moving deck");
   }
   press('V');check(!M::fleet.seat.walk.deck&&M::active(),"leave bridge for helm");
  }
  press('F');check(!M::active(),"leave helm");
  Camera c=broadside(j);face(c.eye,b.m.p+V{0,.52f,0});press('V');
  check(M::active()&&M::pilot()==j,"retake helm from free view");
  press('F');hole(j,4);
  sprintf(f,"boat-%d-hit",k);BellQA::frame(broadside(j),f);
  int elapsed=0;bool shown=false;float angle=0;
  // A broadside breach in a large vessel can now take minutes. Test
  // the live response first, then isolate the same 60 Hz flood steps
  // from unrelated collisions with the next vessel on this route.
  while(!Hull::sunk(b.damage)&&elapsed<(Hull::large(k)?24000:5600)){
   if(!Hull::large(k)||elapsed<120)tick();else Hull::step(b.damage,v,1.f/60);
   eventCount=0;elapsed++;angle=mx(angle,ab(b.damage.list));
   if(!shown&&Hull::flood(b.damage)>.61f){
    shown=true;sprintf(f,"boat-%d-flood",k);BellQA::frame(broadside(j),f);
   }
  }
  logline("BOAT FLOOD type=%d time=%.2f heel=%.4f depth=%.3f water=%.3f sunk=%d",k,elapsed/60.f,angle,b.damage.depth,Hull::flood(b.damage),int(Hull::sunk(b.damage)));
  check(shown&&angle>.01f&&Hull::sunk(b.damage)&&elapsed>30,"progressive sink");
  if(Hull::large(k))check(elapsed>75*60&&elapsed<150*60,"reserve buoyancy after a side breach");
 }
 for(int k=6;k<=7;k++){
  M::reset();Menu::act(Menu::DEST+107+k);int j=M::pilot();
  auto& b=M::fleet.boats[j];press('F');
  check(M::cut(j,k==6?V{46.15f,0,11.3364f}:V{39,0,9.4282f},4),"bow breach");
  int ticks=0;float high=0;bool divided=false,shot=false;
  for(;ticks<12000&&!Hull::sunk(b.damage);ticks++){
   if(ticks<120)tick();else Hull::step(b.damage,M::vessel(j),1.f/60);
   eventCount=0;
   float stern=Hull::place(b.damage,{-M::Kit::length[k]*.94f,3,0}).y;
   high=mx(high,stern);
   if(!divided&&Hull::parted(b.damage)){
    divided=true;logline("BOAT BREAK type=%d time=%.2f",k,ticks/60.f);
   }
   if(divided&&!shot&&b.damage.age>.9f){char f[48];sprintf(f,"boat-%d-break",k);BellQA::frame(broadside(j),f);shot=true;}
  }
  logline("BOAT STERN type=%d height=%.2f sunk=%.2f",k,high,ticks/60.f);
  check(shot&&high>10&&Hull::sunk(b.damage)&&ticks>60*60,"stern lifts, hull separates, both halves sink");
 }
 clearWorld();numEdits=0;Menu::act(Menu::DEST+113);int j=M::pilot();auto& b=M::fleet.boats[j];
 press('G');press('G');hole(j,4);waitFrames(36);
 auto saved=M::fleet;save();M::reset();replayStart(true,true);check(replay,"read fleet");
 for(int i=0;i<140&&replay;i++){tick();eventCount=0;}
 check(!replay&&M::pilot()==j&&M::fleet.seat.walk.deck==2&&
       !memcmp(&saved.boats[j],&b,sizeof b),"ship ownership, movement, cuts and bilges restored");
 logline("BOAT SAVE deck=%d water=%.5f speed=%.4f",M::fleet.seat.walk.deck,Hull::flood(b.damage),b.m.speed);
 waitFrames(40);check(Hull::flood(b.damage)>Hull::flood(saved.boats[j].damage),"resumed ingress");
 Menu::act(Menu::DEST+91);tick();check(!M::active()&&user.mode==1,"Kingshaven travel releases helm");
 logline("BOAT PASS 9 classes 18 deck stops");
}
}
