// The 0.7 tape serialises State byte-for-byte. Spar::station is a pending
// split distance only on wings. The same per-part channel on a powerplant
// records seconds since ignition, on the tail a bit mask of lost surfaces.
// Keeping this in the airframe preserves seat transfers, snapshots and save
// compatibility without allocating any data in the city flight path.
namespace Systems {
static float& burn(State& a,int engine){return a.spar[engine].station;}
static U controls(const State& a){return U(a.spar[1].station);}
static bool lost(const State& a,U joint){return (controls(a)&(1u<<joint))!=0;}
static float power(const State& a,int k){
 if(a.piece[k].away)return 0;
 return a.spar[k].health*(1-.62f*clamp(a.spar[k].station*.22f,0,1));
}
// The Sovereign has two additional turbines attached to its outer panels.
// The remaining covered fraction of a nacelle follows the spar cut.
static float outerPower(const State& a,int wingPart){
 return a.piece[wingPart].away?0:clamp((a.spar[wingPart].reach-23.9f)/4.4f,0,1);
}
static float thrust(const State& a){
 float left=power(a,4);
 if(!a.model)return left;
 float inner=left+power(a,5);
 return a.model==7?.25f*(inner+outerPower(a,2)+outerPower(a,3)):.5f*inner;
}
struct Surface {V p,h;};
static Surface surfaces[count][16];
// Sixteen radial samples cover the skin from nose to tail, including
// taper and the raised aft centreline. They occupy otherwise unused
// palette entries 16..19. The importer reserves at most sixteen bones.
static V profile[count][16];
static void measure(const Model& m,int id,const B* data){
 for(int j=0;j<16;j++){
  float z=length(id)*(j/15.f-.5f);
  Probe lo={{0,0,-length(id)},0,0},hi={{0,0,length(id)},0,0};
  for(U i=0;i<m.spec.samples;i++){
   auto& p=m.probe[i];if(p.part)continue;
   if(p.p.z<=z&&p.p.z>lo.p.z)lo=p;
   if(p.p.z>=z&&p.p.z<hi.p.z)hi=p;
  }
  if(lo.r==0)lo=hi;
  if(hi.r==0)hi=lo;
  float u=clamp((z-lo.p.z)/mx(.001f,hi.p.z-lo.p.z),0,1);
  profile[id][j]={lo.p.x+(hi.p.x-lo.p.x)*u,lo.p.y+(hi.p.y-lo.p.y)*u,
                  .966f*(lo.r+(hi.r-lo.r)*u)};
 }
 for(U j=0;j<m.spec.joints;j++){
  if(m.joint[j].role!=3)continue;
  V lo={1000,1000,1000},hi=-lo;
  for(U i=0;i<m.spec.vertices;i++){
   const B* vertex=data+i*32;
   if((*(const U*)(vertex+28)&255u)!=j)continue;
   V p=*(const V*)vertex;
   lo=Phys::least(lo,p);hi=Phys::most(hi,p);
  }
  if(hi.x>=lo.x)surfaces[id][j]={(hi+lo)*.5f,(hi-lo)*.5f+V{.045f,.056f,.05f}};
 }
}
static V controlSite(const State& a,U j){
 int part=fleet[a.model].joint[j].parent;
 V p=surfaces[a.model][j].p;
 return wing(part)?bentWing(a,part,p):p;
}
static int closest(const State& a,int parent,V local,float margin){
 auto& m=fleet[a.model];int hit=-1;
 float best=margin*margin,centre=1.e9f;
 for(U j=0;j<m.spec.joints;j++){
  auto& bone=m.joint[j];
  if(bone.role!=3||(parent>=0&&bone.parent!=parent)||a.piece[bone.parent].away||lost(a,j))continue;
  auto& s=surfaces[a.model][j];if(s.h.x<=0)continue;
  if(wing(bone.parent)&&ab(s.p.x)>a.spar[bone.parent].reach)continue;
  // Exterior hits are in deformed space, just like the ray test. The
  // internal structural sweep can also supply the original probe station.
  V p=controlSite(a,j),offset=local-p;
  float d=Phys::dist2(local,p,s.h);
  if(parent>=0&&wing(parent))d=mn(d,Phys::dist2(local,s.p,s.h));
  // Several tails share an intersection between rudder and elevator.
  // Resolve points inside both volumes by proximity, not import order.
  float middle=dot(offset,offset);
  if(d<best||(hit>=0&&d==best&&middle<centre)){best=d;centre=middle;hit=j;}
 }
 return hit;
}
static bool breakSurface(State& a,int parent,V local,float force){
 if(force<.16f)return false;
 int j=closest(a,parent,local,mn(.37f,.14f+force*.13f));
 if(j<0)return false;
 a.spar[1].station=float(controls(a)|(1u<<j));
 auto& b=fleet[a.model].joint[j];
 V p=a.p+a.orient().rotate(controlSite(a,j));
 puff({p,.38f,0xb7bcc5,4,a.v});Audio::cue(Audio::Tear,p,.48f);
 if(a.pilot)notice(b.yaw!=0?"Rudder lost":b.bank!=0?(ab(b.pitch)>.1f?"Elevon lost":"Aileron lost"):b.pitch!=0?"Elevator lost":"Flap lost");
 return true;
}
static void ignite(State& a,int k){
 if(k<4||k>5)return;
 auto& s=a.spar[k];
 if(a.piece[k].away||s.station>0||s.health<=0)return;
 burn(a,k)=.016f;a.assist=0;
 if(a.pilot)notice(k==4?"Port engine fire":"Starboard engine fire");
}
static float intensity(const State& a,int k){
 float t=a.spar[k].station;
 return t<=0?0.f:clamp(.38f+t*.52f,0,1)*clamp((14-t)*.42f,0,1);
}
static void advance(State& a,float dt){
 for(int k=4;k<=(a.model?5:4);k++){
  auto& s=a.spar[k];float& t=burn(a,k);auto& bit=a.piece[k];
  if(t<=0||t>=14)continue;
  t=mn(14,t+dt);
  if(!bit.away&&s.health>0){
   s.health=mx(0,s.health-dt*(.072f+.033f*t));
   if(s.health<=0){
    if(thrust(a)<=0)a.engine=0;
    if(a.pilot)notice(k==4?"Port engine failed":"Starboard engine failed");
   }
  }
  if((a.age+k)%3)continue;
  float amount=intensity(a,k);auto q=bit.away?bit.orient():a.orient();
  V velocity=bit.away?bit.v:a.v;
  V pos=bit.away?bit.p:a.p+q.rotate(fleet[a.model].joint[k].pivot+podOffset(a,k));
  float r=fleet[a.model].spec.radius;
  pos+=q.z*(r*.99f)+q.y*(.15f*r);
  V flow=velocity*.86f+q.z*(1.4f+amount*3)+V{0,1.1f,0};
  puff({pos,.24f+amount*.57f,0xff7622,PuffVisualOnly|524288u|4u,flow});
  puff({pos+q.z*.36f,.26f+amount*.58f,0x342d29,PuffVisualOnly|524288u|257u,flow*.66f+V{0,1.2f,0}});
 }
}
static V turnBend(const State& a,int k){
 if(mapMode)return wingBow(a,k);
 if(a.grounded||a.crashed)return {};
 float v=clamp(len(a.v)/speed(a.model),0,1.35f);
 float bank=ab(sinf(a.bank)),side=k==2?-1.f:1.f;
 float roll=clamp(a.bankStick*.68f+a.rollRate*.34f,-1,1);
 float g=clamp(.12f+bank*bank*.91f+a.pitchRate*.64f+side*roll*.48f,-.31f,1.49f);
 float half=.5f*span(a.model),load=v*v*clamp(a.spar[k].area,.12f,1);
 return V{-.034f*g-.027f*roll*side,.073f*g*half,.009f*half*(1+g)}*load;
}
} // Systems
static bool roundedOpening(V p,const Tear& h,float inset=0){
 V size=h.h-V{inset,inset,inset},d=p-h.p;
 if(!Phys::together(d,size))return false;
 V u={d.x/mx(.001f,size.x),d.y/mx(.001f,size.y),d.z/mx(.001f,size.z)};
 return dot(u,u)<1.01f;
}
