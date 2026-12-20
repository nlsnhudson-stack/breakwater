// Paint is a thin wearing surface, in the terrain cutter like the asphalt.
static void roadType(F a,const char* text){
 int first=length;
 a.text(text,0,0,-.004f,.482f,0xe4bc54,.914f,2);
 if(!out)return;
 for(int i=first;i<length;i++){
  Box& b=out[i];float p=b.p.y-.241f;
  b.p=a.o+V{b.p.x-a.o.x+a.dz*p*2.61f,.004f,b.p.z-a.o.z-a.dx*p*2.61f};
  if(a.dz)b.s.x=2.61f*b.s.y;else b.s.z=2.61f*b.s.y;
  b.s.y=.009f;
 }
}
static void beacon(F f){
 f.b(0,0,0,.227f,.31f,.229f,ink,metal);
 for(int j=0;j<7;j++)f.b(0,.31f+j*.313f,0,.106f,.313f,.107f,j%2?chalk:ink,metal);
 f.b(0,2.501f,0,.207f,.082f,.212f,ink,metal);
 slope(f,0,2.583f,0,.324f,.176f,.324f,.261f,.26f,0xffb737,lit);
 slope(f,0,2.759f,0,.261f,.11f,.261f,.114f,.114f,0xffb737,lit);
}
static void lines(F f){
 constexpr U lane=0xe1ded0,paint=0xe2b547;
 for(int k=-12;k<=13;k++){
  float x=6.18f*k;if(x< -4.4f||x>10.f)f.b(x,0,0,2.19f,.008f,.127f,lane,2);
 }
 for(int j=0;j<9;j++)f.b(7,0,.947f*(j-4),3.145f,.01f,.471f,lane,2);
 for(int side=-1;side<=1;side+=2){
  f.b(7+side*2.18f,0,side*2.092f,.218f,.009f,3.912f,lane,2);
  beacon(f.sub(7,.14f,side*4.89f).item());
  // Tactile blister paving beside the crossing.
  f.b(7,.14f,side*4.78f,2.928f,.012f,.977f,0xbe7154);
  for(int i=0;i<20;i++)for(int j=0;j<5;j++)f.b(5.677f+i*.139f,.152f,side*(4.407f+j*.181f),.063f,.012f,.062f,0xd8855d);
  for(int k=-70;k<70;k++){
   if(side==1&&k>=-3&&k<3)continue;
   f.b(k+.505f,.004f,side*4.275f,.994f,.144f,.146f,tint(0xa6a49d,int(hash(k+56)%16)));
  }
  // Yellow kerb restrictions stop at the bay and the zebra.
  for(int i=0;i<2;i++){
   float z=side*(4.007f-i*.159f);
   auto strip=[&](float a,float b){f.b((a+b)*.5f,0,z,b-a,.009f,.082f,paint,2);};
   if(side>0){strip(-69,-41);strip(-23,-3.23f);}
   else strip(-69,4.75f);
   if(side<0){strip(9.25f,21);strip(39,69);}else strip(9.25f,69);
   f.b(side*(2.861f-i*.154f),0,8.458f,.08f,.009f,8.416f,paint,2);
  }
  for(int k=0;k<8;k++){
   float x=-61+16*k;
   f.b(x,0,side*4.004f,.575f,.016f,.384f,slate,metal);
   for(int j=-2;j<=2;j++)f.b(x+.094f*j,.016f,side*4.004f,.049f,.007f,.307f,ink,metal);
  }
  F bay=f.sub(side>0?-32:30,0,side*2.985f,side>0?1:3);
  for(int j=-8;j<=8;j++)bay.b(1.08f,0,j*.945f,.112f,.01f,.606f,paint,2);
  bay.b(-1.049f,0,0,.21f,.01f,16.125f,paint,2);
  for(int j=-1;j<=1;j+=2)bay.b(0,0,j*8.05f,2.187f,.009f,.126f,paint,2);
  roadType(bay.sub(0,0,.976f),"BUS");roadType(bay.sub(0,0,-.978f),"STOP");
  for(int i=0;i<64;i++)f.b(side*3.092f,.002f,4.752f+i,.136f,.145f,.99f,0xa39e91);
 }
 for(int j=0;j<4;j++)for(int k=0;k<2;k++)f.b(.359f+j*.706f,0,4.625f+k*.306f,.448f,.01f,.123f,lane,2);
 f.b(0,0,6.778f,.106f,.01f,4.514f,lane,2);
 for(int j=0;j<12;j++){
  float x=.697f+.144f*j,z=5.826f+.148f*mn(float(j),11.f-j);
  f.b(x,0,z,.145f,.011f,.171f,lane,2);
 }
 f.b(1.495f,0,5.793f,1.722f,.011f,.12f,lane,2);
 for(int j=0;j<8;j++)f.b(0,0,14.562f+j*6.963f,.086f,.008f,1.94f,lane,2);
 for(int j=0;j<6;j++){
  F a=f.sub(-53.3f+j*21.187f,0,j%2?1.147f:-1.133f);
  a.b(0,0,0,.667f,.012f,.673f,0x444649,metal);
  a.b(0,.012f,0,.599f,.007f,.598f,0x656468,metal);
  for(int i=0;i<5;i++)a.b(-.221f+.109f*i,.019f,0,.028f,.006f,.525f,slate,metal);
 }
}
static void postBox(F a){
 U pillar=0xbe2635;
 a.b(0,0,0,.506f,.232f,.497f,iron,metal);
 a.b(0,.227f,0,.453f,1.012f,.446f,pillar,metal);
 a.b(0,1.232f,0,.527f,.078f,.534f,red,metal);
 slope(a,0,1.307f,0,.512f,.091f,.525f,.338f,.344f,pillar,metal);
 a.b(0,1.017f,-.24f,.33f,.063f,.047f,ink,metal);
 a.b(0,1.088f,-.257f,.387f,.047f,.079f,pillar,metal);
 a.b(0,.651f,-.233f,.198f,.218f,.026f,porcelain,wood);
 for(int i=0;i<4;i++)a.b(0,.688f+i*.038f,-.251f,.145f,.014f,.011f,slate,wood);
 a.text("ER",0,.384f,-.243f,.123f,brass,1.32f,wood);
}
static void bridge(F map){
 // West end railway, seen along the street. Long beams span the road intact.
 F f=map.sub(-71,0,0,3).item();
 for(int side=-1;side<=1;side+=2){
  f.b(side*19.5f,-.103f,0,24,5.654f,6.22f,0x805744,brick);
  f.b(side*19.5f,5.55f,0,24,.39f,6.52f,stone);
  for(int i=0;i<4;i++){
   F a=f.sub(side*(8.051f+i*6.34f),0,0);
   a.b(0,-.054f,-3.257f,1.066f,5.408f,.409f,0x8a5d42,brick);
   a.b(0,3.852f,-3.377f,1.242f,.247f,.572f,stone);
   a.b(0,4.873f,-3.331f,1.31f,.553f,.499f,0x995c3b,brick);
  }
 }
 f.b(0,5.541f,0,15,.398f,6.33f,teal,metal);
 f.b(0,5.125f,-3.152f,15.01f,1.429f,.286f,0x254b47,metal);
 for(int i=-8;i<=8;i++){
  f.b(i*.86f,5.173f,-3.334f,.067f,1.408f,.134f,0x3b605b,metal);
  f.b(i*.86f,5.174f,0,.173f,.373f,6.214f,teal,metal);
 }
 for(int j=0;j<2;j++)f.b(0,5.103f+1.419f*j,-3.244f,15.385f,.131f,.449f,iron,metal);
 f.b(0,5.489f,-3.422f,7.372f,.892f,.094f,navy,metal);
 f.text("BELL STREET",0,5.69f,-3.498f,.535f,cream,1.093f,wood);
 for(int j=-1;j<=1;j+=2){
  f.b(0,5.951f,j*2.627f,62.923f,.559f,.134f,iron,metal);
  f.b(0,6.51f,j*2.627f,62.92f,.117f,.224f,0x4d6359,metal);
  for(int i=-2;i<=2;i++)if(i)f.b(0,5.943f,i*.924f,62.942f,.148f,.158f,steel,metal);
 }
}
static void district(F f){
 lines(f);bridge(f);
 postBox(f.sub(-22.526f,.14f,4.985f).item());
 refuse(f.sub(-11.442f,.14f,4.918f).item(),false,iron);
 refuse(f.sub(8.873f,.14f,-4.94f,2).item(),false,iron);
 refuse(f.sub(21.285f,.14f,4.94f).item(),false,iron);
 refuse(f.sub(-29.229f,.14f,-4.94f,2).item(),false,iron);
 bench(f.sub(-27.521f,.14f,-4.92f,2).item());
 bench(f.sub(34.283f,.14f,4.956f).item());
 bench(f.sub(-42.33f,.14f,4.956f).item());
 for(int i=0;i<4;i++)pot(f.sub(-37.802f+i*.561f,.14f,7.912f).item(),.434f,0xa85d43,i*2+1);
 signboard(f.sub(-22.958f,.14f,7.598f).item(),"BAKE");
 signboard(f.sub(12.326f,.14f,-7.367f,2).item(),"LP");
 signboard(f.sub(-35.944f,.14f,-7.653f,2).item(),"COD");
 for(int i=-1;i<=1;i+=2){
  tree(f.sub(i*51.689f,.14f,5.125f).item(),7,1.086f);
  tree(f.sub(i*40.499f,.14f,-5.06f).item(),7,1.109f);
  tree(f.sub(i*11.774f,0,71.947f).item(),31,1.514f);
  for(int j=0;j<5;j++){
   float x=63.748f+3.651f*j,z=8.104f+1.549f*(j%3);
   tree(f.sub(x,0,i*z).item(),j+i*7,1.174f+.176f*(j%3));
   tree(f.sub(-77.964f,0,i*(1.316f+3.825f*j)).item(),j+i*6,1.516f+.073f*(j%3));
  }
  for(int j=0;j<12;j++){
   float x=-65.f+j*11.241f,z=25.765f+.17f*(hash(j+19)%12);
   if(i>0&&ab(x)<21)continue;
   tree(f.sub(x,0,i*z).item(),i*8+j,1.41f+.122f*(j%5));
  }
 }
}
