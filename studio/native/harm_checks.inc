// How an aircraft flies with holes in it. Hands off for six seconds, then a hard
// pull. --map --map-harm [--harm=N] [--harm-shots]
static void mapHarm(){
 using namespace Flight;mapStart();const V over=streetOrigin+World::middle+V{0,700,0};int bad=0;const int only=option("--harm=",-1);const bool shots=opt("--harm-shots");char name[60];
 struct Run {float turn,roll,drop,shake,v,g,weak;int tears,snapped,crashed;};
 // kind 0 whole, 1 right side, 2 left side, 3 both sides behind the wing, 4 top and both sides
 auto run=[&](int c,int kind,float throttle,bool pull,int ticks,const char* what){
  Run r{};user.mode=0;clearWorld();visitStreet();consume();launch06(0,c,false);auto& a=plane;a.p=over;a.yaw=.6f;a.pitch=a.bank=0;a.v=forward(.6f)*speed(c);a.gear=a.gearDown=0;a.throttle=throttle;a.assist=0;for(int k=0;k<20;k++){tick();eventCount=0;}
  const float R=fleet[c].spec.radius,z=.17f*length(c);Bind use(a);auto hole=[&](float mid_,float at){for(int e=R>3?-1:0;e<=(R>3?1:0);e++){const float t=mid_+e*.42f;const float q=CabinRush::skin(c,at,t);const V m{cosf(t)*q,sinf(t)*q,at};Arsenal::explode(a.p+a.orient().rotate(m*1.02f),a.orient().rotate(-norm(V{m.x,m.y,0})),3.5f,1);for(int k=0;k<3;k++){tick();eventCount=0;}}};
  if(kind==1)hole(.1f,-.08f*length(c));if(kind==2)hole(3.04f,-.08f*length(c));if(kind>=3){hole(.2f,z);hole(2.94f,z);}if(kind==4)hole(1.57f,z);
  const float y=a.p.y;float roll=0,yaw=a.yaw,turn=0,last=a.rollRate;for(int k=0;k<ticks;k++){a.pitchStick=pull&&k>30?1.f:0.f;if(a.p.y>1150)a.p.y-=200;const float w=a.yaw;tick();eventCount=0;float d=a.yaw-w;d-=6.2831853f*fl(d/6.2831853f+.5f);turn+=d;roll=ab(a.bank)>ab(roll)?a.bank:roll;r.shake=mx(r.shake,k>30?ab(a.rollRate-last):0);last=a.rollRate;r.g=mx(r.g,harmOf(a).g);if(shots&&k==ticks/2){const auto q=a.orient();Camera v=look(a.p+q.rotate(V{14+R*3,6+R,z+16}),a.p+q.rotate(V{0,0,z-3}));sprintf(name,"harm%d-%s",c,what);frame(v,name);}if(a.crashed)break;}
  (void)yaw;for(int i=0;i<a.tears&&i<4;i++)logline("HARM   hole %d at %.2f %.2f %.2f half %.2f %.2f %.2f",i,a.hole[i].p.x,a.hole[i].p.y,a.hole[i].p.z,a.hole[i].h.x,a.hole[i].h.y,a.hole[i].h.z);const auto& h=harmOf(a);r.turn=turn*57.3f;r.roll=roll*57.3f;r.drop=y-a.p.y;r.v=len(a.v)/speed(c);r.weak=h.weak;r.tears=a.tears;r.snapped=a.snapped;r.crashed=a.crashed;
  logline("HARM %-13s %-12s turned %.0f rolled %.0f dropped %.0f shook %.3f at %.2f of cruise, %.1f g, strength %.2f, holes %d, tail off %d, crashed %d",Flight::name(c),what,r.turn,r.roll,r.drop,r.shake,r.v,r.g,r.weak,r.tears,r.snapped,r.crashed);return r;};
 auto test=[&](bool ok,const char* what,int c){if(!ok){++bad;logline("FAIL %s: %s",Flight::name(c),what);}};
 for(int c=0;c<count;c++)if(offered(c)&&!single[c]&&(only<0||only==c)){
  const Run w=run(c,0,.8f,false,360,"whole"),r=run(c,1,.8f,false,360,"right"),l=run(c,2,.8f,false,360,"left"),b=run(c,3,.8f,false,360,"both"),p=run(c,0,.8f,true,240,"whole-pull"),q=run(c,3,.8f,true,240,"both-pull"),t=run(c,4,.8f,true,240,"three-pull"),f=run(c,3,1.f,false,900,"both-fast"),s=run(c,3,.35f,false,900,"both-slow");
  test(ab(w.turn)<2&&ab(w.roll)<2&&w.shake<.01f&&!w.crashed,"Whole, it flies straight and still",c);
  test(r.turn>w.turn+4&&l.turn<w.turn-4,"A hole drags on its own side",c);test(ab(b.turn)<ab(r.turn)*.6f,"One on each side cancel out",c);test(b.shake>.004f,"It shakes",c);
  test(!p.crashed&&p.tears==0,"A sound one takes a hard pull",c);test(q.tears>(fleet[c].spec.radius>3?6:2)||q.snapped,"A weak one tears when it is pulled",c);test(t.snapped||t.crashed,"One that is nearly cut through loses its tail",c);
  test(f.tears>s.tears||f.snapped,"Flying fast tears it further",c);test(!s.snapped,"Flown gently it holds",c);
 }
 if(bad)fail("How damage changes the way an aircraft flies");logline("MAP HARM PASS");
}
