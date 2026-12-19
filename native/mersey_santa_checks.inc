static void havenSanta(){
 using BellQA::check;
 auto& e=Elves::live;auto& s=Sleigh::live;
 Menu::act(Menu::HAVEN);Menu::act(Menu::DAY);tick();eventCount=0;
 auto advance=[](int n){while(n--){tick();Render::GPU::impacts(events,eventCount,drawTime());eventCount=0;}};
 Menu::act(Menu::SANTA);Camera c=getCamera();pointCamera(c,false);
 BellQA::frame(c,"santa-sleigh");
 check(watching&&aimRow==-6&&s.p.z>7000,"local sleigh in camera");
 Toy::selected=1;check(Toy::use(7)&&s.crashed,"Santa knock");advance(1);
 logline("HAVEN SANTA response=%s age=%d",message,e.t);
 check(!strcmp(message,"Naughty!")&&e.t==1&&!watching,"Naughty response");
 render(c,true,0,0);targets();capture("bell-naughty.tga");SwapBuffers(dc);
 advance(285);BellQA::frame(getCamera(),"santa-sweep");
 Menu::act(Menu::FLYBY);advance(1);
 check(Flight::active(),"Santa flight launch");auto& a=Flight::forSeat(0);
 logline("HAVEN SANTA launch model=%d age=%d h=%.1f t=%d speed=%.1f",a.model,a.age,a.p.y,e.t,len(a.v));
 auto shot=[&](V from,V to,const char* label,float fov){auto q=look(from,to);q.tanHalfY=fov;BellQA::frame(q,label);};
 advance(296);
 shot(e.p+e.frame().rotate({-7,4,-11}),e.p+V{0,.53f,0},"santa-biplane",.374f);
 shot(e.p+e.frame().rotate({-3,2.45f,-3.24f}),e.p+V{0,1.41f,.16f},"santa-pilot",.37f);
 advance(303);
 logline("HAVEN SANTA parade=%d height=%.1f planeAge=%d gap=%.1f touched=%d",e.t,a.p.y,a.age,len(e.p-a.p),e.touched);
 check(e.t==600&&!e.touched&&!e.done&&!a.crashed,"ten second flyby");
 shot(e.p+V{71,29,135},(a.p+e.p)*.5f,"santa-flyby",.42f);
 advance(119);
 shot(a.p+a.orient().rotate({38,18,49}),a.p+a.orient().rotate({9,1,11}),"santa-chase",.52f);
 int hits=a.impacts,first=0,lost=0;
 for(int j=0;j<320&&!e.done;j++){
  advance(1);
  if(e.touched&&!first)first=719+j+1;
  if(a.piece[e.k].away&&!lost){
   lost=719+j+1;
   logline("HAVEN SANTA tear tick=%d touches=%d area=%.4f age=%d",lost,e.touched,a.spar[e.k].area,a.age);
  }
  if(lost&&720+j==lost+7)shot(a.p+V{39,29,42},a.p+V{5,0,0},"santa-wing",.44f);
 }
 logline("HAVEN SANTA shots contact=%d loss=%d active=%d struck=%d opposite=%d impacts=%d time=%d height=%.1f",
  first,lost,a.pilot,a.piece[e.k].away,a.piece[5-e.k].away,a.impacts,e.t,a.p.y);
 check(first>=Elves::Noel::chase&&lost>=first&&a.impacts>hits&&a.piece[e.k].away&&!a.piece[5-e.k].away,"contact and actual wing failure");
 check(e.done&&e.touched,"biplane exits");
 save();replayStart(true,true);check(replay,"Santa read");
 for(int j=0;j<1600&&replay;j++){tick();eventCount=0;}
 check(!replay&&e.done&&e.touched&&a.piece[e.k].away,"Santa reload");
 numEdits=0;clearWorld();havenTravel();Menu::act(Menu::FLYBY);advance(156);
 logline("HAVEN SANTA natural crashed=%d contacts=%d t=%d pilot=%d",s.crashed,s.planeContacts,e.t,Flight::active());
 check(s.crashed&&s.planeContacts&&e.t&&Flight::active(),"natural fly-by contact");
 logline("HAVEN SANTA PASS");
}
