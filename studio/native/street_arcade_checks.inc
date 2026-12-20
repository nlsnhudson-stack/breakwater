// Identical fixed-tick inputs across all models. These tests use the private
// test slot and real tyre contacts, including the game's ordinary simulation.
static void previousDriveCheck(){
 start();check(isTest&&opt("--test"),"old drive in test slot only");
 replayStart(true,true);check(replay&&!split&&numEdits>0,"load prior driving edits");
 for(int i=0;i<3600&&replay;i++){tick();eventCount=0;}
 check(!replay&&stateHash()==expected,"previous vehicle save hash");
 logline("BELL PRIOR DRIVE PASS hash=%08x ticks=%d",expected,simTick);
}
static void arcadeChecks(){
 start();check(isTest&&opt("--test"),"arcade test slot");
 int row=-1;
 for(int i=ownerStart[63000];i<ownerStart[63001]&&row<0;i++){
  int r=ownerRows[i];if((boxes[r].flags&255)==3)row=r;
 }
 check(row>=streetFirst,"sample source");
 int errors=0;
 auto fresh=[](int choice,V start,float speed,float yaw){
  numEdits=0;replay=false;user.mode=0;clearWorld();visitStreet();consume();
  streetSelectCar(choice);user.eye=local(start);user.v=speed;user.yaw=yaw;tick();eventCount=0;
 };
 auto step=[](float gas,float steer=0.f,bool drift=false){
  travel(1.f/60,gas,steer,false,drift);tick();eventCount=0;
 };
 for(int n=0;n<8;n++){
  int choice=StreetMotor::slots[n].choice;
  fresh(choice,{300,1.132f,5},11.5f,1.57079633f);
  auto& car=Road::spec(choice);
  // A 24 cm raised strip under the left tyres followed by another across
  // both tracks. Each block is attached. A hard stop is a failure.
  Phys::Patch::insertSingle(row,local({305,.12f,5-car.track}),{.94f,.12f,.46f},true,-1);
  Phys::Patch::insertSingle(row,local({315,.12f,5}),{1.f,.12f,2.f},true,-1);
  Phys::updateCounts();
  float roll=0,pitch=0,raised=0,stroke=0,solo=0,low=100.f,snap=0,prevY=.012f;
  int front=-1,rear=-1,air=0;
  for(int j=0;j<158;j++){
   step(0);
   auto& a=wheelState.tyres;
   float y=user.eye.y-1.12f+a.heave;
   if(a.height[0]>.15f&&front<0)front=j;
   if(a.height[2]>.15f&&rear<0)rear=j;
   if(user.eye.x<311)solo=mx(solo,ab(a.offset[0]-a.offset[1]));
   raised=mx(raised,y-.012f);snap=mx(snap,ab(y-prevY));prevY=y;
   roll=mx(roll,ab(a.lean));pitch=mx(pitch,ab(wheelState.pitch));low=mn(low,user.v);
   for(int i=0;i<4;i++)stroke=mx(stroke,ab(a.offset[i]));
   air+=!user.grounded;
  }
  bool pass=front>=0&&rear>front&&solo>.064f&&roll>.011f&&pitch>.014f&&stroke>.066f&&
     raised>.055f&&snap<.107f&&low>5.f&&user.eye.x>320&&user.grounded&&!wheelState.panel.count;
  logline("RIDE STRIP car=%d %s front=%d rear=%d single=%.4f roll=%.4f pitch=%.4f stroke=%.4f raised=%.4f snap=%.4f low=%.2f dist=%.2f air=%d dents=%d",
    n,pass?"PASS":"FAIL",front,rear,solo,roll,pitch,stroke,raised,snap,low,user.eye.x-300,air,wheelState.panel.count);
  errors+=!pass;
 }
 for(int j=0;j<4;j++){
  bool power=j&1;int choice=j>=2?3:0;
  fresh(choice,{.42f,1.132f,3.27f},14,0);
  int count=0;
  for(int z=0;z<7;z++)for(int x=-4;x<=4;x++){
   int height=1+int((HighStreet::hash(833*(z+2)+x)%5)<2);
   for(int y=0;y<height;y++){
    V p=local({.42f+float(x)*.33f,.114f+.228f*y,-.84f-.261f*z});
    int i=Phys::Patch::insertSingle(row,p,{.161f,.113f,.128f},false,-1);
    auto& body=Phys::bodies[i];body.chip=body.asleep=true;++count;
   }
  }
  Phys::updateCounts();Road::ploughStats={};
  float speed=0,distance=0,wear40=0,low=50,shift=0,lift=0,roll=0;
  int cleared=0;
  for(int t=0;t<78;t++){
   step(power&&t>=8?1.f:0.f);low=mn(low,user.v);lift=mx(lift,user.eye.y-1.132f+wheelState.tyres.heave);
   roll=mx(roll,ab(wheelState.tyres.lean));
   if(t==39){wear40=wheelState.panel.wear;speed=user.v;distance=streetOrigin.z+3.27f-user.eye.z;}
  }
  for(int i=0;i<count;i++){
   auto& body=Phys::bodies[i];
   shift+=ab(body.p.x-body.center.x);
   if(ab(body.center.x-.42f)<1.04f&&ab(body.p.x-.42f)>1.04f)++cleared;
  }
  auto& s=Road::ploughStats;
  bool pass=s.hits>0&&s.rolled>0&&lift>.04f&&wear40>.001f&&low>=-.001f&&shift>1&&distance>(power?8.9f:6.f)&&speed>(power?16.f:6.f)&&!wheelState.panel.disabled;
  logline("RIDE HEAP choice=%d power=%d %s count=%d cleared=%d side_m=%.2f low=%.2f velocity40=%.3f distance40=%.3f dist=%.2f exit=%.3f lift=%.4f roll=%.4f wear40=%.4f hits=%d carried=%d rolled=%d",
   choice,int(power),pass?"PASS":"FAIL",count,cleared,shift,low,speed,distance,streetOrigin.z+3.27f-user.eye.z,user.v,lift,roll,wear40,s.hits,s.carried,s.rolled);
  errors+=!pass;
 }
 // From rest, the pickup should move a low scatter without an approach.
 fresh(3,{300,1.132f,4},0,1.57079633f);
 for(int ix=0;ix<6;ix++)for(int iz=-3;iz<=3;iz++){
  V p=local({302.8f+.28f*ix,.111f,4.f+.334f*iz});
  int id=Phys::Patch::insertSingle(row,p,{.132f,.109f,.163f},false,-1);
  auto& b=Phys::bodies[id];b.chip=b.asleep=true;
 }
 Phys::updateCounts();Road::ploughStats={};
 for(int j=0;j<105;j++)step(1);
 float pushed=user.eye.x-300;
 bool crawl=Road::ploughStats.hits>0&&pushed>5&&user.v>2;
 logline("RIDE CRAWL %s dist=%.3f speed=%.3f contacts=%d",crawl?"PASS":"FAIL",pushed,user.v,Road::ploughStats.hits);
 errors+=!crawl;
 fresh(0,{.42f,1.132f,3.42f},10.2f,0);
 Phys::Patch::insertSingle(row,local({-.53f,.119f,-.64f}),{.47f,.12f,.91f},true,-1);
 Phys::updateCounts();
 for(int j=0;j<56;j++){
  step(0);
  if(j==14||j==30||j==52){
   Camera c=look(user.eye+V{-5.79f,1.13f,-2.97f},user.eye+V{0,-.40f,-.48f});
   c.tanHalfY=.364f;frame(c,j==14?"ride-front":j==30?"ride-rear":"ride-clear");
  }
 }
 logline("BELL ARCADE failed=%d",errors);
 check(!errors,"arcade suspension and powered rubble");
}
