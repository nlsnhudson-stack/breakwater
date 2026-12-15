// London's outer pasture terraces. The coordinates are on the outside
// edges of existing carriageways, looking away from the urban fringe.
namespace LondonFields {
struct Holding {int x,z,turn,run;const char* name;};
static constexpr Holding farms[]={
 {1151,-3186,0,460,"CHALK FARM"},{317,-3240,0,390,"HOLT END"},
 {-1069,-3390,0,460,"BECK FARM"},{-2000,-3216,0,340,"MANOR FOLD"},
 {2896,-1441,1,440,"PERRY FARM"},{2718,-3033,0,310,"MOSS END"},
 {-2692,2055,2,480,"MILL FARM"},{-3640,-1994,3,440,"ASH FOLD"},
 {3431,-2167,1,500,"EAST DEAN"},{-3558,1651,3,380,"HAZEL FARM"},
 {-1520,-3227,0,490,"OAK END"},{2981,-2991,0,440,"WILLOW FARM"},
 {-2243,-3151,0,480,"CHURCH FARM"},{-3235,-2309,0,400,"HILL END"},
 {3248,1475,1,280,"HIGH BANK"},{-26,-3123,0,380,"MEADOW FARM"}
};
struct View {const char* name;V eye,aim;};
static constexpr View views[]={
 {"farm-north",{-1572,86,-3562},{-1519,5,-3716}},
 {"farm-fold",{-1069,3.4f,-3836},{-1080,2.6f,-3854}},
 {"farm-east",{3187,104,-1516},{3329,2,-1441}},
 {"farm-west",{-1158,82,-3717},{-1069,1,-3850}}
};
constexpr int count=sizeof(farms)/sizeof(*farms),width=330,depthCells=730;
struct Bed {float l,r,t,b,y;};
struct Plot {
 float turnoff,entry,edge[117]; F f;int id,run,used;Bed turf[64];B* mask;
 // 1 protected, 2 cultivated. Use metre cells for clearance only.
 // Geometry splits on the original, fractional terrain edges.
 B& at(int x,int z){return mask[width*(z+32)+x+width/2];}
 void mark(float x,float z,float w,float d,B what){
  int l=fl(mx(-width/2,x-w)),r=fl(mn(width/2-1,x+w));
  int t=fl(mx(-32,z-d)),b=fl(mn(depthCells-1,z+d));
  if(l>r)return;
  for(int j=t;j<=b;j++)memset(&at(l,j),what,r-l+1);
 }
 bool free(float x,float z,float w,float d){
  if(x-w< -width/2||x+w>=width/2||z-d< -32||z+d>=depthCells)return false;
  for(int j=fl(z-d);j<=fl(z+d);j++)for(int i=fl(x-w);i<=fl(x+w);i++)if(at(i,j)==1)return false;
  return true;
 }
 float height(float x,float z)const{
  for(int k=0;k<used;k++){
   auto b=turf[k];
   if(x>=b.l-.0006f&&x<=b.r+.0006f&&z>=b.t-.0006f&&z<=b.b+.0006f)return b.y;
  }
  return -100;
 }
 F owner(int part)const{return f.owner(94000+id*32+part);}
 void init(int i){
  for(float& v:edge)v=-100;
  auto h=farms[i];id=i;run=h.run;used=0;
  f=F{{h.x+.5f,0,h.z+.5f},1,0,0,0}.sub(0,0,0,h.turn);
  mask=make<B>(width*(depthCells+32));
 }
 void record(const Box& row,V size,bool meadow){
  V d=row.p-f.o;
  float x=f.dx*d.x+f.dz*d.z,z=f.dz*d.x-f.dx*d.z;
  float w=f.dx?size.x:size.z,t=f.dx?size.z:size.x;
  if(ab(x)>width/2+w+12||z+t< -32||z-t>depthCells+12)return;
  if(!row.group&&(row.flags&255)==2&&row.p.y+size.y<.31f){
   if(z-t<45&&z+t> -25){
    float shear=(int(row.flags)>>16)/4096.f;
    for(int j=-58;j<=58;j++){
     if(ab(j-x)>w)continue;
     for(float k=mn(44,z+t);k>=mx(-24,z-t);k-=.24f){
      V p=f.at(j,0,k)-row.p;
      if(shear>=2)p.x-=(shear-4)*p.z;else p.z-=shear*p.x;
      if(ab(p.x)<=row.s.x*.5f&&ab(p.z)<=row.s.z*.5f){edge[j+58]=mx(edge[j+58],k);break;}
     }
    }
   }
   if(z-t>45)mark(x,z,w+3,t+3,1);
   return;
  }
  if(meadow){
   if(used==64)fail("Field terraces");
   turf[used++]={x-w,x+w,z-t,z+t,row.p.y+size.y};
  }else{
   float gap=row.group&&!(row.flags&2048)?3.f:.47f;
   mark(x,z,w+gap,t+gap,1);
  }
 }
 float line(float z)const{
  float t=clamp((z-26)/132,0,1);
  float u=clamp((z-50)/(run-90),0,1);
  return turnoff*(1-t*t*(3-2*t))+4.65f*sinf(6.283185f*u)*sinf(3.141593f*u);
 }
 bool available(){
  if(!free(0,run,27,23))return false;
  float level=height(0,run);
  if(level<0||level>9)return false;
  for(int j=-1;j<=1;j+=2)for(int i=-1;i<=1;i+=2)
   if(ab(height(i*27,run+j*23)-level)>.002f)return false;
  for(int k=0;k<=116;k++){
   turnoff=(k%2?-1:1)*float((k+1)/2);
   entry=edge[int(turnoff)+58];
   if(entry< -20||entry>35)continue;
   bool clear=true;
   for(int j=fl(entry);j<run+146;j++){
    float x=line(j);
    if(!free(x,j,2.11f,.54f)||height(x,j)<-.01f){clear=false;break;}
   }
   if(clear)return true;
  }
  return false;
 }
};
static void straw(F f,int layers,int seed){
 for(int i=0;i<layers;i++){
  float h=i*.746f;
  f.b(0,h,0,1.877f,.746f,1.057f,tint(0xc8a454,int(hash(i+seed)%27)-9),wood);
  for(int j=-1;j<=1;j+=2)f.b(j*.51f,h,0,.051f,.761f,1.089f,0x886336,wood);
 }
}





static void bootPorch(F lot,int owner,int seed){
 auto a=MerseyKit::plot(MerseyKit::Farmhouse,owner,true);
 float r=a.half();
 F house=lot.owner(owner).sub(0,0,a.setback());
 U stonework=seed%3==1?0xb5a483:seed%3?0x9b9383:0x877f72;
 U gloss=seed%3==1?0x3a5044:seed%3?0x39485b:0x633439;
 for(int side=-1;side<=1;side+=2){
  F upper=house.owner(owner,1).sub(side*r,storey,0);
  for(int k=0;k<6;k++){
   float w=k%2?.31f:.46f;
   upper.b(-side*w*.5f,.032f+.455f*k,-.044f,w,.411f,.108f,tint(stonework,18+k),brick);
   upper.b(.041f*side,.032f+.455f*k,w*.5f,.109f,.411f,w,tint(stonework,15+k),brick);
  }
 }
 F p=house.sub(r-1.256f,0,0);
 p.b(0,-.146f,-1.038f,2.207f,.161f,2.084f,0x918773);
 for(int side=-1;side<=1;side+=2){
  float x=side*.959f;
  for(int i=0;i<4;i++){
   float split=.72f+.38f*(i%2);
   p.b(x,.213f*i,-split*.5f,.267f,.214f,split,tint(stonework,i*5),brick);
   p.b(x,.213f*i,-.5f*(split+1.99f),.262f,.214f,1.99f-split,tint(stonework,17-i*7),brick);
  }
  p.b(x,.847f,-.997f,.318f,.109f,2.063f,stone);
  for(int j=0;j<3;j++)p.b(x,.951f,-.15f-.854f*j,.139f,1.512f,.14f,gloss,wood);
  if(seed%3)for(int j=0;j<2;j++){
   p.b(x,.955f,-.577f-.854f*j,.038f,1.429f,.72f,glass,pane);
   p.b(x,1.82f,-.577f-.854f*j,.069f,.059f,.763f,gloss,wood);
  }
  p.b(x,2.384f,-.99f,.196f,.133f,2.161f,gloss,wood);
  p.b(side*1.173f,2.441f,-1.108f,.113f,.103f,2.312f,iron,metal);
 }
 p.b(0,2.387f,-1.906f,2.083f,.128f,.191f,gloss,wood);
 slope(p,0,2.495f,-1.114f,2.375f,.649f,2.361f,.11f,2.361f,slate);
 slope(p,0,2.497f,-2.306f,2.201f,.59f,.088f,.061f,.088f,stonework,brick);
 p.b(0,3.122f,-1.122f,.181f,.106f,2.444f,0x915639,brick);
 p.b(0,2.497f,-2.361f,2.241f,.082f,.095f,gloss,wood);
 p.b(0,2.572f,-2.379f,.115f,.523f,.111f,gloss,wood);
 // Coir mat, boot scraper and a pair of wellies clear of the central path.
 p.b(0,.018f,-1.203f,.91f,.021f,.554f,0x956c3f,wood);
 for(int j=0;j<2;j++){
  float z=-1.31f-.229f*j;
  p.b(.679f,.015f,z,.295f,.129f,.14f,iron,metal);
  p.b(.727f,.142f,z,.159f,.247f,.141f,0x47533b,wood);
  p.b(.727f,.382f,z,.168f,.055f,.157f,ink,wood);
  p.b(-.704f,-.041f,-2.119f-j*.343f,.047f,.224f,.048f,iron,metal);
 }
 p.b(-.704f,.165f,-2.29f,.055f,.054f,.429f,iron,metal);
}

// A low three-bay shippon facing into the fold. Clear centre bay, open
// stock pen and dairy or fodder store. The third owner in each holding carries the shippon.
static void shippon(F base,int seed){
 int id=94002+32*seed;
 F f=base.owner(id);
 U wall=seed%4==1?0x96593f:seed%4==2?0xb4a389:seed%4==3?0x8b877b:0x968672;
 U paint=seed%3==0?0x45533f:seed%3==1?0x51433b:0x46565d;
 float eaves=2.74f+.094f*(seed%4);
 // Foundation, flags and drainage channel across the apron.
 f.b(0,-.18f,2.47f,10.51f,.254f,5.421f,0x857d71);
 for(int k=-4;k<=4;k++)f.b(k*1.15f,-.087f,-1.36f,1.147f,.143f,2.29f,tint(0x988f7d,int(hash(k+43*seed)%15)-8));
 f.b(0,.054f,-.432f,9.93f,.012f,.218f,iron,metal);
 for(int i=-34;i<=34;i++)f.b(.143f*i,.066f,-.432f,.049f,.009f,.211f,steel,metal);
 f.b(0,.07f,4.925f,10.37f,eaves-.07f,.367f,wall,brick);
 for(int s=-1;s<=1;s+=2){
  f.b(s*5,.07f,2.424f,.354f,eaves-.07f,4.978f,wall,brick|post);
  // Alternating quoins on the door jambs and open ventilators.
  for(int j=0;j<8;j++)for(int i=0;i<2;i++){
   float x=i?5:1.696f;
   f.b(s*x,.07f+j*(eaves-.07f)/8,.121f,j%2?.491f:.392f,(eaves-.07f)/8+.001f,
       j%2?.396f:.535f,tint(wall,int(hash(seed+i*11+j*29)%33)-10),brick|post);
  }
  for(int j=0;j<4;j++)f.b(s*5.18f,eaves-.584f,.973f+.89f*j,.071f,.347f,.112f,0x302f2c,metal);
  f.b(1.696f*s,.07f,3.107f,.156f,eaves-.07f,.17f,walnut,wood|post);
  for(int k=0;k<3;k++)f.b(1.696f*s,.349f+.363f*k,2.429f,.099f,.117f,4.536f,oak,wood);
  f.b(s*1.696f,eaves-.194f,2.522f,.224f,.215f,5.243f,walnut,wood);
 }
 f.b(0,eaves-.211f,.128f,10.47f,.217f,.417f,walnut,wood);
 // The name is picked out in cream on the fold-facing lintel.
 const char* name=farms[seed].name;
 F board=f.sub(0,eaves-.338f,-.126f);
 board.b(0,0,0,2.89f,.342f,.098f,paint,wood);
 board.text(name,0,.071f,-.059f,.184f,cream,.854f,wood);
 for(int s=-1;s<=1;s+=2)board.b(1.35f*s,.146f,-.056f,.033f,.034f,.023f,brass,metal);
 // Hollow gable under the ridge. Lay overlapping courses of Welsh slate.
 F roof=base.owner(id,1).sub(0,eaves,2.5f);
 for(int i=0;i<8;i++){
  float d=5.79f-.693f*i;
  for(int s=-1;s<=1;s+=2){
   slope(roof,0,.184f*i,s*(d-.861f)*.5f,10.83f,.186f,.861f,10.83f,.175f,tint(slate,(i+seed)%4*4));
   slope(roof,s*5,.184f*i,0,.357f,.185f,d-.45f,.357f,mx(.137f,d-1.143f),wall,brick);
  }
 }
 roof.b(0,1.467f,0,10.904f,.117f,.307f,seed%2?0x795340:0x615a52,brick);
 roof.b(0,-.083f,-.387f,10.84f,.134f,.134f,iron,metal);
 f.b(5.135f,1.06f,-.38f,.118f,eaves-1.031f,.125f,iron,metal);
 F butt=f.sub(5.155f,0,-.791f);
 butt.b(0,.055f,0,.762f,1.024f,.766f,paint,metal);
 for(int j=0;j<3;j++)butt.b(0,.168f+.409f*j,0,.798f,.067f,.795f,iron,metal);
 butt.b(0,1.076f,0,.718f,.019f,.722f,0x61797e,pane);
 int hand=seed%2?1:-1;
 F pen=f.sub(3.338f*hand,.074f,0);
 for(int i=-1;i<=1;i++)pen.b(i*1.46f,0,.082f,.121f,1.31f,.128f,paint,wood);
 for(int i=0;i<4;i++)pen.b(0,.142f+.319f*i,.039f,2.96f,.127f,.101f,paint,wood);
 for(int k=0;k<5;k++)pen.b(0,0,.754f+.624f*k,2.937f,.085f,.609f,tint(0xb89b58,int(hash(seed+k)%27)-9),wood);
 pen.b(0,.081f,4.181f,2.84f,.82f,.95f,oak,wood);
 pen.b(0,.891f,4.181f,2.77f,.339f,.892f,0xb9a057,wood);
 for(int i=-6;i<=6;i++)pen.b(i*.215f,.72f,3.741f,.062f,.728f,.062f,steel,metal);
 F store=f.sub(-3.338f*hand,.074f,0);
 if(seed%3==1){
  for(int j=0;j<3;j++)straw(store.sub(0,0,1.592f+1.093f*j),1+(j+seed)%3,j);
 }else{
  // Glazed stoneware sink with a slatted draining board and brass tap.
  for(int j=-1;j<=1;j+=2)for(int k=-1;k<=1;k+=2)
   store.b(j*1.136f,0,4.163f+k*.327f,.115f,.716f,.137f,walnut,wood);
  store.b(0,.695f,4.163f,2.548f,.092f,.948f,oak,wood);
  store.b(-.57f,.784f,4.163f,1.114f,.093f,.858f,cream);
  for(int j=-1;j<=1;j+=2){
   store.b(-.57f+j*.523f,.876f,4.163f,.076f,.213f,.864f,cream);
   store.b(-.57f,.876f,4.163f+j*.397f,1.083f,.213f,.074f,cream);
  }
  for(int k=0;k<8;k++)store.b(.134f+.142f*k,.786f,4.163f,.107f,.051f,.875f,steel,metal);
  store.b(-.57f,1.08f,4.57f,.065f,.271f,.069f,brass,metal);
  store.b(-.57f,1.306f,4.447f,.07f,.068f,.312f,brass,metal);
  store.b(0,1.815f,4.532f,2.99f,.084f,.48f,oak,wood);
  for(int j=-2;j<=2;j++){
   store.b(j*.5f,1.898f,4.471f,.314f,.269f,.318f,steel,metal);
   store.b(j*.5f,2.165f,4.471f,.347f,.037f,.348f,iron,metal);
  }
 }
 // A loft over the pen is open to the ridge. Overlapping timber joists
 // seat on the inner and outer walls, leaving the full central bay open.
 if(seed%3!=2){
  pen.b(-1.624f*hand,1.906f,2.429f,.154f,.134f,4.826f,walnut,wood);
  for(int i=0;i<4;i++)pen.b(0,2.035f,.531f+1.27f*i,3.358f,.149f,.158f,walnut,wood);
  for(int i=-6;i<=6;i++)pen.b(.246f*i,2.181f,2.543f,.244f,.076f,4.404f,tint(oak,i*2),wood);
  for(int i=0;i<2;i++){
   F hay=pen.sub(0,2.252f,1.587f+1.461f*i);
   straw(hay,1,seed+i);
  }
 }
 // Harness pegs and long-handled yard tools sit beside the opening.
 F tools=f.sub(1.257f*hand,.074f,3.192f);
 tools.b(.186f*hand,1.122f,0,.469f,.137f,1.388f,oak,wood);
 for(int i=-1;i<=1;i++){
  F spade=tools.sub(0,0,.384f*i);
  spade.b(0,0,0,.063f,.312f,.221f,steel,metal);
  spade.b(0,.293f,0,.047f,1.139f+.071f*i,.047f,oak,wood);
  spade.b(0,1.403f+.071f*i,0,.059f,.061f,.205f,paint,wood);
  spade.b(.016f*hand,1.148f,0,.176f,.039f,.073f,iron,metal);
 }
 // Slatted half-door parked back against the return wall.
 for(int k=0;k<10;k++)store.b(-1.391f*hand,0,.254f+.153f*k,.068f,1.372f,.15f,paint,wood);
 for(int j=0;j<2;j++)store.b(-1.344f*hand,.19f+.912f*j,.943f,.046f,.093f,1.596f,iron,metal);
 f.b(0,eaves-.108f,2.418f,3.49f,.177f,.207f,walnut,wood);
 f.b(0,eaves-.252f,2.418f,.873f,.146f,.231f,cream,lamp);
}



// Split both the furrows and the dry stone work at real turf boundaries.
// A stone never spans a change in ground level.
template<class Emit>static void sections(Plot& p,bool across,float fixed,float from,float to,Emit emit){
 for(int i=0;i<p.used;i++){
  Bed q=p.turf[i];
  if(fixed<(across?q.t:q.l)||fixed>=(across?q.b:q.r))continue;
  float a=mx(from,across?q.l:q.t),b=mn(to,across?q.r:q.b);
  if(b-a>.025f)emit(a,b,q.y);
 }
}
static void dyke(Plot& p,F f,bool across,float fixed,float from,float to,U seed,bool hedge){
 sections(p,across,fixed,from,to,[&](float a,float b,float y){
  auto piece=[&](float l,float r,float base,float height,float width,U rgb,U mat){
   float c=(l+r)*.5f,w=r-l+.003f;
   f.b(across?c:fixed,y+base,across?fixed:c,across?w:width,height,across?width:w,rgb,mat);
  };
  int n=1+fl((b-a)/(hedge?3.21f:2.23f));
  for(int j=0;j<n;j++){
   float l=a+(b-a)*j/n,r=a+(b-a)*(j+1)/n,c=(l+r)*.5f,h=(r-l)*.5f;
   if(!p.free(across?c:fixed,across?fixed:c,across?h:.66f,across?.66f:h))continue;
   U g=hash(seed+j*819);
   if(hedge){
    piece(l,r,-.081f,.34f,.96f,0x655636,1);
    piece(l,r,.246f,.762f+.029f*(g%18),1.163f,tint(0x526938,int((g>>5)%35)-15),leaf);
   }else{
    // Broken joints, inward batter, occasional through stone and copes.
    for(int k=0;k<3;k++){
     float split=l+(r-l)*(.27f+.006f*(hash(g+k)%76));
     float width=.68f-.103f*k;
     U col=tint(seed%2?0x918678:0x908c80,int(hash(g+k*5)%36)-18);
     piece(l,split,-.086f+k*.305f,.307f,width,col,brick);
     piece(split,r,-.086f+k*.305f,.307f,k==2&&g%4==0?.661f:width-.026f,tint(col,15),brick);
    }
    for(int k=0;k<5;k++){
     U v=hash(g+k*31);
     piece(l+(r-l)*k/5,l+(r-l)*(k+1)/5,.827f,.218f+.012f*(v%9),.504f,tint(0xa49a85,int(v%29)-14),brick);
    }
   }
  }
 });
}
static void gateway(F f,U seed){
 U colour=seed%3?0x8a9b99:0x425744;
 for(int i=-1;i<=1;i+=2){
  f.b(0,-.103f,i*2.48f,.372f,1.686f,.381f,0x837968,brick);
  f.b(0,1.581f,i*2.48f,.407f,.096f,.413f,stone);
  for(int k=0;k<2;k++)f.b(0,.328f+.817f*k,i*2.322f,.134f,.113f,.213f,iron,metal);
 }
 // The leaf is swung back along the headland. Keep the opening usable.
 for(int k=0;k<3;k++)f.b(2.19f*k,.161f,-2.212f,.098f,1.11f,.096f,colour,metal);
 for(int j=0;j<5;j++)f.b(2.194f,.183f+.245f*j,-2.212f,4.413f,.084f,.082f,colour,metal);
 for(int k=0;k<2;k++)f.b(2.13f*k+.24f,.153f,-2.248f,.419f,.16f,.092f,iron,metal);
}
// Each field has its own shallow headland, gate and crop. Leave room for
// the old trees and keep an unplanted strip alongside the drystone wall.
static void field(Plot& p,int side,int serial,float start,float stop){
 int index=serial*2+(side>0);
 U seed=hash(1657*p.id+73*index+876);
 int crop=(index+p.id)%4;
 float inner=(start<152?mx(14,ab(p.turnoff)+8):13)+seed%9;
 float outer=mn(p.id==5||p.id==11?121.f:157.f,inner+87+((seed>>9)%58));
 float l=side>0?inner:-outer,r=side>0?outer:-inner;
 float gate=0,y=0;
 for(float z=start+16;z<stop-9;z+=3){
  y=p.height(0,z);
  if(y<0||ab(p.height(side*(inner+7),z)-y)>.001f||ab(p.height(side*inner,z-3)-y)>.001f||
     ab(p.height(side*inner,z+3)-y)>.001f||!p.free(side*(inner*.5f+3),z,inner*.5f+3,3))continue;
  if(ab(p.height(p.line(z),z)-y)>.001f)continue;gate=z;break;
 }
 if(!gate)return;
 F f=p.owner(4+index);
 dyke(p,f,true,start,l,r,seed,seed%3!=0);
 dyke(p,f,true,stop,l,r,seed+99,seed%3==0);
 dyke(p,f,false,side*outer,start,stop,seed+77,seed%2);
 dyke(p,f,false,side*inner,start,gate-2.47f,seed+13,false);
 dyke(p,f,false,side*inner,gate+2.47f,stop,seed+13,false);
 gateway(f.sub(side*inner,y,gate,side>0?0:2),seed);
 float approach=serial==2?0:p.line(gate);
 float span=ab(side*inner-approach);
 for(int i=-1;i<=1;i+=2)
  p.f.b(approach+side*(span+6)*.5f,y-.074f,gate+i*.868f,span+6,.132f,.415f,0x998461,1);
 constexpr U soils[]={0xac9759,0x899c54,0x8c6f49,0xb19d62};
 constexpr U plants[]={0xc5ac57,0x778e41,0x839449,0xb39a50};
 int bands=1+fl((r-l-3)/2.67f);
 float w=(r-l-3)/bands;
 for(int i=0;i<bands;i++){
  float x=l+1.5f+(i+.5f)*w;
  U v=hash(seed+123*i);
  float a=start+2.2f+.94f*sinf(.125f*i+p.id),b=stop-2.5f-1.27f*sinf(.153f*i+index);
  sections(p,false,x,a,b,[&](float z,float end,float base){
   // Preserve thin gaps only at existing objects, not at every tile edge.
   auto row=[&](float lo,float hi){
    if(hi-lo<.14f)return;
    p.f.b(x,base-.074f,(lo+hi)*.5f,w+.002f,.108f,hi-lo,tint(soils[crop],int(v%7)-3),1);
    if(crop==1||hi-lo<4||ab(x)<inner+6)return;
    float h=crop==2?.226f:crop==0?.491f:.054f;
    p.f.b(x,base+.032f,(lo+hi)*.5f,w*(crop==0?.86f:crop==2?.58f:.33f),h+.003f*(v%12),hi-lo-2.84f,
          tint(plants[crop],int(v%19)-9),crop==3?1:leaf);
   };
   float from=z;
   for(float t=z;t<end;t+=2){
    if(!p.free(x,t+1,w*.5f+.25f,1.05f)){row(from,t);from=t+2;}
   }
   row(from,end);
  });
 }
 if(crop==3)for(int k=0;k<9;k++){
  float x=(l+r)*.5f+(r-l)*.32f*sinf(k*2.66f),z=(start+stop)*.5f+(stop-start)*.32f*cosf(k*1.73f);
  float base=p.height(x,z);
  if(base>=0&&p.free(x,z,3,3)&&ab(p.height(x-1,z-1)-base)<.001f&&ab(p.height(x+1,z+1)-base)<.001f)
   straw(f.sub(x,base+.029f,z,k%2),1,k);
 }
}

// The milk stand is just off the lane so the lorry can collect from
// either gate. Stagger the stonework and cap it with two heavy flags.
static void churnStand(F f,int seed){
 for(int layer=0;layer<3;layer++){
  float seam=layer%2?.31f:-.27f;
  for(int s=-1;s<=1;s+=2){
   float end=s*1.23f;
   f.b((seam+end)*.5f,.217f*layer,0,ab(seam-end),.218f,.863f,
       tint(0x928777,int(hash(seed+layer*17+s)%32)-14),brick);
  }
 }
 for(int s=-1;s<=1;s+=2)f.b(s*.646f,.651f,0,1.289f,.105f,.998f,stone,brick);
 int n=2+seed%2;
 for(int i=0;i<n;i++){
  F a=f.sub((i-(n-1)*.5f)*.694f,.756f,.045f*(i%2));
  U alloy=i%2?0x9da8a8:0xb2baba;
  // Two overlapping profiles approximate a round galvanised milk churn.
  for(int j=0;j<2;j++){
   F b=a.sub(0,0,0,j);
   b.b(0,.016f,0,.283f,.469f,.389f,alloy,metal);
   b.b(0,0,0,.298f,.044f,.403f,iron,metal);
   b.b(0,.468f,0,.279f,.043f,.392f,steel,metal);
   b.b(0,.509f,0,.242f,.056f,.321f,alloy,metal);
   b.b(0,.561f,0,.19f,.111f,.232f,alloy,metal);
   b.b(0,.668f,0,.218f,.034f,.262f,seed%3?steel:teal,metal);
  }
  for(int s=-1;s<=1;s+=2){
   a.b(.207f*s,.373f,0,.086f,.037f,.144f,iron,metal);
   a.b(.24f*s,.371f,0,.026f,.095f,.14f,steel,metal);
  }
  a.b(0,.699f,0,.109f,.034f,.041f,iron,metal);
 }
}
// Slatted pallets leave fork pockets below the loads. Full sacks have
// coloured end bands, stitched seams and a folded top.
static void yardLoad(F f,int seed,bool feed){
 for(int i=-1;i<=1;i++)f.b(i*.521f,0,0,.133f,.104f,1.004f,walnut,wood);
 for(int i=-2;i<=2;i++)f.b(0,.104f,i*.218f,1.23f,.038f,.171f,oak,wood);
 U stripe=seed%3==0?ox:seed%3==1?navy:teal;
 if(feed){
  int layers=3+seed%3;
  for(int k=0;k<layers;k++)for(int j=-1;j<=1;j+=2){
   F bag=f.sub(.024f*j*(k%2),.142f+.19f*k,.236f*j);
   U cloth=k%2?0xe9dfbd:0xd6c497;
   bag.b(0,0,0,1.031f,.19f,.381f,cloth,wood);
   bag.b(0,.031f,0,1.131f,.123f,.437f,cloth,wood);
   bag.b(.315f*j,.023f,0,.097f,.142f,.448f,stripe,wood);
   bag.b(-.573f*j,.079f,0,.065f,.029f,.398f,cream,wood);
   if(k==layers-1)bag.b(.036f,.189f,0,.327f,.006f,.17f,stripe,wood);
  }
 }else{
  int layers=1+seed%3;
  for(int k=0;k<layers;k++){
   F crate=f.sub(.018f*(k%2),.142f+k*.414f,0);
   U slat=tint(0xb88b54,(seed+k*7)%29-10);
   crate.b(0,0,0,1.117f,.041f,.921f,walnut,wood);
   for(int s=-1;s<=1;s+=2){
    for(int e=-1;e<=1;e+=2)crate.b(s*.508f,.04f,e*.411f,.076f,.374f,.073f,walnut,wood);
    for(int j=0;j<3;j++){
     crate.b(0,.051f+j*.129f,s*.461f,1.115f,.104f,.04f,slat,wood);
     crate.b(s*.555f,.051f+j*.129f,0,.04f,.104f,.878f,slat,wood);
    }
    crate.b(-.211f,.191f,s*.484f,.192f,.076f,.014f,cream,wood);
   }
   if(k==layers-1&&seed%2){
    crate.b(0,.152f,0,1.042f,.167f,.846f,0x88603a,wood);
    for(int i=-2;i<=2;i++)for(int j=-2;j<=2;j++)
     crate.b(i*.187f,.309f,j*.149f,.167f,.126f+.013f*(hash(i+19*j)%5),.136f,
       tint(0xb37e43,int(hash(i*39+j+seed)%43)-15),wood);
   }
  }
 }
}
// Parked single-axle drop-side trailer, supported by tyres and a jockey
// stand. Leave the drawbar facing the yard entrance for collection.
static void hayCart(F f,int seed){
 U paint=seed%3==0?0x8c3527:seed%3==1?0x315c45:0x416471;
 f.b(0,.405f,.318f,2.145f,.139f,.155f,iron,metal);
 for(int s=-1;s<=1;s+=2){
  F hub=f.sub(1.034f*s,0,.318f);
  hub.b(0,0,0,.307f,.869f,.462f,iron,metal);
  hub.b(0,.089f,0,.335f,.694f,.719f,iron,metal);
  hub.b(0,.202f,0,.316f,.473f,.881f,iron,metal);
  hub.b(.171f*s,.21f,0,.042f,.451f,.445f,steel,metal);
  hub.b(.199f*s,.331f,0,.093f,.205f,.203f,paint,metal);
  hub.b(0,.917f,0,.397f,.068f,1.122f,paint,metal);
  f.b(.577f*s,.522f,0,.106f,.154f,3.415f,iron,metal);
 }
 f.b(0,.629f,-2.224f,.149f,.124f,1.681f,iron,metal);
 f.b(0,.601f,-3.021f,.224f,.159f,.283f,steel,metal);
 f.b(0,0,-2.495f,.246f,.062f,.232f,iron,metal);
 f.b(0,.061f,-2.495f,.082f,.609f,.087f,steel,metal);
 f.b(0,.673f,0,1.842f,.134f,3.518f,paint,metal);
 for(int s=-1;s<=1;s+=2){
  for(int j=0;j<3;j++){
   f.b(.879f*s,.805f+j*.182f,0,.071f,.173f,3.494f,tint(paint,4*j),wood);
   f.b(0,.805f+j*.182f,1.718f*s,1.719f,.173f,.076f,tint(paint,4*j),wood);
  }
  for(int j=-2;j<=2;j++)f.b(.918f*s,.743f,j*.841f,.056f,.632f,.082f,steel,metal);
  f.b(.71f*s,.693f,1.779f,.189f,.089f,.046f,red,metal);
 }
 if(seed%3!=1)for(int i=-1;i<=1;i+=2){
  F bale=f.sub(0,.804f,i*.763f);
  bale.b(0,0,0,1.58f,.835f,1.366f,0xc8a454,wood);
  for(int j=-1;j<=1;j+=2)bale.b(.488f*j,0,0,.048f,.845f,1.393f,0x91703d,wood);
 }
}
static void workingYard(Plot& p,float y,int s){
 // Each group uses one vacant local owner within this holding's 32 slots.
 // Across both mirrors, preserve |x| < 4.7 for through traffic, the full
 // width crossing z=-4..0 and the straight approach to the barn doors.
 auto at=[&](int part,float x,float z,int turn=0){
  return p.owner(part).sub(s*x,y+.104f,p.run+z,turn);
 };
 churnStand(at(12,5.32f,-7.13f,s>0?1:3),p.id);
 yardLoad(at(13,9.63f,-7.46f),p.id,true);
 yardLoad(at(14,11.13f,-7.46f),p.id+3,false);
 if(p.id%3!=0)yardLoad(at(15,11.13f,-6.19f),p.id+1,p.id%2!=0);
 hayCart(at(16,-7.84f,-6.88f),p.id);
}

// The house and the threshing barn use the fully furnished native plans.
// The shorter shippon turns across one side of the yard. Keep both the
// rear gate track and the working space between their doors clear.
static void yard(Plot& p){
 float y=p.height(0,p.run);
 F apron=p.f.sub(0,y,p.run);
 apron.b(0,-.102f,0,52,.206f,39,0x9b8d73,1);
 int s=p.id%2?1:-1;
 F house=p.owner(0).sub(11*s,y+.126f,p.run+1);
 F barn=p.owner(1).sub(-12*s,y+.126f,p.run+1);
 for(int i=0;i<2;i++){
  F a=i?barn:house;
  a.b(0,-.221f,8,13.18f,.221f,17.22f,0x918771);
  merseyBuilding(a,i?MerseyKit::Barn:MerseyKit::Farmhouse,int(a.group/100),true);
 }
 bootPorch(house,int(house.group/100),p.id);
 shippon(apron.sub(s*19.2f,.087f,-10.12f,s>0?1:3),p.id);
 F stack=p.owner(3).sub(-16*s,y+.104f,p.run-11);
 for(int j=0;j<3;j++)for(int i=-1;i<=1;i++)
  straw(stack.sub(1.93f*i,0,j*1.15f),1+hash(143*p.id+17*j+i)%3,i+j);
 // A low cattle trough with stone curb and float cover by the stock pen.
 F trough=apron.sub(s*14,.104f,-12);
 trough.b(0,0,0,2.674f,.185f,1.258f,stone,brick);
 trough.b(0,.185f,0,2.551f,.269f,1.126f,0x648789,pane);
 for(int k=-1;k<=1;k+=2){
  trough.b(k*1.274f,.185f,0,.141f,.41f,1.271f,stone,brick);
  trough.b(0,.185f,k*.567f,2.631f,.41f,.125f,stone,brick);
 }
 trough.b(-1.072f,.589f,0,.533f,.054f,1.274f,steel,metal);
 workingYard(p,y,s);
 F wall=p.owner(11);
 for(int k=-1;k<=1;k+=2){
  dyke(p,wall,false,k*26,p.run-20,p.run+20,311+p.id,false);
  for(int j=-1;j<=1;j+=2)dyke(p,wall,true,p.run+k*20,j<0?-26:4,j<0?-4:26,57+j*17+p.id,k<0);
 }
}
// Grade a single track over the stepped surface. Sweep in both directions
// so the track rises *before* a terrace lip and comes down after a drop.
// The gravel bed bears below the lowest corner on every course.
// The metre samples used to choose a holding are too coarse for a dropped
// kerb. Clip the sheared asphalt perimeter against narrow bands across the
// track. The farthest point of each clipped polygon lies at a vertex or at
// the intersection of an edge with a band boundary.
struct Apron {
 static constexpr int bands=72;
 static constexpr float half=2.1175f,step=2*half/bands;
 Plot* site;float edge[bands];int join;bool fitted;
 void survey(const Box& b){
  const Plot& p=*site;
  float shear=(int(b.flags)>>16)/4096.f;
  float x[4],z[4],lo=10000,hi=-10000;
  for(int i=0;i<4;i++){
   float u=(i==0||i==3?-.5f:.5f)*b.s.x,v=(i<2?-.5f:.5f)*b.s.z;
   if(shear>=2)u+=v*(shear-4);else v+=u*shear;
   V a=b.p-p.f.o+V{u,0,v};
   x[i]=a.x*p.f.dx+a.z*p.f.dz-p.turnoff;
   z[i]=a.x*p.f.dz-a.z*p.f.dx;
   lo=mn(lo,x[i]);hi=mx(hi,x[i]);
  }
  if(lo>half||hi< -half)return;
  for(int k=0;k<bands;k++){
   float l=-half+k*step,r=l+step;
   if(lo>r||hi<l)continue;
   for(int j=0;j<4;j++){
    int a=j,c=(j+1)&3;
    if(x[a]>x[c]){a=c;c=j;}
    if(x[c]<l||x[a]>r)continue;
    float dz=z[c]-z[a],dx=x[c]-x[a];
    float t=dx<.00001f?(dz>0?1.f:0.f):clamp(((dz>0?r:l)-x[a])/dx,0,1);
    edge[k]=mx(edge[k],z[a]+dz*t);
   }
  }
 }
 bool ready(){
  float back=-100;
  for(float z:edge){
   if(ab(z-site->entry)>7)return false;
   back=mx(back,z);
  }
  join=fl(back+3.5f);
  return join<=26;
 }
 bool onDrive(const Box& b)const{
  const Plot& p=*site;V d=b.p-p.f.o;
  float x=d.x*p.f.dx+d.z*p.f.dz-p.turnoff,z=d.x*p.f.dz-d.z*p.f.dx;
  float w=.5f*(p.f.dx?b.s.x:b.s.z),h=.5f*(p.f.dx?b.s.z:b.s.x);
  if(ab(x)>half+w||z-h>join||z+h<p.entry-8)return false;
  for(int i=0;i<bands;i++)if(ab(x+half-(i+.5f)*step)<=w+step*.5f&&z+h>=edge[i]-.18f)return true;
  return false;
 }
 void emit(float target)const{
  const Plot& p=*site;
  for(int i=0;i<bands;i++){
   float x=p.turnoff-half+(i+.5f)*step;
   float front=edge[i]+.002f;
   // The footway remains continuous across the entrance. Four shallow
   // courses carry the gravel from road height to the original lane.
   for(int k=0;k<4;k++){
    float a=front+k*.49f,b=k==3?float(join):a+.49f;
    float y=.222f+(target-.222f)*k/3.f;
    p.f.b(x,-.105f,(a+b)*.5f,step,y+.105f,b-a,k<2?0xb4a48f:0xa18d70,1);
   }
  }
 }
};
static void lane(Plot& p,const Apron& mouth){
 float bed[770],top[770];float* floor=bed+32;float* road=top+32;
 int n=p.run+145,first=fl(p.entry-.55f);
 for(int i=first;i<n;i++){
  float x=p.line(i+.5f);
  float lo=100,hi=0;
  for(int j=-1;j<=1;j+=2)for(int k=0;k<2;k++){
   float y=p.height(x+j*2.19f,i+k);
   lo=mn(lo,y);hi=mx(hi,y);
  }
  floor[i]=mx(0,lo)-.105f;
  road[i]=hi+mx(.073f,.295f-.015f*ab(float(i-first-3)));
  if(ab(float(i-p.run))<20)road[i]=hi+.107f;
 }
 for(int i=n-2;i>=first;i--)road[i]=mx(road[i],road[i+1]-.064f);
 for(int i=first+1;i<n;i++)road[i]=mx(road[i],road[i-1]-.064f);
 if(mouth.fitted){
  first=mouth.join;
  // On a high terrace the six percent envelope can reach back across
  // the footway. Keep the drop shallow and spread the remaining climb
  // over the straight drive. Each collision tread is at most 64 mm.
  if(road[first]>.35f&&first<26){
   float grade=0;
   for(int i=first+1;i<=26;i++)grade=mx(grade,(floor[i]+.178f-.35f)/(i-first));
   grade=mx(grade,(road[26]-.35f)/(26-first));
   if(grade<=.19f){
    for(int i=first;i<26;i++)road[i]=mn(road[i],.35f+grade*(i-first));
   }
  }
  mouth.emit(road[first]);
  logline("LONDON ACCESS %s edges=%.3f/%.3f join=%d level=%.3f",farms[p.id].name,
          mouth.edge[0],mouth.edge[Apron::bands-1],first,road[first]);
 }
 for(int i=first;i<n;i++){
  float x=p.line(i+.5f),d=p.line(i+1)-p.line(i);
  // The native shear flags encode world X/Z skew even on rotated sites.
  U skew=U(int(4096*(p.f.dx?4-d:d)))<<16;
  if(i<26&&road[i+1]-road[i]>.0641f){
   for(int k=0;k<3;k++){
    float z=i+(k+.5f)/3.f,h=road[i]+(road[i+1]-road[i])*k/3.f;
    p.f.b(x,floor[i],z,4.235f,h-floor[i],.336f,0xa18d70,1|skew);
    for(int j=-1;j<=1;j+=2)p.f.b(x+.864f*j,h-.017f,z,.397f,.027f,.335f,0xb4a182,1|skew);
   }
   continue;
  }
  p.f.b(x,floor[i],i+.5f,4.235f,road[i]-floor[i],1.019f,0xa18d70,1|skew);
  for(int j=-1;j<=1;j+=2)p.f.b(x+.864f*j,road[i]-.017f,i+.5f,.397f,.027f,1.016f,0xb4a182,1|skew);
  if(i>50&&i<p.run-26&&hash(i+p.id)%15)
   p.f.b(x,road[i]-.021f,i+.5f,.466f,.029f,1.01f,0x80814c,1|skew);
 }
}
static void holding(Plot& p,const Apron& mouth){
 lane(p,mouth);yard(p);
 for(int side=-1;side<=1;side+=2){
  float mid=p.run*.52f+14*side;
  field(p,side,0,79+side*9,mid-3);
  field(p,side,1,mid+3,p.run-35);
  field(p,side,2,p.run+30,p.run+174+12*side);
 }
}


static void generate(int end){
 Plot plots[count]={};
 for(int i=0;i<count;i++)plots[i].init(i);
 for(int r=0;r<end;r++){
  const Box& b=boxes[r];V p=b.p,h=ext(b);
  if(b.flags&16384||p.y+h.y<-.01f||p.y-h.y>16||(ab(p.x)<2000&&p.z> -2600))continue;
  bool turf=!b.group&&b.flags==1&&b.rgb==0x7a9451;
  if(!turf&&p.y+h.y<.392f&&!b.group&&(b.flags&255)!=2)continue;
  if((b.flags&2048)&&(b.flags&255)==leaf)continue;
  for(auto& a:plots)a.record(b,h,turf);
 }
 // Public route and parking envelopes have priority over every field.
 // Only the flush connection at the outer edge of the old road is shared.
 Infill::plan=make<B>(Infill::width*Infill::width);
 Courts::paths();Courts::reserveParking();
 for(auto& a:plots)for(int z=48;z<depthCells;z++)for(int x=-width/2;x<width/2;x++){
  V p=a.f.at(x+.5f,0,z+.5f);
  if(ab(p.x)<3989&&ab(p.z)<3989&&Infill::plan[Infill::scan(p.z)*Infill::width+Infill::scan(p.x)])
   a.at(x,z)=1;
 }
 dealloc(Infill::plan);Infill::plan=nullptr;
 // Only candidate sites need an exact cut. Keep the original selection,
 // plot frames and asphalt geometry intact. Recess unowned short footway
 // pieces vertically only under the drive, retaining their relative order.
 Apron mouths[count]={};
 for(auto& a:plots)if(a.available()){
  auto& m=mouths[a.id];m.site=&a;
  for(auto& e:m.edge)e=-100;
 }
 for(int r=0;r<sourceCount;r++){
  auto& b=boxes[r];
  if(b.group||(b.flags&16384)||(b.flags&255)!=2||b.s.y<.04f)continue;
  float y=b.p.y+b.s.y*.5f;if(y<.12f||y>.31f)continue;
  V h=ext(b);
  for(auto& m:mouths)if(m.site){
   const Plot& p=*m.site;V d=b.p-p.f.at(p.turnoff,0,p.entry);
   if(ab(d.x)<=h.x+9&&ab(d.z)<=h.z+9)m.survey(b);
  }
 }
 int start=length,issued=0;
 for(auto& a:plots){
  if(mouths[a.id].site&&length-start<278000&&length+22000<londonCapacity){
   mouths[a.id].fitted=mouths[a.id].ready();
   int before=length;holding(a,mouths[a.id]);++issued;
   logline("LONDON FARM %s rows=%d x=%.1f z=%.1f level=%.2f offset=%.1f road=%.1f",farms[a.id].name,
           length-before,a.f.at(0,0,a.run).x,a.f.at(0,0,a.run).z,a.height(0,a.run),a.turnoff,a.entry);
   // Hide only grass directly beneath new paving, crop strips or floors.
   for(int k=before;k<length;k++){
    auto& b=out[k];if(b.s.x*b.s.z<.3f)continue;
    V d=b.p-a.f.o;
    float x=d.x*a.f.dx+d.z*a.f.dz,z=d.x*a.f.dz-d.z*a.f.dx;
    if(b.p.y-.5f*b.s.y>a.height(x,z)+.09f)continue;
    a.mark(x,z,.5f*(a.f.dx?b.s.x:b.s.z),.5f*(a.f.dx?b.s.z:b.s.x),2);
   }
  }
 }
 int dropped=0;
 for(int r=0;r<sourceCount;r++){
  auto& b=boxes[r];
  if(b.group||!(b.flags&1024)||(b.flags&16384)||(b.flags&255)==2||b.s.x>9||b.s.z>9)continue;
  float y=b.p.y+.5f*b.s.y;if(y<.222f||y>.356f)continue;
  for(auto& m:mouths)if(m.fitted&&m.onDrive(b)){
   b.p.y+=.193f+.19f*(y-.222f)-y;dropped++;break;
  }
 }
 logline("LONDON FARM dropped kerb pieces=%d",dropped);
 for(int i=0;i<sourceCount;i++)if(boxes[i].flags&16384){
  V p=boxes[i].p;if(ab(p.x)<2000&&p.z> -2600)continue;
  for(auto& a:plots){
   V d=p-a.f.o;
   int x=fl(d.x*a.f.dx+d.z*a.f.dz),z=fl(d.x*a.f.dz-d.z*a.f.dx);
   if(x>=-width/2&&x<width/2&&z>=-32&&z<depthCells&&a.at(x,z)==2){
    londonBuried[i/8]|=1<<(i&7);break;
   }
  }
 }
 for(auto& a:plots)dealloc(a.mask);
 logline("LONDON FIELDS holdings=%d rows=%d",issued,length-start);
}
}
