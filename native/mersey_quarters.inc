// Public right of way follows the river and meets the foot of each bridge.
// Put the masonry quays on the inside of the old wharves. The upper
// reach and the estuary give way to more open, tree-lined towpaths.
static void embankment(){
 for(int side=-1;side<=1;side+=2){
  // Connect the towpath to both raised pavements at each crossing.
  for(int j=-2;j<=2;j++)for(int s=-1;s<=1;s+=2){
   float z=j*960.f,edge=z+s*(j?7.f:9.f);
   float h=Marks::bridgeGrade(riverX(edge)+side*66-riverX(z))+.145f;
   for(int i=0;i<16;i++){
    float u=edge+s*(i+.5f)*.42f;
    block(riverX(u)+side*66,-.06f,u,3.2f,.12f+(h-.06f)*(16-i)/16,.423f,stone,0);
   }
  }
  for(int j=-450;j<678;j++){
   float z=5*j,r=riverX(z),q=riverX(z+5);
   bool city=z>=-1360&&z<1480;
   V a={r+side*66,0,z},b={q+side*66,0,z+5};
   ribbon(a,b,city?10.f:4.57f,.134f,0,city?0xb9b1a0:0xb0a080,0,.06f);
   if(ab(z-960*fl(z/960+.5f))<14)continue;
   if(city){
    F rail=site(r+side*62,z,1,.06f).item();
    rail.b(0,0,0,.12f,1.11f,.105f,teal,metal);
    for(int h=0;h<2;h++)ribbon(a,b,.097f,.088f,-3.95f*side,teal,metal,.69f+h*.48f);
    if(j%8==0)lantern(site(r+side*64,z,0,.06f).item());
    if(j%13==0)bench(site(r+side*69,z,side>0?1:3,.06f).item());
   }
   if(ab(z)<818&&ab(z)>15&&j%4==1){
    F terrace=site(r+side*75,z,side>0?1:3);
    terrace.b(0,-.079f,0,20,.147f,9,0xaaa399);
    tree(terrace.sub(-6,.068f,1).item(),j,1.42f);
    bench(terrace.sub(-3,.068f,.79f).item());
    if(j%12==1){
     table(terrace.sub(3,.068f,1).item(),oak,0);
     Props::parasol(terrace.sub(4.44f,.068f,1).item(),side==1?ox:teal);
    }
   }
   if(z<-1330||z>1470||ab(z)<42)continue;
   a.x+=side*21;b.x+=side*21;
   surf(a,b,7,0,j);
   if(j%26==0){
    V u=roadPoint({180.f*side,0,z});
    ribbon(a,u,5,.123f,0,0x746e69,2,.007f);
   }else if(j%3==0&&ab(j%26)>2&&ab(j%26)<24){
    F h=site(r+side*99,z,side>0?1:3);
    V v=h.at(0,0,8)-merseyOrigin;
    if(Parish::area(v.x,v.z,8,6))continue;
    plot(h,ab(z)>811?2:j%5==0?28:j%3==1?25:12);
    tree(site(r+side*78,z).item(),j*31,1.25f);
   }
  }
 }
}
// The last lots before Jubilee Bridge turn towards the water. The
// opposite kerb stops short of the stairs. Append these plots after the
// rest of the town so its owner numbers and frontage seeds stay fixed.
static void bridgeheads(){
 namespace Kit=MerseyKit;
 constexpr float y=.082f;
 int first=buildingN;
 for(int s=-1;s<=1;s+=2){
  // Close the two breaks between Quay Street and the approach junction.
  float x=87.f*s;
  surf({x,0,-40},{x,0,-28},7,0,0);
  surf({x,0,27},{x,0,45},7,0,0);
  for(int k=-1;k<=1;k+=2){
   bool west=s<0,north=k<0;
   // Leave the older side streets and their entrances open. The long
   // frontages are on opposite corners of the crossing.
   float end=west?(north?175.f:137.f):(north?125.f:164.f);
   block(s*(91+end)*.5f,-.08f,k*15.55f,end-91,.16f,21,0xbcb3a4,0);
   block(s*94,-.08f,k*31.5f,6,.16f,11,0xbcb3a4,0);
   block(s*82.72f,-.08f,k*6.98f,1.42f,.158f,3.87f,stone,0);
   for(int i=-3;i<=3;i++)block(x+i*.86f,.002f,k*7.48f,.42f,.011f,3.01f,chalk,2);
   int corner=west?(north?Kit::Local:Kit::Lofts):(north?Kit::Practice:Kit::Hotel);
   plot(site(95*s,18.6f*k,west?3:1,y),corner);
   auto shop=[&](float along,int kind){
    plot(site(s*along,11.5f*k,north?0:2,y),kind);
   };
   shop(116,west?(north?Kit::Corner:Kit::TeaRoom):(north?Kit::Lofts:Kit::Bistro));
   if(west||!north)shop(129,west?(north?Kit::Chips:Kit::Charity):Kit::Agent);
   if(west&&north){shop(154,Kit::Greggs);shop(167,Kit::Apartments);}
   if(!west&&!north){shop(142,Kit::Practice);shop(155,Kit::Apartments);}
   lantern(site(s*92,10*k,0,y).item());
   bench(site(s*94,30*k,west?3:1,y).item());
   Parish::walkway(site(107*s,7.45f*k,0,y).o,{float(s),0,0});
   Parish::walkway(site(92.6f*s,24*k,0,y).o,{0,0,float(k)});
   if(end>160)Parish::walkway(site(148*s,7.45f*k,0,y).o,{float(-s),0,0});
  }
 }
 // The west market backs onto the ginnel, with a clear way between
 // the stalls from High Street to the older row behind it.
 F market=site(-142,-11,0,y);
 Props::flags(market.item(),784);
 for(int s=-1;s<=1;s+=2){
  Props::stall(market.sub(4*s,0,5,s<0?3:1).item(),s<0?15:8);
  Props::stall(market.sub(4*s,0,11,s<0?3:1).item(),s<0?2:11);
 }
 for(int i=-1;i<=1;i+=2){
  F patio=site(116*i,10.33f,2,y);
  for(int s=-1;s<=1;s+=2){
   F b=patio.sub(3.24f*s,0,0);
   table(b.item(),oak,0);Props::parasol(b.sub(1.28f*s,0,0).item(),i<0?ox:teal);
  }
 }
 // Jubilee and the outer crossings have no residential street walking
 // routes of their own. Use the level span between the approach slopes.
 for(int j=-1;j<=1;j++)for(int s=-1;s<=1;s+=2){
  float z=1920.f*j;
  Parish::walkway(site(riverX(z),z+5.91f*s,0,Marks::bridgeGrade(0)+.145f).o,{float(s),0,0});
 }
 if(out)logline("HAVEN Jubilee plots=%d pavement_routes=%d",buildingN-first,Parish::peopleWays);
}
static void neighbourhoods(){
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
 for(int j=0;j<6;j++){
  F walk=site(202+180*j,3448,0,.061f);
  walks[walkCount++]=walk;
  for(int k=-5;k<=5;k++){
   float x=202+180*j+k*16;
   if(ab(x-780)<37||ab(x-965)<38)continue;
   F q=site(x,3452,0,.061f);
   if(!(k%2)){bench(q.item());pot(q.sub(2,0,0).item(),.85f,teal,j+k);}
   else {lantern(q.item());refuse(q.sub(-1,0,0).item(),false,teal);}
   F h=site(x,3443,0,.061f);
   if(!(k%3))Props::stall(h.item(),k+j);
   else tree(h.item(),j*25+k,1.05f);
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
