// The uplands are crossed by the old coach roads. Keep the valley floor,
// airfield, both market greens and the branch railway on firm level ground.
static float ridge(float x,float z){
 if(z>-2060||ab(x)<527||ab(x)>3920)return 0;
 float slope=soft((-z-2060)/780)*soft((ab(x)-527)/790)*soft((3920-ab(x))/740);
 float d=mx(ab(x-1660)-430,ab(z+3440)-376);
 float w=mx(ab(x+3120)-405,ab(z+4050)-342);
 slope*=soft(d/515)*soft(w/476);
 if(x>0&&z> -3120){
  float gap=ab(x-roadPoint({2100,0,z}).x);
  slope*=mx(soft((gap-32)/290),soft((-z-2770)/350));
 }
 if(x<0)slope*=soft((-z-3210)/700);
 if(x>3170)slope*=soft((mx(ab(x-3520)-52,ab(z+3145)-260))/226);
 return .78f*slope*(51+21*sinf(.00327f*x+.0013f*z)+18*sinf(.0052f*z-.0026f*x)+7*sinf(.0091f*x+.0064f*z));
}
static float shore(float x){
 if(x>=-1090&&x<=1420)return sea;
 float u=x<0?-1090-x:x-1420;
 return sea+soft(u/900)*(109*sinf(.0043f*u)+71*sinf(.0093f*u)-136+(x<0?55:-36));
}
static U pasture(float x,float z){
 // Warped field boundaries, with a different crop on each side of a hedge.
 float a=x+39*sinf(z*.0103f)+18*sinf((x+z)*.016f),b=z+58*sinf(.006f*x)-.19f*x;
 int u=fl(a/267),v=fl((b+hash(u)%166)/193);
 constexpr U crops[]={0xa4a058,0x86974c,0x748545,0x819548,0xa39154,0x718747,0x9ea556,0x879a55,0x958358};
 return crops[hash(u*1331+v*13)%9];
}
static void banks(){
 // A narrow contour band follows both sides of the channel. Wider
 // headwater bends cut through open land, well clear of the Tube box.
 for(int j=-80;j<58;j++){
  int reach=j< -33?540:240;
  for(int k=0;k<24;k++){
   float z=60*j+2.5f*k+1.25f,r=riverX(z);
   for(int side=-1;side<=1;side+=2){
    float at=r+side*60, span=reach-side*at;
    if(span<1)fail("River bank");
    float x=(at+reach*side)*.5f;
    U grass=z< -1860?pasture(x,z):ab(z)<816?0xa59f92:0x808953;
    block(x,-6,z,span,5.95f,2.506f,grass);
    bool quay=z>-1360&&z<1480;
    block(at+side*1.1f,-4.2f,z,2.31f,quay?4.25f:4.15f,2.507f,quay?0x928775:0x827556,quay?brick:1);
    if(!quay&&hash(556*j+37*k+side)%11==1&&ab(z-960*fl(z/960+.5f))>15&&z<3320){
     // The two viaducts carry carriages above the towpaths. Move the
     // entire planting along the bank to leave their swept envelopes clear.
     float bankZ=ab(ab(z)-1680)<9?z+(z<0?-19:19):z;
     F h=site(riverX(bankZ)+63*side,bankZ).item();
     h.b(0,-.08f,0,3,.73f,2.1f,0x61773d,leaf);
     if(k%2)tree(h.sub(1.8f*side,0,0).item(),k+j,1.67f);
    }
   }
  }
 }
}
static void upland(float x,float z){
 for(int a=-3;a<=3;a++)for(int b=-3;b<=3;b++){
  float u=x+a*(60.f/7),v=z+b*(60.f/7);
  float h=ridge(u,v);
  // The running surface fills in the final metre on the graded lanes.
  if(h<.13f)continue;
  h=mx(.04f,h-1.65f);
  U s=hash(211*int(u)+317*int(v));
  block(u,-.053f,v,60.f/7,h,60.f/7,tint(pasture(u,v),int(s%5)-2));
 }
}
