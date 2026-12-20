// Matched London lighting views. Freeze the world and the lens between
// exposures. Keep all diagnostic measurements in the log, off the image.
namespace LondonLightQA {
static void run(){
 using namespace HighStreet;
 using BellQA::check;
 check(isTest,"Private London lighting test only");
 if(split)toggleSplit();
 if(streetMode)leaveStreet();
 Menu::open(Menu::NONE);Menu::act(Menu::DAY);
 check(!streetMode&&!merseyMode&&!skiptonMode&&londonBase,"London lighting map");
 Render::weather=0;Render::rain=0;tick();Phys::blend=1;
 int instant=simTick,pairs=0;
 int stride=(3*W+3)&~3;
 B* pixels=make<B>(stride*Ht);
 auto pair=[&](const char* name,V eye,V aim,float lens=.615f){
  check(name&&len(eye-aim)>.1f,"London lighting camera");
  Camera c=look(eye,aim);c.tanHalfY=lens;
  float mean[2]={};
  for(int night=0;night<2;night++){
   Menu::act(night?Menu::NIGHT:Menu::DAY);
   check(simTick==instant&&Render::daylight==(night?0.f:1.f),"London matched exposure");
   render(c,false,0,0);targets();
   glReadPixels(0,0,W,Ht,0x80e0,0x1401,pixels);
   // BGR, post-tonemap. Sample all four quadrants and the centre.
   int samples=0,black=0,white=0;
   double total=0;
   for(int y=3;y<Ht;y+=7)for(int x=3;x<W;x+=7){
    const B* p=pixels+y*stride+x*3;
    int value=(54*p[2]+183*p[1]+19*p[0]+128)>>8;
    black+=value<10;white+=value>245;total+=value;samples++;
   }
   check(samples>0&&submitted>0,"London lighting empty frame");
   mean[night]=float(total/samples);
   char filename[96];sprintf(filename,"bell-london-light-%s-%s.tga",name,night?"night":"day");
   capture(filename);
   logline("LONDON LIGHT %s mean=%.2f dark_pct=%.2f white_pct=%.2f lamps=%d panes=%d rows=%d eye=%.2f/%.2f/%.2f",
    filename,mean[night],100.f*black/samples,100.f*white/samples,Render::GPU::nearLamps,
    Render::GPU::nearPanes,submitted,eye.x,eye.y,eye.z);
   check(!overflowCount&&!glGetError()&&SwapBuffers(dc),"London lighting frame");
  }
  logline("LONDON LIGHT PAIR %s day=%.2f night=%.2f",name,mean[0],mean[1]);pairs++;
 };
 auto view=[&](const auto& v){pair(v.name,v.eye,v.aim);};
 // Original survey plots 93601 (two-bed terrace) and 93691 (practice).
 // Both face west. Use the actual threshold and stairs of each property.
 check(ownerStart[93601]<ownerStart[93602]&&ownerStart[93691]<ownerStart[93692],"London lighting plots");
 F home={{1914.76f,.175f,3003.97f},0,1,0,0};
 F practice={{-2294.06f,.175f,1749.62f},0,1,0,0};
 pair("terrace",home.at(1.06f,1.55f,.96f),home.at(-1.58f,1.12f,3.19f),.667f);
 pair("kitchen",home.at(1.01f,1.57f,5.54f),home.at(-1.22f,1.1f,8.97f));
 pair("office",practice.at(.41f,shopRise+1.62f,1.17f),practice.at(-.84f,shopRise+1.27f,7.45f));
 pair("commercial",practice.at(.56f,1.63f,1.09f),practice.at(-.53f,1.43f,7.78f));
 view(Parades::views[0]);view(Retail::views[5]);view(Retail::views[10]);
 // Look diagonally down the platforms, past the ticket and map cabinets.
 auto station=Destinations::platform(Destinations::central[2],-2.75f);
 pair("oxford-circus",station.at(6.04f,1.65f,-2.56f),station.at(15,1.32f,.28f));
 auto loop=Destinations::platform(Destinations::orbital[2],10.006f);
 pair("camden",loop.at(-12.04f,1.65f,-2.31f),loop.at(1.32f,1.41f,.38f));
 view(Churches::views[0]);view(Royal::views[1]);view(Westminster::views[2]);
 F cinema=Infill::cinema;
 pair("cinema",cinema.at(0,2.1f,10.75f),cinema.at(0,3.95f,25.4f));
 pair("cinema-street",cinema.at(1,5.65f,-18.75f),cinema.at(0,6.8f,2.8f));
 auto garden=Landmarks::sample[233],shard=Landmarks::sample[316];
 check(garden.group&&shard.group&&cinema.group,"London lighting landmark cameras");
 pair("sky-garden",garden.at(1.6f,1.65f,-4.23f),garden.at(0,1.53f,0));
 pair("shard",shard.at(-2.2f,1.6f,-2.68f),shard.at(0,1.2f,0));
 view(Terminal::views[1]);view(Terminal::views[5]);
 pair("alley",home.at(4.4f,1.64f,4.84f),home.at(4.33f,1.83f,-3.04f));
 pair("waterloo",{171,2,302},{166,2,285});
 pair("wharf",{303,2.4f,219},{306,3.5f,225.8f});
 pair("townhouses",{-1452,5,-3225},{-1390,6,-3244});
 F close=Outskirts::samples[0];
 pair("close",close.at(0,2.5f,26),close.at(0,3,72));
 auto plaza=LondonVillages::views[16];
 pair("village",plaza.eye,plaza.aim);
 view(LondonFields::views[1]);view(LondonFields::views[0]);
 dealloc(pixels);Menu::act(Menu::DAY);
 logline("LONDON LIGHT PASS pairs=%d exposures=%d tick=%d",pairs,2*pairs,instant);
}
}
