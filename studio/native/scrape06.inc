// One fixed lens. Expose wall contact in successive 60 Hz world steps.
void scrape06(){
 clearWorld();numEdits=0;Flight::estateTest(2);
 auto& a=Flight::plane;a.p.x=464;user.eye=a.p;
 for(int n=1;n<=300;n++){
  tick();Render::GPU::impacts(events,eventCount,drawTime());eventCount=0;
  if(n==65||n==148||n==300){
   auto& part=a.piece[7];
   if(part.away){
    char file[40];sprintf(file,"span%03d.tga",n);
    Camera view=look({481.8f,16.15f,1334},part.p);
    render(view,false,0,0);capture(file);SwapBuffers(dc);
    sprintf(file,"skin%03d.tga",n);
    render(look({477.5f,15.48f,1333},part.p),false,0,0);capture(file);SwapBuffers(dc);
    sprintf(file,"wall%03d.tga",n);
    render(look({475.8f,16.05f,1341.3f},part.p),false,0,0);capture(file);SwapBuffers(dc);
   }
  }
  if((n>=40&&n<=66)||n==85||n==145||n==300){
   logline("EDGE %d x=%.3f y=%.3f z=%.3f vx=%.4f rate=%.4f reach=%.3f strain=%.3f strikes=%d tip=%d tipXYZ=%.3f,%.3f,%.3f hits=%d edits=%d digest=%08x",n,a.p.x,a.p.y,a.p.z,a.v.x,a.yawRate,a.spar[3].reach,a.spar[3].strain,a.spar[3].strikes,a.piece[7].away,a.piece[7].p.x,a.piece[7].p.y,a.piece[7].p.z,toolHits,numEdits,stateHash());
   if(n<=57||n==61||n==66||n==85||n==145||n==300){
    char file[50];sprintf(file,"edge%03d.tga",n);
    Camera c=look({462,24,1347},{476,17,1335});render(c,false,0,0);targets();capture(file);SwapBuffers(dc);
    sprintf(file,"joint%03d.tga",n);
    c=look({470,21.5f,1346},{476.6f,17.3f,1337});render(c,false,0,0);targets();capture(file);SwapBuffers(dc);
   }
  }
 }
}
