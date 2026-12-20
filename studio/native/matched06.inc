// Common camera and simulation protocol used on the preserved 0.5 and current source.
void matched06(){
 auto snap=[](const char*name,V p,V target){
  Camera c=look(p,target);render(c,false,0,0);targets();capture(name);SwapBuffers(dc);
  logline("MATCH %s eye=%.2f,%.2f,%.2f aim=%.2f,%.2f,%.2f rows=%d static=%d",name,p.x,p.y,p.z,target.x,target.y,target.z,submitted,staticCount);
 };
 spot(3);tick();
 for(int k=0;k<10;k++){
  char file[60];sprintf(file,"horizon%02d.tga",k);float z=2310.f-k*92;
  snap(file,{145,338,z},{-28,58,z-1180});
 }
 snap("turn.tga",{145,341,1482},{775,20,2340});
 snap("overhead.tga",{145,620,920},{-65,5,428});
 snap("street06.tga",{-267,1.84f,155},{-260,32,191});
 snap("promenade.tga",{-158,49,316},{-270,24,155});
 snap("cedar.tga",{488.93f,5.53f,1339.619f},{483,4.9f,1338});
 snap("shops06.tga",{-534,1.95f,-415},{-514,4.14f,-416});
 Render::daylight=.32f;snap("sunset06.tga",{-158,49,316},{-270,24,155});
 Render::weather=3;Render::daylight=0;snap("rain06.tga",{-534,1.95f,-415},{-514,4.14f,-416});
 Render::weather=0;Render::daylight=1;
 Flight::startMode=2;Flight::spawn(2);tick();
 auto p=Flight::plane.p;snap("airframe.tga",p+V{29,7,-33},p);
 Flight::plane.cockpit=1;render(getCamera(),false,0,0);capture("pilot06.tga");SwapBuffers(dc);
 logline("MATCH DONE");
}
