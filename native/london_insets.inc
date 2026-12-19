// Two small returns where an older angled street meets a new footway.
// Work after the road finish so the existing crossing beds stay intact.
namespace Insets {
static void slab(float x0,float x1,float z0,float z1,float top,U rgb){
 if(x1-x0<.001f||z1-z0<.001f)return;
 F f={{(x0+x1)*.5f,0,(z0+z1)*.5f},1,0,0,street};
 f.b(0,-.021f,0,x1-x0,top+.021f,z1-z0,rgb,rgb==0x454e57?2:0);
}
static void plough(){
 const Box& west=boxes[5612698];const Box& east=boxes[5612743];
 if(west.rgb!=0xb4a48f||east.rgb!=west.rgb||ab(west.p.x+2050.013f)>.01f||
    ab(east.p.z-2314.153f)>.01f||boxes[2498918].rgb!=0x454e57||
    ab(landing[37][0].x+2052.34f)>.01f)return;
 // The two end slabs use the original detail poses (-.816444 and
 // -.154049 radians). Their bounding boxes do not describe their ends.
 // Cut at the end planes through the two road-facing corners instead.
 constexpr int cuts=128;
 constexpr float lo=-2051.18f,hi=-2044.90f;
 for(int i=0;i<cuts;i++){
  float a=lo+(hi-lo)*i/cuts,b=lo+(hi-lo)*(i+1)/cuts,x=.5f*(a+b);
  // Seal the small grass triangle between the road fan and the original
  // diagonal kerb. End the asphalt underneath the kerb by a few cm.
  if(a< -2048.60f){
   float end=2309.169f+1.0641f*(x+2050.091f)+.087f;
   slab(a,b,2306.95f,end,.214f,0x454e57);
  }
  if(b< -2049.88f)continue;
  float dx=x+2044.f;
  float kerb=2307.f+__builtin_sqrtf(mx(0.f,6.16f*6.16f-dx*dx));
  float back=2307.f+__builtin_sqrtf(8.04f*8.04f-dx*dx);
  // Follow the actual outermost asphalt slice even at a stepped joint.
  float asphalt=2307.015f;
  for(int row=2498918;row<=2498930;row++){
   const Box& road=boxes[row];
   if(b>=road.p.x-road.s.x*.5f)asphalt=mx(asphalt,road.p.z+road.s.z*.5f);
  }
  kerb=mx(kerb,asphalt);
  float start=2311.137f-.9398f*(b+2048.4005f)-.01f;
  float stop=2312.969f-6.44f*(a+2044.9283f)+.01f;
  // A cut can straddle two 48 cm fan slices. Reach the lower edge too.
  if(a>=-2048.60f)slab(a,b,asphalt-.53f,kerb+.006f,.214f,0x454e57);
  slab(a,b,mx(start,kerb),mn(stop,kerb+.28f),.322f,0xd2cbbb);
  slab(a,b,mx(start,kerb+.28f),mn(stop,back),.296f,west.rgb);
 }
}
static void kingsmere(){
 const Box& platform=boxes[5631144];
 if(platform.rgb!=0xbdb7a9||ab(platform.p.x-2600.537f)>.01f||
    ab(landing[33][1].z-1702.66f)>.01f||mouths[33].lip()>=-2.34f)return;
 // The shelter pad ends at x=2601.11. Keep the full 5.25 m throat
 // free. Fit the link below the tops of the return and boarding pad
 // and bring the back edge in 33 cm to the narrower estate path.
 constexpr int pieces=24;
 for(int i=0;i<pieces;i++){
  float a=2601.10f+.055f*i,b=2601.10f+.055f*(i+1);
  float back=1704.25f-.33f*(i+.5f)/pieces;
  slab(a,b,1702.125f,1702.28f,.312f,0xd2cbbb);
  slab(a,b,1702.28f,back,.294f,platform.rgb);
 }
}
static void build(int n){
 if(n<=5631144||sourceCount<=5631144||length+560>=londonCapacity)return;
 int start=length;plough();int mid=length;kingsmere();
 logline("LONDON INSETS plough=%d kingsmere=%d",mid-start,length-mid);
}
} // namespace Insets
