// Water is -1.19 m at mean tide. Fixed inshore boats sit alongside the
// fingers, well inside the first coastal service. Their hulls, cabins,
// mooring lines and fishing gear use independent owners from the jetty.
static void fishingBoat(F f,int seed,int hand){
 f=f.item();U c=accent(seed);
 for(int j=-9;j<=9;j++){
  float u=j/9.f,w=1.59f-.33f*u*u-.91f*mx(0,u*u*u);
  f.b(.58f*j,-.86f,0, .591f,.94f,w*1.71f,Marks::tile,wood);
  f.b(.58f*j,.07f,0,.591f,.63f,w*2,c,wood);
  f.b(.58f*j,.697f,0,.591f,.116f,w*2,oak,wood);
  for(int s=-1;s<=1;s+=2){
   f.b(.58f*j,.81f,s*w,.591f,.39f,.115f,c,wood);
   f.b(.58f*j,1.19f,s*w,.591f,.09f,.144f,cream,wood);
  }
 }
 f.b(1,.81f,0,3.31f,1.09f,2.31f,cream,wood);
 f.b(1,1.89f,0,3.25f,.92f,2.26f,0x476d7d,pane);
 for(int s=-1;s<=1;s+=2){
  for(int i=-1;i<=1;i++)f.b(1+1.59f*i,1.89f,1.11f*s,.132f,.93f,.144f,cream,wood);
  f.b(-.91f,2.14f,s*.81f,.24f,.66f,.23f,iron,metal);
  for(int j=-1;j<=1;j++){
   F pot=f.sub(-3.39f+.84f*j,.81f,s*.55f);
   pot.b(0,0,0,.74f,.54f,.94f,0x544d32,wood);
   for(int k=-1;k<=1;k++)pot.b(k*.21f,0,0,.045f,.566f,.971f,Marks::amber,wood);
  }
 }
 f.b(1,2.81f,0,3.63f,.16f,2.62f,c,metal);
 f.b(.42f,2.97f,0,.104f,3.84f,.104f,iron,metal);
 f.b(.42f,5.81f,0,.091f,.097f,2.51f,cream,wood);
 f.b(.42f,6.81f,0,.17f,.214f,.168f,ember,lamp);
 f.b(-.14f,6.06f,0,1.13f,.547f,.056f,c,wood);
 Marks::bar(f,{.42f,5.82f,0},{4.6f,1.19f,0},.058f,steel);
 for(int i=-1;i<=1;i+=2)
  Marks::bar(f,{4.39f*i,1.25f,hand*1.08f},{5.40f*i,1.541f,hand*2.994f},.068f,walnut,wood);
}
static void quay(){
 // Keep the head of the quay level with the sandy shore. Pairs of
 // piles continue beneath every joint down through the water line.
 Sites::apron(site(1490,3471),116,26,0xb2a288,.041f);
 for(int j=-7;j<=7;j++){
  F q=site(1490+j*7.7f,3484);
  q.b(0,-.49f,0,7.701f,.54f,3.73f,walnut,wood);
  for(int s=-1;s<=1;s+=2)q.item().b(0,-4.3f,s*1.6f,.331f,4.35f,.357f,walnut,wood);
  if(j%3){
   bench(q.sub(0,.05f,0).item());
   lantern(q.sub(2,.05f,0).item());
  }
 }
 for(int i=-1;i<=1;i++){
  F f=site(1490+46.2f*i,3485.86f,2);
  for(int j=0;j<8;j++){
   F q=f.sub(0,0,1.8f+j*3.6f);
   q.b(0,-.39f,0,3.37f,.44f,3.61f,walnut,wood);
   for(int k=-4;k<=4;k++)q.b(0,.048f,k*.4f,3.42f,.031f,.389f,tint(oak,k*6),wood);
   for(int s=-1;s<=1;s+=2){
    F pile=q.sub(s*1.61f,0,0).item();
    pile.b(0,-4.4f,0,.286f,4.71f,.301f,iron,metal);
    pile.b(0,.31f,0,.364f,.081f,.388f,cream,metal);
   }
  }
  for(int s=-1;s<=1;s+=2)for(int j=0;j<2;j++)
   fishingBoat(f.sub(s*4.82f,-1.19f,7.2f+j*14.4f,3),61+i*23+s+j*5,s);
 }
}
static void strand(){
 int first=buildingN;
 Road loop={{{1360,3390},{1417,3362},{1510,3384},{1630,3378},{1750,3392},{1807,3324},
             {1757,3210},{1614,3152},{1472,3186},{1405,3279},{1417,3362}},11,7.3f};
 Road cut={{{1472,3186},{1512,3253},{1611,3270},{1691,3320},{1630,3378}},5,5.9f};
 loop.lay();cut.lay();loop.front(6,0);cut.front(6,1);
 Villages::Parish p={1490,3453};
 p.walk({{-131,0},{-88,0},{-52,0},{0,0},{66,0},{104,0},{151,0},{197,0}},4.1f);
 // Continue the service road to the market loading bay. Pedestrians
 // cross before the first kiosk, with the rest of the boardwalk on foot.
 p.road({{-130,-63},{-115,-34},{-113,0}},4.85f,0);
 way(site(1377,3451,1),11,4.85f,true);
 way(site(1374.65f,3461.1f),64,5.3f,true);
 for(int i=-2;i<=2;i++)site(1377,3453).b(0,.051f,i*.66f,4.96f,.01f,.33f,chalk,2);
 for(int i=0;i<5;i++)Grounds::bollard(site(1439,3459+i*1.41f,0,.041f).item());
 p.walk({{-49,19},{-26,19},{0,19},{21,19},{50,19}},3.29f);
 quay();
 for(int i=-3;i<=3;i++){
  constexpr const char* shops[]={"TACKLE","OYSTERS","WHELKS","FRESH CRAB","MUSSELS","SMOKEHOUSE","BOAT HIRE"};
  kiosk(p.at(14*i,10,0,.041f),shops[i+3],accent(27+i),i+11);
  if(i%2)Props::cargo(p.at(14*i+4,10,0,.041f).item(),0);
  else Props::bicycle(p.at(14*i+4,10,0,.041f).item(),navy);
 }
 // Changing cabins are set out in short groups with a clear path in
 // front of their porches and dune grass at the back.
 for(int k=0;k<4;k++)for(int j=0;j<5;j++){
  F h=p.at(76+27*k+4.43f*j,-10).item();
  U c=accent(k*37+j*23);
  h.b(0,-.092f,0,3.86f,.264f,5.87f,oak,wood);
  h.b(0,.169f,.51f,3.52f,2.52f,4.24f,c,wood);
  h.b(0,.172f,-1.641f,1.08f,2.2f,.139f,cream,wood);
  h.b(.394f,1.131f,-1.751f,.103f,.115f,.099f,brass,metal);
  for(int s=-1;s<=1;s+=2){
   h.b(s*1.68f,.17f,-2.81f,.123f,2.53f,.122f,cream,wood);
   h.b(s*1.68f,1.03f,-2.19f,.121f,.119f,1.31f,cream,wood);
   h.b(s*1.12f,1.34f,-1.62f,.78f,.72f,.123f,glass,pane);
  }
  slope(h,0,2.686f,0,4.05f,1.3f,6.21f,.149f,6.19f,slate,wood);
  h.b(0,3.98f,0,.192f,.095f,6.26f,c,wood);
 }
 constexpr int stands[]={202,326,449,581,688,856,1064,1163,1287,1390};
 for(int i=0;i<10;i++){
  int x=stands[i];U c=accent(13*i);
  F f=site(x,3472,0,-.05f);
  kiosk(f,i%3==0?"ICE CREAM":i%3==1?"ROCK":"HOT TEA",c,i);
  for(int s=-1;s<=1;s+=2){
   bench(f.sub(5*s,0,0).item());
   Props::parasol(f.sub(10*s,0,0).item(),c);
   table(f.sub(12*s,0,0).item(),oak,true);
   Props::stall(f.sub(19*s,0,0).item(),i+s);
  }
 }
 if(out)logline("HAVEN strand plots=%d boats=12 huts=20 kiosks=17",buildingN-first);
}
