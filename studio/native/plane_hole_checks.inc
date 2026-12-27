// A machine gun marks an aircraft and nothing more; rockets make holes, as many as
// anybody likes, and where they meet nothing is left hanging in the air.
// --map --map-holes [--holes=N] [--holes-shots]
static void mapHoles(){
 using namespace Flight;mapStart();int bad=0;const bool shots=opt("--holes-shots");const int only=option("--holes=",-1);char name[60];
 auto go=[&](int n){while(n--){tick();eventCount=0;}Phys::blend=1;};
 auto test=[&](bool ok,const char* what,int c){if(!ok){++bad;logline("FAIL %s: %s",Flight::name(c),what);}};
 static constexpr int planes_[]={2,7,1};
 for(int n=0;n<3;n++){const int c=planes_[n];if(only>=0&&only!=n)continue;
  user.mode=0;clearWorld();Aboard::clear();HullSkin::clear();PlaneDents::clear();Dolls::clearAll();visitStreet();consume();Flight::reset();startMode=1;launch06(0,c,false);startMode=0;auto& a=plane;Bind use(a);go(3);
  const auto q=a.orient();const auto& k=cabin[c];const float R=CabinRush::skin(c,4,0);auto& w=a.walkers[0];int shot=0;
  auto pic=[&](const char* what,V from,V to,float f){if(!shots)return;sprintf(name,"holes%d-%d-%s",c,shot++,what);const auto o=a.orient();Camera v=look(a.p+o.rotate(from),a.p+o.rotate(to));v.tanHalfY=f;frame(v,name);};
  // 1. From outside, along the side and across a window or two.
  const float body=a.spar[0].health,left=a.spar[2].health,pod=a.spar[4].health;Toy::selected=Arsenal::Gun;
  for(int i=0;i<60;i++){const V at_{R,.1f+.55f*sinf(i*1.7f),(c==1?-2.5f:4.f)+.04f*i},from=at_+V{7,.4f,.5f};const auto o=a.orient();Camera v=look(a.p+o.rotate(from),a.p+o.rotate(at_));Arsenal::seats[0].heat=0;Arsenal::shoot(0,v,nullptr);if(i%6==5)go(1);}
  for(int i=0;i<30;i++){const V at_{span(c)*.3f,wingBow(a,3).y,2.f},from=at_+V{0,7,3.f};const auto o=a.orient();Camera v=look(a.p+o.rotate(from),a.p+o.rotate(at_));Arsenal::shoot(0,v,nullptr);const V e=fleet[c].joint[5].pivot;Camera u=look(a.p+o.rotate(e+V{9,1,0}),a.p+o.rotate(e));Arsenal::shoot(0,u,nullptr);}go(3);
  int marks=0;for(auto& s:PlaneDents::skins)if(s.of==&a)marks=s.n;logline("HOLES %s shot at from outside: %d dents, %d holes, health %.2f %.2f %.2f",Flight::name(c),marks,a.tears,a.spar[0].health,a.spar[2].health,a.spar[4].health);
  test(marks>=45,"Bullets leave dents outside",c);test(!a.tears&&a.spar[0].health==body&&a.spar[2].health==left&&a.spar[4].health==pod&&a.spar[5].health==pod&&!a.crashed,"and do no more than that",c);
  pic("outside",{R+3.2f,.5f,7},{R,0,5},.4f);pic("outside-close",{R+1.2f,.3f,5.6f},{R,.0f,5},.4f);
  // 2. From inside.
  user.eye=a.p+q.rotate({-R-1.5f,0,doorway[c].z});test(enter(0),"Aboard",c);go(2);const float mid=k.z0+(cabinEnd[c]-k.z0)*.62f;
  auto face=[&](float z,float x,float y){w.local={0,k.floor,z};w.v={};w.yaw=atan2f(x,.0001f);w.pitch=y;w.support=1;};
  auto fire=[&]{Arsenal::seats[0].fired=simTick;Arsenal::seats[0].used=0;Arsenal::seats[0].heat=0;cutFromSeat(w);};
  Toy::selected=Arsenal::Gun;for(int i=0;i<40;i++){face(mid-.3f+.015f*i,1,.12f+.2f*sinf(i*2.1f));fire();if(i%5==4)go(1);}
  int in=0;for(auto& s:PlaneDents::skins)if(s.of==&a)for(int i=0;i<s.n;i++)in+=s.list[i].in;logline("HOLES %s shot at from inside: %d dents, %d holes, %d seats loose",Flight::name(c),in,a.tears,a.looseCount);test(in>=20,"Bullets leave dents inside",c);test(!a.tears,"and no holes",c);
  face(mid,1,.1f);w.local.x=-.2f;go(1);if(shots){sprintf(name,"holes%d-%d-inside",c,shot++);frame(Flight::view(0),name);}
  // 3. Rockets side by side, until it is one long opening.
  Toy::selected=Arsenal::Launcher;int opened=0,made=0;const float side=clamp(k.half*1.0f,1,3);
  auto rocket=[&](float z,float x,float y){face(z,x,y);CabinKit06::Mark m={{},2,-1,1};int seat;V p;const bool wall=CabinKit06::target(a,w,m,seat,p)&&m.face<6;const int was=a.impacts;fire();go(30);made+=wall;opened+=wall&&a.impacts>was;};
  for(int i=0;i<6;i++){rocket(mid-2.5f+1.25f*i,1,i&1?.05f:.12f);if(i==1||i==5){face(mid,1,.05f);w.local.x=-.5f;go(1);if(shots){sprintf(name,"holes%d-%d-joined%d",c,shot++,i+1);frame(Flight::view(0),name);}pic("from-outside",{R+8,1.5f,mid+3},{R*.6f,0,mid},.45f);if(i==5){pic("up",{-.2f,k.floor+1.2f,mid+1.4f},{R*.8f,k.floor+1.9f,mid-.8f},.75f);pic("top",{R+3,R+2.5f,mid},{R*.6f,R*.5f,mid},.8f);}}}
  if(only>=0&&opt("--holes-look")){for(int i=0;i<4;i++){pic("look",{R+1.5f,R*.6f,mid-1.5f+i},{0,0,mid-1.5f+i},.8f);go(1);}}
  // 4. The other side, the roof and the floor, and on and on.
  if(!a.snapped)for(int i=0;i<5;i++)rocket(mid-2+1.3f*i,.35f,1.1f);
  pic("roof",{R+6,5,mid+4},{0,0,mid},.45f);{pic("within",{0,k.floor+1.5f,mid+4},{.8f,k.floor+.8f,mid-2},.62f);pic("within-back",{0,k.floor+1.5f,mid-5},{.6f,k.floor+.9f,mid+2},.62f);}
  logline("HOLES %s rockets: %d fired, %d struck, %d openings, snapped %d, %d loose",Flight::name(c),made,opened,a.tears,a.snapped,a.looseCount);
  test(made>=3&&opened==made,"Every rocket does something",c);
  // Many more than there used to be room for, each of them open afterwards.
  int more=0,open=0;for(int i=0;i<70;i++){const float z=k.z0+1.5f+(mid-6-k.z0)*(i%35)/35.f,t=(i/35?2.6f:.5f)+.5f*(i%3);const float r=CabinRush::skin(c,z,t);const V p{cosf(t)*r,sinf(t)*r,z};if(emptySkin(p))continue;++more;wound(p,{.34f,.34f,.30f});open+=emptySkin(p);if(i%8==7)go(1);}go(4);
  logline("HOLES %s and %d more: %d of them open, %d kept",Flight::name(c),more,open,a.tears);test(open==more,"There is always room for another hole",c);
  pic("many",{-R-14,4,mid-14},{0,0,mid-12},.5f);
 }
 if(bad)fail("Dents and holes");logline("MAP HOLES PASS");
}
