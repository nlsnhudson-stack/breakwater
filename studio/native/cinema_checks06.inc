void cinematic06(){
 auto clear=[](){numEdits=0;replay=false;clearWorld();};
 auto shot=[](Camera cam,const char* file){
  render(cam,false,0,0);capture(file);SwapBuffers(dc);
  if(glGetError()||overflowCount)fail("cinema render");
 };
 auto step=[](){
  tick();Render::GPU::impacts(events,eventCount,drawTime());eventCount=0;
 };
 V apron={488,1.8f,1349},front={0,0,-1};
 auto spawn=[&](int k){
  clear();motorChoice=k;motorReset();face(apron,apron+front);
  if(!groundUser(apron,2))fail("vehicle spawn");
 };
 for(int i=0;i<9;i++){
  spawn(i);
  auto& d=wheelState.panel;
  auto& spec=Road::spec(i);
  V p=user.eye+front*(Actors::halfLength(spec.mesh)-.12f)+V{.43f,-.43f,0};
  int hits=0;
  for(;hits<40&&!d.disabled;hits++){
   U before=d.missing;motorImpact(p,26);
   if((before&d.missing)!=before||!d.missing)fail("car damage progression");
   if(!hits&&(d.disabled||Phys::moving<1))fail("first hit should shed physical panels");
  }
  logline("COACH06 model=%d durability=%.0f hits=%d mask=%06x assemblies=%d blocks=%d",i,Actors::toughness06(spec.mesh),hits,d.missing,Phys::moving,Phys::pieces);
  if(hits<3||!d.disabled||!d.missing||Phys::pieces<=Phys::moving)fail("durability");
 }
 spawn(0);
 V eye=user.eye;
 Camera camera=look(eye+V{4.75f,1.11f,-4.24f},eye+V{0,-.27f,0});
 shot(camera,"cine-road.tga");
 motorImpact(eye+V{.81f,-.46f,-2.31f},32);
 for(int j=0;j<6;j++)step();
 shot(camera,"cine-shed.tga");
 U digest=stateHash();int duration=simTick;U bits=wheelState.panel.missing;
 save();clear();replayStart(true,true);
 for(int j=0;j<duration;j++)tick();
 replayCommands();
 if(replay||digest!=stateHash()||bits!=wheelState.panel.missing)fail("detached panel save");
 logline("COACH06 replay PASS");
 int failures=0;
 for(int model=0;model<=6;model+=3){
  spawn(model);user.v=29;V start=user.eye;int impact=-1;
  for(int j=0;j<63;j++){
   travel(1.f/60,1,0,false,false);step();
   if(wheelState.panel.count&&impact<0)impact=j;
   if(model==3&&impact>=0&&j==impact+6)shot(look(start+V{4,2.3f,-.77f},user.eye+V{0,-.12f,-1}),"cine-breach.tga");
   if(j==impact||(impact>=0&&j==impact+10)||j==62)
    logline("WALL06 model=%d tick=%d dist=%.3f v=%.3f wear=%.3f panels=%x edits=%d",model,j,start.z-user.eye.z,user.v,wheelState.panel.wear,wheelState.panel.missing,numEdits);
  }
  if(impact<0||!wheelState.panel.missing||wheelState.panel.disabled||start.z-user.eye.z<8.4f)++failures;
 }
 clear();spot(3);scenario(5);
 Camera street=look({513,11,1380},{510,21,1332});
 for(int i=1;i<=240;i++){
  step();
  if(i==60)shot(street,"cine-peel.tga");
  if(i==99){shot(street,"cine-roll.tga");shot(getCamera(),"cine-wide.tga");}
  if(i==158)shot(street,"cine-land.tga");
 }
 if(failures)fail("facade drive");
 logline("CINEMATIC06 PASS");
}
