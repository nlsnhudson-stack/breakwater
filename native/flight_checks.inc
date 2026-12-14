// Integration tests use the same fixed ticks, player state, indexed contacts,
// command journal, airport and park geometry as the interactive game.
int checkFlight(){
 if(!isTest)fail("Flight tests require isolated mode");
 int passed=0,failed=0,oldMode=Flight::startMode;
 auto fresh=[](){numEdits=0;replay=false;clearWorld();triggerCost=0;};
 auto advance=[](int ticks){for(int i=0;i<ticks;i++){tick();eventCount=0;}};
 auto check=[&](bool ok,const char* label){
  logline("FLIGHT %s %s",ok?"PASS":"FAIL",label);
  if(ok)++passed;else ++failed;
 };
 auto& a=Flight::plane;
 auto state=[&](const char* label){
  logline("FLIGHT %s model=%d tick=%d p=(%.3f %.3f %.3f) speed=%.3f pitch=%.3f gear=%.3f grounded=%d crash=%d skid=%.3f impacts=%d edits=%d soil=%d surfaces=%d hash=%08x",
   label,a.model,simTick,a.p.x,a.p.y,a.p.z,len(a.v),a.pitch,a.gear,a.grounded,a.crashed,a.skidDistance,a.impacts,numEdits,Terrain::strikes,Terrain::layers.n,stateHash());
 };
 fresh();
 for(int i=0;i<Flight::count;i++){
  Flight::startMode=1;Flight::spawn(i);
  auto&m=Flight::fleet[i];advance(4);
  V origin=a.p;
  bool here=a.grounded&&ab(origin.x+495)<.2f&&ab(origin.z-3990)<.2f;
  a.cockpit=1;Camera camera=getCamera();a.cockpit=0;
  bool pilot=ab(len(camera.dir)-1)<.001f&&camera.dir.x>.99f&&camera.eye.x>origin.x;
  a.thrust=1;a.pitchStick=1;
  for(int j=0;j<790&&a.grounded&&!a.crashed;j++)advance(1);
  a.thrust=a.pitchStick=0;advance(24);
  state("departure");
  check(here&&pilot&&m.vao&&m.spec.samples>=30&&m.spec.indices>=60000&&Flight::active()&&
   !a.grounded&&!a.crashed&&a.p.x>origin.x+10&&a.p.y>origin.y+.3f&&!Terrain::strikes,Flight::name(i));
  fresh();
 }
 Flight::startMode=3;Flight::spawn(1);advance(1200);
 state("auto land");
 check(!a.crashed&&a.grounded&&a.gear>.99f&&len(a.v)<.05f&&ab(a.p.z-3990)<1&&ab(a.p.x)<555&&!Terrain::strikes&&!numEdits,"Gatwick automatic landing and stop on pavement");
 fresh();Flight::parkTest(0);advance(27);
 state("park near miss");
 check(!a.grounded&&!a.crashed&&!numEdits&&!Terrain::strikes&&a.p.z< -1450,"airborne pass leaves the grass intact");
 fresh();Flight::parkTest(1);advance(250);
 state("park scrape");
 check(a.crashed&&a.grounded&&a.skidDistance>17&&Terrain::strikes>8&&Terrain::layers.n>=2,"sustained contact across two source grass tiles");
 float highest=-1000,lowest=1000,disagreement=0;int graded=0;
 for(int i=0;i<=56;i++){
  V p={-605.875f,1,-1440.125f-.25f*i};
  float y=Flight::bed(p,4),distance=4;V normal;
  bool hit=Terrain::ray(p,{0,-1,0},distance,normal);
  highest=mx(highest,y);lowest=mn(lowest,y);disagreement=mx(disagreement,ab(p.y-distance-y));
  if(hit&&y<-.1f&&Terrain::overlap({p.x,y-.02f,p.z},{.003f,.005f,.003f})&&!Terrain::overlap({p.x,y+.02f,p.z},{.003f,.005f,.003f}))++graded;
 }
 logline("FLIGHT SCRAPE samples=%d/57 min=%.4f max=%.4f ray_delta=%.6f",graded,lowest,highest,disagreement);
 check(graded==57&&disagreement<.002f,"continuous furrow across seam, ray, floor and overlap agree");
 float edgeError=0;
 for(int i=0;i<=56;i++){
  V p={-606,1,-1440-.25f*i};
  float y=Flight::bed(p,4),distance=4;V normal;
  if(!Terrain::ray(p,{0,-1,0},distance,normal))edgeError=4;
  edgeError=mx(edgeError,ab(p.y-distance-y));
 }
 logline("FLIGHT SCRAPE boundary ray_delta=%.6f",edgeError);
 check(edgeError<.002f,"rays on exact cell edges agree with half-open surface queries");
 U digest=stateHash();V stop=a.p;
 replayStart(false,false);bool began=replay;
 advance(250);replayCommands();
 check(began&&!replay&&stateHash()==digest&&len(a.p-stop)<.002f&&a.crashed,"damage replay restores the channel and wreck");
 fresh();Flight::parkTest(2);advance(200);
 state("park hard contact");
 V ground={a.p.x,2,a.p.z};float y=Flight::bed(ground,4);
 logline("FLIGHT CRATER ground_y=%.4f hull_low=%.4f detached=%d speed=%.3f",y,a.p.y-Flight::fleet[a.model].spec.radius,a.piece[2].away,len(a.v));
 check(a.crashed&&a.grounded&&!a.skid&&len(a.v)<.02f&&y<-.16f&&a.p.y-Flight::fleet[a.model].spec.radius<-.12f&&a.piece[2].away,"hard park landing deforms grass and embeds wreckage");
 stop=a.p;digest=stateHash();save();fresh();replayStart(true,true);
 began=replay;advance(200);replayCommands();
 check(began&&!replay&&Flight::active()&&a.crashed&&len(a.p-stop)<.002f&&ab(Flight::bed(ground,4)-y)<.002f&&stateHash()==digest,"saved ground contacts and wreck restore");
 Flight::leave();spot(2);advance(10);spot(9);
 check(!Flight::active()&&a.exists&&Flight::wreckOverlap(stop,{.26f,.4f,.26f})&&ab(Flight::bed(ground,4)-y)<.002f,"wreck collision and indentation after travel and return");
 fresh();Flight::startMode=0;Flight::spawn(1);
 a.p={488,17,1377};a.v={0,0,-84};user.eye=a.p;
 advance(30);state("estate collision");
 check(a.crashed&&a.impacts>0&&numEdits>0&&toolHits>0,"swept airframe strikes estate facade and displaces material");
 #include "flight_impact_checks.inc"
 fresh();spot(2);
 auto& jet=Flight::Airline::live.jets[0];V taxi=jet.p;
 advance(80);
 V target=jet.p;V n;float reach=11;
 bool found=Flight::airportRay(target+V{0,10,0},{0,-1,0},reach,n);
 check(len(taxi-jet.p)>2&&found&&Flight::wreckOverlap(target,{.12f,.12f,.12f}),"Gatwick scheduled jet motion and click and player contacts");
 execute({simTick,0,target,{0,-1,0},3},true);
 int missing=jet.tears;
 check(missing&&Flight::Airline::released(0)&&jet.crashed&&numEdits>0,"scheduled service damaged and disabled");
 save();fresh();replayStart(true,true);began=replay;
 advance(80);replayCommands();
 check(began&&!replay&&jet.tears==missing&&jet.crashed&&Flight::Airline::released(0),"scheduled service damage saved and restored");
 fresh();Flight::startMode=1;Flight::spawn(0);
 Flight::Airline::seek(0,377.f);Flight::Airline::seek(1,218.f);
 auto& other=Flight::Airline::live.jets[1];
 V inbound=other.p;advance(105);
 check(Flight::Airline::live.route[0].hold&&Flight::Airline::live.route[1].missed&&len(inbound-other.p)>10,"occupied runway holds departures and diverts arrivals");
 fresh();Flight::startMode=oldMode;
 logline("FLIGHT CHECKS passed=%d failed=%d",passed,failed);
 return failed;
}

