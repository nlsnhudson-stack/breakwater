// London park walks, playing fields and approach paths. The source pavement
// fixes both the orientation and the finished height of each installation.
// Included inside HighStreet after ClutterHouses.
namespace Greens {
enum Use { Stand,Water,Map,Arbour,Border,Game,WindowBox,Books,Post,News,Service };
struct Size { float w,d; };
static constexpr Size sizes[]={
 {2.26f,.47f},{1.18f,.61f},{1.67f,.43f},{2.96f,1.1f},{2.17f,.81f},
 {2.44f,1.04f},{.91f,.385f},{1.04f,.66f},{.76f,.65f},{1.52f,.77f},{1.83f,.66f}
};
struct Plot {
 F f;float w,d;Use use;U seed;int next;bool blocked;
};
static constexpr int maximum=6500;
static Plot plots[maximum];
static int n,first[65536];
static int cell(float q){return fl(q*.125f);}
static U bucket(int x,int z){return hash(U(x)*0x8da6b343u^U(z)*0xd8163841u)&65535;}
static void insert(int i){
 Plot& a=plots[i];V p=a.f.o;
 int& head=first[bucket(cell(p.x),cell(p.z))];a.next=head;head=i;
}
template<class F1>static bool nearby(float x,float z,float hw,float hd,F1 test){
 for(int iz=cell(z-hd-1.5f);iz<=cell(z+hd+1.5f);iz++)
  for(int ix=cell(x-hw-1.5f);ix<=cell(x+hw+1.5f);ix++)
   for(int i=first[bucket(ix,iz)];i>=0;i=plots[i].next){
    Plot& p=plots[i];
    if(ab(p.f.o.x-x)<p.w+hw&&ab(p.f.o.z-z)<p.d+hd&&test(p))return true;
   }
 return false;
}
static bool reserved(float x,float z,float hw,float hd){
 return n&&nearby(x,z,hw+.36f,hd+.36f,[](Plot&){return true;});
}
// Football touchlines have narrow paved spectator strips. Keep the back
// of the folding seat flush to the outside, with the front facing play.
static void stand(F f,U seed){
 U c=seed&1?0x164e69:0x803239;
 for(int j=-1;j<=1;j+=2){
  f.b(j*.87f,0,.01f,.133f,.061f,.42f,iron,metal);
  f.b(j*.87f,.061f,.07f,.072f,.39f,.12f,steel,metal);
  f.b(j*.87f,.36f,.181f,.063f,.53f,.063f,iron,metal);
 }
 f.b(0,.38f,0,2.14f,.066f,.2f,slate,metal);
 f.b(0,.71f,.196f,2.14f,.072f,.062f,iron,metal);
 for(int i=0;i<4;i++){
  F chair=f.sub((i-1.5f)*.546f,0,0);
  chair.b(0,.444f,-.043f,.516f,.086f,.377f,c,lit);
  chair.b(0,.477f,.129f,.514f,.392f,.073f,c,lit);
  chair.b(0,.891f,.129f,.466f,.044f,.071f,c,lit);
  for(int j=-1;j<=1;j+=2)chair.b(j*.212f,.857f,.129f,.054f,.052f,.071f,c,lit);
  chair.b(0,.701f,.087f,.084f,.066f,.014f,chalk,lit);
 }
}
static void fountain(F f){
 // A cast iron bottle filling station with a lower dog bowl and drain.
 f.b(0,0,0,1.12f,.061f,.59f,stone,brick);
 f.b(-.204f,.061f,.06f,.477f,.097f,.392f,iron,metal);
 f.b(-.204f,.158f,.067f,.366f,.985f,.279f,teal,metal);
 for(int j=-2;j<=2;j++)f.b(-.204f+j*.067f,.196f,-.083f,.032f,.617f,.034f,iron,metal);
 f.b(-.204f,.823f,-.026f,.478f,.092f,.481f,steel,metal);
 f.b(-.204f,.915f,-.061f,.35f,.011f,.265f,slate,metal);
 for(int j=-3;j<=3;j++)f.b(-.204f+j*.042f,.924f,-.061f,.013f,.008f,.255f,steel,metal);
 f.b(-.204f,1.142f,.127f,.34f,.33f,.154f,teal,metal);
 f.b(-.204f,1.398f,.034f,.366f,.087f,.401f,iron,metal);
 f.b(-.204f,1.331f,-.091f,.065f,.068f,.078f,brass,metal);
 f.b(-.204f,1.211f,.034f,.062f,.062f,.044f,0x5ebfd2,lit);
 f.b(.294f,.061f,0,.403f,.086f,.391f,steel,metal);
 f.b(.294f,.148f,0,.32f,.012f,.293f,0x4d8090,pane);
 f.b(.113f,.105f,.034f,.053f,.169f,.059f,iron,metal);
 f.b(.093f,.253f,.034f,.205f,.049f,.054f,iron,metal);
}
static void notice(F f,U seed){
 for(int j=-1;j<=1;j+=2){
  f.b(.69f*j,0,0,.119f,1.96f,.128f,teal,metal);
  f.b(.69f*j,1.961f,0,.153f,.063f,.16f,brass,metal);
 }
 f.b(0,.729f,0,1.48f,1.179f,.107f,teal,wood);
 f.b(0,1.904f,0,1.63f,.068f,.386f,iron,metal);
 f.b(0,.812f,-.068f,1.19f,.824f,.04f,chalk,lit);
 f.text("PARK",-.014f,1.701f,-.069f,.148f,cream,.81f,lit);
 // Illustrated route, gate marker, two notices and a cast ruler below.
 f.b(-.188f,.862f,-.103f,.715f,.714f,.03f,0x739e67,lit);
 f.b(-.203f,.863f,-.124f,.064f,.704f,.014f,cream,lit);
 f.b(-.186f,1.241f,-.124f,.708f,.055f,.014f,cream,lit);
 f.b(-.397f,.966f,-.125f,.212f,.18f,.017f,0x447ba2,lit);
 f.b(-.098f,1.392f,-.125f,.17f,.093f,.017f,0xa66a4b,lit);
 f.b(-.2f,.946f,-.141f,.061f,.067f,.022f,red,lit);
 for(int i=0;i<2;i++){
  f.b(.376f,.867f+i*.397f,-.098f,.299f,.311f,.034f,i?0xf4d196:0xe2d6bb,lit);
  for(int j=0;j<4;j++)f.b(.373f,.923f+i*.397f+.04f*j,-.122f,.181f+.013f*(hash(seed+j)%4),.014f,.017f,slate,lit);
 }
}
static void bloom(F f,U seed,float h){
 static constexpr U petals[]={0xb74860,0xffcc55,0xe0dbbe,0x8d74aa,0xd36842};
 f.b(0,0,0,.053f,h,.046f,0x40612f,leaf);
 for(int j=-1;j<=1;j+=2)f.b(.043f*j,h*(.42f+j*.14f),.014f*j,.118f,.077f,.121f,0x648445,leaf);
 f.b(0,h,0,.122f,.09f,.108f,petals[seed%5],leaf);
 f.b(0,h+.089f,0,.052f,.024f,.044f,0xfed685,leaf);
}
static void planter(F f,U seed,bool small){
 float w=small?.88f:2.12f,d=small?.364f:.777f,h=small?.293f:.457f;
 U c=small?(seed&1?0x9b573b:0x496166):seed&1?0x47624b:0x905c42;
 f.b(0,0,0,w-.078f,h-.047f,d-.068f,c,small?brick:wood);
 f.b(0,h-.048f,0,w,.048f,d,tint(c,17),small?brick:wood);
 f.b(0,h,0,w-.063f,.021f,d-.058f,soil,brick);
 if(!small){
  for(int j=-1;j<=1;j+=2)for(int k=-1;k<=1;k+=2)
   f.b((w*.5f-.065f)*j,0,(d*.5f-.049f)*k,.091f,h,.087f,iron,metal);
  for(int i=1;i<=2;i++)for(int j=-1;j<=1;j+=2)
   f.b(0,.131f*i,j*(d*.5f-.032f),w-.14f,.014f,.02f,walnut,wood);
 }
 int count=small?4:10;
 for(int i=0;i<count;i++){
  float x=w*((i+.5f)/count-.5f);
  bloom(f.sub(x,h+.02f,(i&1?1.f:-1.f)*d*.17f),seed+i/3,(small?.16f:.27f)+.028f*(hash(seed+i)%7));
  if(!small)f.b(x,h+.03f,(i&1?-1.f:1.f)*.15f,.184f,.15f+.023f*(hash(seed+i)%4),.254f,
    i%3?0x5f793f:0x7e9147,leaf);
 }
}
static void arbour(F f,U seed){
 // Slatted memorial bench beneath a climbing rose. Leave a gap in the
 // trellis around the brass dedication plate.
 for(int s=-1;s<=1;s+=2){
  f.b(1.22f*s,0,.36f,.157f,2.13f,.156f,walnut,wood);
  f.b(1.22f*s,2.107f,0,.144f,.149f,1.062f,oak,wood);
  f.b(s*.80f,0,0,.11f,.44f,.52f,iron,metal);
  f.b(s*.80f,.43f,.23f,.086f,.64f,.105f,iron,metal);
  f.b(s*.953f,.49f,-.143f,.061f,.209f,.064f,iron,metal);
  f.b(s*.912f,.695f,-.03f,.138f,.071f,.571f,walnut,wood);
 }
 for(int i=0;i<5;i++)f.b(0,.43f,-.26f+i*.103f,2.043f,.066f,.086f,oak,wood);
 for(int i=0;i<4;i++)f.b(0,.62f+i*.119f,.155f,2.04f,.098f,.067f,oak,wood);
 f.b(0,.753f,.111f,.343f,.087f,.027f,brass,metal);
 f.b(0,2.114f,.354f,2.88f,.175f,.202f,oak,wood);
 for(int i=-5;i<=5;i++){
  f.b(i*.254f,2.278f,0,.077f,.084f,1.063f,walnut,wood);
  f.b(i*.212f,1.103f,.36f,.043f,1.04f,.064f,oak,wood);
  float h=.127f+.018f*(hash(seed+i)%9);
  f.b(i*.251f,2.284f,.035f,.287f,h,.624f,i&1?0x4f702d:0x576839,leaf);
  f.b(i*.251f,2.229f,-.269f,.123f,.123f,.122f,seed%3?0xa14056:0xe6d3ac,leaf);
 }
 for(int i=0;i<5;i++)f.b(0,1.143f+.206f*i,.354f,2.4f,.044f,.057f,oak,wood);
}
static void chess(F f,U seed){
 f.b(0,0,0,.427f,.761f,.503f,stone,brick);
 f.b(0,.759f,0,.981f,.094f,.98f,iron,metal);
 f.b(0,.852f,0,.876f,.022f,.876f,cream,brick);
 for(int x=0;x<8;x++)for(int j=0;j<8;j++)if((x+j)&1)
  f.b((x-3.5f)*.109f,.874f,(j-3.5f)*.109f,.109f,.009f,.109f,slate,brick);
 for(int s=-1;s<=1;s+=2){
  f.b(.93f*s,0,0,.293f,.391f,.364f,stone,brick);
  for(int k=-2;k<=2;k++)f.b(.93f*s,.391f,.111f*k,.466f,.067f,.096f,walnut,wood);
  for(int j=0;j<5;j++){
   float x=(j==2?.5f:j&1?2.5f:3.5f)*s*.109f,z=(j*2.f-3.5f-(j==4))*.109f;
   U c=s>0?ink:chalk;
   f.b(x,.874f,z,.074f,.049f,.077f,c,lit);
   f.b(x,.922f,z,.041f,.042f+.016f*(hash(seed+j)%4),.044f,c,lit);
  }
 }
}
static void exchange(F f,U seed){
 U c=seed&1?0x285644:0x963537;
 f.b(0,0,0,.481f,.082f,.414f,stone,brick);
 f.b(0,.081f,.05f,.144f,.814f,.173f,oak,wood);
 f.b(0,.859f,.026f,.88f,.801f,.466f,c,wood);
 for(int j=0;j<2;j++){
  float y=.918f+.324f*j;
  f.b(0,y,-.211f,.84f,.318f,.038f,walnut,wood);
  for(int i=0;i<10;i++){
   float h=.168f+.013f*(hash(seed+i+10*j)%10),x=(i-4.5f)*.076f;
   f.b(x,y,-.233f,.069f,h,.026f,accent(seed%1000+i+10*j),wood);
   if(i%3)f.b(x,y+.041f,-.249f,.058f,.022f,.013f,cream,lit);
  }
  f.b(0,y-.04f,-.256f,.882f,.04f,.077f,oak,wood);
 }
 f.b(0,1.579f,-.23f,.86f,.143f,.083f,c,wood);
 f.text("SWAP",0,1.608f,-.281f,.085f,chalk,.85f);
 for(int i=0;i<5;i++)f.b(0,1.712f+.056f*i,0,1-.161f*i,.059f,.618f,slate,metal);
}
static void letterbox(F f,U seed){
 // Pillar box with faceted barrel, collection plate and brass lock.
 U c=seed%4?0xab2626:0x98242b;
 for(int j=0;j<2;j++){
  float w=j?.591f:.414f,d=j?.414f:.592f;
  f.b(0,0,0,w,.217f,d,ink,metal);
  f.b(0,.216f,0,w,1.132f,d,c,metal);
  f.b(0,1.346f,0,w+.047f,.104f,d+.046f,c,metal);
  f.b(0,1.449f,0,w-.022f,.054f,d-.015f,c,metal);
 }
 f.b(0,1.49f,0,.374f,.044f,.36f,c,metal);
 f.b(0,1.163f,-.305f,.367f,.082f,.023f,ink,metal);
 f.b(0,1.241f,-.311f,.388f,.046f,.026f,red,metal);
 f.b(0,.801f,-.302f,.224f,.201f,.02f,chalk,lit);
 for(int j=0;j<5;j++)f.b(-.01f,.842f+j*.024f,-.313f,.153f,.01f,.007f,ink,lit);
 f.b(.143f,.697f,-.312f,.04f,.053f,.016f,brass,metal);
 f.b(0,.473f,-.307f,.163f,.054f,.022f,brass,metal);
 for(int j=-1;j<=1;j++)f.b(.065f*j,.513f,-.307f,.033f,.04f,.026f,brass,metal);
}
static void news(F f,U seed){
 U c=seed&1?0x1f4859:0x176b5a;
 for(int s=-1;s<=1;s+=2){
  f.b(s*.596f,0,0,.08f,.089f,.652f,iron,metal);
  f.b(s*.596f,.08f,.202f,.084f,1.218f,.087f,iron,metal);
 }
 for(int j=0;j<3;j++){
  float y=.217f+.323f*j;
  f.b(0,y,0,1.34f,.044f,.534f,c,metal);
  for(int i=-1;i<=1;i++){
   float stack=.088f+.012f*(hash(seed+3*j+i)%8);
   f.b(i*.427f,y+.043f,-.028f,.372f,stack,.39f,0xe3ddcd,lit);
   f.b(i*.427f,y+.044f+stack,.109f,.344f,.019f,.078f,i==0?red:navy,lit);
   for(int k=0;k<3;k++)f.b(i*.427f,y+.044f+stack,-.173f+k*.059f,.278f,.011f,.029f,slate,lit);
  }
  f.b(0,y+.041f,-.265f,1.342f,.082f,.047f,c,metal);
 }
 f.b(0,1.18f,.161f,1.386f,.28f,.165f,c,metal);
 f.text("FREE",0,1.227f,.069f,.163f,chalk,.9f);
 f.b(0,1.456f,0,1.462f,.074f,.716f,c,metal);
}
static void cabinet(F f,U seed){
 U c=seed&1?0x43614d:0x3d5543;
 f.b(0,0,0,1.279f,.144f,.581f,slate);
 f.b(0,.141f,0,1.183f,.976f,.547f,c,metal);
 f.b(0,1.115f,0,1.235f,.054f,.58f,tint(c,12),metal);
 for(int s=-1;s<=1;s+=2){
  f.b(.289f*s,.212f,-.28f,.557f,.82f,.032f,tint(c,6),metal);
  for(int j=0;j<4;j++)f.b(.289f*s,.306f+.049f*j,-.301f,.421f,.023f,.019f,iron,metal);
  f.b(.061f*s,.691f,-.301f,.027f,.108f,.027f,steel,metal);
  f.b(.812f*s,0,0,.107f,.718f,.107f,iron,metal);
  f.b(.812f*s,.591f,0,.114f,.062f,.114f,cream,lit);
 }
 f.b(-.33f,.882f,-.304f,.113f,.085f,.019f,0xe7bc46,lit);
}
static void build(const Plot& p){
 F f=p.f;U seed=p.seed;
 switch(p.use){
  case Stand:stand(f,seed);break;
  case Water:fountain(f);break;
  case Map:notice(f,seed);break;
  case Arbour:arbour(f,seed);break;
  case Border:case WindowBox:planter(f,seed,p.use==WindowBox);break;
  case Game:chess(f,seed);break;
  case Books:exchange(f,seed);break;
  case Post:letterbox(f,seed);break;
  case News:news(f,seed);break;
  case Service:cabinet(f,seed);break;
 }
}
// Walk from the paving edge inward, preserving open width through the
// middle of each path. Where a slab is too large for Probe to index fully,
// it remains the known ground for its own footprint only.
static void propose(const ClutterHouses::Probe& probe,const Box& b,Use use,U seed,
                    bool alongX,int side,float offset,float margin){
 if(n>=maximum)return;
 Size s=sizes[use];float span=alongX?b.s.x:b.s.z,deep=alongX?b.s.z:b.s.x;
 if(ab(offset)+.5f*s.w+.038f>span*.5f||deep<margin+s.d+.90f)return;
 float y=b.p.y+b.s.y*.5f;
 F f={{b.p.x,y,b.p.z},alongX?-side:0,alongX?0:side,0,street};
 float z=.5f*(deep-s.d)-margin;
 f=f.sub(offset,0,z);
 V p=f.o;
 float w=.5f*(alongX?s.w:s.d),d=.5f*(alongX?s.d:s.w);
 bool broad=mx(b.s.x,b.s.z)>60;
 for(int i=-1;i<=1;i++)for(int j=-1;j<=1;j++){
  U flags=0;
  float top=probe.ground(p.x+i*w,p.z+j*d,&flags);
  if(broad&&top<y-.001f)continue;
  if(ab(top-y)>.004f||(flags&255)!=0||(flags&2048))return;
 }
 if(probe.blocked(p.x,p.z,w+.14f,d+.14f,y))return;
 plots[n]={f,w,d,use,seed,-1,false};
 insert(n++);
}
static void paths(const ClutterHouses::Probe& probe,const Box& b,U seed){
 bool alongX=b.s.x>b.s.z;
 float span=mx(b.s.x,b.s.z),width=mn(b.s.x,b.s.z);
 int side=(seed&1)?1:-1;
 if(b.rgb==0xc9b899&&width>1.62f&&span>21){
  if(width<2){
   // Each pitch has a painted touchline preceding its spectator strip.
   // It is 90 m long, beyond the 80 m cutoff of the ground probe.
   int index=int(&b-probe.src);
   for(int i=index-1;i>=0&&i>=index-18;--i){
    auto& line=probe.src[i];
    if(line.rgb!=0xf6f3d9||(alongX?line.s.x:line.s.z)<89)continue;
    float delta=alongX?b.p.z-line.p.z:b.p.x-line.p.x;
    if(ab(ab(delta)-2.5f)>.1f)continue;
    int outward=delta>0?1:-1;
    propose(probe,b,Stand,seed,alongX,outward,span*.16f,.054f);
    if(seed&1)propose(probe,b,Water,seed+1,alongX,outward,-span*.24f,.054f);
    break;
   }
  }else{
   // Two intersecting paths through an allotment or a hedge garden.
   Use u=width>3?(seed%3?Arbour:Game):seed%3?Water:Books;
   propose(probe,b,u,seed,alongX,side,-span*.29f,.093f);
   propose(probe,b,width>3?Border:Map,seed+8,alongX,side,span*.31f,.12f);
  }
 }else if((b.rgb==0xd1be98||b.rgb==0xdbbd91||b.rgb==0xceb993||
          b.rgb==0xc9b995||b.rgb==0xbfb199)&&width>2.22f){
  if(span<10&&seed%5)return;
  int count=span>33?3:1;
  constexpr Use kinds[]={Game,Water,Arbour,Border,Books,Map,Border};
  for(int j=0;j<count;j++){
   Use u=width<3?Water:kinds[hash(seed+j)%7];
   propose(probe,b,u,seed+j,alongX,side,count>1?span*(j-1)*.33f:0,.106f);
  }
 }else if(b.rgb==0xb5a28c&&width>1.82f&&span>3.5f&&!(seed%2)){
  propose(probe,b,WindowBox,seed,alongX,side,.113f,.066f);
 }else if(b.rgb==0xbdb7a9&&width>2.8f&&span>3.1f&&seed%19==0){
  // Follow the raised kerb of a paved footway. The side next to the
  // carriageway is the back of the cabinet or newspaper stand.
  for(int q=-1;q<=1;q+=2){
   U colour=0;float edge=q*(.5f*width-.04f);
   probe.ground(b.p.x+(alongX?0:edge),b.p.z+(alongX?edge:0),nullptr,&colour);
   if(colour!=0xd2cbbb)continue;
   constexpr Use kinds[]={Post,News,Service,Border,Post,Service,Books};
   propose(probe,b,kinds[hash(seed)%7],seed,alongX,q,0,.33f);
   break;
  }
 }
}
// Check actual visual grass roots, kerbs, road beds, interiors and sheared
// walls as well. These can fall below or outside the standard obstacle test.
static void verify(const Box& b){
 float top=b.p.y+.5f*b.s.y,bottom=b.p.y-.5f*b.s.y;
 if(bottom>2.84f||top<.06f)return;
 bool grass=(b.flags&2048)!=0,road=(b.flags&255)==2;
 if(!grass&&!road&&!b.group&&top<.104f)return;
 V h=ext(b);
 nearby(b.p.x,b.p.z,h.x+.06f,h.z+.06f,[&](Plot& a){
  float y=a.f.o.y;
  if(top>y+.0005f||(road&&top>y-.2f)||(b.group&&top>y-.04f))a.blocked=true;
  return false;
 });
}
}
static void planLondonGreens(int originalCount){
 using namespace Greens;
 ClutterHouses::Probe probe;
 probe.build(boxes.plain,originalCount);
 n=0;for(int& i:first)i=-1;
 for(int i=0;i<originalCount;i++){
  const Box& b=boxes.plain[i];
  if(b.group||(b.flags!=0&&b.flags!=street)||b.p.y<.04f||b.p.y>.26f||b.s.y>.23f)continue;
  if(b.s.x<1.6f||b.s.z<1.6f)continue;
  paths(probe,b,ClutterHouses::seedOf(b.p.x,b.p.z,b.rgb+U(b.s.x*10)));
 }
 probe.release();
 for(int i=0;i<originalCount;i++)verify(boxes[i]);
}
// Infill's route pass rejects proposals crossed by pedestrians or vehicles.
static void emitLondonGreens(){
 using namespace Greens;
 int proposed=n,start=length;
 n=0;for(int& i:first)i=-1;
 for(int i=0;i<proposed&&length-start<199800;i++){
  Plot a=plots[i];V p=a.f.o;
  if(a.blocked||reserved(p.x,p.z,a.w+2.4f,a.d+2.4f))continue;
  plots[n]=a;insert(n++);build(a);
 }
 if(length-start>200000)fail("London greens budget");
 if(out)logline("LONDON GREENS plots=%d rows=%d",n,length-start);
}
