// What is not bolted down in a cabin: bags, cups, the trolley, the masks. It stays
// put in level flight, falls to whatever is lowest, comes to rest there, and goes
// out through a hole. --map --map-things [--things=N] [--things-only=K] [--things-shots]
static void mapThings(){
 Flight::Crew::off=true;
 using namespace Flight;namespace P=Aboard;namespace D=Dolls;mapStart();int bad=0;const bool shots=opt("--things-shots");const int only=option("--things=",-1),one_=option("--things-only=",-1);char name[60];
 static const char* kinds[]={"level","on its side","upside down","hole","dive","rough"};
 auto test=[&](bool ok,const char* what,int c){if(!ok){++bad;logline("FAIL %s: %s",Flight::name(c),what);}};auto go=[&](int n){while(n--){tick();eventCount=0;}Phys::blend=1;};
 for(int c=0;c<count;c++)if(offered(c)&&chairs[c].n>=20&&(only<0||only==c))for(int e=0;e<6;e++)if(one_<0||one_==e){
  user.mode=0;clearWorld();P::clear();HullSkin::clear();D::clearAll();visitStreet();consume();Flight::reset();launch06(0,c,false);auto& a=plane;Bind use(a);if(P::things)memset((void*)P::things,0,sizeof(P::Thing)*P::thingsMost);
  a.p=streetOrigin+World::middle+V{0,900,0};a.yaw=.6f;a.pitch=a.bank=0;a.v=forward(.6f)*speed(c)*.8f;a.gear=a.gearDown=0;a.throttle=.6f;a.assist=0;go(4);enter(0);auto& s=a.walkers[0];const float fl_=cabin[c].floor,mid=cabin[c].z0+(cabinEnd[c]-cabin[c].z0)*.45f;s.local={0,fl_,mid};go(20);P::Load* l=P::of(a);if(!l){++bad;continue;}
  int shot=0,out=0,off=0;float fastest=0,step=0;double slow=0;const int ticks=e==0?300:e==3?420:e==4?800:600;int bags=0;float cart=0;
  for(int k=0;k<ticks;k++){
   const float want=e==1?1.45f:e==2?3.14159f:0;if(e==1||e==2){a.pilot=0;{float off=(k<380?want:0)-a.bank;off-=6.2831853f*fl(off/6.2831853f+.5f);a.bank+=clamp(off,-.03f,.03f);a.rollRate=0;}a.pitch=0;a.v=forward(a.yaw)*speed(c)*.8f;a.p.y=mx(a.p.y,streetOrigin.y+700);}
   if(e==4){a.pilot=0;a.bank=0;a.pitch+=clamp((k<330?-.6f:.25f)-a.pitch,-.003f,.004f);a.v=forward(a.yaw,a.pitch)*speed(c)*.8f;a.p.y=mx(a.p.y,streetOrigin.y+500);}if(e==5){a.pitch=.05f*sinf(k*.09f);a.v=forward(a.yaw,a.pitch)*speed(c)*.8f;}
   if(e==3&&k==20){const float z=mid-3.5f,r=CabinRush::skin(c,z,.35f);const V m{cosf(.35f)*r,sinf(.35f)*r,z};Arsenal::explode(a.p+a.orient().rotate(m*1.02f),a.orient().rotate(-norm(V{m.x,m.y,0})),3.5f,1);}
   const double t0=now();go(1);slow=mx(float(slow),float(1000*(now()-t0)));
   for(int i=0;i<P::thingsMost;i++){auto& t=P::things[i];if(!t.used)continue;if(t.away){out+=t.age<.02f;continue;}if(!(len(t.p)<200)){test(false,"Something is nowhere",c);t.used=false;continue;}fastest=mx(fastest,len(t.v));const float r=__builtin_sqrtf(t.p.x*t.p.x+t.p.y*t.p.y);off+=!a.tears&&(t.p.y<t.deck-.1f||r>wallAt(a,t.p)+.15f);if(t.kind==Trolley&&one_>=0&&k%40==0)logline("THINGS   trolley %d at %.2f %.2f %.2f going %.2f %.2f %.2f, up %.2f along %.2f, pull %.1f %.1f %.1f",k,t.p.x,t.p.y,t.p.z,t.v.x,t.v.y,t.v.z,t.q.y.y,t.q.z.x,l->part[0].pull.x,l->part[0].pull.y,l->part[0].pull.z);if(t.kind==Trolley)cart=mx(cart,ab(t.p.z-l->cart.z));}
   if(shots&&(k+1)%(ticks/5)==0){const auto q=a.orient();for(int v=0;v<3;v++){const V from=v==0?V{0,fl_+1.5f,mid+2.f}:v==1?V{0,fl_+1.45f,mid+1}:V{0,fl_+1.5f,cabinEnd[c]-4.5f},to=v==0?V{.1f,fl_+.75f,mid-3}:v==1?V{.8f,fl_+1.55f,mid-.6f}:V{0,fl_+.6f,cabinEnd[c]};Camera m=look(a.p+q.rotate(from),a.p+q.rotate(to));m.right=norm(cross(m.dir,q.y));m.up=norm(cross(m.right,m.dir));m.tanHalfY=.62f;sprintf(name,"things%d-%d-%d%c",c,e,shot,'a'+v);frame(m,name);}++shot;}
  }
  int in=0,rest=0;for(int i=0;i<P::thingsMost;i++){auto& t=P::things[i];if(!t.used||t.away)continue;++in;rest+=t.quiet>20||len(t.v)<.25f;bags+=t.kind>=RedCase&&t.kind<Trolley;}int opened=0;for(int k=0;k<lockerN[c];k++)opened+=l->open[k]==1;
  logline("THINGS %s %s: %d loose inside (%d bags), %d lie still, %d gone out, lockers open %d of %d, trolley %.1f m from its place, masks %d, fastest %.1f, outside the walls %d, tears %d, hole %.2f m2, worst step %.1f ms",Flight::name(c),kinds[e],in,bags,rest,out,opened,lockerN[c],cart,l->masks?1:0,fastest,off,a.tears,airOf(a)?airOf(a)->area:0,slow);(void)step;
  if(e==0)test(!in&&!opened&&l->trolley==1&&!l->masks,"Nothing comes loose in level flight",c);if(e==1||e==2)test(in>10&&bags>2,"Bags and cups fall about",c);if(e==3)test(out>5&&l->masks,"The air takes things out, and the masks drop",c);if(e==4)test(cart>2,"The trolley runs down the aisle",c);test(off<30,"It stays between the walls",c);if(in>8&&(e==1||e==2||e==4))test(rest*10>=in*8,"It comes to rest",c);
 }
 if(bad)fail("Loose things in a cabin");logline("MAP THINGS PASS");
}
