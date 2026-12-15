// Primary routes run to the coast, airport, docks, villages and ring road.
// Split asphalt at regular intervals for cutting, streaming and local shadows.
static void way(F a,float distance,float width,bool town,bool dual=false){
 int n=-fl(-distance/24.f);float run=distance/n;
 for(int k=0;k<n;k++){
  F f=a.sub((k+.5f)*run,0,0);
  f.b(0,-.206f,0,run,.206f,width,dual?0x444950:town?0x555960:0x666363,2);
  if(width>5){
   for(int j=0;j<3;j++)for(int lane=dual?-1:0;lane<=(dual?1:0);lane++)
    f.b((j-1)*run/3,.001f,lane*5.f,run*.135f,.008f,.117f,0xeceadd,2);
   for(int side=-1;side<=1;side+=2)
    f.b(0,.001f,side*(width*.5f-.33f),run,.009f,.106f,town?0xe1b544:0xdfddc9,2);
  }
 }
}
static void junction(F f,bool crossing,int s){
 f.b(0,.011f,0,18,.004f,10,0x565a60,2);
 f.b(0,.011f,0,10,.005f,18,0x565a60,2);
 if(!crossing)return;
 {PropTag crossing(31);F markings=f.item();for(int i=-5;i<=5;i++)markings.b(10,.013f,i*.862f,3.12f,.014f,.404f,chalk,2);}
 for(int j=0;j<4;j++){
  {PropTag signals(8);F h=f.sub(0,0,0,j).sub(-6.12f,.136f,6.12f).item();
  h.b(0,0,0,.132f,3.47f,.132f,iron,metal);
  h.b(0,2.33f,0,.43f,1.15f,.3f,ink,metal);
  for(int q=0;q<3;q++){
   U c=q==0?0x60d986:q==1?0xffc245:0xe8382a;
   h.b(0,2.421f+q*.34f,-.158f,.222f,.227f,.056f,(j&1)==q/2&&q!=1?c:0x272629,lit);
   h.b(0,2.661f+q*.34f,-.22f,.27f,.024f,.18f,ink,metal);
  }
  h.b(0,1.13f,.12f,.23f,.3f,.13f,0xffcb59,metal);
  h.b(0,1.195f,.2f,.1f,.103f,.05f,ink,metal);}
  for(int i=0;i<5;i++)f.sub(0,0,0,j).b(6.6f,.02f,-.6f-i,.41f,.01f,.56f,chalk,2);
 }
 for(int j=-1;j<=1;j+=2){
  beacon(f.sub(12,.044f,j*5.32f).item());
  F apron=f.sub(9.65f,0,0).item();
  for(int k=0;k<6;k++)apron.b(0,-.07f,j*(5.15f+.26f*k),2.68f,.084f+k*.021f,.261f,k>2?0xbb745e:0xbab4a8);
 }
}
static void boards(F f,const char* words,U c){
 PropTag roadsign(9);f=f.item();
 for(int j=-1;j<2;j+=2)f.b(j*1.15f,0,0,.094f,3.4f,.094f,steel,metal);
 f.b(0,2.3f,0,3.75f,1.1f,.13f,chalk,metal);f.b(0,2.34f,-.075f,3.675f,1.02f,.028f,c,metal);
 f.text(words,0,2.695f,-.098f,.271f,chalk);
}
static void smallBridge(int z){
 auto f=site(0,z);
 for(int i=-3;i<=3;i++){
  auto g=f.sub(i*18.f,0,0).item();
  g.b(0,-.64f,0,18,.64f,14,0x787373);
  if(i%2==0)g.b(0,-8,0,2.13f,7.37f,11,0x8e887f,brick);
  for(int side=-1;side<=1;side+=2){
   g.b(0,.004f,side*6,18,.14f,2,stone);
   g.b(0,1.04f,side*6.79f,18,.096f,.104f,teal,metal);
   for(int k=-8;k<=8;k++)g.b(k,.144f,side*6.79f,.082f,.92f,.087f,teal,metal);
  }
 }
}
static void roads(){
 for(int j=-8;j<=14;j++){
  int z=j*240;bool primary=(j%4==0);
  int reach=primary&&j<=8?5100:j<=8?1380:1140;
  if(j==12)reach=2100;
  for(int side=-1;side<=1;side+=2)way(site(side*60,z,side<0?2:0),reach-60,10,true);
  if(primary&&j)smallBridge(z);
 }
 for(int i=-6;i<6;i++){
  float x=(i<0?-60:60)+i*240+120;
  // Centre lines at +/-180, +/-420, ... . East and west quays reserve
  // a continuous footpath, carriageway and building lots on each bank.
  way(site(x,-1920,1),i==-6||i==5?3840:5310,10,true);
  for(int j=-8;j<=14;j++){
   if((i==-6||i==5)&&j>8)continue;
   junction(site(x,j*240),ab(x)<920&&ab(j)<5&&((j+i)&1)==0,j+i);
  }
 }
 for(int side=-1;side<=1;side+=2){
  way(site(side*4020,-3840,1),6720,5.4f,false);
  way(site(side*2100,side<0?-2800.f:-2780.f,1),side<0?5680:5660,20,false,true);
  way(site(side*4020,-3840,side<0?0:2),3300,5.4f,false);
  for(int j=-3;j<=3;j++){
   boards(site(side*2113,j?600*j:24,1),j<0?"M6 NORTH":"M6 SOUTH",0x214c93);
   boards(site(side*1120,480*j+7),side>0?"A62 DOCKS":"A62 AIRPORT",0x205c43);
  }
 }
 way(site(-2100,-2780),1360,10,false);
 way(site(-740,-3840,1),1920,8,false);
 way(site(720,-3840,1),1920,8,false);
 way(site(-4020,2880),1920,6,false);way(site(2100,2880),1920,6,false);
 // Roads to the airport drop-off, two hill walks, quay, port and lido.
 way(site(-2640,-2800),540,8,false);
 way(site(-2640,-2800,1),880,9,false);
 way(site(1380,-1176),360,6,false);way(site(-1740,1660),360,6,false);
 way(site(-1140,3390),2500,9,true);
 way(site(-790,3390,1),34,8,true);
 way(site(780,3390,1),88,6,true);
 for(int i=-43;i<57;i++){
  if(i==-3||i==-2||i==-1||i==0||i==1||i==2)continue;
  float x=(i+.5f)*24;
  if(x<0)continue;
  block(x,-.085f,3430,24,.146f,68,0xcdbda2,0);
  if(i%2==0)lantern(site(x,3461,0,.061f).item());
  if(i%3==0)bench(site(x+2,3460,0,.061f).item());
 }
 // Two runwayside links join the same taxi loop as the scheduled jets.
 for(int i=0;i<100;i++){
  float x=-3828+i*24;F f=site(x,-3000);
  f.b(0,-.24f,0,24,.24f,54,0x56595e,2);
  f.b(0,.003f,0,13,.012f,.37f,chalk,2);
  for(int k=-1;k<=1;k+=2){
   f.b(0,.002f,k*25.8f,24,.01f,.23f,chalk,2);
   f.b(0,0,k*26.2f,.18f,.126f,.18f,0xbbdbff,lamp);
   if(i==3||i==96)for(int j=1;j<=7;j++)f.b(0,0,k*3.18f*j,18,.011f,1.55f,chalk,2);
  }
 }
 way(site(-3175,-2928),1070,24,false);for(int x=-3175;x<=-2105;x+=1070)way(site(x,-3000,1),72,24,false);
 block(-2640,-.1f,-2908,395,.098f,94,0x858585,2);
}
