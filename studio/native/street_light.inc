// Bell Street uses independent per-eye grids so two cameras several streets
// apart never alternate overwriting the same texture. 25 cm voxels include
// surviving patches and sleeping bodies. Glass transmits local light.
namespace StreetLight {
constexpr int X=160,Y=112,Z=160;
struct Volume {
 U texture;
 V centre;
 int fronts,cuts,bodyCount,sleepers;
 float clock;
};
static Volume volumes[2];
static int uploads;
static void reset(){for(auto& v:volumes)v.centre={1.e8f,0,0};}
static U update(Camera cam,float time){
 using namespace GPU;
 auto& v=volumes[viewLeft!=0];
 V mid={4.f*fl(cam.eye.x*.25f+.5f),4.f*fl(cam.eye.y*.25f+.5f),4.f*fl(cam.eye.z*.25f+.5f)};
 bool moved=len(mid-v.centre)>1.f;
 bool damage=v.cuts!=Phys::carvings||v.fronts!=Phys::fronts.n||v.bodyCount!=Phys::bodies.n;
 bool rubble=v.sleepers!=Phys::sleeping&&time-v.clock>.20f;
 if(v.texture&&!moved&&!damage&&!rubble&&time>=v.clock)return v.texture;
 v.centre=mid;v.clock=time;v.cuts=Phys::carvings;v.fronts=Phys::fronts.n;
 v.bodyCount=Phys::bodies.n;v.sleepers=Phys::sleeping;
 static B cells[X*Y*Z];memset(cells,0,sizeof cells);
 auto add=[&](V p,V h,U flags){
  if((flags&255u)==5u||(flags&32768u))return;
  V a=(p-mid-h)*4+V{X*.5f,Y*.5f,Z*.5f};
  V b=(p-mid+h)*4+V{X*.5f,Y*.5f,Z*.5f};
  int x0=int(clamp(a.x+.015f,0,X)),y0=int(clamp(a.y+.015f,0,Y)),z0=int(clamp(a.z+.015f,0,Z));
  int x1=int(clamp(b.x+.985f,0,X)),y1=int(clamp(b.y+.985f,0,Y)),z1=int(clamp(b.z+.985f,0,Z));
  if(x1<=x0||y1<=y0||z1<=z0)return;
  float fill=clamp(8.f*mn(h.x,mn(h.y,h.z)),.08f,1.f);
  B density=B(255.f*fill);
  for(int z=z0;z<z1;z++)for(int y=y0;y<y1;y++){
   B* dst=cells+(z*Y+y)*X;
   for(int x=x0;x<x1;x++)if(dst[x]<density)dst[x]=density;
  }
 };
 query(mid,{X*.125f,Y*.125f,Z*.125f},[&](int r){
  auto& b=boxes[r];if(!Terrain::ignore(r))add(b.p,ext(b),b.flags);
 });
 for(int i=0;i<StudioView::changed;i++){
  auto& d=StudioView::changes[i];add(d.p,d.h,d.mat);
 }
 for(int i=0;i<Phys::bodies.n;i++){
  auto& b=Phys::bodies[i];if(!b.asleep&&!b.pinned)continue;
  if(!Phys::together(b.p-mid,b.ext+V{X*.125f,Y*.125f,Z*.125f}))continue;
  for(int k=b.first;k>=0;k=Phys::parts[k].next){
   auto& p=Phys::parts[k];
   add(Phys::world(b,p),b.r.extent(p.h),p.paint?p.paint>>24:boxes[p.src].flags);
  }
 }
 ++uploads;
 constexpr U TEX3=0x806f;
 ActiveTexture(T0+8);
 if(!v.texture){
  GenTextures(1,&v.texture);BindTexture(TEX3,v.texture);
  TexParameteri(TEX3,0x2800,0x2601);TexParameteri(TEX3,0x2801,0x2703);
  TexParameteri(TEX3,0x2802,0x812f);TexParameteri(TEX3,0x2803,0x812f);TexParameteri(TEX3,0x8072,0x812f);
  TexImage3D(TEX3,0,0x8229,X,Y,Z,0,0x1903,0x1401,cells);
 }else{
  BindTexture(TEX3,v.texture);
  TexSubImage3D(TEX3,0,0,0,0,X,Y,Z,0x1903,0x1401,cells);
 }
 GenerateMipmap(TEX3);
 return v.texture;
}
}
