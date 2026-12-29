// The fault key, and going back to the moment a fault was kept (tools/faults.mjs look).
namespace BellQA {
static bool there(const char* p){H f=openf(p);const bool ok=valid(f)&&GetFileSize(f,nullptr)>60;closef(f);return ok;}
static void mapFaults(){
 int bad=0;auto test=[&](bool ok,const char* what){logline("FAULTS %s %s",ok?"PASS":"FAIL",what);bad+=!ok;};
 mapStart();for(int i=0;i<30;i++)tick();
 // Turn to the nearest wall and knock a hole in it, so there is something to bring back.
 float best=385;V wall{},way{};for(int i=0;i<48;i++){const V d=forward(i*.1309f,.1f);float far=385;V n;const int r=ray(user.eye,d,far,n);if(r>=0&&far>6&&far<best){best=far;way=d;wall=user.eye+d*far;user.yaw=i*.1309f;}}
 user.pitch=.1f;execute({simTick,0,wall,way,3.f},true);for(int i=0;i<200;i++){tick();eventCount=0;}logline("FAULTS wall %.0f m away, %d edits, %d pieces, state %08x",best,numEdits,Phys::pieces,stateHash());test(numEdits>0&&Phys::pieces>0,"something is broken");
 Pad a{},b{};b.buttons=4;pad=b;prior=a;host06=hostPrior06={};inputSample06(1.f/60);test(FaultKey::asked==1&&!slow,"d-pad left asks for one");
 const V stood=user.eye;const int edited=numEdits;double t=now();Phys::blend=1;Camera c=getCamera();for(int i=0;i<4;i++){render(c,true,60,0);if(i<3)SwapBuffers(dc);}t=now();FaultKey::take(c,60);SwapBuffers(dc);logline("FAULTS took %.0f ms",1000*(now()-t));
 test(FaultKey::came==1&&!FaultKey::asked,"it was kept");
 // The newest folder is named in the message; the tool reads the rest.
 FaultKey::last=now();pad=b;prior=a;inputSample06(1.f/60);test(!FaultKey::asked,"a second press straight after is not another");
 pad=prior={};pressed[123]=true;FaultKey::last=-9;inputSample06(1.f/60);test(FaultKey::asked==1,"F12 asks too");FaultKey::asked=0;consume();
 const int page=Menu::page;Menu::open(Menu::PAUSE);FaultKey::last=-9;pad=b;prior=a;inputSample06(1.f/60);test(!FaultKey::asked,"in a menu d-pad left only moves about");Menu::open(page);Menu::open(Menu::NONE);
 pad=prior={};test(edited==numEdits&&len(stood-user.eye)<.6f,"keeping it changes nothing");
 logline("FAULTS %s",bad?"FAIL":"PASS");if(bad)fail("fault checks");
}
// fault.bin is the saved game of that moment, fault.view the camera then.
static void mapFault(){
 mapStart();static constexpr SlotNames kept={"fault.bin","fault.bin","fault.tmp"};otherSave=&kept;
 replayStart(true,true);if(!replay)fail("That moment was kept on another map or by an older engine");
 const bool pace=opt("--pace");
 auto reset=[](){
  for(int i=0;i<6;i++)stepSpent[i]=Phys::spent[i]=0;
  for(double& t:Flight::airSpent)t=0;
  Phys::hitSpent=0;
 };
 auto report=[](int n){
  auto a=stepSpent,b=Phys::spent;
  const auto* air=Flight::airSpent;
  logline("FAULT PROBES attached=%.2f detached=%.2f ground=%.2f separate=%.2f kick=%.2f",air[4]/n,air[5]/n,air[6]/n,air[7]/n,air[8]/n);
  logline("FAULT AIR total=%.2f hull=%.2f sweep=%.2f detached=%.2f impacts=%.2f",air[0]/n,air[1]/n,air[2]/n,air[3]/n,Phys::hitSpent/n);
  logline("FAULT STEP tick=%d moving=%d bodies=%d buried=%d movement=%.2f physics=%.2f traffic=%.2f fire=%.2f people=%.2f break=%.2f advance=%.2f grid=%.2f contacts=%.2f settle=%.2f heap=%.2f",
   simTick,Phys::moving,Phys::bodies.n,Phys::Mound::buried,a[0]/n,a[1]/n,a[2]/n,a[3]/n,a[5]/n,b[0]/n,b[1]/n,b[2]/n,b[3]/n,b[4]/n,b[5]/n);
 };
 int k=0;for(;k<400000&&replay;k++){tick();eventCount=0;if(pace&&k%600==599){report(600);reset();}}otherSave=nullptr;if(replay)fail("fault replay");
 float v[7]={};char s[200]={};H f=openf("fault.view");if(valid(f)){U n=mn(199u,U(GetFileSize(f,nullptr)));get(f,s,n);closef(f);}
 if(sscanf(s,"%f %f %f %f %f %f %f",v,v+1,v+2,v+3,v+4,v+5,v+6)!=7)fail("fault view");
 const V from={v[0],v[1],v[2]},to={v[3],v[4],v[5]};Phys::blend=1;
 auto shot=[&](V a,V b,float lens,const char* name){Camera c=look(a,b);c.tanHalfY=lens;for(int i=0;i<8;i++){render(c,false,0,0);SwapBuffers(dc);}frame(c,name);};
 if(!opt("--fixed-ticks")||pace)shot(from,to,v[6],"fault-then");
 if(opt("--pavilion")){
  const int owner=337002;int walls=0,roof=0,pins=0;
  for(int k=ownerStart[owner];k<ownerStart[owner+1];k++){
   int row=ownerRows[k];if(removed[row])continue;
   if(boxes[row].p.y>2.45f)++roof;else ++walls;
  }
  for(int i=0;i<Phys::bodies.n;i++){
   auto& b=Phys::bodies[i];if(b.owner==owner&&b.pinned&&b.p.y>2.45f)++pins;
   if(b.owner==owner&&b.p.y>1.65f){
    logline("PAVILION body=%d y=%.3f bottom=%.3f asleep=%d support=%d touching=%d",i,b.p.y,b.p.y-b.ext.y,b.asleep,b.anchor,Phys::restingContact(b));
    if(b.anchor>=0){auto& a=Phys::bodies[b.anchor];logline("PAVILION under owner=%d y=%.2f support=%d pin=%d",a.owner,a.p.y,a.anchor,a.pinned);}
   }
  }
  logline("PAVILION walls=%d roof=%d pins=%d",walls,roof,pins);
 }
 if(opt("--crash-camera")){
  Camera c=getCamera();float distance=100;V normal;
  int hit=ray(c.eye,c.dir,distance,normal);
  logline("FAULT CAMERA hit=%d distance=%.2f",hit,distance);
  shot(c.eye,c.eye+c.dir*20,c.tanHalfY,"fault-camera");
 }
 // Track a fitting while walking three metres forward, including any
 // change in its rank. F020: --bulb=745.674,5.768,5007.773
 if(const char* bulb=opt("--bulb=")){
  using namespace Render::GPU;
  V p{};if(sscanf(bulb,"%f,%f,%f",&p.x,&p.y,&p.z)!=3)fail("bulb position");
  float last=-1,least=1e6f,jump=0;
  for(int k=0;k<=60;k++){
   V step=norm(to-from)*(.05f*k);Camera c=look(from+step,to+step);c.tanHalfY=v[6];
   render(c,false,0,0);SwapBuffers(dc);
   float power=0;
   for(int i=0;i<nearLamps;i++)if(len(lighting.lamps[2*i].xyz-p)<.1f)power=lighting.lamps[2*i].w;
   if(k==0&&power<.01f)for(int i=0;i<nearLamps;i++){
    const auto& l=lighting.lamps[2*i];logline("NEAR %d %.3f %.3f %.3f strength %.4f rank %.6f",i,l.xyz.x,l.xyz.y,l.xyz.z,l.w,lampRank[i]);
   }
   least=mn(least,power);if(last>=0)jump=mx(jump,ab(power-last));last=power;
  }
  logline("FAULT BULB least=%.4f jump=%.4f",least,jump);
  check(least>.01f&&jump<.05f,"fitting stays lit on approach");
 }
 if(opt("--climb")){
  check(user.mode==2,"The saved player must be driving");
  const V start=user.eye;
  float up=0,jump=0,inside=0;
  for(int i=0;i<300;i++){
   float was=user.eye.y;travel(1.f/60,1,0,false,false);tick();eventCount=0;
   up=mx(up,user.eye.y-start.y);jump=mx(jump,user.eye.y-was);
   // Allow the suspension to lift a car already buried in the save.
   float y=-1000;if(Phys::Mound::top(user.eye.x,user.eye.z,y)&&i>40)inside=mx(inside,y-user.eye.y+1.132f);
   if(i%30==29)logline("CLIMB %d x %.1f y %.2f z %.1f floor %.2f v %.1f",i,user.eye.x,user.eye.y,user.eye.z,y,user.v);
   if(i==119||i==239)shot(user.eye-V{10,-3,-1},user.eye,.58f,i==119?"climb1":"climb2");
  }
  logline("CLIMB up=%.2f jump=%.2f inside=%.2f",up,jump,inside);
  check(up>1&&inside<.55f&&jump<.25f,"drive up the heap without going under it");
 }
 if(opt("--fixed-ticks")){
  reset();
  for(int i=0;i<60;i++){tick();eventCount=0;}
  report(60);
  logline("FAULT FIXED tick=%d edits=%d pieces=%d hash=%08x",simTick,numEdits,Phys::pieces,stateHash());
  float local=0;
  for(int j=0;j<Phys::Mound::count;j++){
   const auto& t=*Phys::Mound::all[j];
   for(int k=0;k<1024;k++){
    const float x=(t.x*32+(k&31)+.5f)*Phys::Mound::cellSize;
    const float z=(t.z*32+(k>>5)+.5f)*Phys::Mound::cellSize;
    if(ab(x-from.x)<48&&ab(z-from.z)<48)local+=t.spot[k].h;
   }
  }
  logline("FAULT HEAP volume=%.3f tiles=%d nearby=%.3f",Phys::Mound::heaped,Phys::Mound::count,local*Phys::Mound::cellSize*Phys::Mound::cellSize);
  if(!pace){logline("FAULTS PASS");return;}
 }
 if(pace){
  Camera c=look(from,to);c.tanHalfY=v[6];Quality::picks.sync=0;Quality::applySync();
  reset();const double start=now();double sim=0;int frames=0,ticks=0;
  double debt=0,last=start;
  while(now()-start<3){
   const double t=now();accumulate06(debt,mn(float(t-last),.08f));last=t;
   for(int i=0;i<catchUp06&&debt>=1./60;i++){tick();++ticks;debt-=1./60;}
   sim+=now()-t;Phys::blend=clamp(float(debt*60),0,1);render(c,false,0,0);SwapBuffers(dc);++frames;
  }
  const double elapsed=now()-start;
  logline("FAULT PACE fps=%.1f ticks=%d simulation=%.2f picture=%.2f lines=%d",frames/elapsed,ticks,1000*sim/frames,1000*(elapsed-sim)/frames,Quality::lines());
  if(ticks)report(ticks);
  if(opt("--passes")){Render::Passes::on=true;for(int i=0;i<8;i++){render(c,false,0,0);SwapBuffers(dc);}Render::Passes::on=false;Render::Passes::report("fault");}
 }
 for(int i=0,most=60*option("--seconds=",4);i<most;i++){tick();eventCount=0;}Phys::blend=1;shot(from,to,v[6],"fault-after");
 const V back=norm(from-to);shot(from+back*22+V{0,14,0},from+norm(to-from)*6,v[6],"fault-wide");
 logline("FAULT LOOK ticks=%d edits=%d pieces=%d player %.1f %.1f %.1f",simTick,numEdits,Phys::pieces,user.eye.x,user.eye.y,user.eye.z);logline("FAULTS PASS");
}
}
