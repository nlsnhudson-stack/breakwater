// The skin of a fuselage as a sheet that can be cut. A hole on its own only
// leaves metal out; here the metal has somewhere to go. What a blast knocks out
// flies off in pieces, and whatever a ring of holes has cut all the way round
// comes away and falls. A piece is that very part of the aircraft: the same
// windows, paint and door, cut out of the same mesh, green on the inside.
//
// Which parts have come away is worked out from the holes alone, so it needs no
// room in a save and is the same in a replay. The loose pieces are only shown.
namespace HullSkin {
constexpr int zn=640,an=128;constexpr float dz=.125f,turn=6.2831853f;
struct Mask {const State* of;int model,tears;V first,last;int isles;bool fresh;B gone[zn*an];U tex;};
static Mask* masks;constexpr int kept=12;static int victim;
struct Rib {V a,b;float w;U rgb;};
struct Piece {bool live,ready,shut;int model,born,rested;U colour,tex,index;int faces;float size;Debris b;LooseAir::Shape shape;V at;const State* of;Rib rib[16];int ribs;B mask[zn*an];};
constexpr int most=28;static Piece* pieces;
struct Mesh {V* p;U* ix;U n;};static Mesh meshes[count]; // the outside of the fuselage, kept for cutting pieces from
static B* joined[count]; // where wings, tail and engines hold on: that never just falls out
static void keep(const Model& m,int id,const B* data){
 if(!mapMode)return;auto& s=m.spec;const U* ix=(const U*)(data+s.vertices*32);auto& k=meshes[id];
 k.p=make<V>(s.vertices);for(U i=0;i<s.vertices;i++)k.p[i]=*(const V*)(data+32*i);
 k.ix=make<U>(s.sections[0]+s.sections[1]);k.n=0;
 for(U i=0;i<s.sections[0]+s.sections[1];i+=3){const U o=((const U*)data)[8*ix[i]+7]&255u;if(o>=s.joints||m.joint[o].parent||m.joint[o].role)continue;for(int e=0;e<3;e++)k.ix[k.n++]=ix[i+e];}
}
static V spot(int id,int z,int a){const float t=(a+.5f)*(turn/an)-turn*.5f,h=(z+.5f-zn/2)*dz,r=CabinRush::skin(id,h,t);return {cosf(t)*r,sinf(t)*r,h};}
static int cellOf(V p){const int z=fl(p.z/dz)+zn/2,a=int((atan2f(p.y,p.x)+turn*.5f)*(an/turn));return U(z)<U(zn)?z*an+(a&(an-1)):-1;}
static bool same(V a,V b){const V d=a-b;return dot(d,d)<1e-8f;}
static Mask* maskOf(const State& a){if(masks&&a.tears>0)for(int i=0;i<kept;i++){auto& m=masks[i];if(m.of==&a&&m.tears==a.tears&&m.model==a.model&&same(m.first,a.hole[0].p)&&same(m.last,a.hole[a.tears-1].p))return &m;}return nullptr;}
// Somewhere the skin has fallen out of.
static bool fell(const State& a,V p){
 const Mask* m=maskOf(a);if(!m||!m->isles)return false;const int c=cellOf(p);if(c<0||!m->gone[c])return false;
 const float r=__builtin_sqrtf(p.x*p.x+p.y*p.y);return r>CabinRush::skin(a.model,p.z,atan2f(p.y,p.x))-.55f;
}
static const B* roots(int id){
 if(joined[id])return joined[id];B* g=joined[id]=make<B>(zn*an);memset(g,0,zn*an);auto& m=fleet[id];
 for(int i=0;i<m.n;i++){auto& s=m.samples[i];if(!s.part)continue;const float reach=s.r+.22f;const int z0=int(clamp((s.p.z-reach)/dz+zn/2,0,zn-1)),z1=int(clamp((s.p.z+reach)/dz+zn/2,0,zn-1));
  for(int z=z0;z<=z1;z++)for(int a=0;a<an;a++){const V p=spot(id,z,a);if(len(p-s.p)<reach)g[z*an+a]=1;}}
 return g;
}
static Piece* room(){
 if(!pieces){pieces=make<Piece>(most);memset(pieces,0,sizeof(Piece)*most);}
 int k=0;for(int i=0;i<most;i++){if(!pieces[i].live){k=i;break;}if(pieces[i].born<pieces[k].born)k=i;}
 auto& p=pieces[k];const U t=p.tex,x=p.index;p={};p.tex=t;p.index=x;return &p;
}
// Cut one piece out of the skin: every cell the test says yes to.
template<class F>static bool cut(State& a,F&& in,V push,float spin,U seed){
 Piece& p=*room();const int id=a.model;V sum={};int n=0,z0=zn,z1=0;
 for(int c=0;c<zn*an;c++)if(in(c)){p.mask[c]=255;sum+=spot(id,c/an,c%an);++n;z0=mn(z0,c/an);z1=mx(z1,c/an);}
 if(n<3)return false;
 const V mid=sum/float(n);float across=0,area=0;
 // Eight places to stand on, as far apart as they come.
 V pad[8];int pads=0;float best=-1;for(int z=z0;z<=z1;z++)for(int i=0;i<an;i++)if(p.mask[z*an+i]){const V s=spot(id,z,i);const float l=len(s-mid);area+=dz*turn/an*__builtin_sqrtf(s.x*s.x+s.y*s.y);if(l>best){best=l;pad[0]=s;}}
 across=mx(.1f,best);pads=1;
 for(;pads<8;pads++){float far=-1;V to=mid;for(int z=z0;z<=z1;z++)for(int i=z&1;i<an;i+=2)if(p.mask[z*an+i]){const V s=spot(id,z,i);float l=1e9f;for(int k=0;k<pads;k++)l=mn(l,len(s-pad[k]));if(l>far){far=l;to=s;}}pad[pads]=to;}
 p.shape={};for(int k=0;k<pads;k++)p.shape.add(pad[k]-mid,mn(.09f,.35f*across));p.shape.finish();
 // Frames across it and stringers along it, a little way in from the skin.
 for(float z=.53f*fl((z0-zn/2)*dz/.53f+1);z<(z1+1-zn/2)*dz&&p.ribs<6;z+=.53f){const int row=fl(z/dz)+zn/2;if(U(row)>=U(zn))break;
  int from=-1;for(int i=0;i<=an*2&&p.ribs<6;i++){const bool on=p.mask[row*an+(i&(an-1))];if(on&&from<0&&i<an)from=i;if(!on&&from>=0){if(i-from>2)for(int k=from;k<i-1&&p.ribs<10;k+=4)p.rib[p.ribs++]={spot(id,row,k&(an-1))*1.f,spot(id,row,(k+4<i-1?k+4:i-1)&(an-1)),.030f,0x6d7455};from=-1;}}}
 for(int i=2;i<an&&p.ribs<16;i+=5){int from=-1;for(int z=z0;z<=z1+1&&z<zn;z++){const bool on=z<=z1&&p.mask[z*an+i];if(on&&from<0)from=z;if(!on&&from>=0){if(z-from>2&&p.ribs<16)p.rib[p.ribs++]={spot(id,from,i),spot(id,z-1,i),.014f,i%10==2?0x9aa1a4u:0x6d7455u};from=-1;}}}
 for(int k=0;k<p.ribs*2;k++){V& e=k&1?p.rib[k/2].a:p.rib[k/2].b;const float s=mx(0,1-.05f/mx(.2f,__builtin_sqrtf(e.x*e.x+e.y*e.y)));e.x*=s;e.y*=s;}
 const auto q=a.orient();const V arm=q.rotate(mid);p.live=true;p.shut=false;p.model=id;p.born=simTick;p.of=&a;p.size=across+.1f;p.at=a.p+arm;
 p.colour=0xff000000u;for(int i=0;i<totalPlanes();i++)if(&at(i)==&a)p.colour=U(i<planes?i:a.livery);
 auto& b=p.b;b.p=a.p+arm;b.yaw=a.yaw;b.pitch=a.pitch;b.bank=a.bank;b.pivot=mid;b.away=1;b.mass=clamp(.004f+area*.013f,.004f,.6f);
 const V turning=a.crashed?a.omega:q.rotate({a.pitchRate,-a.yawRate,-a.rollRate});
 b.v=a.v+cross(turning,arm)+push;const V r{Phys::noise(seed)-.5f,Phys::noise(seed+1)-.5f,Phys::noise(seed+2)-.5f};
 b.omega=turning+norm(cross(norm(arm),V{0,0,1})+r)*spin;b.omega=limit(b.omega,7);return true;
}
static int cells(const Tear& h,int& z0,int& z1){z0=int(clamp((h.p.z-h.h.z*1.3f)/dz+zn/2-1,0,zn-1));z1=int(clamp((h.p.z+h.h.z*1.3f)/dz+zn/2+1,0,zn-1));return z1-z0;}
static float outside(V p,const Tear& h){const V d=p-h.p;const V u={d.x/mx(.001f,h.h.x),d.y/mx(.001f,h.h.y),d.z/mx(.001f,h.h.z)};return len(u)-1.05f;}
static float thin(const Tear& h){return mn(h.h.x,mn(h.h.y,h.h.z));}
static B state[zn*an];static short tag[zn*an];static int queue_[zn*an];
enum {Sound=0,Web=1,Gone=2,None=3};
static void sever(State& a,float z){
 if(a.snapped||a.piece[1].away)return;a.snapped=1;a.seam=z;auto& m=fleet[a.model];const float r=m.spec.radius;
 freed(1,{0,r*.38f,(m.joint[1].pivot.z+a.seam)*.5f},massFor(1));a.spar[1].due=0;a.spar[1].health=0;
 auto& d=a.piece[1];d.v=a.v*.97f+cross(a.omega,d.p-a.p)+a.orient().rotate({0,-1.2f,1.6f});d.omega=a.orient().rotate({.5f,.1f,.2f});
 if(!a.crashed&&!a.grounded)crash(a.p+a.orient().rotate({0,0,z}),false,false);Audio::cue(Audio::Tear,d.p,1);
}
// The holes have changed: what is still held, and by what.
static void study(State& a,Mask& m,int had,bool live){
 const int id=a.model;static B was[zn*an];const bool knew=m.of==&a&&m.model==id&&had>0;if(knew)memcpy(was,m.gone,sizeof was);else memset(was,0,sizeof was);
 m.of=&a;m.model=id;m.tears=a.tears;m.first=a.hole[0].p;m.last=a.hole[a.tears-1].p;m.isles=0;m.fresh=true;memset(m.gone,0,sizeof m.gone);
 int lo=zn,hi=0;for(int j=0;j<a.tears;j++){int z0,z1;cells(a.hole[j],z0,z1);lo=mn(lo,z0);hi=mx(hi,z1);}
 lo=mx(1,lo-4);hi=mn(zn-2,hi+4);if(lo>=hi)return;const B* hold=roots(id);
 for(int z=lo;z<=hi;z++)for(int i=0;i<an;i++){const int c=z*an+i;tag[c]=-1;const V p=spot(id,z,i);state[c]=p.x*p.x+p.y*p.y<.09f||(a.snapped&&p.z>=a.seam)?None:Sound;}
 for(int j=0;j<a.tears;j++){auto& h=a.hole[j];int z0,z1;cells(h,z0,z1);const float w=thin(h);for(int z=mx(lo,z0);z<=mn(hi,z1);z++)for(int i=0;i<an;i++){B& s=state[z*an+i];if(s>=Gone)continue;const float d=outside(spot(id,z,i),h);if(d<0)s=Gone;else if(d*w<.075f)s=Web;}}
 // Sheets of sound metal, one after another. The first two bits: reaches the front, reaches the back.
 static B ends[4096];static int sizes[4096];int sheets=0;
 for(int s=lo*an;s<(hi+1)*an&&sheets<4096;s++){
  if(state[s]!=Sound||tag[s]>=0)continue;int n=0,k=0;queue_[n++]=s;tag[s]=short(sheets);B e=0;
  while(k<n){const int c=queue_[k++],z=c/an,i=c%an;if(z==lo)e|=1;if(z==hi)e|=2;if(hold[c])e|=4;
   const int next[4]={z*an+((i+1)&(an-1)),z*an+((i+an-1)&(an-1)),z<hi?c+an:-1,z>lo?c-an:-1};for(int q:next)if(q>=0&&state[q]==Sound&&tag[q]<0){tag[q]=short(sheets);queue_[n++]=q;}}
  ends[sheets]=e;sizes[sheets++]=n;
 }
 // The thin strips between holes go with whichever side is nearer.
 {int n=0,k=0;for(int c=lo*an;c<(hi+1)*an;c++)if(tag[c]>=0)queue_[n++]=c;while(k<n){const int c=queue_[k++],z=c/an,i=c%an;const int next[4]={z*an+((i+1)&(an-1)),z*an+((i+an-1)&(an-1)),z<hi?c+an:-1,z>lo?c-an:-1};for(int q:next)if(q>=0&&state[q]==Web&&tag[q]<0){tag[q]=tag[c];queue_[n++]=q;}}}
 // And where two holes have met there is nothing on either side of a strip to hold it.
 for(int c=lo*an;c<(hi+1)*an;c++)if(state[c]==Web&&tag[c]<0)m.gone[c]=255,m.isles=1;
 bool front=false,back=false,through=false;for(int s=0;s<sheets;s++){front|=ends[s]&1;back|=(ends[s]&2)!=0;through|=(ends[s]&3)==3||((ends[s]&4)&&ends[s]&3&&!(ends[s]&2));}
 // Wings hold the middle together even where the skin beside them is gone.
 if(front&&back&&!through){bool roof=false;for(int s=0;s<sheets;s++)roof|=(ends[s]&6)==6;if(!roof&&live){float z=0;for(int j=0;j<a.tears;j++)z=mx(z,a.hole[j].p.z);if(z>length(id)*.05f)sever(a,z);}}
 for(int s=0;s<sheets;s++){if(ends[s])continue;++m.isles;}
 for(int c=lo*an;c<(hi+1)*an;c++)if(tag[c]>=0&&!ends[tag[c]])m.gone[c]=255;
 if(!live)return;const auto q=a.orient();const bool flying=!a.grounded&&len(a.v)>25;int made=0;
 // ---- What has been cut round -------------------------------------------------
 for(int s=0;s<sheets&&made<8;s++){if(ends[s]||sizes[s]<3)continue;int fresh=0,n=0;V mid={};for(int c=lo*an;c<(hi+1)*an;c++)if(tag[c]==s){++n;fresh+=!was[c];mid+=spot(id,c/an,c%an);}if(fresh*2<n)continue;mid=mid/float(n);
  const V out=norm(V{mid.x,mid.y,0});const U seed=U(simTick*31+s*977);
  if(cut(a,[&](int c){const int z=c/an;return z>=lo&&z<=hi&&tag[c]==s&&!was[c];},q.rotate(out)*(flying?5.5f:.75f)+q.rotate({0,0,flying?3.f:.12f}),flying?3.2f:.9f,seed)){++made;Audio::cue(Audio::Tear,a.p+q.rotate(mid),clamp(.25f+n*.004f,.25f,.8f));}}
 // ---- What the last blasts knocked out ------------------------------------------
 for(int j=had;j<a.tears&&made<12;j++){auto& h=a.hole[j];if(thin(h)<.34f)continue;int z0,z1;cells(h,z0,z1);
  // One after another so that no metal is counted twice.
  float area=0;for(int z=z0;z<=z1;z++)for(int i=0;i<an;i++){const int c=z*an+i;if(was[c])continue;const V p=spot(id,z,i);if(p.x*p.x+p.y*p.y<.09f||(a.snapped&&p.z>=a.seam)||outside(p,h)>=0)continue;bool old=false;for(int k=0;k<j&&!old;k++)old=outside(p,a.hole[k])<0;if(old)continue;area+=dz*turn/an*__builtin_sqrtf(p.x*p.x+p.y*p.y);}
  if(area<.12f)continue;const int parts=int(clamp(area/.55f+1.4f,2,7));V seat[7];const U key=U(int(h.p.z*97)+j*7919+id*131+int(h.p.y*53));
  {int k=0;for(int t=0;k<parts&&t<400;t++){const int z=z0+int(Phys::noise(key+t*3)*(z1-z0+.99f)),i=int(Phys::noise(key+t*3+1)*an)&(an-1);const V p=spot(id,z,i);if(outside(p,h)<0)seat[k++]=p;}if(!k)continue;for(;k<parts;k++)seat[k]=seat[0]+V{0,.01f*k,.01f*k};}
  for(int k=0;k<parts&&made<12;k++){
   if(k>1&&Phys::noise(key+k*17+5)<.12f)continue;
   auto mine=[&](int c){const int z=c/an,i=c%an;if(z<z0||z>z1||was[c])return false;const V p=spot(id,z,i);if(p.x*p.x+p.y*p.y<.09f||(a.snapped&&p.z>=a.seam))return false;const float d=outside(p,h);if(d>=-.03f)return false;
    float best=1e9f;int who=0;for(int e=0;e<parts;e++){const float l=len(p-seat[e])+.10f*Phys::noise(U(c)*7u+e);if(l<best)best=l,who=e;}if(who!=k)return false;for(int e=0;e<j;e++)if(outside(p,a.hole[e])<0)return false;return true;};
   const V out=norm(V{seat[k].x,seat[k].y,0}),off=seat[k]-h.p;const float n=Phys::noise(key+k*5+2),hard=clamp(thin(h)*1.4f,.6f,1.8f);
   if(cut(a,mine,q.rotate(out*((6.5f+9.f*n)*hard)+V{off.x,off.y,off.z}*(3.2f*hard)+V{0,1.5f*n,0}),3.f+4.f*n,key+k*11))++made;
  }
 }
}
static void settle(State& a){
 if(!mapMode||!a.exists||!a.tears)return;if(maskOf(a))return;
 if(!masks){masks=make<Mask>(kept);memset(masks,0,sizeof(Mask)*kept);}
 Mask* m=nullptr;for(int i=0;i<kept&&!m;i++)if(masks[i].of==&a)m=&masks[i];
 // Two holes may have been made into one on the way.
 const bool same_=m&&m->model==a.model;if(!m){m=&masks[victim];victim=(victim+1)%kept;}
 // Holes that were there when a flight was loaded let nothing fall now.
 const bool known_=same_&&m->tears>0;const int had=known_?m->tears<a.tears?m->tears:a.tears-1:a.tears>2?a.tears:0;const bool live=(known_||a.tears<=2)&&a.nextShear>1&&a.age-a.nextShear<2;if(!known_)m->of=nullptr;
 study(a,*m,had,live);
}
static void step(float dt){
 if(!pieces)return;
 for(int i=0;i<most;i++){auto& p=pieces[i];if(!p.live)continue;auto& b=p.b;if(b.p.y<-80){p.live=false;continue;}
  if(b.away==1){const float s=len(b.v);const V side=cross(b.omega,b.v)*(.010f*dt*mn(1,20/mx(1,s)));b.v=b.v/(1+dt*s*.030f)+side*18.f;}
  State* on=const_cast<State*>(p.of);Bind use(*on);LooseAir::given=&p.shape;LooseAir::simulate(b,0,0,dt,0);LooseAir::given=nullptr;
  // One that has gone nowhere for a second lies where it is.
  if(b.away==1&&(simTick-p.born)%60==59){if(len(b.p-p.at)<.10f){b.v=b.omega={};b.away=2;b.quiet=LooseAir::laid;}p.at=b.p;}
 }
}
static void clear(){if(pieces)for(int i=0;i<most;i++)pieces[i].live=false;if(masks)for(int i=0;i<kept;i++)masks[i].of=nullptr;}
// ---- Drawing ----------------------------------------------------------------------
static void load(U& tex,int id,const B* mask){
 using namespace Render::GPU;static B both[zn*an*2];for(int z=0;z<zn;z++)for(int i=0;i<an;i++){const int c=z*an+i;const float t=(i+.5f)*(turn/an)-turn*.5f;both[c*2]=mask[c];both[c*2+1]=B(clamp(CabinRush::skin(id,(z+.5f-zn/2)*dz,t)*51.f,0,255));}
 const bool had=tex;if(!had)GenTextures(1,&tex);ActiveTexture(T0+16);BindTexture(TEX,tex);TexImage2D(TEX,0,0x822b,an,zn,0,0x8227,0x1401,both);
 if(!had){TexParameteri(TEX,0x2801,0x2601);TexParameteri(TEX,0x2800,0x2601);TexParameteri(TEX,0x2802,0x2901);TexParameteri(TEX,0x2803,0x812f);}ActiveTexture(T0);
}
static void show(U tex){using namespace Render::GPU;ActiveTexture(T0+16);BindTexture(TEX,tex);ActiveTexture(T0);}
// What the shader leaves out of a hull: 1 while part of it has fallen away.
static U hull(const State& a){Mask* m=maskOf(a);if(!m||!m->isles)return 0;if(m->fresh){load(m->tex,a.model,m->gone);m->fresh=false;}show(m->tex);return 1;}
static void gatherFaces(Piece& p){
 using namespace Render::GPU;auto& k=meshes[p.model];static U list[600000];U n=0;int z0=zn,z1=-1;for(int c=0;c<zn*an;c++)if(p.mask[c]){z0=mn(z0,c/an);z1=mx(z1,c/an);}
 const float lo=(z0-1-zn/2)*dz,hi=(z1+2-zn/2)*dz;
 for(U i=0;i<k.n&&n+3<600000;i+=3){const V a=k.p[k.ix[i]],b=k.p[k.ix[i+1]],c=k.p[k.ix[i+2]];if(mx(a.z,mx(b.z,c.z))<lo||mn(a.z,mn(b.z,c.z))>hi)continue;
  const float ta=atan2f(a.y,a.x),tb=atan2f(b.y,b.x),tc=atan2f(c.y,c.x);float t0=mn(ta,mn(tb,tc)),t1=mx(ta,mx(tb,tc));bool on=t1-t0>3.14f;
  if(!on){const int i0=int((t0+turn*.5f)*(an/turn))-1,i1=int((t1+turn*.5f)*(an/turn))+1,y0=int(clamp(mn(a.z,mn(b.z,c.z))/dz+zn/2-1,0,zn-1)),y1=int(clamp(mx(a.z,mx(b.z,c.z))/dz+zn/2+1,0,zn-1));for(int z=y0;z<=y1&&!on;z++)for(int j=i0;j<=i1&&!on;j++)on=p.mask[z*an+(j&(an-1))];}
  if(on){list[n++]=k.ix[i];list[n++]=k.ix[i+1];list[n++]=k.ix[i+2];}}
 if(!p.index)GenBuffers(1,&p.index);BindVertexArray(fleet[p.model].vao);BindBuffer(ELEMENTS,p.index);BufferData(ELEMENTS,n*4,list,0x88e4);BindBuffer(ELEMENTS,fleet[p.model].index);p.faces=int(n);
}
static void draw(bool shadow,const U* paint){
 using namespace Render::GPU;if(!pieces)return;bool any=false;
 for(int i=0;i<most;i++){auto& p=pieces[i];if(!p.live)continue;const V d=p.b.p-::camera.eye;const float d2=dot(d,d);if(d2>(shadow?28900.f:810000.f)||!inView(d,p.size,d2))continue;
  if(!p.ready){load(p.tex,p.model,p.mask);gatherFaces(p);p.ready=true;}if(!p.faces)continue;
  auto& m=fleet[p.model];const auto q=p.b.orient();static Transform pose[43];for(auto& t:pose)t={};
  for(int j=0;j<4;j++){auto* r=Systems::profile[p.model]+4*j;pose[16+j]={r[0],0,r[1],0,r[2],0,r[3],0};}
  for(U j=0;j<m.spec.joints;j++)if(!m.joint[j].parent)pose[j]={q.x,.34f,q.y,0,q.z,0,p.b.p-q.rotate(p.b.pivot),1};
  pose[21].p={m.spec.radius,span(p.model),length(p.model)};if(p.colour&&p.colour<6){const U c=paint[p.colour];pose[22].x={float(c>>16)/255.f,float(c>>8&255)/255.f,float(c&255)/255.f};pose[22].damage=-1;}
  UseProgram(shadow?depth:shade);if(!any){Disable(CULL);any=true;}Uniform1ui(51,2);show(p.tex);
  BindBuffer(UBO,palette);BufferData(UBO,sizeof pose,pose,STREAM);BindBufferBase(UBO,2,palette);
  BindVertexArray(m.vao);BindBuffer(ELEMENTS,p.index);DrawElementsInstanced(TRIS,p.faces,UINT32,nullptr,1);
  if(!shadow&&StudioSurface::glazing){Uniform1ui(50,1);Enable(BLEND);BlendFunc(0x0302,0x0303);DepthMask(0);DrawElementsInstanced(TRIS,p.faces,UINT32,nullptr,1);DepthMask(1);Disable(BLEND);Uniform1ui(50,0);}
  BindBuffer(ELEMENTS,m.index);
 }
 if(any){UseProgram(shadow?depth:shade);Uniform1ui(51,0);}
}
// The frames on the back of each piece go through the ordinary box stream.
static void bones(){
 if(!pieces)return;for(int i=0;i<most;i++){auto& p=pieces[i];if(!p.live||len(p.b.p-::camera.eye)>70)continue;const auto q=p.b.orient();for(int k=0;k<p.ribs;k++){auto& r=p.rib[k];CrashFX::strut(p.b.p+q.rotate(r.a-p.b.pivot),p.b.p+q.rotate(r.b-p.b.pivot),r.w,r.rgb,4);}}
}
}
namespace PlaneDents {static void clear();}
void dropPieces(){HullSkin::clear();PlaneDents::clear();}
static bool fallenOut(const State& a,V p){return HullSkin::fell(a,p);}
