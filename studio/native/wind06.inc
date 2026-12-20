// A clipped shell emits narrow condensation streamlines and, for the most
// recent tear, a brief puff of entrained dust. No particle pool or world edits.
// Rendering twice for a close-up, split view, or paused replay cannot advance it.
int windCount06;
namespace Slipstream06 {
struct Strand {
 V root;float seed;
 V outward;float extent;
 V velocity;float clock;
 float weight,dust,reach,angle;
};
static_assert(sizeof(Strand)==64);
static U ribbon,vao,stream;
static bool prepare(){
 using namespace Render::GPU;
 if(ribbon)return true;
 ribbon=program("Airframe slipstream",R"GLSL(
 layout(location=0) in vec4 anchor;
 layout(location=1) in vec4 surface;
 layout(location=2) in vec4 motion;
 layout(location=3) in vec4 properties;
 out vec2 uv;
 out vec4 shade;
 flat out vec3 pattern;
 // The first section vents from the cabin. The accelerated flow farther
 // out trails the moving skin and curls around a pair of shear vortices.
 vec3 path(float s,vec3 n,vec3 down,vec3 across,float distanceAlong,float phase){
  float size=surface.w, vent=smoothstep(.0,.53,s);
  float exitRamp=max(0.,(s-.14)/.86);
  float wave=s*12.-phase;
  float swirl=(.026+.095*s)*size;
  float lift=mix(-properties.z,.22+.34*anchor.w,vent)+s*size*.35;
  lift+=swirl*cos(wave)+size*.04*sin(phase*.47+s*21.);
  float crossFlow=swirl*(sin(wave)+.4*sin(1.91*wave+properties.w));
  return anchor.xyz+n*lift+down*(distanceAlong*exitRamp*exitRamp+.17*size*s)
       +across*crossFlow;
 }
 void main(){
  int j=gl_VertexID%6;
  float side=(j==0||j==2||j==3)?-1.:1.;
  float s=float(gl_VertexID/6+((j==2||j==3||j==5)?1:0))/16.;
  float seed=anchor.w;
  bool dust=properties.y>0.;
  vec3 n=surface.xyz;
  vec3 relative=vec3(windState.x,0.,windState.y)-motion.xyz;
  float airspeed=length(relative);
  // Keep the slipstream tangent when the opening is on the windward side.
  relative-=n*min(dot(relative,n),0.);
  vec3 down=normalize(relative+.005*n);
  vec3 axis=cross(n,down);
  if(dot(axis,axis)<.001)axis=cross(n,abs(n.y)>.93?vec3(1,0,0):vec3(0,1,0));
  vec3 across=normalize(axis);
  // Speed changes the trail length, never the phase accumulated on a long flight.
  float phase=motion.w*(15.+3.*seed)+seed*53.;
  float reach=(1.05+min(airspeed,205.)*.091)*(.57+.7*seed)*(.68+.32*surface.w);
  if(dust)reach*=.83;
  vec3 p=path(s,n,down,across,reach,phase);
  vec3 tangent=path(s+.012,n,down,across,reach,phase)-path(s-.012,n,down,across,reach,phase);
  vec3 axisView=cross(tangent,p-eye);
  vec3 widthAxis=dot(axisView,axisView)<1.e-9?across:normalize(axisView);
  float range=length(p-eye);
  float envelope=smoothstep(0.,.16,s)*(1.-smoothstep(.58,1.,s));
  float width=(dust?.14+.39*s:.018+.013*seed+.011*s)*surface.w;
  // Keep distant threads above subpixel width without a screen-space overlay.
  width=max(width,min(.061,range*pixel.y*tanY*1.15))*(.15+.85*sqrt(envelope));
  gl_Position=camera(p+widthAxis*(width*side));
  uv=vec2(s,side);
  float alpha=properties.x*envelope*smoothstep(.2,.87,range);
  vec3 fill=skyLight(),key=sunlight();
  vec3 tone=dust?vec3(.72,.69,.63)*(.29+.37*fill+.09*key):
                 vec3(.77,.91,1.)*(.55+.82*fill+.19*key);
  shade=vec4(tone,alpha);
  pattern=vec3(phase,properties.w,properties.y);
 }
 )GLSL",R"GLSL(
 in vec2 uv;
 in vec4 shade;
 flat in vec3 pattern;
 layout(location=0) out vec4 result;
 void main(){
  float s=uv.x,x=abs(uv.y),t=pattern.x;
  float gain=shade.w;
  vec3 colour=shade.xyz;
  if(pattern.z>0.){
   // Wispy, advected grain without alpha-tested particles or overdraw
   // from full-screen sprites. Mottling is local to each smoke ribbon.
   vec2 st=vec2(s*9.-t*.43,uv.y*1.65+pattern.y);
   float billow=noise(st)+.45*noise(st*2.07+3.6);
   gain*=pattern.z*(1.-smoothstep(.07,1.,x))*smoothstep(.22,1.13,billow);
   colour*=.69+.48*billow;
  }else{
   float pulse=.51+.49*cos(s*15.-t+pattern.y);
   float line=1.-smoothstep(.03,.58,x);
   float rim=smoothstep(.12,.45,x)*(1.-smoothstep(.48,1.,x));
   // Cool shadowed edge against the sky, soft highlight over the darker cabin.
   colour=mix(colour,vec3(.12,.24,.32),smoothstep(.21,.58,x));
   gain*=(line+.36*rim)*(.31+.69*pulse*pulse);
  }
  result=vec4(colour,gain);
 }
 )GLSL");
 if(!ribbon){if(isTest)fail("slipstream shader");return false;}
 GenVertexArrays(1,&vao);GenBuffers(1,&stream);
 BindVertexArray(vao);BindBuffer(ARRAY,stream);
 for(int j=0;j<4;j++)attribute(j,4,sizeof(Strand),16*j);
 return true;
}

// Intersect a longitudinal plane of the clipping box with the model's
// original tapered section. Top and side cuts use complementary axes.
static bool edge(const State& a,int index,int lane,U key,V& point,V& normal){
 auto& cut=a.hole[index];
 float random=Phys::noise(key);
 float side=(lane&1)?1.f:-1.f;
 for(int trial=0;trial<3;trial++){
  float z=cut.p.z+cut.h.z*(trial==0?(lane%3?.88f*side:(random-.5f)*1.37f):
                            trial==1?(random-.5f)*.56f:-side*.72f);
  if(ab(z)>.497f*length(a.model))continue;
  V section=CrashFX::section(fleet[a.model],z);
  float r=section.z;if(r<.08f)continue;
  V c={section.x,section.y,z};
  V d=cut.p-c;
  bool lateral=ab(d.x)>=ab(d.y);
  for(int axis=0;axis<2;axis++,lateral=!lateral){
   V out=lateral?V{1,0,0}:V{0,1,0},across={out.y,out.x,0};
   float start=dot(d,across),width=dot(cut.h,across);
   float lo=mx(-r*.99f,start-width),hi=mn(r*.99f,start+width);
   if(hi<=lo)continue;
   float u=lane%3?(.12f+.76f*random):((lane/3)%2?.87f:.13f);
   float t=lo+(hi-lo)*u;
   float radius=__builtin_sqrtf(mx(0,r*r-t*t));
   float sign=dot(d,out)<0?-1.f:1.f;
   if(ab(dot(d,out)-sign*radius)>dot(cut.h,out)+.005f)continue;
   normal=(out*(sign*radius)+across*t)/r;point=c+normal*r;
   bool buried=false;
   for(int i=0;i<a.tears;i++)if(i!=index&&Phys::together(point-a.hole[i].p,a.hole[i].h))buried=true;
   if(!buried)return true;
  }
 }
 return false;
}
} // namespace Slipstream06

void wind06(const State& a,V eye){
 if(!a.exists||!a.tears)return;
 constexpr float range=184;
 V delta=a.p-eye;
 if(dot(delta,delta)>range*range&&(!a.snapped||dot(a.piece[1].p-eye,a.piece[1].p-eye)>range*range))return;
 float speed2=dot(a.v,a.v);
 if(speed2<64&&(!a.snapped||dot(a.piece[1].v,a.piece[1].v)<64))return;
 using namespace Slipstream06;
 // Nine air filaments per opening plus at most four short-lived wisps
 // on the newest cut. Invalid or uncommitted reservations are never sampled.
 Strand list[skinSlots07*9+6];int n=0;
 for(int j=0;j<a.tears&&j<skinSlots07;j++){
  const auto& h=a.hole[j].h;
  if(!(h.x>0&&h.y>0&&h.z>0))continue;
  float area=mn(9.f,4*mx(h.x*h.y,mx(h.x*h.z,h.y*h.z)));
  float size=clamp(__builtin_sqrtf(area)*.42f,.32f,1.28f);
  int lanes=3+int(size*4.7f);
  // wound() records nextShear=age+2. It is part of the flight snapshot.
  float dust=j+1==a.tears&&a.nextShear>=2?
   clamp(1.f-(float(a.age)-float(a.nextShear)+2.f)/94.f,0,1):0;
  for(int i=0;i<lanes;i++){
   U key=U(j*2909+i*41+a.model*707+53);
   V p,radial;if(!edge(a,j,i,key,p,radial))continue;
   int tail=a.snapped&&p.z>=a.seam;
   CrashFX::Frame frame(a,tail);
   V anchor=frame(deformed(a,p)),normal=frame.q.rotate(radial);
   V arm=anchor-(tail?a.piece[1].p:a.p);
   V v=tail?a.piece[1].v+cross(a.piece[1].omega,arm):a.v+cross(a.omega,arm);
   float pace=clamp((len(v)-8.f)/63.f,0,1);
   float fade=clamp((154.f-len(eye-anchor))/61.f,0,1);
   if(fade*pace<.002f)continue;
   float salt=Phys::noise(key+2);
   float weight=pace*fade*(.32f+.23f*salt)*(.56f+.44f*size);
   float reach=mn(1.24f,size*(.65f+.59f*Phys::noise(key+1)));
   Strand line={anchor,salt,normal,size,v,(a.age%600000)/60.f,weight,0,reach,salt*6.2831853f};
   list[n++]=line;
   if(dust>.008f&&i<4){
    line.seed=Phys::noise(key+4);line.dust=.83f*dust*dust;
    line.angle+=3.4f;line.reach*=.53f;
    list[n++]=line;
   }
  }
 }
 if(!n||!Slipstream06::prepare())return;
 using namespace Render::GPU;
 Enable(DEPTH_TEST);DepthMask(0);DepthFunc(GEQUAL);
 Disable(CULL);Enable(BLEND);BlendFunc(0x0302,0x0303);
 BindVertexArray(Slipstream06::vao);BindBuffer(ARRAY,Slipstream06::stream);
 BufferData(ARRAY,size_t(n)*sizeof(Strand),list,STREAM);
 UseProgram(Slipstream06::ribbon);DrawArraysInstanced(TRIS,0,16*6,n);
 windCount06+=n;
 Disable(BLEND);BindBuffer(ARRAY,0);BindVertexArray(emptyVao);UseProgram(0);
}
