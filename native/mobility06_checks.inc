// Hidden native regression scenes. Use real kerbs, then isolate controlled
// rigid bodies above London so traffic cannot affect the results.
void mobility06(){
 constexpr float dt=1.f/60;
 int failures=0,checks=0;
 auto check=[&](bool pass,const char* label){
  ++checks;if(!pass)failures++;
  logline("MOBILITY %s %s",pass?"PASS":"FAIL",label);
 };
 auto reset=[](){
  numEdits=0;replay=false;clearWorld();Menu::open(Menu::NONE);
  memset(keys,0,sizeof keys);motorChoice=0;motorReset();
 };
 reset();
 int routes=0,passed=0;
 for(int i=0;i<Details::Joinery06::limit&&routes<40;i++){
  if(Details::Joinery06::roles[i]!=Details::Joinery06::Curb)continue;
  auto& b=boxes[i];float yaw=b.s.x>b.s.z?0:1.57079633f;
  V d=forward(yaw),p=b.p-d*1.12f;
  float y=level(p+V{0,.61f,0},1.2f);
  float cap=b.p.y+.5f*b.s.y;if(y>cap-.055f||y<cap-.35f)continue;
  bool open=true;
  for(int k=0;k<=24;k++){
   V u=p+d*(.095f*k);u.y=cap+.89f;
   if(overlap(u,{.255f,.85f,.255f})||level(u,1.5f)<cap-.36f)open=false;
  }
  if(!open)continue;
  ++routes;user={{p.x,y+1.692f,p.z},yaw,0,0,0,1,true};
  float peak=y;bool ground=true;
  for(int k=0;k<60;k++){
   travel(dt,k<30?1:-1,0,false,false,routes%2);
   peak=mx(peak,user.eye.y-1.692f);ground&=user.grounded;
   if(k==29)ground&=dot(user.eye-p,d)>2.18f;
  }
  bool good=ground&&peak>=cap-.005f&&ab(dot(user.eye-p,d))<.04f&&ab(user.eye.y-y-1.692f)<.025f;
  passed+=good;
  if(!good)logline("KERB row=%d start=%.3f cap=%.3f peak=%.3f end=%.3f ground=%d",i,y,cap,peak,user.eye.y-1.692f,ground);
 }
 logline("KERB round trips=%d passed=%d",routes,passed);
 check(passed==routes&&routes>=10,"walk up and down London kerbs with both players");
 auto box=[](V p,V h,bool fixed=false){
  int i=Phys::Patch::insertSingle(0,p+V{0,650,0},h,fixed,-1);
  auto& b=Phys::bodies[i];b.asleep=true;b.mass=mx(.035f,8*h.x*h.y*h.z);
  return i;
 };
 auto base=[&](bool drive){
  box({0,-.25f,0},{8,.25f,15},true);
  user={{0,650+(drive?1.132f:1.692f),0},0,0,0,0,drive?2:1,true};
 };
 reset();base(false);
 for(int i=0;i<7;i++){
  float h=.14f+.18f*(i<4?i:6-i);
  int j=box({0,h*.5f,-1.f-i*.72f},{.83f,h*.5f,.33f});
  auto& b=Phys::bodies[j];b.r=Phys::rotation(.08f,.05f,i%2?.17f:-.14f);b.ext=b.r.extent(b.half);
 }
 Phys::updateCounts();float peak=0;bool grounded=true;
 for(int i=0;i<90;i++){
  travel(dt,1,0,false,false);peak=mx(peak,user.eye.y-651.692f);grounded&=user.grounded;
 }
 logline("WALK travel=%.3f peak=%.3f end=%.3f grounded=%d",-user.eye.z,peak,user.eye.y-651.692f,grounded);
 check(user.eye.z<-6.8f&&grounded&&peak>.65f&&ab(user.eye.y-651.692f)<.012f,"walk across uneven rotated rubble");
 reset();base(false);box({0,.45f,-1.5f},{1,.45f,.5f},true);Phys::updateCounts();
 for(int i=0;i<30;i++)travel(dt,1,0,false,false);
 check(user.eye.z>-.76f&&user.eye.z<-.55f&&user.grounded,"no automatic climb up a high wall");
 user.eye={0,652.592f,-1.5f};bool fell=false;
 for(int i=0;i<16;i++){travel(dt,1,0,false,false);fell|=!user.grounded&&user.vy<0;}
 check(fell&&user.eye.y>652.1f,"steep drop uses gravity");
 reset();base(false);
 box({0,.1f,-1.4f},{1,.1f,.6f},true);box({0,2.1f,-1.4f},{1,.1f,.6f},true);Phys::updateCounts();
 float maxJump=0,previousEye=user.eye.y;
 for(int i=0;i<40;i++){
  travel(dt,1,0,false,false);
  float y=getCamera().eye.y;maxJump=mx(maxJump,ab(y-previousEye));previousEye=y;
 }
 logline("STEP CAMERA maxDelta=%.3f",maxJump);
 check(maxJump<.12f,"camera eases over a 20 cm step in both directions");
 check(user.eye.z<-3.f,"underpass with enough headroom for the actual step");
 auto course=[&](int rows,bool reverse){
  base(true);
  for(int i=0;i<rows;i++){
   int across=i?5:1,layers=i?3:1;
   for(int side=0;side<across;side++)for(int k=0;k<layers;k++)
    box({(side-(across-1)*.5f)*.536f,.252f+k*.507f,(3.4f+i*.54f)*(reverse?1.f:-1.f)},{.248f,.25f,.25f});
  }
  Phys::updateCounts();
 };
 for(int r=0;r<3;r++){
  bool reverse=r==2;int rows=r==1?10:1;reset();course(rows,reverse);
  float dir=reverse?1.f:-1.f;user.v=reverse?-8:15;
  V start=Phys::bodies[1].p;float first=0,hit=0;int stopped=0;bool bounce=false;
  for(int j=0;j<(rows>1?100:26);j++){
   float prior=user.v;travel(dt,rows>1?1:0,0,false,false);
   if(!first&&numEdits){first=ab(prior);hit=ab(user.v);}
   if(user.v*dir>.001f)bounce=true;
   if(ab(user.v)<.02f)stopped++;
   tick();eventCount=0;
  }
  float dist=dir*user.eye.z,shift=len(Phys::bodies[1].p-start);
  logline("DRIVE rows=%d reverse=%d travel=%.3f entry=%.3f hit=%.3f final=%.3f moved=%.3f stopped=%d bounce=%d edits=%d",
      rows,reverse,dist,first,hit,user.v,shift,stopped,bounce,numEdits);
  if(rows==1)check(!bounce&&hit<first&&hit>first*.55f&&dist>2.2f&&shift>.52f,
    reverse?"reverse pushes loose debris":"single piece moves while car retains momentum");
  else{
   // Measure reach at the actual front bumper. The first brick starts
   // at 3.15 m and the first five-wide row starts 0.54 m further on.
   float bumper=dist+Actors::halfLength(Road::spec(motorChoice).mesh);
   check(!bounce&&bumper>3.15f+.54f&&dist<4.7f&&stopped>30&&shift>.26f&&
         first>0&&hit>first*.55f&&hit<first&&ab(user.v)<.02f,
         "displace lead brick, enter the packed row and come to rest");
  }
  if(rows>1){
   U digest=stateHash();int frames=simTick;save();reset();replayStart(true,true);
   bool loaded=replay;course(rows,reverse);
   for(int j=0;j<frames;j++){tick();eventCount=0;}
   replayCommands();
   check(loaded&&!replay&&stateHash()==digest,"saved bumper impulses reproduce the same rigid bodies");
  }
 }
 for(int j=0;j<3;j++){
  reset();base(true);user.yaw=.76f;
  V f=forward(user.yaw),r={-f.z,0,f.x};
  int id=box(f*3.6f+r*.36f+V{0,.22f,0},{.23f,.22f,.23f},j==2);
  Phys::updateCounts();V origin=Phys::bodies[id].p,start=user.eye;
  user.v=j==0?1.6f:j==1?24.f:4.f;
  for(int k=0;k<(j==1?20:65);k++){
   travel(dt,j==2?0:1,0,false,false);tick();eventCount=0;
  }
  V diff=Phys::bodies[id].p-origin;
  float moved=dot(diff,f),across=dot(diff,r),travelled=dot(user.eye-start,f);
  logline("ANGLE scene=%d travel=%.3f forward=%.3f sideways=%.3f v=%.3f edits=%d",j,travelled,moved,across,user.v,numEdits);
  if(j==2)check(travelled<1.1f&&len(diff)<.001f,"anchored blocks remain fixed");
  else check(travelled>1.6f&&moved>.3f&&across>.08f&&user.v>0,"angled approach moves debris forwards and outwards");
 }
 reset();course(10,false);user.v=18;
 for(int i=0;i<65;i++){travel(dt,1,0,false,false);tick();eventCount=0;}
 float jam=user.eye.z;
 for(int i=0;i<80;i++){travel(dt,-1,0,false,false);tick();eventCount=0;}
 logline("BACK OUT jam=%.3f recovered=%.3f velocity=%.3f",jam,user.eye.z,user.v);
 check(user.eye.z>jam+1.f&&user.v<0,"can reverse out of a pile");
 reset();
 // Confirm the same path works on naturally generated, settled fragments
 // from the estate, including save and replay from the unmodified map.
 V apron={488.f,1.8f,1349.f};
 face(apron,apron+V{0,0,-1},true);groundUser(apron,1);
 pointCamera(getCamera(),false);strike(3.5f);
 for(int i=0;i<240;i++){tick();eventCount=0;}
 face(apron,apron+V{0,0,-1});
 if(!groundUser(apron,2))fail("rubble drive spawn");
 motorReset();user.v=10;V start=user.eye;
 for(int j=0;j<65;j++){
  travel(dt,1,0,false,false);tick();eventCount=0;
  if(j%8==0)logline("ESTATE tick=%d travel=%.3f velocity=%.3f edits=%d pieces=%d",simTick,start.z-user.eye.z,user.v,numEdits,Phys::pieces);
 }
 int pushes=0;
 for(int i=0;i<numEdits;i++)if(edits[i].id==-8)++pushes;
 logline("ESTATE pushes=%d",pushes);
 U digest=stateHash();int frames=simTick;save();reset();replayStart(true,true);
 bool loaded=replay;
 for(int j=0;j<frames;j++){tick();eventCount=0;}
 replayCommands();
 check(loaded&&!replay&&pushes&&stateHash()==digest,"estate debris and car impulses replay from clean London");
 logline("MOBILITY checks=%d failed=%d",checks,failures);
 if(failures)fail("mobility checks");
}
