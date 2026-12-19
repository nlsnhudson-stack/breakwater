// Compare matched 60 Hz inputs on the same Bell Street coupe. Only the
// parked car and the pub are saved. The two piles are QA fixtures.
static void funChecks(){
 start();check(isTest&&opt("--test"),"private fun car slot");
 bool previous=Live::funCarMode;int errors=0,row=-1;
 for(int j=ownerStart[63000];j<ownerStart[63001]&&row<0;j++){
  int r=ownerRows[j];if((boxes[r].flags&255)==3)row=r;
 }
 check(row>=streetFirst,"pub masonry sample");
 auto fresh=[](bool fun,V pose,float yaw,float speed){
  numEdits=0;replay=false;user.mode=0;clearWorld();visitStreet();consume();
  Live::funCarMode=fun;streetSelectCar(0);
  check(user.mode==2&&motorChoice==0,"fun comparison driver");
  user.eye=local(pose);user.v=speed;user.yaw=yaw;tick();eventCount=0;
  Road::ploughStats={};
 };
 auto drive=[](float pedal,bool capture){
  travel(1.f/60,pedal,0,false,false);tick();Phys::blend=1;
  if(capture)Render::GPU::impacts(events,eventCount,drawTime());
  eventCount=0;
 };
 struct Impact {float distance,shove,wear,brick;int rows;};
 Impact result[2][2]={};
 for(int site=0;site<2;site++)for(int fun=0;fun<2;fun++){
  bool pub=site!=0;
  auto& out=result[site][fun];const char* name=pub?"pub":"taxi";
  float entry=pub?38.f:21.f;
  fresh(fun,pub?V{-6.28f,1.132f,1.34f}:V{-22.5f,1.132f,2.86f},pub?0:1.57079633f,entry);
  auto& target=Actors::states[Actors::nRoad];
  V parked=target.p,origin=user.eye,dir=forward(user.yaw);
  auto& d=wheelState.panel;
  int first=-1;
  for(int j=0;j<(pub?36:55);j++){
   // Let the coupe coast up to the wall, then keep driving through
   // loose masonry. Both modes reach the first impact at the same speed.
   drive(pub&&j>=14?1.f:0.f,true);
   if(first<0&&numEdits)first=j;
   if(pub&&j==18)frame(view({.31f,4.24f,-2.55f},{-6.9f,1.60f,-8.90f},.43f),
                       fun?"fun-pub-on":"fun-pub-off");
   if(!pub&&j==45)frame(view({-15.2f,5.34f,-8.4f},{-11.8f,.78f,2.86f},.425f),
                        fun?"fun-taxi-on":"fun-taxi-off");
  }
  out.distance=dot(user.eye-origin,dir);out.shove=len(target.p-parked);out.wear=d.wear;
  for(int j=ownerStart[63000];j<ownerStart[63001];j++){
   int r=ownerRows[j];if((boxes[r].flags&255)!=3||!removed[r])continue;
   ++out.rows;
   out.brick+=mx(0,Phys::volume(boxes[r].s)-(removed[r]==2?Phys::anchored[r]:0.f));
  }
  int sweeps=0;
  for(int j=0;j<numEdits;j++)sweeps+=edits[j].id==-8&&Road::ploughMode(edits[j].mode)==(fun?4:3);
  bool contact=first>=0&&(pub?out.rows>0&&out.brick>0:out.shove>.5f&&Actors::dents[Actors::nRoad].count);
  logline("FUN IMPACT %s mode=%d %s entry=%.1f first=%d dist=%.3f shove=%.3f rows=%d brick_m3=%.4f health=%.4f hits=%d off=%x disabled=%d powered=%d",
   name,fun,contact?"PASS":"FAIL",entry,first,out.distance,out.shove,out.rows,out.brick,1-d.wear,
   d.count,d.missing,int(d.disabled),sweeps);
  errors+=!contact;
  // Replaying an old contact while the menu is set the other way must
  // reconstruct the same debris impulses and both vehicles' final state.
  U hash=stateHash(),lost=d.missing,targetLost=Actors::dents[Actors::nRoad].missing;
  int ticks=simTick,count=numEdits,parts=Phys::parts.n;V at=user.eye,other=target.p;
  save();bool crc=Save06::verify("native-check.bin",false);
  Live::funCarMode=!fun;replayStart(true,true);bool began=replay;
  for(int j=0;j<=ticks+1&&replay;j++){tick();eventCount=0;}
  bool restored=crc&&began&&!replay&&ticks==simTick&&count==numEdits&&hash==stateHash()&&
   Phys::parts.n==parts&&d.missing==lost&&d.wear==out.wear&&Actors::dents[Actors::nRoad].missing==targetLost&&
   len(user.eye-at)<.001f&&len(target.p-other)<.001f;
  logline("FUN RESTORE %s mode=%d %s commands=%d/%d tick=%d/%d digest=%08x/%08x parts=%d/%d",
   name,fun,restored?"PASS":"FAIL",count,numEdits,ticks,simTick,hash,stateHash(),parts,Phys::parts.n);
  errors+=!restored;
 }
 auto& taxi=result[0];auto& pub=result[1];
 bool push=taxi[1].shove>taxi[0].shove*1.25f;
 bool breach=pub[1].brick>pub[0].brick*1.12f&&pub[1].distance>pub[0].distance+.75f;
 bool armour=taxi[0].wear>.03f&&pub[0].wear>.1f&&taxi[1].wear<taxi[0].wear*.5f&&pub[1].wear<pub[0].wear*.5f;
 errors+=!push+!breach+!armour;
 logline("FUN COMPARE shove=%s breach=%s armour=%s wearTaxi=%.4f/%.4f wearPub=%.4f/%.4f",
   push?"PASS":"FAIL",breach?"PASS":"FAIL",armour?"PASS":"FAIL",taxi[0].wear,taxi[1].wear,pub[0].wear,pub[1].wear);
 for(int sign=-1;sign<=1;sign+=2){
  float distance[2]={},shift[2]={};
  for(int fun=0;fun<2;fun++){
   fresh(fun,{300,1.132f,4},1.57079633f,0);
   auto& car=Coach::Street::plan(Road::spec(motorChoice).mesh);
   int first=Phys::bodies.n;
   for(int z=-1;z<=1;z++)for(int y=0;y<2;y++){
    V p=local({300+sign*(car.l+.74f),.377f+.754f*y,4+.824f*z});
    int id=Phys::Patch::insertSingle(row,p,{.745f,.375f,.41f},false,-1);
    auto& b=Phys::bodies[id];b.chip=b.asleep=true;
   }
   Phys::updateCounts();
   float one=0,peak=0,back=0;
   for(int j=0;j<120;j++){
    drive(float(sign),false);
    float d=sign*(user.eye.x-300);
    peak=mx(peak,d);back=mx(back,peak-d);if(j==59)one=d;
    distance[fun]=d;
   }
   for(int j=first;j<first+6;j++){
    auto& b=Phys::bodies[j];shift[fun]+=len(b.p-b.center)/6.f;
   }
   int normal=0,boosted=0;
   for(int j=0;j<numEdits;j++)if(edits[j].id==-8){
    int mode=Road::ploughMode(edits[j].mode);
    normal+=mode==3;boosted+=mode==4;
   }
   bool ok=(fun?boosted>0&&!normal:normal>0&&!boosted)&&Road::ploughStats.hits>0&&
      back<.04f&&shift[fun]>.05f&&!wheelState.panel.disabled;
   logline("FUN RUBBLE sign=%d mode=%d %s one=%.3f two=%.3f meanShift=%.3f back=%.4f contacts=%d mode3=%d mode4=%d",
    sign,fun,ok?"PASS":"FAIL",one,distance[fun],shift[fun],back,Road::ploughStats.hits,normal,boosted);
   errors+=!ok;
  }
  bool better=distance[1]>distance[0]+.65f&&shift[1]>shift[0]+.15f;
  logline("FUN PLOUGH sign=%d %s extra=%.3f extraShift=%.3f",sign,better?"PASS":"FAIL",distance[1]-distance[0],shift[1]-shift[0]);
  errors+=!better;
 }
 // Same pickup and stop as the eight-hit endurance check. Don't repair
 // panels or reset the clock between runs. Both modes must still take damage.
 float wear[2]={},launch[2]={},top[2]={},reverse[2]={};
 for(int fun=0;fun<2;fun++){
  fresh(fun,{180,1.132f,-4.6f},1.57079633f,0);
  for(int j=0;j<60;j++)drive(1,false);
  launch[fun]=user.v;
  user.v=Road::spec(0).limit;drive(1,false);top[fun]=user.v;
  fresh(fun,{180,1.132f,-4.6f},1.57079633f,0);
  for(int j=0;j<90;j++)drive(-1,false);
  reverse[fun]=user.v;
  numEdits=0;replay=false;user.mode=0;clearWorld();visitStreet();streetSelectCar(3);
  auto& d=wheelState.panel;
  for(int round=0;round<8;round++){
   user={local({136,1.132f,0}),-1.57079633f,0,21,0,2,true};
   wheelState.tyres.lateral=wheelState.tyres.rate=0;
   for(int j=0;j<44&&ab(user.v)>.5f;j++)drive(.45f,false);
  }
  wear[fun]=d.wear;
  bool alive=d.count>=8&&!d.disabled&&!d.exploded&&wear[fun]>0&&motorChoice==3;
  logline("FUN ENDURANCE mode=%d %s hits=%d health=%.4f launch=%.3f limit=%.3f reverse=%.3f",
   fun,alive?"PASS":"FAIL",d.count,1-wear[fun],launch[fun],top[fun],reverse[fun]);
  errors+=!alive;
 }
 bool limits=top[0]==top[1]&&top[0]==Road::spec(0).limit&&reverse[0]==reverse[1]&&
             reverse[1]==-11.f&&launch[0]==launch[1]&&launch[1]>12;
 logline("FUN LIMITS %s wearRatio=%.4f",limits?"PASS":"FAIL",wear[1]/mx(.001f,wear[0]));
 errors+=!limits||wear[1]>.25f*wear[0];
 for(int sign=-1;sign<=1;sign+=2){
  float displacement[2]={};
  for(int fun=0;fun<2;fun++){
   fresh(fun,{-19.52f,1.132f,2.86f},sign*1.57079633f,0);
   auto& parked=Actors::states[Actors::nRoad];V old=parked.p;
   for(int j=0;j<60;j++)drive(float(sign),false);
   displacement[fun]=len(parked.p-old);
  }
  bool nudged=displacement[1]>displacement[0]+.75f;
  logline("FUN PUSH sign=%d %s normal=%.3f fun=%.3f",sign,nudged?"PASS":"FAIL",displacement[0],displacement[1]);
  errors+=!nudged;
 }
 Live::funCarMode=previous;
 logline("BELL FUN failed=%d",errors);check(!errors,"Fun Car Mode comparisons");
}
