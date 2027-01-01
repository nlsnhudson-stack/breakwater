// The tail comes off with somebody standing in it. They go with it, all the way down,
// can walk about in it, get out at the torn end and climb back in; and somebody who
// was ahead of the break stays with the front. --map --map-tail [--tail=N] [--tail-shots]
static void mapTail(){
 using namespace Flight;mapStart();int failed=0;const bool shots=opt("--tail-shots");const int only=option("--tail=",-1);char name[60];
 auto go=[&](int n){while(n--){if(user.mode==1&&!Flight::aboard(0))travel(1/60.f,0,0,false,false);tick();eventCount=0;}Phys::blend=1;};
 static constexpr struct {const char* name;int model;float along,high,bank;bool behind,two;} cases[]={{"A320 tail",2,.45f,230,0,true,false},{"A320 front",2,.45f,230,0,false,false},{"A320 rolled",2,.35f,260,1.9f,true,false},{"A380 tail",7,.40f,300,0,true,false},{"A380 stairs",7,.62f,260,.6f,true,false},{"Gulfstream tail",1,.45f,220,0,true,false},{"Concorde tail",6,.50f,240,-.7f,true,false},{"A320 one in each",2,.45f,230,.3f,true,true},{"A320 low",2,.45f,14,0,true,false}};
 for(int c=0;c<int(sizeof cases/sizeof *cases);c++){
  if(only>=0&&c!=only)continue;const auto& e=cases[c];user.mode=0;clearWorld();Aboard::clear();HullSkin::clear();Dolls::clearAll();visitStreet();consume();Flight::reset();split=e.two;launch06(0,e.model,false);auto& a=plane;Bind use(a);const int m=e.model;
  a.p.y+=e.high;a.grounded=0;a.gear=a.gearDown=0;a.assist=0;a.v=forward(a.yaw,0)*(speed(m)*.7f);a.throttle=.5f;go(2);
  bool good=enter(0);if(!good)logline("TAIL %d nobody could go aboard",c);if(e.two)good&=enter(1);go(1);const auto& k=cabin[m];const float seam=mx(k.z0+(cabinEnd[m]-k.z0)*e.along,length(m)*.06f),room=cabinEnd[m]-seam;auto& s=a.walkers[0];
  a.bank=e.bank;const float z_=e.behind?seam+mn(room*.5f,5.f):seam-4;s.local={0,k.floor,z_};if(ab(e.bank)>1)s.local=V{0,k.floor+k.ceiling*.5f,z_}-stanceUp(a,0)*.85f;if(e.two)a.walkers[1].local={0,k.floor,seam-3};s.yaw=0;go(20);auto snap=[&](const char* n){if(!shots)return;sprintf(name,"tail%d-%s",c,n);Camera v=Flight::view(0);frame(v,name);};
  snap("before");HullSkin::sever(a,seam);
  if(c==0){
   State separated=a;
   separated.piece[1].p+=V{0,0,100};
   int spans=0;float total=0;
   CabinRush::rail(separated,{0,k.floor,seam-1},{0,k.floor,seam+1},[&](V first,V last){
    ++spans;total+=len(last-first);
   });
   if(spans!=2||ab(total-2)>.01f){logline("FAIL F069 split rail spans %d length %.2f",spans,total);good=false;}
  }
  if(!s.inside){logline("TAIL %d was not aboard when it broke",c);good=false;}logline("TAIL %d broke at %.2f of %.2f to %.2f, standing at %.2f %.2f %.2f, snapped %d away %d",c,a.seam,k.z0,cabinEnd[m],s.local.x,s.local.y,s.local.z,a.snapped,a.piece[1].away);
  int with=0,air=0,hit=-1,held=0;V before=a.piece[1].v;int under=0,far_=0,jumps=0,ticks=0,exits=0;float worst=0,step=0;V last=user.eye;bool landed=false;
  for(int t=0;t<2600;t++){
   go(1);{const V now_=e.behind?a.piece[1].v:a.v;if(t>2&&hit<0&&len(now_-before)>1.5f)hit=t;before=now_;}held+=hands[0].on;if(t==25)snap("off");if(t==70)snap("falling");if(t==25&&shots){const V to=a.piece[1].p;sprintf(name,"tail%d-out",c);frame(look(to+a.orient().rotate({26,7,4}),to),name);}
   if(!s.inside){if(!exits)logline("TAIL %d left it after %d (hit %d, held on %d) at %.2f %.2f %.2f, tail speed %.1f",c,t,hit,held,s.local.x,s.local.y,s.local.z,len(a.piece[1].v));exits=1;break;}
   const int part=pieceOf(a,0);const V v=part?a.piece[part].v:a.v;const CrashFX::Frame f(a,part);const V in=f.q.inverse(user.eye-f.offset);float lo,hi;reachOf(a,part,lo,hi);
   ++ticks;with+=(part!=0)==e.behind;if(in.z<lo-1.6f||in.z>hi+1.6f||in.x*in.x+in.y*in.y>k.half*k.half*1.5f)++far_;
   const float moved=len(user.eye-last-v/60.f);step=mx(step,moved);if(moved>.8f&&t>1)++jumps;last=user.eye;float l=-1000;if(Safety::buried(user.eye-V{0,1.68f,0},l)&&l-user.eye.y>2.5f){++under;worst=mx(worst,l-user.eye.y);}
   if(len(v)>8)++air;if(t>60&&len(v)<.25f&&len(a.piece[part?part:1].omega)<.1f){landed=true;break;}
  }
  if(!landed&&!exits)logline("TAIL %d still going: %.2f m/s turning %.2f, %.1f over the ground",c,len(a.piece[1].v),len(a.piece[1].omega),a.piece[1].p.y-floorY(a.piece[1].p,300));
  snap("down");if(shots){const V to=a.piece[1].p;sprintf(name,"tail%d-lying",c);frame(look(to+V{17,9,13},to),name);}
  if(only>=0&&s.inside)logline("TAIL   lying with up %.2f %.2f %.2f, at %.2f %.2f %.2f",stanceUp(a,0).x,stanceUp(a,0).y,stanceUp(a,0).z,s.local.x,s.local.y,s.local.z);
  // Where they are thrown about they may be thrown out of the open end. Otherwise: a walk, and out.
  int walked=0;bool out=!s.inside,back=false,kicked=false;const int part=pieceOf(a,0);const float z0=s.local.z;
  if(s.inside&&e.behind){
   V w;for(int j=0;j<16&&!kicked;j++){InPiece in(a,part);s.yaw=j*.3927f;s.pitch=0;kicked=wallFaced(a,s,w);}
   for(int j=0;j<700&&s.inside;j++){{InPiece in(a,part);const V up=stanceUp(a,0),f=aheadOf(up),r=cross(f,up),to{clamp(-s.local.x*1.4f,-1,1),0,(j/60)%3==2?-.15f:-1.f};s.yaw=atan2f(dot(to,r),dot(to,f));}s.pitch=0;walk(0,1,0,0,0);if(j%70==50)s.jump=1;tellShell=only>=0&&j==640;go(1);if(only>=0&&j%60==0)logline("TAIL   walk %d at %.2f %.2f %.2f",j,s.local.x,s.local.y,s.local.z);walked=mx(walked,int(10*ab(s.local.z-z0)));}
   out=!s.inside;go(40);if(out&&user.mode==1&&canClimbIn(user)&&crawlIn(user,0)){go(50);back=s.inside;snap("in");}
  }
  const bool rode=e.behind?(ticks&&with==ticks):with==ticks;good=good&&rode&&(!exits||(hit>0&&ticks>=hit))&&!under&&far_<4&&jumps<3&&(e.behind?(exits||(landed&&out)):true)&&(!e.two||a.walkers[1].inside==0||pieceOf(a,1)==0);failed+=!good;
  logline("TAIL %d %-17s %s rode it %d of %d ticks, landed %d, thrown out %d, biggest step %.2f m (%d jumps), out of the shell %d, under the ground %d %.1f, wall to kick %d, walked %.1f m, out %d, back in %d",c,e.name,good?"PASS":"FAIL",with,ticks,landed,exits,step,jumps,far_,under,worst,kicked,walked*.1f,out,back);
 }
 split=false;if(failed)fail("Riding the tail");logline("MAP TAIL PASS");
}
