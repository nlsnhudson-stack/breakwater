namespace Showcase {
static void hands(const char* name){
 Camera cam=getCamera();pointCamera(cam,false,true);render(cam,true,0,1.f/60);
 char path[80];sprintf(path,"bell-%s.tga",name);capture(path);
 BellQA::check(!glGetError()&&!overflowCount&&SwapBuffers(dc),"first person capture");
}
static void run(){
 Menu::act(Menu::HAVEN);Menu::act(Menu::DAY);tick();Phys::blend=1;
 Menu::open(Menu::PAUSE);HavenQA::menuShot("pause");
 Menu::act(Menu::OPTIONS);HavenQA::menuShot("settings");
 Menu::back();Menu::open(Menu::NONE);
 Menu::open(Menu::KIT);HavenQA::menuShot("sandbox");
 Menu::open(Menu::NONE);Menu::wheelFor06(0);HavenQA::menuShot("wheel");Menu::open(Menu::NONE);
 for(int i=0;i<3;i++){
  Toy::selected=i;char f[36];sprintf(f,"kit-%d",i);
  for(int j=0;j<20;j++)tick();
  hands(f);
 }
 for(int k=13;k<=14;k++){
  Menu::act(Menu::WEAPON+k);Menu::open(Menu::NONE);
  BellQA::check(Toy::selected==k,"new wheel entry");
  for(int i=0;i<20;i++)tick();
  char f[36];sprintf(f,"kit-%d",k);hands(f);
  Camera c=getCamera();pointCamera(c,false,true);
  V target=aimPoint;
  BellQA::check(Toy::use(1.36f),"toy use at reticle");
  int beats=0;
  for(auto& s:Toy::shows)if(s.kind==k&&s.radius>0) {
   if(!beats)BellQA::check(len(s.to-target)<.001f,"first mark is the reticle");
   beats++;
  }
  BellQA::check(beats==(k==13?3:6),"arcade pattern count");
  for(int i=0;i<46;i++){tick();eventCount=0;if(i==5){sprintf(f,"kit-%d-active",k);hands(f);}}
 }
 Menu::act(Menu::TOGGLE);Menu::open(Menu::NONE);
 if(!split)toggleSplit();
 Toy::selected=1;Toy::guestSelected=2;
 hands("kit-split");
 Menu::open(Menu::PAUSE);HavenQA::menuShot("pause-split");
 logline("SHOWCASE PASS");
}
}
