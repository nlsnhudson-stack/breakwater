// Native fixed-step breakup checks. No authored damage on the eight
// ground runs. The station tests below isolate progression and recoil.
static void airSectionTrial(){
 namespace F=Flight;
 if(!isTest||streetMode)fail("Aircraft section tests require isolated London");
 int bad=0;
 auto check=[&](bool ok,const char* what){
  if(!ok)++bad;
  logline("SECTION %s %s",ok?"PASS":"FAIL",what);
 };
 auto step=[](int n){while(n-->0){tick();eventCount=0;}};
 auto& a=F::plane;
 for(int model=0;model<F::count;model++){
  diveStart(model,-1.46f,model?109.f:68.f,.10f);
  step(96);
  int loose=0,panels=0,owners[F::fragmentCount]={};
  auto& m=F::fleet[model];
  bool sound=F::validateAir(a);
  for(int j=0;j<m.n;j++)if(!F::cutOut(a,m.samples[j]))
   ++owners[F::fragment(a,m.samples[j])];
  float mass=0;
  for(int k=1;k<F::fragmentCount;k++){
   auto& b=a.piece[k];if(!b.away)continue;
   ++loose;mass+=b.mass;
   if(k>=6){
    if(!owners[k])sound=false;
    if(k<F::wingEnd)++panels;
   }
  }
  F::schedule(a);
  logline("SECTION model=%d parts=%d panels=%d bay=%d seats=%d draws=%d mass=%.5f",
          model,loose,panels,a.piece[F::aftBay].away,a.looseCount,F::nslices,mass);
  check(sound&&a.crashed&&loose==a.breaks&&panels>=2&&mass<F::dryMass[model]*.5f&&
        F::nslices==panels+a.snapped+int(a.piece[F::aftBay].away!=0),F::name(model));
  if(opt("--shots")&&model==3){
   auto cam=look(a.p+V{46,52,59},a.p+V{0,4,0});
   render(cam,false,0,0);targets();capture("sections.tga");SwapBuffers(dc);
   check(!glGetError(),"fragment and shadow draws");
  }
 }
 // Real wing samples at three successively inboard stations. The tip
 // may be lost without making the remainder of the wing disappear.
 diveStart(3,0,90,0);a.park=0;a.p.y=600;
 float prev=1;bool progressive=true;
 for(int j=0;j<3;j++){
  a.spar[2].station=F::span(3)*(.426f-.09f*j);F::divideWing(2);
  progressive&=a.spar[2].area<prev&&a.spar[2].moment<a.spar[2].area&&a.piece[6+2*j].away;
  prev=a.spar[2].area;
 }
 check(progressive&&a.spar[3].area==1&&!a.piece[2].away&&!a.crashed,"three independent panel losses, opposite spar retained");
 auto old=a.piece[6];int slot=12;
 bool low=!F::Sections::panel(6,old.lo+2,3);
 bool splitPanel=F::Sections::panel(6,old.lo+2,44);
 auto& root=a.piece[6];auto& tip=a.piece[slot];
 V difference=old.v*old.mass-root.v*root.mass-tip.v*tip.mass;
 V shift=tip.p-root.p-old.orient().rotate(tip.pivot-root.pivot);
 check(low&&splitPanel&&ab(root.mass+tip.mass-old.mass)<.0001f&&len(difference)<.001f&&
       len(shift)<.001f&&len(root.v-tip.v)>.3f,"secondary split conserves mass, position and linear momentum");
 auto& jet=F::Airline::live.jets[1];
 F::Airline::release(1);
 {
  F::Bind use(jet);
  jet.p={-710,280,-1500};jet.v={0,-55,-80};
  F::crash(jet.p,true,true);
 }
 step(6);
 auto& broken=jet.piece[6];V released=broken.p;
 check(broken.away&&jet.breaks>5,"scheduled aircraft uses the same fracture path");
 step(12);replayStart(false,false);step(6);
 check(replay&&F::Airline::released(1)&&len(broken.p-released)<.002f&&a.piece[12].away,"scheduled debris and player fragments survive flight tape");
 step(12);replayCommands();
 V saved=tip.p;save();numEdits=0;replay=false;clearWorld();
 replayStart(true,true);bool loaded=replay;step(18);replayCommands();
 check(loaded&&!replay&&tip.away&&len(tip.p-saved)<.002f&&broken.away,"both damaged airframes round-trip through disk save");
 logline("SECTION SUMMARY bad=%d tapeBytes=%d",bad,Tape::bytes);
 if(bad)fail("aircraft section checks");
}
