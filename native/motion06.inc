// Render 240 real frames. The close-up advances one fixed simulation tick per
// video frame, then the estate fly-in runs at real speed. Sound is mixed for
// the presentation clock from events as they arrive, never a stock track.
void motion06(){
 if(W!=1920||Ht!=1080||!Audio::beginReel(480))fail("movie setup");
 H out=openf("footage.bgr",true);if(!valid(out))fail("footage");
 auto pixels=make<B>(W*Ht*3);
 numEdits=0;clearWorld();Menu::open(Menu::NONE);consume();
 Flight::estateTest(2);auto& a=Flight::plane;a.p.x=464;user.eye=a.p;
 int first=0;float peak=0;
 for(int k=0;k<480;k++){
  if(k==204){
   logline("REEL EDGE contact=%d bend=%.3f span=%.3f panel=%d edits=%d",first,peak,a.spar[3].reach,a.piece[7].away,numEdits);
   if(!a.piece[7].away||peak<.02f||!numEdits)fail("clip contact");
   // New controlled take for the full-speed collision.
   clearWorld();numEdits=0;Flight::estateTest(2);
  }
  if(k>=204||!(k&1))tick();
  Camera cam;
  if(k<204){
   if(!first&&a.spar[3].strikes)first=simTick;
   peak=mx(peak,len(a.wings[1].bend));
   float x=clamp((simTick-18)/36.f,0,1);x=x*x*(3-2*x);
   float y=clamp((simTick-54)/48.f,0,1);y=y*y*(3-2*y);
   V eye={468+2.2f*x+.7f*y,23.7f-x*2.6f,1352-6*x-5*y};
   cam=look(eye,{476.7f-10*(1-x),17.25f,1336.7f+27*(1-x)-2*y});
   if(simTick>=66&&a.piece[7].away)cam=look({481.8f,16.15f,1334},a.piece[7].p);
  }else{
   float f=(k-204)/276.f;
   cam=look({532-5*f,29-13*f,1372-53*f},{494,17-11*f,1341-13*f});
  }
  Audio::reelTick(cam,events,eventCount);Render::GPU::impacts(events,eventCount,drawTime());eventCount=0;
  if(!(k&1)){
   render(cam,false,0,0);if(!k)targets();
   glReadPixels(0,0,W,Ht,0x80e0,0x1401,pixels);
   if(glGetError()||!put(out,pixels,W*Ht*3))fail("movie readback");
   SwapBuffers(dc);
  }
 }
 closef(out);dealloc(pixels);
 if(!a.crashed||!Audio::endReel())fail("movie impact");
 logline("MOVIE frames=240 fps=30 cuts=%d parts=%d",a.perforations,a.breaks);
}
