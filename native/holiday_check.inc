// Hidden, fixed-tick gameplay checks. Photography is opt-in and never part
// of a frame-time benchmark. Run only against the isolated native test save.
void checkElves();
void holidayCheck(){
 if(!isTest)fail("Holiday checks require isolated mode");
 const bool photos=opt("--shots");
 int failed=0,passed=0,originalTool=Toy::selected;
 auto check=[&](bool ok,const char* label){
  logline("HOLIDAY %s %s",ok?"PASS":"FAIL",label);
  if(ok)++passed;else ++failed;
 };
 auto reset=[](){
  if(split)toggleSplit();
  numEdits=0;replay=false;clearWorld();Menu::open(Menu::NONE);consume();
 };
 auto step=[](int ticks){
  while(ticks--){
   tick();
   if(eventCount)Render::GPU::impacts(events,eventCount,drawTime());
   eventCount=0;
  }
 };
 auto shot=[&](const char* name,Camera camera){
  if(!photos)return;
  render(camera,false,0,0);targets();capture(name);SwapBuffers(dc);
 };
 auto& s=Sleigh::live;
 auto& a=Flight::plane;
 reset();
 const V origin=s.p;
 shot("santa.tga",Sleigh::chase(true));
 shot("sleigh.tga",Sleigh::chase(false));
 float low=s.p.y,high=s.p.y,fastest=0;
 int rising=0,falling=0;
 // Advance the route in isolation so the duration of the full circuit
 // doesn't force 4.5 minutes of unrelated civilian and vehicle updates.
 for(int i=0;i<16120;i++){
  Sleigh::step(1.f/60.f);
  low=mn(low,s.p.y);high=mx(high,s.p.y);fastest=mx(fastest,len(s.v));
  if(s.v.y>.3f)++rising;
  if(s.v.y<-.3f)++falling;
 }
 logline("HOLIDAY circuit tick=%d rise=%d fall=%d low=%.3f high=%.3f speed=%.3f closure=%.5f",s.age,rising,falling,low,high,fastest,len(s.p-origin));
 check(s.ready&&rising>500&&falling>500&&high-low>60&&len(s.p-origin)<.01f&&fastest<50&&!s.crashed&&!numEdits,
   "continuous circuit rises, descends and returns without damaging the city");
 reset();
 auto aimSide=[&](){
  auto q=s.orient();
  face(s.p+q.x*8,s.p);
  pointCamera(getCamera(),false);
 };
 aimSide();
 V n;float rayLength=11.f;
 bool found=Sleigh::ray(user.eye,aimDir,rayLength,n);
 check(aimRow==-6&&found&&ab(aimDist-rayLength)<.002f&&Sleigh::overlap(aimPoint,{.08f,.08f,.08f})&&
        !Sleigh::overlap(s.p+V{0,7,0},{.08f,.08f,.08f})&&Sleigh::floor(s.p+V{0,4,0},8)>s.p.y,
       "camera ray, hull overlap and deck height resolve the same airborne sleigh");
 Toy::selected=0;
 V initial=s.v;bool used=Toy::use(.25f);
 logline("HOLIDAY touch row=%d used=%d dv=%.4f health=%.4f contacts=%d edits=%d",aimRow,used,len(s.v-initial),s.health,s.contacts,numEdits);
 check(used&&s.contacts>0&&!s.crashed&&s.health<1&&len(s.v-initial)>.01f,"small targeted contact deflects the team without ending flight");
 step(24);
 check(!s.crashed&&!s.grounded&&len(s.p-origin)>5,"sleigh keeps flying after a light strike");
 reset();Sleigh::headOn(2);
 float startSpeed=len(a.v);V startVelocity=s.v;
 for(int i=0;i<39&&!s.planeContacts;i++)step(1);
 V centre=(a.p+s.p)*.5f;
 shot("pass.tga",look(centre+V{35,9,26},centre));
 logline("HOLIDAY headon tick=%d contacts=%d slew=%.3f speed=%.3f hits=%d hull=%d sled=%d",simTick,s.planeContacts,len(s.v-startVelocity),len(a.v),a.impacts,a.crashed,s.crashed);
 check(s.planeContacts>0&&a.impacts>0&&s.crashed&&a.crashed&&len(s.v-startVelocity)>15&&len(a.v)<startSpeed-.1f,
       "head-on relative sweep transfers momentum and damages both vehicles");
 reset();Sleigh::headOn(2);a.p.x=478;user.eye=a.p;
 step(53);
 logline("HOLIDAY wing tick=%d contacts=%d L=%d R=%d spar=%.3f reach=%.3f panels=%d",simTick,s.planeContacts,a.spar[2].strikes,a.spar[3].strikes,a.spar[3].strain,a.spar[3].reach,a.breaks);
 check(s.planeContacts>0&&!a.crashed&&a.pilot==1&&a.spar[3].strikes>0&&!a.spar[2].strikes&&a.spar[3].area<1,
       "off-axis contact shears the near wing while leaving the pilot in control");
 reset();Sleigh::headOn(2);a.p.x=465;user.eye=a.p;
 step(53);
 check(!a.crashed&&!a.impacts&&!s.planeContacts&&s.health==1,"passing outside both swept envelopes causes no impact");
 reset();aimSide();Toy::selected=1;
 float height=s.p.y;
 bool heavy=Toy::use(7.f);step(75);
 check(heavy&&s.crashed&&!s.grounded&&s.p.y<height-4&&s.v.y<0&&len(s.omega)>.01f,
       "loss of lift starts an independent tumbling descent");
 shot("sledfall.tga",look(s.p+V{9,5,11},s.p+s.orient().rotate({0,0,-2})));
 for(int i=0;i<1300&&!s.grounded;i++)step(1);
 V rest=s.p;
 int settled=s.grounded;
 step(35);
 logline("HOLIDAY rest tick=%d pos=(%.3f %.3f %.3f) speed=%.3f ground=%d contacts=%d world=%d drift=%.4f edits=%d",
    simTick,s.p.x,s.p.y,s.p.z,len(s.v),s.grounded,s.contacts,s.worldContacts,len(s.p-rest),numEdits);
 check(settled&&s.grounded&&s.worldContacts>0&&s.p.y<height-9&&len(s.v)<.05f&&len(s.p-rest)<.08f&&
        Sleigh::overlap(s.p,{.08f,.08f,.08f}),"real ground or building contact stops the sled and retains a solid wreck");
 shot("grounded.tga",look(s.p+V{10,6,10},s.p+s.orient().rotate({0,0,-2})));
 V wreck=s.p;float health=s.health;int age=s.age,stop=simTick,impacts=s.worldContacts;U digest=stateHash();
 save();reset();replayStart(true,true);bool loaded=replay;
 step(stop);replayCommands();
 check(loaded&&!replay&&s.crashed&&s.grounded&&s.age==age&&s.worldContacts==impacts&&len(s.p-wreck)<.002f&&
       ab(s.health-health)<.001f&&digest==stateHash(),"saved wreck and world edits survive clear, load and replay");
 reset();Toy::selected=originalTool;
 logline("HOLIDAY CHECKS passed=%d failed=%d",passed,failed);
 checkElves();
 if(failed)fail("holiday sleigh contacts");
}
