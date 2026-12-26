// The ground gives under what lands on it: turf, slabs and tarmac alike.
static void mapDent(){
 mapStart();
 struct Place {const char* name;V p;};static const Place at[]={{"road",{-232,.3f,59}},{"pavement",{-150,.3f,51.5f}},{"grass",{-20,.3f,470}},{"country",{-1500,.6f,900}}};
 auto under=[&](V p){int row=-1;float top=-1e6f;query(p,{.01f,1.5f,.01f},[&](int i){const Box& b=boxes[i];if(ab(p.x-b.p.x)>b.s.x*.5f||ab(p.z-b.p.z)>b.s.z*.5f)return;const float y=b.p.y+.5f*b.s.y;logline("DENT     row %d mat=%u flags=%x group=%d y=%.3f size %.1f %.2f %.1f rgb=%06x paved=%d turf=%d pose=%08x",i,b.flags&255,b.flags,b.group,b.p.y,b.s.x,b.s.y,b.s.z,b.rgb&0xffffff,Terrain::paved06(b),Terrain::eligible(b),World::pose(i));if(y>top){top=y;row=i;}});return row;};
 for(auto& s:at){
  clearWorld();visitStreet();consume();user.mode=0;const V p=local(s.p);user.eye=p+V{0,3,6};for(int k=0;k<6;k++)tick();
  logline("DENT %s",s.name);under(p);
  auto low=[&](V c){float y=1e9f;for(int i=-6;i<=6;i++)for(int j=-6;j<=6;j++){const V q=c+V{i*.25f,1.5f,j*.25f};const float f=Terrain::floor(q,4,-50);if(f>-49)y=mn(y,f);}return y;};
  const char* what[]={"car lands","blast","lorry load"};
  for(int e=0;e<3;e++){
   const V c=p+V{e*7.f-7,0,0};const V foot{c.x,mx(level(c+V{0,1,0},4),-50),c.z};const int n=Terrain::spans.n,cuts=Terrain::strikes;double t=now();
   if(e==0)execute({simTick,-1,foot,foot-V{.6f,0,0},17,0,1},true);
   if(e==1)Arsenal::explode(foot+V{0,.3f,0},{0,-1,0},3.5f,0);
   if(e==2){const int row=under(foot);if(row>=0)Terrain::landing06(row,foot,6000);}
   t=1000*(now()-t);logline("DENT %s %s: strikes=%d spans=%d deepest=%.3f took %.2f ms",s.name,what[e],Terrain::strikes-cuts,Terrain::spans.n-n,foot.y-low(foot),t);
  }
  for(int k=0;k<200;k++){tick();eventCount=0;}logline("DENT %s sheets=%d flakes=%d",s.name,Terrain::sheets.n,Terrain::flakes.n);
  Camera c=look(p+V{-2,2.8f,s.p.z==59?5.5f:7.5f},p);c.tanHalfY=.7f;for(int k=0;k<24;k++)render(c,false,0,0);char label[40];sprintf(label,"dent-%s",s.name);frame(c,label);eventCount=0;
 }
 // A hatchback dropped from three metres onto a pavement, and one driven along it.
 clearWorld();visitStreet();consume();user.mode=0;user.eye=local({-262,1.7f,60});user.yaw=0;for(int k=0;k<3;k++)tick();check(WorldTraffic::bring(0),"Room");StreetMotor::board(0);
 const V p=local({-150,.14f,51.5f});user.eye=p+V{0,1.132f,0};user.yaw=1.5708f;for(int k=0;k<20;k++)travel(1.f/60,0,0,false,false),++simTick;user.eye=p+V{0,5.1f,0};user.v=14;user.grounded=false;const int had=Terrain::strikes,sp=Terrain::spans.n;double worst=0;for(int k=0;k<150;k++){double t=now();travel(1.f/60,.6f,0,false,false);tick();worst=mx(worst,1000*(now()-t));eventCount=0;}
 logline("DENT car dropped then driven 2.5 s: strikes=%d spans=%d flakes=%d sheets=%d edits=%d worst tick=%.2f ms at %.1f/%.2f/%.1f",Terrain::strikes-had,Terrain::spans.n-sp,Terrain::flakes.n,Terrain::sheets.n,numEdits,worst,user.eye.x-p.x,user.eye.y,user.eye.z-p.z);
 {Camera c=look(p+V{-6,3.2f,6.5f},p+V{3,0,0});c.tanHalfY=.7f;for(int k=0;k<24;k++)render(c,false,0,0);frame(c,"dent-car");}
 // Driven up over the kerb and along the slabs, at a crawl and flat out, in the lightest and the heaviest.
 for(int kind=0;kind<2;kind++)for(int fast=0;fast<3;fast++){
  clearWorld();visitStreet();consume();user.mode=0;user.eye=local({-262,1.7f,60});user.yaw=0;for(int k=0;k<3;k++)tick();check(WorldTraffic::bring(kind?5:0),"Room");StreetMotor::board(0);
  user.eye=local({-215,.14f,56.5f})+V{0,1.132f,0};user.yaw=1.42f;user.v=0;for(int k=0;k<20;k++)travel(1.f/60,0,0,false,false),++simTick;user.v=fast==2?24.f:fast?14.f:7.f;const int had=Terrain::strikes,sp=Terrain::spans.n,ed=numEdits,fl_=Terrain::flakes.n;int on=0;
  for(int k=0;k<150;k++){travel(1.f/60,.8f,0,false,false);tick();const V q=user.eye-streetOrigin;on+=q.z<53.5f;eventCount=0;}
  int hurt=0;for(int k=ed;k<numEdits;k++)hurt+=edits[k].id==-1;logline("DENT driven %s at %.0f: on the pavement %d ticks, ground strikes=%d spans=%d flakes=%d edits=%d of ground=%d ends %.1f %.1f",kind?"van":"car",fast==2?24.f:fast?14.f:7.f,on,Terrain::strikes-had,Terrain::spans.n-sp,Terrain::flakes.n-fl_,numEdits-ed,hurt,user.eye.x-streetOrigin.x,user.eye.z-streetOrigin.z);
  check(Terrain::strikes==had&&!hurt,"A car leaves the pavement as it found it");
 }
 logline("MAP DENT DONE");
}
