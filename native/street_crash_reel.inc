// Exactly one simulation tick per recorded frame. The mount and powertrain
// shots use targeted impacts. The remaining takes drive through real geometry.
static void crashReel(){
 start();check(isTest&&W==1920&&Ht==1080,"damage reel size");
 constexpr int bytes=1920*1080*3;
 B* data=make<B>(bytes);H file=openf("bell-crash.bgr",true);
 check(valid(file)&&Audio::beginReel(600),"damage capture");
 int at=0,row=-1;
 for(int i=ownerStart[63000];i<ownerStart[63001]&&row<0;i++){
  int r=ownerRows[i];if((boxes[r].flags&255)==3&&!Phys::Patch::immune(r))row=r;
 }
 check(row>=streetFirst,"test beam");
 // 128 + 82 + 82 + 94 + 94 + 120 frames
 for(int k=0;k<6;k++){
  bool hub=k==0,bridge=k==1||k==2,van=k==2,pub=k==3||k==4,engine=k==5;
  int ticks=hub?128:bridge?82:pub?94:120;
  numEdits=0;replay=false;user.mode=0;clearWorld();visitStreet();consume();
  streetSelectCar(van?6:k==4?3:0);
  user.yaw=0;user.eye=local({pub?-6.28f:.42f,1.132f,pub?1.34f:bridge?3.27f:hub?4.f:2.f});
  user.v=0;tick();eventCount=0;
  if(bridge){
   float lip=van?1.96f:1.15f;
   Phys::Patch::insertSingle(row,local({.42f,lip+.21f,-.84f}),{2.5f,.21f,.24f},true,-1);
   for(int s=-1;s<=1;s+=2)Phys::Patch::insertSingle(row,local({.42f+s*2.36f,lip*.5f,-.84f}),{.14f,lip*.5f,.24f},true,-1);
   Phys::updateCounts();
  }
  auto& car=Coach::Street::plan(7);
  for(int j=0;j<ticks;j++){
   if(hub&&(j==9||j==34))
    motorImpact(user.eye+V{-car.track,car.radius-1.132f,-car.front},j==9?15:20);
   if(engine&&(j==9||j==28||j==47)){
    int n=(j-9)/19;
    motorImpact(user.eye+V{n&1?.14f:-.14f,.36f-1.132f,-car.l+.18f*n},15.2f);
   }
   if(j==22&&(pub||bridge))user.v=pub?38.f:29.f;
   if((!pub&&!bridge)||j>=22)travel(1.f/60,hub&&j>34&&j<101?1.f:0.f,0,false,false);
   tick();Phys::blend=1;
   float t=float(j)/ticks;
   V p=user.eye;
   Camera c;
   if(pub){
    p.z=mx(p.z,streetOrigin.z-8.42f);
    V eye=p+V{5.77f,2.26f+.97f*t,5.28f};eye.z=mn(eye.z,streetOrigin.z+3.67f);
    c=look(eye,p+V{0,.04f,-.75f});c.tanHalfY=.47f;
   }else if(bridge){
    // Track from the open side of the carriageway, clear of both uprights.
    float follow=clamp((j-35)/14.f,0.f,1.f);
    V eye=p+V{-6.8f+2.08f*follow,1.65f+follow,3.83f+1.86f*follow};
    eye.z=mn(eye.z,streetOrigin.z+4.72f);
    c=look(eye,p+V{0,-.05f,-.3f});c.tanHalfY=van?.451f:.408f;
   }else if(engine){
    c=look(p+V{-4.9f+2.35f*t,1.7f+.45f*t,-4.75f-1.21f*t},p+V{0,-.27f,-.94f});c.tanHalfY=.393f;
   }else{
    c=look(p+V{-5.22f,.86f-.45f*t,-3.8f+1.77f*t},p+V{0,-.47f,-.48f});c.tanHalfY=.369f;
   }
   Audio::reelTick(c,events,eventCount);render(c,false,0,0);eventCount=0;
   glReadPixels(0,0,W,Ht,0x80e0,0x1401,data);
   check(!overflowCount&&!glGetError()&&put(file,data,bytes)&&SwapBuffers(dc),"damage reel frame");
   ++at;
  }
  logline("CRASH TAKE k=%d at=%d speed=%.2f missing=%x wear=%.3f fire=%.3f",k,at,user.v,wheelState.panel.missing,wheelState.panel.wear,wheelState.panel.fire);
 }
 closef(file);dealloc(data);
 check(at==600&&Audio::endReel("Bell-crash.wav"),"damage reel sound");
 logline("BELL CRASH REEL frames=%d ticks=60 takes=6",at);
}
