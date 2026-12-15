namespace BoroughQA {
using namespace HighStreet;
static void run(){
 Menu::open(Menu::NONE);Menu::act(Menu::DAY);tick();Phys::blend=1;
 bool old=opt("--legacy-boroughs");
 auto shot=[&](V eye,V q,const char* name){
  char f[64];sprintf(f,"london-%s%s",old?"before-":"",name);
  BellQA::frame(look(eye,q),f);
 };
 shot({-879,4,-1981},{-882,5,-1997.5f},"brick");
 shot({303,2.4f,219},{306,3.5f,225.8f},"wharf");
 shot({-530,5,-460},{-525,7,-448},"stone");
 shot({171,2,302},{166,2,285},"waterloo");
 shot({83,2,-1554},{85,1,-1561},"football");
 shot({-834,2,-1143},{-826,1.6f,-1137},"park");
 shot({-837,2,-1165},{-835,1,-1171},"chess");
 shot({-181,76,351},{-211,20,120},"westminster");
 if(!old){
  using namespace Infill;
  BellQA::check(venues&&homes&&trades,"London infill and picture palace");
  Menu::open(Menu::HOME);Menu::act(Menu::CHOOSE_LONDON);HavenQA::menuShot("choose-london");
  Menu::act(Menu::LONDON_LOT);tick();
  BellQA::check(!streetMode&&user.mode==1&&user.grounded,"Regent start");BellQA::frame(getCamera(),"london-entry");
  F f=Infill::cinema;
  shot(f.at(1,5.65f,-18.75f),f.at(0,6.8f,2.8f),"cinema");
  shot(f.at(0,2.1f,10.75f),f.at(0,3.95f,25.4f),"screen");
  shot(f.at(1.6f,1.65f,4.9f),f.at(8.4f,1.36f,6.9f),"sweet-bar");
  for(int q=0;q<4;q++){
   F g=Infill::district[q];char name[36];sprintf(name,"borough-%d",q);
   shot(g.at(21,33,-33),g.at(0,3,4),name);
  }
  shot(residence.at(0,2,-10),residence.at(0,3,3),"house");
  shot(parade.at(0,2,-9),parade.at(0,2,3),"shop");
  Menu::act(Menu::SUNSET);
  shot(f.at(1,5.65f,-18.75f),f.at(0,6.8f,2.8f),"cinema-dusk");
  shot(f.at(0,2.1f,10.75f),f.at(0,3.95f,25.4f),"screen-dusk");
  shot({-879,4,-1981},{-882,5,-1997.5f},"brick-dusk");
 }
 logline("LONDON SURVEY PASS old=%d",old);
}
}
