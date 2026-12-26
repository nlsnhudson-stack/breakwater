// Crash effects are sampled from the fixed-step crash record, including
// during replay. Only the draw pass is view dependent. No additional bodies,
// terrain edits, or random number stream shared with the simulation.
namespace CrashFX {
constexpr U hot=32768u|4u;
constexpr U haze=257u; // renderer's dust-only event, no flying gravel
static V heading(V v){
 V h={v.x,0,v.z};
 return dot(h,h)<.01f?V{0,0,-1}:norm(h);
}
static float severity(const State& a){
 return clamp((a.impactSpeed-6)/mx(34,speed(a.model)*.56f),0,1);
}
static void strut(V first,V last,float w,U color,U material=4){
 V d=last-first;
 float l=len(d);if(l<.003f)return;
 ::emit({(first+last)*.5f,{l*.5f,w,w},color,material,
         atan2f(-d.z,d.x),atan2f(d.y,__builtin_sqrtf(d.x*d.x+d.z*d.z))});
}
static bool nearby(V point,float range){
 V d=point-::camera.eye;return dot(d,d)<range*range;
}
struct Frame {
 Attitude q;V offset;
 Frame(const State& a,int k){
  const auto& b=a.piece[k];
  q=b.away?b.orient():a.orient();offset=b.away?b.p-q.rotate(b.pivot):a.p;
 }
 V operator()(V p)const{return offset+q.rotate(p);}
};
// Interpolate the original cross section instead of repeating the same
// circular frame along the tapered nose, passenger cabin and tail cone.
static V section(const Model& m,float z){
 V prev={0,0,m.spec.radius};float at=0;
 bool found=false;
 for(U j=0;j<m.spec.samples;++j){
  const auto& p=m.probe[j];if(p.part)continue;
  V cur={p.p.x,p.p.y,p.r};
  if(p.p.z>=z)return found?prev+(cur-prev)*clamp((z-at)/mx(.001f,p.p.z-at),0,1):cur;
  prev=cur;at=p.p.z;found=true;
 }
 return prev;
}
// A damaged engine trails smoke in its own frame. The small hot core follows
// the nacelle as it tumbles, then cools in place. No fire on gentle slides.
static float heat(const State& a,int k,int tick){
 if(!a.piece[k].away)return 0;
 float power=severity(a);int start=k==4?4:12;
 if(tick<start||power<.24f)return 0;
 return clamp((power-.19f)*1.4f,0,1)*clamp(1.f-(tick-start)/(36+power*105),0,1);
}
static V exhaust(const State& a,int k){
 const auto& b=a.piece[k];const auto& m=fleet[a.model];
 // Find the rear lip of the actual nacelle. Mounts can be several metres
 // in front of it, especially on the twin-ducted aircraft.
 V nozzle=b.pivot;float radius=m.spec.radius*.45f;
 for(U i=0;i<m.spec.samples;i++){
  auto& p=m.probe[i];if(p.part!=k||p.p.z<nozzle.z)continue;
  nozzle=p.p;radius=p.r;
 }
 return b.p+b.orient().rotate(nozzle-b.pivot+V{0,0,.81f*radius})+V{0,radius*.15f,0};
}
} // CrashFX

void crashFlash(V at,V velocity,float strength,int material){
 Tape::flash(at,velocity,strength,material);
 // A previously damaged aircraft can still strike the street hard. The
 // same impulse also accompanies recorded flashes on replay.
 if(strength>.18f)Audio::airImpact(at,strength,velocity,material);
 using Phys::noise;
 float s=clamp(strength,.1f,1);
 bool soil=material==1,air=material==4;
 V f=air?norm(velocity):CrashFX::heading(velocity);
 V across=CrashFX::heading(velocity);across={-across.z,0,across.x};
 V up=air?norm(cross(f,across)):V{0,1,0};
 U seed=Phys::mix(U(fl(at.x*13))^U(fl(at.z*7))*71u^U(fl(at.y*11))*8753u);
 // Sheared metal and glass release first. Push the dust and dislodged
 // turf outwards in an asymmetric bow aligned with the incoming motion.
 puff({at,.36f+.61f*s,0xd7e2ee,4,velocity});
 if(s>.23f)puff({at+up*.27f,.22f+.57f*s,0xaadcea,5,velocity});
 // Dust-masking plume: thick haze ring at break/landing point hides
 // cheap tumbling chunks and the rubble swap underneath.
 for(int j=0;j<10+int(26*s);j++){
  U key=seed+U(j*97+13);
  float ang=noise(key)*6.28318f,rad=(.4f+2.6f*noise(key+1))*(.35f+s);
  V p=at+across*(cosf(ang)*rad)+f*(sinf(ang)*rad*.7f)+up*(.15f+.9f*noise(key+2)*s);
  puff({p,.55f+.75f*s,soil?0x9a7d5cu:0x8e8378u,CrashFX::haze,velocity*.25f});
 }
 int n=3+int(12*s);
 for(int j=0;j<n;j++){
  U key=seed+U(j*41);
  float a=noise(key),b=noise(key+1),c=noise(key+2);
  V p=at+(f*((air?5.3f:3.16f)*(a-(air?.5f:.27f)))+
    across*((j%2?-1.f:1.f)*(.22f+2.09f*b))+up*(air?3.6f*(c-.5f):.06f+.52f*c))*(.27f+s);
  U mat=(j%4==0)?4u:air?(j%3==0?7u:5u):soil?(j%4==1?8u:1u):2u;
  U rgb=mat==4?0x88939e:mat==5?0xbce8ff:mat==7?0xd1bc98:mat==8?0x65713b:mat==1?0x805331:0x665d54;
  puff({p,.19f+s*(.27f+.47f*b),rgb,mat,velocity+across*((b-.5f)*16.f)});
 }
}

void crashTrail(const State& a){
 using Phys::noise;
 int tick=a.age-a.impactTick;
 if(!a.impactTick||tick<1||tick>273)return;
 float power=CrashFX::severity(a);
 U key=U(a.impactTick)*1741u+U(a.model)*61u+U(tick);
 // A travelling low front. Use the actual lowest remaining contact on the
 // airframe, so an inverted wing strike doesn't spray soil from mid-air.
 if(a.grounded&&dot(a.v,a.v)>16&&tick%5==3){
  auto& m=fleet[a.model];auto q=a.orient();V pos=a.p;float low=1e6f;
  for(U j=0;j<m.spec.samples;++j){
   const auto& p=m.probe[j];
   if(a.piece[fragment(a,p)].away||cutOut(a,p))continue;
   V x=a.p+q.rotate(probeLocal(a,p));
   float y=x.y-(wing(p.part)?mn(wingRadius[a.model],p.r):p.r*.94f);
   if(y<low){pos=x;low=y;}
  }
  pos.y=runway({pos.x,1.35f,pos.z},9);
  if(pos.y> -3.95f&&ab(pos.y-low)<.51f){
   bool soil=Terrain::surface(pos)>=0;
   puff({pos,clamp(.11f+.007f*len(a.v),.14f,.67f),soil?0x866047u:0xa7a6a0u,soil?1u:4u,a.v});
  }
 }
 if(power<.08f)return;
 if(tick<36&&tick%6==2&&a.impactSite.y> -3.9f){
  // Dust leaves the lip, not the bottom of the newly displaced column.
  // Stagger a low expanding front. Keep the middle open to show the fold.
  V axis=CrashFX::heading(a.impactV),side={-axis.z,0,axis.x};
  float spread=(.72f+.095f*tick)*power;
  for(int j=0;j<(power>.39f?3:1);j++){
   float phase=noise(key+18)*1.8f+j*2.0944f;
   V p=a.impactSite+(side*cosf(phase)+axis*(.36f+sinf(phase)))*spread;
   p.y=mx(p.y,-.23f)+.25f+(.021f+.043f*noise(key+U(j)))*tick;
   float strength=.15f+(.84f-.016f*tick)*power*(.78f+.22f*noise(key+U(j)*49));
   puff({p,strength,a.impactMat==1?0xa17b56u:0x8e8378u,CrashFX::haze,a.impactV});
  }
 }
 // Stop the secondary scatter as soon as each detached part comes to rest.
 for(int k=1;k<fragmentCount;k++){
  const auto& b=a.piece[k];if(!b.away)continue;
  if(tick<52&&((tick+7*k)%17)==0&&!b.quiet&&dot(b.v,b.v)>27)
   puff({b.p,.13f+.29f*power,k==1?0xb2dcefu:0x8a949fu,k==1?5u:4u,b.v});
  if(k!=4&&k!=5)continue;
  float h=CrashFX::heat(a,k,tick);
  int cadence=h>.4f?5:11;
  if((tick+3*k)%cadence==0&&tick<55+205*power){
   V p=CrashFX::exhaust(a,k);
   float smoke=power*clamp(1-tick/(55+205*power),0,1);
   puff({p,.11f+smoke*(.38f+.32f*noise(key+k)),0x302d2b,CrashFX::haze,b.v});
   if(h>.34f&&noise(key+141*k)>.65f)puff({p,.16f+.25f*h,0xef9934,PuffVisualOnly|4u,b.v});
  }
 }
}

namespace CrashFX {
// Exposed hoops, stringers and short lengths of torn trim on both sides of
// the cut. Work in each half's own detached local frame, just like the skin.
static void ribs(const State& a,float seam,int fore,int aft){
 V profile=section(fleet[a.model],seam);
 V centre={profile.x,profile.y,seam};float r=profile.z;
 for(int k=0;k<2;k++){
  Frame f(a,k?aft:fore);
  if(!nearby(f(centre),154))continue;
  float sign=k?-1.f:1.f;
  auto rim=[&](int i){
   float theta=(i%16)*.39269908f;
   return V{cosf(theta),sinf(theta),0};
  };
  for(int j=0;j<16;j++){
   V radial=rim(j);
   V edge=centre+radial*(.97f*r);
   V dz={0,0,sign*r};
   U key=U(a.model*79+47*j+13*k);
   if(j%5!=k)strut(f(edge-dz*.027f),f(centre+rim(j+1)*(.97f*r)-dz*.027f),.032f*r,0x82878a);
   float lift=Phys::noise(key);
   V end=edge+dz*(.055f+.26f*lift)+radial*(.21f*Phys::noise(key+1)-.1f)*r;
   strut(f(edge-dz*.14f),f(end),.019f*r,j%3?0xb4bdc3:0x484744);
   if(lift>.71f)strut(f(end),f(end+(rim(j+1)-radial)*(.47f*r)+dz*.074f),.012f*r,0x925b3e);
  }
  strut(f(centre+V{-.92f*r,-.29f*r,0}),f(centre+V{.92f*r,-.29f*r,0}),.044f*r,0x495364);
 }
}
static void tornEdges(const State& a){
 const auto& m=fleet[a.model];
 if(!nearby(a.p,108+length(a.model))&&
    !(a.snapped&&nearby(a.piece[1].p,108+length(a.model))))return;
 for(int j=0;j<a.tears;j++){
  const auto& h=a.hole[j];
  for(int side=-1;side<=1;side+=2){
   float z=h.p.z+side*h.h.z;
   if(ab(z)>.49f*length(a.model))continue;
   Frame f(a,shellOwner(a,z));
   V c=section(m,z);float r=c.z;
   // The opening is clipped against the original model coordinates.
   // Deform only the surviving endpoints, as in the aircraft vertex pass.
   for(int i=0;i<12;i++){
    float t=i*.52359878f;
    V radial={cosf(t),sinf(t),0};
    V edge=V{c.x,c.y,z}+radial*r;
    if(ab(edge.x-h.p.x)>h.h.x||ab(edge.y-h.p.y)>h.h.y)continue;
    V p=f(deformed(a,edge));if(!nearby(p,108))break;
    U key=U(43*j+7*i+side);
    V dz={0,0,side*mn(.28f*r,.48f*h.h.z)};
    V start=edge+dz*.42f;
    V end=edge-dz*(.2f+1.24f*Phys::noise(key))+radial*((.31f*Phys::noise(key+1)-.085f)*r);
    strut(f(deformed(a,start)),f(deformed(a,end)),(.026f+.033f*Phys::noise(key+2))*r,
          i%3?(edge.y<-.44f*r?0x1d3658u:0xc0c6cdu):0x545761u);
   }
  }
  // Along each longitudinal opening, find where the clipping planes
  // intersect the tapered shell. Curl a few painted edges outwards while
  // leaving a clear view of the cabin and the intact upper skin.
  if(j>=4)continue;
  for(int i=0;i<6;i++){
   U key=U(73*j+31*i+a.model);
   float z=h.p.z+h.h.z*((i+.17f+.66f*Phys::noise(key))*.3333333f-1);
   if(ab(z)>.48f*length(a.model))continue;
   Frame f(a,shellOwner(a,z));
   V c=section(m,z);float r=c.z;c.z=z;
   if(!nearby(f(deformed(a,c)),95))continue;
   for(int n=0;n<8;n++){
    int mode=(n+int(key))%8;
    V normal=(mode&1)?V{1,0,0}:V{0,1,0};
    V tangent={normal.y,normal.x,0};
    float side=mode&2?-1.f:1.f;
    float d=dot(h.p-c,normal)+side*dot(h.h,normal);
    if(ab(d)>.975f*r)continue;
    V radial=normal*d+tangent*((mode&4?-1.f:1.f)*__builtin_sqrtf(r*r-d*d));
    V edge=c+radial;
    if(ab(dot(edge-h.p,tangent))>=dot(h.h,tangent)-.03f)continue;
    V along=norm(normal-radial*(d/(r*r)))*side;
    V base=edge+along*(.093f*r);
    if(cutOut(a,{base,0,0}))continue;
    V tip=edge-along*(r*(.09f+.24f*Phys::noise(key+1)))+
          radial*(.071f+.16f*Phys::noise(key+2))+V{0,0,r*(.19f*Phys::noise(key+3)-.1f)};
    U rgb=i%3==1?0x858789u:edge.y<-.36f*r?0x25364du:0xc6c9c8u;
    strut(f(deformed(a,base)),f(deformed(a,tip)),(.031f+.041f*Phys::noise(key+4))*r,rgb);
    break;
   }
  }
 }
}
// Thin chips are visual only. Derive their colour from the fleet's belly
// and upper skin finishes. The broad face catches sunlight briefly as
// it tumbles, rather than glowing continuously in either camera.
static void flake(V p,U key,float t,float size,bool earth,bool rest=false){
 using Phys::noise;
 float yaw=noise(key+2)*6.28318f+(rest?0:t*(4+noise(key+3)*13));
 float tilt=rest?0:noise(key+5)*6.28318f+t*(8+noise(key+6)*16);
 yaw-=6.2831853f*fl((yaw+3.1415927f)/6.2831853f);
 tilt-=6.2831853f*fl((tilt+3.1415927f)/6.2831853f);
 bool glass=key%5==0;
 U paint=key%4==0?0x182d50u:key%4==1?0xe9eef1u:key%4==2?0x68737eu:0xb6bdc1u;
 U rgb=earth?(key%3?0x6b492du:0x637536u):glass?0x6fabbcu:paint;
 U mat=earth?1u:4u;
 V h=V{.49f+.32f*noise(key+7),earth?.18f:.043f,earth?.29f:.14f+.17f*noise(key+9)}*size;
 if(!rest&&!earth&&Render::daylight>.16f&&Render::weather!=2){
  V n={-cosf(yaw)*sinf(tilt),cosf(tilt),sinf(yaw)*sinf(tilt)};
  V eye=norm(::camera.eye-p);
  float warm=clamp((Render::daylight-.32f)/.68f,0,1);
  V halfLight=norm(eye+norm(V{-.684f,.162f+.58f*warm,.434f}));
  if(ab(dot(halfLight,n))>(glass?.948f:.976f)){
   rgb=glass?0xc9f2ffu:0xfff3dcu;mat=hot;
   // A short highlight along the exposed edge, only on grazing flashes.
   h.x*=1.19f;h.y*=1.36f;
  }
 }
 if(rest)p.y+=h.y+.004f;
 ::emit({p,h,rgb,mat,yaw,tilt});
}
static void airFragments(const State& a){
 if(!a.crashed||!a.tears||a.crashAge>69||a.grounded)return;
 const auto& opening=a.hole[0];
 float r=fleet[a.model].spec.radius;
 float power=clamp((a.startSpeed-len(a.v)*.51f)/speed(a.model),0,1);
 if(power<.13f)return;
 // Reconstruct the opening's release point over the first second with
 // the airframe's current linear and angular velocity. The biased spray
 // separates the two opposing skins without another replay buffer.
 float age=a.crashAge/60.f;
 V arm=a.orient().rotate(opening.p);
 V point=a.p+arm-(a.v+cross(a.omega,arm))*age-V{0,4.905f*age*age,0};
 if(point.y<.22f||!nearby(point,183))return;
 V z=a.orient().z,x=a.orient().x,y=a.orient().y;
 U seed=Phys::mix(U(a.age-a.crashAge)^U(fl(opening.p.z*17))*711u);
 for(int i=0;i<10+int(22*power);i++){
  U key=seed+U(i)*131;
  float t=age-.068f*Phys::noise(key);
  if(t<0)continue;
  float theta=6.283185f*Phys::noise(key+1);
  V ray=x*cosf(theta)+y*sinf(theta);
  V v=(ray*(6+29*Phys::noise(key+2))+z*(28*Phys::noise(key+3)-9))*(.39f+.69f*power);
  float drift=t/(1+t*(.53f+.95f*Phys::noise(key+5)));
  V p=point+ray*(r*.42f)+v*drift-V{0,4.905f*t*t,0};
  if(p.y<.05f)continue;
  float fade=clamp((.75f+.37f*Phys::noise(key+6)-t)*4,0,1);
  if(fade<.03f)continue;
  float size=(.09f+.33f*Phys::noise(key+4))*clamp(r*.65f,.66f,1.28f)*fade;
  if(i%4==0){
   if(t>=.135f+.11f*Phys::noise(key+11))continue;
   strut(p,p+v*.025f,.079f*size,i%8?0xff9439u:0xffdf95u,hot);
  }else flake(p,key,t,size,false);
 }
}
static void groundFragments(const State& a,int tick,float power){
 V at=a.impactSite;
 if(at.y< -3.9f||power<.17f||!nearby(at,tick<90?165.f:70.f))return;
 bool soft=a.impactMat==1;
 V axis=heading(a.impactV),side={-axis.z,0,axis.x};
 float slide=clamp(len(V{a.impactV.x,0,a.impactV.z})*.021f,0,1);
 U seed=Phys::mix(U(fl(at.x*17))+U(fl(at.z*9))*511+U(a.impactTick));
 // A small number of larger flakes remain at the strike. Re-sample
 // the edited ground so a second crater doesn't strand them in the air.
 for(int i=0;i<(tick<116?12+int(21*power):8);i++){
  U key=seed+U(i)*109;
  float t=(tick-int(Phys::noise(key)*10))/60.f;
  if(t<0)continue;
  float phi=Phys::noise(key+1)*6.283185f;
  bool clod=soft&&i%3;
  V radial=axis*cosf(phi)+side*sinf(phi);
  V throwV=(radial*(3.8f+13*Phys::noise(key+3))+axis*(slide*8))*(.38f+.71f*power);
  float rise=(3.7f+5.27f*Phys::noise(key+4))*(.57f+.53f*power);
  float duration=rise/5.8f;
  bool rest=t>=duration;
  if(rest&&i>=8)continue;
  float time=mn(t,duration);
  V p=at+throwV*(time/(1+.69f*time));
  p.y=mx(at.y,-.17f)+.081f+time*(rise-5.8f*time);
  float size=(.13f+.34f*Phys::noise(key+5))*(.48f+.6f*power);
  if(rest){
   p.y=runway({p.x,.48f,p.z},5);
   if(p.y< -3.9f)continue;
  }else if(i>=8){
   size*=clamp((duration-t)*5,0,1);
   if(size<.018f)continue;
  }
  flake(p,key,time,size,clod,rest);
 }
}
// A small number of directed streaks supplement the GPU's radial shower.
// Trajectories use birth-time seeds so they stay continuous in each eye.
static void sparks(const State& a,int tick,float power){
 V at=a.impactSite;
 if(!nearby(at,145)||tick>39||power<.08f||at.y< -3.9f)return;
 at.y=mx(-.08f,at.y);
 V axis=heading(a.impactV),perp={-axis.z,0,axis.x};
 bool soil=a.impactMat==1;
 int count=5+int((soil?9:18)*power);
 for(int i=0;i<count;i++){
  U key=U(a.impactTick)*23+U(i)*41;
  float t=(tick-int(Phys::noise(key+3)*9))/60.f;
  if(t<0||t>.13f+.35f*Phys::noise(key+4))continue;
  V vel=(axis*(20*Phys::noise(key)-5)+perp*(22*Phys::noise(key+1)-11)+V{0,2+8*Phys::noise(key+2),0})*(.28f+.8f*power);
  V p=at+vel*t+V{0,.067f-7*t*t,0};
  if(p.y<at.y)continue;
  bool glowing=!soil||i%4==0;
  strut(p,p+(vel-V{0,14*t,0})*(glowing?.033f:.011f),glowing?.027f:.065f,
        glowing?(i%3?0xff8429:0xffcb59):0x604326,glowing?hot:1u);
 }
}
} // CrashFX

// The torn kerf is clipped in both fleet passes. Populate each of its lips
// in the *current owner's frame*, including a second, inboard separation.
static void wingRib(const State& a,int part,int owner,float station,float spanDir){
 using namespace CrashFX;
 auto s=AirFit::section(a.model,part,station);
 Frame f(a,owner);
 float w=s.aft-s.fore,h=s.top-s.bottom;
 if(w<.1f||h<.012f)return;
 float sign=part==2?-1.f:1.f;
 auto point=[&](float span,float chord,float height){
  V p={sign*(station+span*spanDir),.5f*(s.top+s.bottom)+height*h,s.fore+chord*w};
  return f(a.piece[owner].away?p:bentWing(a,part,p));
 };
 if(!nearby(point(0,.5f,0),128))return;
 int n=int(clamp(w/.29f,6,21));
 float gauge=clamp(.075f*h,.009f,.041f);
 for(int j=0;j<n;j++){
  U seed=U(owner*741+j*19+int(station*476));
  float x=float(j)/n,y=float(j+1)/n;
  auto rail=[&](float u,float side){
   return point(-.092f,u,side*(.083f+.34f*sinf(3.14159265f*u)));
  };
  strut(rail(x,1),rail(y,1),gauge,0xaab9c0);
  strut(rail(x,-1),rail(y,-1),gauge,0x47535a);
  strut(rail(x,j%2?-1:1),rail(y,j%2?1:-1),gauge*.76f,0x697b86);
  if(!(j%3))strut(rail(x,1),rail(x,-1),gauge*1.49f,0x384650);
  float tilt=Phys::noise(seed),slide=Phys::noise(seed+1);
  float side=j%3==1?-1.f:1.f;
  V root=rail(x,side),tip=point(.048f+.33f*slide,x+.018f,side*(.21f+.64f*tilt));
  strut(root,tip,gauge*(j%3?1.08f:1.63f),j%3?0xd3d7d9:0x738088);
  if(tilt>.53f){
   V end=point(.13f+.39f*slide,x+.038f,side*(.04f+.36f*tilt));
   strut(tip,end,gauge*.56f,j%2?0xc57c3e:0x333636);
  }
 }
}
void wreckDetail(const State& a){
 for(int j=6;j<wingEnd;j++)if(a.piece[j].away){
  int k=2+(j&1);
  int inner=k;
  for(int i=k+4;i<wingEnd;i+=2)if(a.piece[i].away&&ab(a.piece[i].hi-a.piece[j].lo)<.001f)inner=i;
  wingRib(a,k,j,a.piece[j].lo,-1);
  wingRib(a,k,inner,a.piece[j].lo,1);
 }
 if(a.snapped&&a.piece[1].away){
  auto& bay=a.piece[aftBay];
  CrashFX::ribs(a,a.seam,0,bay.away?aftBay:1);
  if(bay.away)CrashFX::ribs(a,bay.hi,aftBay,1);
 }
 if(a.tears&&mapMode)CabinRush::draw(a);
 if(a.tears&&!streetMode)CrashFX::tornEdges(a);
 if(!a.impactTick){CrashFX::airFragments(a);return;}
 int tick=a.age-a.impactTick;
 float power=CrashFX::severity(a);
 if(tick<0||power<.05f)return;
 CrashFX::groundFragments(a,tick,power);
 // Scrapes on hard surfaces. Validate the supporting height on revisit
 // rather than drawing across a hole in a subsequently changed surface.
 if(a.impactMat==2&&a.impactSite.y> -3.9f&&CrashFX::nearby(a.impactSite,67)){
  V dir=CrashFX::heading(a.impactV),side={dir.z,0,-dir.x};
  float yaw=atan2f(-dir.z,dir.x),size=.21f+.75f*power;
  for(int i=0;i<4;i++){
   float q=Phys::noise(U(a.impactTick)+U(i*7));
   V p=a.impactSite+dir*((q-.23f)*size)+side*((i-1.5f)*size*.38f);
   float h=runway({p.x,.58f,p.z},5);
   if(ab(h-a.impactSite.y)>.069f)continue;
   p.y=h+.008f;
   ::emit({p,{size*(.52f+.62f*q),.006f,size*(.032f+.1f*q)},i%2?0x393536u:0x473e37u,2,yaw+.09f*(q-.5f),0});
  }
 }
 if(tick>144)return;
 CrashFX::sparks(a,tick,power);
 for(int k=4;k<=5;k++){
  float glow=CrashFX::heat(a,k,tick);
  if(glow<.045f)continue;
  V p=CrashFX::exhaust(a,k);
  if(!CrashFX::nearby(p,171))continue;
  const auto& b=a.piece[k];
  float phase=tick*.62f+k*17.f;
  float r=clamp(fleet[a.model].spec.radius,.7f,2.3f)*glow;
  V wind=V{.25f,0,-.12f}-b.v*.019f;
  for(int i=0;i<5;i++){
   float theta=i*1.256637f;
   V start=p+V{cosf(theta),0,sinf(theta)}*(r*.18f);
   V flame=V{.14f*sinf(phase+theta),.76f+.24f*sinf(phase*.79f+2*theta),.11f*cosf(phase-theta)}+wind;
   V mid=start+flame*(.47f*r);
   CrashFX::strut(start,mid,.106f*r,i%2?0xffb331:0xff791c,CrashFX::hot);
   CrashFX::strut(mid,mid+(flame+wind)*(.32f*r),.044f*r,0xed4f13,CrashFX::hot);
  }
 }
}

