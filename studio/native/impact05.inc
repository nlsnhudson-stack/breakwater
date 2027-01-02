// Terrain impact at the lowest point of the live airframe. Keep wheel
// suspension and uninterrupted belly grooves for shallow, level contacts.
static void impactStart(State& a,V point,float normalSpeed,int part,bool steep){
 if(a.impactTick)return;
 auto q=a.orient();float v=len(a.v),r=fleet[a.model].spec.radius;
 a.impactTick=a.age;a.impactSite=point;a.impactV=a.v;
 a.impactMat=Terrain::surface(point)>=0?1:2;
 a.impactSpeed=mx(normalSpeed,v*.24f);
 if(!a.crashed)crash(point,true,false);
 ++a.impacts;a.assist=a.carrying=0;a.gearLost=1;
 float punch=clamp((a.impactSpeed-6)/mx(34,speed(a.model)*.56f),0,1);
 crashFlash(point,a.impactV,clamp(.12f+punch,.12f,1),a.impactMat);
 if(!steep)return;
 float side=dot(q.x,point-a.p)<0?-1.f:1.f;
 // Release the contact-side assembly first. Drag on the embedded end
 // creates a bending moment at the next frame, then the rear joint.
 auto failLater=[&](int k,int ticks){
  if(a.piece[k].away||(!a.model&&k==5))return;
  auto& s=a.spar[k];
  if(!s.due||s.due>a.age+ticks)s.due=a.age+ticks;
 };
 int near=side<0?2:3;
 if(part&&normalSpeed>7)failLater(part,1);
 if(punch>.16f){failLater(near,2);failLater(near+2,1);}
 if(punch>.31f){failLater(5-near,5);failLater(7-near,3);}
 if(punch>.48f)failLater(1,7+int(4*(1-punch)));
 V local=q.inverse(point-a.p);float l=length(a.model);
 a.opened=int(side);a.load=punch;
 if(punch>.09f){
  float z=clamp(local.z,-.39f*l,.37f*l);
  if(mapMode){
   // The belly splits along its length where it grinds, and the shell cracks round a frame.
   slit({side*.34f*r,-r,z},{.13f*r,.16f*r,l*(.022f+.05f*punch)});
   if(punch>.22f)slit({side*r,-.35f*r,z+.05f*l},{.55f*r,.80f*r,.10f+.08f*r*punch});
   if(punch>.35f)slit({-side*.3f*r,-r,.13f*l},{.12f*r,.15f*r,.05f*l});
   if(punch>.6f)slit({-side*r,-.1f*r,-.17f*l},{.5f*r,.85f*r,.12f+.10f*r*punch});
  }else{
  wound({side*.89f*r,-.2f*r,z},{.73f*r,.94f*r,.081f*l});
  if(punch>.35f){
   wound({-side*r,.26f*r,-.21f*l},{.6f*r,1.03f*r,.085f*l});
   wound({.62f*r,-.5f*r,.08f*l},{.74f*r,.63f*r,.092f*l});
  }}
  for(int i=0;i<1+int(4*punch);i++){
   V station={side*(i%2?-1.f:1.f)*r*.58f,0,(i-2)*l*.074f};
   V fling=q.rotate({(i%2?-1.f:1.f)*(5+i),1.6f*i,3.f});
   loosenSeat(station,a.v*.82f+fling);
  }
 }
 // No stable equilibrium on a point. A small off-axis buckle resolves
 // the singular head-on case, preserving the incoming plane of motion.
 if(ab(q.z.y)>.52f){
  V tip=V{a.v.x,0,a.v.z};if(len(tip)<1)tip=q.x*side+q.y*.23f;
  a.omega+=norm(cross({0,1,0},tip))*(.34f+1.03f*punch);
 }
}
// A direct strike transfers momentum in pairContact. Delayed structural
// failures depend on the change in this hull's velocity, so a light
// aircraft and a heavy one need not sustain the same damage.
static void airFracture(State& a,V site,V incoming){
 Bind use(a);auto q=a.orient();V local=q.inverse(site-a.p);
 float l=length(a.model),r=fleet[a.model].spec.radius;
 float loss=len(incoming-a.v);
 float load=clamp((loss-12)/mx(27,speed(a.model)*.68f),0,1);
 if(load<.1f)return;
 float side=local.x<0?-1.f:1.f;
 a.opened=int(side);a.load=mx(a.load,load);
 if(local.z<-.26f*l)a.crush=mx(a.crush,.117f*l*load);
 float z=clamp(local.z,-.36f*l,.34f*l);
 if(mapMode){slit({side*r,0,z},{r*.5f,r*.75f,l*(.010f+.034f*load)});if(load>.45f)slit({-side*r,-.4f*r,z*.52f},{.3f*r,.55f*r,l*.02f});}
 else{wound({side*r*.66f,0,z},{r*.79f,r*.98f,l*(.028f+.067f*load)});
 if(load>.45f)wound({-side*r*.71f,-.38f*r,z*.52f},{.63f*r,.73f*r,l*.07f});}
 for(int i=0;i<1+int(load*4);++i){
  V seat={((i&1)?-1.f:1.f)*side*r*.51f,0,z*(.69f-.21f*i)};
  loosenSeat(seat,incoming+q.rotate({seat.x*6.f,4,0}));
 }
 auto buckle=[&](int part,int delay){
  if(a.piece[part].away||(!a.model&&part==5))return;
  int& due=a.spar[part].due;
  if(!due||due>a.age+delay)due=a.age+delay;
 };
 int near=side<0?2:3;
 if(load>.34f)buckle(near+2,2);
 if(load>.52f)buckle(near,3+int(8*(1-load)));
 if(load>.77f){buckle(5-near,7);buckle(1,13+int(12*(1-load)));}
}
static void crumple(State& a){
 if(!a.impactTick||a.age-a.impactTick>14||a.impactV.y>=-7)return;
 float axial=mx(0,dot(a.impactV,-a.orient().z));
 float damage=length(a.model)*.161f*clamp((axial-9)/60,0,1)*clamp(-a.impactV.y/30,0,1);
 // Keep the impact severity for the finish and injury rules.
 float t=clamp(float(a.age-a.impactTick)/14.f,0,1);
 a.crush=mx(a.crush,damage*t*(2-t));
}
struct GroundPoint{V at,arm;float d;int k;};
// Convert normal impact and a small share of sliding work into the
// terrain editor's existing scale. A 46 tonne airframe is the reference.
static float terrainLoad(float normal,float slide){
 float mass=massFor(0);
 float speed=__builtin_sqrtf(normal*normal+.12f*slide*slide);
 Materials::Strike strike(mass,speed);
 return clamp(2.78f*__builtin_sqrtf(2*strike.energy/46.f),0,990);
}
static bool groundStrike(State& a,V prev,V& next,float dt){
 auto q=a.orient();auto& m=fleet[a.model];
 float l=length(a.model),r=m.spec.radius;
 // Stay on the normal gear path until a hard, tilted part actually arrives.
 if(!a.impactTick&&ab(q.z.y)<.147f&&ab(q.x.y)<.21f&&q.y.y>.86f)return false;
 // One that has slid in flat stays on the simple path, unless an end of it has dug in since.
 if(a.impactTick&&a.restTicks<0){if(!mapMode||(ab(q.z.y)<.05f&&ab(q.x.y)<.12f)||a.age-a.impactTick<40||dot(a.v,a.v)>81)return false;a.restTicks=0;}
 if(next.y>mx(l,span(a.model))*.67f+4)return false;
 GroundPoint g[128];int n=0;float deepest=-100;int first=0;
 for(U i=0;i<m.spec.samples;i++){
  auto p=m.probe[i];int f=fragment(a,p);
  if(a.piece[f].away||cutOut(a,p))continue;
  float radius=wing(p.part)?mn(wingRadius[a.model],p.r):p.r*.94f;
  V arm=q.rotate(probeLocal(a,p))-V{0,radius,0};
  V tip=next+arm;
  if(tip.y>.31f)continue;
  float h=mx(-4,runway({tip.x,1.35f,tip.z},9));
  float depth=h-tip.y;
  if(depth<-.025f)continue;
  if(depth>deepest){first=n;deepest=depth;}
  g[n++]={{tip.x,h,tip.z},arm,depth,p.part};
 }
 if(!n||deepest<-.003f){
  if(a.impactTick){a.grounded=0;a.restTicks=0;return true;}
  return false;
 }
 auto hit=g[first];V up={0,1,0};
 float strike=mx(0,-(a.v+cross(a.omega,hit.arm)).y);
 float horizontal=len(V{a.v.x,0,a.v.z});
 bool fresh=!a.impactTick;
 if(fresh&&strike<.1f&&deepest<.004f&&!a.crashed)return false;
 impactStart(a,hit.at,strike,hit.k,true);
 a.grounded=1;
 if(fresh||strike>4||horizontal>10){
  float force=terrainLoad(strike,horizontal);
  V old=hit.at+prev-next;old.y=hit.at.y;
  if(force>10&&execute({simTick,-5,hit.at,old,clamp(force,0,990)},true)){
   // Displace the shoulders under the compressed cross-section. Every
   // stamp samples its current surface and is replayed as an ordinary edit.
   if(fresh&&strike>24&&!hit.k){
    float width=clamp(r*clamp(strike*.015f,.32f,1.f),.65f,3.2f);
    V along=horizontal>.4f?norm(V{a.v.x,0,a.v.z}):V{0,0,-1};
    V across={-along.z,0,along.x};
    for(int j=-2;j<=2;j++){
     V edge=hit.at+across*(width*.47f*j);
     edge.y=runway({edge.x,1.35f,edge.z},9);
     if(ab(edge.y-hit.at.y)>1.35f)continue;
     float reach=width*(1-.124f*j*j);
     execute({simTick,-5,edge+along*reach,edge-along*(.22f*reach),clamp(force*(.91f-.09f*j*j),0,990)},true);
    }
   }
   float after=mx(-4,runway({hit.at.x,1.35f,hit.at.z},9));
   deepest=mx(0,deepest-(hit.at.y-after));a.impactSite.y=mn(a.impactSite.y,after);
  }
  if(!fresh&&a.age%5==0)puff({hit.at,clamp(.18f+strike*.03f,.18f,.79f),0x8a7f71,1});
 }
 // Effective mass at each contact includes pitch and roll inertia. Use
 // two manifold sweeps in opposite order, preserving angular momentum.
 float invI=1/mx(1.2f,l*l*(a.snapped?.042f:.077f));
 float friction=a.impactMat==1?.51f:.32f;
 for(int j=0;j<2;j++)for(int i=0;i<n;i++){
  auto& c=g[(first+(j?n-i:i))%n];
  if(c.d<deepest-.12f&&!fresh)continue;
  V rel=a.v+cross(a.omega,c.arm);
  if(rel.y>=0)continue;
  V torque=cross(c.arm,up);
  float push=-rel.y*(1+(rel.y<-6?.066f:0.f))/(1+dot(torque,torque)*invI);
  V tangent={rel.x,0,rel.z};
  V impulse=up*push-norm(tangent)*mn(friction*push,len(tangent)/(1+invI*dot(c.arm,c.arm)));
  a.v+=impulse;a.omega+=cross(c.arm,impulse)*invI;
 }
 a.omega=limit(a.omega,3.4f);
 // A wing that digs in turns the wreck over. It crumples as it does so, and
 // the longer the aircraft the less of that comes back as a bounce.
 if(mapMode){const float most=mx(1.7f,60/l);if(a.v.y>most){a.omega=a.omega*(.5f+.5f*most/a.v.y);a.v.y=most;}}
 if(fresh&&strike>14&&q.z.y>.5f&&!hit.k){
  float axial=mx(0,dot(a.impactV,-q.z));
  float stroke=l*.161f*clamp((axial-9)/60,0,1)*clamp(-a.impactV.y/30,0,1);
  float closing=mn(strike*.31f,stroke*5.f*q.z.y);
  a.v.y=mn(a.v.y,-closing);
 }
 // Compress into the soil at the first strike. Correct overlap along
 // the surface normal only, so the rest of the motion remains continuous.
 // Sliding into a bank or a quay it grinds its way up, and pays for it in
 // speed. It is never set down on top of it all at once.
 const float most=.10f+(.15f*horizontal+mx(0,prev.y-next.y)/dt)*dt;
 if(mapMode&&!fresh&&deepest>most){
  const float keep=1/(1+dt*mn(9.f,2.4f*(deepest-most)));a.v.x*=keep;a.v.z*=keep;
  if(a.age%3==0&&horizontal>6)puff({hit.at,clamp(.3f+horizontal*.006f,.3f,1.f),0x8f8677,PuffVisualOnly|1048576u|3u,V{a.v.x*.25f,2.5f,a.v.z*.25f}});
  deepest=most;
 }
 next.y+=mx(0,deepest-.018f);
 // Friction opposes SLIP at the active contact. Damping the speed
 // of the centre of mass here used to pin a tall body above its nose.
 V slip=a.v+cross(a.omega,hit.arm);slip.y=0;
 float slipSpeed=len(slip);
 if(ab(q.z.y)>.32f&&a.snapped&&hit.arm.y<-l*.13f){
  V lever=V{-hit.arm.x,0,-hit.arm.z};
  float offset=len(lever);
  if(offset<.14f*r)lever=q.x*float(a.opened)*(.14f*r);
  V axis=norm(cross(up,lever));
  // Gravity about the supported end with the parallel-axis term.
  // Keep the transverse motion corresponding to that rotation.
  float drop=9.81f*len(lever)/(1/invI+dot(hit.arm,hit.arm));
  float turn=dot(axis,a.omega);
  if(turn>=-.04f&&turn<.62f){
   float delta=dt*drop;
   a.omega+=axis*delta;
   a.v-=cross(axis*delta,hit.arm);
  }
 }
 if(horizontal>.2f){a.skidDistance+=slipSpeed*dt;
  float drag=mx(0,1-dt*(.56f+5.2f/horizontal)*clamp(slipSpeed/horizontal,0,1)*clamp(1.1f-ab(q.z.y)*2,0,1));
  a.v.x*=drag;a.v.z*=drag;
 }
 if(ab(q.z.y)<.16f&&len(a.v)<2.5f){a.omega=a.omega*.78f;a.v=a.v*.83f;}
 if(ab(q.z.y)<.16f&&len(a.v)<.34f&&len(a.omega)<.15f){
  if(++a.restTicks>8){a.v=a.omega={};a.skid=0;}
 }else a.restTicks=0;
 return true;
}
