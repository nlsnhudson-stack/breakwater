// Live, fixed-tick pair tests. Only the initial poses and service clock are
// fixtures. Each collision, transfer of authority, breakup and fall runs in tick().
void pairCheck(){
 if(!isTest)fail("aircraft pairs require an isolated save");
 bool photos=opt("--shots");
 int failures=0,passes=0,start=Flight::startMode;
 Flight::startMode=0;
 auto& a=Flight::plane;auto& b=Flight::second;
 auto& contacts=Flight::contacts;
 auto check=[&](bool ok,const char* s){if(ok)++passes;else ++failures;logline("PAIR %s %s",ok?"PASS":"FAIL",s);};
 auto reset=[](){
  if(split)toggleSplit();numEdits=0;replay=false;clearWorld();Menu::open(Menu::NONE);consume();
 };
 auto shot=[&](const char* name,Camera cam,bool players=false){
  if(!photos)return;
  bool old=split;if(!players)split=false;
  render(cam,players,0,0);targets();capture(name);SwapBuffers(dc);split=old;
 };
 auto step=[](int n){while(n--){tick();Render::GPU::impacts(events,eventCount,drawTime());eventCount=0;}};
 auto duo=[&](float lane){
  reset();toggleSplit();Flight::launch(0,2);Flight::launch(1,2);
  a.p={0,230,1780};b.p={lane,230,1700};a.yaw=0;b.yaw=3.14159265f;
  a.v={0,0,-107};b.v={0,0,107};user.eye=a.p;guest.eye=b.p;user.yaw=a.yaw;guest.yaw=b.yaw;
 };
 auto encounter=[&](int first,int second,int limit){
  while(!contacts.cooldown[first][second]&&limit-->0)step(1);
  auto& p=Flight::at(first);auto& q=Flight::at(second);
  logline("PAIR t=%d ids=%d/%d cool=%d hits=%d/%d tears=%d/%d crash=%d/%d breaks=%d/%d wing=%.4f/%.4f speed=%.2f/%.2f range=%.2f",
   simTick,first,second,contacts.cooldown[first][second],p.impacts,q.impacts,p.tears,q.tears,p.crashed,q.crashed,
   p.breaks,q.breaks,p.spar[3].area,q.spar[3].area,len(p.v),len(q.v),len(p.p-q.p));
  return contacts.cooldown[first][second]>0;
 };
 auto reload=[&](){
  int ticks=simTick,pairs=contacts.pairs;U hash=stateHash();
  save();reset();bool empty=!a.exists&&!b.exists&&!contacts.pairs;
  replayStart(true,true);bool loaded=replay;step(ticks);replayCommands();
  return empty&&loaded&&!replay&&simTick==ticks&&contacts.pairs==pairs&&stateHash()==hash;
 };
 auto momentum=[](const Flight::State& s){
  V p=s.v*Flight::dryMass[s.model];
  for(auto& d:s.piece)if(d.away)p+=(d.v-s.v)*d.mass;
  return p;
 };
 duo(37.5f);step(5);
 check(split&&a.pilot==1&&b.pilot==2&&a.p.z<1774&&b.p.z>1706&&len(getCamera().eye-guestView().eye)>35,"two independent pilots advancing on opposite headings");
 step(50);
 check(a.p.z<b.p.z&&!contacts.cooldown[0][1]&&!a.impacts&&!b.impacts&&!a.crashed&&!b.crashed&&!a.breaks&&!b.breaks,
       "overlapping broad phase, separated tips cross safely");
 duo(29);
 check(encounter(0,1,42)&&a.impacts&&b.impacts,"swept wing-to-wing graze reaches both airframes");
 check(a.spar[3].area<1&&b.spar[3].area<1&&a.spar[2].area==1&&b.spar[2].area==1&&a.breaks&&b.breaks,
       "only the facing starboard wings shed span");
 check(!a.crashed&&!b.crashed&&a.v.z< -54&&b.v.z>54&&a.pilot==1&&b.pilot==2,
       "outer wing strike preserves forward travel and controls");
 step(4);shot("pair-graze.tga",look((a.p+b.p)*.5f+V{16,39,27},(a.p+b.p)*.5f));
 duo(0);step(6);shot("pair-approach.tga",getCamera(),true);
 check(encounter(0,1,25)&&contacts.incidents&&a.impacts&&b.impacts&&a.crashed&&b.crashed,
       "opposing nose strike transfers both pilots to crash dynamics");
 check(a.v.z> -53&&b.v.z<53&&a.tears&&b.tears&&a.breaks&&b.breaks,"reciprocal deceleration, tears and loose assemblies");
 V sum=momentum(a)+momentum(b);
 logline("PAIR first impact net momentum=(%.3f %.3f %.3f) tonne m/s",sum.x,sum.y,sum.z);
 check(len(sum)<65,"equal-mass impact conserves linear momentum including detached assemblies");
 step(6);shot("pair-impact.tga",look((a.p+b.p)*.5f+V{60,14,19},(a.p+b.p)*.5f));
 step(32);
 int broken=a.breaks+b.breaks,damage=a.tears+b.tears;
 V posA=a.p,posB=b.p,velA=a.v,velB=b.v;
 check(reload()&&split&&a.pilot==1&&b.pilot==2&&a.crashed&&b.crashed&&a.breaks+b.breaks==broken&&a.tears+b.tears==damage&&
       len(posA-a.p)+len(posB-b.p)+len(velA-a.v)+len(velB-b.v)<.002f,"mid-fall disk save restores both pilots, motion and damage");
 step(35);
 check(a.p.y+b.p.y<posA.y+posB.y&&len(a.p-posA)>1&&len(b.p-posB)>1,"gravity and motion continue after load");
 shot("pair-wreck.tga",getCamera(),true);
 reset();Flight::launch(0,2);Flight::Airline::seek(1,119);
 auto& route=Flight::Airline::live.route[1];auto& jet=Flight::Airline::live.jets[1];
 auto& independent=Flight::Airline::live.route[2];
 V oldJet=jet.v,path=norm(oldJet);
 a.p=jet.p+path*98;a.v=path*(-Flight::speed(2));a.yaw=jet.yaw+3.14159265f;a.pitch=-jet.pitch;
 user.eye=a.p;user.yaw=a.yaw;
 step(5);
 check(!Flight::Airline::released(1)&&route.phase>119&&len(jet.v)>20,"scheduled airliner advances before contact");
 shot("pair-service.tga",getCamera(),true);
 check(encounter(0,3,46)&&Flight::Airline::released(1)&&a.impacts&&jet.impacts,"contact hands the moving service to the physics simulation");
 check(a.crashed&&jet.crashed&&a.tears&&jet.tears&&len(jet.v-oldJet)>8&&dot(a.v,path)>-97,
       "unequal-mass collision damages and deflects both aircraft");
 double phase=route.phase,other=independent.phase;V at=jet.p;step(22);
 check(route.phase==phase&&independent.phase>other&&len(jet.p-at)>1,"struck service leaves the timetable while independent flights continue");
 shot("pair-traffic.tga",look((a.p+jet.p)*.5f+V{82,36,-26},(a.p+jet.p)*.5f));
 V jetPos=jet.p,jetVel=jet.v;int jetDamage=jet.tears,jetParts=jet.breaks;
 check(reload()&&!split&&a.pilot==1&&Flight::Airline::released(1)&&route.phase==phase&&jet.crashed&&jet.tears==jetDamage&&
       jet.breaks==jetParts&&len(jet.p-jetPos)+len(jet.v-jetVel)<.002f,"disk save preserves the released service, wreck state and motion");
 step(12);check(route.phase==phase&&len(jet.p-jetPos)>1,"restored airliner continues free flight without snapping to schedule");
 reset();Flight::startMode=start;
 logline("PAIR CHECKS passed=%d failed=%d",passes,failures);
 if(failures)fail("aircraft pair integration checks");
}
