// Bell Street's original construction colours are part of its save digest.
// The city loader calls repaint AFTER computing that digest. Only the visible
// paint on an existing source row changes, so its retained and falling pieces
// inherit the same finish. No replacement rows or separate collision surfaces.
//
// Ordered by owner from 63000. The finish number identifies the bond, sheen,
// mortar and weathering family for the renderer. The actual shades are local
// to each building, including the clay of its gauged arches and string courses.
enum Finish {LondonStock=0,RedRubber=1,Glazed=2,Clinker=3,Ironstone=4,Limewash=5};
struct Masonry {
 int finish;
 U wall,relief,stonework,joinery,door,tile;
};
static constexpr Masonry masonry[]={
 // The Fox and the west parade. Dark green pub tiles remain below the
 // oxblood brick. The adjacent bakery has a yellow stock over its blue shop.
 {RedRubber,   0x8f4032,0x622d2c,0xe9ce9d,0xf0e3ca,0x204d42,0x394450},
 {LondonStock, 0xccaa69,0x945235,0xe3d9b8,0x334447,0x314b61,0x545050},
 {Limewash,    0xb0c2ad,0x637665,0xf1e3cd,0x2d544b,0x465b54,0x8d5043},
 {Clinker,     0x584847,0x392f35,0xc7ae87,0xd2d7cc,0x57372b,0x373b44},
 {RedRubber,   0xaa5d44,0x714034,0xe4c99e,0x3e454b,0x213f50,0x474651},
 // Eastern civic corner. Two-tone faience, terracotta dressings and a
 // contrasting turret pick up the library's original copper and enamel.
 {Glazed,      0xddcfab,0x944735,0xb16a49,0x234648,0x42453b,0x466765},
 {Ironstone,   0x806550,0x493931,0xe1c9a1,0xebdfcc,0x365860,0x6b4539},
 {RedRubber,   0xac5139,0x763d36,0xdfcaaa,0x323e46,0x183a49,0x404853},
 {LondonStock, 0xa59468,0x864738,0xd5c8ac,0x383c3b,0x6a2c28,0x3a4246},
 {Limewash,    0xe6deca,0xb9a993,0xf2ead7,0x3a534f,0x345947,0x414a58},
 // South side. Bone white cinema fins, blue-black engineering brick,
 // a sun-faded rose cafe and the pale, salt-streaked fish shop.
 {Glazed,      0xe2d4b4,0x873d36,0xe7d6b2,0x374551,0x283544,0x38444e},
 {Clinker,     0x574848,0x372e34,0xd4c1a3,0xffe8c7,0xf4ddbf,0x3c3941},
 {Limewash,    0xcf9986,0xa4604a,0xf4e6c7,0x6b3532,0x6b3532,0x4b5260},
 {Glazed,      0xc8d1c5,0x426268,0xeae0ca,0x283f4c,0x225469,0x775347},
 {Ironstone,   0x88634b,0x543a33,0xb8a17f,0xdedacc,0x102e35,0x443c3b},
 {LondonStock, 0xb59e66,0x85442e,0xe1cfae,0x35322e,0x1e3748,0x504b4b},
 {RedRubber,   0x88382f,0x593331,0xe0c5a4,0xd5ded3,0x2b3246,0x393f54},
 {LondonStock, 0xad966e,0x775042,0xe2d7bd,0x353e3e,0x1b4551,0x484d54},
 {Clinker,     0x71514b,0x513134,0xe6d8b8,0xebddb9,0xd5bf8c,0x653e37},
 {Limewash,    0xb9bab0,0x717875,0xeee3cc,0x344644,0x8d4936,0x42484c},
 {Ironstone,   0x8b6d4e,0x634433,0xd6c6ab,0x233a43,0x8d392c,0x805241},
 // West side of Winterbourne Road, from the pub to the far garden.
 {LondonStock, 0xcaa562,0x964b32,0xede0c6,0xece7d6,0x234456,0x4b4950},
 {Ironstone,   0x896044,0x4e3d39,0xcfc0a9,0xe1ddcf,0x5b282a,0x875043},
 {Limewash,    0x9eb9af,0x507274,0xe9e3cf,0x264344,0x196059,0x384450},
 {Clinker,     0x584842,0x815045,0xe3cda7,0xf1e6cd,0x823235,0x434852},
 {LondonStock, 0xc7ab74,0x8f5031,0xf2ead8,0x4c3533,0x253948,0x63473a},
 {RedRubber,   0x91432e,0x643731,0xdcc6a0,0xf1e0c5,0x273f3a,0x774335},
 // The paired semis share buff trim. Their later repointing, sash paint and
 // roofs differ. Houses 40-43 get four distinct elevations in one sightline.
 {RedRubber,   0x9c4937,0x71322a,0xe0c7a7,0xeadfcb,0x163f48,0x784536},
 {Ironstone,   0x926d53,0x594037,0xe1c8a7,0xe6d6b8,0x93392a,0x5d4540},
 {Limewash,    0x829ba1,0x455961,0xeee6d7,0x263d49,0xe2a446,0x3b4654},
 {Clinker,     0x684745,0x493538,0xe3c7a5,0xcfcabe,0x235245,0x80483a},
 {Glazed,      0xd1c6aa,0xa45839,0xf0e1c9,0x333d39,0x163f60,0x483e40},
 {RedRubber,   0xb35339,0x6a3931,0xbca68e,0xd3d0c3,0x923e2d,0x3c434b},
 {LondonStock, 0xb89c64,0x904733,0xf0e1be,0x333f39,0x9c412d,0x4d4951},
};
static_assert(sizeof(masonry)/sizeof(masonry[0])==sizeof(lots)/sizeof(lots[0]));
static U blendPaint(U a,U b,int quarters){
 // Interpolate in the same eight-bit paint space used for Box::rgb.
 U u=4-quarters,v=quarters,m=0xff00ff;
 return ((((a&m)*u+(b&m)*v)>>2)&m)|((((a&0xff00)*u+(b&0xff00)*v)>>2)&0xff00);
}
static U finishRow(const Box& b,int row,const Lot& lot,const Masonry& m){
 U rgb=b.rgb;
 if(StudioSurface::has(rgb))return rgb;
 int material=b.flags&255,level=b.group%100;
 F face=frame(siteOrigin,lot);
 V p=b.p-face.o;
 float x=p.x*face.dx+p.z*face.dz,z=p.x*face.dz-p.z*face.dx;
 float w=face.dx?b.s.x:b.s.z,h=b.s.y,d=face.dx?b.s.z:b.s.x;
 float r=lot.w*.5f;
 bool shop=lot.type>=Pub,roof=level==lot.floors;
 float floor=level*storey+(level&&shop?shopRise-storey:0);
 float y=p.y-floor;
 int n=lot.owner-63000+11;
 // A shared exposed wall colour wraps the corner, with a slightly darker
 // return on plain party walls. Retain existing chips, fades and repairs.
 if(material==brick){
  if(roof){
   if(lot.type==Library)return m.relief;
   if(taper(row))return tint(m.wall,-8);                  // Gable cheek
   if(rgb==0x88533b)return blendPaint(m.tile,0xa86649,3); // Fired ridge
   if(rgb==0xb8623d||rgb==0x8e4428)return rgb;            // Chimney pots
   return blendPaint(m.relief,0x783e34,1);
  }
  int originalLevel=int(hash(n+level*11)%13)-6;
  int offset=int((rgb>>16)&255)-int((lot.color>>16)&255)-originalLevel;
  if(ab(h-.084f)<.001f&&w<.23f)return tint(m.wall,offset+originalLevel/2);
  if(h<.151f)return rgb==stone?m.stonework:tint(m.relief,h<.087f?-8:3);
  int value=int(clamp(float(offset),-10,7))+originalLevel/2;
  U body=m.wall;
  bool end=d>8.f&&w<.35f;
  bool publicReturn=(lot.type==Pub&&x>0)||(lot.type==Library&&x<0);
  if(end&&!publicReturn)value-=9;
  if(z>depth-.4f)value-=5;
  // Keep the bottom of the bay, porch plinths and the courses beneath
  // sash windows tied to the main face, even with contrasting accents.
  if(z<-.2f&&h<.8f){
   body=blendPaint(body,m.relief,m.finish==Limewash?3:1);
  }else if(!(b.flags&post)&&y<.54f&&z<.35f){
   body=blendPaint(body,m.relief,1);
  }
  // The two altered inter-war semis show the same underlying red masonry
  // at street level and different worn coats of render above the belt.
  if(lot.type==Semi&&level>0)body=lot.owner==63027?0xe0d2b2:0xbfb796;
  return tint(body,value);
 }
 if(roof){
  if(material==0&&taper(row)){
   int tintVariation=int((rgb>>16)&255)-(n%3?0x44:0x80);
   return tint(m.tile,tintVariation);
  }
  if(material==0&&rgb==stone)return m.stonework;
  return rgb;
 }
 // Limit the remaining work to actual reveals and external dressings.
 // Shop lettering and painted fronts, blinds, glass, brass and graffiti
 // retain their original paint, as do the kitchen, furniture and fittings.
 if(shop&&!level)return rgb;
 bool flank=(lot.type==Pub||lot.type==Library)&&ab(x)>r-.31f;
 bool doorPaint=material==wood&&!level&&!shop&&ab(x-r+1.256f)<1.16f&&z<1.283f;
 if(!flank&&!doorPaint&&z>.306f&&z<depth-.306f)return rgb;
 if(material==0){
  if(rgb==0xb8694c)return m.relief;
  if(rgb==stone||rgb==chalk){
   if(lot.type==Library&&h>2.9f)return m.relief;
   if(ab(h-.166f)<.001f&&(m.finish==LondonStock||m.finish==Glazed))return m.relief;
   if(ab(h-.148f)<.001f&&m.finish==Limewash)return tint(m.stonework,-14);
   return m.stonework;
  }
 }
 if(material==wood){
  if(doorPaint){
   U old=accent(n*43);
   if(rgb==old)return m.door;
   if(rgb==tint(old,26))return tint(m.door,27);
   if(rgb==tint(old,36))return tint(m.door,35);
   if(rgb==tint(old,8))return tint(m.door,7);
  }
  U oldTrim=n%5==1?0x36514b:n%5==3?0x594438:chalk;
  if(rgb==oldTrim||rgb==chalk)return m.joinery;
 }
 return rgb;
}
void repaint(){
 int changed=0,brickwork=0,types[6]={};
 for(int j=0;j<built;j++){
  int row=firstRow+j;Box& b=boxes[row];
  int index=int(b.group/100)-63000;
  if(index<0||index>=int(sizeof(lots)/sizeof(lots[0])))continue;
  const Lot& lot=lots[index];const Masonry& m=masonry[index];
  // Repainting changes the colour only: a finish stays on its surface.
  U skin=(b.flags&255)==brick?0:b.rgb&0x70000000u;b.rgb&=~skin;
  U c=finishRow(b,row,lot,m);
  if((b.flags&255)==brick){++brickwork;++types[m.finish];}
  if(c!=b.rgb){b.rgb=c;++changed;}
  b.rgb|=skin;
 }
 logline("BELL PALETTE colours=%d masonry=%d stock=%d rubbed=%d glazed=%d clinker=%d ironstone=%d wash=%d",
         changed,brickwork,types[0],types[1],types[2],types[3],types[4],types[5]);
}
