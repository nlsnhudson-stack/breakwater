// What a hole in an aircraft shows and does: the frames and stringers of the
// shell, floor beams, lining, wires, and for a few seconds in the air the whole
// cabin rushing out through it. Drawn only, worked out from the saved flight,
// so a replay or a second player sees the same thing. Nothing here is solid.
namespace CabinRush {
constexpr int zBins=330,turns=60;
static float shell[count][zBins][turns]; // distance of the skin from the centre line
static void measure(const Model& m,int id,const B* data){
 auto& spec=m.spec;const U* ix=(const U*)(data+spec.vertices*32);auto& R=shell[id];
 for(auto& a:R)for(auto& r:a)r=0;
 const float most=spec.radius*1.5f;
 for(U i=0;i<spec.sections[0]+spec.sections[1];i+=3){
  const U owner=((const U*)data)[8*ix[i]+7]&255;if(owner!=0)continue;
  const V a=*(const V*)(data+32*ix[i]),b=*(const V*)(data+32*ix[i+1]),c=*(const V*)(data+32*ix[i+2]);
  const int n=int(clamp(mx(len(b-a),len(c-a))*7,1,48));
  for(int u=0;u<=n;u++)for(int v=0;v<=n-u;v++){
   const V p=a+(b-a)*(float(u)/n)+(c-a)*(float(v)/n);const float r=__builtin_sqrtf(p.x*p.x+p.y*p.y);if(r>most||r<.3f)continue;
   const int z=int(p.z*4+zBins/2),t=int((atan2f(p.y,p.x)+3.14159265f)*(turns/6.2831853f));
   if(U(z)<U(zBins)){float& q=R[z][t%turns];q=mx(q,r);}
  }
 }
}
static float skin(int id,float z,float a){
 const int k=int(clamp(z*4+zBins/2,1,zBins-2)),t=int((a+3.14159265f)*(turns/6.2831853f)+turns)%turns;
 // The middle one of the neighbours, so an aerial does not count as skin.
 float v[5]={shell[id][k][t],shell[id][k-1][t],shell[id][k+1][t],shell[id][k][(t+1)%turns],shell[id][k][(t+turns-1)%turns]};
 for(int i=1;i<5;i++)for(int j=i;j&&v[j]<v[j-1];j--){const float s=v[j];v[j]=v[j-1];v[j-1]=s;}
 return v[2];
}
struct Shred {V a,b;float w,phase;U rgb;int kind;}; // 0 stiff, 1 wire, 2 lining, 3 curled skin
struct Torn {const State* of;int model,tears;V first,last;int n;Shred bit[420];};
static Torn torn[4];static int turn;
static const Tear* mouth(const State& a){return a.tears?&a.hole[(a.tears<skinSlots07?a.tears:skinSlots07)-1]:nullptr;}
static int since(const State& a){return a.nextShear>1?a.age-a.nextShear+2:99999;}
static bool near(V a,V b){const V d=a-b;return dot(d,d)<1e-6f;}
static V radial(float t){return {cosf(t),sinf(t),0};}
static void add(Torn& w,V a,V b,float size,U rgb,int kind,float phase){if(w.n<420)w.bit[w.n++]={a,b,size,phase,rgb,kind};}
static void study(const State& a,Torn& w){
 w={&a,a.model,a.tears,a.hole[0].p,mouth(a)->p,0,{}};
 constexpr U primer=0x6d7455,bright=0x9aa1a4;const Cabin& c=cabin[a.model];
 for(int j=0;j<a.tears&&j<8;j++){
  const Tear& h=a.hole[j];if(ab(h.p.z)>length(a.model)*.47f)continue;
  // Frames run round the shell every half metre.
  const float gap=.53f,lo=h.p.z-h.h.z,hi=h.p.z+h.h.z;
  for(float z=gap*fl(lo/gap+1);z<hi;z+=gap){
   bool was=true;float last=0;
   for(int k=0;k<=120;k++){
    const float t=k*.05235988f-3.14159265f,r=skin(a.model,z,t);if(r<.3f){was=true;last=t;continue;}
    const V p=radial(t)*(r-.07f)+V{0,0,z};const bool gone=emptySkinOf(a,p);
    if(k&&gone!=was){
     const float way=gone?1.f:-1.f,edge=gone?last:t;const U key=U(j*977+k*31+int(z*53)+a.model*7);const float q=Phys::noise(key);
     const float at=edge,bend=(.10f+.34f*q)/mx(.5f,r)*way;
     const V root=radial(at-way*.30f/r)*(skin(a.model,z,at)-.07f)+V{0,0,z},mid=radial(at+bend*.55f)*(r-.06f)+V{0,0,z+.05f*(q-.5f)},tip=radial(at+bend)*(r-.05f+.22f*Phys::noise(key+1))+V{0,0,z+.24f*(Phys::noise(key+2)-.4f)};
     add(w,root,mid,.030f,primer,0,0);add(w,mid,tip,.024f,k%2?primer:bright,0,0);
     if(q>.35f)add(w,radial(at)*(r-.12f)+V{0,0,z+.16f},{},.26f+.40f*q,q>.7f?0xe8dfc4:0xd8b968,2,q*6.28f);
     if(p.y>c.floor+c.ceiling*.45f&&w.n<390){for(int e=0;e<3;e++)add(w,radial(at-way*.05f/r)*(r-.15f-.05f*e)+V{0,0,z+.07f*(e-1.f)},{},.55f+.75f*Phys::noise(key+7+e),(key+e)%4==0?0x7c2a24:(key+e)%4==1?0x23272c:(key+e)%4==2?0xb9b5a8:0x31363c,1,Phys::noise(key+9+e)*6.28f);}
    }
    was=gone;last=t;
   }
  }
  // Stringers run fore and aft between them; the skin peels back over them.
  for(int k=0;k<48;k++){
   const float t=k*.1308997f-3.14159265f;
   for(int e=-1;e<=1;e+=2){
    float z=h.p.z;const float r0=skin(a.model,z,t);if(r0<.3f||!emptySkinOf(a,radial(t)*r0+V{0,0,z}))break;
    while(ab(z-h.p.z)<h.h.z+.1f&&emptySkinOf(a,radial(t)*skin(a.model,z,t)+V{0,0,z}))z+=e*.04f;
    const float r=skin(a.model,z,t);if(r<.3f)continue;
    const U key=U(j*577+k*13+(e>0)*7+a.model);const float q=Phys::noise(key),l=.09f+.34f*q*q;
    const V n=radial(t),root=n*(r-.045f)+V{0,0,z+e*.32f},tip=n*(r-.045f+.16f*Phys::noise(key+1)-.03f)+V{0,-.05f*q,z-e*l};
    add(w,root,tip,.012f,k%3?primer:bright,0,0);
    if(k%2==0){const float s=.10f+.20f*Phys::noise(key+4);add(w,n*(r-.004f)+V{0,0,z+e*.16f},n*(r+s*.75f)+V{0,0,z-e*s},.075f+.05f*q,a.model==7&&n.y*r<-.3f?0x1b2a48:0xd5dadc,3,q*6.28f);}
   }
  }
  // Floor panels go first. The beams under them, and the seat rails, stay.
  const float floors[2]={c.floor,.4f};
  for(int d=0;d<(a.model==7?2:1);d++){
   for(float z=gap*fl(lo/gap+1);z<hi;z+=gap){
    float from=99,to=-99;for(float x=-c.half;x<=c.half;x+=.06f)if(emptySkinOf(a,{x,floors[d],z})){from=mn(from,x);to=mx(to,x);}
    if(to<from+.1f)continue;
    add(w,{from-.15f,floors[d]-.10f,z},{to+.12f,floors[d]-.10f,z},.042f,primer,0,0);
   }
   for(int k=-3;k<=3;k++)if(k){
    const float x=k*c.half*.27f;float from=99,to=-99;for(float z=lo;z<=hi;z+=.06f)if(emptySkinOf(a,{x,floors[d],z})){from=mn(from,z);to=mx(to,z);}
    if(to<from+.1f)continue;
    add(w,{x,floors[d]-.045f,from-.1f},{x,floors[d]-.045f,to+.1f},.018f,bright,0,0);
   }
  }
 }
}
static float angle(float x){return x-6.2831853f*fl((x+3.14159265f)/6.2831853f);}
static void slat(V first,V last,float thin,float wide,U rgb){
 const V d=last-first;const float l=len(d);if(l<.003f)return;
 ::emit({(first+last)*.5f,{l*.5f,thin,wide},rgb,0,atan2f(-d.z,d.x),atan2f(d.y,__builtin_sqrtf(d.x*d.x+d.z*d.z))});
}
static void draw(const State& a){
 const V eye=::camera.eye;const float r=fleet[a.model].spec.radius;
 if(!a.exists||!a.tears)return;
 const float reach=len(a.p-eye);if(reach>length(a.model)*.6f+70)return;
 Torn* w=nullptr;for(auto& t:torn)if(t.of==&a&&t.model==a.model&&t.tears==a.tears&&near(t.first,a.hole[0].p)&&near(t.last,mouth(a)->p))w=&t;
 if(!w){w=&torn[turn++&3];study(a,*w);}
 const auto q=a.orient();const V down=q.inverse(V{0,-1,0});const float pace=a.grounded?0:clamp(len(a.v)/85.f,0,1),clock=(a.age%72000)/60.f;
 auto place=[&](V p){CrashFX::Frame f(a,shellOwner(a,p.z));return f(deformed(a,p));};
 for(int i=0;i<w->n;i++){
  const Shred& s=w->bit[i];const V at=place(s.a);const float away=len(at-eye);if(away>62)continue;
  if(s.kind==0)CrashFX::strut(at,place(s.b),s.w,s.rgb,4);
  else if(s.kind==3){V tip=s.b;tip+=norm(V{s.a.x,s.a.y,0})*(.035f*pace*sinf(clock*41+s.phase));slat(at,place(tip),.006f,s.w,s.rgb);}
  else if(away<34){
   const V out=norm(V{s.a.x,s.a.y,0});const int legs=s.kind==1?5:3;V p=s.a,was=at;
   for(int k=0;k<legs;k++){
    const float beat=sinf(clock*(s.kind==1?17.f:23.f)-k*1.3f+s.phase),slow=sinf(clock*5.3f-k*.7f+s.phase*2);
    V d=down*(1-.86f*pace)+(V{0,0,.9f}+out*(.42f+.24f*slow))*pace+V{0,beat*.34f*pace,0}+V{.05f*slow,0,.05f*beat};
    p+=norm(d)*(s.w/legs);const V now=place(p);
    if(s.kind==1)CrashFX::strut(was,now,.0034f,s.rgb,0);else slat(was,now,.012f,.085f-.018f*k,s.rgb);
    was=now;
   }
   if(s.kind==1&&since(a)<900&&Phys::noise(U(a.age/3)*131+U(i)*17)>.982f)CrashFX::strut(was,was+(q.rotate(out)+V{0,-.6f,0})*.12f,.012f,0xffe3a0,CrashFX::hot);
  }
 }
 const int t=since(a);const Tear* h=mouth(a);if(!h||a.crashed)return;
 const Cabin c=cabinAt07(a.model,h->p);const V gate={h->p.x,h->p.y,h->p.z};const bool flying=!a.grounded&&len(a.v)>30;
 // Masks drop from the lockers all along the cabin.
 if(flying&&chairs[a.model].n>=20&&reach<length(a.model)*.6f+14)for(U j=0;j<chairs[a.model].n;j++){
  const V seat=centreOfSeat[a.model][j];if(ab(seat.z-h->p.z)>16||ab(seat.y-h->p.y)>1.9f)continue;
  const V local={seat.x,(seat.y>.4f&&a.model==7?.4f+2.44f:c.floor+c.ceiling)-.60f,seat.z-.18f};const V top=a.p+q.rotate(local);const float away=len(top-eye);if(away>11||emptySkinOf(a,local))continue;
  const float n=Phys::noise(j*37+5),u=(t-22-n*34)/60.f;if(u<0)continue;
  const float fall=u<.32f?u*u/.1024f:1-.22f*ab(sinf((u-.32f)*9))*expf(-(u-.32f)*3.5f),swing=.10f+.55f*expf(-u*.55f);
  const float side=clamp((h->p.z-seat.z)*.3f,-1,1)*swing*.8f,wave=sinf(clock*(3.1f+n)+n*6.28f)*swing*.35f;
  V d=norm(down+V{wave,0,side+wave*.6f});const V end=top+q.rotate(d)*(.46f*fall);
  CrashFX::strut(top,end,.0045f,0xe9ecec,0);::emit({end,{.031f,.030f,.031f},0xe6b81c,0,a.yaw,a.pitch});::emit({end-V{0,.075f,0},{.028f,.045f,.012f},0xe4e9ea,0,a.yaw,a.pitch});
 }
 // Paper, cups and blankets fly the length of the cabin and out.
 if(flying&&t<620&&reach<length(a.model)*.6f+40)for(int i=0;i<54;i++){
  const U key=U(i*71+a.tears*131);const float n=Phys::noise(key),life=.75f+.75f*Phys::noise(key+1),time=t/60.f-n*1.5f;if(time<0)continue;
  const int lap=int(time/life);if(lap>(i<14?6:i<34?1:0))continue;const float u=time/life-lap;const U k2=key+U(lap)*997;
  const float z=h->p.z+(Phys::noise(k2+2)-.5f)*(i%3?9.f:17.f);
  V from={(Phys::noise(k2+3)*2-1)*c.half*.72f,c.floor+.35f+1.25f*Phys::noise(k2+4),clamp(z,cabin[a.model].z0+.5f,cabinEnd[a.model]-.5f)},p;
  const V out=norm(V{h->p.x,h->p.y-c.floor-1,0}+V{0,.001f,0});
  constexpr float door=.70f;
  if(u<door){const float s=u/door;p=from+(gate-from)*(s*s*(1.35f-.35f*s));p.y+=.16f*sinf(s*9+n*6);p.x+=.13f*sinf(s*11+n*9)*(1-s);}
  else{const float s=(u-door)*life;p=gate+out*(s*(7+5*n))+V{0,1.5f*s*(n-.3f),len(a.v)*s*s*1.6f+4*s};}
  if(u<door&&p.y<c.floor+.05f)p.y=c.floor+.05f;
  const V at=a.p+q.rotate(p);if(len(at-eye)<(i%9==8?1.6f:.6f))continue;
  const int what=i%9;V size=what<5?V{.105f,.0025f,.074f}:what<7?V{.036f,.045f,.036f}:what<8?V{.11f,.014f,.08f}:V{.26f,.02f,.19f};
  const U rgb=what<4?0xf1f2ee:what<5?0xdfe7f2:what<7?0xf6f6f4:what<8?0x31455f:a.model==2?0xd86a25:0x4a64a0;
  ::emit({at,size,rgb,0,angle(n*6.28f+time*(5+7*n)),angle(n*3+time*(7+9*Phys::noise(k2+6)))});
 }
}
}
