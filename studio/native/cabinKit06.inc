// Cabin effects live on the airframe, not a world-space cursor. A saved
// Star on a moving door stays on that door, even across a seat transfer.
static int looseHit(const State& a,V eye,V d,float& reach);static void knockSeat(State& a,int slot,V dir,V at,float gain);static bool strainSeat(State& a,int item,float by,V along);
namespace CabinKit06 {
struct Pattern {float size;int delay,n,stride;};
constexpr Pattern kits[]={
 {.21f,0,1,0}, {1.14f,0,1,0}, {1.56f,30,1,0}, {1.47f,135,1,0},
 {.79f,23,1,0}, {.34f,32,5,9}, {1.23f,45,1,0}, {1.29f,-1,1,0},
 {0,0,0,0}, {.29f,4,7,0}, {1.41f,22,1,0}, {.49f,22,4,13},
 {0,0,0,0}, {.32f,12,3,14}, {.24f,9,6,3}, {.105f,0,1,0},
 {.24f,12,3,10}, {.20f,7,7,5}
};
constexpr int kitCount=sizeof(kits)/sizeof(kits[0]);
// Use the uncommitted tail of the existing tear array as reservations.
// Only [0,tears) are ever holes. A real collision can pre-empt any
// reservation. No live pointer, slot ID or absolute world clock is saved.
// A negative extent tags (kit, surface), y counts down, z is the scale.
struct Mark {V p;int kind,face;float size;};
static bool read(const Tear& t,Mark& m){
 if(!(t.h.x<=-1&&t.h.x>=-11*kitCount&&t.h.y>=-2&&t.h.y<=256&&t.h.z>=.04f&&t.h.z<=5.f&&len(t.p)<80))return false;
 int id=int(-t.h.x)-1;
 m={t.p,id/11,id%11,t.h.z};
 return -t.h.x==float(id+1)&&t.h.y==int(t.h.y)&&kits[m.kind].n>0&&(t.h.y>=0||m.kind==7);
}
static int room(State& a){
 Mark m;const int all=mapMode&&scheduled07(a)?serviceSlots07:skinSlots07;
 for(int i=all-1;i>=a.tears;--i)if(!read(a.hole[i],m))return i;
 // There is always room for one more: the two that lie closest become one.
 if(mapMode&&a.tears>8&&mergeHoles(a))return a.tears;
 return -1;
}
// Reclaim a slot only when the union is still exactly one box. No
// vanished panel can reappear, and a surviving web must never be cut.
static bool joinOpenings07(State& a){
 for(int i=0;i<a.tears;i++)for(int j=i+1;j<a.tears;j++){
  auto& l=a.hole[i];auto& r=a.hole[j];
  int differing=0;
  for(int d=0;d<3;d++)differing+=Phys::axis(l.p,d)!=Phys::axis(r.p,d)||Phys::axis(l.h,d)!=Phys::axis(r.h,d);
  if(differing>1)continue;
  V lo=Phys::least(l.p-l.h,r.p-r.h),hi=Phys::most(l.p+l.h,r.p+r.h);
  V gap=Phys::mag(l.p-r.p)-(l.h+r.h);
  if(gap.x>0||gap.y>0||gap.z>0)continue;
  l={(lo+hi)*.5f,(hi-lo)*.5f};
  for(int k=j;k+1<a.tears;k++)a.hole[k]=a.hole[k+1];
  a.hole[--a.tears]={};return true;
 }
 return false;
}
static V normal(int face){
 float sign=face&1?1.f:-1.f;
 return face<2?V{sign,0,0}:face<4?V{0,sign,0}:V{0,0,sign};
}
static bool attached(const State& a,const Mark& m){
 if(m.face<6)return true;
 int k=m.face-5;
 return !a.piece[k].away&&(!wing(k)||ab(m.p.x)<a.spar[k].reach);
}
static V site(const State& a,const Mark& m){
 int k=m.face-5;
 return a.p+a.orient().rotate(k<1?deformed(a,m.p):wing(k)?bentWing(a,k,m.p):m.p);
}
// A shot aimed through a small puncture can still hit the remaining
// sill or jamb. A clear opening passes the shot on to the world.
static bool rim(const State& a,V p,int face,int kind){
 if(!a.crashed||face<0||face>1||(kind!=1&&kind!=2))return false;
 auto c=cabinAt07(a.model,p);
 for(int i=0;i<=4;i++)for(int j=-1;j<=1;j++){
  V q={p.x,c.floor+.16f+i*.25f*(mn(c.ceiling-.04f,c.eyes*1.12f)-.16f),p.z+j*.27f};
  if(!cutOut(a,{q,0,0}))return true;
 }
 return false;
}
static bool aim(const State& a,V eye,V d,Mark& out,float& best){
 auto c=cabinAt07(a.model,eye);auto& model=fleet[a.model];
 V lo={-c.half,c.floor,c.z0},hi={c.half,c.floor+c.ceiling,cabinEnd[a.model]};
 best=out.kind==0?3.35f:length(a.model)+2;
 int face=-1;
 auto shell=[&](V low,V high,int open=-1){
 for(int j=0;j<6;j++){
  int k=j/2;if(j==open)continue;float v=Phys::axis(d,k);
  if(ab(v)<.00001f)continue;
  float t=(Phys::axis(j&1?high:low,k)-Phys::axis(eye,k))/v;
  V p=eye+d*t;
  if(t<.005f||t>=best||!Phys::together(p-(low+high)*.5f,(high-low)*.5f+V{.02f,.02f,.02f}))continue;
  if(elsewhere(a,p.z)||(cutOut(a,{p,0,0})&&!rim(a,p,j,out.kind)))continue;
  face=j;out.p=p;best=t;
 }
 };
 // The cockpit: its walls, consoles, seats and floor, and the doorway that
 // stands open between it and the cabin. The windscreen lets a shot out.
 const auto& front=fore[a.model];const bool ahead=front.n&&inDeck(a.model,eye);
 if(front.n){
  for(int i=0;i<front.n;i++){auto& b=front.box[i];V n;float t=best;if(!rayBox(eye,d,(b.lo+b.hi)*.5f,(b.hi-b.lo)*.5f,t,n)||t<.05f)continue;const V p=eye+d*t;
   if(ab(p.x)>c.half*1.05f||elsewhere(a,p.z)||cutOut(a,{p,0,0}))continue;face=n.x<-.5f?1:n.x>.5f?0:n.y<-.5f?3:n.y>.5f?2:n.z<-.5f?5:4;out.p=p;best=t;}
  if(ahead||eye.z<c.z0+9){
   const int was=face;const float far=best,glass=model.spec.eye.y-.28f,w=mn(c.half,mx(.5f,CabinRush::skin(a.model,model.spec.eye.z,0)-.12f));const V at=out.p;
   shell({-w,front.floor,deckFront(a.model)-.1f},{w,front.floor+2.05f,c.z0},5);
   if(best<far&&out.p.y>glass&&(face==4||(face<2&&out.p.z<model.spec.eye.z+.3f))){face=was;best=far;out.p=at;}
  }
 }
 shell(lo,hi,front.n?4:-1);
 // A hole in the divider reaches the neighbouring cabin first. Trace
 // the other deck as well before allowing a shot out into city.
 if(a.model==7&&!stair07(eye)){
  auto other=cabin[7];if(c.floor<0)other.floor=upDeck;
  shell({lo.x,other.floor,lo.z},{hi.x,other.floor+other.ceiling,hi.z});
 }
 // Through a breach or from the roof, aim at the actual surviving probes.
 // Do not select a detached tip, hidden inboard sample or the far wing.
 for(int i=0;i<model.n;i++){
  auto& probe=model.samples[i];int k=probe.part;
  if(!k||a.piece[fragment(a,probe)].away)continue;
  V arm=probeLocal(a,probe)-eye;
  float t=dot(d,arm),q=probe.r*probe.r-dot(arm-d*t,arm-d*t);
  if(q<0||t<=0)continue;
  t-=__builtin_sqrtf(q);
  if(t<=.01f||t>=best)continue;
  V point=eye+d*t;
  if(Phys::together(point-(lo+hi)*.5f,(hi-lo)*.5f))continue;
  best=t;out.p=probe.p;face=k+5;
 }
 out.face=face;
 return face>=0;
}
static Tear opening(const State& a,const Mark& m){
 auto c=cabinAt07(a.model,m.p);float r=fleet[a.model].spec.radius;
 float size=m.size;V p=m.p,h={size,size,size};
 if(m.face<2){
  // Leave a strip of deck at the aisle. Full-size effects clear the
  // seats, lining and exterior skin, small chips retain their aim height.
  bool full=size>=.86f;
  float outer=r*1.13f,inner=full?.67f*c.aisle:c.half-.21f;
  p.x=normal(m.face).x*(outer+inner)*.5f;h.x=(outer-inner)*.5f;
  if(full){
   p.y=c.floor+c.ceiling*.5f;
   h.y=c.ceiling*.74f;h.x*=1.54f;h.z=mx(1.12f,size);
  }
 }else if(m.face<4){
  float edge=normal(m.face).y*r;
  if(a.model==7&&m.p.y>-.04f&&m.p.y<.6f*grown)edge=m.face==2?.12f*grown:upDeck;
  h.x=mn(size,c.half);h.y=.5f*ab(edge-p.y)+.28f;p.y=.5f*(p.y+edge);
 }else{
  if(m.p.z<cabin[a.model].z0-.2f)return {p,{mn(c.half,size),mn(size,.8f),mn(size,.7f)}}; // a panel or a bulkhead, not the whole nose
  float edge=normal(m.face).z*.5f*length(a.model);
  h.x=mn(c.half,size);h.z=.5f*ab(edge-p.z)+.23f;p.z=.5f*(p.z+edge);
  if(size>=.86f){h.z*=1.52f;h.y=c.ceiling*.77f;p.y=c.floor+c.ceiling*.5f;}
 }
 return {p,h};
}
static void hitPart(State& a,int part,V p,float load){
 auto& s=a.spar[part];
 if(a.piece[part].away||load<=0)return;
 if(part>=4&&load>.12f)Systems::ignite(a,part);
 if(part<4&&Systems::breakSurface(a,part,p,load))load*=.24f;
 if(wing(part)){
  Contact h={};h.local=p;h.point=a.p+a.orient().rotate(bentWing(a,part,p));
  h.relative=a.v;h.flags=4;h.r=wingRadius[a.model];
  stressWing(a,part,h,a.orient().rotate({0,-.63f,1}),load,0,0);
 }else{
  ++s.strikes;s.health=mx(part>=4?mn(s.health,.03f):.03f,s.health-load*.36f);s.strain+=load;
  if(!s.due&&s.strain>1.72f)s.due=a.age+4;
 }
}
// Fittings are indexed by the imported aircraft, including the aisle gap.
// Never detach an item already loose, cut away or on a separated section.
static bool mounted(const State& a,U id){
 V p=centreOfSeat[a.model][id];
 if(elsewhere(a,p.z)||cutOut(a,{p,0,0}))return false;
 for(int t=0;t<a.looseCount;t++)if(a.fittings[t].item==id)return false;
 return true;
}
static bool chairSurface(int model,U j,V eye,V d,float& reach){
 const U n=chairs[model].indices;const auto* points=cover[model]+j*n;
 const V h=extentOfSeat[model][j],origin=centreOfSeat[model][j]-h-eye,scale=h*(2.f/255.f);
 auto unpack=[&](ChairPoint p){return origin+V{p.x*scale.x,p.y*scale.y,p.z*scale.z};};
 bool found=false;
 for(U k=0;k+2<n;k+=3){
  const V a=unpack(points[k]),b=unpack(points[k+1])-a,c=unpack(points[k+2])-a;
  const V p=cross(d,c);const float det=dot(b,p);if(ab(det)<1.e-8f)continue;
  const float u=dot(-a,p)/det;if(u<0||u>1)continue;
  const V q=cross(-a,b);const float v=dot(d,q)/det;if(v<0||u+v>1)continue;
  const float t=dot(c,q)/det;if(t>.01f&&t<reach){reach=t;found=true;}
 }
 return found;
}
static int seatHit(const State& a,V eye,V d,float& reach,bool gun){
 int item=-1;
 for(U j=0;j<chairs[a.model].n;j++){
  V normal;float distance=reach;
  if(!rayBox(eye,d,centreOfSeat[a.model][j],extentOfSeat[a.model][j],distance,normal))continue;
  if(!mounted(a,j))continue;
  if(gun&&cover[a.model]){
   distance=reach;if(!chairSurface(a.model,j,eye,d,distance))continue;
  }
  if(cutOut(a,{eye+d*distance,0,0}))continue;
  item=int(j);reach=distance;
 }
 return item;
}
// Both the HUD projection and the fixed tick use this exact local ray.
// No dependence on the last bound plane or the orbit camera's position.
static bool target(const State& a,const Seat& s,Mark& m,int& seat,V& point,float* stop=nullptr){
 auto q=a.orient();V eye=localEyes(s),d=q.inverse(-headOf(a,s,s.pitch).z);
 float reach;
 bool panel=aim(a,eye,d,m,reach);
 seat=m.kind==0||mapMode?seatHit(a,eye,d,reach,mapMode&&m.kind==15):-1;{const int l=looseHit(a,eye,d,reach);if(l>=0)seat=1000+l;}
 if(stop)*stop=reach;
 if(!panel&&seat<0)return false;
 point=eye+d*reach;
 if(seat>=0||m.face<6)point=deformed(a,point);
 return true;
}
static bool tapSeat(State& a,int item,V dir,float gain,V at={},int tool=0){
 if(item>=1000){const auto q=a.orient();(void)q;knockSeat(a,item-1000,dir,at,gain*(tool==15?.8f:1.7f));return true;}
 if(mapMode){Aboard::hit(a,centreOfSeat[a.model][item],.3f);if(!strainSeat(a,item,tool==15?.26f*gain:.62f*gain,dir*(tool==15?3.f:6.f)+V{0,1.2f,0})){const V w=a.p+a.orient().rotate(at);puff({w,.10f,0x8494a7,4,a.v});Audio::cue(Audio::Bend,w,.22f);}return true;}
 V p=centreOfSeat[a.model][item];auto q=a.orient();Aboard::hit(a,p,.3f);
 int before=a.looseCount;
 loosenSeat(p,a.v+q.rotate(dir)*(11.f*gain));
 if(a.looseCount==before){notice("No more loose fittings available");return false;}
 // The fitting list is kept in index order. Use the inserted body's
 // actual velocity, including movement of its mount, for the reaction.
 for(int j=0;j<a.looseCount;++j)if(a.fittings[j].item==U(item)){
  auto& b=a.fittings[j].body;
  if(!a.grounded&&!a.crashed&&!a.assist){
   Contact h={};h.point=b.p;h.t=1;V next=a.p;
   wingImpulse(a,h,next,(a.v-b.v)*(b.mass/massFor(0)));
  }
  ++a.impacts;reportDamage06(a,p,.3f,11);Audio::cue(Audio::Bend,b.p,.36f);
  puff({b.p,.14f,0x8494a7,4,b.v});
  notice("Seat mounting released");return true;
 }
 return false;
}
static void apply(State& a,const Mark& m){
 if(!attached(a,m))return;InPiece in(a,m.face<6?shellOwner(a,m.p.z):0);if(m.face<6)Aboard::hit(a,m.p,m.size);
 auto& model=fleet[a.model];auto q=a.orient();
 V world=site(a,m);float size=m.size;
 V n=m.face<6?normal(m.face):norm(m.p);
 float force=clamp(size*.69f,.1f,1.6f);
 bool glass=false;
 if(m.face<6){
  if((a.tears>=skinSlots07&&!(mapMode&&mergeHoles(a)))||(emptySkin(m.p)&&!rim(a,m.p,m.face,m.kind)))return;
  // Pending effects in the next physical slot keep their remaining
  // lifetime. A released batch already vacated enough slots for itself.
  Mark pending;
  if(read(a.hole[a.tears],pending)){
   int slot=room(a);if(slot<0)return;
   a.hole[slot]=a.hole[a.tears];
  }
  Tear cut=opening(a,m);
  // Select the closest intact mount overlapping the panel before the
  // new opening removes it. A gap must never release a distant row.
  int item=-1;float nearest=1.e6f;
  if(size>.54f)for(U j=0;j<chairs[a.model].n;j++){
   V p=centreOfSeat[a.model][j];
   if(!Phys::together(p-cut.p,cut.h+extentOfSeat[a.model][j])||!mounted(a,j))continue;
   float d=dot(p-m.p,p-m.p);
   if(d<nearest){nearest=d;item=int(j);}
  }
  if(item>=0)loosenSeat(centreOfSeat[a.model][item],a.v+q.rotate(n)*(9+size*9));
  wound(cut.p,cut.h);
  auto& hull=a.spar[0];hull.health=mx(.05f,hull.health-force*.14f);
  hull.strain+=force*.17f;
  // A large opening touching a mount also loads that assembly. Resolve
  // proximity against this model's own skin and attached parts only.
  if(size>.65f){
   int index=-1;float best=size*.59f;
   for(int j=0;j<model.n;j++){
    auto& b=model.samples[j];if(!b.part||a.piece[fragment(a,b)].away)continue;
    float d=__builtin_sqrtf(Phys::dist2(probeLocal(a,b),cut.p,cut.h))-b.r;
    if(d<best){best=d;index=j;}
   }
   if(index>=0){
    auto& b=model.samples[index];
    hitPart(a,b.part,b.p,(size-.65f)*clamp(1-best/size,.2f,1)*.8f);
   }
  }
  glass=m.face<2&&m.p.y>cabin[a.model].floor+.53f*cabin[a.model].ceiling;
 }else hitPart(a,m.face-5,m.p,size*1.32f);
 ++a.impacts;reportDamage06(a,m.p,size,m.face);
 // Initial reaction at the actual opening plus continuing aerodynamic
 // loss below. The pilot's stick, camera and throttle are left intact.
 if(!a.grounded&&!a.crashed&&!a.assist){
  Contact h={};h.point=world;h.t=1;
  V next=a.p;
  float recoil=mn(1.45f,force*(.36f+3.2f/mx(3.f,__builtin_sqrtf(dryMass[a.model]))));
  wingImpulse(a,h,next,(-norm(a.v)-q.rotate(n)*.32f)*recoil);
 }
 Audio::cue(glass?Audio::Tinkle:Audio::Tear,world,clamp(.11f+force*.61f,.12f,.87f));
 if(size>.8f)Audio::cue(Audio::Bend,world,.37f*force);
 puff({world,.13f+force*.24f,glass?0xbcdfeau:0xbdc9cfu,glass?5u:4u,a.v+q.rotate(n)*4.f});
 if(mapMode&&(m.kind==2||m.kind==7))Arsenal::cabinBlast(a,world,q.rotate(n));
 int count=mapMode?0:m.kind==6?12:1;
 for(int i=0;i<count;i++){
  V scatter=q.rotate({sinf(i*2.4f),cosf(i*2.4f),0});
  puff({world,.12f+force*.12f,Toy::palette[count>1?i:m.kind],PuffVisualOnly|7u,a.v+scatter*3.f});
 }
}
} // namespace CabinKit06

static bool cabinKitTarget06(const State& a,int who,V& world){
 if(!a.exists||U(who)>1||!a.walkers[who].inside)return false;
 int k=who?Toy::guestSelected:Toy::selected;
 if(U(k)>=CabinKit06::kitCount||k==12)return false;
 CabinKit06::Mark m={{},k,-1,0};int seat;V p;InPiece in(a,pieceOf(a,who));
 if(!CabinKit06::target(a,a.walkers[who],m,seat,p))return false;
 world=a.p+a.orient().rotate(p);
 return true;
}
static bool cabinKitRemote06(State& a,int who=-1){
 if(replay||pause||help||!a.exists)return false;
 int n=0;
 for(int i=skinSlots07-1;i>=a.tears;i--){
  auto& t=a.hole[i];CabinKit06::Mark m;
  if(CabinKit06::read(t,m)&&t.h.y<0&&(who<0||t.h.y==-1-who))t.h.y=float(5+8*n++);
 }
 if(n){notice(mapMode?"Charges detonated":"Star cascade");if(mapMode)Arsenal::detonate(who<0?0:who);}
 return n>0;
}
static void cabinKitStep06(State& a){
 using namespace CabinKit06;
 // Snapshot *all* due effects before creating any cuts. A cut can
 // relocate another reservation to a previously visited slot.
 Mark due[skinSlots07];int count=0;
 for(int i=skinSlots07-1;i>=a.tears;--i){
  auto& t=a.hole[i];Mark m;
  if(!read(t,m))continue;
  if(!attached(a,m)){t={};continue;}
  if(t.h.y>0)t.h.y-=1;
  if(t.h.y==0){due[count++]=m;t={};}
 }
 for(int i=0;i<count;i++)apply(a,due[i]);
 if(!a.tears||a.crashed||a.grounded)return;
 if(a.assist){if(breachLoad06(a)<.42f)return;a.assist=0;notice("Airframe damaged    /    Manual control");}
 // Integrate a bounded pressure drag on each remaining open face, using
 // its lever arm for yaw/pitch. A matching hole opposite cancels yaw.
 float area=0;V weighted={};
 for(int i=0;i<a.tears;i++){
  auto& cut=a.hole[i];float face=mn(10.f,openArea06(a,i));
  area+=face;weighted+=cut.p*face;
 }
 if(area<.01f)return;
 Contact contact={};contact.point=a.p+a.orient().rotate(weighted/area);contact.t=1;
 V next=a.p;
 float loss=mn(6.f,.00057f*dot(a.v,a.v)*area/dryMass[a.model]);
 wingImpulse(a,contact,next,-norm(a.v)*(loss/60));
}
static void cabinKitDraw06(const State& a){
 using namespace CabinKit06;
 if(mapMode||!a.exists||!CrashFX::nearby(a.p,100+length(a.model)))return; // a real charge or rocket is drawn instead of a sign
 for(int i=a.tears;i<skinSlots07;i++){
  auto& t=a.hole[i];Mark m;
  if(!read(t,m)||!attached(a,m))continue;
  V n=m.face<6?normal(m.face):norm(m.p);
  auto q=a.orient();V x=norm(cross(n,ab(n.y)>.9f?V{0,0,1}:V{0,1,0})),y=cross(n,x);
  V p=site(a,m)-q.rotate(n)*.19f;
  U tint=Toy::palette[m.kind];
  float pulse=.105f+.017f*cosf(.19f*a.age);
  for(int j=0;j<10;j++){
   float phi=j*.62831853f+.034f*a.age;
   float arm=pulse*(m.kind==7&&j%2?.46f:1);
   V v=q.rotate(x*cosf(phi)+y*sinf(phi));
   CrashFX::strut(p+v*(arm*.47f),p+v*arm,.012f,m.kind==6?Toy::palette[j]:tint,CrashFX::hot);
  }
 }
}
// When the cabin ray exits the shell, keep the passenger's original
// sight line and use the same world action as on foot. Do not borrow the
// pilot's camera, cursor, target, equipped tool or placement ownership.
static bool beyondCabin07(Seat& s,int k){
 auto& a=currentAir();int who=&s==&a.walkers[1];
 if(k==0)return false;
 Camera view=cabinCamera(who);
 int row=aimRow,source=aimSource,owner=focusOwner,tool=Toy::selected;
 V target=aimPoint,dir=aimDir,normal=aimNormal;float dist=aimDist;
 pointCamera(view,false,true,&a);
 Toy::selected=k;
 bool sent=Toy::use(radius,who?&guest:nullptr,&view);
 aimRow=row;aimSource=source;focusOwner=owner;Toy::selected=tool;
 aimPoint=target;aimDir=dir;aimNormal=normal;aimDist=dist;
 return sent;
}
static bool cutFromSeat(Seat& s){
 using namespace CabinKit06;
 auto& a=currentAir();
 if(!s.inside||replay||pause||help)return false;
 int who=&s==&a.walkers[1];
 int equipped=who?Toy::guestSelected:Toy::selected;if(mapMode)equipped=Arsenal::cabinTool(equipped);
 if(U(equipped)>=kitCount)return false;
 if(mapMode&&!Arsenal::trigger(who))return false;
 if(equipped==12){notice("Leave the aircraft to use Plane run");return false;}
 int k=equipped==8?7:equipped;
 float gain=Toy::power(who,equipped)/100.f;
 auto world=headOf(a,s,s.pitch),frame=a.orient();
 Attitude head={frame.inverse(world.x),frame.inverse(world.y),frame.inverse(world.z)};
 auto& pattern=kits[k];
 // Store the effective panel size in the reservation itself. It survives
 // loading a save or changing the slider while a pattern is in flight.
 float size=pattern.size*(k==0||k==15?1.f:clamp(.78f+.055f*radius,.81f,1.54f))*gain;
 Mark centre={{},k,-1,size};
 int item;V point;
 float stop;
 bool hit=target(a,s,centre,item,point,&stop);
 if(mapMode&&k==15&&Aboard::roundHit(a,localEyes(s),-head.z,stop,who)){
  Arsenal::spent(who);return true;
 }
 if(hit&&a.crashed&&(k==1||k==2)&&gain>0&&centre.face<6)
  centre.size=mx(centre.size,1.12f);
 if(k==1||k==2){
  auto c=cabinCamera(&s==&a.walkers[1]);
  V launch=c.eye+c.dir*.52f+c.right*.17f-c.up*.13f;
  Audio::cue(mapMode?Audio::RocketFire:Audio::Burst,launch,mapMode?.8f:k==1?.16f:.23f);
  // Show the start of a pulse even when the view beyond a hole is sky.
  float range=hit?mn(5.f,len(point-localEyes(s))):5.f;
  for(int i=0;i<(mapMode?0:6);i++){
   float t=(i+1)/7.f;
   puff({launch+(c.eye+c.dir*range-launch)*t,.044f+.018f*t,Toy::palette[k],
         PuffVisualOnly|7u,a.v+c.dir*6.f});
  }
 }
 if(!hit){
  if(beyondCabin07(s,equipped))return true;
  if(k!=1&&k!=2)notice("Aim at an intact panel or fitting");
  return k==1||k==2;
 }
 if(mapMode)Arsenal::spent(who);
 if(item>=0&&(!mapMode||k==0||k==15))return tapSeat(a,item,-head.z,gain,point,k);
 // A bullet only marks what it hits in here.
 if(mapMode&&(k==0||k==15)){dentInside(a,localEyes(s),-head.z);return true;}
 int accepted=0;
 // How long it takes to get there.
 const int flight=mapMode&&k==2?int(clamp(len(point-localEyes(s))*.75f,2,26)):0;
 if(flight)Arsenal::cabinRocket(a,who,localEyes(s)-head.z*.7f,point,flight);
 for(int i=0;i<pattern.n;i++){
  Mark m=centre;
  if(k==17&&i==6)m.size*=1.5f;
  if(pattern.n>1&&centre.face<6){
   V n=normal(m.face),right=head.x;
   if(k>=13){
    // Work in the panel plane so looking down still draws a round flower.
    V axis=right-n*dot(right,n);
    if(len(axis)<.01f)axis=cross(head.y,n);
    axis=norm(axis);
    V up=norm(cross(n,axis));
    if(dot(up,head.y)<0)up=-up;
    if(k==13)m.p+=axis*((i-1)*2.14f*size);
    if(k==16)m.p+=(up*1.75f+axis*.94f)*(size*i);
    if((k==14&&i)||(k==17&&i<6)){
     float angle=k==14?(i-1)*1.25663706f:i*1.04719755f;
     m.p+=(axis*sinf(angle)+up*cosf(angle))*(size*2.25f);
    }
   }else{
    if(k==9&&i)right=right*cosf(i*2.4f)+head.y*sinf(i*2.4f);
    float offset=k==9?(i?size*2.6f:0):(i-.5f*(pattern.n-1))*size*2.14f;
    m.p+=norm(right-n*dot(right,n))*offset;
   }
   auto c=cabinAt07(a.model,s.local);
   if(ab(m.p.x)>c.half+.01f||m.p.y<c.floor-.01f||m.p.y>c.floor+c.ceiling+.01f||
      m.p.z<c.z0-.01f||m.p.z>cabinEnd[a.model]+.01f||emptySkin(m.p))continue;
  }
  int slot=room(a);
  if(slot<0&&m.face<6&&joinOpenings07(a))slot=room(a);
  // When every reservation is taken, a delayed hit must never fall
  // through to the instant path, even on an exposed wing or engine.
  if(slot<0&&(m.face<6||pattern.delay!=0))break;
  if(pattern.delay==0){
   apply(a,m);
  }else{
   a.hole[slot]={m.p,{-float(1+k*11+m.face),k==7&&who?-2.f:float((flight?flight:pattern.delay)+i*pattern.stride),m.size}};
  }
  ++accepted;
 }
 if(!accepted){notice("No space for another opening");return false;}
 if(k!=15&&(!mapMode||k==7))notice(mapMode?"Charge planted    /    D-pad Right to detonate":k==7?"Star placed    /    D-pad Right to release":Toy::names[k]);
 return true;
}
