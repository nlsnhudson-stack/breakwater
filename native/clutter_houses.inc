// World items: procedural street clutter + house styles / building layers.
//
// Two delivery modes share ONE seeded generation pass, so what you see in
// emit mode is exactly what becomes physical once the city hook lands:
//
//  A) Box-row mode (destructible, rank-faded by visibility06, carved by
//     carve.inc like any other row). Needs this hook in city.inc, mirroring
//     the existing Streets hook (city.inc is owned by another agent in this
//     round, so it is documented here, not edited):
//
//       // near the STREET_KIT block in city.inc:
//       #if defined(LONDON_PLUS)
//       #define CLUTTER_HOUSES 1
//       namespace ClutterHouses {int extra();void append();}
//       #endif
//       // in loadCity(), beside the Streets calls:
//       #ifdef CLUTTER_HOUSES
//       nbox+=ClutterHouses::extra();          // capacity reservation
//       #endif
//       ... boxes=make<Box>(nbox); read file ...
//       #ifdef STREET_KIT
//       Streets::append();
//       #endif
//       #ifdef CLUTTER_HOUSES
//       ClutterHouses::append();               // generates into the tail,
//       #endif                                  // shrinks nbox to actual
//
//     Clutter rows are group=0, flags=1024|material (street layer): no
//     owner, so structure04 never counts them as load path or floor mass,
//     carve.inc gather/commit cuts them (immune() only spares group=0
//     slabs with footprint>6m2 or water; every part here is smaller), and
//     visibility06 rank() gives them the street range curve
//     (121+min(1380,205*size) m, phase-staggered) for free.
//
//  B) Emit mode (active today via the london.cpp include + draw() calls):
//     the same parts are generated lazily after loadCity and emitted as
//     Draws near the camera with a rank-like size/phase fade, anchored to
//     a surviving source row (skipped once that row is removed). Visual
//     only: not destructible until mode A is wired. draw() is a no-op for
//     clutter once append() has run, so the two modes never double-draw.
//
// Carve integration foundation: classifyLayer()/carvePolicy() below give
// skin/structure/interior/opening/street a bite-radius scale, hardness
// scale and course-keeping rule per layer. Suggested one-line hook in
// carve.inc (not applied; carve.inc is busy): in biteRadius()/hardness06()
// multiply by ClutterHouses::policyForRow(row).bite/.hardness, and in
// commit() OR policy.keepCourses into keepCourses. Until then the policy
// is advisory data, exercised by the standalone harness.
//
// Placement invariants (checked by the harness):
//  - seeded from site identity (shop coords/title, owner id), never from
//    row ids or frame state: same world -> same clutter, every run;
//  - axis-aligned parts only (Box rows have no yaw; rotated/sheared
//    facades are skipped rather than approximated);
//  - nothing in a doorway lane (|lateral|<1.15m in front of a door), 
//    nothing beyond the pavement band (depth<=3.4m from the facade),
//    nothing overlapping an existing low box, nothing floating: ground
//    height is probed at the footprint corners and must be near-level;
//  - English street furniture only: red phone boxes, wheelie bins,
//    Sheffield bike stands, A-boards, cafe tables, bus shelters.
//
// House styles are visual archetypes inferred from owner aggregates
// (height, floors, footprint, brick/stucco colour, shopfront, glass
// ratio), not literal age claims. Exterior variation and dense interiors
// are emit dressing anchored to source rows (the Furniture/Joinery06
// precedent): per-house seeded facade/door colour, lintels, bays,
// chimney pots, porch, railings, dish -- continuous hue jitter plus
// discrete choices make exact repeats effectively impossible -- and
// per-style interior recipes shared across houses of that style, with
// seeded layout/colour variation. Landmarks get bespoke dense recipes
// from the table at the bottom of the core section.
#pragma once
namespace ClutterHouses {

// ---------- deterministic seed / noise ----------
static U hashU(U key){
 key^=key>>16;key*=0x7feb352du;key^=key>>15;key*=0x846ca68bu;return key^(key>>16);
}
static float rand01(U seed,U salt){return (hashU(seed^salt*0x9e3779b9u)>>8)*(1.f/16777216.f);}
static float randRange(U seed,U salt,float lo,float hi){return lo+(hi-lo)*rand01(seed,salt);}
static U seedOf(float x,float z,U salt){
 int qx=int(x*100.f+(x>=0?.5f:-.5f)),qz=int(z*100.f+(z>=0?.5f:-.5f));
 return hashU(U(qx)*0x8da6b343u^U(qz)*0xd8163841u^salt);
}
static bool contains(const char*s,const char*part){
 if(!s||!part)return false;
 for(;*s;s++){int i=0;while(part[i]&&s[i]==part[i])i++;if(!part[i])return true;}
 return false;
}
static float luminance(U rgb){
 return (((rgb>>16)&255)*.299f+((rgb>>8)&255)*.587f+(rgb&255)*.114f)/255.f;
}
static U tintJitter(U rgb,U seed,U salt){
 int r=int(((rgb>>16)&255)*randRange(seed,salt,.9f,1.1f));
 int g=int(((rgb>>8)&255)*randRange(seed,salt+1,.9f,1.1f));
 int b=int((rgb&255)*randRange(seed,salt+2,.9f,1.1f));
 r=r>255?255:r;g=g>255?255:g;b=b>255?255:b;
 return U(r<<16|g<<8|b);
}
static U shade(U rgb,float k){
 int r=int(((rgb>>16)&255)*k),g=int(((rgb>>8)&255)*k),b=int((rgb&255)*k);
 r=r>255?255:r;g=g>255?255:g;b=b>255?255:b;
 return U(r<<16|g<<8|b);
}

// ---------- building layers + carve policy ----------
enum Layer {LayerSkin,LayerStructure,LayerInterior,LayerOpening,
            LayerStreet,LayerVegetation,LayerPermanent,LayerGround};
static Layer classifyLayer(const Box&b){
 U f=b.flags,mat=f&255;
 if(f&4096)return LayerPermanent;
 if(f&16384)return LayerSkin;                 // visual-only dressing
 if(f&2048||mat==8)return LayerVegetation;
 if(f&1024)return LayerStreet;
 if(f&512||f&8192)return LayerInterior;       // room / lift contents
 if(f&256)return LayerStructure;              // post: load path
 if(mat==5)return LayerOpening;               // glazing / shopfront
 if(mat==6&&b.s.y>1.8f&&mx(b.s.x,b.s.z)<1.8f)return LayerOpening; // door
 if(!b.group&&(mat==1||mat==2||b.p.y-.5f*b.s.y<.4f))return LayerGround;
 return LayerSkin;                            // brick/stone/metal shell
}
struct CarvePolicy {float bite,hardness;bool keepCourses,immune;};
static CarvePolicy carvePolicy(Layer layer,U flags){
 // Multipliers on carve.inc biteRadius()/hardness06(). Skin brick keeps
 // its courses (staggered joints read as masonry); structure resists;
 // interior contents and street clutter give way easily and never hold
 // a building up. Permanent/ground stay immune as today.
 switch(layer){
  case LayerStructure:return {.82f,1.9f,false,false};
  case LayerSkin:return {1.f,1.f,(flags&255)==3,false};
  case LayerOpening:return {1.25f,.45f,false,false};
  case LayerInterior:return {1.3f,.4f,false,false};
  case LayerStreet:return {1.2f,.55f,false,false};
  case LayerVegetation:return {1.45f,.2f,false,false};
  case LayerPermanent:return {0,0,false,true};
  default:return {0,0,false,true};            // ground / water
 }
}
static CarvePolicy policyForRow(const Box&b){return carvePolicy(classifyLayer(b),b.flags);}

// ---------- house styles (English archetypes) ----------
enum Style {StyleGeorgianTerrace,StyleVictorianTerrace,StyleEdwardianSemi,
 StyleInterwarSemi,StyleStuccoVilla,StyleCottage,StyleMansionBlock,
 StylePostwarEstate,StyleTowerBlock,StyleShopParade,StyleOfficeBlock,
 StyleLandmark,StyleCount};
struct StyleInfo {
 const char*name;
 U facade[4],door[4],trim,roof;
 float bayProb,chimneyProb,porchProb,railingProb,dishProb;
 int interior;      // recipe id, see interiorRecipes
 float density;     // interior prop density multiplier
 bool residential;
};
static const StyleInfo styles[StyleCount]={
 {"Georgian terrace",{0xd8c6a8,0xc9b18c,0xb59a72,0xe4d7bd},
  {0x1d2b2a,0x40242a,0x24344d,0x101214},0xf2ead8,0x4a4d52,
  .15f,.95f,.55f,.80f,.05f,0,1.05f,true},
 {"Victorian terrace",{0x9a5a40,0x8a4c34,0xa86a4a,0x7d4430},
  {0x5d1f24,0x1f3a2d,0x24344d,0x2b2b2e},0xe8ddc8,0x3f4247,
  .75f,.95f,.35f,.55f,.35f,1,1.10f,true},
 {"Edwardian semi",{0xa26044,0x96563c,0xb07050,0x8a4e36},
  {0x274036,0x5d1f24,0x1d2b3a,0x3a2a1c},0xf0e6d2,0x6b3f30,
  .85f,.90f,.60f,.40f,.30f,1,1.05f,true},
 {"Interwar semi",{0xb08a68,0xa67c5c,0xbaa084,0x9c7a5e},
  {0x24344d,0x5d1f24,0x274036,0x40242a},0xe6ddca,0x7a4632,
  .65f,.85f,.50f,.30f,.45f,2,.95f,true},
 {"Stucco villa",{0xeee4d0,0xe6dcc4,0xf4ecdc,0xdccfb2},
  {0x101214,0x1d2b2a,0x40242a,0x24344d},0xf8f2e2,0x4a4d52,
  .30f,.80f,.70f,.75f,.10f,0,1.15f,true},
 {"Cottage",{0xcbb894,0xbaa27e,0xd8c8a8,0xa8906c},
  {0x274036,0x5d1f24,0x3a2a1c,0x24344d},0xf0e6d2,0x5c4a38,
  .10f,.90f,.45f,.25f,.20f,3,.90f,true},
 {"Mansion block",{0xa85f42,0x9a5438,0xb46c4c,0x8f4c34},
  {0x1d2b2a,0x40242a,0x101214,0x24344d},0xece0c8,0x3f4247,
  .55f,.85f,.65f,.70f,.15f,0,1.10f,true},
 {"Postwar estate",{0xb49a7c,0xa89070,0xc0aa8c,0x9c8468},
  {0x24344d,0x5d1f24,0x274036,0x2b2b2e},0xe2dccf,0x55585e,
  .05f,.25f,.15f,.20f,.65f,2,.90f,true},
 {"Tower block",{0xb8b0a2,0xa8a094,0xc4bcb0,0x989084},
  {0x2b2b2e,0x24344d,0x5d1f24,0x274036},0xd8d2c4,0x4a4d52,
  0.f,.05f,.05f,.10f,.80f,2,.85f,true},
 {"Shop parade",{0xa26044,0x9a5a40,0xb8a888,0x8a4c34},
  {0x1d2b2a,0x40242a,0x24344d,0x101214},0xe8ddc8,0x3f4247,
  .20f,.70f,.10f,.30f,.40f,4,1.00f,false},
 {"Office block",{0x8fa3ad,0x7d929e,0xa3b4bc,0x6d828e},
  {0x1d2b2a,0x101214,0x24344d,0x2b2b2e},0xc8d2d8,0x3a3e44,
  0.f,.02f,.05f,.05f,.05f,5,.80f,false},
 {"Landmark",{0xd8c6a8,0xc9b18c,0xe4d7bd,0xb59a72},
  {0x101214,0x40242a,0x1d2b2a,0x24344d},0xf4ecd8,0x3f4247,
  .10f,.60f,.80f,.85f,0.f,6,1.30f,false},
};

// Per-owner aggregates from one scan of the box rows. Anchors are row ids
// of representative door / shopfront / window / roof rows (-1 = none).
struct OwnerStats {
 V lo,hi;
 int rows,wallRows,windowRows,doorRow,shopRow,windowRow,roofRow,roomRows,postRows;
 int maxFloor,style;
 float brickLum,stuccoLum,glassArea,wallArea;
 U seed;
};
static OwnerStats ownerStats[OWNER_MAX];
static bool ownersScanned;
static int roomCandidates;
static void scanOwners(const Box*src,int n){
 roomCandidates=0;
 for(int i=0;i<OWNER_MAX;i++){
  auto&o=ownerStats[i];o={};o.lo={1e8f,1e8f,1e8f};o.hi={-1e8f,-1e8f,-1e8f};
  o.doorRow=o.shopRow=o.windowRow=o.roofRow=-1;o.style=-1;
  o.seed=hashU(U(i)*0x85ebca6bu^0x27d4eb2fu);
 }
 static float brickSum[OWNER_MAX],stuccoSum[OWNER_MAX];
 static int brickN[OWNER_MAX],stuccoN[OWNER_MAX];
 for(int i=0;i<OWNER_MAX;i++)brickSum[i]=stuccoSum[i]=0,brickN[i]=stuccoN[i]=0;
 for(int r=0;r<n;r++){
  const Box&b=src[r];U id=b.group/100;
  if((b.flags&512)&&b.s.y>2.1f&&b.s.y<4.6f&&b.s.x*b.s.z>8.f&&b.s.x*b.s.z<90.f)
   roomCandidates++;
  if(!id||id>=OWNER_MAX||(b.flags&16384))continue;
  OwnerStats&o=ownerStats[id];o.rows++;
  int floor=int(b.group%100);if(floor>o.maxFloor)o.maxFloor=floor;
  if(b.flags&512){o.roomRows++;continue;}
  if(b.flags&8192)continue;
  V lo=b.p-b.s*.5f,hi=b.p+b.s*.5f;
  o.lo={mn(o.lo.x,lo.x),mn(o.lo.y,lo.y),mn(o.lo.z,lo.z)};
  o.hi={mx(o.hi.x,hi.x),mx(o.hi.y,hi.y),mx(o.hi.z,hi.z)};
  U mat=b.flags&255;float w=mx(b.s.x,b.s.z),d=mn(b.s.x,b.s.z);
  if(b.flags&256)o.postRows++;
  if(mat==3||mat==0){
   o.wallRows++;o.wallArea+=w*b.s.y;
   if(mat==3){brickSum[id]+=luminance(b.rgb);brickN[id]++;}
   else if(b.s.y>1.2f){stuccoSum[id]+=luminance(b.rgb);stuccoN[id]++;}
   if(o.roofRow<0||b.p.y>src[o.roofRow].p.y)o.roofRow=r;
  }
  if(mat==5){
   o.windowRows++;o.glassArea+=w*b.s.y;
   if(b.p.y<3.5f&&b.s.y>2.3f&&w>1.55f&&d<.4f){if(o.shopRow<0)o.shopRow=r;}
   else if(o.windowRow<0||b.p.y<src[o.windowRow].p.y)o.windowRow=r;
  }
  if(mat==6&&w>.68f&&w<1.72f&&d<.2f&&b.s.y>1.9f&&b.s.y<2.95f&&b.p.y<3.f)
   if(o.doorRow<0)o.doorRow=r;
 }
 for(int i=1;i<OWNER_MAX;i++){
  auto&o=ownerStats[i];
  o.brickLum=brickN[i]?brickSum[i]/brickN[i]:0;
  o.stuccoLum=stuccoN[i]?stuccoSum[i]/stuccoN[i]:0;
 }
 ownersScanned=true;
}
static Style classifyStyle(const OwnerStats&o){
 if(!o.rows||o.hi.x<o.lo.x)return StyleOfficeBlock;
 float height=o.hi.y-mx(0.f,o.lo.y);
 float width=o.hi.x-o.lo.x,depth=o.hi.z-o.lo.z;
 float foot=width*depth,front=mx(width,depth);
 int floors=o.maxFloor>0?o.maxFloor+1:int(height/3.f+.5f);
 float glass=o.wallArea>1?o.glassArea/(o.wallArea+o.glassArea):0;
 bool stucco=o.stuccoLum>.62f&&o.brickLum<.45f;
 if(height>30.f||floors>=10)return glass>.45f?StyleOfficeBlock:StyleTowerBlock;
 if(o.shopRow>=0&&height<17.f)return StyleShopParade;
 if(glass>.5f&&floors>=4)return StyleOfficeBlock;
 if(floors>=4&&floors<=8&&foot>260.f)return stucco?StyleStuccoVilla:StyleMansionBlock;
 if(floors<=3&&foot<95.f&&height<7.5f)return StyleCottage;
 if(stucco&&foot>150.f)return StyleStuccoVilla;
 if(floors>=3&&front<9.f)return stucco?StyleGeorgianTerrace:StyleVictorianTerrace;
 if(floors>=4)return StylePostwarEstate;
 if(front>=8.5f&&o.brickLum>.5f)return StyleInterwarSemi;
 if(front>=7.5f)return StyleEdwardianSemi;
 return stucco?StyleGeorgianTerrace:StyleVictorianTerrace;
}
static Style styleOf(int owner){
 if(owner<1||owner>=OWNER_MAX)return StyleOfficeBlock;
 OwnerStats&o=ownerStats[owner];
 if(o.style<0)o.style=int(classifyStyle(o));
 return Style(o.style);
}
static bool isHouseStyle(Style s){
 return styles[s].residential&&s!=StyleTowerBlock&&s!=StyleMansionBlock;
}

// Parametric exterior identity for one house. Discrete choices come from
// the style palettes; facade/door colours also carry a continuous seeded
// shade jitter, so two houses sharing every discrete choice still differ.
struct HouseParams {
 U facade,door,trim,roof,seed;
 int lintel;        // 0 stone, 1 brick arch, 2 stucco hood, 3 timber
 int chimneyPots;   // 0 = no stack drawn
 bool bay,porch,railing,dish;
 float baySide;     // -1 / +1 lateral side of the bay
};
static HouseParams houseParams(int owner,Style style){
 const StyleInfo&info=styles[style];
 U seed=hashU(U(owner)*0x85ebca6bu^U(style)*0x27d4eb2fu^0x165667b1u);
 HouseParams p{};p.seed=seed;
 p.facade=tintJitter(info.facade[hashU(seed^1)%4],seed,20);
 p.door=tintJitter(info.door[hashU(seed^3)%4],seed,30);
 p.trim=shade(info.trim,randRange(seed,5,.94f,1.05f));
 p.roof=shade(info.roof,randRange(seed,6,.9f,1.08f));
 p.lintel=int(hashU(seed^7)%4);
 p.bay=rand01(seed,8)<info.bayProb;
 p.baySide=rand01(seed,9)<.5f?-1.f:1.f;
 p.chimneyPots=rand01(seed,10)<info.chimneyProb?1+int(hashU(seed^11)%4):0;
 p.porch=rand01(seed,12)<info.porchProb;
 p.railing=rand01(seed,13)<info.railingProb;
 p.dish=rand01(seed,14)<info.dishProb;
 return p;
}

// ---------- spatial probe over the source rows ----------
// Built once per generation pass from the raw box array (works identically
// inside loadCity before the engine grid exists, and lazily after it).
// Only rows that can be ground or a low obstacle are indexed.
struct Probe {
 const Box*src;int n;
 int*head;int*next;int*rows;int count;
 static constexpr int tableBits=18,tableSize=1<<tableBits;
 static int cellOf(float v){return fl(v*.25f);}
 static int keyOf(int cx,int cz){
  return int(hashU(U(cx)*0x8da6b343u^U(cz)*0xd8163841u)&(tableSize-1));
 }
 static int cellKey(float x,float z){return keyOf(cellOf(x),cellOf(z));}
 static bool indexable(const Box&b){
  if(b.flags&(16384|512|8192))return false;  // visual / interior / lift
  float bottom=b.p.y-.5f*b.s.y,top=b.p.y+.5f*b.s.y;
  return bottom<2.2f&&top>-2.f&&b.s.x<80.f&&b.s.z<80.f;
 }
 void build(const Box*boxesIn,int countIn){
  src=boxesIn;n=countIn;count=0;
  for(int r=0;r<n;r++)if(indexable(src[r]))count++;
  head=(int*)alloc(sizeof(int)*tableSize);
  next=(int*)alloc(sizeof(int)*mx(1,count));
  rows=(int*)alloc(sizeof(int)*mx(1,count));
  for(int i=0;i<tableSize;i++)head[i]=-1;
  int at=0;
  for(int r=0;r<n;r++){
   if(!indexable(src[r]))continue;
   const Box&b=src[r];
   // Register in every 4m cell the footprint touches (capped: huge slabs
   // are ground, found via the centre cell of any query inside them only
   // if registered widely; cap at 9x9 cells and rely on depth band).
   int x0=cellOf(b.p.x-.5f*b.s.x),x1=cellOf(b.p.x+.5f*b.s.x);
   int z0=cellOf(b.p.z-.5f*b.s.z),z1=cellOf(b.p.z+.5f*b.s.z);
   int span=(b.s.y<.6f&&b.p.y+.5f*b.s.y<1.f)?16:8; // ground slabs register wider
   if(x1-x0>span||z1-z0>span){x0=x1=cellOf(b.p.x);z0=z1=cellOf(b.p.z);}
   for(int cz=z0;cz<=z1;cz++)for(int cx=x0;cx<=x1;cx++){
    if(at>=count){ // multi-cell registration overflow: grow once
     int cap=count*2+1024;
     int*nn=(int*)alloc(sizeof(int)*cap);int*nr=(int*)alloc(sizeof(int)*cap);
     for(int i=0;i<at;i++){nn[i]=next[i];nr[i]=rows[i];}
     dealloc(next);dealloc(rows);next=nn;rows=nr;count=cap;
    }
    int key=keyOf(cx,cz);
    rows[at]=r;next[at]=head[key];head[key]=at;at++;
   }
  }
  count=at;
 }
 void release(){dealloc(head);dealloc(next);dealloc(rows);head=next=rows=nullptr;}
 // Highest walkable top at (x,z) at or below 2.2m; -1000 if none.
 // Also reports that row's flags/rgb so callers can reject water/grass.
 float ground(float x,float z,U*flagsOut=nullptr,U*rgbOut=nullptr)const{
  float best=-1000;U bf=0,br=0;
  int key=cellKey(x,z);
  for(int e=head[key];e>=0;e=next[e]){
   const Box&b=src[rows[e]];
   if(ab(x-b.p.x)>.5f*b.s.x||ab(z-b.p.z)>.5f*b.s.z)continue;
   float top=b.p.y+.5f*b.s.y;
   if(top>.62f||top<best)continue;   // pavement/kerb tops, not obstacles
   // A wall base is not ground: require a slab-like top or street flag.
   if(!(b.flags&1024)&&b.s.y>1.2f&&(b.flags&255)!=2)continue;
   best=top;bf=b.flags;br=b.rgb;
  }
  if(flagsOut)*flagsOut=bf;
  if(rgbOut)*rgbOut=br;
  return best;
 }
 // Any existing box intruding into the footprint above ground level?
 bool blocked(float cx,float cz,float halfW,float halfD,float gy)const{
  int x0=cellOf(cx-halfW),x1=cellOf(cx+halfW);
  int z0=cellOf(cz-halfD),z1=cellOf(cz+halfD);
  for(int cz2=z0;cz2<=z1;cz2++)for(int cx2=x0;cx2<=x1;cx2++){
   int key=keyOf(cx2,cz2);
   for(int e=head[key];e>=0;e=next[e]){
    const Box&b=src[rows[e]];
    float top=b.p.y+.5f*b.s.y,bottom=b.p.y-.5f*b.s.y;
    if(top<=gy+.22f||bottom>gy+2.3f)continue;      // ground slab / overhead
    if(ab(cx-b.p.x)<halfW+.5f*b.s.x-.02f&&
       ab(cz-b.p.z)<halfD+.5f*b.s.z-.02f)return true;
   }
  }
  return false;
 }
 // Nearest owner row within radius (emit-mode anchor / house lookup).
 int nearestOwnerRow(float x,float z,float radius)const{
  int best=-1;float bestD=radius*radius;
  int key=cellKey(x,z);
  for(int e=head[key];e>=0;e=next[e]){
   const Box&b=src[rows[e]];
   if(b.group<100)continue;
   float dx=b.p.x-x,dz=b.p.z-z,d=dx*dx+dz*dz;
   if(d<bestD){bestD=d;best=rows[e];}
  }
  return best;
 }
};

// ---------- clutter items / parts ----------
enum Kind {KindBin,KindWheelie,KindBench,KindBikeRack,KindABoard,
 KindCafeSet,KindCrates,KindScaffold,KindBusStop,KindPhoneBox,
 KindPlanter,KindBarrels,KindCount};
static const char*kindNames[KindCount]={"bin","wheelie bins","bench",
 "bike rack","A-board","cafe set","crates","scaffolding","bus stop",
 "phone box","planter","barrels"};
struct Part {V p,s;U rgb,flags;int anchor;U kind;};
struct Item {V p;float radius;int first,n,anchor;U kind,seed;};
constexpr int MAX_PARTS=220000,MAX_ITEMS=60000;
static Part parts[MAX_PARTS];
static Item items[MAX_ITEMS];
static int nParts,nItems,partsDropped,itemsDropped;
static int kindCounts[KindCount];
static int rejectGround,rejectBlocked,rejectLane,rejectSpacing;

// Local frame: origin at ground point, u = along frontage, n = outward.
// Facing is axis-aligned, so parts stay axis-aligned in world space.
struct Frame {
 V origin,u,n;      // u,n are unit axis vectors, y is up
 int anchor;U kind,seed;
 void part(float a,float y,float d,float w,float h,float depth,U rgb,U mat)const{
  if(nParts>=MAX_PARTS){partsDropped++;return;}
  V p=origin+u*a+n*d+V{0,y,0};
  V s=ab(u.x)>.5f?V{w,h,depth}:V{depth,h,w};
  parts[nParts++]={p,s,rgb,1024u|mat,anchor,kind};
 }
};

// ---------- object recipes (local: a=along, y=up from ground, d=out) ----------
static void buildBin(const Frame&f){
 U body=rand01(f.seed,1)<.5f?0x2e4a38:0x2b2e30;   // council green / black
 f.part(0,.34f,0,.46f,.68f,.46f,body,7);
 f.part(0,.71f,0,.5f,.07f,.5f,shade(body,1.18f),7);
 f.part(0,.56f,.235f,.3f,.09f,.02f,0x14161a,7);   // aperture
 f.part(0,.05f,0,.4f,.1f,.4f,0x1c1e20,7);
}
static void buildWheelie(const Frame&f){
 static const U cols[3]={0x2e4a38,0x2b2e30,0x5a4632};
 int n=2+(rand01(f.seed,1)<.4f?1:0);
 for(int i=0;i<n;i++){
  float a=(i-(n-1)*.5f)*.62f;U c=cols[(hashU(f.seed^U(i+2)))%3];
  f.part(a,.52f,0,.56f,1.04f,.62f,c,7);
  f.part(a,1.07f,-.02f,.58f,.07f,.64f,shade(c,1.15f),7);
  f.part(a,.09f,-.3f,.44f,.18f,.08f,0x1c1e20,7); // wheels
  f.part(a,.98f,-.34f,.4f,.05f,.05f,shade(c,.8f),7);
 }
}
static void buildBench(const Frame&f){
 U wood=0x7a5a3c,iron=0x2e3436;
 for(int i=-1;i<=1;i+=2){
  f.part(i*.82f,.23f,0,.07f,.46f,.55f,iron,4);
  f.part(i*.82f,.62f,-.26f,.07f,.5f,.07f,iron,4);
 }
 for(int i=0;i<3;i++)f.part(0,.46f,-.18f+i*.18f,1.85f,.045f,.15f,wood,6);
 for(int i=0;i<2;i++)f.part(0,.68f+i*.2f,-.28f,1.85f,.13f,.04f,wood,6);
}
static void buildBikeRack(const Frame&f){
 // Sheffield stands: inverted-U hoops in a row.
 int n=3+(rand01(f.seed,1)<.5f?1:0);
 for(int i=0;i<n;i++){
  float a=(i-(n-1)*.5f)*.95f;
  for(int j=-1;j<=1;j+=2)f.part(a,.36f,j*.33f,.055f,.72f,.055f,0x9aa2a6,4);
  f.part(a,.74f,0,.055f,.055f,.72f,0xaab2b6,4);
 }
}
static void buildABoard(const Frame&f){
 U face=rand01(f.seed,1)<.5f?0xf2ead8:0x2e3436;
 U ink=face==0xf2ead8?0x8a3324:0xf2ead8;
 // Lean faked with stepped panels (Box rows cannot tilt).
 f.part(0,.42f,.1f,.62f,.84f,.035f,face,6);
 f.part(0,.42f,-.1f,.62f,.84f,.035f,shade(face,.88f),6);
 f.part(0,.86f,0,.64f,.05f,.24f,0x4a3a28,6);
 f.part(0,.55f,.122f,.46f,.34f,.012f,ink,7);
 f.part(0,.24f,.122f,.38f,.1f,.012f,ink,7);
 for(int j=-1;j<=1;j+=2)f.part(j*.26f,.03f,0,.06f,.06f,.34f,0x4a3a28,6);
}
static void buildCafeSet(const Frame&f){
 U top=rand01(f.seed,1)<.5f?0xe8e2d4:0x8a6a4a;
 f.part(0,.72f,0,.78f,.04f,.78f,top,6);
 f.part(0,.36f,0,.07f,.7f,.07f,0x2e3436,4);
 f.part(0,.03f,0,.5f,.05f,.5f,0x2e3436,4);
 for(int i=-1;i<=1;i+=2){                        // two chairs
  float a=i*.72f;
  f.part(a,.45f,0,.42f,.04f,.42f,0x6b4e34,6);
  f.part(a+i*.2f,.68f,0,.04f,.5f,.42f,0x6b4e34,6);
  for(int j=-1;j<=1;j+=2)for(int k=-1;k<=1;k+=2)
   f.part(a+j*.17f,.22f,k*.17f,.04f,.44f,.04f,0x4a3a28,6);
 }
 if(rand01(f.seed,2)<.45f){                      // parasol
  f.part(0,1.15f,0,.045f,2.3f,.045f,0x8a7a5c,6);
  f.part(0,2.28f,0,1.9f,.06f,1.9f,rand01(f.seed,3)<.5f?0xb84a3c:0xe8ddc8,7);
  f.part(0,2.14f,0,1.55f,.05f,1.55f,shade(0xb84a3c,.85f),7);
 }
 // Cup + plate dressing on the table.
 f.part(.18f,.78f,.12f,.09f,.08f,.09f,0xf4f0e6,7);
 f.part(-.16f,.755f,-.1f,.2f,.025f,.2f,0xf4f0e6,7);
}
static void buildCrates(const Frame&f){
 int n=3+int(hashU(f.seed^1)%4);
 f.part(0,.07f,0,1.1f,.14f,.9f,0x9a7a52,6);      // pallet
 for(int i=0;i<n;i++){
  float a=(rand01(f.seed,U(10+i))-.5f)*.5f,d=(rand01(f.seed,U(20+i))-.5f)*.35f;
  float y=.14f+.19f+i*.38f;
  U c=i%2?0x3a5a8a:0x8a6a42;                    // plastic / wood crate
  f.part(a,y,d,.58f,.36f,.44f,c,i%2?7:6);
  f.part(a,y+.16f,d,.62f,.05f,.48f,shade(c,1.15f),i%2?7:6);
 }
}
static void buildBarrels(const Frame&f){
 int n=2+(rand01(f.seed,1)<.5f?1:0);
 for(int i=0;i<n;i++){
  float a=(i-(n-1)*.5f)*.68f;
  f.part(a,.45f,0,.58f,.9f,.58f,0x6b4e34,6);
  f.part(a,.18f,0,.62f,.06f,.62f,0x2e3436,4);
  f.part(a,.72f,0,.62f,.06f,.62f,0x2e3436,4);
  f.part(a,.92f,0,.52f,.05f,.52f,0x7d5c3e,6);
 }
}
static void buildPlanter(const Frame&f){
 f.part(0,.26f,0,1.5f,.52f,.6f,0x4a4d52,0);
 f.part(0,.54f,0,1.42f,.06f,.52f,0x3a2e22,6);
 for(int i=0;i<4;i++){
  float a=-.55f+i*.37f;
  f.part(a,.78f,0,.34f,.42f,.4f,i%2?0x3f6034:0x4a6e3a,8);
  if(rand01(f.seed,U(30+i))<.6f)
   f.part(a,.95f,.12f,.16f,.12f,.16f,i%2?0xc45a6e:0xe0b45a,7);
 }
}
static void buildPhoneBox(const Frame&f){
 U red=0xb02a20,glass=0x9fc4cc;
 for(int i=-1;i<=1;i+=2)for(int j=-1;j<=1;j+=2)
  f.part(i*.42f,1.22f,j*.42f,.09f,2.44f,.09f,red,4);
 f.part(0,.06f,0,.95f,.12f,.95f,0x8a8d90,0);
 f.part(0,2.5f,0,.98f,.14f,.98f,red,4);
 f.part(0,2.66f,0,.8f,.2f,.8f,shade(red,.9f),4);
 f.part(0,2.32f,.44f,.86f,.2f,.03f,0xf4ecd8,7);  // TELEPHONE band
 f.part(0,2.32f,-.44f,.86f,.2f,.03f,0xf4ecd8,7);
 for(int i=-1;i<=1;i+=2){
  f.part(i*.44f,1.35f,0,.03f,1.7f,.78f,glass,5);
  f.part(0,1.35f,i*.44f,.78f,1.7f,.03f,i>0?glass:shade(glass,.8f),5);
  f.part(i*.44f,.32f,0,.04f,.5f,.84f,red,4);
  f.part(0,.32f,i*.44f,.84f,.5f,.04f,red,4);
 }
 f.part(.3f,1.5f,-.3f,.16f,.3f,.12f,0x1c1e20,7);  // phone unit
}
static void buildBusStop(const Frame&f){
 U frame=0x2e4a52,glass=0xa8c8d0;
 for(int i=-1;i<=1;i+=2){
  f.part(i*1.7f,1.25f,-.55f,.08f,2.5f,.08f,frame,4);
  f.part(i*1.7f,1.25f,.45f,.08f,2.5f,.08f,frame,4);
  f.part(i*1.72f,1.3f,-.05f,.03f,1.9f,.95f,glass,5);
 }
 f.part(0,1.3f,-.57f,3.4f,1.9f,.03f,glass,5);
 f.part(0,2.56f,-.05f,3.7f,.09f,1.35f,frame,4);
 f.part(0,2.44f,.58f,3.7f,.16f,.04f,0xb02a20,7);  // red band
 f.part(0,.55f,-.3f,3.1f,.06f,.42f,0x7a5a3c,6);   // bench seat
 f.part(0,.28f,-.3f,3.1f,.5f,.06f,frame,4);
 f.part(2.15f,1.6f,.3f,.06f,3.2f,.06f,0x3a3e44,4);// flag pole
 f.part(2.15f,2.95f,.3f,.5f,.62f,.03f,0xf4f0e6,7);
 f.part(2.15f,3.12f,.32f,.42f,.2f,.012f,0xb02a20,7);
 f.part(-1.1f,1.45f,-.52f,.85f,1.25f,.02f,0xe8ddc8,7); // timetable/poster
}
static void buildScaffold(const Frame&f,float width,float height){
 // Frame origin at facade face; scaffold stands proud of it (d>0 out).
 int bays=int(clamp(width/2.1f,1,6));
 float bayW=width/bays,depth=.95f;
 int levels=int(clamp(height/2.05f,1,6));
 U tube=0xb8bcbe,board=0xb08a5c;
 for(int i=0;i<=bays;i++){
  float a=-width*.5f+i*bayW;
  f.part(a,height*.5f,depth,.055f,height,.055f,tube,4);
  f.part(a,height*.5f,.12f,.055f,height,.055f,tube,4);
  f.part(a,.06f,depth,.22f,.12f,.22f,board,6);
 }
 // Long members are segmented: a part footprint over 6m2 would be
 // carve-immune as a group=0 slab (see carve.inc immune()).
 int segs=int(clamp(width/2.7f,1,5));float segW=width/segs;
 for(int l=1;l<=levels;l++){
  float y=mn(height,l*2.05f);
  for(int sg=0;sg<segs;sg++){
   float a=-width*.5f+(sg+.5f)*segW;
   f.part(a,y,depth,segW,.05f,.05f,tube,4);
   f.part(a,y-.5f,depth,segW,.04f,.04f,tube,4);   // guard rail
   f.part(a,y+.04f,depth*.55f,segW,.05f,depth,board,6); // boards
   f.part(a,y+.22f,depth+.02f,segW,.18f,.03f,board,6);  // toe board
  }
 }
 // Ladder at one end + debris netting strip on the top lift.
 float la=width*.5f-.35f;
 for(int j=-1;j<=1;j+=2)f.part(la+j*.2f,height*.5f,depth+.18f,.04f,height,.04f,tube,4);
 for(float y=.3f;y<height;y+=.32f)f.part(la,y,depth+.18f,.44f,.035f,.035f,tube,4);
 for(int sg=0;sg<segs;sg++)
  f.part(-width*.5f+(sg+.5f)*segW,height-.55f,depth+.05f,segW,1.0f,.015f,0x3a6e52,7);
}
static float kindRadius(U kind){
 switch(kind){
  case KindBin:return .42f;case KindWheelie:return 1.0f;
  case KindBench:return 1.05f;case KindBikeRack:return 1.7f;
  case KindABoard:return .5f;case KindCafeSet:return 1.25f;
  case KindCrates:return .75f;case KindScaffold:return 3.4f;
  case KindBusStop:return 2.3f;case KindPhoneBox:return .75f;
  case KindPlanter:return .9f;default:return .85f;
 }
}
static void buildKind(const Frame&f,float scaffoldW=0,float scaffoldH=0){
 switch(f.kind){
  case KindBin:buildBin(f);break;
  case KindWheelie:buildWheelie(f);break;
  case KindBench:buildBench(f);break;
  case KindBikeRack:buildBikeRack(f);break;
  case KindABoard:buildABoard(f);break;
  case KindCafeSet:buildCafeSet(f);break;
  case KindCrates:buildCrates(f);break;
  case KindBarrels:buildBarrels(f);break;
  case KindPlanter:buildPlanter(f);break;
  case KindPhoneBox:buildPhoneBox(f);break;
  case KindBusStop:buildBusStop(f);break;
  case KindScaffold:buildScaffold(f,scaffoldW,scaffoldH);break;
  default:break;
 }
}

// ---------- placement ----------
struct ShopSite {const char*title,*area;float x,z,fx,fz;};
struct HouseSite {int owner,doorRow;float x,z,fx,fz,width,height;Style style;};
enum Trade {TradeCafe,TradePub,TradeFood,TradeRetail,TradeServices};
static Trade tradeOf(const char*title){
 if(contains(title,"CAFE")||contains(title,"COFFEE")||contains(title,"TEA ")||
    contains(title,"BAKES")||contains(title,"BAKERY")||contains(title,"COSTA")||
    contains(title,"NERO")||contains(title,"PRET")||contains(title,"GREGGS")||
    contains(title,"GAILS")||contains(title,"DINER")||contains(title,"PAUL"))
  return TradeCafe;
 if(contains(title,"THE ")&&(contains(title,"AND")||contains(title,"ARMS")||
    contains(title,"TAVERN")||contains(title,"INN")))return TradePub;
 if(contains(title,"TESCO")||contains(title,"SAINSBURYS")||contains(title,"CO OP")||
    contains(title,"SPAR")||contains(title,"WAITROSE")||contains(title,"FOODS")||
    contains(title,"GROCERS")||contains(title,"MARKET")||contains(title,"DELI")||
    contains(title,"BREAD")||contains(title,"CAKES")||contains(title,"STEMS")||
    contains(title,"ROSES"))return TradeFood;
 if(contains(title,"TAILORS")||contains(title,"HATS")||contains(title,"PRESS")||
    contains(title,"SHELL"))return TradeServices;
 return TradeRetail;
}

static int placedHead[1<<15];
static int placedNext[MAX_ITEMS];
static bool spacingClear(V p,float radius,U kind=KindCount){
 int cx=Probe::cellOf(p.x),cz=Probe::cellOf(p.z);
 for(int dz=-1;dz<=1;dz++)for(int dx=-1;dx<=1;dx++){
  int key=int(hashU(U(cx+dx)*0x8da6b343u^U(cz+dz)*0xd8163841u)&((1<<15)-1));
  for(int e=placedHead[key];e>=0;e=placedNext[e]){
   const Item&it=items[e];
   // Scaffolding stands over bins/planters in reality; only keep it
   // clear of other large structures.
   if((kind==KindScaffold)!=(it.kind==KindScaffold)&&
      (kind==KindScaffold||it.kind==KindScaffold))continue;
   float ddx=it.p.x-p.x,ddz=it.p.z-p.z,need=(it.radius+radius)*.72f;
   if(ddx*ddx+ddz*ddz<need*need)return false;
  }
 }
 return true;
}
static void spacingAdd(int item){
 V p=items[item].p;
 int key=int(hashU(U(Probe::cellOf(p.x))*0x8da6b343u^
                   U(Probe::cellOf(p.z))*0xd8163841u)&((1<<15)-1));
 placedNext[item]=placedHead[key];placedHead[key]=item;
}

// Try to place one object in front of a facade. origin = door/entrance
// point at facade face, facing = outward unit axis. lateral/depth are the
// desired spot; seeded retries jitter them. All avoidance rules live here.
static bool tryPlace(const Probe&probe,V origin,V facing,U kind,U seed,
                     float lateral,float depth,int anchor,
                     float scaffoldW=0,float scaffoldH=0){
 if(nItems>=MAX_ITEMS){itemsDropped++;return false;}
 V u={-facing.z,0,facing.x};
 float radius=kindRadius(kind);
 for(int attempt=0;attempt<4;attempt++){
  float la=lateral+(attempt?randRange(seed,U(40+attempt),-1.4f,1.4f):0);
  float de=depth+(attempt?randRange(seed,U(50+attempt),-.35f,.45f):0);
  if(de<.55f||de>3.4f)continue;                    // pavement band only
  if(kind!=KindScaffold&&ab(la)<1.15f&&de<2.4f){rejectLane++;continue;}// doorway lane
  V centre=origin+u*la+facing*de;
  // Ground at centre + footprint corners must exist and be near-level,
  // and not be water or planting.
  float gy=probe.ground(centre.x,centre.z);
  U gflags=0;probe.ground(centre.x,centre.z,&gflags);
  if(gy<-100.f||gy<-1.6f||gy>2.6f){rejectGround++;continue;}
  if((gflags&255)==1||(gflags&2048)){rejectGround++;continue;}
  float halfAlong=kind==KindScaffold?scaffoldW*.42f:radius*.7f;
  float halfDepth=kind==KindScaffold?.5f:radius*.45f;
  bool level=true;
  for(int i=-1;i<=1&&level;i+=2)for(int j=-1;j<=1;j+=2){
   V c=centre+u*(i*halfAlong)+facing*(j*halfDepth);
   float g=probe.ground(c.x,c.z);
   if(g<-100.f||ab(g-gy)>.38f)level=false;
  }
  if(!level){rejectGround++;continue;}
  float halfW=ab(u.x)>.5f?radius:radius*.62f;
  float halfD=ab(u.x)>.5f?radius*.62f:radius;
  if(kind==KindScaffold){halfW=ab(u.x)>.5f?scaffoldW*.5f:.62f;
                         halfD=ab(u.x)>.5f?.62f:scaffoldW*.5f;}
  if(probe.blocked(centre.x,centre.z,halfW,halfD,gy)){rejectBlocked++;continue;}
  if(!spacingClear({centre.x,gy,centre.z},radius,kind)){rejectSpacing++;continue;}
  int first=nParts;
  Frame f{{centre.x,gy,centre.z},u,facing,anchor,kind,seed};
  buildKind(f,scaffoldW,scaffoldH);
  if(nParts==first)return false;
  items[nItems]={{centre.x,gy,centre.z},radius,first,nParts-first,anchor,kind,seed};
  spacingAdd(nItems);nItems++;kindCounts[kind]++;
  return true;
 }
 return false;
}

static void generateClutter(const Probe&probe,const ShopSite*shops,int nShops,
                            const HouseSite*houses,int nHouses){
 nParts=nItems=partsDropped=itemsDropped=0;
 rejectGround=rejectBlocked=rejectLane=rejectSpacing=0;
 for(int i=0;i<KindCount;i++)kindCounts[i]=0;
 for(int i=0;i<(1<<15);i++)placedHead[i]=-1;

 for(int i=0;i<nShops;i++){
  const ShopSite&s=shops[i];
  V origin={s.x,0,s.z},facing={s.fx,0,s.fz};
  if(ab(facing.x)+ab(facing.z)<.5f)continue;
  U seed=seedOf(s.x,s.z,hashU(U(i)*2654435761u));
  int anchor=probe.nearestOwnerRow(s.x-s.fx*1.5f,s.z-s.fz*1.5f,6.f);
  Trade trade=tradeOf(s.title);
  float side=rand01(seed,1)<.5f?-1.f:1.f;
  // Every shop: A-board near the door (clear of the lane) + litter bin.
  if(rand01(seed,2)<.82f)
   tryPlace(probe,origin,facing,KindABoard,seed^0xa1,side*randRange(seed,3,1.5f,2.6f),1.5f,anchor);
  if(rand01(seed,4)<.55f)
   tryPlace(probe,origin,facing,KindBin,seed^0xa2,-side*randRange(seed,5,2.2f,4.2f),2.7f,anchor);
  if(trade==TradeCafe){
   int sets=1+(rand01(seed,6)<.55f?1:0)+(rand01(seed,7)<.25f?1:0);
   for(int k=0;k<sets;k++)
    tryPlace(probe,origin,facing,KindCafeSet,seed^U(0xb0+k),
             (k-(sets-1)*.5f)*3.1f+randRange(seed,U(60+k),-.4f,.4f),2.15f,anchor);
   if(rand01(seed,8)<.4f)
    tryPlace(probe,origin,facing,KindPlanter,seed^0xb8,side*4.6f,1.1f,anchor);
  }else if(trade==TradePub){
   if(rand01(seed,6)<.8f)
    tryPlace(probe,origin,facing,KindBarrels,seed^0xc1,side*randRange(seed,7,2.4f,3.6f),1.0f,anchor);
   if(rand01(seed,8)<.65f)
    tryPlace(probe,origin,facing,KindBench,seed^0xc2,-side*randRange(seed,9,2.8f,4.4f),1.6f,anchor);
   if(rand01(seed,10)<.3f)
    tryPlace(probe,origin,facing,KindPhoneBox,seed^0xc3,-side*randRange(seed,11,5.5f,8.f),2.8f,anchor);
  }else if(trade==TradeFood){
   if(rand01(seed,6)<.75f)
    tryPlace(probe,origin,facing,KindCrates,seed^0xd1,side*randRange(seed,7,2.0f,3.4f),.95f,anchor);
   if(rand01(seed,8)<.5f)
    tryPlace(probe,origin,facing,KindBikeRack,seed^0xd2,-side*randRange(seed,9,3.2f,5.f),2.8f,anchor);
  }else{
   if(rand01(seed,6)<.45f)
    tryPlace(probe,origin,facing,KindBikeRack,seed^0xe1,side*randRange(seed,7,3.2f,5.2f),2.8f,anchor);
   if(rand01(seed,8)<.3f)
    tryPlace(probe,origin,facing,KindPlanter,seed^0xe2,-side*randRange(seed,9,2.6f,4.f),1.1f,anchor);
   if(rand01(seed,10)<.22f)
    tryPlace(probe,origin,facing,KindCrates,seed^0xe3,-side*randRange(seed,11,2.2f,3.6f),.95f,anchor);
  }
  // Street furniture seeded along shopping frontages.
  if(rand01(seed,20)<.07f)
   tryPlace(probe,origin,facing,KindBusStop,seed^0xf1,side*randRange(seed,21,7.f,11.f),2.85f,anchor);
  if(rand01(seed,22)<.028f)
   tryPlace(probe,origin,facing,KindPhoneBox,seed^0xf2,-side*randRange(seed,23,6.f,10.f),2.8f,anchor);
  if(rand01(seed,24)<.12f)
   tryPlace(probe,origin,facing,KindBench,seed^0xf3,-side*randRange(seed,25,5.f,8.f),2.6f,anchor);
 }

 for(int i=0;i<nHouses;i++){
  const HouseSite&h=houses[i];
  V origin={h.x,0,h.z},facing={h.fx,0,h.fz};
  U seed=hashU(U(h.owner)*0x85ebca6bu^0x27d4eb2fu);
  float side=rand01(seed,1)<.5f?-1.f:1.f;
  // Wheelie bins by the front door / gate, clear of the door lane.
  if(rand01(seed,2)<.88f)
   tryPlace(probe,origin,facing,KindWheelie,seed^0x11,
            side*randRange(seed,3,1.7f,2.7f),randRange(seed,4,.8f,1.5f),h.doorRow);
  if(rand01(seed,5)<.16f)
   tryPlace(probe,origin,facing,KindPlanter,seed^0x12,-side*randRange(seed,6,1.8f,2.8f),1.0f,h.doorRow);
  if(rand01(seed,7)<.07f)
   tryPlace(probe,origin,facing,KindBikeRack,seed^0x13,-side*randRange(seed,8,2.6f,4.f),2.6f,h.doorRow);
  if(rand01(seed,9)<.05f)
   tryPlace(probe,origin,facing,KindBench,seed^0x14,side*randRange(seed,10,3.f,4.6f),2.5f,h.doorRow);
  // Rare scaffolding against the facade (any house style).
  if(rand01(seed,15)<.008f&&h.height>=5.5f){
   float w=mn(h.width,12.f),ht=mn(h.height-.4f,12.3f);
   // Origin shifted so the frame sits against the wall, not the door.
   V wallOrigin=origin+V{-facing.z,0,facing.x}*(side*mn(2.5f,h.width*.22f));
   tryPlace(probe,wallOrigin,facing,KindScaffold,seed^0x15,0,.72f,h.doorRow,w,ht);
  }
 }
}

// ---------- interiors: dense recipes shared per style ----------
// Dressing is generated into a sink: sink(V centre,V fullSize,U rgb,U mat).
// Everything stays inside the room box (shrunk by 0.12m) so it can never
// poke through a facade, whatever the room shape. Axis-aligned rooms only;
// the engine wrapper skips sheared/rotated room rows.
struct InteriorRecipe {
 const char*name;
 U wall,wood,fabric,fabric2,rug,metal;
 float fireplaceProb,booksProb,plantProb;
};
static const InteriorRecipe interiorRecipes[7]={
 {"Georgian",0xe6dcc4,0x5c4230,0x6e3a3a,0x3a4a5c,0x7a3a34,0xb09554,.85f,.8f,.4f},
 {"Victorian",0xd8c8a8,0x4e3626,0x5c2e2e,0x2e4a3a,0x6e2e2e,0xa8884c,.9f,.7f,.5f},
 {"Modern",0xe2e0da,0xb08a5c,0x7a8a96,0xc46a4a,0x9aa4ac,0x8a9296,.08f,.45f,.6f},
 {"Cottage",0xefe4cc,0x7a5c3e,0x8a6a4a,0x6e7a52,0xa85a42,0x8a7a5c,.95f,.55f,.7f},
 {"Shop floor",0xe8e4da,0x9a7a52,0x3a5a8a,0xb84a3c,0xb8b2a4,0x9aa2a6,0.f,.2f,.25f},
 {"Office",0xdfe3e6,0xa8b0b4,0x44586a,0x7a8a96,0x8a949c,0x9aa2a6,0.f,.35f,.5f},
 {"Landmark",0xeadfc6,0x4e3626,0x6e1f24,0x2e4a3a,0x7a2430,0xc5a665,.7f,.85f,.35f},
};
enum RoomKind {RoomLiving,RoomBedroom,RoomKitchen,RoomDining,RoomStudy,RoomShop,RoomOffice};
template<class Sink>
static int dressInterior(Style style,RoomKind room,V centre,V size,U seed,Sink sink){
 const InteriorRecipe&rec=interiorRecipes[styles[style].interior];
 float density=styles[style].density;
 int made=0;
 float hx=mx(.4f,size.x*.5f-.12f),hz=mx(.4f,size.z*.5f-.12f);
 float floorY=centre.y-size.y*.5f,ceilY=centre.y+size.y*.5f;
 bool alongX=size.x>=size.z;
 auto put=[&](float a,float y,float d,float w,float h,float depth,U rgb,U mat){
  if(y+h*.5f>ceilY-.02f||y-h*.5f<floorY-.02f)return;
  V p=alongX?V{centre.x+a,y,centre.z+d}:V{centre.x+d,y,centre.z+a};
  V s=alongX?V{w,h,depth}:V{depth,h,w};
  // Hard clamp inside the room footprint.
  p.x=clamp(p.x,centre.x-size.x*.5f+s.x*.5f,centre.x+size.x*.5f-s.x*.5f);
  p.z=clamp(p.z,centre.z-size.z*.5f+s.z*.5f,centre.z+size.z*.5f-s.z*.5f);
  sink(p,s,rgb,mat);made++;
 };
 float A=(alongX?hx:hz),D=(alongX?hz:hx);   // half extents along / across
 U fabric=rand01(seed,1)<.5f?rec.fabric:rec.fabric2;
 if(room==RoomLiving||room==RoomStudy){
  // Rug, sofa facing a fireplace or media wall, armchairs, coffee table.
  put(0,floorY+.015f,0,mn(2*A*.72f,3.4f),.03f,mn(2*D*.66f,2.6f),rec.rug,7);
  float sofaA=mn(2.2f,1.5f*A);
  put(0,floorY+.32f,D-.62f,sofaA,.5f,.92f,fabric,7);
  put(0,floorY+.62f,D-.28f,sofaA,.85f,.24f,shade(fabric,.9f),7);
  for(int i=-1;i<=1;i+=2)put(i*(sofaA*.5f-.11f),floorY+.5f,D-.62f,.22f,.72f,.92f,shade(fabric,.95f),7);
  for(int i=0;i<3;i++)put((i-1)*sofaA*.3f,floorY+.6f,D-.72f,sofaA*.26f,.14f,.5f,shade(fabric,1.12f),7);
  put(0,floorY+.2f,D-1.65f,1.1f,.06f,.58f,rec.wood,6);
  for(int i=-1;i<=1;i+=2)for(int j=-1;j<=1;j+=2)
   put(i*.48f,floorY+.09f,D-1.65f+j*.22f,.05f,.18f,.05f,rec.wood,6);
  put(.22f,floorY+.27f,D-1.6f,.24f,.05f,.17f,0xb84a3c,7);   // book
  put(-.25f,floorY+.28f,D-1.72f,.09f,.09f,.09f,0xf4f0e6,7); // mug
  if(rand01(seed,2)<rec.fireplaceProb){
   put(0,floorY+.62f,-D+.18f,1.5f,1.24f,.36f,0xe8ddc8,0);   // surround
   put(0,floorY+.42f,-D+.3f,.86f,.84f,.2f,0x1c1a18,0);      // opening
   put(0,floorY+.18f,-D+.34f,.6f,.22f,.16f,0xd86a2c,7);     // fire glow block
   put(0,floorY+1.28f,-D+.2f,1.66f,.07f,.42f,rec.wood,6);   // mantel
   put(-.5f,floorY+1.42f,-D+.2f,.16f,.22f,.1f,rec.metal,4); // clock
   put(.52f,floorY+1.4f,-D+.2f,.1f,.18f,.1f,0x6e7a52,7);    // vase
  }else{
   put(0,floorY+.55f,-D+.32f,1.5f,.5f,.42f,rec.wood,6);     // media unit
   put(0,floorY+1.25f,-D+.14f,1.42f,.82f,.05f,0x12161c,7);  // TV
   put(0,floorY+1.25f,-D+.17f,1.34f,.74f,.02f,0x2c4a66,5);
  }
  for(int i=-1;i<=1;i+=2){                                  // armchairs
   if(rand01(seed,U(10+i))>density)continue;
   float a=i*(A-.55f);
   put(a,floorY+.32f,D-1.7f,.78f,.5f,.8f,shade(fabric,1.06f),7);
   put(a,floorY+.62f,D-1.38f,.78f,.85f,.2f,fabric,7);
  }
 }else if(room==RoomBedroom){
  float bedW=mn(1.6f,1.3f*A),bedL=mn(2.1f,1.7f*D);
  put(-A+bedW*.5f+.1f,floorY+.28f,0,bedW,.42f,bedL,0xf0ece2,7);
  put(-A+bedW*.5f+.1f,floorY+.52f,bedL*.14f,bedW-.06f,.1f,bedL*.68f,
      rand01(seed,3)<.5f?rec.fabric:rec.fabric2,7);         // duvet
  put(-A+bedW*.5f+.1f,floorY+.62f,-bedL*.5f+.06f,bedW,.95f,.12f,rec.wood,6);
  for(int i=-1;i<=1;i+=2)
   put(-A+bedW*.5f+.1f+i*bedW*.26f,floorY+.56f,-bedL*.38f,bedW*.4f,.13f,.42f,0xf8f4ea,7);
  for(int i=-1;i<=1;i+=2){                                  // bedside tables
   float a=-A+bedW+.42f;
   if(a>A-.3f)break;
   put(a,floorY+.26f,i*(bedL*.5f-.3f),.44f,.52f,.4f,rec.wood,6);
   put(a,floorY+.68f,i*(bedL*.5f-.3f),.2f,.3f,.2f,0xf2d492,7); // lamp
   break;
  }
  put(A-.35f,floorY+1.02f,-D*.35f,.66f,2.04f,mn(1.5f,1.3f*D),rec.wood,6); // wardrobe
  put(A-.35f,floorY+1.02f,-D*.35f,.04f,1.8f,.03f,shade(rec.wood,.8f),6);
  put(A-.32f,floorY+.42f,D*.55f,.6f,.84f,mn(1.2f,D),shade(rec.wood,1.08f),6); // drawers
  put(0,floorY+.015f,D*.3f,mn(2*A*.6f,2.6f),.03f,1.4f,rec.rug,7);
 }else if(room==RoomKitchen||room==RoomDining){
  // Counter run along the back wall, cooker, fridge, table + chairs.
  float run=mn(2*A-.3f,4.6f);
  put(0,floorY+.45f,-D+.34f,run,.9f,.64f,shade(rec.wood,1.12f),6);
  put(0,floorY+.93f,-D+.34f,run+.04f,.06f,.68f,0xd8d2c4,0);
  for(int i=0;i<4;i++)put(-run*.36f+i*run*.24f,floorY+.45f,-D+.67f,run*.2f,.72f,.02f,shade(rec.wood,.92f),6);
  put(run*.32f,floorY+.45f,-D+.36f,.62f,.9f,.6f,0x2b2e30,4); // cooker
  for(int i=0;i<4;i++)put(run*.32f+(i%2?.14f:-.14f),floorY+.97f,-D+.36f+(i<2?.14f:-.14f),.2f,.02f,.2f,0x14161a,4);
  put(-A+.42f,floorY+.92f,-D+.4f,.8f,1.84f,.72f,0xc8ccce,4); // fridge
  put(0,floorY+1.95f,-D+.24f,run*.7f,.78f,.34f,shade(rec.wood,1.05f),6); // wall units
  put(-run*.28f,floorY+1.02f,-D+.34f,.34f,.14f,.24f,0x9aa2a6,4); // toaster
  put(run*.05f,floorY+1.06f,-D+.3f,.2f,.22f,.2f,0x2e3436,4);     // kettle
  float tw=mn(1.7f,1.25f*A);
  put(0,floorY+.74f,D*.32f,tw,.05f,mn(1.05f,1.1f*D),rec.wood,6);
  for(int i=-1;i<=1;i+=2)for(int j=-1;j<=1;j+=2)
   put(i*(tw*.5f-.08f),floorY+.37f,D*.32f+j*(mn(1.05f,1.1f*D)*.5f-.08f),.06f,.74f,.06f,rec.wood,6);
  int chairs=4+(rand01(seed,4)<.5f?2:0);
  for(int i=0;i<chairs;i++){
   float a=(i%3-1)*tw*.34f,d=D*.32f+(i<3?-1:1)*(mn(1.05f,1.1f*D)*.5f+.3f);
   if(ab(d)>D-.25f)continue;
   put(a,floorY+.46f,d,.42f,.045f,.42f,shade(rec.wood,1.06f),6);
   put(a,floorY+.72f,d+(i<3?-.2f:.2f),.42f,.55f,.04f,rec.wood,6);
  }
 }else if(room==RoomShop){
  // Aisles of shelving with stocked goods, counter, till.
  int aisles=int(clamp((2*D-1.6f)/1.7f,1,5));
  for(int i=0;i<aisles;i++){
   float d=-D+1.1f+i*1.7f;if(d>D-.8f)break;
   float len=mn(2*A-1.6f,7.f);
   put(-.5f,floorY+.8f,d,len,1.6f,.55f,0xd8d2c4,4);
   for(int shelf=0;shelf<4;shelf++){
    float y=floorY+.28f+shelf*.42f;
    for(float a=-.5f-len*.46f;a<-.5f+len*.46f;a+=.34f){
     if(rand01(seed,U(100+i*40+shelf*9+int((a+10)*3)))>.82f)continue;
     static const U goods[6]={0xb84a3c,0x3a5a8a,0xe0b45a,0x4a7a4a,0xe8ddc8,0x8a4a6e};
     put(a,y,d+.3f,.28f,.3f,.06f,goods[hashU(seed^U(int((a+20)*7)+shelf*13+i))%6],7);
    }
   }
  }
  put(A-.75f,floorY+.52f,0,1.3f,1.04f,mn(2*D-1.f,3.2f),rec.wood,6); // counter
  put(A-.75f,floorY+1.14f,-.4f,.42f,.2f,.4f,0x2b2e30,7);            // till
  put(A-.75f,floorY+1.38f,-.4f,.36f,.28f,.03f,0x2c4a66,5);
 }else{ // office
  int desks=int(clamp(A*D/3.2f,1,6));
  for(int i=0;i<desks;i++){
   float a=(i%3-1)*mn(1.9f,A*.62f),d=(i<3?-1:1)*D*.42f;
   put(a,floorY+.73f,d,1.5f,.05f,.75f,0xe2ded2,6);
   for(int j=-1;j<=1;j+=2)put(a+j*.68f,floorY+.36f,d,.05f,.72f,.65f,rec.metal,4);
   put(a-.18f,floorY+1.06f,d-.18f,.56f,.36f,.04f,0x12161c,7); // monitor
   put(a-.18f,floorY+1.06f,d-.155f,.52f,.32f,.015f,0x2c4a66,5);
   put(a-.18f,floorY+.78f,d+.14f,.44f,.025f,.16f,0x2b2e30,7); // keyboard
   put(a+.42f,floorY+.8f,d+.1f,.09f,.09f,.09f,0xf4f0e6,7);
   put(a,floorY+.47f,d+.62f,.48f,.06f,.46f,rec.fabric,7);     // chair
   put(a,floorY+.82f,d+.84f,.48f,.66f,.06f,shade(rec.fabric,.92f),7);
  }
 }
 // Shared dressing: bookshelf, plant, floor lamp, wall pictures.
 if(rand01(seed,20)<rec.booksProb&&A>1.5f){
  float a=A-.24f,d=D*.45f;
  put(a,floorY+.95f,d,.4f,1.9f,mn(1.4f,1.2f*D),rec.wood,6);
  for(int shelf=0;shelf<4;shelf++){
   float y=floorY+.32f+shelf*.44f;
   for(float t=-.55f;t<.55f;t+=.11f){
    if(rand01(seed,U(200+shelf*17+int((t+2)*10)))>.85f)continue;
    static const U spines[6]={0x7a2e2e,0x2e4a6e,0x3a5c3a,0xc4a24a,0x5c3a5e,0xd8cbb0};
    put(a-.22f,y,d+t*mn(1.4f,1.2f*D)*.82f,.05f,.3f,.075f,
        spines[hashU(seed^U(shelf*31+int((t+2)*23)))%6],7);
   }
  }
 }
 if(rand01(seed,21)<rec.plantProb){
  put(-A+.42f,floorY+.24f,D-.42f,.42f,.48f,.42f,0xa85a42,7);
  put(-A+.42f,floorY+.82f,D-.42f,.55f,.72f,.55f,0x3f6034,8);
  put(-A+.42f,floorY+1.28f,D-.42f,.38f,.4f,.38f,0x4a6e3a,8);
 }
 if(rand01(seed,22)<.55f*density){
  put(A-.42f,floorY+.8f,D-.42f,.05f,1.6f,.05f,rec.metal,4);
  put(A-.42f,floorY+1.66f,D-.42f,.36f,.3f,.36f,0xf2d492,7);
 }
 for(int i=0;i<2;i++){
  if(rand01(seed,U(30+i))>.6f)continue;
  float a=(i?1:-1)*A*.45f;
  put(a,floorY+1.72f,-D+.05f,.72f,.92f,.05f,rec.wood,6);
  put(a,floorY+1.72f,-D+.085f,.6f,.8f,.02f,i?0x7a9ab8:0xb8a07a,7);
 }
 return made;
}
static RoomKind roomKindOf(Style style,int floor,float area,U seed){
 if(style==StyleShopParade&&floor==0)return RoomShop;
 if(style==StyleOfficeBlock)return RoomOffice;
 float r=rand01(seed,77);
 if(floor==0)return r<.55f?RoomLiving:r<.85f?RoomKitchen:RoomDining;
 return r<.62f?RoomBedroom:r<.82f?RoomStudy:RoomLiving;
}

// ---------- exterior parametric dressing ----------
// Anchored to the owner's door row; facing derived from the door's thin
// axis and the owner centre. All parts axis-aligned, proud of the facade.
template<class Sink>
static int dressExterior(int owner,const OwnerStats&o,const HouseParams&p,
                         const Box&door,Sink sink){
 int made=0;
 V centre=(o.lo+o.hi)*.5f;
 bool faceX=door.s.x<door.s.z;                 // thin axis = facing axis
 V facing=faceX?V{door.p.x>=centre.x?1.f:-1.f,0,0}
               :V{0,0,door.p.z>=centre.z?1.f:-1.f};
 V u={-facing.z,0,facing.x};
 float doorW=mx(door.s.x,door.s.z),doorBase=door.p.y-door.s.y*.5f;
 float faceOff=(faceX?door.s.x:door.s.z)*.5f;
 auto put=[&](float a,float y,float d,float w,float h,float depth,U rgb,U mat){
  V pos=V{door.p.x,0,door.p.z}+u*a+facing*(faceOff+d)+V{0,y,0};
  V s=ab(u.x)>.5f?V{w,h,depth}:V{depth,h,w};
  sink(pos,s,rgb,mat);made++;
 };
 // Door colour panel + furniture (the seeded identity of the house).
 put(0,door.p.y,.012f,doorW-.06f,door.s.y-.06f,.025f,p.door,6);
 put(0,door.p.y+door.s.y*.28f,.03f,doorW*.62f,.5f,.02f,shade(p.door,1.14f),6);
 put(doorW*.34f,door.p.y-.05f,.045f,.05f,.16f,.03f,0xc5a665,4); // handle
 put(0,doorBase+.02f,.28f,doorW+.5f,.09f,.56f,0x9a958a,0);      // step
 put(doorW*.5f+.28f,door.p.y+.55f,.02f,.22f,.3f,.03f,p.trim,0);// number plaque
 put(doorW*.5f+.28f,door.p.y+.55f,.04f,.13f,.2f,.012f,0x2b2e30,7);
 if(p.porch){
  put(0,doorBase+2.62f,.55f,doorW+1.15f,.09f,1.25f,p.roof,6);  // canopy
  put(0,doorBase+2.52f,.55f,doorW+1.0f,.12f,1.1f,p.trim,6);
  for(int i=-1;i<=1;i+=2)
   put(i*(doorW*.5f+.42f),doorBase+1.28f,1.05f,.09f,2.56f,.09f,p.trim,6);
 }
 if(p.bay){
  float a=p.baySide*(doorW*.5f+1.55f);
  float bayH=mn(3.1f,o.hi.y-doorBase-.5f);
  if(bayH>1.6f){
   put(a,doorBase+bayH*.5f,.34f,2.3f,bayH,.72f,p.facade,3);
   put(a,doorBase+bayH+.09f,.36f,2.5f,.16f,.86f,p.roof,6);
   put(a,doorBase+bayH*.55f,.72f,1.9f,bayH*.62f,.05f,0x9fc4cc,5);
   for(int i=-1;i<=1;i++)
    put(a+i*.63f,doorBase+bayH*.55f,.75f,.07f,bayH*.62f,.04f,p.trim,6);
   put(a,doorBase+bayH*.88f,.75f,1.9f,.07f,.04f,p.trim,6);
   put(a,doorBase+.18f,.74f,2.34f,.3f,.06f,p.trim,0);
  }
 }
 if(p.railing){
  float span=mn(faceX?o.hi.z-o.lo.z:o.hi.x-o.lo.x,11.f);
  float d=1.7f;
  for(float a=-span*.5f;a<=span*.5f;a+=.92f){
   if(ab(a)<.75f)continue;                     // gate gap at the door lane
   put(a,doorBase+.48f,d,.045f,.96f,.045f,0x23282a,4);
  }
  for(int i=-1;i<=1;i+=2){
   float seg=span*.5f-.75f;
   if(seg>.3f)put(i*(.75f+seg*.5f),doorBase+.94f,d,seg,.05f,.05f,0x23282a,4);
  }
  put(-.78f,doorBase+.55f,d,.09f,1.1f,.09f,0x23282a,4);
  put(.78f,doorBase+.55f,d,.09f,1.1f,.09f,0x23282a,4);
 }
 if(p.chimneyPots>0){
  // Stack on the roof near a seeded corner of the owner bounds.
  float cx=(rand01(p.seed,40)<.5f?o.lo.x+1.1f:o.hi.x-1.1f);
  float cz=(rand01(p.seed,41)<.5f?o.lo.z+1.1f:o.hi.z-1.1f);
  float top=o.hi.y;
  sink({cx,top+.55f,cz},{1.05f,1.5f,.72f},shade(p.facade,.92f),3);made++;
  sink({cx,top+1.34f,cz},{1.18f,.14f,.84f},p.trim,0);made++;
  for(int i=0;i<p.chimneyPots;i++){
   float off=(i-(p.chimneyPots-1)*.5f)*.27f;
   sink({cx+off,top+1.62f,cz},{.21f,.44f,.21f},0xb08a68,3);made++;
  }
 }
 if(p.dish){
  float a=-p.baySide*(doorW*.5f+1.3f),y=doorBase+3.4f;
  if(y<o.hi.y-.6f){
   put(a,y,.3f,.72f,.72f,.06f,0xd8d8d4,7);
   put(a,y,.52f,.05f,.05f,.42f,0x8a8d90,4);
  }
 }
 (void)owner;
 return made;
}
// Per-window lintel/sill dressing; lintel kind is part of house identity.
template<class Sink>
static int dressWindow(const HouseParams&p,const Box&win,V ownerCentre,Sink sink){
 int made=0;
 bool faceX=win.s.x<win.s.z;
 V facing=faceX?V{win.p.x>=ownerCentre.x?1.f:-1.f,0,0}
               :V{0,0,win.p.z>=ownerCentre.z?1.f:-1.f};
 V u={-facing.z,0,facing.x};
 float w=mx(win.s.x,win.s.z),off=(faceX?win.s.x:win.s.z)*.5f;
 auto put=[&](float a,float y,float d,float ww,float h,float depth,U rgb,U mat){
  V pos=V{win.p.x,0,win.p.z}+u*a+facing*(off+d)+V{0,y,0};
  V s=ab(u.x)>.5f?V{ww,h,depth}:V{depth,h,ww};
  sink(pos,s,rgb,mat);made++;
 };
 float top=win.p.y+win.s.y*.5f,bot=win.p.y-win.s.y*.5f;
 switch(p.lintel){
  case 0:put(0,top+.09f,.05f,w+.34f,.18f,.16f,p.trim,0);break;      // stone
  case 1:{                                                          // brick arch
   int n=int(clamp(w/.22f,4,14));
   for(int i=0;i<n;i++){
    float a=-w*.5f+(i+.5f)*w/n;
    float lift=.1f*(1.f-(2*a/w)*(2*a/w));
    put(a,top+.07f+lift,.04f,w/n-.015f,.2f,.13f,i==n/2?p.trim:shade(p.facade,.85f),3);
   }
   break;}
  case 2:put(0,top+.13f,.1f,w+.44f,.1f,.3f,p.trim,0);               // stucco hood
         put(0,top+.04f,.04f,w+.3f,.1f,.14f,p.trim,0);break;
  default:put(0,top+.08f,.06f,w+.3f,.15f,.2f,0x5c4230,6);break;     // timber
 }
 put(0,bot-.05f,.06f,w+.26f,.1f,.2f,p.trim,0);                      // sill
 if(win.p.y<4.2f&&rand01(p.seed^U(int(win.p.x*10)+int(win.p.z*10)),3)<.4f){
  put(0,bot-.22f,.16f,w*.8f,.24f,.3f,0x4a3a28,6);                  // window box
  int n=int(clamp(w/.3f,2,7));
  for(int i=0;i<n;i++)
   put(-w*.34f+i*(w*.68f/mx(1,n-1)),bot-.02f,.16f,.2f,.18f,.22f,
       i%2?0xc45a6e:0x4a6e3a,7);
 }
 return made;
}

// ---------- landmarks: bespoke dense interiors ----------
// Anchors copied from shops.inc entrances / menu.inc places. Generation is
// a radius dressing around the anchor, anchored to the nearest owner row
// in emit mode; each kind has its own recipe, never the generic room one.
enum LandmarkKind {LandmarkBakery,LandmarkSupermarket,LandmarkPub,
 LandmarkStation,LandmarkMarket,LandmarkCount};
struct Landmark {const char*name;float x,z,fx,fz,radius;LandmarkKind kind;};
static const Landmark landmarks[]={
 {"Greggs Waterloo",165.f,289.4f,0.f,1.f,9.f,LandmarkBakery},
 {"Tesco Express Borough High Street",612.f,326.4f,0.f,1.f,13.f,LandmarkSupermarket},
 {"Borough market frontage",435.f,556.23f,0.f,1.f,12.f,LandmarkMarket},
};
template<class Sink>
static int dressLandmark(const Landmark&lm,float groundY,Sink sink){
 int made=0;
 V facing={lm.fx,0,lm.fz},u={-facing.z,0,facing.x};
 U seed=seedOf(lm.x,lm.z,0x1a2b3c);
 auto put=[&](float a,float y,float d,float w,float h,float depth,U rgb,U mat){
  V pos=V{lm.x,groundY,lm.z}+u*a+facing*d+V{0,y,0};
  V s=ab(u.x)>.5f?V{w,h,depth}:V{depth,h,w};
  sink(pos,s,rgb,mat);made++;
 };
 if(lm.kind==LandmarkBakery){
  // Counter with glass display, pastry shelves, menu boards, queue rails.
  put(0,.52f,-2.2f,5.2f,1.04f,.85f,0xe8e2d4,6);
  put(0,1.28f,-2.2f,5.2f,.5f,.7f,0xa8c8d0,5);
  for(int i=0;i<12;i++)
   put(-2.3f+i*.42f,1.12f,-2.2f,.34f,.12f,.5f,i%3?0xd8a85c:0xb86a42,7);
  for(int shelf=0;shelf<3;shelf++){
   put(0,1.7f+shelf*.5f,-3.4f,5.6f,.05f,.4f,0x9a7a52,6);
   for(int i=0;i<14;i++)
    put(-2.6f+i*.4f,1.86f+shelf*.5f,-3.4f,.32f,.24f,.3f,
        i%2?0xe0b45a:0xc48a52,7);
  }
  for(int i=-1;i<=1;i++)
   put(i*1.9f,3.05f,-3.55f,1.7f,.85f,.05f,0x1d2b2a,7);
  for(int i=0;i<4;i++){ // queue posts + belt
   put(-1.8f+i*1.2f,.45f,.6f,.06f,.9f,.06f,0x9aa2a6,4);
   if(i<3)put(-1.2f+i*1.2f,.82f,.6f,1.2f,.09f,.03f,0x24344d,7);
  }
  for(int i=0;i<3;i++){ // cafe tables inside
   float a=-2.6f+i*2.6f;
   put(a,.72f,1.9f,.8f,.04f,.8f,0xe8e2d4,6);
   put(a,.36f,1.9f,.07f,.7f,.07f,0x2e3436,4);
   put(a+.65f,.45f,1.9f,.42f,.04f,.42f,0x6b4e34,6);
   put(a-.65f,.45f,1.9f,.42f,.04f,.42f,0x6b4e34,6);
  }
 }else if(lm.kind==LandmarkSupermarket){
  // Long aisles, chiller cabinets, self-checkouts, basket stack.
  for(int aisle=0;aisle<5;aisle++){
   float a=-5.2f+aisle*2.6f;
   put(a,.85f,-4.5f,.9f,1.7f,7.5f,0xd8d2c4,4);
   for(int shelf=0;shelf<4;shelf++)
    for(int i=0;i<16;i++){
     if(rand01(seed,U(aisle*90+shelf*17+i))>.85f)continue;
     static const U goods[6]={0xb84a3c,0x3a5a8a,0xe0b45a,0x4a7a4a,0xe8ddc8,0x2e6e8a};
     put(a-.48f,.3f+shelf*.42f,-7.9f+i*.46f,.05f,.32f,.38f,
         goods[hashU(seed^U(aisle*131+shelf*17+i))%6],7);
    }
   put(a,1.95f,-4.5f,1.1f,.4f,.06f,0x2e5a8a,7); // aisle sign
  }
  put(6.4f,1.05f,-4.5f,.8f,2.1f,8.f,0xb8c8ce,4);  // chillers
  for(int i=0;i<6;i++)put(5.95f,1.05f,-7.6f+i*1.25f,.04f,1.8f,1.05f,0x9fc4cc,5);
  for(int i=0;i<4;i++){                            // self-checkouts
   float a=-3.6f+i*1.5f;
   put(a,.55f,1.6f,.75f,1.1f,.6f,0xd8d8d4,7);
   put(a,1.32f,1.45f,.55f,.42f,.04f,0x2c4a66,5);
   put(a,1.02f,1.95f,.6f,.04f,.35f,0x9aa2a6,4);
  }
  for(int i=0;i<5;i++)put(4.6f,.25f+i*.22f,1.8f,.55f,.2f,.4f,0x2e5a8a,7);
 }else if(lm.kind==LandmarkMarket){
  // Stall rows: striped canopies, trestle tables, produce crates.
  for(int row=0;row<2;row++)for(int i=0;i<4;i++){
   float a=-6.f+i*4.f,d=-2.5f-row*4.2f;
   put(a,.45f,d,3.2f,.08f,1.5f,0x9a7a52,6);
   for(int j=-1;j<=1;j+=2)for(int k=-1;k<=1;k+=2)
    put(a+j*1.45f,.22f,d+k*.62f,.07f,.45f,.07f,0x6b4e34,6);
   for(int j=-1;j<=1;j+=2)put(a+j*1.55f,1.25f,d-.7f,.06f,2.5f,.06f,0x4a4d52,4);
   for(int stripe=0;stripe<6;stripe++)
    put(a-1.5f+stripe*.6f,2.52f,d-.1f,.6f,.05f,2.1f,
        stripe%2?0xf2ead8:0xb84a3c,7);
   for(int c=0;c<8;c++){
    static const U produce[5]={0xc43a2e,0xe08a2c,0x6ea84a,0xe8d45c,0x7a4a8a};
    put(a-1.35f+(c%4)*.9f,.68f,d+(c<4?-.35f:.35f),.78f,.3f,.58f,
        produce[hashU(seed^U(row*40+i*9+c))%5],7);
   }
  }
 }else if(lm.kind==LandmarkPub){
  put(0,.57f,-3.f,6.4f,1.14f,.8f,0x4e3626,6);          // bar
  put(0,1.18f,-3.f,6.6f,.07f,.95f,0x6b4e34,6);
  for(int i=0;i<6;i++)put(-2.6f+i*1.05f,1.42f,-3.1f,.14f,.42f,.14f,0xc5a665,4);
  for(int shelf=0;shelf<2;shelf++){
   put(0,1.9f+shelf*.55f,-3.85f,6.2f,.05f,.3f,0x4e3626,6);
   for(int i=0;i<18;i++)
    put(-2.9f+i*.34f,2.08f+shelf*.55f,-3.85f,.11f,.32f,.11f,
        i%3?0x3a5c3a:0x8a5a2c,5);
  }
  for(int i=0;i<4;i++){                                  // tables + stools
   float a=-4.2f+i*2.8f;
   put(a,.74f,.4f,1.15f,.05f,.8f,0x5c4230,6);
   for(int j=-1;j<=1;j+=2){
    put(a+j*.85f,.37f,.4f,.42f,.74f,.42f,0x6e2e2e,7);
    put(a,.37f,.4f+j*.62f,.42f,.74f,.42f,0x6e2e2e,7);
   }
  }
  put(3.8f,.62f,-1.6f,.85f,1.24f,.55f,0x1c1a18,0);      // fireplace
  put(3.8f,.3f,-1.45f,.55f,.4f,.3f,0xd86a2c,7);
 }else{ // station concourse: gates, departure boards, benches, kiosks
  for(int i=0;i<6;i++){
   float a=-4.5f+i*1.8f;
   put(a,.52f,-1.5f,.32f,1.04f,1.7f,0x9aa2a6,4);
   put(a+.45f,1.1f,-1.5f,.5f,.05f,.6f,0x2c4a66,5);
  }
  for(int i=-1;i<=1;i++){
   put(i*3.4f,3.3f,-3.6f,3.f,1.1f,.08f,0x141a22,7);
   for(int line=0;line<4;line++)
    put(i*3.4f,3.62f-line*.22f,-3.54f,2.7f,.09f,.02f,0xf2d492,7);
  }
  for(int i=0;i<3;i++){
   float a=-3.6f+i*3.6f;
   for(int slat=0;slat<3;slat++)
    put(a,.46f,1.42f+slat*.18f,2.4f,.05f,.14f,0x7a5a3c,6);
   put(a,.72f,1.88f,2.4f,.5f,.05f,0x7a5a3c,6);
   for(int j=-1;j<=1;j+=2)put(a+j*1.05f,.23f,1.6f,.07f,.46f,.5f,0x2e3436,4);
  }
  for(int i=0;i<3;i++){ // ticket machines + hanging signs + bins
   float a=5.6f,d=-2.6f+i*1.7f;
   put(a,.85f,d,.75f,1.7f,.55f,0x44586a,4);
   put(a-.39f,1.25f,d,.03f,.62f,.45f,0x2c4a66,5);
   put(a-.39f,.72f,d,.03f,.3f,.4f,0xd8d8d4,7);
  }
  for(int i=-1;i<=1;i++){
   put(i*4.2f,2.9f,.4f,2.2f,.55f,.06f,0x1d3a5c,7);
   put(i*4.2f,2.9f,.44f,1.9f,.34f,.02f,0xf4f0e6,7);
   put(i*4.2f-2.1f,.34f,1.7f,.46f,.68f,.46f,0x2e4a38,7);
  }
  put(-6.2f,.75f,1.2f,1.9f,1.5f,1.1f,0x6e3a2e,6);   // coffee kiosk
  put(-6.2f,1.72f,1.2f,2.15f,.42f,1.3f,0xf2ead8,7);
  for(int i=0;i<5;i++)put(-6.85f+i*.33f,1.02f,.62f,.24f,.3f,.05f,0xe0b45a,7);
 }
 return made;
}

#ifdef LONDON_PLUS
// ---------- engine wrapper ----------
#include "shops.inc"   // ClutterHouses::shops (own copy; Menu has its own)
static bool generated,appendedMode;
static int emittedParts,dressedRooms,dressedHouses;
static int landmarkAnchor[sizeof(landmarks)/sizeof(Landmark)];

static void generateOver(int count){
 scanOwners(boxes,count);
 // House sites from classified owners with a usable front door.
 static HouseSite houses[OWNER_MAX];
 int nHouses=0;int styleHist[StyleCount]={};
 for(int id=1;id<OWNER_MAX;id++){
  OwnerStats&o=ownerStats[id];
  if(!o.rows)continue;
  Style style=styleOf(id);styleHist[style]++;
  if(!isHouseStyle(style)||o.doorRow<0)continue;
  const Box&door=boxes[o.doorRow];
  if(door.flags>>16)continue;                  // sheared facade: skip
  float height=o.hi.y-mx(0.f,o.lo.y);
  if(height<4.2f||height>17.f)continue;
  V centre=(o.lo+o.hi)*.5f;
  bool faceX=door.s.x<door.s.z;
  V facing=faceX?V{door.p.x>=centre.x?1.f:-1.f,0,0}
                :V{0,0,door.p.z>=centre.z?1.f:-1.f};
  float faceOff=(faceX?door.s.x:door.s.z)*.5f;
  V origin=V{door.p.x,0,door.p.z}+facing*faceOff;
  float width=faceX?o.hi.z-o.lo.z:o.hi.x-o.lo.x;
  houses[nHouses++]={id,o.doorRow,origin.x,origin.z,facing.x,facing.z,
                     width,height,style};
 }
 static ShopSite shopSites[sizeof(shops)/sizeof(Shop)];
 int nShops=int(sizeof(shops)/sizeof(Shop));
 for(int i=0;i<nShops;i++)
  shopSites[i]={shops[i].title,shops[i].area,shops[i].x,shops[i].z,
                shops[i].fx,shops[i].fz};
 Probe probe;probe.build(boxes,count);
 for(unsigned i=0;i<sizeof(landmarks)/sizeof(Landmark);i++)
  landmarkAnchor[i]=probe.nearestOwnerRow(landmarks[i].x,landmarks[i].z,14.f);
 generateClutter(probe,shopSites,nShops,houses,nHouses);
 probe.release();
 generated=true;
 logline("CLUTTER items=%d parts=%d dropped=%d/%d houses=%d shops=%d "
         "reject ground=%d blocked=%d lane=%d spacing=%d roomCandidates=%d",
         nItems,nParts,itemsDropped,partsDropped,nHouses,nShops,
         rejectGround,rejectBlocked,rejectLane,rejectSpacing,roomCandidates);
 for(int k=0;k<KindCount;k++)if(kindCounts[k])
  logline("CLUTTER kind %s=%d",kindNames[k],kindCounts[k]);
 for(int s=0;s<StyleCount;s++)if(styleHist[s])
  logline("HOUSES style %s=%d",styles[s].name,styleHist[s]);
}
// Load-time generation for emit mode (called from london.cpp main beside
// Details::setup); draw() also calls it lazily if this hook is absent.
void prepare(){if(!generated)generateOver(nbox);}
// city.inc hook (see header): reserve capacity, then generate into the tail.
int extra(){return MAX_PARTS;}
void append(){
 int first=nbox-MAX_PARTS;
 if(first<sourceCount)fail("clutter reservation");
 generateOver(first);
 for(int i=0;i<nParts;i++){
  const Part&p=parts[i];
  boxes[first+i]={p.p,p.s,p.rgb,0,p.flags};
 }
 nbox=first+nParts;
 appendedMode=true;
 logline("CLUTTER appended rows=%d nbox=%d",nParts,nbox);
}
static float fadeRange(float base,U seed){
 return base*(.82f+.36f*rand01(seed,99));
}
void draw(){
 if(!generated)generateOver(nbox);
 emittedParts=0;dressedRooms=0;dressedHouses=0;
 int budget=14000;
 auto sink=[&](V p,V s,U rgb,U mat){
  if(budget--<=0)return;
  emit({p,s*.5f,rgb,mat,0,0});emittedParts++;
 };
 if(!appendedMode){
  for(int i=0;i<nItems;i++){
   const Item&it=items[i];
   V to=it.p-camera.eye;float sq=dot(to,to);
   float range=fadeRange(clamp(52.f+it.radius*36.f,58.f,128.f),it.seed);
   if(sq>range*range)continue;
   if(it.anchor>=0&&removed[it.anchor])continue;
   for(int j=it.first;j<it.first+it.n;j++){
    const Part&p=parts[j];
    sink(p.p,p.s,p.rgb,p.flags);
   }
  }
 }
 // Landmark interiors (dense, bespoke) when near.
 for(unsigned i=0;i<sizeof(landmarks)/sizeof(Landmark);i++){
  const Landmark&lm=landmarks[i];
  float dx=lm.x-camera.eye.x,dz=lm.z-camera.eye.z;
  float range=lm.radius+52.f;
  if(dx*dx+dz*dz>range*range)continue;
  if(landmarkAnchor[i]>=0&&removed[landmarkAnchor[i]])continue;
  float gy=floorY({lm.x,3.f,lm.z},6.f);
  if(gy<-100.f)gy=0;
  dressLandmark(lm,gy,sink);
 }
 // Exterior identity + interiors, anchored to surviving source rows.
 query(camera.eye,{80,42,80},[&](int row){
  const Box&b=boxes[row];U owner=b.group/100;
  if(!owner||owner>=OWNER_MAX||(b.flags>>16))return;
  V to=b.p-camera.eye;float sq=dot(to,to);
  Style style=styleOf(int(owner));
  const OwnerStats&o=ownerStats[owner];
  if(row==o.doorRow&&isHouseStyle(style)){
   if(sq>fadeRange(82.f,o.seed)*fadeRange(82.f,o.seed))return;
   dressExterior(int(owner),o,houseParams(int(owner),style),b,sink);
   dressedHouses++;
  }else if((b.flags&255)==5&&!(b.flags&512)&&styles[style].residential){
   float w=mx(b.s.x,b.s.z);
   if(w<.5f||w>3.2f||b.s.y<.7f||b.s.y>2.8f||b.p.y>16.f)return;
   if(sq>58.f*58.f)return;
   dressWindow(houseParams(int(owner),style),b,(o.lo+o.hi)*.5f,sink);
  }else if(b.flags&512){
   if(b.s.y<2.1f||b.s.y>4.6f||b.s.x*b.s.z<8.f||b.s.x*b.s.z>90.f)return;
   if(sq>44.f*44.f||dressedRooms>=30)return;
   U seed=hashU(U(row)*2654435761u^U(owner)*97u);
   if(rand01(seed,5)>.55f)return;   // not every room volume is a room
   RoomKind room=roomKindOf(style,int(b.group%100),b.s.x*b.s.z,seed);
   dressInterior(style,room,b.p,b.s,seed,sink);
   dressedRooms++;
  }
 });
}
#endif // LONDON_PLUS
} // namespace ClutterHouses
