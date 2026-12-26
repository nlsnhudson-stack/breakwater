// A train off its rails. Where a rail is gone the first carriage to reach it at
// speed leaves the line, and those behind push it on. Each then slides on its
// own wheels or its side, still pinned to its neighbours until the coupling
// parts, falls where there is no ground, and goes through what is in the way.
//
// While a carriage is off the line its record holds: speed and cruise, along
// and across; dwell, how fast it turns; panic, how far it leans over (the right
// side up is positive); stride, how fast it goes over; the height of its nose
// in dir.y, and the speed it falls at in the damage record.
namespace Rail {
constexpr float inertia=27,tall=1.45f,sill=.72f; // over its weight; middle height; half the gauge
struct Hull {V p,f,r,v;float w,l,wide,roll;bool off;};
static V flatten(V f){f.y=0;return norm(f);}
static Actors::State& carAt(int k,int i){return Actors::states[Actors::nRoad+slots[k][i]];}
static int facing(int k,int i){return i&&i+1==int(World::trains[k].cars)?-1:1;}
static bool standing(V p,V h){bool found=false;query(p,h,[&](int i){auto& b=boxes[i];if(!found&&!removed[i]&&ab(b.p.x-p.x)<b.s.x*.5f+h.x&&ab(b.p.y-p.y)<b.s.y*.5f+h.y&&ab(b.p.z-p.z)<b.s.z*.5f+h.z)found=true;});return found;}
// Are both rails there, with something under them?
static bool railed(int k,float s){
 auto& l=lineOf(k);if(!l.closed&&(s<.2f||s>l.length-.2f))return false;const V p=at(l,s);
 if(Terrain::snapped(p,.8f)){const V f=flatten(at(l,s+.4f)-at(l,s-.4f)),r={-f.z,0,f.x};if(Terrain::snapped(p+r*.72f,.12f)||Terrain::snapped(p-r*.72f,.12f))return false;}
 return groundY(p+V{0,.5f,0},1.7f)>p.y-1.15f;
}
static bool adrift(int k){for(U i=0;i<World::trains[k].cars;i++)if(!carAt(k,int(i)).committed)return true;return false;}
bool lost(int id){const int s=id-Actors::nRoad;return mapMode&&s>=0&&s<merseySlots&&mine(WorldTraffic::role[s])&&!Actors::states[id].committed;}
static float leaning(int id){return lost(id)?Actors::states[id].panic:0.f;}
// Which way it lies: forward, up and to its right.
Phys::Basis lying(int id){
 auto& a=Actors::states[id];const float up=clamp(a.dir.y,-1,1),flat=__builtin_sqrtf(1-up*up),c=cosf(a.panic),s=sinf(a.panic);const V f=flatten(a.dir),r={-f.z,0,f.x},x={f.x*flat,up,f.z*flat},y={-f.x*up,flat,-f.z*up};
 return {x,y*c-r*s,r*c+y*s};
}
// Off the line it goes, with a nudge to one side.
static void derail(int k,int i,float speed,float kick){
 auto& a=carAt(k,i);if(!a.committed)return;const int id=Actors::nRoad+slots[k][i];hush(slots[k][i]);
 if(!i)halted[k]=speed;a.committed=false;a.speed=speed*float(dirOf(carAt(k,0).bay)*facing(k,i));a.cruise=kick;a.dwell=kick*.16f*(a.speed<0?-1.f:1.f);a.panic=a.stride=a.check=0;a.moving=true;a.brake=true;
 auto& d=Actors::dents[id];d.drop=0;d.check=false;
 if(speed>4){Audio::cue(Audio::Tear,a.p,.9f);Audio::streetCarImpact(a.p,speed*.5f,speed,4u,8);if(mapMode)Crowd::alarm(a.p,70,2);}
}
// What a hit does to a carriage: small ones leave it running, a heavy one low down throws it off.
bool struckBy(int id,V q,float strength){
 const int s=id-Actors::nRoad;if(!mapMode||s<0||s>=merseySlots||!mine(WorldTraffic::role[s]))return false;auto& a=Actors::states[id];if(!a.committed)return true;
 const int n=Role-WorldTraffic::role[s],k=n/longest,i=n%longest;if(k>=count)return true;
 if(strength>3.4f&&q.y<2.1f)derail(k,i,ab(a.speed),(q.z>0?-1.f:1.f)*mn(3.f,.5f*strength));else if(strength>1.2f)carAt(k,0).hold=mx(carAt(k,0).hold,Actors::clockTime+9);
 return true;
}
static Hull hullOf(int k,int i,float run){
 auto& a=carAt(k,i);auto& plan=Coach::Street::plan(merseyFirst+slots[k][i]);Hull h;h.p=a.p;h.f=flatten(a.dir);h.r={-h.f.z,0,h.f.x};h.l=plan.l;h.wide=plan.w;h.off=!a.committed;h.roll=h.off?a.panic:0;
 if(h.off){h.v=h.f*a.speed+h.r*a.cruise;h.w=a.dwell;}else{h.v=h.f*(run*float(dirOf(carAt(k,0).bay)*facing(k,i)));h.w=0;}return h;
}
static V speedAt(const Hull& h,V arm){return h.v+(h.r*dot(arm,h.f)-h.f*dot(arm,h.r))*h.w;}
static void shove(Hull& h,V arm,V j){h.v+=j;h.w+=(dot(arm,h.f)*dot(j,h.r)-dot(arm,h.r)*dot(j,h.f))/inertia;}
// The ground for one end, from what it stands on now.
static float bedAt(V p,float from){const float y=groundY({p.x,from+.75f,p.z},60);return y;}
// Below ground the tunnel holds it: there is only earth on the other side.
static V nearLine(const World::RailLine& l,V p,float& s){float best=1e9f;V q{};const float from=s;for(int n=-24;n<=24;n++){const float u=from+n*2.f;const V c=at(l,u),d=p-c;const float m=d.x*d.x+d.z*d.z;if(m<best){best=m;q=c;s=u;}}const V c=at(l,s-1),g=flatten(at(l,s+1)-c);return c+g*dot(p-c,g)+V{0,q.y-c.y,0};}
static float bored(const World::RailLine& l,float s,V& p,V& v,float& w,V f,float long_){
 float floor_=-1e9f;for(int e=-1;e<2;e+=2){const V arm=f*(e*(long_-1));float u=s;const V c=nearLine(l,p+arm,u);if(c.y>-3||p.y>c.y+4||p.y<c.y-4)continue;floor_=c.y-.35f;V d=p+arm-c;d.y=0;const float m=len(d);if(m<1.5f)continue;d=d/m;p-=d*((m-1.5f)*.5f);const float out=dot(v,d);if(out>0)v-=d*(out*.6f);w-=dot(d,V{-f.z,0,f.x})*e*mn(.12f,(m-1.5f)*.10f);}
 return floor_;
}
static int strikes; // how much one tick may break
// Everything a moving carriage meets.
static void plough(int k,int i,Hull& h,float dt){
 const float v=len(h.v);if(v<.6f&&ab(h.w)<.1f)return;const int id=Actors::nRoad+slots[k][i];const float s_=sinf(h.roll),c_=cosf(h.roll);const float mid=-tall*s_,half=h.wide*ab(c_)+1.45f*ab(s_),foot=h.p.y+(ab(h.roll)>.5f?.0f:.35f);
 for(int n=0;n<10;n++){
  const float x=h.l*(.5f*float(n%5)-1),z=mid+(n<5?half:-half);const V arm=h.f*x+h.r*z,vp=speedAt(h,arm);const float u=len(vp);if(u<.5f)continue;
  const V go=vp/u;const bool side=dot(go,h.r)*(n<5?1.f:-1.f)>.12f,end=(n%5==0&&dot(go,h.f)<-.2f)||(n%5==4&&dot(go,h.f)>.2f);if(!side&&!end)continue;
  const V at_=h.p+arm+go*.25f,box=V{at_.x,foot+1.05f,at_.z},r={.30f,.62f,.30f};const bool fixed=standing(box,r)&&barred(box,r),loose=!fixed&&Phys::overlap(box,r);if(!fixed&&!loose)continue;
  // A corner that catches a wall running alongside only scrapes.
  const V nose{h.p.x+h.f.x*(x>0?h.l+.3f:-h.l-.3f)+h.r.x*mid,box.y,h.p.z+h.f.z*(x>0?h.l+.3f:-h.l-.3f)+h.r.z*mid};const bool glance=fixed&&(side&&!end||(end&&!standing(nose,{.5f,.6f,.5f})));
  if(u<1.5f){if(fixed){shove(h,arm,-vp*.35f);}continue;}
  float loss=fixed?.010f:.006f;
  if(strikes>0&&!replay&&numEdits<maxEdits()-12&&(simTick+n*5+i*3)%(fixed?4:9)==0){
   --strikes;const int hits=execute({simTick,0,V{at_.x,foot+1.15f,at_.z}+go*.45f,go*mx(6.f,u),clamp(1.15f+u*.055f,1.3f,2.3f),.62f,5},true);
   if(fixed)loss=hits?mn(.14f,.02f+.02f*Phys::lastDamage.work):.4f;
   if(fixed&&u>6&&(simTick+i*5)%12<4){Audio::streetCarImpact(box,u*.7f,u,4u,8);execute({simTick,-100-id,{x,1.1f,n<5?h.wide:-h.wide},go,clamp(.40f*u,1.5f,9.f),0,2},true);}
  }
  // Along a wall it only scrapes; into one it loses what the wall takes.
  const float vn=dot(vp,h.r)*(n<5?1.f:-1.f);const V in=glance?h.r*((n<5?1.f:-1.f)*mx(0,vn)):vp;shove(h,arm,-in*mn(.6f,loss*(glance?2.5f:1.f))-vp*(loss*(glance?.02f:.12f)));
 }
 // Other vehicles are shunted out of the way, and other trains knocked off their own line.
 for(int j=0;j<merseySlots;j++){
  const int other=Actors::nRoad+j;auto& b=Actors::states[other];if(b.hidden||other==id)continue;const V d=b.p-h.p;if(d.x*d.x+d.z*d.z>27*27||ab(d.y)>3.2f)continue;
  bool own=false;for(U q=0;q<World::trains[k].cars;q++)own|=slots[k][q]==j;if(own)continue;const bool rail=mine(WorldTraffic::role[j]);auto& pb=Coach::Street::plan(merseyFirst+j);
  const V g=flatten(b.dir),e={-g.z,0,g.x};float best=1e9f;V hit{};for(float t=-1;t<1.1f;t+=.25f)for(float o=-1;o<1.5f;o+=1){const V q=d+g*(pb.l*t)+e*(pb.w*o*.9f);const float x=mx(0,ab(dot(q,h.f))-h.l),z=mx(0,ab(dot(q,h.r)-mid)-half),l=x*x+z*z;if(l<best){best=l;hit=q;}}
  if(best>.15f*.15f)continue;const V vp=speedAt(h,hit),vb=b.committed?b.dir*(b.speed*float(b.sign)):Road::parkedVelocity(b),rel=vp-vb;const float u=len(rel);if(u<.8f)continue;V away=flatten(d);if(dot(rel,away)<=0)continue;
  if(rail){if(b.committed){const int n=Role-WorldTraffic::role[j];if(n/longest<count&&u>3)derail(n/longest,n%longest,ab(b.speed),dot(away,e)*mn(4.f,u*.3f));}else{const float to=dot(rel,away)*.5f;b.speed+=to*dot(away,g);b.cruise+=to*dot(away,e);b.dwell+=clamp((-d.x*g.x-d.z*g.z)*.01f*to,-.4f,.4f);b.moving=true;shove(h,hit,away*(-to));}continue;}
  if(b.committed)b.cruise=0;const V push=away*(dot(rel,away)*1.02f)+rel*.10f;const float spin=((hit-d).x*push.z-(hit-d).z*push.x)*-.06f;Road::bump(b,vb+push,clamp(spin,-1.3f,1.3f));shove(h,hit,push*(-mn(.12f,Road::mass(Actors::seeds[other].kind)/24)));
  if(u>4&&!replay&&numEdits<maxEdits()-6&&(simTick+j)%7==0){const V q=h.p+hit-away*.3f;execute({simTick,-100-other,Actors::localHit(other,q+V{0,.9f,0}),away,clamp(.16f*u,1.f,7.f),0,2},true);Audio::streetCarImpact(q,u,u,4u,4);}
 }
}
static void wreckStep(int k,float dt){
 using namespace Actors;const int cars=int(World::trains[k].cars);auto& l=lineOf(k);auto& lead=carAt(k,0);float run=lead.committed?ab(lead.speed):halted[k];const int dir=dirOf(lead.bay);
 bool busy=run>.03f;for(int i=0;i<cars;i++){auto& a=carAt(k,i);if(!a.committed)busy|=ab(a.speed)+ab(a.cruise)>.05f||ab(a.dwell)>.02f||ab(a.stride)>.02f||dents[nRoad+slots[k][i]].drop>0;}
 if(!busy&&(simTick+k*3)%20)return;
 strikes=1;run=mx(0,run-dt*3.4f);static Hull h[longest];int held=0;for(int i=0;i<cars;i++){h[i]=hullOf(k,i,run);held+=!h[i].off;}
 // The weight of each on what is under it.
 static float grip[longest];
 for(int i=0;i<cars;i++)if(h[i].off){
  auto& a=carAt(k,i);auto& d=dents[nRoad+slots[k][i]];const bool lying=ab(h[i].roll)>1.2f;grip[i]=0;const float n=sinf(clamp(a.dir.y,-1,1));// Nose down off a deck it slides, until it is all but still: then it has bitten.
  h[i].v-=h[i].f*(a.dir.y*8*dt*(ab(n)>.12f&&(ab(n)<.25f||len(h[i].v)>.7f||d.drop>0)));
  if(d.drop<=.6f)for(int e=-1;e<2;e+=2){const V arm=h[i].f*(e*5.6f);const V v=speedAt(h[i],arm);const float along=dot(v,h[i].f),across=dot(v,h[i].r);V j;
   if(lying){const float u=len(v);j=u>.001f?v*(-mn(1.f,3.7f*dt/u)):V{};}else{const float g=clamp(across,-7.6f*dt,7.6f*dt);grip[i]-=.5f*g/dt;j=h[i].f*-clamp(along,-1.7f*dt,1.7f*dt)-h[i].r*g;}
   shove(h[i],arm,j*.5f);}
 }
 // Couplings, pinned until they part.
 for(int pass=0;pass<4;pass++)for(int i=0;i+1<cars;i++){
  if(!h[i].off&&!h[i+1].off)continue;const V a=h[i].f*(-facing(k,i)*(h[i].l+.27f)),b=h[i+1].f*(facing(k,i+1)*(h[i+1].l+.27f));V gap=h[i+1].p+b-h[i].p-a;const float high=gap.y;gap.y=0;if(len(gap)>1.7f||ab(high)>2.2f)continue;
  const V want=speedAt(h[i+1],b)-speedAt(h[i],a)+gap*(len(h[i].v)+len(h[i+1].v)<1.6f?0.f:.12f/dt);const V tangent=!h[i].off?h[i].f:h[i+1].f;
  // How readily each end gives, along and across the ground.
  float xx=0,xz=0,zz=0;auto give=[&](const Hull& q,V arm){if(q.off){const V t=q.r*dot(arm,q.f)-q.f*dot(arm,q.r);xx+=1+t.x*t.x/inertia;zz+=1+t.z*t.z/inertia;xz+=t.x*t.z/inertia;}else{const float m=1.f/mx(1,float(held));xx+=m*tangent.x*tangent.x+.0004f;zz+=m*tangent.z*tangent.z+.0004f;xz+=m*tangent.x*tangent.z;}};
  give(h[i],a);give(h[i+1],b);const float det=xx*zz-xz*xz;if(ab(det)<1e-6f)continue;V j{(zz*want.x-xz*want.z)/det,0,(xx*want.z-xz*want.x)/det};const float most_=2.6f;if(len(j)>most_)j=j*(most_/len(j));
  auto push=[&](Hull& q,V arm,V by){if(q.off)shove(q,arm,by);else{const float g=dot(by,q.f)/mx(1,float(held));const float way=dot(q.f,h[i].off?h[i+1].f:h[i].f)>0?g:-g;for(int c=0;c<cars;c++)if(!h[c].off)h[c].v+=h[c].f*(way*(dot(h[c].f,q.f)>0?1.f:-1.f)*(dot(q.f,(h[i].off?h[i+1]:h[i]).f)>0?1.f:-1.f));}};
  push(h[i],a,j);push(h[i+1],b,-j);
 }
 // Those on the rails keep one speed, and never run back.
 {float sum=0;for(int i=0;i<cars;i++)if(!h[i].off)sum+=dot(h[i].v,h[i].f)*float(dir*facing(k,i));run=held?clamp(sum/held,0,60):0;}
 lead.t+=dir*run*dt;if(l.closed){if(lead.t>=l.length)lead.t-=l.length;if(lead.t<0)lead.t+=l.length;}else lead.t=clamp(lead.t,0,l.length);halted[k]=run;
 for(int i=0;i<cars;i++){
  auto& a=carAt(k,i);const int id=nRoad+slots[k][i];auto& d=dents[id];
  if(!h[i].off){
   a.speed=run;a.moving=run>.03f;a.brake=true;const float mid=lead.t-pitch(k)*float(i);bool sound=true;for(int e=-1;e<2;e+=2)sound&=railed(k,l.closed?mid+e*5.6f:clamp(mid+e*5.6f,.3f,l.length-.3f));
   if(!sound||d.disabled)derail(k,i,run,((i+k+simTick/7)&1?1.f:-1.f)*mn(1.6f,run*.10f));continue;}
  if(ab(h[i].w)>1.6f)h[i].w=h[i].w>0?1.6f:-1.6f;
  // Two carriages side by side cannot fold through one another.
  for(int o=-1;o<2;o+=2){const int j=i+o;if(j<0||j>=cars)continue;const V f=h[i].f*float(facing(k,i)),g=h[j].f*float(facing(k,j));if(dot(f,g)<-.2f){const float turn=f.x*g.z-f.z*g.x;h[i].w-=(turn>0?-1.f:1.f)*.9f*dt*8;}}
  plough(k,i,h[i],dt);
  V v=h[i].v;if(len(v)<.06f&&ab(h[i].w)<.03f){v={};h[i].w=0;}
  a.p+=v*dt;const float bore=lead.p.y<-2||a.p.y<-2?bored(l,lead.t-pitch(k)*float(i),a.p,v,h[i].w,h[i].f,h[i].l):-1e9f;const V f=norm(h[i].f+h[i].r*(h[i].w*dt)),r={-f.z,0,f.x};
  // Over it goes, if the ground drags hard enough at its wheels.
  float roll=a.panic,rate=a.stride;const bool air=d.drop>.6f;
  if(!air){const float c=cosf(roll),s=ab(sinf(roll)),pull=tall*grip[i];float acc=0;
   if(ab(roll)<.004f&&ab(rate)<.03f){roll=0;acc=ab(pull)>9.81f*sill?(pull-(pull>0?1.f:-1.f)*9.81f*sill)/3.5f:0;if(!acc)rate=0;}
   else{const float to=roll>0?1.f:-1.f;acc=(pull*c-to*9.81f*(sill*c-tall*s))/3.5f;}
   rate=clamp(rate+acc*dt,-2.2f,2.2f);}
  const float was=roll;roll+=rate*dt;if(!air&&was*roll<0){roll=0;rate=0;}
  if(ab(roll)>=1.53f){if(ab(was)<1.53f){Audio::streetCarImpact(a.p,7,len(v),4u,8);Audio::cue(Audio::Tear,a.p,.6f);}roll=roll>0?1.53f:-1.53f;rate=0;}
  a.panic=roll;a.stride=rate;
  // Each end stands on its own ground, or falls.
  const float lift=h[i].wide*ab(sinf(roll)),e=5.6f;const V over=r*(-1.5f*sinf(roll));float y[2],g[2];const float slope=clamp(a.dir.y,-.86f,.86f);
  for(int n=0;n<2;n++){const float t=n?-e:e;y[n]=a.p.y+slope*t;g[n]=bedAt(a.p+f*t+over,y[n]-lift)+lift;g[n]=mx(g[n],bore+lift);if(g[n]<-900)g[n]=y[n]-40;}
  // One carriage can come to lie on another, but not in it.
  for(int j=0;j<cars;j++)if(j!=i&&h[j].off){
   const float sj=sinf(h[j].roll),wide=h[j].wide*ab(cosf(h[j].roll))+1.7f*ab(sj),off=-tall*sj,base=h[j].p.y-h[j].wide*ab(sj),head=base+(ab(h[j].roll)>1?2*h[j].wide:3.5f);
   for(int n=0;n<2;n++){const V q=a.p+f*(n?-e:e)+over-h[j].p;if(ab(dot(q,h[j].f))<h[j].l&&ab(dot(q,h[j].r)-off)<wide+.7f&&y[n]-lift>head-1.6f)g[n]=mx(g[n],head+lift);}
   if(ab(a.p.y-h[j].p.y)<2.2f)for(int n=-2;n<3;n++){const V arm=f*(n*.47f*h[i].l),q=a.p+arm+over-h[j].p;const float x=dot(q,h[j].f),z=dot(q,h[j].r)-off,room=wide+.9f+.5f*ab(sinf(roll));if(ab(x)>h[j].l-.2f||ab(z)>room)continue;const V side=h[j].r*(z<0?-1.f:1.f);a.p+=side*mn(.035f,(room-ab(z))*.2f);const float vn=dot(v,side);if(vn<0)v-=side*vn;h[i].w+=dot(side,r)*(n>0?.02f:n<0?-.02f:0);}
  }
  const float deep=World::depthAt(a.p);if(deep>1)for(float& q:g)q=mx(q,lift-4-deep);
  const bool fall=y[0]>g[0]+.05f||y[1]>g[1]+.05f;const float hit=d.drop;if(fall)d.drop=mn(d.drop+11.5f*dt,deep>1&&a.p.y<-4.2f?2.f:45.f);
  int down=0;for(int n=0;n<2;n++){if(y[n]>g[n]+.001f)y[n]=mx(g[n],y[n]-d.drop*dt);else y[n]=mn(g[n],y[n]+2.6f*dt);down+=y[n]<=g[n]+.05f;}
  if(down==2||!fall){if(hit>4&&!replay&&numEdits<maxEdits()-6){Audio::streetCarImpact(a.p,mn(30.f,hit*1.4f),4,4u,8);execute({simTick,-100-id,{h[i].l*.8f,.7f,0},{0,1,0},clamp(.95f*hit,2.f,13.f),0,2},true);}d.drop=0;}
  a.p.y=(y[0]+y[1])*.5f;const float up=clamp((y[0]-y[1])/(2*e),-.86f,.86f),flat=__builtin_sqrtf(1-up*up);a.dir={f.x*flat,up,f.z*flat};
  a.speed=dot(v,f);a.cruise=dot(v,r);a.dwell=h[i].w*mx(0,1-.35f*dt);a.moving=len(v)>.05f;a.brake=true;
  // Sparks from under it, and the noise it makes.
  const float u=len(v);const V seen=a.p-user.eye;if(u>3.5f&&!d.drop&&seen.x*seen.x+seen.z*seen.z<220*220){
   if((simTick+i)%3==0){const float t=((simTick*7+i*13)%19)/9.f-1;puff({a.p+f*(t*h[i].l)+r*(ab(roll)>1?-(roll>0?1.f:-1.f)*(.4f+2.4f*ab(t)):t>0?.8f:-.8f)+V{0,.08f-lift,0},clamp(.08f+u*.008f,.1f,.32f),0xffa648,PuffVisualOnly|PuffSpark|4u,v*.45f+V{0,1.6f,0}});}
   if((simTick+i*4)%11==0)Audio::streetCarImpact(a.p,.7f,u,4u,8);}
  if(user.mode==1&&u>1.5f){const V q=user.eye-V{0,.9f,0}-a.p;const float x=dot(q,f),z=dot(q,r)+tall*sinf(roll);if(ab(x)<h[i].l+.4f&&ab(z)<h[i].wide+.4f+ab(sinf(roll))*.4f&&ab(q.y)<2.6f){V out=dot(v,r)>1?r:dot(v,r)<-1?-r:z>0?r:-r;struck(out,v/u,u);}}
 }
 pose(k);
}
// A wheel comes to where a rail was, or to something standing on the line.
static void gap(int k,float speed,int dir){
 auto& l=lineOf(k);const int cars=int(World::trains[k].cars);
 for(int i=0;i<cars;i++){const float mid=carAt(k,0).t-pitch(k)*float(i);for(int e=-1;e<2;e+=2){const float s=mid+e*5.6f;if(!l.closed&&(s<.3f||s>l.length-.3f))continue;if(!numEdits||railed(k,s))continue;
  if(speed<2.2f&&groundY(at(l,s)+V{0,.5f,0},1.7f)>at(l,s).y-1.1f){carAt(k,0).hold=Actors::clockTime+1;return;}
  derail(k,i,speed,((k*7+i+simTick/5)&1?1.f:-1.f)*mn(2.2f,.4f+speed*.07f));return;}}
 // What the nose runs into. Cars are thrown aside; a lorry, or something that stands fast, can throw the train.
 if(speed<1.5f)return;const int i=dir>0?0:cars-1;Hull h=hullOf(k,i,speed);const V go=h.v/speed;const float before=dot(h.v,go);strikes=1;const V tip=h.p+go*(h.l+.35f),r={.62f,.7f,.62f};
 for(int j=0;j<merseySlots;j++){const int id=Actors::nRoad+j;auto& b=Actors::states[id];if(b.hidden||mine(WorldTraffic::role[j])||ab(b.p.y-h.p.y)>2.4f)continue;auto& pb=Coach::Street::plan(merseyFirst+j);const V d=b.p-h.p;if(d.x*d.x+d.z*d.z>18*18)continue;
  const V g=flatten(b.dir),e={-g.z,0,g.x};const float ahead=dot(d,go),off=dot(d,h.r),deep=pb.l*ab(dot(g,go))+pb.w*ab(dot(e,go)),wide=pb.l*ab(dot(g,h.r))+pb.w*ab(dot(e,h.r));if(ahead<0||ahead-deep>h.l+.2f||ab(off)>wide+h.wide)continue;
  const float m=Road::mass(Actors::seeds[id].kind);if(b.committed)b.cruise=0;const float part=clamp(off/(wide+h.wide),-1,1);Road::bump(b,go*(speed*1.12f)+h.r*(speed*(.25f*part+(part<0?-.12f:.12f))),clamp((part>0?-1.f:1.f)*speed*.09f,-1.4f,1.4f));carAt(k,0).hold=Actors::clockTime+20;
  if(!replay&&numEdits<maxEdits()-6&&(simTick+j)%6==0){execute({simTick,-100-id,Actors::localHit(id,b.p-go*deep*.8f+V{0,.8f,0}),go,clamp(.24f*speed,1.f,9.f),0,2},true);Audio::streetCarImpact(b.p,speed,2,4u,6);}
  if(m>3.5f&&speed>13)derail(k,i,speed*.93f,(part<0?1.f:-1.f)*1.8f);return;}
 if(standing(tip+V{0,1.55f,0},r)&&barred(tip+V{0,1.55f,0},r)){
  int hits=0;if(!replay&&numEdits<maxEdits()-12)hits=execute({simTick,0,tip+go*.6f+V{0,1.4f,0},go*mx(6.f,speed),clamp(1.3f+speed*.05f,1.4f,2.4f),.62f,5},true);const float work=hits?Phys::lastDamage.work:9;Audio::streetCarImpact(tip,speed,speed,4u,8);carAt(k,0).hold=Actors::clockTime+20;
  if(!hits||(speed>9&&work>1.2f))derail(k,i,speed*(hits?.9f:.4f),((simTick/3+k)&1?1.f:-1.f)*mn(2.4f,speed*.1f));}
 (void)before;
}
// Under somebody's own hand: nothing holds it back but the brake.
static bool drive(int k,float& speed,int dir,float dt){
 auto& l=lineOf(k);auto& lead=carAt(k,0);const int cars=int(World::trains[k].cars);const float limit=World::trains[k].speed,most_=limit*1.75f,pull=World::trains[k].kind?1.6f:1.3f;const float h=driver.dir==dir?driver.handle:-1;
 if(h>.02f&&lead.hold<Actors::clockTime+8)speed+=dt*pull*h*mx(0,1-(speed/most_)*(speed/most_));else speed=mx(0,speed-dt*(h<-.02f?-2.9f*h:.05f));
 lead.brake=h<0;const int front=dir>0?0:cars-1;const float nose=dir>0?lead.t+reach(k):lead.t-span(k)-reach(k);
 if(speed>.4f)gap(k,speed,dir);if(adrift(k))return false;
 // Into the back of the train in front.
 const float room=clear(k,dir);if(room<speed*dt+.7f){
  if(speed<2.5f){speed=0;}else{for(int o=0;o<count;o++)if(o!=k&&World::trains[o].line==World::trains[k].line){int near=-1;float best=1e9f;for(U i=0;i<World::trains[o].cars;i++){const float d=len(carAt(o,int(i)).p-carAt(k,front).p);if(d<best){best=d;near=int(i);}}if(best<reach(k)+reach(o)+4&&near>=0&&carAt(o,near).committed){auto& b=carAt(o,near);const int id=Actors::nRoad+slots[o][near];derail(o,near,ab(carAt(o,0).speed)+speed*.45f*(dirOf(carAt(o,0).bay)==dir?1:0),speed*.12f);
    if(!replay&&numEdits<maxEdits()-12){const V q=(b.p+carAt(k,front).p)*.5f+V{0,1.2f,0};execute({simTick,-100-id,Actors::localHit(id,q),norm(b.p-carAt(k,front).p),clamp(speed*.7f,2.f,14.f),0,2},true);const int me=Actors::nRoad+slots[k][front];execute({simTick,-100-me,Actors::localHit(me,q),norm(carAt(k,front).p-b.p),clamp(speed*.7f,2.f,14.f),0,2},true);}}}
   derail(k,front,speed*.55f,((simTick/3)&1?1.f:-1.f)*mn(3.f,speed*.14f));return false;}}
 // A bend throws it outwards; the buffers stop it only if it is slow.
 const V a=flatten(at(l,nose)-at(l,nose-dir*3)),b=flatten(at(l,nose+dir*3)-at(l,nose));const float bend=(a.x*b.z-a.z*b.x)/3;if(speed*speed*ab(bend)>11.f){const auto& c=carAt(k,front);const V r={-c.dir.z,0,c.dir.x};(void)r;const V away=V{a.z,0,-a.x}*(bend>0?1.f:-1.f);const V side={-flatten(c.dir).z,0,flatten(c.dir).x};derail(k,front,speed,dot(away,side)*2.4f);return false;}
 const float lo=l.closed?-1e9f:span(k)+reach(k),hi=l.closed?1e9f:l.length-reach(k);const float next=lead.t+dir*speed*dt;
 if(next<lo||next>hi){if(speed>4){derail(k,front,speed*.9f,((simTick/3)&1?1.f:-1.f)*1.2f);return false;}speed=0;}
 lead.t=clamp(next,lo,hi);if(l.closed){if(lead.t>=l.length)lead.t-=l.length;if(lead.t<0)lead.t+=l.length;}
 if(ab(driver.served-lead.t)>14)driver.served=-1e9f;
 if(speed<.05f&&h<=0&&driver.served<-1e8f)for(U i=0;i<l.stops;i++){const float d=ab(away(k,lead.t,mark(k,int(i)),1)),e=ab(away(k,lead.t,mark(k,int(i)),-1));if(mn(d,e)<6.5f){lead.bay=i*2+(dir<0);lead.cruise=6;lead.stride=0;break;}}
 return true;
}
// Where something inside a carriage is in the world, however it lies.
static V inside(int id,V q){
 if(lost(id))return Actors::states[id].p+lying(id).turn(q);
 auto& a=Actors::states[id];const float roll=leaning(id),c=cosf(roll),s=sinf(roll);const V f=flatten(a.dir),r={-f.z,0,f.x};const float z=c*q.z-s*q.y,y=s*q.z+c*q.y,up=lost(id)?a.dir.y:0,flat=lost(id)?__builtin_sqrtf(1-up*up):1;
 return a.p+f*(q.x*flat-y*up)+V{0,y*flat+q.x*(lost(id)?up:a.dir.y),0}+r*z;
}
}
