// Outlying smallholdings are reached from the lane at the edge of the fells.
// Each has an entrance through its hedge, a separate stockyard and cropland.
static void outfarms(){
 int total=0;
 const Bend farms[]={{-4506,-3892},{4447,-4332},{4681,-3308},{-4489,-2849},{-4771,-2290},{4494,-2442}};
 for(auto farm:farms){
  int i=total++;
  float x=farm.x,z=farm.z,s=x<0?-1.f:1.f,drop=i==0||i==1?-3840:i==2?-3250:i==3?-2746:-2310;
  float join=i==0||i==1?4020:i==2?4073:i==3?3961:4074;
  Parish::branch({{join*s,drop},{s*4180,drop+34},{x-s*166,z-38},{x-s*75,z+11},{x,z}},0,4.65f,1);
  Villages::Parish p={x,z};
  p.homes({{0,-7,0,7},{24,-7,0,35},{-18,-9,0,35},{14,12,2,0}});
  p.road({{-36,0},{0,0},{40,-1}},6,1);
  p.trees({{-26,-33},{-9,-28},{3,-37},{28,-34},{39,-21},{49,-41}},2);
  for(int j=-1;j<=1;j+=2){
   Farmland::cultivate({x+s*76,z+j*149,159,88,24.f*j,(i+j+4)%4},101+i*2+j);
   Farmland::cultivate({x+s*348,z+j*106,75,84,-12.f*j,(i+j+6)%4},201+i*2+j);
  }
  if(i%2==0){
   p.road({{34*s,0},{67*s,8},{143*s,0},{187*s,-32}},5.3f,0);
   p.homes({{77*s,-5,0,0},{91*s,-6,0,0},{119*s,-9,0,36},{136*s,12,2,18},{104*s,16,2,4},{65*s,18,2,13}});
  }
  for(int k=0;k<11;k++){
   F bale=p.at(-27+(k%4)*3.4f,18+3.1f*(k/4)).item();
   bale.b(0,0,0,2.39f,1.17f,1.53f,tint(0xc49e59,int(hash(i*121+k)%26)-12),wood);
   for(int q=-1;q<=1;q+=2)bale.b(q*.75f,0,0,.066f,1.182f,1.55f,0x866043,wood);
  }
 }
}
static void fellWoods(){
 int count=0;
 for(int j=0;j<132;j++){
  U g=hash(764335+j*137);
  float x=(j%2?-1:1)*(460.f+g%3314),z=-2160-int(hash(g)%2363);
  for(int k=0;k<154;k++){
   U h=hash(g+31*k);
   float r=9.04f*__builtin_sqrtf(float(k)),u=x+r*sinf(2.4f*k)+.61f*(h%9),v=z+.73f*r*cosf(2.4f*k);
   int a=fl((u+5280)*7/60),b=fl((v+4800)*7/60);
   u=(a+.5f)*60.f/7-5280;v=(b+.5f)*60.f/7-4800;
   if(ab(u-riverX(v))<85||ab(u)>3870||v< -4660||v> -2150||Parish::area(u,v,6.1f,6.1f))continue;
   if((u< -1340&&v> -3260)||(ab(u-3520)<409&&ab(v+3280)<411)||
      (ab(u-1670)<389&&ab(v+3410)<361)||(ab(u+3115)<364&&ab(v+4040)<315))continue;
   Parish::reserve(u,v,2,2);
   float ground=ridge(u,v);
   F f=site(u,v,0,ground>.14f?mx(.04f,ground-1.65f)-.07f:-.06f).item();
   float m=1.2f+.011f*(h%127);count++;
   f.b(0,-.12f,0,.34f*m,5.8f*m,.35f*m,walnut,wood);
   for(int l=0;l<5;l++){
    float w=(2.4f-l*.366f)*m;
    f.b(0,(2.1f+l*.935f)*m,0,w,m*1.263f,w,tint(l>2?0x3c673e:0x345d3d,int(hash(h+17*l)%24)-12),leaf);
   }
  }
 }
 if(out)logline("HAVEN upland trees=%d",count);
}
// Plant a garden on a vacant back court, lay out deliveries beside a shop,
// park cycles in a passage or form the enclosed yard of a bonded warehouse.
// Customs has a separate rail transfer yard and box storage behind the sheds.
static void marshalling(){
 constexpr U colours[]={ox,navy,teal,0xad6b42,0x868f90,0x455b77,0xc28335,0x754846};
 int count=0;
 for(int j=0;j<8;j++)for(int i=0;i<41;i++){
  float x=-1110+22.33f*i,z=3135+27.37f*j;
  if(Parish::area(x,z,10.3f,9.9f))continue;
  F bay=site(x,z);
  bay.b(0,-.089f,0,21.25f,.125f,23,0x76787a,2);
  Parish::reserve(x,z,10.4f,10.1f);
  for(int s=-1;s<=1;s+=2){
   bay.b(s*8,.037f,0,.16f,.014f,21.92f,0xe6b043,2);
   for(int k=-2;k<=2;k++){
    U h=hash(4895*i+s*49+k+j*783);
    F load=bay.sub(s*3.66f,.036f,k*3.45f).item();
    if(h%7==4)continue;
    for(int t=0;t<=int(h%4);t++){
     Marks::container(load.sub(0,2.60f*t,0),colours[(t+hash(h))%8],false);++count;
    }
   }
  }
  if(i%3==1)Grounds::flood(bay.sub(9,.036f,9).item(),12);
 }
 if(out)logline("HAVEN container yard boxes=%d",count);
}
static void courtyard(){
 int gardens=0,yards=0;
 for(int k=0;k<17423;k++){
  U h=hash(5957*k+855);
  int area=k%7;
  float x=(int(h%2100)-1050),z=int(hash(h)%1778)-889;
  if(area==0){x=1664+x*.374f;z=-3420+z*.35f;}
  if(area==1){x=-3110+x*.319f;z=-4050+z*.295f;}
  if(area==2){x=x*.42f+(h%2?690:-690);z=2980+.36f*z;}
  if(Parish::area(x,z,7,7)||ab(x-riverX(z))<165||!Parish::dry(x,z))continue;
  Parish::reserve(x,z,7,7);
  if(ab(x+383)<87&&ab(z-106)<14)continue;
  if(ab(x)<655&&ab(z)<15)continue;
  F f=site(x,z,h%4);
  if((x<0&&z>2100)||(x< -905&&z< -312&&z> -819)){
   f.b(0,-.074f,0,15,.11f,14,0x84837c);
   for(int i=0;i<3;i++)Props::cargo(f.sub(i*3.66f-4,.036f,3).item(),(h+i)%2);
   f.b(0,0,-4,13,.025f,.14f,chalk,2);
   yards++;
  }else if(ab(x)<627&&ab(z)<434&&h%3){
   f.b(0,-.071f,0,13,.115f,12,0xb4aaa1);
   for(int s=-1;s<=1;s+=2){
    if(s==1)bench(f.sub(0,.044f,4).item());else cycles(f.sub(-1,.044f,-4));
    pot(f.sub(4*s,.044f,3).item(),.96f,teal,k);
   }
   if(h%2)tree(f.sub(-4,.044f,0).item(),k,1.65f);
   else Props::stall(f.sub(-2,.044f,0).item(),k);
   yards++;
  }else{
   f.b(0,-.052f,0,14,.073f,14,0x798e49,1);
   for(int s=-1;s<=1;s+=2){
    F edge=f.sub(6*s,.018f,0).item();
    edge.b(0,0,0,.77f,1.34f,12,tint(0x4d682e,int(h%17)),leaf);
    tree(f.sub(s*3,.02f,s*3).item(),k+s,1.14f+.014f*(hash(h+s)%61));
   }
   gardens++;
  }
 }
 if(out)logline("HAVEN enclosed gardens=%d service courts=%d",gardens,yards);
}
