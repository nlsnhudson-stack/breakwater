// Isolated, deterministic integration runs using the ordinary game commands.
// The beam is a pinned, cuttable pub brick sample. The masonry runs use the
// actual front corner of The Fox. Neither appears in a player's save.
static void crushChecks(){
 start();check(isTest&&opt("--test"),"private crash slot");
 int errors=0,row=-1;
 for(int i=ownerStart[63000];i<ownerStart[63001]&&row<0;i++){
  int r=ownerRows[i];if((boxes[r].flags&255)==3&&!Phys::Patch::immune(r))row=r;
 }
 check(row>=streetFirst,"bridge material");
 auto fresh=[](int choice,float x,float z,float v){
  numEdits=0;replay=false;user.mode=0;clearWorld();visitStreet();consume();streetSelectCar(choice);
  user.eye=local({x,1.132f,z});user.yaw=0;user.v=v;tick();eventCount=0;
 };
 auto drive=[](float throttle){
  travel(1.f/60,throttle,0,false,false);tick();Phys::blend=1;
  Render::GPU::impacts(events,eventCount,drawTime());eventCount=0;
 };
 auto show=[](const char* name,V offset,V target,float fov=.405f){
  Camera c=look(user.eye+offset,user.eye+target);c.tanHalfY=fov;frame(c,name);
 };
 using namespace Coach::Street;
 auto& d=wheelState.panel;
 const int coupe=Coach::streetType(7);
 auto& t=plan(7);
 // Hit a real wheel mount twice. Follow the remaining three wheels and
 // measure which side of the chassis contacts the road after accelerating.
 fresh(0,.42f,4,0);
 V pt=user.eye+V{-t.track,t.radius-1.132f,-t.front};
 motorImpact(pt,15);U first=d.missing;
 motorImpact(pt,20);
 U loss=d.missing;
 float low=0,high=0;
 for(int j=0;j<53;j++){
  drive(1);
  if(j>24){
   low+=wheelState.tyres.lean;
   high=mx(high,ab(wheelState.tyres.lean));
  }
 }
 bool wheel=(first&0xf00000)==0&&(loss&0xf00000)==0x100000&&!d.disabled&&!d.fire&&user.v>4&&low>.20f;
 logline("CAR HUB %s first=%x loss=%x maxRoll=%.4f bank=%.4f speed=%.3f health=%.4f motor=%.4f",wheel?"PASS":"FAIL",first,loss,high,low/28,user.v,1-d.wear,CarCuts::past[coupe].engine);
 errors+=!wheel;
 for(int j=0;j<12;j++)drive(1);
 show("three-wheels",{-5.52f,.55f,-4.62f},{0,-.63f,-.39f},.34f);
 for(int j=0;j<96;j++){travel(1.f/60,0,0,false,true);tick();eventCount=0;}
 float parkedY=user.eye.y,bank=wheelState.tyres.lean;
 for(int j=0;j<3;j++){streetVehicleToggle();streetSelectCar(0);}
 bool stable=user.mode==2&&ab(user.eye.y-parkedY)<.015f&&ab(wheelState.tyres.lean-bank)<.016f&&d.missing==loss;
 logline("CAR PARK %s y=%.4f/%.4f bank=%.4f/%.4f",stable?"PASS":"FAIL",parkedY,user.eye.y,bank,wheelState.tyres.lean);
 errors+=!stable;
 // A localised hole through the near-side door. The far side stays intact.
 fresh(0,.42f,2,0);
 auto depth=[&](float x,float y,int s){
  float distance=4;V n;
  ray(coupe,d.missing,{x,y,s*1.5f},{0,0,-float(s)},distance,n);return distance;
 };
 float x=.08f,y=.56f,before=depth(x,y,-1),far=depth(x,y,1);
 motorImpact(user.eye+V{-t.w,y-1.132f,-x},14);
 float after=depth(x,y,-1),opposite=depth(x,y,1);
 bool side=before<.75f&&after>before+.19f&&ab(opposite-far)<.001f&&!(d.missing&(1u<<DoorL))&&!d.fire;
 logline("CAR DOOR %s ray=%.3f to=%.3f far=%.3f to=%.3f lost=%x health=%.4f",side?"PASS":"FAIL",before,after,far,opposite,d.missing,1-d.wear);
 errors+=!side;
 for(int j=0;j<44;j++)drive(0);
 show("door-hole",{-4.75f,.23f,-1.82f},{0,-.52f,-.11f},.335f);
 int count=Phys::bodies.n;U h=stateHash();float savedWear=d.wear;
 save();replayStart(true,true);bool began=replay;
 for(int i=0;i<180&&replay;i++){tick();eventCount=0;}
 bool rest=began&&!replay&&stateHash()==h&&count==Phys::bodies.n&&depth(x,y,-1)==after&&savedWear==d.wear;
 logline("CAR CUT RESTORE %s before=%08x after=%08x bodies=%d/%d",rest?"PASS":"FAIL",h,stateHash(),count,Phys::bodies.n);
 errors+=!rest;
 // Stagger the target as the engine is exposed to the next strike.
 fresh(0,.42f,2,0);
 bool firstTwo=true;
 for(int i=0;i<5&&!d.fire;i++){
  V target=user.eye+V{(i&1?.14f:-.14f),.36f-1.132f,-t.l+.18f*i};
  motorImpact(target,15.2f);
  if(i<2)firstTwo&=!d.disabled&&!d.fire&&!d.exploded;
  logline("CAR ENGINE HIT n=%d metal=%.4f wear=%.4f fire=%.3f lost=%x",i+1,CarCuts::past[coupe].engine,d.wear,d.fire,d.missing);
 }
 bool motor=firstTwo&&d.fire>0&&!d.exploded&&CarCuts::past[coupe].engine>.5f;
 errors+=!motor;
 logline("CAR ENGINE %s firstTwo=%d",motor?"PASS":"FAIL",int(firstTwo));
 for(int j=0;j<77;j++)drive(0);
 show("core-fire",{-5.33f,1.91f,-4.69f},{0,-.22f,-.37f},.355f);
 for(int k=0;k<3;k++){
  bool van=k==2;int type=van?Coach::streetType(3):coupe;
  float lip=van?1.96f:1.15f,initial=k==0?6.f:29.f;
  fresh(van?6:0,.42f,3.27f,initial);
  int id=Phys::Patch::insertSingle(row,local({.42f,lip+.21f,-.84f}),{2.5f,.21f,.24f},true,-1);
  for(int s=-1;s<=1;s+=2)Phys::Patch::insertSingle(row,local({.42f+s*2.36f,lip*.5f,-.84f}),{.14f,lip*.5f,.24f},true,-1);
  Phys::updateCounts();
  bool torn=false;
  for(int j=0;j<68;j++){
   drive(0);
   auto& b=Phys::bodies[id];
   if(!b.pinned||b.half.x<2.49f||b.first<0||Phys::parts[b.first].next>=0)torn=true;
   if(j==(k?11:54))show(k==0?"bridge-slow":k==1?"bridge-fast":"bridge-van",{-6.76f,1.42f,3.9f},{0,-.16f,-.4f});
  }
  int events=0;for(int i=0;i<numEdits;i++)events+=edits[i].id==0;
  float dist=streetOrigin.z+3.27f-user.eye.z;
  auto& c=CarCuts::past[type];
  bool ok=k?dist>6&&c.seam[Roof]>.01f&&events>0&&torn&&!d.exploded:dist<4&&user.v<.1f&&!torn&&!c.cuts&&!d.fire;
  logline("CAR BRIDGE k=%d %s lip=%.2f start=%.2f distance=%.2f speed=%.3f roof=%.3f core=%.3f events=%d torn=%d cuts=%d health=%.3f lost=%x",k,ok?"PASS":"FAIL",lip,initial,dist,user.v,c.seam[Roof],c.engine,events,int(torn),c.cuts,1-d.wear,d.missing);
  errors+=!ok;
 }
 float wear[2];
 for(int k=0;k<2;k++){
  fresh(k?3:0,-6.28f,1.34f,38);
  for(int j=0;j<36;j++){
   drive(0);
   if(j==18)show(k?"brick-pickup":"brick-coupe",{5.64f,2.01f,4.83f},{0,.08f,-.66f},.444f);
  }
  int masonry=0;
  for(int i=streetFirst;i<nbox;i++)if(removed[i]&&(boxes[i].flags&255)==3)++masonry;
  wear[k]=d.wear;
  float dist=streetOrigin.z+1.34f-user.eye.z;
  bool ok=masonry>0&&dist>8&&!d.exploded&&d.count>0;
  logline("CAR BRICK k=%d %s distance=%.2f speed=%.3f rows=%d wear=%.4f hits=%d fire=%.3f disabled=%d",k,ok?"PASS":"FAIL",dist,user.v,masonry,d.wear,d.count,d.fire,int(d.disabled));
  errors+=!ok;
 }
 errors+=!(wear[0]>wear[1]&&wear[0]>.2f);
 // Concentrated cutting along the underframe must leave no immortal core.
 // Use actual parked vehicles so the surviving cabin, seats, engine and
 // wheels are checked by the same ray that an on-foot player uses.
 for(int j=0;j<8;j++){
  numEdits=0;replay=false;user.mode=0;clearWorld();visitStreet();consume();
  int id=Actors::nRoad+j;auto& a=Actors::states[id];auto& p=Actors::dents[id];
  auto& plan=Coach::Street::fleet[j];int type=Coach::streetType(plan.kind);
  float startY=Coach::shells[type].zone[Floor][0].p.y;
  U all=Coach::shells[type].available;int count=0;bool progressive=true;
  for(int pass=0;pass<2&&p.missing!=all;pass++)for(float x=-plan.l+.39f;x<plan.l&&p.missing!=all;x+=.73f){
   execute({simTick,-100-id,{x,startY,pass?-.28f:.28f},a.dir,4.6f},true);
   if(++count<=2)progressive&=p.missing!=all&&!p.exploded;
  }
  float range=12;V n;
  bool clear=!ray(type,p.missing,{plan.l+1,startY,0},{-1,0,0},range,n);
  bool ok=p.missing==all&&clear&&progressive&&p.disabled;
  logline("CAR FRAME car=%d %s blows=%d progressive=%d lost=%x all=%x clear=%d",j,ok?"PASS":"FAIL",count,int(progressive),p.missing,all,int(clear));
  errors+=!ok;
 }
 errors+=recutCheck();
 logline("CAR CUTS failures=%d",errors);
 check(!errors,"block car QA");
}
