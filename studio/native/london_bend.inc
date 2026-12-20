// Inside Junctions. The authored rings use overlapping parallelograms.
// Use the design circle for the kerb face, not the projecting corners of
// those panels. Leave the roundabout, lane paint and approach IDs intact.
namespace Bend {
struct Ring {int first,count;float x,z,r,outer;};
constexpr Ring rings[]={
 {738435,56,-2094,1978,31.75f,34.30f},
 {738689,56, 2094,1978,31.75f,34.30f},
 {743828,105,700,1978,54.76f,56.65f},
 {745833,47,460,3690,27.73f,30.89f}
};
struct Arc {int axis;float from,to;};
// Signed tangent distances in metres. On the east side they increase
// southward. Rotate by a quarter turn for each subsequent side. Ends
// are cut parallel to their connecting street rather than radially.
static float circle(float r,float t){return __builtin_sqrtf(mx(0,r*r-t*t));}
static void strip(const Ring& r,int axis,float a,float b,float x,float y,float depth,
                  float height,U colour){
 int dx=axis==0?1:axis==2?-1:0,dz=axis==1?1:axis==3?-1:0;
 float slope=(y-x)/(b-a),t=.5f*(a+b),d=.5f*(x+y);
 U shear=U(int((dx?4.f+slope:-slope)*4096.f))<<16;
 F f={{r.x,0,r.z},1,0,0,street};
 f.b(d*dx-t*dz,-.016f,-d*dz-t*dx,dx?depth:b-a,height+.016f,dx?b-a:depth,colour,shear);
}
static void sweep(const Ring& r,Arc zone){
 // Each short chord has its own true shear, including the outside edge.
 // The walking surface tucks under the kerb so adjacent widths can vary
 // without showing grass. Alternate axes meet on the quadrant diagonals.
 int n=int((zone.to-zone.from)/.39f)+1;
 float step=(zone.to-zone.from)/n;
 float lift=zone.axis&1?.0015f:0.f;
 for(int j=0;j<n;j++){
  float a=zone.from+j*step,b=j+1==n?zone.to:zone.from+(j+1)*step;
  float x=circle(r.r,a),y=circle(r.r,b);
  float u=circle(r.outer,a),v=circle(r.outer,b);
  float width=.17f*r.r/mn(x,y);
  float bed=mx(u-x,v-y)-.054f;
  strip(r,zone.axis,a,b,x+width*.5f,y+width*.5f,width,.316f+lift,0xd2cbbb);
  strip(r,zone.axis,a,b,u-bed*.5f,v-bed*.5f,bed,.304f+lift,0xbdb7a9);
 }
}
static void build(int n){
 if(length+6000>=londonCapacity||n<=rings[3].first+rings[3].count)return;
 int start=length;
 for(int j=0;j<4;j++){
  const Ring& r=rings[j];
  const Box& first=boxes[r.first];
  if(first.rgb!=0x454e57||(first.flags&255)!=2||ab(first.p.x-r.x-r.r+5.84f)>.13f||
     ab(first.p.z-r.z-1.46f)>.12f)continue;
  if(j==0){
   constexpr Arc west[]={{0,14.5f,24.4f},{1,-24.4f,-9.88f},{1,6.88f,24.4f},
    {2,-24.4f,24.4f},{3,-24.4f,-8.5f},{3,8.5f,24.4f},{0,-24.4f,-14.5f}};
   for(auto a:west)sweep(r,a);
  }else if(j==1){
   // Between the back edges at Barnett Way (+4.42) and Barnett End
   // (-4.40). Neither the lamp islands nor the running lanes move.
   constexpr Arc barnett[]={{0,-16.08f,21.10f},{1,2.08f,24.4f},
    {2,-24.4f,-14.5f},{2,14.5f,24.4f},{3,-24.4f,-8.5f},
    {3,8.5f,19.65f},{0,-28.12f,-24.92f}};
   for(auto a:barnett)sweep(r,a);
  }else if(j==2){
   constexpr Arc main[]={{0,-33.4f,33.4f},{1,-35.5f,-14.5f},{1,14.5f,35.5f},
    {2,-33.4f,33.4f},{3,-35.5f,-14.5f},{3,14.5f,35.5f}};
   for(auto a:main)sweep(r,a);
  }else{
   constexpr Arc south[]={{0,14.5f,22.f},{1,-22.f,-14.4f},{1,3.3f,22.f},
    {2,-22.f,1.72f},{3,-20.8f,22.f},{0,-22.f,-14.5f}};
   for(auto a:south)sweep(r,a);
  }
 }
 logline("LONDON ROUNDABOUT kerb and footway rows=%d",length-start);
}
}
