// Fixed 60 Hz schedule tests using the live timetable and actual airframes.
// Keep photos separate from long-running simulation and benchmark traces.
void airlineCheck(){
 if(!isTest)fail("Airline checks require isolated mode");
 namespace A=Flight::Airline;
 int passed=0,failed=0;
 auto check=[&](bool ok,const char* label){
  logline("AIRLINE %s %s",ok?"PASS":"FAIL",label);
  if(ok)passed++;else failed++;
 };
 if(split)toggleSplit();
 numEdits=0;replay=false;clearWorld();user.eye={0,2,0};
 A::reset();
 auto& f=A::live;
 auto& p1=Flight::plane;auto& p2=Flight::second;
 constexpr float dt=1.f/60;
 auto wait=[&](int ticks){while(ticks--)A::advance(dt,p1,p2);};
 auto photo=[&](int i,V offset,const char* file){
  if(!opt("--shots"))return;
  auto& a=f.jets[i];
  render(look(a.p+a.orient().rotate(offset),a.p),false,0,0);
  targets();capture(file);SwapBuffers(dc);
 };
 check(A::valid(f)&&!p1.exists&&!p2.exists,"fresh services and vacant player aircraft");
 photo(0,{27,7,-37},"air-taxi.tga");
 photo(1,{-65,25,-48},"air-london.tga");
 photo(3,{37,4,32},"air-liftoff.tga");
 float minPair=1.e6f,maxStep=0,minAltitude=1.e6f,groundError=0;
 int low=0,cruise=0,seen=0;
 // Run far enough for every flight to make at least one complete circuit.
 for(int k=0;k<60*472;k++){
  V old[A::n];for(int i=0;i<A::n;i++)old[i]=f.jets[i].p;
  wait(1);
  if(k==892)photo(2,{21,4,-17},"air-final.tga");
  for(int i=0;i<A::n;i++){
   auto& a=f.jets[i];auto& spec=Flight::fleet[a.model].spec;
   maxStep=mx(maxStep,len(a.p-old[i]));
   minAltitude=mn(minAltitude,a.p.y);
   if(a.grounded&&a.gear>.99f&&ab(a.pitch)<.001f){
    low|=1<<i;
    if(!(k%127)){
     float bed=Flight::runway({a.p.x,.32f,a.p.z},3.5f);
     if(bed>-.61f)groundError=mx(groundError,ab(a.p.y-spec.height-bed));
    }
   }
   if(!a.grounded&&a.p.y>300&&a.gear<.01f&&ab(a.bank)>.075f)cruise|=1<<i;
   if(ab(a.p.x)<500&&ab(a.p.z)<850)seen|=1<<i;
   for(int j=0;j<i;j++)minPair=mn(minPair,len(a.p-f.jets[j].p));
  }
 }
 logline("AIRLINE normal ticks=%d closest=%.3fm maxStep=%.4fm minHeight=%.3fm groundError=%.4fm",f.ticks,minPair,maxStep,minAltitude,groundError);
 for(int i=0;i<A::n;i++){
  auto& r=f.route[i];
  logline("AIRLINE service=%d model=%d laps=%d departed=%d landed=%d holds=%d missed=%d",i,f.jets[i].model,r.cycles,r.departures,r.landings,r.waits,r.missed);
  check(r.cycles>=1&&r.departures>=1&&r.landings>=1&&!r.missed&&!r.released,Flight::name(f.jets[i].model));
 }
 check(A::valid(f)&&maxStep<3.3f&&minAltitude>0&&minPair>60,"continuous service positions, no overlapping aircraft");
 check(seen==15&&cruise==15,"all four aircraft fly over London and bank with wheels stowed");
 check(low==15&&groundError<.3f,"wheel height follows the runway and taxiway");
 check(f.route[0].waits>0,"landing traffic holds the first departure short");
 A::reset();
 // A blocked strip remains protected until cleared. Fleet traffic cannot
 // be moved out of the way by spawning a player on the threshold.
 Flight::Apron::blocked=true;
 wait(60*27);
 check(f.route[0].hold&&f.route[0].phase<377&&len(f.jets[0].v)<.01f,"runway closed holds entry with wheels stopped");
 check(f.route[2].missed==1&&f.route[2].duration&&f.jets[2].p.y>170&&!f.jets[2].grounded,"damaged runway initiates a climbing go-around");
 photo(2,{18,6,24},"air-divert.tga");
 V held=f.jets[0].p;
 wait(60*4);
 check(len(f.jets[0].p-held)<.01f,"held position remains stable");
 Flight::Apron::blocked=false;
 wait(60*27);
 check(f.route[2].duration==0&&f.route[2].phase>47&&f.jets[2].p.y>310,"missed approach rejoins the departure track");
 // The threshold is only 72 m across from the hold. Test liftoff itself
 // after the turn and acceleration, not displacement during the turn.
 wait(60*25);
 logline("AIRLINE reopened phase=%.3f height=%.3f moved=%.3f departed=%d",f.route[0].phase,f.jets[0].p.y,len(f.jets[0].p-held),f.route[0].departures);
 check(!f.route[0].hold&&f.route[0].departures==1&&!f.jets[0].grounded&&f.jets[0].p.y>25&&len(f.jets[0].p-held)>650,"queued aircraft takes off after runway reopens");
 A::reset();
 p2={};p2.exists=1;p2.p={-440,3,3990};p2.model=1;
 wait(2);check(f.route[2].missed==1,"second player's runway occupancy triggers a go-around");
 p2={};A::reset();
 p1={};p1.exists=1;p1.p={-440,3,3990};p1.model=1;
 wait(2);check(f.route[2].missed==1,"first player's runway occupancy triggers a go-around");
 p1={};
 A::saved=f;wait(196);
 V expected=f.jets[2].p;f=A::saved;wait(196);
 check(len(expected-f.jets[2].p)<.0001f,"restored diversion follows the same track");
 auto& a=f.jets[1];V old=a.p,velocity=a.v;
 A::release(1);wait(30);
 check(A::released(1)&&len(a.p-old)<.0001f&&len(a.v-velocity)<.0001f,"flight solver inherits exact pose and velocity after damage");
 A::saved=f;A::saved.route[0].phase=-1;
 check(!A::valid(A::saved),"invalid schedule rejected");
 A::reset();A::saved=f;
 logline("AIRLINE CHECKS passed=%d failed=%d",passed,failed);
 if(failed)fail("airline checks");
}
