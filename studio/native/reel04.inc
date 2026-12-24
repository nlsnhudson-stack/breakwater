// Render deterministic 60 Hz game actions and take every second frame.
void motion04(){
 if(W!=1920||Ht!=1080)fail("movie dimensions");
 if(!Audio::beginReel(480))fail("offline movie audio");
 H out=openf("footage.bgr",true);if(!valid(out))fail("movie");
 B* raw=make<B>(W*Ht*3);
 auto reset=[](){numEdits=0;clearWorld();};
 reset();face({493,17,1416},{493,17,1336});pointCamera(getCamera(),false);Toy::selected=12;
 if(!Toy::use(4))fail("movie tool");
 for(int k=0;k<480;k++){
  Camera cam=look({535-k*.07f,26,1371},{493,17,1341});
  if(k>=100&&k<176)cam=look({448,23,1291},{493,16,1328-.36f*(k-100)});
  if(k==176){reset();for(int j=ownerStart[10749];j<ownerStart[10750];j++){
   const auto& b=boxes[ownerRows[j]];
   if((b.flags&256)&&!(b.flags&Phys::Structure::fixedFlags)&&!(b.group%100)&&b.p.z<1332)
    execute({simTick,0,b.p,{0,0,1},.83f},true);
  }}
  if(k>=176)cam=look({424+.042f*(k-176),31-.038f*(k-176),1293-.032f*(k-176)},{493,24-.03f*(k-176),1334});
  tick();Audio::reelTick(cam,events,eventCount);Render::GPU::impacts(events,eventCount,drawTime());eventCount=0;
  if(k%2==0){
   render(cam,false,0,0);if(!k)targets();
   glReadPixels(0,0,W,Ht,0x80e0,0x1401,raw);
   if(glGetError()||!put(out,raw,W*Ht*3))fail("motion output");
   SwapBuffers(dc);
  }
 }
 closef(out);dealloc(raw);logline("MOVIE frames=240 fps=30 members=%d",Phys::pieces);
 if(!Audio::endReel())fail("movie soundtrack");
}
