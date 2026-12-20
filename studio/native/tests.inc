// Hidden integration check. Uses the actual London rows, gameplay controls,
// fixed-step simulation, save serializer and command playback.
void verify(){
 using namespace Live;
 if(!isTest||!opt("--test"))fail("verification needs isolated test mode");
 int passed=0;
 auto check=[&](bool ok,const char* name){
  if(!ok){logline("VERIFY FAIL %s at tick=%d",name,simTick);fail(name);}
  logline("VERIFY PASS %s",name);++passed;
 };
 auto fresh=[](){numEdits=0;replay=false;clearWorld();triggerCost=0;};
 auto steps=[](int count){for(int j=0;j<count;++j){tick();eventCount=0;}};
 constexpr float dt=1.f/60.f;
 const V apron{488.f,1.8f,1349.f},front{0,0,-1};
 fresh();
 U blank=stateHash();
 spot(7);useService();
 check(liftBank>=0&&liftHere==0&&liftTarget==15,"Cedar House entrance and lift panel");
 useService();steps(260);
 check(!serviceBusy()&&user.eye.y>54&&user.eye.y<57,"lift arrived at original upper landing");
 useService();useService();steps(260);
 check(!serviceBusy()&&user.eye.y<3,"return lift to entrance");
 fresh();spot(8);int bus=Actors::riding;
 check(bus>=0&&Actors::seeds[bus].kind==1,"board Westminster bus");
 V busStart=Actors::states[bus].p;steps(480);
 logline("VERIFY BUS travel=%.2f",len(Actors::states[bus].p-busStart));
 check(ab(user.eye.y-Actors::states[bus].p.y-3.2f)<.002f,"passenger follows active bus");
 useService();check(Actors::riding<0,"alight");
 fresh();spot(9);
 check(user.mode==2&&user.grounded,"vehicle park spawn");
 V field=user.eye-V{0,1.132f,0};
 logline("PARK spawn=%.3f %.3f %.3f",field.x,field.y,field.z);
 check(!Terrain::touch(field,field,5,0)&&!Terrain::touch(field,field+V{0,.25f,0},48,0)&&!Terrain::touch(apron,{488,.118f,1349},34,0)&&!Terrain::strikes,"ordinary travel near miss and paved surface controls");
 V begin=user.eye;
 V rut{};
 for(int j=0;j<240&&Terrain::strikes<12;++j){travel(dt,1,0,true,false);steps(1);if(Terrain::strikes==4)rut={user.eye.x+.73f,field.y+1,user.eye.z};}
 logline("PARK car=%.3f %.3f %.3f cuts=%d distance=%.2f",user.eye.x,user.eye.y,user.eye.z,Terrain::strikes,len(user.eye-begin));
 check(Terrain::strikes>=8&&len(user.eye-begin)>6,"sustained park driving displaces soil");

 float cutLevel=level(rut,3.f),probe=3.f;V normal;
 int found=Live::ray(rut,{0,-1,0},probe,normal);
 logline("PARK bed=%.4f height=%.4f ray=%.4f row=%d",field.y,cutLevel,rut.y-probe,found);
 check(cutLevel<field.y-.035f&&found==-3&&ab(cutLevel-rut.y+probe)<.002f,"furrow geometry floor and aiming agree");
 spot(2);steps(10);spot(9);
 check(ab(level(rut,3)-cutLevel)<.001f,"depression survives return");
 U groundHash=stateHash();int time=simTick;
 save();fresh();replayStart(true,true);steps(time);replayCommands();
 check(!replay&&groundHash==stateHash()&&ab(level(rut,3)-cutLevel)<.001f,"vehicle terrain save and replay");
 fresh();
 face(apron,apron+front,true);
 check(groundUser(apron,1)&&user.mode==1&&user.grounded,"estate pavement spawn");
 float y=level(user.eye,3);
 check(y>0&&y<.5f&&ab(user.eye.y-y-1.692f)<.005f,"floor and eye clearance");
 pointCamera(getCamera(),false);
 int wall=aimRow;V wallPos=aimPoint;
 logline("VERIFY wall=%d owner=%d distance=%.3f ground=%.3f",wall,focusOwner,aimDist,y);
 check(wall>=0&&focusOwner==towerIDs[0]&&aimDist>7&&aimDist<9&&aimNormal.z>.99f,"estate facade ray");
 check(Live::overlap(wallPos,{.05f,.05f,.05f}),"facade blocks player volume");
 V start=user.eye;
 travel(dt,0,0,false,true);
 check(user.vy>0&&!user.grounded,"walk jump");
 for(int j=0;j<65;j++)travel(dt,0,0,false,false);
 check(user.grounded&&ab(user.eye.y-start.y)<.01f,"walk landing");
 for(int j=0;j<155;j++)travel(dt,1,0,false,false);
 float gap=user.eye.z-wallPos.z;
 logline("VERIFY walk_m=%.3f wall_clearance=%.3f",start.z-user.eye.z,gap);
 check(start.z-user.eye.z>7&&gap>.22f&&gap<.48f&&user.grounded,"walk stopped against facade");
 pointCamera(getCamera(),false);
 check(aimRow==wall&&aimDist<.5f,"close wall targeting");
 int broken=strike(2.3f);
 check(broken>0&&removed[wall]&&Phys::moving>0&&numEdits==1&&totalEvents>0,"local material break from player ray");
 steps(8);
 check(Phys::contacts>0||Phys::sleeping>0,"local debris contacts");
 fresh();
 check(!removed[wall]&&stateHash()==blank&&!Phys::pieces&&!Phys::moving&&!Phys::sleeping&&!numEdits&&!totalEvents,"restore original blocks");

 face(apron,apron+front);
 check(groundUser(apron,2)&&user.mode==2,"vehicle on pavement");
 start=user.eye;
 for(int j=0;j<30;j++)travel(dt,1,0,false,false);
 check(start.z-user.eye.z>.8f&&user.v>4&&user.grounded&&!numEdits,"vehicle acceleration and road contact");
 for(int j=0;j<90&&!numEdits;j++)travel(dt,1,0,false,false);
 logline("VERIFY car_m=%.3f rebound=%.3f hit_rows=%d",start.z-user.eye.z,user.v,toolHits);
 check(numEdits==1&&toolHits>0&&user.v<0&&Phys::moving>0,"vehicle collision damages facade and rebounds");

 fresh();spot(3);scenario(5);
 check(Phys::towers==5&&numEdits==5&&Phys::moving>10000&&Phys::pieces>60000,"five simultaneous owner releases");
 int initial=Phys::pieces,peak=0;
 for(int j=0;j<1800&&(Phys::moving||Phys::queuedStructure()||Phys::hasCutJobs());j++){
  steps(1);if(Phys::contacts>peak)peak=Phys::contacts;
 }
 logline("VERIFY settled tick=%d moving=%d rest=%d members=%d peak_contacts=%d hash=%08x",simTick,Phys::moving,Phys::sleeping,Phys::pieces,peak,stateHash());
 check(peak>0&&!Phys::moving&&Phys::sleeping>10000&&Phys::pieces>=initial,"pile retains all pieces at rest");
 // A quiet simulation is insufficient if released floors lock at full height.
 bool fell=true;
 for(int id:towerIDs){
  double mass=0,start=0,finish=0;
  for(int j=0;j<Phys::bodies.n;j++){
   auto& b=Phys::bodies[j];if(b.owner!=id||b.pinned||b.chip||b.center.y<20)continue;
   start+=b.center.y*b.mass;finish+=b.p.y*b.mass;mass+=b.mass;
  }
  logline("FULL FALL id=%d original=%.2f settled=%.2f drop=%.2f",id,start/mass,finish/mass,(start-finish)/mass);
  fell&=mass>0&&finish<start*.78;
 }
 check(fell,"upper floors of each fully released tower lose substantial height");
 const V above{494,68,1336};
 pointCamera(look(above,{493,1,1336}),false);
 check(aimRow==-2&&aimDist>1&&aimPoint.y>0,"nearest ray targets real rubble");
 V top=aimPoint;
 float levelY=Phys::floor({top.x,top.y+.01f,top.z},.1f);
 check(ab(levelY-top.y)<.02f&&Phys::overlap(top,{.03f,.03f,.03f}),"oriented rubble ground and overlap agree with ray");
 int wake=strike(6.f);
 check(wake>0&&Phys::moving>0&&numEdits==6,"secondary impact wakes settled pieces");
 steps(12);
 U saved=stateHash();
 int count=numEdits,duration=simTick,rows=Phys::pieces,active=Phys::moving,changed=toolHits;
 User savedUser=user;
 logline("VERIFY saving tick=%d edits=%d wake=%d moving=%d members=%d hash=%08x",duration,count,wake,active,rows,saved);
 Live::save();
 check(!strcmp(message,"Saved London damage and player"),"isolated save committed");
 fresh();spot(1);
 memset(edits,0,sizeof edits);
 check(stateHash()==blank&&!Phys::pieces&&!toolHits&&!simTick,"clear before loading from disk");
 replayStart(true,true);
 check(replay&&score==1&&numEdits==count&&stopTick==duration&&expected==saved,"read edit history and destination");
 // Process the final tick's commands at its boundary, before advancing
 // physics beyond the instant represented by the save.
 steps(duration);replayCommands();
 check(!replay&&replayIndex==count&&simTick==duration&&stateHash()==saved,"deterministic saved world replay");
 check(toolHits==changed&&Phys::moving==active&&Phys::pieces==rows&&Phys::towers==5,"restored edits and motion counts");
 check(user.mode==savedUser.mode&&len(user.eye-savedUser.eye)<.0001f&&user.yaw==savedUser.yaw&&user.pitch==savedUser.pitch,"restored player view");
 fresh();
 check(stateHash()==blank&&!Phys::pieces&&!Phys::towers&&!Phys::contacts&&!Phys::sleeping&&!Phys::moving&&!numEdits&&!removed[wall],"final reset");
 logline("VERIFY OK checks=%d saved_hash=%08x",passed,saved);
}
