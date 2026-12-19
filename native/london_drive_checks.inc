// Private fixed-tick London regressions. The carriageways, joins, pavement
// and kerbs are live map rows. Keep unrelated traffic outside the test lane
// so a passing bus cannot turn a suspension regression into a crash test.
namespace LondonDriveQA {
static void run(){
 using BellQA::check;
 check(isTest,"London driving requires private test mode");
 if(split)toggleSplit();
 if(streetMode)leaveStreet();
 Menu::open(Menu::NONE);
 int failed=0;
 auto verify=[&](bool ok,const char* label){
  logline("LONDON DRIVE %s %s",ok?"PASS":"FAIL",label);
  failed+=!ok;
 };
 constexpr float dt=1.f/60;
 int target=-1,second=-1;
 V start={},heading={};
 auto begin=[&](V at,V f,int choice,float speed){
  replay=false;numEdits=0;motorChoice=choice;clearWorld();
  Menu::act(Menu::DAY);memset(keys,0,sizeof keys);Render::weather=0;Render::rain=0;
  target=second=-1;heading=f;
  face(at,at+f);
  check(!streetMode&&groundUser(at,2)&&ab(user.eye.x-at.x)<.01f&&ab(user.eye.z-at.z)<.01f,
        "London driving road fixture");
  motorReset();start=user.eye;user.v=speed;
 };
 int* temporarilyHidden=make<int>(Actors::nCars);int hidden=0;
 auto restoreTraffic=[&](){
  while(hidden)Actors::states[temporarilyHidden[--hidden]].hidden=false;
 };
 auto isolate=[&](){
  for(int i=0;i<Actors::nNear;i++){
   int id=Actors::neighbours[i];
   if(id==target||id==second||id>=Actors::Passage::berth||Actors::states[id].hidden)continue;
   V delta=Actors::states[id].p-user.eye;
   if(ab(dot(delta,heading))<19&&ab(dot(delta,Road::sideOf(heading)))<5){
    temporarilyHidden[hidden++]=id;
    Actors::states[id].hidden=true;
   }
  }
 };
 struct Result {float distance,worst,rise,fall,low,peak;int at,air,unloaded;};
 auto drive=[&](const char* label,int ticks,float throttle,bool shot=false){
  Result r{};r.low=user.v;
  float entry=user.v;
  tick();eventCount=0;
  bool captured=false;
  for(int i=0;i<ticks;i++){
   isolate();
   float y=user.eye.y,v=user.v;
   int priorEdits=numEdits;
   travel(dt,throttle,0,false,false);restoreTraffic();
   if(target>=0&&priorEdits==0&&numEdits){
    auto& hit=Actors::states[target];
    logline("LONDON DRIVE first contact v=%.3f -> %.3f slot_y=%.3f moved=%.4f bodies=%d missing=%x",
      v,user.v,hit.p.y,hit.stride,Phys::bodies.n,Actors::dents[target].missing);
    for(int k=priorEdits;k<numEdits;k++)logline("LONDON DRIVE command=%d at=%.2f/%.2f/%.2f",
      edits[k].id,edits[k].p.x,edits[k].p.y,edits[k].p.z);
   }
   tick();eventCount=0;
   float loss=v-user.v;
   if(loss>r.worst){r.worst=loss;r.at=i;}
   r.low=mn(r.low,user.v);r.rise=mx(r.rise,user.eye.y-y);r.fall=mx(r.fall,y-user.eye.y);
   r.peak=mx(r.peak,user.eye.y-start.y);
   r.air+=!user.grounded;
   auto& g=wheelState.tyres.grip;
   r.unloaded+=g[0]+g[1]+g[2]+g[3]<.001f;
   r.distance=dot(user.eye-start,heading);
   if(shot&&!captured&&(r.distance>6.7f||i==ticks-1)){
    isolate();Phys::blend=1;
    V focus=user.eye+heading*1.45f-V{0,.32f,0};
    auto camera=look(user.eye+V{5.2f,2.14f,5.6f},focus);
    camera.tanHalfY=.433f;
    BellQA::frame(camera,"london-drive-rubble");restoreTraffic();captured=true;
   }
  }
  logline("LONDON DRIVE %s choice=%d ticks=%d start=%.2f/%.2f/%.2f m=%.3f v=%.3f -> %.3f min=%.3f worst_dv=%.3f decel_mps2=%.2f tick=%d rise=%.3f fall=%.3f peak=%.3f air=%d noGrip=%d edits=%d",
   label,motorChoice,ticks,start.x,start.y,start.z,r.distance,entry,user.v,r.low,r.worst,r.worst/dt,r.at,r.rise,r.fall,r.peak,r.air,r.unloaded,numEdits);
  return r;
 };
 // Three independent runs cover painted markings, seams, both directions,
 // a long wheelbase and the heavier van. Coasting exposes an abrupt loss.
 struct Route {V at,f;int choice;float speed;int ticks;};
 constexpr Route runs[]={
  {{-343,1.8f,150},{1,0,0},0,39,70},
  {{-295,1.8f,153},{-1,0,0},8,24,84},
  {{638,1.8f,349},{1,0,0},6,29,94}
 };
 for(auto& route:runs){
  begin(route.at,route.f,route.choice,route.speed);
  auto r=drive("clear",route.ticks,0);
  verify(r.distance>route.speed*dt*route.ticks*.82f&&r.worst<.6f&&r.unloaded<4,"clear route at speed");
 }
 begin({-314,1.8f,147},{0,0,-1},4,11);
 auto kerb=drive("kerb",46,0);
 verify(kerb.distance>7.2f&&kerb.peak>.044f&&kerb.worst<.8f,"real pavement edge");
 // Exercise the graded surface, including both edges. Use the paving
 // regression's real asphalt and keep the depression below a kerb height.
 begin({-305,1.8f,152.625f},{1,0,0},4,9);
 V hollow={-298.125f,.16f,152.625f};
 int road=225936;
 check(road<nbox&&Terrain::paved06(boxes[road]),"London asphalt source");
 bool graded=Terrain::indent06(hollow,hollow,80,true,2.25f,.208f,road)>0;
 float depth=hollow.y-level(hollow+V{0,.12f,0},1,true);
 auto rut=drive("deformed",92,1);
 logline("LONDON DRIVE road deformation=%.4f",depth);
 verify(graded&&depth>.12f&&rut.distance>11.5f&&rut.low>3&&rut.worst<4,"cross shallow road damage");
 // Loose brick fragments with the existing London masonry material. No
 // scripted velocities or scripted breaks. The vehicle must displace them.
 begin({-332,1.8f,152.625f},{1,0,0},0,21);
 constexpr int brick=3338748;
 check(brick<nbox&&(boxes[brick].flags&255)==3,"London masonry source");
 int middle=-1;
 for(int row=0;row<6;row++)for(int j=-4;j<=4;j++){
  if((row*7+j+4)%3==1&&j)continue;
  float h=.093f+.023f*((row*5+j+4)%4);
  V at=start+V{7.3f+row*.75f,h-1.131f,j*.48f};
  int id=Phys::Patch::insertSingle(brick,at,{.157f,h,.182f},false,-1);
  Phys::bodies[id].asleep=true;
  if(!row&&!j)middle=id;
 }
 Phys::updateCounts();
 V before=Phys::bodies[middle].p;
 auto debris=drive("rubble",62,1,true);
 float shift=len(Phys::bodies[middle].p-before);
 logline("LONDON DRIVE displaced brick=%.3f",shift);
 verify(shift>.12f&&debris.distance>11.6f&&debris.low>2&&debris.worst<12,"drive through loose masonry");
 // Drive into the timber and metal bench on the north footway. The
 // original rows, their surviving parts and all ejected chips stay live.
 begin({-331.48f,1.8f,149},{0,0,-1},4,19);
 check(boxes[5694823].flags==1030,"London bench source");
 auto bench=drive("timber-bench",37,0);
 int torn=0;
 for(int r=5694817;r<=5694832;r++)torn+=removed[r]!=0;
 logline("LONDON DRIVE bench affected=%d/16 wear=%.4f dents=%d",torn,wheelState.panel.wear,wheelState.panel.count);
 verify(torn>=4&&bench.distance>8.75f&&bench.low>3&&bench.low<18.9f&&wheelState.panel.wear>0,
        "bench fractures and slows the vehicle without stopping it");
 {
  int end=simTick,sweeps=0;
  for(int r=0;r<numEdits;r++)sweeps+=edits[r].id==-8&&edits[r].mode==9;
  U before=stateHash();float wear=wheelState.panel.wear,speed=user.v;
  save();numEdits=0;clearWorld();replayStart(true,true);
  bool restored=replay;
  for(int i=0;i<end&&replay;i++){tick();eventCount=0;}
  replayCommands();
  logline("LONDON DRIVE replay sweeps=%d hash=%08x restored=%08x",sweeps,before,stateHash());
  verify(restored&&sweeps>0&&!replay&&simTick==end&&stateHash()==before&&wheelState.panel.wear==wear&&user.v==speed,
         "replay restores material, debris and car damage");
 }
 // An intact load-bearing pier resists a head-on collision. Follow for
 // half a second after contact to detect rebound or renewed penetration.
 begin({-471.8f,1.8f,148},{0,0,-1},4,17);
 check(boxes[783945].flags&256,"London gate pier source");
 auto pier=drive("gate-pier",56,0);
 float clearance=user.eye.z-Actors::halfLength(Road::spec(motorChoice).mesh)-139.115f;
 logline("LONDON DRIVE pier clearance=%.3f cut=%d/%d wear=%.4f dents=%d",clearance,
         int(removed[783944]),int(removed[783945]),wheelState.panel.wear,wheelState.panel.count);
 verify(pier.distance>5.1f&&clearance>-.45f&&pier.low>-.1f&&ab(user.v)<.18f&&
        (removed[783944]||removed[783945])&&wheelState.panel.wear>0,
        "pier damaged but arrests vehicle without rebound");
 // Stage a real parked saloon on the same road and retain its normal damage
 // and motion code. Compare a glancing outer corner with a square rear hit.
 for(int pass=0;pass<2;pass++){
  begin({-332,1.8f,152.625f},{1,0,0},4,pass?11.f:16.f);
  for(int id=Actors::nRoad;id<Actors::Passage::berth;id++)
   if(Actors::states[id].parked&&Actors::seeds[id].kind==0){target=id;break;}
  check(target>=0,"London parked saloon");
  auto& car=Actors::states[target];
  float span=Actors::halfWidth(0)+mx(motorHalf().x,Actors::halfWidth(0));
  car.p=start+V{9,-1.132f,pass?0.f:span-.086f};
  car.dir=heading;car.hidden=false;V at=car.p;
  auto r=drive(pass?"parked-rear":"parked-graze",54,0);
  if(pass){
   Phys::blend=1;
   auto camera=look(user.eye+V{3.95f,1.39f,5.85f},user.eye+V{1.94f,-.26f,0});
   camera.tanHalfY=.435f;
   BellQA::frame(camera,"london-drive-damage");
  }
  float moved=len(car.p-at);
  logline("LONDON DRIVE parked=%d shift=%.3f dents=%d",target,moved,Actors::dents[target].count);
  if(pass){
   verify(Actors::dents[target].count&&r.low<10&&r.distance<9+moved,"rear contact slows car without tunnelling");
   verify(dot(car.p-at,heading)>.01f&&r.worst<8.8f,"rear bumper transfers motion without abrupt arrest");
  }
  else verify(r.distance>10&&r.low>8&&r.worst<6,"parked flank retains forward motion");
 }
 // Give a real route slot a known initial speed directly before contact.
 // The same update, body damage, post-impact slide and save state used by
 // gameplay must take over. A second car catches the first in the last run.
 for(int pass=0;pass<3;pass++){
  begin({-332,1.8f,152.625f},{1,0,0},4,16);
  tick();eventCount=0;
  for(int i=0;i<Actors::nRoad;i++)if(Actors::seeds[i].kind==0){
   if(target<0)target=i;else {if(pass==2)second=i;break;}
  }
  check(target>=0&&(pass!=2||second>=0),"London moving saloon slots");
  float span=2*Actors::halfLength(0);
  auto stage=[&](int id,float x,float speed,V dir){
   auto& a=Actors::states[id];a.p=start+V{x,-1.132f,0};a.dir=dir;
   a.speed=speed;a.moving=speed>0;a.hidden=false;a.parked=id==second;
   for(int j=0;j<Actors::nNear;j++)if(Actors::neighbours[j]==id)return;
   Actors::neighbours[Actors::nNear++]=id;
  };
  stage(target,span+.022f,pass==0?4.f:pass==1?16.f:0.f,pass==1?-heading:heading);
  if(second>=0)stage(second,2*span+.27f,0,heading);
  auto& car=Actors::states[target];
  V original=car.p;
  V next=second>=0?Actors::states[second].p:V{};
  isolate();travel(dt,0,0,false,false);restoreTraffic();
  float outgoing=user.v,recipient=dot(londonVelocity(car),heading);
  int damage=Actors::dents[target].count;
  for(int j=0;j<11;j++){isolate();tick();restoreTraffic();eventCount=0;}
  float shifted=dot(car.p-original,heading);
  float forwarded=second>=0?dot(Actors::states[second].p-next,heading):0;
  logline("LONDON DRIVE pair=%d incoming=16 driver=%.3f other=%.3f shift=%.3f next=%.3f wear=%.4f/%.4f dents=%d/%d",
   pass,outgoing,recipient,shifted,forwarded,wheelState.panel.wear,Actors::dents[target].wear,wheelState.panel.count,damage);
  verify(damage>0&&wheelState.panel.count>0&&wheelState.panel.wear>0&&Actors::dents[target].wear>0,
         "both Bell shells absorb collision damage");
  if(pass==0)verify(outgoing>6&&outgoing<12&&recipient>6&&recipient<12&&shifted>.45f&&shifted<2.5f,
                    "moving rear collision shares momentum and stays off route");
  if(pass==1)verify(outgoing>=-.02f&&outgoing<.35f&&ab(recipient)<.35f&&ab(shifted)<.1f,
                    "opposed equal cars stop without reverse kick");
  if(pass==2)verify(Actors::dents[second].count>0&&forwarded>.05f&&shifted>0&&shifted<span,
                    "secondary car receives impact and moves");
 }
 // Original London parking slot, in place. Save on the first shove, before
 // another tick can hide a missing patch by re-sampling the parking data.
 begin({-3.62f,1.8f,68.5f},{0,0,1},4,3.7f);
 target=Actors::nRoad;
 auto& parked=Actors::states[target];
 V original=parked.p;
 tick();eventCount=0;
 for(int i=0;i<58&&len(parked.p-original)<.001f;i++){
  isolate();travel(dt,0,0,false,false);restoreTraffic();tick();eventCount=0;
 }
 V saved=parked.p,driver=user.eye;
 int dents=Actors::dents[target].count,stop=simTick;
 logline("LONDON DRIVE nudge slot=%d tick=%d moved=%.4f dents=%d",target,stop,len(saved-original),dents);
 verify(len(saved-original)>.001f&&dents>0,"low-speed shove in London parking bay");
 save();numEdits=0;clearWorld();
 replayStart(true,true);bool loaded=replay;
 for(int i=0;i<stop&&replay;i++){tick();eventCount=0;}
 replayCommands();
 verify(loaded&&!replay&&simTick==stop&&len(parked.p-saved)<.0001f&&
        len(user.eye-driver)<.0001f&&Actors::dents[target].count==dents,"parked pose and damage after disk reload");
 logline("LONDON DRIVE failures=%d",failed);
 check(!failed,"London driving regression");
}
} // namespace LondonDriveQA
