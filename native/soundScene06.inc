// Device-free captures from the normal simulation. One listener snapshot and
// one mixer submission per tick, with the same wind coupling as live play.
void soundScene06(){
 if(!isTest||!opt("--test")||split)fail("sound scene requires a single-view test run");
 for(int take=0;take<2;++take){
  const bool flight=take==1;
  const char* name=flight?"impact":"collapse";
  const char* file=flight?"London-impact06.wav":"London-collapse06.wav";
  const int ticks=(flight?12:15)*60;
  numEdits=0;replay=false;clearWorld();Menu::open(Menu::NONE);consume();
  if(!Audio::beginReel(ticks))fail("sound scene mixer");
  // The normal estate approach, or a street listener across from Cedar House.
  if(flight)Flight::estateTest(2);
  else face({486,1.85f,1361},{494,16,1336});
  logline("SOUND06 start scene=%s ticks=%d hz=60 playback=0 file=%s",name,ticks,file);
  int peak=0,peakContacts=0,firstMotion=-1,firstCrash=-1,lastMotion=-1;
  int contacts=0,puffs=0,eventTicks=0,landingTicks=0,quiet=0;
  auto& a=Flight::plane;
  for(int k=0;k<ticks;++k){
   // Give the listener a second of the undisturbed street. This command
   // releases the actual supports and lets the solver handle the descent.
   if(!flight&&k==60)scenario(1);
   tick();
   Camera listener=getCamera();
   windMix06();
   Audio::reelTick(listener,events,eventCount);
   contacts+=Phys::contacts;puffs+=eventCount;
   if(eventCount)++eventTicks;
   if(Phys::contacts&&eventCount&&firstMotion>=0&&k>firstMotion+30)++landingTicks;
   eventCount=0;
   if(a.crashed&&firstCrash<0)firstCrash=k;
   if(Phys::moving>peak)peak=Phys::moving;
   if(Phys::contacts>peakContacts)peakContacts=Phys::contacts;
   if(Phys::moving){
    if(firstMotion<0)firstMotion=k;
    lastMotion=k;
   }
   if(Phys::moving||Phys::queuedStructure()||Phys::hasCutJobs())quiet=0;
   else ++quiet;
   if((k+1)%60==0){
    logline("SOUND06 scene=%s sec=%d contacts=%d puffs=%d moving=%d sleeping=%d fronts=%d pieces=%d quietTicks=%d",name,(k+1)/60,contacts,puffs,Phys::moving,Phys::sleeping,Phys::fronts.n,Phys::pieces,quiet);
    contacts=puffs=0;
   }
  }
  int damaged=0,id=towerIDs[0];
  for(int i=ownerStart[id];i<ownerStart[id+1];++i)damaged+=removed[ownerRows[i]]!=0;
  logline("SOUND06 result scene=%s firstMotion=%d lastMotion=%d crash=%d edits=%d owner=%d damagedRows=%d totalPuffs=%u eventTicks=%d contactEventTicksAfterHalfSec=%d peakMoving=%d peakContacts=%d finalMoving=%d sleeping=%d quietTicks=%d hash=%08x",name,firstMotion,lastMotion,firstCrash,numEdits,id,damaged,totalEvents,eventTicks,landingTicks,peak,peakContacts,Phys::moving,Phys::sleeping,quiet,stateHash());
  // Keep the unmodified reel writer usable for matched older-mixer captures.
  if(!Audio::endReel()||!MoveFileExA("London-soundtrack.wav",file,9))fail("sound scene WAV");
  if(simTick!=ticks||!numEdits||!damaged||!peak||!peakContacts||!eventTicks||!Phys::sleeping)
   fail("sound scene missing material damage or impacts");
  if(flight){
   if(firstCrash<0||!a.impacts)fail("sound scene missing aircraft collision");
  }else if(!Phys::towers||firstMotion<60||!landingTicks||Phys::moving>=peak/2)
   fail("sound scene missing tower fall or settling");
 }
 logline("SOUND06 PASS scenes=2 playback=0");
}

// Four real player actions in one simulation. Cut the listener between
// sites ahead of each hit so that the entire transient is heard in place.
void soundTools06(){
 if(!isTest||!opt("--test")||split)fail("tools sound requires a single-view test run");
 struct Shot {int frame,tool,material;V eye;float targetZ;};
 constexpr Shot shots[]={
  { 30,1,3,{470,1.9f,1417},1424},       // street-facing brick, 6.49 m
  {222,0,3,{469,1.88f,1453.6f},1452},  // opposite brick wall, 1.37 m
  {330,0,5,{479,2.005f,1339.45f},1338},// Cedar House window, 1.38 m
  {444,1,0,{551,2.55f,1165},1148}       // solid concrete, 16.74 m
 };
 constexpr int ticks=11*60;
 numEdits=0;replay=false;clearWorld();Menu::open(Menu::NONE);consume();
 if(!Audio::beginReel(ticks))fail("tools sound setup");
 int checked=0,contacts=0,peak=0;
 auto advance=[&](){
  tick();
  contacts+=Phys::contacts;if(Phys::moving>peak)peak=Phys::moving;
  Audio::reelTick(getCamera(),events,eventCount);eventCount=0;
 };
 for(auto& s:shots){
  while(simTick<s.frame-30)advance();
  face(s.eye,{s.eye.x,s.eye.y,s.targetZ});
  while(simTick<s.frame)advance();
  pointCamera(getCamera(),false,true);
  int row=aimRow,mat=row<0?-1:Phys::materialOf(row);
  logline("TOOLS06 fire tick=%d tool=%s dist=%.3f row=%d mat=%d target=%.3f,%.3f,%.3f",simTick,Toy::names[s.tool],aimDist,row,mat,aimPoint.x,aimPoint.y,aimPoint.z);
  if(mat!=s.material||removed[row])fail("tools scene target material");
  int prior=Phys::bodies.n,before=numEdits;
  Toy::selected=s.tool;kitMotion06(0);
  if(!Toy::use(radius))fail("tools scene action");
  // Wait for the tool's own delay and Toy::step to commit the edit.
  while(simTick<s.frame+6&&numEdits==before)advance();
  int pieces=0,glass=0;
  for(int i=prior;i<Phys::bodies.n;++i){
   auto& b=Phys::bodies[i];
   if(b.pinned)continue;
   if(b.base==row)++pieces;
   if(b.material==5&&len(b.center-aimPoint)<6.f)++glass;
  }
  logline("TOOLS06 hit tick=%d edits=%d sourceBodies=%d glassBodies=%d moving=%d sleeping=%d",simTick-1,numEdits-before,pieces,glass,Phys::moving,Phys::sleeping);
  if(numEdits!=before+1||!removed[row]||!pieces||bool(glass)!=(mat==5))
   fail("tools scene missing or unexpected physical material");
  ++checked;
 }
 while(simTick<ticks)advance();
 if(!Audio::endReel()||!MoveFileExA("London-soundtrack.wav","London-tools06.wav",9))fail("tools scene WAV");
 if(!contacts||!totalEvents||!peak||checked!=4)fail("tools scene physical impacts");
 logline("TOOLS06 PASS ticks=%d actions=%d contacts=%d puffs=%u peakMoving=%d hash=%08x playback=0",simTick,checked,contacts,totalEvents,peak,stateHash());
}

// Exercise the producer, queue, consumer and output limiter synchronously.
// Timings cover mixBlock only. All comparisons use the final stereo PCM.
void soundRoute06(){
 namespace M=Audio::Mixer;
 namespace R=Audio::Mixer::Rubble;
 if(!isTest||M::worker||M::offline)fail("routing requires offline test");
 enum Case {Bed,Left,Right,Far,NearFirst,FarFirst,QueuedNear,QueuedFar,Visual,Glass,Loaded,Repeat,Reset,Cases};
 constexpr int blocks=125,n=M::N;
 struct Result {U hash;double l,r,power,late;int panes,slams,crashes;};
 Result result[Cases]={};
 double ms[Cases*blocks],sum=0;int times=0,misses=0;
 Camera cam={{120,2,310},{0,0,-1},{1,0,0},{0,1,0},1,1};
 V left=cam.eye+V{-8,0,-2},right=cam.eye+V{8,0,-2},far=cam.eye+V{160,0,-40};
 bool clean=true,liveAtReset=false;
 for(int c=0;c<Cases;c++){
  M::clear();M::offline=true;
  auto& out=result[c];out.hash=2166136261u;
  auto publish=[&](){M::submit(cam,nullptr,0,0,0,.01f,{},false);};
  for(int j=0;j<blocks;j++){
   Puff rain[64];int count=0;
   if(j==10){
    if(c==Left||c==Right||c==Far||c==Reset)
     M::send(Audio::PlaneCrash,c==Left||c==Reset?left:c==Right?right:far,.55f);
    if(c>=NearFirst&&c<=QueuedFar){
     bool first=c==NearFirst||c==QueuedNear;
     M::send(Audio::PlaneCrash,first?left:far,first?.55f:1.f);
     if(c>=QueuedNear)publish();
     M::send(Audio::PlaneCrash,first?far:left,first?1.f:.55f);
    }
    if(c==Visual)for(int i=0;i<5;i++)rain[count++]={left,.72f,0,PuffVisualOnly|5u};
   }
   if(c>=Glass&&c<=Repeat&&j>=10&&j<90){
    for(int i=0;i<64;i++)rain[count++]={i&1?left:right,1.f,0,5u};
    if(c!=Glass){
     if(j==20)M::send(Audio::PlaneCrash,left,.9f);
     if(j%4==0)Phys::landings[0]={right,2800.f,580.f,0,17};
    }
   }
   if(c==Reset){
    if(j==10){Audio::wind06(.91f,-.83f);M::send(Audio::Collapse,far,1);}
    if(j==29){
     for(auto& chan:R::channels)if(chan.sample&&chan.index>0)liveAtReset=true;
     M::send(Audio::Tear,right,1);publish();
     M::send(Audio::Burst,left,1);Phys::landings[0]={right,1800,460,3,6};
     Audio::reset();
    }
   }
   M::submit(cam,rain,count,0,0,.01f,{},false);
   int16_t pcm[2*n];double start=now();M::mixBlock(pcm);
   double cost=(now()-start)*1000;
   ms[times++]=cost;sum+=cost;if(cost>10)++misses;
   if(c==Reset&&j>=29){
    for(auto& chan:R::channels)if(chan.sample)clean=false;
    for(auto& arrival:R::impacts)if(arrival.loud.count)clean=false;
    if(M::cabinWind.goal.strength>0)clean=false;
   }
   for(int i=0;i<2*n;i++){
    double x=pcm[i];out.hash=(out.hash^uint16_t(pcm[i]))*16777619u;
    if(j>=10&&j<39)(i&1?out.r:out.l)+=x*x;
    if(j>=39)out.late+=x*x;
    out.power+=x*x;
   }
  }
  M::offline=false;
  out.l=__builtin_sqrt(out.l/(29*n));out.r=__builtin_sqrt(out.r/(29*n));
  out.power=__builtin_sqrt(out.power/(2*n*blocks));out.late=__builtin_sqrt(out.late/(2*n*(blocks-39)));
  out.panes=M::accepted[Audio::Tinkle];out.slams=R::slams;out.crashes=M::accepted[Audio::PlaneCrash];
  logline("ROUTE06 case=%d earlyL=%.2f earlyR=%.2f rms=%.2f late=%.2f panes=%d slams=%d crashes=%d hash=%08x",c,out.l,out.r,out.power,out.late,out.panes,out.slams,out.crashes,out.hash);
 }
 qsort(ms,times,sizeof(double),[](const void* a,const void* b){
  double d=*(const double*)a-*(const double*)b;return d<0?-1:d>0?1:0;
 });
 auto& l=result[Left];auto& r=result[Right];auto& farHit=result[Far];
 bool stereo=l.l>1.4*l.r&&r.r>1.4*r.l;
 bool distance=l.power>1.8*farHit.power&&farHit.power>2*result[Bed].power&&farHit.late>farHit.r;
 bool order=true;
 for(int c=NearFirst;c<=QueuedFar;c++){
  auto& duel=result[c];order&=duel.crashes>0&&duel.l>.8*l.l&&duel.l>1.4*duel.r;
 }
 auto& heavy=result[Loaded];
 bool priority=heavy.slams>0&&heavy.panes>0&&heavy.crashes>0&&heavy.power>result[Glass].power*1.5;
 bool visual=!result[Visual].panes&&result[Visual].hash==result[Bed].hash&&result[Glass].panes>0;
 bool reset=liveAtReset&&clean&&result[Reset].late<result[Bed].late*2+10;
 bool same=heavy.hash==result[Repeat].hash;
 double p99=ms[times*99/100];
 logline("ROUTE06 blocks=%d budgetMs=10 meanMs=%.4f p95Ms=%.4f p99Ms=%.4f worstMs=%.4f overruns=%d",times,sum/times,ms[times*95/100],p99,ms[times-1],misses);
 logline("ROUTE06 stereo=%d distance=%d order=%d priority=%d visual=%d reset=%d deterministic=%d playback=0",stereo,distance,order,priority,visual,reset,same);
 // A recorded flash and the initial failure can arrive together. Verify
 // one downrange tear and the correct ground response through the queue.
 bool crashRoute=true,landingRoute=true;
 int16_t block[2*n];
 for(int mat=1;mat<=4;mat*=2){
  M::clear();M::offline=true;
  Audio::airImpact(left,.91f,{84,-20,0});
  Audio::airImpact(left,.59f,{84,-20,0},mat);
  M::submit(cam,nullptr,0,0,0,.01f,{},false);M::mixBlock(block);
  bool moving=false;
  for(auto& chan:R::channels)if(chan.sample&&chan.motion.x>20)moving=true;
  crashRoute&=M::accepted[Audio::PlaneCrash]==1&&R::started[R::AirframeFold]==1&&moving&&
    (mat==1?R::started[R::Earth]&&!R::started[R::Slab]:
     mat==2?R::started[R::Slab]&&R::started[R::Grind]:
            !R::started[R::Earth]&&!R::started[R::Slab]&&!R::started[R::Grind]);
  M::offline=false;
 }
 constexpr R::Sound strikes[]={R::Slab,R::Thump,R::Slab,R::Slab,R::Strain,R::Glazing,R::Joists,R::Joists,R::Thump};
 for(int mat=0;mat<9;mat++){
  M::clear();M::offline=true;
  Phys::landings[0]={right,2200,830,mat,19};
  M::submit(cam,nullptr,0,0,0,.01f,{},false);M::mixBlock(block);
  landingRoute&=R::slams==1&&R::started[strikes[mat]]==1&&
                (strikes[mat]==R::Slab||(!R::started[R::Roll]&&!R::started[R::Slab]));
  M::offline=false;
 }
 logline("ROUTE06 aircraftSurfaces=%d landingMaterials=%d",crashRoute,landingRoute);
 M::clear();Phys::trackLandings=false;
 if(!crashRoute||!landingRoute)fail("impact materials");
 if(!stereo||!distance||!order||!priority||!visual||!reset||!same||p99>=10)fail("audio routing");
 logline("ROUTE06 PASS");
}
