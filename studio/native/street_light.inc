// Bell Street uses independent per-eye grids so two cameras several streets
// apart never alternate overwriting the same texture. 25 cm voxels include
// surviving patches and sleeping bodies. Glass transmits local light.
namespace StreetLight {
constexpr int X=160,Y=112,Z=160;
struct Volume {
 U texture;
 V centre;
 int fronts,cuts,bodyCount,sleepers,doors;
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
 bool whole=!v.texture||moved||damage||rubble||time<v.clock||Doors::moveN-v.doors>Doors::MOVES;
 if(!whole&&v.doors==Doors::moveN)return v.texture;
 // While a building comes down, or in fast flight, everything changes every
 // picture. It is looked over a few times a second then; the grid is wide
 // enough that what is just ahead is still inside the last one.
 const V shift=mid-v.centre;
 if(mapMode&&v.texture&&whole&&time>=v.clock&&time-v.clock<(moved?.05f:.16f)&&ab(shift.x)<=12&&ab(shift.y)<=8&&ab(shift.z)<=12)return v.texture;
 // A door changes one small box. Anything else fills the whole grid.
 int from[3]={0,0,0},size[3]={X,Y,Z};
 V box=mid,span={X*.125f,Y*.125f,Z*.125f};
 if(!whole){
  V q=(Doors::moves[v.doors%Doors::MOVES]-mid)*4+V{X*.5f,Y*.5f,Z*.5f};++v.doors;
  constexpr int R=24;int at[3]={int(fl(q.x)),int(fl(q.y)),int(fl(q.z))},full[3]={X,Y,Z};
  for(int i=0;i<3;i++){
   int a=(at[i]-R/2)&~3;if(a>=full[i]||a+R<=0)return v.texture;
   from[i]=a<0?0:a;size[i]=(a+R>full[i]?full[i]:a+R)-from[i];
   (&span.x)[i]=size[i]*.125f;(&box.x)[i]=(&mid.x)[i]+(from[i]-full[i]*.5f)*.25f+size[i]*.125f;
  }
 }else v.doors=Doors::moveN;
 if(whole){
 v.centre=mid;v.clock=time;v.cuts=Phys::carvings;v.fronts=Phys::fronts.n;
 v.bodyCount=Phys::bodies.n;v.sleepers=Phys::sleeping;
 }
 const int nx=size[0],ny=size[1],nz=size[2];
 static B cells[X*Y*Z];memset(cells,0,nx*ny*nz);
 auto add=[&](V p,V h,U flags){
  if((flags&255u)==5u||(flags&32768u))return;
  V corner={X*.5f-from[0],Y*.5f-from[1],Z*.5f-from[2]};
  V a=(p-mid-h)*4+corner,b=(p-mid+h)*4+corner;
  int x0=int(clamp(a.x+.015f,0,nx)),y0=int(clamp(a.y+.015f,0,ny)),z0=int(clamp(a.z+.015f,0,nz));
  int x1=int(clamp(b.x+.985f,0,nx)),y1=int(clamp(b.y+.985f,0,ny)),z1=int(clamp(b.z+.985f,0,nz));
  if(x1<=x0||y1<=y0||z1<=z0)return;
  float fill=clamp(8.f*mn(h.x,mn(h.y,h.z)),.08f,1.f);
  B density=B(255.f*fill);
  for(int z=z0;z<z1;z++)for(int y=y0;y<y1;y++){
   B* dst=cells+(z*ny+y)*nx;
   for(int x=x0;x<x1;x++)if(dst[x]<density)dst[x]=density;
  }
 };
 // Land on a hill follows its slope. As upright blocks it would be a flight of
 // steps that shade each other in bands.
 auto hill=[&](int r){
  const auto& b=boxes[r];const U q=World::pose(r);if(!(q>>31)||(q&16383u))return false;
  const V low=box-span;const V a=(b.p-b.s*.5f-low)*4,c=(b.p+b.s*.5f-low)*4;
  const int x0=int(clamp(a.x+.5f,0,nx)),x1=int(clamp(c.x+.5f,0,nx)),z0=int(clamp(a.z+.5f,0,nz)),z1=int(clamp(c.z+.5f,0,nz));
  if(x1<=x0||z1<=z0)return true;
  // One plane: its height at the first cell, and the climb to the next ones.
  const float X0=b.p.x,Z0=b.p.z,y0=World::topAt(r,X0,Z0),ax=(World::topAt(r,X0+.5f*b.s.x,Z0)-y0)/(.5f*b.s.x),az=(World::topAt(r,X0,Z0+.5f*b.s.z)-y0)/(.5f*b.s.z);
  for(int z=z0;z<z1;z++)for(int x=x0;x<x1;x++){
   const float top=(y0+ax*(low.x+.25f*x+.125f-X0)+az*(low.z+.25f*z+.125f-Z0)-low.y)*4;const int hi=int(fl(top));
   for(int y=mx(0,hi-3);y<=hi&&y<ny;y++){B& d=cells[(z*ny+y)*nx+x];const B density=y<hi?B(255):B(255.f*(top-hi));if(d<density)d=density;}
  }
  return true;
 };
 query(box,span,[&](int r){
  const auto& b=boxes[r];if(Terrain::ignore(r)||(mapMode&&(b.flags&255u)==1u&&hill(r)))return;add(b.p,ext(b),b.flags);
 });
 for(int i=0;i<StudioView::changed;i++){
  auto& d=StudioView::changes[i];add(d.p,d.h,d.mat);
 }
 // The grid only needs settled geometry in this volume. Reuse the
 // bounds maintained by physics, including during a partial door update.
 for(int i=0;i<Phys::bodies.n;i++){
  if(i%1024==0&&i/1024<Phys::regions06.n){
   const auto& region=Phys::regions06[i/1024];
   if(!Phys::together(region.p-box,region.h+span)){i+=1023;continue;}
  }
  if(i%32==0&&i/32<Phys::spans.n){
   const auto& page=Phys::spans[i/32];
   if(!Phys::together(page.p-box,page.h+span)){i+=31;continue;}
  }
  auto& b=Phys::bodies[i];if(!b.asleep&&!b.pinned)continue;
  if(!Phys::together(b.p-box,b.ext+span))continue;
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
  TexSubImage3D(TEX3,0,from[0],from[1],from[2],nx,ny,nz,0x1903,0x1401,cells);
 }
 GenerateMipmap(TEX3);
 return v.texture;
}
}
