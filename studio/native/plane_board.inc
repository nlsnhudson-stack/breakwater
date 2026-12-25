// From outside. The nearest standing aircraft whose door or steps are in reach.
struct DoorFind {int kind,index;}; // 0 none, 1 plane or second, 2 standing about
static DoorFind doorFrom(V eye){
 DoorFind best={};float nearest=2.6f;if(!ownFleet)return best;
 auto test=[&](const State& a,int kind,int index){
  auto& d=doorway[a.model];if(!a.exists||!d.kind||a.crashed||a.snapped||!a.grounded||len(a.v)>2.f||len(a.p-eye)>length(a.model))return;
  V p=a.orient().inverse(eye-V{0,1.68f,0}-a.p);if(p.x>-.4f)return;
  // To the line from the sill to the foot of the steps, in plan.
  float x=clamp(-p.x,d.edge,d.edge+d.run),r=len(V{-p.x-x,0,mx(0,ab(p.z-d.z)-d.half)});
  if(p.y>d.sill+1||p.y<-fleet[a.model].spec.height-1.5f||r>=nearest)return;
  nearest=r;best={kind,index};
 };
 for(int i=0;i<2;i++)test(i?second:plane,1,i);
 for(int i=0;i<book.count;i++)test(book.retired[i],2,i);
 return best;
}
static bool doorInReach(const User& u){return mapMode&&u.mode==1&&doorFrom(u.eye).kind!=0;}
static State& doorPlane(DoorFind f){return f.kind==1?(f.index?second:plane):book.retired[f.index];}
// The aircraft becomes the player's own, standing, with nobody at the controls.
static bool takePlane(DoorFind f,int who){
 if(f.kind==2){if(!take(who,f.index))return false;f={1,0};}
 State& a=doorPlane(f);Bind use(a);if(a.walkers[1-who].inside==0&&a.pilot==0)a.braking=1;
 alight();watching=passengerCar=false;return enter(who,true);
}
static bool boardDoor(const User& u){
 if(!mapMode||replay||u.mode!=1)return false;
 auto f=doorFrom(u.eye);if(!f.kind)return false;
 if(!doorPlane(f).door){moveDoor(doorPlane(f));return true;}
 if(doorPlane(f).swing<.97f)return true;
 if(!takePlane(f,0))return false;
 auto& a=*aboard(0);Bind use(a);auto& s=a.walkers[0];auto& d=doorway[a.model];
 s.local={0,cabin[a.model].floor,d.z};s.yaw=1.5707963f;s.pitch=0;s.outside=0;s.support=1;user.eye=a.p+a.orient().rotate(localEyes(s));
 notice("Aboard    /    V   Take the controls    E   Door");return true;
}
// Walking up to the foot of the steps carries on up them.
static void climbSteps(const User& u,float ahead){
 if(!mapMode||replay||u.mode!=1||!u.grounded||ahead<=0||aboard(0))return;
 auto f=doorFrom(u.eye);if(!f.kind)return;
 const State& a=doorPlane(f);auto& d=doorway[a.model];if(d.kind!=1||!stepsDown(a))return;
 auto q=a.orient();V p=q.inverse(u.eye-V{0,1.68f,0}-a.p);
 float out=-p.x-d.edge;if(ab(p.z-d.z)>d.half-.06f||out>d.run+.02f||out<d.run-.5f||q.inverse(forward(u.yaw)).x<.25f)return;
 if(ab(p.y+fleet[a.model].spec.height)>.6f)return;
 const float yaw=u.yaw,pitch=u.pitch;if(!takePlane(f,0))return;
 auto& b=*aboard(0);Bind use(b);auto& s=b.walkers[0];s.local={p.x,stepsAt(b,p),p.z};s.yaw=yaw-b.yaw;s.pitch=pitch;s.outside=1;s.support=1;
 user.eye=b.p+b.orient().rotate(localEyes(s));
}
