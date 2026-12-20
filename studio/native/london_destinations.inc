// The London itinerary includes a separate family of rail stations,
// residential towers and commercial buildings in the baked city. Keep
// station pieces on the same ungrouped infrastructure as the platforms.
namespace Destinations {
struct View {const char* name; V eye,aim;};
static View views[9];
static int stations,doors,bays;
constexpr U night=0x182646, paper=0xf5eedc, bright=0xffcf55;
struct Stop {const char* name;float x,z;int turn;};
static const Stop orbital[]={
 {"PERIVALE",-1430,-715,0},{"KILBURN",-720,-715,0},{"CAMDEN",0,-715,0},
 {"HACKNEY",720,-715,0},{"STRATFORD",1430,-715,0},{"BOW",1740,-330,1},
 {"GREENWICH",1740,310,1},{"LEWISHAM",1530,740,2},{"DULWICH",1270,740,2},
 {"BRIXTON",800,740,2},{"CLAPHAM",350,740,2},{"BATTERSEA",-396,740,2},
 {"PUTNEY",-806,740,2},{"RICHMOND",-1430,740,2},{"CHISWICK",-1740,310,3},{"EALING",-1740,-330,3}};
static const Stop central[]={
 {"MARBLE ARCH",-1040,-357},{"BOND STREET",-784,-357},{"OXFORD CIRCUS",-582,-357},
 {"TOTTENHAM COURT ROAD",-190,-357},{"HOLBORN",20,-357},{"CHANCERY LANE",210,-357},
 {"ST PAULS",380,-357},{"BANK",784,-357},{"LIVERPOOL STREET",895,-357},{"BETHNAL GREEN",1132,-357}};
static const Stop metro[]={{"ACTON",-1226.38f,-220,3},{"SOUTH ACTON",-1226.38f,-44,3},
 {"TURNHAM GREEN",-1226.38f,140,3},{"DEPTFORD",1522.38f,244,1},
 {"NEW CROSS",1522.38f,420,1},{"BROCKLEY",1522.38f,604,1}};
static const Stop express[]={{"CLAPHAM JUNCTION",350,900,1},{"CROYDON",350,1700,1},{"REDHILL",350,2800,1},
 {"GATWICK AIRPORT",350,3750,1}};
static F platform(Stop s,float h){return F{{s.x,h,s.z},1,0,0,0}.sub(0,0,0,s.turn);}
static float label(const char* name,float width,float maximum){
 int n=0;while(name[n])n++;
 return mn(maximum,width/(.72f*n+.001f));
}
static void kiosk(F f,U trim){
 f.b(0,0,0,2.93f,.083f,.646f,iron,metal);
 f.b(0,.081f,0,2.84f,1.771f,.36f,trim,metal);
 f.b(0,1.847f,0,2.982f,.096f,.564f,steel,metal);
 for(int s=-1;s<=1;s+=2){
  f.b(s*1.389f,.07f,0,.091f,1.801f,.51f,night,metal);
  f.b(0,1.812f,s*.231f,2.68f,.038f,.082f,ember,lamp);
 }
}
// A schematic centred on this stop with the real neighbours in rail.json.
// The adjacent live time board remains visible above the smaller console.
static void interchange(F f,const char* name,const char* left,const char* right,U trim){
 f.b(0,.993f,-.197f,2.563f,.789f,.033f,paper);
 f.text(name,0,1.495f,-.232f,label(name,2.43f,.18f),night,.82f,metal);
 f.b(0,1.354f,-.229f,2.143f,.059f,.022f,trim,metal);
 for(int i=-1;i<=1;i++){
  F stop=f.sub(i*.879f,1.29f,-.253f);
  stop.b(0,0,0,.163f,.174f,.026f,night,metal);
  stop.b(0,.034f,-.017f,.093f,.107f,.019f,i==0?bright:paper,metal);
 }
 f.text(left,-.646f,1.094f,-.236f,label(left,1.129f,.108f),night,.82f,metal);
 f.text(right,.646f,1.094f,-.236f,label(right,1.129f,.108f),night,.82f,metal);
 for(int j=-1;j<=1;j+=2){
  F a=f.sub(.647f*j,.172f,-.218f);
  a.b(0,0,0,1.192f,.737f,.078f,0x658095,metal);
  a.b(-.157f,.192f,-.055f,.676f,.481f,.071f,night,metal);
  a.b(-.157f,.236f,-.098f,.596f,.403f,.019f,0x396f96,lit);
  for(int i=0;i<3;i++){
   a.b(-.233f,.284f+i*.124f,-.113f,.358f,.083f,.021f,paper,lit);
   a.b(.057f,.284f+i*.124f,-.113f,.158f,.083f,.021f,i==0?bright:teal,lit);
  }
  a.b(.366f,.201f,-.068f,.267f,.315f,.084f,iron,metal);
  a.b(.366f,.32f,-.124f,.192f,.071f,.034f,bright,lit);
  a.b(.366f,.569f,-.046f,.21f,.053f,.023f,ink,metal);
  a.b(-.149f,.065f,-.086f,.692f,.101f,.107f,ink,metal);
  a.b(-.097f,.061f,-.153f,.179f,.046f,.057f,paper);
 }
}
static void vendor(F f,bool news,U seed){
 f.b(0,.275f,-.207f,2.586f,1.206f,.071f,night,metal);
 f.text(news?"PAPERS   AND   BOOKS":"SNACKS   AND   DRINKS",0,1.559f,-.216f,.144f,paper);
 for(int i=0;i<4;i++){
  F a=f.sub(0,.309f+i*.289f,-.248f);
  a.b(0,0,0,2.533f,.033f,.169f,steel,metal);
  for(int k=-4;k<=4;k++){
   F item=a.sub(k*.269f,.034f,.01f);
   U c=accent((i*13+k+seed)%167);
   if(news){
    item.b(0,0,0,.217f,.238f,.071f,paper,wood);
    item.b(0,.179f,-.039f,.203f,.053f,.015f,c,wood);
    item.b(-.042f,.064f,-.041f,.098f,.099f,.017f,accent(k+seed),wood);
    for(int j=0;j<4;j++)item.b(.063f,.066f+.026f*j,-.041f,.064f,.009f,.015f,iron,wood);
   }else{
    item.b(0,0,0,.126f,.186f,.104f,c,metal);
    item.b(0,.058f,-.055f,.128f,.082f,.019f,paper,wood);
    item.b(0,.184f,0,i<2?.066f:.139f,i<2?.051f:.016f,.093f,steel,metal);
    item.b(0,.027f,-.081f,.188f,.032f,.019f,brass,metal);
   }
  }
 }
 f.b(0,.122f,-.203f,1.021f,.106f,.059f,ink,metal);
}
static void display(F f,const char* name,const char* left,const char* right,U c,int id){
 kiosk(f,c);
 interchange(f,name,left,right,c);
 vendor(f.sub(0,0,0,2),id%2==0,id+127);
}
// Unobstructed room for passengers on both sides of these narrow cabinets.
// The Central platforms have a separate opening for the stair between them.
static void stationsPass(){
 for(int i=0;i<19;i++){
  bool airport=i>=16;int j=i-16;
  Stop s=airport?express[j]:orbital[i];
  const char* prev=airport?(j?express[j-1].name:"TERMINUS"):orbital[(i+15)%16].name;
  const char* next=airport?express[j+1].name:orbital[(i+1)%16].name;
  F f=platform(s,10.006f);
  for(int k=-1;k<=1;k+=2){
   F a=f.sub(7.21f*k,0,0,k<0?0:2);
   display(a,s.name,k<0?prev:next,k<0?next:prev,airport?0x22517c:0x1f5465,i+k+2);
   if(i==2&&k<0)views[0]={"camden-loop",a.at(1.56f,1.592f,-2.49f),a.at(.14f,1.19f,0)};
   if(i==17&&k>0)views[1]={"croydon",a.at(-1.229f,1.61f,2.546f),a.at(.08f,1.161f,0)};
  }
  stations++;
 }
 for(int i=0;i<10;i++){
  auto s=central[i];F f=platform(s,-2.75f);
  for(int k=-1;k<=1;k+=2){
   F a=f.sub(11.67f*k,0,0,k<0?0:2);
   const char* left=i?central[i-1].name:"TERMINUS";
   const char* right=i<9?central[i+1].name:"TERMINUS";
   display(a,s.name,k<0?left:right,k<0?right:left,0xb42b31,i+4);
   if(i==2&&k>0)views[2]={"oxford-circus",a.at(1.417f,1.6f,-2.891f),a.at(-.052f,1.143f,0)};
  }
  stations++;
 }
 for(int i=0;i<6;i++){
  auto s=metro[i];F f=platform(s,-2.75f);
  int k=i<3?-1:1;
  const char* left=i%3?metro[i-1].name:"TERMINUS";
  const char* right=i%3<2?metro[i+1].name:"TERMINUS";
  F a=f.sub(7.54f*k,0,0);
  display(a,s.name,k>0?left:right,k>0?right:left,0x22634f,i+9);
  if(i==3)views[3]={"deptford",a.at(-1.852f,1.594f,-2.979f),a.at(-.019f,1.039f,0)};
  stations++;
 }
}



// Two faces, with the dial kept inside the platform canopy. These are
// physical enamel clocks, not timetable surfaces or UI overrides.
static void stationClock(F f){
 f.b(0,2.963f,0,.071f,.551f,.071f,iron,metal);
 f.b(0,3.452f,0,.397f,.062f,.263f,night,metal);
 f.b(0,2.167f,0,.861f,.864f,.213f,night,metal);
 for(int q=0;q<2;q++){
  F face=f.sub(0,2.593f,0,q*2);
  face.b(0,-.385f,-.117f,.769f,.771f,.045f,paper,lit);
  for(int i=0;i<12;i++){
   float a=i*.5235988f;
   face.b(.3f*sinf(a),.298f*cosf(a)-.023f,-.149f,.041f,.051f,.017f,ink,metal);
  }
  face.b(0,-.208f,-.172f,.028f,.228f,.019f,red,metal);
  face.b(.091f,-.018f,-.172f,.198f,.031f,.019f,ink,metal);
  face.b(0,-.034f,-.185f,.056f,.059f,.014f,brass,metal);
 }
}
static void terminalDetails(){
 for(int i=0;i<19;i++){
  F f=platform(i<16?orbital[i]:express[i-16],10.006f);
  for(int s=-1;s<=1;s+=2)stationClock(f.sub(13.778f*s,0,0));
 }
 // Two ends of each Central stair have a hand-built glazed tile surround.
 // The existing route label and the entire 3.2 m stair remain unobstructed.
 for(int j=0;j<10;j++){
  auto s=central[j];
  F centre=platform(s,-2.75f);
  U colour=j%3==0?0x26694d:j%3==1?0x245d83:0x92342b;
  for(int dir=0;dir<2;dir++){
   F f=centre.sub(0,0,0,2*dir);
   for(int side=-1;side<=1;side+=2){
    F wall=f.sub(3.492f*side,0,-1.866f);
    wall.b(0,.101f,0,2.391f,.792f,.092f,0x353e44,metal);
    wall.b(0,1.641f,0,2.391f,.642f,.092f,0x353e44,metal);
    for(int col=-5;col<=5;col++)for(int row=0;row<10;row++){
     if(row>=4&&row<=6)continue;
     bool border=row==0||row==9||ab(col)==5;
     U c=border?colour:((int(ab(col))+row+j)%4==0?0xddd1b2:paper);
     wall.b(.214f*col,.138f+.214f*row-(row<4?.017f*row:0),-.053f,.201f,.202f,.026f,c);
    }
    wall.b(0,2.195f,-.086f,2.394f,.084f,.118f,colour,metal);
   }
  }
 }
}
// Existing flats are furnished, including kitchens, bedrooms, mail slots
// and balconies. Give each landing a distinct block and floor address.
struct Block {int id;const char* name;int facing;};
static const Block estate[]={
 {10134,"DALE HOUSE",-1},
 {10135,"BEACON HOUSE",-1},
 {10736,"LAKE HOUSE",1},
 {10738,"POND HOUSE",1},
 {10749,"CEDAR HOUSE",1},
 {10750,"ELM COURT",1},
 {10751,"HAZEL HOUSE",1},
 {10754,"ASH COURT",-1},
 {10755,"BRIAR COURT",-1},
 {10819,"MARSH COURT",1},
 {10824,"FIELD COURT",-1},
 {11033,"ALDER HOUSE",-1},
 {11036,"BIRCH HOUSE",-1},
 {11562,"WEST COURT",-1},
 {11573,"TYNE HOUSE",-1},
 {12907,"CROWN HOUSE",-1},
 {13191,"ATHOL COURT",-1},
 {13192,"BOW COURT",-1},
};
static void landing(const Block& block,const Box& lintel){
 int l=lintel.group%100;
 F f={lintel.p,block.facing,0,lintel.group,0};
 f=f.sub(0,-.511f,-.164f);
 U c=block.id%4==0?0x226155:block.id%4==1?night:block.id%4==2?0x893526:0x474549;
 // Original flat numbers and bulkhead lights occupy the middle of
 // each lintel. Put the block name above them and the floor at one side.
 f.b(0,.781f,0,1.293f,.192f,.088f,stone);
 f.b(0,.792f,-.043f,1.242f,.171f,.047f,c,metal);
 f.text(block.name,0,.827f,-.084f,label(block.name,1.084f,.102f),paper);
 char number[12];
 if(!l)sprintf(number,"G");else sprintf(number,"%d",l);
 f.b(.506f,.118f,0,.282f,.343f,.088f,c,metal);
 f.text(number,.506f,.207f,-.061f,.152f,bright);
 for(int side=-1;side<=1;side+=2){
  f.b(side*.695f,-2.225f,.007f,.045f,2.225f,.072f,c,metal);
 }
 f.b(0,-2.228f,-.332f,1.171f,.026f,.626f,0x815839,wood);
 for(int j=-6;j<=6;j++)f.b(.085f*j,-2.202f,-.332f,.042f,.009f,.576f,0xb68554,wood);
 if(block.id==10749&&!l&&!views[4].name)views[4]={"cedar-house",f.at(1.09f,-.58f,-1.71f),f.at(.263f,-.218f,0)};
 doors++;
}
static void residential(int count){
 for(int i=0;i<count;i++){
  auto& b=boxes[i];
  if(b.group<1013400||b.group>=1319300||b.flags||ab(b.s.y-1.02f)>.002f||
    ab(b.s.x-1.4f)>.002f||ab(b.s.z-.24f)>.002f)continue;
  for(auto& block:estate)if(b.group/100==U(block.id)){landing(block,b);break;}
 }
}
// Four additional mixed-use buildings list roof restaurants in the lift
// directory. Reuse the City room clearance test with the specific tenancies
// at these addresses, including hotel service and residential studios.
static void towers(int count){
 namespace L=Landmarks;
 struct Tower {int id,last;const char* use;const char* view;};
 const Tower more[]={
  {5005,24,"EPPOOOOOSOOOOOOSOOOOOOSOS","west-india-place"},
  {5020,17,"EPPPPSSSSSSSSSSSSS","mill-quay"},
  {5030,18,"EPPPPOOOSOOOOOOSOOS","aldgate-house"},
  {5031,14,"EPPPPHHHHHHHHHS","houndsditch"}};
 auto index=make<L::Index>(5400);
 auto links=make<int>(count);
 for(int i=0;i<count;i++){
  auto g=boxes[i].group;
  if(g<500500||g>=503125||g%100>24)continue;
  int& p=index[g/100].head[g%100];links[i]=p;p=i+1;
 }
 auto oldIndex=L::indexById;auto oldNext=L::next;
 int oldPlaces=L::places,oldStoreys=L::storeys;
 L::indexById=index;L::next=links;
 for(int t=0;t<4;t++){
  auto& site=more[t];
  for(int l=site.last;l>=0;l--){
   float x0=1e5f,x1=-1e5f,z0=1e5f,z1=-1e5f,y=1e5f;
   for(int row=index[site.id].head[l];row;row=links[row-1]){
    auto b=boxes[row-1];V h=b.s*.5f;
    if(b.s.x*b.s.z<12||b.s.y>.49f||b.s.y<.25f)continue;
    y=mn(y,b.p.y+h.y);
   }
   if(y>1000)continue;
   for(int row=index[site.id].head[l];row;row=links[row-1]){
    auto b=boxes[row-1];V h=b.s*.5f;
    if(ab(b.p.y+h.y-y)>.002f||h.y<.125f||h.x*h.z<2)continue;
    x0=mn(x0,b.p.x-h.x);x1=mx(x1,b.p.x+h.x);
    z0=mn(z0,b.p.z-h.z);z1=mx(z1,b.p.z+h.z);
   }
   float w=(x1-x0)*.5f,d=(z1-z0)*.5f,x=x0+w,z=z0+d;
   if(w<3||d<3)continue;
   L::Room r(site.id,l,y);
   for(int j=0;j<6;j++)for(int i=0;i<4;i++){
    int sx=(i&1)?1:-1,sz=(i&2)?1:-1;
    if(r.n>=(l==site.last?9:5))break;
    float dx[]={.56f,.78f,.376f,.57f,.78f,.321f};
    float dz[]={.72f,.36f,.63f,.306f,.63f,.776f};
    float px=x+sx*w*dx[j],pz=z+sz*d*dz[j];
    int face=j%2?(sx>0?1:3):(sz>0?2:0);
    char use=site.use[l];
    L::Piece item=l==site.last?(r.n==0?L::Serving:r.n%4==0?L::Garden:L::Dining):
     use=='H'?(r.n%2?L::Sofa:L::Suite):use=='S'?(j%2?L::Suite:L::Sofa):
     use=='O'?(i%2?L::Meeting:L::Dealing):r.n%2==0?L::Garden:L::Sofa;
    if(!r.put(item,px,pz,face,.997f)&&l==site.last)r.put(L::Dining,px,pz,face,.94f);
   }
   auto f=L::sample[site.id];
   if(f.group&&!views[t+5].name)views[t+5]={site.view,f.at(.61f,1.61f,-2.361f),f.at(0,1.09f,0)};
   bays+=r.n;
  }
 }
 L::places=oldPlaces;L::storeys=oldStoreys;
 L::indexById=oldIndex;L::next=oldNext;
 dealloc(index);dealloc(links);
}
static void generate(int count){
 int start=length;
 stationsPass();terminalDetails();
 residential(count);towers(count);
 logline("LONDON DESTINATIONS stations=%d flat-entrances=%d tower-fittings=%d rows=%d",stations,doors,bays,length-start);
}
}
