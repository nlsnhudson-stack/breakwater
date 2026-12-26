// A test track: how each vehicle pulls away, stops, turns in, holds a bend and
// comes out of a slide, on level tarmac. `--map-handling` prints the table.
static void mapHandling(){
 mapStart();int errors=0,only=option("--car=",-1);
 if(opt("--drive-hedge")){
  // Through hedges in the fields, at walking pace, town speed and flat out.
  int seen[6]={};int done=0,bad=0;const int c=only<0?0:only;const float v[]={3,8,14,22};
  for(int i=streetFirst;i<havenFirstRow&&done<8;i+=1){
   const auto b=boxes[i];seen[0]++;if((b.flags&255)==8)seen[1]++;if((b.flags&255)==8&&(b.flags&256))seen[2]++;if((b.flags&255)!=8||b.s.x*b.s.z<1.4f||b.s.y>1.4f||b.s.y<.7f||(U(i)*2654435761u>>8)%997)continue;
   // Where the lower course runs on both sides: a hedge, not a pot plant.
   V run=b.s.x>b.s.z?V{1,0,0}:V{0,0,1};int more=0;query(b.p,{3,.5f,3},[&](int j){more+=(boxes[j].flags&255)==8&&ab(boxes[j].s.y-b.s.y)<.03f;});seen[3]++;if(more<4)continue;seen[4]++;
   const V into={run.z,0,run.x},from=b.p-into*9.f;float y=footing(from+V{0,1.5f,0},3);if(y<-50)continue;seen[5]++;
   numEdits=0;user.mode=0;clearWorld();visitStreet();consume();for(int k=0;k<Cars06::merseySlots;k++)Actors::states[Actors::nRoad+k].hidden=true;
   user.eye={from.x,y+1.7f,from.z};user.yaw=atan2f(into.x,-into.z);if(!WorldTraffic::bring(c))continue;StreetMotor::board(c);if(user.mode!=2)continue;user.eye={from.x,y+1.132f,from.z};user.yaw=atan2f(into.x,-into.z);user.v=v[done%4];
   float low=100;int kinds[2]={};for(int k=0;k<int(60*18/v[done%4])&&k<400;k++){travel(1.f/60,.35f,0,false,false);const int held=Road::sweep.row;tick();eventCount=0;const float d=dot(user.eye-b.p,into);if(d>-3&&d<4){low=mn(low,user.v);if(held>=0&&low<v[done%4]*.6f)kinds[0]=int(boxes[held].flags&255),kinds[1]=held;}
    if(d>2.2f&&d<2.6f){char n[20];sprintf(n,"he-%d",done);frame(getCamera(),n);}}
   int gone=0;query(b.p,{4,2,4},[&](int){});for(int j=i-6;j<i+6;j++)gone+=removed[j];const float far=dot(user.eye-b.p,into);bad+=far<3;
   logline("HANDLING HEDGE at %.0f %.0f %.0f in at %.0f m/s slowest %.1f, got %.1f m past, %d rows gone, held by mat %d row %d, wear %.2f",b.p.x-streetOrigin.x,b.p.y,b.p.z-streetOrigin.z,v[done%4],low,far,gone,kinds[0],kinds[1],wheelState.panel.wear);++done;
  }
  logline("HANDLING HEDGE %s tried %d (rows %d leaf %d low course %d right size %d in a run %d on ground %d)",bad?"FAIL":"PASS",done,seen[0],seen[1],seen[2],seen[3],seen[4],seen[5]);return;
 }
 if(opt("--drive-fleet")){
  // Every vehicle from the front and from the back, for looking at.
  const V at=streetOrigin+V{float(option("--x=",-436)),0,float(option("--z=",179))};const int lo=only<0?0:only,hi=only<0?Cars06::merseyModels:only+1;
  for(int c=lo;c<hi;c++){
   numEdits=0;user.mode=0;clearWorld();visitStreet();consume();user.eye=at+V{0,1.7f,0};user.yaw=1.5707963f;if(!WorldTraffic::bring(c)){logline("HANDLING no room for %d",c);continue;}
   auto& a=Actors::states[Actors::nRoad+c];a.p=at+V{0,a.p.y-streetOrigin.y,0};a.dir={1,0,0};for(int i=0;i<Cars06::merseySlots;i++)if(i!=c)Actors::states[Actors::nRoad+i].hidden=true;
   const auto& q=Coach::Street::plan(Cars06::merseyFirst+c);const float d=q.l*1.35f+q.w*1.3f+.7f;const V mid=a.p+V{0,q.roof*.46f,0};char n[20];
   for(int k=0;k<3;k++){const V e=k==2?V{0,.18f,1}:k?V{-.72f,.36f,.72f}:V{.72f,.30f,.72f};Camera s=look(mid+e*d,mid);s.tanHalfY=.40f;sprintf(n,"fl-%02d%c",c,"abc"[k]);frame(s,n);}
  }
  logline("HANDLING FLEET PASS");return;
 }
 if(opt("--drive-plough")){
  // Through a row of houses and out of the other side. What is left of it?
  const V at=streetOrigin+V{float(option("--x=",-436)),0,float(option("--z=",176))};const int c=only<0?0:only;
  const bool was=funCarMode;
  for(int j=0;j<4;j++){
   const float v[]={10,18,28,28};funCarMode=j<3;numEdits=0;user.mode=0;clearWorld();visitStreet();consume();for(int i=0;i<Cars06::merseySlots;i++)Actors::states[Actors::nRoad+i].hidden=true;
   const float yaw=float(option("--yaw=",0))*.0174533f;const V way=forward(yaw);user.eye=at+V{0,1.7f,0};user.yaw=yaw;check(WorldTraffic::bring(c),"Room for a car");StreetMotor::board(c);user.eye=at+V{0,1.132f,0};user.yaw=yaw;user.v=v[j];float low=100;
   for(int k=0;k<560;k++){travel(1.f/60,k<300?1.f:0.f,0,false,k>300);tick();Phys::blend=1;Render::GPU::impacts(events,eventCount,drawTime());eventCount=0;low=mn(low,user.v);
    if(k==60||k==299||k==559){char n[20];sprintf(n,"hp-%d%c",j,k==60?'a':k==299?'b':'c');const V r{-way.z,0,way.x};Camera cam=look(user.eye+way*(k==60?-4.5f:3.5f)+r*(k==60?3.4f:-2.3f)+V{0,k==60?1.5f:.7f,0},user.eye+way*(k==60?0.f:.4f)+V{0,-.4f,0});if(k!=60)cam.tanHalfY=.62f;if(k==559){const V m=at+way*22.f;cam=look(m+r*-26.f+V{0,9,0},m+V{0,5,0});}frame(cam,n);}}
   auto& d=wheelState.panel;int off=0;for(U m=d.missing;m;m&=m-1)++off;auto& a=CarCuts::past[Coach::streetType(Road::spec(motorChoice).mesh)];
   logline("HANDLING PLOUGH fun %d at %.0f m/s: went %.0f m, slowest %.1f, now %.1f, wear %.2f engine %.2f fire %.2f lost %06x (%d), wheels %.2f %.2f %.2f %.2f, stopped %d, edits %d",int(funCarMode),v[j],dot(user.eye-at,way),low,user.v,d.wear,a.engine,d.fire,d.missing,off,a.mount[0],a.mount[1],a.mount[2],a.mount[3],int(d.disabled),numEdits);
  }
  funCarMode=was;return;
 }
 if(opt("--drive-wrecks")){
  // A standing vehicle hit in the side, beside a blast, and burnt out.
  const V at=streetOrigin+V{float(option("--x=",-318)),0,float(option("--z=",419))}+V{0,0,.3f};const int c=only<0?0:only;
  for(int j=0;j<4;j++){
   numEdits=0;user.mode=0;clearWorld();visitStreet();consume();for(int i=0;i<Cars06::merseySlots;i++)Actors::states[Actors::nRoad+i].hidden=true;
   user.eye=at+V{0,1.7f,0};user.yaw=1.5707963f;check(WorldTraffic::bring(c),"Room for a standing vehicle");const int id=Actors::nRoad+c;auto& a=Actors::states[id];a.p=at+V{0,a.p.y-at.y,0};a.dir=j?V{1,0,0}:V{0,0,1};
   const int other=c==7?14:7;
   if(!j){user.eye=at+V{-13,1.7f,0};check(WorldTraffic::bring(other),"Room for a car");StreetMotor::board(other);user.eye=at+V{-13,1.132f,0};user.yaw=1.5707963f;user.v=20;}else user.eye=at+V{-9,1.7f,3};
   if(j==1)execute({simTick,0,at+V{.8f,.6f,-2.2f},{},2.2f,1,2},true);
   if(j==2)execute({simTick,0,at+V{1.6f,.5f,-.2f},{},2.2f,1,2},true);
   if(j==3){auto& d=Actors::dents[id];d.wear=1;d.fire=1;d.fuel=1;d.crumple[1]=.8f;d.count=5;d.disabled=true;}
   for(int k=0;k<(j==3?1500:240);k++){if(!j)travel(1.f/60,k<30?1.f:0.f,0,false,k>50);tick();Phys::blend=1;Render::GPU::impacts(events,eventCount,drawTime());eventCount=0;
    if(j==3&&Actors::dents[id].exploded){for(int q=0;q<500;q++){tick();Phys::blend=1;Render::GPU::impacts(events,eventCount,drawTime());eventCount=0;}break;}}
   const auto& q=Coach::Street::plan(Cars06::merseyFirst+c);const float far=q.l*1.35f+q.w*1.3f+1.2f;const V mid=a.p+V{0,q.roof*.4f,0};char n[20];
   for(int k=0;k<2;k++){Camera s=look(mid+(k?V{-.62f,.42f,-.72f}:V{.62f,.42f,-.72f})*far,mid);s.tanHalfY=.45f;sprintf(n,"wk-%d%c",j,"ab"[k]);frame(s,n);}
   auto& d=Actors::dents[id];logline("HANDLING WRECK %d: lost %06x wear %.2f fire %.2f moved %.1f",j,d.missing,d.wear,d.fire,len(a.p-at));
  }
  return;
 }
 if(opt("--drive-shunt")){
  // Into another car off centre: square behind, one corner, its side, and head on.
  const V at=streetOrigin+V{float(option("--x=",-436)),0,float(option("--z=",176))};const int c=only<0?0:only;static const char* names[]={"square behind","rear corner","rear wing from the side","corner to corner head on"};
  for(int j=0;j<4;j++){
   numEdits=0;user.mode=0;clearWorld();visitStreet();consume();for(int i=0;i<Cars06::merseySlots;i++)Actors::states[Actors::nRoad+i].hidden=true;
   const V other=j==2?V{12,0,-1.55f}:V{12,0,j==1?1.15f:j==3?1.0f:0};user.eye=at+other+V{0,1.7f,0};user.yaw=1.5707963f;check(WorldTraffic::bring(1),"Room for a standing car");auto& b=Actors::states[Actors::nRoad+1];b.p=at+other+V{0,b.p.y-at.y,0};b.dir=j==2?V{0,0,-1}:j==3?V{-1,0,0}:V{1,0,0};
   user.eye=at+V{0,1.7f,0};check(WorldTraffic::bring(c),"Room for a car");StreetMotor::board(c);user.eye=at+V{0,1.132f,0};user.yaw=1.5707963f;user.v=16;const float yaw0=user.yaw;const V dir0=b.dir;float spin=0,mine=0;
   for(int k=0;k<200;k++){for(int i=0;i<Cars06::merseySlots;i++)if(i!=1&&i!=c)Actors::states[Actors::nRoad+i].hidden=true;travel(1.f/60,k<60?.15f:0,0,false,false);tick();Phys::blend=1;Render::GPU::impacts(events,eventCount,drawTime());eventCount=0;if(opt("--trace")&&k%6==0)logline("  k=%d v=%.1f x=%.1f gap=%.1f theirs v=%.1f across=%.1f turn=%.2f rate=%.2f",k,user.v,user.eye.x-at.x,b.p.x-user.eye.x,b.speed,b.cruise,b.dwell*100,wheelState.tyres.rate);spin=mx(spin,ab(b.dwell));mine=mx(mine,ab(wheelState.tyres.rate));if(k==70){char n[20];sprintf(n,"sh-%d",j);Camera cam=look(user.eye+V{-7,5.f,.5f},(user.eye+b.p)*.5f);frame(cam,n);}}
   logline("HANDLING SHUNT %-24s theirs turned %.0f deg and went %.1f m, ours turned %.0f deg, now doing %.1f",names[j],57.3f*atan2f(b.dir.x*dir0.z-b.dir.z*dir0.x,dot(b.dir,dir0)),len(b.p-at-other),57.3f*(user.yaw-yaw0),user.v);
  }
  return;
 }
 if(opt("--drive-shots")){
  // What the driver sees: standing, pulling away, a bend, a slide, a fast road.
  const V at=streetOrigin+V{float(option("--x=",-436)),0,float(option("--z=",176))};const float yaw=float(option("--yaw=",85))*.0174533f;const int c=only<0?0:only;
  auto place=[&](float v){numEdits=0;user.mode=0;clearWorld();visitStreet();consume();user.eye=at+V{0,1.7f,0};user.yaw=yaw;check(WorldTraffic::bring(c),"Room for a car");StreetMotor::board(c);
   user.eye=at+V{0,1.132f,0};user.yaw=yaw;for(int k=0;k<12;k++)travel(1.f/60,0,0,false,false),tick();user.v=v;eventCount=0;};
  auto run=[&](int n,float gas,float side,bool hand){for(int k=0;k<n;k++){travel(1.f/60,gas,side,false,hand);tick();Phys::blend=1;Render::GPU::impacts(events,eventCount,drawTime());eventCount=0;}};
  place(0);run(20,0,0,false);frame(getCamera(),"hd-0");run(40,1,0,false);frame(getCamera(),"hd-1");run(60,1,0,false);frame(getCamera(),"hd-2");
  place(13);run(22,.8f,1,false);frame(getCamera(),"hd-3");place(14);run(10,0,1,true);run(16,.5f,1,true);frame(getCamera(),"hd-4");run(20,1,-.3f,false);frame(getCamera(),"hd-5");
  logline("HANDLING SHOTS v=%.1f",user.v);
  // Into the back of a standing car at rising speeds: what comes off it?
  for(int j=0;j<7;j++){
   const float v[]={2,4,6,9,13,18,26};numEdits=0;user.mode=0;clearWorld();visitStreet();consume();for(int i=0;i<Cars06::merseySlots;i++)Actors::states[Actors::nRoad+i].hidden=true;
   const V p=at,dir={1,0,0};user.eye=p+dir*12.f+V{0,1.7f,0};user.yaw=1.5707963f;check(WorldTraffic::bring(1),"Room for a standing car");auto& a=Actors::states[Actors::nRoad+1];a.p=p+dir*12.f+V{0,a.p.y-p.y,0};a.dir=dir;
   user.eye=p+V{0,1.7f,0};check(WorldTraffic::bring(c),"Room for a car");StreetMotor::board(c);user.eye=p+V{0,1.132f,0};user.yaw=1.5707963f;user.v=v[j];float low=100;
   for(int k=0;k<200;k++){travel(1.f/60,k<12*60/v[j]?.05f:0,0,false,false);tick();Phys::blend=1;Render::GPU::impacts(events,eventCount,drawTime());eventCount=0;low=mn(low,user.v);if(j==5&&k<60&&opt("--trace"))logline("BUMPT k=%d x=%.2f v=%.2f car=%d row=%d mat=%d up=%.2f",k,user.eye.x-p.x,user.v,Road::sweep.car,Road::sweep.row,Road::sweep.row>=0?int(boxes[Road::sweep.row].flags&2047):-1,uproar);if(k==int(700/v[j])+14||k==199){char n[20];sprintf(n,"hb-%d%c",j,k==199?'b':'a');Camera cam=look(user.eye+V{2.2f,1.3f,-5.2f},user.eye+V{2.6f,-.6f,0});frame(cam,n);}}
   auto& d=Actors::dents[Actors::nRoad+1];int off=0,own=0;for(U m=d.missing;m;m&=m-1)++off;for(U m=wheelState.panel.missing;m;m&=m-1)++own;
   logline("HANDLING BUMP at %.0f m/s (%.0f mph): theirs lost %d parts wear %.2f crumple %.2f, ours lost %d wear %.2f, went on at %.1f, moved it %.1f m",v[j],v[j]*2.237f,off,d.wear,d.crumple[1],own,wheelState.panel.wear,low,a.p.x-p.x-12);
  }
  return;
 }
 for(int c=0;c<Cars06::offered;c++){
  if(!Cars06::known[c]||(only>=0&&c!=only))continue;
  auto& a=wheelState.tyres;V at=streetOrigin;const char* name=Coach::Street::merseyTune(Cars06::merseyFirst+c).name;
  auto fresh=[&](float v){
   numEdits=0;replay=false;user.mode=0;clearWorld();visitStreet();consume();for(int i=0;i<Cars06::merseySlots;i++)Actors::states[Actors::nRoad+i].hidden=true;
   user.eye=at+V{0,1.7f,0};user.yaw=1.5707963f;check(WorldTraffic::bring(c),"Room to test a vehicle");StreetMotor::board(c);check(user.mode==2&&motorChoice==Road::choices+c,"Test driver");
   user.eye=at+V{0,1.132f,0};user.yaw=1.5707963f;user.v=0;for(int k=0;k<12;k++)travel(1.f/60,0,0,false,false),++simTick;
   user.v=v;user.eye.x=at.x;user.eye.z=at.z;eventCount=0;};
  auto go=[&](float throttle,float side,bool hand){travel(1.f/60,throttle,side,false,hand);++simTick;user.eye.x=at.x;user.eye.z=at.z;eventCount=0;};
  auto slip=[&]{return atan2f(a.lateral,mx(.5f,user.v));};
  const float top=Road::spec(Road::choices+c).limit;
  // Straight: 30 and 60 mph, the top speed, then a stop from 60 or near the top.
  fresh(0);float t30=0,t60=0,fast=0,stop=0,back=0;
  for(int k=0;k<1500;k++){go(1,0,false);if(!t30&&user.v>=13.41f)t30=(k+1)/60.f;if(!t60&&user.v>=26.82f)t60=(k+1)/60.f;fast=user.v;}
  float from=mn(26.8f,fast*.9f);fresh(from);int still=0;for(;still<600&&user.v>.2f;still++){go(-1,0,false);stop+=user.v/60;}
  for(int k=0;k<240;k++){go(-1,0,false);back=mn(back,user.v);}
  // Full lock at three speeds: how soon it answers, how tight, what it costs.
  float radius[3]={},answer[3]={},g[3]={},kept[3]={},after[3]={},most=0,tap[3]={};const float speeds[]={9,18,28};
  for(int j=0;j<3;j++){
   float v=mn(speeds[j],fast*.85f);fresh(v);float rate[90];
   for(int k=0;k<90;k++){go(.7f,1,false);rate[k]=ab(a.rate);most=mx(most,ab(slip()));}
   float steady=(rate[86]+rate[87]+rate[88]+rate[89])*.25f;for(int k=0;k<90;k++)if(rate[k]>=steady*.8f){answer[j]=(k+1)/60.f;break;}
   radius[j]=user.v/mx(.01f,steady);g[j]=user.v*steady/9.81f;kept[j]=user.v/v;
   int k=0;for(;k<90;k++){go(.7f,0,false);if(ab(a.rate)<.1f*steady)break;}after[j]=(k+1)/60.f;
   // A quick tap on the key, as used to correct the line.
   fresh(v);float yaw=user.yaw;for(int q=0;q<6;q++)go(.7f,1,false);for(int q=0;q<40;q++)go(.7f,0,false);tap[j]=ab(user.yaw-yaw)*57.3f;
  }
  // The handbrake: how far round in a second, then let go with a little gas.
  float v=mn(17.f,fast*.6f);fresh(v);float yaw=user.yaw,wide=0;for(int k=0;k<60;k++){go(k<6?0.f:.3f,1,k<36);wide=mx(wide,ab(slip()));}
  float round=ab(user.yaw-yaw)*57.3f,left=len(V{user.v,0,a.lateral});int caught=0;for(;caught<150;caught++){go(.8f,0,false);if(ab(slip())<.05f&&ab(a.rate)<.1f)break;}
  float out=user.v;
  // Flat out through a bend: does it hold a line, and does the tail step out?
  fresh(mn(14.f,fast*.6f));float power=0,hold=0;for(int k=0;k<120;k++){go(1,1,false);power=mx(power,ab(slip()));}for(int k=0;k<120;k++){go(1,.15f,false);hold=ab(slip());}
  // Thrown sideways on the handbrake and kept there on the throttle; then braking into a bend.
  fresh(mn(20.f,fast*.6f));for(int k=0;k<140;k++){if(k<30)go(0,1,true);else go(1,.8f,false);if(only>=0&&k%5==0)logline("  k=%d u=%.1f v=%.1f slip=%.0f rate=%.2f hand=%.2f lock=%.2f",k,user.v,a.lateral,slip()*57.3f,a.rate,a.hand,wheelState.steer);}const float drift=ab(slip()),pace=user.v;int gathered=0;for(;gathered<150;gathered++){go(.6f,0,false);if(ab(slip())<.05f&&ab(a.rate)<.1f)break;}
  fresh(mn(24.f,fast*.8f));float nose=0;for(int k=0;k<60;k++){go(-.7f,1,false);nose=mx(nose,ab(slip()));}
  logline("HANDLING SLIDE %-17s held at %.0f deg doing %.0f, gathered in %.1fs, braking into a bend slides %.0f",name,drift*57.3f,pace,gathered/60.f,nose*57.3f);
  logline("HANDLING %-17s 30mph %.1fs 60mph %.1fs top %.0f mph stop %.0fm %.1fs reverse %.0f | turn at 20/40/63 mph: answers %.2f %.2f %.2f s, radius %.0f %.0f %.0f m, %.1f %.1f %.1f g, keeps %.2f %.2f %.2f, straight in %.2f %.2f %.2f s, tap %.1f %.1f %.1f deg, slides %.0f | handbrake %.0f deg slides %.0f keeps %.0f of %.0f, caught %.1fs at %.0f | power slide %.0f, 2s after %.0f",
   name,t30,t60,fast*2.237f,stop,still/60.f,-back*2.237f,answer[0],answer[1],answer[2],radius[0],radius[1],radius[2],g[0],g[1],g[2],kept[0],kept[1],kept[2],after[0],after[1],after[2],tap[0],tap[1],tap[2],most*57.3f,round,wide*57.3f,left,v,caught/60.f,out,power*57.3f,hold*57.3f);
  (void)top;
 }
 logline("HANDLING %s errors=%d",errors?"FAIL":"PASS",errors);
}
