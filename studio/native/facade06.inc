// Decorations are anchored to the original London rows. The same recipe
// also runs on retained cut spans and released parts in rest coordinates.
namespace Joinery06 {
enum Role { Plain, Window, Shop, Door, Stack, Pier, Pipe, Deck, Coping, Rail, Hedge, Curb, Ridge };
constexpr int limit=5731400;
static B* roles;
struct Block {V lo,hi;int deck;U frame,stone;};
static Block blocks[OWNER_MAX];
static U noise(U key){
 key^=key>>16;key*=0x7feb352d;key^=key>>15;key*=0x846ca68b;return key^(key>>16);
}
#include "london_frontages.inc"
static void index(){
 roles=make<B>(limit);
 constexpr U trim[]={0xefe6d4,0x2e4342,0xd8d2ba,0x46535d,0xf0ece1,0x39474e,0xe2d8c7,0x473b33};
 constexpr U stone[]={0xd6c3ab,0xb8b9ae,0xcab392,0xd8cdb9,0xaca89d};
 for(int id=0;id<OWNER_MAX;id++){
  auto& b=blocks[id];b.lo={1.e8f,1.e8f,1.e8f};b.hi=-b.lo;b.deck=-1;
  U seed=noise(id);b.frame=trim[seed%8];b.stone=stone[(seed>>9)%5];
 }
 int counts[Ridge+1]={};
 for(int i=0;i<limit;i++){
  const Box& src=boxes[i];U flags=src.flags,m=flags&255,id=src.group/100;
  V p=src.p,s=src.s;
  if(i>=4235047){
   if(m==8&&(flags&1024)&&s.y>.092f&&s.y<4.5f){roles[i]=Hedge;counts[Hedge]++;}
   continue;
  }
  if(i>=4143488||flags&(512|2048|8192|16384)||flags>>16)continue;
  float width=mx(s.x,s.z),depth=mn(s.x,s.z);
  if(!id||id>=OWNER_MAX){
   if(!id&&m==0&&s.y>.065f&&s.y<.32f&&p.y>=0&&p.y<.2f&&width>3&&depth<.42f){
    roles[i]=Curb;counts[Curb]++;
   }
   continue;
  }
  Block& block=blocks[id];
  if(m==0||m==3||m==5||flags&256){
   V lo=p-s*.5f,hi=p+s*.5f;
   block.lo={mn(block.lo.x,lo.x),mn(block.lo.y,lo.y),mn(block.lo.z,lo.z)};
   block.hi={mx(block.hi.x,hi.x),mx(block.hi.y,hi.y),mx(block.hi.z,hi.z)};
   if(m==0&&s.y>.12f&&s.y<.58f&&p.y>4.8f&&depth>2.95f&&width*depth>20&&
      (block.deck<0||boxes[block.deck].p.y<p.y))block.deck=i;
  }
  Role role=Plain;
  if(m==5&&width>.64f&&width<16.5f&&depth<.32f&&s.y>.56f&&s.y<5.2f)
   role=p.y<3.5f&&s.y>2.30f&&width>1.55f?Shop:Window;
  else if(m==6&&width>.68f&&width<1.72f&&depth<.185f&&s.y>1.90f&&s.y<2.95f&&p.y<3.f)role=Door;
  else if(m==4&&s.y>2.58f&&s.y<5.f&&width>.07f&&width<.195f&&depth>.066f)role=Pipe;
  else if(m==4&&s.y>.046f&&s.y<.094f&&depth<.16f&&width>3.6f&&width<19.f&&p.y>2.4f)role=Rail;
  else if((m==3||m==0)&&s.y>2.6f&&s.y<4.1f&&depth>.14f&&width<.54f&&width>.2f)role=Pier;
  else if((m==3||m==0)&&s.y>.41f&&s.y<1.6f&&width<1.15f&&depth>.30f&&p.y>6.f)role=Stack;
  else if((m==3||m==0)&&width>4.6f&&width<35&&depth>.18f&&depth<.89f&&s.y>.13f&&s.y<.45f&&p.y>2.8f)role=Coping;
  if(role!=Plain){roles[i]=role;counts[role]++;}
 }
 for(auto& b:blocks){
  if(b.deck<0||boxes[b.deck].p.y<b.hi.y-3.7f||tapers[b.deck])continue;
  roles[b.deck]=Deck;counts[Deck]++;
 }
 if(londonBase)London::fit();
 logline("JOINERY06 windows=%d shops=%d doors=%d piers=%d roofs=%d foliage=%d kerbs=%d",
  counts[Window],counts[Shop],counts[Door],counts[Pier],counts[Deck],counts[Hedge],counts[Curb]);
}
struct Fit {
 Draw model;V offset;bool across,clipped;float side;V x,y,z;
 void mount(float u,float v,float n,float w,float h,float depth,U colour,U material=4)const{
  V p=(across?V{u,v,n*side}:V{n*side,v,u})-offset;
  V half=(across?V{w,h,depth}:V{depth,h,w})*.5f;
  if(clipped){
   // Clip fittings to the surviving part of the original plane.
   auto clip=[](float& at,float& radius,float bound){
    float low=mx(-bound,at-radius),high=mn(bound,at+radius);
    at=(high+low)*.5f;radius=(high-low)*.5f;
    return radius>.002f;
   };
   if(!clip(p.y,half.y,model.h.y))return;
   if(across?!clip(p.x,half.x,model.h.x):!clip(p.z,half.z,model.h.z))return;
  }
  V pos=model.p+x*p.x+y*p.y+z*p.z;
  // Roofs pack the two taper ratios in the same word used by ordinary
  // boxes for shear. The cap already has the tapered span. Giving its
  // rectangular mesh those bits again would stretch it across the street.
  bool tapered=(model.mat&49152u)==49152u;
  U transform=tapered&&!(model.rgb&0x08000000u)?0u:model.mat&0xffff0000u;
  emit({pos,half,colour|(model.rgb&0x0b000000u),material|transform,model.yaw,model.tilt});
 }
};
static void dress(int row,const Draw& m,V rest,int role){
 V to=m.p-camera.eye;float sq=dot(to,to);
 if(sq>155*155||!inView(to,len(m.h)+.8f,sq))return;
 const Box& src=boxes[row];const auto& b=blocks[src.group/100];
 V s=src.s,p=src.p,mid=(b.lo+b.hi)*.5f;
 bool across=s.x>=s.z;
 float w=mx(s.x,s.z),h=s.y,d=mn(s.x,s.z),x=w*.5f,y=h*.5f,f=d*.5f;
 float side=(across?p.z>=mid.z:p.x>=mid.x)?1.f:-1.f;
 V shift=rest-p;
 bool clipped=m.h.x<.5f*s.x-.001f||m.h.y<y-.001f||m.h.z<.5f*s.z-.001f;
 if(clipped){
  if(role!=Window&&role!=Shop&&role!=Door)return;
  if((across?m.h.z+shift.z*side:m.h.x+shift.x*side)<f-.0015f)return;
 }
 float range=role==Deck||role==Ridge?149.f:role==Coping?108.f:role==Window||role==Shop?89.f:64.f;
 range*=.8f+.2f*(noise(row)&255)/255.f;
 if(sq>=range*range)return;
 bool near=sq<42*42,close=sq<22*22;
 Fit a{m,shift,across,clipped,side,{1,0,0},{0,1,0},{0,0,1}};
 if(m.yaw||m.tilt||m.rgb&0x08000000u){
  float c=cosf(m.yaw),sn=sinf(m.yaw),u=cosf(m.tilt),v=sinf(m.tilt);
  a.x={u*c,v,-u*sn};a.y={-v*c,u,v*sn};a.z={sn,0,c};
  if(m.rgb&0x08000000u){
   float pitch=(int(m.mat)>>16)/8192.f;
   V old=a.y;a.y=old*cosf(pitch)+a.z*sinf(pitch);a.z=a.z*cosf(pitch)-old*sinf(pitch);
  }
 }
 float outside=across?mn(ab(p.z-b.hi.z),ab(p.z-b.lo.z)):mn(ab(p.x-b.hi.x),ab(p.x-b.lo.x));
 U rail=0x363e40,trim=b.frame,stone=b.stone;
 const auto& plot=London::plots[London::slot(src.group/100)];
 if(role==Window||role==Shop){
  bool shop=role==Shop,steel=b.hi.y-b.lo.y>20.f||w>3.7f;
  if(steel)trim=(noise(src.group/100)&1)?0x43535c:0xc3c2b5;
  if(shop)trim=0x303c42;
  // Deep jambs and stepped sill. Leave the actual view inside the pane.
  float lip=shop?.182f:steel?.135f:.167f,depth=mx(.036f,lip-f+.032f);
  for(int j=-1;j<=1;j+=2)a.mount(j*(x-.036f),0,f+depth*.46f,.074f,h,depth,trim);
  a.mount(0,y-.034f,f+.5f*depth,w,.07f,depth,trim);
  a.mount(0,-y+.018f,lip-.026f,w,.09f,.192f,shop?rail:stone,shop?4:0);
  if(!near)return;
  a.mount(0,-y+.068f,lip+.018f,w,.028f,.144f,trim);
  a.mount(0,y-.011f,lip+.042f,w,.053f,.105f,shop?rail:stone,shop?4:0);
  int panes=int(mx(1.f,fl(.47f*w+.5f)));
  bool sash=w/panes<1.62f&&h>1.22f&&h<2.32f;
  for(int j=1;j<panes;j++)a.mount(w*j/panes-x,0,f+.044f,.046f,h,.104f,trim);
  U style=m.rgb>>28;
  if(style){
   // Heavy meeting rails project beyond the glazing. Fine glazing bars
   // remain in the pane shader so long elevations do not create thousands
   // of subpixel boxes. The same layout is kept when the pane is broken.
   if(style==1||style==5)a.mount(0,0,f+.047f,w,.066f,.097f,trim);
   if(style==2||style==6)a.mount(0,y*.46f,f+.042f,w,.065f,.093f,trim);
   if(style==3)for(int j=-1;j<=1;j+=2)a.mount(0,j*y*.73f,f+.028f,w,.047f,.068f,trim);
   if(panes<=3&&(style==5||style==6||style==7))for(int j=0;j<panes;j++)
    a.mount(w*(j+(style==7?.32f:.5f))/panes-x,0,f+.038f,.067f,h,.083f,trim);
  }else if(sash||h>1.72f)a.mount(0,y*(sash?.026f:.33f),f+.041f,w,sash?.059f:.042f,.092f,trim);
  if(!steel&&!shop&&h>1.21f&&close&&(!style||style==2||style==5)){
   int n=int(clamp(w/.179f,5,19));
   for(int k=0;k<n;k++){
    U brick=(k==n/2)?stone:(k&1)?0x94593d:0xa26849;
    if(style&&k!=n/2)brick=London::tint(plot.clay,(k&1)?-21:-12);
    a.mount(-x+(k+.5f)*w/n,y+.085f,lip-.006f,w/n-.009f,k==n/2?.204f:.158f,.122f,brick,0);
   }
  }
  if(shop){
   a.mount(0,-y+.158f,f+.022f,w,.19f,.05f,rail);
   a.mount(0,y-.118f,lip+.072f,w,.16f,.205f,trim);
   for(int j=0;j<=panes;j++){
    float u=w*(j+.5f)/(panes+1)-x;
    a.mount(u,y-.217f,lip+.109f,.157f,.043f,.104f,0xf4d49c,32775);
   }
   if(close&&!clipped)for(int j=0;j<8;j++)a.mount(0,y-.33f-j*.052f,-f-.036f,w-.16f,.023f,.06f,0xb9b4a3);
  }
 }else if(role==Ridge){
  // The cap is attached to the real, tapered last row. No span is
  // emitted across a cut. Steel, lead and clay caps follow roof choice.
  U bits=tapers[row];
  float span=w*((bits>>(across?16:24))&255)/255.f;
  if(span<2.35f)return;
  U cap=plot.seed%3?London::tint(plot.roof,19):0x924f36;
  float crown=.104f+.027f*(plot.seed%5);
  a.mount(0,y+crown*.5f-.01f,0,span,crown,.32f,cap,0);
  a.mount(0,y+crown+.02f,0,span,.069f,.184f,London::tint(cap,9),0);
  if(plot.seed%4==1)for(int j=-1;j<=1;j+=2){
   float u=(span*.5f-.16f)*j;
   a.mount(u,y+crown+.12f,0,.214f,.218f,.21f,cap,0);
   a.mount(u,y+crown+.30f,0,.112f,.165f,.12f,cap,0);
  }
  if(near)for(float u=-span*.5f+.39f;u<span*.5f-.06f;u+=.455f)
   a.mount(u,y+crown+.023f,0,.029f,.089f,.203f,London::tint(cap,-17),0);
 }else if(role==Deck){
  // Folded metal flashing and low ventilators on the topmost flat slab.
  for(int j=-1;j<=1;j+=2){
   a.mount(j*(x-.078f),y+.075f,0,.156f,.15f,d,rail);
   a.mount(0,y+.075f,j*(f-.078f),w,.15f,.156f,rail);
  }
  if(w<5||d<3.5f)return;
  if(plot.finish&&plot.ridge<0){
   float lift=.18f+.104f*((plot.seed>>18)%6);
   for(int j=-1;j<=1;j+=2){
    a.mount(j*(x-.127f),y+lift*.5f,0,.223f,lift,d-.046f,plot.clay,3);
    a.mount(j*(x-.127f),y+lift+.042f,0,.268f,.084f,d,stone,0);
    a.mount(0,y+lift*.5f,j*(f-.127f),w-.478f,lift,.223f,plot.clay,3);
    a.mount(0,y+lift+.042f,j*(f-.127f),w-.53f,.084f,.268f,stone,0);
   }
  }
  int units=plot.finish?plot.units:(w>13?3:1);
  for(int i=0;i<units;i++){
   float u=-x+1.54f+i*1.55f,n=f-1.15f;
   if(plot.finish){
    u=(plot.corner&1?-1:1)*(x-1.58f-i*1.55f);
    n=(plot.corner&2?-1:1)*(f-1.55f);
    if(plot.seed%3==2){
     // Individual raised, lead-framed rooflights on a low upstand.
     a.mount(u,y+.108f,n,1.355f,.216f,1.18f,rail);
     a.mount(u,y+.245f,n,1.44f,.079f,1.252f,0xacb0ab);
     a.mount(u,y+.3f,n,1.27f,.051f,1.098f,0x405f70);
     for(int j=-1;j<=1;j++)a.mount(u+.324f*j,y+.337f,n,.032f,.029f,1.163f,rail);
     continue;
    }
   }
   a.mount(u,y+.07f,n,1.35f,.14f,1.03f,0x434f54);
   a.mount(u,y+.255f,n,1.26f,.304f,.93f,0xa8acab);
   a.mount(u,y+.425f,n,1.33f,.053f,.97f,0xccccc2);
   for(int l=-1;l<=1;l++)a.mount(u,y+.26f+.075f*l,n+.47f,1.08f,.038f,.025f,0x3c4745);
   a.mount(u,y+.464f,n,.707f,.03f,.376f,0x394247,7);
   if(near)for(int j=-5;j<=5;j++)a.mount(u+.062f*j,y+.489f,n,.018f,.032f,.352f,0x939899);
  }
 }else if(role==Coping&&outside<.76f){
  a.mount(0,y-.029f,f+.035f,w,.074f,.123f,stone,0);
  a.mount(0,-y+.016f,f+.03f,w,.064f,.087f,rail);
  if(near)for(float k=-x+.23f;k<x;k+=1.47f)a.mount(k,-y+.04f,f+.068f,.045f,.114f,.089f,trim);
 }else if(role==Stack&&p.y>b.hi.y-1.7f){
  a.mount(0,y-.036f,0,w+.107f,.109f,d+.107f,stone,0);
  a.mount(0,y+.057f,0,w*.75f,.092f,d*.75f,0x464340,0);
 }else if(role==Door){
  for(int j=-1;j<=1;j+=2){
   a.mount(j*(x-.038f),0,f+.019f,.074f,h,.078f,trim,6);
   for(int k=-1;k<=1;k+=2){
    a.mount(j*.23f*w,k*.24f*h,f+.014f,.39f*w,.384f*h,.032f,trim,6);
    a.mount(j*.23f*w,k*.24f*h,f+.029f,.33f*w,.34f*h,.028f,src.rgb,6);
   }
  }
  a.mount(0,y-.028f,f+.08f,w,.109f,.22f,stone,0);
  a.mount(0,-.19f,f+.05f,.329f,.076f,.025f,0xb09554);
  a.mount(x-.143f,-.042f,f+.088f,.153f,.035f,.081f,0xc5a665);
 }else if(role==Pier&&outside<.69f){
  a.mount(0,y-.113f,f+.036f,w,.15f,.115f,stone,0);
  a.mount(0,-y+.158f,f+.038f,w,.28f,.104f,stone,0);
  if(near)a.mount(0,y-.215f,f+.011f,w,.027f,.092f,rail);
 }else if(role==Pipe&&outside<.96f){
  for(int j=-1;j<=1;j+=2)a.mount(0,y*.61f*j,0,w+.043f,.049f,d+.041f,0x707273);
  a.mount(0,y-.067f,0,w+.027f,.12f,d+.031f,rail);
 }else if(role==Rail&&outside<.92f){
  a.mount(0,y+.013f,0,w,.027f,d+.021f,0x667778);
  if(near)for(float k=-x+.094f;k<x;k+=1.1f)a.mount(k,-.078f,0,.052f,.18f,.054f,rail);
 }else if(role==Curb&&near){
  for(float k=-x+.81f;k<x;k+=.91f)a.mount(k,y+.001f,0,.012f,.006f,d,0x615c53,0);
 }
}
static void fragments(int row,V rest,const Draw& m){
 if(!roles||row>=limit||!roles[row]||roles[row]==Hedge||(m.rgb&0x04000000u))return;
 dress(row,m,rest,roles[row]);
}
static void statics(){
 if(mapMode)for(int i=0;i<Phys::boughN;i++)Terrain::streetLeaves(Phys::boughRow[i],visible[Phys::boughs[i]]);
 static Terrain::LeafRow* leafy;static int leafyN;if(!leafy)leafy=make<Terrain::LeafRow>(MAX_DRAW);leafyN=0;
 if(mapMode){leafyN=leafRows06(leafy,MAX_DRAW);if(leafyN)Terrain::streetLeaves(leafy,leafyN);return;}
 nearStatics06([](int row,int i){
  bool planted=streetMode&&row>=streetFirst;
  #ifdef LONDON_BOROUGHS
  planted|=!streetMode&&row>=londonBase&&row-londonBase<londonRows;
  #endif
  if(planted&&i<MAX_DRAW&&(boxes[row].flags&255)==8){Terrain::streetLeaves(row,visible[i]);return;}
  if(!roles||row>=limit||!roles[row]||i>=MAX_DRAW)return;
  if(roles[row]==Hedge)Terrain::streetLeaves(row,visible[i]);
  else dress(row,visible[i],boxes[row].p,roles[row]);
 },[](int row){return (boxes[row].flags&255)==8||(roles&&row<limit&&roles[row]);});
}
}
