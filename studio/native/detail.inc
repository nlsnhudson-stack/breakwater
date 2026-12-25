namespace Terrain {struct LeafRow {int row,at;};bool overlap(V,V);void streetLeaves(int,Draw&);void streetLeaves(const LeafRow*,int);}
// Torn-off boughs, by their place in the list of things shown: they keep their leaves.
namespace Phys {static int boughs[600],boughRow[600],boughN;}
namespace Details{
struct Pose{int row;V h;float yaw,tilt;};
struct Stop{U group;V pos,exit;};
struct Bank{int id,side,n;char name[48];Stop* stops;};
struct Glyph{U group,first;unsigned short rows,tile;V p;float angle,w,h;};
struct Strip{float x,y,w;};
struct Letter{Strip s[192];int n;};
Letter alphabet[36];Bank banks[160];int nBanks,nGlyphs;
U *tapers;Glyph* signs;B* hidden;Pose* poses;int *index;
inline bool rotated(int row){return row>=4235047&&row<7451288&&index&&index[row-4235047];}
inline Pose& pose(int row){return poses[index[row-4235047]-1];}
#include "facade06.inc"
void setup(){
 if(mapMode)return;
 H f=openf("detail.bin");if(!valid(f))fail("detail.bin missing");
 auto take=[&](void* p,int n){if(!get(f,p,n))fail("detail read");};
 U header[6];take(header,24);
 if(header[0]!=0x314e444c||header[1]>1800000||header[2]>50000||header[3]>160||header[4]>20000||header[5]!=GetFileSize(f,nullptr)||sourceCount!=9689587)fail("detail format");
 poses=make<Pose>(header[1]);take(poses,header[1]*sizeof(Pose));index=make<int>(7451288-4235047);
 for(int j=0;j<int(header[1]);j++){int r=poses[j].row;if(r<4235047||r>=7451288)fail("pose id");index[r-4235047]=j+1;}
 tapers=make<U>(4143488);struct Roof{U i,bits;};Roof* roof=make<Roof>(header[2]);take(roof,header[2]*8);
 for(U j=0;j<header[2];j++){
  auto&r=roof[j];if(r.i>=4143488)fail("roof id");
  // Original London stores the fraction cut away on each axis. The
  // renderer and the live borough/Bell generators use the fraction left.
  // Convert only these two bytes, keeping the material and roof bits.
  tapers[r.i]=r.bits^0xffff0000u;
 }
 dealloc(roof);
 nBanks=header[3];
 for(int j=0;j<nBanks;j++){
  auto&b=banks[j];take(&b,60);if(b.n<1||b.n>100)fail("stops");b.name[47]=0;
  b.stops=make<Stop>(b.n);take(b.stops,b.n*sizeof(Stop));
 }
 nGlyphs=header[4];signs=make<Glyph>(nGlyphs);hidden=make<B>(4143488);take(signs,nGlyphs*sizeof(Glyph));
 for(int j=0;j<nGlyphs;j++){
  auto&g=signs[j];--g.first;
  if(g.tile>=36||g.first>=4143488||g.first+g.rows>4143488)fail("glyph id");
  for(int k=0;k<g.rows;k++){const auto& b=boxes[g.first+k];if((b.flags&255)!=4||b.group!=g.group)fail("glyph source");}
 }
 U bits[36][32];take(bits,sizeof bits);closef(f);
 for(int t=0;t<36;t++)for(int y=0;y<32;y++)for(int x=0;x<32;){
  if(!(bits[t][y]&(1u<<x))){++x;continue;}
  int lo=x;while(x<32&&(bits[t][y]&(1u<<x)))++x;
  auto&l=alphabet[t];if(l.n>=192)fail("glyph runs");
  l.s[l.n++]={(x+lo-32)/64.f,(15.5f-y)/32.f,(x-lo)/32.f};
 }
 Joinery06::index();
 logline("DETAIL rotated=%u roofs=%u lifts=%d signs=%d",header[1],header[2],nBanks,nGlyphs);
}
static int slots[20000],nSlots;
void letters(Camera cam){
 nSlots=0;
 for(int i=0;i<nGlyphs;i++){
  auto&g=signs[i];V to=g.p-cam.eye;float d=dot(to,to);
  if(d>500*500)continue;
  bool on=d<430*430;
  for(int j=0;on&&j<g.rows;j++)if(removed[g.first+j])on=false;
  memset(hidden+g.first,on?1:0,g.rows);
  if(on&&inView(to,g.h,d))slots[nSlots++]=i;
 }
}
void draw(){
 Joinery06::statics();
 for(int i=0;i<nSlots;i++){
  auto&g=signs[slots[i]];auto&l=alphabet[g.tile];float a=-g.angle;
  V u{cosf(a)*g.w*1.16f,0,-sinf(a)*g.w*1.16f};
  for(int k=0;k<l.n;k++){
   auto&s=l.s[k];emit({g.p+u*s.x+V{0,g.h*s.y*1.162f,0},{g.w*s.w*.58f,g.h*.0184f,.012f},boxes[g.first].rgb,4,a,0});
  }
 }
}
}

