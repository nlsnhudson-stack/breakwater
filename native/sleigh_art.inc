// Sleigh and harness in the vehicle's collision frame. The crew, ribbons,
// antlers and traces all inherit the same roll, pitch and yaw as the tub.
namespace Sleigh {
namespace Art {
constexpr U crimson=0xb8132a,scarlet=0xdd2034,velvet=0x731329,gold=0xf6b53d,
 brass=0xad5b1f,cream=0xfff2d7,white=0xfffbef,boot=0x251925,leather=0x55302a,
 spruce=0x136459,amber=0xffb62b,ink=0x231627;
constexpr U metal=4,lit=32772;
struct Pose {float yaw,tilt;U pitch;};
static Pose angles(V x,V y,V z){
 float horizontal=__builtin_sqrtf(x.x*x.x+x.z*x.z);
 float yaw=horizontal>.0001f?atan2f(-x.z,x.x):atan2f(z.x,z.z);
 float pitch=horizontal>.0001f?atan2f(-z.y,y.y):0;
 return {yaw,atan2f(x.y,horizontal),U(int(8192*pitch))<<16};
}
struct Workshop {
 V origin;
 Flight::Attitude tr;
 Pose straight;
 bool fine,nearby,full,flying;
 float t,wave;
 V at(V p)const{return origin+tr.rotate(p);}
 void cuboid(V p,V size,U rgb,U mat,Pose pose)const{
  emit({at(p),size*.5f,rgb|0x08000000u,mat|pose.pitch,pose.yaw,pose.tilt});
 }
 void box(V p,V size,U rgb,U mat=7)const{cuboid(p,size,rgb,mat,straight);}
 void rod(V a,V b,float thickness,U colour,U mat=7,float width=0)const{
  V delta=b-a;float l=len(delta);if(l<.0001f)return;
  V x=delta/l,z=norm(cross(x,ab(x.y)>.96f?V{0,0,1}:V{0,1,0})),y=cross(z,x);
  cuboid((a+b)*.5f,{l+.23f*thickness,thickness,width>0?width:thickness},colour,mat,angles(tr.rotate(x),tr.rotate(y),tr.rotate(z)));
 }
 void bun(V p,V size,U rgb,U mat=7)const{
  if(!nearby){box(p,size,rgb,mat);return;}
  box(p,{size.x,size.y*.64f,size.z*.83f},rgb,mat);
  box(p,{size.x*.72f,size.y,size.z*.73f},rgb,mat);
  box(p,{size.x*.81f,size.y*.69f,size.z},rgb,mat);
 }
 void snow(V p,float r,bool side)const{
  V u=side?V{0,0,r}:V{r,0,0},v={0,r,0};
  for(int i=0;i<6;i++){
   float a=1.04719755f*i;
   V d=u*sinf(a)+v*cosf(a),w=u*cosf(a)-v*sinf(a);
   rod(p,p+d,.035f,gold,metal);
   if(fine)for(int sign=-1;sign<=1;sign+=2)rod(p+d*.54f,p+d*.81f+w*(sign*.22f),.022f,cream);
  }
  box(p,{.068f,.068f,.068f},amber,lit);
 }
 void tub()const{
  box({0,-.64f,0},{2.7f,.19f,4.27f},velvet);
  box({0,-.52f,0},{2.49f,.08f,4.18f},0x824331);
  box({0,-.07f,-2.16f},{2.55f,1.17f,.17f},crimson);
  box({0,.545f,-2.18f},{2.7f,.105f,.21f},gold,metal);
  box({0,.143f,2.08f},{2.54f,1.59f,.18f},crimson);
  box({0,.94f,2.09f},{2.72f,.12f,.22f},gold,metal);
  if(nearby){
   box({0,.06f,2.19f},{2.36f,1.18f,.058f},velvet);
   box({0,.06f,2.227f},{2.28f,1.10f,.05f},crimson);
   snow({0,.06f,2.28f},.45f,false);snow({0,-.03f,-2.29f},.4f,false);
  }
  for(int i=-1;i<=1;i+=2){
   float x=i*1.31f;
   // Curved gunwales, raised at the cargo end and swept up at the prow.
   constexpr float path[]={-2.31f,-2.11f,-1.86f,-1.63f,-1.27f,-.83f,.20f,.63f,1.02f,1.42f,1.83f,2.22f};
   constexpr float rim[]={.49f,.68f,.71f,.56f,.31f,.23f,.23f,.32f,.58f,.88f,1.04f,1.02f};
   if(nearby){
    for(int j=0;j<11;j++){
     float a=path[j],b=path[j+1],top=mn(rim[j],rim[j+1])+.03f;
     box({x,(top-.62f)*.5f,(a+b)*.5f},{.155f,top+.62f,b-a+.002f},j%2?0xc4162b:0xbe1428);
     rod({x,rim[j],a},{x,rim[j+1],b},.13f,gold,metal,.198f);
     if(fine)rod({x+i*.08f,rim[j]-.104f,a},{x+i*.08f,rim[j+1]-.104f,b},.042f,brass,metal);
    }
    snow({i*1.414f,-.16f,-.23f},.30f,true);
    for(int k=0;k<7;k++){
     float z=-1.84f+.63f*k;
     box({i*1.41f,-.46f,z},{.055f,.068f,.068f},k%2?0xffcc50:0xff5232,lit);
    }
   }else{
    box({x,-.15f,0},{.18f,1.04f,4.4f},crimson);
    box({x,.395f,0},{.21f,.14f,4.4f},gold,metal);
   }
   box({x,-.595f,0},{.204f,.115f,4.48f},gold,metal);
   box({x,.22f,2.115f},{.19f,1.58f,.19f},gold,metal);
   bun({x,1.09f,2.115f},{.23f,.24f,.23f},amber,lit);
   float runner=1.085f*i;
   for(int j=-1;j<=1;j+=2){
    float z=j*1.29f;
    rod({runner,-.65f,z},{runner,-1.045f,z+.23f},.134f,brass,metal);
    if(nearby)rod({runner,-.65f,z+.46f},{runner,-1.045f,z+.23f},.105f,gold,metal);
   }
   box({runner,-1.075f,.13f},{.174f,.15f,4.33f},gold,metal);
   if(nearby)box({runner,-1.14f,.12f},{.127f,.025f,4.21f},0xf9de86,metal);
   rod({runner,-1.07f,2.24f},{runner,-.89f,2.49f},.143f,gold,metal);
   V prior{runner,-1.075f,-2.02f};
   for(int j=1;j<=9;j++){
    float a=j*.536f,r=.46f-j*.014f;
    V q{runner,-.615f-r*cosf(a),-2.02f-r*sinf(a)};
    rod(prior,q,.146f,gold,metal);prior=q;
   }
   bun(prior,{.174f,.174f,.174f},cream,lit);
   if(nearby)for(int j=0;j<2;j++){
    V q{i*.78f,.14f,j?2.275f:-2.28f};
    box(q,{.28f,.42f,.17f},brass,metal);q.z+=j?.08f:-.08f;
    box(q,{.19f,.29f,.087f},0xffc65b,lit);
   }
  }
 }
 void gifts()const{
  bun({-.33f,.41f,1.09f},{1.52f,1.93f,1.53f},0x9a2736);
  bun({-.42f,1.14f,1.19f},{1.17f,.59f,1.21f},0xb23334);
  box({-.57f,1.48f,1.24f},{.52f,.14f,.52f},gold,metal);
  for(int j=0;j<5;j++){
   float a=j*1.25664f;
   rod({-.57f,1.48f,1.24f},{-.57f+.37f*sinf(a),1.73f+.075f*cosf(a),1.24f+.34f*cosf(a)},.195f,0xae3435);
  }
  auto gift=[&](V c,float r,U paper,U ribbon){
   box(c,{r,r*.89f,r},paper);
   box(c+V{0,.405f*r,0},{r*1.04f,.14f*r,r*1.04f},paper);
   box(c,{r*1.06f,r*.98f,r*.145f},ribbon);
   box(c,{r*.145f,r*.98f,r*1.06f},ribbon);
   if(nearby)for(int s=-1;s<=1;s+=2)rod(c+V{0,r*.5f,0},c+V{.235f*s*r,r*.67f,0},r*.125f,ribbon);
  };
  gift({.765f,.02f,1.39f},.84f,0x11655c,cream);
  gift({.76f,.753f,1.40f},.765f,0x265e94,gold);
  gift({.70f,1.347f,1.40f},.517f,scarlet,cream);
  gift({.78f,.59f,.645f},.612f,0xeb9c39,0x136657);
 }

 void santa()const{
  float sway=flying?.028f*sinf(wave):0;
  box({0,-.19f,-.51f},{1.5f,.68f,.98f},0x562635);
  box({0,.15f,-.51f},{1.50f,.14f,1.05f},velvet);
  box({0,.53f,.032f},{1.48f,.92f,.17f},0x632333);
  bun({0,.681f,-.61f},{1.28f,.962f,1.03f},scarlet);
  bun({0,1.047f,-.596f},{1.19f,.625f,.87f},crimson);
  box({0,.69f,-.632f},{1.32f,.185f,.915f},boot);
  box({0,.68f,-1.107f},{.326f,.224f,.128f},gold,metal);
  box({0,.68f,-1.18f},{.205f,.115f,.028f},boot);
  box({0,.94f,-1.08f},{.155f,.335f,.084f},cream);
  for(int i=-1;i<=1;i+=2){
   float x=i*.34f;
   rod({x,.36f,-.73f},{x,.35f,-1.32f},.386f,crimson);
   rod({x,.39f,-1.32f},{x,-.25f,-1.52f},.32f,velvet);
   box({x,-.119f,-1.52f},{.374f,.48f,.391f},boot);
   box({x,.135f,-1.51f},{.408f,.127f,.44f},cream);
   box({x,-.36f,-1.66f},{.392f,.257f,.66f},boot);
   box({x,-.505f,-1.66f},{.398f,.053f,.67f},leather);
   V arm{i*.564f,1.09f,-.675f},elbow{i*.745f,.804f,-.975f},hand{i*.584f,.976f+sway,-1.46f};
   rod(arm,elbow,.359f,crimson);bun(arm,{.35f,.34f,.39f},scarlet);
   rod(elbow,hand,.315f,scarlet);bun(elbow,{.345f,.33f,.32f},scarlet);
   bun(hand+(elbow-hand)*.24f,{.342f,.348f,.237f},cream);
   bun(hand,{.228f,.263f,.267f},0x2a523d);
   box(hand+V{-i*.089f,.056f,-.055f},{.112f,.124f,.15f},spruce);
   V prev=hand;
   for(int j=1;j<=7;j++){
    float k=j/7.f;
    V q=hand*(1-k)+V{i*1.41f,.426f,-4.96f}*k+V{0,-.34f*sinf(3.14159f*k),0};
    rod(prev,q,.035f,leather);prev=q;
   }
  }
  V head{0,1.61f+sway,-.852f};
  bun(head+V{0,-.05f,.08f},{.96f,.85f,.88f},cream);
  bun(head+V{0,.017f,-.125f},{.787f,.717f,.66f},0xffbf8d);
  bun(head+V{0,-.296f,-.281f},{.892f,.58f,.475f},0xf6e7ce);
  for(int j=0;j<5;j++){
   float x=(j-2)*.155f;
   bun(head+V{x,-.433f+ab(x)*.54f,-.404f},{.267f,.452f,.254f},j%2?cream:white);
  }
  box(head+V{0,-.228f,-.524f},{.207f,.109f,.04f},0x752532);
  box(head+V{0,-.266f,-.55f},{.118f,.053f,.027f},0xe85b65);
  for(int i=-1;i<=1;i+=2){
   bun(head+V{i*.353f,-.01f,-.235f},{.152f,.214f,.19f},0xff976e);
   bun(head+V{i*.25f,-.061f,-.409f},{.201f,.152f,.136f},0xf47d67);
   bun(head+V{i*.386f,-.167f,-.241f},{.211f,.304f,.213f},white);
   box(head+V{i*.154f,.067f,-.459f},{.077f,.107f,.032f},ink);
   if(fine){
    box(head+V{i*.147f,.092f,-.482f},{.021f,.028f,.009f},white);
    rod(head+V{i*.076f,.15f,-.492f},head+V{i*.244f,.177f,-.46f},.056f,cream);
    for(int j=0;j<8;j++){
     float a=j*.785398f,b=a+.785398f;
     V c=head+V{i*.154f,.04f,-.503f};
     rod(c+V{.116f*cosf(a),.092f*sinf(a),0},c+V{.116f*cosf(b),.092f*sinf(b),0},.013f,gold,metal);
    }
   }
   rod(head+V{0,-.126f,-.533f},head+V{i*.242f,-.18f,-.566f},.106f,white);
   rod(head+V{i*.234f,-.18f,-.566f},head+V{i*.315f,-.144f,-.531f},.078f,white);
  }
  bun(head+V{0,-.046f,-.526f},{.215f,.16f,.158f},0xff986d);
  // Flopped cap and double fur brim keep the silhouette clear from behind.
  bun(head+V{0,.405f,.042f},{.966f,.457f,.897f},scarlet);
  bun(head+V{0,.274f,0},{1.04f,.181f,.973f},white);
  bun(head+V{.098f,.598f,.116f},{.688f,.304f,.614f},scarlet);
  rod(head+V{.192f,.667f,.16f},head+V{.506f,.605f,.296f},.241f,scarlet);
  rod(head+V{.465f,.616f,.277f},head+V{.603f,.417f,.342f},.16f,crimson);
  bun(head+V{.627f,.357f,.358f},{.283f,.274f,.284f},white);
 }

 void deer(int side,int rank)const{
  float a=wave+side*.7f+rank*2.282f,m=flying?1.f:0.f;
  V base{side*1.15f,.047f*m*sinf(a*2),rank?-7.4f:-4.8f};
  U fur=rank?0x9b5534:0x82462f,dark=0x552f26,tan=0xcd8b51;
  bun(base+V{0,.021f,0},{.566f,.638f,1.27f},fur);
  bun(base+V{0,-.003f,-.414f},{.56f,.721f,.534f},tan);
  rod(base+V{0,.12f,-.45f},base+V{0,.693f,-.788f},.361f,fur);
  rod(base+V{0,.082f,-.624f},base+V{0,.571f,-.878f},.191f,cream);
  rod(base+V{0,.413f,-.755f},base+V{0,.508f,-.562f},.16f,crimson,7,.459f);
  box(base+V{0,.291f,-.882f},{.138f,.143f,.139f},gold,metal);
  box(base+V{0,0,-.213f},{.606f,.654f,.133f},crimson);
  rod(base+V{0,.084f,.527f},base+V{0,.276f,.809f},.137f,cream);
  V head=base+V{0,.765f+.043f*m*sinf(a),-.844f};
  bun(head,{.444f,.454f,.503f},tan);
  bun(head+V{0,-.057f,-.263f},{.338f,.238f,.272f},0xefbe86);
  bool lead=side<0&&rank;
  bun(head+V{0,-.024f,-.414f},lead?V{.196f,.171f,.172f}:V{.139f,.12f,.131f},lead?0xff110d:ink,lead?lit:7);
  for(int i=-1;i<=1;i+=2){
   rod(head+V{.13f*i,.111f,.123f},head+V{.386f*i,.212f,.174f},.091f,fur);
   V root=head+V{.124f*i,.18f,.057f},fork=head+V{.249f*i,.462f,.192f};
   rod(root,fork,.065f,0x784024);
   rod(fork,head+V{.414f*i,.766f,.298f},.055f,0xa06032);
   rod(fork,head+V{.22f*i,.708f,.004f},.047f,0xac6738);
   if(nearby){
    rod(root+V{.055f*i,.133f,.06f},root+V{.06f*i,.306f,-.147f},.043f,0xc48745);
    rod(fork+V{.064f*i,.098f,.032f},fork+V{.261f*i,.173f,-.017f},.041f,0xc48745);
    box(head+V{i*.174f,.036f,-.185f},{.087f,.093f,.092f},ink);
    box(head+V{i*.18f,.052f,-.23f},{.022f,.024f,.015f},white);
    box(base+V{i*.317f,.095f,-.211f},{.05f,.121f,.128f},gold,metal);
    for(int j=0;j<3;j++)box(base+V{i*.282f,.12f-(j&1)*.077f,.057f+j*.154f},{.031f,.052f,.06f},cream);
   }
   for(int k=-1;k<=1;k+=2){
    float stride=i*k*sinf(a),lift=mx(0.f,i*k*cosf(a))*m;
    V hip=base+V{i*.173f,-.107f,k*.387f};
    V knee=hip+V{0,-.442f+m*(.112f+.129f*lift),m*(stride*.245f+.177f*k)};
    V hoof=hip+V{0,-.94f+m*(.232f+.28f*lift),m*(.483f*stride+.115f*k)};
    rod(hip,knee,.158f,fur);rod(knee,hoof,.101f,dark);
    if(nearby)box(hoof+V{0,.088f,0},{.128f,.106f,.119f},cream);
    box(hoof+V{0,-.035f,-.025f},{.146f,.126f,.194f},boot);
   }
  }
  if(!rank){
   V from=base+V{side*.307f,.105f,-.22f},last=from;
   for(int j=1;j<=6;j++){
    float u=j/6.f;
    V q=from+V{0,-.124f*sinf(u*3.14159f),-2.6f*u};
    rod(last,q,.041f,leather);last=q;
   }
  }
 }
 void magic()const{
  if(!flying||!nearby)return;
  V back=tr.inverse(norm(live.v)*-1);
  if(len(back)<.5f)back={0,0,1};
  for(int j=0;j<(fine?72:28);j++){
   U key=j*9371u+27;float age=t*.86f+Phys::noise(key);age-=fl(age);
   float size=(1-age)*(.023f+.061f*Phys::noise(key+4));
   float sign=j%2?1.f:-1.f;
   V q=V{sign*1.086f,-1,2.1f}+back*(age*clamp(len(live.v)*.45f,4,16))
      +V{(Phys::noise(key+2)-.5f)*age*2.4f,(Phys::noise(key+1)-.75f)*age*1.85f,0};
   U c=j%5?0xffb847:0x93ebff;
   box(q,{size,size,size},c,lit);
   if(j%5==0){
    box(q,{size*.32f,size*3.69f,size*.32f},cream,lit);
    box(q,{size*2.81f,size*.32f,size*.32f},cream,lit);
   }
  }
 }
};
}
void draw(){
 if(!live.ready)return;
 V v=live.p-camera.eye;float sq=dot(v,v);
 // The patrol covers the whole map. Keep its distant silhouette available
 // instead of making the team disappear at an arbitrary camera distance.
 if(!inView(v,19,sq))return;
 auto tr=live.orient();
 Art::Workshop w{live.p,tr,Art::angles(tr.x,tr.y,tr.z),sq<41*41,sq<96*96,sq<215*215,!live.grounded&&!live.crashed,simTick/60.f,live.phase};
 w.tub();
 if(w.full){w.gifts();if(!merseyMode||!live.crashed)w.santa();}
 else{
  w.box({0,.81f,-.62f},{1.16f,1.21f,.91f},Art::scarlet);
  w.box({0,1.56f,-.89f},{.867f,.711f,.745f},Art::cream);
  w.box({0,2.034f,-.84f},{.91f,.344f,.81f},Art::crimson);
 }
 for(int i=-1;i<=1;i+=2)for(int j=0;j<2;j++){
  if(w.full)w.deer(i,j);
  else{
   V p{i*1.15f,0,j?-7.4f:-4.8f};
   w.box(p,{.57f,.68f,1.351f},0x9b5534);
   w.rod(p+V{0,.15f,-.51f},p+V{0,.82f,-.93f},.396f,0xab6d44);
  }
 }
 w.magic();
}
}

