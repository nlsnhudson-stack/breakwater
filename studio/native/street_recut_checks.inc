// Called from crushChecks() in the private slot. Only the staging poses
// are chosen here. Every piece comes from a recorded vehicle strike.
static int recutCheck(){
 check(isTest&&opt("--test"),"private recut slot");
 numEdits=0;replay=false;user.mode=0;clearWorld();visitStreet();consume();
 auto step=[](){tick();eventCount=0;};
 int errors=0,car=Actors::nRoad+6;
 auto& parked=Actors::states[car];auto& t=Coach::Street::plan(7);
 int type=Coach::streetType(t.kind);
 check(Actors::seeds[car].kind==t.kind,"coupe parking slot");
 parked.p=local({300,0,4});parked.dir={1,0,0};
 user.eye=local({296,1.69f,2});step();
 auto strike=[&](V q,float strength){
  return execute({simTick,-100-car,q,parked.dir,strength},true);
 };
 // The world digest tracks rigid motion. Include paint and individual
 // part geometry separately to catch lost or duplicated trim on reload.
 struct Sample {int bodies,parts,colour,bad;float mass,volume;U hash;};
 auto sample=[&](){
  Sample s{};
  auto feed=[&](U v){s.hash=Phys::mix(s.hash+v+731u);};
  auto real=[&](float v){U u;__builtin_memcpy(&u,&v,4);feed(u);};
  for(int i=0;i<Phys::bodies.n;i++){
   auto& b=Phys::bodies[i];if(!Phys::Patch::CarBits::tagged(b))continue;
   ++s.bodies;s.mass+=b.mass;feed(U(b.lane));real(b.mass);
   if(!Road::streetRubble(b)||b.mass<=0)++s.bad;
   for(int k=b.first;k>=0;k=Phys::parts[k].next){
    auto& p=Phys::parts[k];++s.parts;feed(p.paint);
    real(p.at.x);real(p.at.y);real(p.at.z);real(p.h.x);real(p.h.y);real(p.h.z);
    s.volume+=8*Phys::volume(p.h);
    s.colour+=(p.paint&0xffffffu)==t.colour;
    if((p.paint>>24)!=U(b.material)||(b.material!=4&&b.material!=5))++s.bad;
   }
  }
  return s;
 };
 strike({.08f,.56f,-t.w},1.8f);
 // Recut a rotating fragment in world space once it has left the door.
 for(int j=0;j<9;j++)step();
 auto before=sample();V at{};float widest=0;
 for(int i=0;i<Phys::bodies.n;i++){
  auto& b=Phys::bodies[i];if(!Phys::Patch::CarBits::tagged(b)||b.material!=4)continue;
  for(int k=b.first;k>=0;k=Phys::parts[k].next){
   auto& p=Phys::parts[k];float width=Phys::longest(p.h);
   if((p.paint&0xffffffu)==t.colour&&width>widest){widest=width;at=Phys::world(b,p);}
  }
 }
 int start=numEdits;
 int hits=widest>0?execute({simTick,0,at,{0,.4f,-1},.16f,.5f},true):0;
 auto after=sample();
 bool cut=hits&&numEdits==start+1&&edits[start].id==0&&before.bodies&&after.bodies>before.bodies&&
          after.parts>before.parts&&before.colour&&after.colour>before.colour&&!before.bad&&!after.bad&&before.mass>0&&
          ab(before.mass-after.mass)<.000002f&&ab(before.volume-after.volume)<.00001f;
 logline("CAR RECUT %s hits=%d bodies=%d/%d parts=%d/%d colour=%d/%d bad=%d mass=%.8f/%.8f volume=%.7f/%.7f",
  cut?"PASS":"FAIL",hits,before.bodies,after.bodies,before.parts,after.parts,before.colour,after.colour,
  after.bad,before.mass,after.mass,before.volume,after.volume);
 errors+=!cut;
 constexpr int hub=Coach::Street::Wheel;
 int source=Coach::Street::live(type).zone[hub].n;
 strike({t.front,t.radius,-t.track},3.35f);
 int wheel=-1,wheels=0,parts=0;
 for(int i=0;i<Phys::bodies.n;i++){
  auto& b=Phys::bodies[i];if(!b.vehicle||b.lane!=-1-hub)continue;
  wheel=i;++wheels;
  for(int k=b.first;k>=0;k=Phys::parts[k].next)++parts;
 }
 U missing=Actors::dents[car].missing;
 bool intact=wheels==1&&source>1&&parts==source&&(missing&(1u<<hub));
 logline("CAR RELEASE %s wheel=%d cells=%d/%d lost=%x",intact?"PASS":"FAIL",wheels,parts,source,missing);
 errors+=!intact;
 // Let the loose wheel land, then use another vehicle's real bumper
 // sweep. Approach from an open side, never override a rigid contact.
 for(int j=0;j<240;j++)step();
 bool pushed=false,slept=false;float kick=0;
 if(intact){
  streetSelectCar(3);
  auto& pickup=Coach::Street::plan(Road::spec(motorChoice).mesh);
  auto wheelAt=Phys::bodies[wheel];slept=wheelAt.asleep;
  for(int j=0;j<4&&!pushed;j++){
   user.yaw=(j-1)*1.57079633f;user.v=7.2f;
   V f=forward(user.yaw),motion=f*.12f,foot=wheelAt.p-f*(pickup.l-.02f);
   foot.y=.012f;user.eye=foot-motion+V{0,1.132f,0};
   int result=motorAdvance(foot,motion,1.f/60);
   if(result>0)user.eye+=motion;
   auto& b=Phys::bodies[wheel];kick=len(b.v-wheelAt.v);
   pushed=result>0&&b.sweptAt==Phys::frame+1&&!b.asleep&&kick>.5f;
  }
 }
 logline("CAR WHEEL PUSH %s asleep=%d kick=%.3f",pushed?"PASS":"FAIL",int(slept),kick);
 errors+=!pushed;
 for(int j=0;j<12;j++)step();
 int cuts=0,releases=0,sweeps=0;
 for(int i=0;i<numEdits;i++){
  cuts+=edits[i].id==-10;releases+=edits[i].id==-11;sweeps+=edits[i].id==-8;
 }
 auto recorded=sample();U hash=stateHash();int frame=simTick,count=numEdits;
 save();bool crc=Save06::verify("native-check.bin",false);
 replayStart(true,true);bool began=replay;
 for(int j=0;j<=frame+1&&replay;j++)step();
 auto restored=sample();
 bool ok=crc&&began&&!replay&&simTick==frame&&count==numEdits&&cuts>=2&&releases&&sweeps&&
    hash==stateHash()&&recorded.hash==restored.hash&&recorded.bodies==restored.bodies&&
    recorded.parts==restored.parts&&!restored.bad&&Actors::dents[car].missing==missing;
 logline("CAR RECUT RESTORE %s cuts=%d releases=%d sweeps=%d tick=%d/%d world=%08x/%08x cells=%08x/%08x",
    ok?"PASS":"FAIL",cuts,releases,sweeps,frame,simTick,hash,stateHash(),recorded.hash,restored.hash);
 return errors+!ok;
}
