// Shoot a hole in the cabin wall beside the wing, walk between the seats, step
// out through it and along the wing: parked, flying and after a crash.
// --map --wing-walk [--one=N].
namespace WingWalkQA {
using namespace Flight;
static int bad,good;
static void test(bool ok,const char* what,const char* who=""){(ok?good:bad)++;logline("WINGWALK %s %s %s",ok?"PASS":"FAIL",who,what);}
static void go(int n){while(n--){inputSample06(1.f/60);tick();Render::GPU::impacts(events,eventCount,drawTime());eventCount=0;}Phys::blend=1;}
static void stick(float ly,float lx=0){static Pad p;p={};p.ly=short(32767*ly);p.lx=short(32767*lx);pad=p;prior=p;host06=hostPrior06={};}
static void walking(int n,float ly,float lx=0){while(n--){stick(ly,lx);go(1);}stick(0);}
static void shot(const char* n){Phys::blend=1;render(getCamera(),false,0,0);targets();char p[96];sprintf(p,"bell-%s.tga",n);capture(p);BellQA::check(!glGetError()&&SwapBuffers(dc),"wing walk picture");}
// Where along the cabin the wing meets the wall at a height a person can step to.
static float wingRootZ(const State& a,int side,float& rise){
 auto& c=cabin[a.model];float best=99,at=0;const float mid=c.floor;auto& map=deck[a.model];
 for(float z=c.z0+1.2f;z<cabinEnd[a.model]-1.6f;z+=.08f){
  if(chairs[a.model].n>=20){bool gap=true;for(float x=c.aisle+.1f;x<c.half-.3f;x+=.2f)gap&=!seatInWay(a,{side*x,mid,z});if(!gap)continue;}
  bool broad=true;float lo=99,hi=-99;for(int k=0;k<6;k++){V p={side*(c.half+(k<3?.35f:2.5f)),mid,z+(k%3-1)*.7f};const float y=wingHere(p)?map.sample(p,false):-1000.f;const int cell=map.cell(p.x,p.z);if(y<-900||cell<0||(map.support[cell]&&map.support[cell]!=255))broad=false;lo=mn(lo,y);hi=mx(hi,y);}
  if(!broad)continue;V p={side*(c.half+.35f),mid,z};const float d=map.sample(p,false)-mid,cost=ab(d)+ab(z)*.01f;if(cost<best){best=cost;at=z;rise=d;}
 }
 return best<90?at:-999;
}
static void one(int c,int state){
 static const char* states[]={"parked","flying","crashed"};
 for(int side=-1;side<=1;side+=2){
  char who[60],name[60];sprintf(who,"%s %s %s:",Flight::name(c),states[state],side<0?"left":"right");sprintf(name,"%d-%s-%d",c,states[state],side>0);
  user.mode=0;numEdits=0;clearWorld();visitStreet();consume();Menu::open(Menu::NONE);Flight::reset();stick(0);
  if(!book.count){test(false,"an aircraft at the airport",who);return;}
  State b=book.retired[0];b.model=c;for(auto& k:b.spar)k.reach=span(c)*.5f;b.yaw=.4f;b.p.y=streetOrigin.y+World::stands[0].p.y+fleet[c].spec.height+.03f;b.pilot=1;plane=b;book.count=0;user.mode=1;
  if(state){Flight::startMode=state==1?2:1;Flight::launch06(0,c,false);}
  auto& a=plane;auto& s=a.walkers[0];Bind bind(a);go(3);
  if(state==1){a.p=streetOrigin+World::middle+V{0,600,0};a.grounded=0;a.gear=a.gearDown=0;a.throttle=.8f;a.engine=1;a.v=forward(a.yaw)*speed(c)*.9f;go(3);}
  float rise=0;const float z=wingRootZ(a,side,rise);if(z<-900){test(false,"the wing joins the cabin",who);continue;}
  if(!enter(0)){test(false,"into the cabin",who);continue;}
  const float floorY0=cabin[c].floor;s.local={0,floorY0,z};s.v={};s.yaw=side*1.5707963f;s.pitch=-.12f;third06[0]=false;
  Arsenal::pick(0,Arsenal::Launcher);Arsenal::seats[0].picked=-1000;go(4);if(state==1&&side<0){sprintf(name,"seats-%d",c);s.yaw=.35f;go(1);shot(name);s.yaw=side*1.5707963f;sprintf(name,"%d-%s-%d",c,states[state],0);}
  pad={};pad.rt=202;prior={};go(1);stick(0);
  go(7);char n[70];if(state==1){sprintf(n,"blow-%s",name);shot(n);}
  for(int k=0;k<60&&!a.tears;k++)go(1);go(20);if(state==1){sprintf(n,"rush-%s",name);shot(n);V at=a.p+a.orient().rotate({side*(cabin[c].half+6.f),floorY0+2.f,z-5.f});sprintf(n,"gust-%s",name);BellQA::frame(look(at,a.p+a.orient().rotate({side*cabin[c].half,floorY0+.8f,z+1})),n);}
  go(40);if(state==1){s.yaw=side*1.f;s.pitch=0;go(1);sprintf(n,"mask-%s",name);shot(n);s.yaw=side*1.5707963f;s.pitch=-.12f;go(1);sprintf(n,"hole-%s",name);shot(n);
   V at=a.p+a.orient().rotate({side*(cabin[c].half+7.f),floorY0+3.5f,z-6.f});sprintf(n,"out-%s",name);BellQA::frame(look(at,a.p+a.orient().rotate({side*cabin[c].half,floorY0+.8f,z+1})),n);}
  test(a.tears>0,"the rocket opens the wall",who);if(!a.tears)continue;
  if(state==2){auto far=[&](){return s.inside?len(s.local):0;};(void)far;a.p.y+=16;a.grounded=0;a.gear=a.gearDown=0;a.pitch=-.16f;a.assist=0;a.throttle=0;a.v=forward(a.yaw,-.3f)*(speed(c)*.8f);a.engine=0;for(int k=0;k<500&&s.inside&&(!a.crashed||len(a.v)>.4f);k++)go(1);logline("WINGWALK %s crashed=%d speed %.1f bank %.2f up %.2f seam %.1f snapped %d tears %d",who,a.crashed,len(a.v),a.bank,a.orient().y.y,a.seam,a.snapped,a.tears);if(!s.inside){logline("WINGWALK %s thrown out by the crash",who);continue;}go(30);}
  go(30);
  // Thrown about by the crash: back to the aisle, then along it to the hole.
  if(state==2)for(int k=0;k<900&&s.inside&&!s.outside&&(ab(s.local.z-z)>.12f||ab(s.local.x)>cabin[c].aisle);k++){s.yaw=side*1.5707963f;const bool aisle=ab(s.local.x)<cabin[c].aisle*.8f;walking(1,ab(s.local.z-z)<.12f||aisle?0:-clamp(s.local.x*side*4,-1,1),aisle||ab(s.local.z-z)<.12f?clamp((z-s.local.z)*side*3,-1,1):0);if(k%60==0)logline("WINGWALK back %.2f %.2f %.2f",s.local.x,s.local.y,s.local.z);}
  // Out and along the wing.
  if(state==2){sprintf(n,"wreckhole-%s",name);const V at=a.p+V{9,6,9};BellQA::frame(look(at,a.p),n);}
  V was=s.local;float leap=0,far=0;int t=0,out=-1,stood=0,stuck=0;
  for(;t<420&&s.inside;t++){
   // Keep heading for the hole while still inside.
   const float dz=z-s.local.z;walking(1,1,s.outside?0:clamp(dz*side*2.f,-.6f,.6f));if(s.outside&&!s.support&&s.v.y<0&&false)break;if(!s.outside&&s.support&&rise>.7f&&ab(s.local.x)>cabin[c].half-.5f){pad.buttons=4096;prior={};go(1);}if(!s.inside)break;
   const float step=len(s.local-was);leap=mx(leap,step);stuck=step<.002f?stuck+1:0;was=s.local;
   if(s.outside&&out<0)out=t;if(s.outside&&s.support&&ab(s.local.x)>cabin[c].half+.6f)++stood;
   far=mx(far,ab(s.local.x));if(state<2&&stood==40){sprintf(n,"wing-%s",name);shot(n);third06[0]=true;go(1);sprintf(n,"wing3-%s",name);shot(n);third06[0]=false;}
   if(state==2&&t%40==39)logline("WINGWALK at %.2f %.2f %.2f v %.1f %.1f %.1f support %d wall %d %d",s.local.x,s.local.y,s.local.z,s.v.x,s.v.y,s.v.z,s.support,emptySkin({side*cabin[c].half,s.local.y+.3f,s.local.z}),emptySkin({side*cabin[c].half,s.local.y+.9f,s.local.z}));
   if(state==2&&!s.outside&&t%30==29){pad.buttons=4096;prior={};go(1);if(!s.inside)break;} // up over the edge, when it lies on its side
   if(stuck>90&&s.support)break;
  }
  if(state==2&&out<0&&s.inside){for(int i=0;i<a.tears;i++)logline("WINGWALK hole %d %.2f %.2f %.2f half %.2f %.2f %.2f",i,a.hole[i].p.x,a.hole[i].p.y,a.hole[i].p.z,a.hole[i].h.x,a.hole[i].h.y,a.hole[i].h.z);}
  logline("WINGWALK %s z=%.1f rise=%.2f tears=%d out at %d, stood %d ticks, reached %.1f of %.1f, biggest step %.2f, inside=%d outside=%d y=%.2f stuck=%d up=%.2f",who,z,rise,a.tears,out,stood,far,span(c)*.5f,leap,s.inside,s.outside,s.local.y,stuck,a.orient().y.y);
  if(s.inside&&out<0){logline("WINGWALK stuck at %.2f %.2f %.2f want z %.2f hole %.2f %.2f %.2f half %.2f %.2f %.2f empty wall %d %d %d",s.local.x,s.local.y,s.local.z,z,a.hole[0].p.x,a.hole[0].p.y,a.hole[0].p.z,a.hole[0].h.x,a.hole[0].h.y,a.hole[0].h.z,emptySkin({side*cabin[c].half,s.local.y+.3f,s.local.z}),emptySkin({side*cabin[c].half,s.local.y+.9f,s.local.z}),emptySkin({side*cabin[c].half,s.local.y+1.5f,s.local.z}));for(U j=0;j<chairs[c].n;j++){V q=centreOfSeat[c][j]-s.local,e=extentOfSeat[c][j];if(ab(q.x)<e.x+.35f&&ab(q.z)<e.z+.35f&&ab(q.y)<1.4f)logline("WINGWALK  seat %u at %.2f %.2f %.2f size %.2f %.2f %.2f mounted %d",j,q.x,q.y,q.z,e.x,e.y,e.z,CabinKit06::mounted(a,j));}}
  test(out>=0||!s.inside,"out through the hole",who);if(state<2)test(stood>(state==1?15:30)&&far>cabin[c].half+3,"and along the wing",who);
  if(state==0||state==2){go(120);const float ground=bed(user.eye,6.f);test(s.inside||user.eye.y-1.6f>ground-.15f,"never under the ground",who);}
 }
}
static void all(){BellQA::mapStart();bad=good=0;const int only=option("--one=",-1);static const int types[]={2,7,6,1};
 for(int k=0;k<4;k++)if(only<0||only==types[k])for(int s=0;s<3;s++)one(types[k],s);
 logline("WINGWALK %s passed=%d failed=%d",bad?"FAIL":"PASS",good,bad);if(bad)fail("walking out on to a wing");}
}
