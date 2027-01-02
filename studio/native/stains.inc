// Blood on the ground and on walls, and drops of it on their way there. How much is
// a choice in the settings: Off, Some (marks on people and a few drops) or Full.
// There is room for so many marks; when it is full the oldest go first.
namespace Stain {
static float flatLen(V a){return a.x*a.x+a.z*a.z;}
static int much(){return Quality::picks.blood;}
enum Kind {Dot,Splat,Pool,Flying,Palm,Sole};
struct Mark {V p;float size;V n;float want,seed,born;B kind;bool used;U of;};
struct Drop {V p,v;float size;int left;U seed;};
constexpr int most=640,dropMost=360;static Mark mark[most];static int next,used;static Drop drop[dropMost];static int drops;
static void clear(){memset((void*)mark,0,sizeof mark);next=used=drops=0;}
static Mark* put(V p,V n,float size,Kind kind,U of=0,float want=0){
 if(much()<2)return nullptr;auto& m=mark[next];next=(next+1)%most;used=mn(most,used+1);m={p,size,norm(n),want,Phys::noise(U(p.x*911.f)+U(p.z*353.f)*7u+U(simTick)),float(simTick)/60.f,B(kind),true,of};return &m;
}
static Mark* poolOf(U of){for(int i=0;i<used;i++)if(mark[i].used&&mark[i].kind==Pool&&mark[i].of==of)return mark+i;return nullptr;}
static void fling(V p,V v,float size,U seed){if(much()<2||drops>=dropMost)return;drop[drops++]={p,v,size,95,seed};}
// A burst of drops along `dir`, and a finer mist all round it.
static void spray(V p,V dir,float speed,int n,U seed){for(int i=0;i<n;i++){const U k=Phys::mix(seed+U(i)*97u);auto r=[&](U q){return Phys::noise(k+q)*2-1;};const float a=.35f+.65f*Phys::noise(k+5);fling(p+V{r(1),r(2),r(3)}*.03f,dir*(speed*a)+V{r(6),r(7)*.8f+.35f,r(8)}*(speed*.30f),.007f+.013f*Phys::noise(k+9)*Phys::noise(k+10),k);}}
// `floor` finds the ground under a drop, `wall` whether something stands where it is.
template<class G,class W> static void step(G floor,W wall){
 for(int i=0;i<drops;){auto& d=drop[i];const V was=d.p;d.v.y-=9.81f/60;d.v=d.v*.992f;d.p+=d.v/60;bool gone=--d.left<=0;
  if(!gone&&wall(d.p)){V n=ab(d.v.x)>ab(d.v.z)?V{d.v.x>0?-1.f:1.f,0,0}:V{0,0,d.v.z>0?-1.f:1.f};if(ab(d.v.y)>mx(ab(d.v.x),ab(d.v.z))*1.5f)n={0,d.v.y>0?-1.f:1.f,0};if(d.seed%2==0)put(was,n,d.size*2.2f,Dot);gone=true;}
  if(!gone&&d.v.y<0&&(d.left&1)){const float y=floor(d.p+V{0,.10f,0},.10f+mx(.06f,-d.v.y/30));if(y>-900&&d.p.y<=y+.03f){if(d.seed%3!=0)put({d.p.x,y,d.p.z},{0,1,0},d.size*(1.8f+2*Phys::noise(d.seed)),Dot);gone=true;}}
  if(gone)d=drop[--drops];else ++i;}
 for(int i=int(U(simTick)%8u);i<used;i+=8){auto& m=mark[i];if(!m.used)continue;if(m.size<m.want)m.size=mn(m.want,m.size+.006f+(m.want-m.size)*.035f);
  // What it was on has been knocked away.
  if((simTick/8+i)%12==0&&(m.n.y>.7f?floor(m.p+V{0,.12f,0},.3f)<-900:!wall(m.p-m.n*.06f)))m.used=false;}
}
struct Row {V p;float size;V n;float kind;float seed,age,left,pad;};
static U shader,vao,stream;static bool failed;
static bool ready(){
 using namespace Render::GPU;if(shader)return true;if(failed)return false;
 shader=program("Stains",R"GLSL(
 layout(location=0) in vec4 at;layout(location=1) in vec4 way;layout(location=2) in vec4 kind;
 out vec2 uv;out vec3 pos;flat out vec3 normal;flat out vec4 what;
 void main(){
  int j=gl_VertexID%6;vec2 c=vec2((j==0||j==2||j==3)?-1.:1.,(j==2||j==3||j==5)?1.:-1.);uv=c;what=vec4(way.w,kind.xyz);
  vec3 n=normalize(way.xyz),p;
  if(way.w==3.){vec3 look=normalize(at.xyz-eye),along=way.xyz-look*dot(way.xyz,look);float l=length(along);along=l>.01?along/l:vec3(0.,1.,0.);vec3 side=normalize(cross(look,along));p=at.xyz+(along*c.x*(1.+min(4.,l*.35))+side*c.y)*at.w;n=-look;}
  else{vec3 a=normalize(abs(n.y)>.7?cross(n,vec3(0.,0.,1.)):cross(n,vec3(0.,1.,0.))),b=cross(n,a);float t=abs(n.y)>.7?kind.x*6.283:0.;vec3 u=a*cos(t)+b*sin(t),w=cross(n,u);p=at.xyz+(u*c.x+w*c.y)*at.w*1.35+n*(.008+.0016*length(at.xyz-eye));}
  normal=n;pos=p-eye;gl_Position=camera(p);
 }
 )GLSL",R"GLSL(
 in vec2 uv;in vec3 pos;flat in vec3 normal;flat in vec4 what;
 layout(location=0) out vec4 result;
 void main(){
  float d=length(pos),s=what.y*61.;vec2 p=uv*1.35;float r=length(p),t=atan(p.y,p.x),in_;
  bool pool=what.x>1.5&&what.x<2.5;
  float grain=pool?noise(p*46.+s):.5;
  if(what.x>3.5){
   // The local X axis points along the person's direction of travel.
   float stamp;
   if(what.x<4.5){
    stamp=length((p+vec2(.21,0.))*vec2(2.7,2.35));
    for(int i=0;i<4;i++){
     float y=(float(i)-1.5)*.19;
     stamp=min(stamp,length((p-vec2(.35-.33*abs(y),y))*vec2(2.6+float(i)*.29,14.)));
    }
    stamp=min(stamp,length((p-vec2(.06,.46))*vec2(4.,10.)));
   }else{
    stamp=min(length((p-vec2(.36,0.))*vec2(1.69,2.98)),length((p+vec2(.58,0.))*vec2(3.25,3.44)));
   }
   float tread=what.x>4.5?.48+.52*smoothstep(.12,.32,abs(fract(p.x*6.)-.5)):1.;
   in_=(1.-smoothstep(.72,1.,stamp))*tread*smoothstep(.19,.68,noise(p*24.+s))*.78;
  }
  else if(what.x>2.5){in_=1.-smoothstep(.6,1.,length(uv));}
  else if(pool){
   // A darker centre, broken rim and small spots caught in the ground texture.
   vec2 axis=vec2(cos(t),sin(t));
   float edge=.75+.38*(noise(axis*1.6+s)-.5)+.20*(noise(axis*4.5+s*2.)-.5);
   edge+=.078*(noise(p*16.+s)-.5)+.045*(grain-.5);
   float rim=1.-smoothstep(edge-.11,edge+.018,r);
   float spots=smoothstep(.63,.85,noise(p*31.+s))*(1.-smoothstep(edge,edge+.14,r));
   in_=max(rim*(.72+.27*grain),spots*.74);
  }
  else if(what.x>.5){ // a splash: a middle, with spokes and spots thrown out of it
   float ray=noise(vec2(t*3.2+s,s)),edge=.34+.62*ray*ray;in_=1.-smoothstep(edge-.06,edge,r);
   vec2 g=p*5.+s,c=floor(g);vec2 o=vec2(noise(c*1.7+3.),noise(c*2.3+9.));float spot=step(.52,noise(c*3.1+s))*(1.-smoothstep(.10,.16+.22*o.x,length(fract(g)-.25-.5*o)));in_=max(in_,spot*(1.-smoothstep(.85,1.25,r)));}
  else{float edge=.78+.4*(noise(vec2(cos(t),sin(t))*2.2+s)-.5);in_=1.-smoothstep(edge-.12,edge,r);}
  if(in_<.02)discard;
  float old=clamp(what.z/70.,0.,1.),thick=what.x>1.5&&what.x<2.5?1.-smoothstep(.2,.8,r):.25;
  vec3 a=mix(vec3(.115,.0035,.004),vec3(.045,.008,.006),old)*(1.-.40*thick);vec3 n=normalize(normal),v=normalize(-pos),l=sun;
  if(pool){
   a*=mix(vec3(1.0,.50,.42),vec3(.72,.26,.24),thick)*(.82+.36*grain);
   n=normalize(n+vec3(noise(p*13.+s)-.5,0.,noise(p.yx*12.-s)-.5)*.055);
  }
  float nl=max(0.,dot(n,l));vec3 c=a*(sunlight()*nl*.42+skyLight()*.42+.02);vec3 h=normalize(l+v);float wet=what.x>2.5?0.:mix(1.,.25,old);
  c+=(sunlight()*pow(max(0.,dot(n,h)),120.)*.35*nl+skyLight()*(.02+.55*pow(1.-clamp(dot(n,v),0.,1.),5.)))*wet;
  for(int j=0;j<32;j+=2){vec4 lamp=lamps[j];if(lamp.w==0.)break;vec3 ray=lamp.xyz-eye-pos;float d2=dot(ray,ray),reach=lamps[j+1].w>1.5?168.:lamps[j+1].w>.5?70.:36.;if(d2>=reach)continue;ray*=inversesqrt(max(.0001,d2));c+=lamps[j+1].rgb*lamps[j+1].rgb*lamp.w*(1.-d2/reach)/(.8+.47*d2)*(a*max(0.,dot(n,ray))+.25*wet*pow(max(0.,dot(n,normalize(ray+v))),90.));}
  result=vec4(haze(c,v,d),in_*what.w*(what.x>1.5?.96:.90));
 }
 )GLSL");
 if(!shader){failed=true;if(isTest)fail("stain shader");return false;}
 GenVertexArrays(1,&vao);GenBuffers(1,&stream);BindVertexArray(vao);BindBuffer(ARRAY,stream);for(int j=0;j<3;j++){attribute(j,4,sizeof(Row),16*j);VertexAttribDivisor(j,1);}return true;
}
// Cabin particles are projected from their aircraft frame for each view.
constexpr int cabinMax=256;
static Row cabin[cabinMax];static int cabinN;
static void draw(V eye){
 if(!mapMode||much()<2||(!used&&!drops&&!cabinN))return;static Row row[most+dropMost+cabinMax];int n=cabinN;
 if(n)memcpy(row,cabin,sizeof(Row)*n);
 const float clock=float(simTick)/60.f;
 for(int k=0;k<used;k++){const int i=used<most?k:(next+k)%most;auto& m=mark[i];if(!m.used||flatLen(m.p-eye)>70*70)continue;const float fade=used<most?1.f:clamp(k/60.f,0,1);row[n++]={m.p,m.size,m.n,float(m.kind),m.seed,clock-m.born,fade,0};}
 for(int i=0;i<drops;i++){auto& d=drop[i];if(flatLen(d.p-eye)>40*40)continue;row[n++]={d.p+d.v*(clamp(Phys::blend,0,1)/60),d.size,d.v,3,.5f,0,1,0};}
 if(!n||!ready())return;using namespace Render::GPU;Enable(DEPTH_TEST);DepthMask(0);DepthFunc(GEQUAL);Disable(CULL);Enable(BLEND);BlendFunc(0x0302,0x0303);
 BindVertexArray(vao);BindBuffer(ARRAY,stream);BufferData(ARRAY,size_t(n)*sizeof(Row),row,STREAM);UseProgram(shader);DrawArraysInstanced(TRIS,0,6,n);Disable(BLEND);BindBuffer(ARRAY,0);BindVertexArray(emptyVao);UseProgram(0);
}
}
