// A hole in the air with people beside it: some catch at the edge on the way out, hang there
// and slip off, and some of those meet the wing. --map --map-cling [--cling=N] [--cling-shots]
static void mapCling(){
 Flight::Crew::off=true;
 using namespace Flight;namespace P=Aboard;namespace D=Dolls;mapStart();int bad=0;const bool shots=opt("--cling-shots");const int only=option("--cling=",-1);char name[60];
 auto test=[&](bool ok,const char* what,int c){if(!ok){++bad;logline("FAIL %s: %s",Flight::name(c),what);}};auto go=[&](int n){while(n--){tick();eventCount=0;}Phys::blend=1;};
 for(int c=0;c<count;c++)if(offered(c)&&chairs[c].n>=20&&(only<0||only==c)){
  P::clung=P::winged=P::slipped=P::lostHold=0;P::clingGap=P::clingLongest=0;Dolls::longGap=0;float jump=0,stuckIn=0;int held=0,wing=0,most_=0,shot=0;double slow=0;
  for(int e=0;e<3;e++){
   user.mode=0;clearWorld();P::clear();HullSkin::clear();D::clearAll();visitStreet();consume();Flight::reset();launch06(0,c,false);auto& a=plane;Bind use(a);a.p=streetOrigin+World::middle+V{0,700,0};a.yaw=.6f;a.pitch=a.bank=0;a.v=forward(.6f)*(e==1?55.f:speed(c)*.8f);a.gear=a.gearDown=0;a.throttle=.6f;a.assist=0;go(4);enter(0);auto& s=a.walkers[0];const float fl_=cabin[c].floor;s.local={0,fl_,cabinEnd[c]-3};go(20);P::Load* l=P::of(a);if(!l){++bad;continue;}
   const float z=(e==2?.17f:-.20f)*length(c),t=atan2f(fl_+1.f,fleet[c].spec.radius*.9f),R=CabinRush::skin(c,z,t);const V m{cosf(t)*R,sinf(t)*R,z};
   Arsenal::explode(a.p+a.orient().rotate(m*1.02f),a.orient().rotate(-norm(V{m.x,m.y,0})),3.5f,1);
   static V was[P::room];static B how[P::room];for(auto& x:how)x=0;
   for(int k=0;k<1150;k++){const double t0=now();go(1);slow=mx(slow,1000*(now()-t0));if(a.crashed)break;int n=0,first=-1;
    for(int i=0;i<l->n+l->crew;i++){auto& r=l->r[i];if(!r.away||!r.doll){how[i]=0;continue;}++n;if(first<0||r.away==P::OnWing)first=i;const V p=l->part[0].q.inverse(D::doll[r.doll-1].p[1]);if(how[i])jump=mx(jump,len(p-was[i]));was[i]=p;how[i]=r.away;held+=r.away==P::OnRim;wing+=r.away==P::OnWing;const float in=CabinRush::skin(c,p.z,atan2f(p.y,p.x))-__builtin_sqrtf(p.x*p.x+p.y*p.y);if(r.away!=P::Blown&&!emptySkin(p))stuckIn=mx(stuckIn,in);}
    most_=n>most_?n:most_;
    if(shots&&first>=0&&(k==25||k==60||k==110||(how[first]==P::OnWing&&k%25==0))&&shot<14){const auto q=a.orient();const V at=was[first],side=norm(V{at.x,0,0});Camera v=look(a.p+q.rotate(at+side*5.5f+V{0,1.4f,-3.2f}),a.p+q.rotate(at+V{0,0,.8f}));v.right=norm(cross(v.dir,q.y));v.up=norm(cross(v.right,v.dir));v.tanHalfY=.60f;for(int z_=0;z_<4;z_++)render(v,false,0,0);sprintf(name,"cling%d-%d",c,shot++);frame(v,name);logline("CLING shot %s at %d: %d outside, kind %d",name,k,n,int(how[first]));}}
   int left=0;for(int i=0;i<l->n+l->crew;i++)left+=l->r[i].away!=0;test(left==0||a.crashed,"Everybody lets go in the end",c);}
  logline("CLING %s: %d caught the edge, %d met the wing, %d lost one hand first, %d let go, at most %d at once; %.1f and %.1f person-seconds on edge and wing, longest %.1f s, hand off by %.2f m, joints open %.3f m, biggest step %.2f m, %.2f m into the hull, slowest tick %.1f ms",Flight::name(c),P::clung,P::winged,P::slipped,P::lostHold,most_,held/60.f,wing/60.f,P::clingLongest,P::clingGap,Dolls::longGap,jump,stuckIn,slow);
  test(P::clung>=3,"Some of them catch hold",c);test(P::clingLongest>1.2f,"And hang there for a while",c);test(P::clingGap<.45f,"Their hands stay on it",c);test(Dolls::longGap<.06f,"Their arms stay in their joints",c);test(jump<1.4f,"Nobody leaps about",c);test(stuckIn<.45f,"Nobody hangs inside the skin",c);
 }
 if(bad)fail("People do not hang on as they go out");logline("MAP CLING PASS");
}
