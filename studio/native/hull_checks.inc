// The skin of an aircraft: a ring of holes frees what is inside it, a ring with a
// gap does not, a rocket leaves pieces and not a blank, and a cut all the way
// round takes the tail off. --hull-shots takes pictures.
namespace ArsenalQA {
static void hulls(){
 BellQA::mapStart();pictures=true;const bool shots=opt("--hull-shots");const int only=option("--hull=",-1);int failed=0;namespace F=Flight;namespace H=Flight::HullSkin;
 auto count=[&]{int n=0;if(H::pieces)for(int i=0;i<H::most;i++)n+=H::pieces[i].live;return n;};
 static constexpr struct {const char* name;int model,kind;} cases[]={{"ring",2,0},{"gap",2,1},{"rocket",2,2},{"ring-big",7,0},{"ring-air",2,3},{"rocket-air",3,4},{"round",1,5},{"rocket-in",3,6}};
 for(int c=0;c<int(sizeof cases/sizeof *cases);c++){
  if(only>=0&&c!=only)continue;const auto& e=cases[c];clean();H::clear();const bool air=e.kind==3||e.kind==4;
  F::startMode=air?0:1;F::launch06(0,e.model,false);F::startMode=2;auto& a=F::forSeat(0);if(!a.exists){logline("HULL no plane %d",e.model);++failed;continue;}
  if(!air){F::leave();for(int i=0;i<40;i++){tick();eventCount=0;}}else{a.p.y=mx(a.p.y,260);for(int i=0;i<20;i++){tick();eventCount=0;}}
  const float zAt=-.25f*F::length(a.model);const V mid=F::CabinRush::skin(a.model,zAt,-.05f)*V{cosf(-.05f),sinf(-.05f),0}+V{0,0,zAt};
  auto world=[&](V p){return a.p+a.orient().rotate(p);};auto view=[&]{const auto q=a.orient();const V m=world(mid),eye=m+q.x*(air?9.f:6.5f)+q.z*(air?6.f:-4.f)+V{0,1.f,0};Camera v=look(eye,m+(air?q.z*2.f:V{0,-.6f,0}));v.tanHalfY=.55f;return v;};
  int pic=0;auto photo=[&](int k){if(!shots)return;static const int when[]={0,3,8,16,30,60,150,299};for(int w:when)if(w==k){char n[40];sprintf(n,"hull-%d-%d",c,pic++);snap(n,view());}};
  const V hub=world(mid);const float circle=a.model==7?1.2f:.95f;double slow=0;
  photo(0);
  auto shot=[&](V local){const V p=world(local),way=norm(world({0,0,local.z})-p);const Meet m=Arsenal::trace(p-way*.5f,way,2);if(m.row!=-4||len(m.p-p)>.25f)logline("HULL   shot fell %.2f away on %d",len(m.p-p),m.row);strike(m,.09f,.24f,1,.085f);double t=now();tick();t=1000*(now()-t);slow=mx(float(slow),float(t));if(!air)user.eye=hub+V{8,2,0};eventCount=0;};
  if(e.kind==0||e.kind==1||e.kind==3){const int n=int(6.2832f*circle/.27f)+1;for(int i=0;i<n;i++){if(e.kind==1&&i<3)continue;const float t=6.2832f*i/n;const float z=zAt+cosf(t)*circle,g=-.05f+sinf(t)*circle/F::fleet[a.model].spec.radius;shot(F::CabinRush::skin(a.model,z,g)*V{cosf(g),sinf(g),0}+V{0,0,z});}}
  else if(e.kind==2||e.kind==4){explode(world(mid*1.02f),a.orient().rotate({-1,0,0}),3.5f,0);}
  else if(e.kind==5){const float z=.24f*F::length(a.model);const int n=26;for(int i=0;i<n;i++){const float t=6.2832f*i/n-3.1f;shot(F::CabinRush::skin(a.model,z,t)*V{cosf(t),sinf(t),0}+V{0,0,z});}}
  else{Arsenal::cabinRocket(a,0,{0,mid.y,zAt},mid,12);const F::CabinKit06::Mark m={mid,2,1,1.3f};F::Bind use(a);for(int i=0;i<12;i++){tick();eventCount=0;}F::CabinKit06::apply(a,m);}
  int most=0;float far=0;for(int k=1;k<300;k++){double t=now();tick();t=1000*(now()-t);slow=mx(float(slow),float(t));if(!air)user.mode=0,user.eye=hub+V{8,2,0};most=mx(most,count());photo(k);eventCount=0;}
  float low=1e9f;int still=0,n=0;if(H::pieces)for(int i=0;i<H::most;i++){auto& p=H::pieces[i];if(!p.live)continue;++n;far=mx(far,len(p.b.p-hub));low=mn(low,p.b.p.y-floorY(p.b.p+V{0,.5f,0},40));still+=p.b.away==2;}
  const bool open=F::emptySkinOf(a,mid);bool good=true;
  if(e.kind==0)good=most==1&&open&&low<1.f&&still==n;if(e.kind==1)good=most==0&&!open;if(e.kind==2)good=most>=2&&open&&low<1.2f;if(e.kind==3)good=most==1&&open;if(e.kind==4)good=most>=2&&open;if(e.kind==5)good=a.snapped;if(e.kind==6)good=most>=2&&open;
  logline("HULL %-10s %s pieces=%d open=%d lowest=%.2f furthest=%.1f lying=%d holes=%d snapped=%d crashed=%d worst step=%.2f ms",e.name,good?"PASS":"FAIL",most,int(open),n?low:0.f,far,still,a.tears,a.snapped,a.crashed,slow);failed+=!good;
 }
 logline("MAP HULL %s failed=%d",failed?"FAIL":"DONE",failed);
}
}
