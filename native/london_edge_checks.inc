namespace LondonEdgeQA {
static void run(){
 if(streetMode)leaveStreet();
 if(split)toggleSplit();
 Menu::open(Menu::NONE);Menu::act(Menu::DAY);spot(2);tick();Phys::blend=1;
 int instant=simTick;
 auto pair=[&](Camera c,const char* view){
  char path[72];
  for(int i=0;i<2;i++){
   Render::GPU::compareOldEdges=!i;
   sprintf(path,"london-edge-%s-%s",i?"after":"before",view);
   BellQA::frame(c,path);
  }
 };
 pair(getCamera(),"tower");
 pair(look({-271.4f,1.83f,153.15f},{-261.4f,25.6f,181.f}),"lamp");
 pair(look({171,2,302},{166,2,285}),"sign");
 pair(look({-1452,3,-3225},{-1390,4,-3244}),"road");
 pair(look({-1069,1.78f,-3836},{-1080,1,-3854}),"farm");
 pair(look({-1050,104.f,-3650},{-1150,0,-3950}),"fields");
 pair(look({-1065,1.4f,-3837},{-1059,0,-3840}),"yard");
 pair(look({-1075,1.53f,-3811},{-1079,.4f,-3821}),"verge");
 auto g=HighStreet::LondonVillages::entry(HighStreet::LondonVillages::places[6]);
 pair(look(g.at(-2,1.76f,-6),g.at(1,.15f,6)),"ground");
 pair(look(g.at(3.8f,1.84f,6.7f),g.at(3.1f,.61f,15.f)),"path");
 pair(look(g.at(6.32f,1.28f,14.5f),g.at(4.55f,.32f,20.f)),"grass");
 Render::weather=2;Render::rain=1;
 pair(look({-1452,1.68f,-3225},{-1443,.6f,-3225}),"rain");
 Render::weather=0;Render::rain=0;
 BellQA::check(!Render::GPU::compareOldEdges&&simTick==instant,"edge comparisons frozen");
 logline("EDGE PASS 12 pairs");
}
}
