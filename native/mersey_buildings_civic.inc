// Industrial halls and public buildings. Use the same entrances, slab holes
// and collision rows in every rotation of the block.
static void longFlight(F f,float r,float rise){
 // Fire appliance clearance requires a taller first storey. Keep 19 cm
 // risers in the normal 4.42 m stairwell with shorter treads.
 for(int i=0;i<27;i++)f.b(r-.979f,i*rise/27,2.615f+(i+.5f)*4.42f/27,1.28f,rise/27,4.42f/27,stone);
 f.b(r-1.673f,0,4.809f,.109f,rise-.18f,4.561f,stone,brick);
}
static void pallet(F f,int n,int layers){
 FurnitureTag item(f.group);
 for(int i=-1;i<=1;i++)f.b(.587f*i,0,0,.137f,.122f,1.181f,oak,wood);
 for(int i=-2;i<=2;i++)f.b(0,.122f,i*.25f,1.414f,.041f,.207f,oak,wood);
 for(int k=0;k<layers;k++)for(int j=-1;j<=1;j+=2)for(int i=-1;i<=1;i+=2){
  F b=f.sub(i*.338f,.163f+k*.438f,j*.266f);
  b.b(0,0,0,.661f,.436f,.523f,tint(0xb88553,(n+k*11+i+2*j)%23),wood);
  b.b(0,.435f,0,.064f,.004f,.523f,0xe3c79b,wood);
  if(j<0)b.b(-.137f,.177f,-.267f,.257f,.146f,.017f,cream,wood);
 }
}
static void appliance(F f){
 // Parked fire appliance on the drill floor. The body, shutters, ladder,
 // cab and tyres are destructible stationary fittings of the fire station.
 f.b(0,.46f,0,2.269f,.487f,5.74f,iron,metal);
 f.b(0,.944f,1.119f,2.323f,1.832f,3.619f,red,metal);
 f.b(0,.913f,-1.857f,2.358f,.738f,2.104f,red,metal);
 f.b(0,1.652f,-1.866f,2.26f,.914f,2.052f,0x4e7285,pane);
 f.b(0,2.568f,-1.854f,2.368f,.195f,2.098f,red,metal);
 f.b(0,.571f,-2.889f,2.398f,.271f,.266f,porcelain,metal);
 f.b(0,1.051f,-2.934f,1.187f,.42f,.089f,ink,metal);
 for(int j=-1;j<=1;j+=2){
  f.b(j*.894f,2.766f,-2.354f,.468f,.22f,.399f,0x368af4,lit);
  f.b(j*.916f,1.09f,-2.94f,.308f,.186f,.113f,cream,lit);
  f.b(j*1.095f,1.646f,-2.815f,.106f,1.038f,.143f,red,metal);
  for(int i=-1;i<=1;i+=2){
   f.b(j*1.086f,0,i*1.877f,.422f,.98f,.977f,ink,metal);
   f.b(j*1.306f,.238f,i*1.877f,.058f,.489f,.49f,steel,metal);
  }
  for(int i=0;i<3;i++){
   F shutter=f.sub(j*1.17f,1.186f,-.127f+1.181f*i,j<0?1:3);
   shutter.b(0,0,0,1.062f,1.384f,.058f,steel,metal);
   for(int s=0;s<7;s++)shutter.b(0,.1f+s*.198f,-.04f,1.059f,.026f,.03f,slate,metal);
   shutter.b(0,.06f,-.076f,.453f,.064f,.075f,ink,metal);
  }
  f.b(j*.369f,2.785f,.618f,.069f,.12f,4.472f,steel,metal);
 }
 for(int j=-8;j<=8;j++)f.b(0,2.787f,.621f+j*.26f,.765f,.062f,.065f,steel,metal);
 f.text("FIRE",0,1.477f,-2.936f,.148f,cream,1.247f);
}
static void works(F f,const Plot& a,int level){
 int t=a.t,n=a.n;float r=a.half();
 if(t==Fire){
  if(level){
   for(int j=0;j<4;j++)bed(f.sub(-r+1.476f+2.061f*j,0,1.496f,2),1.031f,navy);
   partition(f.sub(0,0,3.567f),-r+.32f,r-1.724f,.065f,1.324f);
   table(f.sub(-2.191f,0,5.883f),oak);sofa(f.sub(1.316f,0,5.831f,3),3,ox);
   kitchen(f,r,steel,false);showerRoom(f,2.656f);return;
  }
  appliance(f.sub(-3.212f,0,4.298f));
  for(int i=0;i<7;i++){
   F locker=f.sub(-r+1.293f+.83f*i,0,9.711f);
   locker.b(0,0,0,.803f,2.111f,.714f,slate,metal);
   locker.b(0,.061f,-.367f,.766f,1.992f,.044f,red,metal);
   locker.b(.291f,.913f,-.408f,.064f,.261f,.042f,steel,metal);
   for(int k=0;k<3;k++)locker.b(0,1.632f+k*.104f,-.397f,.521f,.042f,.018f,ink,metal);
   locker.b(0,2.112f,-.024f,.383f,.221f,.486f,0xf0c546,metal);
   locker.b(0,2.115f,-.227f,.441f,.069f,.369f,0xf8d34a,metal);
  }
  desk(f.sub(2.546f,0,9.334f),n);
  radio(f.sub(1.937f,.784f,9.484f));
  board(f.sub(2.543f,1.836f,10.094f),"WATCH",2.344f,red,chalk);return;
 }
 if(t==Garage){
  for(int j=-1;j<=1;j+=2){
   F bay=f.sub(j*3.21f,0,4.297f);
   for(int i=-1;i<=1;i+=2){
    float y=j<0?.42f:1.516f;
    bay.b(i*1.526f,0,0,.317f,3.679f,.446f,navy,metal);
    bay.b(i*1.526f,0,0,.652f,.117f,.674f,iron,metal);
    bay.b(i*1.528f,y,0,.492f,.57f,.592f,steel,metal);
    bay.b(i*1.094f,y,0,1.029f,.172f,.445f,0xe0ac3c,metal);
    bay.b(i*.759f,y,0,.486f,.147f,4.423f,slate,metal);
    bay.b(i*1.516f,2.284f,-.283f,.264f,.416f,.181f,0xe0ac3c,metal);
   }
   bay.b(0,3.572f,0,3.419f,.286f,.457f,navy,metal);
   bay.b(0,3.48f,0,2.964f,.092f,.211f,chalk,lamp);
  }
  F work=f.sub(-2.513f,0,9.672f);
  cabinet(work,5.921f,red,10);
  work.b(0,1.116f,.346f,5.795f,1.383f,.098f,iron,metal);
  for(int i=-6;i<=6;i++){
   work.b(i*.424f,1.479f,.218f,.067f,.522f+.046f*(i%3),.073f,steel,metal);
   work.b(i*.424f,1.377f,.216f,.106f,.274f,.101f,accent(n+i),wood);
  }
  desk(f.sub(2.508f,0,9.414f),n);
  for(int j=0;j<5;j++)f.b(r-.932f,j*.258f,8.214f,1.043f,.254f,1.041f,ink,metal);
  return;
 }
 if(t==Barn){
  for(int j=-1;j<=1;j+=2)for(int i=0;i<4;i++){
   F stall=f.sub(j*4.57f,0,1.866f+i*2.182f);
   stall.b(0,0,.934f,2.391f,1.261f,.132f,oak,wood);
   stall.b(-j*1.137f,0,.934f,.178f,2.691f,.167f,walnut,wood);
   for(int k=0;k<2+(i+n)%3;k++){
    F bale=stall.sub((k%2-.5f)*1.096f,(k/2)*.634f,0);
    bale.b(0,0,0,1.062f,.63f,1.416f,tint(0xc09745,(n+k*7+i*11)%17),wood);
    for(int b=-1;b<=1;b+=2){
     bale.b(b*.317f,.628f,0,.046f,.01f,1.414f,teal,wood);
     bale.b(b*.317f,0,-.713f,.046f,.632f,.014f,teal,wood);
    }
   }
  }
  for(int i=0;i<3;i++){
   f.b(0,3.98f,1.791f+i*3.42f,2*r-.68f,.368f,.335f,walnut,wood);
   for(int j=-1;j<=1;j+=2)f.b(j*3.429f,0,1.791f+i*3.42f,.216f,4.18f,.224f,walnut,wood);
  }
  F trough=f.sub(0,0,9.322f);
  trough.b(0,0,0,3.372f,.677f,.823f,steel,metal);
  trough.b(0,.678f,0,3.265f,.018f,.722f,glass,pane);
  return;
 }
 if(t==Warehouse){
  for(int j=-1;j<=1;j+=2)for(int i=0;i<3;i++){
   F rack=f.sub(j*4.281f,0,1.933f+i*3.133f);
   for(int b=-1;b<=1;b+=2)for(int k=-1;k<=1;k+=2)
    rack.b(1.351f*b,0,1.482f*k,.117f,5.141f,.116f,navy,metal);
   for(int k=0;k<3;k++){
    rack.b(0,.134f+k*1.669f,0,2.867f,.147f,3.041f,0xd67e32,metal);
    if((n+i+k+j)%6)pallet(rack.sub(0,.281f+k*1.669f,0),n+i+k,2);
   }
  }
  pallet(f.sub(-1.117f,0,8.491f),n,3);desk(f.sub(1.375f,0,9.253f),n);return;
 }
 // The works has powered rollers between two banks of press beds.
 for(int j=-1;j<=1;j+=2){
  F line=f.sub(j*3.177f,0,5.039f);
  for(int k=-1;k<=1;k+=2){
   line.b(k*.785f,.747f,0,.121f,.254f,7.603f,iron,metal);
   for(int i=-1;i<=1;i++)line.b(k*.785f,0,i*3.499f,.129f,.773f,.138f,steel,metal);
  }
  for(int i=-14;i<=14;i++)line.b(0,.887f,i*.261f,1.534f,.146f,.194f,steel,metal);
  for(int i=-1;i<=1;i++){
   F press=line.sub(0,0,i*2.858f);
   press.b(0,1.035f,0,1.282f,.277f,.938f,accent(n+i),metal);
   for(int k=-1;k<=1;k+=2)press.b(k*1.021f,0,0,.294f,3.194f,.961f,teal,metal);
   press.b(0,3.197f,0,2.347f,.342f,1.061f,teal,metal);
   press.b(0,2.166f,0,.311f,1.033f,.413f,steel,metal);
   press.b(0,1.919f,0,1.637f,.257f,1.117f,0xeab433,metal);
   press.b(-j*1.11f,1.117f,-.489f,.381f,.479f,.145f,iron,metal);
   press.b(-j*1.11f,1.351f,-.568f,.092f,.092f,.061f,red,lit);
  }
 }
 cabinet(f.sub(0,0,9.701f),3.648f,steel,6);
 radio(f.sub(-.892f,.904f,9.701f));monitor(f.sub(.76f,.904f,9.759f),.738f,n);
}
static void churchDoor(F f,const Plot& a,float h){
 float r=a.half();U c=a.p.clay;
 for(int i=-1;i<=1;i+=2){
  f.b(i*1.877f,0,.16f,1.428f,h,.32f,c,brick|post);
  f.b(i*(r+3.791f)*.5f,0,.16f,r-3.791f,h,.32f,c,brick|post);
  f.b(i*3.191f,0,.16f,1.2f,2.218f,.32f,c,brick);
  f.b(i*3.191f,4.538f,.16f,1.2f,h-4.538f,.32f,c,brick);
  f.b(i*1.298f,0,-.166f,.289f,3.746f,.596f,stone,brick);
  f.b(i*1.062f,0,.617f,.133f,3.511f,1.164f,walnut,wood);
  f.b(i*(r-.703f),0,-.204f,.677f,h,.687f,tint(c,-23),brick);
  f.b(i*(r-.703f),0,-.278f,.896f,1.271f,.934f,tint(c,-11),brick);
  for(int j=0;j<3;j++)f.b(i*(r-.703f),1.208f+j*2.047f,-.338f,.828f,.174f,.832f,stone);
  F w=f.sub(i*3.191f,2.118f,-.08f);
  w.b(0,0,.06f,.098f,2.431f,.412f,stone);
  slope(w,0,2.414f,0,1.448f,.917f,.228f,.061f,.228f,stone,brick);
  for(int j=-1;j<=1;j+=2){
   w.b(j*.649f,0,.061f,.154f,2.431f,.412f,stone);
   for(int k=0;k<4;k++){
    U shades[]={0x355b93,0xa03334,0xe0a74a,0x347261};
    w.b(j*.311f,.1f+k*.58f,.151f,.524f,.58f,.091f,shades[(k+j+1)%4],pane);
   }
   slope(w,j*.311f,2.413f,-.148f,.519f,.493f,.119f,.055f,.119f,0x475376,metal);
  }
  for(int k=1;k<=3;k++)w.b(0,.077f+k*.58f,-.023f,1.192f,.046f,.297f,iron,metal);
  w.b(0,-.082f,-.097f,1.664f,.188f,.439f,stone);
 }
 f.b(0,3.54f,.16f,2.326f,h-3.54f,.32f,c,brick);
 f.b(0,3.549f,-.128f,2.938f,.324f,.594f,stone);
 slope(f,0,3.873f,-.387f,3.026f,.975f,.552f,.139f,.552f,stone);
 slope(f,0,3.922f,-.697f,2.471f,.737f,.087f,.128f,.087f,tint(c,-12),brick);
 f.b(0,4.325f,-.766f,.187f,1.549f,.221f,walnut,wood);
 f.b(0,5.208f,-.766f,1.282f,.194f,.221f,walnut,wood);
 if(a.rich)board(f.sub(-3.247f,1.027f,-.064f),a.p.title,2.144f,navy,cream);
}
static void thinElevation(F,float,float,U,int,bool);
static void lancets(F f,float h,U c,bool rich){
 if(!rich){thinElevation(f,4.93f,h,c,3,false);return;}
 for(int i=-1;i<=1;i++){
  F w=f.sub(i*3.286667f,0,0);
  for(int j=-1;j<=1;j+=2){
   w.b(j*1.231667f,0,.16f,.823334f,h,.32f,c,brick|post);
   w.b(j*1.531f,0,-.262f,.209f,5.591f,.604f,tint(c,-22),brick);
  }
  w.b(0,0,.16f,1.64f,1.176f,.32f,c,brick);
  w.b(0,5.172f,.16f,1.64f,h-5.172f,.32f,c,brick);
  for(int j=-1;j<=1;j++)for(int k=0;k<6;k++){
   U panes[]={0xa03334,0x355b93,0xe0a74a,0x347261};
   w.b(j*.546667f,1.176f+.666f*k,.151f,.546667f,.666f,.076f,panes[(i+j+4+k)%4],pane);
  }
  for(int j=-1;j<=1;j+=2)w.b(j*.273f,1.176f,.151f,.057f,3.996f,.167f,iron,metal);
  for(int j=1;j<6;j++)w.b(0,1.176f+j*.666f,.151f,1.636f,.043f,.138f,iron,metal);
 }
}
static void nave(F f){
 for(int j=-1;j<=1;j+=2)for(int k=0;k<5;k++){
  F pew=f.sub(j*2.616f,0,1.695f+k*1.232f);
  pew.b(0,.391f,0,3.135f,.093f,.482f,oak,wood);
  pew.b(0,.48f,-.217f,3.135f,.594f,.073f,walnut,wood);
  for(int i=-1;i<=1;i+=2)pew.b(i*1.52f,0,0,.113f,.765f,.603f,oak,wood);
  books(pew.sub(.781f,.486f,-.073f),3,.062f,k+3*j);
  pew.b(-.912f,.485f,0,.26f,.054f,.166f,ox,wood);
 }
 carpet(f.sub(0,0,4.035f),1.705f,7.286f,ox);
 F altar=f.sub(0,.149f,8.951f);
 altar.b(0,-.149f,0,8.62f,.149f,2.237f,stone);
 altar.b(0,0,0,3.413f,.987f,.933f,walnut,wood);
 altar.b(0,.987f,0,3.769f,.139f,1.044f,chalk);
 altar.b(0,1.126f,.103f,.103f,1.343f,.109f,brass,metal);
 altar.b(0,1.965f,.103f,.858f,.109f,.109f,brass,metal);
 for(int j=-1;j<=1;j+=2){
  altar.b(j*1.24f,1.126f,0,.217f,.138f,.216f,brass,metal);
  altar.b(j*1.24f,1.264f,0,.092f,.441f,.091f,cream,wood);
  altar.b(j*1.24f,1.705f,0,.039f,.093f,.041f,ember,lamp);
  for(int k=0;k<9;k++)altar.b(j*(2.51f+.179f*k),0,.92f,.136f,2.241f+.311f*k,.173f,steel,metal);
 }
}
static void platform(F f,const Plot& a){
 f.b(0,-.175f,13.317f,13.876f,.176f,2.031f,stone);
 f.b(0,.002f,14.171f,13.838f,.012f,.162f,0xf1be52);
 for(int j=-1;j<=1;j+=2){
  f.b(0,.037f,15.671f+j*.718f,13.874f,.113f,.099f,steel,metal);
  f.b(j*5.713f,0,13.489f,.118f,3.198f,.121f,teal,metal);
 }
 f.b(0,3.198f,13.458f,13.852f,.183f,2.439f,teal,metal);
 if(!a.rich)return;
 for(int i=-10;i<=10;i++)f.b(i*.657f,0,15.672f,.227f,.084f,2.29f,walnut,wood);
 for(int j=-1;j<=1;j+=2){
  F sign=f.sub(4.133f*j,2.369f,13.495f,2);
  sign.b(0,0,0,3.282f,.545f,.119f,navy,metal);
  sign.b(0,.545f,0,.065f,.284f,.061f,steel,metal);
  sign.text("KINGSHAVEN",0,.161f,-.087f,.243f,cream,1.221f);
 }
}
static void seats(F f,int count,U c){
 FurnitureTag row(f.group);
 f.b(0,.353f,0,count*.618f,.091f,.17f,iron,metal);
 for(int i=-1;i<=1;i+=2)f.b(i*(count*.309f-.277f),0,0,.127f,.353f,.452f,steel,metal);
 for(int i=0;i<count;i++){
  float x=(i-(count-1)*.5f)*.618f;
  f.b(x,.444f,0,.578f,.11f,.497f,c,wood);
  f.b(x,.541f,-.223f,.578f,.513f,.094f,c,wood);
  f.b(x+.299f,.51f,-.074f,.04f,.235f,.365f,steel,metal);
 }
}
static void departure(F f,const Plot& a){
 bool rail=a.t==Rail;
 U band=a.p.band;
 for(int i=0;i<3;i++){
  F desk=f.sub(-3.647f,0,2.371f+i*2.758f,3);
  if(rail){
   desk.b(0,0,0,.796f,1.859f,.669f,navy,metal);
   desk.b(0,.928f,-.368f,.676f,.687f,.091f,iron,metal);
   desk.b(0,1.051f,-.414f,.541f,.444f,.028f,glass,22);
   desk.b(0,.669f,-.367f,.557f,.159f,.107f,ink,metal);
   desk.b(0,.661f,-.459f,.566f,.069f,.219f,steel,metal);
   desk.b(0,1.843f,0,.833f,.228f,.713f,0xffcc53,metal);
   desk.text("TICKETS",0,1.889f,-.379f,.132f,navy,1,wood);
  }else{
   till(desk,1.868f,band);
   desk.b(.891f,.118f,0,.543f,.118f,2.782f,iron,metal);
   desk.b(.891f,.237f,.029f,.482f,.501f,.618f,accent(a.n+i),wood);
   desk.b(.891f,.739f,.03f,.217f,.073f,.078f,iron,metal);
   desk.b(0,1.073f,.371f,.074f,1.492f,.073f,steel,metal);
   desk.b(0,2.555f,.372f,1.461f,.59f,.09f,band,metal);
   char label[]={'0',char('1'+i),0};
   desk.text(label,0,2.707f,.298f,.309f,cream,1.216f);
   seat(desk.sub(0,0,.931f,2),band);
  }
  seats(f.sub(3.868f,0,1.969f+i*2.619f,3),3,rail?teal:navy);
 }
 if(rail)for(int j=-1;j<=1;j+=2){
  F gate=f.sub(j*.991f,0,8.029f);
  gate.b(0,0,0,.538f,1.022f,1.534f,steel,metal);
  gate.b(0,.994f,0,.571f,.157f,1.574f,ink,metal);
  gate.b(0,1.151f,-.491f,.223f,.041f,.296f,0x60cf89,lit);
 }
 F sign=f.sub(0,2.747f,9.51f);
 sign.b(0,0,0,6.188f,1.794f,.209f,ink,metal);
 for(int j=-1;j<=1;j+=2)sign.b(j*2.496f,1.794f,0,.089f,a.p.ground-4.721f,.091f,steel,metal);
 for(int i=0;i<4;i++){
  const char* route=rail?(i==0?"CREWE":i==1?"LEEDS":i==2?"PRESTON":"YORK"):(i==0?"DUBLIN":i==1?"PARIS":i==2?"MADRID":"ROME");
  sign.text(route,-.712f,.192f+.393f*i,-.138f,.227f,0xffc75e,1.167f);
  sign.text(i==0?"1105":i==1?"1121":i==2?"1137":"1148",1.885f,.192f+.393f*i,-.138f,.213f,cream,1.184f);
 }
}
static void arcadeFloor(F f,const Plot& a){
 for(int j=-1;j<=1;j+=2)for(int i=0;i<6;i++){
  F game=f.sub(j*(a.half()-1.06f),0,1.477f+i*1.413f,j<0?3:1);
  U c=accent(a.n+9*i+j);
  game.b(0,0,0,1.146f,.949f,.869f,c,wood);
  game.b(0,.923f,.156f,1.146f,1.238f,.673f,ink,metal);
  game.b(0,1.184f,-.197f,.977f,.736f,.069f,glass,(a.n+i)%2?21:22);
  game.b(0,1.975f,-.214f,1.183f,.312f,.392f,c,wood);
  game.text(i%2?"RALLY":"ORBIT",0,2.045f,-.434f,.173f,cream,1.275f);
  game.b(0,.908f,-.449f,1.203f,.132f,.526f,slate,metal);
  for(int k=0;k<4;k++)game.b(.058f+k*.109f,1.041f,-.447f,.076f,.041f,.079f,k%2?red:0xf6c249,lit);
  game.b(-.283f,1.041f,-.441f,.036f,.147f,.036f,steel,metal);
  game.b(-.283f,1.188f,-.441f,.089f,.078f,.093f,red,wood);
  game.b(0,.437f,-.462f,.246f,.316f,.073f,iron,metal);
  game.b(0,.621f,-.516f,.112f,.036f,.041f,brass,metal);
 }
 for(int j=-1;j<=1;j+=2){
  F claw=f.sub(j*2.186f,0,4.82f);
  claw.b(0,0,0,1.731f,.827f,1.415f,red,metal);
  claw.b(0,2.349f,0,1.73f,.222f,1.413f,red,metal);
  for(int k=-1;k<=1;k+=2){
   claw.b(0,.827f,k*.687f,1.721f,1.522f,.041f,glass,pane);
   claw.b(k*.836f,.827f,0,.051f,1.522f,1.413f,glass,pane);
   claw.b(k*.151f,1.764f,0,.067f,.271f,.093f,steel,metal);
  }
  claw.b(0,2.036f,0,.398f,.075f,.145f,steel,metal);
  claw.b(0,2.112f,0,.067f,.237f,.073f,iron,metal);
  claw.b(0,.779f,-.793f,.831f,.149f,.302f,navy,metal);
  claw.b(0,.928f,-.819f,.142f,.075f,.143f,red,lit);
  for(int i=0;i<24;i++){
   F toy=claw.sub((i%6-2.5f)*.247f,.827f,(i/6-1.5f)*.269f);
   U c=accent(a.n+i+j);
   toy.b(0,0,0,.229f,.206f,.221f,c,wood);
   toy.b(0,.201f,0,.151f,.16f,.146f,c,wood);
   for(int k=-1;k<=1;k+=2)toy.b(k*.046f,.278f,-.074f,.027f,.032f,.017f,ink,wood);
  }
 }
 till(f.sub(-.43f,0,8.722f),4.342f,navy);
 board(f.sub(-.43f,1.692f,10.069f),"PRIZES",3.211f,ox,chalk);
}
static void meetingRoom(F f,int n){
 partition(f.sub(0,0,6.181f),-5.627f,4.123f,2.568f,1.302f);
 F table=f.sub(-.867f,0,8.19f);
 table.b(0,0,0,2.742f,.72f,.661f,iron,metal);
 table.b(0,.719f,0,4.327f,.083f,1.412f,walnut,wood);
 for(int j=-1;j<=1;j+=2)for(int i=-1;i<=1;i++){
  seat(table.sub(i*1.143f,0,j*1.052f,j<0?0:2),slate);
  table.b(i*1.143f,.802f,j*.442f,.346f,.023f,.245f,chalk,wood);
  mug(table.sub(i*1.143f+.342f,.802f,j*.421f),accent(n+i));
 }
 table.b(0,1.412f,1.854f,2.307f,1.237f,.095f,iron,metal);
 table.b(0,1.476f,1.797f,2.191f,1.119f,.031f,glass,22);
}
static void officesAbove(F f,const Plot& a,int level){
 int t=a.t,n=a.n+level*29;float r=a.half();
 if(!level||t==Practice){business(f,r,level);offices(f,r,level);return;}
 if(level==a.p.floors-1||level%5==0){
  meetingRoom(f,n);desk(f.sub(-r+1.936f,0,2.663f,3),n);
  sofa(f.sub(1.655f,0,2.437f,3),3,accent(n));pot(f.sub(-2.336f,0,1.214f),.62f,stone,n);
 }else if(level%7==1){
  kitchen(f,r,steel,true);
  for(int j=-1;j<=1;j+=2)for(int i=0;i<2;i++)table(f.sub(j*2.368f,0,1.728f+i*2.626f),oak);
 }else{
  // Long bench desks on the repetitive commercial floors. Use shared
  // plinths and cable trays to keep the forty-storey tower practical.
  for(int j=-1;j<=1;j+=2){
   F cluster=f.sub(j<0?-3.586f:2.574f,0,4.186f,j<0?3:1);
   cluster.b(0,0,0,5.012f,.733f,.405f,steel,metal);
   cluster.b(0,.733f,0,5.767f,.074f,.898f,level%2?oak:chalk,wood);
   for(int i=-1;i<=1;i++){
    monitor(cluster.sub(i*1.837f,.807f,.125f),.811f,n+i);
    F chair=cluster.sub(i*1.837f,0,-.747f);
    chair.b(0,0,0,.333f,.469f,.334f,slate,metal);
    chair.b(0,.469f,0,.548f,.074f,.548f,navy,wood);
    chair.b(0,.543f,-.225f,.533f,.413f,.096f,navy,wood);
    cluster.b(i*1.837f+.564f,.807f,.118f,.211f,.088f,.312f,accent(n+i),wood);
   }
  }
  partition(f.sub(0,0,7.364f),-r+.32f,r-1.763f,-.1f,1.44f);
  cabinet(f.sub(-2.986f,0,9.742f),3.272f,slate,5);
  f.b(1.99f,0,9.546f,.783f,1.043f,.682f,porcelain,metal);
  f.b(1.99f,1.043f,9.546f,.417f,.598f,.446f,glass,pane);
 }
}
static void guestFloor(F f,const Plot& a,int level){
 float r=a.half();int n=a.n+level;
 if(!level){
  till(f.sub(-1.139f,0,7.337f),5.934f,walnut);
  F rack=f.sub(-1.073f,0,10.047f);
  rack.b(0,.755f,0,5.072f,2.062f,.167f,walnut,wood);
  for(int i=0;i<36;i++){
   F key=rack.sub((i%9-4)*.533f,1.019f+(i/9)*.448f,-.096f);
   key.b(0,0,0,.442f,.346f,.043f,ink,wood);
   key.b(0,.091f,-.046f,.072f,.181f,.064f,brass,metal);
  }
  for(int j=-1;j<=1;j+=2){
   sofa(f.sub(j*3.469f,0,3.432f,j<0?1:3),3,ox);
   standardLamp(f.sub(j*3.588f,0,1.617f),brass);
  }
  carpet(f.sub(0,0,3.936f),3.244f,4.718f,ox);return;
 }
 float l=.32f-r,mid=-1.404f,right=r-3.128f;
 for(int i=0;i<2;i++){
  float x=i?mid:l,end=i?right:mid;
  partition(f.sub(0,0,5.957f),x,end,end-.878f,1.179f);
  bed(f.sub(x+1.293f,0,1.511f,2),1.367f,level%2?ox:teal);
  cabinet(f.sub(x+.302f,0,.971f,2),.437f,walnut,1);
  cabinet(f.sub(x+1.648f,0,5.438f),2.445f,oak,4);
  monitor(f.sub(x+1.648f,.904f,5.569f),.791f,n);
  mug(f.sub(x+2.558f,.904f,5.395f),chalk);
  F bath=f.sub(end-1.191f,0,1.484f,2);
  bathroom(bath);
  bath.b(1.072f,0,0,.124f,2.92f,2.193f,stone,wood);
  partition(bath.sub(0,0,-1.081f),-1.091f,1.091f,0);
  carpet(f.sub(x+1.521f,0,3.631f),2.173f,1.721f,accent(n+i));
 }
 f.b(mid,0,3.136f,.116f,2.92f,5.623f,cream,wood);
 f.b(right,0,3.136f,.116f,2.92f,5.623f,cream,wood);
 sofa(f.sub(-r+2.091f,0,9.456f,2),3,accent(n));
 cabinet(f.sub(.838f,0,9.719f),2.86f,walnut,4);
 pot(f.sub(.647f,.904f,9.657f),.344f,brass,n);
 print(f.sub(.88f,1.268f,10.079f),1.793f,.919f,n);
}
static void medical(F f,const Plot& a,int level){
 int n=a.n+level;float r=a.half();
 if(!level){
  for(int j=-1;j<=1;j+=2)for(int i=0;i<2;i++)seats(f.sub(j<0?-3.754f:2.876f,0,1.94f+i*1.769f),4,0x346e99);
  till(f.sub(-1.036f,0,6.234f),5.859f,a.p.band);
  board(f.sub(-1.238f,1.974f,10.063f),"RECEPTION",3.752f,a.p.band,chalk);
  provisions(f.sub(-r+.58f,0,8.262f,3),n,true,9,4);
  desk(f.sub(1.876f,0,9.242f),n);return;
 }
 for(int j=-1;j<=1;j+=2)for(int i=0;i<3;i++){
  if(j>0&&i==2)continue; // Clearance across the back landing.
  F bay=f.sub(j<0?-r+1.561f:r-2.99f,0,(j<0?1.568f:2.97f)+i*2.682f,j<0?3:1);
  bed(bay,1.028f,level%2?0x96bcc2:porcelain);
  for(int k=-1;k<=1;k+=2)bay.b(k*.551f,.653f,0,.047f,.263f,1.582f,steel,metal);
  bay.b(.874f,0,.208f,.281f,.073f,.291f,steel,metal);
  bay.b(.874f,.073f,.208f,.049f,1.859f,.049f,steel,metal);
  bay.b(.874f,1.543f,.134f,.182f,.279f,.097f,glass,pane);
  bay.b(-.879f,.992f,1.017f,.582f,.538f,.139f,slate,metal);
  bay.b(-.879f,1.039f,.941f,.502f,.425f,.025f,0x268282,22);
  if(i<(j<0?2:1)){
   bay.b(-j*1.341f,2.711f,0,.066f,.082f,2.693f,steel,metal);
   bay.b(-j*1.341f,.404f,.555f,.04f,2.307f,1.469f,0x8ec0c4,wood);
  }
 }
 cabinet(f.sub(-1.107f,0,9.711f),4.664f,porcelain,7);
 monitor(f.sub(-1.102f,.904f,9.789f),.631f,n);
}
static void classroom(F f,const Plot& a,int level){
 float r=a.half();int n=a.n+level;
 for(int j=-1;j<=1;j+=2)for(int i=0;i<3;i++){
  F pupil=f.sub(j<0?-3.871f:2.323f,0,1.831f+i*1.782f);
  pupil.b(0,.711f,0,2.317f,.059f,.693f,oak,wood);
  for(int k=-1;k<=1;k+=2){
   pupil.b(k*1.041f,0,0,.084f,.711f,.568f,steel,metal);
   seat(pupil.sub(k*.548f,0,-.592f),accent(n+i));
   pupil.b(k*.548f,.77f,0,.276f,.037f,.338f,accent(n+i+j+k),wood);
   if(level){
    pupil.b(k*.814f,.77f,0,.156f,.217f,.156f,glass,pane);
    pupil.b(k*.814f,.987f,0,.071f,.136f,.071f,teal,pane);
   }else pupil.b(k*.759f,.774f,0,.033f,.036f,.176f,0xf3c556,wood);
  }
 }
 desk(f.sub(-2.588f,0,7.567f,2),n);
 f.b(-.818f,.873f,10.052f,5.683f,1.789f,.135f,teal,wood);
 f.text(level?"SCIENCE":"ENGLISH",-.818f,2.004f,9.961f,.336f,cream,1.274f,wood);
 for(int j=0;j<4;j++)f.b(-1.171f,1.143f+j*.156f,9.964f,3.751f-.331f*j,.027f,.041f,chalk,wood);
 bookcase(f.sub(-r+.628f,0,8.642f,3),1.938f,n,5);
 if(level)cabinet(f.sub(3.51f,0,9.612f),2.429f,steel,4);
 else board(f.sub(3.941f,1.331f,10.046f),"TERM DATES",2.327f,navy,chalk);
}
static void stationDesk(F f,const Plot& a,int level){
 float r=a.half();int n=a.n;
 if(level){
  meetingRoom(f,n);
  for(int j=-1;j<=1;j+=2)for(int i=0;i<2;i++)desk(f.sub(j<0?-3.794f:2.536f,0,1.968f+i*2.642f,j<0?3:1),n+i);
  return;
 }
 till(f.sub(-1.862f,0,4.895f),5.414f,navy);
 seats(f.sub(-r+1.055f,0,2.246f,1),4,slate);
 board(f.sub(-r+.382f,1.364f,2.181f,3),"NOTICE",2.361f,navy,chalk);
 for(int i=0;i<2;i++){
  F room=f.sub(-r+.41f+i*4.726f,0,7.226f);
  partition(room,0,4.717f,3.683f,1.198f);
  room.b(4.71f,0,1.439f,.122f,3.569f,2.917f,stone,brick);
  room.b(2.358f,2.919f,0,4.714f,.651f,.124f,stone,brick);
  if(i)table(room.sub(1.528f,0,1.532f),oak);
  else{
   room.b(1.476f,0,2.137f,2.318f,.479f,.876f,stone);
   room.b(1.476f,.479f,2.137f,2.309f,.148f,.864f,navy,wood);
   room.b(.631f,.627f,2.137f,.551f,.149f,.647f,cream,wood);
  }
 }
}
static void publicRooms(F f,const Plot& a,int level){
 switch(a.t){
  case Practice:case Tower:case Sky:officesAbove(f,a,level);break;
  case Hotel:guestFloor(f,a,level);break;
  case Hospital:medical(f,a,level);break;
  case School:classroom(f,a,level);break;
  case Police:stationDesk(f,a,level);break;
  case Church:nave(f);break;
  case Rail:case Terminal:departure(f,a);break;
  case Pier:arcadeFloor(f,a);break;
 }
}
