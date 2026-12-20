// Record the same unassisted contact solver and combustion progression used
// by a player. Show a one-sided step, two brick piles, the collapsed pub
// and a severe fuel fire. Each take uses a clean private test slot.
static void rubbleReel(){
 start();check(isTest&&W==1920&&Ht==1080,"rubble capture resolution");
 constexpr int frames=600,bytes=1920*1080*3;
 H file=openf("bell-plough.bgr",true);
 check(valid(file)&&Audio::beginReel(frames),"rubble capture setup");
 B* data=make<B>(bytes);
 int at=0,source=-1;
 for(int n=ownerStart[63000];n<ownerStart[63001]&&source<0;n++){
  int r=ownerRows[n];if((boxes[r].flags&255)==3)source=r;
 }
 check(source>=streetFirst,"pub brick");
 for(int k=-1;k<4;k++){
  numEdits=0;replay=false;user.mode=0;clearWorld();visitStreet();consume();
  bool strip=k<0,engine=k==3,dense=k==1,pub=k==2;
  V ride={};int ticks=strip?78:k==0?56:dense?79:pub?127:260;
  if(!engine){
   streetSelectCar(0);user.yaw=0;user.v=strip?8.f:pub?22.f:dense?18.f:14.f;
   user.eye=local({pub?-8.53f:.42f,1.132f,3.27f});tick();eventCount=0;
   if(strip){
    Phys::Patch::insertSingle(source,local({-.53f,.119f,-.64f}),{.47f,.12f,.91f},true,-1);
    Phys::updateCounts();
   }else if(pub){
    check(bellFrontage(63000)>0,"reel frontage");
    for(int i=0;i<480;i++){tick();eventCount=0;}
   }else{
    int height=dense?7:2;
    for(int z=0;z<(dense?15:7);z++)for(int x=-4;x<=4;x++)for(int y=0;y<height;y++){
     U seed=HighStreet::hash(727*(z+1)+x);
     int top=dense?int(mn(mn(z+1,15-z),mn(6+x,6-x)))+int(seed%3):1+int(HighStreet::hash(833*(z+2)+x)%5<2);
     if(y>=top)continue;
     V p=local({.42f+x*.33f,.114f+.228f*y,-.84f-.261f*z});
     int id=Phys::Patch::insertSingle(source,p,{.161f,.113f,.128f},false,-1);
     auto& body=Phys::bodies[id];body.asleep=true;body.chip=true;
    }
    Phys::updateCounts();
   }
   ride=user.eye;
  }else{
   Menu::act(Menu::SUNSET);
   auto& panel=Actors::dents[Actors::nRoad];
   panel.count=6;panel.fire=.28f;panel.fuel=.57f;panel.wear=.76f;panel.crumple[1]=.68f;
   for(int i=0;i<156;i++){
    tick();Render::GPU::impacts(events,eventCount,drawTime());eventCount=0;
   }
  }
  Road::ploughStats={};
  for(int j=0;j<ticks;j++){
   if(!engine)travel(1.f/60,k==0&&j>=8?1.f:0.f,0,false,false);
   tick();Phys::blend=1;
   float t=float(j)/ticks;
   Camera c;
   if(!engine){
    ride=ride*.69f+user.eye*.31f;
    V focus=ride+V{0,-.33f,-1.29f};
    V eye=ride+(pub?V{6.33f,2.25f,1.79f+t*.66f}:dense?V{5.4f,1.72f,2.22f-2*t}:V{-5.91f,1.61f,-3.23f+2*t});
    c=look(eye,focus);c.tanHalfY=.45f;
    if(strip){
     c=look(user.eye+V{-5.79f,1.13f,-2.97f},user.eye+V{0,-.40f,-.48f});
     c.tanHalfY=.364f;
    }
   }else{
    V centre=Actors::states[Actors::nRoad].p;
    c=look(centre+V{-6.86f+3.81f*t,1.68f+t,-3.74f-3.99f*t},centre+V{-1.25f,1.68f,0});
    c.tanHalfY=.49f;
   }
   Audio::reelTick(c,events,eventCount);render(c,false,0,0);eventCount=0;
   glReadPixels(0,0,W,Ht,0x80e0,0x1401,data);
   check(!overflowCount&&!glGetError()&&put(file,data,bytes)&&SwapBuffers(dc),"rubble recording");
   ++at;
  }
  logline("BELL RUBBLE TAKE %d at=%d hits=%d lifts=%d v=%.3f terminal=%d",k,at,Road::ploughStats.hits,
    Road::ploughStats.lifts,user.v,int(Actors::dents[Actors::nRoad].exploded));
 }
 closef(file);dealloc(data);
 check(at==frames&&Audio::endReel("Bell-plough.wav"),"rubble reel audio");
 logline("BELL RUBBLE REEL frames=%d ticks=60",at);
}
