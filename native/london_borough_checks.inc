#include "london_inventory.inc"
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
  shot({-1452,5,-3225},{-1390,6,-3244},"northern-row");
  shot({-1366,4,-3224},{-1410,5,-3203},"northern-sashes");
  shot({-906,6,-1986},{-865,5,-1997},"stocks");
  shot({3100,3,-410},{3079,4,-423},"east-infill");
  BellQA::check(Yards::tried>7000&&Yards::addresses>5400&&Yards::served>100,"London parcel coverage");
  const char* names[]={"back-garden","garden-wall","driveway","scaffold","parking","bin-store","delivery","terrace"};
  static_assert(sizeof(names)/sizeof(*names)==Yards::Uses);
  for(int q=0;q<Yards::Uses;q++){
   BellQA::check(Yards::totals[q]>0,"London property type");
   F f=Yards::sample[q];float s=Yards::size[q].w;
   V at=f.at(0,q==Yards::Works?2.2f:.78f,0);
   V eye=f.at(.27f*s,2.3f+.42f*s,-s-1.74f),n;
   float range=len(at-eye)-.5f;
   if(ray(eye,norm(at-eye),range,n)!=-1)eye=f.at(.24f*s,4.5f+.61f*s,-.49f*s);
   shot(eye,at,names[q]);
  }
  LondonInventory::inspect();
  logline("LONDON PREVIOUS hash=%08x",previousLondonHash);
  BellQA::check(Outskirts::roads>=30&&Outskirts::houses>=400,"outer London residential streets");
  for(int q=0;q<4;q++){
   F f=Outskirts::samples[q];char name[32];sprintf(name,"close-%d",q);
   shot(f.at(0,2.5f,26),f.at(0,3,72),name);
   sprintf(name,"aerial-%d",q);shot(f.at(0,36,1),f.at(0,0,67),name);
  }
  for(int id=1;id<5400;id++)if(Landmarks::included(id)){
   auto f=Landmarks::sample[id];char name[36];sprintf(name,"landmark-%d",id);
   BellQA::check(f.group/100==U(id),"landmark interior sample");
   V focus=f.at(0,id==213||id==231?1.91f:1.15f,0);
   V eye=f.at(.8f,1.64f,id==314||id==315?-2.72f:-3.6f);
   if(id==233){eye=f.at(1.6f,1.65f,-4.23f);focus=f.at(0,1.53f,0);}
   if(id==263){eye=f.at(.9f,1.7f,-4.45f);focus=f.at(0,1.64f,0);}
   if(id==316){eye=f.at(-2.2f,1.6f,-2.68f);focus=f.at(0,1.2f,0);}
   V normal;float range=len(eye-focus)-.32f;
   if(ray(eye,norm(focus-eye),range,normal)!=-1&&range<1.05f)eye=f.at(-.67f,1.62f,-2.68f);
   shot(eye,focus,name);
  }
  shot({-15,2.08f,3815},{-20,2.66f,3806.37f},"gatwick-checkin");
  shot({245,7.1f,3813},{245,7.3f,3820},"gatwick-gates");
  shot({-28,12.19f,3804},{-32,11.95f,3796.8f},"gatwick-cafe");
  for(auto& v:Retail::views){
   char name[48];sprintf(name,"trade-%s",v.name);shot(v.eye,v.aim,name);
  }
  for(auto& v:Churches::views)if(v.name)shot(v.eye,v.aim,v.name);
  for(auto& v:Royal::views)if(v.name)shot(v.eye,v.aim,v.name);
  for(auto& v:Tower::views)if(v.name)shot(v.eye,v.aim,v.name);
  for(int i=0;i<LondonVillages::centres;i++){
   auto v=LondonVillages::views[i];char name[32];sprintf(name,"village-%02d",i);shot(v.eye,v.aim,name);
  }
  for(auto& v:Westminster::views)if(v.name)shot(v.eye,v.aim,v.name);
  for(auto& v:Destinations::views)if(v.name)shot(v.eye,v.aim,v.name);
  for(auto& v:Terminal::views)if(v.name)shot(v.eye,v.aim,v.name);
  for(auto& v:LondonFields::views)if(v.name)shot(v.eye,v.aim,v.name);
  for(auto& v:Parades::views)if(v.name)shot(v.eye,v.aim,v.name);
  for(int i=0;i<Junctions::viewCount;i++){
   auto v=Junctions::views[i];char name[32];sprintf(name,"junction-%02d",i);shot(v.eye,v.aim,name);
  }
  for(auto& v:Markings::views)if(v.name)shot(v.eye,v.aim,v.name);
  using namespace Infill;
  for(int i=0;i<3;i++){
   auto f=Wharves::port[i];char name[32];sprintf(name,"quay-%d",i);
   shot(i==1?f.at(38,45,-26):f.at(22,23,-12),i==1?f.at(0,5,30):f.at(0,3,18),name);
  }
  for(int q=0;q<Courts::Uses;q++)if(Courts::total[q]){
   auto g=Courts::sample[q];char name[32];sprintf(name,"court-%d",q);
   // Check the sight line from the court, since several of the
   // courtyards sit between tall, occupied buildings.
   V focus=g.at(0,1,0),eye=g.at(0,13,-2);
   for(int k=0;k<8;k++){
    V at=g.at(8*sinf(k*.785398f),7,8*cosf(k*.785398f)),normal;
    float dist=len(at-focus)-1.4f;
    if(ray(at,norm(focus-at),dist,normal)==-1){eye=at;break;}
   }
   shot(eye,focus,name);
  }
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
  Menu::act(Menu::DAY);
  int id=f.group/100;
  Camera c=look(f.at(5,8,-18),f.at(0,5,6));
  double start=now();glFinish();
  for(int k=0;k<36;k++){tick();render(c,false,0,1.f/60);SwapBuffers(dc);}
  glFinish();double fps=36/(now()-start);
  int hits=bringDown(id),peak=0,changed=0;
  for(int j=0;j<87;j++){
   tick();if(Phys::moving>peak)peak=Phys::moving;
   if(j==35)BellQA::frame(c,"london-cinema-break");
   else {Render::GPU::impacts(events,eventCount,drawTime());eventCount=0;}
  }
  for(int r=ownerStart[id];r<ownerStart[id+1];r++)changed+=removed[ownerRows[r]]!=0;
  logline("LONDON REGENT owner=%d hits=%d changed=%d peak=%d fps=%.2f",id,hits,changed,peak,fps);
  BellQA::check(hits&&changed&&peak&&!overflowCount,"Regent collapse");
 }
 logline("LONDON SURVEY PASS old=%d",old);
}
}
