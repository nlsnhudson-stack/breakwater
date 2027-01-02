// Some of those who fly have no belt on. Thrown about, they leave their seats; by a hole
// they go out of it. And once it has come down hard, whoever is dead lies still.
// --map --map-belts [--belts=N] [--belts-shots]
static void mapBelts(){
 Flight::Crew::off=true;
 using namespace Flight;namespace P=Aboard;namespace D=Dolls;mapStart();int bad=0;const bool shots=opt("--belts-shots");const int only=option("--belts=",-1);char name[60];
 auto go=[&](int n){while(n--){tick();eventCount=0;}Phys::blend=1;};
 auto test=[&](bool ok,const char* what,int c){if(!ok){++bad;logline("FAIL %s: %s",Flight::name(c),what);}};
 static constexpr int planes_[]={2,7};
 for(int n=0;n<2;n++){const int c=planes_[n];if(only>=0&&only!=n)continue;int shot=0;
  auto start=[&](float high)->State&{user.mode=0;clearWorld();P::clear();HullSkin::clear();D::clearAll();visitStreet();consume();Flight::reset();launch06(0,c,false);auto& a=plane;a.p=streetOrigin+World::middle+V{0,high,0};a.yaw=.6f;a.pitch=a.bank=0;a.v=forward(.6f)*speed(c)*.8f;a.gear=a.gearDown=0;a.throttle=.7f;a.assist=0;return a;};
  const float fl_=cabin[c].floor,z=c==7?0.f:-2.f;
  auto pic=[&](State& a,V from,V to,const char* what){if(!shots)return;const CrashFX::Frame f(a,0);sprintf(name,"belts%d-%d-%s",c,shot++,what);Camera v=look(f(from),f(to));v.tanHalfY=.72f;frame(v,name);};
  // 1. Pushed over the top, hard, and rolled.
  {auto& a=start(1100);Bind use(a);enter(0);a.walkers[0].local={0,fl_,z+12};go(60);P::Load* l=P::of(a);if(!l){test(false,"Nobody aboard",c);continue;}int free=0,all=0;for(int i=0;i<l->n;i++)if(l->r[i].how!=P::Nobody){++all;free+=l->r[i].free;}
   int loose=0,seen=0;const float base=a.p.y;for(int k=0;k<240;k++){a.pilot=0;const float t=k/60.f;a.p.y=base;a.v=forward(a.yaw)*speed(c)*.8f;a.v.y=k<110?-14*t:-26+20*(t-1.83f);a.bank=k>120?.9f*sinf((t-2)*3):0;go(1);int now_=0;for(int i=0;i<l->n;i++)now_+=l->r[i].how==P::Loose;loose=mx(loose,now_);if(k==70||k==110||k==190)pic(a,{0,fl_+1.5f,z+4},{.2f,fl_+1.2f,z-4},"rough");}(void)seen;
   logline("BELTS %s: %d of %d have no belt on; thrown out of their seats in rough air: %d",Flight::name(c),free,all,loose);test(free>all/8&&free<all*2/5,"Some have no belt on",c);test(loose>=6,"They are thrown about",c);
   int belted=0;for(int i=0;i<l->n;i++)belted+=!l->r[i].free&&l->r[i].how==P::Loose;test(!belted,"The others stay strapped in",c);}
  // 2. A hole in the side, high up.
  {auto& a=start(1500);Bind use(a);enter(0);a.walkers[0].local={0,fl_,z+12};go(60);P::Load* l=P::of(a);
   // Beside the row with most people who have no belt on: by a galley there is nobody for it to take.
   float z=c==7?0.f:-2.f;if(c==7){int most=0;for(int i=0;i<l->n;i++){const float at=l->r[i].at.z;if(!l->r[i].free||l->r[i].at.x<1||ab(l->r[i].at.y-fl_)>.5f||ab(at)>.3f*length(c))continue;int near_=0;for(int j=0;j<l->n;j++){const V d=l->r[j].at-l->r[i].at;near_+=l->r[j].free&&l->r[j].how==P::Belted&&ab(d.y)<.5f&&ab(d.z)<1.6f&&l->r[j].at.x>.8f;}if(near_>most)most=near_,z=at;}logline("BELTS hole at %.1f, %d without belts beside it",z,most);}
   const float R=CabinRush::skin(c,z,0);const int was=P::thrownOut;const auto body=a.spar[0];wound({R*.85f,fl_+1.1f,z},{1.1f,1.2f,1.3f});int out=0;for(int k=0;k<360;k++){a.v=forward(a.yaw)*speed(c)*.8f;a.pitch=a.bank=0;a.spar[0]=body;go(1);if(k==12||k==40||k==90)pic(a,{-.4f,fl_+1.6f,z+5},{R*.7f,fl_+1.f,z-.5f},"hole");if(k==20&&shots){const auto q=a.orient();sprintf(name,"belts%d-%d-out",c,shot++);Camera v=look(a.p+q.rotate({R+9,3,z+9}),a.p+q.rotate({R+1,0,z+3}));frame(v,name);}}
   int gone=0,sat=0;for(int i=0;i<l->n;i++){gone+=l->r[i].free&&l->r[i].how==P::Nobody;sat+=!l->r[i].free&&l->r[i].how==P::Belted;}out=P::thrownOut-was;logline("BELTS %s hole: %d went out of it, %d still strapped in, snapped %d",Flight::name(c),out,sat,a.snapped);test(out>=2,"The hole draws some of them out",c);test(sat>l->n/3,"Most stay in their belts",c);(void)gone;}
  // 3. Flown into the ground.
  {auto& a=start(260);Bind use(a);enter(0);a.walkers[0].local={0,fl_,z+10};int hit=-1,k=0;for(;k<900;k++){if(!a.crashed){a.pitch=mx(-.6f,a.pitch-.02f);a.v=forward(a.yaw,a.pitch)*mx(95.f,len(a.v));}else if(hit<0)hit=k;go(1);if(hit>=0&&k>hit+50)break;}
   P::Load* l=P::of(a);if(!l){test(false,"Nobody aboard after it",c);continue;}
   logline("BELTS wreck crush %.2f snapped %d seam %.2f tears %d wings away %d %d walker %d %.2f %.2f %.2f",a.crush,a.snapped,a.seam,a.tears,a.piece[2].away,a.piece[3].away,a.walkers[0].inside,a.walkers[0].local.x,a.walkers[0].local.y,a.walkers[0].local.z);
   {int in_=0;float deep=0;for(int j=2;j<wingEnd;j++)if(a.piece[j].away){LooseAir::Shape s_;LooseAir::build(s_,a.piece[j],j,0);for(int i=0;i<s_.n;i++){V o,v;const float d=insideBody(a,a.piece[j].p+a.piece[j].orient().rotate(s_.pad[i].arm),0,o,v);in_+=d>.35f;deep=mx(deep,d);}}
    logline("BELTS %s wreck: %d places on the loose wings inside the body, %.2f m at most",Flight::name(c),in_,deep);test(in_<3,"No wing lies through the cabin",c);}
   for(int j=1;j<10;j++)if(a.piece[j].away){const V o=a.orient().inverse(a.piece[j].p-a.p);logline("BELTS piece %d away %d at %.1f %.1f %.1f of the body, spans %.2f to %.2f",j,a.piece[j].away,o.x,o.y,o.z,a.piece[j].lo,a.piece[j].hi);}int alive=0,dead=0,flail=0,moving=0;float worst=0;static float was[P::room];
   auto count_=[&]{alive=dead=0;for(int i=0;i<l->n+l->crew;i++){const auto& r=l->r[i];if(r.how==P::Nobody)continue;++(r.hurt?dead:alive);if(r.doll&&D::alive(r.doll)){auto& d=D::doll[r.doll-1];if(d.flail>.05f)++flail;if(r.hurt)worst=mx(worst,d.tone);}}};
   for(int t=0;t<300;t++){go(1);count_();if(t==0||t==40||t==120||t==280)pic(a,{0,fl_+1.6f,z+6},{.1f,fl_+.9f,z-2},"after");}
   if(shots){const auto q=a.orient();for(int i=0;i<3;i++){sprintf(name,"belts%d-%d-wreck",c,shot++);Camera v=look(a.p+Crowd::level(q.x)*(i==1?-30.f:30.f)+V{0,i==2?45.f:14.f,0}+Crowd::level(q.z)*8.f,a.p);v.tanHalfY=.6f;frame(v,name);}}
   // The poses of the dead who have no body of their own must not change with the clock.
   for(int i=0;i<l->n;i++){const auto& r=l->r[i];was[i]=1e9f;if(r.hurt&&!r.doll&&r.how==P::Belted){Figures::Stance g;P::Kit held=0;P::posture(*l,r,i,10.f,g,held);was[i]=g.arm[0]+g.nod*3+g.lean*7+g.bend[1]*11;}}
   for(int i=0;i<l->n;i++)if(was[i]<1e8f){Figures::Stance g;P::Kit held=0;P::posture(*l,l->r[i],i,10.7f,g,held);moving+=ab(g.arm[0]+g.nod*3+g.lean*7+g.bend[1]*11-was[i])>1e-4f;}
   logline("BELTS %s into the ground at %.0f m/s: %d dead, %d alive; %d arms thrown about afterwards, dead at most %.2f stiff, %d of the dead still moving",Flight::name(c),a.startSpeed,dead,alive,flail,worst,moving);test(hit>=0&&dead>alive*3,"A big crash kills",c);test(!flail&&worst<.2f&&!moving,"The dead lie still",c);}
 }
 if(bad)fail("Belts");logline("MAP BELTS PASS");
}
