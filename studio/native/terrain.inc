// The converted London rows remain authoritative. Every detailed branch
// refers to a collision proxy. Every rut physically replaces a source slab.
namespace Terrain {
struct Header {U magic,treeFirst,trees,rootFirst,roots,kits,parts,pages;};
struct Tree {V p;float scale;U kit,turn;};
struct Kit {U first,far,mid,full;};
struct Shape {Draw d;U proxy;};
struct Patch {U key,first,count;};
static_assert(sizeof(Tree)==24&&sizeof(Shape)==44);
static Header *header;
static Tree *trees;
static Kit *kits;
static Shape *shapes;
static Patch *patches;
static B *plants,*land,*cut;
static int firstTree,firstRoot;
static int nearbyTrees,visibleGrasses,detailRows;
// Stream one instance per clump or spray. The GPU expands tapered curved
// blades, petals and elliptical leaves; the source rows retain all ownership.
struct Plant {V p;float h,seed,type;};
static Phys::Pool<Plant> roots[3];
static Phys::Pool<Draw> sprays[3];
static constexpr int grassBlades[]={8,23,52},leafCards[]={3,6,10};
static int bladeCount,leafCount;
static U gradeHash;
static int strikes;
static B altered[65536];
static U patchKey(V p){return (U(fl(p.x*2))*73856093u^U(fl(p.z*2))*19349663u)&65535;}

struct Span {float x,z,X,Z,bottom,top;U rgb;int next;};
struct Layer {int source,head;float left,front,right,back;};
static Phys::Pool<Span> spans;
static Phys::Pool<Layer> layers;
static bool indexDirty06;
static int sheetCuts;
// Consecutive spans follow the quarter-metre cutting grid. Refit coarse
// runs once on the owner thread before launching contact workers, keeping
// the original narrow-phase visitation order and therefore replay results.
struct PatchRun06 {int begin,end;float x,z,X,Z;};
struct PatchRange06 {int begin,end;};
static Phys::Pool<PatchRun06> runs06;
static Phys::Pool<PatchRange06> ranges06;
// The spans of one layer which can reach a box, in their own order.
template<class F>static void near06(int j,V p,V h,F fn){
 if(indexDirty06||j>=ranges06.n){for(int k=layers[j].head;k>=0;k=spans[k].next)fn(spans[k]);return;}
 const auto range=ranges06[j];
 for(int i=range.begin;i<range.end;i++){
  const auto& q=runs06[i];if(p.x-h.x>q.X||p.x+h.x<q.x||p.z-h.z>q.Z||p.z+h.z<q.z)continue;
  for(int k=q.begin;k!=q.end;k=spans[k].next)fn(spans[k]);
 }
}
static bool contains(const Span& a,V p){return p.x>=a.x&&p.x<a.X&&p.z>=a.z&&p.z<a.Z;}
static V center(const Span& a){return {(a.x+a.X)*.5f,(a.top+a.bottom)*.5f,(a.z+a.Z)*.5f};}
static V half(const Span& a){return {(a.X-a.x)*.5f,(a.top-a.bottom)*.5f,(a.Z-a.z)*.5f};}
static bool region(const Layer& l,V p,V h){return p.x+h.x>=l.left&&p.x-h.x<l.right&&p.z+h.z>=l.front&&p.z-h.z<l.back;}
static void clearSheets();
static void clearTrack();
void reset(){
 if(layers.n)memset(altered,0,sizeof altered);
 edited(-1);if(cut)for(int i=0;i<layers.n;i++)cut[layers[i].source>>3]=0;
 clearSheets();clearTrack();layers.n=spans.n=strikes=0;gradeHash=0;
 indexDirty06=true;
}
void init(){
 H f=openf("terrain.bin");
 if(!valid(f))fail("terrain.bin missing");
 U bytes=GetFileSize(f,nullptr);
 if(bytes<16777216||bytes>33554432)fail("terrain size");
 header=(Header*)alloc(bytes);
 if(!get(f,header,bytes))fail("terrain read");
 closef(f);
 auto& h=*header;
 Q need=sizeof(Header)+24ull*h.trees+16ull*h.kits+44ull*h.parts+12ull*h.pages+2ull*h.roots+16777216;
 if(h.magic!=0x314e5254||need!=bytes||h.treeFirst+20ull*h.trees!=h.rootFirst||(!mapMode&&h.rootFirst+Q(h.roots)!=Q(sourceCount)))
  fail("terrain mismatches map");
 trees=(Tree*)(header+1);kits=(Kit*)(trees+h.trees);shapes=(Shape*)(kits+h.kits);
 patches=(Patch*)(shapes+h.parts);plants=(B*)(patches+h.pages);land=plants+2*h.roots;
 firstTree=h.treeFirst;firstRoot=h.rootFirst;
 for(U i=0;i<h.trees;i++)if(trees[i].kit>=h.kits||trees[i].turn>3)fail("tree type");
 for(U i=0;i<h.kits;i++){
  auto& k=kits[i];if(k.far>k.mid||k.mid>k.full||k.first+Q(k.full)>h.parts)fail("tree parts");
 }
 for(U i=0;i<h.parts;i++)if(shapes[i].proxy>=20)fail("branch proxy");
 for(U i=0;i<h.pages;i++)if(patches[i].first+Q(patches[i].count)>h.roots)fail("root page");
 // Keep the shapes of branches and leaves. None of the old trees or lawns.
 if(mapMode)h.trees=h.pages=h.roots=0;
 #ifdef LONDON_BOROUGHS
 if(LondonTrees::current){
  if(firstTree!=LondonTrees::first||LondonTrees::current!=LondonTrees::count||
     h.trees<=U(LondonTrees::moves[LondonTrees::count-1].tree))fail("London tree mapping");
  for(auto& m:LondonTrees::moves)trees[m.tree].p+=m.shift;
  if(isTest)LondonTrees::audit(h.trees);
 }
 #endif
 cut=make<B>((nbox+7)/8);reset();
 logline("TERRAIN trees=%u templates=%u details=%u roots=%u pages=%u bytes=%u",h.trees,h.kits,h.parts,h.roots,h.pages,bytes);
}
U digest(){return gradeHash;}
bool ignore(int row){return (layers.n||sheetCuts)&&row>=0&&(cut[row>>3]&(1u<<(row&7)));}
static float range(const Tree& t){return 119.f+21.f*t.scale;}
static float treeDist(V eye,const Tree& t){V d=eye-t.p;d.y-=4*t.scale;return dot(d,d);}
bool hide(int row,V eye){
 if(!header||row<firstTree||row>=sourceCount)return ignore(row);
 if(row>=firstRoot)return true;
 auto& t=trees[(row-firstTree)/20];float r=range(t);
 return treeDist(eye,t)<r*r;
}
static bool lawn(V p){
 float x=clamp(2047.5f+p.x*.5f,0.f,4094.99f),z=clamp(2047.5f+p.z*.5f,0.f,4094.99f);
 int i=int(z)*4096+int(x);x-=int(x);z-=int(z);
 return ((1-x)*land[i]+x*land[i+1])*(1-z)+((1-x)*land[i+4096]+x*land[i+4097])*z>=11.f;
}
static bool eligible(const Box& b){
 U r=(b.rgb>>16)&255,g=(b.rgb>>8)&255,k=b.rgb&255;
 return (b.flags&255)==1&&!b.group&&!(b.flags>>16)&&g>r*1.01f&&g>k*1.13f&&b.p.y+b.s.y*.5f> -1;
}
static int layerFor(int row){
 for(int i=0;i<layers.n;i++)if(layers[i].source==row)return i;
 return -1;
}
static float topAt(int row,V p){
 const auto& b=boxes[row];float y=b.p.y+b.s.y*.5f;
 if(!ignore(row))return y;
 int j=layerFor(row);
 if(j>=0)for(int i=layers[j].head;i>=0;i=spans[i].next)if(contains(spans[i],p))return spans[i].top;
 return y;
}
float floor(V p,float down,float current){
 if(!layers.n)return current;
 for(int j=0;j<layers.n;j++){
  auto& l=layers[j];if(!region(l,p,{}))continue;
  near06(j,p,{},[&](const Span& a){if(a.top>current&&a.top<=p.y+.0001f&&a.top>=p.y-down&&contains(a,p))current=a.top;});
 }
 return current;
}
bool overlap(V p,V h){
 if(!layers.n)return false;
 for(int j=0;j<layers.n;j++){
  auto& l=layers[j];if(!region(l,p,h))continue;
  bool found=false;
  near06(j,p,h,[&](const Span& a){found=found||(p.y-h.y+.001f<a.top&&p.y+h.y-.001f>a.bottom&&p.x-h.x+.001f<a.X&&p.x+h.x-.001f>a.x&&p.z-h.z+.001f<a.Z&&p.z+h.z-.001f>a.z);});
  if(found)return true;
 }
 return false;
}
bool ray(V o,V d,float& distance,V& normal){
 if(!layers.n)return false;
 bool found=false;
 for(int j=0;j<layers.n;j++){
  auto& l=layers[j];V e=d*(distance*.5f);
  if(!region(l,o+e,Phys::mag(e)))continue;
  near06(j,o+e,Phys::mag(e)+V{.01f,0,.01f},[&](const Span& a){
   // A ray parallel to a retained edge belongs to its positive-side span,
   // matching contains() in floor and the contact sampler exactly.
   if(ab(d.x)<1.e-7f&&(o.x<a.x||o.x>=a.X))return;
   if(ab(d.z)<1.e-7f&&(o.z<a.z||o.z>=a.Z))return;
   if(ab(d.x)<1.e-7f&&ab(d.z)<1.e-7f){
    if(ab(d.y)<1.e-7f)return;
    float lo=d.y<0?a.top:a.bottom,hi=d.y<0?a.bottom:a.top;
    float entry=(lo-o.y)/d.y;
    if((hi-o.y)/d.y>=0&&entry<distance){
     distance=mx(entry,0);normal={0,d.y<0?1.f:-1.f,0};found=true;
    }
   }else if(rayBox(o,d,center(a),half(a),distance,normal))found=true;
  });
 }
 return found;
}
static int surface(V p){
 int row=-1;float top=-1.e6f;
 query(p,{.001f,1.24f,.001f},[&](int i){
  const auto& b=boxes[i];
  if(ab(p.x-b.p.x)>b.s.x*.5f||ab(p.z-b.p.z)>b.s.z*.5f)return;
  float y=topAt(i,p);
  if(y>top&&y<=p.y+1.f){top=y;row=i;}
 });
 if(row<0||top<p.y-.032f||top>p.y+.34f||!eligible(boxes[row]))return -1;
 if(boxes[row].rgb==0x7a9451&&!lawn(p))return -1;
 return row;
}
static void push(Layer& l,Span s,float x,float z,float X,float Z){
 if(X-x<.0001f||Z-z<.0001f)return;
 s.x=x;s.z=z;s.X=X;s.Z=Z;s.next=l.head;l.head=spans.add(s);
}
static float ease(float x){x=clamp(x,0,1);return x*x*(3.f-2.f*x);}
// Strength beyond ordinary motoring represents a heavy fuselage strike.
// The graded surface, floor probes, rays and broadphase all share the spans.
static float scaleFor(float depth){return depth>.31f?1.72f+(depth-.42f)*1.35f:1.f;}
// How far the ground moves at one place in a rut or crater, and its new colour.
// Broken ground lies in lumps, not in rows of squares.
static float lump(float x,float z){return Phys::noise(U(int(fl(x*8)))*92837111u^U(int(fl(z*8)))*689287499u);}
static float liftAt(float d,float scale,float depth,float grain,float radial,float before){
 const float lief=1-.15f*grain;
 // Twin wheel channels and a shallower strip from the vehicle belly.
 float groove=1.f-ease((ab(d-.73f)-.12f)/.24f);
 float lift=d<1.05f?-depth*lief*(.23f+.77f*groove)*(1-ease((d-.91f)/.14f)):
   depth*.31f*lief*mx(0.f,1.f-ab(d-1.17f)*8.f);
 if(scale>1.f){
  float trench=1.f-ease((d-.35f)/.76f);
  float bank=mx(0.f,1.f-ab(d-1.17f)*7.4f);
  lift=depth*lief*(.34f*bank-trench*(.94f+.06f*groove));
 }
 if(radial>0){
  // Same footprint in every overlapping layer, including road paint.
  // A fractured rim rises locally. The core compacts with further hits.
  float r=d*(.94f+.14f*grain);
  float edge=mx(0.f,1.f-ab(r-1.045f)*6.8f);
  float hollow=(1-ease((r-.16f)/.80f))*(.81f+.19f*grain);
  lift=depth*(edge*(.08f+.23f*grain)-hollow);
  if(hollow>0)lift=mx(-.86f,lift+mn(0.f,before)*.62f*hollow);
 }
 return lift;
}
static U broken(const Box& b,float lift,float grain,float depth,bool pavement=true){
 U rgb=0;
 rgb=lift<0?(grain<.35f?0x60402a:grain<.75f?0x805638:0x896543):(grain>.4f?0x8d864c:0x878848);
 // Broken road is mostly its own colour, darker in the hollow, with the odd pale
 // face of a fresh break, and earth right at the bottom.
 auto mixed=[](U a,U c,float k){U o=0;for(int q=16;q>=0;q-=8)o|=U(clamp(((a>>q)&255)*(1-k)+((c>>q)&255)*k,0,255))<<q;return o;};
 if(mapMode&&pavement&&depth>=.15f){
  const U mat=b.flags&255;const float deep=clamp(-lift/.34f,0,1);
  const U fresh=mat==2?(grain>.82f?0x77746eu:0x47474au):mat==0?(grain>.8f?0xbdb4a2u:0x8f887cu):(grain<.5f?0x5f4731u:0x6f5338u);
  return mixed(mixed(b.rgb,fresh,mat==1?.85f:.55f),grain<.5f?0x5a4b3cu:0x665543u,mat==1?0.f:deep*deep*.9f);
 }
 if(pavement&&depth<.15f){
  // Only pressed in: the same surface, crazed, with a little loose at the edge.
  const float shade=lift<0?.74f+.17f*grain:1.02f+.08f*grain;U tone=0;for(int q=16;q>=0;q-=8)tone|=U(clamp(((b.rgb>>q)&255)*shade,0,255))<<q;rgb=tone;
 }else if(pavement){
  // Chipped tarmac exposes aggregate at the edge and subsoil at depth.
  if((b.flags&255)==2)rgb=lift<-.24f?(grain<.48f?0x514b44:0x695845):
   (grain<.19f?0x828280:grain<.61f?0x363638:0x555459);
  else if((b.flags&255)==0)rgb=lift<-.32f?(grain<.49f?0x74604e:0x625549):
   (grain<.25f?0x80786c:grain<.7f?0x999387:0xc5bba7);
  else rgb=grain<.36f?0x554233:0x73563e;
 }
 return rgb;
}
static bool grade(int row,V from,V path,float depth,bool apply,bool pavement=false,float radial=0){
 // A turned or sloping piece of road keeps its shape.
 if(mapMode&&(World::pose(row)&0x3fffffffu))return false;
 const auto& b=boxes[row];float datum=b.p.y+b.s.y*.5f;
 V to=from+path;float scale=radial>0?radial:scaleFor(depth),reach=1.39f*scale;
 float x=fl((mn(from.x,to.x)-reach)*4)*.25f,z=fl((mn(from.z,to.z)-reach)*4)*.25f;
 float X=-fl((-mx(from.x,to.x)-reach)*4)*.25f,Z=-fl((-mx(from.z,to.z)-reach)*4)*.25f;
 int n=layerFor(row);
 V lo=b.p-b.s*.5f,hi=b.p+b.s*.5f;
 Span original{lo.x,lo.z,hi.x,hi.z,lo.y,hi.y,b.rgb,-1};
 Layer source{row,-1,lo.x,lo.z,hi.x,hi.z};
 if(n<0&&apply){
  source.head=spans.add(original);
  n=layers.add(source);edited(row);cut[row>>3]|=B(1<<(row&7));
 }
 auto& l=n<0?source:layers[n];int current=l.head;
 if(apply)l.head=-1;
 bool uncut=n<0;
 bool changed=false;float inv=1.f/mx(.0001f,dot(path,path));
 // Reuse one original slot at each split. New siblings are not visited
 // in this pass. The four outside rectangles keep the original margins.
 while(uncut||current>=0){
  int id=current;Span old=uncut?original:spans[current];current=old.next;uncut=false;
  float a=mx(x,old.x),c=mx(z,old.z),e=mn(X,old.X),f=mn(Z,old.Z);
  if(e-a<.0001f||f-c<.0001f){if(apply){spans[id].next=l.head;l.head=id;}continue;}
  if(apply){
   push(l,old,old.x,old.z,a,old.Z);push(l,old,e,old.z,old.X,old.Z);
   push(l,old,a,old.z,e,c);push(l,old,a,f,e,old.Z);
  }
  bool first=true;
  for(float u=a;u<e-.0001f;){
   float right=mn(e,.25f*(fl(u*4+.0001f)+1));
   for(float v=c;v<f-.0001f;){
    float back=mn(f,.25f*(fl(v*4+.0001f)+1));
    Span s=old;s.x=u;s.X=right;s.z=v;s.Z=back;
    V mid{.5f*(u+right),from.y,.5f*(v+back)},offset=mid-from;
    float d=len(offset-path*clamp(dot(offset,path)*inv,0,1))/scale;
    U k=U(fl(u*4))*92837111u^U(fl(v*4))*689287499u;
    float grain=Phys::noise(k);
    const float before=old.top-datum,lift=liftAt(d,scale,depth,grain,radial,before);
    if((lift<before-.005f||(before>=0&&lift>before+.005f))&&(pavement||b.rgb!=0x7a9451||lawn(mid))){
     if(!apply)return true;
     s.top=datum+lift;
     if(b.s.y<.55f||s.bottom>s.top-.08f)s.bottom=s.top-b.s.y;
     s.rgb=broken(b,lift,grain,depth,pavement);
     altered[patchKey(mid)]=1;
     gradeHash=Phys::mix(gradeHash^U(row)^k^U(fl(s.top*10000.f)));
     changed=true;
    }
    if(apply){
     s.next=l.head;if(first){spans[id]=s;l.head=id;first=false;}else l.head=spans.add(s);
    }
    v=back;
   }
   u=right;
  }
 }
 return changed;
}
#include "ground_sheets.inc"
#include "track.inc"
static float indent06(V previous,V current,float energy,bool aircraft,float radial=0,float penetration=0,int source=-1){
 if(!header||energy<10.f||spans.n>750000)return 0;
 int ground=source>=0?source:surface(current);bool pavement=source>=0&&paved06(boxes[source]);
 if(ground<0&&aircraft&&energy>=76){
  // Only excavate at the actual current surface, including earlier subsidence.
  query(current,{.001f,1.42f,.001f},[&](int i){
   const auto& b=boxes[i];if(!paved06(b)||ab(topAt(i,current)-current.y)>.041f)return;
   ground=i;pavement=true;
  });
 }
 if(ground<0)return 0;
 float bed=boxes[ground].p.y+boxes[ground].s.y*.5f;
 if(len(previous-current)>4.f)previous=current;
 previous.y=current.y;
 V path=current-previous,mid=previous+path*.5f;
 float depth=energy>70.f?clamp(.42f+(energy-70.f)*.0068f,.42f,.86f):clamp(.04f+energy*.0047f,.07f,.31f);
 if(radial>0)depth=penetration;
 float width=1.4f*(radial>0?radial:scaleFor(depth));
 V h=Phys::mag(path)*.5f+V{width,1.56f,width};
 bool changed=false;
 query(mid,h,[&](int row){
  const auto& b=boxes[row];
  // Do not reorder or subdivide collision spans unless this command
  // changes their shape. No-op passes are not in the saved journal.
  bool hard=aircraft&&energy>=76&&(pavement||paved06(b)||radial>0);
  bool layer=eligible(b)||(hard&&paved06(b));
  if(layer&&ab(b.p.y+.5f*b.s.y-bed)<.41f&&grade(row,previous,path,depth,false,hard,radial))
   changed=grade(row,previous,path,depth,true,hard,radial)||changed;
 });
 if(!changed)return 0;
 indexDirty06=true;creaseAll(previous,path,depth,radial);
 // Support can disappear beneath already sleeping rubble. Only wake
 // bodies at the actual edited strip, outside the parallel solver.
 bool woke06=false;
 if(Phys::sleeping){
  for(int i=0;i<Phys::bodies.n;i++){
   if(i%32==0&&i/32<Phys::spans.n){auto& span=Phys::spans[i/32];if(!Phys::together(span.p-mid,span.h+h)){i+=31;continue;}}
   auto& b=Phys::bodies[i];
   if(!b.asleep||b.pinned||b.anchor>=-1||!ignore(-2-b.anchor))continue;
   if(!Phys::together(b.p-mid,b.ext+h))continue;
   Phys::changed06(i);b.asleep=false;b.rest=b.quiet=b.friction=0;b.anchor=-1;
   woke06=true;
  }
 }
 if(woke06)Phys::updateCounts();
 ++strikes;
 gradeHash=Phys::mix(gradeHash^U(fl(current.x*1000))^U(fl(current.z*1000))*9337u^U(depth*100000));
 if(radial>0||depth>.31f||(strikes&3)==1){
  V side=(dot(path,path)<.00001f?V{1,0,0}:norm(V{path.z,0,-path.x}))*(.75f*scaleFor(depth));
  puff({current+side,depth*1.8f,pavement?0x695c52u:0x745637u,1});
  puff({current-side,depth*1.6f,pavement?0x99948du:0x898246u,pavement?2u:8u});
  if(pavement&&(radial>0||strikes==1||strikes%3==0)){
   for(int j=0;j<(radial>0?int(4+radial*2):4);j++){
    U k=ground*31u+strikes*941u+j;
    float angle=2.39996f*j+.5f*Phys::noise(k);
    V dir=radial>0?V{cosf(angle),0,sinf(angle)}:norm(side)*((j&1)?1.f:-1.f);
    V where=current+dir*((radial>0?radial:1.f)*(.33f+.45f*Phys::noise(k)));
    where.y=bed+.14f+Phys::noise(k+3)*.16f;
    int id=Phys::body(ground,false);
    Phys::attach(id,where,{.06f+.18f*Phys::noise(k+6),.045f,.09f+.14f*Phys::noise(k+5)},ground);
    Phys::seal(id);Phys::impulse(id,current,dir,1.3f);Phys::bodies[id].chip=true;
   }
   Phys::updateCounts();
  }
 }
 return depth*.045f;
}
float touch(V previous,V current,float speed,float falling,bool aircraft=false){
 return indent06(previous,current,mx(ab(speed),2*falling),aircraft);
}
#include "paving06.inc"
float airTouch(V previous,V current,float energy){return touch(previous,current,energy,0,true);}
static void drawTree(const Tree& tr,float t,U i,int proxy){
 float r=range(tr),sq=treeDist(camera.eye,tr);
 if(sq>=r*r||!inView(tr.p+V{0,4*tr.scale,0}-camera.eye,7*tr.scale,sq))return;
 ++nearbyTrees;
 auto& k=kits[tr.kit];float dist=__builtin_sqrtf(sq);
 float mid=1.f-ease((dist-68.f)/35.f),close=1.f-ease((dist-24.f)/26.f);
 U n=close>0?k.full:mid>0?k.mid:k.far;
 constexpr float cs[]={1,0,-1,0},sn[]={0,1,0,-1};
 float c=cs[tr.turn],s=sn[tr.turn],gust=sinf(t*1.49f+.47f*tr.p.x+.37f*tr.p.z);
 for(U j=0;j<n;j++){
  auto& part=shapes[k.first+j];if(proxy>=0&&removed[proxy+part.proxy])continue;
  Draw d=part.d;float weight=j<k.far?1.f:j<k.mid?mid:close;
  d.p=tr.p+V{c*d.p.x+s*d.p.z,d.p.y,c*d.p.z-s*d.p.x}*tr.scale;
  d.yaw+=1.570796327f*tr.turn;d.h=d.h*(weight*tr.scale);
  if((d.mat&255)==8){
   float sway=gust*(d.p.y-tr.p.y)*.006f;
   d.p+=V{sway,0,-.46f*sway};d.tilt+=gust*(j>=k.mid?.105f:.027f);
   int tier=dist<26?2:dist<58?1:0;
   // Stable phase follows the template, independent of visibility ordering.
   d.mat=Phys::mix(i*65537u+j)&65535u;
   sprays[tier].add(d);leafCount+=leafCards[tier];
   continue;
  }
  emit(d);
 }
}
static void treesDraw(float t){
 for(U i=0;i<header->trees;i++)drawTree(trees[i],t,i,firstTree+20*i);
}
// Street planting sits in the furniture kit, outside the park-tree table.
// Keep each original collision proxy. Feather the coloured core into the
// same wind-driven leaves as the park trees, including their sun casters.
static void leavesInto(int row,Draw& proxy,Phys::Pool<Draw>* out,int& cards){
 V delta=proxy.p-camera.eye;
 float sq=dot(delta,delta);
 if(sq>118*118)return;
 float dist=__builtin_sqrtf(sq);
 int tier=dist<26?2:dist<58?1:0;
 Draw d=proxy;
 float phase=Phys::noise(row);
 float fade=1-ease((dist-65.f-phase*12.f)/41.f);
 if(fade<=0)return;
 float longSide=mx(d.h.x,d.h.z),shortSide=mn(d.h.x,d.h.z);
 if(shortSide<.045f||longSide>6)return;
 proxy.h=proxy.h*(1-.78f*fade);
 int strips=int(clamp(longSide/mx(.11f,shortSide)+.5f,1,12));
 int clusters=d.h.y>.52f?13:d.h.y>.20f?9:6;
 float c=cosf(d.yaw),s=sinf(d.yaw);
 V across=d.h.x>=d.h.z?V{c,0,-s}:V{s,0,c};
 V wide=across*(longSide/strips),side=V{-across.z,0,across.x}*shortSide;
 for(int j=0;j<strips;j++){
  V centre=d.p+across*((2*j+1-strips)*longSide/strips);
  for(int k=0;k<clusters;k++){
   U key=U(row)*1951u+U(j)*157u+U(k)*43u;
   float a=k*2.399963f+phase*5.2f;
   float rise=k?1.f-2.f*(k-.5f)/(clusters-1):0.f;
   float r=k?.75f*__builtin_sqrtf(mx(0,1-rise*rise)):0;
   V p=centre+(wide*cosf(a)+side*sinf(a))*r+V{0,.72f*d.h.y*rise,0};
   float size=(.39f+.22f*Phys::noise(key+1))*fade;
   V half={longSide/strips*size,d.h.y*size*.82f,shortSide*size};
   float yaw=d.yaw+(d.h.x>=d.h.z?0:1.5707963f);
   out[tier].add({p,half,d.rgb,Phys::mix(key)&65535u,yaw,Phys::noise(key+2)-.5f});
   cards+=leafCards[tier];
  }
 }
}
void streetLeaves(int row,Draw& proxy){leavesInto(row,proxy,sprays,leafCount);}
// The same for a whole list, shared out and put back in order.
static const LeafRow* leafRows;static int leafN;
void streetLeaves(const LeafRow* rows,int n){
 constexpr int shares=16;static Phys::Pool<Draw> own[shares][3];static int cards[shares];leafRows=rows;leafN=n;
 parallel(shares,1,[](int from,int to){for(int k=from;k<to;k++){
  for(auto& q:own[k])q.n=0;cards[k]=0;
  for(int i=int(Q(leafN)*k/shares),end=int(Q(leafN)*(k+1)/shares);i<end;i++)leavesInto(leafRows[i].row,visible[leafRows[i].at],own[k],cards[k]);}});
 for(int k=0;k<shares;k++){leafCount+=cards[k];for(int tier=0;tier<3;tier++){auto& q=own[k][tier];auto& all=sprays[tier];if(!q.n)continue;all.need(all.n+q.n);memcpy(all.v+all.n,q.v,sizeof(Draw)*size_t(q.n));all.n+=q.n;}}
}
static void cover(float t){
 if(camera.eye.y>79.f)return;
 for(U j=0;j<header->pages;j++){
  auto& page=patches[j];
  V at{float((int(page.key%1024)-512)*24+12),0,float((int(page.key/1024)-512)*24+12)};
  V d=at-camera.eye;float sq=dot(d,d);
  if(sq>94*94||!inView(d,18,sq))continue;
  for(U q=page.first;q<page.first+page.count;q++){
   #ifdef LONDON_BOROUGHS
   int original=firstRoot+q;
   if(londonBuried&&(londonBuried[original/8]&(1<<(original%8))))continue;
   #endif
   const auto& b=boxes[firstRoot+q];V v=b.p-camera.eye;float dist=len(v);
   if(dist>=74||!inView(v,.8f,dist*dist))continue;
   float h=b.s.y;V p=b.p-V{0,h*.5f,0};
   if(layers.n&&altered[patchKey(p)]){
    float newTop=floor({p.x,p.y+.32f,p.z},1.3f,-1000);
    if(newTop> -1000){
     if(newTop<p.y-.003f)continue;
     if(newTop>p.y+.01f)p.y=newTop-.007f;
    }
   }
   ++visibleGrasses;
   int type=plants[2*q];float seed=plants[2*q+1]*(1.f/255.f);
   int tier=dist<27.f?2:dist<52.f?1:0;
   roots[tier].add({p,h,seed,float(type)});
   bladeCount+=grassBlades[tier];
  }
 }
}
// Blades on any open green ground which has no baked clumps: Studio gardens,
// verges and fields. The top surface decides, so paving, walls and craters
// stay bare. Heights are remembered per cell until something is cut.
struct Tuft {int x,z,cuts;float y;int kind;};
// What stands on a piece of land, told by its colour. Land that is built on or
// lies along the edge of something else has an even colour, and stays bare.
static int crop(U c){return c==0xb0955au?6:c==0xa9a166u?7:c==0xa8a13au?8:c==0x7b8c4fu?9:0;}
static Tuft* turf;
static bool ahead(V d,float r){
 float z=dot(d,camera.dir),v=z*camera.tanHalfY;
 return z>-r&&ab(dot(d,camera.right))<=v*camera.aspect+2.f*r&&ab(dot(d,camera.up))<=v+2.f*r;
}
constexpr int turfSide=256,turfReach=104;constexpr float turfStep=.5f;
static int turfTurn,turfX,turfZ;
static V tuftAt(int x,int z,U key){return {(x+.2f+.6f*((key>>3)&255)/255.f)*turfStep,0,(z+.2f+.6f*((key>>11)&255)/255.f)*turfStep};}
static U tuftKey(int x,int z){return Phys::mix(U(x)*73856093u^U(z)*19349663u);}
// The height of the ground at each clump that has just come into reach. Rows of
// clumps are shared out among the workers. Something broken somewhere is no
// reason to measure every lawn again at once: a few rows are looked at again
// each frame, all of them within a second.
static void measure(int from,int end){
 const float deep=mapMode?26.f:0.f; // a hill may be well above or below
 for(int row=from;row<end;row++){
  const int dz=row-turfReach,z=turfZ+dz;const bool again=((z+turfTurn)&63)==0;
  for(int dx=-turfReach;dx<=turfReach;dx++){
   if((dx*dx+dz*dz)*turfStep*turfStep>52*52)continue;
   const int x=turfX+dx;Tuft& t=turf[(z&(turfSide-1))*turfSide+(x&(turfSide-1))];
   // Breakage takes grass away; it never turns paving into a lawn.
   if(t.x==x&&t.z==z&&t.cuts>=0&&(t.cuts==Phys::carvings||!again||(mapMode&&t.y<-900)))continue;
   const V p=tuftAt(x,z,tuftKey(x,z));t={x,z,Phys::carvings,-1000,0};
   float top=-1000;int found=-1;
   // On a map the land itself counts, whatever hangs over it: grass grows under
   // a tree, though not under a floor, a trunk or a hedge.
   float over[24][2];int covers=0;
   query({p.x,mapMode?camera.eye.y:1.1f,p.z},{.03f,2.4f+deep,.03f},[&](int r){const Box& b=boxes[r];if(mapMode&&!(b.flags&4096u)){if(covers<24){over[covers][0]=b.p.y-.5f*b.s.y;over[covers++][1]=b.p.y+.5f*b.s.y;}return;}float y=mapMode?World::topAt(r,p.x,p.z):b.p.y+.5f*b.s.y;if(y>top){top=y;found=r;}});
   bool shut=false;for(int k=0;k<covers;k++)shut|=over[k][0]<top+.45f&&over[k][1]>top-.02f;
   if(found>=0&&!shut&&(top<1.6f||mapMode)){
    U c=boxes[found].rgb;int red=(c>>16)&255,green=(c>>8)&255;
    const bool field=mapMode&&(boxes[found].flags&4096u);t.kind=field?crop(c&0xffffffu):0;
    if((boxes[found].flags&255)==1&&(t.kind||(green>red&&green>(int(c)&255)&&(!field||(c&1)))))t.y=top;
   }
  }
 }
}
static void lawns(){
 if(!turf){turf=make<Tuft>(turfSide*turfSide);for(int i=0;i<turfSide*turfSide;i++)turf[i].cuts=-2;}
 if(camera.eye.y>42&&!mapMode)return;
 if(mapMode){
  // From high up there is no blade to be seen. Ask the sections in view.
  using namespace Visibility06;bool near=false;
  for(int k=0;k<taskN&&!near;k++){const auto& q=pages[tasks[k].key];const V d=Phys::most(Phys::most(q.lo-camera.eye,camera.eye-q.hi),V{});near=dot(d,d)<52*52;}
  if(!near)return;
 }
 const float edge=Quality::turf[Quality::picks.plants],edge2=edge*edge,thin=Quality::thin[Quality::picks.plants],fine=edge*.404f,mid=edge*.77f;
 ++turfTurn;turfX=int(fl(camera.eye.x/turfStep));turfZ=int(fl(camera.eye.z/turfStep));
 parallel(2*turfReach+1,8,measure);
 for(int dz=-turfReach;dz<=turfReach;dz++)for(int dx=-turfReach;dx<=turfReach;dx++){
  const int x=turfX+dx,z=turfZ+dz;const Tuft& t=turf[(z&(turfSide-1))*turfSide+(x&(turfSide-1))];
  if(t.y<-900)continue; // paving, most often
  float far2=(dx*dx+dz*dz)*turfStep*turfStep;if(far2>edge2||t.x!=x||t.z!=z)continue;
  const U key=tuftKey(x,z);if(far2>thin*thin&&(key&1))continue;
  V p=tuftAt(x,z,key);
  V v=p-camera.eye;v.y=mapMode?0.f:.2f-camera.eye.y;float sq=dot(v,v);
  if(!mapMode&&!ahead(v,1.2f))continue;
  p.y=t.y;if(mapMode){v.y=t.y-camera.eye.y;sq=dot(v,v);if(sq>edge2||!ahead(v,1.2f))continue;}
  if(layers.n&&altered[patchKey(p)]){
   p.y=floor({p.x,t.y+.32f,p.z},1.3f,-1000);
   if(p.y<t.y-.003f)continue; // Freshly dug
  }
  float dist=__builtin_sqrtf(sq),wild=Phys::noise(U(x>>4)*131u+U(z>>4)*977u);
  int tier=dist<fine?2:dist<mid?1:0;
  float height=.10f+.09f*((key>>19)&255)/255.f+.13f*wild*wild;
  U bloom=(key>>7)&255;float type=bloom<4?3.f:bloom<7?4.f:0.f;
  if(t.kind){
   constexpr float tall[]={.74f,.62f,.98f,.34f};height=tall[t.kind-6]*(.86f+.28f*((key>>19)&255)/255.f);
   type=t.kind==9?(bloom<26?3.f:bloom<52?4.f:bloom<64?5.f:0.f):float(t.kind);
  }
  roots[tier].add({{p.x,p.y-.006f,p.z},height,((key>>23)&255)/255.f,type});
  ++visibleGrasses;bladeCount+=grassBlades[tier];
 }
}
void draw(){
 for(int i=0;i<3;++i)roots[i].n=sprays[i].n=0;
 bladeCount=leafCount=0;
 if(!header)return;
 int count=submitted;nearbyTrees=visibleGrasses=0;
 float time=Phys::frame/60.f;
 treesDraw(time);cover(time);
 if(streetView(camera.eye))lawns();
 drawSheets();
 for(int j=0;j<layers.n;j++){
  auto& l=layers[j];const auto& src=boxes[l.source];if(mapMode){
   if(World::pose(l.source)&World::Unseen)continue;
   const int far=sheetSeen(src.p,.5f*(src.s.x+src.s.z)+1);if(far<0)continue;if(far){emit({src.p,src.s*.5f,src.rgb,src.flags&4351u,0,0});continue;}
  }
  for(int k=l.head;k>=0;k=spans[k].next){
   auto& a=spans[k];
   if(mapMode&&a.X-a.x<.3f&&a.Z-a.z<.3f&&a.top<src.p.y+.5f*src.s.y-.09f){const float g=lump(a.x,a.z);emit({center(a),half(a)+V{.04f,0,.04f},a.rgb,src.flags&4351u,(g-.5f)*.9f,(lump(a.z,a.x)-.5f)*.22f});continue;}
   emit({center(a),half(a),a.rgb,src.flags&(mapMode?4351u:255u),0,0});
  }
 }
 detailRows=submitted-count+visibleGrasses+sprays[0].n+sprays[1].n+sprays[2].n;
}
}
#ifdef LONDON_PLUS
namespace Phys {
template<class F>static void soilQuery(V p,V h,F fn){
 if(!Terrain::layers.n)return;
 V lo=p-h,hi=p+h;
 for(int i=0;i<Terrain::layers.n;i++){
  const auto& layer=Terrain::layers[i];
  if(!Terrain::region(layer,p,h)||removed[layer.source])continue;
  const auto& src=boxes[layer.source];
  // Include aircraft furrows and above-ground displaced banks.
  if(lo.y>src.p.y+src.s.y*.5f+.31f||hi.y<src.p.y-src.s.y*.5f-.87f)continue;
  auto visit=[&](int begin,int end){
   for(int k=begin;k!=end;k=Terrain::spans[k].next){
   const auto& a=Terrain::spans[k];
   if(lo.x>a.X||hi.x<a.x||lo.z>a.Z||hi.z<a.z||lo.y>a.top||hi.y<a.bottom)continue;
   Box clipped{Terrain::center(a),Terrain::half(a)*2.f,a.rgb,src.group,src.flags};
    fn(layer.source,clipped);
   }
  };
  if(Terrain::indexDirty06){visit(layer.head,-1);continue;}
  auto range=Terrain::ranges06[i];
  for(int j=range.begin;j<range.end;j++){
   auto& q=Terrain::runs06[j];
   if(lo.x>q.X||hi.x<q.x||lo.z>q.Z||hi.z<q.z)continue;
   visit(q.begin,q.end);
  }
 }
}
}
#endif
