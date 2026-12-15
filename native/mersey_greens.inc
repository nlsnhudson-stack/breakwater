// Rear service streets, courtyard offices, gardens and the country fringe.
// Keep the entrances, station shafts, viaducts and approaches to monuments
// clear. Give the wide roads routes into the middle of each block.
static bool civicReserve(int x,int z){
 return (x==-780&&z<516)||(x==-540&&ab(z-196)<65)||
        (x==300&&(ab(z+178)<76||ab(z+50)<50))||
        (x==540&&ab(z-48)<60)||(x==-300&&ab(z-536)<66)||
        (x==1020&&ab(z-876)<112);
}
static void pocket(F f,int n,bool urban){
 F garden=f.sub(0,.019f,0);
 U colour=n%2?0x77824a:0x657d43;
 f.b(0,-.073f,0,31,.092f,44,urban?0xafa69a:colour,urban?0:1);
 for(int s=-1;s<=1;s+=2){
  F bed=garden.sub(s*11.25f,0,0).item();
  bed.b(0,0,0,5.81f,.21f,40,urban?stone:0x99836c,brick);
  bed.b(0,.207f,0,5.51f,.083f,39.63f,0x4f6334,leaf);
  for(int j=-2;j<=2;j++){
   U h=hash(n+77*j+9*s);
   tree(bed.sub((int(h%5)-2)*.45f,.286f,8*j).item(),h%756,1.31f+.013f*(h%67));
  }
  for(int j=-1;j<=1;j+=2){
   bench(garden.sub(s*7,0,10*j,s<0?1:3).item());
   if(urban)lantern(garden.sub(s*7,0,14*j).item());
  }
 }
 if(!urban){
  garden.b(0,0,0,3.7f,.027f,44,0xb59879,1);
  garden.b(0,.002f,0,16,.028f,3.7f,0xb59879,1);
 }else{
  for(int i=-3;i<=3;i++)garden.b(0,0,i*6,16,.018f,.18f,0x8a8179);
  if(n%5==0)Props::publicArt(garden.item(),n%3!=0);
  else for(int i=-2;i<=2;i++)
   pot(garden.sub(4,0,i*6).item(),1.38f,0xb2734a,n+i);
 }
}
static void backstreets(){
 for(int i=-5;i<=5;i++)if(i)for(int j=-4;j<=4;j++)for(int side=-1;side<=1;side+=2){
  int x=i<0?240*i-60:240*i+60,z=j*240+60*side;
  if(civicReserve(x,z))continue;
  U h=hash(1499*i+27*j+side);
  bool inner=ab(i)<=3&&ab(j)<=2;
  bool centre=ab(i)<=2&&ab(j)<=1;
  bool tube=x==-300&&!(j%2)&&side==1;
  bool sideStreet=(x==-540||x==540||x==300||x==780)&&z>-480&&z<480;
  if(!inner&&h%3==1)continue;
  F f=site(x,z);
  float edge=sideStreet?94:120;
  if(centre&&!tube)f.b(0,-.079f,0,212,.06f,72,0x9c998e);
  if(!tube){
   f.b(0,-.05f,0,edge*2,.052f,6.8f,inner?0x616363:0x877b6c,2);
   if(sideStreet){
    // Feed the lane from the broad, unbuilt corners between plots.
    for(int k=-1;k<=1;k+=2){
     f.b(k*90,-.048f,0,5.7f,.051f,51,0x616363,2);
     f.b(k*105,-.042f,side*26,30,.044f,5.73f,0x616363,2);
    }
   }
  }
  for(int k=-1;k<=1;k+=2){
   F g=f.sub(0,0,0,k==1?0:2);
   if(!tube)g.b(0,-.074f,5.26f,edge*2,.157f,3.7f,0xb2ad9f);
   if(!inner||(!centre&&((h+k)%3))||tube){
    if(tube){
     // Leave the centre open for the station stair void, including the
     // rear lip at the bottom of the flight.
     for(int dir=-1;dir<=1;dir+=2){
      g.b(dir*51,-.065f,22,66,.09f,26,0xbcb291);
      for(int p=0;p<5;p++){
       F row=g.sub(dir*(26+13.2f*p),.025f,22);
       plot(row,p==0?19:p==2?20:p==4?13:12);
       if(p%2==0)Props::stall(row.sub(0,0,-9).item(),p+dir);
       else Props::flags(row.sub(1,0,-10).item(),p*5+dir);
      }
     }
     for(int t=-4;t<=4;t++)if(t&&t!=1&&t!=-1){
      F a=g.sub(t*17,.023f,17);
      tree(a.item(),t+71,1.51f);
      bench(a.sub(2.36f,0,0,1).item());
      if(t%2)lantern(a.sub(-2.44f,0,0).item());
     }
    }else for(int t=-3;t<=3;t++){
     F a=g.sub(23*t,0,18);
     tree(a.item(),i+j+t,1.4f+(hash(t+h)%6)*.12f);
     a.item().b(0,-.05f,1.79f,19,.98f,.63f,0x566e39,leaf);
    }
    continue;
   }
   int gap=int(hash(h+k)%7)-3;
   for(int t=-5;t<=5;t++){
    F a=g.sub(t*14.25f,.083f,7.14f);
    int n=hash(h+17*k+43*t)%1573;
    if(t==gap||(!centre&&n%7==0)){
     if(n&1)Props::cargo(a.sub(2,0,2).item(),0);
     refuse(a.sub(-3,0,2).item(),true,teal);
     tree(a.sub(0,0,6).item(),n,1.72f);
    }else{
     int type=centre?(n%5==0?26:n%13==0?28:n%7==0?12:n%2==0?25:11):
                     (n%13==0?24:n%11==0?13:1+n%4);
     plot(a,type);
    }
    if(t%3==0)lantern(a.sub(3.73f,0,-3.2f).item());
   }
  }
  if(!sideStreet&&!tube)for(int k=-1;k<=1;k+=2)pocket(site(x+k*94,z+27),h%987,inner);
 }
}
static void parkland(){
 for(int k=0;k<2;k++){
  int x=k?-1740:1740,z=k?1500:-1380,top=k?26:32;
  F f=site(x,z,0,top-.05f);
  f.b(0,-.01f,-39,5.85f,.05f,42,0xac9479);
  for(int s=-1;s<=1;s+=2){
   f.b(30*s,-.018f,-51,60,.049f,3.78f,0xac9479);
   for(int q=-4;q<=4;q++){
    int u=(hash(k*4+q*7+s)%14)+38;
    tree(f.sub(s*u,0,q*11).item(),q+12,1.56f+.21f*(u%4));
    if(q%2==0)bench(f.sub(s*32,0,q*10,s<0?1:3).item());
    F border=f.sub((q+4)*6.34f*s+4*s,0,-58);
    border.item().b(0,-.05f,0,6.33f,.927f,.87f,0x93866a,brick);
    border.item().b(0,.872f,0,6.33f,.16f,.91f,stone,brick);
   }
   for(int q=0;q<5;q++){
    if(q>=2)tree(f.sub(s*(7+6*q),0,-55).item(),s+4*q,1.56f);
    if(q%2==0)lantern(f.sub(s*3.91f,0,-24-8*q).item());
    bench(f.sub(s*(7+6*q),0,-48.52f).item());
   }
   for(int j=0;j<top;j++){
    // Stone steps meet the summit path and the foot of each hill.
    F wall=site(x+2.38f*s,z+60+(top-j-.5f)*3.65f,0,j).item();
    wall.b(0,-1,0,.56f,2.15f,3.65f,0x938369,brick);
    wall.b(0,1.146f,0,.637f,.16f,3.67f,0xb2a486,brick);
    if(j%6==0)lantern(wall.sub(0,1.3f,0).item());
    float radius=60+(top-j-1)*3.42f;
    for(int q=0;q<9;q++){
     U h=hash(3217*s+433*j+17*q);
     float u=(.002f*(h%1000)-1)*radius;
     if(ab(u)<(s==1?32:10))continue;
     float scale=1.37f+.01f*(h%129);
     tree(site(x+u,z+s*(radius-1.85f),0,j+.95f).item(),q+j,scale);
     if(ab(u)>22)tree(site(x+s*(radius-1.85f),z+u,0,j+.95f).item(),13+q+j,scale);
    }
   }
  }
  boards(f.sub(-7,0,-59),k?"OBSERVATORY":"CASTLE",teal);
  if(k)way(site(x,1655,1),18,5.3f,false);
  else way(site(x,-1205,1),34,5.3f,false);
 }
}
static void greens(){
 backstreets();parkland();
 for(int s=-1;s<=1;s+=2)for(int v=0;v<3;v++){
  int x=s*3880,z=(v-1)*1920;
  F f=site(x,z);
  for(int k=-1;k<=1;k+=2){
   F g=f.sub(0,0,0,k>0?0:2);
   g.b(0,-.042f,8.57f,181,.143f,7.1f,0xb9ac98);
   walks[walkCount++]=g.sub(0,.108f,8.23f);
   for(int j=-5;j<=5;j++){
    F a=g.sub(j*15,.101f,6.23f);
    if(j%3==0)lantern(a.item());
    if(j%3==1)bench(a.item());
    if(j%3==-1)tree(a.item(),v+j,1.01f);
    if(j==2&&k==1)postBox(a.sub(2.68f,0,0).item());
    if(j==-2&&k==1)phone(a.sub(2.43f,0,0).item());
    for(int n=0;n<3;n++)tree(g.sub(15*j+n*5,0,34+hash(j*31+n)%7).item(),v+31*n,1.7f+.15f*n);
    F a1=g.sub(j*15,0,29).item();a1.b(0,-.041f,0,14.07f,1.34f,.572f,0x516532,leaf);
   }
  }
 }
}
