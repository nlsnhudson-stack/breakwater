// Run on the isolated desktop. These checks exercise the actual draw list,
// Win32 close requests and an audio worker that cannot stop promptly.
static U slowExitWorker07(H){Sleep(2000);return 0;}
void persistence07Checks(){
 if(!isTest)fail("persistence checks require isolated desktop");
 int failed=0;
 auto check=[&](bool ok,const char* label){
  logline("PERSIST07 %s %s",ok?"PASS":"FAIL",label);if(!ok)++failed;
 };
 numEdits=0;replay=false;clearWorld();Menu::open(Menu::NONE);
 auto& s=Sleigh::live;V start=s.p;
 for(int loop=0;loop<2;loop++){
  for(int i=0;i<16120;i++)Sleigh::step(1.f/60);
  check(s.ready&&!s.crashed&&!s.grounded&&len(s.p-start)<.01f,
    "Santa stays airborne through another complete map circuit");
 }
 const float distances[]={1500.f,7000.f};
 for(float distance:distances){
  camera=look(s.p+V{distance,150,0},s.p);camera.aspect=16.f/9;
  submitted=0;Sleigh::draw();
  logline("PERSIST07 Santa distance=%.0f draw_rows=%d",distance,submitted);
  check(submitted>0,"Santa remains rendered beyond the old disappearance distance");
 }
 auto visible=(int(*)(H))GetProcAddress(GetModuleHandleA("user32.dll"),"IsWindowVisible");
 if(!visible)fail("window visibility query");
 ShowWindow(win,5);Menu::question=Menu::EXIT;Menu::act(Menu::ACCEPT);
 check(quitFlag&&!visible(win),"menu Exit removes the window immediately");
 quitFlag=false;ShowWindow(win,5);windowProc(win,16,0,0);
 check(quitFlag&&!visible(win),"window Close removes the window immediately");
 ShowWindow(win,0);
 Audio::Mixer::wake=CreateEventA(nullptr,0,0,nullptr);
 Audio::Mixer::worker=CreateThread(nullptr,0,slowExitWorker07,nullptr,0,nullptr);
 if(!Audio::Mixer::wake||!Audio::Mixer::worker)fail("slow audio worker setup");
 double begin=now();Audio::shutdown();double elapsed=now()-begin;
 logline("PERSIST07 audio_shutdown_ms=%.2f",elapsed*1000);
 check(elapsed<1.,"a stalled audio worker cannot hold the game open");
 logline("PERSIST07 failed=%d",failed);
 if(failed)fail("Santa persistence or exit lifecycle");
}
