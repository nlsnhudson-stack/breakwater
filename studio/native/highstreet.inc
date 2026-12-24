// Bell Street and Winterbourne Road. Every part, including signs, fittings and
// the contents of the shops, is an ordinary cuttable row. No mesh overlays.
// Coordinates inside a frontage are metres to the right, up and into the room.
namespace HighStreet {
constexpr U chalk=0xefe9d8, cream=0xfff0ce, iron=0x25333b, brass=0xd5a456,
 steel=0x89969d, oak=0xb78252, walnut=0x613626, ox=0x902e34, ink=0x18232a,
 teal=0x20534e, navy=0x153457, red=0xd52833, stone=0xcdbea5, glass=0x92bcce,
 ember=0xffdb99, porcelain=0xe7e7df, slate=0x454d55, soil=0x49372b,
 // Finishes for surface_skin.inc, added to a paint colour as the last step.
 woven=0x10000000, pile=0x20000000, glazed=0x30000000, plastered=0x40000000,
 satin=0x50000000, leather=0x60000000, enamel=0x70000000;
constexpr U brick=3,metal=4,pane=5,wood=6,lit=7,leaf=8,lamp=32775,post=256,street=1024;
constexpr float depth=10.5f, storey=3.1f, shopRise=3.75f;
static Box* out;static V siteOrigin;
static int length, fixture, firstRow, built;
static int havenBase,havenRows;
static U* havenTapers;static int* havenKeys;
static U* tapers;
#ifdef LONDON_BOROUGHS
static U* londonTapers;static int* londonKeys;
#endif
U taper(int row){
 if(mapMode)return World::taper(row);
#ifdef LONDON_BOROUGHS
 if(row>=londonBase&&row-londonBase<londonRows)return londonTapers[row-londonBase];
#endif
 if(row>=havenBase&&row-havenBase<havenRows)return havenTapers[row-havenBase];return tapers&&row>=firstRow&&row-firstRow<built?tapers[row-firstRow]:0u;}
// Keep each freestanding item on its real storey for load transfer and
// ordinary recuts. This additional key lets a severed leg release only its
// own chair. Nested chairs use their own key, separate from the table.
static int* furnitureKeys;
static int furnitureKey(int row){
 if(mapMode)return World::item(row);
#ifdef LONDON_BOROUGHS
 if(row>=londonBase&&row-londonBase<londonRows)return londonKeys[row-londonBase];
#endif
 if(row>=havenBase&&row-havenBase<havenRows)return havenKeys[row-havenBase];
 return furnitureKeys&&row>=firstRow&&row-firstRow<built?furnitureKeys[row-firstRow]:0;
}
struct FurnitureTag {
 int start;
 explicit FurnitureTag(U group):start(out&&((group>=6300000&&group<6310000)||(group>=7000000&&group<9500000))?length:-1){}
 ~FurnitureTag(){
  if(start<0)return;
  for(int i=start;i<length;i++)if(!furnitureKeys[i])furnitureKeys[i]=firstRow+start;
 }
};
static U hash(U k){k^=k>>16;k*=0x7feb352d;k^=k>>15;k*=0x846ca68b;return k^(k>>16);}
static U tint(U c,int n){
 return U(clamp(float(c>>16)+n,0,255))<<16 |
        U(clamp(float((c>>8)&255)+n,0,255))<<8 | U(clamp(float(c&255)+n,0,255));
}
static U accent(int i){
 constexpr U palette[]={0xa54236,0x387269,0x30517b,0xdc883b,0xd4ac50,0x583555,0x789390,0x7e963f,0xc8b493,0xaf6c5e};
 return palette[hash(i)%10];
}
struct F {
 V o; int dx,dz; U group,kind;
 V at(float x,float y,float z)const{return o+V{dx*x+dz*z,y,dz*x-dx*z};}
 F sub(float x,float y,float z,int turn=0)const{
  int a=dx,b=dz;
  for(int i=0;i<(turn&3);++i){int v=a;a=-b;b=v;}
  return {at(x,y,z),a,b,group,kind};
 }
 F item()const{F a=*this;a.group=U(++fixture*100);a.kind=street;return a;}
 F owner(int id,int level=0)const{F a=*this;a.group=U(id*100+level);return a;}
 void b(float x,float y,float z,float w,float h,float d,U rgb,U mat=0)const{
  #ifdef LONDON_BOROUGHS
  if(out&&out==boxes+londonBase&&londonBase&&length>=londonCapacity)fail("London extension capacity");
  #endif
  if(out)out[length]={at(x,y+.5f*h,z),dx?V{w,h,d}:V{d,h,w},rgb,group,kind|mat};
  ++length;
 }
 // Each raised enamel letter uses maximal continuous strokes where possible.
 void text(const char* word,float x,float y,float z,float height,U color,float aspect=.82f,U mat=lit)const{
  static constexpr const char* letters[]={
   "EHHVHHH","UHHUHHU","FGGGGGF","UHHHHHU","VGGUGGV","VGGUGGG","FGGNHHE","HHHVHHH","E44444E","71111HE",
   "HIKOKIH","GGGGGGV","HRLLHHH","HPNLJHH","EHHHHHE","UHHUGGG","EHHHLID","UHHUKIH","FGGE11U","V444444",
   "HHHHHHE","HHHHHA4","HHHLLLA","HHA4AHH","HHA4444","V1248GV",
   "EHHHHHE","4C4444E","EH1248V","U11611U","26AIV22","VGGU11U","EGGUHHE","V124888","EHHEHHE","EHHF11E"};
  int count=0;while(word[count])++count;
  float sy=height/7,sx=sy*aspect;
  for(int j=0;j<count;j++){
   char c=word[j];int k=c>='A'&&c<='Z'?c-'A':c>='0'&&c<='9'?26+c-'0':-1;
   if(k<0)continue;
   const char* g=letters[k];
   int rows[7];
   for(int r=0;r<7;r++)rows[r]=g[r]>'9'?g[r]-'A'+10:g[r]-'0';
   for(int r=0;r<7;r++)for(int i=0;i<5;i++){
    int bit=16>>i;if(!(rows[r]&bit))continue;
    int m=bit,w=1,h=1;
    while(i+w<5&&(rows[r]&(bit>>w))){m|=bit>>w;++w;}
    while(h+r<7&&(rows[r+h]&m)==m)++h;
    for(int a=0;a<h;a++)rows[r+a]&=~m;
    b(x+((j-count*.5f)*6+i+.5f+w*.5f)*sx,y+(7-r-h)*sy,z,sx*w,sy*h,.032f,color,mat);
   }
  }
 }
};
static void pot(F f,float diameter,U color,int seed){
 float s=diameter;
 f.b(0,0,0,s*.86f,s*.76f,s*.86f,color);
 f.b(0,s*.72f,0,s,s*.16f,s,tint(color,18));
 f.b(0,s*.88f,0,s*.88f,s*.04f,s*.88f,soil);
 for(int i=0;i<7;i++){
  float a=i*2.4f;
  float x=sinf(a)*s*.34f,z=cosf(a)*s*.34f,h=s*(.44f+.13f*(hash(seed+i)%6));
  f.b(x,s*.91f,z,s*.32f,h,s*.28f,tint(0x46613b,(i%4)*11),leaf);
  if((seed&1)&&i%2)f.b(x,s*.91f+h,z,s*.27f,s*.21f,s*.25f,seed%3?0xc74b4e:0xffdc8e,6);
 }
}
static void mount(F f,float h,U c,bool pendant=false){
 float drop=pendant?.45f:.038f;
 f.b(0,h-drop,0,.08f,drop,.08f,iron,metal);
 if(pendant){
  f.b(0,h-drop-.13f,0,.31f,.13f,.31f,c,metal);
  f.b(0,h-drop-.2f,0,.46f,.07f,.46f,c,metal);
  f.b(0,h-drop-.24f,0,.39f,.04f,.39f,ember,lamp);
 }else{
  f.b(0,h-.092f,0,1.41f,.062f,.32f,steel,metal);
  f.b(0,h-.126f,0,1.32f,.035f,.265f,c,lamp);
 }
}
static void seat(F f,U c,bool back=true,float height=.46f){
 FurnitureTag item(f.group);
 for(int i=-1;i<=1;i+=2)for(int j=-1;j<=1;j+=2)
  f.b(i*.185f,0,j*.182f,.045f,height-.04f,.047f,ink,metal);
 f.b(0,height-.05f,0,.47f,.074f,.46f,c|leather,wood);
 if(back){
  for(int i=-1;i<=1;i+=2)f.b(i*.186f,height,-.202f,.043f,.43f,.044f,ink,metal);
  f.b(0,height+.205f,-.203f,.47f,.213f,.061f,c|leather,wood);
 }
}
static void mug(F f,U c){
 f.b(0,0,0,.095f,.105f,.095f,c|enamel);
 f.b(0,.105f,0,.077f,.004f,.077f,walnut);
 for(int i=0;i<2;i++)f.b(.067f,.015f+.064f*i,0,.048f,.012f,.017f,c);
 f.b(.086f,.016f,0,.012f,.069f,.017f,c);
}
static void table(F f,U c,int mode=0){
 FurnitureTag item(f.group);
 f.b(0,0,0,.52f,.048f,.44f,ink,metal);
 f.b(0,.048f,0,.084f,.66f,.084f,iron,metal);
 f.b(0,.70f,0,1.18f,.072f,.77f,c,wood);
 for(int j=0;j<2;j++){
  seat(f.sub(0,0,(j?1:-1)*.61f,j*2),mode?ox:teal);
  f.b(0,.772f,(j?1:-1)*.19f,.233f,.019f,.214f,porcelain|enamel);
  f.b(0,.791f,(j?1:-1)*.19f,.16f,.014f,.14f,mode?0x9f6332:0xd79851,wood);
 }
 mug(f.sub(.37f,.772f,-.14f),mode?0xc59b43:0x5897a0);
 f.b(-.42f,.772f,.04f,.145f,.16f,.078f,navy,wood);
 f.b(-.42f,.929f,.04f,.124f,.043f,.043f,chalk);
}
static void print(F f,float w,float h,int seed){
 U c=accent(seed);
 f.b(0,0,0,w,h,.06f,walnut,wood);
 f.b(0,.046f,-.036f,w-.09f,h-.092f,.025f,chalk);
 f.b(0,.1f,-.055f,w-.2f,h-.2f,.024f,c,wood);
 f.b(w*.18f,h*.58f,-.076f,.18f*h,.18f*h,.02f,cream);
 for(int i=0;i<5;i++)f.b((i-2)*.198f*(w-.2f),.1f,-.075f,.199f*(w-.2f),(.16f+.055f*(hash(i+seed)%5))*h,.015f,tint(teal,i*8),wood);
}
static void books(F f,int n,float size,int seed){
 for(int j=0;j<n;j++){
  float h=size*(2.2f+(hash(j+seed)%6)*.24f);
  f.b((j-(n-1)*.5f)*size,0,0,size*.97f,h,.192f,accent(j+seed),wood);
  if(j%3==0)f.b((j-(n-1)*.5f)*size,h*.6f,-.1f,size*.97f,.022f,.013f,cream,wood);
 }
}
static void bookcase(F f,float w,int seed,int levels=5){
 FurnitureTag item(f.group);
 float h=levels*.39f+.045f;
 f.b(0,0,.156f,w,h,.055f,walnut,wood);
 for(int j=-1;j<=1;j+=2)f.b(j*(w*.5f-.029f),0,0,.058f,h,.34f,oak,wood);
 for(int j=0;j<=levels;j++){
  f.b(0,j*.39f,0,w,.045f,.34f,oak,wood);
  if(j<levels)books(f.sub(0,.045f+j*.39f,-.037f),int((w-.13f)/.083f),.083f,seed*7+j*17);
 }
}
static void monitor(F f,float w,int seed){
 f.b(0,0,0,.37f,.027f,.255f,iron,metal);
 f.b(0,.027f,0,.068f,.22f,.066f,steel,metal);
 f.b(0,.165f,0,w,.596f*w,.056f,ink,metal);
 f.b(0,.193f,-.033f,w-.052f,.596f*w-.055f,.015f,0x23547b,seed%2?21:22);
 f.b(0,0,-.235f,.45f,.027f,.152f,slate,24);
}
static void desk(F f,int seed){
 FurnitureTag item(f.group);
 f.b(0,.705f,0,1.64f,.075f,.76f,oak,wood);
 for(int j=-1;j<=1;j+=2)f.b(j*.717f,0,0,.065f,.707f,.69f,iron,metal);
 monitor(f.sub(.05f,.78f,.14f),.717f,seed);
 seat(f.sub(0,0,-.67f),slate);
 mug(f.sub(-.54f,.78f,-.12f),0xa55138);
 for(int i=0;i<3;i++)f.b(.566f,.78f+.025f*i,.082f,.24f,.025f,.33f,accent(seed+i),wood);
}
static void till(F f,float w,U c){
 FurnitureTag item(f.group);
 f.b(0,0,0,w-.12f,.994f,.735f,c,wood);
 f.b(0,.98f,0,w,.09f,.83f,oak,wood);
 f.b(0,.13f,-.37f,w-.18f,.04f,.043f,brass,metal);
 monitor(f.sub(0,1.07f,-.1f,2),.54f,2);
 f.b(-.39f,1.07f,-.25f,.135f,.109f,.187f,iron,metal);
 f.b(-.39f,1.179f,-.25f,.109f,.01f,.12f,0x85e4db,lit);
}
#include "highstreet_rooms.inc"
#include "highstreet_shops.inc"
#include "highstreet_buildings.inc"
#include "highstreet_paving.inc"
#include "highstreet_audit.inc"

#include "mersey_map.inc"
int countHaven(){
 int bellLength=length;out=nullptr;length=0;generateHaven();havenRows=length;length=bellLength;return havenRows;
}
void addHaven(int start){
 havenBase=start;havenTapers=make<U>(havenRows);havenKeys=make<int>(havenRows);
 auto bellOut=out;auto bellTags=furnitureKeys;auto bellRoofs=tapers;
 int bellFirst=firstRow,bellLength=length,bellFixture=fixture;
 firstRow=start;out=boxes+start;tapers=havenTapers;furnitureKeys=havenKeys;
 length=0;generateHaven();
 if(length!=havenRows||fixture>=160000)fail("Kingshaven layout count");
 logline("HAVEN rows=%d fixtures=%d",length,fixture-95000);
 firstRow=bellFirst;length=bellLength;fixture=bellFixture;out=bellOut;tapers=bellRoofs;furnitureKeys=bellTags;
}

static H openStudio(){
 if(!opt("--studio-live="))return openf("studio.bwpack");
 char path[80];sprintf(path,"studio-view-%u-%u.bwpack",U(option("--studio-live=",0)),U(option("--channel=",0)));
 return openf(path);
}
static int studioCount,cutCount;
static Box cuts[64];
constexpr U excavated=0x40000000u;
int extra(){
 if(mapMode)return length=int(World::head.rows);
 out=nullptr;length=0;generate({});
 if(opt("--studio-pack")){
  H f=openStudio();
  if(!valid(f)||!get(f,&studioCount,4)||studioCount<1||studioCount>500000||GetFileSize(f,nullptr)<U(4+44*studioCount))fail("Studio pack size");
  auto rows=make<Box>(studioCount);
  if(!get(f,rows,36*studioCount))fail("Studio foundations");
  cutCount=0;
  for(int i=0;i<studioCount;i++)if(rows[i].flags&excavated){
   if(cutCount==64)fail("Excavation capacity");
   cuts[cutCount++]=rows[i];
  }
  dealloc(rows);closef(f);length=studioCount;
 }
 return length;
}
void append(int first,V origin){
 siteOrigin=origin;firstRow=first;built=length;
 if(mapMode){World::expand(first);fixture=int(World::head.owners);return;}
 if(tapers)dealloc(tapers);
 tapers=(U*)alloc(built*sizeof(U));
 if(furnitureKeys)dealloc(furnitureKeys);
 furnitureKeys=(int*)alloc(built*sizeof(int));
 memset(furnitureKeys,0,built*sizeof(int));
 
 out=boxes+first;length=0;
 static_assert(sizeof(Box)==36);
 if(studioCount){
  H f=openStudio();int n;
  if(!get(f,&n,4)||n!=built||!get(f,out,36*n)||!get(f,tapers,4*n)||!get(f,furnitureKeys,4*n))fail("Studio read");
  if(GetFileSize(f,nullptr)>U(4+44*n))Doors::load(f,first,n);
  closef(f);length=n;for(int i=0;i<n;i++)out[i].flags&=~excavated;
  fixture=63100; for(int i=0;i<n;i++)if(int(out[i].group/100)>fixture)fixture=int(out[i].group/100);
  for(int i=0;i<n;i++)if(furnitureKeys[i])furnitureKeys[i]+=first;
 }else generate(origin);
 if(opt("--studio-dump")){
  H f=openf("baseline.bwpack",true);
  int* keys=make<int>(length);
  for(int i=0;i<length;i++)keys[i]=furnitureKeys[i]?furnitureKeys[i]-first:0;
  if(!put(f,&length,4)||!put(f,out,36*length)||!put(f,tapers,4*length)||!put(f,keys,4*length))fail("Studio write");
  closef(f);dealloc(keys);
 }
 logline("BELL STREET physical=%d fixtures=%d",length,fixture-63100);
}
}
