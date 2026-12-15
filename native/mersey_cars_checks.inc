// Called only from the native QA executable. No file writes and no world
// reset. The test exercises the ordinary V key, motion solver and journal.
static Camera merseyVehicleView(int slot){
 using namespace Actors;
 if(U(slot)>=U(streetCars))slot=0;
 auto& a=states[nRoad+slot];auto& t=Coach::Street::plan(seeds[nRoad+slot].kind);
 V side={-a.dir.z,0,a.dir.x},centre=a.p+V{0,t.roof*.481f,0};
 // Parked vehicles face with traffic, so the clear side is the right
 // flank irrespective of which road they occupy. Keep long lenses on
 // the carriageway, below overhangs and clear of the opposite kerb.
 float distance=mx(2.49f,mx(t.l*2.51f,t.roof*2.62f));
 float lateral=mn(6.435f,distance*.75f);
 float longitudinal=__builtin_sqrtf(distance*distance-lateral*lateral);
 V eye=centre+a.dir*longitudinal+side*lateral+V{0,.45f+.397f*t.roof,0};
 auto cam=look(eye,centre);cam.tanHalfY=.39f;return cam;
}
static bool merseyVehicleChecks(){
 using namespace Actors;using namespace Cars06;
 if(!isTest||!merseyMode||!streetInstalled||streetCars!=merseySlots||replay||user.mode==2)return false;
 bool ok=true;
 auto test=[&](bool pass,const char* name,int id){if(!pass){ok=false;logline("HAVEN MOTOR FAILURE %s slot=%d",name,id);}};
 User saved=user;DriveState driven=wheelState;int choice=motorChoice;
 auto journal=Road::track;float originalTime=clockTime;
 int count=numEdits,rigids=Phys::bodies.n,pieces=Phys::parts.n,oldEvents=eventCount;
 U oldTotal=totalEvents;
 State before[merseySlots];Damage damage[merseySlots];
 for(int j=0;j<streetCars;j++){before[j]=states[nRoad+j];damage[j]=dents[nRoad+j];}
 int models=0,wheels=0,moving=0,buses=0;U movingTypes=0;float minimum=100;
 for(int j=0;j<merseyModels;j++){
  int i=nRoad+j;auto& a=states[i];auto& t=Coach::Street::plan(seeds[i].kind);
  int type=Coach::type06(t.kind);auto& shell=Coach::Street::live(type);
  U required=bike(t.kind)?0x500000u:0xf00000u;
  test(type==18+j&&t.kind==merseyFirst+j&&shell.available&&Coach::cars[type].count[0]>0,"independent mesh",j);
  test((shell.available&required)==required,"wheel assemblies",j);
  wheels+=__builtin_popcount(shell.available>>20);
  V side={a.dir.z,0,-a.dir.x};
  user={a.p+side*(t.w+.735f)+V{0,1.68f,0},atan2f(-side.x,side.z),-.21f,0,0,1,true};
  streetVehicleToggle();
  test(user.mode==2&&motorChoice==9+j&&a.hidden,"board",j);
  for(int k=0;k<14;k++)travel(1.f/60,1,0,false,false);
  minimum=mn(minimum,user.v);
  test(user.v>.21f&&len(user.eye-before[j].p-V{0,1.132f,0})>.02f,"drive",j);
  Camera cab=streetCarCamera(user.yaw);
  test(dot(cab.dir,forward(user.yaw))>.90f,"cab heading",j);
  streetVehicleToggle();
  test(!a.hidden&&user.mode==1,"dismount",j);
  logline("HAVEN CAR slot=%d type=%d model=%s triangles=%u zones=%x speed=%.2f",j,type,merseyCarName(j),
          Coach::cars[type].count[0]/3,shell.available,wheelState.previous);
  a=before[j];dents[i]=damage[j];++models;
 }
 user=saved;
 for(int j=0;j<60;j++){HavenTraffic::step(1.f/60);clockTime+=1.f/60;}
 for(int j=merseyModels;j<merseySlots;j++){
  int i=nRoad+j;auto& a=states[i];U k=seeds[i].kind;
  if(a.committed&&len(a.p-before[j].p)>1){
   ++moving;if(bus(k))++buses;
   if(mersey(k))movingTypes|=1u<<design(k);
  }
  test(a.t>=0&&a.t<=HavenTraffic::routes[(j-merseyModels)/routeCars].length()&&ab(len(a.dir)-1)<.002f,"lane",j);
 }
 test(moving>=routeCars*(routeCount-1)&&buses>=routeCount-1,"moving buses and cars",moving);
 test(movingTypes==(1u<<merseyModels)-1,"moving model coverage",__builtin_popcount(movingTypes));
 int slot=merseyModels,i=nRoad+slot,type=18+slot;
 auto& a=states[i];auto& t=Coach::Street::plan(seeds[i].kind);auto& panel=dents[i];
 auto& cells=Coach::Street::Cells::bank[type];int intact=cells.pieces.n;
 auto& twin=Coach::Street::Cells::bank[18+DoubleDeck];int twinSize=twin.pieces.n;
 if(!cells.changed&&numEdits<8130){
  V side={-a.dir.z,0,a.dir.x},hub=CarCuts::hub(t,0),normal;
  V origin=a.p+a.dir*hub.x+V{0,hub.y,0}-side*(t.w+.77f);float range=2.3f;
  test(trafficRay(origin,side,range,normal)==i,"moving wheel ray",slot);
  test(execute({simTick,-100-i,hub,side,6.81f},true)>0,"moving wheel cut",slot);
  test(!a.committed&&(panel.missing&(1u<<20))&&Phys::bodies.n>rigids,"physical wheel release",slot);
  execute({simTick,-100-i,{1.f,t.belt+.49f,-t.w},side,5.2f},true);
  test(cells.changed&&twin.pieces.n==twinSize&&!twin.changed,"sibling isolation",slot);
  test(panel.crumple[2]>.001f,"side crumple",slot);
  for(int n=count;n<numEdits;n++)if(edits[n].id==-10||edits[n].id==-11)test(CarCuts::valid(edits[n]),"journal bounds",slot);
  Phys::bodies.n=rigids;Phys::parts.n=pieces;Phys::updateCounts();numEdits=count;
  Coach::Street::Cells::restore(cells);CarCuts::past[type]={};
  test(cells.pieces.n==intact,"restore",slot);
 }
 Damage fire={};fire.fire=.12f;fire.wear=.82f;fire.fuel=.58f;fire.count=6;fire.crumple[1]=.71f;
 int result=FireNone;
 for(int j=0;j<1200&&!result;j++)result=stepCarFire06(fire,1.f/60);
 test(result==FireExploded&&fire.disabled&&fire.exploded,"fire progression",slot);
 for(int j=0;j<streetCars;j++){states[nRoad+j]=before[j];dents[nRoad+j]=damage[j];}
 clockTime=originalTime;user=saved;wheelState=driven;motorChoice=choice;Road::clear();Road::track=journal;
 eventCount=oldEvents;totalEvents=oldTotal;nNear=0;
 for(int j=0;j<streetCars;j++)neighbours[nNear++]=nRoad+j;
 logline("HAVEN VEHICLES %s models=%d wheels=%d moving=%d buses=%d slowest=%.3f fire=%d",ok?"PASS":"FAIL",models,wheels,moving,buses,minimum,result);
 return ok;
}
