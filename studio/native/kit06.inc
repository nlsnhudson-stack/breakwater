// London souvenirs, gloves and sleeves. Local art coordinates are centimetres,
// +Z towards the wearer, matching the original kit_art and arcade_art props.
// The game owns selection, timing and actions. Drawing never advances state.
namespace KitMesh {
constexpr U ink=0x132139, navy=0x254057, steel=0x678399, silver=0xb5ced2,
 milk=0xfff8e1, cream=0xffefbc, orange=0xff7629, gold=0xffbd34, lemon=0xffdf36,
 pink=0xff6eae, jam=0xe93264, plum=0x482957, lilac=0xcb99ff, grape=0x7543bc,
 mint=0x67ffcf, jade=0x00776c, aqua=0x69faff, sea=0x0a8c9e, sky=0x7fd7ff,
 blue=0x2364d0, indigo=0x283b8d;
constexpr float turn=6.28318531f;
struct Art {
 V o,X,Y,Z;
 bool close;
 float t,k;
 V point(V a) const {return o+X*a.x+Y*a.y+Z*a.z;}
 Art rotate(float yaw,float pitch,float roll) const {
  float c=cosf(yaw),s=sinf(yaw),u=cosf(pitch),v=sinf(pitch),a=cosf(roll),b=sinf(roll);
  V x=X*c-Z*s,z=X*s+Z*c,y=Y*u+z*v;
  return {o,x*a+y*b,y*a-x*b,z*u-Y*v,close,t,k};
 }
 void face(V a,V b,V c,U col) const {tri(point(a),point(b),point(c),col);}
 void quad(V a,V b,V c,V d,U col) const {
  a=point(a);b=point(b);c=point(c);d=point(d);
  tri(a,b,c,col);tri(a,c,d,col);
 }
 // A plate with optional clipped corners, full dimensions.
 void plate(V p,V size,U col,float corner=0) const {
  float x=size.x*.5f,y=size.y*.5f,h=size.z*.5f,r=mn(corner,mn(x,y)*.94f);
  V a[8]={{-x+r,-y,h},{x-r,-y,h},{x,-y+r,h},{x,y-r,h},
          {x-r,y,h},{-x+r,y,h},{-x,y-r,h},{-x,-y+r,h}};
  V depth=Z*(h*2),q[8];
  int n=r>0?8:4;
  for(int i=0;i<n;i++)q[i]=point(p+a[r>0?i:i*2]);
  for(int i=0;i<n;i++){
   V b=q[i],c=q[(i+1)%n];
   tri(b,b-depth,c,col);tri(c,b-depth,c-depth,col);
   if(i>0&&i<n-1){tri(q[0],b,c,col);tri(q[0]-depth,c-depth,b-depth,col);}
  }
 }
 // Circular lofts use one trig pair per section. Both caps are closed.
 void tube(V a,V b,float r,float end,U col,int steps=12) const {
  V d=norm(b-a),x=norm(cross(ab(d.y)>.94f?V{1,0,0}:V{0,1,0},d)),y=cross(d,x);
  int n=close?steps:mn(steps,8);
  float c=cosf(turn/n),s=sinf(turn/n),u=1,v=0;
  a=point(a);b=point(b);
  x=X*x.x+Y*x.y+Z*x.z;y=X*y.x+Y*y.y+Z*y.z;
  V p=a+x*r,q=b+x*end;
  for(int i=1;i<=n;i++){
   float w=u*c-v*s;v=v*c+u*s;u=w;
   V dir=i==n?x:x*u+y*v;
   V f=a+dir*r,g=b+dir*end;
   tri(p,f,g,col);tri(p,g,q,col);tri(a,f,p,col);tri(b,q,g,col);
   p=f;q=g;
  }
 }
 void bead(V p,V r,U col,int steps=12) const {
  int n=close?steps:mn(steps,8),m=n/2;
  float c=cosf(turn/n),s=sinf(turn/n),u=1,v=0;
  V prev[20],rim[20],top=point(p+V{0,r.y,0}),base=point(p-V{0,r.y,0});
  for(int i=0;i<n;i++){
   rim[i]=X*(u*r.x)-Z*(v*r.z);
   float w=u*c-v*s;v=v*c+u*s;u=w;
  }
  for(int j=1;j<m;j++){
   float a=turn*.5f*j/m,k1=sinf(a);
   V mid=point(p)-Y*(cosf(a)*r.y),first=mid+rim[0]*k1,b=first,last=j>1?prev[0]:base;
   for(int i=0;i<n;i++){
    V f=i+1==n?first:mid+rim[i+1]*k1,g=j==1?base:prev[(i+1)%n];
    if(j==1)tri(base,f,b,col);
    else {tri(last,g,b,col);tri(b,g,f,col);}
    if(j+1==m)tri(b,f,top,col);
    if(i>0)prev[i]=b;
    last=g;b=f;
   }
   prev[0]=first;
  }
 }
 void disc(float x,float y,float z,float r,float depth,U c,int n=14) const {
  tube({x,y,z-depth*.5f},{x,y,z+depth*.5f},r,r,c,n);
 }
 void star(V p,float r,U col,int n=5,float spin=0) const {
  V first={},last={};
  for(int i=0;i<=2*n;i++){
   float a=spin+turn*.5f*i/n,w=r*(i&1?.46f:1.f);
   V q=i==2*n?first:p+V{-sinf(a)*w,cosf(a)*w,0};
   if(!i)first=q;
   else {face(p+V{0,0,.17f*r},last,q,col);quad(last,last-V{0,0,.25f},q-V{0,0,.25f},q,col);}
   last=q;
  }
 }
 void mascot(V p,float spacing,U c) const {
  float blink=sinf(t*2.5f)>.987f?.16f:1;
  for(int side=-1;side<=1;side+=2){
   float x=side*spacing;
   plate(p+V{x,.6f,0},{1.45f,2.75f*blink,.4f},c,.5f);
   plate(p+V{x+side*.8f,-1.35f,0},{1.85f,.7f,.35f},pink,.3f);
   plate(p+V{1.22f*side,-.73f,0},{.7f,.87f,.36f},milk);
  }
  plate(p+V{0,-1.46f,0},{1.9f,.68f,.36f},milk);
 }
 void meter(V p,float w,int count,U col) const {
  plate(p,{w+1.6f,3,.75f},ink,.6f);
  for(int i=0;i<count;i++){
   U c=i>=(count-2)?gold:col;
   float h=(i+1.f)/count>1-k*.83f?.42f:1.78f;
   plate(p+V{w*((i+.5f)/count-.5f),0,.48f},{.66f*w/count,h,.32f},c);
  }
 }
 void sleeve(int who,float side,V wrist,V palm,V elbow) const;
 void hand(int who,float side,V grip,float depth) const;
 void mallet() const;
 void pulse(bool comet) const;
 void festival(bool prism) const;
 void clockCase() const;
 void tea() const;
 void duck() const;
 void music() const;
 void album() const;
 void bug() const;
 void scallop() const;
 void cloud() const;
 void radio(bool flight) const;
 void pixels() const;
 void choir() const;
 void daisy() const;
 void draw(int who,int tool,V left,V right) const;
};
void Art::sleeve(int who,float side,V wrist,V palm,V elbow) const {
 V axis=norm(wrist-elbow);
 V across=norm(cross(axis,{0,1,0})),top=norm(cross(across,axis));
 U cuff=who?0xfffaf4:0x152231,coat=who?0xd81b36:0x203349;
 float r=who?4.55f:5.45f;
 if(!close){
  // The avatar ends at a fixed pair of wrist anchors. The grip spacing
  // varies by tool, especially on the two long toys. Carry the fabric
  // up to the hand so a long reach never stretches bare skin or a glove.
  V span=palm-wrist;
  float length=len(span);if(length<.01f)return;
  V along=span/length;
  float extra=mx(0,length-5.35f);
  V edge=wrist+along*extra;
  if(extra>.01f){
   tube(wrist-along*1.15f,edge,r+1.f,r+.23f,coat);
   if(extra>4.1f){
    tube(edge-along*3.8f,edge-along*1.38f,r+.82f,r+.60f,who?0xb91230:0x385369);
    if(!who)tube(edge-along*3.34f,edge-along*2.56f,r+.87f,r+.76f,0xff8628);
   }
  }
  tube(edge-along*1.87f,edge+along*.52f,r+.57f,r,cuff);
  tube(edge,palm,r*.83f,r*.91f,who?0xf2ac8e:0x151e27);
  return;
 }
 if(close){
  V seam=wrist-axis*6.6f;
  tube(elbow,seam,r+3.6f,r+1.45f,coat,16);
  tube(seam-axis*1.6f,seam+axis*.28f,r+1.66f,r+.75f,who?0xeb2946:0x385369,16);
  tube(seam,wrist-axis*2,r+1,r+.57f,who?0xb91230:0x152231,16);
  if(who){
   for(int i=-4;i<=4;i++){
    V n=top*cosf(i*.31f)+across*sinf(i*.31f);
    tube(seam+axis*.2f+n*(r+.96f),wrist-axis*2.1f+n*(r+.55f),.11f,.1f,0xe41f3c,6);
   }
  }else{
   tube(seam+axis*.7f,seam+axis*2,r+1.02f,r+.95f,0xff8628,16);
   tube(seam+axis*2.2f,seam+axis*2.72f,r+.93f,r+.91f,0xecf5db,16);
   V strip=top*.8f+across*(side*.6f);
   tube(seam+strip*(r+1.48f),elbow+strip*(r+3.6f),.22f,.28f,0x475867,8);
  }
 }
 tube(wrist-axis*2.55f,wrist+axis*.8f,r+.45f,r,cuff,14);
 tube(wrist,palm,r*.85f,r*.91f,who?0xf2ac8e:0x151e27,12);
}
void Art::hand(int who,float s,V p,float depth) const {
 const U leather=who?0xffcba6:0x203349,under=who?0xf2ac8e:0x151e27;
 const U finger=who?0xffc19b:0x475867;
 V palm=p+V{2.7f*s,0,1.5f};
 bead(palm,{3.36f,4.9f,4.76f},leather);
 if(close&&!who){
  bead(palm+V{1.6f*s,0,1.15f},{2.13f,4.23f,3.44f},0x385369);
  plate(palm+V{1.46f*s,-.24f,3.38f},{4.38f,5.65f,1.6f},0x152231,.94f);
  plate(palm+V{1.46f*s,-.21f,4.15f},{3.51f,4.62f,.45f},orange,.74f);
  for(int i=0;i<2;i++)plate(palm+V{1.46f*s,.08f-i*1.12f,4.44f},{2.4f,.45f,.15f},milk);
 }
 // Four staggered curled fingers wrap behind each edge. The thumb lies
 // across the front, with a dark gripping pad or a visible thumbnail.
 for(int j=0;j<4;j++){
  float y=2.99f-j*2.02f,bend=ab(j-1.25f)*.52f;
  float r=who?.98f:1.10f;
  V a=p+V{3.49f*s,y,.24f},b=p+V{2.79f*s,y,-3.71f+bend};
  V c=p+V{-.43f*s,y,-5.15f+bend},d=p+V{-2.6f*s,y+.2f,-4.1f+bend};
  tube(a,b,r*1.12f,r,leather,8);
  tube(b,c,r*1.02f,r*.96f,finger,8);
  if(close){tube(c,d,r*.99f,r*.88f,under,8);bead(b,{r,r,r},leather,8);}
 }
 V a=p+V{1.34f*s,1.2f,3.5f},b=p+V{-.58f*s,2.21f,depth+1.32f},d=p+V{-3.24f*s,2.81f+.45f*k,depth+.82f};
 tube(a,b,2.07f,1.57f,leather,10);bead(b,{1.57f,1.61f,1.55f},leather,10);
 tube(b,d,1.49f,1.24f,who?leather:0x385369,10);bead(d,{1.24f,1.24f,1.26f},who?leather:under,10);
 if(close&&who)bead(d+V{.45f*s,0,1.06f},{.92f,.69f,.29f},0xffdfc2,8);
}
void Art::mallet() const {
 // Striped hardwood handle, high-visibility work colours and soft end caps.
 tube({0,-15,0},{0,23,0},2.11f,2.56f,0xbf743a,12);
 tube({0,-14.8f,0},{0,10,0},2.82f,2.55f,ink);
 for(int j=0;j<13;j++){
  float y=-14.f+j*1.9f;
  tube({0,y,0},{0,y+1.13f,0},2.9f-j*.02f,2.9f-j*.02f,j==0||j==12?orange:navy);
 }
 for(int j=0;j<3;j++){
  float y=11.4f+j*1.57f;
  tube({0,y,0},{0,y+1,0},3.21f,3.2f,j==1?gold:orange);
 }
 plate({0,22,0},{16,12.8f,11.8f},navy,1.9f);
 plate({0,28.54f,0},{6.1f,1.22f,5.2f},0xc98042,.3f);
 plate({0,22,6},{12.81f,8.84f,.65f},ink,1);
 for(int i=-1;i<=1;i++){
  float x=i*3.5f;
  quad({x-2,19.42f,6.45f},{x+.2f,19.42f,6.45f},{x+2,24.58f,6.45f},{x-.2f,24.58f,6.45f},i?orange:gold);
 }
 for(int s=-1;s<=1;s+=2){
  float x=float(s);
  tube({x*7,22,0},{x*9.25f,22,0},7.24f,6.91f,orange);
  tube({x*9.25f,22,0},{x*12.5f,22,0},6.28f,6.75f,ink);
  tube({x*12.45f,22,0},{x*15.2f,22,0},6.92f,6.68f,steel);
  tube({x*15.2f,22,0},{x*16.55f,22,0},6.59f,5.9f,silver);
  for(int j=-1;j<=1;j+=2)disc(s*5.45f,22+j*3.31f,6.4f,.43f,.3f,silver,8);
 }
}
void Art::pulse(bool comet) const {
 // Flux has luminous twin spines. Comet has an annular core and orbiting stars.
 U light=k>.7f?milk:comet?gold:aqua;
 if(comet){
  disc(0,0,-17,8.35f,51,navy,16);
  for(int j=0;j<4;j++){
   float z=-40+j*3.f;
   disc(0,0,z,10.5f-j*.27f,2.01f,j==0?gold:j==3?orange:steel,16);
  }
  disc(0,0,-19,8.64f,20,0xc04a22,16);
  for(int i=0;i<6;i++)disc(0,0,-27.5f+i*2.5f,9.36f,1.16f,i==0?gold:ink,16);
  disc(0,0,-3.25f,9.3f,14,orange,16);
  disc(0,0,4.2f,9.81f,2,gold,16);
  disc(0,0,6.5f,10.08f,3,ink,16);
  disc(0,0,8.18f,8.84f,.94f,steel,16);
  disc(0,0,8.8f,7.86f,.85f,navy,16);
  disc(0,0,9.45f,6.5f,.81f,light,16);
  disc(0,0,9.83f,5.95f,.48f,0x722d20,16);
  star({0,0,10.12f},4+.55f*k,light,5,t*.55f);
  for(int j=0;j<3;j++){
   float a=t*1.52f+turn*j/3;
   disc(4.95f*cosf(a),4.95f*sinf(a),10.19f,.48f,.32f,milk,8);
  }
  for(int s=-1;s<=1;s+=2){
   plate({s*6.63f,5.68f,-16.6f},{3.03f,2.8f,29},navy,1.1f);
   plate({s*6.63f,7.11f,-15.6f},{1.34f,.43f,24},orange);
  }
 }else{
  plate({0,0,-10},{13.5f,12.8f,28},navy,2.4f);
  plate({0,.3f,-8.5f},{14.1f,11.8f,19.5f},milk,2.2f);
  plate({0,-.55f,-28},{11.15f,10.9f,12.7f},sea,2.35f);
  plate({0,0,4.55f},{14,12.22f,3.82f},ink,2.3f);
  plate({0,.14f,6.61f},{12.67f,10.8f,1.2f},0x386787,2.1f);
  meter({0,.8f,7.6f},8.8f,7,light);
  plate({0,3.49f,7.34f},{4,.63f,.44f},silver);
  plate({0,-2.31f,7.29f},{3.83f,.65f,.22f},orange);
  plate({0,6.25f,-10.4f},{8.47f,2.71f,23.36f},ink,1.3f);
  for(int j=0;j<7;j++)plate({0,7.65f,-2.15f-j*2.75f},{7.53f,.75f,1.22f},steel,.24f);
  for(int s=-1;s<=1;s+=2){
   float x=s*4.10f;
   plate({x,.66f,-37.8f},{3.66f,6.1f,15.3f},0x376584,.9f);
   plate({x,3.68f,-37.8f},{2.42f,.62f,11.2f},light);
   plate({x,.75f,-44.25f},{4.25f,6.55f,2.6f},orange,.94f);
   plate({x,6.92f,1.04f},{2.51f,4.51f,5.1f},ink,.69f);
   plate({x,7.41f,3.8f},{1.55f,1.46f,.55f},light,.3f);
   plate({s*6.92f,1.2f,-8},{.65f,6.82f,15},sea);
   for(int i=0;i<5;i++)plate({s*7.39f,1.5f,-3.f-i*2.28f},{.63f,3.64f,1},i<3?light:milk);
   plate({s*5.42f,.6f,-27.7f},{1.38f,8.1f,11.52f},milk,.52f);
   for(int i=0;i<5;i++)plate({s*6.1f,.68f,-24.2f-i*1.81f},{.57f,4.92f,.85f},ink);
  }
  bead({0,1.02f,-38.9f},{2.5f,2.68f,5.78f},light);
 }
 float y=comet?-10.45f:-8.2f;
 for(int i=0;i<2;i++)plate({0,y,i?-22.f:0.f},{5.92f,10.83f,6.9f},ink,1.3f);
}
// Enamel case, inset glass face and a moving brass dial. The two
// souvenirs have separate silhouettes, colours and animated indicators.
void Art::festival(bool prism) const {
 U shell=prism?plum:jade,rim=prism?lilac:gold,light=prism?pink:mint;
 disc(0,0,-6,8.01f,24,shell,prism?6:20);
 disc(0,0,-16,8.7f,4.52f,ink,16);
 for(int i=0;i<3;i++){
  float z=-19.5f-i*3.3f-k*(i+1);
  disc(0,0,z,prism?8.3f-i*.84f:8.31f+i*.83f,1.9f,i==1?light:rim,prism?6:22);
  if(i<2)disc(0,0,z-1.68f,6.41f,2.62f,shell,14);
 }
 disc(0,0,6.05f,8.55f,1.32f,ink,20);
 disc(0,0,6.86f,7.86f,1.02f,rim,20);
 disc(0,0,7.49f,6.91f,.67f,navy,20);
 int segments=prism?6:12;
 for(int i=0;i<segments;++i){
  float spin=turn*i/segments+(prism?.34f*t:0);
  float x=cosf(spin),y=sinf(spin);
  U c=prism?i%3==0?gold:i%3==1?pink:aqua:cream;
  if(prism)face({0,0,8.11f},{5.5f*x,5.5f*y,8},{4.5f*cosf(spin+.88f),4.5f*sinf(spin+.88f),8},c);
  else tube({4.9f*x,4.9f*y,8},{5.7f*x,5.7f*y,8},.15f,.15f,c,6);
  disc(6.57f*x,6.57f*y,8,.28f,.36f,c,7);
 }
 if(!prism){
  float a=t*.85f+k*2.5f;
  tube({0,0,8.2f},{4.56f*cosf(a),4.56f*sinf(a),8.2f},.33f,.09f,mint);
  disc(0,0,8.2f,.66f,.47f,gold);
  for(int i=0;i<9;i++)disc((i-4)*.61f,-2.65f+.45f*sinf(i*.7f+t*3),8,.311f,.24f,aqua,7);
 }else star({0,0,8.42f},2.27f,milk,6,-t);
 for(int s=-1;s<=1;s+=2){
  tube({s*6.f,3,-13},{s*7.72f,3,3},1.32f,1.31f,ink);
  tube({s*6.f,4.15f,-13},{s*7.72f,4.15f,3},.48f,.48f,light);
 }
 for(int i=0;i<2;i++){
  float z=i?-19:0;
  plate({0,-9,z},{4.26f,8.45f,4.23f},ink,.76f);
  for(int j=0;j<4;j++)plate({0,-7.02f-j*1.42f,z},{4.46f,.69f,4.51f},j==3?rim:shell,.61f);
 }
}
void Art::clockCase() const {
 plate({0,0,0},{26.3f,18.8f,8.6f},ink,2.45f);
 plate({0,0,4.44f},{25.7f,17.87f,1.7f},plum,2);
 for(int s=-1;s<=1;s+=2){
  plate({s*10.37f,0,0},{2.84f,19.31f,10.78f},navy,1.18f);
  plate({s*10.37f,0,5.47f},{1.36f,14.69f,.77f},grape);
  plate({s*5.8f,10.44f,0},{2.31f,4.11f,4},steel,.6f);
  for(int h=-1;h<=1;h+=2){
   plate({s*11.52f,h*7.18f,0},{5.21f,3.8f,11.71f},steel,1.06f);
   disc(s*11.52f,h*7.18f,6,.92f,.69f,silver,8);
   plate({s*11.52f,h*7.18f,6.37f},{1.32f,.27f,.19f},ink);
  }
 }
 plate({0,12.6f,0},{14.41f,2.21f,4.38f},grape,.76f);
 plate({0,1.13f,5.31f},{16.87f,9.82f,1.09f},steel,1.01f);
 plate({0,1.13f,5.95f},{16.11f,9.02f,.84f},ink,1);
 // Clockwork hourglass. Sand shifts through the waist on activation.
 for(int i=0;i<2;i++){
  float y=i?4.33f:-2.07f;
  plate({0,y,6.63f},{7.83f,.63f,.64f},lilac,.28f);
  for(int s=-1;s<=1;s+=2)tube({0,1.13f,6.57f},{s*3.37f,y,6.57f},.25f,.29f,lilac,8);
  for(int j=0;j<3;j++){
   float h=(3-j)*.69f;
   if((i?1-k:k+.22f)*3>j)plate({0,y+(i?-1:1)*(.81f+j*.82f),6.58f},{h*1.56f,.76f,.4f},gold);
  }
  for(int j=0;j<3;j++)disc((i?1:-1)*5.73f,2.81f-j*1.75f,6.63f,.46f,.51f,j==1?gold:grape,8);
 }
 meter({0,-5.73f,5.68f},15,12,lilac);
}
void Art::tea() const {
 // China saucer, tea surface and glazed blue diamonds.
 tube({0,-7,0},{0,-5.62f,0},11.88f,13.5f,indigo,18);
 tube({0,-5.61f,0},{0,-5.05f,0},13.48f,12.5f,milk,18);
 tube({0,-5.04f,0},{0,-4,0},6.38f,6.79f,gold,16);
 tube({0,-4,0},{0,8.72f,0},6.72f,9.85f,milk,18);
 tube({0,-2.5f,0},{0,-1,0},7.22f,7.6f,indigo,18);
 tube({0,8.63f,0},{0,9.51f,0},9.96f,10.1f,indigo,18);
 tube({0,9.49f,0},{0,9.71f,0},9.35f,9.35f,0xa45232,18);
 for(int i=0;i<12;i++){
  float a=turn*i/12;
  V d={sinf(a),0,cosf(a)},x={d.z,0,-d.x},p=d*9.06f+V{0,4.44f,0};
  quad(p-x*1.22f,p-d*.42f-V{0,1.72f,0},p+x*1.22f,p+d*.43f+V{0,1.72f,0},indigo);
 }
 tube({8.1f,6.52f,0},{13.04f,6.52f,0},1.38f,1.31f,milk);
 tube({13.02f,6.55f,0},{13.67f,-.34f,0},1.34f,1.32f,indigo);
 tube({13.69f,-.36f,0},{7,-1.58f,0},1.31f,1.29f,milk);
 bead({13,6.54f,0},{1.36f,1.36f,1.36f},milk,8);
 tube({-4.8f,9.8f,8.32f},{-4.47f,5.4f,8.35f},.19f,.18f,gold,8);
 plate({-4.44f,3.98f,8.38f},{3.42f,3.92f,.56f},jam,.62f);
 star({-4.44f,4.13f,8.75f},1.11f,milk);
 float h=13.48f+1.2f*k;
 disc(2.3f,h,-2.48f,4.62f,2.12f,0xde8b38,16);
 for(int i=0;i<14;i++){
  float a=turn*i/14;
  disc(2.3f+4.08f*cosf(a),h+4.08f*sinf(a),-2.41f,.82f,2.14f,0xf1ae53,8);
 }
 disc(2.3f,h,-1.28f,4.05f,.43f,0xffcc77);
 for(int s=-1;s<=1;s+=2)disc(2.3f+s*1.09f,h+.94f,-.94f,1.4f,.51f,jam);
 face({-.14f,h+.38f,-.74f},{2.3f,h-2.66f,-.74f},{4.74f,h+.38f,-.74f},jam);
 if(close)for(int j=0;j<6;j++){
  float u=(simTick%100+j*17)%100*.01f,w=.91f-.59f*u;
  bead({-4.55f+.97f*sinf(7*u+t*3),10.4f+8*u,1.71f},{w,1.21f*w,w},cream,8);
 }
}
void Art::duck() const {
 // A commuting duck in a checked scarf and bowler.
 bead({0,-2.25f,0},{12.25f,6.36f,10.52f},lemon,16);
 tube({0,-8.53f,0},{0,-6.57f,0},10.95f,11.64f,orange,16);
 for(int j=0;j<3;j++)bead({0,j*1.61f,-8.41f-j*1.6f},{5-j*.81f,2.1f,3.7f},lemon,8);
 for(int s=-1;s<=1;s+=2){
  for(int j=0;j<3;j++)bead({s*(10.76f-j*.38f),-.73f+j*1.32f+k*2.5f,-3.18f+j*2.43f},{2.46f,3.26f,3.91f},j==1?gold:0xffc622,10);
 }
 tube({0,1.29f,1.99f},{0,4.44f,1.99f},8.18f,7.23f,jam,16);
 for(int j=-4;j<=4;j++){
  float a=j*.31f;
  V p={sinf(a),0,cosf(a)};
  tube(V{0,1.34f,1.99f}+p*8.05f,V{0,4.31f,1.99f}+p*7.12f,.67f,.61f,j%2?indigo:milk,6);
 }
 plate({-5.2f,-.36f,10.53f},{3.29f,6.13f,1.29f},jam,.52f);
 plate({-5.2f,-2.12f,11.2f},{3.31f,.78f,.54f},milk);
 float h=8.95f+.41f*sinf(t*3.41f)+k*1.5f;
 bead({0,h,2.5f},{7.74f,6.93f,7.66f},lemon,16);
 bead({0,h-2.97f,10.44f},{3.92f,.8f,3.55f},0xb94719);
 bead({0,h-2.05f,10.96f},{4.56f,1.19f,3.79f},orange);
 for(int s=-1;s<=1;s+=2){
  bead({s*1.72f,h-1,11.27f},{.5f,.24f,.58f},0xb34018,8);
  bead({s*3.92f,h+.88f,8.85f},{1.22f,1.57f,.78f},ink,10);
  bead({s*3.77f-.27f,h+1.37f,9.51f},{.42f,.48f,.29f},milk,8);
  bead({s*4.88f,h-1.22f,8.36f},{1.37f,.62f,.45f},pink,8);
 }
 tube({0,h+5,2},{0,h+6,2},7.81f,7.77f,ink,16);
 bead({0,h+7.24f,2},{5.61f,4.27f,5.51f},ink,14);
 tube({0,h+6,2},{0,h+7.72f,2},5.79f,5.75f,jade,16);
}
void Art::music() const {
 plate({0,-2.41f,0},{19.1f,15.69f,15.97f},jade,1.33f);
 for(int s=-1;s<=1;s+=2){
  tube({s*8.64f,-9,-4.71f},{s*11.53f,-9,-4.71f},2.95f,2.95f,ink);
  tube({s*11.52f,-9,-4.71f},{s*11.89f,-9,-4.71f},1.39f,1.39f,mint);
  for(int i=-1;i<=1;i+=2)plate({s*9.59f,-1.43f,i*3.51f},{1.08f,12,1.17f},0x005057);
  plate({s*7.73f,6.76f,-7.94f},{2.38f,4.02f,3.38f},ink);
 }
 plate({0,5.98f,0},{22.35f,1.92f,18.64f},ink,.68f);
 plate({0,7.47f,0},{20.87f,1.38f,16.78f},0x4fc299,.55f);
 tube({-12,8,-8.36f},{12,8,-8.36f},.83f,.83f,steel,8);
 plate({0,-1.73f,8.25f},{16.3f,11.55f,1},ink,.93f);
 for(int i=0;i<7;i++){
  int n=2+int(1.83f*(1+sinf(t*5.4f+i*1.54f))+k*2);
  for(int j=0;j<5;j++)plate({(i-3)*2.f,-5.31f+j*1.84f,8.93f},{1.39f,1.34f,.37f},j>=n?navy:j<2?mint:j==2?gold:j==3?pink:jam);
 }
 tube({0,7.48f,0},{0,11.9f,0},1.43f,1.2f,ink);
 const U tiles[]={mint,lilac,pink,milk,sky};
 // Each row follows a latitude of the rotating mirror ball.
 V prev[12];
 for(int j=0;j<=6;j++){
  float lat=turn*(j-3)/12,r=5.31f*cosf(lat),h=15.16f+5.31f*sinf(lat)+k;
  V row[12];
  for(int i=0;i<12;i++){
   float a=turn*i/12+t*1.82f;
   row[i]={cosf(a)*r,h,sinf(a)*r};
  }
  if(j)for(int i=0;i<12;i++){
   int next=(i+1)%12;
   U c=tiles[(j*2+i)%5];
   if(j==1)face(prev[i],row[i],row[next],c);
   else if(j==6)face(prev[i],row[i],prev[next],c);
   else quad(prev[i],row[i],row[next],prev[next],c);
  }
  for(int i=0;i<12;i++)prev[i]=row[i];
 }
}
void Art::album() const {
 plate({0,0,-1.64f},{24.71f,19.54f,2.17f},grape,.83f);
 for(int j=0;j<5;j++)plate({0,0,-.34f+j*.55f},{24,19,.55f},j%2?milk:lilac,.52f);
 plate({0,0,2.48f},{24.41f,19.42f,.91f},ink,.58f);
 for(int j=0;j<9;j++){
  float x=-10+j*2.5f;
  disc(x,8.34f,2.99f,.76f,.38f,grape,8);
  tube({x,8.34f,3.4f},{x,10.59f,3.4f},.38f,.38f,gold,8);
  tube({x,10.59f,3.4f},{x,10.59f,-2.83f},.38f,.38f,gold,8);
  tube({x,10.59f,-2.83f},{x,8.64f,-2.83f},.38f,.38f,gold,8);
 }
 star({-4.35f,-.53f,3.12f},7.68f,milk);
 star({-4.35f,-.53f,3.48f},6.88f,lemon);
 disc(-4.35f,-.53f,4.53f,3.05f,.62f,ink,16);
 for(int s=-1;s<=1;s+=2)plate({-4.35f+s*1.26f,.15f,4.91f},{.71f,1.23f,.31f},milk,.3f);
 plate({-4.35f,-1.61f,4.91f},{1.66f,.71f,.31f},pink,.2f);
 const U confetti[]={mint,pink,lilac,gold};
 for(int i=0;i<4;i++){
  float x=3.55f+(i%2)*5.43f,y=3.22f-(i/2)*5.63f;
  star({x,y,3.11f},2.68f,milk);
  star({x,y,3.45f+(i==0?k*1.54f:0)},2.2f,confetti[i]);
 }
 face({7.33f,-9.68f,3.02f},{12.21f,-9.68f,3.02f},{12.21f,-4.81f,3.02f},lilac);
 face({7.33f,-9.68f,3.13f},{12.21f,-4.81f,3.13f},{7.33f,-4.81f,4.24f},milk);
}
void Art::bug() const {
 constexpr U lime=0xc3ff47;
 plate({0,0,-1.6f},{22.45f,14.16f,7.73f},jade,2.74f);
 plate({0,0,1.77f},{19.68f,16.77f,6.83f},lime,2.94f);
 plate({0,0,5.24f},{16.97f,9.18f,1.32f},jade,1.86f);
 plate({0,0,5.86f},{15.64f,8,1.33f},ink,1.76f);
 mascot({0,0,6.65f},4.11f,k>.5f?milk:mint);
 for(int s=-1;s<=1;s+=2){
  for(int j=-1;j<=1;j++){
   plate({s*11.11f,j*3.55f,0},{3.33f,2.83f,6.34f},ink,.79f);
   disc(s*11.44f,j*3.55f,3.24f,.79f,.55f,lime,8);
  }
  float x=s*(7+.66f*sinf(3*t)+k);
  tube({s*5.21f,6.71f,0},{x,12,0},.91f,.61f,ink,8);
  disc(x,12,0,2.28f,3.18f,jade);
  star({x,12,1.66f},1.88f,mint,4,.8f*t);
  plate({s*5.55f,-8,.8f},{4.78f,2.84f,6.39f},jade,.8f);
  plate({s*4.76f,6.07f,5.38f},{3.61f,.99f,.6f},milk,.3f);
 }
 star({0,6.1f,5.36f},1.76f,milk,4);
}
void Art::scallop() const {
 plate({0,-5.1f,-2.51f},{26.02f,8.81f,10.97f},plum,2.14f);
 plate({0,-8.72f,-2.51f},{22.81f,3.28f,11.75f},jam,1.28f);
 for(int i=-4;i<=4;i++){
  float n=ab(float(i)),a=i*(.215f+.049f*k);
  float size=20.31f-.5f*n;
  V p={i*1.03f,-6,-2.88f+.56f*n},d={sinf(a),cosf(a),0},tip=p+d*size;
  tube(p,tip,3.62f,3.41f,(i%2)?0xeb4b49:orange,10);
  tube(tip,tip+d*1.91f,3.46f,2.48f,milk,10);
  tube(p+V{0,0,3.11f},tip+V{0,0,3.11f},1.03f,1.36f,i%2?orange:gold,8);
  for(int j=0;j<2;j++)bead(tip+V{0,0,4.27f}-d*(2.01f+j*2.62f),{.67f,.67f,.48f},milk,8);
 }
 plate({0,-2.76f,3.49f},{17.04f,8.3f,3.71f},jade,2);
 bead({0,-.63f,5.35f},{7.21f,6.21f,3.51f},milk,14);
 plate({0,-.74f,8.35f},{11.55f,7.44f,1.52f},plum,1.73f);
 mascot({0,-.39f,9.25f},3.15f,gold);
 meter({0,-8.31f,3.48f},12.1f,5,mint);
}
void Art::cloud() const {
 plate({0,-1.62f,-3.64f},{30.54f,12.18f,13.61f},indigo,2.6f);
 plate({0,-2.69f,-.68f},{33.94f,9.13f,13.28f},blue,2.54f);
 for(int i=-2;i<=2;i++){
  float n=ab(float(i));
  V p={i*5.79f,6.2f-n*n*1.86f+.32f*sinf(t*2.6f+i),-1.15f-.78f*n};
  bead(p,{6.18f,7.12f,7.56f},sky,12);
  bead(p+V{-1.26f,4.26f,5.13f},{2.31f,.85f,.71f},milk,8);
 }
 plate({0,1.15f,6.47f},{17.81f,10.48f,2.04f},blue,2);
 plate({0,1.15f,7.5f},{15.54f,8.7f,1.43f},ink,1.71f);
 mascot({0,1.27f,8.33f},3.86f,sky);
 for(int s=-1;s<=1;s+=2){
  star({s*10.65f,1.26f,6.95f},1.92f,milk,4,.4f);
  star({s*14.13f,-1.88f,6.11f},1.41f,sky,4,-.25f);
 }
 // Folded lightning tail.
 U c=k>.5f?milk:gold;
 quad({-.53f,-3.08f,8.36f},{-4.1f,-9.47f,8.61f},{.87f,-8.68f,8.76f},{3.61f,-3.08f,8.34f},c);
 face({4.04f,-7.29f,8.78f},{-1.08f,-7.84f,8.78f},{-3.16f,-14.1f,9.24f},c);
}
void Art::radio(bool flight) const {
 U colour=flight?0x19857f:grape,trim=flight?milk:lilac;
 plate({0,0,-2.32f},{26.11f,17.51f,6},plum,2.88f);
 plate({0,0,.6f},{26.47f,16.95f,1.86f},mint,2.51f);
 plate({0,0,2.32f},{25.68f,17.43f,3.94f},colour,2.46f);
 plate({0,0,3.67f},{24.41f,16.28f,2.87f},trim,2.17f);
 for(int s=-1;s<=1;s+=2){
  plate({s*8.11f,-8.61f,-.48f},{4.94f,2.73f,7.63f},ink,.84f);
  plate({s*12.81f,0,0},{1.92f,11.03f,7.13f},plum,.85f);
  for(int i=0;i<4;i++)plate({s*13.8f,3.63f-i*2.41f,0},{.58f,1.01f,5.44f},colour);
 }
 if(!flight){
  for(int s=-1;s<=1;s+=2)tube({s*4.75f,8,-2.35f},{s*4.75f,13.23f,-2.35f},.97f,.88f,jade,8);
  tube({-5.19f,13.23f,-2.35f},{5.19f,13.23f,-2.35f},1.13f,1.13f,mint);
  tube({-9,7.5f,1.33f},{-9,10.53f,1.33f},1.61f,1.53f,plum);
  tube({-9,10.26f,1.33f},{-9,11.42f-k,1.33f},1.59f,1.52f,gold);
  tube({9,8,0},{9,16.34f,0},.83f,.56f,grape,8);
  star({9,16.73f,.55f},2.88f,gold,5,k*.85f);
  plate({-4.48f,1.98f,5.16f},{13.34f,9.52f,1.19f},grape,1.15f);
  plate({-4.48f,1.98f,5.73f},{12.22f,8.11f,1.21f},ink,1.05f);
  mascot({-4.48f,2.19f,6.46f},3.39f,mint);
  plate({-4.48f,-4.86f,5.42f},{12.36f,3.44f,.83f},plum,.67f);
  for(int j=0;j<9;j++)plate({-9.62f+1.27f*j,-4.81f,5.96f},{.62f,3.42f,.71f},grape);
  plate({6.77f,0,5.31f},{8.45f,13.61f,1.27f},indigo,1);
  for(int j=0;j<5;j++){
   float h=1.14f+.63f*j+.64f*sinf(t*7.41f+j);
   plate({4.07f+j*1.39f,-6.05f+h*.5f,6.11f},{.84f,h,.55f},j<3?milk:gold);
  }
  // Music notes on the dial.
  for(int j=0;j<2;j++){
   float x=5.44f+j*3.61f,y=.96f+j*.85f;
   disc(x-.65f,y,6.23f,1.05f,.58f,mint);
   plate({x,y+1.79f,6.23f},{.67f,4,.56f},mint);
  }
  plate({7.26f,4.63f,6.23f},{4.24f,1.04f,.54f},mint);
  return;
 }
 // A miniature Atlas 90 above a little rotating flight map.
 disc(-3.37f,0,5.49f,7.36f,1.33f,navy,16);
 disc(-3.37f,0,6.05f,6.58f,.81f,ink,16);
 float a=t*1.91f;
 tube({-3.37f,0,6.55f},{-3.37f+5.88f*cosf(a),5.88f*sinf(a),6.55f},.17f,.48f,mint,8);
 for(int j=0;j<12;j++){
  float b=turn*j/12;
  disc(-3.37f+5.66f*cosf(b),5.66f*sinf(b),6.55f,.27f,.31f,sky,8);
 }
 disc(-5.27f,2.96f,6.63f,.55f,.47f,gold,8);
 disc(-.73f,-1.92f,6.64f,.49f,.48f,mint,8);
 for(int j=0;j<3;j++){
  float y=4.f-j*4.f;
  plate({7.8f,y,5.45f},{5.2f,3.17f,1.04f},ink,.74f);
  plate({7.8f,y,6.09f},{3.86f,1.63f,.55f},j==0?orange:j==1?mint:sky,.48f);
 }
 tube({0,8,-1},{0,13.77f,-1},1.39f,.86f,steel);
 Art jet=*this;
 jet.o=point({0,14.45f,-1});
 jet=jet.rotate(-.73f,.21f,.12f*sinf(2.31f*t)+k*.36f);
 jet.bead({0,0,0},{2.25f,2.21f,12.36f},milk,16);
 jet.bead({0,.84f,8.16f},{1.67f,1.05f,2.21f},navy);
 for(int s=-1;s<=1;s+=2){
  float w=s*13.81f;
  jet.quad({0,0,4},{w,.89f,-3.73f},{w,.88f,-6.13f},{0,0,-2.11f},silver);
  jet.plate({w,.95f,-4.88f},{.4f,1.66f,2.54f},s>0?jam:mint);
  jet.disc(s*5.6f,-1.17f,.2f,1.31f,4.21f,colour);
  jet.disc(s*5.6f,-1.17f,2.46f,.93f,.38f,navy);
  jet.quad({0,0,-7.31f},{s*5.83f,.2f,-9.16f},{s*5.83f,.2f,-10.74f},{0,0,-9.74f},colour);
 }
 jet.quad({0,0,-6.44f},{0,5.2f,-10.66f},{0,5.11f,-12.34f},{0,0,-11.82f},orange);
}
// A pocket arcade with a travelling trail of square, candy-coloured lights.
void Art::pixels() const {
 plate({0,-8,-9.5f},{5.7f,8,26.5f},indigo,1.5f);
 plate({0,0,-10.5f},{13.5f,12,30},blue,2.55f);
 plate({0,0,-19.5f},{14.2f,12.85f,3.2f},orange,2.33f);
 plate({0,0,-26.5f},{11,10,6},indigo,2.15f);
 for(int j=0;j<4;j++){
  float z=-30.f-2.45f*j,w=8.8f-j*1.31f;
  plate({0,0,z},{w,w,2.1f},(j+int(t*12))%4==0?milk:aqua,.65f);
 }
 for(int side=-1;side<=1;side+=2){
  for(int j=0;j<5;j++){
   float z=-16.f+3.2f*j;
   plate({side*6.68f,0,z},{.66f,6,1.95f},j==int(t*12)%5?milk:sea);
   plate({side*3.65f,6.15f,z},{1.82f,.7f,2.26f},j==int(t*12)%5?lemon:navy);
  }
  plate({side*5.85f,-6,-19.32f},{2.8f,1.6f,5.6f},gold,.58f);
 }
 plate({0,.32f,1.91f},{15.12f,13.54f,6.45f},gold,2.44f);
 plate({0,.63f,5.45f},{13.85f,11.62f,1.65f},indigo,1.65f);
 plate({0,1.14f,6.34f},{11.93f,8.09f,.47f},ink,.86f);
 // An animated five-row pixel sprite on the back glass.
 const int sprite[]={34,127,93,127,65};
 for(int j=0;j<5;j++)for(int i=0;i<7;i++)if(sprite[j]&(1<<i)){
  float hop=(j==4&&int(t*6)%2)?.52f:0;
  plate({1.3f*(i-3),3.53f-1.2f*j+hop,6.68f},{1.18f,1.07f,.32f},k>.72f?milk:j==4?pink:aqua);
 }
 meter({0,-4.02f,6.43f},7.6f,6,mint);
}
// Three little soap singers on a miniature keyboard.
void Art::choir() const {
 plate({0,-4,-.8f},{26,10.3f,9.6f},plum,2.1f);
 plate({0,-3.42f,2.53f},{25.35f,9.82f,4.5f},grape,1.83f);
 plate({0,-3.4f,4.88f},{20,7.55f,1.16f},ink,.89f);
 for(int i=0;i<10;i++){
  float y=-3.42f-((int(t*6)+i)%5==0?k:0.f);
  plate({(i-4.5f)*1.83f,y,5.72f},{1.65f,5.94f,.73f},milk,.22f);
  if(i<9&&i%5!=2&&i%5!=4)plate({(i-4)*1.83f,-2.07f,6.28f},{1.05f,3.25f,.67f},navy,.2f);
 }
 const U tint[]={mint,lilac,pink};
 for(int i=0;i<3;i++){
  float x=(i-1)*8.44f,y=5.22f+i*1.6f+.69f*sinf(t*3+i*2)+k*(i+1)*.68f;
  tube({x,0,-1},{x,y,-1},1.9f,1.48f,gold,8);
  bead({x,y,-1},{4.64f,4.75f,4.43f},tint[i],14);
  bead({x-1.61f,y+2.54f,2.17f},{1.16f,.56f,.37f},milk,8);
  for(int s=-1;s<=1;s+=2)disc(x+s*1.52f,y+.34f,3.14f,.46f,.62f,ink,8);
  float h=.43f+.39f*(sinf(9*t+i*2)+1)+.43f*k;
  bead({x,y-1.33f,3.28f},{.82f,h,.37f},plum,8);
  disc(x+2.39f,y-1,2.75f,.5f,.39f,pink,8);
 }
}
// A wind-up flower whose petals open and revolve around its face.
void Art::daisy() const {
 plate({0,-5,0},{22.8f,9.81f,9.1f},jam,2.35f);
 plate({0,-1.85f,0},{24.31f,3.29f,9.86f},orange,1.13f);
 plate({0,-5.35f,4.76f},{15.87f,5.58f,1.01f},plum,1.29f);
 for(int i=-2;i<=2;i++)star({3.1f*i,-5.37f,5.38f},1.41f,(i+2)==int(t*4)%5?milk:gold,4,t*.39f);
 tube({0,-1,-1},{0,7,-1},1.27f,1.19f,jade);
 for(int s=-1;s<=1;s+=2){
  V a={s*1.51f,1.11f,-1.19f},b={s*10.55f,5.69f,-1.56f};
  quad(a,{s*4.74f,5.72f,-2.1f},b,{s*7.6f,.57f,-1.8f},jade);
  tube(a,b,.42f,.12f,mint,8);
 }
 float y=7.84f+.41f*sinf(t*2.3f);
 for(int i=0;i<6;i++){
  float a=i*turn/6+t*.66f+k*1.27f;
  V v={sinf(a),cosf(a),0},o={0,y,.41f};
  V tip=o+v*(6.87f+k);
  tube(o+v*1.53f,tip,1.71f,2.47f,i%2?pink:cream,10);
  bead(tip,{2.5f,2.5f,2.51f},i%2?pink:cream,10);
  bead(tip+V{-.25f,.49f,2.23f},{.74f,.4f,.48f},milk,8);
 }
 disc(0,y,2.52f,4.97f,3.03f,orange,16);
 disc(0,y,4.11f,4.12f,.83f,gold,16);
 mascot({0,y,4.61f},1.85f,plum);
}
// Position hands at the silhouette, independently of the model's origin.
// In the far view the sleeves arrive at the avatar's actual wrist anchors.
void Art::draw(int who,int tool,V left,V right) const {
 float x=12.2f,y=-4.56f,z=0,depth=5.48f;
 switch(tool){
  case 0:mallet();x=2.05f;y=0;depth=2.58f;break;
  case 1:case 2:pulse(tool==2);x=2.79f;y=tool==1?-9.09f:-11.72f;depth=3.5f;break;
  case 3:clockCase();x=12.91f;break;
  case 4:tea();x=10.91f;y=-7.27f;depth=5.68f;break;
  case 5:duck();x=10.87f;y=-5.16f;depth=7.76f;break;
  case 6:music();x=9.98f;y=-5.36f;depth=8.25f;break;
  case 7:album();depth=3.1f;break;
  case 8:bug();x=11.63f;depth=4.69f;break;
  case 9:scallop();x=12.52f;y=-5.45f;depth=3.19f;break;
  case 10:cloud();x=14.39f;depth=6.22f;break;
  case 11:case 12:radio(tool==12);x=12.94f;break;
  case 13:case 14:festival(tool==14);x=2.44f;y=-9.44f;depth=3.06f;break;
  case 15:pixels();x=2.8f;y=-9.17f;depth=3.5f;break;
  case 16:choir();x=12.51f;y=-4.19f;depth=5.1f;break;
  case 17:daisy();x=11.05f;y=-5.53f;depth=4.7f;break;
  default:return;
 }
 for(int i=-1;i<=1;i+=2){
  float s=float(i);
  V grip={x*s,tool?y:5.18f*s,z};
  if((tool==1||tool==2)&&i<0)grip.z=-22;
  if(tool>=13&&tool<=15&&i<0)grip.z=-19;
  V palm=grip+V{s*2.7f,0,1.5f};
  V arm=i<0?left:right;
  V wrist=close?grip+V{s*3.82f,-2.75f,6.46f}:arm;
  sleeve(who,s,wrist,palm,close?arm:arm+V{s*6,-10,22});
  hand(who,s,grip,depth);
 }
}
} // namespace KitMesh

void held(int who,int tool,V eye,V right,V up,V fwd,float aspect,float tanHalfY,float use01,float stride,float move){
 // Frame the art in screen space while retaining a real perspective projection.
 // Narrow half-width views recenter and pull back without stretching the model.
 float wide=clamp((aspect-.88f)/.84f,0,1),t=simTick/60.f,k=clamp(use01,0,1);
 bool longKit=tool==1||tool==2||(tool>=13&&tool<=15);
 float depth=longKit?.614f:.637f;
 float x=longKit?.316f+.083f*wide:.208f+.163f*wide,y=longKit?-.373f:-.444f;
 float yaw=longKit?.285f+.131f*wide:-.102f-.138f*wide;
 float pitch=longKit?.04f:-.236f,roll=longKit?-.057f:.035f;
 if(tool==0){x=.416f+.006f*wide;y=-.527f;roll=-.493f;pitch=-.17f;yaw=.68f;}
 if(tool==2){y=-.392f;pitch=0;}
 if(tool==4||tool==5||tool==6){pitch=-.107f;y=-.465f;}
 if(tool==7||tool==8)roll=-.066f;
 if(tool==9||tool==10)x-=.043f;
 if(tool==10)y=-.404f;
 if(tool==12||tool==17)y=-.49f;
 if(tool==16||tool==17)pitch=-.12f;
 // A swing arcs over the grip. The two long toys rock back, while the
 // souvenirs lift forward and their lights, clock and ornaments respond.
 if(tool==0){
  // Turn the head broadside during the swing. Keep a clear sightline
  // at the centre even on a narrow half-screen.
  pitch-=k*.87f;roll+=k*(.155f+.13f*wide);yaw*=1-k*(.81f-.36f*wide);
  x-=k*(.055f+.068f*wide);y+=.047f*k;
 }
 else if(longKit){pitch+=(tool==2?.067f:.096f)*k;depth-=.024f*k;roll+=.065f*k;}
 else{pitch-=.14f*k;y+=.046f*k;depth+=.023f*k;roll-=.094f*k;}
 float sway=move*sinf(stride);
 x+=.012f*sway;y+=.014f*move*sinf(stride*2)+.0045f*sinf(t*1.81f+who);
 roll+=.024f*sway;pitch+=.013f*move*cosf(stride*2);
 float scale=.01f*(tanHalfY/.615f)*(.843f+.157f*wide)*clamp(aspect/.86f,.63f,1);
 V centre=eye+fwd*depth+right*(x*depth*aspect*tanHalfY)+up*(y*depth*tanHalfY);
 // The prop's local -Z axis projects onto the middle of each player's
 // own viewport. Breathing, side steps and the action still move the hands.
 if(longKit){
  V line=eye+fwd*1.56f-centre;
  float horizontal=dot(line,right),vertical=dot(line,up),distance=dot(line,fwd);
  yaw=atan2f(-horizontal,distance);
  pitch=atan2f(vertical,__builtin_sqrtf(distance*distance+horizontal*horizontal));
 }
 KitMesh::Art art={centre,right*scale,up*scale,-fwd*scale,true,t,k};
 art=art.rotate(yaw,pitch,roll);
 if(isTest&&longKit){
  V target=eye+fwd*1.56f-centre;
  if(len(norm(target)+norm(art.Z))>.001f)fail("Arcade prop projection missed screen centre");
 }
 auto elbow=[&](float side){
  V d=eye+right*(.31f*side)-up*.33f+fwd*.165f-centre;
  float ratio=1.f/(scale*scale);
  return V{dot(d,art.X),dot(d,art.Y),dot(d,art.Z)}*ratio;
 };
 art.draw(who,tool,elbow(-1),elbow(1));
}
void otherKit(int who,int tool,V feet,V right,V up,V forward){
 V centre=feet+right*.03f+up*1.305f+forward*.47f;
 float k=clamp(1-(simTick-kitTick06[who])/(tool==15?5.f:16.f),0,1);
 KitMesh::Art base={centre,right*.01f,up*.01f,-forward*.01f,false,simTick/60.f,k};
 KitMesh::Art art=base;
 if(k>0){
  // Match the first-person swing, recoil and lift on the shared clock.
  if(tool==0)art=art.rotate(-.18f*k,-.87f*k,.18f*k);
  else if(tool==1||tool==2||(tool>=13&&tool<=15)){
   art.o+=base.Z*(2.4f*k);
   art=art.rotate(0,(tool==2?.067f:.096f)*k,.065f*k);
  }else{
   art.o+=(base.Y*1.8f-base.Z*2.3f)*k;
   art=art.rotate(0,-.14f*k,-.094f*k);
  }
 }
 // Express the unchanged avatar anchors in the moving prop's frame.
 // Account for the wearer's scale in small cabins as well as on foot.
 auto anchor=[&](V fixed){
  if(k<=0)return fixed;
  V d=base.point(fixed)-art.o;
  return V{dot(d,art.X),dot(d,art.Y),dot(d,art.Z)}/dot(art.X,art.X);
 };
 art.draw(who,tool,anchor({-17,-6.5f,8}),anchor({17.5f,-9,13.3f}));
}
