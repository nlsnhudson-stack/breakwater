// Isolated, repeatable coverage and damage checks. The oracle enumerates the
// original London rows independently of page bounds, sort order or history.
void visibilityCheck06(){
 using namespace Visibility06;
 if(!isTest||!opt("--test"))fail("visibility check requires isolated mode");
 bool shots=opt("--visibility-shots")!=nullptr;
 int checks=0,visitsMade=0,oldMiss=0,peak=0;
 auto check=[&](bool ok,const char* label){
  if(!ok){logline("VIS06 FAIL %s tick=%d",label,simTick);fail(label);}
  ++checks;
 };
 int* seen=make<int>(nbox);
 int* oracle=make<int>(4143488);int oracleN=0;
 for(int i=0;i<4143488;i++){
  const Box& b=boxes[i];
  if((!b.group&&(b.flags&255)==1)||Details::tapers[i])oracle[oracleN++]=i;
 }
 struct Sample {int fixed,far,roofs,ground,owner,dynamic,rooms;U fixedRows;};
 auto sample=[&](const char* label,Camera c,int ch,bool audit)->Sample{
  ++visitsMade;
  double start=now();collect(c,ch);double ms=1000*(now()-start);
  Sample result{};result.fixed=staticCount;result.dynamic=submitted-staticCount;
  peak=peak<staticCount?staticCount:peak;
  check(staticCount>0&&!overflowCount&&shadowEnd<=staticCount,"bounded submissions");
  int total=0;
  for(int k=0;k<taskN;k++){
   Task& task=tasks[k];int from=pages[task.key].start;
   for(int i=0;i<task.count;i++){
    U row=scratch[from+i];
    auto* run=Merge06::isMarker(row)?Merge06::runs+Merge06::markerRun(row):nullptr;
    const Draw& d=visible[task.start+i];
    for(int j=0;j<(run?run->count:1);j++){
     int r=run?Merge06::constituent(*run,renderRows,j):int(row);
     if(U(r)>=U(nbox)||removed[r]||seen[r]==visitsMade)fail("stale or duplicate static source");
     seen[r]=visitsMade;
     auto& b=boxes[r];V v=b.p-c.eye;
     if(dot(v,v)>1760.f*1760.f)++result.far;
     if(b.flags&512)++result.rooms;
     if(b.group/100==10749){++result.owner;result.fixedRows^=mixRow(U(r));}
     if(run){
      for(int axis=0;axis<3;axis++)if(ab((&d.p.x)[axis]-(&b.p.x)[axis])+.5f*(&b.s.x)[axis]>(&d.h.x)[axis]+.011f)
        fail("merged bounds omit source");
      if(d.rgb!=facadeInk(b)||d.mat!=b.flags)fail("merged material mismatch");
     }
     V e=d.p-(run?run->merged.p:b.p);
     if(dot(e,e)>.000001f)fail("submitted pose and source differ");
    }
   }
   total+=task.count;
  }
  check(total==staticCount,"compaction accounting");
  if(audit){
   int missing=0,beyond=0;
   for(int j=0;j<oracleN;j++){
    int r=oracle[j];if(removed[r]||Terrain::ignore(r))continue;
    V v=boxes[r].p-c.eye;
    float z=dot(v,c.dir);if(z<1)continue;
    if(ab(dot(v,c.right))>z*c.tanHalfY*c.aspect*.995f||ab(dot(v,c.up))>z*c.tanHalfY*.995f)continue;
    if(seen[r]!=visitsMade){if(!missing)logline("VIS06 skipped row=%d",r);++missing;}
    if(Details::tapers[r])++result.roofs;else ++result.ground;
    if(len(v)>1760.f+pages[pageOf(boxes[r].p)].radius*2.f)++beyond;
   }
   check(!missing,"all on-screen ground and original tapered roofs");
   oldMiss+=beyond;
  }
  logline("VIS06 %s eye=%d tick=%d pages=%d rows=%d shadow=%d far=%d roofs=%d ground=%d room=%d cedar=%d dynamic=%d predicted=%d ms=%.3f",
   label,ch,simTick,taskN,staticCount,shadowEnd,result.far,result.roofs,result.ground,result.rooms,result.owner,
   result.dynamic,view.prepareCount,ms);
  return result;
 };
 auto picture=[&](Camera c,const char* file){
  if(!shots)return;
  render(c,false,0,0);targets();capture(file);
  if(!SwapBuffers(dc)||glGetError())fail("visibility shot");
 };
 auto advance=[](int n){for(int t=0;t<n;t++){tick();eventCount=0;}};
 auto fresh=[](){replay=false;numEdits=0;clearWorld();};
 fresh();spot(3);advance(1);
 check(oracleN>65000&&skylineCount>=oracleN,"silhouette coverage");
 const V cedar={493,15,1334};
 const Camera distant=look({550,325,3750},cedar),close=look({507,22,1371},cedar);
 // Prove that selection never controls collision residency.
 int wall=-1;
 query({488,1.8f,1341},{1,2,3},[&](int r){if(boxes[r].group/100==10749)wall=r;});
 check(wall>=0,"Cedar House collision before first frame");
 auto original=sample("distant-intact",distant,0,true);
 check(original.owner>0&&original.far>0,"real facade beyond old horizon");
 picture(distant,"vis-intact.tga");
 Camera fly{};
 for(int k=0;k<16;k++){
  advance(3);float z=2310.f-k*5.5f;
  fly=look({145,338,z},{-28,58,z-1180});
  auto a=sample("fly",fly,0,true);
  check(a.far>100&&a.ground>0&&a.roofs>0&&!a.rooms,"aerial horizon and interior rejection");
 }
 check(len(view.travel)>25,"fast approach prediction");
 picture(fly,"vis-fly.tga");
 Camera turn=look(fly.eye,fly.eye+V{640,-180,875});
 auto rotated=sample("turn",turn,0,true);
 check(view.jumped&&rotated.far>0,"unpredicted turn in same frame");
 picture(turn,"vis-turn.tga");
 for(int k=0;k<8;k++){
  advance(2);
  Camera c=look({145,340.f+60*k,1500.f-34*k},{-70,6,420});sample("climb",c,0,true);
 }
 for(int k=0;k<8;k++){
  advance(2);
  Camera c=look({125,760.f-99*k,1210.f-89*k},{-61,4,377});sample("dive",c,0,true);
 }
 for(int k=0;k<6;k++){
  advance(3);Camera c=look({-267,1.84f,155.f+k*.44f},{-260,12,191});sample("street",c,0,true);
 }
 Camera inside=look({488.93f,5.53f,1339.619f},{483,4.9f,1338});
 check(sample("inside",inside,0,true).rooms>0,"full interior on return");
 for(int mode=0;mode<2;mode++)for(int k=0;k<6;k++){
  advance(3);float sign=mode?-1.f:1.f;
  V a={-1313,226,1420-k*5.f},b={1626,171,-937-sign*k*5.f};
  Camera c=look(a,a+V{115,-186,-960}),d=look(b,b+V{-215,-125,-1030*sign});
  c.aspect*=.5f;d.aspect*=.5f;
  sample(mode?"opposing":"parallel",c,0,true);
  U stamp=eyes[0].frame;
  sample(mode?"opposing":"parallel",d,1,true);
  check(stamp==eyes[0].frame&&len(eyes[0].eye-a)<.01f&&len(eyes[1].eye-b)<.01f,"independent split view histories");
 }
 bool solid=false;
 query(boxes[wall].p,{.02f,.02f,.02f},[&](int r){if(r==wall)solid=true;});
 check(solid&&!removed[wall],"collision retained during flyovers");
 fresh();spot(3);scenario(1);advance(154);
 check(Phys::towers&&Phys::pieces>0,"functional damaged block");
 auto damaged=sample("distant-damaged",distant,0,true);
 check(damaged.owner<original.owner&&damaged.dynamic>0,"distant facade and live pieces");
 picture(distant,"vis-damaged.tga");
 auto returned=sample("damaged-return",close,0,true);
 check(returned.dynamic>0,"debris on return");
 picture(close,"vis-return.tga");
 U state=stateHash();int length=simTick;
 Live::save();check(!strcmp(message,"Saved London damage and player"),"save");
 fresh();spot(3);replayStart(true,true);check(replay&&stopTick==length,"reopen saved world");
 advance(length);replayCommands();
 check(!replay&&state==stateHash(),"replay and restore physical damage");
 auto reloaded=sample("reload-distant",distant,0,true);
 auto nearAgain=sample("reload-return",close,0,true);
 check(reloaded.owner==damaged.owner&&reloaded.fixedRows==damaged.fixedRows&&
       nearAgain.fixedRows==returned.fixedRows&&nearAgain.owner==returned.owner,"same physical shell after reload");
 picture(close,"vis-reload.tga");
 check(oldMiss>0,"coverage beyond old page rejection");
 logline("VIS06 OK checks=%d views=%d peak_static=%d oracle=%d required_beyond_old_limit=%d missing=0 hash=%08x",
  checks,visitsMade,peak,oracleN,oldMiss,state);
 dealloc(oracle);dealloc(seen);
}
