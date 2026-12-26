// The high street uses a second model bank. Local axes are forward/up/right.
// A single component list drives the instanced mesh, edit ray and released
// rigid body. Model indices 9..17 do not alias London or its saved debris.
namespace Street {
struct Plan {
 U kind,colour;
 float l,w,roof,belt,front,rear,track,radius,seat,screen,peak,back,tail;
};
constexpr Plan fleet[]={
 // high-roof cab, double decker, motorway patrol, city hatch, roof-rail estate,
 // parcel van, low wedge coupe and open-bed pickup.
 {2,0x202533,2.33f,.98f,1.85f,1.09f,1.44f,1.48f,.895f,.353f,.36f,1.13f,.80f,-1.56f,-1.83f},
 {1,0xe32135,5.24f,1.22f,4.18f,1.08f,3.05f,3.33f,1.10f,.442f,4.15f,5.16f,5.04f,-5.06f,-5.14f},
 {9,0xf3f6f1,2.39f,.97f,1.57f,.986f,1.44f,1.48f,.895f,.347f,.16f,1.18f,.55f,-.91f,-1.63f},
 {11,0x299eaf,1.98f,.917f,1.51f,.929f,1.24f,1.26f,.824f,.318f,.19f,1.06f,.51f,-1.22f,-1.68f},
 {10,0x416592,2.43f,.964f,1.61f,1.01f,1.44f,1.48f,.895f,.346f,.24f,1.18f,.58f,-1.84f,-2.16f},
 {3,0xe9e4d5,2.59f,1.046f,2.61f,1.22f,1.431f,1.476f,.914f,.38f,1.13f,2.13f,1.72f,-2.46f,-2.49f},
 {7,0xff6a21,2.32f,1.021f,1.31f,.802f,1.48f,1.417f,.927f,.341f,.04f,1.26f,.285f,-.61f,-1.73f},
 {8,0x516239,2.51f,1.024f,1.94f,1.17f,1.492f,1.462f,.923f,.432f,.36f,1.26f,.87f,-.57f,-.72f}
};
#include "mersey_cars.inc"
static const Plan& plan(U k){if(Cars06::mersey(k))return MerseyCars::city.cars[k-Cars06::merseyFirst];for(auto& p:fleet)if(p.kind==k)return p;return fleet[4];}
static float seatRise(const Plan& p){int m=Cars06::drawn?Cars06::model(p.kind):-1;return m<0?0:Cars06::seatLift[m];}
static float seatY(const Plan& p){
 int d=Cars06::design(p.kind);
 if(d==Cars06::Tractor)return 2.10f;
 if(Cars06::bike(p.kind))return p.belt+.70f;
 if(Cars06::bus(p.kind))return p.belt+.65f;
 if(d>=0)return p.belt+mn(.57f,.55f*(p.roof-p.belt));
 return p.kind==1?1.73f:p.belt+(p.kind==3?.48f:.53f*(p.roof-p.belt));}
static float eyeY(const Plan& p){return seatY(p)+seatRise(p);}
enum {Boot=0,Cabin=1,RearL=2,RearR=3,DoorL=4,DoorR=5,Floor=6,Roof=7,
      Bonnet=8,Engine=9,RearGlass=10,Windshield=11,BackL=12,BackR=13,PaneL=14,PaneR=15,Wheel=20};
constexpr U trim=0x161d27,rubber=0x17181d,black=0x0b111b,alloy=0xc9d3d4,steel=0x56616b,
            white=0xfff3c3,red=0xed2931,amber=0xff9e28,glass=0x729eb4,blue=0x1559b5;
struct Vertex {V p,n;float coat,ink;V hub;float radius,u,v;};
static_assert(sizeof(Vertex)==56);
static Phys::Pool<Vertex> stream;
static Phys::Pool<U> solid,panes;
static V mesh(V p){return {p.z,p.y,-p.x};}
extern "C" __declspec(dllimport) U SetFilePointer(H,long,long*,U);
#include "crush.inc"
#include "street_cells.inc"
struct Builder {
 const Plan& t;
 int id;
 V axle[4];
 void box(int zone,float x,float y,float z,float length,float height,float width,U paint=0,int finish=0,float rake=0,U tag=0){
  if(length<=0||height<=0||width<=0)return;
  V at={x,y,z},h=V{length,height,width}*.5f;
  auto& shell=shells[id];
  shell.available|=1u<<zone;
  shell.zone[zone].add({at,h+V{ab(rake)*h.y,0,0},paint|(finish==8?5u:4u)<<24});
  Cells::bank[id].source.add({at,h,zone>=Wheel?mesh(axle[zone-Wheel]):V{},zone>=Wheel?tyreRadius(t,zone-Wheel):0.f,
                              rake,zone,finish,paint|tag|(finish==8?5u:4u)<<24,0});
 }
 // Narrow destination blinds, cab lamps and lettering are part of the body.
 void text(int zone,const char* str,float x,float y,float z,float size,U ink,int side=0){
  int n=0;while(str[n])n++;
  for(int c=0;c<n;c++){
   U pixels=Actors::displayRows(str[c]);
   for(int a=0;a<15;a++)if(pixels&(1u<<(14-a))){
    float off=(c*4+a%3-2*n+1.5f)*size;
    box(zone,x+(side?side*off:0),y+(2-a/3)*size,z+(side?0:-off),
        side?size:.014f,size,side?.014f:size,ink,side?3:9);
   }
  }
 }
 void cityWindows();
 void cityDetails();
 void cycle();
 void tractor();
 void caravan();
 void wheels(){
  auto k=styleKind(t.kind);bool field=Cars06::design(t.kind)==Cars06::Tractor;
  for(int i=0;i<4;i++){
   int zone=Wheel+i,s=i&1?1:-1;
   float x=i<2?t.front:-t.rear,r=tyreRadius(t,i),z=s*t.track,broad=field?(i<2?.31f:.397f):Cars06::bus(t.kind)?.268f:k==7?.254f:.222f;
   axle[i]={x,r,z};
   bool haul=field||Cars06::bus(t.kind)||k==3||k==8||t.roof>2.15f,city=k==11||k==2,race=k==7;
   U wheel=field?0xf8bc35:city?(k==11?0xdde9e0:alloy):haul?0x646e6f:race?0x333740:alloy;
   // Every layer belongs to its wheel, including the shoulder and lug nuts.
   for(int row=-4;row<=4;row++){
    float k=row/4.5f,w=__builtin_sqrtf(1-k*k);
    box(zone,x,r+r*k,z,2*r*w,2*r/9,broad,haul?0x212328:rubber,3);
    if(ab(float(row))<=2)box(zone,x,r+r*k,z+s*broad*.5f,2*r*__builtin_sqrtf((race?.47f:haul?.269f:.33f)-k*k),2*r/9,.022f,wheel,4);
    if(haul&&row%2)for(int j=-1;j<=1;j+=2)box(zone,x+r*w*.87f*j,r+r*k,z+broad*s*.43f,r*.277f,.084f,.077f,trim,3);
   }
   float outer=z+s*(broad*.5f+.014f);
   if(haul||city){
    float ring=haul?.36f:.407f;
    for(int a=0;a<8;a++){
     float phi=.785398f*a;
     box(zone,x+ring*r*cosf(phi),r+ring*r*sinf(phi),outer,.128f*r,.128f*r,.019f,trim,3);
    }
    box(zone,x,r,outer+.013f*s,(city?.509f:.387f)*r,(city?.509f:.387f)*r,.028f,city?0xe4e6db:steel,4);
    box(zone,x,r,outer+.026f*s,.238f*r,.238f*r,.029f,k==2?amber:k==11?0x218591:alloy,4);
   }else{
    float rim=r*(race?1.015f:.745f);
    box(zone,x,r,outer,rim,rim,.018f,trim,3);
    box(zone,x,r,outer+.011f*s,1.19f*rim,.15f*r,.024f,alloy,4);
    box(zone,x,r,outer+.011f*s,.15f*r,1.19f*rim,.024f,alloy,4);
    if(race||k==9)for(int a=-1;a<=1;a+=2)for(int b=-1;b<=1;b+=2)
     box(zone,x+rim*.339f*a,r+rim*.339f*b,outer+.015f*s,.19f*r,.19f*r,.018f,race?alloy:steel,4);
    box(zone,x,r,outer+.023f*s,.30f*r,.30f*r,.029f,race?0xe74719:steel,4);
   }
   box(Floor,x,r,z*.72f,.16f,.14f,.39f,steel,4);
  }
 }
 void cabin(){
  auto k=styleKind(t.kind);int d=Cars06::design(t.kind);
  bool bus=Cars06::bus(t.kind),sport=k==7||d==Cars06::Convertible,van=k==3||t.roof>=2.1f;
  bool decker=k==1,bigCoach=d==Cars06::CoachBus,shuttle=d==Cars06::Minibus;
  U cloth=bus?0x375b90:sport?0xb74028:k==2?0xa38463:k==8?0xa26039:0x485165;
  float seatY=bus?(bigCoach?1.16f:.88f):t.belt*.559f;
  int rows=bus?(bigCoach?12:10):shuttle?5:d==Cars06::FireEngine?2:sport||van||k==8?1:2;
  for(int s=-1;s<=1;s+=2){
   for(int deck=0;deck<(decker?2:1);deck++)for(int row=0;row<rows;row++){
    if(bus&&s<0&&deck==0&&(row==0||row==1||row==4||row==5))continue;
    float x=t.seat-row*(bus?(bigCoach?.89f:.952f):shuttle?.965f:.99f),y=seatY+deck*1.79f,z=s*(bus?.627f:.41f);
    float w=bus?.795f:.525f;
    box(Cabin,x,y,z,.53f,.14f,w,cloth,3);
    box(Cabin,x-.24f,y+.24f,z,.14f,.56f,w,cloth,3);
    box(Cabin,x-.27f,y+.527f,z,.129f,.143f,w*.67f,cloth,3);
    box(Cabin,x-.16f,y+.24f,z,.024f,.21f,w*.66f,bus?0x237e85:trim,3);
    if(bus&&(deck||row))box(Cabin,x+.26f,y+.42f,z*.34f,.038f,1.28f,.038f,amber,4);
   }
  }
  float x=t.seat+(bus?.702f:.53f),y=bus?t.belt+.387f:t.belt-.038f;
  if(bus){
   box(Cabin,x+.029f,.772f,0,.337f,.888f,1.715f,trim,3);
   box(Cabin,x-.061f,1.352f,-.034f,.162f,.242f,.297f,black,3);
   box(Cabin,x-.154f,1.369f,-.034f,.024f,.153f,.244f,0x206268,9);
   box(Cabin,x-.174f,1.402f,-.034f,.018f,.016f,.169f,white,9);
   box(Cabin,x-.174f,1.367f,-.072f,.018f,.012f,.093f,amber,9);
   for(int n=0;n<4;n++)box(Cabin,x-.123f,1.385f,.614f+.041f*n,.049f,.042f,.031f,n==3?red:steel,4);
   box(Cabin,x-.028f,1.251f,.413f,.117f,.113f,.582f,black,3);
  }
  box(Cabin,x+.08f,y-.135f,0,.273f,.256f,1.54f,trim,3);
  box(Cabin,x-.069f,y-.132f,0,.033f,.097f,.212f,0x286492,9);
  box(Cabin,x-.057f,y,.389f,.12f,.12f,.41f,black,3);
  for(int j=0;j<5;j++)box(Cabin,x-.122f,y,.282f+j*.055f,.017f,.018f,.038f,j==4?amber:0x95dced,9);
  for(int sign=-1;sign<=1;sign+=2){
   box(Cabin,x-.21f,y+.117f*sign,.405f,.048f,.037f,.255f,black,3);
   box(Cabin,x-.21f,y,.405f+.14f*sign,.049f,.218f,.041f,black,3);
  }
  box(Cabin,x-.21f,y,.405f,.049f,.052f,.27f,steel,4);
  box(Cabin,x-.134f,y,.405f,.174f,.094f,.136f,black,3);
 }
 void body(){
  const auto k=styleKind(t.kind);int design=Cars06::design(t.kind);
  if(Cars06::bike(t.kind)){cycle();return;}
  if(design==Cars06::Tractor){tractor();return;}
  if(design==Cars06::Caravan){caravan();return;}
  const bool bus=Cars06::bus(t.kind),cab=k==2,van=k==3,sport=k==7,pickup=k==8&&design!=Cars06::FourByFour,police=k==9,estate=k==10;
  const float l=t.l,w=t.w,h=t.roof,b=t.belt,r=t.radius;
  float floor=pickup?.39f:sport?.17f:.265f,arch=r+.069f;
  box(Floor,0,floor+.044f,0,2*l-.34f,.119f,w*1.44f,trim,3);
  box(Floor,0,floor-.022f,0,l*1.37f,.106f,w*1.24f,black,3);
  // Distinct nose and tail profiles. Leave the arch wells open.
  float start=t.screen,tail=t.tail,mid=t.seat-.53f,edge=sport?.599f:cab?1.024f:pickup?1.14f:b-.072f;
  if(bus)start=l-.125f;
  float ax=(l+start)/2.f,ay=mn(.69f,edge-.194f);
  box(Engine,ax,ay-.108f,0,mx(.24f,l-start-.22f),.31f,1.02f,steel,4,0,EngineMetal);
  for(int j=-3;j<=3;j++)box(Engine,ax,ay+.057f,j*.11f,mx(.19f,l-start-.36f),.062f,.059f,alloy,4,0,EngineMetal);
  // Broad pressed metal rather than a stack of identical short slats.
  float length=l-start;
  box(Bonnet,ax,edge-.046f,0,length,.115f,2*w-.201f);
  if(!bus){
   float run=length*(sport?.44f:pickup?.82f:van?.48f:.69f);
   box(Bonnet,start+run*.5f,b-.048f,0,run,.118f,2*w-(cab?.615f:sport?.357f:.251f));
   if(sport)box(Bonnet,start+length*.557f,.66f,0,length*.286f,.128f,1.421f);
   if(cab){
    box(Bonnet,ax,b+.017f,0,length,.028f,.022f,alloy,4);
    box(Bonnet,l-.121f,b+.053f,0,.053f,.076f,.067f,alloy,4);
   }
   if(pickup){
    box(Bonnet,ax,b+.043f,0,.86f,.116f,.766f);
    box(Bonnet,ax+.44f,b+.051f,0,.058f,.074f,.617f,black,3);
   }
  }
  float nose=bus?b:edge;
  box(Engine,l-.092f,(nose+floor)*.5f,0,.177f,nose-floor,2*w-.214f);
  box(Engine,l-.041f,floor+.064f,0,.15f,.143f,2*w-.081f,trim,3);
  box(Engine,l+.011f,floor+.15f,0,.107f,.058f,2*w-.189f,cab||pickup?alloy:0u,4);
  face(nose,floor);
  box(Boot,-l+.078f,(b+floor)*.5f,0,.151f,b-floor,2*w-.134f);
  box(Boot,-l+.012f,floor+.075f,0,.156f,.153f,2*w-.093f,trim,3);
  if(!pickup)box(Boot,(tail-l)*.5f,b-.066f,0,l+tail,.132f,2*w-.196f);
  else{
   box(Boot,(tail-l)*.5f,b-.49f,0,l+tail,.135f,2*w-.19f,trim,3);
   for(int i=-6;i<=6;i++)box(Boot,(tail-l)*.5f,b-.415f,i*.117f,l+tail,.03f,.045f,steel,4);
  }
  for(int s=-1;s<=1;s+=2){
   int door=s<0?DoorL:DoorR,rear=s<0?RearL:RearR;
   float inset=w-.079f;
   for(int j=0;j<2;j++){
    float a=j?t.front:-t.rear;
    int panel=j?Engine:rear;
    float end=j?l-.087f:l-.109f;
    float gap=end-ab(a)-arch;
    box(panel,(j?1:-1)*(end-.5f*gap),.5f*(floor+b-.043f),inset*s,gap,b-floor-.043f,.159f);
    box(panel,a,.5f*(b+r+arch),inset*s,2*arch,b-r-arch,.159f);
    for(int q=-1;q<=1;q+=2){
     box(panel,a+q*arch*.899f,r+arch*.703f,inset*s,arch*.201f,.596f*arch,.16f);
     box(panel,a+q*arch*.656f,r+arch*.888f,inset*s,arch*.293f,.229f*arch,.16f);
    }
    box(panel,a,b-.053f,(w-.114f)*s,arch*2,.108f,.146f);
   }
   float lo=-t.rear+arch,hi=t.front-arch;
   float split=clamp(mid,lo+.093f,hi-.14f);
   auto doorPart=[&](int zone,float x0,float x1){
    float x=(x0+x1)*.5f,len=x1-x0-.017f;
    box(zone,x,(b+floor)*.5f,inset*s,len,b-floor,.158f);
    box(zone,x,floor+.06f,w*s,len,.086f,.043f,sport?black:trim,3);
    box(zone,x,b-.063f,w*s,len,.042f,.022f,cab?alloy:trim,4);
    if(len>.4f)box(zone,x0+.18f,b-.148f,(w+.012f)*s,.19f,.047f,.04f,cab?alloy:trim,4);
   };
   doorPart(rear,lo,split);doorPart(door,split,hi);
   box(Boot,-l-.009f,b-.18f,(w-.196f)*s,.08f,estate||van?.365f:.143f,sport?.497f:.245f,red,2);
   box(Boot,-l-.017f,b-.235f,(w-.196f)*s,.088f,.043f,.199f,amber,5);
   float mirrorX=bus?l-.15f:t.screen-.19f;
   box(door,mirrorX,b+.137f,(w+.045f)*s,.087f,.047f,.235f,trim,3);
   box(door,mirrorX,b+.183f,(w+.147f)*s,.134f,bus?.34f:.119f,.192f,trim,3);
   box(door,mirrorX-.074f,b+.183f,(w+.147f)*s,.018f,bus?.3f:.089f,.139f,alloy,4);
   if(police)for(int j=0;j<12;j++)for(int row=0;row<2;row++){
    float x=(j-5.5f)*.372f;
    box(j<=4?rear:j<=8?door:Engine,x,b-.197f-row*.117f,(w+.009f)*s,.369f,.117f,.024f,(j+row)&1?blue:0xdaed31,0);
   }
  }
  for(int s=-1;s<=1;s+=2){
   float x=s*(l+.071f),y=floor+.161f;
   box(s>0?Engine:Boot,x,y,0,.037f,.114f,.486f,s>0?white:0xf4b525,3);
   for(int j=-3;j<=3;j++)box(s>0?Engine:Boot,x+.023f*s,y,.051f*j,.012f,.057f,j%2?.023f:.033f,black,3);
  }
  if(design>=0&&((t.roof>2.1f&&! (k==1))||design==Cars06::Convertible))cityWindows();
  else windows();
  wheels();cabin();
  if(design>=0)cityDetails();
 }
 void face(float nose,float floor);
 void windows();
};

void Builder::face(float nose,float floor){
 const U k=styleKind(t.kind);
 float l=t.l,w=t.w;
 auto trimPiece=[&](float z,float y,float width,float height,U colour,int mat=3,float proud=.031f){
  box(Engine,l+proud,y,z,.036f,height,width,colour,mat);
 };
 auto lamp=[&](float z,float y,float width,float height,U colour=white,int mat=1){
  trimPiece(z,y,width+.036f,height+.042f,trim,3,.056f);
  trimPiece(z,y,width,height,colour,mat,.077f);
 };
 if(k==2){
  trimPiece(0,.782f,.794f,.541f,alloy,4);
  trimPiece(0,.782f,.738f,.501f,black,3,.047f);
  for(int i=-5;i<=5;i++)trimPiece(i*.064f,.782f,.018f,.493f,alloy,4,.069f);
  for(int s=-1;s<=1;s+=2){
   trimPiece(s*.678f,.841f,.297f,.291f,alloy,4);
   lamp(s*.678f,.84f,.225f,.163f);trimPiece(s*.678f,.84f,.169f,.217f,white,1,.078f);
   trimPiece(s*.679f,.627f,.18f,.071f,amber,5);
   trimPiece(s*.626f,.399f,.572f,.09f,alloy,4,.065f);
  }
 }else if(k==8){
  trimPiece(0,.878f,1.922f,.468f,alloy,4);
  trimPiece(0,.878f,1.809f,.382f,black,3,.052f);
  for(int j=0;j<6;j++)trimPiece((j-2.5f)*.163f,.874f,.032f,.341f,steel,4,.078f);
  trimPiece(0,.882f,.212f,.103f,alloy,4,.104f);
  trimPiece(0,.642f,1.998f,.094f,steel,4,.101f);
  for(int s=-1;s<=1;s+=2){
   lamp(.716f*s,.943f,.295f,.143f);
   trimPiece(.715f*s,.793f,.281f,.073f,amber,5,.078f);
   box(Engine,l+.123f,.626f,.568f*s,.109f,.271f,.137f,black,3);
  }
 }else if(k==7){
  trimPiece(0,.379f,1.854f,.192f,black);
  trimPiece(0,.221f,1.95f,.054f,0x202329,4,.066f);
  trimPiece(0,.531f,.077f,.045f,amber,4);
  for(int s=-1;s<=1;s+=2){
   lamp(.65f*s,.56f,.44f,.049f,0xd6f6ff);
   trimPiece(.878f*s,.492f,.075f,.105f,amber,5,.066f);
   for(int i=-1;i<=1;i++)trimPiece(.683f*s,.38f+i*.049f,.384f,.011f,steel,4,.063f);
  }
 }else if(k==3){
  trimPiece(0,.823f,1.074f,.448f,trim);
  for(int i=0;i<4;i++)trimPiece(0,.679f+i*.086f,.957f,.035f,steel,4,.051f);
  trimPiece(0,.862f,.227f,.14f,0xd99b43,4,.071f);
  trimPiece(0,.484f,1.91f,.164f,trim);
  for(int s=-1;s<=1;s+=2){
   lamp(.764f*s,.964f,.296f,.186f);
   trimPiece(.764f*s,.798f,.286f,.074f,amber,5,.065f);
  }
 }else if(k==1){
  trimPiece(0,.79f,2.211f,.325f,trim);
  trimPiece(0,.623f,1.091f,.263f,0xbc2035,3,.054f);
  for(int s=-1;s<=1;s+=2){
   lamp(.729f*s,.804f,.144f,.155f);lamp(.929f*s,.804f,.144f,.155f);
   trimPiece(1.063f*s,.804f,.066f,.159f,amber,5,.076f);
  }
  for(int i=-1;i<=1;i++)trimPiece(0,.626f+i*.057f,.865f,.027f,black,3,.077f);
 }else if(k==11){
  trimPiece(0,.629f,.641f,.081f,trim);
  trimPiece(0,.421f,1.446f,.162f,trim);
  trimPiece(0,.649f,.104f,.095f,alloy,4,.06f);
  for(int s=-1;s<=1;s+=2){
   lamp(s*.572f,.743f,.25f,.189f);
   trimPiece(s*.741f,.698f,.07f,.14f,amber,5);
   trimPiece(s*.575f,.425f,.091f,.086f,white,1,.056f);
  }
 }else{
  bool police=k==9;
  trimPiece(0,nose-.153f,police?1.689f:.762f,.251f,black);
  trimPiece(0,floor+.238f,1.512f,.168f,trim);
  for(int i=-3;i<=3;i++)trimPiece(i*.086f,nose-.148f,.019f,.18f,steel,4,.06f);
  trimPiece(0,nose-.15f,.129f,.088f,alloy,4,.071f);
  for(int s=-1;s<=1;s+=2){
   lamp(s*.614f,nose-.135f,.371f,.107f,0xe2f7ff);
   trimPiece(s*.78f,nose-.194f,.064f,.09f,amber,5,.08f);
   trimPiece(s*.636f,.5f,.116f,.048f,white,1,.069f);
   if(police)trimPiece(s*.295f,nose-.182f,.158f,.052f,0x0066ff,s<0?11:12,.079f);
   else trimPiece(s*.565f,nose-.226f,.278f,.029f,alloy,4,.067f);
  }
 }
}

void Builder::windows(){
 U k=styleKind(t.kind);
 bool bus=k==1,van=k==3,cab=k==2,estate=k==10,sport=k==7,truck=k==8&&Cars06::design(t.kind)!=Cars06::FourByFour,police=k==9;
 float l=t.l,w=t.w,h=t.roof,b=t.belt;
 float side=w-(bus||van?.047f:sport?.14f:.088f),roof=h-.103f;
 float front=t.peak,back=t.back;
 float thick=bus?.134f:.077f;
 U roofPaint=k==11||Cars06::design(t.kind)==Cars06::Classic||Cars06::design(t.kind)==Cars06::FourByFour?0xe7dfcd:0u;
 box(Roof,(front+back)*.5f,h-.082f,0,front-back+.139f,.088f,2*side+.063f,roofPaint);
 box(Roof,(front+back)*.5f,h-.028f,0,front-back-.068f,.056f,2*side-.136f,roofPaint);
 if(bus){
  box(Roof,0,2.42f,0,2*l-.18f,.18f,2*w-.17f);
  box(Roof,0,h-.169f,0,2*l-.193f,.2f,2*w-.161f);
  box(Roof,l-.056f,h-.246f,0,.134f,.334f,2*w-.185f,black,3);
  text(Roof,Cars06::mersey(t.kind)?"38 DOCKS":"27 CITY",l+.02f,h-.247f,0,.049f,amber);
  box(Roof,l-.091f,2.389f,0,.154f,.549f,2*w-.097f);
  box(Roof,l-.007f,2.197f,0,.033f,.061f,2*w-.148f,trim,3);
  box(Roof,l-.106f,1.599f,0,.074f,1.07f,.064f,trim,3);
  box(Roof,l-.103f,3.18f,0,.074f,1.07f,.064f,trim,3);
  // Paired glazed folding doors ahead of the front axle.
  for(int j=0;j<2;j++){
   float x=3.94f+j*.571f;
   box(DoorL,x,1.179f,-w,.572f,1.862f,.074f,trim,3);
   box(DoorL,x,1.316f,-w-.049f,.423f,1.387f,.044f,0x233f4e,4);
   box(DoorL,x,1.05f,-w-.074f,.443f,.048f,.025f,amber,5);
  }
  box(Roof,-l+.05f,h-.24f,0,.104f,.28f,2*w-.17f,0,0);
  for(int s=-1;s<=1;s+=2){
   box(Roof,0,2.393f,w*s,2*l-.34f,.557f,.087f);
   box(Roof,-.58f,2.396f,(w+.052f)*s,5.44f,.482f,.022f,0x183557,3);
   box(Roof,-.58f,2.622f,(w+.067f)*s,5.44f,.034f,.016f,white,3);
   text(Roof,Cars06::mersey(t.kind)?(mapMode||opt("--studio-fleet")?"LONDON BUS":"HAVEN CITY"):"CITY EXPRESS",-.58f,2.39f,(w+.071f)*s,.066f,white,s);
   box(Roof,0,3.89f,s*side,l*2-.157f,.327f,.122f);
  }
 }
 for(int deck=0;deck<(bus?2:1);deck++){
  float sill=deck?2.675f:b,cap=bus?(deck?3.745f:2.13f):van?1.963f:roof;
  if(van)box(Roof,front+.02f,(cap+roof)*.5f,0,.157f,roof-cap,side*2+.046f);
  float gap=cap-sill;
  int n=bus?2:truck?4:sport?8:6;
  // Stepped A and C pillars with an individually breakable raked screen.
  for(int j=0;j<n;j++){
   float f=(j+.5f)/n,fx=t.screen+(front-t.screen)*f,bx=t.tail+(back-t.tail)*f;
   float y=sill+gap*f;
   box(deck?18:Windshield,fx,y,0,.025f,gap/n,side*2-.048f,glass,8,(front-t.screen)/gap);
   if(!van)box(deck?19:RearGlass,bx,y,0,.025f,gap/n,side*2-.048f,glass,8,(back-t.tail)/gap);
   for(int s=-1;s<=1;s+=2){
    float z=side*s;
    box(Roof,fx,y,z,thick+ab(t.screen-front)/n,gap/n,.092f,sport||bus?trim:0u);
    box(Roof,bx,y,z,thick+ab(back-t.tail)/n,gap/n,.114f);
    if(!bus){
     int zone=s<0?PaneL:PaneR;
     float divider=van?.42f:truck||sport?bx:t.seat-.486f;
     box(zone,(fx+divider)*.5f,y,z,fx-divider,gap/n,.023f,glass,8);
     if(!van&&divider>bx)box(zone-2,(bx+divider)*.5f,y,z,divider-bx,gap/n,.023f,glass,8);
    }
   }
  }
  for(int s=-1;s<=1;s+=2){
   float z=side*s;
   if(bus){
    for(int j=0;j<=9;j++){
     float x=-4.86f+j*1.08f;
     box(Roof,x,(cap+sill)*.5f,z,.084f,gap,.098f,trim,3);
     int zone=deck?16+(s>0):12+2*(j>=5)+(s>0);
     if(j<9)box(zone,x+.54f,(cap+sill)*.5f,z,.996f,gap,.028f,glass,8);
    }
   }else if(van){
    int zone=s>0?RearR:RearL;
    box(zone,-1.02f,(roof+b)*.5f,z,2.883f,roof-b,.121f);
    // Bell Parcels. A compact parcel mark, two-colour ribbon and sign
    // attached to the load-bay side, so the livery leaves with that panel.
    U navy=0x183a56,teal=0x0b7e86,saffron=0xf1ae3f;
    box(zone,-1.025f,1.856f,z+.068f*s,2.726f,.923f,.043f,navy);
    box(zone,-1.025f,1.449f,z+.099f*s,2.726f,.109f,.024f,teal);
    box(zone,-1.025f,1.524f,z+.099f*s,2.726f,.032f,.024f,saffron);
    float icon=-1.025f-.907f*s;
    box(zone,icon,1.926f,z+.105f*s,.481f,.407f,.023f,saffron);
    box(zone,icon,1.969f,z+.122f*s,.501f,.039f,.017f,navy);
    box(zone,icon,1.926f,z+.124f*s,.059f,.425f,.018f,white,3);
    text(zone,"BELL",-1.025f+.326f*s,2.045f,z+.102f*s,.077f,white,s);
    text(zone,"PARCELS",-1.025f+.326f*s,1.713f,z+.103f*s,.044f,saffron,s);
    box(zone,-1.036f,1.241f,z+.074f*s,2.812f,.061f,.066f,steel,4);
    box(zone,.067f,1.116f,z+.097f*s,.173f,.052f,.058f,trim,3);
    box(zone,.39f,(roof+b)*.5f,z,.097f,roof-b,.197f);
    box(zone,1.064f,(cap+roof)*.5f,z,1.31f,roof-cap,.106f);
    box(Boot,-l+.098f,(b+roof)*.5f,.491f*s,.112f,roof-b,.97f);
    box(Boot,-l+.037f,1.62f,.491f*s,.034f,.55f,.735f,0xc9cfce);
    box(Boot,-l+.002f,1.13f,.12f*s,.043f,.077f,.147f,trim,3);
   }else{
    if(!truck&&!sport)box(s<0?DoorL:DoorR,t.seat-.483f,(cap+b)*.5f,z,.099f,gap,.081f,trim,3);
    if(estate||cab)box(s<0?RearL:RearR,t.back+.477f,(cap+b)*.5f,z,.089f,gap,.079f,trim,3);
    if(estate){
     box(Roof,-.57f,h+.072f,s*.643f,2.32f,.06f,.09f,alloy,4);
     for(int j=-1;j<=1;j+=2)box(Roof,-.57f+j,h+.039f,s*.643f,.145f,.113f,.088f,trim,3);
    }
   }
  }
 }
 if(van){
  for(int i=-1;i<=1;i+=2){
   box(Roof,-.5f+i*1.405f,h+.059f,0,.116f,.113f,1.931f,steel,4);
   box(Roof,-.462f,h+.147f,i*.618f,3.804f,.092f,.085f,alloy,4);
   box(Roof,front+.116f,2.28f,i*.809f,.068f,.104f,.127f,amber,5);
  }
  box(Roof,front+.105f,2.25f,0,.042f,.407f,1.349f,0x183a56);
  text(Roof,"BELL",front+.14f,2.258f,0,.055f,white);
 }
 if(cab&&Cars06::design(t.kind)!=Cars06::Classic){
  box(Roof,.44f,h+.109f,0,.286f,.218f,.685f,trim,3);
  box(Roof,.465f,h+.108f,0,.26f,.189f,.647f,0xf9ad23,5);
  text(Roof,"TAXI",.607f,h+.11f,0,.031f,black);
  for(int s=-1;s<=1;s+=2)for(int i=0;i<15;i++)
   box(i<5?(s<0?RearL:RearR):(s<0?DoorL:DoorR),-.82f+i*.111f,.784f,(w+.014f)*s,.107f,.093f,.02f,i%2?0xffbd31:trim,3);
 }
 if(police){
  box(Roof,0,h+.067f,0,.266f,.071f,1.49f,trim,3);
  for(int s=-1;s<=1;s+=2)box(Roof,0,h+.129f,s*.49f,.269f,.114f,.488f,0x267aff,s<0?11:12);
  box(Roof,0,h+.133f,0,.26f,.105f,.468f,alloy,4);
  box(Bonnet,1.663f,b-.011f,0,.619f,.056f,1.406f,blue);
  for(int j=-3;j<=3;j++)box(Boot,-l-.02f,b-.124f-j%2*.08f,j*.16f,.042f,.159f,.152f,j%2?red:0xd2ed32,5);
  for(int s=-1;s<=1;s+=2){
   box(s<0?DoorL:DoorR,0,.464f,(w+.014f)*s,1.167f,.179f,.028f,white,3);
   text(s<0?DoorL:DoorR,"POLICE",0,.466f,(w+.034f)*s,.025f,blue,s);
  }
 }
 if(sport){
  for(int s=-1;s<=1;s+=2){
   box(Boot,-2.04f,b+.11f,s*.613f,.134f,.237f,.063f,trim,3);
   box(Bonnet,1.685f,.739f,.516f*s,.505f,.064f,.191f,trim,3);
   box(Engine,2.193f,.224f,.654f*s,.372f,.097f,.712f,black,3);
   box(Boot,-l+.014f,.305f,s*.537f,.32f,.139f,.244f,alloy,4);
  }
  box(Boot,-2.09f,b+.248f,0,.299f,.077f,1.937f,trim,3);
 }
 if(truck)for(int s=-1;s<=1;s+=2){
  box(RearL+(s>0),-1.55f,b+.025f,(w-.09f)*s,1.683f,.083f,.164f,trim,3);
  box(Roof,-.79f,b+.31f,.777f*s,.125f,.663f,.124f,alloy,4);
  box(Roof,-1.063f,b+.22f,.777f*s,.43f,.106f,.117f,alloy,4);
 }
}
#include "mersey_cars_body.inc"
void Cells::prepare(int type){
 if(type<9||type>=modelCount||bank[type].source.n)return;
 if(type>=18){
  auto& t=plan(Cars06::merseyFirst+type-18);
  int base=18+Cars06::model(t.kind);
  if(base==type){
   Builder b={t,type};b.body();auto& items=bank[type].source;char name[48];
   if(opt("--studio-fleet")){
    sprintf(name,"motor-%d.dat",type-18);H f=openf(name,true);
    if(!put(f,items.v,60*items.n))fail("Vehicle export");closef(f);
   }else if(mapMode){
    // A vehicle changed in Studio. Every copy on the map shares it.
    sprintf(name,"map-vehicle-%d.dat",type-18);H f=openf(name);
    if(valid(f)){
     // Sixty bytes for each block. Then, if its corners are shaped, 76 more for
     // each block, how many there are and a mark.
     const int size=GetFileSize(f,nullptr);int n=size/60;auto& bend=bank[type].bend;bend.n=0;
     U tail[2]={};if(size>8){SetFilePointer(f,size-8,nullptr,0);if(!get(f,tail,8))fail("Vehicle import");SetFilePointer(f,0,nullptr,0);if(tail[1]==0x444e4542u&&size==int(tail[0])*136+8)n=tail[0];else tail[1]=0;}
     if(n<=0||n>8192)fail("Car size");items.need(n);items.n=n;
     if(!get(f,items.v,60*n))fail("Vehicle import");
     if(tail[1]){bend.need(n);bend.n=n;if(!get(f,bend.v,76*n))fail("Vehicle import");}closef(f);
     auto& shell=shells[type];shell.available=0;for(auto& zone:shell.zone)zone.n=0;
     for(int i=0;i<n;i++){auto& s=items[i];if(U(s.zone)>=24)fail("Car zone");
      shell.zone[s.zone].add({s.p,s.bounds(),s.ink});shell.available|=1u<<s.zone;}
     Cells::cover(bank[type]);
     logline("MAP VEHICLE design=%d parts=%d",type-18,n);
    }else if(type-18>=Cars06::merseyModels)fail("Made vehicle missing");
   }
  }
  else{
   // Identical cars share the immutable source only. Each gets its own
   // list of remaining blocks and can diverge on the very first cut.
   prepare(base);shells[type]=shells[base];
   bank[type].source=bank[base].source;bank[type].original=bank[base].original;bank[type].bend=bank[base].bend;
  }
  restore(bank[type]);return;
 }
 for(auto& t:fleet)if(streetType(t.kind)==type){
  Builder b={t,type};b.body();
  auto& items=bank[type].source;
  static_assert(sizeof(Source)==60);
  if(opt("--studio-fleet")){
   char name[48];sprintf(name,"vehicle-%d.dat",type);H f=openf(name,true);
   if(!put(f,items.v,60*items.n))fail("Vehicle export");closef(f);
  }
  if(option("--studio-car=",-1)==type){
   H f=openf("vehicle.dat");int n=GetFileSize(f,nullptr)/60;
   if(!valid(f)||n<=0||n>8192)fail("Car size");items.need(n);items.n=n;
   if(!get(f,items.v,60*n))fail("Vehicle import");closef(f);
   auto& shell=shells[type];shell.available=0;for(auto& zone:shell.zone)zone.n=0;
   for(int i=0;i<n;i++){auto& s=items[i];if(U(s.zone)>=24)fail("Car zone");
    shell.zone[s.zone].add({s.p,s.bounds(),s.ink});shell.available|=1u<<s.zone;}
   logline("STUDIO CAR type=%d parts=%d",type,n);
  }
  restore(bank[type]);return;
 }
}
static void uploadModel(int id){
  using namespace Render::GPU;
  auto& m=cars[id];if(m.vao)return;
  Cells::prepare(id);Cells::bake(id);
  GenVertexArrays(1,&m.vao);BindVertexArray(m.vao);
  GenBuffers(1,&m.vertex);BindBuffer(ARRAY,m.vertex);
  BufferData(ARRAY,sizeof(Vertex)*stream.n,stream.v,0x88e4);
  attribute(0,3,56,0);attribute(1,3,56,12);attribute(2,2,56,24);attribute(3,4,56,32);attribute(4,2,56,48);
  for(int a=0;a<5;a++)VertexAttribDivisor(a,0);
  BindBuffer(ARRAY,instances);for(int a=0;a<11;a++)attribute(5+a,4,sizeof(Instance),16*a);
  GenBuffers(1,&m.index);BindBuffer(ELEMENTS,m.index);
  BufferData(ELEMENTS,4*solid.n,solid.v,0x88e4);
  logline("STREET_COACH mesh=%u parts=%x triangles=%d",id,shells[id].available,solid.n/3);
}
static int drawType(U kind){
 int id=streetType(kind);
 if(!Cars06::mersey(kind))return id;
 int base=18+Cars06::model(kind);
 if(base!=id&&!cutAway(id)&&!cutAway(base))return base;
 if(!cars[id].vao)uploadModel(id);
 return id;
}
static void farMeshes();
static void init(){
 using namespace Render::GPU;
 for(auto& t:fleet)uploadModel(streetType(t.kind));
 if(cityFleet()){
  for(int i=0;i<Cars06::merseyModels;i++)uploadModel(18+i);
  if(Cars06::drawn)for(int i=Cars06::merseyModels;i<Cars06::merseyModels+Cars06::maxMade;i++)if(Cars06::known[i])uploadModel(18+i);
  for(int i=Cars06::merseyModels;i<Cars06::merseySlots;i++)Cells::prepare(18+i);
 }
 if(mapMode)farMeshes();
 BindVertexArray(0);BindBuffer(ARRAY,0);
}
} // Street

