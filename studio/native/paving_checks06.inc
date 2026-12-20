void pavingChecks06(){
 if(!isTest)fail("Paving checks require isolated test run");
 auto fresh=[](){numEdits=0;replay=false;clearWorld();Menu::open(Menu::NONE);};
 auto step=[](int count){while(count--){tick();eventCount=0;}};
 auto height=[](V at){at.y=1.2f;return Terrain::floor(at,3,floorY(at,3));};
 auto sample=[&](V at,float original,const char* label){
  float level=height(at);V n;at.y=1.2f;float dist=3;
  bool hit=Terrain::ray(at,{0,-1,0},dist,n);
  at.y=level;
  V half{.003f,.004f,.003f},up{0,.014f,0};
  bool contact=false;
  Phys::soilQuery(at-up,half,[&](int,const Box& b){if(ab(b.p.y+b.s.y*.5f-level)<.002f)contact=true;});
  logline("PAVING06 %s before=%.4f after=%.4f ray=%.4f contact=%d layers=%d spans=%d pieces=%d",
          label,original,level,1.2f-dist,contact,Terrain::layers.n,Terrain::spans.n,Phys::pieces);
  if(!hit||!contact||original-level<.10f||ab(level-1.2f+dist)>.002f||
     !Terrain::overlap(at-up,half)||Terrain::overlap(at+up,half))fail(label);
 };
 auto shot=[](const char* file,V p){
  if(!opt("--shots"))return;
  render(look(p+V{4.1f,3.1f,4.4f},p),false,0,0);capture(file);SwapBuffers(dc);
  if(glGetError()||overflowCount)fail("Paving capture");
 };
 fresh();
 V road{-298.125f,0,152.625f},walk{488.125f,0,1349.125f};road.y=height(road);walk.y=height(walk);
 if(ab(road.y-.16f)>.003f||ab(walk.y-.118f)>.003f)fail("Paving source surfaces");
 V controls[]={road,walk};
 for(V p:controls){
  if(Terrain::touch(p-V{1,0,0},p,60,0)||Terrain::airTouch(p,p,14)||
     Terrain::burst06(p+V{0,5,0},4)||Terrain::strikes)fail("gentle contact or distant hit");
 }
 logline("PAVING06 controls PASS");
 face(road+V{2,3,4},road);shot("paving-before.tga",road);
 pointCamera(getCamera(),false,true);
 logline("PAVING06 target row=%d distance=%.5f",aimRow,len(aimPoint-road));
 if(aimRow!=225936||len(aimPoint-road)>.01f)fail("asphalt pointCamera");
 Toy::selected=7;
 if(!Toy::use(3.5f))fail("star placement");
 step(6);if(Terrain::strikes||numEdits)fail("premature star");
 V other=road+V{6,0,0};face(other+V{.2f,2,.2f},other);pointCamera(getCamera(),false,true);
 Toy::selected=8;if(aimRow!=225936||!Toy::use(2.f))fail("second star placement");
 step(12);if(Terrain::strikes||numEdits)fail("second RT must place without release");
 pressed[119]=true;hasController07[0]=true;
 if(control06(0)||!Toy::shows[0].wait)fail("assigned pad requires D-pad Right");
 pressed[119]=false;pad.buttons=8;prior={};
 if(!control06(0))fail("D-pad Right must release");
 pad={};hasController07[0]=false;
 step(32);sample(road,road.y,"asphalt remote");sample(other,other.y,"second star");shot("paving-road.tga",road);
 face(walk+V{.4f,2.f,.6f},walk);pointCamera(getCamera(),false,true);Toy::selected=1;
 if(aimRow!=1596077||len(aimPoint-walk)>.01f||!Toy::use(3.f))fail("pavement pulse");
 step(16);sample(walk,walk.y,"concrete pulse");shot("paving-walk.tga",walk);
 U hash=stateHash();int end=simTick;save();
 replayStart(false,false);if(!replay)fail("paving replay start");
 step(end);replayCommands();if(replay||hash!=stateHash())fail("paving replay");
 fresh();replayStart(true,true);if(!replay)fail("paving load start");
 step(end);replayCommands();if(replay||hash!=stateHash())fail("paving restore");
 sample(road,road.y,"restored road");sample(walk,walk.y,"restored paving");
 fresh();if(!Terrain::airTouch(walk-V{1,0,0},walk,99))fail("aircraft pavement");
 sample(walk,walk.y,"aircraft scrape");
 for(int trial=0;trial<2;trial++){
  fresh();int id=Phys::body(1596077,false);
  Phys::attach(id,road+V{0,.58f,0},{1.1f,.38f,.85f},1596077);Phys::seal(id);
  Phys::bodies[id].v={0,trial?-31.f:-3.f,0};Phys::updateCounts();
  step(8);
  if(trial)sample(road,road.y,"heavy slab");
  else if(Terrain::strikes)fail("gentle slab");
 }
 fresh();Toy::selected=8;face(road+V{2,3,4},road);pointCamera(getCamera(),false,true);
 if(!Toy::use(2.f)||!Toy::shows[0].wait)fail("keyboard marker");
 pressed[119]=true;
 if(!control06(0)||Toy::shows[0].wait)fail("keyboard-only D-pad Right");
 consume();fresh();Toy::selected=1;logline("PAVING06 PASS");
}
