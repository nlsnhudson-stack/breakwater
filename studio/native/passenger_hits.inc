// Body tests and effects stay relative to the cabin. An airliner can travel
// several metres in one tick, so a world-space impact would miss on the next.
static void cabinSpray(Load& l,int part,V p,V dir,float floor,U seed){
 if(Stain::much()<2)return;
 const int count=26;
 for(int j=0;j<count;j++){
  const U h=Phys::mix(seed+U(j)*137u);
  const float size=.006f+.022f*rnd(h)*rnd(h+6);
  V v=dir*((j%3?1.f:-1.f)*(.45f+1.75f*rnd(h+1)))+V{rnd(h+2)-.5f,rnd(h+3)-.25f,rnd(h+4)-.5f}*1.65f;
  const float drop=mx(0,p.y-floor),stop=(v.y+__builtin_sqrtf(v.y*v.y+19.62f*drop))/9.81f;
  l.spray[l.nextDrop++%128]={p,v,floor,size,rnd(h+5),stop,U(simTick),part};
 }
}
static void drawSpray(const Load& l,const A::Attitude* q,const V* o,V eye,float blend){
 if(Stain::much()<2||!l.nextDrop)return;
 for(const auto& d:l.spray){
  const float age=(float(U(simTick)-d.born)+blend)/60;
  if(!d.size||age>18||!l.part[d.part].known||Stain::cabinN>=Stain::cabinMax)continue;
  const float t=mn(age,d.stop);
  V p=d.at+d.v*t-V{0,4.905f*t*t,0};
  const bool floor=t>=d.stop;
  if(floor)p.y=d.floor;
  if(ab(p.x)>A::cabin[l.model].half||A::cutOut(*l.of,{p,0,0}))continue;
  const auto& Q=q[d.part];V world=o[d.part]+Q.rotate(p);
  if(len(world-eye)>35)continue;
  Stain::cabin[Stain::cabinN++]={world,d.size*(floor?2.8f:1.f),floor?Q.y:Q.rotate(d.v-V{0,9.81f*t,0}),floor?0.f:3.f,d.seed,age,mn(1,18-age),0};
 }
}
static bool riderPose(Load& l,int i,const A::Attitude& q,F::Seen& pose,F::Limp& rag){
 const auto& r=l.r[i];
 if(r.how==Nobody||r.how==Flung||(r.how==Going_&&r.leg==4)||spared(l.look[i]))return false;
 pose.foot=q.rotate(r.at);pose.f=q.rotate(r.f);pose.up=q.y;pose.look=l.look[i];
 Kit held=0;
 if(shape(l,i,q,{},Actors::clockTime,1,pose.foot,pose.f,pose.up,pose.stance,held,rag))pose.limp=&rag;
 grip(pose.stance,pose.look,r.pace);
 return true;
}
static bool roundHit(const A::State& a,V from,V dir,float reach,int who){
 Load* cabin=of(a);if(!cabin)return false;
 auto& l=*cabin;
 const auto q=a.orient();
 const V eye=q.rotate(from),d=q.rotate(dir);
 Dolls::prepare();if(!Dolls::ready)return false;
 int first=-1;Met hit={-1,reach,{}};
 for(int i=0;i<l.n+l.crew;i++){
  const auto& r=l.r[i];
  if(r.how==Nobody||r.how==Flung||A::shellOwner(a,r.at.z)!=A::pieceOf(a,who))continue;
  const V c=r.at+V{0,.95f,0}-from;
  const float z=dot(c,dir);const V gap=c-dir*z;
  if(z< -1.6f||z>hit.t+1.6f||dot(gap,gap)>2.56f)continue;
  F::Seen pose{};F::Limp rag;
  if(!riderPose(l,i,q,pose,rag))continue;
  F::Spin spin[F::limbs];V hips,centres[Dolls::ballN];float radii[Dolls::ballN];
  Dolls::posed(pose,hips,spin);Dolls::ballsOf(pose.look,hips,spin,centres,radii);
  auto m=ballHit(eye,d,hit.t,centres,radii);
  if(m.limb>=0){first=i;hit=m;}
 }
 if(first<0)return false;
 auto& r=l.r[first];const int part=partOf(a,r.at.z);
 F::Seen pose{};F::Limp rag;riderPose(l,first,q,pose,rag);
 const U seed=r.who+simTick;
 r.shot=(r.shot==2||critical(pose,hit,d))?2:1;
 impactMark(l.look[first],pose,hit,d,seed);
 const V p=from+dir*hit.t;
 struck(l,p,.12f,false);
 cabinSpray(l,part,p,dir,r.at.y,seed);
 // Start from the pose that was actually hit. A belt still pins the pelvis.
 const bool physical=loosen(l,first,part,r.shot==2?.05f:.36f);
 if(physical)Dolls::hit(r.doll,hit.at,d*2.5f,.28f);
 r.hurt=1;r.fear=1;r.since=simTick;
 if(r.how==Belted)r.how=Out;
 else if(r.how==Standing||r.how==Going_)r.how=physical?Loose:Out;
 return true;
}
