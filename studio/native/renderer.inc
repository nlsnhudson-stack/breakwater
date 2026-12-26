// Native London. A single immutable instance stream feeds both depth and
// material passes. No renderer state is needed for collision or persistence.
#pragma once
#define CASCADE06 1
#include "common.h"
#ifdef LONDON_PLUS
namespace Live::Swim {static void waterUniforms(V);static float depthForView(int,V);}
#endif
namespace Render {
int viewLeft;
float daylight=1.f;
float rain=0.f;
int weather;
void (*coachHook)(bool)=nullptr;
void (*aircraftHook)(bool)=nullptr;
void (*crewHook)(Camera,int,bool)=nullptr;
void (*damageHook)(Camera,int,int,int)=nullptr;
// Digest of the vehicles near a lamp, zero when there are none.
U (*vehicleMotion)(V,float)=nullptr;
namespace GPU {
#define LONDON_GL(X) \
 X(void,Enable,(U)) X(void,Disable,(U)) X(void,Viewport,(int,int,int,int)) \
 X(void,ClipControl,(U,U)) X(void,ClearDepth,(double)) X(void,Clear,(U)) \
 X(void,DepthFunc,(U)) X(void,DepthMask,(B)) X(void,BlendFunc,(U,U)) X(void,PolygonOffset,(float,float)) \
 X(void,GenSamplers,(int,U*)) X(void,BindSampler,(U,U)) X(void,SamplerParameteri,(U,U,int)) \
 X(void,GetBufferSubData,(U,ptrdiff_t,size_t,void*)) \
 X(void,GenVertexArrays,(int,U*)) X(void,BindVertexArray,(U)) X(void,GenBuffers,(int,U*)) \
 X(void,BindBuffer,(U,U)) X(void,BindBufferBase,(U,U,U)) X(void,BufferData,(U,size_t,const void*,U)) \
 X(void,BufferSubData,(U,ptrdiff_t,size_t,const void*)) \
 X(void,EnableVertexAttribArray,(U)) X(void,VertexAttribDivisor,(U,U)) \
 X(void,VertexAttribPointer,(U,int,U,B,int,const void*)) X(void,VertexAttribIPointer,(U,int,U,int,const void*)) \
 X(void,DrawArrays,(U,int,int)) X(void,DrawArraysInstanced,(U,int,int,int)) \
 X(void,DrawElementsInstanced,(U,int,U,const void*,int)) X(void,DrawElementsInstancedBaseInstance,(U,int,U,const void*,int,U)) \
 X(void,GenFramebuffers,(int,U*)) X(void,BindFramebuffer,(U,U)) X(U,CheckFramebufferStatus,(U)) \
 X(void,FramebufferTextureLayer,(U,U,U,int,int)) X(void,FramebufferTexture2D,(U,U,U,U,int)) X(void,DrawBuffer,(U)) X(void,DrawBuffers,(int,const U*)) X(void,ReadBuffer,(U)) \
 X(void,GenerateMipmap,(U)) X(void,GenTextures,(int,U*)) X(void,BindTexture,(U,U)) X(void,ActiveTexture,(U)) \
 X(void,TexParameteri,(U,U,int)) X(void,TexImage2D,(U,int,int,int,int,int,U,U,const void*)) \
 X(void,TexImage3D,(U,int,int,int,int,int,int,U,U,const void*)) X(void,TexSubImage3D,(U,int,int,int,int,int,int,int,U,U,const void*)) \
 X(U,CreateShader,(U)) X(void,ShaderSource,(U,int,const char*const*,const int*)) \
 X(void,CompileShader,(U)) X(void,GetShaderiv,(U,U,int*)) X(void,GetShaderInfoLog,(U,int,int*,char*)) \
 X(void,DeleteShader,(U)) X(U,CreateProgram,()) X(void,AttachShader,(U,U)) X(void,LinkProgram,(U)) \
 X(void,GetProgramiv,(U,U,int*)) X(void,GetProgramInfoLog,(U,int,int*,char*)) \
 X(void,UseProgram,(U)) X(void,DispatchCompute,(U,U,U)) X(void,MemoryBarrier,(U)) \
 X(void,MultiDrawElementsIndirect,(U,U,const void*,int,int)) X(int,GetUniformLocation,(U,const char*)) \
 X(void,Uniform3f,(int,float,float,float)) X(void,Uniform1f,(int,float)) X(void,Uniform1ui,(int,U))
#define LONDON_DECLARE(ret,name,params) static ret (*name)params;
LONDON_GL(LONDON_DECLARE)
#undef LONDON_DECLARE
static bool load(){
#define LONDON_LOAD(ret,name,params) name=reinterpret_cast<decltype(name)>(glproc("gl" #name)); if(!name){logline("Missing OpenGL call gl" #name);return false;}
 LONDON_GL(LONDON_LOAD)
#undef LONDON_LOAD
 return true;
}
#undef LONDON_GL
constexpr U ARRAY=0x8892,ELEMENTS=0x8893,STREAM=0x88e0,UBO=0x8a11,TEX=0x0de1,T0=0x84c0,
 FB=0x8d40,COLOR=0x8ce0,DEPTH=0x8d00,TRIS=4,FLOAT32=0x1406,UINT32=0x1405,
 DEPTH_TEST=0x0b71,CULL=0x0b44,BLEND=0x0be2,OFFSET=0x8037,LESS=0x0201,GREATER=0x0204,GEQUAL=0x0206;
static int SHADOW=3072,WIDE_SHADOW=2560;
static U wideShadowTex,wideFbo,occupancyTex; static V occupancyOrigin{1e9f,0,0}; static float occupancyClock=-99;
static bool dustLookup=true;
static U lattice,rawSun,rainProgram,exposureTex,shelterTex,decorTex,landTex,shadowFbo,frameFbo,shadowTex,colourTex,zTex,boxVao,boxStream,indices,params,effectVao,effectStream,emptyVao;
static U glassVao,glassStream,roofVao,roofStream,glassProgram;
static U solidProgram,depthProgram,eyeProgram,waterProgram,skyProgram,effectProgram,finishProgram,cullProgram;
// The opaque sea otherwise draws through the bilges and hides the actual
// rising water. Inverse box axes describe only nearby flooded interiors.
struct Bilge { V axes[4];float d2,level,radius;V shape; };
// A dry mask covers an entire storey. Wet rooms have individual
// surfaces, with no per-room loop in the outside sea fragment shader.
constexpr int bilgeSlots=30;
static Bilge cabinPool[192];
static int pools;
static Bilge bilge[bilgeSlots];
static int bilges;
struct Inflow {V lip,velocity;float duration,width,top,base,mouth;};
static Inflow inflows[64];
static int streams;
static void stream(V lip,V velocity,float duration,float width,float top,float base,float mouth){
 if(streams<64)inflows[streams++]={lip,velocity,duration,width,top,base,mouth};
}
static void hullWater(V centre,V along,V up,V across,float d2,float level,float radius,V shape,bool cabin=false){
 if(cabin){
  if(pools<192)cabinPool[pools++]={{centre,along,up,across},d2,level,radius,shape};
  return;
 }
 int j=bilges;
 if(j==bilgeSlots){
  j=0;for(int i=1;i<bilgeSlots;i++)if(bilge[i].d2>bilge[j].d2)j=i;
  if(d2>=bilge[j].d2)return;
 }else ++bilges;
 bilge[j]={{centre,along,up,across},d2,level,radius,shape};
}
static void hullOutlines();
static int cullEye,cullDir,cullRight,cullUp,cullTx,cullTy,cullReach,cullTotal,cullStreet;
static int currentW,currentH;
static U plantVao[6],plantStream[6],plantPrograms[4];
struct Scaled {V xyz;float w;};
constexpr int LAMPS=16,FLASH=4;
static int nearPanes,nearLamps,roofCount;
struct Frame {
 V eye;float clock;
 V forward;float near;
 V right;float tanX;
 V up;float tanY;
 V light;float radius;
 V sunX;float centreX;
 V sunY;float centreY;
 float centreZ,invRange,pixX,pixY;
 Scaled lamps[LAMPS*2];Scaled skyState,weatherState,windState;
 Scaled wideGrid,wideData,flashes[FLASH],shopWindows[4],lampShape[LAMPS];
 Scaled streetCar[16],fixtureGrid;
 Scaled lampTile[LAMPS],lampView;
 // Light level, one texel of each sun shadow map, and how much to sharpen a
 // picture drawn smaller than the window. Then shadow level and detail reach.
 Scaled quality,quality2;
 Scaled shake; // see settle.inc
 // xyz position and w irradiance, sorted by camera-relative radiance.
};
static void carLighting(Frame&);
static_assert(sizeof(Frame)==1696&&sizeof(Draw)==40);
struct Burst {V p;float strength;U rgb,mat;float birth,salt;V velocity;};
static_assert(sizeof(Burst)==44);
constexpr int CAP=32768; // dust-masking: 4x burst history
static Burst history[CAP],seen[CAP];
static int visibleBursts,activeFlakes;
static int used;
static U seed;
static float previous;

constexpr char sharedCode[]=R"LONDON(
layout(std140,binding=0) uniform Lens {
 vec3 eye; float seconds;
 vec3 aim; float nearZ;
 vec3 camX; float tanX;
 vec3 camY; float tanY;
 vec3 sun; float halfWidth;
 vec3 sunX; float sx;
 vec3 sunY; float sy;
 float sz; float invDepth;
 vec2 pixel;
 vec4 lamps[32];
 vec4 skyState,weatherState,windState;
 vec4 wideGrid,wideData,flashes[4],shopWindows[4],lampShape[16];
 vec4 streetCar[16],fixtureGrid;
 vec4 lampTile[16],lampView;
 vec4 quality,quality2;
 vec4 shake;
};
vec3 sunlight(){
 return windState.z*mix(vec3(.122,.165,.325),mix(vec3(4.28,1.84,.77),vec3(4.08,3.62,3.11),skyState.y),skyState.z);
}
vec3 skyLight(){
 return windState.w*mix(vec3(.142,.190,.305),mix(vec3(.67,.515,.561),vec3(.914,.96,1.),skyState.y),skyState.z);
}
vec4 camera(vec3 p){
 vec3 d=p-eye;
 float w=dot(d,aim);
 return vec4(dot(d,camX)/tanX+shake.x*w,dot(d,camY)/tanY+shake.y*w,nearZ,w);
}
vec3 fringe(vec3 p){
 return vec3((dot(sunX,p)-wideGrid.x)/wideGrid.w,(dot(sunY,p)-wideGrid.y)/wideGrid.w,
             .5-(dot(sun,p)-wideGrid.z)*wideData.x);
}
vec3 lightSpace(vec3 p){
 if(wideData.y>.5)return fringe(p);
 return vec3((dot(sunX,p)-sx)/halfWidth,(dot(sunY,p)-sy)/halfWidth,
             .5-(dot(sun,p)-sz)*invDepth);
}
// The sun, or in lamp passes one fitting seen straight down.
vec4 casterSpace(vec3 p){
 if(wideData.y>1.5){
  vec3 d=p-lampView.xyz;float w=-d.y;
  return vec4(d.x/2.6,-d.z/2.6,15./(15.-lampView.w)*(w-lampView.w),w);
 }
 return vec4(lightSpace(p),1.);
}
vec3 rgb(uint ink){
 return vec3((uvec3(ink)>>uvec3(16,8,0))&255u)*(1./255.);
}
float hash(vec2 p){
 vec3 q=fract(p.xyx*vec3(.1031,.11369,.13787));
 q+=dot(q,q.yzx+19.19);return fract((q.x+q.y)*q.z);
}
#ifdef ROOF_AT
// The same field of chance numbers, kept as a picture: one look instead of
// working out four corners each time.
layout(binding=14) uniform sampler2D grainMap;
#endif
float noise(vec2 p){
 vec2 i=floor(p),f=fract(p);f=f*f*(3.-2.*f);
#ifdef ROOF_AT
 return textureLod(grainMap,(i+f+.5)*(1./512.),0.).r;
#endif
 return mix(mix(hash(i),hash(i+vec2(1,0)),f.x),mix(hash(i+vec2(0,1)),hash(i+vec2(1)),f.x),f.y);
}
float sq(float a){return a*a;}
float fifth(float a){return sq(sq(a))*a;}
vec3 linearPaint(vec3 c){return c*(c*(c*.3053+.68217)+.01253);}
vec3 air(vec3 ray){
 float cosL=max(0.,dot(ray,sun));
 vec3 horizon=mix(vec3(.427,.541,.629),vec3(.812,.695,.589),cosL*cosL);
 horizon=mix(vec3(.024,.043,.084),mix(mix(vec3(.535,.262,.207),vec3(1.43,.54,.18),cosL*cosL),horizon,skyState.y),skyState.z);
 vec3 zenith=mix(vec3(.003,.009,.023),mix(vec3(.047,.081,.183),vec3(.038,.135,.308),skyState.y),skyState.z);
 if(wideData.w>.5){
  float blueHour=(1.-skyState.y)*skyState.z;
  horizon=mix(horizon,mix(vec3(.28,.23,.29),vec3(1.16,.38,.115),cosL*cosL),blueHour);
  zenith=mix(zenith,vec3(.022,.052,.146),blueHour);
 }
#ifdef ROOF_AT
 horizon*=mix(vec3(1.),vec3(.60,.80,1.02),skyState.y*skyState.z);
#endif
 vec3 c=mix(horizon,zenith,1.-exp(-max(0.,ray.y)*4.1));
 return mix(c,skyLight()*vec3(.32,.399,.475),weatherState.y*.57);
}
vec3 haze(vec3 c,vec3 toEye,float d){
 // Rayleigh-weighted transmission. Retain the actual London skyline in
 // clear air while keeping the original weather-dependent aerosol density.
 float optical=(.000245+.000265*smoothstep(450.,3900.,d))*weatherState.w*d;
 // Height fog + rain volumetrics: denser low, sun-side glow.
 float heightFog=exp(-max(0.,eye.y)*.045)*weatherState.x*.0009*d;
 optical+=heightFog;
 if(wideData.w>.5)optical+=smoothstep(5.,85.,d)*min(7.,d*(eye.z>HAVEN_Z?mix(.00056,.00014,smoothstep(24.,135.,eye.y)):STREET_AIR));
#ifdef ROOF_AT
 // Clear days are clear: you can see across the county.
 optical*=mix(1.,.40,skyState.y*(1.-.8*weatherState.y));
#endif
 float dusk=1.-skyState.y;
 vec3 trans=exp(-optical*mix(vec3(1.06,1.,.91),vec3(.84,1.,1.19),dusk));
 return mix(air(-toEye),c,trans);
}
)LONDON";

// Three potentially visible sides per box. Inverse shear is applied to
// the eye vector before choosing faces. Tangents use the forward matrix.
constexpr char boxesVS[]=R"LONDON(
layout(location=0) in vec3 position;
layout(location=1) in vec3 extent;
layout(location=2) in uvec2 ink;
layout(location=3) in vec2 angles;
#if !defined(SUN_PASS)&&!defined(EYE_PASS)
out vec3 world;
out vec2 plane;
flat out vec4 sizing;
flat out vec3 normalV;
flat out vec4 along;
flat out vec3 colour;
flat out vec3 anchor;
flat out uint code;
#endif
void main(){
 // Marine stations use the same second-face pass as pitched roofs.
 // Their narrowing is along local X, before the full heel and trim.
 bool station=(ink.x&0x88000000u)==0x88000000u&&(ink.y&49152u)==49152u;
 bool roof=!station&&(ink.y&49152u)==49152u;
 #ifndef GLASS_PASS
 if((ink.y&255u)==5u&&!roof
 #ifndef SUN_PASS
 &&dot(eye-position,eye-position)<18496.
 #endif
 ){gl_Position=vec4(2.,2.,2.,1.);return;}
 #endif
 mat3 rotation=mat3(1.);
 if(any(notEqual(angles,vec2(0.)))){
  vec2 c=cos(angles),s=sin(angles);
  rotation=mat3(vec3(c.x*c.y,s.y,-s.x*c.y),vec3(-c.x*s.y,c.y,s.x*s.y),vec3(s.x,0.,c.x));
 }
 bool tumble=(ink.x&0x08000000u)!=0u;
 if(tumble){
  float p=float(int(ink.y)>>16)/8192.,c=cos(p),s=sin(p);
  rotation*=mat3(1.,0.,0.,0.,c,s,0.,-s,c);
 }
#ifdef ROOF_AT
 // Beyond the reach of separate leaves, every clump of a crown sits its own
 // way round, so a far tree reads as foliage and not as a stack of cubes.
 if((ink.y&255u)==8u&&!roof&&!tumble){
  float small=min(extent.x,min(extent.y,extent.z)),big=max(extent.x,max(extent.y,extent.z)),turn=smoothstep(55.,112.,distance(eye,position));
  if(turn>0.&&small>.22&&big<small*3.4){
   vec3 h=fract(position*vec3(.7547,.5698,.4331)+position.zxy*.317);float a=(h.x-.5)*2.6*turn,b=(h.y-.5)*1.5*turn,ca=cos(a),sa=sin(a),cb=cos(b),sb=sin(b);
   rotation*=mat3(ca,0.,-sa,0.,1.,0.,sa,0.,ca)*mat3(1.,0.,0.,0.,cb,sb,0.,-sb,cb);
  }
 }
#endif
 float skew=roof||tumble?0.:float(int(ink.y)>>16)*(1./4096.);
 float xz=skew>=2.?skew-4.:0.,zx=skew<2.?skew:0.;
 #ifdef SUN_PASS
 vec3 sight=wideData.y>1.5?lampView.xyz-position:sun;
 #else
 vec3 sight=eye-position;
 #endif
 vec3 v=sight*rotation;
 v.xz-=vec2(xz,zx)*v.zx;
 int axis=(gl_VertexID%12)/4;
 int i=axis==2?0:axis+1;
 int j=axis==0?2:axis-1;
 float signV=v[axis]>=0.?1.:-1.;
 if(gl_VertexID>=12)signV=-signV;
 vec3 q;
 vec3 half3=extent;
 #if defined(ROOF_AT)&&!defined(SUN_PASS)
 // A wire a long way off is thinner than a pixel and would break into dashes.
 // It is drawn as thick as most of one instead.
 if((ink.y&255u)==4u&&!roof&&!station){
  float most=max(extent.x,max(extent.y,extent.z)),middle=extent.x+extent.y+extent.z-most-min(extent.x,min(extent.y,extent.z));
  if(middle<.075&&most>.24)half3=max(extent,vec3(min(.3,distance(eye,position)*tanY*.00058)));
 }
 #endif
 q[axis]=signV*half3[axis];
 q[i]=(float(gl_VertexID&1)*2.-1.)*half3[i];
 q[j]=(float((gl_VertexID>>1)&1)*2.-1.)*half3[j]*signV;
 // Original roofline ratios affect both the silhouette and its sun caster.
 vec2 slope=vec2(0.);
 if(station){
  float endSign=(ink.x&0x10000000u)!=0u?-1.:1.;
  float taper=float(((ink.y>>8)&63u)*4u+((ink.x>>24)&3u))/255.;
  if(q.x*endSign>0.)q.z*=1.-taper;
  slope.y=endSign*taper*extent.z/max(.0001,2.*extent.x);
 }
 if(roof){
  vec2 top=vec2((ink.y>>16)&255u,ink.y>>24)/255.;
  // A retained edge can slope on one side only. The other side is
  // the new, vertical cut. Apply exactly the same transform to shadows.
  vec2 shift=vec2(0.);
  if((ink.x&0x80000000u)!=0u){
   uint pair=1u+((ink.x>>28)&7u);
   uvec2 axisSide=uvec2(pair%3u,pair/3u);
   shift=vec2(axisSide.x==1u?1.:axisSide.x==2u?-1.:0.,
              axisSide.y==1u?1.:axisSide.y==2u?-1.:0.);
  }
  if(q.y>0.)q.xz=q.xz*top+shift*extent.xz*(1.-top);
  slope=extent.xz*(1.-top)*(1.-signV*shift)/max(.0001,2.*extent.y);
 }
 // Shape only the free fragments. Keep the wall aperture exact.
 if((ink.x&0x04000000u)!=0u){
  vec3 corner=sign(q);
  uint m=ink.y&255u;
  // Rotate the fracture with its own body. Never seed it from world
  // position or time. Every retained vertex stays inside its collision box.
  float u=hash(extent.xy*83.+extent.z*13.+rgb(ink.x).rg*7.);
  vec3 edge=corner.yzx*corner.zxy;
  vec3 chip=.815+.18*edge;
  if(m==5u)chip=vec3(.68+.31*edge.x,.765+.23*edge.y,.81+.16*edge.z);
  else if(m==6u)chip=vec3(.91+.087*edge.x,.76+.23*edge.y,.73+.24*edge.z);
  else if(m==4u)chip=.955+.042*edge;
  else if(m==3u)chip=.91+.083*edge;
  else chip+=.083*(u-.5)*corner.zxy+.055*corner;
  chip=clamp(chip,.31,1.);
 #ifdef ROOF_AT
  // A hand's breadth goes from a corner, however large the slab.
  chip=max(chip,1.-vec3(.055+.05*u)/max(extent,vec3(.001)));
 #endif
  q*=chip;
 }
 vec3 local=q;
 local.xz+=vec2(xz,zx)*q.zx;
 vec3 p=position+rotation*local;
 #ifdef SUN_PASS
 gl_Position=casterSpace(p);
 #elif defined(EYE_PASS)
 gl_Position=camera(p);
 #else
 gl_Position=camera(p);
 world=p;
 plane=vec2(q[i],q[j]);
 sizing=vec4(extent[i],extent[j],extent[axis],float(axis));
 vec3 n=vec3(0.),t=vec3(0.);
 n[axis]=signV;t[i]=1.;
 if(station&&axis==2){n.x=slope.y;t.z=-signV*slope.y;}
 if(roof&&axis!=1){
  n.y=axis==0?slope.x:slope.y;
  if(axis==0)t.x=-signV*slope.x;
 }
 n.xz-=vec2(zx,xz)*n.zx;
 t.xz+=vec2(xz,zx)*t.zx;
 normalV=rotation*normalize(n);
 along=vec4(rotation*normalize(t),signV);
 anchor=position;
 colour=rgb(ink.x);
 code=station?(ink.y&255u)|0x80000000u:(ink.y&65535u)|(ink.x&((ink.x&0x80000000u)!=0u&&(roof||((ink.y&255u)!=3u&&(ink.y&255u)!=5u))?0x03000000u:0x73000000u));
 #endif
}
)LONDON";
constexpr char sunFS[]=R"LONDON(
void main(){}
)LONDON";
constexpr char shadowing[]=R"LONDON(
#ifndef ROOFS_KNOWN
#define ROOFS_KNOWN
layout(binding=5) uniform sampler2D shelterMap;
#endif
layout(binding=0) uniform sampler2DShadow occlusion;
layout(binding=7) uniform sampler2DShadow wider;
float pcf(sampler2DShadow shadowMap,vec3 q,float texel,float halfExtent,float invZ,float nl){
 q.xy=q.xy*.5+.5;
 q.z-=texel*halfExtent*invZ*(.21+.72*(1.-nl));
 // Four PCF footprints offset by fractional texels. The pattern is fixed
 // in light coordinates to avoid rotating noise on thin glazing bars.
 vec2 a=texel*vec2(.71,.22),b=vec2(-a.y,a.x);
 return .25*(texture(shadowMap,q+vec3(a,0))+texture(shadowMap,q-vec3(a,0))+
             texture(shadowMap,q+vec3(b,0))+texture(shadowMap,q-vec3(b,0)));
}
layout(binding=11) uniform sampler2DArrayShadow lampDepth;
layout(binding=12) uniform sampler2DArray lampRaw;
// x is the light which arrives, y how far this point lies inside the lens.
// Every tap follows the receiving plane, so walls never shade themselves.
vec2 lampShadow(int j,vec3 p,vec3 plane){
 vec4 tile=lampTile[j];
 if(tile.z<.5)return vec2(1.,0.);
 vec3 source=lamps[2*j].xyz;
 float w=source.y-p.y;
 if(w<tile.y+.04)return vec2(1.,0.);
 float texel=w*(5.2/1024.);
 vec3 d=p+plane*(.007+1.35*texel)-source;w=max(.05,-d.y);
 vec2 at=vec2(d.x,-d.z)/(w*2.6);
 float cover=1.-smoothstep(.87,.97,max(abs(at.x),abs(at.y)));
 cover*=smoothstep(tile.y+.04,tile.y+.3,w);
 if(cover<=0.)return vec2(1.,0.);
 float top=dot(plane,d);
 float size=clamp(.42*lampShape[j].w,.055,.24);
 float toDepth=15./(15.-tile.y),grain=.010+.6*texel;
 float near=0.,hits=0.,search=min(.34,size*(w-tile.y)/w*1.4)/(w*2.6);
 for(int i=0;i<6;i++){
  float a=2.39996*float(i)+.6,r=sqrt((float(i)+.5)/6.);
  vec2 q=at+search*r*vec2(cos(a),sin(a));
  float face=dot(plane,vec3(q.x*2.6,-1.,-q.y*2.6));
  float ref=abs(face)>.02?clamp(top/face,.72*w,1.38*w):w;
  float z=texture(lampRaw,vec3(q*.5+.5,tile.x)).r;
  float block=15.*tile.y/max(.0001,15.-z*(15.-tile.y));
  if(block<ref-grain-.012){near+=block;hits+=1.;}
 }
 if(hits<.5)return vec2(1.,cover);
 near/=hits;
 float soft=clamp(size*(w-near)/near,1.1*texel,.42)/(w*2.6);
 float seen=0.;
 for(int i=0;i<12;i++){
  float a=2.39996*float(i)+.2,r=sqrt((float(i)+.5)/12.);
  vec2 q=at+soft*r*vec2(cos(a),sin(a));
  float face=dot(plane,vec3(q.x*2.6,-1.,-q.y*2.6));
  float ref=(abs(face)>.02?clamp(top/face,.72*w,1.38*w):w)-grain;
  seen+=texture(lampDepth,vec4(q*.5+.5,tile.x,toDepth*(ref-tile.y)/ref));
 }
 return vec2(seen/12.,cover);
}
// Blocker search in linear sun-space metres followed by a variable
// penumbra. A raw depth sampler shares the cascade with comparison PCF.
layout(binding=9) uniform sampler2D closeDepth;
float sunDisc(vec3 q,float texel,float nl){
 q.xy=q.xy*.5+.5;
 float unit=2.*halfWidth*texel*invDepth;
 q.z-=unit*(.14+.54*(1.-nl));
 const mat2 spin=mat2(-.73737,.67549,-.67549,-.73737);
 vec2 d=vec2(.895,.446);
 float separation=0.,number=0.;
 int search=quality2.x<1.5?5:9,taps=quality2.x<1.5?7:quality2.x<2.5?15:22;
 for(int i=0;i<search;i++){
  float r=1.+float(i)*(3.68/float(search-1));
  float gap=q.z-textureLod(closeDepth,q.xy+texel*r*d,0.).x;
  float obstacle=step(unit*(.4+(1.-nl)*r*1.8),gap);
  number+=obstacle;separation+=gap*obstacle;
  d=spin*d;
 }
 // Nothing near by stands in the way, or everything does.
 if(number<.5)return 1.;
 if(number>float(search)-.5&&separation>unit*float(search)*3.)return 0.;
 float radius=clamp(.84+.012*separation/(unit*max(number,1.)),.84,5.65);
 float sum=0.;
 for(int i=0;i<taps;i++){
  float r=sqrt((float(i)+.35)/float(taps))*radius;
  sum+=texture(occlusion,q+vec3(texel*d*r,-unit*.57*(1.-nl)*max(0.,r-1.)));
  d=spin*d;
 }
 return sum/float(taps);
}
// The London cascades encode orthographic depth in [0,1]. Reproject the
// receiver onto each filter tap in the sun's basis. A single depth at the
// centre darkens sloping walls as soon as a soft kernel crosses the plane.
float cityFilter(sampler2DShadow depthMap,vec3 q,vec2 plane,float texel,float unit,float r){
 vec2 a=vec2(.87,.34)*r,b=vec2(-a.y,a.x);
 vec3 da=vec3(a*texel,dot(plane,a)*unit);
 vec3 db=vec3(b*texel,dot(plane,b)*unit);
 return .25*(textureLod(depthMap,q+da,0.)+textureLod(depthMap,q-da,0.)+
             textureLod(depthMap,q+db,0.)+textureLod(depthMap,q-db,0.));
}
// Return weighted visibility, kernel mass, blocker distance and blocker
// coverage. A gather covers a 2 by 2 quadrant in (01,11,10,00) order.
// Reusing its depths for contact filtering saves a second set of reads.
vec4 cityQuadrant(vec4 gaps,vec2 d){
 vec4 dx=abs(vec4(0.,1.,1.,0.)+d.x),dy=abs(vec4(1.,1.,0.,0.)+d.y);
 vec4 kernel=max(1.38-dx,0.)*max(1.38-dy,0.);
 vec4 hit=smoothstep(vec4(.025),vec4(.21),gaps);
 vec4 w=(2.-dx)*(2.-dy)*hit;
 return vec4(dot(kernel,1.-hit),dot(kernel,vec4(1.)),dot(w,clamp(gaps,0.,460.)),dot(w,vec4(1.)));
}
float cityPenumbra(vec3 q,vec2 plane,float texel,float unit){
 // Adjacent gathers span four texels. Tent weights go to zero on the
 // boundary so a blocker can soften both sides of its moving shadow.
 vec2 f=fract(q.xy/texel-.5);
 vec4 offset=vec4(plane.y,plane.x+plane.y,plane.x,0.)-dot(f,plane);
 vec4 sw=(q.z-textureGatherOffset(closeDepth,q.xy,ivec2(-1,-1),0))/unit+offset;
 vec4 se=(q.z-textureGatherOffset(closeDepth,q.xy,ivec2( 1,-1),0))/unit+offset;
 vec4 nw=(q.z-textureGatherOffset(closeDepth,q.xy,ivec2(-1, 1),0))/unit+offset;
 vec4 ne=(q.z-textureGatherOffset(closeDepth,q.xy,ivec2( 1, 1),0))/unit+offset;
 vec4 stats=cityQuadrant(sw-plane.x-plane.y,vec2(-1.,-1.)-f)
           +cityQuadrant(se+plane.x-plane.y,vec2( 1.,-1.)-f)
           +cityQuadrant(nw-plane.x+plane.y,vec2(-1., 1.)-f)
           +cityQuadrant(ne+plane.x+plane.y,vec2( 1., 1.)-f);
 float core=stats.x/stats.y;
 float span=stats.z/max(4.,stats.w);
 float radius=min(3.28,.60+span*(.0078+.0036*weatherState.y));
 // Omit the outer ring on contact and in fully lit regions. Keep the
 // orientation fixed in light space, without temporal or screen noise.
 if(radius<.69)return core;
 vec2 a=vec2(.41,.72)*radius,b=vec2(-a.y,a.x);
 vec3 da=vec3(a*texel,dot(plane,a)*unit);
 vec3 db=vec3(b*texel,dot(plane,b)*unit);
 float ring=.25*(textureLod(occlusion,q+da,0.)+textureLod(occlusion,q-da,0.)+
                 textureLod(occlusion,q+db,0.)+textureLod(occlusion,q-db,0.));
 return mix(core,ring,.54*smoothstep(.69,1.73,radius));
}
float citySun(vec3 p,vec3 n,float nearTexel,float farTexel){
 // Geometric normal only. Shading normals contain brick relief, ripples
 // and grain and must not change the depth bias at each pixel.
 float nl=clamp(dot(n,sun),0.,1.);
 vec2 slope=vec2(dot(n,sunX),dot(n,sunY))/max(.135,nl);
 float tilt=1.-nl;
 float normalBias=.064+.32*tilt;
 float depthBias=.045+.13*tilt;
 float metre=2.*nearTexel*halfWidth;
 vec3 q=lightSpace(p+n*(metre*normalBias));
 // End both XY and depth coverage gradually. A high viewpoint can see
 // surfaces along the sun axis beyond the depth bounds of the near map.
 float rim=max(max(abs(q.x),abs(q.y)),abs(2.*q.z-1.));
 float blend=smoothstep(.72,.974,rim);
 float local=1.;
 if(rim<.974){
  q.xy=q.xy*.5+.5;
  q.z-=metre*invDepth*depthBias;
  local=cityPenumbra(q,slope,nearTexel,metre*invDepth);
  if(rim<=.72)return local;
 }
 metre=2.*farTexel*wideGrid.w;
 vec3 f=fringe(p+n*(metre*normalBias));
 float edge=max(max(abs(f.x),abs(f.y)),abs(2.*f.z-1.));
 float distant=1.;
 if(edge<.994){
  f.xy=f.xy*.5+.5;
  f.z-=metre*wideData.x*depthBias;
  // Narrow at the handoff, wider in the distance as casters become
  // subpixel. Keep the broad map until the last part of its valid extent.
  float r=.55+.49*smoothstep(.09,.76,edge);
  distant=cityFilter(wider,f,slope,farTexel,metre*wideData.x,r);
  distant=mix(distant,1.,smoothstep(.844,.994,edge));
 }
 return mix(local,distant,blend);
}
#ifdef ROOF_AT
// The same drifting clouds as in the sky, followed down the sunbeam.
float cloudShade(vec3 p){
 vec2 q=p.xz+sun.xz/max(.28,sun.y)*(1600.-p.y)+seconds*vec2(-8.1,2.8);
 float d=noise(q*.00042+3.)*.60+noise(q*.00103+17.)*.40+.06*noise(q*.0037)-CLOUD_NEED+.27*weatherState.y+.20*weatherState.z-.05;
 return 1.-.66*skyState.z*smoothstep(-.03,.05,d);
}
#else
float cloudShade(vec3 p){return 1.;}
#endif
float shadowAt(vec3 p,vec3 n,float incidence);
float lightAt(vec3 p,vec3 n,float incidence){
 float lit=shadowAt(p,n,incidence);
 return lit>.002?lit*cloudShade(p):lit;
}
#ifdef ROOF_AT
float roofShadow(vec3 p){
 float flat_=max(.08,length(sun.xz)),rise=sun.y/flat_,open=1.,far=length(p-eye),go=3.+far*.002;vec2 way=sun.xz/flat_;
 if(p.y>150.)return 1.;
 for(int i=0;i<14&&open>.01;i++){
  float top=textureLod(shelterMap,(p.xz+way*go-ROOF_AT.xy)*ROOF_AT.z,clamp(log2(far*.0011)+.05*float(i),0.,3.)).r*655.35-64.;
  open=min(open,clamp(.5+(p.y+rise*go-top)/(1.2+.045*go+.0016*far),0.,1.));go*=1.27;go+=1.2;
 }
 return open*open*(3.-2.*open);
}
#endif
float shadowAt(vec3 p,vec3 n,float incidence){
 if(quality2.x>3.5)return 1.; // sun shadows are off
 float nearTexel=quality.y,farTexel=quality.z;
 if(wideData.w<.5)return citySun(p,n,nearTexel,farTexel);
 float nl=clamp(incidence,0.,1.);
 vec3 q=lightSpace(p+n*(nearTexel*halfWidth*.86));
 float rim=max(abs(q.x),abs(q.y));
 float close=1.;
 if(q.z<0.||q.z>1.)rim=1.;
 if(rim<.98){
  close=wideData.w>.5&&quality2.x>.5?sunDisc(q,nearTexel,nl):pcf(occlusion,q,nearTexel,halfWidth,invDepth,nl);
  if(rim<.74)return close;
 }
 vec3 f=fringe(p+n*(farTexel*wideGrid.w*.71));
 float edge=max(abs(f.x),abs(f.y));
 float dist=1.;
#ifdef ROOF_AT
 // Beyond the shadow maps the roofs themselves are followed towards the sun.
 if(edge>.78||f.z<=0.||f.z>=1.)dist=roofShadow(p+n*1.5);
 if(edge<.993&&f.z>0.&&f.z<1.)dist=mix(pcf(wider,f,farTexel,wideGrid.w,wideData.x,nl),dist,smoothstep(.78,.993,edge));
#else
 if(edge<.993&&f.z>0.&&f.z<1.){
  dist=pcf(wider,f,farTexel,wideGrid.w,wideData.x,nl);
  dist=mix(dist,1.,smoothstep(.78,.993,edge));
 }
#endif
 return mix(close,dist,smoothstep(.74,.98,rim));
}
)LONDON";
constexpr char boxesFS[]=R"LONDON(
layout(binding=3) uniform sampler2D landMask;
layout(binding=4) uniform sampler2D roadExposure;
#ifndef ROOFS_KNOWN
#define ROOFS_KNOWN
layout(binding=5) uniform sampler2D shelterMap;
#endif
layout(binding=6) uniform sampler2D decor;
layout(binding=8) uniform sampler3D occupancy;
// Walk each hemisphere ray from voxel boundary to voxel boundary. Stop at
// its first opaque obstacle and attenuate partially covered thin features.
const vec3 cells=vec3(160.,112.,160.);
vec3 volumePos(vec3 p){return (p-floor(eye*.25+.5)*4.)*4.+cells*.5;}
float gridRay(vec3 o,vec3 d){
 vec3 inv=1./max(abs(d),vec3(.00001));
 ivec3 cell=ivec3(floor(o)),stepCell=ivec3(sign(d));
 vec3 hit=mix(fract(o),1.-fract(o),greaterThan(d,vec3(0.)))*inv;
 float transmission=1.,loss=0.;
 for(int i=0;i<13;++i){
  float t=min(hit.x,min(hit.y,hit.z));
  if(t>9.)break;
  vec3 axis=vec3(lessThanEqual(hit,vec3(t)));
  cell+=ivec3(axis)*stepCell;
  hit+=inv*axis;
  float density=texelFetch(occupancy,cell,0).r;
  loss+=transmission*density*(1.-t*.1);
  transmission*=1.-density;
  if(transmission<.035)break;
 }
 return loss;
}
float streetAO(vec3 p,vec3 n,vec3 t){
 vec3 o=volumePos(p)+n*1.04;
 // Even so a slope is a little uneven in cells, so look from just above it.
 o.y+=.7*smoothstep(.0004,.02,1.-n.y)*step(.6,n.y);
 vec3 edge=min(o,cells-o);
 float fade=smoothstep(10.,19.,min(edge.x,min(edge.y,edge.z)));
 if(fade<=0.)return 1.;
 vec3 b=cross(n,t);
 float loss=gridRay(o,n);
 int rays=quality.x<.5?3:6;
 for(int i=0;i<rays;++i){
  float angle=6.283186/float(rays)*float(i)+.28;
  vec3 ray=normalize(n*(i%2==0?.48:.92)+t*cos(angle)+b*sin(angle));
  loss+=gridRay(o,ray);
 }
 // Longer, broad sky samples pick up shade under projecting bays, canopies
 // and inside rooms. Use the coverage chain so a cut admits light at once.
 if(rays==3)loss*=1.75;
 vec3 up=normalize(vec3(.01,1.,.015)+n*.54);
 float roof=0.;
 for(int i=0;i<5;i++){
  float t=2.5+float(i)*(2.1+.49*float(i));
  vec3 q=(o+up*t)/cells;
  if(any(lessThan(q,vec3(.01)))||any(greaterThan(q,vec3(.99))))break;
  roof=max(roof,textureLod(occupancy,q,.65+.45*float(i)).r);
 }
 return mix(1.,(1.-min(.79,loss*.153))*(1.-.39*min(1.,roof*2.4)),fade);
}
// An emitter subtends a narrowing cone towards the receiver. Integrate
// optical depth over its projected footprint using the coverage mip chain.
float areaVisibility(vec3 p,vec3 n,vec3 centre,float radius){
 vec3 a=volumePos(p+n*.265),delta=volumePos(centre)-a;
 float span=length(delta);
 float begin=smoothstep(2.6,6.4,span);
 if(begin<=0.)return 1.;
 float optical=0.,density=min(1.65,span*.125);
 for(int k=0;k<13;k++){
  float t=(float(k)+.6)/13.8;
  vec3 q=(a+delta*t)/cells;
  if(any(lessThan(q,vec3(.005)))||any(greaterThan(q,vec3(.995))))break;
  float lod=log2(max(1.,t*8.*radius));
  optical+=textureLod(occupancy,q,lod).r;
  if(optical*density>7.)break; // less than 0.1% direct light remains
 }
 return mix(1.,.085+.915*exp(-optical*density),begin);
}
// London uses the existing coarse volume (48m cube,
// 0.5m cells), hemisphere taps along normal/tangents, distance-faded.
float occupancyAO(vec3 world,vec3 n,vec3 tangent){
 if(wideData.w>.5)return streetAO(world,n,tangent);
 // Coarse London volume, 0.5 m cells. The CPU snaps this origin down
 // to a 24 m lattice, including for negative world coordinates.
 vec3 base=(world-floor(eye/24.)*24.)/48.+.5;
 vec3 margin=min(base,1.-base)*48.;
 float fade=smoothstep(1.,3.65,min(margin.x,min(margin.y,margin.z)));
 if(fade<=0.)return 1.;
 // Sample just above the occupied surface cell, then farther out into
 // the room. Opposed pairs keep a corner equally dark on either side
 // of a panel seam. Mips soften the broad occlusion under deep reveals.
 vec3 b=cross(n,tangent);
 vec3 start=base+n*(.71/48.);
 vec3 outer=base+n*(1.21/48.);
 float contact=0.,enclosure=0.;
 for(int i=0;i<4;i++){
  vec3 ray=(i<2?tangent:b)*((i&1)==0?1.:-1.);
  contact+=textureLod(occupancy,start+ray*(.74/48.),0.).r;
  enclosure+=textureLod(occupancy,outer+ray*(1.64/48.),1.).r;
 }
 // A ceiling obscures more of the sky than an equally close floor.
 // The positive normal component keeps the probe off a flat facade.
 vec3 sky=base+(n*1.12+vec3(0.,1.67,0.))/48.;
 float overhang=textureLod(occupancy,sky,1.).r*smoothstep(-.8,-.1,n.y);
 float nearLoss=min(.48,.151*contact);
 float skyLoss=min(.46,.079*enclosure+.194*overhang);
 return mix(1.,max(.36,(1.-nearLoss)*(1.-skyLoss)),fade);
}
// London has a 96^3 half-metre occupancy texture. Stay off the
// receiver and the light housing, whose voxels are conservative. Filter
// partial blockers more broadly towards the emitter for softer penumbrae.
float fixtureVisibility(vec3 p,vec3 geometric,vec3 source,float radius){
 vec3 a=p+geometric*.41;
 vec3 ray=source-a;
 float span=length(ray);
 if(span<=1.14)return 1.;
 vec3 start=(a-fixtureGrid.xyz)/48.+.5;
 vec3 edge=min(start,1.-start);
 float coverage=smoothstep(.004,.063,min(edge.x,min(edge.y,edge.z)));
 if(coverage<=0.)return 1.;
 // Fixed quadrature avoids concentric bands as the ray length crosses
 // an integer number of cells. Taper both ends out of their own voxels.
 vec3 stepUV=ray/(48.*span);
 float depth=0.;
 for(int k=0;k<6;k++){
  float u=(float(k)+.5)/6.;
  vec3 q=start+stepUV*(.29+u*(span-1.02));
  vec3 border=min(q,1.-q);
  float inside=smoothstep(.007,.044,min(border.x,min(border.y,border.z)));
  if(inside<=0.)break;
  float lod=min(1.34,.065+.068*span+u*radius*.55);
  float density=textureLod(occupancy,q,lod).r;
  depth+=inside*smoothstep(.15,.89,density);
  if(depth>2.4)break;
 }
 depth*=smoothstep(1.14,2.36,span)*min(1.13,(span-.86)*.264);
 return mix(1.,.059+.941*exp2(-3.12*depth),coverage);
}
#ifdef ROOF_AT
float roofTop(vec2 p,float lod){return textureLod(shelterMap,(p-ROOF_AT.xy)*ROOF_AT.z,lod).r*655.35-64.;}
// How much sky a face sees between the roofs around it (x), how much of the
// rest is walls the sun is shining on (y), and whether it is under cover (z).
vec3 openSky(vec3 p,vec3 n){
 bool wall=abs(n.y)<.75;
 vec2 ahead=wall?normalize(n.xz):vec2(.924,.383);
 vec3 q=p+n*1.2;
 float seen=0.,lit=0.,total=0.;
 int looks=quality.x<.5?2:1;
 for(int i=0;i<4;i+=looks){
  float c=wall?((i&1)==0?.927:.407):((i&1)==0?1.:0.),s=wall?((i&1)==0?.375:.914):((i&1)==0?0.:1.);
  if(i>1){s=-s;if(!wall)c=-c;}
  vec2 d=ahead*c+vec2(-ahead.y,ahead.x)*s;
  float slope=max(max((roofTop(q.xz+d*4.6,.5)-q.y)/4.6,(roofTop(q.xz+d*11.5,1.3)-q.y)/11.5),(roofTop(q.xz+d*28.,2.4)-q.y)/28.);
  slope=max(0.,slope);
  float rise=slope*inversesqrt(1.+slope*slope),share=wall?c:1.;
  total+=share;seen+=share*(1.-rise);lit+=share*rise*max(0.,-dot(d,sun.xz));
 }
 float over=roofTop(p.xz+n.xz*2.6,0.)-p.y;
 return vec3(seen/total,lit/total,smoothstep(1.2,3.4,over));
}
#endif
vec2 londonRings(vec2 metres){
 vec2 p=metres*1.82;
 vec3 h=fract(floor(p).xyx*vec3(.1031,.11369,.13787));
 h+=dot(h,h.yzx+19.19);
 vec3 r=fract((h.xxy+h.yzz)*h.zyx);
 vec2 offset=fract(p)-.5-(r.xy-.5)*.26;
 float age=fract(seconds*1.62+r.z),radius=length(offset);
 float edge=(radius-.032-.274*age)*28.;
 float band=(1.-smoothstep(.16,1.33,abs(edge)))*edge;
 float pulse=smoothstep(.0,.09,age)*(1.-smoothstep(.32,.96,age));
 return offset/max(.009,radius)*band*pulse;
}
)LONDON"
#include "london_daylight.inc"
#include "street_masonry.inc"
R"LONDON(
layout(early_fragment_tests) in;
in vec3 world;
in vec2 plane;
flat in vec4 sizing;
flat in vec3 normalV;
flat in vec4 along;
flat in vec3 colour;
flat in vec3 anchor;
flat in uint code;
layout(location=29) uniform uint priorBevel;
out vec4 outColour;
)LONDON"
#include "london_asphalt.inc"
#include "ground.inc"
#include "london_paving.inc"
#include "london_earth.inc"
#include "surface_skin.inc"
#include "drawn_room.inc"
R"LONDON(
void main(){
 vec3 v=eye-world;
 float dist=length(v);
 v*=1./max(.0001,dist);
 int material=int(code&255u);
 bool streetLamp=(code&1024u)!=0u;
 bool lit=(code&49152u)==32768u&&!(streetLamp&&(code&0x01000000u)!=0u);
 float alpha=1.;
 vec3 dye=linearPaint(colour);
 vec3 n=normalV;
 vec2 halfBox=sizing.xy;
 vec2 uv=sizing.w==2.?plane:plane.yx;
 vec2 halfFace=sizing.w==2.?halfBox:halfBox.yx;
 float radius=min(.055,.30*min(min(halfBox.x,halfBox.y),sizing.z)); // normal-bevel pass
 // Adjacent asphalt strips are a continuous surface, including dropped kerbs.
 // The same surface continues up bridge grades. Narrow strips here
 // approximate a slope, so their top faces must keep an upward normal
 // even when they are shorter than one screen pixel.
 bool gradeStrip=wideData.w<.5&&material==2&&abs(sizing.z-.096)<.0006&&
                  min(halfBox.x,halfBox.y)<.16&&max(halfBox.x,halfBox.y)>5.;
 if(wideData.w<.5&&material==2&&normalV.y>.82&&(world.y<.42||gradeStrip))radius=0.;
 // Sheets of land and lengths of road on a map lie edge to edge.
 if(wideData.w>.5&&material<=2&&(code&4096u)!=0u)radius=0.;
 float footprint=max(max(fwidth(uv.x),fwidth(uv.y)),.0001);
 float fine=1.-smoothstep(.011,.065,footprint);
 float detail=1.-smoothstep(81.*quality2.y,213.*quality2.y,dist);
 vec2 margin=max(halfBox-abs(plane),vec2(0.));
 vec2 bevelPixel=max(fwidth(plane),vec2(.0001));
 // A row boundary inside a pitched roof is not an exposed bevel.
 if(dist<140.&&radius>.00005&&((code&49152u)!=49152u||wideData.w>.5)){
  vec2 edge=sign(plane)*(1.-smoothstep(vec2(0.),vec2(radius),margin));
  if(priorBevel==0u){
   // Subpixel bevels must not flash as the edge crosses a pixel centre.
   // Filter each axis independently to preserve the other side at grazing angles.
   vec2 R=vec2(radius),aa=.5*bevelPixel;
   edge=sign(plane)*(1.-smoothstep(max(vec2(0.),.1*R-aa),R+aa,margin))
         *smoothstep(vec2(.30),vec2(1.95),R/bevelPixel);
  }
  // A join between consecutive bow stations is internal. Retain the
  // bevel on the gunwale and along the exposed edges of each deck.
  if((code&0x80000000u)!=0u){
   if(sizing.w==2.)edge.x=0.;
   if(sizing.w==1.)edge.y=0.;
  }
  n=normalize(n+(.85*detail)*(along.xyz*edge.x+cross(normalV,along.xyz)*edge.y*along.w));
 }
 float roughness=.79,metal=0.,window=0.;
 vec3 emission=vec3(0.);
 int coating=coatingIndex(colour);
 float glossFactor=1.;
 int skin=coating<0&&(code&0x80000000u)==0u&&(material==0||material==6||material==7)?int(code>>28):0;
 if(skin>0){
  vec2 at=uv;
  if((code&0x03000000u)!=0x01000000u)at+=sizing.w==0.?anchor.zy:sizing.w==1.?anchor.xz:anchor.xy;
  vec3 other=cross(normalV,along.xyz)*along.w;
  surfaceSkin(skin,at,uv,halfFace,sizing.w==2.?along.xyz:other,sizing.w==2.?other:along.xyz,v,footprint,detail,dye,n,roughness,metal);
 }else if(coating>=0){
  studioFinish(coating,world,normalV,n,dye,roughness,metal,alpha,glossFactor);
  if(material==5)window=glossFactor;
 }else if(material==5){
  // Glazing transitions to solid coverage well inside the 136 m pass
  // boundary. At street level no proxy interior masks the real room.
  float range=length(anchor-eye);
  float closing=smoothstep(52.*quality2.z,119.*quality2.z,range);
  window=1.;roughness=.164;
  float rim=fifth(1.-clamp(dot(v,n),0.,1.));
  alpha=mix(.195+.46*rim,1.,closing);
  dye=dye*.278+vec3(.012,.025,.037);
  // Studio windows have real frames, so nothing is drawn on their glass. The
  // last four bits of this tint say how brightly the room behind is lit.
  uvec3 tintBits=uvec3(colour*255.+.5);
  if(tintBits.r==0x92u&&tintBits.g==0xbbu&&(tintBits.b>>4u)==12u){
   float home=float(tintBits.b&15u)/15.;
#ifdef ROOF_AT
   // Close up the real room shows, with its own lamps. Further off than they
   // reach, the drawn one takes over: sooner at night, when it is all one sees.
   if(sizing.w!=1.&&(code&0x03000000u)==0u){
    float night=smoothstep(.1,.8,skyState.w),far=mix(smoothstep(48.,92.,dist),abs(eye.y-1.6-anchor.y+halfFace.y+float((code>>28)&7u)*.25)<2.2?smoothstep(13.,23.,dist):smoothstep(6.,11.,dist),night);
    if(far>0.){
     vec3 side=sizing.w==2.?along.xyz:cross(normalV,along.xyz)*along.w;
     float sill=float((code>>28)&7u)*.25,foot=anchor.y-halfFace.y-sill;
     vec3 room=drawnRoom(dot(world,side),world.y-foot,floor(foot/2.7+.5),vec3(dot(-v,side),-v.y,dot(v,normalV)),halfFace,home,night,footprint);
     emission=room*(1.-.75*rim)*far*(1./2.15);
     alpha=mix(alpha,1.,far);dye*=1.-.8*far;
    }
    emission+=roomLight(0.,home)*home*night*.02*(1.-far)*smoothstep(4.,12.,dist);
   }
#else
   if(home>0.&&sizing.w!=1.){
    vec3 roomTint=mix(vec3(.92,.458,.193),vec3(.39,.55,.68),step(.99,home));
    // Close up the real room shows. Further off, where its lamps are no longer
    // drawn, the glass itself takes over.
    float away=smoothstep(5.,18.,dist);
    emission=roomTint*(.2+.5*home)*skyState.w*mix(.12,1.,away);
    alpha=mix(alpha,1.,.8*away*skyState.w);
   }
#endif
  }else if(halfFace.x>.32&&halfFace.y>.4&&sizing.z<.36&&sizing.w!=1.){
   float panes=max(1.,round(halfFace.x*.94));
   float width=2.*halfFace.x/panes;
   float bay=(uv.x+halfFace.x)/width;
   vec2 local=vec2((fract(bay)-.5)*width,uv.y);
   float h=hash(floor(vec2(width*23.+floor(bay),halfFace.y*36.))+colour.rg*35.);
   float home=hash(floor(vec2(anchor.x+anchor.z,anchor.y)*vec2(.23,.31))+vec2(floor(bay*.33),15.));
   bool sash=width<1.62&&halfFace.y>.61&&halfFace.y<1.16;
   vec2 gap=vec2(width*.5,halfFace.y)-abs(local);
   vec2 rail=gap-(sash?vec2(.062,.074):vec2(.035,.054));
   uint style=code>>28;
   if(style>0u){
    // Same pattern in the transparent, distant and damaged pane passes.
    // 1 Georgian six-light, 2 leaded fanlight, 3 margin lights, 4 steel,
    // 5 paired sash, 6 top-hung, 7 post-war asymmetric casement.
    sash=style<=3u||style==5u;
    rail=gap-(sash?vec2(.054,.065):vec2(.037,.043));
    float u=local.x,t=local.y/halfFace.y;
    if(style==1u||style==4u||style==5u)rail.x=min(rail.x,abs(u)-(style==5u?.031:.018));
    if(style==1u||style==4u)rail.y=min(rail.y,abs(abs(t)-.333)*halfFace.y-.016);
    if(style==1u||style==5u)rail.y=min(rail.y,abs(local.y)-.032);
    if(style==2u||style==6u)rail.y=min(rail.y,abs(t-.46)*halfFace.y-.032);
    if(style==2u&&t>.46)rail.x=min(rail.x,abs(abs(u)-width/6.)-.018);
    if(style==3u){
     rail.x=min(rail.x,abs(abs(u)-.325*width)-.02);
     rail.y=min(rail.y,abs(abs(t)-.73)*halfFace.y-.021);
    }
    if(style==6u||style==7u)rail.x=min(rail.x,abs(u+(style==7u?.18*width:0.))-.031);
    if(style==7u&&u<-.18*width)rail.y=min(rail.y,abs(t-.28)*halfFace.y-.029);
   }
   else if(sash)rail.x=min(rail.x,abs(local.x)-.023);
   if(style==0u&&(sash||halfFace.y>.86))rail.y=min(rail.y,abs(local.y-halfFace.y*(sash?.026:.33))-(sash?.037:.022));
   // Cull subpixel mullion highlights after their projected width has
   // fallen below half a sample, including the neighbouring lit panes.
   float line=min(rail.x,rail.y);
   float edge=clamp(.5-line/footprint,0.,1.)*min(1.,.097/footprint);
   float reveal=1.-smoothstep(.0,.096+footprint,line);
   float lip=1.-smoothstep(.003,.014+footprint*.32,abs(line+.005));
   vec3 horizontal=sizing.w==2.?along.xyz:cross(normalV,along.xyz)*along.w;
   vec3 vertical=sizing.w==2.?cross(normalV,along.xyz)*along.w:along.xyz;
   n=normalize(n+(h-.5)*.014*horizontal-.38*lip*fine*
      (rail.x<rail.y?sign(local.x)*horizontal:sign(local.y)*vertical));
   float slats=local.y-.145*dot(v,vertical)/max(.24,dot(v,n));
   float blind=smoothstep(4.,17.,dist)*step(.34,h)*smoothstep(-.03,.03,slats/halfFace.y-.85*h+.38);
   float slat=.63+.21*fine*sin(slats*78.);
   dye+=vec3(.23,.207,.166)*blind*slat;
   dye*=1.-.48*reveal;
   dye=mix(dye,(sash?vec3(.497,.472,.414):vec3(.034,.048,.059))*(.89+.32*lip),edge);
#ifndef ROOF_AT
   if(h>.83)emission=vec3(.106,.069,.039)*(.34+.66*blind)*(1.-edge)*closing;
   if(home>.426||anchor.y<3.25){
    vec3 roomTint=mix(vec3(.92,.458,.193),vec3(.39,.55,.68),step(.91,home));
    float roomLight=(.17+.47*home)*skyState.w*(1.-edge)*(.54+.46*slat);
    float glow=mix(.185,.39,1.-smoothstep(2.5,4.5,anchor.y));
    float light=glow+blind*.29+closing*(1.-.54*blind-glow);
    emission+=roomTint*roomLight*light;
   }
#endif
   alpha=mix(alpha,1.,max(edge,.44*blind));
   float unresolved=smoothstep(.32,1.54,footprint);
#ifndef ROOF_AT
   emission=mix(emission,vec3(.129,.074,.041)*skyState.w,unresolved);
#endif
   window*=1.-.94*edge;roughness+=edge*(sash?.39:.25)+.24*unresolved;
  }
 }else if(!streetLamp&&(code&49152u)==49152u&&wideData.w<.5&&normalV.y>.12&&sizing.w!=1.){
  // Align slate courses in world metres across adjacent roof slices.
  vec2 st=(code&0x03000000u)==0x01000000u?uv:(sizing.w==2.?world.xy:world.zy);
  st*=vec2(3.12,8.6);
  st.x+=.5*mod(floor(st.y),2.);
  vec2 joint=.5-abs(fract(st)-.5);
  float resolve=1.-smoothstep(.022,.13,footprint);
  float seam=1.-smoothstep(.008,.054+footprint,min(joint.x,joint.y));
  dye*=1.+resolve*(.26*(hash(floor(st))-.5)-.32*seam+.09*smoothstep(.87,.97,fract(st.y)));
  roughness=.77;
 }
#ifdef ROOF_AT
 else if((code&8192u)!=0u&&material==0&&sizing.w!=1.){
  // The plain block behind a wall, all that is drawn of a building from far
  // off. Its windows are marked on it, and some of them are lit.
  vec3 side=sizing.w==2.?along.xyz:cross(normalV,along.xyz)*along.w;
  float s=dot(world,side)/2.7;vec2 key=vec2(floor(s),floor(anchor.y*.7)+floor(dot(anchor,normalV)));
  vec2 g=abs(vec2(fract(s)-.5,uv.y/(2.*halfFace.y)));float soft2=footprint/2.7;
  float hole=smoothstep(.27+soft2,.27-soft2,g.x)*smoothstep(.26+soft2,.26-soft2,g.y),plain=smoothstep(.5,2.2,footprint);
  float home=hash(key),night=smoothstep(.1,.8,skyState.w);
  dye=mix(dye,dye*.35+vec3(.02,.03,.04),mix(hole*.8,.22,plain));
  emission=roomLight(key.x*3.+key.y,home>.93?1.:.5)*night*mix(hole*step(.6,home)*(.25+.7*hash(key+3.)),.085,plain);
 }
#endif
 else if(material==4){
  metal=.69;roughness=.36;
  // White and cream enamel over steel: fridges, washers, radiators.
  bool stoved=min(colour.r,min(colour.g,colour.b))>.82;
  if(stoved){metal=.04;roughness=.19;}
  dye=max(dye,vec3(.034));
  if(detail>.05&&!stoved){
   float patina=noise(uv*vec2(2.6,.92)+colour.rg*7.);
   float brushed=noise(uv*vec2(8.,134.));
   float oxide=smoothstep(.64,.95,patina)*detail*(1.-smoothstep(.0,.13,min(margin.x,margin.y)));
   dye=mix(dye,vec3(.261,.127,.062),oxide*.31);
   roughness+=detail*((patina-.42)*.17+(brushed-.5)*.24*fine+oxide*.24);
   n=normalize(n+cross(normalV,along.xyz)*along.w*((brushed-.5)*fine*.094));
  }
 }else if(material==8){
  dye*=vec3(.92,1.1,.81);
#ifdef ROOF_AT
  // Leaves in clumps with shade between them, rounded off towards the edges.
  float leaf=mix(.5,noise(uv*3.1+anchor.xz),1.-smoothstep(.10,.42,footprint)),twigs=mix(.5,noise(uv*9.7+anchor.zx),1.-smoothstep(.03,.14,footprint));
  dye*=mix(vec3(.90,.86,.90),vec3(.70,.60,.80),smoothstep(50.,140.,dist))*(.58+.52*leaf+.32*twigs);
  vec2 round_=plane/max(halfBox,vec2(.05));n=normalize(n+(along.xyz*round_.x+cross(normalV,along.xyz)*along.w*round_.y)*.75+vec3(leaf-.5,.35*(twigs-.5),twigs-.5)*.9);
#else
  if(detail>.01)dye*=.85+.28*noise(uv*4.8);
#endif
 }else if(material==1){
  // Same 4096 x 4096 land-use mask as wheel and ground-contact queries.
  vec2 p=world.xz;
#ifdef ROOF_AT
  // Lanes of loose stone are the one pale, warm ground.
  bool stones=colour.r>.70&&colour.b>.42&&colour.r>colour.g;
  if(n.y>.64&&stones)gGravel(p,footprint,dye,n,roughness);
  else if(n.y>.64&&colour.g>colour.r*1.01)gTurf(p,footprint,dist,colour,dye,n,roughness);
  else if(n.y>.64){
   gSoil(p,footprint,colour,dye,n,roughness);
   ivec3 ink=ivec3(colour*255.+.5);
   if(ink.r==0x6e&&(ink.g&254)==0x54&&(ink.b>>4)==3)gFurrows(p,footprint,(ink.g&1)*16+(ink.b&15),dye,n);
  }
  // The hair of a side that shows where one sheet of turf meets the next is
  // turf as well, or it draws a pale line along every verge.
  else if((code&4096u)!=0u&&colour.g>colour.r*1.01){vec3 up=vec3(0.,1.,0.);gTurf(p,footprint,dist,colour,dye,up,roughness);}
  else dye*=1.+detail*.5*(noise(vec2(p.x+p.y,world.y*2.)*9.)-.5);
 }else if(material==1){
  vec2 p=world.xz;
#endif
  float broad=noise(p*.053);
  float greens=step(colour.r*1.01,colour.g);
  if(n.y>.64&&greens>.5){
   float lawn=1.;
   if(distance(colour,vec3(122.,148.,81.)/255.)<.002){
    float land=textureLod(landMask,p/8192.+.5,clamp(log2(footprint*.5),0.,3.)).r;
    lawn=smoothstep(.027,.044,land);
    dye=mix(vec3(.313,.286,.255),dye,lawn);
   }
   float roots=noise(p*.54+vec2(broad,1.7*broad));
   float swath=.5+.5*sin(p.x*1.08+p.y*.53+1.27*broad);
   vec3 grass=mix(vec3(.098,.184,.053),vec3(.237,.324,.092),smoothstep(.19,.84,broad+.21*(roots-.5)));
   grass*=.94+.091*swath+.19*(roots-.5);
   dye=mix(dye,grass,lawn*.83);
   if(fine>.01){
    float blades=noise(p*vec2(35.,14.)+vec2(.31,.33)*roots);
    float hay=noise(p*vec2(10.1,28.6)+vec2(.16,1.)*broad);
    dye*=1.+fine*lawn*(.44*(blades-.5)+.39*(hay-.5));
    n=normalize(n+vec3(hay-.5,0.,blades-.5)*.34*fine*lawn);
   }
  }else if(detail>.01){
   // Exposed soil and rolled edges of wheel ruts.
   p+=vec2(.24,.39)*world.y;
   float wash=noise(p*vec2(2.1,3.4));
   float crumbs=noise(p*24.+vec2(.26,.42)*wash);
   float mottled=noise(p*8.7+wash);
   dye*=1.+detail*(.36*(wash-.5)+.31*(mottled-.5)+.42*(crumbs-.5));
   n=normalize(n+vec3(mottled-.5,crumbs-.5,wash-.5)*.32*detail);
   roughness=.92-.3*wash;
  }
 }else if(material==3&&detail>.01&&(code>>28)!=0u){
  bool loose=(code&0x03000000u)==0x01000000u;
  vec2 wall=uv;
  if(!loose&&sizing.w!=1.)wall+=sizing.w==0.?anchor.zy:anchor.xy;
  vec3 across=cross(normalV,along.xyz)*along.w;
  streetBrick(dye,n,roughness,wall,sizing.w==2.?along.xyz:across,sizing.w==2.?across:along.xyz,
              int(code>>28),footprint,detail,loose?2.:world.y);
 }else if(material==3&&detail>.01){
  // Standing and cut-but-supported masonry retains its original world
  // courses. Detached pieces use local coordinates to prevent texture swim.
  vec2 brickUV=uv;
  if((code&0x03000000u)!=0x01000000u&&sizing.w!=1.)
   brickUV+=sizing.w==0.?anchor.zy:anchor.xy;
  vec2 b=brickUV*vec2(3.8,9.5);
  b.x*=1.+.85*step(4.,mod(floor(b.y),5.));
  b.x+=.5*mod(floor(b.y),2.);
  vec2 mortar=(.5-abs(fract(b)-.5))*vec2(.263,.105);
  float seam=(1.-smoothstep(.001,.007+footprint*.41,min(mortar.x,mortar.y)))*fine;
  dye*=1.+(hash(floor(b))-.5)*detail*(.082+.29*fine)*(1.-smoothstep(.055,.18,footprint));
  dye=mix(dye,vec3(.297,.259,.211),seam*.55);
  if(fine>.12)dye*=1.+.21*fine*(noise(brickUV*vec2(7.2,43.))-.5);
  vec2 recess=sign(fract(b)-.5)*(1.-smoothstep(vec2(.002),vec2(.012),mortar));
  if(sizing.w!=2.)recess=recess.yx;
  n=normalize(n+.33*fine*(along.xyz*recess.x+cross(normalV,along.xyz)*recess.y*along.w));
  dye*=1.-.19*seam+.09*fine*smoothstep(.91,.97,fract(b.y));
  roughness=.855+.086*seam;
  if(fine>.06){
   float chip=noise(brickUV*vec2(23.8,72.));
   float grain=noise(brickUV*vec2(14.3,47.1));
   n=normalize(n+fine*.115*(along.xyz*(chip-.5)+cross(normalV,along.xyz)*(grain-.5)));
   roughness+=.073*(grain-.5);
  }
 }else if(material==6&&detail>.01){
  float streak=noise(uv*vec2(1.8,39.)+vec2(0.,.46*sin(uv.x*6.)));
  float bare=smoothstep(1.12,1.7,colour.r/max(.02,colour.b))*step(colour.g,colour.r);
  dye*=1.+(streak-.5)*fine*mix(.10,.40,bare);
  vec3 grainAxis=sizing.w==2.?cross(normalV,along.xyz)*along.w:along.xyz;
  n=normalize(n+grainAxis*(streak-.5)*fine*mix(.05,.13,bare));
  if((code&2048u)==0u&&bare>.05){
   // Cathedral figure and the odd knot in unpainted boards.
   float ring=noise(uv*vec2(.8,7.)+colour.rg*19.);
   dye*=1.+fine*bare*.15*sin(46.*ring+5.*streak);
  }
  if((code&2048u)!=0u){
   float ridge=noise(uv*vec2(3.,17.));
   float bark=noise(uv*vec2(6.,57.)+.89*ridge);
   dye*=1.+detail*(.48*(ridge-.5)+.59*(bark-.5));
  }
  roughness=mix(.44,.65,bare);
 }else if(material==2&&normalV.y>.82){
  vec3 calmDye=dye,calmN=n;float calmRough=roughness;
  if(wideData.w<.5||(normalV.y>.94&&(world.y<.42||(ON_MAP&&(code&4096u)!=0u)))){
   londonAsphalt(dye,n,roughness,material,footprint,dist);
#ifdef ROOF_AT
   if(max(colour.r,colour.b)<.5)gRoad(world.xz,footprint,dist,dye,n,roughness);
#endif
   // Bell Street is a quieter side road: keep the wear, soften the stone.
   if(wideData.w>.5){dye=mix(calmDye,dye,ON_MAP?.70:.62);n=normalize(mix(calmN,n,ON_MAP?.72:.42));if(ON_MAP)dye*=mix(vec3(.94,.90,.84),vec3(1.62,1.56,1.47),skyState.y*skyState.z);roughness=mix(calmRough,roughness,.6);}
  }else{
  float wear=noise(world.xz*.113);
  dye*=.88+.19*wear;
  if(detail>.4)dye*=1.+(noise(world.xz*vec2(1.13,3.11))-.5)*detail*.12;
  float damp=smoothstep(.58,.89,wear);
  if(fine>.01&&world.y<.42){
   float coarse=noise(world.xz*.42);
   float tarmac=noise(world.xz*7.2+coarse);
   vec2 grid=fract(world.xz*vec2(.155,.227)+.006*tarmac);
   vec2 curb=min(grid,1.-grid);
   float fill=smoothstep(.65,.81,coarse+.085*tarmac+.093*wear);
   float fissure=1.-smoothstep(.001,.004+footprint*.1,min(curb.x,curb.y));
   dye*=1.+fine*((tarmac-.5)*.22-.235*fill-.43*fissure*fill);
  }
  roughness=.78+.08*wear-(.22+.18*skyState.w)*damp;
  dye*=1.-.19*damp;
  }
 }else if(material==0&&detail>.01){
  dye*=1.+detail*(noise(uv*.88)-.5)*.095;
  bool timberFloor=wideData.w>.5&&normalV.y>.87&&colour.r>colour.b*1.36&&min(halfFace.x,halfFace.y)>.52;
  bool pavement=ON_MAP&&normalV.y>.87&&(code&4096u)!=0u;
  if(pavement){
#ifdef ROOF_AT
   gPaving(world.xz,footprint,dist,colour,dye,n,roughness);
#endif
  }
  if(timberFloor){
   float plank=floor(world.z*6.1);
   vec2 boards=vec2(world.x*.545+hash(vec2(plank,1.)),world.z*6.1);
   vec2 border=min(fract(boards),1.-fract(boards))*vec2(1.835,.164);
   float seam=1.-smoothstep(.0006,.0045+footprint*.34,min(border.x,border.y));
   float tint=hash(floor(boards))-.5;
   float grain=noise(world.xz*vec2(2.,83.)+sin(world.x*3.2+tint)*.55+13.*tint);
   dye*=vec3(1.03,.931,.82)*(1.+fine*(.28*tint-.55*seam+.24*(grain-.5)));
   roughness=.49+.1*grain+.21*seam;
   n=normalize(n+vec3(0.,0.,.063*(grain-.5)*fine));
  }else if(!pavement&&wideData.w>.5&&normalV.y>.87&&world.y<1.&&min(halfFace.x,halfFace.y)>.53){
   vec2 cells=world.xz*vec2(1.15,1.76);cells.x+=.5*mod(floor(cells.y),2.);
   vec2 slab=fract(cells);
   float change=hash(floor(cells))-.5;
   vec2 line=min(slab,1.-slab);
   float score=1.-smoothstep(.001,.010+footprint*.44,min(line.x,line.y*.54));
   dye*=1.+(.14*change-.41*score)*fine;
   if(fine>.05){
    float grit=noise(world.xz*11.4),grime=noise(world.xz*.74+1.6);
    float age=smoothstep(.34,.79,.53*grime+.47*noise(world.xz*.19+.08*grit)+.13*change);
    float moss=smoothstep(.42,.76,.62*grime+.38*grit);
    float trace=abs(slab.x+change*.7-slab.y*(1.12+change)+.16*(grit-.5)-.075*grime);
    float crack=(1.-smoothstep(.001,.012+footprint*.39,trace))*step(.31,change);
    dye*=1.-fine*(.25*age+.48*crack+.11*(.5-grit));
    dye=mix(dye,vec3(.114,.128,.061),fine*moss*(.61*score+.12*age));
   }
  }
 }
 if(coating<0&&skin==0){
 // Dust and streaks below each real ledge, registered to each wall panel.
 if((material==0||(material==3&&(code>>28)==0u))&&sizing.w!=1.&&detail>.001&&min(halfFace.x,halfFace.y)>.17){
  float down=halfFace.y-uv.y;
  float runoff=noise(uv*vec2(4.2,.47)+1.91);
  float mineral=noise(uv*vec2(.68,.38));
  float ledge=(.14+runoff*.26)*(1.-smoothstep(.0,.5,down));
  float soot=runoff*runoff*runoff*(1.-smoothstep(.0,1.94,down));
  dye*=1.+detail*(.177*(mineral-.5)-ledge-.165*soot);
  dye*=mix(vec3(1.),vec3(.70,.68,.635),detail*(1.-smoothstep(.0,.66,world.y)));
  roughness=clamp(roughness+(mineral-.5)*.135,.15,1.);
 }
 if(!streetLamp&&(code&49152u)==49152u&&normalV.y>.1&&detail>.001){
  vec2 slate=uv*vec2(3.65,4.7);
  slate.x+=.5*mod(floor(slate.y),2.);
  vec2 lip=abs(fract(slate)-.5);
  float seam=max(smoothstep(.462,.499,lip.x),smoothstep(.429,.49,lip.y));
  float steep=1.-smoothstep(.05,.22,footprint);
  float tile=hash(floor(slate));
#ifdef ROOF_AT
  // Welsh slate is grey with a cold edge, and no two of them match.
  if(dye.b>dye.r*1.08){float l=dot(dye,vec3(.3,.55,.15));dye=mix(dye,(l*.8+.012)*vec3(.96,1.,1.09),.78)*(1.+.10*(hash(floor(slate)+7.3)-.5)*detail);}
#endif
  dye*=1.+detail*steep*((tile-.5)*.218-.39*seam*fine);
  n=normalize(n+along.xyz*steep*(tile-.5)*.089);
  roughness=.71+(tile-.5)*.17*steep;
 }
 if((code&0x01000000u)!=0u&&detail>.01){
  // Subtle exposed edges follow local fragment dimensions. Avoid a repeated
  // starburst in every small shard, and preserve the original fired colour.
  float rim=min(margin.x,margin.y);
  float grit=noise(uv*43.1);
  float chalk=noise(uv*6.4+halfFace*7.);
  float size=min(halfFace.x,halfFace.y);
  float cut=1.-smoothstep(.0004,min(.24*size+.0006,.005+chalk*.024+grit*.014),rim);
  float wear=detail*cut*(.11+.27*grit)*smoothstep(.013,.105,size);
  vec3 raw=material==4?vec3(.416,.43,.502):material==6?vec3(.52,.32,.14):material==3?dye*1.24:vec3(.31,.26,.21);
  if(material==5){
   if(size>.16){
    float trace=abs(uv.x+(.4+chalk)*uv.y+.16*chalk+.041*grit-.12);
    float line=detail*fine*(1.-smoothstep(.0005,.004+footprint*.19,trace));
    dye+=vec3(.048,.073,.08)*line;
    alpha=max(alpha,line*.38);
   }
   dye+=vec3(.031,.045,.067)*wear;
  }else dye=mix(dye,raw,wear);
 }
 if(wideData.w<.5){
  londonPaving(dye,n,roughness,material,footprint,dist);
  londonEarth(dye,n,roughness,material,footprint,dist);
 }
 if(wideData.w<.5||ON_MAP){
  // Paint wears with the aggregate underneath it. Restrict this to
  // thin road markings and zebra bars, never doors, floors or vehicles.
  if((material==2||(material==7&&streetLamp))&&normalV.y>.96&&(ON_MAP||(world.y>.09&&world.y<.38))&&
     sizing.z<.016&&max(sizing.x,sizing.y)>.12&&colour.r>.74&&dist<108.){
   vec2 road=world.xz;
   float abrasion=noise(road*.91+.32*noise(road*.31));
   float relief=1.-smoothstep(.012,.10,footprint);
   float fleck=noise(road*13.6+abrasion);
   float grit=mix(.5,noise(road*61.3),relief);
   float kerf=min(margin.x,margin.y);
   float eroded=(1.-smoothstep(.001,.018+.5*footprint,kerf))*relief;
   float chip=smoothstep(.617,.84,.31*abrasion+.39*fleck+.30*grit+.12*eroded);
   float wear=.049+.175*abrasion+.29*relief*(fleck-.5)+chip*(.39+.42*relief);
   dye=mix(dye,vec3(.064,.077,.093),clamp(wear,0.,.95)*(1.-smoothstep(46.,108.,dist)));
   roughness=.62+.17*grit;
   n=normalize(mix(normalV,n,.31)+vec3(fleck-.5,0.,grit-.5)*.155*relief);
  }
 }
 }
 float wetFilm=0.;
#ifdef ROOF_AT
 if(material==2&&normalV.y>.97&&dist<90.&&skyState.y>.3&&weatherState.z<.3){
  float low=.62*noise(world.xz*.17)+.38*noise(world.xz*.83);
  float pool=smoothstep(.585,.65,low)*(1.-smoothstep(60.,90.,dist)),damp=smoothstep(.36,.60,low);
  dye*=1.-.46*damp;roughness=mix(mix(roughness,.34,damp),.07,pool);wetFilm=max(.30*damp,.62*pool);n=normalize(mix(n,vec3(0.,1.,0.),pool*.9));
 }
#endif
 if(weatherState.z>.001&&dist<145.&&world.y>-.005&&world.y<.51&&normalV.y>.93&&material<=2){
  vec2 atlas=(world.xz+vec2(2304.,1792.))/4096.;
  vec2 margin=min(atlas,1.-atlas);
  float exposed=smoothstep(.0,.02,min(margin.x,margin.y))*smoothstep(.55,.99,textureLod(roadExposure,atlas,0.).r);
  float cover=textureLod(shelterMap,(world.xz+vec2(4096.,3584.))/8192.,0.).r;
  exposed=max(exposed,1.-smoothstep(.0,.008,cover));
  if(wideData.w>.5)exposed=material==2?1.:smoothstep(.04,.12,world.y)*.18;
  float wet=weatherState.z*exposed*(1.-smoothstep(80.,145.,dist));
  if(wet>.001){
   vec2 s=world.xz;
   float pools=noise(s*vec2(.53,.87))*.68+.32*noise(s*vec2(1.7,.77));
   wetFilm=max(wetFilm,wet*(.34+.66*smoothstep(.29,.72,pools)));
   if(material==1&&colour.g>colour.r*1.01)wetFilm*=.21;
   dye*=1.-wetFilm*(material==2?.56:.36);
   roughness=mix(roughness,.088+.071*pools,smoothstep(.0,.78,wetFilm));
   if(weatherState.x>.01&&dist<25.&&wetFilm>.22){
    vec2 rings=londonRings(s);
    n=normalize(n+vec3(rings.x,0.,rings.y)*(.19*weatherState.x*wetFilm));
   }
  }
 }
 if(fine>.001&&material!=5)dye*=1.+(hash(floor(uv*74.))-.5)*(ON_MAP&&material==2?.05:.16)*fine;
 if(material>=21&&material<=24){
  bool keys=material==24;
  if((keys&&sizing.w==1.)||(!keys&&sizing.w==2.)){
   vec2 tile=vec2((material-21)&1,(material-21)>>1);
   vec2 st=vec2(.5)+uv/halfFace*vec2(.498,keys?.498:-.498);
   vec3 tex=texture(decor,(tile+st)*.5).rgb;
   float edge=sq(sq(1.-abs(dot(n,v))));
   dye=keys?tex:mix(tex*.14,vec3(.08,.13,.19),edge);
   emission=tex*(keys?.09:.81-.44*edge);
   roughness=keys?.42:.16;
   metal=keys?0.:.15;
  }
 }
 bool cutPart=(code&0x03000000u)!=0u;
 bool severed=cutPart&&((code&0x02000000u)==0u||max(halfFace.x,halfFace.y)<.24);
 if(wideData.w>.5&&material==7&&!lit&&!severed)emission+=dye*smoothstep(.62,.9,max(colour.r,max(colour.g,colour.b)))*(.13+1.24*skyState.w);
 bool cityFixtures=fixtureGrid.w>.5;
 if(lit)emission+=dye*(streetLamp?.04+skyState.w*4.28:2.35);
 if(cityFixtures&&material==7&&!lit&&!severed&&!streetLamp&&(code&8192u)==0u&&anchor.y>1.18){
  // Opal wall sconces and small hanging shades. Match opalShade on CPU.
  vec3 size=sizing.w==0.?sizing.zxy:(sizing.w==1.?sizing.yzx:sizing.xyz);
  if(size.y>.105&&size.y<.49&&min(size.x,size.z)>.063&&max(size.x,size.z)<.47){
   uvec3 srgb=uvec3(colour*255.+.5);
   uint paint=(srgb.r<<16)|(srgb.g<<8)|srgb.b;
   if(paint==0xffe6a9u||paint==0xffedbdu||paint==0xffdfa0u||paint==0xffe9b0u||paint==0xffedb7u||paint==0xffefd5u){
    emission+=dye*(1.39+.63*skyState.w)*(.72+.28*abs(dot(n,v)));
    roughness=.34;
   }
  }
 }
 if(material==7&&(anchor.y>2.||cityFixtures)&&colour.r>.88&&colour.g>.8&&colour.b>.57){
  vec3 extent=sizing.w==0.?sizing.zxy:(sizing.w==1.?sizing.yzx:sizing.xyz);
  if(extent.y<.225&&max(extent.x,extent.z)>.605){
   uvec3 srgb=uvec3(colour*255.+.5);
   uint paint=(srgb.r<<16)|(srgb.g<<8)|srgb.b;
   bool standard=cityFixtures&&paint==0xfff2bfu&&abs(extent.y-.115)<.006&&
    abs(max(extent.x,extent.z)-.77)<.008&&abs(min(extent.x,extent.z)-.27)<.008;
   if(standard){
    if(!lit&&(code&0x01000000u)==0u)emission+=dye*skyState.w*4.28;
   }else if(cityFixtures&&!lit&&paint==0xfff4ceu&&max(extent.x,extent.z)>3.)
    emission+=dye*vec3(1.68,1.66,1.57);
   else if(anchor.y>2.&&(!cityFixtures||(!lit&&paint!=0xf6eee0u&&paint!=0xf7efd8u)))
    emission+=dye*vec3(1.86,1.58,1.24);
  }
 }
 // At glancing angles a painted return can cover far less than one
 // pixel, yet reflect the entire sky. Let the wider adjacent face
 // determine its lighting as coverage falls. Keep glass and water intact.
 if(priorBevel==0u&&material!=5&&!gradeStrip&&abs(dot(normalV,v))<.24){
  vec2 facePx=2.*halfBox/bevelPixel;
  float sliver=(1.-smoothstep(.72,2.25,min(facePx.x,facePx.y)))*
               (1.-smoothstep(.055,.24,abs(dot(normalV,v))));
  vec3 broad=facePx.x<facePx.y?along.xyz:cross(normalV,along.xyz);
  if(dot(broad,v)<0.)broad=-broad;
  n=normalize(mix(n,broad,sliver));
 }
 // A wide specular lobe replaces unresolved glints from subpixel slats.
 float upExtent=sizing.w==0.?sizing.x:sizing.y;
 bool roadLip=wideData.w<.5&&material==2&&abs(normalV.y)<.02&&
   world.y>.128&&((world.y<.245&&upExtent<.09)||
   (abs(upExtent-.096)<.0006&&world.y<4.25))&&anchor.y+upExtent-world.y<.036&&colour.r<.55;
 if(roadLip)n=vec3(0.,1.,0.);
 float normalSpread=max(dot(dFdx(n),dFdx(n)),dot(dFdy(n),dFdy(n)));
 roughness=clamp(sqrt(roughness*roughness+min(.13,.23*normalSpread)),.075,.99);
 // Material palette: roughness/metallic/reflective/emissive per material id.
 vec4 palette=material==4?vec4(.36,.69,1.,0.):material==5?vec4(.16,0.,1.4,0.):
  material==3?vec4(.86,0.,.25,0.):material==6?vec4(.65,0.,.3,0.):
  material==2?vec4(.78,0.,.35,0.):material==7?vec4(.5,.1,.6,.4):
  material>=21&&material<=24?vec4(.3,.15,1.,.8):vec4(.79,0.,.3,0.);
 if(coating<0&&skin==0) {
 roughness=clamp(mix(roughness,palette.x,.35),.075,.99); metal=mix(metal,palette.y,.5);
 if(detail>.01&&material!=5){float grain=noise(uv*vec2(13.7,17.3)+colour.rg*11.);
  dye*=1.+detail*(grain-.5)*.14; roughness=clamp(roughness+(grain-.5)*.08*detail,.075,.99);}
 }
#ifdef ROOF_AT
 // Weather and wear on the scale of whole walls and roofs. It is what still
 // shows from the far side of town, once bricks and slates are too small to see.
 if(skin==0&&material!=5&&material!=8&&window<=.05){
  vec2 m=abs(normalV.y)>.6?world.xz:vec2(dot(world.xz,vec2(normalV.z,-normalV.x)),world.y);
  float broad=noise(m*.063+7.3)*.5+noise(m*.19+vec2(2.1,9.7))*.32*(1.-smoothstep(1.2,4.,footprint))+.09;
  float amount=abs(normalV.y)>.6?(material==1?.10:.30):.20;
  dye*=1.+amount*(broad-.5)*smoothstep(12.,60.,dist);
 }
#endif
 // The hairline steps between sheets of land are not cliffs.
 bool landLip=wideData.w>.5&&(code&4096u)!=0u&&abs(normalV.y)<.5;if(landLip)n=vec3(0.,1.,0.);
 vec3 baseNormal=roadLip||landLip?vec3(0.,1.,0.):normalV;
 float aoReach=quality.x<.5?.5:1.;
 float ao=dist<60.*aoReach?occupancyAO(world,baseNormal,roadLip?vec3(1.,0.,0.):along.xyz):1.;
 ao=mix(1.,ao,1.-smoothstep(38.*aoReach,60.*aoReach,dist));
 float nl=clamp(dot(n,sun),0.,1.);
 float nv=clamp(dot(n,v),.005,1.);
 vec3 h=normalize(sun+v);
 float nh=clamp(dot(n,h),0.,1.),vh=clamp(dot(v,h),0.,1.);
 float a=sq(roughness),a2=a*a;
 float D=a2/(3.14159265*sq(nh*nh*(a2-1.)+1.));
 float k=sq(roughness+1.)*.125;
 float G=.25/((nl*(1.-k)+k)*(nv*(1.-k)+k));
 vec3 f0=mix(vec3(.036),dye,metal);
 vec3 F=f0+(1.-f0)*fifth(1.-vh);
 float shade=nl>.0002?lightAt(world,baseNormal,nl):1.;
 vec3 incoming=sunlight();
 LondonSky daySky=LondonSky(0.,1.,0.,vec3(0.,1.,0.));
 if(shopWindows[0].w<0.&&dist<25.&&material!=5){
  daySky=londonDaylight(world,normalV,dist,nl*shade*skyState.z);
  incoming*=mix(vec3(.93,.973,1.),vec3(1.),daySky.transmit)*daySky.transmit;
 }
 vec3 direct=((1.-F)*dye*(1.-metal)*.31831+min(D*G*F,vec3(1.8)))*incoming*(nl*shade);
 // Lit ground returns warm diffuse light to downward-facing ledges.
 float skyWeight=smoothstep(-.98,.99,n.y);
 vec3 diffuseSky=mix(vec3(.115,.092,.074),vec3(.393,.521,.682),skyWeight);
 vec3 bounce=vec3(.111,.077,.042)*(1.-skyWeight)*skyState.z;
 vec3 ambient=dye*(skyLight()*diffuseSky*(.76+.24*shade)+bounce)*ao;
#ifdef ROOF_AT
 if(normalV.y>-.75){
  // Walls are lit by the strip of sky over their own street and by the
  // sunny side across from them, so no two shaded faces look the same.
  vec3 open=openSky(world,normalV);
  vec3 above=skyLight()*mix(vec3(.330,.490,.735),vec3(.330,.418,.535),smoothstep(.5,.9,normalV.y))*skyWeight*mix(.55,1.85,open.x);
  vec3 across=sunlight()*(vec3(.350,.258,.160)*open.y+vec3(.030,.025,.018)*(1.-skyWeight)*open.x);
  ambient=mix(dye*(above+across+bounce*.5)*ao*(.8+.2*shade),ambient*1.22,open.z);
 }
#endif
 if(daySky.cover>0.||daySky.fill>0.){
  // Soft cool fill at the glass, then warmer bounce deeper in the room.
  float outdoorSun=nl*shade*skyState.z;
  ambient*=mix(vec3(1.),vec3(.65,.571,.505),daySky.cover*(1.-.47*outdoorSun));
  vec3 outside=skyLight()*vec3(.379,.484,.625);
  vec3 room=mix(outside,vec3(.58,.241,.086),skyState.w);
  ambient+=dye*room*daySky.fill*(.63+.37*ao)*(1.-.55*metal);
  ambient+=dye*vec3(.047,.028,.016)*skyState.z*daySky.cover*ao;
 }
 if(wideData.w>.5){
  vec3 fill=mix(vec3(.735,.813,.93),vec3(1.02,.98,.93),skyState.w);
  ambient=ambient*fill+dye*vec3(.066,.042,.024)*(ON_MAP?mix(1.,.45,skyState.y):1.)*ao*(1.-nl*shade);
  direct*=mix(SUNNY,vec3(.65,.63,.61),skyState.w);
 }
 if(material==5&&window>.1){
  // Cool smoked glazing with warm room light behind the actual openings.
  ambient*=vec3(.62,.74,.86);
  if(wideData.w>.5){
   // Some rooms are occupied at dusk. Use a stable address so adjacent
   // panes pick the same warm interior even as the camera moves.
#ifndef ROOF_AT
   float home=hash(floor(vec2(anchor.x+anchor.z,anchor.y)*vec2(.26,.31))+vec2(18.,9.));
   float night=smoothstep(.23,.78,skyState.w);
   float lived=anchor.y<3.14?.52:step(.43,home)*(.63+.47*home);
   if(halfFace.y>.36&&halfFace.x>.21&&abs(normalV.y)<.12)
    emission+=vec3(1.,.478,.179)*night*lived*window*(.37+.33*home);
#endif
   emission*=2.15;
  }else emission*=1.38;
  // Broken glass and windows of a room without power show only what
  // really lies behind them.
  if(cutPart)emission*=.02;
 }
#ifdef ROOF_AT
 // No two panes sit quite true, so a tower flashes window by window.
 if(window>.05)n=normalize(n+along.xyz*((hash(floor(anchor.xz*1.7)+floor(anchor.y*1.3))-.5)*.055)+vec3(0.,(hash(floor(anchor.zx*1.3)+floor(anchor.y*1.9)+3.7)-.5)*.045,0.));
#endif
 vec3 reflection=reflect(-v,n);
 vec3 env=mix(vec3(.078,.097,.112)*skyLight(),air(reflection),smoothstep(-.10,.11,reflection.y));
 float fresnel=fifth(1.-nv);
 if((int(quality2.w)&2)==0&&wideData.w>.5&&((window>.05&&dist<280.)||wetFilm>.17)){
  // Bell Street is beyond the London roof atlas. Trace into its live volume
  // instead so openings and removed shop fronts also change reflected sky.
  vec3 origin=volumePos(world)+normalV*1.38;
  float cover=0.;
  int far=quality.x<.5?8:quality.x<1.5?13:19;
  for(int i=0;i<far;i++){
   float t=1.5+float(i)*(1.43+.154*float(i));
   vec3 pos=origin+reflection*t;
   vec3 edge=min(pos,cells-pos);
   float weight=smoothstep(0.,7.,min(edge.x,min(edge.y,edge.z)));
   if(weight<.001)break;
   float block=textureLod(occupancy,pos/cells,.3+.132*float(i)).r;
   cover+=(1.-cover)*weight*min(.89,block*1.85);
   if(cover>.96)break;
  }
  vec3 reflectedWall=vec3(.073,.054,.043)*skyLight();
#ifdef ROOF_AT
  // The houses across the street, the sunny ones warm.
  reflectedWall+=(vec3(.070,.064,.058)*skyLight()+vec3(.075,.054,.034)*sunlight()*max(0.,-dot(reflection.xz,sun.xz))*(.55+.9*noise(vec2(dot(world.xz,reflection.zx)*.4,world.y*.5+reflection.y*6.))))*skyState.y;
#endif
  if(reflection.y>.07){
   vec2 cloud=(world.xz+reflection.xz*(1930.-world.y)/reflection.y+seconds*vec2(-8.1,2.8))*.0016;
   env+=skyLight()*vec3(.32,.27,.22)*smoothstep(.42,.68,noise(cloud))*smoothstep(.07,.21,reflection.y);
  }
  env=mix(env,reflectedWall,cover*.91);
 }else if((window>.05&&dist<280.)||wetFilm>.17){
  float rise=reflection.y/max(.26,length(reflection.xz));
  float x=dot(world.xz,abs(reflection.zx))+34.*(reflection.x+reflection.z);
  float y=world.y+34.*rise;
  // A reflected ray follows actual local London roof profiles. No
  // random tower silhouettes or world-space drift from rotating the camera.
  vec2 dir=reflection.xz/max(.13,length(reflection.xz));
  float roof=0.,span=34.;
  for(int i=0;i<5;i++){
   float target=7.+float(i)*(4.5+float(i)*2.);
   vec2 bank=(world.xz+dir*target+vec2(4096.,3584.))/8192.;
   float skyline=textureLod(shelterMap,bank,0.).r*255.;
   if(skyline>world.y+target*rise+.2){roof=skyline;span=target;break;}
  }
  x=dot(world.xz+dir*span,abs(dir.yx));
  y=world.y+span*rise;
  float street=(1.-smoothstep(roof-.45,roof+.45,y))*smoothstep(.45,1.85,y);
  vec2 bay=abs(fract(vec2(.33*x,.306*y))-.5);
  float recess=(1.-smoothstep(.17,.28,bay.x))*(1.-smoothstep(.19,.33,bay.y));
  if(reflection.y>.07){
   vec2 cloud=(world.xz+reflection.xz*(1930.-world.y)/max(.063,reflection.y)+seconds*vec2(-8.1,2.8))*.0016;
   env+=skyLight()*vec3(.32,.27,.22)*smoothstep(.42,.68,noise(cloud))*smoothstep(.07,.21,reflection.y);
  }
  vec3 brick=mix(vec3(.19,.152,.123),vec3(.032,.062,.092),recess)*skyLight();
  brick+=vec3(.29,.148,.061)*window*skyState.w*recess*step(.76,hash(floor(vec2(.33*x,.306*y))));
  env=mix(env,brick,street*.85);
 }
#ifdef ROOF_AT
 if(window>.05&&dist>=280.){
  vec2 way=reflection.xz/max(.12,length(reflection.xz));float up=reflection.y/max(.12,length(reflection.xz)),tall=-1.;
  for(int i=0;i<4;i++){float go=i==0?22.:i==1?48.:i==2?95.:180.;tall=max(tall,(roofTop(world.xz+way*go,1.+float(i)*.5)-world.y)/go);}
  float wall=1.-smoothstep(tall-.05,tall+.05,up);
  env=mix(env,vec3(.17,.15,.135)*skyLight()+vec3(.045,.036,.026)*sunlight(),wall*.86);
  vec2 cloud=(world.xz+reflection.xz*(1930.-world.y)/max(.07,reflection.y)+seconds*vec2(-8.1,2.8))*.0016;
  env+=skyLight()*vec3(.32,.27,.22)*smoothstep(.42,.68,noise(cloud))*smoothstep(.07,.21,reflection.y)*(1.-wall);
 }
 // Paint, chrome and polished stone show the street round them: buildings up
 // to their real roofs, the sky above, and the road below.
 if((int(quality2.w)&2)==0&&roughness<.52&&window<=.05&&wetFilm<=.17&&dist<110.&&material!=5){
  vec2 out2=reflection.xz/max(.12,length(reflection.xz));float rise=reflection.y/max(.12,length(reflection.xz));
  float wall=0.,tall=0.;
  for(int i=0;i<3;i++){float go=i==0?6.:i==1?14.:30.;float up=(roofTop(world.xz+out2*go,.6+.6*float(i))-world.y)/go;tall=max(tall,up);}
  wall=(1.-smoothstep(tall-.10-.5*roughness,tall+.10+.5*roughness,rise))*smoothstep(.02,.16,tall);
  float bay=dot(world.xz+out2*9.,vec2(out2.y,-out2.x));
  float pattern=mix(1.,.72+.56*noise(vec2(bay*.42,(world.y+rise*9.)*.55)),smoothstep(.5,.15,roughness));
  vec3 street=mix(vec3(.082,.078,.074)*skyLight(),(vec3(.205,.170,.138)*skyLight()+vec3(.052,.040,.028)*sunlight())*pattern,smoothstep(-.10,.04,rise));
  env=mix(env,street,max(wall,1.-smoothstep(-.12,.02,rise))*(1.-.35*smoothstep(60.,110.,dist)));
 }
#endif
 vec3 specular=env*((f0+(1.-f0)*fresnel)*(1.-roughness*.88)*palette.z+GLASS*window+.18*wetFilm)*mix(.55,1.,ao);
 if(daySky.cover>0.||daySky.fill>0.){
  specular*=1.-daySky.cover*(.68-.24*roughness)*(1.-.35*wetFilm);
  if(daySky.fill>.001){
   float lobe=pow(max(0.,dot(reflection,daySky.direction)),mix(46.,3.,roughness));
   specular+=daySky.fill*lobe*(1.-.82*roughness)*skyLight()*(f0+.061)*palette.z*ao;
  }
 }
 if((wideData.w>.5||streetCar[0].w>0.)&&world.y<3.8&&dist<65.){
  float shadeCar=1.;
  for(int i=0;i<16;i+=2){
   vec4 base=streetCar[i],axis=streetCar[i+1];
   if(base.w==0.)continue;
   vec3 q=world-base.xyz;
   float f=dot(q.xz,axis.xz),s=abs(dot(q.xz,vec2(axis.z,-axis.x)));
   float gap=length(max(vec2(.0),vec2(abs(f)-base.w+.19,s-axis.w+.12)));
   float contact=(1.-smoothstep(.0,.74,gap))*(1.-smoothstep(.04,.32,abs(q.y)));
   shadeCar=min(shadeCar,1.-contact*.72);
   float ahead=f-base.w;
   if(axis.y>.5&&skyState.w>.1&&ahead>.0&&ahead<21.){
    // Two dipped beams, each with a soft upper cutoff. Occlusion follows
    // the same live geometry as the other street lights.
    float lateral=abs(s-.69*axis.w);
    float cone=1.-smoothstep(.08+.105*ahead,.32+.38*ahead,lateral);
    cone*=1.-smoothstep(.08+.062*ahead,.31+.16*ahead,abs(q.y-.58+.055*ahead));
    if(cone>.002){
     vec3 source=base.xyz+vec3(axis.x,.0,axis.z)*(base.w+.19)+vec3(0.,.61,0.);
     float beam=cone*(1.-smoothstep(12.,21.,ahead))*smoothstep(.1,.69,skyState.w);
     float gain=.18+.82*max(0.,dot(normalV,normalize(source-world)));
     direct+=dye*vec3(1.,.91,.72)*beam*gain*areaVisibility(world,normalV,source,.54)*7./(1.+.014*ahead*ahead);
    }
   }
  }
  ambient*=shadeCar;specular*=shadeCar;
 }
 if(coating>=0&&material==5){specular*=glossFactor*1.8;direct*=.4+.6*glossFactor;emission=vec3(0.);}
 vec3 c=ambient+direct+specular+emission;
 // Soft, short-range illumination from submitted fixtures and vehicles.
 if(dist<37.)for(int j=0;j<32;j+=2){
  vec4 lamp=lamps[j];
  if(lamp.w==0.)break;
  // Area light: representative point on fixture disc, soft penumbra by distance.
  vec3 halfSize=lampShape[j/2].xyz;
  vec3 fixture=wideData.w>.5||cityFixtures?lamp.xyz+clamp(world-lamp.xyz,-halfSize,halfSize):
    lamp.xyz+vec3(sin(float(j)*2.4),0.,cos(float(j)*2.4))*.35;
  vec3 d=fixture-world;
  float d2=dot(d,d);
  vec4 ink=lamps[j+1];
  if(cityFixtures&&ink.w>=0.){
   // Project to the actual luminous rectangle. No list-index offset:
   // switching priority between two lamps must not move either pool.
   bool multi=ink.w>2.5;
   bool street=ink.w>1.5&&!multi;
   bool down=ink.w>.5&&!multi;
   float spread=multi?lampShape[j/2].w:0.;
   float range2=multi?sq(8.+6.6*spread):street?182.:down?92.:55.;
   if(d2>=range2||d2<.0005)continue;
   vec3 L=d*inversesqrt(d2);
   float cone=down?mix(.049,1.,smoothstep(-.16,.55,L.y)):mix(.59,1.,smoothstep(-.7,.35,L.y));
   float gain=lamp.w*cone*sq(1.-d2/range2)/(1.15+.46*d2+1.1*spread*spread);
   gain*=street?3.31:multi?1.69+skyState.w*1.41:1.43+skyState.w*.78;
   float cosine=max(0.,dot(n,L));
   gain*=smoothstep(-.29,.035,dot(normalV,L));
   if(gain<.002)continue;
   float radius=lampShape[j/2].w;
   vec2 fall=lampShadow(j/2,world,normalV);
   float vis=fall.y<1.?fixtureVisibility(world,normalV,fixture,radius):1.;
   vis=mix(vis,.045+.955*fall.x,fall.y);
   float focus=d2/(d2+1.42*radius*radius);
   float exponent=mix(7.,mix(76.,14.,roughness),focus);
   float glint=pow(max(dot(L,reflection),0.),exponent)*focus;
   // Warm diffuse light, plus the visible source reflected in panes,
   // wet paving and polished fittings. Both lobes share the same blocker.
   vec3 flux=ink.rgb*ink.rgb*gain*vis;
   vec3 pool=dye*((multi?.138:.066)*ao+.78*cosine)*(1.-.47*metal);
   float gloss=(.047+.46*metal+.72*window+.81*wetFilm)*glint;
   c+=flux*(pool+gloss)*(1.-smoothstep(30.,37.,dist));
   continue;
  }
  float range2=ink.w>1.5?168.:ink.w>.5?70.:36.;
  if(d2>=range2)continue;
  // An opaque face cannot receive direct illumination from a source
  // entirely behind its plane. Keep transmission and soft area edges.
  if(wideData.w>.5 && material!=5 && dot(normalV,lamp.xyz-world)<-dot(abs(normalV),halfSize)-.04)continue;
  vec3 L=d*inversesqrt(max(.001,d2));
  vec3 energy=ink.rgb*ink.rgb*lamp.w*(1.+skyState.w*3.2)*sq(1.-d2/range2)/(.63+.47*d2);
  energy*=mix(1.,smoothstep(-.23,.37,L.y),clamp(ink.w,0.,1.)); energy*=mix(.72,1.,clamp(sqrt(d2)/6.,0.,1.)); // penumbra softening near fixture
  // A broad fitting softens its own highlight and casts from the same
  // point as its diffuse light, including at a newly exposed doorway.
  float focus=1.;
  if(wideData.w>.5){
   float radius=lampShape[j/2].w;
   if(max(energy.r,max(energy.g,energy.b))<.0012)continue;
   vec2 fall=lampShadow(j/2,world,normalV);
   float vis=fall.y<1.?areaVisibility(world,normalV,fixture,radius):1.;
   energy*=mix(vis,.045+.955*fall.x,fall.y);
   focus=clamp(d2/(d2+1.8*radius*radius),.36,1.);
  }
  if(ink.w>.5)energy*=mix(vec3(1.),vec3(1.49,1.032,.746),skyState.w);
  c+=energy*(dye*(.16+.94*max(dot(n,L),0.))+
             (.16+.55*window+metal+1.43*wetFilm)*focus*pow(max(dot(L,reflection),0.),33.*focus));
 }
 // Diffuse spill from intact glazing in this camera's near pass. Lost
 // panes leave the light list on the same frame as their physical cut.
 if(dist<64.&&skyState.w>.015)for(int j=0;j<4;j++){
  vec4 emitter=shopWindows[j];
  if(emitter.w<=.0)break;
  vec3 delta=emitter.xyz+(wideData.w>.5?vec3(0.):vec3(sin(float(j)*1.7)*1.2,0.,cos(float(j)*1.7)*1.2))-world; // rect area-light representative point
  float sqr=dot(delta,delta);
  if(sqr>=210.)continue;
  vec3 L=delta*inversesqrt(max(.001,sqr));
  float fade=sq(1.-sqr/210.)/(1.+sqr*.32);
  vec3 spill=vec3(1.,.47,.188)*emitter.w*(.25+skyState.w)*1.35*fade;
  if(wideData.w>.5)spill*=areaVisibility(world,normalV,emitter.xyz,1.08);
  c+=spill*(dye*(.22+.78*max(dot(n,L),0.))+.45*wetFilm*pow(max(0.,dot(L,reflection)),16.));
 }
 for(int j=0;j<int(wideData.z);j++){
  vec3 d=flashes[j].xyz-world;
  float d2=dot(d,d);
  // A blast lights the whole street for a moment.
  if(flashes[j].w<0.){
   if(d2>=3600.)continue;
   vec3 l=d*inversesqrt(max(d2,.005));
   float glow=-flashes[j].w*sq(1.-d2/3600.)/(16.+d2);vec3 flux=vec3(1.,.58,.27)*(glow/(1.+.16*glow));
   c+=flux*(dye*(.10+.90*max(0.,dot(n,l)))+(.10+.5*metal+.5*window+wetFilm)*pow(max(0.,dot(reflection,l)),26.));
   continue;
  }
  if(d2<81.){
   vec3 flux=vec3(1.,.48,.185)*flashes[j].w*sq(1.-d2/81.)/(1.+d2);
   vec3 l=d*inversesqrt(max(d2,.005));
   c+=flux*(dye*(.14+.87*max(0.,dot(n,l)))+(.31+metal+.5*window+wetFilm)*pow(max(0.,dot(reflection,l)),26.));
  }
 }
 outColour=vec4(haze(c,v,dist),alpha);
}
)LONDON";

// The same tessellation, wind phase and distance fades are evaluated in
// the colour and sun passes. Source clumps remain the unit of visibility.
constexpr char plantVS[]=R"LONDON(
#ifdef CROWN
layout(location=0) in vec3 place;
layout(location=1) in vec3 halfSize;
layout(location=2) in uvec2 ink;
layout(location=3) in vec2 orientation;
#else
layout(location=0) in vec4 root;
layout(location=1) in vec2 species;
#endif
out vec3 pigment;
out vec3 point;
out vec2 uv;
flat out float twig;
void main(){
 twig=0.;
 #ifdef CROWN
 const int order[6]=int[6](0,1,2,2,1,3);
 int k=order[gl_VertexID%6],i=gl_VertexID/6;
 uv=vec2(k&1,k>>1)*2.-1.;
 float seed=float(ink.y)*.0017;
 float dist=distance(eye,place);
 float fade=i<3?1.:i<6?1.-smoothstep(41.,57.,dist):1.-smoothstep(18.,25.,dist);
 vec2 key=vec2(seed,i);
 float a=hash(key),b=hash(key+26.21),c=hash(key+8.21);
 twig=floor(97.*c);
 float angle=2.39996*float(i)+seed;
 vec2 radial=vec2(cos(angle),sin(angle));
 float width=i==0?1.:i<3?.83:i<6?.60:.43;
 float cant=(b-.5)*1.67;
 vec3 offset=vec3(0.);
 offset.xz=radial*((i==0?0.:i<3?.41:.79)+uv.x*width);
 offset.xz+=vec2(radial.y,-radial.x)*(uv.y*width*cos(cant)*.71);
 offset.y=(i<3?.32:1.12)*(a-.5)+uv.y*width*(1.15+1.7*sin(cant));
 offset*=halfSize*fade;
 vec2 co=cos(orientation),si=sin(orientation);
 offset.xy=mat2(co.y,si.y,-si.y,co.y)*offset.xy;
 offset.xz=mat2(co.x,-si.x,si.x,co.x)*offset.xz;
 float wind=sin(seconds*1.31+dot(place.xz,vec2(.18,.27))+seed);
 offset.xz+=vec2(.024,-.011)*wind*(uv.x+.85)*fade*(1.-smoothstep(21.,66.,dist));
 point=place+offset;
 pigment=linearPaint(rgb(ink.x))*(.74+.47*c+.12*uv.x+.085*uv.y+.10*offset.y);
 #else
 // Two body triangles and a tapered tip. Last three blades carry
 // additional four-petal heads on the flowering landscape variants.
 const int order[9]=int[9](0,1,2,2,1,3,2,3,4);
 int k=order[gl_VertexID%9],i=gl_VertexID/9;
 float dist=distance(eye,root.xyz);
 float fade=1.-(i<8?smoothstep(48.,74.,dist):i<23?smoothstep(34.,51.,dist):smoothstep(15.,26.,dist));
 bool flower=i>=49&&species.y>=2.5&&species.y<5.5;
 vec2 key=vec2(species.x*47.,float(flower?48:i));
 float a=hash(key+7.),b=hash(key+12.),c=hash(key+39.);
 float angle=species.x*6.2831853+key.y*2.39996;
 vec2 radial=vec2(cos(angle),sin(angle));
 float lengthScale=.63+.96*root.w;
 float tip=flower?1.:k<2?0.:k==4?1.:.55;
 float bend=tip*tip;
 float side=k==4?0.:(k&1)==0?-1.:1.;
 float gust=.76+.41*sin(1.94*seconds+.67*root.x+.42*root.z)+.24*cos(4.4*seconds+root.z+angle);
 float stem=key.y==48.&&species.y>=2.5?1.1:.45+.56*b;
 float width=(.007+.009*c)*(i<8?1.35:1.)*(1.-.42*tip)*side*lengthScale;
#ifdef ROOF_AT
 bool lawn=species.y<5.5;
 vec2 reach=radial*(lawn?.03+.39*sqrt(a):lengthScale*(.025+.165*a));
 float fan=angle+(lawn?4.*b:0.);reach+=vec2(cos(fan),sin(fan))*root.w*(.05+.49*c)*bend*fade;
 if(lawn){stem*=.62+.5*c;width*=.80;}
#else
 vec2 reach=radial*(lengthScale*(.025+.165*a)+root.w*(.05+.49*c)*bend*fade);
#endif
 reach+=windState.xy*.42*bend*gust*.049*root.w*fade;
 vec2 tangent=vec2(radial.y,-radial.x)*(width*fade);
 point=root.xyz+vec3(reach.x+tangent.x,tip*root.w*fade*stem,reach.y+tangent.y);
 vec3 base=mix(vec3(.077,.139,.028),vec3(.181,.238,.067),species.x);
 vec3 light=mix(vec3(.198,.361,.062),vec3(.443,.462,.142),species.x);
 pigment=mix(base,light,tip*.89)*(.62+.47*c);
 if(species.y>5.5){ // standing corn, barley and rape
  bool rape=species.y>7.5;
  vec3 stalk=rape?vec3(.16,.25,.07):species.y>6.5?vec3(.42,.38,.17):vec3(.47,.33,.12);
  vec3 ear=rape?vec3(.74,.62,.09):species.y>6.5?vec3(.66,.60,.31):vec3(.74,.53,.21);
  pigment=mix(stalk,ear,rape?smoothstep(.58,.98,tip)*(.72+.28*fract(root.w*37.)):smoothstep(.3,.95,tip))*(.7+.42*c);
 }
 if(flower){
  float turn=angle+float(i)*2.0944;
  vec2 axis=vec2(cos(turn),sin(turn));
  float w=.039*fade*lengthScale;
  float u=k<2?-.15:k==4?1.:.52;
  point.xz+=w*(axis*u+vec2(axis.y,-axis.x)*side*.49);
  point.y+=w*(.06+.43*u);
  pigment=species.y<3.5?vec3(.94,.87,.61):species.y<4.5?vec3(.891,.532,.041):vec3(.391,.224,.487);
 }
 uv=vec2(side,tip);
 #endif
 #ifdef SUN_PASS
 gl_Position=casterSpace(point);
 #else
 gl_Position=camera(point);
 #endif
}
)LONDON";
constexpr char plantFS[]=R"LONDON(
in vec3 point;
in vec3 pigment;
in vec2 uv;
flat in float twig;
out vec4 outColour;
void main(){
 #ifdef CROWN
 // Clusters with an irregular elliptical silhouette, a tapered midrib
 // and small serrations. Shadow pass uses the identical contour.
 float pair=abs(fract(uv.x*3.5+.06*sign(uv.y))-.5);
 float outline=dot(uv,uv)+.39*pair-.09*uv.x;
 if(outline>1.)discard;
 // Close to, each spray resolves into separate leaves on a twig. Further
 // off they merge back into the same outline, so the crown never thins.
 float reach=distance(eye,point),leafy=1.-smoothstep(13.,34.,reach);
 vec2 g=uv*vec2(3.1,3.7)+vec2(twig,.37*twig);
 g.x+=.5*mod(floor(g.y),2.);
 vec2 cell=floor(g),q=fract(g)-.5;
 float spin=(hash(cell+twig)-.5)*2.1+.6*sign(uv.y);
 q=mat2(cos(spin),-sin(spin),sin(spin),cos(spin))*q;
 float blade=abs(q.y)-.40*(1.-pow(abs(q.x)*1.72,2.2))+.030*abs(fract(q.x*11.)-.5);
 float stalk=abs(uv.y)-.05;
 if(leafy>0.&&min(blade,stalk)>mix(.62,.0,leafy))discard;
 #endif
 #ifndef SUN_PASS
 vec3 v=eye-point;
 float d=max(.01,length(v));v/=d;
 vec3 n=vec3(0,1,0);
 float shade=lightAt(point,n,sun.y);
 vec3 dye=pigment;
 #ifdef CROWN
 float detail=1.-smoothstep(16.,48.,d);
 float vein=smoothstep(.0,.12,abs(uv.y));
 dye*=1.-detail*(.29*(1.-vein)+.3*pair);
 dye*=mix(.91,1.21,outline);
 dye*=mix(1.,(.78+.44*hash(cell+3.))*(1.-.30*(1.-smoothstep(.0,.055,abs(q.y)))),leafy);
 dye=mix(dye,dye*vec3(1.22,1.05,.72),leafy*smoothstep(.72,.98,hash(cell+9.)));
 #else
 dye*=1.-.21*abs(uv.x);
 #endif
 float through=sq(max(0.,dot(-v,sun)));
 vec3 light=skyLight()*vec3(.32,.409,.55)+sunlight()*shade*(.14+.13*sun.y+.12*through);
#ifdef ROOF_AT
 #ifdef CROWN
 // Each spray faces its own way, and the sun shines through thin leaves.
 vec3 face=normalize(cross(dFdx(point),dFdy(point)));if(dot(face,v)<0.)face=-face;
 float facing=dot(face,sun),lit=max(0.,facing),behind=max(0.,-facing);
 float near=1.-smoothstep(60.,190.,d);
 vec3 glow=vec3(1.32,1.18,.52)*(.20*behind+.34*through);
 light=skyLight()*vec3(.27,.355,.47)*(.74+.42*max(0.,face.y)+.10*uv.y)+sunlight()*shade*mix(vec3(.255),vec3(.07+.30*lit)+glow,near);
 #else
 light=skyLight()*vec3(.24,.31,.40)*(.45+.75*uv.y)+sunlight()*shade*(vec3(.10+.12*uv.y)+vec3(1.25,1.12,.5)*(.05+.30*through)*uv.y);
 #endif
#endif
 // Street and garden lamps reach leaves and grass as well.
 if(d<37.)for(int j=0;j<32;j+=2){
  vec4 lamp=lamps[j];if(lamp.w==0.)break;
  vec3 ray=lamp.xyz-point;float d2=dot(ray,ray);
  float range2=lamps[j+1].w>1.5?168.:lamps[j+1].w>.5?70.:36.;
  if(d2>=range2)continue;
  float gain=lamp.w*(1.+skyState.w*3.2)*sq(1.-d2/range2)/(.8+.47*d2);
  if(gain<.002)continue;
  vec2 fall=lampShadow(j/2,point,vec3(0.,1.,0.));
  light+=lamps[j+1].rgb*lamps[j+1].rgb*gain*mix(.45,.08+.92*fall.x,fall.y)*(.42+.4*abs(ray.y)*inversesqrt(max(.01,d2)));
 }
 for(int j=0;j<int(wideData.z);j++)if(flashes[j].w<0.){
  vec3 ray=flashes[j].xyz-point;float d2=dot(ray,ray);
  if(d2<3600.){float glow=-flashes[j].w*sq(1.-d2/3600.)/(16.+d2);light+=vec3(1.,.60,.34)*(glow/(1.+.45*glow))*.42;}
 }
 outColour=vec4(haze(dye*light,v,d),1.);
 #endif
}
)LONDON";

constexpr char screenVS[]=R"LONDON(
out vec2 coord;
void main(){
 coord=vec2((gl_VertexID<<1)&2,gl_VertexID&2);
 gl_Position=vec4(coord*2.-1.,0.,1.);
}
)LONDON";
constexpr char skyFS[]=R"LONDON(
layout(early_fragment_tests) in;
in vec2 coord;
out vec4 outColour;
#ifdef ROOF_AT
const bool OLD_SKY=false;
#else
const bool OLD_SKY=true;
#endif
float luma0(vec3 c){return min(1.,dot(c,vec3(.3,.6,.1)));}
float field(vec2 p){
 mat2 m=mat2(1.57,1.25,-1.25,1.57);
 float d=.50*noise(p);
 p=m*p;d+=.25*noise(p);
 p=m*p;d+=.138*noise(p);
 p=m*p;d+=.076*noise(p);
 p=m*p;d+=.036*noise(p);
 return d;
}
void main(){
 vec2 q=coord*2.-1.;
 vec3 ray=normalize(aim+camX*q.x*tanX+camY*q.y*tanY);
 float s=clamp(dot(ray,sun),0.,1.);
 vec3 sky=air(ray)+.32*sunlight()*(.09*pow(s,6.)+.27*pow(s,47.)+.7*pow(s,260.));
 sky+=mix(vec3(.91,1.04,1.42),vec3(4.3,3.8,2.7),skyState.z)*smoothstep(.99987,.99996,s);
#ifdef ROOF_AT
 if(ray.y>.004&&(int(quality2.w)&1)==0){
  const float R=52000.;
  float hang=R*ray.y;
  vec2 drift=seconds*vec2(-8.1,2.8);
  float cirrus=(sqrt(hang*hang+2.*R*6500.)-hang);vec2 hp=(eye.xz+ray.xz*cirrus+drift*1.6)*.00011;
  float veil=field(hp*vec2(1.,1.9)+.5*noise(hp*1.7));
  float fadeIn=smoothstep(.004,.10,ray.y);
  sky+=vec3(.20,.215,.23)*skyLight()*fadeIn*smoothstep(.50,.86,veil)*.5;
  float t0=sqrt(hang*hang+2.*R*1450.)-hang,t1=sqrt(hang*hang+2.*R*1880.)-hang;
  float jitter=fract(52.9829189*fract(dot(gl_FragCoord.xy,vec2(.06711056,.00583715))));
  float clearness=1.;vec3 sum=vec3(0.);
  int steps=quality.x<.5?4:quality.x<1.5?7:quality.x<2.5?10:18;float gap=1./float(steps);
  vec2 sunward=sun.xz/max(.28,sun.y)*150.;
  for(int i=0;i<steps&&clearness>.03;i++){
   float h=(float(i)+jitter)*gap;vec2 q=eye.xz+ray.xz*mix(t0,t1,h)+drift;
   // Big heaps, each crowned with smaller ones.
   float base=noise(q*.00042+3.)*.60+noise(q*.00103+17.)*.40;
   float need=CLOUD_NEED-.27*weatherState.y-.20*weatherState.z+.26*h*h+.10*smoothstep(.22,0.,h);
   float d=base-need;if(d<-.11)continue;
   float puff=noise(q*.0037+vec2(0.,h*3.1))*.55+noise(q*.0091+vec2(h*5.7,0.))*.28+noise(q*.023+h*9.)*.17;
   d+=(puff-.52)*(.17+.10*h);if(d<=0.)continue;
   float thick=smoothstep(0.,.085,d);
   float over=noise((q+sunward)*.00042+3.)*.60+noise((q+sunward)*.00103+17.)*.40-need-.05;
   float shadeIn=exp(-max(0.,over+.55*d)*(9.-5.*h));
   float powder=.62+.38*smoothstep(0.,.6,h+.4*puff);
   vec3 tone=mix(vec3(.290,.365,.470),vec3(1.36,1.29,1.20),shadeIn*powder);
   tone+=vec3(1.5,1.18,.68)*pow(s,14.)*(1.-thick)*.8;
   float a=thick*.84;sum+=clearness*a*tone;clearness*=1.-a;
  }
  float amount=(1.-clearness);
  vec3 cloud=sum/max(.001,amount);
  cloud*=mix(vec3(.035,.059,.104),mix(vec3(1.,.587,.423),vec3(1.),skyState.y),skyState.z);
  cloud=mix(cloud,skyLight()*vec3(.307,.37,.429)*(.72+.5*luma0(cloud)),min(1.,weatherState.y*.62+weatherState.z*.6));
  cloud=mix(air(ray),cloud,smoothstep(.0,.20,ray.y+.04)*.93);
  sky=mix(sky,cloud,amount*fadeIn);
 }
#endif
 if(OLD_SKY&&ray.y>.066){
  vec2 p=(eye.xz+ray.xz*(1930.-eye.y)/max(.063,ray.y)+seconds*vec2(-8.1,2.8))*.0016;
  // Advect broken cumulus and higher streaks at separate rates. Sampling
  // along the light vector grades thin edges and dense self-shadowed cores.
  vec2 uv=p*.57+.11*field(p*.48);
  float d=field(uv);
  float high=noise(p*vec2(.29,1.64)+vec2(.034,-.01)*seconds);
  float horizon=smoothstep(.066,.185,ray.y);
  float cover=smoothstep(.451,.632,d+.292*weatherState.y)*horizon;
  float nearSun=field(uv+sun.xz*.176);
  float farSun=noise(uv+sun.xz*.41);
  float density=smoothstep(.41,.74,.77*d+.23*nearSun);
  float rim=max(0.,d-nearSun);
  float edge=clamp(.63+2.6*rim-.48*density+.65*(d-farSun),0.,1.);
  vec3 cloud=mix(vec3(.206,.296,.41),vec3(1.49,1.38,1.23),edge);
  cloud+=vec3(.94,.74,.41)*pow(s,17.)*(.23+rim*3.);
  cloud*=mix(vec3(.035,.059,.104),mix(vec3(1.,.587,.423),vec3(1.),skyState.y),skyState.z);
  cloud=mix(cloud,skyLight()*vec3(.307,.37,.429),weatherState.y*.62);
  sky+=vec3(.21,.227,.244)*skyLight()*horizon*smoothstep(.46,.88,high)*.42;
  sky=mix(sky,cloud,cover*.945);
 }
 // A distant, atmospheric skyline beyond the playable field. Cylinders
 // around the district give the two layers real parallax when driving.
 if(HAVEN_Z<1e8&&wideData.w>.5&&ray.y<.31&&ray.y>-.004&&eye.y<126.){
  vec2 at=eye.xz-vec2(0.,5376.);
  vec2 dir=normalize(ray.xz);
  float b=dot(at,dir);
  for(int i=0;i<2;i++){
   float ring=i==0?1720.:1060.;
   float t=-b+sqrt(max(0.,b*b+ring*ring-dot(at,at)));
   if(t<10.)continue;
   vec2 place=at+dir*t;
   float col=(atan(place.x,place.y)*.15915494+.5)*(i==0?336.:308.);
   vec2 id=vec2(floor(col),float(i)*14.);
   float seed=hash(id+4.91),u=fract(col);
   float mass=noise(id*vec2(.151,1.)+12.14);
   float h=round((i==0?23.+mass*53.+pow(seed,5.)*117.:9.+mass*16.+pow(seed,7.)*35.)/3.)*3.;
   float y=eye.y+t*ray.y/max(.15,length(ray.xz));
   if(y>h+16.)continue;
   float ledge=h-2.*step(.34,abs(u-.5))+step(abs(u-.57),.115)*2.;
   if(i==0&&seed>.914)ledge=h*(1.-.37*abs(2.*u-1.))+step(abs(u-.5),.025)*12.;
   if(i==1&&seed<.719)ledge-=abs(2.*u-1.)*4.-5.*step(abs(u-.27),.047);
   float edge=max(.38,.63*t*pixel.y*tanY);
   float silhouette=(1.-smoothstep(ledge-edge,ledge+edge,y))*smoothstep(.0,4.,y);
   float grid=floor(u*7.)+17.*floor(y*.33);
   float glow=step(.82,hash(id+grid))*skyState.w;
   float side=.39+.38*step(.26,u)+.2*seed;
   vec3 tone=mix(vec3(.093,.103,.128),vec3(.14,.091,.058),float(i))*side*skyLight();
   tone+=vec3(.53,.268,.097)*glow*min(.71,1.35/edge);
   float strength=(i==0?.32:.56)*(1.-smoothstep(55.,126.,eye.y))*(1.-smoothstep(645.,845.,length(at)));
   sky=mix(sky,tone,silhouette*strength);
  }
 }
 // One point without a value would spread through the glow into a black square.
 if(any(isnan(sky))||any(isinf(sky)))sky=air(ray);
 outColour=vec4(sky,1.);
}
)LONDON";
constexpr char seaVS[]=R"LONDON(
out vec3 world;
layout(location=75) uniform vec3 bilgeAxes[120];
layout(location=195) uniform vec3 poolData;
layout(location=226) uniform vec3 lip;
layout(location=227) uniform vec3 jetVelocity;
layout(location=241) uniform vec3 jetHead;
out vec2 jetUV;
layout(location=49) uniform uint wakeCount;
layout(location=50) uniform vec3 wakeData[18];
#ifdef MAP_SEA
layout(binding=13) uniform sampler2D seaMap;
layout(location=245) uniform vec3 seaLow;
layout(location=246) uniform vec3 seaSize;
#endif
void main(){
 const int order[6]=int[6](0,2,1,1,2,3);
 int id=gl_VertexID/6,k=order[gl_VertexID%6];
 jetUV=vec2(0.);
 if(poolData.x<0.){
  // Three sheets follow the same pressure-driven arc as the spray.
  float u=float(id%16+(k>>1))/16.,t=poolData.y*u;
  float s=float(k&1)*2.-1.;
  vec3 v=normalize(jetVelocity-vec3(0.,9.81*t,0.));
  vec3 side=normalize(vec3(-v.z,0.,v.x)+vec3(.0001,0.,0.));
  vec3 up=cross(side,v);
  if(id==48){
   // Wet face at the sill between the upstream surface and the jet.
   world=lip+side*s*max(poolData.z,jetHead.z)*.52;
   world.y=mix(jetHead.x,jetHead.y,float(k>>1));
   jetUV=vec2(s,float(k>>1)*.14-(jetHead.z>0.?1.:0.));
   gl_Position=camera(world);
   return;
  }
  float layer=float(id/16)-1.;
  float phase=t*13.-seconds*13.+lip.x;
  vec3 centre=lip+t*jetVelocity-vec3(0.,4.905*t*t,0.);
  float width=poolData.z*(.54+.16*u+.06*sin(phase));
  world=centre+width*(side*(s+.085*sin(phase*1.71))+
        up*(layer*.28+.11*cos(phase)+.15*layer*s));
  jetUV=vec2(s,t+layer*.018);
  gl_Position=camera(world);
  return;
 }
 if(poolData.x>0.){
  vec2 centre=bilgeAxes[(int(poolData.x)-1)*4].xz;
  vec2 p=centre+(vec2(k&1,k>>1)*2.-1.)*poolData.z;
  world=vec3(p.x,poolData.y,p.y);
  gl_Position=camera(world);
  return;
 }
 vec2 q=vec2(id%128+(k&1),id/128+(k>>1))/64.-1.;
 vec2 offset=q*(65.+185.*q*q+16384.*pow(abs(q),vec2(16.)));
 vec2 p=eye.xz+offset;
 float swell=.093*sin(dot(p,vec2(.56,.24))+seconds*1.99)+.063*sin(dot(p,vec2(-.22,.59))+seconds*2.61);
 // Long waves carry actual displacement. Leave the fine broken water
 // to the fragment pass and taper before the mesh becomes too coarse.
 float dist=length(offset),lift=0.;
 if(dist<88.)for(int i=0;i<int(wakeCount)*3;i+=3){
  vec3 hull=wakeData[i],run=wakeData[i+1],water=wakeData[i+2];
  vec2 d=p-hull.xy;
  if(dot(d,d)>water.z*water.z)continue;
  float x=dot(d,run.xy),halfL=hull.z,w=run.z;
  float travel=max(0.,-x-halfL),span=water.z-halfL;
  float lateral=abs(dot(d,vec2(-run.y,run.x))-water.y*travel*travel/span);
  float bow=halfL-x;
  float edge=lateral-w*(.54+.49*smoothstep(0.,halfL*.36,bow))-.32*travel;
  float ridge=edge/(1.2+w*.16+.04*travel);
  if(abs(ridge)>2.)continue;
  float fade=smoothstep(-1.,halfL*.26,bow)*(1.-smoothstep(.2*span,span,travel));
  lift+=water.x*fade*cos(2.7*ridge)*(1.-smoothstep(0.,2.,abs(ridge)));
 }
 swell+=.102*clamp(lift,-1.,1.)*smoothstep(.8,3.2,dist)*(1.-smoothstep(32.,88.,dist));
 world=vec3(p.x,wideData.w>.5&&eye.z>BELL_Z&&eye.z<HAVEN_Z?-.275:(eye.z>HAVEN_Z?-1.19:-4.)+swell*(1.-smoothstep(32.,105.,dist)),p.y);
#ifdef MAP_SEA
 vec2 on=(p-seaLow.xy)/seaSize.xy;
 bool wetHere=textureLod(seaMap,on,0.).r>0.||(on==clamp(on,0.,1.));
 world=vec3(p.x,wetHere?-4.+swell*(1.-smoothstep(32.,105.,dist)):-.275,p.y);
#endif
 gl_Position=camera(world);
}
)LONDON";
constexpr char seaFS[]=R"LONDON(
#ifdef MAP_SEA
layout(binding=13) uniform sampler2D seaMap;
layout(location=245) uniform vec3 seaLow;
layout(location=246) uniform vec3 seaSize;
#endif
in vec3 world;
out vec4 outColour;
layout(location=32) uniform uint bilgeCount;
layout(location=195) uniform vec3 poolData;
layout(location=196) uniform vec3 hullForm[30];
// Ships drawn in Studio: half their width at 32 places along, at the keel, a
// middle height and the deck.
layout(location=250) uniform vec3 hullRib[256];
layout(location=506) uniform vec3 hullRise[8];
layout(location=514) uniform vec3 hullSpan[8];
in vec2 jetUV;
layout(location=228) uniform uint impactCount;
layout(location=229) uniform vec3 splashSite[12];
layout(location=75) uniform vec3 bilgeAxes[120];
// Per-eye nearest six wakes and both swimmers. Coordinates are in metres
// so water effects stay attached to the scene during camera movement.
layout(location=49) uniform uint wakeCount;
layout(location=50) uniform vec3 wakeData[18];
layout(location=68) uniform uint swimmerCount;
layout(location=69) uniform vec3 swimmerData[6];
#ifdef MAP_SEA
// How a sheet of ripples leans at this spot.
vec2 lean(vec2 p){
 float a=noise(p-vec2(.21,0.)),b=noise(p+vec2(.21,0.)),c=noise(p-vec2(0.,.21)),d=noise(p+vec2(0.,.21));
 return vec2(b-a,d-c);
}
#endif
float band(float offset,float width){
 return 1.-smoothstep(.16*width,width,abs(offset));
}
float disturbances(vec2 p,float t,inout vec2 slope){
 float aeration=0.;
 for(int i=0;i<int(wakeCount)*3;i+=3){
  vec3 hull=wakeData[i],run=wakeData[i+1],water=wakeData[i+2];
  vec2 d=p-hull.xy;
  if(dot(d,d)>water.z*water.z)continue;
  vec2 f=run.xy,r=vec2(-f.y,f.x);
  float x=dot(d,f),halfL=hull.z,w=run.z,drive=water.x;
  float aft=-x-halfL,travel=max(aft,0.);
  float span=water.z-halfL;
  float y=dot(d,r)-water.y*travel*travel/span;
  float lateral=abs(y),side=sign(y);
  if(x>halfL+2.||lateral>w*1.55+travel*.55+3.)continue;
  // Bow shoulder rolls off the hull, two divergent ridges continue
  // down either side of a narrower, turbulent propeller race.
  float bow=halfL-x;
  float shoulder=w*(.54+.49*smoothstep(0.,halfL*.36,bow));
  float edge=lateral-shoulder-.32*travel;
  float envelope=smoothstep(-1.,halfL*.26,bow)*(1.-smoothstep(.2*span,span,travel));
  float breadth=.29+w*.145+.042*travel;
  float ridge=band(edge,breadth)+.39*band(edge-breadth*2.,breadth);
  float jet=smoothstep(-.9,.8,aft)*band(y,.53*w+.168*travel+.32);
  float strength=envelope*drive;
  if((ridge+jet)*strength<.004)continue;
  vec2 flow=vec2(lateral*1.6,(x+t*(1.35+2.3*drive))*.74);
  float churn=noise(flow)*.58+noise(flow*3.6)*.42;
  float cut=sin(edge*4./breadth+churn*2.);
  slope+=strength*(r*side*ridge*.23*cut+f*(jet*.39*(churn-.5)+ridge*.068*cut));
  aeration=max(aeration,strength*(.79*ridge+.76*jet)*smoothstep(.24,.68,churn));
 }
 for(int i=0;i<int(swimmerCount)*3;i+=3){
  vec3 swimmer=swimmerData[i],entry=swimmerData[i+1],swim=swimmerData[i+2];
  vec2 d=p-swimmer.xy;
  float q=length(d);
  if(q>9.)continue;
  vec2 delta=p-entry.xy;
  float radial=length(delta),age=entry.z;
  float ring=radial-.24-age*1.77;
  float impact=swimmer.z*(1.-smoothstep(.16,1.86,age));
  float crest=band(ring,.22)+.56*band(ring+.44,.16);
  slope+=delta/max(radial,.03)*impact*crest*.32*sin(ring*14.);
  float trail=-dot(d,swim.xy);
  float line=abs(dot(d,vec2(-swim.y,swim.x)))-.27-.36*trail;
  float arms=band(line,.16+.11*max(0.,trail))*smoothstep(-.64,.16,trail)*(1.-smoothstep(.1,3.2,trail));
  float stroke=sin(q*13.-t*6.);
  slope+=d/max(.04,q)*stroke*(.047*band(q,1.7)+.17*arms*swim.z);
  aeration=max(aeration,(impact*crest+.58*swim.z*arms)*(.38+.62*noise(p*7.+t)));
 }
 return min(1.,aeration);
}
// One horizontal free surface per hold. Clip with the same heeled
// planes as the sea exclusion, including the curved bow and counter.
bool inHold(int j,out vec3 gap,out vec2 local){
 vec3 v=world-bilgeAxes[j];
 vec3 x=bilgeAxes[j+1],y=bilgeAxes[j+2],z=bilgeAxes[j+3];
 vec3 p=vec3(dot(v,x),dot(v,y),dot(v,z));
 if(any(greaterThan(abs(p),vec3(1.))))return false;
 vec3 halfSize=inversesqrt(vec3(dot(x,x),dot(y,y),dot(z,z)));
 gap=(1.-abs(p))*halfSize;
 vec3 form=hullForm[j/4];
 local=form.xy+p.xz*halfSize.xz;
 if(form.z>0.){
  float w;
  if(form.z>3.5){
   int k=clamp(int(form.z+.5)-4,0,7);vec3 rise=hullRise[k],span=hullSpan[k];
   float at=clamp((local.x/span.x+1.)*15.5,0.,30.999);int i=int(at);
   vec3 rib=mix(hullRib[k*32+i],hullRib[k*32+i+1],at-float(i));
   float up=mix(span.y,span.z,p.y*.5+.5);
   w=up<rise.y?mix(rib.x,rib.y,clamp((up-rise.x)/max(.01,rise.y-rise.x),0.,1.)):mix(rib.y,rib.z,clamp((up-rise.y)/max(.01,rise.z-rise.y),0.,1.));
  }else if(form.z==3.){
   float f=max(0.,(local.x-41.)/30.),a=max(0.,(-local.x-51.)/20.);
   w=11.88-11.39*f*f-9.69*a*a*a;
  }else{
   bool cargo=form.z==2.;
   float u=local.x/(cargo?60.:71.);
   float f=max(0.,cargo?(u-.627)/.373:(u-.602)/.398);
   float a=max(0.,(-u-.795)/.205);
   w=(cargo?9.91:11.90)*(1.-.969*f*f-(cargo?.27:.57)*a*a*a);
  }
  gap.z=min(gap.z,w-abs(local.y));
  if(gap.z<0.)return false;
 }
 return true;
}
void main(){
 if(poolData.x<0.){
  float u=jetUV.y/max(.01,poolData.y);
  vec2 uv=vec2(jetUV.x*4.,(jetUV.y-seconds)*7.);
  float eddy=noise(uv+noise(uv.yx*2.));
  float fizz=noise(uv*vec2(6.,3.7)+eddy);
  if(jetUV.y<-.5){
   // A pressure jet contracts after leaving the wider flooded aperture.
   vec3 mouth=mix(vec3(.026,.091,.118),vec3(.38,.68,.69),eddy*fizz);
   outColour=vec4(mouth,.99);
   return;
  }
  float fringe=abs(jetUV.x)+.4*(eddy-.5);
  float opacity=(1.-smoothstep(.48,1.,fringe))*(.48+.44*fizz);
  opacity*=1.-smoothstep(.77,1.1,u+.15*(fizz-.5));
  if(opacity<.025)discard;
  float foam=smoothstep(.43,.97,eddy*.51+fizz*.45+u*.16);
  vec3 c=mix(vec3(.033,.136,.155),vec3(.72,.89,.88),foam);
  outColour=vec4(c,opacity);
  return;
 }
 vec3 gap;vec2 local;
 if(poolData.x>0.){
  if(!inHold(4*(int(poolData.x)-1),gap,local))discard;
  vec3 view=normalize(eye-world);
  float t=seconds;
  vec2 p=local*vec2(1.5,2.2);
  vec2 drift=vec2(t*.57,-t*.41);
  vec2 wave=vec2(noise(p+drift),noise(p.yx-drift))-.5;
  wave+=.44*(vec2(noise(4.3*p-drift),noise(3.8*p.yx+drift))-.5);
  float rim=min(gap.x,gap.z);
  wave+=.13*sin(p.yx*7.5+wave*6.+t*3.2);
  bool clean=fract(poolData.x)>.25;if(clean)wave*=.22;
  vec3 n=normalize(vec3(.36*wave.x,1.,.36*wave.y));
  vec3 refl=reflect(-view,n);
  if(clean){
   // A swimming pool: clear water, a slow net of light on it, a bright edge.
   float net=pow(1.-abs(noise(p*1.7+drift*.6)-noise(p.yx*1.9-drift*.5)),9.);
   float edge=1.-smoothstep(.0,.05,rim),fres=pow(1.-abs(dot(view,n)),4.);float day=1.-.62*skyState.w;
   vec3 k=vec3(.05,.36,.44)+vec3(.10,.17,.16)*net+vec3(.25,.31,.30)*edge;
   k=mix(k*day,vec3(.34,.50,.62)*day,.72*fres)+vec3(1.,.95,.86)*pow(max(0.,dot(refl,sun)),240.)*lightAt(world,n,dot(n,sun));
   outColour=vec4(k,clamp(.34+.5*fres+.22*net+.3*edge,0.,.95));return;
  }
  float glint=smoothstep(.90,1.,abs(dot(refl,normalize(vec3(.38,.73,.52)))));
  float grazing=pow(1.-abs(dot(view,n)),3.);
  float lace=smoothstep(.36,.74,noise(p*11.+drift)+.23*wave.y);
  float foam=(1.-smoothstep(.01,.18+.07*wave.x,rim))*lace;
  // Breaking water roils where the stream meets the rising pool.
  for(int i=0;i<int(impactCount);i++){
   vec3 delta=world-splashSite[i];
   if(abs(delta.y)>.11||dot(delta,delta)>2.)continue;
   float r=length(delta.xz)+.12*wave.x;
   float rings=.5+.5*sin(r*19.-seconds*10.);
   foam=max(foam,(1.-smoothstep(.09,1.12,r))*(.24+.46*lace+.27*rings));
  }
  vec3 c=mix(vec3(.009,.041,.045),vec3(.044,.146,.142),.52+wave.x*.51);
  c+=vec3(.20,.28,.31)*grazing+vec3(.34,.38,.35)*glint*glint;
  c+=vec3(.27,.49,.49)*pow(max(0.,dot(refl,sun)),90.)*lightAt(world,n,dot(n,sun));
  int j=4*(int(poolData.x)-1);vec3 up=bilgeAxes[j+2];
  float deep=(dot(world-bilgeAxes[j],up)+1.)*inversesqrt(dot(up,up))/max(.12,abs(dot(view,n)));
  float murk=1.-exp(-1.35*max(0.,deep));
  outColour=vec4(mix(c,vec3(.6,.78,.73),foam),max(foam*.8,clamp(.12+.84*murk+.15*grazing,0.,.97)));
  return;
 }
 for(int j=0;j<int(bilgeCount)*4;j+=4)if(inHold(j,gap,local))discard;
 vec3 view=eye-world;
 float dist=length(view);
 view/=max(dist,.00001);
 vec2 p=world.xz;
 // The river is defined by the cut banks. Keep subsurface stations dry.
 if(eye.z>HAVEN_Z&&abs(p.x)>(p.y<9290.?540.:240.)&&p.y<14355.)discard;
 float seaDeep=0.;bool dryLand=wideData.w>.5&&eye.z>BELL_Z&&eye.z<HAVEN_Z;
#ifdef MAP_SEA
 vec2 on=(p-seaLow.xy)/seaSize.xy;
 seaDeep=textureLod(seaMap,on,0.).r*63.75;dryLand=seaDeep<=0.;
 if(dryLand&&on==clamp(on,0.,1.))discard;
#endif
 if(dryLand){
  // Continue the field past the test boundary and fade into the atmospheric horizon.
  vec2 field=p*.008+vec2(.38,.56);
  vec2 width=min(fract(field),1.-fract(field));
  float hedge=1.-smoothstep(.004,.026,min(width.x,width.y));
  float lawn=noise(p*.053);
  vec3 crop=mix(vec3(.11,.17,.054),vec3(.225,.277,.107),.5*lawn+.5*hash(floor(field)));
  crop*=.9+.18*noise(p*.68)-hedge*.47;
  vec3 key=sunlight()*max(sun.y,0.)*.302+skyLight()*vec3(.393,.521,.682);
  outColour=vec4(haze(crop*key,view,dist),1.);
  return;
 }
 float t=seconds;
 vec2 wave=vec2(.057,.022)*cos(dot(p,vec2(.56,.24))+t*1.99)
            +vec2(-.019,.042)*cos(dot(p,vec2(-.22,.59))+t*2.61);
 vec2 q=p*vec2(.52,1.13)+t*vec2(.25,-.42);
#ifdef MAP_SEA
 // Wind ripples in four sizes, each gone before it is finer than a pixel,
 // and calmer and rougher patches where gusts come down.
 float gust=.55+.75*noise(p*.021+t*.03);vec2 warp=.7*(vec2(noise(p*.31+t*.07),noise(p*.27-t*.06))-.5);
 float grain=dist*pixel.y*tanY*2./max(.05,view.y);
 wave=wave*.62+gust*(
  .115*lean((p+warp)*vec2(.36,.52)+t*vec2(.31,-.22))*(1.-smoothstep(.5,2.6,grain))
  +.120*lean(vec2(.83*p.x+.55*p.y,.83*p.y-.55*p.x)*vec2(.95,1.5)+warp+t*vec2(-.52,.61))*(1.-smoothstep(.2,1.1,grain))
  +.095*lean(vec2(.62*p.x-.78*p.y,.62*p.y+.78*p.x)*vec2(2.6,3.9)+t*vec2(1.05,.72))*(1.-smoothstep(.08,.42,grain))
  +.055*lean(p*vec2(8.1,6.7)+t*vec2(-1.6,1.9))*(1.-smoothstep(.03,.15,grain)));
#else
 if(dist<250.)wave+=(vec2(noise(q),noise(q*.8+12.))-.5)*.13*(1.-smoothstep(25.,250.,dist));
 if(dist<74.)wave+=.037*(vec2(noise(q*4.7-t*.17),noise(q.yx*8.3+t*.2))-.5)*(1.-smoothstep(16.,74.,dist));
#endif
 if(weatherState.x>.01&&dist<88.)wave+=weatherState.x*.067*(vec2(noise(p*18.+t*3.),noise(p*14.-t*4.))-.5);
 wave*=1.-.77*smoothstep(85.,850.,dist);
 float wash=0.;
 if(dist<580.)wash=disturbances(p,t,wave)*(1.-smoothstep(350.,580.,dist));
 vec3 n=normalize(vec3(-wave.x,1.,-wave.y));
 vec3 r=reflect(-view,n);
 float horizon=clamp(r.y,0.,1.);
 float fresnel=.061+.79*fifth(1.-clamp(dot(n,view),0.,1.));
 vec3 body=vec3(.008,.079,.131);
 if(abs(world.z)<2100.){
  vec3 tidal=mix(vec3(.029,.064,.068),vec3(.078,.13,.119),noise(.055*p));
  body=mix(tidal,body,smoothstep(900.,2100.,abs(world.z)));
 }
#ifdef MAP_SEA
 // Shallow water shows the sand, and breaks along the beach.
 {float open=smoothstep(seaLow.z-260.,seaLow.z+120.,p.y),n=noise(p*.055);
  body=mix(mix(vec3(.036,.071,.062),vec3(.07,.118,.098),n),mix(vec3(.012,.092,.135),vec3(.02,.12,.15),n),open);
  float near=1.-smoothstep(.15,3.2,seaDeep);body=mix(body,vec3(.16,.27,.235),near*open*.8);
  if(dist<700.){float lap=seaDeep+.32*sin(t*.62+noise(p*.05)*6.3)+.35*(noise(p*.21+t*.1)-.5);
   float line=(1.-smoothstep(.0,.42,abs(lap-.72)))+.6*(1.-smoothstep(.0,.3,abs(lap-1.65)));
   wash=max(wash,open*clamp(line,0.,1.)*smoothstep(.36,.7,noise(p*1.7+t*.21)*.6+noise(p*4.9)*.4)*(1.-smoothstep(420.,700.,dist)));}}
#endif
 vec3 env=air(r);
#ifdef MAP_SEA
 // The clouds overhead, softened by all the ripples in one patch of water.
 if(horizon>.03){
  vec2 up=(world.xz+r.xz*1660./max(.09,horizon)+t*vec2(-8.1,2.8));
  float over=noise(up*.00042+3.)*.60+noise(up*.00103+17.)*.40;
  env=mix(env,skyLight()*vec3(.93,.92,.90),.55*smoothstep(.47,.66,over+.27*weatherState.y)*smoothstep(.03,.2,horizon));
 }
 // Far off a pixel holds faces that lean every way, and most show the lower sky.
 env=mix(env,air(normalize(vec3(r.x,max(.16,r.y),r.z))),.6*smoothstep(60.,700.,dist));
#else
 if(horizon>.06){
  vec2 sky=(world.xz+r.xz*1934./horizon+t*vec2(-8.1,2.8))*.0016;
  env+=skyLight()*vec3(.52,.47,.38)*smoothstep(.41,.69,.73*noise(sky)+.27*noise(sky*2.13))*smoothstep(.06,.19,horizon);
 }
#endif
 // Only the physically displaced crests can break. Use the vertex
 // shader's local datum so the open sea never turns into distant foam.
 float lift=world.y+(eye.z>HAVEN_Z?1.19:4.);
 if(lift>.075){
  float crest=smoothstep(.075,.159,lift);
  float lace=smoothstep(.59,.82,.68*noise(q*1.86)+.32*noise(q*5.6));
  body=mix(body,vec3(.45,.53,.49),.63*crest*lace);
 }
 float shade=lightAt(world,n,dot(n,sun));
 vec3 c=mix(body*skyLight(),env,fresnel)*(.52+.48*shade);
 c=mix(c,vec3(.64,.82,.77)*skyLight()*(.44+.56*shade),wash);
 c+=sunlight()*.68*pow(max(dot(r,sun),0.),560.)*shade;
 outColour=vec4(haze(c,view,dist),1.);
}
)LONDON";
constexpr char rainVS[]=R"LONDON(
#ifndef ROOFS_KNOWN
#define ROOFS_KNOWN
layout(binding=5) uniform sampler2D shelterMap;
#endif
out vec2 uv;
flat out float opacity;
void main(){
 const int corners[6]=int[6](0,1,2,2,1,3);
 int k=corners[gl_VertexID];
 uv=vec2(k&1,k>>1)*2.-1.;
 float id=float(gl_InstanceID)+1.;
 vec3 h=fract(id*vec3(.857412,.568192,.751327));
 h+=dot(h,h.yzx+22.76);
 vec3 r=fract((h.xxy+h.yzz)*h.zyx);
 vec3 span=vec3(34.,21.,34.);
 vec3 speed=vec3(windState.x*.55,-5.6-r.z*3.4,windState.y*.55);
 vec3 delta=mod(r*span+speed*seconds-eye+.5*span,span)-.5*span;
 vec3 centre=eye+delta;
#ifdef ROOF_AT
 float roof=textureLod(shelterMap,(centre.xz-ROOF_AT.xy)*ROOF_AT.z,0.).r*655.35-64.;
#else
 float roof=textureLod(shelterMap,(centre.xz+vec2(4096.,3584.))/8192.,0.).r*255.;
#endif
 float d=length(delta);
 float limit=(1.-smoothstep(12.,16.5,d))*(1.-smoothstep(7.2,10.3,abs(delta.y)));
 opacity=smoothstep(1.,2.8,d)*limit*(.32+.5*r.y)*weatherState.x;
 if(centre.y<max(.39,roof+.1)||opacity<.0001){gl_Position=vec4(3.,3.,0.,1.);return;}
 vec3 p=centre+camX*uv.x*(.003+d*.00038)+uv.y*speed*(.0075+.0065*r.x);
 gl_Position=camera(p);
}
)LONDON";
constexpr char rainFS[]=R"LONDON(
in vec2 uv;
flat in float opacity;
out vec4 outColour;
void main(){
 vec3 dye=mix(vec3(.6,.73,.85),vec3(.38,.47,.64),skyState.w);
 outColour=vec4(dye,opacity*(1.-abs(uv.x))*(1.-uv.y*uv.y)*.46);
}
)LONDON";
#include "effects06.inc"
// London lens scatter. Extract in scene-linear HDR before reducing the
// image. Each eye is reconstructed from its own current frame.
static U scatterProgram;
constexpr char scatterFS[]=R"LONDON(
in vec2 coord;
layout(binding=1) uniform sampler2D sourceRGB;
layout(binding=2) uniform sampler2D sceneDepth;
layout(binding=3) uniform sampler2D mediumRGB;
layout(binding=6) uniform sampler2D broadRGB;
layout(location=31) uniform uint stage;
out vec4 outColour;
vec3 bright(vec2 uv){
 vec3 c=textureLod(sourceRGB,uv,0.).rgb;
 // A cloud bank is bright but should not veil the skyline. Still allow
 // the solar disc and intense glints to seed a small halo.
 float sky=1.-step(.0000001,textureLod(sceneDepth,uv,0.).r);
 float peak=max(c.r,max(c.g,c.b));
 float y=mix(dot(c,vec3(.2126,.7152,.0722)),peak,.30);
 float threshold=mix(.94-.49*skyState.w,2.18,sky);
 float knee=.31*threshold;
 float soft=clamp(y-threshold+knee,0.,2.*knee);
 float excess=max(y-threshold,soft*soft/(4.*knee));
 // Compress very energetic flashes without changing the emitter hue.
 return c*((1.-.70*sky)*excess/(max(y,.0001)*(1.+.28*excess)));
}
vec3 crossBlur(sampler2D image,vec2 d){
 vec2 b=vec2(d.x,-d.y);
 return .25*(textureLod(image,coord+d,0.).rgb+textureLod(image,coord-d,0.).rgb+
             textureLod(image,coord+b,0.).rgb+textureLod(image,coord-b,0.).rgb);
}
void main(){
 vec2 texel=1./vec2(textureSize(sourceRGB,0));
 vec3 result;
 if(stage==0u){
  // Four bilinear footprints cover a 4x4 region at UHD.
  vec2 d=texel*(textureSize(sourceRGB,0).y>1408?1.:.5),b=vec2(d.x,-d.y);
  result=.25*(bright(coord+d)+bright(coord-d)+bright(coord+b)+bright(coord-b));
 }else if(stage==1u){
  result=.5*textureLod(sourceRGB,coord,0.).rgb+.5*crossBlur(sourceRGB,texel);
 }else{
  // Nested, normalised kernels give a compact core and a long weak tail.
  result=.46*crossBlur(sourceRGB,texel*.69)
        +.34*crossBlur(mediumRGB,.87/vec2(textureSize(mediumRGB,0)))
        +.20*crossBlur(broadRGB,1.12/vec2(textureSize(broadRGB,0)));
 }
 outColour=vec4(result,1.);
}
)LONDON";
static bool compareOldEdges=false;
constexpr char finishFS[]=R"LONDON(
in vec2 coord;
layout(binding=1) uniform sampler2D frameRGB;
layout(binding=2) uniform sampler2D zBuffer;
layout(binding=3) uniform sampler2D londonScatter;
layout(binding=15) uniform sampler2D settledShade; // see settle.inc
layout(location=31) uniform uint londonFilm;
layout(location=32) uniform float swimmerDepth;
layout(location=30) uniform uint priorEdges;
layout(location=33) uniform vec3 slip; // how far this frame's depth stands from the settled picture
layout(binding=4) uniform sampler2D roadExposure;
#ifndef ROOFS_KNOWN
#define ROOFS_KNOWN
layout(binding=5) uniform sampler2D shelterMap;
#endif
out vec4 outColour;
vec3 readColour(vec2 d){return textureLod(frameRGB,coord+pixel*d,0.).rgb;}
float luma(vec3 c){return dot(c,vec3(.265,.66,.075));}
)LONDON"
#include "edge_resolve.inc"
R"LONDON(
float surface(vec2 p){return nearZ/max(.000001,textureLod(zBuffer,p+slip.xy,0.).r);}
// Contact darkening is worked out from what is solid. Where a cloud of dust
// stands in front of it, none may show through.
layout(location=40) uniform uint cloudCount;
layout(location=41) uniform vec3 cloudAt[16];
layout(location=57) uniform vec3 cloudShape[16];
float throughDust(float z){
 if(cloudCount==0u)return 1.;
 vec3 way=vec3((coord*2.-1.)*vec2(tanX,tanY),1.);
 float far=z*length(way),clear=1.;way=normalize(way);
 for(uint i=0u;i<cloudCount;i++){
  float along=dot(cloudAt[i],way),r=cloudShape[i].x;
  float miss=length(cloudAt[i]-way*along)/r,front=smoothstep(-.7*r,.5*r,far-along);
  clear*=1.-front*cloudShape[i].y*(1.-smoothstep(.45,1.1,miss));
 }
 return clear;
}
)LONDON"
#include "crease.inc"
R"LONDON(
// Trace the reflection against this eye's current reverse-Z depth buffer.
// Missing or off-screen rays retain the material's environment term. Colour
// comes from the actual opaque and transparent passes, never a prior frame.
vec2 screenAt(vec3 p){
 return .5+.5*p.xy/(vec2(tanX,tanY)*max(.01,p.z));
}
#ifdef ROOF_AT
const float RIVER_SHOWS=.09;
#else
const float RIVER_SHOWS=.34;
#endif
vec3 reflectedScene(vec3 original,float z){
 // The depth belongs to the middle of its own point. Carry it along the level
 // surface to here, or a picture with fewer lines than the window has stripes.
 vec3 start=vec3((((floor((coord+slip.xy)/pixel)+.5)*pixel-slip.xy)*2.-1.)*vec2(tanX,tanY),1.)*z,lift=vec3(camX.y,camY.y,aim.y);
 float level=dot(start,lift);start=vec3((coord*2.-1.)*vec2(tanX,tanY),1.);
 start*=dot(start,lift)*level>0.?clamp(level/dot(start,lift),z*.93,z*1.07):z;
 vec3 hit=eye+camX*start.x+camY*start.y+aim*start.z;
 bool river=abs(hit.y+(eye.z>HAVEN_Z?1.19:4.))<.27&&eye.y>-3.95;
 float pool=0.;
#ifdef ROOF_AT
 // The last puddles of a dry day mirror the street like wet roads do.
 if(!river&&weatherState.z<.16&&z<70.&&hit.y>-.03&&hit.y<.03){
  float low=.62*noise(hit.xz*.17)+.38*noise(hit.xz*.83);pool=smoothstep(.585,.65,low)+.40*smoothstep(.36,.60,low);pool=min(1.,pool);if(pool<.05)return original;
 }
#endif
 if(!river&&((weatherState.z<.16&&pool==0.)||hit.y<-.015||hit.y>.51||z>92.))return original;
 if(!river&&wideData.w>.5&&hit.y>.065)return original;
 if(!river&&wideData.w<.5){
  vec2 atlas=(hit.xz+vec2(2304.,1792.))/4096.;
  if(textureLod(roadExposure,atlas,0.).r<.33&&
    textureLod(shelterMap,(hit.xz+vec2(4096.,3584.))/8192.,0.).r>.008)return original;
 }
 vec3 normal=vec3(camX.y,camY.y,aim.y);
 vec3 incident=normalize(start);
 float pitch=-dot(incident,normal);
 if(pitch<.022||pitch>.945)return original;
 vec2 ripple=vec2(noise(hit.xz*vec2(2.94,.56)+seconds*.32),noise(hit.xz*vec2(.42,3.71)-seconds*.4))-.5;
 if(river){
  normal=normalize(normal+vec3(ripple*.091,.0));
 }else{
  vec2 grain=wideData.w>.5?(vec2(noise(hit.xz*vec2(2.3,.49)),noise(hit.xz*vec2(.55,3.26)))-.5)*.023:vec2(0.);
  normal=normalize(normal+vec3(ripple*.006*weatherState.x+grain,.0));
 }
 vec3 ray=reflect(incident,normal);
 float previous=0.,scale=river?clamp(z*.016,.32,1.14):.234;
 vec2 loc=coord;
 for(int j=1;j<=13;j++){
  float distance=scale*float(j*j)+.125;
  vec3 p=start+ray*distance;
  loc=screenAt(p);
  if(p.z<nearZ||max(abs(loc.x-.5),abs(loc.y-.5))>.495)break;
  float gap=p.z-surface(loc);
  if(gap>.018){
   float lo=previous,hi=distance;
   for(int k=0;k<4;k++){
    float m=(lo+hi)*.5;
    vec3 at=start+ray*m;
    if(at.z>surface(screenAt(at)))hi=m;else lo=m;
   }
   vec3 contact=start+ray*hi;
   loc=screenAt(contact);
   float delta=contact.z-surface(loc);
   float fade=1.-smoothstep(.29*scale+.31,2.8*scale+1.,abs(delta));
   fade*=1.-smoothstep(.403,.498,max(abs(loc.x-.5),abs(loc.y-.5)));
   fade*=smoothstep(.14,.95,hi)*smoothstep(.021,.075,pitch);
   if(fade<.04)return original;
   vec2 spread=pixel*(.66+min(5.,hi*.12));
   vec3 colour=textureLod(frameRGB,loc,0.).rgb*.5;
   colour+=.25*(textureLod(frameRGB,loc+spread,0.).rgb+textureLod(frameRGB,loc-spread,0.).rgb);
   float puddle=smoothstep(.28,.78,noise(hit.xz*vec2(.51,.89)));
   float amount=river?RIVER_SHOWS+(.86-RIVER_SHOWS)*fifth(1.-pitch):weatherState.z*(.34+.55*puddle)*(.55+.85*fifth(1.-pitch));
   if(pool>0.)return mix(original,min(colour,vec3(2.6)),pool*fade*(.22+.70*fifth(1.-pitch)));
   if(wideData.w>.5&&!river)amount*=.46+.38*smoothstep(.25,.73,noise(hit.xz*.96));
   return mix(original,min(colour,vec3(2.6)),amount*fade);
  }
  previous=distance;
 }
 return original;
}
void main(){
 vec3 center=readColour(vec2(0.));
 vec3 w=readColour(vec2(-1,0)),e=readColour(vec2(1,0));
 vec3 s=readColour(vec2(0,-1)),n=readColour(vec2(0,1));
 float yc=luma(center),yw=luma(w),ye=luma(e),yn=luma(n),ys=luma(s);
 float hi=max(yc,max(max(yw,ye),max(yn,ys))),lo=min(yc,min(min(yw,ye),min(yn,ys)));
 float z=surface(coord);
 vec4 steady=shake.z>.5?textureLod(settledShade,coord,0.):vec4(0.);
 float farPixels=smoothstep(132.,1080.,shake.z>.5?1./max(.000001,steady.z):z);
 vec3 c=center;
 if(priorEdges==0u)c=resolveSceneEdge(center,w,e,n,s);
 if(hi-lo>max(.024,hi*.157)*(1.-farPixels*.56)){
  vec2 tangent=vec2(yn-ys,yw-ye);
  float d=max(abs(tangent.x),abs(tangent.y));
  tangent/=max(.0001,d);
  vec3 filtered=.5*(readColour(tangent*.66)+readColour(-tangent*.66));
  float middle=.25*(yw+ye+ys+yn);
  float thin=smoothstep(.24,.85,abs(middle-yc)/max(.001,hi-lo));
  vec3 longer=.5*(readColour(tangent*1.29)+readColour(-tangent*1.29));
  float alongLuma=luma(longer);
  float safe=step(lo,alongLuma)*step(alongLuma,hi);
  vec3 directional=mix(center,mix(filtered,longer,.27*safe),.59);
  vec3 neighbours=(w+e+n+s)*.25;
  directional=mix(directional,neighbours,.328*thin);
  // Resolve high-contrast distant cutouts locally. No history carried
  // across turns, split-screen views or the removal of a visible pane.
  directional=mix(directional,neighbours,farPixels*(.215+.115*thin));
  // Preserve tangent filtering across diagonal markings and fine foliage.
  float diagonal=min(abs(tangent.x),abs(tangent.y));
  float share=mix(.15+.21*farPixels,.96,smoothstep(.02,.41,diagonal))*(1.-.72*shake.z);
  c=priorEdges!=0u?directional:mix(c,directional,share);
 }
 // Fewer lines than the window has: bring back the bite that scaling takes.
 if(quality.w>0.){
  vec3 least=min(min(min(w,e),min(n,s)),center),most=max(max(max(w,e),max(n,s)),center);
  c=clamp(c+(c-(w+e+n+s)*.25)*quality.w,least,most);
 }
 if(z<300.&&(int(quality2.w)&2)==0)c=reflectedScene(c,z);
 float ao=(int(quality2.w)&4)!=0?0.:shake.z>.5?steady.x:creases(z);if(ao>0.)c*=1.-ao*throughDust(z)*vec3(1.04,1.,.93);
 if(londonFilm!=0u){
  // Meter by weather and sun elevation. No exposure pumping when a
  // bright window crosses the centre of the view or a second seat joins.
  float night=skyState.w,sky=shake.z>.5?steady.y:smoothstep(18000.,52000.,z);
  float exposure=.955+.16*night+.048*weatherState.y;
#ifdef ROOF_AT
  // Eyes open up indoors. The change follows the doorway, not the clock.
  float under=0.;for(int i=0;i<5;i++){vec2 o=i==0?vec2(0.):vec2(i<3?float(2*i-3):0.,i<3?0.:float(2*i-7))*2.6;
   under+=.2*smoothstep(.9,2.2,textureLod(shelterMap,(eye.xz+o-ROOF_AT.xy)*ROOF_AT.z,0.).r*655.35-64.-eye.y);}
  exposure*=1.+.30*under*(1.-night);
  // Light scattered by the air between things that stand in the sun's way.
  float ahead=dot(sun,aim);
  if(ahead>.12&&skyState.z>.02&&(int(quality2.w)&8)==0){
   vec2 disc=.5+.5*vec2(dot(sun,camX)/tanX,dot(sun,camY)/tanY)/ahead,toSun=disc-coord;
   float reach=length(toSun*vec2(tanX/tanY,1.)),glow=exp(-reach*2.1)*smoothstep(.12,.5,ahead);
   if(glow>.01){
    vec2 stride=toSun*min(1.,.62/max(.001,length(toSun)))/14.,at=coord+stride*fract(52.9829189*fract(dot(gl_FragCoord.xy,vec2(.06711056,.00583715))));
    float seen=0.,weight=0.;for(int i=0;i<14;i++){float w=1.-float(i)/16.;weight+=w;if(all(lessThan(abs(at-.5),vec2(.5))))seen+=w*smoothstep(2500.,9000.,surface(at));at+=stride;}
    c+=sunlight()*(seen/weight)*glow*mix(.070,.030,skyState.y)*(1.-.75*weatherState.y);
   }
  }
#endif
  vec3 halo=textureLod(londonScatter,coord,0.).rgb;
  c+=halo*(.088+.069*night)*(1.-.68*sky);
  c*=exposure*(1.-.112*sky);
  // Pivot around diffuse middle grey. Cool the unlit side slightly
  // while retaining the warm hue of the lights and the weather palette.
  float y=luma(c);
  float shade=(1.-smoothstep(.032,.23,y))*(1.-sky);
  c*=mix(vec3(1.),mix(vec3(.978,1.,1.029),vec3(.93,.99,1.09),ON_MAP?skyState.y*(1.-weatherState.y):0.),shade);
  c*=.934+.105*smoothstep(.015,.29,y);
#ifdef ROOF_AT
  // Clear days are crisp: fuller colour, deeper shade and whites that reach white.
  float clear=skyState.y*(1.-.75*weatherState.y);
  c*=1.+.13*clear*smoothstep(.10,.55,y)-.10*clear*(1.-smoothstep(.02,.16,y));
  c*=mix(1.,clamp(pow(max(luma(c),.002)/.22,.11),.62,1.18),clear*(1.-.6*sky));
  c=max(vec3(0.),mix(vec3(luma(c)),c,1.045-.027*night+.11*clear));
#else
  const float clear=0.;
  c=max(vec3(0.),mix(vec3(luma(c)),c,1.045-.027*night));
#endif
  // A shared highlight shoulder rolls off intense coloured sources
  // before the per-channel film curve can flatten them to white.
  float hot=max(c.r,max(c.g,c.b));
  float excess=max(0.,hot-.63);
  c*=1.-(excess/max(.0001,hot))*((.39-.17*clear)*excess/(1.+.39*excess));
  c=clamp(c*(2.51*c+.03)/(c*(2.43*c+.59)+.14),0.,1.);
  c=pow(c,vec3(.454545));
  vec2 edge=coord-.5;
  c*=1.-.145*dot(edge,edge);
  // Readable close surfaces inside a dark compartment and a short blue
  // sight line outside. Only the submerged swimmer's camera is affected.
  if(swimmerDepth>0.){
   float wet=smoothstep(0.,.25,swimmerDepth);
   float path=min(z,80.)*length(vec3(1.,(coord-.5)*2.*tanY));
   vec3 transmission=exp(-path*vec3(.18,.083,.068));
   vec3 veil=vec3(.063,.26,.29)*(.62+.38*coord.y)*exp(-.045*swimmerDepth);
   vec3 nearby=(c+vec3(.045,.081,.089)) * vec3(.74,.98,1.01);
   c=mix(c,nearby*transmission+veil*(1.-transmission),wet);
  }
  outColour=vec4(c+(hash(gl_FragCoord.xy)-.5)*.00385,1.);
  return;
 }
 // Emissive bloom: multi-radius bright-pass halo, always on so signs,
 // windows and shop interiors glow in daylight too, stronger at dusk.
 vec3 glow=max(vec3(0.),(w+e+n+s)*.25-.62);
 vec3 halo=readColour(vec2(3.,1.))+readColour(vec2(-3.,-1.))+
           readColour(vec2(-1.,3.))+readColour(vec2(1.,-3.));
 glow+=max(vec3(0.),halo*.25-.24)*.85;
 vec3 halo2=readColour(vec2(7.,2.))+readColour(vec2(-7.,-2.))+
            readColour(vec2(-2.,7.))+readColour(vec2(2.,-7.));
 glow+=max(vec3(0.),halo2*.25-.30)*.45;
 c+=glow*(.055+.075*skyState.w);
 c*=1.015+.129*skyState.w;
 c=clamp(c*(2.51*c+.03)/(c*(2.43*c+.59)+.14),0.,1.);
 c=pow(c,vec3(.454545));
 vec2 zc=coord-.5;
 c*=1.-.19*dot(zc,zc);
 outColour=vec4(c+(hash(gl_FragCoord.xy)-.5)*.00385,1.);
}
)LONDON";

#include "studio_surface_gpu.inc"
#include "roofs.inc"
static char diagnostics[8192];
static U compile(const char*label,U stage,const char*text,const char*prefix,const char*lib=""){
 U shader=CreateShader(stage);
 if(!shader)return 0;
 const char* source[]={"#version 430 core\n",mapMode&&World::wet?"#define MAP_SEA\n":"",mapMode?Roofs::source():"",mapMode?"#define SUNNY vec3(1.84,1.30,.82)\n#define ON_MAP true\n#define CLOUD_NEED .572\n#define GLASS mix(.235,.56,skyState.y)\n#define HAVEN_Z 1e9\n#define BELL_Z -1e9\n#define STREET_AIR mix(.00115,.00022,smoothstep(12.,95.,eye.y))\n":"#define SUNNY vec3(1.23,1.132,1.014)\n#define ON_MAP false\n#define GLASS .235\n#define HAVEN_Z 6020.\n#define BELL_Z 4928.\n#define STREET_AIR .00272\n",sharedCode,stage==0x8b30?workshopFS:"",prefix,lib,text};
 ShaderSource(shader,9,source,nullptr);CompileShader(shader);
 int ok=0;GetShaderiv(shader,0x8b81,&ok);
 if(!ok){
  diagnostics[0]=0;GetShaderInfoLog(shader,sizeof diagnostics,nullptr,diagnostics);
  logline("GLSL %s %s: %s",label,stage==0x8b31?"vertex":"fragment",diagnostics);
  DeleteShader(shader);return 0;
 }
 return shader;
}
static U program(const char*label,const char*vertex,const char*fragment,const char*vp="",const char*fp="",const char*lib=""){
 auto v=compile(label,0x8b31,vertex,vp);
 if(!v)return 0;
 auto f=compile(label,0x8b30,fragment,fp,lib);
 if(!f){DeleteShader(v);return 0;}
 U p=CreateProgram();
 AttachShader(p,v);AttachShader(p,f);
 LinkProgram(p);DeleteShader(v);DeleteShader(f);
 int ok=0;GetProgramiv(p,0x8b82,&ok);
 if(!ok){
  diagnostics[0]=0;GetProgramInfoLog(p,sizeof diagnostics,nullptr,diagnostics);
  logline("GLSL %s link: %s",label,diagnostics);
  return 0;
 }
 return p;
}
static void attribute(U idx,int n,int stride,size_t offset,bool integer=false){
 EnableVertexAttribArray(idx);
 if(integer)VertexAttribIPointer(idx,n,UINT32,stride,(const void*)offset);
 else VertexAttribPointer(idx,n,FLOAT32,0,stride,(const void*)offset);
 VertexAttribDivisor(idx,1);
}
static void setupStreams(){
 GenVertexArrays(1,&emptyVao);
 GenBuffers(1,&indices);
 auto boxes=[](U&boxVao,U&boxStream){
 GenVertexArrays(1,&boxVao);BindVertexArray(boxVao);
 GenBuffers(1,&boxStream);BindBuffer(ARRAY,boxStream);
 attribute(0,3,sizeof(Draw),0);
 attribute(1,3,sizeof(Draw),12);
 attribute(2,2,sizeof(Draw),24,true);
 attribute(3,2,sizeof(Draw),32);
 BindBuffer(ELEMENTS,indices);
 };
 boxes(boxVao,boxStream);boxes(glassVao,glassStream);boxes(roofVao,roofStream);
 // Persistent city instance buffer: allocate max once, update in place
 // with BufferSubData each eye instead of reallocating/orphaning per frame.
 BindBuffer(ARRAY,boxStream);
 BufferData(ARRAY,size_t(MAX_DRAW)*sizeof(Draw),nullptr,STREAM);
 // The two extra sloped sides of tapered roofs may face the eye or sun together.
 constexpr B order[]={0,1,2,2,1,3, 4,5,6,6,5,7, 8,9,10,10,9,11, 12,13,14,14,13,15,20,21,22,22,21,23};
 BufferData(ELEMENTS,sizeof(order),order,0x88e4);
 for(int i=0;i<6;i++){
  GenVertexArrays(1,&plantVao[i]);BindVertexArray(plantVao[i]);
  GenBuffers(1,&plantStream[i]);BindBuffer(ARRAY,plantStream[i]);
  if(i>=3){
   attribute(0,3,sizeof(Draw),0);
   attribute(1,3,sizeof(Draw),12);
   attribute(2,2,sizeof(Draw),24,true);
   attribute(3,2,sizeof(Draw),32);
  }else{
   attribute(0,4,sizeof(Terrain::Plant),0);
   attribute(1,2,sizeof(Terrain::Plant),16);
  }
 }
 GenVertexArrays(1,&effectVao);BindVertexArray(effectVao);
 GenBuffers(1,&effectStream);BindBuffer(ARRAY,effectStream);
 attribute(0,4,sizeof(Burst),0);
 attribute(1,2,sizeof(Burst),16,true);
 attribute(2,2,sizeof(Burst),24);
 attribute(3,3,sizeof(Burst),32);
 // GPU culling per-eye output + indirect args (gpu_cull06.inc).
 for(int eye=0;eye<2;eye++){
  GenBuffers(1,&GpuCull06::outBuffer[eye]);
  BindBuffer(ARRAY,GpuCull06::outBuffer[eye]);
  BufferData(ARRAY,size_t(MAX_DRAW)*sizeof(Draw),nullptr,STREAM);
  GenVertexArrays(1,&GpuCull06::vao[eye]);BindVertexArray(GpuCull06::vao[eye]);
  BindBuffer(ARRAY,GpuCull06::outBuffer[eye]);
  attribute(0,3,sizeof(Draw),0);
  attribute(1,3,sizeof(Draw),12);
  attribute(2,2,sizeof(Draw),24,true);
  attribute(3,2,sizeof(Draw),32);
  BindBuffer(ELEMENTS,indices);
  GenBuffers(1,&GpuCull06::argsBuffer[eye]);
  BindBuffer(0x8f3f,GpuCull06::argsBuffer[eye]);
  BufferData(0x8f3f,size_t(MAX_DRAW+255)/256*sizeof(GpuCull06::IndirectArgs),nullptr,STREAM);
 }
 BindVertexArray(0);BindBuffer(ARRAY,0);BindBuffer(0x8f3f,0);
 GenBuffers(1,&params);
}
static void vegetation(bool shadow,bool transfer=false){
 int active=-1;
 Disable(CULL);
 for(int i=0;i<6;i++){
  bool tree=i>=3;int tier=i%3;
  auto& leaf=Terrain::sprays[tier];auto& root=Terrain::roots[tier];
  int n=tree?leaf.n:root.n;if(n==0)continue;
  int index=(tree?2:0)+(shadow?1:0);
  if(index!=active){UseProgram(plantPrograms[index]);active=index;}
  BindVertexArray(plantVao[i]);
  if(transfer){
   // Upload once per eye for both shadow maps and the colour pass.
   BindBuffer(ARRAY,plantStream[i]);
   if(tree)BufferData(ARRAY,sizeof(Draw)*n,leaf.v,STREAM);
   else BufferData(ARRAY,sizeof(Terrain::Plant)*n,root.v,STREAM);
  }
  DrawArraysInstanced(TRIS,0,tree?6*Terrain::leafCards[tier]:9*Terrain::grassBlades[tier],n);
 }
 Enable(CULL);BindVertexArray(boxVao);
}
static void texture(U textureID,U kind,int width,int height,int filter){
 BindTexture(TEX,textureID);
 TexParameteri(TEX,0x2800,filter);TexParameteri(TEX,0x2801,filter);
 TexParameteri(TEX,0x2802,0x812f);TexParameteri(TEX,0x2803,0x812f);
 bool color=kind==0x8c3a||kind==0x881a;
 TexImage2D(TEX,0,kind,width,height,0,color?0x1907:0x1902,kind==0x81a6?UINT32:FLOAT32,nullptr);
}
static bool complete(const char* name){
 U result=CheckFramebufferStatus(FB);
 BindFramebuffer(FB,0);BindTexture(TEX,0);
 if(result==0x8cd5)return true;
 logline("Framebuffer %s incomplete 0x%x",name,result);return false;
}
// Four colour-only targets are shared by the two eyes in draw order.
// Allocate on the first London view, keeping every full-resolution
// target and the HUD out of the blur chain.
static bool londonBloom(int width,int height){
 static U image[4],target[4];
 static int lastW,lastH;
 static bool ready;
 if(!scatterProgram)return false;
 const int div=height>1408?4:2;
 int w=(width+div-1)/div,h=(height+div-1)/div;
 int xs[]={w,(w+1)/2,(w+3)/4,w},ys[]={h,(h+1)/2,(h+3)/4,h};
 if(lastW!=w||lastH!=h){
  if(!image[0]){GenTextures(4,image);GenFramebuffers(4,target);}
  lastW=w;lastH=h;ready=false;
  ActiveTexture(T0+3);
  for(int i=0;i<4;i++){
   texture(image[i],0x8c3a,xs[i],ys[i],0x2601);
   BindFramebuffer(FB,target[i]);
   FramebufferTexture2D(FB,COLOR,TEX,image[i],0);
   DrawBuffer(COLOR);
   if(!complete("London scatter"))return false;
  }
  ready=true;
 }
 if(!ready)return false;
 BindVertexArray(emptyVao);UseProgram(scatterProgram);
 ActiveTexture(T0+3);BindTexture(TEX,0);
 ActiveTexture(T0+6);BindTexture(TEX,0);
 ActiveTexture(T0+2);BindTexture(TEX,zTex);
 const U source[]={colourTex,image[0],image[1],image[0]};
 constexpr U stages[]={0,1,1,2};
 for(int i=0;i<4;i++){
  BindFramebuffer(FB,target[i]);Viewport(0,0,xs[i],ys[i]);
  if(i==3){
   ActiveTexture(T0+3);BindTexture(TEX,image[1]);
   ActiveTexture(T0+6);BindTexture(TEX,image[2]);
  }
  ActiveTexture(T0+1);BindTexture(TEX,source[i]);
  Uniform1ui(31,stages[i]);
  DrawArrays(TRIS,0,3);
 }
 BindFramebuffer(FB,0);
 ActiveTexture(T0+3);BindTexture(TEX,image[3]);
 return true;
}
static bool resize(int width,int height){
 if(currentW==width&&currentH==height)return true;
 ActiveTexture(T0);
 texture(colourTex,0x8c3a,width,height,0x2601);
 texture(zTex,0x8cac,width,height,0x2600);
 BindFramebuffer(FB,frameFbo);
 FramebufferTexture2D(FB,COLOR,TEX,colourTex,0);
 FramebufferTexture2D(FB,DEPTH,TEX,zTex,0);
 DrawBuffer(COLOR);
 if(!complete("native HDR"))return false;
 currentW=width;currentH=height;
 return true;
}
static bool depthTarget(U tex,U buffer,int edge,const char* label){
 ActiveTexture(T0);texture(tex,0x81a6,edge,edge,0x2601);
 TexParameteri(TEX,0x884c,0x884e);TexParameteri(TEX,0x884d,0x0203);
 BindFramebuffer(FB,buffer);
 FramebufferTexture2D(FB,DEPTH,TEX,tex,0);
 DrawBuffer(0);ReadBuffer(0);
 return complete(label);
}
// The sun's shadow maps, at the size that was asked for.
static bool sunTargets(){
 static int close,wide;const int a=Quality::closeEdge[Quality::picks.shadows],b=Quality::wideEdge[Quality::picks.shadows];
 if(close==a&&wide==b)return true;
 close=SHADOW=a;wide=WIDE_SHADOW=b;
 return depthTarget(shadowTex,shadowFbo,a,"close sun")&&depthTarget(wideShadowTex,wideFbo,b,"wide sun");
}
static bool setupTargets(){
 H file=openf("weather.bin");
 constexpr U roads=2048*2048,roof=4096*4096,media=2048*1152*4,bytes=roads+roof+media;
 if(!valid(file)||GetFileSize(file,nullptr)!=bytes)fail("weather.bin missing or wrong London atlas");
 B *data=make<B>(bytes);
 if(!get(file,data,bytes))fail("weather atlas read");
 closef(file);
 auto atlas=[&](int slot,U& tex,int w,int h,U filter,const B* p,bool colour){
  GenTextures(1,&tex);ActiveTexture(T0+slot);BindTexture(TEX,tex);
  TexParameteri(TEX,0x2800,filter);TexParameteri(TEX,0x2801,colour?0x2703:filter);
  TexParameteri(TEX,0x2802,0x812f);TexParameteri(TEX,0x2803,0x812f);
  TexImage2D(TEX,0,colour?0x8c43:0x8229,w,h,0,colour?0x1908:0x1903,0x1401,p);
  if(colour)GenerateMipmap(TEX);
  BindTexture(TEX,0);
 };
 atlas(4,exposureTex,2048,2048,0x2601,data,false);
 atlas(5,shelterTex,4096,4096,0x2600,data+roads,false);
 atlas(6,decorTex,2048,1152,0x2601,data+roads+roof,true);
 dealloc(data);
 if(mapMode)Roofs::build();
 if(mapMode&&World::wet){
  static U seaTex;GenTextures(1,&seaTex);ActiveTexture(T0+13);BindTexture(TEX,seaTex);
  TexParameteri(TEX,0x2800,0x2601);TexParameteri(TEX,0x2801,0x2601);TexParameteri(TEX,0x2802,0x812f);TexParameteri(TEX,0x2803,0x812f);
  TexImage2D(TEX,0,0x8229,World::water.w,World::water.h,0,0x1903,0x1401,World::depths);
 }
 GenTextures(1,&landTex);
 ActiveTexture(T0+3);BindTexture(TEX,landTex);
 TexParameteri(TEX,0x2800,0x2601);TexParameteri(TEX,0x2801,0x2703);
 TexParameteri(TEX,0x2802,0x812f);TexParameteri(TEX,0x2803,0x812f);
 TexImage2D(TEX,0,0x8229,4096,4096,0,0x1903,0x1401,Terrain::land);
 GenerateMipmap(TEX);
 BindTexture(TEX,0);
 // Dust UVs cover [-2.65,2.65] plus [0,24] seed and lifetime drift.
 // With 8.3x highest octave, the whole footprint fits [-64,319].
 float* noiseMap=make<float>(384*384);
 auto fract=[](float x){return x-fl(x);};
 for(int j=0;j<384;j++)for(int i=0;i<384;i++){
  float a=fract((i-64)*.1031f),b=fract((j-64)*.11369f),c=fract((i-64)*.13787f);
  float v=a*(b+19.19f)+b*(c+19.19f)+c*(a+19.19f);
  noiseMap[j*384+i]=fract(((a+v)+(b+v))*(c+v));
 }
 GenTextures(1,&lattice);ActiveTexture(T0+10);BindTexture(TEX,lattice);
 TexParameteri(TEX,0x2800,0x2601);TexParameteri(TEX,0x2801,0x2601);
 TexImage2D(TEX,0,0x822e,384,384,0,0x1903,FLOAT32,noiseMap);
 dealloc(noiseMap);
 if(mapMode){
  constexpr int N=512;auto field=(unsigned short*)alloc(N*N*2);
  // Exactly the shader's own numbers around the middle of the map, so what
  // each part of town is paved with does not change.
  for(int j=0;j<N;j++)for(int i=0;i<N;i++){
   const float x=float(i<N/2?i:i-N),y=float(j<N/2?j:j-N),a=fract(x*.1031f),b=fract(y*.11369f),c=fract(x*.13787f);
   const float v=a*(b+19.19f)+b*(c+19.19f)+c*(a+19.19f);
   field[j*N+i]=(unsigned short)(65535.f*fract(((a+v)+(b+v))*(c+v)));
  }
  static U grain;GenTextures(1,&grain);ActiveTexture(T0+14);BindTexture(TEX,grain);
  TexParameteri(TEX,0x2800,0x2601);TexParameteri(TEX,0x2801,0x2601);
  TexImage2D(TEX,0,0x822a,N,N,0,0x1903,0x1403,field);dealloc(field);
 }
 GenSamplers(1,&rawSun);
 SamplerParameteri(rawSun,0x2800,0x2600);SamplerParameteri(rawSun,0x2801,0x2600);
 SamplerParameteri(rawSun,0x2802,0x812f);SamplerParameteri(rawSun,0x2803,0x812f);
 GenTextures(1,&shadowTex);GenTextures(1,&colourTex);GenTextures(1,&zTex);
 GenFramebuffers(1,&shadowFbo);GenFramebuffers(1,&frameFbo);
 ActiveTexture(T0);
 GenTextures(1,&occupancyTex);ActiveTexture(T0+8);BindTexture(0x806f,occupancyTex);
 TexParameteri(0x806f,0x2800,0x2601);TexParameteri(0x806f,0x2801,0x2703);
 TexParameteri(0x806f,0x2802,0x812f);TexParameteri(0x806f,0x2803,0x812f);TexParameteri(0x806f,0x8072,0x812f);
 TexImage3D(0x806f,0,0x8229,96,96,96,0,0x1903,0x1401,nullptr);GenerateMipmap(0x806f);BindTexture(0x806f,0);
 GenTextures(1,&wideShadowTex);GenFramebuffers(1,&wideFbo);
 return sunTargets()&&resize(16,16);
}
// Gather only additional sides and panes from this camera's submitted rows.
// Depth buckets (6 cm) retain original order for coplanar details and cost
// O(N), independent of the number of overlapping office windows.
struct Link {const Draw* row;int prior;};
static Draw *panes,*roofs;
static Link *links;
static int paneCapacity,linkCapacity,roofCapacity;
static int bins[2177];
template<class T> static void reserve(T*&p,int&cap,int want,int usedCount){
 if(want<=cap)return;
 cap=cap?cap*2:512;
 if(cap<want)cap=want;
 T* fresh=(T*)alloc(sizeof(T)*size_t(cap));
 for(int i=0;i<usedCount;i++)fresh[i]=p[i];
 if(p)dealloc(p);
 p=fresh;
}
#include "london_daylight_cpu.inc"
// Several original London opal shades use plain material 7. Identify
// them by the baked colour and physical size, never by luminance alone:
// the same material also occurs on stationery, lettering and lift buttons.
static bool opalShade(const Draw& d){
 U c=d.rgb&0xffffffu;
 return (d.mat&255u)==7u&&!(d.mat&8192u)&&d.p.y>1.18f&&
  d.h.y>.105f&&d.h.y<.49f&&mn(d.h.x,d.h.z)>.063f&&mx(d.h.x,d.h.z)<.47f&&
  (c==0xffe6a9u||c==0xffedbdu||c==0xffdfa0u||c==0xffe9b0u||c==0xffedb7u||c==0xffefd5u);
}
// Accumulate upright bulbs at a common elevation as a single area
// source. Bounds come exclusively from intact submitted lamp geometry.
struct LampBank {
 V lo,hi;
 U rgb;
 int count;
};
static LampBank blues[12];static int blueN; // the lights of the police, fire and ambulance vehicles
static void addLampBank(Frame& data,float* score,const LampBank& b){
 V centre=(b.lo+b.hi)*.5f,half=(b.hi-b.lo)*.5f;
 V delta=centre-data.eye;
 float d2=dot(delta,delta);
 if(d2>=900.f)return;
 float span=mx(half.x,half.z);
 bool multiple=b.count>=3;
 float radius=clamp(span,.21f,2.47f);
 // Large suspended rings throw a broad pool from many small lamps.
 // Compact sets saturate sooner so nearby walls retain detail.
 float power=multiple?mn(1.31f+.805f*b.count,2.3f+2.32f*span*span):1.39f*b.count;
 float forward=mx(0.f,dot(delta,data.forward));
 float side=mx(0.f,d2-forward*forward);
 float merit=power/(6.f+.47f*d2+.84f*side);
 int j=LAMPS-1;
 if(merit<=score[j])return;
 while(j&&score[j-1]<merit){
  score[j]=score[j-1];data.lampShape[j]=data.lampShape[j-1];
  data.lamps[2*j]=data.lamps[2*j-2];data.lamps[2*j+1]=data.lamps[2*j-1];--j;
 }
 score[j]=merit;
 V rgb={float((b.rgb>>16)&255),float((b.rgb>>8)&255),float(b.rgb&255)};
 data.lamps[j*2]={centre,power*mn(1.f,(1.f-d2/900.f)*1.63f)};
 data.lamps[j*2+1]={rgb/255.f,multiple?3.f:0.f};
 data.lampShape[j]={half,radius};
 if(nearLamps<LAMPS)++nearLamps;
}
static void collect(Frame&data,const Draw*list,int count){
 const bool londonWindows=activeDistrict()==0&&data.wideData.w<.5f;
 if(londonWindows)data.shopWindows[0].w=-1.f;
 nearPanes=nearLamps=roofCount=0;
 bool london=activeDistrict()==0&&data.wideData.w<.5f;
 data.fixtureGrid={occupancyOrigin,london?1.f:0.f};
 const int limit=LAMPS;
 LampBank banks[48];
 int bankCount=0;
 for(int& b:bins)b=0;
 float score[LAMPS]={},frontage[4]={};
 auto look=[&](const Draw& d){
  U kind=d.mat&255u;
  if((d.mat&49152u)==49152u){
   reserve(roofs,roofCapacity,roofCount+1,roofCount);
   roofs[roofCount++]=d;
   return;
  }
  bool powered=(d.mat&32768u)!=0;
  // Original road lanterns at the end of the 6.7m standards predate
  // the street marker. Use their measured envelope, including rotated rows.
  bool standard=london&&kind==7&&(d.rgb&0xffffffu)==0xfff2bfu&&
   ab(d.h.y-.115f)<.006f&&ab(mx(d.h.x,d.h.z)-.77f)<.008f&&ab(mn(d.h.x,d.h.z)-.27f)<.008f;
  bool streetLamp=(powered&&(d.mat&1024u))||standard;
  if(streetLamp&&((d.rgb&0x01000000u)||daylight>.96f))return;
  if(kind!=5&&kind!=7&&!powered)return;
  V delta=d.p-data.eye;
  float distance2=dot(delta,delta);
  if(kind==5&&distance2<18497.f){
   reserve(links,linkCapacity,nearPanes+1,nearPanes);
   int bucket=int(clamp(dot(delta,data.forward)*16.f,0,2176));
   links[nearPanes]={&d,bins[bucket]};
   bins[bucket]=++nearPanes;
  }
  // Recessed linear diffusers can be tens of metres long, including
  // below ground. Measure to the luminous segment rather than its centre.
  bool strip=london&&kind==7&&(d.rgb&0xffffffu)==0xfff4ceu&&
   mx(d.h.x,d.h.z)>3.f&&d.h.y<.11f&&mn(d.h.x,d.h.z)<.221f;
  if(strip){
   delta.x-=clamp(delta.x,-d.h.x,d.h.x);
   delta.z-=clamp(delta.z,-d.h.z,d.h.z);
   distance2=dot(delta,delta);
  }
  if(distance2>=900.f)return;
  if(kind==5&&daylight<.5f&&(d.rgb&RoomPower::cutBits));
  else if(kind==5&&londonWindows)londonPane(data,d,delta,frontage);
  else if(kind==5&&(d.rgb&0xfffff0u)==0x92bbc0u&&!(d.rgb&15u)); // nobody in
  else if(kind==5&&daylight<.98f&&d.h.y>.55f&&d.p.y>.66f&&d.p.y<6.2f&&mx(d.h.x,d.h.z)>.52f){
   float level=mn(3.9f,d.h.y*mx(d.h.x,d.h.z));
   float merit=level/(8.f+distance2);
   if(merit>frontage[3]){
    int j=3;
    for(int i=0;i<4&&frontage[i]>0;i++){
     V q=d.p-data.shopWindows[i].xyz;
     if(dot(q,q)<7.8f){j=data.wideData.w>.5f&&merit>frontage[i]?i:-1;break;}
    }
    if(j>=0){
     while(j>0&&merit>frontage[j-1]){
      frontage[j]=frontage[j-1];data.shopWindows[j]=data.shopWindows[j-1];--j;
     }
     data.shopWindows[j]={d.p,.405f*level};frontage[j]=merit;
    }
   }
  }
  bool fixture=kind==7&&d.h.y<.225f&&mx(d.h.x,d.h.z)>.605f&&d.p.y>2.f
   &&((d.rgb>>16)&255)>224&&((d.rgb>>8)&255)>204&&(d.rgb&255)>145;
  if(strip)fixture=true;
  if(london&&powered&&!streetLamp&&kind==7&&d.h.y>.075f&&d.h.y<.392f&&
     mn(d.h.x,d.h.z)>.043f&&mx(d.h.x,d.h.z)<.151f&&d.h.y>mx(d.h.x,d.h.z)){
   int k=0;
   for(;k<bankCount;k++){
    auto& b=banks[k];
    if(b.rgb!=d.rgb||ab(d.p.y-b.lo.y-d.h.y)>.095f)continue;
    V lo=d.p-d.h,hi=d.p+d.h;
    V low={mn(b.lo.x,lo.x),mn(b.lo.y,lo.y),mn(b.lo.z,lo.z)};
    V high={mx(b.hi.x,hi.x),mx(b.hi.y,hi.y),mx(b.hi.z,hi.z)};
    if(mx(high.x-low.x,high.z-low.z)>5.02f)continue;
    b.lo=low;b.hi=high;++b.count;break;
   }
   if(k<bankCount)return;
   if(bankCount<48){banks[bankCount++]={d.p-d.h,d.p+d.h,d.rgb,1};return;}
  }
  // Pale quilt and paper rows otherwise pass the legacy strip-light test.
  if(london&&!powered&&fixture&&((d.rgb&0xffffffu)==0xf6eee0u||(d.rgb&0xffffffu)==0xf7efd8u))fixture=false;
  if(!powered&&!fixture&&!standard&&!(london&&opalShade(d)))return;
  float strength=fixture?1.f:clamp((d.h.x+d.h.z)*1.9f,.25f,1.45f);
  if(streetLamp)strength*=4.6f*(1.f-daylight);
  float merit=strength/(1.f+distance2);
  if(london){
   float span=mx(d.h.x,d.h.z),narrow=mn(d.h.x,d.h.z);
   // Sign strokes still glow, but are poor candidates for a room light.
   bool stroke=narrow<.022f&&span<.23f&&d.h.y<.22f;
   bool lantern=d.h.y>.085f&&narrow>.044f;
   if(streetLamp)strength=(stroke?.28f:3.72f+2.35f*mn(1.f,span))*(1.f-daylight);
   else if(strip)strength=.82f;
   else if(fixture)strength=1.54f+mn(.92f,span*.52f);
   else if(lantern)strength=1.12f+mn(.93f,(span+d.h.y)*1.33f);
   else strength=stroke?.076f:clamp(.21f+span*1.11f,.24f,1.14f);
   float front=dot(delta,data.forward);
   float offAxis=mx(0.f,distance2-mx(0.f,front)*mx(0.f,front));
   // Prefer the visible pool ahead, but let a fitting just behind the
   // camera light the foreground. Penalise adjacent storeys.
   float height=mx(0.f,ab(delta.y-1.23f)-(streetLamp?6.f:2.19f));
   merit=strength/(4.5f+.42f*distance2+1.37f*offAxis+6.f*height*height);
  }
  if(merit<=score[limit-1])return;
  #ifdef LONDON_PLUS
  // A cellar lamp should not displace a visible room light through
  // an intact concrete deck. Query live rows so cut openings admit light.
  if(HighStreet::cutCount&&powered&&streetMode&&data.eye.y*d.p.y<0.f&&distance2<900.f){
   const V sample=data.eye+delta*((.09f-data.eye.y)/delta.y);
   bool blocked=false;
   query(sample,{.001f,.001f,.001f},[&](int row){
    const auto& slab=boxes[row];
    if((slab.flags&255u)==0&&slab.group>=6300000u&&slab.s.y>=.15f&&slab.s.y<.42f)blocked=true;
   });
   if(blocked)return;
  }
  #endif
  int j=limit-1;
  // Keep the strongest bulb per nearby fitting. A single multi-bulb
  // shop fascia should not use every light slot along Bell Street.
  float role=streetLamp?2.f:fixture?1.f:0.f;
  bool replace=false;
  if(london||data.wideData.w>.5f)for(int k=0;k<nearLamps;k++){
   V q=d.p-data.lamps[k*2].xyz;
   float cluster2=london?(streetLamp?6.25f:fixture?2.89f:4.84f):1.21f;
   if(data.lamps[k*2+1].w!=role||dot(q,q)>cluster2||(london&&ab(q.y)>.93f))continue;
   replace=true;j=k;break;
  }
  if(merit<=score[j])return;
  while(j&&score[j-1]<merit){
   score[j]=score[j-1];data.lampShape[j]=data.lampShape[j-1];
   data.lamps[j*2]=data.lamps[j*2-2];data.lamps[j*2+1]=data.lamps[j*2-1];
   --j;
  }
  score[j]=merit;
  V rgb={float((d.rgb>>16)&255),float((d.rgb>>8)&255),float(d.rgb&255)};
  data.lampShape[j]={d.h,clamp(len(d.h),.21f,1.55f)};
  float fade=1.f-distance2/900.f;
  if(london)fade=mn(1.f,fade*1.63f);
  data.lamps[j*2]={d.p,strength*fade};
  data.lamps[j*2+1]={rgb/255.f,role};
  if(!replace&&nearLamps<limit)++nearLamps;
 };
 if(mapMode&&list==::visible){
  using namespace Visibility06;
  // Few of the rows shown give light or are glass. The cores pick those out
  // first, each from its own stretch, and they are gone through in order.
  static U* picked;static int* pickedN;static int tail;static V from;if(!picked){picked=make<U>(MAX_DRAW);pickedN=make<int>(MAX_DRAW/2048+2);}
  static Phys::Pool<int> near;static Phys::Pool<int> nearN;static int whole;whole=count;from=data.eye;tail=::staticCount;
  struct Pick {static int run(int a,int b){int n=0;for(int i=a;i<b;i++){const Draw& q=::visible[i];const U m=q.mat,k=m&255u;if(!((m&32768u)||k==5||k==7))continue;
   // Too far to light anything or to show as glass, unless it is a roof.
   if((m&49152u)!=49152u){const V d=q.p-from;const float most=k==5?136.1f:30.1f+q.h.x+q.h.z;if(dot(d,d)>most*most)continue;}
   picked[a+n++]=U(i);}return n;}};
  parallel((count-tail+2047)/2048,1,[](int a,int b){for(int k=a;k<b;k++){const int s=tail+k*2048;pickedN[k]=Pick::run(s,s+2048<whole?s+2048:whole);}});
  for(int k=(count-tail+2047)/2048-1;k>=0;k--)for(int i=pickedN[k]-1;i>=0;i--)look(list[picked[tail+k*2048+i]]);
  near.n=0;for(int k=0;k<taskN;k++){const Task& t=tasks[k];if(t.cached)continue;const auto& page=pages[t.key];const float room=page.radius+146;const V d=page.center-from;if(dot(d,d)<=room*room)near.add(k);}
  nearN.need(taskN+1);
  parallel(near.n,8,[](int a,int b){for(int j=a;j<b;j++){const Task& t=tasks[near[j]];const int n=t.start+t.count>whole?whole-t.start:t.count;nearN[near[j]]=n>0?Pick::run(t.start,t.start+n):0;}});
  for(int k=taskN-1;k>=0;k--){
   const Task& t=tasks[k];const int n=t.start+t.count>count?count-t.start:t.count;
   if(t.block){const auto& b=FarBlocks::all[t.block-1];const int c=b.roofsTo[t.base];if(c){reserve(roofs,roofCapacity,roofCount+c,roofCount);memcpy(roofs+roofCount,b.roofs,sizeof(Draw)*size_t(c));roofCount+=c;}continue;}
   if(!t.cached){
    // Panes matter within 136 m and lamps within 30. Beyond that, only roofs.
    const auto& page=pages[t.key];const float room=page.radius+146;const V d=page.center-data.eye;
    if(dot(d,d)>room*room){for(int i=t.roofN-1;i>=0;i--)if(roofAt[t.roofs+i]<count)look(list[roofAt[t.roofs+i]]);continue;}
    for(int i=nearN[k]-1;i>=0;i--)look(list[picked[t.start+i]]);continue;
   }
   auto& c=StreetPages::table[t.key];for(int i=c.specials-1;i>=0;i--)if(c.special[i]<n)look(c.stream[c.special[i]]);
  }
 }else for(int i=count-1;i>=0;--i)look(list[i]);
 for(int k=0;k<bankCount;k++)addLampBank(data,score,banks[k]);
 for(int k=0;k<blueN;k++)addLampBank(data,score,blues[k]);
 if(londonWindows)londonOpenings(data,frontage);
 reserve(panes,paneCapacity,nearPanes,0);
 int w=0;
 for(int j=2176;j>=0;--j)for(int i=bins[j];i;i=links[i-1].prior)
  panes[w++]=*links[i-1].row;
}
static Frame lighting;
// Kind 0 is a blast, 1 the flash of a gun, 2 the launch of a rocket.
struct Glare {V p;float r,born;int kind;};static Glare glares[10];static int glareAt;
static void glare(V p,float r,float clock,int kind=0){int j=8+(glareAt&1);if(!kind){j=glareAt%8;}glareAt=(glareAt+1)%80;glares[j]={p,r,clock,kind};}
// Group recent pulses into broad fire lights before drawing opaque surfaces.
// A car's light travels with the engine. Older smoke no longer emits light.
// These are ordinary area lights, including occlusion and wet reflections.
static int fireLights;
static void collectFire(Frame& data){
 struct Hearth {V p;float power,score;};
 Hearth source[2]={};
 fireLights=0;
 for(int i=used-1;i>=0;--i){
  const auto& b=history[i];float age=data.clock-b.birth;
  if(age>.34f)break;
  if(!(b.mat&524288u)||(b.mat&255u)==1u||age<0)continue;
  bool flare=(b.mat&255u)==3u;
  V p=b.p+b.velocity*(age*(1-.86f*age))+V{0,.21f+.4f*b.strength,0};
  V d=p-data.eye;
  float d2=dot(d,d);
  if(d2>34*34||dot(d,data.forward)<-6)continue;
  float scale=clamp((.34f-age)*4.8f,0,1)*(1-d2/(34*34));
  float power=(flare?22.f:7.4f)*b.strength*b.strength*scale;
  float score=power/(4.f+d2);
  int j=source[0].score<source[1].score?0:1;
  for(int k=0;k<2;k++){
   V delta=source[k].p-p;
   if(source[k].score&&dot(delta,delta)<4.4f){j=k;break;}
  }
  if(score>source[j].score)source[j]={p,power,score};
 }
 int keep=nearLamps;
 for(auto& s:source){
  if(s.score<=.0001f)continue;
  const int limit=LAMPS;
  int j=keep<limit?keep++:limit-1-fireLights;
  float flicker=.94f+.09f*sinf(data.clock*17.f+s.p.x)+.071f*sinf(data.clock*32.f+s.p.z);
  data.lamps[j*2]={s.p,s.power*flicker/(1.f+data.skyState.w*1.8f)};
  data.lamps[j*2+1]={{1.f,.49f,.142f},-1.f}; // fire, omnidirectional
  data.lampShape[j]={{.232f,.335f,.232f},.47f};
  ++fireLights;
 }
 nearLamps=keep;
}
static void upload(bool wide){
 lighting.wideData.xyz.y=wide?1.f:0.f;
 BindBuffer(UBO,params);
 BufferData(UBO,sizeof lighting,&lighting,STREAM);
 BindBufferBase(UBO,0,params);
}
#include "settle.inc"
static void constants(Camera c,int w,int h,float clock,const Draw*list,int count){
 float day=clamp(daylight,0.f,1.f),warm=clamp((day-.32f)/.68f,0.f,1.f),bright=clamp(day/.32f,0.f,1.f);
 V sun=norm({-.684f,.162f+(mapMode?.29f:streetView(c.eye)?.395f:.58f)*warm+.46f*(1.f-bright),.434f});
 V x=norm(cross(V{0,1,0},sun));
 V y=cross(sun,x);
 // Near coverage stays at ~3 cm per texel along streets. Each cascade is
 // centred independently and snapped to its own shadow lattice.
 float above=mx(0,c.eye.y-16);
 float radius=48.f+mn(above*.43f,124.f),wide=222.f+mn(above*1.14f,538.f);
 if(mapMode){ // In steps, held a while, or every shadow crawls as the view climbs.
  static float steps[2]={-1,-1};float& s=steps[viewLeft?1:0];const float want=__builtin_logf(1+above/40.f)/.174f;if(s<0||want>s+.62f||want<s-.62f)s=float(int(want+.5f));
  above=40*(__builtin_expf(s*.174f)-1);radius=48.f+mn(above*.43f,124.f);wide=222.f+mn(above*1.14f,538.f);
 }
 V mid=c.eye+c.dir*(radius*.39f),farMid=c.eye+c.dir*(wide*.43f);
 farMid.y-=clamp(farMid.y-14.f,0.f,wide*.55f);
 float step=2*wide/WIDE_SHADOW;
 float wideU=step*float(fl(dot(farMid,x)/step+.5f)),wideV=step*float(fl(dot(farMid,y)/step+.5f));
 float texel=2*radius/SHADOW;
 float u=texel*float(fl(dot(mid,x)/texel+.5f)),v=texel*float(fl(dot(mid,y)/texel+.5f));
 // Original London weather phases and shared wind vector.
 constexpr float cloud[]={0,.73f,.94f,.28f},wet[]={0,.04f,.87f,.64f},haze[]={1,1.74f,3.35f,1.48f};
 constexpr float due[]={4.4f,6.2f,4.2f,7.8f},crosswind[]={1.3f,-1.4f,2.2f,1.4f};
 constexpr float key[]={1,.32f,.15f,.85f},fill[]={1,1.08f,.90f,1.02f};
 int state=(unsigned)weather<4?weather:0;
 float drops=state==2?1.f:clamp(rain,0.f,1.f);
 auto phase=[&](const float* a){return a[state]*(1-drops)+a[2]*drops;};
 Frame data={c.eye,clock,c.dir,.095f,c.right,c.tanHalfY*c.aspect,c.up,c.tanHalfY,
  sun,radius,x,u,y,v,dot(mid,sun),.5f/(radius*1.73f+177.f),1.f/w,1.f/h,{},{{day,warm,bright},1.f-day},
  {{drops,phase(cloud),phase(wet)},phase(haze)},{{phase(due),phase(crosswind),phase(key)},phase(fill)}};
 data.wideGrid={{wideU,wideV,dot(farMid,sun)},wide};
 data.wideData={{.5f/(wide*1.73f+195.f),0.f,0.f},0.f};
 if(streetView(c.eye)){
  data.wideData.w=dustLookup?1.f:2.f;
  // After a shower the road retains a thin film through the evening.
  data.weatherState.xyz.z=mx(data.weatherState.xyz.z,.87f*clamp((.92f-day)/.60f,0,1));
 }
 const auto& chosenPicks=Quality::picks;const float reach=Quality::reach[chosenPicks.distance];
 data.quality={{float(chosenPicks.light),1.f/SHADOW,1.f/WIDE_SHADOW},clamp((1.f/Quality::scale()-1.f)*.55f,0.f,.5f)};
 data.quality2={{float(chosenPicks.shadows),reach,mn(1.f,reach)},Quality::without()};
 data.shake={Settle::place(w,h,viewLeft?1:0),0};if(Settle::on())data.quality.w=mx(data.quality.w,.24f);
 carLighting(data);
 collect(data,list,count);
 collectFire(data);
 // The same event history drives both cameras. Retain the four strongest
 // high-energy impact glints, suppressing repeated bursts at a single point.
 float merit[FLASH]={};
 int keep=0;
 for(int i=used-1;i>=0;--i){
  const Burst& b=history[i];float age=clock-b.birth;
  if(age>.34f)break;
  if(b.strength<.61f||b.mat==257||(b.mat&(524288u|PuffSpark))||age<0)continue;
  U kind=b.mat&255;
  if(kind==1||kind==8||kind==7)continue;
  float d2=dot(c.eye-b.p,c.eye-b.p);
  if(d2>116*116)continue;
  float gain=(kind==4?4.8f:kind==5?1.9f:1.35f)*(b.strength-.56f)*2.1f;
  gain*=clamp(1-age/.34f,0,1);gain*=gain;
  float q=gain/(8+d2);
  if(q<=merit[FLASH-1])continue;
  bool repeat=false;
  for(int j=0;j<keep;j++){
   V a=data.flashes[j].xyz-b.p;
   if(dot(a,a)<5.f){repeat=true;break;}
  }
  if(repeat)continue;
  int j=FLASH-1;
  while(j&&q>merit[j-1]){
   merit[j]=merit[j-1];data.flashes[j]=data.flashes[j-1];--j;
  }
  data.flashes[j]={b.p,gain};merit[j]=q;
  if(keep<FLASH)++keep;
 }
 // Blasts come first, and are seen from much farther away.
 for(auto& g:glares){
  const float age=clock-g.born;if(g.r<=0||age<0||age>(g.kind==1?.09f:1.1f))continue;
  const V d=c.eye-g.p;if(dot(d,d)>320.f*320.f)continue;
  const int j=keep<FLASH?keep++:FLASH-1;for(int k=j;k;k--)data.flashes[k]=data.flashes[k-1];
  // By day the sun leaves little for it to add. After dark it owns the street.
  const float night=1-day,fast=g.kind==1?__builtin_expf(-30*age):g.kind==2?__builtin_expf(-12*age):.72f*__builtin_expf(-11*age)+.28f*__builtin_expf(-2.6f*age);
  data.flashes[0]={g.p,-(17.f+27.f*night)*g.r*g.r*fast*(1-age/1.1f)};
 }
 data.wideData.xyz.z=float(keep);
 lighting=data;upload(true);
}
static float cloudLife(float w){return 4.6f+3.6f*mn(w,1.15f)+3.6f*mx(0,w-1.15f);}
// There are only ever as many great clouds as can be drawn at once, so none is
// ever left out because of where one looks. One born inside another that is as
// young adds to it. When all places are taken, thick smoke needs no more and the
// thinnest gives way.
constexpr int cloudMost=420;
static bool great(U mat){return (mat&1048576u)&&(mat&255u)!=4u;}
static bool gathered(const Puff& p,float clock){
 if(!great(p.mat))return false;const float w=clamp(p.strength,.1f,3.4f),reach=.9f+1.5f*w;int n=0,near=0,oldest=-1;float gone=0;
 for(int i=0;i<used;i++){
  auto& b=history[i];if(!great(b.mat))continue;++n;const float age=clock-b.birth,part=age/cloudLife(b.strength);
  if(part>gone){gone=part;oldest=i;}
  if((b.mat&255u)!=(p.mat&255u))continue;const V d=b.p-p.p;const float far=dot(d,d);
  if(age<.3f&&far<reach*reach*.3f&&dot(b.velocity-p.velocity,b.velocity-p.velocity)<30){b.strength=mn(3.4f,__builtin_sqrtf(b.strength*b.strength+w*w*.55f));return true;}
  if(age<2.2f&&far<reach*reach*2.2f)near+=b.strength>w*.6f;
 }
 if(near>=6&&n>cloudMost/3)return true;
 if(n<cloudMost)return false;
 if(near>=2||gone<.45f)return true;
 history[oldest]=history[--used];return false;
}
static void impacts(Puff* next,int n,float clock){
 if(clock<previous)used=0;
 previous=clock;
 int kept=0;
 int accept=n<CAP?n:CAP;
 for(int i=0;i<used;i++){
  Burst& b=history[i];
  if(clock-b.birth<(b.mat&1048576u?cloudLife(b.strength)*1.15f:streetMode?4.62f:2.98f)){
   if(i!=kept)history[kept]=b;
   ++kept;
  }
 }
 if(kept>CAP-accept){
  int drop=kept+accept-CAP;
  for(int i=drop;i<kept;++i)history[i-drop]=history[i];
  kept-=drop;
 }
 used=kept;
 for(int i=n-accept;i<n;i++){
  const Puff& p=next[i];if(mapMode&&((p.mat&PuffBare)||gathered(p,clock)))continue;
  history[used++]={p.p,clamp(p.strength,mapMode?.04f:.1f,p.mat&1048576u?3.4f:1.f),p.rgb,p.mat&~PuffVisualOnly,clock,float((++seed)&8191),p.velocity};
 }
}
static int sparks,tongues;static Burst plumes[CAP];

static U dustProgram,dustTex,dustFbo;static int dustW,dustH;
static V dustAt[16],dustShape[16];static int dustN;
// Coarse per-eye culling on the CPU. The view-independent event ring is
// retained for the other camera. Expired chips cost only two dust quads.
static void renderBursts(Camera cam,float t,int width,int height){
 static Burst great[cloudMost],thrown[96];sparks=tongues=0;int flung=0;
 int fires=0,clouds=0;
 int live=0,smoke=0;activeFlakes=0;
 float tx=cam.aspect*cam.tanHalfY,ty=cam.tanHalfY;
 for(int i=0;i<used;i++){
  const Burst& b=history[i];V delta=b.p-cam.eye;
  float z=dot(cam.dir,delta),pad=(b.mat&1048576u?16.f+15.f*b.strength:15.f+11.f*b.strength)+len(b.velocity)*(b.mat&1048576u?1.35f:.4f);
  if(z<-pad||ab(dot(delta,cam.right))>tx*z+pad*(1.f+tx)||ab(dot(delta,cam.up))>ty*z+pad*(1.f+ty))continue;
  float age=t-b.birth;
  if(b.mat&1048576u){if((b.mat&255u)==4u){if(flung<96&&age<3)thrown[flung++]=b;}else if(clouds<Quality::cloudsAtOnce[Quality::picks.smoke])great[clouds++]=b;continue;}
  if(b.mat&524288u){
   // 1 smoke billow + glow + 10 hot tongues + 10 independent sparks.
   // Skip expired fire geometry, allowing the smoke to finish dissipating.
   if(age<1.16f&&(b.mat&255u)!=1u){
    plumes[fires++]=b;
    activeFlakes+=age<.46f?20:10;
   }else if(age<1.94f+.96f*b.strength)seen[CAP-1-smoke++]=b;
   continue;
  }
  // What flies out of a falling building does so inside its cloud.
  const bool within=mapMode&&(b.mat&262144u)&&(z>38||b.strength<.34f);
  if(!within&&!(b.mat&131072u)&&b.mat!=257u&&(age<=1.22f||((b.mat&255u)==7u&&age<2.26f))){
   seen[live++]=b;
   activeFlakes+=age<=1.22f?48:9;
  }else if(age<1.22f+3.4f*b.strength)seen[CAP-1-smoke++]=b; // dust lingers to mask falling chunks/rubble swap
 }
 visibleBursts=live+smoke+fires+clouds+flung;
 // Clouds are laid over one another from the far ones to the near, by where
 // each has drifted to. Otherwise dust inside a building shows through the
 // smoke that hangs in front of it.
 if(mapMode&&clouds>1){
  static float deep[cloudMost];static short order[cloudMost];static Burst laid[cloudMost];
  for(int i=0;i<clouds;i++){const Burst& b=great[i];const float push=(1-__builtin_expf(-1.15f*(t-b.birth)))/1.15f;deep[i]=dot(b.p+b.velocity*push-cam.eye,cam.dir);order[i]=short(i);}
  for(int gap=clouds/2;gap;gap/=2)for(int i=gap;i<clouds;i++){const short k=order[i];int j=i;for(;j>=gap&&deep[order[j-gap]]<deep[k];j-=gap)order[j]=order[j-gap];order[j]=k;}
  for(int i=0;i<clouds;i++)laid[i]=great[order[i]];
  memcpy(great,laid,sizeof(Burst)*size_t(clouds));
 }
 dustN=0;
 for(int i=0;i<clouds;i++){
  const Burst& b=great[i];if((b.mat&255u)==2u)continue;const float age=t-b.birth,w=b.strength,whole=cloudLife(w)*.95f;if(age<.12f||age>whole)continue;
  const float push=(1-__builtin_expf(-1.15f*age))/1.15f,grow=1-__builtin_expf(-.92f*age),width=(1.5f+w*3.1f)*(.36f+.86f*grow+.34f*age/whole);
  const V d=b.p+b.velocity*push+V{0,width*.5f+grow*w*1.9f+age*.16f,0}-cam.eye;
  const float z=dot(d,cam.dir);if(z<-width*2)continue;
  const V shape{width*1.3f+2.6f*w*push,mn(.94f,age*2.4f)*(1-clamp((age/whole-.5f)/.5f,0,1)),0};
  // The sixteen that hide the most of the view.
  const float worth=shape.x*shape.y/mx(6.f,z);int slot=dustN;
  if(dustN==16){slot=0;for(int q=1;q<16;q++)if(dustShape[q].z<dustShape[slot].z)slot=q;if(dustShape[slot].z>=worth)continue;}else ++dustN;
  dustAt[slot]={dot(d,cam.right),dot(d,cam.up),z};dustShape[slot]={shape.x,shape.y,worth};
 }
 if(!visibleBursts)return;
 ActiveTexture(T0+10);BindTexture(TEX,lattice);
 // Nothing here writes depth, so the same picture can be read while testing.
 ActiveTexture(T0+2);BindTexture(TEX,zTex);ActiveTexture(T0);
 Enable(BLEND);BlendFunc(0x0302,0x0303);BindVertexArray(effectVao);
 BindBuffer(ARRAY,effectStream);
 const bool half=mapMode&&dustProgram&&clouds+smoke+flung>0;
 if(half){
  const int w=(width+1)/2,h=(height+1)/2;
  if(w!=dustW||h!=dustH){
   if(!dustTex){GenTextures(1,&dustTex);GenFramebuffers(1,&dustFbo);}
   ActiveTexture(T0);texture(dustTex,0x881a,w,h,0x2600);BindFramebuffer(FB,dustFbo);FramebufferTexture2D(FB,COLOR,TEX,dustTex,0);DrawBuffer(COLOR);if(!complete("dust"))fail("dust target");dustW=w;dustH=h;
  }
  BindFramebuffer(FB,dustFbo);Viewport(0,0,w,h);glClearColor(0,0,0,0);Clear(0x4000);BlendFunc(1,0x0303);
 }
 UseProgram(effectProgram);Uniform1f(20,half?2.f:1.f);
 if(clouds){
  BufferData(ARRAY,sizeof(Burst)*size_t(clouds),great,STREAM);
  DrawArraysInstanced(TRIS,0,30,clouds);
 }
 if(flung){
  BufferData(ARRAY,sizeof(Burst)*size_t(flung),thrown,STREAM);
  DrawArraysInstanced(TRIS,0,144,flung);
 }
 if(smoke){
  BufferData(ARRAY,sizeof(Burst)*size_t(smoke),seen+CAP-smoke,STREAM);
  DrawArraysInstanced(TRIS,0,12,smoke);
 }
 if(half){
  BindFramebuffer(FB,frameFbo);Viewport(0,0,width,height);
  ActiveTexture(T0+1);BindTexture(TEX,dustTex);ActiveTexture(T0);BindVertexArray(emptyVao);UseProgram(dustProgram);
  Disable(DEPTH_TEST);DrawArrays(TRIS,0,3);Enable(DEPTH_TEST);
 }
 sparks=live;tongues=fires;
 Disable(BLEND);
}
// Quick bright things are drawn over the steady picture, not into it.
static void renderSparks(){
 if(!sparks&&!tongues)return;
 ActiveTexture(T0+10);BindTexture(TEX,lattice);ActiveTexture(T0+2);BindTexture(TEX,zTex);ActiveTexture(T0);
 Enable(BLEND);BlendFunc(0x0302,0x0303);BindVertexArray(effectVao);BindBuffer(ARRAY,effectStream);UseProgram(effectProgram);Uniform1f(20,1.f);
 if(sparks){
  BufferData(ARRAY,sizeof(Burst)*size_t(sparks),seen,STREAM);
  DrawArraysInstanced(TRIS,0,300,sparks);
 }
 if(tongues){
  BufferData(ARRAY,sizeof(Burst)*size_t(tongues),plumes,STREAM);
  DrawArraysInstanced(TRIS,0,132,tongues);
 }
 Disable(BLEND);
}
#include "beams.inc"
} // GPU
#include "street_light.inc"
#include "lamp_shadow.inc"

void reset(){
 StreetLight::reset();LampShadow::reset();
 GPU::previous=0;GPU::seed=0;GPU::used=0;for(auto& g:GPU::glares)g.r=0;
}
bool init(){
 using namespace GPU;
 if(!load())return false;
 uploadSurfaces();
 if(!(depthProgram=program("shadows",boxesVS,sunFS,"#define SUN_PASS 1\n")))return false;
 if(!(eyeProgram=program("depth",boxesVS,sunFS,"#define EYE_PASS 1\n")))return false;
 if(!(solidProgram=program("city",boxesVS,boxesFS,"",shadowing)))return false;
 if(!(glassProgram=program("panes",boxesVS,boxesFS,"#define GLASS_PASS 1\n",shadowing)))return false;
 if(!(waterProgram=program("river",seaVS,seaFS,"",shadowing)))return false;
 if(!(skyProgram=program("sky",screenVS,skyFS)))return false;
 if(!(rainProgram=program("London drizzle",rainVS,rainFS)))return false;
 if(!(effectProgram=program("impacts",burstVS,burstFS)))return false;
 if(mapMode&&(!(Settle::shader=program("steady picture",screenVS,Settle::text))||!(Settle::moveProgram=program("movement",Settle::moveVS,Settle::moveFS))))return false;
 if(mapMode&&!(dustProgram=program("dust",screenVS,layFS)))return false;
 if(mapMode&&!beamSetup())return false;
 if(!(finishProgram=program("film",screenVS,finishFS)))return false;
 // Leave the original film pass available on a shader compile failure.
 scatterProgram=program("London scatter",screenVS,scatterFS);
 const char *variants[]={"","#define SUN_PASS 1\n","#define CROWN 1\n","#define CROWN 1\n#define SUN_PASS 1\n"};
 for(int i=0;i<4;++i){
  plantPrograms[i]=program("foliage",plantVS,plantFS,variants[i],variants[i],(i&1)?"":shadowing);
  if(!plantPrograms[i])return false;
 }
 {
  U shader=CreateShader(0x91b9); // GL_COMPUTE_SHADER
  const char* src=GpuCull06::cullCS;
  ShaderSource(shader,1,&src,nullptr);CompileShader(shader);
  int ok=0;GetShaderiv(shader,0x8b81,&ok);
  if(ok){
   cullProgram=CreateProgram();AttachShader(cullProgram,shader);
   LinkProgram(cullProgram);GetProgramiv(cullProgram,0x8b82,&ok);
  }
  if(!ok){
   diagnostics[0]=0;GetShaderInfoLog(shader,sizeof diagnostics,nullptr,diagnostics);
   logline("GLSL gpu cull: %s",diagnostics);
   cullProgram=0;GpuCull06::enabled=false; // safety: CPU draw path remains
  }else{
   cullEye=GetUniformLocation(cullProgram,"eye");cullDir=GetUniformLocation(cullProgram,"dir");
   cullRight=GetUniformLocation(cullProgram,"right");cullUp=GetUniformLocation(cullProgram,"up");
   cullTx=GetUniformLocation(cullProgram,"tx");cullTy=GetUniformLocation(cullProgram,"ty");
   cullReach=GetUniformLocation(cullProgram,"reach");cullTotal=GetUniformLocation(cullProgram,"total");
   cullStreet=GetUniformLocation(cullProgram,"street");
   GpuCull06::ready=true;
  }
  DeleteShader(shader);
 }
 setupStreams();
 if(!setupTargets()||!LampShadow::init())return false;
 reset();
 logline("London GL HDR / reverse Z / snapped cascades %d + %d / contact shading / reflected impact light",SHADOW,WIDE_SHADOW);
 return true;
}
static void updateOccupancy(Camera cam,float clock){
 using namespace GPU;
 V origin={float(fl(cam.eye.x/24.f))*24.f,float(fl(cam.eye.y/24.f))*24.f,float(fl(cam.eye.z/24.f))*24.f};
 if(dot(origin-occupancyOrigin,origin-occupancyOrigin)<1.f&&clock-occupancyClock<.5f)return;
 occupancyOrigin=origin;occupancyClock=clock;
 static B cells[96*96*96];
 for(int i=0;i<96*96*96;i++)cells[i]=0;
 // Rasterise submitted static boxes near camera into 0.5m occupancy cells.
 query(origin,V{24,24,24},[&](int row){
  const Box& b=boxes[row]; if(removed[row])return;
  int x0=int(clamp((b.p.x-b.s.x*.5f-origin.x+24.f)*2.f,0,95)),x1=int(clamp((b.p.x+b.s.x*.5f-origin.x+24.f)*2.f,0,95));
  int y0=int(clamp((b.p.y-b.s.y*.5f-origin.y+24.f)*2.f,0,95)),y1=int(clamp((b.p.y+b.s.y*.5f-origin.y+24.f)*2.f,0,95));
  int z0=int(clamp((b.p.z-b.s.z*.5f-origin.z+24.f)*2.f,0,95)),z1=int(clamp((b.p.z+b.s.z*.5f-origin.z+24.f)*2.f,0,95));
  if((x1-x0)*(y1-y0)*(z1-z0)>200000)return;
  for(int z=z0;z<=z1;z++)for(int y=y0;y<=y1;y++)for(int x=x0;x<=x1;x++)cells[(z*96+y)*96+x]=255;
 });
 ActiveTexture(T0+8);BindTexture(0x806f,occupancyTex);
 TexSubImage3D(0x806f,0,0,0,0,96,96,96,0x1903,0x1401,cells);GenerateMipmap(0x806f);
}
// GPU frustum cull + indirect draw for the colour pass. Input is the
// already-uploaded boxStream; output is per-eye (split-screen channel).
// Returns false when disabled/unavailable so caller uses the CPU draw.
static bool gpuCullDraw(Camera cam,int count,U inputStream,U inputVao){
 using namespace GPU;
 if(!GpuCull06::enabled||!GpuCull06::ready||!cullProgram||count<=0)return false;
 int eye=viewLeft?1:0;
 constexpr U SSBO=0x90d2,INDIRECT=0x8f3f;
 const int groups=(count+255)/256;
 UseProgram(cullProgram);
 Uniform3f(cullEye,cam.eye.x,cam.eye.y,cam.eye.z);
 Uniform3f(cullDir,cam.dir.x,cam.dir.y,cam.dir.z);
 Uniform3f(cullRight,cam.right.x,cam.right.y,cam.right.z);
 Uniform3f(cullUp,cam.up.x,cam.up.y,cam.up.z);
 Uniform1f(cullTx,cam.tanHalfY*cam.aspect);Uniform1f(cullTy,cam.tanHalfY);
 Uniform1ui(cullStreet,streetView(cam.eye)?1u:0u);Uniform1f(cullReach,1.e7f);Uniform1ui(cullTotal,U(count));
 BindBufferBase(SSBO,0,inputStream);
 BindBufferBase(SSBO,1,GpuCull06::outBuffer[eye]);
 BindBufferBase(SSBO,2,GpuCull06::argsBuffer[eye]);
 MemoryBarrier(0x2000|0x40); // shader-storage | command
 DispatchCompute(U(groups),1,1);
 MemoryBarrier(0x2000|0x40|0x1); // + vertex-attrib-array
 UseProgram(solidProgram);
 BindVertexArray(GpuCull06::vao[eye]);
 BindBuffer(INDIRECT,GpuCull06::argsBuffer[eye]);
 MultiDrawElementsIndirect(TRIS,0x1401,nullptr,groups,sizeof(GpuCull06::IndirectArgs));
 BindBuffer(INDIRECT,0);
 BindBufferBase(SSBO,0,0);BindBufferBase(SSBO,1,0);BindBufferBase(SSBO,2,0);
 BindVertexArray(inputVao);
 return true;
}
#include "street_stream.inc"
#include "sight_gpu.inc"
#include "page_store.inc"
// High views widen the static caster band to several kilometres. Omit
// only pages wholly outside the actual orthographic shadow target. Task
// offsets advance within each distance band. Bridge small gaps to keep
// submissions bounded, without touching dynamic or vehicle instances.
static void wideCasters(int keep){
 namespace C=Visibility06;
 struct Run {int first,end;};
 Run bands[C::layers]={};int cuts=0;
 auto draw=[](Run& r){
  if(r.end)GPU::DrawElementsInstancedBaseInstance(GPU::TRIS,18,0x1401,nullptr,r.end-r.first,U(r.first));
  r={};
 };
 const auto& f=GPU::lighting;
 for(int i=0;i<C::taskN;i++){
  auto& t=C::tasks[i];if(t.count<=0||t.start>=keep)continue;
  auto& p=pages[t.key];const V middle=t.block?C::FarBlocks::all[t.block-1].center:p.center;
  float edge=f.wideGrid.w+(t.block?C::FarBlocks::all[t.block-1].radius:p.radius)+1;
  if(ab(dot(middle,f.sunX)-f.wideGrid.xyz.x)>edge||
     ab(dot(middle,f.sunY)-f.wideGrid.xyz.y)>edge)continue;
  Run& r=bands[t.band];
  if(r.end&&t.start-r.end>2048&&cuts<20){draw(r);++cuts;}
  if(!r.end)r.first=t.start;
  r.end=t.start+t.count<keep?t.start+t.count:keep;
 }
 for(auto& r:bands)draw(r);
}
// How long the graphics card takes over each part of a frame. Only while a
// speed test asks: waiting for every part makes the whole slower.
namespace Passes {
enum {GRID,LAMP,WIDE,CLOSE,FRONT,SOLID,PLANTS,THINGS,SIGHT,SKY,REST,FINISH,COUNT};
constexpr const char* names[]={"light grid","lamp shadows","wide shadow","close shadow","depth","buildings","plants","cars and people","sight","water and sky","glass and dust","finish"};
static bool on;static double spent[COUNT],last;static int frames;
static void begin(){if(on){glFinish();last=now();++frames;}}
static void end(int part){if(on){glFinish();const double t=now();spent[part]+=t-last;last=t;}}
static void report(const char* name){
 char line[400];int n=sprintf(line,"PASSES %s",name);double sum=0;
 for(int i=0;i<COUNT;i++){const double ms=1000*spent[i]/(frames?frames:1);sum+=ms;n+=sprintf(line+n,"  %s %.2f",names[i],ms);spent[i]=0;}
 logline("%s  all %.2f ms",line,sum);frames=0;
}
}
void frame(Camera cam,int width,int height,Draw*list,int count,Puff*events,int nevents,float simTime){
 using namespace GPU;
 int flooded=bilges,flowCount=streams,rooms=pools;bilges=streams=pools=0;
 // The picture may have fewer or more lines than the window it goes into.
 const int windowW=width,windowH=height;
 if(Quality::lines()!=Ht){width=int(width*Quality::scale()+.5f);height=int(height*Quality::scale()+.5f);}
 if(width<=0||height<=0||!sunTargets()||!resize(width,height))return;
 impacts(events,nevents,simTime);
 Passes::begin();
 double t0=now();
 U occ=occupancyTex;
 if(streetView(cam.eye))occ=StreetLight::update(cam,simTime);
 else updateOccupancy(cam,simTime);
 double t1=now();constants(cam,width,height,simTime,list,count);double t2=now();
 if(roofCount){
  BindBuffer(ARRAY,roofStream);
  BufferData(ARRAY,size_t(roofCount)*sizeof(Draw),roofs,STREAM);
 }
 U activeVao=boxVao,activeStream=boxStream;
 if(mapMode&&list==::visible)PageStore::transfer(list,count,activeVao,activeStream);
 else StreetStream::transfer(streetView(cam.eye),list,count,activeVao,activeStream);
 double t3=now();
 Disable(0x0c11);Disable(0x8db9);Disable(BLEND);
 ClipControl(0x8ca1,0x935f);
 Enable(CULL);Enable(DEPTH_TEST);DepthMask(1);
 ClearDepth(1.);DepthFunc(LESS);Enable(OFFSET);PolygonOffset(1.27f,1.9f);
 Passes::end(Passes::GRID);
 LampShadow::choose();
 LampShadow::render(cam,list,count,list==::visible&&::staticCount<=count);
 upload(true);
 auto sunPass=[&](U target,int edge,bool wide){
  BindFramebuffer(FB,target);Viewport(0,0,edge,edge);Clear(0x0100);if(Quality::picks.shadows==Quality::OFF)return;
  UseProgram(depthProgram);BindVertexArray(activeVao);
  // Ranges are front-to-back and include whole tile bounds. All dynamic
  // geometry (wrecks, foliage, rubble, services and occupants) follows.
  int keep=count,staticRows=count;
  if(list==::visible&&::staticCount<=count){
   keep=wide?Visibility06::wideEnd:Visibility06::shadowEnd;staticRows=::staticCount;
  }
  if(wide&&cam.eye.y>48&&list==::visible&&::staticCount<=count&&keep>8192&&Visibility06::taskN)
   wideCasters(keep);
  else if(keep>0)DrawElementsInstanced(TRIS,18,0x1401,nullptr,keep);
  if(count>staticRows)DrawElementsInstancedBaseInstance(TRIS,18,0x1401,nullptr,count-staticRows,U(staticRows));
  if(roofCount){
   BindVertexArray(roofVao);
   DrawElementsInstanced(TRIS,12,0x1401,(const void*)18,roofCount);
   BindVertexArray(activeVao);
  }
  vegetation(true,wide);
  if(coachHook)coachHook(true);
  if(aircraftHook)aircraftHook(true);
  if(crewHook&&!wide)crewHook(cam,viewLeft?1:0,true);
 };
 Passes::end(Passes::LAMP);
 sunPass(wideFbo,WIDE_SHADOW,true);
 Passes::end(Passes::WIDE);
 upload(false);
 sunPass(shadowFbo,SHADOW,false);
 Passes::end(Passes::CLOSE);
 double t4=now();{auto& o=Visibility06::other;o[1]+=t1-t0;o[2]+=t2-t1;o[3]+=t3-t2;o[4]+=t4-t3;}
 Disable(OFFSET);
 BindFramebuffer(FB,frameFbo);
 ActiveTexture(T0+12);BindTexture(LampShadow::STACK,LampShadow::depth);BindSampler(12,rawSun);
 ActiveTexture(T0+11);BindTexture(LampShadow::STACK,LampShadow::depth);
 ActiveTexture(T0+9);BindTexture(TEX,shadowTex);BindSampler(9,rawSun);
 ActiveTexture(T0+8);BindTexture(0x806f,occ);
 ActiveTexture(T0+7);BindTexture(TEX,wideShadowTex);
 ActiveTexture(T0+6);BindTexture(TEX,decorTex);
 ActiveTexture(T0+5);BindTexture(TEX,mapMode?Roofs::texture:shelterTex);
 ActiveTexture(T0+4);BindTexture(TEX,exposureTex);
 ActiveTexture(T0+3);BindTexture(TEX,landTex);
 ActiveTexture(T0);BindTexture(TEX,shadowTex);
 Viewport(0,0,width,height);
 ClearDepth(0.);DepthFunc(GREATER);Clear(0x0100);
 // Find what stands in front before anything is painted, so a street full of
 // rooms and back walls costs no more than the faces that are really seen.
 // Set back by a hair: of two faces in one place the first still shows.
 static int painted=-1;if(painted<0)painted=opt("--no-depth-first")!=nullptr;
 if(mapMode&&list==::visible&&!painted){
  // From the air whole districts stand behind one another, so all of it goes first.
  const int near=cam.eye.y>45||Visibility06::shadowEnd>count?count:Visibility06::shadowEnd;
  if(near>0){
   DrawBuffer(0);Enable(OFFSET);PolygonOffset(0,-2);UseProgram(eyeProgram);BindVertexArray(activeVao);
   DrawElementsInstanced(TRIS,18,0x1401,nullptr,near);
   Disable(OFFSET);DrawBuffer(COLOR);
  }
  Passes::end(Passes::FRONT);
 }
 UseProgram(solidProgram);Uniform1ui(29,compareOldEdges?1u:0u);
 BindVertexArray(activeVao);
 if(!gpuCullDraw(cam,count,activeStream,activeVao)&&count>0)DrawElementsInstanced(TRIS,18,0x1401,nullptr,count);
 if(roofCount){
  BindVertexArray(roofVao);
  DrawElementsInstanced(TRIS,12,0x1401,(const void*)18,roofCount);
  BindVertexArray(activeVao);
 }
 Passes::end(Passes::SOLID);
 vegetation(false);
 Passes::end(Passes::PLANTS);
 if(coachHook)coachHook(false);
 if(aircraftHook)aircraftHook(false);
 if(crewHook)crewHook(cam,viewLeft?1:0,false);
 Passes::end(Passes::THINGS);
 SightGpu::sum(cam,width,height,viewLeft?1:0);
 Passes::end(Passes::SIGHT);
 BindVertexArray(emptyVao);
 if(cam.eye.y>-3.99f||flooded||rooms||flowCount){
  UseProgram(waterProgram);
  if(mapMode&&World::wet){auto& w=World::water;Uniform3f(245,streetOrigin.x+w.x0,streetOrigin.z+w.z0,streetOrigin.z+World::coast);Uniform3f(246,w.cell*w.w,w.cell*w.h,0);}
#ifdef LONDON_PLUS
  Live::Swim::waterUniforms(cam.eye);
#endif
  static bool shaped=false;if(!shaped){shaped=true;hullOutlines();}
  Uniform1ui(32,U(flooded));
  for(int i=0;i<flooded;i++)for(int j=0;j<4;j++){
   V v=bilge[i].axes[j];Uniform3f(75+4*i+j,v.x,v.y,v.z);
  }
  for(int i=0;i<flooded;i++){
   V v=bilge[i].shape;Uniform3f(196+i,v.x,v.y,v.z);
  }
  Uniform3f(195,0,0,0);
  if(cam.eye.y>-3.99f)DrawArrays(TRIS,0,6*128*128);
 }
 // Populate the background before blending transparent water. A hole
 // through the hull can see sky, where the colour buffer otherwise
 // still contains the last frame (or the other player's view).
 Disable(CULL);
 DepthMask(0);DepthFunc(GEQUAL);
 UseProgram(skyProgram);DrawArrays(TRIS,0,3);
 Passes::end(Passes::SKY);
 if(flooded||rooms||flowCount){
   UseProgram(waterProgram);DepthMask(1);DepthFunc(GREATER);
   Enable(BLEND);BlendFunc(0x0302,0x0303);
   int sites=flowCount<12?flowCount:12;
   Uniform1ui(228,U(sites));
   for(int i=0;i<sites;i++){
    auto& a=inflows[i];
    V p=a.lip+a.velocity*a.duration;
    Uniform3f(229+i,p.x,p.y-4.905f*a.duration*a.duration,p.z);
   }
   for(int i=0;i<flooded;i++)if(bilge[i].radius>0){
    Uniform3f(195,float(i+1),bilge[i].level,bilge[i].radius);
    DrawArrays(TRIS,0,6);
   }
   // The sea pass has consumed the masks. Reuse its first clip box
   // for each horizontal cabin surface.
   for(int i=0;i<rooms;i++){
    auto& q=cabinPool[i];
    for(int a=0;a<4;a++){
     V v=q.axes[a];Uniform3f(75+a,v.x,v.y,v.z);
    }
    Uniform3f(196,q.shape.x,q.shape.y,0);
    Uniform3f(195,q.shape.z>0?1.5f:1.f,q.level,q.radius);
    DrawArrays(TRIS,0,6);
   }
   for(int i=0;i<flowCount;i++){
    auto& a=inflows[i];
    Uniform3f(195,-1,a.duration,a.width);
    Uniform3f(226,a.lip.x,a.lip.y,a.lip.z);
    Uniform3f(227,a.velocity.x,a.velocity.y,a.velocity.z);
    Uniform3f(241,a.top,a.base,a.mouth);
    DrawArrays(TRIS,0,6*49);
   }
   Disable(BLEND);DepthMask(0);DepthFunc(GEQUAL);
 }
 if(nearPanes){
  Enable(BLEND);BlendFunc(0x0302,0x0303);Enable(CULL);
  BindVertexArray(glassVao);BindBuffer(ARRAY,glassStream);
  BufferData(ARRAY,sizeof(Draw)*size_t(nearPanes),panes,STREAM);
  UseProgram(glassProgram);Uniform1ui(29,compareOldEdges?1u:0u);DrawElementsInstanced(TRIS,18,0x1401,nullptr,nearPanes);
  Disable(CULL);Disable(BLEND);
 }
 // Some drivers defer the first instanced effects compilation to the
 // first collision. Exercise that path once during initial scene setup.
 static bool primed=false;
 if(!primed){
  primed=true;
  Burst warm{cam.eye-cam.dir*100,.1f,0,0,simTime,0,{}};
  Enable(BLEND);BlendFunc(0x0302,0x0303);BindVertexArray(effectVao);
  BindBuffer(ARRAY,effectStream);UseProgram(effectProgram);
  BufferData(ARRAY,sizeof(Burst),&warm,STREAM);
  DrawArraysInstanced(TRIS,0,300,1);Disable(BLEND);
 }
 renderBeams();
 renderBursts(cam,simTime,width,height);
 if(damageHook&&Settle::on())damageHook(cam,viewLeft?1:0,width,height);
 Settle::resolve(cam,viewLeft?1:0,width,height);
 if(Settle::on()){lighting.shake.xyz=V{0,0,1};upload(false);}
 renderSparks();
 if(weather==2||rain>.0001f){
  Enable(BLEND);BlendFunc(0x0302,0x0303);
  BindVertexArray(emptyVao);UseProgram(rainProgram);DrawArraysInstanced(TRIS,0,6,18600);
  Disable(BLEND);
 }
 if(damageHook&&!Settle::on())damageHook(cam,viewLeft?1:0,width,height);
 Passes::end(Passes::REST);
 Disable(DEPTH_TEST);DepthMask(1);
 bool film=(mapMode||!streetMode)&&Quality::picks.glow&&londonBloom(width,height);
 BindFramebuffer(FB,0);DrawBuffer(0x0405);Viewport(viewLeft,0,windowW,windowH);
 ActiveTexture(T0+1);BindTexture(TEX,colourTex);
 ActiveTexture(T0+2);BindTexture(TEX,zTex);
 BindVertexArray(emptyVao);UseProgram(finishProgram);
 Uniform1ui(30,compareOldEdges?1u:0u);
#ifdef LONDON_PLUS
 Uniform1f(32,Live::Swim::depthForView(viewLeft?1:0,cam.eye));
#endif
 Uniform1ui(40,U(dustN));for(int i=0;i<dustN;i++){Uniform3f(41+i,dustAt[i].x,dustAt[i].y,dustAt[i].z);Uniform3f(57+i,dustShape[i].x,dustShape[i].y,0);}
 Uniform1ui(31,film?1u:0u);Uniform3f(33,Settle::shake.x*.5f,Settle::shake.y*.5f,0);DrawArrays(TRIS,0,3);
 Passes::end(Passes::FINISH);
 // Return to compatibility conventions for the owner's HUD and capture.
 UseProgram(0);BindVertexArray(0);BindBuffer(ARRAY,0);BindBufferBase(UBO,0,0);
 BindTexture(TEX,0);
 ActiveTexture(T0+7);BindTexture(TEX,0);
 ActiveTexture(T0+6);BindTexture(TEX,0);
 ActiveTexture(T0+5);BindTexture(TEX,0);
 ActiveTexture(T0+4);BindTexture(TEX,0);
 ActiveTexture(T0+3);BindTexture(TEX,0);
 ActiveTexture(T0+1);BindTexture(TEX,0);
 ActiveTexture(T0);BindTexture(TEX,0);
 DepthFunc(LESS);ClearDepth(1.);
 ClipControl(0x8ca1,0x935e);
}
} // Render

