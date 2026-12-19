// Infill the individual spaces between older thoroughfares. Streets of
// attached houses use the true width of each plot, sharing a building
// line and turning together into lanes off the main road.
static int houseRows,passages,shops,offices;
static int useAt(float x,float z,int seed){
 int n=hash(seed)%100;
 if(x>0&&x<677&&z>-512&&z<186)
  return n<5?28:n<16?11:n<32?12:n<39?19:25;
 if(x<0&&x> -630&&z> -285&&z<245)
  return n<38?parade[(n+7)%14]:n<56?25:n<63?11:n<72?12:3;
 if(x< -593&&x> -901&&z<517&&z> -180)
  return n<19?25:n<38?12:n<48?28:n<62?18+n%4:3;
 if(z>2100&&x<0)return n<20?34:n<29?24:33;
 if(z>2870)return n<13?28:n<26?19+n%4:n<53?11:3;
 if(x>625&&x<902&&z<0&&z> -620)return n<15?25:n<31?9:n<56?11:3;
 return n<7?13:n<10?14:n<15?9:n<25?3:n<65?2:1;
}
static bool dry(float x,float z){
 if(ab(x-riverX(z))<130||ridge(x,z)>.005f)return false;
 if(ab(z-240)<2190&&ab(x+308)<19)return false;
 return true;
}
static void stitch(int x,int z,int radius,int depth,int turns,int salt){
 int start=buildingN;
 for(int attempt=0;attempt<turns;attempt++){
  U a=hash(18731*attempt+salt),u=hash(a);
  float left=x+int(a%(2*radius))-radius,top=z+int(u%(2*depth))-depth;
  if(!dry(left,top))continue;
  if((z< -2500||z>2700)&&chord({(left-x)/radius,0,(top-z)/depth})>1.f+.011f*(int(hash(a)%22)-11))continue;
  int dir=(a>>19)&3;
  F origin=site(left,top,dir);
  int n=4+u%9;
  // A free lane determines the row. Never draw over a house or a turn.
  int l=0;
  for(;l<n;l++){
   V p=origin.at(l*8,0,0)-merseyOrigin;
   if(!dry(p.x,p.z)||area(p.x,p.z,4,4))break;
  }
  if(l<4)continue;
  int written=0;
  for(int k=0;k<2;k++){
   F f=origin.sub(k?(l-1)*8.f:0,0,0,k*2);
   float here=-3.97f;
   int j=0;
   while(here<l*8-10){
    V p=f.at(here+5,0,11.8f)-merseyOrigin;
    if(!dry(p.x,p.z))break;
    int t=useAt(p.x,p.z,a%27917+j*13+k*771);
    float half=MerseyKit::plot(t,70000+buildingN,true).half();
    if(here+2*half>l*8-3.88f)break;
    F q=f.sub(here+half,.068f,5.32f);
    V c=q.at(0,0,7.1f)-merseyOrigin;
    float w=dir&1?7.25f:half-.23f,d=dir&1?half-.23f:7.25f;
    if(area(c.x,c.z,w,d)){
     here+=2;continue;
    }
    plot(q,t);shops+=t>=13&&t<=24;offices+=t==25||t==26;
    if(t<9)houseRows++;
    q.b(0,-.15f,5,2*half,.15f,15.5f,t<=8?0x948e7d:0xb1aaa0);
    if(j%4==1)lantern(q.sub(-half+.39f,0,-1.49f).item());
    // The gate is on the right. Keep bins by the wall opposite it on
    // the northern terraces, leaving the whole path to the kerb open.
    if(j%4==2){
     float bin=t<9&&z< -2500?.68f-half:half-.68f;
     refuse(q.sub(bin,0,-1.1f).item(),t<9,teal);
    }
    if(t>=13&&t<23&&j%3==1)signboard(q.sub(1.63f,0,-.94f).item(),"OPEN");
    here+=2*half+.064f;j++;written++;
   }
   if(!j)continue;
   // Adjacent party walls were dimensioned above to the centimetre.
   // Reserve the row together so no second street can enter the gardens.
   V p=f.at((l-1)*4,0,12)-merseyOrigin;
   reserve(p.x,p.z,dir&1?7.6f:4*l,dir&1?4*l:7.6f);
  }
  if(!written)continue;
  V p=origin.at((l-1)*4,0,0)-merseyOrigin;
  reserve(p.x,p.z,dir&1?5:4*l,dir&1?4*l:5);
  F g=origin.sub((l-1)*4.f,0,0);
  g.b(0,-.08f,0,8*l,.088f,6.2f,0x716e6b,2);
  for(int s=-1;s<=1;s+=2)g.b(0,-.09f,4.37f*s,8*l,.158f,2.54f,0xb0a79c);
  // Pass behind the lamps and bins along the inside of the footway.
  walkway(g.at(0,.073f,-4.88f),V{float(g.dx),0,float(g.dz)});
  passages++;
 }
 if(out)logline("HAVEN infill x=%d z=%d plots=%d",x,z,buildingN-start);
}
static void grain(){
 passages=shops=offices=houseRows=0;
 // Small parcels first in the historical centres and around the stations.
 stitch(-396,27,268,363,1710,5711);
 stitch(425,-76,279,399,1630,24174);
 stitch(-602,356,407,285,1920,60139);
 stitch(561,375,419,304,1336,70270);
 stitch(-745,-469,336,350,740,1291);
 stitch(874,-392,276,328,770,248);
 stitch(1664,-3420,379,315,2266,4591);
 stitch(-3110,-4050,332,267,2096,3244);
 stitch(-690,2957,425,314,640,2810);
 stitch(710,3121,370,186,701,6125);
 stitch(358,-614,239,295,670,1128);
 stitch(-310,-564,176,223,523,721);
 stitch(780,743,222,194,369,921);
 stitch(713,2583,234,283,480,6145);
 if(out)logline("HAVEN passages=%d terraces=%d extraShops=%d extraOffices=%d",passages,houseRows,shops,offices);
}
