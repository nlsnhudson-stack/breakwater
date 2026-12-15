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
 auto f=site(riverX(z),z);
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
#include "mersey_network.inc"
static void roads(){
 using namespace Parish;
 clear();
 for(int side=-1;side<=1;side+=2){
  // Routes are clipped to the bank instead of paved across the river.
  for(int j=-2;j<=2;j++){
   float z=j*960.f,r=riverX(z);
   float end=3400.f;
   if(!j){way(site(60*side,z,side<0?2:0),580,10,true);mainWay(side*640,z,side*1370,z,2);}
   else if(j==-2){
    float s=float(side);
    branch({{r+59*s,z},{265*s,z-81*s},{510*s,z+53*s},{s*(s>0?720.f:740.f),z},{957*s,z-47},{1140*s,z},{1370*s,z}},0,9,4);
   }else mainWay((ab(j)==1?0:r)+side*59,z,side*1370,z,j==-1?1:j==1?2:0);
   mainWay(1370*side,z,end*side,z,0,4,9);
   if(j&&side>0)smallBridge(int(z));
   V sign=roadPoint({side*1397.f,0,z+8});
   boards(site(sign.x,sign.z,side==1?1:3),side>0?"A62 DOCKS":"A62 AIRPORT",0x205c43);
  }
  area(3730*side,0,342,12,1);area(3730*side,1920,342,12,1);
  mainWay(side*4020,0,side*4020,1920,0,0,5.4f);
  mainWay(side*2100,side<0?-2800.f:-2780.f,side*2100,2880,0,5,20);
  for(int j=-3;j<=3;j++){
   V p=roadPoint({side*2113.f,0,j?600.f*j:24.f});
   boards(site(p.x,p.z,side<0?1:3),j<0?"M6 NORTH":"M6 SOUTH",0x214c93);
  }
  mainWay(side*180,240,side*180,720,1);
  mainWay(side*420,-960,side*420,720,3);
  mainWay(side*660,-720,side*660,0,3);
  mainWay(side*900,-720,side*900,0,1);
  mainWay(side*660,-720,side*900,-720,1);
  mainWay(side*180,240,side*420,240,4);
  mainWay(side*180,720,side*420,720,1);
  mainWay(side*1140,side==1?960:1440,side*1140,3390,0,4,10);
  mainWay(side*180,3360,side*1140,3360,0,0,10);
  mainWay(side*180,3120,side*1140,3120,0,0,10);
  mainWay(side*180,2880,side*2100,2880,0,4,8);
  branch({{side*2100.f,2880},{side*2690.f,3004},{side*3106.f,2862},{side*3704.f,2722},{side*4020.f,2880}},0,6,0);
  for(int j=-1;j<=1;j+=2)junction(site(side*(300.f+120*j),0),true,j);
 }
 // Historic axes. Corners terminate at greens, on the quay or at the station.
 way(site(-640,-240),550,8,true);way(site(88,-240),579,8,true);
 way(site(392,-480),290,10,true);
 way(site(-1140,720),240,10,true);
 mainWay(-1140,240,-900,240,2);
 mainWay(-1140,240,-1140,720,2);
 mainWay(-900,240,-900,720,1);
 mainWay(-1140,720,-900,720,0,0,10);
 mainWay(420,960,420,3390,0,4,10);
 mainWay(-180,1440,-180,3360,0,4,10);
 mainWay(-1140,1440,-180,1440,2);
 // Feeders follow the shape of each district. The old station throat divides the west.
 branch({{-420,0},{-491,32},{-536,102},{-543,239},{-587,360},{-630,492},{-767,499},{-868,421},{-921,365}},3);
 branch({{-544,239},{-474,253},{-396,255}},1);
 branch({{420,0},{466,91},{515,176},{630,263},{739,293},{859,382},{1031,356},{1193,199},{1331,68}},3);
 branch({{766,312},{716,425},{552,516},{408,581}},1);
 branch({{552,516},{596,662},{645,788},{569,920},{427,971}},1);
 branch({{1031,356},{941,511},{882,672},{806,772},{848,968}},2);
 branch({{416,721},{416,873},{429,988}},2);
 branch({{-418,722},{-465,822},{-640,930},{-723,977}},1);
 branch({{-179,718},{-206,831},{-188,963}},1);
 branch({{-235,945},{-419,1022},{-506,1147},{-446,1375},{-349,1468}},1);
 branch({{-1120,708},{-1033,897},{-1082,1104},{-975,1220},{-831,1288},{-761,1453}},2);
 branch({{-1306,951},{-1391,732},{-1253,481},{-1290,313},{-1101,243}},2);
 branch({{-990,-19},{-1050,163},{-1075,260}},2);
 branch({{-1124,-45},{-1311,-250},{-1298,-418},{-1095,-621},{-916,-691}},1);
 branch({{-1307,-414},{-1436,-577},{-1426,-850},{-1216,-961}},2);
 branch({{-660,-244},{-571,-395},{-489,-611},{-431,-726}},1);
 branch({{-574,-395},{-665,-547},{-707,-714},{-651,-907}},1);
 branch({{917,-631},{1020,-508},{1096,-297},{1048,-59}},1);
 branch({{1030,-483},{1230,-553},{1371,-438},{1355,-250},{1082,-216}},2);
 branch({{1218,-541},{1170,-771},{1039,-995}},2);
 branch({{242,-241},{166,-393},{227,-568},{438,-711}},3);
 branch({{435,-703},{566,-735},{770,-694}},1);
 branch({{242,-507},{314,-461},{418,-480}},3);
 branch({{240,-945},{328,-1162},{569,-1235},{756,-1398},{989,-1421},{1179,-1302},{1260,-978}},2);
 branch({{-1087,-962},{-1183,-1144},{-1108,-1369},{-934,-1500},{-1024,-1733},{-1289,-1920}},2);
 branch({{768,-1396},{715,-1535},{908,-1723},{1295,-1920}},2);
 branch({{-507,-935},{-456,-1284},{-294,-1507},{-383,-1741},{-747,-1920}},2);
 branch({{426,1308},{608,1236},{746,1084},{1116,1006}},2);
 branch({{777,1060},{899,1249},{945,1387},{1136,1521}},2);
 branch({{-1150,2283},{-935,2336},{-821,2545},{-670,2654},{-444,2555},{-245,2636}},5);
 branch({{462,2318},{729,2230},{931,2407},{1122,2534}},2);
 branch({{728,2229},{644,2077},{719,1920}},2);
 branch({{-1145,3120},{-1427,3080},{-1817,2746},{-2110,2728}},5);
 branch({{1140,3120},{1314,3025},{1499,2920},{1590,2860}},2);
 branch({{1133,-1403},{1260,-1266},{1479,-1174},{1648,-1159},{1812,-1218},{1960,-1304},{2145,-1370}},0,7.2f,4);
 // Waterside streets reach the bridgeheads. Keep the towpath continuous.
 for(int s=-1;s<=1;s+=2){
  for(int j=-1;j<=1;j++){
   float x=riverX(j*960);
   float z=960.f*j;
   branch({{x+87*s,z-28},{x+87*s,z},{x+87*s,z+27}},0,7,0);
  }
  branch({{riverX(-1296)+s*87,-1296},{s*176.f,-1291},{s*211.f,-1181},{s*183.f,-978}},0,6,0);
 }
 branch({{-1740,1660},{-1554,1655},{-1392,1511},{-1137,1450}},0);
 branch({{-2100,-2780},{-1724,-2693},{-1478,-2530},{-1134,-2683},{-740,-2780}},0,8,4);
 streets();markets();
 // Keep direct access to the apron and the promenade. There is no road across the estuary.
 way(site(-2640,-2800),540,8,false);way(site(-2640,-2800,1),880,9,false);
 way(site(-1140,3390),1030,9,true);way(site(111,3390),1249,9,true);
 way(site(-790,3390,1),34,8,true);way(site(780,3390,1),88,6,true);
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
