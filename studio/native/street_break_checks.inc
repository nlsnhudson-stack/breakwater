// Included inside BellQA. Drive the game's existing input sample, command
// journal and fixed tick directly, with no OS input or user save files.
static void streetBreakChecks(){
 check(isTest&&opt("--test"),"street input tests require test save slot");
 start();
 auto advance=[](int ticks){while(ticks--){tick();eventCount=0;}};
 auto fresh=[&](){
  numEdits=0;replay=false;clearWorld();visitStreet();
  consume();pad=prior=host06=hostPrior06={};pause=help=false;
  advance(1);
 };
 auto action=[&](V eye,V target,int tool,float r,bool entire=false){
  face(local(eye),local(target));pointCamera(getCamera(),false,true);
  int owner=focusOwner,row=aimSource,priorEdits=numEdits;
  logline("BELL INPUT press=%s owner=%d row=%d distance=%.3f material=%d",
   entire?"T":Toy::names[tool],owner,row,aimDist,row>=0?Phys::materialOf(row):-1);
  check(row>=streetFirst&&aimDist>.22f&&aimDist<3.8f,"street visible source ray");
  Toy::selected=tool;radius=r;consume();pressed[entire?'T':'X']=true;
  inputSample06(1.f/60);consume();advance(5);
  check(numEdits>priorEdits,"street input reached journal");
  return owner;
 };
 auto restore=[&](){
  U before=stateHash();int duration=simTick,commands=numEdits,parts=Phys::parts.n;
  save();check(Save06::verify("native-check.bin",false),"Bell Street test save CRC");
  replayStart(true,true);check(replay,"Bell Street save read");
  for(int i=0;i<=duration+1&&replay;i++)advance(1);
  logline("BELL RESTORE street=%d commands=%d tick=%d parts=%d before=%08x after=%08x",
   int(streetMode),commands,duration,parts,before,stateHash());
  check(!replay&&commands==numEdits&&duration==simTick&&before==stateHash()&&parts==Phys::parts.n,
    "Bell Street physical save replay");
 };
 fresh();
 // Audit the unbroken graph first, then cut the four legs of one stool
 // independently. The nearby stools must stay attached throughout.
 int itemCount=0,looseBeforeHit=0,stool=-1,other=-1;
 for(int row=streetFirst;row<(opt("--studio-local")?havenFirstRow:nbox);row++){
  int key=HighStreet::furnitureKey(row);if(!key)continue;
  const auto& b=boxes[row];
  check(!(b.flags&256),"furniture has no bearing role");
  if(key==row){
   ++itemCount;
   if(Phys::StreetBreak::freeFixture(b.group/100,key)){
    logline("BELL UNROOTED item=%d p=%.2f/%.2f/%.2f",key,b.p.x,b.p.y,b.p.z-streetOrigin.z);
    ++looseBeforeHit;
   }
  }
  if(b.group!=6300000||ab(b.s.y-.074f)>.001f)continue;
  if(len(b.p-local({-12.46f,.932f,-15.416f}))<.04f)stool=row;
  if(len(b.p-local({-10.46f,.932f,-15.416f}))<.04f)other=row;
 }
 logline("BELL FURNITURE count=%d unrooted=%d stool=%d witness=%d",itemCount,looseBeforeHit,stool,other);
 check(itemCount>50&&!looseBeforeHit&&stool>=streetFirst&&other>=streetFirst,"intact furniture connected to feet");
 int legs=0;
 for(int k=ownerStart[63000];k<ownerStart[63001];k++){
  int row=ownerRows[k];
  if(row==stool||HighStreet::furnitureKey(row)!=HighStreet::furnitureKey(stool))continue;
  V leg=boxes[row].p-streetOrigin;
  check(action(leg+V{leg.x<boxes[stool].p.x?-.52f:.52f,0,0},leg,0,1)==63000,"pub stool leg");
  ++legs;
  check(!removed[other]&&(legs==4||!removed[stool]),"supported seats stay up");
 }
 advance(10);
 bool looseSeat=false;
 for(int i=0;i<Phys::bodies.n;i++)if(!Phys::bodies[i].pinned){
  for(int k=Phys::bodies[i].first;k>=0;k=Phys::parts[k].next)looseSeat|=Phys::parts[k].src==stool;
 }
 logline("BELL CHAIR legs=%d free=%d neighbour=%d bearing_checks=%d",legs,int(looseSeat),int(!removed[other]),Phys::StreetBreak::owners[0].checks);
 check(legs==4&&looseSeat&&!removed[other]&&!Phys::StreetBreak::owners[0].checks,"only the severed chair drops");
 restore();fresh();
 // Inspect the fixture rows themselves as well as a real severed lamp.
 int groups=0,rows=0,blocked=0,shaft=-1;
 for(int id=63101;id<OWNER_MAX;id++){
  bool seen=false;
  for(int k=ownerStart[id];k<ownerStart[id+1];k++){
   int row=ownerRows[k];if(row<streetFirst||!(boxes[row].flags&1024))continue;
   seen=true;rows++;blocked+=Phys::Patch::immune(row);
   const auto& b=boxes[row];
   if(ab(b.s.y-4.072f)<.001f&&ab(b.s.x-.135f)<.001f&&ab(b.s.z-.135f)<.001f&&
     len(b.p-local({-20,3.3f,-4.65f}))<4.f)shaft=row;
  }
  groups+=int(seen);
 }
 logline("BELL FITTINGS owner_groups=%d rows=%d immune=%d",groups,rows,blocked);
 check(groups>20&&rows>200&&!blocked,"cuttable street fixture rows");
 check(shaft>=streetFirst,"street lamp shaft");
 V aim=boxes[shaft].p-streetOrigin;aim.y=1.97f;
 int light=action(aim+V{0,0,.54f},aim,1,.95f);
 int loose=0,fixed=0;
 for(int i=0;i<Phys::bodies.n;i++){
  const auto& body=Phys::bodies[i];if(body.owner!=light)continue;
  loose+=!body.pinned&&body.p.y>4;fixed+=body.pinned&&body.p.y<1.96f;
 }
 logline("BELL FITTINGS lamp=%d released_top=%d pinned_stump=%d released_components=%d",
  light,loose,fixed,Phys::StreetBreak::looseFixtures);
 check(light>63100&&loose&&fixed&&Phys::StreetBreak::looseFixtures,"lamp loses support after stem cut");
 // A trim nick must not drop any span. A second ordinary kit action on
 // a load-bearing corner must lose local spans and leave the rest standing.
 check(action({-6.28f,1.62f,-7.82f},{-6.28f,1.62f,-8.66f},0,1)==63000,"pub trim ray");
 advance(14);
 check(!Phys::StreetBreak::owners[0].waves,"surface chip preserved supported bays");
 check(action({-6.02f,1.68f,-6.42f},{-6.38f,1.31f,-8.66f},1,4.25f)==63000,"pub corner ray");
 advance(57);
 check(Phys::StreetBreak::report(63000),"player partial collapse");
 restore();
 // Travel preserves the physical world. The same journal must reproduce
 // that world when the saved camera is at a London destination too.
 spot(3);advance(8);restore();
 visitStreet();advance(386);
 check(Phys::sleeping>0&&Phys::StreetBreak::settles>0,"street settled rubble");
 restore();
 fresh();
 check(action({-6.28f,1.62f,-7.82f},{-6.28f,1.62f,-8.66f},1,4,true)==63000,"pub T ray");
 advance(22);
 const auto& result=Phys::StreetBreak::owners[0];
 logline("BELL INPUT T owner=%d waves=%d releases=%d highest=%d max=%.3f journal_id=%d",
  63000,result.waves,result.releases,result.highest,result.largest,edits[0].id);
 check(edits[0].id==63000&&result.waves&&result.highest>=2&&result.largest<2.13f,"T uses real bearing cut");
 restore();
 fresh();pressed['5']=true;inputSample06(1.f/60);consume();advance(75);
 check(streetMode&&numEdits>6&&user.mode==0,"Bell Street 5 control");
 for(int i=0;i<3;++i)check(Phys::StreetBreak::report(63000+i),"street input row");
 restore();
 logline("BELL INPUT PASS fixture trim pulse T disk replay travel 5");
}
