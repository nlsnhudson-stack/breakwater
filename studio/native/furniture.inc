// Original London decor recipes in millimetres. The physical row remains
// authoritative. Every detail is regenerated from surviving static owners.
namespace Furniture {
static int fitted,parts;
inline int mm(float m){return int(1000.f*m+.5f);}
inline float fract(float m){return m-fl(m);}
struct Mount {
 V p,x,z;
 float yaw;
 void box(float a,float y,float b,float w,float h,float d,U rgb,U mat=7)const{
  emit({p+x*a+z*b+V{0,y,0},V{w,h,d}*.5f,rgb,mat,yaw,0});++parts;
 }
 void display(float w,float h,float d,U seed)const{
  box(0,0,d+.003f,w,h,.006f,0x121923);
  // Authored London desktop / terminal / TV tiles, selected by source pose.
  float pick=fract(p.x*.419f+p.z*.277f+p.y*.675f);
  U tint=boxes[seed].rgb;
  if((tint&255)>102&&((tint>>16)&255)<102&&h>.45f)pick*=.36f;
  U style=mm(w)==1170&&mm(h)==625?23:pick>=.49f?22:21;
  box(0,h*.01f,d+.008f,w*.967f,h*.926f,.004f,0x172436,style);
  box(0,-h*.475f,d+.008f,w*.045f,h*.009f,.003f,0x8d9fa3,4);
  box(w*.44f,-h*.475f,d+.008f,w*.023f,h*.012f,.003f,0x68dfcd);
 }
 void keys(float y,float pos,float w,float d)const{
  box(0,y+.002f,pos,w,d*.025f,d,0x101921);
  box(0,y+mx(.005f,d*.036f),pos,w,.002f,d,0x202931,24);
 }
};
static void fit(int r){
 const Box& b=boxes[r];int code=b.flags&255;
 if(!b.group||code<4||code>7||b.s.y>1.001f||b.s.y<.007f||(b.flags&1024))return;
 V rel=b.p-camera.eye;
 float sq=dot(rel,rel),depth=dot(rel,camera.dir);
 if(sq>22*22||depth< -3.f||ab(dot(rel,camera.up))>depth*camera.tanHalfY+3.f||
    ab(dot(rel,camera.right))>depth*camera.tanHalfY*camera.aspect+3.f)return;
 V axis=b.s.x>=b.s.z?V{1,0,0}:V{0,0,1};
 float w=mx(b.s.x,b.s.z),d=mn(b.s.x,b.s.z),h=b.s.y;
 float k=float(int(b.flags)>>16)/4096.f;
 if(k!=0){
  axis=k>2?V{k-4,0,1}:V{1,0,k};float scale=len(axis);
  w=((k>2?b.s.z:b.s.x)-.003f)*scale;d=(k>2?b.s.x:b.s.z)/scale;
  axis=axis/scale;
 }
 V face=cross(axis,{0,1,0});
 Mount m{b.p,axis,face,k?atan2f(-axis.z,axis.x):(axis.x?0.f:-1.57079633f)};
 int W=mm(w),H=mm(h),D=mm(d);
 auto is=[&](int a,int y,int c){return W==a&&H==y&&D==c;};
 auto clear=[&](V p,V half){
  bool open=true;
  query(p,half,[&](int other){if(other!=r)open=false;});return open;
 };
 int start=parts;
 int backing=is(660,378,18)?458:is(920,510,45)?640:is(640,400,80)?-29:
  is(910,510,40)?620:is(1390,690,43)?840:is(1130,640,35)?810:
  is(1044,640,24)?730:is(970,550,24)?640:is(1170,625,22)?740:0;
 if(backing){
  float best=1.26f*1.26f,side=0;
  query(b.p,{1.26f,1.26f,1.26f},[&](int id){
   const auto& o=boxes[id];if(id==r||o.group!=b.group||mm(o.s.y)!=(backing<0?-backing:backing))return;
   V delta=o.p-b.p;float along=dot(face,delta),dist=dot(delta,delta);
   if(dist<best&&ab(along)>.006f){best=dist;side=backing<0?along:-along;}
  });
  if(side==0)return;
  if(side<0){m.x=-axis;m.z=-face;m.yaw+=3.14159265f;}
  m.display(w,h,.5f*d,U(r));
 }else if(is(1010,65,360)||is(500,29,170)||is(710,46,280)||is(1020,70,380)||
          is(930,61,350)||is(770,53,280)||is(770,58,320)||is(776,61,525)){
  int linked=H==65?640:H==29?400:H==46?620:H==70?840:H==53?730:H==61&&W==930?810:H==58?640:458;
  float nearest=1.96f,side=0.f;
  query(b.p,{1.4f,1.4f,1.4f},[&](int id){
   const auto& o=boxes[id];if(id==r||o.group!=b.group||mm(o.s.y)!=linked)return;
   V delta=o.p-b.p;float along=dot(face,delta),dist=dot(delta,delta);
   if(dist<nearest&&ab(along)>.006f){nearest=dist;side=-along;}
  });
  if(side<0){m.x=-axis;m.z=-face;m.yaw+=3.14159265f;}
  m.keys(h*.5f,0,w*.95f,d*.85f);
 }else if(code==7&&(is(210,280,210)||is(96,140,90)||is(220,290,220)||
             is(250,320,230)||is(280,340,280)||is(400,370,390)||is(160,190,160))){
  m.box(0,.5f*h+.0015f,0,.81f*d,.003f,.81f*d,0x553220);
  if(H!=190&&clear(b.p+axis*(w*.5f+.19f*d),{.19f*d,.37f*h,.19f*d})){
   for(int j=-1;j<=1;j+=2)m.box(w*.5f+.143f*d,j*.25f*h,0,.286f*d,.085f*h,.15f*d,b.rgb);
   m.box(w*.5f+.34f*d,0,0,.108f*d,.585f*h,.15f*d,b.rgb);
  }
 }else if(is(435,333,409)||is(366,38,364)){
  m.box(0,.5f*h+.004f,0,w*.96f,.008f,d*.96f,0xffdea2,32775);
  m.box(0,-.5f*h-.004f,0,w*.97f,.008f,d*.97f,0xb98946,4);
 }else if(is(1150,250,690)||is(1970,190,740)||is(840,113,393)||is(1110,113,393)||
    is(600,144,360)||is(1450,220,770)||is(2270,230,640)||is(760,140,760)||
    is(480,90,470)||is(700,120,690)||is(920,190,810)||is(750,160,720)){
  m.box(0,0,0,w+.008f,.008f,d+.008f,0xe1ddd4);
  m.box(0,h*.54f,0,w*.88f,h*.08f,d*.83f,b.rgb);
 }else if(code==4&&(is(680,22,440)||is(980,60,690))){
  m.box(0,h*.5f+.002f,0,.92f*w,.004f,.89f*d,0x44555b,4);
  m.box(0,h*.5f+.005f,0,.83f*w,.002f,.72f*d,0x93a1a2,4);
  m.box(0,h*.5f+.007f,0,.062f,.002f,.062f,0x36444b,4);
 }else if(is(370,38,257)){
  m.box(0,0,0,.356f,.029f,.261f,0xf0e6cf);
  m.box(0,.017f,0,.37f,.006f,.257f,b.rgb);
  for(int j=-1;j<=1;j+=2)m.box(.118f*j,.0206f,0,.006f,.001f,.205f,0xcfab70,4);
  for(int j=0;j<4;j++)m.box(-.011f,.021f,.013f*j-.031f,.139f+(j%3)*.032f,.002f,.005f,0xe3dccd);
  m.box(0,.021f,.054f,.021f,.002f,.021f,0xd9b270,4);
 }else if(is(220,71,170)){
  m.box(0,.037f,0,.207f,.008f,.159f,b.rgb);
  m.box(0,.042f,-.034f,.003f,.004f,.091f,0x282d31);
  m.box(0,.047f,-.038f,.012f,.013f,.038f,0x525d63);
 }else if(is(980,40,760)||is(580,26,460)||is(1260,140,980)||is(172,20,162)){
  bool single=W==172;
  int n=single?1:4;
  for(int i=0;i<n;++i){
   float a=single?0.f:(i%2?1:-1)*w*.255f,z=single?0.f:(i/2?1:-1)*d*.24f;
   float size=single?.158f:mn(w,d)*(i==2?.38f:.315f);
   for(int j=0;j<4;++j){
    float r=size*(1.f-.16f*j);
    m.box(a,.5f*h+.002f+.003f*j,z,r,.004f,r,(j&1)?0x272e35:0x838f92,4);
   }
  }
 }else if(code==6){
  float x=0,z=0;
  if(is(7990,180,2820)){x=2.15f;z=.947f;}
  else if(is(2560,160,1360)&&fract(b.p.x+b.p.z)<.35f)z=.22f;
  else if(D==2300&&H==120&&w>3.4f){x=.27f*w;z=.73f;}
  else if(D==1360&&H==100&&w>2.1f&&w<4.52f&&fract(b.p.x*1.1f+b.p.z*.83f)<.18f){x=-w*.21f;z=.289f;}
  else if(is(1180,90,720)&&fract(b.p.x*3.1f+b.p.z*1.45f)<.24f){x=.23f;z=.055f;}
  if(!z)return;
  m.p+=axis*x+face*z+V{0,h*.5f,0};
  if(!clear(m.p+V{0,.174f,0},{.295f,.172f,.295f}))return;
  m.box(0,.011f,0,.404f,.022f,.275f,0x85919b,4);
  m.box(0,.023f,.078f,.142f,.002f,.080f,0x9aa6ad,4);
  m.keys(.022f,-.041f,.339f,.129f);
  m.p+=V{0,.144f,0}-face*.128f;
  m.box(0,0,0,.404f,.244f,.012f,0x89959c,4);
  m.display(.401f,.241f,.006f,U(r));
 }
 if(start!=parts)++fitted;
}
void draw(){
 fitted=parts=0;
 if(streetView(camera.eye))return;
 query(camera.eye,{22,22,22},fit);
}
}
