// --test --air-traffic, in the isolated London test world. No timed
// input or rendering. The impact fixtures use the live fleet tick.
namespace AircraftTrafficChecks {
namespace F=Live::Flight;
namespace M=Live::Marine;
static int run(){
 if(!isTest||streetMode)fail("air traffic checks require the isolated London map");
 int failed=0,passed=0,mode=F::startMode;
 auto check=[&](bool ok,const char* label){
  if(ok)++passed;else ++failed;
  logline("AIR_TRAFFIC %s %s",ok?"PASS":"FAIL",label);
 };
 auto& a=F::plane;
 auto fresh=[&](){
  replay=false;numEdits=0;clearWorld();user.mode=0;F::startMode=0;
  F::Bind use(a);F::startBody(1);a.pilot=0;a.v={0,0,-78};a.yaw=a.pitch=a.bank=0;
  M::sync(simTick);
 };
 fresh();
 // Use an actual nose sample, leaving a clear gap before integration.
 V nose={};
 auto& model=F::fleet[a.model];
 for(int i=0;i<model.n;i++){
  auto& s=model.samples[i];
  if(!s.part&&s.p.z-s.r<nose.z)nose=s.p-V{0,0,s.r};
 }
 for(int scenario=0;scenario<4;scenario++){
  if(scenario)fresh();
  int id=scenario==3?0:Actors::nRoad;
  auto& car=Actors::states[id];auto& damage=Actors::dents[id];
  car.p={215,241,365};car.dir={1,0,0};car.hidden=scenario==0;
  if(scenario==3){car.moving=true;car.speed=6;}
  float w=Actors::halfWidth(Actors::seeds[id].kind);
  a.p=car.p+V{0,.67f,w+.31f}-nose;
  if(scenario==1)a.p.y+=9;
  F::step(1.f/60);
  V v=londonVelocity(car);
  logline("AIR_TRAFFIC car=%d scenario=%d dents=%d speed=%.3f plane=%.3f impacts=%d",
          id,scenario,damage.count,len(v),a.v.z,a.impacts);
  if(scenario<2)check(!damage.count&&!a.impacts,scenario?"clear overflight":"hidden actor skipped");
  else check(damage.count&&car.parked&&car.moving&&v.z<-.1f&&a.impacts&&a.v.z> -77&&numEdits,
             scenario==3?"route car leaves its lane under impulse":"parked car damage journal, shunt and aircraft recoil");
 }
 fresh();
 {
  V foot={215,241,365};user.mode=2;user.eye=foot+V{0,1.132f,0};user.yaw=1.57079633f;user.v=0;
  float w=Actors::halfWidth(Road::spec(motorChoice).mesh);
  a.p=foot+V{0,.67f,w+.31f}-nose;
  F::step(1.f/60);
  check(wheelState.panel.count&&ab(wheelState.tyres.lateral)>.1f&&a.impacts,
        "occupied car takes panel damage and lateral impulse");
 }
 for(int scenario=0;scenario<3;scenario++){
  fresh();
  bool helm=scenario==1,offshore=scenario==2;
  int j=offshore?Thames::sailing:Thames::first+2;
  auto& b=M::fleet.boats[j];
  if(helm){M::board(j);b.m.speed=2;}
  bool setup=helm?(M::pilot()==j&&b.freeHull):(!M::active()&&!b.freeHull);
  if(offshore)setup=setup&&b.m.speed>0&&b.m.p.x>5900;
  // Locate a real exposed starboard plate above the quay. The helmed
  // run uses the same geometry with a non-zero tangential velocity.
  V target={};float best=-1e6f;
  M::Hull::each(b.damage,M::vessel(j),[&](const M::Hull::Piece& c){
   V q=c.p+V{0,0,c.h.z};
   if(q.y<8||c.h.x<.3f||c.h.y<.12f)return;
   float score=q.z-.02f*ab(q.x)-.08f*ab(q.y-12);
   if(score>best){target=q;best=score;}
  });
  a.p=M::at(b,target)+V{0,0,.38f}-nose;
  V incoming=a.v;
  F::step(1.f/60);
  logline("AIR_TRAFFIC helm=%d id=%d cut=%d sway=%.5f local=(%.2f %.2f %.2f) impacts=%d dv=%.3f",
          helm,j,b.damage.count,b.m.sway,target.x,target.y,target.z,a.impacts,len(a.v-incoming));
  check(setup&&best>-1e5f&&b.freeHull&&b.damage.count&&b.m.sway<0&&a.impacts&&len(a.v-incoming)>2&&
        (!helm||M::pilot()==j),helm?"moving helmed hull cut, recoil and control retained":
        offshore?"offshore service released with hull cut and recoil":"moored hull cut, release and recoil");
 }
 // Isolate a single loose component. Both endpoints miss the thin
 // target, so an endpoint-only test would leave this car untouched.
 fresh();
 {
  int id=Actors::nRoad;
  auto& car=Actors::states[id];car.p={215,241,365};car.dir={1,0,0};
  auto& piece=a.piece[4];piece.away=1;piece.mass=.25f;
  piece.p=car.p+V{0,.7f,-3};piece.v={0,0,-360};
  auto& set=F::TrafficImpact::samples;
  set.n=0;set.detached(piece,{},.18f,4,4);
  F::TrafficImpact::Pass pass={a,a.p,a.orient(),set.samples[0].box,true};
  V before=a.v;
  bool hit=pass.car(id);
  check(hit&&Actors::dents[id].count&&piece.v.z> -359&&len(a.v-before)<.001f,
        "swept loose piece hits between clear endpoints, no parent recoil");
 }
 numEdits=0;clearWorld();F::startMode=mode;
 logline("AIR_TRAFFIC passed=%d failed=%d",passed,failed);
 return failed;
}
}
