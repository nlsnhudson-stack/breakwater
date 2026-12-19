// Crown Docks, inland side of the bonded stores. The access spine comes
// in at the lighthouse road and crosses Fish Lane between the two yards.
static void freight(){
 const U paint[]={0x2b5965,0x994738,0x214365,0x53775c,0xba7a39,0xd0d0c3,0x894953,0x3c7482};
 const char* names[]={"CHANDLERY","BALTIC TIMBER","FISH AUCTION","ROYAL MAIL","BONDED STORES","EXCISE","NORTH SEA FRUIT"};
 way(site(-1138,3328),956,8.6f,false);
 way(site(-1138,3279),956,6.9f,false);
 for(int j=0;j<3;j++){
  float x=j==0?-896:j==1?-515:-313;
  way(site(x,3279,1),49,6,false);
 }
 int boxes=0;
 for(int i=0;i<7;i++){
  constexpr float points[]={-1088,-947,-752,-566,-403,-262,-817};
  float x=points[i];F depot=site(x,3302);
  Grounds::store(depot.item(),names[i],paint[(i*3+2)%8]);
  for(int k=-1;k<=1;k+=2){
   Grounds::flood(depot.sub(22.7f*k,.016f,-17).item(),11.2f);
   for(int j=-1;j<=1;j++){
    F pad=depot.sub(k*15.78f,.005f,18*j);
    pad.b(0,0,0,8,.031f,.118f,0xe9aa3e,2);
   }
   Grounds::wagon(depot.sub(k*15.7f,.016f,k<0?18.41f:-18.42f,k<0?1:3).item(),paint[i],paint[(i+4)%8]);
  }
 }
 // Keep public road edges clear for articulated vehicles. Stack castings,
 // locking bars and doors retain the same owner as their individual stack.
 const float stacks[]={-1036.f,-1009.f,-858.f,-700.f,-672.f,-476.f,-448.f,-354.f,-214.f};
 for(float x:stacks){
  F base=site(x,3304);
  base.b(0,-.114f,0,25,.14f,38,0x6d7173,2);
  for(int q=-3;q<=3;q++)for(int side=-1;side<=1;side+=2){
   F bay=base.sub(side*5.6f,.026f,q*4.33f).item();
   U h=hash(int(x)*173+q*1061+side);
   if((h%6)==1)continue;
   for(int k=0;k<=int(h%4);k++){
    Marks::container(bay.sub(0,k*2.6f,0),paint[(hash(h+k))%8],false);boxes++;
   }
  }
  for(int j=-1;j<=1;j+=2)base.b(10*j,.031f,0,.16f,.019f,35,0xe6c052,2);
 }
 F silos=site(-601,3302);
 for(int i=0;i<4;i++){
  F silo=silos.sub(0,0,(i-1.5f)*8.35f).item();
  Grounds::tank(silo,3.26f,14.8f,0xbbb9ae);
  silo.b(-2.73f,14.82f,0,1.84f,.416f,8.4f,0x343d45,metal);
 }
 F span=silos.item();span.b(-2.8f,15.35f,0,1.42f,.75f,33.4f,0x747e86,metal);
 for(int k=0;k<24;k++){
  F quay=site(-1124+k*37,3334);
  if(ab(quay.o.x+631)<19)continue;
  lantern(quay.item());
  if(k%4==1)Props::cargo(quay.sub(4,0,0).item(),k%2);
 }
 boards(site(-655,3322,1),"CUSTOMS",navy);boards(site(-665,3284,3),"CROWN DOCKS",navy);
 if(out)logline("HAVEN freight depots=7 silos=4 added_containers=%d",boxes);
}
// Small public places on the way to the train. The descending stair and
// the cross-pavement line used to catch a train stay unobstructed.
static void stationPlazas(){
 for(int i=-4;i<=4;i++){
  float z=480*i+42;
  for(int s=-1;s<=1;s+=2){
   F p=site(-308+s*10,z,s<0?3:1,.005f);
   for(int j=0;j<3;j++){
    float v=(j-1)*8;
    F q=p.sub(v,0,0);
    V at=q.o-merseyOrigin;
    if(ab(at.x+308)>14||ab(at.z)<22)continue;
    q.b(0,-.061f,0,7.96f,.098f,5.5f,0xaea696);
    if(i==0&&s<0&&j==0)continue;
    if(j==0)cycles(q.sub(0,.037f,0));
    if(j==1){
     bench(q.sub(0,.037f,0).item());
     refuse(q.sub(1.71f,.037f,0).item(),false,teal);
    }
    if(j==2){
     F planter=q.sub(0,.037f,0).item();
     planter.b(0,0,0,2.76f,.31f,2.5f,0x8b5941,brick);
     tree(planter.sub(0,.31f,0).item(),i*33+s,1.38f);
    }
   }
  }
 }
}
