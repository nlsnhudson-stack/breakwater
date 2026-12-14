// Hidden integration test. All measurements go through Live::tick and the
// ordinary in-memory replay / disk-load path, including the world's journal.
void tapeCheck(){
 if(!isTest)fail("flight tape requires isolated saves");
 int good=0,bad=0,mode=Flight::startMode;Flight::startMode=0;
 bool photos=opt("--shots");
 auto check=[&](bool ok,const char* why){if(ok)++good;else ++bad;logline("TAPE %s %s",ok?"PASS":"FAIL",why);};
 auto clear=[](){
  if(split)toggleSplit();numEdits=0;replay=false;clearWorld();Menu::open(Menu::NONE);consume();
 };
 auto step=[&](int n){while(n-->0){
  tick();if(photos&&eventCount)Render::GPU::impacts(events,eventCount,drawTime());eventCount=0;
 }};
 auto shot=[&](const char* name){if(photos){render(getCamera(),true,0,0);targets();capture(name);SwapBuffers(dc);}};
 auto same=[](V x,V y){return len(x-y)<.001f;};
 auto& a=Flight::plane;auto& b=Flight::second;auto& jet=Flight::Airline::live.jets[1];
 logline("TAPE slots=%d seconds=%.2f frame=%d bytes=%d",Tape::capacity,(Tape::capacity-1)/60.,int(sizeof(Tape::Frame)),Tape::bytes);
 clear();toggleSplit();Flight::launch(0,2);Flight::launch(1,2);
 a.p={0,230,1780};b.p={0,230,1700};a.yaw=0;b.yaw=3.14159265f;a.v={0,0,-107};b.v={0,0,107};
 user.eye=a.p;guest.eye=b.p;guest.yaw=b.yaw;a.cockpit=1;
 step(6);V eye=getCamera().eye,remote=guestView().eye;
 a.cockpit=0;step(13);V hitA=a.p,hitB=b.p;int loose=0;
 for(int j=1;j<Flight::fragmentCount;j++)if(a.piece[j].away)loose=j;
 V part=a.piece[loose].p,spin=a.piece[loose].omega;
 step(31);V finish=a.p;
 check(!numEdits&&Tape::ready()&&a.crashed&&b.crashed&&loose,"live collision recorded without a city edit");
 replayStart(false,false);step(6);
 check(replay&&split&&a.pilot==1&&b.pilot==2&&!a.crashed&&!b.crashed&&a.cockpit&&same(eye,getCamera().eye)&&same(remote,guestView().eye),
       "split cockpit and chase camera through the undamaged approach");
 shot("tape-approach.tga");step(13);
 check(replay&&!a.cockpit&&a.crashed&&b.crashed&&same(a.p,hitA)&&same(b.p,hitB)&&a.tears&&b.tears&&
       loose&&a.piece[loose].away&&same(a.piece[loose].p,part)&&same(a.piece[loose].omega,spin),
       "both crashes, camera switch and detached engine pose during playback");
 check(Tape::playedFlashes>0&&totalEvents>0&&!numEdits,"midair collision burst re-emitted without a world command");
 shot("tape-contact.tga");step(31);replayCommands();
 check(!replay&&split&&same(finish,a.p)&&Tape::ready(),"both pilots and tape survive end of replay");
 clear();toggleSplit();Flight::launch(0,2);Flight::Airline::seek(1,119);
 V path=norm(jet.v);a.p=jet.p+path*98;a.v=path*(-Flight::speed(2));a.yaw=jet.yaw+3.14159265f;a.pitch=-jet.pitch;user.eye=a.p;
 Flight::enter(1);step(5);V inside=guestView().eye;step(17);
 V wreck=jet.p;double phase=Flight::Airline::live.route[1].phase;int holes=jet.tears;
 step(18);replayStart(false,false);step(5);
 check(replay&&split&&a.walkers[1].inside&&same(guestView().eye,inside)&&!Flight::Airline::released(1),"P2 passenger deck before meeting the service");
 step(17);
 check(replay&&Flight::Airline::released(1)&&jet.crashed&&holes&&jet.tears==holes&&same(jet.p,wreck)&&Flight::Airline::live.route[1].phase==phase,
       "airline authority transfer, motion and damage play back at the original tick");
 shot("tape-airline.tga");step(18);replayCommands();
 clear();Flight::parkTest(2);step(45);V ground=a.p;int strikes=Terrain::strikes;U middle=stateHash();
 step(155);U digest=stateHash();int final=Terrain::strikes,n=numEdits;V end=a.p;
 check(n&&strikes&&a.crashed&&a.impactTick,"hard landing produced flight effects and journaled terrain");
 save();replayStart(false,false);step(45);
 check(replay&&a.crashed&&same(a.p,ground)&&Tape::playedFlashes&&stateHash()==middle&&Terrain::strikes==strikes,
       "mid-crash replay shows the evolving crater once, aligned with the falling aircraft");
 shot("tape-impact.tga");step(155);replayCommands();
 check(!replay&&stateHash()==digest&&n==numEdits&&Terrain::strikes==final&&same(a.p,end),"no duplicate terrain or structural damage");
 replayStart(true,true);step(200);replayCommands();
 check(!replay&&!Tape::ready()&&stateHash()==digest&&a.crashed&&same(a.p,end),"disk load restores the final wreck and invalidates stale tape");
 clear();Flight::launch(0,2);a.p.y=400;step(24);V oldest=a.p;
 step(Tape::capacity-1);V newest=a.p;
 check(Tape::first==24&&Tape::last==simTick&&Tape::ready()&&Tape::bytes<45*1024*1024,"bounded ring evicts only frames outside its time window");
 replayStart(false,false);
 int skip=Tape::limit(stopTick);simTick+=skip;Phys::frame+=skip;replayCommands();
 check(replay&&skip==24&&!score&&same(a.p,oldest),"accelerated world restore stops at the oldest retained sample");
 step(Tape::capacity-1);replayCommands();
 check(!replay&&same(newest,a.p),"wrapped ring reaches the unmodified final state");
 clear();check(!Tape::ready()&&!a.exists&&!b.exists,"world reset discards previous flights");
 Flight::startMode=mode;logline("TAPE CHECKS passed=%d failed=%d",good,bad);
 if(bad)fail("flight tape checks");
}
