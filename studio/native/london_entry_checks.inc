// Native London only. Exercise the same keyboard/pad dispatch, actor tape,
// fixture journal and Bell instance buffer used by a normal drive.
namespace LondonEntryQA {
static void run(){
 using BellQA::check;
 namespace A=Actors;
 check(isTest,"Private London entry test");
 if(split)toggleSplit();
 if(streetMode)leaveStreet();
 Menu::open(Menu::NONE);
 constexpr float dt=1.f/60;
 int cases=0;
 auto reset=[](){
  replay=false;numEdits=0;clearWorld();Menu::act(Menu::DAY);
  memset(keys,0,sizeof keys);consume();pad=prior=host06=hostPrior06={};
  help=pause=watching=false;
 };
 auto press=[](bool padButton){
  consume();prior=pad={};
  if(padButton)pad.buttons=32768;else pressed['V']=true;
  inputSample06(1.f/60);pad=prior={};
 };
 auto painted=[](int id,U expected){
  U mesh=A::seeds[id].kind;int type=Coach::streetType(mesh);
  if(type<9||type>=18||A::colour06(A::seeds[id])!=expected)return false;
  bool driving=A::londonDriver==id;
  auto& batch=driving?Coach::cars[type].batch[0]:A::LondonTraffic::bank[type-9][0].batch;
  int n=batch.n,submitted=Coach::submittedCars;
  if(driving)motorDraw(motorChoice);
  else A::LondonTraffic::submit(A::seeds[id],A::states[id],A::dents[id],A::colour06(A::seeds[id]),0);
  bool ok=batch.n==n+1&&batch[n].rgb==float(expected);
  batch.n=n;Coach::submittedCars=submitted;
  return ok;
 };
 auto owner=[](int id,bool inside){
  int active=0;
  for(int i=0;i<A::Passage::berth;i++){
   auto& a=A::states[i];active+=a.parked&&a.hidden&&a.stride==-1.f;
  }
  auto& a=A::states[id];
  if(id<A::nRoad){
   const auto& lane=A::lanes[A::seeds[id].route];
   int follower=id==int(lane.first)?int(lane.first+lane.count-1):id-1;
   if(follower!=id&&A::roadLeader(follower)==U(id))return false;
  }
  return active==int(inside)&&a.parked&&a.hidden==inside&&
         A::londonDriver==(inside?id:-1)&&user.mode==(inside?2:1);
 };
 auto reload=[&](int id,bool inside,U rgb){
  int t=simTick,editsBefore=numEdits,choice=motorChoice;
  V p=A::states[id].p,eye=user.eye;
  auto d=inside?wheelState.panel:A::dents[id];
  U hash=stateHash();
  save();check(Save06::verify("native-check.bin",false),"London entry save footer");
  numEdits=0;clearWorld();replayStart(true,true);
  check(replay,"London entry load rejected");
  for(int i=0;i<t&&replay;i++){tick();eventCount=0;}
  replayCommands();
  auto& after=inside?wheelState.panel:A::dents[id];
  logline("LONDON ENTRY reload actor=%d driving=%d owner=%d mode=%d edits=%d hash=%08x/%08x",id,inside,A::londonDriver,user.mode,numEdits,hash,stateHash());
  check(!replay&&simTick==t&&numEdits==editsBefore&&stateHash()==hash&&motorChoice==choice&&
        len(user.eye-eye)<.0001f&&len(A::states[id].p-p)<.0001f&&owner(id,inside)&&
        d.count==after.count&&d.wear==after.wear&&d.missing==after.missing&&painted(id,rgb),
        "London entry reload lost vehicle, paint, damage or pose");
 };
 auto beside=[](V p,V f,U mesh,int id){
  for(int side=-1;side<=1;side+=2){
   V q=p+Road::sideOf(f)*(side*(Coach::Street::plan(mesh).w+.64f))+V{0,1.69f,0};
   face(q,p+V{0,.8f,0});
   if(groundUser(q,1)&&len(user.eye-q)<.42f&&londonNearCar()==id)return true;
  }
  return false;
 };
 auto cycle=[&](int id,V p,V f,U rgb,bool button,bool drive,int bay){
  auto& a=A::states[id];U mesh=A::seeds[id].kind;
  auto rows=bay>=0?LondonParked::rows(HighStreet::Outskirts::parkingBays[bay].owner):HighStreet::Outskirts::ParkingRows{};
  auto retired=[&](){
   if(bay<0)return;
   check(numEdits>0&&edits[0].id==-13,"London bay extraction journal");
   for(int r=rows.first;r<rows.end;r++)check(removed[r]!=0,"London bay duplicated a fixture");
  };
  press(button);
  logline("LONDON ENTRY actor=%d kind=%d colour=%x bay=%d pad=%d actual=%d mode=%d",id,mesh,rgb,bay,button,A::londonDriver,user.mode);
  check(owner(id,true)&&Road::spec(motorChoice).mesh==mesh&&len(user.eye-p-V{0,1.132f,0})<.02f&&
        dot(forward(user.yaw),f)>.999f&&painted(id,rgb),"London entry picked wrong vehicle");
  retired();
  if(drive){
   for(int j=0;j<16;j++){travel(dt,1,0,false,false);tick();eventCount=0;}
   check(dot(user.eye-p,f)>.12f,"London entry blocked by hidden driver");
   motorImpact(user.eye+f*Coach::Street::plan(mesh).l-V{0,.54f,0},4);
   check(wheelState.panel.count>0,"London entry bumper mark");
  }else tick();
  reload(id,true,rgb);retired();
  V parked=user.eye-V{0,1.132f,0};
  press(!button);
  check(owner(id,false)&&len(a.p-parked)<.015f&&len(user.eye-parked)<5&&
        painted(id,rgb)&&(!drive||A::dents[id].count>0),"London exit replaced vehicle");
  for(int i=0;i<4;i++)tick();
  V shift=a.p-parked;shift.y=0;
  check(len(shift)<.003f&&owner(id,false),"London parked vehicle snapped back to route");
  reload(id,false,rgb);retired();
  check(londonNearCar()==id,"London exit outside re-entry reach");
  press(button);
  check(owner(id,true)&&painted(id,rgb)&&(!drive||wheelState.panel.count>0),
        "London entry failed to reuse parked car");
  int takes=0;
  for(int i=0;i<numEdits;i++)takes+=edits[i].id==-13;
  check(takes==int(bay>=0),"London duplicate fixture extraction");
  ++cases;
 };
 reset();
 bool empty=false;
 for(int k=0;k<12&&!empty;k++){
  V p={-331.f+3*k,1.8f,152.6f};
  face(p,p+V{1,0,0});empty=groundUser(p,1)&&londonNearCar()<0;
 }
 check(empty,"London empty road sample");
 V eye=user.eye;
 press(false);press(true);
 check(user.mode==1&&A::londonDriver<0&&numEdits==0&&len(eye-user.eye)<.02f,
       "London vehicle spawned from empty space");
 logline("LONDON ENTRY PASS no nearby vehicle for V and Triangle");
 // The sports and van traffic palettes are selected by seed; a sandbox
 // car must keep the same paint when its parking actor takes over.
 for(int j=0;j<Road::choices;j++){
  int slot=A::reserveStart()+A::fixtureCount+j;
  auto& seed=A::seeds[slot];auto& spec=Road::spec(j);
  logline("LONDON ENTRY sandbox=%d type=%u expected=%06x parked=%06x",j,seed.kind,spec.rgb,A::colour06(seed));
  check(seed.kind==spec.mesh&&A::colour06(seed)==spec.rgb&&A::states[slot].hidden,
        "London sandbox parking changes the vehicle paint or type");
 }
 logline("LONDON ENTRY PASS sandbox paints=%d",Road::choices);
 reset();
 int id=A::nRoad;
 auto& car=A::states[id];
 check(beside(car.p,car.dir,A::seeds[id].kind,id),"London original bay approach");
 cycle(id,car.p,car.dir,A::colour06(A::seeds[id]),false,true,-1);
 for(int k=0;k<2;k++){
  reset();bool found=false;
  for(int row=0;row<A::fixtureCount&&!found;row++){
   V p,f;int kind;U paint;
   if(!LondonParked::driverData(row,p,f,kind,paint)||kind!=(k?11:0))continue;
   id=A::reserveStart()+row;
   if(!beside(p,f,kind,id))continue;
   check(A::states[id].hidden&&A::seeds[id].rgb==paint,"London bay seed");
   cycle(id,p,f,paint,true,false,row);found=true;
  }
  check(found,"London suburban bay approach");
 }
 reset();
 // Let the real signals and traffic queue stop a car, without changing
 // its state or route just to satisfy the boarding speed threshold.
 for(int i=0;i<88;i++){tick();eventCount=0;}
 int route=-1;
 for(int i=0;i<A::nRoad&&route<0;i++){
  auto& a=A::states[i];U mesh=A::seeds[i].kind;
  if(a.hidden||a.parked||ab(a.speed)>2.9f||mesh==1||londonChoice(mesh)<0)continue;
  if(A::lanes[A::seeds[i].route].count<2)continue;
  if(beside(a.p,a.dir,mesh,i))route=i;
 }
 check(route>=0,"London real slow traffic approach");
 auto& t=A::states[route];
 cycle(route,t.p,t.dir,A::colour06(A::seeds[route]),true,false,-1);
 logline("LONDON ENTRY PASS cases=%d original=1 close=2 route=1",cases);
}
}
