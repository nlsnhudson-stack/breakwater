// London venue occupants have stable life.bin indices, independent of the
// traffic, walker and train ID ranges. Only states[] belongs in a save.
// The spatial index and incident cursor are rebuilt on restore.
namespace Staff06 {
static State states[Passage::nStaff];
static bool ready;
static int seen;
constexpr int buckets=16384;
static int heads[buckets],next[Passage::nStaff];
static int bucket(int x,int z){return int((U(x)*73856093u^U(z)*19349663u)&(buckets-1));}
static int cell16(float v){return fl(v*.0625f);}
static void indexRows(){
 memset(heads,0,sizeof heads);
 for(int i=0;i<Passage::nStaff;i++){
  V p=states[i].p;
  int b=bucket(cell16(p.x),cell16(p.z));
  next[i]=heads[b];heads[b]=i+1;
 }
}
static void restored(){ready=true;seen=incidentCursor;indexRows();}
static void reset(){
 ready=false;
 Casualties::extra.n=0;
 if(!Passage::staff)return;
 memset(states,0,sizeof states);
 for(int i=0;i<Passage::nStaff;i++){
  State& a=states[i];a.sign=1;
  a.p=staffPose(Passage::staff[i],clockTime,a);
  if(sq(a.dir)<.5f)a.dir={1,0,0};
 }
 restored();
}
static bool valid(const State& a){
 if(Casualties::down(a))return Casualties::valid(a);
 return a.sign==1&&!a.light&&!a.bay&&!a.hidden&&sq(a.p)<1.e9f&&
  sq(a.dir)>.97f&&sq(a.dir)<1.03f&&a.dir.y==0&&ab(a.stride)<1.e10f&&
  ab(a.panic)<1.e9f&&ab(a.hold)<1.e9f&&ab(a.check)<1.e9f&&
  ab(a.speed)<20&&ab(a.cruise)<32000&&ab(a.dwell)<32000;
}
template<class Fn>static void nearby(V point,float r,Fn fn){
 if(streetMode||!Passage::staff||!(sq(point)<1.e9f)||!(r>0&&r<32000))return;
 if(!ready)reset();
 // A cell may hash to another cell in this very query. Verify coordinates
 // so one contact never processes a particular member of staff twice.
 if(r>128){
  for(int i=0;i<Passage::nStaff;i++)if(sq(states[i].p-point)<r*r)fn(states[i],i);
  return;
 }
 for(int z=cell16(point.z-r);z<=cell16(point.z+r);z++)
 for(int x=cell16(point.x-r);x<=cell16(point.x+r);x++)
 for(int n=heads[bucket(x,z)];n;n=next[n-1]){
  State& a=states[n-1];
  if(cell16(a.p.x)==x&&cell16(a.p.z)==z&&sq(a.p-point)<r*r)fn(a,n-1);
 }
}
// Check footsteps and shoulders independently. Allow a seated occupant
// to move out of existing upholstery, never through the next wall.
static bool clearStep(V p,V& q){
 float y=floorY(q+V{0,.238f,0},.651f);
 if(y<p.y-.39f||y>p.y+.24f)return false;
 q.y=y;
 bool solid=false;
 query(q+V{0,.99f,0},{.183f,.684f,.183f},[&](int row){
  const auto& b=boxes[row];
  if(Terrain::ignore(row)||(b.flags&255)==8)return;
  if(b.p.y+.5f*b.s.y<p.y+1.11f&&
     ab(p.x-b.p.x)<.5f*b.s.x+.183f&&ab(p.z-b.p.z)<.5f*b.s.z+.183f&&
     sq(q-b.p)>=sq(p-b.p))return;
  solid=true;
 });
 return !solid&&(!Phys::pieces||!Phys::overlap(q+V{0,.97f,0},{.18f,.685f,.18f}));
}
static void flee(State& a,int i,V p){
 if(Casualties::down(a)||a.panic>clockTime+3.f)return;
 V away=norm(V{a.p.x-p.x,0,a.p.z-p.z});
 if(sq(away)<.5f)away=a.dir;
 a.committed=true;a.moving=true;a.panic=clockTime+5.f+(i%9)*.19f;
 a.hold=clockTime+1.8f+(i%5)*.17f;a.check=0;
 a.dir=away;a.cruise=p.x;a.dwell=p.z;
}
static void alarm(V p,float radius){
 nearby(p,radius, [=](State& a,int i){flee(a,i,p);});
}
static V bodyPoint(const State& a,V p){
 return a.p+V{0,clamp(p.y-a.p.y,.14f,Casualties::down(a)?.34f:1.68f),0};
}
static int direct(V p,V velocity,float severity){
 int best=-1;float distance=.55f*.55f;
 nearby(p,2.32f,[&](State& a,int i){
  float d=sq(bodyPoint(a,p)-p);
  if(d<distance){best=i;distance=d;}
 });
 if(best<0)return 0;
 alarm(p,12);
 return Casualties::hit(states[best],p,velocity,severity,Casualties::Direct);
}
static int debris(V p,V velocity,float radius){
 float speed=len(velocity);
 if(speed<4||radius<0)return 0;
 int hits=0;
 nearby(p,radius+2.08f,[&](State& a,int){
  if(sq(p-bodyPoint(a,p))<(radius+.262f)*(radius+.262f))
   hits+=Casualties::hit(a,p,velocity,speed,Casualties::Debris);
 });
 if(hits)alarm(p,9);
 return hits;
}
template<class Visible>static int blast(V p,float radius,float strength,Visible visible){
 if(!(radius>0&&strength>0))return 0;
 int hits=0;
 alarm(p,clamp(radius+6,9,45));
 nearby(p,radius+2,[&](State& a,int){
  V q=bodyPoint(a,p),d=q-p;float r=len(d);
  if(r>radius||!visible(p,q))return;
  float s=strength*(1-r/radius);
  hits+=Casualties::hit(a,p,norm(d+V{0,.34f,0})*s,s,Casualties::Blast);
 });
 return hits;
}
static int vehicle(V p,V f,V velocity,float halfLength,float halfWidth){
 if(streetMode||!(halfLength>0&&halfWidth>0))return 0;
 float speed=len(velocity);if(speed<1)return 0;
 f=norm(V{f.x,0,f.z});if(sq(f)<.9f)return 0;
 int hits=0;
 nearby(p,halfLength+halfWidth+4,[&](State& a,int i){
  V d=a.p-p;
  if(d.y>1.46f||d.y< -1.23f)return;
  float x=dot(d,f),z=d.z*f.x-d.x*f.z;
  if(ab(x)>halfLength+.245f||ab(z)>halfWidth+.245f){
   if(speed>4&&dot(d,velocity)>0&&ab(z)<halfWidth+1.9f)flee(a,i,p);
   return;
  }
  if(speed<4)flee(a,i,p);
  V contact=a.p+V{0,.62f,0}-f*clamp(x,-.21f,.21f)-V{-f.z,0,f.x}*clamp(z,-.18f,.18f);
  hits+=Casualties::hit(a,contact,velocity,speed,Casualties::Vehicle);
 });
 if(hits)alarm(p,12);
 return hits;
}

// Pick short walkable segments, preferring positions shielded by a wall or
// counter from the incident. The direct route home uses the same tests.
static bool screened(V q,V source){
 V d=source-q;float distance=len(d);
 if(distance<.3f)return false;
 V h={ab(d.x)*.5f,.04f,ab(d.z)*.5f};
 V start=q+V{0,1.01f,0};bool cover=false;
 query(start+d*.5f,h,[&](int row){
  if(cover||Terrain::ignore(row))return;
  const auto& b=boxes[row];V normal;float t=distance;
  if((b.flags&255)!=8&&rayBox(start,d/distance,b.p,b.s*.5f,t,normal)&&t>.18f)cover=true;
 });
 return cover;
}
static void steer(State& a,int i,float dt){
 bool panic=clockTime<a.panic;
 State shift={};
 V target=panic?V{a.cruise,a.p.y,a.dwell}:staffPose(Passage::staff[i],clockTime,shift);
 V d=target-a.p;d.y=0;
 if(!panic&&sq(d)<.016f&&ab(target.y-a.p.y)<.3f){
  a=shift;a.p=target;a.sign=1;return;
 }
 a.moving=false;
 if(panic&&clockTime>=a.hold)return;
 V wanted=norm(panic?-d:d);
 if(sq(wanted)<.5f)wanted=a.dir;
 float pace=panic?3.54f+.081f*(i%6):1.57f;
 if(clockTime>=a.check){
  float best=-100;
  V side={-wanted.z,0,wanted.x};
  if(i&1)side=-side;
  for(int j=0;j<7;j++){
   float t=((j+1)/2)*(j%2?1.f:-1.f)*.722f;
   V dir=wanted*cosf(t)+side*sinf(t);
   V q=a.p;int steps=0;
   for(;steps<6;steps++){
    V trial=q+dir*.202f;
    if(!clearStep(q,trial))break;
    q=trial;
   }
   if(!steps)continue;
   float score=.34f*steps+dot(dir,wanted)+.18f*dot(dir,a.dir);
   if(panic&&screened(q,target))score+=1.43f;
   if(score>best){a.dir=dir;best=score;}
  }
  a.check=clockTime+(panic?.214f:.283f);
  a.speed=best> -100?pace:0;
  if(panic&&a.hold-clockTime<1.17f&&screened(a.p,target)){a.hold=clockTime;return;}
 }
 if(!a.speed)return;
 if(!panic&&sq(d)<.42f)a.dir=wanted;
 V q=a.p+a.dir*mn(dt*pace,.154f);
 if(clearStep(a.p,q)){
  a.p=q;a.moving=true;a.stride+=dt*pace*4.38f;
 }else {a.speed=0;a.check=clockTime+.091f;}
}
// Reuse the London walkers' broad phase from this same simulation tick.
// Confirm against an actual oriented piece, not its containing cluster.
static bool fallingParts(State& a,int i){
 return LondonFlee::visit(a.p,[&](int id){
  if(id>=0)return false;
  auto& b=Phys::bodies[~id];
  V torso=a.p+V{0,.86f,0},gap=torso-b.p;
  if(!Phys::together(gap,b.ext+V{.8f,1.52f,.8f}))return false;
  float strength=len(b.v)*clamp(__builtin_sqrtf(b.mass*4),.12f,1.6f);
  if(strength<2.4f)return false;
  for(int n=b.first;n>=0;n=Phys::parts[n].next){
   auto& part=Phys::parts[n];V q=Phys::world(b,part),normal;float depth;
   if(!Phys::together(q-torso,b.r.extent(part.h)+V{.36f,1,.36f}))continue;
   if(strength>=4&&Phys::intersect(q-torso,b.r,part.h,Phys::flat,{.19f,.84f,.19f},normal,depth))
    return Casualties::hit(a,Casualties::debrisContact(a,q),b.v,strength,Casualties::Debris);
   flee(a,i,q);
  }
  return false;
 });
}
static void tick(float dt){
 if(streetMode||!Passage::staff||!(dt>0))return;
 if(!ready)reset();
 if(seen>incidentCursor)seen=0;
 if(incidentCursor-seen>24)seen=incidentCursor-24;
 while(seen<incidentCursor){
  const auto& e=danger[seen++%24];
  if(e.until>clockTime)alarm(e.p,e.r);
 }
 // Nearby London road traffic uses the same oriented footprint as the
 // player hook. Parked vehicles and boats do not participate.
 for(int k=0;k<nNear;k++){
  int i=neighbours[k];if(i>=nRoad||i==riding)continue;
  auto& car=Actors::states[i];if(car.hidden||car.speed<1)continue;
  U kind=seeds[i].kind;if(Cars06::ship(kind))continue;
  vehicle(car.p,car.dir,car.dir*car.speed,halfLength(kind),halfWidth(kind));
 }
 for(int i=0;i<Passage::nStaff;i++){
  State& a=states[i];auto& row=Passage::staff[i];
  if(Casualties::down(a)){Casualties::step(a,dt);continue;}
  if(Phys::moving&&LondonFlee::used&&LondonFlee::nearby(a.p,121)&&fallingParts(a,i))continue;
  if(Phys::pieces&&clockTime>=a.stamp&&LondonFlee::nearby(a.p,110)){
   a.stamp=clockTime+.24f+.01f*(i%9);
   if(Casualties::ground(a.p,1)<a.p.y-.68f){
    Casualties::hit(a,a.p,{0,-4,0},4,Casualties::Debris);
    continue;
   }
  }
  if(a.committed)steer(a,i,dt);
  else if(row.trip>.0001f){
   a.p=staffPose(row,clockTime,a);
   if(sq(a.dir)<.5f)a.dir={1,0,0};
  }
 }
 indexRows();
}
}
