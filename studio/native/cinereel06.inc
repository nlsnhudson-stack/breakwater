// Short in-engine capture. Same road contact, structural commands and audio
// mixer as gameplay. One output image per two 60 Hz physics steps.
void cineReel06(){
 H out=openf("cinema06.bgr",true);
 if(!valid(out)||!Audio::beginReel(600))fail("capture setup");
 B* raw=make<B>(W*Ht*3);
 auto take=[&](int i,Camera c){
  tick();Audio::reelTick(c,events,eventCount);
  Render::GPU::impacts(events,eventCount,drawTime());eventCount=0;
  if(i%2)return;
  render(c,false,0,0);
  glReadPixels(0,0,W,Ht,0x80e0,0x1401,raw);
  if(glGetError()||!put(out,raw,W*Ht*3))fail("capture frame");
  SwapBuffers(dc);
 };
 V apron={488,1.8f,1349},front={0,0,-1};
 auto spawn=[&](int i){
  motorChoice=i;motorReset();face(apron,apron+front);
  if(!groundUser(apron,2))fail("film spawn");
 };
 spawn(0);V p=user.eye;
 for(int i=0;i<120;i++){
  if(i==42)motorImpact(p+V{.81f,-.46f,-2.31f},32);
  take(i,look(p+V{5.6f,.72f+.01f*i,-2.9f-.018f*i},p+V{0,-.32f,-.12f}));
 }
 clearWorld();numEdits=0;spawn(3);p=user.eye;
 for(int i=0;i<120;i++){
  if(i==18)user.v=29;
  if(i>=18)travel(1.f/60,1,0,false,false);
  float t=clamp((i-18)/38.f,0,1);
  take(i,look(p+V{4.1f,1.75f+t*.31f,3.6f-7*t},p+V{0,-.22f,-3.f-6*t}));
 }
 clearWorld();numEdits=0;spot(3);
 for(int i=0;i<360;i++){
  if(i==48)scenario(5);
  float f=i/360.f;
  Camera c=look({529+20*f,50-15*f,1449-45*f},{537,24-22*f,1341});
  if(i>=106)c=look({513-23*f,10+3*f,1388-21*f},{505,29-26*f,1332});
  take(i,c);
 }
 closef(out);dealloc(raw);if(!Audio::endReel())fail("capture audio");
 logline("CINEREEL06 frames=300");
}
