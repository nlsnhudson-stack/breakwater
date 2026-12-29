// Mesh pen, surface shader and draw queue for the weapons on Studio maps.
// Everything is modelled in centimetres, -Z forward, +Y up, +X right, once at
// start. A frame only queues parts with a pose, so moving bolts, belts, rockets
// and planted charges share the same geometry on the card.
namespace ArsenalArt {
enum Material:U {Gunmetal,Paint,Steel,Wood,Rubber,Brass,Cloth,Glass,Glow,Leather,Putty,Hazard,Print,Shine};
struct Vert {V p,n;float wear;U ink,mat;};
constexpr int room=270000;
static Vert* verts;static int total;
struct Part {int first,count;};

struct Pose {
 V o,x,y,z;
 V at(V p) const {return o+x*p.x+y*p.y+z*p.z;}
 V turn(V d) const {return x*d.x+y*d.y+z*d.z;}
 V local(V world) const {V d=world-o;return {dot(d,x)/dot(x,x),dot(d,y)/dot(y,y),dot(d,z)/dot(z,z)};}
 Pose move(V p) const {return {at(p),x,y,z};}
 Pose yaw(float a) const {float c=cosf(a),s=sinf(a);return {o,x*c-z*s,y,x*s+z*c};}
 Pose pitch(float a) const {float c=cosf(a),s=sinf(a);return {o,x,y*c+z*s,z*c-y*s};}
 Pose roll(float a) const {float c=cosf(a),s=sinf(a);return {o,x*c+y*s,y*c-x*s,z};}
 Pose size(float k) const {return {o,x*k,y*k,z*k};}
};
constexpr Pose unit={{0,0,0},{1,0,0},{0,1,0},{0,0,1}};

struct Pen {
 Pose f=unit;U mat=Gunmetal,ink=0x30343a;
 Pen with(U m,U c) const {Pen p=*this;p.mat=m;p.ink=c;return p;}
 Pen on(Pose q) const {Pen p=*this;p.f=q;return p;}
 void point(V p,V n,float w) const {
  if(total>=room){fail("weapon mesh room");return;}
  verts[total++]={f.at(p),norm(f.turn(n)),w,ink,mat};
 }
 void tri(V a,V b,V c,V na,V nb,V nc,float wa=0,float wb=0,float wc=0) const {point(a,na,wa);point(b,nb,wb);point(c,nc,wc);}
 void quad(V a,V b,V c,V d,V na,V nb,V nc,V nd,float wa=0,float wb=0,float wc=0,float wd=0) const {
  tri(a,b,c,na,nb,nc,wa,wb,wc);tri(a,c,d,na,nc,nd,wa,wc,wd);
 }
 // A block with every edge rounded off. Edges carry the wear.
 void box(V c,V s,float r=.18f) const {
  V h=s*.5f;r=mn(r,.48f*mn(s.x,mn(s.y,s.z)));V i=h-V{r,r,r};
  auto corner=[&](int a,float sx,float sy,float sz){
   V p={i.x*sx,i.y*sy,i.z*sz};
   if(a==0)p.x=h.x*sx;else if(a==1)p.y=h.y*sy;else p.z=h.z*sz;
   return c+p;
  };
  auto axis=[](int a,float s){return a==0?V{s,0,0}:a==1?V{0,s,0}:V{0,0,s};};
  for(int k=0;k<2;k++){
   float e=k?1.f:-1.f;
   quad(corner(0,e,-1,-1),corner(0,e,1,-1),corner(0,e,1,1),corner(0,e,-1,1),axis(0,e),axis(0,e),axis(0,e),axis(0,e));
   quad(corner(1,-1,e,-1),corner(1,1,e,-1),corner(1,1,e,1),corner(1,-1,e,1),axis(1,e),axis(1,e),axis(1,e),axis(1,e));
   quad(corner(2,-1,-1,e),corner(2,1,-1,e),corner(2,1,1,e),corner(2,-1,1,e),axis(2,e),axis(2,e),axis(2,e),axis(2,e));
   for(int j=0;j<2;j++){
    float g=j?1.f:-1.f;
    quad(corner(0,e,g,-1),corner(0,e,g,1),corner(1,e,g,1),corner(1,e,g,-1),axis(0,e),axis(0,e),axis(1,g),axis(1,g),1,1,1,1);
    quad(corner(1,-1,e,g),corner(1,1,e,g),corner(2,1,e,g),corner(2,-1,e,g),axis(1,e),axis(1,e),axis(2,g),axis(2,g),1,1,1,1);
    quad(corner(0,e,-1,g),corner(0,e,1,g),corner(2,e,1,g),corner(2,e,-1,g),axis(0,e),axis(0,e),axis(2,g),axis(2,g),1,1,1,1);
    for(int m=0;m<2;m++){float t=m?1.f:-1.f;tri(corner(0,e,g,t),corner(1,e,g,t),corner(2,e,g,t),axis(0,e),axis(1,g),axis(2,t),1,1,1);}
   }
  }
 }
 // Turned work: distance along the axis and radius, pair by pair.
 void lathe(V a,V along,const float (*s)[2],int n,int steps=20,bool facets=false) const {
  V d=norm(along),x=norm(cross(ab(d.y)>.94f?V{1,0,0}:V{0,1,0},d)),y=cross(d,x);
  for(int k=0;k+1<n;k++){
   float z0=s[k][0],r0=s[k][1],z1=s[k+1][0],r1=s[k+1][1],dz=z1-z0,dr=r1-r0,l=__builtin_sqrtf(dz*dz+dr*dr);
   if(l<1e-5f)continue;
   float out=dz/l,up=-dr/l,wear=l<.5f?1.f:0.f;
   for(int i=0;i<steps;i++){
    float t0=6.28318531f*i/steps,t1=6.28318531f*(i+1)/steps,tm=.5f*(t0+t1);
    V u=x*cosf(t0)+y*sinf(t0),v=x*cosf(t1)+y*sinf(t1),m=x*cosf(tm)+y*sinf(tm);
    V nu=(facets?m:u)*out+d*up,nv=(facets?m:v)*out+d*up;
    quad(a+d*z0+u*r0,a+d*z0+v*r0,a+d*z1+v*r1,a+d*z1+u*r1,nu,nv,nv,nu,wear,wear,wear,wear);
   }
  }
 }
 // A closed bar with softened ends.
 void rod(V a,V b,float r,float e=-1,int steps=18,float soft=-1) const {
  if(e<0)e=r;float l=len(b-a);if(soft<0)soft=mn(.12f,mn(r,l)*.3f);
  float s[6][2]={{0,0},{0,mx(0,r-soft)},{soft,r},{l-soft,e},{l,mx(0,e-soft)},{l,0}};
  lathe(a,b-a,s,6,steps);
 }
 void ring(V a,V along,float inner,float outer,float width,int steps=22) const {
  float b=mn(.12f,width*.2f),s[7][2]={{0,inner},{0,outer-b},{b,outer},{width-b,outer},{width,outer-b},{width,inner},{0,inner}};
  lathe(a,along,s,7,steps);
 }
 void ball(V c,V r,int steps=14) const {
  int m=steps/2;
  auto at=[&](int i,int j,V& p,V& n){
   float a=6.28318531f*i/steps,b=3.14159265f*j/m;V u={sinf(b)*cosf(a),-cosf(b),sinf(b)*sinf(a)};
   p=c+V{u.x*r.x,u.y*r.y,u.z*r.z};n=norm(V{u.x/r.x,u.y/r.y,u.z/r.z});
  };
  for(int j=0;j<m;j++)for(int i=0;i<steps;i++){
   V p[4],n[4];at(i,j,p[0],n[0]);at(i+1,j,p[1],n[1]);at(i+1,j+1,p[2],n[2]);at(i,j+1,p[3],n[3]);
   quad(p[0],p[1],p[2],p[3],n[0],n[1],n[2],n[3]);
  }
 }
 // A bent tube through a list of points.
 void pipe(const V* p,int n,float r,int steps=8) const {
  for(int i=0;i+1<n;i++){
   float l=len(p[i+1]-p[i]),s[2][2]={{0,r},{l,r}};lathe(p[i],p[i+1]-p[i],s,2,steps);
   ball(p[i],{r,r,r},steps);
  }
  ball(p[n-1],{r,r,r},steps);
 }
 // A convex side profile (z,y) cut from sheet or cast to a width across x.
 void slab(const float (*s)[2],int n,float x,float width,float bevel=.3f) const {
  V out[16],in[16],nrm[16];V mid={};
  for(int i=0;i<n;i++)mid+=V{0,s[i][1],s[i][0]}*(1.f/n);
  for(int i=0;i<n;i++){
   V a={0,s[i][1],s[i][0]},b={0,s[(i+1)%n][1],s[(i+1)%n][0]},e=b-a;
   V q=norm(V{0,e.z,-e.y});if(dot(q,(a+b)*.5f-mid)<0)q=-q;nrm[i]=q;out[i]=a;
  }
  for(int i=0;i<n;i++){V a=nrm[(i+n-1)%n],b=nrm[i];in[i]=out[i]-(a+b)*(bevel/mx(.3f,1+dot(a,b)));}
  float h=width*.5f,k=h-bevel;
  for(int i=0;i<n;i++){
   int j=(i+1)%n;V q=nrm[i];
   quad(out[i]+V{x-k,0,0},out[j]+V{x-k,0,0},out[j]+V{x+k,0,0},out[i]+V{x+k,0,0},q,q,q,q);
   for(int g=-1;g<=1;g+=2){
    V side={float(g),0,0};
    quad(out[i]+V{x+k*g,0,0},out[j]+V{x+k*g,0,0},in[j]+V{x+h*g,0,0},in[i]+V{x+h*g,0,0},q,q,side,side,1,1,1,1);
    if(i&&j)tri(in[0]+V{x+h*g,0,0},in[i]+V{x+h*g,0,0},in[j]+V{x+h*g,0,0},side,side,side);
   }
  }
 }
 void bolt(V p,V out,float r=.55f) const {
  float s[5][2]={{0,r},{.22f,r},{.32f,r*.86f},{.32f,r*.36f},{.14f,0}};lathe(p,out,s,5,6,true);
 }
};
// Shaping ends with one call, so a part is the range between two marks.
template<class F> static Part shape(F&& make){int from=total;make();return {from,total-from};}

// Fire at a muzzle and behind a motor: soft, bright, and added to the picture.
// Kind 0 is the star at the mouth, seen along the barrel, 1 a jet along a line,
// 2 the round flash of a rocket leaving, 3 the dull glow of a hot barrel.
struct Flame {V p,along;float width,power,seed;int kind;float hand;};
static Flame flames[128];static int burning;static U flameShader;
constexpr char flameVS[]=R"GLSL(
layout(location=40) uniform vec3 at;
layout(location=41) uniform vec3 along;
layout(location=42) uniform vec3 how; // width, power, seed
layout(location=43) uniform vec3 what; // kind, in the hand
out vec2 uv;
void main(){
 const int corners[6]=int[6](0,1,2,2,1,3);int k=corners[gl_VertexID];uv=vec2(k&1,k>>1)*2.-1.;
 vec3 p;
 if(what.x==1.||what.x==3.){
  vec3 mid=at+along*.5,side=normalize(cross(along,mid-eye)+vec3(1.e-5))*how.x;
  float s=uv.x*.5+.5;p=at+along*s+side*uv.y;
 }else p=at+along*.35+(camX*uv.x+camY*uv.y)*how.x;
 gl_Position=camera(p);if(what.y>.5)gl_Position.z=.66*gl_Position.w+.0042;
}
)GLSL";
constexpr char flameFS[]=R"GLSL(
in vec2 uv;
layout(location=0) out vec4 result;
layout(location=42) uniform vec3 how;
layout(location=43) uniform vec3 what;
void main(){
 float s=how.z,f=0.;vec3 c;
 if(what.x==1.){
  float t=uv.x*.5+.5,rough=.6*noise(vec2(t*5.-s*9.,uv.y*1.5+s*3.))+.4*noise(vec2(t*13.-s*21.,uv.y*3.7+s));
  float wide=(.30+1.1*t)*(1.-t*t)*smoothstep(-.02,.10,t)+.03;
  f=(1.-smoothstep(.15,1.,abs(uv.y)/max(.02,wide*1.25)))*(1.-smoothstep(.45,1.,t+.55*(rough-.5)));
  f*=.55+.9*rough;
 }else if(what.x==3.){f=.30*(1.-uv.y*uv.y)*smoothstep(1.,.2,uv.x)*smoothstep(-1.,-.8,uv.x);result=vec4(vec3(1.,.10,.008)*f*how.y,1.);return;}
 else{
  float r=length(uv),a=atan(uv.y,uv.x)*.15915494+.5;
  // Uneven tongues round the mouth. The noise closes on itself at the seam.
  float tongue=what.x==2.?.55+.45*noise(uv*2.6+s*17.):mix(noise(vec2(a*9.,s*13.)),noise(vec2((a-1.)*9.,s*13.)),smoothstep(.8,1.,a));
  float reach=what.x==2.?.55+.45*tongue:.16+.90*tongue*tongue;
  f=pow(max(0.,1.-r/max(.05,reach)),1.35);
  f=f*(.75+.5*noise(uv*6.+s*29.))+.55*exp(-r*r*(what.x==2.?9.:34.));
 }
 c=mix(vec3(1.9,.24,.012),vec3(4.6,1.5,.16),smoothstep(.08,.45,f));c=mix(c,vec3(8.5,6.2,3.6),smoothstep(.42,1.,f));
 result=vec4(c*f*how.y,1.);
}
)GLSL";
static bool inHand;
static void flame(int kind,V p,V along,float width,float power,float seed){
 if(burning<128&&power>.01f)flames[burning++]={p,along,width,power,seed-float(int(seed)),kind,inHand?1.f:0.f};
}
static U vao,vbo,shader,shadowShader;static int uploaded;
constexpr char armsVS[]=R"GLSL(
layout(location=0) in vec3 xyz;
layout(location=1) in vec3 normal;
layout(location=2) in float worn;
layout(location=3) in uvec2 paint;
layout(location=40) uniform vec3 place[4];
layout(location=44) uniform vec3 mode;
out vec3 pos,nrm,q;out float wear;flat out uint mat;flat out vec3 dye;
void main(){
 vec3 offset=place[1]*xyz.x+place[2]*xyz.y+place[3]*xyz.z;
 pos=(place[0]-eye)+offset;q=xyz;wear=worn;mat=paint.y;dye=linearPaint(rgb(paint.x));
 nrm=place[1]*(normal.x/dot(place[1],place[1]))+place[2]*(normal.y/dot(place[2],place[2]))+place[3]*(normal.z/dot(place[3],place[3]));
 float depth=dot(pos,aim);gl_Position=vec4(dot(pos,camX)/tanX+shake.x*depth,dot(pos,camY)/tanY+shake.y*depth,nearZ,depth);
 if(mode.x>.5)gl_Position.z=.66*gl_Position.w+.004;
}
)GLSL";
constexpr char armsFS[]=R"GLSL(
in vec3 pos,nrm,q;in float wear;flat in uint mat;flat in vec3 dye;
layout(location=0) out vec4 result;
layout(location=40) uniform vec3 place[4];
layout(location=44) uniform vec3 mode; // in the hand, glow, open sky
layout(location=45) uniform vec3 tint;
float cell3(vec3 p){p=fract(p*vec3(.1031,.11369,.13787));p+=dot(p,p.yzx+19.19);return fract((p.x+p.y)*p.z);}
float n3(vec3 x){
 vec3 i=floor(x),f=fract(x);f=f*f*(3.-2.*f);
 return mix(mix(mix(cell3(i),cell3(i+vec3(1,0,0)),f.x),mix(cell3(i+vec3(0,1,0)),cell3(i+vec3(1,1,0)),f.x),f.y),
            mix(mix(cell3(i+vec3(0,0,1)),cell3(i+vec3(1,0,1)),f.x),mix(cell3(i+vec3(0,1,1)),cell3(i+vec3(1,1,1)),f.x),f.y),f.z);
}
float fbm(vec3 p){return .57*n3(p)+.29*n3(p*2.13+7.)+.14*n3(p*4.31+3.);}
// Growth rings cut along the handle give long, slightly wandering lines.
float woodRings(vec3 p){
 vec2 c=p.xz+vec2(3.1,1.7)+.5*vec2(n3(vec3(p.xz*.4,p.y*.05)),n3(vec3(p.zx*.4,p.y*.05+9.)));
 return fract(length(c)*2.1+.7*n3(vec3(p.xz*.7,p.y*.035)));
}
float height(vec3 p){
 if(mat==0u)return .012*n3(p*17.)+.02*n3(p*5.);
 if(mat==1u)return .010*n3(p*11.)+.035*smoothstep(.57,.66,.75*fbm(p*1.3)+.3*wear);
 if(mat==2u)return .10*fbm(p*.9)+.018*n3(p*8.);
 if(mat==3u)return .035*woodRings(p)+.02*n3(vec3(p.xz*19.,p.y*.8));
 if(mat==4u){
  vec3 k=abs(fract(vec3(p.x+p.y+p.z,p.y-p.z+p.x,p.y)*1.25)-.5);
  return .10*smoothstep(.05,.24,min(k.x,k.y))+.02*n3(p*13.);
 }
 if(mat==6u){vec3 k=sin(p*vec3(15.,15.,15.));return .022*(k.x*k.y+k.y*k.z)+.22*fbm(p*vec3(.45,.45,.3));}
 if(mat==9u)return .06*fbm(p*2.7)+.03*n3(p*9.);
 if(mat==10u)return .28*fbm(p*vec3(1.6,.55,1.6))+.05*n3(p*vec3(6.,2.,6.));
 return 0.;
}
void main(){
 if(mode.x>1.5&&length(vec2(dot(pos,camX),dot(pos,camY)))<.79*min(tanX,tanY)*dot(pos,aim))discard;
 vec3 n=normalize(nrm),v=normalize(-pos);
 float d=length(pos);
 if(dot(n,v)<0.)n=-n;
 vec3 face=n;
 if(d<5.){
  // Finite differences in the object's own frame, projected on the surface.
  const float e=.05;float h=height(q);
  vec3 g=vec3(height(q+vec3(e,0,0))-h,height(q+vec3(0,e,0))-h,height(q+vec3(0,0,e))-h)/e;
  vec3 w=normalize(place[1])*g.x+normalize(place[2])*g.y+normalize(place[3])*g.z;
  w-=n*dot(w,n);n=normalize(n-w*(1.-smoothstep(3.,5.,d))*(1.-smoothstep(.035,.20,length(fwidth(q)))));
  if(dot(n,v)<0.05)n=normalize(n+v*(.06-dot(n,v)));
 }
 float grime=fbm(q*.21+11.),patchy=fbm(q*1.3),chip=smoothstep(.60,.70,.75*patchy+.30*wear);
 float streak=smoothstep(.80,.90,n3(vec3(q.xy*6.,q.z*.35)))*smoothstep(.45,.7,n3(q*.31+4.));
 vec3 a=dye;float metal=0.,rough=.6,emit=0.,sheen=0.;
 if(mat==0u){
  a=dye*(.72+.5*grime);metal=.62;rough=.43+.16*n3(q*7.);
  float bare=max(smoothstep(.58,.78,.62*fbm(q*.55+3.)+.16*n3(q*5.)+.22*wear)*.7,streak*.4);
  a=mix(a,vec3(.42,.41,.39),bare);metal=mix(metal,1.,bare);rough=mix(rough,.27,bare);
 }else if(mat==1u||mat==11u||mat==12u){
  if(mat==11u){
   float s=fract((q.y+q.z)*.16);
   a=mix(vec3(.62,.36,.02),vec3(.018),smoothstep(.49,.51,s)-smoothstep(.99,1.,s));
  }
  if(mat==12u){
   // A stencilled plate: a heading, rows of small type and a border.
   vec2 u=vec2(q.z,q.y)*1.55;vec2 c=floor(u*vec2(2.6,1.4));
   float line=step(.34,fract(u.y*1.4))*step(.22,fract(u.x*2.6))*step(.32,hash(c+3.));
   a=mix(dye,vec3(.03),line*.86);
  }
  a*=.76+.46*grime;rough=.47+.22*n3(q*3.);
  a=mix(a,a*vec3(.72,.66,.58),smoothstep(.5,.75,fbm(q*.6+2.))*.6);
  float primer=smoothstep(.555,.63,.75*patchy+.30*wear);
  a=mix(a,a*.42+vec3(.05,.045,.04),primer*.8);
  a=mix(a,vec3(.33,.32,.31),chip);metal=chip;rough=mix(rough,.34,chip);
 }else if(mat==2u){
  a=mix(vec3(.30,.29,.28),vec3(.52,.51,.49),smoothstep(.35,.62,patchy));
  a=mix(a,vec3(.20,.105,.055),smoothstep(.60,.72,fbm(q*.8+5.))*.55*(1.-wear));
  a=mix(a,vec3(.60,.59,.57),max(wear*.8,streak*.6));metal=.95;rough=.36+.22*n3(q*4.)-.10*wear;
  a*=dye*2.;
 }else if(mat==3u){
  float ring=woodRings(q),pore=smoothstep(.62,.8,n3(vec3(q.xz*23.,q.y*1.1)));
  a=mix(dye*1.18,dye*vec3(.66,.52,.40),smoothstep(.35,.95,ring)*.8);
  a*=1.-.34*pore;a*=.80+.36*grime;
  a=mix(a,a*vec3(.42,.36,.31),smoothstep(-6.,-20.,q.y)*.55+smoothstep(28.,38.,q.y)*.5);
  rough=.42+.18*n3(q*3.);
 }else if(mat==4u){a=dye*(.75+.5*grime);a=mix(a,a+.035,wear*.7);rough=.74;}
 else if(mat==5u){a=vec3(.70,.43,.14)*(.72+.5*patchy);metal=1.;rough=.25+.2*n3(q*5.);}
 else if(mat==6u){a=tint.x>=0.?mix(dye,tint,step(.9,dye.b)):dye;a*=(.74+.44*grime)*(.88+.12*sin(q.x*15.)*sin(q.y*15.));rough=.92;sheen=.09;}
 else if(mat==7u){a=vec3(.008,.012,.02);rough=.05;}
 else if(mat==8u){a=dye*.2;emit=mode.y;rough=.3;}
 else if(mat==9u){a=dye*(.68+.6*grime);a=mix(a,a*1.9+.01,smoothstep(.62,.8,n3(q*2.1)) *.35);rough=.60;sheen=.03;}
 else if(mat==10u){a=dye*(.82+.34*patchy);rough=.36+.16*n3(q*2.);}
 else {a=tint.x>=0.?tint:dye;emit=mode.y;metal=0.;}
 vec3 l=sun,key=sunlight();
 float nl=max(0.,dot(n,l)),vis=lightAt(eye+pos,face,dot(face,l)),nv=max(.04,dot(n,v));
 vec3 f0=mix(vec3(.042),a,metal),body=a*(1.-metal);
 vec3 h=normalize(l+v);float nh=max(0.,dot(n,h)),a2=sq(sq(rough));
 float D=a2/(3.1416*sq(nh*nh*(a2-1.)+1.)),k=sq(rough+1.)/8.,G=1./((nl*(1.-k)+k)*(nv*(1.-k)+k)*4.);
 vec3 F=f0+(1.-f0)*fifth(1.-max(0.,dot(h,v)));
 vec3 c=key*vis*nl*(.42*body+min(vec3(9.),F*D*G)*.34);
 float up=.5+.5*n.y,open=mode.z;
 vec3 ambient=mix(vec3(.17,.15,.13),vec3(.47,.55,.66),up)*skyLight()*open;
 c+=body*ambient;
 vec3 r=reflect(-v,n);
 vec3 env=mix(vec3(.115,.10,.088)*skyLight(),air(r),smoothstep(-.10-.5*rough,.14+.5*rough,r.y));
 env=mix(env,ambient*.8,rough*.55);
 // Bare metal under a blue sky still reads as steel, not as blue paint.
 env=mix(env,vec3(dot(env,vec3(.3,.55,.15)))*vec3(1.04,1.,.95),.72);
 vec3 Fr=f0+(max(vec3(1.-rough),f0)-f0)*fifth(1.-nv);
 c+=env*Fr*mix(1.,.62,rough)*mix(.35,1.,open);
 c+=sheen*pow(1.-nv,3.)*skyLight()*open;
 // A little of the wearer's own torch glow keeps the kit readable at night.
 c+=(body+.35*f0)*vec3(.052,.050,.046)*(.4+.6*max(0.,dot(n,normalize(v+.4*camY))));
 for(int j=0;j<32;j+=2){
  vec4 lamp=lamps[j];if(lamp.w==0.)break;
  vec3 ray=lamp.xyz-eye-pos;float d2=dot(ray,ray),reach=lamps[j+1].w>1.5?168.:lamps[j+1].w>.5?70.:36.;
  if(d2>=reach)continue;
  ray*=inversesqrt(max(.0001,d2));
  float gain=lamp.w*(1.+skyState.w*2.2)*sq(1.-d2/reach)/(.8+.47*d2),b=max(0.,dot(n,ray));
  float s=pow(max(0.,dot(r,ray)),mix(90.,7.,rough));
  c+=lamps[j+1].rgb*lamps[j+1].rgb*gain*(body*b*.9+f0*s*mix(3.4,.5,rough));
 }
 for(int j=0;j<4;j++){
  vec3 ray=flashes[j].xyz-eye-pos;float d2=dot(ray,ray);ray*=inversesqrt(max(.0001,d2));
  float gain=min(1.6,max(0.,flashes[j].w)/(1.4+d2));
  c+=vec3(1.,.47,.16)*gain*(body*(.12+.88*max(0.,dot(n,ray)))+f0*pow(max(0.,dot(r,ray)),mix(60.,6.,rough))*1.6);
 }
 if(emit>0.)c=mat==8u?c+dye*emit*(.55+.65*nv):a*emit;
 if(mode.x<.5)c=haze(c,v,d);
 result=vec4(c,1.);
}
)GLSL";
static bool prepareGpu(){
 using namespace Render::GPU;
 if(shader&&shadowShader&&uploaded==total)return true;
 if(!shader){
  shadowShader=program("Weapon shadows","layout(location=0) in vec3 xyz;layout(location=40) uniform vec3 place[4];void main(){gl_Position=casterSpace(place[0]+place[1]*xyz.x+place[2]*xyz.y+place[3]*xyz.z);}",sunFS);
  shader=program("Weapons",armsVS,armsFS,"","",shadowing);
  if(!shader||!shadowShader){if(isTest)fail("weapon program");return false;}
  GenVertexArrays(1,&vao);GenBuffers(1,&vbo);
 }
 BindVertexArray(vao);BindBuffer(ARRAY,vbo);BufferData(ARRAY,size_t(total)*sizeof(Vert),verts,STREAM);
 EnableVertexAttribArray(0);VertexAttribPointer(0,3,FLOAT32,0,sizeof(Vert),nullptr);
 EnableVertexAttribArray(1);VertexAttribPointer(1,3,FLOAT32,0,sizeof(Vert),(void*)12);
 EnableVertexAttribArray(2);VertexAttribPointer(2,1,FLOAT32,0,sizeof(Vert),(void*)24);
 EnableVertexAttribArray(3);VertexAttribIPointer(3,2,UINT32,sizeof(Vert),(void*)28);
 uploaded=total;return true;
}
struct Item {Part part;Pose pose;float hand,glow;V tint;};
static bool lookingThrough;
static Item items[1400];static int queued;static float openSky=1;
static V sleeveTint={-1,0,0};
static void put(Part p,Pose at,float glow=1){
 if(queued<1400&&p.count)items[queued++]={p,at,inHand?(lookingThrough?2.f:1.f):0.f,glow,sleeveTint};
}
static void burn(){
 using namespace Render::GPU;
 if(!flameShader&&!(flameShader=program("Flames",flameVS,flameFS))){if(isTest)fail("flame program");burning=0;return;}
 BindVertexArray(emptyVao);UseProgram(flameShader);Disable(CULL);Enable(BLEND);BlendFunc(1,1);DepthMask(0);
 for(int i=0;i<burning;i++){auto& f=flames[i];Uniform3f(40,f.p.x,f.p.y,f.p.z);Uniform3f(41,f.along.x,f.along.y,f.along.z);Uniform3f(42,f.width,f.power,f.seed);Uniform3f(43,float(f.kind),f.hand,0);DrawArrays(TRIS,0,6);}
 DepthMask(1);Disable(BLEND);Enable(CULL);burning=0;
}
static void flushParts(bool shadow){
 if(!queued)return;
 if(prepareGpu()){
  using namespace Render::GPU;
  Disable(CULL);BindVertexArray(vao);UseProgram(shadow?shadowShader:shader);
  for(int i=0;i<queued;i++){
   auto& q=items[i];if(shadow&&q.hand>0)continue;
   const V* p=&q.pose.o;for(int j=0;j<4;j++)Uniform3f(40+j,p[j].x,p[j].y,p[j].z);
   if(!shadow){Uniform3f(44,q.hand,q.glow,openSky);Uniform3f(45,q.tint.x,q.tint.y,q.tint.z);}
   DrawArrays(TRIS,q.part.first,q.part.count);
  }
  Enable(CULL);if(shadow)BindVertexArray(boxVao);
 }
 queued=0;
}
static void flush(bool shadow){flushParts(shadow);if(shadow)burning=0;else if(burning)burn();}
}
