void checkElves(){
 int failed=0,passed=0;
 auto check=[&](bool ok,const char* label){logline("ELVES %s %s",ok?"PASS":"FAIL",label);if(ok)passed++;else failed++;};
 auto& a=Flight::plane;auto& e=Elves::live;
 auto shot=[&](const char* name,Camera c){
  if(!opt("--shots"))return;
  render(c,false,0,0);targets();capture(name);SwapBuffers(dc);
 };
 auto advance=[](int n){while(n--){tick();if(eventCount)Render::GPU::impacts(events,eventCount,drawTime());eventCount=0;}};
 for(int dodge=0;dodge<2;dodge++){
  numEdits=0;clearWorld();Menu::act(Menu::SANTA);pointCamera(getCamera(),false);
  // The central crosshair in sleigh cam should be usable with a keyboard.
  logline("ELVES find row=%d d=%.2f",aimRow,aimDist);
  if(aimRow!=-6){auto& s=Sleigh::live;pointCamera(look(user.eye,s.p),false);}
  Toy::selected=1;
  check(Toy::use(7)&&Sleigh::live.crashed,"sleigh cam allows an ordinary arcade hit");
  advance(6);check(!e.t,"wait for player aircraft");
  Menu::act(Menu::FLYBY);advance(1);
  check(e.t==1&&dot(e.p-a.p,a.orient().z)>140,"distant approach behind player");
  if(!dodge)shot("elftrail.tga",look(e.p+V{16,7,22},e.p+V{-3,0,-10}));
  advance(219);
  V side=a.orient().inverse(e.p-a.p);
  logline("ELVES salute age=%d local=%.2f %.2f %.2f",e.t,side.x,side.y,side.z);
  check(side.x>20&&side.x<30&&side.z<0&&side.z>-24&&!e.touched,"holds station clear of wing");
  if(!dodge){
   shot("escort.tga",getCamera());
   shot("elf.tga",look(e.p+e.frame().rotate({9,3.6f,-10}),e.p+V{0,.45f,0}));
   shot("elfpair.tga",look(e.p+e.frame().rotate({-5,2.8f,-2}),e.p+V{0,1,0}));
  }
  advance(Elves::Salute-220);
  if(dodge){a.pitchStick=1;a.bankStick=-1;}
  advance(40);if(!dodge)shot("elfclip.tga",look(a.p+V{34,13,23},a.p+V{10,0,0}));
  advance(21);
  logline("ELVES pass dodge=%d age=%d hit=%d impacts=%d area=%.4f reach=%.3f strike=%d panel=%d pilot=%d",dodge,e.t,e.touched,a.impacts,a.spar[3].area,a.spar[3].reach,a.spar[3].strikes,a.breaks,a.pilot);
  if(!dodge){
   check(e.touched&&a.impacts&&a.spar[3].area<1&&a.spar[2].area==1&&a.pilot==1,"real contact separates only the struck wing and retains pilot");
   shot("elfexit.tga",getCamera());
  }else check(!e.touched&&!a.impacts&&a.spar[3].area==1,"steering after commitment avoids the pass");
  advance(195);
  if(!dodge){
   check(e.done&&len(e.p-a.p)>90,"escort departs");
   int end=simTick;save();replayStart(false,false);advance(220);
   check(replay&&e.t>0&&e.t<Elves::Salute&&!e.done,"in-memory edit replay follows encounter");
   advance(end-220);replayCommands();
   check(!replay&&e.done&&e.touched&&a.spar[3].area<1,"replay restores broken wing and completion");
   clearWorld();replayStart(true,true);advance(end);replayCommands();
   Holiday::flyby();advance(20);check(!replay&&e.touched&&e.done,"completed encounter stays completed on load");
  }
 }
 int flights=0,attempts=0,hits=0,loss=0;
 for(int when=0;when<16120;when+=137){
   numEdits=0;clearWorld();for(int j=0;j<when;j++)Sleigh::replayStep();Holiday::flyby();
   for(int i=1;i<=520;i++){
    Flight::step(1.f/60);Holiday::step();simTick++;eventCount=0;
    if(i==520){flights++;attempts+=e.t>=Elves::Pass;hits+=!!e.touched;loss+=!!a.crashed;}
    if(i==520&&(!e.touched||!Sleigh::live.crashed))logline("ROUTE m=%.2f t=%d sled=%d roll=%.2f altitude=%.2f area=%.3f e=%d clip=%d crash=%d",float(when),i,Sleigh::live.crashed,a.bank,a.p.y,a.spar[2].area,e.t,e.touched,a.crashed);
   }
  }
 logline("ELVES sampled approaches=%d passes=%d hits=%d crashed=%d",flights,attempts,hits,loss);
 check(flights==attempts&&hits>=flights-1&&!loss,"varied fly-by approaches clear the city during formation");
 numEdits=0;clearWorld();Holiday::flyby();advance(119);
 logline("ELVES flyby hits=%d lost=%d height=%.2f crashed=%d",Sleigh::live.planeContacts,Sleigh::live.crashed,a.p.y,a.crashed);
 check(Sleigh::live.planeContacts&&Sleigh::live.crashed,"menu fly-by connects with sleigh");
 advance(520);
 logline("ELVES menu route age=%d struck=%d a.y=%.2f pilot=%d crashed=%d part=%d",e.t,e.touched,a.p.y,a.pilot,a.crashed,a.breaks);
 check(e.t>Elves::Salute&&e.touched,"menu fly-by leads to a full formation pass and contact");
 // Transfer the primary aircraft to P2, then enter the menu flight from
 // P1's passenger seat. The second aircraft must own both swept contacts.
 numEdits=0;clearWorld();if(!split)toggleSplit();
 int old=Flight::startMode;Flight::startMode=0;Flight::launch(0,2);Flight::startMode=old;
 a.p={-780,430,1680};user.eye=a.p;
 {Flight::Bind use(a);Flight::enter(1);Flight::pilot(1);}
 bool shared=a.pilot==2&&a.walkers[0].inside;
 Menu::act(Menu::FLYBY);auto& b=Flight::second;
 check(shared&&a.pilot==2&&b.pilot==1&&!a.walkers[0].inside&&!b.walkers[1].inside&&a.p.y>420,
       "fly-by frees the P1 passenger seat and preserves the P2 pilot");
 advance(119);
 check(Sleigh::live.crashed&&Sleigh::live.planeContacts&&b.impacts&&!a.impacts&&e.t&&e.slot==1,
       "sleigh sweep and escort follow the second airframe");
 int until=simTick,initialHits=b.impacts;save();numEdits=0;clearWorld();replayStart(true,true);advance(until);replayCommands();
 check(!replay&&split&&e.t&&e.slot==1&&a.pilot==2&&b.pilot==1&&b.impacts==initialHits,
       "saved escort keeps the target after a pilot swap");
 advance(520);
 check(e.touched&&b.impacts>initialHits&&!a.impacts&&!a.breaks&&a.pilot==2&&b.pilot==1,
       "escort touches only the second airframe after reload");
 if(split)toggleSplit();numEdits=0;clearWorld();
 logline("ELVES CHECKS passed=%d failed=%d",passed,failed);
 if(failed)fail("elf encounter");
}
