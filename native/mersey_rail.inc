// All sleepers, track, station furniture and platforms are ordinary
// destructible rows. Distances run along local X, with local Z to the left.
#include "mersey_transit_routes.inc"
static void viaductPier(F a,float height,bool portal=false){
 int count=portal?2:1;
 for(int i=0;i<count;i++)
  a.b(0,-height-.18f,portal?(i?6.81f:-6.81f):0,1.26f,height-.54f,portal?1.09f:3.23f,0x908880,brick);
 a.b(0,-.91f,0,2.66f,.62f,portal?14.8f:4.31f,stone);
}
static void rail(F line,int distance,bool underground=false){
 for(int x=0;x<distance;x+=12){
  int w=distance-x<12?distance-x:12;
  F a=line.sub(x+w*.5f,0,0).item();V h=a.o-merseyOrigin;
  a.b(0,-.31f,0,w,.31f,underground?4.f:4.3f,0x625d58);
  for(int i=0;i<w;i++)a.b(i+.5f-w*.5f,0,0,.22f,.106f,2.49f,0x554839,wood);
  for(int i=-1;i<=1;i+=2)a.b(0,.106f,i*.718f,w,.11f,.105f,0x979699,metal);
  if(underground){
   bool atStation=Lines::phase(h.z,480)<96;
   a.b(0,6.284f,atStation?.225f:0,w,.146f,atStation?4.45f:4.9f,0x645e56);
   if(x%24==0){
    a.b(0,5.882f,0,.105f,.404f,.094f,iron,metal);
    a.b(0,5.81f,0,1.45f,.072f,.26f,0xede9ce,lamp);
   }
   for(int i=-1;i<=1;i+=2){
    bool platform=i<0&&atStation;
    if(!platform)a.b(0,-.64f,i*2.6f,w,7.07f,.3f,0x665f5a,brick);
    a.b(0,4.36f,i*2.39f,w,.15f,.12f,0x234357,metal);
   }
  }else{
   bool portal=ab(h.z)==1680&&ab(h.x)<1380;
   bool road=portal?ab(Lines::phase(h.x+180,240)-120)<10:
       !a.dx?ab(Lines::phase(h.z+120,240)-120)<10:ab(ab(h.x)-2100)<16;
   // Place channel spans on the surveyed river, including the bend
   // beneath the south viaduct. Keep the two shipping lanes clear.
   if(x%36==0&&!road&&(!portal||ab(h.x-riverX(h.z))>40))viaductPier(a,7.2f,portal);
   for(int s=-1;s<=1;s+=2)a.b(0,-.38f,s*2.13f,w,.65f,.127f,0x435d59,metal);
  }
 }
}
// Each chord is at most a metre long. Apply the native horizontal skew
// to the long axis of each strip, and compensate the transverse width.
static void chord(F a,V start,V end,float width,float height,U rgb,U mat=0){
 V d=end-start;
 bool x=ab(d.x)>ab(d.z);
 float span=ab(x?d.x:d.z),slope=x?d.z/d.x:4+d.x/d.z;
 float w=width*len(d)/span;
 V p=(start+end)*.5f;
 F g={merseyOrigin+p,1,0,a.group,a.kind};
 g.b(0,0,0,x?span+.011f:w,height,x?w:span+.011f,rgb,mat|(U(int(slope*4096))<<16));
}
static void curvedRail(float x,float z,int quadrant){
 using namespace Lines;
 constexpr int n=114;
 V c={x,7.2f,z};
 F a=site(x,z);
 for(int j=0;j<n;j++){
  float from=(quadrant+j/float(n))*.5f*pi,to=from+.5f*pi/n,mid=(from+to)*.5f;
  if(j%12==0)a=site(x,z).item();
  auto strip=[&](float r,float y,float w,float h,U col,U mat=0){
   V centre=c+V{0,y,0};
   chord(a,bend(centre,from,r),bend(centre,to,r),w,h,col,mat);
  };
  strip(radius,-.31f,4.3f,.31f,0x625d58);
  chord(a,bend(c,mid,radius-1.245f),bend(c,mid,radius+1.245f),.22f,.106f,0x554839,wood);
  for(int s=-1;s<=1;s+=2){
   strip(radius+s*.718f,.106f,.105f,.11f,0x979699,metal);
   strip(radius+s*2.13f,-.38f,.127f,.65f,0x435d59,metal);
  }
  if(j%28==14){
   F p=a;p.o=merseyOrigin+bend(c,mid,radius);
   viaductPier(p,7.2f);
  }
 }
}
static void stationRamp(float x){
 F f=site(x,416,3);
 for(int j=0;j<166;j++){
  float h=Lines::approach(415.5f-j);
  F a=f.sub(j+.5f,h,0).item();
  a.b(0,-.31f,0,1,.31f,4.3f,0x625d58);
  a.b(0,0,0,.22f,.106f,2.49f,0x554839,wood);
  for(int s=-1;s<=1;s+=2){
   a.b(0,.106f,s*.718f,1.003f,.11f,.105f,0x979699,metal);
   if(j>=26)a.b(0,-.38f,s*2.13f,1,.65f,.127f,0x435d59,metal);
  }
  if(j>=26&&h<1.45f)a.b(0,-h-.42f,0,1,h+.12f,3.87f,0x978986,brick);
  if(j%24==16&&h>=1.45f)viaductPier(a,h);
 }
 rail(site(x,250,3,7.2f),1858);
}
// Transfer from the historic concourse to the boarding strip. The train
// fits under the vault with the last pair of doors on the open extension.
static void centralPlatform(int s){
 F f=site(-780+s*4,418,3).item();
 f.b(0,.086f,-s*3.12f,48,.553f,2.24f,stone);
 f.b(0,.639f,-s*2.24f,48,.017f,.18f,0xf3bd27);
 for(int k=0;k<2;k++)f.b(0,.086f,-s*(4.48f+.48f*k),48,(2-k)*.185f,.48f,stone);
 f.b(12.94f,-.1f,-s*4.7f,22.12f,.186f,5.4f,0x918778);
 for(int j=0;j<2;j++){
  F post=f.sub(9+11*j,0,-s*6).item();
  post.b(0,0,0,.18f,3.21f,.18f,teal,metal);
  post.b(0,3.05f,s*1.34f,.16f,.16f,2.78f,teal,metal);
  mount(post.sub(0,0,s*2),3.05f,chalk);
 }
}
static void highStop(int route,int stop,int turn){
 using namespace Lines;
 V p=point(route,float(stop));
 F f=site(p.x,p.z,turn,7.89f);
 float k=-side(route);
 f.b(0,-.98f,k*4.6f,56,.98f,5.2f,stone);
 f.b(0,0,k*2.31f,56,.018f,.21f,0xffc421);
 f.b(0,1,k*7.12f,56,.09f,.1f,iron,metal);
 for(int j=-27;j<=27;j+=2)f.b(j,0,k*7.12f,.08f,1.02f,.08f,iron,metal);
 for(int j=-2;j<=2;j++){
  F a=f.sub(j*10,0,k*6.63f).item();
  a.b(0,-8.12f,0,.98f,7.14f,.964f,stone);
  a.b(0,0,0,.19f,3.74f,.19f,teal,metal);
  a.b(0,3.57f,-k*1.81f,.15f,.17f,4.1f,teal,metal);
  a.b(0,3.74f,-k*1.88f,10,.13f,4.86f,0x647a7b,metal);
  mount(a.sub(0,0,-k*2.63f),3.57f,chalk);
  if(j%2){bench(a.sub(0,0,-k*.83f,k>0?0:2));continue;}
  F sign=a.sub(0,1.46f,-k*.15f,k>0?0:2);
  sign.b(0,0,0,5.35f,.86f,.12f,navy,metal);
  sign.text(station(route,stop),0,.241f,-.075f,.405f,chalk);
 }
 // A side stair leaves running clearance between the rails and its foot.
 for(int j=0;j<42;j++){
  float h=(42-j)*7.94f/42;
  F a=f.sub(28.25f+j*.5f,-7.94f,k*5.23f).item();
  a.b(0,0,0,.50f,h,3.06f,stone);
  for(int edge=-1;edge<=1;edge+=2){
   a.b(0,h,edge*1.49f,.081f,1,.08f,iron,metal);
   a.b(0,h+.92f,edge*1.49f,.51f,.19f,.082f,teal,metal);
  }
 }
}
static void metroStop(int i){
 float z=i*480.f;
 F p=site(-302,z,1,-6.57f);
 const char* name=Lines::station(8,i+4);
 // Cut out only the 4.1 m stair, lining the rest of the terrain opening
 // all the way up to the pavement. Close the station at both ends.
 p.b(16,5.424f,-5,32,.146f,10,0x776e63);
 p.b(74,5.424f,-5,44,.146f,10,0x776e63);
 p.b(42,5.424f,-2.475f,20,1.2f,4.95f,0xb1a799);
 p.b(42,5.424f,-9.525f,20,1.2f,.95f,0xb1a799);
 p.b(48,-.78f,-5,96,.78f,10,0xb1a897);
 for(int e=0;e<2;e++)p.b(e?95.875f:.125f,0,-5,.25f,5.424f,10,0x776e63,brick);
 p.b(48,.002f,-.35f,96,.027f,.19f,0xf7bc21);
 p.b(48,0,-9.88f,96,5.57f,.244f,0xd8ceb6,brick);
 p.b(48,2.59f,-9.69f,96,.35f,.14f,0x174762);
 for(int j=0;j<4;j++){
  float x=9+23*j;
  F f=p.sub(x,0,-2.43f).item();
  f.b(0,0,0,.48f,5.424f,.51f,teal,metal);
  f.b(0,5,-.51f,.64f,.424f,2.34f,iron,metal);
  bench(p.sub(x,0,-4.13f,2).item());
  F sign=p.sub(x,2.3f,-2.f,2).item();
  sign.b(0,0,0,5.52f,.89f,.36f,navy,metal);
  sign.text(name,0,.26f,-.195f,.37f,chalk);
  for(int k=0;k<2;k++)mount(p.sub(x+3+11*k,0,-3.71f),5.424f,chalk);
 }
 for(int j=0;j<36;j++){
  float h=(j+1)*.184f;
  F a=p.sub(32+(j+.5f)*20/36,0,-7).item();
  a.b(0,0,0,20.f/36,h,4.1f,stone);
  a.b(-.219f,h,0,.081f,.012f,3.72f,0xf5ce64);
  for(int s=-1;s<=1;s+=2){
   a.b(0,h,s*1.91f,.091f,.96f,.085f,teal,metal);
   a.b(0,h+.91f,s*1.91f,.557f,.19f,.1f,teal,metal);
  }
 }
 // The back of the stairwell is open only at platform level.
 p.b(51.92f,0,-4.99f,.16f,5.424f,.125f,teal,metal);
 // Maps, stopping diagrams and the line colour continue round the stair.
 for(int j=0;j<5;j++){
  F h=p.sub(j<2?19+j*8:j==2?49:64+(j-3)*16,1.389f,j==2?-4.877f:-9.683f,2).item();
  h.b(0,0,0,4.18f,1.37f,.167f,navy,metal);
  h.b(0,.061f,-.093f,4.02f,1.248f,.043f,chalk,metal);
  h.text(name,0,.89f,-.131f,.235f,navy,.82f,metal);
  h.b(0,.412f,-.128f,3.59f,.08f,.03f,teal,metal);
  for(int k=-4;k<=4;k++){
   h.b(k*.44f,.37f,-.147f,.133f,.16f,.024f,k==i?red:navy,metal);
   h.b(k*.44f,.222f,-.136f,.279f,.064f,.023f,k==i?red:slate,metal);
  }
 }
 block(-319,-.078f,z+39,14,.132f,46,0xb1a799,0);
 block(-307,-.078f,z+57,10,.132f,10,0xb1a799,0);
 block(-307,-.078f,z+28,10,.132f,8,0xb1a799,0);
 for(int j=0;j<4;j++)block(-337-j*22,-.078f,z+56,22,.132f,4,0xb1a799,0);
 F top=site(-309,z+52,1,.054f).item();
 for(int s=-1;s<=1;s+=2){
  top.b(-10,0,s*2.11f,20.24f,.34f,.21f,stone);
  top.b(-10,1.043f,s*2.11f,20.24f,.098f,.14f,teal,metal);
  for(int j=0;j<=20;j++)top.b(-j,.34f,s*2.11f,.085f,.71f,.084f,teal,metal);
  for(int j=0;j<3;j++){
   F a=top.sub(-j*5,0,s*2.11f);
   a.b(0,0,0,.18f,3.54f,.18f,iron,metal);
   a.b(0,3.37f,-s*1.05f,.156f,.17f,2.21f,teal,metal);
  }
 }
 top.b(-20,0,0,.19f,1.14f,4.14f,stone);
 top.b(-4.62f,3.54f,0,11.51f,.1f,5.02f,glass,pane);
 for(int j=0;j<3;j++)mount(top.sub(-j*5,0,0,1),3.37f,chalk);
 for(int j=0;j<2;j++){
  F sign=top.sub(0,0,0,j?3:1);
  if(!j)sign.b(0,2.46f,0,4.52f,.91f,.21f,navy,metal);
  sign.text("UNDERGROUND",0,2.924f,-.12f,.318f,chalk);
  sign.text(name,0,2.577f,-.12f,.218f,0xf9c536);
 }
}
static void transport(){
 rail(site(-300,-1920,1,-7.43f),4320,true);
 for(int i=-4;i<=4;i++)metroStop(i);
 for(int s=-1;s<=1;s+=2){
  rail(site(-1428,1680*s,0,7.2f),Lines::across);
  rail(site(1500*s,-1608,1,7.2f),Lines::along);
  curvedRail(1428*s,-1608,s>0?3:2);
  curvedRail(1428*s,1608,s>0?0:1);
  curvedRail(1572*s,768,s>0?1:0);
  rail(site(1572*s,840,s>0?0:2,7.2f),1512);
  int route=s>0?9:12;
  stationRamp(-780+s*4);
  curvedRail(-780+s*76,-1608,s>0?2:3);
  centralPlatform(s);
  for(int k=1;k<=2;k++)highStop(route,k,3);
  for(int k=0;k<2;k++)highStop(s>0?11:10,k,s>0?0:2);
 }
}
