// Eight seconds of native game footage at 30 fps. Keep the simulation at
// its normal 60 Hz. One cut removes one second on station, with neither
// pictures nor audio taken from that interval.
void xmasReel(){
 if(W!=1920||Ht!=1080)fail("holiday reel dimensions");
 if(split)toggleSplit();
 replay=false;numEdits=0;clearWorld();Menu::open(Menu::NONE);consume();
 if(!Audio::beginReel(480))fail("holiday reel audio");
 H file=openf("footage.bgr",true);
 if(!valid(file))fail("holiday reel output");
 B* pixels=make<B>(W*Ht*3);
 int frames=0;
 auto& sled=Sleigh::live;
 auto& jet=Flight::plane;
 auto& elves=Elves::live;
 Menu::act(Menu::SANTA);
 Flight::Attitude entry=sled.orient();
 auto track=[](V eye,V target,float lens){
  Camera camera=look(eye,target);camera.tanHalfY=lens;return camera;
 };
 auto advance=[](){
  tick();Render::GPU::impacts(events,eventCount,drawTime());eventCount=0;
 };
 for(int k=0;k<480;k++){
  if(k==32){
   // Aim at the sleigh using its real chase camera and ordinary Pulse tool.
   entry=sled.orient();
   Camera view=getCamera();user.eye=view.eye;
   pointCamera(view,false);
   if(aimRow!=-6)pointCamera(look(view.eye,sled.p),false);
   Toy::selected=1;
   if(aimRow!=-6||!Toy::use(7)||!sled.crashed)fail("holiday reel sleigh contact");
  }
  if(k==70){
   if(!sled.crashed||elves.t)fail("holiday reel encounter order");
   Menu::act(Menu::FLYBY);
  }
  if(k==308){
   if(elves.t!=238)fail("holiday reel formation timing");
   for(int j=0;j<60;j++)advance();
  }
  tick();
  Camera cam;
  if(k<70){
   // Stay level when the sleigh starts to roll away from the camera.
   float move=k/69.f,drop=clamp((k-32)*.027f,0,1);
   V eye=sled.p+entry.rotate({7.8f+1.3f*move,3.26f+1.18f*drop,-12.48f+1.41f*move});
   V target=sled.p+entry.rotate({0,.54f+1.22f*drop,-3.29f+.56f*drop});
   cam=track(eye,target,.415f+.074f*drop);
  }else if(k<158){
   // Follow the overtaking plane from its starboard quarter. The jet is
   // directly ahead over London as the distance closes.
   float u=(k-70)/88.f;
   auto q=elves.frame();
   V eye=elves.p+q.rotate({8.4f-2.55f*u,4.35f-.55f*u,12.76f});
   cam=track(eye,elves.p+q.rotate({-1.5f,.35f,-5.5f}),.456f);
  }else if(k<236){
   // Broadside view, both aircraft in frame through the overtake.
   float u=(k-158)/78.f;
   auto q=jet.orient();
   V middle=jet.p+(elves.p-jet.p)*.42f;
   cam=track(jet.p+q.rotate({66-12*u,19-5*u,2+11*u}),middle,.48f);
  }else if(k<308){
   // A close pass in front of the open cockpits shows both faces.
   float u=(k-236)/72.f;
   auto q=elves.frame();
   V eye=elves.p+q.rotate({4.86f-.78f*u,2.95f+.24f*u,-3.41f-1.41f*u});
   cam=track(eye,elves.p+q.rotate({.02f,1.29f,.56f}),.348f);
  }else if(k<366){
   float u=(k-308)/58.f;
   auto q=elves.frame();
   V eye=elves.p+q.rotate({9.19f+.64f*u,3.72f,-10.57f-.53f*u});
   cam=track(eye,elves.p+q.rotate({-.65f,.46f,.18f}),.468f);
  }else if(k<424){
   // Hold the sight line on the right wing through the contact.
   float u=(k-366)/58.f;
   auto q=jet.orient();
   V eye=jet.p+q.rotate({32.7f+1.4f*u,11.9f+u,21.8f});
   cam=track(eye,jet.p+q.rotate({12.48f-1.25f*u,.14f,-.39f}),.468f);
  }else{
   cam=getCamera();
  }
  Audio::reelTick(cam,events,eventCount);
  Render::GPU::impacts(events,eventCount,drawTime());eventCount=0;
  if(k%2==0){
   render(cam,false,0,0);if(!k)targets();
   glReadPixels(0,0,W,Ht,0x80e0,0x1401,pixels);
   if(glGetError()||!put(file,pixels,W*Ht*3))fail("holiday reel frame");
   ++frames;SwapBuffers(dc);
  }
 }
 closef(file);dealloc(pixels);
 if(!Audio::endReel())fail("holiday reel soundtrack");
 logline("HOLIDAY REEL frames=%d fps=30 ticks=%d skipped=60 sleigh=%d elves=%d contact=%d remaining=%.4f",frames,simTick,sled.crashed,elves.t,elves.touched,jet.spar[3].area);
 if(frames!=240||!elves.touched||!jet.pilot||jet.spar[3].area>=1)fail("holiday reel incomplete pass");
}
