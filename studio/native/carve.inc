// Original 1.9.3 material table from world.gd. Cut radii are effective radii
// at the surface. Tool selection adjusts the input radius for the first layer.
static float volume(V size){return size.x*size.y*size.z;}
static int materialOf(int row){return int(boxes[row].flags&255u);}
static float biteRadius(int code){return Materials::get(code).toolRadius;}
static float biteReach(int code){return float(Materials::get(code).reach);}
static float cutDensity(int code){return Materials::get(code).density;}
static float reach(int row,float r){return biteReach(materialOf(row))*r;}
// Work is measured in equivalent cubic metres of concrete. A second pass
// through empty space, or through airborne chips, pays no additional work.
static float resistanceOf(const Box& box){
 U flags=box.flags;

 // Building layers: structure resists, interior/opening give way.
 return Materials::get(flags).resistance*((flags&256u)?3.25f:1.f)*
        Layers06::policyForRow(box).hardness;
}
static float hardness06(int row){return resistanceOf(boxes[row]);}
// A motor contact may only retain a material flag word. Keep that
// distinct from map row IDs, including for synthetic material tests.
static float hardnessForFlags(U flags){
 return resistanceOf({{},{},0,1,flags});
}
struct CutResult {float lostVolume,lostMass;int rows,posts;float work;};
static CutResult lastDamage;
static int majorAxis(V s){return s.x<s.y?(s.y<s.z?2:1):(s.x<s.z?2:0);}
static int minorAxis(V s){return s.x<s.y?(s.x<s.z?0:2):(s.y<s.z?1:2);}
static void setAxis(V& s,int i,float value){if(i==0)s.x=value;else if(i==1)s.y=value;else s.z=value;}
static float gridRound(float a){return a<0?-fl(.5f-a):fl(a+.5f);}
static float snapCell(float a,float q){return fl(a/q+.5f)*q;}
static int ceilCut(float a){return -fl(-a);}
static float longest(V v){return mx(v.x,mx(v.y,v.z));}
static bool isPunch(V v,float r,int mode){return !mode&&dot(v,v)>108.f&&ab(v.y)<len(v)*.79f&&r>.59f;}
constexpr float blastGlass=2.9f;
static double affectedRadius(int row,float radius,int mode){
 // Building layers: glazing/interior bite wider, structure narrower.
 float layerBite=Layers06::policyForRow(boxes[row]).bite;
 if(mode!=2)return reach(row,radius)*layerBite;
 // Godot computes BREAK and the pressure response in double precision.
 // A rounded radius can flip a half-course tie in the staggered joints.
 auto& profile=Materials::get(materialOf(row));
 double r=double(radius)*profile.reach*profile.blast;
 // The shock takes the windows out well beyond the hole.
 if(mapMode&&materialOf(row)==5&&boxes[row].s.x*boxes[row].s.y+boxes[row].s.z*boxes[row].s.y>.12f)r=mx(float(r),radius*blastGlass);
 return (boxes[row].flags&256?r*.8:r)*layerBite;
}
// Two-pass material partition. Worker callbacks only read immutable part
// bounds. They write to disjoint offsets; scene references commit in hit order.
namespace Patch {
struct Leaf {V p,h;bool cut;};
struct Request {
 V lo,s,hit;
 float unit;
 double rad;
 int row,rigid,part,mode,first,n;
 bool detached;
 V travel; // half of an edge sweep, in this part's rest frame
};
// GDScript computes scalar rows in double precision even though the
// vectors passed through its AABB API are float. This matters where a
// coarse-grain sine sample is nearly on a course or voxel boundary.
extern "C" double sin(double),cos(double);
struct Operation {
 static int down(double x){return int(x)-(x<int(x));}
 static double nearest(double x){return x<0?-down(.5-x):down(.5+x);}
 static double lower(double x,double y){return x<y?x:y;}
 static double upper(double x,double y){return x>y?x:y;}
 Request w;Leaf* output;int count;
 void leaf(V lo,V size,bool removed){
  if(size.x<=0||size.y<=0||size.z<=0)return;
  if(output){V half=size*.5f;output[count]={lo+half,half,removed};}
  ++count;
 }
 void strip(V lo,V hi,bool removed=false){leaf(lo,hi-lo,removed);}
 // Port of native/breakwater.cpp Partition::split. Keep the same longest
 // axis tie break, open near boundary and final centre-distance tolerance.
 void partition(V p,V d){
  V h=d*.5f,q=mag((p+h)-w.hit),near=most({},q-h),away=q+h;
  double rr=double(w.rad)*w.rad;
  if(dot(near,near)>=rr){leaf(p,d,false);return;}
  int k=majorAxis(d);
  if(dot(away,away)<=rr||axis(d,k)<=w.unit){
   bool outside=axis(d,k)<=w.unit&&len(q)>double(w.rad)+double(w.unit)*.16;
   leaf(p,d,!outside);return;
  }
  float half=axis(d,k)*.5f;setAxis(d,k,half);
  partition(p,d);partition(p+flat.col(k)*half,d);
 }
 // A material-shaped 10 cm bite. The grid is in original part coordinates
 // so a repeated blow cannot heal or offset a previous cut as a body turns.
 void bite(int m){
  constexpr float grid=.10f;
  V lo=w.lo,hi=lo+w.s,p=w.hit,shape={1,1,1};float r=w.rad;
  if(m==3)shape={1.24f,.79f,1.24f};
  if(m==4)shape={.93f,.93f,.93f};
  if(m==5)shape={1.025f,1.025f,1.025f};
  if(m==6){shape={.83f,.83f,.83f};setAxis(shape,majorAxis(w.s),1.36f);}
  V start{},end{};
  for(int k=0;k<3;k++){
   float mid=gridRound(axis(p,k)/grid)*grid,e=ceilCut(axis(shape,k)*r/grid)*grid;
   setAxis(start,k,mx(mid-e,axis(lo,k)));setAxis(end,k,mn(mid+e,axis(hi,k)));
  }
  if(start.x>=end.x||start.y>=end.y||start.z>=end.z){leaf(lo,w.s,false);return;}
  V low=lo,upper=hi;
  for(int k=0;k<3;k++){
   V a=upper,b=low;setAxis(a,k,axis(start,k));setAxis(b,k,axis(end,k));
   strip(low,a);strip(b,upper);
   setAxis(low,k,axis(start,k));setAxis(upper,k,axis(end,k));
  }
  for(double z=start.z;z<end.z;){
   double top=lower(double(end.z),(down(z/.1+.001)+1)*.1);
   if(top<=z)top=lower(double(end.z),z+.1);
   for(double y=start.y;y<end.y;){
    double high=lower(double(end.y),(down(y/.1+.001)+1)*.1);
    if(high<=y)high=lower(double(end.y),y+.1);
    double dy=((y+high)*.5-p.y)/shape.y,dz=((z+top)*.5-p.z)/shape.z;
    double grain=sin(down(z*10.01)*6.73+down(y*10.01)*2.41);
    double local=r;
    if(m==0)local*=.957+.082*grain;
    else if(m==3)local*=int(nearest(y/.1))%3==0?1.08:.978;
    else if(m==5)local*=.93+.113*grain;
    double room=local*local-dz*dz-dy*dy;
    double width=room>0?__builtin_sqrt(room)*shape.x:0;
    float left=clamp(float(nearest((p.x-width)/.1)*.1),start.x,end.x);
    float right=clamp(float(nearest((p.x+width)/.1)*.1),start.x,end.x);
    if(right-left>.001f){
     strip({start.x,float(y),float(z)},{left,float(high),float(top)});
     strip({right,float(y),float(z)},{end.x,float(high),float(top)});
     strip({left,float(y),float(z)},{right,float(high),float(top)},true);
    }else strip({start.x,float(y),float(z)},{end.x,float(high),float(top)});
    y=high;
   }
   z=top;
  }
 }
 bool thin(int m){
  if(w.detached||boxes[w.row].flags&(512u|2048u|16384u))return false;
  if(m!=3&&m!=5&&m!=6&&!(w.mode==2&&(m==0||m==4||m==7)))return false;
  int d=minorAxis(w.s);
  return ab(axis(w.lo+w.s*.5f-w.hit,d))+.5f*axis(w.s,d)<w.rad*.89f&&axis(w.s,d)<mn(w.rad*.94f,1.24f)&&longest(w.s)>.21f;
 }
 // breach.gd plane cuts leave full side piers and trim only the strips
 // bordering the void. Fine blows and blasts have separate edge profiles.
 void breach(int m){
  V lo=w.lo,hi=lo+w.s,p=w.hit;
  int d=minorAxis(w.s),u=d==0?2:0,v=d==1?2:1;
  bool blast=w.mode==2,grain=m==6&&axis(w.s,u)>axis(w.s,v);
  double depth=axis(lo+w.s*.5f,d),gap=axis(p,d)-depth;
  double radius=__builtin_sqrt(upper(0,double(w.rad)*w.rad-gap*gap)),cell=blast?upper(.1,radius/15.):.1;
  double wide=m==6?(grain?1.19:.86):1.,tall=m==6?(grain?.83:1.16):m==3?.91:1.;
  double base=axis(lo,v),end=axis(hi,v),low=axis(lo,u),high=axis(hi,u);
  double y0=upper(base,down((axis(p,v)-radius*tall*1.1)/cell)*cell);
  double y1=lower(end,-down(-(axis(p,v)+radius*tall*1.1)/cell)*cell);
  struct Row {double b,t,l,r;};Row rows[64];int n=0;
  double left=high,right=low;
  for(double y=y0;y<y1-.0004;){
   int index=down(y/cell+.0001);double top=lower(y1,(index+1)*cell);
   if(top<=y+.0001)top=lower(y1,y+cell);
   double delta=((top+y)*.5-axis(p,v))/tall;
   double width=wide*__builtin_sqrt(upper(0,radius*radius-delta*delta));
   double phase=index*7.191+depth*1.37,rag=cell*(blast?.6:.41);
   if(m==5)rag*=1.72;if(m==6&&grain)rag*=2.1;
   auto snap=[](double x,double unit){return down(x/unit+.5)*unit;};
   double x0=snap(axis(p,u)-width-rag*sin(phase*3.13),cell);
   double x1=snap(axis(p,u)+width+rag*cos(phase*4.31),cell);
   if(m==3){
    double shift=cell*(index&1);
    x0=snap(x0-shift,2*cell)+shift;x1=snap(x1-shift,2*cell)+shift;
   }
   x0=lower(upper(x0,low),high);x1=lower(upper(x1,low),high);
   if(width>0&&x1>x0+.0004){
    if(x0-low<.021)x0=low;if(high-x1<.021)x1=high;
    left=lower(left,x0);right=upper(right,x1);
    if(n&&rows[n-1].l==x0&&rows[n-1].r==x1&&__builtin_fabs(rows[n-1].t-y)<.0001)rows[n-1].t=top;
    else if(n<64)rows[n++]={y,top,x0,x1};
    else {partition(lo,w.s);return;}
   }
   y=top;
  }
  if(!n){leaf(lo,w.s,false);return;}
  auto add=[&](double a,double b,double y,double top,bool cut=false){
   if(b-a<.0004||top-y<.0004)return;
   // Subtract before rounding to float. The uncut depth of a leaf must
   // remain exact even when its source wall is kilometres from the origin.
   V start=lo,size=w.s;
   setAxis(start,u,float(a));setAxis(start,v,float(y));
   setAxis(size,u,float(b-a));setAxis(size,v,float(top-y));
   leaf(start,size,cut);
  };
  add(low,left,base,end);add(right,high,base,end);
  double y=base;
  for(int j=0;j<n;j++){
   auto& row=rows[j];add(left,right,y,row.b);add(left,row.l,row.b,row.t);add(row.r,right,row.b,row.t);
   add(row.l,row.r,row.b,row.t,true);y=row.t;
  }
  add(left,right,y,end);
 }
 void swept(int material);
 int run(){
  int code=materialOf(w.row);
  if(w.mode==4)swept(code);
  else if(w.mode==3){
   // A later shock can split a large, previously liberated chip in two.
   V size=w.s;int d=majorAxis(size);setAxis(size,d,.5f*axis(size,d));
   leaf(w.lo,size,true);leaf(w.lo+(w.s-size),size,true);
  }else if(w.mode&&thin(code))breach(code);
  else if(w.mode==1)bite(code);
  else partition(w.lo,w.s);
  return count;
 }
};
#include "fracture06.inc"
#include "fracture06_edges.inc"
static Pool<Request> jobs;
static Pool<Leaf> leaves;
static Request request(int row,V p,V h,V hit,double rad,int mode,bool punch,int rigid=-1,int part=-1,bool detached=false){
 int m=materialOf(row);
 bool fine=punch&&(m==3||m==5)&&boxes[row].group&&h.y>.225f;
 float unit=mode==2?clamp(rad*.167f,.145f,.52f):fine?clamp(rad*.174f,.135f,.59f):clamp(rad*.251f,.193f,1.65f);
 if(!mode&&rad>2.3)unit*=1.16f;
 if(!StreetBreak::source(row)&&mode!=1&&(moving>5000||parts.n>90000))unit*=1.35f;
 return {p-h,h*2,hit,unit,rad,row,rigid,part,mode,0,0,detached};
}
static void countLeaves(int first,int end){
 for(int j=first;j<end;j++){auto& r=jobs[j];r.n=Operation{r,nullptr,0}.run();}
}
static void writeLeaves(int first,int end){
 for(int j=first;j<end;j++){auto& r=jobs[j];Operation{r,&leaves[r.first],0}.run();}
}
static void plan(){
 if(!jobs.n)return;
 if(jobs.n>=24)parallel(jobs.n,12,countLeaves);else countLeaves(0,jobs.n);
 int n=0;
 for(int i=0;i<jobs.n;i++){jobs[i].first=n;n+=jobs[i].n;}
 leaves.need(n);leaves.n=n;
 if(jobs.n>=24)parallel(jobs.n,12,writeLeaves);else writeLeaves(0,jobs.n);
}

// Compact only face-matched leaves. Exterior and interior occupy exactly
// the same volume as before combining. Never join across a cut line.
static int merge(Leaf* a,int n,int mode,bool keepCourses){
 if(n<2)return n;
 for(int pass=0;pass<3;pass++){
  int used=0;
  for(int j=0;j<n;j++){
   auto x=a[j];
   if(keepCourses&&!x.cut){a[used++]=x;continue;}
   int start=used>24?used-24:0;bool joined=false;
   for(int k=used-1;k>=start;k--){
    auto& y=a[k];if(x.cut!=y.cut)continue;
    V d=mag(y.p-x.p),delta=mag(y.h-x.h),gap=mag(d-y.h-x.h);
    int axis=majorAxis(d);
    V other=d+delta;setAxis(other,axis,0);
    if(longest(other)>.00015f||Phys::axis(gap,axis)>.00018f)continue;
    V lo=least(x.p-x.h,y.p-y.h),hi=most(x.p+x.h,y.p+y.h);
    if(x.cut&&mode==3)continue;
    if(x.cut&&mode==1&&longest(hi-lo)>.18f)continue;
    y.p=(lo+hi)*.5f;y.h=(hi-lo)*.5f;joined=true;break;
   }
   if(!joined)a[used++]=x;
  }
  if(used==n)break;
  n=used;
 }
 return n;
}
static float lost(Leaf* a,int n){
 float v=0;for(int i=0;i<n;i++)if(a[i].cut)v+=8*volume(a[i].h);
 return v;
}
static Pool<Leaf> loose;
// The cut leaves are the exact hole, but are often giant internally.
// Divide detached solids independently of the split tree to avoid the
// square contour of the octant tests. Never discard a fractured volume.
static void crumble(V p,V h,int m,int mode,float target,U seed,bool street,int depth=0){
 V limit{target,target*.89f,target};
 if(mode==1)limit={target,target,target};
 else if(m==3)limit={target,target*.49f,target};
 else if(m==5)limit={target*.83f,target*.72f,target*.83f};
 else if(m==6){
  limit=limit*.55f;setAxis(limit,majorAxis(h),target*1.45f);
 }
 if(mapMode&&mode!=1&&(m==4||m==6)){limit=V{target,target,target}*(m==4?.6f:.55f);setAxis(limit,majorAxis(h),target*Materials::ways(m).grain);}
 if(street)limit=least(limit,{2.12f,2.12f,mapMode&&m==4?3.2f:2.12f});
 V ratio={2*h.x/limit.x,2*h.y/limit.y,2*h.z/limit.z};int axis=majorAxis(ratio);
 if(depth>=16||longest(ratio)<=1.f||loose.n>4096){loose.add({p,h,true});return;}
 float f=mode==1?.5f:.35f+.30f*noise(seed+depth*163u);
 if(m==3&&axis==1&&target<=.34f&&h.y>.098f)f=clamp(gridRound(h.y*9.5f)/(2*h.y*9.5f),.32f,.68f);
 V first=h,second=h;
 setAxis(first,axis,Phys::axis(h,axis)*f);
 setAxis(second,axis,Phys::axis(h,axis)*(1.f-f));
 crumble(p-(h-first),first,m,mode,target,seed*23u+35u,street,depth+1);
 crumble(p+(h-second),second,m,mode,target,seed*47u+27u,street,depth+1);
}
static float massOf(int row,V h){return 8.f*volume(h)*cutDensity(materialOf(row));}
static void setSingle(int id,int row,V center,V h,bool pinned){
 changed06(id);int slot=bodies[id].first;
 auto& b=bodies[id];b={};b.first=slot;
 parts[slot]={center,h,row,-1};
 b.base=row;b.owner=boxes[row].group/100;b.story=boxes[row].group%100;
 b.material=materialOf(row);b.mass=mx(.035f,massOf(row,h));
 b.p=b.center=b.prev=center;b.ext=b.half=h;b.r=flat;b.anchor=-1;
 b.pinned=b.asleep=pinned;
}
static int insertSingle(int row,V p,V h,bool pinned,int reuse){
 int id=reuse<0?body(row,pinned):reuse;
 if(reuse<0)bodies[id].first=parts.add({p,h,row,-1});
 setSingle(id,row,p,h,pinned);return id;
}
static void remap(int i,const Rigid& parent){
 auto& b=bodies[i];V d=parent.r.turn(b.center-parent.center);
 b.r=parent.r;b.p=b.prev=parent.p+d;b.ext=b.r.extent(b.half);
 b.oldYaw=b.yaw=parent.yaw;b.oldTilt=b.tilt=parent.tilt;
 b.oldPitch=b.pitch=parent.pitch;b.spinPitch=parent.spinPitch;
 V omega=rotation(parent.yaw,0).z*parent.roll+V{0,parent.spin,0}+parent.r.x*parent.spinPitch;
 b.v=parent.v+cross(omega,d);
 b.spin=parent.spin;b.roll=parent.roll;
}
static void refit(int i,const Rigid& parent){
 changed06(i);
 auto& b=bodies[i];V lo{1.e7f,1.e7f,1.e7f},hi=-lo;
 float mass=0,biggest=-1;
 for(int k=b.first;k>=0;k=parts[k].next){
  auto& q=parts[k];lo=least(lo,q.at-q.h);hi=most(hi,q.at+q.h);
  float amount=massOf(q.src,q.h);mass+=amount;
  if(amount>biggest){biggest=amount;b.base=q.src;b.material=materialOf(q.src);}
 }
 b.mass=mx(.035f,mass);b.center=(lo+hi)*.5f;b.half=(hi-lo)*.5f;
 remap(i,parent);
 // The remainder keeps its orientation and current support. An anchored
 // fragment already has its own independent reference in the scene.
 if(!parent.core){b.asleep=false;b.quiet=b.friction=b.rest=0;b.anchor=-1;}
}
static int detachSlot(int id,int k,int row){
 auto& b=bodies[id];int before=-1;
 for(int slot=b.first;slot>=0;slot=parts[slot].next){
  if(slot!=k){before=slot;continue;}
  if(before<0){
   if(parts[k].next<0)return id;
   b.first=parts[k].next;
  }else parts[before].next=parts[k].next;
  int next=body(row,false);bodies[next].first=k;parts[k].next=-1;return next;
 }
 return -1;
}
struct Impact {
 V p,v;float r,energy;int mode;bool punch;
 int exitRow;float exitDepth,punchLoss;
 int pieces,rows,details;
 V flying;
};
static Impact event(V p,V v,float radius,float energy,int mode){
 return {p,v,radius,energy,mode,isPunch(v,radius,mode),-1,-1.e9f,0,0,0,{}};
}
static void releaseChip(int id,const Impact& a,int row){
 auto& b=bodies[id];
 U seed=mix(row*3323u+id*6719u+frame*9631u);
 const bool sawn=dot(a.flying,a.flying)>1;V direction=norm(sawn?a.flying:a.v),depart=norm(b.p-a.p),side=norm(cross(direction,ab(direction.y)<.96f?V{0,1,0}:V{0,0,1}));
 float speed=len(a.v),spark=noise(seed),spread=noise(seed+1);
 V tumble{(noise(seed+4)-.5f)*5,1+3*spread,(noise(seed+5)-.5f)*5};
 if(mapMode&&a.mode!=1&&!sawn){
  // One law for everything that breaks something. What strikes brings its way,
  // its speed and its size, and the material answers in its own manner. Pressure
  // throws outwards from where it was let off. What flies carries pieces along
  // with it, and as it goes in the skin of the wall bursts back past it.
  const auto& way=Materials::ways(b.material);const float heavy=way.fling/(1+.16f*b.mass),big=clamp(__builtin_sqrtf(a.r/2.6f),.45f,1.7f);V go{};
  const int d=minorAxis(boxes[row].s);const V face=flat.col(d);
  if(a.mode==2){
   go=depart*((4+12*spark)*a.energy*big);const float out=dot(go,face),sign=dot(face,direction)>0?-1.f:1.f;
   // Pressure finds the open side: a wall goes away from it, not along it.
   if(ab(out)<3.6f*big)go+=face*((noise(seed+8)<.66f?-sign:sign)*(3.6f+1.8f*spark)*big-out);
   go.y=mx(go.y,-.35f*ab(go.y))+(1.2f+2.6f*spread)*big;
  }else{
   const float carry=clamp(speed*.2f,1.2f,32.f);const float front=dot(a.p-b.p,direction);
   const V fan=depart-direction*dot(depart,direction);
   if(front>-.1f*a.r&&speed>12&&noise(seed+8)<.42f)go=direction*(-carry*(.22f+.38f*spark))+fan*(carry*(.35f+.4f*spread))+V{0,carry*.10f,0};
   else go=direction*(carry*(.5f+.95f*spark))+fan*(carry*(.16f+.28f*spread));
  }
  b.v+=(go+tumble*.6f)*heavy;const float turn=way.tumble/(1+.3f*b.mass);
  b.spinPitch+=(noise(seed+6)-.5f)*8.f*turn;b.spin+=(noise(seed+3)-.5f)*9.f*turn;b.roll+=(noise(seed+2)-.5f)*10.f*turn;
  b.chip=true;b.freeAt=.085f;return;
 }
 if(sawn){
  b.v+=direction*(12+26*spark)+V{0,(spread-.35f)*9,0}+tumble;
 }else if(a.mode==4){
  // Eject along the wing track and away from the nearest point on it.
  // In a tangential scrape the outer skin goes outwards, not down the
  // entire length of the wall to the midpoint of the command.
  V off=b.p-a.p;
  V radial=norm(off-direction*clamp(dot(off,direction),-speed/120,speed/120));
  float carry=mn(24,speed*(.08f+.17f*spark));
  float spray=(1.8f+5.f*a.energy)*(.64f+.72f*spread);
  b.v+=direction*carry+radial*spray+tumble*.43f;
 }else if(a.mode==1){
  b.v+=tumble*.79f-direction*(1.9f+spark*2.2f);
 }else if(a.mode==2){
  V v=a.v*.073f+tumble+depart*((3+11*spark)*a.energy);
  // Bias the pressure through the surface. A purely radial impulse
  // leaves whole-depth bricks wedged in the lip of the new aperture.
  float plane=dot(v,direction);
  if(ab(plane)<3.6f&&a.energy>.1f){
   float sign=noise(seed+8)<.68f?1.f:-1.f;
   v+=direction*(sign*(3.6f+1.4f*spark)-plane);
  }
  v.y=ab(v.y)*.72f+1.f;b.v+=v;
 }else if(a.punch){
  V d=direction*(clamp(speed*.19f,4.6f,30.f)*(.57f+.93f*spark))+tumble;
  V kick=depart-direction*dot(depart,direction);
  b.v+=d+kick*((1.f+spread)*2.5f);
 }else{
  int d=minorAxis(boxes[row].s);V normal=flat.col(d);
  float sign=dot(direction,normal)<0?-1.f:1.f;
  if(ab(dot(direction,normal))<.1f)sign=dot(depart,normal)<0?-1.f:1.f;
  float depth=dot(b.p-boxes[row].p,normal)*sign,through=axis(b.ext,d)*2-axis(boxes[row].s,d);
  // A whole-depth brick is centred exactly on the face plane. Its position
  // alone cannot choose the ejection side. Fan both faces away from the lip.
  bool forward=depth>.035f||(through>-.001f&&noise(seed+8)<.62f);
  float face=forward?sign:-sign;
  V fan=depart-normal*dot(depart,normal);fan.y=mx(-.3f,fan.y*.48f);
  b.v+=tumble*.74f+normal*(face*(5.3f+3.4f*spark))+side*(spread-.5f)+a.v*.073f+fan*(2.1f+1.7f*noise(seed+9));
 }
 b.spinPitch+=(noise(seed+6)-.5f)*5.f;b.spin+=(noise(seed+3)-.5f)*7.f;b.roll+=(noise(seed+2)-.5f)*8.f;
 b.chip=true;b.freeAt=.085f;
}
// A source and its contact-local remainders share a stable row ID.
// Preserve solid spans, material and swept state for both moving and
// resting cuts. No pre-existing part offset can disappear from a list.
static bool commit(const Request& w,Leaf* src,int n,Impact& a){
 float gone=lost(src,n);if(gone<=(w.mode==4?.00001f:.000001f))return false;
 int row=w.row,m=materialOf(row);
 // Commands in a cross-destination save are replayed before the camera
 // returns to the player. Use the source row for material behaviour.
 bool street=StreetBreak::source(row);
 if(street)StreetBreak::active=true;
 int reuse=w.rigid;Rigid parent{};
 if(w.detached)parent=bodies[w.rigid];
 else{
  if(w.rigid<0)anchored[row]=volume(boxes[row].s);
  anchored[row]=mx(0,anchored[row]-gone);dropSupport06(-2-row);edited(row);removed[row]=2;damage(boxes[row].group/100);
  V wound=w.mode==4?least(most(w.hit,w.lo),w.lo+w.s):a.p;
  recordLoss(row,wound,gone,a.v);
 }
 if(!w.detached||w.mode==4){
  lastDamage.lostVolume+=gone;lastDamage.lostMass+=gone*cutDensity(m);lastDamage.rows++;
  lastDamage.work+=gone*hardness06(row);
  if(boxes[row].flags&256)lastDamage.posts++;
 }
 if(!w.detached&&a.punch&&(m==0||(m>=3&&m<=7))){
  a.punchLoss+=gone;
  V surface=least(most(a.p,w.lo),w.lo+w.s);
  float ahead=dot(surface-a.p,a.v);
  if(gone>.002f&&ahead>a.exitDepth){a.exitDepth=ahead;a.exitRow=row;}
 }
 ++carvings;
 // The header solver measures each remaining masonry course separately.
 // Keep those joints while still packing the free material and fine dents.
 bool keepCourses=(m==3||Layers06::policyForRow(boxes[row]).keepCourses)
   &&!w.detached&&w.mode!=1&&w.mode!=4&&!(boxes[row].flags&(256|512|2048|16384))
   &&mn(w.s.x,w.s.z)<=1.35f;
 n=merge(src,n,w.mode,keepCourses);
 loose.n=0;bool remains=false;
 float target=clamp(.265f+a.r*.135f,.3f,1.28f);
 if(m==3)target=clamp(.23f+a.r*.047f,.262f,.78f);
 // Preserve the fine chisel. Broad hits release bonded sections, with
 // surface splinters on the GPU. Pressure depends only on simulation state.
 bool loaded=!street&&(moving>4800||parts.n>100000||a.pieces>600);
 if(a.mode==1)target=.136f;
 else if(a.mode!=4){
  if(a.r>1.1f)target=mx(target,clamp(.38f+.22f*a.r,.56f,1.85f));
  if(loaded)target=mx(target*1.48f,.83f);
 }
 // A bumper at town speed is not a bomb. What it breaks comes apart in a few
 // large pieces, with little dust; the faster it goes the more it shatters.
 const float gentle=mapMode&&a.mode==5?1-clamp((len(a.v)-13)*.017f,0,.45f):0;
 target*=1+1.35f*gentle;
 // On large contacts more splinters travel together, retaining independent
 // shape records. Successive contacts can still reach each physical part.
 for(int j=0;j<n;j++){
  auto leaf=src[j];
  if(leaf.cut){
   if(w.mode==3)loose.add(leaf);
   else crumble(leaf.p,leaf.h,m,a.mode,target,mix(U(row*179u+j*7u+frame*113u)),street);
   continue;
  }
  if(w.detached){
   if(!remains){auto& part=parts[w.part];part.at=leaf.p;part.h=leaf.h;}
   else{
    auto& b=bodies[w.rigid];b.first=parts.add({leaf.p,leaf.h,row,b.first});
   }
  }else{
   // Rounding can leave a skin a few millimetres thick on a wall or a joist. It
   // holds nothing up, too thin to be cut again, yet it would stop a bus.
   if(mapMode&&mn(leaf.h.x,mn(leaf.h.y,leaf.h.z))<.006f&&mn(boxes[row].s.x,mn(boxes[row].s.y,boxes[row].s.z))>.04f)continue;
   int id=insertSingle(row,leaf.p,leaf.h,true,reuse);
   if(a.mode!=1)traceEdge(bodies[id].first,src,n,j,a.details);
  }
  remains=true;reuse=-1;
 }
 if(w.detached&&!remains)reuse=detachSlot(w.rigid,w.part,row);
 if(w.detached&&reuse!=w.rigid)refit(w.rigid,parent);
 int pack=a.mode==1?1:loaded?12:a.pieces>=180?8:a.pieces>=48?5:a.r>1.1f?3:1;
 // A narrow swept edge needs the original independent contact strips
 // so the remaining wall can brace an embedded aircraft panel.
 if(a.mode==4)pack=a.pieces>=480?8:a.pieces>=160?4:a.pieces>=48?2:1;
 if(w.detached&&w.rigid>=0&&parent.chip)pack=1;
 for(int j=0;j<loose.n;){
  int at=j;auto& q=loose[j++];
  // Of a great deal broken at once the smallest are only seen: a spray of them
  // in the air, and dust. The larger ones are what falls and lies there.
  if(mapMode&&reuse<0&&a.mode!=1&&(a.pieces>120||moving>2500)){
   const float wide=longest(q.h),least3=mn(q.h.x,mn(q.h.y,q.h.z));const U s=mix(U(row)*77u+U(j)*13u+U(frame)*5u);
   if((wide<(moving>7000?.62f:moving>4500?.44f:.30f)||(wide<.75f&&least3<.035f))&&noise(s)<(moving>7000?.93f:.86f)){
    if(noise(s+1)<.05f)puff({w.detached?parent.p+parent.r.turn(q.p-parent.center):q.p,.3f,boxes[row].rgb,U(m)|PuffVisualOnly,norm(a.v)*mn(16.f,len(a.v)*.2f)});
    continue;
   }
  }
  if(gentle>0&&reuse<0&&longest(q.h)<.17f&&noise(mix(U(row)*77u+U(j)*13u+U(frame)*5u))<.92f*gentle)continue;
  int id=insertSingle(row,q.p,q.h,false,reuse);reuse=-1;
  if(pack>1){
   V lo=q.p-q.h,hi=q.p+q.h;
   for(;j<loose.n&&j<at+pack;j++){
    auto& d=loose[j];
    V l=least(lo,d.p-d.h),h=most(hi,d.p+d.h);
    if(longest(h-l)>(street?mn(2.12f,target*2.6f):target*2.6f))break;
    lo=l;hi=h;auto& b=bodies[id];
    b.first=parts.add({d.p,d.h,row,b.first});b.mass+=massOf(row,d.h);
   }
   auto& b=bodies[id];b.center=b.p=b.prev=(lo+hi)*.5f;b.half=b.ext=(hi-lo)*.5f;
  }
  if(w.detached)remap(id,parent);
  releaseChip(id,a,row);
  if(w.mode==3){
   auto& b=bodies[id];V kick=norm(b.p-a.p)*mn(14,a.energy*11)+norm(a.v)*(mn(len(a.v),50)*.13f);
   kick.y=ab(kick.y)+2;b.v=kick;
  }
  a.pieces+=j-at;
 }
 if(a.rows<(gentle>0?14-int(12*gentle):14)){
  V local=least(most(w.hit,w.lo),w.lo+w.s);
  V point=w.detached?parent.p+parent.r.turn(local-parent.center):local;
  V outgoing=norm(a.v)*mn(24.f,len(a.v)*(a.mode==4?.17f:.14f));
  // On a map the dust is in keeping with the hole: a round leaves a wisp.
  puff({point,clamp(.27f+a.energy*.51f,.12f,.98f)*(mapMode?clamp(a.r*.95f,.18f,1)*(1-.66f*gentle):1.f),boxes[row].rgb,U(m),outgoing*(mapMode?clamp(a.r*1.4f,.3f,1):1.f)});
 }
 ++a.rows;return true;
}

static bool immune(int row){
 const auto& a=boxes[row];
 // Permanent layer immune; ground keeps the existing slab/water rule below
 // so small low props stay carvable as before.
 if(Layers06::enabled&&Layers06::classifyLayer(a)==Layers06::LayerPermanent)return true;
 if(a.flags&(4096|16384))return true;
 #ifdef LONDON_PLUS
 if(Terrain::ignore(row))return true;
 #endif
 #ifdef STREET_KIT
 // Small kerbs and paint strips must follow the same crater as the slab
 // beneath them. Never release a duplicate body for a height-field row.
 if(Terrain::paved06(a))return true;
 #endif
 return !a.group&&a.p.y-.5f*a.s.y<.4f&&(a.s.x*a.s.z>6.f||(a.flags&255)==1);
}
static void gather(int row,const Impact& a){
 if(removed[row]||immune(row))return;
 const auto& b=boxes[row];double rad=affectedRadius(row,a.r,a.mode);
 V travel=a.mode==4?a.v*(1.f/120):V{};
 if(dist2(a.p,b.p,b.s*.5f+mag(travel))<rad*rad){
  auto w=request(row,b.p,b.s*.5f,a.p,rad,a.mode,a.punch);
  w.travel=travel;jobs.add(w);
 }
}
#include "street_chip_physics.inc"
// Evaluate each member in its own rest space, not the bounds of an
// entire assembly. Only already freed small fragments get a direct kick.
static int gatherRigid(int i,Impact& a,bool landing=false){
 auto& b=bodies[i];float margin=a.r*1.34f;
 if(a.mode==4&&b.chip&&!CarBits::tagged(b))return 0;
 V path=a.mode==4?a.v*(1.f/120):V{};
 if(dist2(a.p,b.p,b.ext+mag(path))>=margin*margin)return 0;
 V local=b.center+b.r.back(a.p-b.p);
 V travel=a.mode==4?b.r.back(path):V{},swept=mag(travel);
 if(dist2(local,b.center,b.half+swept)>=margin*margin)return 0;
 if(b.vehicle){
  if(CarBits::tagged(b))return CarBits::recut(i,local,swept,a);
  for(int k=b.first;k>=0;k=parts[k].next){
   auto& q=parts[k];if(dist2(local,q.at,q.h)>a.r*a.r)continue;
   impulse(i,a.p,a.v,a.r);return 1;
  }
  return 0;
 }
 if(b.chip&&(!b.asleep&&b.age<.085f))return 0;
 if(b.chip&&!landing&&a.mode!=1&&longest(b.half)<(!StreetBreak::source(b.base)&&(moving>4800||parts.n>100000)?.68f:.34f)){
  for(int k=b.first;k>=0;k=parts[k].next){
   auto& q=parts[k];float rad=affectedRadius(q.src,a.r,a.mode);
   if(dist2(local,q.at,q.h)<rad*rad){impulse(i,a.p,a.v,a.r);return 1;}
  }
  return 0;
 }
 for(int k=b.first;k>=0;k=parts[k].next){
  auto& q=parts[k];double rad=affectedRadius(q.src,a.r,a.mode);
  if(dist2(local,q.at,q.h+swept)>=rad*rad||immune(q.src))continue;
  int mode=a.mode;
  if(b.chip&&!mode&&!landing&&dot(a.v,a.v)<=25&&longest(b.half)<.195f){
   impulse(i,a.p,a.v,a.r);return 1;
  }
  if(b.chip&&mode!=1&&!landing){
   if(parts[b.first].next<0&&2*longest(q.h)<=mx(.39f,.04f*a.r)){
    impulse(i,a.p,a.v,a.r);
    V kick=norm(b.p-a.p)*mn(14,a.energy*11)+norm(a.v)*(mn(len(a.v),50)*.13f);
    kick.y=ab(kick.y)+2;b.v=kick;return 1;
   }
   if(2*longest(q.h)>mx(.39f,.04f*a.r))mode=3;
  }
  auto w=request(q.src,q.at,q.h,local,rad,mode,a.punch,i,k,!b.pinned);
  w.travel=travel;jobs.add(w);
 }
 return 0;
}
static bool occluded(V p,float radius){
 bool blocked=false;V h{radius,radius,radius};
 query(p,h,[&](int row){const auto& b=boxes[row];if(dist2(p,b.p,b.s*.5f)<radius*radius)blocked=true;});
 if(blocked)return true;
 for(int i=0;i<bodies.n;i++){
  if(noPins06(i)){i+=31;continue;}
  auto& b=bodies[i];if(!b.pinned||!together(b.p-p,b.ext+h))continue;
  if(dist2(p,b.p,b.half)<radius*radius)return true;
 }
 return false;
}
struct Exit {int x,y,z,due;};
static Exit exits[128];
static int exitsMade;
static void breakthrough(const Impact& a,int begin){
 if(a.exitRow<0||a.punchLoss<.015f)return;
 V aim=norm(a.v);int d=majorAxis(mag(aim));if(d==1)return;
 const auto& row=boxes[a.exitRow];U owner=row.group/100;
 if(owner&&owner<OWNER_MAX){
  V lo=row.p-row.s*.5f,hi=row.p+row.s*.5f;
  for(int j=ownerStart[owner];j<ownerStart[owner+1];j++){
   const auto& q=boxes[ownerRows[j]];
   if(q.group!=row.group||q.flags&(512|16384))continue;
   lo=least(lo,q.p-q.s*.5f);hi=most(hi,q.p+q.s*.5f);
  }
  float first=1e8f;
  for(int k=0;k<3;k+=2){
   if(ab(axis(aim,k))<.12f)continue;
   float diff=axis(axis(aim,k)>0?hi:lo,k)-axis(a.p,k),travel=diff/axis(aim,k);
   if(ab(diff)<=a.r+1.45f&&travel>=-a.r-.3f&&travel<first){first=travel;d=k;}
  }
  if(first==1e8f)return;
 }else if(axis(row.s,d)>1.35f||row.s.y<1.05f)return;
 V surface=least(most(a.p,row.p-row.s*.5f),row.p+row.s*.5f);
 setAxis(surface,d,axis(row.p,d)+axis(row.s,d)*(axis(aim,d)>0?.5f:-.5f));
 if(len(surface-a.p)>a.r*1.36f+.18f)return;
 V exit=surface+aim*.21f;
 if(occluded(exit,.12f)||occluded(exit+aim*.55f,.18f))return;
 Exit key{fl(exit.x/3.8f),fl(exit.y/3.8f),fl(exit.z/3.8f),frame+16};
 for(auto& q:exits)if(q.due>frame&&key.x==q.x&&key.y==q.y&&key.z==q.z)return;
 exits[exitsMade++&127]=key;
 float speed=clamp(len(a.v)*.57f,11,35),force=clamp(.35f+a.punchLoss*.16f,.38f,1);
 puff({exit,force,row.rgb,row.flags&255,aim*speed});
 // Use the actual detached material. This preserves its source and avoids
 // introducing spurious mass at the exit or firing through an intact wall.
 V tangent=norm(cross(aim,{0,1,0}));
 int count=int(clamp(ceilCut(1.48f*(14+a.r*6+__builtin_sqrtf(a.punchLoss)*7)),24,80));
 for(int i=bodies.n-1;i>=begin&&count>0;i--){
  auto& b=bodies[i];
  if(!b.chip||dist2(surface,b.p,b.half)>2*a.r*a.r)continue;
  U seed=mix(i*991u+frame*587u);
  V scatter=tangent*(2*noise(seed)-1)+V{0,1.53f*noise(seed+1)-.53f,0};
  b.v=aim*(speed*(.56f+.75f*noise(seed+2)))+scatter*(speed*.52f);
  --count;
 }
}
}
static bool fractureBody(int id,V contact,V velocity,float radius){
 if(U(id)>=U(bodies.n)||bodies[id].pinned||radius<=0)return false;
 Patch::jobs.n=0;
 auto a=Patch::event(contact,velocity,radius,clamp(len(velocity)*.047f,.19f,1),0);
 Patch::gatherRigid(id,a,true);Patch::plan();
 for(int j=0;j<Patch::jobs.n;j++){
  auto& w=Patch::jobs[j];Patch::commit(w,&Patch::leaves[w.first],w.n,a);
 }
 return a.rows!=0;
}
