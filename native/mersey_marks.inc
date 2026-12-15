// Kingshaven. Included inside HighStreet, with one cuttable owner per site.
// Local y is the walking surface. Architectural parts, fittings and notices
// are the same Box rows used by picking, collision, persistence and fracture.
namespace Marks {
constexpr U buff=0xc6a77b, sandstone=0xae7457, ashlar=0x948577, tile=0x993c2b,
 verdigris=0x39766c, gold=0xf3bb54, blue=0x16668a, amber=0xee8a23, wine=0x772a3c;
constexpr float tau=6.28318530718f;
static F level(F f,int i){f.group=(f.group/100)*100+i;return f;}
static void panel(F f,const char* words,float w,float h,U bg,U fg=cream){
 f.b(0,0,0,w,h,.108f,bg,metal);
 float size=mn(h*.65f,w*1.25f/float(strlen(words)));
 f.text(words,0,(h-size)*.5f,-.069f,size,fg,.84f);
 for(int j=-1;j<=1;j+=2)f.b(0,h*(.47f+j*.43f),-.062f,w*.973f,h*.034f,.022f,fg,metal);
}
// Inclined and circular members use joined courses. Never rotate just the
// render copy of a structural element or leave a hidden rectangular collider.
static void bar(F f,V a,V b,float thick,U c,U mat=metal){
 V v=b-a;
 int n=int(mx(ab(v.x),mx(ab(v.y),ab(v.z)))/(thick*1.16f))+1;
 V d=v/float(n);
 for(int i=0;i<n;i++){
  V p=a+d*(i+.5f);
  f.b(p.x,p.y-(ab(d.y)+thick)*.5f,p.z,ab(d.x)+thick,ab(d.y)+thick,ab(d.z)+thick,c,mat);
 }
}
static void flag(F f,float h,U c){
 f.b(0,0,0,.151f,h,.151f,iron,metal);
 f.b(0,h,0,.26f,.257f,.26f,gold,metal);
 // St George's cross on the civic flags. Blue harbour pennants retain
 // their own colours. Both stripes follow the same fold on either face.
 bool civic=c==ox||c==red;
 U cloth=civic?chalk:c,stripe=civic?red:cream;
 for(int i=0;i<7;i++){
  float z=sinf(i*.92f)*.11f,y=h-1.95f-i*.037f,x=.27f+i*.47f;
  f.b(x,y,z,.476f,1.58f,.116f,cloth,wood);
  f.b(x,y+.651f,z,.477f,.276f,.146f,stripe,wood);
  if(i==(civic?3:2))f.b(x,y,z,.294f,1.58f,.166f,stripe,wood);
 }
}
static void rail(F f,float w,U c,int n){
 for(int i=0;i<=n;i++)f.b((float(i)/n-.5f)*w,0,0,.084f,1.103f,.086f,c,metal);
 for(int j=0;j<3;j++)f.b(0,.194f+.433f*j,0,w+.092f,.07f,.084f,j==2?brass:c,metal);
}
static void flight(F f,float w,float rise,float run,U c,int steps,U mat=0){
 float dy=rise/steps,dz=run/steps;
 for(int i=0;i<steps;i++){
  f.b(0,mx(0,(i-1)*dy),(i+.5f)*dz,w,i?dy*2:dy,dz,c,mat);
  f.b(0,(i+1)*dy-.04f,i*dz+.016f,w+.012f,.042f,.069f,tint(c,23),mat);
 }
}
// Rectangular floor with an actual opening for a straight flight along +z.
// The two landings are always full width. Stair and deck align at +run/2.
static void deck(F f,float w,float d,U c,float x=0,float hole=0,float run=0){
 if(!hole){f.b(0,-.2f,0,w,.2f,d,c);return;}
 for(int j=-1;j<=1;j+=2){
  float side=(w-hole)*.5f-j*x;
  f.b(j*(w-side)*.5f,-.2f,0,side,.2f,d,c);
  f.b(x,-.2f,j*(d+run)*.25f,hole,.2f,(d-run)*.5f,c);
 }
}
static void colonnette(F f,float h,float w,U c,U material=0){
 f.b(0,0,0,w,h,w,c,material|post);
 for(int j=0;j<2;j++){
  f.b(0,j?h-.31f:0,0,w*1.57f,.31f,w*1.57f,stone,material);
  f.b(0,j?h-.55f:.31f,0,w*1.29f,.24f,w*1.29f,buff,material);
 }
}
// Semi-circular head between two piers. The stonework and the opening
// share the same sampled intrados. Optional infill closes the spandrels.
static void arch(F f,float w,float h,float d,U c,float fill=0,U body=brick){
 const int n=22;
 for(int i=0;i<n;i++){
  float t=(2*i+1.f)/n-1,x=t*w*.5f;
  float y=h*__builtin_sqrtf(1-t*t),band=(i==10||i==11?.28f:.18f)*h;
  if(fill>y)f.b(x,y,0,w/n,fill-y,d,c,body);
  float step=mn(h*.79f,band+ab(t*t*t)*.32f*h);
  f.b(x,y,0,w/n,step,d+.138f,(i==10||i==11)?chalk:stone);
 }
}
static void curtain(F f,float w,float h,int n,float entry=0,U trim=iron){
 float gap=(w-entry)*.5f,step=gap/n;
 for(int j=-1;j<=1;j+=2){
  float x=j*(w+entry)*.25f;
  f.b(x,0,0,gap,.462f,.302f,slate);
  f.b(x,.462f,0,gap,h-.462f,.082f,glass,pane);
  f.b(x,h*.39f,0,gap,.122f,.183f,trim,metal);
  for(int i=0;i<=n;i++){
   if(j<0&&!entry&&!i)continue;
   f.b(j*(entry*.5f+step*i),0,0,.167f,h,.253f,trim,metal|post);
  }
 }
 if(entry){
  f.b(0,2.79f,0,entry,h-2.79f,.091f,glass,pane);
  f.b(0,2.72f,0,entry,.156f,.244f,trim,metal);
 }
 f.b(0,h-.27f,0,w+.2f,.27f,.374f,trim,metal);
}
// Open-span roof sections. Each step has two eaves and optional glue-laminated
// end trusses. Leave the space underneath free, including the ridge.
static void vault(F f,float w,float h,float d,U c,bool closeFront=true,bool closeBack=true,U mat=metal){
 const int n=32;
 for(int i=0;i<n;i++){
  float x=(i+.5f)/n*2-1;
  float rise=h*__builtin_sqrtf(1-x*x);
  float last=h*__builtin_sqrtf(mx(0,1-(ab(x)+2.f/n)*(ab(x)+2.f/n)));
  f.b(x*w*.5f,last,0,w/n,rise-last+.203f,d,ab(x)<.189f?glass:c,ab(x)<.189f?pane:mat);
  if(last>.001f){
   if(closeFront)f.b(x*w*.5f,0,-d*.5f+.094f,w/n,last,.18f,i%3?glass:iron,i%3?pane:metal);
   if(closeBack)f.b(x*w*.5f,0,d*.5f-.094f,w/n,last,.18f,i%3?glass:iron,i%3?pane:metal);
  }
 }
}
static void seats(F f,int n,U c){
 FurnitureTag tag(f.group);
 f.b(0,.28f,0,n*.625f,.084f,.137f,iron,metal);
 for(int j=-1;j<=1;j+=2)f.b(j*.24f*n,0,0,.153f,.28f,.512f,steel,metal);
 for(int k=0;k<n;k++){
  float x=(k-(n-1)*.5f)*.625f;
  f.b(x,.364f,0,.567f,.108f,.538f,c,wood);
  f.b(x,.458f,.218f,.567f,.514f,.119f,c,wood);
  f.b(x-.294f,.34f,0,.052f,.256f,.061f,steel,metal);
  f.b(x-.294f,.59f,0,.07f,.056f,.426f,iron,metal);
 }
}
static void lampPost(F f,float h,U c){
 f.b(0,0,0,.276f,.479f,.274f,iron,metal);
 f.b(0,.479f,0,.125f,h-.479f,.127f,c,metal|post);
 f.b(0,h,0,.538f,.103f,.532f,c,metal);
 f.b(0,h+.103f,0,.44f,.661f,.44f,ember,lamp);
 slope(f,0,h+.764f,0,.683f,.377f,.68f,.11f,.11f,c,metal);
 for(int j=-1;j<=1;j+=2)for(int k=-1;k<=1;k+=2)
  f.b(.221f*j,h+.1f,.221f*k,.045f,.669f,.045f,c,metal);
}
static void face(F f,float radius){
 for(int i=-11;i<=11;i++){
  float dy=i/11.5f,w=2*radius*__builtin_sqrtf(1-dy*dy);
  f.b(0,radius*(dy-.0435f),0,w+.154f*radius,radius/11.5f,.172f,brass,metal);
  f.b(0,radius*(dy-.0435f),-.092f,w,radius/11.5f,.049f,cream,lit);
 }
 for(int i=0;i<12;i++){
  float u=i*tau/12;
  f.b(.819f*radius*sinf(u),radius*(.819f*cosf(u)-.082f),-.132f,.07f*radius,.164f*radius,.036f,ink,metal);
 }
 for(int j=-1;j<=1;j+=2){
  float x=j*radius*(j>0?.55f:.405f);
  bar(f,{0,0,-.184f},{x,.612f*ab(x),-.184f},radius*.075f,ink);
 }
 f.b(0,-.086f*radius,-.214f,.172f*radius,.172f*radius,.114f,brass,metal);
}
#include "mersey_marks_stone.inc"
#include "mersey_marks_quay.inc"
#include "mersey_marks_civic.inc"
}
static void merseyMark(F f,int type){
 // Flush junctions at the bridge, pier and docks. Allow one small threshold
 // at the other sites, above the surrounding paving.
 if(type!=1&&type!=4&&type!=5)f=f.sub(0,.088f,0);
 switch(type){
  case 0:Marks::castle(f);break;
  case 1:Marks::jubilee(f);break;
  case 2:Marks::cathedral(f);break;
  case 3:Marks::airport(f);break;
  case 4:Marks::docks(f);break;
  case 5:Marks::pier(f);break;
  case 6:Marks::lighthouse(f);break;
  case 7:Marks::station(f);break;
  case 8:Marks::exchange(f);break;
  case 9:Marks::ground(f);break;
  case 10:Marks::observatory(f);break;
  case 11:Marks::market(f);break;
  case 12:Marks::empire(f);break;
  case 13:Marks::museum(f);break;
  case 14:Marks::wheel(f);break;
 }
}
