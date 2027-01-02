// --map-sound: a few seconds at each kind of place, kept as WAV files.
namespace SoundQA {
using namespace BellQA;
static void hushed(){auto& s=Audio::Mixer::requestedScene;s.panic=s.murmur=0;for(auto& c:s.calls)c.gain=0;} // the same without voices, to compare
static void heard(int k){static U last;for(auto& c:Audio::Mixer::requestedScene.calls)if(c.gain>0&&c.id>last){last=c.id;logline("SOUND call %u at %.2f s kind=%d pitch=%.0f size=%.2f away=%.1f m side=%.2f level=%.3f",c.id,float(k/60.),c.kind,c.hz,c.size,c.dist,c.pan,c.gain);}if(k%60==0)logline("SOUND panic tick=%d fright=%.2f murmur=%.2f",k,Audio::Mixer::requestedScene.panic,Audio::Mixer::requestedScene.murmur);}
static void all(){
 BellQA::mapStart();const int only=option("--sound=",-1);char name[60];int bad=0;
 struct Take {const char* name;V p,to;int model;bool inside;int light;};
 static const Take takes[]={{"a320-cabin",{0,320,0},{100,320,0},2,true,0},{"a380-cabin",{0,320,0},{100,320,0},7,true,0},{"f35-cockpit",{0,320,0},{100,320,0},5,true,0},{"concorde-outside",{0,320,0},{100,320,0},6,false,0},
  {"high-street",{-262,1.7f,58},{-230,2,71},0,false,0},{"park",{-740,1.7f,300},{-700,1.7f,320},0,false,0},{"market-blast",{2641,1.7f,-2580},{2650,1,-2612},0,false,0},{"airport",{-3200,2,-60},{-3300,2,-160},0,false,0},{"rain",{-262,1.7f,58},{-230,2,71},0,false,2},{"car",{0,0,0},{0,0,0},-1,false,0},
  {"panic",{2641,1.7f,-2580},{2650,1,-2612},-2,false,0},{"panic-street",{-262,1.7f,58},{-230,2,71},-2,false,0},{"panic-quiet",{2641,1.7f,-2580},{2650,1,-2612},-2,false,0},{"siren",{-262,1.7f,58},{-230,2,71},0,false,0},{"materials",{-262,1.7f,58},{-230,2,71},0,false,0},
  {"footsteps",{0,2,0},{0,2,-8},0,false,0},{"crash-surfaces",{0,2,0},{0,2,-8},0,false,0},
  {"flight-wind",{0,2,0},{0,2,-8},0,false,0},{"motors",{0,2,0},{0,2,-8},0,false,0},
  {"quay-rail",{0,2,0},{0,2,-8},0,false,0},{"coast-fire",{0,2,0},{0,2,-8},0,false,0},
  {"window",{0,2,0},{0,2,-8},0,false,0},{"shelter",{0,2,0},{0,2,-8},0,false,0},
  {"shots",{0,2,0},{0,2,-8},0,false,0},{"collapse",{0,2,0},{0,2,-8},0,false,0},
  {"spaces",{0,2,0},{0,2,-8},0,false,0},
  {"rescue",{0,2,0},{0,2,-8},0,false,0},{"helicopter",{0,2,0},{0,2,-8},0,false,0},
  {"rockets",{0,2,0},{0,2,-8},0,false,0},{"air-crash",{0,2,0},{0,2,-8},0,false,0},
  {"contact",{0,2,0},{0,2,-8},0,false,0},
  {"park-gallopers",{1262,1.7f,-1068},{1260,2,-1082},0,false,0},{"park-pirates",{1136,1.7f,-1050},{1136,4,-1027},0,false,0},{"park-west",{1132,1.7f,-1172},{1128,2,-1151},0,false,0},{"park-space",{1290,1.7f,-1180},{1300,2,-1195},0,false,0},{"park-comet",{1160,1.7f,-1205},{1160,20,-1240},0,false,0},{"park-band",{1190,1.7f,-1060},{1190,1.5f,-1066},0,false,0}};
 for(int i=0;i<int(sizeof takes/sizeof *takes);i++){
  if((only>=0&&only!=i)||i<option("--sound-from=",0)||i>option("--sound-to=",99))continue;auto& t=takes[i];clearWorld();visitStreet();consume();Render::weather=t.light;const bool panic=t.model==-2;const int ticks=i==15?960:i>=15?720:panic?720:i==6?660:420;const V eye=streetOrigin+t.p,to=streetOrigin+t.to;
  if(t.model>0){Flight::launch06(0,t.model,false);auto& a=Flight::plane;a.p=eye;a.v=norm(to-eye)*130;a.throttle=.9f;a.rpm=.9f;a.cockpit=t.inside;}else{user.mode=0;V e=eye;const float g=floorY(e+V{0,6,0},14);if(g>-900)e.y=g+1.7f;user.eye=e;const V f=norm(to-eye);user.yaw=atan2f(-f.z,f.x);user.pitch=0;if(t.model==-1){check(WorldTraffic::bring(0),"Room for a car");StreetMotor::board(0);}}
  for(int k=0;k<60;k++){tick();eventCount=0;}
  if(!Audio::beginReel(ticks))fail("sound check");const V at=user.eye;
  for(int k=0;k<ticks;k++){if(!t.model||panic){user.mode=0;user.eye=at;}if(t.model==-1){keys['W']=k>60&&k<330;keys['S']=0;}if(t.model==-1){const float v=k<60?0.f:k<300?(k-60)*.13f:mx(0,31-(k-300)*.4f);Audio::streetTyres(v,k>360?4.f:0,k>60&&k<300?.9f:0,k>300?.8f:0,1,{false,false,false,false,bool(k>200)});}
   if(i==14){
    V point=at+forward(user.yaw)*6;
    if(k==30)Audio::cue(Audio::Tinkle,point,1);
    if(k==120)Audio::cue(Audio::Collapse,point,.9f);
    if(k==210){
     if(Audio::Mixer::Rubble::started[Audio::Mixer::Rubble::Slab])++bad;
     Phys::landings[0]={point,5100,1200,3,19};
    }
   }
   if(i==6&&k==120)Arsenal::explode(at+forward(user.yaw)*26.f+V{0,.5f,0},{0,1,0},3.2f,0);if(i==6&&k==280)Audio::cue(Audio::BigBlast,at+V{900,0,300},1);if(panic&&k==120)Arsenal::explode(at+forward(user.yaw)*26.f+V{0,.5f,0},{0,1,0},3.2f,0);tick();SoundScene::gather(getCamera(),1.f/60);if(i==12||option("--sound-quiet=",0))hushed();if(i==13){const float x=(k-240)*.27f,d=__builtin_sqrtf(x*x+36);Audio::Mixer::requestedScene.cars[0]={3000,2,k>280?1.f:0.f,1,0,1.25f/(1+d*.022f)*(k<390),clamp(x/d,-1,1),d,x<0?1.05f:.96f};}if(option("--sound-shut=",0))Audio::Mixer::requestedScene.muffle=.8f;if(panic)heard(k);
   if(i>=15&&i<31){
    using namespace Audio::Mixer;
    auto& s=requestedScene;s={};s.volume=1;s.size=1;s.decay=.75f;s.wet=.07f;
    if(i==15&&(k%120<60?k%30==6:k%15==6)){
     constexpr int surface[]={TapStone,TapSoft,TapWood,TapMetal,TapBrick,TapGlass,TapAsphalt,TapWater};
     bool run=k%120>=60;
     s.taps[s.tapN++]={surface[k/120],run?.43f:.29f,(k/(run?15:30))%2?.16f:-.16f,.92f+.03f*((k/15)%5)};
    }
    if(i==16&&k%90==12){
     constexpr U material[]={0,3,4,5,6,1,65540,8};
     Audio::streetCarImpact(at+V{0,0,-4},19,2,material[k/90],1.25f);
    }
    if(i==26){
     s.wallL=8;s.wallR=19;s.wet=.13f;
     if(k>=20&&k<125)s.ladder={3,.62f,-.41f,4,1};
     if(k>=152&&k<360)s.saw={7,.35f,.34f,7,1};
     if(k>=300)s.police={9,.57f,-.36f,5,1};
     if(k>490&&k<610)s.murmur=.9f;
     if(k>490&&k<610)s.calls[0]={8,678,2,.28f,.61f,9,213,1,1,1,false};
    }
    if(i==30){
     V p=at+V{0,0,-3};
     if(k<240&&k%40==8)s.taps[s.tapN++]={k%80==8?TapLatch:TapHinge,.63f,-.24f,1};
     if(k==248)Audio::cue(Audio::ChargeSet,p,1);
     if(k==300||k==362)Audio::cue(Audio::HammerSwing,p,.68f);
     if(k==315||k==377)Audio::cue(Audio::HammerHit,p,.75f);
     if((k>=426&&k<514)||(k>=561&&k<682))Audio::streetCarImpact(p,0,12,k<514?4:3,1);
    }
    if(i==28){
     if(k==18||k==252||k==492)Audio::cue(Audio::RocketFire,at+V{.3f,0,-1},1);
     if(k>=253&&k<394)s.rocket={1,k<320?.45f:.69f,.08f,1,k<320?.94f:1.14f};
     if(k>=493&&k<534)s.rocket={3,.59f/(1+.08f*(k-493)),.21f,float(k-492),.81f};
     if(k==394||k==534)Audio::cue(Audio::BigBlast,at+V{0,0,k==394?-125.f:-26.f},1);
    }
    if(i==29&&(k==30||k==285||k==546))
     Audio::airImpact(at+V{0,0,-15},1,V{62,-14,0},k==30?1:k==285?2:4);
    if(i==27){
     float pan=clamp((k-208)*.004f,-.8f,.73f);
     s.rotor={7,.55f,pan,38,k<208?1.06f:.96f};
     s.rotorSpeed=clamp((645-k)/335.f,0,1);
     if(k>=310)s.rotorHit={12,.86f,pan,38,1};
    }
    if(i==23&&k%80==18){
     float d=k<320?4.f:k<480?55.f:180.f;
     Audio::cue(Audio::GunShot,at+V{0,0,-d},1);
    }
    if(i==24){
     V p=at+V{0,0,-7};
     if(k==45||k==348)Audio::cue(Audio::Collapse,p,.97f);
     if(k==94||k==398||k==504)Phys::landings[0]={p,5100,1200,3,19};
     if(k==137||k==440)Audio::cue(Audio::Tinkle,p,.65f);
    }
    if(i==25){
     if(k<240)s.wet=.01f;
     else if(k<480){s.wallL=10;s.wallR=17;s.wet=.15f;s.decay=1.1f;}
     else{s.size=.31f;s.wet=.37f;s.decay=.55f;s.muffle=.72f;}
     if(k%240==24)Audio::cue(Audio::BigBlast,at+V{0,0,-15},.83f);
    }
    if(i==17){
     float v=clamp((k-60)*.49f,0,220);
     s.jets[0]={1,2,k<360?.84f:.25f,v,k<570?1.f:0.f,.8f,0,0,1,k<240?1.f:0.f,k>360?.6f:0.f,0};
    }
    if(i==18){
     int n=k%180;
     Audio::streetTyres(clamp((n-15)*.22f,0,31),n>145?5.f:0.f,n>15&&n<143?.91f:0,0,1.4f,
       {false,false,k/180==1,false,false,k/180==2,k/180==3});
    }
    if(i==20){s.sea=.93f;s.wind=.53f;s.leaves=.52f;s.flame=clamp((k-275)*.015f,0,1);s.firePan=.79f;}
    if(i==21){s.jets[0]={1,2,.68f,163,1,.77f,0,0,1};Audio::wind06(k>=130&&k<540?.86f:0,k<360?-.89f:.89f);}
    if(i==22){s.rain=k<320?1:0;s.roof=k>=320?.8f:0;s.roomTone=k>=320?1:0;s.muffle=k>=320?.7f:0;s.city=.53f;}
    if(i==19){
     if(k<360)Audio::marine(8,.86f,750,0,0,.8f,-.4f,1);
     else s.trains[0]={1001,0,mx(0,22-(k-360)*.063f),0,0,.62f,.32f,9,1};
    }
   }
   Audio::reelTick(getCamera(),events,eventCount);eventCount=0;
   if(i==26&&!Audio::Mixer::npcVoices){
    using namespace Audio::Mixer::World3;
    if(response.order.key||callers[0].now.id||air.crowd.speed)++bad;
   }
  }
  if(i==6){
   int arrived=0;
   for(auto& blast:Audio::Mixer::World3::blasts)if(blast.t>0&&len(blast.origin-at)>900)++arrived;
   if(Audio::Mixer::World3::blastCount<2||!arrived)++bad;
  }
  if(i==23&&Audio::Mixer::Rubble::started[Audio::Mixer::Rubble::Shot]!=9)++bad;
  if(i==24&&Audio::Mixer::Rubble::slams<3)++bad;
  if(i==26){
   auto& response=Audio::Mixer::World3::response;
   if(bool(response.order.key)!=Audio::Mixer::npcVoices||!response.ladder.key||!response.cutting)++bad;
  }
  if(i==28&&(Audio::Mixer::World3::blastCount!=2||Audio::Mixer::accepted[Audio::RocketFire]!=3||!Audio::Mixer::World3::response.exhaust.speed))++bad;
  if(i==29&&Audio::Mixer::accepted[Audio::PlaneCrash]!=3)++bad;
  if(i==27&&!Audio::Mixer::World3::response.hit.key)++bad;
  if(i==16&&(Audio::Mixer::accepted[Audio::StreetContact]!=8||Audio::Mixer::StreetImpact::acceptedGlass!=1||!Audio::Mixer::Rubble::started[Audio::Mixer::Rubble::Brush]))++bad;
  if(i==16){
   using namespace Audio::Mixer::Rubble;
   if(!started[CrushBrick]||!started[CrushMetal]||!started[CrushConcrete])++bad;
  }
  if(i==14&&(!Audio::Mixer::Rubble::slams||!Audio::Mixer::accepted[Audio::Tinkle]))++bad;
  {static int16_t spare[2*Audio::Mixer::N];const double t0=now();for(int k=0;k<100;k++){
   // Keep snapshots fresh while benchmarking a sustained scene.
   Audio::Mixer::vehicleAge=0;
   Audio::Mixer::mixBlock(spare);
  }const float ms=float(10*(now()-t0));logline("SOUND %s cost=%.3f ms for each 10 ms",takes[i].name,ms);if(ms>1.5f)++bad;}
  auto& s=Audio::Mixer::requestedScene;logline("SOUND %s city=%.2f leaves=%.2f sea=%.2f wind=%.2f birds=%.2f gulls=%.2f people=%.2f size=%.2f wet=%.2f muffle=%.2f jet=%.2f/%d cars=%.2f %.2f %.2f train=%.2f",t.name,s.city,s.leaves,s.sea,s.wind,s.birds,s.gulls,s.murmur,s.size,s.wet,s.muffle,s.jets[0].gain,s.jets[1].id,s.cars[0].gain,s.cars[1].gain,s.cars[2].gain,s.trains[0].gain);
  if(i>30)logline("SOUND %s tunes=%d %.2f, %d %.2f motor=%.2f",t.name,s.tunes[0].gain>0?s.tunes[0].song:-1,s.tunes[0].gain,s.tunes[1].gain>0?s.tunes[1].song:-1,s.tunes[1].gain,s.motor.gain);
  sprintf(name,"sound-%s.wav",t.name);if(!Audio::endReel(name))++bad;keys['W']=0;Render::weather=0;
 }
 logline(bad?"MAP SOUND FAIL bad=%d":"MAP SOUND PASS bad=%d",bad);if(bad)fail("map sound");
}
}
