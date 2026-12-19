// Inside Junctions. Both roads approach from the east on level grass.
// Preserve the original asphalt, centre dashes and every route point.
namespace Ends {
static int cap(int row,float x,float z,bool airport){
 const Box& b=boxes[row];
 if(b.group||b.flags!=2||b.rgb!=0x454e57||ab(b.s.z-16.f)>.001f||
    ab(b.p.z-z)>.001f||ab(b.p.x-.5f*b.s.x-x)>.03f)return 0;
 float rim=b.p.x-.5f*b.s.x,tar=b.p.y+.5f*b.s.y;
 F f={{rim,0,z},1,0,0,street};
 constexpr U kerb=0xd2cbbb,asphalt=0x454e57;
 U flags=airport?0xb4a48f:0xb9b1a6;
 // Easting measured from the west edge of the last original panel.
 // All footings extend into the terrain. The rounded parts use solid
 // short spans so wheel and foot contacts follow the drawn curve.
 auto slab=[&](float l,float r,float a,float d,float top,U c){
  if(r-l<.001f)return;
  f.b((l+r)*.5f,-.021f,-(a+d)*.5f,r-l,top+.021f,ab(d-a),c,c==asphalt?2:0);
 };
 slab(-2,0,-6,6,tar,asphalt);
 slab(-2.2f,-2,-1.2f,1.2f,tar+.014f,kerb);
 slab(-4,-2.2f,-1.2f,1.2f,tar+.014f,flags);
 for(int j=0;j<9;j++)
  slab(-4.3f-.3f*j,-4-.3f*j,-1.2f,1.2f,(tar+.014f)*(9-j)/10,flags);
 for(int side=-1;side<=1;side+=2){
  slab(-2.2f,-2,1.2f*side,6.f*side,.294f,kerb);
  slab(-4,-2.2f,1.2f*side,6.f*side,.269f,flags);
  for(int k=0;k<80;k++){
   float t=(k+.5f)*.05f,a=side*(6.f+.05f*k),d=side*(6.05f+.05f*k);
   float u=__builtin_sqrtf(mx(0,4-t*t)),v=__builtin_sqrtf(mx(0,4.84f-t*t));
   float w=__builtin_sqrtf(mx(0,16-t*t));
   slab(-u,0,a,d,tar,asphalt);
   slab(-v,-u,a,d,.294f,kerb);
   slab(-w,-v,a,d,.269f,flags);
  }
  // At Gatwick the south arm turns onto the existing 1.99 m footway
  // alongside the access drive. Keep the tree line and driveway clear.
  bool join=airport&&side>0;
  float run=join?-395.865f-rim:airport?11.f:15.f;
  slab(0,run,side*8.f,side*8.2f,.294f,kerb);
  slab(0,run,side*8.2f,side*10.f,.269f,flags);
  if(join){
   float west=-397.63f-rim;
   slab(west,run,10,11.749f,.269f,flags);
   slab(run,run+.265f,8,11.749f,.295f,kerb);
  }else{
   // Fade the free returns down to the grass in walking-sized steps.
   for(int k=0;k<10;k++){
    float start=run+k*.3f;
    slab(start,start+.3f,side*8.f,side*8.2f,mx(tar,.294f-.022f*(k+1)),kerb);
    slab(start,start+.3f,side*8.2f,side*10.f,.269f*(10-k)/11,flags);
   }
  }
  // Posts sit behind the footway on land. The centre opening leads to
  // the dropped section, with independent exits on both flanks.
  for(int i=0;i<3;i++){
   F post=f.sub(-4.28f,0,side*(1.48f+i*2.16f));
   if(airport){
    post.b(0,-.04f,0,.211f,.168f,.211f,iron,metal);
    post.b(0,.128f,0,.153f,.608f,.153f,iron,metal);
    post.b(0,.736f,0,.158f,.105f,.158f,0xe9b54a,lit);
    post.b(0,.841f,0,.155f,.126f,.155f,iron,metal);
   }else{
    post.b(0,-.04f,0,.195f,.783f,.195f,0x806044,wood);
    post.b(0,.743f,0,.164f,.047f,.164f,0x9b7851,wood);
    post.b(.1035f,.587f,0,.012f,.058f,.113f,0xe8e0c8,lit);
   }
  }
 }
 return 1;
}
static void build(int n){
 if(n<=5697673||length+1000>=londonCapacity)return;
 int first=length;
 int beach=cap(66710,-468,4516,false);
 int airport=boxes[5697672].rgb==0xb4a48f&&boxes[5697673].rgb==0xd2cbbb?
             cap(67500,-410,3642,true):0;
 logline("LONDON ENDS beach=%d airport=%d rows=%d",beach,airport,length-first);
}
} // namespace Ends
