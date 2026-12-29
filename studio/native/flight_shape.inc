// One set of samples drives continuous collisions, standing on wrecks, and
// the clipped span rendered in both passes. Store stations in airframe space.
static V deformed(const State& a,V p){
 if(a.crush>0){
  float l=length(a.model),t=clamp((-p.z-.13f*l)/(.37f*l),0,1);
  float fold=1+t*(.03f+.052f*sinf(t*21+p.x*.35f));
  p.x*=fold;p.y*=fold;p.z+=a.crush*t*t;
 }
 return p;
}
static V pilotEye(const State& a){return deformed(a,fleet[a.model].spec.eye);}
static bool wing(int part){return part==2||part==3;}
static V flexOffset(V guide,V bend,V p){
 float x=ab(p.x),t=mn(1,x*guide.x);
 return V{0,bend.y+bend.x*(p.z-guide.y-guide.z*x),bend.z}*(t*t);
}
static V bentWing(const State& a,int k,V p){
 return p+flexOffset(wingGuide(a.model),a.wings[k-2].bend,p);
}
static bool pylons(int);
// Translate each rigid nacelle by the displacement of its attachment.
// The wing skin, hit samples, fire plume and release all use this transform.
// The fuselage-mounted engines on the smaller jets stay on the body.
static V podOffset(const State& a,int part){
 if(part<4||part>5||!pylons(a.model))return {};
 return flexOffset(wingGuide(a.model),a.wings[part-4].bend,fleet[a.model].joint[part].pivot);
}
static V wingBow(const State& a,int k);static float wingSpring(const State& a);static float wingDamping(const State& a);
#include "flight_street.inc"
static V probeLocal(const State& a,const Probe& p){
 if(!p.part)return deformed(a,p.p);
 return wing(p.part)?bentWing(a,p.part,p.p):p.p+podOffset(a,p.part);
}
static int shellOwner(const State& a,float z){
 if(!a.snapped||z<a.seam)return 0;
 const auto& b=a.piece[aftBay];
 return b.away&&z<b.hi?aftBay:1;
}
static int fragment(const State& a,const Probe& p){
 if(wing(p.part)&&a.piece[p.part+4].away){
  float x=ab(p.p.x);
  for(int j=p.part+4;j<wingEnd;j+=2){
   auto& panel=a.piece[j];
   if(panel.away&&x>=panel.lo&&x<panel.hi)return j;
  }
 }
 if(!p.part&&a.snapped)return shellOwner(a,p.p.z);
 return p.part;
}
static bool fallenOut(const State&,V);
static bool cutOut(const State& a,const Probe& p){
 if(p.part)return false;
 for(int i=0;i<a.tears;i++){
  auto& t=a.hole[i];
  if(roundedOpening(p.p,t,.36f*p.r))return true;
 }
 return a.tears&&fallenOut(a,p.p);
}
static void makeEnvelope(Model& m,int id,B* data){
 using namespace Render::GPU;
 auto& s=m.spec;
 m.n=0;
 auto add=[&](Probe p){
  if(m.n>=int(sizeof(m.samples)/sizeof(Probe)))fail("Aircraft probe overflow");
  m.samples[m.n++]=p;
 };
 for(U i=0;i<s.samples;++i){
  Probe p=m.probe[i];
  // Large outboard pod probes are attached to the outer spar, but they
  // are not chord stations. Preserve their depth below the leading edge.
  if(!wing(p.part)||(id==7&&p.r>1.9f)){p.r*=.94f;add(p);continue;}
  float r=mn(p.r,wingRadius[id]);p.r=r;
  add(p);
  // Swept leading and trailing edges plus probes across the chord. Retain
  // each distinct authored station on the delta-wing airframe as well.
  auto join=[&](V end){
   V d=end-p.p;int steps=1+int(len(d)/(1.72f*r));
   for(int k=1;k<steps;k++)add({p.p+d*(float(k)/steps),r,p.part});
  };
  if(i>0&&m.probe[i-1].part==p.part&&ab(m.probe[i-1].p.x-p.p.x)<.001f)join(m.probe[i-1].p);
  int station=int(i),other=int(i)-1;
  while(station>0&&m.probe[station-1].part==p.part&&ab(m.probe[station-1].p.x-p.p.x)<.001f)--station;
  other=station-1;
  if(other>=0&&m.probe[other].part==p.part&&!(id==7&&m.probe[other].r>1.9f)){
   while(other>0&&m.probe[other-1].part==p.part&&ab(m.probe[other-1].p.x-m.probe[other].p.x)<.001f)--other;
   int match=other+int(i)-station;
   if(match<station)join(m.probe[match].p);
  }
  int next=int(i)+1;
  while(next<int(s.samples)&&m.probe[next].part==p.part&&ab(m.probe[next].p.x-p.p.x)<.001f)++next;
  if(next==int(s.samples)||m.probe[next].part!=p.part){
   V edge=p.p;edge.x=(p.part==2?-.5f:.5f)*span(id);
   join(edge);add({edge,r,p.part});
  }
 }
 // Additional draws contain only triangles from the actually severed bone.
 // The vertex shader clips at the same station used by fragment().
 U* index=(U*)(data+s.vertices*32);
 // The authored probes at each station are inset from the leading edge.
 // Sample that edge from the triangles themselves (excluding the animated
 // gear). Keep the chord probes for angled arrivals and the trailing skin.
 // Each tip includes its upturned end plate, a real part of the mesh.
 for(int part=2;part<=3;part++){
  const float side=part==2?-1.f:1.f,r=wingRadius[id];
  const float half=.5f*span(id),start=s.radius*.95f;
  const int n=int(1+(half-start)/(1.38f*r));
  V edge[64];V highest={0,-1000,0};
  if(n>=64)fail("Aircraft edge probe count");
  for(int j=0;j<=n;j++)edge[j]={start+(half-start)*j/n,0,10000};
  for(U i=0;i<s.sections[0]+s.sections[1];i+=3){
   U slot=((U*)data)[8*index[i]+7]&255u;if(slot>=40)continue;auto& joint=m.joint[slot];
   if(joint.parent!=part||joint.role==1)continue;
   for(int j=0;j<3;j++){
    V p=*(V*)(data+32*index[i+j]),q=*(V*)(data+32*index[i+(j+1)%3]);
    p.x*=side;q.x*=side;
    if(p.x>half*.95f&&p.y>highest.y)highest=p;
    if(ab(p.x-q.x)<.0001f)continue;
    int begin=int(clamp((mn(p.x,q.x)-start)*n/(half-start),0,n));
    for(int t=begin;t<=n&&edge[t].x<=mx(p.x,q.x);t++){
     float f=(edge[t].x-p.x)/(q.x-p.x);
     if(f<0||f>1)continue;
     V point=p+(q-p)*f;
     if(point.z<edge[t].z)edge[t]=point;
    }
   }
  }
  for(int j=0;j<=n;j++)if(edge[j].z<9999){
   V p=edge[j];p.x*=side;p.z+=r*.82f;
   add({p,r*.83f,part});
  }
  if(highest.y>-999&&edge[n].z<9999){
   V d=highest-edge[n];
   int tip=int(clamp(1+len(d)/(1.3f*r),1,12));
   if(highest.y>edge[n].y+r)for(int j=1;j<=tip;j++){
    V p=edge[n]+d*(float(j)/tip);
    p.x=side*mn(p.x,half);
    add({p,.76f*r,part});
   }
  }
 }
 U* subset=make<U>(s.indices);
 for(int side=0;side<3;side++){
  U n=0;
  for(U i=0;i<s.indices;i+=3){
   // A split aft shell gets its exterior only. Cabin fittings and crew
   // instruments have separate visibility and loose-object submissions.
   if(side==0&&i>=s.sections[0]+s.sections[1])break;
   U slot=((U*)data)[8*index[i]+7]&255u;
   if(slot>=40)continue;
   if(slot>=s.joints)fail("Aircraft joint index");
   if(m.joint[slot].parent!=(side?side+1:0))continue;
   subset[n++]=index[i];subset[n++]=index[i+1];subset[n++]=index[i+2];
  }
  GenBuffers(1,&m.trim[side]);BindBuffer(ELEMENTS,m.trim[side]);
  BufferData(ELEMENTS,n*4,subset,0x88e4);m.faces[side]=n;
 }
 dealloc(subset);BindBuffer(ELEMENTS,m.index);
}
