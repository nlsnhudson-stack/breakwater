// The upper quays are old bonded warehouses and red brick workshops. The
// lower river opens out into terraced parks, flood walls and the esplanade.
static void embankment(){
 for(int side=-1;side<=1;side+=2)for(int i=-8;i<14;i++){
  float z=240*i+120;
  for(int j=0;j<10;j++){
   float u=z-108+24*j;
   block(62.2f*side,-4.3f,u,4.4f,4.36f,24,0x8e8573,brick);
   block(69*side,-.16f,u,11,.218f,24,0xb2ab9d,0);
   if((j==0||j==9)&&((i+(j==9))%4==0))continue;
   F h=site(side*61.3f,u,1,.06f);
   Props::railing(h.item(),24);
   if(j%3==1)lantern(h.sub(0,0,1.81f*side).item());
   if(j%3==2)bench(site(side*67,u,side==1?1:3,.06f).item());
  }
  if(i>=9&&!(i%2))continue;
  if(i<8){
   way(site(side*90,z-120,1),240,7,false);
   way(site(90*side,z,side<0?2:0),90,7,false);
  }
  for(int j=-6;j<=6;j++){
   float offset=j*15;
   if(!j||i==13)continue;
   int type=i>8?5:i< -5?33:ab(i)>3?2:j%3==0?12:j%3==1?28:25;
   if(i>=8||i< -5){tree(site(side*81,z+offset).item(),i*19+j,1.54f);continue;}
   F a=site(side*98,z+offset,side==1?1:3);
   plot(a,type);
   if(j%2)tree(site(side*78,z+offset).item(),i*273+j,1.27f);
  }
 }
}
static void court(float x,float z,int seed){
 // The gaps between the long streets get their own service access. Avoid
 // the underground line and the station throat, and protect landmark sites.
 F f=site(x,z);
 f.b(0,-.13f,0,240,.127f,6.4f,0x676566,2);
 for(int k=-1;k<=1;k+=2){
  f.b(0,-.09f,k*6,214,.161f,5.64f,0xb4ae9f);
  F g=f.sub(0,.071f,0,k<0?2:0);
  for(int i=-7;i<=7;i++){
   if(x==-300&&ab(i)<2)continue;
   U h=hash(seed+i+315*k);float u=i*13.74f;
   int t=ab(x)<700&&ab(z)<480?(h%11==0?26:h%8==1?10:h%5==0?11:h%4==0?12:25):
       h%9==0?9:h%11==0?13:1+h%5;
   plot(g.sub(u,0,8),t);
   if(i%3==1)lantern(g.sub(u,0,4).item());
   if(!(i%3))tree(g.sub(u,0,5).item(),seed+i,1.19f);
  }
 }
}
static void neighbourhoods(){
 for(int side=-1;side<=1;side+=2){
  for(int i=1;i<=5;i++)for(int j=-5;j<5;j++){
   if(side<0&&i==3&&j<2)continue;
   if(side>0&&((i==4&&j==3)||(i==1&&j==-1)||(i==2&&j==0)))continue;
   if((i>=4||ab(j)>2)&&(i+j+side)%3)continue;
   float x=side*(60+240*i),z=240*j+120;
   court(x,z,7643*i+29*j+side);
  }
  for(int i=0;i<5;i++)for(int j=-5;j<=6;j++){
   float x=side*(300+240*i),z=240*j+120;
   if(i>3&&j==3)continue;
   for(int k=-1;k<=1;k+=2){
    float u=z+60*k;
    if(side==1&&i==3&&j==3)continue;
    if(side==-1&&i==2&&j<2)continue;
    if(side==-1&&i==0)continue;
    for(int n=0;n<7;n++)tree(site(x-45+n*15,u).item(),i*431+n,1.45f);
    for(int s=-1;s<=1;s+=2){
     F hedge=site(x+s*67,u).item();
     hedge.b(0,-.04f,0,25,.52f,.58f,0x536332,leaf);
     for(int r=-4;r<=4;r++)hedge.b(r*2.8f,.48f,0,2.83f,.54f,.77f,tint(0x53713a,(r+4)%3*5),leaf);
    }
   }
  }
 }
 // Add connected squares in the inner suburbs and at the station approach.
 for(int i=0;i<4;i++){
  float x=i==0?-540:i==1?540:i==2?300:-780;
  float z=i==0?195:i==1?49:i==2?-187:446;
  float sign=i==1?1:-1;
  for(int s=-1;s<=1;s+=2){
   float xx=x+s*47;
   block(xx,-.08f,z,28,.141f,58,0xb7aea0,0);
   Props::publicArt(site(xx,z,0,.061f).item(),s==1);
   for(int j=-2;j<=2;j++)if(j){
    F b=site(xx,z+j*11,0,.061f).item();
    if(i==0)Props::stall(b,j);else tree(b,j+7*i,.92f);
   }
   for(int j=-3;j<=3;j++)if(j)bench(site(xx+6,z+j*8,1,.061f).item());
   for(int j=-2;j<=2;j++)plot(site(xx+s*18,z+j*14,s>0?1:3),i?25:18+j+2);
  }
 }
}
static void seaside(){
 for(int k=0;k<42;k++){
  float x=159+28*k;
  if(ab(x-780)<34||ab(x-965)<47)continue;
  F f=site(x,3437,0,.061f);
  Props::railing(f.sub(0,0,-26).item(),28);
  Props::flags(f.sub(0,0,-17).item(),k);
  if(k%3==0)Props::stall(f.sub(-7,0,-8).item(),k);
  if(k%4==0)Props::bicycle(f.sub(9,0,-13).item(),teal);
  for(int j=-1;j<=1;j++){
   F a=f.sub(j*5,0,1);
   table(a.item(),oak,1);Props::parasol(a.sub(1.28f,0,0).item(),k&1?teal:ox);
  }
  // Beach huts with individual doors, projecting paintwork and bargeboards.
  for(int j=-2;j<=2;j++){
   F b=f.sub(j*4.1f,0,13).item();U c=accent(k*43+j);
   b.b(0,0,0,3.33f,.14f,3.38f,walnut,wood);
   for(int s=-1;s<=1;s+=2){
    b.b(s*1.51f,.14f,0,.147f,2.33f,3.19f,c,wood);
    b.b(s*.978f,.14f,-1.504f,1.11f,2.33f,.137f,c,wood);
    b.b(s*1.49f,.12f,-1.566f,.101f,2.43f,.16f,cream,wood);
   }
   b.b(0,.14f,1.514f,3.09f,2.33f,.127f,c,wood);
   b.b(0,.14f,-1.518f,.84f,2.33f,.12f,cream,wood);
   b.b(.269f,1.11f,-1.63f,.105f,.125f,.112f,brass,metal);
   slope(b,0,2.45f,0,3.49f,.875f,3.49f,.163f,3.48f,0x4c5861,wood);
  }
 }
 // Close the blank verge between the promenade and hotel row.
 for(int i=0;i<4;i++){
  float x=300+240*i;
  block(x,-.08f,3379,240,.132f,19,0xb3ad9c);
  for(int j=-6;j<=6;j++){
   if(i==2&&!j)continue;
   F f=site(x+15*j,3400,2,.061f);
   plot(f,j%5==0?28:j%3==0?19:j%3==1?20:39);
  }
 }
}
