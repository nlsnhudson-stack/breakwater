// Mesh sets baked from the same coachwork and city trim as the reference.
// Only changing instance records cross the graphics boundary each view.
#include "cars06.inc"
namespace Actors {unsigned displayRows(char);}
namespace Coach {
#include "coach_blocks06.inc"
struct Scar{V hit;float radius;};
// count packs scar count + 16*wear15 + 256*fire15; crumple packs the four
// Cars06 crumple zones (6 bits each). Both decoded in the vertex shader.
struct Instance{V p;float fx,fz,rgb,turn,crumple,tilt,brake,parked,count;Scar hits[5];float paths[4],offsets[4],bank,pad[3];};
static_assert(sizeof(Instance)==176);
struct Model {U vao,vertex,index,count[3];Phys::Pool<Instance> batch[3];};
Model cars[modelCount];
U shade,depth,instances;
int submittedCars;
#include "coach_street.inc"
namespace Street {
#include "coach_far.inc"
}
constexpr char vs[]=R"COACH(
layout(location=0) in vec3 pos;
layout(location=1) in vec3 normal;
layout(location=2) in vec2 swatch;
layout(location=3) in vec4 axle;
layout(location=4) in vec2 panel;
layout(location=5) in vec4 origin;
layout(location=6) in vec4 style;
layout(location=7) in vec4 ride;
layout(location=8) in vec4 scars[5];
layout(location=13) in vec4 travel;
layout(location=14) in vec4 offsets;
layout(location=15) in vec4 bank;
layout(std430,binding=9) readonly buffer Folds{vec4 folds[];};
out vec3 panelCoord;flat out int broken;flat out int wheelZone;
#ifndef SUN_PASS
out vec3 world,axisN,colour;
out vec2 uv;
flat out int coat;
flat out float stopLight;
out float damage;
flat out float charring;
flat out float burning;
#endif
mat2 rotate2(float a){float c=cos(a),s=sin(a);return mat2(c,s,-s,c);}
// The net a struck vehicle is bent by (see crush.inc), in its own axes.
int net;vec3 netLo,netSize;
vec4 bent(vec3 q){
 vec3 g=clamp((q-netLo)/netSize,0.,.9999)*vec3(16.,5.,7.);ivec3 i=ivec3(g);vec3 f=g-vec3(i);
 int n=net+8+(i.z*6+i.y)*17+i.x;
 return mix(mix(mix(folds[n],folds[n+1],f.x),mix(folds[n+17],folds[n+18],f.x),f.y),mix(mix(folds[n+102],folds[n+103],f.x),mix(folds[n+119],folds[n+120],f.x),f.y),f.z);
}
float ridge(float t){return abs(fract(t)-.5)*4.-1.;}
vec3 folded(vec3 q){
 vec4 d=bent(q);
 // Where the sheet was squeezed it breaks into sharp folds.
 float k=d.w*(1.-.35*d.w);
 float a=ridge(q.x*2.9+q.z*1.3+.35*sin(q.y*5.1+q.z*2.)),b=ridge(q.y*3.7-q.z*2.3+q.x*1.1+.3*sin(q.x*4.3));
 vec3 away=normalize(vec3(.25*(q.x-netLo.x-.5*netSize.x)/netSize.x,q.y-.62,q.z)+vec3(.0001));
 return q+d.xyz+away*k*(.052*a+.034*b);
}
void main(){
 // A panel lying loose: placed by the body it fell as.
 if(int(swatch.x)>=32&&bank.w<-1.1&&bank.w>-1.4){
  vec3 loc=origin.xyz+scars[0].xyz*pos.x+scars[1].xyz*pos.y+scars[2].xyz*pos.z;
  broken=0;panelCoord=vec3(-pos.x,pos.y,pos.z);wheelZone=(int(swatch.x)>>4)-2;
 #ifdef SUN_PASS
  gl_Position=casterSpace(loc);
 #else
  gl_Position=camera(loc);world=loc;axisN=scars[0].xyz*normal.x+scars[1].xyz*normal.y+scars[2].xyz*normal.z;
  colour=rgb(uint(swatch.y==0.?style.y:swatch.y));uv=panel;coat=(int(swatch.x)&15)+16;stopLight=-1.;damage=.32;charring=bank.w<-1.28?1.:0.;burning=0.;
 #endif
  return;
 }
 vec3 p=pos,n=normal;
 broken=int(bank.y);
 panelCoord=vec3(-pos.z/max(.1,bank.z)+2.5,pos.y-bank.w,pos.x);
 wheelZone=-1;net=-1;
 // Glass (coat 8) clips with its bay's window zone, matching the shell
 // bake, even where a raked windscreen crosses below the belt line.
 // city coat values occupy both low nibbles (0..30).
 bool street=int(swatch.x)>=32;
 if(street)wheelZone=(int(swatch.x)>>4)-2;
 else if((int(swatch.x)&15)==8)
  wheelZone=10+2*int(clamp(floor(panelCoord.x),0.,4.))+int(pos.x>=0.);
 if(axle.w>0.){
  int w=(axle.z<0.?0:2)+(axle.x>0.?1:0);
  wheelZone=20+w;
  mat2 roll=rotate2(-travel[w]/axle.w),turn=rotate2(axle.z<0.?style.z:0.);
  p-=axle.xyz;p.yz=roll*p.yz;p.xz=turn*p.xz;p+=axle.xyz;p.y+=offsets[w];
  n.yz=roll*n.yz;n.xz=turn*n.xz;
 }
 // ride.w packs scar count + 16*wear15 + 256*fire15 (see Actors::sculpture).
 float packedState=ride.w;
 int scarCount=int(mod(packedState,16.));
 float wear=floor(mod(packedState,256.)/16.)/15.;
 float fire=floor(packedState/256.)/15.;
 float stress=0.;
 for(int i=0;i<scarCount;i++){
  vec3 delta=(pos-scars[i].xyz)/max(.01,scars[i].w);
  stress=max(stress,1.-dot(delta,delta));
 }
 if(street&&bank.w<-1.5){
  net=(int(-bank.w+.5)-2)*824;netLo=folds[net].xyz;netSize=folds[net+1].xyz;stress=0.;
  panelCoord.y=pos.y-.8;
  if(axle.w<=0.){
   vec3 q=vec3(-p.z,p.y,p.x),m=vec3(-n.z,n.y,n.x);
   stress=bent(q).w;
   vec3 t=normalize(abs(m.y)<.8?cross(m,vec3(0.,1.,0.)):cross(m,vec3(1.,0.,0.))),s=cross(m,t);
   vec3 at=folded(q),u=folded(q+t*.03)-at,v=folded(q+s*.03)-at,c=cross(u,v);
   m=dot(c,c)>1e-12?normalize(c):m;if(dot(m,vec3(-n.z,n.y,n.x))<-.2)m=-m;
   // What hangs by its hinges: bonnet, boot and doors.
   int part=wheelZone==8?0:wheelZone==0?1:wheelZone==4||wheelZone==14?2:wheelZone==5||wheelZone==15?3:-1;
   if(part>=0){
    vec4 h=folds[net+2+part];
    if(h.w!=0.){vec3 o=h.xyz+bent(h.xyz).xyz;mat2 swing=rotate2(h.w);at-=o;if(part<2){at.xy=swing*at.xy;m.xy=swing*m.xy;}else{at.xz=swing*at.xz;m.xz=swing*m.xz;}at+=o;}
   }
   p=vec3(at.z,at.y,-at.x);n=vec3(m.z,m.y,-m.x);
  }else{
   vec4 d=bent(vec3(-axle.z,axle.y,axle.x));float tilt=folds[net+6][(axle.z<0.?0:2)+(axle.x>0.?1:0)];
   p-=axle.xyz;mat2 camber=rotate2(tilt);p.xy=camber*p.xy;n.xy=camber*n.xy;p+=axle.xyz+vec3(d.z,.35*max(0.,d.y),-d.x)*.7;
  }
 }else if(stress>0.&&(!street||axle.w<=0.)){
  p.xz*=vec2(1.)-vec2(.29,.195)*stress;
  p.y-=.22*stress*smoothstep(.18,.64,p.y);
  n=normalize(n+vec3(.5,-.4,.29)*stress);
 }
 // Progressive crumple zones, packed 6 bits each into style.w by
 // Cars06::packCrumple (front, rear, left, right). Mesh space is
 // (right, up, -forward), so the nose is at negative z. Each end folds
 // toward the cabin, pinches in and drops; sides cave in and twist the
 // roofline. Wheels (axle.w>0) keep their shape until they detach.
 if(axle.w<=0.&&net<0){
  int crumple=int(style.w+.5);
  float cF=float(crumple&63)/63.,cR=float((crumple>>6)&63)/63.;
  float cL=float((crumple>>12)&63)/63.,cRt=float((crumple>>18)&63)/63.;
  float bay=street?bank.z:1.;
  float fF=smoothstep(.85*bay,2.35*bay,-p.z);fF*=fF;
  p.z+=cF*.58*fF;p.x*=1.-.24*cF*fF;
  p.y-=cF*.20*fF*smoothstep(.30,1.05,p.y);
  float fR=smoothstep(.85*bay,2.35*bay,p.z);fR*=fR;
  p.z-=cR*.58*fR;p.x*=1.-.24*cR*fR;
  p.y-=cR*.18*fR*smoothstep(.30,1.05,p.y);
  float fL=smoothstep(.42,.98,-p.x);
  p.x+=cL*.36*fL;p.y+=cL*.05*fL*clamp(-p.z,-1.,1.);
  float fRt=smoothstep(.42,.98,p.x);
  p.x-=cRt*.36*fRt;p.y-=cRt*.05*fRt*clamp(-p.z,-1.,1.);
  // Whole-shell sag as wear accumulates: roof drops, pillars bow out.
  float roof=smoothstep(1.0,1.62,p.y)*(1.-smoothstep(.4,2.3,abs(p.z)));
  p.y-=wear*.13*roof;p.x*=1.+.05*wear*roof;
  if(street&&crumple!=0){
   // A crease runs through adjacent panels in shell space. The leading
   // edge buckles up behind the grille as the outer corners fold down.
   // Keeping this in the vertex path also deforms the cast shadow.
   float endFold=max(cF*smoothstep(.59,2.05,-pos.z),cR*smoothstep(.67,2.07,pos.z));
   float sideFold=max(cL*smoothstep(.37,.89,-pos.x),cRt*smoothstep(.37,.89,pos.x));
   float fold=max(endFold,sideFold);
   float crease=sin(9.1*abs(pos.z)+pos.x*1.14+1.41*pos.y);
   float upper=smoothstep(.28,.99,pos.y);
   float seam=smoothstep(.03,.98,fold);
   p.y+=seam*(.142*crease-.066*pos.x)*upper;
   p.x+=seam*(.102*crease+.056*pos.y);
   p.z+=endFold*endFold*(.071*pos.x+.103*crease)*upper;
   p.y-=roof*wear*wear*(.156+.081*pos.x);
   n=normalize(n+seam*vec3(.28*crease,-.41*pos.x,.23*crease));
   stress=max(stress,.86*fold);
  }
  n=normalize(n+vec3(cRt-cL,-.35*(cF+cR),.3*(cR-cF)));
 }
 // Once the solid geometry has been cut, use its true position for
 // rendering and shadows. Preserve local scratches, charring and normals.
 if(street&&bank.w<0.&&net<0&&axle.w<=0.)p=pos;
 float x=origin.w,z=style.x,lean=bank.x;
 // Two wheels in line tip over about the road instead of rising on one side.
 if(lean>4.){lean-=8.;mat2 tip=rotate2(lean);p.xy=tip*p.xy;n.xy=tip*n.xy;lean=0.;
  if(ride.x!=0.){mat2 rear=rotate2(atan(ride.x));p.yz=rear*p.yz;n.yz=rear*n.yz;}}else
 if(lean!=0.||ride.x!=0.){
  mat2 slope=rotate2(atan(ride.x)),side=rotate2(atan(lean));
  p.yz=slope*p.yz;n.yz=slope*n.yz;p.xy=side*p.xy;n.xy=side*n.xy;
 }
 mat3 basis=mat3(-z,0.,x,0.,1.,0.,-x,0.,-z);
 vec3 loc=origin.xyz+basis*p;
 #ifdef SUN_PASS
 gl_Position=casterSpace(loc);
 #else
 gl_Position=camera(loc);world=loc;axisN=basis*n;
 colour=rgb(uint(swatch.y==0.?style.y:swatch.y));uv=panel;
 coat=(int(swatch.x)&15)+(street?16:0);stopLight=ride.y-ride.z;damage=stress;
 charring=wear;burning=fire;
 #endif
}
)COACH";
#define PANEL_CLIP "in vec3 panelCoord;flat in int broken;flat in int wheelZone;\n" \
 "void clipPanel(){if(broken==0)return;int zone=wheelZone>=0?wheelZone:2*int(clamp(floor(panelCoord.x),0.,4.))+int(panelCoord.z>=0.)+10*int(panelCoord.y>=0.);if((broken&(1<<zone))!=0)discard;}\n"
constexpr char brokenDepth[]=PANEL_CLIP "void main(){clipPanel();}";
constexpr char fs[]=PANEL_CLIP R"COACH(
in vec3 world,axisN,colour;
in vec2 uv;
flat in int coat;
flat in float stopLight;
in float damage;
flat in float charring;
flat in float burning;
out vec4 outColour;
void main(){
 clipPanel();
 vec3 eyeVec=eye-world;
 float d=max(.001,length(eyeVec));
 vec3 v=eyeVec/d,n=normalize(axisN);
 if(dot(n,v)<0.)n=-n;
 vec3 r=reflect(-v,n);
 float inc=max(dot(n,sun),0.),vis=lightAt(world,n,inc);
 vec3 albedo=linearPaint(colour);
 float fresnel=fifth(1.-max(0.,dot(n,v)));
 float shine=pow(max(dot(sun,r),0.),135.);
 vec3 indoors=mix(vec3(.15,.135,.118),vec3(.47,.55,.66),.5+.5*n.y)*skyLight();
 vec3 light=albedo*(indoors+.42*sunlight()*inc*vis);
 if(coat>=16){
  int mat=coat-16;
  float alpha=1.;
  float edge=1.-smoothstep(.855,1.,max(abs(uv.x),abs(uv.y)));
  float rim=1.-edge;
  light*=1.+.08*rim;
  int coating=coatingIndex(colour);
  if(coating>=0){
   float rough=.5,metal=0.,gloss=1.;
   studioFinish(coating,world,axisN,n,albedo,rough,metal,alpha,gloss);
   float reflectance=mat==8?gloss:((1.-rough)*(.31+.62*metal));
   light=albedo*(indoors+.42*sunlight()*inc*vis)+reflectance*
     (air(r)*(.6+.4*fresnel)+sunlight()*vis*pow(max(dot(sun,r),0.),mix(184.,9.,rough)));
  }else if(mat==8){
   alpha=.21+.28*fresnel;
   light=albedo*.28*skyLight()+air(r)*(.62+.2*fresnel)+sunlight()*vis*shine;
  }else if(mat==0||mat==4&&wheelZone<20){
   // Lacquer over paint. It mirrors what stands round a car in a street: the
   // road below, a ragged line of roofs, and the sky.
   float turn=atan(r.x,r.z),roofs=.10+.09*noise(vec2(turn*4.3+world.x*.06,world.z*.06))+.05*noise(vec2(turn*17.,2.));
   vec3 lit=skyLight()+.30*sunlight(),road=vec3(.060,.062,.068)*lit,walls=vec3(.155,.138,.125)*lit;
   vec3 round=mix(mix(road,walls,smoothstep(-.10,.015,r.y)),air(r),smoothstep(roofs-.025,roofs+.045,r.y));
   float glaze=mat==4?.42+.5*fresnel:.055+.72*fresnel;
   light=light*(mat==4?.62:1.)+round*glaze+sunlight()*vis*((mat==4?.5:.62)*shine+(mat==4?.05:.045*inc)*pow(max(dot(sun,r),0.),14.));
  }else if(mat==4){
   vec3 sky=mix(vec3(.10,.11,.13)*skyLight(),air(r),smoothstep(-.11,.23,r.y));
   light+=sky*((mat==4?.32:.071)+.21*fresnel)+sunlight()*vis*(.36*shine+.035*rim);
  }else if(mat==1||mat==2||mat==5||mat==9){
   light+=albedo*(mat==2?.22+max(stopLight,0.)*2.6:mat==9?1.6:mat==1?.77:.41);
  }else if(mat==11||mat==12){
   float phase=mod(seconds*3.,2.);
   if((phase<1.)==(mat==11))light+=albedo*2.8;
  }
  if(mat==8&&damage>.05&&d<60.){
   // Laminated glass crazes before it falls out.
   vec2 g=vec2(panelCoord.x+panelCoord.z*.7,panelCoord.y)*12.;vec2 id=floor(g),f=g-id;float one=9.,two=9.;
   for(int j=-1;j<2;j++)for(int i=-1;i<2;i++){vec2 o=vec2(i,j);float h=noise((id+o)*7.31),k=noise((id+o)*3.77+19.);float l=length(o+vec2(h,k)-f);if(l<one){two=one;one=l;}else two=min(two,l);}
   float crack=(1.-smoothstep(.02,.07,two-one))*smoothstep(.05,.22,damage);
   light=mix(light,vec3(.62,.68,.70)*(indoors+.3*sunlight()*vis),crack*.8);alpha=max(alpha,crack*.75+.18*smoothstep(.1,.5,damage));
  }
  // Once it has burnt out there is no paint left: soot, and rust coming through.
  float soot=smoothstep(.95,1.,charring);
  light=mix(light,vec3(.036,.027,.021)*skyLight(),min(.86,damage*.10+charring*.42*(1.-soot)));
  if(soot>0.){vec2 q=vec2(panelCoord.x+panelCoord.z*.6,panelCoord.y);float n1=noise(q*3.1),n2=noise(q*17.);
   light=mix(light,mix(vec3(.018,.016,.015),vec3(.105,.052,.028),smoothstep(.52,.80,n1*.7+n2*.3))*(indoors+.42*sunlight()*vis*inc),soot*(.88+.10*n2));}
  if(damage>.08&&wheelZone<20&&(mat==0||mat==4)&&d<28.){
   // Abrasion follows each crumpled panel in its undeformed coordinates.
   // Long paint scrapes expose a thin pale metal edge above the gouge.
   vec2 sheet=vec2(panelCoord.x+panelCoord.z*.61,panelCoord.y+panelCoord.z*.032);
   float grain=noise(sheet*vec2(7.1,92.));
   float scrape=noise(sheet*vec2(2.58,19.))*.65+grain*.35;
   float flake=smoothstep(.72,.84,scrape+damage*.23);
   float bare=flake*smoothstep(.06,.45,damage)*(1.-smoothstep(18.,28.,d))*(1.-soot);
   vec3 scratch=mix(vec3(.065,.046,.031),vec3(.31,.325,.33),smoothstep(.37,.68,grain));
   light=mix(light,scratch*(indoors+.37*sunlight()*vis*inc),bare);
  }
  // Firelight falls on the exposed faces of the engine bay and glances
  // off adjacent chrome and glass. Keep deep shadow on the wheel wells.
  if(d<38.)for(int j=0;j<32;j+=2){
   vec4 source=lamps[j];
   if(source.w==0.)break;
   vec4 tint=lamps[j+1];
   if(tint.w>=0.)continue;
   vec3 ray=source.xyz-world;
   float d2=dot(ray,ray);
   if(d2>25.)continue;
   vec3 L=ray*inversesqrt(max(.01,d2));
   float bounce=.031+max(0.,dot(n,L));
   float gloss=pow(max(0.,dot(r,L)),24.);
   float energy=source.w*sq(1.-d2/25.)/(.59+d2);
   light+=tint.rgb*tint.rgb*energy*((albedo+.078)*bounce+gloss*(mat==4||mat==8?.85:.23));
  }
  if(burning>0.&&wheelZone==9){
   float vent=1.-smoothstep(.31,.7,abs(panelCoord.z));
   vent*=1.-smoothstep(.11,.47,abs(panelCoord.y+.12));
   light+=vec3(1.,.164,.012)*burning*vent*(.11+.05*sin(seconds*17.+world.x*4.));
  }
  outColour=vec4(haze(light,v,d),alpha);return;
 }
 if(coat==0||coat==4||coat==8||coat==12){
  float horizon=exp(-abs(r.y-.13)*12.);
  float refl=coat==4?.25:coat==8?.39:coat==12?.15:.047;
  light+=air(r)*(refl+.22*fresnel)*(.35+.65*smoothstep(-.05,.23,r.y));
  light+=sunlight()*vis*(.42*shine+.027*horizon);
 }
 if(coat==6&&d<21.&&abs(uv.y)<.31&&abs(uv.x)<.4)light*=.32+.68*smoothstep(.34,.46,fract(uv.x*16.));
 if(stopLight>=0.&&(coat==1||coat==2||coat==5||coat==9))
  light+=albedo*(coat==2?.24+stopLight*2.7:coat==1?1.1:coat==9?1.5:.4);
 light=mix(light,vec3(.036,.027,.021)*skyLight(),min(1.,damage*1.13));
 // Progressive charring with wear, then engine-fire glow concentrated at
 // the front bay (panelCoord.x is the longitudinal bay, 4 = nose).
 light=mix(light,vec3(.028,.024,.022)*skyLight(),min(1.,charring*.62+burning*.45));
 if(burning>0.){
  float bayMask=.30+.70*smoothstep(2.9,4.3,panelCoord.x);
  float flicker=.62+.38*sin(world.x*37.+world.y*53.+world.z*41.);
  light+=vec3(1.,.30,.045)*burning*bayMask*flicker*1.35;
 }
 outColour=vec4(haze(light,v,d),1.);
}
)COACH";
void begin(){submittedCars=0;Render::GPU::beamN=Render::GPU::blueN=0;for(auto& c:cars)for(auto& b:c.batch)b.n=0;for(auto& step:Street::distant)for(auto& m:step)m.batch.n=0;}
void pass(bool shadow){
 using namespace Render::GPU;
 if(!submittedCars)return;
 Street::flushCuts();Street::Crush::upload(modelCount);
 Disable(CULL);UseProgram(shadow?depth:shade);
 BindBuffer(ARRAY,instances);
 for(auto& c:cars){
  if(&c>=cars+9){
   auto& b=c.batch[0];if(!b.n)continue;
   BindVertexArray(c.vao);
   BufferData(ARRAY,sizeof(Instance)*b.n,b.v,STREAM);
   DrawElementsInstanced(TRIS,c.count[0],UINT32,nullptr,b.n);
   if(!shadow&&c.count[1]){
    Enable(BLEND);BlendFunc(0x0302,0x0303);DepthMask(0);
    DrawElementsInstanced(TRIS,c.count[1],UINT32,(const void*)(size_t(c.count[0])*4),b.n);
    DepthMask(1);Disable(BLEND);
   }
   continue;
  }
  int first=0;
  for(int j=0;j<3;j++){
   auto& batch=c.batch[j];
   if(batch.n){
    BindVertexArray(c.vao);
    BufferData(ARRAY,sizeof(Instance)*batch.n,batch.v,STREAM);
    DrawElementsInstanced(TRIS,c.count[j],UINT32,(const void*)(size_t(first)*4),batch.n);
   }
   first+=c.count[j];
  }
 }
 if(mapMode){Street::farPass(shadow);Street::loosePass();}
 BindVertexArray(boxVao);Enable(CULL);
}
void init(){
 using namespace Render::GPU;
 H file=openf("coach.bin");U magic;
 if(!valid(file)||!get(file,&magic,4)||magic!=0x43415234)fail("coach header");
 shade=program("coachwork",vs,fs,"",shadowing);depth=program("coach shadows",vs,brokenDepth,"#define SUN_PASS 1\n");
 if(!shade||!depth)fail("coach shaders");
 GenBuffers(1,&instances);
 for(int i=0;i<8;i++){
  U hdr[5];if(!get(file,hdr,20)||hdr[0]>=9||hdr[1]>100000||hdr[2]>300000||hdr[3]>hdr[2]||hdr[4]>hdr[3])fail("coach counts");
  auto& m=cars[hdr[0]];U n=hdr[1];if(m.vao)fail("coach id");
  U indices=0;for(int j=0;j<3;j++)indices+=m.count[j]=hdr[j+2];
  B* data=make<B>(56*n+4*indices);
  if(!get(file,data,56*n+4*indices))fail("coach mesh");
  for(U j=0;j<indices;j++)if(((U*)(data+56*n))[j]>=n)fail("coach index");
  bake06(hdr[0],data,n,m.count[0]);
  GenVertexArrays(1,&m.vao);BindVertexArray(m.vao);
  GenBuffers(1,&m.vertex);BindBuffer(ARRAY,m.vertex);BufferData(ARRAY,n*56,data,0x88e4);
  attribute(0,3,12,0);attribute(1,3,12,12*n);attribute(2,2,8,24*n);attribute(3,4,16,32*n);attribute(4,2,8,48*n);
  for(int a=0;a<5;a++)VertexAttribDivisor(a,0);
  BindBuffer(ARRAY,instances);for(int a=0;a<11;a++)attribute(5+a,4,sizeof(Instance),16*a);
  GenBuffers(1,&m.index);BindBuffer(ELEMENTS,m.index);BufferData(ELEMENTS,4*indices,data+n*56,0x88e4);
  dealloc(data);
 }
 closef(file);BindVertexArray(0);BindBuffer(ARRAY,0);Render::coachHook=pass;
 logline("COACH 8 reference models with instanced LODs");
}
}
