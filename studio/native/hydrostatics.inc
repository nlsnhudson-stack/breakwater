// Integrate vertical forces in seawater-equivalent cubic metres. The
// intact design waterline sets lightship displacement and longitudinal CG.
namespace Hydro {
namespace G=MarineGeometry;
struct Mass {
 float v;V m;
 void add(float amount,V p){v+=amount;m+=p*amount;}
 V centre()const{return m/mx(v,.000001f);}
};
// Exact submerged volume, first moment sampled along the two minor axes.
// Integrating the dominant axis analytically also works on a capsized hull.
static void immerse(Mass& out,Room r,const Frame& f,float y,float density=1){
 float size=G::measure(r)*density;if(size<=0)return;
 V p=(r.lo+r.hi)*.5f,h=(r.hi-r.lo)*.5f;
 auto g=r.sounding(f);
 if(y<=g.mid-g.span())return;
 if(y>=g.mid+g.span()){out.add(size,p);return;}
 V normal=f.undo({0,1,0});
 float w[]={ab(normal.x*h.x),ab(normal.y*h.y),ab(normal.z*h.z)};
 int a=w[0]>w[1]?0:1;if(w[2]>w[a])a=2;
 int b=(a+1)%3,c=(a+2)%3;
 V axis=G::unit(a)*(G::axis(h,a)*(G::axis(normal,a)>0?1.f:-1.f));
 V u=G::unit(b)*(G::axis(h,b)*.57735027f),v=G::unit(c)*(G::axis(h,c)*.57735027f);
 Mass samples={};
 for(int i=-1;i<=1;i+=2)for(int j=-1;j<=1;j+=2){
  V q=p+u*i+v*j;
  float t=clamp(.5f+.5f*(y-f.at(q).y)/mx(.000001f,w[a]),0,1);
  samples.add(t,q+axis*(t-1));
 }
 out.add(size*g.fraction(y),samples.v>0?samples.centre():p);
}
// What never changes: her weight as built, and how it lies about each joint.
static void weigh(int vessel){
 const auto& model=G::profile(vessel);if(model.weighed)return;
 const U type=MarineKit::craft(vessel).type;const Frame level(Damage{});
 Mass hull={};for(int i=0;i<model.count;i++)immerse(hull,model.wet[i],level,0);model.hull={hull.v,hull.m};
 for(int j=0;j<joints(type);j++){
  const float cut=joint(type,j);Mass one={};
  for(int k=0;k<model.count;k++)immerse(one,cut>0?G::clipped(model.wet[k],cut,1000):G::clipped(model.wet[k],-1000,cut),level,0);
  model.ahead[j]={one.v,one.m};
 }
 model.weighed=true;
}
static float angle(float a){return a>3.14159265f?a-6.2831853f:a< -3.14159265f?a+6.2831853f:a;}
static void advance(Damage& d,int vessel,float dt,const Cabin::Water* water,float sea,float bed){
 const auto& model=G::profile(vessel);
 U type=MarineKit::craft(vessel).type;
 bool split=parted(d);weigh(vessel);
 Mass borne[mostCells]={};
 float moment[8]={},scale[8]={};
 bool grounded=true;
 for(int part=0;part<=(split?1:0);part++){
  Frame f(d,part?100:-100);
  float left=split&&part?d.seam:-1000,right=split&&!part?d.seam:1000;
  Mass hull={},lift={},load={};
  Frame upright(Damage{});
  float low=1000,high=-1000;
  auto bounds=[&](Room r){
   auto g=r.sounding(f);low=mn(low,g.mid-g.span());high=mx(high,g.mid+g.span());
  };
  for(int i=0;i<model.count;i++){
   Room r=G::clipped(model.wet[i],left,right);
   if(r.hi.x<=r.lo.x)continue;
   bounds(r);
   if(split){immerse(hull,r,upright,0);immerse(lift,r,f,sea);continue;}
   Mass one={};immerse(one,r,f,sea);if(one.v<=0)continue;lift.v+=one.v;lift.m+=one.m;
   // The part of it on the far side of each joint, for the strain there.
   for(int j=0;j<joints(type);j++){
    const float cut=joint(type,j),near=cut>0?r.lo.x-cut:cut-r.hi.x,far=cut>0?r.hi.x-cut:cut-r.lo.x;
    if(far<=0)continue;if(near>=0){borne[j].v+=one.v;borne[j].m+=one.m;}else immerse(borne[j],cut>0?G::clipped(r,cut,1000):G::clipped(r,-1000,cut),f,sea);
   }
  }
  if(!split){hull.v=model.hull.v;hull.m=model.hull.m;}
  if(hull.v<=0)continue;
  float beam=MarineKit::beam[type],half=MarineKit::length[type];
  if(split)half=.5f*(half+(part?-d.seam:d.seam));
  V anchor=hull.centre();anchor.y=type>=U(MarineKit::Own::firstType)?MarineKit::designOf(type).head->centre:holds[type].roof*.78f;
  load.add(hull.v,anchor);
  for(int i=0;i<bays(type);i++){
   auto& s=model.hold[i];
   if(!d.water[i]||s.bounds.hi.x<=left||s.bounds.lo.x>=right)continue;
   float level=G::level(s,f,d.water[i],left,right);
   for(int j=0;j<s.count;j++)immerse(load,G::clipped(s.wet[j],left,right),f,level,s.share);
  }
  auto& plan=Cabin::plan(vessel);
  for(int i=0;i<plan.count;i++){
   Room r=G::clipped(plan.rooms[i],left,right);if(r.hi.x<=r.lo.x)continue;
   bounds(r);immerse(lift,r,f,sea,.82f);
   if(!water)continue;
   float q=Cabin::fraction(*water,d,plan,i,(r.lo.x+r.hi.x)*.5f);
   if(q>0)immerse(load,r,f,r.level(f,q),.82f);
  }
  V cg=load.centre(),arm=f.turn(lift.centre()-cg);
  float ratio=lift.v/load.v;
  auto& e=d.end[part];
  float& depth=split?e.draft:d.depth;float& fall=split?e.down:d.down;
  float& trim=split?e.tilt:d.trim;float& roll=split?e.roll:d.list;
  float& pitch=split?e.spin:d.trimRate;float& rock=split?e.rock:d.rollRate;
  float accel=9.81f*(1-ratio);
  float zInertia=(beam*beam+anchor.y*anchor.y)*.45f;
  float xInertia=half*half*.38f;
  rock+=dt*(-9.81f*ratio*arm.z*f.c/zInertia-.57f*rock);
  pitch+=dt*(9.81f*ratio*arm.x/xInertia-.68f*pitch);
  fall+=dt*(accel-.58f*fall-.115f*fall*ab(fall));
  roll=angle(roll+dt*rock);trim=angle(trim+dt*pitch);
  // Rotate about the moving centre of mass, including the off-centre
  // lever of a separated end, rather than orbiting the fracture.
  Frame next(d,part?100:-100);
  depth+=fall*dt+next.at(cg).y-f.at(cg).y;
  if(low<bed+MarineKit::height[type]+4.f)
{
   const Frame now(d,part?100:-100);
   if(MarineKit::own(vessel)){
    // The outline touches the sea bed. There are too many pieces to ask each.
    auto& s=MarineKit::design(vessel);low=1000;
    for(U i=0;i<s.head->solids;i++){auto& q=s.solids[i];if(split&&(q.p.x>=d.seam)!=(part==1))continue;auto g=Room{q.p-q.h,q.p+q.h}.sounding(now);low=mn(low,g.mid-g.span());}
    // The bed bears on whatever has touched it, so a ship standing on one
    // end tips over and comes to lie flat.
    if(low<bed&&accel>0){
     Mass touch={};V n=now.undo({0,1,0});
     V foot={clamp(n.x*20,-1,1),clamp(n.y*20,-1,1),clamp(n.z*20,-1,1)};
     for(U i=0;i<s.head->solids;i++){
      auto& q=s.solids[i];if(split&&(q.p.x>=d.seam)!=(part==1))continue;
      auto g=Room{q.p-q.h,q.p+q.h}.sounding(now);float near=low+.3f-(g.mid-g.span());
      if(near>0)touch.add(near*q.h.x*q.h.z,now.at(q.p-V{q.h.x*foot.x,q.h.y*foot.y,q.h.z*foot.z}));
     }
     V lever=touch.centre()-now.at(cg);
     pitch+=dt*accel*lever.x/(xInertia+lever.x*lever.x);
     rock-=dt*accel*lever.z/(zInertia+lever.z*lever.z);
    }
   }else low=lowestPanel(skin(d,vessel),now,split?part:-1);
  }
  if(low>bed+.001f||high>=sea||accel<0)grounded=false;
  if(low<bed){
   depth-=bed-low;
   const float ease=MarineKit::own(vessel)?.94f:.82f;
   fall=0;rock*=ease;pitch*=ease;
  }
  if(!split){
   for(int j=0;j<joints(type);j++){
    float cut=joint(type,j);
    Mass support=borne[j],weight={model.ahead[j].v,model.ahead[j].m};
    const bool ahead=cut>0;
    if(drawn(type)){for(int k=0;k<bays(type);k++)if(ahead?k/2>j:k/2<=j){auto& s=model.hold[k];weight.add(s.capacity*d.water[k],s.centroid);}}
    else for(int k=j;k<4;k+=2){
     auto& s=model.hold[k];weight.add(s.capacity*d.water[k],s.centroid);
    }
    moment[j]=ab((support.m.x-support.v*cut)-(weight.m.x-weight.v*cut));
    scale[j]=hull.v*half;
   }
  }
 }
 if(split){
  d.age=mn(110,d.age+dt);d.strain+=d.bias*dt;d.bias*=1/(1+.34f*dt);
  d.depth=mn(d.end[0].draft,d.end[1].draft);d.down=mn(d.end[0].down,d.end[1].down);
 }else{
  // Overstress at an actual transverse joint. No timer or fill threshold.
  auto& skinData=skin(d,vessel);
  for(int j=0;j<joints(type);j++){
   float seam=joint(type,j),damage=0;if(ab(seam)>60)continue;
   for(int i=0;i<skinData.leaks;i++){
    auto& h=skinData.leak[i];
    damage+=h.height*h.width*clamp(1-ab(h.sill.x-seam)/8,0,1);
   }
   float strength=mx(.012f,.19f*(1-damage/(4*MarineKit::beam[type])));
   if(moment[j]<=scale[j]*strength||scale[j]<=0)continue;
   Frame f(d);d.seam=seam;d.hinge=f.at({seam,0,0}).x;d.prior=d.count;
   d.strain=0;d.bias=mn(3,8*moment[j]/scale[j]);d.engine=1;
   for(auto& e:d.end)e={-f.at({seam,0,0}).y,d.down,d.trim,d.trimRate,d.list,d.rollRate};
   d.age=.0001f;break;
  }
 }
 if(grounded){d.gone=1;d.engine=1;d.down=d.rollRate=d.trimRate=0;for(auto& e:d.end)e.down=e.spin=e.rock=0;}
}
}
