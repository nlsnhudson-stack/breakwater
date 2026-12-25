// Original procedural player meshes. Measurements are in millimetres in a
// right / up / forward body frame. No stored player state or view ownership.
namespace AvatarMesh {
constexpr U navy=0x203349,ink=0x152231,grey=0x385369,coat=0xfb601e,shade=0xb83b18,
 yoke=0xff8628,tape=0xd5ec58,white=0xecf5db,aqua=0x21c8bf,hat=0xffba21,rim=0xffac10,
 rib=0xffd149,leather=0x81462a,tan=0xc48146,rubber=0x151e27,foam=0x0c1722,
 steel=0x9db4bf,metal=0x475867,visor=0x005069,glint=0x9adeea,lens=0x31758b,
 face=0xb97852,chin=0xa56242,hair=0x392e2c,lock=0x4e362b,
 skin=0xffcba6,peach=0xf2ac8e,rose=0xef9987,red=0xd81b36,knit=0xb91230,
 poppy=0xf33043,shirt=0xfffaf4,pleat=0x333549,stocking=0x262636,shoe=0x191827;
constexpr V X{1,0,0},Y{0,1,0},Z{0,0,1};
inline V mix(V a,V b,float t){return a+(b-a)*t;}
inline float root(float a){return __builtin_sqrtf(mx(0,a));}
// Every radial profile exactly repeats its first vertex, including its seam.
inline float sine(int i){
 constexpr float q[]={0,.065403f,.130526f,.195090f,.258819f,.321439f,.382683f,.442289f,.5f,
  .555570f,.608761f,.659346f,.707107f,.751840f,.793353f,.831470f,.866025f,.896873f,
  .923880f,.946930f,.965926f,.980785f,.991445f,.997859f,1};
 i%=96;int t=i%48;return q[t<=24?t:48-t]*(i>=48?-1.f:1.f);
}
struct Row{float y,rx,rz,dz=0,dx=0;};
struct Form{
 V o,x,y,z;
 V axis(V a)const{return x*a.x+y*a.y+z*a.z;}
 V p(V a)const{return o+axis(a);}
 Form at(V q,V i=X,V j=Y,V k=Z)const{return {p(q),axis(i),axis(j),axis(k)};}
 Form bone(V a,V b)const{
  V u=norm(b-a),r=norm(cross(u,ab(u.z)>.94f?-Y:Z));
  return at(a,r,u,cross(r,u));
 }
 void panel(V a,V b,V c,V d,U col)const{
  V m=p(a),n=p(c);tri(m,p(b),n,col);tri(m,n,p(d),col);
 }
 // Elliptical garment sections, with an optional flatter face for pockets.
 template<int N>void shape(const Row(&rows)[N],U col,int sides=12,bool squared=false)const{
  V last[N];
  for(int i=0;i<=sides;i++){
   int t=i*(96/sides);float u=sine(t),v=sine(t+24);
   if(squared){u*=1.46f-.46f*u*u;v*=1.46f-.46f*v*v;}
   V prev{},prior{};
   for(int k=0;k<N;k++){
    const Row&a=rows[k];V cur=p({a.dx+a.rx*u,a.y,a.dz+a.rz*v});
    if(i){
     if(k){tri(prev,cur,last[k],col);tri(prev,last[k],prior,col);}
     if(k==0||k==N-1){
      V mid=p({a.dx,a.y,a.dz});
      if(k==0)tri(mid,cur,last[k],col);else tri(mid,last[k],cur,col);
     }
    }
    if(i)prior=last[k];
    prev=last[k]=cur;
   }
  }
 }
 void oval(V q,V r,U c,int n=8)const{
  at(q).shape({{-r.y*.93f,r.x*.39f,r.z*.39f},{-r.y*.55f,r.x*.86f,r.z*.86f},
   {r.y*.12f,r.x,r.z},{r.y*.70f,r.x*.71f,r.z*.71f},{r.y*.98f,r.x*.20f,r.z*.20f}},c,n);
 }
 void pad(V q,V h,U c)const{
  at(q).shape({{-h.y,.84f*h.x,.84f*h.z},{-h.y*.84f,h.x,h.z},
   {h.y*.84f,h.x,h.z},{h.y,.84f*h.x,.84f*h.z}},c,8,true);
 }
 void spot(V q,V a,V b,U c,int sides=12)const{
  V m=p(q),prev=m+axis(b);a=axis(a);b=axis(b);
  for(int i=1;i<=sides;i++){
   int k=i*(96/sides);V cur=m+a*sine(k)+b*sine(k+24);
   tri(m,prev,cur,c);prev=cur;
  }
 }
 // Tapered linework for piping, laces, wire clips and braided locks.
 template<int N>void cord(const V(&path)[N],float radius,U col,float end=1,int n=6)const{
  V ring[12],guide=ab(norm(path[1]-path[0]).z)>.9f?Y:Z;
  for(int j=0;j<N;j++){
   V u=norm(path[j<N-1?j+1:j]-path[j?j-1:0]);
   V a=norm(cross(u,guide));guide=cross(a,u);
   float r=radius*(1+(end-1)*j/(N-1));V prior{},prev{};
   for(int i=0;i<=n;i++){
    int t=i*(96/n);V cur=p(path[j]+(a*sine(t)+guide*sine(t+24))*r);
    if(j&&i){tri(prev,cur,ring[i],col);tri(prev,ring[i],prior,col);}
    if(i&&(j==0||j==N-1))tri(p(path[j]),prev,cur,col);
    if(j)prior=ring[i];prev=ring[i]=cur;
   }
  }
 }
 void line(V a,V b,float r,U c,float end=1)const{cord({a,b},r,c,end);}
};

// Operator workwear follows the colours and tailoring of operator_form.gd.
// The visor wraps back under the ear defenders, with a raised nose bridge.
static void shield(Form h,float low,float high,float offset,U colour){
 V l{},t{};
 for(int i=-12;i<=12;i++){
  int k=96+i*2;float f=ab(float(i))/12;
  float x=(133+offset)*sine(k),z=19+(136+offset)*sine(k+24);
  V a{x,low+19*f*f+14*mx(0,1-6*f),z},b{x,high-11*f*f,z};
  if(i>-12)h.panel(l,a,b,t,colour);
  l=a;t=b;
 }
}
static void operatorHead(Form h){
 h.shape({{-154,43,48,53},{-144,66,68,47},{-114,88,89,34},{-72,100,104,22},
          {-23,108,117,10},{61,107,117},{117,85,96}},face,24);
 h.shape({{-87,16,10,125},{-78,23,17,133},{-66,17,19,137},{-21,10,10,122}},0xde9763);
 h.cord({{-36,-104,118},{-17,-110,125},{13,-110,125},{36,-104,118}},4,0x6b3931);
 h.shape({{-139,64,55,-52},{-74,103,73,-53},{9,114,101,-33},{79,111,112,-15}},hair,16);
 for(int j=-5;j<=5;j++){
  float x=j*15.f,z=-132+x*x*.0045f;
  h.cord({{x-4,-13,z},{x,-73,z+4},{x+6,-123+ab(x)*.33f,z+28}},10,j%3?hair:lock,.42f);
 }
 h.shape({{12,122,137},{45,125,135},{65,121,134}},ink,24);
 h.pad({0,33,-139},{39,19,12},foam);
 shield(h,-50,44,0,ink);shield(h,-42,36,5,visor);shield(h,6,31,7,lens);
 for(int j=-1;j<=1;j+=2){
  float s=float(j);
  h.cord({{s*39,22,159},{s*66,22,148},{s*87,19,132}},2.6f,glint);
  h.line({s*56,-26,157},{s*85,16,136},2.5f,0x388397);
  h.cord({{s*119,63,-28},{s*115,-28,-16},{s*94,-107,17},{s*42,-152,70}},9,ink);
  Form side=h.at({s*115,-23,-13},Z,Y,X*s);
  side.pad({0,0,0},{56,76,27},foam);
  side.pad({0,0,24},{51,67,25},coat);
  side.pad({0,0,46},{42,53,11},shade);
  side.pad({0,0,55},{26,35,7},rubber);
  for(int k=-1;k<=1;k+=2){
   side.cord({{0,108,29},{k*38.f,73,39},{k*51.f,0,40}},6,metal);
   side.spot({k*51.f,0,47},X*9,Y*9,steel);
  }
 }
 h.shape({{51,149,190,42},{55,157,200,44},{65,153,196,41},{74,138,163,16},{83,135,148,4}},hat,32);
 h.shape({{70,134,148},{84,139,151},{106,137,149},{132,126,141},
          {154,111,126},{174,89,100},{188,55,65},{193,27,34}},rim,32);
 for(int j=-1;j<=1;j+=2){
  float x=j*48.f;
  h.cord({{x,96,138},{x,142,121},{x,172,86},{x,186,37},{x,186,-19},
          {x,179,-64},{x,150,-109},{x,116,-134}},10,rib,.8f,8);
  for(int i=-1;i<=1;i++)h.spot({j*137.f,116,i*22.f},Z*6,Y*9,leather,8);
  h.cord({{x,99,-142},{x*1.65f,99,-121},{x*2,99,-107}},9,white);
 }
 h.pad({0,106,146},{39,32,10},navy);
 h.cord({{-26,105,157},{-13,101,157},{0,105,157},{13,101,157},{26,105,157}},4,white);
 h.spot({0,121,158},X*9,Y*9,hat);
 h.pad({0,94,-151},{26,17,7},ink);
}

// The portrait is sculpted in the same space as the eyes. The cheeks, eyebrows,
// smile and hairline share its profile so they wrap properly in three-quarter view.
constexpr Row brow[]={
 {-163,38,52,60},{-154,71,89,44},{-134,107,120,27},{-101,138,143,13},
 {-66,156,153,9},{-36,160,156,5},{-11,159,154,3},{9,156,154,2},
 {47,154,157},{87,146,151,-4},{120,134,134,-7},{150,103,100,-9},{174,48,51,-12}
};
static V flush(float x,float y,float depth){
 int i=1;while(i<12&&brow[i].y<y)i++;
 const Row&a=brow[i-1],&b=brow[i];float w=clamp((y-a.y)/(b.y-a.y),0,1);
 float u=x/(a.rx+(b.rx-a.rx)*w);
 return {x,y,(a.rz+(b.rz-a.rz)*w)*root(1-u*u)+a.dz+(b.dz-a.dz)*w+depth};
}
static void tint(Form f,float x,float y,float rx,float ry,float dz,U col){
 V mid=f.p(flush(x,y,dz)),prev=f.p(flush(x,y+ry,dz));
 for(int i=6;i<=96;i+=6){
  V cur=f.p(flush(x+rx*sine(i),y+ry*sine(i+24),dz));
  tri(mid,prev,cur,col);prev=cur;
 }
}
static void features(Form h){
 h.shape(brow,skin,48);
 for(int j=-1;j<=1;j+=2){
  float s=float(j),x=s*62;
  Form ear=h.at({s*157,-36,0},X*.82f-Z*(.57f*s),Y,Z*.82f+X*(.57f*s));
  ear.oval({0,0,0},{29,47,21},skin,12);
  ear.spot({s*5,1,21},X*15,Y*27,peach);
  ear.cord({{s*5,-9,22},{s*12,8,21},{s*6,18,21},{-s*5,14,20}},3.7f,0xfac09c,.5f);
  // A very small amount of warm colour beneath the cheekbones.
  tint(h,s*91,-54,39,20,1.4f,0xffbfa1);
  tint(h,s*90,-54,30,15,2.7f,0xffb79b);
  tint(h,s*99,-49,8,4,3.8f,0xffcbae);
  V top{},bottom{},lid{},lower{},arch{},edge{};
  for(int k=0;k<=12;k++){
   float u=(k-6)/6.f,p=1-u*u,xx=x+s*39*u;
   float hi=1+15*p+u*1.3f,lo=1-10*p+u*1.3f;
   V a=flush(xx,hi,4),b=flush(xx,lo,4),c=flush(xx,hi+1+3*p,6);
   V d=flush(xx,lo-2*p-1,2),e=flush(x+s*45*u,35+8*p-1.4f*u,3);
   V g=flush(e.x,e.y+(1+5.2f*(1-u*.58f)*root(p)),3);
   if(k){
    // The two lids share one vertex at each corner of the eye.
    if(k!=12)tri(h.p(bottom),h.p(b),h.p(a),0xfff6e9);
    if(k!=1)tri(h.p(bottom),h.p(a),h.p(top),0xfff6e9);
    h.panel(top,a,c,lid,0x573028);
    h.panel(lower,d,b,bottom,0xe9aa89);h.panel(arch,e,g,edge,0xc58f60);
   }
   top=a;bottom=b;lid=c;lower=d;arch=e;edge=g;
  }
  // Warm hazel iris, dark upper rim and two differently sized catchlights.
  float cx=x-2*s;
  tint(h,cx,3,15,13,6,0x483429);tint(h,cx,3,13,11,7.5f,0x8f7047);
  tint(h,cx,-3,10,5,9,0xb89662);tint(h,cx,5,8,9,10,0x2e2122);
  tint(h,cx+5,9,4,4,11.6f,0xffffff);tint(h,cx-7,-3,2,2,12,0xffebc8);
  tri(h.p(flush(s*92,10,6)),h.p(flush(s*107,8,5)),h.p(flush(s*100,2,5)),0x805240);
 }
 h.shape({{-61,10,7,159},{-55,20,13,163},{-46,18,15,164},{-36,12,11,161},
          {-8,8,6,153}},0xffc9a6,16);
 for(int j=-1;j<=1;j+=2){
  h.oval({16.f*j,-53,163},{9,6,9},0xffbf9e);
  h.spot({14.f*j,-56,172},X*3.3f,Y*1.5f,0xd28b73,8);
 }
 // Bent smile rather than an applied decal. The narrow strip of enamel
 // disappears into the lip at the corners.
 V lip{},gap{},tooth{},base{};
 for(int i=-12;i<=12;i++){
  float u=i/12.f,xx=u*61,p=1-u*u,hi=-82-7*p,lo=hi-2-7*p;
  V a=flush(xx,hi+1+p,3),b=flush(xx,lo,4),c=flush(xx,lo-6*p-1,3),d=flush(xx,hi-2,5);
  if(i>-12){
   h.panel(gap,b,a,lip,0x914c43);h.panel(base,c,b,gap,0xf09987);
   if(i>-8&&i<=8)h.panel(tooth,d,d-Y*(4*(1-2*u*u)),tooth-Y*(4*(1-2*(u-1.f/12)*(u-1.f/12))),0xffead8);
  }
  lip=a;gap=b;tooth=d;base=c;
 }
}

// A pulled-back cap with a low nape. Long highlights run from the offset part
// into the gathered side instead of parallel vertical strips down the head.
static V lockAt(int a,float y,float relief){
 int t=(96+a)%96;float u=sine(t),v=sine(t+24);
 float r=(171+relief)*root(1-mx(0,y-31)*mx(0,y-31)/(172*172));
 float d=(181+relief)*root(1-mx(0,y-29)*mx(0,y-29)/(174*174));
 return {u*r,y,-9+v*d};
}
static V crown(int a,int k){
 int t=(96+a)%96;float u=sine(t),v=sine(t+24),front=mx(0,v);
 float h=9+117*front*(1.72f-.72f*front)+72*mn(0,v)-6*u+4*sine(t*5);
 const float levels[]={h-7,h+3,h*.68f+55,h*.42f+97,h*.19f+142,181,196,201};
 return lockAt(a,levels[k],k==0?-23.f:k==1?-11.f:0.f);
}
static void coif(Form h){
 constexpr U blonde[]={0xd49959,0xca8c4c,0xcf9351,0xc98b4c,0xc68647,0xce934e};
 V centre=h.p({0,202,-10});
 for(int j=0;j<48;j++){
  int a=2*j;V prev=crown(a,0),next=crown(a+2,0);
  for(int k=1;k<=7;k++){
   V x=crown(a,k),z=crown(a+2,k);
   h.panel(prev,next,z,x,k==1?0xba7942:blonde[j%6]);prev=x;next=z;
  }
  tri(h.p(prev),h.p(next),centre,0xd89c55);
  V nape{-97,-96,-85},b=crown(a,0),c=crown(a+2,0);
  tri(h.p(b),h.p(c),h.p(nape),0x97542e);
 }
 // The offset part divides a long wave over the brow and a shorter set
 // of locks tucked behind the left ear. Each lock arcs into the nape.
 constexpr float waves[2][13]={
  {127,121,110,99,86,69,46,26,11,-2,-17,-28,-41},
  {127,135,140,137,123,102,85,74,58,39,16,-3,-21}
 };
 constexpr U locks[]={0xd09855,0xdba35f,0xc78640,0xd29750,0xdfaa62,0xd29752};
 for(int i=0;i<2;i++)for(int strand=0;strand<6;strand++){
  int direction=i?1:-1;
  V path[13],gloss[8];
  for(int k=0;k<13;k++){
   int a=-3+direction*3*k;
   float rise=mn(11.7f+1.9f*k,(191-waves[i][k])*.2f);
   float y=waves[i][k]+rise*strand+3*sine(k*7+11*strand);
   float arc=3.8f+2*sine(k*8+14*strand);
   path[k]=lockAt(a,y,arc);
   if(k<8)gloss[k]=lockAt(a,y+4,arc+7);
  }
  h.cord(path,9.2f,locks[(strand+i)%6],.55f);
  h.cord(gloss,strand%2?2.7f:1.85f,strand%2?0xedba72:0xe0a962,.24f);
 }
 h.cord({{-48,130,127},{-15,144,132},{30,149,126},{69,143,108},
         {105,127,86},{126,110,78}},5.5f,0xdca25e,.3f);
 h.cord({{-40,130,128},{-68,126,113},{-99,112,104},{-124,87,91},
         {-136,72,78},{-149,65,58}},3.3f,0xe9ac61,.15f);
 h.cord({{-49,179,49},{-16,197,36},{24,203,8},{63,194,-6},
         {95,168,-28},{116,151,-42}},8.5f,0xd69b53,.12f);
 for(int j=0;j<11;j++){
  float u=(j-5)*.2f,x=u*149;
  h.cord({{x,70,-175*root(1-u*u*.75f)},{x*.91f,-25,-177*root(1-u*u*.68f)},
          {x*.61f-45,-85,-125},{-137,-108,-49},{-174,-134,29}},
          15.5f,j%2?0xb87a42:0xc7894d,.51f);
 }
 // Short swept temple locks frame the ears without covering the eyebrows.
 for(int i=-1;i<=1;i+=2){
  float s=float(i);
  h.cord({{s*115,101,92},{s*143,78,72},{s*154,42,51},{s*156,12,42},{s*151,-23,46}},7,0xbc7842,.17f);
  h.cord({{s*142,86,71},{s*160,56,38},{s*167,22,2},{s*163,-2,-15}},7,0xe7b369,.19f);
 }
 h.cord({{-122,-88,-48},{-150,-98,-2},{-167,-103,33},{-186,-117,60}},32,0xc18648,.91f,8);
}
static void ribbon(Form bow){
 for(int j=-1;j<=1;j+=2){
  float s=float(j);
  Form loop=bow.at({s*10,0,0},X*(s*.96f)+Y*.28f,Y*.96f-X*(s*.28f),Z);
  loop.panel({2,9,0},{36,7,4},{55,-62,-2},{9,-53,0},knit);
  tri(loop.p({22,-49,1}),loop.p({54,-61,-1}),loop.p({36,-38,4}),poppy);
  loop.shape({{-36,13,9,-2,44},{-28,24,16,0,36},{-9,33,16,1,31},
              {12,33,16,1,31},{29,23,14,0,36},{36,13,9,-2,44}},0xf11a35,12);
  loop.cord({{7,0,12},{32,3,18},{56,10,14}},4,knit,.24f);
  loop.cord({{12,5,13},{32,19,17},{46,24,14}},3,0xff5660,.44f);
 }
 bow.oval({0,0,13},{22,24,18},poppy,12);
 bow.cord({{-6,17,26},{-2,3,32},{-5,-16,25}},2.8f,0xff6170);
}
static void plait(Form h,float swing){
 // Negative X is the wearer's own left. Three continuous over-and-under
 // strands feed a narrower, curled end. The tie moves with the upper neck.
 for(int j=0;j<3;j++){
  V strand[31],shine[31];
  for(int i=0;i<=30;i++){
   float t=i/30.f;int a=i*10+j*32;
   V mid{-188-15*t+19*sine(i*2)+t*t*swing,-119-400*t,65+115*mn(1,t*2.7f)+12*t};
   float w=1-.48f*t;
   strand[i]=mid+V{sine(a)*27*w,0,sine(a*2)*15*w};shine[i]=strand[i]+Z*(17*w);
  }
  h.cord(strand,22,j==0?0xe4ad64:j==1?0xd59850:0xc48540,.54f,8);
  h.cord(shine,4,j==2?0xe6b267:0xffd68a,.41f);
 }
 V tip{-216+swing,-519,192};
 h.oval(tip,{27,13,20},knit);
 h.cord({tip,tip+V{-10,-31,4},tip+V{8,-54,11},tip+V{4,-81,7}},21,0xe6af68,.07f,8);
 h.cord({tip+V{-13,-10,12},tip+V{-16,-31,17},tip+V{5,-55,19},tip+V{18,-68,11}},6,0xffdb91,.18f);
 ribbon(h.at({-196,-105,96},{.91f,-.41f,0},{.41f,.91f,0},Z));
}

// The upper torso recedes in the own-eye view. Its collar, radio antenna,
// shoulders and head are always absent there, even when the deck rolls over.
static void jacket(Form f,bool first){
 f.shape({{814,154,116},{863,209,144},{940,210,144},{986,194,126}},navy,16,true);
 f.shape({{954,193,137},{993,216,152},{1095,201,143},{1142,208,150},{1210,223,158},
          {1310,230,153,first?-62.f:0},{1360,208,137,first?-151.f:0},
          {1404,104,89,first?-232.f:0}},coat,24,true);
 f.shape({{1012,215,152},{1093,208,149}},tape,16,true);
 f.shape({{1027,216,154},{1078,211,151}},white,16,true);
 f.shape({{907,221,153},{922,228,160},{986,223,158},{997,217,151}},leather,16,true);
 f.pad({0,950,163},{63,36,13},steel);f.pad({0,950,178},{44,22,5},metal);
 for(int j=-1;j<=1;j+=2){
  float s=float(j);
  f.pad({s*219,943,-8},{42,74,71},ink);
  f.pad({s*238,978,-8},{32,39,73},grey);
  f.spot({s*271,965,-8},Z*9,Y*9,steel);
  f.pad({s*120,951,149},{18,52,13},tan);
  f.pad({s*97,1179,160},{69,60,23},shade);
  f.pad({s*100,1185,175},{62,48,19},yoke);
  f.pad({s*102,1221,186},{66,21,14},coat);
  f.spot({s*100,1216,201},X*9,Y*9,steel);
  if(first)continue;
  f.pad({s*110,930,-172},{75,73,39},ink);
  f.pad({s*114,972,-189},{76,42,32},grey);
  f.spot({s*118,952,-222},X*9,Y*9,steel);
  for(int k=-1;k<=1;k+=2){
   float d=float(k);
   for(int n=0;n<2;n++){
    float w=n?17.f:31.f,z=n?5.f:0.f;
    V a{s*130,1085,d*(145+z)},b{s*139,1236,d*(156+z)},c{s*137,1349,d*(142+z)},e{s*93,1396,d*(101+z)};
    V r{s*w,0,-d*w*.23f};U col=n?white:tape;
    f.panel(a-r,a+r,b+r,b-r,col);f.panel(b-r,b+r,c+r,c-r,col);f.panel(c-r,c+r,e+r,e-r,col);
   }
  }
 }
 f.cord({{0,990,159},{0,1100,152},{0,1194,165},{0,1229,164}},10,ink);
 if(first)return;
 f.shape({{1292,233,158},{1334,226,151},{1368,204,136},{1405,105,90}},yoke,24,true);
 f.shape({{1380,116,106},{1401,127,113},{1423,120,107},{1450,106,96}},ink,16);
 f.shape({{1438,109,100},{1453,107,98}},grey,16);
 f.shape({{1438,77,74},{1578,79,81}},chin,16);
 f.cord({{0,1229,164},{0,1304,162},{0,1346,152},{0,1382,129},{0,1405,109}},10,ink);
 f.pad({0,1280,172},{7,22,5},steel);
 f.pad({-85,1312,164},{39,54,25},ink);
 f.line({-104,1356,167},{-113,1426,148},6,foam,.76f);
 f.pad({-84,1335,191},{26,8,4},aqua);
 for(int i=0;i<4;i++)f.pad({-85,1284+10.f*i,191},{25,2,3},grey);
 // Emergency pouch and the sunrise-over-waves embroidery on the back.
 f.pad({122,956,-224},{33,10,5},yoke);f.pad({122,956,-224},{10,33,5},yoke);
 f.pad({0,1227,-159},{104,84,13},navy);
 f.pad({0,1227,-172},{94,74,5},ink);
 f.spot({0,1255,-178},X*36,Y*36,hat,24);
 for(int j=0;j<2;j++){
  V path[15];for(int i=0;i<15;i++)path[i]={(i-7)*11.f,1226-29.f*j+8*sine(i*12),-182};
  f.cord(path,9,j?aqua:white);
 }
}
static void cardigan(Form f,bool first){
 f.shape({{926,162,117},{951,184,129},{990,191,136},{1042,183,130},{1081,187,135},
          {1194,192,138},{1289,196,134,first?-54.f:0},{1345,195,126,first?-119.f:0},
          {1385,164,113,first?-168.f:0},{1420,88,85,first?-225.f:0}},red,24,true);
 f.shape({{934,185,131},{977,191,137},{990,192,138}},knit,16,true);
 f.shape({{940,187,134},{946,188,135}},red,16,true);
 f.panel({-16,947,140},{16,947,140},{16,1205,144},{-16,1205,144},knit);
 f.line({-14,947,141},{-14,1204,146},3,poppy);
 for(int i=0;i<4;i++){
  V q{0,982+i*70.f,145+i*1.35f};
  f.spot(q,X*12,Y*12,0x9c1025);f.spot(q+Z*2,X*9,Y*9,0xf13242);
  for(int j=-1;j<=1;j+=2)f.spot(q+X*(j*3.f)+Z*3,X*2,Y*2,knit,6);
 }
 for(int i=-1;i<=1;i+=2){
  float s=float(i);
  f.line({s*78,1041,135},{s*153,1072,109},8,knit);
  f.line({s*77,1046,139},{s*151,1076,115},3,poppy);
 }
 if(first)return;
 f.shape({{1397,74,66},{1547,71,68}},skin,16);
 f.shape({{1398,103,92},{1421,109,97},{1458,93,84},{1466,86,78}},shirt,24);
 // Both sides curve into the central button placket.
 for(int i=-1;i<=1;i+=2){
  float s=float(i);V a{0,1192,146},b{s*78,1305,138},c{s*139,1398,93};
  V r{17*s,-8,0};
  f.panel(a,b,{0,1315,150},{0,1207,149},shirt);
  f.panel(b,c,{0,1407,124},{0,1315,150},shirt);
  f.panel(a+Z*7,a+r+Z*7,b+r+Z*7,b+Z*7,knit);
  f.panel(b+Z*7,b+r+Z*7,c+r+Z*7,c+Z*7,knit);
  f.cord({a+Z*9,b+Z*9,c+Z*9},3.5f,poppy);
  f.panel({s*11,1412,144},{s*95,1444,67},{s*144,1392,109},{s*106,1356,153},shirt);
  f.line({s*107,1357,154},{s*144,1392,109},2,0xdacfc8);
 }
 f.panel({0,1204,156},{-41,1276,157},{-22,1359,152},{0,1363,155},0xc3112c);
 f.panel({0,1204,156},{41,1276,157},{22,1359,152},{0,1363,155},0xdb1732);
 f.shape({{1347,21,10,152},{1397,46,17,139},{1418,27,12,126}},0xc2142b);
}
static void uniformSkirt(Form f,bool seated,float step){
 // Sewn pleats follow the leading leg. In the seated pose the front falls
 // over the knees; the rear hem stays at the seat instead of below it.
 auto point=[&](int a,int level){
  float x=sine(a),z=sine(a+24),t=level/3.f;
  float inset=(a%6==2?1.f:0.f)*14*t;
  float w=173+68*t-inset,d=126+69*t-inset;
  float reach=seated?356*mx(0,z)*t:step*x*t*.59f;
  if(seated)return V{x*w,982-210*t+mx(0,z)*76*t,d*z+reach};
  return V{x*w,982-351*t+ab(step*x)*.065f*t,d*z+reach+ab(step)*.35f*t*z};
 };
 for(int j=0;j<48;j++){
  int a=j*2;U fabric=j%3==0?0x242638:j%3==1?pleat:0x414259;
  for(int k=0;k<3;k++)f.panel(point(a,k),point(a+2,k),point(a+2,k+1),point(a,k+1),fabric);
  V l=point(a,3),r=point(a+2,3);
  f.panel(l,r,r+Y*7-Z*(sine(a+26)*-2),l+Y*7-Z*(sine(a+24)*-2),0x494c60);
  tri(f.p(l),f.p(r),f.p({0,seated?802.f:646.f,seated?130.f:0}),stocking);
 }
}

static void boot(Form f,float s,bool uniform){
 if(uniform){
  f.shape({{-105,68,133,40},{-96,73,139,40},{-78,72,139,40}},0x10111b,16,true);
  f.shape({{-79,72,138,40},{-65,73,141,40},{-43,70,135,37},{-24,66,105,17},
           {-18,65,91,5},{-6,61,76,-7}},shoe,16,true);
  f.shape({{-17,67,85,8},{5,63,79,4}},0x39374b,12,true);
  f.cord({{-59,-20,60},{-42,0,73},{0,9,79},{42,0,73},{59,-20,60}},10,shoe);
  f.pad({s*57,-9,67},{10,12,8},0xb8a788);
  f.line({-24,-43,170},{13,-46,172},2,0x555366,.2f);
  return;
 }
 f.shape({{-145,80,149,44},{-136,89,160,44},{-105,87,158,44}},rubber,16,true);
 f.shape({{-109,86,151,41},{-89,89,154,43},{-54,85,133,30},{-24,79,106,8},
          {28,77,87,-5},{57,75,81,-7}},leather,16,true);
 f.shape({{-114,81,64,146},{-90,86,65,146},{-70,81,63,144},
          {-53,71,55,136},{-39,39,32,120}},ink,12);
 f.shape({{0,81,91,-3},{33,86,94,-3},{64,84,92,-3}},tan,12);
 for(int i=0;i<4;i++){
  float y=-40+23.f*i,z=132-24*root(float(i)),side=(i%2?s:-s)*48;
  f.cord({{-side,y,z-18},{0,y+12,z+4},{side,y+21,z-21}},4.5f,0xe6bb79);
  f.spot({side,y+20,z-17},X*7,Y*7,metal,8);
 }
}
static void leg(Form f,V hip,V foot,float s,float lift,bool uniform,bool seated){
 V chord=foot-hip,u=norm(chord);
 // The knee follows the projected forward pole as the ankle rises. This
 // keeps both parts of the leg joined on every phase and on sloping decks.
 float reach=uniform?401.f:384.f;
 V knee=mix(hip,foot,.5f)+norm(Z-u*u.z)*root(reach*reach-.25f*dot(chord,chord));
 if(seated)knee={s*112,879,384};
 float a=len(knee-hip),b=len(foot-knee);
 Form thigh=f.bone(hip,knee),shin=f.bone(knee,foot);
 if(uniform){
  thigh.shape({{-26,89,89},{.28f*a,87,89},{.87f*a,66,70},{a+35,61,68}},stocking);
  shin.shape({{-45,62,62},{0,67,68},{.15f*b,61,62},{.35f*b,68,70,-6},
              {.57f*b,60,61,-7},{.91f*b,43,47},{b+24,44,45}},stocking);
 }else{
  thigh.shape({{-34,102,109},{.28f*a,108,118},{.64f*a,96,106},{a,92,98},{a+30,71,76}},navy);
  thigh.pad({-s*100,.47f*a,2},{23,85,77},grey);
  thigh.pad({-s*113,.35f*a,2},{22,28,81},ink);
  thigh.spot({-s*136,.36f*a,2},Z*16,Y*10,coat);
  shin.shape({{-42,77,90},{.07f*b,89,94},{.25f*b,87,100},{.52f*b,83,88},{b,70,78}},navy);
  shin.shape({{.36f*b,92,98},{.52f*b,89,91}},tape);
  shin.shape({{.395f*b,93,99},{.48f*b,91,95}},white);
  shin.shape({{.615f*b,87,91},{.70f*b,82,85},{.91f*b,78,87}},leather);
  shin.shape({{.59f*b,89,91},{.66f*b,92,97}},tan);
  shin.pad({0,24,75},{74,76,37},ink);shin.pad({0,21,98},{62,62,33},metal);
  for(int i=-1;i<=1;i++)shin.pad({0,21+i*28.f,130},{37,6,5},rubber);
 }
 float r=lift*.18f;
 boot(f.at(foot,X-Z*(.067f*s),Y-Z*r,Z+Y*r+X*(.067f*s)),s,uniform);
}
static void relaxedHand(Form hand,float s,bool uniform){
 U colour=uniform?skin:navy;
 hand.oval({0,-34,5},uniform?V{33,52,45}:V{49,66,58},colour);
 hand.cord({{-s*17,-30,34},{-s*31,-52,45},{-s*41,-67,34}},uniform?13.f:22.f,uniform?peach:ink,.66f);
 for(int i=0;i<4;i++){
  float z=(i-1.5f)*(uniform?19:24),h=uniform?102:119;
  h-=ab(i-1.8f)*9;
  hand.cord({{s*12,-50,z},{s*10,-h,z},{-s*9,-h-14,z}},uniform?11.f:14.f,uniform?skin:metal,.78f);
 }
 if(!uniform)hand.pad({s*46,-32,0},{7,29,23},yoke);
}
static void arm(Form f,V shoulder,float s,float swing,bool uniform,bool holding,bool seated,const Swim::Swimmer* swim=nullptr){
 V elbow{s*(uniform?269.f:310.f),1051,-32-s*swing*.46f};
 V wrist{s*(uniform?277.f:307.f),788+ab(swing)*.41f,61-s*swing};
 if(seated){elbow={s*263,1064,41};wrist={s*208,1003,341};}
 if(holding){
  elbow={s*(uniform?277.f:305.f),1081,s>0?48.f:109.f};
  wrist=s>0?V{205,1215,337}:V{-140,1240,390};
 }
 if(swim){
  // Hands sweep outwards, then recover forward. Project the elbows
  // onto the reach circle so the sleeves don't stretch with the pull.
  float a=swim->phase,pace=swim->pace;
  float pull=cosf(a),spread=sinf(a);
  wrist={s*(381+spread*137-pull*95),1450+62*spread+44*pace,
         148+92*pace+(86+104*pace)*pull};
  V reach=wrist-shoulder,u=norm(reach),pole={s,-.57f,-.47f};
  wrist=shoulder+u*mn(len(reach),557);
  V half=(wrist-shoulder)*.5f;
  elbow=shoulder+half+norm(pole-u*dot(pole,u))*root(288*288-dot(half,half));
 }
 Form upper=f.bone(shoulder,elbow),fore=f.bone(elbow,wrist);
 float a=len(elbow-shoulder),b=len(wrist-elbow);
 if(uniform){
  upper.shape({{-65,34,34},{-48,60,65},{-10,76,81},{.18f*a,73,79},{.79f*a,66,69},
               {a,71,70},{a+41,52,55}},red);
  fore.shape({{-42,56,57},{0,71,71},{.27f*b,64,68},{.65f*b,63,64},{b-44,59,61},{b-26,49,51}},red);
  fore.shape({{b-50,57,57},{b-41,56,56},{b-9,51,51}},knit);
  fore.shape({{b-16,49,49},{b,47,47}},shirt);
  fore.shape({{b-45,58,58},{b-40,57,57}},poppy);
 }else{
  upper.shape({{-65,45,48},{-22,91,96},{0,99,107},{.46f*a,94,99},{.88f*a,83,87},{a+31,79,78}},coat);
  upper.shape({{-71,33,36},{-57,65,68},{-7,103,112},{.22f*a,100,108}},yoke);
  upper.shape({{.32f*a,100,106},{.55f*a,96,102}},tape);
  upper.shape({{.37f*a,101,108},{.51f*a,98,104}},white);
  fore.shape({{-44,67,70},{.17f*b,85,84},{.6f*b,70,73},{b-47,61,63}},coat);
  fore.shape({{-56,51,54},{-13,91,93},{.2f*b,87,88}},navy);
  fore.shape({{.33f*b,82,85},{.53f*b,76,80}},tape);
  fore.shape({{.37f*b,83,86},{.49f*b,79,82}},white);
  fore.shape({{b-71,72,72},{b-46,74,74},{b,68,68}},ink);
  fore.shape({{b-41,75,75},{b-27,74,74}},grey);
 }
 if(!holding)relaxedHand(swim?f.bone(wrist,elbow):f.at(wrist),s,uniform);
}
static void swimPose(int who,V eye,V right,V forward,bool first,bool shadow){
 const auto& swim=Swim::bath[who];
 bool uniform=who==1;
 Form h={eye,right*.001f,{0,.001f,0},forward*.001f};
 float a=swim.phase,pace=swim.pace;
 float lean=.29f+.74f*pace,c=cosf(lean),s=sinf(lean);
 // Pivot at the neck. The head stays above the surface as the legs
 // trail behind, and returns upright as the swimmer treads water.
 Form body=h.at({0,-246-1434*c,-42-1434*s},X,Y*c+Z*s,Z*c-Y*s);
 if(!first){
  if(uniform){uniformSkirt(body,false,68*sinf(2*a));cardigan(body,false);}
  else jacket(body,false);
  if(uniform){features(h);coif(h);plait(h,-28*cosf(a));}
  else operatorHead(h);
 }
 Form base=h.at({0,-1680,0});
 for(int i=-1;i<=1;i+=2){
  float side=float(i),kick=side*sinf(a*2);
  if(!first)leg(body,{side*104,900,0},{side*161,178+55*kick,172*kick},side,kick,uniform,false);
  arm(base,{side*(uniform?195.f:225.f),1434-99*c,-42-99*s},side,0,uniform,false,false,&swim);
 }
 if(shadow||swim.age>.93f)return;
 // Ballistic droplets are world anchored at the entry, independent of
 // the subsequent swim direction. Four triangles per drop, no particles
 // retained by physics, audio, or the replay.
 for(int i=0;i<36;i++){
  float age=swim.age-.014f*(i%6);
  if(age<0)continue;
  float up=1.44f+swim.impact*(1.43f+.21f*(i%7));
  float y=age*(up-4.905f*age);
  if(y<.03f)continue;
  V axis={sinf(i*2.4f),0,cosf(i*2.4f)},side={-axis.z,0,axis.x};
  V p=swim.entry+axis*(.23f+age*(.9f+.32f*(i%4)))+Y*y;
  float w=(.009f+.012f*swim.impact)*(1-.68f*age);
  V l=p-side*w,r=p+side*w,b=p+axis*w,t=p+Y*(w*2.2f);
  tri(l,r,b,0x65a8b1);tri(l,r,t,0xd1ebe5);tri(l,t,b,0xa8d8dd);tri(r,t,b,0x82c4d1);
 }
}
static void draw(Form f,bool uniform,float stride,float move,bool holding,bool first,bool seated,float pitch,float low=0){
 float pace=seated?0.f:clamp(move,0,1),walk=sinf(stride)*pace,push=cosf(stride)*pace;
 float step=245*walk,sway=16*push,bob=12*pace-24*ab(walk)-(seated?0:470*low);
 V shift{sway,bob,first?-227.f:0};
 Form body=f.at(shift,X+Z*(walk*.07f),Y+Z*(pace*.032f),Z-X*(walk*.07f));
 if(uniform){uniformSkirt(body,seated,step);cardigan(body,first);}
 else jacket(body,first);
 for(int i=-1;i<=1;i+=2){
  float s=float(i),lift=mx(0,push*s);
  V hip=shift+V{s*(uniform?89.f:111.f),900,0};
  V foot{s*(uniform?98.f:131.f),(uniform?105.f:145.f)+137*lift,step*s+19*s+(first?108.f:0)};
  if(seated)foot={s*108,uniform?479.f:517.f,408};
  leg(f,hip,foot,s,lift,uniform,seated);
  if(!(first&&holding)){
   V shoulder=shift+V{s*(uniform?195.f:225.f),1335,pace*42+s*16*walk};
   const float sunk=seated?0:470*low;shoulder.y+=sunk;arm(f.at({0,-sunk,0}),shoulder,s,246*walk,uniform,holding,seated);
  }
 }
 if(first)return;
 Form head=f.at({sway*.83f,1680+bob,15+pace*53},X+Y*(push*.024f),Y-X*(push*.024f),Z);
 float angle=clamp(pitch*.58f,-.55f,.49f),c=cosf(angle),s=sinf(angle);
 head=head.at({0,0,0},X,Y*c-Z*s,Z*c+Y*s);
 if(uniform){features(head);coif(head);plait(head,-33*push);}
 else operatorHead(head);
}
} // namespace AvatarMesh
static void avatar(int who,V feet,V right,V up,V forward,float stride,float move,bool holding,bool first,bool seated,float pitch){
 AvatarMesh::draw({feet,right*.001f,up*.001f,forward*.001f},who==1,stride,move,holding,first,seated,pitch,Gait::body[who].low);
}
