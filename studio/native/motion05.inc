// An offline recording of the same two fixed-step encounters used by the
// game. Only the independent camera and initial poses are scripted here.
void motion05(){
 if(W!=1920||Ht!=1080||!Audio::beginReel(480))fail("movie setup");
 H out=openf("footage.bgr",true);if(!valid(out))fail("footage");
 auto raw=make<B>(W*Ht*3);
 numEdits=0;clearWorld();Menu::open(Menu::NONE);consume();
 airApproach();auto& a=Flight::plane;auto& b=Flight::second;
 for(int k=0;k<480;k++){
  if(k==186){
   if(!a.crashed||!b.crashed)fail("collision reel");
   logline("REEL sky t=%d impacts=%d parts=%d/%d tears=%d/%d",simTick,Flight::contacts.incidents,a.breaks,b.breaks,a.tears,b.tears);
   toggleSplit();diveStart(2,-1.57065f,109,0);a.p.y=101;
  }
  tick();Camera cam;
  if(k<186){
   V centre=(a.p+b.p)*.5f;
   float d=mx(49.f,len(a.p-b.p)*.53f+22);
   cam=look(centre+V{d*.88f,d*(.19f+.0019f*k),d*.46f},centre);
  }else{
   float f=float(k-186);V at=a.p+V{0,mx(0,5-a.p.y),0};
   float d=54.f-.057f*f;
   cam=look(at+V{cosf(.62f+.0023f*f)*d,15.7f-.027f*f,sinf(.62f+.0023f*f)*d},at);
  }
  Audio::reelTick(cam,events,eventCount);Render::GPU::impacts(events,eventCount,drawTime());eventCount=0;
  if(!(k&1)){
   bool was=split;split=false;render(cam,false,0,0);if(!k)targets();split=was;
   glReadPixels(0,0,W,Ht,0x80e0,0x1401,raw);
   if(glGetError()||!put(out,raw,W*Ht*3))fail("movie pixels");
   SwapBuffers(dc);
  }
 }
 closef(out);dealloc(raw);
 if(!a.crashed||!a.impactTick||!Audio::endReel())fail("movie impact");
 logline("MOVIE frames=240 fps=30 strikes=%d tears=%d parts=%d vert=%.3f",Terrain::strikes,a.tears,a.breaks,ab(a.orient().z.y));
}
