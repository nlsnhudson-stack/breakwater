// Bodywork that bends. Every vehicle that has been struck carries a coarse net
// of points through its body, and each knock pushes that net in where it lands:
// a post leaves a deep notch, a wall squashes the whole nose. The picture card
// moves the panels with the net, crumples them where they are squeezed most and
// lights the creases, so a dent costs nothing to store and little to draw. The
// blocks that touch other things follow the same net.
namespace Crush {
constexpr int NX=17,NY=6,NZ=8,nodes=NX*NY*NZ,head=8,row=head+nodes;
struct Node {float x,y,z,s;}; // how far it has moved, and how hard it was squeezed
struct Field {V lo,hi,size;Node node[nodes];Node hinge[4];float camber[4];float bend[4];bool on,dirty,burnt;};
static Field* bank[256];
static float ease(float a,float b,float x){const float t=clamp((x-a)/(b-a),0,1);return t*t*(3-2*t);}
static float fade(float q){const float t=1-mn(1,q);return t*t;}
static Field* field(int type){return U(type)<256&&bank[type]&&bank[type]->on?bank[type]:nullptr;}
static int count; // vehicles that are bent at all
static void clear(int type){auto* f=field(type);if(f){f->on=false;--count;}}
static void clear(){for(int i=0;i<256;i++)clear(i);}
static Node sample(const Field& f,V p){
 const float x=clamp((p.x-f.lo.x)/f.size.x,0,.9999f)*(NX-1),y=clamp((p.y-f.lo.y)/f.size.y,0,.9999f)*(NY-1),z=clamp((p.z-f.lo.z)/f.size.z,0,.9999f)*(NZ-1);
 const int i=int(x),j=int(y),k=int(z);const float u=x-i,v=y-j,w=z-k;Node r{};
 for(int c=0;c<8;c++){
  const auto& n=f.node[((k+(c>>2))*NY+j+((c>>1)&1))*NX+i+(c&1)];const float t=(c&1?u:1-u)*(c&2?v:1-v)*(c&4?w:1-w);
  r.x+=n.x*t;r.y+=n.y*t;r.z+=n.z*t;r.s+=n.s*t;
 }
 return r;
}
static V shift(int type,V p){const auto* f=field(type);if(!f)return {};const Node n=sample(*f,p);return {n.x,n.y,n.z};}
// How far each part of the body can be pushed in before something solid stops
// it: a long way at the ends, a hand's breadth beside the seats.
static float give(const Field& f,V p){
 const float mid=(f.lo.x+f.hi.x)*.5f,half=f.size.x*.5f,end=clamp((ab(p.x-mid)/half-.36f)/.64f,0,1);
 return .20f+mn(.72f,half*.36f)*end*__builtin_sqrtf(end);
}
// Push in at a point. Broad is a flat face such as a wall, which squashes all
// that is in its way like a folded paper; otherwise the push fades to the sides.
static void push(int type,V at,V way,float deep,float wide,bool broad,float limit){
 auto& f=*bank[type];f.dirty=true;const V flat=norm(way);const float reach=deep*2.1f+.30f;
 for(int k=0,n=0;k<NZ;k++)for(int j=0;j<NY;j++)for(int i=0;i<NX;i++,n++){
  auto& q=f.node[n];
  const V rest{f.lo.x+f.size.x*i/(NX-1),f.lo.y+f.size.y*j/(NY-1),f.lo.z+f.size.z*k/(NZ-1)},p=rest+V{q.x,q.y,q.z},to=p-at;
  const float in=dot(to,flat);if(in>reach)continue;const float off=len(to-flat*in);
  const float side=broad?1-ease(wide,wide*1.55f+.25f,off):fade(off*off/(3.f*wide*wide));if(side<.01f)continue;
  // Everything in front of the face is carried in with it, and what is behind
  // is squeezed less and less.
  const float share=in<=0?1.f:1-in/reach;const float move=deep*side*share;
  const float a=Phys::noise(U(n)*977u+U(type)*131u),b=Phys::noise(U(n)*1571u+U(type)*17u),c=Phys::noise(U(n)*3067u+7u),tight=side*deep*(in<=0?.7f:1.2f)*(1-.5f*share);
  V d=flat*move+V{(a-.5f)*.30f,(b-.42f)*.42f,(c-.5f)*.34f}*tight;
  // Sheet that is squeezed from the end rides up in the middle.
  if(ab(flat.x)>.6f&&p.y>f.lo.y+f.size.y*.35f)d.y+=tight*.55f*(1-share)*2;
  V u=V{q.x,q.y,q.z}+d;const float most=give(f,rest)*limit,l=len(u);if(l>most)u=u*(most/l);
  q.x=u.x;q.y=u.y;q.z=u.z;q.s=mn(1,q.s+side*deep*(1.1f+1.5f*share*(1-share)*4)/(.28f+.5f*q.s));
 }
}
// A tank or a shell going off inside: the skin swells out and tears upward.
static void burst(int type,float power){
 auto& f=*bank[type];f.dirty=f.burnt=true;const V mid=(f.lo+f.hi)*.5f;
 for(int k=0,n=0;k<NZ;k++)for(int j=0;j<NY;j++)for(int i=0;i<NX;i++,n++){
  auto& q=f.node[n];const V rest{f.lo.x+f.size.x*i/(NX-1),f.lo.y+f.size.y*j/(NY-1),f.lo.z+f.size.z*k/(NZ-1)};
  const float a=Phys::noise(U(n)*977u+3u),b=Phys::noise(U(n)*1571u+5u),c=Phys::noise(U(n)*3067u+9u);
  const V out=norm(rest-mid+V{0,.1f,0});q.x+=(out.x*.10f+(a-.5f)*.22f)*power;q.y+=(out.y*.14f+(b-.45f)*.22f)*power;q.z+=(out.z*.16f+(c-.5f)*.18f)*power;q.s=mn(1,q.s+.75f*power);
 }
}
static U buffer;
// Send what changed. One long buffer has a fixed place for every vehicle.
static void upload(int most){
 using namespace Render::GPU;if(!count)return;constexpr U storage=0x90d2;
 if(!buffer){GenBuffers(1,&buffer);BindBuffer(storage,buffer);BufferData(storage,size_t(most)*row*16,nullptr,0x88e8);}else BindBuffer(storage,buffer);
 static Node line[row];
 for(int t=0;t<most;t++){auto* f=field(t);if(!f||!f->dirty)continue;f->dirty=false;
  line[0]={f->lo.x,f->lo.y,f->lo.z,1};line[1]={f->size.x,f->size.y,f->size.z,0};
  for(int i=0;i<4;i++)line[2+i]=f->hinge[i];line[6]={f->camber[0],f->camber[1],f->camber[2],f->camber[3]};line[7]={};
  memcpy(line+head,f->node,sizeof f->node);BufferSubData(storage,ptrdiff_t(t)*row*16,sizeof line,line);}
 BindBufferBase(storage,9,buffer);
}
}
