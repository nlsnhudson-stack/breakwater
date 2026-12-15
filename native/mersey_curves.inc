// Local engineering coordinates. p.z increases towards the Channel.
// A frontage follows the bank or the historic route independently of its neighbours.
struct Bend {float x,z;};
static float soft(float t){t=clamp(t,0,1);return t*t*(3-2*t);}
static float riverX(float z){
 // Keep the harbour turning basin and the masonry span at grade on their original sites.
 float upstream=soft((-z-1190)/1700);
 return (1-soft((z-2240)/636))*soft((ab(z)-65)/427)*
   ((52+upstream*244)*sinf((z+215)*.00336f)+(19+upstream*91)*sinf(z*.00614f-.42f)+
    (z>0?111:0)*soft((z-1260)/610)*sinf(z*.00408f));
}
static V townPoint(V p){
 float u=ab(p.x),z=p.z,x=p.x;
 float rim=soft((1450-u)/290)*soft((1750-ab(z))/310);
 float inner=soft((u-445)/330), bend=soft((ab(z)-72)/374);
 float moor=soft((ab(z)-495)/306);
 float side=x<0?-1:1;
 float sweep=(43*sinf(z*.0051f+x*.0031f)+29*sinf(z*.0087f-x*.0027f))*(.47f+.53f*inner);
 // The railway at -780, lifts to the tube and the east waterfront are fixed points.
 float hold=x<0?soft((ab(u-780)-44)/112):1;
 p.x+=rim*bend*hold*(sweep*soft((u-197)/203)+riverX(z)*(1-soft((u-187)/182)));
 float cross=(47*sinf(x*.0057f+z*.0033f)+27*sinf(x*.0098f-z*.0036f)+side*12);
 p.z+=rim*cross*soft((u-169)/250)*mx(soft((u-650)/173),moor)*soft((ab(z+480)+ab(x-540)-110)/129);
 float straight=soft((ab(z-720)+mx(0,ab(x+1020)-130)-19)/196);
 p.z=z+(p.z-z)*straight;p.x=x+(p.x-x)*straight;
 return p;
}
static float chord(V v){return __builtin_sqrtf(v.x*v.x+v.z*v.z);}
static V knot(const Bend* pts,int count,int i,float t){
 auto at=[&](int j){auto p=pts[j<0?0:j<count?j:count-1];return V{p.x,0,p.z};};
 V a=at(i-1),b=at(i),c=at(i+1),d=at(i+2);
 return b+(c-a)*(.5f*t)+(a*2-b*5+c*4-d)*(.5f*t*t)+(b*3-a-c*3+d)*(.5f*t*t*t);
}
// Sweep real, cuttable parallelograms. The same signed shear is consumed by
// the renderer and the spatial index. Short chords keep the collision skin close.
static void ribbon(V a,V b,float w,float height,float offset,U rgb,U mat=2,float lift=0){
 V delta=b-a,m=(a+b)*.5f;
 bool north=ab(delta.z)>ab(delta.x);
 float run=north?delta.z:delta.x;if(ab(run)<.0001f)return;
 float s=(north?delta.x:delta.z)/run,scale=__builtin_sqrtf(1+s*s);
 U shear=U(int(4096*(north?4+s:s)))<<16;
 // Overlap the change of major axis at a diagonal corner. An unextended
 // x chord and z chord leave a triangular hole on the outside of a bend.
 float joint=soft((ab(s)-.62f)/.25f)*(w+ab(offset)*2)*.8f;
 float length=ab(run)+.032f+joint;w*=scale;
 block(m.x+(north?offset*scale:0),m.y+lift-height,m.z+(north?0:offset*scale),north?w:length,height,north?length:w,rgb,shear|mat);
}
static void surf(V a,V b,float w,int style,int j){
 bool highway=style==5,road=style==4||highway,street=style==2;
 U colour=style==1?0xa18b6a:style==3?0xb4ac98:highway?0x444950:street?0x545860:0x626468;
 ribbon(a,b,w,.205f,0,colour,style==3?0:style==1?1:2);
 if(road||street){
  V q=(b-a)*.22f;
  for(int i=highway?-1:0;i<=(highway?1:0);i++)
   ribbon(a+q,b-q,w>8?.13f:.1f,.008f,i*5,0xeceadd,2,.009f);
 }
 for(int side=-1;side<=1;side+=2){
  if(style==1)ribbon(a,b,.38f,.015f,side*.87f,0xb09c7d,1,.012f);
  if(road||street)ribbon(a,b,.105f,.009f,side*(w*.5f-.33f),street?0xe7c252:0xeae7d9,2,.011f);
  if(street)ribbon(a,b,3.35f,.146f,side*(w*.5f+1.66f),j%4?0xafa9a1:0xb5afa8,0,.078f);
 }
}
static void lane(const Bend* points,int n,float width,int style=0){
 int k=0;
 for(int i=0;i+1<n;i++){
  V a=knot(points,n,i,0);
  int pieces=1+fl(chord(knot(points,n,i,1)-a)/6);
  for(int j=1;j<=pieces;j++){
   V b=knot(points,n,i,float(j)/pieces);
   surf(a,b,width,style,k++);a=b;
  }
 }
}
