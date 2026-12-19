// Dress the existing London counters and shelf bays in place. A short
// front row of individual products sits in the recess of each shelf.
// The backing stock, collision footprint and original owner stay intact.
namespace Retail {
struct View {const char* name;V eye,aim;};
constexpr View views[]={
 {"londis",{-771.8f,2.02f,1225.23f},{-771.72f,1.91f,1223.48f}},
 {"wild-bean",{1083.78f,2.02f,1135.12f},{1083.55f,1.93f,1133.36f}},
 {"greggs",{169.54f,2.12f,285.28f},{171.74f,1.42f,283.87f}},
 {"waterloo",{134.38f,2.02f,286.31f},{133.61f,1.51f,284.11f}},
 {"books",{188.25f,2.03f,280.14f},{186.f,1.46f,278.04f}},
 {"tesco",{610.13f,2.04f,317.29f},{608,1.48f,315.37f}},
 {"chemist",{638.25f,2.03f,316.97f},{636,1.42f,315.14f}},
 {"crown",{662.61f,2.08f,315.69f},{659.86f,1.47f,313.38f}},
 {"asda",{1268.47f,2.09f,549.6f},{1266.15f,1.23f,546.92f}},
 {"borough",{488.21f,2.02f,235.91f},{486.06f,2.09f,232.03f}},
 {"covent",{66.28f,2.04f,-334.39f},{64.08f,2.09f,-338.05f}}
};
static constexpr U paper=0xfff4d8,indigo=0x204478;
static void checkout(F f,int id){
 // Preserve the register at the right and the free bagging area.
 if(id==472){
  // Waterloo ticket wallet, timetable slots and a printed return.
  f.b(-.69f,0,.13f,.92f,.038f,.32f,navy,metal);
  f.b(-.69f,.038f,.262f,.92f,.345f,.055f,navy,metal);
  for(int i=0;i<4;i++){
   float x=-1.02f+i*.22f;
   f.b(x,.038f,.124f,.193f,.311f,.177f,i==0?red:i==1?teal:i==2?indigo:0xf0ae29,lit);
   f.b(x,.245f,.028f,.15f,.057f,.015f,paper,lit);
   f.b(x,.16f,.028f,.095f,.018f,.015f,paper,lit);
  }
  f.b(-.28f,0,-.387f,.305f,.014f,.179f,0xf38929,lit);
  f.b(-.28f,.014f,-.387f,.29f,.005f,.11f,paper,lit);
  for(int i=0;i<5;i++)f.b(-.38f+i*.025f,.019f,-.392f,.013f,.004f,.08f,ink,lit);
 }else if(id==473){
  for(int i=0;i<3;i++)for(int j=0;j<4-i;j++){
   float x=-1.1f+i*.44f,h=j*.063f;
   U jacket=i==0?ox:i==1?navy:teal;
   f.b(x,h,-.22f,.331f,.063f,.449f,jacket,lit);
   f.b(x,h+.009f,-.449f,.31f,.045f,.009f,paper,lit);
   if(j==3-i)f.b(x,h+.063f,-.19f,.195f,.006f,.111f,brass,lit);
  }
 }else if(id==475){
  for(int i=0;i<4;i++){
   float x=-1.04f+i*.233f,h=.36f+.043f*(i%2);
   f.b(x,0,.21f,.197f,h,.168f,0xca9665,lit);
   f.b(x,h,.21f,.199f,.047f,.061f,0xa17351,lit);
   f.b(x,h*.45f,.118f,.162f,.102f,.016f,paper,lit);
   f.b(x,h*.45f+.07f,.105f,.145f,.023f,.01f,teal,lit);
  }
  f.b(-.59f,0,-.314f,.534f,.03f,.326f,teal,lit);
  f.b(-.59f,.03f,-.314f,.51f,.025f,.301f,paper,lit);
  f.b(-.59f,.055f,-.207f,.34f,.008f,.026f,teal,lit);
 }else{
  f.b(-.077f,0,0,.857f,.057f,.63f,iron,metal);
  for(int i=0;i<4;i++)for(int j=0;j<2;j++){
   float x=-.398f+i*.211f,z=j*.26f-.15f;
   f.b(x,.057f,z,.176f,.163f,.205f,i%2?0x873533:0x336ab4,lit);
   f.b(x,.119f,z-.109f,.155f,.038f,.013f,cream,lit);
   f.b(x,.22f,z,.15f,.012f,.041f,brass,lit);
  }
 }
}
// Small packets, bottle shoulders, book spines and pharmacy bands are
// entirely within the 13 cm overhang of the authored shelf.
static void shelf(F f,int id,U seed,float height,U colour){
 constexpr U jacket[]={0x135953,0xb43b34,0x23426d,0xedd7ad,0x523347,0xb56c30,0x4b7950};
 if(id==473){
  for(int j=0;j<8;j++){
   U k=hash(seed+j),c=jacket[k%7];
   float x=(j-3.5f)*.106f,h=height+.009f*(k%7);
   f.b(x,0,-.055f,.098f,h,.11f,c,lit);
   f.b(x,h*.71f,-.116f,.062f,.033f,.012f,c==jacket[3]?iron:paper,lit);
   f.b(x,.03f,-.116f,.086f,.016f,.012f,brass,lit);
  }
  return;
 }
 bool chemist=id==475,bottle=(seed%4==0);
 U c=chemist?jacket[seed%7]:colour;
 int n=id==477?3:4;
 float pitch=.852f/n;
 for(int j=0;j<n;j++){
  float x=(j-.5f*(n-1))*pitch,h=height+.003f*(seed%3);
  f.b(x,0,-.05f,pitch-.016f,h,.10f,chemist?porcelain:c,lit);
  f.b(x,h*.42f,-.107f,pitch-.031f,h*.29f,.014f,chemist?c:paper,lit);
  if(id!=477)f.b(x,h*.50f,-.118f,.093f,.023f,.008f,chemist?paper:ink,lit);
  if(bottle)f.b(x,h,-.05f,.079f,.046f,.083f,chemist?teal:navy,lit);
 }
}
static void stall(F f,U seed){
 // Suspended trade boards set back under the striped valance. The
 // lower edge stays above head height and inside the canopy footprint.
 constexpr const char* name[]={"KENT FRUIT","THE GREENGROCER","COX AND SONS","MILL FARM",
    "WYE ORCHARD","NORFOLK VEG","THE FRUIT BARROW","FENLAND GREENS"};
 constexpr U paint[]={0x16423d,0x732b35,0x203a4d,0x392e31};
 for(int side=-1;side<=1;side+=2)
  f.b(side*1.15f,1.69f,-1.806f,.041f,.15f,.062f,brass,metal);
 f.b(0,1.22f,-1.806f,3.31f,.47f,.11f,walnut,wood);
 f.b(0,1.251f,-1.874f,3.235f,.41f,.026f,paint[(seed>>4)%4],lit);
 f.text(name[seed%8],0,1.323f,-1.903f,.267f,cream);
}
static void fruit(F f,U seed,U c){
 // Slatted lugs and distinct produce stacked in two close rows.
 for(int s=-1;s<=1;s+=2){
  f.b(0,-.035f,s*.412f,.498f,.102f,.024f,oak,wood);
  f.b(s*.32f,-.035f,0,.02f,.102f,.693f,oak,wood);
 }
 for(int i=0;i<3;i++)for(int j=0;j<4;j++){
  U key=hash(seed+i*13+j);
  float x=(i-1)*.20f,z=(j-1.5f)*.188f,h=.111f+.008f*(key%8);
  f.b(x,0,z,.179f,h,.169f,tint(c,int(key%37)-16),lit);
  if(key%3==0)f.b(x+.025f,h,z,.087f,.023f,.04f,0x3c723a,leaf);
 }
}
static void counter(F f,int id){
 // Till, card reader and coffee machine are already part of the forecourt.
 // Use the short counter between the reader and the display cabinet.
 if(id==26){
  for(int j=0;j<3;j++){
   float x=-1.36f+j*.22f;
   f.b(x,0,-.195f,.183f,.271f,.173f,paper,lit);
   f.b(x,.061f,-.288f,.179f,.129f,.014f,0x70402c,lit);
   for(int i=0;i<=j;i++)f.b(x,.271f+.027f*i,-.195f,.202f,.026f,.19f,cream,lit);
  }
  f.b(-1.008f,0,.317f,.53f,.183f,.243f,walnut,wood);
  for(int j=0;j<6;j++)
   f.b(-1.218f+j*.083f,.183f,.317f,.063f,.102f,.203f,j%3?paper:0xb29168,lit);
 }else{
  for(int j=0;j<3;j++){
   float z=.31f-j*.259f;
   f.b(-1.078f,0,z,.674f,.034f,.25f,navy,metal);
   for(int i=0;i<5;i++){
    float x=-1.334f+i*.128f;
    f.b(x,.034f,z,.115f,.156f,.206f,i%2?ox:indigo,lit);
    f.b(x,.19f,z,.066f,.012f,.136f,i%2?cream:brass,lit);
   }
  }
 }
}
static void pub(F f,U seed){
 // Two placemats, crockery and cutlery, a half-finished pint and the
 // familiar wooden condiment caddy in the middle of the booth.
 for(int s=-1;s<=1;s+=2){
  float x=s*.83f,z=s*.22f;
  f.b(x,0,z,.754f,.015f,.53f,0x46574b,lit);
  f.b(x,.015f,z,.395f,.042f,.394f,porcelain,lit);
  f.b(x,.057f,z,.284f,.011f,.284f,cream,lit);
  f.b(x-.268f,.015f,z,.037f,.021f,.315f,steel,metal);
  f.b(x+.268f,.015f,z,.025f,.019f,.303f,steel,metal);
  f.b(x,0,-z*1.54f,.208f,.012f,.209f,ox,lit);
  f.b(x,.012f,-z*1.54f,.138f,.249f,.144f,seed%2?0xb5621d:0x643727,lit);
  f.b(x,.261f,-z*1.54f,.139f,.044f,.145f,paper,lit);
 }
 f.b(0,0,0,.48f,.079f,.322f,walnut,wood);
 for(int i=-1;i<=1;i++){
  float x=i*.143f;
  f.b(x,.079f,0,.119f,.219f,.153f,i<0?red:i?0x713629:porcelain,lit);
  f.b(x,.298f,0,.067f,.057f,.08f,i?cream:steel,metal);
  if(i)f.b(x,.146f,-.082f,.084f,.081f,.011f,cream,lit);
 }
}
static void bakery(F f,U seed){
 // The original tables already carry a mug and a plate. Add a paper
 // sleeve, pastry with diagonal vents and a folded napkin.
 f.b(.112f,0,.367f,.559f,.015f,.275f,paper,lit);
 f.b(.112f,.015f,.367f,.44f,.109f,.18f,0xd6984c,lit);
 for(int i=-2;i<=2;i++)f.b(.112f+i*.082f,.124f,.367f,.03f,.013f,.139f,0x985729,lit);
 f.b(-.803f,0,.336f,.361f,.023f,.254f,cream,lit);
 f.b(-.803f,.023f,.336f,.361f,.011f,.203f,porcelain,lit);
 f.b(.948f,0,-.29f,.267f,.365f,.23f,seed%2?0xfffbec:0xd4af7e,lit);
 f.b(.948f,.365f,-.29f,.265f,.063f,.13f,0xc8965e,lit);
 f.b(.948f,.128f,-.411f,.205f,.146f,.012f,0x085398,lit);
 for(int j=0;j<4;j++)f.b(.908f+(j%2)*.045f,.158f+(j/2)*.045f,-.422f,.037f,.037f,.011f,0xffb522,lit);
}
static bool same(float a,float b){return ab(a-b)<.0006f;}
static void generate(int count){
 int before=length;
 int hits[11]={};
 for(int i=0;i<count;i++){
  const auto& b=boxes[i];U id=b.group/100;
  if((id!=22&&id!=26&&(id<471||id>479))||b.group%100)continue;
  int start=length;V s=b.s;
  F f={b.p+V{0,s.y*.5f,0},1,0,b.group,0};
  U seed=hash(i);
  if(id==22||id==26){
   if(same(s.x,6.15f)&&same(s.z,1.79f))counter(f,id);
  }else if(id==471){
   if(same(s.x,2.36f)&&same(s.z,1.32f))bakery(f,seed);
  }else if(id==476){
   if(same(s.x,3.15f)&&same(s.z,1.7f))pub(f,seed);
   else if(same(s.x,7.86f)&&same(s.z,1.51f)){
    for(int j=-2;j<=2;j++){
     float x=j*1.21f;
     f.b(x,.363f,-.166f,.36f,.258f,.102f,brass,metal);
     f.b(x,.382f,-.228f,.318f,.22f,.022f,j%2?ox:teal,lit);
     f.text(j%2?"IPA":"ALE",x,.429f,-.255f,.112f,cream);
     f.b(x,.151f,-.211f,.081f,.072f,.194f,steel,metal);
    }
   }
  }else if(id>=478){
   // Covent Garden's centre row already carries a second low awning.
   if(same(s.x,6.33f)&&same(s.z,2.12f)&&!(id==479&&same(b.p.z,-318.f)))stall(f,seed);
   else if(same(s.x,.62f)&&same(s.z,.8f)&&b.flags==7)fruit(f,seed,b.rgb);
  }else if(same(s.x,3)&&same(s.z,1.4f)&&same(s.y,.092f))checkout(f,id);
  else if(same(s.x,1.27f)&&same(s.z,.87f)&&b.flags==7){
   for(int side=-1;side<=1;side+=2){
    F bay={b.p+V{side*.635f,-s.y*.5f,0},0,-side,b.group,0};
    shelf(bay,id,seed,s.y,b.rgb);
   }
  }else if(id==477&&same(s.x,.355f)&&same(s.z,.325f)&&b.flags==7){
   for(int j=0;j<4;j++)
    f.b(j%2?.08f:-.08f,0,j/2?.074f:-.074f,.142f,.112f,.128f,tint(b.rgb,int(hash(seed+j)%32)-11),lit);
  }
  if(length>start)hits[id<471?int(id==26):id-469]++;
 }
 logline("LONDON RETAIL rows=%d counters and displays=%d,%d,%d,%d,%d,%d,%d,%d,%d,%d,%d",length-before,
          hits[0],hits[1],hits[2],hits[3],hits[4],hits[5],hits[6],hits[7],hits[8],hits[9],hits[10]);
}
} // namespace Retail
