// The horse as it is drawn: one sculpted animal on a skeleton of thirty two joints,
// bare or tacked up, at three distances. studio/horse/bake.mjs makes horse.bin; coats
// and markings are painted on by the shader. x points the way it faces, y up, z right.
namespace HorseModel {
using Figures::Axes;using Figures::about;
enum Bone:U {Pelvis,Barrel,Chest,NeckLow,NeckHigh,Head,Jaw,EarL,EarR,TailA,TailB,TailC,Legs,bones=32};
enum Part:U {Upper,Lower,Cannon,Pastern,Hoof_,perLeg};
constexpr int levels=3,sets=3,most=96;
struct Range {U first,count;};
static Figures::Vert* verts;static U* order;static U nv,ni;static V rest[bones],bit;static Range ranges[sets][levels];
struct Entry {float joint[bones*12];U word[4];float rein[4][4];};static_assert(sizeof(Entry)==1536+80);
struct Seen {V at[bones];Axes turn[bones];V hand[2];U coat,seed;bool tack;V p;};
static Seen seen[most];static int count;static Entry* sent;
static U vao,vbo,ebo,store,shader,shadowShader;static bool missing;static int triangles;
static bool build(){
 if(verts)return true;H f=openf("horse.bin");U h[8];if(!valid(f))return false;
 bool ok=get(f,h,32)&&h[0]==0x5347414eu&&h[1]==1&&h[5]==U(levels)&&h[6]==U(sets)&&h[7]==U(bones)&&h[3]<200000&&h[4]<600000;
 ok=ok&&get(f,rest,sizeof rest)&&get(f,&bit,sizeof bit)&&get(f,ranges,sizeof ranges);
 if(ok){nv=h[3];ni=h[4];verts=make<Figures::Vert>(nv);order=make<U>(ni);ok=get(f,verts,nv*sizeof(Figures::Vert))&&get(f,order,ni*4);}
 closef(f);if(!ok){verts=nullptr;return false;}return true;
}
constexpr char horseVS[]=R"GLSL(
struct Nag {vec4 joint[96];uvec4 word;vec4 rein[4];};
layout(std430,binding=6) readonly buffer Herd {Nag nags[];};
layout(location=0) in vec3 xyz;layout(location=1) in vec2 folded;layout(location=2) in uint code;layout(location=3) in vec4 extra;
layout(location=60) uniform float start;
#ifndef SUN_PASS
out vec3 pos,nrm,q,flow;flat out uint slot,coat,grain;out vec2 vary;
#endif
void main(){
 int who=int(start);uint s=code>>24;vec3 p=xyz/10000.,n=vec3(folded.x,1.-abs(folded.x)-abs(folded.y),folded.y);if(n.y<0.)n.xz=(1.-abs(n.zx))*vec2(n.x<0.?-1.:1.,n.z<0.?-1.:1.);n=normalize(n);
 vec3 at,nn,ff;
 if(s==8u){ // a rein, hung between the bit and the hand
  int k=extra.w>.5?2:0;vec3 a=nags[who].rein[k].xyz,b=nags[who].rein[k+1].xyz,d=b-a;float l=length(d),bow=nags[who].rein[k+1].w*4.*p.x*(1.-p.x),sag=nags[who].rein[k].w*4.*p.x*(1.-p.x);
  vec3 side=normalize(cross(d,vec3(0.,1.,0.))+vec3(1e-5)),up=cross(side,d/max(l,1e-4));nn=normalize(up*p.y+side*p.z);at=a+d*p.x-vec3(0.,sag,0.)+side*bow+up*p.y*.55+side*p.z*1.0;ff=d/max(l,1e-4);
 }else{
  uvec3 b=uvec3(code&255u,(code>>8)&255u,(code>>16)&255u)*3u;float w0=1.-extra.x-extra.y;
  mat3x4 m=mat3x4(nags[who].joint[b.x],nags[who].joint[b.x+1u],nags[who].joint[b.x+2u])*w0;
  if(extra.x>0.)m+=mat3x4(nags[who].joint[b.y],nags[who].joint[b.y+1u],nags[who].joint[b.y+2u])*extra.x;
  if(extra.y>0.)m+=mat3x4(nags[who].joint[b.z],nags[who].joint[b.z+1u],nags[who].joint[b.z+2u])*extra.y;
  at=vec4(p,1.)*m;nn=vec4(n,0.)*m;vec3 t=s==1u||s==9u?vec3(0.,-1.,0.):vec3(-.8,-.6,0.);t-=n*dot(t,n);ff=vec4(t,0.)*m;
 }
#ifdef SUN_PASS
 gl_Position=casterSpace(at+eye);
#else
 pos=at;nrm=nn;q=p;flow=ff;slot=s;coat=nags[who].word.x;grain=nags[who].word.y;vary=extra.zw;gl_Position=camera(at+eye);
#endif
}
)GLSL";
constexpr char horseFS[]=R"GLSL(
in vec3 pos,nrm,q,flow;flat in uint slot,coat,grain;in vec2 vary;
layout(location=0) out vec4 result;
float cell3(vec3 p){p=fract(p*vec3(.1031,.11369,.13787));p+=dot(p,p.yzx+19.19);return fract((p.x+p.y)*p.z);}
float n3(vec3 x){vec3 i=floor(x),f=fract(x);f=f*f*(3.-2.*f);
 return mix(mix(mix(cell3(i),cell3(i+vec3(1,0,0)),f.x),mix(cell3(i+vec3(0,1,0)),cell3(i+vec3(1,1,0)),f.x),f.y),mix(mix(cell3(i+vec3(0,0,1)),cell3(i+vec3(1,0,1)),f.x),mix(cell3(i+vec3(0,1,1)),cell3(i+vec3(1,1,1)),f.x),f.y),f.z);}
void main(){
 vec3 n=normalize(nrm),v=normalize(-pos);float d=length(pos);if(!gl_FrontFacing&&dot(n,v)<0.)n=-n;vec3 flat_=n;
 float s0=float(grain%97u),ao=vary.x,tone=vary.y,rough=.62,shine=.20,sheen=.05,wet=0.;vec3 a=vec3(.5);
 // Along the head from the poll, and out from its front.
 vec2 k=q.xy-vec2(1.045,1.905);float h=dot(k,vec2(.655,-.756)),f=dot(k,vec2(.756,.655));bool head=q.x>.80&&q.y>1.28&&h>-.05;
 // bay, chestnut, dapple grey, black, palomino, piebald, liver chestnut
 const vec3 coats[7]=vec3[7](vec3(.165,.060,.022),vec3(.260,.098,.032),vec3(.400,.410,.420),vec3(.020,.018,.018),vec3(.420,.235,.090),vec3(.022,.019,.018),vec3(.105,.046,.024));
 const vec3 manes[7]=vec3[7](vec3(.014,.011,.010),vec3(.200,.080,.030),vec3(.420,.420,.410),vec3(.012,.011,.011),vec3(.640,.560,.430),vec3(.030,.027,.026),vec3(.075,.036,.022));
 uint c_=min(coat,6u);vec3 own=coats[c_];
 if(slot==0u){
  a=own;float big=n3(q*vec3(3.,3.,3.)+s0),mid=n3(q*9.+s0);a*=.84+.20*big+.14*mid;
  a=mix(a,a*vec3(1.5,1.42,1.3),.40*smoothstep(1.15,.84,q.y)*smoothstep(-.62,-.3,q.x)*smoothstep(.45,.2,q.x)); // paler under the belly
  a=mix(a,a*.72,smoothstep(1.30,1.58,q.y)*(1.-smoothstep(.0,.14,abs(q.z)))*.6);
  float low=smoothstep(.70,.40,q.y+.10*(mid-.5)),muzzle=head?smoothstep(.47,.60,h+.03*(mid-.5)):0.;
  if(c_==0u){a=mix(a,vec3(.014,.011,.010),low*.96);a=mix(a,vec3(.018,.014,.013),muzzle*.9);}
  else if(c_==2u){vec3 g=q*12.5+s0;vec3 i=floor(g),r=fract(g);float best=9.;for(int x=-1;x<2;x++)for(int y=-1;y<2;y++)for(int z=-1;z<2;z++){vec3 o=vec3(x,y,z),w=o+vec3(cell3(i+o),cell3(i+o+7.),cell3(i+o+13.))-r;best=min(best,dot(w,w));}
   float body=smoothstep(.80,1.05,q.y)*(head?0.:1.)*smoothstep(1.02,.7,q.x);a=mix(a,mix(vec3(.50,.51,.515),vec3(.285,.29,.30),smoothstep(.06,.62,sqrt(best)+.22*(mid-.5))),body*.72);a=mix(a,vec3(.085,.085,.09),low*.80);a=mix(a,vec3(.06,.056,.058),muzzle*.9);if(head)a=mix(a,vec3(.58,.58,.57),.5*(1.-muzzle));}
  else if(c_==5u){float patchy=n3(q*vec3(2.1,1.9,1.4)+s0)*.7+n3(q*vec3(4.6,4.1,3.)+s0)*.3;float white=smoothstep(.505,.525,patchy+.10*low)*(head?0.:1.);white=max(white,smoothstep(.52,.44,q.y));a=mix(a,vec3(.70,.67,.62),white);}
  else a=mix(a,vec3(.040,.026,.022),muzzle*.72);
  // White on the face and feet.
  float across=abs(q.z+.008*sin(h*17.+s0));if(head){float star=0.;if(c_==1u||c_==4u||c_==5u||(c_==6u&&(grain&1u)==0u))star=smoothstep(.030+.010*sin(h*11.+s0),.022,across)*smoothstep(-.01,.05,f)*smoothstep(.06,.10,h)*smoothstep(.60,.53,h);
   else if((grain&3u)==1u)star=smoothstep(.030,.024,length(vec2(q.z,(h-.13)*.75)))*step(.0,f);a=mix(a,vec3(.72,.69,.64),star);
   float pink=star*smoothstep(.50,.56,h);a=mix(a,vec3(.52,.30,.26),pink*.8);}
  uint socks=c_==1u||c_==4u?(grain>>3)&15u|4u:(c_==3u||c_==0u||c_==6u)&&(grain&8u)!=0u?4u:0u;uint leg=(q.x>0.?0u:2u)+(q.z>0.?1u:0u);
  if(q.y<.6&&((socks>>leg)&1u)!=0u)a=mix(a,vec3(.70,.67,.62),smoothstep(.245,.215,q.y+.05*(mid-.5)-.10*float((grain>>(8u+leg))&1u)));
  // Short hair, all lying one way, catches the light along it.
  if(d<5.){vec3 g=q*vec3(190.,70.,210.);float hair=n3(g+s0);a*=1.+(hair-.5)*.26*(1.-smoothstep(1.5,5.,d));}
  rough=.50;shine=.34;sheen=.075;
  if(head){ // nostrils and lips are bare and dark, the eyelids too
   float nose=smoothstep(.5,.25,ao)*smoothstep(.50,.54,h);a=mix(a,vec3(.018,.010,.009),nose);float lid=smoothstep(.042,.026,length(vec2(h-.172,f-.046)))*smoothstep(.055,.07,abs(q.z));a=mix(a,a*.34+.004,lid*.85);}
  if(q.y>1.93&&q.x<1.12){float in_=smoothstep(.75,.45,ao);a=mix(a,a*.30,in_);if(c_==0u||c_==2u)a*=mix(1.,.45,smoothstep(2.02,2.06,q.y));}
 }else if(slot==1u||slot==9u){
  a=manes[c_];float run=slot==9u?atan(q.z,q.x+.92)*16.:(q.x-q.y*.9)*74.;float strand=n3(vec3(run,q.y*5.+q.x*4.,s0)),fine=n3(vec3(run*4.3,q.y*9.,s0+5.));a*=(.52+.56*tone)*(.66+.58*strand);if(d<7.)a*=1.+(fine-.5)*.7*(1.-smoothstep(3.,7.,d));
  if(c_==5u)a=mix(a,vec3(.62,.59,.54),smoothstep(.48,.54,n3(vec3(q.x*3.,q.y*3.,s0))));rough=.42;shine=.5;n=normalize(n+flow*(strand-.5)*.5+cross(n,flow)*(strand-.5)*.9);
  if(slot==9u&&q.y<.62&&n3(vec3(run*1.6,q.y*3.,s0+9.))>.35+(q.y-.40)*3.4)discard;
 }else if(slot==2u){a=mix(vec3(.055,.045,.038),vec3(.17,.135,.10),(grain&2u)!=0u?.7:.15)*(.8+.4*n3(vec3(q.x*30.,q.y*190.,q.z*30.)));rough=.42;shine=.35;}
 else if(slot==3u){a=vec3(.014,.007,.004);rough=.07;shine=1.;wet=1.;sheen=0.;ao=max(ao,.8);}
 else if(slot==5u||slot==8u){a=vec3(.060,.022,.009)*(.75+.5*n3(q*34.));if(slot==5u)a*=.8+.3*n3(q*160.);rough=.36;shine=.5;sheen=.02;}
 else if(slot==6u){float weave=.5+.5*sin(q.x*620.)*sin(q.y*620.);a=mix(vec3(.030,.045,.095),vec3(.045,.065,.13),weave*(1.-smoothstep(2.,6.,d)));if(ao<2.){float edge=min(abs(q.y-1.107),9.);if(edge<.012)a=vec3(.55,.52,.45);}rough=.9;shine=0.;sheen=.06;}
 else if(slot==7u){a=vec3(.42,.43,.45);rough=.16;shine=1.;}
 bool hair_=slot==1u||slot==9u;float open=1.,shut=ao;vec3 l=sun,key=sunlight();float lit=dot(n,l),vis=lightAt(eye+pos,flat_,dot(flat_,l)),nl=max(0.,lit);
 vec3 c=key*vis*a*.42*nl*mix(1.,shut,.35);float up=.5+.5*n.y;vec3 ambient=mix(vec3(.20,.175,.15),vec3(.47,.55,.66),up)*skyLight()*shut;c+=a*ambient*1.08;
 vec3 hv=normalize(l+v);float nh=max(0.,dot(n,hv)),nv=clamp(dot(n,v),.04,1.);
 if(slot==0u||slot==1u||slot==9u){vec3 t=normalize(flow+n*(tone-.5)*.15);float th=dot(t,hv),sn=sqrt(max(0.,1.-th*th)),dir=smoothstep(-1.,0.,th);bool hair=slot!=0u;
  c+=key*vis*dir*(nl*.8+.2*max(0.,lit+.25))*((hair?.026:.020)*pow(sn,hair?80.:44.)+(a*(hair?.75:.50)+.006)*pow(sn,hair?20.:11.)*.34)*shut;
  if(!hair)c+=key*vis*nl*pow(nh,24.)*.030*shut;c+=(a*.55+(hair_?.006:.022))*skyLight()*pow(up,2.)*.20*shut;
 }else c+=key*vis*nl*pow(nh,mix(70.,7.,rough))*mix(.30,.012,rough)*(.35+shine)*shut;
 float clear_=smoothstep(-.30,.30,reflect(-v,n).y);c+=clear_*air(reflect(-v,n))*(.02+.9*fifth(1.-nv)*(1.-rough))*(.2+shine)*shut*.8;
 if(wet>0.){c+=key*vis*pow(nh,420.)*2.4+skyLight()*.5*smoothstep(.93,.98,dot(reflect(-v,n),normalize(vec3(.35,.80,.25)+v*.9)));}
 c+=(sheen*(.30+a*1.7))*pow(1.-nv,2.5)*skyLight()*shut*(.15+.85*smoothstep(.15,.65,up));
 for(int j=0;j<32;j+=2){vec4 lamp=lamps[j];if(lamp.w==0.)break;vec3 ray=lamp.xyz-eye-pos;float d2=dot(ray,ray),reach=lamps[j+1].w>1.5?168.:lamps[j+1].w>.5?70.:36.;if(d2>=reach)continue;
  ray*=inversesqrt(max(.0001,d2));float gain=lamp.w*(1.+skyState.w*2.2)*sq(1.-d2/reach)/(.8+.47*d2);c+=lamps[j+1].rgb*lamps[j+1].rgb*gain*a*(max(0.,dot(n,ray))*.9+.06)*mix(1.,shut,.5);}
 for(int j=0;j<4;j++){vec3 ray=flashes[j].xyz-eye-pos;float d2=dot(ray,ray);ray*=inversesqrt(max(.0001,d2));c+=vec3(1.,.47,.16)*min(1.6,max(0.,flashes[j].w)/(1.4+d2))*a*(.12+.88*max(0.,dot(n,ray)));}
 result=vec4(haze(c,v,d),1.);
}
)GLSL";
static bool prepareGpu(){
 using namespace Render::GPU;if(shader&&shadowShader)return true;if(missing)return false;
 if(!build()){missing=true;if(isTest)fail("horse.bin is missing or old: node horse/bake.mjs");return false;}
 shadowShader=program("Horse shadows",horseVS,"void main(){}","#define SUN_PASS 1\n");shader=program("Horses",horseVS,horseFS,"","",shadowing);
 if(!shader||!shadowShader){missing=true;if(isTest)fail("horse program");return false;}
 GenVertexArrays(1,&vao);GenBuffers(1,&vbo);GenBuffers(1,&ebo);GenBuffers(1,&store);BindVertexArray(vao);BindBuffer(ARRAY,vbo);BufferData(ARRAY,size_t(nv)*sizeof(Figures::Vert),verts,0x88e4);
 EnableVertexAttribArray(0);VertexAttribPointer(0,3,0x1402,0,sizeof(Figures::Vert),nullptr);EnableVertexAttribArray(1);VertexAttribPointer(1,2,0x1402,1,sizeof(Figures::Vert),(void*)8);
 EnableVertexAttribArray(2);VertexAttribIPointer(2,1,UINT32,sizeof(Figures::Vert),(void*)12);EnableVertexAttribArray(3);VertexAttribPointer(3,4,0x1401,1,sizeof(Figures::Vert),(void*)16);
 BindBuffer(ELEMENTS,ebo);BufferData(ELEMENTS,size_t(ni)*4,order,0x88e4);BindVertexArray(0);sent=make<Entry>(most);return true;
}
static void begin(){count=0;}
static Seen* add(){return count<most?seen+count++:nullptr;}
static void flush(V eye,bool shadow){
 if(!count||!prepareGpu())return;using namespace Render::GPU;
 for(int i=0;i<count;i++){auto& s=seen[i];auto& e=sent[i];
  for(U b=0;b<bones;b++){const auto& m=s.turn[b];const V o=s.at[b]-eye-m.turn(rest[b]);float* p=e.joint+b*12;for(int k=0;k<3;k++){p[k*4]=(&m.x.x)[k];p[k*4+1]=(&m.y.x)[k];p[k*4+2]=(&m.z.x)[k];p[k*4+3]=(&o.x)[k];}}
  e.word[0]=s.coat;e.word[1]=s.seed;e.word[2]=e.word[3]=0;
  for(int k=0;k<2;k++){const float o=k?1.f:-1.f;const V a=s.at[Head]+s.turn[Head].turn(V{bit.x,bit.y,o*bit.z}-rest[Head])-eye,b=s.hand[k]-eye;const float l=len(b-a);memcpy(e.rein[k*2],&a,12);e.rein[k*2][3]=.03f+.45f*mx(0,1.05f-l);memcpy(e.rein[k*2+1],&b,12);e.rein[k*2+1][3]=.075f*o;}}
 BindBuffer(0x90d2,store);BufferData(0x90d2,size_t(count)*sizeof(Entry),sent,STREAM);BindVertexArray(vao);BindBufferBase(0x90d2,6,store);UseProgram(shadow?shadowShader:shader);Disable(CULL);if(!shadow)triangles=0;
 for(int i=0;i<count;i++){auto& s=seen[i];const float d=len(s.p+V{0,1,0}-eye);if(shadow&&d>90)continue;const int l=mn(2,(d<10?0:d<34?1:2)+shadow);Uniform1f(60,float(i));
  for(int k=0;k<(s.tack?3:1);k++){const auto& r=ranges[k][l];if(r.count){DrawElementsInstanced(TRIS,int(r.count),UINT32,(const void*)(size_t(r.first)*4),1);if(!shadow)triangles+=int(r.count)/3;}}}
 Enable(CULL);BindBufferBase(0x90d2,6,0);BindVertexArray(shadow?boxVao:0);
}
}
