// The crew flying a plane its player has let go of. --map --map-crew [--crew=model]
// [--crew-case=N] [--crew-trace] Part of namespace BellQA.
static void mapCrew(){
 using namespace Flight;mapStart();int bad=0;const int only=option("--crew=",-1),one=option("--crew-case=",-1);const bool trace=opt("--crew-trace");char name[60];
 // What the cabins cost where most of them stand together: --crew-cost
 if(opt("--crew-cost")){
  user.mode=0;clearWorld();visitStreet();consume();Flight::reset();const V o=streetOrigin;const V spots[][2]={{{-3790,2.5f,20},{-3797,4,-14}},{{-2890,2.5f,20},{-2870,4,-14}},{{-3350,8,60},{-3354,3,22}}};
  for(auto& s:spots){user.eye=s[0]+o;for(int k=0;k<60;k++){tick();eventCount=0;}double spent[2]={};for(int pass=0;pass<6;pass++){cabinShows=pass&1?60.f:0.f;double t=0;for(int k=0;k<50;k++){if(k==10){glFinish();t=now();}tick();eventCount=0;render(look(s[0]+o,s[1]+o),false,0,0);SwapBuffers(dc);}glFinish();spent[pass&1]+=(now()-t)/40;}
   logline("CREW cost at %.0f %.0f: %.2f ms a frame without cabins, %.2f ms with them",s[0].x,s[0].z,1000*spent[0]/3,1000*spent[1]/3);}
  cabinShows=60;return;}
 const V port{streetOrigin.x+World::air.x,0,Apron::centreZ()},middle=streetOrigin+World::middle;
 auto test=[&](bool ok,int c,const char* how,const char* what){if(!ok){++bad;logline("FAIL %s %s: %s",Flight::name(c),how,what);}};
 enum Harm_ {Sound,Holed,Engine_,Tip,Dead,One,Battered};
 struct Case {const char* name;Harm_ harm;V from;float yaw,bank,seconds;bool out,guest_;};
 const Case cases[]={{"sound",Sound,middle+V{0,620,0},.9f,.8f,75,false,false},{"player two",Sound,middle+V{300,500,200},4,-.5f,20,false,true},{"holed",Holed,port+V{2600,420,1500},1.2f,.2f,260,false,false},
  {"engine",Engine_,port+V{-1500,520,-2400},3.f,-.3f,260,false,false},{"wing tip",Tip,port+V{-3300,480,900},.4f,.1f,260,false,false},{"left empty",Sound,port+V{800,450,2600},2.2f,0,260,true,false},{"no engines",Dead,middle+V{1500,700,1200},2.f,0,90,false,false},
  {"one hole",One,port+V{2600,420,1500},1.2f,.2f,320,false,false},{"battered",Battered,port+V{-1700,390,600},-1.6f,0,200,false,false},{"over town",Battered,middle+V{600,430,-300},.9f,0,200,false,false}};
 for(int c=0;c<count;c++)if(offered(c)&&!single[c]&&(only<0||only==c))for(int e=0;e<int(sizeof cases/sizeof *cases);e++)if(one<0||one==e){
  const Case& w=cases[e];user.mode=0;clearWorld();visitStreet();consume();Flight::reset();for(int i=0;i<Airline::n;i++){Airline::live.jets[i].exists=0;Airline::live.route[i].released=1;}
  launch06(0,c,false);auto& a=plane;if(!a.exists)continue;a.p=w.from;a.yaw=w.yaw;a.pitch=0;a.bank=0;a.v=forward(w.yaw)*(speed(c)*.75f);a.gear=a.gearDown=0;a.throttle=.7f;a.assist=0;a.grounded=0;
  for(int k=0;k<20;k++){tick();eventCount=0;}a.bank=w.bank;
  {Bind use(a);const float R=fleet[c].spec.radius;
   if(w.harm==Holed){const float s=mn(.8f,.3f*R);wound({R,.2f*R,-.1f*length(c)},{s,s,1.4f*s});wound({-R,.1f*R,.05f*length(c)},{s,s,s});}
   if(w.harm==One)streetAirHit(a,0,{R,.2f*R,-.1f*length(c)},a.p+a.orient().rotate({R,.2f*R,-.1f*length(c)}),3.5f);
   if(w.harm==Battered)for(int i=0;i<4;i++){const V at{(i&1?-1.f:1.f)*R,(.35f-.2f*i)*R,(-.24f+.12f*i)*length(c)};streetAirHit(a,0,at,a.p+a.orient().rotate(at),3.5f);if(i<2)a.spar[2+i].health=.72f;}
   if(w.harm==Engine_||w.harm==Dead)detach(4);if(w.harm==Dead)detach(5);
   if(w.harm==Tip){a.spar[2].station=span(c)*.5f*.86f;a.spar[2].due=a.age+2;}}
  if(w.guest_){a.pilot=2;split=true;}const int who=w.guest_;Bind use(a);const bool got=enter(who);test(got&&!a.pilot,c,w.name,"The player can leave the seat");if(w.out){a.walkers[0]={};user.mode=1;user.eye=a.p+V{0,40,0};}
  float low=1e9f,high=0,bank=0,most=0;int k=0,down=-1,still=0;float met=0,fell=0;const int ticks=int(w.seconds*60);int last=-1;
  for(;k<ticks;k++){tick();eventCount=0;const auto* d=Crew::dutyOf(a);const int aim=d?d->aim:-1;
   if(k>360){low=mn(low,a.p.y);high=mx(high,a.p.y);bank=mx(bank,ab(a.bank));}const V r=a.p-middle;most=mx(most,mx(ab(r.x),ab(r.z)));
   if(trace&&(aim!=last||k%300==0))logline("CREW   %5.1fs aim %d at %.0f %.0f %.0f v %.0f climb %.1f pitch %.2f bank %.2f yaw %.2f throttle %.2f stick %.2f %.2f sinking %.1f gear %.1f crashed %d",k/60.f,aim,a.p.x-port.x,a.p.y,a.p.z-port.z,len(a.v),a.v.y,a.pitch,a.bank,a.yaw,a.throttle,a.pitchStick,a.bankStick,d?d->sinking:0,a.gear,int(a.crashed));
   if(!a.crashed){if(a.grounded&&down<0)met=fell;fell=mx(0,-a.v.y);}else if(down<0){down=k;met=fell;}
   last=aim;if(down<0&&a.grounded)down=k;if(a.crashed||aim==Crew::Done){if(++still>90)break;}}
  const auto* d=Crew::dutyOf(a);const int aim=d?d->aim:-1;const V r=a.p-port;const bool strip=ab(r.z)<110&&ab(r.x)<World::air.half;
  logline("CREW %-12s %-11s %s after %.0f s, at %.0f %.0f %.0f from the runway, %.0f m/s, height %.0f to %.0f, bank %.2f, furthest %.0f of %.0f, aim %d, met the ground at %.1f down",Flight::name(c),w.name,a.crashed?"CRASHED":aim==Crew::Done?strip?"landed at the airport":"landed in a field":a.grounded?"rolling":"flying",k/60.f,r.x,a.p.y,r.z,len(a.v),low,high,bank,most,World::reach,aim,met);
  sprintf(name,"crew%d-%d",c,e);{const auto q=a.orient();const V side=q.rotate({1,0,0});const float l=length(c);frame(look(a.p+V{side.x*l,l*.35f,side.z*l}-forward(a.yaw)*(l*-.6f),a.p),name);}
  if(w.harm==Sound&&!w.out){test(!a.crashed&&!a.grounded&&high-low<160&&bank<.6f,c,w.name,"It is held level");test(most<World::reach+200,c,w.name,"It stays over the map");
   auto& s=a.walkers[who];if(fore[c].n){s.local={0,fore[c].floor,fore[c].stand};}test(takeControls(who)&&a.pilot==who+1,c,w.name,"The player can take it back");for(int j=0;j<30;j++){tick();eventCount=0;}test(!Crew::flying(a),c,w.name,"The crew lets go");}
  else if(w.harm!=Dead){if(w.harm==Battered)test((!a.crashed&&aim==Crew::Done)||(a.crashed&&met<7&&met>0),c,w.name,"It is levelled off and put down");else test(!a.crashed&&aim==Crew::Done,c,w.name,"It is brought down in one piece");test(strip||w.harm==Tip||w.harm==Battered,c,w.name,"It reaches the airport");test(!Apron::protects(a.p)||c==7||w.harm==Tip,c,w.name,"It clears the runway");}
  // Hurt and down: somebody comes, and those aboard get off by the steps.
  if(w.harm==Battered&&(e==9||(!a.crashed&&aim==Crew::Done))){
   namespace E=Live::Emergency;a.walkers[0]={};user.mode=1;user.eye=a.p+V{-34,2,12};Live::Aboard::gotOut=0;E::answered=E::arrived=0;bool called=false;int near_=0;
   for(int j=0;j<60*option("--crew-wait=",100);j++){user.mode=0;tick();eventCount=0;for(auto& q:E::calls)called|=q.on;if(j%60==0)for(int i=0;i<Live::Crowd::count;i++){const auto& s=Live::Crowd::souls[i];near_=mx(near_,int(s.unit&&len(s.p-a.p)<60));}}
   logline("CREW %s is down: called %d, sent %d, arrived %d, crew beside it %d, off the plane %d",Flight::name(c),called,E::answered,E::arrived,near_,Live::Aboard::gotOut);
   test((called&&E::answered>0)||e!=9,c,w.name,"Somebody is sent for");test(a.crashed||Live::Aboard::gotOut>0||!doorway[c].kind,c,w.name,"They get off");sprintf(name,"crew-help%d",c);frame(look(a.p+V{-40,16,26},a.p),name);{const V was=a.p;a.p.y+=30;sprintf(name,"crew-low%d",c);frame(look(a.p+Crowd::level(a.orient().x)*-17.f+V{0,-11,0},a.p),name);a.p=was;}}
  split=false;
 }
 if(only<0&&one<0){
  // Those that only pass over, and what becomes of one that is hit.
  user.mode=0;clearWorld();visitStreet();consume();Flight::reset();int over=0;user.eye=port+V{0,1.7f,300};
  for(int i=0;i<Airline::n;i++)over+=Airline::passes(i);logline("CREW %d flights pass over, %d in all",over,int(World::air.jets));test(over>=6,2,"passing","There are more planes in the air");
  float low=1e9f,jump=0;double time=now();V was[Airline::n];for(int i=0;i<Airline::n;i++)was[i]=Airline::live.jets[i].p;
  for(int k=0;k<60*40;k++){tick();eventCount=0;for(int i=0;i<Airline::n;i++)if(Airline::passes(i)){auto& j=Airline::live.jets[i];low=mn(low,j.p.y);jump=mx(jump,len(j.p-was[i]));was[i]=j.p;if(Airline::released(i)||j.grounded||j.gearDown)test(false,j.model,"passing","It keeps flying");}}
  logline("CREW passing flights no lower than %.0f m, most in a tick %.1f m, tick %.2f ms",low,jump,1000*(now()-time)/2400);test(low>250&&jump<5,2,"passing","They glide along their lines");
  for(int i=0;i<Airline::n;i++)if(Airline::passes(i)&&Airline::live.jets[i].model==2){auto& j=Airline::live.jets[i];{Bind use(j);detach(4);}Airline::release(i);int k=0;for(;k<60*330&&!j.crashed;k++){tick();eventCount=0;auto* d=Crew::dutyOf(j);if(d&&d->aim==Crew::Done)break;}
   logline("CREW airliner with an engine gone: crashed %d after %d s at %.0f %.0f %.0f from the runway",int(j.crashed),k/60,j.p.x-port.x,j.p.y,j.p.z-port.z);test(!j.crashed&&j.grounded,2,"airliner","Its own crew lands it");break;}
  // Seats and lining in a sound plane standing at the airport, for a camera beside it and one inside.
  user.mode=0;clearWorld();visitStreet();consume();Flight::reset();for(int i=0;i<book.count;i++){auto& b=book.retired[i];if(b.model!=2)continue;user.eye=b.p+V{-22,1,9};for(int k=0;k<90;k++){tick();eventCount=0;}
   auto q=b.orient();auto& s=cabin[2];Bind use(b);frame(look(b.p+q.rotate({-9,s.floor+1.6f,-2}),b.p+q.rotate({0,s.floor+1,-3})),"crew-window");frame(look(b.p+q.rotate({0,s.floor+1.6f,s.z0+3}),b.p+q.rotate({0,s.floor+1.1f,s.z0+14})),"crew-inside");
   ::camera=look(b.p+q.rotate({0,s.floor+1.6f,s.z0+3}),b.p);pending=-1;queueBody();test(cabinView,2,"interior","A sound plane has its seats when you are near");::camera=look(b.p+V{0,20,400},b.p);pending=-1;queueBody();test(!cabinView,2,"interior","From afar they are left out");pending=-1;break;}
 }
 logline("MAP CREW %s",bad?"FAIL":"PASS");if(bad)fail("the crew flying");
}
