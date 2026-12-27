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
 int k=0;for(;k<400000&&replay;k++){tick();eventCount=0;}otherSave=nullptr;if(replay)fail("fault replay");
 float v[7]={};char s[200]={};H f=openf("fault.view");if(valid(f)){U n=mn(199u,U(GetFileSize(f,nullptr)));get(f,s,n);closef(f);}
 if(sscanf(s,"%f %f %f %f %f %f %f",v,v+1,v+2,v+3,v+4,v+5,v+6)!=7)fail("fault view");
 const V from={v[0],v[1],v[2]},to={v[3],v[4],v[5]};Phys::blend=1;
 auto shot=[&](V a,V b,float lens,const char* name){Camera c=look(a,b);c.tanHalfY=lens;for(int i=0;i<8;i++){render(c,false,0,0);SwapBuffers(dc);}frame(c,name);};
 shot(from,to,v[6],"fault-then");
 for(int i=0,most=60*option("--seconds=",4);i<most;i++){tick();eventCount=0;}Phys::blend=1;shot(from,to,v[6],"fault-after");
 const V back=norm(from-to);shot(from+back*22+V{0,14,0},from+norm(to-from)*6,v[6],"fault-wide");
 logline("FAULT LOOK ticks=%d edits=%d pieces=%d player %.1f %.1f %.1f",simTick,numEdits,Phys::pieces,user.eye.x,user.eye.y,user.eye.z);logline("FAULTS PASS");
}
}
