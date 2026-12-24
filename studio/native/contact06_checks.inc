// Hidden regression. Use the ordinary city, edit journal, fixed ticks and
// original estate rows. Save/restore only in the isolated test directory.
int checkWing06(){
 if(!isTest)fail("wing checks require isolated mode");
 namespace F=Flight;
 int pass=0,failures=0,old=F::startMode;F::startMode=0;
 bool photos=opt("--shots");
 auto check=[&](bool ok,const char* what){
  logline("WING %s %s",ok?"PASS":"FAIL",what);
  if(ok)++pass;else ++failures;
 };
 auto reset=[](){
  if(split)toggleSplit();replay=false;numEdits=0;clearWorld();Menu::open(Menu::NONE);consume();
 };
 auto step=[&](){
  tick();if(photos)Render::GPU::impacts(events,eventCount,drawTime());eventCount=0;
 };
 auto photo=[&](Camera c,const char* name){
  if(!photos)return;
  render(c,false,0,0);targets();capture(name);SwapBuffers(dc);
 };
 auto& a=F::plane;
 // Isolate particular real materials without altering the map or inventing
 // geometry. Sweep the same outboard station through the face of each row.
 struct Result {float lost,work,load,yaw;int changes;};
 auto sample=[&](int part,int flags,V centre,float speed,V direction,float offset){
  reset();F::launch(0,2);
  int row=-1;
  query(centre,{.04f,.04f,.04f},[&](int i){
   if(boxes[i].flags==U(flags)&&boxes[i].group/100==10749)row=i;
  });
  if(row<0){logline("WING missing fixture mat=%d",flags);return Result{};}
  const auto& b=boxes[row];
  float side=part==2?-1.f:1.f;
  V local={14.1f,.13f,5.23f},n={0,0,1};local.x*=side;
  if(offset>0)n={-1,0,0};
  V p=centre+n*((offset>0?b.s.x:b.s.z)*.5f+.312f);
  V v=direction*speed;
  a.age=8;a.p=p-local;a.v=v;
  F::Sweep s={p,v/60.f,{},{},local,.3f};F::Contact hit={};
  F::testBox(hit,s,row,b.p,b.s*.5f,Phys::flat,{},b.flags,b.group);
  if(!hit.found)return Result{};
  V next=a.p+v/60.f;
  bool paid=F::wingTrack(hit,part,next);
  auto result=Result{paid?Phys::lastDamage.lostVolume:0,a.wings[part-2].work,
                     a.spar[part].strain,side*a.yawRate,numEdits};
  if(paid&&!offset){
   bool repeat=F::wingTrack(hit,part,next);
   check(!repeat&&a.wings[part-2].work==result.work,"already removed material does not tax the wing twice");
  }
  return result;
 };
 auto glass=sample(3,5,{478.9f,16.17f,1338.03f},106,{0,0,-1},0);
 auto brick=sample(3,3,{478.9f,17.48f,1338.03f},106,{0,0,-1},0);
 auto post=sample(2,256,{476.67f,16.23f,1337.93f},106,{0,0,-1},0);
 auto slow=sample(2,256,{476.67f,16.23f,1337.93f},4,{0,0,-1},0);
 auto slide=sample(3,3,{476.6f,16.23f,1336.1f},106,norm(V{.048f,0,-1}),1);
 logline("WING materials glass=%.5f brick=%.5f post=%.5f slow=%.5f slide=%.5f losses=%.5f,%.5f,%.5f,%.5f",
  glass.load,brick.load,post.load,slow.load,slide.load,glass.lost,brick.lost,post.lost,slide.lost);
 check(glass.lost>0&&brick.lost>0&&post.lost>0&&post.load>brick.load&&brick.load>glass.load&&glass.load>0,
  "glass, brick and concrete member lose volume under different loads");
 check(slow.load>0&&slow.load<post.load&&!slow.changes&&slow.yaw>0&&post.yaw>0&&brick.yaw>0,
  "low speed braces before perforation and off-axis impulses yaw towards either loaded wing");
 check(slide.lost>0&&slide.work>0&&slide.yaw>0,"parallel graze cuts the real brick face");
 reset();F::estateTest(2);a.p.x=457.68f;user.eye=a.p;
 for(int i=0;i<64;i++)step();
 check(!a.crashed&&!a.spar[2].strikes&&!a.spar[3].strikes&&!a.breaks&&!numEdits,
  "near miss beside estate leaves both surfaces intact");
 auto estate=[&](int seat,bool traffic){
  reset();
  if(traffic)F::Airline::release(0);
  else if(seat){toggleSplit();F::launch(0,1);F::launch(1,2);a.p={100,230,1700};user.eye=a.p;}
  else F::estateTest(2);
  auto& jet=traffic?F::Airline::live.jets[0]:seat?F::second:a;
  int wing=seat?2:3;auto& spar=jet.spar[wing];auto& flex=jet.wings[wing-2];
  int side=seat?-1:1;
  jet.p={464,17,seat?1255.f:1416.f};jet.yaw=seat?3.14159265f:0;
  jet.pitch=jet.bank=0;jet.v={0,0,-107.f*side};
  jet.grounded=jet.gearDown=jet.braking=jet.assist=0;jet.gear=0;jet.throttle=.72f;
  if(!traffic)(seat?guest:user).eye=jet.p;
  int first=0,separation=0,carved=0,panel=0;
  float yaw=0,bend=0;
  for(int i=0;i<66;i++){
   step();
   yaw=mx(yaw,jet.yawRate*side);
   if(flex.patches&&!first)first=simTick;
   if(!panel)for(int j=wing+4;j<F::fragmentCount;j+=2)if(jet.piece[j].away){panel=j;separation=simTick;break;}
   if(!panel)bend=mx(bend,len(flex.bend));
   if(!traffic&&!seat&&photos&&simTick>=42&&simTick<=61){
    char path[80];sprintf(path,"wing-%03d.tga",simTick);
    photo(look({466,22,1345},{477,17,1336}),path);
   }
  }
  for(int j=0;j<numEdits;j++)if(edits[j].mode==4)++carved;
  auto& bit=jet.piece[panel];
  logline("WING ESTATE member=%d side=%d first=%d split=%d panel=%d patches=%d edits=%d span=%.4f area=%.4f yaw=%.5f bend=%.4f work=%.5f travel=%.3f p=(%.3f %.3f %.3f) panel_p=(%.3f %.3f %.3f) speed=%.3f",
   traffic?2:seat,wing,first,separation,panel,flex.patches,carved,spar.reach,spar.area,yaw,bend,flex.work,flex.travel,
   jet.p.x,jet.p.y,jet.p.z,bit.p.x,bit.p.y,bit.p.z,len(bit.v));
  check(first&&flex.patches>=2&&carved>=flex.patches&&flex.work>0&&flex.travel>.4f&&bend>.04f&&yaw>.001f,
   "successive measured edits bend a snagged wing and deflect the heading");
  check(first<separation&&panel&&bit.away&&bit.mass>0&&bit.lo>0&&bit.hi>bit.lo&&spar.area>0&&spar.area<1&&
        jet.spar[5-wing].area==1&&!jet.crashed,
   "outboard section shears after loading and remains a separate physical panel");
  if(seat)check(split&&F::has(a,0)&&F::has(jet,1)&&!a.breaks&&!a.impacts&&jet.p.z>1338,
   "port-side approach leaves the other player unaffected");
  if(traffic)check(F::Airline::released(0)&&F::Airline::live.route[1].phase>119&&!a.exists,
   "released service uses the same spar and surface solver while other flights continue");
  if(!panel)return;
  int probes=0;V point={};
  {
   F::Bind use(jet);
   auto& m=F::fleet[jet.model];
   for(int j=0;j<m.n;j++)if(F::fragment(jet,m.samples[j])==panel){point=F::probeWorld(m.samples[j]);++probes;}
  }
  check(probes&&F::wreckOverlap(point,{.025f,.025f,.025f}),"detached mesh has matching independent collision samples");
  if(traffic||seat)return;
  V position=bit.p,velocity=bit.v;float work=flex.work;U digest=stateHash();
  photo(look({481.8f,16.15f,1334},bit.p),"wing-panel.tga");
  photo(look({466,18,1336},{477,17,1336}),"wing-gouge.tga");
  save();int ticks=simTick;
  replayStart(false,false);bool started=replay,seen=false;
  for(int i=0;i<ticks;i++){step();if(simTick==separation&&bit.away)seen=true;}
  replayCommands();
  check(started&&seen&&!replay&&digest==stateHash()&&flex.work==work&&len(bit.p-position)<.001f,
   "live replay retains the moment of separation and all surface edits");
  reset();replayStart(true,true);started=replay;
  for(int i=0;i<ticks;i++)step();
  replayCommands();
  check(started&&!replay&&bit.away&&digest==stateHash()&&flex.work==work&&len(bit.p-position)+len(bit.v-velocity)<.001f,
   "disk replay restores cut facade, detached panel and momentum");
  for(int i=0;i<110;i++)step();
  photo(look({468,19,1334},{477,17,1335}),"wing-embedded.tga");
  logline("WING lodged speed=%.4f drift=%.4f local=%.4f %.4f %.4f",len(bit.v),len(bit.p-position),bit.p.x,bit.p.y,bit.p.z);
  check(bit.away&&len(bit.p-position)<1.3f&&len(bit.v)<2.f,
   "wall braces the actual detached panel after replay");
  // A centre cut can leave a far tip resting on a sill, especially after
  // the flexed section has rolled in the opening. Check the *same* pads,
  // transformed members and tolerances that the loose-body solver uses.
  // A row edit count alone says nothing about the remaining bearings.
  F::LooseAir::Shape shape;
  F::LooseAir::build(shape,bit,panel,0);
  auto contacts=[&](const char* phase){
   F::LooseAir::Ground ground;
   ground.gather(shape,bit.orient(),bit.p,-1,true);
   int fixed=0,moving=0,chip=0,wall=0,id=-1;float deepest=-1,arm=0;
   for(int j=0;j<ground.n;j++){
    const auto& pad=ground.pad[j];
    if(pad.depth<-.014f)continue;
    if(dot(pad.velocity,pad.velocity)>.0025f){++moving;continue;}
    if(pad.rigid<0||Phys::bodies[pad.rigid].pinned)++wall;
    else if(Phys::bodies[pad.rigid].chip)++chip;
    if(pad.depth>deepest){
     arm=len(pad.centre-pad.n*pad.r-bit.p);
     deepest=pad.depth;id=pad.rigid;
    }
    ++fixed;
   }
   logline("WING socket %s fixed=%d moving=%d depth=%.4f arm=%.3f radius=%.3f wall=%d chip=%d rigid=%d mass=%.4f",phase,
    fixed,moving,deepest,arm,shape.radius,wall,chip,id,id>=0?Phys::bodies[id].mass:0);
   return fixed;
  };
  float high=bit.p.y;
  int lodged=contacts("lodged");
  int released=execute({simTick,0,bit.p,{0,-8,0},5.35f,.78f,0},true);
  int remaining=contacts("centre");
  check(lodged&&released&&remaining==0,"rotated detached panel has no stationary bearings after the socket is cut");
  // Distinguish free fall from subsequent catches on a lip or fresh rubble.
  // The change in momentum above free flight is the net contact impulse
  // over this tick. Airframe mass in tonnes gives mean force in kN.
  int falling=0,firstLoad=-1;float drop=0,peak=0,up=0;
  for(int i=0;i<65;i++){
   V free=bit.v;free.y-=9.81f/60;
   free=free/(1+len(free)*(.0032f/60));
   step();
   V load=(bit.v-free)*(bit.mass*60);
   if(bit.away==1&&len(load)<.001f&&bit.v.y<0)++falling;
   if(len(load)>.01f&&firstLoad<0){firstLoad=i;contacts("recontact");}
   drop=mx(drop,high-bit.p.y);peak=mx(peak,len(load));up=mx(up,load.y);
   if(i==9||i==19||i==39)contacts(i==9?"10":i==19?"20":"40");
  }
  contacts("settling");
  logline("WING dislodged edits=%d speed=%.3f drop=%.3f max_drop=%.3f free_ticks=%d recontact=%d peak_kN=%.3f upward_kN=%.3f",
   released,len(bit.v),high-bit.p.y,drop,falling,firstLoad,peak,up);
  check(falling>0,"released wing follows gravity and drag before a new contact");
  check(released&&bit.away&&high-bit.p.y>.55f,
   "removing support frees the embedded panel to fall under gravity");
  int nudges=0;bool unique=true;
  for(int i=0;i<numEdits;i++)if(edits[i].id==-3&&edits[i].mode==1){
   ++nudges;int sameTick=1;
   for(int j=i-1;j>=0&&edits[i].tick-edits[j].tick<30;j--)if(edits[j].id==-3&&edits[j].mode==1){
    if(edits[i].energy==edits[j].energy)unique=false;
    if(edits[i].tick==edits[j].tick)++sameTick;
   }
   if(sameTick>4)unique=false;
  }
  logline("WING rubble impulses=%d unique=%d",nudges,unique);
  check(unique&&nudges<=192,"rubble impulses stay inside the replay budget without duplicate contacts");
  save();ticks=simTick;digest=stateHash();position=bit.p;velocity=bit.v;
  reset();replayStart(true,true);started=replay;
  for(int i=0;i<ticks;i++)step();
  replayCommands();
  check(started&&!replay&&bit.away&&digest==stateHash()&&len(bit.p-position)+len(bit.v-velocity)<.001f,
   "disk replay restores rubble impulses and the released panel");
  // Restore an early snapshot too, before the wing has come to rest.
  reset();F::estateTest(2);a.p.x=464;user.eye=a.p;
  for(int i=0;i<separation;i++)step();
  V initial=bit.p;velocity=bit.v;save();
  // Embedding can reverse the direction of the initial impulse. Measure
  // travel along the path, and compare velocity and position every tick.
  constexpr int interval=24;
  V positions[interval],velocities[interval];
  for(int i=0;i<interval;i++){step();positions[i]=bit.p;velocities[i]=bit.v;}
  reset();replayStart(true,true);started=replay;
  for(int i=0;i<separation;i++)step();
  replayCommands();
  bool moving=started&&!replay&&bit.away&&len(bit.v)>2&&len(bit.v-velocity)+len(bit.p-initial)<.001f;
  float distance=0,error=0;
  for(int i=0;i<interval;i++){
   V previous=bit.p;step();distance+=len(bit.p-previous);
   error=mx(error,len(bit.p-positions[i])+len(bit.v-velocities[i]));
  }
  logline("WING mid-motion speed=%.3f continued=%.4f delta=%.6f",len(velocity),distance,error);
  check(moving&&bit.away&&distance>.35f&&error<.005f,
   "mid-motion save continues panel trajectory identically through embedding");
 };
 estate(0,false);estate(1,false);estate(0,true);
 reset();F::startMode=old;
 logline("WING CHECKS passed=%d failed=%d",pass,failures);
 return failures;
}
