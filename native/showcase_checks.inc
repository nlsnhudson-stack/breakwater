namespace Showcase {
static void hands(const char* name){
 Camera cam=getCamera();pointCamera(cam,false,true);render(cam,true,60,1.f/60);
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
 Menu::act(Menu::TOGGLE);Menu::open(Menu::NONE);
 if(!split)toggleSplit();
 Toy::selected=1;Toy::guestSelected=2;
 hands("kit-split");
 Menu::open(Menu::PAUSE);HavenQA::menuShot("pause-split");
 logline("SHOWCASE PASS");
}
}
