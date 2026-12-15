// Inside HighStreet. Local z runs north. All dimensions are measured from
// the finished slabs, including the gallery above the chapel's open nave.
namespace Tower {
constexpr U bone=0xe4cdab, ashlar=0xb99f7e, honey=0xc19356, pitch=0x352621,
 claret=0x791e34, indigo=0x253c5b, pine=0x185348, copper=0xbf7347,
 blue=0x21628b, enamel=0xe9dfc8, coal=0x1c2933, gilt=0xe6b759;
static F site(int id,int l,float x,float floor,float z){
 return {{x,floor,z},1,0,U(100*id+l),0};
}
// Carved lower registers and projecting chair rails. Face out of local -z.
static void dado(F f,int n,float step,float h,U c){
 float w=n*step;
 f.b(0,0,0,w,h,.088f,c,wood);
 for(int i=0;i<n;i++){
  float x=(i+.5f)*step-w*.5f;
  f.b(x,.124f,-.05f,step-.093f,h-.225f,.05f,tint(c,24),wood);
  f.b(x,.176f,-.083f,step-.19f,h-.33f,.025f,tint(c,9),wood);
 }
 f.b(0,0,-.06f,w,.108f,.12f,tint(c,-14),wood);
 f.b(0,h-.073f,-.067f,w,.084f,.134f,tint(c,26),wood);
 f.b(0,h-.105f,-.129f,w,.028f,.024f,honey,metal);
}
static void lancet(F f,float w,float h,U c){
 f.b(0,0,0,w,h,.078f,pitch,wood);
 f.b(0,.046f,-.05f,w-.075f,h-.085f,.036f,indigo,pane);
 for(int s=-1;s<=1;s+=2){
  f.b(s*w*.5f,-.067f,0,.116f,h+.14f,.24f,ashlar);
  f.b(s*w*.411f,.13f,-.084f,.042f,h-.26f,.028f,gilt,metal);
 }
 for(int k=0;k<4;k++){
  float y=.09f+k*(h-.18f)*.25f;
  f.b(0,y,-.079f,w-.12f,.039f,.045f,iron,metal);
  for(int j=-2;j<=2;j++){
   float span=(3-ab(float(j)))*w*.203f;
   f.b(0,y+(.1f+(j+2)*.16f)*(h-.18f)*.25f,-.082f,span,(h-.18f)*.039f,.022f,
       j==0?gilt:(k%2?c:0x5f92a4),pane);
  }
 }
 for(int i=0;i<2;i++)f.b(0,i*h-.06f,-.025f,w+.27f,.12f,.33f,bone);
}
// Stepped voussoirs follow the intrados, with an outer band of alternating stone.
static void arch(F f,float r,float rise,float depth){
 for(int i=0;i<18;i++){
  float x=(i+.5f)/18,y=rise*__builtin_sqrtf(1-x*x);
  float y1=rise*__builtin_sqrtf(1-(i+1)*(i+1)/324.f);
  for(int s=-1;s<=1;s+=2){
   f.b(s*x*r,y1,0,r/18+.003f,y-y1+.213f,depth,i%3?bone:ashlar);
   f.b(s*x*r,y+.168f,0,r/18+.004f,.111f,depth+.075f,i%2?honey:ashlar);
  }
 }
 f.b(0,rise-.15f,0,.29f,.51f,depth+.15f,bone);
}
static void banner(F f,U c,float h,int motif){
 f.b(0,h,0,2.1f,.083f,.085f,honey,wood);
 for(int s=-1;s<=1;s+=2){
  float reach=f.group/100==262?.546f:.885f;
  f.b(.86f*s,h-.043f,reach*.5f,.066f,.087f,reach,iron,metal);
 }
 f.b(0,.21f,0,1.67f,h-.21f,.068f,c,wood);
 for(int s=-1;s<=1;s+=2){
  f.b(.987f*s,h-.053f,0,.167f,.179f,.164f,gilt,metal);
  f.b(.74f*s,.15f,-.046f,.054f,h-.16f,.025f,gilt,metal);
  f.b(.642f*s,.19f,-.044f,.023f,h-.22f,.024f,honey,wood);
 }
 for(int i=-7;i<=7;i++){
  float y=.026f*ab(float(i));
  f.b(i*.11f,y,0,.111f,.22f-y,.067f,c,wood);
  f.b(i*.11f,y,-.046f,.112f,.044f,.035f,gilt,metal);
 }
 for(int a=0;a<2;a++){
  F q=f.sub(0,h*(.33f+.405f*a),-.049f);
  if((motif+a)%2){
   for(int j=-2;j<=2;j++)q.b(j*.2f,-.18f,0,.194f,j%2?.29f:.47f,.042f,gilt,metal);
   q.b(0,-.265f,0,.99f,.095f,.031f,bone,metal);
   for(int j=-1;j<=1;j++)q.b(j*.39f,-.111f,-.019f,.083f,.11f,.026f,pine,pane);
  }else{
   for(int i=0;i<8;i++)q.b(.223f*cosf(i*.785398f),.223f*sinf(i*.785398f)-.092f,0,.208f,.184f,.05f,bone,wood);
   q.b(0,-.108f,-.018f,.216f,.216f,.07f,gilt,metal);
  }
 }
}
static void corona(F f,float drop){
 f.b(0,-drop,0,.062f,drop,.062f,iron,metal);
 F a=f.sub(0,-drop,0);
 for(int j=0;j<4;j++){
  F s=a.sub(0,0,0,j);
  s.b(0,0,.7f,1.498f,.145f,.097f,iron,metal);
  s.b(0,.092f,.7f,1.52f,.042f,.128f,gilt,metal);
  s.b(0,0,.35f,.058f,.085f,.7f,iron,metal);
  for(int k=-1;k<=1;k++){
   F b=s.sub(.463f*k,.123f,.7f);
   b.b(0,0,0,.174f,.079f,.174f,honey,metal);
   b.b(0,.078f,0,.089f,.247f,.089f,cream,wood);
   b.b(0,.325f,0,.066f,.121f,.066f,ember,lamp);
  }
 }
 a.b(0,-.15f,0,.23f,.31f,.23f,gilt,metal);
}
static void hearth(F f,U c){
 f.b(0,0,-.48f,4.7f,.081f,1.52f,ashlar);
 f.b(0,.08f,-.13f,3.79f,2.54f,.37f,0x302525,brick);
 for(int s=-1;s<=1;s+=2){
  for(int j=0;j<8;j++)f.b(s*1.88f,.11f+.289f*j,-.425f,.64f,.285f,.91f,j%2?bone:ashlar);
  f.b(s*1.88f,2.398f,-.43f,.89f,.224f,1.055f,bone);
 }
 f.b(0,2.59f,-.416f,4.51f,.349f,.97f,ashlar);
 f.b(0,2.935f,-.498f,4.82f,.21f,1.16f,bone);
 for(int j=0;j<8;j++)f.b(0,3.145f+j*.455f,-.308f,4.17f-j*.265f,.458f,.734f,bone,brick);
 for(int i=0;i<4;i++)f.b(.12f*(i%2),.08f+i*.155f,-.697f,2.39f-.18f*i,.16f,.39f,tint(pitch,i*8),wood);
 for(int k=-5;k<=5;k++)f.b(k*.244f,.08f,-.979f,.055f,.68f,.073f,iron,metal);
 f.b(0,.657f,-.979f,2.586f,.083f,.093f,iron,metal);
 banner(f.sub(0,3.27f,-.725f),c,2.48f,1);
}
static void chapel(){
 F floor=site(262,2,1074,14.87f,-206);
 for(int s=-1;s<=1;s+=2){
  for(int j=0;j<4;j++){
   F bay=floor.sub(7.87f*s,2.51f,7.82f-j*4.55f,s>0?1:3);
   lancet(bay,.79f,3.25f,j%2?claret:pine);
   arch(bay.sub(0,3.22f,0),.484f,.49f,.2f);
  }
  for(int j=0;j<5;j++){
   F pew=floor.sub(2.48f*s,.56f,2-j*2.48f);
   pew.b(0,0,.067f,1.98f,.049f,.394f,claret,wood);
   pew.b(.59f*s,.049f,.062f,.277f,.05f,.306f,pitch,wood);
   pew.b(.59f*s,.099f,.062f,.037f,.009f,.179f,gilt,metal);
   pew.b(.59f*s,.099f,.1f,.119f,.009f,.034f,gilt,metal);
  }
  F g=site(262,3,1074,22.09f,-206);
  for(int j=0;j<6;j++){
   F bay=g.sub(8.144f*s,0,7.42f-4.45f*j,s>0?1:3);
   lancet(bay.sub(0,.974f,0),1.1f,2.32f,claret);
   arch(bay.sub(0,3.29f,0),.625f,.605f,.24f);
   dado(bay,4,.95f,.8f,walnut);
   bay.b(0,4.18f,-1.78f,.19f,.246f,3.52f,ashlar);
   bay.b(0,4.154f,-1.78f,.101f,.035f,3.514f,bone);
  }
 }
 // Suspended from the crown of the barrel, never supported on the void.
 for(int j=0;j<4;j++)corona(site(262,3,1074,28.39f,-213.5f+j*6.9f),2.847f);
}
// Two centrepieces, facing the long carpet. Scales accompany the two
// surviving coin presses below the organs on the next storey.
static void assay(F f){
 Landmarks::frame(f,4.26f,1.62f,.886f,walnut);
 f.b(0,.886f,0,4.055f,.029f,1.438f,pine,wood);
 F t=f.sub(0,.915f,.192f);
 t.b(0,0,0,.615f,.082f,.547f,pitch,wood);
 t.b(0,.081f,0,.12f,1.539f,.121f,gilt,metal);
 t.b(0,1.331f,0,2.628f,.086f,.098f,copper,metal);
 t.b(0,1.534f,0,.218f,.181f,.218f,gilt,metal);
 for(int s=-1;s<=1;s+=2){
  F tray=t.sub(1.122f*s,0,0);
  for(int j=-1;j<=1;j+=2){
   tray.b(.151f*j,.467f,0,.023f,.903f,.034f,gilt,metal);
   tray.b(0,.467f,j*.312f,.728f,.082f,.058f,gilt,metal);
  }
  tray.b(0,.428f,0,.733f,.058f,.637f,copper,metal);
  for(int j=0;j<5;j++)
   tray.b(-.254f+j*.127f,.482f,0,.11f,.164f-.028f*j,.322f,s>0?steel:gilt,metal);
  for(int k=0;k<3;k++){
   F die=t.sub(1.786f*s,0,.331f*k-.54f);
   die.b(0,0,0,.261f,.244f,.273f,iron,metal);
   die.b(0,.244f,0,.171f,.108f,.17f,honey,metal);
  }
 }
 Landmarks::folio(t.sub(-.773f,0,-.689f),claret);
 f.b(0,.392f,-.821f,2.739f,.486f,.08f,pitch,wood);
 f.text("ASSAY OFFICE",0,.536f,-.874f,.19f,gilt,.89f,metal);
}
static void audience(F f){
 f.b(0,0,0,4.747f,.136f,2.384f,walnut,wood);
 f.b(0,.134f,0,4.213f,.153f,2.083f,honey,wood);
 f.b(0,.286f,0,4.076f,.029f,1.97f,claret,wood);
 f.b(0,.315f,.71f,3.952f,3.723f,.169f,pitch,wood);
 for(int i=-10;i<=10;i++)f.b(i*.181f,.346f,.575f,.183f,3.479f,.103f,i%2?claret:0x8b2538,wood);
 for(int s=-1;s<=1;s+=2)for(int q=-1;q<=1;q+=2){
  F postFrame=f.sub(1.871f*s,.312f,.814f*q);
  postFrame.b(0,0,0,.157f,3.738f,.16f,walnut,wood);
  for(int j=0;j<5;j++)postFrame.b(0,.054f+.857f*j,0,.211f,.126f,.212f,gilt,metal);
 }
 f.b(0,4.043f,0,4.227f,.196f,2.123f,walnut,wood);
 f.b(0,4.211f,0,4.37f,.091f,2.184f,gilt,metal);
 for(int j=-7;j<=7;j++)f.b(.276f*j,4.298f,0,.231f,j%2?.158f:.316f,2.046f,honey,wood);
 Landmarks::frame(f.sub(0,.315f,-.098f),1.248f,.931f,.546f,walnut);
 f.b(0,.861f,-.098f,1.21f,.146f,.904f,indigo,wood);
 f.b(0,.86f,.346f,1.217f,1.015f,.142f,honey,wood);
 f.b(0,1.005f,.247f,1.104f,.793f,.083f,indigo,wood);
 for(int j=-1;j<=1;j+=2){
  f.b(.59f*j,.861f,-.465f,.106f,.431f,.116f,honey,wood);
  f.b(.59f*j,1.285f,-.058f,.134f,.095f,.94f,gilt,metal);
 }
 banner(f.sub(0,1.921f,.468f),indigo,1.812f,1);
}
static void keep(int l){
 F f=site(262,l,1060,.43f+l*7.22f,-206);
 constexpr U livery[]={claret,pine,indigo,0x613656};
 U c=livery[l];
 bool east=l<2;
 if(l==0)assay(f.sub(6.636f,0,0,1));
 if(l==1)audience(f.sub(7.464f,0,0,1));
 if(!east){
  // The wall at the side of the chapel has an offset opening near
  // its southern end. Stop the gallery well short of the doorway.
  for(int j=0;j<3;j++){
   F a=f.sub(5.105f,0,7.732f-j*5.276f,1);
   dado(a,6,.873f,1.274f,pitch);
   for(int q=-1;q<=1;q+=2){
    a.b(q*2.428f,1.245f,-.081f,.205f,3.233f,.291f,ashlar);
    a.b(q*2.428f,4.364f,-.081f,.338f,.204f,.373f,bone);
   }
   arch(a.sub(0,4.507f,-.095f),2.393f,1.533f,.329f);
   if(j==1)banner(a.sub(0,1.655f,-.113f),c,3.654f,l);
   else{
    print(a.sub(0,1.746f,.013f),3.739f,2.321f,l*61+j);
    a.b(0,4.11f,-.083f,3.971f,.101f,.284f,walnut,wood);
    a.b(0,4.049f,-.166f,3.67f,.061f,.088f,ember,lamp);
   }
  }
 }
 float end=19.17f+.28f*l;
 // The ground-floor arch opens onto the ward. Keep the line through
 // to the high table and the western stair landings unobstructed.
 for(int s=-1;s<=1;s+=2){
  F endWall=f.sub(0,0,s*(end-.025f),s>0?0:2);
  for(int k=-1;k<=1;k+=2){
   if(!east&&s*k>0)continue;
   for(int j=0;j<3;j++){
    F bay=endWall.sub(k*(7.01f+5.39f*j),0,0);
    dado(bay,5,1.071f,1.433f,walnut);
    for(int t=-1;t<=1;t+=2){
     F pier=bay.sub(t*2.481f,0,-.199f);
     pier.b(0,0,0,.368f,4.37f,.43f,ashlar);
     pier.b(0,0,0,.471f,.32f,.493f,bone);
     pier.b(0,4.137f,0,.497f,.274f,.535f,bone);
    }
    arch(bay.sub(0,4.4f,-.163f),2.414f,1.755f,.41f);
    if(j==1){
     lancet(bay.sub(0,1.866f,-.074f),1.25f,3.051f,c);
     arch(bay.sub(0,4.925f,-.08f),.692f,.721f,.291f);
    }else banner(bay.sub(0,1.732f,-.093f),j?indigo:c,3.51f,j+l+(s>0));
   }
  }
  if(s<0&&l>0)hearth(endWall,c);
  if(s>0){
   dado(endWall,8,1.055f,1.57f,pitch);
   for(int k=-1;k<=1;k+=2)banner(endWall.sub(3.1f*k,1.37f,-.46f),c,1.71f,l);
  }
  if(s>0&&!east)continue;
  // Bind the existing piers into the trusswork and frame the original
  // tapestries between the pilasters, leaving their colours visible.
  for(int j=-2;j<=2;j++){
   F wall=f.sub(22.692f*s,0,j*6.81f,s>0?1:3);
   dado(wall,7,.968f,1.273f,pitch);
   for(int q=-1;q<=1;q+=2){
    F p=wall.sub(q*2.23f,0,-.359f);
    p.b(0,0,0,.357f,4.961f,.387f,bone);
    p.b(0,0,0,.491f,.456f,.51f,ashlar);
    p.b(0,4.727f,0,.548f,.268f,.555f,ashlar);
    p.b(0,2.542f,-.269f,.185f,.179f,.412f,iron,metal);
    p.b(0,2.714f,-.371f,.192f,.461f,.176f,ember,lamp);
    p.b(0,3.175f,-.371f,.274f,.083f,.274f,iron,metal);
   }
   arch(wall.sub(0,4.946f,-.348f),2.18f,1.389f,.423f);
  }
  for(int q=-1;q<=1;q+=2){
   F col=f.sub(9.54f*s,0,q*11.24f);
   for(int i=0;i<4;i++){
    float a=1.561f+i*.154f;
    col.b(0,5.23f+i*.219f,0,a,.219f,a,i%2?bone:ashlar);
   }
   col.b(0,6.1f,0,1.707f,.689f,6.79f,walnut,wood);
   col.b(0,.02f,0,1.604f,.33f,1.63f,ashlar);
  }
 }
 // Longitudinal oak joists terminate against each beam. Leave the full
 // stair aperture at x=-5.5 and both of the existing glazed cabinets.
 for(int j=-7;j<=(east?7:1);j++){
  float x=j*2.827f;
  if(j==-2)continue;
  f.b(x,6.435f,0,.245f,.355f,2*end,walnut,wood);
  for(int k=-2;k<=2;k++)if(k||ab(x)<12.5f)
   f.b(x,6.342f,k*7.46f,.103f,.102f,k==0?13.95f:6.861f,honey,wood);
 }
 for(int k=-2;k<=2;k++){
  if(!k)continue;
  float z=k*7.46f;
  f.b(east?0:-9,6.039f,z,east?44.95f:27.66f,.105f,.394f,pitch,wood);
  for(int j=-3;j<=(east?3:0);j++){
   F boss=f.sub(5.64f*j,6.004f,z);
   boss.b(0,0,0,.728f,.167f,.697f,honey,wood);
   boss.b(0,-.052f,0,.411f,.062f,.388f,gilt,metal);
  }
 }
 for(int k=-1;k<=1;k++)corona(f.sub(0,k?6.009f:6.434f,k*7.46f),1.536f);
 f.b(0,0,0,4.304f,.023f,33.65f,c,wood);
 for(int s=-1;s<=1;s+=2){
  f.b(1.968f*s,.023f,0,.075f,.011f,33.64f,gilt,metal);
  f.b(1.803f*s,.023f,0,.035f,.009f,33.64f,bone,wood);
  for(int i=-16;i<=16;i++){
   f.b(1.589f*s,.023f,i,.172f,.009f,.172f,honey,wood);
   f.b(1.589f*s,.023f,i,.075f,.011f,.351f,gilt,metal);
  }
 }
}

// Bridge exhibition: run the blue steel from the road halls, through
// both towers and out along the glazed spans. The landings face west.
static void dial(F f,float r,float a){
 f.b(0,-r*.37f,.057f,.135f,r*.74f,.162f,copper,metal);
 for(int i=-6;i<=6;i++){
  float y=i*r/6.5f,w=2*__builtin_sqrtf(r*r-y*y);
  f.b(0,y-r*.081f,0,w,.163f*r,.082f,gilt,metal);
  f.b(0,y*.82f-r*.066f,-.046f,w*.82f,.135f*r,.031f,enamel,wood);
 }
 for(int i=0;i<=10;i++){
  float t=-.52f+.4189f*i;
  f.b(.68f*r*cosf(t),r*(.68f*sinf(t)-.054f),-.068f,.1f*r,.123f*r,.021f,i<2?red:coal,metal);
 }
 for(int i=0;i<8;i++)f.b(i*.078f*r*cosf(a),i*.078f*r*sinf(a)-.05f*r,-.083f,.101f*r,.101f*r,.048f,coal,metal);
 f.b(0,-.113f*r,-.097f,.226f*r,.226f*r,.088f,copper,metal);
}
static void steelBeam(F f,float w,U c){
 f.b(0,0,0,w,.276f,.126f,c,metal);
 for(int s=0;s<2;s++)f.b(0,.248f*s,0,w,.052f,.289f,tint(c,-15),metal);
 for(int j=-8;j<=8;j++){
  float x=w*.055f*j;
  f.b(x,.111f,0,.061f,.061f,.168f,steel,metal);
  if(!(j%4))f.b(x,.036f,0,.113f,.206f,.206f,tint(c,29),metal);
 }
}
static void knee(F f,int side,U c){
 for(int i=0;i<7;i++){
  float d=.153f*i;
  f.b(side*(.19f+d),-1.122f+d,0,.226f,.33f,.181f,c,metal);
  f.b(side*(.19f+d),-1.018f+d,0,.063f,.066f,.211f,steel,metal);
 }
}
static void generator(F f,bool tank){
 f.b(0,0,0,3.528f,.161f,1.201f,coal,metal);
 f.b(0,.158f,0,3.477f,.074f,1.165f,gilt,metal);
 for(int s=-1;s<=1;s+=2){
  F m=f.sub(.851f*s,.228f,0);
  if(tank){
   // The counterweight stack is shown in section around a bright ram.
   for(int j=0;j<9;j++){
    float x=(j-4)*.125f;
    m.b(x,0,0,.128f,1.752f,2*__builtin_sqrtf(.335f-x*x),pine,metal);
   }
   for(int j=0;j<5;j++)m.b(0,.062f+.403f*j,0,1.185f,.086f,1.186f,j%2?coal:copper,metal);
   m.b(0,1.74f,0,.371f,.93f,.371f,steel,metal);
   m.b(0,2.568f,0,1.27f,.231f,.617f,pine,metal);
   for(int q=-1;q<=1;q+=2)m.b(.59f*q,0,0,.088f,2.67f,.142f,gilt,metal);
   dial(m.sub(0,1.465f,-.646f),.204f,1.37f+.43f*s);
  }else{
   for(int i=-8;i<=8;i++){
    float y=.08f*i;
    m.b(0,.753f+y,0,2*__builtin_sqrtf(.5041f-y*y),.083f,1.04f,tint(coal,i*2),metal);
   }
   for(int j=0;j<28;j++){
    float a=.2244f*j;
    m.b(.571f*cosf(a),.748f+.571f*sinf(a),-.526f,.08f,.078f,.065f,copper,metal);
   }
   m.b(0,.429f,-.572f,.69f,.637f,.113f,iron,metal);
   m.b(0,.488f,-.639f,.566f,.51f,.031f,pitch,metal);
   for(int j=-2;j<=2;j++)m.b(j*.092f,.614f,-.658f,.041f,.232f,.028f,0xd16533,lit);
   m.b(0,1.432f,.26f,.402f,1.536f,.391f,coal,metal);
   for(int k=0;k<4;k++)m.b(0,1.529f+k*.434f,.26f,.529f,.072f,.511f,copper,metal);
   m.b(0,1.429f,-.274f,.105f,.491f,.102f,gilt,metal);
   dial(m.sub(0,1.879f,-.362f),.275f,1.51f+s*.737f);
  }
 }
}
// Low plinths along the stair return carry the engineering exhibits.
static void diver(F f){
 for(int s=-1;s<=1;s+=2){
  f.b(.193f*s,0,-.056f,.273f,.179f,.435f,pitch,metal);
  f.b(.193f*s,.175f,0,.238f,.736f,.306f,0xc9aa74,wood);
  f.b(.193f*s,.319f,0,.263f,.058f,.324f,copper,metal);
  f.b(.432f*s,.742f,.025f,.205f,.745f,.294f,0xc9aa74,wood);
  f.b(.432f*s,.69f,.025f,.222f,.087f,.317f,gilt,metal);
  f.b(.432f*s,.516f,-.022f,.208f,.182f,.314f,pitch,wood);
 }
 f.b(0,.807f,0,.661f,.739f,.418f,0xd1bb87,wood);
 f.b(0,.893f,0,.69f,.114f,.451f,pitch,wood);
 f.b(0,1.195f,-.23f,.405f,.299f,.11f,coal,metal);
 f.b(0,1.488f,0,.835f,.127f,.534f,copper,metal);
 for(int i=-4;i<=4;i++){
  float d=.554f-.014f*i*i;
  f.b(0,1.816f+i*.051f,0,d,.052f,d,tint(copper,6*i),metal);
 }
 f.b(0,1.719f,-.287f,.348f,.315f,.092f,gilt,metal);
 f.b(0,1.754f,-.34f,.276f,.242f,.029f,indigo,pane);
 for(int i=-1;i<=1;i++)f.b(i*.08f,1.754f,-.36f,.016f,.242f,.013f,copper,metal);
 f.b(.282f,1.762f,0,.17f,.118f,.107f,gilt,metal);
}
static void model(F f,bool river){
 f.b(0,0,0,3.191f,.074f,.786f,blue,pane);
 if(river){
  for(int i=0;i<5;i++)f.b(0,.073f+i*.071f,0,1.92f+i*.203f,.074f,.517f,i<2?ox:coal,metal);
  f.b(0,.431f,0,2.716f,.073f,.576f,honey,wood);
  f.b(.213f,.501f,0,1.49f,.301f,.439f,enamel,wood);
  for(int i=-4;i<5;i++)f.b(.213f+.146f*i,.581f,-.219f,.093f,.117f,.036f,indigo,pane);
  f.b(.213f,.801f,0,1.589f,.045f,.514f,coal,metal);
  for(int s=-1;s<=1;s+=2){
   f.b(.298f*s,.846f,0,.221f,.419f,.222f,ox,metal);
   f.b(.298f*s,1.262f,0,.232f,.097f,.232f,coal,metal);
   f.b(1.081f*s,.501f,0,.036f,.944f,.035f,walnut,wood);
   f.b(1.081f*s+.122f,1.266f,0,.233f,.159f,.02f,s<0?red:blue,wood);
  }
 }else{
  f.b(0,.374f,0,3.073f,.095f,.431f,blue,metal);
  for(int s=-1;s<=1;s+=2){
   f.b(.716f*s,.069f,0,.296f,1.216f,.507f,bone,brick);
   for(int j=0;j<6;j++){
    float a=6-j;
    f.b(.716f*s,1.282f+j*.064f,0,.052f*a,.068f,.084f*a,slate,metal);
    f.b(s*(.849f+j*.119f),1.072f-j*.09f,0,.126f,.127f,.064f,blue,metal);
    f.b(s*(.849f+j*.119f),.455f,0,.026f,.636f-j*.09f,.028f,enamel,metal);
   }
   for(int j=0;j<4;j++)f.b(.716f*s,.541f+j*.164f,-.26f,.133f,.119f,.023f,coal,pane);
  }
  f.b(0,1.095f,0,1.184f,.091f,.326f,blue,metal);
  for(int j=-5;j<=5;j++)f.b(.105f*j,1.182f,0,.036f,.117f,.296f,enamel,metal);
  f.b(0,1.295f,0,1.184f,.042f,.329f,blue,metal);
 }
}
static void station(F f,int type,U c){
 constexpr const char* labels[]={"BOILERS","ACCUMULATORS","RIVER DIVERS","THE POOL","BASCULES","LIFT CONTROL","DRAUGHTS","TIDE GAUGE","RIVER TRAFFIC","HIGH WALK"};
 f.b(0,0,.544f,3.741f,3.435f,.097f,c,metal);
 for(int s=-1;s<=1;s+=2){
  f.b(1.804f*s,0,.403f,.109f,3.497f,.302f,coal,metal);
  for(int k=0;k<9;k++)f.b(1.806f*s,.145f+.375f*k,.24f,.061f,.057f,.051f,gilt,metal);
 }
 f.b(0,3.11f,.319f,3.549f,.409f,.382f,coal,metal);
 f.b(0,3.087f,.131f,3.546f,.036f,.065f,gilt,metal);
 f.b(0,3.029f,.182f,3.368f,.06f,.084f,ember,lamp);
 f.text(labels[type],0,3.207f,.115f,.215f,enamel,.88f,wood);
 if(type<2){generator(f.sub(0,0,-.129f),type==1);return;}
 float h=type==2?.399f:.891f;
 F bench=f.sub(0,h,-.074f);
 dado(f.sub(0,0,-.482f),5,.686f,h,walnut);
 f.b(0,0,0,3.41f,h-.05f,.921f,pitch,wood);
 bench.b(0,-.057f,0,3.532f,.11f,1.102f,honey,wood);
 if(type==2){
  diver(bench.sub(0,.052f,0));
  for(int s=-1;s<=1;s+=2){
   F q=bench.sub(1.19f*s,.052f,0);
   q.b(0,0,0,.636f,.514f,.582f,walnut,wood);
   for(int i=-1;i<=1;i+=2)q.b(i*.225f,0,0,.068f,.545f,.61f,gilt,metal);
   for(int j=0;j<8;j++)q.b(0,.54f+.062f*j,0,.423f,.065f,.402f,j%2?honey:oak,wood);
  }
 }else if(type==5||type==7){
  for(int j=-2;j<=2;j++){
   F q=bench.sub(.653f*j,.05f,0);
   q.b(0,0,.323f,.574f,1.873f,.27f,pine,metal);
   dial(q.sub(0,1.519f,.126f),.247f,1.332f+.491f*j);
   if(type==5){
    q.b(0,.083f,.17f,.096f,1.03f,.092f,steel,metal);
    q.b(0,.081f,.09f,.324f,.179f,.181f,copper,metal);
    Landmarks::wheel(q.sub(0,.787f,.012f),.192f,ox,false);
   }else{
    q.b(0,.114f,.155f,.132f,1.013f,.084f,coal,metal);
    q.b(0,.124f,.099f,.072f,.637f+.143f*j,.035f,glass,pane);
    for(int k=0;k<11;k++)q.b(.136f,.142f+.089f*k,.148f,k%5?.064f:.143f,.014f,.087f,enamel,metal);
   }
   q.b(0,0,-.224f,.431f,.1f,.32f,coal,metal);
   for(int i=-1;i<=1;i++)q.b(.126f*i,.098f,-.224f,.076f,.055f,.076f,i==j?red:gilt,metal);
  }
 }else if(type==6){
  bench.b(0,.22f,.51f,3.049f,1.734f,.148f,indigo,wood);
  for(int j=-6;j<=6;j++)bench.b(.227f*j,.254f,.423f,.012f,1.627f,.022f,steel,metal);
  for(int k=-3;k<=3;k++)bench.b(0,1.063f+k*.225f,.423f,2.948f,.011f,.022f,steel,metal);
  for(int j=-8;j<=8;j++)bench.b(j*.164f,.59f+.011f*j*j,.399f,.167f,.081f,.031f,bone,metal);
  Landmarks::folio(bench.sub(0,.053f,-.143f),pine);
  Landmarks::lampStand(bench.sub(1.134f,.053f,.035f),pine);
  books(bench.sub(-1.103f,.053f,0),8,.105f,17);
 }else model(bench.sub(0,.053f,0),type==3||type==8);
}
static void pier(int id,int l,int side){
 F f=site(id,l,940+side*14.2f,.34f+4.6f*l,id==314?-9:57);
 bool open=l==0||l==9;
 U c=l<2?pine:l<6?indigo:blue;
 // Do not mirror the stair slot: it is west of centre in *both* piers.
 // The road parapets also pass through the lowermost halls.
 for(int s=-1;s<=1;s+=2){
  float z=6.856f*s;
  F west=f.sub(-4.28f,0,z,3);
  if(s<0){

   int type=l;
   if(id==315&&l<8)type^=1;
   if(side>0&&l>1&&l<8)type=2+(type-2+3)%6;
   station(west,type,c);
  }else{
   // Narrow display return alongside the original machinery and paintings.
   F a=west.sub(0,0,.52f);
   dado(a,5,.744f,1.06f,pitch);
   a.b(0,1.18f,0,3.504f,1.914f,.153f,c,metal);
   for(int j=-1;j<=1;j++){
    F panel=a.sub(j*1.09f,1.321f,-.104f);
    if(l<2){
     panel.b(0,0,0,.122f,1.668f,.121f,copper,metal);
     dial(panel.sub(0,1.201f,-.119f),.35f,.96f+j*.63f);
     Landmarks::wheel(panel.sub(0,.438f,-.119f),.221f,ox,false);
    }else print(panel,.974f,1.58f,id+j+l*7+side);
   }
   a.b(0,3.077f,-.061f,3.706f,.1f,.354f,honey,wood);
   a.b(0,3.012f,-.177f,3.32f,.066f,.083f,ember,lamp);
  }
  F east=f.sub(4.79f,0,z,1);
  east.b(0,2.626f,0,3.669f,.721f,.174f,c,metal);
  east.b(0,2.569f,-.085f,3.692f,.061f,.115f,gilt,metal);
  east.text(id==314?"NORTH TOWER":"SOUTH TOWER",0,2.81f,-.1f,.271f,enamel,.79f,wood);
  for(int q=-1;q<=1;q+=2){
   F a=f.sub(q*4.695f,0,4.672f*s);
   a.b(0,0,0,.291f,4.259f,.22f,c,metal);
   for(int j=0;j<3;j++)a.b(0,.081f+j*1.804f,0,.326f,.123f,.292f,gilt,metal);
  }
  for(int j=0;j<2;j++){
   F girder=f.sub(0,3.847f,s*(4.673f+j*3.958f));
   steelBeam(girder,9.729f,c);
   for(int k=-1;k<=1;k+=2)knee(girder.sub(k*4.762f,0,0),-k,c);
  }
  F end=f.sub(0,0,9.902f*s,s>0?0:2);
  if(!open){
   for(int j=-2;j<=2;j++)end.b(1.133f*j,0,0,.068f,3.537f,.144f,c,metal);
   for(int k=0;k<2;k++)end.b(0,.793f+1.973f*k,0,5.061f,.078f,.174f,c,metal);
   end.b(0,.771f,-.102f,5.174f,.081f,.23f,walnut,wood);
  }
  end.b(0,3.464f,-.201f,5.069f,.378f,.452f,c,metal);
  char level[]="LEVEL 0";level[6]=char('0'+l);
  end.text(l==9?(s==(id==314?-1:1)?"WALKWAYS":"RIVER VIEW"):l?level:"ENGINE HALL",0,3.519f,-.438f,.244f,enamel,.85f,wood);
  for(int j=-3;j<=3;j++){
   float x=1.21f*j;
   f.b(x,4.159f,s*7.191f,.094f,.108f,5.91f,coal,metal);
   f.b(x,4.115f,s*7.191f,.049f,.057f,5.91f,j%2?copper:steel,metal);
  }
  // Inlaid border stops before each landing. No strip crosses a stair.
  for(int j=0;j<2;j++){
   float p=4.55f+j*.187f;
   f.b(0,0,s*p,8.957f,.013f,j?.099f:.054f,j?blue:gilt,metal);
   f.b(s*(2.92f+.149f*j),0,z,.075f,.016f,4.41f,j?blue:gilt,metal);
  }
 }
 dado(f.sub(-4.818f,0,0,3),10,.829f,1.013f,pitch);
 for(int k=-2;k<=2;k++){
  F p=f.sub(-4.803f,0,k*1.653f,3);
  p.b(0,1.234f,0,1.371f,2.167f,.132f,c,metal);
  p.b(0,1.338f,-.073f,1.205f,1.964f,.055f,coal,metal);
  for(int j=0;j<4;j++)p.b(0,1.646f+j*.421f,-.106f,1.118f,.042f,.032f,copper,metal);
  for(int j=-1;j<=1;j++)p.b(j*.365f,1.358f,-.125f,.046f,1.934f,.029f,steel,metal);
  p.b(0,3.446f,-.061f,1.402f,.092f,.267f,iron,metal);
  p.b(0,3.388f,-.138f,1.274f,.064f,.064f,ember,lamp);
 }
 // Parallel pipe runs and clipped pendants above the broad passage.
 for(int j=0;j<4;j++)f.b(1.108f+j*.48f,3.924f,0,.134f,.139f,9.151f,j%2?copper:c,metal);
 for(int k=-2;k<=2;k++){
  F a=f.sub(1.863f,0,1.847f*k);
  a.b(0,3.874f,0,2.008f,.388f,.066f,iron,metal);
  if(!(k%2))mount(a,3.888f,enamel,true);
 }
}
static void walkway(int side){
 F f=site(313,0,940+side*14.2f,41.74f,24);
 for(int j=-5;j<=5;j++){
  F q=f.sub(0,3.597f,j*4.22f);
  steelBeam(q,6.589f,blue);
  for(int k=-1;k<=1;k+=2){
   knee(q.sub(k*3.273f,0,0),-k,blue);
   F r=q.sub(k*1.57f,.289f,0);
   r.b(0,0,0,.262f,.164f,.44f,coal,metal);
   r.b(0,-.11f,0,.16f,.119f,.287f,enamel,lamp);
  }
 }
 for(int j=-6;j<=6;j++)f.b(j*.484f,3.942f,0,.067f,.11f,45.18f,j%2?enamel:blue,metal);
 for(int s=-1;s<=1;s+=2){
  for(int j=0;j<2;j++)f.b((1.69f+j*.136f)*s,0,0,.073f,.019f,45.18f,j?blue:gilt,metal);
  F a=f.sub(0,2.981f,19.606f*s,s>0?0:2);
  a.b(0,0,0,3.179f,.526f,.129f,indigo,metal);
  a.b(0,0,-.073f,3.191f,.037f,.027f,gilt,metal);
  a.text(s>0?"NORTH TOWER":"SOUTH TOWER",0,.149f,-.078f,.229f,enamel,.88f,wood);
  for(int k=-1;k<=1;k+=2)a.b(k*1.331f,.519f,0,.057f,.551f,.06f,steel,metal);
 }
}

// A row of occupied lodgings on each side of the inner ward. Retain
// the source beds, sofas, worktops and individual room colour schemes.
static void quarters(int index){
 constexpr U fabric[]={pine,claret,indigo,0x74354c,0x234b57,0x845437};
 constexpr const char* names[]={"MINT HOUSE","WARDERS","THE LIBRARY","THE KEYS","RAVEN COURT","ARCHIVES"};
 int id=(index<3?246:259)+index%3;
 F f=site(id,0,index<3?1017.19f:1102.81f,.48f,-225.41f+19.41f*(index%3));
 U c=fabric[index];
 for(int j=-4;j<=4;j++){
  float x=j*2.094f;
  f.b(x,3.664f,0,.17f,.196f,13.25f,walnut,wood);
  f.b(x,3.641f,0,.085f,.033f,13.25f,oak,wood);
 }
 for(int j=-2;j<=2;j++){
  for(int s=-1;s<=1;s+=2)f.b(s*4.561f,3.557f,2.653f*j,9.12f,.105f,.191f,pitch,wood);
 }
 for(int s=-1;s<=1;s+=2){
  F wall=f.sub(9.144f*s,0,0,s>0?1:3);
  dado(wall,13,.91f,1.205f,walnut);
  wall.b(0,3.337f,0,11.978f,.223f,.24f,pitch,wood);
  wall.b(0,3.301f,-.113f,11.978f,.056f,.074f,honey,wood);
  for(int k=-2;k<=2;k++){
   F a=wall.sub(k*2.324f,0,-.09f);
   a.b(0,1.196f,0,.134f,2.193f,.121f,walnut,wood);
   if(k<2&&!(s>0&&(k==0||k==1))&&!(s<0&&k>=-1&&k<1))print(a.sub(1.162f,1.54f,.098f),1.682f,1.367f,k+index*9+s);
  }
  F front=f.sub(4.98f*s,0,-6.541f,2);
  dado(front,8,.934f,.697f,pitch);
  for(int j=-2;j<=2;j++)front.b(1.495f*j,.747f,0,.051f,2.468f,.054f,pitch,wood);
  front.b(0,2.641f,0,7.546f,.052f,.058f,walnut,wood);
  front.b(0,3.134f,-.054f,7.63f,.135f,.214f,c,wood);
  for(int k=0;k<6;k++){
   float x=s*(3.205f+.093f*k);
   front.b(x,.786f,-.158f-.043f*(k%2),.104f,2.394f,.088f,tint(c,k%2?19:0),wood);
  }
 }
 // Four-poster frame and gathered bed hangings. All four legs fall
 // outside the original mattress and inside the bedroom partition.
 F bed=f.sub(-1.95f,0,3.15f);
 for(int s=-1;s<=1;s+=2){
  for(int k=-1;k<=1;k+=2){
   F postFrame=bed.sub(1.625f*s,0,1.948f*k);
   postFrame.b(0,0,0,.127f,2.803f,.129f,walnut,wood);
   for(int j=0;j<4;j++)postFrame.b(0,.061f+j*.86f,0,.169f,.093f,.17f,honey,wood);
   for(int i=0;i<5;i++)postFrame.b(-.011f*s,.34f,k*(-.173f-i*.093f),.081f+.042f*(i%2),2.352f,.099f,tint(c,18*(i%2)),wood);
  }
  F rail=bed.sub(s*1.624f,2.643f,0);
  rail.b(0,0,0,.204f,.157f,4.109f,pitch,wood);
  rail.b(0,-.063f,0,.211f,.067f,4.103f,honey,wood);
  bed.b(0,2.629f,1.949f*s,3.353f,.175f,.169f,walnut,wood);
  bed.b(0,2.491f,1.949f*s,3.331f,.142f,.153f,c,wood);
 }
 bed.b(0,2.804f,0,3.546f,.086f,4.228f,walnut,wood);
 bed.b(0,2.751f,0,3.147f,.054f,3.744f,c,wood);
 // A writing alcove faces the daylight, with a fitted linen press opposite.
 F desk=f.sub(-6.269f,0,5.537f);
 Landmarks::frame(desk,2.931f,1.016f,.825f,walnut);
 Landmarks::folio(desk.sub(-.26f,.825f,0),c);
 Landmarks::lampStand(desk.sub(1.021f,.825f,.14f),pine);
 books(desk.sub(-1.019f,.825f,.138f),7,.085f,index*23);
 seat(desk.sub(-.19f,0,-.83f),c);
 F press=f.sub(-8.474f,0,1.29f,3);
 press.b(0,0,0,3.971f,2.58f,.726f,walnut,wood);
 press.b(0,2.58f,0,4.151f,.141f,.883f,honey,wood);
 for(int j=-2;j<=2;j++){
  F q=press.sub(j*.776f,.134f,-.381f);
  q.b(0,0,0,.742f,2.324f,.061f,oak,wood);
  for(int k=0;k<2;k++)q.b(0,.065f+1.137f*k,-.051f,.626f,1.035f,.051f,walnut,wood);
  q.b(.216f,1.071f,-.108f,.063f,.219f,.076f,gilt,metal);
 }
 f.b(-6.077f,0,1.61f,3.312f,.016f,5.097f,c,wood);
 for(int k=-1;k<=1;k+=2)f.b(-6.077f+k*1.448f,.016f,1.61f,.067f,.009f,5.026f,honey,wood);
 // The lit signs are on the existing outside fascia.
 f.b(0,3.179f,-7.665f,5.908f,.57f,.113f,c,metal);
 f.text(names[index],0,3.289f,-7.729f,.332f,enamel,.848f,wood);
 F kitchen=f.sub(4.29f,1,1.56f);
 for(int i=-1;i<=1;i+=2){
  F place=kitchen.sub(1.023f*i,0,.024f);
  place.b(0,0,0,.427f,.013f,.827f,c,wood);
  place.b(0,.013f,0,.388f,.039f,.388f,porcelain);
  place.b(0,.052f,0,.314f,.01f,.325f,bone);
  mug(place.sub(.121f,.013f,.324f),cream);
 }
 for(int j=0;j<4;j++){
  F a=f.sub(2.061f+.977f*j,0,5.368f);
  a.b(0,.14f,0,.889f,.563f,.036f,walnut,wood);
  a.b(0,.553f,-.029f,.348f,.051f,.062f,gilt,metal);
 }
 // Side walls of the dining recess, retaining its offset doorway.
 dado(f.sub(.679f,0,1.81f,3),8,.88f,1.102f,pitch);
 print(f.sub(.678f,1.394f,1.65f,3),2.171f,1.489f,index+14);
 f.b(5.223f,2.911f,-1.928f,2.071f,.171f,.375f,pitch,wood);
 for(int s=-1;s<=1;s+=2)f.b(5.233f+s*1.004f,0,-1.931f,.153f,2.911f,.334f,walnut,wood);
}
// The surrounding turrets are solid. Continue the keep's heraldry at
// the open south gate instead of putting rooms inside the wall cores.
static void gate(){
 for(int s=-1;s<=1;s+=2){
  F face=site(249,0,1060,0,-145).sub(0,0,2.39f*s,s>0?2:0);
  arch(face.sub(0,4.015f,0),5.997f,3.263f,.438f);
  for(int j=-1;j<=1;j+=2){
   F a=face.sub(5.923f*j,0,0);
   a.b(0,0,0,.55f,4.231f,.561f,ashlar);
   a.b(0,3.847f,0,.748f,.293f,.714f,bone);
  }
 }
 for(int j=-1;j<=1;j+=2){
  F bannerFace=site(j<0?244:257,0,1060+j*11.41f,0,-138.748f);
  banner(bannerFace.sub(0,6.191f,0),j<0?claret:indigo,5.943f,j<0);
 }
}
static void generate(int count){
 (void)count;
 for(int i=0;i<6;i++)quarters(i);
 for(int l=0;l<4;l++)keep(l);
 chapel();gate();
 for(int side=-1;side<=1;side+=2){
  for(int id=314;id<=315;id++)for(int l=0;l<10;l++)pier(id,l,side);
  walkway(side);
 }
}
struct View {const char* name;V eye,aim;};
static constexpr View views[]={
 {"warders",{1017.2f,2.12f,-200.36f},{1012.6f,2.03f,-207.5f}},
 {"white-tower",{1060,2.17f,-186.82f},{1057,3.22f,-208}},
 {"royal-hall",{1062,9.34f,-209},{1054,10.27f,-224}},
 {"chapel",{1074,16.53f,-193.51f},{1074,18.28f,-212}},
 {"engine-hall",{926.76f,2.01f,-13.85f},{923.98f,2.01f,-16.57f}},
 {"lift-control",{927.86f,25.03f,-5.69f},{922.4f,24.96f,-2.12f}},
 {"high-walk",{954.33f,43.39f,3.41f},{954.09f,43.48f,29.35f}}
};
} // namespace Tower
