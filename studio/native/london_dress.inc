// London only. Include at global scope after clutter_houses.inc.
// Work in metres on an existing wall or window, with +Z pointing indoors.
// All pieces retain the source building and floor, including the fittings.
namespace HighStreet {
namespace Borough {
namespace C=ClutterHouses;
constexpr int buildings=15000,levels=9;
struct Finish {U dressed,edge,course,relief,metalwork;};
// Portland stone, rubbed red brick, faience, pale render and engineering brick.
constexpr Finish finish[]={
 {0xd7ccb6,0xf0e5ce,0xaa9779,0xc7b79e,0x263733},
 {0xa45038,0xecc994,0x673627,0xbb6546,0x342e2c},
 {0xd9b786,0xedd8b3,0x30524c,0xa36a46,0x25423f},
 {0xe2dac9,0xf8f2dd,0xbeb3a0,0xd0c4b0,0x344249},
 {0x75513f,0xc59663,0x473731,0x905b40,0x2d393c}
};
struct Storey {int head;};
struct Block {Storey floor[levels];int period,link;};
static Block blocks[buildings];
static int* next;
static int bins[256*256];
static int cell(V p){return ((fl(p.x/64.f)+128)&255)+256*((fl(p.z/64.f)+128)&255);}
// Do not dress a party wall. Several back-to-back London plots have
// under 18 cm between buildings. Test the full proposed projection.
static bool shared(F face,float width){
 V p=face.at(0,0,-.094f);
 float x=face.dx?width*.5f:.094f,z=face.dx?.094f:width*.5f;
 int centre=cell(p);
 for(int i=-1;i<=1;i++)for(int k=-1;k<=1;k++)
  for(int id=bins[(centre+i+256*k)&65535];id;id=blocks[id].link){
   if(U(id)==face.group/100)continue;
   const auto& other=C::ownerStats[id];
   if(p.x+x>other.lo.x&&p.x-x<other.hi.x&&p.z+z>other.lo.z&&p.z-z<other.hi.z)return true;
  }
 return false;
}
static int period(int id){
 const auto& o=C::ownerStats[id];
 // Leave the bespoke monument families, civic interiors, towers and
 // sheared glass facades as authored. Also leave the named shop sets.
 V size=o.hi-o.lo;
 if(id<1000||o.rows<80||o.windowRows<3||o.maxFloor<1||o.maxFloor>=levels||
    size.x<5||size.z<5||size.x>52||size.z>52||o.hi.y>36||o.lo.y< -1)return -1;
 for(const auto& venue:C::landmarks)
  if(venue.x>o.lo.x-2&&venue.x<o.hi.x+2&&venue.z>o.lo.z-2&&venue.z<o.hi.z+2)return -1;
 U key=o.seed;
 if(o.stuccoLum>.70f&&o.brickLum<.45f)return (key&1)?3:0;
 if(o.maxFloor>=6)return (key%3)?4:0;
 if(o.brickLum>.48f)return (key%3)?0:2;
 return key%5;
}
struct Wall {
 F f;float w,h,d;
 int source,style;
 U seed;
 // The city grid does not exist during either generation pass. Search
 // physical rows on this storey, including the baked room furniture.
 template<class Fn>void obstacles(float y,float high,float front,float back,Fn fn)const{
  const auto& floor=blocks[f.group/100].floor[f.group%100];
  V c=f.at(0,y+high*.5f,(front+back)*.5f);
  float hd=(back-front)*.5f;
  for(int k=floor.head;k;k=next[k-1]){
   if(k-1==source)continue;
   const auto& q=boxes[k-1];
   V p=q.p-c;
   if(ab(p.y)>=(q.s.y+high)*.5f-.001f)continue;
   float z=f.dz*p.x-f.dx*p.z,depth=f.dx?q.s.z:q.s.x;
   if(ab(z)>=hd+depth*.5f-.001f)continue;
   float x=f.dx*p.x+f.dz*p.z,width=f.dx?q.s.x:q.s.z;
   if(ab(x)<(width+w)*.5f)fn(x-width*.5f,x+width*.5f);
  }
 }
 bool clear(float x,float y,float width,float height,float front,float back)const{
  bool vacant=true;
  obstacles(y,height,front,back,[&](float a,float b){
   if(a<x+width*.5f&&b>x-width*.5f)vacant=false;
  });
  return vacant;
 }
 // Clip long courses around downpipes, capitals, existing bay windows
 // and trim. Bound the work on highly articulated elevations.
 template<class Fn>void spans(float y,float high,float projection,Fn build)const{
  struct Segment{float a,b;};
  Segment pieces[16]={{.015f-.5f*w,.5f*w-.015f}};int n=1;
  obstacles(y,high,-projection,0,[&](float a,float b){
   a-=.012f;b+=.012f;
   for(int i=n-1;i>=0;--i){
    auto old=pieces[i];
    if(old.a>=b||old.b<=a)continue;
    pieces[i].b=mn(a,old.b);
    if(old.b>b&&n<16)pieces[n++]={b,old.b};
   }
  });
  for(int i=0;i<n;i++)if(pieces[i].b-pieces[i].a>.72f)
   build((pieces[i].a+pieces[i].b)*.5f,pieces[i].b-pieces[i].a);
 }
 void stringCourse()const{
  const auto& c=finish[style];
  bool belt=h>.66f;
  float rise=belt?.285f:.212f;
  float y=belt?.112f:(h-rise)*.5f;
  // Raised drip edge over a recessed shadow course. On larger blocks
  // alternate moulded corbels with a restrained row of dentils.
  spans(y,rise,.183f,[&](float x,float span){
   F a=f.sub(x,y,0);
   a.b(0,0,-.039f,span,.045f,.078f,c.course,style==1?brick:0);
   a.b(0,.045f,-.051f,span,rise-.122f,.102f,c.dressed,style==1||style==4?brick:0);
   a.b(0,rise-.077f,-.089f,span,.077f,.178f,c.edge);
   if(style==4||span<2.3f||!belt)return;
   int n=fl(span/(style==3?1.24f:2.07f));
   for(int i=0;i<n;i++){
    float u=span*((i+.5f)/n-.5f);
    a.b(u,.071f,-.134f,style==3?.135f:.21f,rise-.148f,.064f,c.relief);
    if(style==2)a.b(u,.109f,-.174f,.062f,.062f,.016f,c.course,metal);
   }
  });
 }
 void pier()const{
  const auto& c=finish[style];float a=mn(w-.09f,style==4?.55f:style==1?.395f:.56f);
  if(!clear(0,.028f,a,h-.056f,-.146f,0))return;
  auto relief=[&](float x,float y,float width,float high,float depth,U color,U mat=0){
   f.b(x,y,-.5f*depth,width,high,depth,color,mat);
  };
  if(style==1){
   // Projecting red brick quoins, with stone springers.
   int n=fl(h/.21f);float step=(h-.08f)/n;
   for(int i=0;i<n;i++){
    bool cap=!i||i==n-1;
    relief(0,.04f+step*i,a*(i&1&&!cap?.74f:1),step-.014f,cap?.093f:.045f,
           cap?c.edge:i&1?c.dressed:c.relief,cap?0:brick);
   }
   return;
  }
  if(style==4){
   // Warehouse pier with iron pattress and the raised centre bolt.
   relief(0,.045f,a,.116f,.075f,c.dressed,brick);
   relief(0,h-.164f,a,.116f,.075f,c.relief,brick);
   relief(0,h*.64f-.043f,a*.82f,.086f,.055f,c.metalwork,metal);
   relief(0,h*.64f-.162f,.077f,.324f,.065f,c.metalwork,metal);
   f.b(0,h*.64f-.04f,-.086f,.082f,.08f,.042f,c.edge,metal);
   return;
  }
  relief(0,.035f,a,.145f,.113f,c.relief);
  relief(0,.18f,a*.78f,h-.46f,.059f,c.dressed);
  relief(0,h-.28f,a*.89f,.139f,.086f,c.relief);
  relief(0,h-.141f,a,.101f,.141f,c.edge);
  if(style==2){
   f.b(0,h-.54f,-.071f,a*.55f,.19f,.024f,c.course,metal);
   f.b(0,h-.504f,-.094f,.115f,.115f,.022f,c.edge);
   f.b(0,.267f,-.07f,.062f,h-.86f,.022f,c.relief);
  }else for(int s=-1;s<=1;s+=2)
   f.b(s*a*.267f,.216f,-.074f,a*.088f,h-.532f,.03f,c.edge);
 }
 void curtain(F room,U color)const{
  float side=mn(.195f,w*.096f),length=h-.185f;
  U lining=tint(color,23);
  room.b(0,h-.083f,.055f,w-.11f,.041f,.11f,walnut,wood);
  for(int s=-1;s<=1;s+=2){
   float x=s*(w*.5f-side*.5f-.064f);
   room.b(x,.102f,.047f,side,length,.066f,color,lit);
   room.b(x-s*side*.245f,.102f,.092f,side*.275f,length,.024f,lining,lit);
   room.b(x,h*.394f,.059f,side+.024f,.053f,.117f,0xae8a5d,wood);
  }
 }
 void shelf(F room,float x,float size,U seed)const{
  F a=room.sub(x,0,0);
  U clay=seed&4?0xad5c42:0x739084;
  a.b(0,.004f,.146f,size,.057f,.292f,seed&8?0xd4c4ae:0xab7f51,wood);
  a.b(0,.061f,.278f,size,.021f,.028f,walnut,wood);
  a=a.sub(0,.061f,.141f);
  float side=seed&16?1.f:-1.f;
  float left=-size*.266f*side,right=size*.267f*side;
  if(seed%3==0){
   // Adjustable brass reading light and a stack of books.
   a.b(left,0,0,.165f,.027f,.163f,brass,metal);
   a.b(left,.027f,0,.028f,.236f,.028f,brass,metal);
   a.b(left,.263f,0,.206f,.123f,.187f,seed&32?0xe9ce97:0x356359,lit);
   a.b(left,.386f,0,.143f,.038f,.13f,0xe8d4a8,lit);
   for(int i=0;i<3;i++)a.b(right+.012f*i,.042f*i,0,.203f,.042f,.177f,
     i==1?0xcfb98e:i==2?0x345c69:0x823b34,wood);
  }else if(seed%3==1){
   // Herb pot and crockery on a kitchen ledge.
   a.b(left,0,0,.172f,.124f,.153f,clay);
   a.b(left,.124f,0,.20f,.044f,.18f,tint(clay,14));
   for(int i=-1;i<=1;i++)
    a.b(left+.061f*i,.168f,.03f*i,.073f,.115f+(i==0?.091f:0),.082f,i>0?0x728654:0x4d6a43,leaf);
   a.b(right,0,0,.13f,.147f,.116f,porcelain);
   a.b(right,.147f,0,.096f,.067f,.092f,0x527383);
   a.b(right-.13f*side,0,0,.099f,.098f,.104f,clay);
  }else{
   // Family photograph, a small ceramic bottle and its narrow neck.
   a.b(left,0,0,.208f,.255f,.062f,walnut,wood);
   a.b(left,.024f,-.04f,.165f,.21f,.018f,0xe5dcc7,lit);
   a.b(left,.047f,-.056f,.135f,.154f,.014f,0x7392a3,lit);
   a.b(left,.047f,-.069f,.135f,.053f,.012f,0x75845b,lit);
   a.b(right,0,0,.134f,.176f,.137f,clay);
   a.b(right,.176f,0,.081f,.082f,.087f,tint(clay,12));
  }
 }
 void window()const{
  F room=f.sub(0,0,d);room.kind=512;
  constexpr U cloth[]={0xd7c7af,0x677d74,0xcbb28e,0xb6b9ac,0x88554a,0x65778b,0xede0c9,0x9d804c};
  U color=cloth[(seed>>5)%8];
  // Keep the centre of each pane free. All textiles and objects are
  // behind the inside face of the original pane, never on the pavement.
  if(seed%5<3&&style!=4&&clear(0,.1f,w-.08f,h-.13f,d,d+.13f))
   curtain(room,color);
  else if(seed%5!=4&&clear(0,h-.191f,w-.08f,.17f,d,d+.11f)){
   room.b(0,h-.077f,.051f,w-.102f,.05f,.102f,0x665846,wood);
   room.b(0,h-.174f,.044f,w-.132f,.097f,.052f,color,lit);
   room.b(0,h-.189f,.044f,w-.13f,.015f,.062f,tint(color,-23),wood);
  }
  float size=mn(1.135f,.61f*w);
  float x=(seed&128?1.f:-1.f)*mn(.31f,(w*.68f-size)*.5f);
  if((seed%8)<6&&clear(x,0,size+.021f,.503f,d,d+.305f))
   shelf(room,x,size,hash(seed));
 }
};
}
static void londonDress(int originalCount){
 using namespace Borough;
 if(!C::ownersScanned)C::scanOwners(boxes.plain,originalCount);
 int start=length;
 for(int& b:bins)b=0;
 for(int i=0;i<buildings;i++){
  blocks[i]={};blocks[i].period=period(i);
  const auto& o=C::ownerStats[i];
  if(!i||!o.rows||o.hi.x-o.lo.x>88||o.hi.z-o.lo.z>88)continue;
  int& head=bins[Borough::cell((o.lo+o.hi)*.5f)];
  blocks[i].link=head;head=i;
 }
 next=make<int>(originalCount);
 for(int i=0;i<originalCount;i++){
  const auto& b=boxes[i];U id=b.group/100,level=b.group%100;
  if(id>=buildings||blocks[id].period<0||level>=levels||b.flags&16384)continue;
  auto& bin=blocks[id].floor[level];next[i]=bin.head;bin.head=i+1;
 }
 int houses=0,pierCount=0,bandCount=0,windows=0,inside=0;
 for(int id=1000;id<buildings;id++){
  auto& block=blocks[id];if(block.period<0)continue;
  int begin=length;
  const auto& o=C::ownerStats[id];
  for(auto& level:block.floor)for(int k=level.head;k;k=next[k-1]){
   const auto& b=boxes[k-1];
   if((b.flags&~255u)||b.p.y>21.f)continue;
   U m=b.flags&255;if(m!=0&&m!=3&&m!=5)continue;
   bool across=b.s.x>=b.s.z;
   float w=mx(b.s.x,b.s.z),h=b.s.y,d=mn(b.s.x,b.s.z),base=b.p.y-h*.5f;
   if(m==5){
    if(h<1.24f||h>2.69f||w<1.28f||w>4.6f||d>.24f||base<.76f)continue;
   }else if(d<.27f||d>.65f||base<2.55f||w<.48f||w>32.f||h<.31f||h>3.2f)continue;
   float left=across?b.p.z-o.lo.z:b.p.x-o.lo.x;
   float right=across?o.hi.z-b.p.z:o.hi.x-b.p.x;
   if(mn(left,right)>2.1f)continue;
   int sign=left<right?-1:1;
   F f={b.p,across?sign:0,across?0:-sign,b.group,0};
   Wall q={f.sub(0,-h*.5f,-d*.5f),w,h,d,k-1,block.period,hash(o.seed^U(k)*0x9e3779b9u)};
   if(shared(q.f,w))continue;
   int before=length;
   if(m==5){q.window();inside+=length-before;windows+=length>before;}
   else if(w>=2.3f&&h<=1.3f&&(h>.66f||(w>6&&b.group%100==o.maxFloor))){
    q.stringCourse();bandCount+=length>before;
   }
   else if(w<=3.35f&&h>=1.4f&&base<15.f){q.pier();pierCount+=length>before;}
  }
  houses+=length>begin;
 }
 dealloc(next);next=nullptr;
 if(out)logline("LONDON DRESS buildings=%d courses=%d piers=%d windows=%d interior=%d rows=%d",
  houses,bandCount,pierCount,windows,inside,length-start);
}
}
