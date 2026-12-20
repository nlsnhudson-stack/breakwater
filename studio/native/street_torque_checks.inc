// Reverse from rest, with the nose wedged and loose debris behind the
// rear wheels. Use the same inputs, fixed step and collision code as play.
static void torqueChecks(){
 start();check(isTest&&opt("--test"),"reverse test slot only");
 int row=-1;
 for(int i=ownerStart[63000];i<ownerStart[63001]&&row<0;i++){
  int r=ownerRows[i];if((boxes[r].flags&255)==3)row=r;
 }
 check(row>=streetFirst,"reverse brick sample");
 int errors=0;
 for(int n=0;n<20;n++){
  int choice=n<8?StreetMotor::slots[n].choice:n==14?3:n==17?6:0;
  bool full=n>=18,disabled=n==8,brake=n==9,hard=n==10,open=n==11,light=n==12;
  numEdits=0;replay=false;user.mode=0;clearWorld();visitStreet();consume();
  streetSelectCar(choice);user.eye=local({300,1.132f,4});user.v=0;user.yaw=1.57079633f;
  tick();eventCount=0;
  auto& car=Coach::Street::plan(Road::spec(choice).mesh);
  auto& panel=wheelState.panel;
  panel.wear=open?0:n>=15&&!full?.86f:.60f;panel.disabled=disabled;
  if(!open){
   for(int x=-3;x<=3;x++)for(int y=0;y<3;y++){
    V p=local({300+car.l+.105f,.114f+.228f*y,4+.33f*x});
    auto& b=Phys::bodies[Phys::Patch::insertSingle(row,p,{.128f,.113f,.161f},false,-1)];
    b.chip=b.asleep=true;
   }
   if(full){
    // No room for another impulse. Backing away from the front row
    // must work. A second row actually blocking the boot must still stop us.
    if(n==19){
     V p=local({300-car.l-.161f,.315f,4});
     auto& b=Phys::bodies[Phys::Patch::insertSingle(row,p,{.16f,.31f,1.1f},false,-1)];
     b.chip=b.asleep=true;
    }
    numEdits=8192;
   }else if(n>=16){
    for(int x=-1;x<=1;x++)for(int y=0;y<2;y++){
     V p=local({300-car.l-.74f,.377f+.754f*y,4+.824f*x});
     auto& b=Phys::bodies[Phys::Patch::insertSingle(row,p,{.745f,.375f,.41f},false,-1)];
     b.chip=b.asleep=true;
    }
   }else if(hard){
    Phys::Patch::insertSingle(row,local({300-car.l-.3f,.71f,4}),{.245f,.71f,2.6f},true,-1);
   }else if(n>=13){
    // Heavier broken masonry wedged against the boot after a collapse.
    for(int x=-1;x<=1;x++)for(int y=0;y<2;y++){
     V p=local({300-car.l-.31f,.263f+.528f*y,4+.638f*x});
     auto& b=Phys::bodies[Phys::Patch::insertSingle(row,p,{.314f,.261f,.316f},false,-1)];
     b.chip=b.asleep=true;
    }
   }else{
    for(int x=-2;x<=2;x++)for(int y=0;y<2;y++)for(int z=0;z<2;z++){
     V p=local({300-car.l-.135f-.261f*z,.114f+.228f*y,4+.33f*x});
     auto& b=Phys::bodies[Phys::Patch::insertSingle(row,p,{.128f,.113f,.161f},false,-1)];
     b.chip=b.asleep=true;
    }
   }
   Phys::updateCounts();
  }
  Road::ploughStats={};
  float start=user.eye.x,half=0,one=0,peak=0;int first=0;
  for(int j=1;j<=120;j++){
   travel(1.f/60,light?-.35f:-1,0,false,brake);tick();eventCount=0;
   float distance=start-user.eye.x;
   if(distance>.001f&&!first)first=j;
   if(j==30)half=distance;
   if(j==60)one=distance;
   peak=mx(peak,ab(user.v));
  }
  float distance=start-user.eye.x;
  bool pass=peak<=(choice==8?7.01f:11.01f);
  if(disabled||brake||n==19)pass&=ab(distance)<.01f;
  else if(hard)pass&=distance>=0&&distance<.09f;
  else if(open)pass&=one>4.41f&&one<4.46f&&first==14;
  else if(light)pass&=one>.5f&&one<1.5f;
  else if(full)pass&=one>2.f;
  else{
   pass&=first>0&&first<=10&&Road::ploughStats.hits>0&&!panel.disabled;
   if(n<8)pass&=one>2.25f;
   else if(n<16)pass&=one>1.85f;
   else pass&=one>.28f&&distance>1.4f;
  }
  if(full){pass&=numEdits==8192&&Road::ploughStats.hits==0;numEdits=0;}
  logline("REVERSE RUN n=%d choice=%d %s first=%d half=%.3f one=%.3f two=%.3f peak=%.2f health=%.3f contacts=%d",
    n,choice,pass?"PASS":"FAIL",first,half,one,distance,peak,1-panel.wear,Road::ploughStats.hits);
  errors+=!pass;
 }
 logline("BELL TORQUE failed=%d",errors);check(!errors,"reverse from rubble");
}
