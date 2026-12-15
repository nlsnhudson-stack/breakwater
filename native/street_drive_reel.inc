// Four repeatable takes through the same travel(), contacts, particle stream
// and audio mix as play. Script the controls only. Capture one frame per tick.
static void driveReel(){
 start();check(isTest&&W==1920&&Ht==1080,"drive capture resolution");
 struct Take {int ticks; V p,dir;float speed;int id;};
 const Take takes[]={
  {180,{-57,0,.04f},{1,0,0},0,0},
  {155,{-38,0,2.86f},{1,0,0},0,0},
  {116,{11.835f,0,-3.4f},{0,0,1},13,5},
  {149,{36.14f,0,3.46f},{0,0,-1},21,0}
 };
 constexpr int frames=600,bytes=1920*1080*3;
 H file=openf("bell-drive.bgr",true);
 check(valid(file)&&Audio::beginReel(frames),"drive capture setup");
 B* data=make<B>(bytes);
 int k=0,at=0;
 for(auto t:takes){
  numEdits=0;replay=false;clearWorld();visitStreet();consume();
  streetSelectCar(t.id);Menu::act(k==0?Menu::SUNSET:Menu::DAY);
  user.eye=local(t.p+V{0,1.132f,0});user.v=t.speed;user.yaw=atan2f(t.dir.x,-t.dir.z);
  tick();eventCount=0;
  V follow=user.eye;
  float peak=0,slip=0;int contact=-1;
  for(int j=0;j<t.ticks;++j){
   bool drift=!k&&j>=128&&j<143;
   float steer=!k?(j>=124&&j<142?-.49f:j>=142&&j<162?.61f:0):0;
   float throttle=k==0?1.f:k==1&&j<84?1.f:0.f;
   travel(1.f/60,throttle,steer,false,drift);
   tick();
   if(contact<0&&wheelState.panel.count>0)contact=j;
   peak=mx(peak,user.v);slip=mx(slip,ab(wheelState.tyres.lateral));
   follow=follow*.77f+user.eye*.23f;
   V side={-t.dir.z,0,t.dir.x};
   Camera c;
   if(!k)c=getCamera();
   else{
    float t01=float(j)/t.ticks,pan=t01*t01*(3-2*t01);
    V target=follow+t.dir*(k==1?1.1f:k==2?.92f:1.05f);
    V origin=target-t.dir*(5.39f-1.84f*pan)+side*(k==1?(-2.72f-2.56f*clamp((j-61)/19.f,0,1)):k==2?5.65f:5.9f);
    if(k==3){
     // Stay outside the broken window when the sports car enters the shop.
     target.z=mx(target.z,streetOrigin.z-7.57f);
     origin.z=mx(origin.z,streetOrigin.z-1.19f);
    }
    if(k==2)origin.z=mn(origin.z,streetOrigin.z+.27f);
    c=look(origin+V{0,2.31f-.46f*pan,0},target);
   }
   if(k)c.tanHalfY=.469f;
   Audio::reelTick(c,events,eventCount);
   render(c,false,0,0);eventCount=0;
   glReadPixels(0,0,W,Ht,0x80e0,0x1401,data);
   check(!overflowCount&&!glGetError()&&put(file,data,bytes)&&SwapBuffers(dc),"driving reel frame");
   ++at;
  }
  logline("BELL TAKE %d tick=%d hit=%d peak=%.2f slip=%.2f damage=%d edits=%d",k,at,contact,peak,slip,wheelState.panel.count,numEdits);
  ++k;
 }
 closef(file);dealloc(data);
 check(at==frames&&Audio::endReel("Bell-drive.wav"),"drive reel audio");
 logline("BELL DRIVE REEL frames=%d ticks=60 takes=%d",at,k);
}
