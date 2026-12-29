// A steady picture. Every frame looks through a slightly different part of each
// pixel, and what was seen before is carried along with the moving view, so a
// wire, a railing or a far roof edge keeps its shade instead of flickering.
namespace Settle {
static U image[2][2],shade[2][2],target[2][2],shader;static int wide[2],high[2],turn[2];static U beat;
struct Before {Camera cam;bool known;};static Before before[2];
static V shake; // of the picture, in parts of its half width and height
static int quiet[2]; // frames since the view last changed
static float held; // things nearer than this may ride along with the viewer
static bool on(){static int v=-1;if(v<0)v=mapMode&&!opt("--no-taa")&&(!isTest||opt("--taa"));return v&&shader;}
// Everything that moves by itself says where it is as it is drawn. A box round
// it then tells each point inside where the same point was one frame ago.
struct Mover {V p;float l;V half;float turned;V moved;float yaw;};static_assert(sizeof(Mover)==48);
struct Known {V p;float yaw;V old;float oldYaw;U frame;};
constexpr int movers=1024,names=4096;
static Mover list[movers];static int listed;static Known known[names];static U frameNo=2,moveProgram,moveStream,moves[2],moveFbo[2];
static void mover(int name,V p,V half,V f){
 if(!on()||U(name)>=U(names))return;const float yaw=atan2f(-f.z,f.x);auto& k=known[name];
 if(k.frame!=frameNo){const bool fresh=k.frame+1!=frameNo;k.old=fresh?p:k.p;k.oldYaw=fresh?yaw:k.yaw;k.p=p;k.yaw=yaw;k.frame=frameNo;}
 const V d=k.p-k.old;float t=k.yaw-k.oldYaw;while(t>3.14159f)t-=6.28319f;while(t<-3.14159f)t+=6.28319f;
 if(listed==movers||dot(d,d)>400||(dot(d,d)<1e-8f&&ab(t)<1e-5f))return;list[listed++]={p,0,half,t,d,yaw};
}
// For what has no lasting name, such as falling masonry: how far it came is given.
static void moving(V p,V half,V d){if(on()&&listed<movers)list[listed++]={p,0,half,0,d,0};}
constexpr char moveVS[]=R"GLSL(
struct Mover {vec4 at,size,moved;};
layout(std430,binding=3) readonly buffer Movers{Mover movers[];};
flat out int which;
void main(){
 int v=gl_VertexID,face=v/6,axis=face/2;vec2 q=vec2[](vec2(-1,-1),vec2(1,-1),vec2(1,1),vec2(-1,-1),vec2(1,1),vec2(-1,1))[v%6];
 vec3 c=axis==0?vec3(face%2*2-1,q):axis==1?vec3(q.x,face%2*2-1,q.y):vec3(q,face%2*2-1);
 Mover m=movers[which=gl_InstanceID];c*=m.size.xyz;float a=m.moved.w;
 gl_Position=camera(m.at.xyz+vec3(c.x*cos(a)+c.z*sin(a),c.y,-c.x*sin(a)+c.z*cos(a)));
}
)GLSL";
constexpr char moveFS[]=R"GLSL(
struct Mover {vec4 at,size,moved;};
layout(std430,binding=3) readonly buffer Movers{Mover movers[];};
layout(binding=2) uniform sampler2D zBuffer;
layout(location=31) uniform vec3 was[5];
flat in int which;out vec4 step_;
void main(){
 float front=texelFetch(zBuffer,ivec2(gl_FragCoord.xy),0).r;if(front<.0000012)discard;
 vec2 n=gl_FragCoord.xy*pixel*2.-1.-shake.xy;vec3 ray=(aim+camX*(tanX*n.x)+camY*(tanY*n.y))*(nearZ/front);
 Mover m=movers[which];vec3 d=eye-m.at.xyz+ray;float a=m.moved.w,c=cos(a),s=sin(a);
 vec3 q=vec3(d.x*c-d.z*s,d.y,d.x*s+d.z*c);if(any(greaterThan(abs(q),m.size.xyz)))discard;
 a-=m.size.w;c=cos(a);s=sin(a);vec3 before=vec3(q.x*c+q.z*s,d.y,-q.x*s+q.z*c)-d-m.moved.xyz;
 vec3 e=ray+was[0]+before;float w=dot(e,was[3]);if(w<nearZ)discard;
 step_=vec4(.5+.5*vec2(dot(e,was[1])/was[4].x,dot(e,was[2])/was[4].y)/w-(.5+.5*n),1.,0.);
}
)GLSL";
constexpr char text[]=R"GLSL(
in vec2 coord;
layout(binding=1) uniform sampler2D fresh;
layout(binding=2) uniform sampler2D zBuffer;
layout(binding=3) uniform sampler2D kept;
layout(binding=4) uniform sampler2D moves;
layout(location=31) uniform vec3 was[5]; // moved, right, up, aim, then its two tangents
layout(binding=15) uniform sampler2D keptShade;
layout(location=36) uniform vec3 how;    // 0 copy, 1 start again, 2 carry on; reach of what rides along; frames at rest
layout(location=0) out vec4 result;
layout(location=1) out vec4 shading; // contact darkening, share of open sky, one over the distance
vec3 squeeze(vec3 c){return c/(1.+max(c.r,max(c.g,c.b)));}
vec3 release(vec3 c){return c/max(.002,1.-max(c.r,max(c.g,c.b)));}
vec3 split(vec3 c){return vec3(dot(c,vec3(.25,.5,.25)),dot(c,vec3(.5,0.,-.5)),dot(c,vec3(-.25,.5,-.25)));}
vec3 join(vec3 c){return vec3(c.x+c.y-c.z,c.x+c.z,c.x-c.y-c.z);}
vec3 old(vec2 at){ // sharp enough that repeated carrying does not blur
 vec2 size=1./pixel,p=at*size,c=floor(p-.5)+.5,f=p-c;
 vec2 a=f*(-.5+f*(1.-.5*f)),b=1.+f*f*(-2.5+1.5*f),d=f*(.5+f*(2.-1.5*f)),e=f*f*(-.5+.5*f);
 vec2 m=b+d,mid=(c+d/m)*pixel,lo=(c-1.)*pixel,hi=(c+2.)*pixel;
 vec4 s=vec4(textureLod(kept,vec2(mid.x,lo.y),0.).rgb,1.)*(m.x*a.y)+vec4(textureLod(kept,vec2(lo.x,mid.y),0.).rgb,1.)*(a.x*m.y)
  +vec4(textureLod(kept,mid,0.).rgb,1.)*(m.x*m.y)+vec4(textureLod(kept,vec2(hi.x,mid.y),0.).rgb,1.)*(e.x*m.y)+vec4(textureLod(kept,vec2(mid.x,hi.y),0.).rgb,1.)*(m.x*e.y);
 return max(vec3(0.),s.rgb/s.a);
}
float surface(vec2 p){return nearZ/max(.000001,textureLod(zBuffer,p,0.).r);}
)GLSL"
#include "crease.inc"
R"GLSL(
vec2 earlier(vec3 d){float w=dot(d,was[3]);return w<nearZ?vec2(-1.):.5+.5*vec2(dot(d,was[1])/was[4].x,dot(d,was[2])/was[4].y)/w;}
void main(){
 ivec2 at=ivec2(gl_FragCoord.xy);
 if(how.x<.5){result=vec4(release(texelFetch(kept,at,0).rgb),1.);return;}
 ivec2 last=textureSize(fresh,0)-1;vec2 slip=shake.xy*.5/pixel;
 vec3 sum=vec3(0.),mean=vec3(0.),square=vec3(0.),low=vec3(9.),high=vec3(-9.);float total=0.,front=0.;ivec2 nearest=at;
 for(int y=-1;y<=1;y++)for(int x=-1;x<=1;x++){
  ivec2 q=clamp(at+ivec2(x,y),ivec2(0),last);
  vec3 c=split(squeeze(texelFetch(fresh,q,0).rgb));vec2 o=vec2(x,y)-slip;float w=exp(-2.4*dot(o,o));
  sum+=c*w;total+=w;mean+=c;square+=c*c;if(x*y==0){low=min(low,c);high=max(high,c);}
  float one=texelFetch(zBuffer,q,0).r;if(one>front){front=one;nearest=q;}
 }
 vec3 now=sum/total;float z=nearZ/max(.0000012,front);
 float own=surface(coord);vec4 fall=vec4(creases(own),smoothstep(18000.,52000.,own),1./own,1.);
 vec4 self=texelFetch(moves,nearest,0);bool mover=self.z>.5;
 if(mover)z=-z; // remembered with the picture
 shading=fall;
 // Held meshes use a reserved depth, unrelated to their world position.
 // Neither the sight nor its newly uncovered background can reuse that projection.
 if(how.x<1.5||front>.65){result=vec4(join(now),z);return;}
 mean/=9.;vec3 spread=sqrt(max(vec3(0.),square/9.-mean*mean));
 vec2 n=coord*2.-1.;vec3 ray=(aim+camX*(tanX*n.x)+camY*(tanY*n.y))*z;
 vec2 from=mover?coord+self.xy:earlier(ray*sign(z)+was[0]);float fast=length((from-coord)/pixel);
 vec3 past=split(old(from));bool lost=any(greaterThan(abs(from-.5),vec2(.5)));
 // Ground uncovered by something that moved on has no past here.
 vec4 around=textureGather(kept,from,3);
 // A newly uncovered stationary surface must not inherit a nearer edge.
 if(!mover&&any(lessThan(abs(around),vec4(nearZ/.65))))lost=true;
 if(!mover&&how.z>33.&&all(greaterThan(abs(abs(around)-z),vec4(.09+.025*z))))lost=true;
 for(int k=0;k<4;k++)if(!mover&&around[k]<0.&&z>-around[k]*1.02+.12)lost=true;
 if(!mover&&!lost&&z<how.y){
  // The cabin around the viewer, or the vehicle in front of the camera.
  vec2 turned=earlier(ray);
  for(int k=0;k<2;k++){vec2 t=k==0?coord:turned;if(any(greaterThan(abs(t-.5),vec2(.5))))continue;vec3 c=split(old(t));
   if(lost||dot(abs(c-mean),vec3(1.))<dot(abs(past-mean),vec3(1.))*.8-.002){past=c;fast=length((t-coord)/pixel);from=t;lost=false;}}
 }
 if(lost){result=vec4(join(now),z);return;}
 float moving=smoothstep(.15,6.,fast);
 vec3 room=spread*mix(1.5,1.05,moving)+.0015;vec3 lo=min(mean-room,mix(low,mean,moving)),hi=max(mean+room,mix(high,mean,moving));
 vec3 held=clamp(past,lo,hi);
 // A thin thing missed by this frame is still there: around it the picture is
 // as bright as before. Where a shadow or a car has passed, it is not.
 vec3 round_=vec3(0.),rough=vec3(0.);
 for(int k=0;k<4;k++){vec3 c=split(textureLod(kept,from+(vec2(k&1,k>>1)-.5)*1.3333*pixel,0.).rgb);round_+=c*.25;rough+=c*c*.25;}
 rough=sqrt(max(vec3(0.),rough-round_*round_));
 vec3 apart=abs(round_-mean)-.62*max(spread,rough*1.5);
 float same=1.-smoothstep(.004,.03,max(apart.x,.7*max(apart.y,apart.z)));
 held=mix(held,past,same*mix(1.,.72,moving));
 float rate=mix(.09,mix(max(.035,1./(13.+how.z)),.10,moving),same);if(mover)rate=.12;
 result=vec4(max(vec3(0.),join(mix(held,now,rate))),z);
 vec4 before=textureLod(keptShade,from,0.);float step_=mover?.3:rate;
 shading=mix(before,fall,step_);
}
)GLSL";
static float halton(U i,U base){float f=1,r=0;while(i){f/=base;r+=f*float(i%base);i/=base;}return r;}
// Where this frame looks within its pixels.
static V place(int w,int h,int eye,const Camera& cam){
 if(!on())return shake={};
 if(eye==0)++beat;const U i=beat%16+1;
 // Let a still view finish one full sample cycle, then converge on
 // pixel centres. Reflections and contact shadows use this same offset.
 const auto& b=before[eye];V d=cam.eye-b.cam.eye,v=cam.dir-b.cam.dir;
 const float amp=b.known&&dot(d,d)<1e-8f&&dot(v,v)<1e-10f&&cam.tanHalfY==b.cam.tanHalfY?clamp((32-quiet[eye])/16.f,0,1):1;
 return shake={2*amp*(halton(i,2)-.5f)/float(w),2*amp*(halton(i,3)-.5f)/float(h),1};
}
static bool cut(const Camera& a,const Camera& b){const V d=a.eye-b.eye;return dot(d,d)>45*45||dot(a.dir,b.dir)<.6f||ab(a.tanHalfY/b.tanHalfY-1)>.35f;}
static void resolve(Camera cam,int eye,int w,int h){
 if(!on())return;
 if(wide[eye]!=w||high[eye]!=h){
   wide[eye]=w;high[eye]=h;before[eye].known=false;ActiveTexture(T0+3);
  for(int k=0;k<2;k++){if(!image[eye][k]){GenTextures(1,&image[eye][k]);GenTextures(1,&shade[eye][k]);GenFramebuffers(1,&target[eye][k]);}
   texture(image[eye][k],0x881a,w,h,0x2601);BindFramebuffer(FB,target[eye][k]);FramebufferTexture2D(FB,COLOR,TEX,image[eye][k],0);
   texture(shade[eye][k],0x881a,w,h,0x2601);FramebufferTexture2D(FB,COLOR+1,TEX,shade[eye][k],0);const U both[]={COLOR,COLOR+1};DrawBuffers(2,both);if(!complete("steady picture"))fail("steady picture");}
  if(!moves[eye]){GenTextures(1,&moves[eye]);GenFramebuffers(1,&moveFbo[eye]);}
  texture(moves[eye],0x881a,w,h,0x2600);BindFramebuffer(FB,moveFbo[eye]);FramebufferTexture2D(FB,COLOR,TEX,moves[eye],0);DrawBuffer(COLOR);if(!complete("movement"))fail("movement");
 }
 auto& b=before[eye];const bool fresh=!b.known||cut(cam,b.cam);const int to=turn[eye]^=1;
 {const V e=cam.eye-b.cam.eye,f=cam.dir-b.cam.dir;quiet[eye]=!fresh&&dot(e,e)<1e-8f&&dot(f,f)<1e-10f&&cam.tanHalfY==b.cam.tanHalfY?mn(99,quiet[eye]+1):0;}
 Disable(DEPTH_TEST);Disable(BLEND);BindVertexArray(emptyVao);const V d=cam.eye-b.cam.eye;
 auto prior=[&](){Uniform3f(31,d.x,d.y,d.z);Uniform3f(32,b.cam.right.x,b.cam.right.y,b.cam.right.z);Uniform3f(33,b.cam.up.x,b.cam.up.y,b.cam.up.z);Uniform3f(34,b.cam.dir.x,b.cam.dir.y,b.cam.dir.z);Uniform3f(35,b.cam.tanHalfY*b.cam.aspect,b.cam.tanHalfY,0);};
 BindFramebuffer(FB,moveFbo[eye]);Viewport(0,0,w,h);Clear(0x4000);
 if(listed&&!fresh){
  if(!moveStream)GenBuffers(1,&moveStream);BindBuffer(0x90d2,moveStream);BufferData(0x90d2,sizeof(Mover)*size_t(listed),list,STREAM);BindBufferBase(0x90d2,3,moveStream);
  UseProgram(moveProgram);prior();ActiveTexture(T0+2);BindTexture(TEX,zTex);DrawArraysInstanced(TRIS,0,36,listed);BindBufferBase(0x90d2,3,0);
 }
 listed=0;UseProgram(shader);prior();ActiveTexture(T0+4);BindTexture(TEX,moves[eye]);
 ActiveTexture(T0+1);BindTexture(TEX,colourTex);ActiveTexture(T0+2);BindTexture(TEX,zTex);ActiveTexture(T0+3);BindTexture(TEX,image[eye][!to]);
 Uniform3f(36,fresh?1.f:2.f,mx(2.5f,held),float(quiet[eye]));ActiveTexture(T0+15);BindTexture(TEX,shade[eye][!to]);ActiveTexture(T0+3);
 BindFramebuffer(FB,target[eye][to]);Viewport(0,0,w,h);DrawArrays(TRIS,0,3);
 // Back into the frame, for whatever is quick and bright and comes on top.
 BindFramebuffer(FB,frameFbo);ActiveTexture(T0+3);BindTexture(TEX,image[eye][to]);Uniform3f(36,0,0,0);DrawArrays(TRIS,0,3);ActiveTexture(T0+15);BindTexture(TEX,shade[eye][to]);ActiveTexture(T0+3);
 ActiveTexture(T0);Enable(DEPTH_TEST);b={cam,true};
}
}
