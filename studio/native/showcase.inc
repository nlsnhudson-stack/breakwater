void showcase(){
 auto snap=[](const char*name,bool hud=false){
  if(Menu::page)Menu::renderMenu();else render(getCamera(),hud,0,0);
  targets();capture(name);
  logline("VIEW %s rows %d peds %d traffic %d trees %d roots %d furniture %d",name,submitted,Actors::people,Actors::vehicles,Terrain::nearbyTrees,Terrain::visibleGrasses,Furniture::fitted);
  if(glGetError())fail("capture pipeline");SwapBuffers(dc);
 };
 auto steps=[](int n){for(int i=0;i<n;++i){tick();Render::GPU::impacts(events,eventCount,drawTime());eventCount=0;}};
 auto key=[](int v){pressed[v]=true;input(1.f/60);};
 auto fresh=[](){numEdits=0;replay=false;clearWorld();};
 using namespace Menu;
 spot(3);open(HOME);snap("launch.tga");key('E');snap("wide.tga");
 key(13);if(page||!Flight::active()||Flight::plane.model!=3)fail("aircraft enter");
 steps(24);snap("air.tga",true);key(27);snap("pause.tga");key(27);key('Z');snap("kit.tga");
 if(page!=KIT)fail("kit open");
 act(ATLAS);act(VISIT);key('G');key('R');key('E');snap("shop.tga");
 if(!matches)fail("shop list");act(SHOP+result[0]);steps(1);snap("front.tga");
 fresh();Flight::startMode=1;Flight::spawn(1);steps(2);snap("runway.tga",true);key('C');snap("cockpit.tga");
 fresh();face({32,11,3843},{5.69f,4.35f,3871.4f});steps(4);snap("parkedjet.tga");
 V jet=Flight::Airline::live.jets[0].p;face(jet+V{35,10,20},jet+V{0,4,0});snap("scheduled.tga");
 fresh();spot(9);motorChoice=0;steps(1);snap("parkcar.tga");
 fresh();spot(1);groundUser(user.eye,2);motorReset();steps(3);
 for(int i=0;i<4;i++){
  const char* file[]={"sports.tga","cab.tga","estatecar.tga","suv.tga"};motorChoice=i;
  V dir=forward(user.yaw),right={-dir.z,0,dir.x};
  render(look(user.eye+dir*4.7f+right*3.6f+V{0,.43f,0},user.eye-V{0,.24f,0}),false,0,0);targets();capture(file[i]);SwapBuffers(dc);
 }
 fresh();int ship=Actors::Passage::berth;Deck::board(ship);steps(40);snap("boat.tga");alight();
 fresh();Flight::parkTest(1);steps(200);V a=Flight::plane.p;Flight::leave();face(a+V{9,9,27},a+V{0,0,10});snap("furrow.tga");
 fresh();Flight::parkTest(2);steps(190);a=Flight::plane.p;Flight::leave();face(a+V{10,5,16},a);snap("crater.tga");
 fresh();face({-30.10f,1.85f,154},{-30.10f,2.59f,158.4f});steps(1);snap("sign.tga");
 face({-864.74f,1.60f,357.92f},{-863.06f,.99f,354.64f});snap("post.tga");
 face({-272.32f,1.7f,-701.74f},{-275.78f,1.13f,-699.96f});snap("cafe.tga");
 face({-543,1.95f,-415},{-514,4.14f,-416});Render::weather=2;steps(5);snap("drizzle.tga");Render::weather=0;
 face({1468.821f,43.25f,-471.84f},{1468.821f,43.026f,-473.26f});steps(1);snap("desktop.tga");
 face({486.388f,5.20f,1335.15f},{486.388f,4.483f,1334.536f});snap("books.tga");
 spot(4);Render::daylight=.32f;snap("sunset.tga");Render::daylight=0;snap("night.tga");Render::daylight=1;
 spot(2);toggleSplit();snap("two.tga",true);toggleSplit();
 open(HELP);snap("guide.tga");open(SETTINGS);snap("settings.tga");open(NONE);
 logline("SHOWCASE OK");
}
void cutCheck(bool photos){
 auto snap=[&](const char*name){
  if(!photos)return;render(getCamera(),false,0,0);targets();capture(name);SwapBuffers(dc);
 };
 auto steps=[](int n){for(int i=0;i<n;++i){tick();Render::GPU::impacts(events,eventCount,drawTime());eventCount=0;}};
 V apron{1024.23f,2.12f,-219.24f};V front{0,0,-1};
 numEdits=0;replay=false;clearWorld();face(apron,apron+front,true);groundUser({apron.x,0,apron.z},1);
 pointCamera(getCamera(),false);int row=aimRow;V p=aimPoint;if(row<0)fail("wall target");
 logline("CUT wall %d center %.3f %.3f %.3f size %.3f %.3f %.3f material %d",row,p.x,p.y,p.z,boxes[row].s.x,boxes[row].s.y,boxes[row].s.z,boxes[row].flags&255);
 user.eye.z=p.z+4.06f;snap("wall.tga");
 auto cast=[&](float x){float d=4.f;V n;int target=ray(p+V{x,0,.55f},front,d,n);logline("CAST %.2f distance %.3f target %d",x,d,target);return d;};
 float before=cast(0);
 int n=execute({simTick,0,p,front,.67f,.75f,2},true);
 steps(170);snap("aperture.tga");float after=cast(0),edge=cast(.94f);
 logline("CUT first affected=%d anchored=%.4f pinned=%d moving=%d",n,Phys::anchored[row],Phys::sleeping,Phys::moving);
 if(n<1||after<=before+.15f||edge>before+.12f)fail("first hole and edge");
 n=execute({simTick,0,p+V{0,-.49f,0},front,1.42f,.75f,2},true);steps(145);snap("door.tga");
 float across=cast(.94f);
 int wait=0;
 if(across<edge+.15f){
  logline("OBSTRUCTION source=%d at tick %d",Phys::raySource,simTick);
  for(int j=0;j<Phys::bodies.n;j++){
   auto& b=Phys::bodies[j];V hit=p+V{.94f,0,.55f-across};
   if(Phys::together(b.p-hit,b.ext+V{.01f,.01f,.01f}))logline("BLOCKER id=%d row=%d anchored=%d moving=%d mass=%.3f size=%.2f %.2f %.2f",j,b.base,b.pinned,!b.asleep,b.mass,b.ext.x,b.ext.y,b.ext.z);
  }
  while(Phys::moving&&wait<240&&across<edge+.15f){steps(15);wait+=15;across=cast(.94f);}
 }
 logline("CUT enlargement affected=%d low %.3f enlarged %.3f pieces=%d",n,level(p,4),across,Phys::pieces);
 if(!n||across<edge+.15f)fail("second cut");
 U old=stateHash();save();numEdits=0;clearWorld();replayStart(true,true);steps(315+wait);replayCommands();
 if(replay||old!=stateHash()||ab(cast(.94f)-across)>.001f)fail("hole restore");
 for(int j=0;j<240&&user.eye.z>p.z-1.35f;j++){
  V prev=user.eye;travel(1.f/60,1,0,false,false);
  if(prev.z==user.eye.z&&j%12==0){
   V probe=user.eye+V{0,-.79f,-.08f},h={.255f,.843f,.255f};
   logline("BLOCK test at %.3f %.3f %.3f body %d clearance %d",probe.x,probe.y,probe.z,Phys::overlap(probe,h),Live::overlap(probe+V{0,.45f,0},h));
   if(j<=24||j==108)for(int i=0;i<Phys::bodies.n;i++){
    auto& b=Phys::bodies[i];if(!Phys::together(b.p-probe,b.ext+h))continue;
    logline("CONTACT chip=%d mass=%.2f pinned=%d row=%d at %.3f %.3f %.3f ext %.3f %.3f %.3f",b.chip,b.mass,int(b.pinned),b.base,b.p.x,b.p.y,b.p.z,b.ext.x,b.ext.y,b.ext.z);
   }
   query(probe,h,[&](int i){logline(" blocker box %d y %.3f",i,boxes[i].p.y);});
  }
  tick();
 }
 logline("CUT walk z %.3f wall %.3f",user.eye.z,p.z);snap("entered.tga");
 if(user.eye.z>p.z-.38f)fail("opening traversal");
 numEdits=0;clearWorld();int broken=execute({simTick,0,boxes[4235851].p,{0,0,1},.42f},true);
 logline("STREET support release parts %d detached ink %d",broken,removed[4235903]);if(!removed[4235903])fail("street sign release");
 for(int i=0;i<12;i++){
  numEdits=0;clearWorld();face({488,1.86f,1349},{488,1.86f,1341});
  pointCamera(getCamera(),false);Toy::selected=i;int count=0;
  if(!Toy::use(1.75f))fail("kit targeting");
  if(i==7||i==8){Toy::release07(0);}
  for(int j=0;j<145;j++){tick();count+=eventCount;eventCount=0;}
  logline("TOOL %s edits=%d hits=%d bursts=%d",Toy::names[i],numEdits,toolHits,count);
  if(!numEdits||!toolHits||!count)fail("tool damage");
 }
 logline("CUT OK restored hash=%08x",old);
}
